@echo off
echo ============================================
echo S32DS Post-Installation Verification
echo ============================================
echo.

echo [1/5] Checking S32DS installation...
if exist "C:\NXP\S32DS*\S32DS\eclipse\S32DS.exe" (
    for /d %%i in ("C:\NXP\S32DS*") do (
        echo ✅ S32DS found at: %%i
        if exist "%%i\S32DS\build_tools\pemicro\pe_gdb_server.exe" (
            echo ✅ PE GDB Server installed
        ) else (
            echo ❌ PE GDB Server missing - reinstall S32DS with OpenSDA tools
        )
    )
) else (
    echo ❌ S32DS not found - installation may have failed
)
echo.

echo [2/5] Checking S32K312 SDK...
if exist "C:\NXP\S32DS*\S32SDK*S32K3*" (
    echo ✅ S32K3 SDK available
) else (
    echo ❌ S32K3 SDK missing - needed for your board
)
echo.

echo [3/5] Checking OpenSDA connection (should be same as before)...
powershell -Command "Get-PnpDevice | Where-Object {$_.FriendlyName -like '*OpenSDA*'} | ForEach-Object { Write-Host '✅ OpenSDA:' $_.FriendlyName }"
echo.

echo [4/5] Checking workspace setup...
if exist "c:\Workspace Embedded\COPY_TO_S32DS_main.c" (
    echo ✅ Ready-to-copy BSW code available
) else (
    echo ❌ BSW code missing
)
echo.

echo [5/5] Quick S32DS test...
powershell -Command "if (Get-Process -Name 'S32DS' -ErrorAction SilentlyContinue) { Write-Host '✅ S32DS is running' } else { Write-Host 'ℹ️ S32DS not currently running (normal)' }"
echo.

echo ============================================
echo Installation Status
echo ============================================
echo.
echo If all ✅ above:
echo 1. Launch S32DS from: C:\NXP\S32DS_X.X\S32DS\eclipse\S32DS.exe
echo 2. Create new S32K312 project
echo 3. Copy code from: c:\Workspace Embedded\COPY_TO_S32DS_main.c
echo 4. Build and debug!
echo.
echo ============================================
echo Quick Start Commands
echo ============================================
echo.
echo To launch S32DS now, run:
for /d %%i in ("C:\NXP\S32DS*") do echo start "" "%%i\S32DS\eclipse\S32DS.exe"
echo.
pause