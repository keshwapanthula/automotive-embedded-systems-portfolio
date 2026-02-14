@echo off
echo =============================================
echo  QUICK COMPILE FOR TOMORROW'S INTERVIEW
echo =============================================
echo.

echo Compiling E-Powertrain AUTOSAR Interview Demo...
gcc -o interview_demo interview_demo_main.c epowertrain_mcal_pwm.c epowertrain_cdd_battery.c epowertrain_bootloader_uds_fixed.c epowertrain_debug_scenario.c -lm

if %ERRORLEVEL% EQU 0 (
    echo.
    echo SUCCESS! Demo compiled successfully!
    echo.
    echo To run your demo, type:
    echo    interview_demo.exe
    echo.
    echo You are ready for tomorrow's interview!
    echo.
) else (
    echo.
    echo Compilation failed. Check the error messages above.
    echo.
    echo If you still have issues:
    echo 1. Make sure you are in the correct directory
    echo 2. Try: gcc --version to check if GCC is installed
    echo 3. You can still show the code files during your interview
)

echo.
pause