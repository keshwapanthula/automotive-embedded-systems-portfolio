# MCUXpresso S32K312 Project Creation Guide 🚀

## 📍 **YOUR MCUXPRESSO SETUP DETECTED**

**Workspace Path**: `C:\Users\sande\Documents\MCUXpressoIDE_11.9.0_2144\workspace`
**Version**: MCUXpresso IDE 11.9.0_2144
**Status**: ✅ Ready for S32K312 project creation

---

## 🚀 **STEP 1: Launch MCUXpresso IDE**

### **Find and Launch MCUXpresso:**
```bash
# Try these common locations for MCUXpresso IDE executable:
1. C:\Users\sande\Documents\MCUXpressoIDE_11.9.0_2144\ide\mcuxpressoide.exe
2. C:\nxp\MCUXpressoIDE_11.9.0_2144\ide\mcuxpressoide.exe  
3. C:\NXP\MCUXpressoIDE_11.9.0_2144\ide\mcuxpressoide.exe
4. Or launch from Start Menu: "MCUXpresso IDE"
```

**Workspace Selection:**
```
When MCUXpresso starts:
├── Workspace: C:\Users\sande\Documents\MCUXpressoIDE_11.9.0_2144\workspace ✅
├── Use this as default: ✅ Check
└── Launch ➜
```

---

## 🛠️ **STEP 2: Create S32K312 Project**

### **New Project Wizard:**
```
File → New → MCUXpresso IDE Project

Step 1: Select Processor
├── Processors: [Search] "S32K312" 
├── Select: S32K312KYFT0VLHT (should appear in list)
├── Package: LQFP144
└── Next ➜

Step 2: Project Settings  
├── Project name: BSW_S32K312_Demo
├── Project type: C Project
├── Location: Use default (your workspace)
├── SDK version: Latest available (should auto-detect)
└── Next ➜

Step 3: Template Selection
├── Template: SDK Examples → hello_world (or empty project)
├── SDK Debug console: UART
└── Finish ➜
```

### **If S32K312 Not Found:**
```bash
# Import S32K312 SDK:
1. Help → Install New Software
2. Add Local → Browse to SDK folder
3. Or download S32K312 SDK from NXP website
4. Import SDK into MCUXpresso
5. Retry project creation
```

---

## 📝 **STEP 3: Replace Code with Our BSW Implementation**

### **Replace main.c Content:**
```bash
# In MCUXpresso workspace:
1. Navigate: BSW_S32K312_Demo → source → main.c
2. Delete all existing content in main.c
3. Open: c:\Workspace Embedded\src\main_mcuxpresso.c (in file explorer)
4. Copy all content (Ctrl+A, Ctrl+C)
5. Paste into MCUXpresso main.c (Ctrl+V)
6. Save: Ctrl+S
```

### **Quick File Copy Commands:**
```bash
# Copy our BSW code to MCUXpresso project:
type "c:\Workspace Embedded\src\main_mcuxpresso.c" | clip
# Then paste (Ctrl+V) into MCUXpresso main.c
```

---

## 🔨 **STEP 4: Build Project**

### **Build Configuration:**
```
In MCUXpresso IDE:
1. Right-click project: BSW_S32K312_Demo
2. Properties → C/C++ Build → Settings
3. MCU C Compiler → Preprocessor:
   ├── Add Defined symbols:
   ├── S32K312
   └── CORE_M7
4. MCU C Compiler → Optimization:
   ├── Level: -O1 (for debugging)
   └── Debug level: -g3
5. Apply and Close
```

### **Build Process:**
```
1. Build: Project → Build Project (Ctrl+B)
2. Console should show:
   "Building target: BSW_S32K312_Demo.axf"
   "Finished building target"
   "Build Finished"

✅ Success: Debug/BSW_S32K312_Demo.axf created
❌ Errors: Check Problems view, may need SDK configuration
```

---

## 🚀 **STEP 5: Debug Configuration & Flash**

### **Create Debug Configuration:**
```
Run → Debug Configurations...

1. Double-click "C/C++ (NXP Semiconductors) MCU Application"
2. Configuration settings:
   ├── Name: S32K312_OpenSDA_Debug
   ├── Project: BSW_S32K312_Demo
   ├── C/C++ Application: Debug/BSW_S32K312_Demo.axf
   └── Build before launching: Yes

3. Debugger Tab:
   ├── Debug probe: PE OpenSDA (should auto-detect)
   ├── Interface: SWD
   ├── Speed: 1000 kHz
   └── Connect under reset: Yes

4. Apply → Debug
```

### **Expected Debug Output:**
```
MCUXpresso Debug Console:
"Connecting to target..."
"Connected to S32K312 via OpenSDA"
"Downloading application..."
"Download completed successfully"
"Starting target CPU..."
"Breakpoint set at main()"

✅ Success: Debug perspective opens, code stops at main()
```

---

## ✅ **STEP 6: Hardware Verification**

### **Expected S32K312 EVB Behavior:**
```
After successful debug launch:
├── LED0 (PTC29): Solid ON = BSW initialized ✅
├── LED1 (PTC30): Blinking every 500ms = Heartbeat ✅
├── Debug session: Active and responsive ✅
├── Board stable: No resets or crashes ✅
└── OpenSDA COM7: Available for debug output ✅
```

### **Debug Testing:**
```bash
# In MCUXpresso Debug perspective:
1. Set breakpoint in App_MainFunction()
2. Continue (F8) - should hit every ~500ms
3. Watch system_tick_count variable (should increment)
4. Step through LED toggle code (F6)
5. Observe LED1 state change in real-time
```

---

## 🔧 **TROUBLESHOOTING**

### **Build Issues:**

**Error: "fsl_device_registers.h not found"**
```
Fix:
├── Project Properties → C/C++ General → Paths and Symbols
├── Add Include: ${workspace_loc:/${ProjName}/sdk/devices/S32K312}
├── Refresh project (F5)
└── Clean and rebuild

Alternative:
├── Right-click project → SDK Management
├── Refresh/Re-import S32K312 SDK
└── Rebuild project
```

**Error: "BOARD_InitBootClocks undefined"**
```
Fix:
├── Add to project: board.c, clock_config.c (from SDK)
├── Or replace BOARD_InitBootClocks() with basic clock init
├── Check SDK template includes required files
└── Rebuild after adding files
```

### **Debug Connection Issues:**

**Error: "Cannot connect to target"**
```
Diagnostic:
1. Check Device Manager: COM7 OpenSDA still present?
2. Power cycle board: 12V off/on, USB disconnect/reconnect
3. Close other debug sessions in MCUXpresso
4. Check debug probe selection: PE OpenSDA

Fix:
├── Debug Configurations → Debugger
├── Refresh probe list
├── Select correct OpenSDA probe
├── Lower connection speed to 500 kHz if needed
└── Enable "Connect under reset"
```

**Error: "No S32K312 SDK found"**
```
Solution:
├── Help → Install New Software
├── Download S32K312 SDK from NXP website
├── Import SDK: File → Import → General → Archive File
├── Select SDK zip file
└── Restart MCUXpresso after import
```

### **Runtime Issues:**

**Issue: LEDs not working**
```
Debug Steps:
1. Set breakpoint in MCAL_GPIO_Init()
2. Check if CLOCK_EnableClock(kCLOCK_PortC) executes
3. Verify GPIO register values in Memory view
4. Check PORT configuration: PORT_SetPinConfig success
5. Monitor GPIO_PinWrite() calls

Common Fixes:
├── Verify clock domain enabled for PORTC
├── Check pin multiplexing configuration
├── Ensure GPIO direction set to output
└── Validate pin numbers (PTC29, PTC30)
```

**Issue: Code stops unexpectedly**
```
Diagnostic:
├── Check for unhandled exceptions
├── Monitor stack pointer in registers view
├── Verify SysTick interrupt not causing issues
├── Check reset cause register

Solutions:
├── Add exception handlers to project
├── Increase stack size in linker script
├── Disable interrupts during debugging
└── Check for stack overflow
```

---

## 🏆 **SUCCESS CRITERIA**

### **Complete Success Checklist:**
```
✅ MCUXpresso IDE launches successfully
✅ S32K312 project creates without errors
✅ BSW code builds clean (0 errors, 0 warnings)
✅ Debug connection established to OpenSDA
✅ Code flashes and starts executing
✅ LED0 solid ON (initialization complete)
✅ LED1 blinking 500ms (application heartbeat)
✅ Breakpoints work in debug session
✅ Variables visible and updating
✅ Step debugging functional (F6, F8)
✅ No unexpected resets or exceptions
```

---

## ⚡ **QUICK LAUNCH COMMANDS**

### **Launch MCUXpresso:**
```bash
# Try from Start Menu:
start "" "MCUXpresso IDE"

# Or common installation paths:
start "" "C:\nxp\MCUXpressoIDE_11.9.0_2144\ide\mcuxpressoide.exe"
start "" "C:\NXP\MCUXpressoIDE_11.9.0_2144\ide\mcuxpressoide.exe"
```

### **Copy BSW Code:**
```bash
# Copy to clipboard:
type "c:\Workspace Embedded\src\main_mcuxpresso.c" | clip

# Then in MCUXpresso:
# 1. Open main.c
# 2. Select All (Ctrl+A)
# 3. Paste (Ctrl+V)
# 4. Save (Ctrl+S)
```

---

## 🚀 **YOU'RE ALMOST THERE!**

**Current Status:**
✅ MCUXpresso IDE installed and configured
✅ S32K312 EVB connected and recognized (OpenSDA COM7)
✅ BSW code ready and optimized for MCUXpresso
✅ Complete setup guide available

**Next Actions:**
1. **Launch MCUXpresso IDE** (from Start Menu or file path)
2. **Create S32K312 project** (5 minutes)
3. **Copy our BSW code** (2 minutes)
4. **Build and debug** (3 minutes)
5. **See LEDs blinking!** ✨

**Total time to running code: 10 minutes!** 🏁

Your automotive BSW will be running on the S32K312 EVB very soon! 💪