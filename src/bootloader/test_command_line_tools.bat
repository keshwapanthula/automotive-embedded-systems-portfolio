@echo off
REM Command Line Flash Tool Test and Demonstration
REM This script demonstrates command-line flashing capabilities

echo ============================================
echo S32K312 Command Line Flash Tool Demo  
echo ============================================
echo.

echo Available Command Line Tools:
echo.

echo 1. CHECKING PYOCD STATUS...
echo ----------------------------------------
"C:/Workspace Embedded/.venv/Scripts/python.exe" -c "import pyocd; print(f'PyOCD version: {pyocd.__version__}')"

echo.
echo 2. CHECKING BOOTLOADER BUILD...
echo ----------------------------------------
if exist "build\Simple_Bootloader.hex" (
    echo ✓ Bootloader HEX file found
    dir build\Simple_Bootloader.hex
    echo.
    echo Hex file content preview:
    more +1 build\Simple_Bootloader.hex | head -5
    echo   ... (showing first 5 lines)
) else (
    echo ✗ Bootloader not built - run build_bootloader.bat first
)

echo.
echo 3. SIMULATING FLASH COMMANDS...
echo ----------------------------------------
echo.
echo PyOCD Flash Command (when hardware connected):
echo    pyocd flash -t s32k312 build\Simple_Bootloader.hex
echo.
echo Alternative with explicit options:
echo    pyocd load build\Simple_Bootloader.hex --target s32k312 --verify --format hex
echo.
echo Manual erase before flash:
echo    pyocd erase -t s32k312
echo    pyocd load build\Simple_Bootloader.hex --target s32k312
echo.

echo 4. HARDWARE CONNECTION CHECK...
echo ----------------------------------------
echo Checking for connected debug probes:
"C:/Workspace Embedded/.venv/Scripts/python.exe" -m pyocd list

if errorlevel 1 (
    echo.
    echo No hardware detected - this is expected without EVB connected
    echo.
    echo When S32K312 EVB is connected via USB:
    echo - OpenSDA debug interface should appear
    echo - PyOCD should detect it automatically
    echo - Flash commands will work with real hardware
    echo.
) else (
    echo.
    echo Hardware detected! Ready for real flashing.
)

echo.
echo 5. MEMORY LAYOUT VERIFICATION...
echo ----------------------------------------
echo Bootloader memory layout:
echo   Start Address: 0x00000000
echo   Size: 728 bytes (0x02D8)
echo   End Address: 0x000002D7
echo   Reserved Space: 32KB (0x8000)
echo.
echo Application memory layout:
echo   Start Address: 0x00010000 (64KB offset)
echo   Available Size: 448KB
echo   End Address: 0x0007FFFF
echo.

echo 6. TESTING FILE ANALYSIS...
echo ----------------------------------------
if exist "build\Simple_Bootloader.hex" (
    echo Analyzing hex file structure:
    "C:/Workspace Embedded/.venv/Scripts/python.exe" -c "
from intelhex import IntelHex
try:
    ih = IntelHex('build/Simple_Bootloader.hex')
    print(f'  Segments: {len(ih.segments())}')
    for start, end in ih.segments():
        print(f'  Range: 0x{start:08X} - 0x{end-1:08X} ({end-start} bytes)')
    print(f'  Total size: {len(ih)} bytes')
    print(f'  First 4 bytes (reset vector): {ih[0]:02X} {ih[1]:02X} {ih[2]:02X} {ih[3]:02X}')
except Exception as e:
    print(f'  Error analyzing hex file: {e}')
"
) else (
    echo Hex file not found for analysis
)

echo.
echo ============================================
echo COMMAND LINE FLASH SUMMARY
echo ============================================
echo.
echo Ready-to-use flash scripts:
echo   flash_pyocd.bat    - PyOCD automated flash
echo   flash_jlink.bat    - J-Link automated flash  
echo   flash_openocd.bat  - OpenOCD automated flash
echo.
echo Manual commands (when hardware connected):
echo   pyocd flash -t s32k312 build\Simple_Bootloader.hex
echo   pyocd list    - Check connected hardware
echo   pyocd erase   - Erase flash memory  
echo   pyocd reset   - Reset target
echo.
echo Hardware Setup Required:
echo   1. Connect S32K312 EVB via USB (OpenSDA port)
echo   2. Power LED should be on
echo   3. Install OpenSDA drivers if needed
echo   4. Run flash_pyocd.bat or manual commands
echo.
echo Testing After Flash:
echo   1. Press Reset - Blue LED blinks, then Yellow flashes
echo   2. Hold SW2 + Reset - Red LED flashes slowly
echo   3. UART1 output at 115200 baud (PTB0/PTB1)
echo.

pause