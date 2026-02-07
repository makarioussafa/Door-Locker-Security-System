/******************************************************************************
 * @file    lcd.c
 * @author  Makarious Safa
 * @date    15 Dec 2025
 * @brief   LCD driver implementation (4-bit mode).
 *
 * @details
 * This file contains the implementation of a 16x2 LCD driver
 * operating in 4-bit mode using the DIO driver.
 *
 * The code is written following MISRA C:2012 guidelines
 * suitable for embedded systems.
 ******************************************************************************/

#include "lcd.h"
#include "dio.h"
#include "systick.h"

 /* ==============================
  * LCD Hardware Configuration
  * ============================== */
#define LCD_PORT        (PORTB)

#define LCD_RS          (PIN2)   /* PB2 */
#define LCD_EN          (PIN3)   /* PB3 */

#define LCD_D4          (PIN4)   /* PB4 */
#define LCD_D5          (PIN5)   /* PB5 */
#define LCD_D6          (PIN6)   /* PB6 */
#define LCD_D7          (PIN7)   /* PB7 */

#define LCD_MAX_COLS    (16U)
#define LCD_MAX_ROWS    (2U)

  /* ==============================
   * Private Function Prototypes
   * ============================== */
static void LCD_EnablePulse(void);
static void LCD_Send4Bits(uint8_t nibble);

/* ==============================
 * Private Functions
 * ============================== */

static void LCD_EnablePulse(void)
{
    DIO_WritePin(LCD_PORT, LCD_EN, HIGH);
    DelayMs(1U);
    DIO_WritePin(LCD_PORT, LCD_EN, LOW);
    DelayMs(1U);
}

static void LCD_Send4Bits(uint8_t nibble)
{
    DIO_WritePin(LCD_PORT, LCD_D4, (uint8_t)((nibble >> 0U) & 0x01U));
    DIO_WritePin(LCD_PORT, LCD_D5, (uint8_t)((nibble >> 1U) & 0x01U));
    DIO_WritePin(LCD_PORT, LCD_D6, (uint8_t)((nibble >> 2U) & 0x01U));
    DIO_WritePin(LCD_PORT, LCD_D7, (uint8_t)((nibble >> 3U) & 0x01U));

    LCD_EnablePulse();
}

/* ==============================
 * Public Functions
 * ============================== */

void LCD_Init(void)
{
    /* Configure LCD pins as outputs */
    DIO_Init(LCD_PORT, LCD_RS, OUTPUT);
    DIO_Init(LCD_PORT, LCD_EN, OUTPUT);
    DIO_Init(LCD_PORT, LCD_D4, OUTPUT);
    DIO_Init(LCD_PORT, LCD_D5, OUTPUT);
    DIO_Init(LCD_PORT, LCD_D6, OUTPUT);
    DIO_Init(LCD_PORT, LCD_D7, OUTPUT);

    DIO_WritePin(LCD_PORT, LCD_RS, LOW);
    DIO_WritePin(LCD_PORT, LCD_EN, LOW);

    /* LCD power-up delay */
    DelayMs(50U);

    /* Force LCD into 4-bit mode */
    LCD_Send4Bits(0x03U);
    DelayMs(5U);

    LCD_Send4Bits(0x03U);
    DelayMs(1U);

    LCD_Send4Bits(0x03U);
    DelayMs(1U);

    LCD_Send4Bits(0x02U);
    DelayMs(1U);

    LCD_SendCommand(LCD_4BIT_MODE);
    LCD_SendCommand(LCD_CURSOR_ON);
    LCD_Clear();
    LCD_SendCommand(LCD_ENTRY_MODE);
}

void LCD_SendCommand(uint8_t command)
{
    DIO_WritePin(LCD_PORT, LCD_RS, LOW);

    LCD_Send4Bits((uint8_t)(command >> 4U));
    LCD_Send4Bits((uint8_t)(command & 0x0FU));

    if ((command == LCD_CLEAR) || (command == LCD_HOME))
    {
        DelayMs(2U);
    }
    else
    {
        DelayMs(1U);
    }
}

void LCD_SendData(uint8_t data)
{
    DIO_WritePin(LCD_PORT, LCD_RS, HIGH);

    LCD_Send4Bits((uint8_t)(data >> 4U));
    LCD_Send4Bits((uint8_t)(data & 0x0FU));

    DelayMs(1U);
}

void LCD_Clear(void)
{
    LCD_SendCommand(LCD_CLEAR);
    DelayMs(2U);
}

void LCD_SetCursor(uint8_t row, uint8_t col)
{
    uint8_t address;

    if ((row >= LCD_MAX_ROWS) || (col >= LCD_MAX_COLS))
    {
        /* Invalid position */
        return;
    }

    if (row == 0U)
    {
        address = (uint8_t)(LCD_LINE1 + col);
    }
    else
    {
        address = (uint8_t)(LCD_LINE2 + col);
    }

    LCD_SendCommand(address);
}

void LCD_WriteString(const char* str)
{
    if (str == NULL)
    {
        return;
    }

    while (*str != '\0')
    {
        LCD_SendData((uint8_t)(*str));
        str++;
    }
}

void LCD_WriteChar(char c)
{
    LCD_SendData((uint8_t)c);
}
