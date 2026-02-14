@echo off
echo ========================================
echo TM4C123 LaunchPad Hardware Test Script
echo ========================================
echo.

echo Step 1: Checking Hardware Connection...
echo ----------------------------------------

REM Check for Stellaris/TM4C devices
echo Looking for TM4C123 LaunchPad devices...
wmic path Win32_PnPEntity where "Caption like '%%Stellaris%%' OR Caption like '%%TM4C%%' OR Caption like '%%ICDI%%' OR Caption like '%%In-Circuit%%'" get Caption,Status 2>nul
if errorlevel 1 (
    echo WARNING: No TM4C123 devices found!
    echo.
    echo Please check:
    echo 1. LaunchPad is connected via micro-USB to DEBUG connector
    echo 2. Power LED is on (should be red)
    echo 3. Windows recognizes the device in Device Manager
    echo.
    goto :driver_help
)

echo.
echo Step 2: Checking Serial Ports...
echo --------------------------------
echo Looking for serial ports...
wmic path Win32_SerialPort get Description,DeviceID,Name

echo.
echo Step 3: Checking for Mass Storage...  
echo ------------------------------------
echo Looking for removable drives...
wmic logicaldisk where drivetype=2 get caption,label,size

echo.
echo Step 4: Firmware Files Check...
echo --------------------------------
if exist "tm4c123_simple.bin" (
    echo ✓ Firmware binary found: tm4c123_simple.bin
    dir tm4c123_simple.bin | find "tm4c123_simple.bin"
) else (
    echo ✗ Firmware binary NOT found!
    echo Please run: arm-none-eabi-gcc [compile command]
    goto :end
)

echo.
echo Step 5: Flash Options...
echo ------------------------
echo Choose flashing method:
echo 1. Copy to mass storage device (if LaunchPad shows as drive)
echo 2. Use lmflash utility (if available)  
echo 3. Use OpenOCD (if configured)
echo 4. Manual instructions
echo.

set /p choice="Enter choice (1-4) or press Enter to see all options: "

if "%choice%"=="1" goto :mass_storage
if "%choice%"=="2" goto :lmflash  
if "%choice%"=="3" goto :openocd
if "%choice%"=="4" goto :manual
goto :show_all

:mass_storage
echo.
echo === Mass Storage Flashing ===
echo If your LaunchPad appears as a removable drive:
echo 1. Look for a drive letter (like E:, F:, etc.) 
echo 2. Copy the .bin file directly to that drive
echo 3. The LaunchPad will automatically program itself
echo.
wmic logicaldisk where drivetype=2 get caption,label
echo.
echo Copy command example:
echo copy tm4c123_simple.bin E:\
echo (Replace E: with actual drive letter)
goto :end

:lmflash
echo.
echo === LM4Flash Flashing ===
echo Download lm4tools from: https://github.com/utzig/lm4tools
lm4flash tm4c123_simple.bin
goto :end

:openocd
echo.
echo === OpenOCD Flashing ===
echo If you have OpenOCD installed:
echo openocd -f board/ek-tm4c123gxl.cfg -c "program tm4c123_simple.bin reset exit 0x00000000"
goto :end

:manual
echo.
echo === Manual Programming Steps ===
echo 1. Install TI Code Composer Studio (includes all drivers)
echo 2. Or install TI CCS Cloud (lighter version)
echo 3. Use TI ICDI drivers for mass storage programming
echo 4. LaunchPad will appear as removable drive
echo 5. Simply copy .bin file to the drive
echo.
echo Driver download: https://www.ti.com/tool/CCSTUDIO
goto :end

:show_all
echo.
echo === All Flash Methods ===
echo.
echo Method 1 - Mass Storage (Easiest):
echo   1. LaunchPad should appear as removable drive
echo   2. Copy .bin file directly: copy tm4c123_simple.bin [drive]:
echo.  
echo Method 2 - LM4Flash:
echo   Download: https://github.com/utzig/lm4tools
echo   Command: lm4flash tm4c123_simple.bin
echo.
echo Method 3 - TI Uniflash:
echo   Download: https://www.ti.com/tool/UNIFLASH
echo   GUI tool for TI devices
echo.
goto :end

:driver_help
echo ========================================
echo HARDWARE CONNECTION HELP
echo ========================================
echo.
echo The TM4C123 LaunchPad was not detected. Please:
echo.
echo 1. PHYSICAL CONNECTION:
echo    - Use micro-USB cable to DEBUG connector (upper USB port)
echo    - Power LED should be RED when connected
echo    - May also need jumpers in DEBUG position
echo.
echo 2. DRIVER INSTALLATION:
echo    Option A: Install TI Code Composer Studio (includes drivers)
echo             https://www.ti.com/tool/CCSTUDIO
echo.
echo    Option B: Install standalone ICDI drivers
echo             https://www.ti.com/tool/STELLARIS_ICDI_DRIVERS
echo.
echo 3. VERIFICATION:
echo    - Check Windows Device Manager
echo    - Should see "Stellaris In-Circuit Debug Interface"
echo    - Should see "Stellaris Virtual Serial Port"
echo.
echo 4. SIMPLE TEST:
echo    - LaunchPad should appear as mass storage device
echo    - Copy .bin file directly to the drive
echo.

:end
echo.
echo ========================================
echo Next Steps:
echo 1. Ensure LaunchPad is properly connected
echo 2. Install drivers if needed
echo 3. Re-run this script
echo 4. Flash the firmware
echo 5. Open serial terminal (115200 baud) to see output
echo ========================================
pause