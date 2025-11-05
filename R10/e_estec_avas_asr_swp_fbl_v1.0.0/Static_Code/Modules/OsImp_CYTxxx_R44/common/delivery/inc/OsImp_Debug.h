/*******************************************************************************
**                                                                            **
**  (C) 2021 HYUNDAI AUTOEVER Corp.                                           **
**  Confidential Proprietary Information. Distribution Limited.               **
**  This source code is permitted to be used only in projects contracted      **
**  with Hyundai Autoever, and any other use is prohibited.                   **
**  If you use it for other purposes or change the source code,               **
**  you may take legal responsibility.                                        **
**  In this case, There is no warranty and technical support.                 **
**                                                                            **
**  SRC-MODULE: OsImp_Debug.h                                                 **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR OS Improvement Code                                   **
**                                                                            **
**  PURPOSE   : Header file for OsImp_Debug.c file containing the declaration **
**              of Debug features(CPU/IT Load, Stack Depth) related functions **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: yes                                          **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date           By            Description                         **
********************************************************************************
** 1.1.0     30-Apr-2025    YE.Lee        CP44STD-3783                        **
** 1.0.0     11-Jun-2024    YE.Lee        CP44-7994                           **
*******************************************************************************/
/* polyspace:begin<MISRA-C:19.7:Not a defect:Justify with annotations> Function like macro is used to improve performance  */
/* polyspace:begin<MISRA-C3:11.4:Not a defect:Justify with annotations> To access Registers */
/* polyspace:begin<MISRA-C3:D4.9:Not a defect:Justify with annotations> funtion-like mcacro do not affect operations */

#ifndef OSIMP_DEBUG_H
#define OSIMP_DEBUG_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Os.h"
#include "Os_Ram.h"
#include "Os_Arch_Context.h"
#include "Os_Arch_Interrupt.h"
#include "Os_Arch_Regs.h"
#include "OsImp_Arch_Debug.h"
#include "OsImp.h"
/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/

#if (OSIMP_DEBUG_CPULOAD == STD_ON)
/** The maximum value of permill */
#define OSIMP_FULL_PERMILLAGE      1000u
/* Max count of measurement */
#define OSIMP_MEASURECOUNT_MAX    0xFFFFFFFFu
#endif

#if (OSIMP_DEBUG_STACKDEPTH == STD_ON)
#define OSIMP_STACK_EMPTY_PATTERN  0xEEEEEEEEu /* 'E'mpty */
#endif

#if (OSIMP_DEBUG_CPULOAD == STD_ON)

#define OSIMP_START_SEC_VAR_CLEARED_32
#include "MemMap.h"
extern VAR(uint32, OSIMP_VAR) OsImp_GulMeasureCount[OSIMP_CORE_COUNT];
#define OSIMP_STOP_SEC_VAR_CLEARED_32
#include "MemMap.h"

#define OSIMP_START_SEC_VAR_CLEARED_16
#include "MemMap.h"
/** This global variable used to save CPU load. */
extern VAR(uint16, OSIMP_VAR) OsImp_GusCPULoad[OSIMP_CORE_COUNT];
/** This global variable used to save Interrupt load. */
extern VAR(uint16, OSIMP_VAR) OsImp_GusITLoad[OSIMP_CORE_COUNT];
/** This global variable used to save peak CPU load. */
extern VAR(uint16, OSIMP_VAR) OsImp_GusCPULoadPeak[OSIMP_CORE_COUNT];
/** This global variable used to save peak Interrupt load. */
extern VAR(uint16, OSIMP_VAR) OsImp_GusITLoadPeak[OSIMP_CORE_COUNT];
/** This global variable used to save mean CPU load. */
extern VAR(uint16, OSIMP_VAR) OsImp_GusCPULoadMean[OSIMP_CORE_COUNT];
/** This global variable used to save mean Interrupt load. */
extern VAR(uint16, OSIMP_VAR) OsImp_GusITLoadMean[OSIMP_CORE_COUNT];
#define OSIMP_STOP_SEC_VAR_CLEARED_16
#include "MemMap.h"

#define OSIMP_START_SEC_VAR_CLEARED_BOOLEAN
#include "MemMap.h"
/** This global Variable used as a flag to hold idle mode. */
extern VAR(boolean, OSIMP_VAR) OsImp_GblInIdleMode[OSIMP_CORE_COUNT];
#define OSIMP_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "MemMap.h"

#define OSIMP_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"
/** This global variable used to save sum of Interrupt load. */
extern VAR(uint64, OSIMP_VAR) OsImp_GullITLoadSum[OSIMP_CORE_COUNT];
/** This global variable used to save sum of CPU load. */
extern VAR(uint64, OSIMP_VAR) OsImp_GullCPULoadSum[OSIMP_CORE_COUNT];
#define OSIMP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"

#endif /* OSIMP_DEBUG_CPULOAD == STD_ON */
/*******************************************************************************
**                      Function Prototypes                                   **
*******************************************************************************/
#if (OSIMP_DEBUG_CPULOAD == STD_ON)
extern FUNC(void, OSIMP_CODE) OsImp_InitCPULoad(void);
extern FUNC(void, OSIMP_CODE) OsImp_SetIdleForCPULoad(void);
extern FUNC(void, OSIMP_CODE) OsImp_ITEntryForCPULoad(void);
extern FUNC(void, OSIMP_CODE) OsImp_ITExitForCPULoad(void);
extern FUNC(void, OSIMP_CODE) OsImp_DebugH2L(void);
#endif /* OSIMP_DEBUG_CPULOAD == STD_ON */
#if (OSIMP_DEBUG_STACKDEPTH == STD_ON)
extern FUNC(void, OSIMP_CODE) OsImp_FillStackPattern(void);
#endif /* if (OSIMP_DEBUG_STACKDEPTH == STD_ON) */
/* polyspace:end<MISRA-C3:21.2:Not a defect:Justify with annotations> used by compiler */

#endif /* OSIMP_DEBUG_H */
/*******************************************************************************
**                      Polyspace end                                         **
*******************************************************************************/
/* polyspace:end<MISRA-C:19.7:Not a defect:Justify with annotations> Function like macro is used to improve performance  */
/* polyspace:end<MISRA-C3:11.4:Not a defect:Justify with annotations> To access Registers */
/* polyspace:end<MISRA-C3:D4.9> */
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
