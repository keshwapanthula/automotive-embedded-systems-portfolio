# TM4C123 LaunchPad - Quick Setup Guide
**Get the TI LaunchPad running in 30 minutes for interviews**

## 🚀 Quick Start (No IDE Required)

### 1. Hardware Check
```bash
# Connect your EK-TM4C123GXL LaunchPad via USB
# Should show up as mass storage device
# Red power LED should be on
```

### 2. Install Toolchain
```bash
# Option A: ARM GCC Toolchain
# Download from: https://developer.arm.com/downloads/-/gnu-rm
# Add to PATH: C:\Program Files (x86)\GNU Arm Embedded Toolchain\12.2 rel1\bin

# Option B: TI Code Composer Studio (includes everything)
# Download from: https://www.ti.com/tool/CCSTUDIO
```

### 3. Build Project
```bash
cd "c:\Workspace Embedded\TM4C123_LaunchPad"

# Quick test build (without TivaWare first)
make help

# Install dependencies
make install-deps

# Update Makefile paths if needed, then:
make all
```

### 4. Flash and Test
```bash
# Option A: Using lm4flash (simplest)
make flash

# Option B: Copy .bin file to LaunchPad drive
cp tm4c123_demo.bin /d/LAUNCHPAD/

# Option C: Use OpenOCD
make flash-openocd
```

### 5. Test Communication
```bash
# Open serial terminal (115200 baud)
# PuTTY, TeraTerm, or VS Code Serial Monitor
# Port: Check Device Manager for "Stellaris Virtual Serial Port"

# You should see:
# =====================================
# TM4C123GXL LaunchPad Demo
# ARM Cortex-M4F @ 80MHz
# Interview Preparation Project
# =====================================
# Type 'H' for help
```

## 🎯 Quick Demo Commands (For Interviews)

Connect via serial terminal and try these:

```
H          # Help - shows all commands
S          # System status - shows hardware info
R          # Red LED on
G          # Green LED on  
B          # Blue LED on
A          # All LEDs on (white)
O          # All LEDs off

# Hardware interaction:
# SW1 button - cycles through colors
# SW2 button - turns all LEDs off
# Blue LED - heartbeat blink every second
```

## 📊 Interview Advantage: S32K312 vs TM4C123

| Feature | S32K312 EVB | TM4C123 LaunchPad | Interview Value |
|---------|-------------|-------------------|-----------------|
| **Core** | ARM Cortex-M7 @ 160MHz | ARM Cortex-M4F @ 80MHz | Multi-core experience |
| **Memory** | 2MB Flash, 384KB RAM | 256KB Flash, 32KB RAM | Resource optimization |
| **FPU** | Double precision | Single precision | Floating-point knowledge |
| **Vendor** | NXP (Automotive) | TI (General purpose) | Multi-vendor experience |
| **SDK** | S32K SDK | TivaWare | Different abstraction layers |
| **Cost** | ~$100 | ~$20 | Budget-conscious design |
| **UART** | FlexComm | Traditional UART | Interface comparison |
| **Bootloader** | Professional grade | Educational | Scalability understanding |

## 🎤 30-Second Interview Demo Script

> "I have experience with multiple ARM Cortex platforms. Here's my TM4C123 running at 80MHz with hardware floating-point..."
> 
> *[Type 'S' to show system status]*
> 
> "You can see it's running my custom bootloader protocol. I can demonstrate real-time interrupt handling..."
> 
> *[Type 'G' for LED control, press SW1 for color cycling]*
> 
> "The firmware shows UART communication, timer interrupts, and GPIO control. I also have this running on a higher-performance NXP S32K312 for automotive applications, demonstrating scalability across different ARM architectures."

## ⚡ Instant Project Ideas (10-15 minutes each)

### 1. **PWM Audio Buzzer**
```c
// Add PWM buzzer on Pin PB6
// Play musical notes via UART commands
// Demo: PWM frequency control
```

### 2. **Temperature Monitor** 
```c
// Use internal temperature sensor
// Display via UART every 5 seconds  
// Demo: ADC sampling + averaging
```

### 3. **Simple RTOS Demo**
```c
// Add FreeRTOS or custom scheduler
// Multiple LED tasks with different priorities
// Demo: Real-time task management
```

### 4. **CAN Bus Simulator**
```c
// Software CAN protocol on UART
// Demonstrate automotive messaging
// Demo: Protocol knowledge
```

## 🔧 Troubleshooting

### Build Issues
```bash
# ARM GCC not found
export PATH=$PATH:/c/arm-gcc/bin

# TivaWare not found  
# Update TIVAWARE_ROOT in Makefile
# Or download from TI website

# Linker errors
# Check startup_gcc.c is included in build
```

### Flash Issues
```bash
# Device not found
# Check USB connection and drivers
# May need TI drivers from CCS

# Permission errors on Windows
# Run command prompt as Administrator 
# Or use copy method instead
```

### Serial Issues 
```bash
# No response
# Check baud rate (115200)
# Check correct COM port
# Try different terminal program
```

## 🎯 Next Steps

1. **Try the demo** (5 minutes)
2. **Add a new feature** (15 minutes) 
3. **Compare with S32K312** (5 minutes)
4. **Prepare interview story** (5 minutes)

**Total setup time: ~30 minutes to interview-ready demo**

---

## 💡 Pro Interview Tips

- **Show breadth**: "I work with both NXP and TI ARM platforms"
- **Show depth**: "Here's how the interrupt vector tables differ"  
- **Show adaptability**: "I can quickly port between architectures"
- **Show professionalism**: "I use proper build systems and source control"

**You now have TWO working embedded platforms for interviews! 🚀**