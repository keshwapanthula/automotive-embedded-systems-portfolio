@echo off
REM Simplified Portfolio Build Script
REM Creates a working demonstration of automotive embedded systems expertise
REM Version 4.0 - 2025

echo ===============================================================================
echo    AUTOMOTIVE EMBEDDED PORTFOLIO - SIMPLIFIED DEMO
echo                9+ Years Professional Experience  
echo ===============================================================================
echo.

echo [INFO] Creating simplified demonstration build...
echo [INFO] This showcases automotive embedded concepts without complex dependencies
echo.

set CC=gcc
set CFLAGS=-std=c99 -Wall -O2 -g
set INCLUDES=-Isrc
set SOURCES=src/portfolio_demo.c src/hal_stubs.c

echo [BUILD] Compiling simplified portfolio demonstration...
echo.

%CC% %CFLAGS% %INCLUDES% %SOURCES% -o automotive_portfolio_demo.exe -lm

if %ERRORLEVEL% EQU 0 (
    echo ===============================================================================
    echo [SUCCESS] Portfolio demonstration built successfully!
    echo [OUTPUT] Executable: automotive_portfolio_demo.exe
    echo ===============================================================================
    echo.
    echo [READY] Run the demonstration: automotive_portfolio_demo.exe
    echo.
    echo [DEMO INCLUDES]
    echo   ✓ AUTOSAR Vector DaVinci concepts
    echo   ✓ EV Powertrain and BMS algorithms  
    echo   ✓ ISO 26262 ASIL-D safety concepts
    echo   ✓ Real-time embedded systems
    echo   ✓ MISRA-C compliant programming
    echo.
) else (
    echo ===============================================================================
    echo [ERROR] Build failed with error code: %ERRORLEVEL%
    echo ===============================================================================
)