/*
 * S32K312 Bootloader Test - x86 Simulation Version
 * This file tests bootloader functionality using mock peripherals
 */

#include "S32K312_Mock.h"
#include <stdio.h>
#include <stdbool.h>

/* Function declarations from bootloader config */
void S32K312_Clock_Init(void);
void S32K312_GPIO_Init(void);
void S32K312_LED_Red_On(void);
void S32K312_LED_Green_On(void);
void S32K312_LED_Blue_On(void);
void S32K312_LED_All_Off(void);
bool S32K312_Read_Boot_Pin(void);
bool S32K312_Validate_Application(void);
void S32K312_Jump_To_Application(void);

/* Mock implementation of bootloader functions */

void S32K312_Clock_Init(void)
{
    printf("[SIM] S32K312_Clock_Init: Configuring system clocks...\n");
    
    /* Mock FIRC enable */
    SCG->FIRCCSR |= SCG_FIRCCSR_FIRCEN_MASK;
    printf("[SIM]   - FIRC enabled\n");
    
    /* Mock clock switch */
    SCG->RCCR = SCG_RCCR_SCS(3) | SCG_RCCR_DIVCORE(1) | SCG_RCCR_DIVBUS(1);
    printf("[SIM]   - Clock source switched to FIRC\n");
    printf("[SIM]   - Core clock: 24 MHz, Bus clock: 24 MHz\n");
    
    printf("[SIM] Clock initialization completed\n");
}

void S32K312_GPIO_Init(void)
{
    printf("[SIM] S32K312_GPIO_Init: Configuring GPIO pins...\n");
    
    /* Mock GPIO clock enable */
    PCC->PCCn[PCC_PORTB_INDEX] = PCC_PCCn_CGC_MASK;
    PCC->PCCn[PCC_PORTC_INDEX] = PCC_PCCn_CGC_MASK;
    printf("[SIM]   - GPIO clocks enabled\n");
    
    /* Mock boot pin configuration (PTB0) */
    PORTB->PCR[0] = PORT_PCR_MUX(1) | PORT_PCR_PE_MASK | PORT_PCR_PS_MASK;
    PTB->PDDR &= ~(1U << 0);
    printf("[SIM]   - Boot pin (PTB0) configured as input with pull-up\n");
    
    /* Mock LED pin configuration (PTC28, PTC29, PTC30) */
    PORTC->PCR[28] = PORT_PCR_MUX(1);
    PORTC->PCR[29] = PORT_PCR_MUX(1);
    PORTC->PCR[30] = PORT_PCR_MUX(1);
    PTC->PDDR |= (1U << 28) | (1U << 29) | (1U << 30);
    printf("[SIM]   - LED pins (PTC28-30) configured as outputs\n");
    
    printf("[SIM] GPIO initialization completed\n");
}

void S32K312_LED_Red_On(void)
{
    PTC->PCOR = (1U << 29);
    printf("[SIM] Red LED ON\n");
}

void S32K312_LED_Green_On(void)
{
    PTC->PCOR = (1U << 28);
    printf("[SIM] Green LED ON\n");
}

void S32K312_LED_Blue_On(void)
{
    PTC->PCOR = (1U << 30);
    printf("[SIM] Blue LED ON\n");
}

void S32K312_LED_All_Off(void)
{
    PTC->PSOR = (1U << 28) | (1U << 29) | (1U << 30);
    printf("[SIM] All LEDs OFF\n");
}

bool S32K312_Read_Boot_Pin(void)
{
    /* Simulate boot pin not pressed (pulled high) */
    bool boot_pin_pressed = false;  /* Simulate button not pressed */
    printf("[SIM] Boot pin (SW2) state: %s\n", boot_pin_pressed ? "PRESSED" : "NOT PRESSED");
    return boot_pin_pressed;
}

bool S32K312_Validate_Application(void)
{
    printf("[SIM] Validating application at 0x%08X...\n", (unsigned int)APPLICATION_START_ADDR);
    
    /* Mock application validation */
    uint32_t mock_stack_pointer = 0x20010000;  /* Valid RAM address for S32K312 */
    uint32_t mock_reset_vector = 0x00010400;   /* Valid application address */
    
    printf("[SIM]   - Stack pointer: 0x%08X %s\n", 
           mock_stack_pointer, 
           (mock_stack_pointer >= 0x20000000 && mock_stack_pointer <= 0x20020000) ? "(Valid)" : "(Invalid)");
    
    printf("[SIM]   - Reset vector: 0x%08X %s\n", 
           mock_reset_vector, 
           (mock_reset_vector >= APPLICATION_START_ADDR) ? "(Valid)" : "(Invalid)");
    
    /* Simulate no valid application for bootloader demo */
    bool app_valid = false;
    printf("[SIM] Application validation: %s\n", app_valid ? "PASSED" : "FAILED");
    return app_valid;
}

void S32K312_Jump_To_Application(void)
{
    printf("[SIM] Preparing to jump to application...\n");
    
    uint32_t mock_stack_pointer = 0x20010000;
    uint32_t mock_reset_handler = 0x00010400;
    
    /* Disable all interrupts */
    __disable_irq();
    
    /* Reset systick */
    SysTick->CTRL = 0;
    SysTick->LOAD = 0;
    SysTick->VAL = 0;
    printf("[SIM]   - SysTick reset\n");
    
    /* Set vector table */
    SCB->VTOR = APPLICATION_START_ADDR;
    printf("[SIM]   - Vector table relocated to 0x%08X\n", (unsigned int)APPLICATION_START_ADDR);
    
    /* Set stack pointer */
    __set_MSP(mock_stack_pointer);
    
    printf("[SIM]   - Would jump to reset handler at 0x%08X\n", mock_reset_handler);
    printf("[SIM] Application jump simulation complete\n");
}

/* Main test function */
int main(void) 
{
    printf("==============================================\n");
    printf("S32K312 Bootloader Simulation Test\n");
    printf("==============================================\n\n");
    
    /* Test 1: System initialization */
    printf(">>> TEST 1: System Initialization\n");
    S32K312_Clock_Init();
    S32K312_GPIO_Init();
    printf("\n");
    
    /* Test 2: LED control */
    printf(">>> TEST 2: LED Control\n");
    S32K312_LED_All_Off();
    S32K312_LED_Red_On();
    S32K312_LED_Green_On();
    S32K312_LED_Blue_On();
    S32K312_LED_All_Off();
    printf("\n");
    
    /* Test 3: Boot pin detection */
    printf(">>> TEST 3: Boot Pin Detection\n");
    bool boot_pin = S32K312_Read_Boot_Pin();
    if (boot_pin) {
        printf("    Boot mode requested - staying in bootloader\n");
        S32K312_LED_Red_On();
    } else {
        printf("    Normal boot - checking for application\n");
        S32K312_LED_Blue_On();
    }
    printf("\n");
    
    /* Test 4: Application validation */
    printf(">>> TEST 4: Application Validation\n");
    bool app_valid = S32K312_Validate_Application();
    if (app_valid) {
        printf("    Valid application found - preparing jump\n");
        S32K312_LED_Green_On();
    } else {
        printf("    No valid application - staying in bootloader\n");
        S32K312_LED_Red_On();
    }
    printf("\n");
    
    /* Test 5: Application jump (simulation) */
    printf(">>> TEST 5: Application Jump\n");
    if (app_valid && !boot_pin) {
        S32K312_Jump_To_Application();
    } else {
        printf("    Staying in bootloader mode\n");
        S32K312_LED_Red_On();
    }
    printf("\n");
    
    /* Test 6: Bootloader behavior summary */
    printf(">>> BOOTLOADER BEHAVIOR SUMMARY\n");
    printf("    Boot pin pressed: %s\n", boot_pin ? "YES" : "NO");
    printf("    Application valid: %s\n", app_valid ? "YES" : "NO");
    
    if (boot_pin) {
        printf("    Action: Enter bootloader mode (forced)\n");
    } else if (app_valid) {
        printf("    Action: Jump to application\n");
    } else {
        printf("    Action: Enter bootloader mode (no app)\n");
    }
    
    printf("\n==============================================\n");
    printf("S32K312 Bootloader Simulation Complete!\n");
    printf("==============================================\n");
    
    return 0;
}