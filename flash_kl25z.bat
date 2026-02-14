@echo off
REM ============================================================================
REM KL25Z Body Control Module - Auto Flash Script
REM ============================================================================

echo.
echo ============================================
echo KL25Z Body Control Module - Auto Flash
echo ============================================
echo.

set FIRMWARE_PATH=c:\Workspace Embedded\kl25z_projects\body_control_module\build\kl25z_bcm.bin

if not exist "%FIRMWARE_PATH%" (
    echo ERROR: Firmware not found at %FIRMWARE_PATH%
    pause
    exit /b 1
)

echo [INFO] KL25Z Body Control Module firmware ready:
dir "%FIRMWARE_PATH%"

echo.
echo INSTRUCTIONS - KL25Z Drag & Drop Flashing:
echo ===========================================
echo.
echo 1. Connect your KL25Z board via USB cable
echo 2. Board should appear as a USB drive in File Explorer
echo    - Look for drive labeled: MBED, DAPLINK, or KL25Z
echo    - Usually appears as E:, F:, or G: drive
echo.
echo 3. Automatic detection and copy:

echo.
echo Checking for KL25Z USB drive...

REM Check common drive letters for KL25Z
for %%d in (E F G H I J K) do (
    if exist %%d:\ (
        if exist %%d:\DETAILS.TXT (
            echo.
            echo ✅ Found KL25Z board at drive %%d:\
            echo.
            echo Drive contents:
            dir %%d:\ /b
            echo.
            echo Copying firmware to %%d:\firmware.bin...
            copy "%FIRMWARE_PATH%" "%%d:\firmware.bin"
            if %ERRORLEVEL% equ 0 (
                echo.
                echo ✅ SUCCESS! Firmware copied successfully!
                echo.
                echo ============================================
                echo   KL25Z BODY CONTROL MODULE FLASHED!
                echo ============================================
                echo.
                echo Your board will now show:
                echo 🔴 Red LED:    Engine running simulation
                echo 🔵 Blue LED:   Security system armed
                echo 🟢 Green LED:  Normal operation mode  
                echo 🟡 Yellow LED: Doors unlocked state
                echo 📱 Touch:      Key fob simulation
                echo.
                echo Live Demo Features:
                echo • LEDs cycle through vehicle states
                echo • Touch slider simulates key fob
                echo • Automatic engine simulation
                echo • Real-time CAN message simulation
                echo.
                echo The board will reset automatically and start running
                echo your Body Control Module software immediately!
                echo.
                pause
                exit /b 0
            ) else (
                echo ❌ ERROR: Copy failed - try manual copy
            )
        )
    )
)

echo.
echo ⚠️  KL25Z USB drive not detected automatically
echo.
echo MANUAL FLASHING INSTRUCTIONS:
echo ==============================
echo.
echo 1. Open File Explorer
echo 2. Look for a drive labeled MBED, DAPLINK, or KL25Z
echo 3. Open that drive
echo 4. Copy this file: %FIRMWARE_PATH%
echo 5. Paste as: firmware.bin (on the USB drive)
echo 6. Board will automatically flash and reset!
echo.
echo Expected drive appearance in File Explorer:
echo • Drive name: MBED (########) or DAPLINK or KL25Z  
echo • Size: Usually shows as ~512KB or ~1MB
echo • Contains files like: DETAILS.TXT, MBED.HTM
echo.
echo ============================================
echo.
echo TROUBLESHOOTING:
echo • If no drive appears: Try different USB cable/port
echo • If copy fails: Check drive isn't read-only
echo • Board not responding: Press reset button
echo.

pause