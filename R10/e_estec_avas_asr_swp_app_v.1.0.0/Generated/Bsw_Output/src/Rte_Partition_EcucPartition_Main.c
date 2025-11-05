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
**  File Name : Rte_Partition_EcucPartition_Main.c                            **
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
/*                              File Inclusions                               */
/******************************************************************************/
#define RTE_ALLOW_CROSS_HEADER_INCLUSION
#include "Com.h"
#include "ComXf.h"
#include "E2EXf.h"
#include "Rte_BswM_Partition_Main.h"
#include "Rte_ComM.h"
#include "Rte_Csm.h"
#include "Rte_DET.h"
#include "Rte_DataLog.h"
#include "Rte_Dcm.h"
#include "Rte_Dem.h"
#include "Rte_EcuM.h"
#include "Rte_FiM.h"
#include "Rte_Fota.h"
#include "Rte_IoHwAb.h"
#include "Rte_KeyM.h"
#include "Rte_Nml.h"
#include "Rte_NvM.h"
#include "Rte_Os_Master.h"
#include "Rte_SWC_AppMode.h"
#include "Rte_SWC_DiagnosticMonitor.h"
#include "Rte_SWC_DiagnosticService.h"
#include "Rte_SWC_E2EXf.h"
#include "Rte_SWC_WdgMTest.h"
#include "Rte_WdgM.h"
#include "SchM_Adc.h"
#include "SchM_BswM.h"
#include "SchM_Can.h"
#include "SchM_CanCM.h"
#include "SchM_CanIf.h"
#include "SchM_CanNm.h"
#include "SchM_CanSM.h"
#include "SchM_CanTp.h"
#include "SchM_CanTrcv.h"
#include "SchM_Com.h"
#include "SchM_ComM.h"
#include "SchM_Crypto_76_HaeModule.h"
#include "SchM_Csm.h"
#include "SchM_DataLog.h"
#include "SchM_Dcm.h"
#include "SchM_Dem.h"
#include "SchM_Det.h"
#include "SchM_Dio.h"
#include "SchM_EcuM.h"
#include "SchM_Fee.h"
#include "SchM_FiM.h"
#include "SchM_Fls.h"
#include "SchM_Fota.h"
#include "SchM_Gpt.h"
#include "SchM_Icu.h"
#include "SchM_IoHwAb.h"
#include "SchM_IpduM.h"
#include "SchM_KeyM.h"
#include "SchM_Mcu.h"
#include "SchM_Mem_76_Pfls.h"
#include "SchM_Nm.h"
#include "SchM_NvM.h"
#include "SchM_OsImp.h"
#include "SchM_PduR.h"
#include "SchM_Port.h"
#include "SchM_Pwm.h"
#include "SchM_Spi.h"
#include "SchM_WdgM.h"
#include "SchM_Wdg_66_IA.h"
#include "Rte_Hook.h"
#include "Rte_Main.h"
#include "Rte_Cbk.h"
#include "Rte_Internal.h"
#include "Rte_User.h"
#include "Rte_Static.h"
#include "Ioc.h"

/******************************************************************************/
/*                          Initialization of Macros                          */
/******************************************************************************/
#define RTE_START_SET_SR_FLAGS_DEFAULTPARTITION

/******************************************************************************/
/*                         RTE Global Variables START                         */
/******************************************************************************/
/* polyspace-begin MISRA-C3:8.9 [Justified:Low] "Variable usage depends on user configuation" */
#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_32
#include "Rte_MemMap.h"
VAR(uint32, RTE_DATA) Rte_Gu32_TotalBufferLength_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms= RTE_BUFFER_SIZE_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_32
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_ActiveMode_Type_Dcm_DcmApplicationUpdated, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_Dcm_DcmApplicationUpdated = {RTE_MODE_DcmApplicationUpdated_APP_NOT_UPDATED, RTE_MODE_DcmApplicationUpdated_APP_NOT_UPDATED, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_ActiveMode_Type_Dcm_DcmApplicationUpdated, RTE_DATA) Rte_Gst_ActiveMode_Dcm_DcmApplicationUpdated= {RTE_MODE_DcmApplicationUpdated_APP_NOT_UPDATED, RTE_MODE_DcmApplicationUpdated_APP_NOT_UPDATED, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_8
#include "Rte_MemMap.h"
VAR(uint8, RTE_DATA) Rte_Gau8_XfrmBuffer_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms[RTE_BUFFER_SIZE_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms];
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_8
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_ComM_BswSE_ComM_MainFunction_ComMChannel_FD_CAN_1_DisablingFlagType, RTE_DATA) Rte_Gun_BitVector_ComM_BswSE_ComM_MainFunction_ComMChannel_FD_CAN_1;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_ActiveMode_Type_Dcm_DcmSecurityAccess, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_Dcm_DcmSecurityAccess = {RTE_MODE_DcmSecurityAccess_DCM_SEC_LEV_LOCKED, RTE_MODE_DcmSecurityAccess_DCM_SEC_LEV_LOCKED, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_ActiveMode_Type_Dcm_DcmSecurityAccess, RTE_DATA) Rte_Gst_ActiveMode_Dcm_DcmSecurityAccess= {RTE_MODE_DcmSecurityAccess_DCM_SEC_LEV_LOCKED, RTE_MODE_DcmSecurityAccess_DCM_SEC_LEV_LOCKED, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_8
#include "Rte_MemMap.h"
VAR(uint8, RTE_DATA) Rte_Gdt_MSQ_c5d478a01163f838[RTE_MAXQSIZE_c5d478a01163f838];
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_8
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_32
#include "Rte_MemMap.h"
VAR(uint32, RTE_DATA) Rte_Gdt_WriteCntr_c5d478a01163f838;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_32
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_IoHwAb_BswSE_IoHwAb_IOM_10ms_DisablingFlagType, RTE_DATA) Rte_Gun_BitVector_IoHwAb_BswSE_IoHwAb_IOM_10ms;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32 = {RTE_MODE_MDG_PduGroup_STOP, RTE_MODE_MDG_PduGroup_STOP, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32, RTE_DATA) Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32= {RTE_MODE_MDG_PduGroup_STOP, RTE_MODE_MDG_PduGroup_STOP, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_MSFlagType, RTE_DATA) Rte_Gst_MSFlags_Tx_WdgM_globalMode_currentMode;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_MSFlagType, RTE_DATA) Rte_Gst_MSFlags_Rx_WdgM_globalMode_currentMode;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1 = {RTE_MODE_MDG_ComMMode_NO_COM, RTE_MODE_MDG_ComMMode_NO_COM, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1, RTE_DATA) Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1= {RTE_MODE_MDG_ComMMode_NO_COM, RTE_MODE_MDG_ComMMode_NO_COM, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface = {RTE_MODE_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION, RTE_MODE_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface, RTE_DATA) Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface= {RTE_MODE_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION, RTE_MODE_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_8
#include "Rte_MemMap.h"
VAR(uint8, RTE_DATA) Rte_Gu8_BswM_Partition_Main_modeRequestPort_ComMMode_PNC32_ComMMode_PNC32= Rte_InitValue_BswM_Partition_Main_modeRequestPort_ComMMode_PNC32_ComMMode_PNC32;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_8
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_32
#include "Rte_MemMap.h"
VAR(uint32, RTE_DATA) Rte_Gdt_ReadCntr_c5d478a01163f838;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_32
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_KeyM_BswSE_KeyM_MainFunction_DisablingFlagType, RTE_DATA) Rte_Gun_BitVector_KeyM_BswSE_KeyM_MainFunction;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_8
#include "Rte_MemMap.h"
VAR(uint8, RTE_DATA) Rte_Gau8_E2EXfBuffer_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms[RTE_BUFFER_SIZE_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms];
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_8
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1 = {RTE_MODE_MDG_CanSMBORState_initmode, RTE_MODE_MDG_CanSMBORState_initmode, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1, RTE_DATA) Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1= {RTE_MODE_MDG_CanSMBORState_initmode, RTE_MODE_MDG_CanSMBORState_initmode, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_8
#include "Rte_MemMap.h"
VAR(uint8, RTE_DATA) Rte_Gu8_PartitionRunning_EcucPartition_Main;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_8
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(MsgGr_E2E_FD_CAN_1_VESS_01_1000ms, RTE_CONST) Rte_Kdt_Initializer_Gst_ValidValue_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms = Rte_InitValue_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms;
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(MsgGr_E2E_FD_CAN_1_VESS_01_1000ms, RTE_DATA) Rte_Gst_ValidValue_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms= Rte_InitValue_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_DataLog_BswSE_DataLog_MainFunction_DisablingFlagType, RTE_DATA) Rte_Gun_BitVector_DataLog_BswSE_DataLog_MainFunction;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_KeyM_BswSE_KeyM_MainBackgroundFunction_DisablingFlagType, RTE_DATA) Rte_Gun_BitVector_KeyM_BswSE_KeyM_MainBackgroundFunction;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_ActiveMode_Type_Dcm_DcmDiagnosticSessionControl, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_Dcm_DcmDiagnosticSessionControl = {RTE_MODE_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION, RTE_MODE_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_ActiveMode_Type_Dcm_DcmDiagnosticSessionControl, RTE_DATA) Rte_Gst_ActiveMode_Dcm_DcmDiagnosticSessionControl= {RTE_MODE_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION, RTE_MODE_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_16
#include "Rte_MemMap.h"
VAR(uint16, RTE_DATA) Rte_Gu16_TaskCounterValue_OsTask_ASW_FG1_10ms;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_16
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_InitState_InitState, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_InitState_InitState = {RTE_MODE_MDG_InitState_START, RTE_MODE_MDG_InitState_START, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_InitState_InitState, RTE_DATA) Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_InitState_InitState= {RTE_MODE_MDG_InitState_START, RTE_MODE_MDG_InitState_START, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_CanCM_BswSE_CanCM_MainFunction_DisablingFlagType, RTE_DATA) Rte_Gun_BitVector_CanCM_BswSE_CanCM_MainFunction;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_BOOLEAN
#include "Rte_MemMap.h"
volatile VAR(boolean, RTE_DATA) Rte_ModeManagerErrorBehavior_EcucPartition_Main;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_BOOLEAN
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_ActiveMode_Type_EcuM_currentMode_currentMode, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_EcuM_currentMode_currentMode = {RTE_MODE_EcuMode_ECUM_STATE_STARTUP_ONE, RTE_MODE_EcuMode_ECUM_STATE_STARTUP_ONE, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_ActiveMode_Type_EcuM_currentMode_currentMode, RTE_DATA) Rte_Gst_ActiveMode_EcuM_currentMode_currentMode= {RTE_MODE_EcuMode_ECUM_STATE_STARTUP_ONE, RTE_MODE_EcuMode_ECUM_STATE_STARTUP_ONE, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32 = {RTE_MODE_MDG_ComMMode_PNC_PNC_NO_COMMUNICATION, RTE_MODE_MDG_ComMMode_PNC_PNC_NO_COMMUNICATION, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32, RTE_DATA) Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32= {RTE_MODE_MDG_ComMMode_PNC_PNC_NO_COMMUNICATION, RTE_MODE_MDG_ComMMode_PNC_PNC_NO_COMMUNICATION, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_ActiveMode_Type_Dcm_DcmControlDTCSetting, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_Dcm_DcmControlDTCSetting = {RTE_MODE_DcmControlDTCSetting_DCM_ENABLEDTCSETTING, RTE_MODE_DcmControlDTCSetting_DCM_ENABLEDTCSETTING, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_ActiveMode_Type_Dcm_DcmControlDTCSetting, RTE_DATA) Rte_Gst_ActiveMode_Dcm_DcmControlDTCSetting= {RTE_MODE_DcmControlDTCSetting_DCM_ENABLEDTCSETTING, RTE_MODE_DcmControlDTCSetting_DCM_ENABLEDTCSETTING, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_SWC_AppMode_AppMode_Test_DisablingFlagType, RTE_DATA) Rte_Gun_BitVector_SWC_AppMode_AppMode_Test;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_ActiveMode_Type_BswM_modeSwitchPort_CurrentMode, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode = {RTE_MODE_EcuMode_ECUM_STATE_STARTUP_ONE, RTE_MODE_EcuMode_ECUM_STATE_STARTUP_ONE, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_ActiveMode_Type_BswM_modeSwitchPort_CurrentMode, RTE_DATA) Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode= {RTE_MODE_EcuMode_ECUM_STATE_STARTUP_ONE, RTE_MODE_EcuMode_ECUM_STATE_STARTUP_ONE, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_ActiveMode_Type_WdgM_mode_SE_Init_currentMode, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_WdgM_mode_SE_Init_currentMode = {RTE_MODE_WdgM_Mode_SUPERVISION_OK, RTE_MODE_WdgM_Mode_SUPERVISION_OK, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_ActiveMode_Type_WdgM_mode_SE_Init_currentMode, RTE_DATA) Rte_Gst_ActiveMode_WdgM_mode_SE_Init_currentMode= {RTE_MODE_WdgM_Mode_SUPERVISION_OK, RTE_MODE_WdgM_Mode_SUPERVISION_OK, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32 = {RTE_MODE_MDG_PduGroup_STOP, RTE_MODE_MDG_PduGroup_STOP, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32, RTE_DATA) Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32= {RTE_MODE_MDG_PduGroup_STOP, RTE_MODE_MDG_PduGroup_STOP, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_ActiveMode_Type_WdgM_globalMode_currentMode, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_WdgM_globalMode_currentMode = {RTE_MODE_WdgM_Mode_SUPERVISION_OK, RTE_MODE_WdgM_Mode_SUPERVISION_OK, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_ActiveMode_Type_WdgM_globalMode_currentMode, RTE_DATA) Rte_Gst_ActiveMode_WdgM_globalMode_currentMode= {RTE_MODE_WdgM_Mode_SUPERVISION_OK, RTE_MODE_WdgM_Mode_SUPERVISION_OK, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_WdgM_BswSE_WdgM_MainFunction_DisablingFlagType, RTE_DATA) Rte_Gun_BitVector_WdgM_BswSE_WdgM_MainFunction;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_ActiveMode_Type_Dcm_DcmEcuReset, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_Dcm_DcmEcuReset = {RTE_MODE_DcmEcuReset_DCM_NONE, RTE_MODE_DcmEcuReset_DCM_NONE, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_ActiveMode_Type_Dcm_DcmEcuReset, RTE_DATA) Rte_Gst_ActiveMode_Dcm_DcmEcuReset= {RTE_MODE_DcmEcuReset_DCM_NONE, RTE_MODE_DcmEcuReset_DCM_NONE, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_Csm_BswSE_Csm_MainFunction_DisablingFlagType, RTE_DATA) Rte_Gun_BitVector_Csm_BswSE_Csm_MainFunction;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent = {RTE_MODE_MDG_WakeupEvent_INITIAL_MODE, RTE_MODE_MDG_WakeupEvent_INITIAL_MODE, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_ActiveMode_Type_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent, RTE_DATA) Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent= {RTE_MODE_MDG_WakeupEvent_INITIAL_MODE, RTE_MODE_MDG_WakeupEvent_INITIAL_MODE, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_ActiveMode_Type_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1, RTE_CONST) Rte_Kdt_Initializer_Gst_ActiveMode_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1 = {RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_TX_NORM_NM, RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_TX_NORM_NM, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_ActiveMode_Type_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1, RTE_DATA) Rte_Gst_ActiveMode_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1= {RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_TX_NORM_NM, RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_TX_NORM_NM, 0, RTE_FALSE};
#define RTE_EcucPartition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_SWC_AppMode_EventFlagType, RTE_DATA) Rte_SWC_AppMode_Gdt_EventFlagType;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
VAR(Rte_BswM_Partition_Main_EventFlagType, RTE_DATA) Rte_BswM_Partition_Main_Gdt_EventFlagType;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

/* polyspace-end MISRA-C3:8.9 [Justified:Low] "Variable usage depends on user configuation" */
/******************************************************************************/
/*                         RTE Global Variables STOP                          */
/******************************************************************************/

/******************************************************************************/
/*                                RTE Instance                                */
/******************************************************************************/
#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_BswM_Partition_Main, RTE_CONST) Rte_Inst_BswM_Partition_Main = { 0 };
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_ComM, RTE_CONST) Rte_Inst_ComM = { 0 };
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_Csm, RTE_CONST) Rte_Inst_Csm = { 0 };
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_DET, RTE_CONST) Rte_Inst_DET = { 0 };
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_DataLog, RTE_CONST) Rte_Inst_DataLog = { 0 };
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_Dcm, RTE_CONST) Rte_Inst_Dcm = { 0 };
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_Dem, RTE_CONST) Rte_Inst_Dem = { 0 };
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_EcuM, RTE_CONST) Rte_Inst_EcuM = { 0 };
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_FiM, RTE_CONST) Rte_Inst_FiM = { 0 };
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_Fota, RTE_CONST) Rte_Inst_Fota = { 0 };
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_IoHwAb, RTE_CONST) Rte_Inst_IoHwAb = { 0 };
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_KeyM, RTE_CONST) Rte_Inst_KeyM = { 0 };
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_Nml, RTE_CONST) Rte_Inst_Nml = { 0 };
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_NvM, RTE_CONST) Rte_Inst_NvM = { 0 };
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_Os_Master, RTE_CONST) Rte_Inst_Os_Master = { 0 };
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_SWC_AppMode, RTE_CONST) Rte_Inst_SWC_AppMode = { 0 };
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_SWC_DiagnosticMonitor, RTE_CONST) Rte_Inst_SWC_DiagnosticMonitor = { 0 };
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_SWC_DiagnosticService, RTE_CONST) Rte_Inst_SWC_DiagnosticService = { 0 };
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_SWC_E2EXf, RTE_CONST) Rte_Inst_SWC_E2EXf = { 0 };
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_SWC_WdgMTest, RTE_CONST) Rte_Inst_SWC_WdgMTest = { 0 };
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
CONST(Rte_CDS_WdgM, RTE_CONST) Rte_Inst_WdgM = { 0 };
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

/* polyspace-begin MISRA-C3:5.8 [Justified:Low] "Rte is using 'Data' as common name for input parameter in almost functions." */
/******************************************************************************/
/*                      Generated RTE Internal Functions                      */
/******************************************************************************/
/* polyspace-begin MISRA-C3:5.2 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
static FUNC(void, RTE_CODE) Rte_MgrToggleModeDisabling_EcuM_currentMode_currentMode_ECUM_STATE_STARTUP_ONE(CONST(boolean, RTE_APPL_CONST) Data)
{
  Rte_Gun_BitVector_SWC_AppMode_AppMode_Test.bl_B.EcuM_currentMode_EcuMode_ECUM_STATE_STARTUP_ONE = Data;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.2 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.2 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
static FUNC(void, RTE_CODE) Rte_MgrToggleModeDisabling_EcuM_currentMode_currentMode_ECUM_STATE_STARTUP_THREE(CONST(boolean, RTE_APPL_CONST) Data)
{
  Rte_Gun_BitVector_SWC_AppMode_AppMode_Test.bl_B.EcuM_currentMode_EcuMode_ECUM_STATE_STARTUP_THREE = Data;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.2 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

/* polyspace-begin MISRA-C3:5.2 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
static FUNC(void, RTE_CODE) Rte_MgrToggleModeDisabling_EcuM_currentMode_currentMode_ECUM_STATE_STARTUP_TWO(CONST(boolean, RTE_APPL_CONST) Data)
{
  Rte_Gun_BitVector_SWC_AppMode_AppMode_Test.bl_B.EcuM_currentMode_EcuMode_ECUM_STATE_STARTUP_TWO = Data;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:5.2 [Justified:Low] "Many Rte factors (variables, functions) have same prefix-name." */

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "Rte_ModeMachineInitialization API invokes multiple RunnableEntities using mode machine of user configured number." */
FUNC(void, RTE_CODE) Rte_ModeMachineInitialization_EcucPartition_Main(void)
{
  Rte_MgrToggleModeDisabling_EcuM_currentMode_currentMode_ECUM_STATE_STARTUP_ONE(1);

  /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_FD_CAN_1_Start();

  /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  AppMode_ComMModeSwitched_FD_CAN_1();
  /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_FD_CAN_1_Return();
  /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_PNC32_Start();

  /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  AppMode_ComMModeSwitched_PNC32();
  /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_PNC32_Return();
  /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Start();

  /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  AppMode_EcuModeSwitched();
  /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Return();
  /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  Rte_Runnable_SWC_AppMode_AppMode_PduGroupSwitched_FD_CAN_1_PNC32_Rx_Start();

  /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  AppMode_PduGroupSwitched_FD_CAN_1_PNC32_Rx();
  /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  Rte_Runnable_SWC_AppMode_AppMode_PduGroupSwitched_FD_CAN_1_PNC32_Rx_Return();
  /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  Rte_Runnable_SWC_AppMode_AppMode_PduGroupSwitched_FD_CAN_1_PNC32_Tx_Start();

  /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  AppMode_PduGroupSwitched_FD_CAN_1_PNC32_Tx();
  /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  Rte_Runnable_SWC_AppMode_AppMode_PduGroupSwitched_FD_CAN_1_PNC32_Tx_Return();
  /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  Rte_Runnable_SWC_DiagnosticService_AppDcm_DiagnosticSessionControlNotification_Start();

  /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  AppDcm_DiagnosticSessionControlNotification();
  /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  Rte_Runnable_SWC_DiagnosticService_AppDcm_DiagnosticSessionControlNotification_Return();
  /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  Rte_Runnable_SWC_WdgMTest_RE_WdgMTestGlobalMode_Start();

  /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  RE_WdgMTestGlobalMode();
  /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  Rte_Runnable_SWC_WdgMTest_RE_WdgMTestGlobalMode_Return();
  /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
}
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "Rte_ModeMachineInitialization API invokes multiple RunnableEntities using mode machine of user configured number." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "RteModeManagerErrorReactions API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLING [Not a defect:Low] "RteModeManagerErrorReactions API is generated according to user configuration by Rte Generator." */
FUNC(void, RTE_CODE) RteModeManagerErrorReactions_EcucPartition_Main(void)
{
  RTE_MISRA_NOOP();
}
/* polyspace-end CODE-METRIC:CALLING [Not a defect:Low] "RteModeManagerErrorReactions API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "RteModeManagerErrorReactions API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
static FUNC(void, RTE_CODE) SchM_MgrToggleModeDisabling_DataLog_EM_R_ECUM_STATE_STARTUP_ONE(CONST(boolean, RTE_APPL_CONST) Data)
{
  Rte_Gun_BitVector_DataLog_BswSE_DataLog_MainFunction.bl_B.EcuMode_ECUM_STATE_STARTUP_ONE = Data;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
static FUNC(void, RTE_CODE) SchM_MgrToggleModeDisabling_DataLog_EM_R_ECUM_STATE_STARTUP_THREE(CONST(boolean, RTE_APPL_CONST) Data)
{
  Rte_Gun_BitVector_DataLog_BswSE_DataLog_MainFunction.bl_B.EcuMode_ECUM_STATE_STARTUP_THREE = Data;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
static FUNC(void, RTE_CODE) SchM_MgrToggleModeDisabling_DataLog_EM_R_ECUM_STATE_STARTUP_TWO(CONST(boolean, RTE_APPL_CONST) Data)
{
  Rte_Gun_BitVector_DataLog_BswSE_DataLog_MainFunction.bl_B.EcuMode_ECUM_STATE_STARTUP_TWO = Data;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
static FUNC(void, RTE_CODE) SchM_MgrToggleModeDisabling_modeNotificationPort_ComMEcuShutdown_ECUM_STATE_PREP_SHUTDOWN(CONST(boolean, RTE_APPL_CONST) Data)
{
  Rte_Gun_BitVector_ComM_BswSE_ComM_MainFunction_ComMChannel_FD_CAN_1.bl_B.EcuMode_ECUM_STATE_PREP_SHUTDOWN = Data;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
static FUNC(void, RTE_CODE) SchM_MgrToggleModeDisabling_modeNotificationPort_CsmEcuShutdown_ECUM_STATE_SHUTDOWN(CONST(boolean, RTE_APPL_CONST) Data)
{
  Rte_Gun_BitVector_Csm_BswSE_Csm_MainFunction.bl_B.EcuMode_ECUM_STATE_SHUTDOWN = Data;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
static FUNC(void, RTE_CODE) SchM_MgrToggleModeDisabling_modeNotificationPort_EcuMode_ECUM_STATE_SHUTDOWN(CONST(boolean, RTE_APPL_CONST) Data)
{
  Rte_Gun_BitVector_WdgM_BswSE_WdgM_MainFunction.bl_B.EcuMode_ECUM_STATE_SHUTDOWN = Data;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
static FUNC(void, RTE_CODE) SchM_MgrToggleModeDisabling_modeNotificationPort_KeyMEcuShutdown_ECUM_STATE_SHUTDOWN(CONST(boolean, RTE_APPL_CONST) Data)
{
  Rte_Gun_BitVector_KeyM_BswSE_KeyM_MainBackgroundFunction.bl_B.EcuMode_ECUM_STATE_SHUTDOWN = Data;
  Rte_Gun_BitVector_KeyM_BswSE_KeyM_MainFunction.bl_B.EcuMode_ECUM_STATE_SHUTDOWN = Data;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(void, RTE_CODE) SchM_ModeMachineInitialization_EcucPartition_Main(void)
{

  SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Start();

  BswM_Immediate_DcmCommunicationControl_FD_CAN_1();
  SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Return();

  SchM_Schedulable_BswM_Immediate_DcmControlDTCSetting_Start();

  BswM_Immediate_DcmControlDTCSetting();
  SchM_Schedulable_BswM_Immediate_DcmControlDTCSetting_Return();

  SchM_Schedulable_BswM_Immediate_DcmDiagnosticSessionControl_Start();

  BswM_Immediate_DcmDiagnosticSessionControl();
  SchM_Schedulable_BswM_Immediate_DcmDiagnosticSessionControl_Return();

  SchM_Schedulable_BswM_Immediate_DcmEcuReset_Start();

  BswM_Immediate_DcmEcuReset();
  SchM_Schedulable_BswM_Immediate_DcmEcuReset_Return();

}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/******************************************************************************/
/*                        Generated RTE and SchM APIs                         */
/******************************************************************************/

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(EcuM_StateType, RTE_CODE) SchM_Mode_CanCM_CanCM_EM_R(void)
{
  VAR(EcuM_StateType, RTE_DATA) Ldt_Data;

  SchM_ModeHook_CanCM_CanCM_EM_R_Start();
  /* @UNCONNECTED:Return INITIAL Mode*/

  Ldt_Data = RTE_MODE_EcuMode_ECUM_STATE_STARTUP_ONE;
  SchM_ModeHook_CanCM_CanCM_EM_R_Return();
  /* @RETURN: Return Ldt_Data */
  return Ldt_Data;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
    case RTE_MODE_DcmEcuReset_DCM_HARD:
    {
      SchM_Schedulable_BswM_Immediate_DcmEcuReset_Start();

      BswM_Immediate_DcmEcuReset();
      SchM_Schedulable_BswM_Immediate_DcmEcuReset_Return();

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

      SchM_Schedulable_BswM_Immediate_DcmEcuReset_Start();

      BswM_Immediate_DcmEcuReset();
      SchM_Schedulable_BswM_Immediate_DcmEcuReset_Return();

      break;
    }
    case RTE_MODE_DcmEcuReset_DCM_JUMPTOSYSSUPPLIERBOOTLOADER:
    {
      SchM_Schedulable_BswM_Immediate_DcmEcuReset_Start();

      BswM_Immediate_DcmEcuReset();
      SchM_Schedulable_BswM_Immediate_DcmEcuReset_Return();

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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "SchM_ModeMachine API checks and invokes all ONENTRY, ONTRANSITION, ONEXIT module entities according to user configuration." */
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
      case RTE_MODE_EcuMode_ECUM_STATE_PREP_SHUTDOWN:
      {

        SchM_MgrToggleModeDisabling_modeNotificationPort_ComMEcuShutdown_ECUM_STATE_PREP_SHUTDOWN(1);
        break;
      }

      case RTE_MODE_EcuMode_ECUM_STATE_SHUTDOWN:
      {

        SchM_MgrToggleModeDisabling_modeNotificationPort_CsmEcuShutdown_ECUM_STATE_SHUTDOWN(1);

        SchM_MgrToggleModeDisabling_modeNotificationPort_EcuMode_ECUM_STATE_SHUTDOWN(1);

        SchM_MgrToggleModeDisabling_modeNotificationPort_KeyMEcuShutdown_ECUM_STATE_SHUTDOWN(1);
        break;
      }

      case RTE_MODE_EcuMode_ECUM_STATE_STARTUP_ONE:
      {

        SchM_MgrToggleModeDisabling_DataLog_EM_R_ECUM_STATE_STARTUP_ONE(1);
        break;
      }

      case RTE_MODE_EcuMode_ECUM_STATE_STARTUP_THREE:
      {

        SchM_MgrToggleModeDisabling_DataLog_EM_R_ECUM_STATE_STARTUP_THREE(1);
        break;
      }

      case RTE_MODE_EcuMode_ECUM_STATE_STARTUP_TWO:
      {

        SchM_MgrToggleModeDisabling_DataLog_EM_R_ECUM_STATE_STARTUP_TWO(1);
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
      case RTE_MODE_EcuMode_ECUM_STATE_PREP_SHUTDOWN:
      {

        SchM_MgrToggleModeDisabling_modeNotificationPort_ComMEcuShutdown_ECUM_STATE_PREP_SHUTDOWN(0);
        break;
      }

      case RTE_MODE_EcuMode_ECUM_STATE_SHUTDOWN:
      {

        SchM_MgrToggleModeDisabling_modeNotificationPort_CsmEcuShutdown_ECUM_STATE_SHUTDOWN(0);

        SchM_MgrToggleModeDisabling_modeNotificationPort_EcuMode_ECUM_STATE_SHUTDOWN(0);

        SchM_MgrToggleModeDisabling_modeNotificationPort_KeyMEcuShutdown_ECUM_STATE_SHUTDOWN(0);
        break;
      }

      case RTE_MODE_EcuMode_ECUM_STATE_STARTUP_ONE:
      {

        SchM_MgrToggleModeDisabling_DataLog_EM_R_ECUM_STATE_STARTUP_ONE(0);
        break;
      }

      case RTE_MODE_EcuMode_ECUM_STATE_STARTUP_THREE:
      {

        SchM_MgrToggleModeDisabling_DataLog_EM_R_ECUM_STATE_STARTUP_THREE(0);
        break;
      }

      case RTE_MODE_EcuMode_ECUM_STATE_STARTUP_TWO:
      {

        SchM_MgrToggleModeDisabling_DataLog_EM_R_ECUM_STATE_STARTUP_TWO(0);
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
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "SchM_ModeMachine API checks and invokes all ONENTRY, ONTRANSITION, ONEXIT module entities according to user configuration." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(EcuM_StateType, RTE_CODE) SchM_Mode_IoHwAb_IoHwAb_EM_R(void)
{
  VAR(EcuM_StateType, RTE_DATA) Ldt_Data;

  SchM_ModeHook_IoHwAb_IoHwAb_EM_R_Start();
  /* @UNCONNECTED:Return INITIAL Mode*/

  Ldt_Data = RTE_MODE_EcuMode_ECUM_STATE_STARTUP_ONE;
  SchM_ModeHook_IoHwAb_IoHwAb_EM_R_Return();
  /* @RETURN: Return Ldt_Data */
  return Ldt_Data;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
    case RTE_MODE_DcmControlDTCSetting_DCM_DISABLEDTCSETTING:
    {
      SchM_Schedulable_BswM_Immediate_DcmControlDTCSetting_Start();

      BswM_Immediate_DcmControlDTCSetting();
      SchM_Schedulable_BswM_Immediate_DcmControlDTCSetting_Return();

      SchM_Schedulable_BswM_Immediate_DcmControlDTCSetting_Start();

      BswM_Immediate_DcmControlDTCSetting();
      SchM_Schedulable_BswM_Immediate_DcmControlDTCSetting_Return();

      break;
    }
    case RTE_MODE_DcmControlDTCSetting_DCM_ENABLEDTCSETTING:
    {
      SchM_Schedulable_BswM_Immediate_DcmControlDTCSetting_Start();

      BswM_Immediate_DcmControlDTCSetting();
      SchM_Schedulable_BswM_Immediate_DcmControlDTCSetting_Return();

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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_ModeMachine API must process various paths according to number of modes which is configured by user." */
static FUNC(Std_ReturnType, RTE_CODE) Rte_ModeMachine_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with RTE_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)RTE_E_OK;

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy Data into global buffer */
  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32.dt_requestedMode = Data;

  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32.bl_isInTransition = RTE_TRUE;

  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @ONENTRY: Invoke all ONENTRY Runnable Entitites */
  switch(Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32.dt_requestedMode)
  {
    case RTE_MODE_MDG_PduGroup_STOP:
    {
      Rte_Runnable_SWC_AppMode_AppMode_PduGroupSwitched_FD_CAN_1_PNC32_Tx_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_PduGroupSwitched_FD_CAN_1_PNC32_Tx();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_PduGroupSwitched_FD_CAN_1_PNC32_Tx_Return();
      break;
    }
    case RTE_MODE_MDG_PduGroup_START:
    {
      Rte_Runnable_SWC_AppMode_AppMode_PduGroupSwitched_FD_CAN_1_PNC32_Tx_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_PduGroupSwitched_FD_CAN_1_PNC32_Tx();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_PduGroupSwitched_FD_CAN_1_PNC32_Tx_Return();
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
  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32.dt_currentMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32.dt_requestedMode;

  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32.bl_isInTransition = RTE_FALSE;

  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @RETURN: Return the status */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_ModeMachine API must process various paths according to number of modes which is configured by user." */
/* polyspace-end CODE-METRIC:PATH [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "Rte_Switch API is generated according to user configuration by Rte Generator." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Switch_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with RTE_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)RTE_E_OK;

  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32_Start(Data);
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
      case RTE_MODE_MDG_PduGroup_STOP:
      case RTE_MODE_MDG_PduGroup_START:
      {
        /* @INVOKE: Rte_ModeMachine_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32 */
        Lu16_ReturnStatus = Rte_ModeMachine_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32(Data);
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

  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32_Return(Data);
  /* @RETURN: Return Lu16_ReturnStatus */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "Rte_Switch API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_ModeMachine API must process various paths according to number of modes which is configured by user." */
static FUNC(Std_ReturnType, RTE_CODE) Rte_ModeMachine_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with RTE_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)RTE_E_OK;

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy Data into global buffer */
  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32.dt_requestedMode = Data;

  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32.bl_isInTransition = RTE_TRUE;

  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @ONENTRY: Invoke all ONENTRY Runnable Entitites */
  switch(Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32.dt_requestedMode)
  {
    case RTE_MODE_MDG_ComMMode_PNC_PNC_REQUESTED:
    {
      Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_PNC32_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_ComMModeSwitched_PNC32();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_PNC32_Return();
      break;
    }
    case RTE_MODE_MDG_ComMMode_PNC_PNC_PREPARE_SLEEP:
    {
      Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_PNC32_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_ComMModeSwitched_PNC32();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_PNC32_Return();
      break;
    }
    case RTE_MODE_MDG_ComMMode_PNC_PNC_NO_COMMUNICATION:
    {
      Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_PNC32_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_ComMModeSwitched_PNC32();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_PNC32_Return();
      break;
    }
    case RTE_MODE_MDG_ComMMode_PNC_PNC_FULL_COMMUNICATION:
    {
      Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_PNC32_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_ComMModeSwitched_PNC32();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_PNC32_Return();
      break;
    }
    case RTE_MODE_MDG_ComMMode_PNC_PNC_READY_SLEEP:
    {
      Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_PNC32_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_ComMModeSwitched_PNC32();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_PNC32_Return();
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
  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32.dt_currentMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32.dt_requestedMode;

  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32.bl_isInTransition = RTE_FALSE;

  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @RETURN: Return the status */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_ModeMachine API must process various paths according to number of modes which is configured by user." */
/* polyspace-end CODE-METRIC:PATH [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "Rte_Switch API is generated according to user configuration by Rte Generator." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Switch_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with RTE_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)RTE_E_OK;

  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32_Start(Data);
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
      case RTE_MODE_MDG_ComMMode_PNC_PNC_REQUESTED:
      case RTE_MODE_MDG_ComMMode_PNC_PNC_READY_SLEEP:
      case RTE_MODE_MDG_ComMMode_PNC_PNC_PREPARE_SLEEP:
      case RTE_MODE_MDG_ComMMode_PNC_PNC_NO_COMMUNICATION:
      case RTE_MODE_MDG_ComMMode_PNC_PNC_FULL_COMMUNICATION:
      {
        /* @INVOKE: Rte_ModeMachine_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32 */
        Lu16_ReturnStatus = Rte_ModeMachine_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32(Data);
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

  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32_Return(Data);
  /* @RETURN: Return Lu16_ReturnStatus */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "Rte_Switch API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Switch_BswM_Partition_Main_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1(CONST(uint8, RTE_APPL_CONST) Data)
{
  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1_Start(Data);
  RTE_UNUSED(Data);

  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1_Return(Data);
  /* @RETURN: Return RTE_E_OK */
  return RTE_E_OK;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_ModeMachine API must process various paths according to number of modes which is configured by user." */
static FUNC(Std_ReturnType, RTE_CODE) Rte_ModeMachine_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with RTE_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)RTE_E_OK;

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy Data into global buffer */
  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32.dt_requestedMode = Data;

  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32.bl_isInTransition = RTE_TRUE;

  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @ONENTRY: Invoke all ONENTRY Runnable Entitites */
  switch(Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32.dt_requestedMode)
  {
    case RTE_MODE_MDG_PduGroup_START:
    {
      Rte_Runnable_SWC_AppMode_AppMode_PduGroupSwitched_FD_CAN_1_PNC32_Rx_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_PduGroupSwitched_FD_CAN_1_PNC32_Rx();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_PduGroupSwitched_FD_CAN_1_PNC32_Rx_Return();
      break;
    }
    case RTE_MODE_MDG_PduGroup_STOP:
    {
      Rte_Runnable_SWC_AppMode_AppMode_PduGroupSwitched_FD_CAN_1_PNC32_Rx_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_PduGroupSwitched_FD_CAN_1_PNC32_Rx();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_PduGroupSwitched_FD_CAN_1_PNC32_Rx_Return();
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
  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32.dt_currentMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32.dt_requestedMode;

  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32.bl_isInTransition = RTE_FALSE;

  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @RETURN: Return the status */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_ModeMachine API must process various paths according to number of modes which is configured by user." */
/* polyspace-end CODE-METRIC:PATH [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "Rte_Switch API is generated according to user configuration by Rte Generator." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Switch_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with RTE_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)RTE_E_OK;

  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32_Start(Data);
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
      case RTE_MODE_MDG_PduGroup_STOP:
      case RTE_MODE_MDG_PduGroup_START:
      {
        /* @INVOKE: Rte_ModeMachine_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32 */
        Lu16_ReturnStatus = Rte_ModeMachine_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32(Data);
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

  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32_Return(Data);
  /* @RETURN: Return Lu16_ReturnStatus */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "Rte_Switch API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Switch_BswM_Partition_Main_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface(CONST(uint8, RTE_APPL_CONST) Data)
{
  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface_Start(Data);
  RTE_UNUSED(Data);

  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface_Return(Data);
  /* @RETURN: Return RTE_E_OK */
  return RTE_E_OK;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
    case RTE_MODE_MDG_ComMMode_NO_COM:
    {
      Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_FD_CAN_1_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_ComMModeSwitched_FD_CAN_1();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_FD_CAN_1_Return();
      break;
    }
    case RTE_MODE_MDG_ComMMode_SILENT_COM:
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Switch_BswM_Partition_Main_modeSwitchPort_Dcm_ControlDTCSettingModeSwitchInterface_Dcm_ControlDTCSettingModeSwitchInterface(CONST(uint8, RTE_APPL_CONST) Data)
{
  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_ControlDTCSettingModeSwitchInterface_Dcm_ControlDTCSettingModeSwitchInterface_Start(Data);
  RTE_UNUSED(Data);

  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_ControlDTCSettingModeSwitchInterface_Dcm_ControlDTCSettingModeSwitchInterface_Return(Data);
  /* @RETURN: Return RTE_E_OK */
  return RTE_E_OK;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "Rte_Write API is generated according to user configuration by Rte Generator." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Write_SWC_AppMode_modeRequestPort_ComMMode_PNC32_ComMMode_PNC32(CONST(uint8, RTE_APPL_CONST) Data)
{
  uint16 Lu16_ReturnStatus = RTE_E_OK;

  /* polyspace-begin MISRA-C3:11.5 [Justified:Low] "Void pointer is followed by AUTOSAR Specification(SWS_RTE_03914) so that casting to another type is necessary." */
  Rte_WriteHook_SWC_AppMode_modeRequestPort_ComMMode_PNC32_ComMMode_PNC32_Start(Data);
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
    Rte_Gu8_BswM_Partition_Main_modeRequestPort_ComMMode_PNC32_ComMMode_PNC32 = Data;
    /* @DRE: Set the data received event flag */
    Rte_SWC_AppMode_Gdt_EventFlagType.RTE_DRE_BswM_Immediate_SwcModeRequest_ComMMode_PNC32_modeRequestPort_ComMMode_PNC32_ComMMode_PNC32_ef635963178df050 = (RTE_SET)^(Rte_BswM_Partition_Main_Gdt_EventFlagType.RTE_DRE_BswM_Immediate_SwcModeRequest_ComMMode_PNC32_modeRequestPort_ComMMode_PNC32_ComMMode_PNC32_ef635963178df050);

    /* End of Critical Section */
    ResumeAllInterrupts();

    /* @ActivateTask: Activate task */
    RTEAPI_M_OSActivateTask(OsTask_BSW_FG3_ComMModeRequest, Lu16_ReturnStatus, RTE_WRITE_SERVICEID);

  }

  Rte_WriteHook_SWC_AppMode_modeRequestPort_ComMMode_PNC32_ComMMode_PNC32_Return(Data);
  /* polyspace-end MISRA-C3:11.5 [Justified:Low] "Void pointer is followed by AUTOSAR Specification(SWS_RTE_03914) so that casting to another type is necessary." */
  /* Return Lu16_ReturnStatus */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "Rte_Write API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Switch_BswM_Partition_Main_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1(CONST(uint8, RTE_APPL_CONST) Data)
{
  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Start(Data);
  RTE_UNUSED(Data);

  Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Return(Data);
  /* @RETURN: Return RTE_E_OK */
  return RTE_E_OK;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_ModeMachine API must process various paths according to number of modes which is configured by user." */
static FUNC(Std_ReturnType, RTE_CODE) Rte_ModeMachine_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent(CONST(uint8, RTE_APPL_CONST) Data)
{
  /* @DECLARATION: Declare variable to return status Initialize Lu16_ReturnStatus with RTE_E_OK */
  uint16 Lu16_ReturnStatus = (uint16)RTE_E_OK;

  /* Start Critical Section */
  SuspendAllInterrupts();

  /* @DATA BUFFER HANDLING: Copy Data into global buffer */
  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent.dt_requestedMode = Data;

  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent.bl_isInTransition = RTE_TRUE;

  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @ONENTRY: Invoke all ONENTRY Runnable Entitites */
  switch(Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent.dt_requestedMode)
  {
    case RTE_MODE_MDG_WakeupEvent_FD_CAN_1_RX_POLL:
    {
      Rte_Runnable_SWC_AppMode_AppMode_WakeupEventValidated_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_WakeupEventValidated();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_WakeupEventValidated_Return();
      break;
    }
    case RTE_MODE_MDG_WakeupEvent_FD_CAN_1_RX:
    {
      Rte_Runnable_SWC_AppMode_AppMode_WakeupEventValidated_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_WakeupEventValidated();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_WakeupEventValidated_Return();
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
  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent.dt_currentMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent.dt_requestedMode;

  Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent.bl_isInTransition = RTE_FALSE;

  /* End of Critical Section */
  ResumeAllInterrupts();

  /* @RETURN: Return the status */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_ModeMachine API must process various paths according to number of modes which is configured by user." */
/* polyspace-end CODE-METRIC:PATH [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "Rte_ModeMachine API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "Rte_Switch API is generated according to user configuration by Rte Generator." */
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
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "Rte_Switch API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Justified:Low] "Rte_Write API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "Rte_Write API is generated according to user configuration by Rte Generator." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Write_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms(P2CONST(MsgGr_E2E_FD_CAN_1_VESS_01_1000ms, AUTOMATIC, RTE_APPL_CONST) Data)
{
  uint16 Lu16_ReturnStatus = (uint16)RTE_E_OK;

  Rte_WriteHook_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_Start(Data);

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

    /* @Data Buffer Handling: Copy Data into global buffer */
    Rte_MemCpy((void*)&Rte_Gst_ValidValue_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms, (const void*)Data, (uint32) sizeof(MsgGr_E2E_FD_CAN_1_VESS_01_1000ms));
    /* End of Critical Section */
    ResumeAllInterrupts();
    /* Invoke Rte_TxDataTransformation_<c>_<o> to do serializarion and data send */
    Lu16_ReturnStatus = (uint16)Rte_TxDataTransformation_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms(&Rte_Gst_ValidValue_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms);
  }

  Rte_WriteHook_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_Return(Data);
  /* Return Lu16_ReturnStatus */
  return (Std_ReturnType) Lu16_ReturnStatus;
}
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "Rte_Write API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Justified:Low] "Rte_Write API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_TxDataTransformation_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms(P2CONST(MsgGr_E2E_FD_CAN_1_VESS_01_1000ms, AUTOMATIC, RTE_APPL_CONST) Data)
{

  uint16 Lu16_ReturnStatus = RTE_E_OK;
  uint8 Lu8_XfrmRetStatus = E_OK;
  uint8 Lu8_E2EXfRetValue = E_OK;

  /* polyspace-begin MISRA-C3:11.5 [Justified:Low] "Casting to Void pointer to avoid compiler warning and not impact behavior of API." */
  /* polyspace-begin CERT-C:EXP36-C [Justified:Low] "Casting to Void pointer to avoid compiler warning and not impact behavior of API." */
  /* polyspace-begin MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  /* polyspace-begin CWE:704 [Justified:Low] "Intentional type conversion" */
  Lu8_XfrmRetStatus = ComXf_Com_ComISignalGroup_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms(&Rte_Gau8_XfrmBuffer_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms[0],
                        &Rte_Gu32_TotalBufferLength_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms, Data);
  /* polyspace-end CWE:704 [Justified:Low] "Intentional type conversion" */
  /* polyspace-end MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  /* polyspace-end CERT-C:EXP36-C [Justified:Low] "Casting to Void pointer to avoid compiler warning and not impact behavior of API." */
  /* polyspace-end MISRA-C3:11.5 [Justified:Low] "Casting to Void pointer to avoid compiler warning and not impact behavior of API." */

  if(E_OK == Lu8_XfrmRetStatus)
  {
    Lu8_E2EXfRetValue = E2EXf_Com_ComISignalGroup_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms(&Rte_Gau8_E2EXfBuffer_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms[0], &Rte_Gu32_TotalBufferLength_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms,
                            (const uint8*)&Rte_Gau8_XfrmBuffer_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms[0], Rte_Gu32_TotalBufferLength_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms);

    if((uint8)RTE_SOFT_MAXIMUM_ERROR_VAL >= Lu8_E2EXfRetValue)
    {
      Rte_ComHook_ComISignalGroup_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_SigTx(Rte_Gau8_E2EXfBuffer_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms);

      Lu16_ReturnStatus = (uint16) Com_SendSignalGroupArray(ComConf_ComSignalGroup_ComISignalGroup_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms, Rte_Gau8_E2EXfBuffer_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms);

      if(((uint16)COM_SERVICE_NOT_AVAILABLE) == Lu16_ReturnStatus)
      {
        Lu16_ReturnStatus = RTE_E_COM_STOPPED;
      }
      else if(((uint16)COM_BUSY) == Lu16_ReturnStatus)
      {
        Lu16_ReturnStatus = RTE_E_COM_BUSY;
      }
      else
      {
        RTE_MISRA_NOOP();
      }
    }
    else
    {
      Lu16_ReturnStatus = RTE_E_HARD_TRANSFORMER_ERROR;
    }
  }
  else
  {

    Lu16_ReturnStatus = RTE_E_HARD_TRANSFORMER_ERROR;

  }

  return ((Std_ReturnType)Lu16_ReturnStatus);
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Switch_ComM_UM_ComMUser_PNC32_currentMode(CONST(ComM_ModeType, RTE_APPL_CONST) Data)
{
  Rte_SwitchHook_ComM_UM_ComMUser_PNC32_currentMode_Start(Data);
  RTE_UNUSED(Data);

  Rte_SwitchHook_ComM_UM_ComMUser_PNC32_currentMode_Return(Data);
  /* @RETURN: Return RTE_E_OK */
  return RTE_E_OK;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
    case RTE_MODE_EcuMode_ECUM_STATE_STARTUP_ONE:
    {
      Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_EcuModeSwitched();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Return();
      break;
    }
    case RTE_MODE_EcuMode_ECUM_STATE_STARTUP_THREE:
    {
      Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_EcuModeSwitched();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Return();
      break;
    }
    case RTE_MODE_EcuMode_ECUM_STATE_STARTUP_TWO:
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
    uint32 Lu32_PreviousActiveRunnable = Rte_Gau32_ActiveRunnable_OsApplication_Main[RTE_OSTASKID_OsTask_ASW_FG1_100ms];
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, RTE_RUNNABLE_ID_EcuM_RequestSleep);
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_RequestSleep_Start();
    Ldt_ReturnStatus = EcuM_RequestSleep(user, sleepCondition);
    Rte_Runnable_EcuM_EcuM_RequestSleep_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, Lu32_PreviousActiveRunnable);
  }

  Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestSleep_Return(user, sleepCondition);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_NvM_PNJF_NvMBlock_NmlLog_JobFinished(VAR(NvM_BlockRequestType, AUTOMATIC) BlockRequest, VAR(NvM_RequestResultType, AUTOMATIC) JobResult)
{
  Rte_CallHook_NvM_PNJF_NvMBlock_NmlLog_JobFinished_Start(BlockRequest, JobResult);

  RTE_UNUSED(BlockRequest);

  RTE_UNUSED(JobResult);
  Rte_CallHook_NvM_PNJF_NvMBlock_NmlLog_JobFinished_Return(BlockRequest, JobResult);
  /* Return RTE_E_UNCONNECTED */
  return RTE_E_UNCONNECTED;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_DiagnosticMonitor_EnableCond_EnableCondtion_0_SetEnableCondition(VAR(boolean, AUTOMATIC) ConditionFulfilled)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_DiagnosticMonitor_EnableCond_EnableCondtion_0_SetEnableCondition_Start(ConditionFulfilled);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }

  else
  {
    uint32 Lu32_PreviousActiveRunnable = Rte_Gau32_ActiveRunnable_OsApplication_Main[RTE_OSTASKID_OsTask_ASW_FG1_10ms];
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_10ms, RTE_RUNNABLE_ID_Dem_SetEnableCondition);
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_Dem_Dem_SetEnableCondition_Start();
    Ldt_ReturnStatus = Dem_SetEnableCondition(RTE_PDA_SWC_DiagnosticMonitor_EnableCond_EnableCondtion_0_SetEnableCondition_1, ConditionFulfilled);
    Rte_Runnable_Dem_Dem_SetEnableCondition_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_10ms, Lu32_PreviousActiveRunnable);
  }

  Rte_CallHook_SWC_DiagnosticMonitor_EnableCond_EnableCondtion_0_SetEnableCondition_Return(ConditionFulfilled);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dem_GeneralCBStatusEvt_GeneralCallbackEventUdsStatusChanged(VAR(Dem_EventIdType, AUTOMATIC) EventId, VAR(Dem_UdsStatusByteType, AUTOMATIC) EventStatusByteOld, VAR(Dem_UdsStatusByteType, AUTOMATIC) EventStatusByteNew)
{
  Rte_CallHook_Dem_GeneralCBStatusEvt_GeneralCallbackEventUdsStatusChanged_Start(EventId, EventStatusByteOld, EventStatusByteNew);

  RTE_UNUSED(EventId);

  RTE_UNUSED(EventStatusByteOld);

  RTE_UNUSED(EventStatusByteNew);
  Rte_CallHook_Dem_GeneralCBStatusEvt_GeneralCallbackEventUdsStatusChanged_Return(EventId, EventStatusByteOld, EventStatusByteNew);
  /* Return RTE_E_UNCONNECTED */
  return RTE_E_UNCONNECTED;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
    Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Indication_Start();
    Ldt_ReturnStatus = ServiceRequestSupplierNotification_Indication(SID, RequestData, DataSize, ReqType, ConnectionId, ErrorCode, ProtocolType, TesterSourceAddress);
    Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Indication_Return();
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
    Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Confirmation_Start();
    Ldt_ReturnStatus = ServiceRequestSupplierNotification_Confirmation(SID, ReqType, ConnectionId, ConfirmationStatus, ProtocolType, TesterSourceAddress);
    Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Confirmation_Return();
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dem_CBEventUdsStatusChanged_CANSM_E_MODE_CHANGE_FD_CAN_1_DemCallbackEventUdsStatusChanged0_CallbackEventUdsStatusChanged(VAR(Dem_UdsStatusByteType, AUTOMATIC) EventStatusByteOld, VAR(Dem_UdsStatusByteType, AUTOMATIC) EventStatusByteNew)
{
  Rte_CallHook_Dem_CBEventUdsStatusChanged_CANSM_E_MODE_CHANGE_FD_CAN_1_DemCallbackEventUdsStatusChanged0_CallbackEventUdsStatusChanged_Start(EventStatusByteOld, EventStatusByteNew);

  RTE_UNUSED(EventStatusByteOld);

  RTE_UNUSED(EventStatusByteNew);
  Rte_CallHook_Dem_CBEventUdsStatusChanged_CANSM_E_MODE_CHANGE_FD_CAN_1_DemCallbackEventUdsStatusChanged0_CallbackEventUdsStatusChanged_Return(EventStatusByteOld, EventStatusByteNew);
  /* Return RTE_E_UNCONNECTED */
  return RTE_E_UNCONNECTED;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
    uint32 Lu32_PreviousActiveRunnable = Rte_Gau32_ActiveRunnable_OsApplication_Main[RTE_OSTASKID_OsTask_ASW_FG1_100ms];
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, RTE_RUNNABLE_ID_EcuM_GetCurrentTime);
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_GetCurrentTime_Start();
    Ldt_ReturnStatus = EcuM_GetCurrentTime(time);
    Rte_Runnable_EcuM_EcuM_GetCurrentTime_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, Lu32_PreviousActiveRunnable);
  }

  Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetCurrentTime_Return(time);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
    uint32 Lu32_PreviousActiveRunnable = Rte_Gau32_ActiveRunnable_OsApplication_Main[RTE_OSTASKID_OsTask_ASW_FG1_100ms];
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, RTE_RUNNABLE_ID_EcuM_SelectBootTarget);
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_SelectBootTarget_Start();
    Ldt_ReturnStatus = EcuM_SelectBootTarget(target);
    Rte_Runnable_EcuM_EcuM_SelectBootTarget_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, Lu32_PreviousActiveRunnable);
  }

  Rte_CallHook_SWC_AppMode_requirePort_BootTarget_SelectBootTarget_Return(target);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dcm_ServiceRequestManufacturerNotification_DcmDsdServiceRequestManufacturerNotification0_Confirmation(VAR(uint8, AUTOMATIC) SID, VAR(uint8, AUTOMATIC) ReqType, VAR(uint16, AUTOMATIC) ConnectionId, VAR(Dcm_ConfirmationStatusType, AUTOMATIC) ConfirmationStatus, VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, VAR(uint16, AUTOMATIC) TesterSourceAddress)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_Dcm_ServiceRequestManufacturerNotification_DcmDsdServiceRequestManufacturerNotification0_Confirmation_Start(SID, ReqType, ConnectionId, ConfirmationStatus, ProtocolType, TesterSourceAddress);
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

  Rte_CallHook_Dcm_ServiceRequestManufacturerNotification_DcmDsdServiceRequestManufacturerNotification0_Confirmation_Return(SID, ReqType, ConnectionId, ConfirmationStatus, ProtocolType, TesterSourceAddress);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
    uint32 Lu32_PreviousActiveRunnable = Rte_Gau32_ActiveRunnable_OsApplication_Main[RTE_OSTASKID_OsTask_ASW_FG1_100ms];
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, RTE_RUNNABLE_ID_EcuM_GetBootTarget);
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_GetBootTarget_Start();
    Ldt_ReturnStatus = EcuM_GetBootTarget(target);
    Rte_Runnable_EcuM_EcuM_GetBootTarget_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, Lu32_PreviousActiveRunnable);
  }

  Rte_CallHook_SWC_AppMode_requirePort_BootTarget_GetBootTarget_Return(target);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dem_DataServices_DE_0005_ReadData(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) Data, VAR(Dem_MonitorDataType, AUTOMATIC) monitorData0)
{
  Rte_CallHook_Dem_DataServices_DE_0005_ReadData_Start(Data, monitorData0);

  RTE_UNUSED(Data);

  RTE_UNUSED(monitorData0);
  Rte_CallHook_Dem_DataServices_DE_0005_ReadData_Return(Data, monitorData0);
  /* Return RTE_E_UNCONNECTED */
  return RTE_E_UNCONNECTED;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dcm_ServiceRequestManufacturerNotification_DcmDsdServiceRequestManufacturerNotification0_Indication(VAR(uint8, AUTOMATIC) SID, P2CONST(uint8, AUTOMATIC, RTE_APPL_CONST) RequestData, VAR(uint16, AUTOMATIC) DataSize, VAR(uint8, AUTOMATIC) ReqType, VAR(uint16, AUTOMATIC) ConnectionId, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode, VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, VAR(uint16, AUTOMATIC) TesterSourceAddress)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_Dcm_ServiceRequestManufacturerNotification_DcmDsdServiceRequestManufacturerNotification0_Indication_Start(SID, RequestData, DataSize, ReqType, ConnectionId, ErrorCode, ProtocolType, TesterSourceAddress);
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

  Rte_CallHook_Dcm_ServiceRequestManufacturerNotification_DcmDsdServiceRequestManufacturerNotification0_Indication_Return(SID, RequestData, DataSize, ReqType, ConnectionId, ErrorCode, ProtocolType, TesterSourceAddress);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_DiagnosticMonitor_FiM01_ControlFunctionAvailable_SetFunctionAvailable(VAR(boolean, AUTOMATIC) Availability)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_DiagnosticMonitor_FiM01_ControlFunctionAvailable_SetFunctionAvailable_Start(Availability);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }

  else
  {
    uint32 Lu32_PreviousActiveRunnable = Rte_Gau32_ActiveRunnable_OsApplication_Main[RTE_OSTASKID_OsTask_ASW_FG1_10ms];
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_10ms, RTE_RUNNABLE_ID_FiM_SetFunctionAvailable);
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_FiM_FiM_SetFunctionAvailable_Start();
    Ldt_ReturnStatus = FiM_SetFunctionAvailable(RTE_PDA_SWC_DiagnosticMonitor_FiM01_ControlFunctionAvailable_SetFunctionAvailable_1, Availability);
    Rte_Runnable_FiM_FiM_SetFunctionAvailable_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_10ms, Lu32_PreviousActiveRunnable);
  }

  Rte_CallHook_SWC_DiagnosticMonitor_FiM01_ControlFunctionAvailable_SetFunctionAvailable_Return(Availability);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(uint8, RTE_CODE) Rte_Mode_SWC_AppMode_modeNotificationPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode)
{
  VAR(uint8, RTE_DATA) Ldt_Data = RTE_MODE_MDG_PduGroup_STOP;

  Rte_ModeHook_SWC_AppMode_modeNotificationPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32_Start(previousMode, nextMode);
  /* @INITIALIZATION: If mode machine instance is not yet initialized */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    Ldt_Data = RTE_TRANSITION_MDG_PduGroup;
    *previousMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32.dt_requestedMode;
  }
  /* @INTRANSITION: If mode machine is in transition */
  else if(Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32.bl_isInTransition != RTE_FALSE)
  {
    Ldt_Data = RTE_TRANSITION_MDG_PduGroup;
    *previousMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32.dt_requestedMode;
  }
  /* @INDEFINEDMODE: If mode machine is in a defined mode */
  else
  {
    Ldt_Data = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32.dt_currentMode;
    *previousMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32.dt_currentMode;
  }

  Rte_ModeHook_SWC_AppMode_modeNotificationPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32_Return(previousMode, nextMode);
  /* @RETURN: Return Ldt_Data */
  return Ldt_Data;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dem_DataServices_DE_0003_ReadData(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) Data, VAR(Dem_MonitorDataType, AUTOMATIC) monitorData0)
{
  Rte_CallHook_Dem_DataServices_DE_0003_ReadData_Start(Data, monitorData0);

  RTE_UNUSED(Data);

  RTE_UNUSED(monitorData0);
  Rte_CallHook_Dem_DataServices_DE_0003_ReadData_Return(Data, monitorData0);
  /* Return RTE_E_UNCONNECTED */
  return RTE_E_UNCONNECTED;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_DiagnosticService_NvMService_DcmSecurityAttemptCounter_L1_ReadBlock(VAR(VoidPtr, AUTOMATIC) DstPtr)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_DiagnosticService_NvMService_DcmSecurityAttemptCounter_L1_ReadBlock_Start(DstPtr);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_NvM_NvM_ReadBlock_Start();
    Ldt_ReturnStatus = NvM_ReadBlock(RTE_PDA_SWC_DiagnosticService_NvMService_DcmSecurityAttemptCounter_L1_ReadBlock_Block17, DstPtr);
    Rte_Runnable_NvM_NvM_ReadBlock_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_SWC_DiagnosticService_NvMService_DcmSecurityAttemptCounter_L1_ReadBlock_Return(DstPtr);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
    uint32 Lu32_PreviousActiveRunnable = Rte_Gau32_ActiveRunnable_OsApplication_Main[RTE_OSTASKID_OsTask_ASW_FG1_100ms];
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, RTE_RUNNABLE_ID_EcuM_GetLastShutdownTarget);
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_GetLastShutdownTarget_Start();
    Ldt_ReturnStatus = EcuM_GetLastShutdownTarget(shutdownTarget, shutdownMode);
    Rte_Runnable_EcuM_EcuM_GetLastShutdownTarget_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, Lu32_PreviousActiveRunnable);
  }

  Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetLastShutdownTarget_Return(shutdownTarget, shutdownMode);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_DiagnosticMonitor_StorageCond_DemStorageCondition0_SetStorageCondition(VAR(boolean, AUTOMATIC) ConditionFulfilled)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_DiagnosticMonitor_StorageCond_DemStorageCondition0_SetStorageCondition_Start(ConditionFulfilled);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }

  else
  {
    uint32 Lu32_PreviousActiveRunnable = Rte_Gau32_ActiveRunnable_OsApplication_Main[RTE_OSTASKID_OsTask_ASW_FG1_10ms];
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_10ms, RTE_RUNNABLE_ID_Dem_SetStorageCondition);
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_Dem_Dem_SetStorageCondition_Start();
    Ldt_ReturnStatus = Dem_SetStorageCondition(RTE_PDA_SWC_DiagnosticMonitor_StorageCond_DemStorageCondition0_SetStorageCondition_1, ConditionFulfilled);
    Rte_Runnable_Dem_Dem_SetStorageCondition_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_10ms, Lu32_PreviousActiveRunnable);
  }

  Rte_CallHook_SWC_DiagnosticMonitor_StorageCond_DemStorageCondition0_SetStorageCondition_Return(ConditionFulfilled);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
    uint32 Lu32_PreviousActiveRunnable = Rte_Gau32_ActiveRunnable_OsApplication_Main[RTE_OSTASKID_OsTask_ASW_FG1_100ms];
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, RTE_RUNNABLE_ID_EcuM_GetWakeupTime);
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_GetWakeupTime_Start();
    Ldt_ReturnStatus = EcuM_GetWakeupTime(time);
    Rte_Runnable_EcuM_EcuM_GetWakeupTime_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, Lu32_PreviousActiveRunnable);
  }

  Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetWakeupTime_Return(time);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_DiagnosticService_HaeHsmRandomGenerate_L1_CsmRandomGenerateConfig_RandomGenerate(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) resultBuffer, P2VAR(uint32, AUTOMATIC, RTE_APPL_DATA) resultLength)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_DiagnosticService_HaeHsmRandomGenerate_L1_CsmRandomGenerateConfig_RandomGenerate_Start(resultBuffer, resultLength);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }
  /* @NULL_PTR: NULL_PTR check in case of composite data type or transformerError */
  else if((NULL_PTR == resultBuffer) || (NULL_PTR == resultLength))
  {
    /* @RETURN: Return RTE_E_INVALID_ARGS */
    Ldt_ReturnStatus = RTE_E_INVALID_ARGS;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_Csm_Csm_RandomGenerate_Start();
    Ldt_ReturnStatus = Csm_RandomGenerate(RTE_PDA_SWC_DiagnosticService_HaeHsmRandomGenerate_L1_CsmRandomGenerateConfig_RandomGenerate_1, resultBuffer, resultLength);
    Rte_Runnable_Csm_Csm_RandomGenerate_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_SWC_DiagnosticService_HaeHsmRandomGenerate_L1_CsmRandomGenerateConfig_RandomGenerate_Return(resultBuffer, resultLength);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dem_CBClrEvt_DEM_E_TEST_EVENT1_ClearEventAllowed(P2VAR(AUTOSAR_boolean, AUTOMATIC, RTE_APPL_DATA) Allowed)
{
  Rte_CallHook_Dem_CBClrEvt_DEM_E_TEST_EVENT1_ClearEventAllowed_Start(Allowed);

  RTE_UNUSED(Allowed);
  Rte_CallHook_Dem_CBClrEvt_DEM_E_TEST_EVENT1_ClearEventAllowed_Return(Allowed);
  /* Return RTE_E_UNCONNECTED */
  return RTE_E_UNCONNECTED;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Justified:Low] "Rte_Read API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "Rte_Read API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Read API must process various error handling which are configured by user, adding unavoidable cyclomatic complexity." */
/* polyspace-begin MISRA-C3:20.7 [Justified:Low] "Some compiler abstraction macros can make error when parentheses are ended." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Read_BswM_Partition_Main_modeRequestPort_ComMMode_PNC32_ComMMode_PNC32(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) Data)
{
  /* Local variable declaration Local variable initialization */
  uint16 Lu16_ReturnStatus = RTE_E_OK;
  /* polyspace-begin MISRA-C3:11.5 [Justified:Low] "Void pointer is followed by AUTOSAR Specification(SWS_RTE_03914) so that casting to another type is necessary." */

  Rte_ReadHook_BswM_Partition_Main_modeRequestPort_ComMMode_PNC32_ComMMode_PNC32_Start(Data);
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
    *Data = Rte_Gu8_BswM_Partition_Main_modeRequestPort_ComMMode_PNC32_ComMMode_PNC32;

    /* End of Critical Section */
    ResumeAllInterrupts();

  }

  Rte_ReadHook_BswM_Partition_Main_modeRequestPort_ComMMode_PNC32_ComMMode_PNC32_Return(Data);
  /* polyspace-end MISRA-C3:11.5 [Justified:Low] "Void pointer is followed by AUTOSAR Specification(SWS_RTE_03914) so that casting to another type is necessary." */
  /* Return the status */
  return (Std_ReturnType)Lu16_ReturnStatus;
}
/* polyspace-end MISRA-C3:20.7 [Justified:Low] "Some compiler abstraction macros can make error when parentheses are ended." */
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Read API must process various error handling which are configured by user, adding unavoidable cyclomatic complexity." */
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "Rte_Read API is generated according to user configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Justified:Low] "Rte_Read API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
    uint32 Lu32_PreviousActiveRunnable = Rte_Gau32_ActiveRunnable_OsApplication_Main[RTE_OSTASKID_OsTask_ASW_FG1_100ms];
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, RTE_RUNNABLE_ID_EcuM_GetShutdownTarget);
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_GetShutdownTarget_Start();
    Ldt_ReturnStatus = EcuM_GetShutdownTarget(shutdownTarget, shutdownMode);
    Rte_Runnable_EcuM_EcuM_GetShutdownTarget_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, Lu32_PreviousActiveRunnable);
  }

  Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetShutdownTarget_Return(shutdownTarget, shutdownMode);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dcm_DataServices_DataLog_ReadData(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) Data)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_Dcm_DataServices_DataLog_ReadData_Start(Data);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }
  /* @NULL_PTR: NULL_PTR check in case of composite data type or transformerError */
  else if(NULL_PTR == Data)
  {
    /* @RETURN: Return RTE_E_INVALID_ARGS */
    Ldt_ReturnStatus = RTE_E_INVALID_ARGS;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_SWC_DiagnosticService_DataLog_ReadData_Start();
    Ldt_ReturnStatus = DataLog_ReadData(Data);
    Rte_Runnable_SWC_DiagnosticService_DataLog_ReadData_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_Dcm_DataServices_DataLog_ReadData_Return(Data);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
    uint32 Lu32_PreviousActiveRunnable = Rte_Gau32_ActiveRunnable_OsApplication_Main[RTE_OSTASKID_OsTask_ASW_FG1_100ms];
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, RTE_RUNNABLE_ID_EcuM_ReleasePOST_RUN);
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_ReleasePOST_RUN_Start();
    Ldt_ReturnStatus = EcuM_ReleasePOST_RUN(user);
    Rte_Runnable_EcuM_EcuM_ReleasePOST_RUN_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, Lu32_PreviousActiveRunnable);
  }

  Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleasePOST_RUN_Return(user);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
    uint32 Lu32_PreviousActiveRunnable = Rte_Gau32_ActiveRunnable_OsApplication_Main[RTE_OSTASKID_OsTask_ASW_FG1_10ms];
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_10ms, RTE_RUNNABLE_ID_WdgM_GetGlobalStatus);
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_WdgM_WdgM_GetGlobalStatus_Start();
    Ldt_ReturnStatus = WdgM_GetGlobalStatus(Status);
    Rte_Runnable_WdgM_WdgM_GetGlobalStatus_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_10ms, Lu32_PreviousActiveRunnable);
  }

  Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetGlobalStatus_Return(Status);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dem_DataServices_DE_0008_ReadData(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) Data, VAR(Dem_MonitorDataType, AUTOMATIC) monitorData0)
{
  Rte_CallHook_Dem_DataServices_DE_0008_ReadData_Start(Data, monitorData0);

  RTE_UNUSED(Data);

  RTE_UNUSED(monitorData0);
  Rte_CallHook_Dem_DataServices_DE_0008_ReadData_Return(Data, monitorData0);
  /* Return RTE_E_UNCONNECTED */
  return RTE_E_UNCONNECTED;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
    uint32 Lu32_PreviousActiveRunnable = Rte_Gau32_ActiveRunnable_OsApplication_Main[RTE_OSTASKID_OsTask_ASW_FG1_100ms];
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, RTE_RUNNABLE_ID_EcuM_SelectShutdownTarget);
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_SelectShutdownTarget_Start();
    Ldt_ReturnStatus = EcuM_SelectShutdownTarget(shutdownTarget, shutdownMode);
    Rte_Runnable_EcuM_EcuM_SelectShutdownTarget_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, Lu32_PreviousActiveRunnable);
  }

  Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_SelectShutdownTarget_Return(shutdownTarget, shutdownMode);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(uint8, RTE_CODE) Rte_Mode_SWC_AppMode_modeNotificationPort_ComMMode_PNC32_ComMMode_PNC32(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode)
{
  VAR(uint8, RTE_DATA) Ldt_Data = RTE_MODE_MDG_ComMMode_PNC_PNC_NO_COMMUNICATION;

  Rte_ModeHook_SWC_AppMode_modeNotificationPort_ComMMode_PNC32_ComMMode_PNC32_Start(previousMode, nextMode);
  /* @INITIALIZATION: If mode machine instance is not yet initialized */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    Ldt_Data = RTE_TRANSITION_MDG_ComMMode_PNC;
    *previousMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32.dt_requestedMode;
  }
  /* @INTRANSITION: If mode machine is in transition */
  else if(Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32.bl_isInTransition != RTE_FALSE)
  {
    Ldt_Data = RTE_TRANSITION_MDG_ComMMode_PNC;
    *previousMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32.dt_requestedMode;
  }
  /* @INDEFINEDMODE: If mode machine is in a defined mode */
  else
  {
    Ldt_Data = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32.dt_currentMode;
    *previousMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32.dt_currentMode;
  }

  Rte_ModeHook_SWC_AppMode_modeNotificationPort_ComMMode_PNC32_ComMMode_PNC32_Return(previousMode, nextMode);
  /* @RETURN: Return Ldt_Data */
  return Ldt_Data;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dem_CBEventUdsStatusChanged_DEM_E_TEST_EVENT1_DemCallbackEventUdsStatusChanged0_CallbackEventUdsStatusChanged(VAR(Dem_UdsStatusByteType, AUTOMATIC) EventStatusByteOld, VAR(Dem_UdsStatusByteType, AUTOMATIC) EventStatusByteNew)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_Dem_CBEventUdsStatusChanged_DEM_E_TEST_EVENT1_DemCallbackEventUdsStatusChanged0_CallbackEventUdsStatusChanged_Start(EventStatusByteOld, EventStatusByteNew);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_SWC_DiagnosticMonitor_CBStatusEvt_DEM_E_TEST_EVENT1_Start();
    CBStatusEvt_DEM_E_TEST_EVENT1(EventStatusByteOld, EventStatusByteNew);
    Rte_Runnable_SWC_DiagnosticMonitor_CBStatusEvt_DEM_E_TEST_EVENT1_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_Dem_CBEventUdsStatusChanged_DEM_E_TEST_EVENT1_DemCallbackEventUdsStatusChanged0_CallbackEventUdsStatusChanged_Return(EventStatusByteOld, EventStatusByteNew);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
    uint32 Lu32_PreviousActiveRunnable = Rte_Gau32_ActiveRunnable_OsApplication_Main[RTE_OSTASKID_OsTask_ASW_FG1_10ms];
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_10ms, RTE_RUNNABLE_ID_WdgM_GetFirstExpiredSEID);
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_WdgM_WdgM_GetFirstExpiredSEID_Start();
    Ldt_ReturnStatus = WdgM_GetFirstExpiredSEID(SEID);
    Rte_Runnable_WdgM_WdgM_GetFirstExpiredSEID_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_10ms, Lu32_PreviousActiveRunnable);
  }

  Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetFirstExpiredSEID_Return(SEID);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dem_GeneralCBDataEvt_EventDataChanged(VAR(Dem_EventIdType, AUTOMATIC) EventId)
{
  Rte_CallHook_Dem_GeneralCBDataEvt_EventDataChanged_Start(EventId);

  RTE_UNUSED(EventId);
  Rte_CallHook_Dem_GeneralCBDataEvt_EventDataChanged_Return(EventId);
  /* Return RTE_E_UNCONNECTED */
  return RTE_E_UNCONNECTED;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
    uint32 Lu32_PreviousActiveRunnable = Rte_Gau32_ActiveRunnable_OsApplication_Main[RTE_OSTASKID_OsTask_ASW_FG1_100ms];
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, RTE_RUNNABLE_ID_EcuM_RequestReset);
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_RequestReset_Start();
    Ldt_ReturnStatus = EcuM_RequestReset(user);
    Rte_Runnable_EcuM_EcuM_RequestReset_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, Lu32_PreviousActiveRunnable);
  }

  Rte_CallHook_Fota_Fota_StateRequest_RequestReset_Return(user);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dem_DataServices_DE_0010_ReadData(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) Data, VAR(Dem_MonitorDataType, AUTOMATIC) monitorData0)
{
  Rte_CallHook_Dem_DataServices_DE_0010_ReadData_Start(Data, monitorData0);

  RTE_UNUSED(Data);

  RTE_UNUSED(monitorData0);
  Rte_CallHook_Dem_DataServices_DE_0010_ReadData_Return(Data, monitorData0);
  /* Return RTE_E_UNCONNECTED */
  return RTE_E_UNCONNECTED;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dem_CBInitEvt_DEM_E_TEST_EVENT1_InitMonitorForEvent(VAR(Dem_InitMonitorReasonType, AUTOMATIC) InitMonitorReason)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_Dem_CBInitEvt_DEM_E_TEST_EVENT1_InitMonitorForEvent_Start(InitMonitorReason);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_SWC_DiagnosticMonitor_InitMonitorForEvent_DEM_E_TEST_Start();
    Ldt_ReturnStatus = InitMonitorForEvent_DEM_E_TEST(InitMonitorReason);
    Rte_Runnable_SWC_DiagnosticMonitor_InitMonitorForEvent_DEM_E_TEST_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_Dem_CBInitEvt_DEM_E_TEST_EVENT1_InitMonitorForEvent_Return(InitMonitorReason);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_DiagnosticMonitor_Event_DEM_E_TEST_EVENT1_SetEventStatus(VAR(Dem_EventStatusType, AUTOMATIC) EventStatus)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_DiagnosticMonitor_Event_DEM_E_TEST_EVENT1_SetEventStatus_Start(EventStatus);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }

  else
  {
    uint32 Lu32_PreviousActiveRunnable = Rte_Gau32_ActiveRunnable_OsApplication_Main[RTE_OSTASKID_OsTask_ASW_FG1_10ms];
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_10ms, RTE_RUNNABLE_ID_Dem_SetEventStatus);
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_Dem_Dem_SetEventStatus_Start();
    Ldt_ReturnStatus = Dem_SetEventStatus(RTE_PDA_SWC_DiagnosticMonitor_Event_DEM_E_TEST_EVENT1_SetEventStatus_1, EventStatus);
    Rte_Runnable_Dem_Dem_SetEventStatus_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_10ms, Lu32_PreviousActiveRunnable);
  }

  Rte_CallHook_SWC_DiagnosticMonitor_Event_DEM_E_TEST_EVENT1_SetEventStatus_Return(EventStatus);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dem_DataServices_DE_0006_ReadData(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) Data, VAR(Dem_MonitorDataType, AUTOMATIC) monitorData0)
{
  Rte_CallHook_Dem_DataServices_DE_0006_ReadData_Start(Data, monitorData0);

  RTE_UNUSED(Data);

  RTE_UNUSED(monitorData0);
  Rte_CallHook_Dem_DataServices_DE_0006_ReadData_Return(Data, monitorData0);
  /* Return RTE_E_UNCONNECTED */
  return RTE_E_UNCONNECTED;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
    uint32 Lu32_PreviousActiveRunnable = Rte_Gau32_ActiveRunnable_OsApplication_Main[RTE_OSTASKID_OsTask_ASW_FG1_100ms];
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, RTE_RUNNABLE_ID_EcuM_RequestRUN);
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_RequestRUN_Start();
    Ldt_ReturnStatus = EcuM_RequestRUN(user);
    Rte_Runnable_EcuM_EcuM_RequestRUN_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, Lu32_PreviousActiveRunnable);
  }

  Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestRUN_Return(user);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_DiagnosticService_NvMService_DcmSecurityAttemptCounter_L1_WriteBlock(VAR(ConstVoidPtr, AUTOMATIC) SrcPtr)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_DiagnosticService_NvMService_DcmSecurityAttemptCounter_L1_WriteBlock_Start(SrcPtr);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_NvM_NvM_WriteBlock_Start();
    Ldt_ReturnStatus = NvM_WriteBlock(RTE_PDA_SWC_DiagnosticService_NvMService_DcmSecurityAttemptCounter_L1_WriteBlock_Block17, SrcPtr);
    Rte_Runnable_NvM_NvM_WriteBlock_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_SWC_DiagnosticService_NvMService_DcmSecurityAttemptCounter_L1_WriteBlock_Return(SrcPtr);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dcm_DataServices_DataLog_ConditionCheckRead(P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_Dcm_DataServices_DataLog_ConditionCheckRead_Start(ErrorCode);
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
    Rte_Runnable_SWC_DiagnosticService_DataLog_ConditionCheckRead_Start();
    Ldt_ReturnStatus = DataLog_ConditionCheckRead(ErrorCode);
    Rte_Runnable_SWC_DiagnosticService_DataLog_ConditionCheckRead_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_Dcm_DataServices_DataLog_ConditionCheckRead_Return(ErrorCode);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
    uint32 Lu32_PreviousActiveRunnable = Rte_Gau32_ActiveRunnable_OsApplication_Main[RTE_OSTASKID_OsTask_ASW_FG1_100ms];
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, RTE_RUNNABLE_ID_EcuM_RequestOff);
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_RequestOff_Start();
    Ldt_ReturnStatus = EcuM_RequestOff(user);
    Rte_Runnable_EcuM_EcuM_RequestOff_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, Lu32_PreviousActiveRunnable);
  }

  Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestOff_Return(user);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(uint8, RTE_CODE) Rte_Mode_SWC_AppMode_modeNotificationPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode)
{
  VAR(uint8, RTE_DATA) Ldt_Data = RTE_MODE_MDG_PduGroup_STOP;

  Rte_ModeHook_SWC_AppMode_modeNotificationPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32_Start(previousMode, nextMode);
  /* @INITIALIZATION: If mode machine instance is not yet initialized */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    Ldt_Data = RTE_TRANSITION_MDG_PduGroup;
    *previousMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32.dt_requestedMode;
  }
  /* @INTRANSITION: If mode machine is in transition */
  else if(Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32.bl_isInTransition != RTE_FALSE)
  {
    Ldt_Data = RTE_TRANSITION_MDG_PduGroup;
    *previousMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32.dt_requestedMode;
  }
  /* @INDEFINEDMODE: If mode machine is in a defined mode */
  else
  {
    Ldt_Data = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32.dt_currentMode;
    *previousMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32.dt_currentMode;
    *nextMode = Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32.dt_currentMode;
  }

  Rte_ModeHook_SWC_AppMode_modeNotificationPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32_Return(previousMode, nextMode);
  /* @RETURN: Return Ldt_Data */
  return Ldt_Data;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
    uint32 Lu32_PreviousActiveRunnable = Rte_Gau32_ActiveRunnable_OsApplication_Main[RTE_OSTASKID_OsTask_ASW_FG1_10ms];
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_10ms, RTE_RUNNABLE_ID_WdgM_CheckpointReached);
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_WdgM_WdgM_CheckpointReached_Start();
    Ldt_ReturnStatus = WdgM_CheckpointReached(RTE_PDA_SWC_WdgMTest_SE_Init_CP_AS0_CheckpointReached_SE_Init, RTE_PDA_SWC_WdgMTest_SE_Init_CP_AS0_CheckpointReached_CP_Init_AS0);
    Rte_Runnable_WdgM_WdgM_CheckpointReached_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_10ms, Lu32_PreviousActiveRunnable);
  }

  Rte_CallHook_SWC_WdgMTest_SE_Init_CP_AS0_CheckpointReached_Return();
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dem_ClearDtcNotification_DemEventMemorySet0_DemClearDTCNotification0_ClearDtcNotification(VAR(uint32, AUTOMATIC) DTC, VAR(Dem_DTCFormatType, AUTOMATIC) DTCFormat, VAR(Dem_DTCOriginType, AUTOMATIC) DTCOrigin)
{
  Rte_CallHook_Dem_ClearDtcNotification_DemEventMemorySet0_DemClearDTCNotification0_ClearDtcNotification_Start(DTC, DTCFormat, DTCOrigin);

  RTE_UNUSED(DTC);

  RTE_UNUSED(DTCFormat);

  RTE_UNUSED(DTCOrigin);
  Rte_CallHook_Dem_ClearDtcNotification_DemEventMemorySet0_DemClearDTCNotification0_ClearDtcNotification_Return(DTC, DTCFormat, DTCOrigin);
  /* Return RTE_E_UNCONNECTED */
  return RTE_E_UNCONNECTED;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_DiagnosticMonitor_OpCycle_POWER_CYCLE_RestartOperationCycle(void)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_DiagnosticMonitor_OpCycle_POWER_CYCLE_RestartOperationCycle_Start();
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }

  else
  {
    uint32 Lu32_PreviousActiveRunnable = Rte_Gau32_ActiveRunnable_OsApplication_Main[RTE_OSTASKID_OsTask_ASW_FG1_10ms];
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_10ms, RTE_RUNNABLE_ID_Dem_RestartOperationCycle);
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_Dem_Dem_RestartOperationCycle_Start();
    Ldt_ReturnStatus = Dem_RestartOperationCycle(RTE_PDA_SWC_DiagnosticMonitor_OpCycle_POWER_CYCLE_RestartOperationCycle_1);
    Rte_Runnable_Dem_Dem_RestartOperationCycle_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_10ms, Lu32_PreviousActiveRunnable);
  }

  Rte_CallHook_SWC_DiagnosticMonitor_OpCycle_POWER_CYCLE_RestartOperationCycle_Return();
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
    uint32 Lu32_PreviousActiveRunnable = Rte_Gau32_ActiveRunnable_OsApplication_Main[RTE_OSTASKID_OsTask_ASW_FG1_100ms];
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, RTE_RUNNABLE_ID_EcuM_ReleaseRUN);
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_ReleaseRUN_Start();
    Ldt_ReturnStatus = EcuM_ReleaseRUN(user);
    Rte_Runnable_EcuM_EcuM_ReleaseRUN_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, Lu32_PreviousActiveRunnable);
  }

  Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleaseRUN_Return(user);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dem_DataServices_DE_0004_ReadData(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) Data, VAR(Dem_MonitorDataType, AUTOMATIC) monitorData0)
{
  Rte_CallHook_Dem_DataServices_DE_0004_ReadData_Start(Data, monitorData0);

  RTE_UNUSED(Data);

  RTE_UNUSED(monitorData0);
  Rte_CallHook_Dem_DataServices_DE_0004_ReadData_Return(Data, monitorData0);
  /* Return RTE_E_UNCONNECTED */
  return RTE_E_UNCONNECTED;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_DiagnosticService_NvMService_DcmSecurityAttemptCounter_L1_GetErrorStatus(P2VAR(NvM_RequestResultType, AUTOMATIC, RTE_APPL_DATA) RequestResultPtr)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_DiagnosticService_NvMService_DcmSecurityAttemptCounter_L1_GetErrorStatus_Start(RequestResultPtr);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }
  /* @NULL_PTR: NULL_PTR check in case of composite data type or transformerError */
  else if(NULL_PTR == RequestResultPtr)
  {
    /* @RETURN: Return RTE_E_INVALID_ARGS */
    Ldt_ReturnStatus = RTE_E_INVALID_ARGS;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_NvM_NvM_GetErrorStatus_Start();
    Ldt_ReturnStatus = NvM_GetErrorStatus(RTE_PDA_SWC_DiagnosticService_NvMService_DcmSecurityAttemptCounter_L1_GetErrorStatus_Block17, RequestResultPtr);
    Rte_Runnable_NvM_NvM_GetErrorStatus_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_SWC_DiagnosticService_NvMService_DcmSecurityAttemptCounter_L1_GetErrorStatus_Return(RequestResultPtr);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
    uint32 Lu32_PreviousActiveRunnable = Rte_Gau32_ActiveRunnable_OsApplication_Main[RTE_OSTASKID_OsTask_ASW_FG1_100ms];
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, RTE_RUNNABLE_ID_EcuM_RequestReset);
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_RequestReset_Start();
    Ldt_ReturnStatus = EcuM_RequestReset(user);
    Rte_Runnable_EcuM_EcuM_RequestReset_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, Lu32_PreviousActiveRunnable);
  }

  Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestReset_Return(user);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
    uint32 Lu32_PreviousActiveRunnable = Rte_Gau32_ActiveRunnable_OsApplication_Main[RTE_OSTASKID_OsTask_ASW_FG1_100ms];
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, RTE_RUNNABLE_ID_EcuM_RequestPOST_RUN);
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_EcuM_EcuM_RequestPOST_RUN_Start();
    Ldt_ReturnStatus = EcuM_RequestPOST_RUN(user);
    Rte_Runnable_EcuM_EcuM_RequestPOST_RUN_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, Lu32_PreviousActiveRunnable);
  }

  Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestPOST_RUN_Return(user);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_DiagnosticMonitor_FiM01_FunctionInhibition_GetFunctionPermission(P2VAR(boolean, AUTOMATIC, RTE_APPL_DATA) Permission)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_DiagnosticMonitor_FiM01_FunctionInhibition_GetFunctionPermission_Start(Permission);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }
  /* @NULL_PTR: NULL_PTR check in case of composite data type or transformerError */
  else if(NULL_PTR == Permission)
  {
    /* @RETURN: Return RTE_E_INVALID_ARGS */
    Ldt_ReturnStatus = RTE_E_INVALID_ARGS;
  }

  else
  {
    uint32 Lu32_PreviousActiveRunnable = Rte_Gau32_ActiveRunnable_OsApplication_Main[RTE_OSTASKID_OsTask_ASW_FG1_10ms];
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_10ms, RTE_RUNNABLE_ID_FiM_GetFunctionPermission);
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_FiM_FiM_GetFunctionPermission_Start();
    Ldt_ReturnStatus = FiM_GetFunctionPermission(RTE_PDA_SWC_DiagnosticMonitor_FiM01_FunctionInhibition_GetFunctionPermission_1, Permission);
    Rte_Runnable_FiM_FiM_GetFunctionPermission_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_10ms, Lu32_PreviousActiveRunnable);
  }

  Rte_CallHook_SWC_DiagnosticMonitor_FiM01_FunctionInhibition_GetFunctionPermission_Return(Permission);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
    uint32 Lu32_PreviousActiveRunnable = Rte_Gau32_ActiveRunnable_OsApplication_Main[RTE_OSTASKID_OsTask_ASW_FG1_10ms];
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_10ms, RTE_RUNNABLE_ID_WdgM_SetMode);
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_WdgM_WdgM_SetMode_Start();
    Ldt_ReturnStatus = WdgM_SetMode(Mode);
    Rte_Runnable_WdgM_WdgM_SetMode_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_10ms, Lu32_PreviousActiveRunnable);
  }

  Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_SetMode_Return(Mode);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dem_DataServices_DE_0002_ReadData(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) Data, VAR(Dem_MonitorDataType, AUTOMATIC) monitorData0)
{
  Rte_CallHook_Dem_DataServices_DE_0002_ReadData_Start(Data, monitorData0);

  RTE_UNUSED(Data);

  RTE_UNUSED(monitorData0);
  Rte_CallHook_Dem_DataServices_DE_0002_ReadData_Return(Data, monitorData0);
  /* Return RTE_E_UNCONNECTED */
  return RTE_E_UNCONNECTED;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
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
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_DiagnosticMonitor_Event_DEM_E_TEST_EVENT2_SetEventStatus(VAR(Dem_EventStatusType, AUTOMATIC) EventStatus)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_SWC_DiagnosticMonitor_Event_DEM_E_TEST_EVENT2_SetEventStatus_Start(EventStatus);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }

  else
  {
    uint32 Lu32_PreviousActiveRunnable = Rte_Gau32_ActiveRunnable_OsApplication_Main[RTE_OSTASKID_OsTask_ASW_FG1_10ms];
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_10ms, RTE_RUNNABLE_ID_Dem_SetEventStatus);
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_Dem_Dem_SetEventStatus_Start();
    Ldt_ReturnStatus = Dem_SetEventStatus(RTE_PDA_SWC_DiagnosticMonitor_Event_DEM_E_TEST_EVENT2_SetEventStatus_1, EventStatus);
    Rte_Runnable_Dem_Dem_SetEventStatus_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_10ms, Lu32_PreviousActiveRunnable);
  }

  Rte_CallHook_SWC_DiagnosticMonitor_Event_DEM_E_TEST_EVENT2_SetEventStatus_Return(EventStatus);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dem_DataServices_DE_0001_ReadData(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) Data, VAR(Dem_MonitorDataType, AUTOMATIC) monitorData0)
{
  /* Declare Ldt_ReturnStatus Initialize Ldt_ReturnStatus with RTE_E_OK */
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_CallHook_Dem_DataServices_DE_0001_ReadData_Start(Data, monitorData0);
  /* @INVALID API INVOCATION : If RTE_START flag is clear */
  if(Rte_CheckInitFlag(RTE_START) == RTE_CLEAR)
  {
    /* @RETURN: Return RTE_E_TIMEOUT */
    Ldt_ReturnStatus = RTE_E_TIMEOUT;
  }
  /* @NULL_PTR: NULL_PTR check in case of composite data type or transformerError */
  else if(NULL_PTR == Data)
  {
    /* @RETURN: Return RTE_E_INVALID_ARGS */
    Ldt_ReturnStatus = RTE_E_INVALID_ARGS;
  }

  else
  {
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_SWC_DiagnosticMonitor_CBReadData_DE_0001_Start();
    Ldt_ReturnStatus = CBReadData_DE_0001(Data, monitorData0);
    Rte_Runnable_SWC_DiagnosticMonitor_CBReadData_DE_0001_Return();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
  }

  Rte_CallHook_Dem_DataServices_DE_0001_ReadData_Return(Data, monitorData0);
  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_Call API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Call API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Call API is generated according to user mode configuration by Rte Generator." */
/* polyspace-end CODE-METRIC:LEVEL [Not a defect:Low] "Rte_Call API is generated according to user configuration by Rte Generator." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-end CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-end MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */

/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "Some Rte_Call_ functions are generated to adapt some AUTOSAR APIs of BSW modules. Therefore, naming of parameters is basing on it." */
/* polyspace-begin MISRA-C3:8.13 [Justified:Low] "According to Autosar specification ID: [SWS_Rte_06806] [SWS_Rte_06807] , argument type is defined by user configuration." */
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Call_Dem_DataServices_DE_0009_ReadData(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) Data, VAR(Dem_MonitorDataType, AUTOMATIC) monitorData0)
{
  Rte_CallHook_Dem_DataServices_DE_0009_ReadData_Start(Data, monitorData0);

  RTE_UNUSED(Data);

  RTE_UNUSED(monitorData0);
  Rte_CallHook_Dem_DataServices_DE_0009_ReadData_Return(Data, monitorData0);
  /* Return RTE_E_UNCONNECTED */
  return RTE_E_UNCONNECTED;
}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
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
  uint8 Lu8_RteInitPartitionStatus;
  volatile uint8 * Lpu8_RteStartFlag = &Rte_Gu8_InitFlag[RTE_START];
  volatile uint8 * Lpu8_PartitionRunningFlag = &Rte_Gu8_PartitionRunning_EcucPartition_Main;
  /* Invocation of VFB Trace Hook functions */
  Rte_Task_Dispatch_Internal(OsTask_ASW_FG1_100ms);
  Lu8_RteInitPartitionStatus = *Lpu8_RteStartFlag;
  Lu8_RteInitPartitionStatus |= *Lpu8_PartitionRunningFlag;
  if(RTE_MODULE_PARTITION_RUNNING == (Lu8_RteInitPartitionStatus))
  {
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, RTE_RUNNABLE_ID_Nml_Main);
    Rte_Runnable_Nml_Nml_Main_Start();

    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Nml_Main();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_Nml_Nml_Main_Return();
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, RTE_ZERO);
  }
  Lu8_RteInitPartitionStatus = *Lpu8_RteStartFlag;
  Lu8_RteInitPartitionStatus |= *Lpu8_PartitionRunningFlag;
  if(RTE_MODULE_PARTITION_RUNNING == (Lu8_RteInitPartitionStatus))
  {
    /* polyspace-begin MISRA-C3:14.3 [Justified:Low] "BitVector flag will be changed by another uinon type in another APIs." */
    if(Rte_Gun_BitVector_SWC_AppMode_AppMode_Test.u32_BitVector == 0U)
    {
      Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, RTE_RUNNABLE_ID_AppMode_Test);
      Rte_Runnable_SWC_AppMode_AppMode_Test_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      AppMode_Test();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_SWC_AppMode_AppMode_Test_Return();
      Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, RTE_ZERO);
    }
    /* polyspace-end MISRA-C3:14.3 [Justified:Low] "BitVector flag will be changed by another uinon type in another APIs." */
  }
  Lu8_RteInitPartitionStatus = *Lpu8_RteStartFlag;
  Lu8_RteInitPartitionStatus |= *Lpu8_PartitionRunningFlag;
  if(RTE_MODULE_PARTITION_RUNNING == (Lu8_RteInitPartitionStatus))
  {
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, RTE_RUNNABLE_ID_Test_No1_runnable);
    Rte_Runnable_SWC_E2EXf_Test_No1_runnable_Start();

    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Test_No1_runnable();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_SWC_E2EXf_Test_No1_runnable_Return();
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_100ms, RTE_ZERO);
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
  uint8 Lu8_RteInitPartitionStatus;
  volatile uint8 * Lpu8_RteStartFlag = &Rte_Gu8_InitFlag[RTE_START];
  volatile uint8 * Lpu8_PartitionRunningFlag = &Rte_Gu8_PartitionRunning_EcucPartition_Main;
  /* Invocation of VFB Trace Hook functions */
  Rte_Task_Dispatch_Internal(OsTask_ASW_FG1_10ms);
  Rte_UpdateActiveTask(&Rte_Gu16_TaskCounterValue_OsTask_ASW_FG1_10ms,&Rte_Gu16_TaskNestingCount_OsApplication_Main);
  Lu8_RteInitPartitionStatus = *Lpu8_RteStartFlag;
  Lu8_RteInitPartitionStatus |= *Lpu8_PartitionRunningFlag;
  if(RTE_MODULE_PARTITION_RUNNING == (Lu8_RteInitPartitionStatus))
  {
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_10ms, RTE_RUNNABLE_ID_Os_MeasureCPULoad);
    Rte_Runnable_Os_Master_Os_MeasureCPULoad_Start();

    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Os_MeasureCPULoad();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_Os_Master_Os_MeasureCPULoad_Return();
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_10ms, RTE_ZERO);
  }
  Lu8_RteInitPartitionStatus = *Lpu8_RteStartFlag;
  Lu8_RteInitPartitionStatus |= *Lpu8_PartitionRunningFlag;
  if(RTE_MODULE_PARTITION_RUNNING == (Lu8_RteInitPartitionStatus))
  {
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_10ms, RTE_RUNNABLE_ID_RE_WdgMTest);
    Rte_Runnable_SWC_WdgMTest_RE_WdgMTest_Start();

    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    RE_WdgMTest();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_SWC_WdgMTest_RE_WdgMTest_Return();
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_10ms, RTE_ZERO);
  }
  Lu8_RteInitPartitionStatus = *Lpu8_RteStartFlag;
  Lu8_RteInitPartitionStatus |= *Lpu8_PartitionRunningFlag;
  if(RTE_MODULE_PARTITION_RUNNING == (Lu8_RteInitPartitionStatus))
  {
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_10ms, RTE_RUNNABLE_ID_DiagnosticMonitor);
    Rte_Runnable_SWC_DiagnosticMonitor_DiagnosticMonitor_Start();

    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    DiagnosticMonitor();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
    Rte_Runnable_SWC_DiagnosticMonitor_DiagnosticMonitor_Return();
    Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_ASW_FG1_10ms, RTE_ZERO);
  }
  Rte_ClearActiveTask(&Rte_Gu16_TaskCounterValue_OsTask_ASW_FG1_10ms,&Rte_Gu16_TaskNestingCount_OsApplication_Main);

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
        SchM_Schedulable_Crypto_76_HaeModule_HaeHsm_MainFunction_Start();

        Crypto_76_HaeModule_HaeHsm_MainFunction();
        SchM_Schedulable_Crypto_76_HaeModule_HaeHsm_MainFunction_Return();

      }
    }
    if(RTE_SET == *Lpu8_SchMInitFlag)
    {
      if((Rte_LdtEventMaskValue & OsEvent_BSW_Crypto_Main) == OsEvent_BSW_Crypto_Main)
      {
        SchM_Schedulable_Crypto_76_HaeModule_HaeCryptoLib_MainFunction_Start();

        Crypto_76_HaeModule_HaeCryptoLib_MainFunction();
        SchM_Schedulable_Crypto_76_HaeModule_HaeCryptoLib_MainFunction_Return();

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
    /* polyspace-begin MISRA-C3:14.3 [Justified:Low] "BitVector flag will be changed by another uinon type in another APIs." */
    if(Rte_Gun_BitVector_DataLog_BswSE_DataLog_MainFunction.u32_BitVector == 0U)
    {
      SchM_Schedulable_DataLog_MainFunction_Start();

      DataLog_MainFunction();
      SchM_Schedulable_DataLog_MainFunction_Return();

    }
    /* polyspace-end MISRA-C3:14.3 [Justified:Low] "BitVector flag will be changed by another uinon type in another APIs." */
  }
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
    /* polyspace-begin MISRA-C3:14.3 [Justified:Low] "BitVector flag will be changed by another uinon type in another APIs." */
    if(Rte_Gun_BitVector_IoHwAb_BswSE_IoHwAb_IOM_10ms.u32_BitVector == 0U)
    {
      SchM_Schedulable_IoHwAb_IOM_10ms_Start();

      IoHwAb_IOM_10ms();
      SchM_Schedulable_IoHwAb_IOM_10ms_Return();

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
    SchM_Schedulable_EcuM_MainFunction_Start();

    EcuM_MainFunction();
    SchM_Schedulable_EcuM_MainFunction_Return();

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
    /* polyspace-begin MISRA-C3:14.3 [Justified:Low] "BitVector flag will be changed by another uinon type in another APIs." */
    if(Rte_Gun_BitVector_WdgM_BswSE_WdgM_MainFunction.u32_BitVector == 0U)
    {
      SchM_Schedulable_WdgM_MainFunction_Start();

      WdgM_MainFunction();
      SchM_Schedulable_WdgM_MainFunction_Return();

    }
    /* polyspace-end MISRA-C3:14.3 [Justified:Low] "BitVector flag will be changed by another uinon type in another APIs." */
  }
  if(RTE_SET == *Lpu8_SchMInitFlag)
  {
    SchM_Schedulable_Dem_MainFunction_Start();

    Dem_MainFunction();
    SchM_Schedulable_Dem_MainFunction_Return();

  }
  if(RTE_SET == *Lpu8_SchMInitFlag)
  {
    SchM_Schedulable_FiM_MainFunction_Start();

    FiM_MainFunction();
    SchM_Schedulable_FiM_MainFunction_Return();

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
    SchM_Schedulable_IoHwAb_IOM_5ms_Start();

    IoHwAb_IOM_5ms();
    SchM_Schedulable_IoHwAb_IOM_5ms_Return();

  }
  if(RTE_SET == *Lpu8_SchMInitFlag)
  {
    SchM_Schedulable_CanTp_MainFunction_Start();

    CanTp_MainFunction();
    SchM_Schedulable_CanTp_MainFunction_Return();

  }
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
    /* polyspace-begin MISRA-C3:14.3 [Justified:Low] "BitVector flag will be changed by another uinon type in another APIs." */
    if(Rte_Gun_BitVector_CanCM_BswSE_CanCM_MainFunction.u32_BitVector == 0U)
    {
      SchM_Schedulable_CanCM_MainFunction_Start();

      CanCM_MainFunction();
      SchM_Schedulable_CanCM_MainFunction_Return();

    }
    /* polyspace-end MISRA-C3:14.3 [Justified:Low] "BitVector flag will be changed by another uinon type in another APIs." */
  }
  if(RTE_SET == *Lpu8_SchMInitFlag)
  {
    SchM_Schedulable_CanTrcv_MainFunction_Start();

    CanTrcv_MainFunction();
    SchM_Schedulable_CanTrcv_MainFunction_Return();

  }
  if(RTE_SET == *Lpu8_SchMInitFlag)
  {
    SchM_Schedulable_Com_MainFunctionRx_Start();

    Com_MainFunctionRx();
    SchM_Schedulable_Com_MainFunctionRx_Return();

  }
  if(RTE_SET == *Lpu8_SchMInitFlag)
  {
    SchM_Schedulable_Com_MainFunctionTx_Start();

    Com_MainFunctionTx();
    SchM_Schedulable_Com_MainFunctionTx_Return();

  }
  if(RTE_SET == *Lpu8_SchMInitFlag)
  {
    SchM_Schedulable_CanSM_MainFunction_Start();

    CanSM_MainFunction();
    SchM_Schedulable_CanSM_MainFunction_Return();

  }
  if(RTE_SET == *Lpu8_SchMInitFlag)
  {
    SchM_Schedulable_CanNm_MainFunction_Start();

    CanNm_MainFunction();
    SchM_Schedulable_CanNm_MainFunction_Return();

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
  uint8 Lu8_RteInitPartitionStatus;
  volatile uint8 * Lpu8_RteStartFlag = &Rte_Gu8_InitFlag[RTE_START];
  volatile uint8 * Lpu8_PartitionRunningFlag = &Rte_Gu8_PartitionRunning_EcucPartition_Main;
  /* Invocation of VFB Trace Hook functions */
  Rte_Task_Dispatch_Internal(OsTask_BSW_FG3_ComMModeRequest);
  Lu8_RteInitPartitionStatus = *Lpu8_RteStartFlag;
  Lu8_RteInitPartitionStatus |= *Lpu8_PartitionRunningFlag;
  if(RTE_MODULE_PARTITION_RUNNING == (Lu8_RteInitPartitionStatus))
  {
    if(Rte_SWC_AppMode_Gdt_EventFlagType.RTE_DRE_BswM_Immediate_SwcModeRequest_ComMMode_PNC32_modeRequestPort_ComMMode_PNC32_ComMMode_PNC32_ef635963178df050 != Rte_BswM_Partition_Main_Gdt_EventFlagType.RTE_DRE_BswM_Immediate_SwcModeRequest_ComMMode_PNC32_modeRequestPort_ComMMode_PNC32_ComMMode_PNC32_ef635963178df050)
    {
      Rte_BswM_Partition_Main_Gdt_EventFlagType.RTE_DRE_BswM_Immediate_SwcModeRequest_ComMMode_PNC32_modeRequestPort_ComMMode_PNC32_ComMMode_PNC32_ef635963178df050 = Rte_SWC_AppMode_Gdt_EventFlagType.RTE_DRE_BswM_Immediate_SwcModeRequest_ComMMode_PNC32_modeRequestPort_ComMMode_PNC32_ComMMode_PNC32_ef635963178df050;

      Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_BSW_FG3_ComMModeRequest, RTE_RUNNABLE_ID_BswM_Immediate_ComMMode_PNC32);
      Rte_Runnable_BswM_Partition_Main_BswM_Immediate_ComMMode_PNC32_Start();

      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      BswM_Immediate_ComMMode_PNC32();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition." */
      Rte_Runnable_BswM_Partition_Main_BswM_Immediate_ComMMode_PNC32_Return();
      Rte_M_SetActiveRunnable(Rte_Gau32_ActiveRunnable_OsApplication_Main, RTE_OSTASKID_OsTask_BSW_FG3_ComMModeRequest, RTE_ZERO);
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

