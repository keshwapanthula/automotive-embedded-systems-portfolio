%% Build All Models - Generate C Code
% This script configures and builds both BMS and Safety models
% Generates production-ready C code for AURIX TC375

clear;
clc;

fprintf('========================================\n');
fprintf('Building Simulink Models for C Code Gen\n');
fprintf('========================================\n\n');

% Navigate to models directory
modelDir = fullfile(pwd, '..', 'models');
cd(modelDir);

%% Load Parameters
fprintf('Loading parameters...\n');
run('../scripts/BMS_Initialize.m');
run('../scripts/Safety_Initialize.m');

%% Configure Code Generation
fprintf('\n--- Configuring BMS Model ---\n');
try
    run('CodeGen_Config.m');
    CodeGen_Config('BMS_Model');
catch ME
    fprintf('⚠ BMS Config: %s\n', ME.message);
end

fprintf('\n--- Configuring Safety Model ---\n');
try
    CodeGen_Config('Safety_Model');
catch ME
    fprintf('⚠ Safety Config: %s\n', ME.message);
end

%% Build Models
fprintf('\n========================================\n');
fprintf('Building Models (Generating C Code)\n');
fprintf('========================================\n\n');

% Build BMS Model
fprintf('--- Building BMS_Model ---\n');
try
    slbuild('BMS_Model');
    fprintf('✓ BMS_Model build complete!\n\n');
catch ME
    fprintf('✗ BMS_Model build failed:\n%s\n\n', ME.message);
end

% Build Safety Model
fprintf('--- Building Safety_Model ---\n');
try
    slbuild('Safety_Model');
    fprintf('✓ Safety_Model build complete!\n\n');
catch ME
    fprintf('✗ Safety_Model build failed:\n%s\n\n', ME.message);
end

%% Summary
fprintf('========================================\n');
fprintf('Build Complete!\n');
fprintf('========================================\n\n');

fprintf('Generated C code locations:\n');
fprintf('  BMS:    %s\n', fullfile(pwd, 'BMS_Model_ert_rtw'));
fprintf('  Safety: %s\n', fullfile(pwd, 'Safety_Model_ert_rtw'));
fprintf('\nKey files generated:\n');
fprintf('  - BMS_Model.c/h\n');
fprintf('  - Safety_Model.c/h\n');
fprintf('  - ert_main.c (example main)\n');
fprintf('  - HTML code generation reports\n\n');

fprintf('To view code generation report:\n');
fprintf('  Open: BMS_Model_ert_rtw/html/BMS_Model_codegen_rpt.html\n\n');
