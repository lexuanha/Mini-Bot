#include "RobotControl.h"

#include <Arduino.h>
#include <WebServer.h>
#include <WiFi.h>

#include "RobotAudio.h"
#include "RobotMovement.h"

namespace {

constexpr int16_t SERIAL_MOTOR_SPEED = 160;
constexpr char CONTROL_AP_SSID[] = "Mini-Bot";
constexpr char CONTROL_AP_PASSWORD[] = "minibot@";

WebServer controlServer(80);
bool webControlReady = false;
uint8_t expressionCount = 0;
uint8_t selectedExpression = 0;
bool automaticExpressionMode = true;
bool expressionRequestPending = false;

const char CONTROL_PAGE[] PROGMEM = R"HTML(<!doctype html>
<html lang="vi">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
  <meta name="theme-color" content="#e8eee8">
  <title>Mini Bot | Điều khiển</title>
  <style>
    :root {
      color-scheme: light;
      --paper: #e8eee8;
      --ink: #172724;
      --muted: #64736d;
      --line: #c4d0c8;
      --green: #136c58;
      --green-dark: #0b493d;
      --orange: #e66c3b;
      --white: #f9fbf8;
    }
    * { box-sizing: border-box; }
    body {
      min-height: 100vh;
      margin: 0;
      color: var(--ink);
      background-color: var(--paper);
      background-image: linear-gradient(rgba(23,39,36,.035) 1px, transparent 1px),
                        linear-gradient(90deg, rgba(23,39,36,.035) 1px, transparent 1px);
      background-size: 24px 24px;
      font-family: "Trebuchet MS", "Segoe UI", sans-serif;
    }
    main {
      width: min(100% - 28px, 480px);
      margin: 0 auto;
      padding: max(24px, env(safe-area-inset-top)) 0 max(24px, env(safe-area-inset-bottom));
    }
    header {
      display: flex;
      align-items: center;
      justify-content: space-between;
      padding: 8px 2px 22px;
      border-bottom: 1px solid var(--line);
    }
    .brand { display: flex; align-items: center; gap: 12px; }
    .mark {
      display: grid;
      width: 42px;
      aspect-ratio: 1;
      place-items: center;
      color: var(--white);
      background: var(--green-dark);
      border-radius: 12px 12px 12px 4px;
      font-size: 20px;
      font-weight: 800;
    }
    .eyebrow { color: var(--muted); font-size: 11px; font-weight: 800; }
    h1 { margin: 2px 0 0; font-size: 21px; line-height: 1.1; }
    .status { display: flex; align-items: center; gap: 7px; color: var(--muted); font-size: 12px; }
    .lamp { width: 9px; height: 9px; border-radius: 50%; background: #8c9a92; }
    .lamp.live { background: #28a879; box-shadow: 0 0 0 4px rgba(40,168,121,.14); }
    .section-head { display: flex; align-items: baseline; justify-content: space-between; margin: 22px 2px 12px; }
    h2 { margin: 0; font-size: 14px; }
    #direction { color: var(--muted); font-size: 12px; }
    .pad {
      display: grid;
      grid-template-columns: repeat(3, minmax(0, 1fr));
      gap: 10px;
      padding: 12px;
      background: rgba(249,251,248,.72);
      border: 1px solid var(--line);
      border-radius: 18px;
      box-shadow: 0 12px 28px rgba(23,39,36,.07);
      touch-action: none;
      user-select: none;
    }
    button { font: inherit; -webkit-tap-highlight-color: transparent; }
    .move, .stop {
      display: grid;
      min-width: 0;
      aspect-ratio: 1.12;
      place-items: center;
      border: 1px solid var(--line);
      border-radius: 12px;
      cursor: pointer;
      touch-action: none;
      user-select: none;
      transition: transform 90ms ease, background 90ms ease, color 90ms ease;
    }
    .move { color: var(--green-dark); background: var(--white); font-size: 30px; }
    .move:active, .move.active { color: white; background: var(--green); transform: scale(.96); }
    .stop { color: white; background: var(--orange); border-color: var(--orange); font-size: 24px; font-weight: 800; }
    .stop:active { background: #bf4822; transform: scale(.96); }
    .speed-row { display: flex; align-items: center; justify-content: space-between; margin: 24px 2px 8px; }
    .speed-row label { font-size: 14px; font-weight: 700; }
    #speed-value { color: var(--green-dark); font-variant-numeric: tabular-nums; font-weight: 800; }
    .volume-row { display: flex; align-items: center; justify-content: space-between; margin: 22px 2px 8px; }
    .volume-row label { font-size: 14px; font-weight: 700; }
    #volume-value { color: var(--green-dark); font-variant-numeric: tabular-nums; font-weight: 800; }
    input[type="range"] { width: 100%; margin: 8px 0 0; accent-color: var(--green); }
    .scale { display: flex; justify-content: space-between; margin-top: 7px; color: var(--muted); font-size: 11px; }
    .music-field { display: grid; grid-template-columns: 1fr 1fr; gap: 8px; margin: 22px 2px 0; }
    .music-button { min-height: 44px; color: var(--green-dark); background: var(--white); border: 1px solid var(--line); border-radius: 10px; font-weight: 800; cursor: pointer; }
    .music-button.primary { color: white; background: var(--green); border-color: var(--green); }
    .music-button.stop { color: white; background: var(--orange); border-color: var(--orange); }
    .expression-field { margin: 22px 2px 0; }
    .expression-heading { display: flex; align-items: center; justify-content: space-between; }
    .expression-heading > span { font-size: 14px; font-weight: 700; }
    #expression-auto { display: flex; align-items: center; gap: 7px; min-height: 36px; padding: 0 10px; color: var(--green-dark); background: var(--white); border: 1px solid var(--line); border-radius: 8px; font-size: 13px; font-weight: 700; cursor: pointer; }
    #expression-auto.active { color: white; background: var(--green); border-color: var(--green); }
    .expression-grid { display: grid; grid-template-columns: repeat(4, minmax(0, 1fr)); gap: 8px; margin-top: 10px; }
    .expression-icon { display: grid; width: 56px; aspect-ratio: 1; justify-self: center; place-items: center; padding: 0; color: var(--ink); background: var(--white); border: 1px solid var(--line); border-radius: 8px; font-size: 27px; cursor: pointer; }
    .expression-icon[aria-pressed="true"] { background: #d7e9df; border: 2px solid var(--green); }
    footer { display: flex; justify-content: space-between; margin-top: 24px; padding-top: 12px; border-top: 1px solid var(--line); color: var(--muted); font-size: 11px; }
    @media (max-width: 360px) {
      main { width: min(100% - 20px, 480px); }
      .pad { gap: 7px; padding: 9px; }
      .move, .stop { border-radius: 10px; }
      .expression-icon { width: 50px; }
    }
  </style>
</head>
<body>
  <main>
    <header>
      <div class="brand">
        <div class="mark" aria-hidden="true">M</div>
        <div><div class="eyebrow">MINI BOT / DRIVE</div><h1>Điều khiển</h1></div>
      </div>
      <div class="status"><span class="lamp live" id="lamp"></span><span id="status">Sẵn sàng</span></div>
    </header>
    <div class="section-head"><h2>Hướng di chuyển</h2><span id="direction">Dừng</span></div>
    <section class="pad" aria-label="Bàn phím điều hướng">
      <button class="move" data-x="-1" data-y="1" aria-label="Tiến và rẽ trái">↖</button>
      <button class="move" data-x="0" data-y="1" aria-label="Tiến">↑</button>
      <button class="move" data-x="1" data-y="1" aria-label="Tiến và rẽ phải">↗</button>
      <button class="move" data-x="-1" data-y="0" aria-label="Quay trái">←</button>
      <button class="stop" id="stop" aria-label="Dừng khẩn cấp">■</button>
      <button class="move" data-x="1" data-y="0" aria-label="Quay phải">→</button>
      <button class="move" data-x="-1" data-y="-1" aria-label="Lùi và rẽ trái">↙</button>
      <button class="move" data-x="0" data-y="-1" aria-label="Lùi">↓</button>
      <button class="move" data-x="1" data-y="-1" aria-label="Lùi và rẽ phải">↘</button>
    </section>
    <div class="speed-row"><label for="speed">Tốc độ</label><span id="speed-value">160</span></div>
    <input id="speed" type="range" min="40" max="255" value="160" aria-label="Tốc độ motor">
    <div class="scale"><span>Chậm</span><span>Nhanh</span></div>
    <div class="volume-row"><label for="volume">Âm lượng</label><span id="volume-value">60%</span></div>
    <input id="volume" type="range" min="0" max="100" value="60" aria-label="Âm lượng loa">
    <div class="scale"><span>Tắt</span><span>Lớn</span></div>
    <div class="music-field" aria-label="Phát nhạc">
      <button id="music-play" class="music-button primary" type="button">♫ Until You</button>
      <button id="music-stop" class="music-button stop" type="button">■ Dừng nhạc</button>
    </div>
    <div class="expression-field">
      <div class="expression-heading">
        <span>Biểu cảm</span>
        <button id="expression-auto" type="button" aria-pressed="false" title="Bật tự động luân phiên"><span aria-hidden="true">↻</span><span>Tự động</span></button>
      </div>
      <div class="expression-grid" role="group" aria-label="Chọn biểu cảm">
        <button class="expression-icon" type="button" data-index="0" aria-label="Bực mình" title="Bực mình" aria-pressed="false">🤬</button>
        <button class="expression-icon" type="button" data-index="1" aria-label="Hôn" title="Hôn" aria-pressed="false">😘</button>
        <button class="expression-icon" type="button" data-index="2" aria-label="Thư giãn" title="Thư giãn" aria-pressed="false">😌</button>
        <button class="expression-icon" type="button" data-index="3" aria-label="Mắt tim, lè lưỡi" title="Mắt tim, lè lưỡi" aria-pressed="false">😛</button>
        <button class="expression-icon" type="button" data-index="4" aria-label="Cười lớn" title="Cười lớn" aria-pressed="false">😂</button>
        <button class="expression-icon" type="button" data-index="5" aria-label="Buồn" title="Buồn" aria-pressed="false">😢</button>
        <button class="expression-icon" type="button" data-index="6" aria-label="Mắt trái tim" title="Mắt trái tim" aria-pressed="false">😍</button>
        <button class="expression-icon" type="button" data-index="7" aria-label="Băng bó" title="Băng bó" aria-pressed="false">🤕</button>
        <button class="expression-icon" type="button" data-index="8" aria-label="Chảy dãi" title="Chảy dãi" aria-pressed="false">🤤</button>
        <button class="expression-icon" type="button" data-index="9" aria-label="Vẫy tay" title="Vẫy tay" aria-pressed="false">👋</button>
        <button class="expression-icon" type="button" data-index="10" aria-label="Cười toe" title="Cười toe" aria-pressed="false">😁</button>
        <button class="expression-icon" type="button" data-index="11" aria-label="Ngầu" title="Ngầu" aria-pressed="false">😎</button>
        <button class="expression-icon" type="button" data-index="12" aria-label="Mỉm cười" title="Mỉm cười" aria-pressed="false">😊</button>
        <button class="expression-icon" type="button" data-index="13" aria-label="Ngạc nhiên" title="Ngạc nhiên" aria-pressed="false">😲</button>
        <button class="expression-icon" type="button" data-index="14" aria-label="Cười ra nước mắt" title="Cười ra nước mắt" aria-pressed="false">🥹</button>
        <button class="expression-icon" type="button" data-index="15" aria-label="Cau có" title="Cau có" aria-pressed="false">😠</button>
      </div>
    </div>
    <footer><span>MINI BOT</span><span>ESP32 · MX1508</span></footer>
  </main>
  <script>
    const buttons = document.querySelectorAll(".move");
    const speedSlider = document.querySelector("#speed");
    const speedValue = document.querySelector("#speed-value");
    const volumeSlider = document.querySelector("#volume");
    const volumeValue = document.querySelector("#volume-value");
    const musicPlayButton = document.querySelector("#music-play");
    const musicStopButton = document.querySelector("#music-stop");
    const directionLabel = document.querySelector("#direction");
    const statusLabel = document.querySelector("#status");
    const lamp = document.querySelector("#lamp");
    const expressionButtons = document.querySelectorAll(".expression-icon");
    const expressionAutoButton = document.querySelector("#expression-auto");
    let activeButton = null;
    let heartbeat = null;
    let requestQueue = Promise.resolve();

    function request(path) {
      requestQueue = requestQueue.then(() => fetch(path, { cache: "no-store" }))
        .then(response => {
          if (!response.ok) throw new Error("HTTP " + response.status);
          lamp.classList.add("live");
          statusLabel.textContent = "Sẵn sàng";
        })
        .catch(() => {
          lamp.classList.remove("live");
          statusLabel.textContent = "Mất kết nối";
        });
    }

    function updateDrive(button) {
      const x = Number(button.dataset.x);
      const y = Number(button.dataset.y);
      const turn = y === 0 ? x : x * 0.45;
      let left = y + turn;
      let right = y - turn;
      const scale = Number(speedSlider.value) / Math.max(1, Math.abs(left), Math.abs(right));
      left = Math.round(left * scale);
      right = Math.round(right * scale);
      const label = button.getAttribute("aria-label");
      directionLabel.textContent = label;
      request(`/api/drive?left=${left}&right=${right}`);
    }

    function stopDrive() {
      if (heartbeat !== null) clearInterval(heartbeat);
      heartbeat = null;
      if (activeButton) activeButton.classList.remove("active");
      activeButton = null;
      directionLabel.textContent = "Dừng";
      request("/api/stop");
    }

    buttons.forEach(button => {
      button.addEventListener("pointerdown", event => {
        event.preventDefault();
        if (activeButton && activeButton !== button) activeButton.classList.remove("active");
        if (heartbeat !== null) clearInterval(heartbeat);
        activeButton = button;
        button.classList.add("active");
        button.setPointerCapture(event.pointerId);
        updateDrive(button);
        heartbeat = setInterval(() => updateDrive(button), 200);
      });
      button.addEventListener("pointerup", stopDrive);
      button.addEventListener("pointercancel", stopDrive);
      button.addEventListener("lostpointercapture", stopDrive);
    });

    document.querySelector("#stop").addEventListener("pointerdown", event => {
      event.preventDefault();
      stopDrive();
    });
    speedSlider.addEventListener("input", () => {
      speedValue.textContent = speedSlider.value;
      if (activeButton) updateDrive(activeButton);
    });
    volumeSlider.addEventListener("input", () => {
      volumeValue.textContent = `${volumeSlider.value}%`;
    });
    volumeSlider.addEventListener("change", () => {
      request(`/api/volume?value=${volumeSlider.value}`);
    });
    musicPlayButton.addEventListener("click", () => {
      request("/api/music/play");
    });
    musicStopButton.addEventListener("click", () => {
      request("/api/music/stop");
    });
    function setExpressionSelection(automatic, expressionIndex) {
      expressionAutoButton.classList.toggle("active", automatic);
      expressionAutoButton.setAttribute("aria-pressed", String(automatic));
      expressionButtons.forEach(button => {
        button.setAttribute(
          "aria-pressed",
          String(!automatic && Number(button.dataset.index) === expressionIndex)
        );
      });
    }

    expressionAutoButton.addEventListener("click", () => {
      setExpressionSelection(true, -1);
      request("/api/expression/auto");
    });
    expressionButtons.forEach(button => {
      button.addEventListener("click", () => {
        const expressionIndex = Number(button.dataset.index);
        setExpressionSelection(false, expressionIndex);
        request(`/api/expression?index=${expressionIndex}`);
      });
    });
    fetch("/api/state", { cache: "no-store" })
      .then(response => response.json())
      .then(state => {
        setExpressionSelection(state.automatic, state.expression);
        volumeSlider.value = state.volume;
        volumeValue.textContent = `${state.volume}%`;
      })
      .catch(() => {
        lamp.classList.remove("live");
        statusLabel.textContent = "Mất kết nối";
      });
    window.addEventListener("blur", stopDrive);
    document.addEventListener("visibilitychange", () => {
      if (document.hidden) stopDrive();
    });
  </script>
</body>
</html>)HTML";

void beginWebControl() {
  controlServer.on("/", HTTP_GET, []() {
    controlServer.send_P(200, "text/html; charset=utf-8", CONTROL_PAGE);
  });
  controlServer.on("/api/state", HTTP_GET, []() {
    char state[96];
    snprintf(state, sizeof(state),
             "{\"automatic\":%s,\"expression\":%u,\"volume\":%u,\"music\":%s}",
             automaticExpressionMode ? "true" : "false",
             static_cast<unsigned int>(selectedExpression),
             static_cast<unsigned int>(RobotAudio::volumePercent()),
             RobotAudio::isMusicPlaying() ? "true" : "false");
    controlServer.send(200, "application/json", state);
  });
  controlServer.on("/api/volume", HTTP_GET, []() {
    if (!controlServer.hasArg("value")) {
      controlServer.send(400, "text/plain", "Missing volume value");
      return;
    }

    const long requestedVolume = controlServer.arg("value").toInt();
    if (requestedVolume < 0 || requestedVolume > 100) {
      controlServer.send(400, "text/plain", "Volume out of range");
      return;
    }

    RobotAudio::setVolumePercent(static_cast<uint8_t>(requestedVolume));
    controlServer.send(204, "text/plain", "");
  });
  controlServer.on("/api/music/play", HTTP_GET, []() {
    RobotAudio::playMusic();
    controlServer.send(204, "text/plain", "");
  });
  controlServer.on("/api/music/stop", HTTP_GET, []() {
    RobotAudio::stopMusic();
    controlServer.send(204, "text/plain", "");
  });
  controlServer.on("/api/expression", HTTP_GET, []() {
    if (!controlServer.hasArg("index")) {
      controlServer.send(400, "text/plain", "Missing expression index");
      return;
    }
    const long requestedExpression = controlServer.arg("index").toInt();
    if (requestedExpression < 0 || requestedExpression >= expressionCount) {
      controlServer.send(400, "text/plain", "Expression index out of range");
      return;
    }

    selectedExpression = static_cast<uint8_t>(requestedExpression);
    automaticExpressionMode = false;
    expressionRequestPending = true;
    controlServer.send(204, "text/plain", "");
  });
  controlServer.on("/api/expression/auto", HTTP_GET, []() {
    automaticExpressionMode = true;
    expressionRequestPending = true;
    controlServer.send(204, "text/plain", "");
  });
  controlServer.on("/api/drive", HTTP_GET, []() {
    if (!RobotMovement::isReady()) {
      controlServer.send(503, "text/plain", "Motor control unavailable");
      return;
    }
    if (!controlServer.hasArg("left") || !controlServer.hasArg("right")) {
      controlServer.send(400, "text/plain", "Missing wheel speeds");
      return;
    }

    const long leftSpeed = controlServer.arg("left").toInt();
    const long rightSpeed = controlServer.arg("right").toInt();
    if (leftSpeed < -255 || leftSpeed > 255 ||
        rightSpeed < -255 || rightSpeed > 255) {
      controlServer.send(400, "text/plain", "Wheel speed out of range");
      return;
    }

    RobotMovement::drive(static_cast<int16_t>(leftSpeed),
                         static_cast<int16_t>(rightSpeed));
    controlServer.send(204, "text/plain", "");
  });
  controlServer.on("/api/stop", HTTP_GET, []() {
    RobotMovement::stop();
    controlServer.send(204, "text/plain", "");
  });
  controlServer.onNotFound([]() {
    controlServer.send(404, "text/plain", "Not found");
  });
  controlServer.begin();
  webControlReady = true;
  Serial.printf("Web dieu khien AP san sang: http://%s/\n",
                WiFi.softAPIP().toString().c_str());
}

void handleSerialCommand(char command) {
  if (command >= 'a' && command <= 'z') command -= ('a' - 'A');
  if (command == 'T') {
    RobotAudio::playTestTone();
    return;
  }
  if (!RobotMovement::isReady()) {
    Serial.println(F("Dieu khien motor khong san sang."));
    return;
  }

  switch (command) {
    case 'W':
      RobotMovement::drive(SERIAL_MOTOR_SPEED, SERIAL_MOTOR_SPEED);
      Serial.println(F("Tien trong toi da 1 giay."));
      break;
    case 'S':
      RobotMovement::drive(-SERIAL_MOTOR_SPEED, -SERIAL_MOTOR_SPEED);
      Serial.println(F("Lui trong toi da 1 giay."));
      break;
    case 'A':
      RobotMovement::drive(-SERIAL_MOTOR_SPEED, SERIAL_MOTOR_SPEED);
      Serial.println(F("Quay trai trong toi da 1 giay."));
      break;
    case 'D':
      RobotMovement::drive(SERIAL_MOTOR_SPEED, -SERIAL_MOTOR_SPEED);
      Serial.println(F("Quay phai trong toi da 1 giay."));
      break;
    case 'X':
      RobotMovement::stop();
      Serial.println(F("Da dung motor."));
      break;
    default:
      Serial.println(F("Lenh: W/S/A/D di chuyen, X dung, T test loa."));
      break;
  }
}

void handleSerial() {
  while (Serial.available() > 0) {
    const char input = static_cast<char>(Serial.read());
    if (input == '\r' || input == '\n' || input == ' ') continue;
    handleSerialCommand(input);
  }
}

}  // namespace

namespace RobotControl {

void begin(uint8_t availableExpressions) {
  expressionCount = availableExpressions;
  WiFi.mode(WIFI_AP_STA);

  if (WiFi.softAP(CONTROL_AP_SSID, CONTROL_AP_PASSWORD)) {
    Serial.printf("Wi-Fi truc tiep: SSID %s, mat khau %s, IP %s\n",
                  CONTROL_AP_SSID, CONTROL_AP_PASSWORD,
                  WiFi.softAPIP().toString().c_str());
    beginWebControl();
  } else {
    Serial.println(F("Loi: khong khoi tao duoc Wi-Fi AP dieu khien."));
  }
  Serial.println(F("Serial: W/S/A/D di chuyen, X dung, T test loa."));
}

void handle() {
  if (webControlReady) controlServer.handleClient();
  handleSerial();
}

bool takeExpressionRequest(uint8_t& expressionIndex, bool& automaticMode) {
  if (!expressionRequestPending) return false;

  expressionIndex = selectedExpression;
  automaticMode = automaticExpressionMode;
  expressionRequestPending = false;
  return true;
}

}  // namespace RobotControl