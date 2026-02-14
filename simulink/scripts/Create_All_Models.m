%% Create All Simulink Models
% Master script to create both BMS and Safety models

clear all;
close all;
clc;

fprintf('╔════════════════════════════════════════════════════╗\n');
fprintf('║   Creating All Simulink Models                     ║\n');
fprintf('╚════════════════════════════════════════════════════╝\n\n');

% Ensure models directory exists
modelsDir = fullfile('..', 'models');
if ~exist(modelsDir, 'dir')
    mkdir(modelsDir);
    fprintf('✓ Created models directory: %s\n\n', modelsDir);
end

%% Create BMS Model
fprintf('Step 1: Creating BMS Model\n');
fprintf('─────────────────────────────────────────────\n');
try
    Create_BMS_Model;
    fprintf('✓ BMS Model created\n\n');
catch ME
    fprintf('❌ Error creating BMS Model: %s\n\n', ME.message);
end

%% Create Safety Model
fprintf('Step 2: Creating Safety Model\n');
fprintf('─────────────────────────────────────────────\n');
try
    Create_Safety_Model;
    fprintf('✓ Safety Model created\n\n');
catch ME
    fprintf('❌ Error creating Safety Model: %s\n\n', ME.message);
end

%% Summary
fprintf('╔════════════════════════════════════════════════════╗\n');
fprintf('║   Model Creation Summary                           ║\n');
fprintf('╚════════════════════════════════════════════════════╝\n\n');

% Check which models were created
bmsExists = exist(fullfile(modelsDir, 'BMS_Model.slx'), 'file');
safetyExists = exist(fullfile(modelsDir, 'Safety_Model.slx'), 'file');

fprintf('Created Models:\n');
if bmsExists
    fprintf('  ✓ BMS_Model.slx\n');
else
    fprintf('  ❌ BMS_Model.slx (failed)\n');
end

if safetyExists
    fprintf('  ✓ Safety_Model.slx\n');
else
    fprintf('  ❌ Safety_Model.slx (failed)\n');
end

fprintf('\nNext Steps:\n');
fprintf('  1. Review models in Simulink GUI\n');
fprintf('  2. Run simulations: Simulate_BMS\n');
fprintf('  3. Generate code: CodeGen_Config(''BMS_Model'')\n\n');

fprintf('To open models:\n');
fprintf('  >> open_system(''../models/BMS_Model'')\n');
fprintf('  >> open_system(''../models/Safety_Model'')\n\n');

fprintf('════════════════════════════════════════════════════\n');
fprintf('All models created! Ready to simulate.\n');
fprintf('════════════════════════════════════════════════════\n\n');
