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
**  SRC-MODULE: Os_Arch_Except.h                                              **
**                                                                            **
**  TARGET    : CYTXXX                                                        **
**                                                                            **
**  PRODUCT   : AUTOSAR OS                                                    **
**                                                                            **
**  PURPOSE   : Header file for CYTXXX related (OS) Exception API             **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]:     Yes                                      **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]:  No                                       **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date           By            Description                         **
********************************************************************************
** 2.0.0_HF2 13-Jun-2025    JH.Lee       Jira    CP44STD-5505                 **
** 2.0.0     07-Mar-2025    HJKim        Jira    CP44-12057                   **
** 1.0.0     01-Sep-2023    HGKim        Jira    CP44-1488                    **
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-begin MISRA-C3:2.5, 5.4, 20.1  [Justified:Low] "Macro is used for memory mapping" */

#ifndef OS_ARCH_EXCEPT_H_
#define OS_ARCH_EXCEPT_H_

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/


/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/

/*******************************************************************************
**                      Function Prototypes                                   **
*******************************************************************************/
#define OS_START_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

extern FUNC(void, OS_CODE) Reset_Handler(void);
#if (OS_MULTICORE == STD_ON)
extern FUNC(void, OS_CODE) Reset_Handler_Core1(void);
#if (OS_CORE_COUNT >= OS_THREE)
extern FUNC(void, OS_CODE) Reset_Handler_Core2(void);
#if (OS_CORE_COUNT >= OS_FOUR)
extern FUNC(void, OS_CODE) Reset_Handler_Core3(void);
#endif /* Core 4*/
#endif /* Core 3*/
#endif /* End of if (OS_MULTICORE == STD_ON) */
extern FUNC(void, OS_CODE) Os_NMIHandler(void);
extern FUNC(void, OS_CODE) Os_FaultHandler(void);
extern FUNC(void, OS_CODE) Os_SVCallHandler(void);
extern FUNC(void, OS_CODE) Os_ISRHandler(void);
extern FUNC(void, OS_CODE) Os_UnusedExceptionHandler(void);
extern uint32 Os_CallFuncKernelStack(uint32 param0, uint32 param1,
                                                uint32 param2, uint32 param3, uint32 param4, uint32 function);
												
/* polyspace +3 MISRA-C3:21.2 [Not a defect:Low] "Defined in .ld file" */
/* polyspace +2 MISRA-C3:8.6 [Justified:Low] "Defined in .ld file" */
extern uint32 OS_MAIN_TOS;
#if (OS_MULTICORE == STD_ON)
extern uint32 OS_CORE1_TOS;   /* Top of Core1 Stack(Kernel Stack) */
#if (OS_CORE_COUNT >= OS_THREE)
extern uint32 OS_CORE2_TOS;   /* Top of Core2 Stack(Kernel Stack) */
#if (OS_CORE_COUNT >= OS_FOUR)
extern uint32 OS_CORE3_TOS;   /* Top of Core3 Stack(Kernel Stack) */
#endif /* FOUR */
#endif /* THREE */
#endif /* End of if (OS_MULTICORE == STD_ON) */

#define OS_STOP_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

#endif /* OS_ARCH_TIMER_H_ */

/*******************************************************************************
**              PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-end MISRA-C3:2.5, 5.4, 20.1 [Justified:Low] "Macro is used for memory mapping" */
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/


