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
**  SRC-MODULE: Dcm_Callout_User_Fixed.c                                      **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR Diagnostic Communication Manager Module               **
**                                                                            **
**  PURPOSE   : This file contains the API definitions for Dsl layer of Dcm,  **
**              Initialization and scheduler functions of Dcm module          **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: no                                           **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date          By              Description                        **
********************************************************************************
** 1.0.2   15-07-2022    LanhLT            Change as per #36622               **
**                                                                            **
** 1.0.0   27-Oct-2021    K.H Kim          Initial Version                    **
** 1.1.0   10-Nov-2023    DH Kwak          Refer #CP44-3288                   **
** 1.3.0   31-Dec-2023    DH Kwak          Refer #CP44-3142                   **
** 1.4.1   24-Dec-2024    JW Jeong         Refer #CP44-15265                  **
** 1.4.3   31-Jul-2025    JH Lee           Refer #CP44STD-6011                **
*******************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/

#include "Dcm_Version.h"
#include "Dcm_Cfg.h"
#if (DCM_VERSION_AR_RELEASE_MINOR_VERSION == 4)
#include "Dcm_Externals.h"
#include "Dcm_Utils.h"
#else /*For DCM_VERSION_AR_RELEASE_MINOR_VERSION == 0*/
#include "Dcm_CallOuts.h"
#endif
/* Use the FBL provided by AUTRON (Do not modify, if you use AUTRON FBL) */
#if (DCM_AUTRON_FBL_USED == STD_ON)
#include "Dcm_Callout_Fixed.h"
#include "Fbl_Stub.h"

/*******************************************************************************
**                      Dcm_Internal_GetProgCondition()                       **
*******************************************************************************/
#define DCM_START_SEC_CALLOUT_CODE
#include "MemMap.h"
FUNC(Dcm_EcuStartModeType, DCM_CALLOUT_CODE) Dcm_Internal_GetProgConditions
  (P2VAR(Dcm_ProgConditionsType, AUTOMATIC,DCM_APPL_DATA) ProgConditions)
{
  Dcm_EcuStartModeType StartMode = DCM_COLD_START;
  P2VAR(Dcm_McuDepProgConditionsType, AUTOMATIC,DCM_APPL_DATA)
  bcore_ProgConditions = (Dcm_McuDepProgConditionsType*)bcore_GetProgConditions();

  /* ApplUpdated is cleared in the Dcm_Init() */
  ProgConditions->ApplUpdated = bcore_ProgConditions->ApplUpdated;
  /* ResponseRequired is cleared in the Dcm_MainFunction() */
  ProgConditions->ResponseRequired = bcore_ProgConditions->ResponseRequired;

  #if (DCM_VERSION_AR_RELEASE_MINOR_VERSION == 4)
  if(DCM_TRUE == bcore_ProgConditions->ReprogramingRequest)
  {
    /* FBL -> RTSW, Reset the security level from Programing session to Default session. */
    ProgConditions->SecurityLevel       = bcore_ProgConditions->SecurityLevel;
    StartMode = DCM_WARM_START;
  }
  else
  {
    /* FBL -> RTSW, Reset the security level from Programing session to Default session. */
    ProgConditions->SecurityLevel       = (uint8)0x00;
    if(DCM_TRUE == bcore_ProgConditions->ResponseRequired)
    {
      StartMode = DCM_WARM_START;
    }
  }
  /* Always get stored progcondition, which it will be cleared in Dcm_Init or Dcm_Internal_FirstCallToMain */
  ProgConditions->ConnectionId        = bcore_ProgConditions->ConnectionId;
  ProgConditions->TesterAddress       = bcore_ProgConditions->TesterSourceAddr;
  ProgConditions->Sid                 = bcore_ProgConditions->Sid;
  ProgConditions->SubFncId            = bcore_ProgConditions->SubFncId;
  ProgConditions->ReprogramingRequest = (boolean)0x00;

  #else /*For DCM_VERSION_AR_RELEASE_MINOR_VERSION == 0*/
  if(DCM_TRUE == bcore_ProgConditions->ReprogramingRequest)
  {
    /* FBL -> RTSW, Reset the security level from Programing session to Default session. */
    ProgConditions->SecLvInfo           = bcore_ProgConditions->SecLvInfo;
    StartMode = DCM_WARM_START;
  }
  else
  {
    if(DCM_TRUE == bcore_ProgConditions->ResponseRequired)
    {
      ProgConditions->ProtocolId          = bcore_ProgConditions->ProtocolId;
      ProgConditions->TesterSourceAddr    = bcore_ProgConditions->TesterSourceAddr;
      ProgConditions->Sid                 = bcore_ProgConditions->Sid;
      ProgConditions->SubFncId            = bcore_ProgConditions->SubFncId;
      /* FBL -> RTSW, Reset the security level from Programing session to Default session. */
      ProgConditions->SecLvInfo           = (uint8)0x00;
      StartMode = DCM_WARM_START;
    }
    else
    {
      ProgConditions->ProtocolId          = (uint8)0x00;
      ProgConditions->TesterSourceAddr    = (uint16)0x00;
      ProgConditions->Sid                 = (uint8)0x00;
      ProgConditions->SubFncId            = (uint8)0x00;
      ProgConditions->SecLvInfo           = (uint8)0x00;
    }

  }
  /* Always get stored progcondition, which it will be cleared in Dcm_Init or Dcm_Internal_FirstCallToMain */
  ProgConditions->ProtocolId          = bcore_ProgConditions->ProtocolId;
  ProgConditions->TesterSourceAddr    = bcore_ProgConditions->TesterSourceAddr;
  ProgConditions->Sid                 = bcore_ProgConditions->Sid;
  ProgConditions->SubFncId            = bcore_ProgConditions->SubFncId;
  ProgConditions->ReprogramingRequest = (boolean)0x00;
  #endif

  return StartMode;
}

/*******************************************************************************
**                      Dcm_Internal_SetProgConditions()                      **
*******************************************************************************/
FUNC(Std_ReturnType, DCM_CALLOUT_CODE) Dcm_Internal_SetProgConditions
  (P2CONST(Dcm_ProgConditionsType, AUTOMATIC,DCM_APPL_DATA) ProgConditions)
{
  Std_ReturnType RetVal = E_NOT_OK;
  P2VAR(Dcm_McuDepProgConditionsType, AUTOMATIC,DCM_APPL_DATA)
  bcore_ProgConditions = (Dcm_McuDepProgConditionsType*) bcore_GetProgConditions();

  if(NULL_PTR != ProgConditions)
  {
    /**
     * ProgConditions is set when:
     * ReprogrammingRequest == TRUE > Jump to bootloader (RTSW -> FBL programmingSession),
     * ResponseRequired == TRUE > (1) Jump from bootloader (FBL -> RTSW) with 10 01 request, DcmSendRespPendOnRestart = TRUE
     *                            (2) Jump due to ECUReset with DcmResponseToEcuReset = AFTER_RESET
     * Otherwise, re-initialize to zero. 
     */
    #if (DCM_VERSION_AR_RELEASE_MINOR_VERSION == 4)
    bcore_ProgConditions->ConnectionId        = ProgConditions->ConnectionId;
    bcore_ProgConditions->TesterSourceAddr    = ProgConditions->TesterAddress;
    bcore_ProgConditions->Sid                 = ProgConditions->Sid;
    bcore_ProgConditions->SubFncId            = ProgConditions->SubFncId;
    bcore_ProgConditions->ReprogramingRequest = ProgConditions->ReprogramingRequest;
    bcore_ProgConditions->ApplUpdated         = ProgConditions->ApplUpdated;
    bcore_ProgConditions->ResponseRequired    = ProgConditions->ResponseRequired;
    bcore_ProgConditions->SecurityLevel       = ProgConditions->SecurityLevel;
    #else /*For DCM_VERSION_AR_RELEASE_MINOR_VERSION == 0*/
    bcore_ProgConditions->ProtocolId          = ProgConditions->ProtocolId;
    bcore_ProgConditions->TesterSourceAddr    = ProgConditions->TesterSourceAddr;
    bcore_ProgConditions->Sid                 = ProgConditions->Sid;
    bcore_ProgConditions->SubFncId            = ProgConditions->SubFncId;
    bcore_ProgConditions->ReprogramingRequest = ProgConditions->ReprogramingRequest;
    bcore_ProgConditions->ApplUpdated         = ProgConditions->ApplUpdated;
    bcore_ProgConditions->ResponseRequired    = ProgConditions->ResponseRequired;
    bcore_ProgConditions->SecLvInfo           = ProgConditions->SecLvInfo;
    #endif

    /* Jump to bootloader (RTSW -> FBL programmingSession) */
    if (DCM_TRUE == ProgConditions->ReprogramingRequest)
    {
      bcore_SetStartupCommand(RESTART_BOOT_DIAG);
    }
    else
    {
      bcore_SetStartupCommand(DCM_FALSE);
    }
    RetVal = E_OK;
  }
  else
  /* polyspace-begin CWE:1071 [Justified:Low] "Not impact."*/
  {
    /* return E_NOT_OK */
  }
  /* polyspace-end CWE:1071 [Justified:Low] "Not impact."*/

  return RetVal;
}

/*******************************************************************************
** Function Name        : Dcm_Internal_SetRemainAuthStateInfo                 **
**                                                                            **
** Description          : Save Authentication_ES state to shared Ram          **
**                        The ram address is computed by adding offset        ** 
**                        from FBL_COMMON_SHARED_RAM_ADDR                     **
**                        This function are called in Dcm_SetProgCondition    **
*******************************************************************************/
#if ((DCM_AUTHENTICATION_SERVICE == STD_ON) && \
     (DCM_AUTHENTICATION_CONNECTION_ES_NUM > 0))
FUNC(Std_ReturnType, DCM_CODE) Dcm_Internal_SetRemainAuthStateInfo (
  P2CONST(Dcm_RemainAuthStateType , AUTOMATIC, DCM_APPL_DATA) remainAuthStateInfo, 
  CONST(uint8, AUTOMATIC) numOfAuthTypeInfoNum)
{
  Std_ReturnType retVal = E_NOT_OK;
  uint8 *pNumOfRemainAuthState = NULL_PTR;
  Dcm_RemainAuthStateType* pRemainAuthStateInfo = NULL_PTR;

  P2VAR(Dcm_McuDepProgConditionsType, AUTOMATIC,DCM_APPL_DATA)
  bcore_ProgConditions = (Dcm_McuDepProgConditionsType*) bcore_GetProgConditions();
  
  /* Remain authentication state only when session control with jumping to RTSW or FBL is requested */
  if(DCM_DIAGNOSTICSESSIONCONTROL == bcore_ProgConditions->Sid)
  {
    /* Address to save the number of remainAuthInfo */
    pNumOfRemainAuthState = (uint8 *)DCM_REMAIN_AUTH_RAM_ADDR;
    
    /* Set the number of authentication info to remain */
    *pNumOfRemainAuthState = numOfAuthTypeInfoNum;

    /* Address to save RemainAuthenticationState */
    pRemainAuthStateInfo = (Dcm_RemainAuthStateType*)(pNumOfRemainAuthState + DCM_NUM_OF_REMAIN_AUTH_ADDR_OFFSET);

    /* Set authentication info to remain */
    if(remainAuthStateInfo != NULL_PTR && DCM_ZERO != numOfAuthTypeInfoNum)
    {
      Dcm_MemCopy((Dcm_Uint8PtrType)pRemainAuthStateInfo, (Dcm_Uint8ConstPtrType)remainAuthStateInfo, numOfAuthTypeInfoNum * sizeof(Dcm_RemainAuthStateType));
      retVal = E_OK;
    }
  }

  return retVal;
}

/*******************************************************************************
** Function Name        : Dcm_Internal_GetRemainAuthStateInfo                 **
**                                                                            **
** Description          : Read shared ram to get saved Authentication_ES state**
**                        The ram address is computed by adding offset        ** 
**                        from FBL_COMMON_SHARED_RAM_ADDR                     **
**                        This function are called in Dcm_GetProgCondition    **
*******************************************************************************/
FUNC(Std_ReturnType, DCM_CODE) Dcm_Internal_GetRemainAuthStateInfo(
  P2VAR(Dcm_RemainAuthStateType , AUTOMATIC, DCM_APPL_DATA) remainAuthStateInfo, 
  P2VAR(uint8, AUTOMATIC, DCM_APPL_DATA) pConnectionEsNum)
{
  Std_ReturnType retVal = E_NOT_OK;
  uint8 numberOfSavedConnection = 0;
  Dcm_RemainAuthStateType* pRemainAuthStateInfo = NULL_PTR;
  uint8 *pNumOfRemainAuthState = NULL_PTR;

  P2VAR(Dcm_McuDepProgConditionsType, AUTOMATIC,DCM_APPL_DATA)
  bcore_ProgConditions = (Dcm_McuDepProgConditionsType*) bcore_GetProgConditions();

  /* Remain authentication state only when session control with jumping to RTSW or FBL is requested */
  if(DCM_DIAGNOSTICSESSIONCONTROL == bcore_ProgConditions->Sid)
  {
    /* Address to get the number of remainAuthInfo */
    pNumOfRemainAuthState = (uint8 *)DCM_REMAIN_AUTH_RAM_ADDR;
    
    /* Get the number of remainAuthInfo */
    numberOfSavedConnection = *pNumOfRemainAuthState;
    *pConnectionEsNum = numberOfSavedConnection;

    /* Address to get RemainAuthenticationState */
    pRemainAuthStateInfo = (Dcm_RemainAuthStateType*)(pNumOfRemainAuthState + DCM_NUM_OF_REMAIN_AUTH_ADDR_OFFSET);

    /* Get remained authentication state info */
    if(DCM_ZERO != numberOfSavedConnection)
    {
      Dcm_MemCopy((Dcm_Uint8PtrType)remainAuthStateInfo, (Dcm_Uint8ConstPtrType)pRemainAuthStateInfo, numberOfSavedConnection * sizeof(Dcm_RemainAuthStateType));
      retVal = E_OK;
    }
  }
  else
  {
	  /* Reset memory when GetProgCondition is called (1) After EcuReset request (2) From Dcm_Init */
    Dcm_Internal_ResetRemainAuthStateInfo();
  }

  return retVal;
}

/*******************************************************************************
** Function Name        : Dcm_Internal_ResetRemainAuthStateInfo               **
**                                                                            **
** Description          : Reset shared ram of Authentication_ES state info    **
**                        This function are called in Dcm_GetProgCondition    **
*******************************************************************************/
FUNC(void, DCM_CODE) Dcm_Internal_ResetRemainAuthStateInfo(void)
{
  uint8 numberOfSavedConnection = 0;

  uint8 *pNumOfRemainAuthState = NULL_PTR;
  Dcm_RemainAuthStateType* pRemainAuthStateInfo = NULL_PTR;

  /* Address to of remainAuthInfo */
  pNumOfRemainAuthState = (uint8 *)DCM_REMAIN_AUTH_RAM_ADDR;

  numberOfSavedConnection = *pNumOfRemainAuthState;
  *pNumOfRemainAuthState = (uint8)DCM_ZERO; /* Reset saved num of authentication state info*/

  pRemainAuthStateInfo = (Dcm_RemainAuthStateType*)(pNumOfRemainAuthState + DCM_NUM_OF_REMAIN_AUTH_ADDR_OFFSET);

  /* Reset invalid remainAuthInfo */
  Dcm_MemClear((Dcm_Uint8PtrType)pRemainAuthStateInfo, numberOfSavedConnection * sizeof(Dcm_RemainAuthStateType));
}
#endif /* End of DCM_AUTHENTICATION_SERVICE and DCM_AUTHENTICATION_CONNECTION_ES_NUM */


#define DCM_STOP_SEC_CALLOUT_CODE
#include "MemMap.h"

#endif /* End of (DCM_AUTRON_FBL_USED == STD_ON) */ 
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
