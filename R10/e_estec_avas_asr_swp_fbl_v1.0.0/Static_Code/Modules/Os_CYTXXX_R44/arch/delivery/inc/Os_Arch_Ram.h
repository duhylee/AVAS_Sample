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
**  SRC-MODULE: Os_Arch_Ram.h                                                 **
**                                                                            **
**  TARGET    : CYTXXX                                                        **
**                                                                            **
**  PRODUCT   : AUTOSAR OS                                                    **
**                                                                            **
**  PURPOSE   : Header file for CYTXXX related global var                     **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]:      Yes                                     **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]:   No                                      **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date           By            Description                         **
********************************************************************************
** 2.0.0_HF2 13-Jun-2025    JH.Lee       Jira    CP44STD-5505                 **
** 2.0.0     07-Mar-2025    HJKim        Jira    CP44-12057                   **
** 1.0.1     16-Feb-2024    HGKim        Jira    CP44-4415                    **
** 1.0.0     01-Sep-2023    HGKim        Jira    CP44-1488                    **
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-begin MISRA-C3:2.5 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-begin MISRA-C3:5.4 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-begin MISRA-C3:20.1 [Justified:Low] "Macro is used for memory mapping" */

#ifndef OS_ARCH_RAM_H_
#define OS_ARCH_RAM_H_

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
#define OS_START_SEC_VAR_CLEARED_ASIL_D_GLOBAL_32
#include "MemMap.h"
extern VAR(uint32, OS_VAR) Os_GulUserSP[OS_CORE_COUNT];
extern VAR(uint32, OS_VAR) Os_GulUserSPBtm[OS_CORE_COUNT];
extern VAR(uint32, OS_VAR) Os_GulUserSPTop[OS_CORE_COUNT];

#if (OS_APPLICATION == STD_ON)
/* polyspace-begin MISRA-C:8.12 [Justified:Low] "External linkage with array size makes error because of compiler optimization" */
extern VAR(uint32, OS_VAR) Os_GulOsAppSP[];
extern VAR(uint32, OS_VAR) Os_GulOsAppSPBtm[];
extern VAR(uint32, OS_VAR) Os_GulOsAppSPTop[];
/* polyspace-end MISRA-C:8.12 */
#endif /* End of #if (OS_APPLICATION == STD_ON) */

#if (OS_MULTICORE == STD_ON)
extern VAR(uint32, OS_VAR) Os_GulSpinlocks[];
#endif /* End of if (OS_MULTICORE == STD_ON) */
extern VAR(uint32, OS_VAR) Os_GulKernelSP[OS_CORE_COUNT];
extern VAR(uint32, OS_VAR) Os_GulKernelPrevSP[32];
extern VAR(uint32, OS_VAR) Os_GulKernelSPBase[OS_CORE_COUNT];
extern VAR(uint32, OS_VAR) Os_GulSaveSp[OS_CORE_COUNT];
extern VAR(uint32, OS_VAR) Os_GulSaveSp_NTISR[OS_CORE_COUNT];
extern VAR(uint32, OS_VAR) Os_GulSaveLR[OS_CORE_COUNT];
extern VAR(uint32, OS_VAR) Os_GulSaveLR_NTISR[OS_CORE_COUNT];
extern VAR(uint32, OS_VAR) Os_GulSavesvcSp[OS_CORE_COUNT];
extern VAR(uint32, OS_VAR) Os_GulPSP[OS_CORE_COUNT];
extern VAR(uint32, OS_VAR) Os_GulMSP[OS_CORE_COUNT];
#if (OS_FPU_SUPPORT == STD_ON)
extern VAR(Os_Reg32, OS_VAR) Os_GddTaskInitFPSCR;
#endif
#if ((OS_MEMORY_PROTECTION == STD_ON) && (OS_TRUSTED_START_INDX != OS_ZERO))
/** This global variable is used to Memory Protection when a MPU Setting . */
extern VAR(ApplicationType, OS_VAR) Os_GddPrevAppId[OS_CORE_COUNT];
#endif
#define OS_STOP_SEC_VAR_CLEARED_ASIL_D_GLOBAL_32
#include "MemMap.h"

#define OS_START_SEC_VAR_CLEARED_ASIL_D_GLOBAL_8
#include "MemMap.h"
extern VAR(uint16, OS_VAR) Os_GusLastCat1IsrNumber[OS_CORE_COUNT];
extern VAR(uint8, OS_VAR) Os_GucInCat1Isr[OS_CORE_COUNT];
extern VAR(uint8, OS_VAR) Os_GucInKernel[OS_CORE_COUNT];
extern VAR(uint8, OS_VAR) Os_GucSchedReq[OS_CORE_COUNT];
extern VAR(uint8, OS_VAR) Os_GucNestingCAT1ISR[OS_CORE_COUNT];
extern VAR(uint8, OS_VAR) Os_GucNestingCAT2ISR[OS_CORE_COUNT];
extern VAR(uint8, OS_VAR) Os_GucCheckCAT2IsrTF[OS_CORE_COUNT];
extern VAR(uint8, OS_VAR) Os_GucKillCAT2ISR[OS_CORE_COUNT];

/** Variable to hold size of periphral */
extern VAR(uint8, OS_VAR) Os_GulPeripheralSize[OS_CORE_COUNT];
extern VAR(uint8, OS_VAR) Os_GddPeripheralSupport;
#define OS_STOP_SEC_VAR_CLEARED_ASIL_D_GLOBAL_8
#include "MemMap.h"

#define OS_START_SEC_VAR_CLEARED_ASIL_D_GLOBAL_16
#include "MemMap.h"
/*Os_GusCurrentIsrNumber will be used to clear pending state of this interrupt
 * when entering into thread mode for executing HOOK function  */
extern VAR(uint16, OS_VAR) Os_GusCurrentIsrNumber;
extern VAR(uint16, OS_VAR) Os_GusPreserveBasepri;
extern VAR(uint16, OS_VAR) Os_GusPreserveControl;

#define OS_STOP_SEC_VAR_CLEARED_ASIL_D_GLOBAL_16
#include "MemMap.h"

#if (OS_APPLICATION == STD_ON)
#define OS_STACK_START_SEC_VAR_CLEARED_ASIL_D_LOCAL_CORE0_UNSPECIFIED
#include "MemMap.h"
extern VAR(Os_StackType, OS_VAR) Os_GaaRamUserStack0[OS_USER_STACK_SIZE];
#define OS_STACK_STOP_SEC_VAR_CLEARED_ASIL_D_LOCAL_CORE0_UNSPECIFIED
#include "MemMap.h"
#if (OS_MULTICORE == STD_ON)
#define OS_STACK_START_SEC_VAR_CLEARED_ASIL_D_LOCAL_CORE1_UNSPECIFIED
#include "MemMap.h"
extern VAR(Os_StackType, OS_VAR) Os_GaaRamUserStack1[OS_USER_STACK_SIZE];
#define OS_STACK_STOP_SEC_VAR_CLEARED_ASIL_D_LOCAL_CORE1_UNSPECIFIED
#include "MemMap.h"
#if (OS_CORE_COUNT >= OS_THREE)
#define OS_STACK_START_SEC_VAR_CLEARED_ASIL_D_LOCAL_CORE2_UNSPECIFIED
#include "MemMap.h"
extern VAR(Os_StackType, OS_VAR) Os_GaaRamUserStack2[OS_USER_STACK_SIZE];
#define OS_STACK_STOP_SEC_VAR_CLEARED_ASIL_D_LOCAL_CORE2_UNSPECIFIED
#include "MemMap.h"
#if (OS_CORE_COUNT >= OS_FOUR)
#define OS_STACK_START_SEC_VAR_CLEARED_ASIL_D_LOCAL_CORE3_UNSPECIFIED
#include "MemMap.h"
extern VAR(Os_StackType, OS_VAR) Os_GaaRamUserStack3[OS_USER_STACK_SIZE];
#define OS_STACK_STOP_SEC_VAR_CLEARED_ASIL_D_LOCAL_CORE3_UNSPECIFIED
#include "MemMap.h"
#endif /*FOUR*/
#endif /*THREE*/
#endif /* #if (OS_MULTICORE == STD_ON) */
#else  /* #if (OS_APPLICATION == STD_ON) */
#define OS_STACK_START_SEC_VAR_CLEARED_ASIL_D_LOCAL_CORE0_UNSPECIFIED
#include "MemMap.h"
/* polyspace +1 MISRA-C3:8.5 [Justified:Low] "Redundant declaration for generated code" */
extern VAR(Os_StackType, OS_VAR) Os_GaaRamUserStack[OS_USER_STACK_SIZE];
#define OS_STACK_STOP_SEC_VAR_CLEARED_ASIL_D_LOCAL_CORE0_UNSPECIFIED
#include "MemMap.h"
#endif /* #if (OS_APPLICATION == STD_ON) */

/* Variable to hold STM Clock Frequency in MHz unit */
#define OS_START_SEC_VAR_INIT_ASIL_D_GLOBAL_32
#include "MemMap.h"
extern VAR(uint32, OS_VAR) Os_GulStmClock;
#define OS_STOP_SEC_VAR_INIT_ASIL_D_GLOBAL_32
#include "MemMap.h"

#define OS_START_SEC_VAR_CLEARED_ASIL_D_GLOBAL_UNSPECIFIED
#include "MemMap.h"
extern VAR(Os_TrapInfoType, OS_VAR) Os_GddTrapInfo[OS_CORE_COUNT];
#if (OS_MULTICORE == STD_ON)
extern Os_MessageQueueType Os_GaaInterCoreMsgQ[];
#endif
#define OS_STOP_SEC_VAR_CLEARED_ASIL_D_GLOBAL_UNSPECIFIED
#include "MemMap.h"


#if (OS_HARDWARE_COUNTER_COUNT != OS_PRE_ZERO)
#define OS_START_SEC_VAR_INIT_ASIL_D_GLOBAL_UNSPECIFIED
#include "MemMap.h"
extern VAR(Tdd_Os_HardwareCounter, OS_VAR) Os_GaaHardwareCounter[]; 
#define OS_STOP_SEC_VAR_INIT_ASIL_D_GLOBAL_UNSPECIFIED
#include "MemMap.h"
#endif /* #if (OS_HARDWARE_COUNTER_COUNT != OS_PRE_ZERO) */

#if (OS_APPLICATION == STD_OFF)
#define OS_STACK_START_SEC_VAR_CLEARED_ASIL_D_LOCAL_CORE0_UNSPECIFIED
#include "MemMap.h"
/* polyspace +1 MISRA-C3:8.11 [Justified:Low] "for array with external linkage , size would come from configuration files hence not specified explicitly" */
extern VAR(Os_StackType, OS_VAR) Os_GaaRamUserStack[];
#define OS_STACK_STOP_SEC_VAR_CLEARED_ASIL_D_LOCAL_CORE0_UNSPECIFIED
#include "MemMap.h"
#endif /* #if (OS_APPLICATION == STD_OFF) */

#define OS_STACK_START_SEC_VAR_CLEARED_ASIL_D_LOCAL_CORE0_UNSPECIFIED
#include "MemMap.h"
/* OS-Application Stack for Core0 */
extern VAR(Os_StackType, OS_VAR) Os_GaaRamOsAppStackSize0[];
#define OS_STACK_STOP_SEC_VAR_CLEARED_ASIL_D_LOCAL_CORE0_UNSPECIFIED
#include "MemMap.h"

#define OS_STACK_START_SEC_VAR_CLEARED_ASIL_D_LOCAL_CORE1_UNSPECIFIED
#include "MemMap.h"
/* OS-Application Stack for Core1 */
extern VAR(Os_StackType, OS_VAR) Os_GaaRamOsAppStackSize1[];
#define OS_STACK_STOP_SEC_VAR_CLEARED_ASIL_D_LOCAL_CORE1_UNSPECIFIED
#include "MemMap.h"

#define OS_STACK_START_SEC_VAR_CLEARED_ASIL_D_LOCAL_CORE2_UNSPECIFIED
#include "MemMap.h"
/* OS-Application Stack for Core2 */
extern VAR(Os_StackType, OS_VAR) Os_GaaRamOsAppStackSize2[];
#define OS_STACK_STOP_SEC_VAR_CLEARED_ASIL_D_LOCAL_CORE2_UNSPECIFIED
#include "MemMap.h"

#define OS_STACK_START_SEC_VAR_CLEARED_ASIL_D_LOCAL_CORE3_UNSPECIFIED
#include "MemMap.h"
/* OS-Application Stack for Core3 */
extern VAR(Os_StackType, OS_VAR) Os_GaaRamOsAppStackSize3[];
#define OS_STACK_STOP_SEC_VAR_CLEARED_ASIL_D_LOCAL_CORE3_UNSPECIFIED
#include "MemMap.h"

#define OS_STACK_START_SEC_VAR_CLEARED_ASIL_D_LOCAL_CORE0_UNSPECIFIED
#include "MemMap.h"
/* OS-Task Stack for Core0 */
extern VAR(Os_StackType, OS_VAR) Os_GaaRamTaskStackSize0[];
#define OS_STACK_STOP_SEC_VAR_CLEARED_ASIL_D_LOCAL_CORE0_UNSPECIFIED
#include "MemMap.h"

#define OS_STACK_START_SEC_VAR_CLEARED_ASIL_D_LOCAL_CORE1_UNSPECIFIED
#include "MemMap.h"
/* OS-Task Stack for Core1 */
extern VAR(Os_StackType, OS_VAR) Os_GaaRamTaskStackSize1[];
#define OS_STACK_STOP_SEC_VAR_CLEARED_ASIL_D_LOCAL_CORE1_UNSPECIFIED
#include "MemMap.h"

#define OS_STACK_START_SEC_VAR_CLEARED_ASIL_D_LOCAL_CORE2_UNSPECIFIED
#include "MemMap.h"
/* OS-Task Stack for Core2 */
extern VAR(Os_StackType, OS_VAR) Os_GaaRamTaskStackSize2[];
#define OS_STACK_STOP_SEC_VAR_CLEARED_ASIL_D_LOCAL_CORE2_UNSPECIFIED
#include "MemMap.h"

#define OS_STACK_START_SEC_VAR_CLEARED_ASIL_D_LOCAL_CORE3_UNSPECIFIED
#include "MemMap.h"
/* OS-Task Stack for Core3 */
extern VAR(Os_StackType, OS_VAR) Os_GaaRamTaskStackSize3[];
#define OS_STACK_STOP_SEC_VAR_CLEARED_ASIL_D_LOCAL_CORE3_UNSPECIFIED
#include "MemMap.h"
#endif /* OS_ARCH_RAM_H_ */

/*******************************************************************************
**                      Function Prototypes                                   **
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-end MISRA-C3:2.5 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-end MISRA-C3:5.4 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-end MISRA-C3:20.1 [Justified:Low] "Macro is used for memory mapping" */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
