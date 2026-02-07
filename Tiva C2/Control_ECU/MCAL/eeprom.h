/******************************************************************************
 * @file    eeprom.h
 * @author  Makarious Safa
 * @date    18 Dec 2025
 * @brief   EEPROM driver interface for TM4C123GH6PM (Register Level)
 *
 * @details
 * EEPROM specifications:
 *  - Total size   : 2 KB (2048 bytes)
 *  - Organization : 32 blocks × 16 words
 *  - Word size    : 32-bit (4 bytes)
 ******************************************************************************/

#ifndef EEPROM_H_
#define EEPROM_H_

#include <stdint.h>

 /* ================= Return Status ================= */

#define EEPROM_SUCCESS      0U
#define EEPROM_ERROR        1U
#define EEPROM_TIMEOUT      2U

/* ================= EEPROM Configuration ================= */

#define EEPROM_BLOCK_SIZE   16U     /* Words per block */
#define EEPROM_WORD_SIZE    4U      /* Bytes per word */
#define EEPROM_TOTAL_BLOCKS 32U
#define EEPROM_TOTAL_SIZE   2048U   /* Bytes */

/* ================= EEDONE Register Bits ================= */

#define EEPROM_EEDONE_WORKING   0x00000001U
#define EEPROM_EEDONE_INVPL     0x00000100U
#define EEPROM_EEDONE_NOPERM    0x00000010U
#define EEPROM_EEDONE_WRBUSY    0x00000020U
#define EEPROM_EEDONE_WKCOPY    0x00000008U
#define EEPROM_EEDONE_WKERASE   0x00000004U

/* ================= Function Prototypes ================= */

/**
 * @brief  Initialize EEPROM module.
 * @return EEPROM_SUCCESS or EEPROM_ERROR
 */
uint8_t EEPROM_Init(void);

/**
 * @brief  Write one 32-bit word to EEPROM.
 */
uint8_t EEPROM_WriteWord(uint32_t block, uint32_t offset, uint32_t data);

/**
 * @brief  Read one 32-bit word from EEPROM.
 */
uint8_t EEPROM_ReadWord(uint32_t block, uint32_t offset, uint32_t* data);

/**
 * @brief  Write buffer (multiple of 4 bytes) to EEPROM.
 */
uint8_t EEPROM_WriteBuffer(uint32_t block, uint32_t offset,
    const uint8_t* buffer, uint32_t length);

/**
 * @brief  Read buffer (multiple of 4 bytes) from EEPROM.
 */
uint8_t EEPROM_ReadBuffer(uint32_t block, uint32_t offset,
    uint8_t* buffer, uint32_t length);

/**
 * @brief  Erase entire EEPROM.
 */
uint8_t EEPROM_MassErase(void);

#endif /* EEPROM_H_ */
