@echo off
REM Open MATLAB in the simulink/scripts directory
REM Allows you to run commands interactively

echo ========================================
echo Opening MATLAB in project directory
echo ========================================
echo.

REM Check if MATLAB is in PATH
where matlab >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo ERROR: MATLAB not found in PATH
    echo.
    echo Please ensure MATLAB is installed and added to PATH
    echo Typical MATLAB installation paths:
    echo   C:\Program Files\MATLAB\R2023b\bin
    echo   C:\Program Files\MATLAB\R2024a\bin
    echo.
    echo Add MATLAB to PATH or launch manually
    pause
    exit /b 1
)

echo MATLAB found. Opening interactive session...
echo.
echo Current directory: %~dp0scripts
echo.
echo Quick commands to try:
echo   Master_Demo          - Run complete workflow
echo   BMS_Initialize       - Initialize BMS parameters
echo   Simulate_BMS         - Run BMS simulation
echo   help BMS_Initialize  - Show parameter documentation
echo.

REM Change to scripts directory and open MATLAB
cd /d "%~dp0scripts"
matlab
