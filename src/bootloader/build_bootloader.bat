@echo off
REM S32K312 Bootloader Build Script
REM This script builds the bootloader using Windows Command Prompt

echo ========================================
echo S32K312 Bootloader Build Script
echo ========================================

REM Check if we're in the right directory
if not exist "Bootloader_main.c" (
    echo Error: Please run this script from the bootloader source directory
    echo Expected files: Bootloader_main.c, S32K312_Bootloader_Config.c, etc.
    pause
    exit /b 1
)

REM Set toolchain path - adjust this for your S32DS installation
set TOOLCHAIN_PATH=C:\NXP\S32DS.3.5\S32DS\build_tools\gcc_v10.2\gcc-10.2-arm32-eabi\bin
set PATH=%TOOLCHAIN_PATH%;%PATH%

echo Checking toolchain...
arm-none-eabi-gcc --version >nul 2>&1
if errorlevel 1 (
    echo Error: ARM GCC toolchain not found!
    echo Please check S32DS installation and update TOOLCHAIN_PATH in this script
    echo Expected location: C:\NXP\S32DS.3.5\S32DS\build_tools\gcc_v10.2\gcc-10.2-arm32-eabi\bin
    pause
    exit /b 1
)

REM Create build directory
if not exist "build" mkdir build

echo Building bootloader...

REM Compile source files
echo Compiling Bootloader_main.c...
arm-none-eabi-gcc -mcpu=cortex-m7 -mthumb -mfloat-abi=hard -mfpu=fpv5-d16 ^
    -Os -Wall -Wextra -fdata-sections -ffunction-sections ^
    -DS32K312 -DBOOTLOADER_BUILD ^
    -I. -I../../../CMSIS/Core/Include -I../../../CMSIS/Device/S32K3/Include ^
    -c Bootloader_main.c -o build/Bootloader_main.o

echo Compiling S32K312_Bootloader_Config.c...
arm-none-eabi-gcc -mcpu=cortex-m7 -mthumb -mfloat-abi=hard -mfpu=fpv5-d16 ^
    -Os -Wall -Wextra -fdata-sections -ffunction-sections ^
    -DS32K312 -DBOOTLOADER_BUILD ^
    -I. -I../../../CMSIS/Core/Include -I../../../CMSIS/Device/S32K3/Include ^
    -c S32K312_Bootloader_Config.c -o build/S32K312_Bootloader_Config.o

REM Check if we have other source files and compile them
if exist "Bootloader.c" (
    echo Compiling Bootloader.c...
    arm-none-eabi-gcc -mcpu=cortex-m7 -mthumb -mfloat-abi=hard -mfpu=fpv5-d16 ^
        -Os -Wall -Wextra -fdata-sections -ffunction-sections ^
        -DS32K312 -DBOOTLOADER_BUILD ^
        -I. -I../../../CMSIS/Core/Include -I../../../CMSIS/Device/S32K3/Include ^
        -c Bootloader.c -o build/Bootloader.o
)

if exist "Bootloader_Protocol.c" (
    echo Compiling Bootloader_Protocol.c...
    arm-none-eabi-gcc -mcpu=cortex-m7 -mthumb -mfloat-abi=hard -mfpu=fpv5-d16 ^
        -Os -Wall -Wextra -fdata-sections -ffunction-sections ^
        -DS32K312 -DBOOTLOADER_BUILD ^
        -I. -I../../../CMSIS/Core/Include -I../../../CMSIS/Device/S32K3/Include ^
        -c Bootloader_Protocol.c -o build/Bootloader_Protocol.o
)

if exist "S32K312_Uart.c" (
    echo Compiling S32K312_Uart.c...
    arm-none-eabi-gcc -mcpu=cortex-m7 -mthumb -mfloat-abi=hard -mfpu=fpv5-d16 ^
        -Os -Wall -Wextra -fdata-sections -ffunction-sections ^
        -DS32K312 -DBOOTLOADER_BUILD ^
        -I. -I../../../CMSIS/Core/Include -I../../../CMSIS/Device/S32K3/Include ^
        -c S32K312_Uart.c -o build/S32K312_Uart.o
)

REM Link all object files
echo Linking bootloader...
arm-none-eabi-gcc -mcpu=cortex-m7 -mthumb -mfloat-abi=hard -mfpu=fpv5-d16 ^
    -specs=nano.specs -Tlinker/S32K312_bootloader.ld ^
    -Wl,-Map=build/S32K312_Bootloader.map,--cref -Wl,--gc-sections ^
    build/*.o -lc -lm -lnosys ^
    -o build/S32K312_Bootloader.elf

REM Check if linking was successful
if not exist "build\S32K312_Bootloader.elf" (
    echo Error: Linking failed!
    pause
    exit /b 1
)

REM Create HEX file for flashing
echo Creating HEX file...
arm-none-eabi-objcopy -O ihex build/S32K312_Bootloader.elf build/S32K312_Bootloader.hex

REM Create BIN file
echo Creating BIN file...
arm-none-eabi-objcopy -O binary build/S32K312_Bootloader.elf build/S32K312_Bootloader.bin

REM Show memory usage
echo.
echo Memory Usage:
arm-none-eabi-size --format=berkeley build/S32K312_Bootloader.elf

echo.
echo ========================================
echo Build completed successfully!
echo ========================================
echo Output files:
echo   build/S32K312_Bootloader.elf  - Debug executable
echo   build/S32K312_Bootloader.hex  - Intel HEX for flashing
echo   build/S32K312_Bootloader.bin  - Binary file
echo   build/S32K312_Bootloader.map  - Memory map
echo.
echo To flash the bootloader:
echo 1. Open S32DS
echo 2. Use Debug Configuration with S32K312 target
echo 3. Load build/S32K312_Bootloader.elf
echo.

pause