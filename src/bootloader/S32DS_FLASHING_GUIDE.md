# S32K312 Bootloader - S32DS Flashing Guide

## 🎯 Complete Setup and Flash Instructions

---

## **Step 1: Open S32DS and Import Project**

### 1.1 Launch S32DS IDE
- Start **S32DS for ARM v3.5** or later
- Select or create a workspace (e.g., `C:\S32DS_Workspace`)

### 1.2 Import Bootloader Project
1. **File** → **Import**
2. Select **General** → **Existing Projects into Workspace**
3. Click **Next**
4. **Browse** to: `C:\Workspace Embedded\src\bootloader`
5. ✅ Check **Copy projects into workspace** (recommended)
6. Click **Finish**

**✅ Expected Result**: Project `S32K312_Bootloader` appears in Project Explorer

---

## **Step 2: Verify Project Configuration**

### 2.1 Check Project Properties
1. **Right-click** project → **Properties**
2. Navigate to **C/C++ Build** → **Settings** → **Tool Settings**
3. Verify **ARM C Compiler** settings:

| Setting | Value |
|---------|-------|
| Architecture | `cortex-m7` |
| FPU Type | `fpv5-d16` |  
| Float ABI | `hard` |
| Optimization | `-Os` (Size) |
| Debug Level | `-g3` (Maximum) |

### 2.2 Verify Include Paths
Under **ARM C Compiler** → **Includes**:
```
${workspace_loc:/${ProjName}}
${workspace_loc:/${ProjName}/linker}
```

### 2.3 Verify Preprocessor Defines
Under **ARM C Compiler** → **Preprocessor**:
```
S32K312
BOOTLOADER_BUILD  
DEBUG
```

### 2.4 Check Linker Settings
Under **ARM C Linker**:
- **Script file**: `linker/S32K312_bootloader.ld`
- **Libraries**: `c`, `m`, `nosys`
- **Other options**: `--gc-sections`, `-Map="${BuildArtifactFileBaseName}.map"`

---

## **Step 3: Build Bootloader**

### 3.1 Clean and Build
1. **Right-click** project → **Clean Project**
2. **Right-click** project → **Build Project**
3. Monitor **Console** for build progress

### 3.2 Expected Build Output
```
Building file: ../Simple_Bootloader_main.c
Invoking: ARM C Compiler
arm-none-eabi-gcc -mcpu=cortex-m7 -mthumb -mfloat-abi=hard -mfpu=fpv5-d16 -Os -g3 ...
Finished building: ../Simple_Bootloader_main.c

Building target: S32K312_Bootloader.elf
Invoking: ARM C Linker
arm-none-eabi-gcc -mcpu=cortex-m7 -mthumb -mfloat-abi=hard -mfpu=fpv5-d16 -specs=nano.specs ...
Finished building target: S32K312_Bootloader.elf

Invoking: ARM Object Copy
arm-none-eabi-objcopy -O ihex "S32K312_Bootloader.elf" "S32K312_Bootloader.hex"
Finished building: S32K312_Bootloader.hex

   text    data     bss     dec     hex filename
    728       0    5120    5848    16d8 S32K312_Bootloader.elf
```

**✅ Success Indicators:**
- No errors in **Problems** view
- Generated files in `Debug` folder:
  - `S32K312_Bootloader.elf`
  - `S32K312_Bootloader.hex`  
  - `S32K312_Bootloader.map`

---

## **Step 4: Hardware Connection**

### 4.1 Connect S32K312 EVB
1. Connect **USB cable** to **OpenSDA connector** (J14) on EVB
2. **Power LED** should illuminate
3. **Blue LED** may blink briefly (normal)

### 4.2 Verify Connection
1. Open **Windows Device Manager**
2. Expand **Ports (COM & LPT)**
3. Look for **OpenSDA - CDC Serial Port (COMx)**
4. Note the COM port number

### 4.3 Driver Verification
If OpenSDA not detected:
1. Download **OpenSDA drivers** from NXP website
2. Install and restart computer
3. Reconnect EVB

---

## **Step 5: Debug Configuration Setup**

### 5.1 Open Debug Configuration
1. **Run** → **Debug Configurations...**
2. **S32DS Debug** should be listed on left panel
3. **Right-click** → **New**
4. Set **Name**: `S32K312_Bootloader_Flash`

### 5.2 Configure Main Tab
- **Project**: Select `S32K312_Bootloader`
- **C/C++ Application**: `Debug/S32K312_Bootloader.elf`

### 5.3 Configure Debugger Tab
| Setting | Value |
|---------|-------|
| **Debug probe** | `S32K3_EVB_OpenSDA` |
| **Interface** | `SWD` |  
| **Speed** | `1000 kHz` |

### 5.4 Configure Startup Tab
✅ **Enable**: Reset and Delay (ms): `100`
✅ **Enable**: Halt  
✅ **Enable**: Load image  
✅ **Enable**: Set breakpoint at: `main`

### 5.5 Advanced Settings (Optional)
- **Flash operation**: Erase and program
- **Verify after program**: ✅ Enabled
- **Reset after program**: ✅ Enabled

---

## **Step 6: Flash Bootloader**

### 6.1 Start Debug Session
1. Click **Debug** button in Debug Configuration
2. **S32DS will**:
   - Connect to target via OpenSDA
   - Erase flash sector 0x00000000-0x00007FFF
   - Program bootloader
   - Verify programming
   - Reset target
   - Halt at `main()` function

### 6.2 Expected Flash Progress
```
Connecting to target via OpenSDA
Target processor: S32K312
Flash driver: S32K3xx_1M.cfx
Erasing flash sectors...
Programming flash...
[====================] 100%
Programming completed successfully
Verifying flash...
Verification completed successfully
Resetting target...
Target halted at main()
```

### 6.3 Success Indicators
✅ **Console shows**: "Programming completed successfully"  
✅ **Debug perspective** opens  
✅ **Program counter** stops at `main()` function  
✅ **Registers view** shows ARM Cortex-M7 registers  

---

## **Step 7: Test Bootloader Operation**

### 7.1 Resume Execution
1. Click **Resume (F8)** or **Run** button
2. Bootloader should now execute

### 7.2 Test Boot Pin (SW2)

#### Test 1: Normal Operation (SW2 Released)
1. **Press Reset** button on EVB
2. **Expected Behavior**:
   - **Blue LED** blinks briefly (checking application)
   - **Yellow LEDs** flash continuously (no application found)

#### Test 2: Bootloader Mode (SW2 Pressed)  
1. **Hold SW2 button** and **press Reset**
2. **Expected Behavior**:
   - **Red LED** flashes slowly (bootloader mode active)
   - System waits for UART commands

### 7.3 LED Status Reference
| LED Pattern | Meaning |
|-------------|---------|
| 🔵 Blue blink | Checking for application |
| 🔴 Red slow flash | Bootloader mode (SW2 pressed) |
| 🟡 Yellow flash | No valid application |
| ⚪ All flash | Hardware fault |

---

## **Step 8: Advanced Debugging (Optional)**

### 8.1 Memory Browser  
1. **Window** → **Show View** → **Memory**
2. Add **Monitor**: `0x00000000` (view bootloader in flash)
3. Add **Monitor**: `0x00010000` (application start address)

### 8.2 Register View
1. **Window** → **Show View** → **Registers**  
2. Expand **Core Registers** to see:
   - `R0-R15` (ARM registers)
   - `PC` (Program Counter)
   - `SP` (Stack Pointer)
   - `PRIMASK` (Interrupt mask)

### 8.3 Disassembly View
1. **Window** → **Show View** → **Disassembly**
2. Shows assembly code with C source correlation

---

## **Step 9: Troubleshooting**

### Build Issues
**❌ Error**: "cannot find -lc"
- **Solution**: Check toolchain installation in **Window** → **Preferences** → **S32DS**

**❌ Error**: "S32K312.h not found"  
- **Solution**: Verify include paths in project properties

### Flash Issues  
**❌ Error**: "Cannot connect to target"
- **Solution**: Check USB cable and OpenSDA drivers
- Try different USB port
- Verify EVB power

**❌ Error**: "Flash operation failed"
- **Solution**: Try **Chip Erase** in debug configuration
- Check for flash protection
- Verify power supply stability

### Runtime Issues
**❌ LEDs not responding**
- **Solution**: Check pin configuration in code
- Verify EVB schematic for LED connections
- Test with debugger step-through

**❌ SW2 button not detected**  
- **Solution**: Check PTB0 pin configuration
- Verify pull-up resistor settings
- Test button with multimeter

---

## **Step 10: Next Steps**

### 10.1 Create Test Application
1. **Create new S32DS project** for application
2. **Set linker script** to start at `0x00010000`
3. **Flash application** and test bootloader jump

### 10.2 UART Bootloader Protocol
1. **Connect serial terminal** to OpenSDA COM port
2. **Configure**: 115200 baud, 8N1  
3. **Test UART commands** when in bootloader mode

### 10.3 Production Deployment
1. **Create release build** with `-O2` optimization
2. **Generate S-Record** or Intel HEX file
3. **Mass production** with automated flash tools

---

## ✅ **Success Checklist**

Your bootloader is working correctly when:

- [ ] ✅ **Project builds** without errors
- [ ] ✅ **Flash programming** completes successfully  
- [ ] ✅ **Blue LED blinks** on normal reset
- [ ] ✅ **Red LED flashes** when SW2 pressed during reset
- [ ] ✅ **Yellow LEDs flash** when no application present
- [ ] ✅ **Debug session** can be started and stopped
- [ ] ✅ **Memory browser** shows bootloader code at 0x00000000

---

## 📞 **Support Resources**

- **S32DS User Guide**: Help → S32DS Documentation  
- **S32K312 Reference Manual**: NXP website
- **OpenSDA User Guide**: NXP community
- **Debug probe troubleshooting**: S32DS Help system

**🎉 Your bootloader is ready for deployment!**