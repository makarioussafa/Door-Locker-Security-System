/******************************************************************************
 * @file    main.c
 * @author  Makarious Safa
 * @date    17 Dec 2025
 * @brief   Motor unit test application.
 *
 * @details
 * This application tests the DC motor driver by rotating the motor:
 *  - Clockwise
 *  - Stop
 *  - Counter-clockwise
 * with fixed delays between each state.
 ******************************************************************************/

#include <stdint.h>
#include "tm4c123gh6pm.h"
#include "motor.h"
#include "systick.h"
#include "dio.h"

int main(void)
{
    /* Initialize SysTick for 1 ms delay (16 MHz system clock) */
    SysTick_Init(16000U, SYSTICK_NOINT);

    /* Initialize Motor */
    Motor_Init();

    while (1)
    {
        /* ===== Rotate Clockwise ===== */
        Motor_RotateCW();
        DelayMs(1000U);   /* 1 second */

        /* ===== Stop Motor ===== */
        Motor_Stop();
        DelayMs(1000U);   /* 1 second */

        /* ===== Rotate Counter-Clockwise ===== */
        Motor_RotateCCW();
        DelayMs(1000U);   /* 1 second */

        /* ===== Stop Motor ===== */
        Motor_Stop();
        DelayMs(1000U);   /* 1 second */
    }

    /* Should never reach here */
    /* return 0; */
}
