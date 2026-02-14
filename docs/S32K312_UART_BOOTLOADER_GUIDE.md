# S32K312 UART Bootloader - Complete Setup Guide

## Overview

This guide provides step-by-step instructions for setting up and using the UART bootloader on the **S32K312MINI-EVB** board.

The bootloader enables firmware updates via UART without requiring a debugger (J-Link/OpenOCD), making field updates simple and accessible.

## Hardware Requirements

- **S32K312MINI-EVB** development board
- **USB-to-UART adapter** (3.3V logic level)
  - Examples: FTDI FT232RL, CP2102, PL2303
  - **CRITICAL**: Must be 3.3V compatible (NOT 5V!)
- **Jumper wire** for boot pin control
- **USB cable** for power and initial bootloader programming
- **PC** with Python 3.7+ and pyserial

## Memory Layout

```
┌─────────────────────────────────────┐ 0x00000000
│  Bootloader (32 KB)                 │
│  - Bootloader code                  │
│  - UART driver                      │
│  - Flash programming routines       │
├─────────────────────────────────────┤ 0x00008000
│  Configuration Area (32 KB)         │
│  - Bootloader settings              │
│  - Reserved for future use          │
├─────────────────────────────────────┤ 0x00010000
│  Application (448 KB)               │
│  - User application code            │
│  - Vector table @ 0x00010000        │
│                                     │
│                                     │
└─────────────────────────────────────┘ 0x0007FFFF
```

## Pin Configuration

### UART Pins (LPUART1)

| Signal | Pin  | Function | Notes                    |
|--------|------|----------|--------------------------|
| TX     | PTA2 | Output   | Connect to RX of adapter |
| RX     | PTA3 | Input    | Connect to TX of adapter |
| GND    | GND  | Ground   | Common ground required   |

### Boot Control Pin

| Signal    | Pin   | Function | Notes                              |
|-----------|-------|----------|------------------------------------|
| BOOT_PIN  | PTD15 | Input    | Pull LOW to enter bootloader mode  |
|           |       |          | Leave floating/HIGH for normal boot|

### Status LED (RGB)

| Color | Pin   | Notes                      |
|-------|-------|----------------------------|
| Red   | PTD15 | ON = Bootloader mode       |
| Green | PTD16 | ON = Application running   |
| Blue  | PTD0  | ON = Waiting/Processing    |

**Note**: LEDs are **active LOW** on S32K312MINI-EVB

## Hardware Connections

### UART Wiring

```
S32K312MINI-EVB          USB-to-UART Adapter
┌──────────────┐         ┌──────────────┐
│              │         │              │
│  PTA2 (TX)   ├─────────┤  RX          │
│              │         │              │
│  PTA3 (RX)   ├─────────┤  TX          │
│              │         │              │
│  GND         ├─────────┤  GND         │
│              │         │              │
└──────────────┘         └──────────────┘
```

### Boot Pin Control

```
PTD15 ──┬── [Button] ── GND  (Press to enter bootloader)
        │
        └── [10kΩ Pull-up to 3.3V] (Optional, usually internal)
```

## Software Setup

### 1. Install Python Dependencies

```bash
# Install Python 3.7 or newer if not already installed
# Download from: https://www.python.org/downloads/

# Install pyserial library
pip install pyserial
```

### 2. Identify Serial Port

#### Windows:
- Open **Device Manager**
- Expand **Ports (COM & LPT)**
- Look for your USB-to-UART adapter (e.g., **COM3**, **COM4**)

#### Linux:
```bash
# List USB serial devices
ls -l /dev/ttyUSB*
# or
ls -l /dev/ttyACM*

# Usually /dev/ttyUSB0 or /dev/ttyUSB1
```

#### macOS:
```bash
ls -l /dev/cu.usbserial*
# or
ls -l /dev/cu.usbmodem*
```

### 3. Test Serial Connection

```bash
# Windows (replace COM3 with your port)
python -m serial.tools.miniterm COM3 115200

# Linux/macOS
python -m serial.tools.miniterm /dev/ttyUSB0 115200

# Press Ctrl+] to exit
```

## Building the Project

### 1. Build Bootloader

```bash
cd "c:\Workspace Embedded"

# Build bootloader (uses bootloader linker script)
arm-none-eabi-gcc -mcpu=cortex-m7 -mthumb -mfloat-abi=hard -mfpu=fpv5-d16 \
  -O2 -g -Wall -std=c99 \
  -DSTM32K312 -DBL_BUILD \
  -I src/bootloader \
  -I src/autosar \
  -T linker/s32k312_bootloader.ld \
  -o build/bootloader.elf \
  src/bootloader/Bootloader_main.c \
  src/bootloader/S32K312_Uart.c \
  src/bootloader/Bootloader_Protocol.c

# Generate binary
arm-none-eabi-objcopy -O binary build/bootloader.elf build/bootloader.bin

# Generate Intel HEX
arm-none-eabi-objcopy -O ihex build/bootloader.elf build/bootloader.hex
```

### 2. Build Application

```bash
# Build application (uses application linker script)
arm-none-eabi-gcc -mcpu=cortex-m7 -mthumb -mfloat-abi=hard -mfpu=fpv5-d16 \
  -O2 -g -Wall -std=c99 \
  -DSTM32K312 \
  -I src/application \
  -I src/autosar \
  -T linker/s32k312_application.ld \
  -o build/application.elf \
  src/main.c \
  src/application/ecu_manager/ECU_Manager.c \
  src/application/body_control/BCM_Controller.c

# Generate binary
arm-none-eabi-objcopy -O binary build/application.elf build/application.bin

# Generate Intel HEX
arm-none-eabi-objcopy -O ihex build/application.elf build/application.hex
```

## Programming the Bootloader (One-Time Setup)

The bootloader must be programmed once using a debugger (J-Link, OpenOCD, etc.). After that, all application updates can be done via UART.

### Method 1: Using J-Link

```bash
# Create JLinkCommands.txt:
# r
# h
# loadbin build/bootloader.bin 0x00000000
# verifybin build/bootloader.bin 0x00000000
# r
# g
# q

# Flash bootloader
JLinkExe -device S32K312 -if SWD -speed 4000 -CommandFile JLinkCommands.txt
```

### Method 2: Using OpenOCD

```bash
# Flash bootloader
openocd -f interface/jlink.cfg \
        -f target/s32k3x.cfg \
        -c "init" \
        -c "reset halt" \
        -c "flash write_image erase build/bootloader.bin 0x00000000" \
        -c "verify_image build/bootloader.bin 0x00000000" \
        -c "reset run" \
        -c "shutdown"
```

## Using the Bootloader

### Entering Bootloader Mode

1. **Power off** the S32K312MINI-EVB board
2. **Connect boot pin to GND**: Short PTD15 to GND using a jumper wire
3. **Power on** or press **RESET** button
4. **Red LED** should be ON (bootloader mode)
5. **Remove boot pin jumper** (can now stay in bootloader until jump command)

### Uploading Firmware

#### Basic Usage:

```bash
# Windows
python tools/firmware_update.py --port COM3 --file build/application.bin

# Linux
python tools/firmware_update.py --port /dev/ttyUSB0 --file build/application.bin

# macOS
python tools/firmware_update.py --port /dev/cu.usbserial-1420 --file build/application.bin
```

#### Advanced Options:

```bash
# Use Intel HEX format
python tools/firmware_update.py --port COM3 --file build/application.hex --format hex

# Skip erase step (faster if already erased)
python tools/firmware_update.py --port COM3 --file build/application.bin --no-erase

# Skip verification (faster, but not recommended)
python tools/firmware_update.py --port COM3 --file build/application.bin --no-verify

# Stay in bootloader mode (don't jump to app)
python tools/firmware_update.py --port COM3 --file build/application.bin --no-jump

# Custom baud rate (if you modified bootloader)
python tools/firmware_update.py --port COM3 --file build/application.bin --baudrate 921600
```

### Expected Output:

```
Loading firmware from build/application.bin...
✓ Loaded 32768 bytes
✓ Connected to COM3 at 115200 baud
✓ Synchronized with bootloader
✓ Bootloader version: 1.0
✓ Chip ID: 0x53324B33
Erasing application region...
✓ Application erased successfully
Programming 32768 bytes in 256 packets...
[████████████████████████████████████████] 100% (256/256) @ 0x00010000
✓ Programming completed successfully
Verifying 32768 bytes...
[████████████████████████████████████████] 100% (256/256) @ 0x00010000
✓ Verification completed successfully
Jumping to application...
✓ Jumped to application
✓ Disconnected

✓ Firmware update completed successfully!
```

## Bootloader Protocol Details

### Frame Format

```
┌────────┬────────┬────────┬──────────┬──────────┬────────┐
│ START  │ CMD    │ LENGTH │ DATA     │ CHECKSUM │ END    │
│ (0xAA) │ (1B)   │ (1B)   │ (0-255B) │ (1B)     │ (0x55) │
└────────┴────────┴────────┴──────────┴──────────┴────────┘
```

- **START**: Always 0xAA
- **CMD**: Command byte (see below)
- **LENGTH**: Number of data bytes
- **DATA**: Command-specific data
- **CHECKSUM**: Sum of CMD + LENGTH + DATA (8-bit)
- **END**: Always 0x55

### Commands

| Code | Command          | Description                       | Data Format                           |
|------|------------------|-----------------------------------|---------------------------------------|
| 0x01 | SYNC             | Synchronize with bootloader       | None                                  |
| 0x02 | GET_VERSION      | Get bootloader version            | None                                  |
| 0x03 | GET_ID           | Get chip ID                       | None                                  |
| 0x04 | READ_MEMORY      | Read from memory                  | [Addr:4B] [Len:2B]                    |
| 0x05 | WRITE_MEMORY     | Write to memory                   | [Addr:4B] [Data:N]                    |
| 0x06 | ERASE_SECTOR     | Erase flash sector                | [Addr:4B]                             |
| 0x07 | ERASE_APP        | Erase entire application          | None                                  |
| 0x08 | JUMP_TO_APP      | Jump to application               | None                                  |
| 0x09 | GET_STATUS       | Get bootloader status             | None                                  |
| 0x0A | RESET            | System reset                      | None                                  |

### Response Codes

| Code | Response         | Description                       |
|------|------------------|-----------------------------------|
| 0x00 | OK               | Command successful                |
| 0x01 | ERROR            | General error                     |
| 0x02 | BUSY             | Bootloader busy                   |
| 0x03 | INVALID_CMD      | Unknown command                   |
| 0x04 | INVALID_ADDR     | Invalid address                   |
| 0x05 | INVALID_SIZE     | Invalid size                      |
| 0x06 | FLASH_ERROR      | Flash programming error           |
| 0x07 | CRC_ERROR        | Checksum mismatch                 |

## Troubleshooting

### Problem: "Failed to synchronize with bootloader"

**Possible Causes:**
1. Boot pin not held LOW during reset
2. UART TX/RX wires swapped
3. Wrong serial port selected
4. Wrong baud rate
5. USB-to-UART adapter voltage mismatch (must be 3.3V)

**Solutions:**
- Verify boot pin (PTD15) is connected to GND during reset
- Check UART wiring: Board TX → Adapter RX, Board RX → Adapter TX
- Verify serial port in Device Manager (Windows) or `ls /dev/tty*` (Linux)
- Ensure baud rate is 115200 (default)
- Use 3.3V logic level adapter (NOT 5V!)

### Problem: "Timeout waiting for START byte"

**Possible Causes:**
1. Bootloader not running (application may have started instead)
2. UART connection issues
3. Ground not connected

**Solutions:**
- Enter bootloader mode properly (boot pin LOW during reset)
- Check red LED is ON (indicates bootloader mode)
- Verify GND connection between board and adapter
- Try resetting the board while boot pin is LOW

### Problem: "Programming failed at address 0xXXXXXXXX"

**Possible Causes:**
1. Flash protection enabled
2. Invalid address (outside application region)
3. Application not erased before programming
4. Flash wear-out (unlikely)

**Solutions:**
- Ensure erase step is not skipped (remove `--no-erase` flag)
- Verify application start address is 0x00010000
- Check flash protection settings in bootloader code
- Try full chip erase using debugger if problem persists

### Problem: "Verification failed at address 0xXXXXXXXX"

**Possible Causes:**
1. Communication errors during programming
2. Flash programming errors
3. Electromagnetic interference

**Solutions:**
- Try programming again
- Use shorter UART cables (< 30 cm recommended)
- Lower baud rate: `--baudrate 57600`
- Check power supply stability

### Problem: Application doesn't start after programming

**Possible Causes:**
1. Invalid vector table in application
2. Stack pointer not in valid RAM range
3. Application built with wrong linker script
4. Bootloader can't validate application

**Solutions:**
- Verify application linker script: `linker/s32k312_application.ld`
- Check stack pointer: First word at 0x00010000 should be 0x2000xxxx
- Check reset vector: Second word at 0x00010004 should be valid address
- Try jumping manually: `--no-jump` then reset with boot pin floating

### Problem: "Access denied" or "Permission denied" on Linux

**Solution:**
```bash
# Add user to dialout group (one-time setup)
sudo usermod -a -G dialout $USER

# Logout and login again, or:
newgrp dialout

# Alternatively, run with sudo (not recommended)
sudo python tools/firmware_update.py --port /dev/ttyUSB0 --file build/application.bin
```

## Performance Characteristics

| Parameter              | Value          | Notes                                |
|------------------------|----------------|--------------------------------------|
| Baud Rate              | 115200         | Can be changed in config             |
| Max Packet Size        | 128 bytes      | Data per write command               |
| Typical Upload Speed   | ~11 KB/s       | Depends on baud rate and packet size |
| Erase Time (448 KB)    | ~5 seconds     | Entire application region            |
| Program Time (64 KB)   | ~6 seconds     | Typical application size             |
| Verify Time (64 KB)    | ~6 seconds     | Read-back verification               |
| **Total Update Time**  | **~17 seconds**| Erase + Program + Verify             |

## Security Considerations

### Current Implementation:
- ✓ Memory bounds checking (application region only)
- ✓ Checksum verification on all frames
- ✓ Flash protection for bootloader region
- ✓ Application validation before jumping

### Production Enhancements (Recommended):
- Add cryptographic signature verification (RSA, ECDSA)
- Implement secure boot with hardware crypto engine
- Add anti-rollback protection (firmware version check)
- Enable secure debugging restrictions
- Implement secure key storage in protected flash
- Add encrypted firmware support

## Integration with Existing Bootloader

The UART bootloader can coexist with the existing UDS/CAN bootloader:

```c
/* In Bootloader_main.c */

if(S32K312_CheckBootPin() == TRUE) {
    /* Boot pin active - use UART bootloader */
    S32K312_Bootloader_Init();
    Bootloader_Protocol_Init();
    Bootloader_Protocol_ProcessCommands();
} else {
    /* Normal boot - check CAN for UDS commands */
    /* Existing CAN/UDS bootloader logic */
}
```

This allows:
- **UART** for development/field updates (simpler)
- **CAN/UDS** for production/vehicle network updates (standardized)

## References

- [S32K3 Reference Manual](https://www.nxp.com/docs/en/reference-manual/S32K3xxRM.pdf)
- [S32K312 Data Sheet](https://www.nxp.com/docs/en/data-sheet/S32K312DS.pdf)
- [LPUART Module Documentation](https://www.nxp.com/docs/en/user-guide/S32K3XXLPUARTUG.pdf)
- [Flash Memory Controller Guide](https://www.nxp.com/docs/en/user-guide/S32K3XXFTFCUG.pdf)

## Support

For issues or questions:
1. Check [Troubleshooting](#troubleshooting) section
2. Verify hardware connections
3. Test with example application
4. Check bootloader documentation: `docs/OS_BOOTLOADER_GUIDE.md`

---

**Last Updated**: January 2026  
**Version**: 1.0  
**Target Board**: S32K312MINI-EVB
