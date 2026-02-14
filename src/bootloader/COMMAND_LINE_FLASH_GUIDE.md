# S32K312 Bootloader Command Line Flashing Guide

This guide shows how to flash the bootloader using command-line tools instead of S32DS IDE.

## Prerequisites

Before using command-line tools, ensure you have built the bootloader:

```bash
cd "c:\Workspace Embedded\src\bootloader"
build_bootloader.bat
```

This should create `build\Simple_Bootloader.hex` (728 bytes).

## Option 1: J-Link Commander

### Installation
1. Download J-Link Software from [SEGGER website](https://www.segger.com/downloads/jlink/)
2. Install and ensure J-Link tools are in PATH

### Flash Process
```bash
# Run the automated J-Link flash script
flash_jlink.bat
```

### Manual J-Link Commands
If you prefer manual control:
```bash
# Start J-Link Commander
JLink.exe -device S32K312 -if SWD -speed 4000

# In J-Link prompt:
J-Link> r          # Reset and halt
J-Link> h          # Halt
J-Link> erase      # Erase flash
J-Link> loadfile build\Simple_Bootloader.hex
J-Link> r          # Reset
J-Link> g          # Go/run
J-Link> qc         # Quit
```

## Option 2: OpenOCD

### Installation
1. Download OpenOCD from [official website](http://openocd.org/getting-openocd/)
2. Extract and add to PATH
3. Ensure S32K3xx support is included

### Flash Process
```bash
# Run the automated OpenOCD flash script
flash_openocd.bat
```

### Manual OpenOCD Commands
If you prefer manual control:
```bash
# Start OpenOCD with S32K312 configuration
openocd -f interface/cmsis-dap.cfg -f target/nxp_s32k3xx.cfg

# In telnet session (port 4444):
telnet localhost 4444

# OpenOCD commands:
> reset halt
> flash erase_sector 0 0 15
> flash write_image erase build/Simple_Bootloader.hex 0x00000000
> verify_image build/Simple_Bootloader.hex 0x00000000
> reset run
> shutdown
```

## Hardware Setup

1. **Connect S32K312 EVB**
   - USB cable to OpenSDA port (J7)
   - Power LED should be on

2. **Verify Connection**
   ```bash
   # For J-Link
   JLink.exe -device S32K312 -if SWD
   
   # For OpenOCD
   openocd -f interface/cmsis-dap.cfg -f target/nxp_s32k3xx.cfg
   ```

## Testing After Flash

### 1. Normal Boot Test
- Press **Reset** button
- **Blue LED** should blink briefly (checking for application)
- **Yellow LED** should flash (no application found - expected)

### 2. Bootloader Mode Test
- Hold **SW2** button
- Press **Reset** button while holding SW2
- **Red LED** should flash slowly (bootloader mode active)

### 3. Serial Output (Optional)
Connect UART to view debug messages:
- **UART1**: PTB0 (TX), PTB1 (RX) 
- **Baud Rate**: 115200
- **Format**: 8N1

Expected output:
```
S32K312 Simple Bootloader v1.0
Boot pin not pressed, checking application...
No valid application found at 0x00010000
Bootloader mode: Waiting for application...
```

## Troubleshooting

### Common Issues

1. **"Device not found"**
   - Check USB connection
   - Verify OpenSDA firmware is up to date
   - Try different USB port
   - Ensure no other debugger tools are running

2. **"Flash operation failed"**
   - Target may be locked - try mass erase
   - Check power supply (USB should be sufficient)
   - Verify bootloader HEX file exists

3. **"Permission denied" / "Access denied"**
   - Close S32DS IDE if running
   - Disconnect other debugger tools
   - Run command prompt as Administrator

### Alternative Methods

1. **Using S32DS Command Line**
   ```bash
   # If S32DS is installed
   flash_s32ds.exe -device S32K312 -interface SWD build\Simple_Bootloader.hex
   ```

2. **Using PyOCD** (Python-based)
   ```bash
   pip install pyocd
   pyocd flash -t s32k312 build\Simple_Bootloader.hex
   ```

## Memory Layout Verification

After flashing, you can verify the bootloader is at the correct location:

### J-Link Verification
```bash
JLink.exe -device S32K312 -if SWD
J-Link> mem 0x00000000 0x100    # Read first 256 bytes
```

### OpenOCD Verification
```bash
# In OpenOCD telnet session
> mdw 0x00000000 64    # Read first 256 bytes (64 words)
```

You should see the bootloader vector table starting at 0x00000000.

## Performance Metrics

- **Flash Time**: ~5-10 seconds
- **Bootloader Size**: 728 bytes
- **Flash Usage**: 32KB reserved (bootloader region)
- **Boot Time**: <100ms to application check

## Next Steps

After successful flashing:
1. Create a test application for address 0x00010000
2. Test bootloader-to-application jump
3. Implement UART-based application loading
4. Add CRC verification for application integrity

The bootloader is now ready for development and testing!