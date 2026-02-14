/**
 * @file Dem.h
 * @brief Diagnostic Event Manager - Services Layer
 * @details Collects, stores, and manages diagnostic trouble codes
 */

#ifndef DEM_H
#define DEM_H

#include "../../Std_Types.h"

/* Event ID Type */
typedef uint16 Dem_EventIdType;

/* Event Status Type */
typedef uint8 Dem_EventStatusType;

/* DTC Status Byte */
typedef uint8 Dem_UdsStatusByteType;

/* Predefined Event IDs */
#define DEM_EVENT_BATTERY_OVERVOLTAGE       (1U)
#define DEM_EVENT_BATTERY_UNDERVOLTAGE      (2U)
#define DEM_EVENT_BATTERY_OVERCURRENT       (3U)
#define DEM_EVENT_BATTERY_OVERTEMPERATURE   (4U)
#define DEM_EVENT_MOTOR_OVERTEMPERATURE     (5U)
#define DEM_EVENT_INVERTER_FAULT            (6U)
#define DEM_EVENT_CAN_BUS_OFF               (7U)
#define DEM_EVENT_ISOLATION_FAULT           (8U)
#define DEM_EVENT_CONTACTOR_WELD            (9U)

/* Event Status */
#define DEM_EVENT_STATUS_PASSED             (0x00U)
#define DEM_EVENT_STATUS_FAILED             (0x01U)
#define DEM_EVENT_STATUS_PREFAILED          (0x02U)
#define DEM_EVENT_STATUS_PREPASSED          (0x03U)

/* DTC Status Bits (ISO 14229) */
#define DEM_UDS_STATUS_TF                   (0x01U)  /* TestFailed */
#define DEM_UDS_STATUS_TFTOC                (0x02U)  /* TestFailedThisOperationCycle */
#define DEM_UDS_STATUS_PDTC                 (0x04U)  /* PendingDTC */
#define DEM_UDS_STATUS_CDTC                 (0x08U)  /* ConfirmedDTC */
#define DEM_UDS_STATUS_TNCSLC               (0x10U)  /* TestNotCompletedSinceLastClear */
#define DEM_UDS_STATUS_TFSLC                (0x20U)  /* TestFailedSinceLastClear */
#define DEM_UDS_STATUS_TNCTOC               (0x40U)  /* TestNotCompletedThisOperationCycle */
#define DEM_UDS_STATUS_WIR                  (0x80U)  /* WarningIndicatorRequested */

/* DTC Information */
typedef struct {
    Dem_EventIdType EventId;
    uint32 DTC;
    Dem_UdsStatusByteType StatusByte;
    uint16 OccurrenceCounter;
    uint16 AgingCounter;
    uint32 Timestamp;
} Dem_EventMemoryEntryType;

/* Public Functions */
void Dem_Init(const void* ConfigPtr);
void Dem_MainFunction(void);
Std_ReturnType Dem_SetEventStatus(Dem_EventIdType EventId, Dem_EventStatusType EventStatus);
Std_ReturnType Dem_GetEventStatus(Dem_EventIdType EventId, Dem_UdsStatusByteType* StatusByte);
Std_ReturnType Dem_ClearDTC(uint32 DTC);
uint16 Dem_GetNumberOfEventMemoryEntries(void);

#endif /* DEM_H */
