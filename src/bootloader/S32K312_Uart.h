/**
 * @file S32K312_Uart.h
 * @brief LPUART Driver for S32K312
 * @details Low-level UART driver for bootloader communication
 * 
 * Features:
 * - LPUART1 @ 115200 baud (PTA2=TX, PTA3=RX)
 * - Blocking and non-blocking transmit/receive
 * - Timeout support
 * - Buffered communication
 * 
 * Usage:
 *   S32K312_Uart_Init(115200);
 *   S32K312_Uart_SendByte(0xAA);
 *   uint8 data = S32K312_Uart_ReceiveByte(1000);
 */

#ifndef S32K312_UART_H
#define S32K312_UART_H

#include "Std_Types.h"

/*==================================================================================================
*                                    LPUART REGISTER STRUCTURE
==================================================================================================*/

/** LPUART Register Map */
typedef struct {
    volatile uint32 VERID;      /* Version ID Register */
    volatile uint32 PARAM;      /* Parameter Register */
    volatile uint32 GLOBAL;     /* Global Register */
    volatile uint32 PINCFG;     /* Pin Configuration Register */
    volatile uint32 BAUD;       /* Baud Rate Register */
    volatile uint32 STAT;       /* Status Register */
    volatile uint32 CTRL;       /* Control Register */
    volatile uint32 DATA;       /* Data Register */
    volatile uint32 MATCH;      /* Match Address Register */
    volatile uint32 MODIR;      /* MODEM IrDA Register */
    volatile uint32 FIFO;       /* FIFO Register */
    volatile uint32 WATER;      /* Watermark Register */
} S32K312_LPUART_Type;

/** LPUART Base Pointers */
#define LPUART0 ((S32K312_LPUART_Type*)0x40328000UL)
#define LPUART1 ((S32K312_LPUART_Type*)0x4032C000UL)
#define LPUART2 ((S32K312_LPUART_Type*)0x40330000UL)

/** LPUART Status Register (STAT) Bits */
#define LPUART_STAT_TDRE_MASK           (0x00800000UL) /* Transmit Data Register Empty */
#define LPUART_STAT_RDRF_MASK           (0x00200000UL) /* Receive Data Register Full */
#define LPUART_STAT_OR_MASK             (0x00080000UL) /* Overrun Error */
#define LPUART_STAT_FE_MASK             (0x00040000UL) /* Framing Error */
#define LPUART_STAT_PF_MASK             (0x00010000UL) /* Parity Error */

/** LPUART Control Register (CTRL) Bits */
#define LPUART_CTRL_TE_MASK             (0x00080000UL) /* Transmitter Enable */
#define LPUART_CTRL_RE_MASK             (0x00040000UL) /* Receiver Enable */

/** LPUART Baud Rate Register (BAUD) Bits */
#define LPUART_BAUD_SBR_MASK            (0x1FFFUL)     /* Baud Rate Modulo Divisor */
#define LPUART_BAUD_OSR_MASK            (0x1F000000UL) /* Oversampling Ratio */
#define LPUART_BAUD_OSR_SHIFT           (24U)

/*==================================================================================================
*                                    FUNCTION PROTOTYPES
==================================================================================================*/

/**
 * @brief Initialize UART for bootloader communication
 * @param[in] BaudRate Desired baud rate (e.g., 115200)
 * @return E_OK on success, E_NOT_OK on failure
 */
Std_ReturnType S32K312_Uart_Init(uint32 BaudRate);

/**
 * @brief De-initialize UART
 */
void S32K312_Uart_DeInit(void);

/**
 * @brief Send a single byte via UART (blocking)
 * @param[in] Data Byte to send
 * @return E_OK on success, E_NOT_OK on timeout
 */
Std_ReturnType S32K312_Uart_SendByte(uint8 Data);

/**
 * @brief Receive a single byte via UART (blocking with timeout)
 * @param[out] Data Pointer to store received byte
 * @param[in] TimeoutMs Timeout in milliseconds
 * @return E_OK on success, E_NOT_OK on timeout/error
 */
Std_ReturnType S32K312_Uart_ReceiveByte(uint8* Data, uint32 TimeoutMs);

/**
 * @brief Send multiple bytes via UART (blocking)
 * @param[in] Buffer Pointer to data buffer
 * @param[in] Length Number of bytes to send
 * @return E_OK on success, E_NOT_OK on error
 */
Std_ReturnType S32K312_Uart_SendBuffer(const uint8* Buffer, uint16 Length);

/**
 * @brief Receive multiple bytes via UART (blocking with timeout)
 * @param[out] Buffer Pointer to store received data
 * @param[in] Length Number of bytes to receive
 * @param[in] TimeoutMs Timeout in milliseconds
 * @return E_OK on success, E_NOT_OK on timeout/error
 */
Std_ReturnType S32K312_Uart_ReceiveBuffer(uint8* Buffer, uint16 Length, uint32 TimeoutMs);

/**
 * @brief Check if data is available for reading
 * @return TRUE if data available, FALSE otherwise
 */
boolean S32K312_Uart_IsDataAvailable(void);

/**
 * @brief Check if transmitter is ready
 * @return TRUE if ready to transmit, FALSE otherwise
 */
boolean S32K312_Uart_IsTxReady(void);

/**
 * @brief Flush receive buffer
 */
void S32K312_Uart_FlushRx(void);

/**
 * @brief Get current timestamp in milliseconds
 * @return Timestamp in milliseconds
 * @note Uses simple counter for bootloader, not accurate for production
 */
uint32 S32K312_Uart_GetTick(void);

#endif /* S32K312_UART_H */
