/******************************************************************************
 * @file    keypad.h
 * @author  Makarious Safa
 * @date    15 Dec 2025
 * @brief   Keypad driver interface for 4x4 matrix keypad.
 *
 * @details
 * This file contains the public macros, data types, and function
 * prototypes required to interface with a 4x4 matrix keypad.
 *
 * The driver is designed following MISRA C:2012 guidelines
 * suitable for embedded systems applications.
 ******************************************************************************/

#ifndef KEYPAD_H_
#define KEYPAD_H_

#include <stdint.h>

 /* ==============================
  * Keypad Configuration Macros
  * ============================== */
#define KEYPAD_ROWS    (4U)
#define KEYPAD_COLS    (4U)

  /* ==============================
   * Keypad Mapping Table
   * ============================== */
   /*
	* This constant array defines the character corresponding
	* to each row and column of the keypad.
	*/
extern const char keypad_codes[KEYPAD_ROWS][KEYPAD_COLS];

/* ==============================
 * Function Prototypes
 * ============================== */

 /**
  * @brief Initializes the keypad GPIO pins.
  *
  * This function configures all keypad rows as outputs
  * and columns as inputs (or vice versa depending on design).
  * It must be called once before using Keypad_GetKey().
  */
void Keypad_Init(void);

/**
 * @brief Scans the keypad and returns the pressed key.
 *
 * @return char
 *         - Pressed key character
 *         - '\0' if no key is pressed
 */
char Keypad_GetKey(void);

#endif /* KEYPAD_H_ */
