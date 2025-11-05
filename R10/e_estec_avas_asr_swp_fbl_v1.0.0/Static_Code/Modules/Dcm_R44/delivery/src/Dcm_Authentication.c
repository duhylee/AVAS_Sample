/*******************************************************************************
**                                                                            **
** (C) 2021 HYUNDAI AUTOEVER Corp.                                            **
** Confidential Proprietary Information. Distribution Limited.                **
** This source code is permitted to be used only in projects contracted       **
** with Hyundai Autoever, and any other use is prohibited.                    **
** If you use it for other purposes or change the source code,                **
** you may take legal responsibility.                                         **
** In this case, There is no warranty and technical support.                  **
**                                                                            **
**  SRC-MODULE: Dcm_Authentication.c                                          **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR Diagnostic Communication Manager Module               **
**                                                                            **
**  PURPOSE   : This file contains interfaces for service Authentication      **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: no                                           **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision     Date            By           Description                      **
********************************************************************************
** 0.0.1        15-Jun-2020     LanhLT       Initial Version                  **
** 0.0.2        16-Aug-2020     LanhLT       Changes made as per #14836       **
** 0.0.3        13-Oct-2020     LanhLT       Changes made as per #15766       **
** 0.0.4        02-Nov-2020     LanhLT       Changes made as per #16832       **
** 0.0.5        04-Dec-2020     LanhLT       Polyspace fixing as per #15175   **
** 0.0.6        14-Dec-2020     HueKM        Fix inclusion KeyM as per #17446 **
** 0.0.7        16-Dec-2020     HueKM        Mapping SUD API ID as per #17448 **
** 1.0.9        31-Mar-2023     LanhLT       Refer #CP44-1739                 **
** 1.1.0        12-Oct-2023     SY Kim       Refer #CP44-2768, #CP44-2676     **
** 1.2.0        06-Nov-2023     SY Kim       Refer #CP44-3194                 **
** 1.5.0        26-Jul-2024     HW Seo       Refer #CP44-4473                 **
** 1.5.1        31-Jul-2024     DanhTQ1      Refer #CP44-8409                 **
** 2.0.1        31-Mar-2025     HW Seo       Refer #CP44-16944, #CP44-13682,  **
**                                                 #CP44-17550                **
** 2.0.1_HF1    05-Jun-2025     JW Jeong     Refer #CP44STD-4156              **
** 2.0.1_HF3    31-Aug-2025     HW Seo       Refer #CP44STD-2933,             **
**                                                 #CP44STD-2942,             **
**                                                 #CP44STD-2953              **
*******************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Dcm.h"
#include "Dcm_Cfg.h"
#include "Dcm_Authentication.h"
#include "Dcm_PCTypes.h"
#include "Dcm_Ram.h"
#include "Dcm_DsdInternal.h"
#include "Dcm_Utils.h"
#include "Dcm_Validate.h"
#include "Dcm_Timer.h"
#include "Dcm_ReqRespHandling.h"

#if (DCM_AUTHENTICATION_SERVICE == STD_ON) 

#if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
#include "Dcm_Callout_SecureService.h"
#endif

#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
#include "KeyM.h"
#include "Dcm_KeyM.h"
#include "Dcm_Csm.h"
#endif

#include "Dcm_Externals.h"
#endif /* (DCM_AUTHENTICATION_SERVICE == STD_ON) in Include  */

/*******************************************************************************
**                     Types and Variables definition                         **
*******************************************************************************/
#if (DCM_AUTHENTICATION_SERVICE == STD_ON)

#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
/* It is not actual time value */
#define AUTHENTICATION_STATE_WRITEOUT_TIME (1000 * DCM_TASK_TIME)

#define GENERAL_NRC (Dcm_AuthenticationConfig.GeneralNrc)
#if (DCM_AUTHENTICATION_PERSIST_STATE_IN_NVM == STD_ON)
#define NVM_BLOCK_ID (Dcm_AuthenticationConfig.PersistStateNvMBlockId)
#endif /* End of (DCM_AUTHENTICATION_PERSIST_STATE_IN_NVM == STD_ON)*/
#define RAM_DATA_BLOCK (Dcm_GaaAuthenticationElementData)
#endif /* #if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO) */

#define UDS_SERVICE_ID_RANGE_LOW (0x10)
#define UDS_SERVICE_ID_AUTHENTICATION (0x29)

#define SUPPORT_COMUNICATION_CONFIGURATION (0x00)
#define AUTHENTICATION_DATA_MIN_LENGTH (0x0000)

/*AuthenticationReturnParameter*/
#define REQUEST_ACCEPTED (0x00)
#define GENERAL_REJECT (0x01)
#define AUTHENTICATION_CONFIGURATION_APCE (0x02)
#define AUTHENTICATION_CONFIGURATION_ARC_ASYM_CRYPTOGRAPHY (0x03)
#define AUTHENTICATION_CONFIGURATION_ARC_SYM_CRYPTOGRAPHY (0x04)
#define DE_AUTHENTICATION_SUCCESSFUL (0x10)
#define CERTIFICATE_VERIFIED_OWNERSHIP_VERIFICATION_NECESSERY (0x11)
#define OWNERSHIPVERIFIED_AUTHENTICATIONCOMPLETE  (0x12)
#define CERTIFICATE_VERIFIED (0x13)


#define DEFAULT_ASYNC_JOBID (0xFFFF)

enum {
  DE_AUTHENTICATE
  , VERIFY_CERTIFICATE_UNIDIRECTIONAL
  , VERIFY_CERTIFICATE_BIDIRECTIONAL
  , PROOF_OF_OWNERSHIP
  , TRANSMIT_CERTIFICATE
  , REQUEST_CHALLENGE_FOR_AUTHENTICATION
  , VERIFY_PROOF_OF_OWNERSHIP_UNIDIRECTIONAL
  , VERIFY_PROOF_OF_OWNERSHIP_BIDIRECTIONAL
  , AUTHENTICATION_CONFIGURATION
  , SUBFUNCTION_MAX_NUM
};

typedef P2FUNC(Std_ReturnType, DCM_CODE, Dcm_AuthProcessingFuncType) (
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode);

/*******************************************************************************
**             Variables of unspecified size that are initialized             **
*******************************************************************************/

#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"

#if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
VAR(Dcm_AuthenticationConnectionESInfoType, DCM_VAR) Dcm_GaaAuthenConnectionESInfo
  [DCM_AUTHENTICATION_CONNECTION_ES_NUM];
#endif

#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
/* SWS_Dcm_01477 SWS_Dcm_01479 */
VAR(Dcm_AuthenticationConnectionInfoType, DCM_VAR) Dcm_GaaAuthenConnectionInfo
  [DCM_AUTHENTICATION_CONNECTION_NUM];
#endif

#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"

#endif /* (DCM_AUTHENTICATION_SERVICE == STD_ON) in Types*/

/*******************************************************************************
**                      Static Functions Declaration                          **
*******************************************************************************/
#if (DCM_AUTHENTICATION_SERVICE == STD_ON)
#define DCM_START_SEC_CODE
#include "MemMap.h"

#if ((DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO) \
  && (DCM_AUTHENTICATION_PERSIST_STATE_MODE_RULE == STD_ON) \
  && (DCM_AUTHENTICATION_PERSIST_STATE_IN_NVM != STD_ON))
/* Functions to get persisted authentication states */
static FUNC(void, DCM_CODE) Dcm_GetPersistedAuthenticationStates(
  Dcm_OpStatusType OpStatus);

static FUNC(void, DCM_CODE) Dcm_GetPersistedAuthenticationStateInitial(
  uint8 AuthConIdx);

static FUNC(void, DCM_CODE) Dcm_GetPersistedAuthenticationStatePending(
  uint8 AuthConIdx);

static FUNC(void, DCM_CODE) Dcm_GetPersistedAuthenticationStateCancel(
  uint8 AuthConIdx);

static FUNC(boolean, DCM_CODE) Dcm_IsGetPersistedAuthStatesPending(void);

static FUNC(boolean, DCM_CODE) Dcm_IsGetPersistedAuthCertPending(
  uint8 AuthConIdx);

static FUNC(void, DCM_CODE) Dcm_WriteGetPersistedAuthCertPending(
  uint8 AuthConIdx, 
  boolean WriteVal);

#if (DCM_AUTHENTICATION_ONLY_PERFORM_SERVICE_PROCESSING != STD_ON)
static FUNC(void, DCM_CODE) Dcm_TransitIntoPersistedAuthenticationState(
  uint16 ConnectionId);
#endif

/* Functions to set persisted authentication state */
static FUNC(void, DCM_CODE) Dcm_SetPersistedAuthenticationState(
  Dcm_OpStatusType OpStatus,
  uint8 AuthConIdx);

static FUNC(void, DCM_CODE) Dcm_SetPersistedAuthenticationStateInitial(
  uint8 AuthConIdx);

static FUNC(void, DCM_CODE) Dcm_SetPersistedAuthenticationStatePending(
  uint8 AuthConIdx);

static FUNC(void, DCM_CODE) Dcm_SetPersistedAuthenticationStateCancel(
  uint8 AuthConIdx);

static FUNC(boolean, DCM_CODE) Dcm_IsSetPersistedAuthCertPending(
  uint8 AuthConIdx);

static FUNC(void, DCM_CODE) Dcm_WriteSetPersistedAuthCertPending(
  uint8 AuthConIdx,
  boolean WriteVal);
#endif /* ((DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)) \
        && (DCM_AUTHENTICATION_PERSIST_STATE_MODE_RULE == STD_ON) \
        && (DCM_AUTHENTICATION_PERSIST_STATE_IN_NVM != STD_ON)) */

#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(uint8, DCM_CODE) Dcm_GetCurrentAuthConnectionIdx(void);
#endif

#if ((DCM_AUTHENTICATION_USE_FALLBACK_TIMER == STD_ON) \
  && (0 < DCM_AUTHENTICATION_DEFAULT_SESSION_TIMEOUT))
static FUNC(boolean, DCM_CODE) Dcm_IsAnyConnectionInAuthenticatedState(void);
#endif

static FUNC(Dcm_DiagnosticServiceFunType, DCM_CODE) Dcm_GetAuthenServiceFunPtr(
  Dcm_SubServiceIdConfigConstPtrType pSubServiceCfg);

static FUNC(Std_ReturnType, DCM_CODE) Dcm_ProcessDeAuthenticate(
  Dcm_OpStatusType OpStatus
  , Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pErrorCode);

static FUNC(Std_ReturnType, DCM_CODE) Dcm_ProcessAuthenticationConfiguration(
  Dcm_OpStatusType OpStatus
  , Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pErrorCode);

static FUNC(Std_ReturnType, DCM_CODE) Dcm_ProcessNotSupport(
  Dcm_OpStatusType OpStatus
  , Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pErrorCode);

static FUNC(boolean, DCM_CODE) Dcm_IsServiceBypassAuthenticationCheck(
  Dcm_ServiceIdConfigConstPtrType pServiceCfg);

static FUNC(boolean, DCM_CODE) Dcm_VerifyAuthenticationRole(
  Dcm_AuthenticationRoleType AssignedRole
  , Dcm_AuthenticationRoleType ProvidedRole);

static FUNC(boolean, DCM_CODE) Dcm_ValidateAccessRightsWithWLServices(void);

static FUNC(boolean, DCM_CODE) Dcm_ValidateAccessRightsWithWLSubServices(void);

#if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
static FUNC(void, DCM_CODE) Dcm_AuthenticationESPendingProcessing(  
  Dcm_OpStatusType OpStatus,
  P2VAR(Dcm_MsgContextType, AUTOMATIC, DCM_APPL_DATA) pMsgContext);
#endif

#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
#if (DCM_AUTHENTICATION_GENERAL_NRC_MODE_RULE == STD_ON)
static FUNC(void, DCM_CODE) Dcm_CheckGeneralNrcModeRule(
  Dcm_NrcPtrType pErrorCode);
#endif /* (DCM_AUTHENTICATION_GENERAL_NRC_MODE_RULE == STD_ON) */
#endif /* (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO) */

#if (DCM_AUTHENTICATION_TARGET_ID_MODE_RULE == STD_ON)
static FUNC(void, DCM_CODE) Dcm_CheckTargetIdModeRule(
  Dcm_NrcPtrType pErrorCode);
#endif /* (DCM_AUTHENTICATION_TARGET_ID_MODE_RULE == STD_ON) */

#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(void, DCM_CODE) Dcm_ResetAuthenticationElement(
  Dcm_AuthenticationElementPtrType pAuthEle);

static FUNC(boolean, DCM_CODE) Dcm_ReadAuthenticationElementRole(
  Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg);

static FUNC(boolean, DCM_CODE) Dcm_ReadAuthenticationElementWLServices(
  Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg);

static FUNC(boolean, DCM_CODE) Dcm_ReadAuthenticationElementWLDid(
  Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg);

static FUNC(boolean, DCM_CODE) Dcm_ReadAuthenticationElementWLMemorySelection(
  Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg);

static FUNC(boolean, DCM_CODE) Dcm_ReadAuthenticationElementWLRid(
  Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg);

static FUNC(boolean, DCM_CODE) Dcm_ReadAuthenticationElementWhiteList(
  KeyM_CertificateIdType CertId
  , Dcm_AuthenticationElementPtrType pAuthEle
  , uint32 WLMaxSize);
#endif /* (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO) */

static FUNC(Std_ReturnType, DCM_CODE) Dcm_ProcessVerifyCertificateUnidirectional(
  Dcm_OpStatusType OpStatus
  , Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pErrorCode);

static FUNC(boolean, DCM_CODE) Dcm_ChkCommunicationConfiguration(
  Dcm_MsgContextConstPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode);

static FUNC(boolean, DCM_CODE) Dcm_ChkLengthOfUnidirectional(
  Dcm_MsgContextConstPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode);

#if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
static FUNC(void, DCM_CODE) Dcm_CanncelAuthenticationESProcessingByTimeOut(void);
#endif

#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(boolean, DCM_CODE) Dcm_StoreCertificate(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode);

static FUNC(Std_ReturnType, DCM_CODE) Dcm_UniDirectionalInitial(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode);

static FUNC(Std_ReturnType, DCM_CODE) Dcm_VerifyCertificate(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode);

static FUNC(Std_ReturnType, DCM_CODE) Dcm_CreatingServerChallenge(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode);
#endif /* (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO) */

static FUNC(void, DCM_CODE) Dcm_VerifyCertificateUnidirectionalSuccessfully(
  Dcm_MsgContextPtrType pMsgContext);

#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(Std_ReturnType, DCM_CODE) Dcm_ChkCsm_SignatureVerify(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode);

static FUNC(void, DCM_CODE) Dcm_CancelAsyncFuntionCall(void);

static FUNC(boolean, DCM_CODE) Dcm_VerifyProofofOwnerShipClient(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode);
#endif /* (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO) */

static FUNC(Std_ReturnType, DCM_CODE) Dcm_ProcessProofofOwnershipClient(
  Dcm_OpStatusType OpStatus
  , Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pErrorCode);

static FUNC(Std_ReturnType, DCM_CODE) Dcm_ChkProofofOwnerShipClientLength(
  Dcm_MsgContextConstPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode);

#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(Std_ReturnType, DCM_CODE) Dcm_OwnerShipVerificationSuccess(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode);

static FUNC(Std_ReturnType, DCM_CODE) Dcm_SetCurrentRoleAndWL(
  uint16 ConnectionId);

static FUNC(Std_ReturnType, DCM_CODE) Dcm_ProofOfOwnershipResponse(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pErrorCode);

static void Dcm_UpdateLastValidClientCertificate(
  Dcm_AuthenticationConnectionInfoPtrType pAuthConInfo);

static FUNC(Dcm_AuthenticationProcessingStateType, DCM_CODE)
  Dcm_GetAuthProcessingState(void);

static FUNC(void, DCM_CODE) Dcm_SetAuthProcessingState(
  Dcm_AuthenticationProcessingStateType state);

static FUNC(Std_ReturnType, DCM_CODE) Dcm_UniDirectionalResponse(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode);

static FUNC(Std_ReturnType, DCM_CODE) Dcm_AuthenticationNegativeResponse(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode);

static FUNC(Std_ReturnType, DCM_CODE) Dcm_AuthenticationAsynWaitingCallBack(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode);

static FUNC(Std_ReturnType, DCM_CODE) Dcm_VerifyCertificateInitial(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pErrorCode);

static FUNC(Std_ReturnType, DCM_CODE) Dcm_ProcessVerifyCertificateBidirectional(
  Dcm_OpStatusType OpStatus
  , Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pErrorCode);

static FUNC(Std_ReturnType, DCM_CODE) Dcm_BiDirectionalInitial(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode);

static FUNC(boolean, DCM_CODE) Dcm_ChkLengthOfBidirectional(
  Dcm_MsgContextConstPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode);

static FUNC(Std_ReturnType, DCM_CODE) Dcm_CreatingServerChallengeDone(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode);

static FUNC(Std_ReturnType, DCM_CODE) Dcm_SigningChallengeClient(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode);

static FUNC(Std_ReturnType, DCM_CODE) Dcm_ProvidingServerCertificate(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode);

static FUNC(Std_ReturnType, DCM_CODE) Dcm_BiDirectionalResponse(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode);

static FUNC(void, DCM_CODE) Dcm_VerifyCertificateBidirectionalSuccessfully(
  Dcm_MsgContextPtrType pMsgContext);

static FUNC(Std_ReturnType, DCM_CODE) Dcm_VerifyTargetIdentification(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode);

static FUNC(void, DCM_CODE) Dcm_ResetAuthProcessingInfo(
Dcm_AuthenticationConnectionInfoPtrType pAuthConInfo);

static FUNC(uint32, DCM_CODE) Dcm_AuthenticationGetAsyncJobId(
  Dcm_AuthenticationConnectionInfoPtrType pAuthConInfo);

static FUNC(void, DCM_CODE) Dcm_AuthenticationSetAsyncJobId(
  uint32 JobId
  , Dcm_AuthenticationConnectionInfoPtrType pAuthConInfo);

#if ((DCM_DSP_AUTHENTICATION_WHITE_LIST_DID_CONFIGURED == STD_ON) \
     || (DCM_DSP_AUTHENTICATION_WHITE_LIST_RID_CONFIGURED == STD_ON))
static FUNC(boolean, DCM_CODE) Dcm_ExtendValidateAccessRightsWithWhiteList(
  Dcm_Uint8ConstPtrType pData
  , uint32 DataLen
  , Dcm_AuthenticationElementPtrType pAuthEle);
#endif /* WHITE LIST */

static FUNC(boolean, DCM_CODE) Dcm_StoreChallengeClient(
  Dcm_MsgContextConstPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode);

static FUNC(Std_ReturnType, DCM_CODE) Dcm_ProofOfOwnershipInitial(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pErrorCode);

static FUNC(Std_ReturnType, DCM_CODE) Dcm_DeAuthenticateInitial(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pErrorCode);

static FUNC(Std_ReturnType, DCM_CODE) Dcm_DeAuthenticateResponse(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pErrorCode);

static FUNC(Std_ReturnType, DCM_CODE) Dcm_SetAndVerifyPreviousClientCertificate(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pErrorCode);

static FUNC(Std_ReturnType, DCM_CODE) Dcm_SetPreviousRoleAndWhiteList(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pErrorCode);
#endif /* (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO) */

static FUNC(void, DCM_CODE) Dcm_AuthenticationReProcessing(void);

static FUNC(uint16, DCM_CODE) Dcm_AuthenticationGet2ByteData(
  uint8 HighByte
  , uint8 LowByte);

static FUNC(uint8, DCM_CODE) Dcm_GetFirstByteFrom4ByteData(uint32 buffer);

static FUNC(uint8, DCM_CODE) Dcm_GetSecondByteFrom4ByteData(uint32 buffer);

static FUNC(boolean, DCM_CODE) Dcm_IsAuthenticationConnectionES(
  uint16 ConnectionId);

#define DCM_STOP_SEC_CODE
#include "MemMap.h"

#endif /*(DCM_AUTHENTICATION_SERVICE == STD_ON) in Static Functions*/

/*******************************************************************************
**             Variables of unspecified size that are constant                **
*******************************************************************************/
#if (DCM_AUTHENTICATION_SERVICE == STD_ON)
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)

#define DCM_START_SEC_CONST_UNSPECIFIED
#include "MemMap.h"

static CONST(Dcm_AuthProcessingFuncType, DCM_CONST) AuthDispatchTable[
  AUTHENTICATION_PROCESSING_MAX_STATE] =
{
  /* Process verifyCertificateUnidirectional or verifyCertificateBidirectional */
  &Dcm_VerifyCertificateInitial /* KeyM_SetCertificate */
  , &Dcm_VerifyCertificate /* KeyM_VerifyCertificate */
  , &Dcm_AuthenticationAsynWaitingCallBack
  , &Dcm_VerifyTargetIdentification
  , &Dcm_CreatingServerChallenge /* Csm_RandomGenerate */
  , &Dcm_AuthenticationAsynWaitingCallBack
  , &Dcm_CreatingServerChallengeDone
  , &Dcm_UniDirectionalResponse

  /* Process verifyCertificateBidirectional */
  , &Dcm_SigningChallengeClient /* 8 */
  , &Dcm_AuthenticationAsynWaitingCallBack
  , &Dcm_ProvidingServerCertificate
  , &Dcm_BiDirectionalResponse

  /* Process proofOfOwnership */
  , &Dcm_ProofOfOwnershipInitial /* 12 */
  , &Dcm_AuthenticationAsynWaitingCallBack
  , &Dcm_ChkCsm_SignatureVerify
  , &Dcm_OwnerShipVerificationSuccess
  , &Dcm_AuthenticationAsynWaitingCallBack
  , &Dcm_ProofOfOwnershipResponse

  /* Process deAuthenticate */
  , &Dcm_DeAuthenticateInitial /* 18 */
  , &Dcm_AuthenticationAsynWaitingCallBack
  , &Dcm_DeAuthenticateResponse

  /* Process negative response */
  , &Dcm_AuthenticationNegativeResponse /* 23 */

  /* Process revert to previous authentication state (Handle failure cases) */
  , &Dcm_SetAndVerifyPreviousClientCertificate
  , &Dcm_AuthenticationAsynWaitingCallBack
  , &Dcm_SetPreviousRoleAndWhiteList
};

#define DCM_STOP_SEC_CONST_UNSPECIFIED
#include "MemMap.h"

#endif /* (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO) */
#endif /* (DCM_AUTHENTICATION_SERVICE == STD_ON) */
/*******************************************************************************
**                              Function definition                           **
*******************************************************************************/
#define DCM_START_SEC_CODE
#include "MemMap.h"

#if (DCM_AUTHENTICATION_SERVICE == STD_ON) /*Precompile option for Authentication*/
/*******************************************************************************
** Function Name        : Dcm_InitAuthentication                              **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Initialize data for UDS Authentication Service      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pConfig                                             **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
FUNC(void, DCM_CODE) Dcm_InitAuthentication(
  Dcm_ConfigConstPtrType pConfig)
{
  /* @Trace: Dcm_SUD_API_20000 */
  #if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
  for (uint8 idx = 0; idx < DCM_AUTHENTICATION_CONNECTION_ES_NUM; idx++)
  {
    if(DCM_AUTHENTICATED == Dcm_GaaAuthenConnectionESInfo[idx].State)
    {
      /* Set authorized state when authenticated state is remained */
      Dcm_IsAnyConnectionESAuthorized = DCM_TRUE;
      Dcm_GaaAuthenConnectionESInfo[idx].ESProcessingState = DCM_PROOFOFOWNERSHIP_SUCCESSFULLY;
      (void) Dcm_TransitIntoAuthenticatedState(Dcm_GaaAuthenticationConnectionESConfig[idx].usConnectionId);
    }
    else
    {
      /* Reset authorized state when authenticated state is remained */
      Dcm_ResetToDeauthenticatedState(Dcm_GaaAuthenticationConnectionESConfig[idx].usConnectionId);
    }
  }
  #endif

  #if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
  for (uint8 idx = 0; idx < DCM_AUTHENTICATION_CONNECTION_NUM; idx++)
  {
    /* @Trace: SWS_Dcm_01480 SWS_Dcm_01489 */
    Dcm_AuthenticationConnectionInfoPtrType pAuthConInfo;
    pAuthConInfo = &Dcm_GaaAuthenConnectionInfo[idx];
    pAuthConInfo->State = DCM_DEAUTHENTICATED;

    Dcm_MemCopy(pAuthConInfo->Role, 
      Dcm_AuthenticationConfig.DeauthenticatedRole, DCM_AUTHENTICATION_ROLE_SIZE);

    Dcm_ResetAuthProcessingInfo(pAuthConInfo);

    /* Reset last valid client certificate */
    Dcm_MemClear(
      &pAuthConInfo->LastValidClientCertData[0U]
      , AUTHENTICATION_MAX_DATALENGTH);
      
    pAuthConInfo->LastValidClientCertDataLength = 0U;
  }

  #if (DCM_AUTHENTICATION_PERSIST_STATE_MODE_RULE == STD_ON) 
  Dcm_GblStartRestorePersistedAuthenticationStates = DCM_TRUE;
  #endif

  #endif

  Dcm_InitTimers(pConfig);

}

#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO) \
  && (DCM_AUTHENTICATION_PERSIST_STATE_MODE_RULE == STD_ON)
/*******************************************************************************
** Function Name        : Dcm_IsPersistedAuthenticationStateRestored          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Check if Persisted Authentication State of          ** 
**                        authentication connection has been restored.        **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : ServiceId                                           **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pErrorCode                                          **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SWS_Dcm_01536 SWS_Dcm_01558 */
FUNC(boolean, DCM_CODE) Dcm_IsPersistedAuthenticationStateRestored(void)
{
  boolean Restored = DCM_TRUE;
  boolean IsPending = DCM_FALSE;

  #if (DCM_AUTHENTICATION_PERSIST_STATE_IN_NVM != STD_ON)
  uint8 AuthConId = Dcm_GetCurrentAuthConnectionIdx();

  if (AuthConId != AUTHENTICATION_CONNECTION_ID_NOT_CONFIGURED)
  {
    /* Check current authentication connection is pending to restore authentication state */
    IsPending = Dcm_GaaAuthenConnectionInfo[AuthConId].blGetPersistedAuthCertPending;
  }
  #else
  /* Check at least one authentication connection is pending to restore authentication state */
  IsPending = Dcm_IsTimerRunning(DCM_RESTORE_AUTHENTICATION_STATE_TIMER);
  #endif

  if (DCM_TRUE == IsPending)
  {
    Restored = DCM_FALSE;
  }

  return Restored;
}

/*******************************************************************************
** Function Name        : Dcm_StartRestorePersistedAuthenticationState        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Start Restore Persisted Authentication State        **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SRS_Diag_04230 */
FUNC(void, DCM_CODE) Dcm_StartRestorePersistedAuthenticationState(void)
{
  uint8 ModeRuleIndex = Dcm_AuthenticationConfig.PersistStateModeRuleIndex;
  if (DCM_POS_RESP ==  Dcm_CheckModeRule(DCM_TRUE, ModeRuleIndex))
  {
    #if (DCM_AUTHENTICATION_PERSIST_STATE_IN_NVM == STD_ON)
    Std_ReturnType RetVal = NvM_ReadBlock(NVM_BLOCK_ID, RAM_DATA_BLOCK);    
    if (E_OK == RetVal)
    {
      Dcm_StartTimerExt(
        DCM_RESTORE_AUTHENTICATION_STATE_TIMER
        , DCM_MAX_PERSIST_AUTHENTICATION_STATE_READOUT_TIME
        , &Dcm_WaitRestorePersistedAuthenticationState
        , &Dcm_CancelRestorePersistedAuthenticationState);
    }
    #else
    Dcm_GetPersistedAuthenticationStates(DCM_INITIAL);
    
    /* Start Timer */
    if (DCM_TRUE == Dcm_IsGetPersistedAuthStatesPending())
    {
      Dcm_StartTimerExt(
        DCM_RESTORE_AUTHENTICATION_STATE_TIMER
        , DCM_MAX_PERSIST_AUTHENTICATION_STATE_READOUT_TIME
        , &Dcm_WaitRestorePersistedAuthenticationState
        , &Dcm_CancelRestorePersistedAuthenticationState);
    }
    #endif
  }
}

/*******************************************************************************
** Function Name        : Dcm_WaitRestorePersistedAuthenticationState         **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Wait Restore Persisted Authentication State         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
FUNC(void, DCM_CODE) Dcm_WaitRestorePersistedAuthenticationState(void)
{
  #if (DCM_AUTHENTICATION_PERSIST_STATE_IN_NVM == STD_ON)
  NvM_RequestResultType ReqResult;

  Std_ReturnType RetVal = NvM_GetErrorStatus(NVM_BLOCK_ID, &ReqResult);

  /* @Trace: SWS_Dcm_01187 SWS_Dcm_01188 */
  if ((E_OK == RetVal) && (NVM_REQ_OK == ReqResult))
  {
    Dcm_AuthenticationConnectionInfoPtrType pAuthConInfo;
    Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg;
    
    for (uint8 idx = 0; idx < DCM_AUTHENTICATION_CONNECTION_NUM; idx++)
    {
      pAuthConCfg = &Dcm_GaaAuthenticationConnectionConfig[idx];
      Dcm_AuthenticationElementPtrType pAuthEle = pAuthConCfg->pRole;
      
      if (0 == *(pAuthEle->pDataLen))
      {
        continue;
      }
      
      pAuthConInfo = &Dcm_GaaAuthenConnectionInfo[idx];
      pAuthConInfo->State = DCM_AUTHENTICATED;

      Dcm_MemCopy(pAuthConInfo->Role, 
        pAuthEle->pData, DCM_AUTHENTICATION_ROLE_SIZE);
    }
    Dcm_StopTimer(DCM_RESTORE_AUTHENTICATION_STATE_TIMER);
  }
  #else
  Dcm_GetPersistedAuthenticationStates(DCM_PENDING);

  if (DCM_FALSE == Dcm_IsGetPersistedAuthStatesPending())
  {
    Dcm_StopTimer(DCM_RESTORE_AUTHENTICATION_STATE_TIMER);
  }
  #endif
}

/*******************************************************************************
** Function Name        : Dcm_CancelRestorePersistedAuthenticationState       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Cancel Restore Persisted Authentication State       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
FUNC(void, DCM_CODE) Dcm_CancelRestorePersistedAuthenticationState(void)
{
  #if (DCM_AUTHENTICATION_PERSIST_STATE_IN_NVM == STD_ON)
  (void)NvM_CancelJobs(NVM_BLOCK_ID);
  #else
  Dcm_GetPersistedAuthenticationStates(DCM_CANCEL);
  #endif
}

/*******************************************************************************
** Function Name        : Dcm_GetPersistedAuthenticationStates                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Functions to get persisted authentication states    **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : OpStatus                                            **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_PERSIST_STATE_IN_NVM != STD_ON)
static FUNC(void, DCM_CODE) Dcm_GetPersistedAuthenticationStates(
  Dcm_OpStatusType OpStatus)
{
  uint8 Idx = DCM_ZERO;

  Dcm_GetPersistedAuthenticationStateFunType GetPersistedAuthenticationStateFun[] = 
  {
    &Dcm_GetPersistedAuthenticationStateInitial
    , &Dcm_GetPersistedAuthenticationStatePending
    , &Dcm_GetPersistedAuthenticationStateCancel
  };

  for (Idx = DCM_ZERO; Idx < DCM_AUTHENTICATION_CONNECTION_NUM; Idx++)
  {
    GetPersistedAuthenticationStateFun[OpStatus](Idx);
  }
}

/*******************************************************************************
** Function Name        : Dcm_GetPersistedAuthenticationStateInitial          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Functions to get persisted authentication state     **
**                        when OpStatus is Initial                            **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : AuthConIdx                                          **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
static FUNC(void, DCM_CODE) Dcm_GetPersistedAuthenticationStateInitial(
  uint8 AuthConIdx)
{
  Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg;
  pAuthConCfg = &Dcm_GaaAuthenticationConnectionConfig[AuthConIdx];

  if (NULL_PTR != pAuthConCfg->pGetPersistedAuthCertFun)
  {
    Std_ReturnType RetVal = E_NOT_OK;

    /* Invoke Xxx_GetPersistedAuthenticationCertFun */
    RetVal = pAuthConCfg->pGetPersistedAuthCertFun(
      DCM_INITIAL,
        pAuthConCfg->RootCertIdOfClient,
        pAuthConCfg->IntermediateCertIdOfClient,
        pAuthConCfg->CertId);

    if (E_OK == RetVal)
    {
      /* Initialize the persisted authentication state
       * including role and white list on that connection */
      #if (DCM_AUTHENTICATION_ONLY_PERFORM_SERVICE_PROCESSING != STD_ON)
      uint16 ConnectionId = Dcm_GaaAuthConnectionIds[AuthConIdx];

      RetVal = Dcm_SetCurrentRoleAndWL(ConnectionId);

      if (E_OK == RetVal)
      {
        Dcm_TransitIntoPersistedAuthenticationState(ConnectionId);
      }
      else
      {
        Dcm_ResetCurrentRoleAndWhiteList(ConnectionId);
      }
      #else
      DCM_UNUSED(0);
      #endif
    }
    else if (DCM_E_PENDING == RetVal)
    {
      Dcm_WriteGetPersistedAuthCertPending(AuthConIdx, DCM_TRUE);
    }
    else
    {
      /* Do Nothing */
      DCM_UNUSED(0);
    }
  }
}

/*******************************************************************************
** Function Name        : Dcm_GetPersistedAuthenticationStatePending          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Functions to get persisted authentication state     **
**                        when OpStatus is Pending                            **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : AuthConIdx                                          **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
static FUNC(void, DCM_CODE) Dcm_GetPersistedAuthenticationStatePending(
  uint8 AuthConIdx)
{
  if (DCM_TRUE == Dcm_IsGetPersistedAuthCertPending(AuthConIdx))
  {
    Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg;
    pAuthConCfg = &Dcm_GaaAuthenticationConnectionConfig[AuthConIdx];

    if (NULL_PTR != pAuthConCfg->pGetPersistedAuthCertFun)
    {
      Std_ReturnType RetVal = E_NOT_OK;

      /* Invoke Xxx_GetPersistedAuthenticationCertFun */
      RetVal = pAuthConCfg->pGetPersistedAuthCertFun(
        DCM_PENDING,
        pAuthConCfg->RootCertIdOfClient,
        pAuthConCfg->IntermediateCertIdOfClient,
        pAuthConCfg->CertId);

      if (DCM_E_PENDING != RetVal)
      {
        Dcm_WriteGetPersistedAuthCertPending(AuthConIdx, DCM_FALSE);

        if (E_OK == RetVal)
        {
          /* DiagUnlock certificate is verified in callout function */
          /* Initialize the persisted authentication state
          * including role and white list on that connection */
          #if (DCM_AUTHENTICATION_ONLY_PERFORM_SERVICE_PROCESSING != STD_ON)
          uint16 ConnectionId = Dcm_GaaAuthConnectionIds[AuthConIdx];

          RetVal = Dcm_SetCurrentRoleAndWL(ConnectionId);

          if (E_OK == RetVal)
          {
            Dcm_TransitIntoPersistedAuthenticationState(ConnectionId);
          }
          else
          {
            Dcm_ResetCurrentRoleAndWhiteList(ConnectionId);
          }
          #else
          DCM_UNUSED(0);
          #endif
        }
      }
      else
      {
        /* DCM_E_PENDING == RetVal
         * Invoke Xxx_GetPersistedAuthenticationCertFun in the next Dcm_Mainfunction */
         DCM_UNUSED(0);
      }
    }
  }
}

/*******************************************************************************
** Function Name        : Dcm_GetPersistedAuthenticationStateCancel           **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Functions to get persisted authentication state     **
**                        when OpStatus is Cancel                             **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : AuthConIdx                                          **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
static FUNC(void, DCM_CODE) Dcm_GetPersistedAuthenticationStateCancel(
  uint8 AuthConIdx)
{
  if (DCM_TRUE == Dcm_IsGetPersistedAuthCertPending(AuthConIdx))
  {
    Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg;
    pAuthConCfg = &Dcm_GaaAuthenticationConnectionConfig[AuthConIdx];

    if (NULL_PTR != pAuthConCfg->pGetPersistedAuthCertFun)
    {
      /* Invoke Xxx_GetPersistedAuthenticationCertFun */
      (void) pAuthConCfg->pGetPersistedAuthCertFun(
        DCM_CANCEL,
        pAuthConCfg->RootCertIdOfClient,
        pAuthConCfg->IntermediateCertIdOfClient,
        pAuthConCfg->CertId);

      Dcm_WriteGetPersistedAuthCertPending(AuthConIdx, DCM_FALSE);
    }
  }
}

/*******************************************************************************
** Function Name        : Dcm_IsGetPersistedAuthCertPending                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function to check at least one authentication       **
**                        connection is in progress of get auth function      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
static FUNC(boolean, DCM_CODE) Dcm_IsGetPersistedAuthStatesPending(void)
{
  boolean RetVal = DCM_FALSE;
  uint8 Idx = DCM_ZERO;

  /* Check if at least one DcmDspAuthenticationConnection's
   * Xxx_GetPersistedAuthenticationState is still operating.*/
  for (Idx = DCM_ZERO; Idx < DCM_AUTHENTICATION_CONNECTION_NUM; Idx++)
  {
    if (DCM_TRUE == Dcm_GaaAuthenConnectionInfo[Idx].blGetPersistedAuthCertPending)
    {
      RetVal = DCM_TRUE;
      break;
    }
  }
  
  return RetVal;
}

/*******************************************************************************
** Function Name        : Dcm_IsGetPersistedAuthCertPending                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function to get whether the get auth function of    **
**                        authentication connection is in progress            **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : AuthConIdx                                          **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
static FUNC(boolean, DCM_CODE) Dcm_IsGetPersistedAuthCertPending(
  uint8 AuthConIdx)
{
  boolean RetVal = DCM_FALSE;
  Dcm_AuthenticationConnectionInfoPtrType pAuthConInfo;

  pAuthConInfo = &Dcm_GaaAuthenConnectionInfo[AuthConIdx];

  RetVal = pAuthConInfo->blGetPersistedAuthCertPending;

  return RetVal;
}

/*******************************************************************************
** Function Name        : Dcm_WriteGetPersistedAuthCertPending                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function to write the pending state of              **
**                        get auth function                                   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : AuthConIdx, WriteVal                                **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
static FUNC(void, DCM_CODE) Dcm_WriteGetPersistedAuthCertPending(
  uint8 AuthConIdx, 
  boolean WriteVal)
{
  Dcm_AuthenticationConnectionInfoPtrType pAuthConInfo;

  pAuthConInfo = &Dcm_GaaAuthenConnectionInfo[AuthConIdx];

  pAuthConInfo->blGetPersistedAuthCertPending = WriteVal;
}

/*******************************************************************************
** Function Name        : Dcm_TransitIntoPersistedAuthenticationState         **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Transit into Persisted Authentication State         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : ConnectionId                                        **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_ONLY_PERFORM_SERVICE_PROCESSING != STD_ON)
static FUNC(void, DCM_CODE) Dcm_TransitIntoPersistedAuthenticationState(
  uint16 ConnectionId)
{
  (void) Dcm_TransitIntoAuthenticatedState(ConnectionId);

  #if ((DCM_AUTHENTICATION_USE_FALLBACK_TIMER == STD_ON) \
    && (0 < DCM_AUTHENTICATION_DEFAULT_SESSION_TIMEOUT))
  /* @Trace : SWS_Dcm_01481 */
  if (CHECK_DEFAULT_SESSION(Dcm_GddCurrentSession))
  {
    /* 
      Condition of start the Authentication Default Session Timer :
      - In Default session &&
        Transit to authenticated state by persisted authentication state
    */
    Dcm_StartTimerExt(
      DCM_AUTHENTICATION_DEFAULT_SESSION_TIMER
      , DCM_AUTHENTICATION_DEFAULT_SESSION_TIMEOUT
      , NULL_PTR
      , &Dcm_FallbackToDeauthenticatedState);
  }
  #endif
}
#endif
#endif /* (DCM_AUTHENTICATION_PERSIST_STATE_IN_NVM != STD_ON) */

/*******************************************************************************
** Function Name        : Dcm_StartPersistAuthenticationState                 **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Start Persist Authentication State                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SRS_Diag_04077 */
FUNC(void, DCM_CODE) Dcm_StartPersistAuthenticationState(void)
{
  uint8 ModeRuleIndex = Dcm_AuthenticationConfig.PersistStateModeRuleIndex;
  Dcm_AuthenticationProcessingStateType AuthProcessingState = Dcm_GetAuthProcessingState();

  if (DCM_POS_RESP == Dcm_CheckModeRule(DCM_TRUE, ModeRuleIndex))
  {
    #if (DCM_AUTHENTICATION_PERSIST_STATE_IN_NVM == STD_ON)
    Std_ReturnType RetVal = E_NOT_OK;
    
    NvM_SetBlockLockStatus(NVM_BLOCK_ID, DCM_FALSE);
    
    RetVal = NvM_WriteBlock(NVM_BLOCK_ID, RAM_DATA_BLOCK);

    if (E_OK == RetVal)
    {
      Dcm_StartTimerExt(
        DCM_PERSIST_AUTHENTICATION_STATE_TIMER
        , AUTHENTICATION_STATE_WRITEOUT_TIME
        , &Dcm_WaitPersistAuthenticationState
        , &Dcm_CancelPersistAuthenticationState);
        
      /* If it is called by Dsp during transition to authenticated state */
      if (SET_CURRENT_ROLE_WHITELIST_FROM_CERTIFICATE == AuthProcessingState)
      {
        Dcm_SetAuthProcessingState(PERSIST_AUTHENTICATION_STATE_WAITING_CALLBACK);
      }
      /* If it is called by Dsp during transition to deauthenticated state */
      else if (DEAUTHENTICATE_INITIAL == AuthProcessingState)
      {
        Dcm_SetAuthProcessingState(PERSIST_DEAUTHENTICATION_STATE_WAITING_CALLBACK);
      }
      /* If it is called by Dsl timeout callback */
      else
      {
        /* Do nothing */
        DCM_UNUSED(0);
      }      
    }
    else
    {
      Dcm_GddNegRespError = DCM_E_CONDITIONSNOTCORRECT;
      Dcm_SetAuthProcessingState(VERIFY_PREVIOUS_CLIENT_CERTIFICATE);  
    }
    #else
    uint8 AuthConId = Dcm_GetCurrentAuthConnectionIdx();

    Dcm_SetPersistedAuthenticationState(DCM_INITIAL, AuthConId);

    if (DCM_TRUE == Dcm_IsSetPersistedAuthCertPending(AuthConId))
    {
      Dcm_StartTimerExt(
        DCM_PERSIST_AUTHENTICATION_STATE_TIMER
        , AUTHENTICATION_STATE_WRITEOUT_TIME
        , &Dcm_WaitPersistAuthenticationState
        , &Dcm_CancelPersistAuthenticationState);
    }
    #endif
  }
  else
  {
    /* If it is called by Dsp during transition to authenticated state */
    if (SET_CURRENT_ROLE_WHITELIST_FROM_CERTIFICATE == AuthProcessingState)
    {
      Dcm_SetAuthProcessingState(PROOFOFOWNERSHIP_RESPONSE);
    }
    /* If it is called by Dsp during transition to deauthenticated state */
    else if (DEAUTHENTICATE_INITIAL == AuthProcessingState)
    {
      Dcm_SetAuthProcessingState(DEAUTHENTICATE_RESPONSE);
    }
    /* If it is called by Dsl timeout callback */
    else
    {
      /* Do nothing */
      DCM_UNUSED(0);
    }
  }
}

/*******************************************************************************
** Function Name        : Dcm_WaitPersistAuthenticationState                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Wait Persist Authentication State                   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
FUNC(void, DCM_CODE) Dcm_WaitPersistAuthenticationState(void)
{
  #if (DCM_AUTHENTICATION_PERSIST_STATE_IN_NVM == STD_ON)
  NvM_RequestResultType ReqResult;
  Std_ReturnType RetVal = NvM_GetErrorStatus(NVM_BLOCK_ID, &ReqResult);
  Dcm_AuthenticationProcessingStateType AuthProcessingState = Dcm_GetAuthProcessingState();

  /* @Trace: SWS_Dcm_01189 */
  if (E_OK == RetVal)
  {
    if (NVM_REQ_OK == ReqResult)
    {
      NvM_SetBlockLockStatus(NVM_BLOCK_ID, DCM_TRUE);
      Dcm_StopTimer(DCM_PERSIST_AUTHENTICATION_STATE_TIMER);

      /* If it is called by Dsp during transition to authenticated state */
      if (PERSIST_AUTHENTICATION_STATE_WAITING_CALLBACK == AuthProcessingState)
      {
        Dcm_SetAuthProcessingState(PROOFOFOWNERSHIP_RESPONSE);
      }
      /* If it is called by Dsp during transition to deauthenticated state */
      else if (PERSIST_DEAUTHENTICATION_STATE_WAITING_CALLBACK == AuthProcessingState)
      {
        Dcm_SetAuthProcessingState(DEAUTHENTICATE_RESPONSE);
      }
      /* If it is called by Dsl timeout callback */
      else
      {
        /* Do Nothing */
        DCM_UNUSED(0);
      }
    }
    else if (NVM_REQ_PENDING == ReqResult)
    {
      /* Do nothing, wait for the next Dcm_MainFunction */
      DCM_UNUSED(0);
    }
    else
    {
      NvM_SetBlockLockStatus(NVM_BLOCK_ID, DCM_TRUE);
      Dcm_StopTimer(DCM_PERSIST_AUTHENTICATION_STATE_TIMER);

      /* If it is called by Dsp */
      if ((PERSIST_AUTHENTICATION_STATE_WAITING_CALLBACK == AuthProcessingState)
        || (PERSIST_DEAUTHENTICATION_STATE_WAITING_CALLBACK == AuthProcessingState))
      {
        Dcm_GddNegRespError = DCM_E_CONDITIONSNOTCORRECT;
        Dcm_SetAuthProcessingState(VERIFY_PREVIOUS_CLIENT_CERTIFICATE);
      }
      /* If it is called by Dsl timeout callback */
      else
      {
        /* Do nothing */
        DCM_UNUSED(0);
      }
    }
  }
  else
  {
    NvM_SetBlockLockStatus(NVM_BLOCK_ID, DCM_TRUE);
    Dcm_StopTimer(DCM_PERSIST_AUTHENTICATION_STATE_TIMER);

    /* If it is called by Dsp */
    if ((PERSIST_AUTHENTICATION_STATE_WAITING_CALLBACK == AuthProcessingState)
      || (PERSIST_DEAUTHENTICATION_STATE_WAITING_CALLBACK == AuthProcessingState))
    {
      Dcm_GddNegRespError = DCM_E_CONDITIONSNOTCORRECT;
      Dcm_SetAuthProcessingState(VERIFY_PREVIOUS_CLIENT_CERTIFICATE);
    }
    /* If it is called by Dsl timeout callback */
    else
    {
      /* Do nothing */
      DCM_UNUSED(0);
    }
  }
  #else
  uint8 AuthConId = Dcm_GetCurrentAuthConnectionIdx();

  Dcm_SetPersistedAuthenticationState(DCM_PENDING, AuthConId);

  if (DCM_FALSE == Dcm_IsSetPersistedAuthCertPending(AuthConId))
  {
    Dcm_StopTimer(DCM_PERSIST_AUTHENTICATION_STATE_TIMER);
  }
  else
  {
    /* Restart DCM_PERSIST_AUTHENTICATION_STATE_TIMER */
    Dcm_StartTimerExt(
      DCM_PERSIST_AUTHENTICATION_STATE_TIMER
      , AUTHENTICATION_STATE_WRITEOUT_TIME
      , &Dcm_WaitPersistAuthenticationState
      , &Dcm_CancelPersistAuthenticationState);
  }
  #endif
}

/*******************************************************************************
** Function Name        : Dcm_CancelPersistAuthenticationState                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Cancel Persist Authentication State                 **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
FUNC(void, DCM_CODE) Dcm_CancelPersistAuthenticationState(void)
{
  #if (DCM_AUTHENTICATION_PERSIST_STATE_IN_NVM == STD_ON)
  (void)NvM_CancelJobs(NVM_BLOCK_ID);
  NvM_SetBlockLockStatus(NVM_BLOCK_ID, DCM_TRUE);
  #else
  uint8 AuthConId = Dcm_GetCurrentAuthConnectionIdx();
  
  Dcm_SetPersistedAuthenticationState(DCM_CANCEL, AuthConId);
  #endif
}

/*******************************************************************************
** Function Name        : Dcm_SetPersistedAuthenticationState                 **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Set Persist Authentication State                    **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : OpStatus, AuthConIdx                                **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_PERSIST_STATE_IN_NVM != STD_ON)
static FUNC(void, DCM_CODE) Dcm_SetPersistedAuthenticationState(
  Dcm_OpStatusType OpStatus,
  uint8 AuthConIdx)
{
  Dcm_SetPersistedAuthenticationStateFunType SetPersistedAuthenticationStateFun[] = 
  {
    &Dcm_SetPersistedAuthenticationStateInitial
    , &Dcm_SetPersistedAuthenticationStatePending
    , &Dcm_SetPersistedAuthenticationStateCancel
  };

  SetPersistedAuthenticationStateFun[OpStatus](AuthConIdx);
}

/*******************************************************************************
** Function Name        : Dcm_SetPersistedAuthenticationStateInitial          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Set Persist Authentication State in initial state   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : AuthConIdx                                          **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
static FUNC(void, DCM_CODE) Dcm_SetPersistedAuthenticationStateInitial(
  uint8 AuthConIdx)
{
  Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg;
  
  if (AuthConIdx != AUTHENTICATION_CONNECTION_ID_NOT_CONFIGURED)
  {
    pAuthConCfg = &Dcm_GaaAuthenticationConnectionConfig[AuthConIdx];
    if (NULL_PTR != pAuthConCfg->pSetPersistedAuthCertFun)
    {
      Std_ReturnType RetVal = E_NOT_OK;
      Dcm_AuthenticationProcessingStateType AuthProcessingState = Dcm_GetAuthProcessingState();

      /* Invoke Xxx_SetPersistedAuthenticationCertFun */
      RetVal = pAuthConCfg->pSetPersistedAuthCertFun(
        DCM_INITIAL,
        pAuthConCfg->CertId,
        &Dcm_GddNegRespError);

      if (DCM_E_PENDING == RetVal)
      {
        Dcm_WriteSetPersistedAuthCertPending(AuthConIdx, DCM_TRUE);
        
        /* If it is called by Dsp during transition to authenticated state */
        if (SET_CURRENT_ROLE_WHITELIST_FROM_CERTIFICATE == AuthProcessingState)
        {
          Dcm_SetAuthProcessingState(PERSIST_AUTHENTICATION_STATE_WAITING_CALLBACK);
        }
        /* If it is called by Dsp during transition to deauthenticated state */
        else if (DEAUTHENTICATE_INITIAL == AuthProcessingState)
        {
          Dcm_SetAuthProcessingState(PERSIST_DEAUTHENTICATION_STATE_WAITING_CALLBACK);
        }
        /* If it is called by Dsl timeout callback */
        else
        {
          /* Do nothing */
          DCM_UNUSED(0);
        }
      }
      else
      {
        if (E_OK == RetVal)
        {
          /* If it is called by Dsp during transition to authenticated state */
          if (SET_CURRENT_ROLE_WHITELIST_FROM_CERTIFICATE == AuthProcessingState)
          {
            Dcm_SetAuthProcessingState(PROOFOFOWNERSHIP_RESPONSE);
          }
          /* If it is called by Dsp during transition to deauthenticated state */
          else if (DEAUTHENTICATE_INITIAL == AuthProcessingState)
          {
            Dcm_SetAuthProcessingState(DEAUTHENTICATE_RESPONSE);
          }
          /* If it is called by Dsl timeout callback */
          else
          {
            /* Do Nothing */
            DCM_UNUSED(0);
          }
        }
        else if (E_NOT_OK == RetVal)
        {
          /* If it is called by Dsp */
          if ((SET_CURRENT_ROLE_WHITELIST_FROM_CERTIFICATE == AuthProcessingState)
            || (DEAUTHENTICATE_INITIAL == AuthProcessingState))
          {
            /* NRC is set in Dcm_GddNegRespError */
            Dcm_SetAuthProcessingState(VERIFY_PREVIOUS_CLIENT_CERTIFICATE);
          }
          /* If it is called by Dsl timeout callback */
          else
          {
            /* Do Nothing */
            DCM_UNUSED(0);
          }
        }
        /* Unexpected return value */
        else
        {
          /* If it is called by Dsp */
          if ((SET_CURRENT_ROLE_WHITELIST_FROM_CERTIFICATE == AuthProcessingState)
            || (DEAUTHENTICATE_INITIAL == AuthProcessingState))
          {
            Dcm_GddNegRespError = DCM_E_GENERALREJECT;
            Dcm_SetAuthProcessingState(VERIFY_PREVIOUS_CLIENT_CERTIFICATE);
          }
          /* If it is called by Dsl timeout callback */
          else
          {
            /* Do Nothing */
            DCM_UNUSED(0);
          }
        }
        
        /* Do nothing */
        DCM_UNUSED(0);
      }
    }
  }
}

/*******************************************************************************
** Function Name        : Dcm_SetPersistedAuthenticationStatePending          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Set Persist Authentication State in pending state   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : AuthConIdx                                          **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
static FUNC(void, DCM_CODE) Dcm_SetPersistedAuthenticationStatePending(
  uint8 AuthConIdx)
{
  if (DCM_TRUE == Dcm_IsSetPersistedAuthCertPending(AuthConIdx))
  {
    Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg;
    pAuthConCfg = &Dcm_GaaAuthenticationConnectionConfig[AuthConIdx];
    if (AuthConIdx != AUTHENTICATION_CONNECTION_ID_NOT_CONFIGURED)
    {
      if (NULL_PTR != pAuthConCfg->pSetPersistedAuthCertFun)
      {
        Std_ReturnType RetVal = E_NOT_OK;
        
        /* Invoke Xxx_SetPersistedAuthenticationCertFun */
        RetVal = pAuthConCfg->pSetPersistedAuthCertFun(
          DCM_PENDING,
          pAuthConCfg->CertId,
          &Dcm_GddNegRespError);

        if (DCM_E_PENDING != RetVal)
        {
          Dcm_AuthenticationProcessingStateType AuthProcessingState = Dcm_GetAuthProcessingState();

          Dcm_WriteSetPersistedAuthCertPending(AuthConIdx, DCM_FALSE);
          
          if (E_OK == RetVal)
          {
            /* If it is called by Dsp during transition to authenticated state */
            if (PERSIST_AUTHENTICATION_STATE_WAITING_CALLBACK == AuthProcessingState)
            {
              Dcm_SetAuthProcessingState(PROOFOFOWNERSHIP_RESPONSE);
            }
            /* If it is called by Dsp during transition to deauthenticated state */
            else if (PERSIST_DEAUTHENTICATION_STATE_WAITING_CALLBACK == AuthProcessingState)
            {
              Dcm_SetAuthProcessingState(DEAUTHENTICATE_RESPONSE);
            }
            else
            {
              /* Do Nothing */
              DCM_UNUSED(0);
            }
          }
          else if (E_NOT_OK == RetVal)
          {
            /* If it is called by Dsp */
            if ((PERSIST_AUTHENTICATION_STATE_WAITING_CALLBACK == AuthProcessingState)
              || (PERSIST_DEAUTHENTICATION_STATE_WAITING_CALLBACK == AuthProcessingState))
            {
              /* NRC is set in Dcm_GddNegRespError */
              Dcm_SetAuthProcessingState(VERIFY_PREVIOUS_CLIENT_CERTIFICATE);
            }
            /* If it is called by Dsl timeout callback */
            else
            {
              /* Do Nothing */
              DCM_UNUSED(0);
            }
          }
          /* Unexpected return value */
          else
          {
            /* If it is called by Dsp */
            if ((PERSIST_AUTHENTICATION_STATE_WAITING_CALLBACK == AuthProcessingState)
              || (PERSIST_DEAUTHENTICATION_STATE_WAITING_CALLBACK == AuthProcessingState))
            {
              Dcm_GddNegRespError = DCM_E_GENERALREJECT;
              Dcm_SetAuthProcessingState(VERIFY_PREVIOUS_CLIENT_CERTIFICATE);
            }
            /* If it is called by Dsl timeout callback */
            else
            {
              /* Do Nothing */
              DCM_UNUSED(0);
            }
          }
        }
        else
        {
          /* DCM_E_PENDING == RetVal
          * Invoke Xxx_SetPersistedAuthenticationCertFun in the next Dcm_Mainfunction */
          DCM_UNUSED(0);
        }
      }
    }
  }
}

/*******************************************************************************
** Function Name        : Dcm_SetPersistedAuthenticationStateCancel           **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Set Persist Authentication State in cancel state    **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : AuthConIdx                                          **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
static FUNC(void, DCM_CODE) Dcm_SetPersistedAuthenticationStateCancel(
  uint8 AuthConIdx)
{
  if (AuthConIdx != AUTHENTICATION_CONNECTION_ID_NOT_CONFIGURED)
  {
    if (DCM_TRUE == Dcm_IsSetPersistedAuthCertPending(AuthConIdx))
    {
      Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg;
      pAuthConCfg = &Dcm_GaaAuthenticationConnectionConfig[AuthConIdx];

      if (NULL_PTR != pAuthConCfg->pSetPersistedAuthCertFun)
      {
        /* Invoke Xxx_SetPersistedAuthenticationCertFun */
        (void) pAuthConCfg->pSetPersistedAuthCertFun(
          DCM_CANCEL,
          pAuthConCfg->CertId,
          &Dcm_GddNegRespError);

        Dcm_WriteSetPersistedAuthCertPending(AuthConIdx, DCM_FALSE);
      }
    }
  } 
}

/*******************************************************************************
** Function Name        : Dcm_IsSetPersistedAuthCertPending                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function to get whether the set auth function of    **
**                        authentication connection is in progress            **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : AuthConIdx                                          **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
static FUNC(boolean, DCM_CODE) Dcm_IsSetPersistedAuthCertPending(
  uint8 AuthConIdx)
{
  boolean RetVal = DCM_FALSE;
  Dcm_AuthenticationConnectionInfoPtrType pAuthConInfo;
  if (AuthConIdx != AUTHENTICATION_CONNECTION_ID_NOT_CONFIGURED)
  {
    pAuthConInfo = &Dcm_GaaAuthenConnectionInfo[AuthConIdx];
    RetVal = pAuthConInfo->blSetPersistedAuthCertPending;
  }
  return RetVal;
}

/*******************************************************************************
** Function Name        : Dcm_WriteSetPersistedAuthCertPending                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function to write the pending state of              **
**                        set auth function                                   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : AuthConIdx, WriteVal                                **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
static FUNC(void, DCM_CODE) Dcm_WriteSetPersistedAuthCertPending(
  uint8 AuthConIdx,
  boolean WriteVal)
{
  Dcm_AuthenticationConnectionInfoPtrType pAuthConInfo;

  pAuthConInfo = &Dcm_GaaAuthenConnectionInfo[AuthConIdx];

  pAuthConInfo->blSetPersistedAuthCertPending = WriteVal;
}
#endif /* (DCM_AUTHENTICATION_PERSIST_STATE_IN_NVM != STD_ON) */
#endif /* (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO) \
        && (DCM_AUTHENTICATION_PERSIST_STATE_MODE_RULE == STD_ON) */

/*******************************************************************************
** Function Name        : Dcm_GetCurrentAuthConnectionIdx                     **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Get Current Authentication Connection Idx           **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : uint8                                               **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(uint8, DCM_CODE) Dcm_GetCurrentAuthConnectionIdx(void)
{
  Dcm_PduIdTablePtrType pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  uint16 ConnectionId = pPduIdTable->RxConnectionId;
  uint8 AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);

  return AuthConIdx;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_UpdateAuthenticationDefaultSessionTimer         **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Update Authentication Default Session Timer         **
**                        that trigger fallback to Deauthenticated state      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SRS_Diag_04171 */
#if ((DCM_AUTHENTICATION_USE_FALLBACK_TIMER == STD_ON) \
  && (0 < DCM_AUTHENTICATION_DEFAULT_SESSION_TIMEOUT))
FUNC(void, DCM_CODE) Dcm_UpdateAuthenticationDefaultSessionTimer(void)
{
  /* @Trace : SWS_Dcm_01482 */
  if (CHECK_DEFAULT_SESSION(Dcm_GddCurrentSession)
    && ((DCM_TRUE == Dcm_IsAnyConnectionInAuthenticatedState())))
  {
    /* 
      Condition of restart the Authentication Default Session Timer :
        1.In Default session &&
          In Authenticated state &&
          When diagnostic request was received on that connection
          after the last Dcm_TpTxConfirmation on that connection
      OR
        2.In Default session &&
          Transit to Authenticated state ($29 03 request is completed)
    */
    Dcm_StartTimerExt(
      DCM_AUTHENTICATION_DEFAULT_SESSION_TIMER
      , DCM_AUTHENTICATION_DEFAULT_SESSION_TIMEOUT
      , NULL_PTR
      , &Dcm_FallbackToDeauthenticatedState);
  }
  else
  {
    /*
      Condition of stop the Authentication Default Session Timer :
        1.In Non-Default Session
      OR
        2.Transit to DeAuthenticated state ($29 00 request is completed)
    */
    Dcm_StopTimer(DCM_AUTHENTICATION_DEFAULT_SESSION_TIMER);
  }
}
#endif

/*******************************************************************************
** Function Name        : Dcm_FallbackToDeauthenticatedState                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Fallback To Deauthenticated State                   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
FUNC(void, DCM_CODE) Dcm_FallbackToDeauthenticatedState(void)
{
  uint8 Idx = DCM_ZERO;

  /* Fallback to deauthenticated state of all AuthenticationConnectionES */
  #if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
  for (Idx = DCM_ZERO; Idx < DCM_AUTHENTICATION_CONNECTION_ES_NUM; Idx++)
  {
    uint16 ConnectionId = Dcm_GaaAuthenticationConnectionESConfig[Idx].usConnectionId;

    if (DCM_TRUE == Dcm_IsAuthenticatedConnection(ConnectionId))
    {
      Dcm_ResetToDeauthenticatedState(ConnectionId);
    }
  }
  #endif

  /* Fallback to deauthenticated state of all AuthenticationConnection */
  #if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
  for (Idx = DCM_ZERO; Idx < DCM_AUTHENTICATION_CONNECTION_NUM; Idx++)
  {
    uint16 ConnectionId = Dcm_GaaAuthConnectionIds[Idx];

    if (DCM_TRUE == Dcm_IsAuthenticatedConnection(ConnectionId))
    {
      Dcm_ResetCurrentRoleAndWhiteList(ConnectionId);

      Dcm_ResetToDeauthenticatedState(ConnectionId);

      #if (DCM_AUTHENTICATION_PERSIST_STATE_MODE_RULE == STD_ON)
      Dcm_StartPersistAuthenticationState();
      #endif
    }
  }
  #endif
}

/*******************************************************************************
** Function Name        : Dcm_IsAnyConnectionInAuthenticatedState             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : A function that checks if any of the authentication **
**                        connections is in an authenticated state.           **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if ((DCM_AUTHENTICATION_USE_FALLBACK_TIMER == STD_ON) \
  && (0 < DCM_AUTHENTICATION_DEFAULT_SESSION_TIMEOUT))
static FUNC(boolean, DCM_CODE) Dcm_IsAnyConnectionInAuthenticatedState(void)
{
  boolean RetVal = DCM_FALSE;
  uint8 Idx = DCM_ZERO;

  /* Check all AuthenticationConnectionES */
  #if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
  for (Idx = DCM_ZERO; Idx < DCM_AUTHENTICATION_CONNECTION_ES_NUM; Idx++)
  {
    uint16 ConnectionId = Dcm_GaaAuthenticationConnectionESConfig[Idx].usConnectionId;

    if (DCM_TRUE == Dcm_IsAuthenticatedConnection(ConnectionId))
    {
      RetVal = DCM_TRUE;
    }
  }
  #endif

  /* Check all AuthenticationConnection */
  #if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
  for (Idx = DCM_ZERO; Idx < DCM_AUTHENTICATION_CONNECTION_NUM; Idx++)
  {
    uint16 ConnectionId = Dcm_GaaAuthConnectionIds[Idx];

    if (DCM_TRUE == Dcm_IsAuthenticatedConnection(ConnectionId))
    {
      RetVal = DCM_TRUE;
    }
  }
  #endif

  return RetVal;
}
#endif
/*******************************************************************************
** Function Name        : Dcm_ValidateServiceAccessRights                     **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Validate Service Access Rights                      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pServiceCfg                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SWS_Dcm_01537 SWS_Dcm_01540 SWS_Dcm_01541 SWS_Dcm_01542 SWS_Dcm_01524 */
FUNC(boolean, DCM_CODE) Dcm_ValidateServiceAccessRights(
  Dcm_ServiceIdConfigConstPtrType pServiceCfg
  , Dcm_NrcPtrType pErrorCode)
{
  boolean ChkVal = DCM_TRUE;

  if (DCM_FALSE == Dcm_IsServiceBypassAuthenticationCheck(pServiceCfg))
  {
    Dcm_AuthenticationRoleType AssignedRole;

    Dcm_MemCopy(AssignedRole, 
      pServiceCfg->ServiceRole, DCM_AUTHENTICATION_ROLE_SIZE);

    ChkVal = Dcm_ValidateAccessRights(AssignedRole);

    CHK_RET_VAL(DCM_FALSE == ChkVal, ChkVal, \
      Dcm_ValidateAccessRightsWithWLServices());
  }

  /* If access rights validation failed, set appropriate NRC */
  if ((DCM_FALSE == ChkVal) && (NULL_PTR != pErrorCode))
  {
    #if ((DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO) \
      && (DCM_AUTHENTICATION_PERSIST_STATE_MODE_RULE == STD_ON))
    /* Check if persisted authentication state is not restored yet */
    if (DCM_FALSE == Dcm_IsPersistedAuthenticationStateRestored())
    {
      /* @Trace: CS-DIAGAUTH-5_FR-DIAGAUTH-010 */
      *pErrorCode = DCM_E_CONDITIONSNOTCORRECT;
    }
    else
    #endif
    {
      /* @Trace: SWS_Dcm_01544 */
      *pErrorCode = DCM_E_AUTHENTICATIONREQUIRED;
    }
  }
  else
  {
    /* No error, pErrorCode is not used */
    DCM_UNUSED_PTR(pErrorCode);
  }

  return ChkVal;
}

/*******************************************************************************
** Function Name        : Dcm_ValidateSubServiceAccessRights                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Validate Sub Service Access Rights                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pServiceCfg, pSubServiceCfg                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
FUNC(boolean, DCM_CODE) Dcm_ValidateSubServiceAccessRights(
  Dcm_ServiceIdConfigConstPtrType pServiceCfg
  , Dcm_SubServiceIdConfigConstPtrType pSubServiceCfg
  , Dcm_NrcPtrType pErrorCode)
{
  boolean ChkVal = DCM_TRUE;

  if (DCM_FALSE == Dcm_IsServiceBypassAuthenticationCheck(pServiceCfg))
  {
    Dcm_AuthenticationRoleType AssignedRole;

    Dcm_MemCopy(AssignedRole, 
      pSubServiceCfg->SubServiceRole, DCM_AUTHENTICATION_ROLE_SIZE);

    ChkVal = Dcm_ValidateAccessRights(AssignedRole);

    CHK_RET_VAL(DCM_FALSE == ChkVal, ChkVal, \
      Dcm_ValidateAccessRightsWithWLSubServices());
  }

  /* If access rights validation failed, set appropriate NRC */
  if ((DCM_FALSE == ChkVal) && (NULL_PTR != pErrorCode))
  {
    #if ((DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO) \
      && (DCM_AUTHENTICATION_PERSIST_STATE_MODE_RULE == STD_ON))
    /* Check if persisted authentication state is not restored yet */
    if (DCM_FALSE == Dcm_IsPersistedAuthenticationStateRestored())
    {
      /* @Trace: CS-DIAGAUTH-5_FR-DIAGAUTH-010 */
      *pErrorCode = DCM_E_CONDITIONSNOTCORRECT;
    }
    else
    #endif
    {
      /* @Trace: SWS_Dcm_01544 */
      *pErrorCode = DCM_E_AUTHENTICATIONREQUIRED;
    }
  }
  else
  {
    /* No error, pErrorCode is not used */
    DCM_UNUSED_PTR(pErrorCode);
  }

  return ChkVal;
}

/*******************************************************************************
** Function Name        : Dcm_IsValidCertificateElementCondition              **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Is Valid Certificate Element Condition              **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pModeCondCfg                                        **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SWS_Dcm_01119 */
#if (DCM_MODE_CONDITION == STD_ON)
FUNC(boolean, DCM_CODE) Dcm_IsValidCertificateElementCondition(
  Dcm_ModeConditionConfigConstPtrType pModeCondCfg)
{
  boolean ChkVal = DCM_FALSE;

  #if (DCM_AUTHENTICATION_TARGET_ID_MODE_RULE == STD_ON)
  Dcm_PduIdTablePtrType pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];

  uint16 ConnectionId = pPduIdTable->RxConnectionId;
  uint8 AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);

  if ((AuthConIdx < DCM_AUTHENTICATION_CONNECTION_NUM)
      && (NULL_PTR != pModeCondCfg))
  {
    Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg;
    pAuthConCfg = &Dcm_GaaAuthenticationConnectionConfig[AuthConIdx];

    KeyM_CertificateIdType CertId = pAuthConCfg->CertId;
    KeyM_CertElementIdType CertEleId = pAuthConCfg->CompareCertId;
    uint8 CertEleData[DCM_AUTHENTICATION_CERT_COMPARE_ELEMENT_MAX_LEN];
    uint32 CertEleDataLen = DCM_AUTHENTICATION_CERT_COMPARE_ELEMENT_MAX_LEN;

    Std_ReturnType Res = KeyM_CertElementGet(
      CertId, CertEleId, CertEleData, &CertEleDataLen);

    Dcm_ConditionType Condition = pModeCondCfg->ConditionType;
    if ((E_OK == Res)
        && (pAuthConCfg->CompareDataLen == CertEleDataLen))
    {
      ChkVal =  Dcm_MemCompare(pAuthConCfg->pCompareData, 
          CertEleData, CertEleDataLen, Condition);
    }
  }
  #else
  DCM_UNUSED(pModeCondCfg);
  #endif

  return ChkVal;
}
#endif
/*******************************************************************************
** Function Name        : Dcm_SetDeauthenticatedRole                          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Sets a new role used in deauthenticated state       **
**                        for that connection. The set role is valid until    **
**                        the connection switches into authenticated state    **
**                        or the ECU is reset.                                **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : ConnectionId, DeauthenticatedRole                   **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SWS_Dcm_91069 */
/* polyspace +3 MISRA-C3:8.13 [Justified:Low] "Follow Autosar specification SWS_Dcm_91069" */
FUNC(Std_ReturnType, DCM_CODE) Dcm_SetDeauthenticatedRole(
  uint16 ConnectionId
  , Dcm_AuthenticationRoleType DeauthenticatedRole)
{
  /* polyspace +1 DEFECT:DEAD_CODE MISRA-C3:2.1 MISRA-C3:14.3 CWE:561 CWE:570 CWE:571 [Justified:Low] "Depend on Configuration */
  if (DCM_TRUE == Dcm_IsAuthenticationConnectionES(ConnectionId))
  {
    #if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
    Dcm_AuthenticationConnectionESInfoType AuthConESInfo;
    boolean ChkVal = Dcm_GetAuthenticationConnectionESInfo(
      ConnectionId, &AuthConESInfo);

    if ((DCM_TRUE == ChkVal)
        && (DCM_DEAUTHENTICATED == AuthConESInfo.State))
    {
      Dcm_MemCopy(AuthConESInfo.Role, 
        DeauthenticatedRole, DCM_AUTHENTICATION_ROLE_SIZE);

      (void)Dcm_SetAuthenticationConnectionESInfo(ConnectionId, &AuthConESInfo);
    }
    #else
    DCM_UNUSED(0);
    #endif
  }
  else
  {
    #if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
    Dcm_AuthenticationConnectionInfoType AuthConInfo;
    boolean ChkVal = Dcm_GetAuthenticationConnectionInfo(
      ConnectionId, &AuthConInfo);

    /* @Trace: SWS_Dcm_01486 SWS_Dcm_01487 SWS_Dcm_01488 */
    if ((DCM_TRUE == Dcm_ChkInit(DCM_SET_DEAUTHENTICATED_ROLE))
        && (DCM_TRUE == ChkVal)
        && (DCM_DEAUTHENTICATED == AuthConInfo.State))
    {
      Dcm_MemCopy(AuthConInfo.Role, 
        DeauthenticatedRole, DCM_AUTHENTICATION_ROLE_SIZE);

      (void)Dcm_SetAuthenticationConnectionInfo(ConnectionId, &AuthConInfo);
    }
    #else
    DCM_UNUSED(0);
    #endif
  }

  return E_OK;
}

/*******************************************************************************
** Function Name        : Dcm_DcmAuthentication                               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Main function to process UDS 0x29 service           **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : OpStatus                                            **
**                                                                            **
** InOut Parameters     : pMsgContext                                         **
**                                                                            **
** Output Parameters    : pErrorCode                                          **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SRS_Diag_04230 SRS_Diag_04238 SRS_Diag_04240 */
/* polyspace +4 MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
FUNC(Std_ReturnType, DCM_CODE) Dcm_DcmAuthentication(
  Dcm_OpStatusType OpStatus
  , Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pErrorCode)
{
  Std_ReturnType RetVal = E_OK;

  Dcm_SubServiceIdConfigConstPtrType pSubServiceCfg;
  pSubServiceCfg = Dcm_GetSubServiceConfigPtr(pMsgContext);

  if (DCM_INITIAL == OpStatus)
  {
    Dcm_GddNegRespError = DCM_POS_RESP;
  }

  if (NULL_PTR == pSubServiceCfg)
  {
    Dcm_InternalSetNegResponse(pMsgContext, DCM_E_GENERALREJECT);
    Dcm_InternalProcessingDone(pMsgContext, DCM_SYNC_DONE);
  }
  /* External diagnostic sub-service processing */
  else if (NULL_PTR != pSubServiceCfg->pSubServiceFnc)
  {
    RetVal = pSubServiceCfg->pSubServiceFnc(OpStatus, pMsgContext, &Dcm_GddNegRespError);
  }
  /* Internal diagnostic sub-service processing */
  else
  {
    Dcm_DiagnosticServiceFunType pAuthenServiceFun;
    pAuthenServiceFun = Dcm_GetAuthenServiceFunPtr(pSubServiceCfg);

    RetVal = pAuthenServiceFun(OpStatus, pMsgContext, &Dcm_GddNegRespError);

    /* This function added for User callout  */
    if ((DCM_POS_RESP != Dcm_GddNegRespError) && (RetVal != E_OK))
    {
      Dcm_Authentication_User_CallOut(OpStatus, pMsgContext, &Dcm_GddNegRespError);
    }
  }

  DCM_UNUSED(pErrorCode);
  return RetVal;
}

/*******************************************************************************
** Function Name        : Dcm_ValidateAccessRights                            **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Validate Access Rights                              **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : AssignedRole                                        **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* polyspace-begin CODE-METRICS:CALLING [Justified:Low] "High risk of code changes: Changes have wide impact" */
/* @Trace: SRS_Diag_04233 */
FUNC(boolean, DCM_CODE) Dcm_ValidateAccessRights(
  Dcm_AuthenticationRoleType AssignedRole)
{
  boolean RetVal = DCM_FALSE;
  boolean ChkVal = DCM_FALSE;

  Dcm_PduIdTablePtrType pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  uint16 ConnectionId = pPduIdTable->RxConnectionId;

  /* polyspace +1 DEFECT:DEAD_CODE MISRA-C3:2.1 MISRA-C3:14.3 CWE:561 CWE:570 CWE:571 [Justified:Low] "Depend on Configuration */
  if (DCM_TRUE == Dcm_IsAuthenticationConnectionES(ConnectionId))
  {
    /* @Trace: SWS_Dcm_01538 */
    #if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
    Dcm_AuthenticationConnectionESInfoType AuthConInfo;
    ChkVal = Dcm_GetAuthenticationConnectionESInfo(
      ConnectionId, &AuthConInfo);
    
    if (DCM_TRUE == ChkVal)
    {
      RetVal = Dcm_VerifyAuthenticationRole(AssignedRole, AuthConInfo.Role);
    }
    #else
    DCM_UNUSED(0);
    #endif
  }
  else
  {
    #if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
    Dcm_AuthenticationConnectionInfoType AuthConInfo;
    ChkVal = Dcm_GetAuthenticationConnectionInfo(
      ConnectionId, &AuthConInfo);

    if (DCM_TRUE == ChkVal)
    {
      RetVal = Dcm_VerifyAuthenticationRole(AssignedRole, AuthConInfo.Role);
    }
    #else
    DCM_UNUSED(0);
    #endif
  }

  return RetVal;
}
/* polyspace-end CODE-METRICS:CALLING [Justified:Low] "High risk of code changes: Changes have wide impact" */

/*******************************************************************************
** Function Name        : Dcm_GetAuthenServiceFunPtr                          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Get the process function according sub service      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pSubServiceCfg                                      **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Dcm_DiagnosticServiceFunType                        **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SWS_Dcm_01559 SWS_Dcm_01551 */
static FUNC(Dcm_DiagnosticServiceFunType, DCM_CODE) Dcm_GetAuthenServiceFunPtr(
  Dcm_SubServiceIdConfigConstPtrType pSubServiceCfg)
{
  uint8 Id = pSubServiceCfg->ucSubServiceId;

  Dcm_DiagnosticServiceFunType DispatchTable[SUBFUNCTION_MAX_NUM] =
  {
    /* 0x00 */ &Dcm_ProcessDeAuthenticate
    /* 0x01 */ , &Dcm_ProcessVerifyCertificateUnidirectional
    #if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
    /* 0x02 */ , &Dcm_ProcessVerifyCertificateBidirectional
    #else
    /* 0x02 */ , &Dcm_ProcessNotSupport
    #endif
    /* 0x03 */ , &Dcm_ProcessProofofOwnershipClient
    /* 0x04 */ , &Dcm_ProcessNotSupport
    /* 0x05 */ , &Dcm_ProcessNotSupport
    /* 0x06 */ , &Dcm_ProcessNotSupport
    /* 0x07 */ , &Dcm_ProcessNotSupport
    /* 0x08 */ , &Dcm_ProcessAuthenticationConfiguration
  };

  Dcm_DiagnosticServiceFunType pServiceFun = (Id < SUBFUNCTION_MAX_NUM) ?
    DispatchTable[Id] : &Dcm_ProcessNotSupport;

  return pServiceFun;
}

/*******************************************************************************
** Function Name        : Dcm_DeAuthenticateInitial                           **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Process Deauthenticate on initial                   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pMsgContext                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pNrcCode                                            **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
/* polyspace +2 MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
static FUNC(Std_ReturnType, DCM_CODE) Dcm_DeAuthenticateInitial(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pErrorCode)
{
  Std_ReturnType RetVal = E_NOT_OK;
  boolean ChkVal = DCM_TRUE;
  Dcm_PduIdTablePtrType pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  uint16 ConnectionId = pPduIdTable->RxConnectionId;

  /* length check */
  if ((Dcm_MsgLenType)DCM_ONE != pMsgContext->reqDataLen)
  {
    *pErrorCode = DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;

    ChkVal = DCM_FALSE;
  }

  if (DCM_TRUE == ChkVal)
  {
    /* CASE : Authenticated State -> Deauthenticated state */
    if (DCM_TRUE == Dcm_IsAuthenticatedConnection(ConnectionId))
    {
      #if (DCM_AUTHENTICATION_ONLY_PERFORM_SERVICE_PROCESSING != STD_ON)
      uint8 AuthConIdx;
      Dcm_AuthenticationConnectionInfoPtrType pAuthConInfo;
      Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg;
      KeyM_CertDataType CertData;

      AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);

      pAuthConInfo = &Dcm_GaaAuthenConnectionInfo[AuthConIdx];
      pAuthConCfg = &Dcm_GaaAuthenticationConnectionConfig[AuthConIdx];

      /* [SWS_KeyM_00141]
       * The status of a certificate can be reset by calling KeyM_SetCertificate()
       * with the corresponding certificateId but with length 0
       */ 
      CertData.certData = pAuthConInfo->Buffer;
      CertData.certDataLength = DCM_ZERO;

      /* Clear the Client Certificate data in KeyM */
      (void) KeyM_SetCertificate(pAuthConCfg->CertId, &CertData);
      #else
      /* Keep the Client Certificate data in KeyM,
       * Therefore user can access to Client Certificate through the KeyM */
      #endif /* (DCM_AUTHENTICATION_ONLY_PERFORM_SERVICE_PROCESSING != STD_ON) */

      Dcm_ResetCurrentRoleAndWhiteList(ConnectionId);

      #if (DCM_AUTHENTICATION_PERSIST_STATE_MODE_RULE == STD_ON)
      /* @Trace: SWS_Dcm_01484 */
      /* NOTE) Next authentication processing state is set in DCM_PERSIST_AUTHENTICATION_STATE_TIMER timer logic */
      Dcm_StartPersistAuthenticationState();
      #else
      Dcm_SetAuthProcessingState(DEAUTHENTICATE_RESPONSE);
      #endif
    }
    /* CASE : Deauthenticated state -> Deauthenticated state */
    else
    {
      Dcm_SetAuthProcessingState(DEAUTHENTICATE_RESPONSE);
    }

    RetVal = E_OK;
  }

  return RetVal;
}

/*******************************************************************************
** Function Name        : Dcm_DeAuthenticateResponse                          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Deauthenticate Response                             **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pMsgContext                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pNrcCode                                            **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* polyspace-begin MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
static FUNC(Std_ReturnType, DCM_CODE) Dcm_DeAuthenticateResponse(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pErrorCode)
{
  Std_ReturnType RetVal = E_OK;
  Dcm_PduIdTablePtrType pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  uint16 ConnectionId = pPduIdTable->RxConnectionId;

  /* @Trace: SWS_Dcm_01561 */
  /* CASE : Authenticated State -> Deauthenticated state */
  if (DCM_TRUE == Dcm_IsAuthenticatedConnection(ConnectionId))
  {
    Dcm_ResetToDeauthenticatedState(ConnectionId);
  }
  /* CASE : Deauthenticated state -> Deauthenticated state */
  else
  {
    Dcm_AuthenticationConnectionInfoPtrType pAuthConInfo;
    uint8 AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);
    if (AuthConIdx != AUTHENTICATION_CONNECTION_ID_NOT_CONFIGURED)
    {
      pAuthConInfo = &Dcm_GaaAuthenConnectionInfo[AuthConIdx];
      /* To avoid mode switch multiple times, Just reset the processing info */
      Dcm_ResetAuthProcessingInfo(pAuthConInfo);
    }
  }

  Dcm_StopTimer(DCM_AUTHENTICATION_WAITING_ASYNCFUNC_TIMER);

  pMsgContext->resDataLen = 2U;

  pMsgContext->resData[0U] = pMsgContext->reqData[0U];
  /* @Trace: SWS_Dcm_01565 */
  pMsgContext->resData[1U] = DE_AUTHENTICATION_SUCCESSFUL;
  
  Dcm_InternalProcessingDone(pMsgContext, DCM_SYNC_DONE);

  DCM_UNUSED(pErrorCode);

  return RetVal;
}
#endif /* (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO) */
/* polyspace-end MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
/*******************************************************************************
** Function Name        : Dcm_SetAndVerifyPreviousClientCertificate           **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Set and verify the previous client certificate      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pMsgContext                                         **
**                                                                            **
** InOut Parameters     : pErrorCode                                          **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : None                                                **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
/* polyspace-begin MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
static FUNC(Std_ReturnType, DCM_CODE) Dcm_SetAndVerifyPreviousClientCertificate(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pErrorCode)
{
  Std_ReturnType RetVal = E_NOT_OK;
  Std_ReturnType KeyMRetVal = E_NOT_OK;
  Dcm_PduIdTablePtrType pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  uint16 ConnectionId = pPduIdTable->RxConnectionId;
  
  if (DCM_TRUE == Dcm_IsAuthenticatedConnection(ConnectionId))
  {
    /* Previous ClientCertificate & Role & WL are should be restored in failure cases */

    /* if previous authentication state is authenticated state
     * and in case of following failure cases, authentication state should be reverted to previous state
     * 1. failiure during setting new Role & WL
     * 2. failiure during persisting new authentication state
     * 
     * To revert previous authentication state, previous ClientCertificate & Role & WL are should be restored.
     * Thus the following steps are required:
     * 1. Restore previous ClientCertificate into KeyM
     *   (because new ClientCertificate is set as same KeyMCertificateId)
     * 2. Restore previous Role & WhiteList from the previous ClientCertificate
     *   (because new Role & WL are can be set in current AuthenticationConnectionInfo)
     * 
     * If error is ouccred during the restoration steps,
     * it is not represented as NRC because NRC is already set in previous failure cases.
     */
    uint8 AuthConIdx;
    Dcm_AuthenticationConnectionInfoPtrType pAuthConInfo;
    KeyM_CertificateIdType ClientCertId;
    KeyM_CertDataType ClientCertData;
    
    AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);
    if (AuthConIdx != AUTHENTICATION_CONNECTION_ID_NOT_CONFIGURED)
    {
      pAuthConInfo = &Dcm_GaaAuthenConnectionInfo[AuthConIdx];
      
      ClientCertId = Dcm_GaaAuthenticationConnectionConfig[AuthConIdx].CertId;
      
      /* Get previous ClientCertificate */
      ClientCertData.certData = &pAuthConInfo->LastValidClientCertData[0U];
      ClientCertData.certDataLength = pAuthConInfo->LastValidClientCertDataLength;

      /* Set previous ClientCertificate into KeyM */
      KeyMRetVal = KeyM_SetCertificate(
        ClientCertId,
        (const KeyM_CertDataType*)&ClientCertData);

      if (E_OK == KeyMRetVal)
      {
        /* Verify previous ClientCertificate through KeyM should be processed before setting Role & WL */
        KeyMRetVal = KeyM_VerifyCertificate(ClientCertId);

        if (E_OK == KeyMRetVal)
        {
          RetVal = E_OK;
          Dcm_SetAuthProcessingState(VERIFY_PREVIOUS_CLIENT_CERTIFICATE_WAITING_CALLBACK);
        }
      }
    }
  }
  else
  {
    /* No need to revert to previous authentication state,
     * just reset the processing state and response with negative response */
     DCM_UNUSED(0);
  }

  /* In this case NRC is already set in Dcm_GddNegRespError */
  DCM_UNUSED(pErrorCode);
  DCM_UNUSED(pMsgContext);
  
  /* If RetVal == E_NOT_OK, then processing state is changed to AUTHENTICATION_NEGATIVE_RESPONSE by caller */
  return RetVal;
}
/* polyspace-end MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
#endif

/*******************************************************************************
** Function Name        : Dcm_SetPreviousRoleAndWhiteList                     **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Set the previous role and white list                **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pMsgContext                                         **
**                                                                            **
** InOut Parameters     : pErrorCode                                          **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : None                                                **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
/* polyspace-begin MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
static FUNC(Std_ReturnType, DCM_CODE) Dcm_SetPreviousRoleAndWhiteList(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pErrorCode)
{
  Dcm_PduIdTablePtrType pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  uint16 ConnectionId = pPduIdTable->RxConnectionId;

  /* In the case of restoring to a previous authentication state, it is considered failure situations.
   * Thus regardless of the results of the restoration steps, NRC is always returned. */
  Std_ReturnType RetVal = E_NOT_OK;

  /* Set previous Role & WL */
  (void) Dcm_SetCurrentRoleAndWL(ConnectionId);

  /* In this case NRC is already set in Dcm_GddNegRespError */
  DCM_UNUSED(pErrorCode);
  DCM_UNUSED(pMsgContext);
  
  /* If RetVal == E_NOT_OK, then processing state is changed to AUTHENTICATION_NEGATIVE_RESPONSE by caller */
  return RetVal;
}
#endif
/* polyspace-end MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
/*******************************************************************************
** Function Name        : Dcm_ProcessDeAuthenticate                           **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Main process function for sub function              **
**                        deAuthenticate                                      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : OpStatus                                            **
**                                                                            **
** InOut Parameters     : pMsgContext                                         **
**                                                                            **
** Output Parameters    : pErrorCode                                          **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SRS_Diag_04239 */
/* polyspace +4 MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
static FUNC(Std_ReturnType, DCM_CODE) Dcm_ProcessDeAuthenticate(
  Dcm_OpStatusType OpStatus
  , Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pErrorCode)
{
  Std_ReturnType RetVal = E_OK;
  Dcm_PduIdTablePtrType pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  uint16 ConnectionId = pPduIdTable->RxConnectionId;

  /* polyspace +1 DEFECT:DEAD_CODE MISRA-C3:2.1 MISRA-C3:14.3 CWE:561 CWE:570 CWE:571 [Justified:Low] "Depend on Configuration */
  if (DCM_TRUE == Dcm_IsAuthenticationConnectionES(ConnectionId))
  {
    #if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
    /* length check */
    if ((Dcm_MsgLenType)DCM_ONE != pMsgContext->reqDataLen)
    {
      Dcm_InternalSetNegResponse(pMsgContext, 
        DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT);

      Dcm_InternalProcessingDone(pMsgContext, DCM_SYNC_DONE);

      RetVal = E_NOT_OK;
    }

    if (E_OK == RetVal)
    {
      /* @Trace: SWS_Dcm_01561 */
      uint8 AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);

      if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_ES_NUM)
      {
          if ((Dcm_GaaAuthenticationConnectionESConfig[AuthConIdx].ucAuthenticationUsePort == USE_ASYNCH_CLIENT_SERVER) ||
            (Dcm_GaaAuthenticationConnectionESConfig[AuthConIdx].ucAuthenticationUsePort == USE_ASYNCH_FNC))
          {
            if (NULL_PTR != Dcm_GaaAuthenticationConnectionESConfig[AuthConIdx].pAsyncDeauthenticationFailedFun)
            {
              RetVal = Dcm_GaaAuthenticationConnectionESConfig[AuthConIdx].pAsyncDeauthenticationFailedFun(
                OpStatus, pMsgContext, pErrorCode);
            }
          }
          else
          {
            /* Do Nothing */
            DCM_UNUSED(0);
          }

        if (DCM_E_PENDING != RetVal)
        {
          /* Reset AuthenticationES processing state */
          Dcm_GaaAuthenConnectionESInfo[AuthConIdx].ESProcessingState = DCM_AUTHENTICATION_IDLE;
          
          if (E_OK == RetVal)
          {
            if (DCM_TRUE == Dcm_IsAuthenticatedConnection(ConnectionId))
            {
              Dcm_ResetToDeauthenticatedState(ConnectionId);
            }

            pMsgContext->resDataLen = 2;
            pMsgContext->resData[0] = pMsgContext->reqData[0];
            /* @Trace: SWS_Dcm_01565 */
            pMsgContext->resData[1] = DE_AUTHENTICATION_SUCCESSFUL;
          }
          else if (E_NOT_OK == RetVal)
          {
            Dcm_InternalSetNegResponse(pMsgContext, *pErrorCode);
          }
          else
          {
            *pErrorCode = DCM_GENERAL_REJECT;
            Dcm_InternalSetNegResponse(pMsgContext, *pErrorCode);

            RetVal = E_NOT_OK;
          }

          Dcm_InternalProcessingDone(pMsgContext, DCM_SYNC_DONE);
        }
        else
        {
          /* Update AuthenticationES processing state */
          Dcm_GaaAuthenConnectionESInfo[AuthConIdx].ESProcessingState = DCM_DEAUTENTICATE_PENDING;

          /* Async processing */
          Dcm_StartTimerExt(
            DCM_AUTHENTICATION_WAITING_ASYNCFUNC_TIMER
            , DCM_AUTHENTICATION_WAITING_ASYNCFUNC_TIME
            , &Dcm_AuthenticationReProcessing
            , &Dcm_CanncelAuthenticationESProcessingByTimeOut);

          RetVal = E_OK;
        }
      }
      else
      {
        /* Invalid AuthenticationES connection index */
      
        *pErrorCode = DCM_GENERAL_REJECT;
        Dcm_InternalSetNegResponse(pMsgContext, *pErrorCode);
        Dcm_InternalProcessingDone(pMsgContext, DCM_SYNC_DONE);
      }
    }
    #else
    DCM_UNUSED(0);
    #endif
  }
  else
  {
    #if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
    Dcm_AuthenticationProcessingStateType AuthProcessingState;

    if (DCM_INITIAL == OpStatus)
    {
      Dcm_SetAuthProcessingState(DEAUTHENTICATE_INITIAL);
      
      /* Start DCM_AUTHENTICATION_WAITING_ASYNCFUNC_TIMER timer for aysnchronous function call. */
      Dcm_StartTimerExt(
        DCM_AUTHENTICATION_WAITING_ASYNCFUNC_TIMER
        , DCM_AUTHENTICATION_WAITING_ASYNCFUNC_TIME
        , &Dcm_AuthenticationReProcessing
        , &Dcm_CancelAsyncFuntionCall);
    }
  
    AuthProcessingState = Dcm_GetAuthProcessingState();

    RetVal = AuthDispatchTable[AuthProcessingState](
      pMsgContext, pErrorCode);

    if (E_OK != RetVal)
    {
      Dcm_SetAuthProcessingState(AUTHENTICATION_NEGATIVE_RESPONSE);
    }
    #else
    DCM_UNUSED(0);
    #endif
  }
  
  return RetVal;
}

/*******************************************************************************
** Function Name        : Dcm_ProcessAuthenticationConfiguration              **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Main process function for sub function              **
**                        authenticationConfiguration                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : OpStatus                                            **
**                                                                            **
** InOut Parameters     : pMsgContext                                         **
**                                                                            **
** Output Parameters    : pErrorCode                                          **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SWS_Dcm_01533 */
/* polyspace +4 MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
static FUNC(Std_ReturnType, DCM_CODE) Dcm_ProcessAuthenticationConfiguration(
  Dcm_OpStatusType OpStatus
  , Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pErrorCode)
{
  Std_ReturnType RetVal = E_OK;

  if (1 != pMsgContext->reqDataLen)
  {
    Dcm_InternalSetNegResponse(pMsgContext, 
      DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT);
    Dcm_InternalProcessingDone(pMsgContext, DCM_SYNC_DONE);
  }
  else
  {
    pMsgContext->resDataLen = 2;
    pMsgContext->resData[0] = pMsgContext->reqData[0];
    pMsgContext->resData[1] = AUTHENTICATION_CONFIGURATION_APCE;

    Dcm_InternalProcessingDone(pMsgContext, DCM_SYNC_DONE);
  }

  DCM_UNUSED(OpStatus);
  DCM_UNUSED(pErrorCode);
  return RetVal;
}

/*******************************************************************************
** Function Name        : Dcm_ProcessNotSupport                               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Main process function in case the sub function      **
**                        is not supported by Dcm module                      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : OpStatus                                            **
**                                                                            **
** InOut Parameters     : pMsgContext                                         **
**                                                                            **
** Output Parameters    : pErrorCode                                          **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* polyspace +4 MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
static FUNC(Std_ReturnType, DCM_CODE) Dcm_ProcessNotSupport(
  Dcm_OpStatusType OpStatus
  , Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pErrorCode)
{
  Std_ReturnType RetVal = E_OK;

  Dcm_InternalSetNegResponse(pMsgContext, DCM_E_SUBFUNCTIONNOTSUPPORTED);
  Dcm_InternalProcessingDone(pMsgContext, DCM_SYNC_DONE);

  DCM_UNUSED(OpStatus);
  DCM_UNUSED(pErrorCode);
  return RetVal;
}

/*******************************************************************************
** Function Name        : Dcm_IsServiceBypassAuthenticationCheck              **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Check if the service can be bypass                  **
**                        the authentication check or not                     **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : pServiceCfg                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SWS_Dcm_01536 SWS_Dcm_01558 */
static FUNC(boolean, DCM_CODE) Dcm_IsServiceBypassAuthenticationCheck(
  Dcm_ServiceIdConfigConstPtrType pServiceCfg)
{
  boolean ChkVal = DCM_FALSE;
  uint8 ServiceId = pServiceCfg->ucServiceId;

  if ((ServiceId < UDS_SERVICE_ID_RANGE_LOW)
      || (UDS_SERVICE_ID_AUTHENTICATION == ServiceId)
      || (DCM_TESTERPRESENT == ServiceId))
  {
    ChkVal = DCM_TRUE;
  }

  return ChkVal;
}

/*******************************************************************************
** Function Name        : Dcm_ValidateAccessRightsWithWLDid                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Validate access rights with white list for did      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pData, DataLen                                      **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_DSP_AUTHENTICATION_WHITE_LIST_DID_CONFIGURED == STD_ON)
FUNC(boolean, DCM_CODE) Dcm_ValidateAccessRightsWithWLDid(
  Dcm_Uint8ConstPtrType pData
  , uint32 DataLen)
{
  boolean RetVal = DCM_FALSE;
  uint8 AuthConIdx;
  P2VAR(Dcm_PduIdTable, AUTOMATIC, DCM_APPL_DATA) pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  uint16 ConnectionId = pPduIdTable->RxConnectionId;

  /* polyspace +1 DEFECT:DEAD_CODE MISRA-C3:2.1 MISRA-C3:14.3 CWE:561 CWE:570 CWE:571 [Justified:Low] "Depend on Configuration */
  if (DCM_TRUE == Dcm_IsAuthenticationConnectionES(ConnectionId))
  {
    #if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
    uint32 LulMaxLength;
    uint32 LucIndex;
    P2CONST(uint8, AUTOMATIC, DCM_APPL_CONST) LpWL;

    /* polyspace +1 DEFECT:DEAD_CODE MISRA-C3:2.1 MISRA-C3:14.3 CWE:561 CWE:570 CWE:571 [Justified:Low] "Depend on Configuration */
    if (DCM_TRUE == Dcm_IsAuthenticatedConnection(ConnectionId))
    {
      /*WL DID fomat: DIDHighByte DIDLowByte AccessByte */
      AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);
      if (AuthConIdx != (uint8)AUTHENTICATION_CONNECTION_ID_NOT_CONFIGURED)
      {
        LulMaxLength =  Dcm_GaaAuthenticationConnectionESConfig[AuthConIdx].ucWLDidSize;
        LpWL = Dcm_GaaAuthenticationConnectionESConfig[AuthConIdx].pWLDid;
        LucIndex = 0;

        while (LucIndex < LulMaxLength)
        {
          /* check 2 bytes DID */
          if (DCM_TRUE == Dcm_MemCompare(pData, LpWL, DCM_TWO, DCM_EQUALS))
          {
            /* check the access byte */
            if ((pData[DCM_TWO] & LpWL[DCM_TWO]) != 0U)
            {
              RetVal = DCM_TRUE;

              /* exit loop */
              LucIndex = LulMaxLength;
            }
          }
          /* move to the next DID */
          LucIndex = LucIndex + 3; /* 2B DID + 1B Read/WriteID */
          LpWL = &LpWL[LucIndex];
        }
      }
    }
    DCM_UNUSED(DataLen);
    #else
    DCM_UNUSED(0);
    #endif
  }
  else
  {
    #if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
    if (DCM_TRUE == Dcm_IsAuthenticatedConnection(ConnectionId))
    {
      AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);
      if (AuthConIdx != (uint8)AUTHENTICATION_CONNECTION_ID_NOT_CONFIGURED)
      {
        Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg;
        Dcm_AuthenticationElementPtrType pAuthEle;
        pAuthConCfg = &Dcm_GaaAuthenticationConnectionConfig[AuthConIdx];
        pAuthEle = pAuthConCfg->pWLDid;
        if (NULL_PTR != pAuthEle)
        {
          RetVal = Dcm_ExtendValidateAccessRightsWithWhiteList(
            pData, DataLen, pAuthEle);
        }
      }
    }
    #else
    DCM_UNUSED(0);
    #endif
  }

  return RetVal;
}
#endif /* DCM_DSP_AUTHENTICATION_WHITE_LIST_DID_CONFIGURED == STD_ON */

/*******************************************************************************
** Function Name        : Dcm_ValidateAccessRightsWithWLRid                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Validate access rights with white list for rid      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pData, DataLen                                      **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_DSP_AUTHENTICATION_WHITE_LIST_RID_CONFIGURED == STD_ON)
FUNC(boolean, DCM_CODE) Dcm_ValidateAccessRightsWithWLRid(
  Dcm_Uint8ConstPtrType pData
  , uint32 DataLen)
{
  boolean RetVal = DCM_FALSE;
  P2VAR(Dcm_PduIdTable, AUTOMATIC, DCM_APPL_DATA) pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  uint16 ConnectionId = pPduIdTable->RxConnectionId;
  uint8 AuthConIdx;

  /* polyspace +1 DEFECT:DEAD_CODE MISRA-C3:2.1 MISRA-C3:14.3 CWE:561 CWE:570 CWE:571 [Justified:Low] "Depend on Configuration */
  if (DCM_TRUE == Dcm_IsAuthenticationConnectionES(ConnectionId))
  {
    #if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
    /* polyspace +1 DEFECT:DEAD_CODE MISRA-C3:2.1 MISRA-C3:14.3 CWE:561 CWE:570 CWE:571 [Justified:Low] "Depend on Configuration */
    if (DCM_TRUE == Dcm_IsAuthenticatedConnection(ConnectionId))
    {
      /*WL DID fomat: RIDHighByte RIDLowByte AccessByte */
      AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);
      if (AuthConIdx != (uint8)AUTHENTICATION_CONNECTION_ID_NOT_CONFIGURED)
      {
        uint32 LulMaxLength;
        uint32 LucIndex;
        P2CONST(uint8, AUTOMATIC, DCM_APPL_CONST) LpWL;
        LulMaxLength =  Dcm_GaaAuthenticationConnectionESConfig[AuthConIdx].ucWLRidSize;
        LpWL = Dcm_GaaAuthenticationConnectionESConfig[AuthConIdx].pWLRid;
        LucIndex = 0;

        while (LucIndex < LulMaxLength)
        {
          /* check 2 bytes RID */
          if (DCM_TRUE == Dcm_MemCompare(pData, LpWL, DCM_TWO, DCM_EQUALS))
          {
            /* check the access byte */
            if ((pData[DCM_TWO] & LpWL[DCM_TWO]) != 0U)
            {
              RetVal = DCM_TRUE;

              /*exit loop*/
              LucIndex = LulMaxLength;
            }
          }
          /* move to the next DID */
          LucIndex = LucIndex + 3;
          LpWL = &LpWL[LucIndex];
        }
      }
    }
    DCM_UNUSED(DataLen);
    #else
    DCM_UNUSED(0);
    #endif
  }
  else
  {
    #if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
    if (DCM_TRUE == Dcm_IsAuthenticatedConnection(ConnectionId))
    {
      AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);
      if (AuthConIdx != (uint8)AUTHENTICATION_CONNECTION_ID_NOT_CONFIGURED)
      {
        Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg;
        Dcm_AuthenticationElementPtrType pAuthEle;
        pAuthConCfg = &Dcm_GaaAuthenticationConnectionConfig[AuthConIdx];
        pAuthEle = pAuthConCfg->pWLRid;

        if (NULL_PTR != pAuthEle)
        {
          RetVal = Dcm_ExtendValidateAccessRightsWithWhiteList(
            pData, DataLen, pAuthEle);
        }
      }
    }
    #else
    DCM_UNUSED(0);
    #endif
  }
  return RetVal;
}
#endif /*DCM_DSP_AUTHENTICATION_WHITE_LIST_RID_CONFIGURED == STD_ON*/

/*******************************************************************************
** Function Name        : Dcm_ValidateAccessRightsWithWLMemorySelection       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Validate access rights with white list              **
**                        for memory selection of read dtc service            **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pData, DataLen                                      **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_DSP_AUTHENTICATION_WHITE_LIST_MEMORY_SELECTION_CONFIGURED == STD_ON)
FUNC(boolean, DCM_CODE) Dcm_ValidateAccessRightsWithWLMemorySelection(
  Dcm_Uint8ConstPtrType pData)
{
  boolean RetVal = DCM_FALSE;
  P2VAR(Dcm_PduIdTable, AUTOMATIC, DCM_APPL_DATA)  pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  uint16 ConnectionId = pPduIdTable->RxConnectionId;

  /* polyspace +1 DEFECT:DEAD_CODE MISRA-C3:2.1 MISRA-C3:14.3 CWE:561 CWE:570 CWE:571 [Justified:Low] "Depend on Configuration */
  if (DCM_TRUE == Dcm_IsAuthenticationConnectionES(ConnectionId))
  {
    /* Do Nothing */
    DCM_UNUSED(0);
  }
  else
  {
    #if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
    /* polyspace +1 DEFECT:DEAD_CODE MISRA-C3:2.1 MISRA-C3:14.3 CWE:561 CWE:570 CWE:571 [Justified:Low] "Depend on Configuration */
    if (DCM_TRUE == Dcm_IsAuthenticatedConnection(ConnectionId))
    {
      uint8 AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);
      if (AuthConIdx != (uint8)AUTHENTICATION_CONNECTION_ID_NOT_CONFIGURED)
      {
        Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg;
        Dcm_AuthenticationElementPtrType pAuthEle;
        pAuthConCfg = &Dcm_GaaAuthenticationConnectionConfig[AuthConIdx];
        pAuthEle = pAuthConCfg->pWLMemorySelection;
        if (NULL_PTR != pAuthEle)
        {
          uint8 idx;
          for (idx = 0; idx < DCM_AUTHENTICATION_WHITE_LIST_MEMORY_SELECTION_MAX_SIZE; idx++)
          {
              /* Checks on service 0x19 parameter MemorySelection */
            if (pData[0] == pAuthEle->pData[idx])
            {
              RetVal = DCM_TRUE;
              break;
            }
          }
        }
      }
    }
    #else
    DCM_UNUSED(pData);
    #endif
  }
  return RetVal;
}
#endif /* (DCM_DSP_AUTHENTICATION_WHITE_LIST_MEMORY_SELECTION_CONFIGURED == STD_ON) */

/*******************************************************************************
** Function Name        : Dcm_IsAuthenticatedConnection                       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Check if the connection is authenticated or not     **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : ConnectionId                                        **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* polyspace-begin CODE-METRICS:CALLING [Justified:Low] "High risk of code changes: Changes have wide impact" */
FUNC(boolean, DCM_CODE) Dcm_IsAuthenticatedConnection(
  uint16 ConnectionId)
{
  boolean RetVal = DCM_FALSE;

  /* polyspace +1 DEFECT:DEAD_CODE MISRA-C3:2.1 MISRA-C3:14.3 CWE:561 CWE:570 CWE:571 [Justified:Low] "Depend on Configuration */
  if (DCM_TRUE == Dcm_IsAuthenticationConnectionES(ConnectionId))
  {
    #if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
    uint8 AuthenticationIdIndex;
    AuthenticationIdIndex = Dcm_GetAuthConnectionIndex(ConnectionId);

    if (AuthenticationIdIndex < DCM_AUTHENTICATION_CONNECTION_ES_NUM)
    {
      if (DCM_AUTHENTICATED == Dcm_GaaAuthenConnectionESInfo[AuthenticationIdIndex].State)
      {
        RetVal = DCM_TRUE;
      }
    }
    #else
    DCM_UNUSED(0);
    #endif
  }
  else
  {
    #if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
    Dcm_AuthenticationConnectionInfoType AuthConInfo;
    boolean ChkVal = Dcm_GetAuthenticationConnectionInfo(
      ConnectionId, &AuthConInfo);

    if ((DCM_TRUE == ChkVal)
        && (DCM_AUTHENTICATED == AuthConInfo.State))
    {
      RetVal = DCM_TRUE;
    }
    #else
    DCM_UNUSED(0);
    #endif
  }
  return RetVal;
}
/* polyspace-end CODE-METRICS:CALLING [Justified:Low] "High risk of code changes: Changes have wide impact" */
/*******************************************************************************
** Function Name        : Dcm_GetAuthConnectionIndex                          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Get the configuration index of authentication       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : ConnectionId                                        **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : uint8                                               **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* polyspace-begin CODE-METRIC:CALLING [Justified:Low] "High risk of code changes: Changes have wide impact" */
FUNC(uint8, DCM_CODE) Dcm_GetAuthConnectionIndex(
  uint16 ConnectionId)
{
  uint8 AuthConIdx = AUTHENTICATION_CONNECTION_ID_NOT_CONFIGURED;

  /* polyspace +1 DEFECT:DEAD_CODE MISRA-C3:2.1 MISRA-C3:14.3 CWE:561 CWE:570 CWE:571 [Justified:Low] "Depend on Configuration */
  if (DCM_TRUE == Dcm_IsAuthenticationConnectionES(ConnectionId))
  {
    #if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
    for (uint8 idx = 0; idx < DCM_AUTHENTICATION_CONNECTION_ES_NUM; idx++)
    {
      if (ConnectionId == Dcm_GaaAuthenticationConnectionESConfig[idx].usConnectionId)
      {
        AuthConIdx = idx;
        break;
      }
    }
    #else
    DCM_UNUSED(0);
    #endif
  }
  else
  {
    #if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
    for (uint8 idx = 0; idx < DCM_AUTHENTICATION_CONNECTION_NUM; idx++)
    {
      if (ConnectionId == Dcm_GaaAuthConnectionIds[idx])
      {
        AuthConIdx = idx;
        break;
      }
    }
    #else
    DCM_UNUSED(0);
    #endif
  }
  return AuthConIdx;
}
/* polyspace-end CODE-METRIC:CALLING [Justified:Low] "High risk of code changes: Changes have wide impact" */

/*******************************************************************************
** Function Name        : Dcm_GetAuthenticationConnectionInfo                 **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Get Authentication Connection Information           **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : ConnectionId                                        **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pAuthConInfo                                        **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
FUNC(boolean, DCM_CODE) Dcm_GetAuthenticationConnectionInfo(
  uint16 ConnectionId
  , Dcm_AuthenticationConnectionInfoPtrType pAuthConInfo)
{
  /* @Trace: Dcm_SUD_API_20103 */
  boolean RetVal = DCM_FALSE;
  uint8 AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);

  if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_NUM)
  {
    /* @Trace: Dcm_SUD_API_20102 */
    Dcm_AuthenticationConnectionInfoPtrType pMyAuthConInfo;
    pMyAuthConInfo = &Dcm_GaaAuthenConnectionInfo[AuthConIdx];

    pAuthConInfo->State = pMyAuthConInfo->State;
    Dcm_MemCopy(pAuthConInfo->Role, 
      pMyAuthConInfo->Role, DCM_AUTHENTICATION_ROLE_SIZE);

    RetVal = DCM_TRUE;
  }

  return RetVal;
}
#endif
/*******************************************************************************
** Function Name        : Dcm_SetAuthenticationConnectionInfo                 **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Set Authentication Connection Information           **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : ConnectionId, pAuthConInfo                          **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
FUNC(boolean, DCM_CODE) Dcm_SetAuthenticationConnectionInfo(
  uint16 ConnectionId
  , Dcm_AuthenticationConnectionInfoConstPtrType pAuthConInfo)
{
  /* @Trace: Dcm_SUD_API_20105 */
  boolean RetVal = DCM_FALSE;
  uint8 AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);

  if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_NUM)
  {
    /* @Trace: Dcm_SUD_API_20104 */
    Dcm_AuthenticationConnectionInfoPtrType pMyAuthConInfo;
    pMyAuthConInfo = &Dcm_GaaAuthenConnectionInfo[AuthConIdx];

    pMyAuthConInfo->State = pAuthConInfo->State;
    Dcm_MemCopy(pMyAuthConInfo->Role, 
      pAuthConInfo->Role, DCM_AUTHENTICATION_ROLE_SIZE);

    RetVal = DCM_TRUE;
  }

  return RetVal;
}
#endif
/*******************************************************************************
** Function Name        : Dcm_ResetToDeauthenticatedState                     **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Reset To Deauthenticated State                      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : ConnectionId                                        **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SWS_Dcm_01485 SRS_Diag_04239 */
FUNC(void, DCM_CODE) Dcm_ResetToDeauthenticatedState(
  uint16 ConnectionId)
{
  /* polyspace +1 DEFECT:DEAD_CODE MISRA-C3:2.1 MISRA-C3:14.3 CWE:561 CWE:570 CWE:571 [Justified:Low] "Depend on Configuration */
  if (DCM_TRUE == Dcm_IsAuthenticationConnectionES(ConnectionId))
  {
    #if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
    uint8 AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);

    if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_ES_NUM)
    {
      Dcm_GaaAuthenConnectionESInfo[AuthConIdx].State = DCM_DEAUTHENTICATED;

      Dcm_GaaAuthenConnectionESInfo[AuthConIdx].ESProcessingState = DCM_AUTHENTICATION_IDLE;

      Dcm_MemCopy(Dcm_GaaAuthenConnectionESInfo[AuthConIdx].Role, 
        Dcm_AuthenticationConfig.DeauthenticatedRole, DCM_AUTHENTICATION_ROLE_SIZE);

      (void)Dcm_GaaAuthenticationConnectionESConfig[AuthConIdx].pSchMSwitchAuthenticationStateFun
        (DCM_DEAUTHENTICATED);
    }
    #else
    DCM_UNUSED(0);
    #endif
  }
  else
  {
    #if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
    Dcm_AuthenticationConnectionInfoPtrType pAuthConInfo;
    Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg;
    uint8 AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);

    if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_NUM)
    {
      pAuthConInfo = &Dcm_GaaAuthenConnectionInfo[AuthConIdx];

      pAuthConInfo->State = DCM_DEAUTHENTICATED;

      Dcm_MemCopy(pAuthConInfo->Role, 
        Dcm_AuthenticationConfig.DeauthenticatedRole, DCM_AUTHENTICATION_ROLE_SIZE);

      pAuthConCfg = &Dcm_GaaAuthenticationConnectionConfig[AuthConIdx];

      (void)pAuthConCfg->pSchMSwitchAuthenticationStateFun(DCM_DEAUTHENTICATED);

      Dcm_ResetAuthProcessingInfo(pAuthConInfo);

      /* Reset last valid client certificate */
      Dcm_MemClear(
        &pAuthConInfo->LastValidClientCertData[0U]
        , AUTHENTICATION_MAX_DATALENGTH);
        
      pAuthConInfo->LastValidClientCertDataLength = 0U;
    }
    #else
    DCM_UNUSED(0);
    #endif
  }
}

/*******************************************************************************
** Function Name        : Dcm_TransitIntoAuthenticatedState                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Transit Into Authenticated State                    **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : ConnectionId                                        **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SWS_Dcm_01528 SWS_Dcm_01531 SWS_Dcm_01532 */
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "High risk of code changes: Changes have wide impact" */
FUNC(boolean, DCM_CODE) Dcm_TransitIntoAuthenticatedState(
  uint16 ConnectionId)
{
  /* @Trace: Dcm_SUD_API_20115 */
  boolean RetVal = DCM_FALSE;

  /* polyspace +1 DEFECT:DEAD_CODE MISRA-C3:2.1 MISRA-C3:14.3 CWE:561 CWE:570 CWE:571 [Justified:Low] "Depend on Configuration */
  if (DCM_TRUE == Dcm_IsAuthenticationConnectionES(ConnectionId))
  {
    #if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
    uint8 AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);

    if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_ES_NUM)
    {
      Dcm_GaaAuthenConnectionESInfo[AuthConIdx].State = DCM_AUTHENTICATED;

      (void)Dcm_GaaAuthenticationConnectionESConfig[AuthConIdx].pSchMSwitchAuthenticationStateFun
        (DCM_AUTHENTICATED);

      Dcm_MemCopy(Dcm_GaaAuthenConnectionESInfo[AuthConIdx].Role, 
        Dcm_GaaAuthenticationConnectionESConfig[AuthConIdx].AuthenticatedRole, 
        DCM_AUTHENTICATION_ROLE_SIZE);

      RetVal = DCM_TRUE;
    }
    #else
    DCM_UNUSED(0);
    #endif
  }
  else
  {
    #if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
    uint8 AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);

    if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_NUM)
    {
      Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg;
      Dcm_AuthenticationConnectionInfoPtrType pAuthConInfo;

      pAuthConCfg = &Dcm_GaaAuthenticationConnectionConfig[AuthConIdx];

      /* @Trace: Dcm_SUD_API_20116 */
      pAuthConInfo = &Dcm_GaaAuthenConnectionInfo[AuthConIdx];
      
      pAuthConInfo->State = DCM_AUTHENTICATED;

      (void)pAuthConCfg->pSchMSwitchAuthenticationStateFun(DCM_AUTHENTICATED);

      /* @Trace: SWS_Dcm_01514 */
      Dcm_MemCopy(pAuthConInfo->Role, 
        pAuthConCfg->pRole->pData, DCM_AUTHENTICATION_ROLE_SIZE);
      
      /* Store current valid ClientCertificate for later recovery in case of failures */
      Dcm_UpdateLastValidClientCertificate(pAuthConInfo);

      RetVal = DCM_TRUE;
    }
    #else
    DCM_UNUSED(0);
    #endif
  }

  return RetVal;
}
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "High risk of code changes: Changes have wide impact" */

/*******************************************************************************
** Function Name        : Dcm_VerifyAuthenticationRole                        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Check if the authentication role is accepted or not **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : AssignedRole, ProvidedRole                          **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SWS_Dcm_01522 SWS_Dcm_01523 */
/* polyspace +3 MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
static FUNC(boolean, DCM_CODE) Dcm_VerifyAuthenticationRole(
  Dcm_AuthenticationRoleType AssignedRole
  , Dcm_AuthenticationRoleType ProvidedRole)
{
  /* @Trace: Dcm_SUD_API_20119 */
  boolean ChkVal = DCM_FALSE;

  for (uint8 idx = 0; idx < DCM_AUTHENTICATION_ROLE_SIZE; idx++)
  {
    if (0 < (AssignedRole[idx] & ProvidedRole[idx]))
    {
      /* @Trace: Dcm_SUD_API_20120 */
      ChkVal = DCM_TRUE;
      break;
    }
  }

  return ChkVal;
}

/*******************************************************************************
** Function Name        : Dcm_ValidateAccessRightsWithWLServices              **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Validate Access Rights With white list for services **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SWS_Dcm_01562 */
static FUNC(boolean, DCM_CODE) Dcm_ValidateAccessRightsWithWLServices(void)
{
  /* @Trace: Dcm_SUD_API_20123 */
  boolean RetVal = DCM_FALSE;
  uint8 LucChkValue = DCM_FALSE;
  Dcm_PduIdTablePtrType pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  uint8 RxBufferId = pPduIdTable->ucRxBufferId;
  P2CONST(uint8, AUTOMATIC, DCM_APPL_CONST) pReqData = Dcm_GaaBufferConfig[RxBufferId].pBufferArea;
  uint16 ConnectionId = pPduIdTable->RxConnectionId;
  uint8 ProtocolIdx = Dcm_GetProtocolTypeIndex(Dcm_GddProtocolType);
  uint8 AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);

  /* polyspace +1 DEFECT:DEAD_CODE MISRA-C3:2.1 MISRA-C3:14.3 CWE:561 CWE:570 CWE:571 [Justified:Low] "Depend on Configuration */
  if ((DCM_TRUE == Dcm_IsAuthenticatedConnection(ConnectionId))
    && (ProtocolIdx < DCM_NUM_OF_PROTOCOLCONFIG))
  {
    LucChkValue = DCM_TRUE;
  }

  if (LucChkValue == DCM_TRUE)
  {
    /* polyspace +1 DEFECT:DEAD_CODE MISRA-C3:2.1 MISRA-C3:14.3 CWE:561 CWE:570 CWE:571 [Justified:Low] "Depend on Configuration */
    if (DCM_TRUE == Dcm_IsAuthenticationConnectionES(ConnectionId))
    {
      #if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
      if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_ES_NUM)
      {
        uint32 element_MaxLen = Dcm_GaaAuthenticationConnectionESConfig[AuthConIdx].ucWLSidWithoutSubfuncSize;
        uint32 index_AuthEleData = 0;
        uint8 wlSID;
        while (index_AuthEleData < element_MaxLen)
        {
          wlSID = Dcm_GaaAuthenticationConnectionESConfig[AuthConIdx].pWLSidsWithoutSubfunction[index_AuthEleData];
          if (*pReqData == wlSID)
          {
            RetVal = DCM_TRUE;
            
            /* exit loop */
            index_AuthEleData = element_MaxLen;
          }
          else
          {
            index_AuthEleData++;
          }
        }
      }
      #else
      DCM_UNUSED(0);
      #endif
    }
    else
    {
      #if ((DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO) \
        && (DCM_DSP_AUTHENTICATION_WHITE_LIST_SERVICES_CONFIGURED == STD_ON))
      if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_NUM)
      {
        Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg;
        Dcm_AuthenticationElementPtrType pAuthEle;
        uint32 EleDataLen = DCM_ZERO;
        uint32 EleDataIdx = DCM_ZERO;
        
        pAuthConCfg = &Dcm_GaaAuthenticationConnectionConfig[AuthConIdx];
        pAuthEle = pAuthConCfg->pWLServices;

        if (NULL_PTR != pAuthEle)
        {
          for (uint8 idx = 0U; idx < DCM_AUTHENTICATION_WHITE_LIST_MAX_ELEMENT; idx++)
          {
            /* Get element length */
            EleDataLen = pAuthEle->pDataEleLen[idx];

            if (DCM_ONE <= EleDataLen)
            {              
              /* Checks on Service ID level */
              /* @Trace: SWS_Dcm_01541 */
              if (pReqData[0U] == pAuthEle->pData[EleDataIdx])
              {
                RetVal = DCM_TRUE;
                break;
              }
            }
            
            /* Update index of pData */
            EleDataIdx += EleDataLen;
          }
        }
      }
      #else
      DCM_UNUSED(0);
      #endif
    }
    #if ((DCM_AUTHENTICATION_CONNECTION_ES_NUM == DCM_ZERO) \
        && ((DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO) \
        && (DCM_DSP_AUTHENTICATION_WHITE_LIST_SERVICES_CONFIGURED != STD_ON)))
        DCM_UNUSED(AuthConIdx);
        DCM_UNUSED(pReqData);
    #endif
  }
  return RetVal;
}

/*******************************************************************************
** Function Name        : Dcm_ExtendValidateAccessRightsWithWhiteList         **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Extend Validate Access Rights With White List       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pData, DataLen, pAuthEle                            **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
#if ((DCM_DSP_AUTHENTICATION_WHITE_LIST_DID_CONFIGURED == STD_ON) \
  || (DCM_DSP_AUTHENTICATION_WHITE_LIST_RID_CONFIGURED == STD_ON))
/* polyspace +4 MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
static FUNC(boolean, DCM_CODE) Dcm_ExtendValidateAccessRightsWithWhiteList(
  Dcm_Uint8ConstPtrType pData
  , uint32 DataLen
  , Dcm_AuthenticationElementPtrType pAuthEle)
{
  boolean ChkVal = DCM_FALSE;
  uint32 EleDataLen = 0;
  uint32 EleDataIdx = 0;

  /* @Trace: Dcm_SUD_API_20133 */
  for (uint8 idx = 0; idx < DCM_AUTHENTICATION_WHITE_LIST_MAX_ELEMENT; idx++)
  {
    /* @Trace: Dcm_SUD_API_20132 */
    EleDataLen = pAuthEle->pDataEleLen[idx];
    if ((0 < EleDataLen) && (EleDataLen <= DataLen))
    {
      /* @Trace: Dcm_SUD_API_20134 */
      ChkVal = Dcm_MemCompare(pData,
        &pAuthEle->pData[EleDataIdx], EleDataLen-1, DCM_EQUALS);

      if (DCM_TRUE == ChkVal)
      {
        /* @Trace: Dcm_SUD_API_20136 */
        ChkVal = DCM_FALSE;

        if(((pData[EleDataLen - 1]) & \
            (pAuthEle->pData[EleDataIdx + EleDataLen - 1])) > 0)
        {
          /* @Trace: Dcm_SUD_API_20138 */
          ChkVal = DCM_TRUE;
        }
      }

      if (DCM_TRUE == ChkVal)
      {
        /* @Trace: Dcm_SUD_API_20140 */
        break;
      }
    }

    EleDataIdx += EleDataLen;
  }

  return ChkVal;
}
#endif
#endif /* (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO) */

/*******************************************************************************
** Function Name        : Dcm_CheckGeneralNrcModeRule                         **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Check General Nrc Mode Rule                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pErrorCode                                          **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SWS_Dcm_01560 */
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
#if (DCM_AUTHENTICATION_GENERAL_NRC_MODE_RULE == STD_ON)
static FUNC(void, DCM_CODE) Dcm_CheckGeneralNrcModeRule(
  Dcm_NrcPtrType pErrorCode)
{
  /* @Trace: Dcm_SUD_API_20142 */
  
  uint8 ModeRuleIndex = Dcm_AuthenticationConfig.GeneralNrcModeRuleIndex;
  if ((DCM_POS_RESP == Dcm_CheckModeRule(DCM_TRUE, ModeRuleIndex))
      && (NULL_PTR != pErrorCode))
  {
    /* @Trace: Dcm_SUD_API_20144 */
    *pErrorCode = GENERAL_NRC;
  }
}
#endif
#endif /* #(DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO) */

/*******************************************************************************
** Function Name        : Dcm_CheckTargetIdModeRule                           **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Check Target Id Mode Rule                           **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pErrorCode                                          **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SWS_Dcm_01490 SWS_Dcm_01491 SWS_Dcm_01492 */
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
#if (DCM_AUTHENTICATION_TARGET_ID_MODE_RULE == STD_ON)
static FUNC(void, DCM_CODE) Dcm_CheckTargetIdModeRule(
  Dcm_NrcPtrType pErrorCode)
{
  /* @Trace: Dcm_SUD_API_22002 */
  Dcm_PduIdTablePtrType pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  uint16 ConnectionId = pPduIdTable->RxConnectionId;

  uint8 AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);

  if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_NUM)
  {
    /* @Trace: Dcm_SUD_API_22003 */
    Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg;
    pAuthConCfg = &Dcm_GaaAuthenticationConnectionConfig[AuthConIdx];

    uint8 ModeRuleIndex = pAuthConCfg->TargetIdModeRuleIndex;
    if ((DCM_POS_RESP != Dcm_CheckModeRule(DCM_TRUE, ModeRuleIndex))
        && (NULL_PTR != pErrorCode))
    {
      /* @Trace: Dcm_SUD_API_22004 */
      *pErrorCode = DCM_E_CERTIFICATEVERIFICATIONFAILEDINVALIDSCOPE;
    }
  }
}
#endif
#endif /* (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO) */

/*******************************************************************************
** Function Name        : Dcm_ResetAuthenticationElement                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Reset Authentication Element                        **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pAuthEle                                            **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(void, DCM_CODE) Dcm_ResetAuthenticationElement(
  Dcm_AuthenticationElementPtrType pAuthEle)
{
  /* @Trace: Dcm_SUD_API_20147 */
  if (NULL_PTR != pAuthEle)
  {
    /* @Trace: Dcm_SUD_API_20146 */
    Dcm_MemClear(
      pAuthEle->pData, pAuthEle->DataMaxLen);

    Dcm_MemClear(
      (Dcm_Uint8PtrType)pAuthEle->pDataEleLen
      , DCM_AUTHENTICATION_WHITE_LIST_MAX_ELEMENT * sizeof(uint32));

    *(pAuthEle->pDataLen) = 0;
  }
}
#endif

/*******************************************************************************
** Function Name        : Dcm_ReadAuthenticationElementRole                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Read Authentication Element Role                    **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pAuthConCfg                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(boolean, DCM_CODE) Dcm_ReadAuthenticationElementRole(
  Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg)
{
  /* @Trace: Dcm_SUD_API_20149 */
  boolean RetVal = DCM_FALSE;

  if ((NULL_PTR != pAuthConCfg) && (NULL_PTR != pAuthConCfg->pRole))
  {
    /* @Trace: Dcm_SUD_API_20148 */
    KeyM_CertificateIdType CertId = pAuthConCfg->CertId;
    Dcm_AuthenticationElementPtrType pAuthEle = pAuthConCfg->pRole;
    KeyM_CertElementIdType CertEleId = pAuthEle->Id;
    Dcm_Uint8PtrType CertEleData = pAuthEle->pData;
    uint32 CertEleDataLen = pAuthEle->DataMaxLen;

    Std_ReturnType Res = KeyM_CertElementGet(
      CertId, CertEleId, CertEleData, &CertEleDataLen);

    /* @Trace: SWS_Dcm_01515 */
    if ((E_OK == Res)
        && (DCM_AUTHENTICATION_ROLE_SIZE == CertEleDataLen))
    {
      /* @Trace: Dcm_SUD_API_20150 */
      *(pAuthEle->pDataLen) = CertEleDataLen;
      RetVal = DCM_TRUE;
    }
  }

  return RetVal;
}
#endif
/*******************************************************************************
** Function Name        : Dcm_ReadAuthenticationElementWLServices             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Read Authentication Element white list for Services **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pAuthConCfg                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(boolean, DCM_CODE) Dcm_ReadAuthenticationElementWLServices(
    Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg)
{
  /* @Trace: Dcm_SUD_API_20153 */
  boolean RetVal = DCM_TRUE;

  #if (DCM_DSP_AUTHENTICATION_WHITE_LIST_SERVICES_CONFIGURED == STD_ON)
  if ((NULL_PTR != pAuthConCfg) && (NULL_PTR != pAuthConCfg->pWLServices))
  {
    /* @Trace: Dcm_SUD_API_20152 */
    KeyM_CertificateIdType CertId = pAuthConCfg->CertId;
    Dcm_AuthenticationElementPtrType pAuthEle = pAuthConCfg->pWLServices;
    uint32 WLMaxSize = DCM_AUTHENTICATION_WHITE_LIST_SERVICES_MAX_SIZE;

    RetVal = Dcm_ReadAuthenticationElementWhiteList(CertId, pAuthEle, WLMaxSize);
  }
  #else
  DCM_UNUSED(pAuthConCfg);
  #endif

  return RetVal;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_ReadAuthenticationElementWLDid                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Read Authentication Element White List for Did      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pAuthConCfg                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(boolean, DCM_CODE) Dcm_ReadAuthenticationElementWLDid(
  Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg)
{
  boolean RetVal = DCM_TRUE;

  /* @Trace: Dcm_SUD_API_20154 */
  #if (DCM_DSP_AUTHENTICATION_WHITE_LIST_DID_CONFIGURED == STD_ON)
  if ((NULL_PTR != pAuthConCfg) && (NULL_PTR != pAuthConCfg->pWLDid))
  {
    /* @Trace: Dcm_SUD_API_20156 */
    KeyM_CertificateIdType CertId = pAuthConCfg->CertId;
    Dcm_AuthenticationElementPtrType pAuthEle = pAuthConCfg->pWLDid;
    uint32 WLMaxSize = DCM_AUTHENTICATION_WHITE_LIST_DID_MAX_SIZE;

    RetVal = Dcm_ReadAuthenticationElementWhiteList(CertId, pAuthEle, WLMaxSize);
  }
  #else
  DCM_UNUSED(pAuthConCfg);
  #endif

  return RetVal;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_ReadAuthenticationElementWLMemorySelection      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Read Authentication Element White List for          **
**                        Memory Selection of Read DTC Service                **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pAuthConCfg                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(boolean, DCM_CODE) Dcm_ReadAuthenticationElementWLMemorySelection(
  Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg)
{
  boolean RetVal = DCM_TRUE;

  /* @Trace: Dcm_SUD_API_20158 */
  #if (DCM_DSP_AUTHENTICATION_WHITE_LIST_MEMORY_SELECTION_CONFIGURED == STD_ON)
  if ((NULL_PTR != pAuthConCfg) && (NULL_PTR != pAuthConCfg->pWLMemorySelection))
  {
    /* @Trace: Dcm_SUD_API_20160 */
    KeyM_CertificateIdType CertId = pAuthConCfg->CertId;
    Dcm_AuthenticationElementPtrType pAuthEle = pAuthConCfg->pWLMemorySelection;
    uint32 WLMaxSize = DCM_AUTHENTICATION_WHITE_LIST_MEMORY_SELECTION_MAX_SIZE;

    RetVal = Dcm_ReadAuthenticationElementWhiteList(CertId, pAuthEle, WLMaxSize);
  }
  #else
  DCM_UNUSED(pAuthConCfg);
  #endif

  return RetVal;
}
#endif
/*******************************************************************************
** Function Name        : Dcm_ReadAuthenticationElementWLRid                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Read Authentication Element White List for Rid      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pAuthConCfg                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(boolean, DCM_CODE) Dcm_ReadAuthenticationElementWLRid(
  Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg)
{
  boolean RetVal = DCM_TRUE;

  /* @Trace: Dcm_SUD_API_20162 */
  #if (DCM_DSP_AUTHENTICATION_WHITE_LIST_RID_CONFIGURED == STD_ON)
  if ((NULL_PTR != pAuthConCfg) && (NULL_PTR != pAuthConCfg->pWLRid))
  {
    /* @Trace: Dcm_SUD_API_20164 */
    KeyM_CertificateIdType CertId = pAuthConCfg->CertId;
    Dcm_AuthenticationElementPtrType pAuthEle = pAuthConCfg->pWLRid;
    uint32 WLMaxSize = DCM_AUTHENTICATION_WHITE_LIST_RID_MAX_SIZE;

    RetVal = Dcm_ReadAuthenticationElementWhiteList(CertId, pAuthEle, WLMaxSize);
  }
  #else
  DCM_UNUSED(pAuthConCfg);
  #endif

  return RetVal;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_ReadAuthenticationElementWhiteList              **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Read Authentication Element White List              **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : CertId, WLMaxSize                                   **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pAuthEle                                            **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(boolean, DCM_CODE) Dcm_ReadAuthenticationElementWhiteList(
  KeyM_CertificateIdType CertId
  , Dcm_AuthenticationElementPtrType pAuthEle
  , uint32 WLMaxSize)
{
  boolean RetVal = DCM_FALSE;

  if (NULL_PTR != pAuthEle)
  {
    /* reset data if re-enter authenticated state */
    if (0 < *(pAuthEle->pDataLen))
    {
      Dcm_ResetAuthenticationElement(pAuthEle);
    }

    KeyM_CertElementIdType CertEleId = pAuthEle->Id;
    KeyM_CertElementIteratorType CertEleIte;
    Dcm_Uint8PtrType CertEleData = pAuthEle->pData;
    uint32 CertEleDataLen = pAuthEle->DataMaxLen;
    uint8 EleNum = 0;

    Std_ReturnType Res = KeyM_CertElementGetFirst(
      CertId, CertEleId, &CertEleIte, CertEleData, &CertEleDataLen);

    if (E_OK == Res)
    {
      while (E_OK == Res)
      {
        EleNum = EleNum + 1U;
        *(pAuthEle->pDataLen) += CertEleDataLen;
        pAuthEle->pDataEleLen[EleNum - 1] = CertEleDataLen;

        CertEleData = &pAuthEle->pData[*(pAuthEle->pDataLen)];
        CertEleDataLen = pAuthEle->DataMaxLen - *(pAuthEle->pDataLen);

        Res = KeyM_CertElementGetNext(&CertEleIte, CertEleData, &CertEleDataLen);
      }

      RetVal = DCM_TRUE;
    }

    /* @Trace: SWS_Dcm_01518 */
    CHK_RET_VAL(WLMaxSize < *(pAuthEle->pDataLen), RetVal, FALSE);
  }

  DCM_UNUSED(0);
  return RetVal;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_ProcessVerifyCertificateUnidirectional          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Process Verify Certificate Unidirectional           **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : OpStatus                                            **
**                                                                            **
** InOut Parameters     : pMsgContext                                         **
**                                                                            **
** Output Parameters    : pErrorCode                                          **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "High risk of code changes: Changes have wide impact" */
/* polyspace +4 MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
static FUNC(Std_ReturnType, DCM_CODE) Dcm_ProcessVerifyCertificateUnidirectional(
  Dcm_OpStatusType OpStatus
  , Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pErrorCode)
{
  Std_ReturnType RetVal = E_NOT_OK;

  P2VAR(Dcm_PduIdTable, AUTOMATIC, DCM_APPL_DATA) pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  uint16 ConnectionId = pPduIdTable->RxConnectionId;

  /* polyspace +1 DEFECT:DEAD_CODE MISRA-C3:2.1 MISRA-C3:14.3 CWE:561 CWE:570 CWE:571 [Justified:Low] "Depend on Configuration */
  if (DCM_TRUE == Dcm_IsAuthenticationConnectionES(ConnectionId))
  {
    #if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
    boolean ResultVal = DCM_FALSE;
    uint8 AuthConIdx;

    AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);

    ResultVal = Dcm_ChkLengthOfUnidirectional(
      (Dcm_MsgContextConstPtrType)pMsgContext, pErrorCode);

    if (DCM_TRUE == ResultVal)
    {
      ResultVal = Dcm_ChkCommunicationConfiguration(
        (Dcm_MsgContextConstPtrType)pMsgContext, pErrorCode);
    }

    if (DCM_TRUE == ResultVal)
    {
      P2CONST(uint8, AUTOMATIC, DCM_APPL_DATA) LpCertificateData;
      P2VAR(uint8, AUTOMATIC, DCM_APPL_DATA) pResData;

      LpCertificateData = &pMsgContext->reqData[4];
      pResData = &pMsgContext->resData[4]; 

      if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_ES_NUM)
      {
        #if (DCM_SECURITY_CRL_ENABLE == STD_ON)
        Dcm_GaaCRLLength = pMsgContext->reqDataLen - PLAINDATA - DCM_CERTIFICATE_SIGNATURE - 1U - 5U;
        #endif

        RetVal = Dcm_GaaAuthenticationConnectionESConfig[AuthConIdx].pUniDirectionalFun
          (LpCertificateData, OpStatus, pResData, pErrorCode);

        if (DCM_E_PENDING != RetVal)
        {
          if (E_OK == RetVal)
          {
            /* Update AuthenticationES processing state */
            Dcm_GaaAuthenConnectionESInfo[AuthConIdx].ESProcessingState = DCM_UNIDIRECTIONAL_SUCCESSFULLY;
            
            /* prepare response data */
            Dcm_VerifyCertificateUnidirectionalSuccessfully(pMsgContext);

          }
          else if (E_NOT_OK == RetVal)
          {
            /* Reset AuthenticationES processing state */
            Dcm_GaaAuthenConnectionESInfo[AuthConIdx].ESProcessingState = DCM_AUTHENTICATION_IDLE;
            
            Dcm_InternalSetNegResponse(pMsgContext, *pErrorCode);
          }
          else
          {
            /* Reset AuthenticationES processing state */
            Dcm_GaaAuthenConnectionESInfo[AuthConIdx].ESProcessingState = DCM_AUTHENTICATION_IDLE;

            *pErrorCode = DCM_GENERAL_REJECT;
            Dcm_InternalSetNegResponse(pMsgContext, *pErrorCode);
          }

          Dcm_InternalProcessingDone(pMsgContext, DCM_SYNC_DONE);
        }
        else
        {
          /* Update AuthenticationES processing state */
          Dcm_GaaAuthenConnectionESInfo[AuthConIdx].ESProcessingState = DCM_UNIDIRECTIONAL_PENDING;

          Dcm_StartTimerExt(
            DCM_AUTHENTICATION_WAITING_ASYNCFUNC_TIMER
            , DCM_AUTHENTICATION_WAITING_ASYNCFUNC_TIME
            , &Dcm_AuthenticationReProcessing
            , &Dcm_CanncelAuthenticationESProcessingByTimeOut);

          /* Authentication service has own pending processing, no need using common pending logic*/
          RetVal = E_OK;
        }
      }
    }
    else
    {
      /* Reset AuthenticationES processing state */
      if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_ES_NUM)
      {
        Dcm_GaaAuthenConnectionESInfo[AuthConIdx].ESProcessingState = DCM_AUTHENTICATION_IDLE;
      }

      /* *pErrorCode is already set in Dcm_ChkLengthOfUnidirectional() or Dcm_ChkCommunicationConfiguration() */
      Dcm_InternalSetNegResponse(pMsgContext, *pErrorCode);
      Dcm_InternalProcessingDone(pMsgContext, DCM_SYNC_DONE);
    }
    #else
    DCM_UNUSED(0);
    #endif
  }
  else
  {
    #if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
    Dcm_AuthenticationProcessingStateType UniDirectionalState;
    UniDirectionalState = Dcm_GetAuthProcessingState();

    if ((UniDirectionalState == VERIFY_CERTIFICATE_INITIAL)
      || (UniDirectionalState == PROOFOFOWNERSHIP_INITIAL))
    {
      uint8 AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);
      
      if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_NUM)
      {
        Dcm_AuthenticationConnectionInfoPtrType pAuthConInfo;

        pAuthConInfo = &Dcm_GaaAuthenConnectionInfo[AuthConIdx];
      
        /* Reset authentication processing info */
        Dcm_ResetAuthProcessingInfo(pAuthConInfo);
      }

      /* Get initial value to use function call */
      UniDirectionalState = Dcm_GetAuthProcessingState();

      Dcm_StartTimerExt(
        DCM_AUTHENTICATION_WAITING_ASYNCFUNC_TIMER
        , DCM_AUTHENTICATION_WAITING_ASYNCFUNC_TIME
        , &Dcm_AuthenticationReProcessing
        , &Dcm_CancelAsyncFuntionCall);
    }

    RetVal = AuthDispatchTable[UniDirectionalState](
      pMsgContext, pErrorCode);

    if (E_OK != RetVal)
    {
      Dcm_SetAuthProcessingState(AUTHENTICATION_NEGATIVE_RESPONSE);
    }

    DCM_UNUSED(OpStatus);
    #else
    DCM_UNUSED(0);
    #endif
  }

  return RetVal;
}
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "High risk of code changes: Changes have wide impact" */
/*******************************************************************************
** Function Name        : Dcm_GetAuthProcessingState                          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Get Authentication Processing State                 **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Dcm_AuthenticationProcessingStateType               **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(Dcm_AuthenticationProcessingStateType, DCM_CODE) Dcm_GetAuthProcessingState(void)
{
  Dcm_AuthenticationProcessingStateType RetVal = AUTHENTICATION_PROCESSING_MAX_STATE;
  uint8 AuthenticationIdIndex;

  /* @Trace: Dcm_SUD_API_20179 */
  Dcm_PduIdTablePtrType pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  AuthenticationIdIndex = Dcm_GetAuthConnectionIndex(
    pPduIdTable->RxConnectionId);

  if (AuthenticationIdIndex < DCM_AUTHENTICATION_CONNECTION_NUM)
  {
    /* @Trace: Dcm_SUD_API_20178 */
    RetVal = Dcm_GaaAuthenConnectionInfo[AuthenticationIdIndex].AuthenticationProcessingState;
  }

  return RetVal;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_SetAuthProcessingState                          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Set Authentication Processing State                 **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : state                                               **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* polyspace-begin CODE-METRIC:CALLING [Justified:Low] "High risk of code changes: Changes have wide impact" */
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(void, DCM_CODE) Dcm_SetAuthProcessingState(
  Dcm_AuthenticationProcessingStateType state)
{
  uint8 AuthenticationIdIndex;
  Dcm_PduIdTablePtrType pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];

  AuthenticationIdIndex = Dcm_GetAuthConnectionIndex(
    pPduIdTable->RxConnectionId);

  /* @Trace: Dcm_SUD_API_20181 */
  if (AuthenticationIdIndex < DCM_AUTHENTICATION_CONNECTION_NUM)
  {
    /* @Trace: Dcm_SUD_API_20180 */
    Dcm_GaaAuthenConnectionInfo[AuthenticationIdIndex].AuthenticationProcessingState = state;
  }
}
#endif
/* polyspace-end CODE-METRIC:CALLING [Justified:Low] "High risk of code changes: Changes have wide impact" */

/*******************************************************************************
** Function Name        : Dcm_ChkCommunicationConfiguration                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Check Communication Configuration                   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pMsgContext                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pNrcCode                                            **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SWS_Dcm_01459 */
static FUNC(boolean, DCM_CODE) Dcm_ChkCommunicationConfiguration(
  Dcm_MsgContextConstPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode)
{
  boolean RetVal = DCM_TRUE;
  uint8 COCO = pMsgContext->reqData[1U];

  /* @Trace: Dcm_SUD_API_20183 */
  if (SUPPORT_COMUNICATION_CONFIGURATION != COCO)
  {
    /* @Trace: Dcm_SUD_API_20182 */
    RetVal = DCM_FALSE;
    *pNrcCode = DCM_E_REQUESTOUTOFRANGE;
  }

  return RetVal;
}

/*******************************************************************************
** Function Name        : Dcm_ChkLengthOfUnidirectional                       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Check Length Of Unidirectional                      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pMsgContext                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pNrcCode                                            **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SWS_Dcm_01460 */
static FUNC(boolean, DCM_CODE) Dcm_ChkLengthOfUnidirectional(
  Dcm_MsgContextConstPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode)
{
  boolean RetVal = DCM_FALSE;
  Dcm_MsgLenType RequestLength = pMsgContext->reqDataLen;
  uint16 CertClientLength = DCM_ZERO;
  uint16 ChallengeClientLength = DCM_ZERO;

  P2VAR(Dcm_PduIdTable, AUTOMATIC, DCM_APPL_DATA) pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  uint16 ConnectionId = pPduIdTable->RxConnectionId;

  /*
    Check minimum length
    Minimum length of verityCertificateUnidirectional =
      + subFunction 1byte
      + COCO 1byte
      + lengthOfCertificateClient 2byte
      + certificateClient (M)
      + lengthOfChallengeClient 2byte
      + challengeClient (C)
  */
  if ((Dcm_MsgLenType)6U < RequestLength)
  {
    uint8 HighByteCertClient = pMsgContext->reqData[2U];
    uint8 LowByteCertClient = pMsgContext->reqData[3U];
    
    CertClientLength = Dcm_AuthenticationGet2ByteData(
      HighByteCertClient
      , LowByteCertClient);

    /*
      Check lengthOfCertificateClient
      CertificateClient is mandatory parameter,
      therefore lengthOfCertificateClient must not equal to 0x0000
    */
    /* @Trace: SWS_Dcm_01460 SWS_Dcm_01579 */
    if ((((Dcm_MsgLenType)6U + (Dcm_MsgLenType)CertClientLength) <= RequestLength) 
      && (AUTHENTICATION_DATA_MIN_LENGTH != CertClientLength))
    {
      uint8 HighByteChallengeClient = pMsgContext->reqData[4U + CertClientLength];
      uint8 LowByteChallengeClient = pMsgContext->reqData[5U + CertClientLength];
      
      ChallengeClientLength = Dcm_AuthenticationGet2ByteData(
        HighByteChallengeClient
        , LowByteChallengeClient);

      /* Check total length */
      if (((Dcm_MsgLenType)6U + (Dcm_MsgLenType)CertClientLength +
        (Dcm_MsgLenType)ChallengeClientLength) == RequestLength)
      {
        RetVal = DCM_TRUE;
      }
      else
      {
        RetVal = DCM_FALSE;
      } /* End of Check total length */
    }
    else
    {
      RetVal = DCM_FALSE;
    } /* End of Check lengthOfCertificateClient */
  }
  else
  {
    RetVal = DCM_FALSE;
  } /* End of Check minimum length */

  /* polyspace +1 DEFECT:DEAD_CODE MISRA-C3:2.1 MISRA-C3:14.3 CWE:561 CWE:570 CWE:571 [Justified:Low] "Depend on Configuration */
  if (DCM_TRUE == Dcm_IsAuthenticationConnectionES(ConnectionId))
  {
    #if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
    uint8 AuthConId = Dcm_GetAuthConnectionIndex(ConnectionId);

    if (AuthConId < DCM_AUTHENTICATION_CONNECTION_ES_NUM)
    {
      /* If CertClientLength is greater than the configured length */
      if ((uint32)CertClientLength >
        Dcm_GaaAuthenticationConnectionESConfig[AuthConId].ulCertificateClientSize)
      {
        RetVal = DCM_FALSE;
      }

      /* In ES95486-02, ChallengeClientLength must be 0x0000 */
      if (AUTHENTICATION_DATA_MIN_LENGTH != ChallengeClientLength)
      {
        RetVal = DCM_FALSE;
      }
    }
    #else
    DCM_UNUSED(0);
    #endif
  }

  CHK_RET_VAL(RetVal == DCM_FALSE, \
    *pNrcCode, DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT);

  return RetVal;
}

/*******************************************************************************
** Function Name        : Dcm_AuthenticationReProcessing                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Authentication Re Processing                        **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
static FUNC(void, DCM_CODE) Dcm_AuthenticationReProcessing(void)
{
  /* Process pending operation when Dcm is not processing pending response */
  if (DCM_FALSE == Dcm_IsNegRespReady())
  {
    P2VAR(Dcm_PduIdTable, AUTOMATIC, DCM_APPL_DATA) pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
    uint16 ConnectionId = pPduIdTable->RxConnectionId;

    /* polyspace +1 DEFECT:DEAD_CODE MISRA-C3:2.1 MISRA-C3:14.3 CWE:561 CWE:570 CWE:571 [Justified:Low] "Depend on Configuration */
    if (DCM_TRUE == Dcm_IsAuthenticationConnectionES(ConnectionId))
    {
      #if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
      Dcm_AuthenticationESPendingProcessing(DCM_PENDING, &Dcm_GstMsgContext);
      #else
      DCM_UNUSED(0);
      #endif
    }
    else
    {
      #if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
      (void)Dcm_DcmAuthentication(DCM_PENDING, &Dcm_GstMsgContext, &Dcm_GddNegRespError);
      #else
      DCM_UNUSED(0);
      #endif
    }
  }
}

/*******************************************************************************
** Function Name        : Dcm_StoreCertificate                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Store Certificate                                   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pMsgContext                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pNrcCode                                            **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SRS_Diag_04231 */
/* polyspace +3 MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(boolean, DCM_CODE) Dcm_StoreCertificate(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode)
{
  boolean RetVal = DCM_FALSE;
  KeyM_CertificateIdType CertificateId;
  KeyM_CertDataType CertificateDataInfo;
  Std_ReturnType KeyMReturnVal;
  uint8 AuthenticationIdIndex;

  Dcm_PduIdTablePtrType pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  AuthenticationIdIndex = Dcm_GetAuthConnectionIndex(
    pPduIdTable->RxConnectionId);

  /* @Trace: Dcm_SUD_API_20187 */
  if (AuthenticationIdIndex < DCM_AUTHENTICATION_CONNECTION_NUM)
  {
    /* @Trace: Dcm_SUD_API_20186 */
    CertificateId = Dcm_GaaAuthenticationConnectionConfig[AuthenticationIdIndex].CertId;

    uint16 CertDataLength;
    uint8 HighByteLength = pMsgContext->reqData[2U];
    uint8 LowByteLength = pMsgContext->reqData[3u];  
    CertDataLength = Dcm_AuthenticationGet2ByteData(HighByteLength, LowByteLength);

    CertificateDataInfo.certDataLength = (uint32) CertDataLength;
    CertificateDataInfo.certData = &pMsgContext->reqData[4U];

    /* @Trace: SWS_Dcm_01463 */
    KeyMReturnVal = KeyM_SetCertificate(CertificateId, &CertificateDataInfo);

    CHK_RET_VAL(E_OK == KeyMReturnVal, RetVal, DCM_TRUE);

    /* @Trace: SWS_Dcm_01464 */
    CHK_RET_VAL(KEYM_E_KEY_CERT_SIZE_MISMATCH == KeyMReturnVal, \
      *pNrcCode, DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT);

    CHK_RET_VAL(((E_OK != KeyMReturnVal) && (KEYM_E_KEY_CERT_SIZE_MISMATCH != KeyMReturnVal)), \
      *pNrcCode, DCM_E_GENERALREJECT);
  }

  return RetVal;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_UniDirectionalInitial                           **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Uni Directional Initial                             **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pMsgContext                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pNrcCode                                            **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(Std_ReturnType, DCM_CODE) Dcm_UniDirectionalInitial(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode)
{
  /* @Trace: Dcm_SUD_API_20189 */
  Std_ReturnType RetVal = E_NOT_OK;
  boolean ChkVal = DCM_FALSE;
  
  ChkVal = Dcm_ChkLengthOfUnidirectional(
    (Dcm_MsgContextConstPtrType)pMsgContext, pNrcCode);

  if (DCM_TRUE == ChkVal)
  {
    ChkVal = Dcm_ChkCommunicationConfiguration(
      (Dcm_MsgContextConstPtrType)pMsgContext, pNrcCode);

    if (DCM_TRUE == ChkVal)
    {
      ChkVal = Dcm_StoreCertificate(pMsgContext, pNrcCode);
    }
    else
    {
      ChkVal = DCM_FALSE;
    }
  }
  else
  {
    ChkVal = DCM_FALSE;
  }

  if (DCM_TRUE == ChkVal)
  {
    /* @Trace: Dcm_SUD_API_20188 */
    RetVal = E_OK;
    Dcm_SetAuthProcessingState(VERIFY_CERTIFICATE);
  }

  return RetVal;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_UniDirectionalResponse                          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Uni Directional Response                            **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pMsgContext                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pNrcCode                                            **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* polyspace +4 MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(Std_ReturnType, DCM_CODE) Dcm_UniDirectionalResponse(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode)
{
  /* @Trace: Dcm_SUD_API_20191 */
  Std_ReturnType RetVal = E_NOT_OK;

  if ( DCM_POS_RESP == *pNrcCode)
  {
    /* @Trace: Dcm_SUD_API_20190 */
    RetVal = E_OK;
    Dcm_SetAuthProcessingState(PROOFOFOWNERSHIP_INITIAL);
    Dcm_VerifyCertificateUnidirectionalSuccessfully(pMsgContext);

    Dcm_StopTimer(DCM_AUTHENTICATION_WAITING_ASYNCFUNC_TIMER);
    Dcm_InternalProcessingDone(pMsgContext, DCM_SYNC_DONE);
  }

  return RetVal;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_VerifyCertificate                               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Verify Certificate                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pMsgContext                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pNrcCode                                            **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SRS_Diag_04235 */
/* polyspace +4 MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(Std_ReturnType, DCM_CODE) Dcm_VerifyCertificate(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode)
{
  Std_ReturnType RetVal = E_NOT_OK;
  KeyM_CertificateIdType CertificateId;
  uint8 AuthenticationIdIndex;

  Dcm_PduIdTablePtrType pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  AuthenticationIdIndex = Dcm_GetAuthConnectionIndex(
    pPduIdTable->RxConnectionId);

  if (AuthenticationIdIndex < DCM_AUTHENTICATION_CONNECTION_NUM)
  {
    CertificateId = Dcm_GaaAuthenticationConnectionConfig[AuthenticationIdIndex].CertId;

    /* @Trace: SWS_Dcm_01468 */
    RetVal = KeyM_VerifyCertificate(CertificateId);

    if (E_OK == RetVal)
    {
      /* @Trace: Dcm_SUD_API_20194 */
      Dcm_SetAuthProcessingState(VERIFY_CERTIFICATE_WAITING_CALLBACK);
    }
    else
    {
      /* @Trace: Dcm_SUD_API_20195 */
      /* @Trace: SWS_Dcm_01465 */
      CHK_RET_VAL(KEYM_E_BUSY == RetVal, *pNrcCode, \
        DCM_E_BUSYREPEATREQUEST);

      /* @Trace: SWS_Dcm_01466 */
      CHK_RET_VAL(KEYM_E_BUSY != RetVal, *pNrcCode, \
        DCM_E_GENERALREJECT);
    }
  }

  DCM_UNUSED(pMsgContext);
  return RetVal;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_CancelAsyncFuntionCall                          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Canncel Async Funtion Call                          **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SWS_Dcm_01467 */
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(void, DCM_CODE) Dcm_CancelAsyncFuntionCall(void)
{
  /* @Trace: Dcm_SUD_API_20197 */
  Dcm_PduIdTablePtrType pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  uint16 ConnectionId = pPduIdTable->RxConnectionId;
  uint8 AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);

  Dcm_StopTimer(DCM_AUTHENTICATION_WAITING_ASYNCFUNC_TIMER);

  if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_NUM)
  {
    /* @Trace: Dcm_SUD_API_20196 */
    uint32 JobId;
    Dcm_AuthenticationConnectionInfoPtrType pAuthConInfo;

    JobId = Dcm_AuthenticationGetAsyncJobId(&Dcm_GaaAuthenConnectionInfo[AuthConIdx]);

    if (DEFAULT_ASYNC_JOBID != JobId)
    {
      (void)Csm_CancelJob(JobId, CRYPTO_OPERATIONMODE_SINGLECALL);
    }
    
    pAuthConInfo = &Dcm_GaaAuthenConnectionInfo[AuthConIdx];

    Dcm_ResetAuthProcessingInfo(pAuthConInfo);
  }

  #if (DCM_AUTHENTICATION_PERSIST_STATE_MODE_RULE == STD_ON)
  if (DCM_TRUE == Dcm_IsTimerRunning(DCM_PERSIST_AUTHENTICATION_STATE_TIMER))
  {
    Dcm_CancelPersistAuthenticationState();

    Dcm_StopTimer(DCM_PERSIST_AUTHENTICATION_STATE_TIMER);
  }
  #endif

  Dcm_GddNegRespError = DCM_E_GENERALREJECT;
  Dcm_InternalSetNegResponse(&Dcm_GstMsgContext, Dcm_GddNegRespError);
  Dcm_InternalProcessingDone(&Dcm_GstMsgContext, DCM_SYNC_DONE);
}
#endif

/*******************************************************************************
** Function Name        : Dcm_CreatingServerChallenge                         **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Creating Server Challenge                           **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pMsgContext                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pNrcCode                                            **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SWS_Dcm_01493 */
/* polyspace +4 MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(Std_ReturnType, DCM_CODE) Dcm_CreatingServerChallenge(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode)
{
  Std_ReturnType RetVal = E_NOT_OK;
  Dcm_PduIdTablePtrType pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  uint8 AuthConIdx = Dcm_GetAuthConnectionIndex(
    pPduIdTable->RxConnectionId);

  if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_NUM)
  {
    uint32 randomGenerateJobId;

    randomGenerateJobId =
      Dcm_GaaAuthenticationConnectionConfig[AuthConIdx].RandomJobId;

    Dcm_AuthenticationSetAsyncJobId(
      randomGenerateJobId, &Dcm_GaaAuthenConnectionInfo[AuthConIdx]);

    if (DCM_ZERO < Dcm_GaaAuthenConnectionInfo[AuthConIdx].BufferFreeLength)
    {
      /* Update offset of pChallengeServerData */
      uint32 BufferOffset = AUTHENTICATION_MAX_DATALENGTH - Dcm_GaaAuthenConnectionInfo[AuthConIdx].BufferFreeLength;
      Dcm_GaaAuthenConnectionInfo[AuthConIdx].pChallengeServerData =
        &Dcm_GaaAuthenConnectionInfo[AuthConIdx].Buffer[BufferOffset];
      
      /* Set ChallengeServerDataLength to the remaining length of the buffer.
       * ChallengeServerDataLength will be updated by Csm_RandomGenerate(). */
      Dcm_GaaAuthenConnectionInfo[AuthConIdx].ChallengeServerDataLength =
        Dcm_GaaAuthenConnectionInfo[AuthConIdx].BufferFreeLength;

      /* BufferFreeLength will be updated in Dcm_CsmAsyncJobFinished */

      /* The API Csm_RandomGenerate requires an initialized random generator.
      The initialization of the random generator is a task of the system (integrator). */
      RetVal = Csm_RandomGenerate(
        randomGenerateJobId
        , Dcm_GaaAuthenConnectionInfo[AuthConIdx].pChallengeServerData
        , &Dcm_GaaAuthenConnectionInfo[AuthConIdx].ChallengeServerDataLength);

      if (E_OK == RetVal)
      {
        Dcm_SetAuthProcessingState(CREATE_CHALLENGE_SERVER_WAITING_CALLBACK);
      }
      else if (CRYPTO_E_BUSY == RetVal)
      {
        /* @Trace: SWS_Dcm_01465 */
        *pNrcCode = DCM_E_BUSYREPEATREQUEST;
      }
      else if (CRYPTO_E_ENTROPY_EXHAUSTION == RetVal)
      {
        /* @Trace: SWS_Dcm_01621 */
        *pNrcCode = DCM_E_CHALLENGECALCULATIONFAILED;
      }
      else
      {
        /* @Trace: SWS_Dcm_01466 */
        *pNrcCode = DCM_E_GENERALREJECT;
      }
    }
    else
    {
      *pNrcCode = DCM_E_CONDITIONSNOTCORRECT;
    }
  }

  DCM_UNUSED(pMsgContext);
  return RetVal;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_VerifyCertificateUnidirectionalSuccessfully     **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Verify Certificate Unidirectional Successfully      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : pMsgContext                                         **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SWS_Dcm_01503 */
static FUNC(void, DCM_CODE) Dcm_VerifyCertificateUnidirectionalSuccessfully(
  Dcm_MsgContextPtrType pMsgContext)
{
  /* @Trace: Dcm_SUD_API_20203 */
  Dcm_PduIdTablePtrType pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  uint16 ConnectionId = pPduIdTable->RxConnectionId;
  uint32 DataLength;
  uint8 AuthenticationIdIndex = Dcm_GetAuthConnectionIndex(ConnectionId);
  
  /* polyspace +1 DEFECT:DEAD_CODE MISRA-C3:2.1 MISRA-C3:14.3 CWE:561 CWE:570 CWE:571 [Justified:Low] "Depend on Configuration */
  if (DCM_TRUE == Dcm_IsAuthenticationConnectionES(ConnectionId))
  {
    #if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
    if (AuthenticationIdIndex < DCM_AUTHENTICATION_CONNECTION_ES_NUM)
    {
      DataLength = Dcm_GaaAuthenticationConnectionESConfig[AuthenticationIdIndex].ulChallengeServerSize;

      pMsgContext->resDataLen = DataLength + 6U;

      pMsgContext->resData[0U] = pMsgContext->reqData[0];
      pMsgContext->resData[1U] = CERTIFICATE_VERIFIED_OWNERSHIP_VERIFICATION_NECESSERY;

      pMsgContext->resData[2U] = Dcm_GetSecondByteFrom4ByteData(DataLength);
      pMsgContext->resData[3U] = Dcm_GetFirstByteFrom4ByteData(DataLength);
      
      /* @pMsgContext->resData[4 ~ (4+DataLength)] 
        = Dcm_GaaAuthenticationConnectionESConfig[AuthenticationIdIndex].pUniDirectionalFun */

      pMsgContext->resData[DataLength + 4U] = 0U;
      pMsgContext->resData[DataLength + 5U] = 0U;
    }
    #else
    DCM_UNUSED(0);
    #endif
  }
  else
  {
    #if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
    if (AuthenticationIdIndex < DCM_AUTHENTICATION_CONNECTION_NUM)
    {
      /* @Trace: Dcm_SUD_API_20202 */
      DataLength = Dcm_GaaAuthenConnectionInfo[AuthenticationIdIndex].ChallengeServerDataLength;

      pMsgContext->resDataLen = DataLength + 6U;

      pMsgContext->resData[0U] = pMsgContext->reqData[0];
      pMsgContext->resData[1U] = CERTIFICATE_VERIFIED_OWNERSHIP_VERIFICATION_NECESSERY;

      pMsgContext->resData[2U] = Dcm_GetSecondByteFrom4ByteData(DataLength);
      pMsgContext->resData[3U] = Dcm_GetFirstByteFrom4ByteData(DataLength);

      /* Set challengeServer */
      Dcm_MemCopy(&pMsgContext->resData[4U]
        , Dcm_GaaAuthenConnectionInfo[AuthenticationIdIndex].pChallengeServerData
        , DataLength);

      pMsgContext->resData[DataLength + 4U] = 0U;
      pMsgContext->resData[DataLength + 5U] = 0U;
    }
    #else
    DCM_UNUSED(0);
    #endif
  }
}

/*******************************************************************************
** Function Name        : Dcm_ProcessProofofOwnershipClient                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Process Proof of Ownership Client                   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : OpStatus                                            **
**                                                                            **
** InOut Parameters     : pMsgContext                                         **
**                                                                            **
** Output Parameters    : pErrorCode                                          **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* polyspace +4 MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
static FUNC(Std_ReturnType, DCM_CODE) Dcm_ProcessProofofOwnershipClient(
  Dcm_OpStatusType OpStatus
  , Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pErrorCode)
{
  /* @Trace: Dcm_SUD_API_20205 */
  Std_ReturnType RetVal = E_NOT_OK;

  Dcm_PduIdTablePtrType pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  uint16 ConnectionId = pPduIdTable->RxConnectionId;
  uint8 AuthConIdx;

  AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);

  /* polyspace +1 DEFECT:DEAD_CODE MISRA-C3:2.1 MISRA-C3:14.3 CWE:561 CWE:570 CWE:571 [Justified:Low] "Depend on Configuration */
  if (DCM_TRUE == Dcm_IsAuthenticationConnectionES(ConnectionId))
  {
    #if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
    if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_ES_NUM)
    {
      RetVal = Dcm_ChkProofofOwnerShipClientLength(pMsgContext, pErrorCode);

      if (E_OK == RetVal)
      {
        if (Dcm_GaaAuthenConnectionESInfo[AuthConIdx].ESProcessingState == DCM_UNIDIRECTIONAL_SUCCESSFULLY)
        {
          P2CONST(uint8, AUTOMATIC, DCM_APPL_CONST) LpProofOfOwnerShipClientData;
          
          LpProofOfOwnerShipClientData = &pMsgContext->reqData[3];
          
          RetVal = Dcm_GaaAuthenticationConnectionESConfig[AuthConIdx].pProofOfOwnerShipClientFun(
            LpProofOfOwnerShipClientData, OpStatus, pErrorCode);

          if (DCM_E_PENDING != RetVal)
          {
            /* Reset AuthenticationES processing state */
            Dcm_GaaAuthenConnectionESInfo[AuthConIdx].ESProcessingState = DCM_AUTHENTICATION_IDLE;

            if (E_OK == RetVal)
            {
              (void) Dcm_TransitIntoAuthenticatedState(ConnectionId);

              /* prepare response data */
              pMsgContext->resDataLen = 4U;
              pMsgContext->resData[0U] = pMsgContext->reqData[0];
              pMsgContext->resData[1U] = OWNERSHIPVERIFIED_AUTHENTICATIONCOMPLETE;
              /* @Trace: SWS_Dcm_01513 */
              pMsgContext->resData[2U] = 0U;
              pMsgContext->resData[3U] = 0U;
            }
            else if (E_NOT_OK == RetVal)
            {
              Dcm_InternalSetNegResponse(pMsgContext, *pErrorCode);
            }
            else
            {
              *pErrorCode = DCM_E_OWNERSHIPVERIFICATIONFAILED;
              Dcm_InternalSetNegResponse(pMsgContext, *pErrorCode);

              RetVal = E_NOT_OK;
            }

            Dcm_InternalProcessingDone(pMsgContext, DCM_SYNC_DONE);
          }
          else
          {
            /* Update AuthenticationES processing state */
            Dcm_GaaAuthenConnectionESInfo[AuthConIdx].ESProcessingState = DCM_PROOFOFOWNERSHIP_PENDING;

            Dcm_StartTimerExt(
              DCM_AUTHENTICATION_WAITING_ASYNCFUNC_TIMER
              , DCM_AUTHENTICATION_WAITING_ASYNCFUNC_TIME
              , &Dcm_AuthenticationReProcessing
              , &Dcm_CanncelAuthenticationESProcessingByTimeOut);
            
            /* Authentication service has own pending processing, no need using common pending logic*/
            RetVal = E_OK;

          }
        }
        else
        {
          /* Reset AuthenticationES processing state */
          Dcm_GaaAuthenConnectionESInfo[AuthConIdx].ESProcessingState = DCM_AUTHENTICATION_IDLE;

          *pErrorCode = DCM_E_REQUESTSEQUENCEERROR;
          Dcm_InternalSetNegResponse(pMsgContext, *pErrorCode);
          Dcm_InternalProcessingDone(pMsgContext, DCM_SYNC_DONE);
        }
      }
      else
      {
        /* Reset AuthenticationES processing state */
        Dcm_GaaAuthenConnectionESInfo[AuthConIdx].ESProcessingState = DCM_AUTHENTICATION_IDLE;

        /* *pErrorCode is already set in Dcm_ChkProofofOwnerShipClientLength() */
        Dcm_InternalSetNegResponse(pMsgContext, *pErrorCode);
        Dcm_InternalProcessingDone(pMsgContext, DCM_SYNC_DONE);
      }
    }
    #else
    DCM_UNUSED(0);
    #endif
  }
  else
  {
    #if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
    if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_NUM)
    {
      Dcm_AuthenticationProcessingStateType AuthProcessingState;
      AuthProcessingState = Dcm_GetAuthProcessingState();

      if (DCM_INITIAL == OpStatus)
      {
        Std_ReturnType ChkVal = E_NOT_OK;
        
        /* length check */
        ChkVal = Dcm_ChkProofofOwnerShipClientLength(
          (Dcm_MsgContextConstPtrType)pMsgContext, pErrorCode);

        /* sequence check */
        if (E_OK == ChkVal)
        {
          /* @Trace: SWS_Dcm_01509 */
          if (PROOFOFOWNERSHIP_INITIAL != AuthProcessingState)
          {
            *pErrorCode = DCM_E_REQUESTSEQUENCEERROR;

            ChkVal = E_NOT_OK;
          }
        }

        if (E_OK == ChkVal)
        {
          Dcm_StartTimerExt(
            DCM_AUTHENTICATION_WAITING_ASYNCFUNC_TIMER
            , DCM_AUTHENTICATION_WAITING_ASYNCFUNC_TIME
            , &Dcm_AuthenticationReProcessing
            , &Dcm_CancelAsyncFuntionCall);
        }
        else
        {
          AuthProcessingState = AUTHENTICATION_NEGATIVE_RESPONSE;
        }
      }

      RetVal = AuthDispatchTable[AuthProcessingState](
        pMsgContext, pErrorCode);
    }

    if (E_OK != RetVal)
    {
      /* @Trace: Dcm_SUD_API_20210 */
      Dcm_SetAuthProcessingState(AUTHENTICATION_NEGATIVE_RESPONSE);
    }
    #else
    DCM_UNUSED(0);
    #endif
  }

  return RetVal;
}

/*******************************************************************************
** Function Name        : Dcm_ChkProofofOwnerShipClientLength                 **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Check Proof of OwnerShip Client Length              **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pMsgContext                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pNrcCode                                            **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SWS_Dcm_01510 */
/* polyspace +3 MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
static FUNC(Std_ReturnType, DCM_CODE) Dcm_ChkProofofOwnerShipClientLength(
  Dcm_MsgContextConstPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode)
{
  Std_ReturnType RetVal = E_NOT_OK;
  Dcm_MsgLenType RequestLength = pMsgContext->reqDataLen;
  uint16 LengthOfProofOfOwnershipClient = DCM_ZERO;
  uint16 LengthOfEphemeralPublicKeyClient = DCM_ZERO;

  P2VAR(Dcm_PduIdTable, AUTOMATIC, DCM_APPL_DATA) pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  uint16 ConnectionId = pPduIdTable->RxConnectionId;

  /*
    Check mininum length
    Minimum length of proofOfOwnership =
      + subFunction 1byte
      + lengthOfProofOfOwnershipClient 2byte
      + proofOfOwnershipClient (M)
      + lengthOfEphemeralPublicKeyClient 2byte
      + ephemeralPublicKeyClient (C)
  */
  if ((Dcm_MsgLenType)5U < RequestLength)
  {
    uint8 HighByteProofofOwnerShipClient = pMsgContext->reqData[1U];
    uint8 LowbyteProofofOwnerShipClient = pMsgContext->reqData[2U];
    
    LengthOfProofOfOwnershipClient = Dcm_AuthenticationGet2ByteData(
      HighByteProofofOwnerShipClient
      , LowbyteProofofOwnerShipClient);

    /* 
      Check lengthOfProofofOwnershipClient
      proofOfOwnershipClient is mandatory parameter,
      therefore lengthOfProofofOwnershipClient must not equal to 0x0000  
    */
    if ((((Dcm_MsgLenType)5U + (Dcm_MsgLenType)LengthOfProofOfOwnershipClient)
      <= RequestLength)
        && (AUTHENTICATION_DATA_MIN_LENGTH != LengthOfProofOfOwnershipClient))
    {
      uint8 HighByteEphemeralPublicKeyClient =
        pMsgContext->reqData[3U + LengthOfProofOfOwnershipClient];
      uint8 LowbyteEphemeralPublicKeyClient =
        pMsgContext->reqData[4U + LengthOfProofOfOwnershipClient];
      
      /* Get lengthOfEphemeralPublicKeyClient */
      LengthOfEphemeralPublicKeyClient = Dcm_AuthenticationGet2ByteData(
        HighByteEphemeralPublicKeyClient
        , LowbyteEphemeralPublicKeyClient);

      /* Check total length */
      if (((Dcm_MsgLenType)5U + (Dcm_MsgLenType)LengthOfProofOfOwnershipClient
        + (Dcm_MsgLenType)LengthOfEphemeralPublicKeyClient) == RequestLength)
      {
        RetVal = E_OK;
      }
      else
      {
        RetVal = E_NOT_OK;
      } /* End of check total length */
    }
    else
    {
      RetVal = E_NOT_OK;
    } /* End of check lengthOfProofofOwnershipClient */
  }
  else
  {
    RetVal = E_NOT_OK;
  } /* End of check mininum length */

  /* polyspace +1 DEFECT:DEAD_CODE MISRA-C3:2.1 MISRA-C3:14.3 CWE:561 CWE:570 CWE:571 [Justified:Low] "Depend on Configuration */
  if (DCM_TRUE == Dcm_IsAuthenticationConnectionES(ConnectionId))
  {
    #if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
    uint8 AuthConId = Dcm_GetAuthConnectionIndex(ConnectionId);

    if (AuthConId < DCM_AUTHENTICATION_CONNECTION_ES_NUM)
    {
      if (LengthOfProofOfOwnershipClient !=
        Dcm_GaaAuthenticationConnectionESConfig[AuthConId].ulProofOfOwnerShipClientSize)
      {
        RetVal = E_NOT_OK;
      }

      /* In ES95486-02, LengthOfEphemeralPublicKeyClient must be 0x0000 */
      if (AUTHENTICATION_DATA_MIN_LENGTH != LengthOfEphemeralPublicKeyClient)
      {
        RetVal = E_NOT_OK;
      }
    }
    #else
    DCM_UNUSED(0);
    #endif /* (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO) */
  }


  if (E_NOT_OK == RetVal)
  {
    /* @Trace: Dcm_SUD_API_20212 */
    *pNrcCode = DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT;
  }

  return RetVal;
}

/*******************************************************************************
** Function Name        : Dcm_VerifyProofofOwnerShipClient                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Verify Proof of OwnerShip Client                    **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pMsgContext                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pNrcCode                                            **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SWS_Dcm_01511 */
/* polyspace +4 MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(boolean, DCM_CODE) Dcm_VerifyProofofOwnerShipClient(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode)
{
  boolean RetVal = DCM_FALSE;
  uint8 AuthConnIdx;
  Dcm_PduIdTablePtrType pPduIdTable;

  pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  AuthConnIdx = Dcm_GetAuthConnectionIndex(pPduIdTable->RxConnectionId);

  if (AuthConnIdx < DCM_AUTHENTICATION_CONNECTION_NUM)
  {
    Std_ReturnType CsmRetVal;
    uint32 JobId = Dcm_GaaAuthenticationConnectionConfig[AuthConnIdx].ProofofOwnerShipClientJobId;
    
    uint8 HighByteLength = pMsgContext->reqData[1U];
    uint8 LowByteLength = pMsgContext->reqData[2U];
    uint16 LengthOfProofofOwnerShipClient = Dcm_AuthenticationGet2ByteData(
      HighByteLength
      , LowByteLength);

    uint32 ChallengeServerLength = Dcm_GaaAuthenConnectionInfo[AuthConnIdx].ChallengeServerDataLength;
    uint32 DataLength = DCM_ZERO;
    uint8 *pData = NULL_PTR;
  
    #if (DCM_AUTHENTICATION_INCLUDE_BOTH_CHALLENGES_IN_POWN_CALCULATION == STD_OFF)
    /* ProofOfOwnershipClient = Sign(ChallengeServer)*/
    DataLength = ChallengeServerLength;

    pData = Dcm_GaaAuthenConnectionInfo[AuthConnIdx].pChallengeServerData;

    #else
    /* ProofOfOwnershipClient = Sign(ChallengeClient, ChallengeServer) */
    uint8 *pTmpData = NULL_PTR;
    uint32 ChallengeClientLength = Dcm_GaaAuthenConnectionInfo[AuthConnIdx].ChallengeClientDataLength;

    DataLength = ChallengeClientLength + ChallengeServerLength;

    /* In this case, swap address of pChallengeClientData and pChallengeServerData
     * (Before) In Buffer : pChallengeServerData || pChallengeClientData  (swaped in Dcm_SigningChallengeClient())
     * ( After) In Buffer : pChallengeClientData || pChallengeServerData */
    pData = Dcm_GaaAuthenConnectionInfo[AuthConnIdx].pChallengeServerData;

    /* Use the rear of buffer as temp */
    uint32 TmpDataOffset = AUTHENTICATION_MAX_DATALENGTH - ChallengeServerLength;
    pTmpData = &Dcm_GaaAuthenConnectionInfo[AuthConnIdx].Buffer[TmpDataOffset];

    
    /* 1. pChallengeServerData -> pTmpData */
    Dcm_MemCopy(
      pTmpData,
      Dcm_GaaAuthenConnectionInfo[AuthConnIdx].pChallengeServerData,
      ChallengeServerLength);

    /* 2. pChallengeClientData -> pData[0] */
    Dcm_MemCopy(
      &pData[0u],
      Dcm_GaaAuthenConnectionInfo[AuthConnIdx].pChallengeClientData,
      ChallengeClientLength);

    /* 3. pTmpData -> pData[ChallengeServerLength] */
    Dcm_MemCopy(
      &pData[ChallengeClientLength],
      &pTmpData[0u],
      ChallengeServerLength);

    /* 4. Cleare pTmpdata */
    Dcm_MemClear(pTmpData, ChallengeServerLength);

    /* Update the pointer */
    Dcm_GaaAuthenConnectionInfo[AuthConnIdx].pChallengeClientData = &pData[0u];
    Dcm_GaaAuthenConnectionInfo[AuthConnIdx].pChallengeServerData = &pData[ChallengeClientLength];
    #endif

    CsmRetVal = Csm_SignatureVerify(
      JobId
      , CRYPTO_OPERATIONMODE_SINGLECALL
      , pData
      , DataLength
      , &pMsgContext->reqData[3U]
      , LengthOfProofofOwnerShipClient
      , &Dcm_GaaAuthenConnectionInfo[AuthConnIdx].CsmSignatureVerifyResult);

    if (E_OK == CsmRetVal)
    {
      RetVal = DCM_TRUE;

      Dcm_AuthenticationSetAsyncJobId(JobId, &Dcm_GaaAuthenConnectionInfo[AuthConnIdx]);
    }
    else
    {
      /* @Trace: SWS_Dcm_01465 */
      CHK_RET_VAL (CRYPTO_E_BUSY == CsmRetVal, *pNrcCode, DCM_E_BUSYREPEATREQUEST);

      /* @Trace: SWS_Dcm_01466*/
      CHK_RET_VAL(CRYPTO_E_BUSY != CsmRetVal, *pNrcCode, DCM_E_GENERALREJECT);
    }
  }

  return RetVal;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_ChkCsm_SignatureVerify                          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Check Csm_SignatureVerify                           **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pMsgContext                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pNrcCode                                            **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* polyspace +4 MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(Std_ReturnType, DCM_CODE) Dcm_ChkCsm_SignatureVerify(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode)
{
  /* @Trace: Dcm_SUD_API_20219 */
  Std_ReturnType RetVal = E_NOT_OK;
  uint8 AuthenticationIdIndex;
  Dcm_PduIdTablePtrType pPduIdTable;

  pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  AuthenticationIdIndex = Dcm_GetAuthConnectionIndex(
    pPduIdTable->RxConnectionId);

  if (AuthenticationIdIndex < DCM_AUTHENTICATION_CONNECTION_NUM)
  {
    /* @Trace: Dcm_SUD_API_20218 */
    Crypto_VerifyResultType CsmResult;
    CsmResult = Dcm_GaaAuthenConnectionInfo[AuthenticationIdIndex].CsmSignatureVerifyResult;

    /* @Trace: SWS_Dcm_01529 */
    if (CRYPTO_E_VER_OK == CsmResult)
    {
      /* @Trace: Dcm_SUD_API_20220 */
      RetVal = E_OK;
      Dcm_SetAuthProcessingState(SET_CURRENT_ROLE_WHITELIST_FROM_CERTIFICATE);
    }
    else
    {
      /* @Trace: Dcm_SUD_API_20221 */
      /* @Trace: SWS_Dcm_01512 */
      *pNrcCode = DCM_E_OWNERSHIPVERIFICATIONFAILED;
    }
  }

  DCM_UNUSED(pMsgContext);
  return RetVal;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_OwnerShipVerificationSuccess                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : OwnerShip Verification Success                      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pMsgContext                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pNrcCode                                            **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
/* polyspace +2 MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
static FUNC(Std_ReturnType, DCM_CODE) Dcm_OwnerShipVerificationSuccess(
    Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode)
{
  Std_ReturnType RetVal = E_NOT_OK;
  Dcm_PduIdTablePtrType pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  uint16 ConnectionId = pPduIdTable->RxConnectionId;

  /* Set Role & White List read from client certificate
   * as new Role & White List for the current authenticated state */
  RetVal = Dcm_SetCurrentRoleAndWL(ConnectionId);

  if (E_OK == RetVal)
  {
    #if (DCM_AUTHENTICATION_PERSIST_STATE_MODE_RULE == STD_ON)
    /* @Trace: SWS_Dcm_01530 */
    /* NOTE) Next authentication processing state is set in DCM_PERSIST_AUTHENTICATION_STATE_TIMER timer logic */
    Dcm_StartPersistAuthenticationState();
    #else
    Dcm_SetAuthProcessingState(PROOFOFOWNERSHIP_RESPONSE);
    #endif
  }
  else
  {
    RetVal = E_NOT_OK;
    /* @Trace: SWS_Dcm_01515, SWS_Dcm_01518 */
    *pNrcCode = DCM_E_CERTIFICATEVERIFICATIONFAILEDINVALIDCONTENT;
  }

  DCM_UNUSED(pMsgContext);

  return RetVal;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_SetCurrentRoleAndWL                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Set Role and White List for the current             **
**                        authenticated state                                 **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : ConnectionId                                        **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(Std_ReturnType, DCM_CODE) Dcm_SetCurrentRoleAndWL(
  uint16 ConnectionId)
{
  Std_ReturnType RetVal = E_NOT_OK;
  uint8 AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);

  if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_NUM)
  {
    boolean ChkVal = DCM_FALSE;
    Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg;

    pAuthConCfg = &Dcm_GaaAuthenticationConnectionConfig[AuthConIdx];
    
    /* Set current role */
    /* @Trace: SWS_Dcm_01514 */
    ChkVal = Dcm_ReadAuthenticationElementRole(pAuthConCfg);
    
    /* Set white list */
    /* @Trace: SWS_Dcm_01516 SWS_Dcm_01517 */
    CHK_RET_VAL(DCM_TRUE == ChkVal, ChkVal, \
      Dcm_ReadAuthenticationElementWLServices(pAuthConCfg));
    
    CHK_RET_VAL(DCM_TRUE == ChkVal, ChkVal, \
      Dcm_ReadAuthenticationElementWLDid(pAuthConCfg));
      
    CHK_RET_VAL(DCM_TRUE == ChkVal, ChkVal, \
      Dcm_ReadAuthenticationElementWLRid(pAuthConCfg));
  
      CHK_RET_VAL(DCM_TRUE == ChkVal, ChkVal, \
        Dcm_ReadAuthenticationElementWLMemorySelection(pAuthConCfg));

    if (DCM_TRUE == ChkVal)
    {
      RetVal = E_OK;
    }
  }
  
  return RetVal;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_ResetCurrentRoleAndWhiteList                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Reset Role and White List for the current           **
**                        authenticated state                                 **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : ConnectionId                                        **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
FUNC(void, DCM_CODE) Dcm_ResetCurrentRoleAndWhiteList(
  uint16 ConnectionId)
{
  uint8 AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);
  
  if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_NUM)
  {
    Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg;

    pAuthConCfg = &Dcm_GaaAuthenticationConnectionConfig[AuthConIdx];
    
    Dcm_ResetAuthenticationElement(pAuthConCfg->pRole);

    #if (DCM_DSP_AUTHENTICATION_WHITE_LIST_SERVICES_CONFIGURED == STD_ON)
    Dcm_ResetAuthenticationElement(pAuthConCfg->pWLServices);
    #endif

    #if (DCM_DSP_AUTHENTICATION_WHITE_LIST_DID_CONFIGURED == STD_ON)
    Dcm_ResetAuthenticationElement(pAuthConCfg->pWLDid);
    #endif

    #if (DCM_DSP_AUTHENTICATION_WHITE_LIST_MEMORY_SELECTION_CONFIGURED == STD_ON)
    Dcm_ResetAuthenticationElement(pAuthConCfg->pWLMemorySelection);
    #endif

    #if (DCM_DSP_AUTHENTICATION_WHITE_LIST_RID_CONFIGURED == STD_ON)
    Dcm_ResetAuthenticationElement(pAuthConCfg->pWLRid);
    #endif
  }
}
#endif

/*******************************************************************************
** Function Name        : Dcm_ProofOfOwnershipResponse                        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : ProofOfOwnership Response                           **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pMsgContext                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pNrcCode                                            **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
/* polyspace +3 MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
static FUNC(Std_ReturnType, DCM_CODE) Dcm_ProofOfOwnershipResponse(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pErrorCode)
{
  Std_ReturnType RetVal = E_OK;
  Dcm_PduIdTablePtrType pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  uint16 ConnectionId = pPduIdTable->RxConnectionId;

  #if (DCM_AUTHENTICATION_ONLY_PERFORM_SERVICE_PROCESSING != STD_ON)
  (void) Dcm_TransitIntoAuthenticatedState(ConnectionId);
  #else
  /* If only perform service processing, Transit back to the initial state */
  Dcm_ResetCurrentRoleAndWhiteList(ConnectionId);
  #endif

  /* Reset authentication processing state */
  Dcm_SetAuthProcessingState(VERIFY_CERTIFICATE_INITIAL);

  Dcm_StopTimer(DCM_AUTHENTICATION_WAITING_ASYNCFUNC_TIMER);

  pMsgContext->resDataLen = 4U;

  pMsgContext->resData[0U] = pMsgContext->reqData[0U];
  pMsgContext->resData[1U] = OWNERSHIPVERIFIED_AUTHENTICATIONCOMPLETE;
  /* @Trace: SWS_Dcm_01513 */
  pMsgContext->resData[2U] = 0U;
  pMsgContext->resData[3U] = 0U;
  
  Dcm_InternalProcessingDone(pMsgContext, DCM_SYNC_DONE);

  DCM_UNUSED(pErrorCode);

  return RetVal;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_UpdateLastValidClientCertificate                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Store the current valid ClientCertificate           **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static void Dcm_UpdateLastValidClientCertificate(
  Dcm_AuthenticationConnectionInfoPtrType pAuthConInfo)
{
  uint8 AuthConIdx = Dcm_GetCurrentAuthConnectionIdx();

  if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_NUM)
  {
    Std_ReturnType KeyMRetVal = E_OK;
    KeyM_CertificateIdType ClientCertId;
    KeyM_CertDataType ClientCertData;
    
    ClientCertId = Dcm_GaaAuthenticationConnectionConfig[AuthConIdx].CertId;

    ClientCertData.certData = &pAuthConInfo->LastValidClientCertData[0U];
    ClientCertData.certDataLength = AUTHENTICATION_MAX_DATALENGTH;
    
    /* Store the current valid ClientCertificate that is from KeyM */
    KeyMRetVal = KeyM_GetCertificate(ClientCertId, &ClientCertData);
    
    if (E_OK == KeyMRetVal)
    {
      pAuthConInfo->LastValidClientCertDataLength = ClientCertData.certDataLength;
    }
    else
    {
      Dcm_MemClear(
        (Dcm_Uint8PtrType) &pAuthConInfo->LastValidClientCertData[0U]
        , AUTHENTICATION_MAX_DATALENGTH);
        
      pAuthConInfo->LastValidClientCertDataLength = 0U;
    }
  }
}
#endif

/*******************************************************************************
** Function Name        : Dcm_AuthenticationNegativeResponse                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Authentation Negative Response                      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pMsgContext                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pNrcCode                                            **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* polyspace +4 MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(Std_ReturnType, DCM_CODE) Dcm_AuthenticationNegativeResponse(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode)
{
  uint8 AuthConIdx;
  Dcm_PduIdTablePtrType pPduIdTable;
  pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];

  Dcm_StopTimer(DCM_AUTHENTICATION_WAITING_ASYNCFUNC_TIMER);

  AuthConIdx = Dcm_GetAuthConnectionIndex(pPduIdTable->RxConnectionId);

  if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_NUM)
  {
    /* @Trace: Dcm_SUD_API_20226 */
    Dcm_AuthenticationConnectionInfoPtrType pAuthConInfo;

    pAuthConInfo = &Dcm_GaaAuthenConnectionInfo[AuthConIdx];

    Dcm_ResetAuthProcessingInfo(pAuthConInfo);
  }

  if (DCM_POS_RESP == *pNrcCode)
  {
    *pNrcCode = DCM_E_GENERALREJECT;
  }

  Dcm_InternalSetNegResponse(pMsgContext, *pNrcCode);
  Dcm_InternalProcessingDone(pMsgContext, DCM_SYNC_DONE);

  return E_OK;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_AuthenticationAsynWaitingCallBack               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Authentication Asyn Waiting CallBack                **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pMsgContext                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pNrcCode                                            **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* polyspace +4 MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(Std_ReturnType, DCM_CODE) Dcm_AuthenticationAsynWaitingCallBack(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode)
{
  /* @Trace: Dcm_SUD_API_20228 */
  DCM_UNUSED(pNrcCode);
  DCM_UNUSED(pMsgContext);
  return E_OK;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_ProcessVerifyCertificateBidirectional           **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Process Verify Certificate Bidirectional            **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : OpStatus                                            **
**                                                                            **
** InOut Parameters     : pMsgContext                                         **
**                                                                            **
** Output Parameters    : pErrorCode                                          **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* polyspace +5 MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(Std_ReturnType, DCM_CODE) Dcm_ProcessVerifyCertificateBidirectional(
  Dcm_OpStatusType OpStatus
  , Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pErrorCode)
{
  /* @Trace: Dcm_SUD_API_20230 */
  Std_ReturnType RetVal = E_NOT_OK;

  Dcm_AuthenticationProcessingStateType AuthProcessingState;

  AuthProcessingState = Dcm_GetAuthProcessingState();

  if ((AuthProcessingState == VERIFY_CERTIFICATE_INITIAL)
    || (AuthProcessingState == PROOFOFOWNERSHIP_INITIAL))
  {
    uint8 AuthConIdx = Dcm_GetCurrentAuthConnectionIdx();
    Dcm_AuthenticationConnectionInfoPtrType pAuthConInfo;

    if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_NUM)
    {
      pAuthConInfo = &Dcm_GaaAuthenConnectionInfo[AuthConIdx];
    
      /* Reset authentication processing state */
      Dcm_ResetAuthProcessingInfo(pAuthConInfo);
    }

    /* Get initial value to use function call */
    AuthProcessingState = Dcm_GetAuthProcessingState();
        
    Dcm_StartTimerExt(
      DCM_AUTHENTICATION_WAITING_ASYNCFUNC_TIMER
      , DCM_AUTHENTICATION_WAITING_ASYNCFUNC_TIME
      , &Dcm_AuthenticationReProcessing
      , &Dcm_CancelAsyncFuntionCall);
  }
  
  RetVal = AuthDispatchTable[AuthProcessingState](
    pMsgContext, pErrorCode);

  if (E_OK != RetVal)
  {
    /* @Trace: Dcm_SUD_API_20231 */
    Dcm_SetAuthProcessingState(AUTHENTICATION_NEGATIVE_RESPONSE);
  }

  DCM_UNUSED(OpStatus);
  return RetVal;
}
#endif
/*******************************************************************************
** Function Name        : Dcm_VerifyCertificateInitial                        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Verify Certificate Initial                          **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pMsgContext                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pErrorCode                                          **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(Std_ReturnType, DCM_CODE) Dcm_VerifyCertificateInitial(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pErrorCode)
{
  Std_ReturnType RetVal = E_NOT_OK;
  uint8 AuthenticationSubFunction;
  AuthenticationSubFunction = pMsgContext->reqData[0U];

  /* @Trace: Dcm_SUD_API_20233 Dcm_SUD_API_20234 */
  RetVal = (VERIFY_CERTIFICATE_BIDIRECTIONAL == AuthenticationSubFunction) ?
    Dcm_BiDirectionalInitial(pMsgContext, pErrorCode) :
    Dcm_UniDirectionalInitial(pMsgContext, pErrorCode);

  return RetVal;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_BiDirectionalInitial                            **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Bi Directional Initial                              **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pMsgContext                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pNrcCode                                            **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(Std_ReturnType, DCM_CODE) Dcm_BiDirectionalInitial(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode)
{
  Std_ReturnType RetVal = E_NOT_OK;
  boolean ResultVal = DCM_FALSE;

  ResultVal = Dcm_ChkLengthOfBidirectional(
    (Dcm_MsgContextConstPtrType)pMsgContext, pNrcCode);

  CHK_RET_VAL(DCM_TRUE == ResultVal, ResultVal, \
    Dcm_ChkCommunicationConfiguration( \
      (Dcm_MsgContextConstPtrType)pMsgContext, pNrcCode));

  CHK_RET_VAL(DCM_TRUE == ResultVal, ResultVal, \
    Dcm_StoreCertificate(pMsgContext, pNrcCode));

  CHK_RET_VAL(DCM_TRUE == ResultVal, ResultVal, \
    Dcm_StoreChallengeClient( \
      (Dcm_MsgContextConstPtrType)pMsgContext, pNrcCode));

  if (DCM_TRUE == ResultVal)
  {
    RetVal = E_OK;    
    Dcm_SetAuthProcessingState(VERIFY_CERTIFICATE);
  }
  return RetVal;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_ChkLengthOfBidirectional                        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Check Length Of Bidirectional                       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pMsgContext                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pNrcCode                                            **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SWS_Dcm_01461 */
/* polyspace +4 MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(boolean, DCM_CODE) Dcm_ChkLengthOfBidirectional(
  Dcm_MsgContextConstPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode)
{
  boolean RetVal = DCM_FALSE;
  Dcm_MsgLenType RequestLength = pMsgContext->reqDataLen;

  /*
    Check minimum length
    Minimum length of verityCertificateBidirectional =
      + subFunction 1byte
      + COCO 1byte
      + lengthOfCertificateClient 2byte
      + certificateClient (M)
      + lengthOfChallengeClient 2byte
      + challengeClient (M)
  */
  if ((Dcm_MsgLenType)7U < RequestLength)
  {
    uint8 HighByteCertClient = pMsgContext->reqData[2U];
    uint8 LowByteCertClient = pMsgContext->reqData[3U];
    uint16 CertClientLength = DCM_ZERO;

    CertClientLength = Dcm_AuthenticationGet2ByteData(
      HighByteCertClient, LowByteCertClient);

    /*
      Check lengthOfCertificateClient
      certificateClient is mandatory parameter,
      therefore lengthOfCertificateClient must not equal to 0x0000
    */
    if ((((Dcm_MsgLenType)6U + (Dcm_MsgLenType)CertClientLength) <= RequestLength) 
      && (AUTHENTICATION_DATA_MIN_LENGTH != CertClientLength))
    {
      uint8 HighByteChallengeClient = pMsgContext->reqData[4U + CertClientLength];
      uint8 LowByteChallengeClient = pMsgContext->reqData[5U + CertClientLength];
      uint16 ChallengeClientLength = DCM_ZERO;

      ChallengeClientLength = Dcm_AuthenticationGet2ByteData(
        HighByteChallengeClient, LowByteChallengeClient);
      
      /* 
        Check total length and lengthOfChallengeClient
        challengeClient is mandatory parameter,
        therefore lengthOfChallengeClient must not equal to 0x0000
      */
      if ((((Dcm_MsgLenType)6U + (Dcm_MsgLenType)CertClientLength +
        (Dcm_MsgLenType)ChallengeClientLength) == RequestLength)
        && (AUTHENTICATION_DATA_MIN_LENGTH != ChallengeClientLength))
      {
        RetVal = DCM_TRUE;
      }
      else
      {
        RetVal = DCM_FALSE;
      } /* End of Check total length and lengthOfChallengeClient */
    }
    else
    {
      RetVal = DCM_FALSE;
    } /* End of Check lengthOfCertificateClient */
  }
  else
  {
    RetVal = DCM_FALSE;
  } /* End of Check minimum length */

  CHK_RET_VAL(RetVal == DCM_FALSE, *pNrcCode, \
    DCM_E_INCORRECTMESSAGELENGTHORINVALIDFORMAT);

  return RetVal;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_StoreChallengeClient                            **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Store challengeClient in request of Bidirectional   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pMsgContext                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pNrcCode                                            **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(boolean, DCM_CODE) Dcm_StoreChallengeClient(
  Dcm_MsgContextConstPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode)
{
  boolean RetVal = DCM_FALSE;
  uint8 AuthConnIdx;
  Dcm_PduIdTablePtrType pPduIdTable;

  pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  AuthConnIdx = Dcm_GetAuthConnectionIndex(
    pPduIdTable->RxConnectionId);
  
  if (AuthConnIdx < DCM_AUTHENTICATION_CONNECTION_NUM)
  {
    uint8 HighByteCertClient = DCM_ZERO;
    uint8 LowByteCertClient = DCM_ZERO;
    uint16 CertClientLength = DCM_ZERO;
    uint8 HighByteChallengeClient = DCM_ZERO;
    uint8 LowByteChallengeClient = DCM_ZERO;
    uint16 ChallengeClientLength = DCM_ZERO;
    Dcm_Uint8ConstPtrType pChallengeClientData;

    HighByteCertClient = pMsgContext->reqData[2U];
    LowByteCertClient = pMsgContext->reqData[3U];
    CertClientLength = Dcm_AuthenticationGet2ByteData(
      HighByteCertClient
      , LowByteCertClient);

    HighByteChallengeClient = pMsgContext->reqData[4U + CertClientLength];
    LowByteChallengeClient = pMsgContext->reqData[5U + CertClientLength];
    ChallengeClientLength = Dcm_AuthenticationGet2ByteData(
      HighByteChallengeClient
      , LowByteChallengeClient);

    
    if (ChallengeClientLength <= Dcm_GaaAuthenConnectionInfo[AuthConnIdx].BufferFreeLength)
    {
      /* Store the length of challengeClient */
      Dcm_GaaAuthenConnectionInfo[AuthConnIdx].ChallengeClientDataLength = 
        ChallengeClientLength;

      /* Store the data of challengeClient */
      pChallengeClientData = &pMsgContext->reqData[6U + CertClientLength];

      Dcm_MemCopy(
        Dcm_GaaAuthenConnectionInfo[AuthConnIdx].pChallengeClientData,
        pChallengeClientData,
        ChallengeClientLength);

      /* Update the BufferFreeLength */
      Dcm_GaaAuthenConnectionInfo[AuthConnIdx].BufferFreeLength -= ChallengeClientLength;
      
      RetVal = DCM_TRUE;
    }
    else
    {
      *pNrcCode = DCM_E_CONDITIONSNOTCORRECT;
    }
  }

  return RetVal;
}
#endif
/*******************************************************************************
** Function Name        : Dcm_CreatingServerChallengeDone                     **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Creating Server Challenge Done                      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pMsgContext                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pNrcCode                                            **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* polyspace +4 MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(Std_ReturnType, DCM_CODE) Dcm_CreatingServerChallengeDone(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode)
{
  uint8 AuthenticationSubFunction;
  AuthenticationSubFunction = pMsgContext->reqData[0U];

  if (VERIFY_CERTIFICATE_BIDIRECTIONAL == AuthenticationSubFunction)
  {
    /* @Trace: Dcm_SUD_API_20238 */
    Dcm_SetAuthProcessingState(SIGN_CHALLENGE_CLIENT);
  }
  else
  {
    /* @Trace: Dcm_SUD_API_20239 */
    Dcm_SetAuthProcessingState(UNIDIRECTIONAL_RESPONSE);
  }

  DCM_UNUSED(pNrcCode);
  return E_OK;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_SigningChallengeClient                          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Signing Challenge Client                            **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pMsgContext                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pNrcCode                                            **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SWS_Dcm_01504 */
/* polyspace +4 MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(Std_ReturnType, DCM_CODE) Dcm_SigningChallengeClient(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode)
{
  Std_ReturnType RetVal = E_NOT_OK;
  uint8 AuthConnIdx;
  Dcm_PduIdTablePtrType pPduIdTable;

  pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  AuthConnIdx = Dcm_GetAuthConnectionIndex(
    pPduIdTable->RxConnectionId);

  if (AuthConnIdx < DCM_AUTHENTICATION_CONNECTION_NUM)
  {
    Std_ReturnType CsmRetVal;
    uint32 JobId = Dcm_GaaAuthenticationConnectionConfig[AuthConnIdx].ClientChallengeSignJobId;
    
    uint32 ChallengeClientLength = Dcm_GaaAuthenConnectionInfo[AuthConnIdx].ChallengeClientDataLength;
    uint32 DataLength = DCM_ZERO;
    uint8 *pData = NULL_PTR;

    #if (DCM_AUTHENTICATION_INCLUDE_BOTH_CHALLENGES_IN_POWN_CALCULATION == STD_OFF)
    /* ProofOfOwnershipServer = Sign(ChallengeClient) */
    DataLength = ChallengeClientLength;

    pData = Dcm_GaaAuthenConnectionInfo[AuthConnIdx].pChallengeClientData;
    #else
    /* ProofOfOwnershipServer = Sign(ChallengeServer, ChallengeClient) */
    uint32 ChallengeServerLength = Dcm_GaaAuthenConnectionInfo[AuthConnIdx].ChallengeServerDataLength;
    uint8 *pTmpData = NULL_PTR;

    DataLength = ChallengeServerLength + ChallengeClientLength;

    /* In this case, swap address of pChallengeClientData and pChallengeServerData
     * (Before) In Buffer : pChallengeClientData || pChallengeServerData
     * ( After) In Buffer : pChallengeServerData || pChallengeClientData */
    pData = Dcm_GaaAuthenConnectionInfo[AuthConnIdx].pChallengeClientData;
    
    /* Use the rear of buffer as temp buffer */
    uint32 TmpDataOffset = AUTHENTICATION_MAX_DATALENGTH - ChallengeClientLength;
    pTmpData = &Dcm_GaaAuthenConnectionInfo[AuthConnIdx].Buffer[TmpDataOffset];
    
    /* 1. pChallengeClientData -> pTmpData */
    Dcm_MemCopy(
      pTmpData,
      Dcm_GaaAuthenConnectionInfo[AuthConnIdx].pChallengeClientData,
      ChallengeClientLength);

    /* 2. pChallengeServerData -> pData[0] */
    Dcm_MemCopy(
      &pData[0u],
      Dcm_GaaAuthenConnectionInfo[AuthConnIdx].pChallengeServerData,
      ChallengeServerLength);

    /* 3. pTmpData -> pData[ChallengeServerLength] */
    Dcm_MemCopy(
      &pData[ChallengeServerLength],
      &pTmpData[0u],
      ChallengeClientLength);

    /* 4. Cleare pTmpdata */
    Dcm_MemClear(pTmpData, ChallengeClientLength);

    /* Update the pointer */
    Dcm_GaaAuthenConnectionInfo[AuthConnIdx].pChallengeServerData = &pData[0u];
    Dcm_GaaAuthenConnectionInfo[AuthConnIdx].pChallengeClientData = &pData[ChallengeServerLength];
    #endif

    if (DCM_ZERO < Dcm_GaaAuthenConnectionInfo[AuthConnIdx].BufferFreeLength)
    {
      /* Update offset of proofOfOwnershipServerData */
      uint32 ProofOfOwnershipServerOffset = AUTHENTICATION_MAX_DATALENGTH - Dcm_GaaAuthenConnectionInfo[AuthConnIdx].BufferFreeLength;
      Dcm_GaaAuthenConnectionInfo[AuthConnIdx].pProofOfOwnerShipServerData = 
        &Dcm_GaaAuthenConnectionInfo[AuthConnIdx].Buffer[ProofOfOwnershipServerOffset];

      /* Set LengthOfProofOfOwnershipServer to the remaining length of the buffer.
       * LengthOfProofOfOwnershipServer will be updated by Csm_SignatureGenerate(). */
      Dcm_GaaAuthenConnectionInfo[AuthConnIdx].LengthOfProofOfOwnershipServer =
        Dcm_GaaAuthenConnectionInfo[AuthConnIdx].BufferFreeLength;
      
      /* BufferFreeLength will be updated in Dcm_CsmAsyncJobFinished */
      
      CsmRetVal = Csm_SignatureGenerate(
        JobId
        , CRYPTO_OPERATIONMODE_SINGLECALL
        , pData
        , DataLength
        , Dcm_GaaAuthenConnectionInfo[AuthConnIdx].pProofOfOwnerShipServerData
        , &Dcm_GaaAuthenConnectionInfo[AuthConnIdx].LengthOfProofOfOwnershipServer);
        
      if (E_OK == CsmRetVal)
      {
        RetVal = E_OK;

        Dcm_AuthenticationSetAsyncJobId(JobId, &Dcm_GaaAuthenConnectionInfo[AuthConnIdx]);

        Dcm_SetAuthProcessingState(SIGN_CHALLENGE_CLIENT_WAITING_CALLBACK);
      }
      else
      {
        /* @Trace: SWS_Dcm_01465 */
        CHK_RET_VAL(CRYPTO_E_BUSY == CsmRetVal, *pNrcCode, DCM_E_BUSYREPEATREQUEST);
        
        /* @Trace: SWS_Dcm_01466*/
        CHK_RET_VAL(CRYPTO_E_BUSY != CsmRetVal, *pNrcCode, DCM_E_GENERALREJECT);
      }
    }
    else
    {
      *pNrcCode = DCM_E_CONDITIONSNOTCORRECT;
    }
  }

  DCM_UNUSED(pMsgContext);
  return RetVal;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_ProvidingServerCertificate                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Providing Server Certificate                        **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pMsgContext                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pNrcCode                                            **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SWS_Dcm_01506 */
/* polyspace +3 MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(Std_ReturnType, DCM_CODE) Dcm_ProvidingServerCertificate(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode)
{
  Std_ReturnType RetVal = E_NOT_OK;
  KeyM_CertificateIdType EcuCertId;
  KeyM_CertDataType CertificateServerInfo;

  uint8 AuthConIdx;
  Dcm_PduIdTablePtrType pPduIdTable;

  pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  AuthConIdx = Dcm_GetAuthConnectionIndex(pPduIdTable->RxConnectionId);

  /* @Trace: Dcm_SUD_API_20245 */
  if(AuthConIdx < DCM_AUTHENTICATION_CONNECTION_NUM)
  {
    /* @Trace: Dcm_SUD_API_20244 */
    EcuCertId = Dcm_GaaAuthenticationConnectionConfig[AuthConIdx].ECUCertificateId;

    /* certDataLength information indicates the maximum length of the buffer */
    CertificateServerInfo.certDataLength =
      Dcm_GaaAuthenConnectionInfo[AuthConIdx].BufferFreeLength;

    /* Update offset of CertificateServerData */
    uint32 CertificateServerOffset = AUTHENTICATION_MAX_DATALENGTH - Dcm_GaaAuthenConnectionInfo[AuthConIdx].BufferFreeLength;
    Dcm_GaaAuthenConnectionInfo[AuthConIdx].pCertificateServerData =
      &Dcm_GaaAuthenConnectionInfo[AuthConIdx].Buffer[CertificateServerOffset];

    CertificateServerInfo.certData =
      Dcm_GaaAuthenConnectionInfo[AuthConIdx].pCertificateServerData;

    RetVal = KeyM_GetCertificate(EcuCertId, &CertificateServerInfo);

    if (E_OK == RetVal)
    {
      /* @Trace: Dcm_SUD_API_20246 */
      Dcm_GaaAuthenConnectionInfo[AuthConIdx].LengthOfCertificateServer =
        CertificateServerInfo.certDataLength;

      /* Update BufferFreeLength */
      if (Dcm_GaaAuthenConnectionInfo[AuthConIdx].BufferFreeLength >=
        Dcm_GaaAuthenConnectionInfo[AuthConIdx].LengthOfCertificateServer)
      {
        Dcm_GaaAuthenConnectionInfo[AuthConIdx].BufferFreeLength -= 
          Dcm_GaaAuthenConnectionInfo[AuthConIdx].LengthOfCertificateServer;
          
        Dcm_SetAuthProcessingState(BIDIRECTIONAL_RESPONSE);

        RetVal = E_OK;
      }
      else
      {
        *pNrcCode = DCM_E_CONDITIONSNOTCORRECT;
      }
    }
    else
    {
      /* @Trace: SWS_Dcm_01507 */
      /* SWS_Dcm_01507 is fixed in CP R24-11 */
      /* Explicitly set NRC in the following case */
      CHK_RET_VAL(KEYM_E_KEY_CERT_SIZE_MISMATCH == RetVal, \
        *pNrcCode, DCM_E_GENERALREJECT);

      /* @Trace: SWS_Dcm_01466*/
      CHK_RET_VAL(KEYM_E_KEY_CERT_SIZE_MISMATCH != RetVal, \
        *pNrcCode, DCM_E_GENERALREJECT);
    }
  }

  DCM_UNUSED(pMsgContext);
  return RetVal;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_BiDirectionalResponse                           **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Bi Directional Response                             **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pMsgContext                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pNrcCode                                            **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* polyspace +4 MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(Std_ReturnType, DCM_CODE) Dcm_BiDirectionalResponse(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode)
{
  /* @Trace: Dcm_SUD_API_20249 */
  Std_ReturnType RetVal = E_NOT_OK;

  if (DCM_POS_RESP == *pNrcCode)
  {
    /* @Trace: Dcm_SUD_API_20248 */
    RetVal = E_OK;
    Dcm_SetAuthProcessingState(PROOFOFOWNERSHIP_INITIAL);
    Dcm_VerifyCertificateBidirectionalSuccessfully(pMsgContext);

    Dcm_StopTimer(DCM_AUTHENTICATION_WAITING_ASYNCFUNC_TIMER);
    Dcm_InternalProcessingDone(pMsgContext, DCM_SYNC_DONE);
  }

  return RetVal;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_VerifyCertificateBidirectionalSuccessfully      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Verify Certificate Bidirectional Successfully       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : pMsgContext                                         **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SWS_Dcm_01508 */
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(void, DCM_CODE) Dcm_VerifyCertificateBidirectionalSuccessfully(
  Dcm_MsgContextPtrType pMsgContext)
{
  /* @Trace: Dcm_SUD_API_20251 */
  uint8 AuthenticationIdIndex;
  Dcm_PduIdTablePtrType pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  AuthenticationIdIndex = Dcm_GetAuthConnectionIndex(
    pPduIdTable->RxConnectionId);

  if (AuthenticationIdIndex < DCM_AUTHENTICATION_CONNECTION_NUM)
  {
    /* @Trace: Dcm_SUD_API_20250 */
    uint32 LengthOfChallengeServer;
    uint32 LengthOfCertificateServer;
    uint32 LengthOfProofOfOwnershipServer;

    pMsgContext->resData[0U] = pMsgContext->reqData[0];
    pMsgContext->resData[1U] = CERTIFICATE_VERIFIED_OWNERSHIP_VERIFICATION_NECESSERY;

    LengthOfChallengeServer = Dcm_GaaAuthenConnectionInfo[
      AuthenticationIdIndex].ChallengeServerDataLength;

    LengthOfCertificateServer = Dcm_GaaAuthenConnectionInfo[
      AuthenticationIdIndex].LengthOfCertificateServer;

    LengthOfProofOfOwnershipServer = Dcm_GaaAuthenConnectionInfo[
      AuthenticationIdIndex].LengthOfProofOfOwnershipServer;

    pMsgContext->resDataLen = LengthOfChallengeServer + \
      LengthOfCertificateServer + LengthOfProofOfOwnershipServer + 10U;

    /* update challengeServer*/
    pMsgContext->resData[3U] = Dcm_GetFirstByteFrom4ByteData(LengthOfChallengeServer);
    pMsgContext->resData[2U] = Dcm_GetSecondByteFrom4ByteData(LengthOfChallengeServer);

    Dcm_MemCopy(&pMsgContext->resData[4U]
      , Dcm_GaaAuthenConnectionInfo[AuthenticationIdIndex].pChallengeServerData
      , LengthOfChallengeServer);

    /* update certificateServer*/
    pMsgContext->resData[LengthOfChallengeServer + 5U] = Dcm_GetFirstByteFrom4ByteData(
      LengthOfCertificateServer);
    pMsgContext->resData[LengthOfChallengeServer + 4U] = Dcm_GetSecondByteFrom4ByteData(
      LengthOfCertificateServer);

    Dcm_MemCopy(&pMsgContext->resData[LengthOfChallengeServer + 6U]
      , Dcm_GaaAuthenConnectionInfo[AuthenticationIdIndex].pCertificateServerData
      , LengthOfCertificateServer);

    /* update ProofOfOnwerShipServer*/
    pMsgContext->resData[LengthOfChallengeServer + LengthOfCertificateServer + 7U] = Dcm_GetFirstByteFrom4ByteData(
      LengthOfProofOfOwnershipServer);
    pMsgContext->resData[LengthOfChallengeServer + LengthOfCertificateServer + 6U] = Dcm_GetSecondByteFrom4ByteData(
      LengthOfProofOfOwnershipServer);

    Dcm_MemCopy(
      &pMsgContext->resData[LengthOfChallengeServer + LengthOfCertificateServer + 8U]
      , Dcm_GaaAuthenConnectionInfo[AuthenticationIdIndex].pProofOfOwnerShipServerData
      , LengthOfProofOfOwnershipServer);

    /* update LengthOfEphemeralPublicKeyServer*/
    pMsgContext->resData[LengthOfProofOfOwnershipServer + \
      LengthOfChallengeServer + LengthOfCertificateServer + 8U] = 0x00;

    pMsgContext->resData[LengthOfProofOfOwnershipServer + \
      LengthOfChallengeServer + LengthOfCertificateServer + 9U] = 0x00;
  }
}
#endif

/*******************************************************************************
** Function Name        : Dcm_VerifyTargetIdentification                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Verify Target Identification                        **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pMsgContext                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pNrcCode                                            **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* @Trace: SRS_Diag_04236 */
/* polyspace +4 MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(Std_ReturnType, DCM_CODE) Dcm_VerifyTargetIdentification(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pNrcCode)
{
  Std_ReturnType RetVal = E_NOT_OK;

  if (DCM_POS_RESP == *pNrcCode)
  {
    /* @Trace: Dcm_SUD_API_20252 */
    #if (DCM_AUTHENTICATION_TARGET_ID_MODE_RULE == STD_ON)
    Dcm_CheckTargetIdModeRule(pNrcCode);
    #else
    /* CWE 1071 */
    DCM_UNUSED(0);
    #endif
  }
  else
  {
    /* @Trace: Dcm_SUD_API_20253 */
    #if (DCM_AUTHENTICATION_GENERAL_NRC_MODE_RULE == STD_ON)
    Dcm_CheckGeneralNrcModeRule(pNrcCode);
    #else
    /* CWE 1071 */
    DCM_UNUSED(0);
    #endif
  }

  if (DCM_POS_RESP == *pNrcCode)
  {
    /* @Trace: Dcm_SUD_API_20254 */
    RetVal = E_OK;
    Dcm_SetAuthProcessingState(CREATE_CHALLENGE_SERVER);
  }

  DCM_UNUSED(pMsgContext);
  return RetVal;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_ResetAuthProcessingInfo                        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Reset Authentication Processing State               **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pAuthConInfo                                        **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(void, DCM_CODE) Dcm_ResetAuthProcessingInfo(
Dcm_AuthenticationConnectionInfoPtrType pAuthConInfo)
{
  /* @Trace: Dcm_SUD_API_20257 */
  if (NULL_PTR != pAuthConInfo)
  {
    /* @Trace: Dcm_SUD_API_20256 */
    pAuthConInfo->CsmAsyncJobId = DEFAULT_ASYNC_JOBID;

    Dcm_MemClear(&pAuthConInfo->Buffer[0], AUTHENTICATION_MAX_DATALENGTH);

    pAuthConInfo->BufferFreeLength = AUTHENTICATION_MAX_DATALENGTH;

    pAuthConInfo->ChallengeClientDataLength = DCM_ZERO;
    pAuthConInfo->pChallengeClientData = &pAuthConInfo->Buffer[0];

    pAuthConInfo->ChallengeServerDataLength = DCM_ZERO;
    pAuthConInfo->pChallengeServerData = &pAuthConInfo->Buffer[0];

    pAuthConInfo->LengthOfProofOfOwnershipServer = DCM_ZERO;
    pAuthConInfo->pProofOfOwnerShipServerData = &pAuthConInfo->Buffer[0];

    pAuthConInfo->LengthOfCertificateServer = DCM_ZERO;
    pAuthConInfo->pCertificateServerData = &pAuthConInfo->Buffer[0];

    /* Note : Role and AuthenticationState are cleared separately */

    pAuthConInfo->CsmSignatureVerifyResult = CRYPTO_E_VER_NOT_OK;

    pAuthConInfo->AuthenticationProcessingState = VERIFY_CERTIFICATE_INITIAL;

    #if (DCM_AUTHENTICATION_PERSIST_STATE_MODE_RULE == STD_ON)
    pAuthConInfo->blGetPersistedAuthCertPending = DCM_FALSE;
    pAuthConInfo->blSetPersistedAuthCertPending = DCM_FALSE;
    #endif
  }
}
#endif

/*******************************************************************************
** Function Name        : Dcm_AuthenticationSetAsyncJobId                     **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Authentication Set Async Job Id                     **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : JobId, pAuthConInfo                                 **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(void, DCM_CODE) Dcm_AuthenticationSetAsyncJobId(
  uint32 JobId
  , Dcm_AuthenticationConnectionInfoPtrType pAuthConInfo)
{
  /* @Trace: Dcm_SUD_API_20259 */
  if (NULL_PTR != pAuthConInfo)
  {
    /* @Trace: Dcm_SUD_API_20258 */
    pAuthConInfo->CsmAsyncJobId = JobId;
  }
}
#endif
/*******************************************************************************
** Function Name        : Dcm_AuthenticationGetAsyncJobId                     **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Authentication Get Async Job Id                     **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pAuthConInfo                                        **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : uint32                                              **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* polyspace +3 MISRA2012:8.13 [Justified:Low] Depend on configuration DcmDspAuthentication */
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(uint32, DCM_CODE) Dcm_AuthenticationGetAsyncJobId(
  Dcm_AuthenticationConnectionInfoPtrType pAuthConInfo)
{
  /* @Trace: Dcm_SUD_API_20261 */
  uint32 JobId = DEFAULT_ASYNC_JOBID;

  if (NULL_PTR != pAuthConInfo)
  {
    /* @Trace: Dcm_SUD_API_20260 */
    JobId = pAuthConInfo->CsmAsyncJobId;
  }
  return JobId;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_AuthenticationGet2ByteData                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Get uint16 data from 2 uint8 data                   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : HighByte, LowByte                                   **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : uint16                                              **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* polyspace-begin CODE-METRICS:CALLING [Justified:Low] "High risk of code changes: Changes have wide impact" */
static FUNC(uint16, DCM_CODE) Dcm_AuthenticationGet2ByteData(
  uint8 HighByte
  , uint8 LowByte)
{
  /* @Trace: Dcm_SUD_API_20262 */
  uint16 Value;
  Value = (uint16) HighByte << DCM_EIGHT;
  Value = Value | (uint16) LowByte;

  return Value;
}
/* polyspace-end CODE-METRICS:CALLING [Justified:Low] "High risk of code changes: Changes have wide impact" */
/*******************************************************************************
** Function Name        : Dcm_GetFirstByteFrom4ByteData                       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Get first byte of uint32 data                       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : buffer                                              **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : uint8                                               **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
static FUNC(uint8, DCM_CODE) Dcm_GetFirstByteFrom4ByteData(uint32 buffer)
{
  /* @Trace: Dcm_SUD_API_20263 */
  uint8 Value;
  Value = (uint8) (buffer & 0xFFu);
  return Value;
}

/*******************************************************************************
** Function Name        : Dcm_GetSecondByteFrom4ByteData                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Get second byte of uint32 data                      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : buffer                                              **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : uint8                                               **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
static FUNC(uint8, DCM_CODE) Dcm_GetSecondByteFrom4ByteData(uint32 buffer)
{
  /* @Trace: Dcm_SUD_API_20264 */
  uint8 Value;
  Value = (uint8) (((buffer >> 8U) & 0xFFu));
  return Value;
}


/*******************************************************************************
** Function Name        : Dcm_KeyMAsyncCertificateVerifyFinished              **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Can be called from KeyM upon                        **
**                        finishing an asynchronous certificate verification  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : Result, CertId                                      **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : Dcm_Init should be called before calling this API   **
**                                                                            **
** Remarks              : None                                                **
**                                                                            **
*******************************************************************************/
/* @Trace: SWS_Dcm_91077*/
/*inconsistent with KeyM_CertificateVerifyCallbackNotification*/
/*https:jira.autosar.org/browse/AR-92614*/
/*https:jira.autosar.org/browse/AR-93855*/
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
/* polyspace-begin CODE-METRIC:PATH [Justified:Low] "High risk of code changes: Changes have wide impact" */
FUNC(Std_ReturnType, DCM_CODE) Dcm_KeyMAsyncCertificateVerifyFinished(
  KeyM_CertificateIdType CertId
  , KeyM_CertificateStatusType Result)
{
  /* It can be called from App or Callout as well as Dcm
   * (Due to Persisted Authentication state or additional verification of Diag Certificate)
   * Therefore, check AuthenticationProcessingState to see if it was called from Dcm. */
  uint8 AuthConIdx;
  Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg;
  Dcm_AuthenticationProcessingStateType AuthProcessingState;

  AuthConIdx = Dcm_GetCurrentAuthConnectionIdx();
  AuthProcessingState = Dcm_GetAuthProcessingState();
      
  if (VERIFY_CERTIFICATE_WAITING_CALLBACK == AuthProcessingState)
  {
    if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_NUM)
    {
      pAuthConCfg = &Dcm_GaaAuthenticationConnectionConfig[AuthConIdx];

      if (pAuthConCfg->CertId == CertId)
      {
        if (KEYM_CERTIFICATE_VALID != Result)
        {
          Dcm_NegativeResponseCodeType NrcCode = DCM_POS_RESP;

          /* @Trace: SWS_Dcm_01469*/
          CHK_RET_VAL(KEYM_E_CERTIFICATE_SIGNATURE_FAIL == Result, \
            NrcCode, DCM_E_CERTIFICATEVERIFICATIONFAILEDINVALIDSIGNATURE);

          /* @Trace: SWS_Dcm_01470 */
          CHK_RET_VAL(KEYM_E_CERTIFICATE_INVALID_CHAIN_OF_TRUST == Result, \
            NrcCode, DCM_E_CERTIFICATEVERIFICATIONFAILEDINVALIDCHAINOFTRUST);

          /* @Trace: SWS_Dcm_01471 */
          CHK_RET_VAL(KEYM_E_CERTIFICATE_INVALID_TYPE == Result, \
            NrcCode, DCM_E_CERTIFICATEVERIFICATIONFAILEDINVALIDTYPE);

          /* @Trace: SWS_Dcm_01472 */
          CHK_RET_VAL(KEYM_E_CERTIFICATE_INVALID_FORMAT == Result, \
            NrcCode, DCM_E_CERTIFICATEVERIFICATIONFAILEDINVALIDFORMAT);

          /* SWS_Dcm_01563 is invalid because KeyM never returns KEYM_E_INVALID_SCOPE */

          /* @Trace: SWS_Dcm_01473 */
          CHK_RET_VAL(KEYM_E_CERTIFICATE_INVALID_CONTENT == Result, \
            NrcCode, DCM_E_CERTIFICATEVERIFICATIONFAILEDINVALIDCONTENT);

          /* @Trace: SWS_Dcm_01475 */
          CHK_RET_VAL(KEYM_E_CERTIFICATE_REVOKED == Result, \
            NrcCode, DCM_E_CERTIFICATEVERIFICATIONFAILEDINVALIDCERTIFICATE);

          /* @Trace: SWS_Dcm_01476*/
          CHK_RET_VAL(KEYM_E_CERTIFICATE_VALIDITY_PERIOD_FAIL == Result, \
            NrcCode, DCM_E_CERTIFICATEVERIFICATIONFAILEDINVALIDTIMEPERIOD);
          
          Dcm_GddNegRespError = NrcCode;
          /* NrcCode can be updated by modeRule in Dcm_VerifyTargetIdentification() */
        }

        AuthProcessingState = VERIFY_CERTIFICATE_TARGET_ID;
      }
      else
      {
        Dcm_GddNegRespError = DCM_E_GENERALREJECT;
        AuthProcessingState = AUTHENTICATION_NEGATIVE_RESPONSE;
      }
    }
    else
    {
      Dcm_GddNegRespError = DCM_E_GENERALREJECT;
      AuthProcessingState = AUTHENTICATION_NEGATIVE_RESPONSE;
    }

    Dcm_SetAuthProcessingState(AuthProcessingState);
  }
  else if (VERIFY_PREVIOUS_CLIENT_CERTIFICATE_WAITING_CALLBACK == AuthProcessingState)
  {
    if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_NUM)
    {
      pAuthConCfg = &Dcm_GaaAuthenticationConnectionConfig[AuthConIdx];
      
      if ((pAuthConCfg->CertId == CertId)
        && (KEYM_CERTIFICATE_VALID == Result))
      {
        AuthProcessingState = SET_PREVIOUS_ROLE_WHITELIST_FROM_CERTIFICATE;
      }
      else
      {
        /* In this case NRC is already set in Dcm_GddNegRespError */
        AuthProcessingState = AUTHENTICATION_NEGATIVE_RESPONSE;
      }
    }
    else
    {
      /* In this case NRC is already set in Dcm_GddNegRespError */
      AuthProcessingState = AUTHENTICATION_NEGATIVE_RESPONSE;
    }

    Dcm_SetAuthProcessingState(AuthProcessingState);
  }
  /* If it is called from App or Callout */
  else
  {
    /* Do nothing */
    DCM_UNUSED(0);
  }

  return E_OK;
}
#endif
/* polyspace-end CODE-METRIC:PATH [Justified:Low] "High risk of code changes: Changes have wide impact" */

/*******************************************************************************
** Function Name        : Dcm_CsmAsyncJobFinished                             **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Can be called from Csm upon                         **
**                        finishing an asynchronous job processing.           **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : jobID, Result                                       **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : Dcm_Init should be called before calling this API   **
**                                                                            **
** Remarks              : None                                                **
**                                                                            **
*******************************************************************************/
/* https:jira.autosar.org/browse/AR-93854 */
/* @Trace: SWS_Dcm_91076 */
/* Dcm_CsmAsyncJobFinished syntax of SWS_Dcm R4.4.0 is inconsistent with
 * Csm_ApplicationCallbackNotification syntax of SWS_Csm R4.4.0.
 * To minimize changes in other modules, Dcm follows the syntax of the Csm R4.4.0. */
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
FUNC(void, DCM_CODE) Dcm_CsmAsyncJobFinished(
  const uint32 jobID,
  Csm_ResultType result)
{
  Dcm_PduIdTablePtrType pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  uint16 ConnectionId = pPduIdTable->RxConnectionId;
  uint8 AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);
  uint32 CsmAsyncJobId = DEFAULT_ASYNC_JOBID;
  
  if (AUTHENTICATION_CONNECTION_ID_NOT_CONFIGURED != AuthConIdx)
  {
    CsmAsyncJobId = Dcm_AuthenticationGetAsyncJobId(&Dcm_GaaAuthenConnectionInfo[AuthConIdx]);
  }

  if ((AuthConIdx < DCM_AUTHENTICATION_CONNECTION_NUM)
    && (jobID == CsmAsyncJobId))
  {
    Dcm_AuthenticationProcessingStateType AuthProcessingState = AUTHENTICATION_NEGATIVE_RESPONSE;

    /* In case of job that generates serverChallenge */
    if (Dcm_GaaAuthenticationConnectionConfig[AuthConIdx].RandomJobId == jobID)
    {
      if (E_OK == result)
      {
          /* @Trace: SWS_Dcm_01588 */
        if (Dcm_GaaAuthenConnectionInfo[AuthConIdx].ChallengeServerDataLength 
          >= Dcm_GaaAuthenticationConnectionConfig[AuthConIdx].ECUChallengeLength)
        {
          /* Set actual length of challengeServer to configured length */
          Dcm_GaaAuthenConnectionInfo[AuthConIdx].ChallengeServerDataLength =
            Dcm_GaaAuthenticationConnectionConfig[AuthConIdx].ECUChallengeLength;

          /* Update BufferFreeLength */
          if (Dcm_GaaAuthenConnectionInfo[AuthConIdx].BufferFreeLength >=
            Dcm_GaaAuthenConnectionInfo[AuthConIdx].ChallengeServerDataLength)
          {
            Dcm_GaaAuthenConnectionInfo[AuthConIdx].BufferFreeLength -=
              Dcm_GaaAuthenConnectionInfo[AuthConIdx].ChallengeServerDataLength;
            
            /* Increase authentication processing state */
            AuthProcessingState = CREATE_CHALLENGE_SERVER_DONE;
          }
          else
          {
            Dcm_GddNegRespError = DCM_E_CONDITIONSNOTCORRECT;
            AuthProcessingState = AUTHENTICATION_NEGATIVE_RESPONSE;
          }
        }
        else
        {
          /* @Trace: SWS_Dcm_01621 */
          Dcm_GddNegRespError = DCM_E_CHALLENGECALCULATIONFAILED;
          AuthProcessingState = AUTHENTICATION_NEGATIVE_RESPONSE;
        }
      }
      else if (CRYPTO_E_ENTROPY_EXHAUSTION == result)
      {
        /* @Trace: SWS_Dcm_01621 */
        Dcm_GddNegRespError = DCM_E_CHALLENGECALCULATIONFAILED;
        AuthProcessingState = AUTHENTICATION_NEGATIVE_RESPONSE;
      }
      else
      {
        /* @Trace: SWS_Dcm_01467 */
        Dcm_GddNegRespError = DCM_E_GENERALREJECT;
        AuthProcessingState = AUTHENTICATION_NEGATIVE_RESPONSE;
      }
    }
    /* In case of job that generates serverProofOfOwnership */
    else if (Dcm_GaaAuthenticationConnectionConfig[AuthConIdx].ClientChallengeSignJobId == jobID)
    {
      if (E_OK == result)
      {
        /* Update BufferFreeLength */
        if (Dcm_GaaAuthenConnectionInfo[AuthConIdx].BufferFreeLength >=
          Dcm_GaaAuthenConnectionInfo[AuthConIdx].LengthOfProofOfOwnershipServer)
        {
          Dcm_GaaAuthenConnectionInfo[AuthConIdx].BufferFreeLength -=
            Dcm_GaaAuthenConnectionInfo[AuthConIdx].LengthOfProofOfOwnershipServer;
          
          /* Increase authentication processing state */
          AuthProcessingState = PROVIDE_SERVER_CERTIFICATE;
        }
        else
        {
          Dcm_GddNegRespError = DCM_E_CONDITIONSNOTCORRECT;
          AuthProcessingState = AUTHENTICATION_NEGATIVE_RESPONSE;
        }
      }
      else
      {
        /* @Trace: SWS_Dcm_01467 */
        Dcm_GddNegRespError = DCM_E_GENERALREJECT;
        AuthProcessingState = AUTHENTICATION_NEGATIVE_RESPONSE;
      }
    }
    /* In case of job that verifies clientProofOfOwnership */
    else if (Dcm_GaaAuthenticationConnectionConfig[AuthConIdx].ProofofOwnerShipClientJobId == jobID)
    {
      if (E_OK == result)
      {
        /* Increase authentication processing state */
        AuthProcessingState = VERIFY_PROOFOFOWNERSHIP_RESULT;
      }
      else
      {
        /* @Trace: SWS_Dcm_01467 */
        Dcm_GddNegRespError = DCM_E_GENERALREJECT;
        AuthProcessingState = AUTHENTICATION_NEGATIVE_RESPONSE;
      }
    }
    else
    {
      /* @Trace: SWS_Dcm_01467 */
      Dcm_GddNegRespError = DCM_E_GENERALREJECT;
      AuthProcessingState = AUTHENTICATION_NEGATIVE_RESPONSE;
    }

    /* If Dcm_CsmAsyncJobFinished is called, reset the async job id */
    CsmAsyncJobId = DEFAULT_ASYNC_JOBID;
    Dcm_AuthenticationSetAsyncJobId(CsmAsyncJobId, &Dcm_GaaAuthenConnectionInfo[AuthConIdx]);

    Dcm_SetAuthProcessingState(AuthProcessingState);
  }
  else
  {
    /* @Trace: SWS_Dcm_01467 */
    Dcm_GddNegRespError = DCM_E_GENERALREJECT;
    Dcm_SetAuthProcessingState(AUTHENTICATION_NEGATIVE_RESPONSE);
  }
}
#endif


/*******************************************************************************
** Function Name        : Dcm_ValidateAccessRightsWithWLSubServices           **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Validate Access Rights With white list for services **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
/* polyspace-begin CODE-METRIC:PATH [Justified:Low] "High risk of code changes: Changes have wide impact" */
static FUNC(boolean, DCM_CODE) Dcm_ValidateAccessRightsWithWLSubServices(void)
{
  boolean RetVal = DCM_FALSE;
  uint8 LucChkValue = DCM_FALSE;
  P2VAR(Dcm_PduIdTable, AUTOMATIC, DCM_APPL_DATA) pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  uint8 RxBufferId = pPduIdTable->ucRxBufferId;
  P2CONST(uint8, AUTOMATIC, DCM_APPL_CONST) pReqData = Dcm_GaaBufferConfig[RxBufferId].pBufferArea;
  uint16 ConnectionId = pPduIdTable->RxConnectionId;
  uint8 ProtocolIdx = Dcm_GetProtocolTypeIndex(pPduIdTable->ProtocolType);
  uint8 AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);

  if ((DCM_TRUE == Dcm_IsAuthenticatedConnection(ConnectionId))
    && (ProtocolIdx < DCM_NUM_OF_PROTOCOLCONFIG))
  {
    LucChkValue = DCM_TRUE;
  }

  if (LucChkValue == DCM_TRUE)
  {
    /* polyspace +1 DEFECT:DEAD_CODE MISRA-C3:2.1 MISRA-C3:14.3 CWE:561 CWE:570 CWE:571 [Justified:Low] "Depend on Configuration */
    if (DCM_TRUE == Dcm_IsAuthenticationConnectionES(ConnectionId))
    {
      #if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
      if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_ES_NUM)
      {
        uint32 element_MaxLen = Dcm_GaaAuthenticationConnectionESConfig[AuthConIdx].ucWLSidWithSubfuncSize;
        uint32 index_AuthEleData = 0;

        /* data format: SID SUB SID SUB SID SUB */
        while (index_AuthEleData < element_MaxLen)
        {
          /*check SID */
          uint8 LucWLData = Dcm_GaaAuthenticationConnectionESConfig[AuthConIdx].pWLSidWithSubfunction[index_AuthEleData];
          if (pReqData[0] == LucWLData)
          {
            /* check Subfunction */
            index_AuthEleData++;
            LucWLData = Dcm_GaaAuthenticationConnectionESConfig[AuthConIdx].pWLSidWithSubfunction[index_AuthEleData];
            if (pReqData[1] == LucWLData)
            {
              RetVal = DCM_TRUE;

              /* exit loop */
              index_AuthEleData = element_MaxLen;
            }
            else 
            {
              /* move to the next SID SUB */
              index_AuthEleData++;
            }
          }
          else
          {
            /*if SID is not matched, no need check subfunction */
            /* move to the next SID SUB */
            index_AuthEleData = index_AuthEleData + 2;
          }
        }
      }
      #else
      DCM_UNUSED(0);
      #endif
    }
    else
    {
      #if ((DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO) \
        && (DCM_DSP_AUTHENTICATION_WHITE_LIST_SERVICES_CONFIGURED == STD_ON))
      if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_NUM)
      {
        Dcm_AuthenticationConnectionConfigConstPtrType pAuthConCfg;
        Dcm_AuthenticationElementPtrType pAuthEle;
        uint32 EleDataLen = DCM_ZERO;
        uint32 EleDataIdx = DCM_ZERO;

        pAuthConCfg = &Dcm_GaaAuthenticationConnectionConfig[AuthConIdx];
        pAuthEle = pAuthConCfg->pWLServices;

        /* @Trace: SRS_Diag_04234 */
        if (NULL_PTR != pAuthEle)
        {
          for (uint8 idx = 0; idx < DCM_AUTHENTICATION_WHITE_LIST_MAX_ELEMENT; idx++)
          {
            /* Get element length */
            EleDataLen = pAuthEle->pDataEleLen[idx];

            if (DCM_TWO <= EleDataLen)
            {
              /* Checks on Service with sub-function level */
              /* @Trace: SWS_Dcm_01542 */
              if ((pReqData[0U] == pAuthEle->pData[EleDataIdx])
                && (pReqData[1U] == pAuthEle->pData[EleDataIdx + 1U]))
              {
                RetVal = DCM_TRUE;
                break;
              }
            }

            /* Update index of pData */
            EleDataIdx += EleDataLen;
          }
        }
      }
      #else
      DCM_UNUSED(0);
      #endif
    }

    #if ((DCM_AUTHENTICATION_CONNECTION_ES_NUM == DCM_ZERO) \
    && ((DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO) \
    && (DCM_DSP_AUTHENTICATION_WHITE_LIST_SERVICES_CONFIGURED != STD_ON)))
    DCM_UNUSED(AuthConIdx);
    DCM_UNUSED(pReqData);
    #endif
  }
  return RetVal;
}
/* polyspace-end CODE-METRIC:PATH [Justified:Low] "High risk of code changes: Changes have wide impact" */


/*******************************************************************************
** Function Name        : Dcm_GetAuthenticationConnectionESInfo               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Get Authentication Connection ES Information        **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : ConnectionId                                        **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pAuthConInfo                                        **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
FUNC(boolean, DCM_CODE) Dcm_GetAuthenticationConnectionESInfo(
  uint16 ConnectionId
  , Dcm_AuthenticationConnectionESInfoPtrType pAuthConInfo)
{
  boolean RetVal = DCM_FALSE;
  uint8 AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);
  if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_ES_NUM)
  {
    pAuthConInfo->State = Dcm_GaaAuthenConnectionESInfo[AuthConIdx].State;

    Dcm_MemCopy(pAuthConInfo->Role, 
      Dcm_GaaAuthenConnectionESInfo[AuthConIdx].Role, 
      DCM_AUTHENTICATION_ROLE_SIZE);

    RetVal = DCM_TRUE;
  }

  return RetVal;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_SetAuthenticationConnectionESInfo               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Set Authentication Connection ES Information        **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : ConnectionId, pAuthConInfo                          **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
FUNC(boolean, DCM_CODE) Dcm_SetAuthenticationConnectionESInfo(
  uint16 ConnectionId
  , Dcm_AuthenticationConnectionESInfoConstPtrType pAuthConInfo)
{
  boolean RetVal = DCM_FALSE;
  Dcm_AuthenticationConnectionESInfoPtrType pMyAuthConInfo;
  uint8 AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);

  if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_ES_NUM)
  {
    pMyAuthConInfo = &Dcm_GaaAuthenConnectionESInfo[AuthConIdx];
    pMyAuthConInfo->State = pAuthConInfo->State;

    Dcm_MemCopy(pMyAuthConInfo->Role, 
      pAuthConInfo->Role, DCM_AUTHENTICATION_ROLE_SIZE);

    RetVal = DCM_TRUE;
  }

  return RetVal;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_AuthenticationESPendingProcessing               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Authentication ES Pending Processing                **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : OpStatus                                            **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pMsgContext                                         **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : NA                                                  **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
static FUNC(void, DCM_CODE) Dcm_AuthenticationESPendingProcessing(  
  Dcm_OpStatusType OpStatus,
  P2VAR(Dcm_MsgContextType, AUTOMATIC, DCM_APPL_DATA) pMsgContext)
{
  Std_ReturnType RetVal = E_NOT_OK;
  P2VAR(Dcm_PduIdTable, AUTOMATIC, DCM_APPL_DATA) pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  uint8 AuthConIdx;
  P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, DCM_APPL_DATA) pNrcCode;
  P2CONST(uint8, AUTOMATIC, DCM_APPL_DATA) LpCertificateData;
  P2VAR(uint8, AUTOMATIC, DCM_APPL_DATA) pResData;
  Dcm_AuthenticationESProcessingStateType LddState;
  P2CONST(uint8, AUTOMATIC, DCM_APPL_DATA) LpProofOfOwnerShipClientData;
  uint16 ConnectionId = pPduIdTable->RxConnectionId;

  AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);
  
  if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_ES_NUM)
  {
    LddState = Dcm_GaaAuthenConnectionESInfo[AuthConIdx].ESProcessingState;
    pNrcCode = &Dcm_GddNegRespError;

    switch (LddState)
    {
      case DCM_UNIDIRECTIONAL_PENDING:
      {
        LpCertificateData = &pMsgContext->reqData[4];
        pResData = &pMsgContext->resData[4]; /* challenge data start from byte 4 */
        RetVal = Dcm_GaaAuthenticationConnectionESConfig[AuthConIdx].pUniDirectionalFun
          (LpCertificateData, OpStatus, pResData, pNrcCode);

        if (DCM_E_PENDING != RetVal)
        {
          Dcm_StopTimer(DCM_AUTHENTICATION_WAITING_ASYNCFUNC_TIMER);

          if (E_OK == RetVal)
          {
            /* Update AuthenticationES processing state */
            Dcm_GaaAuthenConnectionESInfo[AuthConIdx].ESProcessingState = DCM_UNIDIRECTIONAL_SUCCESSFULLY;
            
            /* prepare response data */
            Dcm_VerifyCertificateUnidirectionalSuccessfully(pMsgContext);

          }
          else if (E_NOT_OK == RetVal)
          {
            Dcm_GaaAuthenConnectionESInfo[AuthConIdx].ESProcessingState = DCM_AUTHENTICATION_IDLE;
            
            Dcm_InternalSetNegResponse(pMsgContext, *pNrcCode);
          }
          else
          {
            Dcm_GaaAuthenConnectionESInfo[AuthConIdx].ESProcessingState = DCM_AUTHENTICATION_IDLE;

            *pNrcCode = DCM_GENERAL_REJECT;
            Dcm_InternalSetNegResponse(pMsgContext, *pNrcCode);
          }

          Dcm_InternalProcessingDone(pMsgContext, DCM_SYNC_DONE);
        }
        else
        {
          /* @DCM_E_PENDING == RetVal */
          DCM_UNUSED(0);
        }
      }
      break;

      case DCM_PROOFOFOWNERSHIP_PENDING:
      {
        LpProofOfOwnerShipClientData = &pMsgContext->reqData[3];
        RetVal = Dcm_GaaAuthenticationConnectionESConfig[AuthConIdx].pProofOfOwnerShipClientFun
          (LpProofOfOwnerShipClientData, OpStatus, pNrcCode);
        
        if (DCM_E_PENDING != RetVal)
        {
          Dcm_StopTimer(DCM_AUTHENTICATION_WAITING_ASYNCFUNC_TIMER);
          
          /* Reset AuthenticationES processing state */
          Dcm_GaaAuthenConnectionESInfo[AuthConIdx].ESProcessingState = DCM_AUTHENTICATION_IDLE;
          
          if (E_OK == RetVal)
          {
            (void) Dcm_TransitIntoAuthenticatedState(ConnectionId);

            /* prepare response data */
            pMsgContext->resDataLen = 4U;
            pMsgContext->resData[0U] = pMsgContext->reqData[0];
            pMsgContext->resData[1U] = OWNERSHIPVERIFIED_AUTHENTICATIONCOMPLETE;
            /* @Trace: SWS_Dcm_01513 */
            pMsgContext->resData[2U] = 0U;
            pMsgContext->resData[3U] = 0U;
          }
          else if (E_NOT_OK == RetVal)
          {
            Dcm_InternalSetNegResponse(pMsgContext, *pNrcCode);
          }
          else
          {
            *pNrcCode = DCM_E_OWNERSHIPVERIFICATIONFAILED;
            Dcm_InternalSetNegResponse(pMsgContext, *pNrcCode);
          }
          
          Dcm_InternalProcessingDone(pMsgContext, DCM_SYNC_DONE);
        }
        else
        {
          /* @DCM_E_PENDING == RetVal */
          DCM_UNUSED(0);
        }
      }
      break;

      case DCM_DEAUTENTICATE_PENDING:
      {
        RetVal = Dcm_GaaAuthenticationConnectionESConfig[AuthConIdx].pAsyncDeauthenticationFailedFun
          (OpStatus, pMsgContext, pNrcCode);

        if (DCM_E_PENDING != RetVal)
        {
          Dcm_StopTimer(DCM_AUTHENTICATION_WAITING_ASYNCFUNC_TIMER);
          
          /* Reset AuthenticationES processing state */
          Dcm_GaaAuthenConnectionESInfo[AuthConIdx].ESProcessingState = DCM_AUTHENTICATION_IDLE;
          
          if (E_OK == RetVal)
          {
            if (DCM_TRUE == Dcm_IsAuthenticatedConnection(ConnectionId))
            {
              Dcm_ResetToDeauthenticatedState(ConnectionId);
            }

            /* prepare response data */
            pMsgContext->resDataLen = 2;
            pMsgContext->resData[0] = pMsgContext->reqData[0];
            /* @Trace: SWS_Dcm_01565 */
            pMsgContext->resData[1] = DE_AUTHENTICATION_SUCCESSFUL;
          }
          else if (E_NOT_OK == RetVal)
          {
            Dcm_InternalSetNegResponse(pMsgContext, *pNrcCode);
          }
          else
          {
            *pNrcCode = DCM_GENERAL_REJECT;
            Dcm_InternalSetNegResponse(pMsgContext, *pNrcCode);
          }
          
          Dcm_InternalProcessingDone(pMsgContext, DCM_SYNC_DONE);
        }
        else
        {
          /* @DCM_E_PENDING == RetVal */
          DCM_UNUSED(0);
        }
      }
      break;

      default:
        /*do nothing*/
        DCM_UNUSED(0);
      break;
    }
  }
}
#endif

/*******************************************************************************
** Function Name        : Dcm_CanncelAuthenticationESProcessingByTimeOut      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Cancel Authentication ES processing by TimoOut      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : None                                                **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
static FUNC(void, DCM_CODE) Dcm_CanncelAuthenticationESProcessingByTimeOut(void)
{
  P2VAR(Dcm_PduIdTable, AUTOMATIC, DCM_APPL_DATA) pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  uint16 ConnectionId = pPduIdTable->RxConnectionId;
  uint8 AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);

  Dcm_AuthenticationESProcessingStateType AuthESProcessingState;
  P2VAR(Dcm_MsgContextType, AUTOMATIC, DCM_APPL_DATA) pMsgContext = &Dcm_GstMsgContext;
  Dcm_NrcPtrType pErrorCode = &Dcm_GddNegRespError;

  if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_ES_NUM)
  {
    AuthESProcessingState = Dcm_GaaAuthenConnectionESInfo[AuthConIdx].ESProcessingState;

    /* Invoke an asynchronous interface with DCM_CANCEL */
    if (DCM_UNIDIRECTIONAL_PENDING == AuthESProcessingState)
    {        
      (void)Dcm_GaaAuthenticationConnectionESConfig[AuthConIdx].pUniDirectionalFun(
        &pMsgContext->reqData[4], DCM_CANCEL, &pMsgContext->resData[4], pErrorCode);
    }
    else if (DCM_PROOFOFOWNERSHIP_PENDING == AuthESProcessingState)
    {
      (void)Dcm_GaaAuthenticationConnectionESConfig[AuthConIdx].pProofOfOwnerShipClientFun(
        &pMsgContext->reqData[3], DCM_CANCEL, pErrorCode);
    }
    else if (DCM_DEAUTENTICATE_PENDING == AuthESProcessingState)
    {
      Dcm_GaaAuthenticationConnectionESConfig[AuthConIdx].pAsyncDeauthenticationFailedFun(
        DCM_CANCEL, pMsgContext, pErrorCode);
    }
    else
    {
      /* Do nothing */
      DCM_UNUSED(0);
    }
  }

  Dcm_ResetToDeauthenticatedState(pPduIdTable->RxConnectionId);

  Dcm_StopTimer(DCM_AUTHENTICATION_WAITING_ASYNCFUNC_TIMER);

  /* Transmit negative response */
  *pErrorCode = DCM_E_GENERALREJECT;
  Dcm_InternalSetNegResponse(&Dcm_GstMsgContext, *pErrorCode);
  Dcm_InternalProcessingDone(&Dcm_GstMsgContext, DCM_SYNC_DONE);
}
#endif

/*******************************************************************************
** Function Name        : Dcm_ProofOfOwnershipInitial                         **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : ProofOfOwnership Initial                            **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pMsgContext                                         **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : pErrorCode                                          **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : None                                                **
**                                                                            **
*******************************************************************************/
#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
static FUNC(Std_ReturnType, DCM_CODE) Dcm_ProofOfOwnershipInitial(
  Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pErrorCode)
{
  Std_ReturnType RetVal = E_NOT_OK;
  boolean ResultVal = DCM_FALSE;

  ResultVal = Dcm_VerifyProofofOwnerShipClient(pMsgContext, pErrorCode);

  if (DCM_TRUE == ResultVal)
  {
    RetVal = E_OK;
    
    Dcm_SetAuthProcessingState(VERIFY_PROOFOFOWNERSHIP_WAITING_CALLBACK);
  }

  return RetVal;
}
#endif

/*******************************************************************************
** Function Name        : Dcm_Authentication_CancelOperation                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Authentication Cancel Operation                     **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : None                                                **
**                                                                            **
*******************************************************************************/
FUNC(void, DCM_CODE) Dcm_Authentication_CancelOperation(void)
{
  P2VAR(Dcm_PduIdTable, AUTOMATIC, DCM_APPL_DATA) pPduIdTable = &Dcm_GaaPduIdTableConfig[Dcm_GddRxPduId];
  uint16 ConnectionId = pPduIdTable->RxConnectionId;
  uint8 AuthConIdx = Dcm_GetAuthConnectionIndex(ConnectionId);

  /* polyspace +1 DEFECT:DEAD_CODE MISRA-C3:2.1 MISRA-C3:14.3 CWE:561 CWE:570 CWE:571 [Justified:Low] "Depend on Configuration */
  if (DCM_TRUE == Dcm_IsAuthenticationConnectionES(ConnectionId))
  {
    #if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
    if (DCM_TRUE == Dcm_IsTimerRunning(DCM_AUTHENTICATION_WAITING_ASYNCFUNC_TIMER))
    {
      Dcm_AuthenticationESProcessingStateType AuthESProcessingState;
      P2VAR(Dcm_MsgContextType, AUTOMATIC, DCM_APPL_DATA) pMsgContext = &Dcm_GstMsgContext;
      Dcm_NrcPtrType pErrorCode = &Dcm_GddNegRespError;

      if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_ES_NUM)
      {
        AuthESProcessingState = Dcm_GaaAuthenConnectionESInfo[AuthConIdx].ESProcessingState;

        if (DCM_UNIDIRECTIONAL_PENDING == AuthESProcessingState)
        {        
          (void)Dcm_GaaAuthenticationConnectionESConfig[AuthConIdx].pUniDirectionalFun(
            &pMsgContext->reqData[4], DCM_CANCEL, &pMsgContext->resData[4], pErrorCode);
        }
        else if (DCM_PROOFOFOWNERSHIP_PENDING == AuthESProcessingState)
        {
          (void)Dcm_GaaAuthenticationConnectionESConfig[AuthConIdx].pProofOfOwnerShipClientFun(
            &pMsgContext->reqData[3], DCM_CANCEL, pErrorCode);
        }
        else if (DCM_DEAUTENTICATE_PENDING == AuthESProcessingState)
        {
          Dcm_GaaAuthenticationConnectionESConfig[AuthConIdx].pAsyncDeauthenticationFailedFun(
            DCM_CANCEL, pMsgContext, pErrorCode);
        }
        else
        {
          /* Do nothing */
          DCM_UNUSED(0);
        }
      }

      Dcm_ResetToDeauthenticatedState(pPduIdTable->RxConnectionId);

      Dcm_StopTimer(DCM_AUTHENTICATION_WAITING_ASYNCFUNC_TIMER);
    }
    #else
    DCM_UNUSED(0);
    #endif
  }
  else
  {
    #if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
    if (DCM_TRUE == Dcm_IsTimerRunning(DCM_AUTHENTICATION_WAITING_ASYNCFUNC_TIMER))
    {
      Dcm_StopTimer(DCM_AUTHENTICATION_WAITING_ASYNCFUNC_TIMER);

      Dcm_ResetToDeauthenticatedState(pPduIdTable->RxConnectionId);
      
      if (AuthConIdx < DCM_AUTHENTICATION_CONNECTION_NUM)
      {
        Dcm_AuthenticationConnectionInfoPtrType pAuthConInfo;
        uint32 JobId;
        
        pAuthConInfo = &Dcm_GaaAuthenConnectionInfo[AuthConIdx];

        JobId = Dcm_AuthenticationGetAsyncJobId(pAuthConInfo);

        if (DEFAULT_ASYNC_JOBID != JobId)
        {
          (void)Csm_CancelJob(JobId, CRYPTO_OPERATIONMODE_SINGLECALL);
        }  
      }

      #if (DCM_AUTHENTICATION_PERSIST_STATE_MODE_RULE == STD_ON)
      if (DCM_TRUE == Dcm_IsTimerRunning(DCM_PERSIST_AUTHENTICATION_STATE_TIMER))
      {
        Dcm_CancelPersistAuthenticationState();

        Dcm_StopTimer(DCM_PERSIST_AUTHENTICATION_STATE_TIMER);
      }
      #endif
    }
    #else
    DCM_UNUSED(0);
    #endif
  }
}

/*******************************************************************************
** Function Name        : Dcm_IsAuthenticationConnectionES                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Is Authentication Connection ES                     **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : ConnectionId                                        **
**                                                                            **
** InOut Parameters     : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : boolean                                             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : None                                                **
**                                                                            **
*******************************************************************************/
static FUNC(boolean, DCM_CODE) Dcm_IsAuthenticationConnectionES(
  uint16 ConnectionId)
{
  boolean RetVal = DCM_FALSE;

  #if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
  uint8 Idx;
  
  for (Idx = 0u; Idx < DCM_AUTHENTICATION_CONNECTION_ES_NUM; Idx++)
  {
    if (ConnectionId == Dcm_GaaAuthenticationConnectionESConfig[Idx].usConnectionId)
    {
      RetVal = DCM_TRUE;
      break;
    }
  }
  #else
  DCM_UNUSED(ConnectionId);
  #endif

  return RetVal;
}

#endif /*Precompile option for Authentication*/

#define DCM_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
**                      End of File                                           **
********************************************************************************/
