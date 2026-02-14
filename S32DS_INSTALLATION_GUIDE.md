# S32DS Installation & Programming Guide 🚀

## 📥 **STEP 1: Download S32 Design Studio**

**Download Page**: https://www.nxp.com/design/software/development-software/s32-design-studio-ide
(Already opened in browser)

### **Download Instructions:**
```
1. Click "Downloads" tab on the NXP page
2. Find: "S32 Design Studio for S32 Platform" 
3. Version: 3.5 (or latest available)
4. Click "Download" 
5. Register/Login with NXP account (free)
6. Select: "S32DS for Windows x64"
7. File: ~3GB (S32DS_3.5_Win64.exe or similar)
```

### **System Requirements Verification:**
```
✅ Windows 64-bit: Confirmed
✅ RAM 8GB+: Confirmed  
✅ Disk Space: Need ~10GB free
✅ Internet: Required for download
✅ Admin Rights: Required for installation
```

---

## 💿 **STEP 2: Install S32 Design Studio**

### **Installation Process:**
```
1. Run downloaded .exe as Administrator
2. Installation Wizard:
   ├── Welcome → Next
   ├── License Agreement → Accept → Next  
   ├── Installation Directory: C:\NXP\S32DS_3.5\ → Next
   ├── Components Selection:
   │   ✅ S32K3 SDK (REQUIRED for your board)
   │   ✅ PE Micro OpenSDA tools (REQUIRED for debugging)
   │   ✅ ARM GCC toolchain
   │   ✅ Example projects
   │   └── Install
   └── Wait 30-45 minutes for installation
```

### **Post-Installation Verification:**
```bash
# Should exist after installation:
C:\NXP\S32DS_3.5\S32DS\eclipse\S32DS.exe
C:\NXP\S32DS_3.5\S32DS\build_tools\pemicro\pe_gdb_server.exe
```

---

## 🛠️ **STEP 3: Create S32K312 Project (Immediate)**

### **Launch S32DS:**
```
1. Start: C:\NXP\S32DS_3.5\S32DS\eclipse\S32DS.exe
2. Workspace: C:\S32DS_Workspace (or accept default)
3. Close Welcome screen if appears
```

### **New Project Creation:**
```
File → New → S32DS Project

Project Wizard:
├── Page 1: Select Target
│   ├── Device Family: S32K3xx Series
│   ├── Device: S32K312KYFT0VLHT
│   └── Next
├── Page 2: Project Details  
│   ├── Project name: BSW_S32K312_Demo
│   ├── Use default location: Yes
│   ├── Toolchain: S32DS ARM  
│   └── Next
├── Page 3: SDK Selection
│   ├── SDK: S32K3 RTD 3.0.0 (should auto-detect)
│   ├── RTD version: Latest available
│   └── Next
└── Page 4: Template
    ├── Template: Empty Project
    └── Finish
```

---

## 📝 **STEP 4: Add Our BSW Code**

### **Replace Default Code:**
```bash
# In S32DS workspace:
1. Navigate: BSW_S32K312_Demo/src/main.c
2. Delete all existing content
3. Copy complete content from: c:\Workspace Embedded\src\main_s32ds_ready.c
4. Paste into main.c
5. Save: Ctrl+S
```

### **Quick Code Copy:**
```bash
# Ready-to-use code file:
File: c:\Workspace Embedded\COPY_TO_S32DS_main.c

# Copy contents to S32DS project:
1. Open: COPY_TO_S32DS_main.c (in this workspace)
2. Select All: Ctrl+A
3. Copy: Ctrl+C  
4. Switch to S32DS main.c
5. Select All: Ctrl+A
6. Paste: Ctrl+V
7. Save: Ctrl+S
```

---

## 🔨 **STEP 5: Build Project**

### **Build Configuration:**
```
1. Right-click project: BSW_S32K312_Demo
2. Properties → C/C++ Build → Settings
3. Verify:
   ├── Target: ARM Cortex-M7
   ├── Optimization: -O1 (for debugging)
   ├── Debug info: -g3 (maximum)
   └── Defines: S32K312, CORE_M7
4. Apply and Close
```

### **Build Process:**
```
1. Build: Project → Build Project (Ctrl+B)
2. Console should show:
   "Building target: BSW_S32K312_Demo.elf"
   "Finished building target: BSW_S32K312_Demo.elf"
   "Build Finished. 0 errors, 0 warnings"

✅ Success: Debug/BSW_S32K312_Demo.elf created
❌ Errors: Check Problems view for issues
```

---

## 🚀 **STEP 6: Debug Configuration & Flash**

### **Create Debug Configuration:**
```
Run → Debug Configurations...

1. Right-click "C/C++ Remote Application" → New
2. Configuration settings:
   ├── Name: S32K312_OpenSDA_Debug
   ├── Project: BSW_S32K312_Demo
   ├── C/C++ Application: Debug/BSW_S32K312_Demo.elf
   └── Build before launching: Yes

3. Debugger Tab:
   ├── Debugger type: PE GDB Server
   ├── GDB debugger: arm-none-eabi-gdb
   └── Stop on startup at: main

4. Connection Tab:
   ├── Target: S32K312 
   ├── Connection: OpenSDA
   ├── Interface: SWD
   ├── Speed: 1000 kHz
   └── Connect under reset: Yes

5. Apply → Debug
```

### **First Flash & Debug:**
```
Expected Debug Console Output:
"Connecting to target..."
"Connected to target via OpenSDA"
"Downloading application..."
"Download completed successfully"  
"Starting target CPU..."
"Breakpoint set at main()"

✅ Success: Debug perspective opens, breakpoint at main()
```

---

## ✅ **STEP 7: Verify Success**

### **Hardware Verification:**
```
S32K312 EVB Behavior:
├── LED0 (PTC29): Solid ON = BSW initialized ✅
├── LED1 (PTC30): Blinking 500ms = App running ✅  
├── Board stable: No unexpected resets ✅
└── Current draw: ~200-300mA normal ✅
```

### **Debug Session Verification:**
```
S32DS Debug Perspective:
├── Code stops at main() breakpoint ✅
├── Variables view: Shows system_tick_count ✅
├── Step debugging: F6 works ✅  
├── Continue: F8 resumes execution ✅
└── LED behavior visible in real-time ✅
```

### **Code Execution Test:**
```bash
# In S32DS debug session:
1. Set breakpoint in App_MainFunction()
2. Continue (F8) - should hit every ~500ms
3. Watch system_tick_count - should increment
4. Step through LED toggle code
5. Observe LED1 change state on hardware
```

---

## 🔧 **TROUBLESHOOTING COMMON ISSUES**

### **Build Errors:**

**Error: "S32K312.h not found"**
```
Fix:
├── Project Properties → C/C++ General → Paths and Symbols
├── Add include: ${workspace_loc:/${ProjName}/SDK/platform/devices}
├── Refresh project: F5
└── Clean and rebuild
```

**Error: "SystemInit undefined"**
```
Fix:
├── Check S32K312 SDK properly linked
├── Project Properties → C/C++ Build → Settings → Linker
├── Add library: S32K312_startup
└── Rebuild project
```

### **Connection Errors:**

**Error: "Cannot connect to target"**
```
Diagnostic:
1. Check Device Manager: COM7 still present?
2. Power cycle: 12V off/on, USB disconnect/reconnect
3. Close other debug sessions
4. Try lower connection speed: 500 kHz

Fix:
├── Debug Configurations → Connection
├── Delete and recreate configuration  
├── Set speed: 1000 kHz → 500 kHz
└── Enable "Connect under reset"
```

**Error: "PE GDB Server not responding"**
```
Fix:
├── Close S32DS completely
├── Check Windows Task Manager: Kill pe_gdb_server.exe
├── Restart S32DS
├── Power cycle board
└── Try debug configuration again
```

### **Runtime Issues:**

**Issue: LEDs not working**
```
Debug Steps:
1. Set breakpoint in MCAL_GPIO_Init()
2. Check if function executes
3. Examine PTC register values in Memory view
4. Verify clock enabled: PCC->PCCn[PCC_PORTC_INDEX]
5. Check pin configuration: PORTC->PCR[29] and [30]

Common Causes:
├── Clock not enabled for PORTC
├── Pin multiplexing incorrect  
├── System stuck in initialization
└── Watchdog causing resets
```

**Issue: Code doesn't start**
```
Debug Steps:
1. Check if main() reached: Set breakpoint
2. Verify SystemInit() completes
3. Check reset cause in debugger
4. Monitor stack pointer validity

Common Causes:
├── Clock configuration failure
├── Vector table corruption
├── Stack overflow
└── Unhandled exception
```

---

## 🎉 **SUCCESS CRITERIA**

### **Complete Success Checklist:**
```
✅ S32DS installation complete
✅ Project builds without errors  
✅ Debug connection established
✅ Code flashed successfully
✅ LED0 solid ON (init complete)
✅ LED1 blinking 500ms (heartbeat)
✅ Debugger can set breakpoints
✅ Variables visible in debug view
✅ Step debugging functional
✅ No unexpected resets or crashes
```

### **Performance Verification:**
```
System Metrics:
├── Build time: <30 seconds ✅
├── Flash programming: <10 seconds ✅  
├── Debug connection: <5 seconds ✅
├── Code execution: Immediate ✅
└── LED response: Real-time ✅
```

---

## 🚀 **NEXT STEPS AFTER SUCCESS**

### **BSW Enhancement Options:**
```
1. Add CAN Communication:
   - Implement FlexCAN driver
   - Send periodic CAN frames
   - Test with CAN analyzer

2. Expand AUTOSAR Services:
   - Diagnostic Event Manager
   - Flash driver implementation  
   - Watchdog management

3. Safety Features:
   - Memory protection
   - Error handling
   - ISO 26262 compliance
```

### **Advanced Debugging:**
```
1. Real-time Profiling:
   - Execution time measurement
   - Interrupt latency analysis
   - CPU load monitoring

2. Memory Analysis:
   - Stack usage monitoring
   - Heap fragmentation
   - Flash wear leveling

3. System Integration:
   - Multi-core debugging  
   - Inter-core communication
   - Resource sharing
```

---

## 📞 **SUPPORT RESOURCES**

### **If You Encounter Issues:**

**NXP Community:**
- Forum: https://community.nxp.com/t5/S32-Design-Studio/bd-p/s32ds
- S32DS User Guide: In Help menu
- S32K312 Reference Manual: Available on NXP website

**Hardware Support:**
- S32K312 EVB User Manual
- OpenSDA firmware updates
- Board schematics and layouts

**Development Resources:**
- AUTOSAR specification documents  
- S32K312 SDK examples
- Automotive software best practices

---

## ⏰ **TIMELINE SUMMARY**

```
Phase 1: Download & Install (30-60 min)
├── S32DS download: 15-30 min
├── Installation: 30-45 min
└── Initial setup: 5 min

Phase 2: Project & Code (10-15 min)
├── Create project: 5 min
├── Copy BSW code: 2 min
├── Build project: 3 min
└── Debug configuration: 5 min

Phase 3: Flash & Verify (5-10 min)
├── First flash: 5 min
├── Hardware verification: 2 min
├── Debug testing: 3 min
└── Success confirmation: Immediate

Total Time: 45-85 minutes
Active Work: 25-40 minutes
Waiting Time: 20-45 minutes (downloads/installs)
```

**Your S32K312 EVB will be running automotive BSW code within 1-2 hours!** 🎯