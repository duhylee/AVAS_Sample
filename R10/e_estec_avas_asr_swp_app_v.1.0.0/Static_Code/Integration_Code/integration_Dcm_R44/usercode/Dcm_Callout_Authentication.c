/*******************************************************************************
**                                                                            **
** (C) 2025 HYUNDAI AUTOEVER Corp.                                            **
** Confidential Proprietary Information. Distribution Limited.                **
** This source code is permitted to be used only in projects contracted       **
** with Hyundai Autoever, and any other use is prohibited.                    **
** If you use it for other purposes or change the source code,                **
** you may take legal responsibility.                                         **
** In this case, There is no warranty and technical support.                  **
**                                                                            **
**  FILE NAME : Dcm_Callout_Authentication.c                                  **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR Diagnostic Communication Manager Module               **
**                                                                            **
**  PURPOSE   : This file contains the callout functions definitions of Dcm   **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: no                                           **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: yes                                       **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date          By              Description                        **
********************************************************************************
** 1.5.0     31-Aug-2025   HW Seo          Refer #CP44STD-2953                **
*******************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Dcm_Callout_Authentication.h"

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/
#if ((DCM_AUTHENTICATION_SERVICE == STD_ON) \
  && (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO) \
  && (DCM_AUTHENTICATION_PERSIST_STATE_MODE_RULE == STD_ON) \
  && (DCM_AUTHENTICATION_PERSIST_STATE_IN_NVM == STD_OFF))

#define DCM_START_SEC_VAR_CLEARED_32
#include "MemMap.h"

VAR(uint32, DCM_CALLOUT_VAR) Dcm_CurrentTime;

#define DCM_STOP_SEC_VAR_CLEARED_32
#include "MemMap.h"

#define DCM_START_SEC_VAR_INIT_UNSPECIFIED
#include "MemMap.h"

DCM_GET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP Step_GetPAC = DCM_GPAC_STEP_HSM_INIT;
DCM_SET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP Step_SetPAC = DCM_SPAC_STEP_KEYM_GETCERT_DIAGUNLOCK;

uint8 CertRoot[ROOT_CERT_MAX_SIZE];
uint8 CertIMA[IMA_CA_CERT_MAX_SIZE];
uint8 CertDiagClient[DIAG_UNLOCK_CERT_MAX_SIZE];
uint8 Signature_DiagUnlock[80];

HSM_SLOT_INFO_t HsmCertStates;
CERT_INFO_t HsmCertInfo_DiagUnlock;

#define DCM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "MemMap.h"

#endif
/*******************************************************************************
**                      Static Functions Declaration                          **
*******************************************************************************/
#define DCM_START_SEC_CALLOUT_CODE
#include "MemMap.h"

#if ((DCM_AUTHENTICATION_SERVICE == STD_ON) \
  && (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO) \
  && (DCM_AUTHENTICATION_PERSIST_STATE_MODE_RULE == STD_ON) \
  && (DCM_AUTHENTICATION_PERSIST_STATE_IN_NVM == STD_OFF))

/* Subfunctions of Xxx_GetPersistedAuthenticationCertificate */
static FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_GPAC_ProcessHSMGetCertStateRequest(
  HSMAPI_OBJ_t *HsmApiObj,
  HSM_SLOT_INFO_t *CertStates,
  DCM_GET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step);

static FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_GPAC_ProcessHSMGetCertStateWaitResponse(
  HSMAPI_OBJ_t *HsmApiObj,
  HSM_SLOT_INFO_t *CertStates,
  DCM_GET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step);

static FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_GPAC_ProcessHSMReadCertRequest(
  HSMAPI_OBJ_t *HsmApiObj,
  HSM_SLOT_INFO_t *CertStates,
  DCM_GET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step);

static FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_GPAC_ProcessHSMReadCertWaitResponse(
  HSMAPI_OBJ_t *HsmApiObj,
  DCM_GET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step);

static FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_GPAC_ProcessKeyMSetCertChain(
  KeyM_CertificateIdType CertIdRoot,
  KeyM_CertificateIdType CertIdIntermediate,
  KeyM_CertificateIdType CertIdClient,
  HSM_SLOT_INFO_t *CertStates,
  DCM_GET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step);

static FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_GPAC_ProcessKeyMVerifyCertChainRequest(
  KeyM_CertificateIdType CertIdClient,
  DCM_GET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step);

static FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_GPAC_ProcessKeyMVerifyCertChainWaitResponse(
  KeyM_CertificateIdType CertIdClient,
  DCM_GET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step);

static FUNC(void, DCM_CALLOUT_CODE) Dcm_GPAC_ProcessError(
  HSM_ERROR_CODE *HsmErrCode,
  HSMAPI_OBJ_t *HsmApiObj,
  DCM_GET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step);

static FUNC(void, DCM_CALLOUT_CODE) Dcm_GPAC_ProcessCancel(
  HSMAPI_OBJ_t *HsmApiObj,
  DCM_GET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step);

/* Subfunctions of Xxx_SetPersistedAuthenticationCertificate */
static FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_SPAC_ProcessKeyMGetCert(
  KeyM_CertificateIdType CertIdClient,
  CERT_INFO_t *HsmCertInfoClient,
  DCM_SET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step);

static FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_SPAC_ProcessHSMWriteCertRequest(
  HSMAPI_OBJ_t *HsmApiObj,
  CERT_INFO_t *HsmCertInfoClient,
  DCM_SET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step);

static FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_SPAC_ProcessHSMWriteCertWaitResponse(
  HSMAPI_OBJ_t *HsmApiObj,
  DCM_SET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step);

static FUNC(void, DCM_CALLOUT_CODE) Dcm_SPAC_ProcessError(
  HSM_ERROR_CODE *HsmErrCode,
  HSMAPI_OBJ_t *HsmApiObj,
  DCM_SET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step);

static FUNC(void, DCM_CALLOUT_CODE) Dcm_SPAC_ProcessCancel(
  HSMAPI_OBJ_t *HsmApiObj,
  DCM_SET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step);

static FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_GPAC_ProcessHSMRemoveCertRequest(
  HSMAPI_OBJ_t *HsmApiObj,
  DCM_GET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step);

static FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_GPAC_ProcessHSMRemoveCertWaitResponse(
  HSMAPI_OBJ_t *HsmApiObj,
  DCM_GET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step);

#endif

#define DCM_STOP_SEC_CALLOUT_CODE
#include "MemMap.h"
/*******************************************************************************
*                       Function Definitions                                  **
*******************************************************************************/
#define DCM_START_SEC_CALLOUT_CODE
#include "MemMap.h"

#if ((DCM_AUTHENTICATION_SERVICE == STD_ON) \
  && (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO) \
  && (DCM_AUTHENTICATION_PERSIST_STATE_MODE_RULE == STD_ON) \
  && (DCM_AUTHENTICATION_PERSIST_STATE_IN_NVM == STD_OFF))

/*******************************************************************************
** Function Name        : Dcm_SetCurrentTime                                  **
**                                                                            **
** Description          : This function set the current time value            **
**                        to verify certificate through KeyM.                 **
**                        In application, user should use this function       **
**                        to set the current time of ECU.                     **
**                        The current time is used for validating the         **
**                        expiration of certificates.                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : Time - current time value.                          **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return Parameters    : void                                                **
**                                                                            **
*******************************************************************************/
FUNC(void, DCM_CALLOUT_CODE) Dcm_SetCurrentTime(
  uint64 Time)
{
  Dcm_CurrentTime = Time;
}

/*******************************************************************************
** Function Name        : Dcm_GetCurrentTime                                  **
**                                                                            **
** Description          : This function retrieves the current time and        **
**                        stores it in the provided pointer.                  **
**                                                                            **
** Sync/Async           : Asynchronous                                        **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : Time      - Pointer to store the current time.      **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return Parameters    : Std_ReturnType                                      **
**                        - E_OK: Request was successful.                     **
**                        - E_NOT_OK: Request was not successful.             **
**                        - DCM_E_PENDING: Request is not yet finished.       **
**                                                                            **
*******************************************************************************/
FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_GetCurrentTime(
  uint64 *Time)
{
  /* If the current time has not been obtained,
   * return DCM_E_PENDING until the current time is obtained.*/
  Std_ReturnType RetVal = DCM_E_PENDING;

  if (DCM_ZERO != Dcm_CurrentTime)
  {
    *Time = Dcm_CurrentTime;
    RetVal = E_OK;
  }

  return RetVal;
}

/*******************************************************************************
** Function Name        : Dcm_GetPersistedAuthCert                            **
**                                                                            **
** Description          : This callout function handles the process of        **
**                        retrieving the client certificate chain from        **
**                        the Hardware Security Module (HSM),                 **
**                        storing it in KeyM, and verifying the certificates  **
**                        of a single DcmDspAuthenticationConnection          **
**                                                                            **
**                        This function operates asynchronously.              **
**                        The function also get the current time from user    **
**                        to validate the certificate expiration period,      **
**                        which is crucial for security operations.           **
**                                                                            **
** Sync/Async           : Asynchronous                                        **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : OpStatus                                            **
**                         - Operation Status                                 **
**                        CertIdRoot                                          **
**                         - Certificate ID for the Root certificate.         **
**                        CertIdIntermediate                                  **
**                         - Certificate ID for the Intermediate certificate. **
**                        CertIdClient                                        **
**                         - Certificate ID for the Client certificate.       **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return Parameters    : Std_ReturnType                                      **
**                        - E_OK: Request was successful.                     **
**                        - E_NOT_OK: Request was not successful.             **
**                        - DCM_E_PENDING: Request is not yet finished.       **
**                                                                            **
*******************************************************************************/
FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_GetPersistedAuthCert(
  Dcm_OpStatusType OpStatus, 
  KeyM_CertificateIdType CertIdRoot,
  KeyM_CertificateIdType CertIdIntermediate,
  KeyM_CertificateIdType CertIdClient)
{
  static HSMAPI_OBJ_t HsmApiObj_GetPAC;
  static HSM_ERROR_CODE HsmErrCode;
  Std_ReturnType RetVal = E_NOT_OK;
  
  if (DCM_INITIAL == OpStatus)
  {
    Step_GetPAC = DCM_GPAC_STEP_HSM_INIT;
    Dcm_MemClear((Dcm_Uint8PtrType)&HsmApiObj_GetPAC, sizeof(HsmApiObj_GetPAC));
    Dcm_MemClear((Dcm_Uint8PtrType)&HsmCertStates, sizeof(HsmCertStates));
    HsmErrCode = HSM_ERR_NOERROR;
  }

  if (DCM_CANCEL != OpStatus)
  {
    switch (Step_GetPAC)
    {
      /* Check if HSM is initialized */
      case DCM_GPAC_STEP_HSM_INIT:
      {
        if (TRUE == HSM_IsDriverInit())
        {
          Step_GetPAC++;
        }
        RetVal = DCM_E_PENDING;
        break;
      }

      /* Check certification slot state of HSM */
      case DCM_GPAC_STEP_HSM_REQUEST_GETCERTSTATE:
      {
        RetVal = Dcm_GPAC_ProcessHSMGetCertStateRequest(
          &HsmApiObj_GetPAC, &HsmCertStates, &Step_GetPAC);
        break;
      }

      case DCM_GPAC_STEP_HSM_WAITRESP_GETCERTSTATE:
      {
        RetVal = Dcm_GPAC_ProcessHSMGetCertStateWaitResponse(
          &HsmApiObj_GetPAC, &HsmCertStates, &Step_GetPAC);
        break;
      }

      /* Load Root-IMA-DiagUnlock certificates from HSM */
      case DCM_GPAC_STEP_HSM_REQUEST_READCERT_ROOT:
      case DCM_GPAC_STEP_HSM_REQUEST_READCERT_IMA:
      case DCM_GPAC_STEP_HSM_REQUEST_READCERT_DIAGUNLOCK:
      {
        RetVal = Dcm_GPAC_ProcessHSMReadCertRequest(
          &HsmApiObj_GetPAC, &HsmCertStates, &Step_GetPAC);
        break;
      }

      case DCM_GPAC_STEP_HSM_WAITRESP_READCERT_ROOT:
      case DCM_GPAC_STEP_HSM_WAITRESP_READCERT_IMA:
      case DCM_GPAC_STEP_HSM_WAITRESP_READCERT_DIAGUNLOCK:
      {
        RetVal = Dcm_GPAC_ProcessHSMReadCertWaitResponse(
          &HsmApiObj_GetPAC, &Step_GetPAC);
        break;
      }

      /* Set Root-IMA-DiagUnlock certificates into KeyM */
      case DCM_GPAC_STEP_KEYM_SET_CERTCHAIN:
      {
        uint64 CurrentTime = DCM_ZERO;

        RetVal = Dcm_GetCurrentTime(&CurrentTime);

        if (E_OK == RetVal)
        {
          /* Set current time to validate certificate period */
          KeyM_User_SetCurrentTime(CurrentTime);

          RetVal = Dcm_GPAC_ProcessKeyMSetCertChain(
            CertIdRoot,
            CertIdIntermediate,
            CertIdClient,
            &HsmCertStates,
            &Step_GetPAC);
        }
        
        break;
      }

      /* @Trace : CS-DIAGAUTH-5_FR-DIAGAUTH-010 */
      /* Verify Root-IMA-DiagUnlock certificates through KeyM */
      case DCM_GPAC_STEP_KEYM_REQUEST_VERIFY_CERTCHAIN:
      {
        RetVal = Dcm_GPAC_ProcessKeyMVerifyCertChainRequest(
          CertIdClient, &Step_GetPAC);
        break;
      }

      /* Wait verification result of Root-IMA-DiagUnlock certificates through KeyM */
      case DCM_GPAC_STEP_KEYM_WAITRESP_VERIFY_CERTCHAIN:
      {
        RetVal = Dcm_GPAC_ProcessKeyMVerifyCertChainWaitResponse(
          CertIdClient, &Step_GetPAC);
        break;
      }

      /* @Trace : CS-DIAGAUTH-5_FR-DIAGAUTH-006 */
      /* If DiagUnlock certificate is expired, Remove DiagUnlock certificate from HSM */
      case DCM_GPAC_STEP_HSM_REQUEST_REMOVECERT_DIAGUNLOCK:
      {
        RetVal = Dcm_GPAC_ProcessHSMRemoveCertRequest(
          &HsmApiObj_GetPAC, &Step_GetPAC);
        break;
      }

      /* Wait response for removing DiagUnlock certificate from HSM */
      case DCM_GPAC_STEP_HSM_WAITRESP_REMOVECERT_DIAGUNLOCK:
      {
        RetVal = Dcm_GPAC_ProcessHSMRemoveCertWaitResponse(
          &HsmApiObj_GetPAC, &Step_GetPAC);
        break;
      }
      
      default:
        break;
    }
    
    if (E_NOT_OK == RetVal)
    {
      Dcm_GPAC_ProcessError(&HsmErrCode, &HsmApiObj_GetPAC, &Step_GetPAC);
    }
  }
  else /* (DCM_CANCEL == OpStatus) */
  {
    Dcm_GPAC_ProcessCancel(&HsmApiObj_GetPAC, &Step_GetPAC);
  }

  return RetVal;
}

/*******************************************************************************
** Function Name        : Dcm_GPAC_ProcessHSMGetCertStateRequest              **
**                                                                            **
** Description          : This function processes an asynchronous request to  **
**                        retrieve the state of certificates stored in a      **
**                        Hardware Security Module (HSM). The request is made **
**                        to the HSM and the result is handled accordingly.   **
**                                                                            **
** Sync/Async           : Asynchronous                                        **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : HsmApiObj     - Pointer to the HSM API object       **
**                        CertStates    - Pointer to the structure that holds **
**                                        certificate state information.      **
**                        Step          - Pointer to the current step of      **
**                                        the certificate retrieval process.  **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return Parameters    : Std_ReturnType                                      **
**                        - E_OK: Request was successful.                     **
**                        - E_NOT_OK: Request was not successful.             **
**                        - DCM_E_PENDING: Request is not yet finished.       **
**                                                                            **
*******************************************************************************/
static FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_GPAC_ProcessHSMGetCertStateRequest(
  HSMAPI_OBJ_t *HsmApiObj,
  HSM_SLOT_INFO_t *CertStates,
  DCM_GET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step)
{
  Std_ReturnType RetVal = E_NOT_OK;
  Std_ReturnType HsmRetVal = E_NOT_OK;

  /* Asynchronous call to retrieve certificate state from the HSM. */
  HsmRetVal = HSM_GetCertState(HsmApiObj, CertStates);

  if (E_OK == HsmRetVal)
  {
    (*Step)++;
    RetVal = DCM_E_PENDING;
  }
  else if (HSM_E_BUSY == HsmRetVal)
  {
    RetVal = DCM_E_PENDING;
  }
  else
  {
    RetVal = E_NOT_OK;
  }

  return RetVal;
}

/*******************************************************************************
** Function Name        : Dcm_GPAC_ProcessHSMGetCertStateWaitResponse         **
**                                                                            **
** Description          : This function waits for a response from the         **
**                        Hardware Security Module (HSM) regarding the state  **
**                        of certificates. It verifies if specific            **
**                        certificates are stored in their respective slots.  **
**                                                                            **
** Sync/Async           : Asynchronous                                        **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : HsmApiObj     - Pointer to the HSM API object       **
**                        CertStates    - Pointer to the structure that holds **
**                                        certificate state information.      **
**                        Step          - Pointer to the current step of      **
**                                        the certificate retrieval process.  **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return Parameters    : Std_ReturnType                                      **
**                        - E_OK: Request was successful.                     **
**                        - E_NOT_OK: Request was not successful.             **
**                        - DCM_E_PENDING: Request is not yet finished.       **
**                                                                            **
*******************************************************************************/

static FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_GPAC_ProcessHSMGetCertStateWaitResponse(
  HSMAPI_OBJ_t *HsmApiObj,
  HSM_SLOT_INFO_t *CertStates,
  DCM_GET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step)
{
  Std_ReturnType RetVal = E_NOT_OK;
  Std_ReturnType HsmRetVal = E_NOT_OK;

  /* Wait for HSM response */
  HsmRetVal = HSM_WaitObjResp(HsmApiObj);

  if (E_OK == HsmRetVal)
  {
    /* Check if the necessary certificates are stored in their slots */
    if ((SLOT_STORED == CertStates->CERT_SLOT.info[ROOT_CERT].slotState)
      && (SLOT_STORED == CertStates->CERT_SLOT.info[IMA_CA_CERT].slotState)
      && (SLOT_STORED == CertStates->CERT_SLOT.info[DIAG_UNLOCK_CERT].slotState))
    {
      /* The process is pending, move to the next step */
      RetVal = DCM_E_PENDING;
      (*Step)++;
    }
    else
    {
      /* Not all required certificates are stored */
      RetVal = E_NOT_OK;
      (*Step) = DCM_GPAC_STEP_HSM_NOT_STORED_ALL_CERTS;
    }
  }
  else if (HSM_E_WAIT == HsmRetVal)
  {
    RetVal = DCM_E_PENDING;
  }
  else
  {
    RetVal = E_NOT_OK;
  }

  return RetVal;
}

/*******************************************************************************
** Function Name        : Dcm_GPAC_ProcessHSMReadCertRequest                  **
**                                                                            **
** Description          : This function initiates a request to read a         **
**                        specific certificate from the Hardware Security     **
**                        Module (HSM) based on the current step. It selects  **
**                        the appropriate certificate type and its size, and  **
**                        passes this information to the HSM for reading.     **
**                                                                            **
** Sync/Async           : Asynchronous                                        **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : HsmApiObj     - Pointer to the HSM API object       **
**                        CertStates    - Pointer to the structure that holds **
**                                        certificate state information.      **
**                        Step          - Pointer to the current step of      **
**                                        the certificate retrieval process.  **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return Parameters    : Std_ReturnType                                      **
**                        - E_OK: Request was successful.                     **
**                        - E_NOT_OK: Request was not successful.             **
**                        - DCM_E_PENDING: Request is not yet finished.       **
**                                                                            **
*******************************************************************************/
static FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_GPAC_ProcessHSMReadCertRequest(
  HSMAPI_OBJ_t *HsmApiObj,
  HSM_SLOT_INFO_t *CertStates,
  DCM_GET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step)
{
  Std_ReturnType RetVal = E_NOT_OK;
  Std_ReturnType HsmRetVal = E_NOT_OK;

  CERT_TYPE_t certType = CERT_TYPE_MAX;
  uint32 certSize = 0u;
  uint8* certData = NULL_PTR;

  /* Determine which certificate to read based on the current step */
  if (DCM_GPAC_STEP_HSM_REQUEST_READCERT_ROOT == *Step)
  {
    certType = ROOT_CERT;
    certSize = CertStates->CERT_SLOT.info[certType].certSize;
    certData = CertRoot;
  }
  else if (DCM_GPAC_STEP_HSM_REQUEST_READCERT_IMA == *Step)
  {
    certType = IMA_CA_CERT;
    certSize = CertStates->CERT_SLOT.info[certType].certSize;
    certData = CertIMA;
  }
  else if (DCM_GPAC_STEP_HSM_REQUEST_READCERT_DIAGUNLOCK == *Step)
  {
    certType = DIAG_UNLOCK_CERT;
    certSize = CertStates->CERT_SLOT.info[certType].certSize;
    certData = CertDiagClient;
  }
  else
  {
    /* No case: invalid step, no operation performed */
  }

  /* Asynchronous call to read the specified certificate from HSM. */
  HsmRetVal = HSM_CertRead(HsmApiObj, certType, certSize, certData);

  if (E_OK == HsmRetVal)
  {
    RetVal = DCM_E_PENDING;
    (*Step)++;
  }
  else if (HSM_E_BUSY == HsmRetVal)
  {
    RetVal = DCM_E_PENDING;
  }
  else
  {
    RetVal = E_NOT_OK;
  }

  return RetVal;
}

/*******************************************************************************
** Function Name        : Dcm_GPAC_ProcessHSMReadCertWaitResponse             **
**                                                                            **
** Description          : This function waits for a response from the         **
**                        Hardware Security Module (HSM) after initiating a   **
**                        request to read a certificate. It checks the status ** 
**                        of the read operation and updates the processing    **
**                        step accordingly.                                   **
**                                                                            **
** Sync/Async           : Asynchronous                                        **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : HsmApiObj     - Pointer to the HSM API object       **
**                        Step          - Pointer to the current step of      **
**                                        the certificate retrieval process.  **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return Parameters    : Std_ReturnType                                      **
**                        - E_OK: Request was successful.                     **
**                        - E_NOT_OK: Request was not successful.             **
**                        - DCM_E_PENDING: Request is not yet finished.       **
**                                                                            **
*******************************************************************************/
static FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_GPAC_ProcessHSMReadCertWaitResponse(
  HSMAPI_OBJ_t *HsmApiObj,
  DCM_GET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step)
{
  Std_ReturnType RetVal = E_NOT_OK;
  Std_ReturnType HsmRetVal = E_NOT_OK;

  /* Wait for HSM response */
  HsmRetVal = HSM_WaitObjResp(HsmApiObj);

  if (E_OK == HsmRetVal)
  {
    RetVal = DCM_E_PENDING;
    (*Step)++;
  }
  else if (HSM_E_WAIT == HsmRetVal)
  {
    RetVal = DCM_E_PENDING;
  }
  else
  {
    RetVal = E_NOT_OK;
  }

  return RetVal;
}

/*******************************************************************************
** Function Name        : Dcm_GPAC_ProcessKeyMSetCertChain                    **
**                                                                            **
** Description          : This function sets the Root, Intermediate, and      **
**                        Client certificates in the KeyM                     **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : CertIdRoot                                          **
**                         - Certificate ID for the Root certificate.         **
**                        CertIdIntermediate                                  **
**                         - Certificate ID for the Intermediate certificate. **
**                        CertIdClient                                        **
**                         - Certificate ID for the Client certificate.       **
**                                                                            **
** InOut Parameters     : CertStates  - Pointer to the structure holding      **
**                                      certificate state information.        **
**                        Step        - Pointer to the current step of        **
**                                      the certificate retrieval process.    **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return Parameters    : Std_ReturnType                                      **
**                        - E_OK: Request was successful.                     **
**                        - E_NOT_OK: Request was not successful.             **
**                        - DCM_E_PENDING: Request is not yet finished.       **
**                                                                            **
*******************************************************************************/
static FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_GPAC_ProcessKeyMSetCertChain(
  KeyM_CertificateIdType CertIdRoot,
  KeyM_CertificateIdType CertIdIntermediate,
  KeyM_CertificateIdType CertIdClient,
  HSM_SLOT_INFO_t *CertStates,
  DCM_GET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step)
{
  Std_ReturnType RetVal = E_NOT_OK;
  Std_ReturnType KeyMRetVal = E_NOT_OK;

  /* Set Root-IMA-DiagUnlock certificates into KeyM */
  KeyM_CertDataType CertDataRoot;

  CertDataRoot.certDataLength = CertStates->CERT_SLOT.info[ROOT_CERT].certSize;
  CertDataRoot.certData = &CertRoot[0u];

  /* Set Root certificate into KeyM */
  KeyMRetVal = KeyM_SetCertificate(CertIdRoot, &CertDataRoot);
  if (E_OK == KeyMRetVal)
  {
    KeyM_CertDataType CertDataIMA;

    CertDataIMA.certDataLength = CertStates->CERT_SLOT.info[IMA_CA_CERT].certSize;
    CertDataIMA.certData = &CertIMA[0u];

    /* Set IMA certificate into KeyM */
    KeyMRetVal = KeyM_SetCertificate(CertIdIntermediate, &CertDataIMA);
    if (E_OK == KeyMRetVal)
    {
      KeyM_CertDataType CertDataDiagClient;

      CertDataDiagClient.certDataLength = CertStates->CERT_SLOT.info[DIAG_UNLOCK_CERT].certSize;
      CertDataDiagClient.certData = &CertDiagClient[0u];

      /* Set DiagUnlock certificate into KeyM */
      KeyMRetVal = KeyM_SetCertificate(CertIdClient, &CertDataDiagClient);
    }
  }
  
  if (E_OK == KeyMRetVal)
  {
    RetVal = DCM_E_PENDING;
    (*Step)++;
  }
  else
  {
    RetVal = E_NOT_OK;
  }

  return RetVal;
}

/*******************************************************************************
** Function Name        : Dcm_GPAC_ProcessKeyMVerifyCertChainRequest          **
**                                                                            **
** Description          : This function processes the request to verify the   **
**                        certificate chain consisting of the root, IMA, and  **
**                        Diagnostic Unlock certificates. It requests the     **
**                        verification of the certificate chain.              **
**                                                                            **
** Sync/Async           : Asynchronous                                        **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : CertIdClient                                        **
**                         - Certificate ID for the Client certificate.       **
**                                                                            **
** InOut Parameters     : Step        - Pointer to the current step of        **
**                                      the certificate retrieval process.    **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return Parameters    : Std_ReturnType                                      **
**                        - E_OK: Request was successful.                     **
**                        - E_NOT_OK: Request was not successful.             **
**                        - DCM_E_PENDING: Request is not yet finished.       **
**                                                                            **
*******************************************************************************/
static FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_GPAC_ProcessKeyMVerifyCertChainRequest(
  KeyM_CertificateIdType CertIdClient,
  DCM_GET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step)
{
  Std_ReturnType RetVal = E_NOT_OK;
  Std_ReturnType KeyMRetVal = E_NOT_OK;
  
  KeyMRetVal = KeyM_VerifyCertificate(CertIdClient);

  if (E_OK == KeyMRetVal)
  {
    RetVal = DCM_E_PENDING;
    (*Step)++;
  }
  else if (KEYM_E_BUSY == KeyMRetVal)
  {
    RetVal = DCM_E_PENDING;
  }
  else
  {
    RetVal = E_NOT_OK;
  }

  return RetVal;
}

/*******************************************************************************
** Function Name        : Dcm_GPAC_ProcessKeyMVerifyCertChainWaitResponse     **
**                                                                            **
** Description          : This function waits for the response regarding the  **
**                        status of the Diagnostic Unlock certificate from    **
**                        KeyM. It checks the validity of the                 **
**                        certificate and updates the processing step.        **
**                                                                            **
** Sync/Async           : Asynchronous                                        **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : CertIdClient                                        **
**                        - Certificate ID for the Client certificate.        **
**                                                                            **
** InOut Parameters     : Step        - Pointer to the current step of the    **
**                                      certificate processing workflow.      **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return Parameters    : Std_ReturnType                                      **
**                        - E_OK: Request was successful.                     **
**                        - E_NOT_OK: Request was not successful.             **
**                        - DCM_E_PENDING: Request is not yet finished.       **
**                                                                            **
*******************************************************************************/
static FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_GPAC_ProcessKeyMVerifyCertChainWaitResponse(
  KeyM_CertificateIdType CertIdClient,
  DCM_GET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step)
{
  Std_ReturnType RetVal = E_NOT_OK;
  Std_ReturnType KeyMRetVal = E_NOT_OK;
  KeyM_CertificateStatusType CertStatus = KEYM_CERTIFICATE_INVALID;

  /* Get status of Diag_Unlock certificate through KeyM */
  KeyMRetVal = KeyM_CertGetStatus(CertIdClient, &CertStatus);

  if (E_OK == KeyMRetVal)
  {
    if (KEYM_CERTIFICATE_VALID == CertStatus)
    {
      /* Certificate is valid */
      *Step = DCM_GPAC_STEP_END;
      RetVal = E_OK;
    }
    else if ((KEYM_CERTIFICATE_NOT_PARSED == CertStatus)
      || (KEYM_CERTIFICATE_PARSED_NOT_VALIDATED == CertStatus))
    {
      /* Certificate parsing or validation is pending */
      RetVal = DCM_E_PENDING;
    }
    else if (KEYM_E_CERTIFICATE_VALIDITY_PERIOD_FAIL == CertStatus)
    {
      /* Certificate validity period has failed */
      *Step = DCM_GPAC_STEP_HSM_REQUEST_REMOVECERT_DIAGUNLOCK;
      RetVal = DCM_E_PENDING;
    }
    else
    {
      /* Certificate is not valid */
      RetVal = E_NOT_OK;
    }
  }

  return RetVal;
}

/*******************************************************************************
** Function Name        : Dcm_GPAC_ProcessHSMRemoveCertRequest                **
**                                                                            **
** Description          : This function handles the request to remove a       **
**                        certificate from the Hardware Security Module (HSM).**
**                                                                            **
**                                                                            **
** Sync/Async           : Asynchronous                                        **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : HsmApiObj                                           **
**                        - Pointer to the HSM API object.                    **
**                        HsmCertInfoClient                                   **
**                        - Pointer to the structure holding certificate      **
**                          information for the client.                       **
**                        Step                                                **
**                        - Pointer to the current step of the processing     **
**                          workflow.                                         **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return Parameters    : Std_ReturnType                                      **
**                        - E_OK: Request was successful.                     **
**                        - E_NOT_OK: Request was not successful.             **
**                        - DCM_E_PENDING: Request is not yet finished.       **
**                                                                            **
*******************************************************************************/
static FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_GPAC_ProcessHSMRemoveCertRequest(
  HSMAPI_OBJ_t *HsmApiObj,
  DCM_GET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step)
{
  Std_ReturnType RetVal = E_NOT_OK;
  Std_ReturnType HsmRetVal = E_NOT_OK;

  /* Asynchronous call */
  HsmRetVal = HSM_CertRemove(HsmApiObj, DIAG_UNLOCK_CERT);

  if (E_OK == HsmRetVal)
  {
    RetVal = DCM_E_PENDING;
    (*Step)++;
  }
  else if (HSM_E_BUSY == HsmRetVal)
  {
    RetVal = DCM_E_PENDING;
  }
  else
  {
    RetVal = E_NOT_OK;
  }

  return RetVal;
}

/*******************************************************************************
** Function Name        : Dcm_GPAC_ProcessHSMRemoveCertWaitResponse           **
**                                                                            **
** Description          : This function waits for a response from the         **
**                        Hardware Security Module (HSM) after initiating a   **
**                        request to remove a certificate. It checks the      **
**                        status of the remove operation and updates the      **
**                        processing step accordingly.                        **
**                                                                            **
** Sync/Async           : Asynchronous                                        **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : HsmApiObj                                           **
**                        - Pointer to the HSM API object.                    **
**                        Step                                                **
**                        - Pointer to the current step of the processing     **
**                          workflow.                                         **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return Parameters    : Std_ReturnType                                      **
**                        - E_OK: Request was successful.                     **
**                        - E_NOT_OK: Request was not successful.             **
**                        - DCM_E_PENDING: Request is not yet finished.       **
**                                                                            **
*******************************************************************************/
static FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_GPAC_ProcessHSMRemoveCertWaitResponse(
  HSMAPI_OBJ_t *HsmApiObj,
  DCM_GET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step)
{
  Std_ReturnType RetVal = E_NOT_OK;
  Std_ReturnType HsmRetVal = E_NOT_OK;

  /* Wait for HSM response */
  HsmRetVal = HSM_WaitObjResp(HsmApiObj);

  if (E_OK == HsmRetVal)
  {
    RetVal = E_OK;
    (*Step)++;
  }
  else if (HSM_E_WAIT == HsmRetVal)
  {
    RetVal = DCM_E_PENDING;
  }
  else
  {
    RetVal = E_NOT_OK;
  }

  return RetVal;
}

/*******************************************************************************
** Function Name        : Dcm_GPAC_ProcessError                               **
**                                                                            **
** Description          : This function handles errors that occur during      **
**                        the processing of requests to get authentication    **
**                        certificates.                                       **
**                        It updates the HSM error code and the current       **
**                        processing step based on the error conditions.      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : HsmApiObj     - Pointer to the HSM API object       **
**                                                                            **
** InOut Parameters     : Step          - Pointer to the current step of      **
**                                        the certificate retrieval process.  **
**                                                                            **
** Output Parameters    : HsmErrCode    - Pointer to store the HSM error code **
**                                                                            **
** Return Parameters    : Void                                                **
**                                                                            **
*******************************************************************************/
static FUNC(void, DCM_CALLOUT_CODE) Dcm_GPAC_ProcessError(
  HSM_ERROR_CODE *HsmErrCode,
  HSMAPI_OBJ_t *HsmApiObj,
  DCM_GET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step)
{
  if ((DCM_GPAC_STEP_HSM_REQUEST_GETCERTSTATE <= *Step)
    && (DCM_GPAC_STEP_HSM_WAITRESP_READCERT_DIAGUNLOCK >= *Step))
  {
    /* Get the last HSM error code */
    *HsmErrCode = (HSM_ERROR_CODE)HSM_GetLastErrorCode();

    /* Attempt to cancel the current HSM job */
    if (E_OK != HSM_CancelJob((HsmApiObj->apiCtx).jobId))
    {
      *Step = DCM_GPAC_STEP_HSM_CANCEL_ERROR;
    }
    else
    {
      *Step = DCM_GPAC_STEP_HSM_JOB_ERROR;
    }
  }
  else if (DCM_GPAC_STEP_KEYM_SET_CERTCHAIN == *Step)
  {
    *Step = DCM_GPAC_STEP_KEYM_FAIL_SET_CERTCHAIN;
  }
  else if ((DCM_GPAC_STEP_KEYM_REQUEST_VERIFY_CERTCHAIN == *Step)
    || (DCM_GPAC_STEP_KEYM_WAITRESP_VERIFY_CERTCHAIN == *Step))
  {
    *Step = DCM_GPAC_STEP_KEYM_FAIL_VERIFY_CERTCHAIN;
  }
  else
  {
    /* Do nothing */
  }
}

/*******************************************************************************
** Function Name        : Dcm_GPAC_ProcessCancel                              **
**                                                                            **
** Description          : This function cancels the current HSM job during    **
**                        the processing of requests to get authentication    **
**                        certificates.                                       **
**                        It updates the current processing step accordingly. **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : HsmApiObj     - Pointer to the HSM API object       **
**                                                                            **
** InOut Parameters     : Step          - Pointer to the current step of      **
**                                        the certificate retrieval process.  **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return Parameters    : Void                                                **
**                                                                            **
*******************************************************************************/
static FUNC(void, DCM_CALLOUT_CODE) Dcm_GPAC_ProcessCancel(
  HSMAPI_OBJ_t *HsmApiObj,
  DCM_GET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step)
{
  if ((DCM_GPAC_STEP_HSM_REQUEST_GETCERTSTATE <= *Step)
    && (DCM_GPAC_STEP_HSM_WAITRESP_READCERT_DIAGUNLOCK >= *Step))
  {
    /* Attempt to cancel the current HSM job */
    if (E_OK != HSM_CancelJob((HsmApiObj->apiCtx).jobId))
    {
      *Step = DCM_GPAC_STEP_HSM_CANCEL_ERROR;
    }
    else
    {
      *Step = DCM_GPAC_STEP_CANCELED;
    }
  }
  else
  {
    *Step = DCM_GPAC_STEP_CANCELED;
  }
}

/*******************************************************************************
** Function Name        : Dcm_SetPersistedAuthCert                            **
**                                                                            **
** Description          : This callout function retrieves the client          **
**                        certificate from KeyM and stores                    **
**                        it in the Hardware Security Module (HSM)            **
**                        of a single DcmDspAuthenticationConnection          **
**                                                                            **
** Sync/Async           : Asynchronous                                        **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : OpStatus, CertIdClient                              **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : pErrorCode                                          **
**                                                                            **
** Return Parameters    : Std_ReturnType                                      **
**                        - E_OK: Request was successful.                     **
**                        - E_NOT_OK: Request was not successful.             **
**                        - DCM_E_PENDING: Request is not yet finished.       **
**                                                                            **
*******************************************************************************/
FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_SetPersistedAuthCert(
  Dcm_OpStatusType OpStatus,
  KeyM_CertificateIdType CertIdClient,
  P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, DCM_APPL_DATA) pErrorCode)
{
  static HSMAPI_OBJ_t HsmApiObj_SetPAC;
  static HSM_ERROR_CODE HsmErrCode;
  Std_ReturnType RetVal = E_NOT_OK;

  if (DCM_INITIAL == OpStatus)
  {
    Step_SetPAC = DCM_SPAC_STEP_KEYM_GETCERT_DIAGUNLOCK;
    Dcm_MemClear((Dcm_Uint8PtrType)&HsmApiObj_SetPAC, sizeof(HsmApiObj_SetPAC));
    Dcm_MemClear((Dcm_Uint8PtrType)&HsmCertInfo_DiagUnlock, sizeof(HsmCertInfo_DiagUnlock));
    HsmErrCode = HSM_ERR_NOERROR;
  }

  if (DCM_CANCEL != OpStatus)
  {
    switch (Step_SetPAC)
    {
      case DCM_SPAC_STEP_KEYM_GETCERT_DIAGUNLOCK:
      {
        RetVal = Dcm_SPAC_ProcessKeyMGetCert(
          CertIdClient, &HsmCertInfo_DiagUnlock, &Step_SetPAC);
        break;
      }

      case DCM_SPAC_STEP_HSM_INIT:
      {
        if (TRUE == HSM_IsDriverInit())
        {
          Step_SetPAC++;
        }
        RetVal = DCM_E_PENDING;
        break;
      }

      case DCM_SPAC_STEP_HSM_REQUEST_WRITECERT_DIAGUNLOCK:
      {
        RetVal = Dcm_SPAC_ProcessHSMWriteCertRequest(
          &HsmApiObj_SetPAC, &HsmCertInfo_DiagUnlock, &Step_SetPAC);
        break;
      }

      case DCM_SPAC_STEP_HSM_WAITRESP_WRITECERT_DIAGUNLOCK:
      {
        RetVal = Dcm_SPAC_ProcessHSMWriteCertWaitResponse(
          &HsmApiObj_SetPAC, &Step_SetPAC);
        break;
      }

      default:
      {
        break;
      }
    }

    if (E_NOT_OK == RetVal)
    {
      Dcm_SPAC_ProcessError(
        &HsmErrCode, &HsmApiObj_SetPAC, &Step_SetPAC);

      *pErrorCode = DCM_E_CONDITIONSNOTCORRECT;
    }

  }
  else /* (DCM_CANCEL == OpStatus) */
  {
    Dcm_SPAC_ProcessCancel(
      &HsmApiObj_SetPAC, &Step_SetPAC);
  }

  return RetVal;
}

/*******************************************************************************
** Function Name        : Dcm_SPAC_ProcessKeyMGetCert                         **
**                                                                            **
** Description          : This function retrieves the client certificate      **
**                        from the KeyM.                                      ** 
**                        It updates the provided certificate                 **
**                        information structure and processing step.          **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : CertIdClient                                        **
**                        - Certificate ID for the Client certificate.        **
**                                                                            **
** InOut Parameters     : HsmCertInfoClient - Pointer to the structure        **
**                                            holding certificate information **
**                                            to be updated.                  **
**                        Step              - Pointer to the current step     **
**                                            of the processing workflow      **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return Parameters    : Std_ReturnType                                      **
**                        - E_OK: Request was successful.                     **
**                        - E_NOT_OK: Request was not successful.             **
**                        - DCM_E_PENDING: Request is not yet finished.       **
**                                                                            **
*******************************************************************************/
static FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_SPAC_ProcessKeyMGetCert(
  KeyM_CertificateIdType CertIdClient,
  CERT_INFO_t *HsmCertInfoClient,
  DCM_SET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step)
{
  Std_ReturnType RetVal = E_NOT_OK;
  Std_ReturnType KeyMRetVal = E_NOT_OK;
  KeyM_CertDataType CertDataClient;

  CertDataClient.certDataLength = (unsigned long)HSM_CERT_MAX_SIZE;
  CertDataClient.certData = (KeyM_VoidPtr)CertDiagClient;

  /* Get client certificate from KeyM */
  KeyMRetVal = KeyM_GetCertificate(CertIdClient, &CertDataClient);

  /* DeAuthenticated -> Authenticated or Authenticated -> Authenticated */
  if (E_OK == KeyMRetVal)
  {
    Dcm_MemCopy(
      (uint8 *)HsmCertInfoClient->cert,
      (const uint8 *)CertDataClient.certData,
      (uint32)CertDataClient.certDataLength);

    HsmCertInfoClient->certSize = CertDataClient.certDataLength;
    HsmCertInfoClient->certType = DIAG_UNLOCK_CERT;
    HsmCertInfoClient->pSign = &Signature_DiagUnlock[0u];

    /* Get signature value and publicKey offset of ClientCert */
    KeyMRetVal = KeyM_GetSigAndPK(
      CertIdClient,
      HsmCertInfoClient->pSign,
      &(HsmCertInfoClient->pubKeyOffset));
    
    if (E_OK == KeyMRetVal)
    {
      RetVal = DCM_E_PENDING;
      (*Step)++;
    }
  }
  /* Authenitcated -> DeAuthenticated */
  else if (KEYM_E_KEY_CERT_EMPTY == KeyMRetVal)
  {
    HsmCertInfoClient->certSize = 0;
    HsmCertInfoClient->certType = DIAG_UNLOCK_CERT;

    RetVal = DCM_E_PENDING;
    (*Step)++;
  }
  else
  {
    RetVal = E_NOT_OK;
  }

  return RetVal;
}

/*******************************************************************************
** Function Name        : Dcm_SPAC_ProcessHSMWriteCertRequest                 **
**                                                                            **
** Description          : This function handles the request to write a        **
**                        certificate to the Hardware Security Module (HSM).  **
**                        It either stores the certificate if its size is     **
**                        greater than zero, or removes the certificate if    **
**                        its size is zero.                                   **
**                                                                            **
** Sync/Async           : Asynchronous                                        **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : HsmApiObj                                           **
**                        - Pointer to the HSM API object.                    **
**                        HsmCertInfoClient                                   **
**                        - Pointer to the structure holding certificate      **
**                          information for the client.                       **
**                        Step                                                **
**                        - Pointer to the current step of the processing     **
**                          workflow.                                         **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return Parameters    : Std_ReturnType                                      **
**                        - E_OK: Request was successful.                     **
**                        - E_NOT_OK: Request was not successful.             **
**                        - DCM_E_PENDING: Request is not yet finished.       **
**                                                                            **
*******************************************************************************/
static FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_SPAC_ProcessHSMWriteCertRequest(
  HSMAPI_OBJ_t *HsmApiObj,
  CERT_INFO_t *HsmCertInfoClient,
  DCM_SET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step)
{
  Std_ReturnType RetVal = E_NOT_OK;
  Std_ReturnType HsmRetVal = E_NOT_OK;

  /* If ceritifcate size is not 0, then store the certificate into HSM */
  if (0u != HsmCertInfoClient->certSize)
  {
    /* Asynchronous call */
    HsmRetVal = HSM_CertStore(HsmApiObj, HsmCertInfoClient);
  }
  /* If ceritifcate size is 0, then remove the certificate from HSM */
  else
  {
    /* Asynchronous call */
    HsmRetVal = HSM_CertRemove(HsmApiObj, DIAG_UNLOCK_CERT);
  }

  if (E_OK == HsmRetVal)
  {
    RetVal = DCM_E_PENDING;
    (*Step)++;
  }
  else if (HSM_E_BUSY == HsmRetVal)
  {
    RetVal = DCM_E_PENDING;
  }
  else
  {
    RetVal = E_NOT_OK;
  }

  return RetVal;
}

/*******************************************************************************
** Function Name        : Dcm_SPAC_ProcessHSMWriteCertWaitResponse            **
**                                                                            **
** Description          : This function waits for a response from the         **
**                        Hardware Security Module (HSM) after initiating a   **
**                        request to write a certificate. It checks the       **
**                        status of the write operation and updates the       **
**                        processing step accordingly.                        **
**                                                                            **
** Sync/Async           : Asynchronous                                        **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut Parameters     : HsmApiObj                                           **
**                        - Pointer to the HSM API object.                    **
**                        Step                                                **
**                        - Pointer to the current step of the processing     **
**                          workflow.                                         **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return Parameters    : Std_ReturnType                                      **
**                        - E_OK: Request was successful.                     **
**                        - E_NOT_OK: Request was not successful.             **
**                        - DCM_E_PENDING: Request is not yet finished.       **
**                                                                            **
*******************************************************************************/
static FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_SPAC_ProcessHSMWriteCertWaitResponse(
  HSMAPI_OBJ_t *HsmApiObj,
  DCM_SET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step)
{
  Std_ReturnType RetVal = E_NOT_OK;
  Std_ReturnType HsmRetVal = E_NOT_OK;

  /* Wait for HSM response */
  HsmRetVal = HSM_WaitObjResp(HsmApiObj);

  if (E_OK == HsmRetVal)
  {
    RetVal = E_OK;
    (*Step)++;
  }
  else if (HSM_E_WAIT == HsmRetVal)
  {
    RetVal = DCM_E_PENDING;
  }
  else
  {
    RetVal = E_NOT_OK;
  }

  return RetVal;
}

/*******************************************************************************
** Function Name        : Dcm_SPAC_ProcessError                               **
**                                                                            **
** Description          : This function handles errors that occur during      **
**                        the processing of certificate write requests. It    **
**                        updates the HSM error code and the current          **
**                        processing step based on the error conditions.      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : HsmApiObj     - Pointer to the HSM API object       **
**                                                                            **
** InOut Parameters     : Step          - Pointer to the current step of      **
**                                        the processing workflow             **
**                                                                            **
** Output Parameters    : HsmErrCode    - Pointer to store the HSM error code **
**                                                                            **
** Return Parameters    : Void                                                **
**                                                                            **
*******************************************************************************/
static FUNC(void, DCM_CALLOUT_CODE) Dcm_SPAC_ProcessError(
  HSM_ERROR_CODE *HsmErrCode,
  HSMAPI_OBJ_t *HsmApiObj,
  DCM_SET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step)
{
  if ((DCM_SPAC_STEP_HSM_REQUEST_WRITECERT_DIAGUNLOCK == *Step)
    || (DCM_SPAC_STEP_HSM_WAITRESP_WRITECERT_DIAGUNLOCK == *Step))
  {
    /* Get the last HSM error code */
    *HsmErrCode = (HSM_ERROR_CODE)HSM_GetLastErrorCode();

    /* Attempt to cancel the current HSM job */
    if (E_OK != HSM_CancelJob((HsmApiObj->apiCtx).jobId))
    {
      *Step = DCM_SPAC_STEP_HSM_CANCEL_ERROR;
    }
    else
    {
      *Step = DCM_SPAC_STEP_HSM_JOB_ERROR;
    }
  }
  else
  {
    *Step = DCM_SPAC_STEP_KEYM_ERROR;
  }
}

/*******************************************************************************
** Function Name        : Dcm_SPAC_ProcessCancel                              **
**                                                                            **
** Description          : This function cancels the current HSM job during    **
**                        the processing of certificate write requests. It    **
**                        updates the current processing step accordingly.    **
**                                                                            **
** Sync/Async           : This function operates synchronously.               **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : HsmApiObj     - Pointer to the HSM API object       **
**                                                                            **
** InOut Parameters     : Step          - Pointer to the current step of      **
**                                        the processing workflow             **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return Parameters    : Void                                                **
**                                                                            **
*******************************************************************************/
static FUNC(void, DCM_CALLOUT_CODE) Dcm_SPAC_ProcessCancel(
  HSMAPI_OBJ_t *HsmApiObj,
  DCM_SET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP *Step)
{
  if ((DCM_SPAC_STEP_HSM_REQUEST_WRITECERT_DIAGUNLOCK == *Step)
    || (DCM_SPAC_STEP_HSM_WAITRESP_WRITECERT_DIAGUNLOCK == *Step))
  {
    /* Attempt to cancel the current HSM job */
    if (E_OK != HSM_CancelJob((HsmApiObj->apiCtx).jobId))
    {
      *Step = DCM_SPAC_STEP_HSM_CANCEL_ERROR;
    }
    else
    {
	    *Step = DCM_SPAC_STEP_CANCELED;
    }
  }
  else
  {
    *Step = DCM_SPAC_STEP_CANCELED;
  }
}
#endif

#define DCM_STOP_SEC_CALLOUT_CODE
#include "MemMap.h"

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
