/*******************************************************************************
** (C) 2025 HYUNDAI AUTOEVER Corp.                                            **
** Confidential Proprietary Information. Distribution Limited.                **
** This source code is permitted to be used only in projects contracted       **
** with Hyundai Autoever, and any other use is prohibited.                    **
** If you use it for other purposes or change the source code,                **
** you may take legal responsibility.                                         **
** In this case, There is no warranty and technical support.                  **
**                                                                            **
**  SRC-MODULE: Dcm_Callout_Authentication.h                                  **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR Diagnostic Communication Manager Module               **
**                                                                            **
**  PURPOSE   : This file contains the definitions for UDS services           **
**              implemented by DSP layer of Dcm module                        **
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
#ifndef DCM_CALLOUT_AUTHENTICATION_H
#define DCM_CALLOUT_AUTHENTICATION_H
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Platform_Types.h"
#include "Dcm.h"

#if ((DCM_AUTHENTICATION_SERVICE == STD_ON) \
  && (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO) \
  && (DCM_AUTHENTICATION_PERSIST_STATE_MODE_RULE == STD_ON) \
  && (DCM_AUTHENTICATION_PERSIST_STATE_IN_NVM == STD_OFF))
#include "KeyM.h"
#include "Hsm_HostAPI.h"
#include "SecurityApp_CertManagement.h"
#include "Dcm_Utils.h"
#include "KeyM_Callout.h"
#endif
/*******************************************************************************
**                      Macross                                               **
*******************************************************************************/
#if ((DCM_AUTHENTICATION_SERVICE == STD_ON) \
  && (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO) \
  && (DCM_AUTHENTICATION_PERSIST_STATE_MODE_RULE == STD_ON) \
  && (DCM_AUTHENTICATION_PERSIST_STATE_IN_NVM == STD_OFF))

typedef enum
{
  /* HSM operation */
  DCM_GPAC_STEP_HSM_INIT,
  DCM_GPAC_STEP_HSM_REQUEST_GETCERTSTATE,
  DCM_GPAC_STEP_HSM_WAITRESP_GETCERTSTATE,
  DCM_GPAC_STEP_HSM_REQUEST_READCERT_ROOT,
  DCM_GPAC_STEP_HSM_WAITRESP_READCERT_ROOT,
  DCM_GPAC_STEP_HSM_REQUEST_READCERT_IMA,
  DCM_GPAC_STEP_HSM_WAITRESP_READCERT_IMA,
  DCM_GPAC_STEP_HSM_REQUEST_READCERT_DIAGUNLOCK,
  DCM_GPAC_STEP_HSM_WAITRESP_READCERT_DIAGUNLOCK,

  /* KEYM operation */
  DCM_GPAC_STEP_KEYM_SET_CERTCHAIN,
  DCM_GPAC_STEP_KEYM_REQUEST_VERIFY_CERTCHAIN,
  DCM_GPAC_STEP_KEYM_WAITRESP_VERIFY_CERTCHAIN,

  /* HSM operation */
  DCM_GPAC_STEP_HSM_REQUEST_REMOVECERT_DIAGUNLOCK,
  DCM_GPAC_STEP_HSM_WAITRESP_REMOVECERT_DIAGUNLOCK,

  DCM_GPAC_STEP_END,
  DCM_GPAC_STEP_CANCELED,
  DCM_GPAC_STEP_HSM_JOB_ERROR,
  DCM_GPAC_STEP_HSM_CANCEL_ERROR,
  DCM_GPAC_STEP_KEYM_FAIL_SET_CERTCHAIN,
  DCM_GPAC_STEP_KEYM_FAIL_VERIFY_CERTCHAIN,
  DCM_GPAC_STEP_HSM_NOT_STORED_ALL_CERTS,
  DCM_GPAC_STEP_MAX
} DCM_GET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP;

typedef enum
{
  /* KEYM operation */
  DCM_SPAC_STEP_KEYM_GETCERT_DIAGUNLOCK,

  /* HSM operation */
  DCM_SPAC_STEP_HSM_INIT,
  DCM_SPAC_STEP_HSM_REQUEST_WRITECERT_DIAGUNLOCK,
  DCM_SPAC_STEP_HSM_WAITRESP_WRITECERT_DIAGUNLOCK,

  DCM_SPAC_STEP_END,
  DCM_SPAC_STEP_CANCELED,
  DCM_SPAC_STEP_KEYM_ERROR,
  DCM_SPAC_STEP_HSM_JOB_ERROR,
  DCM_SPAC_STEP_HSM_CANCEL_ERROR,
  DCM_SPAC_STEP_MAX
} DCM_SET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP;

#endif

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/
#if ((DCM_AUTHENTICATION_SERVICE == STD_ON) \
  && (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO) \
  && (DCM_AUTHENTICATION_PERSIST_STATE_MODE_RULE == STD_ON) \
  && (DCM_AUTHENTICATION_PERSIST_STATE_IN_NVM == STD_OFF))

#define DCM_START_SEC_VAR_CLEARED_32
#include "MemMap.h"

extern VAR(uint32, DCM_CALLOUT_VAR) Dcm_CurrentTime;

#define DCM_STOP_SEC_VAR_CLEARED_32
#include "MemMap.h"

#define DCM_START_SEC_VAR_INIT_UNSPECIFIED
#include "MemMap.h"

extern DCM_GET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP Step_GetPAC;
extern DCM_SET_PERSISTED_AUTHENTICATION_CERTIFICATE_STEP Step_SetPAC;

#define DCM_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "MemMap.h"

#endif
/*******************************************************************************
**                      Function Prototypes                                   **
*******************************************************************************/ 
#define DCM_START_SEC_CALLOUT_CODE
#include "MemMap.h"

#if ((DCM_AUTHENTICATION_SERVICE == STD_ON) \
  && (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO) \
  && (DCM_AUTHENTICATION_PERSIST_STATE_MODE_RULE == STD_ON) \
  && (DCM_AUTHENTICATION_PERSIST_STATE_IN_NVM == STD_OFF))

extern FUNC(void, DCM_CALLOUT_CODE) Dcm_SetCurrentTime(
  uint64 Time);

extern FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_GetCurrentTime(
  uint64 *Time);

extern FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_GetPersistedAuthCert(
  Dcm_OpStatusType OpStatus, 
  KeyM_CertificateIdType CertIdRoot,
  KeyM_CertificateIdType CertIdIntermediate,
  KeyM_CertificateIdType CertIdClient);

extern FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_SetPersistedAuthCert(
  Dcm_OpStatusType OpStatus,
  KeyM_CertificateIdType CertIdClient,
  P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, DCM_APPL_DATA) pErrorCode);

#endif

#define DCM_STOP_SEC_CALLOUT_CODE
#include "MemMap.h"

#endif /* DCM_CALLOUT_AUTHENTICATION_H */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
