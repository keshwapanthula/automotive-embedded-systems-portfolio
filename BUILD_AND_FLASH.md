# Building and Flashing the S32K312 Bootloader

## Prerequisites

### Required Software

1. **ARM GCC Toolchain**
   - Download: https://developer.arm.com/downloads/-/gnu-rm
   - Version: 10.3 or newer
   - Add to PATH: `C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin`

2. **Flash Tool** (Choose ONE):
   - **Option A: J-Link** (Recommended)
     - Download: https://www.segger.com/downloads/jlink/
     - Works with J-Link debuggers (EDU, BASE, PLUS)
   
   - **Option B: OpenOCD** (Free alternative)
     - Download: https://github.com/xpack-dev-tools/openocd-xpack/releases
     - Works with various debug probes
   
   - **Option C: NXP S32 Design Studio** (Full IDE)
     - Download: https://www.nxp.com/design/software/development-software/s32-design-studio-ide

3. **Python 3.7+** (for firmware updates)
   - Download: https://www.python.org/downloads/
   - Install pyserial: `pip install pyserial`

### Hardware Requirements

- **S32K312MINI-EVB** board
- **Debugger/Programmer** (ONE of):
  - J-Link debugger (any model)
  - CMSIS-DAP compatible debugger
  - Board's onboard debugger (if available)
- **USB cable** for debugger connection
- **USB-to-UART adapter** (for bootloader operation)

## Step 1: Verify Toolchain Installation

```bash
# Test ARM GCC
arm-none-eabi-gcc --version
# Should show: arm-none-eabi-gcc (GNU Arm Embedded Toolchain 10.3...) 

# Test objcopy
arm-none-eabi-objcopy --version

# Test size
arm-none-eabi-size --version
```

## Step 2: Build the Bootloader

### Windows Command Prompt:

```cmd
cd c:\Workspace Embedded

:: Clean previous build
if exist build rmdir /s /q build
mkdir build

:: Compile bootloader sources
arm-none-eabi-gcc ^
  -mcpu=cortex-m7 ^
  -mthumb ^
  -mfloat-abi=hard ^
  -mfpu=fpv5-d16 ^
  -O2 ^
  -g3 ^
  -Wall ^
  -Wextra ^
  -std=c99 ^
  -DS32K312 ^
  -DBL_BUILD ^
  -I src/bootloader ^
  -I src/autosar ^
  -T src/bootloader/linker/S32K312_bootloader.ld ^
  -o build/bootloader.elf ^
  src/bootloader/Bootloader_main.c ^
  src/bootloader/S32K312_Uart.c ^
  src/bootloader/Bootloader_Protocol.c ^
  -Wl,-Map=build/bootloader.map ^
  --specs=nosys.specs

:: Generate binary file
arm-none-eabi-objcopy -O binary build/bootloader.elf build/bootloader.bin

:: Generate Intel HEX file
arm-none-eabi-objcopy -O ihex build/bootloader.elf build/bootloader.hex

:: Show size
arm-none-eabi-size build/bootloader.elf
```

### Linux/macOS:

```bash
cd /c/Workspace\ Embedded

# Clean previous build
rm -rf build
mkdir build

# Compile bootloader
arm-none-eabi-gcc \
  -mcpu=cortex-m7 \
  -mthumb \
  -mfloat-abi=hard \
  -mfpu=fpv5-d16 \
  -O2 \
  -g3 \
  -Wall \
  -Wextra \
  -std=c99 \
  -DS32K312 \
  -DBL_BUILD \
  -I src/bootloader \
  -I src/autosar \
  -T src/bootloader/linker/S32K312_bootloader.ld \
  -o build/bootloader.elf \
  src/bootloader/Bootloader_main.c \
  src/bootloader/S32K312_Uart.c \
  src/bootloader/Bootloader_Protocol.c \
  -Wl,-Map=build/bootloader.map \
  --specs=nosys.specs

# Generate binary
arm-none-eabi-objcopy -O binary build/bootloader.elf build/bootloader.bin

# Generate Intel HEX
arm-none-eabi-objcopy -O ihex build/bootloader.elf build/bootloader.hex

# Show size
arm-none-eabi-size build/bootloader.elf
```

### Expected Output:

```
   text    data     bss     dec     hex filename
   8234     108    2048   10390    2896 build/bootloader.elf
```

The bootloader should be **less than 32KB** (32768 bytes).

## Step 3: Flash the Bootloader

### Method A: Using J-Link (Recommended)

#### 1. Create J-Link Command Script

Create file `flash_bootloader.jlink`:

```jlink
r
h
loadbin build/bootloader.bin 0x00000000
verifybin build/bootloader.bin 0x00000000
r
g
q
```

#### 2. Connect Hardware

- Connect J-Link to S32K312MINI-EVB SWD pins:
  - **SWDIO** ↔ SWDIO
  - **SWCLK** ↔ SWCLK
  - **GND** ↔ GND
  - **VTref** ↔ 3.3V (optional, for voltage detection)

#### 3. Flash Using J-Link Commander

```bash
# Windows
JLinkExe -device S32K312 -if SWD -speed 4000 -CommandFile flash_bootloader.jlink

# Linux/macOS
JLinkExe -device S32K312 -if SWD -speed 4000 -CommanderScript flash_bootloader.jlink
```

#### Expected Output:
```
J-Link Commander V7.88
Connecting to target...
Loading binary file build/bootloader.bin
Writing target memory @ 0x00000000
O.K.
Verifying...
O.K.
Reset delay: 0 ms
Reset type NORMAL: Resets core & peripherals
```

### Method B: Using OpenOCD

#### 1. Create OpenOCD Configuration

Create file `openocd_s32k312.cfg`:

```tcl
# Interface configuration (adjust based on your probe)
source [find interface/jlink.cfg]
# OR for ST-Link: source [find interface/stlink.cfg]
# OR for CMSIS-DAP: source [find interface/cmsis-dap.cfg]

# Transport
transport select swd

# Target configuration
source [find target/s32k3x.cfg]

# Speed
adapter speed 4000
```

#### 2. Flash Command

```bash
# Flash bootloader
openocd -f openocd_s32k312.cfg \
  -c "init" \
  -c "reset halt" \
  -c "flash write_image erase build/bootloader.bin 0x00000000" \
  -c "verify_image build/bootloader.bin 0x00000000" \
  -c "reset run" \
  -c "shutdown"
```

### Method C: Using NXP S32 Design Studio

1. **Import Project**:
   - File → New → S32DS Project from Existing Code
   - Select `c:\Workspace Embedded`

2. **Configure Build**:
   - Right-click project → Properties → C/C++ Build → Settings
   - Set linker script: `src/bootloader/linker/S32K312_bootloader.ld`

3. **Flash**:
   - Right-click project → Debug As → S32DS C/C++ Application
   - Debugger will flash and halt at main()
   - Press Resume (F8) to run

### Method D: Using pyOCD (Python-based)

```bash
# Install pyOCD
pip install pyocd

# List connected probes
pyocd list

# Flash bootloader
pyocd flash -t s32k312 build/bootloader.bin --base-address 0x00000000

# Or with verification
pyocd flash -t s32k312 build/bootloader.bin --base-address 0x00000000 --verify
```

## Step 4: Verify Flashing

### Option 1: Using J-Link

```bash
# Start J-Link Commander
JLinkExe -device S32K312 -if SWD -speed 4000

# Inside J-Link prompt:
J-Link> mem8 0x00000000 100    # Read first 100 bytes
J-Link> exit
```

### Option 2: Using GDB

```bash
# Start GDB server (J-Link)
JLinkGDBServer -device S32K312 -if SWD -speed 4000

# In another terminal, start GDB
arm-none-eabi-gdb build/bootloader.elf

# Inside GDB:
(gdb) target remote localhost:2331
(gdb) monitor reset
(gdb) x/32x 0x00000000    # Examine first 32 words
(gdb) quit
```

## Step 5: Test the Bootloader

### Hardware Setup

1. **Connect USB-to-UART Adapter**:
   - S32K312 **PTA2** (TX) → Adapter **RX**
   - S32K312 **PTA3** (RX) → Adapter **TX**
   - S32K312 **GND** → Adapter **GND**

2. **Enter Bootloader Mode**:
   - Connect **PTD15** to **GND** (use jumper wire)
   - Press **RESET** button or power cycle
   - **Red LED** should turn ON

3. **Test Communication**:

```bash
# Windows (replace COM3 with your port)
python tools/firmware_update.py --port COM3 --file build/bootloader.bin

# Expected output:
# ✓ Connected to COM3 at 115200 baud
# ✓ Synchronized with bootloader
# ✓ Bootloader version: 1.0
# ✓ Chip ID: 0x53324B33
```

## Build Script (Automated)

Create `build_bootloader.bat` (Windows):

```batch
@echo off
echo Building S32K312 Bootloader...

if not exist build mkdir build

arm-none-eabi-gcc ^
  -mcpu=cortex-m7 -mthumb -mfloat-abi=hard -mfpu=fpv5-d16 ^
  -O2 -g3 -Wall -std=c99 ^
  -DS32K312 -DBL_BUILD ^
  -I src/bootloader -I src/autosar ^
  -T src/bootloader/linker/S32K312_bootloader.ld ^
  -o build/bootloader.elf ^
  src/bootloader/Bootloader_main.c ^
  src/bootloader/S32K312_Uart.c ^
  src/bootloader/Bootloader_Protocol.c ^
  -Wl,-Map=build/bootloader.map ^
  --specs=nosys.specs

if %ERRORLEVEL% neq 0 (
    echo Build FAILED!
    exit /b 1
)

arm-none-eabi-objcopy -O binary build/bootloader.elf build/bootloader.bin
arm-none-eabi-objcopy -O ihex build/bootloader.elf build/bootloader.hex

echo.
echo Build successful!
arm-none-eabi-size build/bootloader.elf
echo.
echo Files generated:
echo   - build/bootloader.elf
echo   - build/bootloader.bin
echo   - build/bootloader.hex
echo   - build/bootloader.map
```

Create `build_bootloader.sh` (Linux/macOS):

```bash
#!/bin/bash
echo "Building S32K312 Bootloader..."

mkdir -p build

arm-none-eabi-gcc \
  -mcpu=cortex-m7 -mthumb -mfloat-abi=hard -mfpu=fpv5-d16 \
  -O2 -g3 -Wall -std=c99 \
  -DS32K312 -DBL_BUILD \
  -I src/bootloader -I src/autosar \
  -T src/bootloader/linker/S32K312_bootloader.ld \
  -o build/bootloader.elf \
  src/bootloader/Bootloader_main.c \
  src/bootloader/S32K312_Uart.c \
  src/bootloader/Bootloader_Protocol.c \
  -Wl,-Map=build/bootloader.map \
  --specs=nosys.specs

if [ $? -ne 0 ]; then
    echo "Build FAILED!"
    exit 1
fi

arm-none-eabi-objcopy -O binary build/bootloader.elf build/bootloader.bin
arm-none-eabi-objcopy -O ihex build/bootloader.elf build/bootloader.hex

echo ""
echo "Build successful!"
arm-none-eabi-size build/bootloader.elf
echo ""
echo "Files generated:"
echo "  - build/bootloader.elf"
echo "  - build/bootloader.bin"
echo "  - build/bootloader.hex"
echo "  - build/bootloader.map"
```

Usage:
```bash
# Windows
build_bootloader.bat

# Linux/macOS
chmod +x build_bootloader.sh
./build_bootloader.sh
```

## Troubleshooting

### Problem: "arm-none-eabi-gcc: command not found"

**Solution**: Add ARM GCC to PATH
```bash
# Windows (in CMD as Administrator)
setx PATH "%PATH%;C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin"

# Then restart terminal
```

### Problem: "Cannot connect to J-Link"

**Solutions**:
1. Check USB connection
2. Update J-Link firmware: `JLinkExe` → `UpdateFirmware`
3. Try different USB port
4. Check device manager for J-Link driver

### Problem: "Error: Flash algorithm not found"

**Solution**: OpenOCD may not have S32K3 support
- Use J-Link instead, or
- Download latest OpenOCD with NXP support

### Problem: Build errors about missing files

**Solution**: Check that all source files exist:
```bash
dir src\bootloader\*.c
dir src\bootloader\*.h
```

### Problem: "Region 'FLASH' overflowed"

**Solution**: Bootloader code exceeds 32KB
- Reduce optimization: Change `-O2` to `-Os` (optimize for size)
- Remove debug symbols: Remove `-g3`
- Check code size: `arm-none-eabi-size build/bootloader.elf`

## Next Steps

After successfully flashing the bootloader:

1. **Build Application**: Use `linker/S32K312_application.ld`
2. **Flash via UART**: `python tools/firmware_update.py --port COM3 --file app.bin`
3. **No Debugger Needed**: All future updates via UART!

## Quick Reference

| Task | Command |
|------|---------|
| Build bootloader | `build_bootloader.bat` |
| Flash with J-Link | `JLinkExe -device S32K312 -if SWD -CommandFile flash_bootloader.jlink` |
| Flash with OpenOCD | `openocd -f openocd_s32k312.cfg -c "program build/bootloader.bin 0x00000000 verify reset exit"` |
| Test bootloader | `python tools/firmware_update.py --port COM3 --file test.bin` |
| Check size | `arm-none-eabi-size build/bootloader.elf` |
| View map file | `notepad build/bootloader.map` |

---

**Ready to flash!** Start with Step 1 to verify your toolchain installation.
