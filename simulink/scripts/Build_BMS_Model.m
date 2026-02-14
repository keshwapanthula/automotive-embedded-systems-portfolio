%% Build BMS Simulink Model Programmatically
% This script creates the Battery Management System Simulink model
% File: Build_BMS_Model.m
% Purpose: Programmatically construct BMS_Model.slx

function Build_BMS_Model()

fprintf('========================================\n');
fprintf('Building BMS Simulink Model\n');
fprintf('========================================\n');

% Initialize parameters first
run('BMS_Initialize.m');

% Create new model
modelName = 'BMS_Model';
try
    close_system(modelName, 0);
catch
    % Model not open, continue
end

fprintf('Creating model: %s.slx\n', modelName);
new_system(modelName);
open_system(modelName);

%% Configure Model Settings
set_param(modelName, 'SolverType', 'Fixed-step');
set_param(modelName, 'FixedStep', '0.01');  % 10ms
set_param(modelName, 'StopTime', '1000');
set_param(modelName, 'SaveFormat', 'Dataset');

%% Add Battery Pack Subsystem
fprintf('Adding Battery Pack subsystem...\n');
add_block('simulink/Ports & Subsystems/Subsystem', [modelName '/BatteryPack']);

% Add battery dynamics inside subsystem
add_block('simulink/Sources/Constant', [modelName '/BatteryPack/InitialSOC']);
set_param([modelName '/BatteryPack/InitialSOC'], 'Value', 'SOC.Initial');

add_block('simulink/Math Operations/Gain', [modelName '/BatteryPack/VoltageGain']);
set_param([modelName '/BatteryPack/VoltageGain'], 'Gain', 'Battery.NominalVoltage * Battery.NumCells');

%% Add SOC Estimation (Kalman Filter) Subsystem
fprintf('Adding Kalman Filter SOC estimation...\n');
add_block('simulink/Ports & Subsystems/Subsystem', [modelName '/SOC_Estimation_KF']);

% Kalman filter blocks
add_block('simulink/Discrete/Discrete-Time Integrator', [modelName '/SOC_Estimation_KF/Integrator']);
set_param([modelName '/SOC_Estimation_KF/Integrator'], 'gainval', '1', 'InitialCondition', 'KF.x(1)');

add_block('simulink/Math Operations/Gain', [modelName '/SOC_Estimation_KF/CurrentToSOC']);
set_param([modelName '/SOC_Estimation_KF/CurrentToSOC'], 'Gain', '-1/(3600*Battery.Capacity)');

%% Add Thermal Management Subsystem
fprintf('Adding Thermal Management subsystem...\n');
add_block('simulink/Ports & Subsystems/Subsystem', [modelName '/ThermalManagement']);

% Temperature calculation
add_block('simulink/Continuous/Integrator', [modelName '/ThermalManagement/TempIntegrator']);
set_param([modelName '/ThermalManagement/TempIntegrator'], 'InitialCondition', 'Battery.AmbientTemp');

% Cooling control logic
add_block('simulink/Logic and Bit Operations/Compare To Constant', [modelName '/ThermalManagement/CoolingTrigger']);
set_param([modelName '/ThermalManagement/CoolingTrigger'], 'const', 'Temp.CoolingOn');

%% Add Power Limiting Subsystem
fprintf('Adding Power Limiting subsystem...\n');
add_block('simulink/Ports & Subsystems/Subsystem', [modelName '/PowerLimiting']);

% Discharge power limit
add_block('simulink/Lookup Tables/1-D Lookup Table', [modelName '/PowerLimiting/DischargeLimitSOC']);
set_param([modelName '/PowerLimiting/DischargeLimitSOC'], ...
    'BreakpointsForDimension1', 'LUT.PowerLimit_SOC', ...
    'Table', 'LUT.PowerLimit_Discharge');

% Charge power limit
add_block('simulink/Lookup Tables/1-D Lookup Table', [modelName '/PowerLimiting/ChargeLimitTemp']);
set_param([modelName '/PowerLimiting/ChargeLimitTemp'], ...
    'BreakpointsForDimension1', 'LUT.PowerLimit_Temp', ...
    'Table', 'LUT.PowerLimit_Charge');

%% Add Cell Balancing Subsystem
fprintf('Adding Cell Balancing subsystem...\n');
add_block('simulink/Ports & Subsystems/Subsystem', [modelName '/CellBalancing']);

% Balance decision logic
add_block('simulink/Logic and Bit Operations/Compare To Constant', [modelName '/CellBalancing/VoltageThreshold']);
set_param([modelName '/CellBalancing/VoltageThreshold'], 'const', 'Balance.Threshold');

%% Add Safety Monitor Subsystem
fprintf('Adding Safety Monitor subsystem...\n');
add_block('simulink/Ports & Subsystems/Subsystem', [modelName '/SafetyMonitor']);

% Overvoltage detection
add_block('simulink/Logic and Bit Operations/Compare To Constant', [modelName '/SafetyMonitor/OverVoltage']);
set_param([modelName '/SafetyMonitor/OverVoltage'], 'relop', '>', 'const', 'Safety.OverVoltage');

% Undervoltage detection
add_block('simulink/Logic and Bit Operations/Compare To Constant', [modelName '/SafetyMonitor/UnderVoltage']);
set_param([modelName '/SafetyMonitor/UnderVoltage'], 'relop', '<', 'const', 'Safety.UnderVoltage');

% Overcurrent detection
add_block('simulink/Logic and Bit Operations/Compare To Constant', [modelName '/SafetyMonitor/OverCurrent']);
set_param([modelName '/SafetyMonitor/OverCurrent'], 'relop', '>', 'const', 'Safety.OverCurrent');

% Overtemperature detection
add_block('simulink/Logic and Bit Operations/Compare To Constant', [modelName '/SafetyMonitor/OverTemp']);
set_param([modelName '/SafetyMonitor/OverTemp'], 'relop', '>', 'const', 'Safety.OverTemp');

%% Add CAN Communication Subsystem
fprintf('Adding CAN Communication subsystem...\n');
add_block('simulink/Ports & Subsystems/Subsystem', [modelName '/CAN_Communication']);

% CAN Transmit blocks
add_block('simulink/Sources/Pulse Generator', [modelName '/CAN_Communication/TxTrigger']);
set_param([modelName '/CAN_Communication/TxTrigger'], 'Period', 'CAN.TxPeriod_Status');

%% Add Input/Output Ports
fprintf('Adding model I/O ports...\n');

% Inputs
add_block('simulink/Sources/In1', [modelName '/Current_Demand']);
add_block('simulink/Sources/In1', [modelName '/Voltage_Measured']);
add_block('simulink/Sources/In1', [modelName '/Temperature_Ambient']);

% Outputs
add_block('simulink/Sinks/Out1', [modelName '/SOC_Output']);
add_block('simulink/Sinks/Out1', [modelName '/SOH_Output']);
add_block('simulink/Sinks/Out1', [modelName '/Power_Limit_Output']);
add_block('simulink/Sinks/Out1', [modelName '/Fault_Status']);

%% Add Scopes for Visualization
fprintf('Adding visualization scopes...\n');
add_block('simulink/Sinks/Scope', [modelName '/SOC_Scope']);
add_block('simulink/Sinks/Scope', [modelName '/Temperature_Scope']);
add_block('simulink/Sinks/Scope', [modelName '/Power_Scope']);

%% Arrange Blocks
fprintf('Arranging block layout...\n');
Simulink.BlockDiagram.arrangeSystem([modelName]);

%% Save Model
fprintf('Saving model...\n');
save_system(modelName);

fprintf('\n========================================\n');
fprintf('✓ BMS Model created successfully!\n');
fprintf('Model file: %s.slx\n', modelName);
fprintf('========================================\n\n');

fprintf('Next steps:\n');
fprintf('1. Open model: open_system(''%s'')\n', modelName);
fprintf('2. Connect subsystem signals\n');
fprintf('3. Run simulation: sim(''%s'')\n', modelName);
fprintf('4. Generate code: slbuild(''%s'')\n\n', modelName);

end
