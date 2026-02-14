/**
 * @file Rte_Type.h
 * @brief AUTOSAR RTE Type Definitions  
 * @version 1.0
 */

#ifndef RTE_TYPE_H
#define RTE_TYPE_H

#include "Std_Types.h"

/* RTE Configuration */
#define RTE_START_SEC_CODE
#define RTE_STOP_SEC_CODE
#define RTE_APPL_CONST
#define RTE_APPL_DATA  
#define RTE_CODE

/* RTE Return Values */
#define RTE_E_OK                0U
#define RTE_E_NO_DATA           1U
#define RTE_E_INVALID           2U

/* Function-like macros */
#define FUNC(type, memclass)    type
#define P2CONST(type, memclass, ptrclass) const type*
#define P2VAR(type, memclass, ptrclass)   type*
#define AUTOMATIC
#define IN
#define OUT

#endif /* RTE_TYPE_H */