%% Configure Code Generation for All Models
% Simple wrapper to configure both BMS and Safety models

clear;
clc;

fprintf('╔════════════════════════════════════════════════╗\n');
fprintf('║   Configuring Code Generation for All Models  ║\n');
fprintf('╚════════════════════════════════════════════════╝\n\n');

%% Initialize parameters
fprintf('Initializing parameters...\n');
cd('..\scripts');
run('BMS_Initialize.m');
run('Safety_Initialize.m');
cd('..\config');
fprintf('\n');

%% Configure BMS Model
fprintf('Configuring BMS_Model...\n');
fprintf('─────────────────────────────────────────────────\n');
try
    CodeGen_Config('BMS_Model');
    fprintf('✓ BMS_Model configuration complete\n\n');
catch ME
    fprintf('⚠ BMS_Model configuration failed: %s\n\n', ME.message);
end

%% Configure Safety Model
fprintf('Configuring Safety_Model...\n');
fprintf('─────────────────────────────────────────────────\n');
try
    CodeGen_Config('Safety_Model');
    fprintf('✓ Safety_Model configuration complete\n\n');
catch ME
    fprintf('⚠ Safety_Model configuration failed: %s\n\n', ME.message);
end

%% Summary
fprintf('╔════════════════════════════════════════════════╗\n');
fprintf('║   Code Generation Configuration Complete      ║\n');
fprintf('╚════════════════════════════════════════════════╝\n\n');

fprintf('Both models are now configured for:\n');
fprintf('  - Target: C code (Embedded Coder)\n');
fprintf('  - Optimization: Speed\n');
fprintf('  - MISRA-C compliance\n');
fprintf('  - Single precision floating point\n');
fprintf('  - Requirements traceability enabled\n\n');

fprintf('To generate code:\n');
fprintf('  1. Open model: open_system(''../models/BMS_Model.slx'')\n');
fprintf('  2. Press Ctrl+B or: slbuild(''BMS_Model'')\n\n');
