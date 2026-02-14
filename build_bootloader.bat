@echo off
REM ============================================================================
REM Build script for S32K312 Bootloader
REM ============================================================================

echo.
echo ========================================
echo Building S32K312 UART Bootloader
echo ========================================
echo.

REM Create build directory
if not exist build mkdir build

REM Check if ARM GCC is in PATH
where arm-none-eabi-gcc >nul 2>&1
if %ERRORLEVEL% neq 0 (
    echo ERROR: arm-none-eabi-gcc not found in PATH!
    echo Please install ARM GCC toolchain and add to PATH
    echo Download from: https://developer.arm.com/downloads/-/gnu-rm
    exit /b 1
)

echo [1/4] Compiling bootloader...
arm-none-eabi-gcc ^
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
arm-none-eabi-objcopy -O binary build/bootloader.elf build/bootloader.bin

echo [3/4] Generating Intel HEX...
arm-none-eabi-objcopy -O ihex build/bootloader.elf build/bootloader.hex

echo [4/4] Analyzing size...
arm-none-eabi-size build/bootloader.elf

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
echo   1. Flash using J-Link: JLinkExe -device S32K312 -if SWD -CommandFile flash_bootloader.jlink
echo   2. Or use: flash_jlink.bat
echo.
