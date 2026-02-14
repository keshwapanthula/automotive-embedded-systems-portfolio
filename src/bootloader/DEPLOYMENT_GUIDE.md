# S32K312 Bootloader Deployment Guide

## 🎯 **Objective**
Flash and run the automotive UART bootloader on the S32K312 EVB using S32DS IDE.

---

## 📋 **Prerequisites**

### Hardware Required:
- S32K312 EVB (S32K3-SK2-EVB)
- USB cable for OpenSDA connection
- Computer with Windows

### Software Required:
- S32DS IDE v3.5 or later
- S32K312 SDK installed
- OpenSDA drivers

---

## 🔧 **Step 1: Project Setup in S32DS**

### 1.1 Import Bootloader Project
1. Open S32DS IDE
2. Go to **File** → **Import** → **General** → **Existing Projects into Workspace**
3. Browse to: `C:\Workspace Embedded\src\bootloader`
4. Check **"Copy projects into workspace"** if desired
5. Click **Finish**

### 1.2 Configure Project Properties
1. Right-click project → **Properties**
2. Go to **C/C++ Build** → **Settings**
3. Under **Tool Settings**:
   - **Target Processor**: Select `cortex-m7`
   - **FPU Type**: Select `fpv5-d16`
   - **Float ABI**: Select `hard`

### 1.3 Set Include Paths
In **C/C++ Build** → **Settings** → **Includes**:
```
${workspace_loc:/${ProjName}}
${S32DS_SDK_S32K3_PATH}/platform/drivers/inc
${S32DS_SDK_S32K3_PATH}/platform/devices
${S32DS_SDK_S32K3_PATH}/platform/devices/S32K312/include
```

---

## 🏗️ **Step 2: Build Bootloader**

### 2.1 Clean and Build
1. Right-click project → **Clean Project**
2. Right-click project → **Build Project**
3. Check **Console** for build messages
4. Verify no errors in **Problems** view

### 2.2 Expected Build Output
```
Building file: ../Bootloader_main.c
Invoking: Standard S32DS C Compiler
arm-none-eabi-gcc ... -o "Bootloader_main.o" "../Bootloader_main.c"
Finished building: ../Bootloader_main.c

Building file: ../S32K312_Bootloader_Config.c
...
Building target: S32K312_Bootloader.elf
Invoking: Standard S32DS C Linker
...
Finished building target: S32K312_Bootloader.elf

   text    data     bss     dec     hex filename
   4892     108     324    5324    14cc S32K312_Bootloader.elf
```

---

## ⚡ **Step 3: Hardware Connection**

### 3.1 Connect S32K312 EVB
1. Connect USB cable to **OpenSDA** connector (J14)
2. Power LED should turn on
3. Windows should recognize the device

### 3.2 Verify Connection
1. Open **Device Manager**
2. Check **Ports (COM & LPT)** for OpenSDA port
3. Note the COM port number (e.g., COM3)

---

## 🚀 **Step 4: Flash Bootloader**

### 4.1 Create Debug Configuration
1. Right-click project → **Debug As** → **Debug Configurations...**
2. Create new **S32DS Debug** configuration
3. Set configuration name: `S32K312_Bootloader_Debug`

### 4.2 Configure Debugger
In **Debugger** tab:
- **Debug probe**: Select `S32K3_EVB_OpenSDA`
- **Interface**: `SWD`
- **Clock speed**: `1000 kHz`

### 4.3 Flash and Run
1. Click **Debug** to flash and start debugging
2. Debugger will:
   - Flash bootloader to address `0x00000000`
   - Reset the target
   - Stop at `main()` function

---

## 🔍 **Step 5: Verify Bootloader Operation**

### 5.1 Check Boot Pin Status
1. **Press SW2 button** on EVB while resetting
2. **Expected Behavior with SW2 pressed:**
   - Red LED turns ON (bootloader mode)
   - UART communication active on LPUART0
   
3. **Expected Behavior with SW2 released:**
   - Blue LED blinks briefly
   - Yellow LEDs flash (no application found)

### 5.2 LED Status Indicators
| LED Color | Status | Meaning |
|-----------|--------|---------|
| Red ON | Bootloader mode | SW2 pressed, waiting for UART commands |
| Blue Blink | App check | Bootloader checking for valid application |
| Yellow Flash | Invalid app | No valid application found |
| All Flash | Fault | Hardware fault detected |

---

## 📡 **Step 6: Test UART Communication**

### 6.1 Setup Serial Terminal
1. Open **TeraTerm**, **PuTTY**, or similar
2. Configure serial port:
   - **Port**: COM port from Device Manager
   - **Baud Rate**: 115200
   - **Data Bits**: 8
   - **Parity**: None
   - **Stop Bits**: 1
   - **Flow Control**: None

### 6.2 Test Bootloader Protocol
1. **Press SW2** and reset EVB (Red LED should be ON)
2. In terminal, send command: `0x01` (SYNC command)
3. **Expected Response**: `0x00` (BL_RSP_OK)

### 6.3 Available Commands
| Command | Code | Description |
|---------|------|-------------|
| SYNC | 0x01 | Synchronization test |
| GET_VERSION | 0x02 | Get bootloader version |
| GET_ID | 0x03 | Get chip identifier |
| READ_MEMORY | 0x04 | Read memory content |
| JUMP_TO_APP | 0x08 | Jump to application |

---

## 🐛 **Troubleshooting**

### Build Issues
**Error: "S32K312.h not found"**
- Solution: Check include paths in project settings
- Ensure S32K3 SDK is installed

**Error: Linker script issues**
- Solution: Verify `linker/S32K312_bootloader.ld` exists
- Check linker script path in project settings

### Flash Issues
**Error: "Cannot connect to target"**
- Solution: Check USB cable connection
- Verify OpenSDA drivers installed
- Try different USB port

**Error: "Flash operation failed"**
- Solution: Ensure target is not protected
- Try erasing entire flash first
- Check power supply stability

### Runtime Issues
**Bootloader starts but no LED response**
- Check GPIO configuration in `S32K312_Bootloader_Config.c`
- Verify pin assignments match EVB schematic
- Test with debugger step-through

**UART not responding**
- Verify LPUART0 pin configuration (PTB16/PTB17)
- Check baud rate settings
- Test with oscilloscope if available

---

## 📈 **Advanced Testing**

### Memory Map Verification
```
Bootloader Region: 0x00000000 - 0x00007FFF (32KB)
Config Region:     0x00008000 - 0x0000FFFF (32KB) 
Application:       0x00010000 - 0x0007FFFF (448KB)
```

### Debug Commands
```gdb
# Check vector table
x/8x 0x00000000

# Verify stack pointer
print/x $msp

# Check application region  
x/8x 0x00010000
```

---

## ✅ **Success Criteria**

The bootloader is working correctly when:
1. ✅ **Build completes** without errors
2. ✅ **Flash programming** successful
3. ✅ **Red LED turns on** when SW2 is pressed
4. ✅ **UART responds** to sync command (0x01 → 0x00)
5. ✅ **Yellow LEDs flash** when no application present

---

## 🎓 **Next Steps**

After successful bootloader deployment:

1. **Create Test Application**
   - Build simple application at `0x00010000`
   - Test application jump functionality

2. **Implement Firmware Update**
   - Use UART protocol to upload new firmware
   - Verify CRC checking and validation

3. **Add Security Features**
   - Implement signature verification
   - Add rollback protection

---

## 📞 **Support Resources**

- **NXP S32K312 Reference Manual**
- **S32DS IDE User Guide** 
- **OpenSDA User Guide**
- **S32K312 EVB User Manual**

**Deployment Status: Ready for testing! 🚀**