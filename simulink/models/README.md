# Simulink Models Directory

## 📂 Model Files

This directory will contain the Simulink model files (`.slx`) after you create them.

### **Models to be created:**

1. **BMS_Model.slx** - Battery Management System
   - SOC estimation (Extended Kalman Filter)
   - Thermal management
   - Power limiting
   - Cell balancing
   - Safety monitoring

2. **Safety_Model.slx** - Active-Passive Safety System
   - ABS (Anti-lock Braking System)
   - ESC (Electronic Stability Control)
   - TCS (Traction Control System)
   - Crash detection
   - Airbag deployment logic

---

## 🚀 How to Create Models

### **Method 1: Automatic Creation (Easiest)**

Run the master demo - it creates models automatically:

```matlab
cd('../scripts')
Master_Demo
```

### **Method 2: Create Models Explicitly**

From the `scripts/` directory:

```matlab
cd('../scripts')
Create_All_Models    % Creates both models
```

Or create individually:

```matlab
Create_BMS_Model     % Creates BMS_Model.slx
Create_Safety_Model  % Creates Safety_Model.slx
```

---

## 📋 Why Are Models Not Included?

Simulink models are **binary files** (.slx) that cannot be easily version-controlled or created as text files. Instead, we provide:

1. **MATLAB scripts** that build the models programmatically
2. **Parameter files** with all configuration data
3. **Documentation** describing the model architecture

This approach:
- ✅ Works better with Git version control
- ✅ Allows customization before model creation
- ✅ Reduces repository size
- ✅ Ensures models match your MATLAB version

---

## 🔍 After Creation

Once models are created, you can:

### **Open in Simulink:**
```matlab
open_system('BMS_Model')
open_system('Safety_Model')
```

### **Run Simulation:**
```matlab
sim('BMS_Model')
sim('Safety_Model')
```

### **Generate Code:**
```matlab
cd('../config')
CodeGen_Config('BMS_Model')
slbuild('BMS_Model')
```

---

## 📊 Model Architecture

### **BMS_Model.slx Structure:**
```
Inputs:
  - Current demand [A]
  - Voltage measured [V]
  - Temperature ambient [°C]

Processing:
  - Extended Kalman Filter (SOC estimation)
  - Thermal model (heat generation/cooling)
  - Power limit calculation (SOC/temp based)
  - Cell balancing logic
  - Safety monitoring (OV/UV/OC/OT)

Outputs:
  - SOC [%]
  - SOH [%]
  - Power limits [kW]
  - Fault status [boolean]
```

### **Safety_Model.slx Structure:**
```
Inputs:
  - Acceleration (3-axis) [g]
  - Wheel speeds [km/h]
  - Steering angle [deg]
  - Brake pressure [bar]

Processing:
  - ABS controller (slip control)
  - ESC controller (yaw rate control)
  - Crash detection (threshold + timing)
  - Airbag deployment logic (multi-stage)

Outputs:
  - ABS active [boolean]
  - ESC active [boolean]
  - Airbag status [enum]
  - Crash detected [boolean]
```

---

## 🛠️ Troubleshooting

### **"Model not found" error**
- Run `Create_All_Models` to build the models first
- Check you're in the correct directory (`scripts/`)

### **"Out of memory" when creating models**
- Close other MATLAB windows
- Restart MATLAB with clean workspace
- Models are small (~1-2 MB each)

### **Want to modify model structure?**
- Edit `Create_BMS_Model.m` or `Create_Safety_Model.m`
- Delete existing .slx files and re-run creation script
- Or open model in Simulink and edit manually

---

## 📝 Model Files (After Creation)

After running the creation scripts, you'll have:

```
models/
├── BMS_Model.slx           (~1.5 MB)
├── Safety_Model.slx        (~1.2 MB)
└── README.md              (this file)
```

---

**Note:** `.slx` files are excluded from Git via `.gitignore` to keep the repository clean. Each user generates their own models using the provided scripts.

---

**Last Updated:** January 2026  
**MATLAB Version:** R2020b or later
