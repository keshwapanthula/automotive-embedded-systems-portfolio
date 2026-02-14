# S32K312 Command-Line Flash Tools - Complete Setup

You now have multiple command-line tools ready for flashing the S32K312 bootloader:

## ✅ What's Ready

### 1. Built Bootloader
- **File**: `build\Simple_Bootloader.hex`
- **Size**: 728 bytes 
- **Memory**: 0x00000000-0x000002D7
- **Reset Vector**: 0x20002000 (valid ARM Cortex-M7)

### 2. PyOCD Flash Tool (✅ INSTALLED)
```bash
# Automated script
flash_pyocd.bat

# Manual commands
"C:/Workspace Embedded/.venv/Scripts/python.exe" -m pyocd flash -t s32k312 build\Simple_Bootloader.hex
"C:/Workspace Embedded/.venv/Scripts/python.exe" -m pyocd list
"C:/Workspace Embedded/.venv/Scripts/python.exe" -m pyocd erase -t s32k312
```

### 3. J-Link Flash Tool (script ready)
```bash
# Automated script (requires J-Link installation)
flash_jlink.bat

# Manual installation needed
# Download from: https://www.segger.com/downloads/jlink/
```

### 4. OpenOCD Flash Tool (script ready)
```bash
# Automated script (requires OpenOCD installation)  
flash_openocd.bat

# Manual installation needed
# Download from: http://openocd.org/getting-openocd/
```

## 🔧 Usage Instructions

### Quick Start (PyOCD - Recommended)
1. **Connect Hardware**
   - USB cable to S32K312 EVB OpenSDA port
   - Power LED should be on

2. **Flash Bootloader**
   ```bash
   cd "c:\Workspace Embedded\src\bootloader"
   flash_pyocd.bat
   ```

3. **Test Results**
   - Press Reset: Blue blink → Yellow flash (no app)
   - Hold SW2 + Reset: Red flash (bootloader mode)

### Manual PyOCD Commands
```bash
# Check connected hardware
"C:/Workspace Embedded/.venv/Scripts/python.exe" -m pyocd list

# Flash with verification
"C:/Workspace Embedded/.venv/Scripts/python.exe" -m pyocd flash -t s32k312 build\Simple_Bootloader.hex --verify

# Erase before flash (if needed)
"C:/Workspace Embedded/.venv/Scripts/python.exe" -m pyocd erase -t s32k312

# Reset target
"C:/Workspace Embedded/.venv/Scripts/python.exe" -m pyocd reset -t s32k312
```

### Advanced Usage
```bash
# Flash with specific options
"C:/Workspace Embedded/.venv/Scripts/python.exe" -m pyocd load build\Simple_Bootloader.hex --target s32k312 --base 0x0 --format hex

# Interactive commander mode
"C:/Workspace Embedded/.venv/Scripts/python.exe" -m pyocd commander -t s32k312

# Memory dump for verification
"C:/Workspace Embedded/.venv/Scripts/python.exe" -m pyocd commander -t s32k312 -c "read mem 0x0 0x100"
```

## 📊 Analysis Tools

### Hex File Analysis
```python
# Python script to analyze hex file
from intelhex import IntelHex
ih = IntelHex('build/Simple_Bootloader.hex')
print(f'Segments: {ih.segments()}')
print(f'Size: {len(ih)} bytes')
print(f'Reset Vector: 0x{ih[0]:02X}{ih[1]:02X}{ih[2]:02X}{ih[3]:02X}')
```

### Memory Layout Verification
- **Bootloader**: 0x00000000-0x00007FFF (32KB reserved)
- **Application**: 0x00010000-0x0007FFFF (448KB available)
- **RAM**: 0x20000000-0x2000FFFF (64KB)

## 🔍 Troubleshooting

### No Hardware Detected
```bash
# Check drivers
# Windows: Device Manager → Universal Serial Bus devices
# Look for "OpenSDA" or "CMSIS-DAP" device

# Try different USB port
# Update OpenSDA firmware if needed
```

### Flash Failures
```bash
# Try manual erase first
"C:/Workspace Embedded/.venv/Scripts/python.exe" -m pyocd erase -t s32k312

# Check target connection
"C:/Workspace Embedded/.venv/Scripts/python.exe" -m pyocd list --targets | findstr s32

# Use alternative target if s32k312 not found
"C:/Workspace Embedded/.venv/Scripts/python.exe" -m pyocd flash -t s32k344 build\Simple_Bootloader.hex
```

### Permission Issues
- Run Command Prompt as Administrator
- Close S32DS IDE if running
- Disconnect other debugger tools

## 🚀 Next Steps

1. **Create Test Application**
   - Build simple app at 0x00010000
   - Test bootloader-to-app jump

2. **Add UART Communication**
   - Connect UART1 (PTB0/PTB1)
   - Implement bootloader commands

3. **Production Workflow**
   - Batch flash multiple boards
   - Add verification scripts
   - Automate testing

## 📋 Available Scripts

| Script | Purpose | Requirements |
|--------|---------|-------------|
| `build_bootloader.bat` | Build bootloader | ARM GCC installed |
| `flash_pyocd.bat` | Flash with PyOCD | ✅ Ready to use |
| `flash_jlink.bat` | Flash with J-Link | J-Link software needed |
| `flash_openocd.bat` | Flash with OpenOCD | OpenOCD installation needed |
| `test_command_line_tools.bat` | Demo all tools | For testing |

**Your command-line flash setup is complete and ready to use!** 🎯