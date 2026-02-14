@echo off
REM ============================================================================
REM Build KL25Z Body Control Module - MBED Compatible Version
REM This version is optimized for reliable MBED interface flashing
REM ============================================================================

echo.
echo ===============================================
echo KL25Z Body Control Module - MBED Compatible
echo ===============================================
echo.

cd /d "c:\Workspace Embedded\kl25z_projects\body_control_module"

REM Check ARM GCC
where arm-none-eabi-gcc >nul 2>&1
if %ERRORLEVEL% neq 0 (
    echo ERROR: ARM GCC not found!
    pause
    exit /b 1
)

echo [INFO] Building MBED-compatible version...
echo.

REM Create build directory
mkdir build_mbed 2>nul

echo [1/4] Compiling startup (MBED compatible)...
arm-none-eabi-gcc ^
  -mcpu=cortex-m0plus ^
  -mthumb ^
  -mfloat-abi=soft ^
  -std=c99 ^
  -Wall ^
  -O1 ^
  -g ^
  -DMKL25Z4 ^
  -ffunction-sections ^
  -fdata-sections ^
  -c src/startup_mbed.c ^
  -o build_mbed/startup_mbed.o

if %ERRORLEVEL% neq 0 (
    echo ERROR: Startup compilation failed!
    pause
    exit /b 1
)

echo [2/4] Compiling main application (MBED compatible)...
arm-none-eabi-gcc ^
  -mcpu=cortex-m0plus ^
  -mthumb ^
  -mfloat-abi=soft ^
  -std=c99 ^
  -Wall ^
  -O1 ^
  -g ^
  -DMKL25Z4 ^
  -ffunction-sections ^
  -fdata-sections ^
  -c src/main_mbed.c ^
  -o build_mbed/main_mbed.o

if %ERRORLEVEL% neq 0 (
    echo ERROR: Main compilation failed!
    pause
    exit /b 1
)

echo [3/4] Linking (MBED compatible)...
arm-none-eabi-gcc ^
  build_mbed/startup_mbed.o ^
  build_mbed/main_mbed.o ^
  -mcpu=cortex-m0plus ^
  -mthumb ^
  -mfloat-abi=soft ^
  -specs=nano.specs ^
  -specs=nosys.specs ^
  -Wl,--gc-sections ^
  -Tmbed_simple.ld ^
  -Wl,-Map=build_mbed/kl25z_mbed.map ^
  -o build_mbed/kl25z_mbed.elf

if %ERRORLEVEL% neq 0 (
    echo ERROR: Linking failed!
    pause
    exit /b 1
)

echo [4/4] Generating MBED-compatible binary...
arm-none-eabi-objcopy -O binary build_mbed/kl25z_mbed.elf build_mbed/kl25z_mbed.bin

if %ERRORLEVEL% neq 0 (
    echo ERROR: Binary generation failed!
    pause
    exit /b 1
)

echo.
echo [INFO] Memory usage:
arm-none-eabi-size build_mbed/kl25z_mbed.elf

echo.
echo ===============================================
echo MBED-COMPATIBLE BUILD SUCCESSFUL!
echo ===============================================
echo.
echo Generated MBED-optimized firmware:
dir build_mbed\kl25z_mbed.bin

echo.
echo FLASHING INSTRUCTIONS (Updated):
echo ===============================================
echo.
echo 1. Wait for KL25Z board to reappear as USB drive
echo 2. Copy: build_mbed\kl25z_mbed.bin
echo 3. Paste to USB drive as: firmware.bin  
echo 4. Board will flash and reset automatically
echo.
echo This version is optimized for MBED compatibility:
echo ✅ Simplified startup code
echo ✅ Minimal linker script  
echo ✅ Reduced optimization (-O1)
echo ✅ Clean vector table
echo ✅ MBED-friendly memory layout
echo.
echo AUTOMOTIVE FEATURES TO DEMO:
echo ===============================================
echo 🟢 Green LED:   Normal operation
echo 🔵 Blue LED:    Security armed
echo 🔴 Red LED:     Engine running  
echo 🟡 Yellow LED:  Doors unlocked (Red+Green)
echo.
echo LEDs will cycle automatically every 2 seconds:
echo Green → Blue → Red → Yellow → Green...
echo.

pause