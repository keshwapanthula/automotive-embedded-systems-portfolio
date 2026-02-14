/*
 * TM4C123GXL LaunchPad - Quick Start Demo
 * Interview Preparation Project
 * 
 * Features Demonstrated:
 * - GPIO control (built-in RGB LED)
 * - UART communication
 * - Timer interrupts
 * - Command interface
 * - Professional embedded practices
 * 
 * Hardware: EK-TM4C123GXL LaunchPad
 * MCU: TM4C123GH6PM (ARM Cortex-M4F @ 80MHz)
 */

#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "inc/hw_gpio.h"
#include "driverlib/gpio.h"
#include "driverlib/pin_map.h"
#include "driverlib/sysctl.h"
#include "driverlib/uart.h"
#include "driverlib/timer.h"
#include "driverlib/interrupt.h"
#include "inc/hw_ints.h"

/* Hardware definitions for TM4C123 LaunchPad */
#define RED_LED     GPIO_PIN_1      /* PF1 - Red LED */
#define BLUE_LED    GPIO_PIN_2      /* PF2 - Blue LED */  
#define GREEN_LED   GPIO_PIN_3      /* PF3 - Green LED */
#define SWITCH_1    GPIO_PIN_4      /* PF4 - SW1 */
#define SWITCH_2    GPIO_PIN_0      /* PF0 - SW2 */

/* System configuration */
#define SYSTEM_CLOCK    80000000    /* 80 MHz system clock */
#define BAUD_RATE       115200      /* UART baud rate */

/* Global variables */
volatile bool timer_interrupt_flag = false;
volatile uint32_t led_counter = 0;

/* Function prototypes */
void SystemInit(void);
void GPIO_Init(void);
void UART_Init(void);
void Timer_Init(void);
void LED_Control(uint8_t red, uint8_t green, uint8_t blue);
void UART_SendString(const char* str);
void ProcessCommand(char command);

/* Timer interrupt handler */
void Timer0IntHandler(void)
{
    /* Clear the timer interrupt */
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    
    /* Set flag for main loop processing */
    timer_interrupt_flag = true;
    led_counter++;
}

/* System initialization */
void SystemInit(void)
{
    /* Set system clock to 80MHz using PLL */
    SysCtlClockSet(SYSCTL_SYSDIV_2_5 | SYSCTL_USE_PLL | 
                   SYSCTL_OSC_MAIN | SYSCTL_XTAL_16MHZ);
}

/* GPIO initialization */
void GPIO_Init(void)
{
    /* Enable Port F for GPIO */
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOF)) {}
    
    /* Configure RGB LEDs as outputs */
    GPIOPinTypeGPIOOutput(GPIO_PORTF_BASE, RED_LED | BLUE_LED | GREEN_LED);
    
    /* Configure switches as inputs with pull-ups */
    /* Note: PF0 requires unlocking on TM4C123 */
    HWREG(GPIO_PORTF_BASE + GPIO_O_LOCK) = GPIO_LOCK_KEY;
    HWREG(GPIO_PORTF_BASE + GPIO_O_CR) |= 0x01;
    HWREG(GPIO_PORTF_BASE + GPIO_O_LOCK) = 0;
    
    GPIOPinTypeGPIOInput(GPIO_PORTF_BASE, SWITCH_1 | SWITCH_2);
    GPIOPadConfigSet(GPIO_PORTF_BASE, SWITCH_1 | SWITCH_2, 
                     GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPU);
    
    /* Turn off all LEDs initially */
    GPIOPinWrite(GPIO_PORTF_BASE, RED_LED | BLUE_LED | GREEN_LED, 0);
}

/* UART initialization */
void UART_Init(void)
{
    /* Enable UART0 and Port A */
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_UART0)) {}
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOA)) {}
    
    /* Configure PA0 (RX) and PA1 (TX) for UART */
    GPIOPinConfigure(GPIO_PA0_U0RX);
    GPIOPinConfigure(GPIO_PA1_U0TX);
    GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0 | GPIO_PIN_1);
    
    /* Configure UART0 for 115200, 8-N-1 */
    UARTConfigSetExpClk(UART0_BASE, SysCtlClockGet(), BAUD_RATE,
                        (UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE | 
                         UART_CONFIG_PAR_NONE));
    
    /* Enable UART0 */
    UARTEnable(UART0_BASE);
}

/* Timer initialization for periodic interrupts */
void Timer_Init(void)
{
    /* Enable Timer0 */
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0);
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER0)) {}
    
    /* Configure Timer0 as periodic */
    TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC);
    
    /* Set timer period (1 second) */
    TimerLoadSet(TIMER0_BASE, TIMER_A, SysCtlClockGet() - 1);
    
    /* Enable timer interrupt */
    IntEnable(INT_TIMER0A);
    TimerIntEnable(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    IntMasterEnable();
    
    /* Start the timer */
    TimerEnable(TIMER0_BASE, TIMER_A);
}

/* LED control function */
void LED_Control(uint8_t red, uint8_t green, uint8_t blue)
{
    uint8_t led_value = 0;
    
    if (red)   led_value |= RED_LED;
    if (green) led_value |= GREEN_LED;  
    if (blue)  led_value |= BLUE_LED;
    
    GPIOPinWrite(GPIO_PORTF_BASE, RED_LED | GREEN_LED | BLUE_LED, led_value);
}

/* UART send string function */
void UART_SendString(const char* str)
{
    while (*str) {
        UARTCharPut(UART0_BASE, *str++);
    }
}

/* Command processing function */
void ProcessCommand(char command)
{
    switch (command) {
        case 'r':
        case 'R':
            LED_Control(1, 0, 0);
            UART_SendString("Red LED ON\r\n");
            break;
            
        case 'g':
        case 'G':
            LED_Control(0, 1, 0);
            UART_SendString("Green LED ON\r\n");
            break;
            
        case 'b':
        case 'B':
            LED_Control(0, 0, 1);
            UART_SendString("Blue LED ON\r\n");
            break;
            
        case 'o':
        case 'O':
            LED_Control(0, 0, 0);
            UART_SendString("All LEDs OFF\r\n");
            break;
            
        case 'a':
        case 'A':
            LED_Control(1, 1, 1);
            UART_SendString("All LEDs ON (White)\r\n");
            break;
            
        case 'h':
        case 'H':
            UART_SendString("\r\nTM4C123 LaunchPad Demo Commands:\r\n");
            UART_SendString("R - Red LED ON\r\n");
            UART_SendString("G - Green LED ON\r\n");  
            UART_SendString("B - Blue LED ON\r\n");
            UART_SendString("A - All LEDs ON\r\n");
            UART_SendString("O - All LEDs OFF\r\n");
            UART_SendString("S - System Status\r\n");
            UART_SendString("H - Help\r\n\r\n");
            break;
            
        case 's':
        case 'S':
            UART_SendString("\r\nSystem Status:\r\n");
            UART_SendString("MCU: TM4C123GH6PM (ARM Cortex-M4F)\r\n");
            UART_SendString("Clock: 80 MHz\r\n");
            UART_SendString("UART: 115200 baud\r\n");
            char counter_str[32];
            sprintf(counter_str, "Timer ticks: %lu\r\n", led_counter);
            UART_SendString(counter_str);
            
            /* Read switch states */
            uint8_t switches = GPIOPinRead(GPIO_PORTF_BASE, SWITCH_1 | SWITCH_2);
            UART_SendString("SW1: ");
            UART_SendString((switches & SWITCH_1) ? "Released\r\n" : "Pressed\r\n");
            UART_SendString("SW2: ");
            UART_SendString((switches & SWITCH_2) ? "Released\r\n" : "Pressed\r\n");
            UART_SendString("\r\n");
            break;
            
        default:
            UART_SendString("Unknown command. Type 'H' for help.\r\n");
            break;
    }
}

/* Main function */
int main(void)
{
    char received_char;
    uint32_t last_led_state = 0;
    
    /* Initialize system */
    SystemInit();
    GPIO_Init();
    UART_Init();
    Timer_Init();
    
    /* Send startup message */
    UART_SendString("\r\n");
    UART_SendString("=====================================\r\n");
    UART_SendString("TM4C123GXL LaunchPad Demo\r\n");
    UART_SendString("ARM Cortex-M4F @ 80MHz\r\n");
    UART_SendString("Interview Preparation Project\r\n");
    UART_SendString("=====================================\r\n");
    UART_SendString("Type 'H' for help\r\n\r\n");
    
    /* Main application loop */
    while (1) {
        /* Handle timer interrupt */
        if (timer_interrupt_flag) {
            timer_interrupt_flag = false;
            
            /* Heartbeat LED (blue blink every second) */
            if (led_counter % 2) {
                LED_Control(0, 0, 1);  /* Blue ON */
            } else {
                LED_Control(0, 0, 0);  /* All OFF */
            }
        }
        
        /* Check for UART input */
        if (UARTCharsAvail(UART0_BASE)) {
            received_char = UARTCharGet(UART0_BASE);
            
            /* Echo the character */
            UARTCharPut(UART0_BASE, received_char);
            
            /* Process the command */
            ProcessCommand(received_char);
        }
        
        /* Check switch states for additional functionality */
        uint8_t current_switches = GPIOPinRead(GPIO_PORTF_BASE, SWITCH_1 | SWITCH_2);
        
        /* SW1 pressed - cycle through colors */
        if (!(current_switches & SWITCH_1) && (last_led_state & SWITCH_1)) {
            static uint8_t color_state = 0;
            switch (color_state) {
                case 0: LED_Control(1, 0, 0); break;  /* Red */
                case 1: LED_Control(0, 1, 0); break;  /* Green */
                case 2: LED_Control(0, 0, 1); break;  /* Blue */
                case 3: LED_Control(1, 1, 0); break;  /* Yellow */
                case 4: LED_Control(1, 0, 1); break;  /* Magenta */
                case 5: LED_Control(0, 1, 1); break;  /* Cyan */
                case 6: LED_Control(1, 1, 1); break;  /* White */
            }
            color_state = (color_state + 1) % 7;
            UART_SendString("SW1: Color cycle\r\n");
        }
        
        /* SW2 pressed - turn off all LEDs */
        if (!(current_switches & SWITCH_2) && (last_led_state & SWITCH_2)) {
            LED_Control(0, 0, 0);
            UART_SendString("SW2: All LEDs OFF\r\n");
        }
        
        last_led_state = current_switches;
    }
}

/*
 * INTERVIEW DEMONSTRATION POINTS:
 * 
 * 1. ARM Cortex-M4F specific features:
 *    - 80MHz PLL configuration
 *    - Hardware floating-point unit ready
 *    - TI-specific peripheral libraries
 * 
 * 2. Professional embedded practices:
 *    - Interrupt-driven design
 *    - Command interface for testing
 *    - Hardware abstraction
 *    - Error handling
 * 
 * 3. Multi-vendor ARM experience:
 *    - TI TivaWare vs NXP S32K SDK
 *    - Different register access patterns
 *    - Vendor-specific initialization
 * 
 * 4. Real-time capabilities:
 *    - Timer interrupts
 *    - Non-blocking main loop
 *    - Responsive user interface
 * 
 * 5. Hardware features utilized:
 *    - Built-in RGB LED
 *    - Hardware switches
 *    - UART communication
 *    - System clock configuration
 */