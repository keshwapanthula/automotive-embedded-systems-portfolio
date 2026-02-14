@echo off
REM Automotive Embedded Portfolio Build Script
REM Compiles all three career projects
REM Version 4.0 - 2025

echo ===============================================================================
echo    AUTOMOTIVE EMBEDDED PORTFOLIO BUILD SYSTEM
echo                9+ Years Professional Experience
echo ===============================================================================
echo.

echo [BUILD] Starting compilation of automotive embedded projects...
echo.

REM Set compiler and flags
set CC=gcc
set CFLAGS=-std=c99 -Wall -Wextra -O2 -g
set CFLAGS=%CFLAGS% -DMISRA_C_COMPLIANCE=1
set CFLAGS=%CFLAGS% -DAUTOSAR_VERSION=431
set CFLAGS=%CFLAGS% -DISO26262_ASIL_D=1

REM Set include paths
set INCLUDES=-Icareer_projects/01_AUTOSAR_Vector_DaVinci_Project/include
set INCLUDES=%INCLUDES% -Icareer_projects/02_EV_Powertrain_Control_Project/include  
set INCLUDES=%INCLUDES% -Icareer_projects/03_Safety_Critical_Mirror_System/include
set INCLUDES=%INCLUDES% -Isrc

REM List source files
set AUTOSAR_SOURCES=career_projects/01_AUTOSAR_Vector_DaVinci_Project/src/Application/autosar_main.c
set AUTOSAR_SOURCES=%AUTOSAR_SOURCES% career_projects/01_AUTOSAR_Vector_DaVinci_Project/src/BSW/Can_Cfg.c

set EV_SOURCES=career_projects/02_EV_Powertrain_Control_Project/src/PowertrainControl/ev_powertrain_control.c
set EV_SOURCES=%EV_SOURCES% career_projects/02_EV_Powertrain_Control_Project/src/BMS/battery_management_system.c

set SAFETY_SOURCES=career_projects/03_Safety_Critical_Mirror_System/src/SafetyManager/safety_critical_mirror.c
set SAFETY_SOURCES=%SAFETY_SOURCES% career_projects/03_Safety_Critical_Mirror_System/src/SafetyManager/safety_monitor.c
set SAFETY_SOURCES=%SAFETY_SOURCES% career_projects/03_Safety_Critical_Mirror_System/src/Diagnostics/system_diagnostics.c

set HAL_SOURCES=src/hal_stubs.c
set MAIN_SOURCE=src/main.c

set ALL_SOURCES=%AUTOSAR_SOURCES% %EV_SOURCES% %SAFETY_SOURCES% %HAL_SOURCES% %MAIN_SOURCE%

REM Output executable name
set TARGET=automotive_embedded_portfolio.exe

echo [BUILD] Compiling AUTOSAR Vector DaVinci Project...
echo [BUILD] Compiling EV Powertrain Control Project...
echo [BUILD] Compiling Safety-Critical Mirror System...  
echo [BUILD] Linking all projects...
echo.

REM Compile all sources
%CC% %CFLAGS% %INCLUDES% %ALL_SOURCES% -o %TARGET% -lm

if %ERRORLEVEL% EQU 0 (
    echo ===============================================================================
    echo [SUCCESS] Build completed successfully!
    echo [OUTPUT] Executable: %TARGET%
    echo ===============================================================================
    echo.
    echo [INFO] Build Summary:
    echo   - AUTOSAR Vector DaVinci Project: COMPILED
    echo   - EV Powertrain Control Project: COMPILED  
    echo   - Safety-Critical Mirror System: COMPILED
    echo   - Portfolio Demonstration: READY
    echo.
    echo [READY] You can now run: %TARGET%
    echo.
) else (
    echo ===============================================================================
    echo [ERROR] Build failed with error code: %ERRORLEVEL%
    echo ===============================================================================
    echo.
    echo [DEBUG] Check for:
    echo   - Missing header files
    echo   - Syntax errors in source code
    echo   - Incorrect include paths
    echo.
    exit /b %ERRORLEVEL%
)