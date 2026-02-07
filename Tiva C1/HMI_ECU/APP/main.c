/******************************************************************************
 * @file    main_hmi.c
 * @author  Makarious Safa
 * @date    19 Dec 2025
 * @brief   HMI_ECU application for smart door system.
 *
 * @details
 * Handles user interaction via Keypad, LCD, Potentiometer, and RGB LEDs.
 * Communicates with Control_ECU via UART1. Supports:
 *   - First-time password setup
 *   - Door open with password verification
 *   - Change password
 *   - Configure door hold timer using potentiometer
 *
 * MISRA C:2012 compliant for embedded systems.
 ******************************************************************************/

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "tm4c123gh6pm.h"
#include "systick.h"
#include "uart.h"
#include "lcd.h"
#include "keypad.h"
#include "potentiometer.h"
#include "dio.h"
#include "rgb.h"

 /* ===== Commands sent to Control_ECU ===== */
#define CMD_CHECK_PASS      (0xA1U)
#define CMD_VERIFY_PASS     (0xA2U)
#define CMD_SET_TIMEOUT     (0xA3U)
#define CMD_CHANGE_PASS     (0xA4U)

/* ===== Status received from Control_ECU ===== */
#define STATUS_READY        (0x10U)
#define STATUS_NEED_SETUP   (0x11U)
#define STATUS_PASS_OK      (0x12U)
#define STATUS_PASS_FAIL    (0x13U)
#define STATUS_LOCKOUT      (0x14U)
#define STATUS_DOOR_OPENING (0x15U)
#define STATUS_DOOR_WAITING (0x16U)
#define STATUS_DOOR_CLOSING (0x17U)
#define STATUS_OP_DONE      (0x18U)

/* ===== Boot handshake byte (HMI -> Control) ===== */
#define HMI_READY_BYTE      (0xB0U)

/* ===== Password buffer sizes ===== */
#define PASS_LEN            (5U)
#define BUFFER_SIZE         (10U)

/* --------------------- Function Prototypes --------------------- */
static uint8_t GetPasswordInput(char* buffer);
static uint8_t WaitBootStatus(void);
static void FirstTimeSetup(void);

/* Global buffers */
static char passBuffer[BUFFER_SIZE];
static char confirmBuffer[BUFFER_SIZE];
static uint32_t potSec = 5U;

/* ============================== Functions ============================== */

/* Read 5-digit password from keypad */
static uint8_t GetPasswordInput(char* buffer)
{
    uint8_t i = 0U;
    char key = '\0';

    (void)memset(buffer, 0, BUFFER_SIZE);
    LCD_SetCursor(1U, 0U);

    while (i < PASS_LEN)
    {
        key = Keypad_GetKey();

        if (key != '\0')
        {
            if (key == 'A')
            {
                return 0U; /* Abort */
            }
            else if ((key >= '0') && (key <= '9'))
            {
                buffer[i] = key;
                LCD_SetCursor(1U, i);
                LCD_WriteChar('*');
                i++;
            }
            else if (key == 'C')
            {
                i = 0U;
                (void)memset(buffer, 0, BUFFER_SIZE);
                LCD_SetCursor(1U, 0U);
                LCD_WriteString("                ");
                LCD_SetCursor(1U, 0U);
            }
            else if (key == 'D')
            {
                if (i > 0U)
                {
                    i--;
                    buffer[i] = '\0';
                    LCD_SetCursor(1U, i);
                    LCD_WriteChar(' ');
                    LCD_SetCursor(1U, i);
                }
            }
            DelayMs(300U); /* Debounce */
        }
    }

    buffer[PASS_LEN] = '\0';
    return 1U;
}

/* Wait for valid boot status from Control_ECU */
static uint8_t WaitBootStatus(void)
{
    uint8_t status = 0U;

    UART1_SendChar(HMI_READY_BYTE);

    while (1U)
    {
        status = UART1_ReceiveChar();

        if ((status == STATUS_READY) || (status == STATUS_NEED_SETUP))
        {
            return status;
        }

        DelayMs(10U);
    }
}

/* First-time system password setup */
static void FirstTimeSetup(void)
{
    while (1U)
    {
        LCD_Clear();
        LCD_WriteString("Create Pass:");

        if (GetPasswordInput(passBuffer) == 0U)
        {
            continue;
        }

        DelayMs(500U);

        LCD_Clear();
        LCD_WriteString("Confirm Pass:");

        if (GetPasswordInput(confirmBuffer) == 0U)
        {
            continue;
        }

        if (strncmp(passBuffer, confirmBuffer, PASS_LEN) == 0)
        {
            LCD_Clear();
            LCD_WriteString("Saving...");

            UART1_SendChar(CMD_CHANGE_PASS);
            UART1_SendString(passBuffer);

            while (UART1_ReceiveChar() != STATUS_OP_DONE)
            {
                /* Wait for operation done */
            }

            LCD_Clear();
            LCD_WriteString("Setup Done!");
            DelayMs(1500U);
            return;
        }
        else
        {
            LCD_Clear();
            LCD_WriteString("Pass Mismatch!");
            RGB_SetColor(RGB_RED);
            DelayMs(2000U);
            RGB_SetColor(RGB_OFF);
        }
    }
}

/* ============================== Main ============================== */
int main(void)
{
    char key = '\0';
    uint8_t bootStatus = 0U;

    /* Initialize peripherals */
    SysTick_Init(40000U, SYSTICK_NOINT);
    UART1_Init();
    LCD_Init();
    Keypad_Init();
    POT_Init();
    RGB_Init();

    LCD_Clear();
    LCD_WriteString("System Boot...");

    bootStatus = WaitBootStatus();

    if (bootStatus == STATUS_NEED_SETUP)
    {
        FirstTimeSetup();
    }
    else
    {
        LCD_Clear();
        LCD_WriteString("System Ready");
        DelayMs(1000U);
    }

    /* Main operation loop */
    while (1U)
    {
        LCD_Clear();
        LCD_WriteString("1:Open 2:Pass");
        LCD_SetCursor(1U, 0U);
        LCD_WriteString("3:Config Timer");

        key = '\0';
        while (key == '\0')
        {
            key = Keypad_GetKey();
        }
        DelayMs(300U);

        /* ----- Option 1: Open Door ----- */
        if (key == '1')
        {
            LCD_Clear();
            LCD_WriteString("Enter Pass:");

            if (GetPasswordInput(passBuffer) == 0U)
            {
                continue;
            }

            LCD_Clear();
            LCD_WriteString("Checking...");

            UART1_SendChar(CMD_CHECK_PASS);
            UART1_SendString(passBuffer);

            uint8_t status = UART1_ReceiveChar();

            if (status == STATUS_PASS_OK)
            {
                RGB_SetColor(RGB_BLUE);

                while (1U)
                {
                    uint8_t motorState = UART1_ReceiveChar();

                    if (motorState == STATUS_DOOR_OPENING)
                    {
                        LCD_Clear();
                        LCD_WriteString("Door Opening...");
                    }
                    else if (motorState == STATUS_DOOR_WAITING)
                    {
                        potSec = POT_ReadMapped(5U, 30U);
                        char buf[16] = { 0 };
                        (void)sprintf(buf, "Hold Time:%lus", potSec);
                        LCD_Clear();
                        LCD_WriteString(buf);
                    }
                    else if (motorState == STATUS_DOOR_CLOSING)
                    {
                        LCD_Clear();
                        LCD_WriteString("Door Closing...");
                    }
                    else if (motorState == STATUS_OP_DONE)
                    {
                        LCD_Clear();
                        LCD_WriteString("Door Closed.");
                        RGB_SetColor(RGB_OFF);
                        DelayMs(1000U);
                        break;
                    }
                }
            }
            else if (status == STATUS_LOCKOUT)
            {
                LCD_Clear();
                LCD_WriteString("!! ALARM !!");

                for (uint8_t i = 0U; i < 5U; i++)
                {
                    RGB_SetColor(RGB_RED);
                    DelayMs(500U);
                    RGB_SetColor(RGB_OFF);
                    DelayMs(500U);
                }
            }
            else
            {
                LCD_Clear();
                LCD_WriteString("Wrong Password");
                RGB_SetColor(RGB_RED);
                DelayMs(1500U);
                RGB_SetColor(RGB_OFF);
            }
        }

        /* ----- Option 2: Change Password ----- */
        else if (key == '2')
        {
            LCD_Clear();
            LCD_WriteString("Old Pass:");

            if (GetPasswordInput(passBuffer) == 0U)
            {
                continue;
            }

            LCD_Clear();
            LCD_WriteString("Verifying...");

            UART1_SendChar(CMD_VERIFY_PASS);
            UART1_SendString(passBuffer);

            if (UART1_ReceiveChar() == STATUS_PASS_OK)
            {
                LCD_Clear();
                LCD_WriteString("New Pass:");

                if (GetPasswordInput(passBuffer) == 0U)
                {
                    continue;
                }

                LCD_Clear();
                LCD_WriteString("Confirm Pass:");

                if (GetPasswordInput(confirmBuffer) == 0U)
                {
                    continue;
                }

                if (strncmp(passBuffer, confirmBuffer, PASS_LEN) == 0)
                {
                    LCD_Clear();
                    LCD_WriteString("Saving...");
                    UART1_SendChar(CMD_CHANGE_PASS);
                    UART1_SendString(passBuffer);

                    while (UART1_ReceiveChar() != STATUS_OP_DONE)
                    {
                        /* Wait for operation done */
                    }

                    LCD_Clear();
                    LCD_WriteString("Pass Changed!");
                    DelayMs(1500U);
                }
                else
                {
                    LCD_Clear();
                    LCD_WriteString("Mismatch!");
                    RGB_SetColor(RGB_RED);
                    DelayMs(1500U);
                    RGB_SetColor(RGB_OFF);
                }
            }
            else
            {
                LCD_Clear();
                LCD_WriteString("Wrong Old Pass");
                RGB_SetColor(RGB_RED);
                DelayMs(1500U);
                RGB_SetColor(RGB_OFF);
            }
        }

        /* ----- Option 3: Configure Timer ----- */
        else if (key == '3')
        {
            LCD_Clear();
            LCD_WriteString("Turn Pot...");

            while (1U)
            {
                char k = Keypad_GetKey();

                if (k == '#')
                {
                    UART1_SendChar(CMD_SET_TIMEOUT);
                    UART1_SendChar((uint8_t)potSec);

                    LCD_Clear();
                    LCD_WriteString("Time Saved!");
                    DelayMs(1000U);
                    break;
                }

                if (k == 'A')
                {
                    break;
                }

                potSec = POT_ReadMapped(5U, 30U);
                char buf[16] = { 0 };
                (void)sprintf(buf, "Hold Time:%lus", potSec);
                LCD_SetCursor(1U, 0U);
                LCD_WriteString("                ");
                LCD_SetCursor(1U, 0U);
                LCD_WriteString(buf);

                DelayMs(200U);
            }
        }
    }
}
