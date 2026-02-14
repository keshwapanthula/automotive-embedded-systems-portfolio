%% Initialize All Parameters
% Run this script to load all BMS and Safety parameters
% Use before opening Simulink models manually

clear all;
clc;

fprintf('╔════════════════════════════════════════════════╗\n');
fprintf('║   Initializing All Simulink Parameters        ║\n');
fprintf('╚════════════════════════════════════════════════╝\n\n');

%% Initialize BMS Parameters
fprintf('Loading BMS parameters...\n');
run('BMS_Initialize.m');
fprintf('\n');

%% Initialize Safety Parameters
fprintf('Loading Safety parameters...\n');
run('Safety_Initialize.m');
fprintf('\n');

%% Summary
fprintf('╔════════════════════════════════════════════════╗\n');
fprintf('║   ✓ All Parameters Loaded Successfully        ║\n');
fprintf('╚════════════════════════════════════════════════╝\n\n');

fprintf('You can now:\n');
fprintf('  - Open BMS_Model.slx from ../models/\n');
fprintf('  - Open Safety_Model.slx from ../models/\n');
fprintf('  - Run simulations\n');
fprintf('  - Generate code\n\n');
