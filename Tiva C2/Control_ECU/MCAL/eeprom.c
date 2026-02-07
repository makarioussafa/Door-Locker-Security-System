/******************************************************************************
 * @file    eeprom.c
 * @author  Makarious Safa
 * @date    18 Dec 2025
 * @brief   EEPROM driver source file for TM4C123GH6PM
 ******************************************************************************/

#include "eeprom.h"
#include "tm4c123gh6pm.h"

 /* ================= Private Functions ================= */

 /**
  * @brief  Wait until EEPROM finishes current operation.
  * @return EEPROM_SUCCESS, EEPROM_ERROR, or EEPROM_TIMEOUT
  */
static uint8_t EEPROM_WaitDone(void)
{
    uint32_t timeout = 1000000U;

    while ((EEPROM_EEDONE_R & EEPROM_EEDONE_WORKING) && (timeout > 0U))
    {
        timeout--;
    }

    if (timeout == 0U)
    {
        return EEPROM_TIMEOUT;
    }

    if (EEPROM_EEDONE_R & (EEPROM_EEDONE_INVPL | EEPROM_EEDONE_NOPERM))
    {
        return EEPROM_ERROR;
    }

    return EEPROM_SUCCESS;
}

/* ================= Public Functions ================= */

uint8_t EEPROM_Init(void)
{
    uint32_t timeout = 1000000U;

    /* Enable EEPROM clock */
    SYSCTL_RCGCEEPROM_R |= 0x01U;

    /* Wait for EEPROM module */
    while (((SYSCTL_RCGCEEPROM_R & 0x01U) == 0U) && (timeout > 0U))
    {
        timeout--;
    }

    if (timeout == 0U)
    {
        return EEPROM_ERROR;
    }

    /* Small stabilization delay */
    for (timeout = 0U; timeout < 6U; timeout++) {}

    /* Wait until EEPROM ready */
    timeout = 1000000U;
    while ((EEPROM_EEDONE_R & EEPROM_EEDONE_WORKING) && (timeout > 0U))
    {
        timeout--;
    }

    if (timeout == 0U)
    {
        return EEPROM_ERROR;
    }

    /* Hardware error check */
    if (EEPROM_EESUPP_R & 0x0CU)
    {
        return EEPROM_ERROR;
    }

    /* Reset address */
    EEPROM_EEBLOCK_R = 0U;
    EEPROM_EEOFFSET_R = 0U;

    return EEPROM_SUCCESS;
}

uint8_t EEPROM_WriteWord(uint32_t block, uint32_t offset, uint32_t data)
{
    if ((block >= EEPROM_TOTAL_BLOCKS) || (offset >= EEPROM_BLOCK_SIZE))
    {
        return EEPROM_ERROR;
    }

    EEPROM_EEBLOCK_R = block;
    EEPROM_EEOFFSET_R = offset;
    EEPROM_EERDWR_R = data;

    return EEPROM_WaitDone();
}

uint8_t EEPROM_ReadWord(uint32_t block, uint32_t offset, uint32_t* data)
{
    if ((block >= EEPROM_TOTAL_BLOCKS) ||
        (offset >= EEPROM_BLOCK_SIZE) ||
        (data == 0))
    {
        return EEPROM_ERROR;
    }

    EEPROM_EEBLOCK_R = block;
    EEPROM_EEOFFSET_R = offset;
    *data = EEPROM_EERDWR_R;

    return EEPROM_SUCCESS;
}

uint8_t EEPROM_WriteBuffer(uint32_t block, uint32_t offset,
    const uint8_t* buffer, uint32_t length)
{
    uint32_t i, word;
    uint32_t curBlock = block;
    uint32_t curOffset = offset;
    uint8_t  status;

    if ((buffer == 0) || ((length % 4U) != 0U))
    {
        return EEPROM_ERROR;
    }

    for (i = 0U; i < length; i += 4U)
    {
        word = (uint32_t)buffer[i]
            | ((uint32_t)buffer[i + 1] << 8)
            | ((uint32_t)buffer[i + 2] << 16)
            | ((uint32_t)buffer[i + 3] << 24);

        status = EEPROM_WriteWord(curBlock, curOffset, word);
        if (status != EEPROM_SUCCESS)
        {
            return status;
        }

        curOffset++;
        if (curOffset >= EEPROM_BLOCK_SIZE)
        {
            curOffset = 0U;
            curBlock++;
            if (curBlock >= EEPROM_TOTAL_BLOCKS)
            {
                return EEPROM_ERROR;
            }
        }
    }

    return EEPROM_SUCCESS;
}

uint8_t EEPROM_ReadBuffer(uint32_t block, uint32_t offset,
    uint8_t* buffer, uint32_t length)
{
    uint32_t i, word;
    uint32_t curBlock = block;
    uint32_t curOffset = offset;
    uint8_t  status;

    if ((buffer == 0) || ((length % 4U) != 0U))
    {
        return EEPROM_ERROR;
    }

    for (i = 0U; i < length; i += 4U)
    {
        status = EEPROM_ReadWord(curBlock, curOffset, &word);
        if (status != EEPROM_SUCCESS)
        {
            return status;
        }

        buffer[i] = (uint8_t)(word);
        buffer[i + 1] = (uint8_t)(word >> 8);
        buffer[i + 2] = (uint8_t)(word >> 16);
        buffer[i + 3] = (uint8_t)(word >> 24);

        curOffset++;
        if (curOffset >= EEPROM_BLOCK_SIZE)
        {
            curOffset = 0U;
            curBlock++;
            if (curBlock >= EEPROM_TOTAL_BLOCKS)
            {
                return EEPROM_ERROR;
            }
        }
    }

    return EEPROM_SUCCESS;
}

uint8_t EEPROM_MassErase(void)
{
    uint32_t i, j;
    uint8_t status;

    for (i = 0U; i < EEPROM_TOTAL_BLOCKS; i++)
    {
        for (j = 0U; j < EEPROM_BLOCK_SIZE; j++)
        {
            status = EEPROM_WriteWord(i, j, 0xFFFFFFFFU);
            if (status != EEPROM_SUCCESS)
            {
                return status;
            }
        }
    }

    return EEPROM_SUCCESS;
}
