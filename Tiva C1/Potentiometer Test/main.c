/******************************************************************************
 * @file    main.c
 * @author  Makarious Safa
 * @date    16 Dec 2025
 * @brief   Potentiometer-to-LCD test application.
 *
 * @details
 * Continuously reads a potentiometer value (PE3/AIN0) and maps it
 * to a delay range of 5-30 seconds. Displays the delay on a 16x2 LCD.
 *
 * MISRA C:2012 compliant for embedded systems.
 ******************************************************************************/

#include <stdint.h>
#include <stdio.h>
#include "tm4c123gh6pm.h"
#include "systick.h"
#include "lcd.h"
#include "potentiometer.h"

int main(void)
{
    uint32_t delay_ms = 0U;
    char buffer[6] = { 0 }; /* Enough for 5 digits + null terminator */

    /* Initialize SysTick for 1ms delay */
    SysTick_Init(16000U, SYSTICK_NOINT);

    /* Initialize peripherals */
    LCD_Init();
    POT_Init();

    /* Display welcome message */
    LCD_Clear();
    LCD_SetCursor(0U, 0U);
    LCD_WriteString("Potentiometer Test");
    DelayMs(2000U);
    LCD_Clear();

    while (1)
    {
        /* Read potentiometer and map to 5000-30000ms */
        delay_ms = POT_ReadMapped(5000U, 30000U);

        /* Display delay in seconds on LCD */
        LCD_SetCursor(0U, 0U);
        LCD_WriteString("Delay(s):      ");  /* Clear previous value */
        LCD_SetCursor(0U, 12U);

        /* Convert milliseconds to seconds and write as string */
        (void)sprintf(buffer, "%lu", (delay_ms / 1000U));
        LCD_WriteString(buffer);

        /* Small delay to reduce flickering */
        DelayMs(100U);
    }

    /* Should never reach here */
    // return 0;
}
