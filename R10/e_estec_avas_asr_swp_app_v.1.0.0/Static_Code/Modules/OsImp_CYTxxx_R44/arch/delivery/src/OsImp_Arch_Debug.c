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
**  SRC-MODULE: OsImp_Arch_Debug.c                                            **
**                                                                            **
**  TARGET    : CYTxxx                                                        **
**                                                                            **
**  PRODUCT   : AUTOSAR OS Improvement Code                                   **
**                                                                            **
**  PURPOSE   : Provision of Debug feature(CPU/IT Load, Stack Depth)          **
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
** 1.0.0.0_HF1    04-Jun-2025    IJ.Won       CP44STD-5115                    **
** 1.0.0          11-Jul-2024    YE.Lee       CP44-8032, CP44-12191           **
*******************************************************************************/

/*******************************************************************************
**                      Polyspace begin                                       **
*******************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "OsImp_Arch_Debug.h"

/*******************************************************************************
**                      Version Information                                   **
*******************************************************************************/

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
#if (OSIMP_DEBUG_CPULOAD == STD_ON)
#if (OSIMP_USE_HW_TIMER == STD_OFF)
#define OSIMP_START_SEC_VAR_CLEARED_BOOLEAN
#include "MemMap.h"
/** This global Variable is used to check whether the counter has increased. */
VAR(uint8, OSIMP_VAR) OsImp_InITEntryhook[OSIMP_CORE_COUNT];
#define OSIMP_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "MemMap.h"
#endif /* #if (OSIMP_USE_HW_TIMER == STD_OFF) */
#endif /* #if (OSIMP_DEBUG_CPULOAD == STD_ON) */
/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#define OSIMP_START_SEC_CODE
#include "MemMap.h"

#if (OSIMP_DEBUG_CPULOAD == STD_ON)
#if (OSIMP_USE_HW_TIMER == STD_OFF)
/*************************************************************************
 ** Function Name        : OsImp_GetTimeStamp                           **
 **                                                                     **
 ** Service ID           : NA                                           **
 **                                                                     **
 ** Description          : This service is used to measure of           **
 **                        current tick                                 **
 **                                                                     **
 ** Sync/Async           : Synchronous                                  **
 **                                                                     **
 ** Re-entrancy          : Non Re-entrant                               **
 **                                                                     **
 ** Input Parameters     : None                                         **
 **                                                                     **
 ** InOut Parameters     : None                                         **
 **                                                                     **
 ** Output Parameters    : None                                         **
 **                                                                     **
 ** Return parameter     : uint32 Lulcurtick                            **        
 **                                                                     **
 ** Preconditions        : NA                                           **
 **                                                                     **
 ** Remarks              : Global Variable(s)     :                     **
 **                        Os_GaaCounter                                **
 **                                                                     **
 **                        Function(s) invoked    :                     **
 **                        OS_DISABLE_AND_SAVE_INTERRUPTS               **
 **                        OS_RESTORE_INTERRUPTS                        **
 ************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "using for measure of current tick" */
FUNC(uint32, OSIMP_CODE) OsImp_GetTimeStamp(void)
{
  uint32 Lulcnt;
  uint32 Lulcurtick;
  uint32 Lulcvr;
  uint32 LulICSR;
  Os_OldLevel_T LsiGlobalIE;
  #if (OSIMP_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  
  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);

  Lulcvr = OS_SYST_CVR;
  LsiGlobalIE = OS_DISABLE_AND_SAVE_INTERRUPTS();
  LulICSR = OSIMP_GET_ICSR();
  
  /* Get occurrence count of Systick Exception */
  /* case 1 - Systick Exception occured : ddCurrentCount differs between IsrEntry and IsrExit */
  if (((LulICSR & OSIMP_ICSR_VECTACTIVE_MASK) == OSIMP_VECTACTIVE_SYSTICK) && (OsImp_InITEntryhook[OS_CORE_ID] == OSIMP_TRUE))
  {
    /* (LulICSR & OSIMP_ICSR_VECTACTIVE_MASK) == OSIMP_VECTACTIVE_SYSTICK : check whether executed in Systick Exception */
    /* Os_InITEntryhook[OS_CORE_ID] == OS_TRUE : check whether caller is Os_IsrEntryHook */
    Lulcnt = (Os_GaaCounter[OS_CORE_ID].ddCurrentCount) + 1u;
  }
  /* case 2 - IRQ occured : Systick can be pended in IsrEntry or IsrExit */
  else if (((LulICSR & OSIMP_ICSR_VECTACTIVE_MASK) != 0) && ((LulICSR & OSIMP_ICSR_VECTPENDING_MASK) == OSIMP_VECTPENDING_SYSTICK))
  {
    /* (LulICSR & OSIMP_ICSR_VECTACTIVE_MASK) != 0 : check whether executed in Handler mode */
    /* (LulICSR & OSIMP_ICSR_VECTPENDING_MASK) == OSIMP_VECTPENDING_SYSTICK : check whether Systick pended */
    if (Lulcvr > OS_SYST_CVR)
    {
      /* (Lulcvr > OS_SYST_CVR): check Systick pended : check whether Systick expired after get Lulcvr */
      Lulcnt = (Os_GaaCounter[OS_CORE_ID].ddCurrentCount) + 1u;
    }
    else
    {
      Lulcnt = Os_GaaCounter[OS_CORE_ID].ddCurrentCount;
    }
  }
  else
  {
    Lulcnt = Os_GaaCounter[OS_CORE_ID].ddCurrentCount;
  }

  /* At this time, the counter may increase as the tick value becomes the RVR */
  /* using Lulcvr to prevent increase currentcount before calculating Lulcurtick */
  Lulcurtick = ((Lulcnt % OSIMP_COUNTER_MIN) * OS_SYST_RVR) + (OS_SYST_RVR - Lulcvr);
  OS_RESTORE_INTERRUPTS(LsiGlobalIE);
  return Lulcurtick;
}
#endif /* #if (OSIMP_USE_HW_TIMER == STD_OFF) */
#endif /* #if (OSIMP_DEBUG_CPULOAD == STD_ON) */

#define OSIMP_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
**              PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                **
*******************************************************************************/

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
