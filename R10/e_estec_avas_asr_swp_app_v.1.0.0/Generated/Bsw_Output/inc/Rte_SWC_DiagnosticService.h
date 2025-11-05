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
**  File Name : Rte_SWC_DiagnosticService.h                                   **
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
#ifndef RTE_SWC_DIAGNOSTICSERVICE_H
#define RTE_SWC_DIAGNOSTICSERVICE_H
#ifndef RTE_ALLOW_CROSS_HEADER_INCLUSION
#ifdef RTE_APPLICATION_HEADER_FILE
#error Multiple Application Header Files included.
#endif
#define RTE_APPLICATION_HEADER_FILE
#endif

/******************************************************************************/
/*                              Header Inclusion                              */
/******************************************************************************/
#include "Rte_User.h"
#include "Rte_SWC_DiagnosticService_Type.h"
#include "Rte_Static.h"
#include "Rte_DataHandleType.h"
#include "Rte_Hook.h"
#include "Rte_IntMacros.h"

/******************************************************************************/
/*                Compatibility between C/C++ Languages Start                 */
/******************************************************************************/
#ifdef __cplusplus
extern "C" 
{

#endif

/******************************************************************************/
/*                                Init Macros                                 */
/******************************************************************************/

/******************************************************************************/
/*                          Component Data Structure                          */
/******************************************************************************/
struct Rte_CDS_SWC_DiagnosticService
{
  uint8 Rte_Dummy;
};
/******************************************************************************/
/*               Type Definitions for Component Data Structure                */
/******************************************************************************/
typedef struct Rte_CDS_SWC_DiagnosticService Rte_CDS_SWC_DiagnosticService;

/******************************************************************************/
/*                           Instance Handle Type                             */
/******************************************************************************/
#define RTE_EcucPartition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"
extern CONST(Rte_CDS_SWC_DiagnosticService, RTE_CONST) Rte_Inst_SWC_DiagnosticService;
#define RTE_EcucPartition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
#include "Rte_MemMap.h"

/******************************************************************************/
/*                         Runnable Prototype Mapping                         */
/******************************************************************************/
#ifndef RTE_RUNNABLE_CallbackDCMRequestServices_StartProtocol
#define RTE_RUNNABLE_CallbackDCMRequestServices_StartProtocol AppDcm_StartProtocol
#endif

#ifndef RTE_RUNNABLE_CallbackDCMRequestServices_StopProtocol
#define RTE_RUNNABLE_CallbackDCMRequestServices_StopProtocol AppDcm_StopProtocol
#endif

#ifndef RTE_RUNNABLE_DO_NOT_REMPOVE
#define RTE_RUNNABLE_DO_NOT_REMPOVE AppDcm_Runnable
#endif

#ifndef RTE_RUNNABLE_DataLog_ConditionCheckRead
#define RTE_RUNNABLE_DataLog_ConditionCheckRead DataLog_ConditionCheckRead
#endif

#ifndef RTE_RUNNABLE_DataLog_ReadData
#define RTE_RUNNABLE_DataLog_ReadData DataLog_ReadData
#endif

#ifndef RTE_RUNNABLE_DcmDsdServiceRequestManufacturerNotification0_Confirmation
#define RTE_RUNNABLE_DcmDsdServiceRequestManufacturerNotification0_Confirmation ServiceRequestManufacturerNotification_Confirmation
#endif

#ifndef RTE_RUNNABLE_DcmDsdServiceRequestManufacturerNotification0_Indication
#define RTE_RUNNABLE_DcmDsdServiceRequestManufacturerNotification0_Indication ServiceRequestManufacturerNotification_Indication
#endif

#ifndef RTE_RUNNABLE_DcmDsdServiceRequestSupplierNotification0_Confirmation
#define RTE_RUNNABLE_DcmDsdServiceRequestSupplierNotification0_Confirmation ServiceRequestSupplierNotification_Confirmation
#endif

#ifndef RTE_RUNNABLE_DcmDsdServiceRequestSupplierNotification0_Indication
#define RTE_RUNNABLE_DcmDsdServiceRequestSupplierNotification0_Indication ServiceRequestSupplierNotification_Indication
#endif

#ifndef RTE_RUNNABLE_DiagnosticSessionControlNotification
#define RTE_RUNNABLE_DiagnosticSessionControlNotification AppDcm_DiagnosticSessionControlNotification
#endif

#ifndef RTE_RUNNABLE_L1_CompareKey
#define RTE_RUNNABLE_L1_CompareKey AppDcm_CompareKey_L1
#endif

#ifndef RTE_RUNNABLE_L1_GetSecurityAttemptCounter
#define RTE_RUNNABLE_L1_GetSecurityAttemptCounter AppDcm_GetSecurityAttemptCounter_L1
#endif

#ifndef RTE_RUNNABLE_L1_GetSeed
#define RTE_RUNNABLE_L1_GetSeed AppDcm_GetSeed_L1
#endif

#ifndef RTE_RUNNABLE_L1_SetSecurityAttemptCounter
#define RTE_RUNNABLE_L1_SetSecurityAttemptCounter AppDcm_SetSecurityAttemptCounter_L1
#endif

#ifndef RTE_RUNNABLE_UploadDownloadServices_ProcessRequestDownload
#define RTE_RUNNABLE_UploadDownloadServices_ProcessRequestDownload AppDcm_UploadDownloadServices_ProcessRequestDownload
#endif

#ifndef RTE_RUNNABLE_UploadDownloadServices_ProcessRequestTransferExit
#define RTE_RUNNABLE_UploadDownloadServices_ProcessRequestTransferExit AppDcm_UploadDownloadServices_ProcessRequestTransferExit
#endif

#ifndef RTE_RUNNABLE_UploadDownloadServices_ProcessRequestUpload
#define RTE_RUNNABLE_UploadDownloadServices_ProcessRequestUpload AppDcm_UploadDownloadServices_ProcessRequestUpload
#endif

#ifndef RTE_RUNNABLE_UploadDownloadServices_ProcessTransferDataRead
#define RTE_RUNNABLE_UploadDownloadServices_ProcessTransferDataRead AppDcm_UploadDownloadServices_ProcessTransferDataRead
#endif

#ifndef RTE_RUNNABLE_UploadDownloadServices_ProcessTransferDataWrite
#define RTE_RUNNABLE_UploadDownloadServices_ProcessTransferDataWrite AppDcm_UploadDownloadServices_ProcessTransferDataWrite
#endif

/******************************************************************************/
/*                             Runnable Prototype                             */
/******************************************************************************/
#define SWC_DiagnosticService_START_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) AppDcm_StartProtocol(VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, VAR(uint16, AUTOMATIC) TesterSourceAddress, VAR(uint16, AUTOMATIC) ConnectionId);
#define SWC_DiagnosticService_STOP_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"

#define SWC_DiagnosticService_START_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) AppDcm_StopProtocol(VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, VAR(uint16, AUTOMATIC) TesterSourceAddress, VAR(uint16, AUTOMATIC) ConnectionId);
#define SWC_DiagnosticService_STOP_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"

#define SWC_DiagnosticService_START_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"
FUNC(void, SWC_DiagnosticService_CODE) AppDcm_Runnable(void);
#define SWC_DiagnosticService_STOP_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"

#define SWC_DiagnosticService_START_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) DataLog_ConditionCheckRead(P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode);
#define SWC_DiagnosticService_STOP_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"

#define SWC_DiagnosticService_START_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) DataLog_ReadData(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) Data);
#define SWC_DiagnosticService_STOP_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"

#define SWC_DiagnosticService_START_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) ServiceRequestManufacturerNotification_Confirmation(VAR(uint8, AUTOMATIC) SID, VAR(uint8, AUTOMATIC) ReqType, VAR(uint16, AUTOMATIC) ConnectionId, VAR(Dcm_ConfirmationStatusType, AUTOMATIC) ConfirmationStatus, VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, VAR(uint16, AUTOMATIC) TesterSourceAddress);
#define SWC_DiagnosticService_STOP_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"

#define SWC_DiagnosticService_START_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) ServiceRequestManufacturerNotification_Indication(VAR(uint8, AUTOMATIC) SID, P2CONST(uint8, AUTOMATIC, RTE_APPL_CONST) RequestData, VAR(uint16, AUTOMATIC) DataSize, VAR(uint8, AUTOMATIC) ReqType, VAR(uint16, AUTOMATIC) ConnectionId, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode, VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, VAR(uint16, AUTOMATIC) TesterSourceAddress);
#define SWC_DiagnosticService_STOP_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"

#define SWC_DiagnosticService_START_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) ServiceRequestSupplierNotification_Confirmation(VAR(uint8, AUTOMATIC) SID, VAR(uint8, AUTOMATIC) ReqType, VAR(uint16, AUTOMATIC) ConnectionId, VAR(Dcm_ConfirmationStatusType, AUTOMATIC) ConfirmationStatus, VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, VAR(uint16, AUTOMATIC) TesterSourceAddress);
#define SWC_DiagnosticService_STOP_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"

#define SWC_DiagnosticService_START_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) ServiceRequestSupplierNotification_Indication(VAR(uint8, AUTOMATIC) SID, P2CONST(uint8, AUTOMATIC, RTE_APPL_CONST) RequestData, VAR(uint16, AUTOMATIC) DataSize, VAR(uint8, AUTOMATIC) ReqType, VAR(uint16, AUTOMATIC) ConnectionId, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode, VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, VAR(uint16, AUTOMATIC) TesterSourceAddress);
#define SWC_DiagnosticService_STOP_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"

#define SWC_DiagnosticService_START_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"
FUNC(void, SWC_DiagnosticService_CODE) AppDcm_DiagnosticSessionControlNotification(void);
#define SWC_DiagnosticService_STOP_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"

#define SWC_DiagnosticService_START_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) AppDcm_CompareKey_L1(P2CONST(uint8, AUTOMATIC, RTE_APPL_CONST) Key, VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode);
#define SWC_DiagnosticService_STOP_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"

#define SWC_DiagnosticService_START_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) AppDcm_GetSecurityAttemptCounter_L1(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) AttemptCounter);
#define SWC_DiagnosticService_STOP_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"

#define SWC_DiagnosticService_START_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) AppDcm_GetSeed_L1(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) Seed, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode);
#define SWC_DiagnosticService_STOP_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"

#define SWC_DiagnosticService_START_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) AppDcm_SetSecurityAttemptCounter_L1(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, VAR(uint8, AUTOMATIC) AttemptCounter);
#define SWC_DiagnosticService_STOP_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"

#define SWC_DiagnosticService_START_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) AppDcm_UploadDownloadServices_ProcessRequestDownload(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, VAR(uint8, AUTOMATIC) DataFormatIdentifier, VAR(uint8, AUTOMATIC) MemoryIdentifier, VAR(uint32, AUTOMATIC) MemoryAddress, VAR(uint32, AUTOMATIC) MemorySize, P2VAR(uint32, AUTOMATIC, RTE_APPL_DATA) BlockLength, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode);
#define SWC_DiagnosticService_STOP_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"

#define SWC_DiagnosticService_START_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) AppDcm_UploadDownloadServices_ProcessRequestTransferExit(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode);
#define SWC_DiagnosticService_STOP_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"

#define SWC_DiagnosticService_START_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) AppDcm_UploadDownloadServices_ProcessRequestUpload(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, VAR(uint8, AUTOMATIC) DataFormatIdentifier, VAR(uint8, AUTOMATIC) MemoryIdentifier, VAR(uint32, AUTOMATIC) MemoryAddress, VAR(uint32, AUTOMATIC) MemorySize, P2VAR(uint32, AUTOMATIC, RTE_APPL_DATA) BlockLength, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode);
#define SWC_DiagnosticService_STOP_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"

#define SWC_DiagnosticService_START_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) AppDcm_UploadDownloadServices_ProcessTransferDataRead(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, VAR(uint8, AUTOMATIC) MemoryIdentifier, VAR(uint32, AUTOMATIC) MemoryAddress, VAR(uint32, AUTOMATIC) MemorySize, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) MemoryData, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode);
#define SWC_DiagnosticService_STOP_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"

#define SWC_DiagnosticService_START_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) AppDcm_UploadDownloadServices_ProcessTransferDataWrite(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, VAR(uint8, AUTOMATIC) MemoryIdentifier, VAR(uint32, AUTOMATIC) MemoryAddress, VAR(uint32, AUTOMATIC) MemorySize, P2CONST(uint8, AUTOMATIC, RTE_APPL_CONST) MemoryData, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode);
#define SWC_DiagnosticService_STOP_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"

/******************************************************************************/
/*                              RTE API Mapping                               */
/******************************************************************************/
#ifndef Rte_Call_DCM_Services_GetActiveProtocol
#define Rte_Call_DCM_Services_GetActiveProtocol Rte_Call_SWC_DiagnosticService_DCM_Services_GetActiveProtocol
#endif

#ifndef Rte_Call_DCM_Services_GetSecurityLevel
#define Rte_Call_DCM_Services_GetSecurityLevel Rte_Call_SWC_DiagnosticService_DCM_Services_GetSecurityLevel
#endif

#ifndef Rte_Call_DCM_Services_GetSesCtrlType
#define Rte_Call_DCM_Services_GetSesCtrlType Rte_Call_SWC_DiagnosticService_DCM_Services_GetSesCtrlType
#endif

#ifndef Rte_Call_DCM_Services_ResetToDefaultSession
#define Rte_Call_DCM_Services_ResetToDefaultSession Rte_Call_SWC_DiagnosticService_DCM_Services_ResetToDefaultSession
#endif

#ifndef Rte_Call_HaeHsmRandomGenerate_L1_CsmRandomGenerateConfig_RandomGenerate
#define Rte_Call_HaeHsmRandomGenerate_L1_CsmRandomGenerateConfig_RandomGenerate Rte_Call_SWC_DiagnosticService_HaeHsmRandomGenerate_L1_CsmRandomGenerateConfig_RandomGenerate
#endif

#ifndef Rte_Call_NvMService_DcmSecurityAttemptCounter_L1_GetErrorStatus
#define Rte_Call_NvMService_DcmSecurityAttemptCounter_L1_GetErrorStatus Rte_Call_SWC_DiagnosticService_NvMService_DcmSecurityAttemptCounter_L1_GetErrorStatus
#endif

#ifndef Rte_Call_NvMService_DcmSecurityAttemptCounter_L1_ReadBlock
#define Rte_Call_NvMService_DcmSecurityAttemptCounter_L1_ReadBlock Rte_Call_SWC_DiagnosticService_NvMService_DcmSecurityAttemptCounter_L1_ReadBlock
#endif

#ifndef Rte_Call_NvMService_DcmSecurityAttemptCounter_L1_WriteBlock
#define Rte_Call_NvMService_DcmSecurityAttemptCounter_L1_WriteBlock Rte_Call_SWC_DiagnosticService_NvMService_DcmSecurityAttemptCounter_L1_WriteBlock
#endif

#ifndef Rte_Mode_modeNotificationPort_SessionControl_Dcm_DiagnosticSessionControlModeSwitchInterface
#define Rte_Mode_modeNotificationPort_SessionControl_Dcm_DiagnosticSessionControlModeSwitchInterface Rte_Mode_SWC_DiagnosticService_modeNotificationPort_SessionControl_Dcm_DiagnosticSessionControlModeSwitchInterface
#endif

/******************************************************************************/
/*                             RTE API Prototypes                             */
/******************************************************************************/
#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
extern FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_DiagnosticService_DCM_Services_GetActiveProtocol(P2VAR(Dcm_ProtocolType, AUTOMATIC, RTE_APPL_DATA) ActiveProtocolType, P2VAR(uint16, AUTOMATIC, RTE_APPL_DATA) ConnectionId, P2VAR(uint16, AUTOMATIC, RTE_APPL_DATA) TesterSourceAddress);
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
extern FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_DiagnosticService_DCM_Services_GetSecurityLevel(P2VAR(Dcm_SecLevelType, AUTOMATIC, RTE_APPL_DATA) SecLevel);
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
extern FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_DiagnosticService_DCM_Services_GetSesCtrlType(P2VAR(Dcm_SesCtrlType, AUTOMATIC, RTE_APPL_DATA) SesCtrlType);
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
extern FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_DiagnosticService_DCM_Services_ResetToDefaultSession(void);
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
extern FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_DiagnosticService_HaeHsmRandomGenerate_L1_CsmRandomGenerateConfig_RandomGenerate(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) resultBuffer, P2VAR(uint32, AUTOMATIC, RTE_APPL_DATA) resultLength);
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
extern FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_DiagnosticService_NvMService_DcmSecurityAttemptCounter_L1_GetErrorStatus(P2VAR(NvM_RequestResultType, AUTOMATIC, RTE_APPL_DATA) RequestResultPtr);
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
extern FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_DiagnosticService_NvMService_DcmSecurityAttemptCounter_L1_ReadBlock(VAR(VoidPtr, AUTOMATIC) DstPtr);
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
extern FUNC(Std_ReturnType, RTE_CODE) Rte_Call_SWC_DiagnosticService_NvMService_DcmSecurityAttemptCounter_L1_WriteBlock(VAR(ConstVoidPtr, AUTOMATIC) SrcPtr);
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
extern FUNC(uint8, RTE_CODE) Rte_Mode_SWC_DiagnosticService_modeNotificationPort_SessionControl_Dcm_DiagnosticSessionControlModeSwitchInterface(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode);
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/******************************************************************************/
/*                             Application Errors                             */
/******************************************************************************/
#define RTE_E_UploadDownloadServices_DCM_E_PENDING 10U

#define RTE_E_DataServices_DataLog_E_OK 0U

#define RTE_E_CsmRandomGenerate_HaeHsmRandomGenerate_L9_CSM_E_BUSY 2U

#define RTE_E_NvMService_E_OK 0U

#define RTE_E_CsmRandomGenerate_HaeHsmRandomGenerate_L9_E_OK 0U

#define RTE_E_ServiceRequestNotification_E_OK 0U

#define RTE_E_DCMServices_E_NOT_OK 1U

#define RTE_E_UploadDownloadServices_DCM_E_FORCE_RCRRP 12U

#define RTE_E_CsmRandomGenerate_HaeHsmRandomGenerate_L9_E_NOT_OK 1U

#define RTE_E_NvMService_E_NOT_OK 1U

#define RTE_E_DCMServices_E_OK 0U

#define RTE_E_ServiceRequestNotification_E_NOT_OK 1U

#define RTE_E_UploadDownloadServices_E_OK 0U

#define RTE_E_SecurityAccess_L1_DCM_E_PENDING 10U

#define RTE_E_CsmRandomGenerate_HaeHsmRandomGenerate_L9_CSM_E_ENTROPY_EXHAUSTION 4U

#define RTE_E_SecurityAccess_L1_DCM_E_COMPARE_KEY_FAILED 11U

#define RTE_E_UploadDownloadServices_E_NOT_OK 1U

#define RTE_E_DataServices_DataLog_E_NOT_OK 1U

#define RTE_E_CallbackDCMRequestServices_E_PROTOCOL_NOT_ALLOWED 5U

#define RTE_E_ServiceRequestNotification_E_REQUEST_NOT_ACCEPTED 8U

#define RTE_E_SecurityAccess_L1_E_NOT_OK 1U

#define RTE_E_CallbackDCMRequestServices_E_NOT_OK 1U

#define RTE_E_SecurityAccess_L1_E_OK 0U

#define RTE_E_CallbackDCMRequestServices_E_OK 0U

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

