@echo off
REM ============================================================================
REM Flash S32K312 Bootloader using J-Link
REM ============================================================================

echo.
echo ========================================
echo Flashing S32K312 Bootloader via J-Link
echo ========================================
echo.

REM Check if bootloader.bin exists
if not exist build\bootloader.bin (
    echo ERROR: build\bootloader.bin not found!
    echo Please run build_bootloader.bat first
    exit /b 1
)

REM Check if J-Link is available
set JLINK_PATH="C:\Program Files\SEGGER\JLink_V918\JLink.exe"
if not exist %JLINK_PATH% (
    echo ERROR: J-Link not found at %JLINK_PATH%!
    echo Please install J-Link software from: https://www.segger.com/downloads/jlink/
    exit /b 1
)

echo Connecting to S32K312...
echo.

REM Flash using J-Link Commander
%JLINK_PATH% -device S32K312 -if SWD -speed 4000 -CommandFile flash_bootloader.jlink

if %ERRORLEVEL% neq 0 (
    echo.
    echo ERROR: Flashing failed!
    echo.
    echo Troubleshooting:
    echo   1. Check J-Link USB connection
    echo   2. Check SWD connections (SWDIO, SWCLK, GND)
    echo   3. Verify board is powered
    echo   4. Try: %JLINK_PATH% -device S32K312 -if SWD
    exit /b 1
)

echo.
echo ========================================
echo Flashing SUCCESSFUL!
echo ========================================
echo.
echo Next steps:
echo   1. Connect USB-to-UART adapter (PTA2^<-^>RX, PTA3^<-^>TX)
echo   2. Connect PTD15 to GND
echo   3. Reset board
echo   4. Run: python tools\firmware_update.py --port COM3 --file test.bin
echo.
