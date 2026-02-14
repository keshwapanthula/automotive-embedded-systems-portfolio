REM S32K312 Bootloader - OpenOCD Command Line Flashing Script
REM This script uses OpenOCD to flash the bootloader

@echo off
echo ============================================
echo S32K312 Bootloader - OpenOCD Flash Script
echo ============================================

REM Check if bootloader files exist
if not exist "build\Simple_Bootloader.hex" (
    echo Error: Bootloader HEX file not found!
    echo Please run build_bootloader.bat first
    pause
    exit /b 1
)

REM Check if OpenOCD is installed
where openocd.exe >nul 2>nul
if errorlevel 1 (
    echo Error: OpenOCD not found in PATH
    echo Please install OpenOCD and add to PATH
    echo Download from: http://openocd.org/getting-openocd/
    pause
    exit /b 1
)

echo.
echo Starting OpenOCD flash process...
echo Using configuration: flash_openocd.cfg
echo.

REM Execute OpenOCD with our configuration script
openocd -f flash_openocd.cfg

if errorlevel 1 (
    echo.
    echo Error: OpenOCD flash operation failed!
    echo.
    echo Troubleshooting:
    echo 1. Check USB connection to S32K312 EVB
    echo 2. Verify OpenSDA firmware supports CMSIS-DAP
    echo 3. Try different USB port
    echo 4. Check if S32DS or other debugger is running
    echo.
    echo Alternative: Try using flash_jlink.bat instead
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

pause