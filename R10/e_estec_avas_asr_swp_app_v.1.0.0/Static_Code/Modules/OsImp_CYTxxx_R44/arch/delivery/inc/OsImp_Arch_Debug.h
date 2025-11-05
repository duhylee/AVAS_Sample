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
**  SRC-MODULE: OsImp_Arch_Debug.h                                            **
**                                                                            **
**  TARGET    : CYTxxx                                                        **
**                                                                            **
**  PRODUCT   : AUTOSAR OS Improvement Code                                   **
**                                                                            **
**  PURPOSE   : Header file for Os_Debug.c file containing the Mcu dependant  **
**              functions of Debug features(CPU/IT Load, Stack Depth)         **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: yes                                          **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision       Date           By           Description                     **
********************************************************************************
** 1.0.0.0_HF1    04-Jun-2025    IJ.Won       CP44STD-5115		              **
** 1.0.0          11-Jul-2024    YE.Lee       CP44-8032                       **
*******************************************************************************/

#ifndef OSIMP_ARCH_DEBUG_H
#define OSIMP_ARCH_DEBUG_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "OsImp.h"
#include "Os_Arch_Regs.h"
#include "Os_Arch_Interrupt.h"

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/
#if (OSIMP_DEBUG_CPULOAD == STD_ON)
#if (OSIMP_USE_HW_TIMER == STD_ON)
/** The maximum value of timestamp */
#define OSIMP_TIMESTAMP_MAX            OSIMP_COUNTER_MAX_VAL
#else
/* Used to prevent timestamp overflow */
#define OSIMP_COUNTER_MIN              0x00000100u
/** The maximum value of timestamp */
#define OSIMP_TIMESTAMP_MAX            ((OSIMP_COUNTER_MIN*OS_SYST_RVR)-1u)
/* ICSR mask for VECTPENDING bit [20:12] */
#define OSIMP_ICSR_VECTPENDING_MASK          0x001FF000u
/* ICSR mask for VECTACTIVE bit [8:0] */
#define OSIMP_ICSR_VECTACTIVE_MASK           0x000001FFu
/* ICSR value when systic interrupt pended */
#define OSIMP_VECTPENDING_SYSTICK            0x0000F000u
/* ICSR value when systic interrupt occured */
#define OSIMP_VECTACTIVE_SYSTICK             0x0000000Fu

#define OSIMP_START_SEC_VAR_CLEARED_BOOLEAN
#include "MemMap.h"
/** This global Variable is used to check whether the counter has increased. */
extern VAR(uint8, OSIMP_VAR) OsImp_InITEntryhook[OSIMP_CORE_COUNT];
#define OSIMP_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "MemMap.h"
#endif /* #if (OSIMP_USE_HW_TIMER == STD_ON) */
#endif /* #if (OSIMP_DEBUG_CPULOAD == STD_ON) */

/*******************************************************************************
**                      Function Prototypes                                   **
*******************************************************************************/

#if (OSIMP_DEBUG_CPULOAD == STD_ON)
#if (OSIMP_USE_HW_TIMER == STD_ON)
#define OSIMP_GET_TIMESTAMP()          (*(volatile uint32 *)(OSIMP_COUNTER_ADDR))
#else
extern FUNC(uint32, OSIMP_CODE) OsImp_GetTimeStamp(void);
#define OSIMP_GET_TIMESTAMP()          OsImp_GetTimeStamp()
#define OSIMP_GET_ICSR()               (*(volatile uint32 *)(0xE000ED04))
#endif /* #if (OSIMP_USE_HW_TIMER == STD_ON) */
#endif /* #if (OSIMP_DEBUG_CPULOAD == STD_ON) */

#endif /* OSIMP_ARCH_DEBUG_H */

/*******************************************************************************
**                      Polyspace end                                         **
*******************************************************************************/
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
