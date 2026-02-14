@echo off
REM ========================================
REM Artop Import Script for HeatedSeat Component
REM Automatically copies ARXML files to Artop workspace
REM ========================================

echo.
echo ============================================
echo  Artop HeatedSeat Component Import Script
echo ============================================
echo.

REM Set paths
set COMPONENT_PATH=C:\Workspace Embedded\components\HeatedSeat
set ARTOP_WORKSPACE=D:\ARTOP\artop-demo-4.16.0-win32_64\workspace
set PROJECT_NAME=HeatedSeat

echo Step 1: Creating Artop project folder...
if not exist "%ARTOP_WORKSPACE%\%PROJECT_NAME%" (
    mkdir "%ARTOP_WORKSPACE%\%PROJECT_NAME%"
    echo   - Created project folder: %PROJECT_NAME%
) else (
    echo   - Project folder already exists
)

echo.
echo Step 2: Creating arxml subfolder...
if not exist "%ARTOP_WORKSPACE%\%PROJECT_NAME%\arxml" (
    mkdir "%ARTOP_WORKSPACE%\%PROJECT_NAME%\arxml"
    echo   - Created arxml folder
) else (
    echo   - arxml folder already exists
)

echo.
echo Step 3: Copying ARXML files...
xcopy "%COMPONENT_PATH%\arxml\*.arxml" "%ARTOP_WORKSPACE%\%PROJECT_NAME%\arxml\" /Y /I
echo   - Copied all ARXML files

echo.
echo Step 4: Copying documentation...
if not exist "%ARTOP_WORKSPACE%\%PROJECT_NAME%\docs" (
    mkdir "%ARTOP_WORKSPACE%\%PROJECT_NAME%\docs"
)
xcopy "%COMPONENT_PATH%\docs\*.md" "%ARTOP_WORKSPACE%\%PROJECT_NAME%\docs\" /Y /I
echo   - Copied documentation files

echo.
echo Step 5: Creating .project file for Artop...
(
echo ^<?xml version="1.0" encoding="UTF-8"?^>
echo ^<projectDescription^>
echo     ^<name^>%PROJECT_NAME%^</name^>
echo     ^<comment^>AUTOSAR Heated Seat Component^</comment^>
echo     ^<projects^>
echo     ^</projects^>
echo     ^<buildSpec^>
echo     ^</buildSpec^>
echo     ^<natures^>
echo         ^<nature^>org.artop.aal.autosar40.project.AutosarNature^</nature^>
echo     ^</natures^>
echo ^</projectDescription^>
) > "%ARTOP_WORKSPACE%\%PROJECT_NAME%\.project"
echo   - Created Eclipse .project file

echo.
echo ============================================
echo  Import Complete!
echo ============================================
echo.
echo Files copied to:
echo   %ARTOP_WORKSPACE%\%PROJECT_NAME%\
echo.
echo ARXML files available:
dir /b "%ARTOP_WORKSPACE%\%PROJECT_NAME%\arxml\*.arxml"
echo.
echo ============================================
echo  Next Steps:
echo ============================================
echo.
echo 1. Launch Artop:
echo    - Run: D:\ARTOP\Launch_Artop.bat
echo.
echo 2. In Artop:
echo    - File ^> Open Projects from File System
echo    - Select: %ARTOP_WORKSPACE%\%PROJECT_NAME%
echo    - Click Finish
echo.
echo 3. View ARXML files:
echo    - Expand project in Project Explorer
echo    - Double-click any .arxml file
echo.
echo ============================================
echo.
pause
