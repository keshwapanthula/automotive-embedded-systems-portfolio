@echo off
echo ============================================
echo S32K312 EVB OpenSDA Setup Verification
echo ============================================
echo.

echo [1/6] Checking S32 Design Studio installation...
if exist "C:\NXP\S32DS*" (
    echo ✅ S32DS installation found
    for /d %%i in ("C:\NXP\S32DS*") do echo     Located at: %%i
) else (
    echo ❌ S32DS not found - Please install S32 Design Studio
)
echo.

echo [2/6] Checking OpenSDA device connection...
powershell -Command "Get-PnpDevice | Where-Object {$_.FriendlyName -like '*OpenSDA*' -or $_.FriendlyName -like '*S32K*'} | ForEach-Object { if($_.Status -eq 'OK') { Write-Host '✅ OpenSDA device detected:' $_.FriendlyName } else { Write-Host '❌ Device issue:' $_.FriendlyName 'Status:' $_.Status } }"
echo.

echo [3/6] Checking COM port availability...
powershell -Command "Get-WmiObject Win32_SerialPort | Where-Object {$_.Name -like '*COM7*' -or $_.Name -like '*OpenSDA*'} | ForEach-Object { Write-Host '✅ COM port found:' $_.Name }"
echo.

echo [4/6] Checking PE Micro tools...
if exist "C:\NXP\S32DS*\S32DS\build_tools\pemicro\pe_gdb_server.exe" (
    echo ✅ PE GDB Server found
) else (
    echo ❌ PE GDB Server not found - OpenSDA tools may need installation
)
echo.

echo [5/6] Checking workspace structure...
if exist "c:\Workspace Embedded\src\main_s32ds_ready.c" (
    echo ✅ S32DS-ready BSW code available
) else (
    echo ❌ S32DS code not found - Please use provided main_s32ds_ready.c
)
echo.

echo [6/6] System requirements check...
powershell -Command "if ([Environment]::Is64BitOperatingSystem) { Write-Host '✅ 64-bit Windows detected' } else { Write-Host '❌ 64-bit Windows required' }"
powershell -Command "if ((Get-WmiObject Win32_PhysicalMemory | Measure-Object Capacity -Sum).Sum -ge 8GB) { Write-Host '✅ Sufficient RAM (8GB+)' } else { Write-Host '⚠️ Low RAM - 8GB+ recommended' }"
echo.

echo ============================================
echo Setup Status Summary
echo ============================================
echo.
echo ✅ = Ready    ❌ = Needs attention    ⚠️ = Warning
echo.
echo Next steps if all ✅:
echo 1. Open S32 Design Studio
echo 2. Create new S32K312 project  
echo 3. Copy main_s32ds_ready.c content
echo 4. Build and debug!
echo.
echo If any ❌ or ⚠️, please address those issues first.
echo.
pause