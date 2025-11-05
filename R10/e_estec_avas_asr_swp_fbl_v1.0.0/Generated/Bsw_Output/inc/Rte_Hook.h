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
**  File Name : Rte_Hook.h                                                    **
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
#ifndef RTE_HOOK_H
#define RTE_HOOK_H

/******************************************************************************/
/*                              Header Inclusion                              */
/******************************************************************************/
#include "Rte_Cfg.h"
#include "Rte_Type.h"
#include "Os.h"

/******************************************************************************/
/*                Compatibility between C/C++ Languages Start                 */
/******************************************************************************/
#ifdef __cplusplus
extern "C" 
{

#endif

#ifndef RTE_VFB_TRACE
#define RTE_VFB_TRACE (FALSE)
#endif /* RTE_VFB_TRACE */

#if defined(Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StartProtocol_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StartProtocol_Return
#endif
#if defined(Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StartProtocol_Return)
#undef Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StartProtocol_Return
extern void Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StartProtocol_Return(VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, VAR(uint16, AUTOMATIC) TesterSourceAddress, VAR(uint16, AUTOMATIC) ConnectionId);
#else
#define Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StartProtocol_Return(ProtocolType, TesterSourceAddress, ConnectionId) ((void)(0))
#endif /* Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StartProtocol_Return */

#if defined(Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StartProtocol_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StartProtocol_Start
#endif
#if defined(Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StartProtocol_Start)
#undef Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StartProtocol_Start
extern void Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StartProtocol_Start(VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, VAR(uint16, AUTOMATIC) TesterSourceAddress, VAR(uint16, AUTOMATIC) ConnectionId);
#else
#define Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StartProtocol_Start(ProtocolType, TesterSourceAddress, ConnectionId) ((void)(0))
#endif /* Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StartProtocol_Start */

#if defined(Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StopProtocol_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StopProtocol_Return
#endif
#if defined(Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StopProtocol_Return)
#undef Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StopProtocol_Return
extern void Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StopProtocol_Return(VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, VAR(uint16, AUTOMATIC) TesterSourceAddress, VAR(uint16, AUTOMATIC) ConnectionId);
#else
#define Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StopProtocol_Return(ProtocolType, TesterSourceAddress, ConnectionId) ((void)(0))
#endif /* Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StopProtocol_Return */

#if defined(Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StopProtocol_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StopProtocol_Start
#endif
#if defined(Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StopProtocol_Start)
#undef Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StopProtocol_Start
extern void Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StopProtocol_Start(VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, VAR(uint16, AUTOMATIC) TesterSourceAddress, VAR(uint16, AUTOMATIC) ConnectionId);
#else
#define Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StopProtocol_Start(ProtocolType, TesterSourceAddress, ConnectionId) ((void)(0))
#endif /* Rte_CallHook_Dcm_CallbackDCMRequestServices_ECU1_StopProtocol_Start */

#if defined(Rte_CallHook_Dcm_DataServices_Data_FF00H_ConditionCheckRead_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_DataServices_Data_FF00H_ConditionCheckRead_Return
#endif
#if defined(Rte_CallHook_Dcm_DataServices_Data_FF00H_ConditionCheckRead_Return)
#undef Rte_CallHook_Dcm_DataServices_Data_FF00H_ConditionCheckRead_Return
extern void Rte_CallHook_Dcm_DataServices_Data_FF00H_ConditionCheckRead_Return(P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode);
#else
#define Rte_CallHook_Dcm_DataServices_Data_FF00H_ConditionCheckRead_Return(ErrorCode) ((void)(0))
#endif /* Rte_CallHook_Dcm_DataServices_Data_FF00H_ConditionCheckRead_Return */

#if defined(Rte_CallHook_Dcm_DataServices_Data_FF00H_ConditionCheckRead_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_DataServices_Data_FF00H_ConditionCheckRead_Start
#endif
#if defined(Rte_CallHook_Dcm_DataServices_Data_FF00H_ConditionCheckRead_Start)
#undef Rte_CallHook_Dcm_DataServices_Data_FF00H_ConditionCheckRead_Start
extern void Rte_CallHook_Dcm_DataServices_Data_FF00H_ConditionCheckRead_Start(P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode);
#else
#define Rte_CallHook_Dcm_DataServices_Data_FF00H_ConditionCheckRead_Start(ErrorCode) ((void)(0))
#endif /* Rte_CallHook_Dcm_DataServices_Data_FF00H_ConditionCheckRead_Start */

#if defined(Rte_CallHook_Dcm_DataServices_Data_FF00H_ReadData_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_DataServices_Data_FF00H_ReadData_Return
#endif
#if defined(Rte_CallHook_Dcm_DataServices_Data_FF00H_ReadData_Return)
#undef Rte_CallHook_Dcm_DataServices_Data_FF00H_ReadData_Return
extern void Rte_CallHook_Dcm_DataServices_Data_FF00H_ReadData_Return(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) Data);
#else
#define Rte_CallHook_Dcm_DataServices_Data_FF00H_ReadData_Return(Data) ((void)(0))
#endif /* Rte_CallHook_Dcm_DataServices_Data_FF00H_ReadData_Return */

#if defined(Rte_CallHook_Dcm_DataServices_Data_FF00H_ReadData_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_DataServices_Data_FF00H_ReadData_Start
#endif
#if defined(Rte_CallHook_Dcm_DataServices_Data_FF00H_ReadData_Start)
#undef Rte_CallHook_Dcm_DataServices_Data_FF00H_ReadData_Start
extern void Rte_CallHook_Dcm_DataServices_Data_FF00H_ReadData_Start(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) Data);
#else
#define Rte_CallHook_Dcm_DataServices_Data_FF00H_ReadData_Start(Data) ((void)(0))
#endif /* Rte_CallHook_Dcm_DataServices_Data_FF00H_ReadData_Start */

#if defined(Rte_CallHook_Dcm_DataServices_Data_FF00H_WriteData_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_DataServices_Data_FF00H_WriteData_Return
#endif
#if defined(Rte_CallHook_Dcm_DataServices_Data_FF00H_WriteData_Return)
#undef Rte_CallHook_Dcm_DataServices_Data_FF00H_WriteData_Return
extern void Rte_CallHook_Dcm_DataServices_Data_FF00H_WriteData_Return(P2CONST(uint8, AUTOMATIC, RTE_APPL_CONST) Data, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode);
#else
#define Rte_CallHook_Dcm_DataServices_Data_FF00H_WriteData_Return(Data, ErrorCode) ((void)(0))
#endif /* Rte_CallHook_Dcm_DataServices_Data_FF00H_WriteData_Return */

#if defined(Rte_CallHook_Dcm_DataServices_Data_FF00H_WriteData_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_DataServices_Data_FF00H_WriteData_Start
#endif
#if defined(Rte_CallHook_Dcm_DataServices_Data_FF00H_WriteData_Start)
#undef Rte_CallHook_Dcm_DataServices_Data_FF00H_WriteData_Start
extern void Rte_CallHook_Dcm_DataServices_Data_FF00H_WriteData_Start(P2CONST(uint8, AUTOMATIC, RTE_APPL_CONST) Data, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode);
#else
#define Rte_CallHook_Dcm_DataServices_Data_FF00H_WriteData_Start(Data, ErrorCode) ((void)(0))
#endif /* Rte_CallHook_Dcm_DataServices_Data_FF00H_WriteData_Start */

#if defined(Rte_CallHook_Dcm_SecurityAccess_L1_CompareKey_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_SecurityAccess_L1_CompareKey_Return
#endif
#if defined(Rte_CallHook_Dcm_SecurityAccess_L1_CompareKey_Return)
#undef Rte_CallHook_Dcm_SecurityAccess_L1_CompareKey_Return
extern void Rte_CallHook_Dcm_SecurityAccess_L1_CompareKey_Return(P2CONST(uint8, AUTOMATIC, RTE_APPL_CONST) Key, VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode);
#else
#define Rte_CallHook_Dcm_SecurityAccess_L1_CompareKey_Return(Key, OpStatus, ErrorCode) ((void)(0))
#endif /* Rte_CallHook_Dcm_SecurityAccess_L1_CompareKey_Return */

#if defined(Rte_CallHook_Dcm_SecurityAccess_L1_CompareKey_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_SecurityAccess_L1_CompareKey_Start
#endif
#if defined(Rte_CallHook_Dcm_SecurityAccess_L1_CompareKey_Start)
#undef Rte_CallHook_Dcm_SecurityAccess_L1_CompareKey_Start
extern void Rte_CallHook_Dcm_SecurityAccess_L1_CompareKey_Start(P2CONST(uint8, AUTOMATIC, RTE_APPL_CONST) Key, VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode);
#else
#define Rte_CallHook_Dcm_SecurityAccess_L1_CompareKey_Start(Key, OpStatus, ErrorCode) ((void)(0))
#endif /* Rte_CallHook_Dcm_SecurityAccess_L1_CompareKey_Start */

#if defined(Rte_CallHook_Dcm_SecurityAccess_L1_GetSecurityAttemptCounter_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_SecurityAccess_L1_GetSecurityAttemptCounter_Return
#endif
#if defined(Rte_CallHook_Dcm_SecurityAccess_L1_GetSecurityAttemptCounter_Return)
#undef Rte_CallHook_Dcm_SecurityAccess_L1_GetSecurityAttemptCounter_Return
extern void Rte_CallHook_Dcm_SecurityAccess_L1_GetSecurityAttemptCounter_Return(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) AttemptCounter);
#else
#define Rte_CallHook_Dcm_SecurityAccess_L1_GetSecurityAttemptCounter_Return(OpStatus, AttemptCounter) ((void)(0))
#endif /* Rte_CallHook_Dcm_SecurityAccess_L1_GetSecurityAttemptCounter_Return */

#if defined(Rte_CallHook_Dcm_SecurityAccess_L1_GetSecurityAttemptCounter_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_SecurityAccess_L1_GetSecurityAttemptCounter_Start
#endif
#if defined(Rte_CallHook_Dcm_SecurityAccess_L1_GetSecurityAttemptCounter_Start)
#undef Rte_CallHook_Dcm_SecurityAccess_L1_GetSecurityAttemptCounter_Start
extern void Rte_CallHook_Dcm_SecurityAccess_L1_GetSecurityAttemptCounter_Start(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) AttemptCounter);
#else
#define Rte_CallHook_Dcm_SecurityAccess_L1_GetSecurityAttemptCounter_Start(OpStatus, AttemptCounter) ((void)(0))
#endif /* Rte_CallHook_Dcm_SecurityAccess_L1_GetSecurityAttemptCounter_Start */

#if defined(Rte_CallHook_Dcm_SecurityAccess_L1_GetSeed_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_SecurityAccess_L1_GetSeed_Return
#endif
#if defined(Rte_CallHook_Dcm_SecurityAccess_L1_GetSeed_Return)
#undef Rte_CallHook_Dcm_SecurityAccess_L1_GetSeed_Return
extern void Rte_CallHook_Dcm_SecurityAccess_L1_GetSeed_Return(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) Seed, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode);
#else
#define Rte_CallHook_Dcm_SecurityAccess_L1_GetSeed_Return(OpStatus, Seed, ErrorCode) ((void)(0))
#endif /* Rte_CallHook_Dcm_SecurityAccess_L1_GetSeed_Return */

#if defined(Rte_CallHook_Dcm_SecurityAccess_L1_GetSeed_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_SecurityAccess_L1_GetSeed_Start
#endif
#if defined(Rte_CallHook_Dcm_SecurityAccess_L1_GetSeed_Start)
#undef Rte_CallHook_Dcm_SecurityAccess_L1_GetSeed_Start
extern void Rte_CallHook_Dcm_SecurityAccess_L1_GetSeed_Start(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) Seed, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode);
#else
#define Rte_CallHook_Dcm_SecurityAccess_L1_GetSeed_Start(OpStatus, Seed, ErrorCode) ((void)(0))
#endif /* Rte_CallHook_Dcm_SecurityAccess_L1_GetSeed_Start */

#if defined(Rte_CallHook_Dcm_SecurityAccess_L1_SetSecurityAttemptCounter_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_SecurityAccess_L1_SetSecurityAttemptCounter_Return
#endif
#if defined(Rte_CallHook_Dcm_SecurityAccess_L1_SetSecurityAttemptCounter_Return)
#undef Rte_CallHook_Dcm_SecurityAccess_L1_SetSecurityAttemptCounter_Return
extern void Rte_CallHook_Dcm_SecurityAccess_L1_SetSecurityAttemptCounter_Return(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, VAR(uint8, AUTOMATIC) AttemptCounter);
#else
#define Rte_CallHook_Dcm_SecurityAccess_L1_SetSecurityAttemptCounter_Return(OpStatus, AttemptCounter) ((void)(0))
#endif /* Rte_CallHook_Dcm_SecurityAccess_L1_SetSecurityAttemptCounter_Return */

#if defined(Rte_CallHook_Dcm_SecurityAccess_L1_SetSecurityAttemptCounter_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_SecurityAccess_L1_SetSecurityAttemptCounter_Start
#endif
#if defined(Rte_CallHook_Dcm_SecurityAccess_L1_SetSecurityAttemptCounter_Start)
#undef Rte_CallHook_Dcm_SecurityAccess_L1_SetSecurityAttemptCounter_Start
extern void Rte_CallHook_Dcm_SecurityAccess_L1_SetSecurityAttemptCounter_Start(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, VAR(uint8, AUTOMATIC) AttemptCounter);
#else
#define Rte_CallHook_Dcm_SecurityAccess_L1_SetSecurityAttemptCounter_Start(OpStatus, AttemptCounter) ((void)(0))
#endif /* Rte_CallHook_Dcm_SecurityAccess_L1_SetSecurityAttemptCounter_Start */

#if defined(Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Confirmation_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Confirmation_Return
#endif
#if defined(Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Confirmation_Return)
#undef Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Confirmation_Return
extern void Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Confirmation_Return(VAR(uint8, AUTOMATIC) SID, VAR(uint8, AUTOMATIC) ReqType, VAR(uint16, AUTOMATIC) ConnectionId, VAR(Dcm_ConfirmationStatusType, AUTOMATIC) ConfirmationStatus, VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, VAR(uint16, AUTOMATIC) TesterSourceAddress);
#else
#define Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Confirmation_Return(SID, ReqType, ConnectionId, ConfirmationStatus, ProtocolType, TesterSourceAddress) ((void)(0))
#endif /* Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Confirmation_Return */

#if defined(Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Confirmation_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Confirmation_Start
#endif
#if defined(Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Confirmation_Start)
#undef Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Confirmation_Start
extern void Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Confirmation_Start(VAR(uint8, AUTOMATIC) SID, VAR(uint8, AUTOMATIC) ReqType, VAR(uint16, AUTOMATIC) ConnectionId, VAR(Dcm_ConfirmationStatusType, AUTOMATIC) ConfirmationStatus, VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, VAR(uint16, AUTOMATIC) TesterSourceAddress);
#else
#define Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Confirmation_Start(SID, ReqType, ConnectionId, ConfirmationStatus, ProtocolType, TesterSourceAddress) ((void)(0))
#endif /* Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Confirmation_Start */

#if defined(Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Indication_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Indication_Return
#endif
#if defined(Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Indication_Return)
#undef Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Indication_Return
extern void Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Indication_Return(VAR(uint8, AUTOMATIC) SID, P2CONST(uint8, AUTOMATIC, RTE_APPL_CONST) RequestData, VAR(uint16, AUTOMATIC) DataSize, VAR(uint8, AUTOMATIC) ReqType, VAR(uint16, AUTOMATIC) ConnectionId, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode, VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, VAR(uint16, AUTOMATIC) TesterSourceAddress);
#else
#define Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Indication_Return(SID, RequestData, DataSize, ReqType, ConnectionId, ErrorCode, ProtocolType, TesterSourceAddress) ((void)(0))
#endif /* Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Indication_Return */

#if defined(Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Indication_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Indication_Start
#endif
#if defined(Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Indication_Start)
#undef Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Indication_Start
extern void Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Indication_Start(VAR(uint8, AUTOMATIC) SID, P2CONST(uint8, AUTOMATIC, RTE_APPL_CONST) RequestData, VAR(uint16, AUTOMATIC) DataSize, VAR(uint8, AUTOMATIC) ReqType, VAR(uint16, AUTOMATIC) ConnectionId, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode, VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, VAR(uint16, AUTOMATIC) TesterSourceAddress);
#else
#define Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Indication_Start(SID, RequestData, DataSize, ReqType, ConnectionId, ErrorCode, ProtocolType, TesterSourceAddress) ((void)(0))
#endif /* Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification0_Indication_Start */

#if defined(Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Confirmation_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Confirmation_Return
#endif
#if defined(Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Confirmation_Return)
#undef Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Confirmation_Return
extern void Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Confirmation_Return(VAR(uint8, AUTOMATIC) SID, VAR(uint8, AUTOMATIC) ReqType, VAR(uint16, AUTOMATIC) ConnectionId, VAR(Dcm_ConfirmationStatusType, AUTOMATIC) ConfirmationStatus, VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, VAR(uint16, AUTOMATIC) TesterSourceAddress);
#else
#define Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Confirmation_Return(SID, ReqType, ConnectionId, ConfirmationStatus, ProtocolType, TesterSourceAddress) ((void)(0))
#endif /* Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Confirmation_Return */

#if defined(Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Confirmation_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Confirmation_Start
#endif
#if defined(Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Confirmation_Start)
#undef Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Confirmation_Start
extern void Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Confirmation_Start(VAR(uint8, AUTOMATIC) SID, VAR(uint8, AUTOMATIC) ReqType, VAR(uint16, AUTOMATIC) ConnectionId, VAR(Dcm_ConfirmationStatusType, AUTOMATIC) ConfirmationStatus, VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, VAR(uint16, AUTOMATIC) TesterSourceAddress);
#else
#define Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Confirmation_Start(SID, ReqType, ConnectionId, ConfirmationStatus, ProtocolType, TesterSourceAddress) ((void)(0))
#endif /* Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Confirmation_Start */

#if defined(Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Indication_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Indication_Return
#endif
#if defined(Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Indication_Return)
#undef Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Indication_Return
extern void Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Indication_Return(VAR(uint8, AUTOMATIC) SID, P2CONST(uint8, AUTOMATIC, RTE_APPL_CONST) RequestData, VAR(uint16, AUTOMATIC) DataSize, VAR(uint8, AUTOMATIC) ReqType, VAR(uint16, AUTOMATIC) ConnectionId, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode, VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, VAR(uint16, AUTOMATIC) TesterSourceAddress);
#else
#define Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Indication_Return(SID, RequestData, DataSize, ReqType, ConnectionId, ErrorCode, ProtocolType, TesterSourceAddress) ((void)(0))
#endif /* Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Indication_Return */

#if defined(Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Indication_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Indication_Start
#endif
#if defined(Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Indication_Start)
#undef Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Indication_Start
extern void Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Indication_Start(VAR(uint8, AUTOMATIC) SID, P2CONST(uint8, AUTOMATIC, RTE_APPL_CONST) RequestData, VAR(uint16, AUTOMATIC) DataSize, VAR(uint8, AUTOMATIC) ReqType, VAR(uint16, AUTOMATIC) ConnectionId, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode, VAR(Dcm_ProtocolType, AUTOMATIC) ProtocolType, VAR(uint16, AUTOMATIC) TesterSourceAddress);
#else
#define Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Indication_Start(SID, RequestData, DataSize, ReqType, ConnectionId, ErrorCode, ProtocolType, TesterSourceAddress) ((void)(0))
#endif /* Rte_CallHook_Dcm_ServiceRequestSupplierNotification_DcmDsdServiceRequestSupplierNotification1_Indication_Start */

#if defined(Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestDownload_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestDownload_Return
#endif
#if defined(Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestDownload_Return)
#undef Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestDownload_Return
extern void Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestDownload_Return(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, VAR(uint8, AUTOMATIC) DataFormatIdentifier, VAR(uint8, AUTOMATIC) MemoryIdentifier, VAR(uint32, AUTOMATIC) MemoryAddress, VAR(uint32, AUTOMATIC) MemorySize, P2VAR(uint32, AUTOMATIC, RTE_APPL_DATA) BlockLength, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode);
#else
#define Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestDownload_Return(OpStatus, DataFormatIdentifier, MemoryIdentifier, MemoryAddress, MemorySize, BlockLength, ErrorCode) ((void)(0))
#endif /* Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestDownload_Return */

#if defined(Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestDownload_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestDownload_Start
#endif
#if defined(Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestDownload_Start)
#undef Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestDownload_Start
extern void Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestDownload_Start(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, VAR(uint8, AUTOMATIC) DataFormatIdentifier, VAR(uint8, AUTOMATIC) MemoryIdentifier, VAR(uint32, AUTOMATIC) MemoryAddress, VAR(uint32, AUTOMATIC) MemorySize, P2VAR(uint32, AUTOMATIC, RTE_APPL_DATA) BlockLength, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode);
#else
#define Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestDownload_Start(OpStatus, DataFormatIdentifier, MemoryIdentifier, MemoryAddress, MemorySize, BlockLength, ErrorCode) ((void)(0))
#endif /* Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestDownload_Start */

#if defined(Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestTransferExit_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestTransferExit_Return
#endif
#if defined(Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestTransferExit_Return)
#undef Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestTransferExit_Return
extern void Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestTransferExit_Return(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode);
#else
#define Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestTransferExit_Return(OpStatus, ErrorCode) ((void)(0))
#endif /* Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestTransferExit_Return */

#if defined(Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestTransferExit_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestTransferExit_Start
#endif
#if defined(Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestTransferExit_Start)
#undef Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestTransferExit_Start
extern void Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestTransferExit_Start(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode);
#else
#define Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestTransferExit_Start(OpStatus, ErrorCode) ((void)(0))
#endif /* Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestTransferExit_Start */

#if defined(Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestUpload_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestUpload_Return
#endif
#if defined(Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestUpload_Return)
#undef Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestUpload_Return
extern void Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestUpload_Return(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, VAR(uint8, AUTOMATIC) DataFormatIdentifier, VAR(uint8, AUTOMATIC) MemoryIdentifier, VAR(uint32, AUTOMATIC) MemoryAddress, VAR(uint32, AUTOMATIC) MemorySize, P2VAR(uint32, AUTOMATIC, RTE_APPL_DATA) BlockLength, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode);
#else
#define Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestUpload_Return(OpStatus, DataFormatIdentifier, MemoryIdentifier, MemoryAddress, MemorySize, BlockLength, ErrorCode) ((void)(0))
#endif /* Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestUpload_Return */

#if defined(Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestUpload_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestUpload_Start
#endif
#if defined(Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestUpload_Start)
#undef Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestUpload_Start
extern void Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestUpload_Start(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, VAR(uint8, AUTOMATIC) DataFormatIdentifier, VAR(uint8, AUTOMATIC) MemoryIdentifier, VAR(uint32, AUTOMATIC) MemoryAddress, VAR(uint32, AUTOMATIC) MemorySize, P2VAR(uint32, AUTOMATIC, RTE_APPL_DATA) BlockLength, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode);
#else
#define Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestUpload_Start(OpStatus, DataFormatIdentifier, MemoryIdentifier, MemoryAddress, MemorySize, BlockLength, ErrorCode) ((void)(0))
#endif /* Rte_CallHook_Dcm_UploadDownloadServices_ProcessRequestUpload_Start */

#if defined(Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataRead_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataRead_Return
#endif
#if defined(Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataRead_Return)
#undef Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataRead_Return
extern void Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataRead_Return(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, VAR(uint8, AUTOMATIC) MemoryIdentifier, VAR(uint32, AUTOMATIC) MemoryAddress, VAR(uint32, AUTOMATIC) MemorySize, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) MemoryData, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode);
#else
#define Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataRead_Return(OpStatus, MemoryIdentifier, MemoryAddress, MemorySize, MemoryData, ErrorCode) ((void)(0))
#endif /* Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataRead_Return */

#if defined(Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataRead_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataRead_Start
#endif
#if defined(Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataRead_Start)
#undef Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataRead_Start
extern void Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataRead_Start(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, VAR(uint8, AUTOMATIC) MemoryIdentifier, VAR(uint32, AUTOMATIC) MemoryAddress, VAR(uint32, AUTOMATIC) MemorySize, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) MemoryData, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode);
#else
#define Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataRead_Start(OpStatus, MemoryIdentifier, MemoryAddress, MemorySize, MemoryData, ErrorCode) ((void)(0))
#endif /* Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataRead_Start */

#if defined(Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataWrite_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataWrite_Return
#endif
#if defined(Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataWrite_Return)
#undef Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataWrite_Return
extern void Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataWrite_Return(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, VAR(uint8, AUTOMATIC) MemoryIdentifier, VAR(uint32, AUTOMATIC) MemoryAddress, VAR(uint32, AUTOMATIC) MemorySize, P2CONST(uint8, AUTOMATIC, RTE_APPL_CONST) MemoryData, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode);
#else
#define Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataWrite_Return(OpStatus, MemoryIdentifier, MemoryAddress, MemorySize, MemoryData, ErrorCode) ((void)(0))
#endif /* Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataWrite_Return */

#if defined(Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataWrite_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataWrite_Start
#endif
#if defined(Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataWrite_Start)
#undef Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataWrite_Start
extern void Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataWrite_Start(VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus, VAR(uint8, AUTOMATIC) MemoryIdentifier, VAR(uint32, AUTOMATIC) MemoryAddress, VAR(uint32, AUTOMATIC) MemorySize, P2CONST(uint8, AUTOMATIC, RTE_APPL_CONST) MemoryData, P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode);
#else
#define Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataWrite_Start(OpStatus, MemoryIdentifier, MemoryAddress, MemorySize, MemoryData, ErrorCode) ((void)(0))
#endif /* Rte_CallHook_Dcm_UploadDownloadServices_ProcessTransferDataWrite_Start */

#if defined(Rte_CallHook_Fota_Fota_StateRequest_RequestReset_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Fota_Fota_StateRequest_RequestReset_Return
#endif
#if defined(Rte_CallHook_Fota_Fota_StateRequest_RequestReset_Return)
#undef Rte_CallHook_Fota_Fota_StateRequest_RequestReset_Return
extern void Rte_CallHook_Fota_Fota_StateRequest_RequestReset_Return(VAR(EcuM_UserType, AUTOMATIC) user);
#else
#define Rte_CallHook_Fota_Fota_StateRequest_RequestReset_Return(user) ((void)(0))
#endif /* Rte_CallHook_Fota_Fota_StateRequest_RequestReset_Return */

#if defined(Rte_CallHook_Fota_Fota_StateRequest_RequestReset_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_Fota_Fota_StateRequest_RequestReset_Start
#endif
#if defined(Rte_CallHook_Fota_Fota_StateRequest_RequestReset_Start)
#undef Rte_CallHook_Fota_Fota_StateRequest_RequestReset_Start
extern void Rte_CallHook_Fota_Fota_StateRequest_RequestReset_Start(VAR(EcuM_UserType, AUTOMATIC) user);
#else
#define Rte_CallHook_Fota_Fota_StateRequest_RequestReset_Start(user) ((void)(0))
#endif /* Rte_CallHook_Fota_Fota_StateRequest_RequestReset_Start */

#if defined(Rte_CallHook_KeyM_KeyMCryptoKeyNotification_CryptoKeyUpdateCallbackNotification_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_KeyM_KeyMCryptoKeyNotification_CryptoKeyUpdateCallbackNotification_Return
#endif
#if defined(Rte_CallHook_KeyM_KeyMCryptoKeyNotification_CryptoKeyUpdateCallbackNotification_Return)
#undef Rte_CallHook_KeyM_KeyMCryptoKeyNotification_CryptoKeyUpdateCallbackNotification_Return
extern void Rte_CallHook_KeyM_KeyMCryptoKeyNotification_CryptoKeyUpdateCallbackNotification_Return(VAR(KeyM_ResultType, AUTOMATIC) Result, VAR(uint16, AUTOMATIC) ResponseDataLength, VAR(KeyM_CryptoKeyDataType, AUTOMATIC) ResponseData);
#else
#define Rte_CallHook_KeyM_KeyMCryptoKeyNotification_CryptoKeyUpdateCallbackNotification_Return(Result, ResponseDataLength, ResponseData) ((void)(0))
#endif /* Rte_CallHook_KeyM_KeyMCryptoKeyNotification_CryptoKeyUpdateCallbackNotification_Return */

#if defined(Rte_CallHook_KeyM_KeyMCryptoKeyNotification_CryptoKeyUpdateCallbackNotification_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_KeyM_KeyMCryptoKeyNotification_CryptoKeyUpdateCallbackNotification_Start
#endif
#if defined(Rte_CallHook_KeyM_KeyMCryptoKeyNotification_CryptoKeyUpdateCallbackNotification_Start)
#undef Rte_CallHook_KeyM_KeyMCryptoKeyNotification_CryptoKeyUpdateCallbackNotification_Start
extern void Rte_CallHook_KeyM_KeyMCryptoKeyNotification_CryptoKeyUpdateCallbackNotification_Start(VAR(KeyM_ResultType, AUTOMATIC) Result, VAR(uint16, AUTOMATIC) ResponseDataLength, VAR(KeyM_CryptoKeyDataType, AUTOMATIC) ResponseData);
#else
#define Rte_CallHook_KeyM_KeyMCryptoKeyNotification_CryptoKeyUpdateCallbackNotification_Start(Result, ResponseDataLength, ResponseData) ((void)(0))
#endif /* Rte_CallHook_KeyM_KeyMCryptoKeyNotification_CryptoKeyUpdateCallbackNotification_Start */

#if defined(Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleasePOST_RUN_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleasePOST_RUN_Return
#endif
#if defined(Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleasePOST_RUN_Return)
#undef Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleasePOST_RUN_Return
extern void Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleasePOST_RUN_Return(VAR(EcuM_UserType, AUTOMATIC) user);
#else
#define Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleasePOST_RUN_Return(user) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleasePOST_RUN_Return */

#if defined(Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleasePOST_RUN_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleasePOST_RUN_Start
#endif
#if defined(Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleasePOST_RUN_Start)
#undef Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleasePOST_RUN_Start
extern void Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleasePOST_RUN_Start(VAR(EcuM_UserType, AUTOMATIC) user);
#else
#define Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleasePOST_RUN_Start(user) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleasePOST_RUN_Start */

#if defined(Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleaseRUN_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleaseRUN_Return
#endif
#if defined(Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleaseRUN_Return)
#undef Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleaseRUN_Return
extern void Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleaseRUN_Return(VAR(EcuM_UserType, AUTOMATIC) user);
#else
#define Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleaseRUN_Return(user) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleaseRUN_Return */

#if defined(Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleaseRUN_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleaseRUN_Start
#endif
#if defined(Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleaseRUN_Start)
#undef Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleaseRUN_Start
extern void Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleaseRUN_Start(VAR(EcuM_UserType, AUTOMATIC) user);
#else
#define Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleaseRUN_Start(user) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_clientPort_StateRequest_ReleaseRUN_Start */

#if defined(Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestOff_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestOff_Return
#endif
#if defined(Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestOff_Return)
#undef Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestOff_Return
extern void Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestOff_Return(VAR(EcuM_UserType, AUTOMATIC) user);
#else
#define Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestOff_Return(user) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestOff_Return */

#if defined(Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestOff_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestOff_Start
#endif
#if defined(Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestOff_Start)
#undef Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestOff_Start
extern void Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestOff_Start(VAR(EcuM_UserType, AUTOMATIC) user);
#else
#define Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestOff_Start(user) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestOff_Start */

#if defined(Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestPOST_RUN_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestPOST_RUN_Return
#endif
#if defined(Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestPOST_RUN_Return)
#undef Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestPOST_RUN_Return
extern void Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestPOST_RUN_Return(VAR(EcuM_UserType, AUTOMATIC) user);
#else
#define Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestPOST_RUN_Return(user) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestPOST_RUN_Return */

#if defined(Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestPOST_RUN_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestPOST_RUN_Start
#endif
#if defined(Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestPOST_RUN_Start)
#undef Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestPOST_RUN_Start
extern void Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestPOST_RUN_Start(VAR(EcuM_UserType, AUTOMATIC) user);
#else
#define Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestPOST_RUN_Start(user) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestPOST_RUN_Start */

#if defined(Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestRUN_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestRUN_Return
#endif
#if defined(Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestRUN_Return)
#undef Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestRUN_Return
extern void Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestRUN_Return(VAR(EcuM_UserType, AUTOMATIC) user);
#else
#define Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestRUN_Return(user) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestRUN_Return */

#if defined(Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestRUN_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestRUN_Start
#endif
#if defined(Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestRUN_Start)
#undef Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestRUN_Start
extern void Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestRUN_Start(VAR(EcuM_UserType, AUTOMATIC) user);
#else
#define Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestRUN_Start(user) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestRUN_Start */

#if defined(Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestReset_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestReset_Return
#endif
#if defined(Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestReset_Return)
#undef Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestReset_Return
extern void Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestReset_Return(VAR(EcuM_UserType, AUTOMATIC) user);
#else
#define Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestReset_Return(user) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestReset_Return */

#if defined(Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestReset_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestReset_Start
#endif
#if defined(Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestReset_Start)
#undef Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestReset_Start
extern void Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestReset_Start(VAR(EcuM_UserType, AUTOMATIC) user);
#else
#define Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestReset_Start(user) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestReset_Start */

#if defined(Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestSleep_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestSleep_Return
#endif
#if defined(Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestSleep_Return)
#undef Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestSleep_Return
extern void Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestSleep_Return(VAR(EcuM_UserType, AUTOMATIC) user, P2VAR(uint32, AUTOMATIC, RTE_APPL_DATA) sleepCondition);
#else
#define Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestSleep_Return(user, sleepCondition) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestSleep_Return */

#if defined(Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestSleep_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestSleep_Start
#endif
#if defined(Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestSleep_Start)
#undef Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestSleep_Start
extern void Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestSleep_Start(VAR(EcuM_UserType, AUTOMATIC) user, P2VAR(uint32, AUTOMATIC, RTE_APPL_DATA) sleepCondition);
#else
#define Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestSleep_Start(user, sleepCondition) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_clientPort_StateRequest_RequestSleep_Start */

#if defined(Rte_CallHook_SWC_AppMode_requirePort_BootTarget_GetBootTarget_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_requirePort_BootTarget_GetBootTarget_Return
#endif
#if defined(Rte_CallHook_SWC_AppMode_requirePort_BootTarget_GetBootTarget_Return)
#undef Rte_CallHook_SWC_AppMode_requirePort_BootTarget_GetBootTarget_Return
extern void Rte_CallHook_SWC_AppMode_requirePort_BootTarget_GetBootTarget_Return(P2VAR(EcuM_BootTargetType, AUTOMATIC, RTE_APPL_DATA) target);
#else
#define Rte_CallHook_SWC_AppMode_requirePort_BootTarget_GetBootTarget_Return(target) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_requirePort_BootTarget_GetBootTarget_Return */

#if defined(Rte_CallHook_SWC_AppMode_requirePort_BootTarget_GetBootTarget_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_requirePort_BootTarget_GetBootTarget_Start
#endif
#if defined(Rte_CallHook_SWC_AppMode_requirePort_BootTarget_GetBootTarget_Start)
#undef Rte_CallHook_SWC_AppMode_requirePort_BootTarget_GetBootTarget_Start
extern void Rte_CallHook_SWC_AppMode_requirePort_BootTarget_GetBootTarget_Start(P2VAR(EcuM_BootTargetType, AUTOMATIC, RTE_APPL_DATA) target);
#else
#define Rte_CallHook_SWC_AppMode_requirePort_BootTarget_GetBootTarget_Start(target) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_requirePort_BootTarget_GetBootTarget_Start */

#if defined(Rte_CallHook_SWC_AppMode_requirePort_BootTarget_SelectBootTarget_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_requirePort_BootTarget_SelectBootTarget_Return
#endif
#if defined(Rte_CallHook_SWC_AppMode_requirePort_BootTarget_SelectBootTarget_Return)
#undef Rte_CallHook_SWC_AppMode_requirePort_BootTarget_SelectBootTarget_Return
extern void Rte_CallHook_SWC_AppMode_requirePort_BootTarget_SelectBootTarget_Return(VAR(EcuM_BootTargetType, AUTOMATIC) target);
#else
#define Rte_CallHook_SWC_AppMode_requirePort_BootTarget_SelectBootTarget_Return(target) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_requirePort_BootTarget_SelectBootTarget_Return */

#if defined(Rte_CallHook_SWC_AppMode_requirePort_BootTarget_SelectBootTarget_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_requirePort_BootTarget_SelectBootTarget_Start
#endif
#if defined(Rte_CallHook_SWC_AppMode_requirePort_BootTarget_SelectBootTarget_Start)
#undef Rte_CallHook_SWC_AppMode_requirePort_BootTarget_SelectBootTarget_Start
extern void Rte_CallHook_SWC_AppMode_requirePort_BootTarget_SelectBootTarget_Start(VAR(EcuM_BootTargetType, AUTOMATIC) target);
#else
#define Rte_CallHook_SWC_AppMode_requirePort_BootTarget_SelectBootTarget_Start(target) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_requirePort_BootTarget_SelectBootTarget_Start */

#if defined(Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetCurrentComMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetCurrentComMode_Return
#endif
#if defined(Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetCurrentComMode_Return)
#undef Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetCurrentComMode_Return
extern void Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetCurrentComMode_Return(P2VAR(ComM_ModeType, AUTOMATIC, RTE_APPL_DATA) ComMode);
#else
#define Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetCurrentComMode_Return(ComMode) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetCurrentComMode_Return */

#if defined(Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetCurrentComMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetCurrentComMode_Start
#endif
#if defined(Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetCurrentComMode_Start)
#undef Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetCurrentComMode_Start
extern void Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetCurrentComMode_Start(P2VAR(ComM_ModeType, AUTOMATIC, RTE_APPL_DATA) ComMode);
#else
#define Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetCurrentComMode_Start(ComMode) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetCurrentComMode_Start */

#if defined(Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetRequestedComMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetRequestedComMode_Return
#endif
#if defined(Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetRequestedComMode_Return)
#undef Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetRequestedComMode_Return
extern void Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetRequestedComMode_Return(P2VAR(ComM_ModeType, AUTOMATIC, RTE_APPL_DATA) ComMode);
#else
#define Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetRequestedComMode_Return(ComMode) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetRequestedComMode_Return */

#if defined(Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetRequestedComMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetRequestedComMode_Start
#endif
#if defined(Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetRequestedComMode_Start)
#undef Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetRequestedComMode_Start
extern void Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetRequestedComMode_Start(P2VAR(ComM_ModeType, AUTOMATIC, RTE_APPL_DATA) ComMode);
#else
#define Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetRequestedComMode_Start(ComMode) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_requirePort_ComM_UserRequest_FD_CAN_1_GetRequestedComMode_Start */

#if defined(Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetCurrentTime_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetCurrentTime_Return
#endif
#if defined(Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetCurrentTime_Return)
#undef Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetCurrentTime_Return
extern void Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetCurrentTime_Return(P2VAR(EcuM_TimeType, AUTOMATIC, RTE_APPL_DATA) time);
#else
#define Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetCurrentTime_Return(time) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetCurrentTime_Return */

#if defined(Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetCurrentTime_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetCurrentTime_Start
#endif
#if defined(Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetCurrentTime_Start)
#undef Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetCurrentTime_Start
extern void Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetCurrentTime_Start(P2VAR(EcuM_TimeType, AUTOMATIC, RTE_APPL_DATA) time);
#else
#define Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetCurrentTime_Start(time) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetCurrentTime_Start */

#if defined(Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetWakeupTime_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetWakeupTime_Return
#endif
#if defined(Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetWakeupTime_Return)
#undef Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetWakeupTime_Return
extern void Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetWakeupTime_Return(P2VAR(EcuM_TimeType, AUTOMATIC, RTE_APPL_DATA) time);
#else
#define Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetWakeupTime_Return(time) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetWakeupTime_Return */

#if defined(Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetWakeupTime_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetWakeupTime_Start
#endif
#if defined(Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetWakeupTime_Start)
#undef Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetWakeupTime_Start
extern void Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetWakeupTime_Start(P2VAR(EcuM_TimeType, AUTOMATIC, RTE_APPL_DATA) time);
#else
#define Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetWakeupTime_Start(time) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_requirePort_EcuMTime_GetWakeupTime_Start */

#if defined(Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetLastShutdownTarget_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetLastShutdownTarget_Return
#endif
#if defined(Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetLastShutdownTarget_Return)
#undef Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetLastShutdownTarget_Return
extern void Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetLastShutdownTarget_Return(P2VAR(EcuM_ShutdownTargetType, AUTOMATIC, RTE_APPL_DATA) shutdownTarget, P2VAR(EcuM_ShutdownModeType, AUTOMATIC, RTE_APPL_DATA) shutdownMode);
#else
#define Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetLastShutdownTarget_Return(shutdownTarget, shutdownMode) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetLastShutdownTarget_Return */

#if defined(Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetLastShutdownTarget_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetLastShutdownTarget_Start
#endif
#if defined(Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetLastShutdownTarget_Start)
#undef Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetLastShutdownTarget_Start
extern void Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetLastShutdownTarget_Start(P2VAR(EcuM_ShutdownTargetType, AUTOMATIC, RTE_APPL_DATA) shutdownTarget, P2VAR(EcuM_ShutdownModeType, AUTOMATIC, RTE_APPL_DATA) shutdownMode);
#else
#define Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetLastShutdownTarget_Start(shutdownTarget, shutdownMode) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetLastShutdownTarget_Start */

#if defined(Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetShutdownTarget_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetShutdownTarget_Return
#endif
#if defined(Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetShutdownTarget_Return)
#undef Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetShutdownTarget_Return
extern void Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetShutdownTarget_Return(P2VAR(EcuM_ShutdownTargetType, AUTOMATIC, RTE_APPL_DATA) shutdownTarget, P2VAR(EcuM_ShutdownModeType, AUTOMATIC, RTE_APPL_DATA) shutdownMode);
#else
#define Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetShutdownTarget_Return(shutdownTarget, shutdownMode) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetShutdownTarget_Return */

#if defined(Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetShutdownTarget_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetShutdownTarget_Start
#endif
#if defined(Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetShutdownTarget_Start)
#undef Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetShutdownTarget_Start
extern void Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetShutdownTarget_Start(P2VAR(EcuM_ShutdownTargetType, AUTOMATIC, RTE_APPL_DATA) shutdownTarget, P2VAR(EcuM_ShutdownModeType, AUTOMATIC, RTE_APPL_DATA) shutdownMode);
#else
#define Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetShutdownTarget_Start(shutdownTarget, shutdownMode) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_GetShutdownTarget_Start */

#if defined(Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_SelectShutdownTarget_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_SelectShutdownTarget_Return
#endif
#if defined(Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_SelectShutdownTarget_Return)
#undef Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_SelectShutdownTarget_Return
extern void Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_SelectShutdownTarget_Return(VAR(EcuM_ShutdownTargetType, AUTOMATIC) shutdownTarget, VAR(EcuM_ShutdownModeType, AUTOMATIC) shutdownMode);
#else
#define Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_SelectShutdownTarget_Return(shutdownTarget, shutdownMode) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_SelectShutdownTarget_Return */

#if defined(Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_SelectShutdownTarget_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_SelectShutdownTarget_Start
#endif
#if defined(Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_SelectShutdownTarget_Start)
#undef Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_SelectShutdownTarget_Start
extern void Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_SelectShutdownTarget_Start(VAR(EcuM_ShutdownTargetType, AUTOMATIC) shutdownTarget, VAR(EcuM_ShutdownModeType, AUTOMATIC) shutdownMode);
#else
#define Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_SelectShutdownTarget_Start(shutdownTarget, shutdownMode) ((void)(0))
#endif /* Rte_CallHook_SWC_AppMode_requirePort_ShutdownTarget_SelectShutdownTarget_Start */

#if defined(Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetActiveProtocol_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetActiveProtocol_Return
#endif
#if defined(Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetActiveProtocol_Return)
#undef Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetActiveProtocol_Return
extern void Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetActiveProtocol_Return(P2VAR(Dcm_ProtocolType, AUTOMATIC, RTE_APPL_DATA) ActiveProtocolType, P2VAR(uint16, AUTOMATIC, RTE_APPL_DATA) ConnectionId, P2VAR(uint16, AUTOMATIC, RTE_APPL_DATA) TesterSourceAddress);
#else
#define Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetActiveProtocol_Return(ActiveProtocolType, ConnectionId, TesterSourceAddress) ((void)(0))
#endif /* Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetActiveProtocol_Return */

#if defined(Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetActiveProtocol_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetActiveProtocol_Start
#endif
#if defined(Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetActiveProtocol_Start)
#undef Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetActiveProtocol_Start
extern void Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetActiveProtocol_Start(P2VAR(Dcm_ProtocolType, AUTOMATIC, RTE_APPL_DATA) ActiveProtocolType, P2VAR(uint16, AUTOMATIC, RTE_APPL_DATA) ConnectionId, P2VAR(uint16, AUTOMATIC, RTE_APPL_DATA) TesterSourceAddress);
#else
#define Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetActiveProtocol_Start(ActiveProtocolType, ConnectionId, TesterSourceAddress) ((void)(0))
#endif /* Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetActiveProtocol_Start */

#if defined(Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSecurityLevel_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSecurityLevel_Return
#endif
#if defined(Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSecurityLevel_Return)
#undef Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSecurityLevel_Return
extern void Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSecurityLevel_Return(P2VAR(Dcm_SecLevelType, AUTOMATIC, RTE_APPL_DATA) SecLevel);
#else
#define Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSecurityLevel_Return(SecLevel) ((void)(0))
#endif /* Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSecurityLevel_Return */

#if defined(Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSecurityLevel_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSecurityLevel_Start
#endif
#if defined(Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSecurityLevel_Start)
#undef Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSecurityLevel_Start
extern void Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSecurityLevel_Start(P2VAR(Dcm_SecLevelType, AUTOMATIC, RTE_APPL_DATA) SecLevel);
#else
#define Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSecurityLevel_Start(SecLevel) ((void)(0))
#endif /* Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSecurityLevel_Start */

#if defined(Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSesCtrlType_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSesCtrlType_Return
#endif
#if defined(Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSesCtrlType_Return)
#undef Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSesCtrlType_Return
extern void Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSesCtrlType_Return(P2VAR(Dcm_SesCtrlType, AUTOMATIC, RTE_APPL_DATA) SesCtrlType);
#else
#define Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSesCtrlType_Return(SesCtrlType) ((void)(0))
#endif /* Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSesCtrlType_Return */

#if defined(Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSesCtrlType_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSesCtrlType_Start
#endif
#if defined(Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSesCtrlType_Start)
#undef Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSesCtrlType_Start
extern void Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSesCtrlType_Start(P2VAR(Dcm_SesCtrlType, AUTOMATIC, RTE_APPL_DATA) SesCtrlType);
#else
#define Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSesCtrlType_Start(SesCtrlType) ((void)(0))
#endif /* Rte_CallHook_SWC_DiagnosticService_DCM_Services_GetSesCtrlType_Start */

#if defined(Rte_CallHook_SWC_DiagnosticService_DCM_Services_ResetToDefaultSession_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_DiagnosticService_DCM_Services_ResetToDefaultSession_Return
#endif
#if defined(Rte_CallHook_SWC_DiagnosticService_DCM_Services_ResetToDefaultSession_Return)
#undef Rte_CallHook_SWC_DiagnosticService_DCM_Services_ResetToDefaultSession_Return
extern void Rte_CallHook_SWC_DiagnosticService_DCM_Services_ResetToDefaultSession_Return(void);
#else
#define Rte_CallHook_SWC_DiagnosticService_DCM_Services_ResetToDefaultSession_Return() ((void)(0))
#endif /* Rte_CallHook_SWC_DiagnosticService_DCM_Services_ResetToDefaultSession_Return */

#if defined(Rte_CallHook_SWC_DiagnosticService_DCM_Services_ResetToDefaultSession_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_DiagnosticService_DCM_Services_ResetToDefaultSession_Start
#endif
#if defined(Rte_CallHook_SWC_DiagnosticService_DCM_Services_ResetToDefaultSession_Start)
#undef Rte_CallHook_SWC_DiagnosticService_DCM_Services_ResetToDefaultSession_Start
extern void Rte_CallHook_SWC_DiagnosticService_DCM_Services_ResetToDefaultSession_Start(void);
#else
#define Rte_CallHook_SWC_DiagnosticService_DCM_Services_ResetToDefaultSession_Start() ((void)(0))
#endif /* Rte_CallHook_SWC_DiagnosticService_DCM_Services_ResetToDefaultSession_Start */

#if defined(Rte_CallHook_SWC_DiagnosticService_HaeHsmRandomGenerate_L1_CsmRandomGenerateConfig_RandomGenerate_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_DiagnosticService_HaeHsmRandomGenerate_L1_CsmRandomGenerateConfig_RandomGenerate_Return
#endif
#if defined(Rte_CallHook_SWC_DiagnosticService_HaeHsmRandomGenerate_L1_CsmRandomGenerateConfig_RandomGenerate_Return)
#undef Rte_CallHook_SWC_DiagnosticService_HaeHsmRandomGenerate_L1_CsmRandomGenerateConfig_RandomGenerate_Return
extern void Rte_CallHook_SWC_DiagnosticService_HaeHsmRandomGenerate_L1_CsmRandomGenerateConfig_RandomGenerate_Return(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) resultBuffer, P2VAR(uint32, AUTOMATIC, RTE_APPL_DATA) resultLength);
#else
#define Rte_CallHook_SWC_DiagnosticService_HaeHsmRandomGenerate_L1_CsmRandomGenerateConfig_RandomGenerate_Return(resultBuffer, resultLength) ((void)(0))
#endif /* Rte_CallHook_SWC_DiagnosticService_HaeHsmRandomGenerate_L1_CsmRandomGenerateConfig_RandomGenerate_Return */

#if defined(Rte_CallHook_SWC_DiagnosticService_HaeHsmRandomGenerate_L1_CsmRandomGenerateConfig_RandomGenerate_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_DiagnosticService_HaeHsmRandomGenerate_L1_CsmRandomGenerateConfig_RandomGenerate_Start
#endif
#if defined(Rte_CallHook_SWC_DiagnosticService_HaeHsmRandomGenerate_L1_CsmRandomGenerateConfig_RandomGenerate_Start)
#undef Rte_CallHook_SWC_DiagnosticService_HaeHsmRandomGenerate_L1_CsmRandomGenerateConfig_RandomGenerate_Start
extern void Rte_CallHook_SWC_DiagnosticService_HaeHsmRandomGenerate_L1_CsmRandomGenerateConfig_RandomGenerate_Start(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) resultBuffer, P2VAR(uint32, AUTOMATIC, RTE_APPL_DATA) resultLength);
#else
#define Rte_CallHook_SWC_DiagnosticService_HaeHsmRandomGenerate_L1_CsmRandomGenerateConfig_RandomGenerate_Start(resultBuffer, resultLength) ((void)(0))
#endif /* Rte_CallHook_SWC_DiagnosticService_HaeHsmRandomGenerate_L1_CsmRandomGenerateConfig_RandomGenerate_Start */

#if defined(Rte_CallHook_SWC_WdgMTest_SE_Init_CP_AS0_CheckpointReached_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_WdgMTest_SE_Init_CP_AS0_CheckpointReached_Return
#endif
#if defined(Rte_CallHook_SWC_WdgMTest_SE_Init_CP_AS0_CheckpointReached_Return)
#undef Rte_CallHook_SWC_WdgMTest_SE_Init_CP_AS0_CheckpointReached_Return
extern void Rte_CallHook_SWC_WdgMTest_SE_Init_CP_AS0_CheckpointReached_Return(void);
#else
#define Rte_CallHook_SWC_WdgMTest_SE_Init_CP_AS0_CheckpointReached_Return() ((void)(0))
#endif /* Rte_CallHook_SWC_WdgMTest_SE_Init_CP_AS0_CheckpointReached_Return */

#if defined(Rte_CallHook_SWC_WdgMTest_SE_Init_CP_AS0_CheckpointReached_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_WdgMTest_SE_Init_CP_AS0_CheckpointReached_Start
#endif
#if defined(Rte_CallHook_SWC_WdgMTest_SE_Init_CP_AS0_CheckpointReached_Start)
#undef Rte_CallHook_SWC_WdgMTest_SE_Init_CP_AS0_CheckpointReached_Start
extern void Rte_CallHook_SWC_WdgMTest_SE_Init_CP_AS0_CheckpointReached_Start(void);
#else
#define Rte_CallHook_SWC_WdgMTest_SE_Init_CP_AS0_CheckpointReached_Start() ((void)(0))
#endif /* Rte_CallHook_SWC_WdgMTest_SE_Init_CP_AS0_CheckpointReached_Start */

#if defined(Rte_CallHook_SWC_WdgMTest_SE_WdgMTest_CheckpointReached_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_WdgMTest_SE_WdgMTest_CheckpointReached_Return
#endif
#if defined(Rte_CallHook_SWC_WdgMTest_SE_WdgMTest_CheckpointReached_Return)
#undef Rte_CallHook_SWC_WdgMTest_SE_WdgMTest_CheckpointReached_Return
extern void Rte_CallHook_SWC_WdgMTest_SE_WdgMTest_CheckpointReached_Return(void);
#else
#define Rte_CallHook_SWC_WdgMTest_SE_WdgMTest_CheckpointReached_Return() ((void)(0))
#endif /* Rte_CallHook_SWC_WdgMTest_SE_WdgMTest_CheckpointReached_Return */

#if defined(Rte_CallHook_SWC_WdgMTest_SE_WdgMTest_CheckpointReached_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_WdgMTest_SE_WdgMTest_CheckpointReached_Start
#endif
#if defined(Rte_CallHook_SWC_WdgMTest_SE_WdgMTest_CheckpointReached_Start)
#undef Rte_CallHook_SWC_WdgMTest_SE_WdgMTest_CheckpointReached_Start
extern void Rte_CallHook_SWC_WdgMTest_SE_WdgMTest_CheckpointReached_Start(void);
#else
#define Rte_CallHook_SWC_WdgMTest_SE_WdgMTest_CheckpointReached_Start() ((void)(0))
#endif /* Rte_CallHook_SWC_WdgMTest_SE_WdgMTest_CheckpointReached_Start */

#if defined(Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetFirstExpiredSEID_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetFirstExpiredSEID_Return
#endif
#if defined(Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetFirstExpiredSEID_Return)
#undef Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetFirstExpiredSEID_Return
extern void Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetFirstExpiredSEID_Return(P2VAR(WdgM_SupervisedEntityIdType, AUTOMATIC, RTE_APPL_DATA) SEID);
#else
#define Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetFirstExpiredSEID_Return(SEID) ((void)(0))
#endif /* Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetFirstExpiredSEID_Return */

#if defined(Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetFirstExpiredSEID_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetFirstExpiredSEID_Start
#endif
#if defined(Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetFirstExpiredSEID_Start)
#undef Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetFirstExpiredSEID_Start
extern void Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetFirstExpiredSEID_Start(P2VAR(WdgM_SupervisedEntityIdType, AUTOMATIC, RTE_APPL_DATA) SEID);
#else
#define Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetFirstExpiredSEID_Start(SEID) ((void)(0))
#endif /* Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetFirstExpiredSEID_Start */

#if defined(Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetGlobalStatus_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetGlobalStatus_Return
#endif
#if defined(Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetGlobalStatus_Return)
#undef Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetGlobalStatus_Return
extern void Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetGlobalStatus_Return(P2VAR(WdgM_GlobalStatusType, AUTOMATIC, RTE_APPL_DATA) Status);
#else
#define Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetGlobalStatus_Return(Status) ((void)(0))
#endif /* Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetGlobalStatus_Return */

#if defined(Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetGlobalStatus_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetGlobalStatus_Start
#endif
#if defined(Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetGlobalStatus_Start)
#undef Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetGlobalStatus_Start
extern void Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetGlobalStatus_Start(P2VAR(WdgM_GlobalStatusType, AUTOMATIC, RTE_APPL_DATA) Status);
#else
#define Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetGlobalStatus_Start(Status) ((void)(0))
#endif /* Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_GetGlobalStatus_Start */

#if defined(Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_SetMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_SetMode_Return
#endif
#if defined(Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_SetMode_Return)
#undef Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_SetMode_Return
extern void Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_SetMode_Return(VAR(WdgM_ModeType, AUTOMATIC) Mode);
#else
#define Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_SetMode_Return(Mode) ((void)(0))
#endif /* Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_SetMode_Return */

#if defined(Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_SetMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_SetMode_Start
#endif
#if defined(Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_SetMode_Start)
#undef Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_SetMode_Start
extern void Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_SetMode_Start(VAR(WdgM_ModeType, AUTOMATIC) Mode);
#else
#define Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_SetMode_Start(Mode) ((void)(0))
#endif /* Rte_CallHook_SWC_WdgMTest_WdgM_GlobalSupervision_SetMode_Start */

#if defined(Rte_ModeHook_SWC_AppMode_modeNotificationPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_ModeHook_SWC_AppMode_modeNotificationPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Return
#endif
#if defined(Rte_ModeHook_SWC_AppMode_modeNotificationPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Return)
#undef Rte_ModeHook_SWC_AppMode_modeNotificationPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Return
extern void Rte_ModeHook_SWC_AppMode_modeNotificationPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Return(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode);
#else
#define Rte_ModeHook_SWC_AppMode_modeNotificationPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Return(previousMode, nextMode) ((void)(0))
#endif /* Rte_ModeHook_SWC_AppMode_modeNotificationPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Return */

#if defined(Rte_ModeHook_SWC_AppMode_modeNotificationPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_ModeHook_SWC_AppMode_modeNotificationPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Start
#endif
#if defined(Rte_ModeHook_SWC_AppMode_modeNotificationPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Start)
#undef Rte_ModeHook_SWC_AppMode_modeNotificationPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Start
extern void Rte_ModeHook_SWC_AppMode_modeNotificationPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Start(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode);
#else
#define Rte_ModeHook_SWC_AppMode_modeNotificationPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Start(previousMode, nextMode) ((void)(0))
#endif /* Rte_ModeHook_SWC_AppMode_modeNotificationPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Start */

#if defined(Rte_ModeHook_SWC_AppMode_modeNotificationPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_ModeHook_SWC_AppMode_modeNotificationPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return
#endif
#if defined(Rte_ModeHook_SWC_AppMode_modeNotificationPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return)
#undef Rte_ModeHook_SWC_AppMode_modeNotificationPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return
extern void Rte_ModeHook_SWC_AppMode_modeNotificationPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode);
#else
#define Rte_ModeHook_SWC_AppMode_modeNotificationPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return(previousMode, nextMode) ((void)(0))
#endif /* Rte_ModeHook_SWC_AppMode_modeNotificationPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return */

#if defined(Rte_ModeHook_SWC_AppMode_modeNotificationPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_ModeHook_SWC_AppMode_modeNotificationPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start
#endif
#if defined(Rte_ModeHook_SWC_AppMode_modeNotificationPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start)
#undef Rte_ModeHook_SWC_AppMode_modeNotificationPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start
extern void Rte_ModeHook_SWC_AppMode_modeNotificationPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode);
#else
#define Rte_ModeHook_SWC_AppMode_modeNotificationPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start(previousMode, nextMode) ((void)(0))
#endif /* Rte_ModeHook_SWC_AppMode_modeNotificationPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start */

#if defined(Rte_ModeHook_SWC_AppMode_modeNotificationPort_InitState_InitState_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_ModeHook_SWC_AppMode_modeNotificationPort_InitState_InitState_Return
#endif
#if defined(Rte_ModeHook_SWC_AppMode_modeNotificationPort_InitState_InitState_Return)
#undef Rte_ModeHook_SWC_AppMode_modeNotificationPort_InitState_InitState_Return
extern void Rte_ModeHook_SWC_AppMode_modeNotificationPort_InitState_InitState_Return(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode);
#else
#define Rte_ModeHook_SWC_AppMode_modeNotificationPort_InitState_InitState_Return(previousMode, nextMode) ((void)(0))
#endif /* Rte_ModeHook_SWC_AppMode_modeNotificationPort_InitState_InitState_Return */

#if defined(Rte_ModeHook_SWC_AppMode_modeNotificationPort_InitState_InitState_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_ModeHook_SWC_AppMode_modeNotificationPort_InitState_InitState_Start
#endif
#if defined(Rte_ModeHook_SWC_AppMode_modeNotificationPort_InitState_InitState_Start)
#undef Rte_ModeHook_SWC_AppMode_modeNotificationPort_InitState_InitState_Start
extern void Rte_ModeHook_SWC_AppMode_modeNotificationPort_InitState_InitState_Start(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode);
#else
#define Rte_ModeHook_SWC_AppMode_modeNotificationPort_InitState_InitState_Start(previousMode, nextMode) ((void)(0))
#endif /* Rte_ModeHook_SWC_AppMode_modeNotificationPort_InitState_InitState_Start */

#if defined(Rte_ModeHook_SWC_AppMode_modeNotificationPort_WakeupEvent_WakeupEvent_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_ModeHook_SWC_AppMode_modeNotificationPort_WakeupEvent_WakeupEvent_Return
#endif
#if defined(Rte_ModeHook_SWC_AppMode_modeNotificationPort_WakeupEvent_WakeupEvent_Return)
#undef Rte_ModeHook_SWC_AppMode_modeNotificationPort_WakeupEvent_WakeupEvent_Return
extern void Rte_ModeHook_SWC_AppMode_modeNotificationPort_WakeupEvent_WakeupEvent_Return(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode);
#else
#define Rte_ModeHook_SWC_AppMode_modeNotificationPort_WakeupEvent_WakeupEvent_Return(previousMode, nextMode) ((void)(0))
#endif /* Rte_ModeHook_SWC_AppMode_modeNotificationPort_WakeupEvent_WakeupEvent_Return */

#if defined(Rte_ModeHook_SWC_AppMode_modeNotificationPort_WakeupEvent_WakeupEvent_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_ModeHook_SWC_AppMode_modeNotificationPort_WakeupEvent_WakeupEvent_Start
#endif
#if defined(Rte_ModeHook_SWC_AppMode_modeNotificationPort_WakeupEvent_WakeupEvent_Start)
#undef Rte_ModeHook_SWC_AppMode_modeNotificationPort_WakeupEvent_WakeupEvent_Start
extern void Rte_ModeHook_SWC_AppMode_modeNotificationPort_WakeupEvent_WakeupEvent_Start(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode);
#else
#define Rte_ModeHook_SWC_AppMode_modeNotificationPort_WakeupEvent_WakeupEvent_Start(previousMode, nextMode) ((void)(0))
#endif /* Rte_ModeHook_SWC_AppMode_modeNotificationPort_WakeupEvent_WakeupEvent_Start */

#if defined(Rte_ModeHook_SWC_AppMode_modeNotificationPort_currentMode_currentMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_ModeHook_SWC_AppMode_modeNotificationPort_currentMode_currentMode_Return
#endif
#if defined(Rte_ModeHook_SWC_AppMode_modeNotificationPort_currentMode_currentMode_Return)
#undef Rte_ModeHook_SWC_AppMode_modeNotificationPort_currentMode_currentMode_Return
extern void Rte_ModeHook_SWC_AppMode_modeNotificationPort_currentMode_currentMode_Return(P2VAR(EcuM_StateType, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(EcuM_StateType, AUTOMATIC, RTE_APPL_DATA) nextMode);
#else
#define Rte_ModeHook_SWC_AppMode_modeNotificationPort_currentMode_currentMode_Return(previousMode, nextMode) ((void)(0))
#endif /* Rte_ModeHook_SWC_AppMode_modeNotificationPort_currentMode_currentMode_Return */

#if defined(Rte_ModeHook_SWC_AppMode_modeNotificationPort_currentMode_currentMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_ModeHook_SWC_AppMode_modeNotificationPort_currentMode_currentMode_Start
#endif
#if defined(Rte_ModeHook_SWC_AppMode_modeNotificationPort_currentMode_currentMode_Start)
#undef Rte_ModeHook_SWC_AppMode_modeNotificationPort_currentMode_currentMode_Start
extern void Rte_ModeHook_SWC_AppMode_modeNotificationPort_currentMode_currentMode_Start(P2VAR(EcuM_StateType, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(EcuM_StateType, AUTOMATIC, RTE_APPL_DATA) nextMode);
#else
#define Rte_ModeHook_SWC_AppMode_modeNotificationPort_currentMode_currentMode_Start(previousMode, nextMode) ((void)(0))
#endif /* Rte_ModeHook_SWC_AppMode_modeNotificationPort_currentMode_currentMode_Start */

#if defined(Rte_ModeHook_SWC_DiagnosticService_modeNotificationPort_SessionControl_Dcm_DiagnosticSessionControlModeSwitchInterface_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_ModeHook_SWC_DiagnosticService_modeNotificationPort_SessionControl_Dcm_DiagnosticSessionControlModeSwitchInterface_Return
#endif
#if defined(Rte_ModeHook_SWC_DiagnosticService_modeNotificationPort_SessionControl_Dcm_DiagnosticSessionControlModeSwitchInterface_Return)
#undef Rte_ModeHook_SWC_DiagnosticService_modeNotificationPort_SessionControl_Dcm_DiagnosticSessionControlModeSwitchInterface_Return
extern void Rte_ModeHook_SWC_DiagnosticService_modeNotificationPort_SessionControl_Dcm_DiagnosticSessionControlModeSwitchInterface_Return(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode);
#else
#define Rte_ModeHook_SWC_DiagnosticService_modeNotificationPort_SessionControl_Dcm_DiagnosticSessionControlModeSwitchInterface_Return(previousMode, nextMode) ((void)(0))
#endif /* Rte_ModeHook_SWC_DiagnosticService_modeNotificationPort_SessionControl_Dcm_DiagnosticSessionControlModeSwitchInterface_Return */

#if defined(Rte_ModeHook_SWC_DiagnosticService_modeNotificationPort_SessionControl_Dcm_DiagnosticSessionControlModeSwitchInterface_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_ModeHook_SWC_DiagnosticService_modeNotificationPort_SessionControl_Dcm_DiagnosticSessionControlModeSwitchInterface_Start
#endif
#if defined(Rte_ModeHook_SWC_DiagnosticService_modeNotificationPort_SessionControl_Dcm_DiagnosticSessionControlModeSwitchInterface_Start)
#undef Rte_ModeHook_SWC_DiagnosticService_modeNotificationPort_SessionControl_Dcm_DiagnosticSessionControlModeSwitchInterface_Start
extern void Rte_ModeHook_SWC_DiagnosticService_modeNotificationPort_SessionControl_Dcm_DiagnosticSessionControlModeSwitchInterface_Start(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode);
#else
#define Rte_ModeHook_SWC_DiagnosticService_modeNotificationPort_SessionControl_Dcm_DiagnosticSessionControlModeSwitchInterface_Start(previousMode, nextMode) ((void)(0))
#endif /* Rte_ModeHook_SWC_DiagnosticService_modeNotificationPort_SessionControl_Dcm_DiagnosticSessionControlModeSwitchInterface_Start */

#if defined(Rte_ModeHook_SWC_WdgMTest_globalMode_currentMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_ModeHook_SWC_WdgMTest_globalMode_currentMode_Return
#endif
#if defined(Rte_ModeHook_SWC_WdgMTest_globalMode_currentMode_Return)
#undef Rte_ModeHook_SWC_WdgMTest_globalMode_currentMode_Return
extern void Rte_ModeHook_SWC_WdgMTest_globalMode_currentMode_Return(void);
#else
#define Rte_ModeHook_SWC_WdgMTest_globalMode_currentMode_Return() ((void)(0))
#endif /* Rte_ModeHook_SWC_WdgMTest_globalMode_currentMode_Return */

#if defined(Rte_ModeHook_SWC_WdgMTest_globalMode_currentMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_ModeHook_SWC_WdgMTest_globalMode_currentMode_Start
#endif
#if defined(Rte_ModeHook_SWC_WdgMTest_globalMode_currentMode_Start)
#undef Rte_ModeHook_SWC_WdgMTest_globalMode_currentMode_Start
extern void Rte_ModeHook_SWC_WdgMTest_globalMode_currentMode_Start(void);
#else
#define Rte_ModeHook_SWC_WdgMTest_globalMode_currentMode_Start() ((void)(0))
#endif /* Rte_ModeHook_SWC_WdgMTest_globalMode_currentMode_Start */

#if defined(Rte_ModeHook_WdgM_globalMode_currentMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_ModeHook_WdgM_globalMode_currentMode_Return
#endif
#if defined(Rte_ModeHook_WdgM_globalMode_currentMode_Return)
#undef Rte_ModeHook_WdgM_globalMode_currentMode_Return
extern void Rte_ModeHook_WdgM_globalMode_currentMode_Return(void);
#else
#define Rte_ModeHook_WdgM_globalMode_currentMode_Return() ((void)(0))
#endif /* Rte_ModeHook_WdgM_globalMode_currentMode_Return */

#if defined(Rte_ModeHook_WdgM_globalMode_currentMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_ModeHook_WdgM_globalMode_currentMode_Start
#endif
#if defined(Rte_ModeHook_WdgM_globalMode_currentMode_Start)
#undef Rte_ModeHook_WdgM_globalMode_currentMode_Start
extern void Rte_ModeHook_WdgM_globalMode_currentMode_Start(void);
#else
#define Rte_ModeHook_WdgM_globalMode_currentMode_Start() ((void)(0))
#endif /* Rte_ModeHook_WdgM_globalMode_currentMode_Start */

#if defined(Rte_ModeHook_WdgM_mode_SE_Init_currentMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_ModeHook_WdgM_mode_SE_Init_currentMode_Return
#endif
#if defined(Rte_ModeHook_WdgM_mode_SE_Init_currentMode_Return)
#undef Rte_ModeHook_WdgM_mode_SE_Init_currentMode_Return
extern void Rte_ModeHook_WdgM_mode_SE_Init_currentMode_Return(void);
#else
#define Rte_ModeHook_WdgM_mode_SE_Init_currentMode_Return() ((void)(0))
#endif /* Rte_ModeHook_WdgM_mode_SE_Init_currentMode_Return */

#if defined(Rte_ModeHook_WdgM_mode_SE_Init_currentMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_ModeHook_WdgM_mode_SE_Init_currentMode_Start
#endif
#if defined(Rte_ModeHook_WdgM_mode_SE_Init_currentMode_Start)
#undef Rte_ModeHook_WdgM_mode_SE_Init_currentMode_Start
extern void Rte_ModeHook_WdgM_mode_SE_Init_currentMode_Start(void);
#else
#define Rte_ModeHook_WdgM_mode_SE_Init_currentMode_Start() ((void)(0))
#endif /* Rte_ModeHook_WdgM_mode_SE_Init_currentMode_Start */

#if defined(Rte_ReadHook_BswM_Partition_Main_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_ReadHook_BswM_Partition_Main_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return
#endif
#if defined(Rte_ReadHook_BswM_Partition_Main_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return)
#undef Rte_ReadHook_BswM_Partition_Main_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return
extern void Rte_ReadHook_BswM_Partition_Main_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) Data);
#else
#define Rte_ReadHook_BswM_Partition_Main_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return(Data) ((void)(0))
#endif /* Rte_ReadHook_BswM_Partition_Main_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return */

#if defined(Rte_ReadHook_BswM_Partition_Main_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_ReadHook_BswM_Partition_Main_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start
#endif
#if defined(Rte_ReadHook_BswM_Partition_Main_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start)
#undef Rte_ReadHook_BswM_Partition_Main_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start
extern void Rte_ReadHook_BswM_Partition_Main_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) Data);
#else
#define Rte_ReadHook_BswM_Partition_Main_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start(Data) ((void)(0))
#endif /* Rte_ReadHook_BswM_Partition_Main_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start */

#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_CanSMBORState_FD_CAN_1_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_CanSMBORState_FD_CAN_1_Return
#endif
#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_CanSMBORState_FD_CAN_1_Return)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_CanSMBORState_FD_CAN_1_Return
extern void Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_CanSMBORState_FD_CAN_1_Return(void);
#else
#define Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_CanSMBORState_FD_CAN_1_Return() ((void)(0))
#endif /* Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_CanSMBORState_FD_CAN_1_Return */

#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_CanSMBORState_FD_CAN_1_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_CanSMBORState_FD_CAN_1_Start
#endif
#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_CanSMBORState_FD_CAN_1_Start)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_CanSMBORState_FD_CAN_1_Start
extern void Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_CanSMBORState_FD_CAN_1_Start(void);
#else
#define Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_CanSMBORState_FD_CAN_1_Start() ((void)(0))
#endif /* Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_CanSMBORState_FD_CAN_1_Start */

#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_CanSMState_FD_CAN_1_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_CanSMState_FD_CAN_1_Return
#endif
#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_CanSMState_FD_CAN_1_Return)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_CanSMState_FD_CAN_1_Return
extern void Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_CanSMState_FD_CAN_1_Return(void);
#else
#define Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_CanSMState_FD_CAN_1_Return() ((void)(0))
#endif /* Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_CanSMState_FD_CAN_1_Return */

#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_CanSMState_FD_CAN_1_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_CanSMState_FD_CAN_1_Start
#endif
#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_CanSMState_FD_CAN_1_Start)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_CanSMState_FD_CAN_1_Start
extern void Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_CanSMState_FD_CAN_1_Start(void);
#else
#define Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_CanSMState_FD_CAN_1_Start() ((void)(0))
#endif /* Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_CanSMState_FD_CAN_1_Start */

#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_ComMMode_FD_CAN_1_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_ComMMode_FD_CAN_1_Return
#endif
#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_ComMMode_FD_CAN_1_Return)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_ComMMode_FD_CAN_1_Return
extern void Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_ComMMode_FD_CAN_1_Return(void);
#else
#define Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_ComMMode_FD_CAN_1_Return() ((void)(0))
#endif /* Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_ComMMode_FD_CAN_1_Return */

#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_ComMMode_FD_CAN_1_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_ComMMode_FD_CAN_1_Start
#endif
#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_ComMMode_FD_CAN_1_Start)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_ComMMode_FD_CAN_1_Start
extern void Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_ComMMode_FD_CAN_1_Start(void);
#else
#define Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_ComMMode_FD_CAN_1_Start() ((void)(0))
#endif /* Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_ComMMode_FD_CAN_1_Start */

#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Return
#endif
#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Return)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Return
extern void Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Return(void);
#else
#define Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Return() ((void)(0))
#endif /* Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Return */

#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Start
#endif
#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Start)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Start
extern void Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Start(void);
#else
#define Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Start() ((void)(0))
#endif /* Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Start */

#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_ControlDTCSettingModeSwitchInterface_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_ControlDTCSettingModeSwitchInterface_Return
#endif
#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_ControlDTCSettingModeSwitchInterface_Return)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_ControlDTCSettingModeSwitchInterface_Return
extern void Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_ControlDTCSettingModeSwitchInterface_Return(void);
#else
#define Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_ControlDTCSettingModeSwitchInterface_Return() ((void)(0))
#endif /* Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_ControlDTCSettingModeSwitchInterface_Return */

#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_ControlDTCSettingModeSwitchInterface_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_ControlDTCSettingModeSwitchInterface_Start
#endif
#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_ControlDTCSettingModeSwitchInterface_Start)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_ControlDTCSettingModeSwitchInterface_Start
extern void Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_ControlDTCSettingModeSwitchInterface_Start(void);
#else
#define Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_ControlDTCSettingModeSwitchInterface_Start() ((void)(0))
#endif /* Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_ControlDTCSettingModeSwitchInterface_Start */

#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_DiagnosticSessionControlModeSwitchInterface_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_DiagnosticSessionControlModeSwitchInterface_Return
#endif
#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_DiagnosticSessionControlModeSwitchInterface_Return)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_DiagnosticSessionControlModeSwitchInterface_Return
extern void Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_DiagnosticSessionControlModeSwitchInterface_Return(void);
#else
#define Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_DiagnosticSessionControlModeSwitchInterface_Return() ((void)(0))
#endif /* Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_DiagnosticSessionControlModeSwitchInterface_Return */

#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_DiagnosticSessionControlModeSwitchInterface_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_DiagnosticSessionControlModeSwitchInterface_Start
#endif
#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_DiagnosticSessionControlModeSwitchInterface_Start)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_DiagnosticSessionControlModeSwitchInterface_Start
extern void Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_DiagnosticSessionControlModeSwitchInterface_Start(void);
#else
#define Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_DiagnosticSessionControlModeSwitchInterface_Start() ((void)(0))
#endif /* Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_DiagnosticSessionControlModeSwitchInterface_Start */

#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_EcuResetModeSwitchInterface_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_EcuResetModeSwitchInterface_Return
#endif
#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_EcuResetModeSwitchInterface_Return)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_EcuResetModeSwitchInterface_Return
extern void Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_EcuResetModeSwitchInterface_Return(void);
#else
#define Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_EcuResetModeSwitchInterface_Return() ((void)(0))
#endif /* Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_EcuResetModeSwitchInterface_Return */

#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_EcuResetModeSwitchInterface_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_EcuResetModeSwitchInterface_Start
#endif
#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_EcuResetModeSwitchInterface_Start)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_EcuResetModeSwitchInterface_Start
extern void Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_EcuResetModeSwitchInterface_Start(void);
#else
#define Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_EcuResetModeSwitchInterface_Start() ((void)(0))
#endif /* Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_Dcm_EcuResetModeSwitchInterface_Start */

#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_InitState_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_InitState_Return
#endif
#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_InitState_Return)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_InitState_Return
extern void Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_InitState_Return(void);
#else
#define Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_InitState_Return() ((void)(0))
#endif /* Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_InitState_Return */

#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_InitState_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_InitState_Start
#endif
#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_InitState_Start)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_InitState_Start
extern void Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_InitState_Start(void);
#else
#define Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_InitState_Start() ((void)(0))
#endif /* Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_InitState_Start */

#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_WakeupEvent_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_WakeupEvent_Return
#endif
#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_WakeupEvent_Return)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_WakeupEvent_Return
extern void Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_WakeupEvent_Return(void);
#else
#define Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_WakeupEvent_Return() ((void)(0))
#endif /* Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_WakeupEvent_Return */

#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_WakeupEvent_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_WakeupEvent_Start
#endif
#if defined(Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_WakeupEvent_Start)
#undef Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_WakeupEvent_Start
extern void Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_WakeupEvent_Start(void);
#else
#define Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_WakeupEvent_Start() ((void)(0))
#endif /* Rte_Runnable_BswM_Partition_Main_BswM_ActionList_RteSwitch_WakeupEvent_Start */

#if defined(Rte_Runnable_BswM_Partition_Main_BswM_Immediate_ComMMode_FD_CAN_1_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_BswM_Partition_Main_BswM_Immediate_ComMMode_FD_CAN_1_Return
#endif
#if defined(Rte_Runnable_BswM_Partition_Main_BswM_Immediate_ComMMode_FD_CAN_1_Return)
#undef Rte_Runnable_BswM_Partition_Main_BswM_Immediate_ComMMode_FD_CAN_1_Return
extern void Rte_Runnable_BswM_Partition_Main_BswM_Immediate_ComMMode_FD_CAN_1_Return(void);
#else
#define Rte_Runnable_BswM_Partition_Main_BswM_Immediate_ComMMode_FD_CAN_1_Return() ((void)(0))
#endif /* Rte_Runnable_BswM_Partition_Main_BswM_Immediate_ComMMode_FD_CAN_1_Return */

#if defined(Rte_Runnable_BswM_Partition_Main_BswM_Immediate_ComMMode_FD_CAN_1_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_BswM_Partition_Main_BswM_Immediate_ComMMode_FD_CAN_1_Start
#endif
#if defined(Rte_Runnable_BswM_Partition_Main_BswM_Immediate_ComMMode_FD_CAN_1_Start)
#undef Rte_Runnable_BswM_Partition_Main_BswM_Immediate_ComMMode_FD_CAN_1_Start
extern void Rte_Runnable_BswM_Partition_Main_BswM_Immediate_ComMMode_FD_CAN_1_Start(void);
#else
#define Rte_Runnable_BswM_Partition_Main_BswM_Immediate_ComMMode_FD_CAN_1_Start() ((void)(0))
#endif /* Rte_Runnable_BswM_Partition_Main_BswM_Immediate_ComMMode_FD_CAN_1_Start */

#if defined(Rte_Runnable_ComM_ComM_GetCurrentComMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_ComM_ComM_GetCurrentComMode_Return
#endif
#if defined(Rte_Runnable_ComM_ComM_GetCurrentComMode_Return)
#undef Rte_Runnable_ComM_ComM_GetCurrentComMode_Return
extern void Rte_Runnable_ComM_ComM_GetCurrentComMode_Return(void);
#else
#define Rte_Runnable_ComM_ComM_GetCurrentComMode_Return() ((void)(0))
#endif /* Rte_Runnable_ComM_ComM_GetCurrentComMode_Return */

#if defined(Rte_Runnable_ComM_ComM_GetCurrentComMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_ComM_ComM_GetCurrentComMode_Start
#endif
#if defined(Rte_Runnable_ComM_ComM_GetCurrentComMode_Start)
#undef Rte_Runnable_ComM_ComM_GetCurrentComMode_Start
extern void Rte_Runnable_ComM_ComM_GetCurrentComMode_Start(void);
#else
#define Rte_Runnable_ComM_ComM_GetCurrentComMode_Start() ((void)(0))
#endif /* Rte_Runnable_ComM_ComM_GetCurrentComMode_Start */

#if defined(Rte_Runnable_ComM_ComM_GetMaxComMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_ComM_ComM_GetMaxComMode_Return
#endif
#if defined(Rte_Runnable_ComM_ComM_GetMaxComMode_Return)
#undef Rte_Runnable_ComM_ComM_GetMaxComMode_Return
extern void Rte_Runnable_ComM_ComM_GetMaxComMode_Return(void);
#else
#define Rte_Runnable_ComM_ComM_GetMaxComMode_Return() ((void)(0))
#endif /* Rte_Runnable_ComM_ComM_GetMaxComMode_Return */

#if defined(Rte_Runnable_ComM_ComM_GetMaxComMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_ComM_ComM_GetMaxComMode_Start
#endif
#if defined(Rte_Runnable_ComM_ComM_GetMaxComMode_Start)
#undef Rte_Runnable_ComM_ComM_GetMaxComMode_Start
extern void Rte_Runnable_ComM_ComM_GetMaxComMode_Start(void);
#else
#define Rte_Runnable_ComM_ComM_GetMaxComMode_Start() ((void)(0))
#endif /* Rte_Runnable_ComM_ComM_GetMaxComMode_Start */

#if defined(Rte_Runnable_ComM_ComM_GetRequestedComMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_ComM_ComM_GetRequestedComMode_Return
#endif
#if defined(Rte_Runnable_ComM_ComM_GetRequestedComMode_Return)
#undef Rte_Runnable_ComM_ComM_GetRequestedComMode_Return
extern void Rte_Runnable_ComM_ComM_GetRequestedComMode_Return(void);
#else
#define Rte_Runnable_ComM_ComM_GetRequestedComMode_Return() ((void)(0))
#endif /* Rte_Runnable_ComM_ComM_GetRequestedComMode_Return */

#if defined(Rte_Runnable_ComM_ComM_GetRequestedComMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_ComM_ComM_GetRequestedComMode_Start
#endif
#if defined(Rte_Runnable_ComM_ComM_GetRequestedComMode_Start)
#undef Rte_Runnable_ComM_ComM_GetRequestedComMode_Start
extern void Rte_Runnable_ComM_ComM_GetRequestedComMode_Start(void);
#else
#define Rte_Runnable_ComM_ComM_GetRequestedComMode_Start() ((void)(0))
#endif /* Rte_Runnable_ComM_ComM_GetRequestedComMode_Start */

#if defined(Rte_Runnable_ComM_ComM_RequestComMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_ComM_ComM_RequestComMode_Return
#endif
#if defined(Rte_Runnable_ComM_ComM_RequestComMode_Return)
#undef Rte_Runnable_ComM_ComM_RequestComMode_Return
extern void Rte_Runnable_ComM_ComM_RequestComMode_Return(void);
#else
#define Rte_Runnable_ComM_ComM_RequestComMode_Return() ((void)(0))
#endif /* Rte_Runnable_ComM_ComM_RequestComMode_Return */

#if defined(Rte_Runnable_ComM_ComM_RequestComMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_ComM_ComM_RequestComMode_Start
#endif
#if defined(Rte_Runnable_ComM_ComM_RequestComMode_Start)
#undef Rte_Runnable_ComM_ComM_RequestComMode_Start
extern void Rte_Runnable_ComM_ComM_RequestComMode_Start(void);
#else
#define Rte_Runnable_ComM_ComM_RequestComMode_Start() ((void)(0))
#endif /* Rte_Runnable_ComM_ComM_RequestComMode_Start */

#if defined(Rte_Runnable_Csm_Csm_KeyCopy_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Csm_Csm_KeyCopy_Return
#endif
#if defined(Rte_Runnable_Csm_Csm_KeyCopy_Return)
#undef Rte_Runnable_Csm_Csm_KeyCopy_Return
extern void Rte_Runnable_Csm_Csm_KeyCopy_Return(void);
#else
#define Rte_Runnable_Csm_Csm_KeyCopy_Return() ((void)(0))
#endif /* Rte_Runnable_Csm_Csm_KeyCopy_Return */

#if defined(Rte_Runnable_Csm_Csm_KeyCopy_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Csm_Csm_KeyCopy_Start
#endif
#if defined(Rte_Runnable_Csm_Csm_KeyCopy_Start)
#undef Rte_Runnable_Csm_Csm_KeyCopy_Start
extern void Rte_Runnable_Csm_Csm_KeyCopy_Start(void);
#else
#define Rte_Runnable_Csm_Csm_KeyCopy_Start() ((void)(0))
#endif /* Rte_Runnable_Csm_Csm_KeyCopy_Start */

#if defined(Rte_Runnable_Csm_Csm_KeyDerive_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Csm_Csm_KeyDerive_Return
#endif
#if defined(Rte_Runnable_Csm_Csm_KeyDerive_Return)
#undef Rte_Runnable_Csm_Csm_KeyDerive_Return
extern void Rte_Runnable_Csm_Csm_KeyDerive_Return(void);
#else
#define Rte_Runnable_Csm_Csm_KeyDerive_Return() ((void)(0))
#endif /* Rte_Runnable_Csm_Csm_KeyDerive_Return */

#if defined(Rte_Runnable_Csm_Csm_KeyDerive_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Csm_Csm_KeyDerive_Start
#endif
#if defined(Rte_Runnable_Csm_Csm_KeyDerive_Start)
#undef Rte_Runnable_Csm_Csm_KeyDerive_Start
extern void Rte_Runnable_Csm_Csm_KeyDerive_Start(void);
#else
#define Rte_Runnable_Csm_Csm_KeyDerive_Start() ((void)(0))
#endif /* Rte_Runnable_Csm_Csm_KeyDerive_Start */

#if defined(Rte_Runnable_Csm_Csm_KeyElementCopyPartial_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Csm_Csm_KeyElementCopyPartial_Return
#endif
#if defined(Rte_Runnable_Csm_Csm_KeyElementCopyPartial_Return)
#undef Rte_Runnable_Csm_Csm_KeyElementCopyPartial_Return
extern void Rte_Runnable_Csm_Csm_KeyElementCopyPartial_Return(void);
#else
#define Rte_Runnable_Csm_Csm_KeyElementCopyPartial_Return() ((void)(0))
#endif /* Rte_Runnable_Csm_Csm_KeyElementCopyPartial_Return */

#if defined(Rte_Runnable_Csm_Csm_KeyElementCopyPartial_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Csm_Csm_KeyElementCopyPartial_Start
#endif
#if defined(Rte_Runnable_Csm_Csm_KeyElementCopyPartial_Start)
#undef Rte_Runnable_Csm_Csm_KeyElementCopyPartial_Start
extern void Rte_Runnable_Csm_Csm_KeyElementCopyPartial_Start(void);
#else
#define Rte_Runnable_Csm_Csm_KeyElementCopyPartial_Start() ((void)(0))
#endif /* Rte_Runnable_Csm_Csm_KeyElementCopyPartial_Start */

#if defined(Rte_Runnable_Csm_Csm_KeyElementCopy_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Csm_Csm_KeyElementCopy_Return
#endif
#if defined(Rte_Runnable_Csm_Csm_KeyElementCopy_Return)
#undef Rte_Runnable_Csm_Csm_KeyElementCopy_Return
extern void Rte_Runnable_Csm_Csm_KeyElementCopy_Return(void);
#else
#define Rte_Runnable_Csm_Csm_KeyElementCopy_Return() ((void)(0))
#endif /* Rte_Runnable_Csm_Csm_KeyElementCopy_Return */

#if defined(Rte_Runnable_Csm_Csm_KeyElementCopy_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Csm_Csm_KeyElementCopy_Start
#endif
#if defined(Rte_Runnable_Csm_Csm_KeyElementCopy_Start)
#undef Rte_Runnable_Csm_Csm_KeyElementCopy_Start
extern void Rte_Runnable_Csm_Csm_KeyElementCopy_Start(void);
#else
#define Rte_Runnable_Csm_Csm_KeyElementCopy_Start() ((void)(0))
#endif /* Rte_Runnable_Csm_Csm_KeyElementCopy_Start */

#if defined(Rte_Runnable_Csm_Csm_KeyElementGet_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Csm_Csm_KeyElementGet_Return
#endif
#if defined(Rte_Runnable_Csm_Csm_KeyElementGet_Return)
#undef Rte_Runnable_Csm_Csm_KeyElementGet_Return
extern void Rte_Runnable_Csm_Csm_KeyElementGet_Return(void);
#else
#define Rte_Runnable_Csm_Csm_KeyElementGet_Return() ((void)(0))
#endif /* Rte_Runnable_Csm_Csm_KeyElementGet_Return */

#if defined(Rte_Runnable_Csm_Csm_KeyElementGet_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Csm_Csm_KeyElementGet_Start
#endif
#if defined(Rte_Runnable_Csm_Csm_KeyElementGet_Start)
#undef Rte_Runnable_Csm_Csm_KeyElementGet_Start
extern void Rte_Runnable_Csm_Csm_KeyElementGet_Start(void);
#else
#define Rte_Runnable_Csm_Csm_KeyElementGet_Start() ((void)(0))
#endif /* Rte_Runnable_Csm_Csm_KeyElementGet_Start */

#if defined(Rte_Runnable_Csm_Csm_KeyElementSet_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Csm_Csm_KeyElementSet_Return
#endif
#if defined(Rte_Runnable_Csm_Csm_KeyElementSet_Return)
#undef Rte_Runnable_Csm_Csm_KeyElementSet_Return
extern void Rte_Runnable_Csm_Csm_KeyElementSet_Return(void);
#else
#define Rte_Runnable_Csm_Csm_KeyElementSet_Return() ((void)(0))
#endif /* Rte_Runnable_Csm_Csm_KeyElementSet_Return */

#if defined(Rte_Runnable_Csm_Csm_KeyElementSet_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Csm_Csm_KeyElementSet_Start
#endif
#if defined(Rte_Runnable_Csm_Csm_KeyElementSet_Start)
#undef Rte_Runnable_Csm_Csm_KeyElementSet_Start
extern void Rte_Runnable_Csm_Csm_KeyElementSet_Start(void);
#else
#define Rte_Runnable_Csm_Csm_KeyElementSet_Start() ((void)(0))
#endif /* Rte_Runnable_Csm_Csm_KeyElementSet_Start */

#if defined(Rte_Runnable_Csm_Csm_KeyExchangeCalcPubVal_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Csm_Csm_KeyExchangeCalcPubVal_Return
#endif
#if defined(Rte_Runnable_Csm_Csm_KeyExchangeCalcPubVal_Return)
#undef Rte_Runnable_Csm_Csm_KeyExchangeCalcPubVal_Return
extern void Rte_Runnable_Csm_Csm_KeyExchangeCalcPubVal_Return(void);
#else
#define Rte_Runnable_Csm_Csm_KeyExchangeCalcPubVal_Return() ((void)(0))
#endif /* Rte_Runnable_Csm_Csm_KeyExchangeCalcPubVal_Return */

#if defined(Rte_Runnable_Csm_Csm_KeyExchangeCalcPubVal_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Csm_Csm_KeyExchangeCalcPubVal_Start
#endif
#if defined(Rte_Runnable_Csm_Csm_KeyExchangeCalcPubVal_Start)
#undef Rte_Runnable_Csm_Csm_KeyExchangeCalcPubVal_Start
extern void Rte_Runnable_Csm_Csm_KeyExchangeCalcPubVal_Start(void);
#else
#define Rte_Runnable_Csm_Csm_KeyExchangeCalcPubVal_Start() ((void)(0))
#endif /* Rte_Runnable_Csm_Csm_KeyExchangeCalcPubVal_Start */

#if defined(Rte_Runnable_Csm_Csm_KeyExchangeCalcSecret_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Csm_Csm_KeyExchangeCalcSecret_Return
#endif
#if defined(Rte_Runnable_Csm_Csm_KeyExchangeCalcSecret_Return)
#undef Rte_Runnable_Csm_Csm_KeyExchangeCalcSecret_Return
extern void Rte_Runnable_Csm_Csm_KeyExchangeCalcSecret_Return(void);
#else
#define Rte_Runnable_Csm_Csm_KeyExchangeCalcSecret_Return() ((void)(0))
#endif /* Rte_Runnable_Csm_Csm_KeyExchangeCalcSecret_Return */

#if defined(Rte_Runnable_Csm_Csm_KeyExchangeCalcSecret_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Csm_Csm_KeyExchangeCalcSecret_Start
#endif
#if defined(Rte_Runnable_Csm_Csm_KeyExchangeCalcSecret_Start)
#undef Rte_Runnable_Csm_Csm_KeyExchangeCalcSecret_Start
extern void Rte_Runnable_Csm_Csm_KeyExchangeCalcSecret_Start(void);
#else
#define Rte_Runnable_Csm_Csm_KeyExchangeCalcSecret_Start() ((void)(0))
#endif /* Rte_Runnable_Csm_Csm_KeyExchangeCalcSecret_Start */

#if defined(Rte_Runnable_Csm_Csm_KeyGenerate_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Csm_Csm_KeyGenerate_Return
#endif
#if defined(Rte_Runnable_Csm_Csm_KeyGenerate_Return)
#undef Rte_Runnable_Csm_Csm_KeyGenerate_Return
extern void Rte_Runnable_Csm_Csm_KeyGenerate_Return(void);
#else
#define Rte_Runnable_Csm_Csm_KeyGenerate_Return() ((void)(0))
#endif /* Rte_Runnable_Csm_Csm_KeyGenerate_Return */

#if defined(Rte_Runnable_Csm_Csm_KeyGenerate_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Csm_Csm_KeyGenerate_Start
#endif
#if defined(Rte_Runnable_Csm_Csm_KeyGenerate_Start)
#undef Rte_Runnable_Csm_Csm_KeyGenerate_Start
extern void Rte_Runnable_Csm_Csm_KeyGenerate_Start(void);
#else
#define Rte_Runnable_Csm_Csm_KeyGenerate_Start() ((void)(0))
#endif /* Rte_Runnable_Csm_Csm_KeyGenerate_Start */

#if defined(Rte_Runnable_Csm_Csm_KeySetValid_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Csm_Csm_KeySetValid_Return
#endif
#if defined(Rte_Runnable_Csm_Csm_KeySetValid_Return)
#undef Rte_Runnable_Csm_Csm_KeySetValid_Return
extern void Rte_Runnable_Csm_Csm_KeySetValid_Return(void);
#else
#define Rte_Runnable_Csm_Csm_KeySetValid_Return() ((void)(0))
#endif /* Rte_Runnable_Csm_Csm_KeySetValid_Return */

#if defined(Rte_Runnable_Csm_Csm_KeySetValid_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Csm_Csm_KeySetValid_Start
#endif
#if defined(Rte_Runnable_Csm_Csm_KeySetValid_Start)
#undef Rte_Runnable_Csm_Csm_KeySetValid_Start
extern void Rte_Runnable_Csm_Csm_KeySetValid_Start(void);
#else
#define Rte_Runnable_Csm_Csm_KeySetValid_Start() ((void)(0))
#endif /* Rte_Runnable_Csm_Csm_KeySetValid_Start */

#if defined(Rte_Runnable_Csm_Csm_MainFunction_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Csm_Csm_MainFunction_Return
#endif
#if defined(Rte_Runnable_Csm_Csm_MainFunction_Return)
#undef Rte_Runnable_Csm_Csm_MainFunction_Return
extern void Rte_Runnable_Csm_Csm_MainFunction_Return(void);
#else
#define Rte_Runnable_Csm_Csm_MainFunction_Return() ((void)(0))
#endif /* Rte_Runnable_Csm_Csm_MainFunction_Return */

#if defined(Rte_Runnable_Csm_Csm_MainFunction_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Csm_Csm_MainFunction_Start
#endif
#if defined(Rte_Runnable_Csm_Csm_MainFunction_Start)
#undef Rte_Runnable_Csm_Csm_MainFunction_Start
extern void Rte_Runnable_Csm_Csm_MainFunction_Start(void);
#else
#define Rte_Runnable_Csm_Csm_MainFunction_Start() ((void)(0))
#endif /* Rte_Runnable_Csm_Csm_MainFunction_Start */

#if defined(Rte_Runnable_Csm_Csm_RandomGenerate_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Csm_Csm_RandomGenerate_Return
#endif
#if defined(Rte_Runnable_Csm_Csm_RandomGenerate_Return)
#undef Rte_Runnable_Csm_Csm_RandomGenerate_Return
extern void Rte_Runnable_Csm_Csm_RandomGenerate_Return(void);
#else
#define Rte_Runnable_Csm_Csm_RandomGenerate_Return() ((void)(0))
#endif /* Rte_Runnable_Csm_Csm_RandomGenerate_Return */

#if defined(Rte_Runnable_Csm_Csm_RandomGenerate_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Csm_Csm_RandomGenerate_Start
#endif
#if defined(Rte_Runnable_Csm_Csm_RandomGenerate_Start)
#undef Rte_Runnable_Csm_Csm_RandomGenerate_Start
extern void Rte_Runnable_Csm_Csm_RandomGenerate_Start(void);
#else
#define Rte_Runnable_Csm_Csm_RandomGenerate_Start() ((void)(0))
#endif /* Rte_Runnable_Csm_Csm_RandomGenerate_Start */

#if defined(Rte_Runnable_Csm_Csm_RandomSeed_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Csm_Csm_RandomSeed_Return
#endif
#if defined(Rte_Runnable_Csm_Csm_RandomSeed_Return)
#undef Rte_Runnable_Csm_Csm_RandomSeed_Return
extern void Rte_Runnable_Csm_Csm_RandomSeed_Return(void);
#else
#define Rte_Runnable_Csm_Csm_RandomSeed_Return() ((void)(0))
#endif /* Rte_Runnable_Csm_Csm_RandomSeed_Return */

#if defined(Rte_Runnable_Csm_Csm_RandomSeed_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Csm_Csm_RandomSeed_Start
#endif
#if defined(Rte_Runnable_Csm_Csm_RandomSeed_Start)
#undef Rte_Runnable_Csm_Csm_RandomSeed_Start
extern void Rte_Runnable_Csm_Csm_RandomSeed_Start(void);
#else
#define Rte_Runnable_Csm_Csm_RandomSeed_Start() ((void)(0))
#endif /* Rte_Runnable_Csm_Csm_RandomSeed_Start */

#if defined(Rte_Runnable_DET_Det_ReportError_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_DET_Det_ReportError_Return
#endif
#if defined(Rte_Runnable_DET_Det_ReportError_Return)
#undef Rte_Runnable_DET_Det_ReportError_Return
extern void Rte_Runnable_DET_Det_ReportError_Return(void);
#else
#define Rte_Runnable_DET_Det_ReportError_Return() ((void)(0))
#endif /* Rte_Runnable_DET_Det_ReportError_Return */

#if defined(Rte_Runnable_DET_Det_ReportError_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_DET_Det_ReportError_Start
#endif
#if defined(Rte_Runnable_DET_Det_ReportError_Start)
#undef Rte_Runnable_DET_Det_ReportError_Start
extern void Rte_Runnable_DET_Det_ReportError_Start(void);
#else
#define Rte_Runnable_DET_Det_ReportError_Start() ((void)(0))
#endif /* Rte_Runnable_DET_Det_ReportError_Start */

#if defined(Rte_Runnable_DET_Det_ReportRuntimeError_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_DET_Det_ReportRuntimeError_Return
#endif
#if defined(Rte_Runnable_DET_Det_ReportRuntimeError_Return)
#undef Rte_Runnable_DET_Det_ReportRuntimeError_Return
extern void Rte_Runnable_DET_Det_ReportRuntimeError_Return(void);
#else
#define Rte_Runnable_DET_Det_ReportRuntimeError_Return() ((void)(0))
#endif /* Rte_Runnable_DET_Det_ReportRuntimeError_Return */

#if defined(Rte_Runnable_DET_Det_ReportRuntimeError_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_DET_Det_ReportRuntimeError_Start
#endif
#if defined(Rte_Runnable_DET_Det_ReportRuntimeError_Start)
#undef Rte_Runnable_DET_Det_ReportRuntimeError_Start
extern void Rte_Runnable_DET_Det_ReportRuntimeError_Start(void);
#else
#define Rte_Runnable_DET_Det_ReportRuntimeError_Start() ((void)(0))
#endif /* Rte_Runnable_DET_Det_ReportRuntimeError_Start */

#if defined(Rte_Runnable_Dcm_Dcm_GetActiveProtocol_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Dcm_Dcm_GetActiveProtocol_Return
#endif
#if defined(Rte_Runnable_Dcm_Dcm_GetActiveProtocol_Return)
#undef Rte_Runnable_Dcm_Dcm_GetActiveProtocol_Return
extern void Rte_Runnable_Dcm_Dcm_GetActiveProtocol_Return(void);
#else
#define Rte_Runnable_Dcm_Dcm_GetActiveProtocol_Return() ((void)(0))
#endif /* Rte_Runnable_Dcm_Dcm_GetActiveProtocol_Return */

#if defined(Rte_Runnable_Dcm_Dcm_GetActiveProtocol_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Dcm_Dcm_GetActiveProtocol_Start
#endif
#if defined(Rte_Runnable_Dcm_Dcm_GetActiveProtocol_Start)
#undef Rte_Runnable_Dcm_Dcm_GetActiveProtocol_Start
extern void Rte_Runnable_Dcm_Dcm_GetActiveProtocol_Start(void);
#else
#define Rte_Runnable_Dcm_Dcm_GetActiveProtocol_Start() ((void)(0))
#endif /* Rte_Runnable_Dcm_Dcm_GetActiveProtocol_Start */

#if defined(Rte_Runnable_Dcm_Dcm_GetSecurityLevel_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Dcm_Dcm_GetSecurityLevel_Return
#endif
#if defined(Rte_Runnable_Dcm_Dcm_GetSecurityLevel_Return)
#undef Rte_Runnable_Dcm_Dcm_GetSecurityLevel_Return
extern void Rte_Runnable_Dcm_Dcm_GetSecurityLevel_Return(void);
#else
#define Rte_Runnable_Dcm_Dcm_GetSecurityLevel_Return() ((void)(0))
#endif /* Rte_Runnable_Dcm_Dcm_GetSecurityLevel_Return */

#if defined(Rte_Runnable_Dcm_Dcm_GetSecurityLevel_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Dcm_Dcm_GetSecurityLevel_Start
#endif
#if defined(Rte_Runnable_Dcm_Dcm_GetSecurityLevel_Start)
#undef Rte_Runnable_Dcm_Dcm_GetSecurityLevel_Start
extern void Rte_Runnable_Dcm_Dcm_GetSecurityLevel_Start(void);
#else
#define Rte_Runnable_Dcm_Dcm_GetSecurityLevel_Start() ((void)(0))
#endif /* Rte_Runnable_Dcm_Dcm_GetSecurityLevel_Start */

#if defined(Rte_Runnable_Dcm_Dcm_GetSesCtrlType_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Dcm_Dcm_GetSesCtrlType_Return
#endif
#if defined(Rte_Runnable_Dcm_Dcm_GetSesCtrlType_Return)
#undef Rte_Runnable_Dcm_Dcm_GetSesCtrlType_Return
extern void Rte_Runnable_Dcm_Dcm_GetSesCtrlType_Return(void);
#else
#define Rte_Runnable_Dcm_Dcm_GetSesCtrlType_Return() ((void)(0))
#endif /* Rte_Runnable_Dcm_Dcm_GetSesCtrlType_Return */

#if defined(Rte_Runnable_Dcm_Dcm_GetSesCtrlType_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Dcm_Dcm_GetSesCtrlType_Start
#endif
#if defined(Rte_Runnable_Dcm_Dcm_GetSesCtrlType_Start)
#undef Rte_Runnable_Dcm_Dcm_GetSesCtrlType_Start
extern void Rte_Runnable_Dcm_Dcm_GetSesCtrlType_Start(void);
#else
#define Rte_Runnable_Dcm_Dcm_GetSesCtrlType_Start() ((void)(0))
#endif /* Rte_Runnable_Dcm_Dcm_GetSesCtrlType_Start */

#if defined(Rte_Runnable_Dcm_Dcm_MainFunction_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Dcm_Dcm_MainFunction_Return
#endif
#if defined(Rte_Runnable_Dcm_Dcm_MainFunction_Return)
#undef Rte_Runnable_Dcm_Dcm_MainFunction_Return
extern void Rte_Runnable_Dcm_Dcm_MainFunction_Return(void);
#else
#define Rte_Runnable_Dcm_Dcm_MainFunction_Return() ((void)(0))
#endif /* Rte_Runnable_Dcm_Dcm_MainFunction_Return */

#if defined(Rte_Runnable_Dcm_Dcm_MainFunction_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Dcm_Dcm_MainFunction_Start
#endif
#if defined(Rte_Runnable_Dcm_Dcm_MainFunction_Start)
#undef Rte_Runnable_Dcm_Dcm_MainFunction_Start
extern void Rte_Runnable_Dcm_Dcm_MainFunction_Start(void);
#else
#define Rte_Runnable_Dcm_Dcm_MainFunction_Start() ((void)(0))
#endif /* Rte_Runnable_Dcm_Dcm_MainFunction_Start */

#if defined(Rte_Runnable_Dcm_Dcm_ResetToDefaultSession_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Dcm_Dcm_ResetToDefaultSession_Return
#endif
#if defined(Rte_Runnable_Dcm_Dcm_ResetToDefaultSession_Return)
#undef Rte_Runnable_Dcm_Dcm_ResetToDefaultSession_Return
extern void Rte_Runnable_Dcm_Dcm_ResetToDefaultSession_Return(void);
#else
#define Rte_Runnable_Dcm_Dcm_ResetToDefaultSession_Return() ((void)(0))
#endif /* Rte_Runnable_Dcm_Dcm_ResetToDefaultSession_Return */

#if defined(Rte_Runnable_Dcm_Dcm_ResetToDefaultSession_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Dcm_Dcm_ResetToDefaultSession_Start
#endif
#if defined(Rte_Runnable_Dcm_Dcm_ResetToDefaultSession_Start)
#undef Rte_Runnable_Dcm_Dcm_ResetToDefaultSession_Start
extern void Rte_Runnable_Dcm_Dcm_ResetToDefaultSession_Start(void);
#else
#define Rte_Runnable_Dcm_Dcm_ResetToDefaultSession_Start() ((void)(0))
#endif /* Rte_Runnable_Dcm_Dcm_ResetToDefaultSession_Start */

#if defined(Rte_Runnable_Dcm_Dcm_SetActiveDiagnostic_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Dcm_Dcm_SetActiveDiagnostic_Return
#endif
#if defined(Rte_Runnable_Dcm_Dcm_SetActiveDiagnostic_Return)
#undef Rte_Runnable_Dcm_Dcm_SetActiveDiagnostic_Return
extern void Rte_Runnable_Dcm_Dcm_SetActiveDiagnostic_Return(void);
#else
#define Rte_Runnable_Dcm_Dcm_SetActiveDiagnostic_Return() ((void)(0))
#endif /* Rte_Runnable_Dcm_Dcm_SetActiveDiagnostic_Return */

#if defined(Rte_Runnable_Dcm_Dcm_SetActiveDiagnostic_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Dcm_Dcm_SetActiveDiagnostic_Start
#endif
#if defined(Rte_Runnable_Dcm_Dcm_SetActiveDiagnostic_Start)
#undef Rte_Runnable_Dcm_Dcm_SetActiveDiagnostic_Start
extern void Rte_Runnable_Dcm_Dcm_SetActiveDiagnostic_Start(void);
#else
#define Rte_Runnable_Dcm_Dcm_SetActiveDiagnostic_Start() ((void)(0))
#endif /* Rte_Runnable_Dcm_Dcm_SetActiveDiagnostic_Start */

#if defined(Rte_Runnable_EcuM_EcuM_ClearWakeupEvent_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_ClearWakeupEvent_Return
#endif
#if defined(Rte_Runnable_EcuM_EcuM_ClearWakeupEvent_Return)
#undef Rte_Runnable_EcuM_EcuM_ClearWakeupEvent_Return
extern void Rte_Runnable_EcuM_EcuM_ClearWakeupEvent_Return(void);
#else
#define Rte_Runnable_EcuM_EcuM_ClearWakeupEvent_Return() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_ClearWakeupEvent_Return */

#if defined(Rte_Runnable_EcuM_EcuM_ClearWakeupEvent_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_ClearWakeupEvent_Start
#endif
#if defined(Rte_Runnable_EcuM_EcuM_ClearWakeupEvent_Start)
#undef Rte_Runnable_EcuM_EcuM_ClearWakeupEvent_Start
extern void Rte_Runnable_EcuM_EcuM_ClearWakeupEvent_Start(void);
#else
#define Rte_Runnable_EcuM_EcuM_ClearWakeupEvent_Start() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_ClearWakeupEvent_Start */

#if defined(Rte_Runnable_EcuM_EcuM_DisableWakeupSources_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_DisableWakeupSources_Return
#endif
#if defined(Rte_Runnable_EcuM_EcuM_DisableWakeupSources_Return)
#undef Rte_Runnable_EcuM_EcuM_DisableWakeupSources_Return
extern void Rte_Runnable_EcuM_EcuM_DisableWakeupSources_Return(void);
#else
#define Rte_Runnable_EcuM_EcuM_DisableWakeupSources_Return() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_DisableWakeupSources_Return */

#if defined(Rte_Runnable_EcuM_EcuM_DisableWakeupSources_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_DisableWakeupSources_Start
#endif
#if defined(Rte_Runnable_EcuM_EcuM_DisableWakeupSources_Start)
#undef Rte_Runnable_EcuM_EcuM_DisableWakeupSources_Start
extern void Rte_Runnable_EcuM_EcuM_DisableWakeupSources_Start(void);
#else
#define Rte_Runnable_EcuM_EcuM_DisableWakeupSources_Start() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_DisableWakeupSources_Start */

#if defined(Rte_Runnable_EcuM_EcuM_EnableWakeupSources_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_EnableWakeupSources_Return
#endif
#if defined(Rte_Runnable_EcuM_EcuM_EnableWakeupSources_Return)
#undef Rte_Runnable_EcuM_EcuM_EnableWakeupSources_Return
extern void Rte_Runnable_EcuM_EcuM_EnableWakeupSources_Return(void);
#else
#define Rte_Runnable_EcuM_EcuM_EnableWakeupSources_Return() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_EnableWakeupSources_Return */

#if defined(Rte_Runnable_EcuM_EcuM_EnableWakeupSources_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_EnableWakeupSources_Start
#endif
#if defined(Rte_Runnable_EcuM_EcuM_EnableWakeupSources_Start)
#undef Rte_Runnable_EcuM_EcuM_EnableWakeupSources_Start
extern void Rte_Runnable_EcuM_EcuM_EnableWakeupSources_Start(void);
#else
#define Rte_Runnable_EcuM_EcuM_EnableWakeupSources_Start() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_EnableWakeupSources_Start */

#if defined(Rte_Runnable_EcuM_EcuM_GetBootTarget_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_GetBootTarget_Return
#endif
#if defined(Rte_Runnable_EcuM_EcuM_GetBootTarget_Return)
#undef Rte_Runnable_EcuM_EcuM_GetBootTarget_Return
extern void Rte_Runnable_EcuM_EcuM_GetBootTarget_Return(void);
#else
#define Rte_Runnable_EcuM_EcuM_GetBootTarget_Return() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_GetBootTarget_Return */

#if defined(Rte_Runnable_EcuM_EcuM_GetBootTarget_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_GetBootTarget_Start
#endif
#if defined(Rte_Runnable_EcuM_EcuM_GetBootTarget_Start)
#undef Rte_Runnable_EcuM_EcuM_GetBootTarget_Start
extern void Rte_Runnable_EcuM_EcuM_GetBootTarget_Start(void);
#else
#define Rte_Runnable_EcuM_EcuM_GetBootTarget_Start() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_GetBootTarget_Start */

#if defined(Rte_Runnable_EcuM_EcuM_GetCurrentTime_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_GetCurrentTime_Return
#endif
#if defined(Rte_Runnable_EcuM_EcuM_GetCurrentTime_Return)
#undef Rte_Runnable_EcuM_EcuM_GetCurrentTime_Return
extern void Rte_Runnable_EcuM_EcuM_GetCurrentTime_Return(void);
#else
#define Rte_Runnable_EcuM_EcuM_GetCurrentTime_Return() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_GetCurrentTime_Return */

#if defined(Rte_Runnable_EcuM_EcuM_GetCurrentTime_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_GetCurrentTime_Start
#endif
#if defined(Rte_Runnable_EcuM_EcuM_GetCurrentTime_Start)
#undef Rte_Runnable_EcuM_EcuM_GetCurrentTime_Start
extern void Rte_Runnable_EcuM_EcuM_GetCurrentTime_Start(void);
#else
#define Rte_Runnable_EcuM_EcuM_GetCurrentTime_Start() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_GetCurrentTime_Start */

#if defined(Rte_Runnable_EcuM_EcuM_GetLastShutdownTarget_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_GetLastShutdownTarget_Return
#endif
#if defined(Rte_Runnable_EcuM_EcuM_GetLastShutdownTarget_Return)
#undef Rte_Runnable_EcuM_EcuM_GetLastShutdownTarget_Return
extern void Rte_Runnable_EcuM_EcuM_GetLastShutdownTarget_Return(void);
#else
#define Rte_Runnable_EcuM_EcuM_GetLastShutdownTarget_Return() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_GetLastShutdownTarget_Return */

#if defined(Rte_Runnable_EcuM_EcuM_GetLastShutdownTarget_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_GetLastShutdownTarget_Start
#endif
#if defined(Rte_Runnable_EcuM_EcuM_GetLastShutdownTarget_Start)
#undef Rte_Runnable_EcuM_EcuM_GetLastShutdownTarget_Start
extern void Rte_Runnable_EcuM_EcuM_GetLastShutdownTarget_Start(void);
#else
#define Rte_Runnable_EcuM_EcuM_GetLastShutdownTarget_Start() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_GetLastShutdownTarget_Start */

#if defined(Rte_Runnable_EcuM_EcuM_GetShutdownCause_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_GetShutdownCause_Return
#endif
#if defined(Rte_Runnable_EcuM_EcuM_GetShutdownCause_Return)
#undef Rte_Runnable_EcuM_EcuM_GetShutdownCause_Return
extern void Rte_Runnable_EcuM_EcuM_GetShutdownCause_Return(void);
#else
#define Rte_Runnable_EcuM_EcuM_GetShutdownCause_Return() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_GetShutdownCause_Return */

#if defined(Rte_Runnable_EcuM_EcuM_GetShutdownCause_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_GetShutdownCause_Start
#endif
#if defined(Rte_Runnable_EcuM_EcuM_GetShutdownCause_Start)
#undef Rte_Runnable_EcuM_EcuM_GetShutdownCause_Start
extern void Rte_Runnable_EcuM_EcuM_GetShutdownCause_Start(void);
#else
#define Rte_Runnable_EcuM_EcuM_GetShutdownCause_Start() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_GetShutdownCause_Start */

#if defined(Rte_Runnable_EcuM_EcuM_GetShutdownTarget_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_GetShutdownTarget_Return
#endif
#if defined(Rte_Runnable_EcuM_EcuM_GetShutdownTarget_Return)
#undef Rte_Runnable_EcuM_EcuM_GetShutdownTarget_Return
extern void Rte_Runnable_EcuM_EcuM_GetShutdownTarget_Return(void);
#else
#define Rte_Runnable_EcuM_EcuM_GetShutdownTarget_Return() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_GetShutdownTarget_Return */

#if defined(Rte_Runnable_EcuM_EcuM_GetShutdownTarget_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_GetShutdownTarget_Start
#endif
#if defined(Rte_Runnable_EcuM_EcuM_GetShutdownTarget_Start)
#undef Rte_Runnable_EcuM_EcuM_GetShutdownTarget_Start
extern void Rte_Runnable_EcuM_EcuM_GetShutdownTarget_Start(void);
#else
#define Rte_Runnable_EcuM_EcuM_GetShutdownTarget_Start() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_GetShutdownTarget_Start */

#if defined(Rte_Runnable_EcuM_EcuM_GetWakeupTime_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_GetWakeupTime_Return
#endif
#if defined(Rte_Runnable_EcuM_EcuM_GetWakeupTime_Return)
#undef Rte_Runnable_EcuM_EcuM_GetWakeupTime_Return
extern void Rte_Runnable_EcuM_EcuM_GetWakeupTime_Return(void);
#else
#define Rte_Runnable_EcuM_EcuM_GetWakeupTime_Return() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_GetWakeupTime_Return */

#if defined(Rte_Runnable_EcuM_EcuM_GetWakeupTime_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_GetWakeupTime_Start
#endif
#if defined(Rte_Runnable_EcuM_EcuM_GetWakeupTime_Start)
#undef Rte_Runnable_EcuM_EcuM_GetWakeupTime_Start
extern void Rte_Runnable_EcuM_EcuM_GetWakeupTime_Start(void);
#else
#define Rte_Runnable_EcuM_EcuM_GetWakeupTime_Start() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_GetWakeupTime_Start */

#if defined(Rte_Runnable_EcuM_EcuM_ReleasePOST_RUN_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_ReleasePOST_RUN_Return
#endif
#if defined(Rte_Runnable_EcuM_EcuM_ReleasePOST_RUN_Return)
#undef Rte_Runnable_EcuM_EcuM_ReleasePOST_RUN_Return
extern void Rte_Runnable_EcuM_EcuM_ReleasePOST_RUN_Return(void);
#else
#define Rte_Runnable_EcuM_EcuM_ReleasePOST_RUN_Return() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_ReleasePOST_RUN_Return */

#if defined(Rte_Runnable_EcuM_EcuM_ReleasePOST_RUN_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_ReleasePOST_RUN_Start
#endif
#if defined(Rte_Runnable_EcuM_EcuM_ReleasePOST_RUN_Start)
#undef Rte_Runnable_EcuM_EcuM_ReleasePOST_RUN_Start
extern void Rte_Runnable_EcuM_EcuM_ReleasePOST_RUN_Start(void);
#else
#define Rte_Runnable_EcuM_EcuM_ReleasePOST_RUN_Start() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_ReleasePOST_RUN_Start */

#if defined(Rte_Runnable_EcuM_EcuM_ReleaseRUN_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_ReleaseRUN_Return
#endif
#if defined(Rte_Runnable_EcuM_EcuM_ReleaseRUN_Return)
#undef Rte_Runnable_EcuM_EcuM_ReleaseRUN_Return
extern void Rte_Runnable_EcuM_EcuM_ReleaseRUN_Return(void);
#else
#define Rte_Runnable_EcuM_EcuM_ReleaseRUN_Return() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_ReleaseRUN_Return */

#if defined(Rte_Runnable_EcuM_EcuM_ReleaseRUN_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_ReleaseRUN_Start
#endif
#if defined(Rte_Runnable_EcuM_EcuM_ReleaseRUN_Start)
#undef Rte_Runnable_EcuM_EcuM_ReleaseRUN_Start
extern void Rte_Runnable_EcuM_EcuM_ReleaseRUN_Start(void);
#else
#define Rte_Runnable_EcuM_EcuM_ReleaseRUN_Start() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_ReleaseRUN_Start */

#if defined(Rte_Runnable_EcuM_EcuM_RequestOff_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_RequestOff_Return
#endif
#if defined(Rte_Runnable_EcuM_EcuM_RequestOff_Return)
#undef Rte_Runnable_EcuM_EcuM_RequestOff_Return
extern void Rte_Runnable_EcuM_EcuM_RequestOff_Return(void);
#else
#define Rte_Runnable_EcuM_EcuM_RequestOff_Return() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_RequestOff_Return */

#if defined(Rte_Runnable_EcuM_EcuM_RequestOff_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_RequestOff_Start
#endif
#if defined(Rte_Runnable_EcuM_EcuM_RequestOff_Start)
#undef Rte_Runnable_EcuM_EcuM_RequestOff_Start
extern void Rte_Runnable_EcuM_EcuM_RequestOff_Start(void);
#else
#define Rte_Runnable_EcuM_EcuM_RequestOff_Start() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_RequestOff_Start */

#if defined(Rte_Runnable_EcuM_EcuM_RequestPOST_RUN_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_RequestPOST_RUN_Return
#endif
#if defined(Rte_Runnable_EcuM_EcuM_RequestPOST_RUN_Return)
#undef Rte_Runnable_EcuM_EcuM_RequestPOST_RUN_Return
extern void Rte_Runnable_EcuM_EcuM_RequestPOST_RUN_Return(void);
#else
#define Rte_Runnable_EcuM_EcuM_RequestPOST_RUN_Return() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_RequestPOST_RUN_Return */

#if defined(Rte_Runnable_EcuM_EcuM_RequestPOST_RUN_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_RequestPOST_RUN_Start
#endif
#if defined(Rte_Runnable_EcuM_EcuM_RequestPOST_RUN_Start)
#undef Rte_Runnable_EcuM_EcuM_RequestPOST_RUN_Start
extern void Rte_Runnable_EcuM_EcuM_RequestPOST_RUN_Start(void);
#else
#define Rte_Runnable_EcuM_EcuM_RequestPOST_RUN_Start() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_RequestPOST_RUN_Start */

#if defined(Rte_Runnable_EcuM_EcuM_RequestRUN_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_RequestRUN_Return
#endif
#if defined(Rte_Runnable_EcuM_EcuM_RequestRUN_Return)
#undef Rte_Runnable_EcuM_EcuM_RequestRUN_Return
extern void Rte_Runnable_EcuM_EcuM_RequestRUN_Return(void);
#else
#define Rte_Runnable_EcuM_EcuM_RequestRUN_Return() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_RequestRUN_Return */

#if defined(Rte_Runnable_EcuM_EcuM_RequestRUN_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_RequestRUN_Start
#endif
#if defined(Rte_Runnable_EcuM_EcuM_RequestRUN_Start)
#undef Rte_Runnable_EcuM_EcuM_RequestRUN_Start
extern void Rte_Runnable_EcuM_EcuM_RequestRUN_Start(void);
#else
#define Rte_Runnable_EcuM_EcuM_RequestRUN_Start() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_RequestRUN_Start */

#if defined(Rte_Runnable_EcuM_EcuM_RequestReset_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_RequestReset_Return
#endif
#if defined(Rte_Runnable_EcuM_EcuM_RequestReset_Return)
#undef Rte_Runnable_EcuM_EcuM_RequestReset_Return
extern void Rte_Runnable_EcuM_EcuM_RequestReset_Return(void);
#else
#define Rte_Runnable_EcuM_EcuM_RequestReset_Return() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_RequestReset_Return */

#if defined(Rte_Runnable_EcuM_EcuM_RequestReset_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_RequestReset_Start
#endif
#if defined(Rte_Runnable_EcuM_EcuM_RequestReset_Start)
#undef Rte_Runnable_EcuM_EcuM_RequestReset_Start
extern void Rte_Runnable_EcuM_EcuM_RequestReset_Start(void);
#else
#define Rte_Runnable_EcuM_EcuM_RequestReset_Start() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_RequestReset_Start */

#if defined(Rte_Runnable_EcuM_EcuM_RequestSleep_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_RequestSleep_Return
#endif
#if defined(Rte_Runnable_EcuM_EcuM_RequestSleep_Return)
#undef Rte_Runnable_EcuM_EcuM_RequestSleep_Return
extern void Rte_Runnable_EcuM_EcuM_RequestSleep_Return(void);
#else
#define Rte_Runnable_EcuM_EcuM_RequestSleep_Return() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_RequestSleep_Return */

#if defined(Rte_Runnable_EcuM_EcuM_RequestSleep_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_RequestSleep_Start
#endif
#if defined(Rte_Runnable_EcuM_EcuM_RequestSleep_Start)
#undef Rte_Runnable_EcuM_EcuM_RequestSleep_Start
extern void Rte_Runnable_EcuM_EcuM_RequestSleep_Start(void);
#else
#define Rte_Runnable_EcuM_EcuM_RequestSleep_Start() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_RequestSleep_Start */

#if defined(Rte_Runnable_EcuM_EcuM_SelectBootTarget_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_SelectBootTarget_Return
#endif
#if defined(Rte_Runnable_EcuM_EcuM_SelectBootTarget_Return)
#undef Rte_Runnable_EcuM_EcuM_SelectBootTarget_Return
extern void Rte_Runnable_EcuM_EcuM_SelectBootTarget_Return(void);
#else
#define Rte_Runnable_EcuM_EcuM_SelectBootTarget_Return() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_SelectBootTarget_Return */

#if defined(Rte_Runnable_EcuM_EcuM_SelectBootTarget_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_SelectBootTarget_Start
#endif
#if defined(Rte_Runnable_EcuM_EcuM_SelectBootTarget_Start)
#undef Rte_Runnable_EcuM_EcuM_SelectBootTarget_Start
extern void Rte_Runnable_EcuM_EcuM_SelectBootTarget_Start(void);
#else
#define Rte_Runnable_EcuM_EcuM_SelectBootTarget_Start() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_SelectBootTarget_Start */

#if defined(Rte_Runnable_EcuM_EcuM_SelectShutdownCause_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_SelectShutdownCause_Return
#endif
#if defined(Rte_Runnable_EcuM_EcuM_SelectShutdownCause_Return)
#undef Rte_Runnable_EcuM_EcuM_SelectShutdownCause_Return
extern void Rte_Runnable_EcuM_EcuM_SelectShutdownCause_Return(void);
#else
#define Rte_Runnable_EcuM_EcuM_SelectShutdownCause_Return() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_SelectShutdownCause_Return */

#if defined(Rte_Runnable_EcuM_EcuM_SelectShutdownCause_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_SelectShutdownCause_Start
#endif
#if defined(Rte_Runnable_EcuM_EcuM_SelectShutdownCause_Start)
#undef Rte_Runnable_EcuM_EcuM_SelectShutdownCause_Start
extern void Rte_Runnable_EcuM_EcuM_SelectShutdownCause_Start(void);
#else
#define Rte_Runnable_EcuM_EcuM_SelectShutdownCause_Start() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_SelectShutdownCause_Start */

#if defined(Rte_Runnable_EcuM_EcuM_SelectShutdownTarget_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_SelectShutdownTarget_Return
#endif
#if defined(Rte_Runnable_EcuM_EcuM_SelectShutdownTarget_Return)
#undef Rte_Runnable_EcuM_EcuM_SelectShutdownTarget_Return
extern void Rte_Runnable_EcuM_EcuM_SelectShutdownTarget_Return(void);
#else
#define Rte_Runnable_EcuM_EcuM_SelectShutdownTarget_Return() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_SelectShutdownTarget_Return */

#if defined(Rte_Runnable_EcuM_EcuM_SelectShutdownTarget_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_EcuM_SelectShutdownTarget_Start
#endif
#if defined(Rte_Runnable_EcuM_EcuM_SelectShutdownTarget_Start)
#undef Rte_Runnable_EcuM_EcuM_SelectShutdownTarget_Start
extern void Rte_Runnable_EcuM_EcuM_SelectShutdownTarget_Start(void);
#else
#define Rte_Runnable_EcuM_EcuM_SelectShutdownTarget_Start() ((void)(0))
#endif /* Rte_Runnable_EcuM_EcuM_SelectShutdownTarget_Start */

#if defined(Rte_Runnable_EcuM_Rte_Switch_currentMode_currentMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_Rte_Switch_currentMode_currentMode_Return
#endif
#if defined(Rte_Runnable_EcuM_Rte_Switch_currentMode_currentMode_Return)
#undef Rte_Runnable_EcuM_Rte_Switch_currentMode_currentMode_Return
extern void Rte_Runnable_EcuM_Rte_Switch_currentMode_currentMode_Return(void);
#else
#define Rte_Runnable_EcuM_Rte_Switch_currentMode_currentMode_Return() ((void)(0))
#endif /* Rte_Runnable_EcuM_Rte_Switch_currentMode_currentMode_Return */

#if defined(Rte_Runnable_EcuM_Rte_Switch_currentMode_currentMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_EcuM_Rte_Switch_currentMode_currentMode_Start
#endif
#if defined(Rte_Runnable_EcuM_Rte_Switch_currentMode_currentMode_Start)
#undef Rte_Runnable_EcuM_Rte_Switch_currentMode_currentMode_Start
extern void Rte_Runnable_EcuM_Rte_Switch_currentMode_currentMode_Start(void);
#else
#define Rte_Runnable_EcuM_Rte_Switch_currentMode_currentMode_Start() ((void)(0))
#endif /* Rte_Runnable_EcuM_Rte_Switch_currentMode_currentMode_Start */

#if defined(Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Confirmation_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Confirmation_Return
#endif
#if defined(Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Confirmation_Return)
#undef Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Confirmation_Return
extern void Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Confirmation_Return(void);
#else
#define Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Confirmation_Return() ((void)(0))
#endif /* Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Confirmation_Return */

#if defined(Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Confirmation_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Confirmation_Start
#endif
#if defined(Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Confirmation_Start)
#undef Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Confirmation_Start
extern void Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Confirmation_Start(void);
#else
#define Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Confirmation_Start() ((void)(0))
#endif /* Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Confirmation_Start */

#if defined(Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Indication_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Indication_Return
#endif
#if defined(Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Indication_Return)
#undef Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Indication_Return
extern void Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Indication_Return(void);
#else
#define Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Indication_Return() ((void)(0))
#endif /* Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Indication_Return */

#if defined(Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Indication_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Indication_Start
#endif
#if defined(Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Indication_Start)
#undef Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Indication_Start
extern void Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Indication_Start(void);
#else
#define Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Indication_Start() ((void)(0))
#endif /* Rte_Runnable_Fota_Fota_SupplierNotification_ServiceRequest_Indication_Start */

#if defined(Rte_Runnable_KeyM_KeyM_MainBackgroundFunction_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_KeyM_KeyM_MainBackgroundFunction_Return
#endif
#if defined(Rte_Runnable_KeyM_KeyM_MainBackgroundFunction_Return)
#undef Rte_Runnable_KeyM_KeyM_MainBackgroundFunction_Return
extern void Rte_Runnable_KeyM_KeyM_MainBackgroundFunction_Return(void);
#else
#define Rte_Runnable_KeyM_KeyM_MainBackgroundFunction_Return() ((void)(0))
#endif /* Rte_Runnable_KeyM_KeyM_MainBackgroundFunction_Return */

#if defined(Rte_Runnable_KeyM_KeyM_MainBackgroundFunction_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_KeyM_KeyM_MainBackgroundFunction_Start
#endif
#if defined(Rte_Runnable_KeyM_KeyM_MainBackgroundFunction_Start)
#undef Rte_Runnable_KeyM_KeyM_MainBackgroundFunction_Start
extern void Rte_Runnable_KeyM_KeyM_MainBackgroundFunction_Start(void);
#else
#define Rte_Runnable_KeyM_KeyM_MainBackgroundFunction_Start() ((void)(0))
#endif /* Rte_Runnable_KeyM_KeyM_MainBackgroundFunction_Start */

#if defined(Rte_Runnable_KeyM_KeyM_MainFunction_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_KeyM_KeyM_MainFunction_Return
#endif
#if defined(Rte_Runnable_KeyM_KeyM_MainFunction_Return)
#undef Rte_Runnable_KeyM_KeyM_MainFunction_Return
extern void Rte_Runnable_KeyM_KeyM_MainFunction_Return(void);
#else
#define Rte_Runnable_KeyM_KeyM_MainFunction_Return() ((void)(0))
#endif /* Rte_Runnable_KeyM_KeyM_MainFunction_Return */

#if defined(Rte_Runnable_KeyM_KeyM_MainFunction_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_KeyM_KeyM_MainFunction_Start
#endif
#if defined(Rte_Runnable_KeyM_KeyM_MainFunction_Start)
#undef Rte_Runnable_KeyM_KeyM_MainFunction_Start
extern void Rte_Runnable_KeyM_KeyM_MainFunction_Start(void);
#else
#define Rte_Runnable_KeyM_KeyM_MainFunction_Start() ((void)(0))
#endif /* Rte_Runnable_KeyM_KeyM_MainFunction_Start */

#if defined(Rte_Runnable_KeyM_KeyM_Update_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_KeyM_KeyM_Update_Return
#endif
#if defined(Rte_Runnable_KeyM_KeyM_Update_Return)
#undef Rte_Runnable_KeyM_KeyM_Update_Return
extern void Rte_Runnable_KeyM_KeyM_Update_Return(void);
#else
#define Rte_Runnable_KeyM_KeyM_Update_Return() ((void)(0))
#endif /* Rte_Runnable_KeyM_KeyM_Update_Return */

#if defined(Rte_Runnable_KeyM_KeyM_Update_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_KeyM_KeyM_Update_Start
#endif
#if defined(Rte_Runnable_KeyM_KeyM_Update_Start)
#undef Rte_Runnable_KeyM_KeyM_Update_Start
extern void Rte_Runnable_KeyM_KeyM_Update_Start(void);
#else
#define Rte_Runnable_KeyM_KeyM_Update_Start() ((void)(0))
#endif /* Rte_Runnable_KeyM_KeyM_Update_Start */

#if defined(Rte_Runnable_Os_Master_Os_MeasureCPULoad_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Os_Master_Os_MeasureCPULoad_Return
#endif
#if defined(Rte_Runnable_Os_Master_Os_MeasureCPULoad_Return)
#undef Rte_Runnable_Os_Master_Os_MeasureCPULoad_Return
extern void Rte_Runnable_Os_Master_Os_MeasureCPULoad_Return(void);
#else
#define Rte_Runnable_Os_Master_Os_MeasureCPULoad_Return() ((void)(0))
#endif /* Rte_Runnable_Os_Master_Os_MeasureCPULoad_Return */

#if defined(Rte_Runnable_Os_Master_Os_MeasureCPULoad_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_Os_Master_Os_MeasureCPULoad_Start
#endif
#if defined(Rte_Runnable_Os_Master_Os_MeasureCPULoad_Start)
#undef Rte_Runnable_Os_Master_Os_MeasureCPULoad_Start
extern void Rte_Runnable_Os_Master_Os_MeasureCPULoad_Start(void);
#else
#define Rte_Runnable_Os_Master_Os_MeasureCPULoad_Start() ((void)(0))
#endif /* Rte_Runnable_Os_Master_Os_MeasureCPULoad_Start */

#if defined(Rte_Runnable_SWC_AppMode_AppMode_CanSMBorStateSwitched_FD_CAN_1_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_AppMode_AppMode_CanSMBorStateSwitched_FD_CAN_1_Return
#endif
#if defined(Rte_Runnable_SWC_AppMode_AppMode_CanSMBorStateSwitched_FD_CAN_1_Return)
#undef Rte_Runnable_SWC_AppMode_AppMode_CanSMBorStateSwitched_FD_CAN_1_Return
extern void Rte_Runnable_SWC_AppMode_AppMode_CanSMBorStateSwitched_FD_CAN_1_Return(void);
#else
#define Rte_Runnable_SWC_AppMode_AppMode_CanSMBorStateSwitched_FD_CAN_1_Return() ((void)(0))
#endif /* Rte_Runnable_SWC_AppMode_AppMode_CanSMBorStateSwitched_FD_CAN_1_Return */

#if defined(Rte_Runnable_SWC_AppMode_AppMode_CanSMBorStateSwitched_FD_CAN_1_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_AppMode_AppMode_CanSMBorStateSwitched_FD_CAN_1_Start
#endif
#if defined(Rte_Runnable_SWC_AppMode_AppMode_CanSMBorStateSwitched_FD_CAN_1_Start)
#undef Rte_Runnable_SWC_AppMode_AppMode_CanSMBorStateSwitched_FD_CAN_1_Start
extern void Rte_Runnable_SWC_AppMode_AppMode_CanSMBorStateSwitched_FD_CAN_1_Start(void);
#else
#define Rte_Runnable_SWC_AppMode_AppMode_CanSMBorStateSwitched_FD_CAN_1_Start() ((void)(0))
#endif /* Rte_Runnable_SWC_AppMode_AppMode_CanSMBorStateSwitched_FD_CAN_1_Start */

#if defined(Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_FD_CAN_1_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_FD_CAN_1_Return
#endif
#if defined(Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_FD_CAN_1_Return)
#undef Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_FD_CAN_1_Return
extern void Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_FD_CAN_1_Return(void);
#else
#define Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_FD_CAN_1_Return() ((void)(0))
#endif /* Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_FD_CAN_1_Return */

#if defined(Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_FD_CAN_1_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_FD_CAN_1_Start
#endif
#if defined(Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_FD_CAN_1_Start)
#undef Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_FD_CAN_1_Start
extern void Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_FD_CAN_1_Start(void);
#else
#define Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_FD_CAN_1_Start() ((void)(0))
#endif /* Rte_Runnable_SWC_AppMode_AppMode_ComMModeSwitched_FD_CAN_1_Start */

#if defined(Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Return
#endif
#if defined(Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Return)
#undef Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Return
extern void Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Return(void);
#else
#define Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Return() ((void)(0))
#endif /* Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Return */

#if defined(Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Start
#endif
#if defined(Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Start)
#undef Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Start
extern void Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Start(void);
#else
#define Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Start() ((void)(0))
#endif /* Rte_Runnable_SWC_AppMode_AppMode_EcuModeSwitched_Start */

#if defined(Rte_Runnable_SWC_AppMode_AppMode_InitCompleted_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_AppMode_AppMode_InitCompleted_Return
#endif
#if defined(Rte_Runnable_SWC_AppMode_AppMode_InitCompleted_Return)
#undef Rte_Runnable_SWC_AppMode_AppMode_InitCompleted_Return
extern void Rte_Runnable_SWC_AppMode_AppMode_InitCompleted_Return(void);
#else
#define Rte_Runnable_SWC_AppMode_AppMode_InitCompleted_Return() ((void)(0))
#endif /* Rte_Runnable_SWC_AppMode_AppMode_InitCompleted_Return */

#if defined(Rte_Runnable_SWC_AppMode_AppMode_InitCompleted_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_AppMode_AppMode_InitCompleted_Start
#endif
#if defined(Rte_Runnable_SWC_AppMode_AppMode_InitCompleted_Start)
#undef Rte_Runnable_SWC_AppMode_AppMode_InitCompleted_Start
extern void Rte_Runnable_SWC_AppMode_AppMode_InitCompleted_Start(void);
#else
#define Rte_Runnable_SWC_AppMode_AppMode_InitCompleted_Start() ((void)(0))
#endif /* Rte_Runnable_SWC_AppMode_AppMode_InitCompleted_Start */

#if defined(Rte_Runnable_SWC_AppMode_AppMode_Test_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_AppMode_AppMode_Test_Return
#endif
#if defined(Rte_Runnable_SWC_AppMode_AppMode_Test_Return)
#undef Rte_Runnable_SWC_AppMode_AppMode_Test_Return
extern void Rte_Runnable_SWC_AppMode_AppMode_Test_Return(void);
#else
#define Rte_Runnable_SWC_AppMode_AppMode_Test_Return() ((void)(0))
#endif /* Rte_Runnable_SWC_AppMode_AppMode_Test_Return */

#if defined(Rte_Runnable_SWC_AppMode_AppMode_Test_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_AppMode_AppMode_Test_Start
#endif
#if defined(Rte_Runnable_SWC_AppMode_AppMode_Test_Start)
#undef Rte_Runnable_SWC_AppMode_AppMode_Test_Start
extern void Rte_Runnable_SWC_AppMode_AppMode_Test_Start(void);
#else
#define Rte_Runnable_SWC_AppMode_AppMode_Test_Start() ((void)(0))
#endif /* Rte_Runnable_SWC_AppMode_AppMode_Test_Start */

#if defined(Rte_Runnable_SWC_AppMode_AppMode_WakeupEventValidated_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_AppMode_AppMode_WakeupEventValidated_Return
#endif
#if defined(Rte_Runnable_SWC_AppMode_AppMode_WakeupEventValidated_Return)
#undef Rte_Runnable_SWC_AppMode_AppMode_WakeupEventValidated_Return
extern void Rte_Runnable_SWC_AppMode_AppMode_WakeupEventValidated_Return(void);
#else
#define Rte_Runnable_SWC_AppMode_AppMode_WakeupEventValidated_Return() ((void)(0))
#endif /* Rte_Runnable_SWC_AppMode_AppMode_WakeupEventValidated_Return */

#if defined(Rte_Runnable_SWC_AppMode_AppMode_WakeupEventValidated_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_AppMode_AppMode_WakeupEventValidated_Start
#endif
#if defined(Rte_Runnable_SWC_AppMode_AppMode_WakeupEventValidated_Start)
#undef Rte_Runnable_SWC_AppMode_AppMode_WakeupEventValidated_Start
extern void Rte_Runnable_SWC_AppMode_AppMode_WakeupEventValidated_Start(void);
#else
#define Rte_Runnable_SWC_AppMode_AppMode_WakeupEventValidated_Start() ((void)(0))
#endif /* Rte_Runnable_SWC_AppMode_AppMode_WakeupEventValidated_Start */

#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_CompareKey_L1_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_CompareKey_L1_Return
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_CompareKey_L1_Return)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_CompareKey_L1_Return
extern void Rte_Runnable_SWC_DiagnosticService_AppDcm_CompareKey_L1_Return(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_AppDcm_CompareKey_L1_Return() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_AppDcm_CompareKey_L1_Return */

#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_CompareKey_L1_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_CompareKey_L1_Start
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_CompareKey_L1_Start)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_CompareKey_L1_Start
extern void Rte_Runnable_SWC_DiagnosticService_AppDcm_CompareKey_L1_Start(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_AppDcm_CompareKey_L1_Start() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_AppDcm_CompareKey_L1_Start */

#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_DiagnosticSessionControlNotification_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_DiagnosticSessionControlNotification_Return
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_DiagnosticSessionControlNotification_Return)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_DiagnosticSessionControlNotification_Return
extern void Rte_Runnable_SWC_DiagnosticService_AppDcm_DiagnosticSessionControlNotification_Return(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_AppDcm_DiagnosticSessionControlNotification_Return() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_AppDcm_DiagnosticSessionControlNotification_Return */

#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_DiagnosticSessionControlNotification_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_DiagnosticSessionControlNotification_Start
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_DiagnosticSessionControlNotification_Start)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_DiagnosticSessionControlNotification_Start
extern void Rte_Runnable_SWC_DiagnosticService_AppDcm_DiagnosticSessionControlNotification_Start(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_AppDcm_DiagnosticSessionControlNotification_Start() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_AppDcm_DiagnosticSessionControlNotification_Start */

#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSecurityAttemptCounter_L1_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSecurityAttemptCounter_L1_Return
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSecurityAttemptCounter_L1_Return)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSecurityAttemptCounter_L1_Return
extern void Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSecurityAttemptCounter_L1_Return(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSecurityAttemptCounter_L1_Return() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSecurityAttemptCounter_L1_Return */

#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSecurityAttemptCounter_L1_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSecurityAttemptCounter_L1_Start
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSecurityAttemptCounter_L1_Start)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSecurityAttemptCounter_L1_Start
extern void Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSecurityAttemptCounter_L1_Start(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSecurityAttemptCounter_L1_Start() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSecurityAttemptCounter_L1_Start */

#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSeed_L1_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSeed_L1_Return
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSeed_L1_Return)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSeed_L1_Return
extern void Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSeed_L1_Return(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSeed_L1_Return() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSeed_L1_Return */

#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSeed_L1_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSeed_L1_Start
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSeed_L1_Start)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSeed_L1_Start
extern void Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSeed_L1_Start(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSeed_L1_Start() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_AppDcm_GetSeed_L1_Start */

#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_Runnable_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_Runnable_Return
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_Runnable_Return)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_Runnable_Return
extern void Rte_Runnable_SWC_DiagnosticService_AppDcm_Runnable_Return(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_AppDcm_Runnable_Return() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_AppDcm_Runnable_Return */

#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_Runnable_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_Runnable_Start
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_Runnable_Start)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_Runnable_Start
extern void Rte_Runnable_SWC_DiagnosticService_AppDcm_Runnable_Start(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_AppDcm_Runnable_Start() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_AppDcm_Runnable_Start */

#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_SetSecurityAttemptCounter_L1_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_SetSecurityAttemptCounter_L1_Return
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_SetSecurityAttemptCounter_L1_Return)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_SetSecurityAttemptCounter_L1_Return
extern void Rte_Runnable_SWC_DiagnosticService_AppDcm_SetSecurityAttemptCounter_L1_Return(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_AppDcm_SetSecurityAttemptCounter_L1_Return() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_AppDcm_SetSecurityAttemptCounter_L1_Return */

#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_SetSecurityAttemptCounter_L1_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_SetSecurityAttemptCounter_L1_Start
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_SetSecurityAttemptCounter_L1_Start)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_SetSecurityAttemptCounter_L1_Start
extern void Rte_Runnable_SWC_DiagnosticService_AppDcm_SetSecurityAttemptCounter_L1_Start(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_AppDcm_SetSecurityAttemptCounter_L1_Start() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_AppDcm_SetSecurityAttemptCounter_L1_Start */

#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_StartProtocol_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_StartProtocol_Return
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_StartProtocol_Return)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_StartProtocol_Return
extern void Rte_Runnable_SWC_DiagnosticService_AppDcm_StartProtocol_Return(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_AppDcm_StartProtocol_Return() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_AppDcm_StartProtocol_Return */

#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_StartProtocol_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_StartProtocol_Start
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_StartProtocol_Start)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_StartProtocol_Start
extern void Rte_Runnable_SWC_DiagnosticService_AppDcm_StartProtocol_Start(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_AppDcm_StartProtocol_Start() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_AppDcm_StartProtocol_Start */

#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_StopProtocol_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_StopProtocol_Return
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_StopProtocol_Return)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_StopProtocol_Return
extern void Rte_Runnable_SWC_DiagnosticService_AppDcm_StopProtocol_Return(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_AppDcm_StopProtocol_Return() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_AppDcm_StopProtocol_Return */

#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_StopProtocol_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_StopProtocol_Start
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_StopProtocol_Start)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_StopProtocol_Start
extern void Rte_Runnable_SWC_DiagnosticService_AppDcm_StopProtocol_Start(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_AppDcm_StopProtocol_Start() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_AppDcm_StopProtocol_Start */

#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestDownload_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestDownload_Return
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestDownload_Return)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestDownload_Return
extern void Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestDownload_Return(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestDownload_Return() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestDownload_Return */

#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestDownload_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestDownload_Start
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestDownload_Start)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestDownload_Start
extern void Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestDownload_Start(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestDownload_Start() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestDownload_Start */

#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestTransferExit_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestTransferExit_Return
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestTransferExit_Return)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestTransferExit_Return
extern void Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestTransferExit_Return(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestTransferExit_Return() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestTransferExit_Return */

#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestTransferExit_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestTransferExit_Start
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestTransferExit_Start)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestTransferExit_Start
extern void Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestTransferExit_Start(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestTransferExit_Start() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestTransferExit_Start */

#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestUpload_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestUpload_Return
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestUpload_Return)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestUpload_Return
extern void Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestUpload_Return(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestUpload_Return() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestUpload_Return */

#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestUpload_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestUpload_Start
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestUpload_Start)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestUpload_Start
extern void Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestUpload_Start(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestUpload_Start() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessRequestUpload_Start */

#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataRead_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataRead_Return
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataRead_Return)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataRead_Return
extern void Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataRead_Return(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataRead_Return() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataRead_Return */

#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataRead_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataRead_Start
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataRead_Start)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataRead_Start
extern void Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataRead_Start(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataRead_Start() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataRead_Start */

#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataWrite_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataWrite_Return
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataWrite_Return)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataWrite_Return
extern void Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataWrite_Return(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataWrite_Return() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataWrite_Return */

#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataWrite_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataWrite_Start
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataWrite_Start)
#undef Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataWrite_Start
extern void Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataWrite_Start(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataWrite_Start() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_AppDcm_UploadDownloadServices_ProcessTransferDataWrite_Start */

#if defined(Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Confirmation_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Confirmation_Return
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Confirmation_Return)
#undef Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Confirmation_Return
extern void Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Confirmation_Return(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Confirmation_Return() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Confirmation_Return */

#if defined(Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Confirmation_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Confirmation_Start
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Confirmation_Start)
#undef Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Confirmation_Start
extern void Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Confirmation_Start(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Confirmation_Start() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Confirmation_Start */

#if defined(Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Indication_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Indication_Return
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Indication_Return)
#undef Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Indication_Return
extern void Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Indication_Return(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Indication_Return() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Indication_Return */

#if defined(Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Indication_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Indication_Start
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Indication_Start)
#undef Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Indication_Start
extern void Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Indication_Start(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Indication_Start() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_ServiceRequestManufacturerNotification_Indication_Start */

#if defined(Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Confirmation_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Confirmation_Return
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Confirmation_Return)
#undef Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Confirmation_Return
extern void Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Confirmation_Return(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Confirmation_Return() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Confirmation_Return */

#if defined(Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Confirmation_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Confirmation_Start
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Confirmation_Start)
#undef Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Confirmation_Start
extern void Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Confirmation_Start(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Confirmation_Start() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Confirmation_Start */

#if defined(Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Indication_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Indication_Return
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Indication_Return)
#undef Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Indication_Return
extern void Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Indication_Return(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Indication_Return() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Indication_Return */

#if defined(Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Indication_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Indication_Start
#endif
#if defined(Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Indication_Start)
#undef Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Indication_Start
extern void Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Indication_Start(void);
#else
#define Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Indication_Start() ((void)(0))
#endif /* Rte_Runnable_SWC_DiagnosticService_ServiceRequestSupplierNotification_Indication_Start */

#if defined(Rte_Runnable_SWC_WdgMTest_RE_WdgMTestGlobalMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_WdgMTest_RE_WdgMTestGlobalMode_Return
#endif
#if defined(Rte_Runnable_SWC_WdgMTest_RE_WdgMTestGlobalMode_Return)
#undef Rte_Runnable_SWC_WdgMTest_RE_WdgMTestGlobalMode_Return
extern void Rte_Runnable_SWC_WdgMTest_RE_WdgMTestGlobalMode_Return(void);
#else
#define Rte_Runnable_SWC_WdgMTest_RE_WdgMTestGlobalMode_Return() ((void)(0))
#endif /* Rte_Runnable_SWC_WdgMTest_RE_WdgMTestGlobalMode_Return */

#if defined(Rte_Runnable_SWC_WdgMTest_RE_WdgMTestGlobalMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_WdgMTest_RE_WdgMTestGlobalMode_Start
#endif
#if defined(Rte_Runnable_SWC_WdgMTest_RE_WdgMTestGlobalMode_Start)
#undef Rte_Runnable_SWC_WdgMTest_RE_WdgMTestGlobalMode_Start
extern void Rte_Runnable_SWC_WdgMTest_RE_WdgMTestGlobalMode_Start(void);
#else
#define Rte_Runnable_SWC_WdgMTest_RE_WdgMTestGlobalMode_Start() ((void)(0))
#endif /* Rte_Runnable_SWC_WdgMTest_RE_WdgMTestGlobalMode_Start */

#if defined(Rte_Runnable_SWC_WdgMTest_RE_WdgMTest_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_WdgMTest_RE_WdgMTest_Return
#endif
#if defined(Rte_Runnable_SWC_WdgMTest_RE_WdgMTest_Return)
#undef Rte_Runnable_SWC_WdgMTest_RE_WdgMTest_Return
extern void Rte_Runnable_SWC_WdgMTest_RE_WdgMTest_Return(void);
#else
#define Rte_Runnable_SWC_WdgMTest_RE_WdgMTest_Return() ((void)(0))
#endif /* Rte_Runnable_SWC_WdgMTest_RE_WdgMTest_Return */

#if defined(Rte_Runnable_SWC_WdgMTest_RE_WdgMTest_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_SWC_WdgMTest_RE_WdgMTest_Start
#endif
#if defined(Rte_Runnable_SWC_WdgMTest_RE_WdgMTest_Start)
#undef Rte_Runnable_SWC_WdgMTest_RE_WdgMTest_Start
extern void Rte_Runnable_SWC_WdgMTest_RE_WdgMTest_Start(void);
#else
#define Rte_Runnable_SWC_WdgMTest_RE_WdgMTest_Start() ((void)(0))
#endif /* Rte_Runnable_SWC_WdgMTest_RE_WdgMTest_Start */

#if defined(Rte_Runnable_WdgM_WdgM_CheckpointReached_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_WdgM_WdgM_CheckpointReached_Return
#endif
#if defined(Rte_Runnable_WdgM_WdgM_CheckpointReached_Return)
#undef Rte_Runnable_WdgM_WdgM_CheckpointReached_Return
extern void Rte_Runnable_WdgM_WdgM_CheckpointReached_Return(void);
#else
#define Rte_Runnable_WdgM_WdgM_CheckpointReached_Return() ((void)(0))
#endif /* Rte_Runnable_WdgM_WdgM_CheckpointReached_Return */

#if defined(Rte_Runnable_WdgM_WdgM_CheckpointReached_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_WdgM_WdgM_CheckpointReached_Start
#endif
#if defined(Rte_Runnable_WdgM_WdgM_CheckpointReached_Start)
#undef Rte_Runnable_WdgM_WdgM_CheckpointReached_Start
extern void Rte_Runnable_WdgM_WdgM_CheckpointReached_Start(void);
#else
#define Rte_Runnable_WdgM_WdgM_CheckpointReached_Start() ((void)(0))
#endif /* Rte_Runnable_WdgM_WdgM_CheckpointReached_Start */

#if defined(Rte_Runnable_WdgM_WdgM_GetFirstExpiredSEID_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_WdgM_WdgM_GetFirstExpiredSEID_Return
#endif
#if defined(Rte_Runnable_WdgM_WdgM_GetFirstExpiredSEID_Return)
#undef Rte_Runnable_WdgM_WdgM_GetFirstExpiredSEID_Return
extern void Rte_Runnable_WdgM_WdgM_GetFirstExpiredSEID_Return(void);
#else
#define Rte_Runnable_WdgM_WdgM_GetFirstExpiredSEID_Return() ((void)(0))
#endif /* Rte_Runnable_WdgM_WdgM_GetFirstExpiredSEID_Return */

#if defined(Rte_Runnable_WdgM_WdgM_GetFirstExpiredSEID_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_WdgM_WdgM_GetFirstExpiredSEID_Start
#endif
#if defined(Rte_Runnable_WdgM_WdgM_GetFirstExpiredSEID_Start)
#undef Rte_Runnable_WdgM_WdgM_GetFirstExpiredSEID_Start
extern void Rte_Runnable_WdgM_WdgM_GetFirstExpiredSEID_Start(void);
#else
#define Rte_Runnable_WdgM_WdgM_GetFirstExpiredSEID_Start() ((void)(0))
#endif /* Rte_Runnable_WdgM_WdgM_GetFirstExpiredSEID_Start */

#if defined(Rte_Runnable_WdgM_WdgM_GetGlobalStatus_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_WdgM_WdgM_GetGlobalStatus_Return
#endif
#if defined(Rte_Runnable_WdgM_WdgM_GetGlobalStatus_Return)
#undef Rte_Runnable_WdgM_WdgM_GetGlobalStatus_Return
extern void Rte_Runnable_WdgM_WdgM_GetGlobalStatus_Return(void);
#else
#define Rte_Runnable_WdgM_WdgM_GetGlobalStatus_Return() ((void)(0))
#endif /* Rte_Runnable_WdgM_WdgM_GetGlobalStatus_Return */

#if defined(Rte_Runnable_WdgM_WdgM_GetGlobalStatus_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_WdgM_WdgM_GetGlobalStatus_Start
#endif
#if defined(Rte_Runnable_WdgM_WdgM_GetGlobalStatus_Start)
#undef Rte_Runnable_WdgM_WdgM_GetGlobalStatus_Start
extern void Rte_Runnable_WdgM_WdgM_GetGlobalStatus_Start(void);
#else
#define Rte_Runnable_WdgM_WdgM_GetGlobalStatus_Start() ((void)(0))
#endif /* Rte_Runnable_WdgM_WdgM_GetGlobalStatus_Start */

#if defined(Rte_Runnable_WdgM_WdgM_GetLocalStatus_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_WdgM_WdgM_GetLocalStatus_Return
#endif
#if defined(Rte_Runnable_WdgM_WdgM_GetLocalStatus_Return)
#undef Rte_Runnable_WdgM_WdgM_GetLocalStatus_Return
extern void Rte_Runnable_WdgM_WdgM_GetLocalStatus_Return(void);
#else
#define Rte_Runnable_WdgM_WdgM_GetLocalStatus_Return() ((void)(0))
#endif /* Rte_Runnable_WdgM_WdgM_GetLocalStatus_Return */

#if defined(Rte_Runnable_WdgM_WdgM_GetLocalStatus_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_WdgM_WdgM_GetLocalStatus_Start
#endif
#if defined(Rte_Runnable_WdgM_WdgM_GetLocalStatus_Start)
#undef Rte_Runnable_WdgM_WdgM_GetLocalStatus_Start
extern void Rte_Runnable_WdgM_WdgM_GetLocalStatus_Start(void);
#else
#define Rte_Runnable_WdgM_WdgM_GetLocalStatus_Start() ((void)(0))
#endif /* Rte_Runnable_WdgM_WdgM_GetLocalStatus_Start */

#if defined(Rte_Runnable_WdgM_WdgM_GetMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_WdgM_WdgM_GetMode_Return
#endif
#if defined(Rte_Runnable_WdgM_WdgM_GetMode_Return)
#undef Rte_Runnable_WdgM_WdgM_GetMode_Return
extern void Rte_Runnable_WdgM_WdgM_GetMode_Return(void);
#else
#define Rte_Runnable_WdgM_WdgM_GetMode_Return() ((void)(0))
#endif /* Rte_Runnable_WdgM_WdgM_GetMode_Return */

#if defined(Rte_Runnable_WdgM_WdgM_GetMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_WdgM_WdgM_GetMode_Start
#endif
#if defined(Rte_Runnable_WdgM_WdgM_GetMode_Start)
#undef Rte_Runnable_WdgM_WdgM_GetMode_Start
extern void Rte_Runnable_WdgM_WdgM_GetMode_Start(void);
#else
#define Rte_Runnable_WdgM_WdgM_GetMode_Start() ((void)(0))
#endif /* Rte_Runnable_WdgM_WdgM_GetMode_Start */

#if defined(Rte_Runnable_WdgM_WdgM_MainFunction_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_WdgM_WdgM_MainFunction_Return
#endif
#if defined(Rte_Runnable_WdgM_WdgM_MainFunction_Return)
#undef Rte_Runnable_WdgM_WdgM_MainFunction_Return
extern void Rte_Runnable_WdgM_WdgM_MainFunction_Return(void);
#else
#define Rte_Runnable_WdgM_WdgM_MainFunction_Return() ((void)(0))
#endif /* Rte_Runnable_WdgM_WdgM_MainFunction_Return */

#if defined(Rte_Runnable_WdgM_WdgM_MainFunction_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_WdgM_WdgM_MainFunction_Start
#endif
#if defined(Rte_Runnable_WdgM_WdgM_MainFunction_Start)
#undef Rte_Runnable_WdgM_WdgM_MainFunction_Start
extern void Rte_Runnable_WdgM_WdgM_MainFunction_Start(void);
#else
#define Rte_Runnable_WdgM_WdgM_MainFunction_Start() ((void)(0))
#endif /* Rte_Runnable_WdgM_WdgM_MainFunction_Start */

#if defined(Rte_Runnable_WdgM_WdgM_PerformReset_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_WdgM_WdgM_PerformReset_Return
#endif
#if defined(Rte_Runnable_WdgM_WdgM_PerformReset_Return)
#undef Rte_Runnable_WdgM_WdgM_PerformReset_Return
extern void Rte_Runnable_WdgM_WdgM_PerformReset_Return(void);
#else
#define Rte_Runnable_WdgM_WdgM_PerformReset_Return() ((void)(0))
#endif /* Rte_Runnable_WdgM_WdgM_PerformReset_Return */

#if defined(Rte_Runnable_WdgM_WdgM_PerformReset_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_WdgM_WdgM_PerformReset_Start
#endif
#if defined(Rte_Runnable_WdgM_WdgM_PerformReset_Start)
#undef Rte_Runnable_WdgM_WdgM_PerformReset_Start
extern void Rte_Runnable_WdgM_WdgM_PerformReset_Start(void);
#else
#define Rte_Runnable_WdgM_WdgM_PerformReset_Start() ((void)(0))
#endif /* Rte_Runnable_WdgM_WdgM_PerformReset_Start */

#if defined(Rte_Runnable_WdgM_WdgM_SetMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_WdgM_WdgM_SetMode_Return
#endif
#if defined(Rte_Runnable_WdgM_WdgM_SetMode_Return)
#undef Rte_Runnable_WdgM_WdgM_SetMode_Return
extern void Rte_Runnable_WdgM_WdgM_SetMode_Return(void);
#else
#define Rte_Runnable_WdgM_WdgM_SetMode_Return() ((void)(0))
#endif /* Rte_Runnable_WdgM_WdgM_SetMode_Return */

#if defined(Rte_Runnable_WdgM_WdgM_SetMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Runnable_WdgM_WdgM_SetMode_Start
#endif
#if defined(Rte_Runnable_WdgM_WdgM_SetMode_Start)
#undef Rte_Runnable_WdgM_WdgM_SetMode_Start
extern void Rte_Runnable_WdgM_WdgM_SetMode_Start(void);
#else
#define Rte_Runnable_WdgM_WdgM_SetMode_Start() ((void)(0))
#endif /* Rte_Runnable_WdgM_WdgM_SetMode_Start */

#if defined(Rte_StartHook_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_StartHook_Return
#endif
#if defined(Rte_StartHook_Return)
#undef Rte_StartHook_Return
extern void Rte_StartHook_Return(void);
#else
#define Rte_StartHook_Return() ((void)(0))
#endif /* Rte_StartHook_Return */

#if defined(Rte_StartHook_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_StartHook_Start
#endif
#if defined(Rte_StartHook_Start)
#undef Rte_StartHook_Start
extern void Rte_StartHook_Start(void);
#else
#define Rte_StartHook_Start() ((void)(0))
#endif /* Rte_StartHook_Start */

#if defined(Rte_StopHook_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_StopHook_Return
#endif
#if defined(Rte_StopHook_Return)
#undef Rte_StopHook_Return
extern void Rte_StopHook_Return(void);
#else
#define Rte_StopHook_Return() ((void)(0))
#endif /* Rte_StopHook_Return */

#if defined(Rte_StopHook_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_StopHook_Start
#endif
#if defined(Rte_StopHook_Start)
#undef Rte_StopHook_Start
extern void Rte_StopHook_Start(void);
#else
#define Rte_StopHook_Start() ((void)(0))
#endif /* Rte_StopHook_Start */

#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Return
#endif
#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Return)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Return
extern void Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Return(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Return(Data) ((void)(0))
#endif /* Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Return */

#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Start
#endif
#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Start)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Start
extern void Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Start(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Start(Data) ((void)(0))
#endif /* Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1_Start */

#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1_Return
#endif
#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1_Return)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1_Return
extern void Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1_Return(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1_Return(Data) ((void)(0))
#endif /* Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1_Return */

#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1_Start
#endif
#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1_Start)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1_Start
extern void Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1_Start(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1_Start(Data) ((void)(0))
#endif /* Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_CanSMState_FD_CAN_1_CanSMState_FD_CAN_1_Start */

#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return
#endif
#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return
extern void Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return(Data) ((void)(0))
#endif /* Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return */

#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start
#endif
#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start
extern void Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start(Data) ((void)(0))
#endif /* Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start */

#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Return
#endif
#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Return)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Return
extern void Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Return(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Return(Data) ((void)(0))
#endif /* Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Return */

#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Start
#endif
#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Start)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Start
extern void Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Start(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Start(Data) ((void)(0))
#endif /* Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Dcm_CommunicationControlModeSwitchInterface_ComMChannel_FD_CAN_1_Start */

#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_ControlDTCSettingModeSwitchInterface_Dcm_ControlDTCSettingModeSwitchInterface_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_ControlDTCSettingModeSwitchInterface_Dcm_ControlDTCSettingModeSwitchInterface_Return
#endif
#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_ControlDTCSettingModeSwitchInterface_Dcm_ControlDTCSettingModeSwitchInterface_Return)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_ControlDTCSettingModeSwitchInterface_Dcm_ControlDTCSettingModeSwitchInterface_Return
extern void Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_ControlDTCSettingModeSwitchInterface_Dcm_ControlDTCSettingModeSwitchInterface_Return(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_ControlDTCSettingModeSwitchInterface_Dcm_ControlDTCSettingModeSwitchInterface_Return(Data) ((void)(0))
#endif /* Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_ControlDTCSettingModeSwitchInterface_Dcm_ControlDTCSettingModeSwitchInterface_Return */

#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_ControlDTCSettingModeSwitchInterface_Dcm_ControlDTCSettingModeSwitchInterface_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_ControlDTCSettingModeSwitchInterface_Dcm_ControlDTCSettingModeSwitchInterface_Start
#endif
#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_ControlDTCSettingModeSwitchInterface_Dcm_ControlDTCSettingModeSwitchInterface_Start)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_ControlDTCSettingModeSwitchInterface_Dcm_ControlDTCSettingModeSwitchInterface_Start
extern void Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_ControlDTCSettingModeSwitchInterface_Dcm_ControlDTCSettingModeSwitchInterface_Start(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_ControlDTCSettingModeSwitchInterface_Dcm_ControlDTCSettingModeSwitchInterface_Start(Data) ((void)(0))
#endif /* Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_ControlDTCSettingModeSwitchInterface_Dcm_ControlDTCSettingModeSwitchInterface_Start */

#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface_Return
#endif
#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface_Return)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface_Return
extern void Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface_Return(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface_Return(Data) ((void)(0))
#endif /* Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface_Return */

#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface_Start
#endif
#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface_Start)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface_Start
extern void Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface_Start(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface_Start(Data) ((void)(0))
#endif /* Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface_Start */

#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface_Return
#endif
#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface_Return)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface_Return
extern void Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface_Return(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface_Return(Data) ((void)(0))
#endif /* Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface_Return */

#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface_Start
#endif
#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface_Start)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface_Start
extern void Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface_Start(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface_Start(Data) ((void)(0))
#endif /* Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_Dcm_EcuResetModeSwitchInterface_Dcm_EcuResetModeSwitchInterface_Start */

#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_InitState_InitState_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_InitState_InitState_Return
#endif
#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_InitState_InitState_Return)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_InitState_InitState_Return
extern void Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_InitState_InitState_Return(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_InitState_InitState_Return(Data) ((void)(0))
#endif /* Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_InitState_InitState_Return */

#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_InitState_InitState_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_InitState_InitState_Start
#endif
#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_InitState_InitState_Start)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_InitState_InitState_Start
extern void Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_InitState_InitState_Start(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_InitState_InitState_Start(Data) ((void)(0))
#endif /* Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_InitState_InitState_Start */

#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent_Return
#endif
#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent_Return)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent_Return
extern void Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent_Return(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent_Return(Data) ((void)(0))
#endif /* Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent_Return */

#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent_Start
#endif
#if defined(Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent_Start)
#undef Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent_Start
extern void Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent_Start(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent_Start(Data) ((void)(0))
#endif /* Rte_SwitchHook_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent_Start */

#if defined(Rte_SwitchHook_ComM_UM_ComMUser_FD_CAN_1_currentMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_SwitchHook_ComM_UM_ComMUser_FD_CAN_1_currentMode_Return
#endif
#if defined(Rte_SwitchHook_ComM_UM_ComMUser_FD_CAN_1_currentMode_Return)
#undef Rte_SwitchHook_ComM_UM_ComMUser_FD_CAN_1_currentMode_Return
extern void Rte_SwitchHook_ComM_UM_ComMUser_FD_CAN_1_currentMode_Return(CONST(ComM_ModeType, RTE_APPL_CONST) Data);
#else
#define Rte_SwitchHook_ComM_UM_ComMUser_FD_CAN_1_currentMode_Return(Data) ((void)(0))
#endif /* Rte_SwitchHook_ComM_UM_ComMUser_FD_CAN_1_currentMode_Return */

#if defined(Rte_SwitchHook_ComM_UM_ComMUser_FD_CAN_1_currentMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_SwitchHook_ComM_UM_ComMUser_FD_CAN_1_currentMode_Start
#endif
#if defined(Rte_SwitchHook_ComM_UM_ComMUser_FD_CAN_1_currentMode_Start)
#undef Rte_SwitchHook_ComM_UM_ComMUser_FD_CAN_1_currentMode_Start
extern void Rte_SwitchHook_ComM_UM_ComMUser_FD_CAN_1_currentMode_Start(CONST(ComM_ModeType, RTE_APPL_CONST) Data);
#else
#define Rte_SwitchHook_ComM_UM_ComMUser_FD_CAN_1_currentMode_Start(Data) ((void)(0))
#endif /* Rte_SwitchHook_ComM_UM_ComMUser_FD_CAN_1_currentMode_Start */

#if defined(Rte_SwitchHook_EcuM_currentMode_currentMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_SwitchHook_EcuM_currentMode_currentMode_Return
#endif
#if defined(Rte_SwitchHook_EcuM_currentMode_currentMode_Return)
#undef Rte_SwitchHook_EcuM_currentMode_currentMode_Return
extern void Rte_SwitchHook_EcuM_currentMode_currentMode_Return(CONST(EcuM_StateType, RTE_APPL_CONST) Data);
#else
#define Rte_SwitchHook_EcuM_currentMode_currentMode_Return(Data) ((void)(0))
#endif /* Rte_SwitchHook_EcuM_currentMode_currentMode_Return */

#if defined(Rte_SwitchHook_EcuM_currentMode_currentMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_SwitchHook_EcuM_currentMode_currentMode_Start
#endif
#if defined(Rte_SwitchHook_EcuM_currentMode_currentMode_Start)
#undef Rte_SwitchHook_EcuM_currentMode_currentMode_Start
extern void Rte_SwitchHook_EcuM_currentMode_currentMode_Start(CONST(EcuM_StateType, RTE_APPL_CONST) Data);
#else
#define Rte_SwitchHook_EcuM_currentMode_currentMode_Start(Data) ((void)(0))
#endif /* Rte_SwitchHook_EcuM_currentMode_currentMode_Start */

#if defined(Rte_SwitchHook_WdgM_globalMode_currentMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_SwitchHook_WdgM_globalMode_currentMode_Return
#endif
#if defined(Rte_SwitchHook_WdgM_globalMode_currentMode_Return)
#undef Rte_SwitchHook_WdgM_globalMode_currentMode_Return
extern void Rte_SwitchHook_WdgM_globalMode_currentMode_Return(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define Rte_SwitchHook_WdgM_globalMode_currentMode_Return(Data) ((void)(0))
#endif /* Rte_SwitchHook_WdgM_globalMode_currentMode_Return */

#if defined(Rte_SwitchHook_WdgM_globalMode_currentMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_SwitchHook_WdgM_globalMode_currentMode_Start
#endif
#if defined(Rte_SwitchHook_WdgM_globalMode_currentMode_Start)
#undef Rte_SwitchHook_WdgM_globalMode_currentMode_Start
extern void Rte_SwitchHook_WdgM_globalMode_currentMode_Start(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define Rte_SwitchHook_WdgM_globalMode_currentMode_Start(Data) ((void)(0))
#endif /* Rte_SwitchHook_WdgM_globalMode_currentMode_Start */

#if defined(Rte_SwitchHook_WdgM_mode_SE_Init_currentMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_SwitchHook_WdgM_mode_SE_Init_currentMode_Return
#endif
#if defined(Rte_SwitchHook_WdgM_mode_SE_Init_currentMode_Return)
#undef Rte_SwitchHook_WdgM_mode_SE_Init_currentMode_Return
extern void Rte_SwitchHook_WdgM_mode_SE_Init_currentMode_Return(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define Rte_SwitchHook_WdgM_mode_SE_Init_currentMode_Return(Data) ((void)(0))
#endif /* Rte_SwitchHook_WdgM_mode_SE_Init_currentMode_Return */

#if defined(Rte_SwitchHook_WdgM_mode_SE_Init_currentMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_SwitchHook_WdgM_mode_SE_Init_currentMode_Start
#endif
#if defined(Rte_SwitchHook_WdgM_mode_SE_Init_currentMode_Start)
#undef Rte_SwitchHook_WdgM_mode_SE_Init_currentMode_Start
extern void Rte_SwitchHook_WdgM_mode_SE_Init_currentMode_Start(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define Rte_SwitchHook_WdgM_mode_SE_Init_currentMode_Start(Data) ((void)(0))
#endif /* Rte_SwitchHook_WdgM_mode_SE_Init_currentMode_Start */

#if defined(Rte_Task_Activate) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Task_Activate
#endif
#if defined(Rte_Task_Activate)
#undef Rte_Task_Activate
extern void Rte_Task_Activate(TaskType task);
#else
#define Rte_Task_Activate(task) ((void)(0))
#endif /* Rte_Task_Activate */

#if defined(Rte_Task_Dispatch) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Task_Dispatch
#endif
#if defined(Rte_Task_Dispatch)
#undef Rte_Task_Dispatch
extern void Rte_Task_Dispatch(TaskType task);
#else
#define Rte_Task_Dispatch(task) ((void)(0))
#endif /* Rte_Task_Dispatch */

#if defined(Rte_Task_SetEvent) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Task_SetEvent
#endif
#if defined(Rte_Task_SetEvent)
#undef Rte_Task_SetEvent
extern void Rte_Task_SetEvent(TaskType task, EventMaskType ev);
#else
#define Rte_Task_SetEvent(task, ev) ((void)(0))
#endif /* Rte_Task_SetEvent */

#if defined(Rte_Task_Terminate) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Task_Terminate
#endif
#if defined(Rte_Task_Terminate)
#undef Rte_Task_Terminate
extern void Rte_Task_Terminate(TaskType task);
#else
#define Rte_Task_Terminate(task) ((void)(0))
#endif /* Rte_Task_Terminate */

#if defined(Rte_Task_WaitEvent) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Task_WaitEvent
#endif
#if defined(Rte_Task_WaitEvent)
#undef Rte_Task_WaitEvent
extern void Rte_Task_WaitEvent(TaskType task, EventMaskType ev);
#else
#define Rte_Task_WaitEvent(task, ev) ((void)(0))
#endif /* Rte_Task_WaitEvent */

#if defined(Rte_Task_WaitEventRet) && (RTE_VFB_TRACE == FALSE)
#undef Rte_Task_WaitEventRet
#endif
#if defined(Rte_Task_WaitEventRet)
#undef Rte_Task_WaitEventRet
extern void Rte_Task_WaitEventRet(TaskType task, EventMaskType ev);
#else
#define Rte_Task_WaitEventRet(task, ev) ((void)(0))
#endif /* Rte_Task_WaitEventRet */

#if defined(Rte_WriteHook_SWC_AppMode_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return) && (RTE_VFB_TRACE == FALSE)
#undef Rte_WriteHook_SWC_AppMode_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return
#endif
#if defined(Rte_WriteHook_SWC_AppMode_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return)
#undef Rte_WriteHook_SWC_AppMode_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return
extern void Rte_WriteHook_SWC_AppMode_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define Rte_WriteHook_SWC_AppMode_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return(Data) ((void)(0))
#endif /* Rte_WriteHook_SWC_AppMode_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Return */

#if defined(Rte_WriteHook_SWC_AppMode_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start) && (RTE_VFB_TRACE == FALSE)
#undef Rte_WriteHook_SWC_AppMode_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start
#endif
#if defined(Rte_WriteHook_SWC_AppMode_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start)
#undef Rte_WriteHook_SWC_AppMode_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start
extern void Rte_WriteHook_SWC_AppMode_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define Rte_WriteHook_SWC_AppMode_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start(Data) ((void)(0))
#endif /* Rte_WriteHook_SWC_AppMode_modeRequestPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1_Start */

#if defined(SchM_DeinitHook_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_DeinitHook_Return
#endif
#if defined(SchM_DeinitHook_Return)
#undef SchM_DeinitHook_Return
extern void SchM_DeinitHook_Return(void);
#else
#define SchM_DeinitHook_Return() ((void)(0))
#endif /* SchM_DeinitHook_Return */

#if defined(SchM_DeinitHook_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_DeinitHook_Start
#endif
#if defined(SchM_DeinitHook_Start)
#undef SchM_DeinitHook_Start
extern void SchM_DeinitHook_Start(void);
#else
#define SchM_DeinitHook_Start() ((void)(0))
#endif /* SchM_DeinitHook_Start */

#if defined(SchM_EnterHook_BswM_DATA_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_BswM_DATA_PROTECTION_Return
#endif
#if defined(SchM_EnterHook_BswM_DATA_PROTECTION_Return)
#undef SchM_EnterHook_BswM_DATA_PROTECTION_Return
extern void SchM_EnterHook_BswM_DATA_PROTECTION_Return(void);
#else
#define SchM_EnterHook_BswM_DATA_PROTECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_BswM_DATA_PROTECTION_Return */

#if defined(SchM_EnterHook_BswM_DATA_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_BswM_DATA_PROTECTION_Start
#endif
#if defined(SchM_EnterHook_BswM_DATA_PROTECTION_Start)
#undef SchM_EnterHook_BswM_DATA_PROTECTION_Start
extern void SchM_EnterHook_BswM_DATA_PROTECTION_Start(void);
#else
#define SchM_EnterHook_BswM_DATA_PROTECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_BswM_DATA_PROTECTION_Start */

#if defined(SchM_EnterHook_BswM_RULEPREVRESULT_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_BswM_RULEPREVRESULT_PROTECTION_Return
#endif
#if defined(SchM_EnterHook_BswM_RULEPREVRESULT_PROTECTION_Return)
#undef SchM_EnterHook_BswM_RULEPREVRESULT_PROTECTION_Return
extern void SchM_EnterHook_BswM_RULEPREVRESULT_PROTECTION_Return(void);
#else
#define SchM_EnterHook_BswM_RULEPREVRESULT_PROTECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_BswM_RULEPREVRESULT_PROTECTION_Return */

#if defined(SchM_EnterHook_BswM_RULEPREVRESULT_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_BswM_RULEPREVRESULT_PROTECTION_Start
#endif
#if defined(SchM_EnterHook_BswM_RULEPREVRESULT_PROTECTION_Start)
#undef SchM_EnterHook_BswM_RULEPREVRESULT_PROTECTION_Start
extern void SchM_EnterHook_BswM_RULEPREVRESULT_PROTECTION_Start(void);
#else
#define SchM_EnterHook_BswM_RULEPREVRESULT_PROTECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_BswM_RULEPREVRESULT_PROTECTION_Start */

#if defined(SchM_EnterHook_BswM_RULESTATUS_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_BswM_RULESTATUS_PROTECTION_Return
#endif
#if defined(SchM_EnterHook_BswM_RULESTATUS_PROTECTION_Return)
#undef SchM_EnterHook_BswM_RULESTATUS_PROTECTION_Return
extern void SchM_EnterHook_BswM_RULESTATUS_PROTECTION_Return(void);
#else
#define SchM_EnterHook_BswM_RULESTATUS_PROTECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_BswM_RULESTATUS_PROTECTION_Return */

#if defined(SchM_EnterHook_BswM_RULESTATUS_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_BswM_RULESTATUS_PROTECTION_Start
#endif
#if defined(SchM_EnterHook_BswM_RULESTATUS_PROTECTION_Start)
#undef SchM_EnterHook_BswM_RULESTATUS_PROTECTION_Start
extern void SchM_EnterHook_BswM_RULESTATUS_PROTECTION_Start(void);
#else
#define SchM_EnterHook_BswM_RULESTATUS_PROTECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_BswM_RULESTATUS_PROTECTION_Start */

#if defined(SchM_EnterHook_CanIf_MODE_STATUS_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_CanIf_MODE_STATUS_PROTECTION_Return
#endif
#if defined(SchM_EnterHook_CanIf_MODE_STATUS_PROTECTION_Return)
#undef SchM_EnterHook_CanIf_MODE_STATUS_PROTECTION_Return
extern void SchM_EnterHook_CanIf_MODE_STATUS_PROTECTION_Return(void);
#else
#define SchM_EnterHook_CanIf_MODE_STATUS_PROTECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_CanIf_MODE_STATUS_PROTECTION_Return */

#if defined(SchM_EnterHook_CanIf_MODE_STATUS_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_CanIf_MODE_STATUS_PROTECTION_Start
#endif
#if defined(SchM_EnterHook_CanIf_MODE_STATUS_PROTECTION_Start)
#undef SchM_EnterHook_CanIf_MODE_STATUS_PROTECTION_Start
extern void SchM_EnterHook_CanIf_MODE_STATUS_PROTECTION_Start(void);
#else
#define SchM_EnterHook_CanIf_MODE_STATUS_PROTECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_CanIf_MODE_STATUS_PROTECTION_Start */

#if defined(SchM_EnterHook_CanIf_RX_DATA_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_CanIf_RX_DATA_PROTECTION_Return
#endif
#if defined(SchM_EnterHook_CanIf_RX_DATA_PROTECTION_Return)
#undef SchM_EnterHook_CanIf_RX_DATA_PROTECTION_Return
extern void SchM_EnterHook_CanIf_RX_DATA_PROTECTION_Return(void);
#else
#define SchM_EnterHook_CanIf_RX_DATA_PROTECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_CanIf_RX_DATA_PROTECTION_Return */

#if defined(SchM_EnterHook_CanIf_RX_DATA_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_CanIf_RX_DATA_PROTECTION_Start
#endif
#if defined(SchM_EnterHook_CanIf_RX_DATA_PROTECTION_Start)
#undef SchM_EnterHook_CanIf_RX_DATA_PROTECTION_Start
extern void SchM_EnterHook_CanIf_RX_DATA_PROTECTION_Start(void);
#else
#define SchM_EnterHook_CanIf_RX_DATA_PROTECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_CanIf_RX_DATA_PROTECTION_Start */

#if defined(SchM_EnterHook_CanIf_RX_NOTIFSTATUS_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_CanIf_RX_NOTIFSTATUS_PROTECTION_Return
#endif
#if defined(SchM_EnterHook_CanIf_RX_NOTIFSTATUS_PROTECTION_Return)
#undef SchM_EnterHook_CanIf_RX_NOTIFSTATUS_PROTECTION_Return
extern void SchM_EnterHook_CanIf_RX_NOTIFSTATUS_PROTECTION_Return(void);
#else
#define SchM_EnterHook_CanIf_RX_NOTIFSTATUS_PROTECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_CanIf_RX_NOTIFSTATUS_PROTECTION_Return */

#if defined(SchM_EnterHook_CanIf_RX_NOTIFSTATUS_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_CanIf_RX_NOTIFSTATUS_PROTECTION_Start
#endif
#if defined(SchM_EnterHook_CanIf_RX_NOTIFSTATUS_PROTECTION_Start)
#undef SchM_EnterHook_CanIf_RX_NOTIFSTATUS_PROTECTION_Start
extern void SchM_EnterHook_CanIf_RX_NOTIFSTATUS_PROTECTION_Start(void);
#else
#define SchM_EnterHook_CanIf_RX_NOTIFSTATUS_PROTECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_CanIf_RX_NOTIFSTATUS_PROTECTION_Start */

#if defined(SchM_EnterHook_CanIf_TX_DYNCANID_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_CanIf_TX_DYNCANID_PROTECTION_Return
#endif
#if defined(SchM_EnterHook_CanIf_TX_DYNCANID_PROTECTION_Return)
#undef SchM_EnterHook_CanIf_TX_DYNCANID_PROTECTION_Return
extern void SchM_EnterHook_CanIf_TX_DYNCANID_PROTECTION_Return(void);
#else
#define SchM_EnterHook_CanIf_TX_DYNCANID_PROTECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_CanIf_TX_DYNCANID_PROTECTION_Return */

#if defined(SchM_EnterHook_CanIf_TX_DYNCANID_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_CanIf_TX_DYNCANID_PROTECTION_Start
#endif
#if defined(SchM_EnterHook_CanIf_TX_DYNCANID_PROTECTION_Start)
#undef SchM_EnterHook_CanIf_TX_DYNCANID_PROTECTION_Start
extern void SchM_EnterHook_CanIf_TX_DYNCANID_PROTECTION_Start(void);
#else
#define SchM_EnterHook_CanIf_TX_DYNCANID_PROTECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_CanIf_TX_DYNCANID_PROTECTION_Start */

#if defined(SchM_EnterHook_CanIf_TX_NOTIFSTATUS_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_CanIf_TX_NOTIFSTATUS_PROTECTION_Return
#endif
#if defined(SchM_EnterHook_CanIf_TX_NOTIFSTATUS_PROTECTION_Return)
#undef SchM_EnterHook_CanIf_TX_NOTIFSTATUS_PROTECTION_Return
extern void SchM_EnterHook_CanIf_TX_NOTIFSTATUS_PROTECTION_Return(void);
#else
#define SchM_EnterHook_CanIf_TX_NOTIFSTATUS_PROTECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_CanIf_TX_NOTIFSTATUS_PROTECTION_Return */

#if defined(SchM_EnterHook_CanIf_TX_NOTIFSTATUS_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_CanIf_TX_NOTIFSTATUS_PROTECTION_Start
#endif
#if defined(SchM_EnterHook_CanIf_TX_NOTIFSTATUS_PROTECTION_Start)
#undef SchM_EnterHook_CanIf_TX_NOTIFSTATUS_PROTECTION_Start
extern void SchM_EnterHook_CanIf_TX_NOTIFSTATUS_PROTECTION_Start(void);
#else
#define SchM_EnterHook_CanIf_TX_NOTIFSTATUS_PROTECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_CanIf_TX_NOTIFSTATUS_PROTECTION_Start */

#if defined(SchM_EnterHook_CanIf_TX_QUEUE_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_CanIf_TX_QUEUE_PROTECTION_Return
#endif
#if defined(SchM_EnterHook_CanIf_TX_QUEUE_PROTECTION_Return)
#undef SchM_EnterHook_CanIf_TX_QUEUE_PROTECTION_Return
extern void SchM_EnterHook_CanIf_TX_QUEUE_PROTECTION_Return(void);
#else
#define SchM_EnterHook_CanIf_TX_QUEUE_PROTECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_CanIf_TX_QUEUE_PROTECTION_Return */

#if defined(SchM_EnterHook_CanIf_TX_QUEUE_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_CanIf_TX_QUEUE_PROTECTION_Start
#endif
#if defined(SchM_EnterHook_CanIf_TX_QUEUE_PROTECTION_Start)
#undef SchM_EnterHook_CanIf_TX_QUEUE_PROTECTION_Start
extern void SchM_EnterHook_CanIf_TX_QUEUE_PROTECTION_Start(void);
#else
#define SchM_EnterHook_CanIf_TX_QUEUE_PROTECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_CanIf_TX_QUEUE_PROTECTION_Start */

#if defined(SchM_EnterHook_CanSM_BUSOFF_STATUS_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_CanSM_BUSOFF_STATUS_PROTECTION_Return
#endif
#if defined(SchM_EnterHook_CanSM_BUSOFF_STATUS_PROTECTION_Return)
#undef SchM_EnterHook_CanSM_BUSOFF_STATUS_PROTECTION_Return
extern void SchM_EnterHook_CanSM_BUSOFF_STATUS_PROTECTION_Return(void);
#else
#define SchM_EnterHook_CanSM_BUSOFF_STATUS_PROTECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_CanSM_BUSOFF_STATUS_PROTECTION_Return */

#if defined(SchM_EnterHook_CanSM_BUSOFF_STATUS_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_CanSM_BUSOFF_STATUS_PROTECTION_Start
#endif
#if defined(SchM_EnterHook_CanSM_BUSOFF_STATUS_PROTECTION_Start)
#undef SchM_EnterHook_CanSM_BUSOFF_STATUS_PROTECTION_Start
extern void SchM_EnterHook_CanSM_BUSOFF_STATUS_PROTECTION_Start(void);
#else
#define SchM_EnterHook_CanSM_BUSOFF_STATUS_PROTECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_CanSM_BUSOFF_STATUS_PROTECTION_Start */

#if defined(SchM_EnterHook_CanSM_MODE_STATUS_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_CanSM_MODE_STATUS_PROTECTION_Return
#endif
#if defined(SchM_EnterHook_CanSM_MODE_STATUS_PROTECTION_Return)
#undef SchM_EnterHook_CanSM_MODE_STATUS_PROTECTION_Return
extern void SchM_EnterHook_CanSM_MODE_STATUS_PROTECTION_Return(void);
#else
#define SchM_EnterHook_CanSM_MODE_STATUS_PROTECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_CanSM_MODE_STATUS_PROTECTION_Return */

#if defined(SchM_EnterHook_CanSM_MODE_STATUS_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_CanSM_MODE_STATUS_PROTECTION_Start
#endif
#if defined(SchM_EnterHook_CanSM_MODE_STATUS_PROTECTION_Start)
#undef SchM_EnterHook_CanSM_MODE_STATUS_PROTECTION_Start
extern void SchM_EnterHook_CanSM_MODE_STATUS_PROTECTION_Start(void);
#else
#define SchM_EnterHook_CanSM_MODE_STATUS_PROTECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_CanSM_MODE_STATUS_PROTECTION_Start */

#if defined(SchM_EnterHook_CanTp_TIMER_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_CanTp_TIMER_PROTECTION_Return
#endif
#if defined(SchM_EnterHook_CanTp_TIMER_PROTECTION_Return)
#undef SchM_EnterHook_CanTp_TIMER_PROTECTION_Return
extern void SchM_EnterHook_CanTp_TIMER_PROTECTION_Return(void);
#else
#define SchM_EnterHook_CanTp_TIMER_PROTECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_CanTp_TIMER_PROTECTION_Return */

#if defined(SchM_EnterHook_CanTp_TIMER_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_CanTp_TIMER_PROTECTION_Start
#endif
#if defined(SchM_EnterHook_CanTp_TIMER_PROTECTION_Start)
#undef SchM_EnterHook_CanTp_TIMER_PROTECTION_Start
extern void SchM_EnterHook_CanTp_TIMER_PROTECTION_Start(void);
#else
#define SchM_EnterHook_CanTp_TIMER_PROTECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_CanTp_TIMER_PROTECTION_Start */

#if defined(SchM_EnterHook_CanTrcv_INTERRUPT_PROTECTION_AREA_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_CanTrcv_INTERRUPT_PROTECTION_AREA_Return
#endif
#if defined(SchM_EnterHook_CanTrcv_INTERRUPT_PROTECTION_AREA_Return)
#undef SchM_EnterHook_CanTrcv_INTERRUPT_PROTECTION_AREA_Return
extern void SchM_EnterHook_CanTrcv_INTERRUPT_PROTECTION_AREA_Return(void);
#else
#define SchM_EnterHook_CanTrcv_INTERRUPT_PROTECTION_AREA_Return() ((void)(0))
#endif /* SchM_EnterHook_CanTrcv_INTERRUPT_PROTECTION_AREA_Return */

#if defined(SchM_EnterHook_CanTrcv_INTERRUPT_PROTECTION_AREA_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_CanTrcv_INTERRUPT_PROTECTION_AREA_Start
#endif
#if defined(SchM_EnterHook_CanTrcv_INTERRUPT_PROTECTION_AREA_Start)
#undef SchM_EnterHook_CanTrcv_INTERRUPT_PROTECTION_AREA_Start
extern void SchM_EnterHook_CanTrcv_INTERRUPT_PROTECTION_AREA_Start(void);
#else
#define SchM_EnterHook_CanTrcv_INTERRUPT_PROTECTION_AREA_Start() ((void)(0))
#endif /* SchM_EnterHook_CanTrcv_INTERRUPT_PROTECTION_AREA_Start */

#if defined(SchM_EnterHook_Can_CAN_EXCLUSIVE_AREA_0_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Can_CAN_EXCLUSIVE_AREA_0_Return
#endif
#if defined(SchM_EnterHook_Can_CAN_EXCLUSIVE_AREA_0_Return)
#undef SchM_EnterHook_Can_CAN_EXCLUSIVE_AREA_0_Return
extern void SchM_EnterHook_Can_CAN_EXCLUSIVE_AREA_0_Return(void);
#else
#define SchM_EnterHook_Can_CAN_EXCLUSIVE_AREA_0_Return() ((void)(0))
#endif /* SchM_EnterHook_Can_CAN_EXCLUSIVE_AREA_0_Return */

#if defined(SchM_EnterHook_Can_CAN_EXCLUSIVE_AREA_0_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Can_CAN_EXCLUSIVE_AREA_0_Start
#endif
#if defined(SchM_EnterHook_Can_CAN_EXCLUSIVE_AREA_0_Start)
#undef SchM_EnterHook_Can_CAN_EXCLUSIVE_AREA_0_Start
extern void SchM_EnterHook_Can_CAN_EXCLUSIVE_AREA_0_Start(void);
#else
#define SchM_EnterHook_Can_CAN_EXCLUSIVE_AREA_0_Start() ((void)(0))
#endif /* SchM_EnterHook_Can_CAN_EXCLUSIVE_AREA_0_Start */

#if defined(SchM_EnterHook_ComM_CURRENT_MODE_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_ComM_CURRENT_MODE_PROTECTION_Return
#endif
#if defined(SchM_EnterHook_ComM_CURRENT_MODE_PROTECTION_Return)
#undef SchM_EnterHook_ComM_CURRENT_MODE_PROTECTION_Return
extern void SchM_EnterHook_ComM_CURRENT_MODE_PROTECTION_Return(void);
#else
#define SchM_EnterHook_ComM_CURRENT_MODE_PROTECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_ComM_CURRENT_MODE_PROTECTION_Return */

#if defined(SchM_EnterHook_ComM_CURRENT_MODE_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_ComM_CURRENT_MODE_PROTECTION_Start
#endif
#if defined(SchM_EnterHook_ComM_CURRENT_MODE_PROTECTION_Start)
#undef SchM_EnterHook_ComM_CURRENT_MODE_PROTECTION_Start
extern void SchM_EnterHook_ComM_CURRENT_MODE_PROTECTION_Start(void);
#else
#define SchM_EnterHook_ComM_CURRENT_MODE_PROTECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_ComM_CURRENT_MODE_PROTECTION_Start */

#if defined(SchM_EnterHook_ComM_DCM_DIAGNOSTIC_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_ComM_DCM_DIAGNOSTIC_PROTECTION_Return
#endif
#if defined(SchM_EnterHook_ComM_DCM_DIAGNOSTIC_PROTECTION_Return)
#undef SchM_EnterHook_ComM_DCM_DIAGNOSTIC_PROTECTION_Return
extern void SchM_EnterHook_ComM_DCM_DIAGNOSTIC_PROTECTION_Return(void);
#else
#define SchM_EnterHook_ComM_DCM_DIAGNOSTIC_PROTECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_ComM_DCM_DIAGNOSTIC_PROTECTION_Return */

#if defined(SchM_EnterHook_ComM_DCM_DIAGNOSTIC_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_ComM_DCM_DIAGNOSTIC_PROTECTION_Start
#endif
#if defined(SchM_EnterHook_ComM_DCM_DIAGNOSTIC_PROTECTION_Start)
#undef SchM_EnterHook_ComM_DCM_DIAGNOSTIC_PROTECTION_Start
extern void SchM_EnterHook_ComM_DCM_DIAGNOSTIC_PROTECTION_Start(void);
#else
#define SchM_EnterHook_ComM_DCM_DIAGNOSTIC_PROTECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_ComM_DCM_DIAGNOSTIC_PROTECTION_Start */

#if defined(SchM_EnterHook_ComM_ECUM_WAKEUP_IND_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_ComM_ECUM_WAKEUP_IND_Return
#endif
#if defined(SchM_EnterHook_ComM_ECUM_WAKEUP_IND_Return)
#undef SchM_EnterHook_ComM_ECUM_WAKEUP_IND_Return
extern void SchM_EnterHook_ComM_ECUM_WAKEUP_IND_Return(void);
#else
#define SchM_EnterHook_ComM_ECUM_WAKEUP_IND_Return() ((void)(0))
#endif /* SchM_EnterHook_ComM_ECUM_WAKEUP_IND_Return */

#if defined(SchM_EnterHook_ComM_ECUM_WAKEUP_IND_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_ComM_ECUM_WAKEUP_IND_Start
#endif
#if defined(SchM_EnterHook_ComM_ECUM_WAKEUP_IND_Start)
#undef SchM_EnterHook_ComM_ECUM_WAKEUP_IND_Start
extern void SchM_EnterHook_ComM_ECUM_WAKEUP_IND_Start(void);
#else
#define SchM_EnterHook_ComM_ECUM_WAKEUP_IND_Start() ((void)(0))
#endif /* SchM_EnterHook_ComM_ECUM_WAKEUP_IND_Start */

#if defined(SchM_EnterHook_ComM_INHIBIT_CNT_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_ComM_INHIBIT_CNT_PROTECTION_Return
#endif
#if defined(SchM_EnterHook_ComM_INHIBIT_CNT_PROTECTION_Return)
#undef SchM_EnterHook_ComM_INHIBIT_CNT_PROTECTION_Return
extern void SchM_EnterHook_ComM_INHIBIT_CNT_PROTECTION_Return(void);
#else
#define SchM_EnterHook_ComM_INHIBIT_CNT_PROTECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_ComM_INHIBIT_CNT_PROTECTION_Return */

#if defined(SchM_EnterHook_ComM_INHIBIT_CNT_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_ComM_INHIBIT_CNT_PROTECTION_Start
#endif
#if defined(SchM_EnterHook_ComM_INHIBIT_CNT_PROTECTION_Start)
#undef SchM_EnterHook_ComM_INHIBIT_CNT_PROTECTION_Start
extern void SchM_EnterHook_ComM_INHIBIT_CNT_PROTECTION_Start(void);
#else
#define SchM_EnterHook_ComM_INHIBIT_CNT_PROTECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_ComM_INHIBIT_CNT_PROTECTION_Start */

#if defined(SchM_EnterHook_ComM_NM_INDICATION_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_ComM_NM_INDICATION_PROTECTION_Return
#endif
#if defined(SchM_EnterHook_ComM_NM_INDICATION_PROTECTION_Return)
#undef SchM_EnterHook_ComM_NM_INDICATION_PROTECTION_Return
extern void SchM_EnterHook_ComM_NM_INDICATION_PROTECTION_Return(void);
#else
#define SchM_EnterHook_ComM_NM_INDICATION_PROTECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_ComM_NM_INDICATION_PROTECTION_Return */

#if defined(SchM_EnterHook_ComM_NM_INDICATION_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_ComM_NM_INDICATION_PROTECTION_Start
#endif
#if defined(SchM_EnterHook_ComM_NM_INDICATION_PROTECTION_Start)
#undef SchM_EnterHook_ComM_NM_INDICATION_PROTECTION_Start
extern void SchM_EnterHook_ComM_NM_INDICATION_PROTECTION_Start(void);
#else
#define SchM_EnterHook_ComM_NM_INDICATION_PROTECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_ComM_NM_INDICATION_PROTECTION_Start */

#if defined(SchM_EnterHook_ComM_PNC_PREPARE_TIMER_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_ComM_PNC_PREPARE_TIMER_Return
#endif
#if defined(SchM_EnterHook_ComM_PNC_PREPARE_TIMER_Return)
#undef SchM_EnterHook_ComM_PNC_PREPARE_TIMER_Return
extern void SchM_EnterHook_ComM_PNC_PREPARE_TIMER_Return(void);
#else
#define SchM_EnterHook_ComM_PNC_PREPARE_TIMER_Return() ((void)(0))
#endif /* SchM_EnterHook_ComM_PNC_PREPARE_TIMER_Return */

#if defined(SchM_EnterHook_ComM_PNC_PREPARE_TIMER_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_ComM_PNC_PREPARE_TIMER_Start
#endif
#if defined(SchM_EnterHook_ComM_PNC_PREPARE_TIMER_Start)
#undef SchM_EnterHook_ComM_PNC_PREPARE_TIMER_Start
extern void SchM_EnterHook_ComM_PNC_PREPARE_TIMER_Start(void);
#else
#define SchM_EnterHook_ComM_PNC_PREPARE_TIMER_Start() ((void)(0))
#endif /* SchM_EnterHook_ComM_PNC_PREPARE_TIMER_Start */

#if defined(SchM_EnterHook_ComM_PNC_WAKEUP_IND_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_ComM_PNC_WAKEUP_IND_Return
#endif
#if defined(SchM_EnterHook_ComM_PNC_WAKEUP_IND_Return)
#undef SchM_EnterHook_ComM_PNC_WAKEUP_IND_Return
extern void SchM_EnterHook_ComM_PNC_WAKEUP_IND_Return(void);
#else
#define SchM_EnterHook_ComM_PNC_WAKEUP_IND_Return() ((void)(0))
#endif /* SchM_EnterHook_ComM_PNC_WAKEUP_IND_Return */

#if defined(SchM_EnterHook_ComM_PNC_WAKEUP_IND_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_ComM_PNC_WAKEUP_IND_Start
#endif
#if defined(SchM_EnterHook_ComM_PNC_WAKEUP_IND_Start)
#undef SchM_EnterHook_ComM_PNC_WAKEUP_IND_Start
extern void SchM_EnterHook_ComM_PNC_WAKEUP_IND_Start(void);
#else
#define SchM_EnterHook_ComM_PNC_WAKEUP_IND_Start() ((void)(0))
#endif /* SchM_EnterHook_ComM_PNC_WAKEUP_IND_Start */

#if defined(SchM_EnterHook_ComM_REQ_MODECNT_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_ComM_REQ_MODECNT_PROTECTION_Return
#endif
#if defined(SchM_EnterHook_ComM_REQ_MODECNT_PROTECTION_Return)
#undef SchM_EnterHook_ComM_REQ_MODECNT_PROTECTION_Return
extern void SchM_EnterHook_ComM_REQ_MODECNT_PROTECTION_Return(void);
#else
#define SchM_EnterHook_ComM_REQ_MODECNT_PROTECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_ComM_REQ_MODECNT_PROTECTION_Return */

#if defined(SchM_EnterHook_ComM_REQ_MODECNT_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_ComM_REQ_MODECNT_PROTECTION_Start
#endif
#if defined(SchM_EnterHook_ComM_REQ_MODECNT_PROTECTION_Start)
#undef SchM_EnterHook_ComM_REQ_MODECNT_PROTECTION_Start
extern void SchM_EnterHook_ComM_REQ_MODECNT_PROTECTION_Start(void);
#else
#define SchM_EnterHook_ComM_REQ_MODECNT_PROTECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_ComM_REQ_MODECNT_PROTECTION_Start */

#if defined(SchM_EnterHook_Crypto_76_HaeModule_GLOBALVAR_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Crypto_76_HaeModule_GLOBALVAR_PROTECTION_Return
#endif
#if defined(SchM_EnterHook_Crypto_76_HaeModule_GLOBALVAR_PROTECTION_Return)
#undef SchM_EnterHook_Crypto_76_HaeModule_GLOBALVAR_PROTECTION_Return
extern void SchM_EnterHook_Crypto_76_HaeModule_GLOBALVAR_PROTECTION_Return(void);
#else
#define SchM_EnterHook_Crypto_76_HaeModule_GLOBALVAR_PROTECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_Crypto_76_HaeModule_GLOBALVAR_PROTECTION_Return */

#if defined(SchM_EnterHook_Crypto_76_HaeModule_GLOBALVAR_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Crypto_76_HaeModule_GLOBALVAR_PROTECTION_Start
#endif
#if defined(SchM_EnterHook_Crypto_76_HaeModule_GLOBALVAR_PROTECTION_Start)
#undef SchM_EnterHook_Crypto_76_HaeModule_GLOBALVAR_PROTECTION_Start
extern void SchM_EnterHook_Crypto_76_HaeModule_GLOBALVAR_PROTECTION_Start(void);
#else
#define SchM_EnterHook_Crypto_76_HaeModule_GLOBALVAR_PROTECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_Crypto_76_HaeModule_GLOBALVAR_PROTECTION_Start */

#if defined(SchM_EnterHook_Csm_GLOBALVAR_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Csm_GLOBALVAR_PROTECTION_Return
#endif
#if defined(SchM_EnterHook_Csm_GLOBALVAR_PROTECTION_Return)
#undef SchM_EnterHook_Csm_GLOBALVAR_PROTECTION_Return
extern void SchM_EnterHook_Csm_GLOBALVAR_PROTECTION_Return(void);
#else
#define SchM_EnterHook_Csm_GLOBALVAR_PROTECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_Csm_GLOBALVAR_PROTECTION_Return */

#if defined(SchM_EnterHook_Csm_GLOBALVAR_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Csm_GLOBALVAR_PROTECTION_Start
#endif
#if defined(SchM_EnterHook_Csm_GLOBALVAR_PROTECTION_Start)
#undef SchM_EnterHook_Csm_GLOBALVAR_PROTECTION_Start
extern void SchM_EnterHook_Csm_GLOBALVAR_PROTECTION_Start(void);
#else
#define SchM_EnterHook_Csm_GLOBALVAR_PROTECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_Csm_GLOBALVAR_PROTECTION_Start */

#if defined(SchM_EnterHook_Dcm_DATA_UPDATE_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Dcm_DATA_UPDATE_Return
#endif
#if defined(SchM_EnterHook_Dcm_DATA_UPDATE_Return)
#undef SchM_EnterHook_Dcm_DATA_UPDATE_Return
extern void SchM_EnterHook_Dcm_DATA_UPDATE_Return(void);
#else
#define SchM_EnterHook_Dcm_DATA_UPDATE_Return() ((void)(0))
#endif /* SchM_EnterHook_Dcm_DATA_UPDATE_Return */

#if defined(SchM_EnterHook_Dcm_DATA_UPDATE_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Dcm_DATA_UPDATE_Start
#endif
#if defined(SchM_EnterHook_Dcm_DATA_UPDATE_Start)
#undef SchM_EnterHook_Dcm_DATA_UPDATE_Start
extern void SchM_EnterHook_Dcm_DATA_UPDATE_Start(void);
#else
#define SchM_EnterHook_Dcm_DATA_UPDATE_Start() ((void)(0))
#endif /* SchM_EnterHook_Dcm_DATA_UPDATE_Start */

#if defined(SchM_EnterHook_Dcm_ProtclProtection_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Dcm_ProtclProtection_Return
#endif
#if defined(SchM_EnterHook_Dcm_ProtclProtection_Return)
#undef SchM_EnterHook_Dcm_ProtclProtection_Return
extern void SchM_EnterHook_Dcm_ProtclProtection_Return(void);
#else
#define SchM_EnterHook_Dcm_ProtclProtection_Return() ((void)(0))
#endif /* SchM_EnterHook_Dcm_ProtclProtection_Return */

#if defined(SchM_EnterHook_Dcm_ProtclProtection_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Dcm_ProtclProtection_Start
#endif
#if defined(SchM_EnterHook_Dcm_ProtclProtection_Start)
#undef SchM_EnterHook_Dcm_ProtclProtection_Start
extern void SchM_EnterHook_Dcm_ProtclProtection_Start(void);
#else
#define SchM_EnterHook_Dcm_ProtclProtection_Start() ((void)(0))
#endif /* SchM_EnterHook_Dcm_ProtclProtection_Start */

#if defined(SchM_EnterHook_Dcm_RxLengthProtection_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Dcm_RxLengthProtection_Return
#endif
#if defined(SchM_EnterHook_Dcm_RxLengthProtection_Return)
#undef SchM_EnterHook_Dcm_RxLengthProtection_Return
extern void SchM_EnterHook_Dcm_RxLengthProtection_Return(void);
#else
#define SchM_EnterHook_Dcm_RxLengthProtection_Return() ((void)(0))
#endif /* SchM_EnterHook_Dcm_RxLengthProtection_Return */

#if defined(SchM_EnterHook_Dcm_RxLengthProtection_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Dcm_RxLengthProtection_Start
#endif
#if defined(SchM_EnterHook_Dcm_RxLengthProtection_Start)
#undef SchM_EnterHook_Dcm_RxLengthProtection_Start
extern void SchM_EnterHook_Dcm_RxLengthProtection_Start(void);
#else
#define SchM_EnterHook_Dcm_RxLengthProtection_Start() ((void)(0))
#endif /* SchM_EnterHook_Dcm_RxLengthProtection_Start */

#if defined(SchM_EnterHook_Dcm_RxPduIdProtection_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Dcm_RxPduIdProtection_Return
#endif
#if defined(SchM_EnterHook_Dcm_RxPduIdProtection_Return)
#undef SchM_EnterHook_Dcm_RxPduIdProtection_Return
extern void SchM_EnterHook_Dcm_RxPduIdProtection_Return(void);
#else
#define SchM_EnterHook_Dcm_RxPduIdProtection_Return() ((void)(0))
#endif /* SchM_EnterHook_Dcm_RxPduIdProtection_Return */

#if defined(SchM_EnterHook_Dcm_RxPduIdProtection_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Dcm_RxPduIdProtection_Start
#endif
#if defined(SchM_EnterHook_Dcm_RxPduIdProtection_Start)
#undef SchM_EnterHook_Dcm_RxPduIdProtection_Start
extern void SchM_EnterHook_Dcm_RxPduIdProtection_Start(void);
#else
#define SchM_EnterHook_Dcm_RxPduIdProtection_Start() ((void)(0))
#endif /* SchM_EnterHook_Dcm_RxPduIdProtection_Start */

#if defined(SchM_EnterHook_Dcm_SIGNAL_DATA_PROTECTION_AREA_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Dcm_SIGNAL_DATA_PROTECTION_AREA_Return
#endif
#if defined(SchM_EnterHook_Dcm_SIGNAL_DATA_PROTECTION_AREA_Return)
#undef SchM_EnterHook_Dcm_SIGNAL_DATA_PROTECTION_AREA_Return
extern void SchM_EnterHook_Dcm_SIGNAL_DATA_PROTECTION_AREA_Return(void);
#else
#define SchM_EnterHook_Dcm_SIGNAL_DATA_PROTECTION_AREA_Return() ((void)(0))
#endif /* SchM_EnterHook_Dcm_SIGNAL_DATA_PROTECTION_AREA_Return */

#if defined(SchM_EnterHook_Dcm_SIGNAL_DATA_PROTECTION_AREA_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Dcm_SIGNAL_DATA_PROTECTION_AREA_Start
#endif
#if defined(SchM_EnterHook_Dcm_SIGNAL_DATA_PROTECTION_AREA_Start)
#undef SchM_EnterHook_Dcm_SIGNAL_DATA_PROTECTION_AREA_Start
extern void SchM_EnterHook_Dcm_SIGNAL_DATA_PROTECTION_AREA_Start(void);
#else
#define SchM_EnterHook_Dcm_SIGNAL_DATA_PROTECTION_AREA_Start() ((void)(0))
#endif /* SchM_EnterHook_Dcm_SIGNAL_DATA_PROTECTION_AREA_Start */

#if defined(SchM_EnterHook_Dcm_SecurityAccessProtection_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Dcm_SecurityAccessProtection_Return
#endif
#if defined(SchM_EnterHook_Dcm_SecurityAccessProtection_Return)
#undef SchM_EnterHook_Dcm_SecurityAccessProtection_Return
extern void SchM_EnterHook_Dcm_SecurityAccessProtection_Return(void);
#else
#define SchM_EnterHook_Dcm_SecurityAccessProtection_Return() ((void)(0))
#endif /* SchM_EnterHook_Dcm_SecurityAccessProtection_Return */

#if defined(SchM_EnterHook_Dcm_SecurityAccessProtection_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Dcm_SecurityAccessProtection_Start
#endif
#if defined(SchM_EnterHook_Dcm_SecurityAccessProtection_Start)
#undef SchM_EnterHook_Dcm_SecurityAccessProtection_Start
extern void SchM_EnterHook_Dcm_SecurityAccessProtection_Start(void);
#else
#define SchM_EnterHook_Dcm_SecurityAccessProtection_Start() ((void)(0))
#endif /* SchM_EnterHook_Dcm_SecurityAccessProtection_Start */

#if defined(SchM_EnterHook_Dcm_TimerProtection_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Dcm_TimerProtection_Return
#endif
#if defined(SchM_EnterHook_Dcm_TimerProtection_Return)
#undef SchM_EnterHook_Dcm_TimerProtection_Return
extern void SchM_EnterHook_Dcm_TimerProtection_Return(void);
#else
#define SchM_EnterHook_Dcm_TimerProtection_Return() ((void)(0))
#endif /* SchM_EnterHook_Dcm_TimerProtection_Return */

#if defined(SchM_EnterHook_Dcm_TimerProtection_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Dcm_TimerProtection_Start
#endif
#if defined(SchM_EnterHook_Dcm_TimerProtection_Start)
#undef SchM_EnterHook_Dcm_TimerProtection_Start
extern void SchM_EnterHook_Dcm_TimerProtection_Start(void);
#else
#define SchM_EnterHook_Dcm_TimerProtection_Start() ((void)(0))
#endif /* SchM_EnterHook_Dcm_TimerProtection_Start */

#if defined(SchM_EnterHook_Det_RAM_DATA_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Det_RAM_DATA_PROTECTION_Return
#endif
#if defined(SchM_EnterHook_Det_RAM_DATA_PROTECTION_Return)
#undef SchM_EnterHook_Det_RAM_DATA_PROTECTION_Return
extern void SchM_EnterHook_Det_RAM_DATA_PROTECTION_Return(void);
#else
#define SchM_EnterHook_Det_RAM_DATA_PROTECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_Det_RAM_DATA_PROTECTION_Return */

#if defined(SchM_EnterHook_Det_RAM_DATA_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Det_RAM_DATA_PROTECTION_Start
#endif
#if defined(SchM_EnterHook_Det_RAM_DATA_PROTECTION_Start)
#undef SchM_EnterHook_Det_RAM_DATA_PROTECTION_Start
extern void SchM_EnterHook_Det_RAM_DATA_PROTECTION_Start(void);
#else
#define SchM_EnterHook_Det_RAM_DATA_PROTECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_Det_RAM_DATA_PROTECTION_Start */

#if defined(SchM_EnterHook_Dio_DIO_EXCLUSIVE_AREA_0_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Dio_DIO_EXCLUSIVE_AREA_0_Return
#endif
#if defined(SchM_EnterHook_Dio_DIO_EXCLUSIVE_AREA_0_Return)
#undef SchM_EnterHook_Dio_DIO_EXCLUSIVE_AREA_0_Return
extern void SchM_EnterHook_Dio_DIO_EXCLUSIVE_AREA_0_Return(void);
#else
#define SchM_EnterHook_Dio_DIO_EXCLUSIVE_AREA_0_Return() ((void)(0))
#endif /* SchM_EnterHook_Dio_DIO_EXCLUSIVE_AREA_0_Return */

#if defined(SchM_EnterHook_Dio_DIO_EXCLUSIVE_AREA_0_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Dio_DIO_EXCLUSIVE_AREA_0_Start
#endif
#if defined(SchM_EnterHook_Dio_DIO_EXCLUSIVE_AREA_0_Start)
#undef SchM_EnterHook_Dio_DIO_EXCLUSIVE_AREA_0_Start
extern void SchM_EnterHook_Dio_DIO_EXCLUSIVE_AREA_0_Start(void);
#else
#define SchM_EnterHook_Dio_DIO_EXCLUSIVE_AREA_0_Start() ((void)(0))
#endif /* SchM_EnterHook_Dio_DIO_EXCLUSIVE_AREA_0_Start */

#if defined(SchM_EnterHook_EcuM_ALARM_TIME_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_EcuM_ALARM_TIME_PROTECTION_Return
#endif
#if defined(SchM_EnterHook_EcuM_ALARM_TIME_PROTECTION_Return)
#undef SchM_EnterHook_EcuM_ALARM_TIME_PROTECTION_Return
extern void SchM_EnterHook_EcuM_ALARM_TIME_PROTECTION_Return(void);
#else
#define SchM_EnterHook_EcuM_ALARM_TIME_PROTECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_EcuM_ALARM_TIME_PROTECTION_Return */

#if defined(SchM_EnterHook_EcuM_ALARM_TIME_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_EcuM_ALARM_TIME_PROTECTION_Start
#endif
#if defined(SchM_EnterHook_EcuM_ALARM_TIME_PROTECTION_Start)
#undef SchM_EnterHook_EcuM_ALARM_TIME_PROTECTION_Start
extern void SchM_EnterHook_EcuM_ALARM_TIME_PROTECTION_Start(void);
#else
#define SchM_EnterHook_EcuM_ALARM_TIME_PROTECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_EcuM_ALARM_TIME_PROTECTION_Start */

#if defined(SchM_EnterHook_EcuM_BOOT_TARGET_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_EcuM_BOOT_TARGET_PROTECTION_Return
#endif
#if defined(SchM_EnterHook_EcuM_BOOT_TARGET_PROTECTION_Return)
#undef SchM_EnterHook_EcuM_BOOT_TARGET_PROTECTION_Return
extern void SchM_EnterHook_EcuM_BOOT_TARGET_PROTECTION_Return(void);
#else
#define SchM_EnterHook_EcuM_BOOT_TARGET_PROTECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_EcuM_BOOT_TARGET_PROTECTION_Return */

#if defined(SchM_EnterHook_EcuM_BOOT_TARGET_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_EcuM_BOOT_TARGET_PROTECTION_Start
#endif
#if defined(SchM_EnterHook_EcuM_BOOT_TARGET_PROTECTION_Start)
#undef SchM_EnterHook_EcuM_BOOT_TARGET_PROTECTION_Start
extern void SchM_EnterHook_EcuM_BOOT_TARGET_PROTECTION_Start(void);
#else
#define SchM_EnterHook_EcuM_BOOT_TARGET_PROTECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_EcuM_BOOT_TARGET_PROTECTION_Start */

#if defined(SchM_EnterHook_EcuM_SHUTDOWN_CAUSE_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_EcuM_SHUTDOWN_CAUSE_Return
#endif
#if defined(SchM_EnterHook_EcuM_SHUTDOWN_CAUSE_Return)
#undef SchM_EnterHook_EcuM_SHUTDOWN_CAUSE_Return
extern void SchM_EnterHook_EcuM_SHUTDOWN_CAUSE_Return(void);
#else
#define SchM_EnterHook_EcuM_SHUTDOWN_CAUSE_Return() ((void)(0))
#endif /* SchM_EnterHook_EcuM_SHUTDOWN_CAUSE_Return */

#if defined(SchM_EnterHook_EcuM_SHUTDOWN_CAUSE_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_EcuM_SHUTDOWN_CAUSE_Start
#endif
#if defined(SchM_EnterHook_EcuM_SHUTDOWN_CAUSE_Start)
#undef SchM_EnterHook_EcuM_SHUTDOWN_CAUSE_Start
extern void SchM_EnterHook_EcuM_SHUTDOWN_CAUSE_Start(void);
#else
#define SchM_EnterHook_EcuM_SHUTDOWN_CAUSE_Start() ((void)(0))
#endif /* SchM_EnterHook_EcuM_SHUTDOWN_CAUSE_Start */

#if defined(SchM_EnterHook_EcuM_SHUTDOWN_OR_SLEEP_FLAG_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_EcuM_SHUTDOWN_OR_SLEEP_FLAG_PROTECTION_Return
#endif
#if defined(SchM_EnterHook_EcuM_SHUTDOWN_OR_SLEEP_FLAG_PROTECTION_Return)
#undef SchM_EnterHook_EcuM_SHUTDOWN_OR_SLEEP_FLAG_PROTECTION_Return
extern void SchM_EnterHook_EcuM_SHUTDOWN_OR_SLEEP_FLAG_PROTECTION_Return(void);
#else
#define SchM_EnterHook_EcuM_SHUTDOWN_OR_SLEEP_FLAG_PROTECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_EcuM_SHUTDOWN_OR_SLEEP_FLAG_PROTECTION_Return */

#if defined(SchM_EnterHook_EcuM_SHUTDOWN_OR_SLEEP_FLAG_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_EcuM_SHUTDOWN_OR_SLEEP_FLAG_PROTECTION_Start
#endif
#if defined(SchM_EnterHook_EcuM_SHUTDOWN_OR_SLEEP_FLAG_PROTECTION_Start)
#undef SchM_EnterHook_EcuM_SHUTDOWN_OR_SLEEP_FLAG_PROTECTION_Start
extern void SchM_EnterHook_EcuM_SHUTDOWN_OR_SLEEP_FLAG_PROTECTION_Start(void);
#else
#define SchM_EnterHook_EcuM_SHUTDOWN_OR_SLEEP_FLAG_PROTECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_EcuM_SHUTDOWN_OR_SLEEP_FLAG_PROTECTION_Start */

#if defined(SchM_EnterHook_EcuM_SHUTDOWN_TARGET_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_EcuM_SHUTDOWN_TARGET_PROTECTION_Return
#endif
#if defined(SchM_EnterHook_EcuM_SHUTDOWN_TARGET_PROTECTION_Return)
#undef SchM_EnterHook_EcuM_SHUTDOWN_TARGET_PROTECTION_Return
extern void SchM_EnterHook_EcuM_SHUTDOWN_TARGET_PROTECTION_Return(void);
#else
#define SchM_EnterHook_EcuM_SHUTDOWN_TARGET_PROTECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_EcuM_SHUTDOWN_TARGET_PROTECTION_Return */

#if defined(SchM_EnterHook_EcuM_SHUTDOWN_TARGET_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_EcuM_SHUTDOWN_TARGET_PROTECTION_Start
#endif
#if defined(SchM_EnterHook_EcuM_SHUTDOWN_TARGET_PROTECTION_Start)
#undef SchM_EnterHook_EcuM_SHUTDOWN_TARGET_PROTECTION_Start
extern void SchM_EnterHook_EcuM_SHUTDOWN_TARGET_PROTECTION_Start(void);
#else
#define SchM_EnterHook_EcuM_SHUTDOWN_TARGET_PROTECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_EcuM_SHUTDOWN_TARGET_PROTECTION_Start */

#if defined(SchM_EnterHook_EcuM_STATE_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_EcuM_STATE_PROTECTION_Return
#endif
#if defined(SchM_EnterHook_EcuM_STATE_PROTECTION_Return)
#undef SchM_EnterHook_EcuM_STATE_PROTECTION_Return
extern void SchM_EnterHook_EcuM_STATE_PROTECTION_Return(void);
#else
#define SchM_EnterHook_EcuM_STATE_PROTECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_EcuM_STATE_PROTECTION_Return */

#if defined(SchM_EnterHook_EcuM_STATE_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_EcuM_STATE_PROTECTION_Start
#endif
#if defined(SchM_EnterHook_EcuM_STATE_PROTECTION_Start)
#undef SchM_EnterHook_EcuM_STATE_PROTECTION_Start
extern void SchM_EnterHook_EcuM_STATE_PROTECTION_Start(void);
#else
#define SchM_EnterHook_EcuM_STATE_PROTECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_EcuM_STATE_PROTECTION_Start */

#if defined(SchM_EnterHook_EcuM_WAKEUP_STATUS_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_EcuM_WAKEUP_STATUS_PROTECTION_Return
#endif
#if defined(SchM_EnterHook_EcuM_WAKEUP_STATUS_PROTECTION_Return)
#undef SchM_EnterHook_EcuM_WAKEUP_STATUS_PROTECTION_Return
extern void SchM_EnterHook_EcuM_WAKEUP_STATUS_PROTECTION_Return(void);
#else
#define SchM_EnterHook_EcuM_WAKEUP_STATUS_PROTECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_EcuM_WAKEUP_STATUS_PROTECTION_Return */

#if defined(SchM_EnterHook_EcuM_WAKEUP_STATUS_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_EcuM_WAKEUP_STATUS_PROTECTION_Start
#endif
#if defined(SchM_EnterHook_EcuM_WAKEUP_STATUS_PROTECTION_Start)
#undef SchM_EnterHook_EcuM_WAKEUP_STATUS_PROTECTION_Start
extern void SchM_EnterHook_EcuM_WAKEUP_STATUS_PROTECTION_Start(void);
#else
#define SchM_EnterHook_EcuM_WAKEUP_STATUS_PROTECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_EcuM_WAKEUP_STATUS_PROTECTION_Start */

#if defined(SchM_EnterHook_Fota_CRITICAL_SECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Fota_CRITICAL_SECTION_Return
#endif
#if defined(SchM_EnterHook_Fota_CRITICAL_SECTION_Return)
#undef SchM_EnterHook_Fota_CRITICAL_SECTION_Return
extern void SchM_EnterHook_Fota_CRITICAL_SECTION_Return(void);
#else
#define SchM_EnterHook_Fota_CRITICAL_SECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_Fota_CRITICAL_SECTION_Return */

#if defined(SchM_EnterHook_Fota_CRITICAL_SECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Fota_CRITICAL_SECTION_Start
#endif
#if defined(SchM_EnterHook_Fota_CRITICAL_SECTION_Start)
#undef SchM_EnterHook_Fota_CRITICAL_SECTION_Start
extern void SchM_EnterHook_Fota_CRITICAL_SECTION_Start(void);
#else
#define SchM_EnterHook_Fota_CRITICAL_SECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_Fota_CRITICAL_SECTION_Start */

#if defined(SchM_EnterHook_Gpt_GPT_EXCLUSIVE_AREA_0_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Gpt_GPT_EXCLUSIVE_AREA_0_Return
#endif
#if defined(SchM_EnterHook_Gpt_GPT_EXCLUSIVE_AREA_0_Return)
#undef SchM_EnterHook_Gpt_GPT_EXCLUSIVE_AREA_0_Return
extern void SchM_EnterHook_Gpt_GPT_EXCLUSIVE_AREA_0_Return(void);
#else
#define SchM_EnterHook_Gpt_GPT_EXCLUSIVE_AREA_0_Return() ((void)(0))
#endif /* SchM_EnterHook_Gpt_GPT_EXCLUSIVE_AREA_0_Return */

#if defined(SchM_EnterHook_Gpt_GPT_EXCLUSIVE_AREA_0_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Gpt_GPT_EXCLUSIVE_AREA_0_Start
#endif
#if defined(SchM_EnterHook_Gpt_GPT_EXCLUSIVE_AREA_0_Start)
#undef SchM_EnterHook_Gpt_GPT_EXCLUSIVE_AREA_0_Start
extern void SchM_EnterHook_Gpt_GPT_EXCLUSIVE_AREA_0_Start(void);
#else
#define SchM_EnterHook_Gpt_GPT_EXCLUSIVE_AREA_0_Start() ((void)(0))
#endif /* SchM_EnterHook_Gpt_GPT_EXCLUSIVE_AREA_0_Start */

#if defined(SchM_EnterHook_KeyM_GLOBALVAR_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_KeyM_GLOBALVAR_PROTECTION_Return
#endif
#if defined(SchM_EnterHook_KeyM_GLOBALVAR_PROTECTION_Return)
#undef SchM_EnterHook_KeyM_GLOBALVAR_PROTECTION_Return
extern void SchM_EnterHook_KeyM_GLOBALVAR_PROTECTION_Return(void);
#else
#define SchM_EnterHook_KeyM_GLOBALVAR_PROTECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_KeyM_GLOBALVAR_PROTECTION_Return */

#if defined(SchM_EnterHook_KeyM_GLOBALVAR_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_KeyM_GLOBALVAR_PROTECTION_Start
#endif
#if defined(SchM_EnterHook_KeyM_GLOBALVAR_PROTECTION_Start)
#undef SchM_EnterHook_KeyM_GLOBALVAR_PROTECTION_Start
extern void SchM_EnterHook_KeyM_GLOBALVAR_PROTECTION_Start(void);
#else
#define SchM_EnterHook_KeyM_GLOBALVAR_PROTECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_KeyM_GLOBALVAR_PROTECTION_Start */

#if defined(SchM_EnterHook_Mcu_MCU_EXCLUSIVE_AREA_0_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Mcu_MCU_EXCLUSIVE_AREA_0_Return
#endif
#if defined(SchM_EnterHook_Mcu_MCU_EXCLUSIVE_AREA_0_Return)
#undef SchM_EnterHook_Mcu_MCU_EXCLUSIVE_AREA_0_Return
extern void SchM_EnterHook_Mcu_MCU_EXCLUSIVE_AREA_0_Return(void);
#else
#define SchM_EnterHook_Mcu_MCU_EXCLUSIVE_AREA_0_Return() ((void)(0))
#endif /* SchM_EnterHook_Mcu_MCU_EXCLUSIVE_AREA_0_Return */

#if defined(SchM_EnterHook_Mcu_MCU_EXCLUSIVE_AREA_0_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Mcu_MCU_EXCLUSIVE_AREA_0_Start
#endif
#if defined(SchM_EnterHook_Mcu_MCU_EXCLUSIVE_AREA_0_Start)
#undef SchM_EnterHook_Mcu_MCU_EXCLUSIVE_AREA_0_Start
extern void SchM_EnterHook_Mcu_MCU_EXCLUSIVE_AREA_0_Start(void);
#else
#define SchM_EnterHook_Mcu_MCU_EXCLUSIVE_AREA_0_Start() ((void)(0))
#endif /* SchM_EnterHook_Mcu_MCU_EXCLUSIVE_AREA_0_Start */

#if defined(SchM_EnterHook_Mem_76_Pfls_CRITICAL_SECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Mem_76_Pfls_CRITICAL_SECTION_Return
#endif
#if defined(SchM_EnterHook_Mem_76_Pfls_CRITICAL_SECTION_Return)
#undef SchM_EnterHook_Mem_76_Pfls_CRITICAL_SECTION_Return
extern void SchM_EnterHook_Mem_76_Pfls_CRITICAL_SECTION_Return(void);
#else
#define SchM_EnterHook_Mem_76_Pfls_CRITICAL_SECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_Mem_76_Pfls_CRITICAL_SECTION_Return */

#if defined(SchM_EnterHook_Mem_76_Pfls_CRITICAL_SECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Mem_76_Pfls_CRITICAL_SECTION_Start
#endif
#if defined(SchM_EnterHook_Mem_76_Pfls_CRITICAL_SECTION_Start)
#undef SchM_EnterHook_Mem_76_Pfls_CRITICAL_SECTION_Start
extern void SchM_EnterHook_Mem_76_Pfls_CRITICAL_SECTION_Start(void);
#else
#define SchM_EnterHook_Mem_76_Pfls_CRITICAL_SECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_Mem_76_Pfls_CRITICAL_SECTION_Start */

#if defined(SchM_EnterHook_PduR_DATA_BUFFER_PROTECTION_AREA_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_PduR_DATA_BUFFER_PROTECTION_AREA_Return
#endif
#if defined(SchM_EnterHook_PduR_DATA_BUFFER_PROTECTION_AREA_Return)
#undef SchM_EnterHook_PduR_DATA_BUFFER_PROTECTION_AREA_Return
extern void SchM_EnterHook_PduR_DATA_BUFFER_PROTECTION_AREA_Return(void);
#else
#define SchM_EnterHook_PduR_DATA_BUFFER_PROTECTION_AREA_Return() ((void)(0))
#endif /* SchM_EnterHook_PduR_DATA_BUFFER_PROTECTION_AREA_Return */

#if defined(SchM_EnterHook_PduR_DATA_BUFFER_PROTECTION_AREA_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_PduR_DATA_BUFFER_PROTECTION_AREA_Start
#endif
#if defined(SchM_EnterHook_PduR_DATA_BUFFER_PROTECTION_AREA_Start)
#undef SchM_EnterHook_PduR_DATA_BUFFER_PROTECTION_AREA_Start
extern void SchM_EnterHook_PduR_DATA_BUFFER_PROTECTION_AREA_Start(void);
#else
#define SchM_EnterHook_PduR_DATA_BUFFER_PROTECTION_AREA_Start() ((void)(0))
#endif /* SchM_EnterHook_PduR_DATA_BUFFER_PROTECTION_AREA_Start */

#if defined(SchM_EnterHook_PduR_FIFO_STATUS_PROTECTION_AREA_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_PduR_FIFO_STATUS_PROTECTION_AREA_Return
#endif
#if defined(SchM_EnterHook_PduR_FIFO_STATUS_PROTECTION_AREA_Return)
#undef SchM_EnterHook_PduR_FIFO_STATUS_PROTECTION_AREA_Return
extern void SchM_EnterHook_PduR_FIFO_STATUS_PROTECTION_AREA_Return(void);
#else
#define SchM_EnterHook_PduR_FIFO_STATUS_PROTECTION_AREA_Return() ((void)(0))
#endif /* SchM_EnterHook_PduR_FIFO_STATUS_PROTECTION_AREA_Return */

#if defined(SchM_EnterHook_PduR_FIFO_STATUS_PROTECTION_AREA_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_PduR_FIFO_STATUS_PROTECTION_AREA_Start
#endif
#if defined(SchM_EnterHook_PduR_FIFO_STATUS_PROTECTION_AREA_Start)
#undef SchM_EnterHook_PduR_FIFO_STATUS_PROTECTION_AREA_Start
extern void SchM_EnterHook_PduR_FIFO_STATUS_PROTECTION_AREA_Start(void);
#else
#define SchM_EnterHook_PduR_FIFO_STATUS_PROTECTION_AREA_Start() ((void)(0))
#endif /* SchM_EnterHook_PduR_FIFO_STATUS_PROTECTION_AREA_Start */

#if defined(SchM_EnterHook_PduR_GROUP_STATUS_PROTECTION_AREA_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_PduR_GROUP_STATUS_PROTECTION_AREA_Return
#endif
#if defined(SchM_EnterHook_PduR_GROUP_STATUS_PROTECTION_AREA_Return)
#undef SchM_EnterHook_PduR_GROUP_STATUS_PROTECTION_AREA_Return
extern void SchM_EnterHook_PduR_GROUP_STATUS_PROTECTION_AREA_Return(void);
#else
#define SchM_EnterHook_PduR_GROUP_STATUS_PROTECTION_AREA_Return() ((void)(0))
#endif /* SchM_EnterHook_PduR_GROUP_STATUS_PROTECTION_AREA_Return */

#if defined(SchM_EnterHook_PduR_GROUP_STATUS_PROTECTION_AREA_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_PduR_GROUP_STATUS_PROTECTION_AREA_Start
#endif
#if defined(SchM_EnterHook_PduR_GROUP_STATUS_PROTECTION_AREA_Start)
#undef SchM_EnterHook_PduR_GROUP_STATUS_PROTECTION_AREA_Start
extern void SchM_EnterHook_PduR_GROUP_STATUS_PROTECTION_AREA_Start(void);
#else
#define SchM_EnterHook_PduR_GROUP_STATUS_PROTECTION_AREA_Start() ((void)(0))
#endif /* SchM_EnterHook_PduR_GROUP_STATUS_PROTECTION_AREA_Start */

#if defined(SchM_EnterHook_PduR_MULTICAST_PROTECTION_AREA_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_PduR_MULTICAST_PROTECTION_AREA_Return
#endif
#if defined(SchM_EnterHook_PduR_MULTICAST_PROTECTION_AREA_Return)
#undef SchM_EnterHook_PduR_MULTICAST_PROTECTION_AREA_Return
extern void SchM_EnterHook_PduR_MULTICAST_PROTECTION_AREA_Return(void);
#else
#define SchM_EnterHook_PduR_MULTICAST_PROTECTION_AREA_Return() ((void)(0))
#endif /* SchM_EnterHook_PduR_MULTICAST_PROTECTION_AREA_Return */

#if defined(SchM_EnterHook_PduR_MULTICAST_PROTECTION_AREA_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_PduR_MULTICAST_PROTECTION_AREA_Start
#endif
#if defined(SchM_EnterHook_PduR_MULTICAST_PROTECTION_AREA_Start)
#undef SchM_EnterHook_PduR_MULTICAST_PROTECTION_AREA_Start
extern void SchM_EnterHook_PduR_MULTICAST_PROTECTION_AREA_Start(void);
#else
#define SchM_EnterHook_PduR_MULTICAST_PROTECTION_AREA_Start() ((void)(0))
#endif /* SchM_EnterHook_PduR_MULTICAST_PROTECTION_AREA_Start */

#if defined(SchM_EnterHook_PduR_TP_GATEWAY_PROTECTION_AREA_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_PduR_TP_GATEWAY_PROTECTION_AREA_Return
#endif
#if defined(SchM_EnterHook_PduR_TP_GATEWAY_PROTECTION_AREA_Return)
#undef SchM_EnterHook_PduR_TP_GATEWAY_PROTECTION_AREA_Return
extern void SchM_EnterHook_PduR_TP_GATEWAY_PROTECTION_AREA_Return(void);
#else
#define SchM_EnterHook_PduR_TP_GATEWAY_PROTECTION_AREA_Return() ((void)(0))
#endif /* SchM_EnterHook_PduR_TP_GATEWAY_PROTECTION_AREA_Return */

#if defined(SchM_EnterHook_PduR_TP_GATEWAY_PROTECTION_AREA_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_PduR_TP_GATEWAY_PROTECTION_AREA_Start
#endif
#if defined(SchM_EnterHook_PduR_TP_GATEWAY_PROTECTION_AREA_Start)
#undef SchM_EnterHook_PduR_TP_GATEWAY_PROTECTION_AREA_Start
extern void SchM_EnterHook_PduR_TP_GATEWAY_PROTECTION_AREA_Start(void);
#else
#define SchM_EnterHook_PduR_TP_GATEWAY_PROTECTION_AREA_Start() ((void)(0))
#endif /* SchM_EnterHook_PduR_TP_GATEWAY_PROTECTION_AREA_Start */

#if defined(SchM_EnterHook_PduR_TP_TX_PROTECTION_AREA_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_PduR_TP_TX_PROTECTION_AREA_Return
#endif
#if defined(SchM_EnterHook_PduR_TP_TX_PROTECTION_AREA_Return)
#undef SchM_EnterHook_PduR_TP_TX_PROTECTION_AREA_Return
extern void SchM_EnterHook_PduR_TP_TX_PROTECTION_AREA_Return(void);
#else
#define SchM_EnterHook_PduR_TP_TX_PROTECTION_AREA_Return() ((void)(0))
#endif /* SchM_EnterHook_PduR_TP_TX_PROTECTION_AREA_Return */

#if defined(SchM_EnterHook_PduR_TP_TX_PROTECTION_AREA_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_PduR_TP_TX_PROTECTION_AREA_Start
#endif
#if defined(SchM_EnterHook_PduR_TP_TX_PROTECTION_AREA_Start)
#undef SchM_EnterHook_PduR_TP_TX_PROTECTION_AREA_Start
extern void SchM_EnterHook_PduR_TP_TX_PROTECTION_AREA_Start(void);
#else
#define SchM_EnterHook_PduR_TP_TX_PROTECTION_AREA_Start() ((void)(0))
#endif /* SchM_EnterHook_PduR_TP_TX_PROTECTION_AREA_Start */

#if defined(SchM_EnterHook_Port_PORT_EXCLUSIVE_AREA_0_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Port_PORT_EXCLUSIVE_AREA_0_Return
#endif
#if defined(SchM_EnterHook_Port_PORT_EXCLUSIVE_AREA_0_Return)
#undef SchM_EnterHook_Port_PORT_EXCLUSIVE_AREA_0_Return
extern void SchM_EnterHook_Port_PORT_EXCLUSIVE_AREA_0_Return(void);
#else
#define SchM_EnterHook_Port_PORT_EXCLUSIVE_AREA_0_Return() ((void)(0))
#endif /* SchM_EnterHook_Port_PORT_EXCLUSIVE_AREA_0_Return */

#if defined(SchM_EnterHook_Port_PORT_EXCLUSIVE_AREA_0_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Port_PORT_EXCLUSIVE_AREA_0_Start
#endif
#if defined(SchM_EnterHook_Port_PORT_EXCLUSIVE_AREA_0_Start)
#undef SchM_EnterHook_Port_PORT_EXCLUSIVE_AREA_0_Start
extern void SchM_EnterHook_Port_PORT_EXCLUSIVE_AREA_0_Start(void);
#else
#define SchM_EnterHook_Port_PORT_EXCLUSIVE_AREA_0_Start() ((void)(0))
#endif /* SchM_EnterHook_Port_PORT_EXCLUSIVE_AREA_0_Start */

#if defined(SchM_EnterHook_Spi_SPI_EXCLUSIVE_AREA_0_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Spi_SPI_EXCLUSIVE_AREA_0_Return
#endif
#if defined(SchM_EnterHook_Spi_SPI_EXCLUSIVE_AREA_0_Return)
#undef SchM_EnterHook_Spi_SPI_EXCLUSIVE_AREA_0_Return
extern void SchM_EnterHook_Spi_SPI_EXCLUSIVE_AREA_0_Return(void);
#else
#define SchM_EnterHook_Spi_SPI_EXCLUSIVE_AREA_0_Return() ((void)(0))
#endif /* SchM_EnterHook_Spi_SPI_EXCLUSIVE_AREA_0_Return */

#if defined(SchM_EnterHook_Spi_SPI_EXCLUSIVE_AREA_0_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Spi_SPI_EXCLUSIVE_AREA_0_Start
#endif
#if defined(SchM_EnterHook_Spi_SPI_EXCLUSIVE_AREA_0_Start)
#undef SchM_EnterHook_Spi_SPI_EXCLUSIVE_AREA_0_Start
extern void SchM_EnterHook_Spi_SPI_EXCLUSIVE_AREA_0_Start(void);
#else
#define SchM_EnterHook_Spi_SPI_EXCLUSIVE_AREA_0_Start() ((void)(0))
#endif /* SchM_EnterHook_Spi_SPI_EXCLUSIVE_AREA_0_Start */

#if defined(SchM_EnterHook_WdgM_FIRSTEXPIREDSEID_MULTICORE_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_WdgM_FIRSTEXPIREDSEID_MULTICORE_PROTECTION_Return
#endif
#if defined(SchM_EnterHook_WdgM_FIRSTEXPIREDSEID_MULTICORE_PROTECTION_Return)
#undef SchM_EnterHook_WdgM_FIRSTEXPIREDSEID_MULTICORE_PROTECTION_Return
extern void SchM_EnterHook_WdgM_FIRSTEXPIREDSEID_MULTICORE_PROTECTION_Return(void);
#else
#define SchM_EnterHook_WdgM_FIRSTEXPIREDSEID_MULTICORE_PROTECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_WdgM_FIRSTEXPIREDSEID_MULTICORE_PROTECTION_Return */

#if defined(SchM_EnterHook_WdgM_FIRSTEXPIREDSEID_MULTICORE_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_WdgM_FIRSTEXPIREDSEID_MULTICORE_PROTECTION_Start
#endif
#if defined(SchM_EnterHook_WdgM_FIRSTEXPIREDSEID_MULTICORE_PROTECTION_Start)
#undef SchM_EnterHook_WdgM_FIRSTEXPIREDSEID_MULTICORE_PROTECTION_Start
extern void SchM_EnterHook_WdgM_FIRSTEXPIREDSEID_MULTICORE_PROTECTION_Start(void);
#else
#define SchM_EnterHook_WdgM_FIRSTEXPIREDSEID_MULTICORE_PROTECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_WdgM_FIRSTEXPIREDSEID_MULTICORE_PROTECTION_Start */

#if defined(SchM_EnterHook_WdgM_GLOBALSUPVSNSTATUS_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_WdgM_GLOBALSUPVSNSTATUS_PROTECTION_Return
#endif
#if defined(SchM_EnterHook_WdgM_GLOBALSUPVSNSTATUS_PROTECTION_Return)
#undef SchM_EnterHook_WdgM_GLOBALSUPVSNSTATUS_PROTECTION_Return
extern void SchM_EnterHook_WdgM_GLOBALSUPVSNSTATUS_PROTECTION_Return(void);
#else
#define SchM_EnterHook_WdgM_GLOBALSUPVSNSTATUS_PROTECTION_Return() ((void)(0))
#endif /* SchM_EnterHook_WdgM_GLOBALSUPVSNSTATUS_PROTECTION_Return */

#if defined(SchM_EnterHook_WdgM_GLOBALSUPVSNSTATUS_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_WdgM_GLOBALSUPVSNSTATUS_PROTECTION_Start
#endif
#if defined(SchM_EnterHook_WdgM_GLOBALSUPVSNSTATUS_PROTECTION_Start)
#undef SchM_EnterHook_WdgM_GLOBALSUPVSNSTATUS_PROTECTION_Start
extern void SchM_EnterHook_WdgM_GLOBALSUPVSNSTATUS_PROTECTION_Start(void);
#else
#define SchM_EnterHook_WdgM_GLOBALSUPVSNSTATUS_PROTECTION_Start() ((void)(0))
#endif /* SchM_EnterHook_WdgM_GLOBALSUPVSNSTATUS_PROTECTION_Start */

#if defined(SchM_EnterHook_Wdg_66_IA_WDG_EXCLUSIVE_AREA_0_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Wdg_66_IA_WDG_EXCLUSIVE_AREA_0_Return
#endif
#if defined(SchM_EnterHook_Wdg_66_IA_WDG_EXCLUSIVE_AREA_0_Return)
#undef SchM_EnterHook_Wdg_66_IA_WDG_EXCLUSIVE_AREA_0_Return
extern void SchM_EnterHook_Wdg_66_IA_WDG_EXCLUSIVE_AREA_0_Return(void);
#else
#define SchM_EnterHook_Wdg_66_IA_WDG_EXCLUSIVE_AREA_0_Return() ((void)(0))
#endif /* SchM_EnterHook_Wdg_66_IA_WDG_EXCLUSIVE_AREA_0_Return */

#if defined(SchM_EnterHook_Wdg_66_IA_WDG_EXCLUSIVE_AREA_0_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_EnterHook_Wdg_66_IA_WDG_EXCLUSIVE_AREA_0_Start
#endif
#if defined(SchM_EnterHook_Wdg_66_IA_WDG_EXCLUSIVE_AREA_0_Start)
#undef SchM_EnterHook_Wdg_66_IA_WDG_EXCLUSIVE_AREA_0_Start
extern void SchM_EnterHook_Wdg_66_IA_WDG_EXCLUSIVE_AREA_0_Start(void);
#else
#define SchM_EnterHook_Wdg_66_IA_WDG_EXCLUSIVE_AREA_0_Start() ((void)(0))
#endif /* SchM_EnterHook_Wdg_66_IA_WDG_EXCLUSIVE_AREA_0_Start */

#if defined(SchM_ExitHook_BswM_DATA_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_BswM_DATA_PROTECTION_Return
#endif
#if defined(SchM_ExitHook_BswM_DATA_PROTECTION_Return)
#undef SchM_ExitHook_BswM_DATA_PROTECTION_Return
extern void SchM_ExitHook_BswM_DATA_PROTECTION_Return(void);
#else
#define SchM_ExitHook_BswM_DATA_PROTECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_BswM_DATA_PROTECTION_Return */

#if defined(SchM_ExitHook_BswM_DATA_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_BswM_DATA_PROTECTION_Start
#endif
#if defined(SchM_ExitHook_BswM_DATA_PROTECTION_Start)
#undef SchM_ExitHook_BswM_DATA_PROTECTION_Start
extern void SchM_ExitHook_BswM_DATA_PROTECTION_Start(void);
#else
#define SchM_ExitHook_BswM_DATA_PROTECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_BswM_DATA_PROTECTION_Start */

#if defined(SchM_ExitHook_BswM_RULEPREVRESULT_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_BswM_RULEPREVRESULT_PROTECTION_Return
#endif
#if defined(SchM_ExitHook_BswM_RULEPREVRESULT_PROTECTION_Return)
#undef SchM_ExitHook_BswM_RULEPREVRESULT_PROTECTION_Return
extern void SchM_ExitHook_BswM_RULEPREVRESULT_PROTECTION_Return(void);
#else
#define SchM_ExitHook_BswM_RULEPREVRESULT_PROTECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_BswM_RULEPREVRESULT_PROTECTION_Return */

#if defined(SchM_ExitHook_BswM_RULEPREVRESULT_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_BswM_RULEPREVRESULT_PROTECTION_Start
#endif
#if defined(SchM_ExitHook_BswM_RULEPREVRESULT_PROTECTION_Start)
#undef SchM_ExitHook_BswM_RULEPREVRESULT_PROTECTION_Start
extern void SchM_ExitHook_BswM_RULEPREVRESULT_PROTECTION_Start(void);
#else
#define SchM_ExitHook_BswM_RULEPREVRESULT_PROTECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_BswM_RULEPREVRESULT_PROTECTION_Start */

#if defined(SchM_ExitHook_BswM_RULESTATUS_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_BswM_RULESTATUS_PROTECTION_Return
#endif
#if defined(SchM_ExitHook_BswM_RULESTATUS_PROTECTION_Return)
#undef SchM_ExitHook_BswM_RULESTATUS_PROTECTION_Return
extern void SchM_ExitHook_BswM_RULESTATUS_PROTECTION_Return(void);
#else
#define SchM_ExitHook_BswM_RULESTATUS_PROTECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_BswM_RULESTATUS_PROTECTION_Return */

#if defined(SchM_ExitHook_BswM_RULESTATUS_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_BswM_RULESTATUS_PROTECTION_Start
#endif
#if defined(SchM_ExitHook_BswM_RULESTATUS_PROTECTION_Start)
#undef SchM_ExitHook_BswM_RULESTATUS_PROTECTION_Start
extern void SchM_ExitHook_BswM_RULESTATUS_PROTECTION_Start(void);
#else
#define SchM_ExitHook_BswM_RULESTATUS_PROTECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_BswM_RULESTATUS_PROTECTION_Start */

#if defined(SchM_ExitHook_CanIf_MODE_STATUS_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_CanIf_MODE_STATUS_PROTECTION_Return
#endif
#if defined(SchM_ExitHook_CanIf_MODE_STATUS_PROTECTION_Return)
#undef SchM_ExitHook_CanIf_MODE_STATUS_PROTECTION_Return
extern void SchM_ExitHook_CanIf_MODE_STATUS_PROTECTION_Return(void);
#else
#define SchM_ExitHook_CanIf_MODE_STATUS_PROTECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_CanIf_MODE_STATUS_PROTECTION_Return */

#if defined(SchM_ExitHook_CanIf_MODE_STATUS_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_CanIf_MODE_STATUS_PROTECTION_Start
#endif
#if defined(SchM_ExitHook_CanIf_MODE_STATUS_PROTECTION_Start)
#undef SchM_ExitHook_CanIf_MODE_STATUS_PROTECTION_Start
extern void SchM_ExitHook_CanIf_MODE_STATUS_PROTECTION_Start(void);
#else
#define SchM_ExitHook_CanIf_MODE_STATUS_PROTECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_CanIf_MODE_STATUS_PROTECTION_Start */

#if defined(SchM_ExitHook_CanIf_RX_DATA_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_CanIf_RX_DATA_PROTECTION_Return
#endif
#if defined(SchM_ExitHook_CanIf_RX_DATA_PROTECTION_Return)
#undef SchM_ExitHook_CanIf_RX_DATA_PROTECTION_Return
extern void SchM_ExitHook_CanIf_RX_DATA_PROTECTION_Return(void);
#else
#define SchM_ExitHook_CanIf_RX_DATA_PROTECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_CanIf_RX_DATA_PROTECTION_Return */

#if defined(SchM_ExitHook_CanIf_RX_DATA_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_CanIf_RX_DATA_PROTECTION_Start
#endif
#if defined(SchM_ExitHook_CanIf_RX_DATA_PROTECTION_Start)
#undef SchM_ExitHook_CanIf_RX_DATA_PROTECTION_Start
extern void SchM_ExitHook_CanIf_RX_DATA_PROTECTION_Start(void);
#else
#define SchM_ExitHook_CanIf_RX_DATA_PROTECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_CanIf_RX_DATA_PROTECTION_Start */

#if defined(SchM_ExitHook_CanIf_RX_NOTIFSTATUS_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_CanIf_RX_NOTIFSTATUS_PROTECTION_Return
#endif
#if defined(SchM_ExitHook_CanIf_RX_NOTIFSTATUS_PROTECTION_Return)
#undef SchM_ExitHook_CanIf_RX_NOTIFSTATUS_PROTECTION_Return
extern void SchM_ExitHook_CanIf_RX_NOTIFSTATUS_PROTECTION_Return(void);
#else
#define SchM_ExitHook_CanIf_RX_NOTIFSTATUS_PROTECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_CanIf_RX_NOTIFSTATUS_PROTECTION_Return */

#if defined(SchM_ExitHook_CanIf_RX_NOTIFSTATUS_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_CanIf_RX_NOTIFSTATUS_PROTECTION_Start
#endif
#if defined(SchM_ExitHook_CanIf_RX_NOTIFSTATUS_PROTECTION_Start)
#undef SchM_ExitHook_CanIf_RX_NOTIFSTATUS_PROTECTION_Start
extern void SchM_ExitHook_CanIf_RX_NOTIFSTATUS_PROTECTION_Start(void);
#else
#define SchM_ExitHook_CanIf_RX_NOTIFSTATUS_PROTECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_CanIf_RX_NOTIFSTATUS_PROTECTION_Start */

#if defined(SchM_ExitHook_CanIf_TX_DYNCANID_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_CanIf_TX_DYNCANID_PROTECTION_Return
#endif
#if defined(SchM_ExitHook_CanIf_TX_DYNCANID_PROTECTION_Return)
#undef SchM_ExitHook_CanIf_TX_DYNCANID_PROTECTION_Return
extern void SchM_ExitHook_CanIf_TX_DYNCANID_PROTECTION_Return(void);
#else
#define SchM_ExitHook_CanIf_TX_DYNCANID_PROTECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_CanIf_TX_DYNCANID_PROTECTION_Return */

#if defined(SchM_ExitHook_CanIf_TX_DYNCANID_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_CanIf_TX_DYNCANID_PROTECTION_Start
#endif
#if defined(SchM_ExitHook_CanIf_TX_DYNCANID_PROTECTION_Start)
#undef SchM_ExitHook_CanIf_TX_DYNCANID_PROTECTION_Start
extern void SchM_ExitHook_CanIf_TX_DYNCANID_PROTECTION_Start(void);
#else
#define SchM_ExitHook_CanIf_TX_DYNCANID_PROTECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_CanIf_TX_DYNCANID_PROTECTION_Start */

#if defined(SchM_ExitHook_CanIf_TX_NOTIFSTATUS_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_CanIf_TX_NOTIFSTATUS_PROTECTION_Return
#endif
#if defined(SchM_ExitHook_CanIf_TX_NOTIFSTATUS_PROTECTION_Return)
#undef SchM_ExitHook_CanIf_TX_NOTIFSTATUS_PROTECTION_Return
extern void SchM_ExitHook_CanIf_TX_NOTIFSTATUS_PROTECTION_Return(void);
#else
#define SchM_ExitHook_CanIf_TX_NOTIFSTATUS_PROTECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_CanIf_TX_NOTIFSTATUS_PROTECTION_Return */

#if defined(SchM_ExitHook_CanIf_TX_NOTIFSTATUS_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_CanIf_TX_NOTIFSTATUS_PROTECTION_Start
#endif
#if defined(SchM_ExitHook_CanIf_TX_NOTIFSTATUS_PROTECTION_Start)
#undef SchM_ExitHook_CanIf_TX_NOTIFSTATUS_PROTECTION_Start
extern void SchM_ExitHook_CanIf_TX_NOTIFSTATUS_PROTECTION_Start(void);
#else
#define SchM_ExitHook_CanIf_TX_NOTIFSTATUS_PROTECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_CanIf_TX_NOTIFSTATUS_PROTECTION_Start */

#if defined(SchM_ExitHook_CanIf_TX_QUEUE_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_CanIf_TX_QUEUE_PROTECTION_Return
#endif
#if defined(SchM_ExitHook_CanIf_TX_QUEUE_PROTECTION_Return)
#undef SchM_ExitHook_CanIf_TX_QUEUE_PROTECTION_Return
extern void SchM_ExitHook_CanIf_TX_QUEUE_PROTECTION_Return(void);
#else
#define SchM_ExitHook_CanIf_TX_QUEUE_PROTECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_CanIf_TX_QUEUE_PROTECTION_Return */

#if defined(SchM_ExitHook_CanIf_TX_QUEUE_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_CanIf_TX_QUEUE_PROTECTION_Start
#endif
#if defined(SchM_ExitHook_CanIf_TX_QUEUE_PROTECTION_Start)
#undef SchM_ExitHook_CanIf_TX_QUEUE_PROTECTION_Start
extern void SchM_ExitHook_CanIf_TX_QUEUE_PROTECTION_Start(void);
#else
#define SchM_ExitHook_CanIf_TX_QUEUE_PROTECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_CanIf_TX_QUEUE_PROTECTION_Start */

#if defined(SchM_ExitHook_CanSM_BUSOFF_STATUS_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_CanSM_BUSOFF_STATUS_PROTECTION_Return
#endif
#if defined(SchM_ExitHook_CanSM_BUSOFF_STATUS_PROTECTION_Return)
#undef SchM_ExitHook_CanSM_BUSOFF_STATUS_PROTECTION_Return
extern void SchM_ExitHook_CanSM_BUSOFF_STATUS_PROTECTION_Return(void);
#else
#define SchM_ExitHook_CanSM_BUSOFF_STATUS_PROTECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_CanSM_BUSOFF_STATUS_PROTECTION_Return */

#if defined(SchM_ExitHook_CanSM_BUSOFF_STATUS_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_CanSM_BUSOFF_STATUS_PROTECTION_Start
#endif
#if defined(SchM_ExitHook_CanSM_BUSOFF_STATUS_PROTECTION_Start)
#undef SchM_ExitHook_CanSM_BUSOFF_STATUS_PROTECTION_Start
extern void SchM_ExitHook_CanSM_BUSOFF_STATUS_PROTECTION_Start(void);
#else
#define SchM_ExitHook_CanSM_BUSOFF_STATUS_PROTECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_CanSM_BUSOFF_STATUS_PROTECTION_Start */

#if defined(SchM_ExitHook_CanSM_MODE_STATUS_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_CanSM_MODE_STATUS_PROTECTION_Return
#endif
#if defined(SchM_ExitHook_CanSM_MODE_STATUS_PROTECTION_Return)
#undef SchM_ExitHook_CanSM_MODE_STATUS_PROTECTION_Return
extern void SchM_ExitHook_CanSM_MODE_STATUS_PROTECTION_Return(void);
#else
#define SchM_ExitHook_CanSM_MODE_STATUS_PROTECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_CanSM_MODE_STATUS_PROTECTION_Return */

#if defined(SchM_ExitHook_CanSM_MODE_STATUS_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_CanSM_MODE_STATUS_PROTECTION_Start
#endif
#if defined(SchM_ExitHook_CanSM_MODE_STATUS_PROTECTION_Start)
#undef SchM_ExitHook_CanSM_MODE_STATUS_PROTECTION_Start
extern void SchM_ExitHook_CanSM_MODE_STATUS_PROTECTION_Start(void);
#else
#define SchM_ExitHook_CanSM_MODE_STATUS_PROTECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_CanSM_MODE_STATUS_PROTECTION_Start */

#if defined(SchM_ExitHook_CanTp_TIMER_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_CanTp_TIMER_PROTECTION_Return
#endif
#if defined(SchM_ExitHook_CanTp_TIMER_PROTECTION_Return)
#undef SchM_ExitHook_CanTp_TIMER_PROTECTION_Return
extern void SchM_ExitHook_CanTp_TIMER_PROTECTION_Return(void);
#else
#define SchM_ExitHook_CanTp_TIMER_PROTECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_CanTp_TIMER_PROTECTION_Return */

#if defined(SchM_ExitHook_CanTp_TIMER_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_CanTp_TIMER_PROTECTION_Start
#endif
#if defined(SchM_ExitHook_CanTp_TIMER_PROTECTION_Start)
#undef SchM_ExitHook_CanTp_TIMER_PROTECTION_Start
extern void SchM_ExitHook_CanTp_TIMER_PROTECTION_Start(void);
#else
#define SchM_ExitHook_CanTp_TIMER_PROTECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_CanTp_TIMER_PROTECTION_Start */

#if defined(SchM_ExitHook_CanTrcv_INTERRUPT_PROTECTION_AREA_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_CanTrcv_INTERRUPT_PROTECTION_AREA_Return
#endif
#if defined(SchM_ExitHook_CanTrcv_INTERRUPT_PROTECTION_AREA_Return)
#undef SchM_ExitHook_CanTrcv_INTERRUPT_PROTECTION_AREA_Return
extern void SchM_ExitHook_CanTrcv_INTERRUPT_PROTECTION_AREA_Return(void);
#else
#define SchM_ExitHook_CanTrcv_INTERRUPT_PROTECTION_AREA_Return() ((void)(0))
#endif /* SchM_ExitHook_CanTrcv_INTERRUPT_PROTECTION_AREA_Return */

#if defined(SchM_ExitHook_CanTrcv_INTERRUPT_PROTECTION_AREA_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_CanTrcv_INTERRUPT_PROTECTION_AREA_Start
#endif
#if defined(SchM_ExitHook_CanTrcv_INTERRUPT_PROTECTION_AREA_Start)
#undef SchM_ExitHook_CanTrcv_INTERRUPT_PROTECTION_AREA_Start
extern void SchM_ExitHook_CanTrcv_INTERRUPT_PROTECTION_AREA_Start(void);
#else
#define SchM_ExitHook_CanTrcv_INTERRUPT_PROTECTION_AREA_Start() ((void)(0))
#endif /* SchM_ExitHook_CanTrcv_INTERRUPT_PROTECTION_AREA_Start */

#if defined(SchM_ExitHook_Can_CAN_EXCLUSIVE_AREA_0_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Can_CAN_EXCLUSIVE_AREA_0_Return
#endif
#if defined(SchM_ExitHook_Can_CAN_EXCLUSIVE_AREA_0_Return)
#undef SchM_ExitHook_Can_CAN_EXCLUSIVE_AREA_0_Return
extern void SchM_ExitHook_Can_CAN_EXCLUSIVE_AREA_0_Return(void);
#else
#define SchM_ExitHook_Can_CAN_EXCLUSIVE_AREA_0_Return() ((void)(0))
#endif /* SchM_ExitHook_Can_CAN_EXCLUSIVE_AREA_0_Return */

#if defined(SchM_ExitHook_Can_CAN_EXCLUSIVE_AREA_0_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Can_CAN_EXCLUSIVE_AREA_0_Start
#endif
#if defined(SchM_ExitHook_Can_CAN_EXCLUSIVE_AREA_0_Start)
#undef SchM_ExitHook_Can_CAN_EXCLUSIVE_AREA_0_Start
extern void SchM_ExitHook_Can_CAN_EXCLUSIVE_AREA_0_Start(void);
#else
#define SchM_ExitHook_Can_CAN_EXCLUSIVE_AREA_0_Start() ((void)(0))
#endif /* SchM_ExitHook_Can_CAN_EXCLUSIVE_AREA_0_Start */

#if defined(SchM_ExitHook_ComM_CURRENT_MODE_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_ComM_CURRENT_MODE_PROTECTION_Return
#endif
#if defined(SchM_ExitHook_ComM_CURRENT_MODE_PROTECTION_Return)
#undef SchM_ExitHook_ComM_CURRENT_MODE_PROTECTION_Return
extern void SchM_ExitHook_ComM_CURRENT_MODE_PROTECTION_Return(void);
#else
#define SchM_ExitHook_ComM_CURRENT_MODE_PROTECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_ComM_CURRENT_MODE_PROTECTION_Return */

#if defined(SchM_ExitHook_ComM_CURRENT_MODE_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_ComM_CURRENT_MODE_PROTECTION_Start
#endif
#if defined(SchM_ExitHook_ComM_CURRENT_MODE_PROTECTION_Start)
#undef SchM_ExitHook_ComM_CURRENT_MODE_PROTECTION_Start
extern void SchM_ExitHook_ComM_CURRENT_MODE_PROTECTION_Start(void);
#else
#define SchM_ExitHook_ComM_CURRENT_MODE_PROTECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_ComM_CURRENT_MODE_PROTECTION_Start */

#if defined(SchM_ExitHook_ComM_DCM_DIAGNOSTIC_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_ComM_DCM_DIAGNOSTIC_PROTECTION_Return
#endif
#if defined(SchM_ExitHook_ComM_DCM_DIAGNOSTIC_PROTECTION_Return)
#undef SchM_ExitHook_ComM_DCM_DIAGNOSTIC_PROTECTION_Return
extern void SchM_ExitHook_ComM_DCM_DIAGNOSTIC_PROTECTION_Return(void);
#else
#define SchM_ExitHook_ComM_DCM_DIAGNOSTIC_PROTECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_ComM_DCM_DIAGNOSTIC_PROTECTION_Return */

#if defined(SchM_ExitHook_ComM_DCM_DIAGNOSTIC_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_ComM_DCM_DIAGNOSTIC_PROTECTION_Start
#endif
#if defined(SchM_ExitHook_ComM_DCM_DIAGNOSTIC_PROTECTION_Start)
#undef SchM_ExitHook_ComM_DCM_DIAGNOSTIC_PROTECTION_Start
extern void SchM_ExitHook_ComM_DCM_DIAGNOSTIC_PROTECTION_Start(void);
#else
#define SchM_ExitHook_ComM_DCM_DIAGNOSTIC_PROTECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_ComM_DCM_DIAGNOSTIC_PROTECTION_Start */

#if defined(SchM_ExitHook_ComM_ECUM_WAKEUP_IND_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_ComM_ECUM_WAKEUP_IND_Return
#endif
#if defined(SchM_ExitHook_ComM_ECUM_WAKEUP_IND_Return)
#undef SchM_ExitHook_ComM_ECUM_WAKEUP_IND_Return
extern void SchM_ExitHook_ComM_ECUM_WAKEUP_IND_Return(void);
#else
#define SchM_ExitHook_ComM_ECUM_WAKEUP_IND_Return() ((void)(0))
#endif /* SchM_ExitHook_ComM_ECUM_WAKEUP_IND_Return */

#if defined(SchM_ExitHook_ComM_ECUM_WAKEUP_IND_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_ComM_ECUM_WAKEUP_IND_Start
#endif
#if defined(SchM_ExitHook_ComM_ECUM_WAKEUP_IND_Start)
#undef SchM_ExitHook_ComM_ECUM_WAKEUP_IND_Start
extern void SchM_ExitHook_ComM_ECUM_WAKEUP_IND_Start(void);
#else
#define SchM_ExitHook_ComM_ECUM_WAKEUP_IND_Start() ((void)(0))
#endif /* SchM_ExitHook_ComM_ECUM_WAKEUP_IND_Start */

#if defined(SchM_ExitHook_ComM_INHIBIT_CNT_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_ComM_INHIBIT_CNT_PROTECTION_Return
#endif
#if defined(SchM_ExitHook_ComM_INHIBIT_CNT_PROTECTION_Return)
#undef SchM_ExitHook_ComM_INHIBIT_CNT_PROTECTION_Return
extern void SchM_ExitHook_ComM_INHIBIT_CNT_PROTECTION_Return(void);
#else
#define SchM_ExitHook_ComM_INHIBIT_CNT_PROTECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_ComM_INHIBIT_CNT_PROTECTION_Return */

#if defined(SchM_ExitHook_ComM_INHIBIT_CNT_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_ComM_INHIBIT_CNT_PROTECTION_Start
#endif
#if defined(SchM_ExitHook_ComM_INHIBIT_CNT_PROTECTION_Start)
#undef SchM_ExitHook_ComM_INHIBIT_CNT_PROTECTION_Start
extern void SchM_ExitHook_ComM_INHIBIT_CNT_PROTECTION_Start(void);
#else
#define SchM_ExitHook_ComM_INHIBIT_CNT_PROTECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_ComM_INHIBIT_CNT_PROTECTION_Start */

#if defined(SchM_ExitHook_ComM_NM_INDICATION_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_ComM_NM_INDICATION_PROTECTION_Return
#endif
#if defined(SchM_ExitHook_ComM_NM_INDICATION_PROTECTION_Return)
#undef SchM_ExitHook_ComM_NM_INDICATION_PROTECTION_Return
extern void SchM_ExitHook_ComM_NM_INDICATION_PROTECTION_Return(void);
#else
#define SchM_ExitHook_ComM_NM_INDICATION_PROTECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_ComM_NM_INDICATION_PROTECTION_Return */

#if defined(SchM_ExitHook_ComM_NM_INDICATION_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_ComM_NM_INDICATION_PROTECTION_Start
#endif
#if defined(SchM_ExitHook_ComM_NM_INDICATION_PROTECTION_Start)
#undef SchM_ExitHook_ComM_NM_INDICATION_PROTECTION_Start
extern void SchM_ExitHook_ComM_NM_INDICATION_PROTECTION_Start(void);
#else
#define SchM_ExitHook_ComM_NM_INDICATION_PROTECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_ComM_NM_INDICATION_PROTECTION_Start */

#if defined(SchM_ExitHook_ComM_PNC_PREPARE_TIMER_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_ComM_PNC_PREPARE_TIMER_Return
#endif
#if defined(SchM_ExitHook_ComM_PNC_PREPARE_TIMER_Return)
#undef SchM_ExitHook_ComM_PNC_PREPARE_TIMER_Return
extern void SchM_ExitHook_ComM_PNC_PREPARE_TIMER_Return(void);
#else
#define SchM_ExitHook_ComM_PNC_PREPARE_TIMER_Return() ((void)(0))
#endif /* SchM_ExitHook_ComM_PNC_PREPARE_TIMER_Return */

#if defined(SchM_ExitHook_ComM_PNC_PREPARE_TIMER_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_ComM_PNC_PREPARE_TIMER_Start
#endif
#if defined(SchM_ExitHook_ComM_PNC_PREPARE_TIMER_Start)
#undef SchM_ExitHook_ComM_PNC_PREPARE_TIMER_Start
extern void SchM_ExitHook_ComM_PNC_PREPARE_TIMER_Start(void);
#else
#define SchM_ExitHook_ComM_PNC_PREPARE_TIMER_Start() ((void)(0))
#endif /* SchM_ExitHook_ComM_PNC_PREPARE_TIMER_Start */

#if defined(SchM_ExitHook_ComM_PNC_WAKEUP_IND_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_ComM_PNC_WAKEUP_IND_Return
#endif
#if defined(SchM_ExitHook_ComM_PNC_WAKEUP_IND_Return)
#undef SchM_ExitHook_ComM_PNC_WAKEUP_IND_Return
extern void SchM_ExitHook_ComM_PNC_WAKEUP_IND_Return(void);
#else
#define SchM_ExitHook_ComM_PNC_WAKEUP_IND_Return() ((void)(0))
#endif /* SchM_ExitHook_ComM_PNC_WAKEUP_IND_Return */

#if defined(SchM_ExitHook_ComM_PNC_WAKEUP_IND_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_ComM_PNC_WAKEUP_IND_Start
#endif
#if defined(SchM_ExitHook_ComM_PNC_WAKEUP_IND_Start)
#undef SchM_ExitHook_ComM_PNC_WAKEUP_IND_Start
extern void SchM_ExitHook_ComM_PNC_WAKEUP_IND_Start(void);
#else
#define SchM_ExitHook_ComM_PNC_WAKEUP_IND_Start() ((void)(0))
#endif /* SchM_ExitHook_ComM_PNC_WAKEUP_IND_Start */

#if defined(SchM_ExitHook_ComM_REQ_MODECNT_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_ComM_REQ_MODECNT_PROTECTION_Return
#endif
#if defined(SchM_ExitHook_ComM_REQ_MODECNT_PROTECTION_Return)
#undef SchM_ExitHook_ComM_REQ_MODECNT_PROTECTION_Return
extern void SchM_ExitHook_ComM_REQ_MODECNT_PROTECTION_Return(void);
#else
#define SchM_ExitHook_ComM_REQ_MODECNT_PROTECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_ComM_REQ_MODECNT_PROTECTION_Return */

#if defined(SchM_ExitHook_ComM_REQ_MODECNT_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_ComM_REQ_MODECNT_PROTECTION_Start
#endif
#if defined(SchM_ExitHook_ComM_REQ_MODECNT_PROTECTION_Start)
#undef SchM_ExitHook_ComM_REQ_MODECNT_PROTECTION_Start
extern void SchM_ExitHook_ComM_REQ_MODECNT_PROTECTION_Start(void);
#else
#define SchM_ExitHook_ComM_REQ_MODECNT_PROTECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_ComM_REQ_MODECNT_PROTECTION_Start */

#if defined(SchM_ExitHook_Crypto_76_HaeModule_GLOBALVAR_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Crypto_76_HaeModule_GLOBALVAR_PROTECTION_Return
#endif
#if defined(SchM_ExitHook_Crypto_76_HaeModule_GLOBALVAR_PROTECTION_Return)
#undef SchM_ExitHook_Crypto_76_HaeModule_GLOBALVAR_PROTECTION_Return
extern void SchM_ExitHook_Crypto_76_HaeModule_GLOBALVAR_PROTECTION_Return(void);
#else
#define SchM_ExitHook_Crypto_76_HaeModule_GLOBALVAR_PROTECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_Crypto_76_HaeModule_GLOBALVAR_PROTECTION_Return */

#if defined(SchM_ExitHook_Crypto_76_HaeModule_GLOBALVAR_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Crypto_76_HaeModule_GLOBALVAR_PROTECTION_Start
#endif
#if defined(SchM_ExitHook_Crypto_76_HaeModule_GLOBALVAR_PROTECTION_Start)
#undef SchM_ExitHook_Crypto_76_HaeModule_GLOBALVAR_PROTECTION_Start
extern void SchM_ExitHook_Crypto_76_HaeModule_GLOBALVAR_PROTECTION_Start(void);
#else
#define SchM_ExitHook_Crypto_76_HaeModule_GLOBALVAR_PROTECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_Crypto_76_HaeModule_GLOBALVAR_PROTECTION_Start */

#if defined(SchM_ExitHook_Csm_GLOBALVAR_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Csm_GLOBALVAR_PROTECTION_Return
#endif
#if defined(SchM_ExitHook_Csm_GLOBALVAR_PROTECTION_Return)
#undef SchM_ExitHook_Csm_GLOBALVAR_PROTECTION_Return
extern void SchM_ExitHook_Csm_GLOBALVAR_PROTECTION_Return(void);
#else
#define SchM_ExitHook_Csm_GLOBALVAR_PROTECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_Csm_GLOBALVAR_PROTECTION_Return */

#if defined(SchM_ExitHook_Csm_GLOBALVAR_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Csm_GLOBALVAR_PROTECTION_Start
#endif
#if defined(SchM_ExitHook_Csm_GLOBALVAR_PROTECTION_Start)
#undef SchM_ExitHook_Csm_GLOBALVAR_PROTECTION_Start
extern void SchM_ExitHook_Csm_GLOBALVAR_PROTECTION_Start(void);
#else
#define SchM_ExitHook_Csm_GLOBALVAR_PROTECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_Csm_GLOBALVAR_PROTECTION_Start */

#if defined(SchM_ExitHook_Dcm_DATA_UPDATE_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Dcm_DATA_UPDATE_Return
#endif
#if defined(SchM_ExitHook_Dcm_DATA_UPDATE_Return)
#undef SchM_ExitHook_Dcm_DATA_UPDATE_Return
extern void SchM_ExitHook_Dcm_DATA_UPDATE_Return(void);
#else
#define SchM_ExitHook_Dcm_DATA_UPDATE_Return() ((void)(0))
#endif /* SchM_ExitHook_Dcm_DATA_UPDATE_Return */

#if defined(SchM_ExitHook_Dcm_DATA_UPDATE_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Dcm_DATA_UPDATE_Start
#endif
#if defined(SchM_ExitHook_Dcm_DATA_UPDATE_Start)
#undef SchM_ExitHook_Dcm_DATA_UPDATE_Start
extern void SchM_ExitHook_Dcm_DATA_UPDATE_Start(void);
#else
#define SchM_ExitHook_Dcm_DATA_UPDATE_Start() ((void)(0))
#endif /* SchM_ExitHook_Dcm_DATA_UPDATE_Start */

#if defined(SchM_ExitHook_Dcm_ProtclProtection_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Dcm_ProtclProtection_Return
#endif
#if defined(SchM_ExitHook_Dcm_ProtclProtection_Return)
#undef SchM_ExitHook_Dcm_ProtclProtection_Return
extern void SchM_ExitHook_Dcm_ProtclProtection_Return(void);
#else
#define SchM_ExitHook_Dcm_ProtclProtection_Return() ((void)(0))
#endif /* SchM_ExitHook_Dcm_ProtclProtection_Return */

#if defined(SchM_ExitHook_Dcm_ProtclProtection_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Dcm_ProtclProtection_Start
#endif
#if defined(SchM_ExitHook_Dcm_ProtclProtection_Start)
#undef SchM_ExitHook_Dcm_ProtclProtection_Start
extern void SchM_ExitHook_Dcm_ProtclProtection_Start(void);
#else
#define SchM_ExitHook_Dcm_ProtclProtection_Start() ((void)(0))
#endif /* SchM_ExitHook_Dcm_ProtclProtection_Start */

#if defined(SchM_ExitHook_Dcm_RxLengthProtection_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Dcm_RxLengthProtection_Return
#endif
#if defined(SchM_ExitHook_Dcm_RxLengthProtection_Return)
#undef SchM_ExitHook_Dcm_RxLengthProtection_Return
extern void SchM_ExitHook_Dcm_RxLengthProtection_Return(void);
#else
#define SchM_ExitHook_Dcm_RxLengthProtection_Return() ((void)(0))
#endif /* SchM_ExitHook_Dcm_RxLengthProtection_Return */

#if defined(SchM_ExitHook_Dcm_RxLengthProtection_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Dcm_RxLengthProtection_Start
#endif
#if defined(SchM_ExitHook_Dcm_RxLengthProtection_Start)
#undef SchM_ExitHook_Dcm_RxLengthProtection_Start
extern void SchM_ExitHook_Dcm_RxLengthProtection_Start(void);
#else
#define SchM_ExitHook_Dcm_RxLengthProtection_Start() ((void)(0))
#endif /* SchM_ExitHook_Dcm_RxLengthProtection_Start */

#if defined(SchM_ExitHook_Dcm_RxPduIdProtection_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Dcm_RxPduIdProtection_Return
#endif
#if defined(SchM_ExitHook_Dcm_RxPduIdProtection_Return)
#undef SchM_ExitHook_Dcm_RxPduIdProtection_Return
extern void SchM_ExitHook_Dcm_RxPduIdProtection_Return(void);
#else
#define SchM_ExitHook_Dcm_RxPduIdProtection_Return() ((void)(0))
#endif /* SchM_ExitHook_Dcm_RxPduIdProtection_Return */

#if defined(SchM_ExitHook_Dcm_RxPduIdProtection_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Dcm_RxPduIdProtection_Start
#endif
#if defined(SchM_ExitHook_Dcm_RxPduIdProtection_Start)
#undef SchM_ExitHook_Dcm_RxPduIdProtection_Start
extern void SchM_ExitHook_Dcm_RxPduIdProtection_Start(void);
#else
#define SchM_ExitHook_Dcm_RxPduIdProtection_Start() ((void)(0))
#endif /* SchM_ExitHook_Dcm_RxPduIdProtection_Start */

#if defined(SchM_ExitHook_Dcm_SIGNAL_DATA_PROTECTION_AREA_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Dcm_SIGNAL_DATA_PROTECTION_AREA_Return
#endif
#if defined(SchM_ExitHook_Dcm_SIGNAL_DATA_PROTECTION_AREA_Return)
#undef SchM_ExitHook_Dcm_SIGNAL_DATA_PROTECTION_AREA_Return
extern void SchM_ExitHook_Dcm_SIGNAL_DATA_PROTECTION_AREA_Return(void);
#else
#define SchM_ExitHook_Dcm_SIGNAL_DATA_PROTECTION_AREA_Return() ((void)(0))
#endif /* SchM_ExitHook_Dcm_SIGNAL_DATA_PROTECTION_AREA_Return */

#if defined(SchM_ExitHook_Dcm_SIGNAL_DATA_PROTECTION_AREA_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Dcm_SIGNAL_DATA_PROTECTION_AREA_Start
#endif
#if defined(SchM_ExitHook_Dcm_SIGNAL_DATA_PROTECTION_AREA_Start)
#undef SchM_ExitHook_Dcm_SIGNAL_DATA_PROTECTION_AREA_Start
extern void SchM_ExitHook_Dcm_SIGNAL_DATA_PROTECTION_AREA_Start(void);
#else
#define SchM_ExitHook_Dcm_SIGNAL_DATA_PROTECTION_AREA_Start() ((void)(0))
#endif /* SchM_ExitHook_Dcm_SIGNAL_DATA_PROTECTION_AREA_Start */

#if defined(SchM_ExitHook_Dcm_SecurityAccessProtection_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Dcm_SecurityAccessProtection_Return
#endif
#if defined(SchM_ExitHook_Dcm_SecurityAccessProtection_Return)
#undef SchM_ExitHook_Dcm_SecurityAccessProtection_Return
extern void SchM_ExitHook_Dcm_SecurityAccessProtection_Return(void);
#else
#define SchM_ExitHook_Dcm_SecurityAccessProtection_Return() ((void)(0))
#endif /* SchM_ExitHook_Dcm_SecurityAccessProtection_Return */

#if defined(SchM_ExitHook_Dcm_SecurityAccessProtection_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Dcm_SecurityAccessProtection_Start
#endif
#if defined(SchM_ExitHook_Dcm_SecurityAccessProtection_Start)
#undef SchM_ExitHook_Dcm_SecurityAccessProtection_Start
extern void SchM_ExitHook_Dcm_SecurityAccessProtection_Start(void);
#else
#define SchM_ExitHook_Dcm_SecurityAccessProtection_Start() ((void)(0))
#endif /* SchM_ExitHook_Dcm_SecurityAccessProtection_Start */

#if defined(SchM_ExitHook_Dcm_TimerProtection_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Dcm_TimerProtection_Return
#endif
#if defined(SchM_ExitHook_Dcm_TimerProtection_Return)
#undef SchM_ExitHook_Dcm_TimerProtection_Return
extern void SchM_ExitHook_Dcm_TimerProtection_Return(void);
#else
#define SchM_ExitHook_Dcm_TimerProtection_Return() ((void)(0))
#endif /* SchM_ExitHook_Dcm_TimerProtection_Return */

#if defined(SchM_ExitHook_Dcm_TimerProtection_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Dcm_TimerProtection_Start
#endif
#if defined(SchM_ExitHook_Dcm_TimerProtection_Start)
#undef SchM_ExitHook_Dcm_TimerProtection_Start
extern void SchM_ExitHook_Dcm_TimerProtection_Start(void);
#else
#define SchM_ExitHook_Dcm_TimerProtection_Start() ((void)(0))
#endif /* SchM_ExitHook_Dcm_TimerProtection_Start */

#if defined(SchM_ExitHook_Det_RAM_DATA_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Det_RAM_DATA_PROTECTION_Return
#endif
#if defined(SchM_ExitHook_Det_RAM_DATA_PROTECTION_Return)
#undef SchM_ExitHook_Det_RAM_DATA_PROTECTION_Return
extern void SchM_ExitHook_Det_RAM_DATA_PROTECTION_Return(void);
#else
#define SchM_ExitHook_Det_RAM_DATA_PROTECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_Det_RAM_DATA_PROTECTION_Return */

#if defined(SchM_ExitHook_Det_RAM_DATA_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Det_RAM_DATA_PROTECTION_Start
#endif
#if defined(SchM_ExitHook_Det_RAM_DATA_PROTECTION_Start)
#undef SchM_ExitHook_Det_RAM_DATA_PROTECTION_Start
extern void SchM_ExitHook_Det_RAM_DATA_PROTECTION_Start(void);
#else
#define SchM_ExitHook_Det_RAM_DATA_PROTECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_Det_RAM_DATA_PROTECTION_Start */

#if defined(SchM_ExitHook_Dio_DIO_EXCLUSIVE_AREA_0_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Dio_DIO_EXCLUSIVE_AREA_0_Return
#endif
#if defined(SchM_ExitHook_Dio_DIO_EXCLUSIVE_AREA_0_Return)
#undef SchM_ExitHook_Dio_DIO_EXCLUSIVE_AREA_0_Return
extern void SchM_ExitHook_Dio_DIO_EXCLUSIVE_AREA_0_Return(void);
#else
#define SchM_ExitHook_Dio_DIO_EXCLUSIVE_AREA_0_Return() ((void)(0))
#endif /* SchM_ExitHook_Dio_DIO_EXCLUSIVE_AREA_0_Return */

#if defined(SchM_ExitHook_Dio_DIO_EXCLUSIVE_AREA_0_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Dio_DIO_EXCLUSIVE_AREA_0_Start
#endif
#if defined(SchM_ExitHook_Dio_DIO_EXCLUSIVE_AREA_0_Start)
#undef SchM_ExitHook_Dio_DIO_EXCLUSIVE_AREA_0_Start
extern void SchM_ExitHook_Dio_DIO_EXCLUSIVE_AREA_0_Start(void);
#else
#define SchM_ExitHook_Dio_DIO_EXCLUSIVE_AREA_0_Start() ((void)(0))
#endif /* SchM_ExitHook_Dio_DIO_EXCLUSIVE_AREA_0_Start */

#if defined(SchM_ExitHook_EcuM_ALARM_TIME_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_EcuM_ALARM_TIME_PROTECTION_Return
#endif
#if defined(SchM_ExitHook_EcuM_ALARM_TIME_PROTECTION_Return)
#undef SchM_ExitHook_EcuM_ALARM_TIME_PROTECTION_Return
extern void SchM_ExitHook_EcuM_ALARM_TIME_PROTECTION_Return(void);
#else
#define SchM_ExitHook_EcuM_ALARM_TIME_PROTECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_EcuM_ALARM_TIME_PROTECTION_Return */

#if defined(SchM_ExitHook_EcuM_ALARM_TIME_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_EcuM_ALARM_TIME_PROTECTION_Start
#endif
#if defined(SchM_ExitHook_EcuM_ALARM_TIME_PROTECTION_Start)
#undef SchM_ExitHook_EcuM_ALARM_TIME_PROTECTION_Start
extern void SchM_ExitHook_EcuM_ALARM_TIME_PROTECTION_Start(void);
#else
#define SchM_ExitHook_EcuM_ALARM_TIME_PROTECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_EcuM_ALARM_TIME_PROTECTION_Start */

#if defined(SchM_ExitHook_EcuM_BOOT_TARGET_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_EcuM_BOOT_TARGET_PROTECTION_Return
#endif
#if defined(SchM_ExitHook_EcuM_BOOT_TARGET_PROTECTION_Return)
#undef SchM_ExitHook_EcuM_BOOT_TARGET_PROTECTION_Return
extern void SchM_ExitHook_EcuM_BOOT_TARGET_PROTECTION_Return(void);
#else
#define SchM_ExitHook_EcuM_BOOT_TARGET_PROTECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_EcuM_BOOT_TARGET_PROTECTION_Return */

#if defined(SchM_ExitHook_EcuM_BOOT_TARGET_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_EcuM_BOOT_TARGET_PROTECTION_Start
#endif
#if defined(SchM_ExitHook_EcuM_BOOT_TARGET_PROTECTION_Start)
#undef SchM_ExitHook_EcuM_BOOT_TARGET_PROTECTION_Start
extern void SchM_ExitHook_EcuM_BOOT_TARGET_PROTECTION_Start(void);
#else
#define SchM_ExitHook_EcuM_BOOT_TARGET_PROTECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_EcuM_BOOT_TARGET_PROTECTION_Start */

#if defined(SchM_ExitHook_EcuM_SHUTDOWN_CAUSE_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_EcuM_SHUTDOWN_CAUSE_Return
#endif
#if defined(SchM_ExitHook_EcuM_SHUTDOWN_CAUSE_Return)
#undef SchM_ExitHook_EcuM_SHUTDOWN_CAUSE_Return
extern void SchM_ExitHook_EcuM_SHUTDOWN_CAUSE_Return(void);
#else
#define SchM_ExitHook_EcuM_SHUTDOWN_CAUSE_Return() ((void)(0))
#endif /* SchM_ExitHook_EcuM_SHUTDOWN_CAUSE_Return */

#if defined(SchM_ExitHook_EcuM_SHUTDOWN_CAUSE_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_EcuM_SHUTDOWN_CAUSE_Start
#endif
#if defined(SchM_ExitHook_EcuM_SHUTDOWN_CAUSE_Start)
#undef SchM_ExitHook_EcuM_SHUTDOWN_CAUSE_Start
extern void SchM_ExitHook_EcuM_SHUTDOWN_CAUSE_Start(void);
#else
#define SchM_ExitHook_EcuM_SHUTDOWN_CAUSE_Start() ((void)(0))
#endif /* SchM_ExitHook_EcuM_SHUTDOWN_CAUSE_Start */

#if defined(SchM_ExitHook_EcuM_SHUTDOWN_OR_SLEEP_FLAG_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_EcuM_SHUTDOWN_OR_SLEEP_FLAG_PROTECTION_Return
#endif
#if defined(SchM_ExitHook_EcuM_SHUTDOWN_OR_SLEEP_FLAG_PROTECTION_Return)
#undef SchM_ExitHook_EcuM_SHUTDOWN_OR_SLEEP_FLAG_PROTECTION_Return
extern void SchM_ExitHook_EcuM_SHUTDOWN_OR_SLEEP_FLAG_PROTECTION_Return(void);
#else
#define SchM_ExitHook_EcuM_SHUTDOWN_OR_SLEEP_FLAG_PROTECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_EcuM_SHUTDOWN_OR_SLEEP_FLAG_PROTECTION_Return */

#if defined(SchM_ExitHook_EcuM_SHUTDOWN_OR_SLEEP_FLAG_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_EcuM_SHUTDOWN_OR_SLEEP_FLAG_PROTECTION_Start
#endif
#if defined(SchM_ExitHook_EcuM_SHUTDOWN_OR_SLEEP_FLAG_PROTECTION_Start)
#undef SchM_ExitHook_EcuM_SHUTDOWN_OR_SLEEP_FLAG_PROTECTION_Start
extern void SchM_ExitHook_EcuM_SHUTDOWN_OR_SLEEP_FLAG_PROTECTION_Start(void);
#else
#define SchM_ExitHook_EcuM_SHUTDOWN_OR_SLEEP_FLAG_PROTECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_EcuM_SHUTDOWN_OR_SLEEP_FLAG_PROTECTION_Start */

#if defined(SchM_ExitHook_EcuM_SHUTDOWN_TARGET_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_EcuM_SHUTDOWN_TARGET_PROTECTION_Return
#endif
#if defined(SchM_ExitHook_EcuM_SHUTDOWN_TARGET_PROTECTION_Return)
#undef SchM_ExitHook_EcuM_SHUTDOWN_TARGET_PROTECTION_Return
extern void SchM_ExitHook_EcuM_SHUTDOWN_TARGET_PROTECTION_Return(void);
#else
#define SchM_ExitHook_EcuM_SHUTDOWN_TARGET_PROTECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_EcuM_SHUTDOWN_TARGET_PROTECTION_Return */

#if defined(SchM_ExitHook_EcuM_SHUTDOWN_TARGET_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_EcuM_SHUTDOWN_TARGET_PROTECTION_Start
#endif
#if defined(SchM_ExitHook_EcuM_SHUTDOWN_TARGET_PROTECTION_Start)
#undef SchM_ExitHook_EcuM_SHUTDOWN_TARGET_PROTECTION_Start
extern void SchM_ExitHook_EcuM_SHUTDOWN_TARGET_PROTECTION_Start(void);
#else
#define SchM_ExitHook_EcuM_SHUTDOWN_TARGET_PROTECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_EcuM_SHUTDOWN_TARGET_PROTECTION_Start */

#if defined(SchM_ExitHook_EcuM_STATE_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_EcuM_STATE_PROTECTION_Return
#endif
#if defined(SchM_ExitHook_EcuM_STATE_PROTECTION_Return)
#undef SchM_ExitHook_EcuM_STATE_PROTECTION_Return
extern void SchM_ExitHook_EcuM_STATE_PROTECTION_Return(void);
#else
#define SchM_ExitHook_EcuM_STATE_PROTECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_EcuM_STATE_PROTECTION_Return */

#if defined(SchM_ExitHook_EcuM_STATE_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_EcuM_STATE_PROTECTION_Start
#endif
#if defined(SchM_ExitHook_EcuM_STATE_PROTECTION_Start)
#undef SchM_ExitHook_EcuM_STATE_PROTECTION_Start
extern void SchM_ExitHook_EcuM_STATE_PROTECTION_Start(void);
#else
#define SchM_ExitHook_EcuM_STATE_PROTECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_EcuM_STATE_PROTECTION_Start */

#if defined(SchM_ExitHook_EcuM_WAKEUP_STATUS_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_EcuM_WAKEUP_STATUS_PROTECTION_Return
#endif
#if defined(SchM_ExitHook_EcuM_WAKEUP_STATUS_PROTECTION_Return)
#undef SchM_ExitHook_EcuM_WAKEUP_STATUS_PROTECTION_Return
extern void SchM_ExitHook_EcuM_WAKEUP_STATUS_PROTECTION_Return(void);
#else
#define SchM_ExitHook_EcuM_WAKEUP_STATUS_PROTECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_EcuM_WAKEUP_STATUS_PROTECTION_Return */

#if defined(SchM_ExitHook_EcuM_WAKEUP_STATUS_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_EcuM_WAKEUP_STATUS_PROTECTION_Start
#endif
#if defined(SchM_ExitHook_EcuM_WAKEUP_STATUS_PROTECTION_Start)
#undef SchM_ExitHook_EcuM_WAKEUP_STATUS_PROTECTION_Start
extern void SchM_ExitHook_EcuM_WAKEUP_STATUS_PROTECTION_Start(void);
#else
#define SchM_ExitHook_EcuM_WAKEUP_STATUS_PROTECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_EcuM_WAKEUP_STATUS_PROTECTION_Start */

#if defined(SchM_ExitHook_Fota_CRITICAL_SECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Fota_CRITICAL_SECTION_Return
#endif
#if defined(SchM_ExitHook_Fota_CRITICAL_SECTION_Return)
#undef SchM_ExitHook_Fota_CRITICAL_SECTION_Return
extern void SchM_ExitHook_Fota_CRITICAL_SECTION_Return(void);
#else
#define SchM_ExitHook_Fota_CRITICAL_SECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_Fota_CRITICAL_SECTION_Return */

#if defined(SchM_ExitHook_Fota_CRITICAL_SECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Fota_CRITICAL_SECTION_Start
#endif
#if defined(SchM_ExitHook_Fota_CRITICAL_SECTION_Start)
#undef SchM_ExitHook_Fota_CRITICAL_SECTION_Start
extern void SchM_ExitHook_Fota_CRITICAL_SECTION_Start(void);
#else
#define SchM_ExitHook_Fota_CRITICAL_SECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_Fota_CRITICAL_SECTION_Start */

#if defined(SchM_ExitHook_Gpt_GPT_EXCLUSIVE_AREA_0_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Gpt_GPT_EXCLUSIVE_AREA_0_Return
#endif
#if defined(SchM_ExitHook_Gpt_GPT_EXCLUSIVE_AREA_0_Return)
#undef SchM_ExitHook_Gpt_GPT_EXCLUSIVE_AREA_0_Return
extern void SchM_ExitHook_Gpt_GPT_EXCLUSIVE_AREA_0_Return(void);
#else
#define SchM_ExitHook_Gpt_GPT_EXCLUSIVE_AREA_0_Return() ((void)(0))
#endif /* SchM_ExitHook_Gpt_GPT_EXCLUSIVE_AREA_0_Return */

#if defined(SchM_ExitHook_Gpt_GPT_EXCLUSIVE_AREA_0_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Gpt_GPT_EXCLUSIVE_AREA_0_Start
#endif
#if defined(SchM_ExitHook_Gpt_GPT_EXCLUSIVE_AREA_0_Start)
#undef SchM_ExitHook_Gpt_GPT_EXCLUSIVE_AREA_0_Start
extern void SchM_ExitHook_Gpt_GPT_EXCLUSIVE_AREA_0_Start(void);
#else
#define SchM_ExitHook_Gpt_GPT_EXCLUSIVE_AREA_0_Start() ((void)(0))
#endif /* SchM_ExitHook_Gpt_GPT_EXCLUSIVE_AREA_0_Start */

#if defined(SchM_ExitHook_KeyM_GLOBALVAR_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_KeyM_GLOBALVAR_PROTECTION_Return
#endif
#if defined(SchM_ExitHook_KeyM_GLOBALVAR_PROTECTION_Return)
#undef SchM_ExitHook_KeyM_GLOBALVAR_PROTECTION_Return
extern void SchM_ExitHook_KeyM_GLOBALVAR_PROTECTION_Return(void);
#else
#define SchM_ExitHook_KeyM_GLOBALVAR_PROTECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_KeyM_GLOBALVAR_PROTECTION_Return */

#if defined(SchM_ExitHook_KeyM_GLOBALVAR_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_KeyM_GLOBALVAR_PROTECTION_Start
#endif
#if defined(SchM_ExitHook_KeyM_GLOBALVAR_PROTECTION_Start)
#undef SchM_ExitHook_KeyM_GLOBALVAR_PROTECTION_Start
extern void SchM_ExitHook_KeyM_GLOBALVAR_PROTECTION_Start(void);
#else
#define SchM_ExitHook_KeyM_GLOBALVAR_PROTECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_KeyM_GLOBALVAR_PROTECTION_Start */

#if defined(SchM_ExitHook_Mcu_MCU_EXCLUSIVE_AREA_0_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Mcu_MCU_EXCLUSIVE_AREA_0_Return
#endif
#if defined(SchM_ExitHook_Mcu_MCU_EXCLUSIVE_AREA_0_Return)
#undef SchM_ExitHook_Mcu_MCU_EXCLUSIVE_AREA_0_Return
extern void SchM_ExitHook_Mcu_MCU_EXCLUSIVE_AREA_0_Return(void);
#else
#define SchM_ExitHook_Mcu_MCU_EXCLUSIVE_AREA_0_Return() ((void)(0))
#endif /* SchM_ExitHook_Mcu_MCU_EXCLUSIVE_AREA_0_Return */

#if defined(SchM_ExitHook_Mcu_MCU_EXCLUSIVE_AREA_0_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Mcu_MCU_EXCLUSIVE_AREA_0_Start
#endif
#if defined(SchM_ExitHook_Mcu_MCU_EXCLUSIVE_AREA_0_Start)
#undef SchM_ExitHook_Mcu_MCU_EXCLUSIVE_AREA_0_Start
extern void SchM_ExitHook_Mcu_MCU_EXCLUSIVE_AREA_0_Start(void);
#else
#define SchM_ExitHook_Mcu_MCU_EXCLUSIVE_AREA_0_Start() ((void)(0))
#endif /* SchM_ExitHook_Mcu_MCU_EXCLUSIVE_AREA_0_Start */

#if defined(SchM_ExitHook_Mem_76_Pfls_CRITICAL_SECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Mem_76_Pfls_CRITICAL_SECTION_Return
#endif
#if defined(SchM_ExitHook_Mem_76_Pfls_CRITICAL_SECTION_Return)
#undef SchM_ExitHook_Mem_76_Pfls_CRITICAL_SECTION_Return
extern void SchM_ExitHook_Mem_76_Pfls_CRITICAL_SECTION_Return(void);
#else
#define SchM_ExitHook_Mem_76_Pfls_CRITICAL_SECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_Mem_76_Pfls_CRITICAL_SECTION_Return */

#if defined(SchM_ExitHook_Mem_76_Pfls_CRITICAL_SECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Mem_76_Pfls_CRITICAL_SECTION_Start
#endif
#if defined(SchM_ExitHook_Mem_76_Pfls_CRITICAL_SECTION_Start)
#undef SchM_ExitHook_Mem_76_Pfls_CRITICAL_SECTION_Start
extern void SchM_ExitHook_Mem_76_Pfls_CRITICAL_SECTION_Start(void);
#else
#define SchM_ExitHook_Mem_76_Pfls_CRITICAL_SECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_Mem_76_Pfls_CRITICAL_SECTION_Start */

#if defined(SchM_ExitHook_PduR_DATA_BUFFER_PROTECTION_AREA_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_PduR_DATA_BUFFER_PROTECTION_AREA_Return
#endif
#if defined(SchM_ExitHook_PduR_DATA_BUFFER_PROTECTION_AREA_Return)
#undef SchM_ExitHook_PduR_DATA_BUFFER_PROTECTION_AREA_Return
extern void SchM_ExitHook_PduR_DATA_BUFFER_PROTECTION_AREA_Return(void);
#else
#define SchM_ExitHook_PduR_DATA_BUFFER_PROTECTION_AREA_Return() ((void)(0))
#endif /* SchM_ExitHook_PduR_DATA_BUFFER_PROTECTION_AREA_Return */

#if defined(SchM_ExitHook_PduR_DATA_BUFFER_PROTECTION_AREA_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_PduR_DATA_BUFFER_PROTECTION_AREA_Start
#endif
#if defined(SchM_ExitHook_PduR_DATA_BUFFER_PROTECTION_AREA_Start)
#undef SchM_ExitHook_PduR_DATA_BUFFER_PROTECTION_AREA_Start
extern void SchM_ExitHook_PduR_DATA_BUFFER_PROTECTION_AREA_Start(void);
#else
#define SchM_ExitHook_PduR_DATA_BUFFER_PROTECTION_AREA_Start() ((void)(0))
#endif /* SchM_ExitHook_PduR_DATA_BUFFER_PROTECTION_AREA_Start */

#if defined(SchM_ExitHook_PduR_FIFO_STATUS_PROTECTION_AREA_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_PduR_FIFO_STATUS_PROTECTION_AREA_Return
#endif
#if defined(SchM_ExitHook_PduR_FIFO_STATUS_PROTECTION_AREA_Return)
#undef SchM_ExitHook_PduR_FIFO_STATUS_PROTECTION_AREA_Return
extern void SchM_ExitHook_PduR_FIFO_STATUS_PROTECTION_AREA_Return(void);
#else
#define SchM_ExitHook_PduR_FIFO_STATUS_PROTECTION_AREA_Return() ((void)(0))
#endif /* SchM_ExitHook_PduR_FIFO_STATUS_PROTECTION_AREA_Return */

#if defined(SchM_ExitHook_PduR_FIFO_STATUS_PROTECTION_AREA_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_PduR_FIFO_STATUS_PROTECTION_AREA_Start
#endif
#if defined(SchM_ExitHook_PduR_FIFO_STATUS_PROTECTION_AREA_Start)
#undef SchM_ExitHook_PduR_FIFO_STATUS_PROTECTION_AREA_Start
extern void SchM_ExitHook_PduR_FIFO_STATUS_PROTECTION_AREA_Start(void);
#else
#define SchM_ExitHook_PduR_FIFO_STATUS_PROTECTION_AREA_Start() ((void)(0))
#endif /* SchM_ExitHook_PduR_FIFO_STATUS_PROTECTION_AREA_Start */

#if defined(SchM_ExitHook_PduR_GROUP_STATUS_PROTECTION_AREA_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_PduR_GROUP_STATUS_PROTECTION_AREA_Return
#endif
#if defined(SchM_ExitHook_PduR_GROUP_STATUS_PROTECTION_AREA_Return)
#undef SchM_ExitHook_PduR_GROUP_STATUS_PROTECTION_AREA_Return
extern void SchM_ExitHook_PduR_GROUP_STATUS_PROTECTION_AREA_Return(void);
#else
#define SchM_ExitHook_PduR_GROUP_STATUS_PROTECTION_AREA_Return() ((void)(0))
#endif /* SchM_ExitHook_PduR_GROUP_STATUS_PROTECTION_AREA_Return */

#if defined(SchM_ExitHook_PduR_GROUP_STATUS_PROTECTION_AREA_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_PduR_GROUP_STATUS_PROTECTION_AREA_Start
#endif
#if defined(SchM_ExitHook_PduR_GROUP_STATUS_PROTECTION_AREA_Start)
#undef SchM_ExitHook_PduR_GROUP_STATUS_PROTECTION_AREA_Start
extern void SchM_ExitHook_PduR_GROUP_STATUS_PROTECTION_AREA_Start(void);
#else
#define SchM_ExitHook_PduR_GROUP_STATUS_PROTECTION_AREA_Start() ((void)(0))
#endif /* SchM_ExitHook_PduR_GROUP_STATUS_PROTECTION_AREA_Start */

#if defined(SchM_ExitHook_PduR_MULTICAST_PROTECTION_AREA_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_PduR_MULTICAST_PROTECTION_AREA_Return
#endif
#if defined(SchM_ExitHook_PduR_MULTICAST_PROTECTION_AREA_Return)
#undef SchM_ExitHook_PduR_MULTICAST_PROTECTION_AREA_Return
extern void SchM_ExitHook_PduR_MULTICAST_PROTECTION_AREA_Return(void);
#else
#define SchM_ExitHook_PduR_MULTICAST_PROTECTION_AREA_Return() ((void)(0))
#endif /* SchM_ExitHook_PduR_MULTICAST_PROTECTION_AREA_Return */

#if defined(SchM_ExitHook_PduR_MULTICAST_PROTECTION_AREA_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_PduR_MULTICAST_PROTECTION_AREA_Start
#endif
#if defined(SchM_ExitHook_PduR_MULTICAST_PROTECTION_AREA_Start)
#undef SchM_ExitHook_PduR_MULTICAST_PROTECTION_AREA_Start
extern void SchM_ExitHook_PduR_MULTICAST_PROTECTION_AREA_Start(void);
#else
#define SchM_ExitHook_PduR_MULTICAST_PROTECTION_AREA_Start() ((void)(0))
#endif /* SchM_ExitHook_PduR_MULTICAST_PROTECTION_AREA_Start */

#if defined(SchM_ExitHook_PduR_TP_GATEWAY_PROTECTION_AREA_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_PduR_TP_GATEWAY_PROTECTION_AREA_Return
#endif
#if defined(SchM_ExitHook_PduR_TP_GATEWAY_PROTECTION_AREA_Return)
#undef SchM_ExitHook_PduR_TP_GATEWAY_PROTECTION_AREA_Return
extern void SchM_ExitHook_PduR_TP_GATEWAY_PROTECTION_AREA_Return(void);
#else
#define SchM_ExitHook_PduR_TP_GATEWAY_PROTECTION_AREA_Return() ((void)(0))
#endif /* SchM_ExitHook_PduR_TP_GATEWAY_PROTECTION_AREA_Return */

#if defined(SchM_ExitHook_PduR_TP_GATEWAY_PROTECTION_AREA_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_PduR_TP_GATEWAY_PROTECTION_AREA_Start
#endif
#if defined(SchM_ExitHook_PduR_TP_GATEWAY_PROTECTION_AREA_Start)
#undef SchM_ExitHook_PduR_TP_GATEWAY_PROTECTION_AREA_Start
extern void SchM_ExitHook_PduR_TP_GATEWAY_PROTECTION_AREA_Start(void);
#else
#define SchM_ExitHook_PduR_TP_GATEWAY_PROTECTION_AREA_Start() ((void)(0))
#endif /* SchM_ExitHook_PduR_TP_GATEWAY_PROTECTION_AREA_Start */

#if defined(SchM_ExitHook_PduR_TP_TX_PROTECTION_AREA_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_PduR_TP_TX_PROTECTION_AREA_Return
#endif
#if defined(SchM_ExitHook_PduR_TP_TX_PROTECTION_AREA_Return)
#undef SchM_ExitHook_PduR_TP_TX_PROTECTION_AREA_Return
extern void SchM_ExitHook_PduR_TP_TX_PROTECTION_AREA_Return(void);
#else
#define SchM_ExitHook_PduR_TP_TX_PROTECTION_AREA_Return() ((void)(0))
#endif /* SchM_ExitHook_PduR_TP_TX_PROTECTION_AREA_Return */

#if defined(SchM_ExitHook_PduR_TP_TX_PROTECTION_AREA_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_PduR_TP_TX_PROTECTION_AREA_Start
#endif
#if defined(SchM_ExitHook_PduR_TP_TX_PROTECTION_AREA_Start)
#undef SchM_ExitHook_PduR_TP_TX_PROTECTION_AREA_Start
extern void SchM_ExitHook_PduR_TP_TX_PROTECTION_AREA_Start(void);
#else
#define SchM_ExitHook_PduR_TP_TX_PROTECTION_AREA_Start() ((void)(0))
#endif /* SchM_ExitHook_PduR_TP_TX_PROTECTION_AREA_Start */

#if defined(SchM_ExitHook_Port_PORT_EXCLUSIVE_AREA_0_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Port_PORT_EXCLUSIVE_AREA_0_Return
#endif
#if defined(SchM_ExitHook_Port_PORT_EXCLUSIVE_AREA_0_Return)
#undef SchM_ExitHook_Port_PORT_EXCLUSIVE_AREA_0_Return
extern void SchM_ExitHook_Port_PORT_EXCLUSIVE_AREA_0_Return(void);
#else
#define SchM_ExitHook_Port_PORT_EXCLUSIVE_AREA_0_Return() ((void)(0))
#endif /* SchM_ExitHook_Port_PORT_EXCLUSIVE_AREA_0_Return */

#if defined(SchM_ExitHook_Port_PORT_EXCLUSIVE_AREA_0_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Port_PORT_EXCLUSIVE_AREA_0_Start
#endif
#if defined(SchM_ExitHook_Port_PORT_EXCLUSIVE_AREA_0_Start)
#undef SchM_ExitHook_Port_PORT_EXCLUSIVE_AREA_0_Start
extern void SchM_ExitHook_Port_PORT_EXCLUSIVE_AREA_0_Start(void);
#else
#define SchM_ExitHook_Port_PORT_EXCLUSIVE_AREA_0_Start() ((void)(0))
#endif /* SchM_ExitHook_Port_PORT_EXCLUSIVE_AREA_0_Start */

#if defined(SchM_ExitHook_Spi_SPI_EXCLUSIVE_AREA_0_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Spi_SPI_EXCLUSIVE_AREA_0_Return
#endif
#if defined(SchM_ExitHook_Spi_SPI_EXCLUSIVE_AREA_0_Return)
#undef SchM_ExitHook_Spi_SPI_EXCLUSIVE_AREA_0_Return
extern void SchM_ExitHook_Spi_SPI_EXCLUSIVE_AREA_0_Return(void);
#else
#define SchM_ExitHook_Spi_SPI_EXCLUSIVE_AREA_0_Return() ((void)(0))
#endif /* SchM_ExitHook_Spi_SPI_EXCLUSIVE_AREA_0_Return */

#if defined(SchM_ExitHook_Spi_SPI_EXCLUSIVE_AREA_0_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Spi_SPI_EXCLUSIVE_AREA_0_Start
#endif
#if defined(SchM_ExitHook_Spi_SPI_EXCLUSIVE_AREA_0_Start)
#undef SchM_ExitHook_Spi_SPI_EXCLUSIVE_AREA_0_Start
extern void SchM_ExitHook_Spi_SPI_EXCLUSIVE_AREA_0_Start(void);
#else
#define SchM_ExitHook_Spi_SPI_EXCLUSIVE_AREA_0_Start() ((void)(0))
#endif /* SchM_ExitHook_Spi_SPI_EXCLUSIVE_AREA_0_Start */

#if defined(SchM_ExitHook_WdgM_FIRSTEXPIREDSEID_MULTICORE_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_WdgM_FIRSTEXPIREDSEID_MULTICORE_PROTECTION_Return
#endif
#if defined(SchM_ExitHook_WdgM_FIRSTEXPIREDSEID_MULTICORE_PROTECTION_Return)
#undef SchM_ExitHook_WdgM_FIRSTEXPIREDSEID_MULTICORE_PROTECTION_Return
extern void SchM_ExitHook_WdgM_FIRSTEXPIREDSEID_MULTICORE_PROTECTION_Return(void);
#else
#define SchM_ExitHook_WdgM_FIRSTEXPIREDSEID_MULTICORE_PROTECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_WdgM_FIRSTEXPIREDSEID_MULTICORE_PROTECTION_Return */

#if defined(SchM_ExitHook_WdgM_FIRSTEXPIREDSEID_MULTICORE_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_WdgM_FIRSTEXPIREDSEID_MULTICORE_PROTECTION_Start
#endif
#if defined(SchM_ExitHook_WdgM_FIRSTEXPIREDSEID_MULTICORE_PROTECTION_Start)
#undef SchM_ExitHook_WdgM_FIRSTEXPIREDSEID_MULTICORE_PROTECTION_Start
extern void SchM_ExitHook_WdgM_FIRSTEXPIREDSEID_MULTICORE_PROTECTION_Start(void);
#else
#define SchM_ExitHook_WdgM_FIRSTEXPIREDSEID_MULTICORE_PROTECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_WdgM_FIRSTEXPIREDSEID_MULTICORE_PROTECTION_Start */

#if defined(SchM_ExitHook_WdgM_GLOBALSUPVSNSTATUS_PROTECTION_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_WdgM_GLOBALSUPVSNSTATUS_PROTECTION_Return
#endif
#if defined(SchM_ExitHook_WdgM_GLOBALSUPVSNSTATUS_PROTECTION_Return)
#undef SchM_ExitHook_WdgM_GLOBALSUPVSNSTATUS_PROTECTION_Return
extern void SchM_ExitHook_WdgM_GLOBALSUPVSNSTATUS_PROTECTION_Return(void);
#else
#define SchM_ExitHook_WdgM_GLOBALSUPVSNSTATUS_PROTECTION_Return() ((void)(0))
#endif /* SchM_ExitHook_WdgM_GLOBALSUPVSNSTATUS_PROTECTION_Return */

#if defined(SchM_ExitHook_WdgM_GLOBALSUPVSNSTATUS_PROTECTION_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_WdgM_GLOBALSUPVSNSTATUS_PROTECTION_Start
#endif
#if defined(SchM_ExitHook_WdgM_GLOBALSUPVSNSTATUS_PROTECTION_Start)
#undef SchM_ExitHook_WdgM_GLOBALSUPVSNSTATUS_PROTECTION_Start
extern void SchM_ExitHook_WdgM_GLOBALSUPVSNSTATUS_PROTECTION_Start(void);
#else
#define SchM_ExitHook_WdgM_GLOBALSUPVSNSTATUS_PROTECTION_Start() ((void)(0))
#endif /* SchM_ExitHook_WdgM_GLOBALSUPVSNSTATUS_PROTECTION_Start */

#if defined(SchM_ExitHook_Wdg_66_IA_WDG_EXCLUSIVE_AREA_0_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Wdg_66_IA_WDG_EXCLUSIVE_AREA_0_Return
#endif
#if defined(SchM_ExitHook_Wdg_66_IA_WDG_EXCLUSIVE_AREA_0_Return)
#undef SchM_ExitHook_Wdg_66_IA_WDG_EXCLUSIVE_AREA_0_Return
extern void SchM_ExitHook_Wdg_66_IA_WDG_EXCLUSIVE_AREA_0_Return(void);
#else
#define SchM_ExitHook_Wdg_66_IA_WDG_EXCLUSIVE_AREA_0_Return() ((void)(0))
#endif /* SchM_ExitHook_Wdg_66_IA_WDG_EXCLUSIVE_AREA_0_Return */

#if defined(SchM_ExitHook_Wdg_66_IA_WDG_EXCLUSIVE_AREA_0_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ExitHook_Wdg_66_IA_WDG_EXCLUSIVE_AREA_0_Start
#endif
#if defined(SchM_ExitHook_Wdg_66_IA_WDG_EXCLUSIVE_AREA_0_Start)
#undef SchM_ExitHook_Wdg_66_IA_WDG_EXCLUSIVE_AREA_0_Start
extern void SchM_ExitHook_Wdg_66_IA_WDG_EXCLUSIVE_AREA_0_Start(void);
#else
#define SchM_ExitHook_Wdg_66_IA_WDG_EXCLUSIVE_AREA_0_Start() ((void)(0))
#endif /* SchM_ExitHook_Wdg_66_IA_WDG_EXCLUSIVE_AREA_0_Start */

#if defined(SchM_InitHook_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_InitHook_Return
#endif
#if defined(SchM_InitHook_Return)
#undef SchM_InitHook_Return
extern void SchM_InitHook_Return(void);
#else
#define SchM_InitHook_Return() ((void)(0))
#endif /* SchM_InitHook_Return */

#if defined(SchM_InitHook_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_InitHook_Start
#endif
#if defined(SchM_InitHook_Start)
#undef SchM_InitHook_Start
extern void SchM_InitHook_Start(void);
#else
#define SchM_InitHook_Start() ((void)(0))
#endif /* SchM_InitHook_Start */

#if defined(SchM_ModeHook_BswM_modeNotificationPort_DcmCommunicationControl_FD_CAN_1_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ModeHook_BswM_modeNotificationPort_DcmCommunicationControl_FD_CAN_1_Return
#endif
#if defined(SchM_ModeHook_BswM_modeNotificationPort_DcmCommunicationControl_FD_CAN_1_Return)
#undef SchM_ModeHook_BswM_modeNotificationPort_DcmCommunicationControl_FD_CAN_1_Return
extern void SchM_ModeHook_BswM_modeNotificationPort_DcmCommunicationControl_FD_CAN_1_Return(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode);
#else
#define SchM_ModeHook_BswM_modeNotificationPort_DcmCommunicationControl_FD_CAN_1_Return(previousMode, nextMode) ((void)(0))
#endif /* SchM_ModeHook_BswM_modeNotificationPort_DcmCommunicationControl_FD_CAN_1_Return */

#if defined(SchM_ModeHook_BswM_modeNotificationPort_DcmCommunicationControl_FD_CAN_1_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ModeHook_BswM_modeNotificationPort_DcmCommunicationControl_FD_CAN_1_Start
#endif
#if defined(SchM_ModeHook_BswM_modeNotificationPort_DcmCommunicationControl_FD_CAN_1_Start)
#undef SchM_ModeHook_BswM_modeNotificationPort_DcmCommunicationControl_FD_CAN_1_Start
extern void SchM_ModeHook_BswM_modeNotificationPort_DcmCommunicationControl_FD_CAN_1_Start(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode);
#else
#define SchM_ModeHook_BswM_modeNotificationPort_DcmCommunicationControl_FD_CAN_1_Start(previousMode, nextMode) ((void)(0))
#endif /* SchM_ModeHook_BswM_modeNotificationPort_DcmCommunicationControl_FD_CAN_1_Start */

#if defined(SchM_ModeHook_BswM_modeNotificationPort_DcmControlDTCSetting_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ModeHook_BswM_modeNotificationPort_DcmControlDTCSetting_Return
#endif
#if defined(SchM_ModeHook_BswM_modeNotificationPort_DcmControlDTCSetting_Return)
#undef SchM_ModeHook_BswM_modeNotificationPort_DcmControlDTCSetting_Return
extern void SchM_ModeHook_BswM_modeNotificationPort_DcmControlDTCSetting_Return(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode);
#else
#define SchM_ModeHook_BswM_modeNotificationPort_DcmControlDTCSetting_Return(previousMode, nextMode) ((void)(0))
#endif /* SchM_ModeHook_BswM_modeNotificationPort_DcmControlDTCSetting_Return */

#if defined(SchM_ModeHook_BswM_modeNotificationPort_DcmControlDTCSetting_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ModeHook_BswM_modeNotificationPort_DcmControlDTCSetting_Start
#endif
#if defined(SchM_ModeHook_BswM_modeNotificationPort_DcmControlDTCSetting_Start)
#undef SchM_ModeHook_BswM_modeNotificationPort_DcmControlDTCSetting_Start
extern void SchM_ModeHook_BswM_modeNotificationPort_DcmControlDTCSetting_Start(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode);
#else
#define SchM_ModeHook_BswM_modeNotificationPort_DcmControlDTCSetting_Start(previousMode, nextMode) ((void)(0))
#endif /* SchM_ModeHook_BswM_modeNotificationPort_DcmControlDTCSetting_Start */

#if defined(SchM_ModeHook_BswM_modeNotificationPort_DcmDiagnosticSessionControl_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ModeHook_BswM_modeNotificationPort_DcmDiagnosticSessionControl_Return
#endif
#if defined(SchM_ModeHook_BswM_modeNotificationPort_DcmDiagnosticSessionControl_Return)
#undef SchM_ModeHook_BswM_modeNotificationPort_DcmDiagnosticSessionControl_Return
extern void SchM_ModeHook_BswM_modeNotificationPort_DcmDiagnosticSessionControl_Return(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode);
#else
#define SchM_ModeHook_BswM_modeNotificationPort_DcmDiagnosticSessionControl_Return(previousMode, nextMode) ((void)(0))
#endif /* SchM_ModeHook_BswM_modeNotificationPort_DcmDiagnosticSessionControl_Return */

#if defined(SchM_ModeHook_BswM_modeNotificationPort_DcmDiagnosticSessionControl_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ModeHook_BswM_modeNotificationPort_DcmDiagnosticSessionControl_Start
#endif
#if defined(SchM_ModeHook_BswM_modeNotificationPort_DcmDiagnosticSessionControl_Start)
#undef SchM_ModeHook_BswM_modeNotificationPort_DcmDiagnosticSessionControl_Start
extern void SchM_ModeHook_BswM_modeNotificationPort_DcmDiagnosticSessionControl_Start(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode);
#else
#define SchM_ModeHook_BswM_modeNotificationPort_DcmDiagnosticSessionControl_Start(previousMode, nextMode) ((void)(0))
#endif /* SchM_ModeHook_BswM_modeNotificationPort_DcmDiagnosticSessionControl_Start */

#if defined(SchM_ModeHook_BswM_modeNotificationPort_DcmEcuReset_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ModeHook_BswM_modeNotificationPort_DcmEcuReset_Return
#endif
#if defined(SchM_ModeHook_BswM_modeNotificationPort_DcmEcuReset_Return)
#undef SchM_ModeHook_BswM_modeNotificationPort_DcmEcuReset_Return
extern void SchM_ModeHook_BswM_modeNotificationPort_DcmEcuReset_Return(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode);
#else
#define SchM_ModeHook_BswM_modeNotificationPort_DcmEcuReset_Return(previousMode, nextMode) ((void)(0))
#endif /* SchM_ModeHook_BswM_modeNotificationPort_DcmEcuReset_Return */

#if defined(SchM_ModeHook_BswM_modeNotificationPort_DcmEcuReset_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ModeHook_BswM_modeNotificationPort_DcmEcuReset_Start
#endif
#if defined(SchM_ModeHook_BswM_modeNotificationPort_DcmEcuReset_Start)
#undef SchM_ModeHook_BswM_modeNotificationPort_DcmEcuReset_Start
extern void SchM_ModeHook_BswM_modeNotificationPort_DcmEcuReset_Start(P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) nextMode);
#else
#define SchM_ModeHook_BswM_modeNotificationPort_DcmEcuReset_Start(previousMode, nextMode) ((void)(0))
#endif /* SchM_ModeHook_BswM_modeNotificationPort_DcmEcuReset_Start */

#if defined(SchM_ModeHook_Csm_modeNotificationPort_CsmEcuShutdown_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ModeHook_Csm_modeNotificationPort_CsmEcuShutdown_Return
#endif
#if defined(SchM_ModeHook_Csm_modeNotificationPort_CsmEcuShutdown_Return)
#undef SchM_ModeHook_Csm_modeNotificationPort_CsmEcuShutdown_Return
extern void SchM_ModeHook_Csm_modeNotificationPort_CsmEcuShutdown_Return(P2VAR(EcuM_StateType, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(EcuM_StateType, AUTOMATIC, RTE_APPL_DATA) nextMode);
#else
#define SchM_ModeHook_Csm_modeNotificationPort_CsmEcuShutdown_Return(previousMode, nextMode) ((void)(0))
#endif /* SchM_ModeHook_Csm_modeNotificationPort_CsmEcuShutdown_Return */

#if defined(SchM_ModeHook_Csm_modeNotificationPort_CsmEcuShutdown_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ModeHook_Csm_modeNotificationPort_CsmEcuShutdown_Start
#endif
#if defined(SchM_ModeHook_Csm_modeNotificationPort_CsmEcuShutdown_Start)
#undef SchM_ModeHook_Csm_modeNotificationPort_CsmEcuShutdown_Start
extern void SchM_ModeHook_Csm_modeNotificationPort_CsmEcuShutdown_Start(P2VAR(EcuM_StateType, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(EcuM_StateType, AUTOMATIC, RTE_APPL_DATA) nextMode);
#else
#define SchM_ModeHook_Csm_modeNotificationPort_CsmEcuShutdown_Start(previousMode, nextMode) ((void)(0))
#endif /* SchM_ModeHook_Csm_modeNotificationPort_CsmEcuShutdown_Start */

#if defined(SchM_ModeHook_Dcm_DcmApplicationUpdated_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ModeHook_Dcm_DcmApplicationUpdated_Return
#endif
#if defined(SchM_ModeHook_Dcm_DcmApplicationUpdated_Return)
#undef SchM_ModeHook_Dcm_DcmApplicationUpdated_Return
extern void SchM_ModeHook_Dcm_DcmApplicationUpdated_Return(void);
#else
#define SchM_ModeHook_Dcm_DcmApplicationUpdated_Return() ((void)(0))
#endif /* SchM_ModeHook_Dcm_DcmApplicationUpdated_Return */

#if defined(SchM_ModeHook_Dcm_DcmApplicationUpdated_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ModeHook_Dcm_DcmApplicationUpdated_Start
#endif
#if defined(SchM_ModeHook_Dcm_DcmApplicationUpdated_Start)
#undef SchM_ModeHook_Dcm_DcmApplicationUpdated_Start
extern void SchM_ModeHook_Dcm_DcmApplicationUpdated_Start(void);
#else
#define SchM_ModeHook_Dcm_DcmApplicationUpdated_Start() ((void)(0))
#endif /* SchM_ModeHook_Dcm_DcmApplicationUpdated_Start */

#if defined(SchM_ModeHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ModeHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Return
#endif
#if defined(SchM_ModeHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Return)
#undef SchM_ModeHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Return
extern void SchM_ModeHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Return(void);
#else
#define SchM_ModeHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Return() ((void)(0))
#endif /* SchM_ModeHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Return */

#if defined(SchM_ModeHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ModeHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Start
#endif
#if defined(SchM_ModeHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Start)
#undef SchM_ModeHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Start
extern void SchM_ModeHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Start(void);
#else
#define SchM_ModeHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Start() ((void)(0))
#endif /* SchM_ModeHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Start */

#if defined(SchM_ModeHook_Dcm_DcmControlDTCSetting_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ModeHook_Dcm_DcmControlDTCSetting_Return
#endif
#if defined(SchM_ModeHook_Dcm_DcmControlDTCSetting_Return)
#undef SchM_ModeHook_Dcm_DcmControlDTCSetting_Return
extern void SchM_ModeHook_Dcm_DcmControlDTCSetting_Return(void);
#else
#define SchM_ModeHook_Dcm_DcmControlDTCSetting_Return() ((void)(0))
#endif /* SchM_ModeHook_Dcm_DcmControlDTCSetting_Return */

#if defined(SchM_ModeHook_Dcm_DcmControlDTCSetting_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ModeHook_Dcm_DcmControlDTCSetting_Start
#endif
#if defined(SchM_ModeHook_Dcm_DcmControlDTCSetting_Start)
#undef SchM_ModeHook_Dcm_DcmControlDTCSetting_Start
extern void SchM_ModeHook_Dcm_DcmControlDTCSetting_Start(void);
#else
#define SchM_ModeHook_Dcm_DcmControlDTCSetting_Start() ((void)(0))
#endif /* SchM_ModeHook_Dcm_DcmControlDTCSetting_Start */

#if defined(SchM_ModeHook_Dcm_DcmDiagnosticSessionControl_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ModeHook_Dcm_DcmDiagnosticSessionControl_Return
#endif
#if defined(SchM_ModeHook_Dcm_DcmDiagnosticSessionControl_Return)
#undef SchM_ModeHook_Dcm_DcmDiagnosticSessionControl_Return
extern void SchM_ModeHook_Dcm_DcmDiagnosticSessionControl_Return(void);
#else
#define SchM_ModeHook_Dcm_DcmDiagnosticSessionControl_Return() ((void)(0))
#endif /* SchM_ModeHook_Dcm_DcmDiagnosticSessionControl_Return */

#if defined(SchM_ModeHook_Dcm_DcmDiagnosticSessionControl_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ModeHook_Dcm_DcmDiagnosticSessionControl_Start
#endif
#if defined(SchM_ModeHook_Dcm_DcmDiagnosticSessionControl_Start)
#undef SchM_ModeHook_Dcm_DcmDiagnosticSessionControl_Start
extern void SchM_ModeHook_Dcm_DcmDiagnosticSessionControl_Start(void);
#else
#define SchM_ModeHook_Dcm_DcmDiagnosticSessionControl_Start() ((void)(0))
#endif /* SchM_ModeHook_Dcm_DcmDiagnosticSessionControl_Start */

#if defined(SchM_ModeHook_Dcm_DcmEcuReset_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ModeHook_Dcm_DcmEcuReset_Return
#endif
#if defined(SchM_ModeHook_Dcm_DcmEcuReset_Return)
#undef SchM_ModeHook_Dcm_DcmEcuReset_Return
extern void SchM_ModeHook_Dcm_DcmEcuReset_Return(void);
#else
#define SchM_ModeHook_Dcm_DcmEcuReset_Return() ((void)(0))
#endif /* SchM_ModeHook_Dcm_DcmEcuReset_Return */

#if defined(SchM_ModeHook_Dcm_DcmEcuReset_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ModeHook_Dcm_DcmEcuReset_Start
#endif
#if defined(SchM_ModeHook_Dcm_DcmEcuReset_Start)
#undef SchM_ModeHook_Dcm_DcmEcuReset_Start
extern void SchM_ModeHook_Dcm_DcmEcuReset_Start(void);
#else
#define SchM_ModeHook_Dcm_DcmEcuReset_Start() ((void)(0))
#endif /* SchM_ModeHook_Dcm_DcmEcuReset_Start */

#if defined(SchM_ModeHook_Dcm_DcmSecurityAccess_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ModeHook_Dcm_DcmSecurityAccess_Return
#endif
#if defined(SchM_ModeHook_Dcm_DcmSecurityAccess_Return)
#undef SchM_ModeHook_Dcm_DcmSecurityAccess_Return
extern void SchM_ModeHook_Dcm_DcmSecurityAccess_Return(void);
#else
#define SchM_ModeHook_Dcm_DcmSecurityAccess_Return() ((void)(0))
#endif /* SchM_ModeHook_Dcm_DcmSecurityAccess_Return */

#if defined(SchM_ModeHook_Dcm_DcmSecurityAccess_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ModeHook_Dcm_DcmSecurityAccess_Start
#endif
#if defined(SchM_ModeHook_Dcm_DcmSecurityAccess_Start)
#undef SchM_ModeHook_Dcm_DcmSecurityAccess_Start
extern void SchM_ModeHook_Dcm_DcmSecurityAccess_Start(void);
#else
#define SchM_ModeHook_Dcm_DcmSecurityAccess_Start() ((void)(0))
#endif /* SchM_ModeHook_Dcm_DcmSecurityAccess_Start */

#if defined(SchM_ModeHook_KeyM_modeNotificationPort_KeyMEcuShutdown_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ModeHook_KeyM_modeNotificationPort_KeyMEcuShutdown_Return
#endif
#if defined(SchM_ModeHook_KeyM_modeNotificationPort_KeyMEcuShutdown_Return)
#undef SchM_ModeHook_KeyM_modeNotificationPort_KeyMEcuShutdown_Return
extern void SchM_ModeHook_KeyM_modeNotificationPort_KeyMEcuShutdown_Return(P2VAR(EcuM_StateType, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(EcuM_StateType, AUTOMATIC, RTE_APPL_DATA) nextMode);
#else
#define SchM_ModeHook_KeyM_modeNotificationPort_KeyMEcuShutdown_Return(previousMode, nextMode) ((void)(0))
#endif /* SchM_ModeHook_KeyM_modeNotificationPort_KeyMEcuShutdown_Return */

#if defined(SchM_ModeHook_KeyM_modeNotificationPort_KeyMEcuShutdown_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ModeHook_KeyM_modeNotificationPort_KeyMEcuShutdown_Start
#endif
#if defined(SchM_ModeHook_KeyM_modeNotificationPort_KeyMEcuShutdown_Start)
#undef SchM_ModeHook_KeyM_modeNotificationPort_KeyMEcuShutdown_Start
extern void SchM_ModeHook_KeyM_modeNotificationPort_KeyMEcuShutdown_Start(P2VAR(EcuM_StateType, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(EcuM_StateType, AUTOMATIC, RTE_APPL_DATA) nextMode);
#else
#define SchM_ModeHook_KeyM_modeNotificationPort_KeyMEcuShutdown_Start(previousMode, nextMode) ((void)(0))
#endif /* SchM_ModeHook_KeyM_modeNotificationPort_KeyMEcuShutdown_Start */

#if defined(SchM_ModeHook_WdgM_modeNotificationPort_EcuMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ModeHook_WdgM_modeNotificationPort_EcuMode_Return
#endif
#if defined(SchM_ModeHook_WdgM_modeNotificationPort_EcuMode_Return)
#undef SchM_ModeHook_WdgM_modeNotificationPort_EcuMode_Return
extern void SchM_ModeHook_WdgM_modeNotificationPort_EcuMode_Return(P2VAR(EcuM_StateType, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(EcuM_StateType, AUTOMATIC, RTE_APPL_DATA) nextMode);
#else
#define SchM_ModeHook_WdgM_modeNotificationPort_EcuMode_Return(previousMode, nextMode) ((void)(0))
#endif /* SchM_ModeHook_WdgM_modeNotificationPort_EcuMode_Return */

#if defined(SchM_ModeHook_WdgM_modeNotificationPort_EcuMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_ModeHook_WdgM_modeNotificationPort_EcuMode_Start
#endif
#if defined(SchM_ModeHook_WdgM_modeNotificationPort_EcuMode_Start)
#undef SchM_ModeHook_WdgM_modeNotificationPort_EcuMode_Start
extern void SchM_ModeHook_WdgM_modeNotificationPort_EcuMode_Start(P2VAR(EcuM_StateType, AUTOMATIC, RTE_APPL_DATA) previousMode, P2VAR(EcuM_StateType, AUTOMATIC, RTE_APPL_DATA) nextMode);
#else
#define SchM_ModeHook_WdgM_modeNotificationPort_EcuMode_Start(previousMode, nextMode) ((void)(0))
#endif /* SchM_ModeHook_WdgM_modeNotificationPort_EcuMode_Start */

#if defined(SchM_Schedulable_BswM_ActionList_SchMSwitch_CurrentMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_BswM_ActionList_SchMSwitch_CurrentMode_Return
#endif
#if defined(SchM_Schedulable_BswM_ActionList_SchMSwitch_CurrentMode_Return)
#undef SchM_Schedulable_BswM_ActionList_SchMSwitch_CurrentMode_Return
extern void SchM_Schedulable_BswM_ActionList_SchMSwitch_CurrentMode_Return(void);
#else
#define SchM_Schedulable_BswM_ActionList_SchMSwitch_CurrentMode_Return() ((void)(0))
#endif /* SchM_Schedulable_BswM_ActionList_SchMSwitch_CurrentMode_Return */

#if defined(SchM_Schedulable_BswM_ActionList_SchMSwitch_CurrentMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_BswM_ActionList_SchMSwitch_CurrentMode_Start
#endif
#if defined(SchM_Schedulable_BswM_ActionList_SchMSwitch_CurrentMode_Start)
#undef SchM_Schedulable_BswM_ActionList_SchMSwitch_CurrentMode_Start
extern void SchM_Schedulable_BswM_ActionList_SchMSwitch_CurrentMode_Start(void);
#else
#define SchM_Schedulable_BswM_ActionList_SchMSwitch_CurrentMode_Start() ((void)(0))
#endif /* SchM_Schedulable_BswM_ActionList_SchMSwitch_CurrentMode_Start */

#if defined(SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Return
#endif
#if defined(SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Return)
#undef SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Return
extern void SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Return(void);
#else
#define SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Return() ((void)(0))
#endif /* SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Return */

#if defined(SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Start
#endif
#if defined(SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Start)
#undef SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Start
extern void SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Start(void);
#else
#define SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Start() ((void)(0))
#endif /* SchM_Schedulable_BswM_Immediate_DcmCommunicationControl_FD_CAN_1_Start */

#if defined(SchM_Schedulable_BswM_Immediate_DcmControlDTCSetting_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_BswM_Immediate_DcmControlDTCSetting_Return
#endif
#if defined(SchM_Schedulable_BswM_Immediate_DcmControlDTCSetting_Return)
#undef SchM_Schedulable_BswM_Immediate_DcmControlDTCSetting_Return
extern void SchM_Schedulable_BswM_Immediate_DcmControlDTCSetting_Return(void);
#else
#define SchM_Schedulable_BswM_Immediate_DcmControlDTCSetting_Return() ((void)(0))
#endif /* SchM_Schedulable_BswM_Immediate_DcmControlDTCSetting_Return */

#if defined(SchM_Schedulable_BswM_Immediate_DcmControlDTCSetting_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_BswM_Immediate_DcmControlDTCSetting_Start
#endif
#if defined(SchM_Schedulable_BswM_Immediate_DcmControlDTCSetting_Start)
#undef SchM_Schedulable_BswM_Immediate_DcmControlDTCSetting_Start
extern void SchM_Schedulable_BswM_Immediate_DcmControlDTCSetting_Start(void);
#else
#define SchM_Schedulable_BswM_Immediate_DcmControlDTCSetting_Start() ((void)(0))
#endif /* SchM_Schedulable_BswM_Immediate_DcmControlDTCSetting_Start */

#if defined(SchM_Schedulable_BswM_Immediate_DcmDiagnosticSessionControl_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_BswM_Immediate_DcmDiagnosticSessionControl_Return
#endif
#if defined(SchM_Schedulable_BswM_Immediate_DcmDiagnosticSessionControl_Return)
#undef SchM_Schedulable_BswM_Immediate_DcmDiagnosticSessionControl_Return
extern void SchM_Schedulable_BswM_Immediate_DcmDiagnosticSessionControl_Return(void);
#else
#define SchM_Schedulable_BswM_Immediate_DcmDiagnosticSessionControl_Return() ((void)(0))
#endif /* SchM_Schedulable_BswM_Immediate_DcmDiagnosticSessionControl_Return */

#if defined(SchM_Schedulable_BswM_Immediate_DcmDiagnosticSessionControl_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_BswM_Immediate_DcmDiagnosticSessionControl_Start
#endif
#if defined(SchM_Schedulable_BswM_Immediate_DcmDiagnosticSessionControl_Start)
#undef SchM_Schedulable_BswM_Immediate_DcmDiagnosticSessionControl_Start
extern void SchM_Schedulable_BswM_Immediate_DcmDiagnosticSessionControl_Start(void);
#else
#define SchM_Schedulable_BswM_Immediate_DcmDiagnosticSessionControl_Start() ((void)(0))
#endif /* SchM_Schedulable_BswM_Immediate_DcmDiagnosticSessionControl_Start */

#if defined(SchM_Schedulable_BswM_Immediate_DcmEcuReset_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_BswM_Immediate_DcmEcuReset_Return
#endif
#if defined(SchM_Schedulable_BswM_Immediate_DcmEcuReset_Return)
#undef SchM_Schedulable_BswM_Immediate_DcmEcuReset_Return
extern void SchM_Schedulable_BswM_Immediate_DcmEcuReset_Return(void);
#else
#define SchM_Schedulable_BswM_Immediate_DcmEcuReset_Return() ((void)(0))
#endif /* SchM_Schedulable_BswM_Immediate_DcmEcuReset_Return */

#if defined(SchM_Schedulable_BswM_Immediate_DcmEcuReset_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_BswM_Immediate_DcmEcuReset_Start
#endif
#if defined(SchM_Schedulable_BswM_Immediate_DcmEcuReset_Start)
#undef SchM_Schedulable_BswM_Immediate_DcmEcuReset_Start
extern void SchM_Schedulable_BswM_Immediate_DcmEcuReset_Start(void);
#else
#define SchM_Schedulable_BswM_Immediate_DcmEcuReset_Start() ((void)(0))
#endif /* SchM_Schedulable_BswM_Immediate_DcmEcuReset_Start */

#if defined(SchM_Schedulable_BswM_MainFunction_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_BswM_MainFunction_Return
#endif
#if defined(SchM_Schedulable_BswM_MainFunction_Return)
#undef SchM_Schedulable_BswM_MainFunction_Return
extern void SchM_Schedulable_BswM_MainFunction_Return(void);
#else
#define SchM_Schedulable_BswM_MainFunction_Return() ((void)(0))
#endif /* SchM_Schedulable_BswM_MainFunction_Return */

#if defined(SchM_Schedulable_BswM_MainFunction_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_BswM_MainFunction_Start
#endif
#if defined(SchM_Schedulable_BswM_MainFunction_Start)
#undef SchM_Schedulable_BswM_MainFunction_Start
extern void SchM_Schedulable_BswM_MainFunction_Start(void);
#else
#define SchM_Schedulable_BswM_MainFunction_Start() ((void)(0))
#endif /* SchM_Schedulable_BswM_MainFunction_Start */

#if defined(SchM_Schedulable_CanIf_ControllerBusOff_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_ControllerBusOff_Return
#endif
#if defined(SchM_Schedulable_CanIf_ControllerBusOff_Return)
#undef SchM_Schedulable_CanIf_ControllerBusOff_Return
extern void SchM_Schedulable_CanIf_ControllerBusOff_Return(void);
#else
#define SchM_Schedulable_CanIf_ControllerBusOff_Return() ((void)(0))
#endif /* SchM_Schedulable_CanIf_ControllerBusOff_Return */

#if defined(SchM_Schedulable_CanIf_ControllerBusOff_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_ControllerBusOff_Start
#endif
#if defined(SchM_Schedulable_CanIf_ControllerBusOff_Start)
#undef SchM_Schedulable_CanIf_ControllerBusOff_Start
extern void SchM_Schedulable_CanIf_ControllerBusOff_Start(void);
#else
#define SchM_Schedulable_CanIf_ControllerBusOff_Start() ((void)(0))
#endif /* SchM_Schedulable_CanIf_ControllerBusOff_Start */

#if defined(SchM_Schedulable_CanIf_ControllerModeIndication_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_ControllerModeIndication_Return
#endif
#if defined(SchM_Schedulable_CanIf_ControllerModeIndication_Return)
#undef SchM_Schedulable_CanIf_ControllerModeIndication_Return
extern void SchM_Schedulable_CanIf_ControllerModeIndication_Return(void);
#else
#define SchM_Schedulable_CanIf_ControllerModeIndication_Return() ((void)(0))
#endif /* SchM_Schedulable_CanIf_ControllerModeIndication_Return */

#if defined(SchM_Schedulable_CanIf_ControllerModeIndication_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_ControllerModeIndication_Start
#endif
#if defined(SchM_Schedulable_CanIf_ControllerModeIndication_Start)
#undef SchM_Schedulable_CanIf_ControllerModeIndication_Start
extern void SchM_Schedulable_CanIf_ControllerModeIndication_Start(void);
#else
#define SchM_Schedulable_CanIf_ControllerModeIndication_Start() ((void)(0))
#endif /* SchM_Schedulable_CanIf_ControllerModeIndication_Start */

#if defined(SchM_Schedulable_CanIf_DeInit_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_DeInit_Return
#endif
#if defined(SchM_Schedulable_CanIf_DeInit_Return)
#undef SchM_Schedulable_CanIf_DeInit_Return
extern void SchM_Schedulable_CanIf_DeInit_Return(void);
#else
#define SchM_Schedulable_CanIf_DeInit_Return() ((void)(0))
#endif /* SchM_Schedulable_CanIf_DeInit_Return */

#if defined(SchM_Schedulable_CanIf_DeInit_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_DeInit_Start
#endif
#if defined(SchM_Schedulable_CanIf_DeInit_Start)
#undef SchM_Schedulable_CanIf_DeInit_Start
extern void SchM_Schedulable_CanIf_DeInit_Start(void);
#else
#define SchM_Schedulable_CanIf_DeInit_Start() ((void)(0))
#endif /* SchM_Schedulable_CanIf_DeInit_Start */

#if defined(SchM_Schedulable_CanIf_GetControllerErrorState_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_GetControllerErrorState_Return
#endif
#if defined(SchM_Schedulable_CanIf_GetControllerErrorState_Return)
#undef SchM_Schedulable_CanIf_GetControllerErrorState_Return
extern void SchM_Schedulable_CanIf_GetControllerErrorState_Return(void);
#else
#define SchM_Schedulable_CanIf_GetControllerErrorState_Return() ((void)(0))
#endif /* SchM_Schedulable_CanIf_GetControllerErrorState_Return */

#if defined(SchM_Schedulable_CanIf_GetControllerErrorState_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_GetControllerErrorState_Start
#endif
#if defined(SchM_Schedulable_CanIf_GetControllerErrorState_Start)
#undef SchM_Schedulable_CanIf_GetControllerErrorState_Start
extern void SchM_Schedulable_CanIf_GetControllerErrorState_Start(void);
#else
#define SchM_Schedulable_CanIf_GetControllerErrorState_Start() ((void)(0))
#endif /* SchM_Schedulable_CanIf_GetControllerErrorState_Start */

#if defined(SchM_Schedulable_CanIf_GetControllerMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_GetControllerMode_Return
#endif
#if defined(SchM_Schedulable_CanIf_GetControllerMode_Return)
#undef SchM_Schedulable_CanIf_GetControllerMode_Return
extern void SchM_Schedulable_CanIf_GetControllerMode_Return(void);
#else
#define SchM_Schedulable_CanIf_GetControllerMode_Return() ((void)(0))
#endif /* SchM_Schedulable_CanIf_GetControllerMode_Return */

#if defined(SchM_Schedulable_CanIf_GetControllerMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_GetControllerMode_Start
#endif
#if defined(SchM_Schedulable_CanIf_GetControllerMode_Start)
#undef SchM_Schedulable_CanIf_GetControllerMode_Start
extern void SchM_Schedulable_CanIf_GetControllerMode_Start(void);
#else
#define SchM_Schedulable_CanIf_GetControllerMode_Start() ((void)(0))
#endif /* SchM_Schedulable_CanIf_GetControllerMode_Start */

#if defined(SchM_Schedulable_CanIf_GetControllerRxErrorCounter_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_GetControllerRxErrorCounter_Return
#endif
#if defined(SchM_Schedulable_CanIf_GetControllerRxErrorCounter_Return)
#undef SchM_Schedulable_CanIf_GetControllerRxErrorCounter_Return
extern void SchM_Schedulable_CanIf_GetControllerRxErrorCounter_Return(void);
#else
#define SchM_Schedulable_CanIf_GetControllerRxErrorCounter_Return() ((void)(0))
#endif /* SchM_Schedulable_CanIf_GetControllerRxErrorCounter_Return */

#if defined(SchM_Schedulable_CanIf_GetControllerRxErrorCounter_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_GetControllerRxErrorCounter_Start
#endif
#if defined(SchM_Schedulable_CanIf_GetControllerRxErrorCounter_Start)
#undef SchM_Schedulable_CanIf_GetControllerRxErrorCounter_Start
extern void SchM_Schedulable_CanIf_GetControllerRxErrorCounter_Start(void);
#else
#define SchM_Schedulable_CanIf_GetControllerRxErrorCounter_Start() ((void)(0))
#endif /* SchM_Schedulable_CanIf_GetControllerRxErrorCounter_Start */

#if defined(SchM_Schedulable_CanIf_GetControllerTxErrorCounter_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_GetControllerTxErrorCounter_Return
#endif
#if defined(SchM_Schedulable_CanIf_GetControllerTxErrorCounter_Return)
#undef SchM_Schedulable_CanIf_GetControllerTxErrorCounter_Return
extern void SchM_Schedulable_CanIf_GetControllerTxErrorCounter_Return(void);
#else
#define SchM_Schedulable_CanIf_GetControllerTxErrorCounter_Return() ((void)(0))
#endif /* SchM_Schedulable_CanIf_GetControllerTxErrorCounter_Return */

#if defined(SchM_Schedulable_CanIf_GetControllerTxErrorCounter_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_GetControllerTxErrorCounter_Start
#endif
#if defined(SchM_Schedulable_CanIf_GetControllerTxErrorCounter_Start)
#undef SchM_Schedulable_CanIf_GetControllerTxErrorCounter_Start
extern void SchM_Schedulable_CanIf_GetControllerTxErrorCounter_Start(void);
#else
#define SchM_Schedulable_CanIf_GetControllerTxErrorCounter_Start() ((void)(0))
#endif /* SchM_Schedulable_CanIf_GetControllerTxErrorCounter_Start */

#if defined(SchM_Schedulable_CanIf_GetPduMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_GetPduMode_Return
#endif
#if defined(SchM_Schedulable_CanIf_GetPduMode_Return)
#undef SchM_Schedulable_CanIf_GetPduMode_Return
extern void SchM_Schedulable_CanIf_GetPduMode_Return(void);
#else
#define SchM_Schedulable_CanIf_GetPduMode_Return() ((void)(0))
#endif /* SchM_Schedulable_CanIf_GetPduMode_Return */

#if defined(SchM_Schedulable_CanIf_GetPduMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_GetPduMode_Start
#endif
#if defined(SchM_Schedulable_CanIf_GetPduMode_Start)
#undef SchM_Schedulable_CanIf_GetPduMode_Start
extern void SchM_Schedulable_CanIf_GetPduMode_Start(void);
#else
#define SchM_Schedulable_CanIf_GetPduMode_Start() ((void)(0))
#endif /* SchM_Schedulable_CanIf_GetPduMode_Start */

#if defined(SchM_Schedulable_CanIf_GetTrcvMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_GetTrcvMode_Return
#endif
#if defined(SchM_Schedulable_CanIf_GetTrcvMode_Return)
#undef SchM_Schedulable_CanIf_GetTrcvMode_Return
extern void SchM_Schedulable_CanIf_GetTrcvMode_Return(void);
#else
#define SchM_Schedulable_CanIf_GetTrcvMode_Return() ((void)(0))
#endif /* SchM_Schedulable_CanIf_GetTrcvMode_Return */

#if defined(SchM_Schedulable_CanIf_GetTrcvMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_GetTrcvMode_Start
#endif
#if defined(SchM_Schedulable_CanIf_GetTrcvMode_Start)
#undef SchM_Schedulable_CanIf_GetTrcvMode_Start
extern void SchM_Schedulable_CanIf_GetTrcvMode_Start(void);
#else
#define SchM_Schedulable_CanIf_GetTrcvMode_Start() ((void)(0))
#endif /* SchM_Schedulable_CanIf_GetTrcvMode_Start */

#if defined(SchM_Schedulable_CanIf_GetTxConfirmationState_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_GetTxConfirmationState_Return
#endif
#if defined(SchM_Schedulable_CanIf_GetTxConfirmationState_Return)
#undef SchM_Schedulable_CanIf_GetTxConfirmationState_Return
extern void SchM_Schedulable_CanIf_GetTxConfirmationState_Return(void);
#else
#define SchM_Schedulable_CanIf_GetTxConfirmationState_Return() ((void)(0))
#endif /* SchM_Schedulable_CanIf_GetTxConfirmationState_Return */

#if defined(SchM_Schedulable_CanIf_GetTxConfirmationState_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_GetTxConfirmationState_Start
#endif
#if defined(SchM_Schedulable_CanIf_GetTxConfirmationState_Start)
#undef SchM_Schedulable_CanIf_GetTxConfirmationState_Start
extern void SchM_Schedulable_CanIf_GetTxConfirmationState_Start(void);
#else
#define SchM_Schedulable_CanIf_GetTxConfirmationState_Start() ((void)(0))
#endif /* SchM_Schedulable_CanIf_GetTxConfirmationState_Start */

#if defined(SchM_Schedulable_CanIf_GetVersionInfo_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_GetVersionInfo_Return
#endif
#if defined(SchM_Schedulable_CanIf_GetVersionInfo_Return)
#undef SchM_Schedulable_CanIf_GetVersionInfo_Return
extern void SchM_Schedulable_CanIf_GetVersionInfo_Return(void);
#else
#define SchM_Schedulable_CanIf_GetVersionInfo_Return() ((void)(0))
#endif /* SchM_Schedulable_CanIf_GetVersionInfo_Return */

#if defined(SchM_Schedulable_CanIf_GetVersionInfo_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_GetVersionInfo_Start
#endif
#if defined(SchM_Schedulable_CanIf_GetVersionInfo_Start)
#undef SchM_Schedulable_CanIf_GetVersionInfo_Start
extern void SchM_Schedulable_CanIf_GetVersionInfo_Start(void);
#else
#define SchM_Schedulable_CanIf_GetVersionInfo_Start() ((void)(0))
#endif /* SchM_Schedulable_CanIf_GetVersionInfo_Start */

#if defined(SchM_Schedulable_CanIf_Init_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_Init_Return
#endif
#if defined(SchM_Schedulable_CanIf_Init_Return)
#undef SchM_Schedulable_CanIf_Init_Return
extern void SchM_Schedulable_CanIf_Init_Return(void);
#else
#define SchM_Schedulable_CanIf_Init_Return() ((void)(0))
#endif /* SchM_Schedulable_CanIf_Init_Return */

#if defined(SchM_Schedulable_CanIf_Init_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_Init_Start
#endif
#if defined(SchM_Schedulable_CanIf_Init_Start)
#undef SchM_Schedulable_CanIf_Init_Start
extern void SchM_Schedulable_CanIf_Init_Start(void);
#else
#define SchM_Schedulable_CanIf_Init_Start() ((void)(0))
#endif /* SchM_Schedulable_CanIf_Init_Start */

#if defined(SchM_Schedulable_CanIf_RxIndication_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_RxIndication_Return
#endif
#if defined(SchM_Schedulable_CanIf_RxIndication_Return)
#undef SchM_Schedulable_CanIf_RxIndication_Return
extern void SchM_Schedulable_CanIf_RxIndication_Return(void);
#else
#define SchM_Schedulable_CanIf_RxIndication_Return() ((void)(0))
#endif /* SchM_Schedulable_CanIf_RxIndication_Return */

#if defined(SchM_Schedulable_CanIf_RxIndication_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_RxIndication_Start
#endif
#if defined(SchM_Schedulable_CanIf_RxIndication_Start)
#undef SchM_Schedulable_CanIf_RxIndication_Start
extern void SchM_Schedulable_CanIf_RxIndication_Start(void);
#else
#define SchM_Schedulable_CanIf_RxIndication_Start() ((void)(0))
#endif /* SchM_Schedulable_CanIf_RxIndication_Start */

#if defined(SchM_Schedulable_CanIf_SetControllerMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_SetControllerMode_Return
#endif
#if defined(SchM_Schedulable_CanIf_SetControllerMode_Return)
#undef SchM_Schedulable_CanIf_SetControllerMode_Return
extern void SchM_Schedulable_CanIf_SetControllerMode_Return(void);
#else
#define SchM_Schedulable_CanIf_SetControllerMode_Return() ((void)(0))
#endif /* SchM_Schedulable_CanIf_SetControllerMode_Return */

#if defined(SchM_Schedulable_CanIf_SetControllerMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_SetControllerMode_Start
#endif
#if defined(SchM_Schedulable_CanIf_SetControllerMode_Start)
#undef SchM_Schedulable_CanIf_SetControllerMode_Start
extern void SchM_Schedulable_CanIf_SetControllerMode_Start(void);
#else
#define SchM_Schedulable_CanIf_SetControllerMode_Start() ((void)(0))
#endif /* SchM_Schedulable_CanIf_SetControllerMode_Start */

#if defined(SchM_Schedulable_CanIf_SetPduMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_SetPduMode_Return
#endif
#if defined(SchM_Schedulable_CanIf_SetPduMode_Return)
#undef SchM_Schedulable_CanIf_SetPduMode_Return
extern void SchM_Schedulable_CanIf_SetPduMode_Return(void);
#else
#define SchM_Schedulable_CanIf_SetPduMode_Return() ((void)(0))
#endif /* SchM_Schedulable_CanIf_SetPduMode_Return */

#if defined(SchM_Schedulable_CanIf_SetPduMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_SetPduMode_Start
#endif
#if defined(SchM_Schedulable_CanIf_SetPduMode_Start)
#undef SchM_Schedulable_CanIf_SetPduMode_Start
extern void SchM_Schedulable_CanIf_SetPduMode_Start(void);
#else
#define SchM_Schedulable_CanIf_SetPduMode_Start() ((void)(0))
#endif /* SchM_Schedulable_CanIf_SetPduMode_Start */

#if defined(SchM_Schedulable_CanIf_SetTrcvMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_SetTrcvMode_Return
#endif
#if defined(SchM_Schedulable_CanIf_SetTrcvMode_Return)
#undef SchM_Schedulable_CanIf_SetTrcvMode_Return
extern void SchM_Schedulable_CanIf_SetTrcvMode_Return(void);
#else
#define SchM_Schedulable_CanIf_SetTrcvMode_Return() ((void)(0))
#endif /* SchM_Schedulable_CanIf_SetTrcvMode_Return */

#if defined(SchM_Schedulable_CanIf_SetTrcvMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_SetTrcvMode_Start
#endif
#if defined(SchM_Schedulable_CanIf_SetTrcvMode_Start)
#undef SchM_Schedulable_CanIf_SetTrcvMode_Start
extern void SchM_Schedulable_CanIf_SetTrcvMode_Start(void);
#else
#define SchM_Schedulable_CanIf_SetTrcvMode_Start() ((void)(0))
#endif /* SchM_Schedulable_CanIf_SetTrcvMode_Start */

#if defined(SchM_Schedulable_CanIf_Transmit_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_Transmit_Return
#endif
#if defined(SchM_Schedulable_CanIf_Transmit_Return)
#undef SchM_Schedulable_CanIf_Transmit_Return
extern void SchM_Schedulable_CanIf_Transmit_Return(void);
#else
#define SchM_Schedulable_CanIf_Transmit_Return() ((void)(0))
#endif /* SchM_Schedulable_CanIf_Transmit_Return */

#if defined(SchM_Schedulable_CanIf_Transmit_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_Transmit_Start
#endif
#if defined(SchM_Schedulable_CanIf_Transmit_Start)
#undef SchM_Schedulable_CanIf_Transmit_Start
extern void SchM_Schedulable_CanIf_Transmit_Start(void);
#else
#define SchM_Schedulable_CanIf_Transmit_Start() ((void)(0))
#endif /* SchM_Schedulable_CanIf_Transmit_Start */

#if defined(SchM_Schedulable_CanIf_TrcvModeIndication_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_TrcvModeIndication_Return
#endif
#if defined(SchM_Schedulable_CanIf_TrcvModeIndication_Return)
#undef SchM_Schedulable_CanIf_TrcvModeIndication_Return
extern void SchM_Schedulable_CanIf_TrcvModeIndication_Return(void);
#else
#define SchM_Schedulable_CanIf_TrcvModeIndication_Return() ((void)(0))
#endif /* SchM_Schedulable_CanIf_TrcvModeIndication_Return */

#if defined(SchM_Schedulable_CanIf_TrcvModeIndication_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_TrcvModeIndication_Start
#endif
#if defined(SchM_Schedulable_CanIf_TrcvModeIndication_Start)
#undef SchM_Schedulable_CanIf_TrcvModeIndication_Start
extern void SchM_Schedulable_CanIf_TrcvModeIndication_Start(void);
#else
#define SchM_Schedulable_CanIf_TrcvModeIndication_Start() ((void)(0))
#endif /* SchM_Schedulable_CanIf_TrcvModeIndication_Start */

#if defined(SchM_Schedulable_CanIf_TxConfirmation_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_TxConfirmation_Return
#endif
#if defined(SchM_Schedulable_CanIf_TxConfirmation_Return)
#undef SchM_Schedulable_CanIf_TxConfirmation_Return
extern void SchM_Schedulable_CanIf_TxConfirmation_Return(void);
#else
#define SchM_Schedulable_CanIf_TxConfirmation_Return() ((void)(0))
#endif /* SchM_Schedulable_CanIf_TxConfirmation_Return */

#if defined(SchM_Schedulable_CanIf_TxConfirmation_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanIf_TxConfirmation_Start
#endif
#if defined(SchM_Schedulable_CanIf_TxConfirmation_Start)
#undef SchM_Schedulable_CanIf_TxConfirmation_Start
extern void SchM_Schedulable_CanIf_TxConfirmation_Start(void);
#else
#define SchM_Schedulable_CanIf_TxConfirmation_Start() ((void)(0))
#endif /* SchM_Schedulable_CanIf_TxConfirmation_Start */

#if defined(SchM_Schedulable_CanSM_ControllerBusOff_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanSM_ControllerBusOff_Return
#endif
#if defined(SchM_Schedulable_CanSM_ControllerBusOff_Return)
#undef SchM_Schedulable_CanSM_ControllerBusOff_Return
extern void SchM_Schedulable_CanSM_ControllerBusOff_Return(void);
#else
#define SchM_Schedulable_CanSM_ControllerBusOff_Return() ((void)(0))
#endif /* SchM_Schedulable_CanSM_ControllerBusOff_Return */

#if defined(SchM_Schedulable_CanSM_ControllerBusOff_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanSM_ControllerBusOff_Start
#endif
#if defined(SchM_Schedulable_CanSM_ControllerBusOff_Start)
#undef SchM_Schedulable_CanSM_ControllerBusOff_Start
extern void SchM_Schedulable_CanSM_ControllerBusOff_Start(void);
#else
#define SchM_Schedulable_CanSM_ControllerBusOff_Start() ((void)(0))
#endif /* SchM_Schedulable_CanSM_ControllerBusOff_Start */

#if defined(SchM_Schedulable_CanSM_ControllerModeIndication_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanSM_ControllerModeIndication_Return
#endif
#if defined(SchM_Schedulable_CanSM_ControllerModeIndication_Return)
#undef SchM_Schedulable_CanSM_ControllerModeIndication_Return
extern void SchM_Schedulable_CanSM_ControllerModeIndication_Return(void);
#else
#define SchM_Schedulable_CanSM_ControllerModeIndication_Return() ((void)(0))
#endif /* SchM_Schedulable_CanSM_ControllerModeIndication_Return */

#if defined(SchM_Schedulable_CanSM_ControllerModeIndication_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanSM_ControllerModeIndication_Start
#endif
#if defined(SchM_Schedulable_CanSM_ControllerModeIndication_Start)
#undef SchM_Schedulable_CanSM_ControllerModeIndication_Start
extern void SchM_Schedulable_CanSM_ControllerModeIndication_Start(void);
#else
#define SchM_Schedulable_CanSM_ControllerModeIndication_Start() ((void)(0))
#endif /* SchM_Schedulable_CanSM_ControllerModeIndication_Start */

#if defined(SchM_Schedulable_CanSM_DeInit_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanSM_DeInit_Return
#endif
#if defined(SchM_Schedulable_CanSM_DeInit_Return)
#undef SchM_Schedulable_CanSM_DeInit_Return
extern void SchM_Schedulable_CanSM_DeInit_Return(void);
#else
#define SchM_Schedulable_CanSM_DeInit_Return() ((void)(0))
#endif /* SchM_Schedulable_CanSM_DeInit_Return */

#if defined(SchM_Schedulable_CanSM_DeInit_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanSM_DeInit_Start
#endif
#if defined(SchM_Schedulable_CanSM_DeInit_Start)
#undef SchM_Schedulable_CanSM_DeInit_Start
extern void SchM_Schedulable_CanSM_DeInit_Start(void);
#else
#define SchM_Schedulable_CanSM_DeInit_Start() ((void)(0))
#endif /* SchM_Schedulable_CanSM_DeInit_Start */

#if defined(SchM_Schedulable_CanSM_GetCurrentComMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanSM_GetCurrentComMode_Return
#endif
#if defined(SchM_Schedulable_CanSM_GetCurrentComMode_Return)
#undef SchM_Schedulable_CanSM_GetCurrentComMode_Return
extern void SchM_Schedulable_CanSM_GetCurrentComMode_Return(void);
#else
#define SchM_Schedulable_CanSM_GetCurrentComMode_Return() ((void)(0))
#endif /* SchM_Schedulable_CanSM_GetCurrentComMode_Return */

#if defined(SchM_Schedulable_CanSM_GetCurrentComMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanSM_GetCurrentComMode_Start
#endif
#if defined(SchM_Schedulable_CanSM_GetCurrentComMode_Start)
#undef SchM_Schedulable_CanSM_GetCurrentComMode_Start
extern void SchM_Schedulable_CanSM_GetCurrentComMode_Start(void);
#else
#define SchM_Schedulable_CanSM_GetCurrentComMode_Start() ((void)(0))
#endif /* SchM_Schedulable_CanSM_GetCurrentComMode_Start */

#if defined(SchM_Schedulable_CanSM_GetVersionInfo_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanSM_GetVersionInfo_Return
#endif
#if defined(SchM_Schedulable_CanSM_GetVersionInfo_Return)
#undef SchM_Schedulable_CanSM_GetVersionInfo_Return
extern void SchM_Schedulable_CanSM_GetVersionInfo_Return(void);
#else
#define SchM_Schedulable_CanSM_GetVersionInfo_Return() ((void)(0))
#endif /* SchM_Schedulable_CanSM_GetVersionInfo_Return */

#if defined(SchM_Schedulable_CanSM_GetVersionInfo_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanSM_GetVersionInfo_Start
#endif
#if defined(SchM_Schedulable_CanSM_GetVersionInfo_Start)
#undef SchM_Schedulable_CanSM_GetVersionInfo_Start
extern void SchM_Schedulable_CanSM_GetVersionInfo_Start(void);
#else
#define SchM_Schedulable_CanSM_GetVersionInfo_Start() ((void)(0))
#endif /* SchM_Schedulable_CanSM_GetVersionInfo_Start */

#if defined(SchM_Schedulable_CanSM_Init_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanSM_Init_Return
#endif
#if defined(SchM_Schedulable_CanSM_Init_Return)
#undef SchM_Schedulable_CanSM_Init_Return
extern void SchM_Schedulable_CanSM_Init_Return(void);
#else
#define SchM_Schedulable_CanSM_Init_Return() ((void)(0))
#endif /* SchM_Schedulable_CanSM_Init_Return */

#if defined(SchM_Schedulable_CanSM_Init_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanSM_Init_Start
#endif
#if defined(SchM_Schedulable_CanSM_Init_Start)
#undef SchM_Schedulable_CanSM_Init_Start
extern void SchM_Schedulable_CanSM_Init_Start(void);
#else
#define SchM_Schedulable_CanSM_Init_Start() ((void)(0))
#endif /* SchM_Schedulable_CanSM_Init_Start */

#if defined(SchM_Schedulable_CanSM_MainFunction_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanSM_MainFunction_Return
#endif
#if defined(SchM_Schedulable_CanSM_MainFunction_Return)
#undef SchM_Schedulable_CanSM_MainFunction_Return
extern void SchM_Schedulable_CanSM_MainFunction_Return(void);
#else
#define SchM_Schedulable_CanSM_MainFunction_Return() ((void)(0))
#endif /* SchM_Schedulable_CanSM_MainFunction_Return */

#if defined(SchM_Schedulable_CanSM_MainFunction_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanSM_MainFunction_Start
#endif
#if defined(SchM_Schedulable_CanSM_MainFunction_Start)
#undef SchM_Schedulable_CanSM_MainFunction_Start
extern void SchM_Schedulable_CanSM_MainFunction_Start(void);
#else
#define SchM_Schedulable_CanSM_MainFunction_Start() ((void)(0))
#endif /* SchM_Schedulable_CanSM_MainFunction_Start */

#if defined(SchM_Schedulable_CanSM_RequestComMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanSM_RequestComMode_Return
#endif
#if defined(SchM_Schedulable_CanSM_RequestComMode_Return)
#undef SchM_Schedulable_CanSM_RequestComMode_Return
extern void SchM_Schedulable_CanSM_RequestComMode_Return(void);
#else
#define SchM_Schedulable_CanSM_RequestComMode_Return() ((void)(0))
#endif /* SchM_Schedulable_CanSM_RequestComMode_Return */

#if defined(SchM_Schedulable_CanSM_RequestComMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanSM_RequestComMode_Start
#endif
#if defined(SchM_Schedulable_CanSM_RequestComMode_Start)
#undef SchM_Schedulable_CanSM_RequestComMode_Start
extern void SchM_Schedulable_CanSM_RequestComMode_Start(void);
#else
#define SchM_Schedulable_CanSM_RequestComMode_Start() ((void)(0))
#endif /* SchM_Schedulable_CanSM_RequestComMode_Start */

#if defined(SchM_Schedulable_CanSM_StartWakeupSource_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanSM_StartWakeupSource_Return
#endif
#if defined(SchM_Schedulable_CanSM_StartWakeupSource_Return)
#undef SchM_Schedulable_CanSM_StartWakeupSource_Return
extern void SchM_Schedulable_CanSM_StartWakeupSource_Return(void);
#else
#define SchM_Schedulable_CanSM_StartWakeupSource_Return() ((void)(0))
#endif /* SchM_Schedulable_CanSM_StartWakeupSource_Return */

#if defined(SchM_Schedulable_CanSM_StartWakeupSource_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanSM_StartWakeupSource_Start
#endif
#if defined(SchM_Schedulable_CanSM_StartWakeupSource_Start)
#undef SchM_Schedulable_CanSM_StartWakeupSource_Start
extern void SchM_Schedulable_CanSM_StartWakeupSource_Start(void);
#else
#define SchM_Schedulable_CanSM_StartWakeupSource_Start() ((void)(0))
#endif /* SchM_Schedulable_CanSM_StartWakeupSource_Start */

#if defined(SchM_Schedulable_CanSM_StopWakeupSource_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanSM_StopWakeupSource_Return
#endif
#if defined(SchM_Schedulable_CanSM_StopWakeupSource_Return)
#undef SchM_Schedulable_CanSM_StopWakeupSource_Return
extern void SchM_Schedulable_CanSM_StopWakeupSource_Return(void);
#else
#define SchM_Schedulable_CanSM_StopWakeupSource_Return() ((void)(0))
#endif /* SchM_Schedulable_CanSM_StopWakeupSource_Return */

#if defined(SchM_Schedulable_CanSM_StopWakeupSource_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanSM_StopWakeupSource_Start
#endif
#if defined(SchM_Schedulable_CanSM_StopWakeupSource_Start)
#undef SchM_Schedulable_CanSM_StopWakeupSource_Start
extern void SchM_Schedulable_CanSM_StopWakeupSource_Start(void);
#else
#define SchM_Schedulable_CanSM_StopWakeupSource_Start() ((void)(0))
#endif /* SchM_Schedulable_CanSM_StopWakeupSource_Start */

#if defined(SchM_Schedulable_CanSM_TransceiverModeIndication_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanSM_TransceiverModeIndication_Return
#endif
#if defined(SchM_Schedulable_CanSM_TransceiverModeIndication_Return)
#undef SchM_Schedulable_CanSM_TransceiverModeIndication_Return
extern void SchM_Schedulable_CanSM_TransceiverModeIndication_Return(void);
#else
#define SchM_Schedulable_CanSM_TransceiverModeIndication_Return() ((void)(0))
#endif /* SchM_Schedulable_CanSM_TransceiverModeIndication_Return */

#if defined(SchM_Schedulable_CanSM_TransceiverModeIndication_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanSM_TransceiverModeIndication_Start
#endif
#if defined(SchM_Schedulable_CanSM_TransceiverModeIndication_Start)
#undef SchM_Schedulable_CanSM_TransceiverModeIndication_Start
extern void SchM_Schedulable_CanSM_TransceiverModeIndication_Start(void);
#else
#define SchM_Schedulable_CanSM_TransceiverModeIndication_Start() ((void)(0))
#endif /* SchM_Schedulable_CanSM_TransceiverModeIndication_Start */

#if defined(SchM_Schedulable_CanTp_CancelReceive_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTp_CancelReceive_Return
#endif
#if defined(SchM_Schedulable_CanTp_CancelReceive_Return)
#undef SchM_Schedulable_CanTp_CancelReceive_Return
extern void SchM_Schedulable_CanTp_CancelReceive_Return(void);
#else
#define SchM_Schedulable_CanTp_CancelReceive_Return() ((void)(0))
#endif /* SchM_Schedulable_CanTp_CancelReceive_Return */

#if defined(SchM_Schedulable_CanTp_CancelReceive_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTp_CancelReceive_Start
#endif
#if defined(SchM_Schedulable_CanTp_CancelReceive_Start)
#undef SchM_Schedulable_CanTp_CancelReceive_Start
extern void SchM_Schedulable_CanTp_CancelReceive_Start(void);
#else
#define SchM_Schedulable_CanTp_CancelReceive_Start() ((void)(0))
#endif /* SchM_Schedulable_CanTp_CancelReceive_Start */

#if defined(SchM_Schedulable_CanTp_CancelTransmit_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTp_CancelTransmit_Return
#endif
#if defined(SchM_Schedulable_CanTp_CancelTransmit_Return)
#undef SchM_Schedulable_CanTp_CancelTransmit_Return
extern void SchM_Schedulable_CanTp_CancelTransmit_Return(void);
#else
#define SchM_Schedulable_CanTp_CancelTransmit_Return() ((void)(0))
#endif /* SchM_Schedulable_CanTp_CancelTransmit_Return */

#if defined(SchM_Schedulable_CanTp_CancelTransmit_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTp_CancelTransmit_Start
#endif
#if defined(SchM_Schedulable_CanTp_CancelTransmit_Start)
#undef SchM_Schedulable_CanTp_CancelTransmit_Start
extern void SchM_Schedulable_CanTp_CancelTransmit_Start(void);
#else
#define SchM_Schedulable_CanTp_CancelTransmit_Start() ((void)(0))
#endif /* SchM_Schedulable_CanTp_CancelTransmit_Start */

#if defined(SchM_Schedulable_CanTp_ChangeParameter_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTp_ChangeParameter_Return
#endif
#if defined(SchM_Schedulable_CanTp_ChangeParameter_Return)
#undef SchM_Schedulable_CanTp_ChangeParameter_Return
extern void SchM_Schedulable_CanTp_ChangeParameter_Return(void);
#else
#define SchM_Schedulable_CanTp_ChangeParameter_Return() ((void)(0))
#endif /* SchM_Schedulable_CanTp_ChangeParameter_Return */

#if defined(SchM_Schedulable_CanTp_ChangeParameter_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTp_ChangeParameter_Start
#endif
#if defined(SchM_Schedulable_CanTp_ChangeParameter_Start)
#undef SchM_Schedulable_CanTp_ChangeParameter_Start
extern void SchM_Schedulable_CanTp_ChangeParameter_Start(void);
#else
#define SchM_Schedulable_CanTp_ChangeParameter_Start() ((void)(0))
#endif /* SchM_Schedulable_CanTp_ChangeParameter_Start */

#if defined(SchM_Schedulable_CanTp_Init_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTp_Init_Return
#endif
#if defined(SchM_Schedulable_CanTp_Init_Return)
#undef SchM_Schedulable_CanTp_Init_Return
extern void SchM_Schedulable_CanTp_Init_Return(void);
#else
#define SchM_Schedulable_CanTp_Init_Return() ((void)(0))
#endif /* SchM_Schedulable_CanTp_Init_Return */

#if defined(SchM_Schedulable_CanTp_Init_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTp_Init_Start
#endif
#if defined(SchM_Schedulable_CanTp_Init_Start)
#undef SchM_Schedulable_CanTp_Init_Start
extern void SchM_Schedulable_CanTp_Init_Start(void);
#else
#define SchM_Schedulable_CanTp_Init_Start() ((void)(0))
#endif /* SchM_Schedulable_CanTp_Init_Start */

#if defined(SchM_Schedulable_CanTp_MainFunction_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTp_MainFunction_Return
#endif
#if defined(SchM_Schedulable_CanTp_MainFunction_Return)
#undef SchM_Schedulable_CanTp_MainFunction_Return
extern void SchM_Schedulable_CanTp_MainFunction_Return(void);
#else
#define SchM_Schedulable_CanTp_MainFunction_Return() ((void)(0))
#endif /* SchM_Schedulable_CanTp_MainFunction_Return */

#if defined(SchM_Schedulable_CanTp_MainFunction_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTp_MainFunction_Start
#endif
#if defined(SchM_Schedulable_CanTp_MainFunction_Start)
#undef SchM_Schedulable_CanTp_MainFunction_Start
extern void SchM_Schedulable_CanTp_MainFunction_Start(void);
#else
#define SchM_Schedulable_CanTp_MainFunction_Start() ((void)(0))
#endif /* SchM_Schedulable_CanTp_MainFunction_Start */

#if defined(SchM_Schedulable_CanTp_RxIndication_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTp_RxIndication_Return
#endif
#if defined(SchM_Schedulable_CanTp_RxIndication_Return)
#undef SchM_Schedulable_CanTp_RxIndication_Return
extern void SchM_Schedulable_CanTp_RxIndication_Return(void);
#else
#define SchM_Schedulable_CanTp_RxIndication_Return() ((void)(0))
#endif /* SchM_Schedulable_CanTp_RxIndication_Return */

#if defined(SchM_Schedulable_CanTp_RxIndication_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTp_RxIndication_Start
#endif
#if defined(SchM_Schedulable_CanTp_RxIndication_Start)
#undef SchM_Schedulable_CanTp_RxIndication_Start
extern void SchM_Schedulable_CanTp_RxIndication_Start(void);
#else
#define SchM_Schedulable_CanTp_RxIndication_Start() ((void)(0))
#endif /* SchM_Schedulable_CanTp_RxIndication_Start */

#if defined(SchM_Schedulable_CanTp_Shutdown_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTp_Shutdown_Return
#endif
#if defined(SchM_Schedulable_CanTp_Shutdown_Return)
#undef SchM_Schedulable_CanTp_Shutdown_Return
extern void SchM_Schedulable_CanTp_Shutdown_Return(void);
#else
#define SchM_Schedulable_CanTp_Shutdown_Return() ((void)(0))
#endif /* SchM_Schedulable_CanTp_Shutdown_Return */

#if defined(SchM_Schedulable_CanTp_Shutdown_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTp_Shutdown_Start
#endif
#if defined(SchM_Schedulable_CanTp_Shutdown_Start)
#undef SchM_Schedulable_CanTp_Shutdown_Start
extern void SchM_Schedulable_CanTp_Shutdown_Start(void);
#else
#define SchM_Schedulable_CanTp_Shutdown_Start() ((void)(0))
#endif /* SchM_Schedulable_CanTp_Shutdown_Start */

#if defined(SchM_Schedulable_CanTp_Transmit_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTp_Transmit_Return
#endif
#if defined(SchM_Schedulable_CanTp_Transmit_Return)
#undef SchM_Schedulable_CanTp_Transmit_Return
extern void SchM_Schedulable_CanTp_Transmit_Return(void);
#else
#define SchM_Schedulable_CanTp_Transmit_Return() ((void)(0))
#endif /* SchM_Schedulable_CanTp_Transmit_Return */

#if defined(SchM_Schedulable_CanTp_Transmit_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTp_Transmit_Start
#endif
#if defined(SchM_Schedulable_CanTp_Transmit_Start)
#undef SchM_Schedulable_CanTp_Transmit_Start
extern void SchM_Schedulable_CanTp_Transmit_Start(void);
#else
#define SchM_Schedulable_CanTp_Transmit_Start() ((void)(0))
#endif /* SchM_Schedulable_CanTp_Transmit_Start */

#if defined(SchM_Schedulable_CanTp_TxConfirmation_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTp_TxConfirmation_Return
#endif
#if defined(SchM_Schedulable_CanTp_TxConfirmation_Return)
#undef SchM_Schedulable_CanTp_TxConfirmation_Return
extern void SchM_Schedulable_CanTp_TxConfirmation_Return(void);
#else
#define SchM_Schedulable_CanTp_TxConfirmation_Return() ((void)(0))
#endif /* SchM_Schedulable_CanTp_TxConfirmation_Return */

#if defined(SchM_Schedulable_CanTp_TxConfirmation_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTp_TxConfirmation_Start
#endif
#if defined(SchM_Schedulable_CanTp_TxConfirmation_Start)
#undef SchM_Schedulable_CanTp_TxConfirmation_Start
extern void SchM_Schedulable_CanTp_TxConfirmation_Start(void);
#else
#define SchM_Schedulable_CanTp_TxConfirmation_Start() ((void)(0))
#endif /* SchM_Schedulable_CanTp_TxConfirmation_Start */

#if defined(SchM_Schedulable_CanTrcv_CheckWakeup_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTrcv_CheckWakeup_Return
#endif
#if defined(SchM_Schedulable_CanTrcv_CheckWakeup_Return)
#undef SchM_Schedulable_CanTrcv_CheckWakeup_Return
extern void SchM_Schedulable_CanTrcv_CheckWakeup_Return(void);
#else
#define SchM_Schedulable_CanTrcv_CheckWakeup_Return() ((void)(0))
#endif /* SchM_Schedulable_CanTrcv_CheckWakeup_Return */

#if defined(SchM_Schedulable_CanTrcv_CheckWakeup_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTrcv_CheckWakeup_Start
#endif
#if defined(SchM_Schedulable_CanTrcv_CheckWakeup_Start)
#undef SchM_Schedulable_CanTrcv_CheckWakeup_Start
extern void SchM_Schedulable_CanTrcv_CheckWakeup_Start(void);
#else
#define SchM_Schedulable_CanTrcv_CheckWakeup_Start() ((void)(0))
#endif /* SchM_Schedulable_CanTrcv_CheckWakeup_Start */

#if defined(SchM_Schedulable_CanTrcv_DeInit_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTrcv_DeInit_Return
#endif
#if defined(SchM_Schedulable_CanTrcv_DeInit_Return)
#undef SchM_Schedulable_CanTrcv_DeInit_Return
extern void SchM_Schedulable_CanTrcv_DeInit_Return(void);
#else
#define SchM_Schedulable_CanTrcv_DeInit_Return() ((void)(0))
#endif /* SchM_Schedulable_CanTrcv_DeInit_Return */

#if defined(SchM_Schedulable_CanTrcv_DeInit_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTrcv_DeInit_Start
#endif
#if defined(SchM_Schedulable_CanTrcv_DeInit_Start)
#undef SchM_Schedulable_CanTrcv_DeInit_Start
extern void SchM_Schedulable_CanTrcv_DeInit_Start(void);
#else
#define SchM_Schedulable_CanTrcv_DeInit_Start() ((void)(0))
#endif /* SchM_Schedulable_CanTrcv_DeInit_Start */

#if defined(SchM_Schedulable_CanTrcv_GetOpMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTrcv_GetOpMode_Return
#endif
#if defined(SchM_Schedulable_CanTrcv_GetOpMode_Return)
#undef SchM_Schedulable_CanTrcv_GetOpMode_Return
extern void SchM_Schedulable_CanTrcv_GetOpMode_Return(void);
#else
#define SchM_Schedulable_CanTrcv_GetOpMode_Return() ((void)(0))
#endif /* SchM_Schedulable_CanTrcv_GetOpMode_Return */

#if defined(SchM_Schedulable_CanTrcv_GetOpMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTrcv_GetOpMode_Start
#endif
#if defined(SchM_Schedulable_CanTrcv_GetOpMode_Start)
#undef SchM_Schedulable_CanTrcv_GetOpMode_Start
extern void SchM_Schedulable_CanTrcv_GetOpMode_Start(void);
#else
#define SchM_Schedulable_CanTrcv_GetOpMode_Start() ((void)(0))
#endif /* SchM_Schedulable_CanTrcv_GetOpMode_Start */

#if defined(SchM_Schedulable_CanTrcv_GetVersionInfo_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTrcv_GetVersionInfo_Return
#endif
#if defined(SchM_Schedulable_CanTrcv_GetVersionInfo_Return)
#undef SchM_Schedulable_CanTrcv_GetVersionInfo_Return
extern void SchM_Schedulable_CanTrcv_GetVersionInfo_Return(void);
#else
#define SchM_Schedulable_CanTrcv_GetVersionInfo_Return() ((void)(0))
#endif /* SchM_Schedulable_CanTrcv_GetVersionInfo_Return */

#if defined(SchM_Schedulable_CanTrcv_GetVersionInfo_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTrcv_GetVersionInfo_Start
#endif
#if defined(SchM_Schedulable_CanTrcv_GetVersionInfo_Start)
#undef SchM_Schedulable_CanTrcv_GetVersionInfo_Start
extern void SchM_Schedulable_CanTrcv_GetVersionInfo_Start(void);
#else
#define SchM_Schedulable_CanTrcv_GetVersionInfo_Start() ((void)(0))
#endif /* SchM_Schedulable_CanTrcv_GetVersionInfo_Start */

#if defined(SchM_Schedulable_CanTrcv_Init_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTrcv_Init_Return
#endif
#if defined(SchM_Schedulable_CanTrcv_Init_Return)
#undef SchM_Schedulable_CanTrcv_Init_Return
extern void SchM_Schedulable_CanTrcv_Init_Return(void);
#else
#define SchM_Schedulable_CanTrcv_Init_Return() ((void)(0))
#endif /* SchM_Schedulable_CanTrcv_Init_Return */

#if defined(SchM_Schedulable_CanTrcv_Init_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTrcv_Init_Start
#endif
#if defined(SchM_Schedulable_CanTrcv_Init_Start)
#undef SchM_Schedulable_CanTrcv_Init_Start
extern void SchM_Schedulable_CanTrcv_Init_Start(void);
#else
#define SchM_Schedulable_CanTrcv_Init_Start() ((void)(0))
#endif /* SchM_Schedulable_CanTrcv_Init_Start */

#if defined(SchM_Schedulable_CanTrcv_SetOpMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTrcv_SetOpMode_Return
#endif
#if defined(SchM_Schedulable_CanTrcv_SetOpMode_Return)
#undef SchM_Schedulable_CanTrcv_SetOpMode_Return
extern void SchM_Schedulable_CanTrcv_SetOpMode_Return(void);
#else
#define SchM_Schedulable_CanTrcv_SetOpMode_Return() ((void)(0))
#endif /* SchM_Schedulable_CanTrcv_SetOpMode_Return */

#if defined(SchM_Schedulable_CanTrcv_SetOpMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_CanTrcv_SetOpMode_Start
#endif
#if defined(SchM_Schedulable_CanTrcv_SetOpMode_Start)
#undef SchM_Schedulable_CanTrcv_SetOpMode_Start
extern void SchM_Schedulable_CanTrcv_SetOpMode_Start(void);
#else
#define SchM_Schedulable_CanTrcv_SetOpMode_Start() ((void)(0))
#endif /* SchM_Schedulable_CanTrcv_SetOpMode_Start */

#if defined(SchM_Schedulable_Can_CheckWakeup_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Can_CheckWakeup_Return
#endif
#if defined(SchM_Schedulable_Can_CheckWakeup_Return)
#undef SchM_Schedulable_Can_CheckWakeup_Return
extern void SchM_Schedulable_Can_CheckWakeup_Return(void);
#else
#define SchM_Schedulable_Can_CheckWakeup_Return() ((void)(0))
#endif /* SchM_Schedulable_Can_CheckWakeup_Return */

#if defined(SchM_Schedulable_Can_CheckWakeup_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Can_CheckWakeup_Start
#endif
#if defined(SchM_Schedulable_Can_CheckWakeup_Start)
#undef SchM_Schedulable_Can_CheckWakeup_Start
extern void SchM_Schedulable_Can_CheckWakeup_Start(void);
#else
#define SchM_Schedulable_Can_CheckWakeup_Start() ((void)(0))
#endif /* SchM_Schedulable_Can_CheckWakeup_Start */

#if defined(SchM_Schedulable_Can_DisableControllerInterrupts_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Can_DisableControllerInterrupts_Return
#endif
#if defined(SchM_Schedulable_Can_DisableControllerInterrupts_Return)
#undef SchM_Schedulable_Can_DisableControllerInterrupts_Return
extern void SchM_Schedulable_Can_DisableControllerInterrupts_Return(void);
#else
#define SchM_Schedulable_Can_DisableControllerInterrupts_Return() ((void)(0))
#endif /* SchM_Schedulable_Can_DisableControllerInterrupts_Return */

#if defined(SchM_Schedulable_Can_DisableControllerInterrupts_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Can_DisableControllerInterrupts_Start
#endif
#if defined(SchM_Schedulable_Can_DisableControllerInterrupts_Start)
#undef SchM_Schedulable_Can_DisableControllerInterrupts_Start
extern void SchM_Schedulable_Can_DisableControllerInterrupts_Start(void);
#else
#define SchM_Schedulable_Can_DisableControllerInterrupts_Start() ((void)(0))
#endif /* SchM_Schedulable_Can_DisableControllerInterrupts_Start */

#if defined(SchM_Schedulable_Can_EnableControllerInterrupts_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Can_EnableControllerInterrupts_Return
#endif
#if defined(SchM_Schedulable_Can_EnableControllerInterrupts_Return)
#undef SchM_Schedulable_Can_EnableControllerInterrupts_Return
extern void SchM_Schedulable_Can_EnableControllerInterrupts_Return(void);
#else
#define SchM_Schedulable_Can_EnableControllerInterrupts_Return() ((void)(0))
#endif /* SchM_Schedulable_Can_EnableControllerInterrupts_Return */

#if defined(SchM_Schedulable_Can_EnableControllerInterrupts_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Can_EnableControllerInterrupts_Start
#endif
#if defined(SchM_Schedulable_Can_EnableControllerInterrupts_Start)
#undef SchM_Schedulable_Can_EnableControllerInterrupts_Start
extern void SchM_Schedulable_Can_EnableControllerInterrupts_Start(void);
#else
#define SchM_Schedulable_Can_EnableControllerInterrupts_Start() ((void)(0))
#endif /* SchM_Schedulable_Can_EnableControllerInterrupts_Start */

#if defined(SchM_Schedulable_Can_GetVersionInfo_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Can_GetVersionInfo_Return
#endif
#if defined(SchM_Schedulable_Can_GetVersionInfo_Return)
#undef SchM_Schedulable_Can_GetVersionInfo_Return
extern void SchM_Schedulable_Can_GetVersionInfo_Return(void);
#else
#define SchM_Schedulable_Can_GetVersionInfo_Return() ((void)(0))
#endif /* SchM_Schedulable_Can_GetVersionInfo_Return */

#if defined(SchM_Schedulable_Can_GetVersionInfo_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Can_GetVersionInfo_Start
#endif
#if defined(SchM_Schedulable_Can_GetVersionInfo_Start)
#undef SchM_Schedulable_Can_GetVersionInfo_Start
extern void SchM_Schedulable_Can_GetVersionInfo_Start(void);
#else
#define SchM_Schedulable_Can_GetVersionInfo_Start() ((void)(0))
#endif /* SchM_Schedulable_Can_GetVersionInfo_Start */

#if defined(SchM_Schedulable_Can_Init_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Can_Init_Return
#endif
#if defined(SchM_Schedulable_Can_Init_Return)
#undef SchM_Schedulable_Can_Init_Return
extern void SchM_Schedulable_Can_Init_Return(void);
#else
#define SchM_Schedulable_Can_Init_Return() ((void)(0))
#endif /* SchM_Schedulable_Can_Init_Return */

#if defined(SchM_Schedulable_Can_Init_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Can_Init_Start
#endif
#if defined(SchM_Schedulable_Can_Init_Start)
#undef SchM_Schedulable_Can_Init_Start
extern void SchM_Schedulable_Can_Init_Start(void);
#else
#define SchM_Schedulable_Can_Init_Start() ((void)(0))
#endif /* SchM_Schedulable_Can_Init_Start */

#if defined(SchM_Schedulable_Can_Interrupt_CANFD01_Cat1_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Can_Interrupt_CANFD01_Cat1_Return
#endif
#if defined(SchM_Schedulable_Can_Interrupt_CANFD01_Cat1_Return)
#undef SchM_Schedulable_Can_Interrupt_CANFD01_Cat1_Return
extern void SchM_Schedulable_Can_Interrupt_CANFD01_Cat1_Return(void);
#else
#define SchM_Schedulable_Can_Interrupt_CANFD01_Cat1_Return() ((void)(0))
#endif /* SchM_Schedulable_Can_Interrupt_CANFD01_Cat1_Return */

#if defined(SchM_Schedulable_Can_Interrupt_CANFD01_Cat1_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Can_Interrupt_CANFD01_Cat1_Start
#endif
#if defined(SchM_Schedulable_Can_Interrupt_CANFD01_Cat1_Start)
#undef SchM_Schedulable_Can_Interrupt_CANFD01_Cat1_Start
extern void SchM_Schedulable_Can_Interrupt_CANFD01_Cat1_Start(void);
#else
#define SchM_Schedulable_Can_Interrupt_CANFD01_Cat1_Start() ((void)(0))
#endif /* SchM_Schedulable_Can_Interrupt_CANFD01_Cat1_Start */

#if defined(SchM_Schedulable_Can_Interrupt_CANFD01_Cat2_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Can_Interrupt_CANFD01_Cat2_Return
#endif
#if defined(SchM_Schedulable_Can_Interrupt_CANFD01_Cat2_Return)
#undef SchM_Schedulable_Can_Interrupt_CANFD01_Cat2_Return
extern void SchM_Schedulable_Can_Interrupt_CANFD01_Cat2_Return(void);
#else
#define SchM_Schedulable_Can_Interrupt_CANFD01_Cat2_Return() ((void)(0))
#endif /* SchM_Schedulable_Can_Interrupt_CANFD01_Cat2_Return */

#if defined(SchM_Schedulable_Can_Interrupt_CANFD01_Cat2_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Can_Interrupt_CANFD01_Cat2_Start
#endif
#if defined(SchM_Schedulable_Can_Interrupt_CANFD01_Cat2_Start)
#undef SchM_Schedulable_Can_Interrupt_CANFD01_Cat2_Start
extern void SchM_Schedulable_Can_Interrupt_CANFD01_Cat2_Start(void);
#else
#define SchM_Schedulable_Can_Interrupt_CANFD01_Cat2_Start() ((void)(0))
#endif /* SchM_Schedulable_Can_Interrupt_CANFD01_Cat2_Start */

#if defined(SchM_Schedulable_Can_MainFunction_BusOff_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Can_MainFunction_BusOff_Return
#endif
#if defined(SchM_Schedulable_Can_MainFunction_BusOff_Return)
#undef SchM_Schedulable_Can_MainFunction_BusOff_Return
extern void SchM_Schedulable_Can_MainFunction_BusOff_Return(void);
#else
#define SchM_Schedulable_Can_MainFunction_BusOff_Return() ((void)(0))
#endif /* SchM_Schedulable_Can_MainFunction_BusOff_Return */

#if defined(SchM_Schedulable_Can_MainFunction_BusOff_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Can_MainFunction_BusOff_Start
#endif
#if defined(SchM_Schedulable_Can_MainFunction_BusOff_Start)
#undef SchM_Schedulable_Can_MainFunction_BusOff_Start
extern void SchM_Schedulable_Can_MainFunction_BusOff_Start(void);
#else
#define SchM_Schedulable_Can_MainFunction_BusOff_Start() ((void)(0))
#endif /* SchM_Schedulable_Can_MainFunction_BusOff_Start */

#if defined(SchM_Schedulable_Can_MainFunction_Mode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Can_MainFunction_Mode_Return
#endif
#if defined(SchM_Schedulable_Can_MainFunction_Mode_Return)
#undef SchM_Schedulable_Can_MainFunction_Mode_Return
extern void SchM_Schedulable_Can_MainFunction_Mode_Return(void);
#else
#define SchM_Schedulable_Can_MainFunction_Mode_Return() ((void)(0))
#endif /* SchM_Schedulable_Can_MainFunction_Mode_Return */

#if defined(SchM_Schedulable_Can_MainFunction_Mode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Can_MainFunction_Mode_Start
#endif
#if defined(SchM_Schedulable_Can_MainFunction_Mode_Start)
#undef SchM_Schedulable_Can_MainFunction_Mode_Start
extern void SchM_Schedulable_Can_MainFunction_Mode_Start(void);
#else
#define SchM_Schedulable_Can_MainFunction_Mode_Start() ((void)(0))
#endif /* SchM_Schedulable_Can_MainFunction_Mode_Start */

#if defined(SchM_Schedulable_Can_MainFunction_Read_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Can_MainFunction_Read_Return
#endif
#if defined(SchM_Schedulable_Can_MainFunction_Read_Return)
#undef SchM_Schedulable_Can_MainFunction_Read_Return
extern void SchM_Schedulable_Can_MainFunction_Read_Return(void);
#else
#define SchM_Schedulable_Can_MainFunction_Read_Return() ((void)(0))
#endif /* SchM_Schedulable_Can_MainFunction_Read_Return */

#if defined(SchM_Schedulable_Can_MainFunction_Read_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Can_MainFunction_Read_Start
#endif
#if defined(SchM_Schedulable_Can_MainFunction_Read_Start)
#undef SchM_Schedulable_Can_MainFunction_Read_Start
extern void SchM_Schedulable_Can_MainFunction_Read_Start(void);
#else
#define SchM_Schedulable_Can_MainFunction_Read_Start() ((void)(0))
#endif /* SchM_Schedulable_Can_MainFunction_Read_Start */

#if defined(SchM_Schedulable_Can_MainFunction_Wakeup_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Can_MainFunction_Wakeup_Return
#endif
#if defined(SchM_Schedulable_Can_MainFunction_Wakeup_Return)
#undef SchM_Schedulable_Can_MainFunction_Wakeup_Return
extern void SchM_Schedulable_Can_MainFunction_Wakeup_Return(void);
#else
#define SchM_Schedulable_Can_MainFunction_Wakeup_Return() ((void)(0))
#endif /* SchM_Schedulable_Can_MainFunction_Wakeup_Return */

#if defined(SchM_Schedulable_Can_MainFunction_Wakeup_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Can_MainFunction_Wakeup_Start
#endif
#if defined(SchM_Schedulable_Can_MainFunction_Wakeup_Start)
#undef SchM_Schedulable_Can_MainFunction_Wakeup_Start
extern void SchM_Schedulable_Can_MainFunction_Wakeup_Start(void);
#else
#define SchM_Schedulable_Can_MainFunction_Wakeup_Start() ((void)(0))
#endif /* SchM_Schedulable_Can_MainFunction_Wakeup_Start */

#if defined(SchM_Schedulable_Can_MainFunction_Write_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Can_MainFunction_Write_Return
#endif
#if defined(SchM_Schedulable_Can_MainFunction_Write_Return)
#undef SchM_Schedulable_Can_MainFunction_Write_Return
extern void SchM_Schedulable_Can_MainFunction_Write_Return(void);
#else
#define SchM_Schedulable_Can_MainFunction_Write_Return() ((void)(0))
#endif /* SchM_Schedulable_Can_MainFunction_Write_Return */

#if defined(SchM_Schedulable_Can_MainFunction_Write_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Can_MainFunction_Write_Start
#endif
#if defined(SchM_Schedulable_Can_MainFunction_Write_Start)
#undef SchM_Schedulable_Can_MainFunction_Write_Start
extern void SchM_Schedulable_Can_MainFunction_Write_Start(void);
#else
#define SchM_Schedulable_Can_MainFunction_Write_Start() ((void)(0))
#endif /* SchM_Schedulable_Can_MainFunction_Write_Start */

#if defined(SchM_Schedulable_Can_SetControllerMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Can_SetControllerMode_Return
#endif
#if defined(SchM_Schedulable_Can_SetControllerMode_Return)
#undef SchM_Schedulable_Can_SetControllerMode_Return
extern void SchM_Schedulable_Can_SetControllerMode_Return(void);
#else
#define SchM_Schedulable_Can_SetControllerMode_Return() ((void)(0))
#endif /* SchM_Schedulable_Can_SetControllerMode_Return */

#if defined(SchM_Schedulable_Can_SetControllerMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Can_SetControllerMode_Start
#endif
#if defined(SchM_Schedulable_Can_SetControllerMode_Start)
#undef SchM_Schedulable_Can_SetControllerMode_Start
extern void SchM_Schedulable_Can_SetControllerMode_Start(void);
#else
#define SchM_Schedulable_Can_SetControllerMode_Start() ((void)(0))
#endif /* SchM_Schedulable_Can_SetControllerMode_Start */

#if defined(SchM_Schedulable_Can_Write_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Can_Write_Return
#endif
#if defined(SchM_Schedulable_Can_Write_Return)
#undef SchM_Schedulable_Can_Write_Return
extern void SchM_Schedulable_Can_Write_Return(void);
#else
#define SchM_Schedulable_Can_Write_Return() ((void)(0))
#endif /* SchM_Schedulable_Can_Write_Return */

#if defined(SchM_Schedulable_Can_Write_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Can_Write_Start
#endif
#if defined(SchM_Schedulable_Can_Write_Start)
#undef SchM_Schedulable_Can_Write_Start
extern void SchM_Schedulable_Can_Write_Start(void);
#else
#define SchM_Schedulable_Can_Write_Start() ((void)(0))
#endif /* SchM_Schedulable_Can_Write_Start */

#if defined(SchM_Schedulable_ComM_BusSM_BusSleepMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_BusSM_BusSleepMode_Return
#endif
#if defined(SchM_Schedulable_ComM_BusSM_BusSleepMode_Return)
#undef SchM_Schedulable_ComM_BusSM_BusSleepMode_Return
extern void SchM_Schedulable_ComM_BusSM_BusSleepMode_Return(void);
#else
#define SchM_Schedulable_ComM_BusSM_BusSleepMode_Return() ((void)(0))
#endif /* SchM_Schedulable_ComM_BusSM_BusSleepMode_Return */

#if defined(SchM_Schedulable_ComM_BusSM_BusSleepMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_BusSM_BusSleepMode_Start
#endif
#if defined(SchM_Schedulable_ComM_BusSM_BusSleepMode_Start)
#undef SchM_Schedulable_ComM_BusSM_BusSleepMode_Start
extern void SchM_Schedulable_ComM_BusSM_BusSleepMode_Start(void);
#else
#define SchM_Schedulable_ComM_BusSM_BusSleepMode_Start() ((void)(0))
#endif /* SchM_Schedulable_ComM_BusSM_BusSleepMode_Start */

#if defined(SchM_Schedulable_ComM_BusSM_ModeIndication_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_BusSM_ModeIndication_Return
#endif
#if defined(SchM_Schedulable_ComM_BusSM_ModeIndication_Return)
#undef SchM_Schedulable_ComM_BusSM_ModeIndication_Return
extern void SchM_Schedulable_ComM_BusSM_ModeIndication_Return(void);
#else
#define SchM_Schedulable_ComM_BusSM_ModeIndication_Return() ((void)(0))
#endif /* SchM_Schedulable_ComM_BusSM_ModeIndication_Return */

#if defined(SchM_Schedulable_ComM_BusSM_ModeIndication_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_BusSM_ModeIndication_Start
#endif
#if defined(SchM_Schedulable_ComM_BusSM_ModeIndication_Start)
#undef SchM_Schedulable_ComM_BusSM_ModeIndication_Start
extern void SchM_Schedulable_ComM_BusSM_ModeIndication_Start(void);
#else
#define SchM_Schedulable_ComM_BusSM_ModeIndication_Start() ((void)(0))
#endif /* SchM_Schedulable_ComM_BusSM_ModeIndication_Start */

#if defined(SchM_Schedulable_ComM_CommunicationAllowed_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_CommunicationAllowed_Return
#endif
#if defined(SchM_Schedulable_ComM_CommunicationAllowed_Return)
#undef SchM_Schedulable_ComM_CommunicationAllowed_Return
extern void SchM_Schedulable_ComM_CommunicationAllowed_Return(void);
#else
#define SchM_Schedulable_ComM_CommunicationAllowed_Return() ((void)(0))
#endif /* SchM_Schedulable_ComM_CommunicationAllowed_Return */

#if defined(SchM_Schedulable_ComM_CommunicationAllowed_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_CommunicationAllowed_Start
#endif
#if defined(SchM_Schedulable_ComM_CommunicationAllowed_Start)
#undef SchM_Schedulable_ComM_CommunicationAllowed_Start
extern void SchM_Schedulable_ComM_CommunicationAllowed_Start(void);
#else
#define SchM_Schedulable_ComM_CommunicationAllowed_Start() ((void)(0))
#endif /* SchM_Schedulable_ComM_CommunicationAllowed_Start */

#if defined(SchM_Schedulable_ComM_DCM_ActiveDiagnostic_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_DCM_ActiveDiagnostic_Return
#endif
#if defined(SchM_Schedulable_ComM_DCM_ActiveDiagnostic_Return)
#undef SchM_Schedulable_ComM_DCM_ActiveDiagnostic_Return
extern void SchM_Schedulable_ComM_DCM_ActiveDiagnostic_Return(void);
#else
#define SchM_Schedulable_ComM_DCM_ActiveDiagnostic_Return() ((void)(0))
#endif /* SchM_Schedulable_ComM_DCM_ActiveDiagnostic_Return */

#if defined(SchM_Schedulable_ComM_DCM_ActiveDiagnostic_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_DCM_ActiveDiagnostic_Start
#endif
#if defined(SchM_Schedulable_ComM_DCM_ActiveDiagnostic_Start)
#undef SchM_Schedulable_ComM_DCM_ActiveDiagnostic_Start
extern void SchM_Schedulable_ComM_DCM_ActiveDiagnostic_Start(void);
#else
#define SchM_Schedulable_ComM_DCM_ActiveDiagnostic_Start() ((void)(0))
#endif /* SchM_Schedulable_ComM_DCM_ActiveDiagnostic_Start */

#if defined(SchM_Schedulable_ComM_DCM_InactiveDiagnostic_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_DCM_InactiveDiagnostic_Return
#endif
#if defined(SchM_Schedulable_ComM_DCM_InactiveDiagnostic_Return)
#undef SchM_Schedulable_ComM_DCM_InactiveDiagnostic_Return
extern void SchM_Schedulable_ComM_DCM_InactiveDiagnostic_Return(void);
#else
#define SchM_Schedulable_ComM_DCM_InactiveDiagnostic_Return() ((void)(0))
#endif /* SchM_Schedulable_ComM_DCM_InactiveDiagnostic_Return */

#if defined(SchM_Schedulable_ComM_DCM_InactiveDiagnostic_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_DCM_InactiveDiagnostic_Start
#endif
#if defined(SchM_Schedulable_ComM_DCM_InactiveDiagnostic_Start)
#undef SchM_Schedulable_ComM_DCM_InactiveDiagnostic_Start
extern void SchM_Schedulable_ComM_DCM_InactiveDiagnostic_Start(void);
#else
#define SchM_Schedulable_ComM_DCM_InactiveDiagnostic_Start() ((void)(0))
#endif /* SchM_Schedulable_ComM_DCM_InactiveDiagnostic_Start */

#if defined(SchM_Schedulable_ComM_DeInit_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_DeInit_Return
#endif
#if defined(SchM_Schedulable_ComM_DeInit_Return)
#undef SchM_Schedulable_ComM_DeInit_Return
extern void SchM_Schedulable_ComM_DeInit_Return(void);
#else
#define SchM_Schedulable_ComM_DeInit_Return() ((void)(0))
#endif /* SchM_Schedulable_ComM_DeInit_Return */

#if defined(SchM_Schedulable_ComM_DeInit_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_DeInit_Start
#endif
#if defined(SchM_Schedulable_ComM_DeInit_Start)
#undef SchM_Schedulable_ComM_DeInit_Start
extern void SchM_Schedulable_ComM_DeInit_Start(void);
#else
#define SchM_Schedulable_ComM_DeInit_Start() ((void)(0))
#endif /* SchM_Schedulable_ComM_DeInit_Start */

#if defined(SchM_Schedulable_ComM_EcuM_WakeUpIndication_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_EcuM_WakeUpIndication_Return
#endif
#if defined(SchM_Schedulable_ComM_EcuM_WakeUpIndication_Return)
#undef SchM_Schedulable_ComM_EcuM_WakeUpIndication_Return
extern void SchM_Schedulable_ComM_EcuM_WakeUpIndication_Return(void);
#else
#define SchM_Schedulable_ComM_EcuM_WakeUpIndication_Return() ((void)(0))
#endif /* SchM_Schedulable_ComM_EcuM_WakeUpIndication_Return */

#if defined(SchM_Schedulable_ComM_EcuM_WakeUpIndication_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_EcuM_WakeUpIndication_Start
#endif
#if defined(SchM_Schedulable_ComM_EcuM_WakeUpIndication_Start)
#undef SchM_Schedulable_ComM_EcuM_WakeUpIndication_Start
extern void SchM_Schedulable_ComM_EcuM_WakeUpIndication_Start(void);
#else
#define SchM_Schedulable_ComM_EcuM_WakeUpIndication_Start() ((void)(0))
#endif /* SchM_Schedulable_ComM_EcuM_WakeUpIndication_Start */

#if defined(SchM_Schedulable_ComM_GetCurrentComMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_GetCurrentComMode_Return
#endif
#if defined(SchM_Schedulable_ComM_GetCurrentComMode_Return)
#undef SchM_Schedulable_ComM_GetCurrentComMode_Return
extern void SchM_Schedulable_ComM_GetCurrentComMode_Return(void);
#else
#define SchM_Schedulable_ComM_GetCurrentComMode_Return() ((void)(0))
#endif /* SchM_Schedulable_ComM_GetCurrentComMode_Return */

#if defined(SchM_Schedulable_ComM_GetCurrentComMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_GetCurrentComMode_Start
#endif
#if defined(SchM_Schedulable_ComM_GetCurrentComMode_Start)
#undef SchM_Schedulable_ComM_GetCurrentComMode_Start
extern void SchM_Schedulable_ComM_GetCurrentComMode_Start(void);
#else
#define SchM_Schedulable_ComM_GetCurrentComMode_Start() ((void)(0))
#endif /* SchM_Schedulable_ComM_GetCurrentComMode_Start */

#if defined(SchM_Schedulable_ComM_GetMaxComMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_GetMaxComMode_Return
#endif
#if defined(SchM_Schedulable_ComM_GetMaxComMode_Return)
#undef SchM_Schedulable_ComM_GetMaxComMode_Return
extern void SchM_Schedulable_ComM_GetMaxComMode_Return(void);
#else
#define SchM_Schedulable_ComM_GetMaxComMode_Return() ((void)(0))
#endif /* SchM_Schedulable_ComM_GetMaxComMode_Return */

#if defined(SchM_Schedulable_ComM_GetMaxComMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_GetMaxComMode_Start
#endif
#if defined(SchM_Schedulable_ComM_GetMaxComMode_Start)
#undef SchM_Schedulable_ComM_GetMaxComMode_Start
extern void SchM_Schedulable_ComM_GetMaxComMode_Start(void);
#else
#define SchM_Schedulable_ComM_GetMaxComMode_Start() ((void)(0))
#endif /* SchM_Schedulable_ComM_GetMaxComMode_Start */

#if defined(SchM_Schedulable_ComM_GetRequestedComMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_GetRequestedComMode_Return
#endif
#if defined(SchM_Schedulable_ComM_GetRequestedComMode_Return)
#undef SchM_Schedulable_ComM_GetRequestedComMode_Return
extern void SchM_Schedulable_ComM_GetRequestedComMode_Return(void);
#else
#define SchM_Schedulable_ComM_GetRequestedComMode_Return() ((void)(0))
#endif /* SchM_Schedulable_ComM_GetRequestedComMode_Return */

#if defined(SchM_Schedulable_ComM_GetRequestedComMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_GetRequestedComMode_Start
#endif
#if defined(SchM_Schedulable_ComM_GetRequestedComMode_Start)
#undef SchM_Schedulable_ComM_GetRequestedComMode_Start
extern void SchM_Schedulable_ComM_GetRequestedComMode_Start(void);
#else
#define SchM_Schedulable_ComM_GetRequestedComMode_Start() ((void)(0))
#endif /* SchM_Schedulable_ComM_GetRequestedComMode_Start */

#if defined(SchM_Schedulable_ComM_GetStatus_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_GetStatus_Return
#endif
#if defined(SchM_Schedulable_ComM_GetStatus_Return)
#undef SchM_Schedulable_ComM_GetStatus_Return
extern void SchM_Schedulable_ComM_GetStatus_Return(void);
#else
#define SchM_Schedulable_ComM_GetStatus_Return() ((void)(0))
#endif /* SchM_Schedulable_ComM_GetStatus_Return */

#if defined(SchM_Schedulable_ComM_GetStatus_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_GetStatus_Start
#endif
#if defined(SchM_Schedulable_ComM_GetStatus_Start)
#undef SchM_Schedulable_ComM_GetStatus_Start
extern void SchM_Schedulable_ComM_GetStatus_Start(void);
#else
#define SchM_Schedulable_ComM_GetStatus_Start() ((void)(0))
#endif /* SchM_Schedulable_ComM_GetStatus_Start */

#if defined(SchM_Schedulable_ComM_GetVersionInfo_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_GetVersionInfo_Return
#endif
#if defined(SchM_Schedulable_ComM_GetVersionInfo_Return)
#undef SchM_Schedulable_ComM_GetVersionInfo_Return
extern void SchM_Schedulable_ComM_GetVersionInfo_Return(void);
#else
#define SchM_Schedulable_ComM_GetVersionInfo_Return() ((void)(0))
#endif /* SchM_Schedulable_ComM_GetVersionInfo_Return */

#if defined(SchM_Schedulable_ComM_GetVersionInfo_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_GetVersionInfo_Start
#endif
#if defined(SchM_Schedulable_ComM_GetVersionInfo_Start)
#undef SchM_Schedulable_ComM_GetVersionInfo_Start
extern void SchM_Schedulable_ComM_GetVersionInfo_Start(void);
#else
#define SchM_Schedulable_ComM_GetVersionInfo_Start() ((void)(0))
#endif /* SchM_Schedulable_ComM_GetVersionInfo_Start */

#if defined(SchM_Schedulable_ComM_Init_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_Init_Return
#endif
#if defined(SchM_Schedulable_ComM_Init_Return)
#undef SchM_Schedulable_ComM_Init_Return
extern void SchM_Schedulable_ComM_Init_Return(void);
#else
#define SchM_Schedulable_ComM_Init_Return() ((void)(0))
#endif /* SchM_Schedulable_ComM_Init_Return */

#if defined(SchM_Schedulable_ComM_Init_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_Init_Start
#endif
#if defined(SchM_Schedulable_ComM_Init_Start)
#undef SchM_Schedulable_ComM_Init_Start
extern void SchM_Schedulable_ComM_Init_Start(void);
#else
#define SchM_Schedulable_ComM_Init_Start() ((void)(0))
#endif /* SchM_Schedulable_ComM_Init_Start */

#if defined(SchM_Schedulable_ComM_MainFunction_ComMChannel_FD_CAN_1_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_MainFunction_ComMChannel_FD_CAN_1_Return
#endif
#if defined(SchM_Schedulable_ComM_MainFunction_ComMChannel_FD_CAN_1_Return)
#undef SchM_Schedulable_ComM_MainFunction_ComMChannel_FD_CAN_1_Return
extern void SchM_Schedulable_ComM_MainFunction_ComMChannel_FD_CAN_1_Return(void);
#else
#define SchM_Schedulable_ComM_MainFunction_ComMChannel_FD_CAN_1_Return() ((void)(0))
#endif /* SchM_Schedulable_ComM_MainFunction_ComMChannel_FD_CAN_1_Return */

#if defined(SchM_Schedulable_ComM_MainFunction_ComMChannel_FD_CAN_1_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_MainFunction_ComMChannel_FD_CAN_1_Start
#endif
#if defined(SchM_Schedulable_ComM_MainFunction_ComMChannel_FD_CAN_1_Start)
#undef SchM_Schedulable_ComM_MainFunction_ComMChannel_FD_CAN_1_Start
extern void SchM_Schedulable_ComM_MainFunction_ComMChannel_FD_CAN_1_Start(void);
#else
#define SchM_Schedulable_ComM_MainFunction_ComMChannel_FD_CAN_1_Start() ((void)(0))
#endif /* SchM_Schedulable_ComM_MainFunction_ComMChannel_FD_CAN_1_Start */

#if defined(SchM_Schedulable_ComM_Nm_BusSleepMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_Nm_BusSleepMode_Return
#endif
#if defined(SchM_Schedulable_ComM_Nm_BusSleepMode_Return)
#undef SchM_Schedulable_ComM_Nm_BusSleepMode_Return
extern void SchM_Schedulable_ComM_Nm_BusSleepMode_Return(void);
#else
#define SchM_Schedulable_ComM_Nm_BusSleepMode_Return() ((void)(0))
#endif /* SchM_Schedulable_ComM_Nm_BusSleepMode_Return */

#if defined(SchM_Schedulable_ComM_Nm_BusSleepMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_Nm_BusSleepMode_Start
#endif
#if defined(SchM_Schedulable_ComM_Nm_BusSleepMode_Start)
#undef SchM_Schedulable_ComM_Nm_BusSleepMode_Start
extern void SchM_Schedulable_ComM_Nm_BusSleepMode_Start(void);
#else
#define SchM_Schedulable_ComM_Nm_BusSleepMode_Start() ((void)(0))
#endif /* SchM_Schedulable_ComM_Nm_BusSleepMode_Start */

#if defined(SchM_Schedulable_ComM_Nm_NetworkMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_Nm_NetworkMode_Return
#endif
#if defined(SchM_Schedulable_ComM_Nm_NetworkMode_Return)
#undef SchM_Schedulable_ComM_Nm_NetworkMode_Return
extern void SchM_Schedulable_ComM_Nm_NetworkMode_Return(void);
#else
#define SchM_Schedulable_ComM_Nm_NetworkMode_Return() ((void)(0))
#endif /* SchM_Schedulable_ComM_Nm_NetworkMode_Return */

#if defined(SchM_Schedulable_ComM_Nm_NetworkMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_Nm_NetworkMode_Start
#endif
#if defined(SchM_Schedulable_ComM_Nm_NetworkMode_Start)
#undef SchM_Schedulable_ComM_Nm_NetworkMode_Start
extern void SchM_Schedulable_ComM_Nm_NetworkMode_Start(void);
#else
#define SchM_Schedulable_ComM_Nm_NetworkMode_Start() ((void)(0))
#endif /* SchM_Schedulable_ComM_Nm_NetworkMode_Start */

#if defined(SchM_Schedulable_ComM_Nm_NetworkStartIndication_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_Nm_NetworkStartIndication_Return
#endif
#if defined(SchM_Schedulable_ComM_Nm_NetworkStartIndication_Return)
#undef SchM_Schedulable_ComM_Nm_NetworkStartIndication_Return
extern void SchM_Schedulable_ComM_Nm_NetworkStartIndication_Return(void);
#else
#define SchM_Schedulable_ComM_Nm_NetworkStartIndication_Return() ((void)(0))
#endif /* SchM_Schedulable_ComM_Nm_NetworkStartIndication_Return */

#if defined(SchM_Schedulable_ComM_Nm_NetworkStartIndication_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_Nm_NetworkStartIndication_Start
#endif
#if defined(SchM_Schedulable_ComM_Nm_NetworkStartIndication_Start)
#undef SchM_Schedulable_ComM_Nm_NetworkStartIndication_Start
extern void SchM_Schedulable_ComM_Nm_NetworkStartIndication_Start(void);
#else
#define SchM_Schedulable_ComM_Nm_NetworkStartIndication_Start() ((void)(0))
#endif /* SchM_Schedulable_ComM_Nm_NetworkStartIndication_Start */

#if defined(SchM_Schedulable_ComM_Nm_PrepareBusSleepMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_Nm_PrepareBusSleepMode_Return
#endif
#if defined(SchM_Schedulable_ComM_Nm_PrepareBusSleepMode_Return)
#undef SchM_Schedulable_ComM_Nm_PrepareBusSleepMode_Return
extern void SchM_Schedulable_ComM_Nm_PrepareBusSleepMode_Return(void);
#else
#define SchM_Schedulable_ComM_Nm_PrepareBusSleepMode_Return() ((void)(0))
#endif /* SchM_Schedulable_ComM_Nm_PrepareBusSleepMode_Return */

#if defined(SchM_Schedulable_ComM_Nm_PrepareBusSleepMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_Nm_PrepareBusSleepMode_Start
#endif
#if defined(SchM_Schedulable_ComM_Nm_PrepareBusSleepMode_Start)
#undef SchM_Schedulable_ComM_Nm_PrepareBusSleepMode_Start
extern void SchM_Schedulable_ComM_Nm_PrepareBusSleepMode_Start(void);
#else
#define SchM_Schedulable_ComM_Nm_PrepareBusSleepMode_Start() ((void)(0))
#endif /* SchM_Schedulable_ComM_Nm_PrepareBusSleepMode_Start */

#if defined(SchM_Schedulable_ComM_Nm_RestartIndication_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_Nm_RestartIndication_Return
#endif
#if defined(SchM_Schedulable_ComM_Nm_RestartIndication_Return)
#undef SchM_Schedulable_ComM_Nm_RestartIndication_Return
extern void SchM_Schedulable_ComM_Nm_RestartIndication_Return(void);
#else
#define SchM_Schedulable_ComM_Nm_RestartIndication_Return() ((void)(0))
#endif /* SchM_Schedulable_ComM_Nm_RestartIndication_Return */

#if defined(SchM_Schedulable_ComM_Nm_RestartIndication_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_Nm_RestartIndication_Start
#endif
#if defined(SchM_Schedulable_ComM_Nm_RestartIndication_Start)
#undef SchM_Schedulable_ComM_Nm_RestartIndication_Start
extern void SchM_Schedulable_ComM_Nm_RestartIndication_Start(void);
#else
#define SchM_Schedulable_ComM_Nm_RestartIndication_Start() ((void)(0))
#endif /* SchM_Schedulable_ComM_Nm_RestartIndication_Start */

#if defined(SchM_Schedulable_ComM_RequestComMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_RequestComMode_Return
#endif
#if defined(SchM_Schedulable_ComM_RequestComMode_Return)
#undef SchM_Schedulable_ComM_RequestComMode_Return
extern void SchM_Schedulable_ComM_RequestComMode_Return(void);
#else
#define SchM_Schedulable_ComM_RequestComMode_Return() ((void)(0))
#endif /* SchM_Schedulable_ComM_RequestComMode_Return */

#if defined(SchM_Schedulable_ComM_RequestComMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_ComM_RequestComMode_Start
#endif
#if defined(SchM_Schedulable_ComM_RequestComMode_Start)
#undef SchM_Schedulable_ComM_RequestComMode_Start
extern void SchM_Schedulable_ComM_RequestComMode_Start(void);
#else
#define SchM_Schedulable_ComM_RequestComMode_Start() ((void)(0))
#endif /* SchM_Schedulable_ComM_RequestComMode_Start */

#if defined(SchM_Schedulable_Crypto_76_HaeModule_HaeCryptoLib_MainFunction_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Crypto_76_HaeModule_HaeCryptoLib_MainFunction_Return
#endif
#if defined(SchM_Schedulable_Crypto_76_HaeModule_HaeCryptoLib_MainFunction_Return)
#undef SchM_Schedulable_Crypto_76_HaeModule_HaeCryptoLib_MainFunction_Return
extern void SchM_Schedulable_Crypto_76_HaeModule_HaeCryptoLib_MainFunction_Return(void);
#else
#define SchM_Schedulable_Crypto_76_HaeModule_HaeCryptoLib_MainFunction_Return() ((void)(0))
#endif /* SchM_Schedulable_Crypto_76_HaeModule_HaeCryptoLib_MainFunction_Return */

#if defined(SchM_Schedulable_Crypto_76_HaeModule_HaeCryptoLib_MainFunction_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Crypto_76_HaeModule_HaeCryptoLib_MainFunction_Start
#endif
#if defined(SchM_Schedulable_Crypto_76_HaeModule_HaeCryptoLib_MainFunction_Start)
#undef SchM_Schedulable_Crypto_76_HaeModule_HaeCryptoLib_MainFunction_Start
extern void SchM_Schedulable_Crypto_76_HaeModule_HaeCryptoLib_MainFunction_Start(void);
#else
#define SchM_Schedulable_Crypto_76_HaeModule_HaeCryptoLib_MainFunction_Start() ((void)(0))
#endif /* SchM_Schedulable_Crypto_76_HaeModule_HaeCryptoLib_MainFunction_Start */

#if defined(SchM_Schedulable_Crypto_76_HaeModule_HaeHsm_MainFunction_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Crypto_76_HaeModule_HaeHsm_MainFunction_Return
#endif
#if defined(SchM_Schedulable_Crypto_76_HaeModule_HaeHsm_MainFunction_Return)
#undef SchM_Schedulable_Crypto_76_HaeModule_HaeHsm_MainFunction_Return
extern void SchM_Schedulable_Crypto_76_HaeModule_HaeHsm_MainFunction_Return(void);
#else
#define SchM_Schedulable_Crypto_76_HaeModule_HaeHsm_MainFunction_Return() ((void)(0))
#endif /* SchM_Schedulable_Crypto_76_HaeModule_HaeHsm_MainFunction_Return */

#if defined(SchM_Schedulable_Crypto_76_HaeModule_HaeHsm_MainFunction_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Crypto_76_HaeModule_HaeHsm_MainFunction_Start
#endif
#if defined(SchM_Schedulable_Crypto_76_HaeModule_HaeHsm_MainFunction_Start)
#undef SchM_Schedulable_Crypto_76_HaeModule_HaeHsm_MainFunction_Start
extern void SchM_Schedulable_Crypto_76_HaeModule_HaeHsm_MainFunction_Start(void);
#else
#define SchM_Schedulable_Crypto_76_HaeModule_HaeHsm_MainFunction_Start() ((void)(0))
#endif /* SchM_Schedulable_Crypto_76_HaeModule_HaeHsm_MainFunction_Start */

#if defined(SchM_Schedulable_Csm_AEADDecrypt_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_AEADDecrypt_Return
#endif
#if defined(SchM_Schedulable_Csm_AEADDecrypt_Return)
#undef SchM_Schedulable_Csm_AEADDecrypt_Return
extern void SchM_Schedulable_Csm_AEADDecrypt_Return(void);
#else
#define SchM_Schedulable_Csm_AEADDecrypt_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_AEADDecrypt_Return */

#if defined(SchM_Schedulable_Csm_AEADDecrypt_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_AEADDecrypt_Start
#endif
#if defined(SchM_Schedulable_Csm_AEADDecrypt_Start)
#undef SchM_Schedulable_Csm_AEADDecrypt_Start
extern void SchM_Schedulable_Csm_AEADDecrypt_Start(void);
#else
#define SchM_Schedulable_Csm_AEADDecrypt_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_AEADDecrypt_Start */

#if defined(SchM_Schedulable_Csm_AEADEncrypt_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_AEADEncrypt_Return
#endif
#if defined(SchM_Schedulable_Csm_AEADEncrypt_Return)
#undef SchM_Schedulable_Csm_AEADEncrypt_Return
extern void SchM_Schedulable_Csm_AEADEncrypt_Return(void);
#else
#define SchM_Schedulable_Csm_AEADEncrypt_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_AEADEncrypt_Return */

#if defined(SchM_Schedulable_Csm_AEADEncrypt_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_AEADEncrypt_Start
#endif
#if defined(SchM_Schedulable_Csm_AEADEncrypt_Start)
#undef SchM_Schedulable_Csm_AEADEncrypt_Start
extern void SchM_Schedulable_Csm_AEADEncrypt_Start(void);
#else
#define SchM_Schedulable_Csm_AEADEncrypt_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_AEADEncrypt_Start */

#if defined(SchM_Schedulable_Csm_ApplicationCallbackNotification_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_ApplicationCallbackNotification_Return
#endif
#if defined(SchM_Schedulable_Csm_ApplicationCallbackNotification_Return)
#undef SchM_Schedulable_Csm_ApplicationCallbackNotification_Return
extern void SchM_Schedulable_Csm_ApplicationCallbackNotification_Return(void);
#else
#define SchM_Schedulable_Csm_ApplicationCallbackNotification_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_ApplicationCallbackNotification_Return */

#if defined(SchM_Schedulable_Csm_ApplicationCallbackNotification_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_ApplicationCallbackNotification_Start
#endif
#if defined(SchM_Schedulable_Csm_ApplicationCallbackNotification_Start)
#undef SchM_Schedulable_Csm_ApplicationCallbackNotification_Start
extern void SchM_Schedulable_Csm_ApplicationCallbackNotification_Start(void);
#else
#define SchM_Schedulable_Csm_ApplicationCallbackNotification_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_ApplicationCallbackNotification_Start */

#if defined(SchM_Schedulable_Csm_CallbackNotification_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_CallbackNotification_Return
#endif
#if defined(SchM_Schedulable_Csm_CallbackNotification_Return)
#undef SchM_Schedulable_Csm_CallbackNotification_Return
extern void SchM_Schedulable_Csm_CallbackNotification_Return(void);
#else
#define SchM_Schedulable_Csm_CallbackNotification_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_CallbackNotification_Return */

#if defined(SchM_Schedulable_Csm_CallbackNotification_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_CallbackNotification_Start
#endif
#if defined(SchM_Schedulable_Csm_CallbackNotification_Start)
#undef SchM_Schedulable_Csm_CallbackNotification_Start
extern void SchM_Schedulable_Csm_CallbackNotification_Start(void);
#else
#define SchM_Schedulable_Csm_CallbackNotification_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_CallbackNotification_Start */

#if defined(SchM_Schedulable_Csm_CancelJob_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_CancelJob_Return
#endif
#if defined(SchM_Schedulable_Csm_CancelJob_Return)
#undef SchM_Schedulable_Csm_CancelJob_Return
extern void SchM_Schedulable_Csm_CancelJob_Return(void);
#else
#define SchM_Schedulable_Csm_CancelJob_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_CancelJob_Return */

#if defined(SchM_Schedulable_Csm_CancelJob_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_CancelJob_Start
#endif
#if defined(SchM_Schedulable_Csm_CancelJob_Start)
#undef SchM_Schedulable_Csm_CancelJob_Start
extern void SchM_Schedulable_Csm_CancelJob_Start(void);
#else
#define SchM_Schedulable_Csm_CancelJob_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_CancelJob_Start */

#if defined(SchM_Schedulable_Csm_Decrypt_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_Decrypt_Return
#endif
#if defined(SchM_Schedulable_Csm_Decrypt_Return)
#undef SchM_Schedulable_Csm_Decrypt_Return
extern void SchM_Schedulable_Csm_Decrypt_Return(void);
#else
#define SchM_Schedulable_Csm_Decrypt_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_Decrypt_Return */

#if defined(SchM_Schedulable_Csm_Decrypt_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_Decrypt_Start
#endif
#if defined(SchM_Schedulable_Csm_Decrypt_Start)
#undef SchM_Schedulable_Csm_Decrypt_Start
extern void SchM_Schedulable_Csm_Decrypt_Start(void);
#else
#define SchM_Schedulable_Csm_Decrypt_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_Decrypt_Start */

#if defined(SchM_Schedulable_Csm_Encrypt_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_Encrypt_Return
#endif
#if defined(SchM_Schedulable_Csm_Encrypt_Return)
#undef SchM_Schedulable_Csm_Encrypt_Return
extern void SchM_Schedulable_Csm_Encrypt_Return(void);
#else
#define SchM_Schedulable_Csm_Encrypt_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_Encrypt_Return */

#if defined(SchM_Schedulable_Csm_Encrypt_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_Encrypt_Start
#endif
#if defined(SchM_Schedulable_Csm_Encrypt_Start)
#undef SchM_Schedulable_Csm_Encrypt_Start
extern void SchM_Schedulable_Csm_Encrypt_Start(void);
#else
#define SchM_Schedulable_Csm_Encrypt_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_Encrypt_Start */

#if defined(SchM_Schedulable_Csm_GetVersionInfo_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_GetVersionInfo_Return
#endif
#if defined(SchM_Schedulable_Csm_GetVersionInfo_Return)
#undef SchM_Schedulable_Csm_GetVersionInfo_Return
extern void SchM_Schedulable_Csm_GetVersionInfo_Return(void);
#else
#define SchM_Schedulable_Csm_GetVersionInfo_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_GetVersionInfo_Return */

#if defined(SchM_Schedulable_Csm_GetVersionInfo_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_GetVersionInfo_Start
#endif
#if defined(SchM_Schedulable_Csm_GetVersionInfo_Start)
#undef SchM_Schedulable_Csm_GetVersionInfo_Start
extern void SchM_Schedulable_Csm_GetVersionInfo_Start(void);
#else
#define SchM_Schedulable_Csm_GetVersionInfo_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_GetVersionInfo_Start */

#if defined(SchM_Schedulable_Csm_Hash_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_Hash_Return
#endif
#if defined(SchM_Schedulable_Csm_Hash_Return)
#undef SchM_Schedulable_Csm_Hash_Return
extern void SchM_Schedulable_Csm_Hash_Return(void);
#else
#define SchM_Schedulable_Csm_Hash_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_Hash_Return */

#if defined(SchM_Schedulable_Csm_Hash_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_Hash_Start
#endif
#if defined(SchM_Schedulable_Csm_Hash_Start)
#undef SchM_Schedulable_Csm_Hash_Start
extern void SchM_Schedulable_Csm_Hash_Start(void);
#else
#define SchM_Schedulable_Csm_Hash_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_Hash_Start */

#if defined(SchM_Schedulable_Csm_Init_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_Init_Return
#endif
#if defined(SchM_Schedulable_Csm_Init_Return)
#undef SchM_Schedulable_Csm_Init_Return
extern void SchM_Schedulable_Csm_Init_Return(void);
#else
#define SchM_Schedulable_Csm_Init_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_Init_Return */

#if defined(SchM_Schedulable_Csm_Init_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_Init_Start
#endif
#if defined(SchM_Schedulable_Csm_Init_Start)
#undef SchM_Schedulable_Csm_Init_Start
extern void SchM_Schedulable_Csm_Init_Start(void);
#else
#define SchM_Schedulable_Csm_Init_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_Init_Start */

#if defined(SchM_Schedulable_Csm_JobKeyDerive_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_JobKeyDerive_Return
#endif
#if defined(SchM_Schedulable_Csm_JobKeyDerive_Return)
#undef SchM_Schedulable_Csm_JobKeyDerive_Return
extern void SchM_Schedulable_Csm_JobKeyDerive_Return(void);
#else
#define SchM_Schedulable_Csm_JobKeyDerive_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_JobKeyDerive_Return */

#if defined(SchM_Schedulable_Csm_JobKeyDerive_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_JobKeyDerive_Start
#endif
#if defined(SchM_Schedulable_Csm_JobKeyDerive_Start)
#undef SchM_Schedulable_Csm_JobKeyDerive_Start
extern void SchM_Schedulable_Csm_JobKeyDerive_Start(void);
#else
#define SchM_Schedulable_Csm_JobKeyDerive_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_JobKeyDerive_Start */

#if defined(SchM_Schedulable_Csm_JobKeyExchangeCalcPubVal_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_JobKeyExchangeCalcPubVal_Return
#endif
#if defined(SchM_Schedulable_Csm_JobKeyExchangeCalcPubVal_Return)
#undef SchM_Schedulable_Csm_JobKeyExchangeCalcPubVal_Return
extern void SchM_Schedulable_Csm_JobKeyExchangeCalcPubVal_Return(void);
#else
#define SchM_Schedulable_Csm_JobKeyExchangeCalcPubVal_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_JobKeyExchangeCalcPubVal_Return */

#if defined(SchM_Schedulable_Csm_JobKeyExchangeCalcPubVal_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_JobKeyExchangeCalcPubVal_Start
#endif
#if defined(SchM_Schedulable_Csm_JobKeyExchangeCalcPubVal_Start)
#undef SchM_Schedulable_Csm_JobKeyExchangeCalcPubVal_Start
extern void SchM_Schedulable_Csm_JobKeyExchangeCalcPubVal_Start(void);
#else
#define SchM_Schedulable_Csm_JobKeyExchangeCalcPubVal_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_JobKeyExchangeCalcPubVal_Start */

#if defined(SchM_Schedulable_Csm_JobKeyExchangeCalcSecret_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_JobKeyExchangeCalcSecret_Return
#endif
#if defined(SchM_Schedulable_Csm_JobKeyExchangeCalcSecret_Return)
#undef SchM_Schedulable_Csm_JobKeyExchangeCalcSecret_Return
extern void SchM_Schedulable_Csm_JobKeyExchangeCalcSecret_Return(void);
#else
#define SchM_Schedulable_Csm_JobKeyExchangeCalcSecret_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_JobKeyExchangeCalcSecret_Return */

#if defined(SchM_Schedulable_Csm_JobKeyExchangeCalcSecret_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_JobKeyExchangeCalcSecret_Start
#endif
#if defined(SchM_Schedulable_Csm_JobKeyExchangeCalcSecret_Start)
#undef SchM_Schedulable_Csm_JobKeyExchangeCalcSecret_Start
extern void SchM_Schedulable_Csm_JobKeyExchangeCalcSecret_Start(void);
#else
#define SchM_Schedulable_Csm_JobKeyExchangeCalcSecret_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_JobKeyExchangeCalcSecret_Start */

#if defined(SchM_Schedulable_Csm_JobKeyGenerate_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_JobKeyGenerate_Return
#endif
#if defined(SchM_Schedulable_Csm_JobKeyGenerate_Return)
#undef SchM_Schedulable_Csm_JobKeyGenerate_Return
extern void SchM_Schedulable_Csm_JobKeyGenerate_Return(void);
#else
#define SchM_Schedulable_Csm_JobKeyGenerate_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_JobKeyGenerate_Return */

#if defined(SchM_Schedulable_Csm_JobKeyGenerate_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_JobKeyGenerate_Start
#endif
#if defined(SchM_Schedulable_Csm_JobKeyGenerate_Start)
#undef SchM_Schedulable_Csm_JobKeyGenerate_Start
extern void SchM_Schedulable_Csm_JobKeyGenerate_Start(void);
#else
#define SchM_Schedulable_Csm_JobKeyGenerate_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_JobKeyGenerate_Start */

#if defined(SchM_Schedulable_Csm_JobKeySetValid_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_JobKeySetValid_Return
#endif
#if defined(SchM_Schedulable_Csm_JobKeySetValid_Return)
#undef SchM_Schedulable_Csm_JobKeySetValid_Return
extern void SchM_Schedulable_Csm_JobKeySetValid_Return(void);
#else
#define SchM_Schedulable_Csm_JobKeySetValid_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_JobKeySetValid_Return */

#if defined(SchM_Schedulable_Csm_JobKeySetValid_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_JobKeySetValid_Start
#endif
#if defined(SchM_Schedulable_Csm_JobKeySetValid_Start)
#undef SchM_Schedulable_Csm_JobKeySetValid_Start
extern void SchM_Schedulable_Csm_JobKeySetValid_Start(void);
#else
#define SchM_Schedulable_Csm_JobKeySetValid_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_JobKeySetValid_Start */

#if defined(SchM_Schedulable_Csm_JobRandomSeed_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_JobRandomSeed_Return
#endif
#if defined(SchM_Schedulable_Csm_JobRandomSeed_Return)
#undef SchM_Schedulable_Csm_JobRandomSeed_Return
extern void SchM_Schedulable_Csm_JobRandomSeed_Return(void);
#else
#define SchM_Schedulable_Csm_JobRandomSeed_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_JobRandomSeed_Return */

#if defined(SchM_Schedulable_Csm_JobRandomSeed_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_JobRandomSeed_Start
#endif
#if defined(SchM_Schedulable_Csm_JobRandomSeed_Start)
#undef SchM_Schedulable_Csm_JobRandomSeed_Start
extern void SchM_Schedulable_Csm_JobRandomSeed_Start(void);
#else
#define SchM_Schedulable_Csm_JobRandomSeed_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_JobRandomSeed_Start */

#if defined(SchM_Schedulable_Csm_KeyCopy_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_KeyCopy_Return
#endif
#if defined(SchM_Schedulable_Csm_KeyCopy_Return)
#undef SchM_Schedulable_Csm_KeyCopy_Return
extern void SchM_Schedulable_Csm_KeyCopy_Return(void);
#else
#define SchM_Schedulable_Csm_KeyCopy_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_KeyCopy_Return */

#if defined(SchM_Schedulable_Csm_KeyCopy_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_KeyCopy_Start
#endif
#if defined(SchM_Schedulable_Csm_KeyCopy_Start)
#undef SchM_Schedulable_Csm_KeyCopy_Start
extern void SchM_Schedulable_Csm_KeyCopy_Start(void);
#else
#define SchM_Schedulable_Csm_KeyCopy_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_KeyCopy_Start */

#if defined(SchM_Schedulable_Csm_KeyDerive_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_KeyDerive_Return
#endif
#if defined(SchM_Schedulable_Csm_KeyDerive_Return)
#undef SchM_Schedulable_Csm_KeyDerive_Return
extern void SchM_Schedulable_Csm_KeyDerive_Return(void);
#else
#define SchM_Schedulable_Csm_KeyDerive_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_KeyDerive_Return */

#if defined(SchM_Schedulable_Csm_KeyDerive_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_KeyDerive_Start
#endif
#if defined(SchM_Schedulable_Csm_KeyDerive_Start)
#undef SchM_Schedulable_Csm_KeyDerive_Start
extern void SchM_Schedulable_Csm_KeyDerive_Start(void);
#else
#define SchM_Schedulable_Csm_KeyDerive_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_KeyDerive_Start */

#if defined(SchM_Schedulable_Csm_KeyElementCopyPartial_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_KeyElementCopyPartial_Return
#endif
#if defined(SchM_Schedulable_Csm_KeyElementCopyPartial_Return)
#undef SchM_Schedulable_Csm_KeyElementCopyPartial_Return
extern void SchM_Schedulable_Csm_KeyElementCopyPartial_Return(void);
#else
#define SchM_Schedulable_Csm_KeyElementCopyPartial_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_KeyElementCopyPartial_Return */

#if defined(SchM_Schedulable_Csm_KeyElementCopyPartial_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_KeyElementCopyPartial_Start
#endif
#if defined(SchM_Schedulable_Csm_KeyElementCopyPartial_Start)
#undef SchM_Schedulable_Csm_KeyElementCopyPartial_Start
extern void SchM_Schedulable_Csm_KeyElementCopyPartial_Start(void);
#else
#define SchM_Schedulable_Csm_KeyElementCopyPartial_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_KeyElementCopyPartial_Start */

#if defined(SchM_Schedulable_Csm_KeyElementCopy_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_KeyElementCopy_Return
#endif
#if defined(SchM_Schedulable_Csm_KeyElementCopy_Return)
#undef SchM_Schedulable_Csm_KeyElementCopy_Return
extern void SchM_Schedulable_Csm_KeyElementCopy_Return(void);
#else
#define SchM_Schedulable_Csm_KeyElementCopy_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_KeyElementCopy_Return */

#if defined(SchM_Schedulable_Csm_KeyElementCopy_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_KeyElementCopy_Start
#endif
#if defined(SchM_Schedulable_Csm_KeyElementCopy_Start)
#undef SchM_Schedulable_Csm_KeyElementCopy_Start
extern void SchM_Schedulable_Csm_KeyElementCopy_Start(void);
#else
#define SchM_Schedulable_Csm_KeyElementCopy_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_KeyElementCopy_Start */

#if defined(SchM_Schedulable_Csm_KeyElementGet_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_KeyElementGet_Return
#endif
#if defined(SchM_Schedulable_Csm_KeyElementGet_Return)
#undef SchM_Schedulable_Csm_KeyElementGet_Return
extern void SchM_Schedulable_Csm_KeyElementGet_Return(void);
#else
#define SchM_Schedulable_Csm_KeyElementGet_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_KeyElementGet_Return */

#if defined(SchM_Schedulable_Csm_KeyElementGet_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_KeyElementGet_Start
#endif
#if defined(SchM_Schedulable_Csm_KeyElementGet_Start)
#undef SchM_Schedulable_Csm_KeyElementGet_Start
extern void SchM_Schedulable_Csm_KeyElementGet_Start(void);
#else
#define SchM_Schedulable_Csm_KeyElementGet_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_KeyElementGet_Start */

#if defined(SchM_Schedulable_Csm_KeyElementSet_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_KeyElementSet_Return
#endif
#if defined(SchM_Schedulable_Csm_KeyElementSet_Return)
#undef SchM_Schedulable_Csm_KeyElementSet_Return
extern void SchM_Schedulable_Csm_KeyElementSet_Return(void);
#else
#define SchM_Schedulable_Csm_KeyElementSet_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_KeyElementSet_Return */

#if defined(SchM_Schedulable_Csm_KeyElementSet_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_KeyElementSet_Start
#endif
#if defined(SchM_Schedulable_Csm_KeyElementSet_Start)
#undef SchM_Schedulable_Csm_KeyElementSet_Start
extern void SchM_Schedulable_Csm_KeyElementSet_Start(void);
#else
#define SchM_Schedulable_Csm_KeyElementSet_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_KeyElementSet_Start */

#if defined(SchM_Schedulable_Csm_KeyExchangeCalcPubVal_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_KeyExchangeCalcPubVal_Return
#endif
#if defined(SchM_Schedulable_Csm_KeyExchangeCalcPubVal_Return)
#undef SchM_Schedulable_Csm_KeyExchangeCalcPubVal_Return
extern void SchM_Schedulable_Csm_KeyExchangeCalcPubVal_Return(void);
#else
#define SchM_Schedulable_Csm_KeyExchangeCalcPubVal_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_KeyExchangeCalcPubVal_Return */

#if defined(SchM_Schedulable_Csm_KeyExchangeCalcPubVal_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_KeyExchangeCalcPubVal_Start
#endif
#if defined(SchM_Schedulable_Csm_KeyExchangeCalcPubVal_Start)
#undef SchM_Schedulable_Csm_KeyExchangeCalcPubVal_Start
extern void SchM_Schedulable_Csm_KeyExchangeCalcPubVal_Start(void);
#else
#define SchM_Schedulable_Csm_KeyExchangeCalcPubVal_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_KeyExchangeCalcPubVal_Start */

#if defined(SchM_Schedulable_Csm_KeyExchangeCalcSecret_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_KeyExchangeCalcSecret_Return
#endif
#if defined(SchM_Schedulable_Csm_KeyExchangeCalcSecret_Return)
#undef SchM_Schedulable_Csm_KeyExchangeCalcSecret_Return
extern void SchM_Schedulable_Csm_KeyExchangeCalcSecret_Return(void);
#else
#define SchM_Schedulable_Csm_KeyExchangeCalcSecret_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_KeyExchangeCalcSecret_Return */

#if defined(SchM_Schedulable_Csm_KeyExchangeCalcSecret_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_KeyExchangeCalcSecret_Start
#endif
#if defined(SchM_Schedulable_Csm_KeyExchangeCalcSecret_Start)
#undef SchM_Schedulable_Csm_KeyExchangeCalcSecret_Start
extern void SchM_Schedulable_Csm_KeyExchangeCalcSecret_Start(void);
#else
#define SchM_Schedulable_Csm_KeyExchangeCalcSecret_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_KeyExchangeCalcSecret_Start */

#if defined(SchM_Schedulable_Csm_KeyGenerate_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_KeyGenerate_Return
#endif
#if defined(SchM_Schedulable_Csm_KeyGenerate_Return)
#undef SchM_Schedulable_Csm_KeyGenerate_Return
extern void SchM_Schedulable_Csm_KeyGenerate_Return(void);
#else
#define SchM_Schedulable_Csm_KeyGenerate_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_KeyGenerate_Return */

#if defined(SchM_Schedulable_Csm_KeyGenerate_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_KeyGenerate_Start
#endif
#if defined(SchM_Schedulable_Csm_KeyGenerate_Start)
#undef SchM_Schedulable_Csm_KeyGenerate_Start
extern void SchM_Schedulable_Csm_KeyGenerate_Start(void);
#else
#define SchM_Schedulable_Csm_KeyGenerate_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_KeyGenerate_Start */

#if defined(SchM_Schedulable_Csm_KeySetValid_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_KeySetValid_Return
#endif
#if defined(SchM_Schedulable_Csm_KeySetValid_Return)
#undef SchM_Schedulable_Csm_KeySetValid_Return
extern void SchM_Schedulable_Csm_KeySetValid_Return(void);
#else
#define SchM_Schedulable_Csm_KeySetValid_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_KeySetValid_Return */

#if defined(SchM_Schedulable_Csm_KeySetValid_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_KeySetValid_Start
#endif
#if defined(SchM_Schedulable_Csm_KeySetValid_Start)
#undef SchM_Schedulable_Csm_KeySetValid_Start
extern void SchM_Schedulable_Csm_KeySetValid_Start(void);
#else
#define SchM_Schedulable_Csm_KeySetValid_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_KeySetValid_Start */

#if defined(SchM_Schedulable_Csm_MacGenerate_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_MacGenerate_Return
#endif
#if defined(SchM_Schedulable_Csm_MacGenerate_Return)
#undef SchM_Schedulable_Csm_MacGenerate_Return
extern void SchM_Schedulable_Csm_MacGenerate_Return(void);
#else
#define SchM_Schedulable_Csm_MacGenerate_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_MacGenerate_Return */

#if defined(SchM_Schedulable_Csm_MacGenerate_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_MacGenerate_Start
#endif
#if defined(SchM_Schedulable_Csm_MacGenerate_Start)
#undef SchM_Schedulable_Csm_MacGenerate_Start
extern void SchM_Schedulable_Csm_MacGenerate_Start(void);
#else
#define SchM_Schedulable_Csm_MacGenerate_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_MacGenerate_Start */

#if defined(SchM_Schedulable_Csm_MacVerify_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_MacVerify_Return
#endif
#if defined(SchM_Schedulable_Csm_MacVerify_Return)
#undef SchM_Schedulable_Csm_MacVerify_Return
extern void SchM_Schedulable_Csm_MacVerify_Return(void);
#else
#define SchM_Schedulable_Csm_MacVerify_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_MacVerify_Return */

#if defined(SchM_Schedulable_Csm_MacVerify_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_MacVerify_Start
#endif
#if defined(SchM_Schedulable_Csm_MacVerify_Start)
#undef SchM_Schedulable_Csm_MacVerify_Start
extern void SchM_Schedulable_Csm_MacVerify_Start(void);
#else
#define SchM_Schedulable_Csm_MacVerify_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_MacVerify_Start */

#if defined(SchM_Schedulable_Csm_MainFunction_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_MainFunction_Return
#endif
#if defined(SchM_Schedulable_Csm_MainFunction_Return)
#undef SchM_Schedulable_Csm_MainFunction_Return
extern void SchM_Schedulable_Csm_MainFunction_Return(void);
#else
#define SchM_Schedulable_Csm_MainFunction_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_MainFunction_Return */

#if defined(SchM_Schedulable_Csm_MainFunction_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_MainFunction_Start
#endif
#if defined(SchM_Schedulable_Csm_MainFunction_Start)
#undef SchM_Schedulable_Csm_MainFunction_Start
extern void SchM_Schedulable_Csm_MainFunction_Start(void);
#else
#define SchM_Schedulable_Csm_MainFunction_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_MainFunction_Start */

#if defined(SchM_Schedulable_Csm_RandomGenerate_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_RandomGenerate_Return
#endif
#if defined(SchM_Schedulable_Csm_RandomGenerate_Return)
#undef SchM_Schedulable_Csm_RandomGenerate_Return
extern void SchM_Schedulable_Csm_RandomGenerate_Return(void);
#else
#define SchM_Schedulable_Csm_RandomGenerate_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_RandomGenerate_Return */

#if defined(SchM_Schedulable_Csm_RandomGenerate_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_RandomGenerate_Start
#endif
#if defined(SchM_Schedulable_Csm_RandomGenerate_Start)
#undef SchM_Schedulable_Csm_RandomGenerate_Start
extern void SchM_Schedulable_Csm_RandomGenerate_Start(void);
#else
#define SchM_Schedulable_Csm_RandomGenerate_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_RandomGenerate_Start */

#if defined(SchM_Schedulable_Csm_RandomSeed_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_RandomSeed_Return
#endif
#if defined(SchM_Schedulable_Csm_RandomSeed_Return)
#undef SchM_Schedulable_Csm_RandomSeed_Return
extern void SchM_Schedulable_Csm_RandomSeed_Return(void);
#else
#define SchM_Schedulable_Csm_RandomSeed_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_RandomSeed_Return */

#if defined(SchM_Schedulable_Csm_RandomSeed_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_RandomSeed_Start
#endif
#if defined(SchM_Schedulable_Csm_RandomSeed_Start)
#undef SchM_Schedulable_Csm_RandomSeed_Start
extern void SchM_Schedulable_Csm_RandomSeed_Start(void);
#else
#define SchM_Schedulable_Csm_RandomSeed_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_RandomSeed_Start */

#if defined(SchM_Schedulable_Csm_SignatureGenerate_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_SignatureGenerate_Return
#endif
#if defined(SchM_Schedulable_Csm_SignatureGenerate_Return)
#undef SchM_Schedulable_Csm_SignatureGenerate_Return
extern void SchM_Schedulable_Csm_SignatureGenerate_Return(void);
#else
#define SchM_Schedulable_Csm_SignatureGenerate_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_SignatureGenerate_Return */

#if defined(SchM_Schedulable_Csm_SignatureGenerate_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_SignatureGenerate_Start
#endif
#if defined(SchM_Schedulable_Csm_SignatureGenerate_Start)
#undef SchM_Schedulable_Csm_SignatureGenerate_Start
extern void SchM_Schedulable_Csm_SignatureGenerate_Start(void);
#else
#define SchM_Schedulable_Csm_SignatureGenerate_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_SignatureGenerate_Start */

#if defined(SchM_Schedulable_Csm_SignatureVerify_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_SignatureVerify_Return
#endif
#if defined(SchM_Schedulable_Csm_SignatureVerify_Return)
#undef SchM_Schedulable_Csm_SignatureVerify_Return
extern void SchM_Schedulable_Csm_SignatureVerify_Return(void);
#else
#define SchM_Schedulable_Csm_SignatureVerify_Return() ((void)(0))
#endif /* SchM_Schedulable_Csm_SignatureVerify_Return */

#if defined(SchM_Schedulable_Csm_SignatureVerify_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Csm_SignatureVerify_Start
#endif
#if defined(SchM_Schedulable_Csm_SignatureVerify_Start)
#undef SchM_Schedulable_Csm_SignatureVerify_Start
extern void SchM_Schedulable_Csm_SignatureVerify_Start(void);
#else
#define SchM_Schedulable_Csm_SignatureVerify_Start() ((void)(0))
#endif /* SchM_Schedulable_Csm_SignatureVerify_Start */

#if defined(SchM_Schedulable_Dcm_MainFunction_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Dcm_MainFunction_Return
#endif
#if defined(SchM_Schedulable_Dcm_MainFunction_Return)
#undef SchM_Schedulable_Dcm_MainFunction_Return
extern void SchM_Schedulable_Dcm_MainFunction_Return(void);
#else
#define SchM_Schedulable_Dcm_MainFunction_Return() ((void)(0))
#endif /* SchM_Schedulable_Dcm_MainFunction_Return */

#if defined(SchM_Schedulable_Dcm_MainFunction_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Dcm_MainFunction_Start
#endif
#if defined(SchM_Schedulable_Dcm_MainFunction_Start)
#undef SchM_Schedulable_Dcm_MainFunction_Start
extern void SchM_Schedulable_Dcm_MainFunction_Start(void);
#else
#define SchM_Schedulable_Dcm_MainFunction_Start() ((void)(0))
#endif /* SchM_Schedulable_Dcm_MainFunction_Start */

#if defined(SchM_Schedulable_Det_ReportError_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Det_ReportError_Return
#endif
#if defined(SchM_Schedulable_Det_ReportError_Return)
#undef SchM_Schedulable_Det_ReportError_Return
extern void SchM_Schedulable_Det_ReportError_Return(void);
#else
#define SchM_Schedulable_Det_ReportError_Return() ((void)(0))
#endif /* SchM_Schedulable_Det_ReportError_Return */

#if defined(SchM_Schedulable_Det_ReportError_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Det_ReportError_Start
#endif
#if defined(SchM_Schedulable_Det_ReportError_Start)
#undef SchM_Schedulable_Det_ReportError_Start
extern void SchM_Schedulable_Det_ReportError_Start(void);
#else
#define SchM_Schedulable_Det_ReportError_Start() ((void)(0))
#endif /* SchM_Schedulable_Det_ReportError_Start */

#if defined(SchM_Schedulable_Det_ReportRuntimeError_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Det_ReportRuntimeError_Return
#endif
#if defined(SchM_Schedulable_Det_ReportRuntimeError_Return)
#undef SchM_Schedulable_Det_ReportRuntimeError_Return
extern void SchM_Schedulable_Det_ReportRuntimeError_Return(void);
#else
#define SchM_Schedulable_Det_ReportRuntimeError_Return() ((void)(0))
#endif /* SchM_Schedulable_Det_ReportRuntimeError_Return */

#if defined(SchM_Schedulable_Det_ReportRuntimeError_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Det_ReportRuntimeError_Start
#endif
#if defined(SchM_Schedulable_Det_ReportRuntimeError_Start)
#undef SchM_Schedulable_Det_ReportRuntimeError_Start
extern void SchM_Schedulable_Det_ReportRuntimeError_Start(void);
#else
#define SchM_Schedulable_Det_ReportRuntimeError_Start() ((void)(0))
#endif /* SchM_Schedulable_Det_ReportRuntimeError_Start */

#if defined(SchM_Schedulable_Det_ReportTransientFault_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Det_ReportTransientFault_Return
#endif
#if defined(SchM_Schedulable_Det_ReportTransientFault_Return)
#undef SchM_Schedulable_Det_ReportTransientFault_Return
extern void SchM_Schedulable_Det_ReportTransientFault_Return(void);
#else
#define SchM_Schedulable_Det_ReportTransientFault_Return() ((void)(0))
#endif /* SchM_Schedulable_Det_ReportTransientFault_Return */

#if defined(SchM_Schedulable_Det_ReportTransientFault_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Det_ReportTransientFault_Start
#endif
#if defined(SchM_Schedulable_Det_ReportTransientFault_Start)
#undef SchM_Schedulable_Det_ReportTransientFault_Start
extern void SchM_Schedulable_Det_ReportTransientFault_Start(void);
#else
#define SchM_Schedulable_Det_ReportTransientFault_Start() ((void)(0))
#endif /* SchM_Schedulable_Det_ReportTransientFault_Start */

#if defined(SchM_Schedulable_Dio_FlipChannel_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Dio_FlipChannel_Return
#endif
#if defined(SchM_Schedulable_Dio_FlipChannel_Return)
#undef SchM_Schedulable_Dio_FlipChannel_Return
extern void SchM_Schedulable_Dio_FlipChannel_Return(void);
#else
#define SchM_Schedulable_Dio_FlipChannel_Return() ((void)(0))
#endif /* SchM_Schedulable_Dio_FlipChannel_Return */

#if defined(SchM_Schedulable_Dio_FlipChannel_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Dio_FlipChannel_Start
#endif
#if defined(SchM_Schedulable_Dio_FlipChannel_Start)
#undef SchM_Schedulable_Dio_FlipChannel_Start
extern void SchM_Schedulable_Dio_FlipChannel_Start(void);
#else
#define SchM_Schedulable_Dio_FlipChannel_Start() ((void)(0))
#endif /* SchM_Schedulable_Dio_FlipChannel_Start */

#if defined(SchM_Schedulable_Dio_GetVersionInfo_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Dio_GetVersionInfo_Return
#endif
#if defined(SchM_Schedulable_Dio_GetVersionInfo_Return)
#undef SchM_Schedulable_Dio_GetVersionInfo_Return
extern void SchM_Schedulable_Dio_GetVersionInfo_Return(void);
#else
#define SchM_Schedulable_Dio_GetVersionInfo_Return() ((void)(0))
#endif /* SchM_Schedulable_Dio_GetVersionInfo_Return */

#if defined(SchM_Schedulable_Dio_GetVersionInfo_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Dio_GetVersionInfo_Start
#endif
#if defined(SchM_Schedulable_Dio_GetVersionInfo_Start)
#undef SchM_Schedulable_Dio_GetVersionInfo_Start
extern void SchM_Schedulable_Dio_GetVersionInfo_Start(void);
#else
#define SchM_Schedulable_Dio_GetVersionInfo_Start() ((void)(0))
#endif /* SchM_Schedulable_Dio_GetVersionInfo_Start */

#if defined(SchM_Schedulable_Dio_MaskedWritePort_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Dio_MaskedWritePort_Return
#endif
#if defined(SchM_Schedulable_Dio_MaskedWritePort_Return)
#undef SchM_Schedulable_Dio_MaskedWritePort_Return
extern void SchM_Schedulable_Dio_MaskedWritePort_Return(void);
#else
#define SchM_Schedulable_Dio_MaskedWritePort_Return() ((void)(0))
#endif /* SchM_Schedulable_Dio_MaskedWritePort_Return */

#if defined(SchM_Schedulable_Dio_MaskedWritePort_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Dio_MaskedWritePort_Start
#endif
#if defined(SchM_Schedulable_Dio_MaskedWritePort_Start)
#undef SchM_Schedulable_Dio_MaskedWritePort_Start
extern void SchM_Schedulable_Dio_MaskedWritePort_Start(void);
#else
#define SchM_Schedulable_Dio_MaskedWritePort_Start() ((void)(0))
#endif /* SchM_Schedulable_Dio_MaskedWritePort_Start */

#if defined(SchM_Schedulable_Dio_ReadChannelGroup_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Dio_ReadChannelGroup_Return
#endif
#if defined(SchM_Schedulable_Dio_ReadChannelGroup_Return)
#undef SchM_Schedulable_Dio_ReadChannelGroup_Return
extern void SchM_Schedulable_Dio_ReadChannelGroup_Return(void);
#else
#define SchM_Schedulable_Dio_ReadChannelGroup_Return() ((void)(0))
#endif /* SchM_Schedulable_Dio_ReadChannelGroup_Return */

#if defined(SchM_Schedulable_Dio_ReadChannelGroup_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Dio_ReadChannelGroup_Start
#endif
#if defined(SchM_Schedulable_Dio_ReadChannelGroup_Start)
#undef SchM_Schedulable_Dio_ReadChannelGroup_Start
extern void SchM_Schedulable_Dio_ReadChannelGroup_Start(void);
#else
#define SchM_Schedulable_Dio_ReadChannelGroup_Start() ((void)(0))
#endif /* SchM_Schedulable_Dio_ReadChannelGroup_Start */

#if defined(SchM_Schedulable_Dio_ReadChannel_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Dio_ReadChannel_Return
#endif
#if defined(SchM_Schedulable_Dio_ReadChannel_Return)
#undef SchM_Schedulable_Dio_ReadChannel_Return
extern void SchM_Schedulable_Dio_ReadChannel_Return(void);
#else
#define SchM_Schedulable_Dio_ReadChannel_Return() ((void)(0))
#endif /* SchM_Schedulable_Dio_ReadChannel_Return */

#if defined(SchM_Schedulable_Dio_ReadChannel_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Dio_ReadChannel_Start
#endif
#if defined(SchM_Schedulable_Dio_ReadChannel_Start)
#undef SchM_Schedulable_Dio_ReadChannel_Start
extern void SchM_Schedulable_Dio_ReadChannel_Start(void);
#else
#define SchM_Schedulable_Dio_ReadChannel_Start() ((void)(0))
#endif /* SchM_Schedulable_Dio_ReadChannel_Start */

#if defined(SchM_Schedulable_Dio_ReadPort_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Dio_ReadPort_Return
#endif
#if defined(SchM_Schedulable_Dio_ReadPort_Return)
#undef SchM_Schedulable_Dio_ReadPort_Return
extern void SchM_Schedulable_Dio_ReadPort_Return(void);
#else
#define SchM_Schedulable_Dio_ReadPort_Return() ((void)(0))
#endif /* SchM_Schedulable_Dio_ReadPort_Return */

#if defined(SchM_Schedulable_Dio_ReadPort_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Dio_ReadPort_Start
#endif
#if defined(SchM_Schedulable_Dio_ReadPort_Start)
#undef SchM_Schedulable_Dio_ReadPort_Start
extern void SchM_Schedulable_Dio_ReadPort_Start(void);
#else
#define SchM_Schedulable_Dio_ReadPort_Start() ((void)(0))
#endif /* SchM_Schedulable_Dio_ReadPort_Start */

#if defined(SchM_Schedulable_Dio_WriteChannelGroup_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Dio_WriteChannelGroup_Return
#endif
#if defined(SchM_Schedulable_Dio_WriteChannelGroup_Return)
#undef SchM_Schedulable_Dio_WriteChannelGroup_Return
extern void SchM_Schedulable_Dio_WriteChannelGroup_Return(void);
#else
#define SchM_Schedulable_Dio_WriteChannelGroup_Return() ((void)(0))
#endif /* SchM_Schedulable_Dio_WriteChannelGroup_Return */

#if defined(SchM_Schedulable_Dio_WriteChannelGroup_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Dio_WriteChannelGroup_Start
#endif
#if defined(SchM_Schedulable_Dio_WriteChannelGroup_Start)
#undef SchM_Schedulable_Dio_WriteChannelGroup_Start
extern void SchM_Schedulable_Dio_WriteChannelGroup_Start(void);
#else
#define SchM_Schedulable_Dio_WriteChannelGroup_Start() ((void)(0))
#endif /* SchM_Schedulable_Dio_WriteChannelGroup_Start */

#if defined(SchM_Schedulable_Dio_WriteChannel_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Dio_WriteChannel_Return
#endif
#if defined(SchM_Schedulable_Dio_WriteChannel_Return)
#undef SchM_Schedulable_Dio_WriteChannel_Return
extern void SchM_Schedulable_Dio_WriteChannel_Return(void);
#else
#define SchM_Schedulable_Dio_WriteChannel_Return() ((void)(0))
#endif /* SchM_Schedulable_Dio_WriteChannel_Return */

#if defined(SchM_Schedulable_Dio_WriteChannel_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Dio_WriteChannel_Start
#endif
#if defined(SchM_Schedulable_Dio_WriteChannel_Start)
#undef SchM_Schedulable_Dio_WriteChannel_Start
extern void SchM_Schedulable_Dio_WriteChannel_Start(void);
#else
#define SchM_Schedulable_Dio_WriteChannel_Start() ((void)(0))
#endif /* SchM_Schedulable_Dio_WriteChannel_Start */

#if defined(SchM_Schedulable_Dio_WritePort_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Dio_WritePort_Return
#endif
#if defined(SchM_Schedulable_Dio_WritePort_Return)
#undef SchM_Schedulable_Dio_WritePort_Return
extern void SchM_Schedulable_Dio_WritePort_Return(void);
#else
#define SchM_Schedulable_Dio_WritePort_Return() ((void)(0))
#endif /* SchM_Schedulable_Dio_WritePort_Return */

#if defined(SchM_Schedulable_Dio_WritePort_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Dio_WritePort_Start
#endif
#if defined(SchM_Schedulable_Dio_WritePort_Start)
#undef SchM_Schedulable_Dio_WritePort_Start
extern void SchM_Schedulable_Dio_WritePort_Start(void);
#else
#define SchM_Schedulable_Dio_WritePort_Start() ((void)(0))
#endif /* SchM_Schedulable_Dio_WritePort_Start */

#if defined(SchM_Schedulable_EcuM_MainFunction_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_EcuM_MainFunction_Return
#endif
#if defined(SchM_Schedulable_EcuM_MainFunction_Return)
#undef SchM_Schedulable_EcuM_MainFunction_Return
extern void SchM_Schedulable_EcuM_MainFunction_Return(void);
#else
#define SchM_Schedulable_EcuM_MainFunction_Return() ((void)(0))
#endif /* SchM_Schedulable_EcuM_MainFunction_Return */

#if defined(SchM_Schedulable_EcuM_MainFunction_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_EcuM_MainFunction_Start
#endif
#if defined(SchM_Schedulable_EcuM_MainFunction_Start)
#undef SchM_Schedulable_EcuM_MainFunction_Start
extern void SchM_Schedulable_EcuM_MainFunction_Start(void);
#else
#define SchM_Schedulable_EcuM_MainFunction_Start() ((void)(0))
#endif /* SchM_Schedulable_EcuM_MainFunction_Start */

#if defined(SchM_Schedulable_Fota_MainFunction_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Fota_MainFunction_Return
#endif
#if defined(SchM_Schedulable_Fota_MainFunction_Return)
#undef SchM_Schedulable_Fota_MainFunction_Return
extern void SchM_Schedulable_Fota_MainFunction_Return(void);
#else
#define SchM_Schedulable_Fota_MainFunction_Return() ((void)(0))
#endif /* SchM_Schedulable_Fota_MainFunction_Return */

#if defined(SchM_Schedulable_Fota_MainFunction_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Fota_MainFunction_Start
#endif
#if defined(SchM_Schedulable_Fota_MainFunction_Start)
#undef SchM_Schedulable_Fota_MainFunction_Start
extern void SchM_Schedulable_Fota_MainFunction_Start(void);
#else
#define SchM_Schedulable_Fota_MainFunction_Start() ((void)(0))
#endif /* SchM_Schedulable_Fota_MainFunction_Start */

#if defined(SchM_Schedulable_Gpt_CheckChannelStatus_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_CheckChannelStatus_Return
#endif
#if defined(SchM_Schedulable_Gpt_CheckChannelStatus_Return)
#undef SchM_Schedulable_Gpt_CheckChannelStatus_Return
extern void SchM_Schedulable_Gpt_CheckChannelStatus_Return(void);
#else
#define SchM_Schedulable_Gpt_CheckChannelStatus_Return() ((void)(0))
#endif /* SchM_Schedulable_Gpt_CheckChannelStatus_Return */

#if defined(SchM_Schedulable_Gpt_CheckChannelStatus_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_CheckChannelStatus_Start
#endif
#if defined(SchM_Schedulable_Gpt_CheckChannelStatus_Start)
#undef SchM_Schedulable_Gpt_CheckChannelStatus_Start
extern void SchM_Schedulable_Gpt_CheckChannelStatus_Start(void);
#else
#define SchM_Schedulable_Gpt_CheckChannelStatus_Start() ((void)(0))
#endif /* SchM_Schedulable_Gpt_CheckChannelStatus_Start */

#if defined(SchM_Schedulable_Gpt_CheckPredefTimerStatus_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_CheckPredefTimerStatus_Return
#endif
#if defined(SchM_Schedulable_Gpt_CheckPredefTimerStatus_Return)
#undef SchM_Schedulable_Gpt_CheckPredefTimerStatus_Return
extern void SchM_Schedulable_Gpt_CheckPredefTimerStatus_Return(void);
#else
#define SchM_Schedulable_Gpt_CheckPredefTimerStatus_Return() ((void)(0))
#endif /* SchM_Schedulable_Gpt_CheckPredefTimerStatus_Return */

#if defined(SchM_Schedulable_Gpt_CheckPredefTimerStatus_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_CheckPredefTimerStatus_Start
#endif
#if defined(SchM_Schedulable_Gpt_CheckPredefTimerStatus_Start)
#undef SchM_Schedulable_Gpt_CheckPredefTimerStatus_Start
extern void SchM_Schedulable_Gpt_CheckPredefTimerStatus_Start(void);
#else
#define SchM_Schedulable_Gpt_CheckPredefTimerStatus_Start() ((void)(0))
#endif /* SchM_Schedulable_Gpt_CheckPredefTimerStatus_Start */

#if defined(SchM_Schedulable_Gpt_CheckWakeup_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_CheckWakeup_Return
#endif
#if defined(SchM_Schedulable_Gpt_CheckWakeup_Return)
#undef SchM_Schedulable_Gpt_CheckWakeup_Return
extern void SchM_Schedulable_Gpt_CheckWakeup_Return(void);
#else
#define SchM_Schedulable_Gpt_CheckWakeup_Return() ((void)(0))
#endif /* SchM_Schedulable_Gpt_CheckWakeup_Return */

#if defined(SchM_Schedulable_Gpt_CheckWakeup_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_CheckWakeup_Start
#endif
#if defined(SchM_Schedulable_Gpt_CheckWakeup_Start)
#undef SchM_Schedulable_Gpt_CheckWakeup_Start
extern void SchM_Schedulable_Gpt_CheckWakeup_Start(void);
#else
#define SchM_Schedulable_Gpt_CheckWakeup_Start() ((void)(0))
#endif /* SchM_Schedulable_Gpt_CheckWakeup_Start */

#if defined(SchM_Schedulable_Gpt_DeInit_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_DeInit_Return
#endif
#if defined(SchM_Schedulable_Gpt_DeInit_Return)
#undef SchM_Schedulable_Gpt_DeInit_Return
extern void SchM_Schedulable_Gpt_DeInit_Return(void);
#else
#define SchM_Schedulable_Gpt_DeInit_Return() ((void)(0))
#endif /* SchM_Schedulable_Gpt_DeInit_Return */

#if defined(SchM_Schedulable_Gpt_DeInit_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_DeInit_Start
#endif
#if defined(SchM_Schedulable_Gpt_DeInit_Start)
#undef SchM_Schedulable_Gpt_DeInit_Start
extern void SchM_Schedulable_Gpt_DeInit_Start(void);
#else
#define SchM_Schedulable_Gpt_DeInit_Start() ((void)(0))
#endif /* SchM_Schedulable_Gpt_DeInit_Start */

#if defined(SchM_Schedulable_Gpt_DisableNotification_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_DisableNotification_Return
#endif
#if defined(SchM_Schedulable_Gpt_DisableNotification_Return)
#undef SchM_Schedulable_Gpt_DisableNotification_Return
extern void SchM_Schedulable_Gpt_DisableNotification_Return(void);
#else
#define SchM_Schedulable_Gpt_DisableNotification_Return() ((void)(0))
#endif /* SchM_Schedulable_Gpt_DisableNotification_Return */

#if defined(SchM_Schedulable_Gpt_DisableNotification_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_DisableNotification_Start
#endif
#if defined(SchM_Schedulable_Gpt_DisableNotification_Start)
#undef SchM_Schedulable_Gpt_DisableNotification_Start
extern void SchM_Schedulable_Gpt_DisableNotification_Start(void);
#else
#define SchM_Schedulable_Gpt_DisableNotification_Start() ((void)(0))
#endif /* SchM_Schedulable_Gpt_DisableNotification_Start */

#if defined(SchM_Schedulable_Gpt_DisableWakeup_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_DisableWakeup_Return
#endif
#if defined(SchM_Schedulable_Gpt_DisableWakeup_Return)
#undef SchM_Schedulable_Gpt_DisableWakeup_Return
extern void SchM_Schedulable_Gpt_DisableWakeup_Return(void);
#else
#define SchM_Schedulable_Gpt_DisableWakeup_Return() ((void)(0))
#endif /* SchM_Schedulable_Gpt_DisableWakeup_Return */

#if defined(SchM_Schedulable_Gpt_DisableWakeup_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_DisableWakeup_Start
#endif
#if defined(SchM_Schedulable_Gpt_DisableWakeup_Start)
#undef SchM_Schedulable_Gpt_DisableWakeup_Start
extern void SchM_Schedulable_Gpt_DisableWakeup_Start(void);
#else
#define SchM_Schedulable_Gpt_DisableWakeup_Start() ((void)(0))
#endif /* SchM_Schedulable_Gpt_DisableWakeup_Start */

#if defined(SchM_Schedulable_Gpt_EnableNotification_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_EnableNotification_Return
#endif
#if defined(SchM_Schedulable_Gpt_EnableNotification_Return)
#undef SchM_Schedulable_Gpt_EnableNotification_Return
extern void SchM_Schedulable_Gpt_EnableNotification_Return(void);
#else
#define SchM_Schedulable_Gpt_EnableNotification_Return() ((void)(0))
#endif /* SchM_Schedulable_Gpt_EnableNotification_Return */

#if defined(SchM_Schedulable_Gpt_EnableNotification_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_EnableNotification_Start
#endif
#if defined(SchM_Schedulable_Gpt_EnableNotification_Start)
#undef SchM_Schedulable_Gpt_EnableNotification_Start
extern void SchM_Schedulable_Gpt_EnableNotification_Start(void);
#else
#define SchM_Schedulable_Gpt_EnableNotification_Start() ((void)(0))
#endif /* SchM_Schedulable_Gpt_EnableNotification_Start */

#if defined(SchM_Schedulable_Gpt_EnableWakeup_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_EnableWakeup_Return
#endif
#if defined(SchM_Schedulable_Gpt_EnableWakeup_Return)
#undef SchM_Schedulable_Gpt_EnableWakeup_Return
extern void SchM_Schedulable_Gpt_EnableWakeup_Return(void);
#else
#define SchM_Schedulable_Gpt_EnableWakeup_Return() ((void)(0))
#endif /* SchM_Schedulable_Gpt_EnableWakeup_Return */

#if defined(SchM_Schedulable_Gpt_EnableWakeup_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_EnableWakeup_Start
#endif
#if defined(SchM_Schedulable_Gpt_EnableWakeup_Start)
#undef SchM_Schedulable_Gpt_EnableWakeup_Start
extern void SchM_Schedulable_Gpt_EnableWakeup_Start(void);
#else
#define SchM_Schedulable_Gpt_EnableWakeup_Start() ((void)(0))
#endif /* SchM_Schedulable_Gpt_EnableWakeup_Start */

#if defined(SchM_Schedulable_Gpt_GPT_Isr_Vector_442_Cat1_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_GPT_Isr_Vector_442_Cat1_Return
#endif
#if defined(SchM_Schedulable_Gpt_GPT_Isr_Vector_442_Cat1_Return)
#undef SchM_Schedulable_Gpt_GPT_Isr_Vector_442_Cat1_Return
extern void SchM_Schedulable_Gpt_GPT_Isr_Vector_442_Cat1_Return(void);
#else
#define SchM_Schedulable_Gpt_GPT_Isr_Vector_442_Cat1_Return() ((void)(0))
#endif /* SchM_Schedulable_Gpt_GPT_Isr_Vector_442_Cat1_Return */

#if defined(SchM_Schedulable_Gpt_GPT_Isr_Vector_442_Cat1_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_GPT_Isr_Vector_442_Cat1_Start
#endif
#if defined(SchM_Schedulable_Gpt_GPT_Isr_Vector_442_Cat1_Start)
#undef SchM_Schedulable_Gpt_GPT_Isr_Vector_442_Cat1_Start
extern void SchM_Schedulable_Gpt_GPT_Isr_Vector_442_Cat1_Start(void);
#else
#define SchM_Schedulable_Gpt_GPT_Isr_Vector_442_Cat1_Start() ((void)(0))
#endif /* SchM_Schedulable_Gpt_GPT_Isr_Vector_442_Cat1_Start */

#if defined(SchM_Schedulable_Gpt_GPT_Isr_Vector_442_Cat2_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_GPT_Isr_Vector_442_Cat2_Return
#endif
#if defined(SchM_Schedulable_Gpt_GPT_Isr_Vector_442_Cat2_Return)
#undef SchM_Schedulable_Gpt_GPT_Isr_Vector_442_Cat2_Return
extern void SchM_Schedulable_Gpt_GPT_Isr_Vector_442_Cat2_Return(void);
#else
#define SchM_Schedulable_Gpt_GPT_Isr_Vector_442_Cat2_Return() ((void)(0))
#endif /* SchM_Schedulable_Gpt_GPT_Isr_Vector_442_Cat2_Return */

#if defined(SchM_Schedulable_Gpt_GPT_Isr_Vector_442_Cat2_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_GPT_Isr_Vector_442_Cat2_Start
#endif
#if defined(SchM_Schedulable_Gpt_GPT_Isr_Vector_442_Cat2_Start)
#undef SchM_Schedulable_Gpt_GPT_Isr_Vector_442_Cat2_Start
extern void SchM_Schedulable_Gpt_GPT_Isr_Vector_442_Cat2_Start(void);
#else
#define SchM_Schedulable_Gpt_GPT_Isr_Vector_442_Cat2_Start() ((void)(0))
#endif /* SchM_Schedulable_Gpt_GPT_Isr_Vector_442_Cat2_Start */

#if defined(SchM_Schedulable_Gpt_GPT_Isr_Vector_445_Cat1_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_GPT_Isr_Vector_445_Cat1_Return
#endif
#if defined(SchM_Schedulable_Gpt_GPT_Isr_Vector_445_Cat1_Return)
#undef SchM_Schedulable_Gpt_GPT_Isr_Vector_445_Cat1_Return
extern void SchM_Schedulable_Gpt_GPT_Isr_Vector_445_Cat1_Return(void);
#else
#define SchM_Schedulable_Gpt_GPT_Isr_Vector_445_Cat1_Return() ((void)(0))
#endif /* SchM_Schedulable_Gpt_GPT_Isr_Vector_445_Cat1_Return */

#if defined(SchM_Schedulable_Gpt_GPT_Isr_Vector_445_Cat1_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_GPT_Isr_Vector_445_Cat1_Start
#endif
#if defined(SchM_Schedulable_Gpt_GPT_Isr_Vector_445_Cat1_Start)
#undef SchM_Schedulable_Gpt_GPT_Isr_Vector_445_Cat1_Start
extern void SchM_Schedulable_Gpt_GPT_Isr_Vector_445_Cat1_Start(void);
#else
#define SchM_Schedulable_Gpt_GPT_Isr_Vector_445_Cat1_Start() ((void)(0))
#endif /* SchM_Schedulable_Gpt_GPT_Isr_Vector_445_Cat1_Start */

#if defined(SchM_Schedulable_Gpt_GPT_Isr_Vector_445_Cat2_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_GPT_Isr_Vector_445_Cat2_Return
#endif
#if defined(SchM_Schedulable_Gpt_GPT_Isr_Vector_445_Cat2_Return)
#undef SchM_Schedulable_Gpt_GPT_Isr_Vector_445_Cat2_Return
extern void SchM_Schedulable_Gpt_GPT_Isr_Vector_445_Cat2_Return(void);
#else
#define SchM_Schedulable_Gpt_GPT_Isr_Vector_445_Cat2_Return() ((void)(0))
#endif /* SchM_Schedulable_Gpt_GPT_Isr_Vector_445_Cat2_Return */

#if defined(SchM_Schedulable_Gpt_GPT_Isr_Vector_445_Cat2_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_GPT_Isr_Vector_445_Cat2_Start
#endif
#if defined(SchM_Schedulable_Gpt_GPT_Isr_Vector_445_Cat2_Start)
#undef SchM_Schedulable_Gpt_GPT_Isr_Vector_445_Cat2_Start
extern void SchM_Schedulable_Gpt_GPT_Isr_Vector_445_Cat2_Start(void);
#else
#define SchM_Schedulable_Gpt_GPT_Isr_Vector_445_Cat2_Start() ((void)(0))
#endif /* SchM_Schedulable_Gpt_GPT_Isr_Vector_445_Cat2_Start */

#if defined(SchM_Schedulable_Gpt_GetPredefTimerValue_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_GetPredefTimerValue_Return
#endif
#if defined(SchM_Schedulable_Gpt_GetPredefTimerValue_Return)
#undef SchM_Schedulable_Gpt_GetPredefTimerValue_Return
extern void SchM_Schedulable_Gpt_GetPredefTimerValue_Return(void);
#else
#define SchM_Schedulable_Gpt_GetPredefTimerValue_Return() ((void)(0))
#endif /* SchM_Schedulable_Gpt_GetPredefTimerValue_Return */

#if defined(SchM_Schedulable_Gpt_GetPredefTimerValue_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_GetPredefTimerValue_Start
#endif
#if defined(SchM_Schedulable_Gpt_GetPredefTimerValue_Start)
#undef SchM_Schedulable_Gpt_GetPredefTimerValue_Start
extern void SchM_Schedulable_Gpt_GetPredefTimerValue_Start(void);
#else
#define SchM_Schedulable_Gpt_GetPredefTimerValue_Start() ((void)(0))
#endif /* SchM_Schedulable_Gpt_GetPredefTimerValue_Start */

#if defined(SchM_Schedulable_Gpt_GetTimeElapsed_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_GetTimeElapsed_Return
#endif
#if defined(SchM_Schedulable_Gpt_GetTimeElapsed_Return)
#undef SchM_Schedulable_Gpt_GetTimeElapsed_Return
extern void SchM_Schedulable_Gpt_GetTimeElapsed_Return(void);
#else
#define SchM_Schedulable_Gpt_GetTimeElapsed_Return() ((void)(0))
#endif /* SchM_Schedulable_Gpt_GetTimeElapsed_Return */

#if defined(SchM_Schedulable_Gpt_GetTimeElapsed_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_GetTimeElapsed_Start
#endif
#if defined(SchM_Schedulable_Gpt_GetTimeElapsed_Start)
#undef SchM_Schedulable_Gpt_GetTimeElapsed_Start
extern void SchM_Schedulable_Gpt_GetTimeElapsed_Start(void);
#else
#define SchM_Schedulable_Gpt_GetTimeElapsed_Start() ((void)(0))
#endif /* SchM_Schedulable_Gpt_GetTimeElapsed_Start */

#if defined(SchM_Schedulable_Gpt_GetTimeRemaining_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_GetTimeRemaining_Return
#endif
#if defined(SchM_Schedulable_Gpt_GetTimeRemaining_Return)
#undef SchM_Schedulable_Gpt_GetTimeRemaining_Return
extern void SchM_Schedulable_Gpt_GetTimeRemaining_Return(void);
#else
#define SchM_Schedulable_Gpt_GetTimeRemaining_Return() ((void)(0))
#endif /* SchM_Schedulable_Gpt_GetTimeRemaining_Return */

#if defined(SchM_Schedulable_Gpt_GetTimeRemaining_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_GetTimeRemaining_Start
#endif
#if defined(SchM_Schedulable_Gpt_GetTimeRemaining_Start)
#undef SchM_Schedulable_Gpt_GetTimeRemaining_Start
extern void SchM_Schedulable_Gpt_GetTimeRemaining_Start(void);
#else
#define SchM_Schedulable_Gpt_GetTimeRemaining_Start() ((void)(0))
#endif /* SchM_Schedulable_Gpt_GetTimeRemaining_Start */

#if defined(SchM_Schedulable_Gpt_GetVersionInfo_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_GetVersionInfo_Return
#endif
#if defined(SchM_Schedulable_Gpt_GetVersionInfo_Return)
#undef SchM_Schedulable_Gpt_GetVersionInfo_Return
extern void SchM_Schedulable_Gpt_GetVersionInfo_Return(void);
#else
#define SchM_Schedulable_Gpt_GetVersionInfo_Return() ((void)(0))
#endif /* SchM_Schedulable_Gpt_GetVersionInfo_Return */

#if defined(SchM_Schedulable_Gpt_GetVersionInfo_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_GetVersionInfo_Start
#endif
#if defined(SchM_Schedulable_Gpt_GetVersionInfo_Start)
#undef SchM_Schedulable_Gpt_GetVersionInfo_Start
extern void SchM_Schedulable_Gpt_GetVersionInfo_Start(void);
#else
#define SchM_Schedulable_Gpt_GetVersionInfo_Start() ((void)(0))
#endif /* SchM_Schedulable_Gpt_GetVersionInfo_Start */

#if defined(SchM_Schedulable_Gpt_Init_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_Init_Return
#endif
#if defined(SchM_Schedulable_Gpt_Init_Return)
#undef SchM_Schedulable_Gpt_Init_Return
extern void SchM_Schedulable_Gpt_Init_Return(void);
#else
#define SchM_Schedulable_Gpt_Init_Return() ((void)(0))
#endif /* SchM_Schedulable_Gpt_Init_Return */

#if defined(SchM_Schedulable_Gpt_Init_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_Init_Start
#endif
#if defined(SchM_Schedulable_Gpt_Init_Start)
#undef SchM_Schedulable_Gpt_Init_Start
extern void SchM_Schedulable_Gpt_Init_Start(void);
#else
#define SchM_Schedulable_Gpt_Init_Start() ((void)(0))
#endif /* SchM_Schedulable_Gpt_Init_Start */

#if defined(SchM_Schedulable_Gpt_SetMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_SetMode_Return
#endif
#if defined(SchM_Schedulable_Gpt_SetMode_Return)
#undef SchM_Schedulable_Gpt_SetMode_Return
extern void SchM_Schedulable_Gpt_SetMode_Return(void);
#else
#define SchM_Schedulable_Gpt_SetMode_Return() ((void)(0))
#endif /* SchM_Schedulable_Gpt_SetMode_Return */

#if defined(SchM_Schedulable_Gpt_SetMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_SetMode_Start
#endif
#if defined(SchM_Schedulable_Gpt_SetMode_Start)
#undef SchM_Schedulable_Gpt_SetMode_Start
extern void SchM_Schedulable_Gpt_SetMode_Start(void);
#else
#define SchM_Schedulable_Gpt_SetMode_Start() ((void)(0))
#endif /* SchM_Schedulable_Gpt_SetMode_Start */

#if defined(SchM_Schedulable_Gpt_SetPredefTimerPrescaler_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_SetPredefTimerPrescaler_Return
#endif
#if defined(SchM_Schedulable_Gpt_SetPredefTimerPrescaler_Return)
#undef SchM_Schedulable_Gpt_SetPredefTimerPrescaler_Return
extern void SchM_Schedulable_Gpt_SetPredefTimerPrescaler_Return(void);
#else
#define SchM_Schedulable_Gpt_SetPredefTimerPrescaler_Return() ((void)(0))
#endif /* SchM_Schedulable_Gpt_SetPredefTimerPrescaler_Return */

#if defined(SchM_Schedulable_Gpt_SetPredefTimerPrescaler_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_SetPredefTimerPrescaler_Start
#endif
#if defined(SchM_Schedulable_Gpt_SetPredefTimerPrescaler_Start)
#undef SchM_Schedulable_Gpt_SetPredefTimerPrescaler_Start
extern void SchM_Schedulable_Gpt_SetPredefTimerPrescaler_Start(void);
#else
#define SchM_Schedulable_Gpt_SetPredefTimerPrescaler_Start() ((void)(0))
#endif /* SchM_Schedulable_Gpt_SetPredefTimerPrescaler_Start */

#if defined(SchM_Schedulable_Gpt_SetPrescaler_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_SetPrescaler_Return
#endif
#if defined(SchM_Schedulable_Gpt_SetPrescaler_Return)
#undef SchM_Schedulable_Gpt_SetPrescaler_Return
extern void SchM_Schedulable_Gpt_SetPrescaler_Return(void);
#else
#define SchM_Schedulable_Gpt_SetPrescaler_Return() ((void)(0))
#endif /* SchM_Schedulable_Gpt_SetPrescaler_Return */

#if defined(SchM_Schedulable_Gpt_SetPrescaler_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_SetPrescaler_Start
#endif
#if defined(SchM_Schedulable_Gpt_SetPrescaler_Start)
#undef SchM_Schedulable_Gpt_SetPrescaler_Start
extern void SchM_Schedulable_Gpt_SetPrescaler_Start(void);
#else
#define SchM_Schedulable_Gpt_SetPrescaler_Start() ((void)(0))
#endif /* SchM_Schedulable_Gpt_SetPrescaler_Start */

#if defined(SchM_Schedulable_Gpt_StartTimer_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_StartTimer_Return
#endif
#if defined(SchM_Schedulable_Gpt_StartTimer_Return)
#undef SchM_Schedulable_Gpt_StartTimer_Return
extern void SchM_Schedulable_Gpt_StartTimer_Return(void);
#else
#define SchM_Schedulable_Gpt_StartTimer_Return() ((void)(0))
#endif /* SchM_Schedulable_Gpt_StartTimer_Return */

#if defined(SchM_Schedulable_Gpt_StartTimer_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_StartTimer_Start
#endif
#if defined(SchM_Schedulable_Gpt_StartTimer_Start)
#undef SchM_Schedulable_Gpt_StartTimer_Start
extern void SchM_Schedulable_Gpt_StartTimer_Start(void);
#else
#define SchM_Schedulable_Gpt_StartTimer_Start() ((void)(0))
#endif /* SchM_Schedulable_Gpt_StartTimer_Start */

#if defined(SchM_Schedulable_Gpt_StopTimer_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_StopTimer_Return
#endif
#if defined(SchM_Schedulable_Gpt_StopTimer_Return)
#undef SchM_Schedulable_Gpt_StopTimer_Return
extern void SchM_Schedulable_Gpt_StopTimer_Return(void);
#else
#define SchM_Schedulable_Gpt_StopTimer_Return() ((void)(0))
#endif /* SchM_Schedulable_Gpt_StopTimer_Return */

#if defined(SchM_Schedulable_Gpt_StopTimer_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Gpt_StopTimer_Start
#endif
#if defined(SchM_Schedulable_Gpt_StopTimer_Start)
#undef SchM_Schedulable_Gpt_StopTimer_Start
extern void SchM_Schedulable_Gpt_StopTimer_Start(void);
#else
#define SchM_Schedulable_Gpt_StopTimer_Start() ((void)(0))
#endif /* SchM_Schedulable_Gpt_StopTimer_Start */

#if defined(SchM_Schedulable_KeyM_CertElementGet_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_CertElementGet_Return
#endif
#if defined(SchM_Schedulable_KeyM_CertElementGet_Return)
#undef SchM_Schedulable_KeyM_CertElementGet_Return
extern void SchM_Schedulable_KeyM_CertElementGet_Return(void);
#else
#define SchM_Schedulable_KeyM_CertElementGet_Return() ((void)(0))
#endif /* SchM_Schedulable_KeyM_CertElementGet_Return */

#if defined(SchM_Schedulable_KeyM_CertElementGet_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_CertElementGet_Start
#endif
#if defined(SchM_Schedulable_KeyM_CertElementGet_Start)
#undef SchM_Schedulable_KeyM_CertElementGet_Start
extern void SchM_Schedulable_KeyM_CertElementGet_Start(void);
#else
#define SchM_Schedulable_KeyM_CertElementGet_Start() ((void)(0))
#endif /* SchM_Schedulable_KeyM_CertElementGet_Start */

#if defined(SchM_Schedulable_KeyM_CertGetStatus_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_CertGetStatus_Return
#endif
#if defined(SchM_Schedulable_KeyM_CertGetStatus_Return)
#undef SchM_Schedulable_KeyM_CertGetStatus_Return
extern void SchM_Schedulable_KeyM_CertGetStatus_Return(void);
#else
#define SchM_Schedulable_KeyM_CertGetStatus_Return() ((void)(0))
#endif /* SchM_Schedulable_KeyM_CertGetStatus_Return */

#if defined(SchM_Schedulable_KeyM_CertGetStatus_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_CertGetStatus_Start
#endif
#if defined(SchM_Schedulable_KeyM_CertGetStatus_Start)
#undef SchM_Schedulable_KeyM_CertGetStatus_Start
extern void SchM_Schedulable_KeyM_CertGetStatus_Start(void);
#else
#define SchM_Schedulable_KeyM_CertGetStatus_Start() ((void)(0))
#endif /* SchM_Schedulable_KeyM_CertGetStatus_Start */

#if defined(SchM_Schedulable_KeyM_CertificateElementGetByIndex_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_CertificateElementGetByIndex_Return
#endif
#if defined(SchM_Schedulable_KeyM_CertificateElementGetByIndex_Return)
#undef SchM_Schedulable_KeyM_CertificateElementGetByIndex_Return
extern void SchM_Schedulable_KeyM_CertificateElementGetByIndex_Return(void);
#else
#define SchM_Schedulable_KeyM_CertificateElementGetByIndex_Return() ((void)(0))
#endif /* SchM_Schedulable_KeyM_CertificateElementGetByIndex_Return */

#if defined(SchM_Schedulable_KeyM_CertificateElementGetByIndex_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_CertificateElementGetByIndex_Start
#endif
#if defined(SchM_Schedulable_KeyM_CertificateElementGetByIndex_Start)
#undef SchM_Schedulable_KeyM_CertificateElementGetByIndex_Start
extern void SchM_Schedulable_KeyM_CertificateElementGetByIndex_Start(void);
#else
#define SchM_Schedulable_KeyM_CertificateElementGetByIndex_Start() ((void)(0))
#endif /* SchM_Schedulable_KeyM_CertificateElementGetByIndex_Start */

#if defined(SchM_Schedulable_KeyM_CertificateElementGetCount_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_CertificateElementGetCount_Return
#endif
#if defined(SchM_Schedulable_KeyM_CertificateElementGetCount_Return)
#undef SchM_Schedulable_KeyM_CertificateElementGetCount_Return
extern void SchM_Schedulable_KeyM_CertificateElementGetCount_Return(void);
#else
#define SchM_Schedulable_KeyM_CertificateElementGetCount_Return() ((void)(0))
#endif /* SchM_Schedulable_KeyM_CertificateElementGetCount_Return */

#if defined(SchM_Schedulable_KeyM_CertificateElementGetCount_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_CertificateElementGetCount_Start
#endif
#if defined(SchM_Schedulable_KeyM_CertificateElementGetCount_Start)
#undef SchM_Schedulable_KeyM_CertificateElementGetCount_Start
extern void SchM_Schedulable_KeyM_CertificateElementGetCount_Start(void);
#else
#define SchM_Schedulable_KeyM_CertificateElementGetCount_Start() ((void)(0))
#endif /* SchM_Schedulable_KeyM_CertificateElementGetCount_Start */

#if defined(SchM_Schedulable_KeyM_CertificateVerifyCallbackNotification_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_CertificateVerifyCallbackNotification_Return
#endif
#if defined(SchM_Schedulable_KeyM_CertificateVerifyCallbackNotification_Return)
#undef SchM_Schedulable_KeyM_CertificateVerifyCallbackNotification_Return
extern void SchM_Schedulable_KeyM_CertificateVerifyCallbackNotification_Return(void);
#else
#define SchM_Schedulable_KeyM_CertificateVerifyCallbackNotification_Return() ((void)(0))
#endif /* SchM_Schedulable_KeyM_CertificateVerifyCallbackNotification_Return */

#if defined(SchM_Schedulable_KeyM_CertificateVerifyCallbackNotification_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_CertificateVerifyCallbackNotification_Start
#endif
#if defined(SchM_Schedulable_KeyM_CertificateVerifyCallbackNotification_Start)
#undef SchM_Schedulable_KeyM_CertificateVerifyCallbackNotification_Start
extern void SchM_Schedulable_KeyM_CertificateVerifyCallbackNotification_Start(void);
#else
#define SchM_Schedulable_KeyM_CertificateVerifyCallbackNotification_Start() ((void)(0))
#endif /* SchM_Schedulable_KeyM_CertificateVerifyCallbackNotification_Start */

#if defined(SchM_Schedulable_KeyM_CryptoKeyFinalizeCallbackNotification_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_CryptoKeyFinalizeCallbackNotification_Return
#endif
#if defined(SchM_Schedulable_KeyM_CryptoKeyFinalizeCallbackNotification_Return)
#undef SchM_Schedulable_KeyM_CryptoKeyFinalizeCallbackNotification_Return
extern void SchM_Schedulable_KeyM_CryptoKeyFinalizeCallbackNotification_Return(void);
#else
#define SchM_Schedulable_KeyM_CryptoKeyFinalizeCallbackNotification_Return() ((void)(0))
#endif /* SchM_Schedulable_KeyM_CryptoKeyFinalizeCallbackNotification_Return */

#if defined(SchM_Schedulable_KeyM_CryptoKeyFinalizeCallbackNotification_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_CryptoKeyFinalizeCallbackNotification_Start
#endif
#if defined(SchM_Schedulable_KeyM_CryptoKeyFinalizeCallbackNotification_Start)
#undef SchM_Schedulable_KeyM_CryptoKeyFinalizeCallbackNotification_Start
extern void SchM_Schedulable_KeyM_CryptoKeyFinalizeCallbackNotification_Start(void);
#else
#define SchM_Schedulable_KeyM_CryptoKeyFinalizeCallbackNotification_Start() ((void)(0))
#endif /* SchM_Schedulable_KeyM_CryptoKeyFinalizeCallbackNotification_Start */

#if defined(SchM_Schedulable_KeyM_CryptoKeyUpdateCallbackNotification_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_CryptoKeyUpdateCallbackNotification_Return
#endif
#if defined(SchM_Schedulable_KeyM_CryptoKeyUpdateCallbackNotification_Return)
#undef SchM_Schedulable_KeyM_CryptoKeyUpdateCallbackNotification_Return
extern void SchM_Schedulable_KeyM_CryptoKeyUpdateCallbackNotification_Return(void);
#else
#define SchM_Schedulable_KeyM_CryptoKeyUpdateCallbackNotification_Return() ((void)(0))
#endif /* SchM_Schedulable_KeyM_CryptoKeyUpdateCallbackNotification_Return */

#if defined(SchM_Schedulable_KeyM_CryptoKeyUpdateCallbackNotification_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_CryptoKeyUpdateCallbackNotification_Start
#endif
#if defined(SchM_Schedulable_KeyM_CryptoKeyUpdateCallbackNotification_Start)
#undef SchM_Schedulable_KeyM_CryptoKeyUpdateCallbackNotification_Start
extern void SchM_Schedulable_KeyM_CryptoKeyUpdateCallbackNotification_Start(void);
#else
#define SchM_Schedulable_KeyM_CryptoKeyUpdateCallbackNotification_Start() ((void)(0))
#endif /* SchM_Schedulable_KeyM_CryptoKeyUpdateCallbackNotification_Start */

#if defined(SchM_Schedulable_KeyM_CryptoKeyVerifyCallbackNotification_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_CryptoKeyVerifyCallbackNotification_Return
#endif
#if defined(SchM_Schedulable_KeyM_CryptoKeyVerifyCallbackNotification_Return)
#undef SchM_Schedulable_KeyM_CryptoKeyVerifyCallbackNotification_Return
extern void SchM_Schedulable_KeyM_CryptoKeyVerifyCallbackNotification_Return(void);
#else
#define SchM_Schedulable_KeyM_CryptoKeyVerifyCallbackNotification_Return() ((void)(0))
#endif /* SchM_Schedulable_KeyM_CryptoKeyVerifyCallbackNotification_Return */

#if defined(SchM_Schedulable_KeyM_CryptoKeyVerifyCallbackNotification_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_CryptoKeyVerifyCallbackNotification_Start
#endif
#if defined(SchM_Schedulable_KeyM_CryptoKeyVerifyCallbackNotification_Start)
#undef SchM_Schedulable_KeyM_CryptoKeyVerifyCallbackNotification_Start
extern void SchM_Schedulable_KeyM_CryptoKeyVerifyCallbackNotification_Start(void);
#else
#define SchM_Schedulable_KeyM_CryptoKeyVerifyCallbackNotification_Start() ((void)(0))
#endif /* SchM_Schedulable_KeyM_CryptoKeyVerifyCallbackNotification_Start */

#if defined(SchM_Schedulable_KeyM_Deinit_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_Deinit_Return
#endif
#if defined(SchM_Schedulable_KeyM_Deinit_Return)
#undef SchM_Schedulable_KeyM_Deinit_Return
extern void SchM_Schedulable_KeyM_Deinit_Return(void);
#else
#define SchM_Schedulable_KeyM_Deinit_Return() ((void)(0))
#endif /* SchM_Schedulable_KeyM_Deinit_Return */

#if defined(SchM_Schedulable_KeyM_Deinit_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_Deinit_Start
#endif
#if defined(SchM_Schedulable_KeyM_Deinit_Start)
#undef SchM_Schedulable_KeyM_Deinit_Start
extern void SchM_Schedulable_KeyM_Deinit_Start(void);
#else
#define SchM_Schedulable_KeyM_Deinit_Start() ((void)(0))
#endif /* SchM_Schedulable_KeyM_Deinit_Start */

#if defined(SchM_Schedulable_KeyM_Finalize_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_Finalize_Return
#endif
#if defined(SchM_Schedulable_KeyM_Finalize_Return)
#undef SchM_Schedulable_KeyM_Finalize_Return
extern void SchM_Schedulable_KeyM_Finalize_Return(void);
#else
#define SchM_Schedulable_KeyM_Finalize_Return() ((void)(0))
#endif /* SchM_Schedulable_KeyM_Finalize_Return */

#if defined(SchM_Schedulable_KeyM_Finalize_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_Finalize_Start
#endif
#if defined(SchM_Schedulable_KeyM_Finalize_Start)
#undef SchM_Schedulable_KeyM_Finalize_Start
extern void SchM_Schedulable_KeyM_Finalize_Start(void);
#else
#define SchM_Schedulable_KeyM_Finalize_Start() ((void)(0))
#endif /* SchM_Schedulable_KeyM_Finalize_Start */

#if defined(SchM_Schedulable_KeyM_GetCertificate_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_GetCertificate_Return
#endif
#if defined(SchM_Schedulable_KeyM_GetCertificate_Return)
#undef SchM_Schedulable_KeyM_GetCertificate_Return
extern void SchM_Schedulable_KeyM_GetCertificate_Return(void);
#else
#define SchM_Schedulable_KeyM_GetCertificate_Return() ((void)(0))
#endif /* SchM_Schedulable_KeyM_GetCertificate_Return */

#if defined(SchM_Schedulable_KeyM_GetCertificate_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_GetCertificate_Start
#endif
#if defined(SchM_Schedulable_KeyM_GetCertificate_Start)
#undef SchM_Schedulable_KeyM_GetCertificate_Start
extern void SchM_Schedulable_KeyM_GetCertificate_Start(void);
#else
#define SchM_Schedulable_KeyM_GetCertificate_Start() ((void)(0))
#endif /* SchM_Schedulable_KeyM_GetCertificate_Start */

#if defined(SchM_Schedulable_KeyM_GetVersionInfo_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_GetVersionInfo_Return
#endif
#if defined(SchM_Schedulable_KeyM_GetVersionInfo_Return)
#undef SchM_Schedulable_KeyM_GetVersionInfo_Return
extern void SchM_Schedulable_KeyM_GetVersionInfo_Return(void);
#else
#define SchM_Schedulable_KeyM_GetVersionInfo_Return() ((void)(0))
#endif /* SchM_Schedulable_KeyM_GetVersionInfo_Return */

#if defined(SchM_Schedulable_KeyM_GetVersionInfo_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_GetVersionInfo_Start
#endif
#if defined(SchM_Schedulable_KeyM_GetVersionInfo_Start)
#undef SchM_Schedulable_KeyM_GetVersionInfo_Start
extern void SchM_Schedulable_KeyM_GetVersionInfo_Start(void);
#else
#define SchM_Schedulable_KeyM_GetVersionInfo_Start() ((void)(0))
#endif /* SchM_Schedulable_KeyM_GetVersionInfo_Start */

#if defined(SchM_Schedulable_KeyM_Init_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_Init_Return
#endif
#if defined(SchM_Schedulable_KeyM_Init_Return)
#undef SchM_Schedulable_KeyM_Init_Return
extern void SchM_Schedulable_KeyM_Init_Return(void);
#else
#define SchM_Schedulable_KeyM_Init_Return() ((void)(0))
#endif /* SchM_Schedulable_KeyM_Init_Return */

#if defined(SchM_Schedulable_KeyM_Init_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_Init_Start
#endif
#if defined(SchM_Schedulable_KeyM_Init_Start)
#undef SchM_Schedulable_KeyM_Init_Start
extern void SchM_Schedulable_KeyM_Init_Start(void);
#else
#define SchM_Schedulable_KeyM_Init_Start() ((void)(0))
#endif /* SchM_Schedulable_KeyM_Init_Start */

#if defined(SchM_Schedulable_KeyM_MainBackgroundFunction_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_MainBackgroundFunction_Return
#endif
#if defined(SchM_Schedulable_KeyM_MainBackgroundFunction_Return)
#undef SchM_Schedulable_KeyM_MainBackgroundFunction_Return
extern void SchM_Schedulable_KeyM_MainBackgroundFunction_Return(void);
#else
#define SchM_Schedulable_KeyM_MainBackgroundFunction_Return() ((void)(0))
#endif /* SchM_Schedulable_KeyM_MainBackgroundFunction_Return */

#if defined(SchM_Schedulable_KeyM_MainBackgroundFunction_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_MainBackgroundFunction_Start
#endif
#if defined(SchM_Schedulable_KeyM_MainBackgroundFunction_Start)
#undef SchM_Schedulable_KeyM_MainBackgroundFunction_Start
extern void SchM_Schedulable_KeyM_MainBackgroundFunction_Start(void);
#else
#define SchM_Schedulable_KeyM_MainBackgroundFunction_Start() ((void)(0))
#endif /* SchM_Schedulable_KeyM_MainBackgroundFunction_Start */

#if defined(SchM_Schedulable_KeyM_MainFunction_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_MainFunction_Return
#endif
#if defined(SchM_Schedulable_KeyM_MainFunction_Return)
#undef SchM_Schedulable_KeyM_MainFunction_Return
extern void SchM_Schedulable_KeyM_MainFunction_Return(void);
#else
#define SchM_Schedulable_KeyM_MainFunction_Return() ((void)(0))
#endif /* SchM_Schedulable_KeyM_MainFunction_Return */

#if defined(SchM_Schedulable_KeyM_MainFunction_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_MainFunction_Start
#endif
#if defined(SchM_Schedulable_KeyM_MainFunction_Start)
#undef SchM_Schedulable_KeyM_MainFunction_Start
extern void SchM_Schedulable_KeyM_MainFunction_Start(void);
#else
#define SchM_Schedulable_KeyM_MainFunction_Start() ((void)(0))
#endif /* SchM_Schedulable_KeyM_MainFunction_Start */

#if defined(SchM_Schedulable_KeyM_Prepare_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_Prepare_Return
#endif
#if defined(SchM_Schedulable_KeyM_Prepare_Return)
#undef SchM_Schedulable_KeyM_Prepare_Return
extern void SchM_Schedulable_KeyM_Prepare_Return(void);
#else
#define SchM_Schedulable_KeyM_Prepare_Return() ((void)(0))
#endif /* SchM_Schedulable_KeyM_Prepare_Return */

#if defined(SchM_Schedulable_KeyM_Prepare_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_Prepare_Start
#endif
#if defined(SchM_Schedulable_KeyM_Prepare_Start)
#undef SchM_Schedulable_KeyM_Prepare_Start
extern void SchM_Schedulable_KeyM_Prepare_Start(void);
#else
#define SchM_Schedulable_KeyM_Prepare_Start() ((void)(0))
#endif /* SchM_Schedulable_KeyM_Prepare_Start */

#if defined(SchM_Schedulable_KeyM_ServiceCertificateCallbackNotification_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_ServiceCertificateCallbackNotification_Return
#endif
#if defined(SchM_Schedulable_KeyM_ServiceCertificateCallbackNotification_Return)
#undef SchM_Schedulable_KeyM_ServiceCertificateCallbackNotification_Return
extern void SchM_Schedulable_KeyM_ServiceCertificateCallbackNotification_Return(void);
#else
#define SchM_Schedulable_KeyM_ServiceCertificateCallbackNotification_Return() ((void)(0))
#endif /* SchM_Schedulable_KeyM_ServiceCertificateCallbackNotification_Return */

#if defined(SchM_Schedulable_KeyM_ServiceCertificateCallbackNotification_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_ServiceCertificateCallbackNotification_Start
#endif
#if defined(SchM_Schedulable_KeyM_ServiceCertificateCallbackNotification_Start)
#undef SchM_Schedulable_KeyM_ServiceCertificateCallbackNotification_Start
extern void SchM_Schedulable_KeyM_ServiceCertificateCallbackNotification_Start(void);
#else
#define SchM_Schedulable_KeyM_ServiceCertificateCallbackNotification_Start() ((void)(0))
#endif /* SchM_Schedulable_KeyM_ServiceCertificateCallbackNotification_Start */

#if defined(SchM_Schedulable_KeyM_ServiceCertificate_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_ServiceCertificate_Return
#endif
#if defined(SchM_Schedulable_KeyM_ServiceCertificate_Return)
#undef SchM_Schedulable_KeyM_ServiceCertificate_Return
extern void SchM_Schedulable_KeyM_ServiceCertificate_Return(void);
#else
#define SchM_Schedulable_KeyM_ServiceCertificate_Return() ((void)(0))
#endif /* SchM_Schedulable_KeyM_ServiceCertificate_Return */

#if defined(SchM_Schedulable_KeyM_ServiceCertificate_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_ServiceCertificate_Start
#endif
#if defined(SchM_Schedulable_KeyM_ServiceCertificate_Start)
#undef SchM_Schedulable_KeyM_ServiceCertificate_Start
extern void SchM_Schedulable_KeyM_ServiceCertificate_Start(void);
#else
#define SchM_Schedulable_KeyM_ServiceCertificate_Start() ((void)(0))
#endif /* SchM_Schedulable_KeyM_ServiceCertificate_Start */

#if defined(SchM_Schedulable_KeyM_SetCertificate_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_SetCertificate_Return
#endif
#if defined(SchM_Schedulable_KeyM_SetCertificate_Return)
#undef SchM_Schedulable_KeyM_SetCertificate_Return
extern void SchM_Schedulable_KeyM_SetCertificate_Return(void);
#else
#define SchM_Schedulable_KeyM_SetCertificate_Return() ((void)(0))
#endif /* SchM_Schedulable_KeyM_SetCertificate_Return */

#if defined(SchM_Schedulable_KeyM_SetCertificate_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_SetCertificate_Start
#endif
#if defined(SchM_Schedulable_KeyM_SetCertificate_Start)
#undef SchM_Schedulable_KeyM_SetCertificate_Start
extern void SchM_Schedulable_KeyM_SetCertificate_Start(void);
#else
#define SchM_Schedulable_KeyM_SetCertificate_Start() ((void)(0))
#endif /* SchM_Schedulable_KeyM_SetCertificate_Start */

#if defined(SchM_Schedulable_KeyM_Start_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_Start_Return
#endif
#if defined(SchM_Schedulable_KeyM_Start_Return)
#undef SchM_Schedulable_KeyM_Start_Return
extern void SchM_Schedulable_KeyM_Start_Return(void);
#else
#define SchM_Schedulable_KeyM_Start_Return() ((void)(0))
#endif /* SchM_Schedulable_KeyM_Start_Return */

#if defined(SchM_Schedulable_KeyM_Start_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_Start_Start
#endif
#if defined(SchM_Schedulable_KeyM_Start_Start)
#undef SchM_Schedulable_KeyM_Start_Start
extern void SchM_Schedulable_KeyM_Start_Start(void);
#else
#define SchM_Schedulable_KeyM_Start_Start() ((void)(0))
#endif /* SchM_Schedulable_KeyM_Start_Start */

#if defined(SchM_Schedulable_KeyM_Update_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_Update_Return
#endif
#if defined(SchM_Schedulable_KeyM_Update_Return)
#undef SchM_Schedulable_KeyM_Update_Return
extern void SchM_Schedulable_KeyM_Update_Return(void);
#else
#define SchM_Schedulable_KeyM_Update_Return() ((void)(0))
#endif /* SchM_Schedulable_KeyM_Update_Return */

#if defined(SchM_Schedulable_KeyM_Update_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_Update_Start
#endif
#if defined(SchM_Schedulable_KeyM_Update_Start)
#undef SchM_Schedulable_KeyM_Update_Start
extern void SchM_Schedulable_KeyM_Update_Start(void);
#else
#define SchM_Schedulable_KeyM_Update_Start() ((void)(0))
#endif /* SchM_Schedulable_KeyM_Update_Start */

#if defined(SchM_Schedulable_KeyM_VerifyCertificateChain_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_VerifyCertificateChain_Return
#endif
#if defined(SchM_Schedulable_KeyM_VerifyCertificateChain_Return)
#undef SchM_Schedulable_KeyM_VerifyCertificateChain_Return
extern void SchM_Schedulable_KeyM_VerifyCertificateChain_Return(void);
#else
#define SchM_Schedulable_KeyM_VerifyCertificateChain_Return() ((void)(0))
#endif /* SchM_Schedulable_KeyM_VerifyCertificateChain_Return */

#if defined(SchM_Schedulable_KeyM_VerifyCertificateChain_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_VerifyCertificateChain_Start
#endif
#if defined(SchM_Schedulable_KeyM_VerifyCertificateChain_Start)
#undef SchM_Schedulable_KeyM_VerifyCertificateChain_Start
extern void SchM_Schedulable_KeyM_VerifyCertificateChain_Start(void);
#else
#define SchM_Schedulable_KeyM_VerifyCertificateChain_Start() ((void)(0))
#endif /* SchM_Schedulable_KeyM_VerifyCertificateChain_Start */

#if defined(SchM_Schedulable_KeyM_VerifyCertificate_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_VerifyCertificate_Return
#endif
#if defined(SchM_Schedulable_KeyM_VerifyCertificate_Return)
#undef SchM_Schedulable_KeyM_VerifyCertificate_Return
extern void SchM_Schedulable_KeyM_VerifyCertificate_Return(void);
#else
#define SchM_Schedulable_KeyM_VerifyCertificate_Return() ((void)(0))
#endif /* SchM_Schedulable_KeyM_VerifyCertificate_Return */

#if defined(SchM_Schedulable_KeyM_VerifyCertificate_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_VerifyCertificate_Start
#endif
#if defined(SchM_Schedulable_KeyM_VerifyCertificate_Start)
#undef SchM_Schedulable_KeyM_VerifyCertificate_Start
extern void SchM_Schedulable_KeyM_VerifyCertificate_Start(void);
#else
#define SchM_Schedulable_KeyM_VerifyCertificate_Start() ((void)(0))
#endif /* SchM_Schedulable_KeyM_VerifyCertificate_Start */

#if defined(SchM_Schedulable_KeyM_VerifyCertificates_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_VerifyCertificates_Return
#endif
#if defined(SchM_Schedulable_KeyM_VerifyCertificates_Return)
#undef SchM_Schedulable_KeyM_VerifyCertificates_Return
extern void SchM_Schedulable_KeyM_VerifyCertificates_Return(void);
#else
#define SchM_Schedulable_KeyM_VerifyCertificates_Return() ((void)(0))
#endif /* SchM_Schedulable_KeyM_VerifyCertificates_Return */

#if defined(SchM_Schedulable_KeyM_VerifyCertificates_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_VerifyCertificates_Start
#endif
#if defined(SchM_Schedulable_KeyM_VerifyCertificates_Start)
#undef SchM_Schedulable_KeyM_VerifyCertificates_Start
extern void SchM_Schedulable_KeyM_VerifyCertificates_Start(void);
#else
#define SchM_Schedulable_KeyM_VerifyCertificates_Start() ((void)(0))
#endif /* SchM_Schedulable_KeyM_VerifyCertificates_Start */

#if defined(SchM_Schedulable_KeyM_Verify_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_Verify_Return
#endif
#if defined(SchM_Schedulable_KeyM_Verify_Return)
#undef SchM_Schedulable_KeyM_Verify_Return
extern void SchM_Schedulable_KeyM_Verify_Return(void);
#else
#define SchM_Schedulable_KeyM_Verify_Return() ((void)(0))
#endif /* SchM_Schedulable_KeyM_Verify_Return */

#if defined(SchM_Schedulable_KeyM_Verify_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_KeyM_Verify_Start
#endif
#if defined(SchM_Schedulable_KeyM_Verify_Start)
#undef SchM_Schedulable_KeyM_Verify_Start
extern void SchM_Schedulable_KeyM_Verify_Start(void);
#else
#define SchM_Schedulable_KeyM_Verify_Start() ((void)(0))
#endif /* SchM_Schedulable_KeyM_Verify_Start */

#if defined(SchM_Schedulable_Mcu_CheckClockStatus_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mcu_CheckClockStatus_Return
#endif
#if defined(SchM_Schedulable_Mcu_CheckClockStatus_Return)
#undef SchM_Schedulable_Mcu_CheckClockStatus_Return
extern void SchM_Schedulable_Mcu_CheckClockStatus_Return(void);
#else
#define SchM_Schedulable_Mcu_CheckClockStatus_Return() ((void)(0))
#endif /* SchM_Schedulable_Mcu_CheckClockStatus_Return */

#if defined(SchM_Schedulable_Mcu_CheckClockStatus_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mcu_CheckClockStatus_Start
#endif
#if defined(SchM_Schedulable_Mcu_CheckClockStatus_Start)
#undef SchM_Schedulable_Mcu_CheckClockStatus_Start
extern void SchM_Schedulable_Mcu_CheckClockStatus_Start(void);
#else
#define SchM_Schedulable_Mcu_CheckClockStatus_Start() ((void)(0))
#endif /* SchM_Schedulable_Mcu_CheckClockStatus_Start */

#if defined(SchM_Schedulable_Mcu_CheckModeStatus_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mcu_CheckModeStatus_Return
#endif
#if defined(SchM_Schedulable_Mcu_CheckModeStatus_Return)
#undef SchM_Schedulable_Mcu_CheckModeStatus_Return
extern void SchM_Schedulable_Mcu_CheckModeStatus_Return(void);
#else
#define SchM_Schedulable_Mcu_CheckModeStatus_Return() ((void)(0))
#endif /* SchM_Schedulable_Mcu_CheckModeStatus_Return */

#if defined(SchM_Schedulable_Mcu_CheckModeStatus_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mcu_CheckModeStatus_Start
#endif
#if defined(SchM_Schedulable_Mcu_CheckModeStatus_Start)
#undef SchM_Schedulable_Mcu_CheckModeStatus_Start
extern void SchM_Schedulable_Mcu_CheckModeStatus_Start(void);
#else
#define SchM_Schedulable_Mcu_CheckModeStatus_Start() ((void)(0))
#endif /* SchM_Schedulable_Mcu_CheckModeStatus_Start */

#if defined(SchM_Schedulable_Mcu_DistributePllClock_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mcu_DistributePllClock_Return
#endif
#if defined(SchM_Schedulable_Mcu_DistributePllClock_Return)
#undef SchM_Schedulable_Mcu_DistributePllClock_Return
extern void SchM_Schedulable_Mcu_DistributePllClock_Return(void);
#else
#define SchM_Schedulable_Mcu_DistributePllClock_Return() ((void)(0))
#endif /* SchM_Schedulable_Mcu_DistributePllClock_Return */

#if defined(SchM_Schedulable_Mcu_DistributePllClock_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mcu_DistributePllClock_Start
#endif
#if defined(SchM_Schedulable_Mcu_DistributePllClock_Start)
#undef SchM_Schedulable_Mcu_DistributePllClock_Start
extern void SchM_Schedulable_Mcu_DistributePllClock_Start(void);
#else
#define SchM_Schedulable_Mcu_DistributePllClock_Start() ((void)(0))
#endif /* SchM_Schedulable_Mcu_DistributePllClock_Start */

#if defined(SchM_Schedulable_Mcu_GetPllStatus_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mcu_GetPllStatus_Return
#endif
#if defined(SchM_Schedulable_Mcu_GetPllStatus_Return)
#undef SchM_Schedulable_Mcu_GetPllStatus_Return
extern void SchM_Schedulable_Mcu_GetPllStatus_Return(void);
#else
#define SchM_Schedulable_Mcu_GetPllStatus_Return() ((void)(0))
#endif /* SchM_Schedulable_Mcu_GetPllStatus_Return */

#if defined(SchM_Schedulable_Mcu_GetPllStatus_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mcu_GetPllStatus_Start
#endif
#if defined(SchM_Schedulable_Mcu_GetPllStatus_Start)
#undef SchM_Schedulable_Mcu_GetPllStatus_Start
extern void SchM_Schedulable_Mcu_GetPllStatus_Start(void);
#else
#define SchM_Schedulable_Mcu_GetPllStatus_Start() ((void)(0))
#endif /* SchM_Schedulable_Mcu_GetPllStatus_Start */

#if defined(SchM_Schedulable_Mcu_GetResetRawValue_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mcu_GetResetRawValue_Return
#endif
#if defined(SchM_Schedulable_Mcu_GetResetRawValue_Return)
#undef SchM_Schedulable_Mcu_GetResetRawValue_Return
extern void SchM_Schedulable_Mcu_GetResetRawValue_Return(void);
#else
#define SchM_Schedulable_Mcu_GetResetRawValue_Return() ((void)(0))
#endif /* SchM_Schedulable_Mcu_GetResetRawValue_Return */

#if defined(SchM_Schedulable_Mcu_GetResetRawValue_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mcu_GetResetRawValue_Start
#endif
#if defined(SchM_Schedulable_Mcu_GetResetRawValue_Start)
#undef SchM_Schedulable_Mcu_GetResetRawValue_Start
extern void SchM_Schedulable_Mcu_GetResetRawValue_Start(void);
#else
#define SchM_Schedulable_Mcu_GetResetRawValue_Start() ((void)(0))
#endif /* SchM_Schedulable_Mcu_GetResetRawValue_Start */

#if defined(SchM_Schedulable_Mcu_GetResetReason_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mcu_GetResetReason_Return
#endif
#if defined(SchM_Schedulable_Mcu_GetResetReason_Return)
#undef SchM_Schedulable_Mcu_GetResetReason_Return
extern void SchM_Schedulable_Mcu_GetResetReason_Return(void);
#else
#define SchM_Schedulable_Mcu_GetResetReason_Return() ((void)(0))
#endif /* SchM_Schedulable_Mcu_GetResetReason_Return */

#if defined(SchM_Schedulable_Mcu_GetResetReason_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mcu_GetResetReason_Start
#endif
#if defined(SchM_Schedulable_Mcu_GetResetReason_Start)
#undef SchM_Schedulable_Mcu_GetResetReason_Start
extern void SchM_Schedulable_Mcu_GetResetReason_Start(void);
#else
#define SchM_Schedulable_Mcu_GetResetReason_Start() ((void)(0))
#endif /* SchM_Schedulable_Mcu_GetResetReason_Start */

#if defined(SchM_Schedulable_Mcu_GetVersionInfo_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mcu_GetVersionInfo_Return
#endif
#if defined(SchM_Schedulable_Mcu_GetVersionInfo_Return)
#undef SchM_Schedulable_Mcu_GetVersionInfo_Return
extern void SchM_Schedulable_Mcu_GetVersionInfo_Return(void);
#else
#define SchM_Schedulable_Mcu_GetVersionInfo_Return() ((void)(0))
#endif /* SchM_Schedulable_Mcu_GetVersionInfo_Return */

#if defined(SchM_Schedulable_Mcu_GetVersionInfo_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mcu_GetVersionInfo_Start
#endif
#if defined(SchM_Schedulable_Mcu_GetVersionInfo_Start)
#undef SchM_Schedulable_Mcu_GetVersionInfo_Start
extern void SchM_Schedulable_Mcu_GetVersionInfo_Start(void);
#else
#define SchM_Schedulable_Mcu_GetVersionInfo_Start() ((void)(0))
#endif /* SchM_Schedulable_Mcu_GetVersionInfo_Start */

#if defined(SchM_Schedulable_Mcu_InitClock_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mcu_InitClock_Return
#endif
#if defined(SchM_Schedulable_Mcu_InitClock_Return)
#undef SchM_Schedulable_Mcu_InitClock_Return
extern void SchM_Schedulable_Mcu_InitClock_Return(void);
#else
#define SchM_Schedulable_Mcu_InitClock_Return() ((void)(0))
#endif /* SchM_Schedulable_Mcu_InitClock_Return */

#if defined(SchM_Schedulable_Mcu_InitClock_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mcu_InitClock_Start
#endif
#if defined(SchM_Schedulable_Mcu_InitClock_Start)
#undef SchM_Schedulable_Mcu_InitClock_Start
extern void SchM_Schedulable_Mcu_InitClock_Start(void);
#else
#define SchM_Schedulable_Mcu_InitClock_Start() ((void)(0))
#endif /* SchM_Schedulable_Mcu_InitClock_Start */

#if defined(SchM_Schedulable_Mcu_InitRamSection_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mcu_InitRamSection_Return
#endif
#if defined(SchM_Schedulable_Mcu_InitRamSection_Return)
#undef SchM_Schedulable_Mcu_InitRamSection_Return
extern void SchM_Schedulable_Mcu_InitRamSection_Return(void);
#else
#define SchM_Schedulable_Mcu_InitRamSection_Return() ((void)(0))
#endif /* SchM_Schedulable_Mcu_InitRamSection_Return */

#if defined(SchM_Schedulable_Mcu_InitRamSection_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mcu_InitRamSection_Start
#endif
#if defined(SchM_Schedulable_Mcu_InitRamSection_Start)
#undef SchM_Schedulable_Mcu_InitRamSection_Start
extern void SchM_Schedulable_Mcu_InitRamSection_Start(void);
#else
#define SchM_Schedulable_Mcu_InitRamSection_Start() ((void)(0))
#endif /* SchM_Schedulable_Mcu_InitRamSection_Start */

#if defined(SchM_Schedulable_Mcu_Init_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mcu_Init_Return
#endif
#if defined(SchM_Schedulable_Mcu_Init_Return)
#undef SchM_Schedulable_Mcu_Init_Return
extern void SchM_Schedulable_Mcu_Init_Return(void);
#else
#define SchM_Schedulable_Mcu_Init_Return() ((void)(0))
#endif /* SchM_Schedulable_Mcu_Init_Return */

#if defined(SchM_Schedulable_Mcu_Init_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mcu_Init_Start
#endif
#if defined(SchM_Schedulable_Mcu_Init_Start)
#undef SchM_Schedulable_Mcu_Init_Start
extern void SchM_Schedulable_Mcu_Init_Start(void);
#else
#define SchM_Schedulable_Mcu_Init_Start() ((void)(0))
#endif /* SchM_Schedulable_Mcu_Init_Start */

#if defined(SchM_Schedulable_Mcu_Lvd_Isr_Cat1_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mcu_Lvd_Isr_Cat1_Return
#endif
#if defined(SchM_Schedulable_Mcu_Lvd_Isr_Cat1_Return)
#undef SchM_Schedulable_Mcu_Lvd_Isr_Cat1_Return
extern void SchM_Schedulable_Mcu_Lvd_Isr_Cat1_Return(void);
#else
#define SchM_Schedulable_Mcu_Lvd_Isr_Cat1_Return() ((void)(0))
#endif /* SchM_Schedulable_Mcu_Lvd_Isr_Cat1_Return */

#if defined(SchM_Schedulable_Mcu_Lvd_Isr_Cat1_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mcu_Lvd_Isr_Cat1_Start
#endif
#if defined(SchM_Schedulable_Mcu_Lvd_Isr_Cat1_Start)
#undef SchM_Schedulable_Mcu_Lvd_Isr_Cat1_Start
extern void SchM_Schedulable_Mcu_Lvd_Isr_Cat1_Start(void);
#else
#define SchM_Schedulable_Mcu_Lvd_Isr_Cat1_Start() ((void)(0))
#endif /* SchM_Schedulable_Mcu_Lvd_Isr_Cat1_Start */

#if defined(SchM_Schedulable_Mcu_Lvd_Isr_Cat2_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mcu_Lvd_Isr_Cat2_Return
#endif
#if defined(SchM_Schedulable_Mcu_Lvd_Isr_Cat2_Return)
#undef SchM_Schedulable_Mcu_Lvd_Isr_Cat2_Return
extern void SchM_Schedulable_Mcu_Lvd_Isr_Cat2_Return(void);
#else
#define SchM_Schedulable_Mcu_Lvd_Isr_Cat2_Return() ((void)(0))
#endif /* SchM_Schedulable_Mcu_Lvd_Isr_Cat2_Return */

#if defined(SchM_Schedulable_Mcu_Lvd_Isr_Cat2_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mcu_Lvd_Isr_Cat2_Start
#endif
#if defined(SchM_Schedulable_Mcu_Lvd_Isr_Cat2_Start)
#undef SchM_Schedulable_Mcu_Lvd_Isr_Cat2_Start
extern void SchM_Schedulable_Mcu_Lvd_Isr_Cat2_Start(void);
#else
#define SchM_Schedulable_Mcu_Lvd_Isr_Cat2_Start() ((void)(0))
#endif /* SchM_Schedulable_Mcu_Lvd_Isr_Cat2_Start */

#if defined(SchM_Schedulable_Mcu_PerformReset_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mcu_PerformReset_Return
#endif
#if defined(SchM_Schedulable_Mcu_PerformReset_Return)
#undef SchM_Schedulable_Mcu_PerformReset_Return
extern void SchM_Schedulable_Mcu_PerformReset_Return(void);
#else
#define SchM_Schedulable_Mcu_PerformReset_Return() ((void)(0))
#endif /* SchM_Schedulable_Mcu_PerformReset_Return */

#if defined(SchM_Schedulable_Mcu_PerformReset_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mcu_PerformReset_Start
#endif
#if defined(SchM_Schedulable_Mcu_PerformReset_Start)
#undef SchM_Schedulable_Mcu_PerformReset_Start
extern void SchM_Schedulable_Mcu_PerformReset_Start(void);
#else
#define SchM_Schedulable_Mcu_PerformReset_Start() ((void)(0))
#endif /* SchM_Schedulable_Mcu_PerformReset_Start */

#if defined(SchM_Schedulable_Mcu_SetMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mcu_SetMode_Return
#endif
#if defined(SchM_Schedulable_Mcu_SetMode_Return)
#undef SchM_Schedulable_Mcu_SetMode_Return
extern void SchM_Schedulable_Mcu_SetMode_Return(void);
#else
#define SchM_Schedulable_Mcu_SetMode_Return() ((void)(0))
#endif /* SchM_Schedulable_Mcu_SetMode_Return */

#if defined(SchM_Schedulable_Mcu_SetMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mcu_SetMode_Start
#endif
#if defined(SchM_Schedulable_Mcu_SetMode_Start)
#undef SchM_Schedulable_Mcu_SetMode_Start
extern void SchM_Schedulable_Mcu_SetMode_Start(void);
#else
#define SchM_Schedulable_Mcu_SetMode_Start() ((void)(0))
#endif /* SchM_Schedulable_Mcu_SetMode_Start */

#if defined(SchM_Schedulable_Mem_76_Pfls_MainFunction_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mem_76_Pfls_MainFunction_Return
#endif
#if defined(SchM_Schedulable_Mem_76_Pfls_MainFunction_Return)
#undef SchM_Schedulable_Mem_76_Pfls_MainFunction_Return
extern void SchM_Schedulable_Mem_76_Pfls_MainFunction_Return(void);
#else
#define SchM_Schedulable_Mem_76_Pfls_MainFunction_Return() ((void)(0))
#endif /* SchM_Schedulable_Mem_76_Pfls_MainFunction_Return */

#if defined(SchM_Schedulable_Mem_76_Pfls_MainFunction_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Mem_76_Pfls_MainFunction_Start
#endif
#if defined(SchM_Schedulable_Mem_76_Pfls_MainFunction_Start)
#undef SchM_Schedulable_Mem_76_Pfls_MainFunction_Start
extern void SchM_Schedulable_Mem_76_Pfls_MainFunction_Start(void);
#else
#define SchM_Schedulable_Mem_76_Pfls_MainFunction_Start() ((void)(0))
#endif /* SchM_Schedulable_Mem_76_Pfls_MainFunction_Start */

#if defined(SchM_Schedulable_OsImp_MeasureCPULoad_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_OsImp_MeasureCPULoad_Return
#endif
#if defined(SchM_Schedulable_OsImp_MeasureCPULoad_Return)
#undef SchM_Schedulable_OsImp_MeasureCPULoad_Return
extern void SchM_Schedulable_OsImp_MeasureCPULoad_Return(void);
#else
#define SchM_Schedulable_OsImp_MeasureCPULoad_Return() ((void)(0))
#endif /* SchM_Schedulable_OsImp_MeasureCPULoad_Return */

#if defined(SchM_Schedulable_OsImp_MeasureCPULoad_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_OsImp_MeasureCPULoad_Start
#endif
#if defined(SchM_Schedulable_OsImp_MeasureCPULoad_Start)
#undef SchM_Schedulable_OsImp_MeasureCPULoad_Start
extern void SchM_Schedulable_OsImp_MeasureCPULoad_Start(void);
#else
#define SchM_Schedulable_OsImp_MeasureCPULoad_Start() ((void)(0))
#endif /* SchM_Schedulable_OsImp_MeasureCPULoad_Start */

#if defined(SchM_Schedulable_PduR_LoTpTxConfirmation_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_PduR_LoTpTxConfirmation_Return
#endif
#if defined(SchM_Schedulable_PduR_LoTpTxConfirmation_Return)
#undef SchM_Schedulable_PduR_LoTpTxConfirmation_Return
extern void SchM_Schedulable_PduR_LoTpTxConfirmation_Return(void);
#else
#define SchM_Schedulable_PduR_LoTpTxConfirmation_Return() ((void)(0))
#endif /* SchM_Schedulable_PduR_LoTpTxConfirmation_Return */

#if defined(SchM_Schedulable_PduR_LoTpTxConfirmation_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_PduR_LoTpTxConfirmation_Start
#endif
#if defined(SchM_Schedulable_PduR_LoTpTxConfirmation_Start)
#undef SchM_Schedulable_PduR_LoTpTxConfirmation_Start
extern void SchM_Schedulable_PduR_LoTpTxConfirmation_Start(void);
#else
#define SchM_Schedulable_PduR_LoTpTxConfirmation_Start() ((void)(0))
#endif /* SchM_Schedulable_PduR_LoTpTxConfirmation_Start */

#if defined(SchM_Schedulable_Port_ActTrigger_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Port_ActTrigger_Return
#endif
#if defined(SchM_Schedulable_Port_ActTrigger_Return)
#undef SchM_Schedulable_Port_ActTrigger_Return
extern void SchM_Schedulable_Port_ActTrigger_Return(void);
#else
#define SchM_Schedulable_Port_ActTrigger_Return() ((void)(0))
#endif /* SchM_Schedulable_Port_ActTrigger_Return */

#if defined(SchM_Schedulable_Port_ActTrigger_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Port_ActTrigger_Start
#endif
#if defined(SchM_Schedulable_Port_ActTrigger_Start)
#undef SchM_Schedulable_Port_ActTrigger_Start
extern void SchM_Schedulable_Port_ActTrigger_Start(void);
#else
#define SchM_Schedulable_Port_ActTrigger_Start() ((void)(0))
#endif /* SchM_Schedulable_Port_ActTrigger_Start */

#if defined(SchM_Schedulable_Port_DeactTrigger_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Port_DeactTrigger_Return
#endif
#if defined(SchM_Schedulable_Port_DeactTrigger_Return)
#undef SchM_Schedulable_Port_DeactTrigger_Return
extern void SchM_Schedulable_Port_DeactTrigger_Return(void);
#else
#define SchM_Schedulable_Port_DeactTrigger_Return() ((void)(0))
#endif /* SchM_Schedulable_Port_DeactTrigger_Return */

#if defined(SchM_Schedulable_Port_DeactTrigger_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Port_DeactTrigger_Start
#endif
#if defined(SchM_Schedulable_Port_DeactTrigger_Start)
#undef SchM_Schedulable_Port_DeactTrigger_Start
extern void SchM_Schedulable_Port_DeactTrigger_Start(void);
#else
#define SchM_Schedulable_Port_DeactTrigger_Start() ((void)(0))
#endif /* SchM_Schedulable_Port_DeactTrigger_Start */

#if defined(SchM_Schedulable_Port_GetAmuxSplitCtlStatus_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Port_GetAmuxSplitCtlStatus_Return
#endif
#if defined(SchM_Schedulable_Port_GetAmuxSplitCtlStatus_Return)
#undef SchM_Schedulable_Port_GetAmuxSplitCtlStatus_Return
extern void SchM_Schedulable_Port_GetAmuxSplitCtlStatus_Return(void);
#else
#define SchM_Schedulable_Port_GetAmuxSplitCtlStatus_Return() ((void)(0))
#endif /* SchM_Schedulable_Port_GetAmuxSplitCtlStatus_Return */

#if defined(SchM_Schedulable_Port_GetAmuxSplitCtlStatus_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Port_GetAmuxSplitCtlStatus_Start
#endif
#if defined(SchM_Schedulable_Port_GetAmuxSplitCtlStatus_Start)
#undef SchM_Schedulable_Port_GetAmuxSplitCtlStatus_Start
extern void SchM_Schedulable_Port_GetAmuxSplitCtlStatus_Start(void);
#else
#define SchM_Schedulable_Port_GetAmuxSplitCtlStatus_Start() ((void)(0))
#endif /* SchM_Schedulable_Port_GetAmuxSplitCtlStatus_Start */

#if defined(SchM_Schedulable_Port_GetStatus_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Port_GetStatus_Return
#endif
#if defined(SchM_Schedulable_Port_GetStatus_Return)
#undef SchM_Schedulable_Port_GetStatus_Return
extern void SchM_Schedulable_Port_GetStatus_Return(void);
#else
#define SchM_Schedulable_Port_GetStatus_Return() ((void)(0))
#endif /* SchM_Schedulable_Port_GetStatus_Return */

#if defined(SchM_Schedulable_Port_GetStatus_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Port_GetStatus_Start
#endif
#if defined(SchM_Schedulable_Port_GetStatus_Start)
#undef SchM_Schedulable_Port_GetStatus_Start
extern void SchM_Schedulable_Port_GetStatus_Start(void);
#else
#define SchM_Schedulable_Port_GetStatus_Start() ((void)(0))
#endif /* SchM_Schedulable_Port_GetStatus_Start */

#if defined(SchM_Schedulable_Port_GetTriggerCmdStatus_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Port_GetTriggerCmdStatus_Return
#endif
#if defined(SchM_Schedulable_Port_GetTriggerCmdStatus_Return)
#undef SchM_Schedulable_Port_GetTriggerCmdStatus_Return
extern void SchM_Schedulable_Port_GetTriggerCmdStatus_Return(void);
#else
#define SchM_Schedulable_Port_GetTriggerCmdStatus_Return() ((void)(0))
#endif /* SchM_Schedulable_Port_GetTriggerCmdStatus_Return */

#if defined(SchM_Schedulable_Port_GetTriggerCmdStatus_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Port_GetTriggerCmdStatus_Start
#endif
#if defined(SchM_Schedulable_Port_GetTriggerCmdStatus_Start)
#undef SchM_Schedulable_Port_GetTriggerCmdStatus_Start
extern void SchM_Schedulable_Port_GetTriggerCmdStatus_Start(void);
#else
#define SchM_Schedulable_Port_GetTriggerCmdStatus_Start() ((void)(0))
#endif /* SchM_Schedulable_Port_GetTriggerCmdStatus_Start */

#if defined(SchM_Schedulable_Port_GetTriggerIdStatus_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Port_GetTriggerIdStatus_Return
#endif
#if defined(SchM_Schedulable_Port_GetTriggerIdStatus_Return)
#undef SchM_Schedulable_Port_GetTriggerIdStatus_Return
extern void SchM_Schedulable_Port_GetTriggerIdStatus_Return(void);
#else
#define SchM_Schedulable_Port_GetTriggerIdStatus_Return() ((void)(0))
#endif /* SchM_Schedulable_Port_GetTriggerIdStatus_Return */

#if defined(SchM_Schedulable_Port_GetTriggerIdStatus_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Port_GetTriggerIdStatus_Start
#endif
#if defined(SchM_Schedulable_Port_GetTriggerIdStatus_Start)
#undef SchM_Schedulable_Port_GetTriggerIdStatus_Start
extern void SchM_Schedulable_Port_GetTriggerIdStatus_Start(void);
#else
#define SchM_Schedulable_Port_GetTriggerIdStatus_Start() ((void)(0))
#endif /* SchM_Schedulable_Port_GetTriggerIdStatus_Start */

#if defined(SchM_Schedulable_Port_GetVersionInfo_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Port_GetVersionInfo_Return
#endif
#if defined(SchM_Schedulable_Port_GetVersionInfo_Return)
#undef SchM_Schedulable_Port_GetVersionInfo_Return
extern void SchM_Schedulable_Port_GetVersionInfo_Return(void);
#else
#define SchM_Schedulable_Port_GetVersionInfo_Return() ((void)(0))
#endif /* SchM_Schedulable_Port_GetVersionInfo_Return */

#if defined(SchM_Schedulable_Port_GetVersionInfo_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Port_GetVersionInfo_Start
#endif
#if defined(SchM_Schedulable_Port_GetVersionInfo_Start)
#undef SchM_Schedulable_Port_GetVersionInfo_Start
extern void SchM_Schedulable_Port_GetVersionInfo_Start(void);
#else
#define SchM_Schedulable_Port_GetVersionInfo_Start() ((void)(0))
#endif /* SchM_Schedulable_Port_GetVersionInfo_Start */

#if defined(SchM_Schedulable_Port_Init_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Port_Init_Return
#endif
#if defined(SchM_Schedulable_Port_Init_Return)
#undef SchM_Schedulable_Port_Init_Return
extern void SchM_Schedulable_Port_Init_Return(void);
#else
#define SchM_Schedulable_Port_Init_Return() ((void)(0))
#endif /* SchM_Schedulable_Port_Init_Return */

#if defined(SchM_Schedulable_Port_Init_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Port_Init_Start
#endif
#if defined(SchM_Schedulable_Port_Init_Start)
#undef SchM_Schedulable_Port_Init_Start
extern void SchM_Schedulable_Port_Init_Start(void);
#else
#define SchM_Schedulable_Port_Init_Start() ((void)(0))
#endif /* SchM_Schedulable_Port_Init_Start */

#if defined(SchM_Schedulable_Port_RefreshPortDirection_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Port_RefreshPortDirection_Return
#endif
#if defined(SchM_Schedulable_Port_RefreshPortDirection_Return)
#undef SchM_Schedulable_Port_RefreshPortDirection_Return
extern void SchM_Schedulable_Port_RefreshPortDirection_Return(void);
#else
#define SchM_Schedulable_Port_RefreshPortDirection_Return() ((void)(0))
#endif /* SchM_Schedulable_Port_RefreshPortDirection_Return */

#if defined(SchM_Schedulable_Port_RefreshPortDirection_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Port_RefreshPortDirection_Start
#endif
#if defined(SchM_Schedulable_Port_RefreshPortDirection_Start)
#undef SchM_Schedulable_Port_RefreshPortDirection_Start
extern void SchM_Schedulable_Port_RefreshPortDirection_Start(void);
#else
#define SchM_Schedulable_Port_RefreshPortDirection_Start() ((void)(0))
#endif /* SchM_Schedulable_Port_RefreshPortDirection_Start */

#if defined(SchM_Schedulable_Port_SetPinDirection_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Port_SetPinDirection_Return
#endif
#if defined(SchM_Schedulable_Port_SetPinDirection_Return)
#undef SchM_Schedulable_Port_SetPinDirection_Return
extern void SchM_Schedulable_Port_SetPinDirection_Return(void);
#else
#define SchM_Schedulable_Port_SetPinDirection_Return() ((void)(0))
#endif /* SchM_Schedulable_Port_SetPinDirection_Return */

#if defined(SchM_Schedulable_Port_SetPinDirection_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Port_SetPinDirection_Start
#endif
#if defined(SchM_Schedulable_Port_SetPinDirection_Start)
#undef SchM_Schedulable_Port_SetPinDirection_Start
extern void SchM_Schedulable_Port_SetPinDirection_Start(void);
#else
#define SchM_Schedulable_Port_SetPinDirection_Start() ((void)(0))
#endif /* SchM_Schedulable_Port_SetPinDirection_Start */

#if defined(SchM_Schedulable_Port_SetPinMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Port_SetPinMode_Return
#endif
#if defined(SchM_Schedulable_Port_SetPinMode_Return)
#undef SchM_Schedulable_Port_SetPinMode_Return
extern void SchM_Schedulable_Port_SetPinMode_Return(void);
#else
#define SchM_Schedulable_Port_SetPinMode_Return() ((void)(0))
#endif /* SchM_Schedulable_Port_SetPinMode_Return */

#if defined(SchM_Schedulable_Port_SetPinMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Port_SetPinMode_Start
#endif
#if defined(SchM_Schedulable_Port_SetPinMode_Start)
#undef SchM_Schedulable_Port_SetPinMode_Start
extern void SchM_Schedulable_Port_SetPinMode_Start(void);
#else
#define SchM_Schedulable_Port_SetPinMode_Start() ((void)(0))
#endif /* SchM_Schedulable_Port_SetPinMode_Start */

#if defined(SchM_Schedulable_Port_SetToAlternateMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Port_SetToAlternateMode_Return
#endif
#if defined(SchM_Schedulable_Port_SetToAlternateMode_Return)
#undef SchM_Schedulable_Port_SetToAlternateMode_Return
extern void SchM_Schedulable_Port_SetToAlternateMode_Return(void);
#else
#define SchM_Schedulable_Port_SetToAlternateMode_Return() ((void)(0))
#endif /* SchM_Schedulable_Port_SetToAlternateMode_Return */

#if defined(SchM_Schedulable_Port_SetToAlternateMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Port_SetToAlternateMode_Start
#endif
#if defined(SchM_Schedulable_Port_SetToAlternateMode_Start)
#undef SchM_Schedulable_Port_SetToAlternateMode_Start
extern void SchM_Schedulable_Port_SetToAlternateMode_Start(void);
#else
#define SchM_Schedulable_Port_SetToAlternateMode_Start() ((void)(0))
#endif /* SchM_Schedulable_Port_SetToAlternateMode_Start */

#if defined(SchM_Schedulable_Port_SetToDioMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Port_SetToDioMode_Return
#endif
#if defined(SchM_Schedulable_Port_SetToDioMode_Return)
#undef SchM_Schedulable_Port_SetToDioMode_Return
extern void SchM_Schedulable_Port_SetToDioMode_Return(void);
#else
#define SchM_Schedulable_Port_SetToDioMode_Return() ((void)(0))
#endif /* SchM_Schedulable_Port_SetToDioMode_Return */

#if defined(SchM_Schedulable_Port_SetToDioMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Port_SetToDioMode_Start
#endif
#if defined(SchM_Schedulable_Port_SetToDioMode_Start)
#undef SchM_Schedulable_Port_SetToDioMode_Start
extern void SchM_Schedulable_Port_SetToDioMode_Start(void);
#else
#define SchM_Schedulable_Port_SetToDioMode_Start() ((void)(0))
#endif /* SchM_Schedulable_Port_SetToDioMode_Start */

#if defined(SchM_Schedulable_Port_SetTrigger_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Port_SetTrigger_Return
#endif
#if defined(SchM_Schedulable_Port_SetTrigger_Return)
#undef SchM_Schedulable_Port_SetTrigger_Return
extern void SchM_Schedulable_Port_SetTrigger_Return(void);
#else
#define SchM_Schedulable_Port_SetTrigger_Return() ((void)(0))
#endif /* SchM_Schedulable_Port_SetTrigger_Return */

#if defined(SchM_Schedulable_Port_SetTrigger_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Port_SetTrigger_Start
#endif
#if defined(SchM_Schedulable_Port_SetTrigger_Start)
#undef SchM_Schedulable_Port_SetTrigger_Start
extern void SchM_Schedulable_Port_SetTrigger_Start(void);
#else
#define SchM_Schedulable_Port_SetTrigger_Start() ((void)(0))
#endif /* SchM_Schedulable_Port_SetTrigger_Start */

#if defined(SchM_Schedulable_Spi_AsyncTransmit_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_AsyncTransmit_Return
#endif
#if defined(SchM_Schedulable_Spi_AsyncTransmit_Return)
#undef SchM_Schedulable_Spi_AsyncTransmit_Return
extern void SchM_Schedulable_Spi_AsyncTransmit_Return(void);
#else
#define SchM_Schedulable_Spi_AsyncTransmit_Return() ((void)(0))
#endif /* SchM_Schedulable_Spi_AsyncTransmit_Return */

#if defined(SchM_Schedulable_Spi_AsyncTransmit_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_AsyncTransmit_Start
#endif
#if defined(SchM_Schedulable_Spi_AsyncTransmit_Start)
#undef SchM_Schedulable_Spi_AsyncTransmit_Start
extern void SchM_Schedulable_Spi_AsyncTransmit_Start(void);
#else
#define SchM_Schedulable_Spi_AsyncTransmit_Start() ((void)(0))
#endif /* SchM_Schedulable_Spi_AsyncTransmit_Start */

#if defined(SchM_Schedulable_Spi_Cancel_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_Cancel_Return
#endif
#if defined(SchM_Schedulable_Spi_Cancel_Return)
#undef SchM_Schedulable_Spi_Cancel_Return
extern void SchM_Schedulable_Spi_Cancel_Return(void);
#else
#define SchM_Schedulable_Spi_Cancel_Return() ((void)(0))
#endif /* SchM_Schedulable_Spi_Cancel_Return */

#if defined(SchM_Schedulable_Spi_Cancel_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_Cancel_Start
#endif
#if defined(SchM_Schedulable_Spi_Cancel_Start)
#undef SchM_Schedulable_Spi_Cancel_Start
extern void SchM_Schedulable_Spi_Cancel_Start(void);
#else
#define SchM_Schedulable_Spi_Cancel_Start() ((void)(0))
#endif /* SchM_Schedulable_Spi_Cancel_Start */

#if defined(SchM_Schedulable_Spi_ChangeOvsSetting_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_ChangeOvsSetting_Return
#endif
#if defined(SchM_Schedulable_Spi_ChangeOvsSetting_Return)
#undef SchM_Schedulable_Spi_ChangeOvsSetting_Return
extern void SchM_Schedulable_Spi_ChangeOvsSetting_Return(void);
#else
#define SchM_Schedulable_Spi_ChangeOvsSetting_Return() ((void)(0))
#endif /* SchM_Schedulable_Spi_ChangeOvsSetting_Return */

#if defined(SchM_Schedulable_Spi_ChangeOvsSetting_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_ChangeOvsSetting_Start
#endif
#if defined(SchM_Schedulable_Spi_ChangeOvsSetting_Start)
#undef SchM_Schedulable_Spi_ChangeOvsSetting_Start
extern void SchM_Schedulable_Spi_ChangeOvsSetting_Start(void);
#else
#define SchM_Schedulable_Spi_ChangeOvsSetting_Start() ((void)(0))
#endif /* SchM_Schedulable_Spi_ChangeOvsSetting_Start */

#if defined(SchM_Schedulable_Spi_DeInit_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_DeInit_Return
#endif
#if defined(SchM_Schedulable_Spi_DeInit_Return)
#undef SchM_Schedulable_Spi_DeInit_Return
extern void SchM_Schedulable_Spi_DeInit_Return(void);
#else
#define SchM_Schedulable_Spi_DeInit_Return() ((void)(0))
#endif /* SchM_Schedulable_Spi_DeInit_Return */

#if defined(SchM_Schedulable_Spi_DeInit_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_DeInit_Start
#endif
#if defined(SchM_Schedulable_Spi_DeInit_Start)
#undef SchM_Schedulable_Spi_DeInit_Start
extern void SchM_Schedulable_Spi_DeInit_Start(void);
#else
#define SchM_Schedulable_Spi_DeInit_Start() ((void)(0))
#endif /* SchM_Schedulable_Spi_DeInit_Start */

#if defined(SchM_Schedulable_Spi_GetBufferStatus_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_GetBufferStatus_Return
#endif
#if defined(SchM_Schedulable_Spi_GetBufferStatus_Return)
#undef SchM_Schedulable_Spi_GetBufferStatus_Return
extern void SchM_Schedulable_Spi_GetBufferStatus_Return(void);
#else
#define SchM_Schedulable_Spi_GetBufferStatus_Return() ((void)(0))
#endif /* SchM_Schedulable_Spi_GetBufferStatus_Return */

#if defined(SchM_Schedulable_Spi_GetBufferStatus_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_GetBufferStatus_Start
#endif
#if defined(SchM_Schedulable_Spi_GetBufferStatus_Start)
#undef SchM_Schedulable_Spi_GetBufferStatus_Start
extern void SchM_Schedulable_Spi_GetBufferStatus_Start(void);
#else
#define SchM_Schedulable_Spi_GetBufferStatus_Start() ((void)(0))
#endif /* SchM_Schedulable_Spi_GetBufferStatus_Start */

#if defined(SchM_Schedulable_Spi_GetHWUnitStatus_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_GetHWUnitStatus_Return
#endif
#if defined(SchM_Schedulable_Spi_GetHWUnitStatus_Return)
#undef SchM_Schedulable_Spi_GetHWUnitStatus_Return
extern void SchM_Schedulable_Spi_GetHWUnitStatus_Return(void);
#else
#define SchM_Schedulable_Spi_GetHWUnitStatus_Return() ((void)(0))
#endif /* SchM_Schedulable_Spi_GetHWUnitStatus_Return */

#if defined(SchM_Schedulable_Spi_GetHWUnitStatus_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_GetHWUnitStatus_Start
#endif
#if defined(SchM_Schedulable_Spi_GetHWUnitStatus_Start)
#undef SchM_Schedulable_Spi_GetHWUnitStatus_Start
extern void SchM_Schedulable_Spi_GetHWUnitStatus_Start(void);
#else
#define SchM_Schedulable_Spi_GetHWUnitStatus_Start() ((void)(0))
#endif /* SchM_Schedulable_Spi_GetHWUnitStatus_Start */

#if defined(SchM_Schedulable_Spi_GetJobResult_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_GetJobResult_Return
#endif
#if defined(SchM_Schedulable_Spi_GetJobResult_Return)
#undef SchM_Schedulable_Spi_GetJobResult_Return
extern void SchM_Schedulable_Spi_GetJobResult_Return(void);
#else
#define SchM_Schedulable_Spi_GetJobResult_Return() ((void)(0))
#endif /* SchM_Schedulable_Spi_GetJobResult_Return */

#if defined(SchM_Schedulable_Spi_GetJobResult_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_GetJobResult_Start
#endif
#if defined(SchM_Schedulable_Spi_GetJobResult_Start)
#undef SchM_Schedulable_Spi_GetJobResult_Start
extern void SchM_Schedulable_Spi_GetJobResult_Start(void);
#else
#define SchM_Schedulable_Spi_GetJobResult_Start() ((void)(0))
#endif /* SchM_Schedulable_Spi_GetJobResult_Start */

#if defined(SchM_Schedulable_Spi_GetSequenceResult_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_GetSequenceResult_Return
#endif
#if defined(SchM_Schedulable_Spi_GetSequenceResult_Return)
#undef SchM_Schedulable_Spi_GetSequenceResult_Return
extern void SchM_Schedulable_Spi_GetSequenceResult_Return(void);
#else
#define SchM_Schedulable_Spi_GetSequenceResult_Return() ((void)(0))
#endif /* SchM_Schedulable_Spi_GetSequenceResult_Return */

#if defined(SchM_Schedulable_Spi_GetSequenceResult_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_GetSequenceResult_Start
#endif
#if defined(SchM_Schedulable_Spi_GetSequenceResult_Start)
#undef SchM_Schedulable_Spi_GetSequenceResult_Start
extern void SchM_Schedulable_Spi_GetSequenceResult_Start(void);
#else
#define SchM_Schedulable_Spi_GetSequenceResult_Start() ((void)(0))
#endif /* SchM_Schedulable_Spi_GetSequenceResult_Start */

#if defined(SchM_Schedulable_Spi_GetStatus_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_GetStatus_Return
#endif
#if defined(SchM_Schedulable_Spi_GetStatus_Return)
#undef SchM_Schedulable_Spi_GetStatus_Return
extern void SchM_Schedulable_Spi_GetStatus_Return(void);
#else
#define SchM_Schedulable_Spi_GetStatus_Return() ((void)(0))
#endif /* SchM_Schedulable_Spi_GetStatus_Return */

#if defined(SchM_Schedulable_Spi_GetStatus_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_GetStatus_Start
#endif
#if defined(SchM_Schedulable_Spi_GetStatus_Start)
#undef SchM_Schedulable_Spi_GetStatus_Start
extern void SchM_Schedulable_Spi_GetStatus_Start(void);
#else
#define SchM_Schedulable_Spi_GetStatus_Start() ((void)(0))
#endif /* SchM_Schedulable_Spi_GetStatus_Start */

#if defined(SchM_Schedulable_Spi_GetVersionInfo_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_GetVersionInfo_Return
#endif
#if defined(SchM_Schedulable_Spi_GetVersionInfo_Return)
#undef SchM_Schedulable_Spi_GetVersionInfo_Return
extern void SchM_Schedulable_Spi_GetVersionInfo_Return(void);
#else
#define SchM_Schedulable_Spi_GetVersionInfo_Return() ((void)(0))
#endif /* SchM_Schedulable_Spi_GetVersionInfo_Return */

#if defined(SchM_Schedulable_Spi_GetVersionInfo_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_GetVersionInfo_Start
#endif
#if defined(SchM_Schedulable_Spi_GetVersionInfo_Start)
#undef SchM_Schedulable_Spi_GetVersionInfo_Start
extern void SchM_Schedulable_Spi_GetVersionInfo_Start(void);
#else
#define SchM_Schedulable_Spi_GetVersionInfo_Start() ((void)(0))
#endif /* SchM_Schedulable_Spi_GetVersionInfo_Start */

#if defined(SchM_Schedulable_Spi_Init_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_Init_Return
#endif
#if defined(SchM_Schedulable_Spi_Init_Return)
#undef SchM_Schedulable_Spi_Init_Return
extern void SchM_Schedulable_Spi_Init_Return(void);
#else
#define SchM_Schedulable_Spi_Init_Return() ((void)(0))
#endif /* SchM_Schedulable_Spi_Init_Return */

#if defined(SchM_Schedulable_Spi_Init_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_Init_Start
#endif
#if defined(SchM_Schedulable_Spi_Init_Start)
#undef SchM_Schedulable_Spi_Init_Start
extern void SchM_Schedulable_Spi_Init_Start(void);
#else
#define SchM_Schedulable_Spi_Init_Start() ((void)(0))
#endif /* SchM_Schedulable_Spi_Init_Start */

#if defined(SchM_Schedulable_Spi_Interrupt_SCB0_Cat1_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_Interrupt_SCB0_Cat1_Return
#endif
#if defined(SchM_Schedulable_Spi_Interrupt_SCB0_Cat1_Return)
#undef SchM_Schedulable_Spi_Interrupt_SCB0_Cat1_Return
extern void SchM_Schedulable_Spi_Interrupt_SCB0_Cat1_Return(void);
#else
#define SchM_Schedulable_Spi_Interrupt_SCB0_Cat1_Return() ((void)(0))
#endif /* SchM_Schedulable_Spi_Interrupt_SCB0_Cat1_Return */

#if defined(SchM_Schedulable_Spi_Interrupt_SCB0_Cat1_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_Interrupt_SCB0_Cat1_Start
#endif
#if defined(SchM_Schedulable_Spi_Interrupt_SCB0_Cat1_Start)
#undef SchM_Schedulable_Spi_Interrupt_SCB0_Cat1_Start
extern void SchM_Schedulable_Spi_Interrupt_SCB0_Cat1_Start(void);
#else
#define SchM_Schedulable_Spi_Interrupt_SCB0_Cat1_Start() ((void)(0))
#endif /* SchM_Schedulable_Spi_Interrupt_SCB0_Cat1_Start */

#if defined(SchM_Schedulable_Spi_Interrupt_SCB0_Cat2_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_Interrupt_SCB0_Cat2_Return
#endif
#if defined(SchM_Schedulable_Spi_Interrupt_SCB0_Cat2_Return)
#undef SchM_Schedulable_Spi_Interrupt_SCB0_Cat2_Return
extern void SchM_Schedulable_Spi_Interrupt_SCB0_Cat2_Return(void);
#else
#define SchM_Schedulable_Spi_Interrupt_SCB0_Cat2_Return() ((void)(0))
#endif /* SchM_Schedulable_Spi_Interrupt_SCB0_Cat2_Return */

#if defined(SchM_Schedulable_Spi_Interrupt_SCB0_Cat2_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_Interrupt_SCB0_Cat2_Start
#endif
#if defined(SchM_Schedulable_Spi_Interrupt_SCB0_Cat2_Start)
#undef SchM_Schedulable_Spi_Interrupt_SCB0_Cat2_Start
extern void SchM_Schedulable_Spi_Interrupt_SCB0_Cat2_Start(void);
#else
#define SchM_Schedulable_Spi_Interrupt_SCB0_Cat2_Start() ((void)(0))
#endif /* SchM_Schedulable_Spi_Interrupt_SCB0_Cat2_Start */

#if defined(SchM_Schedulable_Spi_MainFunction_Handling_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_MainFunction_Handling_Return
#endif
#if defined(SchM_Schedulable_Spi_MainFunction_Handling_Return)
#undef SchM_Schedulable_Spi_MainFunction_Handling_Return
extern void SchM_Schedulable_Spi_MainFunction_Handling_Return(void);
#else
#define SchM_Schedulable_Spi_MainFunction_Handling_Return() ((void)(0))
#endif /* SchM_Schedulable_Spi_MainFunction_Handling_Return */

#if defined(SchM_Schedulable_Spi_MainFunction_Handling_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_MainFunction_Handling_Start
#endif
#if defined(SchM_Schedulable_Spi_MainFunction_Handling_Start)
#undef SchM_Schedulable_Spi_MainFunction_Handling_Start
extern void SchM_Schedulable_Spi_MainFunction_Handling_Start(void);
#else
#define SchM_Schedulable_Spi_MainFunction_Handling_Start() ((void)(0))
#endif /* SchM_Schedulable_Spi_MainFunction_Handling_Start */

#if defined(SchM_Schedulable_Spi_ReadIB_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_ReadIB_Return
#endif
#if defined(SchM_Schedulable_Spi_ReadIB_Return)
#undef SchM_Schedulable_Spi_ReadIB_Return
extern void SchM_Schedulable_Spi_ReadIB_Return(void);
#else
#define SchM_Schedulable_Spi_ReadIB_Return() ((void)(0))
#endif /* SchM_Schedulable_Spi_ReadIB_Return */

#if defined(SchM_Schedulable_Spi_ReadIB_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_ReadIB_Start
#endif
#if defined(SchM_Schedulable_Spi_ReadIB_Start)
#undef SchM_Schedulable_Spi_ReadIB_Start
extern void SchM_Schedulable_Spi_ReadIB_Start(void);
#else
#define SchM_Schedulable_Spi_ReadIB_Start() ((void)(0))
#endif /* SchM_Schedulable_Spi_ReadIB_Start */

#if defined(SchM_Schedulable_Spi_SetAsyncMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_SetAsyncMode_Return
#endif
#if defined(SchM_Schedulable_Spi_SetAsyncMode_Return)
#undef SchM_Schedulable_Spi_SetAsyncMode_Return
extern void SchM_Schedulable_Spi_SetAsyncMode_Return(void);
#else
#define SchM_Schedulable_Spi_SetAsyncMode_Return() ((void)(0))
#endif /* SchM_Schedulable_Spi_SetAsyncMode_Return */

#if defined(SchM_Schedulable_Spi_SetAsyncMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_SetAsyncMode_Start
#endif
#if defined(SchM_Schedulable_Spi_SetAsyncMode_Start)
#undef SchM_Schedulable_Spi_SetAsyncMode_Start
extern void SchM_Schedulable_Spi_SetAsyncMode_Start(void);
#else
#define SchM_Schedulable_Spi_SetAsyncMode_Start() ((void)(0))
#endif /* SchM_Schedulable_Spi_SetAsyncMode_Start */

#if defined(SchM_Schedulable_Spi_SetupEB_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_SetupEB_Return
#endif
#if defined(SchM_Schedulable_Spi_SetupEB_Return)
#undef SchM_Schedulable_Spi_SetupEB_Return
extern void SchM_Schedulable_Spi_SetupEB_Return(void);
#else
#define SchM_Schedulable_Spi_SetupEB_Return() ((void)(0))
#endif /* SchM_Schedulable_Spi_SetupEB_Return */

#if defined(SchM_Schedulable_Spi_SetupEB_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_SetupEB_Start
#endif
#if defined(SchM_Schedulable_Spi_SetupEB_Start)
#undef SchM_Schedulable_Spi_SetupEB_Start
extern void SchM_Schedulable_Spi_SetupEB_Start(void);
#else
#define SchM_Schedulable_Spi_SetupEB_Start() ((void)(0))
#endif /* SchM_Schedulable_Spi_SetupEB_Start */

#if defined(SchM_Schedulable_Spi_SyncTransmit_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_SyncTransmit_Return
#endif
#if defined(SchM_Schedulable_Spi_SyncTransmit_Return)
#undef SchM_Schedulable_Spi_SyncTransmit_Return
extern void SchM_Schedulable_Spi_SyncTransmit_Return(void);
#else
#define SchM_Schedulable_Spi_SyncTransmit_Return() ((void)(0))
#endif /* SchM_Schedulable_Spi_SyncTransmit_Return */

#if defined(SchM_Schedulable_Spi_SyncTransmit_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_SyncTransmit_Start
#endif
#if defined(SchM_Schedulable_Spi_SyncTransmit_Start)
#undef SchM_Schedulable_Spi_SyncTransmit_Start
extern void SchM_Schedulable_Spi_SyncTransmit_Start(void);
#else
#define SchM_Schedulable_Spi_SyncTransmit_Start() ((void)(0))
#endif /* SchM_Schedulable_Spi_SyncTransmit_Start */

#if defined(SchM_Schedulable_Spi_Terminate_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_Terminate_Return
#endif
#if defined(SchM_Schedulable_Spi_Terminate_Return)
#undef SchM_Schedulable_Spi_Terminate_Return
extern void SchM_Schedulable_Spi_Terminate_Return(void);
#else
#define SchM_Schedulable_Spi_Terminate_Return() ((void)(0))
#endif /* SchM_Schedulable_Spi_Terminate_Return */

#if defined(SchM_Schedulable_Spi_Terminate_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_Terminate_Start
#endif
#if defined(SchM_Schedulable_Spi_Terminate_Start)
#undef SchM_Schedulable_Spi_Terminate_Start
extern void SchM_Schedulable_Spi_Terminate_Start(void);
#else
#define SchM_Schedulable_Spi_Terminate_Start() ((void)(0))
#endif /* SchM_Schedulable_Spi_Terminate_Start */

#if defined(SchM_Schedulable_Spi_WriteIB_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_WriteIB_Return
#endif
#if defined(SchM_Schedulable_Spi_WriteIB_Return)
#undef SchM_Schedulable_Spi_WriteIB_Return
extern void SchM_Schedulable_Spi_WriteIB_Return(void);
#else
#define SchM_Schedulable_Spi_WriteIB_Return() ((void)(0))
#endif /* SchM_Schedulable_Spi_WriteIB_Return */

#if defined(SchM_Schedulable_Spi_WriteIB_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Spi_WriteIB_Start
#endif
#if defined(SchM_Schedulable_Spi_WriteIB_Start)
#undef SchM_Schedulable_Spi_WriteIB_Start
extern void SchM_Schedulable_Spi_WriteIB_Start(void);
#else
#define SchM_Schedulable_Spi_WriteIB_Start() ((void)(0))
#endif /* SchM_Schedulable_Spi_WriteIB_Start */

#if defined(SchM_Schedulable_WdgM_CheckpointReached_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_WdgM_CheckpointReached_Return
#endif
#if defined(SchM_Schedulable_WdgM_CheckpointReached_Return)
#undef SchM_Schedulable_WdgM_CheckpointReached_Return
extern void SchM_Schedulable_WdgM_CheckpointReached_Return(void);
#else
#define SchM_Schedulable_WdgM_CheckpointReached_Return() ((void)(0))
#endif /* SchM_Schedulable_WdgM_CheckpointReached_Return */

#if defined(SchM_Schedulable_WdgM_CheckpointReached_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_WdgM_CheckpointReached_Start
#endif
#if defined(SchM_Schedulable_WdgM_CheckpointReached_Start)
#undef SchM_Schedulable_WdgM_CheckpointReached_Start
extern void SchM_Schedulable_WdgM_CheckpointReached_Start(void);
#else
#define SchM_Schedulable_WdgM_CheckpointReached_Start() ((void)(0))
#endif /* SchM_Schedulable_WdgM_CheckpointReached_Start */

#if defined(SchM_Schedulable_WdgM_DeInit_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_WdgM_DeInit_Return
#endif
#if defined(SchM_Schedulable_WdgM_DeInit_Return)
#undef SchM_Schedulable_WdgM_DeInit_Return
extern void SchM_Schedulable_WdgM_DeInit_Return(void);
#else
#define SchM_Schedulable_WdgM_DeInit_Return() ((void)(0))
#endif /* SchM_Schedulable_WdgM_DeInit_Return */

#if defined(SchM_Schedulable_WdgM_DeInit_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_WdgM_DeInit_Start
#endif
#if defined(SchM_Schedulable_WdgM_DeInit_Start)
#undef SchM_Schedulable_WdgM_DeInit_Start
extern void SchM_Schedulable_WdgM_DeInit_Start(void);
#else
#define SchM_Schedulable_WdgM_DeInit_Start() ((void)(0))
#endif /* SchM_Schedulable_WdgM_DeInit_Start */

#if defined(SchM_Schedulable_WdgM_GetFirstExpiredSEID_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_WdgM_GetFirstExpiredSEID_Return
#endif
#if defined(SchM_Schedulable_WdgM_GetFirstExpiredSEID_Return)
#undef SchM_Schedulable_WdgM_GetFirstExpiredSEID_Return
extern void SchM_Schedulable_WdgM_GetFirstExpiredSEID_Return(void);
#else
#define SchM_Schedulable_WdgM_GetFirstExpiredSEID_Return() ((void)(0))
#endif /* SchM_Schedulable_WdgM_GetFirstExpiredSEID_Return */

#if defined(SchM_Schedulable_WdgM_GetFirstExpiredSEID_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_WdgM_GetFirstExpiredSEID_Start
#endif
#if defined(SchM_Schedulable_WdgM_GetFirstExpiredSEID_Start)
#undef SchM_Schedulable_WdgM_GetFirstExpiredSEID_Start
extern void SchM_Schedulable_WdgM_GetFirstExpiredSEID_Start(void);
#else
#define SchM_Schedulable_WdgM_GetFirstExpiredSEID_Start() ((void)(0))
#endif /* SchM_Schedulable_WdgM_GetFirstExpiredSEID_Start */

#if defined(SchM_Schedulable_WdgM_GetGlobalStatus_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_WdgM_GetGlobalStatus_Return
#endif
#if defined(SchM_Schedulable_WdgM_GetGlobalStatus_Return)
#undef SchM_Schedulable_WdgM_GetGlobalStatus_Return
extern void SchM_Schedulable_WdgM_GetGlobalStatus_Return(void);
#else
#define SchM_Schedulable_WdgM_GetGlobalStatus_Return() ((void)(0))
#endif /* SchM_Schedulable_WdgM_GetGlobalStatus_Return */

#if defined(SchM_Schedulable_WdgM_GetGlobalStatus_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_WdgM_GetGlobalStatus_Start
#endif
#if defined(SchM_Schedulable_WdgM_GetGlobalStatus_Start)
#undef SchM_Schedulable_WdgM_GetGlobalStatus_Start
extern void SchM_Schedulable_WdgM_GetGlobalStatus_Start(void);
#else
#define SchM_Schedulable_WdgM_GetGlobalStatus_Start() ((void)(0))
#endif /* SchM_Schedulable_WdgM_GetGlobalStatus_Start */

#if defined(SchM_Schedulable_WdgM_GetLocalStatus_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_WdgM_GetLocalStatus_Return
#endif
#if defined(SchM_Schedulable_WdgM_GetLocalStatus_Return)
#undef SchM_Schedulable_WdgM_GetLocalStatus_Return
extern void SchM_Schedulable_WdgM_GetLocalStatus_Return(void);
#else
#define SchM_Schedulable_WdgM_GetLocalStatus_Return() ((void)(0))
#endif /* SchM_Schedulable_WdgM_GetLocalStatus_Return */

#if defined(SchM_Schedulable_WdgM_GetLocalStatus_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_WdgM_GetLocalStatus_Start
#endif
#if defined(SchM_Schedulable_WdgM_GetLocalStatus_Start)
#undef SchM_Schedulable_WdgM_GetLocalStatus_Start
extern void SchM_Schedulable_WdgM_GetLocalStatus_Start(void);
#else
#define SchM_Schedulable_WdgM_GetLocalStatus_Start() ((void)(0))
#endif /* SchM_Schedulable_WdgM_GetLocalStatus_Start */

#if defined(SchM_Schedulable_WdgM_GetMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_WdgM_GetMode_Return
#endif
#if defined(SchM_Schedulable_WdgM_GetMode_Return)
#undef SchM_Schedulable_WdgM_GetMode_Return
extern void SchM_Schedulable_WdgM_GetMode_Return(void);
#else
#define SchM_Schedulable_WdgM_GetMode_Return() ((void)(0))
#endif /* SchM_Schedulable_WdgM_GetMode_Return */

#if defined(SchM_Schedulable_WdgM_GetMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_WdgM_GetMode_Start
#endif
#if defined(SchM_Schedulable_WdgM_GetMode_Start)
#undef SchM_Schedulable_WdgM_GetMode_Start
extern void SchM_Schedulable_WdgM_GetMode_Start(void);
#else
#define SchM_Schedulable_WdgM_GetMode_Start() ((void)(0))
#endif /* SchM_Schedulable_WdgM_GetMode_Start */

#if defined(SchM_Schedulable_WdgM_GetVersionInfo_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_WdgM_GetVersionInfo_Return
#endif
#if defined(SchM_Schedulable_WdgM_GetVersionInfo_Return)
#undef SchM_Schedulable_WdgM_GetVersionInfo_Return
extern void SchM_Schedulable_WdgM_GetVersionInfo_Return(void);
#else
#define SchM_Schedulable_WdgM_GetVersionInfo_Return() ((void)(0))
#endif /* SchM_Schedulable_WdgM_GetVersionInfo_Return */

#if defined(SchM_Schedulable_WdgM_GetVersionInfo_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_WdgM_GetVersionInfo_Start
#endif
#if defined(SchM_Schedulable_WdgM_GetVersionInfo_Start)
#undef SchM_Schedulable_WdgM_GetVersionInfo_Start
extern void SchM_Schedulable_WdgM_GetVersionInfo_Start(void);
#else
#define SchM_Schedulable_WdgM_GetVersionInfo_Start() ((void)(0))
#endif /* SchM_Schedulable_WdgM_GetVersionInfo_Start */

#if defined(SchM_Schedulable_WdgM_Init_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_WdgM_Init_Return
#endif
#if defined(SchM_Schedulable_WdgM_Init_Return)
#undef SchM_Schedulable_WdgM_Init_Return
extern void SchM_Schedulable_WdgM_Init_Return(void);
#else
#define SchM_Schedulable_WdgM_Init_Return() ((void)(0))
#endif /* SchM_Schedulable_WdgM_Init_Return */

#if defined(SchM_Schedulable_WdgM_Init_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_WdgM_Init_Start
#endif
#if defined(SchM_Schedulable_WdgM_Init_Start)
#undef SchM_Schedulable_WdgM_Init_Start
extern void SchM_Schedulable_WdgM_Init_Start(void);
#else
#define SchM_Schedulable_WdgM_Init_Start() ((void)(0))
#endif /* SchM_Schedulable_WdgM_Init_Start */

#if defined(SchM_Schedulable_WdgM_MainFunction_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_WdgM_MainFunction_Return
#endif
#if defined(SchM_Schedulable_WdgM_MainFunction_Return)
#undef SchM_Schedulable_WdgM_MainFunction_Return
extern void SchM_Schedulable_WdgM_MainFunction_Return(void);
#else
#define SchM_Schedulable_WdgM_MainFunction_Return() ((void)(0))
#endif /* SchM_Schedulable_WdgM_MainFunction_Return */

#if defined(SchM_Schedulable_WdgM_MainFunction_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_WdgM_MainFunction_Start
#endif
#if defined(SchM_Schedulable_WdgM_MainFunction_Start)
#undef SchM_Schedulable_WdgM_MainFunction_Start
extern void SchM_Schedulable_WdgM_MainFunction_Start(void);
#else
#define SchM_Schedulable_WdgM_MainFunction_Start() ((void)(0))
#endif /* SchM_Schedulable_WdgM_MainFunction_Start */

#if defined(SchM_Schedulable_WdgM_PerformReset_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_WdgM_PerformReset_Return
#endif
#if defined(SchM_Schedulable_WdgM_PerformReset_Return)
#undef SchM_Schedulable_WdgM_PerformReset_Return
extern void SchM_Schedulable_WdgM_PerformReset_Return(void);
#else
#define SchM_Schedulable_WdgM_PerformReset_Return() ((void)(0))
#endif /* SchM_Schedulable_WdgM_PerformReset_Return */

#if defined(SchM_Schedulable_WdgM_PerformReset_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_WdgM_PerformReset_Start
#endif
#if defined(SchM_Schedulable_WdgM_PerformReset_Start)
#undef SchM_Schedulable_WdgM_PerformReset_Start
extern void SchM_Schedulable_WdgM_PerformReset_Start(void);
#else
#define SchM_Schedulable_WdgM_PerformReset_Start() ((void)(0))
#endif /* SchM_Schedulable_WdgM_PerformReset_Start */

#if defined(SchM_Schedulable_WdgM_SetMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_WdgM_SetMode_Return
#endif
#if defined(SchM_Schedulable_WdgM_SetMode_Return)
#undef SchM_Schedulable_WdgM_SetMode_Return
extern void SchM_Schedulable_WdgM_SetMode_Return(void);
#else
#define SchM_Schedulable_WdgM_SetMode_Return() ((void)(0))
#endif /* SchM_Schedulable_WdgM_SetMode_Return */

#if defined(SchM_Schedulable_WdgM_SetMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_WdgM_SetMode_Start
#endif
#if defined(SchM_Schedulable_WdgM_SetMode_Start)
#undef SchM_Schedulable_WdgM_SetMode_Start
extern void SchM_Schedulable_WdgM_SetMode_Start(void);
#else
#define SchM_Schedulable_WdgM_SetMode_Start() ((void)(0))
#endif /* SchM_Schedulable_WdgM_SetMode_Start */

#if defined(SchM_Schedulable_Wdg_66_IA_66_IA_GetVersionInfo_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Wdg_66_IA_66_IA_GetVersionInfo_Return
#endif
#if defined(SchM_Schedulable_Wdg_66_IA_66_IA_GetVersionInfo_Return)
#undef SchM_Schedulable_Wdg_66_IA_66_IA_GetVersionInfo_Return
extern void SchM_Schedulable_Wdg_66_IA_66_IA_GetVersionInfo_Return(void);
#else
#define SchM_Schedulable_Wdg_66_IA_66_IA_GetVersionInfo_Return() ((void)(0))
#endif /* SchM_Schedulable_Wdg_66_IA_66_IA_GetVersionInfo_Return */

#if defined(SchM_Schedulable_Wdg_66_IA_66_IA_GetVersionInfo_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Wdg_66_IA_66_IA_GetVersionInfo_Start
#endif
#if defined(SchM_Schedulable_Wdg_66_IA_66_IA_GetVersionInfo_Start)
#undef SchM_Schedulable_Wdg_66_IA_66_IA_GetVersionInfo_Start
extern void SchM_Schedulable_Wdg_66_IA_66_IA_GetVersionInfo_Start(void);
#else
#define SchM_Schedulable_Wdg_66_IA_66_IA_GetVersionInfo_Start() ((void)(0))
#endif /* SchM_Schedulable_Wdg_66_IA_66_IA_GetVersionInfo_Start */

#if defined(SchM_Schedulable_Wdg_66_IA_66_IA_Init_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Wdg_66_IA_66_IA_Init_Return
#endif
#if defined(SchM_Schedulable_Wdg_66_IA_66_IA_Init_Return)
#undef SchM_Schedulable_Wdg_66_IA_66_IA_Init_Return
extern void SchM_Schedulable_Wdg_66_IA_66_IA_Init_Return(void);
#else
#define SchM_Schedulable_Wdg_66_IA_66_IA_Init_Return() ((void)(0))
#endif /* SchM_Schedulable_Wdg_66_IA_66_IA_Init_Return */

#if defined(SchM_Schedulable_Wdg_66_IA_66_IA_Init_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Wdg_66_IA_66_IA_Init_Start
#endif
#if defined(SchM_Schedulable_Wdg_66_IA_66_IA_Init_Start)
#undef SchM_Schedulable_Wdg_66_IA_66_IA_Init_Start
extern void SchM_Schedulable_Wdg_66_IA_66_IA_Init_Start(void);
#else
#define SchM_Schedulable_Wdg_66_IA_66_IA_Init_Start() ((void)(0))
#endif /* SchM_Schedulable_Wdg_66_IA_66_IA_Init_Start */

#if defined(SchM_Schedulable_Wdg_66_IA_66_IA_SetMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Wdg_66_IA_66_IA_SetMode_Return
#endif
#if defined(SchM_Schedulable_Wdg_66_IA_66_IA_SetMode_Return)
#undef SchM_Schedulable_Wdg_66_IA_66_IA_SetMode_Return
extern void SchM_Schedulable_Wdg_66_IA_66_IA_SetMode_Return(void);
#else
#define SchM_Schedulable_Wdg_66_IA_66_IA_SetMode_Return() ((void)(0))
#endif /* SchM_Schedulable_Wdg_66_IA_66_IA_SetMode_Return */

#if defined(SchM_Schedulable_Wdg_66_IA_66_IA_SetMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Wdg_66_IA_66_IA_SetMode_Start
#endif
#if defined(SchM_Schedulable_Wdg_66_IA_66_IA_SetMode_Start)
#undef SchM_Schedulable_Wdg_66_IA_66_IA_SetMode_Start
extern void SchM_Schedulable_Wdg_66_IA_66_IA_SetMode_Start(void);
#else
#define SchM_Schedulable_Wdg_66_IA_66_IA_SetMode_Start() ((void)(0))
#endif /* SchM_Schedulable_Wdg_66_IA_66_IA_SetMode_Start */

#if defined(SchM_Schedulable_Wdg_66_IA_66_IA_SetTriggerCondition_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Wdg_66_IA_66_IA_SetTriggerCondition_Return
#endif
#if defined(SchM_Schedulable_Wdg_66_IA_66_IA_SetTriggerCondition_Return)
#undef SchM_Schedulable_Wdg_66_IA_66_IA_SetTriggerCondition_Return
extern void SchM_Schedulable_Wdg_66_IA_66_IA_SetTriggerCondition_Return(void);
#else
#define SchM_Schedulable_Wdg_66_IA_66_IA_SetTriggerCondition_Return() ((void)(0))
#endif /* SchM_Schedulable_Wdg_66_IA_66_IA_SetTriggerCondition_Return */

#if defined(SchM_Schedulable_Wdg_66_IA_66_IA_SetTriggerCondition_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_Schedulable_Wdg_66_IA_66_IA_SetTriggerCondition_Start
#endif
#if defined(SchM_Schedulable_Wdg_66_IA_66_IA_SetTriggerCondition_Start)
#undef SchM_Schedulable_Wdg_66_IA_66_IA_SetTriggerCondition_Start
extern void SchM_Schedulable_Wdg_66_IA_66_IA_SetTriggerCondition_Start(void);
#else
#define SchM_Schedulable_Wdg_66_IA_66_IA_SetTriggerCondition_Start() ((void)(0))
#endif /* SchM_Schedulable_Wdg_66_IA_66_IA_SetTriggerCondition_Start */

#if defined(SchM_StartHook_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_StartHook_Return
#endif
#if defined(SchM_StartHook_Return)
#undef SchM_StartHook_Return
extern void SchM_StartHook_Return(void);
#else
#define SchM_StartHook_Return() ((void)(0))
#endif /* SchM_StartHook_Return */

#if defined(SchM_StartHook_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_StartHook_Start
#endif
#if defined(SchM_StartHook_Start)
#undef SchM_StartHook_Start
extern void SchM_StartHook_Start(void);
#else
#define SchM_StartHook_Start() ((void)(0))
#endif /* SchM_StartHook_Start */

#if defined(SchM_StartTimingHook_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_StartTimingHook_Return
#endif
#if defined(SchM_StartTimingHook_Return)
#undef SchM_StartTimingHook_Return
extern void SchM_StartTimingHook_Return(void);
#else
#define SchM_StartTimingHook_Return() ((void)(0))
#endif /* SchM_StartTimingHook_Return */

#if defined(SchM_StartTimingHook_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_StartTimingHook_Start
#endif
#if defined(SchM_StartTimingHook_Start)
#undef SchM_StartTimingHook_Start
extern void SchM_StartTimingHook_Start(void);
#else
#define SchM_StartTimingHook_Start() ((void)(0))
#endif /* SchM_StartTimingHook_Start */

#if defined(SchM_SwitchHook_BswM_modeSwitchPort_CurrentMode_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_SwitchHook_BswM_modeSwitchPort_CurrentMode_Return
#endif
#if defined(SchM_SwitchHook_BswM_modeSwitchPort_CurrentMode_Return)
#undef SchM_SwitchHook_BswM_modeSwitchPort_CurrentMode_Return
extern void SchM_SwitchHook_BswM_modeSwitchPort_CurrentMode_Return(CONST(EcuM_StateType, RTE_APPL_CONST) Data);
#else
#define SchM_SwitchHook_BswM_modeSwitchPort_CurrentMode_Return(Data) ((void)(0))
#endif /* SchM_SwitchHook_BswM_modeSwitchPort_CurrentMode_Return */

#if defined(SchM_SwitchHook_BswM_modeSwitchPort_CurrentMode_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_SwitchHook_BswM_modeSwitchPort_CurrentMode_Start
#endif
#if defined(SchM_SwitchHook_BswM_modeSwitchPort_CurrentMode_Start)
#undef SchM_SwitchHook_BswM_modeSwitchPort_CurrentMode_Start
extern void SchM_SwitchHook_BswM_modeSwitchPort_CurrentMode_Start(CONST(EcuM_StateType, RTE_APPL_CONST) Data);
#else
#define SchM_SwitchHook_BswM_modeSwitchPort_CurrentMode_Start(Data) ((void)(0))
#endif /* SchM_SwitchHook_BswM_modeSwitchPort_CurrentMode_Start */

#if defined(SchM_SwitchHook_Dcm_DcmApplicationUpdated_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_SwitchHook_Dcm_DcmApplicationUpdated_Return
#endif
#if defined(SchM_SwitchHook_Dcm_DcmApplicationUpdated_Return)
#undef SchM_SwitchHook_Dcm_DcmApplicationUpdated_Return
extern void SchM_SwitchHook_Dcm_DcmApplicationUpdated_Return(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define SchM_SwitchHook_Dcm_DcmApplicationUpdated_Return(Data) ((void)(0))
#endif /* SchM_SwitchHook_Dcm_DcmApplicationUpdated_Return */

#if defined(SchM_SwitchHook_Dcm_DcmApplicationUpdated_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_SwitchHook_Dcm_DcmApplicationUpdated_Start
#endif
#if defined(SchM_SwitchHook_Dcm_DcmApplicationUpdated_Start)
#undef SchM_SwitchHook_Dcm_DcmApplicationUpdated_Start
extern void SchM_SwitchHook_Dcm_DcmApplicationUpdated_Start(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define SchM_SwitchHook_Dcm_DcmApplicationUpdated_Start(Data) ((void)(0))
#endif /* SchM_SwitchHook_Dcm_DcmApplicationUpdated_Start */

#if defined(SchM_SwitchHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_SwitchHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Return
#endif
#if defined(SchM_SwitchHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Return)
#undef SchM_SwitchHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Return
extern void SchM_SwitchHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Return(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define SchM_SwitchHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Return(Data) ((void)(0))
#endif /* SchM_SwitchHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Return */

#if defined(SchM_SwitchHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_SwitchHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Start
#endif
#if defined(SchM_SwitchHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Start)
#undef SchM_SwitchHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Start
extern void SchM_SwitchHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Start(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define SchM_SwitchHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Start(Data) ((void)(0))
#endif /* SchM_SwitchHook_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1_Start */

#if defined(SchM_SwitchHook_Dcm_DcmControlDTCSetting_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_SwitchHook_Dcm_DcmControlDTCSetting_Return
#endif
#if defined(SchM_SwitchHook_Dcm_DcmControlDTCSetting_Return)
#undef SchM_SwitchHook_Dcm_DcmControlDTCSetting_Return
extern void SchM_SwitchHook_Dcm_DcmControlDTCSetting_Return(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define SchM_SwitchHook_Dcm_DcmControlDTCSetting_Return(Data) ((void)(0))
#endif /* SchM_SwitchHook_Dcm_DcmControlDTCSetting_Return */

#if defined(SchM_SwitchHook_Dcm_DcmControlDTCSetting_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_SwitchHook_Dcm_DcmControlDTCSetting_Start
#endif
#if defined(SchM_SwitchHook_Dcm_DcmControlDTCSetting_Start)
#undef SchM_SwitchHook_Dcm_DcmControlDTCSetting_Start
extern void SchM_SwitchHook_Dcm_DcmControlDTCSetting_Start(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define SchM_SwitchHook_Dcm_DcmControlDTCSetting_Start(Data) ((void)(0))
#endif /* SchM_SwitchHook_Dcm_DcmControlDTCSetting_Start */

#if defined(SchM_SwitchHook_Dcm_DcmDiagnosticSessionControl_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_SwitchHook_Dcm_DcmDiagnosticSessionControl_Return
#endif
#if defined(SchM_SwitchHook_Dcm_DcmDiagnosticSessionControl_Return)
#undef SchM_SwitchHook_Dcm_DcmDiagnosticSessionControl_Return
extern void SchM_SwitchHook_Dcm_DcmDiagnosticSessionControl_Return(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define SchM_SwitchHook_Dcm_DcmDiagnosticSessionControl_Return(Data) ((void)(0))
#endif /* SchM_SwitchHook_Dcm_DcmDiagnosticSessionControl_Return */

#if defined(SchM_SwitchHook_Dcm_DcmDiagnosticSessionControl_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_SwitchHook_Dcm_DcmDiagnosticSessionControl_Start
#endif
#if defined(SchM_SwitchHook_Dcm_DcmDiagnosticSessionControl_Start)
#undef SchM_SwitchHook_Dcm_DcmDiagnosticSessionControl_Start
extern void SchM_SwitchHook_Dcm_DcmDiagnosticSessionControl_Start(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define SchM_SwitchHook_Dcm_DcmDiagnosticSessionControl_Start(Data) ((void)(0))
#endif /* SchM_SwitchHook_Dcm_DcmDiagnosticSessionControl_Start */

#if defined(SchM_SwitchHook_Dcm_DcmEcuReset_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_SwitchHook_Dcm_DcmEcuReset_Return
#endif
#if defined(SchM_SwitchHook_Dcm_DcmEcuReset_Return)
#undef SchM_SwitchHook_Dcm_DcmEcuReset_Return
extern void SchM_SwitchHook_Dcm_DcmEcuReset_Return(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define SchM_SwitchHook_Dcm_DcmEcuReset_Return(Data) ((void)(0))
#endif /* SchM_SwitchHook_Dcm_DcmEcuReset_Return */

#if defined(SchM_SwitchHook_Dcm_DcmEcuReset_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_SwitchHook_Dcm_DcmEcuReset_Start
#endif
#if defined(SchM_SwitchHook_Dcm_DcmEcuReset_Start)
#undef SchM_SwitchHook_Dcm_DcmEcuReset_Start
extern void SchM_SwitchHook_Dcm_DcmEcuReset_Start(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define SchM_SwitchHook_Dcm_DcmEcuReset_Start(Data) ((void)(0))
#endif /* SchM_SwitchHook_Dcm_DcmEcuReset_Start */

#if defined(SchM_SwitchHook_Dcm_DcmSecurityAccess_Return) && (RTE_VFB_TRACE == FALSE)
#undef SchM_SwitchHook_Dcm_DcmSecurityAccess_Return
#endif
#if defined(SchM_SwitchHook_Dcm_DcmSecurityAccess_Return)
#undef SchM_SwitchHook_Dcm_DcmSecurityAccess_Return
extern void SchM_SwitchHook_Dcm_DcmSecurityAccess_Return(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define SchM_SwitchHook_Dcm_DcmSecurityAccess_Return(Data) ((void)(0))
#endif /* SchM_SwitchHook_Dcm_DcmSecurityAccess_Return */

#if defined(SchM_SwitchHook_Dcm_DcmSecurityAccess_Start) && (RTE_VFB_TRACE == FALSE)
#undef SchM_SwitchHook_Dcm_DcmSecurityAccess_Start
#endif
#if defined(SchM_SwitchHook_Dcm_DcmSecurityAccess_Start)
#undef SchM_SwitchHook_Dcm_DcmSecurityAccess_Start
extern void SchM_SwitchHook_Dcm_DcmSecurityAccess_Start(CONST(uint8, RTE_APPL_CONST) Data);
#else
#define SchM_SwitchHook_Dcm_DcmSecurityAccess_Start(Data) ((void)(0))
#endif /* SchM_SwitchHook_Dcm_DcmSecurityAccess_Start */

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
