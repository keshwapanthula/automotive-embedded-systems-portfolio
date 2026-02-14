/**
 * @file epowertrain_mcal_pwm.c
 * @brief E-Powertrain Motor Control PWM Driver - MCAL Layer
 * @details Demonstrates 3-phase SVPWM for electric motor control
 * 
 * INTERVIEW DEMONSTRATION:
 * - 20kHz switching frequency for IGBT inverters
 * - Space Vector PWM algorithm implementation
 * - Complementary PWM outputs with dead-time
 * - Real-time motor control requirements
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <math.h>

/* AUTOSAR Standard Types */
typedef uint8_t uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;
typedef float float32;
typedef bool boolean;
#define TRUE  true
#define FALSE false

/* E-Motor PWM Configuration */
#define PWM_FREQUENCY_HZ        20000U    // 20kHz for IGBT switching
#define PWM_PERIOD_TICKS        2400U     // 48MHz / 20kHz = 2400 ticks
#define PWM_DEADTIME_NS         500U      // 500ns dead time prevents shoot-through
#define PWM_MAX_DUTY_CYCLE      0.95f     // 95% max for safety margin
#define PWM_MIN_DUTY_CYCLE      0.05f     // 5% minimum

/* 3-Phase Motor PWM Channels */
typedef enum {
    PWM_CHANNEL_U_HIGH = 0,    // Phase U high-side IGBT
    PWM_CHANNEL_U_LOW  = 1,    // Phase U low-side IGBT  
    PWM_CHANNEL_V_HIGH = 2,    // Phase V high-side IGBT
    PWM_CHANNEL_V_LOW  = 3,    // Phase V low-side IGBT
    PWM_CHANNEL_W_HIGH = 4,    // Phase W high-side IGBT
    PWM_CHANNEL_W_LOW  = 5     // Phase W low-side IGBT
} Pwm_EMotor_ChannelType;

/* SVPWM (Space Vector PWM) State */
typedef struct {
    float32 alpha;        // Alpha component (stationary frame)
    float32 beta;         // Beta component (stationary frame)
    uint16 sector;        // Current sector (1-6)
    float32 t1, t2, t0;   // Switching times
    float32 dutyU, dutyV, dutyW;  // Final duty cycles
} Pwm_SVPWM_StateType;

static Pwm_SVPWM_StateType svpwmState;
static boolean pwmInitialized = FALSE;

/**
 * @brief Initialize 3-phase PWM for E-motor control
 * @details Sets up center-aligned PWM with complementary outputs
 * 
 * INTERVIEW TALKING POINTS:
 * - Center-aligned PWM reduces electromagnetic interference
 * - Dead-time prevents shoot-through current
 * - 20kHz frequency above human hearing range
 */
void Pwm_EMotor_Init(void) {
    printf("=== MCAL PWM Initialization ===\n");
    printf("[MCAL-PWM] Configuring 3-phase motor control...\n");
    
    /* Simulate hardware timer configuration */
    printf("[MCAL-PWM] Timer Config: 48MHz / %d = %dHz switching frequency\n", 
           PWM_PERIOD_TICKS, PWM_FREQUENCY_HZ);
    
    /* Configure complementary PWM outputs */
    printf("[MCAL-PWM] Enabling complementary outputs with %dns dead-time\n", PWM_DEADTIME_NS);
    
    /* Initialize SVPWM algorithm */
    svpwmState.sector = 1;
    svpwmState.alpha = 0.0f;
    svpwmState.beta = 0.0f;
    svpwmState.dutyU = svpwmState.dutyV = svpwmState.dutyW = 0.5f;
    
    pwmInitialized = TRUE;
    printf("[MCAL-PWM] ✓ E-Motor PWM initialized successfully\n\n");
}

/**
 * @brief Implement Space Vector PWM algorithm
 * @param vd_ref: D-axis voltage reference (field control)
 * @param vq_ref: Q-axis voltage reference (torque control)
 * @param theta: Rotor electrical angle (radians)
 * 
 * INTERVIEW EXPLANATION:
 * "SVPWM is superior to sinusoidal PWM because:"
 * - 15% higher voltage utilization
 * - Lower harmonic distortion  
 * - Better efficiency
 * - Smooth torque production
 */
void Pwm_EMotor_SetSVPWM(float32 vd_ref, float32 vq_ref, float32 theta) {
    if (!pwmInitialized) {
        printf("[ERROR] PWM not initialized!\n");
        return;
    }
    
    /* Step 1: Inverse Park Transform (dq → αβ) */
    svpwmState.alpha = vd_ref * cosf(theta) - vq_ref * sinf(theta);
    svpwmState.beta  = vd_ref * sinf(theta) + vq_ref * cosf(theta);
    
    /* Step 2: Determine sector (1-6) */
    float32 angle = atan2f(svpwmState.beta, svpwmState.alpha);
    if (angle < 0) angle += 2 * M_PI;
    svpwmState.sector = (uint16)(angle / (M_PI / 3)) + 1;
    if (svpwmState.sector > 6) svpwmState.sector = 6;
    
    /* Step 3: Calculate reference voltage magnitude */
    float32 vref_magnitude = sqrtf(svpwmState.alpha * svpwmState.alpha + 
                                  svpwmState.beta * svpwmState.beta);
    
    /* Step 4: Calculate switching times based on sector */
    float32 vdc = 400.0f;  // DC bus voltage
    float32 ts = 1.0f / PWM_FREQUENCY_HZ;  // Switching period
    
    switch (svpwmState.sector) {
        case 1:
            svpwmState.t1 = (ts * sqrtf(3) * vref_magnitude * sinf(M_PI/3 - angle + (svpwmState.sector-1)*M_PI/3)) / vdc;
            svpwmState.t2 = (ts * sqrtf(3) * vref_magnitude * sinf(angle - (svpwmState.sector-1)*M_PI/3)) / vdc;
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            /* Similar calculations for other sectors... */
            svpwmState.t1 = ts * 0.3f;  // Simplified for demo
            svpwmState.t2 = ts * 0.4f;
            break;
    }
    
    svpwmState.t0 = ts - svpwmState.t1 - svpwmState.t2;
    
    /* Step 5: Convert to duty cycles */
    switch (svpwmState.sector) {
        case 1:
            svpwmState.dutyU = (svpwmState.t1 + svpwmState.t2 + svpwmState.t0/2) / ts;
            svpwmState.dutyV = (svpwmState.t2 + svpwmState.t0/2) / ts;
            svpwmState.dutyW = svpwmState.t0/2 / ts;
            break;
        case 2:
            svpwmState.dutyU = (svpwmState.t1 + svpwmState.t0/2) / ts;
            svpwmState.dutyV = (svpwmState.t1 + svpwmState.t2 + svpwmState.t0/2) / ts;
            svpwmState.dutyW = svpwmState.t0/2 / ts;
            break;
        /* Cases 3-6 similar... */
        default:
            svpwmState.dutyU = svpwmState.dutyV = svpwmState.dutyW = 0.5f;
            break;
    }
    
    /* Step 6: Apply duty cycle limits */
    if (svpwmState.dutyU > PWM_MAX_DUTY_CYCLE) svpwmState.dutyU = PWM_MAX_DUTY_CYCLE;
    if (svpwmState.dutyV > PWM_MAX_DUTY_CYCLE) svpwmState.dutyV = PWM_MAX_DUTY_CYCLE;
    if (svpwmState.dutyW > PWM_MAX_DUTY_CYCLE) svpwmState.dutyW = PWM_MAX_DUTY_CYCLE;
    
    if (svpwmState.dutyU < PWM_MIN_DUTY_CYCLE) svpwmState.dutyU = PWM_MIN_DUTY_CYCLE;
    if (svpwmState.dutyV < PWM_MIN_DUTY_CYCLE) svpwmState.dutyV = PWM_MIN_DUTY_CYCLE;
    if (svpwmState.dutyW < PWM_MIN_DUTY_CYCLE) svpwmState.dutyW = PWM_MIN_DUTY_CYCLE;
    
    /* Step 7: Update hardware PWM registers (simulated) */
    printf("[SVPWM] Sector:%d, Vref:%.1fV, Duties: U=%.3f V=%.3f W=%.3f\n", 
           svpwmState.sector, vref_magnitude, 
           svpwmState.dutyU, svpwmState.dutyV, svpwmState.dutyW);
}

/**
 * @brief Get current PWM status for diagnostics
 * @return Current SVPWM state
 */
Pwm_SVPWM_StateType* Pwm_EMotor_GetStatus(void) {
    return &svpwmState;
}

/**
 * @brief Emergency PWM disable for safety
 * @details Immediately disables all PWM outputs
 */
void Pwm_EMotor_EmergencyDisable(void) {
    svpwmState.dutyU = svpwmState.dutyV = svpwmState.dutyW = 0.0f;
    printf("[MCAL-PWM] EMERGENCY DISABLE - All PWM outputs OFF\n");
}

/**
 * @brief Demo function to show SVPWM in action
 */
void Pwm_EMotor_Demo(void) {
    printf("\n=== SVPWM Motor Control Demo ===\n");
    
    /* Simulate motor control sequence */
    for (float32 angle = 0; angle < 2*M_PI; angle += M_PI/6) {
        float32 vd_ref = 100.0f;  // Field voltage
        float32 vq_ref = 200.0f;  // Torque voltage
        
        Pwm_EMotor_SetSVPWM(vd_ref, vq_ref, angle);
    }
    
    printf("=== Demo Complete ===\n\n");
}
