/**
 * @file BodyControlModule.h
 * @brief Body Control Module (BCM) Interface
 * @details Manages vehicle body electronics including lighting, wipers, doors, and comfort features
 * @version 1.0.0
 * @date 2026-01-20
 * 
 * @note Safety classification: QM (Quality Management)
 * @note Controls non-safety critical body electronics
 * @note Integrates with CAN bus for vehicle-wide coordination
 */

#ifndef BODY_CONTROL_MODULE_H
#define BODY_CONTROL_MODULE_H

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include "Std_Types.h"

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/** @brief BCM Module ID */
#define BCM_MODULE_ID                   (210U)

/** @brief BCM API Service IDs */
#define BCM_INIT_ID                     (0x01U)
#define BCM_MAINFUNCTION_ID             (0x02U)
#define BCM_SET_LIGHTS_ID               (0x03U)
#define BCM_SET_WIPERS_ID               (0x04U)
#define BCM_SET_DOOR_LOCKS_ID           (0x05U)

/** @brief Light intensity levels */
#define BCM_LIGHT_INTENSITY_OFF         (0U)
#define BCM_LIGHT_INTENSITY_LOW         (33U)
#define BCM_LIGHT_INTENSITY_MEDIUM      (66U)
#define BCM_LIGHT_INTENSITY_HIGH        (100U)

/** @brief Auto-wiper sensitivity levels */
#define BCM_WIPER_SENSITIVITY_LOW       (1U)
#define BCM_WIPER_SENSITIVITY_MEDIUM    (2U)
#define BCM_WIPER_SENSITIVITY_HIGH      (3U)

/** @brief Door lock timeout */
#define BCM_AUTO_LOCK_TIMEOUT_MS        (30000U)  /* 30 seconds */

/** @brief Comfort lighting timeout */
#define BCM_COURTESY_LIGHT_TIMEOUT_MS   (60000U)  /* 60 seconds */

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/**
 * @brief Exterior lighting control states
 */
typedef enum
{
    BCM_LIGHT_OFF = 0U,           /**< Lights off */
    BCM_LIGHT_PARKING,            /**< Parking lights */
    BCM_LIGHT_LOW_BEAM,           /**< Low beam headlights */
    BCM_LIGHT_HIGH_BEAM,          /**< High beam headlights */
    BCM_LIGHT_AUTO                /**< Automatic lighting control */
} BCM_LightModeType;

/**
 * @brief Turn signal states
 */
typedef enum
{
    BCM_TURN_OFF = 0U,            /**< Turn signals off */
    BCM_TURN_LEFT,                /**< Left turn signal */
    BCM_TURN_RIGHT,               /**< Right turn signal */
    BCM_TURN_HAZARD               /**< Hazard lights (both sides) */
} BCM_TurnSignalType;

/**
 * @brief Wiper control modes
 */
typedef enum
{
    BCM_WIPER_OFF = 0U,           /**< Wipers off */
    BCM_WIPER_INTERMITTENT,       /**< Intermittent wiper mode */
    BCM_WIPER_LOW,                /**< Low speed continuous */
    BCM_WIPER_HIGH,               /**< High speed continuous */
    BCM_WIPER_AUTO                /**< Automatic rain-sensing mode */
} BCM_WiperModeType;

/**
 * @brief Door lock states
 */
typedef enum
{
    BCM_DOOR_UNLOCKED = 0U,       /**< Doors unlocked */
    BCM_DOOR_LOCKED               /**< Doors locked */
} BCM_DoorLockStateType;

/**
 * @brief Window position states
 */
typedef enum
{
    BCM_WINDOW_CLOSED = 0U,       /**< Window fully closed */
    BCM_WINDOW_OPEN,              /**< Window fully open */
    BCM_WINDOW_PARTIAL            /**< Window partially open */
} BCM_WindowStateType;

/**
 * @brief Interior lighting zones
 */
typedef enum
{
    BCM_INTERIOR_DOME = 0U,       /**< Dome light */
    BCM_INTERIOR_FRONT_LEFT,      /**< Front left courtesy light */
    BCM_INTERIOR_FRONT_RIGHT,     /**< Front right courtesy light */
    BCM_INTERIOR_REAR_LEFT,       /**< Rear left courtesy light */
    BCM_INTERIOR_REAR_RIGHT,      /**< Rear right courtesy light */
    BCM_INTERIOR_AMBIENT,         /**< Ambient lighting */
    BCM_INTERIOR_COUNT            /**< Number of interior light zones */
} BCM_InteriorLightZoneType;

/**
 * @brief BCM operational modes
 */
typedef enum
{
    BCM_MODE_OFF = 0U,            /**< BCM off (sleep mode) */
    BCM_MODE_STANDBY,             /**< Standby (low power) */
    BCM_MODE_ACTIVE,              /**< Active operation */
    BCM_MODE_SERVICE              /**< Service/diagnostic mode */
} BCM_OperationModeType;

/**
 * @brief Door status information
 */
typedef struct
{
    boolean FrontLeftOpen;        /**< Front left door open */
    boolean FrontRightOpen;       /**< Front right door open */
    boolean RearLeftOpen;         /**< Rear left door open */
    boolean RearRightOpen;        /**< Rear right door open */
    boolean TrunkOpen;            /**< Trunk/boot open */
    boolean HoodOpen;             /**< Hood/bonnet open */
} BCM_DoorStatusType;

/**
 * @brief Exterior lighting status
 */
typedef struct
{
    BCM_LightModeType HeadlightMode;       /**< Current headlight mode */
    BCM_TurnSignalType TurnSignal;         /**< Turn signal state */
    boolean BrakeLightsActive;             /**< Brake lights on/off */
    boolean ReverseLightsActive;           /**< Reverse lights on/off */
    boolean FogLightsActive;               /**< Fog lights on/off */
    boolean DaytimeRunningLightsActive;    /**< DRL active */
    uint8 HeadlightIntensity;              /**< Headlight brightness (0-100%) */
} BCM_ExteriorLightStatusType;

/**
 * @brief Interior lighting status
 */
typedef struct
{
    uint8 LightIntensity[BCM_INTERIOR_COUNT];  /**< Intensity per zone (0-100%) */
    boolean AutoMode;                          /**< Automatic interior lighting */
    uint32 CourtesyLightTimer;                 /**< Courtesy light countdown */
} BCM_InteriorLightStatusType;

/**
 * @brief Wiper system status
 */
typedef struct
{
    BCM_WiperModeType Mode;                /**< Current wiper mode */
    uint8 IntermittentInterval;            /**< Interval setting (1-10) */
    boolean WasherActive;                  /**< Windshield washer active */
    boolean RearWiperActive;               /**< Rear wiper active */
    uint8 RainSensorLevel;                 /**< Rain sensor reading (0-100%) */
} BCM_WiperStatusType;

/**
 * @brief Climate control interface
 */
typedef struct
{
    boolean RearDefrostActive;             /**< Rear window defrost */
    boolean FrontDefrostActive;            /**< Front windshield defrost */
    boolean SeatHeaterLeftActive;          /**< Driver seat heater */
    boolean SeatHeaterRightActive;         /**< Passenger seat heater */
    uint8 BlowerSpeed;                     /**< HVAC blower speed (0-10) */
} BCM_ClimateControlType;

/**
 * @brief BCM system context/state
 */
typedef struct
{
    BCM_OperationModeType OperationMode;         /**< Current BCM mode */
    BCM_DoorLockStateType DoorLockState;         /**< Door lock status */
    BCM_DoorStatusType DoorStatus;               /**< Door open/close status */
    BCM_ExteriorLightStatusType ExteriorLights;  /**< Exterior lighting */
    BCM_InteriorLightStatusType InteriorLights;  /**< Interior lighting */
    BCM_WiperStatusType WiperSystem;             /**< Wiper system */
    BCM_ClimateControlType ClimateControl;       /**< Climate controls */
    
    boolean IgnitionOn;                          /**< Ignition state */
    boolean KeyInIgnition;                       /**< Key present */
    uint8 VehicleSpeed;                          /**< Vehicle speed (km/h) */
    boolean BrakePedalPressed;                   /**< Brake pedal state */
    boolean ReverseGearEngaged;                  /**< Reverse gear state */
    
    uint32 AutoLockTimer;                        /**< Auto-lock countdown */
    uint32 SystemUptime;                         /**< BCM uptime in ms */
    uint16 ErrorFlags;                           /**< Error status flags */
    boolean Initialized;                         /**< Initialization complete */
} BCM_ContextType;

/**
 * @brief BCM configuration structure
 */
typedef struct
{
    boolean EnableAutoLock;                /**< Enable automatic door locking */
    boolean EnableAutoHeadlights;          /**< Enable automatic headlights */
    boolean EnableDaytimeRunningLights;    /**< Enable DRL */
    boolean EnableCourtesyLighting;        /**< Enable courtesy lighting */
    boolean EnableRainSensing;             /**< Enable rain-sensing wipers */
    boolean EnableComingHomeLighting;      /**< Keep lights on after ignition off */
    uint8 CourtesyLightTimeout;            /**< Courtesy light timeout (seconds) */
    uint8 ComingHomeTimeout;               /**< Coming home light timeout (seconds) */
    uint8 AutoLockSpeed;                   /**< Speed for auto-lock (km/h) */
} BCM_ConfigType;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/** @brief BCM system context - accessible for diagnostics */
extern BCM_ContextType BCM_Context;

/** @brief BCM configuration */
extern const BCM_ConfigType BCM_Config;

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/**
 * @brief Initialize Body Control Module
 * @param[in] ConfigPtr Pointer to BCM configuration
 * @return Std_ReturnType E_OK if initialization successful
 */
Std_ReturnType BCM_Init(const BCM_ConfigType* ConfigPtr);

/**
 * @brief BCM main cyclic function
 * @details Must be called periodically (typically 10-50ms cycle)
 */
void BCM_MainFunction(void);

/**
 * @brief Set exterior lighting mode
 * @param[in] LightMode Desired lighting mode
 * @return Std_ReturnType E_OK if successful
 */
Std_ReturnType BCM_SetLightMode(BCM_LightModeType LightMode);

/**
 * @brief Control turn signals
 * @param[in] TurnSignal Turn signal direction
 * @return Std_ReturnType E_OK if successful
 */
Std_ReturnType BCM_SetTurnSignal(BCM_TurnSignalType TurnSignal);

/**
 * @brief Set wiper mode
 * @param[in] WiperMode Desired wiper mode
 * @return Std_ReturnType E_OK if successful
 */
Std_ReturnType BCM_SetWiperMode(BCM_WiperModeType WiperMode);

/**
 * @brief Activate windshield washer
 * @param[in] Duration Washer duration in milliseconds
 * @return Std_ReturnType E_OK if successful
 */
Std_ReturnType BCM_ActivateWasher(uint16 Duration);

/**
 * @brief Lock or unlock doors
 * @param[in] LockState Desired lock state
 * @return Std_ReturnType E_OK if successful
 */
Std_ReturnType BCM_SetDoorLocks(BCM_DoorLockStateType LockState);

/**
 * @brief Set interior light intensity for a zone
 * @param[in] Zone Interior light zone
 * @param[in] Intensity Light intensity (0-100%)
 * @return Std_ReturnType E_OK if successful
 */
Std_ReturnType BCM_SetInteriorLight(BCM_InteriorLightZoneType Zone, uint8 Intensity);

/**
 * @brief Control window position
 * @param[in] Window Window identifier (0=FL, 1=FR, 2=RL, 3=RR)
 * @param[in] Position Target position (0=closed, 100=fully open)
 * @return Std_ReturnType E_OK if successful
 */
Std_ReturnType BCM_SetWindowPosition(uint8 Window, uint8 Position);

/**
 * @brief Activate horn
 * @param[in] Duration Horn duration in milliseconds
 * @return Std_ReturnType E_OK if successful
 */
Std_ReturnType BCM_ActivateHorn(uint16 Duration);

/**
 * @brief Enable/disable climate control features
 * @param[in] ClimateControl Climate control settings
 * @return Std_ReturnType E_OK if successful
 */
Std_ReturnType BCM_SetClimateControl(const BCM_ClimateControlType* ClimateControl);

/**
 * @brief Get current BCM status
 * @param[out] Status Pointer to status structure
 * @return Std_ReturnType E_OK if successful
 */
Std_ReturnType BCM_GetStatus(BCM_ContextType* Status);

/**
 * @brief Update vehicle state information
 * @param[in] Speed Vehicle speed in km/h
 * @param[in] BrakePedal Brake pedal pressed
 * @param[in] ReverseGear Reverse gear engaged
 * @return Std_ReturnType E_OK if successful
 */
Std_ReturnType BCM_UpdateVehicleState(uint8 Speed, boolean BrakePedal, boolean ReverseGear);

/**
 * @brief Trigger door sensor update
 * @param[in] DoorStatus Current door status
 * @return Std_ReturnType E_OK if successful
 */
Std_ReturnType BCM_UpdateDoorStatus(const BCM_DoorStatusType* DoorStatus);

/**
 * @brief Emergency mode - activate hazard lights
 * @return Std_ReturnType E_OK if successful
 */
Std_ReturnType BCM_ActivateEmergencyMode(void);

/**
 * @brief Get BCM diagnostic information
 * @param[out] ErrorFlags Pointer to error flags
 * @return Std_ReturnType E_OK if successful
 */
Std_ReturnType BCM_GetDiagnostics(uint16* ErrorFlags);

#endif /* BODY_CONTROL_MODULE_H */
