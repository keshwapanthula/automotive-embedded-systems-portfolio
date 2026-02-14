%% Battery Management System - Initialization Script
% This script initializes all parameters for the BMS Simulink model
% File: BMS_Initialize.m
% Purpose: Configure battery parameters, Kalman filter, and simulation settings

clear all;
clc;

fprintf('========================================\n');
fprintf('BMS Model Initialization\n');
fprintf('========================================\n');

%% Battery Pack Configuration
Battery.NumCells = 96;                  % Number of cells in series
Battery.NominalVoltage = 3.7;           % Nominal cell voltage [V]
Battery.PackVoltage = Battery.NumCells * Battery.NominalVoltage;  % 355.2V
Battery.Capacity = 75;                  % Battery capacity [Ah]
Battery.Energy = Battery.PackVoltage * Battery.Capacity / 1000;   % 26.6 kWh
Battery.InternalResistance = 0.05;      % Internal resistance [Ohm]
Battery.ThermalMass = 15000;            % Thermal mass [J/K]
Battery.AmbientTemp = 25;               % Ambient temperature [°C]

fprintf('Battery Pack: %d cells, %.1f V, %.1f Ah (%.1f kWh)\n', ...
    Battery.NumCells, Battery.PackVoltage, Battery.Capacity, Battery.Energy);

%% State of Charge (SOC) Parameters
SOC.Initial = 80;                       % Initial SOC [%]
SOC.Min = 10;                          % Minimum allowed SOC [%]
SOC.Max = 95;                          % Maximum allowed SOC [%]
SOC.Warning = 20;                      % Low SOC warning threshold [%]
SOC.Critical = 15;                     % Critical SOC threshold [%]

%% State of Health (SOH) Parameters
SOH.Initial = 100;                      % Initial SOH [%]
SOH.DegradationRate = 0.001;           % Degradation per cycle [%]
SOH.TempFactor = 0.002;                % Temperature impact factor
SOH.MinAcceptable = 80;                % Minimum acceptable SOH [%]

%% Extended Kalman Filter Parameters
KF.Q = [1e-5, 0; 0, 1e-7];             % Process noise covariance
KF.R = 1e-3;                           % Measurement noise covariance
KF.P = [0.01, 0; 0, 0.01];             % Initial error covariance
KF.x = [SOC.Initial/100; 0];           % Initial state [SOC; bias]
KF.Ts = 0.1;                           % Sample time [s]

fprintf('Kalman Filter initialized: SOC=%.1f%%, Ts=%.1f s\n', ...
    SOC.Initial, KF.Ts);

%% Temperature Management
Temp.Min = 5;                          % Minimum operating temp [°C]
Temp.Max = 45;                         % Maximum operating temp [°C]
Temp.Optimal = 25;                     % Optimal temperature [°C]
Temp.Critical = 55;                    % Critical temperature [°C]
Temp.CoolingOn = 35;                   % Cooling activation temp [°C]
Temp.CoolingOff = 30;                  % Cooling deactivation temp [°C]
Temp.HeatingOn = 10;                   % Heating activation temp [°C]
Temp.HeatingOff = 15;                  % Heating deactivation temp [°C]

%% Cell Balancing Parameters
Balance.Threshold = 0.05;              % Voltage difference threshold [V]
Balance.Current = 0.1;                 % Balancing current [A]
Balance.MinSOC = 20;                   % Minimum SOC for balancing [%]
Balance.DutyCycle = 0.5;               % PWM duty cycle for balancing

%% Power Limiting Parameters
Power.MaxDischarge = 150;              % Maximum discharge power [kW]
Power.MaxCharge = 100;                 % Maximum charge power [kW]
Power.MaxCurrent = 400;                % Maximum current [A]
Power.DerateFactor_Temp = 0.8;         % Temp derating factor
Power.DerateFactor_SOC = 0.7;          % Low SOC derating factor

%% Safety Thresholds
Safety.OverVoltage = 4.2;              % Cell overvoltage limit [V]
Safety.UnderVoltage = 2.5;             % Cell undervoltage limit [V]
Safety.OverCurrent = 450;              % Overcurrent limit [A]
Safety.OverTemp = 60;                  % Overtemperature limit [°C]
Safety.ShortCircuit = 1000;            % Short circuit current [A]

%% CAN Communication Parameters
CAN.BaudRate = 500000;                 % 500 kbps
CAN.TxPeriod_Status = 0.1;            % Status message period [s]
CAN.TxPeriod_Data = 0.5;              % Data message period [s]
CAN.RxTimeout = 1.0;                   % Receive timeout [s]

% CAN Message IDs (from PduR configuration)
CAN.ID_BMS_Status = hex2dec('100');         % 0x100
CAN.ID_BMS_CellVoltages = hex2dec('101');   % 0x101
CAN.ID_BMS_Temperatures = hex2dec('102');   % 0x102
CAN.ID_BMS_Balancing = hex2dec('103');      % 0x103
CAN.ID_BMS_PowerLimits = hex2dec('104');    % 0x104

%% Simulation Parameters
Sim.StopTime = 1000;                   % Simulation duration [s]
Sim.SolverType = 'FixedStepDiscrete';  % Fixed-step for code generation
Sim.FixedStep = 0.01;                  % 10 ms fixed step
Sim.SaveFormat = 'Dataset';            % Save format for results

%% Fault Injection (for testing)
Fault.Enable = false;                  % Enable fault injection
Fault.Type = 'OverTemp';               % 'OverTemp', 'OverVolt', 'OverCurrent'
Fault.StartTime = 500;                 % Fault injection time [s]
Fault.Duration = 100;                  % Fault duration [s]

%% Drive Cycle Profile
% WLTP-like drive cycle for BMS testing
DriveCycle.Time = 0:1:1800;            % Time vector [s]
DriveCycle.Power = zeros(size(DriveCycle.Time));

% Create realistic power demand profile
for i = 1:length(DriveCycle.Time)
    t = DriveCycle.Time(i);
    if t < 300
        % Urban driving - low power
        DriveCycle.Power(i) = 20 + 10*sin(2*pi*t/60);
    elseif t < 900
        % Suburban - medium power
        DriveCycle.Power(i) = 50 + 20*sin(2*pi*t/120);
    elseif t < 1500
        % Highway - high power
        DriveCycle.Power(i) = 80 + 30*sin(2*pi*t/180);
    else
        % Deceleration/regen
        DriveCycle.Power(i) = -30 + 10*sin(2*pi*t/90);
    end
end

%% Lookup Tables
% OCV (Open Circuit Voltage) vs SOC
LUT.SOC_Vec = 0:10:100;                % SOC breakpoints [%]
LUT.OCV_Vec = [3.0, 3.3, 3.5, 3.6, 3.65, 3.7, 3.75, 3.85, 4.0, 4.1, 4.2];  % [V]

% Internal resistance vs Temperature
LUT.Temp_Vec = [-20, -10, 0, 10, 20, 25, 30, 40, 50, 60];  % [°C]
LUT.Resistance_Vec = [0.15, 0.12, 0.09, 0.07, 0.055, 0.05, 0.048, 0.045, 0.043, 0.042];  % [Ohm]

% Discharge power limit vs SOC
LUT.PowerLimit_SOC = [0, 20, 40, 60, 80, 100];  % SOC [%]
LUT.PowerLimit_Discharge = [50, 80, 120, 150, 150, 140];  % [kW]

% Charge power limit vs Temperature
LUT.PowerLimit_Temp = [-20, 0, 10, 20, 25, 30, 40, 50];  % [°C]
LUT.PowerLimit_Charge = [10, 40, 60, 80, 100, 100, 90, 70];  % [kW]

%% Code Generation Settings
CodeGen.TargetLang = 'C';              % Target language
CodeGen.Optimization = 'Speed';        % Optimize for speed
CodeGen.EnableInlining = true;         % Enable function inlining
CodeGen.MISRA_C = true;                % MISRA-C compliance
CodeGen.TargetHW = 'AURIX_TC375';      % Target hardware
CodeGen.FloatType = 'single';          % Use float instead of double

%% Display Summary
fprintf('\n========================================\n');
fprintf('Configuration Summary:\n');
fprintf('========================================\n');
fprintf('Pack Voltage:        %.1f V\n', Battery.PackVoltage);
fprintf('Capacity:            %.1f Ah (%.1f kWh)\n', Battery.Capacity, Battery.Energy);
fprintf('Initial SOC:         %.1f %%\n', SOC.Initial);
fprintf('Max Discharge Power: %.1f kW\n', Power.MaxDischarge);
fprintf('Max Charge Power:    %.1f kW\n', Power.MaxCharge);
fprintf('Sample Time:         %.1f ms\n', KF.Ts * 1000);
fprintf('Simulation Time:     %.1f s\n', Sim.StopTime);
fprintf('========================================\n\n');

fprintf('✓ BMS parameters initialized successfully!\n');
fprintf('Ready to run Simulink model: BMS_Model.slx\n\n');
