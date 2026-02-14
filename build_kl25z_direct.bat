@echo off
REM ============================================================================
REM Direct GCC Build script for KL25Z Body Control Module
REM (Alternative to Makefile when 'make' is not available)
REM ============================================================================

echo.
echo =============================================
echo KL25Z Body Control Module - Direct Build  
echo =============================================
echo.

cd /d c:\Workspace Embedded\kl25z_projects\body_control_module

REM Check if ARM GCC is in PATH
where arm-none-eabi-gcc >nul 2>&1
if %ERRORLEVEL% neq 0 (
    echo ERROR: arm-none-eabi-gcc not found in PATH!
    echo Please install ARM GCC toolchain and add to PATH
    echo Download from: https://developer.arm.com/downloads/-/gnu-rm
    pause
    exit /b 1
)

echo [INFO] ARM GCC Toolchain found
arm-none-eabi-gcc --version | findstr "arm-none-eabi-gcc"

REM Create build directory
if not exist build mkdir build

echo.
echo [1/4] Compiling startup code...
arm-none-eabi-gcc ^
  -mcpu=cortex-m0plus ^
  -mthumb ^
  -mfloat-abi=soft ^
  -std=c99 ^
  -Wall ^
  -Wextra ^
  -O2 ^
  -g3 ^
  -DMKL25Z4 ^
  -DARM_MATH_CM0PLUS ^
  -ffunction-sections ^
  -fdata-sections ^
  -fno-builtin-printf ^
  -c src/startup_kl25z.c ^
  -o build/startup_kl25z.o

if %ERRORLEVEL% neq 0 (
    echo ERROR: Startup compilation failed!
    pause
    exit /b 1
)

echo [2/4] Compiling main application...
arm-none-eabi-gcc ^
  -mcpu=cortex-m0plus ^
  -mthumb ^
  -mfloat-abi=soft ^
  -std=c99 ^
  -Wall ^
  -Wextra ^
  -O2 ^
  -g3 ^
  -DMKL25Z4 ^
  -DARM_MATH_CM0PLUS ^
  -ffunction-sections ^
  -fdata-sections ^
  -fno-builtin-printf ^
  -c src/main.c ^
  -o build/main.o

if %ERRORLEVEL% neq 0 (
    echo ERROR: Main compilation failed!
    pause
    exit /b 1
)

echo [3/4] Linking ELF file...
arm-none-eabi-gcc ^
  build/startup_kl25z.o ^
  build/main.o ^
  -mcpu=cortex-m0plus ^
  -mthumb ^
  -mfloat-abi=soft ^
  -specs=nano.specs ^
  -specs=nosys.specs ^
  -Wl,--gc-sections ^
  -Wl,--print-memory-usage ^
  -TMKL25Z128VLK4.ld ^
  -Wl,-Map=build/kl25z_bcm.map ^
  -o build/kl25z_bcm.elf

if %ERRORLEVEL% neq 0 (
    echo ERROR: Linking failed!
    pause
    exit /b 1
)

echo [4/4] Generating binary and hex files...
arm-none-eabi-objcopy -O binary build/kl25z_bcm.elf build/kl25z_bcm.bin
arm-none-eabi-objcopy -O ihex build/kl25z_bcm.elf build/kl25z_bcm.hex

if %ERRORLEVEL% neq 0 (
    echo ERROR: Binary generation failed!
    pause
    exit /b 1
)

echo.
echo [INFO] Analyzing memory usage...
arm-none-eabi-size build/kl25z_bcm.elf

echo.
echo =============================================
echo Build Successful!
echo =============================================
echo.
echo Generated files:
dir build\*.bin build\*.hex build\*.elf 2>nul

echo.
echo Memory Layout:
echo   Flash: 128KB (0x00000000 - 0x0001FFFF)
echo   RAM:   16KB  (0x1FFFF000 - 0x20002FFF)
echo.
echo Next Steps:
echo 1. Connect KL25Z board via USB
echo 2. Board should appear as USB drive (MBED/KL25Z)
echo 3. Copy build\kl25z_bcm.bin to USB drive as firmware.bin
echo.
echo For multi-board system:
echo 1. Flash S32K312: run build_and_flash.bat
echo 2. Connect CAN bus between boards
echo 3. Test automotive scenarios
echo.

pause