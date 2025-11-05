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
**  SRC-MODULE: BswM_Rule.c                                                   **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR BswM Module                                           **
**                                                                            **
**  PURPOSE   : Define mode arbitration rule                                  **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: no                                           **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Generation Tool Information                           **
********************************************************************************
**  Framework Version: 1.2.6.2                                                **
**  Module Version: 2.0.3.0                                                   **
**                                                                            **
**  Change History: Refer log file (use -l option to generate log file)       **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-begin MISRA-C3:D4.4 [Justified:Medium] "Comment for explain aspects of the code" */

/*******************************************************************************
**                      File Generation Information                           **
*******************************************************************************/
/*
* INPUT FILE:      Configuration\Definition\ECUConfigurationParameters.arxml
*                  Configuration\Definition\Os_ECU_Configuration_PDF_CYT3BB.arxml
*                  Configuration\Ecu\Ecud_BswM.arxml            
*                  Configuration\Ecu\Ecud_Com.arxml             
*                  Configuration\Ecu\Ecud_ComM.arxml            
*                  Configuration\Ecu\Ecud_Crc.arxml             
*                  Configuration\Ecu\Ecud_EcuC.arxml            
*                  Configuration\Ecu\Ecud_EcuM.arxml            
*                  Configuration\Ecu\Ecud_Os.arxml              
*                  Configuration\Ecu\Ecud_PduR.arxml            
*                  Configuration\Ecu\Ecud_Rte.arxml             
*                  Configuration\System\Bswmd\Bswmd_BswM.arxml  
*                  Configuration\System\DataTypes\AUTOSAR_DataTypes.arxml
*                  Configuration\System\Swcd_Bsw\MODE_PortInterfaces.arxml
*                  Configuration\System\Swcd_Bsw\Swcd_Bsw_BswM.arxml
*                  Generated\Bsw_Output\bswmd\Bswmd_Dcm.arxml   
*                  Generated\Bsw_Output\bswmd\Bswmd_EcuM.arxml  
*                  Static_Code\Modules\BswM_R44\generator\BswM_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\Com_R44\generator\Com_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\ComM_R44\generator\ComM_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\EcuM_R44\generator\EcuM_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\EcuM_R44\generator\EcuM_PortInterface.arxml
*                  Static_Code\Modules\Rte_R44\generator\Rte_ECU_Configuration_PDF.arxml
* GENERATED ON: The time-stamp is removed
*/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-begin MISRA-C3:10.4 [Justified:Medium] "An enum type is treated as one of the integral types by compiler" */
 
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "BswM.h"
#include "BswM_Rule.h"
#include "BswM_ActionList.h"
#include "BswM_Ram.h"


#include "SchM_BswM.h"
#include "CanSM.h"
#include "ComM.h"
#include "Dcm.h"
#include "Det.h"
#include "EcuM.h"
#include "Rte.h"
#include "Rte_Main.h"
#include "WdgM.h"
#include "Crypto_76_HaeModule.h"
#include "Mem_76_Pfls_Fixed_Callouts.h"
#include "Rte_BswM_Partition_Main.h"
#include "BswM.h"

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/


/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
/*******************************************************************************
** Function Name        : Rule_CanBorNotification_FD_CAN_1_COMPLETE           **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_CanBorNotification_FD_CAN_1_COMPLETE       **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_CanBorNotification_FD_CAN_1_COMPLETE(void)
{
  if((BswM_GenericCurrentState[0].RequestedState == CANSM_BSWM_BOR_COMPLETE) &&
      (BswM_GenericCurrentState[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[0].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[0].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_CanBorNotification_FD_CAN_1_COMPLETE();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[0].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_CanBorNotification_FD_CAN_1_START              **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_CanBorNotification_FD_CAN_1_START          **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_CanBorNotification_FD_CAN_1_START(void)
{
  if((BswM_GenericCurrentState[0].RequestedState == CANSM_BSWM_BOR_START) &&
      (BswM_GenericCurrentState[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[1].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[1].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_CanBorNotification_FD_CAN_1_START();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[1].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_CanStateNotification_FD_CAN_1_BUS_OFF          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_CanStateNotification_FD_CAN_1_BUS_OFF      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_CanStateNotification_FD_CAN_1_BUS_OFF(void)
{
  if((BswM_CanSMCurrentState[0].CurrentState == CANSM_BSWM_BUS_OFF) &&
      (BswM_CanSMCurrentState[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[2].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[2].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_CanStateNotification_FD_CAN_1_BUS_OFF();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[2].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_CanStateNotification_FD_CAN_1_CHANGE_BAUDRATE      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_CanStateNotification_FD_CAN_1_CHANGE_BAUDRATE      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_CanStateNotification_FD_CAN_1_CHANGE_BAUDRATE(void)
{
  if((BswM_CanSMCurrentState[0].CurrentState == CANSM_BSWM_CHANGE_BAUDRATE) &&
      (BswM_CanSMCurrentState[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[3].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[3].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_CanStateNotification_FD_CAN_1_CHANGE_BAUDRATE();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[3].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_CanStateNotification_FD_CAN_1_FULL_COM         **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_CanStateNotification_FD_CAN_1_FULL_COM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_CanStateNotification_FD_CAN_1_FULL_COM(void)
{
  if((BswM_CanSMCurrentState[0].CurrentState == CANSM_BSWM_FULL_COMMUNICATION) &&
      (BswM_CanSMCurrentState[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[4].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[4].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_CanStateNotification_FD_CAN_1_FULL_COM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[4].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_CanStateNotification_FD_CAN_1_NO_COM           **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_CanStateNotification_FD_CAN_1_NO_COM       **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_CanStateNotification_FD_CAN_1_NO_COM(void)
{
  if((BswM_CanSMCurrentState[0].CurrentState == CANSM_BSWM_NO_COMMUNICATION) &&
      (BswM_CanSMCurrentState[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[5].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[5].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_CanStateNotification_FD_CAN_1_NO_COM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[5].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_CanStateNotification_FD_CAN_1_SILENT_COM       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_CanStateNotification_FD_CAN_1_SILENT_COM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_CanStateNotification_FD_CAN_1_SILENT_COM(void)
{
  if((BswM_CanSMCurrentState[0].CurrentState == CANSM_BSWM_SILENT_COMMUNICATION) &&
      (BswM_CanSMCurrentState[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[6].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[6].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_CanStateNotification_FD_CAN_1_SILENT_COM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[6].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_ComModeNotification_FD_CAN_1_FULL_COM          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_ComModeNotification_FD_CAN_1_FULL_COM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_ComModeNotification_FD_CAN_1_FULL_COM(void)
{
  if((BswM_ComMCurrentMode[0].CurrentMode == COMM_FULL_COMMUNICATION) &&
      (BswM_ComMCurrentMode[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[7].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[7].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_ComModeNotification_FD_CAN_1_FULL_COM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[7].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_ComModeNotification_FD_CAN_1_NO_COM            **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_ComModeNotification_FD_CAN_1_NO_COM        **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_ComModeNotification_FD_CAN_1_NO_COM(void)
{
  if((BswM_ComMCurrentMode[0].CurrentMode == COMM_NO_COMMUNICATION) &&
      (BswM_ComMCurrentMode[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[8].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[8].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_ComModeNotification_FD_CAN_1_NO_COM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[8].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_ComModeNotification_FD_CAN_1_SILENT_COM        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_ComModeNotification_FD_CAN_1_SILENT_COM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_ComModeNotification_FD_CAN_1_SILENT_COM(void)
{
  if((BswM_ComMCurrentMode[0].CurrentMode == COMM_SILENT_COMMUNICATION) &&
      (BswM_ComMCurrentMode[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[9].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[9].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_ComModeNotification_FD_CAN_1_SILENT_COM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[9].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_ComModeRequest_FD_CAN_1_FULL_COM               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_ComModeRequest_FD_CAN_1_FULL_COM           **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_ComModeRequest_FD_CAN_1_FULL_COM(void)
{
  if((BswM_SwcModeRequest[0].RequestedMode == COMM_MODE_FULL_COM) &&
      (BswM_SwcModeRequest[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[10].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[10].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_ComModeRequest_FD_CAN_1_FULL_COM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[10].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_ComModeRequest_FD_CAN_1_NO_COM                 **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_ComModeRequest_FD_CAN_1_NO_COM             **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_ComModeRequest_FD_CAN_1_NO_COM(void)
{
  if((BswM_SwcModeRequest[0].RequestedMode == COMM_MODE_NO_COM) &&
      (BswM_SwcModeRequest[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[11].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[11].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_ComModeRequest_FD_CAN_1_NO_COM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[11].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_EcuState_BackToRun                             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_EcuState_BackToRUN                         **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_EcuState_BackToRun(void)
{
  if(((BswM_EcuMCurrentState[0].CurrentState == ECUM_STATE_APP_POST_RUN) &&
      (BswM_EcuMCurrentState[0].ModeValueStatus == BSWM_VALID))&&
  ((BswM_EcuMRunRequestStatus[0].CurrentStatus == ECUM_RUNSTATUS_RELEASED) &&
      (BswM_EcuMRunRequestStatus[0].ModeValueStatus == BSWM_VALID))&&
  ((BswM_EcuMRunRequestStatus[1].CurrentStatus == ECUM_RUNSTATUS_REQUESTED) &&
      (BswM_EcuMRunRequestStatus[1].ModeValueStatus == BSWM_VALID)))
  {
    if (BswM_RuleEvaluation[12].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[12].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_EcuState_BackToRUN();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[12].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_EcuState_InitiateShutdown                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_EcuState_InitiateSHUTDOWN                  **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_EcuState_InitiateShutdown(void)
{
  if((((BswM_EcuMCurrentState[0].CurrentState == ECUM_STATE_APP_POST_RUN) &&
      (BswM_EcuMCurrentState[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_EcuMCurrentState[0].CurrentState == ECUM_STATE_APP_RUN) &&
      (BswM_EcuMCurrentState[0].ModeValueStatus == BSWM_VALID)))&&
  (((BswM_GenericCurrentState[1].RequestedState == ECUM_REQUEST_OFF) &&
      (BswM_GenericCurrentState[1].ModeValueStatus == BSWM_VALID))||
      ((BswM_GenericCurrentState[1].RequestedState == ECUM_REQUEST_RESET) &&
      (BswM_GenericCurrentState[1].ModeValueStatus == BSWM_VALID)))&&
  ((BswM_EcuMRunRequestStatus[0].CurrentStatus == ECUM_RUNSTATUS_RELEASED) &&
      (BswM_EcuMRunRequestStatus[0].ModeValueStatus == BSWM_VALID))&&
  ((BswM_EcuMRunRequestStatus[1].CurrentStatus == ECUM_RUNSTATUS_RELEASED) &&
      (BswM_EcuMRunRequestStatus[1].ModeValueStatus == BSWM_VALID)))
  {
    if (BswM_RuleEvaluation[13].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[13].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_EcuState_InitiateSHUTDOWN();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[13].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_EcuState_Off                                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_EcuState_Off                               **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_EcuState_Off(void)
{
  if(((BswM_EcuMCurrentState[0].CurrentState == ECUM_STATE_SHUTDOWN) &&
      (BswM_EcuMCurrentState[0].ModeValueStatus == BSWM_VALID))&&
  ((BswM_GenericCurrentState[1].RequestedState == ECUM_REQUEST_OFF) &&
      (BswM_GenericCurrentState[1].ModeValueStatus == BSWM_VALID)))
  {
    if (BswM_RuleEvaluation[14].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[14].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_EcuState_Off();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[14].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_EcuState_PostRun                               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_EcuState_PostRun                           **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_EcuState_PostRun(void)
{
  if(((BswM_EcuMCurrentState[0].CurrentState == ECUM_STATE_APP_RUN) &&
      (BswM_EcuMCurrentState[0].ModeValueStatus == BSWM_VALID))&&
  ((BswM_EcuMRunRequestStatus[0].CurrentStatus == ECUM_RUNSTATUS_REQUESTED) &&
      (BswM_EcuMRunRequestStatus[0].ModeValueStatus == BSWM_VALID))&&
  ((BswM_EcuMRunRequestStatus[1].CurrentStatus == ECUM_RUNSTATUS_RELEASED) &&
      (BswM_EcuMRunRequestStatus[1].ModeValueStatus == BSWM_VALID)))
  {
    if (BswM_RuleEvaluation[15].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[15].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_EcuState_PostRun();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[15].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_EcuState_Reset                                 **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_EcuState_Reset                             **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_EcuState_Reset(void)
{
  if(((BswM_EcuMCurrentState[0].CurrentState == ECUM_STATE_SHUTDOWN) &&
      (BswM_EcuMCurrentState[0].ModeValueStatus == BSWM_VALID))&&
  ((BswM_GenericCurrentState[1].RequestedState == ECUM_REQUEST_RESET) &&
      (BswM_GenericCurrentState[1].ModeValueStatus == BSWM_VALID)))
  {
    if (BswM_RuleEvaluation[16].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[16].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_EcuState_Reset();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[16].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_EcuState_Run                                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_EcuState_Run                               **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_EcuState_Run(void)
{
  if((((BswM_EcuMCurrentState[0].CurrentState == ECUM_STATE_STARTUP) &&
      (BswM_EcuMCurrentState[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_EcuMCurrentState[0].CurrentState == ECUM_STATE_STARTUP_ONE) &&
      (BswM_EcuMCurrentState[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_EcuMCurrentState[0].CurrentState == ECUM_STATE_WAKEUP_VALIDATION) &&
      (BswM_EcuMCurrentState[0].ModeValueStatus == BSWM_VALID)))&&
  ((BswM_EcuMRunRequestStatus[1].CurrentStatus == ECUM_RUNSTATUS_REQUESTED) &&
      (BswM_EcuMRunRequestStatus[1].ModeValueStatus == BSWM_VALID)))
  {
    if (BswM_RuleEvaluation[17].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[17].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_EcuState_Run();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[17].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_EcuState_Sleep                                 **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_EcuState_Sleep                             **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_EcuState_Sleep(void)
{
  if((((BswM_ComMCurrentMode[0].CurrentMode == COMM_NO_COMMUNICATION) &&
      (BswM_ComMCurrentMode[0].ModeValueStatus == BSWM_VALID)))&&
  ((BswM_EcuMRunRequestStatus[0].CurrentStatus == ECUM_RUNSTATUS_RELEASED) &&
      (BswM_EcuMRunRequestStatus[0].ModeValueStatus == BSWM_VALID))&&
  ((BswM_EcuMRunRequestStatus[1].CurrentStatus == ECUM_RUNSTATUS_RELEASED) &&
      (BswM_EcuMRunRequestStatus[1].ModeValueStatus == BSWM_VALID))&&
  ((BswM_GenericCurrentState[1].RequestedState == ECUM_REQUEST_SLEEP) &&
      (BswM_GenericCurrentState[1].ModeValueStatus == BSWM_VALID)))
  {
    if (BswM_RuleEvaluation[18].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[18].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_EcuState_Sleep();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[18].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_EcuState_StartUpTwo                            **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_EcuState_StartUpTwo                        **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_EcuState_StartUpTwo(void)
{
  if((BswM_EcuMCurrentState[0].CurrentState == ECUM_STATE_STARTUP_TWO) &&
      (BswM_EcuMCurrentState[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[19].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[19].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_EcuState_StartUpTwo();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[19].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_EcuState_WakeUp                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_EcuState_BackToRUN                         **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_EcuState_WakeUp(void)
{
  if((((BswM_EcuMCurrentWakeup[0].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_EcuMCurrentWakeup[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_EcuMCurrentWakeup[1].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_EcuMCurrentWakeup[1].ModeValueStatus == BSWM_VALID))||
      ((BswM_EcuMCurrentWakeup[2].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_EcuMCurrentWakeup[2].ModeValueStatus == BSWM_VALID))||
      ((BswM_EcuMCurrentWakeup[3].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_EcuMCurrentWakeup[3].ModeValueStatus == BSWM_VALID))||
      ((BswM_EcuMCurrentWakeup[4].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_EcuMCurrentWakeup[4].ModeValueStatus == BSWM_VALID))||
      ((BswM_EcuMCurrentWakeup[5].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_EcuMCurrentWakeup[5].ModeValueStatus == BSWM_VALID))||
      ((BswM_EcuMCurrentWakeup[6].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_EcuMCurrentWakeup[6].ModeValueStatus == BSWM_VALID))||
      ((BswM_EcuMCurrentWakeup[7].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_EcuMCurrentWakeup[7].ModeValueStatus == BSWM_VALID)))&&
  ((BswM_EcuMCurrentState[0].CurrentState == ECUM_STATE_WAKEUP_VALIDATION) &&
      (BswM_EcuMCurrentState[0].ModeValueStatus == BSWM_VALID)))
  {
    if (BswM_RuleEvaluation[20].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[20].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_EcuState_BackToRUN();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[20].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_WakeupEventNotification_EXTERNAL_WDG           **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_WakeupEventNotification_EXTERNAL_WDG       **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_WakeupEventNotification_EXTERNAL_WDG(void)
{
  if((BswM_EcuMCurrentWakeup[0].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_EcuMCurrentWakeup[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[21].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[21].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_WakeupEventNotification_EXTERNAL_WDG();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[21].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_WakeupEventNotification_FD_CAN_1_RX            **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_WakeupEventNotification_FD_CAN_1_RX        **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_WakeupEventNotification_FD_CAN_1_RX(void)
{
  if((BswM_EcuMCurrentWakeup[2].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_EcuMCurrentWakeup[2].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[22].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[22].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_WakeupEventNotification_FD_CAN_1_RX();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[22].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_WakeupEventNotification_FD_CAN_1_RX_POLL       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_WakeupEventNotification_FD_CAN_1_RX_POLL      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_WakeupEventNotification_FD_CAN_1_RX_POLL(void)
{
  if((BswM_EcuMCurrentWakeup[1].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_EcuMCurrentWakeup[1].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[23].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[23].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_WakeupEventNotification_FD_CAN_1_RX_POLL();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[23].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_WakeupEventNotification_GPT                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_WakeupEventNotification_GPT                **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_WakeupEventNotification_GPT(void)
{
  if((BswM_EcuMCurrentWakeup[3].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_EcuMCurrentWakeup[3].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[24].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[24].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_WakeupEventNotification_GPT();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[24].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_WakeupEventNotification_INTERNAL_RESET         **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_WakeupEventNotification_INTERNAL_RESET      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_WakeupEventNotification_INTERNAL_RESET(void)
{
  if((BswM_EcuMCurrentWakeup[4].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_EcuMCurrentWakeup[4].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[25].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[25].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_WakeupEventNotification_INTERNAL_RESET();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[25].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_WakeupEventNotification_INTERNAL_WDG           **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_WakeupEventNotification_INTERNAL_WDG       **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_WakeupEventNotification_INTERNAL_WDG(void)
{
  if((BswM_EcuMCurrentWakeup[5].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_EcuMCurrentWakeup[5].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[26].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[26].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_WakeupEventNotification_INTERNAL_WDG();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[26].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_WakeupEventNotification_POWER                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_WakeupEventNotification_POWER              **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_WakeupEventNotification_POWER(void)
{
  if((BswM_EcuMCurrentWakeup[6].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_EcuMCurrentWakeup[6].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[27].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[27].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_WakeupEventNotification_POWER();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[27].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_WakeupEventNotification_RESET                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_WakeupEventNotification_RESET              **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_WakeupEventNotification_RESET(void)
{
  if((BswM_EcuMCurrentWakeup[7].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_EcuMCurrentWakeup[7].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[28].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[28].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_WakeupEventNotification_RESET();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[28].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NM      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NM(void)
{
  if((BswM_BswModeNotification[0].CurrentMode == RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_ENABLE_TX_NM) &&
      (BswM_BswModeNotification[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[29].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[29].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[29].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM(void)
{
  if((BswM_BswModeNotification[0].CurrentMode == RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_ENABLE_TX_NORM) &&
      (BswM_BswModeNotification[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[30].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[30].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[30].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM_NM      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM_NM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM_NM(void)
{
  if((BswM_BswModeNotification[0].CurrentMode == RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_ENABLE_TX_NORM_NM) &&
      (BswM_BswModeNotification[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[31].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[31].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM_NM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[31].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NM      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NM(void)
{
  if((BswM_BswModeNotification[0].CurrentMode == RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_TX_NM) &&
      (BswM_BswModeNotification[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[32].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[32].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[32].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORMAL      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORMAL      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORMAL(void)
{
  if((BswM_BswModeNotification[0].CurrentMode == RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_TX_NORMAL) &&
      (BswM_BswModeNotification[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[33].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[33].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORMAL();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[33].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORM_NM      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORM_NM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORM_NM(void)
{
  if((BswM_BswModeNotification[0].CurrentMode == RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_TX_NORM_NM) &&
      (BswM_BswModeNotification[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[34].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[34].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORM_NM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[34].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NM      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NM(void)
{
  if((BswM_BswModeNotification[0].CurrentMode == RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_DISABLE_TX_NM) &&
      (BswM_BswModeNotification[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[35].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[35].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[35].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM(void)
{
  if((BswM_BswModeNotification[0].CurrentMode == RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_DISABLE_TX_NORM) &&
      (BswM_BswModeNotification[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[36].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[36].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[36].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM_NM      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM_NM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM_NM(void)
{
  if((BswM_BswModeNotification[0].CurrentMode == RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_DISABLE_TX_NORM_NM) &&
      (BswM_BswModeNotification[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[37].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[37].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM_NM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[37].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NM      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NM(void)
{
  if((BswM_BswModeNotification[0].CurrentMode == RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_TX_NM) &&
      (BswM_BswModeNotification[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[38].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[38].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[38].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM(void)
{
  if((BswM_BswModeNotification[0].CurrentMode == RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_TX_NORM) &&
      (BswM_BswModeNotification[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[39].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[39].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[39].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM_NM      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM_NM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM_NM(void)
{
  if((BswM_BswModeNotification[0].CurrentMode == RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_TX_NORM_NM) &&
      (BswM_BswModeNotification[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[40].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[40].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM_NM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[40].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_modeNotificationPort_DcmControlDTCSetting_DCM_DISABLEDTCSETTING      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_modeNotificationPort_DcmControlDTCSetting_DCM_DISABLEDTCSETTING      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_modeNotificationPort_DcmControlDTCSetting_DCM_DISABLEDTCSETTING(void)
{
  if((BswM_BswModeNotification[1].CurrentMode == RTE_MODE_DcmControlDTCSetting_DCM_DISABLEDTCSETTING) &&
      (BswM_BswModeNotification[1].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[41].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[41].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_modeNotificationPort_DcmControlDTCSetting_DCM_DISABLEDTCSETTING();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[41].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_modeNotificationPort_DcmControlDTCSetting_DCM_ENABLEDTCSETTING      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_modeNotificationPort_DcmControlDTCSetting_DCM_ENABLEDTCSETTING      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_modeNotificationPort_DcmControlDTCSetting_DCM_ENABLEDTCSETTING(void)
{
  if((BswM_BswModeNotification[1].CurrentMode == RTE_MODE_DcmControlDTCSetting_DCM_ENABLEDTCSETTING) &&
      (BswM_BswModeNotification[1].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[42].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[42].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_modeNotificationPort_DcmControlDTCSetting_DCM_ENABLEDTCSETTING();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[42].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_modeNotificationPort_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_modeNotificationPort_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_modeNotificationPort_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION(void)
{
  if((BswM_BswModeNotification[2].CurrentMode == RTE_MODE_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION) &&
      (BswM_BswModeNotification[2].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[43].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[43].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_modeNotificationPort_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[43].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_modeNotificationPort_DcmDiagnosticSessionControl_DCM_EXTENDED_DIAGNOSTIC_SESSION      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_modeNotificationPort_DcmDiagnosticSessionControl_DCM_EXTENDED_DIAGNOSTIC_SESSION      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_modeNotificationPort_DcmDiagnosticSessionControl_DCM_EXTENDED_DIAGNOSTIC_SESSION(void)
{
  if((BswM_BswModeNotification[2].CurrentMode == RTE_MODE_DcmDiagnosticSessionControl_DCM_EXTENDED_DIAGNOSTIC_SESSION) &&
      (BswM_BswModeNotification[2].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[44].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[44].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_modeNotificationPort_DcmDiagnosticSessionControl_DCM_EXTENDED_DIAGNOSTIC_SESSION();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[44].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_modeNotificationPort_DcmDiagnosticSessionControl_DCM_PROGRAMMING_SESSION      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_modeNotificationPort_DcmDiagnosticSessionControl_DCM_PROGRAMMING_SESSION      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_modeNotificationPort_DcmDiagnosticSessionControl_DCM_PROGRAMMING_SESSION(void)
{
  if((BswM_BswModeNotification[2].CurrentMode == RTE_MODE_DcmDiagnosticSessionControl_DCM_PROGRAMMING_SESSION) &&
      (BswM_BswModeNotification[2].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[45].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[45].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_modeNotificationPort_DcmDiagnosticSessionControl_DCM_PROGRAMMING_SESSION();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[45].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_modeNotificationPort_DcmEcuReset_DCM_EXECUTE      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_modeNotificationPort_DcmEcuReset_DCM_EXECUTE      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_modeNotificationPort_DcmEcuReset_DCM_EXECUTE(void)
{
  if((BswM_BswModeNotification[3].CurrentMode == RTE_MODE_DcmEcuReset_DCM_EXECUTE) &&
      (BswM_BswModeNotification[3].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[46].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[46].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_modeNotificationPort_DcmEcuReset_DCM_EXECUTE();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[46].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_modeNotificationPort_DcmEcuReset_DCM_HARD      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_modeNotificationPort_DcmEcuReset_DCM_HARD      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_modeNotificationPort_DcmEcuReset_DCM_HARD(void)
{
  if((BswM_BswModeNotification[3].CurrentMode == RTE_MODE_DcmEcuReset_DCM_HARD) &&
      (BswM_BswModeNotification[3].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[47].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[47].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_modeNotificationPort_DcmEcuReset_DCM_HARD();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[47].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_modeNotificationPort_DcmEcuReset_DCM_JUMPTOBOOTLOADER      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_modeNotificationPort_DcmEcuReset_DCM_JUMPTOBOOTLOADER      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_modeNotificationPort_DcmEcuReset_DCM_JUMPTOBOOTLOADER(void)
{
  if((BswM_BswModeNotification[3].CurrentMode == RTE_MODE_DcmEcuReset_DCM_JUMPTOBOOTLOADER) &&
      (BswM_BswModeNotification[3].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[48].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[48].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_modeNotificationPort_DcmEcuReset_DCM_JUMPTOBOOTLOADER();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[48].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_modeNotificationPort_DcmEcuReset_DCM_JUMPTOSYSSUPPLIERBOOTLOADER      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_modeNotificationPort_DcmEcuReset_DCM_JUMPTOSYSSUPPLIERBOOTLOADER      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_modeNotificationPort_DcmEcuReset_DCM_JUMPTOSYSSUPPLIERBOOTLOADER(void)
{
  if((BswM_BswModeNotification[3].CurrentMode == RTE_MODE_DcmEcuReset_DCM_JUMPTOSYSSUPPLIERBOOTLOADER) &&
      (BswM_BswModeNotification[3].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[49].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[49].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_modeNotificationPort_DcmEcuReset_DCM_JUMPTOSYSSUPPLIERBOOTLOADER();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[49].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_modeNotificationPort_DcmEcuReset_DCM_KEYONOFF      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_modeNotificationPort_DcmEcuReset_DCM_KEYONOFF      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_modeNotificationPort_DcmEcuReset_DCM_KEYONOFF(void)
{
  if((BswM_BswModeNotification[3].CurrentMode == RTE_MODE_DcmEcuReset_DCM_KEYONOFF) &&
      (BswM_BswModeNotification[3].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[50].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[50].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_modeNotificationPort_DcmEcuReset_DCM_KEYONOFF();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[50].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_modeNotificationPort_DcmEcuReset_DCM_NONE      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_modeNotificationPort_DcmEcuReset_DCM_NONE      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_modeNotificationPort_DcmEcuReset_DCM_NONE(void)
{
  if((BswM_BswModeNotification[3].CurrentMode == RTE_MODE_DcmEcuReset_DCM_NONE) &&
      (BswM_BswModeNotification[3].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[51].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[51].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_modeNotificationPort_DcmEcuReset_DCM_NONE();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[51].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : Rule_modeNotificationPort_DcmEcuReset_DCM_SOFT      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Rule function shall invoke True action list or **
**                        False action list.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          TrueAL_modeNotificationPort_DcmEcuReset_DCM_SOFT      **
*******************************************************************************/
FUNC(void, BSWM_CODE) Rule_modeNotificationPort_DcmEcuReset_DCM_SOFT(void)
{
  if((BswM_BswModeNotification[3].CurrentMode == RTE_MODE_DcmEcuReset_DCM_SOFT) &&
      (BswM_BswModeNotification[3].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_RuleEvaluation[52].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_RuleEvaluation[52].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      TrueAL_modeNotificationPort_DcmEcuReset_DCM_SOFT();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_RuleEvaluation[52].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"




#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
/*******************************************************************************
** Function Name        : BswM_Immediate_DcmCommunicationControl_FD_CAN_1      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This runnable shall invoke the rules corresponding  **
**                        to the mode request from application.               **     
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_Immediate_DcmCommunicationControl_FD_CAN_1(void)
{
  #if (STD_ON == BSWM_DEV_ERROR_DETECT)  
  /* Is module not initialized */
  if (BswM_InitStatus != BSWM_INITIALIZED)
  {
    /* Report to DET */
    (void)Det_ReportError(BSWM_MODULE_ID, BSWM_ZERO,
            BSWM_BSW_MODENOTIFICATION_SID, BSWM_E_UNINIT);
  }
  else
  #endif
  {
    /* Declare Local Variables */
    Rte_ModeType_DcmCommunicationControl prevMode;
    Rte_ModeType_DcmCommunicationControl nextMode;
    Rte_ModeType_DcmCommunicationControl curMode;
                  
    /* Initialize Local Variables */
    prevMode = (Rte_ModeType_DcmCommunicationControl)BSWM_ZERO;
    nextMode = (Rte_ModeType_DcmCommunicationControl)BSWM_ZERO;
    
    /* Load to Local Variables */
    curMode = SchM_Mode_BswM_modeNotificationPort_DcmCommunicationControl_FD_CAN_1(&prevMode, &nextMode);
    
    /* Save to Global Variables */
    SchM_Enter_BswM_DATA_PROTECTION();
    if (curMode == RTE_TRANSITION_DcmCommunicationControl)
    {
      BswM_BswModeNotification[0].CurrentMode = (BswM_ModeDeclarationType)nextMode; 
    }
    else
    {
      BswM_BswModeNotification[0].CurrentMode = (BswM_ModeDeclarationType)curMode;
    }
    BswM_BswModeNotification[0].ModeValueStatus = BSWM_VALID;
    SchM_Exit_BswM_DATA_PROTECTION();
    
    /* Invoke Rule Functions */
    Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NM();
    Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM();
    Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM_NM();
    Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NM();
    Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORMAL();
    Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORM_NM();
    Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NM();
    Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM();
    Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM_NM();
    Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NM();
    Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM();
    Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM_NM();
  }
}

#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
/*******************************************************************************
** Function Name        : BswM_Immediate_DcmControlDTCSetting                 **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This runnable shall invoke the rules corresponding  **
**                        to the mode request from application.               **     
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_Immediate_DcmControlDTCSetting(void)
{
  #if (STD_ON == BSWM_DEV_ERROR_DETECT)  
  /* Is module not initialized */
  if (BswM_InitStatus != BSWM_INITIALIZED)
  {
    /* Report to DET */
    (void)Det_ReportError(BSWM_MODULE_ID, BSWM_ZERO,
            BSWM_BSW_MODENOTIFICATION_SID, BSWM_E_UNINIT);
  }
  else
  #endif
  {
    /* Declare Local Variables */
    Rte_ModeType_DcmControlDTCSetting prevMode;
    Rte_ModeType_DcmControlDTCSetting nextMode;
    Rte_ModeType_DcmControlDTCSetting curMode;
                  
    /* Initialize Local Variables */
    prevMode = (Rte_ModeType_DcmControlDTCSetting)BSWM_ZERO;
    nextMode = (Rte_ModeType_DcmControlDTCSetting)BSWM_ZERO;
    
    /* Load to Local Variables */
    curMode = SchM_Mode_BswM_modeNotificationPort_DcmControlDTCSetting(&prevMode, &nextMode);
    
    /* Save to Global Variables */
    SchM_Enter_BswM_DATA_PROTECTION();
    if (curMode == RTE_TRANSITION_DcmControlDTCSetting)
    {
      BswM_BswModeNotification[1].CurrentMode = (BswM_ModeDeclarationType)nextMode; 
    }
    else
    {
      BswM_BswModeNotification[1].CurrentMode = (BswM_ModeDeclarationType)curMode;
    }
    BswM_BswModeNotification[1].ModeValueStatus = BSWM_VALID;
    SchM_Exit_BswM_DATA_PROTECTION();
    
    /* Invoke Rule Functions */
    Rule_modeNotificationPort_DcmControlDTCSetting_DCM_DISABLEDTCSETTING();
    Rule_modeNotificationPort_DcmControlDTCSetting_DCM_ENABLEDTCSETTING();
  }
}

#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
/*******************************************************************************
** Function Name        : BswM_Immediate_DcmDiagnosticSessionControl          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This runnable shall invoke the rules corresponding  **
**                        to the mode request from application.               **     
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_Immediate_DcmDiagnosticSessionControl(void)
{
  #if (STD_ON == BSWM_DEV_ERROR_DETECT)  
  /* Is module not initialized */
  if (BswM_InitStatus != BSWM_INITIALIZED)
  {
    /* Report to DET */
    (void)Det_ReportError(BSWM_MODULE_ID, BSWM_ZERO,
            BSWM_BSW_MODENOTIFICATION_SID, BSWM_E_UNINIT);
  }
  else
  #endif
  {
    /* Declare Local Variables */
    Rte_ModeType_DcmDiagnosticSessionControl prevMode;
    Rte_ModeType_DcmDiagnosticSessionControl nextMode;
    Rte_ModeType_DcmDiagnosticSessionControl curMode;
                  
    /* Initialize Local Variables */
    prevMode = (Rte_ModeType_DcmDiagnosticSessionControl)BSWM_ZERO;
    nextMode = (Rte_ModeType_DcmDiagnosticSessionControl)BSWM_ZERO;
    
    /* Load to Local Variables */
    curMode = SchM_Mode_BswM_modeNotificationPort_DcmDiagnosticSessionControl(&prevMode, &nextMode);
    
    /* Save to Global Variables */
    SchM_Enter_BswM_DATA_PROTECTION();
    if (curMode == RTE_TRANSITION_DcmDiagnosticSessionControl)
    {
      BswM_BswModeNotification[2].CurrentMode = (BswM_ModeDeclarationType)nextMode; 
    }
    else
    {
      BswM_BswModeNotification[2].CurrentMode = (BswM_ModeDeclarationType)curMode;
    }
    BswM_BswModeNotification[2].ModeValueStatus = BSWM_VALID;
    SchM_Exit_BswM_DATA_PROTECTION();
    
    /* Invoke Rule Functions */
    Rule_modeNotificationPort_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION();
    Rule_modeNotificationPort_DcmDiagnosticSessionControl_DCM_EXTENDED_DIAGNOSTIC_SESSION();
    Rule_modeNotificationPort_DcmDiagnosticSessionControl_DCM_PROGRAMMING_SESSION();
  }
}

#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
/*******************************************************************************
** Function Name        : BswM_Immediate_DcmEcuReset                          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This runnable shall invoke the rules corresponding  **
**                        to the mode request from application.               **     
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_Immediate_DcmEcuReset(void)
{
  #if (STD_ON == BSWM_DEV_ERROR_DETECT)  
  /* Is module not initialized */
  if (BswM_InitStatus != BSWM_INITIALIZED)
  {
    /* Report to DET */
    (void)Det_ReportError(BSWM_MODULE_ID, BSWM_ZERO,
            BSWM_BSW_MODENOTIFICATION_SID, BSWM_E_UNINIT);
  }
  else
  #endif
  {
    /* Declare Local Variables */
    Rte_ModeType_DcmEcuReset prevMode;
    Rte_ModeType_DcmEcuReset nextMode;
    Rte_ModeType_DcmEcuReset curMode;
                  
    /* Initialize Local Variables */
    prevMode = (Rte_ModeType_DcmEcuReset)BSWM_ZERO;
    nextMode = (Rte_ModeType_DcmEcuReset)BSWM_ZERO;
    
    /* Load to Local Variables */
    curMode = SchM_Mode_BswM_modeNotificationPort_DcmEcuReset(&prevMode, &nextMode);
    
    /* Save to Global Variables */
    SchM_Enter_BswM_DATA_PROTECTION();
    if (curMode == RTE_TRANSITION_DcmEcuReset)
    {
      BswM_BswModeNotification[3].CurrentMode = (BswM_ModeDeclarationType)nextMode; 
    }
    else
    {
      BswM_BswModeNotification[3].CurrentMode = (BswM_ModeDeclarationType)curMode;
    }
    BswM_BswModeNotification[3].ModeValueStatus = BSWM_VALID;
    SchM_Exit_BswM_DATA_PROTECTION();
    
    /* Invoke Rule Functions */
    Rule_modeNotificationPort_DcmEcuReset_DCM_EXECUTE();
    Rule_modeNotificationPort_DcmEcuReset_DCM_HARD();
    Rule_modeNotificationPort_DcmEcuReset_DCM_JUMPTOBOOTLOADER();
    Rule_modeNotificationPort_DcmEcuReset_DCM_JUMPTOSYSSUPPLIERBOOTLOADER();
    Rule_modeNotificationPort_DcmEcuReset_DCM_KEYONOFF();
    Rule_modeNotificationPort_DcmEcuReset_DCM_NONE();
    Rule_modeNotificationPort_DcmEcuReset_DCM_SOFT();
  }
}

#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CODE
#include "BswM_MemMap.h"
/*******************************************************************************
** Function Name        : BswM_Immediate_ComMMode_FD_CAN_1                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This runnable shall invoke the rules corresponding  **
**                        to the mode request from application.               **     
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_Immediate_ComMMode_FD_CAN_1(void)
{
  /* Declare Local Variables */
  uint8 requestedMode;
                
  /* Initialize Local Variables */
  requestedMode = (uint8)BSWM_ZERO;
  
  /* Load to Local Variables */
  (void)Rte_Read_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1(&requestedMode);
  
  /* Save to Global Variables */
  SchM_Enter_BswM_DATA_PROTECTION();
  BswM_SwcModeRequest[0].RequestedMode = (BswM_ModeDeclarationType)requestedMode;
  BswM_SwcModeRequest[0].ModeValueStatus = BSWM_VALID;
  SchM_Exit_BswM_DATA_PROTECTION();
  
  /* Invoke Rule Functions */
  Rule_ComModeRequest_FD_CAN_1_FULL_COM();
  Rule_ComModeRequest_FD_CAN_1_NO_COM();
}


#define BSWM_STOP_SEC_CODE
#include "BswM_MemMap.h"




/*******************************************************************************
**                PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-end MISRA-C3:10.4 [Justified:Medium] "An enum type is treated as one of the integral types by compiler" */
/* polyspace-end MISRA-C3:D4.4 [Justified:Medium] "Comment for explain aspects of the code" */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
