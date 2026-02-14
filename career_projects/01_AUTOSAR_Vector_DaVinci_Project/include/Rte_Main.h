/**
 * @file Rte_Main.h
 * @brief AUTOSAR RTE Main Function Header
 * @version 4.3.1
 * @date 2025
 * 
 * RTE main function declarations
 */

#ifndef RTE_MAIN_H
#define RTE_MAIN_H

#include "Std_Types.h"
#include "Rte_Type.h"

/* RTE Main Function */
void Rte_Start(void);
void Rte_Stop(void);
void Rte_Task(void);

#endif /* RTE_MAIN_H */