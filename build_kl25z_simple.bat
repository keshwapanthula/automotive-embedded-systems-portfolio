@echo off
REM ============================================================================
REM Simple Build script for KL25Z Body Control Module
REM Uses simplified code without CMSIS dependency
REM ============================================================================

echo.
echo =============================================
echo KL25Z Body Control Module - Simple Build  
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
  -Wno-unused-parameter ^
  -O2 ^
  -g3 ^
  -DMKL25Z4 ^
  -ffunction-sections ^
  -fdata-sections ^
  -c src/startup_kl25z.c ^
  -o build/startup_kl25z.o

if %ERRORLEVEL% neq 0 (
    echo ERROR: Startup compilation failed!
    pause
    exit /b 1
)

echo [2/4] Compiling main application (simplified version)...
arm-none-eabi-gcc ^
  -mcpu=cortex-m0plus ^
  -mthumb ^
  -mfloat-abi=soft ^
  -std=c99 ^
  -Wall ^
  -Wno-unused-parameter ^
  -O2 ^
  -g3 ^
  -DMKL25Z4 ^
  -ffunction-sections ^
  -fdata-sections ^
  -c src/main_simple.c ^
  -o build/main_simple.o

if %ERRORLEVEL% neq 0 (
    echo ERROR: Main compilation failed!
    pause
    exit /b 1
)

echo [3/4] Linking ELF file...
arm-none-eabi-gcc ^
  build/startup_kl25z.o ^
  build/main_simple.o ^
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
    echo.
    echo Common issues:
    echo 1. Linker script not found - check MKL25Z128VLK4.ld exists
    echo 2. Memory overflow - reduce code size or increase memory
    echo 3. Missing symbols - check startup code
    pause
    exit /b 1
)

echo [4/4] Generating binary and hex files...
arm-none-eabi-objcopy -O binary build/kl25z_bcm.elf build/kl25z_bcm.bin
if %ERRORLEVEL% neq 0 (
    echo ERROR: Binary generation failed!
    pause
    exit /b 1
)

arm-none-eabi-objcopy -O ihex build/kl25z_bcm.elf build/kl25z_bcm.hex
if %ERRORLEVEL% neq 0 (
    echo ERROR: HEX generation failed!  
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
if exist build\kl25z_bcm.bin echo   ✓ build\kl25z_bcm.bin
if exist build\kl25z_bcm.hex echo   ✓ build\kl25z_bcm.hex  
if exist build\kl25z_bcm.elf echo   ✓ build\kl25z_bcm.elf
if exist build\kl25z_bcm.map echo   ✓ build\kl25z_bcm.map

echo.
echo File sizes:
for %%f in (build\kl25z_bcm.*) do echo   %%f: && dir "%%f" | findstr "%%~nxf"

echo.
echo Memory Layout:
echo   Flash: 128KB (0x00000000 - 0x0001FFFF)
echo   RAM:   16KB  (0x1FFFF000 - 0x20002FFF)
echo.
echo KL25Z Body Control Module Features:
echo   ✓ Automotive CAN message simulation
echo   ✓ Door lock/unlock control
echo   ✓ Security system management  
echo   ✓ RGB LED vehicle state display
echo   ✓ Multi-ECU system demonstration
echo.
echo Flashing Instructions:
echo =============================================
echo.
echo Method 1: Drag-and-Drop (Recommended)
echo   1. Connect KL25Z board via USB
echo   2. Board appears as USB drive (MBED/KL25Z/DAPLINK)
echo   3. Copy: build\kl25z_bcm.bin
echo   4. Paste to USB drive as: firmware.bin
echo   5. Board will automatically flash and reset
echo.
echo Method 2: OpenOCD (Advanced)
echo   1. Install OpenOCD
echo   2. Connect KL25Z via USB (for debugging)  
echo   3. Run: openocd -f interface/cmsis-dap.cfg -f target/kl25z.cfg
echo        -c "program build/kl25z_bcm.bin 0x00000000 verify reset exit"
echo.
echo Multi-Board System:
echo =============================================
echo This KL25Z BCM works with S32K312 Engine ECU:
echo   1. Build S32K312: build_and_flash.bat
echo   2. Build KL25Z: build_kl25z_simple.bat  
echo   3. Connect CAN bus between boards
echo   4. Test automotive communication scenarios
echo.

pause