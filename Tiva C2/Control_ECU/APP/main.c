/******************************************************************************
 * File: main_control.c
 * Author: Makarious Safa
 * Date: 19 Dec 2025
 * Description:
 *   Control_ECU main application for Smart Door Lock System
 *   - Communicates with HMI_ECU via UART1
 *   - Manages password verification (EEPROM)
 *   - Controls motor (open/close door)
 *   - Handles alarm and lockout
 *   - Reads waiting time from potentiometer
 ******************************************************************************/

#include <stdint.h>
#include <string.h>
#include "tm4c123gh6pm.h"
#include "systick.h"
#include "uart.h"          
#include "eeprom.h"
#include "motor.h"         
#include "buzzer.h"
#include "dio.h"
#include "potentiometer.h"

 /* ================= EEPROM Blocks ================= */

#define BLK_FLAG    0
#define BLK_PASS    1
#define BLK_TIME    2
#define MAGIC_KEY   0x12345678

/* ================= HMI Handshake ================= */

#define HMI_READY_BYTE  0xB0

/* ================= Status Codes ================= */

#define STATUS_READY        0x10
#define STATUS_NEED_SETUP   0x11
#define STATUS_PASS_OK      0x12
#define STATUS_PASS_FAIL    0x13
#define STATUS_LOCKOUT      0x14
#define STATUS_DOOR_OPENING 0x15
#define STATUS_DOOR_WAITING 0x16
#define STATUS_DOOR_CLOSING 0x17
#define STATUS_OP_DONE      0x18

/* ================= Command Codes ================= */

#define CMD_CHECK_PASS      0xA1
#define CMD_VERIFY_PASS     0xA2
#define CMD_SET_TIMEOUT     0xA3
#define CMD_CHANGE_PASS     0xA4

/* ================= Global Variables ================= */

uint8_t  g_wrong_attempts = 0;
uint32_t g_timeout_sec = 5;   // Default waiting time (seconds)

/* ================= Private Functions ================= */

/**
 * @brief Wait until HMI sends ready byte
 */
static void WaitHMIReady(void)
{
    uint8_t rx = 0;

    while (rx != HMI_READY_BYTE)
    {
        rx = UART1_ReceiveChar();
        DelayMs(10);
    }
}

/**
 * @brief Alarm routine (buzzer + red LED blinking)
 */
static void Alarm_Routine(void)
{
    for (int i = 0; i < 14; i++)
    {
        Buzzer_On();
        DIO_WritePin(PORTF, PIN1, HIGH);   // Red LED
        DelayMs(200);

        Buzzer_Off();
        DIO_WritePin(PORTF, PIN1, LOW);
        DelayMs(200);
    }

    g_wrong_attempts = 0;
}

/* ================= Main Function ================= */

int main(void)
{
    uint8_t  cmd;
    char     rxPass[12]     __attribute__((aligned(4)));
    char     storedPass[12] __attribute__((aligned(4)));
    uint32_t eepromVal = 0;
    uint32_t magicFlag = 0;

    /* ---------- Initialization ---------- */

    SysTick_Init(40000, SYSTICK_NOINT);   // Polling mode
    UART1_Init();
    EEPROM_Init();
    Buzzer_Init();
    Motor_Init();
    Motor_Stop();
    POT_Init();

    /* LEDs: PF1=Red, PF2=Blue, PF3=Green */
    DIO_Init(PORTF, PIN1, OUTPUT);
    DIO_Init(PORTF, PIN2, OUTPUT);
    DIO_Init(PORTF, PIN3, OUTPUT);

    /* ---------- Read EEPROM ---------- */

    EEPROM_ReadWord(BLK_FLAG, 0, &magicFlag);
    EEPROM_ReadBuffer(BLK_PASS, 0, (uint8_t*)storedPass, 8);
    storedPass[5] = '\0';   // password = 5 digits

    DelayMs(2000);

    /* ---------- Handshake with HMI ---------- */

    WaitHMIReady();

    if ((magicFlag == MAGIC_KEY) && ((uint8_t)storedPass[0] != 0xFF))
    {
        EEPROM_ReadWord(BLK_TIME, 0, &eepromVal);
        if (eepromVal > 0 && eepromVal <= 60)
        {
            g_timeout_sec = eepromVal;
        }

        UART1_SendChar(STATUS_READY);
    }
    else
    {
        UART1_SendChar(STATUS_NEED_SETUP);
        strcpy(storedPass, "00000");
    }

    /* ================= Main Loop ================= */

    while (1)
    {
        cmd = UART1_ReceiveChar();

        /* Data received indication (Green LED) */
        DIO_WritePin(PORTF, PIN3, HIGH);
        DelayMs(100);
        DIO_WritePin(PORTF, PIN3, LOW);

        switch (cmd)
        {
        case CMD_CHECK_PASS:
        {
            for (int i = 0; i < 5; i++)
                rxPass[i] = UART1_ReceiveChar();
            rxPass[5] = '\0';

            if (strncmp(rxPass, storedPass, 5) == 0)
            {
                g_wrong_attempts = 0;
                UART1_SendChar(STATUS_PASS_OK);

                DIO_WritePin(PORTF, PIN2, HIGH); // Blue LED

                /* Open Door */
                UART1_SendChar(STATUS_DOOR_OPENING);
                Motor_RotateCW();
                DelayMs(3000);
                Motor_Stop();

                /* Waiting Time */
                UART1_SendChar(STATUS_DOOR_WAITING);
                g_timeout_sec = POT_ReadMapped(5, 30);
                DelayMs(g_timeout_sec * 1000);

                /* Close Door */
                UART1_SendChar(STATUS_DOOR_CLOSING);
                Motor_RotateCCW();
                DelayMs(3000);
                Motor_Stop();

                DIO_WritePin(PORTF, PIN2, LOW);
                UART1_SendChar(STATUS_OP_DONE);
            }
            else
            {
                g_wrong_attempts++;

                if (g_wrong_attempts >= 3)
                {
                    UART1_SendChar(STATUS_LOCKOUT);
                    Alarm_Routine();
                }
                else
                {
                    DIO_WritePin(PORTF, PIN1, HIGH);
                    UART1_SendChar(STATUS_PASS_FAIL);
                    DelayMs(1500);
                    DIO_WritePin(PORTF, PIN1, LOW);
                }
            }
            break;
        }

        case CMD_VERIFY_PASS:
        {
            for (int i = 0; i < 5; i++)
                rxPass[i] = UART1_ReceiveChar();
            rxPass[5] = '\0';

            if (strncmp(rxPass, storedPass, 5) == 0)
            {
