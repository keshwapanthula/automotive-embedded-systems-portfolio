/**
 * @file ActivePassiveSafety.h
 * @brief Active-Passive Safety Control Module
 * @details Comprehensive vehicle safety system with crash detection and prevention
 * @version 1.0.0
 * @date 2026-01-20
 * 
 * @note Safety classification: ASIL-D (Automotive Safety Integrity Level D)
 * @note Compliant with ISO 26262 functional safety standard
 * @note Integrates active (prevention) and passive (protection) safety systems
 */

#ifndef ACTIVE_PASSIVE_SAFETY_H
#define ACTIVE_PASSIVE_SAFETY_H

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include "Std_Types.h"

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/

/** @brief Safety Module ID */
#define SAFETY_MODULE_ID                    (220U)

/** @brief ASIL Level */
#define SAFETY_ASIL_LEVEL                   (4U)  /* ASIL-D */

/** @brief Safety API Service IDs */
#define SAFETY_INIT_ID                      (0x01U)
#define SAFETY_MAINFUNCTION_ID              (0x02U)
#define SAFETY_DEPLOY_AIRBAG_ID             (0x03U)
#define SAFETY_ACTIVATE_ABS_ID              (0x04U)
#define SAFETY_EMERGENCY_BRAKE_ID           (0x05U)

/** @brief Crash detection thresholds */
#define SAFETY_CRASH_THRESHOLD_G            (8.0f)   /* 8G deceleration */
#define SAFETY_SEVERE_CRASH_THRESHOLD_G     (15.0f)  /* 15G for severe crash */
#define SAFETY_ROLLOVER_THRESHOLD_DEG       (45.0f)  /* 45 degrees roll angle */

/** @brief ABS parameters */
#define SAFETY_ABS_SLIP_THRESHOLD           (15.0f)  /* 15% wheel slip */
#define SAFETY_ABS_CYCLE_TIME_MS            (5U)     /* 5ms ABS control cycle */

/** @brief ESC parameters */
#define SAFETY_ESC_YAW_RATE_THRESHOLD       (10.0f)  /* 10 deg/s yaw error */
#define SAFETY_ESC_LATERAL_ACCEL_THRESHOLD  (0.5f)   /* 0.5G lateral */

/** @brief Collision warning distances */
#define SAFETY_COLLISION_WARNING_TIME_S     (2.5f)   /* Time to collision */
#define SAFETY_EMERGENCY_BRAKE_TIME_S       (1.0f)   /* Emergency brake threshold */

/*==================================================================================================
*                                STRUCTURES AND OTHER TYPEDEFS
==================================================================================================*/

/**
 * @brief Active safety system types
 */
typedef enum
{
    SAFETY_ACTIVE_ABS = 0U,           /**< Anti-lock Braking System */
    SAFETY_ACTIVE_ESC,                /**< Electronic Stability Control */
    SAFETY_ACTIVE_TCS,                /**< Traction Control System */
    SAFETY_ACTIVE_EBA,                /**< Emergency Brake Assist */
    SAFETY_ACTIVE_FCW,                /**< Forward Collision Warning */
    SAFETY_ACTIVE_LDW,                /**< Lane Departure Warning */
    SAFETY_ACTIVE_BSD,                /**< Blind Spot Detection */
    SAFETY_ACTIVE_ACC,                /**< Adaptive Cruise Control */
    SAFETY_ACTIVE_COUNT               /**< Number of active safety systems */
} Safety_ActiveSystemType;

/**
 * @brief Passive safety system types
 */
typedef enum
{
    SAFETY_PASSIVE_DRIVER_AIRBAG = 0U,    /**< Driver frontal airbag */
    SAFETY_PASSIVE_PASSENGER_AIRBAG,      /**< Passenger frontal airbag */
    SAFETY_PASSIVE_SIDE_AIRBAG_LEFT,      /**< Left side airbag */
    SAFETY_PASSIVE_SIDE_AIRBAG_RIGHT,     /**< Right side airbag */
    SAFETY_PASSIVE_CURTAIN_AIRBAG_LEFT,   /**< Left curtain airbag */
    SAFETY_PASSIVE_CURTAIN_AIRBAG_RIGHT,  /**< Right curtain airbag */
    SAFETY_PASSIVE_KNEE_AIRBAG,           /**< Knee airbag */
    SAFETY_PASSIVE_SEATBELT_PRETENSIONER, /**< Seatbelt pretensioner */
    SAFETY_PASSIVE_COUNT                  /**< Number of passive systems */
} Safety_PassiveSystemType;

/**
 * @brief Crash severity levels
 */
typedef enum
{
    SAFETY_CRASH_NONE = 0U,           /**< No crash detected */
    SAFETY_CRASH_MINOR,               /**< Minor impact (<5G) */
    SAFETY_CRASH_MODERATE,            /**< Moderate impact (5-10G) */
    SAFETY_CRASH_SEVERE,              /**< Severe impact (10-15G) */
    SAFETY_CRASH_CRITICAL             /**< Critical impact (>15G) */
} Safety_CrashSeverityType;

/**
 * @brief Crash types
 */
typedef enum
{
    SAFETY_CRASH_TYPE_NONE = 0U,      /**< No crash */
    SAFETY_CRASH_TYPE_FRONTAL,        /**< Frontal collision */
    SAFETY_CRASH_TYPE_REAR,           /**< Rear collision */
    SAFETY_CRASH_TYPE_SIDE_LEFT,      /**< Left side impact */
    SAFETY_CRASH_TYPE_SIDE_RIGHT,     /**< Right side impact */
    SAFETY_CRASH_TYPE_ROLLOVER,       /**< Vehicle rollover */
    SAFETY_CRASH_TYPE_POLE            /**< Pole/narrow object impact */
} Safety_CrashTypeType;

/**
 * @brief Wheel position identifier
 */
typedef enum
{
    SAFETY_WHEEL_FRONT_LEFT = 0U,     /**< Front left wheel */
    SAFETY_WHEEL_FRONT_RIGHT,         /**< Front right wheel */
    SAFETY_WHEEL_REAR_LEFT,           /**< Rear left wheel */
    SAFETY_WHEEL_REAR_RIGHT,          /**< Rear right wheel */
    SAFETY_WHEEL_COUNT                /**< Number of wheels */
} Safety_WheelPositionType;

/**
 * @brief Safety system operation mode
 */
typedef enum
{
    SAFETY_MODE_OFF = 0U,             /**< Safety systems disabled */
    SAFETY_MODE_INIT,                 /**< Initialization mode */
    SAFETY_MODE_ACTIVE,               /**< Normal operation */
    SAFETY_MODE_DEGRADED,             /**< Degraded mode (sensor failure) */
    SAFETY_MODE_EMERGENCY,            /**< Emergency mode (crash detected) */
    SAFETY_MODE_POST_CRASH            /**< Post-crash management */
} Safety_OperationModeType;

/**
 * @brief Acceleration data (3-axis)
 */
typedef struct
{
    float AccelX_G;                   /**< Longitudinal acceleration (G) */
    float AccelY_G;                   /**< Lateral acceleration (G) */
    float AccelZ_G;                   /**< Vertical acceleration (G) */
} Safety_AccelerationDataType;

/**
 * @brief Gyroscope data (3-axis)
 */
typedef struct
{
    float YawRate_DegPerSec;          /**< Yaw rate (deg/s) */
    float PitchRate_DegPerSec;        /**< Pitch rate (deg/s) */
    float RollRate_DegPerSec;         /**< Roll rate (deg/s) */
} Safety_GyroDataType;

/**
 * @brief Wheel speed data
 */
typedef struct
{
    float WheelSpeed[SAFETY_WHEEL_COUNT];  /**< Speed of each wheel (km/h) */
    float VehicleSpeed;                     /**< Calculated vehicle speed (km/h) */
    boolean WheelSpeedValid[SAFETY_WHEEL_COUNT]; /**< Data validity flags */
} Safety_WheelSpeedDataType;

/**
 * @brief ABS system status
 */
typedef struct
{
    boolean Active;                        /**< ABS currently active */
    boolean WheelLocked[SAFETY_WHEEL_COUNT]; /**< Wheel lock status */
    float SlipRatio[SAFETY_WHEEL_COUNT];   /**< Wheel slip ratio (%) */
    uint32 ActivationCount;                /**< Number of ABS activations */
    uint16 CyclesSinceActivation;          /**< Cycles since last activation */
} Safety_ABSStatusType;

/**
 * @brief ESC system status
 */
typedef struct
{
    boolean Active;                   /**< ESC currently active */
    float YawRateError_DegPerSec;     /**< Yaw rate error */
    float SteeringAngle_Deg;          /**< Steering wheel angle */
    boolean Understeering;            /**< Understeer detected */
    boolean Oversteering;             /**< Oversteer detected */
    uint32 InterventionCount;         /**< Number of ESC interventions */
} Safety_ESCStatusType;

/**
 * @brief Collision detection data
 */
typedef struct
{
    float TimeToCollision_Sec;        /**< Estimated time to collision */
    float RelativeSpeed_Kmh;          /**< Relative speed to object */
    float Distance_Meters;            /**< Distance to object */
    boolean ObjectDetected;           /**< Object in path */
    boolean CollisionImminent;        /**< Collision warning threshold */
    boolean EmergencyBrakeRequired;   /**< Emergency brake required */
} Safety_CollisionDataType;

/**
 * @brief Crash detection data
 */
typedef struct
{
    Safety_CrashSeverityType Severity;     /**< Crash severity */
    Safety_CrashTypeType Type;             /**< Crash type */
    Safety_AccelerationDataType ImpactAccel; /**< Impact acceleration */
    uint32 CrashTimestamp;                 /**< Time of crash detection */
    boolean CrashConfirmed;                /**< Crash confirmed by algorithm */
    float ImpactVelocity_Kmh;              /**< Vehicle speed at impact */
} Safety_CrashDetectionType;

/**
 * @brief Airbag deployment status
 */
typedef struct
{
    boolean Deployed[SAFETY_PASSIVE_COUNT]; /**< Deployment status per airbag */
    uint32 DeploymentTime[SAFETY_PASSIVE_COUNT]; /**< Deployment timestamps */
    boolean SquibFired[SAFETY_PASSIVE_COUNT]; /**< Squib firing confirmation */
    uint16 ErrorFlags;                      /**< Airbag system errors */
} Safety_AirbagStatusType;

/**
 * @brief Seatbelt status
 */
typedef struct
{
    boolean DriverBuckled;            /**< Driver seatbelt buckled */
    boolean PassengerBuckled;         /**< Passenger seatbelt buckled */
    boolean RearLeftBuckled;          /**< Rear left seatbelt */
    boolean RearRightBuckled;         /**< Rear right seatbelt */
    boolean PretensionerFired;        /**< Pretensioner activated */
} Safety_SeatbeltStatusType;

/**
 * @brief Active safety system status
 */
typedef struct
{
    Safety_ABSStatusType ABS;              /**< ABS status */
    Safety_ESCStatusType ESC;              /**< ESC status */
    boolean TCSActive;                     /**< Traction control active */
    boolean EBAActive;                     /**< Emergency brake assist active */
    Safety_CollisionDataType CollisionData; /**< Forward collision data */
    boolean LaneDepartureWarning;          /**< LDW active */
    boolean BlindSpotWarningLeft;          /**< Left blind spot warning */
    boolean BlindSpotWarningRight;         /**< Right blind spot warning */
} Safety_ActiveSystemStatusType;

/**
 * @brief Passive safety system status
 */
typedef struct
{
    Safety_AirbagStatusType Airbags;       /**< Airbag system status */
    Safety_SeatbeltStatusType Seatbelts;   /**< Seatbelt status */
    Safety_CrashDetectionType CrashData;   /**< Crash detection data */
    boolean EmergencyCallActive;           /**< eCall system active */
    boolean HazardLightsActivated;         /**< Post-crash hazards */
    boolean DoorsUnlocked;                 /**< Post-crash door unlock */
} Safety_PassiveSystemStatusType;

/**
 * @brief Complete safety system context
 */
typedef struct
{
    Safety_OperationModeType OperationMode;         /**< Current operation mode */
    Safety_ActiveSystemStatusType ActiveSystems;    /**< Active safety status */
    Safety_PassiveSystemStatusType PassiveSystems;  /**< Passive safety status */
    
    Safety_AccelerationDataType CurrentAccel;       /**< Current acceleration */
    Safety_GyroDataType CurrentGyro;                /**< Current gyro data */
    Safety_WheelSpeedDataType WheelSpeeds;          /**< Wheel speed data */
    
    uint32 SystemUptime;                            /**< System uptime (ms) */
    uint32 LastSelfTestTime;                        /**< Last self-test time */
    uint16 SystemErrorFlags;                        /**< System error flags */
    boolean SystemInitialized;                      /**< Initialization complete */
    boolean CrashEventActive;                       /**< Crash event in progress */
} Safety_ContextType;

/**
 * @brief Safety system configuration
 */
typedef struct
{
    boolean EnableABS;                     /**< Enable ABS */
    boolean EnableESC;                     /**< Enable ESC */
    boolean EnableTCS;                     /**< Enable TCS */
    boolean EnableEBA;                     /**< Enable EBA */
    boolean EnableFCW;                     /**< Enable forward collision warning */
    boolean EnableLDW;                     /**< Enable lane departure warning */
    boolean EnableBSD;                     /**< Enable blind spot detection */
    boolean EnableAutoEmergencyBrake;      /**< Enable automatic emergency braking */
    boolean EnableRolloverProtection;      /**< Enable rollover protection */
    float ABSSlipThreshold;                /**< ABS slip threshold (%) */
    float CrashDetectionThreshold_G;       /**< Crash detection threshold (G) */
    float CollisionWarningTime_Sec;        /**< Collision warning time (s) */
} Safety_ConfigType;

/*==================================================================================================
*                                GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/

/** @brief Safety system context */
extern Safety_ContextType Safety_Context;

/** @brief Safety system configuration */
extern const Safety_ConfigType Safety_Config;

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/**
 * @brief Initialize Active-Passive Safety System
 * @param[in] ConfigPtr Pointer to safety configuration
 * @return Std_ReturnType E_OK if successful
 */
Std_ReturnType Safety_Init(const Safety_ConfigType* ConfigPtr);

/**
 * @brief Safety system main function (ASIL-D)
 * @details Must be called cyclically at high frequency (1-5ms)
 */
void Safety_MainFunction(void);

/**
 * @brief Update sensor data
 * @param[in] Accel Acceleration data
 * @param[in] Gyro Gyroscope data
 * @param[in] WheelSpeeds Wheel speed data
 * @return Std_ReturnType E_OK if successful
 */
Std_ReturnType Safety_UpdateSensorData(const Safety_AccelerationDataType* Accel,
                                        const Safety_GyroDataType* Gyro,
                                        const Safety_WheelSpeedDataType* WheelSpeeds);

/**
 * @brief Update collision detection data
 * @param[in] CollisionData Forward collision sensor data
 * @return Std_ReturnType E_OK if successful
 */
Std_ReturnType Safety_UpdateCollisionData(const Safety_CollisionDataType* CollisionData);

/**
 * @brief Update seatbelt status
 * @param[in] SeatbeltStatus Current seatbelt status
 * @return Std_ReturnType E_OK if successful
 */
Std_ReturnType Safety_UpdateSeatbeltStatus(const Safety_SeatbeltStatusType* SeatbeltStatus);

/**
 * @brief Manual airbag deployment (diagnostic/test mode only)
 * @param[in] AirbagId Airbag to deploy
 * @return Std_ReturnType E_OK if deployment initiated
 */
Std_ReturnType Safety_DeployAirbag(Safety_PassiveSystemType AirbagId);

/**
 * @brief Activate emergency braking
 * @param[in] BrakePressure Desired brake pressure (0-100%)
 * @return Std_ReturnType E_OK if successful
 */
Std_ReturnType Safety_ActivateEmergencyBrake(uint8 BrakePressure);

/**
 * @brief Enable/disable active safety system
 * @param[in] System Active safety system to control
 * @param[in] Enable Enable (TRUE) or disable (FALSE)
 * @return Std_ReturnType E_OK if successful
 */
Std_ReturnType Safety_EnableActiveSystem(Safety_ActiveSystemType System, boolean Enable);

/**
 * @brief Perform safety system self-test
 * @return Std_ReturnType E_OK if all systems pass
 */
Std_ReturnType Safety_PerformSelfTest(void);

/**
 * @brief Get safety system status
 * @param[out] Status Pointer to status structure
 * @return Std_ReturnType E_OK if successful
 */
Std_ReturnType Safety_GetStatus(Safety_ContextType* Status);

/**
 * @brief Get crash event data (for black box/EDR)
 * @param[out] CrashData Pointer to crash data structure
 * @return Std_ReturnType E_OK if crash data available
 */
Std_ReturnType Safety_GetCrashData(Safety_CrashDetectionType* CrashData);

/**
 * @brief Clear crash event (after vehicle recovery)
 * @return Std_ReturnType E_OK if successful
 */
Std_ReturnType Safety_ClearCrashEvent(void);

/**
 * @brief Get safety diagnostic information
 * @param[out] ErrorFlags Pointer to error flags
 * @return Std_ReturnType E_OK if successful
 */
Std_ReturnType Safety_GetDiagnostics(uint16* ErrorFlags);

#endif /* ACTIVE_PASSIVE_SAFETY_H */
