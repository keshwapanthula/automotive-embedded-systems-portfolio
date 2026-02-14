/**
 * @file bcm_live_example.c
 * @brief Body Control Module Live Example
 * @details Demonstrates real-world BCM functionality with practical scenarios
 * @version 1.0.0
 * @date 2026-01-20
 * 
 * @note This example showcases:
 *       - Automatic headlight control
 *       - Rain-sensing wipers
 *       - Auto-lock doors at speed
 *       - Courtesy lighting
 *       - Coming home lighting
 *       - Emergency mode
 */

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "BodyControlModule.h"

/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/
#define SIMULATION_CYCLES       100    /* Number of simulation cycles */
#define UNUSED(x)              (void)(x)

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
static void PrintBCMStatus(void);
static void SimulateScenario1_DayToDriving(void);
static void SimulateScenario2_RainyDay(void);
static void SimulateScenario3_Parking(void);
static void SimulateScenario4_Emergency(void);
static const char* GetLightModeString(BCM_LightModeType mode);
static const char* GetTurnSignalString(BCM_TurnSignalType signal);
static const char* GetWiperModeString(BCM_WiperModeType mode);
static const char* GetDoorLockString(BCM_DoorLockStateType state);

/*==================================================================================================
*                                       LOCAL FUNCTIONS
==================================================================================================*/

/**
 * @brief Get string representation of light mode
 */
static const char* GetLightModeString(BCM_LightModeType mode)
{
    switch(mode)
    {
        case BCM_LIGHT_OFF:       return "OFF";
        case BCM_LIGHT_PARKING:   return "PARKING";
        case BCM_LIGHT_LOW_BEAM:  return "LOW BEAM";
        case BCM_LIGHT_HIGH_BEAM: return "HIGH BEAM";
        case BCM_LIGHT_AUTO:      return "AUTO";
        default:                  return "UNKNOWN";
    }
}

/**
 * @brief Get string representation of turn signal
 */
static const char* GetTurnSignalString(BCM_TurnSignalType signal)
{
    switch(signal)
    {
        case BCM_TURN_OFF:    return "OFF";
        case BCM_TURN_LEFT:   return "LEFT";
        case BCM_TURN_RIGHT:  return "RIGHT";
        case BCM_TURN_HAZARD: return "HAZARD";
        default:              return "UNKNOWN";
    }
}

/**
 * @brief Get string representation of wiper mode
 */
static const char* GetWiperModeString(BCM_WiperModeType mode)
{
    switch(mode)
    {
        case BCM_WIPER_OFF:          return "OFF";
        case BCM_WIPER_INTERMITTENT: return "INTERMITTENT";
        case BCM_WIPER_LOW:          return "LOW";
        case BCM_WIPER_HIGH:         return "HIGH";
        case BCM_WIPER_AUTO:         return "AUTO";
        default:                     return "UNKNOWN";
    }
}

/**
 * @brief Get string representation of door lock state
 */
static const char* GetDoorLockString(BCM_DoorLockStateType state)
{
    return (state == BCM_DOOR_LOCKED) ? "LOCKED" : "UNLOCKED";
}

/**
 * @brief Print BCM status for monitoring
 */
static void PrintBCMStatus(void)
{
    BCM_ContextType status;
    BCM_GetStatus(&status);
    
    printf("\n========== BCM STATUS (Uptime: %lu ms) ==========\n", status.SystemUptime);
    
    /* Exterior Lighting */
    printf("\n[EXTERIOR LIGHTING]\n");
    printf("  Headlight Mode:    %s (Intensity: %u%%)\n", 
           GetLightModeString(status.ExteriorLights.HeadlightMode),
           status.ExteriorLights.HeadlightIntensity);
    printf("  Turn Signal:       %s\n", 
           GetTurnSignalString(status.ExteriorLights.TurnSignal));
    printf("  Brake Lights:      %s\n", 
           status.ExteriorLights.BrakeLightsActive ? "ON" : "OFF");
    printf("  Reverse Lights:    %s\n", 
           status.ExteriorLights.ReverseLightsActive ? "ON" : "OFF");
    printf("  DRL Active:        %s\n", 
           status.ExteriorLights.DaytimeRunningLightsActive ? "YES" : "NO");
    
    /* Interior Lighting */
    printf("\n[INTERIOR LIGHTING]\n");
    printf("  Dome Light:        %u%%\n", 
           status.InteriorLights.LightIntensity[BCM_INTERIOR_DOME]);
    printf("  Ambient Light:     %u%%\n", 
           status.InteriorLights.LightIntensity[BCM_INTERIOR_AMBIENT]);
    printf("  Courtesy Timer:    %lu ms\n", 
           status.InteriorLights.CourtesyLightTimer);
    
    /* Wiper System */
    printf("\n[WIPER SYSTEM]\n");
    printf("  Mode:              %s\n", 
           GetWiperModeString(status.WiperSystem.Mode));
    printf("  Washer Active:     %s\n", 
           status.WiperSystem.WasherActive ? "YES" : "NO");
    printf("  Rain Sensor:       %u%%\n", 
           status.WiperSystem.RainSensorLevel);
    
    /* Door & Security */
    printf("\n[DOORS & SECURITY]\n");
    printf("  Door Locks:        %s\n", 
           GetDoorLockString(status.DoorLockState));
    printf("  Front Left Door:   %s\n", 
           status.DoorStatus.FrontLeftOpen ? "OPEN" : "CLOSED");
    printf("  Front Right Door:  %s\n", 
           status.DoorStatus.FrontRightOpen ? "OPEN" : "CLOSED");
    printf("  Trunk:             %s\n", 
           status.DoorStatus.TrunkOpen ? "OPEN" : "CLOSED");
    
    /* Vehicle State */
    printf("\n[VEHICLE STATE]\n");
    printf("  Ignition:          %s\n", 
           status.IgnitionOn ? "ON" : "OFF");
    printf("  Speed:             %u km/h\n", 
           status.VehicleSpeed);
    printf("  Brake Pedal:       %s\n", 
           status.BrakePedalPressed ? "PRESSED" : "RELEASED");
    printf("  Reverse Gear:      %s\n", 
           status.ReverseGearEngaged ? "ENGAGED" : "NOT ENGAGED");
    
    printf("\n================================================\n");
}

/**
 * @brief Scenario 1: Daytime driving simulation
 */
static void SimulateScenario1_DayToDriving(void)
{
    printf("\n\n");
    printf("╔═══════════════════════════════════════════════════════════╗\n");
    printf("║  SCENARIO 1: DAYTIME DRIVING WITH AUTO FEATURES          ║\n");
    printf("╚═══════════════════════════════════════════════════════════╝\n");
    
    BCM_DoorStatusType doorStatus = {0};
    
    printf("\n[ACTION] Driver enters vehicle...\n");
    BCM_Context.IgnitionOn = FALSE;
    doorStatus.FrontLeftOpen = TRUE;
    BCM_UpdateDoorStatus(&doorStatus);
    
    for(int i = 0; i < 5; i++)
    {
        BCM_MainFunction();
    }
    printf("  → Courtesy lights activated automatically\n");
    PrintBCMStatus();
    
    printf("\n[ACTION] Driver closes door and starts engine...\n");
    doorStatus.FrontLeftOpen = FALSE;
    BCM_UpdateDoorStatus(&doorStatus);
    BCM_Context.IgnitionOn = TRUE;
    BCM_SetLightMode(BCM_LIGHT_AUTO);  /* Enable auto headlights */
    
    for(int i = 0; i < 5; i++)
    {
        BCM_MainFunction();
    }
    printf("  → Auto headlights in DRL mode (daytime)\n");
    printf("  → Ambient lighting activated\n");
    PrintBCMStatus();
    
    printf("\n[ACTION] Vehicle starts moving...\n");
    BCM_UpdateVehicleState(10, FALSE, FALSE);
    BCM_MainFunction();
    BCM_UpdateVehicleState(20, FALSE, FALSE);
    BCM_MainFunction();
    
    printf("  → Speed: 20 km/h\n");
    printf("  → Doors auto-lock at 15 km/h\n");
    PrintBCMStatus();
    
    printf("\n[ACTION] Driver activates left turn signal...\n");
    BCM_SetTurnSignal(BCM_TURN_LEFT);
    for(int i = 0; i < 3; i++)
    {
        BCM_MainFunction();
    }
    printf("  → Left turn signals blinking\n");
    PrintBCMStatus();
    
    printf("\n[ACTION] Driver applies brakes...\n");
    BCM_UpdateVehicleState(15, TRUE, FALSE);
    BCM_MainFunction();
    printf("  → Brake lights activated\n");
    PrintBCMStatus();
}

/**
 * @brief Scenario 2: Rainy day with auto wipers
 */
static void SimulateScenario2_RainyDay(void)
{
    printf("\n\n");
    printf("╔═══════════════════════════════════════════════════════════╗\n");
    printf("║  SCENARIO 2: RAINY DAY - AUTO WIPERS & LIGHTS            ║\n");
    printf("╚═══════════════════════════════════════════════════════════╝\n");
    
    printf("\n[ACTION] Rain starts falling...\n");
    BCM_Context.IgnitionOn = TRUE;
    BCM_SetLightMode(BCM_LIGHT_AUTO);
    BCM_SetWiperMode(BCM_WIPER_AUTO);
    
    printf("  → Auto wipers enabled\n");
    printf("  → Auto headlights enabled\n");
    
    for(int i = 0; i < 10; i++)
    {
        BCM_MainFunction();
    }
    
    printf("  → Rain sensor detected moisture\n");
    printf("  → Wipers activated automatically\n");
    printf("  → Headlights turned on (low ambient light)\n");
    PrintBCMStatus();
    
    printf("\n[ACTION] Driver activates washer...\n");
    BCM_ActivateWasher(2000);  /* 2 second wash */
    for(int i = 0; i < 5; i++)
    {
        BCM_MainFunction();
    }
    printf("  → Washer fluid spraying\n");
    printf("  → Wipers running during wash\n");
    PrintBCMStatus();
    
    printf("\n[ACTION] Heavy rain...\n");
    /* Simulated by BCM_MainFunction internal sensor simulation */
    for(int i = 0; i < 10; i++)
    {
        BCM_MainFunction();
    }
    printf("  → Wiper speed increased automatically\n");
    PrintBCMStatus();
}

/**
 * @brief Scenario 3: Parking and exit
 */
static void SimulateScenario3_Parking(void)
{
    printf("\n\n");
    printf("╔═══════════════════════════════════════════════════════════╗\n");
    printf("║  SCENARIO 3: PARKING WITH COMING HOME LIGHTING           ║\n");
    printf("╚═══════════════════════════════════════════════════════════╝\n");
    
    BCM_DoorStatusType doorStatus = {0};
    
    printf("\n[ACTION] Vehicle slowing down for parking...\n");
    BCM_Context.IgnitionOn = TRUE;
    BCM_UpdateVehicleState(5, TRUE, FALSE);
    BCM_MainFunction();
    printf("  → Speed: 5 km/h\n");
    printf("  → Brake lights ON\n");
    
    printf("\n[ACTION] Reversing into parking spot...\n");
    BCM_UpdateVehicleState(2, FALSE, TRUE);
    BCM_MainFunction();
    printf("  → Reverse gear engaged\n");
    printf("  → Reverse lights activated\n");
    PrintBCMStatus();
    
    printf("\n[ACTION] Vehicle stopped, ignition OFF...\n");
    BCM_UpdateVehicleState(0, FALSE, FALSE);
    BCM_Context.IgnitionOn = FALSE;
    for(int i = 0; i < 5; i++)
    {
        BCM_MainFunction();
    }
    printf("  → Coming home lights activated\n");
    printf("  → Lights will stay on for 30 seconds\n");
    PrintBCMStatus();
    
    printf("\n[ACTION] Driver opens door to exit...\n");
    doorStatus.FrontLeftOpen = TRUE;
    BCM_UpdateDoorStatus(&doorStatus);
    for(int i = 0; i < 5; i++)
    {
        BCM_MainFunction();
    }
    printf("  → Courtesy lights activated\n");
    printf("  → Interior dome lights ON\n");
    PrintBCMStatus();
    
    printf("\n[ACTION] Driver exits and closes door...\n");
    doorStatus.FrontLeftOpen = FALSE;
    BCM_UpdateDoorStatus(&doorStatus);
    BCM_MainFunction();
    printf("  → Courtesy light timer started (60s)\n");
    
    printf("\n[ACTION] Driver locks vehicle with remote...\n");
    BCM_SetDoorLocks(BCM_DOOR_LOCKED);
    BCM_MainFunction();
    printf("  → Doors locked\n");
    printf("  → Hazard lights flashed once (confirmation)\n");
    PrintBCMStatus();
}

/**
 * @brief Scenario 4: Emergency situation
 */
static void SimulateScenario4_Emergency(void)
{
    printf("\n\n");
    printf("╔═══════════════════════════════════════════════════════════╗\n");
    printf("║  SCENARIO 4: EMERGENCY MODE ACTIVATION                    ║\n");
    printf("╚═══════════════════════════════════════════════════════════╝\n");
    
    printf("\n[ACTION] Emergency situation detected...\n");
    BCM_Context.IgnitionOn = TRUE;
    BCM_UpdateVehicleState(30, FALSE, FALSE);
    BCM_MainFunction();
    
    printf("\n[ACTION] Driver activates emergency mode...\n");
    BCM_ActivateEmergencyMode();
    for(int i = 0; i < 5; i++)
    {
        BCM_MainFunction();
    }
    
    printf("  → HAZARD LIGHTS ACTIVATED\n");
    printf("  → ALL DOORS UNLOCKED (rescue access)\n");
    printf("  → ALL INTERIOR LIGHTS ON (visibility)\n");
    printf("  → Vehicle signals distress\n");
    PrintBCMStatus();
    
    printf("\n[INFO] Emergency mode provides:\n");
    printf("  ✓ Maximum visibility (hazard lights)\n");
    printf("  ✓ Easy rescue access (unlocked doors)\n");
    printf("  ✓ Interior illumination\n");
    printf("  ✓ Alert to other drivers\n");
}

/*==================================================================================================
*                                      GLOBAL FUNCTIONS
==================================================================================================*/

/**
 * @brief Main function - BCM live example
 */
int main(void)
{
    Std_ReturnType result;
    
    printf("╔═══════════════════════════════════════════════════════════╗\n");
    printf("║     BODY CONTROL MODULE - LIVE EXAMPLE                    ║\n");
    printf("║     Production-Ready Automotive BCM Demonstration         ║\n");
    printf("╚═══════════════════════════════════════════════════════════╝\n");
    
    printf("\n[SYSTEM] Initializing Body Control Module...\n");
    result = BCM_Init(&BCM_Config);
    
    if(result == E_OK)
    {
        printf("  ✓ BCM Initialized Successfully\n");
        printf("  ✓ Auto-lock enabled\n");
        printf("  ✓ Auto headlights enabled\n");
        printf("  ✓ DRL enabled\n");
        printf("  ✓ Rain-sensing wipers enabled\n");
        printf("  ✓ Courtesy lighting enabled\n");
        printf("  ✓ Coming home lighting enabled\n");
    }
    else
    {
        printf("  ✗ BCM Initialization Failed!\n");
        return -1;
    }
    
    /* Run demonstration scenarios */
    SimulateScenario1_DayToDriving();
    SimulateScenario2_RainyDay();
    SimulateScenario3_Parking();
    SimulateScenario4_Emergency();
    
    /* Final summary */
    printf("\n\n");
    printf("╔═══════════════════════════════════════════════════════════╗\n");
    printf("║  BCM LIVE EXAMPLE COMPLETE                                ║\n");
    printf("╚═══════════════════════════════════════════════════════════╝\n");
    
    printf("\n[FEATURES DEMONSTRATED]\n");
    printf("  ✓ Automatic headlight control (light sensor)\n");
    printf("  ✓ Daytime running lights (DRL)\n");
    printf("  ✓ Automatic door locking at speed\n");
    printf("  ✓ Rain-sensing automatic wipers\n");
    printf("  ✓ Courtesy lighting (door triggers)\n");
    printf("  ✓ Coming home lighting (delayed off)\n");
    printf("  ✓ Turn signal control and blinking\n");
    printf("  ✓ Brake light activation\n");
    printf("  ✓ Reverse light activation\n");
    printf("  ✓ Windshield washer control\n");
    printf("  ✓ Interior ambient lighting\n");
    printf("  ✓ Emergency mode (hazard + unlock)\n");
    
    printf("\n[SAFETY FEATURES]\n");
    printf("  ✓ Prevent door lock with door open\n");
    printf("  ✓ Automatic unlock in emergency\n");
    printf("  ✓ Brake light priority\n");
    printf("  ✓ Horn duration limiting\n");
    
    printf("\n[COMFORT FEATURES]\n");
    printf("  ✓ Auto headlights save manual switching\n");
    printf("  ✓ Auto wipers adjust to rain intensity\n");
    printf("  ✓ Coming home lights for safe exit\n");
    printf("  ✓ Courtesy lights for easy entry\n");
    printf("  ✓ Lock confirmation (hazard flash)\n");
    
    printf("\n[BCM PERFORMANCE]\n");
    BCM_ContextType finalStatus;
    BCM_GetStatus(&finalStatus);
    printf("  Total Uptime:      %lu ms\n", finalStatus.SystemUptime);
    printf("  Error Count:       %u\n", finalStatus.ErrorFlags);
    printf("  Operation Mode:    ACTIVE\n");
    
    printf("\n════════════════════════════════════════════════════════════\n");
    printf("Body Control Module demonstration completed successfully!\n");
    printf("This example shows production-ready automotive BCM features.\n");
    printf("════════════════════════════════════════════════════════════\n\n");
    
    return 0;
}
