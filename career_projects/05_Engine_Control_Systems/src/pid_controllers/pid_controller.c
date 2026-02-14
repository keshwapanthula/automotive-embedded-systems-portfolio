/**
 * @file pid_controller.c
 * @brief Advanced PID Controller Implementation for Engine Control
 * @version 1.5
 * @date 2025
 * 
 * High-performance PID controller with anti-windup, derivative filtering,
 * and adaptive control features for automotive engine applications
 */

#include "pid_controller.h"
#include <math.h>

/**
 * @brief Initialize PID controller
 * @param pid Pointer to PID controller structure
 */
void PID_Initialize(pid_controller_t* pid)
{
    if (pid == NULL) return;
    
    /* Clear all internal states */
    pid->integral = 0.0f;
    pid->previous_error = 0.0f;
    pid->previous_derivative = 0.0f;
    pid->previous_output = 0.0f;
    
    /* Set defaults if not configured */
    if (pid->sample_time <= 0.0f) pid->sample_time = 0.01f; /* 10ms default */
    if (pid->derivative_filter_alpha <= 0.0f) pid->derivative_filter_alpha = 0.1f;
    
    pid->initialized = true;
    pid->first_run = true;
}

/**
 * @brief Update PID controller
 * @param pid Pointer to PID controller structure
 * @param setpoint Desired value
 * @param process_value Current measured value
 * @return Control output
 */
float PID_Update(pid_controller_t* pid, float setpoint, float process_value)
{
    float error, derivative, output;
    float proportional_term, integral_term, derivative_term;
    
    if (pid == NULL || !pid->initialized)
    {
        return 0.0f;
    }
    
    /* Calculate error */
    error = setpoint - process_value;
    
    /* Proportional term */
    proportional_term = pid->kp * error;
    
    /* Integral term with anti-windup */
    if (pid->integral_enabled)
    {
        pid->integral += error * pid->sample_time;
        
        /* Anti-windup: Limit integral term */
        float max_integral = (pid->output_max - proportional_term) / pid->ki;
        float min_integral = (pid->output_min - proportional_term) / pid->ki;
        
        if (pid->integral > max_integral) pid->integral = max_integral;
        if (pid->integral < min_integral) pid->integral = min_integral;
        
        integral_term = pid->ki * pid->integral;
    }
    else
    {
        integral_term = 0.0f;
        pid->integral = 0.0f;
    }
    
    /* Derivative term with filtering */
    if (pid->derivative_enabled && !pid->first_run)
    {
        /* Calculate raw derivative */
        derivative = (error - pid->previous_error) / pid->sample_time;
        
        /* Apply low-pass filter to reduce noise */
        pid->filtered_derivative = (pid->derivative_filter_alpha * derivative) + 
                                   ((1.0f - pid->derivative_filter_alpha) * pid->previous_derivative);
        
        derivative_term = pid->kd * pid->filtered_derivative;
        pid->previous_derivative = pid->filtered_derivative;
    }
    else
    {
        derivative_term = 0.0f;
        pid->filtered_derivative = 0.0f;
    }
    
    /* Calculate total output */
    output = proportional_term + integral_term + derivative_term;
    
    /* Apply output limits */
    if (output > pid->output_max) output = pid->output_max;
    if (output < pid->output_min) output = pid->output_min;
    
    /* Feed-forward term (if enabled) */
    if (pid->feedforward_enabled)
    {
        output += pid->feedforward_gain * setpoint;
    }
    
    /* Store values for next iteration */
    pid->previous_error = error;
    pid->previous_output = output;
    pid->first_run = false;
    
    /* Update performance metrics */
    PID_UpdateMetrics(pid, error, output);
    
    return output;
}

/**
 * @brief Reset PID controller
 * @param pid Pointer to PID controller structure
 */
void PID_Reset(pid_controller_t* pid)
{
    if (pid == NULL) return;
    
    pid->integral = 0.0f;
    pid->previous_error = 0.0f;
    pid->previous_derivative = 0.0f;
    pid->previous_output = 0.0f;
    pid->filtered_derivative = 0.0f;
    pid->first_run = true;
    
    /* Reset performance metrics */
    pid->metrics.total_error = 0.0f;
    pid->metrics.max_error = 0.0f;
    pid->metrics.settling_time = 0.0f;
    pid->metrics.overshoot = 0.0f;
    pid->metrics.steady_state_error = 0.0f;
}

/**
 * @brief Auto-tune PID parameters using Ziegler-Nichols method
 * @param pid Pointer to PID controller structure
 * @param ultimate_gain Ultimate gain value
 * @param ultimate_period Ultimate period value
 */
void PID_AutoTune(pid_controller_t* pid, float ultimate_gain, float ultimate_period)
{
    if (pid == NULL) return;
    
    /* Ziegler-Nichols tuning rules for PID controller */
    pid->kp = 0.6f * ultimate_gain;
    pid->ki = (2.0f * pid->kp) / ultimate_period;
    pid->kd = (pid->kp * ultimate_period) / 8.0f;
    
    PID_Reset(pid);
}

/**
 * @brief Update PID performance metrics
 * @param pid Pointer to PID controller structure
 * @param error Current error value
 * @param output Current output value
 */
static void PID_UpdateMetrics(pid_controller_t* pid, float error, float output)
{
    static uint32_t sample_count = 0;
    
    /* Update total error for IAE calculation */
    pid->metrics.total_error += fabsf(error);
    
    /* Track maximum error */
    if (fabsf(error) > pid->metrics.max_error)
    {
        pid->metrics.max_error = fabsf(error);
    }
    
    /* Calculate steady-state error (average over recent samples) */
    static float error_sum = 0.0f;
    static const uint32_t STEADY_STATE_SAMPLES = 100;
    
    error_sum += error;
    sample_count++;
    
    if (sample_count >= STEADY_STATE_SAMPLES)
    {
        pid->metrics.steady_state_error = error_sum / STEADY_STATE_SAMPLES;
        error_sum = 0.0f;
        sample_count = 0;
    }
}