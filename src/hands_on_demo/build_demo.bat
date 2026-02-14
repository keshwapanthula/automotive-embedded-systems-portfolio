@echo off
REM Build script for E-Powertrain AUTOSAR Interview Demo
REM Sandeep Kumar - Senior AUTOSAR Integration Engineer Interview

echo.
echo ========================================================
echo   E-Powertrain AUTOSAR Interview Demo - Build Script
echo ========================================================
echo.

REM Check if GCC is available
gcc --version >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo ❌ GCC not found. Trying Visual Studio compiler...
    cl >nul 2>&1
    if %ERRORLEVEL% NEQ 0 (
        echo ❌ No compiler found!
        echo.
        echo Please install one of the following:
        echo  1. MinGW-w64 GCC: https://mingw-w64.org/
        echo  2. Visual Studio Build Tools
        echo.
        pause
        exit /b 1
    ) else (
        goto :use_msvc
    )
)

REM Build with GCC
:use_gcc
echo ✅ Found GCC compiler
echo 🔨 Compiling E-Powertrain AUTOSAR demo...
echo.

gcc -Wall -Wextra -std=c99 -O2 ^-o interview_demo ^interview_demo_main.c ^epowertrain_mcal_pwm.c ^epowertrain_cdd_battery.c ^epowertrain_bootloader_uds.c ^epowertrain_debug_scenario.c ^-lm

if %ERRORLEVEL% NEQ 0 (
    echo ❌ Compilation failed with GCC!
    pause
    exit /b 1
)

goto :build_success

REM Build with Visual Studio
:use_msvc
echo ✅ Found Visual Studio compiler
echo 🔨 Compiling E-Powertrain AUTOSAR demo...
echo.

cl interview_demo_main.c epowertrain_mcal_pwm.c epowertrain_cdd_battery.c epowertrain_bootloader_uds.c epowertrain_debug_scenario.c /Fe:interview_demo.exe

if %ERRORLEVEL% NEQ 0 (
    echo ❌ Compilation failed with Visual Studio!
    pause
    exit /b 1
)

REM Clean up MSVC temporary files
del *.obj >nul 2>&1

:build_success
echo.
echo ✅ Build successful!
echo.
echo 🚀 Ready for interview demonstration!
echo.
echo To run the demo, execute:
if exist interview_demo.exe (
    echo    interview_demo.exe
) else (
    echo    interview_demo
)
echo.
echo 📋 Demo includes:
echo   • MCAL PWM Motor Control (SVPWM)
echo   • CDD Battery Safety Monitoring  
echo   • Vector Bootloader with UDS
echo   • Systematic Debugging Scenario
echo   • Complete AUTOSAR Integration
echo.

REM Ask if user wants to run the demo now
set /p answer=Would you like to run the demo now? (Y/N): 
if /i "%answer%"=="Y" (
    echo.
    echo Starting demo...
    if exist interview_demo.exe (
        interview_demo.exe
    ) else (
        interview_demo
    )
)

echo.
echo 🎯 Good luck with your interview tomorrow!
echo    You're well prepared with working AUTOSAR demonstrations!
pause