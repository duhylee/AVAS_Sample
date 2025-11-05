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
**  SRC-MODULE: Os_Arch_Context.h                                             **
**                                                                            **
**  TARGET    : CYTXXX                                                        **
**                                                                            **
**  PRODUCT   : AUTOSAR OS                                                    **
**                                                                            **
**  PURPOSE   : Header file for CYTXXX related register                       **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]:       Yes                                    **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]:    No                                     **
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
/* polyspace-begin MISRA-C3:2.5,5.4,20.1 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-begin MISRA-C3:D4.9 [Justified:Low] "Function-like macro is used to improve performance" */
/* polyspace-begin CERT-C:PRE00-C [Justified:Low] "Function-like macro is used to improve performance" */
/* polyspace-begin MISRA-C3:8.11,9.5 [Justified:Low] "The generator generates exact size of initializers" */

#ifndef OS_ARCH_CONTEXT_H_
#define OS_ARCH_CONTEXT_H_

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Os_Arch_Regs.h"
#include "Os_Panic.h"

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
/**
 * @addtogroup OS_CYTXXX_ESDD
 * @{ */
 
 /** Macro for flag of context-switching
 *  \n{Ref: SWR_OS_CYTXXX_006} */
#define CONTEXT_SWITCHING_NONE      0x00u
/** Macro for flag of context-switching
 *  \n{Ref: SWR_OS_CYTXXX_006} */
#define CONTEXT_SWITCHING_STARTUP   0x01u
/** Macro for flag of context-switching
 *  \n{Ref: SWR_OS_CYTXXX_006} */
#define CONTEXT_SWITCHING_LOAD      0x02u
/** Macro for flag of context-switching
 *  \n{Ref: SWR_OS_CYTXXX_006} */
#define CONTEXT_SWITCHING_SAVE      0x04u
/** Macro for flag of context-switching
 *  \n{Ref: SWR_OS_CYTXXX_006} */
#define CONTEXT_SWITCHING_RELOAD    0x08u

/** Macro for Task's initialized PSR
 *  \n{Ref: SWR_OS_CYTXXX_006} */
#define OS_TASK_INIT_PSR            0x01000000u    /* Thumb, Thread mode */
/** Macro for EXEC_RETURN (Thread, PSP)
 *  \n{Ref: SWR_OS_CYTXXX_006} */
#define OS_EXC_RETURN_THREAD_MODE   0xFFFFFFFDu    /* Thread Mode, PSP   */

/** Macro to write a typical data at the end of stack frame
 *  \n{Ref: SWR_OS_CYTXXX_006} */
#define OS_STACK_PATTERN                (Os_StackType)(0xAAAAAAAAu)

/** Macro for invalid stack pointer
 *  \n{Ref: SWR_OS_CYTXXX_006} */
#define INVALID_STACK_POINTER           0xFFFFFFFFUL

/** Macro for Stack frame (quadword alignment)
 *  \n{Ref: SWR_OS_CYTXXX_006} */
#define OS_STACK_RSVD_SIZE              1U

/** Macro for invalid address
 *  \n{Ref: SWR_OS_CYTXXX_006} */
#define OS_INVALID_ADDRESS              0xFFFFFFFFUL

/** Macro for saved context size ( sizeof(Tdd_Os_ContextSwitch) - sizeof(pPowerOnSP) )
  *  \n{Ref: SWR_OS_CYTXXX_001} */
#if (OS_FPU_SUPPORT == STD_ON)
#define OS_CONTEXT_SIZE                 208U
#else
#define OS_CONTEXT_SIZE                 72U
#endif

/** @} */

/*******************************************************************************
**                      Function Prototypes                                   **
*******************************************************************************/
extern FUNC(void, OS_CODE) Os_Dispatch(void);
extern FUNC(void, OS_CODE) Os_ReInitContext(P2CONST(
                          Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpStaticTask);
extern FUNC(void, OS_CODE) Os_DoContextSwitch
                 (P2CONST(Tdd_Os_ContextSwitch, AUTOMATIC, OS_CONST) LpContext);
extern FUNC(void, OS_CODE) Os_SetTaskStackPointer(void);
/* polyspace +2 MISRA-C3:20.7 [Justified:Low] "AUTOSAR compiler abstraction" */
extern FUNC(uint32*, OS_CODE) Os_GetStackPointer(P2CONST(
                          Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpStaticTask);
#if ((OS_PROTECTION_HOOK == STD_ON) || (OS_APPLICATION == STD_ON))
extern FUNC(void, OS_CODE) OS_REMOVECONTEXT(P2CONST(
                          Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpStaticTask);
#endif
extern FUNC(void, OS_CODE) OS_STARTUPCONTEXT(void);
extern FUNC(void, OS_CODE) OS_LOADCONTEXT(void);
extern FUNC(void, OS_CODE) OS_SAVECONTEXT(void);
extern FUNC(void, OS_CODE) OS_RELOADCONTEXT(void);
extern FUNC(void, OS_CODE) Os_DoContextSwitch_ToCAT2(void);

#if (OS_MEMORY_PROTECTION == STD_ON)
extern FUNC(void, OS_CODE) Os_NontrustedAppHook(ApplicationType LddAppId,
            P2FUNC(void, OS_VAR, pAppHook)(StatusType Error), StatusType Error);
extern FUNC(void, OS_CODE) Os_NontrustedAppStartupHook(ApplicationType LddAppId,
            P2FUNC(void, OS_VAR, pAppStartupHook)(void));
#endif /* End of if (OS_MEMORY_PROTECTION == STD_ON) */

#endif /* OS_ARCH_CONTEXT_H_ */

/*******************************************************************************
**              PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                  **
*******************************************************************************/
/* polyspace-end MISRA-C3:2.5,5.4,20.1 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-end MISRA-C3:D4.9 [Justified:Low] "Function-like macro is used to improve performance" */
/* polyspace-end CERT-C:PRE00-C [Justified:Low] "Function-like macro is used to improve performance" */
/* polyspace-end MISRA-C3:8.11,9.5 [Justified:Low] "The generator generates exact size of initializers" */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
