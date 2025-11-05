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
#define RTE_PDA_SWC_DiagnosticMonitor_FiM01_FunctionInhibition_GetFunctionPermission_1  1

#define RTE_PDA_SWC_WdgMTest_SE_Init_CP_AS0_CheckpointReached_CP_Init_AS0     0

#define RTE_PDA_SWC_DiagnosticService_NvMService_DcmSecurityAttemptCounter_L1_GetErrorStatus_Block17  17

#define RTE_PDA_SWC_DiagnosticService_NvMService_DcmSecurityAttemptCounter_L1_WriteBlock_Block17  17

#define RTE_PDA_SWC_WdgMTest_SE_Init_CP_AS0_CheckpointReached_SE_Init         300

#define RTE_PDA_SWC_DiagnosticService_HaeHsmRandomGenerate_L1_CsmRandomGenerateConfig_RandomGenerate_1  0

#define RTE_PDA_SWC_DiagnosticMonitor_OpCycle_POWER_CYCLE_RestartOperationCycle_1  0

#define RTE_PDA_SWC_DiagnosticMonitor_Event_DEM_E_TEST_EVENT1_SetEventStatus_1  40

#define RTE_PDA_SWC_DiagnosticMonitor_Event_DEM_E_TEST_EVENT2_SetEventStatus_1  41

#define RTE_PDA_SWC_DiagnosticMonitor_FiM01_ControlFunctionAvailable_SetFunctionAvailable_1  1

#define RTE_PDA_SWC_DiagnosticMonitor_EnableCond_EnableCondtion_0_SetEnableCondition_1  0

#define RTE_PDA_SWC_DiagnosticService_NvMService_DcmSecurityAttemptCounter_L1_ReadBlock_Block17  17

#define RTE_PDA_SWC_DiagnosticMonitor_StorageCond_DemStorageCondition0_SetStorageCondition_1  0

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
/*                   RTE Mode Machine Initialization Macros                   */
/******************************************************************************/
#define RTE_MODE_MACHINE_INITIALIZATION_ECUCPARTITION_MAIN() Rte_ModeMachineInitialization_EcucPartition_Main()
#define RTE_MODE_MACHINE_INITIALIZATION_ECUCPARTITION_NONTRUSTED()

/******************************************************************************/
/*                      RTE Mode Machine Restart Macros                       */
/******************************************************************************/
#define RTE_RESTART_MODE_MACHINE_ECUCPARTITION_MAIN()
#define RTE_RESTART_MODE_MACHINE_ECUCPARTITION_NONTRUSTED()

/******************************************************************************/
/*                  SchM Mode Machine Initialization Macros                   */
/******************************************************************************/
#define SCHM_MODE_MACHINE_INITIALIZATION_ECUCPARTITION_MAIN() SchM_ModeMachineInitialization_EcucPartition_Main()
#define SCHM_MODE_MACHINE_INITIALIZATION_ECUCPARTITION_NONTRUSTED()

/******************************************************************************/
/*              Transformer Macros Required for Sender Receiver               */
/******************************************************************************/
#define RTE_E2E_HEADER_SIZE_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms  0U
#define RTE_E2E_HEADER_BUFFER_START_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms  0U

#define RTE_BUFFER_SIZE_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms  (uint32)(16U)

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
#define RTE_PERIOD_SWC_DiagnosticMonitor_DiagnosticMonitor_TimingEvent_DiagnosticMonitor 1U

#define RTE_PERIOD_Nml_Nml_Main_TE_Nml_main 1U

#define RTE_PERIOD_Os_Master_Os_MeasureCPULoad_Os_TE_10ms_Master 1U

#define RTE_PERIOD_SWC_WdgMTest_RE_WdgMTest_TE_RE_WdgMTest 1U

#define RTE_PERIOD_SWC_AppMode_AppMode_Test_TE_AppMode_Test 1U

#define RTE_PERIOD_SWC_E2EXf_Test_No1_runnable_TE_Test_No1_runnable 1U

/******************************************************************************/
/*                   Macros for SchM Timing Event periods                     */
/******************************************************************************/
#define RTE_PERIOD_BswM_BswSE_BswM_MainFunction_BswTE_BswM_MainFunction 1U

#define RTE_PERIOD_CanCM_BswSE_CanCM_MainFunction_BswTE_CanCM_MainFunction 1U

#define RTE_PERIOD_CanNm_BswSE_CanNm_MainFunction_BswTE_CanNm_MainFunction 1U

#define RTE_PERIOD_CanSM_BswSE_CanSM_MainFunction_BswTE_CanSM_MainFunction 1U

#define RTE_PERIOD_CanTp_BswSE_CanTp_MainFunction_BswTE_CanTp_MainFunction 1U

#define RTE_PERIOD_CanTrcv_BswSE_CanTrcv_MainFunction_BswTE_CanTrcv_MainFunction 1U

#define RTE_PERIOD_ComM_BswSE_ComM_MainFunction_ComMChannel_FD_CAN_1_BswTE_ComM_MainFunction_ComMChannel_FD_CAN_1 1U

#define RTE_PERIOD_Com_BswSE_Com_MainFunctionRx_BswTE_Com_MainFunctionRx 1U

#define RTE_PERIOD_Com_BswSE_Com_MainFunctionTx_BswTE_Com_MainFunctionTx 1U

#define RTE_PERIOD_Crypto_BswSE_Crypto_HaeCryptoLib_MainFunction_BswTE_Crypto_HaeCryptoLib_MainFunction 1U

#define RTE_PERIOD_Crypto_BswSE_Crypto_HaeHsm_MainFunction_BswTE_Crypto_HaeHsm_MainFunction 1U

#define RTE_PERIOD_Csm_BswSE_Csm_MainFunction_BswTE_Csm_MainFunction 1U

#define RTE_PERIOD_DataLog_BswSE_DataLog_MainFunction_BswTE_DataLog_MainFunction 1U

#define RTE_PERIOD_Dcm_BswSE_Dcm_MainFunction_BswTE_Dcm_MainFunction 1U

#define RTE_PERIOD_Dem_BswSE_Dem_MainFunction_BswTE_Dem_MainFunction 1U

#define RTE_PERIOD_EcuM_BswSE_EcuM_MainFunction_BswTE_EcuM_MainFunction 1U

#define RTE_PERIOD_FiM_BswSE_FiM_MainFunction_BswTE_FiM_MainFunction 1U

#define RTE_PERIOD_IoHwAb_BswSE_IoHwAb_IOM_10ms_BswTE_IoHwAb_IOM_10ms 1U

#define RTE_PERIOD_IoHwAb_BswSE_IoHwAb_IOM_5ms_BswTE_IoHwAb_IOM_5ms 1U

#define RTE_PERIOD_KeyM_BswSE_KeyM_MainBackgroundFunction_BswTE_KeyM_MainBackgroundFunction 1U

#define RTE_PERIOD_KeyM_BswSE_KeyM_MainFunction_BswTE_KeyM_MainFunction 1U

#define RTE_PERIOD_OsImp_BswSE_OsImp_MeasureCPULoad_BswTE_OsImp_MeasureCPULoad 1U

#define RTE_PERIOD_WdgM_BswSE_WdgM_MainFunction_BswTE_WdgM_MainFunction 1U

#define RTE_PERIOD_Fota_BswSchedulableEntity_Fota_BswTimingEvent_Fota 1U

/******************************************************************************/
/*                   Macros for OsTask Internal Identifiers                   */
/******************************************************************************/
#define RTE_OSTASKID_OsTask_ASW_FG1_10ms 0U
#define RTE_OSTASKID_OsTask_ASW_FG1_100ms 1U
#define RTE_OSTASKID_OsTask_BSW_FG1_10ms 2U
#define RTE_OSTASKID_OsTask_BSW_FG1_5ms_Com 3U
#define RTE_OSTASKID_OsTask_BSW_FG3_ComMModeRequest 4U
#define RTE_OSTASKID_OsTask_BSW_Mem_Process 5U
#define RTE_OSTASKID_OsTask_BSW_FG1_IOManager 6U
#define RTE_OSTASKID_OsTask_BSW_FG2_IOManager 7U
#define RTE_OSTASKID_OsTask_BSW_BG_KeyM_Main 8U
#define RTE_OSTASKID_OsTask_BSW_FG3_BswM_Action_Main 9U
#define RTE_OSTASKID_OsTask_BSW_BG_Crypto_Main 10U
#define RTE_OSTASKID_OsTask_BSW_Init 11U
#define RTE_OSTASKID_OsTask_BSW_BG_Fota_Main 12U
#define RTE_OSTASKID_OsTask_BSW_HSM_Init 13U
#define RTE_OSTASKID_OsTask_BSW_FG1_100ms 14U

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
#define RTE_RUNNABLE_ID_AppMode_ComMModeSwitched_PNC32 16U
#define RTE_RUNNABLE_ID_AppMode_EcuModeSwitched 17U
#define RTE_RUNNABLE_ID_AppMode_InitCompleted 18U
#define RTE_RUNNABLE_ID_AppMode_PduGroupSwitched_FD_CAN_1_PNC32_Rx 19U
#define RTE_RUNNABLE_ID_AppMode_PduGroupSwitched_FD_CAN_1_PNC32_Tx 20U
#define RTE_RUNNABLE_ID_AppMode_Test 21U
#define RTE_RUNNABLE_ID_AppMode_WakeupEventValidated 22U
#define RTE_RUNNABLE_ID_BswM_ActionList_RteSwitch_CanSMBORState_FD_CAN_1 23U
#define RTE_RUNNABLE_ID_BswM_ActionList_RteSwitch_CanSMState_FD_CAN_1 24U
#define RTE_RUNNABLE_ID_BswM_ActionList_RteSwitch_ComMMode_FD_CAN_1 25U
#define RTE_RUNNABLE_ID_BswM_ActionList_RteSwitch_ComMMode_PNC32 26U
#define RTE_RUNNABLE_ID_BswM_ActionList_RteSwitch_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1 27U
#define RTE_RUNNABLE_ID_BswM_ActionList_RteSwitch_Dcm_ControlDTCSettingModeSwitchInterface 28U
#define RTE_RUNNABLE_ID_BswM_ActionList_RteSwitch_Dcm_DiagnosticSessionControlModeSwitchInterface 29U
#define RTE_RUNNABLE_ID_BswM_ActionList_RteSwitch_Dcm_EcuResetModeSwitchInterface 30U
#define RTE_RUNNABLE_ID_BswM_ActionList_RteSwitch_InitState 31U
#define RTE_RUNNABLE_ID_BswM_ActionList_RteSwitch_PduGroupRx_FD_CAN_1_PNC32 32U
#define RTE_RUNNABLE_ID_BswM_ActionList_RteSwitch_PduGroupTx_FD_CAN_1_PNC32 33U
#define RTE_RUNNABLE_ID_BswM_ActionList_RteSwitch_WakeupEvent 34U
#define RTE_RUNNABLE_ID_BswM_Immediate_ComMMode_PNC32 35U
#define RTE_RUNNABLE_ID_CBReadData_DE_0001 36U
#define RTE_RUNNABLE_ID_CBStatusEvt_DEM_E_TEST_EVENT1 37U
#define RTE_RUNNABLE_ID_ComM_GetCurrentComMode 38U
#define RTE_RUNNABLE_ID_ComM_GetMaxComMode 39U
#define RTE_RUNNABLE_ID_ComM_GetRequestedComMode 40U
#define RTE_RUNNABLE_ID_ComM_RequestComMode 41U
#define RTE_RUNNABLE_ID_Csm_KeyCopy 42U
#define RTE_RUNNABLE_ID_Csm_KeyDerive 43U
#define RTE_RUNNABLE_ID_Csm_KeyElementCopy 44U
#define RTE_RUNNABLE_ID_Csm_KeyElementCopyPartial 45U
#define RTE_RUNNABLE_ID_Csm_KeyElementGet 46U
#define RTE_RUNNABLE_ID_Csm_KeyElementSet 47U
#define RTE_RUNNABLE_ID_Csm_KeyExchangeCalcPubVal 48U
#define RTE_RUNNABLE_ID_Csm_KeyExchangeCalcSecret 49U
#define RTE_RUNNABLE_ID_Csm_KeyGenerate 50U
#define RTE_RUNNABLE_ID_Csm_KeySetValid 51U
#define RTE_RUNNABLE_ID_Csm_MainFunction 52U
#define RTE_RUNNABLE_ID_Csm_RandomGenerate 53U
#define RTE_RUNNABLE_ID_Csm_RandomSeed 54U
#define RTE_RUNNABLE_ID_DataLog_ConditionCheckRead 55U
#define RTE_RUNNABLE_ID_DataLog_ReadData 56U
#define RTE_RUNNABLE_ID_Dcm_GetActiveProtocol 57U
#define RTE_RUNNABLE_ID_Dcm_GetSecurityLevel 58U
#define RTE_RUNNABLE_ID_Dcm_GetSesCtrlType 59U
#define RTE_RUNNABLE_ID_Dcm_MainFunction 60U
#define RTE_RUNNABLE_ID_Dcm_ResetToDefaultSession 61U
#define RTE_RUNNABLE_ID_Dcm_SetActiveDiagnostic 62U
#define RTE_RUNNABLE_ID_Dem_ClearDTC 63U
#define RTE_RUNNABLE_ID_Dem_GetCycleQualified 64U
#define RTE_RUNNABLE_ID_Dem_GetDTCOfEvent 65U
#define RTE_RUNNABLE_ID_Dem_GetDTCSuppression 66U
#define RTE_RUNNABLE_ID_Dem_GetDebouncingOfEvent 67U
#define RTE_RUNNABLE_ID_Dem_GetEventExtendedDataRecordEx 68U
#define RTE_RUNNABLE_ID_Dem_GetEventFreezeFrameDataEx 69U
#define RTE_RUNNABLE_ID_Dem_GetEventMemoryOverflow 70U
#define RTE_RUNNABLE_ID_Dem_GetEventUdsStatus 71U
#define RTE_RUNNABLE_ID_Dem_GetFaultDetectionCounter 72U
#define RTE_RUNNABLE_ID_Dem_GetIndicatorStatus 73U
#define RTE_RUNNABLE_ID_Dem_GetMonitorStatus 74U
#define RTE_RUNNABLE_ID_Dem_GetNumberOfEventMemoryEntries 75U
#define RTE_RUNNABLE_ID_Dem_MainFunction 76U
#define RTE_RUNNABLE_ID_Dem_ResetEventDebounceStatus 77U
#define RTE_RUNNABLE_ID_Dem_ResetEventStatus 78U
#define RTE_RUNNABLE_ID_Dem_RestartOperationCycle 79U
#define RTE_RUNNABLE_ID_Dem_SelectDTC 80U
#define RTE_RUNNABLE_ID_Dem_SetCycleQualified 81U
#define RTE_RUNNABLE_ID_Dem_SetDTCSuppression 82U
#define RTE_RUNNABLE_ID_Dem_SetEnableCondition 83U
#define RTE_RUNNABLE_ID_Dem_SetEventAvailable 84U
#define RTE_RUNNABLE_ID_Dem_SetEventStatus 85U
#define RTE_RUNNABLE_ID_Dem_SetEventStatusWithMonitorData 86U
#define RTE_RUNNABLE_ID_Dem_SetStorageCondition 87U
#define RTE_RUNNABLE_ID_Dem_SetWIRStatus 88U
#define RTE_RUNNABLE_ID_Det_ReportError 89U
#define RTE_RUNNABLE_ID_Det_ReportRuntimeError 90U
#define RTE_RUNNABLE_ID_DiagnosticMonitor 91U
#define RTE_RUNNABLE_ID_EcuM_ClearWakeupEvent 92U
#define RTE_RUNNABLE_ID_EcuM_DisableWakeupSources 93U
#define RTE_RUNNABLE_ID_EcuM_EnableWakeupSources 94U
#define RTE_RUNNABLE_ID_EcuM_GetBootTarget 95U
#define RTE_RUNNABLE_ID_EcuM_GetCurrentTime 96U
#define RTE_RUNNABLE_ID_EcuM_GetLastShutdownTarget 97U
#define RTE_RUNNABLE_ID_EcuM_GetShutdownCause 98U
#define RTE_RUNNABLE_ID_EcuM_GetShutdownTarget 99U
#define RTE_RUNNABLE_ID_EcuM_GetWakeupTime 100U
#define RTE_RUNNABLE_ID_EcuM_ReleasePOST_RUN 101U
#define RTE_RUNNABLE_ID_EcuM_ReleaseRUN 102U
#define RTE_RUNNABLE_ID_EcuM_RequestOff 103U
#define RTE_RUNNABLE_ID_EcuM_RequestPOST_RUN 104U
#define RTE_RUNNABLE_ID_EcuM_RequestRUN 105U
#define RTE_RUNNABLE_ID_EcuM_RequestReset 106U
#define RTE_RUNNABLE_ID_EcuM_RequestSleep 107U
#define RTE_RUNNABLE_ID_EcuM_SelectBootTarget 108U
#define RTE_RUNNABLE_ID_EcuM_SelectShutdownCause 109U
#define RTE_RUNNABLE_ID_EcuM_SelectShutdownTarget 110U
#define RTE_RUNNABLE_ID_FiM_GetFunctionPermission 111U
#define RTE_RUNNABLE_ID_FiM_SetFunctionAvailable 112U
#define RTE_RUNNABLE_ID_Fota_SupplierNotification_ServiceRequest_Confirmation 113U
#define RTE_RUNNABLE_ID_Fota_SupplierNotification_ServiceRequest_Indication 114U
#define RTE_RUNNABLE_ID_InitMonitorForEvent_DEM_E_TEST 115U
#define RTE_RUNNABLE_ID_IoHwAb_AnaInDirReadDirect 116U
#define RTE_RUNNABLE_ID_IoHwAb_DigDirIsInput 117U
#define RTE_RUNNABLE_ID_IoHwAb_DigDirIsOutput 118U
#define RTE_RUNNABLE_ID_IoHwAb_DigDirReadDirect 119U
#define RTE_RUNNABLE_ID_IoHwAb_DigDirSetToInput 120U
#define RTE_RUNNABLE_ID_IoHwAb_DigDirSetToOutput 121U
#define RTE_RUNNABLE_ID_IoHwAb_DigDirWriteDirect 122U
#define RTE_RUNNABLE_ID_IoHwAb_GptDisableNotification 123U
#define RTE_RUNNABLE_ID_IoHwAb_GptEnableNotification 124U
#define RTE_RUNNABLE_ID_IoHwAb_GptGetTimeElapsed 125U
#define RTE_RUNNABLE_ID_IoHwAb_GptGetTimeRemaining 126U
#define RTE_RUNNABLE_ID_IoHwAb_GptStartTimer 127U
#define RTE_RUNNABLE_ID_IoHwAb_GptStopTimer 128U
#define RTE_RUNNABLE_ID_KeyM_MainBackgroundFunction 129U
#define RTE_RUNNABLE_ID_KeyM_MainFunction 130U
#define RTE_RUNNABLE_ID_KeyM_Update 131U
#define RTE_RUNNABLE_ID_Nml_Main 132U
#define RTE_RUNNABLE_ID_NvM_EraseNvBlock 133U
#define RTE_RUNNABLE_ID_NvM_GetDataIndex 134U
#define RTE_RUNNABLE_ID_NvM_GetErrorStatus 135U
#define RTE_RUNNABLE_ID_NvM_InvalidateNvBlock 136U
#define RTE_RUNNABLE_ID_NvM_MainFunction 137U
#define RTE_RUNNABLE_ID_NvM_ReadBlock 138U
#define RTE_RUNNABLE_ID_NvM_ReadPRAMBlock 139U
#define RTE_RUNNABLE_ID_NvM_RestoreBlockDefaults 140U
#define RTE_RUNNABLE_ID_NvM_RestorePRAMBlockDefaults 141U
#define RTE_RUNNABLE_ID_NvM_SetBlockProtection 142U
#define RTE_RUNNABLE_ID_NvM_SetDataIndex 143U
#define RTE_RUNNABLE_ID_NvM_SetRamBlockStatus 144U
#define RTE_RUNNABLE_ID_NvM_WriteBlock 145U
#define RTE_RUNNABLE_ID_NvM_WritePRAMBlock 146U
#define RTE_RUNNABLE_ID_Os_MeasureCPULoad 147U
#define RTE_RUNNABLE_ID_RE_WdgMTest 148U
#define RTE_RUNNABLE_ID_RE_WdgMTestGlobalMode 149U
#define RTE_RUNNABLE_ID_Rte_Switch_currentMode_currentMode 150U
#define RTE_RUNNABLE_ID_ServiceRequestManufacturerNotification_Confirmation 151U
#define RTE_RUNNABLE_ID_ServiceRequestManufacturerNotification_Indication 152U
#define RTE_RUNNABLE_ID_ServiceRequestSupplierNotification_Confirmation 153U
#define RTE_RUNNABLE_ID_ServiceRequestSupplierNotification_Indication 154U
#define RTE_RUNNABLE_ID_Test_No1_runnable 155U
#define RTE_RUNNABLE_ID_WdgM_CheckpointReached 156U
#define RTE_RUNNABLE_ID_WdgM_GetFirstExpiredSEID 157U
#define RTE_RUNNABLE_ID_WdgM_GetGlobalStatus 158U
#define RTE_RUNNABLE_ID_WdgM_GetLocalStatus 159U
#define RTE_RUNNABLE_ID_WdgM_GetMode 160U
#define RTE_RUNNABLE_ID_WdgM_MainFunction 161U
#define RTE_RUNNABLE_ID_WdgM_PerformReset 162U
#define RTE_RUNNABLE_ID_WdgM_SetMode 163U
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
