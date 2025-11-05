/* polyspace:begin<MISRA-C3:1.1:Not a defect:Justify with annotations> The number of macros doesn't matter. */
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
**  SRC-MODULE: OsImp_Arch_EccConfig.c                                        **
**                                                                            **
**  TARGET    : CYTxxx                                                        **
**                                                                            **
**  PRODUCT   : AUTOSAR Platform Integration Code                             **
**                                                                            **
**  PURPOSE   : Set ECM configuration to handle uncorrectable ECC error       **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: yes                                          **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: yes                                       **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision       Date           By           Description                     **
********************************************************************************
** 1.0.0.0_HF2    28-Jul-2025    YE.Lee       CP44STD-7565                    **
** 1.0.0.0_HF1    04-Jun-2025    IJ.Won       CP44STD-2297                    **
** 1.0.0          11-Jul-2024    YE.Lee       CP44-8032,CP44-10312            **
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "OsImp_Arch_EccConfig.h"

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
static FUNC(void, OSIMP_CODE) OsImp_ClearInterrupt(volatile OsImp_FaultStructType *ptscSYSFLT);
static FUNC(void, OSIMP_CODE) OsImp_ClearStatus(volatile OsImp_FaultStructType *ptscSYSFLT);
static FUNC(OsImp_FaultStructErrorType, OSIMP_CODE) OsImp_GetErrorSource(volatile const OsImp_FaultStructType *ptscSYSFLT);

#define OSIMP_START_SEC_CODE
#include "MemMap.h"
/*******************************************************************************
** Function Name      : OsImp_ClearEccStatus                                  **
**                                                                            **
** Service ID         : NA                                                    **
**                                                                            **
** Description        : Clear Fault Structur for RAM/PFLASH ECC               **
**                                                                            **
** Sync/Async         : Synchronous                                           **
**                                                                            **
** Re-entrancy        : Non Reentrant                                         **
**                                                                            **
** Input Parameters   : None                                                  **
**                                                                            **
** InOut parameter    : None                                                  **
**                                                                            **
** Output Parameters  : None                                                  **
**                                                                            **
** Return parameter   : void                                                  **
**                                                                            **
** Preconditions      : None                                                  **
**                                                                            **
** Remarks            : Global Variable(s) : None                             **
**                                                                            **
**                      Function(s) invoked :                                 **
**                      OsImp_ClearInterrupt, OsImp_ClearStatus,              **
**                      OsImp_GetErrorSource                                  **
*******************************************************************************/
FUNC(void, OSIMP_CODE) OsImp_ClearEccStatus(void)
{
  OsImp_FaultStructErrorType LddFltStatus;
  volatile uint8 LucCnt;

  do {
    LucCnt = 0u;
    OsImp_ClearInterrupt(OSIMP_FAULT_STRUCT1);
	  OsImp_ClearStatus(OSIMP_FAULT_STRUCT1);

    /* Just for delay of H/W */
    do {
      LucCnt++;
    } while(LucCnt < (uint8)OSIMP_TEN);

    LddFltStatus = OsImp_GetErrorSource(OSIMP_FAULT_STRUCT1);
  } while(LddFltStatus != _E_OS_SYSFLT_NO_FAULT);
}

/*******************************************************************************
** Function Name      : OsImp_SetEccConfig                                    **
**                                                                            **
** Service ID         : NA                                                    **
**                                                                            **
** Description        : Set register for ECC notification                     **
**                                                                            **
** Sync/Async         : Synchronous                                           **
**                                                                            **
** Re-entrancy        : Non Reentrant                                         **
**                                                                            **
** Input Parameters   : None                                                  **
**                                                                            **
** InOut parameter    : None                                                  **
**                                                                            **
** Output Parameters  : None                                                  **
**                                                                            **
** Return parameter   : void                                                  **
**                                                                            **
** Preconditions      : None                                                  **
**                                                                            **
** Remarks            : Global Variable(s) : None                             **
**                                                                            **
**                      Function(s) invoked : None                            **
*******************************************************************************/
FUNC(void, OSIMP_CODE) OsImp_SetEccConfig(void)
{
  uint16 LulCoreID;

  for(LulCoreID = 0; LulCoreID < OSIMP_CORE_COUNT; LulCoreID++)
  {
    /* polyspace-begin MISRA-C3:18.1 [Not a defect:Low] "The macro is for access register" */
    OSIMP_CPUSS_CMx_NMI_CTL0(LulCoreID).U = OSIMP_SYSTEM_INT_NUM_FAULT1;
    /* polyspace-end MISRA-C3:18.1 [Not a defect:Low] "The macro is for access register" */
  }

  /* Set Fault Report Structure for detecting ECC errors */
  OSIMP_FAULT_STRUCT1->MASK1 |= OSIMP_FAULT_STRUCT1_MASK1_VALUE;
  #if(OSIMP_CORE_COUNT >= OSIMP_TWO)
  /* Set TCM ECC for CM7_1 */
  OSIMP_FAULT_STRUCT1->MASK0 |= OSIMP_FAULT_STRUCT1_MASK0_VALUE_TCM_1;
  #endif /* #if(OS_CORE_COUNT >= OSIMP_TWO) */
  #if(OSIMP_CORE_COUNT >= OSIMP_THREE)
  /* Set TCM ECC for CM7_2 */
  OSIMP_FAULT_STRUCT1->MASK0 |= OSIMP_FAULT_STRUCT1_MASK0_VALUE_TCM_2;
  #endif /* #if(OS_CORE_COUNT >= OSIMP_THREE) */
  #if(OSIMP_CORE_COUNT >= OSIMP_FOUR)
  /* Set TCM ECC for CM7_3 */
  OSIMP_FAULT_STRUCT1->MASK2 |= OSIMP_FAULT_STRUCT1_MASK2_VALUE_TCM_3;
  #endif /* #if(OS_CORE_COUNT >= OSIMP_FOUR) */

  /* clear ECC status */
  OSIMP_FAULT_STRUCT1->STATUS.U = 0x00000000UL;
  /* clear pending interrupt */
  OSIMP_FAULT_STRUCT1->INTR.U = 0x00000001UL;
  /* Enable interrupt of FAULT_STRUCT1 */
  OSIMP_FAULT_STRUCT1->INTR_MASK.U = 0x00000001UL;

}

/********************************************************************************
 ** Function Name        : OsImp_ClearInterrupt                                **
 **                                                                            **
 ** Service ID           : NA                                                  **
 **                                                                            **
 ** Description          : Clears Active Interrupt Source                      **
 **                                                                            **
 ** Sync/Async           : Synchronous                                         **
 **                                                                            **
 ** Re-entrancy          : Re-entrant                                          **
 **                                                                            **
 ** Input Parameters     : None                                                **
 **                                                                            **
 ** InOut parameter      : ptscSYSFLT The pointer to a structure instance      **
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
static FUNC(void, OSIMP_CODE) OsImp_ClearInterrupt(volatile OsImp_FaultStructType *ptscSYSFLT)
{
  /* clear the interrupt cause */
  ptscSYSFLT->INTR.B.FAULT = (uint8)OSIMP_ONE;
  (void)ptscSYSFLT->INTR.U;
}

/***************************************************************************************
 ** Function Name        : OsImp_ClearStatus                                          **
 **                                                                                   **
 ** Service ID           : NA                                                         **
 **                                                                                   **
 ** Description          : Clear fault status register                                **
 **                                                                                   **
 ** Sync/Async           : Synchronous                                                **
 **                                                                                   **
 ** Re-entrancy          : Re-entrant                                                 **
 **                                                                                   **
 ** Input Parameters     : None                                                       **
 **                                                                                   **
 ** InOut parameter      : ptscSYSFLT  The pointer to a structure instance            **
 **                                                                                   **
 ** Output Parameters    : None                                                       **
 **                                                                                   **
 ** Return parameter     : void                                                       **
 **                                                                                   **
 ** Preconditions        : None                                                       **
 **                                                                                   **
 ** Remarks              : Global Variable(s)     :                                   **
 **                        None                                                       **
 **                                                                                   **
 **                        Function(s) invoked    :                                   **
 **                        None                                                       **
 **************************************************************************************/
static FUNC(void, OSIMP_CODE) OsImp_ClearStatus(volatile OsImp_FaultStructType *ptscSYSFLT)
{
  ptscSYSFLT->STATUS.U = 0x00000000UL;
}

/*******************************************************************************
 ** Function Name        : OsImp_GetErrorSource                               **
 **                                                                           **
 ** Service ID           : NA                                                 **
 **                                                                           **
 ** Description          : Returns the source of error for the fault          **
 **                                                                           **
 ** Sync/Async           : Synchronous                                        **
 **                                                                           **
 ** Re-entrancy          : Re-entrant                                         **
 **                                                                           **
 ** Input Parameters     : None                                               **
 **                                                                           **
 ** InOut parameter      : ptscSYSFLT The pointer to a structure instance     **
 **                                                                           **
 ** Output Parameters    : None                                               **
 **                                                                           **
 ** Return parameter     : OsImp_FaultStructErrorType                         **
 **                                                                           **
 ** Preconditions        : None                                               **
 **                                                                           **
 ** Remarks              : Global Variable(s)     :                           **
 **                        None                                               **
 **                                                                           **
 **                        Function(s) invoked    :                           **
 **                        None                                               **
 ******************************************************************************/
static FUNC(OsImp_FaultStructErrorType, OSIMP_CODE) OsImp_GetErrorSource(volatile const OsImp_FaultStructType *ptscSYSFLT)
{
  OsImp_FaultStructErrorType LddReturn = _E_OS_SYSFLT_NO_FAULT;

  if(ptscSYSFLT->STATUS.B.VALID == (uint8)OSIMP_ONE)
  {
    /* polyspace-begin MISRA-C3:10.5 [Justified:Low] "Not a defect, this is Infineon's guide" */
    LddReturn = (OsImp_FaultStructErrorType)(ptscSYSFLT->STATUS.B.IDX);
    /* polyspace-end MISRA-C3:10.5 [Justified:Low] "Not a defect, this is Infineon's guide" */
  }
  else
  {
    /* for MISRA-C:2012 15.7 */
    LddReturn = _E_OS_SYSFLT_NO_FAULT;
  }
  return LddReturn;
}

#define OSIMP_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
**              PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                  **
*******************************************************************************/
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
