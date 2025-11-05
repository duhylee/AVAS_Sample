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
**  SRC-MODULE: Dcm_Authentication.h                                          **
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
** Revision     Date            By             Description                    **
********************************************************************************
** 0.0.1        15-Jun-2020     LanhLT         Initial Version                **
** 0.0.2        16-Aug-2020     LanhLT         Changes made as per #14836     **
** 0.0.3        13-Oct-2020     LanhLT         Changes made as per #15766     **
** 0.0.4        02-Nov-2020     LanhLT         Changes made as per #16832     **
** 0.0.5        04-Dec-2020     LanhLT         Polyspace fixing as per #15175 **
** 1.0.9        31-Mar-2023     LanhLT         Refer #CP44-1739               **
** 1.1.0        12-Oct-2023     SY Kim         Refer #CP44-3106, #CP44-2676   **
** 2.0.1        31-Mar-2025     HW Seo         Refer #CP44-13682, #CP44-17550 **
** 2.1.0        31-Aug-2025     HW Seo         Refer #CP44STD-2933,           **
**                                                   #CP44STD-2942,           **
**                                                   #CP44STD-2953            **
*******************************************************************************/

#ifndef DCM_AUTHENTICATION_H
#define DCM_AUTHENTICATION_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Dcm_PCTypes.h"
#include "Dcm_Cfg.h"

#if (DCM_AUTHENTICATION_SERVICE == STD_ON)
#include "Csm.h"
#endif

/*******************************************************************************
**                     Types and Variables definition                         **
*******************************************************************************/
#if (DCM_AUTHENTICATION_SERVICE == STD_ON)

#define AUTHENTICATION_CONNECTION_ID_NOT_CONFIGURED ((uint8)0xFF)

#if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
typedef enum {
  DCM_AUTHENTICATION_IDLE

  /* Process verifyCertificateUnidirectional */
  , DCM_UNIDIRECTIONAL_PENDING
  , DCM_UNIDIRECTIONAL_SUCCESSFULLY

  /* Process proofOfOwnership */
  , DCM_PROOFOFOWNERSHIP_PENDING
  , DCM_PROOFOFOWNERSHIP_SUCCESSFULLY

  /* Process deAuthenticate */
  , DCM_DEAUTENTICATE_PENDING

  , AUTHENTICAITON_ES_PROCESSING_MAX_STATE
} Dcm_AuthenticationESProcessingStateType;

typedef struct STagDcm_AuthenticationConnectionESInfoType
{
  /* Authenticattion role */
  Dcm_AuthenticationRoleType Role;

  /* Authentication State */
  Dcm_AuthenticationESProcessingStateType ESProcessingState;

  /* Authentication State */
  Dcm_AuthenticationStateType State;

} Dcm_AuthenticationConnectionESInfoType;

typedef P2VAR(Dcm_AuthenticationConnectionESInfoType, AUTOMATIC, DCM_APPL_DATA)
  Dcm_AuthenticationConnectionESInfoPtrType;

typedef P2CONST(Dcm_AuthenticationConnectionESInfoType, AUTOMATIC, DCM_APPL_CONST)
  Dcm_AuthenticationConnectionESInfoConstPtrType;

extern VAR(Dcm_AuthenticationConnectionESInfoType, DCM_VAR) Dcm_GaaAuthenConnectionESInfo
  [DCM_AUTHENTICATION_CONNECTION_ES_NUM];

#endif /* (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO) */

#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
typedef enum {
  /* Process verifyCertificateUnidirectional or verifyCertificateBidirectional */
  VERIFY_CERTIFICATE_INITIAL
  , VERIFY_CERTIFICATE
  , VERIFY_CERTIFICATE_WAITING_CALLBACK
  , VERIFY_CERTIFICATE_TARGET_ID
  , CREATE_CHALLENGE_SERVER
  , CREATE_CHALLENGE_SERVER_WAITING_CALLBACK
  , CREATE_CHALLENGE_SERVER_DONE
  , UNIDIRECTIONAL_RESPONSE

  /* Process verifyCertificateBidirectional */
  , SIGN_CHALLENGE_CLIENT
  , SIGN_CHALLENGE_CLIENT_WAITING_CALLBACK
  , PROVIDE_SERVER_CERTIFICATE
  , BIDIRECTIONAL_RESPONSE

  /* Process proofOfOwnership */
  , PROOFOFOWNERSHIP_INITIAL
  , VERIFY_PROOFOFOWNERSHIP_WAITING_CALLBACK
  , VERIFY_PROOFOFOWNERSHIP_RESULT
  , SET_CURRENT_ROLE_WHITELIST_FROM_CERTIFICATE
  , PERSIST_AUTHENTICATION_STATE_WAITING_CALLBACK
  , PROOFOFOWNERSHIP_RESPONSE

  /* Process deAuthenticate */
  , DEAUTHENTICATE_INITIAL
  , PERSIST_DEAUTHENTICATION_STATE_WAITING_CALLBACK
  , DEAUTHENTICATE_RESPONSE

  /* Process negative response */
  , AUTHENTICATION_NEGATIVE_RESPONSE

  /* Process revert to previous authentication state (Handle failure cases) */
  , VERIFY_PREVIOUS_CLIENT_CERTIFICATE
  , VERIFY_PREVIOUS_CLIENT_CERTIFICATE_WAITING_CALLBACK
  , SET_PREVIOUS_ROLE_WHITELIST_FROM_CERTIFICATE

  , AUTHENTICATION_PROCESSING_MAX_STATE
} Dcm_AuthenticationProcessingStateType;

typedef struct STagDcm_AuthenticationConnectionInfoType
{
  uint32 CsmAsyncJobId;

  uint32 ChallengeClientDataLength;
  uint32 ChallengeServerDataLength;
  uint32 LengthOfProofOfOwnershipServer;
  uint32 LengthOfCertificateServer;
  
  /* free length of buffer */
  uint32 BufferFreeLength;

  /* Use a common buffer to store the following data */
  uint8 Buffer[AUTHENTICATION_MAX_DATALENGTH];

  /* The following data are sequentially located in the common buffer */
  uint8 *pChallengeClientData;
  uint8 *pChallengeServerData;
  uint8 *pProofOfOwnerShipServerData;
  uint8 *pCertificateServerData;

  /* to restore the last valid client certificate data */
  uint8 LastValidClientCertData[AUTHENTICATION_MAX_DATALENGTH];
  uint32 LastValidClientCertDataLength;

  Dcm_AuthenticationRoleType Role;

  Crypto_VerifyResultType CsmSignatureVerifyResult;
  Dcm_AuthenticationStateType State;
  Dcm_AuthenticationProcessingStateType AuthenticationProcessingState;

  #if (DCM_AUTHENTICATION_PERSIST_STATE_MODE_RULE == STD_ON)
  boolean blGetPersistedAuthCertPending;

  boolean blSetPersistedAuthCertPending;
  #endif
} Dcm_AuthenticationConnectionInfoType;

typedef P2VAR(Dcm_AuthenticationConnectionInfoType, AUTOMATIC, DCM_APPL_DATA)
  Dcm_AuthenticationConnectionInfoPtrType;

typedef P2CONST(Dcm_AuthenticationConnectionInfoType, AUTOMATIC, DCM_APPL_CONST)
  Dcm_AuthenticationConnectionInfoConstPtrType;

extern VAR(Dcm_AuthenticationConnectionInfoType, DCM_VAR) Dcm_GaaAuthenConnectionInfo
  [DCM_AUTHENTICATION_CONNECTION_NUM];

#if (DCM_AUTHENTICATION_PERSIST_STATE_MODE_RULE == STD_ON)
typedef P2FUNC(void, DCM_CODE, Dcm_GetPersistedAuthenticationStateFunType)(
  uint8 AuthConIdx);

typedef P2FUNC(void, DCM_CODE, Dcm_SetPersistedAuthenticationStateFunType)(
  uint8 AuthConIdx);
#endif

#endif /* (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO) */

#endif /* DCM_AUTHENTICATION_SERVICE == STD_ON */

/*******************************************************************************
**                      Function  Definitions                                 **
*******************************************************************************/
#define DCM_START_SEC_CODE
#include "MemMap.h"

#if (DCM_AUTHENTICATION_SERVICE == STD_ON)
extern FUNC(void, DCM_CODE) Dcm_InitAuthentication(
  Dcm_ConfigConstPtrType pConfig);

#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
#if (DCM_AUTHENTICATION_PERSIST_STATE_MODE_RULE == STD_ON)
extern FUNC(boolean, DCM_CODE) Dcm_IsPersistedAuthenticationStateRestored(void);

extern FUNC(void, DCM_CODE) Dcm_StartRestorePersistedAuthenticationState(void);

extern FUNC(void, DCM_CODE) Dcm_WaitRestorePersistedAuthenticationState(void);

extern FUNC(void, DCM_CODE) Dcm_CancelRestorePersistedAuthenticationState(void);

extern FUNC(void, DCM_CODE) Dcm_StartPersistAuthenticationState(void);

extern FUNC(void, DCM_CODE) Dcm_WaitPersistAuthenticationState(void);

extern FUNC(void, DCM_CODE) Dcm_CancelPersistAuthenticationState(void);
#endif
#endif /* (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO) */

#if ((DCM_AUTHENTICATION_USE_FALLBACK_TIMER == STD_ON) \
  && (0 < DCM_AUTHENTICATION_DEFAULT_SESSION_TIMEOUT))
extern FUNC(void, DCM_CODE) Dcm_UpdateAuthenticationDefaultSessionTimer(void);
#endif

extern FUNC(void, DCM_CODE) Dcm_FallbackToDeauthenticatedState(void);

extern FUNC(boolean, DCM_CODE) Dcm_ValidateServiceAccessRights(
  Dcm_ServiceIdConfigConstPtrType pServiceCfg
  , Dcm_NrcPtrType pErrorCode);

extern FUNC(boolean, DCM_CODE) Dcm_ValidateSubServiceAccessRights(
  Dcm_ServiceIdConfigConstPtrType pServiceCfg
  , Dcm_SubServiceIdConfigConstPtrType pSubServiceCfg
  , Dcm_NrcPtrType pErrorCode);

#if (DCM_MODE_CONDITION == STD_ON)
extern FUNC(boolean, DCM_CODE) Dcm_IsValidCertificateElementCondition(
  Dcm_ModeConditionConfigConstPtrType pModeCondCfg);
#endif

extern FUNC(Std_ReturnType, DCM_CODE) Dcm_DcmAuthentication(
  Dcm_OpStatusType OpStatus
  , Dcm_MsgContextPtrType pMsgContext
  , Dcm_NrcPtrType pErrorCode);

/* public for future use in DSP (some special services) if have configured role */
extern FUNC(boolean, DCM_CODE) Dcm_ValidateAccessRights(
  Dcm_AuthenticationRoleType AssignedRole);

/* public for future use in DSP (some special services) after failed to validate role */
/* @Trace: SWS_Dcm_01525 */
extern FUNC(boolean, DCM_CODE) Dcm_ValidateAccessRightsWithWLDid(
  Dcm_Uint8ConstPtrType pData
  , uint32 DataLen);

/* @Trace: SWS_Dcm_01526 */
extern FUNC(boolean, DCM_CODE) Dcm_ValidateAccessRightsWithWLRid(
  Dcm_Uint8ConstPtrType pData
  , uint32 DataLen);

/* @Trace: SWS_Dcm_01527 */
extern FUNC(boolean, DCM_CODE) Dcm_ValidateAccessRightsWithWLMemorySelection(
  Dcm_Uint8ConstPtrType pData);

extern FUNC(boolean, DCM_CODE) Dcm_IsAuthenticatedConnection(
  uint16 ConnectionId);

extern FUNC(uint8, DCM_CODE) Dcm_GetAuthConnectionIndex(
  uint16 ConnectionId);

extern FUNC(void, DCM_CODE) Dcm_ResetCurrentRoleAndWhiteList(
  uint16 ConnectionId);

extern FUNC(void, DCM_CODE) Dcm_ResetToDeauthenticatedState(
  uint16 ConnectionId);

extern FUNC(boolean, DCM_CODE) Dcm_TransitIntoAuthenticatedState(
  uint16 ConnectionId);

#if (DCM_AUTHENTICATION_CONNECTION_ES_NUM > DCM_ZERO)
extern FUNC(boolean, DCM_CODE) Dcm_SetAuthenticationConnectionESInfo(
  uint16 ConnectionId
  , Dcm_AuthenticationConnectionESInfoConstPtrType pAuthConInfo);

extern FUNC(boolean, DCM_CODE) Dcm_GetAuthenticationConnectionESInfo(
  uint16 ConnectionId
  , Dcm_AuthenticationConnectionESInfoPtrType pAuthConInfo);
#endif

#if (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO)
extern FUNC(boolean, DCM_CODE) Dcm_GetAuthenticationConnectionInfo(
  uint16 ConnectionId
  , Dcm_AuthenticationConnectionInfoPtrType pAuthConInfo);

extern FUNC(boolean, DCM_CODE) Dcm_SetAuthenticationConnectionInfo(
  uint16 ConnectionId
  , Dcm_AuthenticationConnectionInfoConstPtrType pAuthConInfo);
#endif

extern FUNC(void, DCM_CODE) Dcm_Authentication_CancelOperation(void);

#endif

#define DCM_STOP_SEC_CODE
#include "MemMap.h"

#endif

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
