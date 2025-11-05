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
**  Configuration\Definition\ECUConfigurationParameters.arxml                 **
**  Configuration\Definition\Os_ECU_Configuration_PDF_CYT3BB.arxml            **
**  Configuration\Ecu\ECUCD_EcucValueCollection.arxml                         **
**  Configuration\Ecu\Ecud_BswM.arxml                                         **
**  Configuration\Ecu\Ecud_CanIf.arxml                                        **
**  Configuration\Ecu\Ecud_CanSM.arxml                                        **
**  Configuration\Ecu\Ecud_CanTp.arxml                                        **
**  Configuration\Ecu\Ecud_CanTrcv.arxml                                      **
**  Configuration\Ecu\Ecud_Com.arxml                                          **
**  Configuration\Ecu\Ecud_ComM.arxml                                         **
**  Configuration\Ecu\Ecud_Crc.arxml                                          **
**  Configuration\Ecu\Ecud_CryIf.arxml                                        **
**  Configuration\Ecu\Ecud_Crypto_76_HaeModule.arxml                          **
**  Configuration\Ecu\Ecud_Csm.arxml                                          **
**  Configuration\Ecu\Ecud_Dcm.arxml                                          **
**  Configuration\Ecu\Ecud_Det.arxml                                          **
**  Configuration\Ecu\Ecud_EcuC.arxml                                         **
**  Configuration\Ecu\Ecud_EcuM.arxml                                         **
**  Configuration\Ecu\Ecud_Fota.arxml                                         **
**  Configuration\Ecu\Ecud_HwResource.arxml                                   **
**  Configuration\Ecu\Ecud_KeyM.arxml                                         **
**  Configuration\Ecu\Ecud_Mem_76_Pfls.arxml                                  **
**  Configuration\Ecu\Ecud_Os.arxml                                           **
**  Configuration\Ecu\Ecud_OsImp.arxml                                        **
**  Configuration\Ecu\Ecud_PduR.arxml                                         **
**  Configuration\Ecu\Ecud_Rte.arxml                                          **
**  Configuration\Ecu\Ecud_WdgIf.arxml                                        **
**  Configuration\Ecu\Ecud_WdgM.arxml                                         **
**  Configuration\Ecu\Mcal\Ecud_Can.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Dio.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Gpt.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Mcu.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Port.arxml                                    **
**  Configuration\Ecu\Mcal\Ecud_Resource.arxml                                **
**  Configuration\Ecu\Mcal\Ecud_Spi.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Wdg.arxml                                     **
**  Configuration\System\Bswmd\Bswmd_Adc.arxml                                **
**  Configuration\System\Bswmd\Bswmd_BswM.arxml                               **
**  Configuration\System\Bswmd\Bswmd_Can.arxml                                **
**  Configuration\System\Bswmd\Bswmd_Dio.arxml                                **
**  Configuration\System\Bswmd\Bswmd_Gpt.arxml                                **
**  Configuration\System\Bswmd\Bswmd_Mcu.arxml                                **
**  Configuration\System\Bswmd\Bswmd_Port.arxml                               **
**  Configuration\System\Bswmd\Bswmd_Spi.arxml                                **
**  Configuration\System\Bswmd\Bswmd_Wdg.arxml                                **
**  Configuration\System\Composition\EcuExtract.arxml                         **
**  Configuration\System\DBImport\FD_CAN_1.arxml                              **
**  Configuration\System\DataTypes\AUTOSAR_DataTypes.arxml                    **
**  Configuration\System\DataTypes\CanStack_DataTypes.arxml                   **
**  Configuration\System\DataTypes\ComStack_DataTypes.arxml                   **
**  Configuration\System\Swcd_App\App_Dcm.arxml                               **
**  Configuration\System\Swcd_App\App_Mode.arxml                              **
**  Configuration\System\Swcd_App\App_WdgM.arxml                              **
**  Configuration\System\Swcd_Bsw\MODE_PortInterfaces.arxml                   **
**  Configuration\System\Swcd_Bsw\Swcd_Bsw_BswM.arxml                         **
**  Generated\Bsw_Output\bswmd\Bswmd_CanIf.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_CanSM.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_CanTp.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_CanTrcv.arxml                            **
**  Generated\Bsw_Output\bswmd\Bswmd_ComM.arxml                               **
**  Generated\Bsw_Output\bswmd\Bswmd_Crc.arxml                                **
**  Generated\Bsw_Output\bswmd\Bswmd_CryIf.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_Crypto_76_HaeModule.arxml                **
**  Generated\Bsw_Output\bswmd\Bswmd_Csm.arxml                                **
**  Generated\Bsw_Output\bswmd\Bswmd_Dcm.arxml                                **
**  Generated\Bsw_Output\bswmd\Bswmd_Det.arxml                                **
**  Generated\Bsw_Output\bswmd\Bswmd_EcuM.arxml                               **
**  Generated\Bsw_Output\bswmd\Bswmd_Fota.arxml                               **
**  Generated\Bsw_Output\bswmd\Bswmd_KeyM.arxml                               **
**  Generated\Bsw_Output\bswmd\Bswmd_Mem_76_Pfls.arxml                        **
**  Generated\Bsw_Output\bswmd\Bswmd_Os.arxml                                 **
**  Generated\Bsw_Output\bswmd\Bswmd_OsImp.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_PduR.arxml                               **
**  Generated\Bsw_Output\bswmd\Bswmd_WdgIf.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_WdgM.arxml                               **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_ComM.arxml                             **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_Csm.arxml                              **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_Dcm.arxml                              **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_Det.arxml                              **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_EcuM.arxml                             **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_Fota.arxml                             **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_KeyM.arxml                             **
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
/* This keyword is used for unused function variables */
#define RTE_UNUSED(variable) (void) variable

/******************************************************************************/
/*                         RTE Event Flags Structures                         */
/******************************************************************************/
typedef struct
{
  RTE_UINT32 RTE_DRE_BswM_Immediate_SwcModeRequest_ComMMode_FD_CAN_1_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_54e83aba74aff75a :1;
} Rte_BswM_Partition_Main_EventFlagType;

typedef struct
{
  RTE_UINT32 RTE_DRE_BswM_Immediate_SwcModeRequest_ComMMode_FD_CAN_1_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_54e83aba74aff75a :1;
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
} Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1;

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
