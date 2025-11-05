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
**  File Name : Rte.c                                                         **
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
/*                              File Inclusions                               */
/******************************************************************************/
#define RTE_ALLOW_CROSS_HEADER_INCLUSION
#include "Rte_BswM_Partition_Main.h"
#include "Rte_ComM.h"
#include "Rte_Csm.h"
#include "Rte_DET.h"
#include "Rte_Dcm.h"
#include "Rte_EcuM.h"
#include "Rte_Fota.h"
#include "Rte_KeyM.h"
#include "Rte_Os_Master.h"
#include "Rte_SWC_AppMode.h"
#include "Rte_SWC_DiagnosticService.h"
#include "Rte_SWC_WdgMTest.h"
#include "Rte_WdgM.h"
#include "SchM_BswM.h"
#include "SchM_Can.h"
#include "SchM_CanIf.h"
#include "SchM_CanSM.h"
#include "SchM_CanTp.h"
#include "SchM_CanTrcv.h"
#include "SchM_ComM.h"
#include "SchM_Crypto_76_HaeModule.h"
#include "SchM_Csm.h"
#include "SchM_Dcm.h"
#include "SchM_Det.h"
#include "SchM_Dio.h"
#include "SchM_EcuM.h"
#include "SchM_Fota.h"
#include "SchM_Gpt.h"
#include "SchM_KeyM.h"
#include "SchM_Mcu.h"
#include "SchM_Mem_76_Pfls.h"
#include "SchM_OsImp.h"
#include "SchM_PduR.h"
#include "SchM_Port.h"
#include "SchM_Spi.h"
#include "SchM_WdgM.h"
#include "SchM_Wdg_66_IA.h"
#include "Rte_Hook.h"
#include "Rte_Main.h"
#include "Rte_Cbk.h"
#include "Rte_Internal.h"
#include "Rte_User.h"
#include "Rte_Static.h"

/******************************************************************************/
/*                          Initialization of Macros                          */
/******************************************************************************/
#define RTE_START_SET_SR_FLAGS_DEFAULTPARTITION

/******************************************************************************/
/*                         RTE Global Variables START                         */
/******************************************************************************/
/* polyspace-begin MISRA-C3:8.9 [Justified:Low] "Variable usage depends on user configuation" */
#define RTE_COMMON_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
static VAR(Rte_ActiveMode_Type_Dcm_DcmApplicationUpdated, RTE_DATA) Rte_Gst_ActiveMode_Dcm_DcmApplicationUpdated= {RTE_MODE_DcmApplicationUpdated_APP_NOT_UPDATED, RTE_MODE_DcmApplicationUpdated_APP_NOT_UPDATED, 0, RTE_FALSE};
#define RTE_COMMON_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
static VAR(Rte_ComM_BswSE_ComM_MainFunction_ComMChannel_FD_CAN_1_DisablingFlagType, RTE_DATA) Rte_Gun_BitVector_ComM_BswSE_ComM_MainFunction_ComMChannel_FD_CAN_1;
#define RTE_COMMON_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
static VAR(Rte_ActiveMode_Type_Dcm_DcmSecurityAccess, RTE_DATA) Rte_Gst_ActiveMode_Dcm_DcmSecurityAccess= {RTE_MODE_DcmSecurityAccess_DCM_SEC_LEV_LOCKED, RTE_MODE_DcmSecurityAccess_DCM_SEC_LEV_LOCKED, 0, RTE_FALSE};
#define RTE_COMMON_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_WdgM_START_SEC_VAR_CLEARED_ASIL_D_8
#include "Rte_MemMap.h"
static VAR(uint8, RTE_DATA) Rte_Gdt_MSQ_c5d478a01163f838[RTE_MAXQSIZE_c5d478a01163f838];
#define RTE_WdgM_STOP_SEC_VAR_CLEARED_ASIL_D_8
#include "Rte_MemMap.h"

#define RTE_WdgM_START_SEC_VAR_CLEARED_ASIL_D_32
#include "Rte_MemMap.h"
static VAR(uint32, RTE_DATA) Rte_Gdt_WriteCntr_c5d478a01163f838;
#define RTE_WdgM_STOP_SEC_VAR_CLEARED_ASIL_D_32
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_VAR_CLEARED_ASIL_D_8
#include "Rte_MemMap.h"
static VAR(uint8, RTE_DATA) Rte_Gu8_InitFlag[4];
#define RTE_COMMON_STOP_SEC_VAR_CLEARED_ASIL_D_8
#include "Rte_MemMap.h"

#define RTE_WdgM_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
static VAR(Rte_MSFlagType, RTE_DATA) Rte_Gst_MSFlags_Tx_WdgM_globalMode_currentMode;
#define RTE_WdgM_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_SWC_WdgMTest_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
static VAR(Rte_MSFlagType, RTE_DATA) Rte_Gst_MSFlags_Rx_WdgM_globalMode_currentMode;
#define RTE_SWC_WdgMTest_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_BswM_Partition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
static VAR(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1, RTE_DATA) Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1= {RTE_MODE_MDG_ComMMode_NO_COM, RTE_MODE_MDG_ComMMode_NO_COM, 0, RTE_FALSE};
#define RTE_BswM_Partition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_BswM_Partition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
static VAR(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface, RTE_DATA) Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface= {RTE_MODE_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION, RTE_MODE_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION, 0, RTE_FALSE};
#define RTE_BswM_Partition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_SWC_WdgMTest_START_SEC_VAR_CLEARED_ASIL_D_32
#include "Rte_MemMap.h"
static VAR(uint32, RTE_DATA) Rte_Gdt_ReadCntr_c5d478a01163f838;
#define RTE_SWC_WdgMTest_STOP_SEC_VAR_CLEARED_ASIL_D_32
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
static VAR(Rte_KeyM_BswSE_KeyM_MainFunction_DisablingFlagType, RTE_DATA) Rte_Gun_BitVector_KeyM_BswSE_KeyM_MainFunction;
#define RTE_COMMON_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_SWC_AppMode_START_SEC_VAR_INIT_ASIL_D_8
#include "Rte_MemMap.h"
static VAR(uint8, RTE_DATA) Rte_Gu8_BswM_Partition_Main_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1= Rte_InitValue_BswM_Partition_Main_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1;
#define RTE_SWC_AppMode_STOP_SEC_VAR_INIT_ASIL_D_8
#include "Rte_MemMap.h"

#define RTE_BswM_Partition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
static VAR(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1, RTE_DATA) Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1= {RTE_MODE_MDG_CanSMBORState_initmode, RTE_MODE_MDG_CanSMBORState_initmode, 0, RTE_FALSE};
#define RTE_BswM_Partition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
static VAR(Rte_KeyM_BswSE_KeyM_MainBackgroundFunction_DisablingFlagType, RTE_DATA) Rte_Gun_BitVector_KeyM_BswSE_KeyM_MainBackgroundFunction;
#define RTE_COMMON_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
static VAR(Rte_ActiveMode_Type_Dcm_DcmDiagnosticSessionControl, RTE_DATA) Rte_Gst_ActiveMode_Dcm_DcmDiagnosticSessionControl= {RTE_MODE_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION, RTE_MODE_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION, 0, RTE_FALSE};
#define RTE_COMMON_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_BswM_Partition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
static VAR(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_InitState_InitState, RTE_DATA) Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_InitState_InitState= {RTE_MODE_MDG_InitState_START, RTE_MODE_MDG_InitState_START, 0, RTE_FALSE};
#define RTE_BswM_Partition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcuM_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
static VAR(Rte_ActiveMode_Type_EcuM_currentMode_currentMode, RTE_DATA) Rte_Gst_ActiveMode_EcuM_currentMode_currentMode= {RTE_MODE_EcuMode_ECUM_STATE_STARTUP_ONE, RTE_MODE_EcuMode_ECUM_STATE_STARTUP_ONE, 0, RTE_FALSE};
#define RTE_EcuM_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
static VAR(Rte_ActiveMode_Type_Dcm_DcmControlDTCSetting, RTE_DATA) Rte_Gst_ActiveMode_Dcm_DcmControlDTCSetting= {RTE_MODE_DcmControlDTCSetting_DCM_ENABLEDTCSETTING, RTE_MODE_DcmControlDTCSetting_DCM_ENABLEDTCSETTING, 0, RTE_FALSE};
#define RTE_COMMON_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_SWC_AppMode_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
static VAR(Rte_SWC_AppMode_AppMode_Test_DisablingFlagType, RTE_DATA) Rte_Gun_BitVector_SWC_AppMode_AppMode_Test;
#define RTE_SWC_AppMode_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
static VAR(Rte_ActiveMode_Type_BswM_modeSwitchPort_CurrentMode, RTE_DATA) Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode= {RTE_MODE_EcuMode_ECUM_STATE_STARTUP_ONE, RTE_MODE_EcuMode_ECUM_STATE_STARTUP_ONE, 0, RTE_FALSE};
#define RTE_COMMON_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_WdgM_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
static VAR(Rte_ActiveMode_Type_WdgM_mode_SE_Init_currentMode, RTE_DATA) Rte_Gst_ActiveMode_WdgM_mode_SE_Init_currentMode= {RTE_MODE_WdgM_Mode_SUPERVISION_OK, RTE_MODE_WdgM_Mode_SUPERVISION_OK, 0, RTE_FALSE};
#define RTE_WdgM_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_SWC_WdgMTest_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
static VAR(Rte_ActiveMode_Type_WdgM_globalMode_currentMode, RTE_DATA) Rte_Gst_ActiveMode_WdgM_globalMode_currentMode= {RTE_MODE_WdgM_Mode_SUPERVISION_OK, RTE_MODE_WdgM_Mode_SUPERVISION_OK, 0, RTE_FALSE};
#define RTE_SWC_WdgMTest_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
static VAR(Rte_WdgM_BswSE_WdgM_MainFunction_DisablingFlagType, RTE_DATA) Rte_Gun_BitVector_WdgM_BswSE_WdgM_MainFunction;
#define RTE_COMMON_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
static VAR(Rte_ActiveMode_Type_Dcm_DcmEcuReset, RTE_DATA) Rte_Gst_ActiveMode_Dcm_DcmEcuReset= {RTE_MODE_DcmEcuReset_DCM_NONE, RTE_MODE_DcmEcuReset_DCM_NONE, 0, RTE_FALSE};
#define RTE_COMMON_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
static VAR(Rte_Csm_BswSE_Csm_MainFunction_DisablingFlagType, RTE_DATA) Rte_Gun_BitVector_Csm_BswSE_Csm_MainFunction;
#define RTE_COMMON_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_BswM_Partition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
static VAR(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent, RTE_DATA) Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent= {RTE_MODE_MDG_WakeupEvent_INITIAL_MODE, RTE_MODE_MDG_WakeupEvent_INITIAL_MODE, 0, RTE_FALSE};
#define RTE_BswM_Partition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
static VAR(Rte_ActiveMode_Type_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1, RTE_DATA) Rte_Gst_ActiveMode_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1= {RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_TX_NORM_NM, RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_TX_NORM_NM, 0, RTE_FALSE};
#define RTE_COMMON_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_SWC_AppMode_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
static VAR(Rte_SWC_AppMode_EventFlagType, RTE_DATA) Rte_SWC_AppMode_Gdt_EventFlagType;
#define RTE_SWC_AppMode_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_BswM_Partition_Main_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
static VAR(Rte_BswM_Partition_Main_EventFlagType, RTE_DATA) Rte_BswM_Partition_Main_Gdt_EventFlagType;
#define RTE_BswM_Partition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

/* polyspace-end MISRA-C3:8.9 [Justified:Low] "Variable usage depends on user configuation" */
/******************************************************************************/
/*                         RTE Global Variables STOP                          */
/******************************************************************************/

/******************************************************************************/
/*                                RTE Instance                                */
/******************************************************************************/
#define RTE_BswM_Partition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_BswM_Partition_Main, RTE_CONST) Rte_Inst_BswM_Partition_Main = { 0 };
#define RTE_BswM_Partition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_ComM_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_ComM, RTE_CONST) Rte_Inst_ComM = { 0 };
#define RTE_ComM_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_Csm_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_Csm, RTE_CONST) Rte_Inst_Csm = { 0 };
#define RTE_Csm_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_DET_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_DET, RTE_CONST) Rte_Inst_DET = { 0 };
#define RTE_DET_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_Dcm_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_Dcm, RTE_CONST) Rte_Inst_Dcm = { 0 };
#define RTE_Dcm_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcuM_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_EcuM, RTE_CONST) Rte_Inst_EcuM = { 0 };
#define RTE_EcuM_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_Fota_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_Fota, RTE_CONST) Rte_Inst_Fota = { 0 };
#define RTE_Fota_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_KeyM_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_KeyM, RTE_CONST) Rte_Inst_KeyM = { 0 };
#define RTE_KeyM_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_Os_Master_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_Os_Master, RTE_CONST) Rte_Inst_Os_Master = { 0 };
#define RTE_Os_Master_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_SWC_AppMode_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_SWC_AppMode, RTE_CONST) Rte_Inst_SWC_AppMode = { 0 };
#define RTE_SWC_AppMode_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_SWC_DiagnosticService_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_SWC_DiagnosticService, RTE_CONST) Rte_Inst_SWC_DiagnosticService = { 0 };
#define RTE_SWC_DiagnosticService_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_SWC_WdgMTest_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_SWC_WdgMTest, RTE_CONST) Rte_Inst_SWC_WdgMTest = { 0 };
#define RTE_SWC_WdgMTest_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_WdgM_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_WdgM, RTE_CONST) Rte_Inst_WdgM = { 0 };
#define RTE_WdgM_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

/* polyspace-begin MISRA-C3:5.8 [Justified:Low] "Rte is using 'Data' as common name for input parameter in almost functions." */
/******************************************************************************/
/*                      Generated RTE Internal Functions                      */
/******************************************************************************/
/* Internal API to check whether RTE on the calling core is running or not */
#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLING [Not a defect:Low] "Rte_CheckInitFlag API is called by user configuration in application code according to AUTOSAR spec." */
FUNC(boolean, RTE_CODE) Rte_CheckInitFlag(uint8 FunctionType)
{
  return(Rte_Gu8_InitFlag[FunctionType]);
}
/* polyspace-end CODE-METRIC:CALLING [Not a defect:Low] "Rte_CheckInitFlag API is called by user configuration in application code according to AUTOSAR spec." */
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/* polyspace-begin MISRA-C3:5.2 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_SWC_AppMode_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
static FUNC(void, RTE_CODE) Rte_MgrToggleModeDisabling_EcuM_currentMode_currentMode_ECUM_STATE_STARTUP_ONE(CONST(boolean, RTE_APPL_CONST) Data)
{
  Rte_Gun_BitVector_SWC_AppMode_AppMode_Test.bl_B.EcuM_currentMode_EcuMode_ECUM_STATE_STARTUP_ONE = Data;
}
#define RTE_SWC_AppMode_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.2 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.2 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_SWC_AppMode_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
static FUNC(void, RTE_CODE) Rte_MgrToggleModeDisabling_EcuM_currentMode_currentMode_ECUM_STATE_STARTUP_THREE(CONST(boolean, RTE_APPL_CONST) Data)
{
  Rte_Gun_BitVector_SWC_AppMode_AppMode_Test.bl_B.EcuM_currentMode_EcuMode_ECUM_STATE_STARTUP_THREE = Data;
}
#define RTE_SWC_AppMode_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.2 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.2 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_SWC_AppMode_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
static FUNC(void, RTE_CODE) Rte_MgrToggleModeDisabling_EcuM_currentMode_currentMode_ECUM_STATE_STARTUP_TWO(CONST(boolean, RTE_APPL_CONST) Data)
{
  Rte_Gun_BitVector_SWC_AppMode_AppMode_Test.bl_B.EcuM_currentMode_EcuMode_ECUM_STATE_STARTUP_TWO = Data;
}
#define RTE_SWC_AppMode_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.2 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "Rte_ModeMachineInitialization API invokes multiple RunnableEntities using mode machine of user configured number." */
static FUNC(void, RTE_CODE) Rte_ModeMachineInitialization(void)
{
  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1.dt_requestedMode = RTE_MODE_MDG_CanSMBORState_initmode;
  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1.dt_currentMode = RTE_MODE_MDG_CanSMBORState_initmode;

  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1.dt_requestedMode = RTE_MODE_MDG_ComMMode_NO_COM;
  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1.dt_currentMode = RTE_MODE_MDG_ComMMode_NO_COM;

  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface.dt_requestedMode = RTE_MODE_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION;
  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface.dt_currentMode = RTE_MODE_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION;

  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_InitState_InitState.dt_requestedMode = RTE_MODE_MDG_InitState_START;
  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_InitState_InitState.dt_currentMode = RTE_MODE_MDG_InitState_START;

  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent.dt_requestedMode = RTE_MODE_MDG_WakeupEvent_INITIAL_MODE;
  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent.dt_currentMode = RTE_MODE_MDG_WakeupEvent_INITIAL_MODE;

  Rte_Gst_ActiveMode_EcuM_currentMode_currentMode.dt_requestedMode = RTE_MODE_EcuMode_ECUM_STATE_STARTUP_ONE;
  Rte_Gst_ActiveMode_EcuM_currentMode_currentMode.dt_currentMode = RTE_MODE_EcuMode_ECUM_STATE_STARTUP_ONE;

  Rte_Gst_ActiveMode_WdgM_globalMode_currentMode.dt_requestedMode = RTE_MODE_WdgM_Mode_SUPERVISION_OK;
  Rte_Gst_ActiveMode_WdgM_globalMode_currentMode.dt_currentMode = RTE_MODE_WdgM_Mode_SUPERVISION_OK;

  Rte_Gst_ActiveMode_WdgM_mode_SE_Init_currentMode.dt_requestedMode = RTE_MODE_WdgM_Mode_SUPERVISION_OK;
  Rte_Gst_ActiveMode_WdgM_mode_SE_Init_currentMode.dt_currentMode = RTE_MODE_WdgM_Mode_SUPERVISION_OK;

  /* @RUNNABLES: Invoke runnables for Initial Mode */
  Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_FD_CAN_1_Start();

  /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  AppMode_ComMModeSwitched_FD_CAN_1();
  /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_FD_CAN_1_Return();

  /* @RUNNABLES: Invoke runnables for Initial Mode */
  Rte_Runnable_SWC_DiagnosticService_AppDcm_DiagnosticSessionControlNotification_Start();

  /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  AppDcm_DiagnosticSessionControlNotification();
  /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  Rte_Runnable_SWC_DiagnosticService_AppDcm_DiagnosticSessionControlNotification_Return();

  /* @RUNNABLES: Invoke runnables for Initial Mode */
  Rte_Runnable_SWC_WdgMTest_RE_WdgMTestGlobalMode_Start();

  /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  RE_WdgMTestGlobalMode();
  /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  Rte_Runnable_SWC_WdgMTest_RE_WdgMTestGlobalMode_Return();

  Rte_MgrToggleModeDisabling_EcuM_currentMode_currentMode_ECUM_STATE_STARTUP_ONE(1);
}
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "Rte_ModeMachineInitialization API invokes multiple RunnableEntities using mode machine of user configured number." */
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
static FUNC(void, RTE_CODE) SchM_MgrToggleModeDisabling_modeNotificationPort_CsmEcuShutdown_ECUM_STATE_SHUTDOWN(CONST(boolean, RTE_APPL_CONST) Data)
{
  Rte_Gun_BitVector_Csm_BswSE_Csm_MainFunction.bl_B.EcuMode_ECUM_STATE_SHUTDOWN = Data;
}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
static FUNC(void, RTE_CODE) SchM_MgrToggleModeDisabling_modeNotificationPort_EcuMode_ECUM_STATE_SHUTDOWN(CONST(boolean, RTE_APPL_CONST) Data)
{
  Rte_Gun_BitVector_WdgM_BswSE_WdgM_MainFunction.bl_B.EcuMode_ECUM_STATE_SHUTDOWN = Data;
}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
static FUNC(void, RTE_CODE) SchM_MgrToggleModeDisabling_modeNotificationPort_KeyMEcuShutdown_ECUM_STATE_SHUTDOWN(CONST(boolean, RTE_APPL_CONST) Data)
{
  Rte_Gun_BitVector_KeyM_BswSE_KeyM_MainBackgroundFunction.bl_B.EcuMode_ECUM_STATE_SHUTDOWN = Data;
  Rte_Gun_BitVector_KeyM_BswSE_KeyM_MainFunction.bl_B.EcuMode_ECUM_STATE_SHUTDOWN = Data;
}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
static FUNC(void, RTE_CODE) SchM_ModeMachineInitialization(void)
{
  Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_requestedMode = RTE_MODE_EcuMode_ECUM_STATE_STARTUP_ONE;
  Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_currentMode = RTE_MODE_EcuMode_ECUM_STATE_STARTUP_ONE;

  Rte_Gst_ActiveMode_Dcm_DcmApplicationUpdated.dt_requestedMode = RTE_MODE_DcmApplicationUpdated_APP_NOT_UPDATED;
  Rte_Gst_ActiveMode_Dcm_DcmApplicationUpdated.dt_currentMode = RTE_MODE_DcmApplicationUpdated_APP_NOT_UPDATED;

  Rte_Gst_ActiveMode_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1.dt_requestedMode = RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_TX_NORM_NM;
  Rte_Gst_ActiveMode_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1.dt_currentMode = RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_TX_NORM_NM;

  Rte_Gst_ActiveMode_Dcm_DcmControlDTCSetting.dt_requestedMode = RTE_MODE_DcmControlDTCSetting_DCM_ENABLEDTCSETTING;
  Rte_Gst_ActiveMode_Dcm_DcmControlDTCSetting.dt_currentMode = RTE_MODE_DcmControlDTCSetting_DCM_ENABLEDTCSETTING;

  Rte_Gst_ActiveMode_Dcm_DcmDiagnosticSessionControl.dt_requestedMode = RTE_MODE_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION;
  Rte_Gst_ActiveMode_Dcm_DcmDiagnosticSessionControl.dt_currentMode = RTE_MODE_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION;

  Rte_Gst_ActiveMode_Dcm_DcmEcuReset.dt_requestedMode = RTE_MODE_DcmEcuReset_DCM_NONE;
  Rte_Gst_ActiveMode_Dcm_DcmEcuReset.dt_currentMode = RTE_MODE_DcmEcuReset_DCM_NONE;

  Rte_Gst_ActiveMode_Dcm_DcmSecurityAccess.dt_requestedMode = RTE_MODE_DcmSecurityAccess_DCM_SEC_LEV_LOCKED;
  Rte_Gst_ActiveMode_Dcm_DcmSecurityAccess.dt_currentMode = RTE_MODE_DcmSecurityAccess_DCM_SEC_LEV_LOCKED;

  /* @MODULEENTITIES: Invoke schedulable entities for Initial Mode */
  SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Start();

  BswM_Immediate_DcmCommunicationControl_FD_CAN_1();
  SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Return();

  /* @MODULEENTITIES: Invoke schedulable entities for Initial Mode */
  SchM_Schedulable_BswM_Immediate_DcmControlDTCSetting_Start();

  BswM_Immediate_DcmControlDTCSetting();
  SchM_Schedulable_BswM_Immediate_DcmControlDTCSetting_Return();

  /* @MODULEENTITIES: Invoke schedulable entities for Initial Mode */
  SchM_Schedulable_BswM_Immediate_DcmDiagnosticSessionControl_Start();

  BswM_Immediate_DcmDiagnosticSessionControl();
  SchM_Schedulable_BswM_Immediate_DcmDiagnosticSessionControl_Return();

  /* @MODULEENTITIES: Invoke schedulable entities for Initial Mode */
  SchM_Schedulable_BswM_Immediate_DcmEcuReset_Start();

  BswM_Immediate_DcmEcuReset();
  SchM_Schedulable_BswM_Immediate_DcmEcuReset_Return();

}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/******************************************************************************/
/*                        Generated RTE and SchM APIs                         */
/******************************************************************************/

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(EcuM_StateType, RTE_CODE) SchM_Mode_Csm_modeNotificationPort_CsmEcuShutdown(P2VAR(EcuM_StateType, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(EcuM_StateType, AUTOMATIC, RTE_APPL_DATA) nextMode)
{
  VAR(EcuM_StateType, RTE_DATA) Ldt_Data;

  SchM_ModeHook_Csm_modeNotificationPort_CsmEcuShutdown_Start(previousMode, nextMode);
  /* @INITIALIZATION: If mode machine instance is not yet initialized */
  if(Rte_CheckInitFlag(RTE_SCHM_INIT) == RTE_CLEAR)
  {
    Ldt_Data = RTE_TRANSITION_EcuMode;
    *previousMode = Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_requestedMode;
  }
  /* @INTRANSITION: If mode machine is in transition */
  else if(Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.bl_isInTransition != RTE_FALSE)
  {
    Ldt_Data = RTE_TRANSITION_EcuMode;
    *previousMode = Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_requestedMode;
  }
  /* @INDEFINEDMODE: If mode machine is in a defined mode */
  else
  {
    Ldt_Data = Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_currentMode;
    *previousMode = Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_currentMode;
  }
  SchM_ModeHook_Csm_modeNotificationPort_CsmEcuShutdown_Return(previousMode, nextMode);
  /* @RETURN: Return Ldt_Data */
  return Ldt_Data;
}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(uint8, RTE_CODE) SchM_Mode_BswM_modeNotificationPort_DcmEcuReset(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode)
{
  VAR(uint8, RTE_DATA) Ldt_Data;

  SchM_ModeHook_BswM_modeNotificationPort_DcmEcuReset_Start(previousMode, nextMode);
  /* @INITIALIZATION: If mode machine instance is not yet initialized */
  if(Rte_CheckInitFlag(RTE_SCHM_INIT) == RTE_CLEAR)
  {
    Ldt_Data = RTE_TRANSITION_DcmEcuReset;
    *previousMode = Rte_Gst_ActiveMode_Dcm_DcmEcuReset.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_Dcm_DcmEcuReset.dt_requestedMode;
  }
  /* @INTRANSITION: If mode machine is in transition */
  else if(Rte_Gst_ActiveMode_Dcm_DcmEcuReset.bl_isInTransition != RTE_FALSE)
  {
    Ldt_Data = RTE_TRANSITION_DcmEcuReset;
    *previousMode = Rte_Gst_ActiveMode_Dcm_DcmEcuReset.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_Dcm_DcmEcuReset.dt_requestedMode;
  }
  /* @INDEFINEDMODE: If mode machine is in a defined mode */
  else
  {
    Ldt_Data = Rte_Gst_ActiveMode_Dcm_DcmEcuReset.dt_currentMode;
    *previousMode = Rte_Gst_ActiveMode_Dcm_DcmEcuReset.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_Dcm_DcmEcuReset.dt_currentMode;
  }
  SchM_ModeHook_BswM_modeNotificationPort_DcmEcuReset_Return(previousMode, nextMode);
  /* @RETURN: Return Ldt_Data */
  return Ldt_Data;
}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(EcuM_StateType, RTE_CODE) SchM_Mode_WdgM_modeNotificationPort_EcuMode(P2VAR(EcuM_StateType, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(EcuM_StateType, AUTOMATIC, RTE_APPL_DATA) nextMode)
{
  VAR(EcuM_StateType, RTE_DATA) Ldt_Data;

  SchM_ModeHook_WdgM_modeNotificationPort_EcuMode_Start(previousMode, nextMode);
  /* @INITIALIZATION: If mode machine instance is not yet initialized */
  if(Rte_CheckInitFlag(RTE_SCHM_INIT) == RTE_CLEAR)
  {
    Ldt_Data = RTE_TRANSITION_EcuMode;
    *previousMode = Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_requestedMode;
  }
  /* @INTRANSITION: If mode machine is in transition */
  else if(Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.bl_isInTransition != RTE_FALSE)
  {
    Ldt_Data = RTE_TRANSITION_EcuMode;
    *previousMode = Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_requestedMode;
  }
  /* @INDEFINEDMODE: If mode machine is in a defined mode */
  else
  {
    Ldt_Data = Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_currentMode;
    *previousMode = Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_currentMode;
  }
  SchM_ModeHook_WdgM_modeNotificationPort_EcuMode_Return(previousMode, nextMode);
  /* @RETURN: Return Ldt_Data */
  return Ldt_Data;
}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(uint8, RTE_CODE) SchM_Mode_BswM_modeNotificationPort_DcmControlDTCSetting(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode)
{
  VAR(uint8, RTE_DATA) Ldt_Data;

  SchM_ModeHook_BswM_modeNotificationPort_DcmControlDTCSetting_Start(previousMode, nextMode);
  /* @INITIALIZATION: If mode machine instance is not yet initialized */
  if(Rte_CheckInitFlag(RTE_SCHM_INIT) == RTE_CLEAR)
  {
    Ldt_Data = RTE_TRANSITION_DcmControlDTCSetting;
    *previousMode = Rte_Gst_ActiveMode_Dcm_DcmControlDTCSetting.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_Dcm_DcmControlDTCSetting.dt_requestedMode;
  }
  /* @INTRANSITION: If mode machine is in transition */
  else if(Rte_Gst_ActiveMode_Dcm_DcmControlDTCSetting.bl_isInTransition != RTE_FALSE)
  {
    Ldt_Data = RTE_TRANSITION_DcmControlDTCSetting;
    *previousMode = Rte_Gst_ActiveMode_Dcm_DcmControlDTCSetting.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_Dcm_DcmControlDTCSetting.dt_requestedMode;
  }
  /* @INDEFINEDMODE: If mode machine is in a defined mode */
  else
  {
    Ldt_Data = Rte_Gst_ActiveMode_Dcm_DcmControlDTCSetting.dt_currentMode;
    *previousMode = Rte_Gst_ActiveMode_Dcm_DcmControlDTCSetting.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_Dcm_DcmControlDTCSetting.dt_currentMode;
  }
  SchM_ModeHook_BswM_modeNotificationPort_DcmControlDTCSetting_Return(previousMode, nextMode);
  /* @RETURN: Return Ldt_Data */
  return Ldt_Data;
}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "SchM_ModeMachine API checks and invokes all ONENTRY, ONTRANSITION, ONEXIT module entities according to user configuration." */
/* polyspace-begin CODE-METRIC:PATH [Justified:Low] "SchM_ModeMachine API is generated according to user configuration." */
static FUNC(Std_ReturnType, RTE_CODE) SchM_ModeMachine_Dcm_DcmDiagnosticSessionControl(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with SCHM_E_OK*/
  uint16 Lu16_ReturnStatus = (uint16)SCHM_E_OK;

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy Data into global buffer */
  Rte_Gst_ActiveMode_Dcm_DcmDiagnosticSessionControl.dt_requestedMode = Data;

  Rte_Gst_ActiveMode_Dcm_DcmDiagnosticSessionControl.bl_isInTransition = RTE_TRUE;

  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @ONENTRY: Invoke all ONENTRY Module Entitites */
  switch(Rte_Gst_ActiveMode_Dcm_DcmDiagnosticSessionControl.dt_requestedMode)
  {
    case RTE_MODE_DcmDiagnosticSessionControl_DCM_PROGRAMMING_SESSION:
    {
      SchM_Schedulable_BswM_Immediate_DcmDiagnosticSessionControl_Start();

      BswM_Immediate_DcmDiagnosticSessionControl();
      SchM_Schedulable_BswM_Immediate_DcmDiagnosticSessionControl_Return();

      break;
    }
    case RTE_MODE_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION:
    {
      SchM_Schedulable_BswM_Immediate_DcmDiagnosticSessionControl_Start();

      BswM_Immediate_DcmDiagnosticSessionControl();
      SchM_Schedulable_BswM_Immediate_DcmDiagnosticSessionControl_Return();

      break;
    }
    case RTE_MODE_DcmDiagnosticSessionControl_DCM_EXTENDED_DIAGNOSTIC_SESSION:
    {
      SchM_Schedulable_BswM_Immediate_DcmDiagnosticSessionControl_Start();

      BswM_Immediate_DcmDiagnosticSessionControl();
      SchM_Schedulable_BswM_Immediate_DcmDiagnosticSessionControl_Return();

      break;
    }
    default:
    {
      break;
    }
  }

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy requestedMode into currentMode */
  Rte_Gst_ActiveMode_Dcm_DcmDiagnosticSessionControl.dt_currentMode = Rte_Gst_ActiveMode_Dcm_DcmDiagnosticSessionControl.dt_requestedMode;

  Rte_Gst_ActiveMode_Dcm_DcmDiagnosticSessionControl.bl_isInTransition = RTE_FALSE;
  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @RETURN: Return the status */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
/* polyspace-end CODE-METRIC:PATH [Justified:Low] "SchM_ModeMachine API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "SchM_ModeMachine API checks and invokes all ONENTRY, ONTRANSITION, ONEXIT module entities according to user configuration." */
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) SchM_Switch_Dcm_DcmDiagnosticSessionControl(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with SCHM_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)SCHM_E_OK;

  SchM_SwitchHook_Dcm_DcmDiagnosticSessionControl_Start(Data);
  /* @INVALID API INVOCATION : If RTE_SCHM_INIT flag is clear */
  if(Rte_CheckInitFlag(RTE_SCHM_INIT) == RTE_CLEAR)
  {
    /* @RETURN: Return SCHM_E_UNINIT */
    Lu16_ReturnStatus = SCHM_E_UNINIT;
  }
  else
  {
    switch(Data)
    {
      case RTE_MODE_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION:
      case RTE_MODE_DcmDiagnosticSessionControl_DCM_EXTENDED_DIAGNOSTIC_SESSION:
      case RTE_MODE_DcmDiagnosticSessionControl_DCM_PROGRAMMING_SESSION:
      {
        /* @INVOKE: SchM_ModeMachine_Dcm_DcmDiagnosticSessionControl */
        Lu16_ReturnStatus = SchM_ModeMachine_Dcm_DcmDiagnosticSessionControl(Data);
        break;
      }
      default:
      {
        /* @RETURN: Return SCHM_E_INVALID */
        Lu16_ReturnStatus = (uint16)SCHM_E_INVALID;

        break;
      }
    }

  }
  SchM_SwitchHook_Dcm_DcmDiagnosticSessionControl_Return(Data);
  /* @RETURN: Return Lu16_ReturnStatus */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(uint8, RTE_CODE) SchM_Mode_Dcm_DcmDiagnosticSessionControl(void)
{
  VAR(uint8, RTE_DATA) Ldt_Data;

  SchM_ModeHook_Dcm_DcmDiagnosticSessionControl_Start();
  /* @INITIALIZATION: If mode machine instance is not yet initialized */
  if(Rte_CheckInitFlag(RTE_SCHM_INIT) == RTE_CLEAR)
  {
    Ldt_Data = RTE_TRANSITION_DcmDiagnosticSessionControl;
  }
  /* @INTRANSITION: If mode machine is in transition */
  else if(Rte_Gst_ActiveMode_Dcm_DcmDiagnosticSessionControl.bl_isInTransition != RTE_FALSE)
  {
    Ldt_Data = RTE_TRANSITION_DcmDiagnosticSessionControl;
  }
  /* @INDEFINEDMODE: If mode machine is in a defined mode */
  else
  {
    Ldt_Data = Rte_Gst_ActiveMode_Dcm_DcmDiagnosticSessionControl.dt_currentMode;
  }
  SchM_ModeHook_Dcm_DcmDiagnosticSessionControl_Return();
  /* @RETURN: Return Ldt_Data */
  return Ldt_Data;
}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "SchM_ModeMachine API checks and invokes all ONENTRY, ONTRANSITION, ONEXIT module entities according to user configuration." */
/* polyspace-begin CODE-METRIC:PATH [Justified:Low] "SchM_ModeMachine API is generated according to user configuration." */
static FUNC(Std_ReturnType, RTE_CODE) SchM_ModeMachine_Dcm_DcmEcuReset(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with SCHM_E_OK*/
  uint16 Lu16_ReturnStatus = (uint16)SCHM_E_OK;

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy Data into global buffer */
  Rte_Gst_ActiveMode_Dcm_DcmEcuReset.dt_requestedMode = Data;

  Rte_Gst_ActiveMode_Dcm_DcmEcuReset.bl_isInTransition = RTE_TRUE;

  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @ONENTRY: Invoke all ONENTRY Module Entitites */
  switch(Rte_Gst_ActiveMode_Dcm_DcmEcuReset.dt_requestedMode)
  {
    case RTE_MODE_DcmEcuReset_DCM_JUMPTOSYSSUPPLIERBOOTLOADER:
    {
      SchM_Schedulable_BswM_Immediate_DcmEcuReset_Start();

      BswM_Immediate_DcmEcuReset();
      SchM_Schedulable_BswM_Immediate_DcmEcuReset_Return();

      break;
    }
    case RTE_MODE_DcmEcuReset_DCM_NONE:
    {
      SchM_Schedulable_BswM_Immediate_DcmEcuReset_Start();

      BswM_Immediate_DcmEcuReset();
      SchM_Schedulable_BswM_Immediate_DcmEcuReset_Return();

      break;
    }
    case RTE_MODE_DcmEcuReset_DCM_SOFT:
    {
      SchM_Schedulable_BswM_Immediate_DcmEcuReset_Start();

      BswM_Immediate_DcmEcuReset();
      SchM_Schedulable_BswM_Immediate_DcmEcuReset_Return();

      break;
    }
    case RTE_MODE_DcmEcuReset_DCM_HARD:
    {
      SchM_Schedulable_BswM_Immediate_DcmEcuReset_Start();

      BswM_Immediate_DcmEcuReset();
      SchM_Schedulable_BswM_Immediate_DcmEcuReset_Return();

      break;
    }
    case RTE_MODE_DcmEcuReset_DCM_EXECUTE:
    {
      SchM_Schedulable_BswM_Immediate_DcmEcuReset_Start();

      BswM_Immediate_DcmEcuReset();
      SchM_Schedulable_BswM_Immediate_DcmEcuReset_Return();

      break;
    }
    case RTE_MODE_DcmEcuReset_DCM_KEYONOFF:
    {
      SchM_Schedulable_BswM_Immediate_DcmEcuReset_Start();

      BswM_Immediate_DcmEcuReset();
      SchM_Schedulable_BswM_Immediate_DcmEcuReset_Return();

      break;
    }
    case RTE_MODE_DcmEcuReset_DCM_JUMPTOBOOTLOADER:
    {
      SchM_Schedulable_BswM_Immediate_DcmEcuReset_Start();

      BswM_Immediate_DcmEcuReset();
      SchM_Schedulable_BswM_Immediate_DcmEcuReset_Return();

      break;
    }
    default:
    {
      break;
    }
  }

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy requestedMode into currentMode */
  Rte_Gst_ActiveMode_Dcm_DcmEcuReset.dt_currentMode = Rte_Gst_ActiveMode_Dcm_DcmEcuReset.dt_requestedMode;

  Rte_Gst_ActiveMode_Dcm_DcmEcuReset.bl_isInTransition = RTE_FALSE;
  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @RETURN: Return the status */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
/* polyspace-end CODE-METRIC:PATH [Justified:Low] "SchM_ModeMachine API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "SchM_ModeMachine API checks and invokes all ONENTRY, ONTRANSITION, ONEXIT module entities according to user configuration." */
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) SchM_Switch_Dcm_DcmEcuReset(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with SCHM_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)SCHM_E_OK;

  SchM_SwitchHook_Dcm_DcmEcuReset_Start(Data);
  /* @INVALID API INVOCATION : If RTE_SCHM_INIT flag is clear */
  if(Rte_CheckInitFlag(RTE_SCHM_INIT) == RTE_CLEAR)
  {
    /* @RETURN: Return SCHM_E_UNINIT */
    Lu16_ReturnStatus = SCHM_E_UNINIT;
  }
  else
  {
    switch(Data)
    {
      case RTE_MODE_DcmEcuReset_DCM_EXECUTE:
      case RTE_MODE_DcmEcuReset_DCM_HARD:
      case RTE_MODE_DcmEcuReset_DCM_JUMPTOBOOTLOADER:
      case RTE_MODE_DcmEcuReset_DCM_JUMPTOSYSSUPPLIERBOOTLOADER:
      case RTE_MODE_DcmEcuReset_DCM_KEYONOFF:
      case RTE_MODE_DcmEcuReset_DCM_NONE:
      case RTE_MODE_DcmEcuReset_DCM_SOFT:
      {
        /* @INVOKE: SchM_ModeMachine_Dcm_DcmEcuReset */
        Lu16_ReturnStatus = SchM_ModeMachine_Dcm_DcmEcuReset(Data);
        break;
      }
      default:
      {
        /* @RETURN: Return SCHM_E_INVALID */
        Lu16_ReturnStatus = (uint16)SCHM_E_INVALID;

        break;
      }
    }

  }
  SchM_SwitchHook_Dcm_DcmEcuReset_Return(Data);
  /* @RETURN: Return Lu16_ReturnStatus */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(uint8, RTE_CODE) SchM_Mode_Dcm_DcmEcuReset(void)
{
  VAR(uint8, RTE_DATA) Ldt_Data;

  SchM_ModeHook_Dcm_DcmEcuReset_Start();
  /* @INITIALIZATION: If mode machine instance is not yet initialized */
  if(Rte_CheckInitFlag(RTE_SCHM_INIT) == RTE_CLEAR)
  {
    Ldt_Data = RTE_TRANSITION_DcmEcuReset;
  }
  /* @INTRANSITION: If mode machine is in transition */
  else if(Rte_Gst_ActiveMode_Dcm_DcmEcuReset.bl_isInTransition != RTE_FALSE)
  {
    Ldt_Data = RTE_TRANSITION_DcmEcuReset;
  }
  /* @INDEFINEDMODE: If mode machine is in a defined mode */
  else
  {
    Ldt_Data = Rte_Gst_ActiveMode_Dcm_DcmEcuReset.dt_currentMode;
  }
  SchM_ModeHook_Dcm_DcmEcuReset_Return();
  /* @RETURN: Return Ldt_Data */
  return Ldt_Data;
}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "SchM_ModeMachine API checks and invokes all ONENTRY, ONTRANSITION, ONEXIT module entities according to user configuration." */
/* polyspace-begin CODE-METRIC:PATH [Justified:Low] "SchM_ModeMachine API is generated according to user configuration." */
static FUNC(Std_ReturnType, RTE_CODE) SchM_ModeMachine_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with SCHM_E_OK*/
  uint16 Lu16_ReturnStatus = (uint16)SCHM_E_OK;

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy Data into global buffer */
  Rte_Gst_ActiveMode_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1.dt_requestedMode = Data;

  Rte_Gst_ActiveMode_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1.bl_isInTransition = RTE_TRUE;

  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @ONENTRY: Invoke all ONENTRY Module Entitites */
  switch(Rte_Gst_ActiveMode_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1.dt_requestedMode)
  {
    case RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_ENABLE_TX_NM:
    {
      SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Start();

      BswM_Immediate_DcmCommunicationControl_FD_CAN_1();
      SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Return();

      break;
    }
    case RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_ENABLE_TX_NORM:
    {
      SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Start();

      BswM_Immediate_DcmCommunicationControl_FD_CAN_1();
      SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Return();

      break;
    }
    case RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_ENABLE_TX_NORM_NM:
    {
      SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Start();

      BswM_Immediate_DcmCommunicationControl_FD_CAN_1();
      SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Return();

      break;
    }
    case RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_TX_NM:
    {
      SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Start();

      BswM_Immediate_DcmCommunicationControl_FD_CAN_1();
      SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Return();

      break;
    }
    case RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_TX_NORMAL:
    {
      SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Start();

      BswM_Immediate_DcmCommunicationControl_FD_CAN_1();
      SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Return();

      break;
    }
    case RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_TX_NORM_NM:
    {
      SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Start();

      BswM_Immediate_DcmCommunicationControl_FD_CAN_1();
      SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Return();

      break;
    }
    case RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_DISABLE_TX_NM:
    {
      SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Start();

      BswM_Immediate_DcmCommunicationControl_FD_CAN_1();
      SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Return();

      break;
    }
    case RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_DISABLE_TX_NORM:
    {
      SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Start();

      BswM_Immediate_DcmCommunicationControl_FD_CAN_1();
      SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Return();

      break;
    }
    case RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_DISABLE_TX_NORM_NM:
    {
      SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Start();

      BswM_Immediate_DcmCommunicationControl_FD_CAN_1();
      SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Return();

      break;
    }
    case RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_TX_NM:
    {
      SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Start();

      BswM_Immediate_DcmCommunicationControl_FD_CAN_1();
      SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Return();

      break;
    }
    case RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_TX_NORM:
    {
      SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Start();

      BswM_Immediate_DcmCommunicationControl_FD_CAN_1();
      SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Return();

      break;
    }
    case RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_TX_NORM_NM:
    {
      SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Start();

      BswM_Immediate_DcmCommunicationControl_FD_CAN_1();
      SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Return();

      break;
    }
    default:
    {
      break;
    }
  }

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy requestedMode into currentMode */
  Rte_Gst_ActiveMode_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1.dt_currentMode = Rte_Gst_ActiveMode_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1.dt_requestedMode;

  Rte_Gst_ActiveMode_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1.bl_isInTransition = RTE_FALSE;
  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @RETURN: Return the status */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
/* polyspace-end CODE-METRIC:PATH [Justified:Low] "SchM_ModeMachine API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "SchM_ModeMachine API checks and invokes all ONENTRY, ONTRANSITION, ONEXIT module entities according to user configuration." */
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) SchM_Switch_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with SCHM_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)SCHM_E_OK;

  SchM_SwitchHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Start(Data);
  /* @INVALID API INVOCATION : If RTE_SCHM_INIT flag is clear */
  if(Rte_CheckInitFlag(RTE_SCHM_INIT) == RTE_CLEAR)
  {
    /* @RETURN: Return SCHM_E_UNINIT */
    Lu16_ReturnStatus = SCHM_E_UNINIT;
  }
  else
  {
    switch(Data)
    {
      case RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_ENABLE_TX_NM:
      case RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_ENABLE_TX_NORM:
      case RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_ENABLE_TX_NORM_NM:
      case RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_TX_NM:
      case RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_TX_NORMAL:
      case RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_TX_NORM_NM:
      case RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_DISABLE_TX_NM:
      case RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_DISABLE_TX_NORM:
      case RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_DISABLE_TX_NORM_NM:
      case RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_TX_NM:
      case RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_TX_NORM:
      case RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_TX_NORM_NM:
      {
        /* @INVOKE: SchM_ModeMachine_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1 */
        Lu16_ReturnStatus = SchM_ModeMachine_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1(Data);
        break;
      }
      default:
      {
        /* @RETURN: Return SCHM_E_INVALID */
        Lu16_ReturnStatus = (uint16)SCHM_E_INVALID;

        break;
      }
    }

  }
  SchM_SwitchHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Return(Data);
  /* @RETURN: Return Lu16_ReturnStatus */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(uint8, RTE_CODE) SchM_Mode_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1(void)
{
  VAR(uint8, RTE_DATA) Ldt_Data;

  SchM_ModeHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Start();
  /* @INITIALIZATION: If mode machine instance is not yet initialized */
  if(Rte_CheckInitFlag(RTE_SCHM_INIT) == RTE_CLEAR)
  {
    Ldt_Data = RTE_TRANSITION_DcmCommunicationControl;
  }
  /* @INTRANSITION: If mode machine is in transition */
  else if(Rte_Gst_ActiveMode_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1.bl_isInTransition != RTE_FALSE)
  {
    Ldt_Data = RTE_TRANSITION_DcmCommunicationControl;
  }
  /* @INDEFINEDMODE: If mode machine is in a defined mode */
  else
  {
    Ldt_Data = Rte_Gst_ActiveMode_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1.dt_currentMode;
  }
  SchM_ModeHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Return();
  /* @RETURN: Return Ldt_Data */
  return Ldt_Data;
}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(uint8, RTE_CODE) SchM_Mode_BswM_modeNotificationPort_DcmDiagnosticSessionControl(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode)
{
  VAR(uint8, RTE_DATA) Ldt_Data;

  SchM_ModeHook_BswM_modeNotificationPort_DcmDiagnosticSessionControl_Start(previousMode, nextMode);
  /* @INITIALIZATION: If mode machine instance is not yet initialized */
  if(Rte_CheckInitFlag(RTE_SCHM_INIT) == RTE_CLEAR)
  {
    Ldt_Data = RTE_TRANSITION_DcmDiagnosticSessionControl;
    *previousMode = Rte_Gst_ActiveMode_Dcm_DcmDiagnosticSessionControl.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_Dcm_DcmDiagnosticSessionControl.dt_requestedMode;
  }
  /* @INTRANSITION: If mode machine is in transition */
  else if(Rte_Gst_ActiveMode_Dcm_DcmDiagnosticSessionControl.bl_isInTransition != RTE_FALSE)
  {
    Ldt_Data = RTE_TRANSITION_DcmDiagnosticSessionControl;
    *previousMode = Rte_Gst_ActiveMode_Dcm_DcmDiagnosticSessionControl.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_Dcm_DcmDiagnosticSessionControl.dt_requestedMode;
  }
  /* @INDEFINEDMODE: If mode machine is in a defined mode */
  else
  {
    Ldt_Data = Rte_Gst_ActiveMode_Dcm_DcmDiagnosticSessionControl.dt_currentMode;
    *previousMode = Rte_Gst_ActiveMode_Dcm_DcmDiagnosticSessionControl.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_Dcm_DcmDiagnosticSessionControl.dt_currentMode;
  }
  SchM_ModeHook_BswM_modeNotificationPort_DcmDiagnosticSessionControl_Return(previousMode, nextMode);
  /* @RETURN: Return Ldt_Data */
  return Ldt_Data;
}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "SchM_ModeMachine API checks and invokes all ONENTRY, ONTRANSITION, ONEXIT module entities according to user configuration." */
/* polyspace-begin CODE-METRIC:PATH [Justified:Low] "SchM_ModeMachine API is generated according to user configuration." */
static FUNC(Std_ReturnType, RTE_CODE) SchM_ModeMachine_BswM_modeSwitchPort_CurrentMode(CONST(EcuM_StateType, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with SCHM_E_OK*/
  uint16 Lu16_ReturnStatus = (uint16)SCHM_E_OK;

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy Data into global buffer */
  Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_requestedMode = Data;

  Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.bl_isInTransition = RTE_TRUE;

  /* End of Critical Section */
  ResumeAllInterrupts();

    /* @ACTIVATE MODE DISABLINGS: Invoke SchM_ToggleModeDisabling for all module entities having disabling dependency */
    switch(Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_requestedMode)
    {
      case RTE_MODE_EcuMode_ECUM_STATE_SHUTDOWN:
      {

        SchM_MgrToggleModeDisabling_modeNotificationPort_CsmEcuShutdown_ECUM_STATE_SHUTDOWN(1);

        SchM_MgrToggleModeDisabling_modeNotificationPort_EcuMode_ECUM_STATE_SHUTDOWN(1);

        SchM_MgrToggleModeDisabling_modeNotificationPort_KeyMEcuShutdown_ECUM_STATE_SHUTDOWN(1);
        break;
      }

      default:
      {
        break;
      }
    }
  if(Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_currentMode != Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_requestedMode)
  {
    /* @DEACTIVATE MODE DISABLINGS: Invoke SchM_ToggleModeDisabling for all module entities having disabling dependency */
    switch(Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_currentMode)
    {
      case RTE_MODE_EcuMode_ECUM_STATE_SHUTDOWN:
      {

        SchM_MgrToggleModeDisabling_modeNotificationPort_CsmEcuShutdown_ECUM_STATE_SHUTDOWN(0);

        SchM_MgrToggleModeDisabling_modeNotificationPort_EcuMode_ECUM_STATE_SHUTDOWN(0);

        SchM_MgrToggleModeDisabling_modeNotificationPort_KeyMEcuShutdown_ECUM_STATE_SHUTDOWN(0);
        break;
      }

      default:
      {
        break;
      }
    }
  }
  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy requestedMode into currentMode */
  Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_currentMode = Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_requestedMode;

  Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.bl_isInTransition = RTE_FALSE;
  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @RETURN: Return the status */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
/* polyspace-end CODE-METRIC:PATH [Justified:Low] "SchM_ModeMachine API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "SchM_ModeMachine API checks and invokes all ONENTRY, ONTRANSITION, ONEXIT module entities according to user configuration." */
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) SchM_Switch_BswM_modeSwitchPort_CurrentMode(CONST(EcuM_StateType, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with SCHM_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)SCHM_E_OK;

  SchM_SwitchHook_BswM_modeSwitchPort_CurrentMode_Start(Data);
  /* @INVALID API INVOCATION : If RTE_SCHM_INIT flag is clear */
  if(Rte_CheckInitFlag(RTE_SCHM_INIT) == RTE_CLEAR)
  {
    /* @RETURN: Return SCHM_E_UNINIT */
    Lu16_ReturnStatus = SCHM_E_UNINIT;
  }
  else
  {
    switch(Data)
    {
      case RTE_MODE_EcuMode_ECUM_STATE_STARTUP_ONE:
      case RTE_MODE_EcuMode_ECUM_STATE_STARTUP_TWO:
      case RTE_MODE_EcuMode_ECUM_STATE_STARTUP_THREE:
      case RTE_MODE_EcuMode_ECUM_STATE_RUN:
      case RTE_MODE_EcuMode_ECUM_STATE_APP_RUN:
      case RTE_MODE_EcuMode_ECUM_STATE_APP_POST_RUN:
      case RTE_MODE_EcuMode_ECUM_STATE_SHUTDOWN:
      case RTE_MODE_EcuMode_ECUM_STATE_PREP_SHUTDOWN:
      case RTE_MODE_EcuMode_ECUM_STATE_SLEEP:
      case RTE_MODE_EcuMode_ECUM_STATE_OFF:
      case RTE_MODE_EcuMode_ECUM_STATE_RESET:
      {
        /* @INVOKE: SchM_ModeMachine_BswM_modeSwitchPort_CurrentMode */
        Lu16_ReturnStatus = SchM_ModeMachine_BswM_modeSwitchPort_CurrentMode(Data);
        break;
      }
      default:
      {
        /* @RETURN: Return SCHM_E_INVALID */
        Lu16_ReturnStatus = (uint16)SCHM_E_INVALID;

        break;
      }
    }

  }
  SchM_SwitchHook_BswM_modeSwitchPort_CurrentMode_Return(Data);
  /* @RETURN: Return Lu16_ReturnStatus */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(EcuM_StateType, RTE_CODE) SchM_Mode_KeyM_modeNotificationPort_KeyMEcuShutdown(P2VAR(EcuM_StateType, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(EcuM_StateType, AUTOMATIC, RTE_APPL_DATA) nextMode)
{
  VAR(EcuM_StateType, RTE_DATA) Ldt_Data;

  SchM_ModeHook_KeyM_modeNotificationPort_KeyMEcuShutdown_Start(previousMode, nextMode);
  /* @INITIALIZATION: If mode machine instance is not yet initialized */
  if(Rte_CheckInitFlag(RTE_SCHM_INIT) == RTE_CLEAR)
  {
    Ldt_Data = RTE_TRANSITION_EcuMode;
    *previousMode = Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_requestedMode;
  }
  /* @INTRANSITION: If mode machine is in transition */
  else if(Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.bl_isInTransition != RTE_FALSE)
  {
    Ldt_Data = RTE_TRANSITION_EcuMode;
    *previousMode = Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_requestedMode;
  }
  /* @INDEFINEDMODE: If mode machine is in a defined mode */
  else
  {
    Ldt_Data = Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_currentMode;
    *previousMode = Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode.dt_currentMode;
  }
  SchM_ModeHook_KeyM_modeNotificationPort_KeyMEcuShutdown_Return(previousMode, nextMode);
  /* @RETURN: Return Ldt_Data */
  return Ldt_Data;
}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(uint8, RTE_CODE) SchM_Mode_Dcm_DcmApplicationUpdated(void)
{
  VAR(uint8, RTE_DATA) Ldt_Data;

  SchM_ModeHook_Dcm_DcmApplicationUpdated_Start();
  /* @INITIALIZATION: If mode machine instance is not yet initialized */
  if(Rte_CheckInitFlag(RTE_SCHM_INIT) == RTE_CLEAR)
  {
    Ldt_Data = RTE_TRANSITION_DcmApplicationUpdated;
  }
  /* @INTRANSITION: If mode machine is in transition */
  else if(Rte_Gst_ActiveMode_Dcm_DcmApplicationUpdated.bl_isInTransition != RTE_FALSE)
  {
    Ldt_Data = RTE_TRANSITION_DcmApplicationUpdated;
  }
  /* @INDEFINEDMODE: If mode machine is in a defined mode */
  else
  {
    Ldt_Data = Rte_Gst_ActiveMode_Dcm_DcmApplicationUpdated.dt_currentMode;
  }
  SchM_ModeHook_Dcm_DcmApplicationUpdated_Return();
  /* @RETURN: Return Ldt_Data */
  return Ldt_Data;
}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "SchM_ModeMachine API checks and invokes all ONENTRY, ONTRANSITION, ONEXIT module entities according to user configuration." */
static FUNC(Std_ReturnType, RTE_CODE) SchM_ModeMachine_Dcm_DcmApplicationUpdated(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with SCHM_E_OK*/
  uint16 Lu16_ReturnStatus = (uint16)SCHM_E_OK;

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy Data into global buffer */
  Rte_Gst_ActiveMode_Dcm_DcmApplicationUpdated.dt_requestedMode = Data;

  Rte_Gst_ActiveMode_Dcm_DcmApplicationUpdated.bl_isInTransition = RTE_TRUE;

  /* End of Critical Section */
  ResumeAllInterrupts();

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy requestedMode into currentMode */
  Rte_Gst_ActiveMode_Dcm_DcmApplicationUpdated.dt_currentMode = Rte_Gst_ActiveMode_Dcm_DcmApplicationUpdated.dt_requestedMode;

  Rte_Gst_ActiveMode_Dcm_DcmApplicationUpdated.bl_isInTransition = RTE_FALSE;
  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @RETURN: Return the status */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "SchM_ModeMachine API checks and invokes all ONENTRY, ONTRANSITION, ONEXIT module entities according to user configuration." */
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) SchM_Switch_Dcm_DcmApplicationUpdated(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with SCHM_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)SCHM_E_OK;

  SchM_SwitchHook_Dcm_DcmApplicationUpdated_Start(Data);
  /* @INVALID API INVOCATION : If RTE_SCHM_INIT flag is clear */
  if(Rte_CheckInitFlag(RTE_SCHM_INIT) == RTE_CLEAR)
  {
    /* @RETURN: Return SCHM_E_UNINIT */
    Lu16_ReturnStatus = SCHM_E_UNINIT;
  }
  else
  {
    switch(Data)
    {
      case RTE_MODE_DcmApplicationUpdated_APP_NOT_UPDATED:
      case RTE_MODE_DcmApplicationUpdated_APP_UPDATED:
      {
        /* @INVOKE: SchM_ModeMachine_Dcm_DcmApplicationUpdated */
        Lu16_ReturnStatus = SchM_ModeMachine_Dcm_DcmApplicationUpdated(Data);
        break;
      }
      default:
      {
        /* @RETURN: Return SCHM_E_INVALID */
        Lu16_ReturnStatus = (uint16)SCHM_E_INVALID;

        break;
      }
    }

  }
  SchM_SwitchHook_Dcm_DcmApplicationUpdated_Return(Data);
  /* @RETURN: Return Lu16_ReturnStatus */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(uint8, RTE_CODE) SchM_Mode_Dcm_DcmControlDTCSetting(void)
{
  VAR(uint8, RTE_DATA) Ldt_Data;

  SchM_ModeHook_Dcm_DcmControlDTCSetting_Start();
  /* @INITIALIZATION: If mode machine instance is not yet initialized */
  if(Rte_CheckInitFlag(RTE_SCHM_INIT) == RTE_CLEAR)
  {
    Ldt_Data = RTE_TRANSITION_DcmControlDTCSetting;
  }
  /* @INTRANSITION: If mode machine is in transition */
  else if(Rte_Gst_ActiveMode_Dcm_DcmControlDTCSetting.bl_isInTransition != RTE_FALSE)
  {
    Ldt_Data = RTE_TRANSITION_DcmControlDTCSetting;
  }
  /* @INDEFINEDMODE: If mode machine is in a defined mode */
  else
  {
    Ldt_Data = Rte_Gst_ActiveMode_Dcm_DcmControlDTCSetting.dt_currentMode;
  }
  SchM_ModeHook_Dcm_DcmControlDTCSetting_Return();
  /* @RETURN: Return Ldt_Data */
  return Ldt_Data;
}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "SchM_ModeMachine API checks and invokes all ONENTRY, ONTRANSITION, ONEXIT module entities according to user configuration." */
/* polyspace-begin CODE-METRIC:PATH [Justified:Low] "SchM_ModeMachine API is generated according to user configuration." */
static FUNC(Std_ReturnType, RTE_CODE) SchM_ModeMachine_Dcm_DcmControlDTCSetting(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with SCHM_E_OK*/
  uint16 Lu16_ReturnStatus = (uint16)SCHM_E_OK;

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy Data into global buffer */
  Rte_Gst_ActiveMode_Dcm_DcmControlDTCSetting.dt_requestedMode = Data;

  Rte_Gst_ActiveMode_Dcm_DcmControlDTCSetting.bl_isInTransition = RTE_TRUE;

  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @ONENTRY: Invoke all ONENTRY Module Entitites */
  switch(Rte_Gst_ActiveMode_Dcm_DcmControlDTCSetting.dt_requestedMode)
  {
    case RTE_MODE_DcmControlDTCSetting_DCM_ENABLEDTCSETTING:
    {
      SchM_Schedulable_BswM_Immediate_DcmControlDTCSetting_Start();

      BswM_Immediate_DcmControlDTCSetting();
      SchM_Schedulable_BswM_Immediate_DcmControlDTCSetting_Return();

      break;
    }
    case RTE_MODE_DcmControlDTCSetting_DCM_DISABLEDTCSETTING:
    {
      SchM_Schedulable_BswM_Immediate_DcmControlDTCSetting_Start();

      BswM_Immediate_DcmControlDTCSetting();
      SchM_Schedulable_BswM_Immediate_DcmControlDTCSetting_Return();

      break;
    }
    default:
    {
      break;
    }
  }

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy requestedMode into currentMode */
  Rte_Gst_ActiveMode_Dcm_DcmControlDTCSetting.dt_currentMode = Rte_Gst_ActiveMode_Dcm_DcmControlDTCSetting.dt_requestedMode;

  Rte_Gst_ActiveMode_Dcm_DcmControlDTCSetting.bl_isInTransition = RTE_FALSE;
  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @RETURN: Return the status */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
/* polyspace-end CODE-METRIC:PATH [Justified:Low] "SchM_ModeMachine API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "SchM_ModeMachine API checks and invokes all ONENTRY, ONTRANSITION, ONEXIT module entities according to user configuration." */
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) SchM_Switch_Dcm_DcmControlDTCSetting(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with SCHM_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)SCHM_E_OK;

  SchM_SwitchHook_Dcm_DcmControlDTCSetting_Start(Data);
  /* @INVALID API INVOCATION : If RTE_SCHM_INIT flag is clear */
  if(Rte_CheckInitFlag(RTE_SCHM_INIT) == RTE_CLEAR)
  {
    /* @RETURN: Return SCHM_E_UNINIT */
    Lu16_ReturnStatus = SCHM_E_UNINIT;
  }
  else
  {
    switch(Data)
    {
      case RTE_MODE_DcmControlDTCSetting_DCM_DISABLEDTCSETTING:
      case RTE_MODE_DcmControlDTCSetting_DCM_ENABLEDTCSETTING:
      {
        /* @INVOKE: SchM_ModeMachine_Dcm_DcmControlDTCSetting */
        Lu16_ReturnStatus = SchM_ModeMachine_Dcm_DcmControlDTCSetting(Data);
        break;
      }
      default:
      {
        /* @RETURN: Return SCHM_E_INVALID */
        Lu16_ReturnStatus = (uint16)SCHM_E_INVALID;

        break;
      }
    }

  }
  SchM_SwitchHook_Dcm_DcmControlDTCSetting_Return(Data);
  /* @RETURN: Return Lu16_ReturnStatus */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(uint8, RTE_CODE) SchM_Mode_BswM_modeNotificationPort_DcmCommunicationControl_FD_CAN_1(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode)
{
  VAR(uint8, RTE_DATA) Ldt_Data;

  SchM_ModeHook_BswM_modeNotificationPort_DcmCommunicationControl_FD_CAN_1_Start(previousMode, nextMode);
  /* @INITIALIZATION: If mode machine instance is not yet initialized */
  if(Rte_CheckInitFlag(RTE_SCHM_INIT) == RTE_CLEAR)
  {
    Ldt_Data = RTE_TRANSITION_DcmCommunicationControl;
    *previousMode = Rte_Gst_ActiveMode_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1.dt_requestedMode;
  }
  /* @INTRANSITION: If mode machine is in transition */
  else if(Rte_Gst_ActiveMode_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1.bl_isInTransition != RTE_FALSE)
  {
    Ldt_Data = RTE_TRANSITION_DcmCommunicationControl;
    *previousMode = Rte_Gst_ActiveMode_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1.dt_requestedMode;
  }
  /* @INDEFINEDMODE: If mode machine is in a defined mode */
  else
  {
    Ldt_Data = Rte_Gst_ActiveMode_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1.dt_currentMode;
    *previousMode = Rte_Gst_ActiveMode_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1.dt_currentMode;
  }
  SchM_ModeHook_BswM_modeNotificationPort_DcmCommunicationControl_FD_CAN_1_Return(previousMode, nextMode);
  /* @RETURN: Return Ldt_Data */
  return Ldt_Data;
}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(uint8, RTE_CODE) SchM_Mode_Dcm_DcmSecurityAccess(void)
{
  VAR(uint8, RTE_DATA) Ldt_Data;

  SchM_ModeHook_Dcm_DcmSecurityAccess_Start();
  /* @INITIALIZATION: If mode machine instance is not yet initialized */
  if(Rte_CheckInitFlag(RTE_SCHM_INIT) == RTE_CLEAR)
  {
    Ldt_Data = RTE_TRANSITION_DcmSecurityAccess;
  }
  /* @INTRANSITION: If mode machine is in transition */
  else if(Rte_Gst_ActiveMode_Dcm_DcmSecurityAccess.bl_isInTransition != RTE_FALSE)
  {
    Ldt_Data = RTE_TRANSITION_DcmSecurityAccess;
  }
  /* @INDEFINEDMODE: If mode machine is in a defined mode */
  else
  {
    Ldt_Data = Rte_Gst_ActiveMode_Dcm_DcmSecurityAccess.dt_currentMode;
  }
  SchM_ModeHook_Dcm_DcmSecurityAccess_Return();
  /* @RETURN: Return Ldt_Data */
  return Ldt_Data;
}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "SchM_ModeMachine API checks and invokes all ONENTRY, ONTRANSITION, ONEXIT module entities according to user configuration." */
static FUNC(Std_ReturnType, RTE_CODE) SchM_ModeMachine_Dcm_DcmSecurityAccess(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with SCHM_E_OK*/
  uint16 Lu16_ReturnStatus = (uint16)SCHM_E_OK;

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy Data into global buffer */
  Rte_Gst_ActiveMode_Dcm_DcmSecurityAccess.dt_requestedMode = Data;

  Rte_Gst_ActiveMode_Dcm_DcmSecurityAccess.bl_isInTransition = RTE_TRUE;

  /* End of Critical Section */
  ResumeAllInterrupts();

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy requestedMode into currentMode */
  Rte_Gst_ActiveMode_Dcm_DcmSecurityAccess.dt_currentMode = Rte_Gst_ActiveMode_Dcm_DcmSecurityAccess.dt_requestedMode;

  Rte_Gst_ActiveMode_Dcm_DcmSecurityAccess.bl_isInTransition = RTE_FALSE;
  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @RETURN: Return the status */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "SchM_ModeMachine API checks and invokes all ONENTRY, ONTRANSITION, ONEXIT module entities according to user configuration." */
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) SchM_Switch_Dcm_DcmSecurityAccess(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with SCHM_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)SCHM_E_OK;

  SchM_SwitchHook_Dcm_DcmSecurityAccess_Start(Data);
  /* @INVALID API INVOCATION : If RTE_SCHM_INIT flag is clear */
  if(Rte_CheckInitFlag(RTE_SCHM_INIT) == RTE_CLEAR)
  {
    /* @RETURN: Return SCHM_E_UNINIT */
    Lu16_ReturnStatus = SCHM_E_UNINIT;
  }
  else
  {
    switch(Data)
    {
      case RTE_MODE_DcmSecurityAccess_DCM_SEC_LEV_L1:
      case RTE_MODE_DcmSecurityAccess_DCM_SEC_LEV_LOCKED:
      {
        /* @INVOKE: SchM_ModeMachine_Dcm_DcmSecurityAccess */
        Lu16_ReturnStatus = SchM_ModeMachine_Dcm_DcmSecurityAccess(Data);
        break;
      }
      default:
      {
        /* @RETURN: Return SCHM_E_INVALID */
        Lu16_ReturnStatus = (uint16)SCHM_E_INVALID;

        break;
      }
    }

  }
  SchM_SwitchHook_Dcm_DcmSecurityAccess_Return(Data);
  /* @RETURN: Return Lu16_ReturnStatus */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "SchM_StartTiming API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Not a defect:Low] "SchM_StartTiming API is generated according to user configuration." */
FUNC(void, RTE_CODE) SchM_StartTiming(void)
{
  SchM_StartTimingHook_Start();

    Rte_Gu8_InitFlag[RTE_SCHM_STARTTIMING] = RTE_SET;

    /* Activate Task OsTask_BSW_BG_Mem_76_Pfls_Main: Extended Task */
    SCHMSTARTAPI_M_OSActivateTask(OsTask_BSW_BG_Mem_76_Pfls_Main);

    /* Activate Task OsTask_BSW_BG_KeyM_Main: Extended Task */
    SCHMSTARTAPI_M_OSActivateTask(OsTask_BSW_BG_KeyM_Main);

    /* Activate Task OsTask_BSW_BG_Fota_Main: Extended Task */
    SCHMSTARTAPI_M_OSActivateTask(OsTask_BSW_BG_Fota_Main);

    /* Activate Task OsTask_BSW_BG_Crypto_Main: Extended Task */
    SCHMSTARTAPI_M_OSActivateTask(OsTask_BSW_BG_Crypto_Main);

    /* Set Alarm OsAlarm_BSW_10ms */
    SCHMSTARTAPI_M_OSSetRelAlarm(OsAlarm_BSW_10ms, 5U, 10U);

    /* Set Alarm OsAlarm_BSW_100ms */
    SCHMSTARTAPI_M_OSSetRelAlarm(OsAlarm_BSW_100ms, 20U, 100U);

    /* Set Alarm OsAlarm_BSW_BG_Crypto_Main */
    SCHMSTARTAPI_M_OSSetRelAlarm(OsAlarm_BSW_BG_Crypto_Main, 1U, 100U);

    /* Set Alarm OsAlarm_BSW_BG_Mem_76_Pfls_Main */
    SCHMSTARTAPI_M_OSSetRelAlarm(OsAlarm_BSW_BG_Mem_76_Pfls_Main, 1U, 5U);

    /* Set Alarm OsAlarm_BSW_5ms_Com */
    SCHMSTARTAPI_M_OSSetRelAlarm(OsAlarm_BSW_5ms_Com, 2U, 5U);

    /* Set Alarm OsAlarm_BSW_BG_Fota_Main */
    SCHMSTARTAPI_M_OSSetRelAlarm(OsAlarm_BSW_BG_Fota_Main, 1U, 5U);

    /* Set Alarm OsAlarm_BSW_BG_KeyM_Main */
    SCHMSTARTAPI_M_OSSetRelAlarm(OsAlarm_BSW_BG_KeyM_Main, 1U, 100U);

  SchM_StartTimingHook_Return();

}
/* polyspace-end CODE-METRIC:VG [Not a defect:Low] "SchM_StartTiming API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "SchM_StartTiming API is generated according to user configuration." */
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "SchM_Init API allocates and initializes system resources for the core on which it is called and this is based on user configuration." */
FUNC(void, RTE_CODE) SchM_Init(P2CONST(SchM_ConfigType,AUTOMATIC,RTE_CONST) ConfigPtr)
{
  SchM_InitHook_Start();

  RTE_UNUSED(ConfigPtr);
  Rte_Gu8_InitFlag[RTE_SCHM_INIT] = RTE_SET;

  (void)SchM_ModeMachineInitialization();

  SchM_InitHook_Return();
}
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "SchM_Init API allocates and initializes system resources for the core on which it is called and this is based on user configuration." */
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(void, RTE_CODE) SchM_Start(void)
{
  SchM_StartHook_Start();

  Rte_Gu8_InitFlag[RTE_SCHM_START] = RTE_SET;

  SchM_StartHook_Return();

}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "SchM_Deinit API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Not a defect:Low] "SchM_Deinit API is generated according to user configuration." */
FUNC(void, RTE_CODE) SchM_Deinit(void)
{
  SchM_DeinitHook_Start();

  Rte_Gu8_InitFlag[RTE_SCHM_STARTTIMING] = RTE_CLEAR;
  Rte_Gu8_InitFlag[RTE_SCHM_START] = RTE_CLEAR;
  Rte_Gu8_InitFlag[RTE_SCHM_INIT] = RTE_CLEAR;

  /* Cancel Alarm OsAlarm_BSW_BG_Fota_Main */
  SCHMDEINITAPI_M_OSCancelAlarm(OsAlarm_BSW_BG_Fota_Main);

  /* Cancel Alarm OsAlarm_BSW_BG_Mem_76_Pfls_Main */
  SCHMDEINITAPI_M_OSCancelAlarm(OsAlarm_BSW_BG_Mem_76_Pfls_Main);

  /* Cancel Alarm OsAlarm_BSW_BG_KeyM_Main */
  SCHMDEINITAPI_M_OSCancelAlarm(OsAlarm_BSW_BG_KeyM_Main);

  /* Cancel Alarm OsAlarm_BSW_BG_Crypto_Main */
  SCHMDEINITAPI_M_OSCancelAlarm(OsAlarm_BSW_BG_Crypto_Main);

  /* Cancel Alarm OsAlarm_BSW_10ms */
  SCHMDEINITAPI_M_OSCancelAlarm(OsAlarm_BSW_10ms);

  /* Cancel Alarm OsAlarm_BSW_100ms */
  SCHMDEINITAPI_M_OSCancelAlarm(OsAlarm_BSW_100ms);

  /* Cancel Alarm OsAlarm_BSW_5ms_Com */
  SCHMDEINITAPI_M_OSCancelAlarm(OsAlarm_BSW_5ms_Com);

  SchM_DeinitHook_Return();

}
/* polyspace-end CODE-METRIC:VG [Not a defect:Low] "SchM_Deinit API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "SchM_Deinit API is generated according to user configuration." */
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(void, RTE_CODE) Rte_SyncStart(void)
{
  #if (RTE_SYNC_START == STD_ON)
  do
  {
    RTE_MISRA_NOOP();
  } while(Rte_Gu8_InitFlag[RTE_START] < RTE_CORE_COUNT);
  #else
  RTE_MISRA_NOOP();
  #endif
}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Start_DefaultPartition API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Not a defect:Low] "Rte_Start_DefaultPartition API is generated according to user mode configuration and specification to provide functionality." */
static FUNC(Std_ReturnType, RTE_CODE) Rte_Start_DefaultPartition(void)
{
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  RTE_START_SET_SR_FLAGS_DEFAULTPARTITION;

  Rte_Gu8_InitFlag[RTE_START] = RTE_SET;

  (void)Rte_ModeMachineInitialization();

  /* Set Alarm OsAlarm_ASW_100ms */
  RTESTARTAPI_M_OSSetRelAlarm_BEGIN(OsAlarm_ASW_100ms, 18U, 100U, Ldt_ReturnStatus);
  /* Set Alarm OsAlarm_ASW_10ms */
  RTESTARTAPI_M_OSSetRelAlarm(OsAlarm_ASW_10ms, 3U, 10U, Ldt_ReturnStatus);

  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Not a defect:Low] "Rte_Start_DefaultPartition API is generated according to user mode configuration and specification to provide functionality." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Start_DefaultPartition API is generated according to user configuration." */
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Start API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Start API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Not a defect:Low] "Rte_Start API is generated according to user mode configuration and specification to provide functionality." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Start(void)
{
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_StartHook_Start();
  if(Rte_CheckInitFlag(RTE_SCHM_INIT) == RTE_CLEAR)
  {
    Ldt_ReturnStatus = RTE_E_UNINIT;
  }
  else
  {
    Ldt_ReturnStatus = Rte_Start_DefaultPartition();
    if(RTE_E_OK != Ldt_ReturnStatus)
    {
      Rte_Gu8_InitFlag[RTE_START] = RTE_CLEAR;
    }
  }
  Rte_StartHook_Return();

  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Not a defect:Low] "Rte_Start API is generated according to user mode configuration and specification to provide functionality." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Start API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Start API is generated based on AUTOSAR spec and user configuration." */
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Stop_DefaultPartition API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Not a defect:Low] "Rte_Stop_DefaultPartition API is generated according to user mode configuration and specification to provide functionality." */
static FUNC(Std_ReturnType, RTE_CODE) Rte_Stop_DefaultPartition(void)
{
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  /* Cancel Alarm OsAlarm_ASW_100ms */
  RTESTOPAPI_M_OSCancelAlarm_BEGIN(OsAlarm_ASW_100ms, Ldt_ReturnStatus);
  /* Cancel Alarm OsAlarm_ASW_10ms */
  RTESTOPAPI_M_OSCancelAlarm(OsAlarm_ASW_10ms, Ldt_ReturnStatus);

  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Not a defect:Low] "Rte_Stop_DefaultPartition API is generated according to user mode configuration and specification to provide functionality." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Stop_DefaultPartition API is generated according to user configuration." */
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Stop(void)
{
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_StopHook_Start();

  Rte_Gu8_InitFlag[RTE_START] = RTE_CLEAR;

  Ldt_ReturnStatus = Rte_Stop_DefaultPartition();

  Rte_StopHook_Return();

  return Ldt_ReturnStatus;
}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_SWC_AppMode_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "Rte_Write API is generated according to user configuration by Rte Generator." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Write_SWC_AppMode_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1(CONST(uint8, RTE_APPL_CONST) Data)
{
  uint16 Lu16_ReturnStatus = RTE_E_OK;

  /* polyspace-begin MISRA-C3:11.5 [Justified:Low] "Void pointer is followed by AUTOSAR Specification(SWS_RTE_03914) so that casting to another type is necessary." */
  Rte_WriteHook_SWC_AppMode_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start(Data);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_UNINIT */
    Lu16_ReturnStatus = RTE_E_UNINIT;
  }

  else
  {
    /* Start Critical Section */
    SuspendAllInterrupts();

    /* @Data Buffer Handling: Copy Data into global buffer */
    Rte_Gu8_BswM_Partition_Main_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1 = Data;
    /* @DRE: Set the data received event flag */
    Rte_SWC_AppMode_Gdt_EventFlagType.RTE_DRE_BswM_Immediate_SwcModeRequest_ComMMode_FD_CAN_1_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_54e83aba74aff75a = (RTE_SET)^(Rte_BswM_Partition_Main_Gdt_EventFlagType.RTE_DRE_BswM_Immediate_SwcModeRequest_ComMMode_FD_CAN_1_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_54e83aba74aff75a);

    /* End of Critical Section */
    ResumeAllInterrupts();

    /* @ActivateTask: Activate task */
    RTEAPI_M_OSActivateTask(OsTask_BSW_FG3_ComMModeRequest, Lu16_ReturnStatus, RTE_WRITE_SERVICEID);

  }

  Rte_WriteHook_SWC_AppMode_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return(Data);
  /* polyspace-end MISRA-C3:11.5 [Justified:Low] "Void pointer is followed by AUTOSAR Specification(SWS_RTE_03914) so that casting to another type is necessary." */
  /* Return Lu16_ReturnStatus */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "Rte_Write API is generated according to user configuration by Rte Generator." */
#define RTE_SWC_AppMode_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_ComM_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Switch_ComM_UM_ComMUser_FD_CAN_1_currentMode(CONST(ComM_ModeType, RTE_APPL_CONST) Data)
{
  Rte_SwitchHook_ComM_UM_ComMUser_FD_CAN_1_currentMode_Start(Data);
  RTE_UNUSED(Data);

  Rte_SwitchHook_ComM_UM_ComMUser_FD_CAN_1_currentMode_Return(Data);
  /* @RETURN: Return RTE_E_OK */
  return RTE_E_OK;
}
#define RTE_ComM_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_WdgM_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(uint8, RTE_CODE) Rte_Mode_WdgM_globalMode_currentMode(void)
{
  VAR(uint8, RTE_DATA) Ldt_Data = RTE_MODE_WdgM_Mode_SUPERVISION_OK;

  Rte_ModeHook_WdgM_globalMode_currentMode_Start();
  /* @INITIALIZATION: If mode machine instance is not yet initialized */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    Ldt_Data = RTE_TRANSITION_WdgM_Mode;
  }
  /* @INTRANSITION: If mode machine is in transition */
  else if(Rte_Gst_ActiveMode_WdgM_globalMode_currentMode.bl_isInTransition != RTE_FALSE)
  {
    Ldt_Data = RTE_TRANSITION_WdgM_Mode;
  }
  /* @INDEFINEDMODE: If mode machine is in a defined mode */
  else
  {
    Ldt_Data = Rte_Gst_ActiveMode_WdgM_globalMode_currentMode.dt_currentMode;
  }

  Rte_ModeHook_WdgM_globalMode_currentMode_Return();
  /* @RETURN: Return Ldt_Data */
  return Ldt_Data;
}
#define RTE_WdgM_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_WdgM_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
static FUNC(Std_ReturnType, RTE_CODE) Rte_ModeMachine_WdgM_globalMode_currentMode(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with RTE_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)RTE_E_OK;

  if(Rte_Gst_MSFlags_Tx_WdgM_globalMode_currentMode.bl_OvfFlag == Rte_Gst_MSFlags_Rx_WdgM_globalMode_currentMode.bl_OvfFlag)
  {
    /* Start Critical Section */
    SuspendAllInterrupts();

    /* @DATA BUFFER HANDLING: Copy Data into global buffer */
    Rte_Gdt_MSQ_c5d478a01163f838[Rte_Gdt_WriteCntr_c5d478a01163f838] = Data;

    /* End of Critical Section */
    ResumeAllInterrupts();

    /* @INCREMENT: Increment the Send pointer index */
    Rte_Gdt_WriteCntr_c5d478a01163f838 = ((Rte_Gdt_WriteCntr_c5d478a01163f838 + RTE_ONE) % RTE_MAXQSIZE_c5d478a01163f838);

    /* @FLAG HANDLING: Set Overflow flag if queue is full */
    if(Rte_Gdt_WriteCntr_c5d478a01163f838 == Rte_Gdt_ReadCntr_c5d478a01163f838)
    {
      /* Start Critical Section */
      SuspendAllInterrupts();

      Rte_Gst_MSFlags_Tx_WdgM_globalMode_currentMode.bl_OvfFlag = (Rte_Gst_MSFlags_Rx_WdgM_globalMode_currentMode.bl_OvfFlag)^RTE_SET;

      /* End of Critical Section */
      ResumeAllInterrupts();
    }
  }
  else
  {
    /* @RETURN: Return Lu16_ReturnStatus with RTE_E_LIMIT */
    Lu16_ReturnStatus = (uint16)RTE_E_LIMIT;
  }
  if(RTE_E_OK == Lu16_ReturnStatus)
  {
  }

  /* @RETURN: Return Lu16_ReturnStatus */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
#define RTE_WdgM_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_WdgM_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Switch_WdgM_globalMode_currentMode(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with RTE_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)RTE_E_OK;

  Rte_SwitchHook_WdgM_globalMode_currentMode_Start(Data);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_UNINIT */
    Lu16_ReturnStatus = RTE_E_UNINIT;
  }
  else
  {
    switch(Data)
    {
      case RTE_MODE_WdgM_Mode_SUPERVISION_DEACTIVATED:
      case RTE_MODE_WdgM_Mode_SUPERVISION_EXPIRED:
      case RTE_MODE_WdgM_Mode_SUPERVISION_FAILED:
      case RTE_MODE_WdgM_Mode_SUPERVISION_OK:
      case RTE_MODE_WdgM_Mode_SUPERVISION_STOPPED:
      {
        /* @INVOKE: Rte_ModeMachine_WdgM_globalMode_currentMode */
        Lu16_ReturnStatus = Rte_ModeMachine_WdgM_globalMode_currentMode(Data);
        break;
      }
      default:
      {
        /* @RETURN: Return RTE_E_INVALID */
        Lu16_ReturnStatus = (uint16)RTE_E_INVALID;

        break;
      }
    }
  }

  Rte_SwitchHook_WdgM_globalMode_currentMode_Return(Data);
  /* @RETURN: Return Lu16_ReturnStatus */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
#define RTE_WdgM_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_BswM_Partition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Switch_BswM_Partition_Main_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1(CONST(uint8, RTE_APPL_CONST) Data)
{
  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1_Start(Data);
  RTE_UNUSED(Data);

  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1_Return(Data);
  /* @RETURN: Return RTE_E_OK */
  return RTE_E_OK;
}
#define RTE_BswM_Partition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_BswM_Partition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_ModeMachine API must process various paths according to number of modes which is configured by user." */
static FUNC(Std_ReturnType, RTE_CODE) Rte_ModeMachine_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with RTE_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)RTE_E_OK;

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy Data into global buffer */
  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1.dt_requestedMode = Data;

  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1.bl_isInTransition = RTE_TRUE;

  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @ONENTRY: Invoke all ONENTRY Runnable Entitites */
  switch(Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1.dt_requestedMode)
  {
    case RTE_MODE_MDG_CanSMBORState_COMPLETE:
    {
      Rte_Runnable_SWC_AppMode_AppMode_CanSMBorStateSwitched_FD_CAN_1_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_CanSMBorStateSwitched_FD_CAN_1();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_CanSMBorStateSwitched_FD_CAN_1_Return();
      break;
    }
    case RTE_MODE_MDG_CanSMBORState_START:
    {
      Rte_Runnable_SWC_AppMode_AppMode_CanSMBorStateSwitched_FD_CAN_1_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_CanSMBorStateSwitched_FD_CAN_1();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_CanSMBorStateSwitched_FD_CAN_1_Return();
      break;
    }
    default:
    {
      break;
    }
  }

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy requestedMode into currentMode */
  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1.dt_currentMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1.dt_requestedMode;

  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1.bl_isInTransition = RTE_FALSE;

  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @RETURN: Return the status */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_ModeMachine API must process various paths according to number of modes which is configured by user." */
/* polyspace-end CODE-METRIC:PATH [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
#define RTE_BswM_Partition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_BswM_Partition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "Rte_Switch API is generated according to user configuration by Rte Generator." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Switch_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with RTE_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)RTE_E_OK;

  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Start(Data);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_UNINIT */
    Lu16_ReturnStatus = RTE_E_UNINIT;
  }
  else
  {
    switch(Data)
    {
      case RTE_MODE_MDG_CanSMBORState_COMPLETE:
      case RTE_MODE_MDG_CanSMBORState_START:
      case RTE_MODE_MDG_CanSMBORState_initmode:
      {
        /* @INVOKE: Rte_ModeMachine_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1 */
        Lu16_ReturnStatus = Rte_ModeMachine_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1(Data);
        break;
      }
      default:
      {
        /* @RETURN: Return RTE_E_INVALID */
        Lu16_ReturnStatus = (uint16)RTE_E_INVALID;

        break;
      }
    }

  }

  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Return(Data);
  /* @RETURN: Return Lu16_ReturnStatus */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "Rte_Switch API is generated according to user configuration by Rte Generator." */
#define RTE_BswM_Partition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_BswM_Partition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Switch_BswM_Partition_Main_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface(CONST(uint8, RTE_APPL_CONST) Data)
{
  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface_Start(Data);
  RTE_UNUSED(Data);

  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface_Return(Data);
  /* @RETURN: Return RTE_E_OK */
  return RTE_E_OK;
}
#define RTE_BswM_Partition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_BswM_Partition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_ModeMachine API must process various paths according to number of modes which is configured by user." */
static FUNC(Std_ReturnType, RTE_CODE) Rte_ModeMachine_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with RTE_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)RTE_E_OK;

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy Data into global buffer */
  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1.dt_requestedMode = Data;

  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1.bl_isInTransition = RTE_TRUE;

  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @ONENTRY: Invoke all ONENTRY Runnable Entitites */
  switch(Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1.dt_requestedMode)
  {
    case RTE_MODE_MDG_ComMMode_SILENT_COM:
    {
      Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_FD_CAN_1_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_ComMModeSwitched_FD_CAN_1();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_FD_CAN_1_Return();
      break;
    }
    case RTE_MODE_MDG_ComMMode_NO_COM:
    {
      Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_FD_CAN_1_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_ComMModeSwitched_FD_CAN_1();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_FD_CAN_1_Return();
      break;
    }
    case RTE_MODE_MDG_ComMMode_FULL_COM:
    {
      Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_FD_CAN_1_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_ComMModeSwitched_FD_CAN_1();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_FD_CAN_1_Return();
      break;
    }
    default:
    {
      break;
    }
  }

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy requestedMode into currentMode */
  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1.dt_currentMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1.dt_requestedMode;

  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1.bl_isInTransition = RTE_FALSE;

  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @RETURN: Return the status */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_ModeMachine API must process various paths according to number of modes which is configured by user." */
/* polyspace-end CODE-METRIC:PATH [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
#define RTE_BswM_Partition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_BswM_Partition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "Rte_Switch API is generated according to user configuration by Rte Generator." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Switch_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with RTE_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)RTE_E_OK;

  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start(Data);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_UNINIT */
    Lu16_ReturnStatus = RTE_E_UNINIT;
  }
  else
  {
    switch(Data)
    {
      case RTE_MODE_MDG_ComMMode_NO_COM:
      case RTE_MODE_MDG_ComMMode_SILENT_COM:
      case RTE_MODE_MDG_ComMMode_FULL_COM:
      {
        /* @INVOKE: Rte_ModeMachine_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1 */
        Lu16_ReturnStatus = Rte_ModeMachine_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1(Data);
        break;
      }
      default:
      {
        /* @RETURN: Return RTE_E_INVALID */
        Lu16_ReturnStatus = (uint16)RTE_E_INVALID;

        break;
      }
    }

  }

  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return(Data);
  /* @RETURN: Return Lu16_ReturnStatus */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "Rte_Switch API is generated according to user configuration by Rte Generator." */
#define RTE_BswM_Partition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_BswM_Partition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_ModeMachine API must process various paths according to number of modes which is configured by user." */
static FUNC(Std_ReturnType, RTE_CODE) Rte_ModeMachine_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with RTE_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)RTE_E_OK;

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy Data into global buffer */
  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface.dt_requestedMode = Data;

  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface.bl_isInTransition = RTE_TRUE;

  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @ONENTRY: Invoke all ONENTRY Runnable Entitites */
  switch(Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface.dt_requestedMode)
  {
    case RTE_MODE_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION:
    {
      Rte_Runnable_SWC_DiagnosticService_AppDcm_DiagnosticSessionControlNotification_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppDcm_DiagnosticSessionControlNotification();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_DiagnosticService_AppDcm_DiagnosticSessionControlNotification_Return();
      break;
    }
    case RTE_MODE_DcmDiagnosticSessionControl_DCM_EXTENDED_DIAGNOSTIC_SESSION:
    {
      Rte_Runnable_SWC_DiagnosticService_AppDcm_DiagnosticSessionControlNotification_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppDcm_DiagnosticSessionControlNotification();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_DiagnosticService_AppDcm_DiagnosticSessionControlNotification_Return();
      break;
    }
    default:
    {
      break;
    }
  }

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy requestedMode into currentMode */
  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface.dt_currentMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface.dt_requestedMode;

  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface.bl_isInTransition = RTE_FALSE;

  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @RETURN: Return the status */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_ModeMachine API must process various paths according to number of modes which is configured by user." */
/* polyspace-end CODE-METRIC:PATH [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
#define RTE_BswM_Partition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_BswM_Partition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "Rte_Switch API is generated according to user configuration by Rte Generator." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Switch_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with RTE_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)RTE_E_OK;

  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface_Start(Data);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_UNINIT */
    Lu16_ReturnStatus = RTE_E_UNINIT;
  }
  else
  {
    switch(Data)
    {
      case RTE_MODE_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION:
      case RTE_MODE_DcmDiagnosticSessionControl_DCM_EXTENDED_DIAGNOSTIC_SESSION:
      case RTE_MODE_DcmDiagnosticSessionControl_DCM_PROGRAMMING_SESSION:
      {
        /* @INVOKE: Rte_ModeMachine_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface */
        Lu16_ReturnStatus = Rte_ModeMachine_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface(Data);
        break;
      }
      default:
      {
        /* @RETURN: Return RTE_E_INVALID */
        Lu16_ReturnStatus = (uint16)RTE_E_INVALID;

        break;
      }
    }

  }

  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface_Return(Data);
  /* @RETURN: Return Lu16_ReturnStatus */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "Rte_Switch API is generated according to user configuration by Rte Generator." */
#define RTE_BswM_Partition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_BswM_Partition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Switch_BswM_Partition_Main_modeSwitchPort_Dcm_ControlDTCSettingModeSwitchInterface_Dcm_ControlDTCSettingModeSwitchInterface(CONST(uint8, RTE_APPL_CONST) Data)
{
  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_ControlDTCSettingModeSwitchInterface_Dcm_ControlDTCSettingModeSwitchInterface_Start(Data);
  RTE_UNUSED(Data);

  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_ControlDTCSettingModeSwitchInterface_Dcm_ControlDTCSettingModeSwitchInterface_Return(Data);
  /* @RETURN: Return RTE_E_OK */
  return RTE_E_OK;
}
#define RTE_BswM_Partition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_BswM_Partition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Switch_BswM_Partition_Main_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1(CONST(uint8, RTE_APPL_CONST) Data)
{
  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Start(Data);
  RTE_UNUSED(Data);

  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Return(Data);
  /* @RETURN: Return RTE_E_OK */
  return RTE_E_OK;
}
#define RTE_BswM_Partition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_BswM_Partition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
static FUNC(Std_ReturnType, RTE_CODE) Rte_ModeMachine_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with RTE_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)RTE_E_OK;

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy Data into global buffer */
  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent.dt_requestedMode = Data;

  /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "Not a defect. This flag is used to check the Mode which is in transition for another APIs." */
  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent.bl_isInTransition = RTE_TRUE;
  /* polyspace-end MISRA-C3:2.2 [Justified:Low] "Not a defect. This flag is used to check the Mode which is in transition for another APIs." */
  /* End of Critical Section */
  ResumeAllInterrupts();

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy requestedMode into currentMode */
  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent.dt_currentMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent.dt_requestedMode;

  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent.bl_isInTransition = RTE_FALSE;

  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @RETURN: Return the status */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
#define RTE_BswM_Partition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_BswM_Partition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Switch_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with RTE_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)RTE_E_OK;

  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent_Start(Data);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_UNINIT */
    Lu16_ReturnStatus = RTE_E_UNINIT;
  }
  else
  {
    switch(Data)
    {
      case RTE_MODE_MDG_WakeupEvent_POWER:
      case RTE_MODE_MDG_WakeupEvent_RESET:
      case RTE_MODE_MDG_WakeupEvent_INTERNAL_RESET:
      case RTE_MODE_MDG_WakeupEvent_INTERNAL_WDG:
      case RTE_MODE_MDG_WakeupEvent_EXTERNAL_WDG:
      case RTE_MODE_MDG_WakeupEvent_GPT:
      case RTE_MODE_MDG_WakeupEvent_FD_CAN_1_RX:
      case RTE_MODE_MDG_WakeupEvent_FD_CAN_1_RX_POLL:
      case RTE_MODE_MDG_WakeupEvent_INITIAL_MODE:
      {
        /* @INVOKE: Rte_ModeMachine_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent */
        Lu16_ReturnStatus = Rte_ModeMachine_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent(Data);
        break;
      }
      default:
      {
        /* @RETURN: Return RTE_E_INVALID */
        Lu16_ReturnStatus = (uint16)RTE_E_INVALID;

        break;
      }
    }

  }

  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent_Return(Data);
  /* @RETURN: Return Lu16_ReturnStatus */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
#define RTE_BswM_Partition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_BswM_Partition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_ModeMachine API must process various paths according to number of modes which is configured by user." */
static FUNC(Std_ReturnType, RTE_CODE) Rte_ModeMachine_BswM_Partition_Main_modeSwitchPort_InitState_InitState(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with RTE_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)RTE_E_OK;

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy Data into global buffer */
  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_InitState_InitState.dt_requestedMode = Data;

  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_InitState_InitState.bl_isInTransition = RTE_TRUE;

  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @ONENTRY: Invoke all ONENTRY Runnable Entitites */
  switch(Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_InitState_InitState.dt_requestedMode)
  {
    case RTE_MODE_MDG_InitState_COMPLETE:
    {
      Rte_Runnable_SWC_AppMode_AppMode_InitCompleted_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_InitCompleted();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_InitCompleted_Return();
      break;
    }
    default:
    {
      break;
    }
  }

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy requestedMode into currentMode */
  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_InitState_InitState.dt_currentMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_InitState_InitState.dt_requestedMode;

  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_InitState_InitState.bl_isInTransition = RTE_FALSE;

  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @RETURN: Return the status */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_ModeMachine API must process various paths according to number of modes which is configured by user." */
/* polyspace-end CODE-METRIC:PATH [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
#define RTE_BswM_Partition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_BswM_Partition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "Rte_Switch API is generated according to user configuration by Rte Generator." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Switch_BswM_Partition_Main_modeSwitchPort_InitState_InitState(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with RTE_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)RTE_E_OK;

  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_InitState_InitState_Start(Data);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_UNINIT */
    Lu16_ReturnStatus = RTE_E_UNINIT;
  }
  else
  {
    switch(Data)
    {
      case RTE_MODE_MDG_InitState_START:
      case RTE_MODE_MDG_InitState_COMPLETE:
      {
        /* @INVOKE: Rte_ModeMachine_BswM_Partition_Main_modeSwitchPort_InitState_InitState */
        Lu16_ReturnStatus = Rte_ModeMachine_BswM_Partition_Main_modeSwitchPort_InitState_InitState(Data);
        break;
      }
      default:
      {
        /* @RETURN: Return RTE_E_INVALID */
        Lu16_ReturnStatus = (uint16)RTE_E_INVALID;

        break;
      }
    }

  }

  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_InitState_InitState_Return(Data);
  /* @RETURN: Return Lu16_ReturnStatus */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "Rte_Switch API is generated according to user configuration by Rte Generator." */
#define RTE_BswM_Partition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_WdgM_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(uint8, RTE_CODE) Rte_Mode_WdgM_mode_SE_Init_currentMode(void)
{
  VAR(uint8, RTE_DATA) Ldt_Data = RTE_MODE_WdgM_Mode_SUPERVISION_OK;

  Rte_ModeHook_WdgM_mode_SE_Init_currentMode_Start();
  /* @INITIALIZATION: If mode machine instance is not yet initialized */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    Ldt_Data = RTE_TRANSITION_WdgM_Mode;
  }
  /* @INTRANSITION: If mode machine is in transition */
  else if(Rte_Gst_ActiveMode_WdgM_mode_SE_Init_currentMode.bl_isInTransition != RTE_FALSE)
  {
    Ldt_Data = RTE_TRANSITION_WdgM_Mode;
  }
  /* @INDEFINEDMODE: If mode machine is in a defined mode */
  else
  {
    Ldt_Data = Rte_Gst_ActiveMode_WdgM_mode_SE_Init_currentMode.dt_currentMode;
  }

  Rte_ModeHook_WdgM_mode_SE_Init_currentMode_Return();
  /* @RETURN: Return Ldt_Data */
  return Ldt_Data;
}
#define RTE_WdgM_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_WdgM_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
static FUNC(Std_ReturnType, RTE_CODE) Rte_ModeMachine_WdgM_mode_SE_Init_currentMode(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with RTE_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)RTE_E_OK;

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy Data into global buffer */
  Rte_Gst_ActiveMode_WdgM_mode_SE_Init_currentMode.dt_requestedMode = Data;

  /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "Not a defect. This flag is used to check the Mode which is in transition for another APIs." */
  Rte_Gst_ActiveMode_WdgM_mode_SE_Init_currentMode.bl_isInTransition = RTE_TRUE;
  /* polyspace-end MISRA-C3:2.2 [Justified:Low] "Not a defect. This flag is used to check the Mode which is in transition for another APIs." */
  /* End of Critical Section */
  ResumeAllInterrupts();

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy requestedMode into currentMode */
  Rte_Gst_ActiveMode_WdgM_mode_SE_Init_currentMode.dt_currentMode = Rte_Gst_ActiveMode_WdgM_mode_SE_Init_currentMode.dt_requestedMode;

  Rte_Gst_ActiveMode_WdgM_mode_SE_Init_currentMode.bl_isInTransition = RTE_FALSE;

  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @RETURN: Return the status */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
#define RTE_WdgM_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_WdgM_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Switch_WdgM_mode_SE_Init_currentMode(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with RTE_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)RTE_E_OK;

  Rte_SwitchHook_WdgM_mode_SE_Init_currentMode_Start(Data);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_UNINIT */
    Lu16_ReturnStatus = RTE_E_UNINIT;
  }
  else
  {
    switch(Data)
    {
      case RTE_MODE_WdgM_Mode_SUPERVISION_DEACTIVATED:
      case RTE_MODE_WdgM_Mode_SUPERVISION_EXPIRED:
      case RTE_MODE_WdgM_Mode_SUPERVISION_FAILED:
      case RTE_MODE_WdgM_Mode_SUPERVISION_OK:
      case RTE_MODE_WdgM_Mode_SUPERVISION_STOPPED:
      {
        /* @INVOKE: Rte_ModeMachine_WdgM_mode_SE_Init_currentMode */
        Lu16_ReturnStatus = Rte_ModeMachine_WdgM_mode_SE_Init_currentMode(Data);
        break;
      }
      default:
      {
        /* @RETURN: Return RTE_E_INVALID */
        Lu16_ReturnStatus = (uint16)RTE_E_INVALID;

        break;
      }
    }

  }

  Rte_SwitchHook_WdgM_mode_SE_Init_currentMode_Return(Data);
  /* @RETURN: Return Lu16_ReturnStatus */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
#define RTE_WdgM_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcuM_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_ModeMachine API must process various paths according to number of modes which is configured by user." */
static FUNC(Std_ReturnType, RTE_CODE) Rte_ModeMachine_EcuM_currentMode_currentMode(CONST(EcuM_StateType, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with RTE_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)RTE_E_OK;

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy Data into global buffer */
  Rte_Gst_ActiveMode_EcuM_currentMode_currentMode.dt_requestedMode = Data;

  Rte_Gst_ActiveMode_EcuM_currentMode_currentMode.bl_isInTransition = RTE_TRUE;

  /* End of Critical Section */
  ResumeAllInterrupts();

    /* @ACTIVATE MODE DISABLINGS: Invoke RTE_ToggleModeDisabling for all runnables having disabling dependency */
    switch(Rte_Gst_ActiveMode_EcuM_currentMode_currentMode.dt_requestedMode)
    {
      case RTE_MODE_EcuMode_ECUM_STATE_STARTUP_ONE:
      {
        Rte_MgrToggleModeDisabling_EcuM_currentMode_currentMode_ECUM_STATE_STARTUP_ONE(1);

        break;
      }
      case RTE_MODE_EcuMode_ECUM_STATE_STARTUP_THREE:
      {
        Rte_MgrToggleModeDisabling_EcuM_currentMode_currentMode_ECUM_STATE_STARTUP_THREE(1);

        break;
      }
      case RTE_MODE_EcuMode_ECUM_STATE_STARTUP_TWO:
      {
        Rte_MgrToggleModeDisabling_EcuM_currentMode_currentMode_ECUM_STATE_STARTUP_TWO(1);

        break;
      }
      default:
      {
        break;
      }
    }
  /* @ONENTRY: Invoke all ONENTRY Runnable Entitites */
  switch(Rte_Gst_ActiveMode_EcuM_currentMode_currentMode.dt_requestedMode)
  {
    case RTE_MODE_EcuMode_ECUM_STATE_APP_POST_RUN:
    {
      Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_EcuModeSwitched();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Return();
      break;
    }
    case RTE_MODE_EcuMode_ECUM_STATE_APP_RUN:
    {
      Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_EcuModeSwitched();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Return();
      break;
    }
    case RTE_MODE_EcuMode_ECUM_STATE_OFF:
    {
      Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_EcuModeSwitched();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Return();
      break;
    }
    case RTE_MODE_EcuMode_ECUM_STATE_PREP_SHUTDOWN:
    {
      Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_EcuModeSwitched();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Return();
      break;
    }
    case RTE_MODE_EcuMode_ECUM_STATE_RESET:
    {
      Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_EcuModeSwitched();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Return();
      break;
    }
    case RTE_MODE_EcuMode_ECUM_STATE_RUN:
    {
      Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_EcuModeSwitched();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Return();
      break;
    }
    case RTE_MODE_EcuMode_ECUM_STATE_SHUTDOWN:
    {
      Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_EcuModeSwitched();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Return();
      break;
    }
    case RTE_MODE_EcuMode_ECUM_STATE_SLEEP:
    {
      Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_EcuModeSwitched();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Return();
      break;
    }
    default:
    {
      break;
    }
  }

  if(Rte_Gst_ActiveMode_EcuM_currentMode_currentMode.dt_currentMode != Rte_Gst_ActiveMode_EcuM_currentMode_currentMode.dt_requestedMode)
  {
    /* @DEACTIVATE MODE DISABLINGS: Invoke RTE_ToggleModeDisabling for all runnables having disabling dependency */
    switch(Rte_Gst_ActiveMode_EcuM_currentMode_currentMode.dt_currentMode)
    {
      case RTE_MODE_EcuMode_ECUM_STATE_STARTUP_ONE:
      {
        Rte_MgrToggleModeDisabling_EcuM_currentMode_currentMode_ECUM_STATE_STARTUP_ONE(0);

        break;
      }
      case RTE_MODE_EcuMode_ECUM_STATE_STARTUP_THREE:
      {
        Rte_MgrToggleModeDisabling_EcuM_currentMode_currentMode_ECUM_STATE_STARTUP_THREE(0);

        break;
      }
      case RTE_MODE_EcuMode_ECUM_STATE_STARTUP_TWO:
      {
        Rte_MgrToggleModeDisabling_EcuM_currentMode_currentMode_ECUM_STATE_STARTUP_TWO(0);

        break;
      }
      default:
      {
        break;
      }
    }
  }

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy requestedMode into currentMode */
  Rte_Gst_ActiveMode_EcuM_currentMode_currentMode.dt_currentMode = Rte_Gst_ActiveMode_EcuM_currentMode_currentMode.dt_requestedMode;

  Rte_Gst_ActiveMode_EcuM_currentMode_currentMode.bl_isInTransition = RTE_FALSE;

  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @RETURN: Return the status */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_ModeMachine API must process various paths according to number of modes which is configured by user." */
/* polyspace-end CODE-METRIC:PATH [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
#define RTE_EcuM_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcuM_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "Rte_Switch API is generated according to user configuration by Rte Generator." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Switch_EcuM_currentMode_currentMode(CONST(EcuM_StateType, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with RTE_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)RTE_E_OK;

  Rte_SwitchHook_EcuM_currentMode_currentMode_Start(Data);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_UNINIT */
    Lu16_ReturnStatus = RTE_E_UNINIT;
  }
  else
  {
    switch(Data)
    {
      case RTE_MODE_EcuMode_ECUM_STATE_STARTUP_ONE:
      case RTE_MODE_EcuMode_ECUM_STATE_STARTUP_TWO:
      case RTE_MODE_EcuMode_ECUM_STATE_STARTUP_THREE:
      case RTE_MODE_EcuMode_ECUM_STATE_RUN:
      case RTE_MODE_EcuMode_ECUM_STATE_APP_RUN:
      case RTE_MODE_EcuMode_ECUM_STATE_APP_POST_RUN:
      case RTE_MODE_EcuMode_ECUM_STATE_SHUTDOWN:
      case RTE_MODE_EcuMode_ECUM_STATE_PREP_SHUTDOWN:
      case RTE_MODE_EcuMode_ECUM_STATE_SLEEP:
      case RTE_MODE_EcuMode_ECUM_STATE_OFF:
      case RTE_MODE_EcuMode_ECUM_STATE_RESET:
      {
        /* @INVOKE: Rte_ModeMachine_EcuM_currentMode_currentMode */
        Lu16_ReturnStatus = Rte_ModeMachine_EcuM_currentMode_currentMode(Data);
        break;
      }
      default:
      {
        /* @RETURN: Return RTE_E_INVALID */
        Lu16_ReturnStatus = (uint16)RTE_E_INVALID;

        break;
      }
    }

  }

  Rte_SwitchHook_EcuM_currentMode_currentMode_Return(Data);
  /* @RETURN: Return Lu16_ReturnStatus */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "Rte_Switch API is generated according to user configuration by Rte Generator." */
#define RTE_EcuM_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_SWC_AppMode_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(uint8, RTE_CODE) Rte_Mode_SWC_AppMode_modeNotificationPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode)
{
  VAR(uint8, RTE_DATA) Ldt_Data = RTE_MODE_MDG_ComMMode_NO_COM;

  Rte_ModeHook_SWC_AppMode_modeNotificationPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start(previousMode, nextMode);
  /* @INITIALIZATION: If mode machine instance is not yet initialized */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    Ldt_Data = RTE_TRANSITION_MDG_ComMMode;
    *previousMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1.dt_requestedMode;
  }
  /* @INTRANSITION: If mode machine is in transition */
  else if(Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1.bl_isInTransition != RTE_FALSE)
  {
    Ldt_Data = RTE_TRANSITION_MDG_ComMMode;
    *previousMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1.dt_requestedMode;
  }
  /* @INDEFINEDMODE: If mode machine is in a defined mode */
  else
  {
    Ldt_Data = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1.dt_currentMode;
    *previousMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1.dt_currentMode;
  }

  Rte_ModeHook_SWC_AppMode_modeNotificationPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return(previousMode, nextMode);
  /* @RETURN: Return Ldt_Data */
  return Ldt_Data;
}
#define RTE_SWC_AppMode_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_SWC_DiagnosticService_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_DiagnosticService_DCM_Services_GetSecurityLevel(P2VAR(Dcm_SecLevelType, AUTOMATIC, RTE_APPL_DATA) SecLevel)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSecurityLevel_Start(SecLevel);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }
  /* @NULL_PTR: NULL_PTR check in case of composite data type or transformerError */
  else if(NULL_PTR == SecLevel)
  {
    /* @RETURN: Return RTE_E_INVALID_ARGS */
    Ldt_ReturnStatus = RTE_E_INVALID_ARGS;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_Dcm_Dcm_GetSecurityLevel_Start();
    Ldt_ReturnStatus = Dcm_GetSecurityLevel(SecLevel);
    Rte_Runnable_Dcm_Dcm_GetSecurityLevel_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSecurityLevel_Return(SecLevel);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_SWC_DiagnosticService_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_Dcm_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dcm_SecurityAccess_L1_GetSeed(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) Seed, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_Dcm_SecurityAccess_L1_GetSeed_Start(OpStatus, Seed, ErrorCode);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }
  /* @NULL_PTR: NULL_PTR check in case of composite data type or transformerError */
  else if((NULL_PTR == Seed) || (NULL_PTR == ErrorCode))
  {
    /* @RETURN: Return RTE_E_INVALID_ARGS */
    Ldt_ReturnStatus = RTE_E_INVALID_ARGS;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSeed_L1_Start();
    Ldt_ReturnStatus = AppDcm_GetSeed_L1(OpStatus, Seed, ErrorCode);
    Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSeed_L1_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_Dcm_SecurityAccess_L1_GetSeed_Return(OpStatus, Seed, ErrorCode);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_Dcm_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_Dcm_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dcm_CallbackDCMRequestServices_ECU1_StartProtocol(VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, VAR(uint16, AUTOMATIC) TesterSourceAddress, VAR(uint16, AUTOMATIC) ConnectionId)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StartProtocol_Start(ProtocolType, TesterSourceAddress, ConnectionId);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_SWC_DiagnosticService_AppDcm_StartProtocol_Start();
    Ldt_ReturnStatus = AppDcm_StartProtocol(ProtocolType, TesterSourceAddress, ConnectionId);
    Rte_Runnable_SWC_DiagnosticService_AppDcm_StartProtocol_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StartProtocol_Return(ProtocolType, TesterSourceAddress, ConnectionId);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_Dcm_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_SWC_AppMode_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_AppMode_clientPort_StateRequest_RequestSleep(VAR(EcuM_UserType, AUTOMATIC) user, P2VAR(uint32, AUTOMATIC, RTE_APPL_DATA) sleepCondition)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestSleep_Start(user, sleepCondition);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }
  /* @NULL_PTR: NULL_PTR check in case of composite data type or transformerError */
  else if(NULL_PTR == sleepCondition)
  {
    /* @RETURN: Return RTE_E_INVALID_ARGS */
    Ldt_ReturnStatus = RTE_E_INVALID_ARGS;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_RequestSleep_Start();
    Ldt_ReturnStatus = EcuM_RequestSleep(user, sleepCondition);
    Rte_Runnable_EcuM_EcuM_RequestSleep_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestSleep_Return(user, sleepCondition);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_SWC_AppMode_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_Dcm_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dcm_UploadDownloadServices_ProcessTransferDataWrite(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, VAR(uint8, AUTOMATIC) MemoryIdentifier, VAR(uint32, AUTOMATIC) MemoryAddress, VAR(uint32, AUTOMATIC) MemorySize, P2CONST(uint8, AUTOMATIC, RTE_APPL_CONST) MemoryData, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataWrite_Start(OpStatus, MemoryIdentifier, MemoryAddress, MemorySize, MemoryData, ErrorCode);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }
  /* @NULL_PTR: NULL_PTR check in case of composite data type or transformerError */
  else if((NULL_PTR == MemoryData) || (NULL_PTR == ErrorCode))
  {
    /* @RETURN: Return RTE_E_INVALID_ARGS */
    Ldt_ReturnStatus = RTE_E_INVALID_ARGS;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataWrite_Start();
    Ldt_ReturnStatus = AppDcm_UploadDownloadServices_ProcessTransferDataWrite(OpStatus, MemoryIdentifier, MemoryAddress, MemorySize, MemoryData, ErrorCode);
    Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataWrite_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataWrite_Return(OpStatus, MemoryIdentifier, MemoryAddress, MemorySize, MemoryData, ErrorCode);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_Dcm_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_Dcm_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Indication(VAR(uint8, AUTOMATIC) SID, P2CONST(uint8, AUTOMATIC, RTE_APPL_CONST) RequestData, VAR(uint16, AUTOMATIC) DataSize, VAR(uint8, AUTOMATIC) ReqType, VAR(uint16, AUTOMATIC) ConnectionId, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode, VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, VAR(uint16, AUTOMATIC) TesterSourceAddress)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Indication_Start(SID, RequestData, DataSize, ReqType, ConnectionId, ErrorCode, ProtocolType, TesterSourceAddress);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }
  /* @NULL_PTR: NULL_PTR check in case of composite data type or transformerError */
  else if((NULL_PTR == RequestData) || (NULL_PTR == ErrorCode))
  {
    /* @RETURN: Return RTE_E_INVALID_ARGS */
    Ldt_ReturnStatus = RTE_E_INVALID_ARGS;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Indication_Start();
    Ldt_ReturnStatus = ServiceRequestManufacturerNotification_Indication(SID, RequestData, DataSize, ReqType, ConnectionId, ErrorCode, ProtocolType, TesterSourceAddress);
    Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Indication_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Indication_Return(SID, RequestData, DataSize, ReqType, ConnectionId, ErrorCode, ProtocolType, TesterSourceAddress);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_Dcm_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
#define RTE_SWC_WdgMTest_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_WdgMTest_SE_WdgMTest_CheckpointReached(void)
{
  Rte_CallHook_SWC_WdgMTest_SE_WdgMTest_CheckpointReached_Start();

  Rte_CallHook_SWC_WdgMTest_SE_WdgMTest_CheckpointReached_Return();
  /* Return RTE_E_UNCONNECTED */
  return RTE_E_UNCONNECTED;
}
#define RTE_SWC_WdgMTest_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_Dcm_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Confirmation(VAR(uint8, AUTOMATIC) SID, VAR(uint8, AUTOMATIC) ReqType, VAR(uint16, AUTOMATIC) ConnectionId, VAR(Dcm_ConfirmationStatusType, AUTOMATIC) ConfirmationStatus, VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, VAR(uint16, AUTOMATIC) TesterSourceAddress)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Confirmation_Start(SID, ReqType, ConnectionId, ConfirmationStatus, ProtocolType, TesterSourceAddress);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Confirmation_Start();
    Ldt_ReturnStatus = ServiceRequestManufacturerNotification_Confirmation(SID, ReqType, ConnectionId, ConfirmationStatus, ProtocolType, TesterSourceAddress);
    Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Confirmation_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Confirmation_Return(SID, ReqType, ConnectionId, ConfirmationStatus, ProtocolType, TesterSourceAddress);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_Dcm_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_Dcm_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Indication(VAR(uint8, AUTOMATIC) SID, P2CONST(uint8, AUTOMATIC, RTE_APPL_CONST) RequestData, VAR(uint16, AUTOMATIC) DataSize, VAR(uint8, AUTOMATIC) ReqType, VAR(uint16, AUTOMATIC) ConnectionId, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode, VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, VAR(uint16, AUTOMATIC) TesterSourceAddress)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Indication_Start(SID, RequestData, DataSize, ReqType, ConnectionId, ErrorCode, ProtocolType, TesterSourceAddress);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }
  /* @NULL_PTR: NULL_PTR check in case of composite data type or transformerError */
  else if((NULL_PTR == RequestData) || (NULL_PTR == ErrorCode))
  {
    /* @RETURN: Return RTE_E_INVALID_ARGS */
    Ldt_ReturnStatus = RTE_E_INVALID_ARGS;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Indication_Start();
    Ldt_ReturnStatus = Fota_SupplierNotification_ServiceRequest_Indication(SID, RequestData, DataSize, ReqType, ConnectionId, ErrorCode, ProtocolType, TesterSourceAddress);
    Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Indication_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Indication_Return(SID, RequestData, DataSize, ReqType, ConnectionId, ErrorCode, ProtocolType, TesterSourceAddress);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_Dcm_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

#define RTE_SWC_AppMode_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(EcuM_StateType, RTE_CODE) Rte_Mode_SWC_AppMode_modeNotificationPort_currentMode_currentMode(P2VAR(EcuM_StateType, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(EcuM_StateType, AUTOMATIC, RTE_APPL_DATA) nextMode)
{
  VAR(EcuM_StateType, RTE_DATA) Ldt_Data = RTE_MODE_EcuMode_ECUM_STATE_STARTUP_ONE;

  Rte_ModeHook_SWC_AppMode_modeNotificationPort_currentMode_currentMode_Start(previousMode, nextMode);
  /* @INITIALIZATION: If mode machine instance is not yet initialized */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    Ldt_Data = RTE_TRANSITION_EcuMode;
    *previousMode = Rte_Gst_ActiveMode_EcuM_currentMode_currentMode.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_EcuM_currentMode_currentMode.dt_requestedMode;
  }
  /* @INTRANSITION: If mode machine is in transition */
  else if(Rte_Gst_ActiveMode_EcuM_currentMode_currentMode.bl_isInTransition != RTE_FALSE)
  {
    Ldt_Data = RTE_TRANSITION_EcuMode;
    *previousMode = Rte_Gst_ActiveMode_EcuM_currentMode_currentMode.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_EcuM_currentMode_currentMode.dt_requestedMode;
  }
  /* @INDEFINEDMODE: If mode machine is in a defined mode */
  else
  {
    Ldt_Data = Rte_Gst_ActiveMode_EcuM_currentMode_currentMode.dt_currentMode;
    *previousMode = Rte_Gst_ActiveMode_EcuM_currentMode_currentMode.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_EcuM_currentMode_currentMode.dt_currentMode;
  }

  Rte_ModeHook_SWC_AppMode_modeNotificationPort_currentMode_currentMode_Return(previousMode, nextMode);
  /* @RETURN: Return Ldt_Data */
  return Ldt_Data;
}
#define RTE_SWC_AppMode_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_SWC_AppMode_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_AppMode_requirePort_EcuMTime_GetCurrentTime(P2VAR(EcuM_TimeType, AUTOMATIC, RTE_APPL_DATA) time)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetCurrentTime_Start(time);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }
  /* @NULL_PTR: NULL_PTR check in case of composite data type or transformerError */
  else if(NULL_PTR == time)
  {
    /* @RETURN: Return RTE_E_INVALID_ARGS */
    Ldt_ReturnStatus = RTE_E_INVALID_ARGS;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_GetCurrentTime_Start();
    Ldt_ReturnStatus = EcuM_GetCurrentTime(time);
    Rte_Runnable_EcuM_EcuM_GetCurrentTime_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetCurrentTime_Return(time);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_SWC_AppMode_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
#define RTE_Dcm_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dcm_DataServices_Data_FF00H_ReadData(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) Data)
{
  Rte_CallHook_Dcm_DataServices_Data_FF00H_ReadData_Start(Data);

  RTE_UNUSED(Data);
  Rte_CallHook_Dcm_DataServices_Data_FF00H_ReadData_Return(Data);
  /* Return RTE_E_UNCONNECTED */
  return RTE_E_UNCONNECTED;
}
#define RTE_Dcm_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_Dcm_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Confirmation(VAR(uint8, AUTOMATIC) SID, VAR(uint8, AUTOMATIC) ReqType, VAR(uint16, AUTOMATIC) ConnectionId, VAR(Dcm_ConfirmationStatusType, AUTOMATIC) ConfirmationStatus, VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, VAR(uint16, AUTOMATIC) TesterSourceAddress)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Confirmation_Start(SID, ReqType, ConnectionId, ConfirmationStatus, ProtocolType, TesterSourceAddress);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Confirmation_Start();
    Ldt_ReturnStatus = Fota_SupplierNotification_ServiceRequest_Confirmation(SID, ReqType, ConnectionId, ConfirmationStatus, ProtocolType, TesterSourceAddress);
    Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Confirmation_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Confirmation_Return(SID, ReqType, ConnectionId, ConfirmationStatus, ProtocolType, TesterSourceAddress);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_Dcm_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_SWC_AppMode_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_AppMode_requirePort_BootTarget_SelectBootTarget(VAR(EcuM_BootTargetType, AUTOMATIC) target)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_AppMode_requirePort_BootTarget_SelectBootTarget_Start(target);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_SelectBootTarget_Start();
    Ldt_ReturnStatus = EcuM_SelectBootTarget(target);
    Rte_Runnable_EcuM_EcuM_SelectBootTarget_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_SWC_AppMode_requirePort_BootTarget_SelectBootTarget_Return(target);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_SWC_AppMode_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
#define RTE_SWC_AppMode_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetCurrentComMode(P2VAR(ComM_ModeType, AUTOMATIC, RTE_APPL_DATA) ComMode)
{
  Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetCurrentComMode_Start(ComMode);

  RTE_UNUSED(ComMode);
  Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetCurrentComMode_Return(ComMode);
  /* Return RTE_E_UNCONNECTED */
  return RTE_E_UNCONNECTED;
}
#define RTE_SWC_AppMode_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_SWC_AppMode_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_AppMode_requirePort_BootTarget_GetBootTarget(P2VAR(EcuM_BootTargetType, AUTOMATIC, RTE_APPL_DATA) target)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_AppMode_requirePort_BootTarget_GetBootTarget_Start(target);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }
  /* @NULL_PTR: NULL_PTR check in case of composite data type or transformerError */
  else if(NULL_PTR == target)
  {
    /* @RETURN: Return RTE_E_INVALID_ARGS */
    Ldt_ReturnStatus = RTE_E_INVALID_ARGS;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_GetBootTarget_Start();
    Ldt_ReturnStatus = EcuM_GetBootTarget(target);
    Rte_Runnable_EcuM_EcuM_GetBootTarget_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_SWC_AppMode_requirePort_BootTarget_GetBootTarget_Return(target);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_SWC_AppMode_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

#define RTE_SWC_DiagnosticService_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(uint8, RTE_CODE) Rte_Mode_SWC_DiagnosticService_modeNotificationPort_SessionControl_Dcm_DiagnosticSessionControlModeSwitchInterface(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode)
{
  VAR(uint8, RTE_DATA) Ldt_Data = RTE_MODE_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION;

  Rte_ModeHook_SWC_DiagnosticService_modeNotificationPort_SessionControl_Dcm_DiagnosticSessionControlModeSwitchInterface_Start(previousMode, nextMode);
  /* @INITIALIZATION: If mode machine instance is not yet initialized */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    Ldt_Data = RTE_TRANSITION_DcmDiagnosticSessionControl;
    *previousMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface.dt_requestedMode;
  }
  /* @INTRANSITION: If mode machine is in transition */
  else if(Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface.bl_isInTransition != RTE_FALSE)
  {
    Ldt_Data = RTE_TRANSITION_DcmDiagnosticSessionControl;
    *previousMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface.dt_requestedMode;
  }
  /* @INDEFINEDMODE: If mode machine is in a defined mode */
  else
  {
    Ldt_Data = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface.dt_currentMode;
    *previousMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface.dt_currentMode;
  }

  Rte_ModeHook_SWC_DiagnosticService_modeNotificationPort_SessionControl_Dcm_DiagnosticSessionControlModeSwitchInterface_Return(previousMode, nextMode);
  /* @RETURN: Return Ldt_Data */
  return Ldt_Data;
}
#define RTE_SWC_DiagnosticService_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
#define RTE_SWC_DiagnosticService_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_DiagnosticService_HaeHsmRandomGenerate_L1_CsmRandomGenerateConfig_RandomGenerate(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) resultBuffer, P2VAR(uint32, AUTOMATIC, RTE_APPL_DATA) resultLength)
{
  Rte_CallHook_SWC_DiagnosticService_HaeHsmRandomGenerate_L1_CsmRandomGenerateConfig_RandomGenerate_Start(resultBuffer, resultLength);

  RTE_UNUSED(resultBuffer);

  RTE_UNUSED(resultLength);
  Rte_CallHook_SWC_DiagnosticService_HaeHsmRandomGenerate_L1_CsmRandomGenerateConfig_RandomGenerate_Return(resultBuffer, resultLength);
  /* Return RTE_E_UNCONNECTED */
  return RTE_E_UNCONNECTED;
}
#define RTE_SWC_DiagnosticService_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
#define RTE_Dcm_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dcm_DataServices_Data_FF00H_ConditionCheckRead(P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode)
{
  Rte_CallHook_Dcm_DataServices_Data_FF00H_ConditionCheckRead_Start(ErrorCode);

  RTE_UNUSED(ErrorCode);
  Rte_CallHook_Dcm_DataServices_Data_FF00H_ConditionCheckRead_Return(ErrorCode);
  /* Return RTE_E_UNCONNECTED */
  return RTE_E_UNCONNECTED;
}
#define RTE_Dcm_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_Dcm_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dcm_SecurityAccess_L1_SetSecurityAttemptCounter(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, VAR(uint8, AUTOMATIC) AttemptCounter)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_Dcm_SecurityAccess_L1_SetSecurityAttemptCounter_Start(OpStatus, AttemptCounter);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_SWC_DiagnosticService_AppDcm_SetSecurityAttemptCounter_L1_Start();
    Ldt_ReturnStatus = AppDcm_SetSecurityAttemptCounter_L1(OpStatus, AttemptCounter);
    Rte_Runnable_SWC_DiagnosticService_AppDcm_SetSecurityAttemptCounter_L1_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_Dcm_SecurityAccess_L1_SetSecurityAttemptCounter_Return(OpStatus, AttemptCounter);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_Dcm_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_Dcm_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dcm_UploadDownloadServices_ProcessTransferDataRead(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, VAR(uint8, AUTOMATIC) MemoryIdentifier, VAR(uint32, AUTOMATIC) MemoryAddress, VAR(uint32, AUTOMATIC) MemorySize, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) MemoryData, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataRead_Start(OpStatus, MemoryIdentifier, MemoryAddress, MemorySize, MemoryData, ErrorCode);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }
  /* @NULL_PTR: NULL_PTR check in case of composite data type or transformerError */
  else if((NULL_PTR == MemoryData) || (NULL_PTR == ErrorCode))
  {
    /* @RETURN: Return RTE_E_INVALID_ARGS */
    Ldt_ReturnStatus = RTE_E_INVALID_ARGS;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataRead_Start();
    Ldt_ReturnStatus = AppDcm_UploadDownloadServices_ProcessTransferDataRead(OpStatus, MemoryIdentifier, MemoryAddress, MemorySize, MemoryData, ErrorCode);
    Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataRead_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataRead_Return(OpStatus, MemoryIdentifier, MemoryAddress, MemorySize, MemoryData, ErrorCode);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_Dcm_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_Dcm_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dcm_UploadDownloadServices_ProcessRequestTransferExit(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestTransferExit_Start(OpStatus, ErrorCode);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }
  /* @NULL_PTR: NULL_PTR check in case of composite data type or transformerError */
  else if(NULL_PTR == ErrorCode)
  {
    /* @RETURN: Return RTE_E_INVALID_ARGS */
    Ldt_ReturnStatus = RTE_E_INVALID_ARGS;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestTransferExit_Start();
    Ldt_ReturnStatus = AppDcm_UploadDownloadServices_ProcessRequestTransferExit(OpStatus, ErrorCode);
    Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestTransferExit_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestTransferExit_Return(OpStatus, ErrorCode);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_Dcm_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
#define RTE_Dcm_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dcm_DataServices_Data_FF00H_WriteData(P2CONST(uint8, AUTOMATIC, RTE_APPL_CONST) Data, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode)
{
  Rte_CallHook_Dcm_DataServices_Data_FF00H_WriteData_Start(Data, ErrorCode);

  RTE_UNUSED(Data);

  RTE_UNUSED(ErrorCode);
  Rte_CallHook_Dcm_DataServices_Data_FF00H_WriteData_Return(Data, ErrorCode);
  /* Return RTE_E_UNCONNECTED */
  return RTE_E_UNCONNECTED;
}
#define RTE_Dcm_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

#define RTE_SWC_AppMode_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(uint8, RTE_CODE) Rte_Mode_SWC_AppMode_modeNotificationPort_InitState_InitState(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode)
{
  VAR(uint8, RTE_DATA) Ldt_Data = RTE_MODE_MDG_InitState_START;

  Rte_ModeHook_SWC_AppMode_modeNotificationPort_InitState_InitState_Start(previousMode, nextMode);
  /* @INITIALIZATION: If mode machine instance is not yet initialized */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    Ldt_Data = RTE_TRANSITION_MDG_InitState;
    *previousMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_InitState_InitState.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_InitState_InitState.dt_requestedMode;
  }
  /* @INTRANSITION: If mode machine is in transition */
  else if(Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_InitState_InitState.bl_isInTransition != RTE_FALSE)
  {
    Ldt_Data = RTE_TRANSITION_MDG_InitState;
    *previousMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_InitState_InitState.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_InitState_InitState.dt_requestedMode;
  }
  /* @INDEFINEDMODE: If mode machine is in a defined mode */
  else
  {
    Ldt_Data = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_InitState_InitState.dt_currentMode;
    *previousMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_InitState_InitState.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_InitState_InitState.dt_currentMode;
  }

  Rte_ModeHook_SWC_AppMode_modeNotificationPort_InitState_InitState_Return(previousMode, nextMode);
  /* @RETURN: Return Ldt_Data */
  return Ldt_Data;
}
#define RTE_SWC_AppMode_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_Dcm_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dcm_CallbackDCMRequestServices_ECU1_StopProtocol(VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, VAR(uint16, AUTOMATIC) TesterSourceAddress, VAR(uint16, AUTOMATIC) ConnectionId)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StopProtocol_Start(ProtocolType, TesterSourceAddress, ConnectionId);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_SWC_DiagnosticService_AppDcm_StopProtocol_Start();
    Ldt_ReturnStatus = AppDcm_StopProtocol(ProtocolType, TesterSourceAddress, ConnectionId);
    Rte_Runnable_SWC_DiagnosticService_AppDcm_StopProtocol_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StopProtocol_Return(ProtocolType, TesterSourceAddress, ConnectionId);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_Dcm_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_SWC_AppMode_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_AppMode_requirePort_ShutdownTarget_GetLastShutdownTarget(P2VAR(EcuM_ShutdownTargetType, AUTOMATIC, RTE_APPL_DATA) shutdownTarget, P2VAR(EcuM_ShutdownModeType, AUTOMATIC, RTE_APPL_DATA) shutdownMode)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetLastShutdownTarget_Start(shutdownTarget, shutdownMode);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }
  /* @NULL_PTR: NULL_PTR check in case of composite data type or transformerError */
  else if((NULL_PTR == shutdownTarget) || (NULL_PTR == shutdownMode))
  {
    /* @RETURN: Return RTE_E_INVALID_ARGS */
    Ldt_ReturnStatus = RTE_E_INVALID_ARGS;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_GetLastShutdownTarget_Start();
    Ldt_ReturnStatus = EcuM_GetLastShutdownTarget(shutdownTarget, shutdownMode);
    Rte_Runnable_EcuM_EcuM_GetLastShutdownTarget_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetLastShutdownTarget_Return(shutdownTarget, shutdownMode);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_SWC_AppMode_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_SWC_DiagnosticService_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_DiagnosticService_DCM_Services_GetSesCtrlType(P2VAR(Dcm_SesCtrlType, AUTOMATIC, RTE_APPL_DATA) SesCtrlType)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSesCtrlType_Start(SesCtrlType);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }
  /* @NULL_PTR: NULL_PTR check in case of composite data type or transformerError */
  else if(NULL_PTR == SesCtrlType)
  {
    /* @RETURN: Return RTE_E_INVALID_ARGS */
    Ldt_ReturnStatus = RTE_E_INVALID_ARGS;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_Dcm_Dcm_GetSesCtrlType_Start();
    Ldt_ReturnStatus = Dcm_GetSesCtrlType(SesCtrlType);
    Rte_Runnable_Dcm_Dcm_GetSesCtrlType_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSesCtrlType_Return(SesCtrlType);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_SWC_DiagnosticService_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_SWC_AppMode_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_AppMode_requirePort_EcuMTime_GetWakeupTime(P2VAR(EcuM_TimeType, AUTOMATIC, RTE_APPL_DATA) time)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetWakeupTime_Start(time);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }
  /* @NULL_PTR: NULL_PTR check in case of composite data type or transformerError */
  else if(NULL_PTR == time)
  {
    /* @RETURN: Return RTE_E_INVALID_ARGS */
    Ldt_ReturnStatus = RTE_E_INVALID_ARGS;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_GetWakeupTime_Start();
    Ldt_ReturnStatus = EcuM_GetWakeupTime(time);
    Rte_Runnable_EcuM_EcuM_GetWakeupTime_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetWakeupTime_Return(time);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_SWC_AppMode_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

#define RTE_SWC_WdgMTest_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(uint8, RTE_CODE) Rte_Mode_SWC_WdgMTest_globalMode_currentMode(void)
{
  VAR(uint8, RTE_DATA) Ldt_Data = RTE_MODE_WdgM_Mode_SUPERVISION_OK;

  Rte_ModeHook_SWC_WdgMTest_globalMode_currentMode_Start();
  /* @INITIALIZATION: If mode machine instance is not yet initialized */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    Ldt_Data = RTE_TRANSITION_WdgM_Mode;
  }
  /* @INTRANSITION: If mode machine is in transition */
  else if(Rte_Gst_ActiveMode_WdgM_globalMode_currentMode.bl_isInTransition != RTE_FALSE)
  {
    Ldt_Data = RTE_TRANSITION_WdgM_Mode;
  }
  /* @INDEFINEDMODE: If mode machine is in a defined mode */
  else
  {
    Ldt_Data = Rte_Gst_ActiveMode_WdgM_globalMode_currentMode.dt_currentMode;
  }

  Rte_ModeHook_SWC_WdgMTest_globalMode_currentMode_Return();
  /* @RETURN: Return Ldt_Data */
  return Ldt_Data;
}
#define RTE_SWC_WdgMTest_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_SWC_AppMode_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_AppMode_requirePort_ShutdownTarget_GetShutdownTarget(P2VAR(EcuM_ShutdownTargetType, AUTOMATIC, RTE_APPL_DATA) shutdownTarget, P2VAR(EcuM_ShutdownModeType, AUTOMATIC, RTE_APPL_DATA) shutdownMode)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetShutdownTarget_Start(shutdownTarget, shutdownMode);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }
  /* @NULL_PTR: NULL_PTR check in case of composite data type or transformerError */
  else if((NULL_PTR == shutdownTarget) || (NULL_PTR == shutdownMode))
  {
    /* @RETURN: Return RTE_E_INVALID_ARGS */
    Ldt_ReturnStatus = RTE_E_INVALID_ARGS;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_GetShutdownTarget_Start();
    Ldt_ReturnStatus = EcuM_GetShutdownTarget(shutdownTarget, shutdownMode);
    Rte_Runnable_EcuM_EcuM_GetShutdownTarget_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetShutdownTarget_Return(shutdownTarget, shutdownMode);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_SWC_AppMode_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_Dcm_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dcm_UploadDownloadServices_ProcessRequestUpload(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, VAR(uint8, AUTOMATIC) DataFormatIdentifier, VAR(uint8, AUTOMATIC) MemoryIdentifier, VAR(uint32, AUTOMATIC) MemoryAddress, VAR(uint32, AUTOMATIC) MemorySize, P2VAR(uint32, AUTOMATIC, RTE_APPL_DATA) BlockLength, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestUpload_Start(OpStatus, DataFormatIdentifier, MemoryIdentifier, MemoryAddress, MemorySize, BlockLength, ErrorCode);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }
  /* @NULL_PTR: NULL_PTR check in case of composite data type or transformerError */
  else if((NULL_PTR == BlockLength) || (NULL_PTR == ErrorCode))
  {
    /* @RETURN: Return RTE_E_INVALID_ARGS */
    Ldt_ReturnStatus = RTE_E_INVALID_ARGS;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestUpload_Start();
    Ldt_ReturnStatus = AppDcm_UploadDownloadServices_ProcessRequestUpload(OpStatus, DataFormatIdentifier, MemoryIdentifier, MemoryAddress, MemorySize, BlockLength, ErrorCode);
    Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestUpload_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestUpload_Return(OpStatus, DataFormatIdentifier, MemoryIdentifier, MemoryAddress, MemorySize, BlockLength, ErrorCode);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_Dcm_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_SWC_AppMode_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_AppMode_clientPort_StateRequest_ReleasePOST_RUN(VAR(EcuM_UserType, AUTOMATIC) user)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleasePOST_RUN_Start(user);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_ReleasePOST_RUN_Start();
    Ldt_ReturnStatus = EcuM_ReleasePOST_RUN(user);
    Rte_Runnable_EcuM_EcuM_ReleasePOST_RUN_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleasePOST_RUN_Return(user);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_SWC_AppMode_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_SWC_WdgMTest_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_WdgMTest_WdgM_GlobalSupervision_GetGlobalStatus(P2VAR(WdgM_GlobalStatusType, AUTOMATIC, RTE_APPL_DATA) Status)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetGlobalStatus_Start(Status);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }
  /* @NULL_PTR: NULL_PTR check in case of composite data type or transformerError */
  else if(NULL_PTR == Status)
  {
    /* @RETURN: Return RTE_E_INVALID_ARGS */
    Ldt_ReturnStatus = RTE_E_INVALID_ARGS;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_WdgM_WdgM_GetGlobalStatus_Start();
    Ldt_ReturnStatus = WdgM_GetGlobalStatus(Status);
    Rte_Runnable_WdgM_WdgM_GetGlobalStatus_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetGlobalStatus_Return(Status);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_SWC_WdgMTest_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_SWC_AppMode_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_AppMode_requirePort_ShutdownTarget_SelectShutdownTarget(VAR(EcuM_ShutdownTargetType, AUTOMATIC) shutdownTarget, VAR(EcuM_ShutdownModeType, AUTOMATIC) shutdownMode)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_SelectShutdownTarget_Start(shutdownTarget, shutdownMode);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_SelectShutdownTarget_Start();
    Ldt_ReturnStatus = EcuM_SelectShutdownTarget(shutdownTarget, shutdownMode);
    Rte_Runnable_EcuM_EcuM_SelectShutdownTarget_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_SelectShutdownTarget_Return(shutdownTarget, shutdownMode);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_SWC_AppMode_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_Dcm_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dcm_SecurityAccess_L1_CompareKey(P2CONST(uint8, AUTOMATIC, RTE_APPL_CONST) Key, VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_Dcm_SecurityAccess_L1_CompareKey_Start(Key, OpStatus, ErrorCode);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }
  /* @NULL_PTR: NULL_PTR check in case of composite data type or transformerError */
  else if((NULL_PTR == Key) || (NULL_PTR == ErrorCode))
  {
    /* @RETURN: Return RTE_E_INVALID_ARGS */
    Ldt_ReturnStatus = RTE_E_INVALID_ARGS;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_SWC_DiagnosticService_AppDcm_CompareKey_L1_Start();
    Ldt_ReturnStatus = AppDcm_CompareKey_L1(Key, OpStatus, ErrorCode);
    Rte_Runnable_SWC_DiagnosticService_AppDcm_CompareKey_L1_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_Dcm_SecurityAccess_L1_CompareKey_Return(Key, OpStatus, ErrorCode);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_Dcm_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_SWC_WdgMTest_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_WdgMTest_WdgM_GlobalSupervision_GetFirstExpiredSEID(P2VAR(WdgM_SupervisedEntityIdType, AUTOMATIC, RTE_APPL_DATA) SEID)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetFirstExpiredSEID_Start(SEID);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }
  /* @NULL_PTR: NULL_PTR check in case of composite data type or transformerError */
  else if(NULL_PTR == SEID)
  {
    /* @RETURN: Return RTE_E_INVALID_ARGS */
    Ldt_ReturnStatus = RTE_E_INVALID_ARGS;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_WdgM_WdgM_GetFirstExpiredSEID_Start();
    Ldt_ReturnStatus = WdgM_GetFirstExpiredSEID(SEID);
    Rte_Runnable_WdgM_WdgM_GetFirstExpiredSEID_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetFirstExpiredSEID_Return(SEID);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_SWC_WdgMTest_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

#define RTE_SWC_AppMode_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(uint8, RTE_CODE) Rte_Mode_SWC_AppMode_modeNotificationPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode)
{
  VAR(uint8, RTE_DATA) Ldt_Data = RTE_MODE_MDG_CanSMBORState_initmode;

  Rte_ModeHook_SWC_AppMode_modeNotificationPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Start(previousMode, nextMode);
  /* @INITIALIZATION: If mode machine instance is not yet initialized */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    Ldt_Data = RTE_TRANSITION_MDG_CanSMBORState;
    *previousMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1.dt_requestedMode;
  }
  /* @INTRANSITION: If mode machine is in transition */
  else if(Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1.bl_isInTransition != RTE_FALSE)
  {
    Ldt_Data = RTE_TRANSITION_MDG_CanSMBORState;
    *previousMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1.dt_requestedMode;
  }
  /* @INDEFINEDMODE: If mode machine is in a defined mode */
  else
  {
    Ldt_Data = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1.dt_currentMode;
    *previousMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1.dt_currentMode;
  }

  Rte_ModeHook_SWC_AppMode_modeNotificationPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Return(previousMode, nextMode);
  /* @RETURN: Return Ldt_Data */
  return Ldt_Data;
}
#define RTE_SWC_AppMode_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
#define RTE_KeyM_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_KeyM_KeyMCryptoKeyNotification_CryptoKeyUpdateCallbackNotification(VAR(KeyM_ResultType, AUTOMATIC) Result, VAR(uint16, AUTOMATIC) ResponseDataLength, VAR(KeyM_CryptoKeyDataType, AUTOMATIC) ResponseData)
{
  Rte_CallHook_KeyM_KeyMCryptoKeyNotification_CryptoKeyUpdateCallbackNotification_Start(Result, ResponseDataLength, ResponseData);

  RTE_UNUSED(Result);

  RTE_UNUSED(ResponseDataLength);

  RTE_UNUSED(ResponseData);
  Rte_CallHook_KeyM_KeyMCryptoKeyNotification_CryptoKeyUpdateCallbackNotification_Return(Result, ResponseDataLength, ResponseData);
  /* Return RTE_E_UNCONNECTED */
  return RTE_E_UNCONNECTED;
}
#define RTE_KeyM_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_Fota_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Fota_Fota_StateRequest_RequestReset(VAR(EcuM_UserType, AUTOMATIC) user)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_Fota_Fota_StateRequest_RequestReset_Start(user);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_RequestReset_Start();
    Ldt_ReturnStatus = EcuM_RequestReset(user);
    Rte_Runnable_EcuM_EcuM_RequestReset_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_Fota_Fota_StateRequest_RequestReset_Return(user);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_Fota_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

#define RTE_BswM_Partition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Justified:Low] "Rte_Read API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "Rte_Read API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Read API must process various error handling which are configured by user, adding unavoidable cyclomatic complexity." */
/* polyspace-begin MISRA-C3:20.7 [Justified:Low] "Some compiler abstraction macros can make error when parentheses are ended." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Read_BswM_Partition_Main_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) Data)
{
  /* Local variable declaration Local variable initialization */
  uint16 Lu16_ReturnStatus = RTE_E_OK;
  /* polyspace-begin MISRA-C3:11.5 [Justified:Low] "Void pointer is followed by AUTOSAR Specification(SWS_RTE_03914) so that casting to another type is necessary." */

  Rte_ReadHook_BswM_Partition_Main_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start(Data);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_UNINIT */
    Lu16_ReturnStatus = RTE_E_UNINIT;
  }
  /* @NULL_PTR: NULL_PTR check in case of composite data type or transformerError */
  else if(NULL_PTR == Data)
  {
    /* @RETURN: Return RTE_E_INVALID_ARGS */
    Lu16_ReturnStatus = RTE_E_INVALID_ARGS;
  }
  else
  {
    /* Start Critical Section */
    SuspendAllInterrupts();

    /* @BufferHandling: Update the user Data from global buffer */
    *Data = Rte_Gu8_BswM_Partition_Main_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1;

    /* End of Critical Section */
    ResumeAllInterrupts();

  }

  Rte_ReadHook_BswM_Partition_Main_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return(Data);
  /* polyspace-end MISRA-C3:11.5 [Justified:Low] "Void pointer is followed by AUTOSAR Specification(SWS_RTE_03914) so that casting to another type is necessary." */
  /* Return the status */
  return (Std_ReturnType)Lu16_ReturnStatus;
}
/* polyspace-end MISRA-C3:20.7 [Justified:Low] "Some compiler abstraction macros can make error when parentheses are ended." */
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Read API must process various error handling which are configured by user, adding unavoidable cyclomatic complexity." */
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "Rte_Read API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Justified:Low] "Rte_Read API is generated according to user configuration by Rte Generator." */
#define RTE_BswM_Partition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_SWC_AppMode_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_AppMode_clientPort_StateRequest_RequestRUN(VAR(EcuM_UserType, AUTOMATIC) user)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestRUN_Start(user);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_RequestRUN_Start();
    Ldt_ReturnStatus = EcuM_RequestRUN(user);
    Rte_Runnable_EcuM_EcuM_RequestRUN_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestRUN_Return(user);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_SWC_AppMode_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

#define RTE_SWC_AppMode_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(uint8, RTE_CODE) Rte_Mode_SWC_AppMode_modeNotificationPort_WakeupEvent_WakeupEvent(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode)
{
  VAR(uint8, RTE_DATA) Ldt_Data = RTE_MODE_MDG_WakeupEvent_INITIAL_MODE;

  Rte_ModeHook_SWC_AppMode_modeNotificationPort_WakeupEvent_WakeupEvent_Start(previousMode, nextMode);
  /* @INITIALIZATION: If mode machine instance is not yet initialized */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    Ldt_Data = RTE_TRANSITION_MDG_WakeupEvent;
    *previousMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent.dt_requestedMode;
  }
  /* @INTRANSITION: If mode machine is in transition */
  else if(Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent.bl_isInTransition != RTE_FALSE)
  {
    Ldt_Data = RTE_TRANSITION_MDG_WakeupEvent;
    *previousMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent.dt_requestedMode;
  }
  /* @INDEFINEDMODE: If mode machine is in a defined mode */
  else
  {
    Ldt_Data = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent.dt_currentMode;
    *previousMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent.dt_currentMode;
  }

  Rte_ModeHook_SWC_AppMode_modeNotificationPort_WakeupEvent_WakeupEvent_Return(previousMode, nextMode);
  /* @RETURN: Return Ldt_Data */
  return Ldt_Data;
}
#define RTE_SWC_AppMode_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_SWC_AppMode_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_AppMode_clientPort_StateRequest_RequestOff(VAR(EcuM_UserType, AUTOMATIC) user)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestOff_Start(user);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_RequestOff_Start();
    Ldt_ReturnStatus = EcuM_RequestOff(user);
    Rte_Runnable_EcuM_EcuM_RequestOff_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestOff_Return(user);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_SWC_AppMode_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_SWC_WdgMTest_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_WdgMTest_SE_Init_CP_AS0_CheckpointReached(void)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_WdgMTest_SE_Init_CP_AS0_CheckpointReached_Start();
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_WdgM_WdgM_CheckpointReached_Start();
    Ldt_ReturnStatus = WdgM_CheckpointReached(RTE_PDA_SWC_WdgMTest_SE_Init_CP_AS0_CheckpointReached_SE_Init, RTE_PDA_SWC_WdgMTest_SE_Init_CP_AS0_CheckpointReached_CP_Init_AS0);
    Rte_Runnable_WdgM_WdgM_CheckpointReached_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_SWC_WdgMTest_SE_Init_CP_AS0_CheckpointReached_Return();
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_SWC_WdgMTest_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_Dcm_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dcm_SecurityAccess_L1_GetSecurityAttemptCounter(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) AttemptCounter)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_Dcm_SecurityAccess_L1_GetSecurityAttemptCounter_Start(OpStatus, AttemptCounter);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }
  /* @NULL_PTR: NULL_PTR check in case of composite data type or transformerError */
  else if(NULL_PTR == AttemptCounter)
  {
    /* @RETURN: Return RTE_E_INVALID_ARGS */
    Ldt_ReturnStatus = RTE_E_INVALID_ARGS;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSecurityAttemptCounter_L1_Start();
    Ldt_ReturnStatus = AppDcm_GetSecurityAttemptCounter_L1(OpStatus, AttemptCounter);
    Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSecurityAttemptCounter_L1_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_Dcm_SecurityAccess_L1_GetSecurityAttemptCounter_Return(OpStatus, AttemptCounter);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_Dcm_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_SWC_AppMode_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_AppMode_clientPort_StateRequest_ReleaseRUN(VAR(EcuM_UserType, AUTOMATIC) user)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleaseRUN_Start(user);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_ReleaseRUN_Start();
    Ldt_ReturnStatus = EcuM_ReleaseRUN(user);
    Rte_Runnable_EcuM_EcuM_ReleaseRUN_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleaseRUN_Return(user);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_SWC_AppMode_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_SWC_AppMode_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_AppMode_clientPort_StateRequest_RequestReset(VAR(EcuM_UserType, AUTOMATIC) user)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestReset_Start(user);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_RequestReset_Start();
    Ldt_ReturnStatus = EcuM_RequestReset(user);
    Rte_Runnable_EcuM_EcuM_RequestReset_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestReset_Return(user);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_SWC_AppMode_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_SWC_AppMode_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_AppMode_clientPort_StateRequest_RequestPOST_RUN(VAR(EcuM_UserType, AUTOMATIC) user)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestPOST_RUN_Start(user);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_RequestPOST_RUN_Start();
    Ldt_ReturnStatus = EcuM_RequestPOST_RUN(user);
    Rte_Runnable_EcuM_EcuM_RequestPOST_RUN_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestPOST_RUN_Return(user);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_SWC_AppMode_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_Dcm_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dcm_UploadDownloadServices_ProcessRequestDownload(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, VAR(uint8, AUTOMATIC) DataFormatIdentifier, VAR(uint8, AUTOMATIC) MemoryIdentifier, VAR(uint32, AUTOMATIC) MemoryAddress, VAR(uint32, AUTOMATIC) MemorySize, P2VAR(uint32, AUTOMATIC, RTE_APPL_DATA) BlockLength, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestDownload_Start(OpStatus, DataFormatIdentifier, MemoryIdentifier, MemoryAddress, MemorySize, BlockLength, ErrorCode);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }
  /* @NULL_PTR: NULL_PTR check in case of composite data type or transformerError */
  else if((NULL_PTR == BlockLength) || (NULL_PTR == ErrorCode))
  {
    /* @RETURN: Return RTE_E_INVALID_ARGS */
    Ldt_ReturnStatus = RTE_E_INVALID_ARGS;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestDownload_Start();
    Ldt_ReturnStatus = AppDcm_UploadDownloadServices_ProcessRequestDownload(OpStatus, DataFormatIdentifier, MemoryIdentifier, MemoryAddress, MemorySize, BlockLength, ErrorCode);
    Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestDownload_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestDownload_Return(OpStatus, DataFormatIdentifier, MemoryIdentifier, MemoryAddress, MemorySize, BlockLength, ErrorCode);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_Dcm_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_SWC_DiagnosticService_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_DiagnosticService_DCM_Services_GetActiveProtocol(P2VAR(Dcm_ProtocolType, AUTOMATIC, RTE_APPL_DATA) ActiveProtocolType, P2VAR(uint16, AUTOMATIC, RTE_APPL_DATA) ConnectionId, P2VAR(uint16, AUTOMATIC, RTE_APPL_DATA) TesterSourceAddress)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetActiveProtocol_Start(ActiveProtocolType, ConnectionId, TesterSourceAddress);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }
  /* @NULL_PTR: NULL_PTR check in case of composite data type or transformerError */
  else if((NULL_PTR == ActiveProtocolType) || (NULL_PTR == ConnectionId) || (NULL_PTR == TesterSourceAddress))
  {
    /* @RETURN: Return RTE_E_INVALID_ARGS */
    Ldt_ReturnStatus = RTE_E_INVALID_ARGS;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_Dcm_Dcm_GetActiveProtocol_Start();
    Ldt_ReturnStatus = Dcm_GetActiveProtocol(ActiveProtocolType, ConnectionId, TesterSourceAddress);
    Rte_Runnable_Dcm_Dcm_GetActiveProtocol_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetActiveProtocol_Return(ActiveProtocolType, ConnectionId, TesterSourceAddress);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_SWC_DiagnosticService_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_SWC_WdgMTest_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_WdgMTest_WdgM_GlobalSupervision_SetMode(VAR(WdgM_ModeType, AUTOMATIC) Mode)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_SetMode_Start(Mode);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_WdgM_WdgM_SetMode_Start();
    Ldt_ReturnStatus = WdgM_SetMode(Mode);
    Rte_Runnable_WdgM_WdgM_SetMode_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_SetMode_Return(Mode);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_SWC_WdgMTest_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_SWC_DiagnosticService_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_DiagnosticService_DCM_Services_ResetToDefaultSession(void)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_DiagnosticService_DCM_Services_ResetToDefaultSession_Start();
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_Dcm_Dcm_ResetToDefaultSession_Start();
    Ldt_ReturnStatus = Dcm_ResetToDefaultSession();
    Rte_Runnable_Dcm_Dcm_ResetToDefaultSession_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_SWC_DiagnosticService_DCM_Services_ResetToDefaultSession_Return();
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_SWC_DiagnosticService_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
#define RTE_SWC_AppMode_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetRequestedComMode(P2VAR(ComM_ModeType, AUTOMATIC, RTE_APPL_DATA) ComMode)
{
  Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetRequestedComMode_Start(ComMode);

  RTE_UNUSED(ComMode);
  Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetRequestedComMode_Return(ComMode);
  /* Return RTE_E_UNCONNECTED */
  return RTE_E_UNCONNECTED;
}
#define RTE_SWC_AppMode_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-end MISRA-C3:5.8 [Justified:Low] "Rte is using 'Data' as common name for input parameter in almost functions." */

/******************************************************************************/
/*                           Generated Task Bodies                            */
/******************************************************************************/
#define OS_START_SEC_CODE_OsTask_ASW_FG1_100ms
#include "Os_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:FXLN [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
TASK(OsTask_ASW_FG1_100ms)
{
  volatile uint8 * Lpu8_RteStartFlag = &Rte_Gu8_InitFlag[RTE_START];
  /* Invocation of VFB Trace Hook functions */
  Rte_Task_Dispatch_Internal(OsTask_ASW_FG1_100ms);
  if(RTE_SET == *Lpu8_RteStartFlag)
  {
    /* polyspace-begin MISRA-C3:14.3 [Justified:Low] "BitVector flag will be changed by another uinon type in another APIs." */
    if(Rte_Gun_BitVector_SWC_AppMode_AppMode_Test.u32_BitVector == 0U)
    {
      Rte_Runnable_SWC_AppMode_AppMode_Test_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_Test();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_Test_Return();
    }
    /* polyspace-end MISRA-C3:14.3 [Justified:Low] "BitVector flag will be changed by another uinon type in another APIs." */
  }

  /* Invocation of VFB Trace Hook functions */
  Rte_Task_Terminate_Internal(OsTask_ASW_FG1_100ms);

  RTE_M_OSTerminateTask();
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:FXLN [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
#define OS_STOP_SEC_CODE_OsTask_ASW_FG1_100ms
#include "Os_MemMap.h"

#define OS_START_SEC_CODE_OsTask_ASW_FG1_10ms
#include "Os_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:FXLN [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
TASK(OsTask_ASW_FG1_10ms)
{
  volatile uint8 * Lpu8_RteStartFlag = &Rte_Gu8_InitFlag[RTE_START];
  /* Invocation of VFB Trace Hook functions */
  Rte_Task_Dispatch_Internal(OsTask_ASW_FG1_10ms);
  if(RTE_SET == *Lpu8_RteStartFlag)
  {
    Rte_Runnable_SWC_WdgMTest_RE_WdgMTest_Start();

    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    RE_WdgMTest();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_SWC_WdgMTest_RE_WdgMTest_Return();
  }
  if(RTE_SET == *Lpu8_RteStartFlag)
  {
    Rte_Runnable_Os_Master_Os_MeasureCPULoad_Start();

    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Os_MeasureCPULoad();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_Os_Master_Os_MeasureCPULoad_Return();
  }

  /* Invocation of VFB Trace Hook functions */
  Rte_Task_Terminate_Internal(OsTask_ASW_FG1_10ms);

  RTE_M_OSTerminateTask();
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:FXLN [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
#define OS_STOP_SEC_CODE_OsTask_ASW_FG1_10ms
#include "Os_MemMap.h"

#define OS_START_SEC_CODE_OsTask_BSW_BG_Crypto_Main
#include "Os_MemMap.h"

/* polyspace-begin CODE-METRIC:LEVEL [Justified:Low] "Ostask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:FXLN [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:VG [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
TASK(OsTask_BSW_BG_Crypto_Main)
{
  EventMaskType Rte_LdtEventMaskValue;
  volatile uint8 * Lpu8_SchMInitFlag = &Rte_Gu8_InitFlag[RTE_SCHM_INIT];

  Rte_LdtEventMaskValue = RTE_CLEAR;
  while(1)
  {
    RTE_M_OSWaitEvent(OsTask_BSW_BG_Crypto_Main, OsEvent_BSW_Crypto_Main );
    RTE_M_OSGetEvent(OsTask_BSW_BG_Crypto_Main, &Rte_LdtEventMaskValue);
    RTE_M_OSClearEvent(Rte_LdtEventMaskValue);

    /* Invocation of VFB Trace Hook functions */
    Rte_Task_Dispatch_Internal(OsTask_BSW_BG_Crypto_Main);

    if(RTE_SET == *Lpu8_SchMInitFlag)
    {
      if((Rte_LdtEventMaskValue & OsEvent_BSW_Crypto_Main) == OsEvent_BSW_Crypto_Main)
      {
        SchM_Schedulable_Crypto_76_HaeModule_HaeCryptoLib_MainFunction_Start();

        Crypto_76_HaeModule_HaeCryptoLib_MainFunction();
        SchM_Schedulable_Crypto_76_HaeModule_HaeCryptoLib_MainFunction_Return();

      }
    }
    if(RTE_SET == *Lpu8_SchMInitFlag)
    {
      if((Rte_LdtEventMaskValue & OsEvent_BSW_Crypto_Main) == OsEvent_BSW_Crypto_Main)
      {
        SchM_Schedulable_Crypto_76_HaeModule_HaeHsm_MainFunction_Start();

        Crypto_76_HaeModule_HaeHsm_MainFunction();
        SchM_Schedulable_Crypto_76_HaeModule_HaeHsm_MainFunction_Return();

      }
    }
    Rte_LdtEventMaskValue = RTE_CLEAR;
    /* Invocation of VFB Trace Hook functions */
    Rte_Task_Terminate_Internal(OsTask_BSW_BG_Crypto_Main);
  }
}
/* polyspace-end CODE-METRIC:VG [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:FXLN [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
#define OS_STOP_SEC_CODE_OsTask_BSW_BG_Crypto_Main
#include "Os_MemMap.h"

#define OS_START_SEC_CODE_OsTask_BSW_BG_Fota_Main
#include "Os_MemMap.h"

/* polyspace-begin CODE-METRIC:LEVEL [Justified:Low] "Ostask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:FXLN [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:VG [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
TASK(OsTask_BSW_BG_Fota_Main)
{
  EventMaskType Rte_LdtEventMaskValue;
  volatile uint8 * Lpu8_SchMInitFlag = &Rte_Gu8_InitFlag[RTE_SCHM_INIT];

  Rte_LdtEventMaskValue = RTE_CLEAR;
  while(1)
  {
    RTE_M_OSWaitEvent(OsTask_BSW_BG_Fota_Main, OsEvent_BSW_Fota_Main );
    RTE_M_OSGetEvent(OsTask_BSW_BG_Fota_Main, &Rte_LdtEventMaskValue);
    RTE_M_OSClearEvent(Rte_LdtEventMaskValue);

    /* Invocation of VFB Trace Hook functions */
    Rte_Task_Dispatch_Internal(OsTask_BSW_BG_Fota_Main);

    if(RTE_SET == *Lpu8_SchMInitFlag)
    {
      if((Rte_LdtEventMaskValue & OsEvent_BSW_Fota_Main) == OsEvent_BSW_Fota_Main)
      {
        SchM_Schedulable_Fota_MainFunction_Start();

        Fota_MainFunction();
        SchM_Schedulable_Fota_MainFunction_Return();

      }
    }
    Rte_LdtEventMaskValue = RTE_CLEAR;
    /* Invocation of VFB Trace Hook functions */
    Rte_Task_Terminate_Internal(OsTask_BSW_BG_Fota_Main);
  }
}
/* polyspace-end CODE-METRIC:VG [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:FXLN [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
#define OS_STOP_SEC_CODE_OsTask_BSW_BG_Fota_Main
#include "Os_MemMap.h"

#define OS_START_SEC_CODE_OsTask_BSW_BG_KeyM_Main
#include "Os_MemMap.h"

/* polyspace-begin CODE-METRIC:LEVEL [Justified:Low] "Ostask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:FXLN [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:VG [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
TASK(OsTask_BSW_BG_KeyM_Main)
{
  EventMaskType Rte_LdtEventMaskValue;
  volatile uint8 * Lpu8_SchMInitFlag = &Rte_Gu8_InitFlag[RTE_SCHM_INIT];

  Rte_LdtEventMaskValue = RTE_CLEAR;
  while(1)
  {
    RTE_M_OSWaitEvent(OsTask_BSW_BG_KeyM_Main, OsEvent_BSW_KeyM_Main );
    RTE_M_OSGetEvent(OsTask_BSW_BG_KeyM_Main, &Rte_LdtEventMaskValue);
    RTE_M_OSClearEvent(Rte_LdtEventMaskValue);

    /* Invocation of VFB Trace Hook functions */
    Rte_Task_Dispatch_Internal(OsTask_BSW_BG_KeyM_Main);

    if(RTE_SET == *Lpu8_SchMInitFlag)
    {
      if((Rte_LdtEventMaskValue & OsEvent_BSW_KeyM_Main) == OsEvent_BSW_KeyM_Main)
      {
        /* polyspace-begin MISRA-C3:14.3 [Justified:Low] "BitVector flag will be changed by another uinon type in another APIs." */
        if(Rte_Gun_BitVector_KeyM_BswSE_KeyM_MainBackgroundFunction.u32_BitVector == 0U)
        {
          SchM_Schedulable_KeyM_MainBackgroundFunction_Start();

          KeyM_MainBackgroundFunction();
          SchM_Schedulable_KeyM_MainBackgroundFunction_Return();

        }
        /* polyspace-end MISRA-C3:14.3 [Justified:Low] "BitVector flag will be changed by another uinon type in another APIs." */
      }
    }
    Rte_LdtEventMaskValue = RTE_CLEAR;
    /* Invocation of VFB Trace Hook functions */
    Rte_Task_Terminate_Internal(OsTask_BSW_BG_KeyM_Main);
  }
}
/* polyspace-end CODE-METRIC:VG [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:FXLN [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
#define OS_STOP_SEC_CODE_OsTask_BSW_BG_KeyM_Main
#include "Os_MemMap.h"

#define OS_START_SEC_CODE_OsTask_BSW_BG_Mem_76_Pfls_Main
#include "Os_MemMap.h"

/* polyspace-begin CODE-METRIC:LEVEL [Justified:Low] "Ostask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:FXLN [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:VG [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
TASK(OsTask_BSW_BG_Mem_76_Pfls_Main)
{
  EventMaskType Rte_LdtEventMaskValue;
  volatile uint8 * Lpu8_SchMInitFlag = &Rte_Gu8_InitFlag[RTE_SCHM_INIT];

  Rte_LdtEventMaskValue = RTE_CLEAR;
  while(1)
  {
    RTE_M_OSWaitEvent(OsTask_BSW_BG_Mem_76_Pfls_Main, OsEvent_BSW_Mem_76_Pfls_Main );
    RTE_M_OSGetEvent(OsTask_BSW_BG_Mem_76_Pfls_Main, &Rte_LdtEventMaskValue);
    RTE_M_OSClearEvent(Rte_LdtEventMaskValue);

    /* Invocation of VFB Trace Hook functions */
    Rte_Task_Dispatch_Internal(OsTask_BSW_BG_Mem_76_Pfls_Main);

    if(RTE_SET == *Lpu8_SchMInitFlag)
    {
      if((Rte_LdtEventMaskValue & OsEvent_BSW_Mem_76_Pfls_Main) == OsEvent_BSW_Mem_76_Pfls_Main)
      {
        SchM_Schedulable_Mem_76_Pfls_MainFunction_Start();

        Mem_76_Pfls_MainFunction();
        SchM_Schedulable_Mem_76_Pfls_MainFunction_Return();

      }
    }
    Rte_LdtEventMaskValue = RTE_CLEAR;
    /* Invocation of VFB Trace Hook functions */
    Rte_Task_Terminate_Internal(OsTask_BSW_BG_Mem_76_Pfls_Main);
  }
}
/* polyspace-end CODE-METRIC:VG [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:FXLN [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
#define OS_STOP_SEC_CODE_OsTask_BSW_BG_Mem_76_Pfls_Main
#include "Os_MemMap.h"

#define OS_START_SEC_CODE_OsTask_BSW_FG1_100ms
#include "Os_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:FXLN [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
TASK(OsTask_BSW_FG1_100ms)
{
  volatile uint8 * Lpu8_SchMInitFlag = &Rte_Gu8_InitFlag[RTE_SCHM_INIT];
  /* Invocation of VFB Trace Hook functions */
  Rte_Task_Dispatch_Internal(OsTask_BSW_FG1_100ms);
  if(RTE_SET == *Lpu8_SchMInitFlag)
  {
    SchM_Schedulable_OsImp_MeasureCPULoad_Start();

    OsImp_MeasureCPULoad();
    SchM_Schedulable_OsImp_MeasureCPULoad_Return();

  }

  /* Invocation of VFB Trace Hook functions */
  Rte_Task_Terminate_Internal(OsTask_BSW_FG1_100ms);

  RTE_M_OSTerminateTask();
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:FXLN [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
#define OS_STOP_SEC_CODE_OsTask_BSW_FG1_100ms
#include "Os_MemMap.h"

#define OS_START_SEC_CODE_OsTask_BSW_FG1_10ms
#include "Os_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:FXLN [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
TASK(OsTask_BSW_FG1_10ms)
{
  volatile uint8 * Lpu8_SchMInitFlag = &Rte_Gu8_InitFlag[RTE_SCHM_INIT];
  /* Invocation of VFB Trace Hook functions */
  Rte_Task_Dispatch_Internal(OsTask_BSW_FG1_10ms);
  if(RTE_SET == *Lpu8_SchMInitFlag)
  {
    SchM_Schedulable_EcuM_MainFunction_Start();

    EcuM_MainFunction();
    SchM_Schedulable_EcuM_MainFunction_Return();

  }
  if(RTE_SET == *Lpu8_SchMInitFlag)
  {
    /* polyspace-begin MISRA-C3:14.3 [Justified:Low] "BitVector flag will be changed by another uinon type in another APIs." */
    if(Rte_Gun_BitVector_Csm_BswSE_Csm_MainFunction.u32_BitVector == 0U)
    {
      SchM_Schedulable_Csm_MainFunction_Start();

      Csm_MainFunction();
      SchM_Schedulable_Csm_MainFunction_Return();

    }
    /* polyspace-end MISRA-C3:14.3 [Justified:Low] "BitVector flag will be changed by another uinon type in another APIs." */
  }
  if(RTE_SET == *Lpu8_SchMInitFlag)
  {
    SchM_Schedulable_BswM_MainFunction_Start();

    BswM_MainFunction();
    SchM_Schedulable_BswM_MainFunction_Return();

  }
  if(RTE_SET == *Lpu8_SchMInitFlag)
  {
    /* polyspace-begin MISRA-C3:14.3 [Justified:Low] "BitVector flag will be changed by another uinon type in another APIs." */
    if(Rte_Gun_BitVector_KeyM_BswSE_KeyM_MainFunction.u32_BitVector == 0U)
    {
      SchM_Schedulable_KeyM_MainFunction_Start();

      KeyM_MainFunction();
      SchM_Schedulable_KeyM_MainFunction_Return();

    }
    /* polyspace-end MISRA-C3:14.3 [Justified:Low] "BitVector flag will be changed by another uinon type in another APIs." */
  }
  if(RTE_SET == *Lpu8_SchMInitFlag)
  {
    /* polyspace-begin MISRA-C3:14.3 [Justified:Low] "BitVector flag will be changed by another uinon type in another APIs." */
    if(Rte_Gun_BitVector_WdgM_BswSE_WdgM_MainFunction.u32_BitVector == 0U)
    {
      SchM_Schedulable_WdgM_MainFunction_Start();

      WdgM_MainFunction();
      SchM_Schedulable_WdgM_MainFunction_Return();

    }
    /* polyspace-end MISRA-C3:14.3 [Justified:Low] "BitVector flag will be changed by another uinon type in another APIs." */
  }

  /* Invocation of VFB Trace Hook functions */
  Rte_Task_Terminate_Internal(OsTask_BSW_FG1_10ms);

  RTE_M_OSTerminateTask();
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:FXLN [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
#define OS_STOP_SEC_CODE_OsTask_BSW_FG1_10ms
#include "Os_MemMap.h"

#define OS_START_SEC_CODE_OsTask_BSW_FG1_5ms_Com
#include "Os_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:FXLN [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
TASK(OsTask_BSW_FG1_5ms_Com)
{
  volatile uint8 * Lpu8_SchMInitFlag = &Rte_Gu8_InitFlag[RTE_SCHM_INIT];
  /* Invocation of VFB Trace Hook functions */
  Rte_Task_Dispatch_Internal(OsTask_BSW_FG1_5ms_Com);
  if(RTE_SET == *Lpu8_SchMInitFlag)
  {
    /* polyspace-begin MISRA-C3:14.3 [Justified:Low] "BitVector flag will be changed by another uinon type in another APIs." */
    if(Rte_Gun_BitVector_ComM_BswSE_ComM_MainFunction_ComMChannel_FD_CAN_1.u32_BitVector == 0U)
    {
      SchM_Schedulable_ComM_MainFunction_ComMChannel_FD_CAN_1_Start();

      ComM_MainFunction_ComMChannel_FD_CAN_1();
      SchM_Schedulable_ComM_MainFunction_ComMChannel_FD_CAN_1_Return();

    }
    /* polyspace-end MISRA-C3:14.3 [Justified:Low] "BitVector flag will be changed by another uinon type in another APIs." */
  }
  if(RTE_SET == *Lpu8_SchMInitFlag)
  {
    SchM_Schedulable_CanTp_MainFunction_Start();

    CanTp_MainFunction();
    SchM_Schedulable_CanTp_MainFunction_Return();

  }
  if(RTE_SET == *Lpu8_SchMInitFlag)
  {
    SchM_Schedulable_CanSM_MainFunction_Start();

    CanSM_MainFunction();
    SchM_Schedulable_CanSM_MainFunction_Return();

  }
  if(RTE_SET == *Lpu8_SchMInitFlag)
  {
    SchM_Schedulable_Dcm_MainFunction_Start();

    Dcm_MainFunction();
    SchM_Schedulable_Dcm_MainFunction_Return();

  }

  /* Invocation of VFB Trace Hook functions */
  Rte_Task_Terminate_Internal(OsTask_BSW_FG1_5ms_Com);

  RTE_M_OSTerminateTask();
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:FXLN [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
#define OS_STOP_SEC_CODE_OsTask_BSW_FG1_5ms_Com
#include "Os_MemMap.h"

#define OS_START_SEC_CODE_OsTask_BSW_FG3_ComMModeRequest
#include "Os_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:FXLN [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
TASK(OsTask_BSW_FG3_ComMModeRequest)
{
  volatile uint8 * Lpu8_RteStartFlag = &Rte_Gu8_InitFlag[RTE_START];
  /* Invocation of VFB Trace Hook functions */
  Rte_Task_Dispatch_Internal(OsTask_BSW_FG3_ComMModeRequest);
  if(RTE_SET == *Lpu8_RteStartFlag)
  {
    if(Rte_SWC_AppMode_Gdt_EventFlagType.RTE_DRE_BswM_Immediate_SwcModeRequest_ComMMode_FD_CAN_1_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_54e83aba74aff75a != Rte_BswM_Partition_Main_Gdt_EventFlagType.RTE_DRE_BswM_Immediate_SwcModeRequest_ComMMode_FD_CAN_1_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_54e83aba74aff75a)
    {
      Rte_BswM_Partition_Main_Gdt_EventFlagType.RTE_DRE_BswM_Immediate_SwcModeRequest_ComMMode_FD_CAN_1_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_54e83aba74aff75a = Rte_SWC_AppMode_Gdt_EventFlagType.RTE_DRE_BswM_Immediate_SwcModeRequest_ComMMode_FD_CAN_1_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_54e83aba74aff75a;

      Rte_Runnable_BswM_Partition_Main_BswM_Immediate_ComMMode_FD_CAN_1_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      BswM_Immediate_ComMMode_FD_CAN_1();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_BswM_Partition_Main_BswM_Immediate_ComMMode_FD_CAN_1_Return();
    }

  }

  /* Invocation of VFB Trace Hook functions */
  Rte_Task_Terminate_Internal(OsTask_BSW_FG3_ComMModeRequest);

  RTE_M_OSTerminateTask();
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:FXLN [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Justified:Low] "OsTask API is generated according to user configuration by Rte Generator." */
#define OS_STOP_SEC_CODE_OsTask_BSW_FG3_ComMModeRequest
#include "Os_MemMap.h"

