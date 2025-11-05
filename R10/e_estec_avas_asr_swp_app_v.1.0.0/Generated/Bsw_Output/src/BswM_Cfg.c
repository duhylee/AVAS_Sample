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
#include "BswM_Generated_Types.h"
#include "BswM_Rule.h"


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
#include "SchM_BswM.h"


/*******************************************************************************
**                      Initialization Structure                              **
*******************************************************************************/

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
#define BSWM_ECUCPARTITION_MAIN_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
/* Structure for Rule Property Partition ECUCPARTITION_MAIN_ */
CONST(BswM_RuleInitPropertyType, BSWM_CONST) BswM_ECUCPARTITION_MAIN_RuleInitProperty[BSWM_ECUCPARTITION_MAIN_TOTAL_RULES] =
{
  /* Rule 0 - 0 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_CanBorNotification_FD_CAN_1_COMPLETE,
    
    /* RuleInitState */
    BSWM_TRUE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 1 - 1 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_CanBorNotification_FD_CAN_1_START,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 2 - 2 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_CanStateNotification_FD_CAN_1_BUS_OFF,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 3 - 3 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_CanStateNotification_FD_CAN_1_CHANGE_BAUDRATE,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 4 - 4 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_CanStateNotification_FD_CAN_1_FULL_COM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 5 - 5 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_CanStateNotification_FD_CAN_1_NO_COM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 6 - 6 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_CanStateNotification_FD_CAN_1_SILENT_COM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 7 - 7 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_DISABLE_NM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 8 - 8 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_DISABLE_NM_TimerisNotStopped,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 9 - 9 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_ENABLE_NM,
    
    /* RuleInitState */
    BSWM_TRUE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 10 - 10 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_ENABLE_NM_TimerisNotStarted,
    
    /* RuleInitState */
    BSWM_TRUE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 11 - 11 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_PNC32_DISABLE_DM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 12 - 12 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_PNC32_DISABLE_RX,
    
    /* RuleInitState */
    BSWM_TRUE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 13 - 13 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_PNC32_DISABLE_TX,
    
    /* RuleInitState */
    BSWM_TRUE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 14 - 14 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_PNC32_ENABLE_DM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 15 - 15 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_PNC32_ENABLE_RX,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 16 - 16 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_PNC32_ENABLE_TX,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 17 - 17 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_ComModeNotification_FD_CAN_1_FULL_COM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 18 - 18 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_ComModeNotification_FD_CAN_1_NO_COM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 19 - 19 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_ComModeNotification_FD_CAN_1_SILENT_COM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 20 - 20 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_ComModeNotification_PNC32_PNC_NO_COMMUNICATION,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 21 - 21 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_ComModeNotification_PNC32_PNC_PREPARE_SLEEP,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 22 - 22 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_ComModeNotification_PNC32_PNC_READY_SLEEP,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 23 - 23 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_ComModeNotification_PNC32_PNC_REQUESTED,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 24 - 24 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_ComModeRequest_PNC32_FULL_COM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 25 - 25 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_ComModeRequest_PNC32_NO_COM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 26 - 26 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_Dem_NvMWriteData,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 27 - 27 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_EcuState_BackToRun,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 28 - 28 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_EcuState_InitiateShutdown,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 29 - 29 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_EcuState_Off,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 30 - 30 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_EcuState_PostRun,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 31 - 31 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_EcuState_Reset,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 32 - 32 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_EcuState_Run,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 33 - 33 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_EcuState_Sleep,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 34 - 34 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_EcuState_StartUpThree,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 35 - 35 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_EcuState_StartUpTwo,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 36 - 36 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_EcuState_WakeUp,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 37 - 37 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_NvMLowPowerAllow,
    
    /* RuleInitState */
    BSWM_TRUE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 38 - 38 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_WakeupEventNotification_EXTERNAL_WDG,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 39 - 39 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_WakeupEventNotification_FD_CAN_1_RX,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 40 - 40 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_WakeupEventNotification_FD_CAN_1_RX_POLL,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 41 - 41 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_WakeupEventNotification_GPT,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 42 - 42 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_WakeupEventNotification_INTERNAL_RESET,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 43 - 43 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_WakeupEventNotification_INTERNAL_WDG,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 44 - 44 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_WakeupEventNotification_POWER,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 45 - 45 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_WakeupEventNotification_RESET,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 46 - 46 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 47 - 47 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 48 - 48 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM_NM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 49 - 49 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 50 - 50 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORMAL,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 51 - 51 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORM_NM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 52 - 52 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 53 - 53 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 54 - 54 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM_NM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 55 - 55 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 56 - 56 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 57 - 57 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM_NM,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 58 - 58 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmControlDTCSetting_DCM_DISABLEDTCSETTING,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 59 - 59 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmControlDTCSetting_DCM_ENABLEDTCSETTING,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 60 - 60 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 61 - 61 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmDiagnosticSessionControl_DCM_EXTENDED_DIAGNOSTIC_SESSION,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 62 - 62 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmDiagnosticSessionControl_DCM_PROGRAMMING_SESSION,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 63 - 63 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_EXECUTE,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 64 - 64 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_HARD,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 65 - 65 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_JUMPTOBOOTLOADER,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 66 - 66 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_JUMPTOSYSSUPPLIERBOOTLOADER,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 67 - 67 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_KEYONOFF,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 68 - 68 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_NONE,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  },
  
  /* Rule 69 - 69 */
  {
    /* *PtrRuleFunction */
    &ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_SOFT,
    
    /* RuleInitState */
    BSWM_FALSE,
    
    /* NestedExecutionOnly */
    BSWM_FALSE
  }
};

#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_ECUCPARTITION_MAIN_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
/* Structure for CanSM Mode Indication Property */
CONST(BswM_CanSMIndicationPropertyType, BSWM_CONST) BswM_ECUCPARTITION_MAIN_CanSMIndicationProperty[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_CANSM_INDICATION] =
{
  /* 0 - 0 */
  {
    /* *ptrRuleId */
    &BswM_ECUCPARTITION_MAIN_RuleIdList[0],
    
    /* TotalRules */
    0x07U,
    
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

/* BswM_ECUCPARTITION_MAIN_CanSMCurrentIcomProperty (not be generated) */ 
/* BswM_ECUCPARTITION_MAIN_ComMInitiateResetProperty (not be generated) */ 
/* Structure for ComM Mode Indication Property */
CONST(BswM_ComMIndicationPropertyType, BSWM_CONST) BswM_ECUCPARTITION_MAIN_ComMIndicationProperty[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_COMM_INDICATION] =
{
  /* 0 - 0 */
  {
    /* *ptrRuleId */
    &BswM_ECUCPARTITION_MAIN_RuleIdList[7],
    
    /* TotalRules */
    0x0AU,
    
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

/* Structure for ComM Pnc Mode Indication Property */
CONST(BswM_ComMPNCIndicationPropertyType, BSWM_CONST) BswM_ECUCPARTITION_MAIN_ComMPncIndicationProperty[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_COMM_PNC_REQUEST] =
{
  /* 0 - 0 */
  {
    /* *ptrRuleId */
    &BswM_ECUCPARTITION_MAIN_RuleIdList[17],
    
    /* TotalRules */
    0x06U,
    
    /* NetworkId */
    0x20U,
    
    /* ModeInitValue */
    COMM_PNC_NO_COMMUNICATION,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  },
  
  /* 1 - 1 */
  {
    /* *ptrRuleId */
    &BswM_ECUCPARTITION_MAIN_RuleIdList[23],
    
    /* TotalRules */
    0x04U,
    
    /* NetworkId */
    0x20U,
    
    /* ModeInitValue */
    COMM_PNC_NO_COMMUNICATION,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  }
};

/* Structure for Dcm Mode Indication Property */
CONST(BswM_DcmCommunicationRequestPropertyType, BSWM_CONST) BswM_ECUCPARTITION_MAIN_DcmComRequestProperty[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_DCM_COM_REQUEST] =
{
  /* 0 - 0 */
  {
    /* *ptrRuleId */
    &BswM_ECUCPARTITION_MAIN_RuleIdList[27],
    
    /* TotalRules */
    0x06U,
    
    /* NetworkId */
    0x00U,
    
    /* ModeInitValue */
    DCM_ENABLE_RX_TX_NORM_NM,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  }
};

/* BswM_ECUCPARTITION_MAIN_DcmApplicationUpdatedProperty (not be generated) */ 
/* Structure for EcuM Indication Property */
CONST(BswM_EcuMIndicationPropertyType, BSWM_CONST) BswM_ECUCPARTITION_MAIN_EcuMIndicationProperty[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_ECUM_INDICATION] =
{
  /* 0 - 0 */
  {
    /* *ptrRuleId */
    &BswM_ECUCPARTITION_MAIN_RuleIdList[33],
    
    /* TotalRules */
    0x09U,
    
    /* ModeInitValue */
    ECUM_STATE_STARTUP_ONE,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  }
};

/* Structure for EcuM Run Request Indication Property */
CONST(BswM_EcuMRunRequestPropertyType, BSWM_CONST) BswM_ECUCPARTITION_MAIN_EcuMRunRequestProperty[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_ECUM_RUN_REQUEST_INDICATION] =
{
  /* 0 - 0 */
  {
    /* *ptrRuleId */
    &BswM_ECUCPARTITION_MAIN_RuleIdList[42],
    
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
    &BswM_ECUCPARTITION_MAIN_RuleIdList[46],
    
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
CONST(BswM_EcuMWakeupIndicationPropertyType, BSWM_CONST) BswM_ECUCPARTITION_MAIN_EcuMWakeupIndicationProperty[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_ECUM_WAKEUP_SOURCE] =
{
  /* 0 - 0 */
  {
    /* *ptrRuleId */
    &BswM_ECUCPARTITION_MAIN_RuleIdList[51],
    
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
    &BswM_ECUCPARTITION_MAIN_RuleIdList[53],
    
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
    &BswM_ECUCPARTITION_MAIN_RuleIdList[55],
    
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
    &BswM_ECUCPARTITION_MAIN_RuleIdList[57],
    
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
    &BswM_ECUCPARTITION_MAIN_RuleIdList[59],
    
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
    &BswM_ECUCPARTITION_MAIN_RuleIdList[61],
    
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
    &BswM_ECUCPARTITION_MAIN_RuleIdList[63],
    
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
    &BswM_ECUCPARTITION_MAIN_RuleIdList[65],
    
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

/* BswM_ECUCPARTITION_MAIN_EthIfPortGroupProperty (not be generated) */ 
/* BswM_ECUCPARTITION_MAIN_EthSMIndicationProperty (not be generated) */ 
/* Structure for Generic Request Property */
CONST(BswM_GenericRequestPropertyType, BSWM_CONST) BswM_ECUCPARTITION_MAIN_GenericRequestProperty[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_GENERIC_REQUEST] =
{
  /* 0 - 0 */
  {
    /* *ptrRuleId */
    &BswM_ECUCPARTITION_MAIN_RuleIdList[67],
    
    /* TotalRules */
    0x04U,
    
    /* ModeRequesterId */
    0x00F1U,
    
    /* ModeInitValue */
    (BswM_ModeType)CANCM_COMM_STAT_RX_DISABLED,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  },
  
  /* 1 - 1 */
  {
    /* *ptrRuleId */
    &BswM_ECUCPARTITION_MAIN_RuleIdList[71],
    
    /* TotalRules */
    0x02U,
    
    /* ModeRequesterId */
    0x00F0U,
    
    /* ModeInitValue */
    (BswM_ModeType)CANCM_COMM_STAT_TX_DISABLED,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  },
  
  /* 2 - 2 */
  {
    /* *ptrRuleId */
    &BswM_ECUCPARTITION_MAIN_RuleIdList[73],
    
    /* TotalRules */
    0x04U,
    
    /* ModeRequesterId */
    0x00F2U,
    
    /* ModeInitValue */
    (BswM_ModeType)CANCM_VOL_MODE_NORMAL,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  },
  
  /* 3 - 3 */
  {
    /* *ptrRuleId */
    &BswM_ECUCPARTITION_MAIN_RuleIdList[77],
    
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
  
  /* 4 - 4 */
  {
    /* *ptrRuleId */
    &BswM_ECUCPARTITION_MAIN_RuleIdList[79],
    
    /* TotalRules */
    0x01U,
    
    /* ModeRequesterId */
    0x0036U,
    
    /* ModeInitValue */
    (BswM_ModeType)DEM_BSWM_MODE_DEFAULT,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  },
  
  /* 5 - 5 */
  {
    /* *ptrRuleId */
    &BswM_ECUCPARTITION_MAIN_RuleIdList[80],
    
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
  },
  
  /* 6 - 6 */
  {
    /* *ptrRuleId */
    &BswM_ECUCPARTITION_MAIN_RuleIdList[84],
    
    /* TotalRules */
    0x02U,
    
    /* ModeRequesterId */
    0x0014U,
    
    /* ModeInitValue */
    (BswM_ModeType)NVM_LOWPOWER_ALLOW,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  }
};

/* BswM_ECUCPARTITION_MAIN_J1939DcmBroadcastStatusProperty (not be generated) */ 
/* BswM_ECUCPARTITION_MAIN_J1939NmIndicationProperty (not be generated) */ 
/* BswM_ECUCPARTITION_MAIN_LinSMIndicationProperty (not be generated) */ 
/* BswM_ECUCPARTITION_MAIN_LinScheduleIndicationProperty (not be generated) */ 
/* BswM_ECUCPARTITION_MAIN_LinTpModeRequestProperty (not be generated) */ 
/* BswM_ECUCPARTITION_MAIN_NmCarWakeUpIndicationProperty (not be generated) */ 
/* BswM_ECUCPARTITION_MAIN_NvMBlockModeIndicationProperty (not be generated) */ 
/* Structure for NvM Multi Block Indication Property */
CONST(BswM_NvMJobModeIndicationPropertyType, BSWM_CONST) BswM_ECUCPARTITION_MAIN_NvMJobModeIndicationProperty[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_NVM_CURRENT_JOB_MODE] =
{
  /* 0 - 0 */
  {
    /* *ptrRuleId */
    &BswM_ECUCPARTITION_MAIN_RuleIdList[86],
    
    /* TotalRules */
    0x01U,
    
    /* MultiBlockRequest */
    NVM_READ_ALL,
    
    /* ModeInitValue */
    NVM_MAXVALUE,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  },
  
  /* 1 - 1 */
  {
    /* *ptrRuleId */
    &BswM_ECUCPARTITION_MAIN_RuleIdList[87],
    
    /* TotalRules */
    0x02U,
    
    /* MultiBlockRequest */
    NVM_WRITE_ALL,
    
    /* ModeInitValue */
    NVM_MAXVALUE,
    
    /* ModeInitValueStatus */
    BSWM_VALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  }
};

/* BswM_ECUCPARTITION_MAIN_PartitionRestartedProperty (not be generated) */ 
/* BswM_ECUCPARTITION_MAIN_SdClientServiceProperty (not be generated) */ 
/* BswM_ECUCPARTITION_MAIN_SdConsumedEventGroupProperty (not be generated) */ 
/* BswM_ECUCPARTITION_MAIN_SdEventHandlerProperty (not be generated) */ 
/* BswM_ECUCPARTITION_MAIN_TimerProperty (not be generated) */ 
/* BswM_ECUCPARTITION_MAIN_WdgMPartitionResetProperty (not be generated) */ 
/* Structure for Bsw Mode Notification Property */
CONST(BswM_BswModeNotificationPropertyType, BSWM_CONST) BswM_ECUCPARTITION_MAIN_BswModeNotificationProperty[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_BSW_MODE_NOTIFICATION] =
{
  /* 0 - 0 */
  {
    /* *ptrRuleId */
    &BswM_ECUCPARTITION_MAIN_RuleIdList[89],
    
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
    &BswM_ECUCPARTITION_MAIN_RuleIdList[101],
    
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
    &BswM_ECUCPARTITION_MAIN_RuleIdList[103],
    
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
    &BswM_ECUCPARTITION_MAIN_RuleIdList[106],
    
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
CONST(BswM_SwcModeRequestPropertyType, BSWM_CONST) BswM_ECUCPARTITION_MAIN_SwcModeRequestProperty[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_SWC_MODE_REQUEST] =
{
  /* 0 - 0 */
  {
    /* *ptrRuleId */
    &BswM_ECUCPARTITION_MAIN_RuleIdList[113],
    
    /* TotalRules */
    0x02U,
    
    /* ModeInitValueStatus */
    BSWM_INVALID,
    
    /* RequestProcessing */
    BSWM_IMMEDIATE
  }
};

/* BswM_ECUCPARTITION_MAIN_SwcModeNotificationProperty (not be generated) */ 
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"


#define BSWM_ECUCPARTITION_MAIN_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
/* Structure for Pdu Group Switch */
CONST(BswM_PduGroupSwitchType, BSWM_CONST) BswM_ECUCPARTITION_MAIN_PduGroupSwitchProperty[BSWM_ECUCPARTITION_MAIN_NO_OF_PDU_GROUP_SWITCH] =
{
  /* 0 - 0 */
  {
    /* Reinit */
    BSWM_TRUE,
    
    /* IdEnable */
    0x00U,
    
    /* IdDisable */
    0x00U,
    
    /* TotalEnable */
    0x00U,
    
    /* TotalDisable */
    0x01U
  },
  
  /* 1 - 1 */
  {
    /* Reinit */
    BSWM_TRUE,
    
    /* IdEnable */
    0x00U,
    
    /* IdDisable */
    0x01U,
    
    /* TotalEnable */
    0x00U,
    
    /* TotalDisable */
    0x01U
  },
  
  /* 2 - 2 */
  {
    /* Reinit */
    BSWM_TRUE,
    
    /* IdEnable */
    0x02U,
    
    /* IdDisable */
    0x00U,
    
    /* TotalEnable */
    0x01U,
    
    /* TotalDisable */
    0x00U
  },
  
  /* 3 - 3 */
  {
    /* Reinit */
    BSWM_TRUE,
    
    /* IdEnable */
    0x03U,
    
    /* IdDisable */
    0x00U,
    
    /* TotalEnable */
    0x01U,
    
    /* TotalDisable */
    0x00U
  }
};

#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_ECUCPARTITION_MAIN_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
/* Structure for Deadline Monitoring Control */
CONST(BswM_DMControlType, BSWM_CONST) BswM_ECUCPARTITION_MAIN_DMControlProperty[BSWM_ECUCPARTITION_MAIN_NO_OF_DM_CONTROL] =
{
  /* 0 - 0 */
  {
    /* IdEnable */
    0x00U,
    
    /* IdDisable */
    0x00U,
    
    /* TotalEnable */
    0x00U,
    
    /* TotalDisable */
    0x01U
  },
  
  /* 1 - 1 */
  {
    /* IdEnable */
    0x01U,
    
    /* IdDisable */
    0x00U,
    
    /* TotalEnable */
    0x01U,
    
    /* TotalDisable */
    0x00U
  }
};

#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

/* BswM_ECUCPARTITION_MAIN_PduRouterControlProperty (not be generated) */ 
/* BswM_ECUCPARTITION_MAIN_TriggerIpduSendProperty (not be generated) */ 

#define BSWM_ECUCPARTITION_MAIN_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
/* Array for Pdu Group List */
CONST(Com_IpduGroupIdType, BSWM_CONST) BswM_ECUCPARTITION_MAIN_PduGroupList[BSWM_ECUCPARTITION_MAIN_NO_OF_PDU_GROUP_LIST] =
{
     1,    0,    1,    0
};

#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_ECUCPARTITION_MAIN_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
/* Array for DM Pdu Group List */
CONST(Com_IpduGroupIdType, BSWM_CONST) BswM_ECUCPARTITION_MAIN_DMPduGroupList[BSWM_ECUCPARTITION_MAIN_NO_OF_DM_PDU_GROUP_LIST] =
{
     1,    1
};

#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

/* BswM_ECUCPARTITION_MAIN_PduRoutingList (not be generated) */ 
/* BswM_ECUCPARTITION_MAIN_IpduList (not be generated) */ 

#define BSWM_ECUCPARTITION_MAIN_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
/* Array for Pnc-to-Property Index Mapping */
CONST(uint32, BSWM_CONST) BswM_ECUCPARTITION_MAIN_ComMPncPropertyIndexMap[BSWM_ECUCPARTITION_MAIN_NO_OF_PNC_PROPERTY_INDEX_MAP] =
{
     0
};

#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"


#define BSWM_ECUCPARTITION_MAIN_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
/* Array for Total Rules of Mode Request Port */
CONST(BswM_RuleIdType, BSWM_CONST) BswM_ECUCPARTITION_MAIN_RuleIdList[BSWM_ECUCPARTITION_MAIN_TOTAL_RULE_IDS] =
{
     2,    3,    4,    5,    6,    8,   10,   11,   12,   13,
    14,   15,   16,   17,   18,   19,   33,   11,   12,   13,
    14,   15,   16,   20,   21,   22,   23,    8,   10,   12,
    13,   15,   16,   27,   28,   29,   30,   31,   32,   34,
    35,   36,   27,   28,   30,   33,   27,   28,   30,   32,
    33,   36,   38,   36,   40,   36,   39,   36,   41,   36,
    42,   36,   43,   36,   44,   36,   45,   11,   12,   14,
    15,   13,   16,    7,    8,    9,   10,    0,    1,   26,
    28,   29,   31,   33,   33,   37,   34,   29,   31,   46,
    47,   48,   49,   50,   51,   52,   53,   54,   55,   56,
    57,   58,   59,   60,   61,   62,   63,   64,   65,   66,
    67,   68,   69,   24,   25
};

#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CONST_UNSPECIFIED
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
