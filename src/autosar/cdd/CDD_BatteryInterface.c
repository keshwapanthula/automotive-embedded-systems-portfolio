/**
 * @file CDD_BatteryInterface.c
 * @brief Battery Interface CDD Implementation
 */

#include "CDD_BatteryInterface.h"
#include "../mcal/gpio/Gpio.h"
#include "../mcal/adc/Adc.h"
#include <string.h>

static CDD_BatteryInterfaceStatus CDD_BatteryStatus;
static boolean CDD_BatteryInitialized = FALSE;

#define PRECHARGE_TIMEOUT_MS        (5000U)
#define PRECHARGE_VOLTAGE_THRESHOLD (0.95f)  /* 95% of pack voltage */
#define MIN_ISOLATION_RESISTANCE    (100U)    /* kOhm */

void CDD_BatteryInterface_Init(void) {
    Gpio_ConfigType gpioConfig;
    
    /* Configure contactor control pins */
    gpioConfig.Port = GPIO_PORT_A;
    gpioConfig.Pin = 0;  /* Precharge */
    gpioConfig.Mode = GPIO_MODE_OUTPUT;
    gpioConfig.Pull = GPIO_PULL_NONE;
    gpioConfig.Speed = GPIO_SPEED_LOW;
    gpioConfig.InitialLevel = GPIO_PIN_LOW;
    Gpio_Init(&gpioConfig);
    
    gpioConfig.Pin = 1;  /* Positive */
    Gpio_Init(&gpioConfig);
    
    gpioConfig.Pin = 2;  /* Negative */
    Gpio_Init(&gpioConfig);
    
    /* Initialize status */
    memset(&CDD_BatteryStatus, 0, sizeof(CDD_BatteryStatus));
    CDD_BatteryStatus.PrechargeContactor = CDD_CONTACTOR_OPEN;
    CDD_BatteryStatus.PositiveContactor = CDD_CONTACTOR_OPEN;
    CDD_BatteryStatus.NegativeContactor = CDD_CONTACTOR_OPEN;
    CDD_BatteryStatus.Isolation.ResistancePositive_kOhm = 500;
    CDD_BatteryStatus.Isolation.ResistanceNegative_kOhm = 500;
    
    CDD_BatteryInitialized = TRUE;
}

void CDD_BatteryInterface_MainFunction(void) {
    static uint32 prechargeTimer = 0;
    Adc_ValueType adcValue;
    
    if (!CDD_BatteryInitialized) {
        return;
    }
    
    /* Check precharge status */
    if (CDD_BatteryStatus.PrechargeContactor == CDD_CONTACTOR_PRECHARGE) {
        Adc_ReadChannel(ADC_CHANNEL_BATTERY_VOLTAGE, &adcValue);
        CDD_BatteryStatus.PrechargeVoltage = Adc_ConvertToVoltage(adcValue);
        
        prechargeTimer += 10;  /* Assuming 10ms cycle */
        
        /* Check if precharge complete */
        if (CDD_BatteryStatus.PrechargeVoltage > (400.0f * PRECHARGE_VOLTAGE_THRESHOLD)) {
            CDD_BatteryStatus.PrechargeComplete = TRUE;
        }
        
        /* Timeout check */
        if (prechargeTimer > PRECHARGE_TIMEOUT_MS) {
            CDD_BatteryInterface_OpenAllContactors();
            /* Report fault */
        }
    }
    
    /* Periodic isolation check */
    CDD_BatteryInterface_CheckIsolation();
    
    /* Contactor weld detection */
    if (CDD_BatteryStatus.PositiveContactor == CDD_CONTACTOR_CLOSED ||
        CDD_BatteryStatus.NegativeContactor == CDD_CONTACTOR_CLOSED) {
        CDD_BatteryInterface_CheckContactorWeld();
    }
}

Std_ReturnType CDD_BatteryInterface_StartPrecharge(void) {
    if (!CDD_BatteryInitialized) {
        return E_NOT_OK;
    }
    
    /* Check isolation before precharge */
    if (!CDD_BatteryInterface_CheckIsolation()) {
        return E_NOT_OK;  /* Isolation fault */
    }
    
    /* Close negative contactor first */
    Gpio_WriteChannel(GPIO_PORT_A, 2, GPIO_PIN_HIGH);
    CDD_BatteryStatus.NegativeContactor = CDD_CONTACTOR_CLOSED;
    
    /* Close precharge contactor */
    Gpio_WriteChannel(GPIO_PORT_A, 0, GPIO_PIN_HIGH);
    CDD_BatteryStatus.PrechargeContactor = CDD_CONTACTOR_PRECHARGE;
    CDD_BatteryStatus.PrechargeComplete = FALSE;
    
    CDD_BatteryStatus.ContactorSwitchCount++;
    
    return E_OK;
}

Std_ReturnType CDD_BatteryInterface_CloseMainContactors(void) {
    if (!CDD_BatteryInitialized) {
        return E_NOT_OK;
    }
    
    /* Verify precharge is complete */
    if (!CDD_BatteryStatus.PrechargeComplete) {
        return E_NOT_OK;
    }
    
    /* Close positive main contactor */
    Gpio_WriteChannel(GPIO_PORT_A, 1, GPIO_PIN_HIGH);
    CDD_BatteryStatus.PositiveContactor = CDD_CONTACTOR_CLOSED;
    
    /* Small delay for settling */
    /* In real system: use hardware timer */
    
    /* Open precharge contactor */
    Gpio_WriteChannel(GPIO_PORT_A, 0, GPIO_PIN_LOW);
    CDD_BatteryStatus.PrechargeContactor = CDD_CONTACTOR_OPEN;
    
    CDD_BatteryStatus.ContactorSwitchCount++;
    
    return E_OK;
}

Std_ReturnType CDD_BatteryInterface_OpenAllContactors(void) {
    if (!CDD_BatteryInitialized) {
        return E_NOT_OK;
    }
    
    /* Open all contactors */
    Gpio_WriteChannel(GPIO_PORT_A, 0, GPIO_PIN_LOW);
    Gpio_WriteChannel(GPIO_PORT_A, 1, GPIO_PIN_LOW);
    Gpio_WriteChannel(GPIO_PORT_A, 2, GPIO_PIN_LOW);
    
    CDD_BatteryStatus.PrechargeContactor = CDD_CONTACTOR_OPEN;
    CDD_BatteryStatus.PositiveContactor = CDD_CONTACTOR_OPEN;
    CDD_BatteryStatus.NegativeContactor = CDD_CONTACTOR_OPEN;
    CDD_BatteryStatus.PrechargeComplete = FALSE;
    
    CDD_BatteryStatus.ContactorSwitchCount++;
    
    return E_OK;
}

Std_ReturnType CDD_BatteryInterface_EmergencyDisconnect(void) {
    /* Immediate disconnect - no checks */
    Gpio_WriteChannel(GPIO_PORT_A, 0, GPIO_PIN_LOW);
    Gpio_WriteChannel(GPIO_PORT_A, 1, GPIO_PIN_LOW);
    Gpio_WriteChannel(GPIO_PORT_A, 2, GPIO_PIN_LOW);
    
    CDD_BatteryStatus.PrechargeContactor = CDD_CONTACTOR_OPEN;
    CDD_BatteryStatus.PositiveContactor = CDD_CONTACTOR_OPEN;
    CDD_BatteryStatus.NegativeContactor = CDD_CONTACTOR_OPEN;
    
    return E_OK;
}

void CDD_BatteryInterface_GetStatus(CDD_BatteryInterfaceStatus* Status) {
    if (Status != NULL) {
        memcpy(Status, &CDD_BatteryStatus, sizeof(CDD_BatteryInterfaceStatus));
    }
}

boolean CDD_BatteryInterface_CheckContactorWeld(void) {
    Adc_ValueType adcValue;
    float32 voltage;
    
    /* Read voltage when contactors should be open */
    Adc_ReadChannel(ADC_CHANNEL_BATTERY_VOLTAGE, &adcValue);
    voltage = Adc_ConvertToVoltage(adcValue);
    
    /* If voltage present when contactors open = welded */
    if (CDD_BatteryStatus.PositiveContactor == CDD_CONTACTOR_OPEN &&
        voltage > 10.0f) {
        CDD_BatteryStatus.PositiveContactor = CDD_CONTACTOR_WELDED;
        return FALSE;
    }
    
    return TRUE;
}

boolean CDD_BatteryInterface_CheckIsolation(void) {
    /* Simulated isolation measurement */
    /* In real system: Use ISO1642 or similar chip via SPI */
    
    CDD_BatteryStatus.Isolation.ResistancePositive_kOhm = 500;  /* Simulated */
    CDD_BatteryStatus.Isolation.ResistanceNegative_kOhm = 500;
    
    if (CDD_BatteryStatus.Isolation.ResistancePositive_kOhm < MIN_ISOLATION_RESISTANCE ||
        CDD_BatteryStatus.Isolation.ResistanceNegative_kOhm < MIN_ISOLATION_RESISTANCE) {
        CDD_BatteryStatus.Isolation.IsolationFault = TRUE;
        return FALSE;
    }
    
    CDD_BatteryStatus.Isolation.IsolationFault = FALSE;
    return TRUE;
}
