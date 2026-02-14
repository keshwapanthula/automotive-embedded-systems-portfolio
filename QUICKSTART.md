# Quick Start - Flash S32K312 Bootloader

## 3-Step Process

### Step 1: Build the Bootloader

```cmd
cd c:\Workspace Embedded
build_bootloader.bat
```

**Expected output:**
```
========================================
Building S32K312 UART Bootloader
========================================

[1/4] Compiling bootloader...
[2/4] Generating binary...
[3/4] Generating Intel HEX...
[4/4] Analyzing size...
   text    data     bss     dec     hex filename
   8234     108    2048   10390    2896 build/bootloader.elf

========================================
Build SUCCESSFUL!
========================================
```

### Step 2: Connect J-Link Debugger

**Hardware connections:**

```
J-Link Debugger          S32K312MINI-EVB
┌──────────────┐         ┌──────────────┐
│              │         │              │
│  SWDIO   ────┼─────────┤  SWDIO       │
│  SWCLK   ────┼─────────┤  SWCLK       │
│  GND     ────┼─────────┤  GND         │
│  VTref   ────┼─────────┤  3.3V        │ (optional)
│              │         │              │
└──────────────┘         └──────────────┘
        │
        └──── Connect to PC via USB
```

### Step 3: Flash the Bootloader

```cmd
flash_jlink.bat
```

**Expected output:**
```
========================================
Flashing S32K312 Bootloader via J-Link
========================================

Connecting to S32K312...

SEGGER J-Link Commander V7.88
Compiled Dec  7 2023 15:20:53
DLL version V7.88, compiled Dec  7 2023 15:20:43

Connecting to J-Link via USB...O.K.
Firmware: J-Link V11 compiled Dec  7 2023 13:20:28
Hardware version: V11.00
Target connection not established yet but required for command.
Device "S32K312" selected.

Connecting to target via SWD
Found SW-DP with ID 0x6BA02477
CoreSight SoC-400 or PB-SoC detected
AP map detection skipped. Manually configured AP map found.
CPUID register: 0x410FC271. Implementer code: 0x41 (ARM)
Found Cortex-M7 r1p1, Little endian.
FPUnit: 8 code (BP) slots and 0 literal slots
CoreSight components:
ROMTbl[0] @ E00FF000
[0][0]: E00FF003 CID B105100D PID 000BB4C7 ROM Table
ROMTbl[1] @ E00FF000
[1][0]: E00FE003 CID B105900D PID 000BB9A9 ROM Table
ROMTbl[2] @ E00FE000
[2][0]: E00FF003 CID B105100D PID 000BB4C7 ROM Table
Cortex-M7 identified.
Reset delay: 0 ms
Reset type NORMAL: Resets core & peripherals via SYSRESETREQ & VECTRESET bit.
Reset: Halt core after reset via DEMCR.VC_CORERESET.
Reset: Reset device via AIRCR.SYSRESETREQ.

Loading binary file build/bootloader.bin
Reading 8342 bytes data from target memory @ 0x00000000.
Comparing flash   [....................] Done.
Erasing flash     [....................] Done.
Programming flash [....................] Done.
Verifying flash   [....................] Done.
J-Link: Flash download: Bank 0 @ 0x00000000: 1 range affected (8192 bytes)
J-Link: Flash download: Total: 0.318s (Prepare: 0.012s, Compare: 0.004s, Erase: 0.101s, Program & Verify: 0.177s, Restore: 0.022s)
J-Link: Flash download: Program & Verify speed: 44 KByte/s

Reset delay: 0 ms
Reset type NORMAL: Resets core & peripherals via SYSRESETREQ & VECTRESET bit.

========================================
Flashing SUCCESSFUL!
========================================
```

## Verification

After flashing, the bootloader should be running. You can verify by:

1. **Check LED**: Red LED should blink briefly after reset
2. **Enter bootloader mode**: 
   - Connect PTD15 to GND
   - Reset the board
   - Red LED should stay ON (bootloader active)

## Next: Test with UART

### Connect UART Adapter

```
USB-to-UART Adapter      S32K312MINI-EVB
┌──────────────┐         ┌──────────────┐
│              │         │              │
│  RX      ────┼─────────┤  PTA2 (TX)   │
│  TX      ────┼─────────┤  PTA3 (RX)   │
│  GND     ────┼─────────┤  GND         │
│              │         │              │
└──────────────┘         └──────────────┘
        │
        └──── Connect to PC via USB
```

### Test Communication

```cmd
# Find your COM port (Windows Device Manager or: mode)
python tools\firmware_update.py --port COM3 --file build\bootloader.bin

# Expected output:
# ✓ Connected to COM3 at 115200 baud
# ✓ Synchronized with bootloader
# ✓ Bootloader version: 1.0
# ✓ Chip ID: 0x53324B33
```

## Troubleshooting

### Build fails: "arm-none-eabi-gcc not found"

**Fix:** Install ARM GCC toolchain
```cmd
# Download from: https://developer.arm.com/downloads/-/gnu-rm
# Add to PATH: C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin
```

### Flash fails: "JLinkExe not found"

**Fix:** Install J-Link software
```cmd
# Download from: https://www.segger.com/downloads/jlink/
# Installer adds to PATH automatically
```

### Flash fails: "Cannot connect to target"

**Check:**
- J-Link USB cable connected?
- SWD wires connected correctly (SWDIO, SWCLK, GND)?
- Board powered on?
- Correct device selected (S32K312)?

**Try:**
```cmd
# Test J-Link connection manually
JLinkExe -device S32K312 -if SWD -speed 4000
# Then type: connect
```

### Bootloader doesn't respond on UART

**Check:**
1. Boot pin (PTD15) connected to GND during reset?
2. UART wires correct (TX ↔ RX, RX ↔ TX)?
3. Correct COM port selected?
4. Baud rate is 115200?
5. USB-to-UART adapter is 3.3V (NOT 5V)?

## Complete Workflow

```cmd
# One-time setup: Flash bootloader with debugger
build_and_flash.bat

# Ongoing: Update firmware via UART (no debugger needed!)
python tools\firmware_update.py --port COM3 --file myapp.bin
```

---

**Ready!** Your S32K312 bootloader is now installed and can be used for UART-based firmware updates.

**Interview Demo**: You can now demonstrate a working bootloader on real hardware! 🚀
