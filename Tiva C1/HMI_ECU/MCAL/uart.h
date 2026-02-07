/******************************************************************************
 * @file    uart.h
 * @author  Makarious Safa
 * @date    18 Dec 2025
 * @brief   UART1 driver for TM4C123GH6PM (PB0 = RX, PB1 = TX)
 *
 * @details
 * Provides initialization, send/receive single character, send string,
 * and check for available data functions for UART1.
 ******************************************************************************/

#ifndef UART_H
#define UART_H

#include <stdint.h>

 /* ===== UART1 Functions ===== */
void UART1_Init(void);                          /**< Initialize UART1 with 115200 baud, 8N1, FIFO enabled */
void UART1_SendChar(char data);                 /**< Send a single character via UART1 */
char UART1_ReceiveChar(void);                   /**< Receive a single character via UART1 */
void UART1_SendString(const char* str);        /**< Send a null-terminated string via UART1 */
uint8_t UART1_IsDataAvailable(void);           /**< Check if data is available to read from UART1 (returns 1 if available, 0 if empty) */

#endif /* UART_H */
