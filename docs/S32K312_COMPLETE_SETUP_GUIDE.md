# S32K312 OpenSDA Complete Setup Workflow 🛠️

## 🎯 **STEP-BY-STEP GUIDE: S32DS PROJECT → FLASH → DEBUG**

---

## 📥 **STEP 1: S32 Design Studio Project Setup**

### **1.1 Create New S32K312 Project**
```
S32 Design Studio → File → New → S32DS Project
```

**Project Wizard Settings:**
```
Page 1 - Project Type:
├── Target: S32K3xx Series
├── Processor: S32K312
└── [Next]

Page 2 - Processor Selection:
├── Processor: S32K312KYFT0VLHT
├── Package: LQFP144
├── Core: ARM Cortex-M7
├── Frequency: 160 MHz
└── [Next]

Page 3 - Project Details:
├── Project name: S32K312_BSW_OpenSDA
├── Location: C:\S32DS_Projects\S32K312_BSW_OpenSDA
├── Toolchain: S32DS ARM
├── Build configurations: Debug, Release
└── [Next]

Page 4 - SDK Selection:
├── SDK: S32K3 RTD 3.0.0 (or latest)
├── Create SDK example project: No
├── Use default SDK configuration: Yes
└── [Finish]
```

### **1.2 Project Structure Verification**
```
Expected project structure:
S32K312_BSW_OpenSDA/
├── src/
│   └── main.c (replace this with our code)
├── include/
├── Project_Settings/
│   └── Linker_Files/
│       └── S32K312_flash.ld
├── SDK/
├── generate/
└── Debug/ (created after build)
```

---

## 🔧 **STEP 2: Configure OpenSDA Debugging**

### **2.1 Debug Configuration Setup**
```
Run → Debug Configurations... → New Configuration

Configuration Details:
├── Name: S32K312_OpenSDA_Debug
├── Project: S32K312_BSW_OpenSDA  
├── C/C++ Application: Debug/S32K312_BSW_OpenSDA.elf
└── Build before launching: Yes
```

### **2.2 Debugger Tab Settings**
```
Debugger Tab:
├── Debugger type: PE GDB Server
├── GDB debugger: arm-none-eabi-gdb
├── GDB command file: (leave empty)
└── Stop on startup at: main
```

### **2.3 Connection Tab Settings**
```
Connection Tab:
├── Target: S32K312
├── Connection: OpenSDA  
├── Interface: SWD
├── Speed: 1000 kHz (1 MHz)
├── Connect under reset: Yes
├── Enable semihosting: No
└── Reset after connect: Yes
```

### **2.4 Advanced Connection Settings**
```
Advanced Tab:
├── Flash download: Enable
├── Flash offset: 0x00400000
├── RAM download: Enable  
├── Verify download: Yes
├── Continue execution: Yes after programming
└── Reset target: Yes
```

---

## 📝 **STEP 3: Replace Code with Our BSW Implementation**

### **3.1 Replace main.c Content**
```bash
# Navigate to your project src folder
# Delete existing main.c content
# Copy our complete OpenSDA implementation
```

**Replace src/main.c with:**

```bash
# Copy the content from main_s32ds_ready.c
# This file is specifically optimized for S32DS compilation
# Located at: src/main_s32ds_ready.c
```

---

## 🔨 **STEP 4: Build Configuration**

### **4.1 Project Properties Setup**
```
Right-click project → Properties

C/C++ Build → Settings:
├── Tool Settings Tab
├── Cross ARM GNU C Compiler
├── Preprocessor
└── Defined symbols:
    ├── S32K312
    ├── CORE_M7  
    ├── START_FROM_FLASH
    └── OPENSDA_DEBUG_ENABLED
```

### **4.2 Compiler Optimization**
```
Cross ARM GNU C Compiler → Optimization:
├── Optimization Level: Optimize for debugging (-O1)
├── Debug Level: Maximum (-g3)
├── Other flags: -mcpu=cortex-m7 -mthumb
└── Generate debugging info: Yes
```

### **4.3 Linker Settings**
```
Cross ARM GNU C Linker → General:
├── Script file: S32K312_flash.ld (auto-generated)
├── Remove unused sections: Yes  
├── Link-time optimization: No (for debugging)
└── Generate map file: Yes
```

### **4.4 Build the Project**
```bash
# In S32 Design Studio:
1. Project → Clean → Clean all projects
2. Project → Build Project (Ctrl+B)
3. Check console for build results
4. Should show: "Build Finished. 0 errors, 0 warnings"
5. Output: Debug/S32K312_BSW_OpenSDA.elf created
```

---

## 🚀 **STEP 5: Flash and Debug**

### **5.1 Initial Flash Programming**
```bash
# Method 1: Automatic via Debug (Recommended)
Run → Debug → S32K312_OpenSDA_Debug

# Should see in console:
"Connecting to target..."
"Connected to target"
"Downloading application..."
"Download completed successfully"
"Starting target CPU..."
"Breakpoint set at main()"
```

### **5.2 Verify Programming Success**
```
Expected Behavior After Programming:
├── LED0: Solid ON (initialization complete) ✅
├── LED1: Blinking every 500ms (heartbeat) ✅
├── Debug perspective opens in S32DS ✅
├── Breakpoint hit at main() ✅
└── Variables view shows correct values ✅
```

### **5.3 Debug Session Commands**
```bash
# In S32DS Debug perspective:
F5  = Step Into
F6  = Step Over  
F7  = Step Return
F8  = Resume
Ctrl+F2 = Terminate debug session

# Watch variables:
1. Right-click variable → Add to Watch
2. Variables view shows real-time values
3. Memory view: Window → Show View → Memory
```

---

## 🔧 **STEP 6: Troubleshooting Common Issues**

### **6.1 Build Errors**

**Error: "S32K312.h not found"**
```
Solution:
├── Check SDK installation
├── Project → Properties → C/C++ General → Paths and Symbols
├── Add include path: ${workspace_loc:/${ProjName}/SDK/platform/devices/S32K312/include}
└── Rebuild project
```

**Error: "undefined reference to SystemInit"**
```
Solution:
├── Check linker script includes SDK startup files
├── Verify S32K312 SDK linked to project  
├── Add startup files to project if missing
└── Clean and rebuild
```

**Error: "region FLASH overflowed"**
```
Solution:
├── Code too large for flash memory
├── Enable optimization: -Os (size) or -O2 (speed)
├── Remove unused functions/variables
└── Check linker script memory layout
```

### **6.2 Connection Errors**

**Error: "Cannot connect to target"**
```
Diagnostic Steps:
1. Check Device Manager → COM7 should be present
2. Power cycle board (12V + USB)
3. Try different USB cable
4. Update OpenSDA firmware
5. Check S32DS Target view

Solution Commands:
├── Run → Debug Configurations
├── Delete existing configuration  
├── Create new OpenSDA configuration
└── Set connection speed to 1000 kHz
```

**Error: "PE GDB Server not found"**
```
Solution:
├── Install PE Micro OpenSDA tools
├── Add to PATH: C:\NXP\S32DS_3.5\S32DS\build_tools\pemicro\
├── Restart S32DS
└── Verify installation: pe_gdb_server.exe --version
```

### **6.3 Flash Programming Errors**

**Error: "Flash write failed"**
```
Diagnostic:
├── Check target voltage (should be 3.3V)
├── Verify flash not write-protected
├── Check memory layout in linker script
└── Try mass erase first

Solution:
├── Debug Configurations → Connection
├── Enable "Mass erase before download" 
├── Increase connection timeout to 30s
└── Try manual flash erase
```

**Error: "Target not responding"**
```
Recovery Steps:
1. Power off board completely
2. Hold RESET button while powering on
3. Release RESET after 2 seconds
4. Try connecting again
5. If still fails, may need JTAG recovery
```

### **6.4 Runtime Issues**

**Issue: LEDs not blinking**
```
Debugging:
├── Set breakpoint in MCAL_GPIO_SetLED()
├── Check if main loop is running  
├── Verify GPIO register values
├── Check clock configuration
└── Inspect system_tick_count variable

Common Causes:
├── Clock not configured (stuck in SystemInit)
├── Watchdog reset loop
├── Infinite loop in initialization
└── Stack overflow
```

**Issue: Code runs but stops unexpectedly**
```
Diagnostic:
├── Check for unhandled exceptions
├── Enable fault handlers in startup code
├── Monitor stack usage
├── Check watchdog timeout
└── Verify interrupt vector table

Solution:
├── Enable all fault handlers
├── Increase stack size in linker script
├── Add exception breakpoints in debug
└── Monitor system reset cause
```

---

## ✅ **STEP 7: Verification Checklist**

### **Build Verification**
```
□ Project builds without errors
□ .elf file generated in Debug folder  
□ Map file shows correct memory usage
□ No undefined symbols
□ Flash usage < 2MB
□ RAM usage < 320KB
```

### **Hardware Verification**
```
□ Board powered (12V + USB)
□ Power LED illuminated
□ COM7 detected in Device Manager
□ No excessive heat or burning smell
□ All connections secure
□ OpenSDA firmware up to date
```

### **Programming Verification**
```
□ S32DS connects to target
□ Flash programming succeeds
□ Code starts executing
□ LED0 turns on (init complete)
□ LED1 blinks (heartbeat)
□ Debug session active
```

### **Debug Verification**
```
□ Breakpoints work correctly
□ Variables update in real-time
□ Step debugging functions
□ Memory view accessible  
□ Register view shows correct values
□ Call stack displays properly
```

---

## 🎯 **SUCCESS CRITERIA**

**Your setup is successful when you see:**

1. **Build Success**: ✅ Clean compilation with 0 errors
2. **Flash Success**: ✅ Programming completes without errors  
3. **Hardware Success**: ✅ LED0 solid ON, LED1 blinking
4. **Debug Success**: ✅ Can set breakpoints and inspect variables

---

## 📞 **Getting Additional Help**

### **If Issues Persist:**

**Option 1: S32 Design Studio Support**
- Community: https://community.nxp.com/t5/S32-Design-Studio/bd-p/s32ds
- Documentation: S32DS User Guide
- Examples: SDK example projects

**Option 2: Hardware-Specific Help**
- Check S32K312 EVB User Manual
- Verify board revision and errata
- Contact NXP support for hardware issues

**Option 3: OpenSDA Specific Issues**
- PE Micro website: https://www.pemicro.com/opensda/
- OpenSDA firmware updates
- Alternative debugger options

---

## 🚀 **Next Steps After Success**

**Once everything is working:**

1. **Explore BSW Features**
   - Modify LED blink patterns
   - Add CAN message transmission
   - Implement additional AUTOSAR services

2. **Advanced Debugging**
   - Real-time expression evaluation
   - Live variable modification  
   - Performance profiling

3. **Code Enhancement**
   - Add more AUTOSAR BSW modules
   - Implement safety mechanisms
   - Optimize for automotive requirements

**Your S32K312 EVB is now a complete automotive BSW development platform!** 🎉