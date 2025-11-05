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
**  SRC-MODULE: Dcm_Csm.h                                                     **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR Diagnostic Communication Manager Module               **
**                                                                            **
**  PURPOSE   : C header for Dcm_Csm                                          **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: no                                           **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date          By             Description                         **
********************************************************************************
** 0.0.1     17-Apr-2020   HueKM          Initial version                     **
** 0.0.2     16-Aug-2020   LanhLT         Changes made as per #14836          **
** 0.0.3     13-Oct-2020   LanhLT         Changes made as per #15766          **
** 2.1.0     31-Aug-2025   HW Seo         Refer #CP44STD-2933                 **
*******************************************************************************/

#ifndef DCM_CSM_H
#define DCM_CSM_H

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#if ((DCM_AUTHENTICATION_SERVICE == STD_ON) \
  && (DCM_AUTHENTICATION_CONNECTION_NUM > DCM_ZERO))
#define DCM_START_SEC_CODE
#include "MemMap.h"

/* Dcm_CsmAsyncJobFinished syntax of SWS_Dcm R4.4.0 is inconsistent with
 * Csm_ApplicationCallbackNotification syntax of SWS_Csm R4.4.0.
 * To minimize changes in other modules, Dcm follows the syntax of the Csm R4.4.0. */
extern FUNC(void, DCM_CODE) Dcm_CsmAsyncJobFinished(
  const uint32 jobID, Csm_ResultType result);

#define DCM_STOP_SEC_CODE
#include "MemMap.h"
#endif /*DCM_AUTHENTICATION_SERVICE == STD_ON*/

#endif

/*******************************************************************************
**                                End of File                                 **
*******************************************************************************/
