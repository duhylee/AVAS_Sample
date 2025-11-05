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
**  SRC-MODULE: Os_Arch_Timer.c                                               **
**                                                                            **
**  TARGET    : CYTXXX                                                        **
**                                                                            **
**  PRODUCT   : AUTOSAR OS                                                    **
**                                                                            **
**  PURPOSE   : Provision of timer specific functionality                     **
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
** 1.0.1     16-Feb-2024    HGKim        Jira    CP44-4415                    **
** 1.0.0     01-Sep-2023    HGKim        Jira    CP44-1488                    **
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-begin RTE:NIV [Justified:Low] "MCU register access" */
/* polyspace-begin RTE:ABS_ADDR [Justified:Low] "MCU register access" */
/* polyspace-begin RTE:IDP [Justified:Low] "Configured memory access index" */
/* polyspace-begin RTE:OBAI [Justified:Low] "Configured array index" */
/* polyspace-begin MISRA-C3:2.5 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-begin MISRA-C3:5.4 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-begin MISRA-C3:8.4 [Justified:Low] "External linkage is defined in other location" */
/* polyspace-begin MISRA-C3:8.7 [Justified:Low] "Function may be referenced in other features" */
/* polyspace-begin MISRA-C3:11.4 [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-begin ISO-17961:intptrconv [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-begin MISRA-C3:20.1 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-begin DEFECT:OUT_BOUND_ARRAY [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
/* polyspace-begin CERT-C:ARR30-C [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
/* polyspace-begin MISRA-C3:18.1 [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Os_Arch_Timer.h"
#include "Os_Arch_Interrupt.h"
#include "Os_Ram.h"
#include "Os_Kernel.h"
#if (OS_TIMING_PROTECTION == STD_ON)
#include "Os_TimingProtection.h"
#include "Os_Error.h"
#include "Os_Arch_Context.h"
#include "Os_Arch_Regs.h"
#endif


/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#define OS_START_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

#if (OS_HARDWARE_COUNTER_COUNT != OS_PRE_ZERO)
static FUNC(void, OS_CODE) Os_InitSysTick(void);
#endif

#if (OS_TIMING_PROTECTION == STD_ON)
static FUNC(void, OS_CODE) Os_InitTCPWM(void);
static FUNC(void, OS_CODE) Os_StartTCPWM(Os_TimerIdType LddTcpwmId, uint32 LulTimerCount);
static FUNC(void, OS_CODE) Os_StopTCPWM(Os_TimerIdType LddTcpwmId);
#endif

/*******************************************************************************
** Function Name        : Os_InitTimer                                        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function initializes the Hardware counter      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : Interrupt is disabled                               **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_InitTimer0(), Os_InitTimer1()                    **
**                        Os_InitTimer2(), Os_InitTimer3()                    **
**                        Os_InitTCPWM(), Os_InitSysTick()                    **
*******************************************************************************/
/* polyspace-begin CWE:1071 [Justified:Low] "condition is depend on user configuration" */
FUNC(void, OS_CODE) Os_InitTimer(void)
{
  #if (OS_HARDWARE_COUNTER_COUNT != OS_PRE_ZERO)
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  OS_GET_CORE_ID(OS_CORE_ID);
  /* Init SysTick Timer */
  Os_InitSysTick();
  #if (OS_MULTICORE == STD_ON)
  if (OS_CORE_ID == OS_ZERO)
  #endif
  {
    /* Init System Timer for Counter */
    Os_InitTimer0();
  }
  #if (OS_MULTICORE == STD_ON)
  if (OS_CORE_ID == OS_ONE)
  {
    /* Init System Timer for Counter */
    Os_InitTimer1();
  }
  #if (OS_CORE_COUNT >= OS_THREE)
  if (OS_CORE_ID == OS_TWO)
  {
    /* Init System Timer for Counter */
    /* polyspace +1 MISRA-C3:2.2 [Justified:Lows] "Function empty because of configuration" */
    Os_InitTimer2();
  }
  #if (OS_CORE_COUNT >= OS_FOUR)
  if (OS_CORE_ID == OS_THREE)
  {
    /* Init System Timer for Counter */
    /* polyspace +1 MISRA-C3:2.2 [Justified:Lows] "Function empty because of configuration" */
    Os_InitTimer3();
  }
  #endif /* (OS_CORE_COUNT >= OS_FOUR) */
  #endif /* (OS_CORE_COUNT >= OS_THREE) */
  #endif /* (OS_MULTICORE == STD_ON) */ 
  #endif /* #if (OS_HARDWARE_COUNTER_COUNT != OS_PRE_ZERO) */
  #if (OS_TIMING_PROTECTION == STD_ON)
  /* Init TCPWM - TCPWM0 Group #2, Counter #1, #2 */
  Os_InitTCPWM();
  #endif /* #if (OS_TIMING_PROTECTION == STD_ON) */
}
/* polyspace-end CWE:1071 [Justified:Low] "condition is depend on user configuration" */

/*******************************************************************************
** Function Name        : Os_GetCurrentTCPWM                                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Get current TCPWM count                             **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LddTimerId - TCPWM id                               **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Current TCPWM Tick                                  **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
#if (OS_TIMING_PROTECTION == STD_ON)
FUNC(TickType, OS_CODE) Os_GetCurrentTCPWM(Os_TimerIdType LddTimerId)
{
  TickType LddCurrentCnt;

  switch (LddTimerId)
  {
    /* TCPWM0 Group #2, Counter #1 */
    case OS_TCPWM0_2_1:
      LddCurrentCnt = OS_TCPWM0_GRP2_CNT1_COUNTER;
      break;
    /* TCPWM0 Group #2, Counter #2 */
    case OS_TCPWM0_2_2:
      LddCurrentCnt = OS_TCPWM0_GRP2_CNT2_COUNTER;
      break;
    
    /* @CTEC :  Justify and exclude from coverage - HW register setup code. Varies by MCU. Covered in mSQT. */
    #if (OS_PROCESSOR_SERIES == CYT4BB)
    /* TCPWM0 Group #2, Counter #3 */
    case OS_TCPWM0_2_3:
      LddCurrentCnt = OS_TCPWM0_GRP2_CNT3_COUNTER;
      break;
    /* TCPWM0 Group #2, Counter #4 */
    case OS_TCPWM0_2_4:
      LddCurrentCnt = OS_TCPWM0_GRP2_CNT4_COUNTER;
      break;
    #elif ((OS_PROCESSOR_SERIES == CYT4BF) || (OS_PROCESSOR_SERIES == CYT6BJ))
    /* TCPWM1 Group #2, Counter #1 */ 
    case OS_TCPWM1_2_1:
      LddCurrentCnt = OS_TCPWM1_GRP2_CNT1_COUNTER;
      break;
    /* TCPWM1 Group #2, Counter #2 */
    case OS_TCPWM1_2_2:
      LddCurrentCnt = OS_TCPWM1_GRP2_CNT2_COUNTER;
      break;
    #if (OS_PROCESSOR_SERIES == CYT6BJ)
    /* TCPWM1 Group #2, Counter #1 */ 
    case OS_TCPWM1_2_3:
      LddCurrentCnt = OS_TCPWM1_GRP2_CNT3_COUNTER;
      break;
    /* TCPWM1 Group #2, Counter #2 */
    case OS_TCPWM1_2_4:
      LddCurrentCnt = OS_TCPWM1_GRP2_CNT4_COUNTER;
      break;
    /* TCPWM1 Group #2, Counter #1 */ 
    case OS_TCPWM1_2_5:
      LddCurrentCnt = OS_TCPWM1_GRP2_CNT5_COUNTER;
      break;
    /* TCPWM1 Group #2, Counter #2 */
    case OS_TCPWM1_2_6:
      LddCurrentCnt = OS_TCPWM1_GRP2_CNT6_COUNTER;
      break;            
    #endif /* OS_PROCESSOR_SERIES == CYT6BJ */
    #endif
    default:
      LddCurrentCnt = (TickType)OS_ZERO;
      break;
  }

  return LddCurrentCnt;
}
#endif /* #if (OS_TIMING_PROTECTION == STD_ON) */

/*******************************************************************************
** Function Name        : Os_GetTimeElapsedService                            **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service is used to measure the time elapsed    **
**                        of watchdog                                         **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : TimerType - Budget Timer or Time Frame Timer        **
**                        TimeElapsed - Elapsed Time after measure            **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : TRUE - Timer is running, FALSE - Timer expired      **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GulBudgetTimerCount, Os_GulTFTimerCount          **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_CheckTimerExpired(), Os_GetElapsedTick()         **
*******************************************************************************/
/* polyspace-begin MISRA-C3:14.3 [Justified:Low] "It is determined by configuration" */
#if (OS_TIMING_PROTECTION == STD_ON)
/* polyspace +2 CODE-METRIC:level [Justified:Low] "the maximum depth of nesting of control flow structures in a function is justified" */
/* polyspace +1 CODE-METRIC:vg [Justified:Low] "The number of linearly independent paths through a function body is justified" */
FUNC(boolean, OS_CODE) Os_GetTimeElapsedService(uint8 TimerType,
                                                        TickRefType TimeElapsed)
{
  TickType LddLoadvalueTick;
  TickType LddCurrentTick;
  boolean LblReturnValue;
  boolean LblTimeExpired;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  OS_GET_CORE_ID(OS_CORE_ID);

  LblReturnValue = OS_TRUE;
  *TimeElapsed = (TickType)OS_ZERO;

  if (TimerType == OS_BUDGET_WATCHDOG)
  {
    #if (OS_MULTICORE == STD_ON)
    /* @CTEC :  Justify and exclude from coverage - HW register setup code. Varies by MCU. Covered in mSQT. */
    #if (OS_PROCESSOR_SERIES == CYT4BB)
    if (OS_CORE_ID == OS_ZERO)
    {
      LblTimeExpired = Os_CheckTimerExpired(OS_TCPWM0_2_1);
    }
    else if (OS_CORE_ID == OS_ONE)
    {
      LblTimeExpired = Os_CheckTimerExpired(OS_TCPWM0_2_3);
    }
    #elif ((OS_PROCESSOR_SERIES == CYT4BF) || (OS_PROCESSOR_SERIES == CYT6BJ))
    if (OS_CORE_ID == OS_ZERO)
    {
      LblTimeExpired = Os_CheckTimerExpired(OS_TCPWM0_2_1);
    }
    /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
    else if (OS_CORE_ID == OS_ONE)
    {
      LblTimeExpired = Os_CheckTimerExpired(OS_TCPWM1_2_1);
    }
    #if (OS_PROCESSOR_SERIES == CYT6BJ)
    /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
    #if (OS_CORE_COUNT > OS_TWO)
    else if (OS_CORE_ID == OS_TWO)
    {
      LblTimeExpired = Os_CheckTimerExpired(OS_TCPWM1_2_3);
    }
    #if (OS_CORE_COUNT > OS_THREE)
    /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
    else if (OS_CORE_ID == OS_THREE)
    {
      LblTimeExpired = Os_CheckTimerExpired(OS_TCPWM1_2_5);
    }
    #endif /* #if (OS_CORE_COUNT > OS_TWO) */
    #endif /* #if (OS_CORE_COUNT > OS_THREE) */
    #endif /* (OS_PROCESSOR_SERIES == CYT6BJ) */
    /* polyspace-begin CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
    else
    {
      /*for misra-c rule*/
    }
    /* polyspace-end CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
    #endif
    #else
    LblTimeExpired = Os_CheckTimerExpired(OS_TCPWM0_2_1);
    #endif

    if (LblTimeExpired == OS_TRUE)
    {
      LblReturnValue = OS_FALSE;
    }
    else
    {
      LddLoadvalueTick = Os_GulBudgetTimerCount[OS_CORE_ID];
      #if (OS_MULTICORE == STD_ON)
      /* @CTEC :  Justify and exclude from coverage - HW register setup code. Varies by MCU. Covered in mSQT. */
      #if (OS_PROCESSOR_SERIES == CYT4BB)
      if (OS_CORE_ID == OS_ZERO)
      {
        LddCurrentTick = OS_TCPWM0_GRP2_CNT1_COUNTER;
      }
      else if (OS_CORE_ID == OS_ONE)
      {
        LddCurrentTick = OS_TCPWM0_GRP2_CNT3_COUNTER;
      }
      #elif ((OS_PROCESSOR_SERIES == CYT4BF) || (OS_PROCESSOR_SERIES == CYT6BJ))
      if (OS_CORE_ID == OS_ZERO)
      {
        LddCurrentTick = OS_TCPWM0_GRP2_CNT1_COUNTER;
      }
      /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
      else if (OS_CORE_ID == OS_ONE)
      {
        LddCurrentTick = OS_TCPWM1_GRP2_CNT1_COUNTER;
      }
      #if (OS_PROCESSOR_SERIES == CYT6BJ)
      #if (OS_CORE_COUNT > OS_TWO)
      /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
      else if (OS_CORE_ID == OS_TWO)
      {
        LddCurrentTick = OS_TCPWM1_GRP2_CNT3_COUNTER;
      }
      #if (OS_CORE_COUNT > OS_THREE)
      /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
      else if (OS_CORE_ID == OS_THREE)
      {
        LddCurrentTick = OS_TCPWM1_GRP2_CNT5_COUNTER;
      }
      #endif /* #if (OS_CORE_COUNT > OS_TWO) */
      #endif /* #if (OS_CORE_COUNT > OS_THREE) */
      #endif /* (OS_PROCESSOR_SERIES == CYT6BJ) */
      /* polyspace-begin CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
      else
      {
        /*for misra-c rule*/
      }
      /* polyspace-end CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
      #endif
      #else
      LddCurrentTick = OS_TCPWM0_GRP2_CNT1_COUNTER;
      #endif
      *TimeElapsed = Os_GetElapsedTick(LddLoadvalueTick, LddCurrentTick,
    		  OS_TCPWM_N_GRP2_CNT_MAX);
    }
  }
  /* @End of (TimerType == OS_BUDGET_WATCHDOG) */
  else
  {
    #if (OS_MULTICORE == STD_ON)
    /* @CTEC :  Justify and exclude from coverage - HW register setup code. Varies by MCU. Covered in mSQT. */
    #if (OS_PROCESSOR_SERIES == CYT4BB)
    if (OS_CORE_ID == OS_ZERO)
    {
      LblTimeExpired = Os_CheckTimerExpired(OS_TCPWM0_2_2);
    }
    else if (OS_CORE_ID == OS_ONE)
    {
      LblTimeExpired = Os_CheckTimerExpired(OS_TCPWM0_2_4);
    }
    #elif ((OS_PROCESSOR_SERIES == CYT4BF) || (OS_PROCESSOR_SERIES == CYT6BJ))
    if (OS_CORE_ID == OS_ZERO)
    {
      LblTimeExpired = Os_CheckTimerExpired(OS_TCPWM0_2_2);
    }
    /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
    else if (OS_CORE_ID == OS_ONE)
    {
      LblTimeExpired = Os_CheckTimerExpired(OS_TCPWM1_2_2);
    }
    #if (OS_PROCESSOR_SERIES == CYT6BJ)
    #if (OS_CORE_COUNT > OS_TWO)
    /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
    else if (OS_CORE_ID == OS_TWO)
    {
      LblTimeExpired = Os_CheckTimerExpired(OS_TCPWM1_2_4);
    }
    #if (OS_CORE_COUNT > OS_THREE)
    /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
    else if (OS_CORE_ID == OS_THREE)
    {
      LblTimeExpired = Os_CheckTimerExpired(OS_TCPWM1_2_6);
    }
    #endif /* #if (OS_CORE_COUNT > OS_TWO) */
    #endif /* #if (OS_CORE_COUNT > OS_THREE) */    
    #endif /* (OS_PROCESSOR_SERIES == CYT6BJ)*/
    /* polyspace-begin CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
    else 
    {
      /*for misra-c rule*/
    }
    /* polyspace-end CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
    #endif
    #else
    LblTimeExpired = Os_CheckTimerExpired(OS_TCPWM0_2_2);
    #endif

    if (LblTimeExpired == OS_TRUE)
    {
      LblReturnValue = OS_FALSE;
    }
    else
    {
      LddLoadvalueTick = Os_GulTFTimerCount[OS_CORE_ID];
      #if (OS_MULTICORE == STD_ON)
      /* @CTEC :  Justify and exclude from coverage - HW register setup code. Varies by MCU. Covered in mSQT. */
      #if (OS_PROCESSOR_SERIES == CYT4BB)
      if (OS_CORE_ID == OS_ZERO)
      {
        LddCurrentTick = OS_TCPWM0_GRP2_CNT2_COUNTER;
      }
      else if (OS_CORE_ID == OS_ONE)
      {
        LddCurrentTick = OS_TCPWM0_GRP2_CNT4_COUNTER;
      }
      #elif ((OS_PROCESSOR_SERIES == CYT4BF) || (OS_PROCESSOR_SERIES == CYT6BJ))
      if (OS_CORE_ID == OS_ZERO)
      {
        LddCurrentTick = OS_TCPWM0_GRP2_CNT2_COUNTER;
      }
      /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
      else if (OS_CORE_ID == OS_ONE)
      {
        LddCurrentTick = OS_TCPWM1_GRP2_CNT2_COUNTER;
      }
      #if (OS_PROCESSOR_SERIES == CYT6BJ)
      #if (OS_CORE_COUNT > OS_TWO)
      /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
      else if (OS_CORE_ID == OS_TWO)
      {
        LddCurrentTick = OS_TCPWM1_GRP2_CNT4_COUNTER;
      }
      #if (OS_CORE_COUNT > OS_THREE)
      /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
      else if (OS_CORE_ID == OS_THREE)
      {
        LddCurrentTick = OS_TCPWM1_GRP2_CNT6_COUNTER;
      }
      #endif /* #if (OS_CORE_COUNT > OS_TWO) */
      #endif /* #if (OS_CORE_COUNT > OS_THREE) */
      #endif /* (OS_PROCESSOR_SERIES == CYT6BJ) */      
      /* polyspace-begin CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
      else
      {
        /*for misra-c rule*/
      }
      /* polyspace-end CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
      #endif
      #else
      LddCurrentTick = OS_TCPWM0_GRP2_CNT2_COUNTER;
      #endif
      *TimeElapsed = Os_GetElapsedTick(LddLoadvalueTick, LddCurrentTick,
    		  OS_TCPWM_N_GRP2_CNT_MAX);
    }
  } /* End of else */
  return LblReturnValue;
} /* End of Os_GetTimeElapsedService(uint8 TimerType, TickRefType TimeElapsed)
   **/
#endif /* End of if (OS_TIMING_PROTECTION == STD_ON) */
 /* polyspace-end MISRA-C3:14.3 [Justified:Low] "It is determined by configuration" */

/*******************************************************************************
** Function Name        : Os_InitSysTick                                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function initializes SysTick                   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : Interrupt is disabled                               **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
#if (OS_HARDWARE_COUNTER_COUNT != OS_PRE_ZERO)
static FUNC(void, OS_CODE) Os_InitSysTick(void)
{
  OS_SYST_CSR.CLKSOURCE = OS_SYST_CSR_CLKSOURCE_PROCESSOR;
}
#endif

/*******************************************************************************
** Function Name        : Os_InitTCPWM                                        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function initializes TCPWM                     **
**                        (TCPWM0 Group #2, Counter #1, #2)                   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : Interrupt is disabled                               **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
 #if (OS_TIMING_PROTECTION == STD_ON)  
static FUNC(void, OS_CODE) Os_InitTCPWM(void)
{
  /* CLK_PERI(80MHz) is set by CM0+ */
  /* @CTEC :  Justify and exclude from coverage - HW register setup code. Varies by MCU. Covered in mSQT. */
  #if (OS_PROCESSOR_SERIES == CYT2B7)
  /* Set PERI_CLOCK_CTL[107] for 'TCPWM0 Group #2, Counter #1'
   * TYPE_SEL: 1, DIV_SEL: 0 => Select PERI_DIV_16_CTL[0] */
  OS_PERI_CLOCK_CTL107.U = 0x100u;
  /* Set PERI_CLOCK_CTL[108] for 'TCPWM0 Group #2, Counter #2'
   * TYPE_SEL: 1, DIV_SEL: 0 => Select PERI_DIV_16_CTL[0] */
  OS_PERI_CLOCK_CTL108.U = 0x100u;
  #elif (OS_PROCESSOR_SERIES == CYT2B9)
  /* Set PERI_CLOCK_CTL[117] for 'TCPWM0 Group #2, Counter #1'
   * TYPE_SEL: 1, DIV_SEL: 0 => Select PERI_DIV_16_CTL[0] */
  OS_PERI_CLOCK_CTL117.U = 0x100u;
  /* Set PERI_CLOCK_CTL[118] for 'TCPWM0 Group #2, Counter #2'
   * TYPE_SEL: 1, DIV_SEL: 0 => Select PERI_DIV_16_CTL[0] */
  OS_PERI_CLOCK_CTL118.U = 0x100u;
  #elif (OS_PROCESSOR_SERIES == CYT2BL)
  /* Set PERI_CLOCK_CTL[117] for 'TCPWM0 Group #2, Counter #1'
   * TYPE_SEL: 1, DIV_SEL: 0 => Select PERI_DIV_16_CTL[0] */
  OS_PERI_CLOCK_CTL117.U = 0x100u;
  /* Set PERI_CLOCK_CTL[118] for 'TCPWM0 Group #2, Counter #2'
   * TYPE_SEL: 1, DIV_SEL: 0 => Select PERI_DIV_16_CTL[0] */
  OS_PERI_CLOCK_CTL118.U = 0x100u;
  #elif (OS_PROCESSOR_SERIES == CYT4BB)
  /* Set PERI_PCLK_GR1_CLOCK_CTL[114] for 'TCPWM0 Group #2, Counter #1'
   * TYPE_SEL: 1, DIV_SEL: 0 => Select PERI_DIV_16_CTL[0] */
  OS_PERI_PCLK_GR1_CLOCK_CTL114.U = 0x100u;
  /* Set PERI_PCLK_GR1_CLOCK_CTL[115] for 'TCPWM0 Group #2, Counter #2'
   * TYPE_SEL: 1, DIV_SEL: 0 => Select PERI_DIV_16_CTL[0] */
  OS_PERI_PCLK_GR1_CLOCK_CTL115.U = 0x100u;
  /* Set PERI_PCLK_GR1_CLOCK_CTL[116] for 'TCPWM0 Group #2, Counter #3'
   * TYPE_SEL: 1, DIV_SEL: 0 => Select PERI_DIV_16_CTL[0] */
  OS_PERI_PCLK_GR1_CLOCK_CTL116.U = 0x100u;
  /* Set PERI_PCLK_GR1_CLOCK_CTL[117] for 'TCPWM0 Group #2, Counter #4'
   * TYPE_SEL: 1, DIV_SEL: 0 => Select PERI_DIV_16_CTL[0] */
  OS_PERI_PCLK_GR1_CLOCK_CTL117.U = 0x100u;
  #elif (OS_PROCESSOR_SERIES == CYT4BF)
  /* Set PERI_PCLK_GR0_CLOCK_CTL[13] for 'TCPWM0 Group #2, Counter #1'
   * TYPE_SEL: 1, DIV_SEL: 0 => Select PERI_DIV_16_CTL[0] */
  OS_PERI_PCLK_GR0_CLOCK_CTL13.U = 0x100u;
  /* Set PERI_PCLK_GR0_CLOCK_CTL[14] for 'TCPWM0 Group #2, Counter #2'
   * TYPE_SEL: 1, DIV_SEL: 0 => Select PERI_DIV_16_CTL[0] */
  OS_PERI_PCLK_GR0_CLOCK_CTL14.U = 0x100u;
  /* Set PERI_PCLK_GR1_CLOCK_CTL[142] for 'TCPWM1 Group #2, Counter #1'
   * TYPE_SEL: 1, DIV_SEL: 0 => Select PERI_DIV_16_CTL[0] */
  OS_PERI_PCLK_GR1_CLOCK_CTL142.U = 0x100u;
  /* Set PERI_PCLK_GR1_CLOCK_CTL[143] for 'TCPWM1 Group #2, Counter #2'
   * TYPE_SEL: 1, DIV_SEL: 0 => Select PERI_DIV_16_CTL[0] */
  OS_PERI_PCLK_GR1_CLOCK_CTL143.U = 0x100u;
  #elif (OS_PROCESSOR_SERIES == CYT6BJ)
  /* Set PERI_PCLK_GR0_CLOCK_CTL[13] for 'TCPWM0 Group #2, Counter #1'
   * TYPE_SEL: 1, DIV_SEL: 0 => Select PERI_DIV_16_CTL[0] */
  OS_PERI_PCLK_GR0_CLOCK_CTL13.U = 0x100u;
  /* Set PERI_PCLK_GR0_CLOCK_CTL[14] for 'TCPWM0 Group #2, Counter #2'
   * TYPE_SEL: 1, DIV_SEL: 0 => Select PERI_DIV_16_CTL[0] */
  OS_PERI_PCLK_GR0_CLOCK_CTL14.U = 0x100u;
  /* Set PERI_PCLK_GR1_CLOCK_CTL[142] for 'TCPWM1 Group #2, Counter #1'
   * TYPE_SEL: 1, DIV_SEL: 0 => Select PERI_DIV_16_CTL[0] */
  OS_PERI_PCLK_GR1_CLOCK_CTL142.U = 0x100u;
  /* Set PERI_PCLK_GR1_CLOCK_CTL[143] for 'TCPWM1 Group #2, Counter #2'
   * TYPE_SEL: 1, DIV_SEL: 0 => Select PERI_DIV_16_CTL[0] */
  OS_PERI_PCLK_GR1_CLOCK_CTL143.U = 0x100u;
  /* Set PERI_PCLK_GR1_CLOCK_CTL[144] for 'TCPWM1 Group #2, Counter #3'
   * TYPE_SEL: 1, DIV_SEL: 0 => Select PERI_DIV_16_CTL[0] */
  OS_PERI_PCLK_GR1_CLOCK_CTL144.U = 0x100u;  
  /* Set PERI_PCLK_GR1_CLOCK_CTL[145] for 'TCPWM1 Group #2, Counter #4'
   * TYPE_SEL: 1, DIV_SEL: 0 => Select PERI_DIV_16_CTL[0] */
  OS_PERI_PCLK_GR1_CLOCK_CTL145.U = 0x100u;
  /* Set PERI_PCLK_GR1_CLOCK_CTL[146] for 'TCPWM1 Group #2, Counter #5'
   * TYPE_SEL: 1, DIV_SEL: 0 => Select PERI_DIV_16_CTL[0] */
  OS_PERI_PCLK_GR1_CLOCK_CTL146.U = 0x100u;
  /* Set PERI_PCLK_GR1_CLOCK_CTL[147] for 'TCPWM1 Group #2, Counter #6'
   * TYPE_SEL: 1, DIV_SEL: 0 => Select PERI_DIV_16_CTL[0] */
  OS_PERI_PCLK_GR1_CLOCK_CTL147.U = 0x100u;    
  #else
  #error "Specified MCU is not supported."
  #endif

  /* @CTEC :  Justify and exclude from coverage - HW register setup code. Varies by MCU. Covered in mSQT. */
  #if (OS_PROCESSOR_SERIES == CYT2B7)
  /* Set 79 to PERI_DIV_16_CTL[0].INT16_DIV
   * PCLK will be 80MHz(= 80MHz / (0+1)) */
  OS_PERI_DIV_16_CTL0.B.INT16_DIV = 0u;
  /* Set 0x83FF0100 to PERI_DIV_CMD
   * DIV_SEL: 0, TYPE_SEL: 1, ENABLE: 1, etc: default
   * => Turn on PERI_DIV_16_CTL[0].EN */
  OS_PERI_DIV_CMD.U = 0x83FF0100u;
  #elif (OS_PROCESSOR_SERIES == CYT2B9)
  /* Set 79 to PERI_DIV_16_CTL[0].INT16_DIV
   * PCLK will be 80MHz(= 80MHz / (0+1)) */
  OS_PERI_DIV_16_CTL0.B.INT16_DIV = 0u;
  /* Set 0x83FF0100 to PERI_DIV_CMD
   * DIV_SEL: 0, TYPE_SEL: 1, ENABLE: 1, etc: default
   * => Turn on PERI_DIV_16_CTL[0].EN */
  OS_PERI_DIV_CMD.U = 0x83FF0100u;
  #elif (OS_PROCESSOR_SERIES == CYT2BL)
  /* Set 79 to PERI_DIV_16_CTL[0].INT16_DIV
   * PCLK will be 80MHz(= 80MHz / (0+1)) */
  OS_PERI_DIV_16_CTL0.B.INT16_DIV = 0u;
  /* Set 0x83FF0100 to PERI_DIV_CMD
   * DIV_SEL: 0, TYPE_SEL: 1, ENABLE: 1, etc: default
   * => Turn on PERI_DIV_16_CTL[0].EN */
  OS_PERI_DIV_CMD.U = 0x83FF0100u;
  #elif (OS_PROCESSOR_SERIES == CYT4BB)
  /* Set 79 to PERI_DIV_16_CTL[0].INT16_DIV
   * PCLK will be 80MHz(= 80MHz / (0+1)) */
  OS_PERI_PCLK_GR1_DIV_16_CTL0.B.INT16_DIV = 0u;
  /* Set 0x83FF0100 to PERI_DIV_CMD
   * DIV_SEL: 0, TYPE_SEL: 1, ENABLE: 1, etc: default
   * => Turn on PERI_DIV_16_CTL[0].EN */
  OS_PERI_PCLK_GR1_DIV_CMD.U = 0x83FF0100u;  
  #elif (OS_PROCESSOR_SERIES == CYT4BF)
  /* Set 79 to PERI_DIV_16_CTL[0].INT16_DIV
   * PCLK will be 80MHz(= 80MHz / (0+1)) */
  OS_PERI_PCLK_GR0_DIV_16_CTL0.B.INT16_DIV = 0u;
  /* Set 0x83FF0100 to PERI_DIV_CMD
   * DIV_SEL: 0, TYPE_SEL: 1, ENABLE: 1, etc: default
   * => Turn on PERI_DIV_16_CTL[0].EN */
  OS_PERI_PCLK_GR0_DIV_CMD.U = 0x83FF0100u;  
  /* Set 79 to PERI_DIV_16_CTL[0].INT16_DIV
   * PCLK will be 80MHz(= 80MHz / (0+1)) */
  OS_PERI_PCLK_GR1_DIV_16_CTL0.B.INT16_DIV = 0u;
  /* Set 0x83FF0100 to PERI_DIV_CMD
   * DIV_SEL: 0, TYPE_SEL: 1, ENABLE: 1, etc: default
   * => Turn on PERI_DIV_16_CTL[0].EN */
  OS_PERI_PCLK_GR1_DIV_CMD.U = 0x83FF0100u;  
  #elif (OS_PROCESSOR_SERIES == CYT6BJ)
  /* Set 79 to PERI_DIV_16_CTL[0].INT16_DIV
   * PCLK will be 80MHz(= 80MHz / (0+1)) */
  OS_PERI_PCLK_GR0_DIV_16_CTL0.B.INT16_DIV = 0u;
  /* Set 0x83FF0100 to PERI_DIV_CMD
   * DIV_SEL: 0, TYPE_SEL: 1, ENABLE: 1, etc: default
   * => Turn on PERI_DIV_16_CTL[0].EN */
  OS_PERI_PCLK_GR0_DIV_CMD.U = 0x83FF0100u;
  /* Set 79 to PERI_DIV_16_CTL[0].INT16_DIV
   * PCLK will be 80MHz(= 80MHz / (0+1)) */
  OS_PERI_PCLK_GR1_DIV_16_CTL0.B.INT16_DIV = 0u;
  /* Set 0x83FF0100 to PERI_DIV_CMD
   * DIV_SEL: 0, TYPE_SEL: 1, ENABLE: 1, etc: default
   * => Turn on PERI_DIV_16_CTL[0].EN */
  OS_PERI_PCLK_GR1_DIV_CMD.U = 0x83FF0100u;
  #else
  #error "Specified MCU is not supported."
  #endif
}
#endif /* #if (OS_TIMING_PROTECTION == STD_ON) */

/*******************************************************************************
** Function Name        : Os_StartTimerHw                                     **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Start a timer interrupt                             **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : timerId - Timer interrupt channel id                **
**                        timerCount - Next relative Timer count for interrupt**
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : Interrupt is disabled                               **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
FUNC(void, OS_CODE) Os_StartTimerHw(Os_TimerIdType timerId, uint32 timerCount)
{
  switch (timerId)
  {
    case OS_SYSTICK:
      /** 1. Program reload value */
      OS_SYST_RVR = timerCount - 1u;
      /** 2. Clear current value */
      OS_SYST_CVR = 0u;
      /** 3. Program Control and Status register */
      OS_SYST_CSR.TICKINT = STD_ON;
      OS_SYST_CSR.ENABLE = STD_ON;
      break;
    default:
      /* Do nothing */
      break;
  }
}

/*******************************************************************************
** Function Name        : Os_StartTCPWM                                       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Start specified TCPWM interrupt                     **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LddTcpwmId, LulTimerCount                           **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
#if (OS_TIMING_PROTECTION == STD_ON)
/* polyspace +1 CODE-METRIC:FXLN [Justified:Low] "Justified to use the hardware timer" */
static FUNC(void, OS_CODE) Os_StartTCPWM(Os_TimerIdType LddTcpwmId, uint32 LulTimerCount)
{
  switch (LddTcpwmId)
  {
    case OS_TCPWM0_2_1:
      Os_StopTCPWM(OS_TCPWM0_2_1);
      OS_TCPWM0_GRP2_CNT1_CTRL.B.ENABLED = 1u;
      OS_TCPWM0_GRP2_CNT1_PERIOD.B.PERIOD = LulTimerCount;
      OS_TCPWM0_GRP2_CNT1_CTRL.B.DBG_FREEZE_EN = 1u;
      OS_TCPWM0_GRP2_CNT1_CTRL.B.ONE_SHOT = 1u;
      OS_TCPWM0_GRP2_CNT1_COUNTER = 0u;
      OS_TCPWM0_GRP2_CNT1_INTR_MASK.B.TC = 1u;
      OS_TCPWM0_GRP2_CNT1_TR_CMD.B.START = 1u;
      break;

    case OS_TCPWM0_2_2:
      Os_StopTCPWM(OS_TCPWM0_2_2);
      OS_TCPWM0_GRP2_CNT2_CTRL.B.ENABLED = 1u;
      OS_TCPWM0_GRP2_CNT2_PERIOD.B.PERIOD = LulTimerCount;
      OS_TCPWM0_GRP2_CNT2_CTRL.B.DBG_FREEZE_EN = 1u;
      OS_TCPWM0_GRP2_CNT2_CTRL.B.ONE_SHOT = 1u;
      OS_TCPWM0_GRP2_CNT2_COUNTER = 0u;
      OS_TCPWM0_GRP2_CNT2_INTR_MASK.B.TC = 1u;
      OS_TCPWM0_GRP2_CNT2_TR_CMD.B.START = 1u;
      break;

    /* @CTEC :  Justify and exclude from coverage - HW register setup code. Varies by MCU. Covered in mSQT. */
    #if (OS_PROCESSOR_SERIES == CYT4BB)
    case OS_TCPWM0_2_3:
      Os_StopTCPWM(OS_TCPWM0_2_3);
      OS_TCPWM0_GRP2_CNT3_CTRL.B.ENABLED = 1u;
      OS_TCPWM0_GRP2_CNT3_PERIOD.B.PERIOD = LulTimerCount;
      OS_TCPWM0_GRP2_CNT3_CTRL.B.DBG_FREEZE_EN = 1u;
      OS_TCPWM0_GRP2_CNT3_CTRL.B.ONE_SHOT = 1u;
      OS_TCPWM0_GRP2_CNT3_COUNTER = 0u;
      OS_TCPWM0_GRP2_CNT3_INTR_MASK.B.TC = 1u;
      OS_TCPWM0_GRP2_CNT3_TR_CMD.B.START = 1u;
      break;

    case OS_TCPWM0_2_4:
      Os_StopTCPWM(OS_TCPWM0_2_4);
      OS_TCPWM0_GRP2_CNT4_CTRL.B.ENABLED = 1u;
      OS_TCPWM0_GRP2_CNT4_PERIOD.B.PERIOD = LulTimerCount;
      OS_TCPWM0_GRP2_CNT4_CTRL.B.DBG_FREEZE_EN = 1u;
      OS_TCPWM0_GRP2_CNT4_CTRL.B.ONE_SHOT = 1u;
      OS_TCPWM0_GRP2_CNT4_COUNTER = 0u;
      OS_TCPWM0_GRP2_CNT4_INTR_MASK.B.TC = 1u;
      OS_TCPWM0_GRP2_CNT4_TR_CMD.B.START = 1u;
      break;
    #elif ((OS_PROCESSOR_SERIES == CYT4BF) || (OS_PROCESSOR_SERIES == CYT6BJ))
    case OS_TCPWM1_2_1:
      Os_StopTCPWM(OS_TCPWM1_2_1);
      OS_TCPWM1_GRP2_CNT1_CTRL.B.ENABLED = 1u;
      OS_TCPWM1_GRP2_CNT1_PERIOD.B.PERIOD = LulTimerCount;
      OS_TCPWM1_GRP2_CNT1_CTRL.B.DBG_FREEZE_EN = 1u;
      OS_TCPWM1_GRP2_CNT1_CTRL.B.ONE_SHOT = 1u;
      OS_TCPWM1_GRP2_CNT1_COUNTER = 0u;
      OS_TCPWM1_GRP2_CNT1_INTR_MASK.B.TC = 1u;
      OS_TCPWM1_GRP2_CNT1_TR_CMD.B.START = 1u;
      break;

    case OS_TCPWM1_2_2:
      Os_StopTCPWM(OS_TCPWM1_2_2);
      OS_TCPWM1_GRP2_CNT2_CTRL.B.ENABLED = 1u;
      OS_TCPWM1_GRP2_CNT2_PERIOD.B.PERIOD = LulTimerCount;
      OS_TCPWM1_GRP2_CNT2_CTRL.B.DBG_FREEZE_EN = 1u;
      OS_TCPWM1_GRP2_CNT2_CTRL.B.ONE_SHOT = 1u;
      OS_TCPWM1_GRP2_CNT2_COUNTER = 0u;
      OS_TCPWM1_GRP2_CNT2_INTR_MASK.B.TC = 1u;
      OS_TCPWM1_GRP2_CNT2_TR_CMD.B.START = 1u;
      break;
    #if (OS_PROCESSOR_SERIES == CYT6BJ)
    case OS_TCPWM1_2_3:
      Os_StopTCPWM(OS_TCPWM1_2_3);
      OS_TCPWM1_GRP2_CNT3_CTRL.B.ENABLED = 1u;
      OS_TCPWM1_GRP2_CNT3_PERIOD.B.PERIOD = LulTimerCount;
      OS_TCPWM1_GRP2_CNT3_CTRL.B.DBG_FREEZE_EN = 1u;
      OS_TCPWM1_GRP2_CNT3_CTRL.B.ONE_SHOT = 1u;
      OS_TCPWM1_GRP2_CNT3_COUNTER = 0u;
      OS_TCPWM1_GRP2_CNT3_INTR_MASK.B.TC = 1u;
      OS_TCPWM1_GRP2_CNT3_TR_CMD.B.START = 1u;
      break;

    case OS_TCPWM1_2_4:
      Os_StopTCPWM(OS_TCPWM1_2_4);
      OS_TCPWM1_GRP2_CNT4_CTRL.B.ENABLED = 1u;
      OS_TCPWM1_GRP2_CNT4_PERIOD.B.PERIOD = LulTimerCount;
      OS_TCPWM1_GRP2_CNT4_CTRL.B.DBG_FREEZE_EN = 1u;
      OS_TCPWM1_GRP2_CNT4_CTRL.B.ONE_SHOT = 1u;
      OS_TCPWM1_GRP2_CNT4_COUNTER = 0u;
      OS_TCPWM1_GRP2_CNT4_INTR_MASK.B.TC = 1u;
      OS_TCPWM1_GRP2_CNT4_TR_CMD.B.START = 1u;
      break;

    case OS_TCPWM1_2_5:
      Os_StopTCPWM(OS_TCPWM1_2_5);
      OS_TCPWM1_GRP2_CNT5_CTRL.B.ENABLED = 1u;
      OS_TCPWM1_GRP2_CNT5_PERIOD.B.PERIOD = LulTimerCount;
      OS_TCPWM1_GRP2_CNT5_CTRL.B.DBG_FREEZE_EN = 1u;
      OS_TCPWM1_GRP2_CNT5_CTRL.B.ONE_SHOT = 1u;
      OS_TCPWM1_GRP2_CNT5_COUNTER = 0u;
      OS_TCPWM1_GRP2_CNT5_INTR_MASK.B.TC = 1u;
      OS_TCPWM1_GRP2_CNT5_TR_CMD.B.START = 1u;
      break;

    case OS_TCPWM1_2_6:
      Os_StopTCPWM(OS_TCPWM1_2_6);
      OS_TCPWM1_GRP2_CNT6_CTRL.B.ENABLED = 1u;
      OS_TCPWM1_GRP2_CNT6_PERIOD.B.PERIOD = LulTimerCount;
      OS_TCPWM1_GRP2_CNT6_CTRL.B.DBG_FREEZE_EN = 1u;
      OS_TCPWM1_GRP2_CNT6_CTRL.B.ONE_SHOT = 1u;
      OS_TCPWM1_GRP2_CNT6_COUNTER = 0u;
      OS_TCPWM1_GRP2_CNT6_INTR_MASK.B.TC = 1u;
      OS_TCPWM1_GRP2_CNT6_TR_CMD.B.START = 1u;
      break;      
    #endif /* (OS_PROCESSOR_SERIES == CYT6BJ) */
    #endif

    default:
      /* Do nothing */
      /*default case*/
      break;
  }
}
#endif /* #if (OS_TIMING_PROTECTION == STD_ON) */

/*******************************************************************************
** Function Name        : Os_StopTCPWM                                        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Stop TCPWM timer interrupt                          **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LddTcpwmId - TCPWM interrupt channel id             **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
#if (OS_TIMING_PROTECTION == STD_ON)
static FUNC(void, OS_CODE) Os_StopTCPWM(Os_TimerIdType LddTcpwmId)
{
  switch (LddTcpwmId)
  {
    case OS_TCPWM0_2_1:
      OS_TCPWM0_GRP2_CNT1_TR_CMD.B.STOP = 1u;
      OS_TCPWM0_GRP2_CNT1_INTR.B.TC = 1u;
      /* You should read back the register to ensure the completion of register write access,
       * return from the interrupt after clearing the pending register. */
      (void)OS_TCPWM0_GRP2_CNT1_INTR.U;
      OS_TCPWM0_GRP2_CNT1_CTRL.B.ENABLED = 0u;
      break;

    case OS_TCPWM0_2_2:
      OS_TCPWM0_GRP2_CNT2_TR_CMD.B.STOP = 1u;
      OS_TCPWM0_GRP2_CNT2_INTR.B.TC = 1u;
      /* You should read back the register to ensure the completion of register write access,
       * return from the interrupt after clearing the pending register. */
      (void)OS_TCPWM0_GRP2_CNT2_INTR.U;
      OS_TCPWM0_GRP2_CNT2_CTRL.B.ENABLED = 0u;
      break;      

    /* @CTEC :  Justify and exclude from coverage - HW register setup code. Varies by MCU. Covered in mSQT. */
    #if (OS_PROCESSOR_SERIES == CYT4BB)
    case OS_TCPWM0_2_3:
      OS_TCPWM0_GRP2_CNT3_TR_CMD.B.STOP = 1u;
      OS_TCPWM0_GRP2_CNT3_INTR.B.TC = 1u;
      /* You should read back the register to ensure the completion of register write access,
       * return from the interrupt after clearing the pending register. */
      (void)OS_TCPWM0_GRP2_CNT3_INTR.U;
      OS_TCPWM0_GRP2_CNT3_CTRL.B.ENABLED = 0u;
      break;

    case OS_TCPWM0_2_4:
      OS_TCPWM0_GRP2_CNT4_TR_CMD.B.STOP = 1u;
      OS_TCPWM0_GRP2_CNT4_INTR.B.TC = 1u;
      /* You should read back the register to ensure the completion of register write access,
       * return from the interrupt after clearing the pending register. */
      (void)OS_TCPWM0_GRP2_CNT4_INTR.U;
      OS_TCPWM0_GRP2_CNT4_CTRL.B.ENABLED = 0u;
      break;      
    #elif ((OS_PROCESSOR_SERIES == CYT4BF) || (OS_PROCESSOR_SERIES == CYT6BJ))
    case OS_TCPWM1_2_1:
      OS_TCPWM1_GRP2_CNT1_TR_CMD.B.STOP = 1u;
      OS_TCPWM1_GRP2_CNT1_INTR.B.TC = 1u;
      /* You should read back the register to ensure the completion of register write access,
       * return from the interrupt after clearing the pending register. */
      (void)OS_TCPWM1_GRP2_CNT1_INTR.U;
      OS_TCPWM1_GRP2_CNT1_CTRL.B.ENABLED = 0u;
      break;

    case OS_TCPWM1_2_2:
      OS_TCPWM1_GRP2_CNT2_TR_CMD.B.STOP = 1u;
      OS_TCPWM1_GRP2_CNT2_INTR.B.TC = 1u;
      /* You should read back the register to ensure the completion of register write access,
       * return from the interrupt after clearing the pending register. */
      (void)OS_TCPWM1_GRP2_CNT2_INTR.U;
      OS_TCPWM1_GRP2_CNT2_CTRL.B.ENABLED = 0u;
      break;
    #if (OS_PROCESSOR_SERIES == CYT6BJ)
    case OS_TCPWM1_2_3:
      OS_TCPWM1_GRP2_CNT3_TR_CMD.B.STOP = 1u;
      OS_TCPWM1_GRP2_CNT3_INTR.B.TC = 1u;
      /* You should read back the register to ensure the completion of register write access,
       * return from the interrupt after clearing the pending register. */
      (void)OS_TCPWM1_GRP2_CNT3_INTR.U;
      OS_TCPWM1_GRP2_CNT3_CTRL.B.ENABLED = 0u;
      break;

    case OS_TCPWM1_2_4:
      OS_TCPWM1_GRP2_CNT4_TR_CMD.B.STOP = 1u;
      OS_TCPWM1_GRP2_CNT4_INTR.B.TC = 1u;
      /* You should read back the register to ensure the completion of register write access,
       * return from the interrupt after clearing the pending register. */
      (void)OS_TCPWM1_GRP2_CNT4_INTR.U;
      OS_TCPWM1_GRP2_CNT4_CTRL.B.ENABLED = 0u;
      break;

     case OS_TCPWM1_2_5:
      OS_TCPWM1_GRP2_CNT5_TR_CMD.B.STOP = 1u;
      OS_TCPWM1_GRP2_CNT5_INTR.B.TC = 1u;
      /* You should read back the register to ensure the completion of register write access,
       * return from the interrupt after clearing the pending register. */
      (void)OS_TCPWM1_GRP2_CNT5_INTR.U;
      OS_TCPWM1_GRP2_CNT5_CTRL.B.ENABLED = 0u;
      break;

    case OS_TCPWM1_2_6:
      OS_TCPWM1_GRP2_CNT6_TR_CMD.B.STOP = 1u;
      OS_TCPWM1_GRP2_CNT6_INTR.B.TC = 1u;
      /* You should read back the register to ensure the completion of register write access,
       * return from the interrupt after clearing the pending register. */
      (void)OS_TCPWM1_GRP2_CNT6_INTR.U;
      OS_TCPWM1_GRP2_CNT6_CTRL.B.ENABLED = 0u;
      break;     
    #endif /* CYT6BJ */
    #endif

    default:
      /*default case*/
      /*do Nothing*/
      break;
  }
}
#endif /* #if (OS_TIMING_PROTECTION == STD_ON) */

/*******************************************************************************
** Function Name        : Os_CheckTimerExpired                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Check Timer interrupt flag was set                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LddTimerId - Timer channel id                       **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : TRUE - Timer Interrupt flag set,                    **
**                        FALSE - Timer Interrupt flag not set                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:vg [Justified:Low] "The number of linearly independent paths through a function body is justified" */
FUNC(boolean, OS_CODE) Os_CheckTimerExpired(Os_TimerIdType LddTimerId)
{
  boolean isExpired;
  uint32 timerIntFlag;

  switch (LddTimerId)
  {
    case OS_SYSTICK:
      timerIntFlag = OS_SYST_CSR.COUNTFLAG;
      break;

    case OS_TCPWM0_2_1:
      timerIntFlag = OS_TCPWM0_GRP2_CNT1_INTR.B.TC;
      break;

    case OS_TCPWM0_2_2:
      timerIntFlag = OS_TCPWM0_GRP2_CNT2_INTR.B.TC;
      break;

    /* @CTEC :  Justify and exclude from coverage - HW register setup code. Varies by MCU. Covered in mSQT. */
    #if (OS_PROCESSOR_SERIES == CYT4BB)
    case OS_TCPWM0_2_3:
      timerIntFlag = OS_TCPWM0_GRP2_CNT3_INTR.B.TC;
      break;

    case OS_TCPWM0_2_4:
      timerIntFlag = OS_TCPWM0_GRP2_CNT4_INTR.B.TC;
      break;
    #elif ((OS_PROCESSOR_SERIES == CYT4BF) || (OS_PROCESSOR_SERIES == CYT6BJ))
    case OS_TCPWM1_2_1:
      timerIntFlag = OS_TCPWM1_GRP2_CNT1_INTR.B.TC;
      break;

    case OS_TCPWM1_2_2:
      timerIntFlag = OS_TCPWM1_GRP2_CNT2_INTR.B.TC;
      break;
    #if (OS_PROCESSOR_SERIES == CYT6BJ)
    case OS_TCPWM1_2_3:
      timerIntFlag = OS_TCPWM1_GRP2_CNT3_INTR.B.TC;
      break;

    case OS_TCPWM1_2_4:
      timerIntFlag = OS_TCPWM1_GRP2_CNT4_INTR.B.TC;
      break;

    case OS_TCPWM1_2_5:
      timerIntFlag = OS_TCPWM1_GRP2_CNT5_INTR.B.TC;
      break;

    case OS_TCPWM1_2_6:
      timerIntFlag = OS_TCPWM1_GRP2_CNT6_INTR.B.TC;
      break;
    #endif
    #endif

    default:
      timerIntFlag = OS_ZERO;
      break;
  }

  if (timerIntFlag != OS_ZERO)
  {
    isExpired = TRUE;
  }
  else
  {
    isExpired = FALSE;
  }

  return isExpired;
}

/*******************************************************************************
** Function Name        : Os_ClearTimerIntFlag                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Clear Timer interrupt flag in register              **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LddTimerId - Timer interrupt channel id             **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:calling [Justified:Low] "Function is use to clear Timer interrupt flag in register " */
FUNC(void, OS_CODE) Os_ClearTimerIntFlag(Os_TimerIdType LddTimerId)
{
  switch (LddTimerId)
  {
    case OS_SYSTICK:
      OS_SYST_CSR.COUNTFLAG = 0u;
      break;

    case OS_TCPWM0_2_1:
      OS_TCPWM0_GRP2_CNT1_INTR.B.TC = 1u;
      break;

    case OS_TCPWM0_2_2:
      OS_TCPWM0_GRP2_CNT2_INTR.B.TC = 1u;
      break;

    /* @CTEC :  Justify and exclude from coverage - HW register setup code. Varies by MCU. Covered in mSQT. */
    #if (OS_PROCESSOR_SERIES == CYT4BB)
    case OS_TCPWM0_2_3:
      OS_TCPWM0_GRP2_CNT3_INTR.B.TC = 1u;
      break;

    case OS_TCPWM0_2_4:
      OS_TCPWM0_GRP2_CNT4_INTR.B.TC = 1u;
      break;
    #elif ((OS_PROCESSOR_SERIES == CYT4BF) || (OS_PROCESSOR_SERIES == CYT6BJ))
    case OS_TCPWM1_2_1:
      OS_TCPWM1_GRP2_CNT1_INTR.B.TC = 1u;
      break;

    case OS_TCPWM1_2_2:
      OS_TCPWM1_GRP2_CNT2_INTR.B.TC = 1u;
      break;
    #if (OS_PROCESSOR_SERIES == CYT6BJ)
     case OS_TCPWM1_2_3:
      OS_TCPWM1_GRP2_CNT3_INTR.B.TC = 1u;
      break;

     case OS_TCPWM1_2_4:
      OS_TCPWM1_GRP2_CNT4_INTR.B.TC = 1u;
      break;

     case OS_TCPWM1_2_5:
      OS_TCPWM1_GRP2_CNT5_INTR.B.TC = 1u;
      break;

     case OS_TCPWM1_2_6:
      OS_TCPWM1_GRP2_CNT6_INTR.B.TC = 1u;
      break;     
    #endif /* CYT6BJ */
    #endif

    default:
      /* Do nothing */
      break;
  }
}

/*******************************************************************************
** Function Name        : Os_StartTimer                                       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service is used to start the timer based on    **
**                        the channel passed                                  **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : TimerType - Budget Timer or Time Frame Timer        **
**                        LddTickValue - Timer interrupt period               **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GulBudgetTimerCount, Os_GulTFTimerCount          **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_StartTimerHw()                                   **
*******************************************************************************/
 /* polyspace-begin MISRA-C3:14.3 [Justified:Low] "It is determined by configuration" */
#if (OS_TIMING_PROTECTION == STD_ON)
/* polyspace +1 CODE-METRIC:vg [Justified:Low] "The number of linearly independent paths through a function body is justified" */
FUNC(void, OS_CODE) Os_StartTimer(uint8 TimerType, TickType LddTickValue)
{
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  OS_GET_CORE_ID(OS_CORE_ID);

  if (TimerType == OS_BUDGET_WATCHDOG)
  {
    #if (OS_MULTICORE == STD_ON)
    /* @CTEC :  Justify and exclude from coverage - HW register setup code. Varies by MCU. Covered in mSQT. */
    #if (OS_PROCESSOR_SERIES == CYT4BB)
    if (OS_CORE_ID == OS_ZERO)
    {
      Os_StartTCPWM(OS_TCPWM0_2_1, LddTickValue);
      Os_GulBudgetTimerCount[OS_CORE_ID] = OS_TCPWM0_GRP2_CNT1_COUNTER;
    }
    else if (OS_CORE_ID == OS_ONE)
    {
      Os_StartTCPWM(OS_TCPWM0_2_3, LddTickValue);
      Os_GulBudgetTimerCount[OS_CORE_ID] = OS_TCPWM0_GRP2_CNT3_COUNTER;
    }
    #elif ((OS_PROCESSOR_SERIES == CYT4BF) || (OS_PROCESSOR_SERIES == CYT6BJ))
    if (OS_CORE_ID == OS_ZERO)
    {
      Os_StartTCPWM(OS_TCPWM0_2_1, LddTickValue);
      Os_GulBudgetTimerCount[OS_CORE_ID] = OS_TCPWM0_GRP2_CNT1_COUNTER;
    }
    /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
    else if (OS_CORE_ID == OS_ONE)
    {
      Os_StartTCPWM(OS_TCPWM1_2_1, LddTickValue);
      Os_GulBudgetTimerCount[OS_CORE_ID] = OS_TCPWM1_GRP2_CNT1_COUNTER;
    }
    #if (OS_PROCESSOR_SERIES == CYT6BJ)
    #if (OS_CORE_COUNT > OS_TWO)
    /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
    else if (OS_CORE_ID == OS_TWO)
    {
      Os_StartTCPWM(OS_TCPWM1_2_3, LddTickValue);
      Os_GulBudgetTimerCount[OS_CORE_ID] = OS_TCPWM1_GRP2_CNT3_COUNTER;
    }
    #if (OS_CORE_COUNT > OS_THREE)
    /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
    else if (OS_CORE_ID == OS_THREE)
    {
      Os_StartTCPWM(OS_TCPWM1_2_5, LddTickValue);
      Os_GulBudgetTimerCount[OS_CORE_ID] = OS_TCPWM1_GRP2_CNT5_COUNTER;
    }    
    #endif /* #if (OS_CORE_COUNT > OS_TWO) */
    #endif /* #if (OS_CORE_COUNT > OS_THREE) */
    #endif /*(OS_PROCESSOR_SERIES == CYT6BJ)*/
    /* polyspace-begin CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
    else
	{
       /*for misra-c rule*/
    }
    /* polyspace-end CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
    #endif
    #else
    Os_StartTCPWM(OS_TCPWM0_2_1, LddTickValue);
    Os_GulBudgetTimerCount[OS_CORE_ID] = OS_TCPWM0_GRP2_CNT1_COUNTER;
    #endif
  }
  else
  {
    #if (OS_MULTICORE == STD_ON)
    /* @CTEC :  Justify and exclude from coverage - HW register setup code. Varies by MCU. Covered in mSQT. */
    #if (OS_PROCESSOR_SERIES == CYT4BB)
    if (OS_CORE_ID == OS_ZERO)
    {
      Os_StartTCPWM(OS_TCPWM0_2_2, LddTickValue);
      Os_GulTFTimerCount[OS_CORE_ID] = OS_TCPWM0_GRP2_CNT2_COUNTER;
    }
    else if (OS_CORE_ID == OS_ONE)
    {
      Os_StartTCPWM(OS_TCPWM0_2_4, LddTickValue);
      Os_GulBudgetTimerCount[OS_CORE_ID] = OS_TCPWM0_GRP2_CNT4_COUNTER;
    }
    #elif ((OS_PROCESSOR_SERIES == CYT4BF) || (OS_PROCESSOR_SERIES == CYT6BJ))
    if (OS_CORE_ID == OS_ZERO)
    {
      Os_StartTCPWM(OS_TCPWM0_2_2, LddTickValue);
      Os_GulTFTimerCount[OS_CORE_ID] = OS_TCPWM0_GRP2_CNT2_COUNTER;
    }
    /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
    else if (OS_CORE_ID == OS_ONE)
    {
      Os_StartTCPWM(OS_TCPWM1_2_2, LddTickValue);
      Os_GulBudgetTimerCount[OS_CORE_ID] = OS_TCPWM1_GRP2_CNT2_COUNTER;
    }
    #if (OS_PROCESSOR_SERIES == CYT6BJ)
    #if (OS_CORE_COUNT > OS_TWO)
    /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
    else if (OS_CORE_ID == OS_TWO)
    {
      Os_StartTCPWM(OS_TCPWM1_2_4, LddTickValue);
      Os_GulTFTimerCount[OS_CORE_ID] = OS_TCPWM1_GRP2_CNT4_COUNTER;
    }
    #if (OS_CORE_COUNT > OS_THREE)
    /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
    else if (OS_CORE_ID == OS_THREE)
    {
      Os_StartTCPWM(OS_TCPWM1_2_6, LddTickValue);
      Os_GulBudgetTimerCount[OS_CORE_ID] = OS_TCPWM1_GRP2_CNT6_COUNTER;
    } 
    #endif /* #if (OS_CORE_COUNT > OS_TWO) */
    #endif /* #if (OS_CORE_COUNT > OS_THREE) */
    #endif /*(OS_PROCESSOR_SERIES == CYT6BJ)*/    
    /* polyspace-begin CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
    else
    {
      /*for misra-c rule*/
    }
    /* polyspace-end CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
    #endif
    #else
    Os_StartTCPWM(OS_TCPWM0_2_2, LddTickValue);
    Os_GulTFTimerCount[OS_CORE_ID] = OS_TCPWM0_GRP2_CNT2_COUNTER;
    #endif
  }
} /* End of Os_StartTimer(uint8 TimerType, TickType LddTickValue) */
#endif /* End of if (OS_TIMING_PROTECTION == STD_ON) */
/* polyspace-end MISRA-C3:14.3 [Justified:Low] "It is determined by configuration" */

/*******************************************************************************
** Function Name        : Os_StopTimer                                        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service is used to stop the timer based on     **
**                        the channel passed                                  **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : TimerType - Budget Timer or Time Frame Timer        **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_StopTimerHw()                                    **
*******************************************************************************/
 /* polyspace-begin MISRA-C3:14.3 [Justified:Low] "It is determined by configuration" */
#if (OS_TIMING_PROTECTION == STD_ON)
/* polyspace +2 CODE-METRIC:calling [Justified:Low] "Function is use to stop the timer based on the channel passed " */
/* polyspace +1 CODE-METRIC:vg [Justified:Low] "The number of linearly independent paths through a function body is justified" */
FUNC(void, OS_CODE) Os_StopTimer(uint8 TimerType)
{
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  OS_GET_CORE_ID(OS_CORE_ID);

  if (TimerType == OS_BUDGET_WATCHDOG)
  {
    /* Stop the timer */
    #if (OS_MULTICORE == STD_ON)
    /* @CTEC :  Justify and exclude from coverage - HW register setup code. Varies by MCU. Covered in mSQT. */
    #if (OS_PROCESSOR_SERIES == CYT4BB)
    if (OS_CORE_ID == OS_ZERO)
    {
      Os_StopTCPWM(OS_TCPWM0_2_1);
    }
    else if (OS_CORE_ID == OS_ONE)
    {
      Os_StopTCPWM(OS_TCPWM0_2_3);
    }
    #elif ((OS_PROCESSOR_SERIES == CYT4BF) || (OS_PROCESSOR_SERIES == CYT6BJ))
    if (OS_CORE_ID == OS_ZERO)
    {
      Os_StopTCPWM(OS_TCPWM0_2_1);
    }
    /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
    else if (OS_CORE_ID == OS_ONE)
    {
      Os_StopTCPWM(OS_TCPWM1_2_1);
    }
    #if (OS_PROCESSOR_SERIES == CYT6BJ)
    #if (OS_CORE_COUNT > OS_TWO)
    /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
    else if (OS_CORE_ID == OS_TWO)
    {
      Os_StopTCPWM(OS_TCPWM1_2_3);
    }
    #if (OS_CORE_COUNT > OS_THREE)
    /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
    else if (OS_CORE_ID == OS_THREE)
    {
      Os_StopTCPWM(OS_TCPWM1_2_5);
    }
    #endif /* #if (OS_CORE_COUNT > OS_TWO) */
    #endif /* #if (OS_CORE_COUNT > OS_THREE) */
    #endif
    /* polyspace-begin CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
    else
	{
      /*for misra-c rule*/
    }
    /* polyspace-end CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
    #endif
    #else
    Os_StopTCPWM(OS_TCPWM0_2_1);
    #endif
  }
  else
  {
    /* Stop the timer */
    #if (OS_MULTICORE == STD_ON)
    /* @CTEC :  Justify and exclude from coverage - HW register setup code. Varies by MCU. Covered in mSQT. */
    #if (OS_PROCESSOR_SERIES == CYT4BB)
    if (OS_CORE_ID == OS_ZERO)
    {
      Os_StopTCPWM(OS_TCPWM0_2_2);
    }
    else if (OS_CORE_ID == OS_ONE)
    {
      Os_StopTCPWM(OS_TCPWM0_2_4);
    }
    #elif ((OS_PROCESSOR_SERIES == CYT4BF) || (OS_PROCESSOR_SERIES == CYT6BJ))
    if (OS_CORE_ID == OS_ZERO)
    {
      Os_StopTCPWM(OS_TCPWM0_2_2);
    }
    /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
    else if (OS_CORE_ID == OS_ONE)
    {
      Os_StopTCPWM(OS_TCPWM1_2_2);
    }
    #if (OS_PROCESSOR_SERIES == CYT6BJ)
    #if (OS_CORE_COUNT > OS_TWO)
    /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
    else if (OS_CORE_ID == OS_TWO)
    {
      Os_StopTCPWM(OS_TCPWM1_2_4);
    }
    #if (OS_CORE_COUNT > OS_THREE)
    /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
    else if (OS_CORE_ID == OS_THREE)
    {
      Os_StopTCPWM(OS_TCPWM1_2_6);
    }
    #endif /* #if (OS_CORE_COUNT > OS_TWO) */
    #endif /* #if (OS_CORE_COUNT > OS_THREE) */
    #endif /* (OS_PROCESSOR_SERIES == CYT6BJ) */
    /* polyspace-begin CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
    else
    {
      /*for misra-c rule*/
    }
    /* polyspace-end CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
    #endif
    #else
    Os_StopTCPWM(OS_TCPWM0_2_2);
    #endif
  }
} /* End of Os_StopTimer(uint8 TimerType) */
#endif /* End of if (OS_TIMING_PROTECTION == STD_ON) */
 /* polyspace-end MISRA-C3:14.3 [Justified:Low] "It is determined by configuration" */


/*******************************************************************************
** Function Name        : Os_TimingBudgetIsr                                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service is used to service TPS budget          **
**                        interrupt                                           **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GblTPSFlag, Os_GddFaultyTask                     **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_ClearTimerIntFlag()                              **
*******************************************************************************/
 /* polyspace-begin MISRA-C3:14.3 [Justified:Low] "It is determined by configuration" */
#if (OS_TIMING_PROTECTION == STD_ON)
#if ((OS_TASK_TP_EB == STD_ON) || (OS_ISR_TP_EB == STD_ON) || (OS_INTLOCK_TP_EB == STD_ON) || (OS_ALLINTLOCK_TP_EB == STD_ON) || (OS_RES_TP_EB == STD_ON))
FUNC(void, OS_CODE) Os_TimingBudgetIsr(void)
{
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);

  if ((Os_GddFaultyTask[OS_CORE_ID] != INVALID_TASK) &&
      (Os_GaaTask[Os_GddFaultyTask[OS_CORE_ID]].ddState == SUSPENDED))
  {
    Os_GddFaultyTask[OS_CORE_ID] = INVALID_TASK;
  }
  else
  {
    Os_GblTPSFlag[OS_CORE_ID] = OS_TRUE;
  }

  #if (OS_MULTICORE == STD_ON)
  /* @CTEC :  Justify and exclude from coverage - HW register setup code. Varies by MCU. Covered in mSQT. */
  #if (OS_PROCESSOR_SERIES == CYT4BB)
  if (OS_CORE_ID == OS_ZERO)
  {
    Os_ClearTimerIntFlag(OS_TCPWM0_2_1);
  }
  else if (OS_CORE_ID == OS_ONE)
  {
    Os_ClearTimerIntFlag(OS_TCPWM0_2_3);
  }
  #elif ((OS_PROCESSOR_SERIES == CYT4BF) || (OS_PROCESSOR_SERIES == CYT6BJ))
  if (OS_CORE_ID == OS_ZERO)
  {
    Os_ClearTimerIntFlag(OS_TCPWM0_2_1);
  }
  /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
  else if (OS_CORE_ID == OS_ONE)
  {
    Os_ClearTimerIntFlag(OS_TCPWM1_2_1);
  }
  #if (OS_PROCESSOR_SERIES == CYT6BJ)
  #if (OS_CORE_COUNT > OS_TWO)
  /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
  else if (OS_CORE_ID == OS_TWO)
  {
    Os_ClearTimerIntFlag(OS_TCPWM1_2_3);
  }
  #if (OS_CORE_COUNT > OS_THREE)
  /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
  else if (OS_CORE_ID == OS_THREE)
  {
    Os_ClearTimerIntFlag(OS_TCPWM1_2_5);
  }
  #endif /* #if (OS_CORE_COUNT > OS_TWO) */
  #endif /* #if (OS_CORE_COUNT > OS_THEE) */
  #endif /*(OS_PROCESSOR_SERIES == CYT6BJ)*/
  /* polyspace-begin CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
  else
  {
  
  }
  /* polyspace-end CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
  #endif
  #else
  Os_ClearTimerIntFlag(OS_TCPWM0_2_1);
  #endif
} /* End of Os_TimingBudgetIsr(void) */
#endif /* End of if ((OS_TASK_TP_EB == STD_ON) || (OS_ISR_TP_EB == STD_ON)) */
#endif /* End of if (OS_TIMING_PROTECTION == STD_ON) */
/* polyspace-end MISRA-C3:14.3 [Justified:Low] "It is determined by configuration" */

/*******************************************************************************
** Function Name        : Os_TimingBudgetIsrCore1                             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service is used to service TPS budget          **
**                        interrupt for Core1                                 **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GblTPSFlag                                       **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_ClearTimerIntFlag()                              **
*******************************************************************************/
 /* polyspace-begin MISRA-C3:14.3 [Justified:Low] "It is determined by configuration" */
#if (OS_TIMING_PROTECTION == STD_ON)
#if ((OS_TASK_TP_EB == STD_ON) || (OS_ISR_TP_EB == STD_ON))
#if (OS_MULTICORE == STD_ON)
FUNC(void, OS_CODE) Os_TimingBudgetIsrCore1(void)
{
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);

  if ((Os_GddFaultyTask[OS_CORE_ID] != INVALID_TASK) &&
      (Os_GaaTask[Os_GddFaultyTask[OS_CORE_ID]].ddState == SUSPENDED))
  {
    Os_GddFaultyTask[OS_CORE_ID] = INVALID_TASK;
  }
  else
  {
    Os_GblTPSFlag[OS_CORE_ID] = OS_TRUE;
  }

  /* @CTEC :  Justify and exclude from coverage - HW register setup code. Varies by MCU. Covered in mSQT. */
  #if (OS_PROCESSOR_SERIES == CYT4BB)
  if (OS_CORE_ID == OS_ZERO)
  {
    Os_ClearTimerIntFlag(OS_TCPWM0_2_1);
  }
  else if (OS_CORE_ID == OS_ONE)
  {
    Os_ClearTimerIntFlag(OS_TCPWM0_2_3);
  }
  #elif ((OS_PROCESSOR_SERIES == CYT4BF) || (OS_PROCESSOR_SERIES == CYT6BJ))
  if (OS_CORE_ID == OS_ZERO)
  {
    Os_ClearTimerIntFlag(OS_TCPWM0_2_1);
  }
  /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
  else if (OS_CORE_ID == OS_ONE)
  {
    Os_ClearTimerIntFlag(OS_TCPWM1_2_1);
  }
  #if (OS_PROCESSOR_SERIES == CYT6BJ)
  #if (OS_CORE_COUNT > OS_TWO)
  /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
  else if (OS_CORE_ID == OS_TWO)
  {
    Os_ClearTimerIntFlag(OS_TCPWM1_2_3);
  }
  #if (OS_CORE_COUNT > OS_THREE)
  /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
  else if (OS_CORE_ID == OS_THREE)
  {
    Os_ClearTimerIntFlag(OS_TCPWM1_2_5);
  }
  #endif /* #if (OS_CORE_COUNT > OS_TWO) */
  #endif /* #if (OS_CORE_COUNT > OS_THREE) */
  #endif /*(OS_PROCESSOR_SERIES == CYT6BJ)*/  
  /* polyspace-begin CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
  else
  {
    /*for misra-c rule*/
  }
  /* polyspace-end CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
  #endif
} /* End of Os_TimingBudgetIsrCore1(void) */
#endif /* Multicore */
#endif /* End of ((OS_TASK_TP_EB == STD_ON) || (OS_ISR_TP_EB == STD_ON)) */
#endif /* End of (OS_TIMING_PROTECTION == STD_ON) */
/* polyspace-end MISRA-C3:14.3 [Justified:Low] "It is determined by configuration" */

/*******************************************************************************
** Function Name        : Os_TimingBudgetIsrCore2                             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service is used to service TPS budget          **
**                        interrupt for Core2                                 **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GblTPSFlag                                       **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_ClearTimerIntFlag()                              **
*******************************************************************************/
 /* polyspace-begin MISRA-C3:14.3 [Justified:Low] "It is determined by configuration" */
#if (OS_TIMING_PROTECTION == STD_ON)
#if ((OS_TASK_TP_EB == STD_ON) || (OS_ISR_TP_EB == STD_ON))
#if (OS_MULTICORE == STD_ON)
FUNC(void, OS_CODE) Os_TimingBudgetIsrCore2(void)
{
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);

  if ((Os_GddFaultyTask[OS_CORE_ID] != INVALID_TASK) &&
      (Os_GaaTask[Os_GddFaultyTask[OS_CORE_ID]].ddState == SUSPENDED))
  {
    Os_GddFaultyTask[OS_CORE_ID] = INVALID_TASK;
  }
  else
  {
    Os_GblTPSFlag[OS_CORE_ID] = OS_TRUE;
  }

  /* @CTEC :  Justify and exclude from coverage - HW register setup code. Varies by MCU. Covered in mSQT. */
  #if (OS_PROCESSOR_SERIES == CYT4BB)
  if (OS_CORE_ID == OS_ZERO)
  {
    Os_ClearTimerIntFlag(OS_TCPWM0_2_1);
  }
  else if (OS_CORE_ID == OS_ONE)
  {
    Os_ClearTimerIntFlag(OS_TCPWM0_2_3);
  }
  #elif ((OS_PROCESSOR_SERIES == CYT4BF) || (OS_PROCESSOR_SERIES == CYT6BJ))
  if (OS_CORE_ID == OS_ZERO)
  {
    Os_ClearTimerIntFlag(OS_TCPWM0_2_1);
  }
  /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
  else if (OS_CORE_ID == OS_ONE)
  {
    Os_ClearTimerIntFlag(OS_TCPWM1_2_1);
  }
  #if (OS_PROCESSOR_SERIES == CYT6BJ)
  #if (OS_CORE_COUNT > OS_TWO)
  /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
  else if (OS_CORE_ID == OS_TWO)
  {
    Os_ClearTimerIntFlag(OS_TCPWM1_2_3);
  }
  #if (OS_CORE_COUNT > OS_THREE)
  /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
  else if (OS_CORE_ID == OS_THREE)
  {
    Os_ClearTimerIntFlag(OS_TCPWM1_2_5);
  }
  #endif /* #if (OS_CORE_COUNT > OS_TWO) */
  #endif /* #if (OS_CORE_COUNT > OS_THREE) */
  #endif /*(OS_PROCESSOR_SERIES == CYT6BJ)*/  
  /* polyspace-begin CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
  else
  {
    /*for misra-c rule*/
  }
  /* polyspace-end CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
  #endif
} /* End of Os_TimingBudgetIsrCore2(void) */
#endif /* Multicore */
#endif /* End of if ((OS_TASK_TP_EB == STD_ON) || (OS_ISR_TP_EB == STD_ON)) */
#endif /* End of if (OS_TIMING_PROTECTION == STD_ON) */
 /* polyspace-end MISRA-C3:14.3 [Justified:Low] "It is determined by configuration" */

/*******************************************************************************
** Function Name        : Os_TimingBudgetIsrCore3                             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service is used to service TPS budget          **
**                        interrupt for Core3                                 **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GblTPSFlag                                       **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_ClearTimerIntFlag()                              **
*******************************************************************************/
 /* polyspace-begin MISRA-C3:14.3 [Justified:Low] "It is determined by configuration" */
#if (OS_TIMING_PROTECTION == STD_ON)
#if ((OS_TASK_TP_EB == STD_ON) || (OS_ISR_TP_EB == STD_ON))
#if (OS_MULTICORE == STD_ON)
FUNC(void, OS_CODE) Os_TimingBudgetIsrCore3(void)
{
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);

  if ((Os_GddFaultyTask[OS_CORE_ID] != INVALID_TASK) &&
      (Os_GaaTask[Os_GddFaultyTask[OS_CORE_ID]].ddState == SUSPENDED))
  {
    Os_GddFaultyTask[OS_CORE_ID] = INVALID_TASK;
  }
  else
  {
    Os_GblTPSFlag[OS_CORE_ID] = OS_TRUE;
  }

  /* @CTEC :  Justify and exclude from coverage - HW register setup code. Varies by MCU. Covered in mSQT. */
  #if (OS_PROCESSOR_SERIES == CYT4BB)
  if (OS_CORE_ID == OS_ZERO)
  {
    Os_ClearTimerIntFlag(OS_TCPWM0_2_1);
  }
  else if (OS_CORE_ID == OS_ONE)
  {
    Os_ClearTimerIntFlag(OS_TCPWM0_2_3);
  }
  #elif ((OS_PROCESSOR_SERIES == CYT4BF) || (OS_PROCESSOR_SERIES == CYT6BJ))
  if (OS_CORE_ID == OS_ZERO)
  {
    Os_ClearTimerIntFlag(OS_TCPWM0_2_1);
  }
  /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
  else if (OS_CORE_ID == OS_ONE)
  {
    Os_ClearTimerIntFlag(OS_TCPWM1_2_1);
  }
  #if (OS_PROCESSOR_SERIES == CYT6BJ)
  #if (OS_CORE_COUNT > OS_TWO)
  /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
  else if (OS_CORE_ID == OS_TWO)
  {
    Os_ClearTimerIntFlag(OS_TCPWM1_2_3);
  }
  #if (OS_CORE_COUNT > OS_THREE)
  /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
  else if (OS_CORE_ID == OS_THREE)
  {
    Os_ClearTimerIntFlag(OS_TCPWM1_2_5);
  }
  #endif /* #if (OS_CORE_COUNT > OS_TWO) */
  #endif /* #if (OS_CORE_COUNT > OS_THREE) */
  #endif /*(OS_PROCESSOR_SERIES == CYT6BJ)*/  
  /* polyspace-begin CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
  else
  {
    /*for misra-c rule*/
  }
  /* polyspace-end CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
  #endif
} /* End of Os_TimingBudgetIsrCore3(void) */
#endif /* Multicore */
#endif /* End of if ((OS_TASK_TP_EB == STD_ON) || (OS_ISR_TP_EB == STD_ON)) */
#endif /* End of if (OS_TIMING_PROTECTION == STD_ON) */
/* polyspace-end MISRA-C3:14.3 [Justified:Low] "It is determined by configuration" */

/*******************************************************************************
** Function Name        : Os_TimeFrameIsr                                     **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : TPS time frame interrupt service routine            **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_TimeFrameHandler(), Os_ClearTimerIntFlag()       **
*******************************************************************************/
 /* polyspace-begin MISRA-C3:14.3 [Justified:Low] "It is determined by configuration" */
#if (OS_TIMING_PROTECTION == STD_ON)
#if ((OS_ISR_TP_TF == STD_ON) || (OS_TASK_TP_TF == STD_ON))
FUNC(void, OS_CODE) Os_TimeFrameIsr(void)
{
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  OS_GET_CORE_ID(OS_CORE_ID);

  Os_TimeFrameHandler();

  #if (OS_MULTICORE == STD_ON)
  /* @CTEC :  Justify and exclude from coverage - HW register setup code. Varies by MCU. Covered in mSQT. */
  #if (OS_PROCESSOR_SERIES == CYT4BB)
  if (OS_CORE_ID == OS_ZERO)
  {
    Os_ClearTimerIntFlag(OS_TCPWM0_2_2);
  }
  else if (OS_CORE_ID == OS_ONE)
  {
    Os_ClearTimerIntFlag(OS_TCPWM0_2_4);
  }
  #elif ((OS_PROCESSOR_SERIES == CYT4BF) || (OS_PROCESSOR_SERIES == CYT6BJ))
  if (OS_CORE_ID == OS_ZERO)
  {
    Os_ClearTimerIntFlag(OS_TCPWM0_2_2);
  }
  /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
  else if (OS_CORE_ID == OS_ONE)
  {
    Os_ClearTimerIntFlag(OS_TCPWM1_2_2);
  }
  #if (OS_PROCESSOR_SERIES == CYT6BJ)
  #if (OS_CORE_COUNT > OS_TWO)
  /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
  else if (OS_CORE_ID == OS_TWO)
  {
    Os_ClearTimerIntFlag(OS_TCPWM1_2_4);
  }
  #if (OS_CORE_COUNT > OS_THREE)
  /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
  else if (OS_CORE_ID == OS_THREE)
  {
    Os_ClearTimerIntFlag(OS_TCPWM1_2_6);
  }
  #endif /* #if (OS_CORE_COUNT > OS_TWO) */
  #endif /* #if (OS_CORE_COUNT > OS_THREE) */
  #endif /* end if OS_PROCESSOR_SERIES == CYT4BF || (OS_PROCESSOR_SERIES == CYT6BJ)*/
  /* polyspace-begin CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
  else
  {
    /*for misra-c rule*/
  }
  /* polyspace-end CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
  #endif
  #else
  Os_ClearTimerIntFlag(OS_TCPWM0_2_2);
  #endif
} /* End of Os_TimeFrameIsr(void) */
#endif /* ((OS_ISR_TP_TF == STD_ON) || (OS_TASK_TP_TF == STD_ON)) */
#endif /* End of if (OS_TIMING_PROTECTION == STD_ON) */
/* polyspace-end MISRA-C3:14.3 [Justified:Low] "It is determined by configuration" */

/*******************************************************************************
** Function Name        : Os_TimeFrameIsrCore1                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : TPS time frame interrupt service routine for Core1  **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_TimeFrameHandler(), Os_ClearTimerIntFlag()       **
*******************************************************************************/
 /* polyspace-begin MISRA-C3:14.3 [Justified:Low] "It is determined by configuration" */
#if (OS_TIMING_PROTECTION == STD_ON)
#if ((OS_ISR_TP_TF == STD_ON) || (OS_TASK_TP_TF == STD_ON))
FUNC(void, OS_CODE) Os_TimeFrameIsrCore1(void)
{
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  OS_GET_CORE_ID(OS_CORE_ID);

  Os_TimeFrameHandler();

  #if (OS_MULTICORE == STD_ON)
  /* @CTEC :  Justify and exclude from coverage - HW register setup code. Varies by MCU. Covered in mSQT. */
  #if (OS_PROCESSOR_SERIES == CYT4BB)
  if (OS_CORE_ID == OS_ZERO)
  {
    Os_ClearTimerIntFlag(OS_TCPWM0_2_2);
  }
  else if (OS_CORE_ID == OS_ONE)
  {
    Os_ClearTimerIntFlag(OS_TCPWM0_2_4);
  }
  #elif ((OS_PROCESSOR_SERIES == CYT4BF) || (OS_PROCESSOR_SERIES == CYT6BJ))
  if (OS_CORE_ID == OS_ZERO)
  {
    Os_ClearTimerIntFlag(OS_TCPWM0_2_2);
  }
  /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
  else if (OS_CORE_ID == OS_ONE)
  {
    Os_ClearTimerIntFlag(OS_TCPWM1_2_2);
  }
  #if (OS_PROCESSOR_SERIES == CYT6BJ)
  #if (OS_CORE_COUNT > OS_TWO)
  /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
  else if (OS_CORE_ID == OS_TWO)
  {
    Os_ClearTimerIntFlag(OS_TCPWM1_2_4);
  }
  #if (OS_CORE_COUNT > OS_THREE)
  /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
  else if (OS_CORE_ID == OS_THREE)
  {
    Os_ClearTimerIntFlag(OS_TCPWM1_2_6);
  }
  #endif /* #if (OS_CORE_COUNT > OS_TWO) */
  #endif /* #if (OS_CORE_COUNT > OS_THREE) */
  #endif  
  /* polyspace-begin CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
  else
  {
    /*for misra-c rule*/
  }
  /* polyspace-end CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
  #endif
  #else
  Os_ClearTimerIntFlag(OS_TCPWM0_2_2);
  #endif
} /* End of Os_TimeFrameIsr(void) */
#endif /* ((OS_ISR_TP_TF == STD_ON) || (OS_TASK_TP_TF == STD_ON)) */
#endif /* End of if (OS_TIMING_PROTECTION == STD_ON) */
/* polyspace-end MISRA-C3:14.3 [Justified:Low] "It is determined by configuration" */

/*******************************************************************************
** Function Name        : Os_TimeFrameIsrCore2                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : TPS time frame interrupt service routine for Core2  **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_TimeFrameHandler(), Os_ClearTimerIntFlag()       **
*******************************************************************************/
 /* polyspace-begin MISRA-C3:14.3 [Justified:Low] "It is determined by configuration" */
#if (OS_TIMING_PROTECTION == STD_ON)
#if ((OS_ISR_TP_TF == STD_ON) || (OS_TASK_TP_TF == STD_ON))
FUNC(void, OS_CODE) Os_TimeFrameIsrCore2(void)
{
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  OS_GET_CORE_ID(OS_CORE_ID);

  Os_TimeFrameHandler();

  #if (OS_MULTICORE == STD_ON)
  /* @CTEC :  Justify and exclude from coverage - HW register setup code. Varies by MCU. Covered in mSQT. */
  #if (OS_PROCESSOR_SERIES == CYT4BB)
  if (OS_CORE_ID == OS_ZERO)
  {
    Os_ClearTimerIntFlag(OS_TCPWM0_2_2);
  }
  else if (OS_CORE_ID == OS_ONE)
  {
    Os_ClearTimerIntFlag(OS_TCPWM0_2_4);
  }
  #elif ((OS_PROCESSOR_SERIES == CYT4BF) || (OS_PROCESSOR_SERIES == CYT6BJ))
  if (OS_CORE_ID == OS_ZERO)
  {
    Os_ClearTimerIntFlag(OS_TCPWM0_2_2);
  }
  /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
  else if (OS_CORE_ID == OS_ONE)
  {
    Os_ClearTimerIntFlag(OS_TCPWM1_2_2);
  }
  #if (OS_PROCESSOR_SERIES == CYT6BJ)
  #if (OS_CORE_COUNT > OS_TWO)
  /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
  else if (OS_CORE_ID == OS_TWO)
  {
    Os_ClearTimerIntFlag(OS_TCPWM1_2_4);
  }
  #if (OS_CORE_COUNT > OS_THREE)
  /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
  else if (OS_CORE_ID == OS_THREE)
  {
    Os_ClearTimerIntFlag(OS_TCPWM1_2_6);
  }
  #endif /* #if (OS_CORE_COUNT > OS_TWO) */
  #endif /* #if (OS_CORE_COUNT > OS_THREE) */
  #endif 
  /* polyspace-begin CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
  else
  {

  } 
  /* polyspace-end CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
  #endif
  #else
  Os_ClearTimerIntFlag(OS_TCPWM0_2_2);
  #endif
} /* End of Os_TimeFrameIsr(void) */
#endif /* ((OS_ISR_TP_TF == STD_ON) || (OS_TASK_TP_TF == STD_ON)) */
#endif /* End of if (OS_TIMING_PROTECTION == STD_ON) */
/* polyspace-end MISRA-C3:14.3 [Justified:Low] "It is determined by configuration" */


/*******************************************************************************
** Function Name        : Os_TimeFrameIsrCore3                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : TPS time frame interrupt service routine for Core3  **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_TimeFrameHandler(), Os_ClearTimerIntFlag()       **
*******************************************************************************/
 /* polyspace-begin MISRA-C3:14.3 [Justified:Low] "It is determined by configuration" */
#if (OS_TIMING_PROTECTION == STD_ON)
#if ((OS_ISR_TP_TF == STD_ON) || (OS_TASK_TP_TF == STD_ON))
FUNC(void, OS_CODE) Os_TimeFrameIsrCore3(void)
{
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  OS_GET_CORE_ID(OS_CORE_ID);

  Os_TimeFrameHandler();

  #if (OS_MULTICORE == STD_ON)
  /* @CTEC :  Justify and exclude from coverage - HW register setup code. Varies by MCU. Covered in mSQT. */
  #if (OS_PROCESSOR_SERIES == CYT4BB)
  if (OS_CORE_ID == OS_ZERO)
  {
    Os_ClearTimerIntFlag(OS_TCPWM0_2_2);
  }
  else if (OS_CORE_ID == OS_ONE)
  {
    Os_ClearTimerIntFlag(OS_TCPWM0_2_4);
  }
  #elif ((OS_PROCESSOR_SERIES == CYT4BF) || (OS_PROCESSOR_SERIES == CYT6BJ))
  if (OS_CORE_ID == OS_ZERO)
  {
    Os_ClearTimerIntFlag(OS_TCPWM0_2_2);
  }
  /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
  else if (OS_CORE_ID == OS_ONE)
  {
    Os_ClearTimerIntFlag(OS_TCPWM1_2_2);
  }
  #if (OS_PROCESSOR_SERIES == CYT6BJ)
  #if (OS_CORE_COUNT > OS_TWO)
  /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
  else if (OS_CORE_ID == OS_TWO)
  {
    Os_ClearTimerIntFlag(OS_TCPWM1_2_4);
  }
  #if (OS_CORE_COUNT > OS_THREE)
  /* polyspace +1 MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CWE:561 CWE:570 CWE:571 [Justified:Lows] "It is determined by configuration" */
  else if (OS_CORE_ID == OS_THREE)
  {
    Os_ClearTimerIntFlag(OS_TCPWM1_2_6);
  }
  #endif /* @#if (OS_CORE_COUNT > OS_THREE) */
  #endif /* @#if (OS_CORE_COUNT > OS_TWO) */
  #endif 
  /* polyspace-begin CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
  else
  {
    /*for misra-c rule*/
  } 
  /* polyspace-end CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
  #endif
  #else
  Os_ClearTimerIntFlag(OS_TCPWM0_2_2);
  #endif
} /* End of Os_TimeFrameIsr(void) */
#endif /* ((OS_ISR_TP_TF == STD_ON) || (OS_TASK_TP_TF == STD_ON)) */
#endif /* End of if (OS_TIMING_PROTECTION == STD_ON) */
/* polyspace-end MISRA-C3:14.3 [Justified:Low] "It is determined by configuration" */


/*******************************************************************************
** Function Name        : Os_EnableBudgetTimer                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Check budget violation and Excute the budget handler**
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                        Interrupt should be disabled                        **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GblTPSFlag, Os_GucInKernel,                      **
**                        Os_GpStaticTask, Os_GulKernelSP, Os_GulKernelSPBase **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_OsWdgHandler(), Os_DoContextSwitch()             **
*******************************************************************************/
#if (OS_TIMING_PROTECTION == STD_ON)
FUNC(void, OS_CODE) Os_EnableBudgetTimer(void)
{
  P2CONST(Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpNewTaskISR;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  #if(OS_ISR_COUNT > OS_ZERO)
  Os_OldLevel_T LddDefaultLevel = (Os_OldLevel_T) OS_INT_MIN_PRIORITY;
  #endif
  #if (OS_APP_MEMBLK_CNT != OS_ZERO)
  uint32 LulCtrl;
  #endif

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);

  if ((Os_GblTPSFlag[OS_CORE_ID] == OS_TRUE) &&
      (Os_GucNestingCAT1ISR[OS_CORE_ID] == (uint8)OS_ZERO))
  {
    Os_GblTPSFlag[OS_CORE_ID] = OS_FALSE;

    /* Jump to watchdog handler. Previous Task or ISR will be killed */
    Os_OsWdgHandler();
    Os_GddFaultyTask[OS_CORE_ID] = INVALID_TASK;
    LpNewTaskISR = Os_GpStaticTask[OS_CORE_ID];
    /* polyspace-begin MISRA-C3:18.1 [Justified:Medium] "Pointer not access out of array" */

    if (LpNewTaskISR->usType != OS_ISR2)
    {
      Os_GusCallevelCheck[OS_CORE_ID] = (uint16)CONTEXT_SWITCHING_NONE;
      /* Discard kernel stack(stacked by ISR) */
      Os_GulKernelSP[OS_CORE_ID] = Os_GulKernelSPBase[OS_CORE_ID];

      #if(OS_ISR_COUNT > OS_ZERO)
      /* Set lowest priority */
      Os_ResumeInterrupts(&LddDefaultLevel);
      #endif      
    }
    else
    {
      Os_GusCallevelCheck[OS_CORE_ID] = (uint16)OS_CONTEXT_CAT2ISR;
    }
    
    Os_GucInKernel[OS_CORE_ID] = (uint8)OS_ZERO;
    Os_GucSchedReq[OS_CORE_ID] = (uint8)OS_ZERO;

    if(Os_GucKillCAT2ISR[OS_CORE_ID] == (uint8)OS_ZERO)
    {
      #if (OS_APP_MEMBLK_CNT != OS_ZERO)
      /* polyspace +2 RTE:NIP [Justified:Medium] "ptr points to a valid value and code is verified manually" */
      /* polyspace +1 MISRA-C3:18.1 [Justified:Medium] "Pointer not access out of array"*/
      LulCtrl = __MRS(__CONTROL);
      /* If Application is non-trusted, set privileged mode to user */
      /* polyspace +1 MISRA-C3:18.1 [Justified:Medium] "Pointer not access out of array"*/
      if (LpNewTaskISR->ddAppId < (ApplicationType)Os_Trusted_Start_Indx)
      {
        /* CTRL.nPRIV = 1 which means Thread mode has unprivileged access */
        LulCtrl |= 0x00000001u;
      }
      else
      {
        /* CTRL.nPRIV = 0 which means Thread mode has privileged access */
        LulCtrl &= 0xFFFFFFFEu;
      }
      __MSR(__CONTROL, LulCtrl);
      #endif
      Os_DoContextSwitch(LpNewTaskISR->pContext);
    }
    else
    {
      /* Increase BASEPRI for Preventing Nesting Problem while Kill ISR */
      (void)Os_SetInterruptPriority(OS_INT_MAX_PRIORITY << OS_IPR_LSB);
      /* Need to go to the killed ISR to solve nesting problem */
      Os_DoContextSwitch_ToCAT2();
    }
  }
}
#else
/* polyspace-begin CWE:1071 [Justified:Low] "condition is depend on user configuration" */
/* polyspace +1 MISRA-C3:8.5 [Justified:Low] "This function is defined in .s. So external definition is not visible in Polyspace" */
extern FUNC(void, OS_CODE) Os_EnableBudgetTimer(void);
FUNC(void, OS_CODE) Os_EnableBudgetTimer(void) {} // Empty function for being referenced by Os_Arch_Except.s
/* polyspace-end CWE:1071 [Justified:Low] "condition is depend on user configuration" */
#endif /* End of if (OS_TIMING_PROTECTION == STD_ON) */

/*******************************************************************************
** Function Name        : Os_ForceTimingCore                                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Trigger interrupt timing violation Call Trusted     **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Void                                                **
**                                                                            **
** Preconditions        : StartOs() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
FUNC(void, OS_CODE) Os_ForceTimingCore(CoreIDType CoreID)
{
	/*for unused parameter but need as argument.*/
    OS_UNUSED(CoreID);
    /* Enable budget timer: OS565, OS564 */
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The context of external API which reference by assembly */
    Os_EnableBudgetTimer();  
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The context of external API which reference by assembly */
}
#define OS_STOP_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

/*******************************************************************************
**              PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-end RTE:NIV [Justified:Low] "MCU register access" */
/* polyspace-end RTE:ABS_ADDR [Justified:Low] "MCU register access" */
/* polyspace-end RTE:IDP [Justified:Low] "Configured memory access index" */
/* polyspace-end RTE:OBAI [Justified:Low] "Configured array index" */
/* polyspace-end MISRA-C3:2.5 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-end MISRA-C3:5.4 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-end MISRA-C3:8.4 [Justified:Low] "External linkage is defined in other location" */
/* polyspace-end MISRA-C3:8.7 [Justified:Low] "Function may be referenced in other features" */
/* polyspace-end MISRA-C3:11.4 [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-end ISO-17961:intptrconv [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-end MISRA-C3:20.1 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-end DEFECT:OUT_BOUND_ARRAY [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
/* polyspace-end CERT-C:ARR30-C [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
/* polyspace-end MISRA-C3:18.1 [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
