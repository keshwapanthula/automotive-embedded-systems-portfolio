/**
 * @file crypto_manager.h
 * @brief Security and Cryptographic Module Header
 * @version 1.0
 * @date 2025
 */

#ifndef CRYPTO_MANAGER_H
#define CRYPTO_MANAGER_H

#include "vector_bootloader.h"

/* Cryptographic Configuration */
#define RSA_KEY_SIZE                (2048)
#define AES_KEY_SIZE                (256)
#define SHA256_HASH_SIZE            (32)
#define AES_BLOCK_SIZE              (16)
#define CRC32_POLYNOMIAL            (0x04C11DB7)

/* Security Levels */
typedef enum {
    SECURITY_LEVEL_NONE = 0,
    SECURITY_LEVEL_BASIC,       /* CRC only */
    SECURITY_LEVEL_MEDIUM,      /* SHA-256 + CRC */
    SECURITY_LEVEL_HIGH         /* RSA + SHA-256 + CRC + AES */
} security_level_t;

/* Cryptographic Function Prototypes */
bootloader_result_t CryptoMgr_Initialize(void);
void CryptoMgr_Deinitialize(void);
bool CryptoMgr_IsInitialized(void);

/* Signature and Hash Verification */
bootloader_result_t CryptoMgr_VerifyFirmwareSignature(uint32_t firmware_addr, 
                                                      uint32_t firmware_size, 
                                                      const uint8_t* signature);
bool CryptoMgr_VerifyFirmwareChecksum(uint32_t firmware_addr, 
                                      uint32_t firmware_size, 
                                      const uint8_t* expected_checksum);
bool CryptoMgr_VerifyBlockChecksum(const firmware_block_t* block);

/* Encryption/Decryption */
bootloader_result_t CryptoMgr_DecryptFirmwareBlock(const uint8_t* encrypted_data,
                                                   uint32_t data_size,
                                                   const uint8_t* key,
                                                   const uint8_t* iv,
                                                   uint8_t* decrypted_data);

/* Utility Functions */
bootloader_result_t CryptoMgr_GenerateRandom(uint8_t* buffer, uint32_t size);
uint32_t CRC32_Calculate(const uint8_t* data, uint32_t size);

/* Security Policy Enforcement */
bool CryptoMgr_ValidateSecurityPolicy(void);
void CryptoMgr_SetSecurityLevel(security_level_t level);
security_level_t CryptoMgr_GetSecurityLevel(void);

#endif /* CRYPTO_MANAGER_H */