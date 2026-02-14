@echo off
REM Run MATLAB Model-Based Design Demo
REM This batch file launches MATLAB and runs the Master Demo script

echo ========================================
echo MATLAB/Simulink Model-Based Design Demo
echo ========================================
echo.

REM Check if MATLAB is in PATH
where matlab >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo ERROR: MATLAB not found in PATH
    echo.
    echo Please ensure MATLAB is installed and added to PATH
    echo Or run MATLAB manually and execute:
    echo   cd('c:\Workspace Embedded\simulink\scripts'^)
    echo   Master_Demo
    echo.
    pause
    exit /b 1
)

echo MATLAB found. Launching demo...
echo.
echo This will:
echo   1. Initialize BMS and Safety parameters
echo   2. Run BMS simulation with drive cycle
echo   3. Generate plots and analysis
echo   4. Configure code generation (if Embedded Coder available)
echo.

REM Change to scripts directory and run MATLAB
cd /d "%~dp0scripts"
matlab -batch "Master_Demo"

echo.
echo ========================================
echo Demo complete!
echo ========================================
echo.
pause
