/**
 * @file epowertrain_bootloader_uds.c
 * @brief Vector-Compatible Bootloader with UDS Services
 * @details Demonstrates secure bootloader for E-Powertrain ECU
 * 
 * INTERVIEW DEMONSTRATION:
 * - Vector bootloader compatibility
 * - UDS diagnostic services (ISO 14229)
 * - Secure flash programming over CAN
 * - Memory layout and protection
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

/* Function prototypes */
void Bootloader_HardwareInit(void);
uint16 Bootloader_GetBootMode(void);
boolean Bootloader_ValidateApplication(void);
void Bootloader_JumpToApplication(void);
void Bootloader_DiagnosticMode(void);
void UDS_ProcessRequest(const uint8* request, uint8 requestLen, uint8* response, uint8* responseLen);
void UDS_DiagnosticSessionControl(const uint8* request, uint8 requestLen, uint8* response, uint8* responseLen);
void UDS_SecurityAccess(const uint8* request, uint8 requestLen, uint8* response, uint8* responseLen);
void UDS_RequestDownload(const uint8* request, uint8 requestLen, uint8* response, uint8* responseLen);
void UDS_TransferData(const uint8* request, uint8 requestLen, uint8* response, uint8* responseLen);
void UDS_RequestTransferExit(const uint8* request, uint8 requestLen, uint8* response, uint8* responseLen);
uint32 Bootloader_CalculateCRC32(const uint8* data, uint32 length);

/* AUTOSAR Standard Types */
typedef uint8_t uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;
typedef bool boolean;
#define TRUE  true
#define FALSE false

/* Memory Layout for E-Powertrain ECU (Example: S32K312) */
#define BOOTLOADER_START_ADDR    0x00000000U
#define BOOTLOADER_SIZE          0x00008000U  // 32KB bootloader
#define APPLICATION_START_ADDR   0x00008000U
#define APPLICATION_SIZE         0x00078000U  // 480KB application
#define CALIBRATION_START_ADDR   0x00080000U
#define CALIBRATION_SIZE         0x00010000U  // 64KB cal data

/* Boot Mode Detection */
#define BOOT_MODE_NORMAL         0x55AAU
#define BOOT_MODE_PROGRAMMING    0xAA55U

/* UDS Service Identifiers */
#define UDS_SID_DIAGNOSTIC_SESSION      0x10
#define UDS_SID_ECU_RESET              0x11
#define UDS_SID_READ_DATA_BY_ID        0x22
#define UDS_SID_SECURITY_ACCESS        0x27
#define UDS_SID_REQUEST_DOWNLOAD       0x34
#define UDS_SID_TRANSFER_DATA          0x36
#define UDS_SID_REQUEST_TRANSFER_EXIT  0x37

/* UDS Sub-functions */
#define UDS_DIAG_SESSION_DEFAULT       0x01
#define UDS_DIAG_SESSION_PROGRAMMING   0x02
#define UDS_DIAG_SESSION_EXTENDED      0x03

/* Programming Session State */
static boolean programmingSessionActive = FALSE;
static boolean securityUnlocked = FALSE;
static uint32 downloadAddress = 0;
static uint32 downloadLength = 0;
static uint32 transferredBytes = 0;
static uint32 blockSequenceCounter = 1;

/**
 * @brief Bootloader main entry point
 * @details Executes from reset vector
 * 
 * INTERVIEW TALKING POINTS:
 * - First thing that runs after reset
 * - Decides whether to jump to application or stay in bootloader
 * - Minimal hardware initialization to save time
 */
int Bootloader_Main(void) {
    uint16 bootMode;
    boolean jumpToApp = TRUE;
    
    printf("=== E-Powertrain Bootloader v1.2 ===\n");
    printf("[BL] Starting bootloader execution...\n");
    
    /* Initialize minimal hardware for CAN communication */
    Bootloader_HardwareInit();
    
    /* Check for programming request via CAN or GPIO pin */
    bootMode = Bootloader_GetBootMode();
    
    if (bootMode == BOOT_MODE_PROGRAMMING) {
        jumpToApp = FALSE;
        printf("[BL] Programming mode requested via CAN\n");
    } else {
        printf("[BL] Normal boot mode detected\n");
    }\n    
    /* Validate application before jumping */
    if (jumpToApp && Bootloader_ValidateApplication()) {
        printf("[BL] Application validation: PASSED\n");
        printf("[BL] Jumping to application at 0x%08X\n", APPLICATION_START_ADDR);
        Bootloader_JumpToApplication();
    } else {
        if (jumpToApp) {
            printf("[BL] Application validation: FAILED\n");
        }
        printf("[BL] Entering diagnostic mode for programming\n");
        Bootloader_DiagnosticMode();
    }
    
    return 0; /* Should never reach here */
}

/**
 * @brief Initialize minimal hardware for bootloader operation
 */
void Bootloader_HardwareInit(void) {
    printf("[BL-HW] Initializing clock system (48MHz)...\n");
    printf("[BL-HW] Initializing CAN controller (500 kbps)...\n");
    printf("[BL-HW] Initializing flash controller...\n");
    printf("[BL-HW] Hardware initialization complete\n");
}

/**
 * @brief Detect boot mode (normal vs programming)
 * @return Boot mode indicator
 */
uint16 Bootloader_GetBootMode(void) {
    /* Simulate checking for programming request */
    /* In real system, this would check:
     * 1. CAN message requesting programming
     * 2. GPIO pin state
     * 3. NVRAM flag from application
     */
    
    static int counter = 0;
    counter++;
    
    /* For demo: every 3rd boot goes to programming mode */
    if ((counter % 3) == 0) {
        return BOOT_MODE_PROGRAMMING;
    }
    
    return BOOT_MODE_NORMAL;
}

/**
 * @brief Validate application checksum and signature
 * @return TRUE if application is valid for execution
 * 
 * INTERVIEW EXPLANATION:
 * "Before jumping to application, bootloader must verify:\n"
 * "1. Application checksum matches stored value\n"
 * "2. Digital signature is valid (for secure boot)\n"  
 * "3. Application start address is reasonable\n"
 * "4. Stack pointer value is in valid RAM range"
 */
boolean Bootloader_ValidateApplication(void) {
    uint32 calculatedCRC, storedCRC;
    uint32 appStartAddr, stackPointer;
    
    /* Read application header */
    stackPointer = *(uint32*)APPLICATION_START_ADDR;
    appStartAddr = *(uint32*)(APPLICATION_START_ADDR + 4);
    storedCRC = *(uint32*)(APPLICATION_START_ADDR + APPLICATION_SIZE - 4);
    
    printf("[BL-VAL] Application header:\n");
    printf("  Stack Pointer: 0x%08X\n", stackPointer);
    printf("  Reset Vector:  0x%08X\n", appStartAddr);
    printf("  Stored CRC:    0x%08X\n", storedCRC);
    
    /* Validate stack pointer (should be in RAM range) */
    if (stackPointer < 0x20000000 || stackPointer > 0x20020000) {
        printf("[BL-VAL] Invalid stack pointer\n");
        return FALSE;
    }
    
    /* Validate reset vector (should be in application range) */
    if (appStartAddr < APPLICATION_START_ADDR || appStartAddr > APPLICATION_START_ADDR + APPLICATION_SIZE) {
        printf("[BL-VAL] Invalid reset vector\n");
        return FALSE;
    }
    
    /* Calculate CRC over application area */
    calculatedCRC = Bootloader_CalculateCRC32(\n        (uint8*)APPLICATION_START_ADDR, 
        APPLICATION_SIZE - 4
    );
    
    if (calculatedCRC == storedCRC) {
        printf("[BL-VAL] Application CRC: VALID (0x%08X)\n", calculatedCRC);
        return TRUE;
    } else {
        printf("[BL-VAL] Application CRC: INVALID\n");
        printf("  Calculated: 0x%08X\n", calculatedCRC);
        printf("  Stored:     0x%08X\n", storedCRC);
        return FALSE;
    }
}

/**
 * @brief Jump to validated application
 */
void Bootloader_JumpToApplication(void) {
    uint32 appStackPointer = *(uint32*)APPLICATION_START_ADDR;
    uint32 appResetHandler = *(uint32*)(APPLICATION_START_ADDR + 4);
    
    printf("[BL] Setting up application jump...\n");
    
    /* Deinitialize bootloader peripherals */
    printf("[BL] Deinitializing bootloader hardware...\n");
    
    /* Simulate jumping to application */
    printf("[BL] Jump executed to 0x%08X\n", appResetHandler);
    printf("[BL] === APPLICATION SHOULD START NOW ===\n\n");
}

/**
 * @brief Enter diagnostic mode for programming
 */
void Bootloader_DiagnosticMode(void) {
    uint8 request[256], response[256];
    uint8 requestLen, responseLen;
    int cycles = 0;
    
    printf("\n[BL-DIAG] Entering UDS diagnostic mode\n");
    printf("[BL-DIAG] Listening for diagnostic requests...\n");
    
    /* Simulate diagnostic session */
    while (cycles < 5) {
        cycles++;
        printf("\n--- Diagnostic Cycle %d ---\n", cycles);
        
        /* Simulate receiving UDS requests */
        switch (cycles) {
            case 1:
                /* Programming session request */
                request[0] = UDS_SID_DIAGNOSTIC_SESSION;
                request[1] = UDS_DIAG_SESSION_PROGRAMMING;
                requestLen = 2;
                UDS_ProcessRequest(request, requestLen, response, &responseLen);
                break;
                
            case 2:
                /* Security access request */
                request[0] = UDS_SID_SECURITY_ACCESS;
                request[1] = 0x01; // Request seed
                requestLen = 2;
                UDS_ProcessRequest(request, requestLen, response, &responseLen);
                break;
                
            case 3:
                /* Request download */
                request[0] = UDS_SID_REQUEST_DOWNLOAD;
                request[1] = 0x00; // dataFormatIdentifier
                request[2] = 0x44; // addressAndLengthFormatIdentifier (4+4 bytes)
                /* Address */
                request[3] = (APPLICATION_START_ADDR >> 24) & 0xFF;
                request[4] = (APPLICATION_START_ADDR >> 16) & 0xFF;
                request[5] = (APPLICATION_START_ADDR >> 8) & 0xFF;
                request[6] = APPLICATION_START_ADDR & 0xFF;
                /* Length */
                request[7] = (APPLICATION_SIZE >> 24) & 0xFF;
                request[8] = (APPLICATION_SIZE >> 16) & 0xFF;
                request[9] = (APPLICATION_SIZE >> 8) & 0xFF;
                request[10] = APPLICATION_SIZE & 0xFF;
                requestLen = 11;
                UDS_ProcessRequest(request, requestLen, response, &responseLen);
                break;
                
            case 4:
                /* Transfer data */
                request[0] = UDS_SID_TRANSFER_DATA;
                request[1] = 0x01; // Block sequence counter
                memset(&request[2], 0xAA, 64); // Dummy data
                requestLen = 66;
                UDS_ProcessRequest(request, requestLen, response, &responseLen);
                break;
                
            case 5:
                /* Request transfer exit */
                request[0] = UDS_SID_REQUEST_TRANSFER_EXIT;
                requestLen = 1;
                UDS_ProcessRequest(request, requestLen, response, &responseLen);
                break;
        }
    }
    
    printf("\n[BL-DIAG] Diagnostic session complete\n");
}

/**
 * @brief Process UDS diagnostic request
 * @param request: Incoming diagnostic message
 * @param response: Outgoing response message
 * 
 * INTERVIEW EXPLANATION:
 * "UDS (Unified Diagnostic Services) is ISO 14229 standard.\n"
 * "Key services for bootloader:\n"
 * "- 0x10: Diagnostic Session Control\n"
 * "- 0x27: Security Access (seed/key)\n"
 * "- 0x34: Request Download\n"
 * "- 0x36: Transfer Data\n"
 * "- 0x37: Request Transfer Exit"
 */
void UDS_ProcessRequest(const uint8* request, uint8 requestLen, 
                       uint8* response, uint8* responseLen) {
    uint8 serviceId = request[0];
    
    printf("[UDS] Processing service 0x%02X\n", serviceId);
    
    switch (serviceId) {
        case UDS_SID_DIAGNOSTIC_SESSION:
            UDS_DiagnosticSessionControl(request, requestLen, response, responseLen);
            break;
            
        case UDS_SID_SECURITY_ACCESS:
            UDS_SecurityAccess(request, requestLen, response, responseLen);
            break;
            
        case UDS_SID_REQUEST_DOWNLOAD:
            UDS_RequestDownload(request, requestLen, response, responseLen);
            break;
            
        case UDS_SID_TRANSFER_DATA:
            UDS_TransferData(request, requestLen, response, responseLen);
            break;
            
        case UDS_SID_REQUEST_TRANSFER_EXIT:
            UDS_RequestTransferExit(request, requestLen, response, responseLen);
            break;
            
        default:
            /* Service not supported */
            response[0] = 0x7F;  // Negative response
            response[1] = serviceId;
            response[2] = 0x11;  // Service not supported
            *responseLen = 3;
            printf("[UDS] Service 0x%02X not supported\n", serviceId);
            break;
    }
}

/**
 * @brief Handle Diagnostic Session Control (0x10)
 */
void UDS_DiagnosticSessionControl(const uint8* request, uint8 requestLen,
                                 uint8* response, uint8* responseLen) {
    uint8 sessionType = request[1];
    
    switch (sessionType) {
        case UDS_DIAG_SESSION_PROGRAMMING:
            programmingSessionActive = TRUE;
            response[0] = 0x50;  // Positive response
            response[1] = sessionType;
            *responseLen = 2;
            printf("[UDS] Programming session activated\n");
            break;
            
        case UDS_DIAG_SESSION_DEFAULT:
            programmingSessionActive = FALSE;
            securityUnlocked = FALSE;
            response[0] = 0x50;  // Positive response
            response[1] = sessionType;
            *responseLen = 2;
            printf("[UDS] Default session activated\n");
            break;
            
        default:
            response[0] = 0x7F; response[1] = 0x10; response[2] = 0x12; // Sub-function not supported
            *responseLen = 3;
            break;
    }
}

/**
 * @brief Handle Security Access (0x27)
 */
void UDS_SecurityAccess(const uint8* request, uint8 requestLen,
                       uint8* response, uint8* responseLen) {
    uint8 subFunction = request[1];
    
    if (subFunction == 0x01) {
        /* Request seed */
        response[0] = 0x67;  // Positive response
        response[1] = 0x01;
        response[2] = 0x12;  // Seed byte 1
        response[3] = 0x34;  // Seed byte 2
        response[4] = 0x56;  // Seed byte 3
        response[5] = 0x78;  // Seed byte 4
        *responseLen = 6;
        printf("[UDS] Security seed sent: 0x12345678\n");
    } else if (subFunction == 0x02) {
        /* Send key - simplified validation */
        securityUnlocked = TRUE;
        response[0] = 0x67;  // Positive response
        response[1] = 0x02;
        *responseLen = 2;
        printf("[UDS] Security access granted\n");
    } else {
        response[0] = 0x7F; response[1] = 0x27; response[2] = 0x12;
        *responseLen = 3;
    }
}

/**
 * @brief Handle Request Download (0x34)
 */
void UDS_RequestDownload(const uint8* request, uint8 requestLen,
                        uint8* response, uint8* responseLen) {
    if (!programmingSessionActive || !securityUnlocked) {
        response[0] = 0x7F; response[1] = 0x34; response[2] = 0x7F; // Service not supported in active session
        *responseLen = 3;
        printf("[UDS] Request download rejected - security/session\n");
        return;
    }
    
    /* Extract address and length from request */
    downloadAddress = (request[3] << 24) | (request[4] << 16) | 
                     (request[5] << 8)  | request[6];
    downloadLength  = (request[7] << 24) | (request[8] << 16) | 
                     (request[9] << 8)  | request[10];
    
    printf("[UDS] Download request: addr=0x%08X, len=%d bytes\n", 
           downloadAddress, downloadLength);
    
    /* Validate programming range */
    if (downloadAddress < APPLICATION_START_ADDR || 
        downloadAddress + downloadLength > APPLICATION_START_ADDR + APPLICATION_SIZE) {
        response[0] = 0x7F; response[1] = 0x34; response[2] = 0x31; // Request out of range
        *responseLen = 3;
        printf("[UDS] Download rejected - address out of range\n");
        return;
    }
    
    /* Simulate flash erase */
    printf("[UDS] Erasing flash sectors...\n");
    
    /* Positive response with max block length */
    response[0] = 0x74;  // Positive response
    response[1] = 0x20;  // lengthFormatIdentifier (2 bytes)
    response[2] = 0x00;  // maxNumberOfBlockLength high byte
    response[3] = 0xFF;  // maxNumberOfBlockLength low byte (255 bytes)
    *responseLen = 4;
    
    transferredBytes = 0;
    blockSequenceCounter = 1;
    printf("[UDS] Download session started, max block size: 255 bytes\n");
}

/**
 * @brief Handle Transfer Data (0x36)
 */
void UDS_TransferData(const uint8* request, uint8 requestLen,
                     uint8* response, uint8* responseLen) {
    uint8 receivedCounter = request[1];
    uint8 dataLength = requestLen - 2;
    
    if (receivedCounter != (blockSequenceCounter & 0xFF)) {
        response[0] = 0x7F; response[1] = 0x36; response[2] = 0x73; // Wrong block sequence counter
        *responseLen = 3;
        printf("[UDS] Wrong block sequence counter\n");
        return;
    }
    
    /* Simulate writing to flash */
    printf("[UDS] Programming block %d: %d bytes at 0x%08X\n", 
           blockSequenceCounter, dataLength, downloadAddress + transferredBytes);
    
    transferredBytes += dataLength;
    blockSequenceCounter++;
    
    /* Positive response */
    response[0] = 0x76;  // Positive response
    response[1] = receivedCounter;
    *responseLen = 2;
}

/**
 * @brief Handle Request Transfer Exit (0x37)
 */
void UDS_RequestTransferExit(const uint8* request, uint8 requestLen,
                            uint8* response, uint8* responseLen) {
    printf("[UDS] Transfer complete: %d bytes programmed\n", transferredBytes);
    
    /* Simulate final checksum calculation */
    uint32 finalCRC = Bootloader_CalculateCRC32((uint8*)downloadAddress, transferredBytes);
    printf("[UDS] Final CRC: 0x%08X\n", finalCRC);
    
    /* Positive response */
    response[0] = 0x77;  // Positive response
    *responseLen = 1;
    
    printf("[UDS] Programming session completed successfully\n");
}

/**
 * @brief Calculate CRC32 checksum
 * @param data: Data buffer
 * @param length: Data length
 * @return CRC32 checksum
 */
uint32 Bootloader_CalculateCRC32(const uint8* data, uint32 length) {
    /* Simplified CRC32 calculation for demo */
    uint32 crc = 0xFFFFFFFF;
    
    for (uint32 i = 0; i < length; i++) {
        crc ^= data[i];
        for (int j = 0; j < 8; j++) {
            if (crc & 1) {
                crc = (crc >> 1) ^ 0xEDB88320;
            } else {
                crc >>= 1;
            }
        }
    }
    
    return ~crc;
}

/**
 * @brief Demo function to show bootloader in action
 */
void Bootloader_Demo(void) {
    printf("\n=== E-Powertrain Bootloader Demo ===\n");
    
    /* Simulate multiple boot scenarios */
    for (int i = 0; i < 3; i++) {
        printf("\n======= Boot Scenario %d =======\n", i+1);
        Bootloader_Main();
    }
    
    printf("=== Bootloader Demo Complete ===\n\n");
}