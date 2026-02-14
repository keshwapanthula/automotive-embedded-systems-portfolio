%% Create Basic Safety Simulink Model
% This script creates a simple, functional Safety model

clear all;
close all;
clc;

fprintf('╔════════════════════════════════════════════════╗\n');
fprintf('║   Creating Safety Simulink Model              ║\n');
fprintf('╚════════════════════════════════════════════════╝\n\n');

% Initialize parameters
fprintf('Loading Safety parameters...\n');
run('Safety_Initialize.m');

% Model name
modelName = 'Safety_Model';
scriptDir = fileparts(mfilename('fullpath'));
modelPath = fullfile(scriptDir, '..', 'models', modelName);

% Check if model already exists
if exist([modelPath '.slx'], 'file')
    fprintf('⚠ Model already exists: %s.slx\n', modelPath);
    response = input('Overwrite? (y/n): ', 's');
    if ~strcmpi(response, 'y')
        fprintf('Canceled. Model not modified.\n');
        return;
    end
    close_system(modelName, 0);
    delete([modelPath '.slx']);
end

fprintf('Creating new Simulink model...\n');

% Create new model
new_system(modelName);
open_system(modelName);

% Configure model settings
set_param(modelName, 'SolverType', 'Fixed-step');
set_param(modelName, 'Solver', 'FixedStepDiscrete');
set_param(modelName, 'FixedStep', '0.001');  % 1ms for safety
set_param(modelName, 'StopTime', '10');
set_param(modelName, 'SaveFormat', 'Dataset');

fprintf('Adding model components...\n');

% Add acceleration input (crash detection)
add_block('simulink/Sources/Step', [modelName '/Crash_Event'], 'Position', [50, 50, 80, 80]);
set_param([modelName '/Crash_Event'], 'Time', '2', 'After', '30', 'SampleTime', '0.001');  % 30g at t=2s, discrete

% Add crash threshold comparison (use numeric value directly)
add_block('simulink/Logic and Bit Operations/Compare To Constant', [modelName '/Crash_Detect'], 'Position', [150, 50, 180, 80]);
set_param([modelName '/Crash_Detect'], 'const', '8', 'relop', '>=');  % 8g threshold

% Add airbag deployment logic
add_block('simulink/Logic and Bit Operations/Logical Operator', [modelName '/Deploy_Airbag'], 'Position', [250, 50, 280, 80]);
set_param([modelName '/Deploy_Airbag'], 'Operator', 'AND');

% Add ABS wheel speed input
add_block('simulink/Sources/Constant', [modelName '/Wheel_Speed'], 'Position', [50, 150, 100, 180]);
set_param([modelName '/Wheel_Speed'], 'Value', '100');  % km/h

% Add ABS slip calculation
add_block('simulink/Math Operations/Gain', [modelName '/Slip_Calc'], 'Position', [150, 150, 180, 180]);
set_param([modelName '/Slip_Calc'], 'Gain', '0.2');  % 20% slip

% Add displays
add_block('simulink/Sinks/Display', [modelName '/Crash_Status'], 'Position', [350, 50, 400, 80]);
add_block('simulink/Sinks/Display', [modelName '/ABS_Status'], 'Position', [350, 150, 400, 180]);

% Add scopes
add_block('simulink/Sinks/Scope', [modelName '/Crash_Scope'], 'Position', [350, 100, 380, 130]);
add_block('simulink/Sinks/Scope', [modelName '/ABS_Scope'], 'Position', [350, 200, 380, 230]);

% Connect crash detection
add_line(modelName, 'Crash_Event/1', 'Crash_Detect/1');
add_line(modelName, 'Crash_Detect/1', 'Deploy_Airbag/1');
add_line(modelName, 'Deploy_Airbag/1', 'Crash_Status/1');
add_line(modelName, 'Deploy_Airbag/1', 'Crash_Scope/1');

% Connect ABS
add_line(modelName, 'Wheel_Speed/1', 'Slip_Calc/1');
add_line(modelName, 'Slip_Calc/1', 'ABS_Status/1');
add_line(modelName, 'Slip_Calc/1', 'ABS_Scope/1');

fprintf('Arranging layout...\n');
Simulink.BlockDiagram.arrangeSystem(modelName);

% Save model
fprintf('Saving model to: %s.slx\n', modelPath);
save_system(modelName, modelPath);

fprintf('\n✓ Safety Model created successfully!\n');
fprintf('Model saved to: %s.slx\n', modelPath);

% Display model
fprintf('Opening model for viewing...\n');
open_system(modelPath);

fprintf('╔════════════════════════════════════════════════╗\n');
fprintf('║   Model Creation Complete!                     ║\n');
fprintf('╚════════════════════════════════════════════════╝\n\n');
