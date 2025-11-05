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
**  SRC-MODULE: BswM_Cfg.c                                                    **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR BswM Module                                           **
**                                                                            **
**  PURPOSE   : Define configuration data                                     **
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
**                      Include Section                                       **
*******************************************************************************/
#include "BswM_Generated_Types.h"
#include "BswM_Rule.h"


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
#include "SchM_BswM.h"


/*******************************************************************************
**                      Initialization Structure                              **
*******************************************************************************/

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
/* Structure for Rule Property Partition  */
CONST(BswM_RuleInitPropertyType, BSWM_CONST) BswM_RuleInitProperty[BSWM_TOTAL_RULES] =
{
  /* Rule 0 - 0 */
  {
    /* *PtrRuleFunction */
    &Rule_CanBorNotification_FD_CAN_1_COMPLETE,
    
    /* RuleInitState */
    BSWM_TRUE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 1 - 1 */
  {
    /* *PtrRuleFunction */
    &Rule_CanBorNotification_FD_CAN_1_START,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 2 - 2 */
  {
    /* *PtrRuleFunction */
    &Rule_CanStateNotification_FD_CAN_1_BUS_OFF,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 3 - 3 */
  {
    /* *PtrRuleFunction */
    &Rule_CanStateNotification_FD_CAN_1_CHANGE_BAUDRATE,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 4 - 4 */
  {
    /* *PtrRuleFunction */
    &Rule_CanStateNotification_FD_CAN_1_FULL_COM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 5 - 5 */
  {
    /* *PtrRuleFunction */
    &Rule_CanStateNotification_FD_CAN_1_NO_COM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 6 - 6 */
  {
    /* *PtrRuleFunction */
    &Rule_CanStateNotification_FD_CAN_1_SILENT_COM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 7 - 7 */
  {
    /* *PtrRuleFunction */
    &Rule_ComModeNotification_FD_CAN_1_FULL_COM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 8 - 8 */
  {
    /* *PtrRuleFunction */
    &Rule_ComModeNotification_FD_CAN_1_NO_COM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 9 - 9 */
  {
    /* *PtrRuleFunction */
    &Rule_ComModeNotification_FD_CAN_1_SILENT_COM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 10 - 10 */
  {
    /* *PtrRuleFunction */
    &Rule_ComModeRequest_FD_CAN_1_FULL_COM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 11 - 11 */
  {
    /* *PtrRuleFunction */
    &Rule_ComModeRequest_FD_CAN_1_NO_COM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 12 - 12 */
  {
    /* *PtrRuleFunction */
    &Rule_EcuState_BackToRun,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 13 - 13 */
  {
    /* *PtrRuleFunction */
    &Rule_EcuState_InitiateShutdown,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 14 - 14 */
  {
    /* *PtrRuleFunction */
    &Rule_EcuState_Off,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 15 - 15 */
  {
    /* *PtrRuleFunction */
    &Rule_EcuState_PostRun,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 16 - 16 */
  {
    /* *PtrRuleFunction */
    &Rule_EcuState_Reset,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 17 - 17 */
  {
    /* *PtrRuleFunction */
    &Rule_EcuState_Run,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 18 - 18 */
  {
    /* *PtrRuleFunction */
    &Rule_EcuState_Sleep,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 19 - 19 */
  {
    /* *PtrRuleFunction */
    &Rule_EcuState_StartUpTwo,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 20 - 20 */
  {
    /* *PtrRuleFunction */
    &Rule_EcuState_WakeUp,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 21 - 21 */
  {
    /* *PtrRuleFunction */
    &Rule_WakeupEventNotification_EXTERNAL_WDG,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 22 - 22 */
  {
    /* *PtrRuleFunction */
    &Rule_WakeupEventNotification_FD_CAN_1_RX,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 23 - 23 */
  {
    /* *PtrRuleFunction */
    &Rule_WakeupEventNotification_FD_CAN_1_RX_POLL,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 24 - 24 */
  {
    /* *PtrRuleFunction */
    &Rule_WakeupEventNotification_GPT,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 25 - 25 */
  {
    /* *PtrRuleFunction */
    &Rule_WakeupEventNotification_INTERNAL_RESET,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 26 - 26 */
  {
    /* *PtrRuleFunction */
    &Rule_WakeupEventNotification_INTERNAL_WDG,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 27 - 27 */
  {
    /* *PtrRuleFunction */
    &Rule_WakeupEventNotification_POWER,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 28 - 28 */
  {
    /* *PtrRuleFunction */
    &Rule_WakeupEventNotification_RESET,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 29 - 29 */
  {
    /* *PtrRuleFunction */
    &Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 30 - 30 */
  {
    /* *PtrRuleFunction */
    &Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 31 - 31 */
  {
    /* *PtrRuleFunction */
    &Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM_NM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 32 - 32 */
  {
    /* *PtrRuleFunction */
    &Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 33 - 33 */
  {
    /* *PtrRuleFunction */
    &Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORMAL,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 34 - 34 */
  {
    /* *PtrRuleFunction */
    &Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORM_NM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 35 - 35 */
  {
    /* *PtrRuleFunction */
    &Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 36 - 36 */
  {
    /* *PtrRuleFunction */
    &Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 37 - 37 */
  {
    /* *PtrRuleFunction */
    &Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM_NM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 38 - 38 */
  {
    /* *PtrRuleFunction */
    &Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 39 - 39 */
  {
    /* *PtrRuleFunction */
    &Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 40 - 40 */
  {
    /* *PtrRuleFunction */
    &Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM_NM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 41 - 41 */
  {
    /* *PtrRuleFunction */
    &Rule_modeNotificationPort_DcmControlDTCSetting_DCM_DISABLEDTCSETTING,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 42 - 42 */
  {
    /* *PtrRuleFunction */
    &Rule_modeNotificationPort_DcmControlDTCSetting_DCM_ENABLEDTCSETTING,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 43 - 43 */
  {
    /* *PtrRuleFunction */
    &Rule_modeNotificationPort_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 44 - 44 */
  {
    /* *PtrRuleFunction */
    &Rule_modeNotificationPort_DcmDiagnosticSessionControl_DCM_EXTENDED_DIAGNOSTIC_SESSION,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 45 - 45 */
  {
    /* *PtrRuleFunction */
    &Rule_modeNotificationPort_DcmDiagnosticSessionControl_DCM_PROGRAMMING_SESSION,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 46 - 46 */
  {
    /* *PtrRuleFunction */
    &Rule_modeNotificationPort_DcmEcuReset_DCM_EXECUTE,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 47 - 47 */
  {
    /* *PtrRuleFunction */
    &Rule_modeNotificationPort_DcmEcuReset_DCM_HARD,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 48 - 48 */
  {
    /* *PtrRuleFunction */
    &Rule_modeNotificationPort_DcmEcuReset_DCM_JUMPTOBOOTLOADER,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 49 - 49 */
  {
    /* *PtrRuleFunction */
    &Rule_modeNotificationPort_DcmEcuReset_DCM_JUMPTOSYSSUPPLIERBOOTLOADER,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 50 - 50 */
  {
    /* *PtrRuleFunction */
    &Rule_modeNotificationPort_DcmEcuReset_DCM_KEYONOFF,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 51 - 51 */
  {
    /* *PtrRuleFunction */
    &Rule_modeNotificationPort_DcmEcuReset_DCM_NONE,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 52 - 52 */
  {
    /* *PtrRuleFunction */
    &Rule_modeNotificationPort_DcmEcuReset_DCM_SOFT,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  }
};

#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
/* Structure for CanSM Mode Indication Property */
CONST(BswM_CanSMIndicationPropertyType, BSWM_CONST) BswM_CanSMIndicationProperty[BSWM_TOTAL_PORTS_OF_CANSM_INDICATION] =
{
  /* 0 - 0 */
  {
    /* *ptrRuleId */
    &BswM_RuleIdList[0],
    
    /* TotalRules */
    0x05U,
    
    /* NetworkId */
    0x00U,
    
    /* ModeInitValue */
    CANSM_BSWM_NO_COMMUNICATION,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  }
};

/* BswM_CanSMCurrentIcomProperty (not be generated) */ 
/* BswM_ComMInitiateResetProperty (not be generated) */ 
/* Structure for ComM Mode Indication Property */
CONST(BswM_ComMIndicationPropertyType, BSWM_CONST) BswM_ComMIndicationProperty[BSWM_TOTAL_PORTS_OF_COMM_INDICATION] =
{
  /* 0 - 0 */
  {
    /* *ptrRuleId */
    &BswM_RuleIdList[5],
    
    /* TotalRules */
    0x04U,
    
    /* NetworkId */
    0x00U,
    
    /* ModeInitValue */
    COMM_NO_COMMUNICATION,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  }
};

/* BswM_ComMPncIndicationProperty (not be generated) */ 
/* BswM_DcmComRequestProperty (not be generated) */ 
/* BswM_DcmApplicationUpdatedProperty (not be generated) */ 
/* Structure for EcuM Indication Property */
CONST(BswM_EcuMIndicationPropertyType, BSWM_CONST) BswM_EcuMIndicationProperty[BSWM_TOTAL_PORTS_OF_ECUM_INDICATION] =
{
  /* 0 - 0 */
  {
    /* *ptrRuleId */
    &BswM_RuleIdList[9],
    
    /* TotalRules */
    0x08U,
    
    /* ModeInitValue */
    ECUM_STATE_STARTUP_ONE,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  }
};

/* Structure for EcuM Run Request Indication Property */
CONST(BswM_EcuMRunRequestPropertyType, BSWM_CONST) BswM_EcuMRunRequestProperty[BSWM_TOTAL_PORTS_OF_ECUM_RUN_REQUEST_INDICATION] =
{
  /* 0 - 0 */
  {
    /* *ptrRuleId */
    &BswM_RuleIdList[17],
    
    /* TotalRules */
    0x04U,
    
    /* RUNRequestIndication */
    ECUM_STATE_APP_POST_RUN,
    
    /* ModeInitValue */
    ECUM_RUNSTATUS_UNKNOWN,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  },
  
  /* 1 - 1 */
  {
    /* *ptrRuleId */
    &BswM_RuleIdList[21],
    
    /* TotalRules */
    0x05U,
    
    /* RUNRequestIndication */
    ECUM_STATE_APP_RUN,
    
    /* ModeInitValue */
    ECUM_RUNSTATUS_UNKNOWN,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  }
};

/* Structure for EcuM Wakeup state Indication Property */
CONST(BswM_EcuMWakeupIndicationPropertyType, BSWM_CONST) BswM_EcuMWakeupIndicationProperty[BSWM_TOTAL_PORTS_OF_ECUM_WAKEUP_SOURCE] =
{
  /* 0 - 0 */
  {
    /* *ptrRuleId */
    &BswM_RuleIdList[26],
    
    /* TotalRules */
    0x02U,
    
    /* EcuMWakeupSourceId */
    0x00000010U,
    
    /* ModeInitValue */
    ECUM_WKSTATUS_NONE,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  },
  
  /* 1 - 1 */
  {
    /* *ptrRuleId */
    &BswM_RuleIdList[28],
    
    /* TotalRules */
    0x02U,
    
    /* EcuMWakeupSourceId */
    0x00000080U,
    
    /* ModeInitValue */
    ECUM_WKSTATUS_NONE,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  },
  
  /* 2 - 2 */
  {
    /* *ptrRuleId */
    &BswM_RuleIdList[30],
    
    /* TotalRules */
    0x02U,
    
    /* EcuMWakeupSourceId */
    0x00000040U,
    
    /* ModeInitValue */
    ECUM_WKSTATUS_NONE,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  },
  
  /* 3 - 3 */
  {
    /* *ptrRuleId */
    &BswM_RuleIdList[32],
    
    /* TotalRules */
    0x02U,
    
    /* EcuMWakeupSourceId */
    0x00000020U,
    
    /* ModeInitValue */
    ECUM_WKSTATUS_NONE,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  },
  
  /* 4 - 4 */
  {
    /* *ptrRuleId */
    &BswM_RuleIdList[34],
    
    /* TotalRules */
    0x02U,
    
    /* EcuMWakeupSourceId */
    0x00000004U,
    
    /* ModeInitValue */
    ECUM_WKSTATUS_NONE,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  },
  
  /* 5 - 5 */
  {
    /* *ptrRuleId */
    &BswM_RuleIdList[36],
    
    /* TotalRules */
    0x02U,
    
    /* EcuMWakeupSourceId */
    0x00000008U,
    
    /* ModeInitValue */
    ECUM_WKSTATUS_NONE,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  },
  
  /* 6 - 6 */
  {
    /* *ptrRuleId */
    &BswM_RuleIdList[38],
    
    /* TotalRules */
    0x02U,
    
    /* EcuMWakeupSourceId */
    0x00000001U,
    
    /* ModeInitValue */
    ECUM_WKSTATUS_NONE,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  },
  
  /* 7 - 7 */
  {
    /* *ptrRuleId */
    &BswM_RuleIdList[40],
    
    /* TotalRules */
    0x02U,
    
    /* EcuMWakeupSourceId */
    0x00000002U,
    
    /* ModeInitValue */
    ECUM_WKSTATUS_NONE,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  }
};

/* BswM_EthIfPortGroupProperty (not be generated) */ 
/* BswM_EthSMIndicationProperty (not be generated) */ 
/* Structure for Generic Request Property */
CONST(BswM_GenericRequestPropertyType, BSWM_CONST) BswM_GenericRequestProperty[BSWM_TOTAL_PORTS_OF_GENERIC_REQUEST] =
{
  /* 0 - 0 */
  {
    /* *ptrRuleId */
    &BswM_RuleIdList[42],
    
    /* TotalRules */
    0x02U,
    
    /* ModeRequesterId */
    0x008CU,
    
    /* ModeInitValue */
    (BswM_ModeType)CANSM_BSWM_BOR_COMPLETE,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  },
  
  /* 1 - 1 */
  {
    /* *ptrRuleId */
    &BswM_RuleIdList[44],
    
    /* TotalRules */
    0x04U,
    
    /* ModeRequesterId */
    0x0065U,
    
    /* ModeInitValue */
    (BswM_ModeType)ECUM_REQUEST_RUN,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  }
};

/* BswM_J1939DcmBroadcastStatusProperty (not be generated) */ 
/* BswM_J1939NmIndicationProperty (not be generated) */ 
/* BswM_LinSMIndicationProperty (not be generated) */ 
/* BswM_LinScheduleIndicationProperty (not be generated) */ 
/* BswM_LinTpModeRequestProperty (not be generated) */ 
/* BswM_NmCarWakeUpIndicationProperty (not be generated) */ 
/* BswM_NvMBlockModeIndicationProperty (not be generated) */ 
/* BswM_NvMJobModeIndicationProperty (not be generated) */ 
/* BswM_PartitionRestartedProperty (not be generated) */ 
/* BswM_SdClientServiceProperty (not be generated) */ 
/* BswM_SdConsumedEventGroupProperty (not be generated) */ 
/* BswM_SdEventHandlerProperty (not be generated) */ 
/* BswM_TimerProperty (not be generated) */ 
/* BswM_WdgMPartitionResetProperty (not be generated) */ 
/* Structure for Bsw Mode Notification Property */
CONST(BswM_BswModeNotificationPropertyType, BSWM_CONST) BswM_BswModeNotificationProperty[BSWM_TOTAL_PORTS_OF_BSW_MODE_NOTIFICATION] =
{
  /* 0 - 0 */
  {
    /* *ptrRuleId */
    &BswM_RuleIdList[48],
    
    /* TotalRules */
    0x0CU,
    
    /* ModeInitValue */
    (BswM_ModeDeclarationType)DCM_ENABLE_RX_TX_NORM_NM,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  },
  
  /* 1 - 1 */
  {
    /* *ptrRuleId */
    &BswM_RuleIdList[60],
    
    /* TotalRules */
    0x02U,
    
    /* ModeInitValue */
    (BswM_ModeDeclarationType)DCM_ENABLEDTCSETTING,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  },
  
  /* 2 - 2 */
  {
    /* *ptrRuleId */
    &BswM_RuleIdList[62],
    
    /* TotalRules */
    0x03U,
    
    /* ModeInitValue */
    (BswM_ModeDeclarationType)DCM_DEFAULT_SESSION,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  },
  
  /* 3 - 3 */
  {
    /* *ptrRuleId */
    &BswM_RuleIdList[65],
    
    /* TotalRules */
    0x07U,
    
    /* ModeInitValue */
    (BswM_ModeDeclarationType)DCM_NONE,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  }
};

/* Structure for Swc Mode Request Property */
CONST(BswM_SwcModeRequestPropertyType, BSWM_CONST) BswM_SwcModeRequestProperty[BSWM_TOTAL_PORTS_OF_SWC_MODE_REQUEST] =
{
  /* 0 - 0 */
  {
    /* *ptrRuleId */
    &BswM_RuleIdList[72],
    
    /* TotalRules */
    0x02U,
    
    /* ModeInitValueStatus */
    BSWM_INVALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  }
};

/* BswM_SwcModeNotificationProperty (not be generated) */ 
#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"


/* BswM_PduGroupSwitchProperty (not be generated) */ 
/* BswM_DMControlProperty (not be generated) */ 
/* BswM_PduRouterControlProperty (not be generated) */ 
/* BswM_TriggerIpduSendProperty (not be generated) */ 

/* BswM_PduGroupList (not be generated) */ 
/* BswM_DMPduGroupList (not be generated) */ 
/* BswM_PduRoutingList (not be generated) */ 
/* BswM_IpduList (not be generated) */ 


#define BSWM_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
/* Array for Total Rules of Mode Request Port */
CONST(BswM_RuleIdType, BSWM_CONST) BswM_RuleIdList[BSWM_TOTAL_RULE_IDS] =
{
     2,    3,    4,    5,    6,    7,    8,    9,   18,   12,
    13,   14,   15,   16,   17,   19,   20,   12,   13,   15,
    18,   12,   13,   15,   17,   18,   20,   21,   20,   23,
    20,   22,   20,   24,   20,   25,   20,   26,   20,   27,
    20,   28,    0,    1,   13,   14,   16,   18,   29,   30,
    31,   32,   33,   34,   35,   36,   37,   38,   39,   40,
    41,   42,   43,   44,   45,   46,   47,   48,   49,   50,
    51,   52,   10,   11
};

#define BSWM_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"




/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/

/*******************************************************************************
**                PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-end MISRA-C3:D4.4 [Justified:Medium] "Comment for explain aspects of the code" */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
