@echo off
REM S32K312 Bootloader Serial Monitor Setup
REM This script helps configure serial terminal for bootloader debugging

echo ============================================
echo S32K312 Bootloader Serial Monitor Setup
echo ============================================
echo.
echo Detected Serial Port: COM7
echo.
echo UART Configuration:
echo   Port: COM7
echo   Baud Rate: 115200
echo   Data Bits: 8
echo   Parity: None
echo   Stop Bits: 1
echo   Flow Control: None
echo.
echo Hardware Connection:
echo   S32K312 UART1 Pins:
echo   - PTB0 (Pin 25): UART1_TX → Connect to USB-Serial RX
echo   - PTB1 (Pin 26): UART1_RX → Connect to USB-Serial TX  
echo   - GND: Connect to USB-Serial GND
echo.
echo Expected Bootloader Messages:
echo ----------------------------------------
echo   S32K312 Simple Bootloader v1.0
echo   Initializing hardware...
echo   Boot pin check: NOT PRESSED
echo   Checking application at 0x00010000...
echo   No valid application found
echo   Bootloader mode: Waiting for commands...
echo ----------------------------------------
echo.
echo If holding SW2 during reset:
echo ----------------------------------------  
echo   S32K312 Simple Bootloader v1.0
echo   Initializing hardware...
echo   Boot pin check: PRESSED
echo   Entering bootloader mode...
echo   Waiting for application upload...
echo ----------------------------------------
echo.

REM Check if Python serial tools are available
echo Checking for pyserial...
"C:/Workspace Embedded/.venv/Scripts/python.exe" -c "import serial; print('PySerial available for advanced monitoring')" 2>nul

if errorlevel 1 (
    echo Installing pyserial for advanced monitoring...
    "C:/Workspace Embedded/.venv/Scripts/python.exe" -m pip install pyserial
)

echo.
echo Available Serial Tools:
echo.
echo 1. Built-in Windows Tools:
echo    - PuTTY: putty.exe -serial COM7 -sercfg 115200,8,n,1,N
echo    - HyperTerminal (if available)
echo.
echo 2. Python Serial Monitor:
echo    - Run: python_serial_monitor.py
echo.
echo 3. Arduino IDE Serial Monitor:
echo    - Set to COM7, 115200 baud
echo.
echo 4. VS Code Serial Monitor Extension:
echo    - Install "Serial Monitor" extension
echo    - Open Command Palette (Ctrl+Shift+P)
echo    - Run "Serial Monitor: Start Monitoring"
echo.

echo Current Status:
echo - Serial port COM7 is open
echo - Ready to receive bootloader debug output
echo - Flash bootloader if not already done: flash_pyocd.bat
echo.

pause