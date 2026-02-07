/******************************************************************************
 * @file    potentiometer.c
 * @author  Makarious Safa
 * @date    16 Dec 2025
 * @brief   Potentiometer driver implementation using ADC.
 *
 * @details
 * Implements initialization and mapped reading functions
 * for a potentiometer connected to PE3 (ADC channel 0).
 *
 * MISRA C:2012 compliant and suitable for embedded systems.
 ******************************************************************************/

#include "potentiometer.h"
#include "adc.h"

 /* ==============================
  * Function Definitions
  * ============================== */

void POT_Init(void)
{
    /* Initialize ADC for the potentiometer channel */
    ADC_Init(POT_ADC_CHANNEL);
}

uint32_t POT_ReadMapped(uint32_t min, uint32_t max)
{
    uint16_t rawValue;
    uint32_t mappedValue;

    rawValue = ADC_Read(); /* Read raw ADC value (0-4095) */

    /* Map raw value to custom range [min, max] */
    mappedValue = min + ((uint32_t)rawValue * (max - min)) / 4095UL;

    return mappedValue;
}
