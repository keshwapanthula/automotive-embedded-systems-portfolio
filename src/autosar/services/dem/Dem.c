/**
 * @file Dem.c
 * @brief Diagnostic Event Manager Implementation
 */

#include "Dem.h"
#include <string.h>

#define DEM_MAX_EVENTS  (16U)

static Dem_EventMemoryEntryType Dem_EventMemory[DEM_MAX_EVENTS];
static uint16 Dem_ActiveEventCount = 0;
static boolean Dem_Initialized = FALSE;

void Dem_Init(const void* ConfigPtr) {
    (void)ConfigPtr;
    
    memset(Dem_EventMemory, 0, sizeof(Dem_EventMemory));
    Dem_ActiveEventCount = 0;
    Dem_Initialized = TRUE;
}

void Dem_MainFunction(void) {
    uint16 i;
    
    if (!Dem_Initialized) {
        return;
    }
    
    /* Aging for confirmed DTCs */
    for (i = 0; i < DEM_MAX_EVENTS; i++) {
        if (Dem_EventMemory[i].EventId != 0) {
            if ((Dem_EventMemory[i].StatusByte & DEM_UDS_STATUS_TF) == 0) {
                /* Event is passing, increment aging counter */
                Dem_EventMemory[i].AgingCounter++;
                
                /* Clear after 40 consecutive passes */
                if (Dem_EventMemory[i].AgingCounter > 40) {
                    Dem_EventMemory[i].StatusByte &= ~DEM_UDS_STATUS_CDTC;
                }
            }
        }
    }
}

Std_ReturnType Dem_SetEventStatus(Dem_EventIdType EventId, Dem_EventStatusType EventStatus) {
    uint16 i;
    Dem_EventMemoryEntryType* entry = NULL;
    
    if (!Dem_Initialized) {
        return E_NOT_OK;
    }
    
    /* Find existing entry */
    for (i = 0; i < DEM_MAX_EVENTS; i++) {
        if (Dem_EventMemory[i].EventId == EventId) {
            entry = &Dem_EventMemory[i];
            break;
        }
    }
    
    /* Create new entry if not found */
    if (entry == NULL && Dem_ActiveEventCount < DEM_MAX_EVENTS) {
        for (i = 0; i < DEM_MAX_EVENTS; i++) {
            if (Dem_EventMemory[i].EventId == 0) {
                entry = &Dem_EventMemory[i];
                entry->EventId = EventId;
                entry->DTC = 0x010000 + EventId;  /* Map EventId to DTC */
                Dem_ActiveEventCount++;
                break;
            }
        }
    }
    
    if (entry == NULL) {
        return E_NOT_OK;  /* Memory full */
    }
    
    /* Update status byte based on event status */
    switch (EventStatus) {
        case DEM_EVENT_STATUS_FAILED:
            entry->StatusByte |= DEM_UDS_STATUS_TF;
            entry->StatusByte |= DEM_UDS_STATUS_TFTOC;
            entry->StatusByte |= DEM_UDS_STATUS_TFSLC;
            entry->OccurrenceCounter++;
            entry->AgingCounter = 0;
            
            /* Confirm after 2 consecutive failures */
            if (entry->OccurrenceCounter >= 2) {
                entry->StatusByte |= DEM_UDS_STATUS_CDTC;
            }
            break;
            
        case DEM_EVENT_STATUS_PASSED:
            entry->StatusByte &= ~DEM_UDS_STATUS_TF;
            entry->StatusByte &= ~DEM_UDS_STATUS_TFTOC;
            break;
            
        default:
            break;
    }
    
    return E_OK;
}

Std_ReturnType Dem_GetEventStatus(Dem_EventIdType EventId, Dem_UdsStatusByteType* StatusByte) {
    uint16 i;
    
    if (!Dem_Initialized || StatusByte == NULL) {
        return E_NOT_OK;
    }
    
    for (i = 0; i < DEM_MAX_EVENTS; i++) {
        if (Dem_EventMemory[i].EventId == EventId) {
            *StatusByte = Dem_EventMemory[i].StatusByte;
            return E_OK;
        }
    }
    
    *StatusByte = 0;
    return E_OK;
}

Std_ReturnType Dem_ClearDTC(uint32 DTC) {
    uint16 i;
    
    if (!Dem_Initialized) {
        return E_NOT_OK;
    }
    
    for (i = 0; i < DEM_MAX_EVENTS; i++) {
        if (Dem_EventMemory[i].DTC == DTC) {
            memset(&Dem_EventMemory[i], 0, sizeof(Dem_EventMemoryEntryType));
            Dem_ActiveEventCount--;
            return E_OK;
        }
    }
    
    return E_NOT_OK;
}

uint16 Dem_GetNumberOfEventMemoryEntries(void) {
    return Dem_ActiveEventCount;
}
