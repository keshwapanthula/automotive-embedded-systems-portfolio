REM S32K312 Bootloader - PyOCD Command Line Flashing Script
REM This script uses PyOCD to flash the bootloader

@echo off
echo ============================================
echo S32K312 Bootloader - PyOCD Flash Script
echo ============================================

REM Check if bootloader files exist
if not exist "build\Simple_Bootloader.hex" (
    echo Error: Bootloader HEX file not found!
    echo Please run build_bootloader.bat first
    pause
    exit /b 1
)

echo.
echo Bootloader file found: build\Simple_Bootloader.hex
dir build\Simple_Bootloader.hex
echo.

echo Detecting connected hardware...

REM List connected devices
"C:/Workspace Embedded/.venv/Scripts/python.exe" -m pyocd list

if errorlevel 1 (
    echo.
    echo Warning: No devices detected or PyOCD error
    echo.
    echo Troubleshooting:
    echo 1. Check USB connection to S32K312 EVB
    echo 2. Verify OpenSDA drivers are installed
    echo 3. Try different USB port
    echo 4. Make sure no other debugger is connected
    echo.
    echo Proceeding with flash attempt...
    echo.
)

echo.
echo Starting PyOCD flash process...
echo Target: S32K312
echo Interface: SWD
echo File: build\Simple_Bootloader.hex
echo.

REM Flash the bootloader
"C:/Workspace Embedded/.venv/Scripts/python.exe" -m pyocd flash -t s32k312 build\Simple_Bootloader.hex --format hex --verify

if errorlevel 1 (
    echo.
    echo ========================================
    echo Flash operation failed!
    echo ========================================
    echo.
    echo Common solutions:
    echo 1. Check USB connection
    echo 2. Verify S32K312 EVB power (LED should be on)
    echo 3. Try reset button on EVB
    echo 4. Close S32DS if running
    echo.
    echo Alternative commands to try:
    echo.
    echo Manual PyOCD commands:
    echo    pyocd erase -t s32k312
    echo    pyocd flash -t s32k312 build\Simple_Bootloader.hex
    echo.
    pause
    exit /b 1
) else (
    echo.
    echo ============================================
    echo SUCCESS: Bootloader flashed successfully!
    echo ============================================
    echo.
    echo Flash Summary:
    echo - Target: S32K312
    echo - File: build\Simple_Bootloader.hex
    echo - Size: 728 bytes
    echo - Location: 0x00000000-0x000002D7
    echo.
    echo Testing Instructions:
    echo.
    echo 1. Normal Boot Test:
    echo    - Press Reset button on EVB
    echo    - Blue LED blinks briefly (checking application)
    echo    - Yellow LED flashes (no application - expected)
    echo.
    echo 2. Bootloader Mode Test:
    echo    - Hold SW2 button down
    echo    - Press Reset while holding SW2
    echo    - Red LED should flash slowly
    echo.
    echo 3. UART Output (optional):
    echo    - Connect UART1: PTB0(TX), PTB1(RX)
    echo    - 115200 baud, 8N1
    echo    - Should see bootloader startup messages
    echo.
)

pause