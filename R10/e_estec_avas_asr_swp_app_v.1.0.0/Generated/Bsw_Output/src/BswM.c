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
**  SRC-MODULE: BswM.c                                                        **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR BswM Module                                           **
**                                                                            **
**  PURPOSE   : Define public function definition                             **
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
/* polyspace-begin DEFECT:DEAD_CODE [Justified:Medium] "Reachable code with external API return change" */
 
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "BswM.h"
#include "BswM_Ram.h"
#include "Os.h"
#include "SchM_BswM.h"
#include "BswM_ActionList.h"


#if (STD_ON == BSWM_J1939NM_ENABLED)
#include "BswM_J1939Nm.h"
#endif

#if (STD_ON == BSWM_NVM_ENABLED)
#include "BswM_NvM.h"
#endif

#if (STD_ON == BSWM_COMM_ENABLED)
#include "BswM_ComM.h"
#endif

#if (STD_ON == BSWM_CANSM_ENABLED)
#include "BswM_CanSM.h"
#endif

#if (STD_ON == BSWM_LINTP_ENABLED)
#include "BswM_LinTp.h"
#endif

#if (STD_ON == BSWM_CANSM_ICOM_ENABLED)
#include "BswM_CanSM.h"
#endif

#if (STD_ON == BSWM_ECUM_ENABLED)
#include "BswM_EcuM.h"
#endif

#if (STD_ON == BSWM_DEV_ERROR_DETECT)
#include "Det.h"
#endif

#if (STD_ON == BSWM_ETHIF_ENABLED)
#include "BswM_EthIf.h"
#endif

#if (STD_ON == BSWM_LINSM_ENABLED)
#include "BswM_LinSM.h"
#endif

#if (STD_ON == BSWM_DCM_ENABLED)
#include "BswM_Dcm.h"
#endif

#if (STD_ON == BSWM_WDGM_ENABLED)
#include "BswM_WdgM.h"
#endif

#if (STD_ON == BSWM_J1939DCM_ENABLED)
#include "BswM_J1939Dcm.h"
#endif

#if (STD_ON == BSWM_ETHSM_ENABLED)
#include "BswM_EthSM.h"
#endif

#if (STD_ON == BSWM_NM_ENABLED)
#include "BswM_Nm.h"
#endif

#if (STD_ON == BSWM_SD_ENABLED)
#include "BswM_Sd.h"
#endif



/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#define BSWM_COMMON_START_SEC_CODE
#include "BswM_MemMap.h"


#if (BSWM_VERSION_INFO_API == STD_ON)
/*******************************************************************************
** Function Name        : BswM_GetVersionInfo                                 **
**                                                                            **
** Service ID           : 0x01                                                **
**                                                                            **
** Description          : This Service returns the version information of     **
**                        Bsw Mode Manager.                                   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : VersionInfo                                         **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          Det_ReportError                                   **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_GetVersionInfo(
  P2VAR(Std_VersionInfoType, AUTOMATIC, BSWM_APPL_DATA) VersionInfo)
{
  #if (BSWM_DEV_ERROR_DETECT == STD_ON)
  /* Check NULL pointer */
  if (NULL_PTR == VersionInfo)
  {
    /* Report to DET */
    (void)Det_ReportError(BSWM_MODULE_ID, BSWM_INSTANCE_ID,
      BSWM_GETVERSIONINFO_SID, BSWM_E_PARAM_POINTER);
  }
  else
  #endif
  {
    /* polyspace-begin MISRA2012:D4.14 [Justified:Low] "The Versioninfo pointer shall be assigned with valid address. However, part of code is verified manually and it is not having any impact" */
    /* Load the vendor Id */
    VersionInfo->vendorID = BSWM_VENDOR_ID;
    /* Load the module Id */
    VersionInfo->moduleID = BSWM_MODULE_ID;
    /* Load Software Major Version */
    VersionInfo->sw_major_version = BSWM_SW_MAJOR_VERSION;
    /* Load Software Minor Version */
    VersionInfo->sw_minor_version = BSWM_SW_MINOR_VERSION;
    /* Load Software Patch Version */
    VersionInfo->sw_patch_version = BSWM_SW_PATCH_VERSION;
    /* polyspace-end MISRA2012:D4.14 [Justified:Low] "The Versioninfo pointer shall be assigned with valid address. However, part of code is verified manually and it is not having any impact" */
  }
}
#endif /* (BSWM_VERSION_INFO_API == STD_ON) */

/*******************************************************************************
** Function Name        : BswM_ECUCPARTITION_MAIN_InitializeRulePreviousResult **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Service Initializes the previous rule          **
**                        evaluation result with configured init value        **
**                        for ECUCPARTITION_MAIN_ partition.              **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : RuleId                                              **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The Bsw Mode manager must be initialized.           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                          BswM_RuleEvaluation                               **
**                        Function(s) invoked :                               **
*******************************************************************************/
/* polyspace-begin MISRA-C3:18.1 DEFECT:OUT_BOUND_ARRAY CERT-C:ARR30-C [Justified:Medium] "The input argument(s) is already manipulated by the Generator and not be able to access out of bound the array" */
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "Number callers of this function will be getting great if there are so many different type of MRP/ERP configured" */
static FUNC(void, BSWM_CODE) BswM_ECUCPARTITION_MAIN_InitializeRulePreviousResult
 (BswM_RuleIdType RuleId)
{
  #if (BSWM_ECUCPARTITION_MAIN_TOTAL_RULES > BSWM_ZERO)
  /* Initialize previous rule evaluation result with the configured result */
  BswM_ECUCPARTITION_MAIN_RuleEvaluation[RuleId].RulePreviousResult =
    BswM_ECUCPARTITION_MAIN_RuleInitProperty[RuleId].RuleInitState;
  
  /* Initialize rule status as idle */
  BswM_ECUCPARTITION_MAIN_RuleEvaluation[RuleId].RuleStatus = BSWM_IDLE;
  #endif
}
/* polyspace-end MISRA-C3:18.1 DEFECT:OUT_BOUND_ARRAY CERT-C:ARR30-C */



/*******************************************************************************
** Function Name        : BswM_MainFunction                                   **
**                                                                            **
** Service ID           : 0x03                                                **
**                                                                            **
** Description          : Main function of the BswM                           **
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
** Preconditions        : The Bsw Mode manager must be initialized.           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                          BswM_RuleEvaluation                               **
**                        Function(s) invoked :                               **
*******************************************************************************/
/* polyspace +3 CWE:1071 [Justified:Medium] "This function's content might be empty because the user didn't use the corresponding features via configuration" */
/* polyspace +1 CODE-METRIC:VG [Justified:Medium] "Because of implementation of multi-partition, BswM's APIs would reach a highly complicated logic" */
FUNC(void, BSWM_CODE) BswM_MainFunction(void)
{
  ApplicationType applicationId;
  applicationId = GetApplicationID();

  switch(applicationId)
  {
    case OsApplication_Main:
      #if (BSWM_ECUCPARTITION_MAIN_TOTAL_DEFERRED_RULES_OF_BSW_INDICATION > BSWM_ZERO)
      /* Process main function only if module is initialized */
      if (BSWM_UNINITIALIZED != BswM_InitStatus)
      {
        for (i = BSWM_ZERO;
             i < BSWM_ECUCPARTITION_MAIN_TOTAL_DEFERRED_RULES_OF_BSW_INDICATION; i++)
        {
          ruleId = BswM_ECUCPARTITION_MAIN_DeferredBswRuleIdList[i];

          if (BSWM_READY == BswM_ECUCPARTITION_MAIN_RuleEvaluation[ruleId].RuleStatus)
          {
            /* Invoke the rule function using PtrRuleFunction[ruleId] */
            BswM_ECUCPARTITION_MAIN_RuleInitProperty[ruleId].PtrRuleFunction();

            /* Enter in Data Protection */
            SchM_Enter_BswM_RULESTATUS_PROTECTION();
            BswM_ECUCPARTITION_MAIN_RuleEvaluation[ruleId].RuleStatus = BSWM_IDLE;
            SchM_Exit_BswM_RULESTATUS_PROTECTION();
          }
        }
      } /* if (BSWM_UNINITIALIZED != BswM_InitStatus) */
      #endif

      #if(BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_TIMER > BSWM_ZERO)
      for(i = BSWM_ZERO; i < BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_TIMER; i++)
      {
        if(BswM_ECUCPARTITION_MAIN_Timer[i].CurrentStatus == BSWM_TIMER_STARTED)
        {
          if(BswM_ECUCPARTITION_MAIN_Timer[i].TimerValue > BSWM_ZERO)
          {
            BswM_ECUCPARTITION_MAIN_Timer[i].TimerValue -= BSWM_ONE;
          }
          else
          {
            BswM_ECUCPARTITION_MAIN_Timer[i].CurrentStatus = BSWM_TIMER_EXPIRED;
          } /* When timer expired this status is updated every MF cycle */
        }
      }
      #endif

      break;
    default:
      /* Do nothing */
      break;
  }
}/* End of BswM_MainFunction */

#if (STD_ON == BSWM_PARTITION_RESTARTED_ENABLED)
/*******************************************************************************
** Function Name        : BswM_BswMPartitionRestarted                         **
**                                                                            **
** Service ID           : 0x1e                                                **
**                                                                            **
** Description          : Function called by Restart Task if the partition    **
**                        containing the BswM has been restarted.             **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The Bsw Mode manager must be initialized.           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          BSWM_UNUSED                                       **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_BswMPartitionRestarted(void)
{
  /* No request port is configured  */
}
#endif /*End of macro enable for request module */

#if (STD_ON == BSWM_CANSM_ICOM_ENABLED)
/*******************************************************************************
** Function Name        : BswM_CanSM_CurrentIcomConfiguration                 **
**                                                                            **
** Service ID           : 0x1a                                                **
**                                                                            **
** Description          : Function to inform BswM about the switch of Icom    **
**                        Configuration.                                      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : Network, ActiveConfiguration, Error                 **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The Bsw Mode manager must be initialized.           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          BSWM_UNUSED                                       **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_CanSM_CurrentIcomConfiguration
(NetworkHandleType Network, IcomConfigIdType ActiveConfiguration, IcomSwitch_ErrorType Error)
{
  /* No request port is configured  */
  BSWM_UNUSED(Network);
  BSWM_UNUSED(ActiveConfiguration);
  BSWM_UNUSED(Error);
}
#endif /*End of macro enable for request module */

#if (STD_ON == BSWM_CANSM_ENABLED)
/*******************************************************************************
** Function Name        : BswM_CanSM_CurrentState                             **
**                                                                            **
** Service ID           : 0x05                                                **
**                                                                            **
** Description          : Function called by CanSM to indicate its current    **
**                        state.                                              **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : Network, CurrentState                               **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The Bsw Mode manager must be initialized.           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                          BswM_ECUCPARTITION_MAIN_CanSMIndicationProperty   **
**                          BswM_ECUCPARTITION_MAIN_CanSMCurrentState         **
**                        Function(s) invoked :                               **
**                          Det_ReportError                                   **
**                          PtrRuleFunction                                   **
**                          BswM_DecideDirectCall                             **
**                          BswM_EnqueueModeRequest                           **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:VG,LEVEL,CALLS [Justified:Medium] "Because of implementation of multi-partition, BswM's APIs would reach a highly complicated logic" */
FUNC(void, BSWM_CODE) BswM_CanSM_CurrentState
(NetworkHandleType Network, CanSM_BswMCurrentStateType CurrentState)
{
  /* Local variable */
  uint32 i;
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONST) ptrRuleId;
  BswM_RuleIdType ruleId;
  uint16 totalRuleId;
  boolean directCall;
  
  ApplicationType applicationId;
  applicationId = GetApplicationID();
  
  #if (STD_ON == BSWM_DEV_ERROR_DETECT)
  boolean FlagParam;
  FlagParam = BSWM_FALSE;
  /* Is module not initialized */
  if (BswM_InitStatus != BSWM_INITIALIZED)
  {
    /* Report to DET */
    (void)Det_ReportError(BSWM_MODULE_ID, BSWM_ZERO,
            BSWM_CANSM_CURRENTSTATE_SID, BSWM_E_UNINIT);
  }
  else if ((CANSM_BSWM_NO_COMMUNICATION != CurrentState) &&
          (CANSM_BSWM_SILENT_COMMUNICATION != CurrentState) &&
          (CANSM_BSWM_FULL_COMMUNICATION != CurrentState) &&
          (CANSM_BSWM_BUS_OFF != CurrentState) &&
          (CANSM_BSWM_CHANGE_BAUDRATE != CurrentState))
  {
    /* Report to DET */
    (void)Det_ReportError(BSWM_MODULE_ID, BSWM_ZERO,
            BSWM_CANSM_CURRENTSTATE_SID, BSWM_E_REQ_MODE_OUT_OF_RANGE);
  }
  else
  #endif /* End of BSWM_DEV_ERROR_DETECT */
  {
    directCall = BswM_DecideDirectCall();
    switch (applicationId)
    {
      case OsApplication_Main:
        /* Module is initialized */
        if (BSWM_FALSE == directCall)
        {
          BswM_ECUCPARTITION_MAIN_EnqueueModeRequest
          (BSWM_CANSM_CURRENTSTATE_SID, (uint32)Network, (uint32)CurrentState);
          
          #if (STD_ON == BSWM_DEV_ERROR_DETECT)
          /* Switch Flag PARAM to BSWM_TRUE for Det error report*/
          FlagParam = BSWM_TRUE;
          #endif
        }
        else
        {
          for (i = BSWM_ZERO; i < BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_CANSM_INDICATION; i++)
          {
            if(BswM_ECUCPARTITION_MAIN_CanSMIndicationProperty[i].NetworkId == Network)
            {
              #if (STD_ON == BSWM_DEV_ERROR_DETECT)
              /* Switch Flag PARAM to BSWM_TRUE for Det error report*/
              FlagParam = BSWM_TRUE;
              #endif
                              
              totalRuleId = BswM_ECUCPARTITION_MAIN_CanSMIndicationProperty[i].TotalRules;
              
              /* Enter in Data Protection */
              SchM_Enter_BswM_DATA_PROTECTION();
              BswM_ECUCPARTITION_MAIN_CanSMCurrentState[i].CurrentState = CurrentState;
              BswM_ECUCPARTITION_MAIN_CanSMCurrentState[i].ModeValueStatus = BSWM_VALID;
              SchM_Exit_BswM_DATA_PROTECTION();
              
              ptrRuleId = BswM_ECUCPARTITION_MAIN_CanSMIndicationProperty[i].PtrRuleId;
              
              for (ruleId = BSWM_ZERO; ruleId < totalRuleId; ruleId++)
              {
                /* polyspace-begin RTE:UNR [Justified:Medium] "This piece of codes might have unreachable code because of user-configuration" */
                if (BSWM_FALSE
                   == BswM_ECUCPARTITION_MAIN_RuleInitProperty[ptrRuleId[ruleId]].NestedExecutionOnly)
                {
                  /*
                   * Update Rule Evaluation Status if the Request processing is deferred
                   */
                  if (BSWM_DEFERRED ==
                          BswM_ECUCPARTITION_MAIN_CanSMIndicationProperty[i].RequestProcessing)
                  {
              
                    /* Enter in Data Protection */
                    SchM_Enter_BswM_RULESTATUS_PROTECTION();
                    /* RuleStatus */
                    BswM_ECUCPARTITION_MAIN_RuleEvaluation[ptrRuleId[ruleId]].RuleStatus = BSWM_READY;
                    SchM_Exit_BswM_RULESTATUS_PROTECTION();
                  }
                  else
                  {
                    /* Invoke the rule function using PtrRuleFunction */
                    /* polyspace<RTE: COR : Not a defect : No Action Planned> Function pointer points to a valid function */
                    BswM_ECUCPARTITION_MAIN_RuleInitProperty[ptrRuleId[ruleId]].PtrRuleFunction();
                  }
                }
                /* polyspace-end RTE:UNR */
              }
            }
          }
        }
        #if (STD_ON == BSWM_DEV_ERROR_DETECT)
        if (FlagParam != BSWM_TRUE)
        {
        /* Report to DET */
        (void)Det_ReportError(BSWM_MODULE_ID, BSWM_ZERO,
                BSWM_CANSM_CURRENTSTATE_SID, BSWM_E_PARAM_INVALID);
        }
        #endif
        break;
    
      default:
        /* Do nothing */
        break;
    }
  }
}
#endif /*End of macro enable for request module */

#if (STD_ON == BSWM_COMM_ENABLED)
/*******************************************************************************
** Function Name        : BswM_ComM_CurrentMode                               **
**                                                                            **
** Service ID           : 0x0e                                                **
**                                                                            **
** Description          : Function called by ComM to indicate the current     **
**                        communication mode of a ComM channel.               **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : Network, RequestedMode                              **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The Bsw Mode manager must be initialized.           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                          BswM_ECUCPARTITION_MAIN_ComMIndicationProperty    **
**                          BswM_ECUCPARTITION_MAIN_ComMCurrentMode           **
**                        Function(s) invoked :                               **
**                          Det_ReportError                                   **
**                          PtrRuleFunction                                   **
**                          BswM_DecideDirectCall                             **
**                          BswM_EnqueueModeRequest                           **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:VG,LEVEL,CALLS [Justified:Medium] "Because of implementation of multi-partition, BswM's APIs would reach a highly complicated logic" */
FUNC(void, BSWM_CODE) BswM_ComM_CurrentMode
(NetworkHandleType Network, ComM_ModeType RequestedMode)
{
  /* Local variable */
  uint32 i;
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONST) ptrRuleId;
  BswM_RuleIdType ruleId;
  uint16 totalRuleId;
  boolean directCall;
  
  ApplicationType applicationId;
  applicationId = GetApplicationID();
  
  #if (STD_ON == BSWM_DEV_ERROR_DETECT)
  boolean FlagParam;
  FlagParam = BSWM_FALSE;
  /* Is module not initialized */
  if (BswM_InitStatus != BSWM_INITIALIZED)
  {
    /* Report to DET */
    (void)Det_ReportError(BSWM_MODULE_ID, BSWM_ZERO,
            BSWM_COMM_CURRENTMODE_SID, BSWM_E_UNINIT);
  }
  else if ((COMM_NO_COMMUNICATION != RequestedMode) &&
          (COMM_SILENT_COMMUNICATION != RequestedMode) &&
          (COMM_FULL_COMMUNICATION != RequestedMode))
  {
    /* Report to DET */
    (void)Det_ReportError(BSWM_MODULE_ID, BSWM_ZERO,
            BSWM_COMM_CURRENTMODE_SID, BSWM_E_REQ_MODE_OUT_OF_RANGE);
  }
  else
  #endif /* End of BSWM_DEV_ERROR_DETECT */
  {
    directCall = BswM_DecideDirectCall();
    switch (applicationId)
    {
      case OsApplication_Main:
        /* Module is initialized */
        if (BSWM_FALSE == directCall)
        {
          BswM_ECUCPARTITION_MAIN_EnqueueModeRequest
          (BSWM_COMM_CURRENTMODE_SID, (uint32)Network, (uint32)RequestedMode);
          
          #if (STD_ON == BSWM_DEV_ERROR_DETECT)
          /* Switch Flag PARAM to BSWM_TRUE for Det error report*/
          FlagParam = BSWM_TRUE;
          #endif
        }
        else
        {
          for (i = BSWM_ZERO; i < BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_COMM_INDICATION; i++)
          {
            if(BswM_ECUCPARTITION_MAIN_ComMIndicationProperty[i].NetworkId == Network)
            {
              #if (STD_ON == BSWM_DEV_ERROR_DETECT)
              /* Switch Flag PARAM to BSWM_TRUE for Det error report*/
              FlagParam = BSWM_TRUE;
              #endif
                              
              totalRuleId = BswM_ECUCPARTITION_MAIN_ComMIndicationProperty[i].TotalRules;
              
              /* Enter in Data Protection */
              SchM_Enter_BswM_DATA_PROTECTION();
              BswM_ECUCPARTITION_MAIN_ComMCurrentMode[i].CurrentMode = RequestedMode;
              BswM_ECUCPARTITION_MAIN_ComMCurrentMode[i].ModeValueStatus = BSWM_VALID;
              SchM_Exit_BswM_DATA_PROTECTION();
              
              ptrRuleId = BswM_ECUCPARTITION_MAIN_ComMIndicationProperty[i].PtrRuleId;
              
              for (ruleId = BSWM_ZERO; ruleId < totalRuleId; ruleId++)
              {
                /* polyspace-begin RTE:UNR [Justified:Medium] "This piece of codes might have unreachable code because of user-configuration" */
                if (BSWM_FALSE
                   == BswM_ECUCPARTITION_MAIN_RuleInitProperty[ptrRuleId[ruleId]].NestedExecutionOnly)
                {
                  /*
                   * Update Rule Evaluation Status if the Request processing is deferred
                   */
                  if (BSWM_DEFERRED ==
                          BswM_ECUCPARTITION_MAIN_ComMIndicationProperty[i].RequestProcessing)
                  {
              
                    /* Enter in Data Protection */
                    SchM_Enter_BswM_RULESTATUS_PROTECTION();
                    /* RuleStatus */
                    BswM_ECUCPARTITION_MAIN_RuleEvaluation[ptrRuleId[ruleId]].RuleStatus = BSWM_READY;
                    SchM_Exit_BswM_RULESTATUS_PROTECTION();
                  }
                  else
                  {
                    /* Invoke the rule function using PtrRuleFunction */
                    /* polyspace<RTE: COR : Not a defect : No Action Planned> Function pointer points to a valid function */
                    BswM_ECUCPARTITION_MAIN_RuleInitProperty[ptrRuleId[ruleId]].PtrRuleFunction();
                  }
                }
                /* polyspace-end RTE:UNR */
              }
            }
          }
        }
        #if (STD_ON == BSWM_DEV_ERROR_DETECT)
        if (FlagParam != BSWM_TRUE)
        {
        /* Report to DET */
        (void)Det_ReportError(BSWM_MODULE_ID, BSWM_ZERO,
                BSWM_COMM_CURRENTMODE_SID, BSWM_E_PARAM_INVALID);
        }
        #endif
        break;
    
      default:
        /* Do nothing */
        break;
    }
  }
}
#endif /*End of macro enable for request module */

#if (STD_ON == BSWM_COMM_ENABLED)
/*******************************************************************************
** Function Name        : BswM_ComM_InitiateReset                             **
**                                                                            **
** Service ID           : 0x22                                                **
**                                                                            **
** Description          : Function called by ComM to signal a shutdown.       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The Bsw Mode manager must be initialized.           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          BSWM_UNUSED                                       **
*******************************************************************************/
/* polyspace +2 CWE:1071 [Justified:Low] "This function's content might be empty because the user didn't use the corresponding features via configuration" */
FUNC(void, BSWM_CODE) BswM_ComM_InitiateReset(void)
{
  /* No request port is configured  */
}
#endif /*End of macro enable for request module */

#if (STD_ON == BSWM_COMM_ENABLED)
/*******************************************************************************
** Function Name        : BswM_ComM_CurrentPNCMode                            **
**                                                                            **
** Service ID           : 0x15                                                **
**                                                                            **
** Description          : Function called by ComM to indicate the current     **
**                        communication mode of a ComM channel.               **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : PNC, RequestedMode                                  **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The Bsw Mode manager must be initialized.           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                          BswM_ECUCPARTITION_MAIN_ComMPncIndicationProperty **
**                          BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode        **
**                          BswM_ECUCPARTITION_MAIN_ComMPncPropertyIndexMap   **
**                        Function(s) invoked :                               **
**                          Det_ReportError                                   **
**                          PtrRuleFunction                                   **
**                          BswM_DecideDirectCall                             **
**                          BswM_EnqueueModeRequest                           **
*******************************************************************************/
/* polyspace +2 CODE-METRIC:fxln [Justified:Low] "High risk of code changes: Changes have wide impact" */
/* polyspace +1 CODE-METRIC:VG,LEVEL,CALLS [Justified:Medium] "Because of implementation of multi-partition, BswM's APIs would reach a highly complicated logic" */
FUNC(void, BSWM_CODE) BswM_ComM_CurrentPNCMode
(PNCHandleType PNC, ComM_PncModeType CurrentPncMode)
{
  /* Local variable */
  uint32 PncPortId;
  uint32 PncPortEndId;
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONST) ptrRuleId;
  BswM_RuleIdType ruleId;
  uint16 totalRuleId;
  boolean directCall;
  
  ApplicationType applicationId;
  applicationId = GetApplicationID();
  
  #if (STD_ON == BSWM_DEV_ERROR_DETECT)
  boolean FlagParam;
  FlagParam = BSWM_FALSE;
  /* Is module not initialized */
  if (BswM_InitStatus != BSWM_INITIALIZED)
  {
    /* Report to DET */
    (void)Det_ReportError(BSWM_MODULE_ID, BSWM_ZERO,
            BSWM_COMM_PNC_CURRENTMODE_SID, BSWM_E_UNINIT);
  }
  else if ((COMM_PNC_REQUESTED != CurrentPncMode) &&
          (COMM_PNC_READY_SLEEP != CurrentPncMode) &&
          (COMM_PNC_PREPARE_SLEEP != CurrentPncMode) &&
          (COMM_PNC_NO_COMMUNICATION != CurrentPncMode))
  {
    /* Report to DET */
    (void)Det_ReportError(BSWM_MODULE_ID, BSWM_ZERO,
            BSWM_COMM_PNC_CURRENTMODE_SID, BSWM_E_REQ_MODE_OUT_OF_RANGE);
  }
  else
  #endif /* End of BSWM_DEV_ERROR_DETECT */
  {
    directCall = BswM_DecideDirectCall();
    switch (applicationId)
    {
      case OsApplication_Main:
        /* Module is initialized */
        if (BSWM_FALSE == directCall)
        {
          BswM_ECUCPARTITION_MAIN_EnqueueModeRequest
          (BSWM_COMM_PNC_CURRENTMODE_SID, (uint32)PNC, (uint32)CurrentPncMode);
          
          #if (STD_ON == BSWM_DEV_ERROR_DETECT)
          /* Switch Flag PARAM to BSWM_TRUE for Det error report*/
          FlagParam = BSWM_TRUE;
          #endif
        }
        else
        {
          /* polyspace-begin CWE:561,570,571 MISRA-C3:14.3,2.1 RTE:UNR DEFECT:DEAD_CODE [Justified:Medium] "This piece of codes might have unreachable code because of user-configuration" */
          if ((BSWM_ECUCPARTITION_MAIN_START_PNC_ID <= PNC) &&
                ((PNC - BSWM_ECUCPARTITION_MAIN_START_PNC_ID) < BSWM_ECUCPARTITION_MAIN_NO_OF_PNC_PROPERTY_INDEX_MAP))
          {
            /* Initialize PncPortId */
            PncPortId = BswM_ECUCPARTITION_MAIN_ComMPncPropertyIndexMap[PNC - BSWM_ECUCPARTITION_MAIN_START_PNC_ID];
            PncPortEndId = PncPortId + BSWM_ECUCPARTITION_MAIN_MAX_PNC_PORTS_PER_MRP;
          
            /* polyspace-begin CWE:561,570,571 MISRA-C3:14.3,2.1 RTE:UNR DEFECT:DEAD_CODE [Justified:Medium] "This piece of codes might have unreachable code because of user-configuration" */
            /* Validate PncPortEndId */
            if (BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_COMM_PNC_REQUEST < PncPortEndId)
            {
              PncPortEndId = BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_COMM_PNC_REQUEST;
            }
            /* polyspace-end CWE:561,570,571 MISRA-C3:14.3,2.1 RTE:UNR DEFECT:DEAD_CODE */
          
            /* polyspace-begin CWE:561,570,571 MISRA-C3:14.3,2.1 RTE:UNR DEFECT:DEAD_CODE [Justified:Medium] "This piece of codes might have unreachable code because of user-configuration" */
            if (PncPortId != BSWM_INVALID_PNC) 
            {
              for (; PncPortId < PncPortEndId; PncPortId++)
              {
                if (BswM_ECUCPARTITION_MAIN_ComMPncIndicationProperty[PncPortId].NetworkId == PNC)
                {
                  #if (STD_ON == BSWM_DEV_ERROR_DETECT)
                  /* Switch Flag PARAM to BSWM_TRUE for Det error report*/
                  FlagParam = BSWM_TRUE;
                  #endif
                                  
                  totalRuleId = BswM_ECUCPARTITION_MAIN_ComMPncIndicationProperty[PncPortId].TotalRules;
                  
                  /* Enter in Data Protection */
                  SchM_Enter_BswM_DATA_PROTECTION();
                  BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[PncPortId].CurrentMode = CurrentPncMode;
                  BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[PncPortId].ModeValueStatus = BSWM_VALID;
                  SchM_Exit_BswM_DATA_PROTECTION();
                  
                  ptrRuleId = BswM_ECUCPARTITION_MAIN_ComMPncIndicationProperty[PncPortId].PtrRuleId;
                  
                  for (ruleId = BSWM_ZERO; ruleId < totalRuleId; ruleId++)
                  {
                    /* polyspace-begin RTE:UNR [Justified:Medium] "This piece of codes might have unreachable code because of user-configuration" */
                    if (BSWM_FALSE
                       == BswM_ECUCPARTITION_MAIN_RuleInitProperty[ptrRuleId[ruleId]].NestedExecutionOnly)
                    {
                      /*
                       * Update Rule Evaluation Status if the Request processing is deferred
                       */
                      if (BSWM_DEFERRED ==
                              BswM_ECUCPARTITION_MAIN_ComMPncIndicationProperty[PncPortId].RequestProcessing)
                      {
                  
                        /* Enter in Data Protection */
                        SchM_Enter_BswM_RULESTATUS_PROTECTION();
                        /* RuleStatus */
                        BswM_ECUCPARTITION_MAIN_RuleEvaluation[ptrRuleId[ruleId]].RuleStatus = BSWM_READY;
                        SchM_Exit_BswM_RULESTATUS_PROTECTION();
                      }
                      else
                      {
                        /* Invoke the rule function using PtrRuleFunction */
                        /* polyspace<RTE: COR : Not a defect : No Action Planned> Function pointer points to a valid function */
                        BswM_ECUCPARTITION_MAIN_RuleInitProperty[ptrRuleId[ruleId]].PtrRuleFunction();
                      }
                    }
                    /* polyspace-end RTE:UNR */
                  }
                }
              }
            }
            /* polyspace-end CWE:561,570,571 MISRA-C3:14.3,2.1 RTE:UNR DEFECT:DEAD_CODE */
          }
          /* polyspace-end CWE:561,570,571 MISRA-C3:14.3,2.1 RTE:UNR DEFECT:DEAD_CODE */
        }
        #if (STD_ON == BSWM_DEV_ERROR_DETECT)
        if (FlagParam != BSWM_TRUE)
        {
        /* Report to DET */
        (void)Det_ReportError(BSWM_MODULE_ID, BSWM_ZERO,
                BSWM_COMM_PNC_CURRENTMODE_SID, BSWM_E_PARAM_INVALID);
        }
        #endif
        break;
    
      default:
        /* Do nothing */
        break;
    }
  }
}
#endif /*End of macro enable for request module */

#if (STD_ON == BSWM_DCM_ENABLED)
/*******************************************************************************
** Function Name        : BswM_Dcm_ApplicationUpdated                         **
**                                                                            **
** Service ID           : 0x14                                                **
**                                                                            **
** Description          : Function called by DCM to indicate application      **
**                        updated.                                            **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The Bsw Mode manager must be initialized.           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          BSWM_UNUSED                                       **
*******************************************************************************/
/* polyspace +2 CWE:1071 [Justified:Low] "This function's content might be empty because the user didn't use the corresponding features via configuration" */
FUNC(void, BSWM_CODE) BswM_Dcm_ApplicationUpdated(void)
{
  /* No request port is configured  */
}
#endif /*End of macro enable for request module */

#if (STD_ON == BSWM_DCM_ENABLED)
/*******************************************************************************
** Function Name        : BswM_Dcm_CommunicationMode_CurrentState             **
**                                                                            **
** Service ID           : 0x06                                                **
**                                                                            **
** Description          : Function called by DCM to request communication     **
**                        modes.                                              **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : Network, RequestedMode                              **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The Bsw Mode manager must be initialized.           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                          BswM_ECUCPARTITION_MAIN_DcmComRequestProperty     **
**                          BswM_ECUCPARTITION_MAIN_DcmReqCommunication       **
**                        Function(s) invoked :                               **
**                          Det_ReportError                                   **
**                          PtrRuleFunction                                   **
**                          BswM_DecideDirectCall                             **
**                          BswM_EnqueueModeRequest                           **
*******************************************************************************/
/* polyspace +2 CODE-METRIC:fxln [Justified:Low] "High risk of code changes: Changes have wide impact" */
/* polyspace +1 CODE-METRIC:VG,LEVEL,CALLS [Justified:Medium] "Because of implementation of multi-partition, BswM's APIs would reach a highly complicated logic" */
FUNC(void, BSWM_CODE) BswM_Dcm_CommunicationMode_CurrentState
(NetworkHandleType Network, Dcm_CommunicationModeType RequestedMode)
{
  /* Local variable */
  uint32 i;
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONST) ptrRuleId;
  BswM_RuleIdType ruleId;
  uint16 totalRuleId;
  boolean directCall;
  
  ApplicationType applicationId;
  applicationId = GetApplicationID();
  
  #if (STD_ON == BSWM_DEV_ERROR_DETECT)
  boolean FlagParam;
  FlagParam = BSWM_FALSE;
  /* Is module not initialized */
  if (BswM_InitStatus != BSWM_INITIALIZED)
  {
    /* Report to DET */
    (void)Det_ReportError(BSWM_MODULE_ID, BSWM_ZERO,
            BSWM_DCM_REQUESTCOMMUNICATIONMODE_SID, BSWM_E_UNINIT);
  }
  else if ((DCM_ENABLE_RX_TX_NORM != RequestedMode) &&
          (DCM_ENABLE_RX_DISABLE_TX_NORM != RequestedMode) &&
          (DCM_DISABLE_RX_ENABLE_TX_NORM != RequestedMode) &&
          (DCM_DISABLE_RX_TX_NORM != RequestedMode) &&
          (DCM_ENABLE_RX_TX_NM != RequestedMode) &&
          (DCM_ENABLE_RX_DISABLE_TX_NM != RequestedMode) &&
          (DCM_DISABLE_RX_ENABLE_TX_NM != RequestedMode) &&
          (DCM_DISABLE_RX_TX_NM != RequestedMode) &&
          (DCM_ENABLE_RX_TX_NORM_NM != RequestedMode) &&
          (DCM_ENABLE_RX_DISABLE_TX_NORM_NM != RequestedMode) &&
          (DCM_DISABLE_RX_ENABLE_TX_NORM_NM != RequestedMode) &&
          (DCM_DISABLE_RX_TX_NORM_NM != RequestedMode))
  {
    /* Report to DET */
    (void)Det_ReportError(BSWM_MODULE_ID, BSWM_ZERO,
            BSWM_DCM_REQUESTCOMMUNICATIONMODE_SID, BSWM_E_REQ_MODE_OUT_OF_RANGE);
  }
  else
  #endif /* End of BSWM_DEV_ERROR_DETECT */
  {
    directCall = BswM_DecideDirectCall();
    switch (applicationId)
    {
      case OsApplication_Main:
        /* Module is initialized */
        if (BSWM_FALSE == directCall)
        {
          BswM_ECUCPARTITION_MAIN_EnqueueModeRequest
          (BSWM_DCM_REQUESTCOMMUNICATIONMODE_SID, (uint32)Network, (uint32)RequestedMode);
          
          #if (STD_ON == BSWM_DEV_ERROR_DETECT)
          /* Switch Flag PARAM to BSWM_TRUE for Det error report*/
          FlagParam = BSWM_TRUE;
          #endif
        }
        else
        {
          for (i = BSWM_ZERO; i < BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_DCM_COM_REQUEST; i++)
          {
            if(BswM_ECUCPARTITION_MAIN_DcmComRequestProperty[i].NetworkId == Network)
            {
              #if (STD_ON == BSWM_DEV_ERROR_DETECT)
              /* Switch Flag PARAM to BSWM_TRUE for Det error report*/
              FlagParam = BSWM_TRUE;
              #endif
                              
              totalRuleId = BswM_ECUCPARTITION_MAIN_DcmComRequestProperty[i].TotalRules;
              
              /* Enter in Data Protection */
              SchM_Enter_BswM_DATA_PROTECTION();
              BswM_ECUCPARTITION_MAIN_DcmReqCommunication[i].RequestedMode = RequestedMode;
              BswM_ECUCPARTITION_MAIN_DcmReqCommunication[i].ModeValueStatus = BSWM_VALID;
              SchM_Exit_BswM_DATA_PROTECTION();
              
              ptrRuleId = BswM_ECUCPARTITION_MAIN_DcmComRequestProperty[i].PtrRuleId;
              
              for (ruleId = BSWM_ZERO; ruleId < totalRuleId; ruleId++)
              {
                /* polyspace-begin RTE:UNR [Justified:Medium] "This piece of codes might have unreachable code because of user-configuration" */
                if (BSWM_FALSE
                   == BswM_ECUCPARTITION_MAIN_RuleInitProperty[ptrRuleId[ruleId]].NestedExecutionOnly)
                {
                  /*
                   * Update Rule Evaluation Status if the Request processing is deferred
                   */
                  if (BSWM_DEFERRED ==
                          BswM_ECUCPARTITION_MAIN_DcmComRequestProperty[i].RequestProcessing)
                  {
              
                    /* Enter in Data Protection */
                    SchM_Enter_BswM_RULESTATUS_PROTECTION();
                    /* RuleStatus */
                    BswM_ECUCPARTITION_MAIN_RuleEvaluation[ptrRuleId[ruleId]].RuleStatus = BSWM_READY;
                    SchM_Exit_BswM_RULESTATUS_PROTECTION();
                  }
                  else
                  {
                    /* Invoke the rule function using PtrRuleFunction */
                    /* polyspace<RTE: COR : Not a defect : No Action Planned> Function pointer points to a valid function */
                    BswM_ECUCPARTITION_MAIN_RuleInitProperty[ptrRuleId[ruleId]].PtrRuleFunction();
                  }
                }
                /* polyspace-end RTE:UNR */
              }
            }
          }
        }
        #if (STD_ON == BSWM_DEV_ERROR_DETECT)
        if (FlagParam != BSWM_TRUE)
        {
        /* Report to DET */
        (void)Det_ReportError(BSWM_MODULE_ID, BSWM_ZERO,
                BSWM_DCM_REQUESTCOMMUNICATIONMODE_SID, BSWM_E_PARAM_INVALID);
        }
        #endif
        break;
    
      default:
        /* Do nothing */
        break;
    }
  }
}
#endif /*End of macro enable for request module */

#if (STD_ON == BSWM_ECUM_ENABLED)
/*******************************************************************************
** Function Name        : BswM_EcuM_CurrentState                              **
**                                                                            **
** Service ID           : 0x0f                                                **
**                                                                            **
** Description          : Function called by EcuM to indicate the current ECU **
**                        Operation Mode.                                     **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : CurrentState                                        **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The Bsw Mode manager must be initialized.           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                          BswM_ECUCPARTITION_MAIN_EcuMIndicationProperty    **
**                          BswM_ECUCPARTITION_MAIN_EcuMCurrentState          **
**                        Function(s) invoked :                               **
**                          Det_ReportError                                   **
**                          PtrRuleFunction                                   **
**                          BswM_DecideDirectCall                             **
**                          BswM_EnqueueModeRequest                           **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:VG,LEVEL,CALLS [Justified:Medium] "Because of implementation of multi-partition, BswM's APIs would reach a highly complicated logic" */
FUNC(void, BSWM_CODE) BswM_EcuM_CurrentState
(EcuM_StateType CurrentState)
{
  /* Local variable */
  uint32 i;
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONST) ptrRuleId;
  BswM_RuleIdType ruleId;
  uint16 totalRuleId;
  boolean directCall;
  
  ApplicationType applicationId;
  applicationId = GetApplicationID();
  
  #if (STD_ON == BSWM_DEV_ERROR_DETECT)
  /* Is module not initialized */
  if (BswM_InitStatus != BSWM_INITIALIZED)
  {
    /* Report to DET */
    (void)Det_ReportError(BSWM_MODULE_ID, BSWM_ZERO,
            BSWM_ECUM_CURRENTSTATE_SID, BSWM_E_UNINIT);
  }
  else if ((ECUM_STATE_STARTUP_ONE != CurrentState) &&
          (ECUM_STATE_STARTUP_TWO != CurrentState) &&
          (ECUM_STATE_WAKEUP_VALIDATION != CurrentState) &&
          (ECUM_STATE_PREP_SHUTDOWN != CurrentState) &&
          (ECUM_STATE_GO_SLEEP != CurrentState) &&
          (ECUM_STATE_GO_OFF_ONE != CurrentState) &&
          (ECUM_STATE_APP_RUN != CurrentState) &&
          (ECUM_STATE_APP_POST_RUN != CurrentState) &&
          (ECUM_STATE_SHUTDOWN != CurrentState) &&
          (ECUM_STATE_SLEEP != CurrentState) &&
          (ECUM_STATE_STARTUP != CurrentState))
  {
    /* Report to DET */
    (void)Det_ReportError(BSWM_MODULE_ID, BSWM_ZERO,
            BSWM_ECUM_CURRENTSTATE_SID, BSWM_E_REQ_MODE_OUT_OF_RANGE);
  }
  else
  #endif /* End of BSWM_DEV_ERROR_DETECT */
  {
    directCall = BswM_DecideDirectCall();
    switch (applicationId)
    {
      case OsApplication_Main:
        /* Module is initialized */
        if (BSWM_FALSE == directCall)
        {
          BswM_ECUCPARTITION_MAIN_EnqueueModeRequest
          (BSWM_ECUM_CURRENTSTATE_SID, (uint32)CurrentState, BSWM_UNUSED_PARAM);
          
        }
        else
        {
          for (i = BSWM_ZERO; i < BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_ECUM_INDICATION; i++)
          {
            totalRuleId = BswM_ECUCPARTITION_MAIN_EcuMIndicationProperty[i].TotalRules;
            
            /* Enter in Data Protection */
            SchM_Enter_BswM_DATA_PROTECTION();
            BswM_ECUCPARTITION_MAIN_EcuMCurrentState[i].CurrentState = CurrentState;
            BswM_ECUCPARTITION_MAIN_EcuMCurrentState[i].ModeValueStatus = BSWM_VALID;
            SchM_Exit_BswM_DATA_PROTECTION();
            
            ptrRuleId = BswM_ECUCPARTITION_MAIN_EcuMIndicationProperty[i].PtrRuleId;
            
            for (ruleId = BSWM_ZERO; ruleId < totalRuleId; ruleId++)
            {
              /* polyspace-begin RTE:UNR [Justified:Medium] "This piece of codes might have unreachable code because of user-configuration" */
              if (BSWM_FALSE
                 == BswM_ECUCPARTITION_MAIN_RuleInitProperty[ptrRuleId[ruleId]].NestedExecutionOnly)
              {
                /*
                 * Update Rule Evaluation Status if the Request processing is deferred
                 */
                if (BSWM_DEFERRED ==
                        BswM_ECUCPARTITION_MAIN_EcuMIndicationProperty[i].RequestProcessing)
                {
            
                  /* Enter in Data Protection */
                  SchM_Enter_BswM_RULESTATUS_PROTECTION();
                  /* RuleStatus */
                  BswM_ECUCPARTITION_MAIN_RuleEvaluation[ptrRuleId[ruleId]].RuleStatus = BSWM_READY;
                  SchM_Exit_BswM_RULESTATUS_PROTECTION();
                }
                else
                {
                  /* Invoke the rule function using PtrRuleFunction */
                  /* polyspace<RTE: COR : Not a defect : No Action Planned> Function pointer points to a valid function */
                  BswM_ECUCPARTITION_MAIN_RuleInitProperty[ptrRuleId[ruleId]].PtrRuleFunction();
                }
              }
              /* polyspace-end RTE:UNR */
            }
          }
        }
        break;
    
      default:
        /* Do nothing */
        break;
    }
  }
}
#endif /*End of macro enable for request module */

#if (STD_ON == BSWM_ECUM_ENABLED)
/*******************************************************************************
** Function Name        : BswM_EcuM_RequestedState                            **
**                                                                            **
** Service ID           : 0x23                                                **
**                                                                            **
** Description          : Function called by EcuM to indicate the current     **
**                        Status of the Run Request Protocol.                 **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : State, CurrentStatus                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The Bsw Mode manager must be initialized.           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                          BswM_ECUCPARTITION_MAIN_EcuMRunRequestProperty    **
**                          BswM_ECUCPARTITION_MAIN_EcuMRunRequestStatus      **
**                        Function(s) invoked :                               **
**                          Det_ReportError                                   **
**                          PtrRuleFunction                                   **
**                          BswM_DecideDirectCall                             **
**                          BswM_EnqueueModeRequest                           **
*******************************************************************************/
/* polyspace +2 CODE-METRIC:fxln [Justified:Low] "High risk of code changes: Changes have wide impact" */
/* polyspace +1 CODE-METRIC:VG,LEVEL,CALLS [Justified:Medium] "Because of implementation of multi-partition, BswM's APIs would reach a highly complicated logic" */
FUNC(void, BSWM_CODE) BswM_EcuM_RequestedState
(EcuM_StateType State, EcuM_RunStatusType CurrentStatus)
{
  /* Local variable */
  uint32 i;
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONST) ptrRuleId;
  BswM_RuleIdType ruleId;
  uint16 totalRuleId;
  boolean directCall;
  
  ApplicationType applicationId;
  applicationId = GetApplicationID();
  
  #if (STD_ON == BSWM_DEV_ERROR_DETECT)
  boolean FlagParam;
  FlagParam = BSWM_FALSE;
  /* Is module not initialized */
  if (BswM_InitStatus != BSWM_INITIALIZED)
  {
    /* Report to DET */
    (void)Det_ReportError(BSWM_MODULE_ID, BSWM_ZERO,
            BSWM_ECUM_REQUESTEDSTATE_SID, BSWM_E_UNINIT);
  }
  else if (((ECUM_STATE_APP_RUN != State) &&
          (ECUM_STATE_APP_POST_RUN != State)) ||
          ((ECUM_RUNSTATUS_UNKNOWN != CurrentStatus) &&
          (ECUM_RUNSTATUS_REQUESTED != CurrentStatus) &&
          (ECUM_RUNSTATUS_RELEASED != CurrentStatus)))
  {
    /* Report to DET */
    (void)Det_ReportError(BSWM_MODULE_ID, BSWM_ZERO,
            BSWM_ECUM_REQUESTEDSTATE_SID, BSWM_E_REQ_MODE_OUT_OF_RANGE);
  }
  else
  #endif /* End of BSWM_DEV_ERROR_DETECT */
  {
    directCall = BswM_DecideDirectCall();
    switch (applicationId)
    {
      case OsApplication_Main:
        /* Module is initialized */
        if (BSWM_FALSE == directCall)
        {
          BswM_ECUCPARTITION_MAIN_EnqueueModeRequest
          (BSWM_ECUM_REQUESTEDSTATE_SID, (uint32)State, (uint32)CurrentStatus);
          
          #if (STD_ON == BSWM_DEV_ERROR_DETECT)
          /* Switch Flag PARAM to BSWM_TRUE for Det error report*/
          FlagParam = BSWM_TRUE;
          #endif
        }
        else
        {
          for (i = BSWM_ZERO; i < BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_ECUM_RUN_REQUEST_INDICATION; i++)
          {
            if(BswM_ECUCPARTITION_MAIN_EcuMRunRequestProperty[i].RUNRequestIndication
               == State)
            {
              #if (STD_ON == BSWM_DEV_ERROR_DETECT)
              /* Switch Flag PARAM to BSWM_TRUE for Det error report*/
              FlagParam = BSWM_TRUE;
              #endif
                              
              totalRuleId = BswM_ECUCPARTITION_MAIN_EcuMRunRequestProperty[i].TotalRules;
              
              /* Enter in Data Protection */
              SchM_Enter_BswM_DATA_PROTECTION();
              BswM_ECUCPARTITION_MAIN_EcuMRunRequestStatus[i].CurrentStatus = CurrentStatus;
              BswM_ECUCPARTITION_MAIN_EcuMRunRequestStatus[i].ModeValueStatus = BSWM_VALID;
              SchM_Exit_BswM_DATA_PROTECTION();
              
              ptrRuleId = BswM_ECUCPARTITION_MAIN_EcuMRunRequestProperty[i].PtrRuleId;
              
              for (ruleId = BSWM_ZERO; ruleId < totalRuleId; ruleId++)
              {
                /* polyspace-begin RTE:UNR [Justified:Medium] "This piece of codes might have unreachable code because of user-configuration" */
                if (BSWM_FALSE
                   == BswM_ECUCPARTITION_MAIN_RuleInitProperty[ptrRuleId[ruleId]].NestedExecutionOnly)
                {
                  /*
                   * Update Rule Evaluation Status if the Request processing is deferred
                   */
                  if (BSWM_DEFERRED ==
                          BswM_ECUCPARTITION_MAIN_EcuMRunRequestProperty[i].RequestProcessing)
                  {
              
                    /* Enter in Data Protection */
                    SchM_Enter_BswM_RULESTATUS_PROTECTION();
                    /* RuleStatus */
                    BswM_ECUCPARTITION_MAIN_RuleEvaluation[ptrRuleId[ruleId]].RuleStatus = BSWM_READY;
                    SchM_Exit_BswM_RULESTATUS_PROTECTION();
                  }
                  else
                  {
                    /* Invoke the rule function using PtrRuleFunction */
                    /* polyspace<RTE: COR : Not a defect : No Action Planned> Function pointer points to a valid function */
                    BswM_ECUCPARTITION_MAIN_RuleInitProperty[ptrRuleId[ruleId]].PtrRuleFunction();
                  }
                }
                /* polyspace-end RTE:UNR */
              }
            }
          }
        }
        #if (STD_ON == BSWM_DEV_ERROR_DETECT)
        if (FlagParam != BSWM_TRUE)
        {
        /* Report to DET */
        (void)Det_ReportError(BSWM_MODULE_ID, BSWM_ZERO,
                BSWM_ECUM_REQUESTEDSTATE_SID, BSWM_E_PARAM_INVALID);
        }
        #endif
        break;
    
      default:
        /* Do nothing */
        break;
    }
  }
}
#endif /*End of macro enable for request module */

#if (STD_ON == BSWM_ECUM_ENABLED)
/*******************************************************************************
** Function Name        : BswM_EcuM_CurrentWakeup                             **
**                                                                            **
** Service ID           : 0x10                                                **
**                                                                            **
** Description          : Function called by EcuM to indicate the current     **
**                        state of a wakeup source.                           **
**                        state.                                              **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : source, state                                       **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The Bsw Mode manager must be initialized.           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                          BswM_ECUCPARTITION_MAIN_EcuMWakeupIndicationProperty **
**                          BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup         **
**                        Function(s) invoked :                               **
**                          Det_ReportError                                   **
**                          PtrRuleFunction                                   **
**                          BswM_DecideDirectCall                             **
**                          BswM_EnqueueModeRequest                           **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:VG,LEVEL,CALLS [Justified:Medium] "Because of implementation of multi-partition, BswM's APIs would reach a highly complicated logic" */
FUNC(void, BSWM_CODE) BswM_EcuM_CurrentWakeup
(EcuM_WakeupSourceType source, EcuM_WakeupStatusType state)
{
  /* Local variable */
  uint32 i;
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONST) ptrRuleId;
  BswM_RuleIdType ruleId;
  uint16 totalRuleId;
  boolean directCall;
  
  ApplicationType applicationId;
  applicationId = GetApplicationID();
  
  #if (STD_ON == BSWM_DEV_ERROR_DETECT)
  boolean FlagParam;
  FlagParam = BSWM_FALSE;
  /* Is module not initialized */
  if (BswM_InitStatus != BSWM_INITIALIZED)
  {
    /* Report to DET */
    (void)Det_ReportError(BSWM_MODULE_ID, BSWM_ZERO,
            BSWM_ECUM_CURRENTWAKEUP_SID, BSWM_E_UNINIT);
  }
  else if ((ECUM_WKSTATUS_EXPIRED != state) &&
          (ECUM_WKSTATUS_VALIDATED != state) &&
          (ECUM_WKSTATUS_PENDING != state) &&
          (ECUM_WKSTATUS_NONE != state))
  {
    /* Report to DET */
    (void)Det_ReportError(BSWM_MODULE_ID, BSWM_ZERO,
            BSWM_ECUM_CURRENTWAKEUP_SID, BSWM_E_REQ_MODE_OUT_OF_RANGE);
  }
  else
  #endif /* End of BSWM_DEV_ERROR_DETECT */
  {
    directCall = BswM_DecideDirectCall();
    switch (applicationId)
    {
      case OsApplication_Main:
        /* Module is initialized */
        if (BSWM_FALSE == directCall)
        {
          BswM_ECUCPARTITION_MAIN_EnqueueModeRequest
          (BSWM_ECUM_CURRENTWAKEUP_SID, (uint32)source, (uint32)state);
          
          #if (STD_ON == BSWM_DEV_ERROR_DETECT)
          /* Switch Flag PARAM to BSWM_TRUE for Det error report*/
          FlagParam = BSWM_TRUE;
          #endif
        }
        else
        {
          for (i = BSWM_ZERO; i < BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_ECUM_WAKEUP_SOURCE; i++)
          {
            if((BswM_ECUCPARTITION_MAIN_EcuMWakeupIndicationProperty[i].EcuMWakeupSourceId & source)
               == source)
            {
              #if (STD_ON == BSWM_DEV_ERROR_DETECT)
              /* Switch Flag PARAM to BSWM_TRUE for Det error report*/
              FlagParam = BSWM_TRUE;
              #endif
                              
              totalRuleId = BswM_ECUCPARTITION_MAIN_EcuMWakeupIndicationProperty[i].TotalRules;
              
              /* Enter in Data Protection */
              SchM_Enter_BswM_DATA_PROTECTION();
              BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[i].State = state;
              BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[i].ModeValueStatus = BSWM_VALID;
              SchM_Exit_BswM_DATA_PROTECTION();
              
              ptrRuleId = BswM_ECUCPARTITION_MAIN_EcuMWakeupIndicationProperty[i].PtrRuleId;
              
              for (ruleId = BSWM_ZERO; ruleId < totalRuleId; ruleId++)
              {
                /* polyspace-begin RTE:UNR [Justified:Medium] "This piece of codes might have unreachable code because of user-configuration" */
                if (BSWM_FALSE
                   == BswM_ECUCPARTITION_MAIN_RuleInitProperty[ptrRuleId[ruleId]].NestedExecutionOnly)
                {
                  /*
                   * Update Rule Evaluation Status if the Request processing is deferred
                   */
                  if (BSWM_DEFERRED ==
                          BswM_ECUCPARTITION_MAIN_EcuMWakeupIndicationProperty[i].RequestProcessing)
                  {
              
                    /* Enter in Data Protection */
                    SchM_Enter_BswM_RULESTATUS_PROTECTION();
                    /* RuleStatus */
                    BswM_ECUCPARTITION_MAIN_RuleEvaluation[ptrRuleId[ruleId]].RuleStatus = BSWM_READY;
                    SchM_Exit_BswM_RULESTATUS_PROTECTION();
                  }
                  else
                  {
                    /* Invoke the rule function using PtrRuleFunction */
                    /* polyspace<RTE: COR : Not a defect : No Action Planned> Function pointer points to a valid function */
                    BswM_ECUCPARTITION_MAIN_RuleInitProperty[ptrRuleId[ruleId]].PtrRuleFunction();
                  }
                }
                /* polyspace-end RTE:UNR */
              }
            }
          }
        }
        #if (STD_ON == BSWM_DEV_ERROR_DETECT)
        if (FlagParam != BSWM_TRUE)
        {
        /* Report to DET */
        (void)Det_ReportError(BSWM_MODULE_ID, BSWM_ZERO,
                BSWM_ECUM_CURRENTWAKEUP_SID, BSWM_E_PARAM_INVALID);
        }
        #endif
        break;
    
      default:
        /* Do nothing */
        break;
    }
  }
}
#endif /*End of macro enable for request module */

#if (STD_ON == BSWM_ETHIF_ENABLED)
/*******************************************************************************
** Function Name        : BswM_EthIf_PortGroupLinkStateChg                    **
**                                                                            **
** Service ID           : 0x26                                                **
**                                                                            **
** Description          : Function called by EthIf to indicate the link state **
**                        change of a certain Ethernet switch port group.     **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : PortGroupIdx, PortGroupState                        **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The Bsw Mode manager must be initialized.           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          BSWM_UNUSED                                       **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_EthIf_PortGroupLinkStateChg
(EthIf_SwitchPortGroupIdxType PortGroupIdx, EthTrcv_LinkStateType PortGroupState)
{
  /* No request port is configured  */
  BSWM_UNUSED(PortGroupIdx);
  BSWM_UNUSED(PortGroupState);
}
#endif /*End of macro enable for request module */

#if (STD_ON == BSWM_ETHSM_ENABLED)
/*******************************************************************************
** Function Name        : BswM_EthSM_CurrentState                             **
**                                                                            **
** Service ID           : 0x0d                                                **
**                                                                            **
** Description          : Function called by EthSM to indicate its current    **
**                        state.                                              **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : Network, CurrentState                               **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The Bsw Mode manager must be initialized.           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          BSWM_UNUSED                                       **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_EthSM_CurrentState
(NetworkHandleType Network, EthSM_NetworkModeStateType CurrentState)
{
  /* No request port is configured  */
  BSWM_UNUSED(Network);
  BSWM_UNUSED(CurrentState);
}
#endif /*End of macro enable for request module */

#if (STD_ON == BSWM_GENERIC_REQUEST_ENABLED)
/*******************************************************************************
** Function Name        : BswM_RequestMode                                    **
**                                                                            **
** Service ID           : 0x02                                                **
**                                                                            **
** Description          : Generic function call to request modes. This        **
**                        function shall only be used by other BSW modules    **
**                        that does not have a specific mode request          **
**                        interface.                                          **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : requesting_user, requested_mode                     **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The Bsw Mode manager must be initialized.           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                          BswM_ECUCPARTITION_MAIN_GenericRequestProperty    **
**                          BswM_ECUCPARTITION_MAIN_GenericCurrentState       **
**                        Function(s) invoked :                               **
**                          Det_ReportError                                   **
**                          PtrRuleFunction                                   **
**                          BswM_DecideDirectCall                             **
**                          BswM_EnqueueModeRequest                           **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:VG,LEVEL,CALLS [Justified:Medium] "Because of implementation of multi-partition, BswM's APIs would reach a highly complicated logic" */
FUNC(void, BSWM_CODE) BswM_RequestMode
(BswM_UserType requesting_user, BswM_ModeType requested_mode)
{
  /* Local variable */
  uint32 i;
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONST) ptrRuleId;
  BswM_RuleIdType ruleId;
  uint16 totalRuleId;
  boolean directCall;
  
  ApplicationType applicationId;
  applicationId = GetApplicationID();
  
  #if (STD_ON == BSWM_DEV_ERROR_DETECT)
  boolean FlagUser;
  FlagUser = BSWM_FALSE;
  /* Is module not initialized */
  if (BswM_InitStatus != BSWM_INITIALIZED)
  {
    /* Report to DET */
    (void)Det_ReportError(BSWM_MODULE_ID, BSWM_ZERO,
            BSWM_GENERIC_CURRENTSTATE_SID, BSWM_E_UNINIT);
  }
  else
  #endif /* End of BSWM_DEV_ERROR_DETECT */
  {
    directCall = BswM_DecideDirectCall();
    switch (applicationId)
    {
      case OsApplication_Main:
        /* Module is initialized */
        if (BSWM_FALSE == directCall)
        {
          BswM_ECUCPARTITION_MAIN_EnqueueModeRequest
          (BSWM_GENERIC_CURRENTSTATE_SID, (uint32)requesting_user, (uint32)requested_mode);
          #if (STD_ON == BSWM_DEV_ERROR_DETECT)
          /* Switch Flag User to BSWM_TRUE for Det error report*/
          FlagUser = BSWM_TRUE;
          #endif
          
        }
        else
        {
          for (i = BSWM_ZERO; i < BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_GENERIC_REQUEST; i++)
          {
            if(BswM_ECUCPARTITION_MAIN_GenericRequestProperty[i].ModeRequesterId
               == requesting_user)
            {
              #if (STD_ON == BSWM_DEV_ERROR_DETECT)
              /* Switch Flag User to BSWM_TRUE for Det error report*/
              FlagUser = BSWM_TRUE;
              #endif
              totalRuleId = BswM_ECUCPARTITION_MAIN_GenericRequestProperty[i].TotalRules;
              
              /* Enter in Data Protection */
              SchM_Enter_BswM_DATA_PROTECTION();
              BswM_ECUCPARTITION_MAIN_GenericCurrentState[i].RequestedState = requested_mode;
              BswM_ECUCPARTITION_MAIN_GenericCurrentState[i].ModeValueStatus = BSWM_VALID;
              SchM_Exit_BswM_DATA_PROTECTION();
              
              ptrRuleId = BswM_ECUCPARTITION_MAIN_GenericRequestProperty[i].PtrRuleId;
              
              for (ruleId = BSWM_ZERO; ruleId < totalRuleId; ruleId++)
              {
                /* polyspace-begin RTE:UNR [Justified:Medium] "This piece of codes might have unreachable code because of user-configuration" */
                if (BSWM_FALSE
                   == BswM_ECUCPARTITION_MAIN_RuleInitProperty[ptrRuleId[ruleId]].NestedExecutionOnly)
                {
                  /*
                   * Update Rule Evaluation Status if the Request processing is deferred
                   */
                  if (BSWM_DEFERRED ==
                          BswM_ECUCPARTITION_MAIN_GenericRequestProperty[i].RequestProcessing)
                  {
              
                    /* Enter in Data Protection */
                    SchM_Enter_BswM_RULESTATUS_PROTECTION();
                    /* RuleStatus */
                    BswM_ECUCPARTITION_MAIN_RuleEvaluation[ptrRuleId[ruleId]].RuleStatus = BSWM_READY;
                    SchM_Exit_BswM_RULESTATUS_PROTECTION();
                  }
                  else
                  {
                    /* Invoke the rule function using PtrRuleFunction */
                    /* polyspace<RTE: COR : Not a defect : No Action Planned> Function pointer points to a valid function */
                    BswM_ECUCPARTITION_MAIN_RuleInitProperty[ptrRuleId[ruleId]].PtrRuleFunction();
                  }
                }
                /* polyspace-end RTE:UNR */
              }
            }
          }
        }
        #if (STD_ON == BSWM_DEV_ERROR_DETECT)
        /* Is user in range */
        if (FlagUser != BSWM_TRUE)
        {
          /* Report to DET */
          (void)Det_ReportError(BSWM_MODULE_ID, BSWM_ZERO,
                  BSWM_GENERIC_CURRENTSTATE_SID, BSWM_E_REQ_USER_OUT_OF_RANGE);
        }
        #endif
        break;
    
      default:
        /* Do nothing */
        break;
    }
  }
}
#endif /*End of macro enable for request module */

#if (STD_ON == BSWM_J1939DCM_ENABLED)
/*******************************************************************************
** Function Name        : BswM_J1939DcmBroadcastStatus                        **
**                                                                            **
** Service ID           : 0x1B                                                **
**                                                                            **
** Description          : This API tells the BswM the desired communication   **
**                        status of the available networks. The status will   **
**                        typically be activated via COM I-PDU group switches.**
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : NetworkMask                                         **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The Bsw Mode manager must be initialized.           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          BSWM_UNUSED                                       **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_J1939DcmBroadcastStatus
(uint16 NetworkMask)
{
  /* No request port is configured  */
  BSWM_UNUSED(NetworkMask);
}
#endif /*End of macro enable for request module */

#if (STD_ON == BSWM_J1939NM_ENABLED)
/*******************************************************************************
** Function Name        : BswM_J1939Nm_StateChangeNotification                **
**                                                                            **
** Service ID           : 0x18                                                **
**                                                                            **
** Description          : Notification of current J1939Nm state after state   **
**                        changes.                                            **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : Network, Node, NmState                              **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    :                                                     **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The Bsw Mode manager must be initialized.           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          BSWM_UNUSED                                       **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_J1939Nm_StateChangeNotification
(NetworkHandleType Network, uint8 Node, Nm_StateType NmState)
{
  /* No request port is configured  */
  BSWM_UNUSED(Network);
  BSWM_UNUSED(Node);
  BSWM_UNUSED(NmState);
}
#endif /*End of macro enable for request module */

#if (STD_ON == BSWM_LINTP_ENABLED)
/*******************************************************************************
** Function Name        : BswM_LinTp_RequestMode                              **
**                                                                            **
** Service ID           : 0x0b                                                **
**                                                                            **
** Description          : Function called by LinTP to request a mode for the  **
**                        corresponding LIN channel. The LinTp_Mode mainly    **
**                        correlates to the LIN schedule table that should    **
**                        be used.                                            **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : Network, LinTpRequestedMode                         **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The Bsw Mode manager must be initialized.           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          BSWM_UNUSED                                       **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_LinTp_RequestMode
(NetworkHandleType Network, LinTp_Mode LinTpRequestedMode)
{
  /* No request port is configured  */
  BSWM_UNUSED(Network);
  BSWM_UNUSED(LinTpRequestedMode);
}
#endif /*End of macro enable for request module */

#if (STD_ON == BSWM_LINSM_ENABLED)
/*******************************************************************************
** Function Name        : BswM_LinSM_CurrentSchedule                          **
**                                                                            **
** Service ID           : 0x0a                                                **
**                                                                            **
** Description          : Function called by LinSM to indicate the currently  **
**                        active schedule table for a specific LIN channel.   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : Network, CurrentSchedule                            **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The Bsw Mode manager must be initialized.           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          BSWM_UNUSED                                       **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_LinSM_CurrentSchedule
(NetworkHandleType Network, LinIf_SchHandleType CurrentSchedule)
{
  /* No request port is configured  */
  BSWM_UNUSED(Network);
  BSWM_UNUSED(CurrentSchedule);
}
#endif /*End of macro enable for request module */

#if (STD_ON == BSWM_LINSM_ENABLED)
/*******************************************************************************
** Function Name        : BswM_LinSM_CurrentState                             **
**                                                                            **
** Service ID           : 0x09                                                **
**                                                                            **
** Description          : Function called by LinSM to indicate its current    **
**                        state.                                              **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : Network, CurrentState                               **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The Bsw Mode manager must be initialized.           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          BSWM_UNUSED                                       **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_LinSM_CurrentState
(NetworkHandleType Network, LinSM_ModeType CurrentState)
{
  /* No request port is configured  */
  BSWM_UNUSED(Network);
  BSWM_UNUSED(CurrentState);
}
#endif /*End of macro enable for request module */

#if (STD_ON == BSWM_NM_ENABLED)
/*******************************************************************************
** Function Name        : BswM_Nm_CarWakeUpIndication                         **
**                                                                            **
** Service ID           : 0x24                                                **
**                                                                            **
** Description          : Function called by Nm to indicate a CarWakeup.      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : Network                                             **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The Bsw Mode manager must be initialized.           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          BSWM_UNUSED                                       **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_Nm_CarWakeUpIndication
(NetworkHandleType Network)
{
  /* No request port is configured  */
  BSWM_UNUSED(Network);
}
#endif /*End of macro enable for request module */

#if (STD_ON == BSWM_NVM_ENABLED)
/*******************************************************************************
** Function Name        : BswM_NvM_CurrentBlockMode                           **
**                                                                            **
** Service ID           : 0x16                                                **
**                                                                            **
** Description          : Function called by NvM to indicate the current      **
**                        block mode of an NvM block.                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : Block, CurrentBlockMode                             **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The Bsw Mode manager must be initialized.           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          BSWM_UNUSED                                       **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_NvM_CurrentBlockMode
(NvM_BlockIdType Block, NvM_RequestResultType CurrentBlockMode)
{
  /* No request port is configured  */
  BSWM_UNUSED(Block);
  BSWM_UNUSED(CurrentBlockMode);
}
#endif /*End of macro enable for request module */

#if (STD_ON == BSWM_NVM_ENABLED)
/*******************************************************************************
** Function Name        : BswM_NvM_CurrentJobMode                             **
**                                                                            **
** Service ID           : 0x17                                                **
**                                                                            **
** Description          : Function called by NvM to inform the BswM about     **
**                        the current state of a multi block job.             **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : MultiBlockRequest, CurrentJobMode                   **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The Bsw Mode manager must be initialized.           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                          BswM_ECUCPARTITION_MAIN_NvMJobModeIndicationProperty **
**                          BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode         **
**                        Function(s) invoked :                               **
**                          Det_ReportError                                   **
**                          PtrRuleFunction                                   **
**                          BswM_DecideDirectCall                             **
**                          BswM_EnqueueModeRequest                           **
*******************************************************************************/
/* polyspace +2 CODE-METRIC:fxln [Justified:Low] "High risk of code changes: Changes have wide impact" */
/* polyspace +1 CODE-METRIC:VG,LEVEL,CALLS [Justified:Medium] "Because of implementation of multi-partition, BswM's APIs would reach a highly complicated logic" */
FUNC(void, BSWM_CODE) BswM_NvM_CurrentJobMode
(NvM_MultiBlockRequestType MultiBlockRequest, NvM_RequestResultType CurrentJobMode)
{
  /* Local variable */
  uint32 i;
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONST) ptrRuleId;
  BswM_RuleIdType ruleId;
  uint16 totalRuleId;
  boolean directCall;
  
  ApplicationType applicationId;
  applicationId = GetApplicationID();
  
  #if (STD_ON == BSWM_DEV_ERROR_DETECT)
  boolean FlagParam;
  FlagParam = BSWM_FALSE;
  /* Is module not initialized */
  if (BswM_InitStatus != BSWM_INITIALIZED)
  {
    /* Report to DET */
    (void)Det_ReportError(BSWM_MODULE_ID, BSWM_ZERO,
            BSWM_NVM_CURRENT_JOB_SID, BSWM_E_UNINIT);
  }
  else if ((NVM_READ_ALL != MultiBlockRequest) &&
          (NVM_WRITE_ALL != MultiBlockRequest) &&
          (NVM_VALIDATE_ALL != MultiBlockRequest) &&
          (NVM_FIRST_INIT_ALL != MultiBlockRequest) &&
          (NVM_CANCEL_WRITE_ALL != MultiBlockRequest))
  {
    /* Report to DET */
    (void)Det_ReportError(BSWM_MODULE_ID, BSWM_ZERO,
            BSWM_NVM_CURRENT_JOB_SID, BSWM_E_REQ_MODE_OUT_OF_RANGE);
  }
  else
  #endif /* End of BSWM_DEV_ERROR_DETECT */
  {
    directCall = BswM_DecideDirectCall();
    switch (applicationId)
    {
      case OsApplication_Main:
        /* Module is initialized */
        if (BSWM_FALSE == directCall)
        {
          BswM_ECUCPARTITION_MAIN_EnqueueModeRequest
          (BSWM_NVM_CURRENT_JOB_SID, (uint32)MultiBlockRequest, (uint32)CurrentJobMode);
          
          #if (STD_ON == BSWM_DEV_ERROR_DETECT)
          /* Switch Flag PARAM to BSWM_TRUE for Det error report*/
          FlagParam = BSWM_TRUE;
          #endif
        }
        else
        {
          for (i = BSWM_ZERO; i < BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_NVM_CURRENT_JOB_MODE; i++)
          {
            if(BswM_ECUCPARTITION_MAIN_NvMJobModeIndicationProperty[i].MultiBlockRequest
               == MultiBlockRequest)
            {
              #if (STD_ON == BSWM_DEV_ERROR_DETECT)
              /* Switch Flag PARAM to BSWM_TRUE for Det error report*/
              FlagParam = BSWM_TRUE;
              #endif
                              
              totalRuleId = BswM_ECUCPARTITION_MAIN_NvMJobModeIndicationProperty[i].TotalRules;
              
              /* Enter in Data Protection */
              SchM_Enter_BswM_DATA_PROTECTION();
              BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[i].CurrentJobMode = CurrentJobMode;
              BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[i].ModeValueStatus = BSWM_VALID;
              SchM_Exit_BswM_DATA_PROTECTION();
              
              ptrRuleId = BswM_ECUCPARTITION_MAIN_NvMJobModeIndicationProperty[i].PtrRuleId;
              
              for (ruleId = BSWM_ZERO; ruleId < totalRuleId; ruleId++)
              {
                /* polyspace-begin RTE:UNR [Justified:Medium] "This piece of codes might have unreachable code because of user-configuration" */
                if (BSWM_FALSE
                   == BswM_ECUCPARTITION_MAIN_RuleInitProperty[ptrRuleId[ruleId]].NestedExecutionOnly)
                {
                  /*
                   * Update Rule Evaluation Status if the Request processing is deferred
                   */
                  if (BSWM_DEFERRED ==
                          BswM_ECUCPARTITION_MAIN_NvMJobModeIndicationProperty[i].RequestProcessing)
                  {
              
                    /* Enter in Data Protection */
                    SchM_Enter_BswM_RULESTATUS_PROTECTION();
                    /* RuleStatus */
                    BswM_ECUCPARTITION_MAIN_RuleEvaluation[ptrRuleId[ruleId]].RuleStatus = BSWM_READY;
                    SchM_Exit_BswM_RULESTATUS_PROTECTION();
                  }
                  else
                  {
                    /* Invoke the rule function using PtrRuleFunction */
                    /* polyspace<RTE: COR : Not a defect : No Action Planned> Function pointer points to a valid function */
                    BswM_ECUCPARTITION_MAIN_RuleInitProperty[ptrRuleId[ruleId]].PtrRuleFunction();
                  }
                }
                /* polyspace-end RTE:UNR */
              }
            }
          }
        }
        #if (STD_ON == BSWM_DEV_ERROR_DETECT)
        if (FlagParam != BSWM_TRUE)
        {
        /* Report to DET */
        (void)Det_ReportError(BSWM_MODULE_ID, BSWM_ZERO,
                BSWM_NVM_CURRENT_JOB_SID, BSWM_E_PARAM_INVALID);
        }
        #endif
        break;
    
      default:
        /* Do nothing */
        break;
    }
  }
}
#endif /*End of macro enable for request module */

#if (STD_ON == BSWM_SD_ENABLED)
/*******************************************************************************
** Function Name        : BswM_Sd_ClientServiceCurrentState                   **
**                                                                            **
** Service ID           : 0x1f                                                **
**                                                                            **
** Description          : Function called by Service Discovery to indicate    **
**                        current state of the Client Service (available/down)**
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : SdClientServiceHandleId, CurrentClientState         **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The Bsw Mode manager must be initialized.           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          BSWM_UNUSED                                       **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_Sd_ClientServiceCurrentState
(uint16 SdClientServiceHandleId, Sd_ClientServiceCurrentStateType CurrentClientState)
{
  /* No request port is configured  */
  BSWM_UNUSED(SdClientServiceHandleId);
  BSWM_UNUSED(CurrentClientState);
}
#endif /*End of macro enable for request module */

#if (STD_ON == BSWM_SD_ENABLED)
/*******************************************************************************
** Function Name        : BswM_Sd_ConsumedEventGroupCurrentState              **
**                                                                            **
** Service ID           : 0x21                                                **
**                                                                            **
** Description          : Function called by Service Discovery to indicate    **
**                        current status of the Consumed Eventgroup           **
**                        (available/down).                                   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : SdConsumedEventGroupHandleId,                       **
**                        ConsumedEventGroupState                             **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The Bsw Mode manager must be initialized.           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          BSWM_UNUSED                                       **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_Sd_ConsumedEventGroupCurrentState
(uint16 SdConsumedEventGroupHandleId, Sd_ConsumedEventGroupCurrentStateType ConsumedEventGroupState)
{
  /* No request port is configured  */
  BSWM_UNUSED(SdConsumedEventGroupHandleId);
  BSWM_UNUSED(ConsumedEventGroupState);
}
#endif /*End of macro enable for request module */

#if (STD_ON == BSWM_SD_ENABLED)
/*******************************************************************************
** Function Name        : BswM_Sd_EventHandlerCurrentState                    **
**                                                                            **
** Service ID           : 0x20                                                **
**                                                                            **
** Description          : Function called by Service Discovery to indicate    **
**                        current status of the EventHandler                  **
**                        (requested/released).                               **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : SdEventHandlerHandleId, EventHandlerStatus          **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The Bsw Mode manager must be initialized.           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          BSWM_UNUSED                                       **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_Sd_EventHandlerCurrentState
(uint16 SdEventHandlerHandleId, Sd_EventHandlerCurrentStateType EventHandlerStatus)
{
  /* No request port is configured  */
  BSWM_UNUSED(SdEventHandlerHandleId);
  BSWM_UNUSED(EventHandlerStatus);
}
#endif /*End of macro enable for request module */

#if (STD_ON == BSWM_WDGM_ENABLED)
/*******************************************************************************
** Function Name        : BswM_WdgM_RequestPartitionReset                     **
**                                                                            **
** Service ID           : 0x11                                                **
**                                                                            **
** Description          : Function called by WdgM to request a partition reset**
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : Application                                         **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The Bsw Mode manager must be initialized.           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          BSWM_UNUSED                                       **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_WdgM_RequestPartitionReset
(ApplicationType Application)
{
  /* No request port is configured  */
  BSWM_UNUSED(Application);
}
#endif /*End of macro enable for request module */



/*******************************************************************************
** Function Name        : BswM_Deinit                                         **
**                                                                            **
** Service ID           : 0x04                                                **
**                                                                            **
** Description          : De-initializes the BSW Mode Manager.                **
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
**                          BswM_InitStatus                                   **
**                        Function(s) invoked :                               **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_Deinit(void)
{
  /* Setting BswM_InitStatus flag to Unint */
  BswM_InitStatus = BSWM_UNINITIALIZED;
}

#define BSWM_COMMON_STOP_SEC_CODE
#include "BswM_MemMap.h"


#define BSWM_ECUCPARTITION_MAIN_START_SEC_CODE
#include "BswM_MemMap.h"
/*******************************************************************************
** Function Name        : BswM_ECUCPARTITION_MAIN_BswModeNotification_Init      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This is initializes function for Request Port.      **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_ECUCPARTITION_MAIN_BswModeNotification_Init(void)
{
  /* Definition of local variable */
  uint32 i;
  BswM_RuleIdType ruleId;
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONST) ptrRuleId;
  uint16 totalRuleId;
  
  for (i = BSWM_ZERO; i < BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_BSW_MODE_NOTIFICATION; i++)
  {
    totalRuleId = BswM_ECUCPARTITION_MAIN_BswModeNotificationProperty[i].TotalRules;
    /* Initialize previous evaluation result of a rule */
    ptrRuleId = BswM_ECUCPARTITION_MAIN_BswModeNotificationProperty[i].PtrRuleId;
    
    for (ruleId = BSWM_ZERO; ruleId < totalRuleId; ruleId++)
    {
      BswM_ECUCPARTITION_MAIN_InitializeRulePreviousResult(ptrRuleId[ruleId]);
    }
    
    /* Update Current State with configured initial value */
    BswM_ECUCPARTITION_MAIN_BswModeNotification[i].CurrentMode = 
        BswM_ECUCPARTITION_MAIN_BswModeNotificationProperty[i].ModeInitValue;
    
    /* Update Current State status as VALID */
    BswM_ECUCPARTITION_MAIN_BswModeNotification[i].ModeValueStatus = BSWM_VALID;
  }
}
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_ECUCPARTITION_MAIN_START_SEC_CODE
#include "BswM_MemMap.h"
/*******************************************************************************
** Function Name        : BswM_ECUCPARTITION_MAIN_CanSMIndication_Init        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This is initializes function for Request Port.      **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_ECUCPARTITION_MAIN_CanSMIndication_Init(void)
{
  /* Definition of local variable */
  uint32 i;
  BswM_RuleIdType ruleId;
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONST) ptrRuleId;
  uint16 totalRuleId;
  
  for (i = BSWM_ZERO; i < BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_CANSM_INDICATION; i++)
  {
    totalRuleId = BswM_ECUCPARTITION_MAIN_CanSMIndicationProperty[i].TotalRules;
    /* Initialize previous evaluation result of a rule */
    ptrRuleId = BswM_ECUCPARTITION_MAIN_CanSMIndicationProperty[i].PtrRuleId;
    
    for (ruleId = BSWM_ZERO; ruleId < totalRuleId; ruleId++)
    {
      BswM_ECUCPARTITION_MAIN_InitializeRulePreviousResult(ptrRuleId[ruleId]);
    }
    
    /* Update Current State with configured initial value */
    BswM_ECUCPARTITION_MAIN_CanSMCurrentState[i].CurrentState = 
        BswM_ECUCPARTITION_MAIN_CanSMIndicationProperty[i].ModeInitValue;
    
    /* Update Current State status as VALID */
    BswM_ECUCPARTITION_MAIN_CanSMCurrentState[i].ModeValueStatus = BSWM_VALID;
  }
}
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_ECUCPARTITION_MAIN_START_SEC_CODE
#include "BswM_MemMap.h"
/*******************************************************************************
** Function Name        : BswM_ECUCPARTITION_MAIN_ComMIndication_Init         **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This is initializes function for Request Port.      **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_ECUCPARTITION_MAIN_ComMIndication_Init(void)
{
  /* Definition of local variable */
  uint32 i;
  BswM_RuleIdType ruleId;
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONST) ptrRuleId;
  uint16 totalRuleId;
  
  for (i = BSWM_ZERO; i < BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_COMM_INDICATION; i++)
  {
    totalRuleId = BswM_ECUCPARTITION_MAIN_ComMIndicationProperty[i].TotalRules;
    /* Initialize previous evaluation result of a rule */
    ptrRuleId = BswM_ECUCPARTITION_MAIN_ComMIndicationProperty[i].PtrRuleId;
    
    for (ruleId = BSWM_ZERO; ruleId < totalRuleId; ruleId++)
    {
      BswM_ECUCPARTITION_MAIN_InitializeRulePreviousResult(ptrRuleId[ruleId]);
    }
    
    /* Update Current State with configured initial value */
    BswM_ECUCPARTITION_MAIN_ComMCurrentMode[i].CurrentMode = 
        BswM_ECUCPARTITION_MAIN_ComMIndicationProperty[i].ModeInitValue;
    
    /* Update Current State status as VALID */
    BswM_ECUCPARTITION_MAIN_ComMCurrentMode[i].ModeValueStatus = BSWM_VALID;
  }
}
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_ECUCPARTITION_MAIN_START_SEC_CODE
#include "BswM_MemMap.h"
/*******************************************************************************
** Function Name        : BswM_ECUCPARTITION_MAIN_ComMPncRequest_Init         **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This is initializes function for Request Port.      **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_ECUCPARTITION_MAIN_ComMPncRequest_Init(void)
{
  /* Definition of local variable */
  uint32 i;
  BswM_RuleIdType ruleId;
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONST) ptrRuleId;
  uint16 totalRuleId;
  
  for (i = BSWM_ZERO; i < BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_COMM_PNC_REQUEST; i++)
  {
    totalRuleId = BswM_ECUCPARTITION_MAIN_ComMPncIndicationProperty[i].TotalRules;
    /* Initialize previous evaluation result of a rule */
    ptrRuleId = BswM_ECUCPARTITION_MAIN_ComMPncIndicationProperty[i].PtrRuleId;
    
    for (ruleId = BSWM_ZERO; ruleId < totalRuleId; ruleId++)
    {
      BswM_ECUCPARTITION_MAIN_InitializeRulePreviousResult(ptrRuleId[ruleId]);
    }
    
    /* Update Current State with configured initial value */
    BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[i].CurrentMode = 
        BswM_ECUCPARTITION_MAIN_ComMPncIndicationProperty[i].ModeInitValue;
    
    /* Update Current State status as VALID */
    BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[i].ModeValueStatus = BSWM_VALID;
  }
}
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_ECUCPARTITION_MAIN_START_SEC_CODE
#include "BswM_MemMap.h"
/*******************************************************************************
** Function Name        : BswM_ECUCPARTITION_MAIN_DcmComModeRequest_Init      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This is initializes function for Request Port.      **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_ECUCPARTITION_MAIN_DcmComModeRequest_Init(void)
{
  /* Definition of local variable */
  uint32 i;
  BswM_RuleIdType ruleId;
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONST) ptrRuleId;
  uint16 totalRuleId;
  
  for (i = BSWM_ZERO; i < BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_DCM_COM_REQUEST; i++)
  {
    totalRuleId = BswM_ECUCPARTITION_MAIN_DcmComRequestProperty[i].TotalRules;
    /* Initialize previous evaluation result of a rule */
    ptrRuleId = BswM_ECUCPARTITION_MAIN_DcmComRequestProperty[i].PtrRuleId;
    
    for (ruleId = BSWM_ZERO; ruleId < totalRuleId; ruleId++)
    {
      BswM_ECUCPARTITION_MAIN_InitializeRulePreviousResult(ptrRuleId[ruleId]);
    }
    
    /* Update Current State with configured initial value */
    BswM_ECUCPARTITION_MAIN_DcmReqCommunication[i].RequestedMode = 
        BswM_ECUCPARTITION_MAIN_DcmComRequestProperty[i].ModeInitValue;
    
    /* Update Current State status as VALID */
    BswM_ECUCPARTITION_MAIN_DcmReqCommunication[i].ModeValueStatus = BSWM_VALID;
  }
}
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_ECUCPARTITION_MAIN_START_SEC_CODE
#include "BswM_MemMap.h"
/*******************************************************************************
** Function Name        : BswM_ECUCPARTITION_MAIN_EcuMIndication_Init         **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This is initializes function for Request Port.      **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_ECUCPARTITION_MAIN_EcuMIndication_Init(void)
{
  /* Definition of local variable */
  uint32 i;
  BswM_RuleIdType ruleId;
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONST) ptrRuleId;
  uint16 totalRuleId;
  
  for (i = BSWM_ZERO; i < BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_ECUM_INDICATION; i++)
  {
    totalRuleId = BswM_ECUCPARTITION_MAIN_EcuMIndicationProperty[i].TotalRules;
    /* Initialize previous evaluation result of a rule */
    ptrRuleId = BswM_ECUCPARTITION_MAIN_EcuMIndicationProperty[i].PtrRuleId;
    
    for (ruleId = BSWM_ZERO; ruleId < totalRuleId; ruleId++)
    {
      BswM_ECUCPARTITION_MAIN_InitializeRulePreviousResult(ptrRuleId[ruleId]);
    }
    
    /* Update Current State with configured initial value */
    BswM_ECUCPARTITION_MAIN_EcuMCurrentState[i].CurrentState = 
        BswM_ECUCPARTITION_MAIN_EcuMIndicationProperty[i].ModeInitValue;
    
    /* Update Current State status as VALID */
    BswM_ECUCPARTITION_MAIN_EcuMCurrentState[i].ModeValueStatus = BSWM_VALID;
  }
}
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_ECUCPARTITION_MAIN_START_SEC_CODE
#include "BswM_MemMap.h"
/*******************************************************************************
** Function Name        : BswM_ECUCPARTITION_MAIN_EcuMRunRequestIndication_Init      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This is initializes function for Request Port.      **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_ECUCPARTITION_MAIN_EcuMRunRequestIndication_Init(void)
{
  /* Definition of local variable */
  uint32 i;
  BswM_RuleIdType ruleId;
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONST) ptrRuleId;
  uint16 totalRuleId;
  
  for (i = BSWM_ZERO; i < BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_ECUM_RUN_REQUEST_INDICATION; i++)
  {
    totalRuleId = BswM_ECUCPARTITION_MAIN_EcuMRunRequestProperty[i].TotalRules;
    /* Initialize previous evaluation result of a rule */
    ptrRuleId = BswM_ECUCPARTITION_MAIN_EcuMRunRequestProperty[i].PtrRuleId;
    
    for (ruleId = BSWM_ZERO; ruleId < totalRuleId; ruleId++)
    {
      BswM_ECUCPARTITION_MAIN_InitializeRulePreviousResult(ptrRuleId[ruleId]);
    }
    
    /* Update Current State with configured initial value */
    BswM_ECUCPARTITION_MAIN_EcuMRunRequestStatus[i].CurrentStatus = 
        BswM_ECUCPARTITION_MAIN_EcuMRunRequestProperty[i].ModeInitValue;
    
    /* Update Current State status as VALID */
    BswM_ECUCPARTITION_MAIN_EcuMRunRequestStatus[i].ModeValueStatus = BSWM_VALID;
  }
}
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_ECUCPARTITION_MAIN_START_SEC_CODE
#include "BswM_MemMap.h"
/*******************************************************************************
** Function Name        : BswM_ECUCPARTITION_MAIN_EcuMWakeupSource_Init       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This is initializes function for Request Port.      **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_ECUCPARTITION_MAIN_EcuMWakeupSource_Init(void)
{
  /* Definition of local variable */
  uint32 i;
  BswM_RuleIdType ruleId;
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONST) ptrRuleId;
  uint16 totalRuleId;
  
  for (i = BSWM_ZERO; i < BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_ECUM_WAKEUP_SOURCE; i++)
  {
    totalRuleId = BswM_ECUCPARTITION_MAIN_EcuMWakeupIndicationProperty[i].TotalRules;
    /* Initialize previous evaluation result of a rule */
    ptrRuleId = BswM_ECUCPARTITION_MAIN_EcuMWakeupIndicationProperty[i].PtrRuleId;
    
    for (ruleId = BSWM_ZERO; ruleId < totalRuleId; ruleId++)
    {
      BswM_ECUCPARTITION_MAIN_InitializeRulePreviousResult(ptrRuleId[ruleId]);
    }
    
    /* Update Current State with configured initial value */
    BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[i].State = 
        BswM_ECUCPARTITION_MAIN_EcuMWakeupIndicationProperty[i].ModeInitValue;
    
    /* Update Current State status as VALID */
    BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[i].ModeValueStatus = BSWM_VALID;
  }
}
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_ECUCPARTITION_MAIN_START_SEC_CODE
#include "BswM_MemMap.h"
/*******************************************************************************
** Function Name        : BswM_ECUCPARTITION_MAIN_GenericRequest_Init         **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This is initializes function for Request Port.      **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_ECUCPARTITION_MAIN_GenericRequest_Init(void)
{
  /* Definition of local variable */
  uint32 i;
  BswM_RuleIdType ruleId;
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONST) ptrRuleId;
  uint16 totalRuleId;
  
  for (i = BSWM_ZERO; i < BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_GENERIC_REQUEST; i++)
  {
    totalRuleId = BswM_ECUCPARTITION_MAIN_GenericRequestProperty[i].TotalRules;
    /* Initialize previous evaluation result of a rule */
    ptrRuleId = BswM_ECUCPARTITION_MAIN_GenericRequestProperty[i].PtrRuleId;
    
    for (ruleId = BSWM_ZERO; ruleId < totalRuleId; ruleId++)
    {
      BswM_ECUCPARTITION_MAIN_InitializeRulePreviousResult(ptrRuleId[ruleId]);
    }
    
    /* Update Current State with configured initial value */
    BswM_ECUCPARTITION_MAIN_GenericCurrentState[i].RequestedState = 
        BswM_ECUCPARTITION_MAIN_GenericRequestProperty[i].ModeInitValue;
    
    /* Update Current State status as VALID */
    BswM_ECUCPARTITION_MAIN_GenericCurrentState[i].ModeValueStatus = BSWM_VALID;
  }
}
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_ECUCPARTITION_MAIN_START_SEC_CODE
#include "BswM_MemMap.h"
/*******************************************************************************
** Function Name        : BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode_Init      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This is initializes function for Request Port.      **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode_Init(void)
{
  /* Definition of local variable */
  uint32 i;
  BswM_RuleIdType ruleId;
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONST) ptrRuleId;
  uint16 totalRuleId;
  
  for (i = BSWM_ZERO; i < BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_NVM_CURRENT_JOB_MODE; i++)
  {
    totalRuleId = BswM_ECUCPARTITION_MAIN_NvMJobModeIndicationProperty[i].TotalRules;
    /* Initialize previous evaluation result of a rule */
    ptrRuleId = BswM_ECUCPARTITION_MAIN_NvMJobModeIndicationProperty[i].PtrRuleId;
    
    for (ruleId = BSWM_ZERO; ruleId < totalRuleId; ruleId++)
    {
      BswM_ECUCPARTITION_MAIN_InitializeRulePreviousResult(ptrRuleId[ruleId]);
    }
    
    /* Update Current State with configured initial value */
    BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[i].CurrentJobMode = 
        BswM_ECUCPARTITION_MAIN_NvMJobModeIndicationProperty[i].ModeInitValue;
    
    /* Update Current State status as VALID */
    BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[i].ModeValueStatus = BSWM_VALID;
  }
}
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_ECUCPARTITION_MAIN_START_SEC_CODE
#include "BswM_MemMap.h"
/*******************************************************************************
** Function Name        : BswM_ECUCPARTITION_MAIN_SwcModeRequest_Init         **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This is initializes function for Request Port.      **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_ECUCPARTITION_MAIN_SwcModeRequest_Init(void)
{
  /* Definition of local variable */
  uint32 i;
  BswM_RuleIdType ruleId;
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONST) ptrRuleId;
  uint16 totalRuleId;
  
  for (i = BSWM_ZERO; i < BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_SWC_MODE_REQUEST; i++)
  {
    totalRuleId = BswM_ECUCPARTITION_MAIN_SwcModeRequestProperty[i].TotalRules;
    /* Initialize previous evaluation result of a rule */
    ptrRuleId = BswM_ECUCPARTITION_MAIN_SwcModeRequestProperty[i].PtrRuleId;
    
    for (ruleId = BSWM_ZERO; ruleId < totalRuleId; ruleId++)
    {
      BswM_ECUCPARTITION_MAIN_InitializeRulePreviousResult(ptrRuleId[ruleId]);
    }
    
    BswM_ECUCPARTITION_MAIN_SwcModeRequest[i].ModeValueStatus = BSWM_INVALID;
  }
}
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CODE
#include "BswM_MemMap.h"




#define BSWM_COMMON_START_SEC_CODE
#include "BswM_MemMap.h"
/*******************************************************************************
** Function Name        : BswM_Init                        **
**                                                                            **
** Service ID           : 0x00                                                **
**                                                                            **
** Description          : This Service Initializes the BSW Mode Manager.      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : ConfigPtr                                           **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The Bsw Mode manager must be initialized.           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                          BswM_InitMask                       **
**                        Function(s) invoked :                               **
**                          Det_ReportError                                   **
**                          BswM_ECUCPARTITION_MAIN_BswModeNotification_Init  **
**                          BswM_ECUCPARTITION_MAIN_CanSMIndication_Init      **
**                          BswM_ECUCPARTITION_MAIN_ComMIndication_Init       **
**                          BswM_ECUCPARTITION_MAIN_ComMPncRequest_Init       **
**                          BswM_ECUCPARTITION_MAIN_DcmComModeRequest_Init    **
**                          BswM_ECUCPARTITION_MAIN_EcuMIndication_Init       **
**                          BswM_ECUCPARTITION_MAIN_EcuMRunRequestIndication_Init **
**                          BswM_ECUCPARTITION_MAIN_EcuMWakeupSource_Init     **
**                          BswM_ECUCPARTITION_MAIN_GenericRequest_Init       **
**                          BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode_Init    **
**                          BswM_ECUCPARTITION_MAIN_SwcModeRequest_Init       **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLS [Justified:Low] "High risk of code changes: Changes have wide impact" */
FUNC(void, BSWM_CODE) BswM_Init
(P2CONST(BswM_ConfigType, AUTOMATIC, BSWM_APPL_CONST) ConfigPtr)
{
  /* Definition of local variable */
  #if(STD_ON == BSWM_DEV_ERROR_DETECT)
  if(BswM_InitStatus == BSWM_INITIALIZED)
  {
    /* Report to DET */
    (void)Det_ReportError(BSWM_MODULE_ID, BSWM_INSTANCE_ID,
            BSWM_INIT_SID, BSWM_E_INIT_FAILED);
  }
  else
  #endif
  {
    BSWM_UNUSED(ConfigPtr);
    BswM_ECUCPARTITION_MAIN_BswModeNotification_Init();
    
    BswM_ECUCPARTITION_MAIN_CanSMIndication_Init();
    
    BswM_ECUCPARTITION_MAIN_ComMIndication_Init();
    
    BswM_ECUCPARTITION_MAIN_ComMPncRequest_Init();
    
    BswM_ECUCPARTITION_MAIN_DcmComModeRequest_Init();
    
    BswM_ECUCPARTITION_MAIN_EcuMIndication_Init();
    
    BswM_ECUCPARTITION_MAIN_EcuMRunRequestIndication_Init();
    
    BswM_ECUCPARTITION_MAIN_EcuMWakeupSource_Init();
    
    BswM_ECUCPARTITION_MAIN_GenericRequest_Init();
    
    BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode_Init();
    
    BswM_ECUCPARTITION_MAIN_SwcModeRequest_Init();
    
    BswM_InitStatus = BSWM_INITIALIZED;
  }
}
#define BSWM_COMMON_STOP_SEC_CODE
#include "BswM_MemMap.h"





/*******************************************************************************
**                PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-end DEFECT:DEAD_CODE [Justified:Medium] "Reachable code with external API return change" */
/* polyspace-end MISRA-C3:D4.4 [Justified:Medium] "Comment for explain aspects of the code" */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
