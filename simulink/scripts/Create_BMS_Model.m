%% Create Basic BMS Simulink Model
% This script creates a simple, functional BMS model
% Run this FIRST before running simulations

clear all;
close all;
clc;

fprintf('╔════════════════════════════════════════════════╗\n');
fprintf('║   Creating BMS Simulink Model                  ║\n');
fprintf('╚════════════════════════════════════════════════╝\n\n');

% Initialize parameters first
fprintf('Loading BMS parameters...\n');
run('BMS_Initialize.m');

% Model name
modelName = 'BMS_Model';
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
set_param(modelName, 'FixedStep', '0.01');
set_param(modelName, 'StopTime', '1000');
set_param(modelName, 'SaveFormat', 'Dataset');

fprintf('Adding model components...\n');

% Add main blocks
add_block('simulink/Sources/Constant', [modelName '/SOC_Initial']);
set_param([modelName '/SOC_Initial'], 'Value', '80', 'Position', [50, 50, 100, 80]);

add_block('simulink/Sources/Constant', [modelName '/Current'], 'Position', [50, 150, 100, 180]);
set_param([modelName '/Current'], 'Value', '50');

add_block('simulink/Discrete/Discrete-Time Integrator', [modelName '/SOC_Integrator'], 'Position', [200, 140, 230, 170]);

add_block('simulink/Math Operations/Gain', [modelName '/Current_to_SOC'], 'Position', [150, 145, 180, 175]);
set_param([modelName '/Current_to_SOC'], 'Gain', '-3.7037e-6');

add_block('simulink/Sinks/Scope', [modelName '/SOC_Scope'], 'Position', [350, 140, 380, 170]);

add_block('simulink/Sinks/To Workspace', [modelName '/SOC_Out'], 'Position', [350, 200, 400, 230]);
set_param([modelName '/SOC_Out'], 'VariableName', 'SOC_sim', 'SaveFormat', 'Array');

% Connect blocks
add_line(modelName, 'Current/1', 'Current_to_SOC/1');
add_line(modelName, 'Current_to_SOC/1', 'SOC_Integrator/1');
add_line(modelName, 'SOC_Integrator/1', 'SOC_Scope/1');
add_line(modelName, 'SOC_Integrator/1', 'SOC_Out/1');

% Set integrator initial condition
set_param([modelName '/SOC_Integrator'], 'InitialCondition', '0.80');

fprintf('Arranging layout...\n');
Simulink.BlockDiagram.arrangeSystem(modelName);

% Save model
fprintf('Saving model to: %s.slx\n', modelPath);
save_system(modelName, modelPath);

fprintf('\n✓ BMS Model created successfully!\n');
fprintf('Model saved to: %s.slx\n', modelPath);
fprintf('\nTo run the model:\n');
fprintf('  1. open_system(''%s'')\n', modelPath);
fprintf('  2. sim(''%s'')\n\n', modelPath);

% Display model
fprintf('Opening model for viewing...\n');
open_system(modelPath);

fprintf('╔════════════════════════════════════════════════╗\n');
fprintf('║   Model Creation Complete!                     ║\n');
fprintf('╚════════════════════════════════════════════════╝\n\n');
