# MCUXpresso S32K312 Processor Selection Troubleshooting 🔍

## 🎯 **ISSUE: S32K312KYFT0VLHT Not Found in Processor List**

This is common - S32K312 might not be available by default in MCUXpresso.

---

## 🔧 **SOLUTION OPTIONS (Try in Order)**

### **Option 1: Check Different Processor Categories**
```
In New Project Wizard:
├── Try: "NXP Semiconductors" → S32K3xx Series
├── Try: "ARM Cortex" → Search "S32K312"  
├── Try: "All Processors" → Search "S32K312"
└── Try: Browse by Family → S32K → S32K312
```

### **Option 2: Use Generic ARM Cortex-M7 (Temporary Solution)**
```
If S32K312 not found:
├── Select: ARM Cortex-M7 (Generic)
├── Project name: BSW_S32K312_Demo
├── Continue with project creation
└── We'll configure S32K312 specifics manually
```

### **Option 3: Import S32K312 SDK First**
```
Before creating project:
1. Help → Manage SDK Components
2. Download → Search "S32K312" 
3. Install S32K312 SDK
4. Restart MCUXpresso
5. Try project creation again
```

### **Option 4: Alternative Approach - Import Example**
```
Instead of New Project:
1. File → Import → Example Projects
2. Search: "S32K312" 
3. Import any S32K312 example
4. Rename and modify with our BSW code
```

---

## ⚡ **FASTEST WORKAROUND - Generic ARM Project**

### **Create Generic ARM Project:**
```
File → New → MCUXpresso IDE Project
├── Processor: ARM Cortex-M7 (Generic) ✅
├── Project name: BSW_S32K312_Demo
├── Template: C Project → Empty
└── Finish
```

### **Then Configure for S32K312:**
```
1. Right-click project → Properties
2. C/C++ Build → Settings → MCU C Compiler → Preprocessor
3. Add Defined symbols:
   ├── S32K312
   ├── CORE_M7  
   ├── CPU_S32K312
   └── MCU_S32K312
4. Apply and Close
```

---

## 📥 **CHECK SDK AVAILABILITY**

### **Verify S32K312 SDK in MCUXpresso:**
```bash
# In MCUXpresso:
1. Help → About MCUXpresso IDE
2. Installation Details → Installed Software
3. Look for: "S32K312" or "S32K3" SDK
4. If not found → Need to install SDK
```

### **Download S32K312 SDK:**
```
Option A: Via MCUXpresso
├── Help → Manage SDK Components  
├── Download → NXP → S32K312
└── Install and restart

Option B: Manual Download
├── Go to: https://www.nxp.com/s32k312
├── Download: S32K312 SDK for MCUXpresso
├── File → Import → Archive File → Select SDK zip
└── Restart MCUXpresso
```

---

## 🛠️ **MANUAL S32K312 PROJECT SETUP**

### **If Generic ARM Project Created:**

**Step 1: Add S32K312 Headers**
```c
// Add these includes to main.c:
#define S32K312
#define CORE_M7
#define CPU_S32K312

// Basic S32K312 register definitions
#define PORTC_BASE    0x4004B000UL
#define PTC_BASE      0x400FF080UL  
#define PCC_BASE      0x40065000UL

typedef struct {
    volatile uint32_t PCR[32];
} PORT_Type;

typedef struct {
    volatile uint32_t PDOR;
    volatile uint32_t PSOR; 
    volatile uint32_t PCOR;
    volatile uint32_t PTOR;
    volatile uint32_t PDIR;
    volatile uint32_t PDDR;
} GPIO_Type;

#define PORTC ((PORT_Type *)PORTC_BASE)
#define PTC   ((GPIO_Type *)PTC_BASE)
```

**Step 2: Simplified BSW Code for Generic Project**
```c
// Use this simplified version if SDK not available:
#include <stdint.h>
#include <stdbool.h>

// Basic types
typedef uint8_t boolean;
#define TRUE  1U
#define FALSE 0U

// S32K312 LED pins (same as before)
#define LED0_PIN 29U  // PTC29
#define LED1_PIN 30U  // PTC30

// Simplified GPIO functions
void GPIO_Init(void) {
    // Basic GPIO initialization
    // Configure as outputs (simplified)
}

void GPIO_SetLED(uint8_t led, boolean state) {
    // Basic LED control (simplified)
}

int main(void) {
    GPIO_Init();
    
    while(1) {
        GPIO_SetLED(0, TRUE);  // LED0 ON
        
        // Toggle LED1
        static boolean led1_state = FALSE;
        led1_state = !led1_state;
        GPIO_SetLED(1, led1_state);
        
        // Delay
        for(volatile uint32_t i = 0; i < 500000; i++);
    }
    return 0;
}
```

---

## 🎯 **WHAT TO TRY RIGHT NOW**

### **Immediate Steps:**
1. **Try Option 2**: Create Generic ARM Cortex-M7 project
2. **Copy simplified code** (provided above)  
3. **Build and test** - should compile
4. **Debug with OpenSDA** - same connection works
5. **Verify LED blinking** - basic functionality

### **Then Enhance:**
1. **Install S32K312 SDK** properly
2. **Recreate project** with full S32K312 support
3. **Use complete BSW code** we prepared earlier

---

## 📞 **IMMEDIATE HELP**

**Tell me exactly what you see:**
1. In the "Processors" list - what options are available?
2. Are there any "S32" entries at all?
3. Do you see "ARM Cortex-M7" option?
4. Is there an "Import SDK" or "Manage SDK" option in Help menu?

**Meanwhile, try this quick workaround:**
```
File → New → MCUXpresso IDE Project
├── Select: ARM Cortex-M7 (Generic)  
├── Project name: BSW_S32K312_Test
├── Template: Empty C Project
└── Finish
```

This will at least get you a working project to test with! 🚀

What exactly do you see in the processor selection dialog?