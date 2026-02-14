@echo off
REM Automotive Embedded Software Engineering Portfolio Demo
REM Build and run comprehensive demonstration
REM Author: Sandeep Kumar (9+ years automotive experience)

echo.
echo ╔═══════════════════════════════════════════════════════════════════════════════╗
echo ║                      AUTOMOTIVE PORTFOLIO DEMONSTRATION                      ║
echo ║                              Build and Execute                               ║
echo ╚═══════════════════════════════════════════════════════════════════════════════╝
echo.

echo 🔧 Building automotive portfolio demonstration...
echo.

REM Check if GCC is available
where gcc >nul 2>&1
if %ERRORLEVEL% neq 0 (
    echo ❌ GCC compiler not found in PATH
    echo Please install GCC or MinGW-w64
    echo.
    pause
    exit /b 1
)

echo ✓ GCC compiler found

REM Clean previous builds
if exist automotive_portfolio_demo.exe (
    del automotive_portfolio_demo.exe
    echo ✓ Previous build cleaned
)

echo.
echo 🚀 Compiling automotive embedded portfolio...

REM Compile the portfolio demonstration
gcc -Wall -Wextra -std=c11 -O2 -g3 -o automotive_portfolio_demo.exe src/portfolio_demo.c

if %ERRORLEVEL% equ 0 (
    echo.
    echo ✅ Portfolio compilation successful!
    echo.
    echo 📋 Experience Areas Demonstrated:
    echo   • AUTOSAR Classic Platform ^(Ford Motor Corporation^)
    echo   • Electric Vehicle Powertrain Control ^(Advanced BMS^)
    echo   • Safety-Critical Mirror Systems ^(ISO 26262 ASIL-D, Gentex^)
    echo   • Vector Tools Integration ^(CANoe, CANalyzer, DaVinci^)
    echo.
    echo 🎯 Running automotive portfolio demonstration...
    echo.
    
    REM Run the demonstration
    automotive_portfolio_demo.exe
    
    echo.
    echo ✅ Portfolio demonstration completed!
    echo.
) else (
    echo.
    echo ❌ Compilation failed!
    echo Please check the source code for errors.
    echo.
)

pause