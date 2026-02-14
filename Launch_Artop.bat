@echo off
REM Fix for Artop Java path issue
REM This script launches Artop with the correct Java installation

set JAVA_HOME=C:\Program Files\Eclipse Adoptium\jdk-11.0.29.7-hotspot
set PATH=%JAVA_HOME%\bin;%PATH%

echo.
echo ========================================
echo Artop Launcher with Java Fix
echo ========================================
echo Java Home: %JAVA_HOME%
echo.

REM Check if Java is accessible
"%JAVA_HOME%\bin\javaw.exe" -version 2>&1 | findstr /C:"version" >nul
if errorlevel 1 (
    echo ERROR: Java not found at %JAVA_HOME%
    pause
    exit /b 1
)

echo Java found successfully!
echo.

REM Find Artop executable
set "ARTOP_PATH="

if exist "C:\Program Files\Artop\Artop.exe" set "ARTOP_PATH=C:\Program Files\Artop\Artop.exe"
if exist "C:\Program Files (x86)\Artop\Artop.exe" set "ARTOP_PATH=C:\Program Files (x86)\Artop\Artop.exe"
if exist "%USERPROFILE%\Artop\Artop.exe" set "ARTOP_PATH=%USERPROFILE%\Artop\Artop.exe"

if defined ARTOP_PATH (
    start "" "%ARTOP_PATH%" -vm "%JAVA_HOME%\bin\javaw.exe"
    echo Artop launched successfully!
) else (
    echo.
    echo ERROR: Artop.exe not found!
    echo Please update this script with the correct Artop installation path.
    echo.
    echo Expected locations checked:
    echo   - C:\Program Files\Artop\
    echo   - C:\Program Files ^(x86^)\Artop\
    echo   - %USERPROFILE%\Artop\
    echo.
    pause
    exit /b 1
)
echo Artop launched successfully!

exit /b 0
