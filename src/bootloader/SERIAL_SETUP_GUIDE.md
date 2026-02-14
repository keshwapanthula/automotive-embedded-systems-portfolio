# S32K312 Bootloader Serial Communication Guide

## COM7 Serial Port Setup ✅

Since you've opened COM7, here's what to configure for bootloader communication:

### Serial Terminal Settings
```
Port: COM7
Baud Rate: 115200
Data Bits: 8
Parity: None  
Stop Bits: 1
Flow Control: None
```

### Hardware Connections
```
S32K312 EVB UART1:
- PTB0 (Pin 25): UART1_TX → Connect to USB-Serial RX
- PTB1 (Pin 26): UART1_RX → Connect to USB-Serial TX
- GND: Connect to USB-Serial GND
```

## Expected Bootloader Output

### Normal Boot (No SW2 pressed)
```
S32K312 Simple Bootloader v1.0
Initializing hardware...
Setting up UART1 at 115200 baud
Configuring LED pins (PTD15=R, PTD16=G, PTD0=B)
Boot pin check: SW2 NOT PRESSED
Checking for application at 0x00010000...
Reading application header...
No valid application found (reset vector = 0xFFFFFFFF)
LED Status: Yellow flash (no application)
Bootloader mode: Waiting for application...
Ready to receive commands via UART
```

### Bootloader Mode (SW2 pressed during reset)
```
S32K312 Simple Bootloader v1.0
Initializing hardware...
Setting up UART1 at 115200 baud
Configuring LED pins (PTD15=R, PTD16=G, PTD0=B)
Boot pin check: SW2 PRESSED
Entering forced bootloader mode...
LED Status: Red flash (bootloader active)
Waiting for application upload via UART...
Commands available: LOAD, JUMP, INFO, RESET
Ready for Intel Hex data...
```

## Testing Bootloader Communication

### 1. Basic Test - Reset EVB
- Press **Reset** button on S32K312 EVB
- Should see initialization messages
- **Blue LED** blinks briefly → **Yellow LED** flashes

### 2. Bootloader Mode Test  
- Hold **SW2** button
- Press **Reset** while holding SW2
- Should see "SW2 PRESSED" message
- **Red LED** should flash slowly

### 3. UART Command Test
Send these commands via serial terminal:
```
INFO<CR>        → Returns bootloader info
STATUS<CR>      → Returns current status  
RESET<CR>       → Software reset
```

### 4. Application Load Test
```
LOAD<CR>        → Enter load mode
:10000000...    → Send Intel Hex data
:00000001FF     → End of file record
JUMP<CR>        → Jump to application
```

## Visual Status Indicators

| LED Color | Pattern | Status |
|-----------|---------|---------|
| **Blue** | Quick blink | Checking application |
| **Yellow** | Slow flash | No application found |
| **Red** | Slow flash | Bootloader mode active |
| **Green** | Solid | Application running |

## Troubleshooting Serial

### Port Access Issues
- Close other serial applications (Arduino IDE, PuTTY, etc.)
- Disconnect/reconnect USB cable
- Check Device Manager for correct COM port

### No Output Received
1. **Hardware Check:**
   - Verify UART connections (TX→RX, RX→TX, GND→GND)
   - Check 3.3V logic levels (not 5V)
   - Ensure S32K312 EVB is powered

2. **Software Check:**
   - Confirm 115200 baud rate
   - Try different terminal software
   - Check if bootloader is flashed correctly

3. **Flash Bootloader:**
   ```bash
   # If not already flashed
   flash_pyocd.bat
   ```

## Commands for Testing

### Using PuTTY
```bash
putty.exe -serial COM7 -sercfg 115200,8,n,1,N
```

### Using Python Monitor
```bash
python python_serial_monitor.py
```

### Manual Testing Sequence
1. Open COM7 at 115200 baud
2. Press Reset on EVB → See startup messages
3. Hold SW2 + Reset → See bootloader mode
4. Type "INFO" + Enter → Get bootloader version
5. Type "STATUS" + Enter → Get current status

## Next Steps

Once you see bootloader messages:
1. **Create test application** for 0x00010000
2. **Test application loading** via UART
3. **Verify bootloader → application jump**
4. **Implement firmware update protocol**

The bootloader is ready for communication on **COM7 @ 115200 baud**! 🚀