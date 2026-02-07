/******************************************************************************
 * @file    uart.c
 * @author  Makarious Safa
 * @date    18 Dec 2025
 * @brief   UART1 driver source file for TM4C123GH6PM
 *
 * @details
 * Configures UART1 on PB0/RX and PB1/TX at 115200 baud, 8 data bits, 1 stop bit,
 * no parity, with FIFO enabled. Provides functions for sending/receiving
 * characters and strings.
 ******************************************************************************/

#include "tm4c123gh6pm.h"
#include "uart.h"

#define SYSTEM_CLOCK    16000000UL
#define BAUD_RATE       115200UL

void UART1_Init(void)
{
    volatile uint32_t delay;

    /* 1. Enable clock for UART1 */
    SYSCTL_RCGCUART_R |= 0x02U;  // UART1
    delay = SYSCTL_RCGCUART_R;

    /* 2. Enable clock for GPIOB */
    SYSCTL_RCGCGPIO_R |= 0x02U;  // Port B
    delay = SYSCTL_RCGCGPIO_R;

    /* 3. Disable UART1 before configuration */
    UART1_CTL_R &= ~UART_CTL_UARTEN;

    /* 4. Configure baud rate (BRD = 16,000,000 / (16 * 115200) ˜ 8.680555) */
    UART1_IBRD_R = 8U;
    UART1_FBRD_R = 44U;

    /* 5. Line Control: 8-bit, no parity, 1 stop bit, FIFO enabled */
    UART1_LCRH_R = UART_LCRH_WLEN_8 | UART_LCRH_FEN;

    /* 6. Enable UART1, TX, RX */
    UART1_CTL_R = UART_CTL_UARTEN | UART_CTL_TXE | UART_CTL_RXE;

    /* 7. Configure PB0 (RX) and PB1 (TX) */
    GPIO_PORTB_AFSEL_R |= 0x03U;                     // Enable alternate function
    GPIO_PORTB_PCTL_R = (GPIO_PORTB_PCTL_R & 0xFFFFFF00U) | 0x00000011U; // UART function
    GPIO_PORTB_DEN_R |= 0x03U;                       // Digital enable
    GPIO_PORTB_AMSEL_R &= ~0x03U;                    // Disable analog
}

void UART1_SendChar(char data)
{
    while ((UART1_FR_R & UART_FR_TXFF) != 0U)  // Wait until TX FIFO not full
    {
        /* Do nothing */
    }
    UART1_DR_R = (uint32_t)data & 0xFFU;
}

char UART1_ReceiveChar(void)
{
    while ((UART1_FR_R & UART_FR_RXFE) != 0U)  // Wait until RX FIFO not empty
    {
        /* Do nothing */
    }
    return (char)(UART1_DR_R & 0xFFU);
}

void UART1_SendString(const char *str)
{
    while (*str != '\0')
    {
        UART1_SendChar(*str);
        str++;
    }
}

uint8_t UART1_IsDataAvailable(void)
{
    return ((UART1_FR_R & UART_FR_RXFE) == 0U) ? 1U : 0U;
}
