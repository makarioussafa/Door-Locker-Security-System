/******************************************************************************
 * @file    lcd.h
 * @author  Makarious Safa
 * @date    15 Dec 2025
 * @brief   LCD driver interface (4-bit / 8-bit modes).
 *
 * @details
 * This file contains LCD command macros and public function
 * prototypes for controlling a character LCD.
 *
 * Pin Configuration:
 *   RS  -> PB0 (Register Select: 0 = Command, 1 = Data)
 *   RW  -> GND (Write Only)
 *   EN  -> PB1 (Enable)
 *   D4  -> PB2
 *   D5  -> PB3
 *   D6  -> PB4
 *   D7  -> PB5
 *
 * This driver follows MISRA C:2012 guidelines
 * suitable for embedded systems.
 ******************************************************************************/

#ifndef LCD_H_
#define LCD_H_

#include <stdint.h>

 /* ==============================
  * LCD Command Definitions
  * ============================== */
#define LCD_CLEAR           (0x01U)    /* Clear display */
#define LCD_HOME            (0x02U)    /* Return cursor to home */
#define LCD_ENTRY_MODE      (0x06U)    /* Increment cursor, no shift */
#define LCD_DISPLAY_ON      (0x0CU)    /* Display ON, cursor OFF */
#define LCD_DISPLAY_OFF     (0x08U)    /* Display OFF */
#define LCD_CURSOR_ON       (0x0EU)    /* Cursor ON */
#define LCD_CURSOR_BLINK    (0x0FU)    /* Cursor ON, blink ON */
#define LCD_SHIFT_LEFT      (0x18U)    /* Shift display left */
#define LCD_SHIFT_RIGHT     (0x1CU)    /* Shift display right */
#define LCD_4BIT_MODE       (0x28U)    /* 4-bit mode, 2 lines, 5x8 font */
#define LCD_8BIT_MODE       (0x38U)    /* 8-bit mode, 2 lines, 5x8 font */

  /* ==============================
   * LCD DDRAM Addresses
   * ============================== */
#define LCD_LINE1           (0x80U)    /* Line 1 base address */
#define LCD_LINE2           (0xC0U)    /* Line 2 base address */

   /* ==============================
	* Function Prototypes
	* ============================== */

	/**
	 * @brief Initializes the LCD.
	 *
	 * Initializes the LCD in 4-bit mode.
	 * Must be called before using any other LCD function.
	 */
void LCD_Init(void);

/**
 * @brief Sends a command to the LCD.
 *
 * @param command LCD command byte (RS = 0).
 */
void LCD_SendCommand(uint8_t command);

/**
 * @brief Sends data to be displayed on the LCD.
 *
 * @param data Data byte (RS = 1).
 */
void LCD_SendData(uint8_t data);

/**
 * @brief Clears the LCD display and returns cursor to home.
 */
void LCD_Clear(void);

/**
 * @brief Sets the LCD cursor position.
 *
 * @param row Row number (0 or 1).
 * @param col Column number (0 to 15).
 */
void LCD_SetCursor(uint8_t row, uint8_t col);

/**
 * @brief Writes a string to the LCD.
 *
 * @param str Pointer to null-terminated string.
 */
void LCD_WriteString(const char* str);

/**
 * @brief Writes a single character to the LCD.
 *
 * @param c Character to be displayed.
 */
void LCD_WriteChar(char c);

#endif /* LCD_H_ */
