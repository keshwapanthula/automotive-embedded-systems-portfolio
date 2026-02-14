# MATLAB/Simulink Quick Start Guide

## 🚀 5-Minute Quick Start

**IMPORTANT:** These are MATLAB commands. You must run MATLAB first!

**NOTE:** Simulink model files (.slx) don't exist initially - they will be created automatically when you run the demo, or you can create them manually first (see below).

### **Option 1: Run Complete Demo (Recommended)**

This automatically creates the models and runs simulations.

**From Windows Command Prompt:**
```bash
cd "c:\Workspace Embedded\simulink\scripts"
matlab -batch Master_Demo
```

**Or from MATLAB GUI:**
```matlab
cd('c:\Workspace Embedded\simulink\scripts')
Master_Demo
```

This runs the entire workflow: initialization → simulation → code generation

---

### **Option 2: Create Models First (Recommended for beginners)**

If you want to see the models in Simulink before running simulations:

**In MATLAB:**
```matlab
cd('c:\Workspace Embedded\simulink\scripts')
Create_All_Models    % Creates BMS_Model.slx and Safety_Model.slx
```

This creates:
- `models/BMS_Model.slx` - Battery Management System model
- `models/Safety_Model.slx` - Active-Passive Safety model

Then you can open them:
```matlab
open_system('../models/BMS_Model')
open_system('../models/Safety_Model')
```

### **Option 3: Step-by-Step (in MATLAB)**

**First, open MATLAB and navigate to the project:**
```matlab
cd('c:\Workspace Embedded\simulink\scripts')
```

#### **1. Create Models** (if they don't exist)
```matlab
Create_All_Models    % Creates .slx files in models/ directory
```

#### **2. Initialize Parameters**
```matl3. Run Simulation**
```matlab
Simulate_BMS        % Run BMS simulation with drive cycle
```

#### **4. Build Simulink Model** (alternative - if you want to modify structure)
```matlab
Create_BMS_Model     % Create/recreate BMS_Model.slx
Create_Safety_Model  # Create/recreate Safety_Model.slx
```

#### **5. Build Simulink Model** (if .slx doesn't exist)
```matlab
Build_BMS_Model     % Programmatically create BMS_Model.slx
```

#### **4. Generate Code** (requires Embedded Coder)
```matlab
cd('../config')
CodeGen_Config('BMS_Model')    % Configure code generation
slbuild('BMS_Model')           % Build and generate C code
```

---

## 📊 Expected Results

### **Console Output:**
```
╔════════════════════════════════════════════════╗
║   Battery Management System Simulation        ║
╚════════════════════════════════════════════════╝

SCENARIO 1: Normal Driving Cycle (WLTP-like)
Initial SOC:      80.0 %
Final SOC:        65.3 %
Energy Used:      3.91 kWh
Max Temperature:  38.2 °C
```

### **Generated Plots:**
1. State of Charge vs Time
2. Pack Voltage vs Time
3. Pack Current vs Time
4. Battery Temperature vs Time
5. Power Limits
6. Drive Cycle Power Demand

### **Generated Files:**
- `BMS_SimulationResults.mat` - All simulation data
- `build/BMS_Model/BMS_Model.c` - Generated C code (if Embedded Coder available)
- `build/BMS_Model/BMS_Model.h` - Generated header file

---

## 🔧 Key Parameters

### **BMS Model**
```matlab
Battery.NumCells = 96          % Cells in series
Battery.PackVoltage = 355.2    % V
Battery.Capacity = 75          % Ah
SOC.Initial = 80               % %
KF.Ts = 0.1                    % 100 ms (10 Hz)
Power.MaxDischarge = 150       % kW
```

### **Safety Model**
```matlab
Crash.AccelThreshold = 8.0     % g
Crash.DetectionTime = 0.015    % 15 ms
ABS.CycleFrequency = 10        % Hz
ESC.ResponseTime = 0.015       % 15 ms (ASIL-D target)
Sim.FixedStep = 0.001          % 1 ms (1000 Hz)
```

---

## 🎯 Common Tasks

### **Modify Drive Cycle**
```matlab
% Edit in BMS_Initialize.m
DriveCycle.Time = 0:1:1800;    % 30 minutes
DriveCycle.Power = ...;        % Custom power profile [kW]
```

### **Change Sample Time**
```matlab
% Edit in BMS_Initialize.m
KF.Ts = 0.05;                  % 50 ms (20 Hz)
Sim.FixedStep = 0.05;          % Must match
```

### **Enable Fault Injection**
```matlab
% Edit in BMS_Initialize.m
Fault.Enable = true;
Fault.Type = 'OverTemp';       % 'OverTemp', 'OverVolt', 'OverCurrent'
Fault.StartTime = 500;         % Inject at 500s
```

### **Add Custom Scenario**
```matlab
% Edit Simulate_BMS.m
% Add new scenario at end of file
Current_Custom = 200 * ones(size(t));  % 200A continuous
% Run simulation...
```

---

## 🐛 Troubleshooting

### **Error: "Model not found"**
```matlab
% Build model first
Build_BMS_Model()
```

### **Error: "Embedded Coder license not available"**
```matlab
% Check license
license('test', 'RTW_Embedded_Coder')  % Should return 1

% If 0, code generation won't work
% You can still run simulations without code generation
```

### **Warning: "Algebraic loop detected"**
```matlab
% Add Unit Delay block to break loop
% Or enable "Algebraic loop" solver option
set_param('BMS_Model', 'AlgebraicLoopSolver', 'LineSearch')
```

### **Plots not showing**
```matlab
% Figures may be behind other windows
figure(1)  % Bring to front
```

---

## 💻 Code Generation Workflow

```
1. Configure Model
   ↓
   CodeGen_Config('BMS_Model')
   
2. Build Model
   ↓
   slbuild('BMS_Model')
   
3. Check Generated Code
   ↓
   build/BMS_Model/BMS_Model.c
   
4. View Code Generation Report
   ↓
   build/BMS_Model/html/index.html
   
5. Copy to AUTOSAR Project
   ↓
   cp build/BMS_Model/*.c src/application/powertrain/
```

---

## 📦 Required Toolboxes

### **Minimum (for simulation only):**
- ✅ MATLAB R2020b+
- ✅ Simulink

### **For Code Generation:**
- ✅ Embedded Coder
- ✅ Simulink Coder

### **Optional:**
- ⚠️ Stateflow (for state machines)
- ⚠️ AUTOSAR Blockset (for AUTOSAR integration)
- ⚠️ Vehicle Dynamics Blockset (for advanced vehicle models)

---

## 🎓 Learning Path

### **Beginner**
1. Run `Master_Demo.m` to see complete workflow
2. Review generated plots
3. Modify simple parameters (SOC.Initial, Battery.Capacity)
4. Re-run simulation

### **Intermediate**
1. Open BMS_Model.slx in Simulink
2. Modify subsystems
3. Add new inputs/outputs
4. Run simulation from Simulink GUI

### **Advanced**
1. Create custom Simulink blocks
2. Implement new control algorithms
3. Configure Embedded Coder settings
4. Generate and integrate production code

---

## 📞 Support

### **Documentation**
- Main Guide: `simulink/README.md`
- Tools Guide: `docs/DEVELOPMENT_TOOLS.md`
- Project Overview: `docs/project_overview.md`

### **MATLAB Help**
```matlab
help BMS_Initialize
help Simulate_BMS
doc slbuild
```

### **MathWorks Resources**
- Simulink Onramp: [mathworks.com/learn](https://www.mathworks.com/learn)
- Embedded Coder Docs: [mathworks.com/help/ecoder](https://www.mathworks.com/help/ecoder)

---

**Last Updated:** January 2026  
**Version:** 1.0
