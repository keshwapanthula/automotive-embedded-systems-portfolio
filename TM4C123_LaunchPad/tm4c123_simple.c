/*
 * TM4C123GXL LaunchPad - Simple Test (No TivaWare Required)
 * Direct register access for immediate hardware testing
 * 
 * Features:
 * - Basic GPIO LED control
 * - Simple UART output
 * - Hardware validation
 * 
 * Hardware: EK-TM4C123GXL LaunchPad
 * MCU: TM4C123GH6PM (ARM Cortex-M4F @ 80MHz)
 */

#include <stdint.h>

/* TM4C123 Register Definitions */
#define SYSCTL_BASE             0x400FE000
#define SYSCTL_RCGCGPIO         (*(volatile uint32_t *)(SYSCTL_BASE + 0x608))
#define SYSCTL_RCGCUART         (*(volatile uint32_t *)(SYSCTL_BASE + 0x618))

#define GPIO_PORTF_BASE         0x40025000
#define GPIO_PORTA_BASE         0x40004000

/* GPIO registers */
#define GPIO_PORTF_DATA         (*(volatile uint32_t *)(GPIO_PORTF_BASE + 0x3FC))
#define GPIO_PORTF_DIR          (*(volatile uint32_t *)(GPIO_PORTF_BASE + 0x400))
#define GPIO_PORTF_DEN          (*(volatile uint32_t *)(GPIO_PORTF_BASE + 0x51C))
#define GPIO_PORTF_LOCK         (*(volatile uint32_t *)(GPIO_PORTF_BASE + 0x520))
#define GPIO_PORTF_CR           (*(volatile uint32_t *)(GPIO_PORTF_BASE + 0x524))
#define GPIO_PORTF_PUR          (*(volatile uint32_t *)(GPIO_PORTF_BASE + 0x510))

#define GPIO_PORTA_AFSEL        (*(volatile uint32_t *)(GPIO_PORTA_BASE + 0x420))
#define GPIO_PORTA_DEN          (*(volatile uint32_t *)(GPIO_PORTA_BASE + 0x51C))
#define GPIO_PORTA_PCTL         (*(volatile uint32_t *)(GPIO_PORTA_BASE + 0x52C))

/* UART0 registers */
#define UART0_BASE              0x4000C000
#define UART0_DR                (*(volatile uint32_t *)(UART0_BASE + 0x000))
#define UART0_FR                (*(volatile uint32_t *)(UART0_BASE + 0x018))
#define UART0_IBRD              (*(volatile uint32_t *)(UART0_BASE + 0x024))
#define UART0_FBRD              (*(volatile uint32_t *)(UART0_BASE + 0x028))
#define UART0_LCRH              (*(volatile uint32_t *)(UART0_BASE + 0x02C))
#define UART0_CTL               (*(volatile uint32_t *)(UART0_BASE + 0x030))
#define UART0_CC                (*(volatile uint32_t *)(UART0_BASE + 0xFC8))

/* LED pin definitions */
#define RED_LED     (1 << 1)    /* PF1 */
#define BLUE_LED    (1 << 2)    /* PF2 */
#define GREEN_LED   (1 << 3)    /* PF3 */
#define SW1         (1 << 4)    /* PF4 */
#define SW2         (1 << 0)    /* PF0 */

/* System clock (16 MHz default) */
#define SYSTEM_CLOCK    16000000

/* Function prototypes */
void SystemInit(void);
void GPIO_Init(void);
void UART_Init(void);
void UART_SendChar(char c);
void UART_SendString(const char* str);
void LED_Control(uint8_t red, uint8_t green, uint8_t blue);
void delay_ms(uint32_t ms);

/* Simple delay function */
void delay_ms(uint32_t ms)
{
    volatile uint32_t count = (SYSTEM_CLOCK / 3000) * ms;
    while (count--) {
        __asm volatile ("nop");
    }
}

/* System initialization */
void SystemInit(void)
{
    /* Using 16 MHz internal oscillator for simplicity */
    /* No PLL configuration in this simple version */
}

/* GPIO initialization */
void GPIO_Init(void)
{
    /* Enable GPIO Port F clock */
    SYSCTL_RCGCGPIO |= (1 << 5);  /* Port F */
    while ((SYSCTL_RCGCGPIO & (1 << 5)) == 0) {} /* Wait for clock to stabilize */
    
    /* Unlock PF0 (SW2) - special case for TM4C123 */
    GPIO_PORTF_LOCK = 0x4C4F434B;  /* Magic unlock key */
    GPIO_PORTF_CR |= SW2;          /* Allow changes to PF0 */
    GPIO_PORTF_LOCK = 0;           /* Lock again */
    
    /* Configure LEDs as outputs */
    GPIO_PORTF_DIR |= (RED_LED | BLUE_LED | GREEN_LED);
    
    /* Configure switches as inputs */
    GPIO_PORTF_DIR &= ~(SW1 | SW2);
    
    /* Enable pull-ups on switches */
    GPIO_PORTF_PUR |= (SW1 | SW2);
    
    /* Enable digital function for all pins */
    GPIO_PORTF_DEN |= (RED_LED | BLUE_LED | GREEN_LED | SW1 | SW2);
    
    /* Turn off all LEDs initially */
    GPIO_PORTF_DATA &= ~(RED_LED | BLUE_LED | GREEN_LED);
}

/* UART initialization */
void UART_Init(void)
{
    /* Enable UART0 and GPIO Port A clocks */
    SYSCTL_RCGCUART |= (1 << 0);  /* UART0 */
    SYSCTL_RCGCGPIO |= (1 << 0);  /* Port A */
    
    /* Wait for clocks to stabilize */
    while ((SYSCTL_RCGCUART & (1 << 0)) == 0) {}
    while ((SYSCTL_RCGCGPIO & (1 << 0)) == 0) {}
    
    /* Configure PA0 (RX) and PA1 (TX) for UART */
    GPIO_PORTA_AFSEL |= (1 << 0) | (1 << 1);  /* Enable alternate function */
    GPIO_PORTA_PCTL |= (1 << 0) | (1 << 4);   /* UART function */
    GPIO_PORTA_DEN |= (1 << 0) | (1 << 1);    /* Digital enable */
    
    /* Disable UART0 during configuration */
    UART0_CTL = 0;
    
    /* Configure baud rate (115200 at 16MHz) */
    /* BRD = 16000000 / (16 * 115200) = 8.68 */
    UART0_IBRD = 8;        /* Integer part */
    UART0_FBRD = 44;       /* Fractional part (0.68 * 64 = 44) */
    
    /* Configure format: 8 data bits, no parity, 1 stop bit */
    UART0_LCRH = (3 << 5);  /* 8-bit word length */
    
    /* Use system clock */
    UART0_CC = 0;
    
    /* Enable UART0, TX, and RX */
    UART0_CTL = (1 << 0) | (1 << 8) | (1 << 9);  /* UARTEN, TXE, RXE */
}

/* Send character via UART */
void UART_SendChar(char c)
{
    /* Wait until transmit buffer is not full */
    while (UART0_FR & (1 << 5)) {}  /* TXFF */
    
    /* Send character */
    UART0_DR = c;
}

/* Send string via UART */
void UART_SendString(const char* str)
{
    while (*str) {
        UART_SendChar(*str++);
    }
}

/* LED control function */
void LED_Control(uint8_t red, uint8_t green, uint8_t blue)
{
    uint32_t led_value = 0;
    
    if (red)   led_value |= RED_LED;
    if (green) led_value |= GREEN_LED;
    if (blue)  led_value |= BLUE_LED;
    
    /* Clear all LEDs first, then set desired ones */
    GPIO_PORTF_DATA = (GPIO_PORTF_DATA & ~(RED_LED | GREEN_LED | BLUE_LED)) | led_value;
}

/* Main function */
int main(void)
{
    uint8_t color_state = 0;
    uint32_t counter = 0;
    
    /* Initialize system */
    SystemInit();
    GPIO_Init();
    UART_Init();
    
    /* Send startup message */
    UART_SendString("\r\n");
    UART_SendString("=========================================\r\n");
    UART_SendString("TM4C123GXL LaunchPad - Simple Test\r\n");
    UART_SendString("ARM Cortex-M4F @ 16MHz (Internal RC)\r\n");
    UART_SendString("Hardware Validation Demo\r\n");
    UART_SendString("=========================================\r\n");
    UART_SendString("LED cycling every 500ms...\r\n");
    UART_SendString("Press SW1 or SW2 to change pattern\r\n\r\n");
    
    /* Main loop */
    while (1) {
        /* Read switch states */
        uint32_t switches = GPIO_PORTF_DATA & (SW1 | SW2);
        
        /* Check if SW1 pressed (active low) */
        if (!(switches & SW1)) {
            LED_Control(1, 0, 0);  /* Red */
            UART_SendString("SW1 Pressed - Red LED\r\n");
            delay_ms(200);
            while (!(GPIO_PORTF_DATA & SW1)) {} /* Wait for release */
        }
        
        /* Check if SW2 pressed (active low) */
        if (!(switches & SW2)) {
            LED_Control(0, 0, 1);  /* Blue */
            UART_SendString("SW2 Pressed - Blue LED\r\n");
            delay_ms(200);
            while (!(GPIO_PORTF_DATA & SW2)) {} /* Wait for release */
        }
        
        /* Normal color cycling */
        switch (color_state) {
            case 0: LED_Control(1, 0, 0); break;  /* Red */
            case 1: LED_Control(0, 1, 0); break;  /* Green */
            case 2: LED_Control(0, 0, 1); break;  /* Blue */
            case 3: LED_Control(1, 1, 0); break;  /* Yellow */
            case 4: LED_Control(1, 0, 1); break;  /* Magenta */
            case 5: LED_Control(0, 1, 1); break;  /* Cyan */
            case 6: LED_Control(1, 1, 1); break;  /* White */
            case 7: LED_Control(0, 0, 0); break;  /* Off */
        }
        
        color_state = (color_state + 1) % 8;
        
        /* Send status every 10 cycles */
        if ((counter % 10) == 0) {
            UART_SendString("Heartbeat: ");
            UART_SendChar('0' + (counter / 10) % 10);
            UART_SendString(" - LEDs cycling\r\n");
        }
        
        counter++;
        delay_ms(500);  /* 500ms delay */
    }
}

/*
 * Hardware Test Points:
 * 1. LED cycling - validates GPIO output
 * 2. Switch detection - validates GPIO input
 * 3. UART messages - validates serial communication
 * 4. Timing - validates system clock
 */