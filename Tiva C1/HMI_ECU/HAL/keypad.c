/******************************************************************************
 * @file    keypad.c
 * @author  Makarious Safa
 * @date    15 Dec 2025
 * @brief   Keypad driver implementation for 4x4 matrix keypad.
 *
 * @details
 * This file contains the implementation of keypad initialization
 * and scanning functions using DIO driver.
 *
 * The driver follows MISRA C:2012 guidelines suitable
 * for embedded systems.
 ******************************************************************************/

#include "keypad.h"
#include "dio.h"

 /* ==============================
  * Keypad Mapping Table
  * ============================== */
const char keypad_codes[KEYPAD_ROWS][KEYPAD_COLS] =
{
    { '1', '2', '3', 'A' },
    { '4', '5', '6', 'B' },
    { '7', '8', '9', 'C' },
    { '*', '0', '#', 'D' }
};

/* ==============================
 * Hardware Configuration
 * ============================== */
#define KEYPAD_ROW_PORT    (PORTA)
#define KEYPAD_COL_PORT    (PORTC)

 /* Row pins: PA2 - PA5 */
static const uint8_t keypad_row_pins[KEYPAD_ROWS] =
{
    PIN2, PIN3, PIN4, PIN5
};

/* Column pins: PC4 - PC7 */
static const uint8_t keypad_col_pins[KEYPAD_COLS] =
{
    PIN4, PIN5, PIN6, PIN7
};

/* ==============================
 * Function Definitions
 * ============================== */

void Keypad_Init(void)
{
    uint8_t index;

    /* Configure rows as inputs with pull-up resistors */
    for (index = 0U; index < KEYPAD_ROWS; index++)
    {
        DIO_Init(KEYPAD_ROW_PORT, keypad_row_pins[index], INPUT);
        DIO_SetPUR(KEYPAD_ROW_PORT, keypad_row_pins[index], 1U);
    }

    /* Configure columns as outputs and set them HIGH */
    for (index = 0U; index < KEYPAD_COLS; index++)
    {
        DIO_Init(KEYPAD_COL_PORT, keypad_col_pins[index], OUTPUT);
        DIO_WritePin(KEYPAD_COL_PORT, keypad_col_pins[index], HIGH);
    }
}

char Keypad_GetKey(void)
{
    uint8_t row;
    uint8_t col;
    uint8_t value;
    volatile uint32_t delay;

    for (col = 0U; col < KEYPAD_COLS; col++)
    {
        /* Set all columns HIGH */
        for (uint8_t i = 0U; i < KEYPAD_COLS; i++)
        {
            DIO_WritePin(KEYPAD_COL_PORT, keypad_col_pins[i], HIGH);
        }

        /* Activate one column (LOW) */
        DIO_WritePin(KEYPAD_COL_PORT, keypad_col_pins[col], LOW);

        /* Small delay for signal stabilization */
        for (delay = 0U; delay < 150U; delay++)
        {
            /* Do nothing */
        }

        /* Scan rows */
        for (row = 0U; row < KEYPAD_ROWS; row++)
        {
            value = DIO_ReadPin(KEYPAD_ROW_PORT, keypad_row_pins[row]);

            if (value == LOW)
            {
                /* Wait until key is released */
                while (DIO_ReadPin(KEYPAD_ROW_PORT, keypad_row_pins[row]) == LOW)
                {
                    /* Do nothing */
                }

                return keypad_codes[row][col];
            }
        }
    }

    /* No key pressed */
    return '\0';
}
