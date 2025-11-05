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
*                  Configuration\Ecu\Ecud_NvM.arxml             
*                  Configuration\Ecu\Ecud_Os.arxml              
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
*                  Static_Code\Modules\NvM_R44\generator\NvM_ECU_Configuration_PDF.arxml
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
#include "CanCM.h"
#include "CanSM.h"
#include "Com.h"
#include "ComM.h"
#include "DataLog.h"
#include "Dcm.h"
#include "Det.h"
#include "EcuM.h"
#include "Mem_Integration.h"
#include "Nm.h"
#include "NvM.h"
#include "Rte.h"
#include "Rte_Main.h"
#include "WdgM.h"
#include "App_HSM_Hae.h"
#include "Crypto_76_HaeModule.h"
#include "Nml.h"
#include "Rte_BswM_Partition_Main.h"
#include "BswM.h"

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/


/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#define BSWM_ECUCPARTITION_MAIN_START_SEC_CODE
#include "BswM_MemMap.h"
/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_CanBorNotification_FD_CAN_1_COMPLETE      **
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
**                          ECUCPARTITION_MAIN_TrueAL_CanBorNotification_FD_CAN_1_COMPLETE      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_CanBorNotification_FD_CAN_1_COMPLETE(void)
{
  if((BswM_ECUCPARTITION_MAIN_GenericCurrentState[3].RequestedState == CANSM_BSWM_BOR_COMPLETE) &&
      (BswM_ECUCPARTITION_MAIN_GenericCurrentState[3].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[0].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[0].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_CanBorNotification_FD_CAN_1_COMPLETE();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[0].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_CanBorNotification_FD_CAN_1_START      **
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
**                          ECUCPARTITION_MAIN_TrueAL_CanBorNotification_FD_CAN_1_START      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_CanBorNotification_FD_CAN_1_START(void)
{
  if((BswM_ECUCPARTITION_MAIN_GenericCurrentState[3].RequestedState == CANSM_BSWM_BOR_START) &&
      (BswM_ECUCPARTITION_MAIN_GenericCurrentState[3].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[1].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[1].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_CanBorNotification_FD_CAN_1_START();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[1].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_CanStateNotification_FD_CAN_1_BUS_OFF      **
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
**                          ECUCPARTITION_MAIN_TrueAL_CanStateNotification_FD_CAN_1_BUS_OFF      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_CanStateNotification_FD_CAN_1_BUS_OFF(void)
{
  if((BswM_ECUCPARTITION_MAIN_CanSMCurrentState[0].CurrentState == CANSM_BSWM_BUS_OFF) &&
      (BswM_ECUCPARTITION_MAIN_CanSMCurrentState[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[2].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[2].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_CanStateNotification_FD_CAN_1_BUS_OFF();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[2].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_CanStateNotification_FD_CAN_1_CHANGE_BAUDRATE      **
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
**                          ECUCPARTITION_MAIN_TrueAL_CanStateNotification_FD_CAN_1_CHANGE_BAUDRATE      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_CanStateNotification_FD_CAN_1_CHANGE_BAUDRATE(void)
{
  if((BswM_ECUCPARTITION_MAIN_CanSMCurrentState[0].CurrentState == CANSM_BSWM_CHANGE_BAUDRATE) &&
      (BswM_ECUCPARTITION_MAIN_CanSMCurrentState[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[3].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[3].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_CanStateNotification_FD_CAN_1_CHANGE_BAUDRATE();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[3].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_CanStateNotification_FD_CAN_1_FULL_COM      **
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
**                          ECUCPARTITION_MAIN_TrueAL_CanStateNotification_FD_CAN_1_FULL_COM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_CanStateNotification_FD_CAN_1_FULL_COM(void)
{
  if((BswM_ECUCPARTITION_MAIN_CanSMCurrentState[0].CurrentState == CANSM_BSWM_FULL_COMMUNICATION) &&
      (BswM_ECUCPARTITION_MAIN_CanSMCurrentState[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[4].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[4].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_CanStateNotification_FD_CAN_1_FULL_COM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[4].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_CanStateNotification_FD_CAN_1_NO_COM      **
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
**                          ECUCPARTITION_MAIN_TrueAL_CanStateNotification_FD_CAN_1_NO_COM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_CanStateNotification_FD_CAN_1_NO_COM(void)
{
  if((BswM_ECUCPARTITION_MAIN_CanSMCurrentState[0].CurrentState == CANSM_BSWM_NO_COMMUNICATION) &&
      (BswM_ECUCPARTITION_MAIN_CanSMCurrentState[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[5].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[5].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_CanStateNotification_FD_CAN_1_NO_COM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[5].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_CanStateNotification_FD_CAN_1_SILENT_COM      **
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
**                          ECUCPARTITION_MAIN_TrueAL_CanStateNotification_FD_CAN_1_SILENT_COM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_CanStateNotification_FD_CAN_1_SILENT_COM(void)
{
  if((BswM_ECUCPARTITION_MAIN_CanSMCurrentState[0].CurrentState == CANSM_BSWM_SILENT_COMMUNICATION) &&
      (BswM_ECUCPARTITION_MAIN_CanSMCurrentState[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[6].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[6].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_CanStateNotification_FD_CAN_1_SILENT_COM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[6].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_DISABLE_NM      **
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
**                          ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_DISABLE_NM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_DISABLE_NM(void)
{
  if(((BswM_ECUCPARTITION_MAIN_GenericCurrentState[2].RequestedState == CANCM_VOL_MODE_CRITICAL) &&
      (BswM_ECUCPARTITION_MAIN_GenericCurrentState[2].ModeValueStatus == BSWM_VALID)))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[7].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[7].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_DISABLE_NM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[7].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_DISABLE_NM_TimerisNotStopped      **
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
**                          ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_DISABLE_NM_TimerisNotStopped      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_DISABLE_NM_TimerisNotStopped(void)
{
  if(((BswM_ECUCPARTITION_MAIN_GenericCurrentState[2].RequestedState == CANCM_VOL_MODE_CRITICAL) &&
      (BswM_ECUCPARTITION_MAIN_GenericCurrentState[2].ModeValueStatus == BSWM_VALID))||
  ((BswM_ECUCPARTITION_MAIN_CanSMCurrentState[0].CurrentState == CANSM_BSWM_BUS_OFF) &&
      (BswM_ECUCPARTITION_MAIN_CanSMCurrentState[0].ModeValueStatus == BSWM_VALID))||
  (((BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].RequestedMode == DCM_DISABLE_RX_TX_NM) &&
      (BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].RequestedMode == DCM_DISABLE_RX_TX_NORM_NM) &&
      (BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].RequestedMode == DCM_ENABLE_RX_DISABLE_TX_NM) &&
      (BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].RequestedMode == DCM_ENABLE_RX_DISABLE_TX_NORM_NM) &&
      (BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].ModeValueStatus == BSWM_VALID))))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[8].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[8].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_DISABLE_NM_TimerisNotStopped();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[8].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_ENABLE_NM      **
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
**                          ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_ENABLE_NM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_ENABLE_NM(void)
{
  if((((BswM_ECUCPARTITION_MAIN_GenericCurrentState[2].RequestedState == CANCM_VOL_MODE_ABNORMAL) &&
      (BswM_ECUCPARTITION_MAIN_GenericCurrentState[2].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_GenericCurrentState[2].RequestedState == CANCM_VOL_MODE_NORMAL) &&
      (BswM_ECUCPARTITION_MAIN_GenericCurrentState[2].ModeValueStatus == BSWM_VALID))))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[9].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[9].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_ENABLE_NM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[9].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_ENABLE_NM_TimerisNotStarted      **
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
**                          ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_ENABLE_NM_TimerisNotStarted      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_ENABLE_NM_TimerisNotStarted(void)
{
  if((((BswM_ECUCPARTITION_MAIN_GenericCurrentState[2].RequestedState == CANCM_VOL_MODE_ABNORMAL) &&
      (BswM_ECUCPARTITION_MAIN_GenericCurrentState[2].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_GenericCurrentState[2].RequestedState == CANCM_VOL_MODE_NORMAL) &&
      (BswM_ECUCPARTITION_MAIN_GenericCurrentState[2].ModeValueStatus == BSWM_VALID)))&&
  ((BswM_ECUCPARTITION_MAIN_CanSMCurrentState[0].CurrentState != CANSM_BSWM_BUS_OFF) &&
      (BswM_ECUCPARTITION_MAIN_CanSMCurrentState[0].ModeValueStatus == BSWM_VALID))&&
  (((BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].RequestedMode == DCM_DISABLE_RX_ENABLE_TX_NM) &&
      (BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].RequestedMode == DCM_DISABLE_RX_ENABLE_TX_NORM_NM) &&
      (BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].RequestedMode == DCM_ENABLE_RX_TX_NM) &&
      (BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].RequestedMode == DCM_ENABLE_RX_TX_NORM_NM) &&
      (BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].ModeValueStatus == BSWM_VALID))))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[10].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[10].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_ENABLE_NM_TimerisNotStarted();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[10].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_PNC32_DISABLE_DM      **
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
**                          ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_DISABLE_DM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_PNC32_DISABLE_DM(void)
{
  if(((BswM_ECUCPARTITION_MAIN_GenericCurrentState[0].RequestedState == CANCM_COMM_STAT_RX_ENABLED_DM_DISABLED) &&
      (BswM_ECUCPARTITION_MAIN_GenericCurrentState[0].ModeValueStatus == BSWM_VALID))||
  ((BswM_ECUCPARTITION_MAIN_ComMCurrentMode[0].CurrentMode != COMM_FULL_COMMUNICATION) &&
      (BswM_ECUCPARTITION_MAIN_ComMCurrentMode[0].ModeValueStatus == BSWM_VALID))||
  (((BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[0].CurrentMode != COMM_PNC_READY_SLEEP) &&
      (BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[0].ModeValueStatus == BSWM_VALID))&&
      ((BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[0].CurrentMode != COMM_PNC_REQUESTED) &&
      (BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[0].ModeValueStatus == BSWM_VALID))))
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[11].RulePreviousResult = BSWM_TRUE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
    ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_DISABLE_DM();
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[11].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_PNC32_DISABLE_RX      **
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
**                          ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_DISABLE_RX      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_PNC32_DISABLE_RX(void)
{
  if(((BswM_ECUCPARTITION_MAIN_GenericCurrentState[0].RequestedState == CANCM_COMM_STAT_RX_DISABLED) &&
      (BswM_ECUCPARTITION_MAIN_GenericCurrentState[0].ModeValueStatus == BSWM_VALID))||
  ((BswM_ECUCPARTITION_MAIN_ComMCurrentMode[0].CurrentMode == COMM_NO_COMMUNICATION) &&
      (BswM_ECUCPARTITION_MAIN_ComMCurrentMode[0].ModeValueStatus == BSWM_VALID))||
  (((BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].RequestedMode == DCM_DISABLE_RX_ENABLE_TX_NORM) &&
      (BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].RequestedMode == DCM_DISABLE_RX_ENABLE_TX_NORM_NM) &&
      (BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].RequestedMode == DCM_DISABLE_RX_TX_NORMAL) &&
      (BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].RequestedMode == DCM_DISABLE_RX_TX_NORM_NM) &&
      (BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].ModeValueStatus == BSWM_VALID)))||
  ((BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[0].CurrentMode == COMM_PNC_NO_COMMUNICATION) &&
      (BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[0].ModeValueStatus == BSWM_VALID)))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[12].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[12].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_DISABLE_RX();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[12].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_PNC32_DISABLE_TX      **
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
**                          ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_DISABLE_TX      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_PNC32_DISABLE_TX(void)
{
  if(((BswM_ECUCPARTITION_MAIN_GenericCurrentState[1].RequestedState == CANCM_COMM_STAT_TX_DISABLED) &&
      (BswM_ECUCPARTITION_MAIN_GenericCurrentState[1].ModeValueStatus == BSWM_VALID))||
  (((BswM_ECUCPARTITION_MAIN_ComMCurrentMode[0].CurrentMode == COMM_NO_COMMUNICATION) &&
      (BswM_ECUCPARTITION_MAIN_ComMCurrentMode[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_ComMCurrentMode[0].CurrentMode == COMM_SILENT_COMMUNICATION) &&
      (BswM_ECUCPARTITION_MAIN_ComMCurrentMode[0].ModeValueStatus == BSWM_VALID)))||
  (((BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].RequestedMode == DCM_DISABLE_RX_TX_NORMAL) &&
      (BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].RequestedMode == DCM_DISABLE_RX_TX_NORM_NM) &&
      (BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].RequestedMode == DCM_ENABLE_RX_DISABLE_TX_NORM) &&
      (BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].RequestedMode == DCM_ENABLE_RX_DISABLE_TX_NORM_NM) &&
      (BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].ModeValueStatus == BSWM_VALID)))||
  ((BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[0].CurrentMode == COMM_PNC_NO_COMMUNICATION) &&
      (BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[0].ModeValueStatus == BSWM_VALID)))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[13].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[13].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_DISABLE_TX();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[13].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_PNC32_ENABLE_DM      **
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
**                          ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_ENABLE_DM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_PNC32_ENABLE_DM(void)
{
  if(((BswM_ECUCPARTITION_MAIN_GenericCurrentState[0].RequestedState == CANCM_COMM_STAT_RX_ENABLED_DM_ENABLED) &&
      (BswM_ECUCPARTITION_MAIN_GenericCurrentState[0].ModeValueStatus == BSWM_VALID))&&
  ((BswM_ECUCPARTITION_MAIN_ComMCurrentMode[0].CurrentMode == COMM_FULL_COMMUNICATION) &&
      (BswM_ECUCPARTITION_MAIN_ComMCurrentMode[0].ModeValueStatus == BSWM_VALID))&&
  (((BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[0].CurrentMode == COMM_PNC_READY_SLEEP) &&
      (BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[0].CurrentMode == COMM_PNC_REQUESTED) &&
      (BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[0].ModeValueStatus == BSWM_VALID))))
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[14].RulePreviousResult = BSWM_TRUE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
    ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_ENABLE_DM();
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[14].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_PNC32_ENABLE_RX      **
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
**                          ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_ENABLE_RX      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_PNC32_ENABLE_RX(void)
{
  if((((BswM_ECUCPARTITION_MAIN_GenericCurrentState[0].RequestedState == CANCM_COMM_STAT_RX_ENABLED_DM_DISABLED) &&
      (BswM_ECUCPARTITION_MAIN_GenericCurrentState[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_GenericCurrentState[0].RequestedState == CANCM_COMM_STAT_RX_ENABLED_DM_ENABLED) &&
      (BswM_ECUCPARTITION_MAIN_GenericCurrentState[0].ModeValueStatus == BSWM_VALID)))&&
  (((BswM_ECUCPARTITION_MAIN_ComMCurrentMode[0].CurrentMode == COMM_FULL_COMMUNICATION) &&
      (BswM_ECUCPARTITION_MAIN_ComMCurrentMode[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_ComMCurrentMode[0].CurrentMode == COMM_SILENT_COMMUNICATION) &&
      (BswM_ECUCPARTITION_MAIN_ComMCurrentMode[0].ModeValueStatus == BSWM_VALID)))&&
  (((BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].RequestedMode == DCM_ENABLE_RX_DISABLE_TX_NORM) &&
      (BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].RequestedMode == DCM_ENABLE_RX_DISABLE_TX_NORM_NM) &&
      (BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].RequestedMode == DCM_ENABLE_RX_TX_NORM) &&
      (BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].RequestedMode == DCM_ENABLE_RX_TX_NORM_NM) &&
      (BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].ModeValueStatus == BSWM_VALID)))&&
  (((BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[0].CurrentMode == COMM_PNC_READY_SLEEP) &&
      (BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[0].CurrentMode == COMM_PNC_REQUESTED) &&
      (BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[0].ModeValueStatus == BSWM_VALID))))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[15].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[15].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_ENABLE_RX();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[15].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_PNC32_ENABLE_TX      **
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
**                          ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_ENABLE_TX      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_PNC32_ENABLE_TX(void)
{
  if(((BswM_ECUCPARTITION_MAIN_GenericCurrentState[1].RequestedState == CANCM_COMM_STAT_TX_ENABLED) &&
      (BswM_ECUCPARTITION_MAIN_GenericCurrentState[1].ModeValueStatus == BSWM_VALID))&&
  ((BswM_ECUCPARTITION_MAIN_ComMCurrentMode[0].CurrentMode == COMM_FULL_COMMUNICATION) &&
      (BswM_ECUCPARTITION_MAIN_ComMCurrentMode[0].ModeValueStatus == BSWM_VALID))&&
  (((BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].RequestedMode == DCM_DISABLE_RX_ENABLE_TX_NORM) &&
      (BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].RequestedMode == DCM_DISABLE_RX_ENABLE_TX_NORM_NM) &&
      (BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].RequestedMode == DCM_ENABLE_RX_TX_NORM) &&
      (BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].RequestedMode == DCM_ENABLE_RX_TX_NORM_NM) &&
      (BswM_ECUCPARTITION_MAIN_DcmReqCommunication[0].ModeValueStatus == BSWM_VALID)))&&
  (((BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[0].CurrentMode == COMM_PNC_READY_SLEEP) &&
      (BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[0].CurrentMode == COMM_PNC_REQUESTED) &&
      (BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[0].ModeValueStatus == BSWM_VALID))))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[16].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[16].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_ENABLE_TX();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[16].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_ComModeNotification_FD_CAN_1_FULL_COM      **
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
**                          ECUCPARTITION_MAIN_TrueAL_ComModeNotification_FD_CAN_1_FULL_COM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComModeNotification_FD_CAN_1_FULL_COM(void)
{
  if((BswM_ECUCPARTITION_MAIN_ComMCurrentMode[0].CurrentMode == COMM_FULL_COMMUNICATION) &&
      (BswM_ECUCPARTITION_MAIN_ComMCurrentMode[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[17].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[17].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_ComModeNotification_FD_CAN_1_FULL_COM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[17].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_ComModeNotification_FD_CAN_1_NO_COM      **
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
**                          ECUCPARTITION_MAIN_TrueAL_ComModeNotification_FD_CAN_1_NO_COM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComModeNotification_FD_CAN_1_NO_COM(void)
{
  if((BswM_ECUCPARTITION_MAIN_ComMCurrentMode[0].CurrentMode == COMM_NO_COMMUNICATION) &&
      (BswM_ECUCPARTITION_MAIN_ComMCurrentMode[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[18].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[18].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_ComModeNotification_FD_CAN_1_NO_COM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[18].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_ComModeNotification_FD_CAN_1_SILENT_COM      **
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
**                          ECUCPARTITION_MAIN_TrueAL_ComModeNotification_FD_CAN_1_SILENT_COM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComModeNotification_FD_CAN_1_SILENT_COM(void)
{
  if((BswM_ECUCPARTITION_MAIN_ComMCurrentMode[0].CurrentMode == COMM_SILENT_COMMUNICATION) &&
      (BswM_ECUCPARTITION_MAIN_ComMCurrentMode[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[19].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[19].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_ComModeNotification_FD_CAN_1_SILENT_COM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[19].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_ComModeNotification_PNC32_PNC_NO_COMMUNICATION      **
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
**                          ECUCPARTITION_MAIN_TrueAL_ComModeNotification_PNC32_PNC_NO_COMMUNICATION      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComModeNotification_PNC32_PNC_NO_COMMUNICATION(void)
{
  if((BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[1].CurrentMode == COMM_PNC_NO_COMMUNICATION) &&
      (BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[1].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[20].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[20].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_ComModeNotification_PNC32_PNC_NO_COMMUNICATION();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[20].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_ComModeNotification_PNC32_PNC_PREPARE_SLEEP      **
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
**                          ECUCPARTITION_MAIN_TrueAL_ComModeNotification_PNC32_PNC_PREPARE_SLEEP      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComModeNotification_PNC32_PNC_PREPARE_SLEEP(void)
{
  if((BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[1].CurrentMode == COMM_PNC_PREPARE_SLEEP) &&
      (BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[1].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[21].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[21].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_ComModeNotification_PNC32_PNC_PREPARE_SLEEP();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[21].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_ComModeNotification_PNC32_PNC_READY_SLEEP      **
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
**                          ECUCPARTITION_MAIN_TrueAL_ComModeNotification_PNC32_PNC_READY_SLEEP      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComModeNotification_PNC32_PNC_READY_SLEEP(void)
{
  if((BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[1].CurrentMode == COMM_PNC_READY_SLEEP) &&
      (BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[1].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[22].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[22].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_ComModeNotification_PNC32_PNC_READY_SLEEP();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[22].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_ComModeNotification_PNC32_PNC_REQUESTED      **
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
**                          ECUCPARTITION_MAIN_TrueAL_ComModeNotification_PNC32_PNC_REQUESTED      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComModeNotification_PNC32_PNC_REQUESTED(void)
{
  if((BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[1].CurrentMode == COMM_PNC_REQUESTED) &&
      (BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[1].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[23].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[23].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_ComModeNotification_PNC32_PNC_REQUESTED();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[23].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_ComModeRequest_PNC32_FULL_COM      **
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
**                          ECUCPARTITION_MAIN_TrueAL_ComModeRequest_PNC32_FULL_COM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComModeRequest_PNC32_FULL_COM(void)
{
  if((BswM_ECUCPARTITION_MAIN_SwcModeRequest[0].RequestedMode == COMM_MODE_FULL_COM) &&
      (BswM_ECUCPARTITION_MAIN_SwcModeRequest[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[24].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[24].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_ComModeRequest_PNC32_FULL_COM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[24].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_ComModeRequest_PNC32_NO_COM      **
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
**                          ECUCPARTITION_MAIN_TrueAL_ComModeRequest_PNC32_NO_COM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComModeRequest_PNC32_NO_COM(void)
{
  if((BswM_ECUCPARTITION_MAIN_SwcModeRequest[0].RequestedMode == COMM_MODE_NO_COM) &&
      (BswM_ECUCPARTITION_MAIN_SwcModeRequest[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[25].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[25].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_ComModeRequest_PNC32_NO_COM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[25].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_Dem_NvMWriteData            **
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
**                          ECUCPARTITION_MAIN_TrueAL_Dem_WriteNvData         **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_Dem_NvMWriteData(void)
{
  if((BswM_ECUCPARTITION_MAIN_GenericCurrentState[4].RequestedState == DEM_BSWM_MODE_DEFAULT) &&
      (BswM_ECUCPARTITION_MAIN_GenericCurrentState[4].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[26].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[26].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_Dem_WriteNvData();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[26].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_EcuState_BackToRun          **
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
**                          ECUCPARTITION_MAIN_TrueAL_EcuState_BackToRUN      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_EcuState_BackToRun(void)
{
  if(((BswM_ECUCPARTITION_MAIN_EcuMCurrentState[0].CurrentState == ECUM_STATE_APP_POST_RUN) &&
      (BswM_ECUCPARTITION_MAIN_EcuMCurrentState[0].ModeValueStatus == BSWM_VALID))&&
  ((BswM_ECUCPARTITION_MAIN_EcuMRunRequestStatus[0].CurrentStatus == ECUM_RUNSTATUS_RELEASED) &&
      (BswM_ECUCPARTITION_MAIN_EcuMRunRequestStatus[0].ModeValueStatus == BSWM_VALID))&&
  ((BswM_ECUCPARTITION_MAIN_EcuMRunRequestStatus[1].CurrentStatus == ECUM_RUNSTATUS_REQUESTED) &&
      (BswM_ECUCPARTITION_MAIN_EcuMRunRequestStatus[1].ModeValueStatus == BSWM_VALID)))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[27].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[27].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_EcuState_BackToRUN();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[27].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_EcuState_InitiateShutdown      **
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
**                          ECUCPARTITION_MAIN_TrueAL_EcuState_InitiateSHUTDOWN      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_EcuState_InitiateShutdown(void)
{
  if((((BswM_ECUCPARTITION_MAIN_EcuMCurrentState[0].CurrentState == ECUM_STATE_APP_POST_RUN) &&
      (BswM_ECUCPARTITION_MAIN_EcuMCurrentState[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_EcuMCurrentState[0].CurrentState == ECUM_STATE_APP_RUN) &&
      (BswM_ECUCPARTITION_MAIN_EcuMCurrentState[0].ModeValueStatus == BSWM_VALID)))&&
  (((BswM_ECUCPARTITION_MAIN_GenericCurrentState[5].RequestedState == ECUM_REQUEST_OFF) &&
      (BswM_ECUCPARTITION_MAIN_GenericCurrentState[5].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_GenericCurrentState[5].RequestedState == ECUM_REQUEST_RESET) &&
      (BswM_ECUCPARTITION_MAIN_GenericCurrentState[5].ModeValueStatus == BSWM_VALID)))&&
  ((BswM_ECUCPARTITION_MAIN_EcuMRunRequestStatus[0].CurrentStatus == ECUM_RUNSTATUS_RELEASED) &&
      (BswM_ECUCPARTITION_MAIN_EcuMRunRequestStatus[0].ModeValueStatus == BSWM_VALID))&&
  ((BswM_ECUCPARTITION_MAIN_EcuMRunRequestStatus[1].CurrentStatus == ECUM_RUNSTATUS_RELEASED) &&
      (BswM_ECUCPARTITION_MAIN_EcuMRunRequestStatus[1].ModeValueStatus == BSWM_VALID)))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[28].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[28].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_EcuState_InitiateSHUTDOWN();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[28].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_EcuState_Off                **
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
**                          ECUCPARTITION_MAIN_TrueAL_EcuState_Off            **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_EcuState_Off(void)
{
  if((((BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].CurrentJobMode == NVM_REQ_BLOCK_SKIPPED) &&
      (BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].CurrentJobMode == NVM_REQ_CANCELED) &&
      (BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].CurrentJobMode == NVM_REQ_INTEGRITY_FAILED) &&
      (BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].CurrentJobMode == NVM_REQ_NOT_OK) &&
      (BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].CurrentJobMode == NVM_REQ_NV_INVALIDATED) &&
      (BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].CurrentJobMode == NVM_REQ_OK) &&
      (BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].CurrentJobMode == NVM_REQ_REDUNDANCY_FAILED) &&
      (BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].CurrentJobMode == NVM_REQ_RESTORED_FROM_ROM) &&
      (BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].ModeValueStatus == BSWM_VALID)))&&
  ((BswM_ECUCPARTITION_MAIN_EcuMCurrentState[0].CurrentState == ECUM_STATE_SHUTDOWN) &&
      (BswM_ECUCPARTITION_MAIN_EcuMCurrentState[0].ModeValueStatus == BSWM_VALID))&&
  ((BswM_ECUCPARTITION_MAIN_GenericCurrentState[5].RequestedState == ECUM_REQUEST_OFF) &&
      (BswM_ECUCPARTITION_MAIN_GenericCurrentState[5].ModeValueStatus == BSWM_VALID)))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[29].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[29].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_EcuState_Off();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[29].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_EcuState_PostRun            **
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
**                          ECUCPARTITION_MAIN_TrueAL_EcuState_PostRun        **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_EcuState_PostRun(void)
{
  if(((BswM_ECUCPARTITION_MAIN_EcuMCurrentState[0].CurrentState == ECUM_STATE_APP_RUN) &&
      (BswM_ECUCPARTITION_MAIN_EcuMCurrentState[0].ModeValueStatus == BSWM_VALID))&&
  ((BswM_ECUCPARTITION_MAIN_EcuMRunRequestStatus[0].CurrentStatus == ECUM_RUNSTATUS_REQUESTED) &&
      (BswM_ECUCPARTITION_MAIN_EcuMRunRequestStatus[0].ModeValueStatus == BSWM_VALID))&&
  ((BswM_ECUCPARTITION_MAIN_EcuMRunRequestStatus[1].CurrentStatus == ECUM_RUNSTATUS_RELEASED) &&
      (BswM_ECUCPARTITION_MAIN_EcuMRunRequestStatus[1].ModeValueStatus == BSWM_VALID)))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[30].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[30].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_EcuState_PostRun();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[30].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_EcuState_Reset              **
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
**                          ECUCPARTITION_MAIN_TrueAL_EcuState_Reset          **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_EcuState_Reset(void)
{
  if((((BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].CurrentJobMode == NVM_REQ_BLOCK_SKIPPED) &&
      (BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].CurrentJobMode == NVM_REQ_CANCELED) &&
      (BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].CurrentJobMode == NVM_REQ_INTEGRITY_FAILED) &&
      (BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].CurrentJobMode == NVM_REQ_NOT_OK) &&
      (BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].CurrentJobMode == NVM_REQ_NV_INVALIDATED) &&
      (BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].CurrentJobMode == NVM_REQ_OK) &&
      (BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].CurrentJobMode == NVM_REQ_REDUNDANCY_FAILED) &&
      (BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].CurrentJobMode == NVM_REQ_RESTORED_FROM_ROM) &&
      (BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[1].ModeValueStatus == BSWM_VALID)))&&
  ((BswM_ECUCPARTITION_MAIN_EcuMCurrentState[0].CurrentState == ECUM_STATE_SHUTDOWN) &&
      (BswM_ECUCPARTITION_MAIN_EcuMCurrentState[0].ModeValueStatus == BSWM_VALID))&&
  ((BswM_ECUCPARTITION_MAIN_GenericCurrentState[5].RequestedState == ECUM_REQUEST_RESET) &&
      (BswM_ECUCPARTITION_MAIN_GenericCurrentState[5].ModeValueStatus == BSWM_VALID)))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[31].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[31].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_EcuState_Reset();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[31].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_EcuState_Run                **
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
**                          ECUCPARTITION_MAIN_TrueAL_EcuState_Run            **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_EcuState_Run(void)
{
  if((((BswM_ECUCPARTITION_MAIN_EcuMCurrentState[0].CurrentState == ECUM_STATE_STARTUP) &&
      (BswM_ECUCPARTITION_MAIN_EcuMCurrentState[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_EcuMCurrentState[0].CurrentState == ECUM_STATE_STARTUP_ONE) &&
      (BswM_ECUCPARTITION_MAIN_EcuMCurrentState[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_EcuMCurrentState[0].CurrentState == ECUM_STATE_WAKEUP_VALIDATION) &&
      (BswM_ECUCPARTITION_MAIN_EcuMCurrentState[0].ModeValueStatus == BSWM_VALID)))&&
  ((BswM_ECUCPARTITION_MAIN_EcuMRunRequestStatus[1].CurrentStatus == ECUM_RUNSTATUS_REQUESTED) &&
      (BswM_ECUCPARTITION_MAIN_EcuMRunRequestStatus[1].ModeValueStatus == BSWM_VALID)))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[32].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[32].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_EcuState_Run();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[32].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_EcuState_Sleep              **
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
**                          ECUCPARTITION_MAIN_TrueAL_EcuState_Sleep          **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_EcuState_Sleep(void)
{
  if((((BswM_ECUCPARTITION_MAIN_ComMCurrentMode[0].CurrentMode == COMM_NO_COMMUNICATION) &&
      (BswM_ECUCPARTITION_MAIN_ComMCurrentMode[0].ModeValueStatus == BSWM_VALID))&&
      ((BswM_ECUCPARTITION_MAIN_GenericCurrentState[6].RequestedState == NVM_LOWPOWER_ALLOW) &&
      (BswM_ECUCPARTITION_MAIN_GenericCurrentState[6].ModeValueStatus == BSWM_VALID)))&&
  ((BswM_ECUCPARTITION_MAIN_EcuMRunRequestStatus[0].CurrentStatus == ECUM_RUNSTATUS_RELEASED) &&
      (BswM_ECUCPARTITION_MAIN_EcuMRunRequestStatus[0].ModeValueStatus == BSWM_VALID))&&
  ((BswM_ECUCPARTITION_MAIN_EcuMRunRequestStatus[1].CurrentStatus == ECUM_RUNSTATUS_RELEASED) &&
      (BswM_ECUCPARTITION_MAIN_EcuMRunRequestStatus[1].ModeValueStatus == BSWM_VALID))&&
  ((BswM_ECUCPARTITION_MAIN_GenericCurrentState[5].RequestedState == ECUM_REQUEST_SLEEP) &&
      (BswM_ECUCPARTITION_MAIN_GenericCurrentState[5].ModeValueStatus == BSWM_VALID)))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[33].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[33].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_EcuState_Sleep();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[33].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_EcuState_StartUpThree       **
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
**                          ECUCPARTITION_MAIN_TrueAL_EcuState_StartUpThree      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_EcuState_StartUpThree(void)
{
  if((((BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[0].CurrentJobMode == NVM_REQ_BLOCK_SKIPPED) &&
      (BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[0].CurrentJobMode == NVM_REQ_CANCELED) &&
      (BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[0].CurrentJobMode == NVM_REQ_INTEGRITY_FAILED) &&
      (BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[0].CurrentJobMode == NVM_REQ_NOT_OK) &&
      (BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[0].CurrentJobMode == NVM_REQ_NV_INVALIDATED) &&
      (BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[0].CurrentJobMode == NVM_REQ_OK) &&
      (BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[0].CurrentJobMode == NVM_REQ_REDUNDANCY_FAILED) &&
      (BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[0].CurrentJobMode == NVM_REQ_RESTORED_FROM_ROM) &&
      (BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[0].ModeValueStatus == BSWM_VALID)))&&
  ((BswM_ECUCPARTITION_MAIN_EcuMCurrentState[0].CurrentState == ECUM_STATE_STARTUP) &&
      (BswM_ECUCPARTITION_MAIN_EcuMCurrentState[0].ModeValueStatus == BSWM_VALID)))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[34].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[34].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_EcuState_StartUpThree();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[34].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_EcuState_StartUpTwo         **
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
**                          ECUCPARTITION_MAIN_TrueAL_EcuState_StartUpTwo      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_EcuState_StartUpTwo(void)
{
  if((BswM_ECUCPARTITION_MAIN_EcuMCurrentState[0].CurrentState == ECUM_STATE_STARTUP_TWO) &&
      (BswM_ECUCPARTITION_MAIN_EcuMCurrentState[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[35].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[35].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_EcuState_StartUpTwo();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[35].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_EcuState_WakeUp             **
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
**                          ECUCPARTITION_MAIN_TrueAL_EcuState_BackToRUN      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_EcuState_WakeUp(void)
{
  if((((BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[0].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[0].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[1].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[1].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[2].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[2].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[3].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[3].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[4].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[4].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[5].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[5].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[6].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[6].ModeValueStatus == BSWM_VALID))||
      ((BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[7].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[7].ModeValueStatus == BSWM_VALID)))&&
  ((BswM_ECUCPARTITION_MAIN_EcuMCurrentState[0].CurrentState == ECUM_STATE_WAKEUP_VALIDATION) &&
      (BswM_ECUCPARTITION_MAIN_EcuMCurrentState[0].ModeValueStatus == BSWM_VALID)))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[36].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[36].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_EcuState_BackToRUN();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[36].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_NvMLowPowerAllow            **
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
**                          ECUCPARTITION_MAIN_TrueAL_DataLog_NvMLowPowerAllow      **
**                          ECUCPARTITION_MAIN_FalseAL_DataLog_NvMLowPowerAllow      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_NvMLowPowerAllow(void)
{
  if((BswM_ECUCPARTITION_MAIN_GenericCurrentState[6].RequestedState == NVM_LOWPOWER_ALLOW) &&
      (BswM_ECUCPARTITION_MAIN_GenericCurrentState[6].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[37].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[37].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_DataLog_NvMLowPowerAllow();
    }
  }
  else
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[37].RulePreviousResult != BSWM_FALSE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[37].RulePreviousResult = BSWM_FALSE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_FalseAL_DataLog_NvMLowPowerAllow();
    }
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_WakeupEventNotification_EXTERNAL_WDG      **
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
**                          ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_EXTERNAL_WDG      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_WakeupEventNotification_EXTERNAL_WDG(void)
{
  if((BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[0].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[38].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[38].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_EXTERNAL_WDG();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[38].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_WakeupEventNotification_FD_CAN_1_RX      **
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
**                          ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_FD_CAN_1_RX      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_WakeupEventNotification_FD_CAN_1_RX(void)
{
  if((BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[2].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[2].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[39].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[39].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_FD_CAN_1_RX();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[39].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_WakeupEventNotification_FD_CAN_1_RX_POLL      **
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
**                          ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_FD_CAN_1_RX_POLL      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_WakeupEventNotification_FD_CAN_1_RX_POLL(void)
{
  if((BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[1].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[1].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[40].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[40].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_FD_CAN_1_RX_POLL();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[40].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_WakeupEventNotification_GPT      **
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
**                          ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_GPT      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_WakeupEventNotification_GPT(void)
{
  if((BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[3].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[3].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[41].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[41].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_GPT();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[41].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_WakeupEventNotification_INTERNAL_RESET      **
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
**                          ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_INTERNAL_RESET      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_WakeupEventNotification_INTERNAL_RESET(void)
{
  if((BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[4].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[4].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[42].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[42].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_INTERNAL_RESET();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[42].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_WakeupEventNotification_INTERNAL_WDG      **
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
**                          ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_INTERNAL_WDG      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_WakeupEventNotification_INTERNAL_WDG(void)
{
  if((BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[5].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[5].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[43].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[43].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_INTERNAL_WDG();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[43].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_WakeupEventNotification_POWER      **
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
**                          ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_POWER      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_WakeupEventNotification_POWER(void)
{
  if((BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[6].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[6].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[44].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[44].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_POWER();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[44].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_WakeupEventNotification_RESET      **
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
**                          ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_RESET      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_WakeupEventNotification_RESET(void)
{
  if((BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[7].State == ECUM_WKSTATUS_VALIDATED) &&
      (BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[7].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[45].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[45].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_RESET();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[45].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NM      **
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
**                          ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NM(void)
{
  if((BswM_ECUCPARTITION_MAIN_BswModeNotification[0].CurrentMode == RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_ENABLE_TX_NM) &&
      (BswM_ECUCPARTITION_MAIN_BswModeNotification[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[46].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[46].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[46].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM      **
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
**                          ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM(void)
{
  if((BswM_ECUCPARTITION_MAIN_BswModeNotification[0].CurrentMode == RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_ENABLE_TX_NORM) &&
      (BswM_ECUCPARTITION_MAIN_BswModeNotification[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[47].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[47].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[47].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM_NM      **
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
**                          ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM_NM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM_NM(void)
{
  if((BswM_ECUCPARTITION_MAIN_BswModeNotification[0].CurrentMode == RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_ENABLE_TX_NORM_NM) &&
      (BswM_ECUCPARTITION_MAIN_BswModeNotification[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[48].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[48].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM_NM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[48].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NM      **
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
**                          ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NM(void)
{
  if((BswM_ECUCPARTITION_MAIN_BswModeNotification[0].CurrentMode == RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_TX_NM) &&
      (BswM_ECUCPARTITION_MAIN_BswModeNotification[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[49].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[49].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[49].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORMAL      **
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
**                          ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORMAL      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORMAL(void)
{
  if((BswM_ECUCPARTITION_MAIN_BswModeNotification[0].CurrentMode == RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_TX_NORMAL) &&
      (BswM_ECUCPARTITION_MAIN_BswModeNotification[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[50].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[50].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORMAL();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[50].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORM_NM      **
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
**                          ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORM_NM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORM_NM(void)
{
  if((BswM_ECUCPARTITION_MAIN_BswModeNotification[0].CurrentMode == RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_TX_NORM_NM) &&
      (BswM_ECUCPARTITION_MAIN_BswModeNotification[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[51].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[51].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORM_NM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[51].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NM      **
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
**                          ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NM(void)
{
  if((BswM_ECUCPARTITION_MAIN_BswModeNotification[0].CurrentMode == RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_DISABLE_TX_NM) &&
      (BswM_ECUCPARTITION_MAIN_BswModeNotification[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[52].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[52].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[52].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM      **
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
**                          ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM(void)
{
  if((BswM_ECUCPARTITION_MAIN_BswModeNotification[0].CurrentMode == RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_DISABLE_TX_NORM) &&
      (BswM_ECUCPARTITION_MAIN_BswModeNotification[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[53].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[53].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[53].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM_NM      **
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
**                          ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM_NM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM_NM(void)
{
  if((BswM_ECUCPARTITION_MAIN_BswModeNotification[0].CurrentMode == RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_DISABLE_TX_NORM_NM) &&
      (BswM_ECUCPARTITION_MAIN_BswModeNotification[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[54].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[54].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM_NM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[54].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NM      **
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
**                          ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NM(void)
{
  if((BswM_ECUCPARTITION_MAIN_BswModeNotification[0].CurrentMode == RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_TX_NM) &&
      (BswM_ECUCPARTITION_MAIN_BswModeNotification[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[55].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[55].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[55].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM      **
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
**                          ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM(void)
{
  if((BswM_ECUCPARTITION_MAIN_BswModeNotification[0].CurrentMode == RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_TX_NORM) &&
      (BswM_ECUCPARTITION_MAIN_BswModeNotification[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[56].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[56].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[56].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM_NM      **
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
**                          ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM_NM      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM_NM(void)
{
  if((BswM_ECUCPARTITION_MAIN_BswModeNotification[0].CurrentMode == RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_TX_NORM_NM) &&
      (BswM_ECUCPARTITION_MAIN_BswModeNotification[0].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[57].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[57].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM_NM();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[57].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmControlDTCSetting_DCM_DISABLEDTCSETTING      **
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
**                          ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmControlDTCSetting_DCM_DISABLEDTCSETTING      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmControlDTCSetting_DCM_DISABLEDTCSETTING(void)
{
  if((BswM_ECUCPARTITION_MAIN_BswModeNotification[1].CurrentMode == RTE_MODE_DcmControlDTCSetting_DCM_DISABLEDTCSETTING) &&
      (BswM_ECUCPARTITION_MAIN_BswModeNotification[1].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[58].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[58].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmControlDTCSetting_DCM_DISABLEDTCSETTING();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[58].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmControlDTCSetting_DCM_ENABLEDTCSETTING      **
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
**                          ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmControlDTCSetting_DCM_ENABLEDTCSETTING      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmControlDTCSetting_DCM_ENABLEDTCSETTING(void)
{
  if((BswM_ECUCPARTITION_MAIN_BswModeNotification[1].CurrentMode == RTE_MODE_DcmControlDTCSetting_DCM_ENABLEDTCSETTING) &&
      (BswM_ECUCPARTITION_MAIN_BswModeNotification[1].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[59].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[59].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmControlDTCSetting_DCM_ENABLEDTCSETTING();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[59].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION      **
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
**                          ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION(void)
{
  if((BswM_ECUCPARTITION_MAIN_BswModeNotification[2].CurrentMode == RTE_MODE_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION) &&
      (BswM_ECUCPARTITION_MAIN_BswModeNotification[2].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[60].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[60].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[60].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmDiagnosticSessionControl_DCM_EXTENDED_DIAGNOSTIC_SESSION      **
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
**                          ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmDiagnosticSessionControl_DCM_EXTENDED_DIAGNOSTIC_SESSION      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmDiagnosticSessionControl_DCM_EXTENDED_DIAGNOSTIC_SESSION(void)
{
  if((BswM_ECUCPARTITION_MAIN_BswModeNotification[2].CurrentMode == RTE_MODE_DcmDiagnosticSessionControl_DCM_EXTENDED_DIAGNOSTIC_SESSION) &&
      (BswM_ECUCPARTITION_MAIN_BswModeNotification[2].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[61].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[61].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmDiagnosticSessionControl_DCM_EXTENDED_DIAGNOSTIC_SESSION();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[61].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmDiagnosticSessionControl_DCM_PROGRAMMING_SESSION      **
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
**                          ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmDiagnosticSessionControl_DCM_PROGRAMMING_SESSION      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmDiagnosticSessionControl_DCM_PROGRAMMING_SESSION(void)
{
  if((BswM_ECUCPARTITION_MAIN_BswModeNotification[2].CurrentMode == RTE_MODE_DcmDiagnosticSessionControl_DCM_PROGRAMMING_SESSION) &&
      (BswM_ECUCPARTITION_MAIN_BswModeNotification[2].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[62].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[62].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmDiagnosticSessionControl_DCM_PROGRAMMING_SESSION();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[62].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_EXECUTE      **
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
**                          ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_EXECUTE      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_EXECUTE(void)
{
  if((BswM_ECUCPARTITION_MAIN_BswModeNotification[3].CurrentMode == RTE_MODE_DcmEcuReset_DCM_EXECUTE) &&
      (BswM_ECUCPARTITION_MAIN_BswModeNotification[3].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[63].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[63].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_EXECUTE();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[63].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_HARD      **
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
**                          ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_HARD      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_HARD(void)
{
  if((BswM_ECUCPARTITION_MAIN_BswModeNotification[3].CurrentMode == RTE_MODE_DcmEcuReset_DCM_HARD) &&
      (BswM_ECUCPARTITION_MAIN_BswModeNotification[3].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[64].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[64].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_HARD();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[64].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_JUMPTOBOOTLOADER      **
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
**                          ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_JUMPTOBOOTLOADER      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_JUMPTOBOOTLOADER(void)
{
  if((BswM_ECUCPARTITION_MAIN_BswModeNotification[3].CurrentMode == RTE_MODE_DcmEcuReset_DCM_JUMPTOBOOTLOADER) &&
      (BswM_ECUCPARTITION_MAIN_BswModeNotification[3].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[65].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[65].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_JUMPTOBOOTLOADER();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[65].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_JUMPTOSYSSUPPLIERBOOTLOADER      **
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
**                          ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_JUMPTOSYSSUPPLIERBOOTLOADER      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_JUMPTOSYSSUPPLIERBOOTLOADER(void)
{
  if((BswM_ECUCPARTITION_MAIN_BswModeNotification[3].CurrentMode == RTE_MODE_DcmEcuReset_DCM_JUMPTOSYSSUPPLIERBOOTLOADER) &&
      (BswM_ECUCPARTITION_MAIN_BswModeNotification[3].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[66].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[66].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_JUMPTOSYSSUPPLIERBOOTLOADER();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[66].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_KEYONOFF      **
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
**                          ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_KEYONOFF      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_KEYONOFF(void)
{
  if((BswM_ECUCPARTITION_MAIN_BswModeNotification[3].CurrentMode == RTE_MODE_DcmEcuReset_DCM_KEYONOFF) &&
      (BswM_ECUCPARTITION_MAIN_BswModeNotification[3].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[67].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[67].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_KEYONOFF();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[67].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_NONE      **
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
**                          ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_NONE      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_NONE(void)
{
  if((BswM_ECUCPARTITION_MAIN_BswModeNotification[3].CurrentMode == RTE_MODE_DcmEcuReset_DCM_NONE) &&
      (BswM_ECUCPARTITION_MAIN_BswModeNotification[3].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[68].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[68].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_NONE();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[68].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_SOFT      **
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
**                          ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_SOFT      **
*******************************************************************************/
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_SOFT(void)
{
  if((BswM_ECUCPARTITION_MAIN_BswModeNotification[3].CurrentMode == RTE_MODE_DcmEcuReset_DCM_SOFT) &&
      (BswM_ECUCPARTITION_MAIN_BswModeNotification[3].ModeValueStatus == BSWM_VALID))
  {
    if (BswM_ECUCPARTITION_MAIN_RuleEvaluation[69].RulePreviousResult != BSWM_TRUE)
    {
      SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
      BswM_ECUCPARTITION_MAIN_RuleEvaluation[69].RulePreviousResult = BSWM_TRUE;
      SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
    
      ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_SOFT();
    }
  }
  else
  {
    SchM_Enter_BswM_RULEPREVRESULT_PROTECTION();
    BswM_ECUCPARTITION_MAIN_RuleEvaluation[69].RulePreviousResult = BSWM_FALSE;
    SchM_Exit_BswM_RULEPREVRESULT_PROTECTION();
  }
}

#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CODE
#include "BswM_MemMap.h"




#define BSWM_ECUCPARTITION_MAIN_START_SEC_CODE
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
      BswM_ECUCPARTITION_MAIN_BswModeNotification[0].CurrentMode = (BswM_ModeDeclarationType)nextMode; 
    }
    else
    {
      BswM_ECUCPARTITION_MAIN_BswModeNotification[0].CurrentMode = (BswM_ModeDeclarationType)curMode;
    }
    BswM_ECUCPARTITION_MAIN_BswModeNotification[0].ModeValueStatus = BSWM_VALID;
    SchM_Exit_BswM_DATA_PROTECTION();
    
    /* Invoke Rule Functions */
    ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NM();
    ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM();
    ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM_NM();
    ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NM();
    ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORMAL();
    ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORM_NM();
    ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NM();
    ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM();
    ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM_NM();
    ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NM();
    ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM();
    ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM_NM();
  }
}

#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_ECUCPARTITION_MAIN_START_SEC_CODE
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
      BswM_ECUCPARTITION_MAIN_BswModeNotification[1].CurrentMode = (BswM_ModeDeclarationType)nextMode; 
    }
    else
    {
      BswM_ECUCPARTITION_MAIN_BswModeNotification[1].CurrentMode = (BswM_ModeDeclarationType)curMode;
    }
    BswM_ECUCPARTITION_MAIN_BswModeNotification[1].ModeValueStatus = BSWM_VALID;
    SchM_Exit_BswM_DATA_PROTECTION();
    
    /* Invoke Rule Functions */
    ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmControlDTCSetting_DCM_DISABLEDTCSETTING();
    ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmControlDTCSetting_DCM_ENABLEDTCSETTING();
  }
}

#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_ECUCPARTITION_MAIN_START_SEC_CODE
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
      BswM_ECUCPARTITION_MAIN_BswModeNotification[2].CurrentMode = (BswM_ModeDeclarationType)nextMode; 
    }
    else
    {
      BswM_ECUCPARTITION_MAIN_BswModeNotification[2].CurrentMode = (BswM_ModeDeclarationType)curMode;
    }
    BswM_ECUCPARTITION_MAIN_BswModeNotification[2].ModeValueStatus = BSWM_VALID;
    SchM_Exit_BswM_DATA_PROTECTION();
    
    /* Invoke Rule Functions */
    ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION();
    ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmDiagnosticSessionControl_DCM_EXTENDED_DIAGNOSTIC_SESSION();
    ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmDiagnosticSessionControl_DCM_PROGRAMMING_SESSION();
  }
}

#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_ECUCPARTITION_MAIN_START_SEC_CODE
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
      BswM_ECUCPARTITION_MAIN_BswModeNotification[3].CurrentMode = (BswM_ModeDeclarationType)nextMode; 
    }
    else
    {
      BswM_ECUCPARTITION_MAIN_BswModeNotification[3].CurrentMode = (BswM_ModeDeclarationType)curMode;
    }
    BswM_ECUCPARTITION_MAIN_BswModeNotification[3].ModeValueStatus = BSWM_VALID;
    SchM_Exit_BswM_DATA_PROTECTION();
    
    /* Invoke Rule Functions */
    ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_EXECUTE();
    ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_HARD();
    ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_JUMPTOBOOTLOADER();
    ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_JUMPTOSYSSUPPLIERBOOTLOADER();
    ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_KEYONOFF();
    ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_NONE();
    ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_SOFT();
  }
}

#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_ECUCPARTITION_MAIN_START_SEC_CODE
#include "BswM_MemMap.h"
/*******************************************************************************
** Function Name        : BswM_Immediate_ComMMode_PNC32                       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This runnable shall invoke the rules corresponding  **
**                        to the mode request from application.               **     
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_Immediate_ComMMode_PNC32(void)
{
  /* Declare Local Variables */
  uint8 requestedMode;
                
  /* Initialize Local Variables */
  requestedMode = (uint8)BSWM_ZERO;
  
  /* Load to Local Variables */
  (void)Rte_Read_modeRequestPort_ComMMode_PNC32_ComMMode_PNC32(&requestedMode);
  
  /* Save to Global Variables */
  SchM_Enter_BswM_DATA_PROTECTION();
  BswM_ECUCPARTITION_MAIN_SwcModeRequest[0].RequestedMode = (BswM_ModeDeclarationType)requestedMode;
  BswM_ECUCPARTITION_MAIN_SwcModeRequest[0].ModeValueStatus = BSWM_VALID;
  SchM_Exit_BswM_DATA_PROTECTION();
  
  /* Invoke Rule Functions */
  ECUCPARTITION_MAIN_Rule_ComModeRequest_PNC32_FULL_COM();
  ECUCPARTITION_MAIN_Rule_ComModeRequest_PNC32_NO_COM();
}


#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CODE
#include "BswM_MemMap.h"




/*******************************************************************************
**                PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-end MISRA-C3:10.4 [Justified:Medium] "An enum type is treated as one of the integral types by compiler" */
/* polyspace-end MISRA-C3:D4.4 [Justified:Medium] "Comment for explain aspects of the code" */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
