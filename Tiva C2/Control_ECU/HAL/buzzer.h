/******************************************************************************
 * @file    buzzer.h
 * @author  Makarious Safa
 * @date    17 Dec 2025
 * @brief   Buzzer driver interface for TM4C123GH6PM
 *
 * @details
 * Provides basic control functions for a buzzer connected to PA7.
 * Supports ON/OFF control, single beep, and alarm pattern.
 ******************************************************************************/

#ifndef BUZZER_H_
#define BUZZER_H_

#include <stdint.h>

 /* ===== Function Prototypes ===== */

 /**
  * @brief  Initialize the buzzer GPIO pin.
  *         Configures the buzzer pin as output and turns it OFF.
  */
void Buzzer_Init(void);

/**
 * @brief  Turn the buzzer ON.
 */
void Buzzer_On(void);

/**
 * @brief  Turn the buzzer OFF.
 */
void Buzzer_Off(void);

/**
 * @brief  Generate a single beep for a specified time.
 * @param  time_ms Duration of the beep in milliseconds.
 */
void Buzzer_Beep(uint32_t time_ms);

/**
 * @brief  Generate an alarm sound for a number of seconds.
 * @param  seconds Number of alarm cycles (ON/OFF periods).
 */
void Buzzer_Alarm(uint8_t seconds);

#endif /* BUZZER_H_ */
