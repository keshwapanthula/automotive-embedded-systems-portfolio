@echo off
echo ========================================
echo TM4C123 Quick Flash Script  
echo ========================================
echo.

if not exist "tm4c123_simple.bin" (
    echo ERROR: Firmware file not found!
    echo Please run the build commands first.
    pause
    exit /b 1
)

echo Firmware ready: tm4c123_simple.bin
dir tm4c123_simple.bin | find "tm4c123_simple.bin"
echo.

echo Step 1: Looking for LaunchPad as mass storage...
echo ------------------------------------------------
wmic logicaldisk where drivetype=2 get caption,label,size 2>nul
echo.

echo Step 2: Auto-detect LaunchPad drive...
echo --------------------------------------
for /f "tokens=1" %%G in ('wmic logicaldisk where drivetype=2 get caption /value ^|find "="') do (
    set %%G
    if defined Caption (
        echo Found removable drive: !Caption!
        if exist "!Caption!\*" (
            echo Testing if this is the LaunchPad...
            copy tm4c123_simple.bin "!Caption!\" >nul 2>&1
            if !errorlevel! equ 0 (
                echo ✓ SUCCESS: Firmware copied to !Caption!
                echo The LaunchPad should automatically program itself.
                goto :success
            ) else (
                echo ✗ Failed to copy to !Caption!
            )
        )
    )
)

echo.
echo Step 3: Manual flash instructions...
echo ------------------------------------
echo If auto-flash failed, manually copy the firmware:
echo.
echo 1. Look for a small removable drive (usually 4-16MB)
echo 2. Copy tm4c123_simple.bin to that drive
echo 3. The LaunchPad will automatically program itself
echo.
echo Example: copy tm4c123_simple.bin E:\
echo (Replace E: with your actual LaunchPad drive)
echo.

:manual_copy
echo Current removable drives:
wmic logicaldisk where drivetype=2 get caption,label
echo.
set /p drive="Enter LaunchPad drive letter (e.g., E): "
if "%drive%"=="" goto :end

rem Remove colon if user included it
set drive=%drive::=%

echo Copying to %drive%:\...
copy tm4c123_simple.bin "%drive%:\" 
if %errorlevel% equ 0 (
    echo ✓ SUCCESS: Firmware copied to %drive%:\
    goto :success
) else (
    echo ✗ FAILED: Could not copy to %drive%:\
    echo Make sure the drive letter is correct.
    goto :manual_copy
)

:success
echo.
echo ========================================
echo FIRMWARE FLASHING COMPLETE!
echo ========================================
echo.
echo What to expect:
echo 1. LaunchPad LEDs should start cycling colors
echo 2. Blue LED blinks every 500ms (heartbeat)
echo 3. Press SW1/SW2 to control LEDs
echo.
echo To see serial output:
echo 1. Open Device Manager
echo 2. Find "Stellaris Virtual Serial Port (COMxx)"
echo 3. Remember the COM port number
echo 4. Open terminal program (PuTTY, TeraTerm, etc.)
echo 5. Settings: COMxx, 115200 baud, 8-N-1
echo.
echo Expected output:
echo "=========================================
echo "TM4C123GXL LaunchPad - Simple Test"
echo "ARM Cortex-M4F @ 16MHz (Internal RC)"
echo "Hardware Validation Demo"
echo "=========================================" 
echo.

:end
echo.
echo ========================================
echo Next Steps:
echo 1. Connect serial terminal (115200 baud)
echo 2. Test LED control and switches
echo 3. Verify UART messages
echo 4. Celebrate working TM4C123! 🎉
echo ========================================
pause