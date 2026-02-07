/******************************************************************************
 * @file    systick.h
 * @author  Makarious Safa
 * @date    12 Dec 2025
 * @brief   SysTick timer driver for TM4C123GH6PM.
 *
 * @details
 * Provides initialization, delay, and optional interrupt handling
 * for SysTick timer (1ms resolution typical).
 *
 * MISRA C:2012 compliant for embedded systems.
 ******************************************************************************/

#ifndef SYSTICK_H_
#define SYSTICK_H_

#include <stdint.h>

 /* ==============================
  * SysTick Modes
  * ============================== */
#define SYSTICK_NOINT   (0U)
#define SYSTICK_INT     (1U)

  /* ==============================
   * Function Prototypes
   * ============================== */

   /**
	* @brief Initializes SysTick timer.
	*
	* @param reload Timer reload value.
	* @param mode SYSTICK_NOINT or SYSTICK_INT
	*/
void SysTick_Init(uint32_t reload, uint8_t mode);

/**
 * @brief Delay for a specified number of milliseconds.
 *
 * Only works in polling mode (SYSTICK_NOINT).
 *
 * @param ms Number of milliseconds to delay.
 */
void DelayMs(uint32_t ms);

/**
 * @brief SysTick interrupt handler.
 *
 * Called automatically when SysTick interrupt occurs.
 */
void SystickHandler(void);

#endif /* SYSTICK_H_ */
