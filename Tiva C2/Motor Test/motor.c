/******************************************************************************
 * @file    motor.c
 * @author  Makarious Safa
 * @date    17 Dec 2025
 * @brief   DC motor driver source file
 *
 * @details
 * Controls a DC motor using two GPIO pins:
 *  - IN1 = PC6
 *  - IN2 = PC7
 * Motor states:
 *  - CW  : IN1 = HIGH, IN2 = LOW
 *  - CCW : IN1 = LOW,  IN2 = HIGH
 *  - STOP: IN1 = LOW,  IN2 = LOW
 ******************************************************************************/

#include "motor.h"
#include "dio.h"

 /* ===== Motor Hardware Configuration ===== */
#define MOTOR_PORT      PORTC   /**< Motor GPIO Port */
#define MOTOR_IN1       PIN6    /**< Motor input IN1 */
#define MOTOR_IN2       PIN7    /**< Motor input IN2 */

/* ===== Function Definitions ===== */

void Motor_Init(void)
{
    /* Configure motor control pins as outputs */
    DIO_Init(MOTOR_PORT, MOTOR_IN1, OUTPUT);
    DIO_Init(MOTOR_PORT, MOTOR_IN2, OUTPUT);

    /* Ensure motor is stopped initially */
    DIO_WritePin(MOTOR_PORT, MOTOR_IN1, LOW);
    DIO_WritePin(MOTOR_PORT, MOTOR_IN2, LOW);
}

void Motor_RotateCW(void)
{
    /* Clockwise rotation: IN1 = HIGH, IN2 = LOW */
    DIO_WritePin(MOTOR_PORT, MOTOR_IN1, HIGH);
    DIO_WritePin(MOTOR_PORT, MOTOR_IN2, LOW);
}

void Motor_RotateCCW(void)
{
    /* Counter-clockwise rotation: IN1 = LOW, IN2 = HIGH */
    DIO_WritePin(MOTOR_PORT, MOTOR_IN1, LOW);
    DIO_WritePin(MOTOR_PORT, MOTOR_IN2, HIGH);
}

void Motor_Stop(void)
{
    /* Stop motor: IN1 = LOW, IN2 = LOW */
    DIO_WritePin(MOTOR_PORT, MOTOR_IN1, LOW);
    DIO_WritePin(MOTOR_PORT, MOTOR_IN2, LOW);
}
