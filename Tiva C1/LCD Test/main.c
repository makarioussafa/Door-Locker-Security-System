/******************************************************************************
 * @file    main.c
 * @author  Makarious Safa
 * @date    15 Dec 2025
 * @brief   Keypad-to-LCD interface example.
 *
 * @details
 * Continuously reads input from a 4x4 Keypad and displays it
 * on a 16x2 LCD. Supports special keys:
 *   '*' : Clear display and reset cursor
 *   '#' : Move to next line or clear if on second line
 *
 * Implements basic line wrapping and debounce delay.
 *
 * MISRA C:2012 compliant for embedded systems.
 ******************************************************************************/

#include <stdint.h>
#include "tm4c123gh6pm.h"
#include "systick.h"
#include "keypad.h"
#include "lcd.h"

int main(void)
{
    char key = '\0';
    uint8_t cursor_col = 0U;
    uint8_t cursor_row = 0U;

    /* Initialize SysTick for 1ms delay (16MHz system clock) */
    SysTick_Init(16000U, SYSTICK_NOINT);

    /* Initialize peripherals */
    Keypad_Init();
    LCD_Init();

    /* Display welcome message */
    LCD_Clear();
    LCD_SetCursor(0U, 0U);
    LCD_WriteString("Keypad Ready!");
    DelayMs(3000U);

    /* Clear display and start input mode */
    LCD_Clear();
    LCD_SetCursor(0U, 0U);

    while (1)
    {
        key = Keypad_GetKey(); /* Read keypad */

        if (key != '\0') /* Key is pressed */
        {
            if (key == '*') /* Clear display */
            {
                LCD_Clear();
                cursor_row = 0U;
                cursor_col = 0U;
                LCD_SetCursor(cursor_row, cursor_col);
            }
            else if (key == '#') /* Move to next line / clear */
            {
                if (cursor_row == 0U)
                {
                    cursor_row = 1U;
                    cursor_col = 0U;
                    LCD_SetCursor(cursor_row, cursor_col);
                }
                else
                {
                    LCD_Clear();
                    cursor_row = 0U;
                    cursor_col = 0U;
                    LCD_SetCursor(cursor_row, cursor_col);
                }
            }
            else /* Display normal characters */
            {
                LCD_WriteChar(key);
                cursor_col++;

                /* Handle line wrapping */
                if (cursor_col >= 16U)
                {
                    if (cursor_row == 0U)
                    {
                        cursor_row = 1U;
                        cursor_col = 0U;
                        LCD_SetCursor(cursor_row, cursor_col);
                    }
                    else
                    {
                        cursor_row = 0U;
                        cursor_col = 0U;
                        LCD_SetCursor(cursor_row, cursor_col);
                    }
                }
            }

            /* Debounce delay */
            DelayMs(300U);
        }

        /* Small delay to reduce CPU usage */
        DelayMs(50U);
    }
}
