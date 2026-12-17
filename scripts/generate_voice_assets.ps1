param(
    [Parameter(Mandatory = $true)]
    [string]$OutputDirectory
)

$ErrorActionPreference = "Stop"
Add-Type -AssemblyName System.Speech

$phrases = @(
    @{ Name = "angry"; Text = "Hey! Please be nice." },
    @{ Name = "kiss"; Text = "Sending you a kiss!" },
    @{ Name = "relaxed"; Text = "Take it easy." },
    @{ Name = "heart_tongue"; Text = "You make me silly!" },
    @{ Name = "laughing"; Text = "That is so funny!" },
    @{ Name = "sad"; Text = "I feel a little sad." },
    @{ Name = "heart_eyes"; Text = "I love you!" },
    @{ Name = "bandaged"; Text = "Ouch! I need a little rest." },
    @{ Name = "drooling"; Text = "That looks delicious!" },
    @{ Name = "waving"; Text = "Hello there!" },
    @{ Name = "grinning"; Text = "Great to see you!" },
    @{ Name = "cool"; Text = "Too cool!" },
    @{ Name = "smiling"; Text = "Have a nice day!" },
    @{ Name = "surprised"; Text = "Wow! I did not expect that!" },
    @{ Name = "tearful_laugh"; Text = "I am laughing so hard!" },
    @{ Name = "frowning"; Text = "Hmm, I am not sure about that." }
)

$synthesizer = New-Object System.Speech.Synthesis.SpeechSynthesizer
$englishVoice = $synthesizer.GetInstalledVoices() |
    Where-Object { $_.VoiceInfo.Culture.Name -eq "en-US" } |
    Select-Object -First 1
if ($null -eq $englishVoice) {
    $synthesizer.Dispose()
    throw "No offline en-US voice is installed for Windows SAPI."
}

New-Item -ItemType Directory -Force -Path $OutputDirectory | Out-Null
$synthesizer.SelectVoice($englishVoice.VoiceInfo.Name)
$format = New-Object System.Speech.AudioFormat.SpeechAudioFormatInfo(
    16000,
    [System.Speech.AudioFormat.AudioBitsPerSample]::Sixteen,
    [System.Speech.AudioFormat.AudioChannel]::Mono
)

try {
    foreach ($phrase in $phrases) {
        $outputPath = Join-Path $OutputDirectory "$($phrase.Name).wav"
        $synthesizer.SetOutputToWaveFile($outputPath, $format)
        $synthesizer.Speak($phrase.Text)
        $synthesizer.SetOutputToNull()
    }
}
finally {
    $synthesizer.Dispose()
}

Write-Output "Generated 16 offline English voice clips with $($englishVoice.VoiceInfo.Name)."
