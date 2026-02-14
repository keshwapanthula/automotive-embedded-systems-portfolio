@echo off
REM ============================================================================
REM Build script for S32K312 Bootloader using MCUXpresso IDE toolchain
REM ============================================================================

echo.
echo ========================================
echo Building S32K312 UART Bootloader
echo Using MCUXpresso IDE toolchain
echo ========================================
echo.

REM Create build directory
if not exist build mkdir build

REM Find MCUXpresso IDE installation
set MCUX_PATH=
set TOOLCHAIN_PATH=

REM Common MCUXpresso installation paths
if exist "C:\nxp\MCUXpressoIDE_11.9.0\ide\tools\bin" set MCUX_PATH=C:\nxp\MCUXpressoIDE_11.9.0\ide\tools\bin
if exist "C:\nxp\MCUXpressoIDE_11.8.0\ide\tools\bin" set MCUX_PATH=C:\nxp\MCUXpressoIDE_11.8.0\ide\tools\bin
if exist "C:\nxp\MCUXpressoIDE_11.7.0\ide\tools\bin" set MCUX_PATH=C:\nxp\MCUXpressoIDE_11.7.0\ide\tools\bin
if exist "C:\nxp\MCUXpressoIDE_11.6.0\ide\tools\bin" set MCUX_PATH=C:\nxp\MCUXpressoIDE_11.6.0\ide\tools\bin
if exist "C:\nxp\MCUXpressoIDE_11.5.0\ide\tools\bin" set MCUX_PATH=C:\nxp\MCUXpressoIDE_11.5.0\ide\tools\bin

if exist "C:\Program Files\NXP\MCUXpressoIDE_11.9.0\ide\tools\bin" set MCUX_PATH=C:\Program Files\NXP\MCUXpressoIDE_11.9.0\ide\tools\bin
if exist "C:\Program Files\NXP\MCUXpressoIDE_11.8.0\ide\tools\bin" set MCUX_PATH=C:\Program Files\NXP\MCUXpressoIDE_11.8.0\ide\tools\bin
if exist "C:\Program Files\NXP\MCUXpressoIDE_11.7.0\ide\tools\bin" set MCUX_PATH=C:\Program Files\NXP\MCUXpressoIDE_11.7.0\ide\tools\bin

if exist "C:\Program Files (x86)\NXP\MCUXpressoIDE_11.9.0\ide\tools\bin" set MCUX_PATH=C:\Program Files (x86)\NXP\MCUXpressoIDE_11.9.0\ide\tools\bin
if exist "C:\Program Files (x86)\NXP\MCUXpressoIDE_11.8.0\ide\tools\bin" set MCUX_PATH=C:\Program Files (x86)\NXP\MCUXpressoIDE_11.8.0\ide\tools\bin

REM If still not found, try to find it
if "%MCUX_PATH%"=="" (
    echo Searching for MCUXpresso IDE installation...
    for /d %%i in ("C:\nxp\MCUXpressoIDE_*") do (
        if exist "%%i\ide\tools\bin\arm-none-eabi-gcc.exe" (
            set MCUX_PATH=%%i\ide\tools\bin
            goto :found
        )
    )
    for /d %%i in ("C:\Program Files\NXP\MCUXpressoIDE_*") do (
        if exist "%%i\ide\tools\bin\arm-none-eabi-gcc.exe" (
            set MCUX_PATH=%%i\ide\tools\bin
            goto :found
        )
    )
)

:found
if "%MCUX_PATH%"=="" (
    echo ERROR: Could not find MCUXpresso IDE toolchain!
    echo.
    echo Please locate your MCUXpresso IDE installation and run:
    echo   set MCUX_TOOLCHAIN=C:\path\to\MCUXpressoIDE\ide\tools\bin
    echo   build_mcux.bat
    echo.
    echo Or manually specify the path by editing this script.
    exit /b 1
)

echo Found toolchain at: %MCUX_PATH%
echo.

REM Set toolchain path
set TOOLCHAIN_PATH=%MCUX_PATH%

REM Verify toolchain
if not exist "%TOOLCHAIN_PATH%\arm-none-eabi-gcc.exe" (
    echo ERROR: arm-none-eabi-gcc.exe not found at: %TOOLCHAIN_PATH%
    exit /b 1
)

echo [1/4] Compiling bootloader...
"%TOOLCHAIN_PATH%\arm-none-eabi-gcc.exe" ^
  -mcpu=cortex-m7 ^
  -mthumb ^
  -mfloat-abi=hard ^
  -mfpu=fpv5-d16 ^
  -O2 ^
  -g3 ^
  -Wall ^
  -Wextra ^
  -std=c99 ^
  -DS32K312 ^
  -DBL_BUILD ^
  -I src/bootloader ^
  -I src/autosar ^
  -T src/bootloader/linker/S32K312_bootloader.ld ^
  -o build/bootloader.elf ^
  src/bootloader/Bootloader_main.c ^
  src/bootloader/S32K312_Uart.c ^
  src/bootloader/Bootloader_Protocol.c ^
  -Wl,-Map=build/bootloader.map ^
  --specs=nosys.specs

if %ERRORLEVEL% neq 0 (
    echo.
    echo ERROR: Compilation failed!
    exit /b 1
)

echo [2/4] Generating binary...
"%TOOLCHAIN_PATH%\arm-none-eabi-objcopy.exe" -O binary build/bootloader.elf build/bootloader.bin

echo [3/4] Generating Intel HEX...
"%TOOLCHAIN_PATH%\arm-none-eabi-objcopy.exe" -O ihex build/bootloader.elf build/bootloader.hex

echo [4/4] Analyzing size...
"%TOOLCHAIN_PATH%\arm-none-eabi-size.exe" build/bootloader.elf

echo.
echo ========================================
echo Build SUCCESSFUL!
echo ========================================
echo.
echo Output files:
echo   - build\bootloader.elf  (ELF with debug symbols)
echo   - build\bootloader.bin  (Raw binary)
echo   - build\bootloader.hex  (Intel HEX format)
echo   - build\bootloader.map  (Memory map)
echo.
echo Next steps:
echo   1. Flash using MCUXpresso: Import project and debug
echo   2. Or use J-Link: flash_jlink.bat
echo.
