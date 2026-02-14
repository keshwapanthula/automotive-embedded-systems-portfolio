@echo off
REM ============================================================================
REM Complete Build and Flash Pipeline for S32K312 Bootloader
REM ============================================================================

echo.
echo ============================================
echo S32K312 Bootloader - Build and Flash
echo ============================================
echo.

REM Step 1: Build
echo [Step 1/2] Building bootloader...
call build_bootloader.bat
if %ERRORLEVEL% neq 0 (
    echo Build failed! Aborting.
    exit /b 1
)

echo.
echo.

REM Step 2: Flash
echo [Step 2/2] Flashing to board...
call flash_jlink.bat
if %ERRORLEVEL% neq 0 (
    echo Flash failed!
    exit /b 1
)

echo.
echo ============================================
echo All done! Bootloader is ready to use.
echo ============================================
echo.
