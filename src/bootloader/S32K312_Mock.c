/*
 * Mock S32K312 peripheral instances for x86 simulation
 */

#include "S32K312_Mock.h"

/* Create mock peripheral instances */
static SCG_Type mock_scg = {0};
static SCB_Type mock_scb = {0};
static SysTick_Type mock_systick = {0};
static PCC_Type mock_pcc = {0};
static GPIO_Type mock_gpiob = {0};
static GPIO_Type mock_gpioc = {0};
static PORT_Type mock_portb = {0};
static PORT_Type mock_portc = {0};

/* Export peripheral instances */
SCG_Type* const SCG = &mock_scg;
SCB_Type* const SCB = &mock_scb;
SysTick_Type* const SysTick = &mock_systick;
PCC_Type* const PCC = &mock_pcc;
GPIO_Type* const GPIOB = &mock_gpiob;
GPIO_Type* const GPIOC = &mock_gpioc;
PORT_Type* const PORTB = &mock_portb;
PORT_Type* const PORTC = &mock_portc;
GPIO_Type* const PTB = &mock_gpiob;    /* Alias for compatibility */
GPIO_Type* const PTC = &mock_gpioc;    /* Alias for compatibility */

/* Constructor to initialize simulation */
static void __attribute__((constructor)) mock_init(void) {
    printf("[SIMULATION] S32K312 Mock peripherals initialized\n");
    
    /* Initialize mock registers with reasonable defaults */
    mock_scg.FIRCCSR = SCG_FIRCCSR_FIRCVLD_MASK;  /* FIRC valid */
    mock_scg.CSR = SCG_CSR_SCS(3);               /* FIRC selected */
    
    printf("[SIMULATION] Ready for bootloader testing\n");
}