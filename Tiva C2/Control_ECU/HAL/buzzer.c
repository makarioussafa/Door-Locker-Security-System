/******************************************************************************
 * @file    buzzer.c
 * @author  Makarious Safa
 * @date    17 Dec 2025
 * @brief   Buzzer driver source file
 *
 * @details
 * Implements buzzer control functions using DIO and SysTick delay.
 * The buzzer is connected to PA7 and operates in active HIGH mode.
 ******************************************************************************/

#include "buzzer.h"
#include "dio.h"
#include "systick.h"

 /* ===== Buzzer Hardware Definition ===== */
#define BUZZER_PORT    PORTA   /**< Buzzer GPIO Port */
#define BUZZER_PIN     PIN7    /**< Buzzer GPIO Pin  */

/* ===== Function Definitions ===== */

void Buzzer_Init(void)
{
    /* Configure buzzer pin as output */
    DIO_Init(BUZZER_PORT, BUZZER_PIN, OUTPUT);

    /* Ensure buzzer is OFF initially */
    DIO_WritePin(BUZZER_PORT, BUZZER_PIN, LOW);
}

void Buzzer_On(void)
{
    /* Activate buzzer */
    DIO_WritePin(BUZZER_PORT, BUZZER_PIN, HIGH);
}

void Buzzer_Off(void)
{
    /* Deactivate buzzer */
    DIO_WritePin(BUZZER_PORT, BUZZER_PIN, LOW);
}

void Buzzer_Beep(uint32_t time_ms)
{
    /* Single beep for specified duration */
    Buzzer_On();
    DelayMs(time_ms);
    Buzzer_Off();
}

void Buzzer_Alarm(uint8_t seconds)
{
    uint8_t i;

    /* Alarm pattern: ON/OFF every 500 ms */
    for (i = 0U; i < seconds; i++)
    {
        Buzzer_On();
        DelayMs(500U);
        Buzzer_Off();
        DelayMs(500U);
    }
}
