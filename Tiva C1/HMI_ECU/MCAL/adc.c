/******************************************************************************
 * @file    adc.c
 * @author  Makarious Safa
 * @date    16 Dec 2025
 * @brief   ADC driver implementation for TM4C123GH6PM.
 *
 * @details
 * Implements initialization, reading, and conversion functions
 * for ADC0, Sequencer 3, single-ended input (PE3/AIN0).
 *
 * MISRA C:2012 compliant and suitable for embedded systems.
 ******************************************************************************/

#include "adc.h"
#include "tm4c123gh6pm.h"

 /* ==============================
  * Function Definitions
  * ============================== */

void ADC_Init(uint8_t channel)
{
    volatile uint32_t delay;

    /* Enable ADC0 clock */
    SYSCTL_RCGCADC_R |= 0x01U;
    delay = SYSCTL_RCGCADC_R;

    /* Enable Port E clock */
    SYSCTL_RCGCGPIO_R |= 0x10U;
    delay = SYSCTL_RCGCGPIO_R;

    /* Configure PE3 as analog input */
    GPIO_PORTE_DIR_R &= ~0x08U;     /* Input */
    GPIO_PORTE_AFSEL_R |= 0x08U;    /* Alternate function */
    GPIO_PORTE_DEN_R &= ~0x08U;     /* Disable digital I/O */
    GPIO_PORTE_AMSEL_R |= 0x08U;    /* Enable analog */

    /* Configure ADC0, Sequencer 3 */
    ADC0_ACTSS_R &= ~0x08U;         /* Disable SS3 */
    ADC0_EMUX_R &= ~0xF000U;        /* Software trigger */
    ADC0_SSMUX3_R = (channel & 0x0FU);
    ADC0_SSCTL3_R = 0x06U;          /* END0 + IE0 */
    ADC0_SAC_R = 0x00U;             /* Hardware averaging disabled */
    ADC0_CTL_R &= ~0x01U;           /* Internal reference 3.3V */
    ADC0_ACTSS_R |= 0x08U;          /* Enable SS3 */
}

uint16_t ADC_Read(void)
{
    uint16_t result;
    volatile uint32_t delay;

    /* Start conversion */
    ADC0_PSSI_R = 0x08U;

    /* Wait for completion */
    while ((ADC0_RIS_R & 0x08U) == 0U)
    {
        /* Busy wait */
    }

    result = (uint16_t)(ADC0_SSFIFO3_R & 0x0FFFU);  /* 12-bit result */
    ADC0_ISC_R = 0x08U;                              /* Clear flag */

    /* Small settling delay */
    for (delay = 0U; delay < 10U; delay++)
    {
        /* Do nothing */
    }

    return result;
}

uint32_t ADC_ToMillivolts(uint16_t adcValue)
{
    return ((uint32_t)adcValue * 3300UL) / 4095UL;
}
