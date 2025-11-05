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
**  File Name : SchM_Dcm_Type.h                                               **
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
#ifndef SCHM_DCM_TYPE_H
#define SCHM_DCM_TYPE_H

/******************************************************************************/
/*                              Header Inclusion                              */
/******************************************************************************/
#include "Rte_Type.h"

/******************************************************************************/
/*                 Compatibility between C/C++ Languages End                  */
/******************************************************************************/
#ifdef __cplusplus
}
#endif

/******************************************************************************/
/*                 Compatibility between C/C++ Languages End                  */
/******************************************************************************/
#ifdef __cplusplus
}
#endif

/******************************************************************************/
/*                         Type Definitions for Modes                         */
/******************************************************************************/
#ifndef RTE_MODETYPE_DcmApplicationUpdated
#define RTE_MODETYPE_DcmApplicationUpdated
typedef uint8 Rte_ModeType_DcmApplicationUpdated;
#endif
#ifndef RTE_MODETYPE_DcmCommunicationControl
#define RTE_MODETYPE_DcmCommunicationControl
typedef uint8 Rte_ModeType_DcmCommunicationControl;
#endif
#ifndef RTE_MODETYPE_DcmControlDTCSetting
#define RTE_MODETYPE_DcmControlDTCSetting
typedef uint8 Rte_ModeType_DcmControlDTCSetting;
#endif
#ifndef RTE_MODETYPE_DcmDiagnosticSessionControl
#define RTE_MODETYPE_DcmDiagnosticSessionControl
typedef uint8 Rte_ModeType_DcmDiagnosticSessionControl;
#endif
#ifndef RTE_MODETYPE_DcmEcuReset
#define RTE_MODETYPE_DcmEcuReset
typedef uint8 Rte_ModeType_DcmEcuReset;
#endif
#ifndef RTE_MODETYPE_DcmSecurityAccess
#define RTE_MODETYPE_DcmSecurityAccess
typedef uint8 Rte_ModeType_DcmSecurityAccess;
#endif
  #ifndef RTE_TRANSITION_DcmApplicationUpdated
  #define RTE_TRANSITION_DcmApplicationUpdated \
   255U
  #endif

  #ifndef RTE_MODE_DcmApplicationUpdated_APP_NOT_UPDATED
  #define RTE_MODE_DcmApplicationUpdated_APP_NOT_UPDATED \
  0U
  #endif

  #ifndef RTE_MODE_DcmApplicationUpdated_APP_UPDATED
  #define RTE_MODE_DcmApplicationUpdated_APP_UPDATED \
  1U
  #endif

  #ifndef RTE_TRANSITION_DcmCommunicationControl
  #define RTE_TRANSITION_DcmCommunicationControl \
   255U
  #endif

  #ifndef RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_ENABLE_TX_NM
  #define RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_ENABLE_TX_NM \
  6U
  #endif

  #ifndef RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_ENABLE_TX_NORM
  #define RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_ENABLE_TX_NORM \
  2U
  #endif

  #ifndef RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_ENABLE_TX_NORM_NM
  #define RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_ENABLE_TX_NORM_NM \
  10U
  #endif

  #ifndef RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_TX_NM
  #define RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_TX_NM \
  7U
  #endif

  #ifndef RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_TX_NORMAL
  #define RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_TX_NORMAL \
  3U
  #endif

  #ifndef RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_TX_NORM_NM
  #define RTE_MODE_DcmCommunicationControl_DCM_DISABLE_RX_TX_NORM_NM \
  11U
  #endif

  #ifndef RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_DISABLE_TX_NM
  #define RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_DISABLE_TX_NM \
  5U
  #endif

  #ifndef RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_DISABLE_TX_NORM
  #define RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_DISABLE_TX_NORM \
  1U
  #endif

  #ifndef RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_DISABLE_TX_NORM_NM
  #define RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_DISABLE_TX_NORM_NM \
  9U
  #endif

  #ifndef RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_TX_NM
  #define RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_TX_NM \
  4U
  #endif

  #ifndef RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_TX_NORM
  #define RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_TX_NORM \
  0U
  #endif

  #ifndef RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_TX_NORM_NM
  #define RTE_MODE_DcmCommunicationControl_DCM_ENABLE_RX_TX_NORM_NM \
  8U
  #endif

  #ifndef RTE_TRANSITION_DcmControlDTCSetting
  #define RTE_TRANSITION_DcmControlDTCSetting \
   255U
  #endif

  #ifndef RTE_MODE_DcmControlDTCSetting_DCM_DISABLEDTCSETTING
  #define RTE_MODE_DcmControlDTCSetting_DCM_DISABLEDTCSETTING \
  1U
  #endif

  #ifndef RTE_MODE_DcmControlDTCSetting_DCM_ENABLEDTCSETTING
  #define RTE_MODE_DcmControlDTCSetting_DCM_ENABLEDTCSETTING \
  0U
  #endif

  #ifndef RTE_TRANSITION_DcmDiagnosticSessionControl
  #define RTE_TRANSITION_DcmDiagnosticSessionControl \
   255U
  #endif

  #ifndef RTE_MODE_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION
  #define RTE_MODE_DcmDiagnosticSessionControl_DCM_DEFAULT_SESSION \
  1U
  #endif

  #ifndef RTE_MODE_DcmDiagnosticSessionControl_DCM_EXTENDED_DIAGNOSTIC_SESSION
  #define RTE_MODE_DcmDiagnosticSessionControl_DCM_EXTENDED_DIAGNOSTIC_SESSION \
  3U
  #endif

  #ifndef RTE_MODE_DcmDiagnosticSessionControl_DCM_PROGRAMMING_SESSION
  #define RTE_MODE_DcmDiagnosticSessionControl_DCM_PROGRAMMING_SESSION \
  2U
  #endif

  #ifndef RTE_TRANSITION_DcmEcuReset
  #define RTE_TRANSITION_DcmEcuReset \
   255U
  #endif

  #ifndef RTE_MODE_DcmEcuReset_DCM_EXECUTE
  #define RTE_MODE_DcmEcuReset_DCM_EXECUTE \
  6U
  #endif

  #ifndef RTE_MODE_DcmEcuReset_DCM_HARD
  #define RTE_MODE_DcmEcuReset_DCM_HARD \
  1U
  #endif

  #ifndef RTE_MODE_DcmEcuReset_DCM_JUMPTOBOOTLOADER
  #define RTE_MODE_DcmEcuReset_DCM_JUMPTOBOOTLOADER \
  4U
  #endif

  #ifndef RTE_MODE_DcmEcuReset_DCM_JUMPTOSYSSUPPLIERBOOTLOADER
  #define RTE_MODE_DcmEcuReset_DCM_JUMPTOSYSSUPPLIERBOOTLOADER \
  5U
  #endif

  #ifndef RTE_MODE_DcmEcuReset_DCM_KEYONOFF
  #define RTE_MODE_DcmEcuReset_DCM_KEYONOFF \
  2U
  #endif

  #ifndef RTE_MODE_DcmEcuReset_DCM_NONE
  #define RTE_MODE_DcmEcuReset_DCM_NONE \
  0U
  #endif

  #ifndef RTE_MODE_DcmEcuReset_DCM_SOFT
  #define RTE_MODE_DcmEcuReset_DCM_SOFT \
  3U
  #endif

  #ifndef RTE_TRANSITION_DcmSecurityAccess
  #define RTE_TRANSITION_DcmSecurityAccess \
   255U
  #endif

  #ifndef RTE_MODE_DcmSecurityAccess_DCM_SEC_LEV_L1
  #define RTE_MODE_DcmSecurityAccess_DCM_SEC_LEV_L1 \
  1U
  #endif

  #ifndef RTE_MODE_DcmSecurityAccess_DCM_SEC_LEV_LOCKED
  #define RTE_MODE_DcmSecurityAccess_DCM_SEC_LEV_LOCKED \
  0U
  #endif

/******************************************************************************/
/*                  Multiple Header Inclusion Protection End                  */
/******************************************************************************/
#endif

/******************************************************************************/
/*                              End of the file                               */
/******************************************************************************/
