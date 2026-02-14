%% Generate C Code from Simulink Models
% Direct build without complex configuration

clear;
clc;

fprintf('========================================\n');
fprintf('Generating C Code from Simulink Models\n');
fprintf('========================================\n\n');

% Load models
modelDir = 'c:\Workspace Embedded\simulink\models';

%% Build BMS Model
fprintf('Building BMS_Model...\n');
try
    open_system(fullfile(modelDir, 'BMS_Model.slx'));
    
    % Basic ERT configuration
    set_param('BMS_Model', 'SystemTargetFile', 'ert.tlc');
    set_param('BMS_Model', 'TargetLang', 'C');
    set_param('BMS_Model', 'GenerateReport', 'on');
    set_param('BMS_Model', 'SolverType', 'Fixed-step');
    set_param('BMS_Model', 'Solver', 'ode3');  % Bogacki-Shampine for continuous states
    set_param('BMS_Model', 'FixedStep', '0.1');
    
    % Build
    slbuild('BMS_Model');
    fprintf('✓ BMS_Model C code generated!\n\n');
catch ME
    fprintf('✗ Error: %s\n\n', ME.message);
end

%% Build Safety Model
fprintf('Building Safety_Model...\n');
try
    open_system(fullfile(modelDir, 'Safety_Model.slx'));
    
    % Basic ERT configuration
    set_param('Safety_Model', 'SystemTargetFile', 'ert.tlc');
    set_param('Safety_Model', 'TargetLang', 'C');
    set_param('Safety_Model', 'GenerateReport', 'on');
    
    % Build
    slbuild('Safety_Model');
    fprintf('✓ Safety_Model C code generated!\n\n');
catch ME
    fprintf('✗ Error: %s\n\n', ME.message);
end

%% Summary
fprintf('========================================\n');
fprintf('C Code Generation Complete!\n');
fprintf('========================================\n\n');

fprintf('Generated files in:\n');
fprintf('  %s\\BMS_Model_ert_rtw\\\n', modelDir);
fprintf('  %s\\Safety_Model_ert_rtw\\\n\n', modelDir);
