@echo off
REM ============================================================================
REM Multi-Board Automotive Systems Build Script
REM Builds both S32K312 Engine ECU and KL25Z Body Control Module
REM ============================================================================

echo.
echo ====================================================
echo Multi-Board Automotive Development System
echo ====================================================
echo.
echo Building:
echo   1. S32K312 Engine Control Unit (Main ECU)
echo   2. KL25Z Body Control Module (Secondary ECU)
echo.
echo This demonstrates realistic automotive architecture
echo with multiple ECUs communicating via CAN bus.
echo ====================================================
echo.

cd /d "c:\Workspace Embedded"

REM Build S32K312 Engine ECU
echo [1/2] Building S32K312 Engine Control Unit...
echo ------------------------------------------------
call build_bootloader.bat
if %ERRORLEVEL% neq 0 (
    echo ERROR: S32K312 build failed!
    pause
    exit /b 1
)

echo.
echo S32K312 build successful!
echo.

REM Build KL25Z Body Control Module  
echo [2/2] Building KL25Z Body Control Module...
echo --------------------------------------------
call build_kl25z.bat
if %ERRORLEVEL% neq 0 (
    echo ERROR: KL25Z build failed!
    pause
    exit /b 1
)

echo.
echo ====================================================
echo Multi-Board Build COMPLETE!
echo ====================================================
echo.
echo Projects built successfully:
echo.
echo S32K312 Engine ECU:
echo   - build\bootloader.elf
echo   - build\bootloader.bin
echo   - build\bootloader.hex
echo.
echo KL25Z Body Control Module:
echo   - kl25z_projects\body_control_module\build\kl25z_bcm.elf
echo   - kl25z_projects\body_control_module\build\kl25z_bcm.bin  
echo   - kl25z_projects\body_control_module\build\kl25z_bcm.hex
echo.
echo Next Steps:
echo ====================================================
echo.
echo 1. Flash S32K312 Board:
echo    - Install J-Link software
echo    - Run: flash_jlink.bat
echo    - OR use MCUXpresso IDE
echo.
echo 2. Flash KL25Z Board:
echo    - Connect via USB (appears as USB drive)
echo    - Copy: kl25z_projects\body_control_module\build\kl25z_bcm.bin
echo    - To USB drive as: firmware.bin
echo.
echo 3. Connect CAN Bus:
echo    - S32K312 CAN pins ↔ KL25Z CAN pins  
echo    - Common ground connection
echo.
echo 4. Test Multi-ECU System:
echo    - Both boards should communicate
echo    - KL25Z LEDs show vehicle state
echo    - Touch sensor simulates user input
echo.
echo System Architecture:
echo ┌─────────────────┐    CAN Bus     ┌─────────────────────┐
echo │   S32K312 ECU   │◄──────────────►│  KL25Z Body Control │
echo │  (Engine/Power) │   250 kbps     │     Module (BCM)    │
echo └─────────────────┘                └─────────────────────┘
echo.
echo For detailed setup instructions, see:
echo   - BUILD_AND_FLASH.md (S32K312)
echo   - kl25z_projects\body_control_module\README.md (KL25Z)
echo.

pause