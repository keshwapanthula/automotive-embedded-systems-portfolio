# S32K312 OpenSDA Flashing Instructions 🚀

## ✅ **BOARD STATUS: CONNECTED AND READY**

Your S32K312 EVB is **successfully detected** with OpenSDA debugger:
- **Device**: OpenSDA - CDC Serial Port (COM7) ✅
- **Status**: Communication port active (busy = in use by debugger) ✅  
- **Hardware**: PE Micro OpenSDA interface ✅

---

## 🔧 **IMMEDIATE STEPS TO FLASH CODE**

### **Step 1: Close Any Open S32DS Sessions**
```bash
# If S32 Design Studio is open:
1. Close all debug sessions
2. Disconnect any active debugger connections  
3. Close S32DS completely
4. COM7 should become available
```

### **Step 2: Create New S32K312 OpenSDA Project**

**In S32 Design Studio:**
```
File → New → S32DS Project
├── Project Type: S32K312 Automotive MCU
├── Processor: S32K312KYFT0VLHT
├── Core: ARM Cortex-M7
├── Debugger: PE OpenSDA (NOT J-Link!)
├── Connection: SWD Interface
└── Template: Empty Project
```

### **Step 3: Configure Debug Settings**
```
Debug Configurations → New:
├── Name: S32K312_OpenSDA_Debug
├── Project: [Your project name]  
├── C/C++ Application: [Your .elf file]
├── Debugger: PE GDB Server
├── Connection: OpenSDA
├── Interface: SWD
├── Target: S32K312
├── Port Speed: 1000 kHz (conservative)
└── Reset: Connect under reset
```

### **Step 4: Copy Our BSW Code**
```bash
# Copy the OpenSDA-compatible code:
1. Copy contents of S32K312_OpenSDA_Project.c 
2. Paste into your main.c in S32DS project
3. Add required header files
4. Build project (Ctrl+B)
5. Should compile without errors
```

---

## 🔨 **BUILD CONFIGURATION**

### **Compiler Settings:**
```
Project Properties → C/C++ Build → Settings:

ARM GCC Compiler:
├── Optimization: -O1 (for debugging)
├── Debug Level: -g3 (full debug info)  
├── Target: -mcpu=cortex-m7
├── FPU: -mfpu=fpv5-d16 -mfloat-abi=hard
├── Defines: S32K312, CORE_M7
└── Include paths: [SDK includes]

ARM GCC Linker:
├── Memory Layout: S32K312_flash.ld
├── Libraries: [S32K312 SDK libs]
├── Entry Point: Reset_Handler
└── Output Format: .elf + .hex
```

---

## 📥 **FLASH PROGRAMMING STEPS**

### **Method 1: S32 Design Studio (Recommended)**
```bash
1. Build project (should create .elf file)
2. Right-click project → Debug As → S32DS Debug
3. Select "PE OpenSDA" when prompted
4. Code automatically flashed and debugged
5. Should see LEDs blinking on board
```

### **Method 2: PE Micro Flash Tool**
```bash
# If S32DS debug doesn't work:
1. Download PE Micro Flash Programming software
2. Connect to S32K312 via OpenSDA
3. Load your .hex file
4. Program flash directly
5. Reset board to run code
```

### **Method 3: Command Line (Advanced)**
```bash
# Using PE GDB Server:
pe_gdb_server -device=S32K312 -startserver -interface=opensda

# In another terminal:
arm-none-eabi-gdb your_project.elf
(gdb) target remote localhost:3333
(gdb) monitor reset halt
(gdb) load
(gdb) monitor reset
(gdb) continue
```

---

## 🔍 **VERIFICATION STEPS**

### **After Programming:**
```
Expected Board Behavior:
├── LED0 (PTC29): Solid ON = Initialization OK ✅
├── LED1 (PTC30): Blinking = Application running ✅  
├── COM7: Available for UART output
├── No smoke or excessive heat ✅
└── Current draw: ~200-300mA ✅
```

### **Debug Verification:**
```bash
# In S32DS Debug perspective:
1. Set breakpoint in main()
2. Should hit breakpoint ✅
3. Step through code ✅  
4. Watch variables ✅
5. Memory view shows correct values ✅
```

---

## 🆘 **TROUBLESHOOTING**

### **If Build Fails:**
```
Common Issues:
├── Missing SDK includes → Install S32K312 SDK
├── Wrong target selected → Verify S32K312KYFT0VLHT
├── OpenSDA not detected → Check Device Manager
└── Linker errors → Verify memory layout file
```

### **If Programming Fails:**
```  
Debugging Steps:
├── Check power supply (12V + USB-C) ✅
├── Verify OpenSDA firmware version
├── Try different USB cable/port
├── Reset board with RESET button
└── Update PE Micro OpenSDA tools
```

### **If Code Doesn't Run:**
```
Check This:
├── Vector table correct for ARM Cortex-M7
├── Clock configuration valid  
├── Memory layout matches linker script
├── Reset handler properly defined
└── Stack pointer initialized correctly
```

---

## 📞 **NEXT ACTIONS FOR YOU**

1. **Install S32 Design Studio** (if not already installed)
2. **Create new S32K312 project** with OpenSDA debugger
3. **Copy our BSW code** from S32K312_OpenSDA_Project.c
4. **Build and flash** using S32DS debug interface  
5. **Verify LEDs blinking** to confirm code is running

**Tell me which step you'd like help with!** 🚀

Your board is definitely working - we just need to get the code flashed onto it! 💪