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
**  File Name : Rte_Type.h                                                    **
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
#ifndef RTE_TYPE_H
#define RTE_TYPE_H

/******************************************************************************/
/*                              Header Inclusion                              */
/******************************************************************************/
#include "Rte.h"

/******************************************************************************/
/*                Compatibility between C/C++ Languages Start                 */
/******************************************************************************/
#ifdef __cplusplus
extern "C" 
{

#endif

/******************************************************************************/
/*                  Type Definitions for AUTOSAR data types                   */
/******************************************************************************/
typedef unsigned char KeyM_ResultType;
typedef unsigned char Dcm_OpStatusType;
typedef unsigned char Csm_ResultType;
typedef unsigned char Crypto_VerifyResultType;
typedef unsigned char Crypto_OperationModeType;
typedef unsigned short ComM_UserHandleType;
typedef unsigned char BswM_StateManagerType;
typedef unsigned char BswM_ShutdownTargetType;
typedef unsigned char BswM_EcuModeTransition;
typedef unsigned long AUTOSAR_uint8_least;
typedef unsigned char AUTOSAR_uint8;
typedef unsigned long AUTOSAR_uint32_least;
typedef unsigned long AUTOSAR_uint32;
typedef unsigned long AUTOSAR_uint16_least;
typedef unsigned short AUTOSAR_uint16;
typedef signed long AUTOSAR_sint8_least;
typedef signed char AUTOSAR_sint8;
typedef signed long AUTOSAR_sint64;
typedef signed long AUTOSAR_sint32_least;
typedef signed long AUTOSAR_sint32;
typedef signed long AUTOSAR_sint16_least;
typedef signed short AUTOSAR_sint16;
typedef double AUTOSAR_float64;
typedef float AUTOSAR_float32;
typedef unsigned char AUTOSAR_boolean;
typedef uint16 WdgM_SupervisedEntityIdType;
typedef uint8 WdgM_ModeType;
typedef uint8 WdgM_LocalStatusType;
typedef uint8 WdgM_GlobalStatusType;
typedef uint16 WdgM_CheckpointIdType;
typedef uint8 KeyM_KeyCertNameDataType[14];
typedef const uint8 * KeyM_DataPtr;
typedef uint8 * KeyM_CryptoKeyDataType;
typedef const uint8 * KeyM_ConstCryptoKeyDataType;
typedef uint32 EcuM_WakeupSourceType;
typedef uint8 EcuM_UserType;
typedef uint32 EcuM_TimeType;
typedef uint8 EcuM_StateType;
typedef uint8 EcuM_ShutdownTargetType;
typedef uint16 EcuM_ShutdownModeType;
typedef uint8 EcuM_ShutdownCauseType;
typedef uint8 EcuM_ResetType;
typedef uint8 EcuM_RequestType;
typedef uint8 EcuM_BootTargetType;
typedef uint8 Dcm_SesCtrlType;
typedef uint8 Dcm_SeedArray_L1Type[4];
typedef uint8 Dcm_SecLevelType;
typedef uint8 Dcm_RequestDataArrayType[2049];
typedef uint8 Dcm_ProtocolType;
typedef uint8 Dcm_NegativeResponseCodeType;
typedef uint8 Dcm_KeyArray_L1Type[4];
typedef uint8 Dcm_InputOutputControlParameterType;
typedef uint8 Dcm_IOOperationResponseType;
typedef uint8 Dcm_DidSupportedType;
typedef uint8 Dcm_DataElement_Data_FF00H_ArrayType[1];
typedef Dcm_DataElement_Data_FF00H_ArrayType Dcm_DataElement_Data_FF00HType;
typedef uint8 Dcm_ConfirmationStatusType;
typedef uint8 Dcm_CertExpirationDateInfoType[3];
typedef uint8 Dcm_CertAuthorizationInfoType[4];
struct _Dcm_CertInfoType_ {
  Dcm_CertAuthorizationInfoType authorization;
  Dcm_CertExpirationDateInfoType expirationDate;
};
typedef struct _Dcm_CertInfoType_ Dcm_CertInfoType;

typedef Crypto_VerifyResultType * Csm_VerifyResultPtr;
typedef uint8 Csm_SignatureVerifyDataType_Crypto_SW[4096];
typedef uint8 Csm_SignatureVerifyCompareType_Crypto_SW[256];
typedef uint8 Csm_RandomGenerateResultType_Crypto_HSM[8];
typedef uint8 Csm_MacVerifyCompareType_Crypto_SW[128];
typedef uint32 * Csm_LengthPtr;
typedef uint8 Csm_KeyDataType_RandomSeed_L1[4];
typedef uint8 Csm_KeyDataType_Pkcs1_Asims_Public_key[260];
typedef uint8 Csm_KeyDataType_PBKDF2_TargetKey[32];
typedef uint8 Csm_KeyDataType_PBKDF2_Key[504];
typedef uint8 Csm_KeyDataType_Hash_Dummy_Fota[32];
typedef uint8 Csm_KeyDataType_Fota_MacVerify0Key[16];
typedef uint8 Csm_KeyDataType_Fota_Decrypt0Key[16];
typedef uint8 Csm_KeyDataType_CryptoKey_Dummy[32];
typedef uint8 Csm_HashResultType_Crypto_SW[32];
typedef uint8 Csm_HashDataType_Crypto_SW[4096];
typedef uint8 Csm_DecryptResultType_Crypto_SW[2048];
typedef uint8 Csm_DecryptDataType_Crypto_SW[2048];
typedef unsigned char * Csm_DataPtr;
typedef const unsigned char * Csm_ConstDataPtr;
typedef ComM_UserHandleType ComM_UserHandleSubArrayType_ComMChannel_FD_CAN_1[1];
struct _ComM_UserHandleArrayType_ComMChannel_FD_CAN_1_ {
  unsigned char numberOfRequesters;
  ComM_UserHandleSubArrayType_ComMChannel_FD_CAN_1 handleArray;
};
typedef struct _ComM_UserHandleArrayType_ComMChannel_FD_CAN_1_ ComM_UserHandleArrayType_ComMChannel_FD_CAN_1;

typedef uint8 ComM_ModeType;
typedef uint8 ComM_InhibitionStatusType;

/* declaration of the CallTrustedFunction parameter structure */

/******************************************************************************/
/*                         TransformerError structure                         */
/******************************************************************************/
typedef uint8 Rte_TransformerClass;
typedef uint8 Rte_TransformerErrorCode;

typedef struct STag_Rte_TransformerError
{
  Rte_TransformerErrorCode errorCode;
  Rte_TransformerClass transformerClass;
} Rte_TransformerError;

typedef struct
{
  uint16 clientId;
  uint16 sequenceCounter;
} Rte_Cs_TransactionHandleType;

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

