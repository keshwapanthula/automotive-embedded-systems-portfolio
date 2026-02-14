REM S32K312 Bootloader - J-Link Command Line Flashing Script
REM This script uses J-Link Commander to flash the bootloader

@echo off
echo ============================================
echo S32K312 Bootloader - J-Link Flash Script
echo ============================================

REM Check if bootloader files exist
if not exist "build\Simple_Bootloader.hex" (
    echo Error: Bootloader HEX file not found!
    echo Please run build_bootloader.bat first
    pause
    exit /b 1
)

REM Check if J-Link is installed
where JLink.exe >nul 2>nul
if errorlevel 1 (
    echo Error: J-Link not found in PATH
    echo Please install J-Link Software from SEGGER website
    echo Expected location: C:\Program Files\SEGGER\JLink\JLink.exe
    pause
    exit /b 1
)

echo Creating J-Link script...

REM Create J-Link script file
echo r > flash_bootloader.jlink
echo h >> flash_bootloader.jlink
echo erase >> flash_bootloader.jlink
echo loadfile build\Simple_Bootloader.hex >> flash_bootloader.jlink
echo r >> flash_bootloader.jlink
echo g >> flash_bootloader.jlink
echo qc >> flash_bootloader.jlink

echo.
echo J-Link script created: flash_bootloader.jlink
echo.
echo Contents:
echo ----------------------------------------
type flash_bootloader.jlink
echo ----------------------------------------
echo.

echo Starting J-Link flash process...
echo.

REM Execute J-Link with the script
JLink.exe -device S32K312 -if SWD -speed 4000 -autoconnect 1 -CommanderScript flash_bootloader.jlink

if errorlevel 1 (
    echo.
    echo Error: J-Link flash operation failed!
    echo.
    echo Troubleshooting:
    echo 1. Check USB connection to S32K312 EVB
    echo 2. Verify OpenSDA firmware is up to date
    echo 3. Try different USB port
    echo 4. Check if another debugger is connected
    pause
    exit /b 1
) else (
    echo.
    echo ============================================
    echo SUCCESS: Bootloader flashed successfully!
    echo ============================================
    echo.
    echo Testing Instructions:
    echo 1. Press Reset button on EVB
    echo 2. Observe LED behavior:
    echo    - Blue blink: Checking application
    echo    - Yellow flash: No application (expected)
    echo.
    echo 3. Test bootloader mode:
    echo    - Hold SW2 button and press Reset
    echo    - Red LED should flash slowly
    echo.
)

echo.
echo Cleaning up temporary files...
del flash_bootloader.jlink

pause