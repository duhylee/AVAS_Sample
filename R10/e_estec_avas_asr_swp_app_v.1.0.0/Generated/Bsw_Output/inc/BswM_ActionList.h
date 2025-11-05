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
**  SRC-MODULE: BswM_ActionList.h                                             **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR BswM Module                                           **
**                                                                            **
**  PURPOSE   : Define actionlist function prototype                          **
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

#ifndef BSWM_ACTIONLIST_H
#define BSWM_ACTIONLIST_H


/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Std_Types.h"
#include "BswM_Cfg.h"


/*******************************************************************************
**                      Function Prototypes                                   **
*******************************************************************************/
#define BSWM_ECUCPARTITION_MAIN_START_SEC_CODE
#include "BswM_MemMap.h"

extern FUNC(void, BSWM_CODE) BswM_ECUCPARTITION_MAIN_DeadlineMonitoringControl(uint32 dmIndex);

#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_ECUCPARTITION_MAIN_START_SEC_CODE
#include "BswM_MemMap.h"

extern FUNC(void, BSWM_CODE) BswM_ECUCPARTITION_MAIN_PduGroupSwitch(uint32 pgsIndex);

#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_ECUCPARTITION_MAIN_START_SEC_CODE
#include "BswM_MemMap.h"
extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_AL_ComModeAllow_ALL_FALSE(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_AL_ComModeAllow_ALL_TRUE(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_AL_DriverDeinit(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_AL_DriverInitThree(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_AL_DriverInitTwo(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_AL_DriverPreDeinit(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_AL_RteStart(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_FalseAL_DataLog_NvMLowPowerAllow(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_CanBorNotification_FD_CAN_1_COMPLETE(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_CanBorNotification_FD_CAN_1_START(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_CanStateNotification_FD_CAN_1_BUS_OFF(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_CanStateNotification_FD_CAN_1_CHANGE_BAUDRATE(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_CanStateNotification_FD_CAN_1_FULL_COM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_CanStateNotification_FD_CAN_1_NO_COM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_CanStateNotification_FD_CAN_1_SILENT_COM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComControl_ALL_DISABLE_TX_RX(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComControl_ALL_ENABLE_TX_RX(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_DISABLE_NM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_DISABLE_NM_TimerisNotStopped(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_ENABLE_NM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_ENABLE_NM_TimerisNotStarted(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_DISABLE_DM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_DISABLE_RX(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_DISABLE_TX(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_ENABLE_DM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_ENABLE_RX(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComControl_FD_CAN_1_PNC32_ENABLE_TX(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComModeNotification_FD_CAN_1_FULL_COM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComModeNotification_FD_CAN_1_NO_COM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComModeNotification_FD_CAN_1_SILENT_COM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComModeNotification_PNC32_PNC_NO_COMMUNICATION(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComModeNotification_PNC32_PNC_PREPARE_SLEEP(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComModeNotification_PNC32_PNC_READY_SLEEP(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComModeNotification_PNC32_PNC_REQUESTED(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComModeRequest_PNC32_FULL_COM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_ComModeRequest_PNC32_NO_COM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_DataLog_NvMLowPowerAllow(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_Dem_WriteNvData(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_EcuState_BackToRUN(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_EcuState_InitiateSHUTDOWN(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_EcuState_Off(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_EcuState_PostRun(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_EcuState_Reset(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_EcuState_Run(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_EcuState_Sleep(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_EcuState_StartUpThree(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_EcuState_StartUpTwo(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_EXTERNAL_WDG(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_FD_CAN_1_RX(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_FD_CAN_1_RX_POLL(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_GPT(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_INTERNAL_RESET(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_INTERNAL_WDG(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_POWER(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_WakeupEventNotification_RESET(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_ENABLE_TX_NORM_NM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORMAL(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_DISABLE_RX_TX_NORM_NM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_DISABLE_TX_NORM_NM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmCommunicationControl_ComMChannel_FD_CAN_1_DCM_ENABLE_RX_TX_NORM_NM(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmControlDTCSetting_DCM_DISABLEDTCSETTING(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmControlDTCSetting_DCM_ENABLEDTCSETTING(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmDiagnosticSessionControl_DCM_EXTENDED_DIAGNOSTIC_SESSION(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmDiagnosticSessionControl_DCM_PROGRAMMING_SESSION(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_EXECUTE(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_HARD(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_JUMPTOBOOTLOADER(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_JUMPTOSYSSUPPLIERBOOTLOADER(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_KEYONOFF(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_NONE(void);

extern FUNC(void, BSWM_CODE) ECUCPARTITION_MAIN_TrueAL_modeNotificationPort_DcmEcuReset_DCM_SOFT(void);

#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CODE
#include "BswM_MemMap.h"




#define BSWM_ECUCPARTITION_MAIN_START_SEC_CODE
#include "BswM_MemMap.h"

#if ((STD_ON == BSWM_J1939NM_ENABLED) || (STD_ON == BSWM_CANSM_ICOM_ENABLED))
extern FUNC(void, BSWM_CODE) BswM_ECUCPARTITION_MAIN_EnqueueModeRequest(uint32 ApiId, uint32 Param1, uint32 Param2, uint32 Param3);
#else
extern FUNC(void, BSWM_CODE) BswM_ECUCPARTITION_MAIN_EnqueueModeRequest(uint32 ApiId, uint32 Param1, uint32 Param2);
#endif

extern FUNC(void, BSWM_CODE) BswM_ECUCPARTITION_MAIN_DequeueModeRequest(void);

extern FUNC(void, BSWM_CODE) BswM_ECUCPARTITION_MAIN_ExecuteModeRequest(uint32 QueueIndex);

#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CODE
#include "BswM_MemMap.h"

#define BSWM_COMMON_START_SEC_CODE
#include "BswM_MemMap.h"

extern FUNC(boolean, BSWM_CODE) BswM_DecideDirectCall(void);

#define BSWM_COMMON_STOP_SEC_CODE
#include "BswM_MemMap.h"



#endif /* BSWM_ACTIONLIST_H */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
