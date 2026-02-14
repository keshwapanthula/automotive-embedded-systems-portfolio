# S32K312 UART Bootloader - Quick Reference Card

## 🔌 Hardware Connections

```
┌────────────────────────────────────────┐
│  S32K312 → USB-UART Adapter            │
├────────────────────────────────────────┤
│  PTA2 (TX)  →  RX                      │
│  PTA3 (RX)  →  TX                      │
│  GND        →  GND                     │
│  PTD15      →  GND (to enter BL mode)  │
└────────────────────────────────────────┘
```

## 🚦 LED Status Indicators

| Color  | Meaning                      |
|--------|------------------------------|
| 🔴 Red  | Bootloader active            |
| 🟢 Green| Application running          |
| 🔵 Blue | Processing/Waiting           |
| 🟡 Yellow| Invalid application         |
| ⚪ White| Fault/Exception             |

## 💾 Memory Map

```
0x00000000  ├─ Bootloader (32 KB)
0x00008000  ├─ Config Area (32 KB)
0x00010000  ├─ Application (448 KB)
0x0007FFFF  └─ End of Flash
```

## 📡 Bootloader Protocol

### Frame Format
```
[0xAA][CMD][LEN][DATA...][CHK][0x55]
```

### Common Commands
| Code | Command      | Usage                           |
|------|--------------|---------------------------------|
| 0x01 | SYNC         | Test communication              |
| 0x02 | GET_VERSION  | Read bootloader version         |
| 0x03 | GET_ID       | Read chip ID                    |
| 0x07 | ERASE_APP    | Erase application               |
| 0x05 | WRITE_MEMORY | Program flash                   |
| 0x08 | JUMP_TO_APP  | Start application               |

## 🛠️ Quick Commands

### Enter Bootloader Mode
1. Connect PTD15 to GND
2. Press RESET or power cycle
3. Red LED should turn ON
4. Remove PTD15 jumper (optional)

### Upload Firmware
```bash
# Windows
python tools/firmware_update.py --port COM3 --file app.bin

# Linux
python tools/firmware_update.py --port /dev/ttyUSB0 --file app.bin
```

### Build Bootloader
```bash
# Compile bootloader
arm-none-eabi-gcc -mcpu=cortex-m7 -mthumb -O2 \
  -T linker/s32k312_bootloader.ld \
  -o build/bootloader.elf \
  src/bootloader/*.c

# Generate binary
arm-none-eabi-objcopy -O binary build/bootloader.elf build/bootloader.bin
```

### Build Application
```bash
# Compile application
arm-none-eabi-gcc -mcpu=cortex-m7 -mthumb -O2 \
  -T linker/s32k312_application.ld \
  -o build/application.elf \
  src/main.c src/application/**/*.c

# Generate binary
arm-none-eabi-objcopy -O binary build/application.elf build/application.bin
```

## 🔧 Troubleshooting

### Can't Connect to Bootloader
- ✓ Check boot pin (PTD15) is grounded during reset
- ✓ Verify UART wiring (TX↔RX, RX↔TX)
- ✓ Confirm correct COM port
- ✓ Check baud rate (115200)
- ✓ Use 3.3V UART adapter (NOT 5V!)

### Programming Failed
- ✓ Run erase first (don't use --no-erase)
- ✓ Check power supply stability
- ✓ Use shorter cables
- ✓ Try lower baud rate: --baudrate 57600

### Application Won't Start
- ✓ Verify linker script (application.ld)
- ✓ Check stack pointer at 0x00010000
- ✓ Check reset vector at 0x00010004
- ✓ Rebuild with correct settings

## ⚙️ Configuration

### Change Baud Rate
Edit `S32K312_Bootloader_Config.h`:
```c
#define BL_UART_BAUD_RATE  115200U  // Change to desired rate
```

### Change Boot Pin
Edit `S32K312_Bootloader_Config.h`:
```c
#define BL_BOOT_PIN        15U  // PTD15 (change pin number)
#define BL_BOOT_PIN_ACTIVE_STATE  0U  // 0=Active LOW, 1=Active HIGH
```

### Adjust Memory Layout
Edit `linker/s32k312_bootloader.ld` and `linker/s32k312_application.ld`:
```ld
FLASH_BL  (rx) : ORIGIN = 0x00000000, LENGTH = 32K
FLASH_APP (rx) : ORIGIN = 0x00010000, LENGTH = 448K
```

## 📊 Performance

| Operation             | Time     |
|-----------------------|----------|
| Erase (448 KB)        | ~5 sec   |
| Program (64 KB)       | ~6 sec   |
| Verify (64 KB)        | ~6 sec   |
| **Total (typical)**   | **~17s** |

## 🔐 Security Notes

**Current**: Basic protection (bounds checking, checksum)

**Recommended for Production**:
- Add cryptographic signature verification
- Implement secure boot
- Enable anti-rollback protection
- Use encrypted firmware

## 📚 Resources

- Full Guide: `docs/S32K312_UART_BOOTLOADER_GUIDE.md`
- OS/Bootloader Theory: `docs/OS_BOOTLOADER_GUIDE.md`
- Config Header: `src/bootloader/S32K312_Bootloader_Config.h`
- Python Script: `tools/firmware_update.py`

## 🎯 Typical Workflow

```
1. Build bootloader  → Flash once with debugger
2. Build application → Flash via UART
3. Update firmware   → Flash via UART
4. Field updates     → Flash via UART
```

## 🚀 Quick Start (3 Steps)

```bash
# 1. Install dependencies
pip install pyserial

# 2. Connect hardware
#    - PTA2 → RX, PTA3 → TX, GND → GND
#    - PTD15 → GND, then RESET

# 3. Upload firmware
python tools/firmware_update.py --port COM3 --file app.bin
```

---

**Version**: 1.0  
**Target**: S32K312MINI-EVB  
**Updated**: January 2026
