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
**  SRC-MODULE: BswM_Rule.h                                                   **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR BswM Module                                           **
**                                                                            **
**  PURPOSE   : C header for BswM_Rule                                        **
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

#ifndef BSWM_RULE_H
#define BSWM_RULE_H


/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Std_Types.h"

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/

/*******************************************************************************
**                      Function Prototypes                                   **
*******************************************************************************/
#define BSWM_ECUCPARTITION_MAIN_START_SEC_CODE
#include "BswM_MemMap.h"
extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_CanBorNotification_FD_CAN_1_COMPLETE(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_CanBorNotification_FD_CAN_1_START(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_CanStateNotification_FD_CAN_1_BUS_OFF(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_CanStateNotification_FD_CAN_1_CHANGE_BAUDRATE(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_CanStateNotification_FD_CAN_1_FULL_COM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_CanStateNotification_FD_CAN_1_NO_COM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_CanStateNotification_FD_CAN_1_SILENT_COM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_DISABLE_NM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_DISABLE_NM_TimerisNotStopped(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_ENABLE_NM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_ENABLE_NM_TimerisNotStarted(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_PNC32_DISABLE_DM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_PNC32_DISABLE_RX(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_PNC32_DISABLE_TX(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_PNC32_ENABLE_DM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_PNC32_ENABLE_RX(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComControl_FD_CAN_1_PNC32_ENABLE_TX(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComModeNotification_FD_CAN_1_FULL_COM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComModeNotification_FD_CAN_1_NO_COM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComModeNotification_FD_CAN_1_SILENT_COM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComModeNotification_PNC32_PNC_NO_COMMUNICATION(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComModeNotification_PNC32_PNC_PREPARE_SLEEP(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComModeNotification_PNC32_PNC_READY_SLEEP(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComModeNotification_PNC32_PNC_REQUESTED(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComModeRequest_PNC32_FULL_COM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_ComModeRequest_PNC32_NO_COM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_Dem_NvMWriteData(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_EcuState_BackToRun(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_EcuState_InitiateShutdown(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_EcuState_Off(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_EcuState_PostRun(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_EcuState_Reset(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_EcuState_Run(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_EcuState_Sleep(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_EcuState_StartUpThree(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_EcuState_StartUpTwo(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_EcuState_WakeUp(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_NvMLowPowerAllow(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_WakeupEventNotification_EXTERNAL_WDG(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_WakeupEventNotification_FD_CAN_1_RX(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_WakeupEventNotification_FD_CAN_1_RX_POLL(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_WakeupEventNotification_GPT(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_WakeupEventNotification_INTERNAL_RESET(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_WakeupEventNotification_INTERNAL_WDG(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_WakeupEventNotification_POWER(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_WakeupEventNotification_RESET(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM_NM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORMAL(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORM_NM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM_NM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM_NM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmControlDTCSetting_DCM_DISABLEDTCSETTING(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmControlDTCSetting_DCM_ENABLEDTCSETTING(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmDiagnosticSessionControl_DCM_EXTENDED_DIAGNOSTIC_SESSION(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmDiagnosticSessionControl_DCM_PROGRAMMING_SESSION(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_EXECUTE(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_HARD(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_JUMPTOBOOTLOADER(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_JUMPTOSYSSUPPLIERBOOTLOADER(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_KEYONOFF(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_NONE(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_Rule_modeNotificationPort_DcmEcuReset_DCM_SOFT(void);

#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CODE
#include "BswM_MemMap.h"




#endif /* BSWM_RULE_H */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
