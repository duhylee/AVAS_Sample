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
**  SRC-MODULE: BswM_ActionList.c                                             **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR BswM Module                                           **
**                                                                            **
**  PURPOSE   : Define actionlist function definition                         **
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
**                      Include Section                                       **
*******************************************************************************/
#include "BswM.h"
#include "BswM_ActionList.h"
#include "BswM_Ram.h"
#include "BswM_Rule.h"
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
#include "ComM_BswM.h"
#include "Rte_BswM_Partition_Main.h"
#include "SchM_BswM.h"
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
**                      Internal Function Definitions                         **
*******************************************************************************/
#define BSWM_ECUCPARTITION_MAIN_START_SEC_CODE
#include "BswM_MemMap.h"
/*******************************************************************************
** Function Name        : BswM_EnqueueModeRequest                             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function stores the mode request into the      **
**                        queue                                               **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : ApiId, Param1, Param2, Param3                       **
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
**                          BswM_ModeRequestQueue                             **
**                        Function(s) invoked :                               **
**                          SetEvent                                          **
*******************************************************************************/
#if ((STD_ON == BSWM_J1939NM_ENABLED) || (STD_ON == BSWM_CANSM_ICOM_ENABLED))
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "Number callers of this function will be getting great if there are so many different type of MRP/ERP configured" */
FUNC(void, BSWM_CODE) BswM_ECUCPARTITION_MAIN_EnqueueModeRequest(uint32 ApiId, uint32 Param1, uint32 Param2, uint32 Param3)
#else
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "Number callers of this function will be getting great if there are so many different type of MRP/ERP configured" */
FUNC(void, BSWM_CODE) BswM_ECUCPARTITION_MAIN_EnqueueModeRequest(uint32 ApiId, uint32 Param1, uint32 Param2)
#endif
{
  SchM_Enter_BswM_DATA_PROTECTION();
  
  /* Check the tail reaches the size of the queue */
  if (BswM_ECUCPARTITION_MAIN_ModeRequestQueue.Tail > (BSWM_TOTAL_RULE_IDS - 1u))
  {
    /* Wrap around */
    BswM_ECUCPARTITION_MAIN_ModeRequestQueue.Tail = 0u;
  }

  BswM_ECUCPARTITION_MAIN_ModeRequestQueue.ApiIdQueue[BswM_ECUCPARTITION_MAIN_ModeRequestQueue.Tail] = ApiId;
  BswM_ECUCPARTITION_MAIN_ModeRequestQueue.Param1Queue[BswM_ECUCPARTITION_MAIN_ModeRequestQueue.Tail] = Param1;
  BswM_ECUCPARTITION_MAIN_ModeRequestQueue.Param2Queue[BswM_ECUCPARTITION_MAIN_ModeRequestQueue.Tail] = Param2;
  #if ((STD_ON == BSWM_J1939NM_ENABLED) || (STD_ON == BSWM_CANSM_ICOM_ENABLED))
  BswM_ECUCPARTITION_MAIN_ModeRequestQueue.Param3Queue[BswM_ECUCPARTITION_MAIN_ModeRequestQueue.Tail] = Param3;
  #endif
  BswM_ECUCPARTITION_MAIN_ModeRequestQueue.Tail++;
  
  /* Check the counter is greater than total rule ids */
  if (BswM_ECUCPARTITION_MAIN_ModeRequestQueue.Count <= (BSWM_TOTAL_RULE_IDS - 1u))
  {
    BswM_ECUCPARTITION_MAIN_ModeRequestQueue.Count++;
  }
  
  SchM_Exit_BswM_DATA_PROTECTION();
  /* Set event for the Os Task to trigger the dequeue processing */
  (void)SetEvent(OsTask_BSW_FG3_BswM_Action_Main, OsEvent_Bsw_BswM_Action_Main);
}
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_ECUCPARTITION_MAIN_START_SEC_CODE
#include "BswM_MemMap.h"
/*******************************************************************************
** Function Name        : BswM_DequeueModeRequest                             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function processes index of the requested mode **
**                        in the queue                                        **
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
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                          BswM_ModeRequestQueue                             **
**                        Function(s) invoked :                               **
**                          BswM_ExecuteModeRequest                           **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_ECUCPARTITION_MAIN_DequeueModeRequest(void)
{
  uint32 head;
  uint32 tail;
  uint32 count;
  uint32 offset;
  
  SchM_Enter_BswM_DATA_PROTECTION();
  /* Check the head reaches the size of the queue */
  if (BswM_ECUCPARTITION_MAIN_ModeRequestQueue.Head > (BSWM_TOTAL_RULE_IDS - 1u))
  {
    /* Wrap around */
    BswM_ECUCPARTITION_MAIN_ModeRequestQueue.Head = 0u;
  }
  
  head = BswM_ECUCPARTITION_MAIN_ModeRequestQueue.Head;
  tail = BswM_ECUCPARTITION_MAIN_ModeRequestQueue.Tail;
  count = BswM_ECUCPARTITION_MAIN_ModeRequestQueue.Count;
  BswM_ECUCPARTITION_MAIN_ModeRequestQueue.Head = tail;
  BswM_ECUCPARTITION_MAIN_ModeRequestQueue.Count = 0u;
  SchM_Exit_BswM_DATA_PROTECTION();
  /* Loop to process all Mode Request in the queue */
  for (offset = 0u; offset < count; offset++)
  {
    if ((head + offset) < BSWM_TOTAL_RULE_IDS)
    {
      BswM_ECUCPARTITION_MAIN_ExecuteModeRequest(head + offset);
    }
    else
    {
     /* When the queue index is overflowed */
      BswM_ECUCPARTITION_MAIN_ExecuteModeRequest(head + offset - BSWM_TOTAL_RULE_IDS);
    }
  }
}
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_ECUCPARTITION_MAIN_START_SEC_CODE
#include "BswM_MemMap.h"
/*******************************************************************************
** Function Name        : BswM_ExecuteModeRequest                             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function executes the requested mode that was  **
**                        stored in the queue                                 **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : QueueIndex                                          **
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
**                          BswM_ModeRequestQueue                             **
**                        Function(s) invoked :                               **
**                          BswM_RequestMode, BswM_ComM_CurrentMode,          **
**                          BswM_CanSM_CurrentState,                          **
**                          BswM_BswMPartitionRestarted,                      **
**                          BswM_CanSM_CurrentIcomConfiguration,              **
**                          BswM_ComM_InitiateReset, BswM_EcuM_CurrentWakeup, **
**                          BswM_ComM_CurrentPNCMode,                         **
**                          BswM_Dcm_ApplicationUpdated,                      **
**                          BswM_Dcm_CommunicationMode_CurrentState,          **
**                          BswM_EcuM_CurrentState, BswM_EcuM_RequestedState, **
**                          BswM_EthIf_PortGroupLinkStateChg,                 **
**                          BswM_EthSM_CurrentState,                          **
**                          BswM_J1939DcmBroadcastStatus,                     **
**                          BswM_J1939Nm_StateChangeNotification,             **
**                          BswM_LinTp_RequestMode,                           **
**                          BswM_LinSM_CurrentSchedule,                       **
**                          BswM_LinSM_CurrentState,                          **
**                          BswM_NvM_CurrentBlockMode,                        **
**                          BswM_NvM_CurrentJobMode,                          **
**                          BswM_Sd_ClientServiceCurrentState,                **
**                          BswM_Sd_ConsumedEventGroupCurrentState,           **
**                          BswM_Sd_EventHandlerCurrentState,                 **
**                          BswM_WdgM_RequestPartitionReset,                  **
**                          BswM_Nm_CarWakeUpIndication                       **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_ECUCPARTITION_MAIN_ExecuteModeRequest(uint32 QueueIndex)
{
  uint32 serviceId;
  uint32 param1;
  uint32 param2;
  /* polyspace-begin MISRA-C3:18.1 RTE:OBAI [Not a defect:Low] "QueueIndex is checked manual and it is not outside" */
  param1 = BswM_ECUCPARTITION_MAIN_ModeRequestQueue.Param1Queue[QueueIndex];
  param2 = BswM_ECUCPARTITION_MAIN_ModeRequestQueue.Param2Queue[QueueIndex];
  serviceId = BswM_ECUCPARTITION_MAIN_ModeRequestQueue.ApiIdQueue[QueueIndex];
  /* polyspace-end MISRA-C3:18.1 RTE:OBAI */
  /* Invoke the corresponding Api based on the Service ID */
  switch (serviceId)
  {
    /* polyspace-begin MISRA2012:10.5 [Justified:Low] "The value will be checked in the function called before using and the casting is not affected to the data." */
    #if (BSWM_GENERIC_REQUEST_ENABLED == STD_ON)
    case BSWM_GENERIC_CURRENTSTATE_SID:
      BswM_RequestMode(
          (BswM_UserType)param1,
          (BswM_ModeType)param2);
      break;
    #endif
    #if (BSWM_COMM_ENABLED == STD_ON)
    case BSWM_COMM_CURRENTMODE_SID:
      BswM_ComM_CurrentMode(
          (NetworkHandleType)param1,
          (ComM_ModeType)param2);
      break;
    #endif
    #if (BSWM_CANSM_ENABLED == STD_ON)
    case BSWM_CANSM_CURRENTSTATE_SID:
      BswM_CanSM_CurrentState(
          (NetworkHandleType)param1,
          (CanSM_BswMCurrentStateType)param2);
      break;
    #endif
    #if (BSWM_COMM_ENABLED == STD_ON)
    case BSWM_COMM_PNC_CURRENTMODE_SID:
      BswM_ComM_CurrentPNCMode(
          (PNCHandleType)param1,
          (ComM_PncModeType)param2);
      break;
    #endif
    #if (BSWM_DCM_ENABLED == STD_ON)
    case BSWM_DCM_REQUESTCOMMUNICATIONMODE_SID:
      BswM_Dcm_CommunicationMode_CurrentState(
          (NetworkHandleType)param1,
          (Dcm_CommunicationModeType)param2);
      break;
    #endif
    #if (BSWM_ECUM_ENABLED == STD_ON)
    case BSWM_ECUM_CURRENTSTATE_SID:
      BswM_EcuM_CurrentState(
          (EcuM_StateType)param1);
      break;
    #endif
    #if (BSWM_ECUM_ENABLED == STD_ON)
    case BSWM_ECUM_REQUESTEDSTATE_SID:
      BswM_EcuM_RequestedState(
          (EcuM_StateType)param1,
          (EcuM_RunStatusType)param2);
      break;
    #endif
    #if (BSWM_ECUM_ENABLED == STD_ON)
    case BSWM_ECUM_CURRENTWAKEUP_SID:
      BswM_EcuM_CurrentWakeup(
          (EcuM_WakeupSourceType)param1,
          (EcuM_WakeupStatusType)param2);
      break;
    #endif
    #if (BSWM_NVM_ENABLED == STD_ON)
    case BSWM_NVM_CURRENT_JOB_SID:
      BswM_NvM_CurrentJobMode(
          (NvM_MultiBlockRequestType)param1,
          (NvM_RequestResultType)param2);
      break;
    #endif
    /* polyspace-end MISRA2012:10.5 [Justified:Low] "The value will be checked in the function called before using and the casting is not affected to the data." */
    default:
      /* Do nothing */
      break;
  }
}
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_COMMON_START_SEC_CODE
#include "BswM_MemMap.h"
/*******************************************************************************
** Function Name        : BswM_DecideDirectCall                               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Check whenever the current Os Task that processes   **
**                        the dequeue or not                                  **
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
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          GetTaskID                                         **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "Number callers of this function will be getting great if there are so many different type of MRP/ERP configured" */
FUNC(boolean, BSWM_CODE) BswM_DecideDirectCall(void)
{
  TaskType taskid;
  StatusType result;
  boolean directCall;
  taskid = INVALID_TASK;
  /* Get the current Os Task ID */
  result = GetTaskID(&taskid);
  if ((taskid == OsTask_BSW_FG3_BswM_Action_Main)
    || (result != E_OK))
  {
    directCall = BSWM_TRUE;
  }
  else
  {
    directCall = BSWM_FALSE;
  }
  return directCall;
}
#define BSWM_COMMON_STOP_SEC_CODE
#include "BswM_MemMap.h"


#define BSWM_ECUCPARTITION_MAIN_START_SEC_CODE
#include "BswM_MemMap.h"
/*******************************************************************************
** Function Name        : BswM_ECUCPARTITION_MAIN_DeadlineMonitoringControl   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function sets the Ipdu DM group.               **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : dmIndex                                             **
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
**                          BswM_ECUCPARTITION_MAIN_DMControlProperty,    **
**                          BswM_ECUCPARTITION_MAIN_DMPduGroupList        **
**                        Function(s) invoked :                               **
**                          Com_EnableReceptionDM, Com_DisableReceptionDM     **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_ECUCPARTITION_MAIN_DeadlineMonitoringControl(uint32 dmIndex)
{
  uint32 i;
  Com_IpduGroupIdType id;
    
  for (i = (uint32)BSWM_ZERO; i < BswM_ECUCPARTITION_MAIN_DMControlProperty[dmIndex].TotalEnable; i++)
  {
    id = BswM_ECUCPARTITION_MAIN_DMPduGroupList[BswM_ECUCPARTITION_MAIN_DMControlProperty[dmIndex].IdEnable + i];
    Com_EnableReceptionDM(id);
  }
  
  for (i = (uint32)BSWM_ZERO; i < BswM_ECUCPARTITION_MAIN_DMControlProperty[dmIndex].TotalDisable; i++)
  {
    id = BswM_ECUCPARTITION_MAIN_DMPduGroupList[BswM_ECUCPARTITION_MAIN_DMControlProperty[dmIndex].IdDisable + i];
    Com_DisableReceptionDM(id);
  }
}
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CODE
#include "BswM_MemMap.h"


#define BSWM_ECUCPARTITION_MAIN_START_SEC_CODE
#include "BswM_MemMap.h"
/*******************************************************************************
** Function Name        : BswM_ECUCPARTITION_MAIN_PduGroupSwitch          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function sets the IPdu group.                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pgsIndex                                            **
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
**                         BswM_ECUCPARTITION_MAIN_PduGroupSwitchProperty,** 
**                         BswM_ECUCPARTITION_MAIN_PduGroupList           **
**                        Function(s) invoked :                               **
**                          Com_IpduGroupStart, Com_IpduGroupStop             **
*******************************************************************************/
FUNC(void, BSWM_CODE) BswM_ECUCPARTITION_MAIN_PduGroupSwitch(uint32 pgsIndex)
{
  uint32 i;
  Com_IpduGroupIdType id;
  
  for (i = (uint32)BSWM_ZERO; i < BswM_ECUCPARTITION_MAIN_PduGroupSwitchProperty[pgsIndex].TotalEnable; i++)
  {
    id = BswM_ECUCPARTITION_MAIN_PduGroupList[BswM_ECUCPARTITION_MAIN_PduGroupSwitchProperty[pgsIndex].IdEnable + i];
    Com_IpduGroupStart(id, BswM_ECUCPARTITION_MAIN_PduGroupSwitchProperty[pgsIndex].Reinit);
  }
  
  for (i = (uint32)BSWM_ZERO; i < BswM_ECUCPARTITION_MAIN_PduGroupSwitchProperty[pgsIndex].TotalDisable; i++)
  {
    id = BswM_ECUCPARTITION_MAIN_PduGroupList[BswM_ECUCPARTITION_MAIN_PduGroupSwitchProperty[pgsIndex].IdDisable + i];
    Com_IpduGroupStop(id);
  }
}
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CODE
#include "BswM_MemMap.h"




/*******************************************************************************
**                      ActionList Function Definitions                       **
*******************************************************************************/
#define BSWM_ECUCPARTITION_MAIN_START_SEC_CODE
#include "BswM_MemMap.h"
/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_AL_ComModeAllow_ALL_FALSE        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          ComM_CommunicationAllowed                         **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_AL_ComModeAllow_ALL_FALSE(void)
{
  ComM_CommunicationAllowed(0, 0);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_AL_ComModeAllow_ALL_TRUE         **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          ComM_CommunicationAllowed                         **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_AL_ComModeAllow_ALL_TRUE(void)
{
  ComM_CommunicationAllowed(0, 1);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_AL_DriverDeinit                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          WdgM_DeInit                                       **
**                          Com_DeInit                                        **
**                          ComM_DeInit                                       **
**                          Mem_Driver_ShutDown                               **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_AL_DriverDeinit(void)
{
  WdgM_DeInit();
  
  Com_DeInit();
  
  ComM_DeInit();
  
  Mem_Driver_ShutDown();
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_AL_DriverInitThree               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          EcuM_AL_DriverInitBswM_EcuMDriverInitListThree    **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_AL_DriverInitThree(void)
{
  EcuM_AL_DriverInitBswM_EcuMDriverInitListThree();
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_AL_DriverInitTwo                 **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Nml_Init                                          **
**                          Mem_ReadAll_StartUp                               **
**                          Crypto_76_HaeModule_Init                          **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_AL_DriverInitTwo(void)
{
  Nml_Init();
  
  Mem_ReadAll_StartUp();
  
  Crypto_76_HaeModule_Init(NULL);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_AL_DriverPreDeinit               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Dem_Shutdown                                      **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_AL_DriverPreDeinit(void)
{
  Dem_Shutdown();
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_AL_RteStart                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Start                                         **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_AL_RteStart(void)
{
  (void)Rte_Start();
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_FalseAL_DataLog_NvMLowPowerAllow **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          DataLog_NvMLowPowerAllow                          **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_FalseAL_DataLog_NvMLowPowerAllow(void)
{
  DataLog_NvMLowPowerAllow(FALSE);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_CanBorNotification_FD_CAN_1_COMPLETE**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_CanBorNotification_FD_CAN_1_COMPLETE(void)
{
  (void)Rte_Switch_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1(RTE_MODE_MDG_CanSMBORState_COMPLETE);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_CanBorNotification_FD_CAN_1_START**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_CanBorNotification_FD_CAN_1_START(void)
{
  (void)Rte_Switch_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1(RTE_MODE_MDG_CanSMBORState_START);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_CanStateNotification_FD_CAN_1_BUS_OFF**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_CanStateNotification_FD_CAN_1_BUS_OFF(void)
{
  (void)Rte_Switch_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1(RTE_MODE_MDG_CanSMState_BUS_OFF);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_CanStateNotification_FD_CAN_1_CHANGE_BAUDRATE**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_CanStateNotification_FD_CAN_1_CHANGE_BAUDRATE(void)
{
  (void)Rte_Switch_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1(RTE_MODE_MDG_CanSMState_CHANGE_BAUDRATE);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_CanStateNotification_FD_CAN_1_FULL_COM**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_CanStateNotification_FD_CAN_1_FULL_COM(void)
{
  (void)Rte_Switch_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1(RTE_MODE_MDG_CanSMState_FULL_COM);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_CanStateNotification_FD_CAN_1_NO_COM**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_CanStateNotification_FD_CAN_1_NO_COM(void)
{
  (void)Rte_Switch_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1(RTE_MODE_MDG_CanSMState_NO_COM);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_CanStateNotification_FD_CAN_1_SILENT_COM**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_CanStateNotification_FD_CAN_1_SILENT_COM(void)
{
  (void)Rte_Switch_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1(RTE_MODE_MDG_CanSMState_SILENT_COM);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_ComControl_ALL_DISABLE_TX_RX**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_DISABLE_TX**
**                          ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_DISABLE_RX**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComControl_ALL_DISABLE_TX_RX(void)
{
  ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_DISABLE_TX();
  
  ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_DISABLE_RX();
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_ComControl_ALL_ENABLE_TX_RX**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_ENABLE_TX**
**                          ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_ENABLE_RX**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComControl_ALL_ENABLE_TX_RX(void)
{
  ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_ENABLE_TX();
  
  ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_ENABLE_RX();
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_DISABLE_NM**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Nm_DisableCommunication                           **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_DISABLE_NM(void)
{
  (void)Nm_DisableCommunication(0);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_DISABLE_NM_TimerisNotStopped**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          CanNm_DisableCommunication_TimerisNotStopped      **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_DISABLE_NM_TimerisNotStopped(void)
{
  CanNm_DisableCommunication_TimerisNotStopped((NetworkHandleType) 0);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_ENABLE_NM**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Nm_EnableCommunication                            **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_ENABLE_NM(void)
{
  (void)Nm_EnableCommunication(0);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_ENABLE_NM_TimerisNotStarted**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          CanNm_EnableCommunication_TimerisNotStarted       **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_ENABLE_NM_TimerisNotStarted(void)
{
  CanNm_EnableCommunication_TimerisNotStarted((NetworkHandleType) 0);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_DISABLE_DM**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          BswM_ECUCPARTITION_MAIN_DeadlineMonitoringControl **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_DISABLE_DM(void)
{
  BswM_ECUCPARTITION_MAIN_DeadlineMonitoringControl(0);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_DISABLE_RX**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          BswM_ECUCPARTITION_MAIN_PduGroupSwitch            **
**                          Rte_Switch_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_DISABLE_RX(void)
{
  BswM_ECUCPARTITION_MAIN_PduGroupSwitch(0);
  
  (void)Rte_Switch_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32(RTE_MODE_MDG_PduGroup_STOP);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_DISABLE_TX**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          BswM_ECUCPARTITION_MAIN_PduGroupSwitch            **
**                          Rte_Switch_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_DISABLE_TX(void)
{
  BswM_ECUCPARTITION_MAIN_PduGroupSwitch(1);
  
  (void)Rte_Switch_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32(RTE_MODE_MDG_PduGroup_STOP);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_ENABLE_DM**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          BswM_ECUCPARTITION_MAIN_DeadlineMonitoringControl **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_ENABLE_DM(void)
{
  BswM_ECUCPARTITION_MAIN_DeadlineMonitoringControl(1);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_ENABLE_RX**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          BswM_ECUCPARTITION_MAIN_PduGroupSwitch            **
**                          Rte_Switch_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_ENABLE_RX(void)
{
  BswM_ECUCPARTITION_MAIN_PduGroupSwitch(2);
  
  (void)Rte_Switch_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32(RTE_MODE_MDG_PduGroup_START);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_ENABLE_TX**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          BswM_ECUCPARTITION_MAIN_PduGroupSwitch            **
**                          Rte_Switch_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_ENABLE_TX(void)
{
  BswM_ECUCPARTITION_MAIN_PduGroupSwitch(3);
  
  (void)Rte_Switch_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32(RTE_MODE_MDG_PduGroup_START);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_ComModeNotification_FD_CAN_1_FULL_COM**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          DataLog_ComMMode                                  **
**                          Rte_Switch_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComModeNotification_FD_CAN_1_FULL_COM(void)
{
  DataLog_ComMMode(0, COMM_FULL_COMMUNICATION);
  
  (void)Rte_Switch_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1(RTE_MODE_MDG_ComMMode_FULL_COM);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_ComModeNotification_FD_CAN_1_NO_COM**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          DataLog_ComMMode                                  **
**                          Rte_Switch_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComModeNotification_FD_CAN_1_NO_COM(void)
{
  DataLog_ComMMode(0, COMM_NO_COMMUNICATION);
  
  (void)Rte_Switch_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1(RTE_MODE_MDG_ComMMode_NO_COM);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_ComModeNotification_FD_CAN_1_SILENT_COM**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          DataLog_ComMMode                                  **
**                          Rte_Switch_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComModeNotification_FD_CAN_1_SILENT_COM(void)
{
  DataLog_ComMMode(0, COMM_SILENT_COMMUNICATION);
  
  (void)Rte_Switch_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1(RTE_MODE_MDG_ComMMode_SILENT_COM);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_ComModeNotification_PNC32_PNC_NO_COMMUNICATION**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComModeNotification_PNC32_PNC_NO_COMMUNICATION(void)
{
  (void)Rte_Switch_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32(RTE_MODE_MDG_ComMMode_PNC_PNC_NO_COMMUNICATION);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_ComModeNotification_PNC32_PNC_PREPARE_SLEEP**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComModeNotification_PNC32_PNC_PREPARE_SLEEP(void)
{
  (void)Rte_Switch_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32(RTE_MODE_MDG_ComMMode_PNC_PNC_PREPARE_SLEEP);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_ComModeNotification_PNC32_PNC_READY_SLEEP**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComModeNotification_PNC32_PNC_READY_SLEEP(void)
{
  (void)Rte_Switch_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32(RTE_MODE_MDG_ComMMode_PNC_PNC_READY_SLEEP);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_ComModeNotification_PNC32_PNC_REQUESTED**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComModeNotification_PNC32_PNC_REQUESTED(void)
{
  (void)Rte_Switch_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32(RTE_MODE_MDG_ComMMode_PNC_PNC_REQUESTED);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_ComModeRequest_PNC32_FULL_COM**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          ComM_RequestComMode                               **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComModeRequest_PNC32_FULL_COM(void)
{
  (void)ComM_RequestComMode(0, COMM_FULL_COMMUNICATION);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_ComModeRequest_PNC32_NO_COM**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          ComM_RequestComMode                               **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComModeRequest_PNC32_NO_COM(void)
{
  (void)ComM_RequestComMode(0, COMM_NO_COMMUNICATION);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_DataLog_NvMLowPowerAllow  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          DataLog_NvMLowPowerAllow                          **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_DataLog_NvMLowPowerAllow(void)
{
  DataLog_NvMLowPowerAllow(TRUE);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_Dem_WriteNvData           **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Dem_WriteNvData                                   **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_Dem_WriteNvData(void)
{
  Dem_WriteNvData();
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_EcuState_BackToRUN        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          SchM_Switch_BswM_modeSwitchPort_CurrentMode       **
**                          DataLog_EcuMMode                                  **
**                          ECUCPARTITION_MAIN_AL_ComModeAllow_ALL_TRUE       **
**                          EcuM_RequestRUN                                   **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_EcuState_BackToRUN(void)
{
  (void)SchM_Switch_BswM_modeSwitchPort_CurrentMode(RTE_MODE_EcuMode_ECUM_STATE_APP_RUN);
  
  DataLog_EcuMMode(DATALOG_ECUM_RUN);
  
  ECUCPARTITION_MAIN_AL_ComModeAllow_ALL_TRUE();
  
  (void)EcuM_RequestRUN((EcuM_UserType)0xFF);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_EcuState_InitiateSHUTDOWN **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          SchM_Switch_BswM_modeSwitchPort_CurrentMode       **
**                          DataLog_EcuMMode                                  **
**                          ECUCPARTITION_MAIN_AL_DriverPreDeinit             **
**                          Rte_Stop                                          **
**                          ECUCPARTITION_MAIN_AL_DriverDeinit                **
**                          EcuM_SetState                                     **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_EcuState_InitiateSHUTDOWN(void)
{
  (void)SchM_Switch_BswM_modeSwitchPort_CurrentMode(RTE_MODE_EcuMode_ECUM_STATE_PREP_SHUTDOWN);
  
  DataLog_EcuMMode(DATALOG_ECUM_PREP_SHUTDOWN);
  
  ECUCPARTITION_MAIN_AL_DriverPreDeinit();
  
  (void)Rte_Stop();
  
  ECUCPARTITION_MAIN_AL_DriverDeinit();
  
  EcuM_SetState(ECUM_STATE_SHUTDOWN);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_EcuState_Off              **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          SchM_Switch_BswM_modeSwitchPort_CurrentMode       **
**                          DataLog_EcuMMode                                  **
**                          EcuM_SelectShutdownTarget                         **
**                          EcuM_GoDownHaltPoll                               **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_EcuState_Off(void)
{
  (void)SchM_Switch_BswM_modeSwitchPort_CurrentMode(RTE_MODE_EcuMode_ECUM_STATE_SHUTDOWN);
  
  DataLog_EcuMMode(DATALOG_ECUM_SHUTDOWN);
  
  (void)EcuM_SelectShutdownTarget(ECUM_SHUTDOWN_TARGET_OFF, 0);
  
  (void)EcuM_GoDownHaltPoll(ECUM_USER_BSWM);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_EcuState_PostRun          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          SchM_Switch_BswM_modeSwitchPort_CurrentMode       **
**                          DataLog_EcuMMode                                  **
**                          ECUCPARTITION_MAIN_AL_ComModeAllow_ALL_FALSE      **
**                          EcuM_SetState                                     **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_EcuState_PostRun(void)
{
  (void)SchM_Switch_BswM_modeSwitchPort_CurrentMode(RTE_MODE_EcuMode_ECUM_STATE_APP_POST_RUN);
  
  DataLog_EcuMMode(DATALOG_ECUM_POST_RUN);
  
  ECUCPARTITION_MAIN_AL_ComModeAllow_ALL_FALSE();
  
  EcuM_SetState(ECUM_STATE_APP_POST_RUN);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_EcuState_Reset            **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          SchM_Switch_BswM_modeSwitchPort_CurrentMode       **
**                          DataLog_EcuMMode                                  **
**                          EcuM_GoDownHaltPoll                               **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_EcuState_Reset(void)
{
  (void)SchM_Switch_BswM_modeSwitchPort_CurrentMode(RTE_MODE_EcuMode_ECUM_STATE_SHUTDOWN);
  
  DataLog_EcuMMode(DATALOG_ECUM_SHUTDOWN);
  
  (void)EcuM_GoDownHaltPoll(ECUM_USER_BSWM);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_EcuState_Run              **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          SchM_Switch_BswM_modeSwitchPort_CurrentMode       **
**                          DataLog_EcuMMode                                  **
**                          EcuM_SetState                                     **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_EcuState_Run(void)
{
  (void)SchM_Switch_BswM_modeSwitchPort_CurrentMode(RTE_MODE_EcuMode_ECUM_STATE_APP_RUN);
  
  DataLog_EcuMMode(DATALOG_ECUM_RUN);
  
  EcuM_SetState(ECUM_STATE_APP_RUN);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_EcuState_Sleep            **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          SchM_Switch_BswM_modeSwitchPort_CurrentMode       **
**                          DataLog_EcuMMode                                  **
**                          EcuM_SetState                                     **
**                          EcuM_SelectShutdownTarget                         **
**                          EcuM_GoDownHaltPoll                               **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_EcuState_Sleep(void)
{
  (void)SchM_Switch_BswM_modeSwitchPort_CurrentMode(RTE_MODE_EcuMode_ECUM_STATE_SLEEP);
  
  DataLog_EcuMMode(DATALOG_ECUM_SLEEP);
  
  EcuM_SetState(ECUM_STATE_SLEEP);
  
  (void)EcuM_SelectShutdownTarget(ECUM_SHUTDOWN_TARGET_SLEEP, 0);
  
  (void)EcuM_GoDownHaltPoll(ECUM_USER_BSWM);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_EcuState_StartUpThree     **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          SchM_Switch_BswM_modeSwitchPort_CurrentMode       **
**                          DataLog_EcuMMode                                  **
**                          ECUCPARTITION_MAIN_AL_DriverInitThree             **
**                          ECUCPARTITION_MAIN_AL_ComModeAllow_ALL_TRUE       **
**                          ECUCPARTITION_MAIN_AL_RteStart                    **
**                          Rte_Switch_modeSwitchPort_InitState_InitState     **
**                          EcuM_RequestRUN                                   **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_EcuState_StartUpThree(void)
{
  (void)SchM_Switch_BswM_modeSwitchPort_CurrentMode(RTE_MODE_EcuMode_ECUM_STATE_STARTUP_THREE);
  
  DataLog_EcuMMode(DATALOG_ECUM_STARTUP_THREE);
  
  ECUCPARTITION_MAIN_AL_DriverInitThree();
  
  ECUCPARTITION_MAIN_AL_ComModeAllow_ALL_TRUE();
  
  ECUCPARTITION_MAIN_AL_RteStart();
  
  (void)Rte_Switch_modeSwitchPort_InitState_InitState(RTE_MODE_MDG_InitState_COMPLETE);
  
  (void)EcuM_RequestRUN((EcuM_UserType)0xFF);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_EcuState_StartUpTwo       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          SchM_Switch_BswM_modeSwitchPort_CurrentMode       **
**                          DataLog_EcuMMode                                  **
**                          ECUCPARTITION_MAIN_AL_DriverInitTwo               **
**                          EcuM_SetState                                     **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_EcuState_StartUpTwo(void)
{
  (void)SchM_Switch_BswM_modeSwitchPort_CurrentMode(RTE_MODE_EcuMode_ECUM_STATE_STARTUP_TWO);
  
  DataLog_EcuMMode(DATALOG_ECUM_STARTUP_TWO);
  
  ECUCPARTITION_MAIN_AL_DriverInitTwo();
  
  EcuM_SetState(ECUM_STATE_STARTUP);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_EXTERNAL_WDG**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_WakeupEvent_WakeupEvent **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_EXTERNAL_WDG(void)
{
  (void)Rte_Switch_modeSwitchPort_WakeupEvent_WakeupEvent(RTE_MODE_MDG_WakeupEvent_EXTERNAL_WDG);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_FD_CAN_1_RX**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_WakeupEvent_WakeupEvent **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_FD_CAN_1_RX(void)
{
  (void)Rte_Switch_modeSwitchPort_WakeupEvent_WakeupEvent(RTE_MODE_MDG_WakeupEvent_FD_CAN_1_RX);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_FD_CAN_1_RX_POLL**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_WakeupEvent_WakeupEvent **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_FD_CAN_1_RX_POLL(void)
{
  (void)Rte_Switch_modeSwitchPort_WakeupEvent_WakeupEvent(RTE_MODE_MDG_WakeupEvent_FD_CAN_1_RX_POLL);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_GPT**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_WakeupEvent_WakeupEvent **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_GPT(void)
{
  (void)Rte_Switch_modeSwitchPort_WakeupEvent_WakeupEvent(RTE_MODE_MDG_WakeupEvent_GPT);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_INTERNAL_RESET**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_WakeupEvent_WakeupEvent **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_INTERNAL_RESET(void)
{
  (void)Rte_Switch_modeSwitchPort_WakeupEvent_WakeupEvent(RTE_MODE_MDG_WakeupEvent_INTERNAL_RESET);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_INTERNAL_WDG**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_WakeupEvent_WakeupEvent **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_INTERNAL_WDG(void)
{
  (void)Rte_Switch_modeSwitchPort_WakeupEvent_WakeupEvent(RTE_MODE_MDG_WakeupEvent_INTERNAL_WDG);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_POWER**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_WakeupEvent_WakeupEvent **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_POWER(void)
{
  (void)Rte_Switch_modeSwitchPort_WakeupEvent_WakeupEvent(RTE_MODE_MDG_WakeupEvent_POWER);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_RESET**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_WakeupEvent_WakeupEvent **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_RESET(void)
{
  (void)Rte_Switch_modeSwitchPort_WakeupEvent_WakeupEvent(RTE_MODE_MDG_WakeupEvent_RESET);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NM**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NM(void)
{
  (void)Rte_Switch_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1(RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_ENABLE_TX_NM);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM(void)
{
  (void)Rte_Switch_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1(RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_ENABLE_TX_NORM);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM_NM**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM_NM(void)
{
  (void)Rte_Switch_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1(RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_ENABLE_TX_NORM_NM);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NM**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NM(void)
{
  (void)Rte_Switch_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1(RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_TX_NM);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORMAL**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORMAL(void)
{
  (void)Rte_Switch_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1(RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_TX_NORMAL);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORM_NM**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORM_NM(void)
{
  (void)Rte_Switch_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1(RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_TX_NORM_NM);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NM**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NM(void)
{
  (void)Rte_Switch_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1(RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_DISABLE_TX_NM);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM(void)
{
  (void)Rte_Switch_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1(RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_DISABLE_TX_NORM);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM_NM**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM_NM(void)
{
  (void)Rte_Switch_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1(RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_DISABLE_TX_NORM_NM);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NM**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NM(void)
{
  (void)Rte_Switch_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1(RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_TX_NM);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM(void)
{
  (void)Rte_Switch_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1(RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_TX_NORM);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM_NM**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM_NM(void)
{
  (void)Rte_Switch_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1(RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_TX_NORM_NM);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmControlDTCSetting_DCM_DISABLEDTCSETTING**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_Dcm_ControlDTCSettingModeSwitchInterface_Dcm_ControlDTCSettingModeSwitchInterface**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmControlDTCSetting_DCM_DISABLEDTCSETTING(void)
{
  (void)Rte_Switch_modeSwitchPort_Dcm_ControlDTCSettingModeSwitchInterface_Dcm_ControlDTCSettingModeSwitchInterface(RTE_MODE_DcmControlDTCSetting_DCM_DISABLEDTCSETTING);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmControlDTCSetting_DCM_ENABLEDTCSETTING**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_Dcm_ControlDTCSettingModeSwitchInterface_Dcm_ControlDTCSettingModeSwitchInterface**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmControlDTCSetting_DCM_ENABLEDTCSETTING(void)
{
  (void)Rte_Switch_modeSwitchPort_Dcm_ControlDTCSettingModeSwitchInterface_Dcm_ControlDTCSettingModeSwitchInterface(RTE_MODE_DcmControlDTCSetting_DCM_ENABLEDTCSETTING);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION(void)
{
  (void)Rte_Switch_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface(RTE_MODE_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmDiagnosticSessionControl_DCM_EXTENDED_DIAGNOSTIC_SESSION**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmDiagnosticSessionControl_DCM_EXTENDED_DIAGNOSTIC_SESSION(void)
{
  (void)Rte_Switch_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface(RTE_MODE_DcmDiagnosticSessionControl_DCM_EXTENDED_DIAGNOSTIC_SESSION);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmDiagnosticSessionControl_DCM_PROGRAMMING_SESSION**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmDiagnosticSessionControl_DCM_PROGRAMMING_SESSION(void)
{
  (void)Rte_Switch_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface(RTE_MODE_DcmDiagnosticSessionControl_DCM_PROGRAMMING_SESSION);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_EXECUTE**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface**
**                          EcuM_ReleaseRUN                                   **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_EXECUTE(void)
{
  (void)Rte_Switch_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface(RTE_MODE_DcmEcuReset_DCM_EXECUTE);
  
  (void)EcuM_ReleaseRUN((EcuM_UserType)0xFF);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_HARD**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface**
**                          EcuM_SelectShutdownTarget                         **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_HARD(void)
{
  (void)Rte_Switch_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface(RTE_MODE_DcmEcuReset_DCM_HARD);
  
  (void)EcuM_SelectShutdownTarget(ECUM_SHUTDOWN_TARGET_RESET, 3);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_JUMPTOBOOTLOADER**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface**
**                          EcuM_SelectShutdownTarget                         **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_JUMPTOBOOTLOADER(void)
{
  (void)Rte_Switch_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface(RTE_MODE_DcmEcuReset_DCM_JUMPTOBOOTLOADER);
  
  (void)EcuM_SelectShutdownTarget(ECUM_SHUTDOWN_TARGET_RESET, 0);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_JUMPTOSYSSUPPLIERBOOTLOADER**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_JUMPTOSYSSUPPLIERBOOTLOADER(void)
{
  (void)Rte_Switch_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface(RTE_MODE_DcmEcuReset_DCM_JUMPTOSYSSUPPLIERBOOTLOADER);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_KEYONOFF**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_KEYONOFF(void)
{
  (void)Rte_Switch_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface(RTE_MODE_DcmEcuReset_DCM_KEYONOFF);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_NONE**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface**
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_NONE(void)
{
  (void)Rte_Switch_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface(RTE_MODE_DcmEcuReset_DCM_NONE);
}

/*******************************************************************************
** Function Name        : ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_SOFT**
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This ActionList() function shall have a link to     **
**                        either Action or Action List or Rule.               **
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
**                          Rte_Switch_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface**
**                          EcuM_SelectShutdownTarget                         **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:CALLING [Justified:Low] "This action list might be invoked from several BswMRule(s) depends on user configuration" */
FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_SOFT(void)
{
  (void)Rte_Switch_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface(RTE_MODE_DcmEcuReset_DCM_SOFT);
  
  (void)EcuM_SelectShutdownTarget(ECUM_SHUTDOWN_TARGET_RESET, 4);
}

#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CODE
#include "BswM_MemMap.h"



/*******************************************************************************
**                      Task Bodies                                           **
*******************************************************************************/
#define BSWM_ECUCPARTITION_MAIN_START_SEC_CODE
#include "BswM_MemMap.h"
/*******************************************************************************
** Function Name        : TASK(OsTask_BSW_FG3_BswM_Action_Main)               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Os Task calls the dequeue processing function. **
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
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                          WaitEvent, ClearEvent,                            **
**                          BswM_DequeueModeRequest                           **
*******************************************************************************/
TASK(OsTask_BSW_FG3_BswM_Action_Main)
{
  while (TRUE)
  {
    (void)WaitEvent(OsEvent_Bsw_BswM_Action_Main);
    (void)ClearEvent(OsEvent_Bsw_BswM_Action_Main);
    BswM_ECUCPARTITION_MAIN_DequeueModeRequest();
  }
}
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CODE
#include "BswM_MemMap.h"



/*******************************************************************************
**                PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-end MISRA-C3:D4.4 [Justified:Medium] "Comment for explain aspects of the code" */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
