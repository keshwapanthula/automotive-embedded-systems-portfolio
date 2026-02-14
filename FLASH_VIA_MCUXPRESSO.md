# Flashing S32K312 Bootloader via MCUXpresso IDE

## Overview

This guide shows how to flash the bootloader to your S32K312MINI-EVB board using MCUXpresso IDE.

**Prerequisites:**
- ✅ MCUXpresso IDE installed and running
- ✅ S32K312MINI-EVB board connected via USB debugger
- ✅ Bootloader built successfully (`build/bootloader.elf` exists)

---

## Method 1: Quick Flash (Recommended for First Time)

### Step 1: Import Bootloader as Existing Project

1. **Open MCUXpresso IDE**

2. **Import the Workspace**:
   - File → Import...
   - General → **Existing Projects into Workspace**
   - Click **Next**

3. **Select Root Directory**:
   - Click **Browse...**
   - Navigate to: `c:\Workspace Embedded`
   - Click **Select Folder**

4. **Import Options**:
   - ☑ Check the project in the list (should show "Workspace Embedded" or similar)
   - ☑ **Copy projects into workspace** (UNCHECK this - use original location)
   - Click **Finish**

### Step 2: Create Launch Configuration

1. **Open Debug Configurations**:
   - Click **Run** menu → **Debug Configurations...**
   - Or click the debug icon dropdown ▼ → **Debug Configurations...**

2. **Create New Configuration**:
   - In left panel: Right-click **C/C++ Application**
   - Select **New Configuration**

3. **Configure Main Tab**:
   - **Name**: `S32K312_Bootloader_Flash`
   - **Project**: Click **Browse...** → Select your project
   - **C/C++ Application**: Click **Search Project...**
     - If `bootloader.elf` shows up, select it
     - If not, click **Browse...** → Navigate to `build/bootloader.elf`

### Step 3: Configure Debugger

1. **Switch to Debugger Tab**:
   - Click **Debugger** tab at top

2. **Debug Probe Settings**:
   - **Debug probe**: Select your connected debugger from dropdown:
     - `CMSIS-DAP` (for onboard debugger)
     - `J-Link` (if you have external J-Link)
     - `P&E` (if using P&E Micro debugger)
   
3. **Connection Settings** (varies by probe):
   
   **For CMSIS-DAP:**
   - **Interface**: SWD
   - **Speed**: 4000 kHz (or lower if connection issues)
   
   **For J-Link:**
   - **Interface**: SWD
   - **Speed**: 4000 kHz
   - **Device name**: S32K312
   
   **For P&E:**
   - **Interface**: SWD
   - **Speed**: Default

4. **Additional Options**:
   - ☑ **Load executable** (should be checked)
   - ☑ **Connect to target on debugger startup**
   - ☑ **Reset target on debugger startup**

### Step 4: Flash the Bootloader

1. **Start Debug Session**:
   - Click **Debug** button (bottom right of Debug Configurations window)
   
2. **MCUXpresso will**:
   - Connect to target board
   - **Erase and program flash** (this is the flashing step!)
   - Load symbols
   - Halt at `main()` function
   
3. **Watch Console Output**:
   ```
   Reconnected target.
   Erasing flash...
   Programmed 10192 bytes (0x0-0x27cf) at 0x0
   Writing 1448 bytes to address 0x00008000
   Successfully programmed and verified target.
   ```

4. **Exit Debug Mode**:
   - Click **Resume** button (F8) to run the bootloader
   - Or click **Terminate** button (red square) to stop debugging

5. **Done!** 
   - Bootloader is now flashed to address 0x00000000
   - Board will run bootloader on next power cycle

---

## Method 2: Direct Binary Flash (Faster for Updates)

If you already have the build files and just want to flash quickly:

### Step 1: Open Flash Programmer

1. **Open Perspective**:
   - Window → Perspective → Open Perspective → **Debug**

2. **Open Flash Programmer**:
   - Window → Show View → **Debug Probes**
   - In Debug Probes view: Right-click your connected probe
   - Select **Program Flash**

### Step 2: Configure Flash Programming

1. **Flash Programming Dialog**:
   - **Probe**: Should show your connected debugger
   - **Target**: S32K312
   - **Connection**: SWD

2. **Add Binary File**:
   - Click **Add...** button
   - Navigate to: `c:\Workspace Embedded\build\bootloader.bin`
   - **Base Address**: `0x00000000` (CRITICAL!)
   - Click **OK**

3. **Programming Options**:
   - ☑ **Erase**: All
   - ☑ **Program**: Checked
   - ☑ **Verify**: Checked

### Step 3: Program Flash

1. **Click "Program"**:
   - Watch progress bar
   - Console shows:
     ```
     Erasing...
     Programming...
     Verifying...
     Success!
     ```

2. **Done!**
   - Close Flash Programmer
   - Bootloader is flashed

---

## Method 3: Using LinkServer (Command Line from MCUXpresso)

MCUXpresso includes LinkServer for command-line flashing:

### Step 1: Open MCUXpresso Terminal

1. **In MCUXpresso IDE**:
   - Window → Show View → **Terminal**
   - Click **Open a Terminal** icon
   - Select **Local Terminal**

### Step 2: Flash with LinkServer

```bash
# Navigate to MCUXpresso LinkServer
cd "C:\nxp\MCUXpressoIDE_11.9.0_2144\ide\binaries"

# Flash bootloader
redlinkserv --flash-dir "c:\Workspace Embedded\build\bootloader.bin" \
  --flash-load-base 0x0 \
  --device S32K312 \
  --wire SWD \
  --verify

# Or use crt_emu_cm_redlink
crt_emu_cm_redlink --flash-load-exec "c:\Workspace Embedded\build\bootloader.bin" \
  --load-base 0x0 \
  --device S32K312 \
  --wire SWD
```

---

## Troubleshooting

### Problem: "Failed to connect to target"

**Check:**
1. USB cable connected to debugger port (not just power)?
2. Board powered on?
3. Correct debug probe selected in MCUXpresso?
4. Try lower connection speed (1000 kHz instead of 4000 kHz)

**Try:**
- Unplug and replug USB cable
- Power cycle the board
- Update debugger firmware (Tools → Update Firmware)

### Problem: "Could not find device S32K312"

**Fix:**
1. Install S32K3 SDK:
   - Help → Install New Software
   - Add → https://mcuxpresso.nxp.com/
   - Install "SDK for S32K3"
   
2. Or download manually:
   - https://mcuxpresso.nxp.com/
   - Search for "S32K312"
   - Download and install SDK

### Problem: "Flash programming failed"

**Possible causes:**
1. **Flash protection enabled**: 
   - Use Mass Erase option
   - Check FSEC register settings

2. **Wrong base address**:
   - Bootloader MUST be at 0x00000000
   - Double-check base address

3. **Debugger issue**:
   - Try different USB port
   - Update debugger firmware

### Problem: "bootloader.elf not found"

**Fix:**
```cmd
# Rebuild bootloader first
cd c:\Workspace Embedded
build_mcux.bat
```

Then refresh project in MCUXpresso:
- Right-click project → **Refresh** (F5)

### Problem: Debug halts at wrong address

**Fix:**
- Check that `ENTRY(main)` is in linker script
- Verify vector table is at 0x00000000
- Check bootloader.map for entry point

---

## Verification

After flashing, verify the bootloader is working:

### 1. Hardware Verification

**Power cycle the board:**
- Unplug and replug USB
- **Red LED** should blink briefly (bootloader running)
- If boot pin (PTD15) is not grounded, it should try to jump to app

### 2. UART Verification

**Connect UART adapter:**
- PTA2 (TX) → Adapter RX
- PTA3 (RX) → Adapter TX
- GND → GND

**Enter bootloader mode:**
- Connect PTD15 to GND
- Reset board
- Red LED stays ON

**Test communication:**
```cmd
python tools\firmware_update.py --port COM3 --file build\bootloader.bin
```

Expected output:
```
✓ Connected to COM3 at 115200 baud
✓ Synchronized with bootloader
✓ Bootloader version: 1.0
✓ Chip ID: 0x4B533332
```

### 3. Debug Verification

**Use MCUXpresso debugger:**
1. Start debug session
2. Set breakpoint at `main()`
3. Reset board
4. Should hit breakpoint
5. Step through code to verify execution

---

## Quick Reference

| Task | Steps |
|------|-------|
| **First time flash** | Import project → Create debug config → Debug → Resume |
| **Update flash** | Debug Probes → Program Flash → Add binary @ 0x0 → Program |
| **Command line** | Use LinkServer: `crt_emu_cm_redlink --flash-load-exec` |
| **Verify** | Power cycle → Check LED → Test UART communication |

---

## Next Steps

After successfully flashing the bootloader:

1. **Build your application** using `linker/S32K312_application.ld`
2. **Flash application via UART**: `python tools\firmware_update.py --port COM3 --file app.bin`
3. **No debugger needed** for future application updates!

---

## Additional Resources

### MCUXpresso Documentation

- Help → Help Contents → MCUXpresso IDE User Guide
- Chapter: "Debugging applications"
- Section: "Flash programming"

### Video Tutorials

Search on NXP website:
- "MCUXpresso IDE Flash Programming"
- "S32K3 Getting Started"

### NXP Support

- Community: https://community.nxp.com/
- Technical Support: https://www.nxp.com/support

---

**Success!** Your bootloader is now on the board and ready to use for UART firmware updates. 🚀

**For Interview**: You can now demonstrate a working bootloader on real hardware, which is extremely impressive!
