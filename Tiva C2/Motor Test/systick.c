/******************************************************************************
 * @file    systick.c
 * @author  Makarious Safa
 * @date    12 Dec 2025
 * @brief   SysTick driver implementation for TM4C123GH6PM.
 *
 * @details
 * Implements initialization, delay, and optional interrupt handling
 * for SysTick timer. Supports polling and interrupt modes.
 *
 * MISRA C:2012 compliant for embedded systems.
 ******************************************************************************/

#include <stdint.h>
#include "tm4c123gh6pm.h"
#include "systick.h"
#include "dio.h"

 /* ==============================
  * Global Variables
  * ============================== */
volatile uint32_t msTicks = 0U;
static uint8_t interruptMode = SYSTICK_NOINT;

/* ==============================
 * Function Definitions
 * ============================== */

void SysTick_Init(uint32_t reload, uint8_t mode)
{
    interruptMode = mode;

    NVIC_ST_CTRL_R = 0U;                  /* Disable SysTick */
    NVIC_ST_RELOAD_R = reload - 1U;       /* Set reload value */
    NVIC_ST_CURRENT_R = 0U;               /* Clear current register */

    if (interruptMode == SYSTICK_INT)
    {
        NVIC_ST_CTRL_R = 0x07U;           /* ENABLE | TICKINT | CLK_SRC */
    }
    else
    {
        NVIC_ST_CTRL_R = 0x05U;           /* ENABLE | CLK_SRC (no interrupt) */
    }
}

void DelayMs(uint32_t ms)
{
    uint32_t i;

    if (interruptMode == SYSTICK_NOINT)
    {
        /* POLLING MODE - actively check COUNT flag */
        for (i = 0U; i < ms; i++)
        {
            /* Wait until COUNT flag is set (timer reached zero) */
            while ((NVIC_ST_CTRL_R & (1U << 16)) == 0U)
            {
                /* Busy wait */
            }

            /* Clear the flag by writing to CURRENT register */
            NVIC_ST_CURRENT_R = 0U;
        }
    }
}

/* SysTick Interrupt Handler */
void SystickHandler(void)
{
    /* Example action: toggle Green LED (PF3) */
    DIO_TogglePin(PORTF, PIN3);
}
