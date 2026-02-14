/**
 * @file crypto_manager.c
 * @brief Security and Cryptographic Module for Vector Bootloader
 * @version 1.0
 * @date 2025
 * 
 * Implements cryptographic functions for secure firmware updates
 * Supports RSA signature verification, AES encryption, and SHA-256 hashing
 */

#include "crypto_manager.h"
#include "mbedtls/rsa.h"
#include "mbedtls/sha256.h"
#include "mbedtls/aes.h"
#include "mbedtls/x509.h"

/* Static variables */
static mbedtls_rsa_context rsa_ctx;
static mbedtls_x509_crt root_cert;
static bool crypto_initialized = false;

/* Root CA public key for signature verification */
static const unsigned char root_public_key[] = {
    /* RSA 2048-bit public key in DER format */
    0x30, 0x82, 0x01, 0x22, 0x30, 0x0D, 0x06, 0x09, 0x2A, 0x86, 0x48, 0x86,
    /* ... (truncated for brevity - real implementation would have full key) */
};

/**
 * @brief Initialize cryptographic manager
 * @return BL_OK on success, error code on failure
 */
bootloader_result_t CryptoMgr_Initialize(void)
{
    int ret;
    
    if (crypto_initialized)
    {
        return BL_OK;
    }
    
    /* Initialize RSA context */
    mbedtls_rsa_init(&rsa_ctx, MBEDTLS_RSA_PKCS_V15, 0);
    
    /* Initialize X.509 certificate context */
    mbedtls_x509_crt_init(&root_cert);
    
    /* Load root certificate */
    ret = mbedtls_x509_crt_parse(&root_cert, root_public_key, sizeof(root_public_key));
    if (ret != 0)
    {
        return BL_ERROR_CRYPTO_INIT;
    }
    
    crypto_initialized = true;
    
    BL_DEBUG_PRINT("Crypto Manager initialized successfully");
    
    return BL_OK;
}

/**
 * @brief Verify firmware signature using RSA-2048
 * @param firmware_addr Address of firmware in flash
 * @param firmware_size Size of firmware
 * @param signature Digital signature to verify
 * @return BL_OK if signature is valid, error code otherwise
 */
bootloader_result_t CryptoMgr_VerifyFirmwareSignature(uint32_t firmware_addr, 
                                                      uint32_t firmware_size, 
                                                      const uint8_t* signature)
{
    int ret;
    unsigned char hash[32];
    
    if (!crypto_initialized || signature == NULL)
    {
        return BL_ERROR_INVALID_PARAMS;
    }
    
    /* Calculate SHA-256 hash of firmware */
    ret = mbedtls_sha256_ret((const unsigned char*)firmware_addr, firmware_size, hash, 0);
    if (ret != 0)
    {
        return BL_ERROR_CRYPTO_INIT;
    }
    
    /* Verify RSA signature */
    ret = mbedtls_rsa_pkcs1_verify(&rsa_ctx, 
                                   NULL, 
                                   NULL, 
                                   MBEDTLS_RSA_PUBLIC,
                                   MBEDTLS_MD_SHA256, 
                                   32, 
                                   hash, 
                                   signature);
    
    if (ret == 0)
    {
        BL_DEBUG_PRINT("Firmware signature verification: PASSED");
        return BL_OK;
    }
    else
    {
        BL_DEBUG_PRINT("Firmware signature verification: FAILED (error: %d)", ret);
        return BL_ERROR_SIGNATURE_VERIFICATION;
    }
}

/**
 * @brief Verify firmware checksum using SHA-256
 * @param firmware_addr Address of firmware in flash
 * @param firmware_size Size of firmware
 * @param expected_checksum Expected SHA-256 checksum
 * @return true if checksum matches, false otherwise
 */
bool CryptoMgr_VerifyFirmwareChecksum(uint32_t firmware_addr, 
                                      uint32_t firmware_size, 
                                      const uint8_t* expected_checksum)
{
    int ret;
    unsigned char calculated_hash[32];
    
    if (!crypto_initialized || expected_checksum == NULL)
    {
        return false;
    }
    
    /* Calculate SHA-256 hash */
    ret = mbedtls_sha256_ret((const unsigned char*)firmware_addr, 
                             firmware_size, 
                             calculated_hash, 
                             0);
    
    if (ret != 0)
    {
        BL_DEBUG_PRINT("SHA-256 calculation failed");
        return false;
    }
    
    /* Compare calculated hash with expected */
    if (memcmp(calculated_hash, expected_checksum, 32) == 0)
    {
        BL_DEBUG_PRINT("Firmware checksum verification: PASSED");
        return true;
    }
    else
    {
        BL_DEBUG_PRINT("Firmware checksum verification: FAILED");
        return false;
    }
}

/**
 * @brief Verify block checksum using CRC32
 * @param block Firmware block to verify
 * @return true if checksum is valid, false otherwise
 */
bool CryptoMgr_VerifyBlockChecksum(const firmware_block_t* block)
{
    uint32_t calculated_crc;
    
    if (block == NULL)
    {
        return false;
    }
    
    /* Calculate CRC32 for the block data */
    calculated_crc = CRC32_Calculate(block->data, block->size);
    
    if (calculated_crc == block->crc32)
    {
        BL_DEBUG_PRINT("Block %d checksum: PASSED", block->block_index);
        return true;
    }
    else
    {
        BL_DEBUG_PRINT("Block %d checksum: FAILED", block->block_index);
        return false;
    }
}

/**
 * @brief Decrypt firmware block using AES-256
 * @param encrypted_data Encrypted firmware data
 * @param data_size Size of encrypted data
 * @param key AES encryption key
 * @param iv Initialization vector
 * @param decrypted_data Output buffer for decrypted data
 * @return BL_OK on success, error code on failure
 */
bootloader_result_t CryptoMgr_DecryptFirmwareBlock(const uint8_t* encrypted_data,
                                                   uint32_t data_size,
                                                   const uint8_t* key,
                                                   const uint8_t* iv,
                                                   uint8_t* decrypted_data)
{
    mbedtls_aes_context aes_ctx;
    int ret;
    unsigned char iv_copy[16];
    
    if (!crypto_initialized || 
        encrypted_data == NULL || 
        key == NULL || 
        iv == NULL || 
        decrypted_data == NULL)
    {
        return BL_ERROR_INVALID_PARAMS;
    }
    
    /* Initialize AES context */
    mbedtls_aes_init(&aes_ctx);
    
    /* Set decryption key */
    ret = mbedtls_aes_setkey_dec(&aes_ctx, key, 256);
    if (ret != 0)
    {
        mbedtls_aes_free(&aes_ctx);
        return BL_ERROR_CRYPTO_INIT;
    }
    
    /* Copy IV (as it will be modified) */
    memcpy(iv_copy, iv, 16);
    
    /* Decrypt using AES-256-CBC */
    ret = mbedtls_aes_crypt_cbc(&aes_ctx, 
                                MBEDTLS_AES_DECRYPT, 
                                data_size, 
                                iv_copy, 
                                encrypted_data, 
                                decrypted_data);
    
    /* Clean up */
    mbedtls_aes_free(&aes_ctx);
    
    if (ret == 0)
    {
        BL_DEBUG_PRINT("Firmware decryption: SUCCESS");
        return BL_OK;
    }
    else
    {
        BL_DEBUG_PRINT("Firmware decryption: FAILED");
        return BL_ERROR_CRYPTO_INIT;
    }
}

/**
 * @brief Generate secure random number
 * @param buffer Buffer to fill with random data
 * @param size Size of buffer
 * @return BL_OK on success, error code on failure
 */
bootloader_result_t CryptoMgr_GenerateRandom(uint8_t* buffer, uint32_t size)
{
    /* Implementation would use hardware RNG if available */
    /* For demo purposes, using simple PRNG */
    
    static uint32_t seed = 0x12345678;
    uint32_t i;
    
    if (buffer == NULL || size == 0)
    {
        return BL_ERROR_INVALID_PARAMS;
    }
    
    for (i = 0; i < size; i++)
    {
        seed = seed * 1103515245 + 12345;
        buffer[i] = (uint8_t)(seed >> 16);
    }
    
    return BL_OK;
}

/**
 * @brief Calculate CRC32 checksum
 * @param data Data to calculate CRC for
 * @param size Size of data
 * @return CRC32 checksum
 */
uint32_t CRC32_Calculate(const uint8_t* data, uint32_t size)
{
    static const uint32_t crc32_table[256] = {
        /* CRC32 lookup table - IEEE 802.3 polynomial */
        0x00000000, 0x77073096, 0xEE0E612C, 0x990951BA,
        /* ... (full table would be here in real implementation) */
    };
    
    uint32_t crc = 0xFFFFFFFF;
    uint32_t i;
    
    for (i = 0; i < size; i++)
    {
        crc = crc32_table[(crc ^ data[i]) & 0xFF] ^ (crc >> 8);
    }
    
    return crc ^ 0xFFFFFFFF;
}

/**
 * @brief Deinitialize cryptographic manager
 */
void CryptoMgr_Deinitialize(void)
{
    if (crypto_initialized)
    {
        mbedtls_rsa_free(&rsa_ctx);
        mbedtls_x509_crt_free(&root_cert);
        crypto_initialized = false;
        
        BL_DEBUG_PRINT("Crypto Manager deinitialized");
    }
}

/**
 * @brief Get crypto manager status
 * @return true if initialized, false otherwise
 */
bool CryptoMgr_IsInitialized(void)
{
    return crypto_initialized;
}