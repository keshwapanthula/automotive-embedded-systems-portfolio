/**
 * @file light_sensor.h
 * @brief Light Sensor Module Header
 * @version 4.0
 * @date 2025
 * 
 * Gentex Corporation - Light Sensor Interface
 */

#ifndef LIGHT_SENSOR_H
#define LIGHT_SENSOR_H

#include "Std_Types.h"
#include "safety_critical_mirror.h"

/* Function prototypes */
mirror_result_t LightSensor_Initialize(void);
mirror_result_t LightSensor_ReadDualSensors(light_sensor_data_t* data);
mirror_result_t LightSensor_ReadSingleSensor(light_sensor_data_t* data);
boolean LightSensor_ValidatePlausibility(const light_sensor_data_t* data);
boolean LightSensor_TestRedundancy(void);
boolean LightSensor_VerifyRange(uint32 max_range_lux);

#endif /* LIGHT_SENSOR_H */