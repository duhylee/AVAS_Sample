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
**  SRC-MODULE: Os_Arch_Timer.h                                               **
**                                                                            **
**  TARGET    : CYTXXX                                                        **
**                                                                            **
**  PRODUCT   : AUTOSAR OS                                                    **
**                                                                            **
**  PURPOSE   : Header file for CYTXXX related (OS) Timer API                 **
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
#ifndef OS_ARCH_TIMER_H_
#define OS_ARCH_TIMER_H_

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-begin RTE:ABS_ADDR [Justified:Low] "MCU register access" */
/* polyspace-begin MISRA-C3:2.3 [Justified:Low] "Informative typedef used" */
/* polyspace-begin MISRA-C3:2.5 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-begin MISRA-C3:5.4 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-begin MISRA-C3:20.1 [Justified:Low] "Macro is used for memory mapping" */

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Os_PortTypes.h"
#include "Os_Arch_Regs.h"

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
/**
 * @addtogroup OS_CYTXXX_ESDD
 * @{ */
/*******************************************************************************
**                      Function Prototypes                                   **
*******************************************************************************/
#define OS_START_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

extern FUNC(TickType, OS_CODE) Os_GetCurrentTCPWM(Os_TimerIdType LddTimerId);
extern FUNC(void, OS_CODE) Os_StartTimerHw(Os_TimerIdType timerId,
                                                             uint32 timerCount);

extern FUNC(void, OS_CODE) Os_AdjustTimerInterrupt(TickType LddNewAbsCount,
                  P2CONST(Tdd_Os_HardwareCounter, AUTOMATIC, OS_VAR) LpHwCounter);
extern FUNC(void, OS_CODE) Os_UpdateHwCounter(
                  P2CONST(Tdd_Os_HardwareCounter, AUTOMATIC, OS_VAR) LpHwCounter);
extern FUNC(void, OS_CODE) Os_StartHwCounter(TickType LddNanoSecPerTick,
                  P2VAR(Tdd_Os_HardwareCounter, AUTOMATIC, OS_VAR) LpHwCounter);
extern FUNC(boolean, OS_CODE) Os_CheckTimerExpired(Os_TimerIdType LddTimerId);
extern FUNC(void, OS_CODE) Os_ClearTimerIntFlag(Os_TimerIdType LddTimerId);
extern FUNC(TickType, OS_CODE) Os_GetElapsedTick(TickType LddPrevTick,
                               TickType LddCurrentTick, TickType LddMaxAllowed);
extern FUNC(uint32, OS_CODE) Os_GetElapsedTime(void);
extern FUNC(uint32, OS_CODE) Os_GetReloadTime(void);
extern FUNC(void, OS_CODE) Os_ForceTimingCore(CoreIDType CoreID);
#if (OS_HARDWARE_COUNTER_COUNT != OS_PRE_ZERO)
extern FUNC(void, OS_CODE) Os_InitTimer0(void);
#if (OS_MULTICORE == STD_ON)
extern FUNC(void, OS_CODE) Os_InitTimer1(void);
#if (OS_CORE_COUNT >= OS_THREE)
extern FUNC(void, OS_CODE) Os_InitTimer2(void);
#endif
#if (OS_CORE_COUNT >= OS_FOUR)
extern FUNC(void, OS_CODE) Os_InitTimer3(void);
#endif
#endif
#endif

/** @} */

#define OS_STOP_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

#endif /* OS_ARCH_TIMER_H_ */

/*******************************************************************************
**              PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-end RTE:ABS_ADDR [Justified:Low] "MCU register access" */
/* polyspace-end MISRA-C3:2.3 [Justified:Low] "Informative typedef used" */
/* polyspace-end MISRA-C3:2.5 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-end MISRA-C3:5.4 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-end MISRA-C3:20.1 [Justified:Low] "Macro is used for memory mapping" */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/


