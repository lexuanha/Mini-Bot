@echo off
setlocal

set "UPLOAD_MODE=%~1"
if "%UPLOAD_MODE%"=="" set "UPLOAD_MODE=usb"
set "UPLOAD_TARGET=%~2"

set "PLATFORMIO=%USERPROFILE%\.platformio\penv\Scripts\platformio.exe"
if not exist "%PLATFORMIO%" (
    echo ERROR: PlatformIO was not found at "%PLATFORMIO%".
    exit /b 1
)

pushd "%~dp0"

if /I "%UPLOAD_MODE%"=="usb" goto usb
if /I "%UPLOAD_MODE%"=="ota" goto ota
echo Usage: build_upload.bat [usb COMx^|ota IP_ADDRESS]
popd
exit /b 2

:usb
if "%UPLOAD_TARGET%"=="" set "UPLOAD_TARGET=COM13"
"%PLATFORMIO%" run -e usb
if errorlevel 1 goto failed
"%PLATFORMIO%" run -e usb --target upload --upload-port "%UPLOAD_TARGET%"
if errorlevel 1 goto failed
echo Build and USB upload completed successfully on %UPLOAD_TARGET%.
goto success

:ota
if "%UPLOAD_TARGET%"=="" (
    set "UPLOAD_TARGET=192.168.31.63"
)
"%PLATFORMIO%" run -e ota
if errorlevel 1 goto failed
"%PLATFORMIO%" run -e ota --target upload --upload-port "%UPLOAD_TARGET%"
if errorlevel 1 goto failed
echo Build and OTA upload completed successfully to %UPLOAD_TARGET%.
goto success

:success
popd
exit /b 0

:failed
set "RESULT=%ERRORLEVEL%"
popd
exit /b %RESULT%
