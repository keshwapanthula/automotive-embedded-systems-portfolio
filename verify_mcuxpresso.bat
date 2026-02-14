@echo off
echo ============================================
echo MCUXpresso IDE S32K312 Setup Verification
echo ============================================
echo.

echo [1/4] Checking MCUXpresso IDE installation...
if exist "C:\NXP\MCUXpressoIDE*\ide\mcuxpressoide.exe" (
    for /d %%i in ("C:\NXP\MCUXpressoIDE*") do (
        echo ✅ MCUXpresso IDE found at: %%i
        echo     Version detected: %%~ni
    )
) else (
    echo ❓ MCUXpresso not found at default location
    echo    Please verify installation path
)
echo.

echo [2/4] Checking for alternative MCUXpresso locations...
if exist "C:\nxp\MCUXpressoIDE*\ide\mcuxpressoide.exe" (
    echo ✅ Found at alternate location (lowercase nxp)
) 
if exist "C:\Program Files*\MCUXpresso*\ide\mcuxpressoide.exe" (
    echo ✅ Found at Program Files location
)
echo.

echo [3/4] Checking OpenSDA status (should be same as before)...
powershell -Command "Get-PnpDevice | Where-Object {$_.FriendlyName -like '*OpenSDA*'} | ForEach-Object { Write-Host '✅ OpenSDA:' $_.FriendlyName 'Status:' $_.Status }"
echo.

echo [4/4] Checking workspace files ready...
if exist "c:\Workspace Embedded\src\main_mcuxpresso.c" (
    echo ✅ MCUXpresso-optimized BSW code ready
) else (
    echo ❌ MCUXpresso BSW code missing
)
echo.

echo ============================================
echo Ready to Create S32K312 Project!
echo ============================================
echo.
echo Next Steps:
echo 1. Launch MCUXpresso IDE
echo 2. Create new S32K312 project
echo 3. Copy main_mcuxpresso.c code
echo 4. Build and debug!
echo.
echo To launch MCUXpresso:
for /d %%i in ("C:\NXP\MCUXpressoIDE*") do echo start "" "%%i\ide\mcuxpressoide.exe"
echo.
pause