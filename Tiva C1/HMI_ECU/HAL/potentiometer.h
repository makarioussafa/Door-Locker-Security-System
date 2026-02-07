/******************************************************************************
 * @file    potentiometer.h
 * @author  Makarious Safa
 * @date    16 Dec 2025
 * @brief   Potentiometer driver interface using ADC (PE3 / AIN0).
 *
 * @details
 * Provides initialization and mapped reading functions
 * for a potentiometer connected to PE3 (ADC channel 0).
 *
 * The driver follows MISRA C:2012 guidelines suitable
 * for embedded systems.
 ******************************************************************************/

#ifndef POTENTIOMETER_H_
#define POTENTIOMETER_H_

#include <stdint.h>

 /* ==============================
  * Hardware Configuration
  * ============================== */
#define POT_PIN         (3U)    /* PE3 */
#define POT_ADC_CHANNEL (0U)    /* AIN0 */

  /* ==============================
   * Function Prototypes
   * ============================== */

   /**
	* @brief Initializes the potentiometer (ADC on PE3).
	*/
void POT_Init(void);

/**
 * @brief Reads potentiometer and maps to a custom range.
 *
 * @param min Minimum mapped value.
 * @param max Maximum mapped value.
 * @return uint32_t Mapped potentiometer value.
 */
uint32_t POT_ReadMapped(uint32_t min, uint32_t max);

#endif /* POTENTIOMETER_H_ */
