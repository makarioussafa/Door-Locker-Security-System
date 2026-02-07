/******************************************************************************
 * @file    main.c
 * @author  Makarious Safa
 * @date    17 Dec 2025
 * @brief   Buzzer unit test application for Control_ECU.
 *
 * @details
 * This application tests the buzzer driver by performing:
 *  - Short beep
 *  - Long beep
 *  - Alarm pattern
 *
 * The SysTick timer is configured for 1 ms delay resolution.
 *
 * MISRA C:2012 style compliant.
 ******************************************************************************/

#include <stdint.h>
#include "tm4c123gh6pm.h"
#include "systick.h"
#include "buzzer.h"
#include "dio.h"

int main(void)
{
    /* Initialize SysTick for 1 ms delay (16 MHz system clock) */
    SysTick_Init(16000U, SYSTICK_NOINT);

    /* Initialize Buzzer */
    Buzzer_Init();

    while (1)
    {
        /* ===== Test 1: Short beep ===== */
        Buzzer_Beep(500U);     /* 0.5 second ON */
        DelayMs(1000U);        /* 1 second OFF */

        /* ===== Test 2: Long beep ===== */
        Buzzer_Beep(2000U);    /* 2 seconds ON */
        DelayMs(2000U);

        /* ===== Test 3: Alarm pattern ===== */
        Buzzer_Alarm(3U);      /* 3 alarm cycles (ON/OFF) */
        DelayMs(3000U);
    }

    /* Should never reach here */
    /* return 0; */
}
