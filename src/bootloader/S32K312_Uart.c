/**
 * @file S32K312_Uart.c
 * @brief LPUART Driver Implementation for S32K312
 * @details Provides UART communication for bootloader
 */

#include "S32K312_Uart.h"
#include "S32K312_Bootloader_Config.h"
#include <stddef.h>

/*==================================================================================================
*                                    INTERNAL VARIABLES
==================================================================================================*/

/** Simple tick counter for timeouts (incremented every ~1ms) */
static volatile uint32 S32K312_TickCounter = 0;

/*==================================================================================================
*                                    PERIPHERAL REGISTER ACCESS
==================================================================================================*/

/** PORT Register Map */
typedef struct {
    volatile uint32 PCR[32];    /* Pin Control Registers */
} PORT_Type;

#define PORTA ((PORT_Type*)0x40049000UL)
#define PORTD ((PORT_Type*)0x4004C000UL)

/** GPIO Register Map */
typedef struct {
    volatile uint32 PDOR;       /* Port Data Output Register */
    volatile uint32 PSOR;       /* Port Set Output Register */
    volatile uint32 PCOR;       /* Port Clear Output Register */
    volatile uint32 PTOR;       /* Port Toggle Output Register */
    volatile uint32 PDIR;       /* Port Data Input Register */
    volatile uint32 PDDR;       /* Port Data Direction Register */
} GPIO_Type;

#define GPIOA ((GPIO_Type*)0x400FF000UL)
#define GPIOD ((GPIO_Type*)0x400FF0C0UL)

/** PCC Register Map (Peripheral Clock Control) */
typedef struct {
    volatile uint32 PCC_REGS[256];
} PCC_Type;

#define PCC ((PCC_Type*)0x40065000UL)

#define PCC_LPUART1_INDEX   (44U)
#define PCC_PORTA_INDEX     (118U)
#define PCC_PORTD_INDEX     (121U)

#define PCC_CGC_MASK        (0x40000000UL)  /* Clock Gate Control */
#define PCC_PCS_MASK        (0x07000000UL)  /* Peripheral Clock Source */
#define PCC_PCS_SHIFT       (24U)

/** PORT PCR Bits */
#define PORT_PCR_MUX_MASK   (0x00000700UL)
#define PORT_PCR_MUX_SHIFT  (8U)

/*==================================================================================================
*                                    INITIALIZATION
==================================================================================================*/

Std_ReturnType S32K312_Uart_Init(uint32 BaudRate)
{
    uint32 sbr, osr;
    uint32 baudDiff, calculatedBaud;
    uint32 baud;
    
    /* Enable clock for PORTA (UART pins) */
    PCC->PCC_REGS[PCC_PORTA_INDEX] = PCC_CGC_MASK;
    
    /* Enable clock for LPUART1 (use FIRC 48MHz as clock source) */
    PCC->PCC_REGS[PCC_LPUART1_INDEX] = 0;  /* Disable first */
    PCC->PCC_REGS[PCC_LPUART1_INDEX] = (3UL << PCC_PCS_SHIFT) | PCC_CGC_MASK;  /* PCS=3 (FIRC), CGC=1 */
    
    /* Configure PTA2 as LPUART1_TX (ALT6) */
    PORTA->PCR[BL_UART_TX_PIN] = (BL_UART_TX_MUX << PORT_PCR_MUX_SHIFT);
    
    /* Configure PTA3 as LPUART1_RX (ALT6) */
    PORTA->PCR[BL_UART_RX_PIN] = (BL_UART_RX_MUX << PORT_PCR_MUX_SHIFT);
    
    /* Disable LPUART before configuration */
    LPUART1->CTRL = 0;
    
    /* Calculate baud rate settings */
    /* Formula: BaudRate = Clock / ((OSR+1) * SBR) */
    /* Clock = 48 MHz (FIRC), Target = 115200 baud */
    
    osr = 15;  /* Oversampling ratio = 16 (OSR+1) */
    sbr = S32K312_FIRC_FREQ_HZ / ((osr + 1) * BaudRate);
    
    /* Calculate actual baud rate achieved */
    calculatedBaud = S32K312_FIRC_FREQ_HZ / ((osr + 1) * sbr);
    
    /* Check if baud rate is acceptable (within 3% error) */
    if(calculatedBaud > BaudRate) {
        baudDiff = calculatedBaud - BaudRate;
    } else {
        baudDiff = BaudRate - calculatedBaud;
    }
    
    if((baudDiff * 100) > (BaudRate * 3)) {
        return E_NOT_OK;  /* Baud rate error too high */
    }
    
    /* Configure baud rate register */
    baud = LPUART1->BAUD;
    baud &= ~(LPUART_BAUD_SBR_MASK | LPUART_BAUD_OSR_MASK);
    baud |= (sbr & LPUART_BAUD_SBR_MASK);
    baud |= ((osr << LPUART_BAUD_OSR_SHIFT) & LPUART_BAUD_OSR_MASK);
    LPUART1->BAUD = baud;
    
    /* Enable transmitter and receiver */
    LPUART1->CTRL = LPUART_CTRL_TE_MASK | LPUART_CTRL_RE_MASK;
    
    /* Reset tick counter */
    S32K312_TickCounter = 0;
    
    return E_OK;
}

void S32K312_Uart_DeInit(void)
{
    /* Disable transmitter and receiver */
    LPUART1->CTRL = 0;
    
    /* Disable LPUART1 clock */
    PCC->PCC_REGS[PCC_LPUART1_INDEX] = 0;
}

/*==================================================================================================
*                                    TRANSMIT FUNCTIONS
==================================================================================================*/

Std_ReturnType S32K312_Uart_SendByte(uint8 Data)
{
    uint32 timeout = 0;
    
    /* Wait for transmit data register empty */
    while((LPUART1->STAT & LPUART_STAT_TDRE_MASK) == 0) {
        timeout++;
        if(timeout > 100000UL) {
            return E_NOT_OK;  /* Timeout */
        }
    }
    
    /* Send data */
    LPUART1->DATA = Data;
    
    return E_OK;
}

Std_ReturnType S32K312_Uart_SendBuffer(const uint8* Buffer, uint16 Length)
{
    uint16 i;
    
    if(Buffer == NULL) {
        return E_NOT_OK;
    }
    
    for(i = 0; i < Length; i++) {
        if(S32K312_Uart_SendByte(Buffer[i]) != E_OK) {
            return E_NOT_OK;
        }
    }
    
    return E_OK;
}

/*==================================================================================================
*                                    RECEIVE FUNCTIONS
==================================================================================================*/

Std_ReturnType S32K312_Uart_ReceiveByte(uint8* Data, uint32 TimeoutMs)
{
    uint32 startTick;
    
    if(Data == NULL) {
        return E_NOT_OK;
    }
    
    startTick = S32K312_TickCounter;
    
    /* Wait for receive data register full */
    while((LPUART1->STAT & LPUART_STAT_RDRF_MASK) == 0) {
        /* Check timeout */
        if((S32K312_TickCounter - startTick) > TimeoutMs) {
            return E_NOT_OK;  /* Timeout */
        }
        
        /* Increment tick counter (simple delay-based increment) */
        for(volatile uint32 i = 0; i < 1000; i++);
        S32K312_TickCounter++;
    }
    
    /* Read data */
    *Data = (uint8)(LPUART1->DATA & 0xFFU);
    
    /* Clear error flags */
    if(LPUART1->STAT & (LPUART_STAT_OR_MASK | LPUART_STAT_FE_MASK | LPUART_STAT_PF_MASK)) {
        LPUART1->STAT |= (LPUART_STAT_OR_MASK | LPUART_STAT_FE_MASK | LPUART_STAT_PF_MASK);
    }
    
    return E_OK;
}

Std_ReturnType S32K312_Uart_ReceiveBuffer(uint8* Buffer, uint16 Length, uint32 TimeoutMs)
{
    uint16 i;
    
    if(Buffer == NULL) {
        return E_NOT_OK;
    }
    
    for(i = 0; i < Length; i++) {
        if(S32K312_Uart_ReceiveByte(&Buffer[i], TimeoutMs) != E_OK) {
            return E_NOT_OK;
        }
    }
    
    return E_OK;
}

/*==================================================================================================
*                                    STATUS FUNCTIONS
==================================================================================================*/

boolean S32K312_Uart_IsDataAvailable(void)
{
    return ((LPUART1->STAT & LPUART_STAT_RDRF_MASK) != 0) ? TRUE : FALSE;
}

boolean S32K312_Uart_IsTxReady(void)
{
    return ((LPUART1->STAT & LPUART_STAT_TDRE_MASK) != 0) ? TRUE : FALSE;
}

void S32K312_Uart_FlushRx(void)
{
    volatile uint32 dummy;
    
    /* Read all available data to clear receive buffer */
    while((LPUART1->STAT & LPUART_STAT_RDRF_MASK) != 0) {
        dummy = LPUART1->DATA;
    }
    
    /* Clear error flags */
    LPUART1->STAT |= (LPUART_STAT_OR_MASK | LPUART_STAT_FE_MASK | LPUART_STAT_PF_MASK);
    
    (void)dummy;  /* Avoid unused variable warning */
}

uint32 S32K312_Uart_GetTick(void)
{
    return S32K312_TickCounter;
}

/*==================================================================================================
*                                    HARDWARE INITIALIZATION HELPERS
==================================================================================================*/

void S32K312_Bootloader_Init(void)
{
    /* Enable clock for PORTD (LED) */
    PCC->PCC_REGS[PCC_PORTD_INDEX] = PCC_CGC_MASK;
    
    /* Configure PTD15 (Red LED) as GPIO output */
    PORTD->PCR[BL_LED_RED_PIN] = (1UL << PORT_PCR_MUX_SHIFT);  /* ALT1 = GPIO */
    GPIOD->PDDR |= (1UL << BL_LED_RED_PIN);  /* Output */
    GPIOD->PSOR = (1UL << BL_LED_RED_PIN);   /* Turn off (active low) */
    
    /* Configure PTD16 (Green LED) as GPIO output */
    PORTD->PCR[BL_LED_GREEN_PIN] = (1UL << PORT_PCR_MUX_SHIFT);
    GPIOD->PDDR |= (1UL << BL_LED_GREEN_PIN);
    GPIOD->PSOR = (1UL << BL_LED_GREEN_PIN);
    
    /* Configure PTD0 (Blue LED) as GPIO output */
    PORTD->PCR[BL_LED_BLUE_PIN] = (1UL << PORT_PCR_MUX_SHIFT);
    GPIOD->PDDR |= (1UL << BL_LED_BLUE_PIN);
    GPIOD->PSOR = (1UL << BL_LED_BLUE_PIN);
    
    /* Initialize UART */
    (void)S32K312_Uart_Init(BL_UART_BAUD_RATE);
}

boolean S32K312_CheckBootPin(void)
{
    /* Read boot pin state */
    /* Note: Configure pin as input with pull-up before reading */
    PORTD->PCR[BL_BOOT_PIN] = (1UL << PORT_PCR_MUX_SHIFT) | 0x03;  /* GPIO + Pull-up */
    GPIOD->PDDR &= ~(1UL << BL_BOOT_PIN);  /* Input */
    
    /* Small delay for pin to settle */
    for(volatile uint32 i = 0; i < 10000; i++);
    
    /* Read pin state */
    uint32 pinState = (GPIOD->PDIR >> BL_BOOT_PIN) & 0x01U;
    
    /* Return TRUE if active (LOW for this board) */
    return (pinState == BL_BOOT_PIN_ACTIVE_STATE) ? TRUE : FALSE;
}

void S32K312_SetLED(boolean Red, boolean Green, boolean Blue)
{
    /* LEDs are active LOW on S32K312MINI-EVB */
    if(Red == TRUE) {
        GPIOD->PCOR = (1UL << BL_LED_RED_PIN);  /* Clear = ON */
    } else {
        GPIOD->PSOR = (1UL << BL_LED_RED_PIN);  /* Set = OFF */
    }
    
    if(Green == TRUE) {
        GPIOD->PCOR = (1UL << BL_LED_GREEN_PIN);
    } else {
        GPIOD->PSOR = (1UL << BL_LED_GREEN_PIN);
    }
    
    if(Blue == TRUE) {
        GPIOD->PCOR = (1UL << BL_LED_BLUE_PIN);
    } else {
        GPIOD->PSOR = (1UL << BL_LED_BLUE_PIN);
    }
}

uint32 S32K312_GetChipID(void)
{
    /* Return S32K312 chip ID */
    return S32K312_CHIP_ID;
}

void S32K312_Clock_Init(void)
{
    /* For bootloader, we'll use FIRC (48 MHz) directly */
    /* Production code should configure PLL for 160 MHz */
    /* This keeps bootloader simple and fast to initialize */
    
    /* FIRC is enabled by default after reset */
    /* No additional clock configuration needed for bootloader */
}
