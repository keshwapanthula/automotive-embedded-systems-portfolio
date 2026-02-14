@echo off
echo ========================================
echo TM4C123 Manual Flash Guide
echo ========================================
echo.
echo STEP 1: Fix the ICDI drivers
echo ---------------------------
echo In Device Manager (just opened), look for:
echo.
echo 1. "Universal Serial Bus controllers"
echo    - Should see "Stellaris In-Circuit Debug Interface"
echo    - If it has a yellow warning, right-click and "Update driver"
echo.
echo 2. "Ports (COM & LPT)" 
echo    - Should see "Stellaris Virtual Serial Port (COM10)" - WORKING!
echo.
echo 3. Any devices with yellow warning triangles
echo    - Right-click and "Update driver"
echo    - Choose "Search automatically for drivers"
echo.

echo STEP 2: Enable mass storage mode
echo --------------------------------
echo The TM4C123 LaunchPad has TWO modes:
echo.
echo MODE A - Debug/Programming (current):
echo   - UART works (COM10) ✓
echo   - Shows up as "In-Circuit Debug Interface"
echo   - No mass storage drive visible
echo.
echo MODE B - Mass Storage (needed for simple flashing):
echo   - LaunchPad appears as removable drive
echo   - Can copy .bin files directly
echo   - Automatically programs itself
echo.
echo TO SWITCH TO MASS STORAGE MODE:
echo 1. Look for jumpers on the LaunchPad PCB near the USB connectors
echo 2. Move the DEBUG jumpers to DEVICE position
echo 3. Unplug and replug USB cable
echo 4. LaunchPad should now appear as drive (E:, F:, etc.)
echo.

echo STEP 3: Alternative flashing methods
echo ------------------------------------
echo If mass storage doesn't work, try:
echo.
echo METHOD A - TI Uniflash (easiest):
echo   Download: https://www.ti.com/tool/UNIFLASH
echo   GUI tool that works with any driver state
echo.
echo METHOD B - lm4flash command line:
echo   Download: https://github.com/utzig/lm4tools
echo   Command: lm4flash tm4c123_simple.bin
echo.
echo METHOD C - Use existing firmware:
echo   If there's already some firmware running,
echo   you might see LED activity or UART messages
echo.

echo ========================================
echo QUICK TEST: Check your UART terminal now!
echo ========================================
echo.
echo In your COM10 terminal, try typing some characters.
echo If there's existing firmware, you might see:
echo - LED changes
echo - Text responses  
echo - Error messages
echo - Anything that shows the MCU is running
echo.
echo If you see NOTHING, that means we need to flash 
echo the firmware first using one of the methods above.
echo.

pause
echo.
echo ========================================
echo Ready to continue? Here's what we have:
echo ========================================
echo ✓ TM4C123 LaunchPad connected  
echo ✓ COM10 UART working
echo ✓ Firmware binary built: tm4c123_simple.bin (1,522 bytes)
echo ✓ ARM GCC toolchain working
echo.
echo What you need to do:
echo 1. Fix ICDI drivers in Device Manager (if needed)
echo 2. Enable mass storage mode (jumper settings)  
echo 3. Flash the firmware using any method above
echo 4. Test the demo!
echo.
echo ========================================