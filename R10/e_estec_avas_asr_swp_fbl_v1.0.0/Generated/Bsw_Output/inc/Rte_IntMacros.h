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
**  File Name : Rte_IntMacros.h                                               **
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
#ifndef RTE_INTMACROS_H
#define RTE_INTMACROS_H

/******************************************************************************/
/*                Compatibility between C/C++ Languages Start                 */
/******************************************************************************/
#ifdef __cplusplus
extern "C" 
{

#endif

/******************************************************************************/
/*                                 RTE Macro                                  */
/******************************************************************************/
#define RTE_CORE_COUNT                                                        1U

/******************************************************************************/
/*     Port Defined Argument Value Macros for Client Server communication     */
/******************************************************************************/
#define RTE_PDA_SWC_WdgMTest_SE_Init_CP_AS0_CheckpointReached_CP_Init_AS0     0

#define RTE_PDA_SWC_WdgMTest_SE_Init_CP_AS0_CheckpointReached_SE_Init         300

/******************************************************************************/
/*             Maximum Queue Size Macros Required for Mode Switch             */
/******************************************************************************/
#define RTE_MAXQSIZE_c5d478a01163f838 1U

/******************************************************************************/
/*                    Macros for Asynchronous Mode Switch                     */
/******************************************************************************/
#define ONEXIT 0U
#define ONTRANSITION 1U
#define ONENTRY 2U

/******************************************************************************/
/*                        Initialization Flag Indices                         */
/******************************************************************************/
/* Enum for SchM and Rte initialization */
#define RTE_SCHM_INIT                                                         0U

/* To start the periodic events for BSW module */
#define RTE_SCHM_START                                                        1U

/* To start the BSW module */
#define RTE_SCHM_STARTTIMING                                                  2U

/* To start the periodic events of Rte module */
#define RTE_START                                                             3U

/* To enable synchronization of Rte_Start on a multi-core system */
#define RTE_SYNC_START                                                        STD_OFF
/******************************************************************************/
/*                    Macros for RTE Timing Event periods                     */
/******************************************************************************/
#define RTE_PERIOD_Os_Master_Os_MeasureCPULoad_Os_TE_10ms_Master 1U

#define RTE_PERIOD_SWC_WdgMTest_RE_WdgMTest_TE_RE_WdgMTest 1U

#define RTE_PERIOD_SWC_AppMode_AppMode_Test_TE_AppMode_Test 1U

/******************************************************************************/
/*                   Macros for SchM Timing Event periods                     */
/******************************************************************************/
#define RTE_PERIOD_BswM_BswSE_BswM_MainFunction_BswTE_BswM_MainFunction 1U

#define RTE_PERIOD_CanSM_BswSE_CanSM_MainFunction_BswTE_CanSM_MainFunction 1U

#define RTE_PERIOD_CanTp_BswSE_CanTp_MainFunction_BswTE_CanTp_MainFunction 1U

#define RTE_PERIOD_ComM_BswSE_ComM_MainFunction_ComMChannel_FD_CAN_1_BswTE_ComM_MainFunction_ComMChannel_FD_CAN_1 1U

#define RTE_PERIOD_Crypto_BswSE_Crypto_HaeCryptoLib_MainFunction_BswTE_Crypto_HaeCryptoLib_MainFunction 1U

#define RTE_PERIOD_Crypto_BswSE_Crypto_HaeHsm_MainFunction_BswTE_Crypto_HaeHsm_MainFunction 1U

#define RTE_PERIOD_Csm_BswSE_Csm_MainFunction_BswTE_Csm_MainFunction 1U

#define RTE_PERIOD_Dcm_BswSE_Dcm_MainFunction_BswTE_Dcm_MainFunction 1U

#define RTE_PERIOD_EcuM_BswSE_EcuM_MainFunction_BswTE_EcuM_MainFunction 1U

#define RTE_PERIOD_KeyM_BswSE_KeyM_MainBackgroundFunction_BswTE_KeyM_MainBackgroundFunction 1U

#define RTE_PERIOD_KeyM_BswSE_KeyM_MainFunction_BswTE_KeyM_MainFunction 1U

#define RTE_PERIOD_Mem_BswSE_Mem_76_Pfls_MainFunction_BswTE_Mem_76_Pfls_MainFunction 1U

#define RTE_PERIOD_OsImp_BswSE_OsImp_MeasureCPULoad_BswTE_OsImp_MeasureCPULoad 1U

#define RTE_PERIOD_WdgM_BswSE_WdgM_MainFunction_BswTE_WdgM_MainFunction 1U

#define RTE_PERIOD_Fota_BswSchedulableEntity_Fota_BswTimingEvent_Fota 1U

/******************************************************************************/
/*                  Macros for Runnable Internal Identifiers                  */
/******************************************************************************/
#define RTE_RUNNABLE_ID_AppDcm_CompareKey_L1 1U
#define RTE_RUNNABLE_ID_AppDcm_DiagnosticSessionControlNotification 2U
#define RTE_RUNNABLE_ID_AppDcm_GetSecurityAttemptCounter_L1 3U
#define RTE_RUNNABLE_ID_AppDcm_GetSeed_L1 4U
#define RTE_RUNNABLE_ID_AppDcm_Runnable 5U
#define RTE_RUNNABLE_ID_AppDcm_SetSecurityAttemptCounter_L1 6U
#define RTE_RUNNABLE_ID_AppDcm_StartProtocol 7U
#define RTE_RUNNABLE_ID_AppDcm_StopProtocol 8U
#define RTE_RUNNABLE_ID_AppDcm_UploadDownloadServices_ProcessRequestDownload 9U
#define RTE_RUNNABLE_ID_AppDcm_UploadDownloadServices_ProcessRequestTransferExit 10U
#define RTE_RUNNABLE_ID_AppDcm_UploadDownloadServices_ProcessRequestUpload 11U
#define RTE_RUNNABLE_ID_AppDcm_UploadDownloadServices_ProcessTransferDataRead 12U
#define RTE_RUNNABLE_ID_AppDcm_UploadDownloadServices_ProcessTransferDataWrite 13U
#define RTE_RUNNABLE_ID_AppMode_CanSMBorStateSwitched_FD_CAN_1 14U
#define RTE_RUNNABLE_ID_AppMode_ComMModeSwitched_FD_CAN_1 15U
#define RTE_RUNNABLE_ID_AppMode_EcuModeSwitched 16U
#define RTE_RUNNABLE_ID_AppMode_InitCompleted 17U
#define RTE_RUNNABLE_ID_AppMode_Test 18U
#define RTE_RUNNABLE_ID_AppMode_WakeupEventValidated 19U
#define RTE_RUNNABLE_ID_BswM_ActionList_RteSwitch_CanSMBORState_FD_CAN_1 20U
#define RTE_RUNNABLE_ID_BswM_ActionList_RteSwitch_CanSMState_FD_CAN_1 21U
#define RTE_RUNNABLE_ID_BswM_ActionList_RteSwitch_ComMMode_FD_CAN_1 22U
#define RTE_RUNNABLE_ID_BswM_ActionList_RteSwitch_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1 23U
#define RTE_RUNNABLE_ID_BswM_ActionList_RteSwitch_Dcm_ControlDTCSettingModeSwitchInterface 24U
#define RTE_RUNNABLE_ID_BswM_ActionList_RteSwitch_Dcm_DiagnosticSessionControlModeSwitchInterface 25U
#define RTE_RUNNABLE_ID_BswM_ActionList_RteSwitch_Dcm_EcuResetModeSwitchInterface 26U
#define RTE_RUNNABLE_ID_BswM_ActionList_RteSwitch_InitState 27U
#define RTE_RUNNABLE_ID_BswM_ActionList_RteSwitch_WakeupEvent 28U
#define RTE_RUNNABLE_ID_BswM_Immediate_ComMMode_FD_CAN_1 29U
#define RTE_RUNNABLE_ID_ComM_GetCurrentComMode 30U
#define RTE_RUNNABLE_ID_ComM_GetMaxComMode 31U
#define RTE_RUNNABLE_ID_ComM_GetRequestedComMode 32U
#define RTE_RUNNABLE_ID_ComM_RequestComMode 33U
#define RTE_RUNNABLE_ID_Csm_KeyCopy 34U
#define RTE_RUNNABLE_ID_Csm_KeyDerive 35U
#define RTE_RUNNABLE_ID_Csm_KeyElementCopy 36U
#define RTE_RUNNABLE_ID_Csm_KeyElementCopyPartial 37U
#define RTE_RUNNABLE_ID_Csm_KeyElementGet 38U
#define RTE_RUNNABLE_ID_Csm_KeyElementSet 39U
#define RTE_RUNNABLE_ID_Csm_KeyExchangeCalcPubVal 40U
#define RTE_RUNNABLE_ID_Csm_KeyExchangeCalcSecret 41U
#define RTE_RUNNABLE_ID_Csm_KeyGenerate 42U
#define RTE_RUNNABLE_ID_Csm_KeySetValid 43U
#define RTE_RUNNABLE_ID_Csm_MainFunction 44U
#define RTE_RUNNABLE_ID_Csm_RandomGenerate 45U
#define RTE_RUNNABLE_ID_Csm_RandomSeed 46U
#define RTE_RUNNABLE_ID_Dcm_GetActiveProtocol 47U
#define RTE_RUNNABLE_ID_Dcm_GetSecurityLevel 48U
#define RTE_RUNNABLE_ID_Dcm_GetSesCtrlType 49U
#define RTE_RUNNABLE_ID_Dcm_MainFunction 50U
#define RTE_RUNNABLE_ID_Dcm_ResetToDefaultSession 51U
#define RTE_RUNNABLE_ID_Dcm_SetActiveDiagnostic 52U
#define RTE_RUNNABLE_ID_Det_ReportError 53U
#define RTE_RUNNABLE_ID_Det_ReportRuntimeError 54U
#define RTE_RUNNABLE_ID_EcuM_ClearWakeupEvent 55U
#define RTE_RUNNABLE_ID_EcuM_DisableWakeupSources 56U
#define RTE_RUNNABLE_ID_EcuM_EnableWakeupSources 57U
#define RTE_RUNNABLE_ID_EcuM_GetBootTarget 58U
#define RTE_RUNNABLE_ID_EcuM_GetCurrentTime 59U
#define RTE_RUNNABLE_ID_EcuM_GetLastShutdownTarget 60U
#define RTE_RUNNABLE_ID_EcuM_GetShutdownCause 61U
#define RTE_RUNNABLE_ID_EcuM_GetShutdownTarget 62U
#define RTE_RUNNABLE_ID_EcuM_GetWakeupTime 63U
#define RTE_RUNNABLE_ID_EcuM_ReleasePOST_RUN 64U
#define RTE_RUNNABLE_ID_EcuM_ReleaseRUN 65U
#define RTE_RUNNABLE_ID_EcuM_RequestOff 66U
#define RTE_RUNNABLE_ID_EcuM_RequestPOST_RUN 67U
#define RTE_RUNNABLE_ID_EcuM_RequestRUN 68U
#define RTE_RUNNABLE_ID_EcuM_RequestReset 69U
#define RTE_RUNNABLE_ID_EcuM_RequestSleep 70U
#define RTE_RUNNABLE_ID_EcuM_SelectBootTarget 71U
#define RTE_RUNNABLE_ID_EcuM_SelectShutdownCause 72U
#define RTE_RUNNABLE_ID_EcuM_SelectShutdownTarget 73U
#define RTE_RUNNABLE_ID_Fota_SupplierNotification_ServiceRequest_Confirmation 74U
#define RTE_RUNNABLE_ID_Fota_SupplierNotification_ServiceRequest_Indication 75U
#define RTE_RUNNABLE_ID_KeyM_MainBackgroundFunction 76U
#define RTE_RUNNABLE_ID_KeyM_MainFunction 77U
#define RTE_RUNNABLE_ID_KeyM_Update 78U
#define RTE_RUNNABLE_ID_Os_MeasureCPULoad 79U
#define RTE_RUNNABLE_ID_RE_WdgMTest 80U
#define RTE_RUNNABLE_ID_RE_WdgMTestGlobalMode 81U
#define RTE_RUNNABLE_ID_Rte_Switch_currentMode_currentMode 82U
#define RTE_RUNNABLE_ID_ServiceRequestManufacturerNotification_Confirmation 83U
#define RTE_RUNNABLE_ID_ServiceRequestManufacturerNotification_Indication 84U
#define RTE_RUNNABLE_ID_ServiceRequestSupplierNotification_Confirmation 85U
#define RTE_RUNNABLE_ID_ServiceRequestSupplierNotification_Indication 86U
#define RTE_RUNNABLE_ID_WdgM_CheckpointReached 87U
#define RTE_RUNNABLE_ID_WdgM_GetFirstExpiredSEID 88U
#define RTE_RUNNABLE_ID_WdgM_GetGlobalStatus 89U
#define RTE_RUNNABLE_ID_WdgM_GetLocalStatus 90U
#define RTE_RUNNABLE_ID_WdgM_GetMode 91U
#define RTE_RUNNABLE_ID_WdgM_MainFunction 92U
#define RTE_RUNNABLE_ID_WdgM_PerformReset 93U
#define RTE_RUNNABLE_ID_WdgM_SetMode 94U
#ifndef RTE_CHECKINITFLAG_FUNC
#define RTE_CHECKINITFLAG_FUNC
#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
extern FUNC(boolean, RTE_CODE) Rte_CheckInitFlag(uint8 FunctionType);
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
#endif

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
