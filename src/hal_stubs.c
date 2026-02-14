/**
 * @file hal_stubs.c
 * @brief Hardware Abstraction Layer Stubs
 * @version 1.0
 * @date 2025
 * 
 * HAL function stubs for portfolio demonstration
 * In production, these would be implemented for target hardware
 */

#include "Std_Types.h"
#include "safety_critical_mirror.h"
#include "system_diagnostics.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

/* Global variables for simulation */
static uint32 g_system_time_ms = 0;
static uint16 g_main_voltage = 12000; /* 12V in millivolts */
static sint16 g_temperature = 25;     /* 25°C */

/**
 * @brief Get system time in milliseconds
 * @return Current system time in ms
 */
uint32 HAL_GetTimeMs(void)
{
    static uint32 base_time = 0;
    if (base_time == 0)
    {
        base_time = (uint32)time(NULL) * 1000;
    }
    return base_time + (g_system_time_ms++);
}

/**
 * @brief Initialize HAL with self-test
 * @return MIRROR_OK on success
 */
mirror_result_t HAL_InitializeWithSelfTest(void)
{
    printf(\"HAL: Initializing hardware abstraction layer...\\n\");
    printf(\"HAL: Self-test completed successfully\\n\");
    return MIRROR_OK;
}

/**
 * @brief Refresh hardware watchdog
 */
void HAL_RefreshWatchdog(void)
{
    /* Watchdog refresh simulation */
    static uint32 refresh_count = 0;
    refresh_count++;
    if ((refresh_count % 1000) == 0)
    {
        printf(\"HAL: Watchdog refreshed (%lu times)\\n\", refresh_count);
    }
}

/**
 * @brief Enable memory protection for safety-critical data
 * @param data_ptr Pointer to data to protect
 * @param size Size of data in bytes
 */
void HAL_EnableMemoryProtection(const void* data_ptr, uint32 size)
{
    printf(\"HAL: Memory protection enabled for %lu bytes at %p\\n\", size, data_ptr);
}

/**
 * @brief Read main supply voltage
 * @return Voltage in millivolts
 */
uint16 HAL_ReadMainSupplyVoltage(void)
{
    /* Simulate voltage variation ±0.5V */
    sint16 variation = (rand() % 1000) - 500;
    return g_main_voltage + variation;
}

/**
 * @brief Read 5V auxiliary supply voltage
 * @return Voltage in millivolts
 */
uint16 HAL_ReadAux5VSupply(void)
{
    /* Simulate 5V supply with ±2% tolerance */
    sint16 variation = (rand() % 200) - 100;
    return 5000 + variation;
}

/**
 * @brief Read 3.3V auxiliary supply voltage
 * @return Voltage in millivolts
 */
uint16 HAL_ReadAux3V3Supply(void)
{
    /* Simulate 3.3V supply with ±3% tolerance */
    sint16 variation = (rand() % 200) - 100;
    return 3300 + variation;
}

/**
 * @brief Read internal temperature sensor
 * @return Temperature in degrees Celsius
 */
sint16 HAL_ReadInternalTemperature(void)
{
    /* Simulate temperature variation ±5°C */
    sint16 variation = (rand() % 10) - 5;
    return g_temperature + variation;
}

/**
 * @brief Read ambient temperature sensor
 * @return Temperature in degrees Celsius
 */
sint16 HAL_ReadAmbientTemperature(void)
{
    /* Simulate ambient temperature */
    return g_temperature + (rand() % 20) - 10;
}

/**
 * @brief Reset system timing
 */
void HAL_ResetSystemTiming(void)
{
    printf(\"HAL: System timing reset\\n\");
    g_system_time_ms = 0;
}

/**
 * @brief Disable non-critical functions
 */
void HAL_DisableNonCriticalFunctions(void)
{
    printf(\"HAL: Non-critical functions disabled\\n\");
}

/**
 * @brief Set emergency dimming level
 * @param level Emergency dimming level
 */
void HAL_SetEmergencyDimming(dimming_level_t level)
{
    printf(\"HAL: Emergency dimming set to %u\\n\", level);
}

/**
 * @brief Store critical fault record in non-volatile memory
 * @param record Critical fault record to store
 */
void HAL_StoreCriticalFaultRecord(const critical_fault_record_t* record)
{
    if (record != NULL)
    {
        printf("HAL: Critical fault stored - Code: %d, Time: %lu\n", 
               (int)record->fault_code, record->timestamp);
    }
}

/**
 * @brief Store emergency record in non-volatile memory
 * @param record Emergency event record to store
 */
void HAL_StoreEmergencyRecord(const emergency_event_record_t* record)
{
    if (record != NULL)
    {
        printf("HAL: Emergency event stored - Code: %d, Time: %lu\n", 
               (int)record->fault_code, record->timestamp);
    }
}

/* Placeholder implementations for missing functions that are referenced */

/**
 * @brief Simple implementation of memset for environments without stdlib
 */
void* memset(void* s, int c, size_t n)
{
    unsigned char* p = (unsigned char*)s;
    while(n--) {
        *p++ = (unsigned char)c;
    }
    return s;
}

/**
 * @brief Simple implementation of memcpy for environments without stdlib  
 */
void* memcpy(void* dest, const void* src, size_t n)
{
    unsigned char* d = (unsigned char*)dest;
    const unsigned char* s = (const unsigned char*)src;
    while(n--) {
        *d++ = *s++;
    }
    return dest;
}

/**
 * @brief Simple implementation of abs function
 */
int abs(int x)
{
    return (x < 0) ? -x : x;
}