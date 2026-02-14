%% Code Generation Configuration for AUTOSAR Target
% This script configures Embedded Coder for production code generation
% File: CodeGen_Config.m
% Target: Infineon AURIX TC375 / NXP S32K344

function CodeGen_Config(modelName)

fprintf('========================================\n');
fprintf('Configuring Code Generation Settings\n');
fprintf('Model: %s\n', modelName);
fprintf('========================================\n');

%% Set System Target File
try
    set_param(modelName, 'SystemTargetFile', 'ert.tlc');
    set_param(modelName, 'TargetLang', 'C');
    fprintf('✓ Target: Embedded Coder (C)\n');
catch ME
    fprintf('⚠ Target config: %s\n', ME.message);
end

%% Code Generation Options
try
    set_param(modelName, 'GenerateReport', 'on');
    set_param(modelName, 'LaunchReport', 'off');
    fprintf('✓ Reports enabled\n');
catch ME
    fprintf('⚠ Report config: %s\n', ME.message);
end

%% Optimization Settings
try
    set_param(modelName, 'DefaultParameterBehavior', 'Inlined');
    set_param(modelName, 'InlineInvariantSignals', 'on');
    set_param(modelName, 'RollThreshold', '5');
    set_param(modelName, 'EnableMemcpy', 'on');
    set_param(modelName, 'MemcpyThreshold', '64');
    fprintf('✓ Optimization settings applied\n');
catch ME
    fprintf('⚠ Optimization: %s\n', ME.message);
end

%% Code Appearance
try
    set_param(modelName, 'MaxIdLength', '63');
    set_param(modelName, 'MangleLength', '15');
    fprintf('✓ Code style configured\n');
catch ME
    fprintf('⚠ Code style: %s\n', ME.message);
end

%% MISRA-C Compliance
try
    set_param(modelName, 'ConvertIfToSwitch', 'on');
    set_param(modelName, 'PreserveExpressionOrder', 'on');
    set_param(modelName, 'PreserveIfCondition', 'on');
    set_param(modelName, 'SuppressErrorStatus', 'off');
    set_param(modelName, 'TargetWordSize', '32');
    fprintf('✓ MISRA-C compliance settings\n');
catch ME
    fprintf('⚠ MISRA-C: %s\n', ME.message);
end

%% Memory Configuration
try
    set_param(modelName, 'CodeInterfacePackaging', 'Reusable function');
    set_param(modelName, 'SupportNonFinite', 'off');
    set_param(modelName, 'SupportComplex', 'off');
    fprintf('✓ Memory configuration\n');
catch ME
    fprintf('⚠ Memory: %s\n', ME.message);
end

%% Safety & Verification
try
    set_param(modelName, 'BlockReduction', 'off');
    set_param(modelName, 'ConditionallyExecuteInputs', 'on');
    fprintf('✓ Verification settings\n');
catch ME
    fprintf('⚠ Verification: %s\n', ME.message);
end

%% File Generation
try
    set_param(modelName, 'GenerateSampleERTMain', 'off');
    set_param(modelName, 'GenerateComments', 'on');
    set_param(modelName, 'SimulinkBlockComments', 'on');
    fprintf('✓ File generation settings\n');
catch ME
    fprintf('⚠ File generation: %s\n', ME.message);
end

%% Traceability
try
    set_param(modelName, 'GenerateTraceInfo', 'on');
    set_param(modelName, 'GenerateTraceReport', 'on');
    fprintf('✓ Requirements traceability enabled\n');
catch ME
    fprintf('⚠ Traceability: %s\n', ME.message);
end

%% Data Types
try
    set_param(modelName, 'DefaultUnderspecifiedDataType', 'single');
    fprintf('✓ Data types: single precision (float)\n');
catch ME
    fprintf('⚠ Data types: %s\n', ME.message);
end

%% Summary
fprintf('\n========================================\n');
fprintf('Code Generation Configuration Summary\n');
fprintf('========================================\n');
fprintf('Target:              Embedded Coder (ERT)\n');
fprintf('Language:            C\n');
fprintf('MISRA-C:             Enabled\n');
fprintf('Precision:           Single (float)\n');
fprintf('Traceability:        Enabled\n');
fprintf('Hardware:            AURIX TC375\n');
fprintf('========================================\n\n');

fprintf('✓ Configuration complete!\n\n');

fprintf('Next steps:\n');
fprintf('  >> open_system(''%s'')\n', modelName);
fprintf('  >> slbuild(''%s'')\n\n', modelName);

end
