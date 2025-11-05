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
**  SRC-MODULE: Os_Arch_Counter.c                                             **
**                                                                            **
**  TARGET    : CYTXXX                                                       **
**                                                                            **
**  PRODUCT   : AUTOSAR OS                                                    **
**                                                                            **
**  PURPOSE   : Provision of HW Counter specific functionality                **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: Yes                                          **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: No                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date           By            Description                         **
********************************************************************************
** 2.0.0_HF2 13-Jun-2025    JH.Lee       Jira    CP44STD-5505                 **
** 2.0.0     07-Mar-2025    HJKim        Jira    CP44-12057                   **
** 1.0.0     25-Aug-2023    JHLim         JIRA #CP44-2010                     **
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-begin RTE:NIV [Justified:Low] "Variable initialized at other location" */
/* polyspace-begin RTE:NIP [Justified:Low] "ptr points to a valid value and code is verified manually" */
/* polyspace-begin RTE:IDP [Justified:Low] "Configured memory access index" */
/* polyspace-begin MISRA-C3:2.5 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-begin MISRA-C3:5.4 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-begin MISRA-C3:20.1 [Justified:Low] "Macro is used for memory mapping" */

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Os_Arch_Timer.h"
#include "Os_PortTypes.h"
#include "Os_Arch_Regs.h"
#include "Os_Ram.h"
#include "Os_Gen.h"
#include "Os_Counter.h"

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#define OS_START_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

/*******************************************************************************
** Function Name        : Os_GetNextTick                                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function calculates the next tick from         **
**                        current tick and distance.                          **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : LddCurrentTick - Current tick                       **
**                        LddDistance - Distance from current tick            **
**                        LddMaxAllowed - Maximum tick value                  **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Next tick value                                     **
**                                                                            **
** Preconditions        : LddCurrentTick <= LddMaxAllowed,                    **
**                        LddDistance    <= LddMaxAllowed                     **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked :                               **
**                        None                                                **
*******************************************************************************/
FUNC(TickType, OS_CODE) Os_GetNextTick(TickType LddCurrentTick,
				       TickType LddDistance, 
				       TickType LddMaxAllowed)
{
  TickType LddNextTick;
  TickType LddRange = LddMaxAllowed + (TickType)OS_ONE;

  LddNextTick = LddCurrentTick + LddDistance;
  /* Check whether the offset is greater than the maximum allowed value
   * of the underlying counter */
  if (LddNextTick > LddMaxAllowed)
  {
    /** If value exceeds then adjust the offset */
    LddNextTick -= LddRange;
  }
  return LddNextTick;
}

/*******************************************************************************
** Function Name        : Os_GetElapsedTick                                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function calculates the elapsed ticks between  **
**                        previous and current tick.                          **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : LddPrevTick - Previous tick                         **
**                        LddCurrentTick - Current tick                       **
**                        LddMaxAllowed - Maximum tick value                  **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Elapsed tick value                                  **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             None                                           **
*******************************************************************************/
FUNC(TickType, OS_CODE) Os_GetElapsedTick(TickType LddPrevTick,
					  TickType LddCurrentTick, 
					  TickType LddMaxAllowed)
{
  TickType LddDistance;

  if (LddCurrentTick < LddPrevTick)
  { 
    /* Increment counter -> overflow case */
    LddDistance = (LddMaxAllowed - (LddPrevTick - LddCurrentTick)) + OS_ONE;
  }
  else {
    LddDistance = LddCurrentTick - LddPrevTick;
  }

  return LddDistance;
}

#if (OS_HARDWARE_COUNTER_COUNT != OS_PRE_ZERO)
/*******************************************************************************
** Function Name        : Os_UpdateHwCounter                                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Update counter tick                                 **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : LpHwCounter - Pointer of HW counter info            **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void return but CurrentCounter is updated           **
**                                                                            **
** Preconditions        : Os_InitTimer() function should be called            **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:calling [Justified:Low] "Function is use to update counter tick " */
FUNC(void, OS_CODE) Os_UpdateHwCounter(P2CONST(Tdd_Os_HardwareCounter, AUTOMATIC, 
                                                            OS_VAR) LpHwCounter)
{
  /* In case of reload timer, do nothing */
  /* polyspace +1 RTE: UNR  [Justified:Low] "NULL pointer check" */
  OS_UNUSED_PTR(LpHwCounter);
}

/*******************************************************************************
** Function Name        : Os_UpdateCountInCounterISR                          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Update counter tick. This function is called in     **
**                        timer interrupt that drive the counter              **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : LpHwCounter - Pointer of HW counter info            **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : LpStaticCounter - Pointer of counter to be updated  **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : Os_InitTimer() function should be called            **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
FUNC(void, OS_CODE) Os_UpdateCountInCounterISR(P2CONST(Tdd_Os_StaticCounter, 
                                           AUTOMATIC, OS_CONST) LpStaticCounter,
                   P2CONST(Tdd_Os_HardwareCounter, AUTOMATIC, OS_VAR) LpHwCounter)
{
  /* polyspace +2 MISRA-C3:18.1 [Justified:Medium] "Pointer not access out of array" */
  LpStaticCounter->pCounter->ddCurrentCount = LpHwCounter->ddNextCount;
}

/*******************************************************************************
** Function Name        : Os_ResetTimer                                       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Set next timer interrupt and clear interrupt flag   **
**                        If no Alarm, set next interrupt to MAX period       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LpStaticCounter - Pointer of counter that has       **
**                                          alarm info                        **
**                        LpHwCounter - Pointer of HW counter info            **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : Os_InitTimer() function should be called            **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_ClearTimerIntFlag()                              **
*******************************************************************************/
FUNC(void, OS_CODE) Os_ResetTimer(CONSTP2CONST(Tdd_Os_StaticCounter, AUTOMATIC, 
                                                      OS_CONST) LpStaticCounter,
              CONSTP2VAR(Tdd_Os_HardwareCounter, AUTOMATIC, OS_VAR) LpHwCounter)
{
  /* Check whether next count has reached to maximum allowed value */
  if (LpHwCounter->ddNextCount == LpStaticCounter->ddMaxAllowedValue)
  {
    /* Reset the next count */
    LpHwCounter->ddNextCount = OS_ZERO;
  }
  else
  {
    /* Increment next count */
    LpHwCounter->ddNextCount++;
  }
  Os_ClearTimerIntFlag(LpHwCounter->enChannelId);
} /* End of Os_ResetTimer() */

/*******************************************************************************
** Function Name        : Os_AdjustTimerInterrupt                             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Update next timer interrupt when new Alarm is       **
**                        inserted at head.                                   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LddNewAbsCount - Counter Tick(Absolute) to          **
**                                         be set next                        **
**                        LpHwCounter - Pointer of HW counter info            **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : Os_InitTimer() function should be called            **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
#if ((OS_ALARM == STD_ON) || (OS_SCHEDTABLE == STD_ON))
/* polyspace +1 CODE-METRIC:calling [Justified:Low] "Function is use to update next timer interrupt when new Alarm is inserted at head. " */
FUNC(void, OS_CODE) Os_AdjustTimerInterrupt(TickType LddNewAbsCount,
                   P2CONST(Tdd_Os_HardwareCounter, AUTOMATIC, OS_VAR) LpHwCounter)
{
  /* In case of reload timer, do nothing */
  OS_UNUSED(LddNewAbsCount);
  /* polyspace +1 RTE: UNR  [Justified:Low] "NULL pointer check" */
  OS_UNUSED_PTR(LpHwCounter);
}
#endif

/*******************************************************************************
** Function Name        : Os_StartHwCounter                                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Initializes the info of hardware counter            **
**                        and start timer interrupt                           **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LddNanoSecPerTick - Nanoseconds per 1 counter tick  **
**                                                                            **
** InOut parameter      : LpHwCounter - Pointer of HW counter info            **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : Os_InitTimer() function should be called            **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GulStmClock                                      **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_StartTimerHw()                                   **
*******************************************************************************/
FUNC(void, OS_CODE) Os_StartHwCounter(TickType LddNanoSecPerTick,
                   P2VAR(Tdd_Os_HardwareCounter, AUTOMATIC, OS_VAR) LpHwCounter)
{
  /** TicksPerBase = STM_Ticks / Counter_Ticks
   *   = (STM_Ticks / sec) / (Counter_Ticks / sec)
   *   = (STM_Clock) / (1 / SecondsPerTick)
   *   = STM_Clock * SecondsPerTick
   *   = STM_Clock * NanoSecondsPerTick / 1000000000
   *   = Os_GulStmClock * 1000000 * NanoSecondsPerTick / 1000000000
   *   = Os_GulStmClock * NanoSecondsPerTick / 1000
   *
   * The STM_Clock Max frequency is 64MHz and TickType is 4byte in MPC56xx.
   * So maximum valid value(not overflow) of LddNanoSecPerTick is 67108863.
   * Valid TicksPerBase value is an unsigned integer greater than or equal to 1.
   */
  TickType LddTicksPerBase = (Os_GulStmClock * LddNanoSecPerTick) /
                                                                OS_THOUSAND;
  TickType LddNextIntTick;

  /** If TicksPerBase is invalid, set as default value 1 */
  if (LddTicksPerBase < (TickType)OS_ONE)
  /* polyspace +1 RTE: UNR  [Justified:Low] "Although it is unreachable code, fail-safety code is necessary." */
  {
    LddTicksPerBase = (TickType)OS_ONE;
  }
  LpHwCounter->ddTicksPerBase = LddTicksPerBase;

  /** If Timer type is Reload Timer, interrupt will occur each OS Counter period */
  LddNextIntTick = LddTicksPerBase;
  LpHwCounter->ddNextCount = (TickType)OS_ONE;

  /** Start a Counter */
  Os_StartTimerHw(LpHwCounter->enChannelId, LddNextIntTick);
}
#endif /* (OS_HARDWARE_COUNTER_COUNT != OS_PRE_ZERO) */

#define OS_STOP_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

/*******************************************************************************
**              PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-end RTE:NIV [Justified:Low] "Variable initialized at other location" */
/* polyspace-end RTE:NIP [Justified:Low] "ptr points to a valid value and code is verified manually" */
/* polyspace-end RTE:IDP [Justified:Low] "Configured memory access index" */
/* polyspace-end MISRA-C3:2.5 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-end MISRA-C3:5.4 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-end MISRA-C3:20.1 [Justified:Low] "Macro is used for memory mapping" */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
