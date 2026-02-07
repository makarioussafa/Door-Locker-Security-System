/******************************************************************************
 * @file    main.c
 * @author  Makarious Safa
 * @date    15 Dec 2025
 * @brief   Main application to test the 4x4 Keypad driver.
 *
 * @details
 * Initializes the keypad and continuously reads key presses.
 * Pressed keys are printed to the console via printf.
 *
 * MISRA C:2012 compliant for embedded systems.
 ******************************************************************************/

#include "keypad.h"
#include "dio.h"
#include <stdio.h>
#include <stdint.h>

int main(void)
{
    char key;

    /* Initialize Keypad */
    Keypad_Init();

    while (1)
    {
        key = Keypad_GetKey(); /* Get pressed key */

        if (key != '\0')
        {
            printf("%c\n", key); /* Output key to console */
        }
    }

    /* Should never reach here */
    return 0;
}
