#include "RobotAudio.h"

#include <Arduino.h>
#include <ESP_I2S.h>
#include "mp3dec.h"

#include "VoiceAssets.h"
#include "MusicAssets.h"

namespace {

constexpr uint8_t I2S_BCLK_PIN = 12;
constexpr uint8_t I2S_LRCLK_PIN = 13;
constexpr uint8_t I2S_DOUT_PIN = 14;
constexpr uint32_t I2S_SAMPLE_RATE = 8000;
constexpr size_t AUDIO_FRAMES_PER_CHUNK = 128;
constexpr uint32_t TEST_TONE_SAMPLE_COUNT = I2S_SAMPLE_RATE / 2;
constexpr int16_t TEST_TONE_AMPLITUDE = 6000;
constexpr uint8_t DEFAULT_VOLUME_PERCENT = 60;

I2SClass audioI2S;
const int8_t* currentClipSamples = nullptr;
uint32_t currentClipSampleCount = 0;
uint32_t currentSamplePosition = 0;
uint8_t currentVolumePercent = DEFAULT_VOLUME_PERCENT;
bool audioReady = false;
bool playbackActive = false;
bool testToneActive = false;
TaskHandle_t musicTaskHandle = nullptr;
volatile bool musicPlaybackActive = false;
volatile bool musicStopRequested = false;

void startPlayback(const int8_t* samples, uint32_t sampleCount,
                   bool isTestTone) {
  currentClipSamples = samples;
  currentClipSampleCount = sampleCount;
  currentSamplePosition = 0;
  testToneActive = isTestTone;
  playbackActive = sampleCount > 0;
}

void musicTask(void* parameter) {
  musicPlaybackActive = true;
  Serial.println(F("Dang phat Until You."));
  HMP3Decoder decoder = MP3InitDecoder();
  bool decodeFailed = decoder == nullptr;
  bool txConfigured = false;

  if (!decodeFailed) {
    const uint8_t* readPtr = RobotAudio::MusicAssets::UNTIL_YOU_MP3;
    int bytesAvailable =
        static_cast<int>(RobotAudio::MusicAssets::UNTIL_YOU_MP3_SIZE);
    int16_t outputBuffer[MAX_NCHAN * MAX_NGRAN * MAX_NSAMP];

    while (!musicStopRequested && bytesAvailable > 0) {
      const int offset = MP3FindSyncWord(
          const_cast<uint8_t*>(readPtr), bytesAvailable);
      if (offset < 0) break;
      readPtr += offset;
      bytesAvailable -= offset;

      unsigned char* decodePtr = const_cast<unsigned char*>(readPtr);
      const int previousBytesAvailable = bytesAvailable;
      const int decodeResult = MP3Decode(
          decoder, &decodePtr, &bytesAvailable, outputBuffer, 0);
      if (decodeResult != 0) {
        Serial.printf("Loi giai ma MP3: %d tai offset %u.\n",
                      decodeResult,
                      static_cast<unsigned int>(
                          decodePtr - RobotAudio::MusicAssets::UNTIL_YOU_MP3));
        decodeFailed = true;
        break;
      }

      if (decodePtr <= readPtr || bytesAvailable >= previousBytesAvailable) {
        Serial.println(F("Loi giai ma MP3: decoder khong tien."));
        decodeFailed = true;
        break;
      }

      MP3FrameInfo frameInfo;
      MP3GetLastFrameInfo(decoder, &frameInfo);
      if (!txConfigured) {
        const bool configured = audioI2S.configureTX(
            frameInfo.samprate, I2S_DATA_BIT_WIDTH_16BIT,
            frameInfo.nChans == 2 ? I2S_SLOT_MODE_STEREO
                                  : I2S_SLOT_MODE_MONO);
        if (!configured) {
          Serial.printf("Loi cau hinh I2S cho MP3: %d.\n",
                        audioI2S.lastError());
          decodeFailed = true;
          break;
        }
        txConfigured = true;
        Serial.printf("MP3: %u Hz, %u kenh, %u-bit.\n",
                      static_cast<unsigned int>(frameInfo.samprate),
                      static_cast<unsigned int>(frameInfo.nChans),
                      static_cast<unsigned int>(frameInfo.bitsPerSample));
      }

      const size_t outputCount =
          static_cast<size_t>(frameInfo.outputSamps);
      for (size_t index = 0; index < outputCount; ++index) {
        outputBuffer[index] = static_cast<int16_t>(
            static_cast<int32_t>(outputBuffer[index]) *
            currentVolumePercent / 100);
      }
      const size_t byteCount = outputCount * sizeof(int16_t);
      if (audioI2S.write(outputBuffer, byteCount) != byteCount) {
        Serial.printf("Loi ghi MP3 I2S: ma %d.\n", audioI2S.lastError());
        decodeFailed = true;
        break;
      }
      readPtr = decodePtr;
    }

    MP3FreeDecoder(decoder);
  }

  audioI2S.configureTX(I2S_SAMPLE_RATE, I2S_DATA_BIT_WIDTH_16BIT,
                       I2S_SLOT_MODE_STEREO);
  if (decodeFailed) {
    Serial.println(F("Loi: phat Until You that bai."));
  } else if (!musicStopRequested) {
    Serial.println(F("Da phat het Until You."));
  }
  if (!musicStopRequested) {
    Serial.println(F("Ket thuc phat nhac."));
  }
  musicPlaybackActive = false;
  musicStopRequested = false;
  musicTaskHandle = nullptr;
  vTaskDelete(nullptr);
}

}  // namespace

namespace RobotAudio {

bool begin() {
  audioI2S.setPins(I2S_BCLK_PIN, I2S_LRCLK_PIN, I2S_DOUT_PIN);
  audioReady = audioI2S.begin(I2S_MODE_STD, I2S_SAMPLE_RATE,
                              I2S_DATA_BIT_WIDTH_16BIT,
                              I2S_SLOT_MODE_STEREO);
  if (!audioReady) {
    Serial.printf("Loi: khoi tao I2S that bai (ma %d).\n",
                  audioI2S.lastError());
    return false;
  }

  Serial.printf("I2S san sang: BCLK GPIO%u, LRCLK GPIO%u, DIN GPIO%u.\n",
                I2S_BCLK_PIN, I2S_LRCLK_PIN, I2S_DOUT_PIN);
  return true;
}

void playExpression(uint8_t expressionIndex) {
  if (!audioReady) {
    Serial.println(F("Loi: I2S chua san sang, khong the phat cau noi."));
    return;
  }
  if (expressionIndex >= RobotAudio::Assets::EXPRESSION_COUNT) {
    Serial.printf("Loi: chi so cau noi khong hop le: %u.\n",
                  expressionIndex);
    return;
  }

  const RobotAudio::Assets::Clip* clip =
      &RobotAudio::Assets::EXPRESSION_CLIPS[expressionIndex];
  const int8_t* samples =
      static_cast<const int8_t*>(pgm_read_ptr(&clip->samples));
  const uint32_t sampleCount = pgm_read_dword(&clip->sampleCount);
  if (musicPlaybackActive) musicStopRequested = true;
  startPlayback(samples, sampleCount, false);
}

void playTestTone() {
  if (!audioReady) {
    Serial.println(F("Loi: I2S chua san sang, khong the phat am bao."));
    return;
  }

  if (musicPlaybackActive) musicStopRequested = true;
  startPlayback(nullptr, TEST_TONE_SAMPLE_COUNT, true);
  Serial.println(F("Dang phat am bao test 500 Hz trong 0.5 giay."));
}

void playMusic() {
  if (!audioReady) {
    Serial.println(F("Loi: I2S chua san sang, khong the phat nhac."));
    return;
  }
  if (musicPlaybackActive) {
    Serial.println(F("Until You dang phat."));
    return;
  }

  playbackActive = false;
  musicStopRequested = false;
  musicPlaybackActive = true;
  const BaseType_t started = xTaskCreatePinnedToCore(
      musicTask, "mini_bot_music", 8192, nullptr, 2,
      &musicTaskHandle, 1);
  if (started != pdPASS) {
    musicTaskHandle = nullptr;
    musicPlaybackActive = false;
    Serial.println(F("Loi: khong the tao task phat nhac."));
  }
}

void stopMusic() {
  musicStopRequested = true;
  Serial.println(F("Dang dung nhac sau frame hien tai."));
}

bool isMusicPlaying() {
  return musicPlaybackActive;
}

void setVolumePercent(uint8_t volume) {
  currentVolumePercent = volume;
}

uint8_t volumePercent() {
  return currentVolumePercent;
}

void handle() {
  if (!playbackActive || musicPlaybackActive) return;

  uint32_t remainingSamples =
      currentClipSampleCount - currentSamplePosition;
  size_t frameCount = AUDIO_FRAMES_PER_CHUNK;
  if (remainingSamples < frameCount) {
    frameCount = remainingSamples;
  }

  int16_t stereoFrames[AUDIO_FRAMES_PER_CHUNK * 2];
  for (size_t frame = 0; frame < frameCount; ++frame) {
    int16_t sample;
    if (testToneActive) {
      sample = ((currentSamplePosition + frame) % 16 < 8)
                   ? TEST_TONE_AMPLITUDE
                   : -TEST_TONE_AMPLITUDE;
    } else {
      const int8_t sourceSample = static_cast<int8_t>(
          pgm_read_byte(currentClipSamples + currentSamplePosition + frame));
      sample = static_cast<int16_t>(sourceSample) * 256;
    }

    sample = static_cast<int16_t>(
        static_cast<int32_t>(sample) * currentVolumePercent / 100);
    stereoFrames[frame * 2] = sample;
    stereoFrames[frame * 2 + 1] = sample;
  }

  const size_t byteCount = frameCount * 2 * sizeof(int16_t);
  const size_t bytesWritten = audioI2S.write(stereoFrames, byteCount);
  if (bytesWritten != byteCount) {
    Serial.printf("Loi phat I2S: ghi duoc %u/%u byte (ma %d).\n",
                  static_cast<unsigned int>(bytesWritten),
                  static_cast<unsigned int>(byteCount),
                  audioI2S.lastError());
    playbackActive = false;
    return;
  }

  currentSamplePosition += static_cast<uint32_t>(frameCount);
  if (currentSamplePosition >= currentClipSampleCount) {
    playbackActive = false;
  }
}

}  // namespace RobotAudio
