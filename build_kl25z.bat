@echo off
REM ============================================================================
REM Build script for KL25Z Body Control Module
REM ============================================================================

echo.
echo =============================================
echo KL25Z Body Control Module - Build Script  
echo =============================================
echo.

cd /d c:\Workspace Embedded\kl25z_projects\body_control_module

REM Check if ARM GCC is in PATH
where arm-none-eabi-gcc >nul 2>&1
if %ERRORLEVEL% neq 0 (
    echo ERROR: arm-none-eabi-gcc not found in PATH!
    echo Please install ARM GCC toolchain and add to PATH
    echo Download from: https://developer.arm.com/downloads/-/gnu-rm
    pause
    exit /b 1
)

echo [INFO] ARM GCC Toolchain found
arm-none-eabi-gcc --version | findstr "arm-none-eabi-gcc"

echo.
echo [INFO] Building KL25Z Body Control Module...
make clean
make all

if %ERRORLEVEL% neq 0 (
    echo.
    echo [ERROR] Build failed!
    pause
    exit /b 1
)

echo.
echo =============================================
echo Build Successful!
echo =============================================
echo.
echo Generated files:
dir build\*.bin build\*.hex build\*.elf 2>nul

echo.
echo Next Steps:
echo 1. Connect KL25Z board via USB
echo 2. Board should appear as USB drive (MBED/KL25Z)
echo 3. Run: make flash-mbed
echo    OR copy build\kl25z_bcm.bin to USB drive
echo.
echo For OpenOCD flashing:
echo    make flash
echo.

pause