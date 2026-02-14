%% Active-Passive Safety System - Initialization Script
% This script initializes all parameters for the Safety Simulink model
% File: Safety_Initialize.m
% Purpose: Configure safety thresholds, sensor parameters, and control settings

clear all;
clc;

fprintf('========================================\n');
fprintf('Safety System Model Initialization\n');
fprintf('========================================\n');

%% Vehicle Parameters
Vehicle.Mass = 2000;                    % Vehicle mass [kg]
Vehicle.Wheelbase = 2.85;               % Wheelbase [m]
Vehicle.TrackWidth = 1.60;              % Track width [m]
Vehicle.CG_Height = 0.55;               % Center of gravity height [m]
Vehicle.TireRadius = 0.33;              % Tire radius [m]
Vehicle.MaxSpeed = 200;                 % Maximum speed [km/h]

fprintf('Vehicle: %.0f kg, %.2f m wheelbase\n', Vehicle.Mass, Vehicle.Wheelbase);

%% ABS (Anti-lock Braking System) Parameters
ABS.Enable = true;
ABS.SlipThreshold = 0.20;               % Wheel slip threshold (20%)
ABS.CycleFrequency = 10;                % ABS cycle frequency [Hz]
ABS.PressureReleaseRate = 50;           % Brake pressure release [bar/s]
ABS.PressureIncreaseRate = 30;          % Brake pressure increase [bar/s]
ABS.MinVehicleSpeed = 5;                % Minimum speed for ABS [km/h]
ABS.MaxBrakePressure = 120;             % Maximum brake pressure [bar]

%% ESC (Electronic Stability Control) Parameters
ESC.Enable = true;
ESC.YawRateThreshold = 0.15;            % Yaw rate error threshold [rad/s]
ESC.LateralAccelThreshold = 0.5;        % Lateral acceleration [g]
ESC.UnderSteerGain = 0.8;               % Understeer control gain
ESC.OverSteerGain = 1.2;                % Oversteer control gain
ESC.BrakeForceMax = 8000;               % Maximum brake force [N]
ESC.ResponseTime = 0.015;               % Response time [s] (15ms target)

%% TCS (Traction Control System) Parameters
TCS.Enable = true;
TCS.SlipThreshold = 0.15;               % Wheel slip threshold (15%)
TCS.TorqueReductionRate = 50;           % Torque reduction rate [Nm/s]
TCS.TorqueRecoveryRate = 30;            % Torque recovery rate [Nm/s]
TCS.MinSpeed = 10;                      % Minimum speed for TCS [km/h]
TCS.MaxTorqueReduction = 80;            % Maximum torque reduction [%]

%% Forward Collision Warning (FCW) Parameters
FCW.Enable = true;
FCW.TimeToCollision_Warning = 2.5;      % TTC for warning [s]
FCW.TimeToCollision_Critical = 1.5;     % TTC for critical warning [s]
FCW.MinDetectionRange = 2;              % Minimum detection range [m]
FCW.MaxDetectionRange = 150;            % Maximum detection range [m]
FCW.RelativeSpeedThreshold = 10;        % Relative speed threshold [km/h]

%% Automatic Emergency Braking (AEB) Parameters
AEB.Enable = true;
AEB.TimeToCollision = 1.0;              % TTC for AEB activation [s]
AEB.MaxDeceleration = 10;               % Maximum deceleration [m/s²]
AEB.MinActivationSpeed = 10;            % Minimum speed for AEB [km/h]
AEB.MaxActivationSpeed = 80;            % Maximum speed for AEB [km/h]
AEB.BrakeRampRate = 50;                 % Brake ramp rate [m/s³]

%% Crash Detection Parameters
Crash.AccelThreshold = 8.0;             % Crash detection threshold [g]
Crash.DetectionTime = 0.015;            % Detection response time [s] (15ms)
Crash.ConfirmationTime = 0.005;         % Confirmation time window [s]
Crash.PostCrashDuration = 10;           % Post-crash management duration [s]

% Crash severity levels
Crash.Severity_Minor = 8;               % Minor crash threshold [g]
Crash.Severity_Moderate = 15;           % Moderate crash threshold [g]
Crash.Severity_Serious = 25;            % Serious crash threshold [g]
Crash.Severity_Severe = 40;             % Severe crash threshold [g]

% Crash type detection
Crash.Frontal_LongAccel = -8.0;         % Frontal crash threshold [g]
Crash.Side_LatAccel = 8.0;              % Side crash threshold [g]
Crash.Rear_LongAccel = 8.0;             % Rear crash threshold [g]
Crash.Rollover_RollRate = 90;           % Rollover rate threshold [deg/s]

fprintf('Crash Detection: %.1f g threshold, %.1f ms response\n', ...
    Crash.AccelThreshold, Crash.DetectionTime * 1000);

%% Airbag Deployment Parameters
Airbag.Driver_Threshold = 12;           % Driver airbag threshold [g]
Airbag.Passenger_Threshold = 12;        % Passenger airbag threshold [g]
Airbag.Side_Threshold = 10;             % Side airbag threshold [g]
Airbag.Curtain_Threshold = 8;           % Curtain airbag threshold [g]
Airbag.Knee_Threshold = 15;             % Knee airbag threshold [g]

Airbag.DeploymentTime = 0.025;          % Airbag deployment time [s] (25ms)
Airbag.Stage1_Delay = 0;                % Stage 1 delay [s]
Airbag.Stage2_Delay = 0.015;            % Stage 2 delay [s]

% Airbag suppression (passenger weight detection)
Airbag.PassengerWeightThreshold = 30;   % Min weight for airbag [kg]

%% Seatbelt Pretensioner Parameters
Seatbelt.ActivationThreshold = 8;       % Activation threshold [g]
Seatbelt.TensionForce = 500;            % Pretension force [N]
Seatbelt.ActivationTime = 0.010;        % Activation time [s] (10ms)
Seatbelt.RetractDistance = 0.15;        % Retraction distance [m]

%% Sensor Parameters
% Accelerometer (3-axis)
Sensor.Accel.Range = [-50, 50];         % Measurement range [g]
Sensor.Accel.Resolution = 0.01;         % Resolution [g]
Sensor.Accel.SampleRate = 1000;         % Sample rate [Hz]
Sensor.Accel.Noise = 0.05;              % Noise std dev [g]

% Gyroscope (3-axis)
Sensor.Gyro.Range = [-500, 500];        % Measurement range [deg/s]
Sensor.Gyro.Resolution = 0.1;           % Resolution [deg/s]
Sensor.Gyro.SampleRate = 1000;          % Sample rate [Hz]
Sensor.Gyro.Noise = 0.5;                % Noise std dev [deg/s]

% Wheel Speed Sensors
Sensor.WheelSpeed.Resolution = 0.1;     % Resolution [km/h]
Sensor.WheelSpeed.SampleRate = 100;     % Sample rate [Hz]
Sensor.WheelSpeed.MaxSpeed = 300;       % Maximum speed [km/h]

% Radar (Forward collision)
Sensor.Radar.Range = 150;               % Maximum range [m]
Sensor.Radar.FOV = 30;                  % Field of view [degrees]
Sensor.Radar.Accuracy = 0.1;            % Range accuracy [m]
Sensor.Radar.SampleRate = 50;           % Sample rate [Hz]

%% Safety Standards Compliance
Standards.ISO26262_ASIL = 'D';          % ASIL-D (highest)
Standards.FMVSS_208 = true;             % Occupant crash protection
Standards.FMVSS_214 = true;             % Side impact protection
Standards.FMVSS_126 = true;             % ESC requirements
Standards.EuroNCAP = 5;                 % 5-star rating

%% CAN Communication
CAN.BaudRate = 500000;                  % 500 kbps
CAN.TxPeriod_Active = 0.01;            % Active safety TX period [s] (10ms)
CAN.TxPeriod_Status = 0.1;             % Status message period [s]

% CAN Message IDs (from PduR configuration)
CAN.ID_Safety_ABS = hex2dec('300');           % 0x300
CAN.ID_Safety_ESC = hex2dec('301');           % 0x301
CAN.ID_Safety_TCS = hex2dec('302');           % 0x302
CAN.ID_Safety_CrashData = hex2dec('303');     % 0x303
CAN.ID_Safety_Airbag = hex2dec('304');        % 0x304

%% Control Algorithm Parameters
Control.PID_ABS.Kp = 2.5;
Control.PID_ABS.Ki = 0.5;
Control.PID_ABS.Kd = 0.1;

Control.PID_ESC.Kp = 3.0;
Control.PID_ESC.Ki = 0.8;
Control.PID_ESC.Kd = 0.2;

Control.PID_TCS.Kp = 2.0;
Control.PID_TCS.Ki = 0.4;
Control.PID_TCS.Kd = 0.05;

%% Simulation Parameters
Sim.StopTime = 100;                     % Simulation duration [s]
Sim.SolverType = 'FixedStepDiscrete';   % Fixed-step solver
Sim.FixedStep = 0.001;                  % 1 ms (1000 Hz)
Sim.SaveFormat = 'Dataset';             % Save format

%% Test Scenarios
% Scenario 1: Emergency braking (ABS test)
Scenario.EmergencyBrake.InitialSpeed = 100;     % [km/h]
Scenario.EmergencyBrake.BrakeTime = 2.0;        % [s]
Scenario.EmergencyBrake.BrakePressure = 100;    % [bar]
Scenario.EmergencyBrake.RoadFriction = 0.8;     % Dry road

% Scenario 2: ESC intervention (oversteer)
Scenario.ESC_Test.InitialSpeed = 80;            % [km/h]
Scenario.ESC_Test.SteeringAngle = 45;           % [degrees]
Scenario.ESC_Test.RoadFriction = 0.6;           % Wet road

% Scenario 3: Frontal crash
Scenario.FrontalCrash.ImpactSpeed = 50;         % [km/h]
Scenario.FrontalCrash.ImpactAngle = 0;          % [degrees]
Scenario.FrontalCrash.DecelPeak = 40;           % [g]
Scenario.FrontalCrash.Duration = 0.120;         % [s]

% Scenario 4: Side impact
Scenario.SideImpact.ImpactSpeed = 60;           % [km/h]
Scenario.SideImpact.ImpactAngle = 90;           % [degrees]
Scenario.SideImpact.LatAccelPeak = 30;          % [g]
Scenario.SideImpact.Duration = 0.080;           % [s]

% Scenario 5: Rollover
Scenario.Rollover.InitialSpeed = 70;            % [km/h]
Scenario.Rollover.RollAngle = 45;               % [degrees]
Scenario.Rollover.RollRate = 120;               % [deg/s]

%% Code Generation Settings
CodeGen.TargetLang = 'C';
CodeGen.Optimization = 'Speed';
CodeGen.MISRA_C = true;
CodeGen.ASIL_D = true;                  % ASIL-D code gen
CodeGen.TargetHW = 'AURIX_TC375';
CodeGen.RealTime = true;

%% Display Summary
fprintf('\n========================================\n');
fprintf('Configuration Summary:\n');
fprintf('========================================\n');
fprintf('Safety Level:        ASIL-%s\n', Standards.ISO26262_ASIL);
fprintf('ABS Enabled:         %s\n', mat2str(ABS.Enable));
fprintf('ESC Enabled:         %s\n', mat2str(ESC.Enable));
fprintf('TCS Enabled:         %s\n', mat2str(TCS.Enable));
fprintf('AEB Enabled:         %s\n', mat2str(AEB.Enable));
fprintf('Crash Threshold:     %.1f g\n', Crash.AccelThreshold);
fprintf('Response Time:       %.1f ms\n', Crash.DetectionTime * 1000);
fprintf('Sample Time:         %.1f ms (%.0f Hz)\n', Sim.FixedStep * 1000, 1/Sim.FixedStep);
fprintf('========================================\n\n');

fprintf('✓ Safety system parameters initialized!\n');
fprintf('Ready to run Simulink model: Safety_Model.slx\n\n');
