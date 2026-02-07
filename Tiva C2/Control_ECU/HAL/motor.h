/******************************************************************************
 * @file    motor.h
 * @author  Makarious Safa
 * @date    17 Dec 2025
 * @brief   DC motor driver interface for TM4C123GH6PM
 *
 * @details
 * Provides basic control functions for a DC motor using two control pins
 * (IN1, IN2) connected to Port C.
 ******************************************************************************/

#ifndef MOTOR_H_
#define MOTOR_H_

#include <stdint.h>

 /* ===== Function Prototypes ===== */

 /**
  * @brief  Initialize motor control pins.
  *         Configures motor pins as outputs and stops the motor.
  */
void Motor_Init(void);

/**
 * @brief  Rotate the motor clockwise.
 */
void Motor_RotateCW(void);

/**
 * @brief  Rotate the motor counter-clockwise.
 */
void Motor_RotateCCW(void);

/**
 * @brief  Stop the motor.
 */
void Motor_Stop(void);

#endif /* MOTOR_H_ */
