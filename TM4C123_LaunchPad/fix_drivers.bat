@echo off
echo ========================================
echo TM4C123 Driver Fix Script
echo ========================================
echo.
echo This will help fix TM4C123 LaunchPad driver issues

echo Step 1: Download TI Drivers
echo ---------------------------
echo Please download and install ONE of these:
echo.
echo OPTION A - Standalone ICDI Drivers (Smaller download):
echo https://www.ti.com/lit/zip/sw-icdi-drivers
echo.
echo OPTION B - TI Code Composer Studio (Full IDE + Drivers):
echo https://www.ti.com/tool/CCSTUDIO
echo.

echo Step 2: Manual Device Manager Fix
echo ---------------------------------
echo 1. Open Device Manager (devmgmt.msc)
echo 2. Look for devices with yellow warning triangles
echo 3. Right-click and "Update driver"
echo 4. Choose "Browse my computer for drivers"
echo 5. Point to TI driver installation directory
echo.

echo Step 3: Alternative - Windows Update
echo ------------------------------------
echo 1. Right-click device in Device Manager
echo 2. Choose "Update driver" 
echo 3. Choose "Search automatically for drivers"
echo 4. Windows may find compatible drivers
echo.

echo Step 4: Verify Success
echo ----------------------
echo After driver installation, you should see:
echo 1. "Stellaris In-Circuit Debug Interface" (working)
echo 2. "Stellaris Virtual Serial Port" (COMxx)
echo 3. Mass storage device (removable drive)
echo.

echo Press any key to open Device Manager...
pause >nul
start devmgmt.msc

echo.
echo ========================================
echo After installing drivers, return here and:
echo 1. Re-run: test_hardware.bat
echo 2. Flash firmware to your LaunchPad  
echo ========================================