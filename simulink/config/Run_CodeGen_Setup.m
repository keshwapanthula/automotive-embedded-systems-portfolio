%% Run Code Generation Configuration
% Simple script to configure models - no function arguments needed

clear;
clc;

fprintf('╔════════════════════════════════════════════════╗\n');
fprintf('║   MATLAB/Simulink Code Generation Setup       ║\n');
fprintf('╚════════════════════════════════════════════════╝\n\n');

%% Initialize parameters first
fprintf('Step 1: Loading parameters...\n');
cd('..\scripts');
run('BMS_Initialize.m');
run('Safety_Initialize.m');
cd('..\config');
fprintf('✓ Parameters loaded\n\n');

%% Configure BMS Model
fprintf('Step 2: Configuring BMS_Model...\n');
fprintf('─────────────────────────────────────────────────\n');
try
    CodeGen_Config('BMS_Model');
catch ME
    fprintf('⚠ Error: %s\n\n', ME.message);
end

%% Configure Safety Model
fprintf('Step 3: Configuring Safety_Model...\n');
fprintf('─────────────────────────────────────────────────\n');
try
    CodeGen_Config('Safety_Model');
catch ME
    fprintf('⚠ Error: %s\n\n', ME.message);
end

%% Done
fprintf('╔════════════════════════════════════════════════╗\n');
fprintf('║   Configuration Complete!                      ║\n');
fprintf('╚════════════════════════════════════════════════╝\n\n');

fprintf('To build models:\n');
fprintf('  >> slbuild(''BMS_Model'')\n');
fprintf('  >> slbuild(''Safety_Model'')\n\n');
