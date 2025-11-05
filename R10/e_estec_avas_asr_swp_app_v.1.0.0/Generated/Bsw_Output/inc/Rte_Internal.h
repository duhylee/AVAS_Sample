/*******************************************************************************
**                           HYUNDAI AUTOEVER Corp.                           **
********************************************************************************
** (C) 2021 HYUNDAI AUTOEVER Corp.                                            **
** Confidential Proprietary Information. Distribution Limited.                **
** This source code is permitted to be used only in projects contracted       **
** with Hyundai Autoever, and any other use is prohibited.                    **
** If you use it for other purposes or change the source code,                **
** you may take legal responsibility.                                         **
** In this case, There is no warranty and technical support.                  **
********************************************************************************
**  Module Name : RTE                                                         **
**                                                                            **
**  File Name : Rte_Internal.h                                                **
**                                                                            **
**  Generated On : The time-stamp is removed
**                                                                            **
**  Generated from :                                                          **
**  Configuration\Definition\Os_ECU_Configuration_PDF_CYT3BB.arxml            **
**  Configuration\Ecu\ECUCD_EcucValueCollection.arxml                         **
**  Configuration\Ecu\Ecud_BswM.arxml                                         **
**  Configuration\Ecu\Ecud_CanCM.arxml                                        **
**  Configuration\Ecu\Ecud_CanIf.arxml                                        **
**  Configuration\Ecu\Ecud_CanNm.arxml                                        **
**  Configuration\Ecu\Ecud_CanSM.arxml                                        **
**  Configuration\Ecu\Ecud_CanTp.arxml                                        **
**  Configuration\Ecu\Ecud_CanTrcv.arxml                                      **
**  Configuration\Ecu\Ecud_Com.arxml                                          **
**  Configuration\Ecu\Ecud_ComM.arxml                                         **
**  Configuration\Ecu\Ecud_ComXf.arxml                                        **
**  Configuration\Ecu\Ecud_Crc.arxml                                          **
**  Configuration\Ecu\Ecud_CryIf.arxml                                        **
**  Configuration\Ecu\Ecud_Crypto_76_HaeModule.arxml                          **
**  Configuration\Ecu\Ecud_Csm.arxml                                          **
**  Configuration\Ecu\Ecud_Dcm.arxml                                          **
**  Configuration\Ecu\Ecud_Dem.arxml                                          **
**  Configuration\Ecu\Ecud_Det.arxml                                          **
**  Configuration\Ecu\Ecud_E2EXf.arxml                                        **
**  Configuration\Ecu\Ecud_EcuC.arxml                                         **
**  Configuration\Ecu\Ecud_EcuM.arxml                                         **
**  Configuration\Ecu\Ecud_FiM.arxml                                          **
**  Configuration\Ecu\Ecud_Fota.arxml                                         **
**  Configuration\Ecu\Ecud_HwResource.arxml                                   **
**  Configuration\Ecu\Ecud_IoHwAb.arxml                                       **
**  Configuration\Ecu\Ecud_KeyM.arxml                                         **
**  Configuration\Ecu\Ecud_MemIf.arxml                                        **
**  Configuration\Ecu\Ecud_Mem_76_Pfls.arxml                                  **
**  Configuration\Ecu\Ecud_Nm.arxml                                           **
**  Configuration\Ecu\Ecud_NvM.arxml                                          **
**  Configuration\Ecu\Ecud_Os.arxml                                           **
**  Configuration\Ecu\Ecud_OsImp.arxml                                        **
**  Configuration\Ecu\Ecud_PduR.arxml                                         **
**  Configuration\Ecu\Ecud_Rte.arxml                                          **
**  Configuration\Ecu\Ecud_WdgIf.arxml                                        **
**  Configuration\Ecu\Ecud_WdgM.arxml                                         **
**  Configuration\Ecu\Mcal\Ecud_Adc.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Can.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Dio.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Fee.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Fls.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Gpt.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Icu.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Mcu.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Port.arxml                                    **
**  Configuration\Ecu\Mcal\Ecud_Pwm.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Resource.arxml                                **
**  Configuration\Ecu\Mcal\Ecud_Spi.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Wdg.arxml                                     **
**  Configuration\System\Bswmd\Bswmd_Adc.arxml                                **
**  Configuration\System\Bswmd\Bswmd_BswM.arxml                               **
**  Configuration\System\Bswmd\Bswmd_Can.arxml                                **
**  Configuration\System\Bswmd\Bswmd_ComXf.arxml                              **
**  Configuration\System\Bswmd\Bswmd_DataLog.arxml                            **
**  Configuration\System\Bswmd\Bswmd_Dio.arxml                                **
**  Configuration\System\Bswmd\Bswmd_E2EXf.arxml                              **
**  Configuration\System\Bswmd\Bswmd_Fee.arxml                                **
**  Configuration\System\Bswmd\Bswmd_Fls.arxml                                **
**  Configuration\System\Bswmd\Bswmd_Gpt.arxml                                **
**  Configuration\System\Bswmd\Bswmd_Icu.arxml                                **
**  Configuration\System\Bswmd\Bswmd_Mcu.arxml                                **
**  Configuration\System\Bswmd\Bswmd_Port.arxml                               **
**  Configuration\System\Bswmd\Bswmd_Pwm.arxml                                **
**  Configuration\System\Bswmd\Bswmd_Spi.arxml                                **
**  Configuration\System\Bswmd\Bswmd_Wdg.arxml                                **
**  Configuration\System\Composition\EcuExtract.arxml                         **
**  Configuration\System\DBImport\FD_CAN_1.arxml                              **
**  Configuration\System\DataTypes\AUTOSAR_DataTypes.arxml                    **
**  Configuration\System\DataTypes\CanStack_DataTypes.arxml                   **
**  Configuration\System\DataTypes\ComStack_DataTypes.arxml                   **
**  Configuration\System\Swcd_App\App_Dcm.arxml                               **
**  Configuration\System\Swcd_App\App_Dem.arxml                               **
**  Configuration\System\Swcd_App\App_E2EXf.arxml                             **
**  Configuration\System\Swcd_App\App_Mode.arxml                              **
**  Configuration\System\Swcd_App\App_WdgM.arxml                              **
**  Configuration\System\Swcd_Bsw\MODE_PortInterfaces.arxml                   **
**  Configuration\System\Swcd_Bsw\Swcd_Bsw_BswM.arxml                         **
**  Configuration\System\Swcd_Bsw\Swcd_Bsw_DataLog.arxml                      **
**  Configuration\System\Swcd_Bsw\Swcd_Nml.arxml                              **
**  Configuration\System\Transformer\Transformer.arxml                        **
**  Generated\Bsw_Output\bswmd\Bswmd_CanCM.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_CanIf.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_CanNm.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_CanSM.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_CanTp.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_CanTrcv.arxml                            **
**  Generated\Bsw_Output\bswmd\Bswmd_Com.arxml                                **
**  Generated\Bsw_Output\bswmd\Bswmd_ComM.arxml                               **
**  Generated\Bsw_Output\bswmd\Bswmd_Crc.arxml                                **
**  Generated\Bsw_Output\bswmd\Bswmd_CryIf.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_Crypto_76_HaeModule.arxml                **
**  Generated\Bsw_Output\bswmd\Bswmd_Csm.arxml                                **
**  Generated\Bsw_Output\bswmd\Bswmd_Dcm.arxml                                **
**  Generated\Bsw_Output\bswmd\Bswmd_Dem.arxml                                **
**  Generated\Bsw_Output\bswmd\Bswmd_Det.arxml                                **
**  Generated\Bsw_Output\bswmd\Bswmd_EcuM.arxml                               **
**  Generated\Bsw_Output\bswmd\Bswmd_FiM.arxml                                **
**  Generated\Bsw_Output\bswmd\Bswmd_Fota.arxml                               **
**  Generated\Bsw_Output\bswmd\Bswmd_IoHwAb.arxml                             **
**  Generated\Bsw_Output\bswmd\Bswmd_IpduM.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_KeyM.arxml                               **
**  Generated\Bsw_Output\bswmd\Bswmd_MemIf.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_Mem_76_Pfls.arxml                        **
**  Generated\Bsw_Output\bswmd\Bswmd_Nm.arxml                                 **
**  Generated\Bsw_Output\bswmd\Bswmd_NvM.arxml                                **
**  Generated\Bsw_Output\bswmd\Bswmd_Os.arxml                                 **
**  Generated\Bsw_Output\bswmd\Bswmd_OsImp.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_PduR.arxml                               **
**  Generated\Bsw_Output\bswmd\Bswmd_WdgIf.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_WdgM.arxml                               **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_ComM.arxml                             **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_Csm.arxml                              **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_Dcm.arxml                              **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_Dem.arxml                              **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_Det.arxml                              **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_EcuM.arxml                             **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_FiM.arxml                              **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_Fota.arxml                             **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_IoHwAb.arxml                           **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_KeyM.arxml                             **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_NvM.arxml                              **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_Os.arxml                               **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_WdgM.arxml                             **
**  Static_Code\Modules\EcuM_R44\generator\EcuM_PortInterface.arxml           **
**                                                                            **
**  Generator version : 1.10.1.0                                              **
**                                                                            **
**  NOTE: This is a generated file, Please DO NOT EDIT manually!              **
**                                                                           **/
/******************************************************************************/
/*                 Multiple Header Inclusion Protection Start                 */
/******************************************************************************/
#ifndef RTE_INTERNAL_H
#define RTE_INTERNAL_H

/******************************************************************************/
/*                              Header Inclusion                              */
/******************************************************************************/
#include "Rte_IntMacros.h"

/******************************************************************************/
/*                Compatibility between C/C++ Languages Start                 */
/******************************************************************************/
#ifdef __cplusplus
extern "C" 
{

#endif

/******************************************************************************/
/*                                RTE TypeDef                                 */
/******************************************************************************/
typedef unsigned int RTE_UINT32;

/******************************************************************************/
/*               Internal Macro For Hook clients Function Call                */
/******************************************************************************/
#define Rte_Task_Activate_Internal(task)\
{\
  Rte_Task_Activate(task);\
}

#define Rte_Task_Dispatch_Internal(task)\
{\
  Rte_Task_Dispatch(task);\
}

#define Rte_Task_SetEvent_Internal(task, ev)\
{\
  Rte_Task_SetEvent(task, ev);\
}

#define Rte_Task_Terminate_Internal(task)\
{\
  Rte_Task_Terminate(task);\
}

#define Rte_Task_WaitEvent_Internal(task, ev)\
{\
  Rte_Task_WaitEvent(task, ev);\
}

#define Rte_Task_WaitEventRet_Internal(task, ev)\
{\
  Rte_Task_WaitEventRet(task, ev);\
}

/******************************************************************************/
/*                                 RTE Macro                                  */
/******************************************************************************/
#define Rte_M_SetActiveRunnable(activeRunnable,taskID,runnable) \
  do \
  { \
    activeRunnable[taskID] = runnable; \
  } while(0)
/* This keyword is used for unused function variables */
#define RTE_UNUSED(variable) (void) variable

/******************************************************************************/
/*                         RTE Event Flags Structures                         */
/******************************************************************************/
typedef struct
{
  RTE_UINT32 RTE_DRE_BswM_Immediate_SwcModeRequest_ComMMode_PNC32_modeRequestPort_ComMMode_PNC32_ComMMode_PNC32_ef635963178df050 :1;
} Rte_BswM_Partition_Main_EventFlagType;

typedef struct
{
  RTE_UINT32 RTE_DRE_BswM_Immediate_SwcModeRequest_ComMMode_PNC32_modeRequestPort_ComMMode_PNC32_ComMMode_PNC32_ef635963178df050 :1;
} Rte_SWC_AppMode_EventFlagType;

/******************************************************************************/
/*                   Types for Client Server communication                    */
/******************************************************************************/
typedef struct Rte_STag_Queue_Element
{
  struct Rte_STag_Queue_Element *next;

  struct Rte_STag_Queue_Element *previous;

  uint32 u8_qIdx;

} Rte_SType_Queue_Element;

typedef struct Rte_STag_CSList
{
  Rte_SType_Queue_Element *head;

  Rte_SType_Queue_Element *tail;

} Rte_SType_CSList;

/******************************************************************************/
/*                             RTE MS Structures                              */
/******************************************************************************/
typedef struct
{
  uint16 bl_OvfFlag : 1;
} Rte_MSFlagType;

typedef struct 
{
  uint8 dt_currentMode;
  uint8 dt_requestedMode;
  uint8 dt_currentRunToActivate;
  boolean bl_isInTransition;
} Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32;

typedef struct 
{
  uint8 dt_currentMode;
  uint8 dt_requestedMode;
  uint8 dt_currentRunToActivate;
  boolean bl_isInTransition;
} Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32;

typedef struct 
{
  uint8 dt_currentMode;
  uint8 dt_requestedMode;
  uint8 dt_currentRunToActivate;
  boolean bl_isInTransition;
} Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1;

typedef struct 
{
  uint8 dt_currentMode;
  uint8 dt_requestedMode;
  uint8 dt_currentRunToActivate;
  boolean bl_isInTransition;
} Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32;

typedef struct 
{
  uint8 dt_currentMode;
  uint8 dt_requestedMode;
  uint8 dt_currentRunToActivate;
  boolean bl_isInTransition;
} Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1;

typedef struct 
{
  uint8 dt_currentMode;
  uint8 dt_requestedMode;
  uint8 dt_currentRunToActivate;
  boolean bl_isInTransition;
} Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface;

typedef struct 
{
  uint8 dt_currentMode;
  uint8 dt_requestedMode;
  uint8 dt_currentRunToActivate;
  boolean bl_isInTransition;
} Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent;

typedef struct 
{
  uint8 dt_currentMode;
  uint8 dt_requestedMode;
  uint8 dt_currentRunToActivate;
  boolean bl_isInTransition;
} Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_InitState_InitState;

typedef struct 
{
  EcuM_StateType dt_currentMode;
  EcuM_StateType dt_requestedMode;
  EcuM_StateType dt_currentRunToActivate;
  boolean bl_isInTransition;
} Rte_ActiveMode_Type_EcuM_currentMode_currentMode;

typedef struct 
{
  uint8 dt_currentMode;
  uint8 dt_requestedMode;
  uint8 dt_currentRunToActivate;
  boolean bl_isInTransition;
} Rte_ActiveMode_Type_WdgM_globalMode_currentMode;

typedef struct 
{
  uint8 dt_currentMode;
  uint8 dt_requestedMode;
  uint8 dt_currentRunToActivate;
  boolean bl_isInTransition;
} Rte_ActiveMode_Type_WdgM_mode_SE_Init_currentMode;

typedef union  
{
  struct
  {
    RTE_UINT32 EcuM_currentMode_EcuMode_ECUM_STATE_STARTUP_THREE :1;
    RTE_UINT32 EcuM_currentMode_EcuMode_ECUM_STATE_STARTUP_ONE :1;
    RTE_UINT32 EcuM_currentMode_EcuMode_ECUM_STATE_STARTUP_TWO :1;
  }bl_B;
  RTE_UINT32 u32_BitVector;
}Rte_SWC_AppMode_AppMode_Test_DisablingFlagType;

/******************************************************************************/
/*                 Mode Switch Internal Functions Prototypes                  */
/******************************************************************************/
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
extern FUNC(void, RTE_CODE) Rte_ModeMachineInitialization_EcucPartition_Main(void);
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/******************************************************************************/
/*                             SCHM MS Structures                             */
/******************************************************************************/
typedef struct 
{
  uint8 dt_currentMode;
  uint8 dt_requestedMode;
  uint8 dt_currentRunToActivate;
  boolean bl_isInTransition;
} Rte_ActiveMode_Type_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1;

typedef struct 
{
  uint8 dt_currentMode;
  uint8 dt_requestedMode;
  uint8 dt_currentRunToActivate;
  boolean bl_isInTransition;
} Rte_ActiveMode_Type_Dcm_DcmControlDTCSetting;

typedef struct 
{
  uint8 dt_currentMode;
  uint8 dt_requestedMode;
  uint8 dt_currentRunToActivate;
  boolean bl_isInTransition;
} Rte_ActiveMode_Type_Dcm_DcmDiagnosticSessionControl;

typedef struct 
{
  EcuM_StateType dt_currentMode;
  EcuM_StateType dt_requestedMode;
  EcuM_StateType dt_currentRunToActivate;
  boolean bl_isInTransition;
} Rte_ActiveMode_Type_BswM_modeSwitchPort_CurrentMode;

typedef struct 
{
  uint8 dt_currentMode;
  uint8 dt_requestedMode;
  uint8 dt_currentRunToActivate;
  boolean bl_isInTransition;
} Rte_ActiveMode_Type_Dcm_DcmSecurityAccess;

typedef struct 
{
  uint8 dt_currentMode;
  uint8 dt_requestedMode;
  uint8 dt_currentRunToActivate;
  boolean bl_isInTransition;
} Rte_ActiveMode_Type_Dcm_DcmApplicationUpdated;

typedef struct 
{
  uint8 dt_currentMode;
  uint8 dt_requestedMode;
  uint8 dt_currentRunToActivate;
  boolean bl_isInTransition;
} Rte_ActiveMode_Type_Dcm_DcmEcuReset;

typedef union
{
  struct
  {
    RTE_UINT32 EcuMode_ECUM_STATE_PREP_SHUTDOWN :1;
  }bl_B;
  RTE_UINT32 u32_BitVector;
}Rte_ComM_BswSE_ComM_MainFunction_ComMChannel_FD_CAN_1_DisablingFlagType;

typedef union
{
  struct
  {
    RTE_UINT32 EcuMode_ECUM_STATE_STARTUP_THREE :1;
    RTE_UINT32 EcuMode_ECUM_STATE_STARTUP_TWO :1;
    RTE_UINT32 EcuMode_ECUM_STATE_STARTUP_ONE :1;
  }bl_B;
  RTE_UINT32 u32_BitVector;
}Rte_DataLog_BswSE_DataLog_MainFunction_DisablingFlagType;

typedef union
{
  struct
  {
    RTE_UINT32 EcuMode_ECUM_STATE_SHUTDOWN :1;
  }bl_B;
  RTE_UINT32 u32_BitVector;
}Rte_WdgM_BswSE_WdgM_MainFunction_DisablingFlagType;

typedef union
{
  struct
  {
    RTE_UINT32 EcuMode_ECUM_STATE_SHUTDOWN :1;
  }bl_B;
  RTE_UINT32 u32_BitVector;
}Rte_Csm_BswSE_Csm_MainFunction_DisablingFlagType;

typedef union
{
  struct
  {
    RTE_UINT32 EcuMode_ECUM_STATE_STARTUP_ONE :1;
    RTE_UINT32 EcuMode_ECUM_STATE_STARTUP_TWO :1;
  }bl_B;
  RTE_UINT32 u32_BitVector;
}Rte_IoHwAb_BswSE_IoHwAb_IOM_10ms_DisablingFlagType;

typedef union
{
  struct
  {
    RTE_UINT32 EcuMode_ECUM_STATE_STARTUP_ONE :1;
    RTE_UINT32 EcuMode_ECUM_STATE_STARTUP_TWO :1;
  }bl_B;
  RTE_UINT32 u32_BitVector;
}Rte_CanCM_BswSE_CanCM_MainFunction_DisablingFlagType;

typedef union
{
  struct
  {
    RTE_UINT32 EcuMode_ECUM_STATE_SHUTDOWN :1;
  }bl_B;
  RTE_UINT32 u32_BitVector;
}Rte_KeyM_BswSE_KeyM_MainBackgroundFunction_DisablingFlagType;

typedef union
{
  struct
  {
    RTE_UINT32 EcuMode_ECUM_STATE_SHUTDOWN :1;
  }bl_B;
  RTE_UINT32 u32_BitVector;
}Rte_KeyM_BswSE_KeyM_MainFunction_DisablingFlagType;

/******************************************************************************/
/*               SchM Mode Switch Internal Function Prototypes                */
/******************************************************************************/
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
extern FUNC(void, RTE_CODE) SchM_ModeMachineInitialization_EcucPartition_Main(void);
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/******************************************************************************/
/*                            RTE EU/HN Structures                            */
/******************************************************************************/
typedef struct
{
  boolean bl_OvfFlag :1;
  boolean bl_QlimitFlag :1; 

  boolean bl_TackFlag : 1;
  boolean bl_ToutFlag : 1;
  boolean bl_TerrFlag : 1;
  boolean bl_TxLockFlag :1;
  boolean bl_XfrmSoftErrFlag : 1;
  boolean bl_XfrmHardErrFlag : 1;

  boolean bl_EuFlag :1;
  boolean bl_RxLockFlag :1;
  boolean bl_RxInvFlag :1;
  boolean bl_RxToutFlag :1;
  boolean bl_RxErrFlag :1;

} Rte_SRFlagType;

/******************************************************************************/
/*                          RTE Internal Prototypes                           */
/******************************************************************************/
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
extern FUNC(Std_ReturnType, RTE_CODE) Rte_TxDataTransformation_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms(P2CONST(MsgGr_E2E_FD_CAN_1_VESS_01_1000ms, AUTOMATIC, RTE_APPL_CONST) Data);
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
extern FUNC(void, RTE_CODE) Rte_IntStartPartition_EcucPartition_Main(void);
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
#define RTE_EcucPartition_NonTrusted_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
extern FUNC(void, RTE_CODE) Rte_IntStartPartition_EcucPartition_NonTrusted(void);
#define RTE_EcucPartition_NonTrusted_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
extern FUNC(void, RTE_CODE) SchM_IntStartPartition_EcucPartition_Main(void);
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
#define RTE_EcucPartition_NonTrusted_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
extern FUNC(void, RTE_CODE) SchM_IntStartPartition_EcucPartition_NonTrusted(void);
#define RTE_EcucPartition_NonTrusted_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
extern FUNC(void, RTE_CODE) RteModeManagerErrorReactions_EcucPartition_Main(void);
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_32
#include "Rte_MemMap.h"
extern VAR(uint32, RTE_DATA) Rte_Gu32_TotalBufferLength_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_32
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern CONST(Rte_ActiveMode_Type_Dcm_DcmApplicationUpdated, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_Dcm_DcmApplicationUpdated;
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_ActiveMode_Type_Dcm_DcmApplicationUpdated, RTE_DATA) Rte_Gst_ActiveMode_Dcm_DcmApplicationUpdated;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_8
#include "Rte_MemMap.h"
extern VAR(uint8, RTE_DATA) Rte_Gau8_XfrmBuffer_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms[RTE_BUFFER_SIZE_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms];
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_8
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_ComM_BswSE_ComM_MainFunction_ComMChannel_FD_CAN_1_DisablingFlagType, RTE_DATA) Rte_Gun_BitVector_ComM_BswSE_ComM_MainFunction_ComMChannel_FD_CAN_1;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern CONST(Rte_ActiveMode_Type_Dcm_DcmSecurityAccess, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_Dcm_DcmSecurityAccess;
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_ActiveMode_Type_Dcm_DcmSecurityAccess, RTE_DATA) Rte_Gst_ActiveMode_Dcm_DcmSecurityAccess;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_8
#include "Rte_MemMap.h"
extern VAR(uint8, RTE_DATA) Rte_Gdt_MSQ_c5d478a01163f838[RTE_MAXQSIZE_c5d478a01163f838];
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_8
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_32
#include "Rte_MemMap.h"
extern VAR(uint32, RTE_DATA) Rte_Gdt_WriteCntr_c5d478a01163f838;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_32
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_COMMON_START_SEC_VAR_CLEARED_ASIL_D_8
#include "Rte_MemMap.h"
extern VAR(uint8, RTE_DATA) Rte_Gu8_InitFlag[4];
#define RTE_COMMON_STOP_SEC_VAR_CLEARED_ASIL_D_8
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_IoHwAb_BswSE_IoHwAb_IOM_10ms_DisablingFlagType, RTE_DATA) Rte_Gun_BitVector_IoHwAb_BswSE_IoHwAb_IOM_10ms;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_NonTrusted_START_SEC_VAR_CLEARED_ASIL_D_8
#include "Rte_MemMap.h"
extern VAR(uint8, RTE_DATA) Rte_Gu8_PartitionRunning_EcucPartition_NonTrusted;
#define RTE_EcucPartition_NonTrusted_STOP_SEC_VAR_CLEARED_ASIL_D_8
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern CONST(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32;
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32, RTE_DATA) Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_MSFlagType, RTE_DATA) Rte_Gst_MSFlags_Tx_WdgM_globalMode_currentMode;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_MSFlagType, RTE_DATA) Rte_Gst_MSFlags_Rx_WdgM_globalMode_currentMode;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern CONST(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1;
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1, RTE_DATA) Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern CONST(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface;
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface, RTE_DATA) Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_8
#include "Rte_MemMap.h"
extern VAR(uint8, RTE_DATA) Rte_Gu8_BswM_Partition_Main_modeRequestPort_ComMMode_PNC32_ComMMode_PNC32;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_8
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_32
#include "Rte_MemMap.h"
extern VAR(uint32, RTE_DATA) Rte_Gdt_ReadCntr_c5d478a01163f838;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_32
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_KeyM_BswSE_KeyM_MainFunction_DisablingFlagType, RTE_DATA) Rte_Gun_BitVector_KeyM_BswSE_KeyM_MainFunction;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_8
#include "Rte_MemMap.h"
extern VAR(uint8, RTE_DATA) Rte_Gau8_E2EXfBuffer_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms[RTE_BUFFER_SIZE_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms];
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_8
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern CONST(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1;
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1, RTE_DATA) Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_8
#include "Rte_MemMap.h"
extern VAR(uint8, RTE_DATA) Rte_Gu8_PartitionRunning_EcucPartition_Main;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_8
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern CONST(MsgGr_E2E_FD_CAN_1_VESS_01_1000ms, RTE_CONST) Rte_Kdt_Initializer_Gst_ValidValue_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms;
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(MsgGr_E2E_FD_CAN_1_VESS_01_1000ms, RTE_DATA) Rte_Gst_ValidValue_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_DataLog_BswSE_DataLog_MainFunction_DisablingFlagType, RTE_DATA) Rte_Gun_BitVector_DataLog_BswSE_DataLog_MainFunction;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_KeyM_BswSE_KeyM_MainBackgroundFunction_DisablingFlagType, RTE_DATA) Rte_Gun_BitVector_KeyM_BswSE_KeyM_MainBackgroundFunction;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern CONST(Rte_ActiveMode_Type_Dcm_DcmDiagnosticSessionControl, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_Dcm_DcmDiagnosticSessionControl;
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_ActiveMode_Type_Dcm_DcmDiagnosticSessionControl, RTE_DATA) Rte_Gst_ActiveMode_Dcm_DcmDiagnosticSessionControl;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_16
#include "Rte_MemMap.h"
extern VAR(uint16, RTE_DATA) Rte_Gu16_TaskCounterValue_OsTask_ASW_FG1_10ms;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_16
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern CONST(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_InitState_InitState, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_InitState_InitState;
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_InitState_InitState, RTE_DATA) Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_InitState_InitState;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_CanCM_BswSE_CanCM_MainFunction_DisablingFlagType, RTE_DATA) Rte_Gun_BitVector_CanCM_BswSE_CanCM_MainFunction;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_BOOLEAN
#include "Rte_MemMap.h"
extern volatile VAR(boolean, RTE_DATA) Rte_ModeManagerErrorBehavior_EcucPartition_Main;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_BOOLEAN
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern CONST(Rte_ActiveMode_Type_EcuM_currentMode_currentMode, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_EcuM_currentMode_currentMode;
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_ActiveMode_Type_EcuM_currentMode_currentMode, RTE_DATA) Rte_Gst_ActiveMode_EcuM_currentMode_currentMode;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern CONST(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32;
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32, RTE_DATA) Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern CONST(Rte_ActiveMode_Type_Dcm_DcmControlDTCSetting, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_Dcm_DcmControlDTCSetting;
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_ActiveMode_Type_Dcm_DcmControlDTCSetting, RTE_DATA) Rte_Gst_ActiveMode_Dcm_DcmControlDTCSetting;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_SWC_AppMode_AppMode_Test_DisablingFlagType, RTE_DATA) Rte_Gun_BitVector_SWC_AppMode_AppMode_Test;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern CONST(Rte_ActiveMode_Type_BswM_modeSwitchPort_CurrentMode, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode;
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_ActiveMode_Type_BswM_modeSwitchPort_CurrentMode, RTE_DATA) Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern CONST(Rte_ActiveMode_Type_WdgM_mode_SE_Init_currentMode, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_WdgM_mode_SE_Init_currentMode;
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_ActiveMode_Type_WdgM_mode_SE_Init_currentMode, RTE_DATA) Rte_Gst_ActiveMode_WdgM_mode_SE_Init_currentMode;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern CONST(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32;
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32, RTE_DATA) Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern CONST(Rte_ActiveMode_Type_WdgM_globalMode_currentMode, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_WdgM_globalMode_currentMode;
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_ActiveMode_Type_WdgM_globalMode_currentMode, RTE_DATA) Rte_Gst_ActiveMode_WdgM_globalMode_currentMode;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_WdgM_BswSE_WdgM_MainFunction_DisablingFlagType, RTE_DATA) Rte_Gun_BitVector_WdgM_BswSE_WdgM_MainFunction;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern CONST(Rte_ActiveMode_Type_Dcm_DcmEcuReset, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_Dcm_DcmEcuReset;
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_ActiveMode_Type_Dcm_DcmEcuReset, RTE_DATA) Rte_Gst_ActiveMode_Dcm_DcmEcuReset;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_Csm_BswSE_Csm_MainFunction_DisablingFlagType, RTE_DATA) Rte_Gun_BitVector_Csm_BswSE_Csm_MainFunction;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern CONST(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent;
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent, RTE_DATA) Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern CONST(Rte_ActiveMode_Type_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1;
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_ActiveMode_Type_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1, RTE_DATA) Rte_Gst_ActiveMode_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.1 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_BswM_Partition_Main_EventFlagType, RTE_DATA) Rte_BswM_Partition_Main_Gdt_EventFlagType;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern VAR(Rte_SWC_AppMode_EventFlagType, RTE_DATA) Rte_SWC_AppMode_Gdt_EventFlagType;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
/* End of Internal Variables */

/******************************************************************************/
/*                 Compatibility between C/C++ Languages End                  */
/******************************************************************************/
#ifdef __cplusplus
}
#endif

/******************************************************************************/
/*                  Multiple Header Inclusion Protection End                  */
/******************************************************************************/
#endif

/******************************************************************************/
/*                              End of the file                               */
/******************************************************************************/
