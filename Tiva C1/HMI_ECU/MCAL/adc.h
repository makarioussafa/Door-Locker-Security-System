/******************************************************************************
 * @file    adc.h
 * @author  Makarious Safa
 * @date    16 Dec 2025
 * @brief   ADC driver interface for TM4C123GH6PM (ADC0/Sequencer 3).
 *
 * @details
 * Provides initialization, reading, and conversion functions
 * for the ADC module. Supports single-ended sampling.
 *
 * MISRA C:2012 compliant for embedded systems.
 ******************************************************************************/

#ifndef ADC_H_
#define ADC_H_

#include <stdint.h>

 /* ==============================
  * ADC Module Definitions
  * ============================== */
#define ADC_MODULE_0        (0U)
#define ADC_MODULE_1        (1U)

  /* ==============================
   * ADC Sample Sequencer Definitions
   * ============================== */
#define ADC_SS0             (0U)
#define ADC_SS1             (1U)
#define ADC_SS2             (2U)
#define ADC_SS3             (3U)

   /* ==============================
	* ADC Channel Definitions
	* ============================== */
#define ADC_CHANNEL_0       (0U)
#define ADC_CHANNEL_1       (1U)
#define ADC_CHANNEL_2       (2U)
#define ADC_CHANNEL_3       (3U)
#define ADC_CHANNEL_4       (4U)
#define ADC_CHANNEL_5       (5U)
#define ADC_CHANNEL_6       (6U)
#define ADC_CHANNEL_7       (7U)
#define ADC_CHANNEL_8       (8U)
#define ADC_CHANNEL_9       (9U)
#define ADC_CHANNEL_10      (10U)
#define ADC_CHANNEL_11      (11U)

	/* ==============================
	 * ADC Resolution
	 * ============================== */
#define ADC_MAX_VALUE       (4095UL)

	 /* ==============================
	  * Function Prototypes
	  * ============================== */

	  /**
	   * @brief Initializes ADC0 Sequencer 3 for single-ended sampling.
	   *
	   * @param channel ADC channel to be used (0-11).
	   */
void ADC_Init(uint8_t channel);

/**
 * @brief Reads a single sample from ADC0 Sequencer 3.
 *
 * @return uint16_t 12-bit ADC conversion result (0-4095).
 */
uint16_t ADC_Read(void);

/**
 * @brief Converts ADC value to millivolts (3.3V reference).
 *
 * @param adcValue Raw ADC value.
 * @return uint32_t Value in millivolts.
 */
uint32_t ADC_ToMillivolts(uint16_t adcValue);

#endif /* ADC_H_ */
