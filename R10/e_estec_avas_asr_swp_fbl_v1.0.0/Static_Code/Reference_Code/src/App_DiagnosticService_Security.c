/*******************************************************************************
**                            HYUNDAI MOTORS GROUP                            **
**                                                                            **
**                            All rights reserved                             **
**                                                                            **
**            You can NOT use this sample code for Product Release            **
*******************************************************************************/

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
**  FILE-NAME : App_DiagnosticService.c                                       **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR Diagnostic Communication Manager Module               **
**                                                                            **
**  PURPOSE   : This file contains the API definitions for SW-C Sample of Dcm **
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
** 0.0.1     14-Nov-2020   HueKM           Initial Version                    **
*******************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "App_DiagnosticService_R44.h"
#include "Pfee.h"
#if defined(RTE_E_SecurityAccess_L9_E_NOT_OK)
#include "HKMC_ASK_Server.h"
#endif

/*******************************************************************************
**                      Global Symbols                                        **
*******************************************************************************/
#define APPDCM_HAE_PSEUDO_ENTROPY_LENGTH 48U
#define APPDCM_SEED_LENGTH_L1            4U

/* Seed and Key value for testing purpose */
uint8 AppDcm_GaaKeyTest[APPDCM_SEED_LENGTH_L1]  = {0xD7, 0xBD, 0x4C, 0xEC};
uint8 AppDcm_GaaSeedTest[APPDCM_SEED_LENGTH_L1] = {0x50, 0x00, 0xAC, 0x71};


#if (PFEE_PFLS_CFG_SUPPORT == STD_ON) /* For FBL SWP */

#define APPDCM_PFEE_ACCESS_START       (0x01U)
#define APPDCM_PFEE_ACCESS_PENDING     (0x02U)

static SharedSecurityLevelAttCntType AppDcm_SecurityLevelAttCnt;

#endif /* #if (PFEE_PFLS_CFG_SUPPORT == STD_ON) */

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/

#define SWC_DiagnosticService_START_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"
/*******************************************************************************
** Function Name        : AppDcm_GetRandomSeed                                **
**                                                                            **
** Description          : This function shall offer user random seed for      **
**                        SW PRNG Entropy. This function is used when HSM     **
**                        is not applied                                      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : RandomSeed[]                                        **
**                                                                            **
** Return parameter     :                                                     **
** - Std_ReturnType                                                           **
**   - E_OK : Success generate User RandomSeed                                **
**   - E_NOT_OK : Fail generate User RandomSeed                               **
**                                                                            **
*******************************************************************************/
FUNC(Std_ReturnType, RTE_CODE) AppDcm_GetRandomSeed(
	P2VAR(uint8, AUTOMATIC,DCM_APPL_DATA) RandomSeed)
{
	Std_ReturnType RetVal = E_NOT_OK;

	/*
	* Apply user RandomSeed to the argument in this function.
	* RandomSeed is a 16-row array. (RandomSeed[16])
	* Assign a random number to this variable (RandomSeed)
	* ex) current time, tick count, event timer, ADC noise, sensor value, etc..
	*/

	/*
	* If you apply RandomSeed, you must return E_OK.
	* E_OK : Use the user RandomSeed
	* E_NOT_OK : Fail to use RandomSeed
	*/

	/* Example of SPC58x RandomSeed.
	* This code is an example and is not guaranteed and should be used only for reference.
	* OS tick address is different for each MCU
	*
	*
	* uint32 LulSeed, LulSeedAddr, LulNoise;
	* uint8 LucIndex;
	*
	* LulSeedAddr = 0xF4070004; // Address of SPC58x OS Tick
	* LulSeed=(*(volatile uint32*)LulSeedAddr);
	*
	* for(LucIndex=0; LucIndex<APPDCM_HAE_PSEUDO_ENTROPY_LENGTH; LucIndex++)
	* {
	*   LulSeed = (uint32)((LulSeed * 1103515245 + 12345)>>16) & 0xFF;
	*   RandomSeed[LucIndex] = (uint8)(LulSeed + LulNoise);
	* }
	*
	*  RetVal = E_OK;
	*
	*/

	//#ifdef INSTST_TESTCODE_INTEGRATED
	/* Only Classic AUTOSAR Team Integration Test*/
	RetVal = E_OK;
	//#endif

	return RetVal;
}

/*******************************************************************************
** Function Name        : AppDcm_GetSeed_L1                                   **
**                                                                            **
** Description          : Request to application for asynchronous provision of**
**                        seed value.                                         **
**                                                                            **
** Sync/Async           : Asynchronous                                        **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     :                                                     **
** - OpStatus : Status of the current operation                               **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    :                                                     **
** - Seed : Pointer for provided seed                                         **
** - ErrorCode : If this operation returns value E_NOT_OK, the Dcm module     **
**   shall send a negative response with NRC code equal to the parameter      **
**   ErrorCode parameter value.                                               **
**                                                                            **
** Return parameter     :                                                     **
** - Std_ReturnType                                                           **
**   - RTE_E_OK : Request was successful                                      **
**   - RTE_E_SecurityAccess_L1_E_NOT_OK : Request was not successful          **
**   - RTE_E_SecurityAccess_L1_DCM_E_PENDING :                                **
**     Request is not yet finished. Further call required to finish           **
**                                                                            **
*******************************************************************************/
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) AppDcm_GetSeed_L1
  (
  VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus,
  P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) Seed,
  P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode
  )
{
  Std_ReturnType LddRetVal;

  LddRetVal = RTE_E_OK;
  *ErrorCode = DCM_POS_RESP;

  for (uint8 LucIndex = 0U; LucIndex < APPDCM_SEED_LENGTH_L1; LucIndex++)
  {
    Seed[LucIndex] = AppDcm_GaaSeedTest[LucIndex];
  }

  return LddRetVal;
}

/*******************************************************************************
** Function Name        : AppDcm_CompareKey_L1                                **
**                                                                            **
** Description          : Request to application for asynchronous comparing   **
**                        key.                                                **
**                                                                            **
** Sync/Async           : Asynchronous                                        **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     :                                                     **
** - Key : Key, which needs to be compared                                    **
** - OpStatus : Status of the current operation                               **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     :                                                     **
** - Std_ReturnType                                                           **
**   - RTE_E_OK : Request was successful                                      **
**   - RTE_E_SecurityAccess_L1_E_NOT_OK : Request was not successful          **
**   - RTE_E_SecurityAccess_L1_DCM_E_PENDING :                                **
**     Request is not yet finished, Further call required to finish           **
**   - RTE_E_SecurityAccess_L1_DCM_E_COMPARE_KEY_FAILED : Key did not match   **
**                                                                            **
*******************************************************************************/
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) AppDcm_CompareKey_L1
  (
  P2CONST(uint8, AUTOMATIC, RTE_APPL_CONST) Key,
  VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus,
  P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, RTE_APPL_DATA) ErrorCode
  )
{
  Std_ReturnType LddRetVal = RTE_E_OK;

  *ErrorCode = DCM_POS_RESP;

  for (uint8 LucIndex = 0U; LucIndex < APPDCM_SEED_LENGTH_L1; LucIndex++)
  {
    if (Key[LucIndex] != AppDcm_GaaKeyTest[LucIndex])
    {
      LddRetVal = RTE_E_SecurityAccess_L1_DCM_E_COMPARE_KEY_FAILED;
      break;
    }
  }

  return LddRetVal;
}

/*******************************************************************************
** Function Name        : AppDcm_GetSecurityAttemptCounter_L1                 **
**                                                                            **
** Description          : Read the attempt counter for a security level 1     **
**                        from the application                                **
**                                                                            **
** Sync/Async           : Asynchronous                                        **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     :                                                     **
** - OpStatus : Status of the current operation                               **
**   - DCM_INITIAL : Indicates the initial call to the operation              **
**   - DCM_PENDING : Indicates that a pending return has been done on         **
**                   the previous call of the operation                       **
**   - DCM_CANCEL : Indicates that the DCM requests to cancel                 **
**                  the pending operation                                     **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    :                                                     **
** - AttemptCounter : The attempt counter for this security level             **
**                                                                            **
** Return parameter     :                                                     **
** - Std_ReturnType                                                           **
**   - RTE_E_OK : Request was successful                                      **
**   - RTE_E_SecurityAccess_L1_E_NOT_OK : Request was not successful          **
**   - RTE_E_SecurityAccess_L1_DCM_E_PENDING :                                **
**     Request is not yet finished, Further call(s) required to finish        **
**                                                                            **
*******************************************************************************/
#if (PFEE_PFLS_CFG_SUPPORT == STD_ON) /* For FBL SWP */
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) AppDcm_GetSecurityAttemptCounter_L1
  (
  VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus,
  P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) AttemptCounter
  )
{
  /* If use another SecurityLevel, modify the name and value of below variables */
  static uint8   AppDcm_PfeeReadSequence_L1 = APPDCM_PFEE_ACCESS_START;
  const uint8    LucSecurityLevel           = 0x01;
  Std_ReturnType LddRetVal                  = RTE_E_SecurityAccess_L1_E_NOT_OK;

  /* ---------------------------------------------------------------------- */
  PMemIf_StatusType    PfeeStatus = PMEMIF_BUSY_INTERNAL;
  PMemIf_JobResultType PfeeJobResult = PMEMIF_JOB_FAILED;

  if (DCM_CANCEL != OpStatus)
  {
    PfeeStatus = Pfee_GetStatus();

    if (PMEMIF_IDLE == PfeeStatus)
    {
      /*
        Dcm must receive the result of Pfee_Read() job from the application
        to initialize the attempt counter of each security level.
        Therefore, Pfee_GetJobResult() must be called sequentially
        after after Pfee_Write() returns E_OK.
      */
      switch (AppDcm_PfeeReadSequence_L1)
      {
        case APPDCM_PFEE_ACCESS_START:
          if (E_OK == Pfee_Read(PfeeConf_FeeBlock_ATT_CNT, (uint16)0x00,
                        (uint8*)&AppDcm_SecurityLevelAttCnt, sizeof(AppDcm_SecurityLevelAttCnt)))
          {
            AppDcm_PfeeReadSequence_L1 = APPDCM_PFEE_ACCESS_PENDING;
            LddRetVal = RTE_E_SecurityAccess_L1_DCM_E_PENDING;
          }
          else
          {
            LddRetVal = RTE_E_SecurityAccess_L1_E_NOT_OK;
          }
          break;

        case APPDCM_PFEE_ACCESS_PENDING:
          PfeeJobResult = Pfee_GetJobResult();

          if (PMEMIF_JOB_OK == PfeeJobResult)
          {
            /* Get the attempt counter of security level 1 */
            *AttemptCounter = AppDcm_SecurityLevelAttCnt.au8SALvAttCnt[LucSecurityLevel];
            LddRetVal = RTE_E_OK;
          }
          /* Pfee block is in virgin state */
          else if (PMEMIF_BLOCK_INCONSISTENT == PfeeJobResult)
          {
            /* If Pfee block is in virgin state, return the attempt counter to 0 */
            *AttemptCounter = 0x00;
            LddRetVal = RTE_E_OK;
          }
          else if (PMEMIF_JOB_PENDING == PfeeJobResult)
          {
            LddRetVal = RTE_E_SecurityAccess_L1_DCM_E_PENDING;
          }
          else
          {
            LddRetVal = RTE_E_SecurityAccess_L1_E_NOT_OK;
          }
          break;

        default:
          break;
      }
    }
    else
    {
      /* Wait until Pfee is in PMEMIF_IDLE status */
      LddRetVal = RTE_E_SecurityAccess_L1_DCM_E_PENDING;
    }
  }
  else
  {
    /* Do Nothing. (If Pfee_Cancel() is supported, call Pfee_Cancel()). */
  }

  if ((RTE_E_OK == LddRetVal) || (RTE_E_SecurityAccess_L1_E_NOT_OK == LddRetVal))
  {
    AppDcm_PfeeReadSequence_L1 = APPDCM_PFEE_ACCESS_START;
  }

  return LddRetVal;
} /* AppDcm_GetSecurityAttemptCounter_L1 */

#endif /* #if (PFEE_PFLS_CFG_SUPPORT == STD_ON) */

/*******************************************************************************
** Function Name        : AppDcm_SetSecurityAttemptCounter_L1                 **
**                                                                            **
** Description          : Set the attempt counter for a security level 1      **
**                        in the application                                  **
**                                                                            **
** Sync/Async           : Asynchronous                                        **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     :                                                     **
** - OpStatus : Status of the current operation                               **
**   - DCM_INITIAL : Indicates the initial call to the operation              **
**   - DCM_PENDING : Indicates that a pending return has been done on         **
**                   the previous call of the operation                       **
**   - DCM_CANCEL : Indicates that the DCM requests to cancel                 **
**                  the pending operation                                     **
** - AttemptCounter : The attempt counter for this security level             **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     :                                                     **
** - Std_ReturnType                                                           **
**   - RTE_E_OK : Request was successful                                      **
**   - RTE_E_SecurityAccess_L1_E_NOT_OK : Request was not successful          **
**   - RTE_E_SecurityAccess_L1_DCM_E_PENDING :                                **
**     Request is not yet finished, Further call(s) required to finish        **
**                                                                            **
*******************************************************************************/
#if (PFEE_PFLS_CFG_SUPPORT == STD_ON) /* For FBL SWP */
FUNC(Std_ReturnType, SWC_DiagnosticService_CODE) AppDcm_SetSecurityAttemptCounter_L1
  (
  VAR(Dcm_OpStatusType, AUTOMATIC) OpStatus,
  VAR(uint8, AUTOMATIC) AttemptCounter
  )
{
  /* If use another SecurityLevel, modify the name and value of below variables */
  static          uint8 AppDcm_PfeeWriteSequence_L1 = APPDCM_PFEE_ACCESS_START;
  static volatile uint8 AppDcm_SetSecurityAttemptCounterPendingCnt_L1 = 0u;
  const uint8           LucSecurityLevel = 0x01;
  Std_ReturnType        LddRetVal = RTE_E_SecurityAccess_L1_E_NOT_OK;

  /* ---------------------------------------------------------------------- */
  PMemIf_StatusType    PfeeStatus = PMEMIF_BUSY_INTERNAL;
  PMemIf_JobResultType PfeeJobResult = PMEMIF_JOB_FAILED;
 
  if (DCM_CANCEL != OpStatus)
  {
    PfeeStatus = Pfee_GetStatus();

    /* For stability of Pfee_Write() operation, call PFee_Write() after DcmTaskTime * 20 calls. */
    AppDcm_SetSecurityAttemptCounterPendingCnt_L1++;
 
    if ((PMEMIF_IDLE == PfeeStatus) && (AppDcm_SetSecurityAttemptCounterPendingCnt_L1 > 20u))
    {
      /*
        Dcm must receive the result of Pfie_Write() job from the application
        to initialize the attempt counter of current security level
        (1) to respond to a SecurityAccess request or (2) after the delay timer expires.
        Therefore, Pfie_GetJobResult() must be called sequentially
        after Pfie_Write() returns E_OK.
      */
      switch (AppDcm_PfeeWriteSequence_L1)
      {
        case APPDCM_PFEE_ACCESS_START:
          /* Set the attempt counter of security level 1 */
          AppDcm_SecurityLevelAttCnt.au8SALvAttCnt[LucSecurityLevel] = AttemptCounter;
 
          if (E_OK == Pfee_Write(PfeeConf_FeeBlock_ATT_CNT, (uint8*)&AppDcm_SecurityLevelAttCnt))
          {
            AppDcm_PfeeWriteSequence_L1 = APPDCM_PFEE_ACCESS_PENDING;
            LddRetVal = RTE_E_SecurityAccess_L1_DCM_E_PENDING;
          }
          else
          {
            LddRetVal = RTE_E_SecurityAccess_L1_E_NOT_OK;
          }
          break;
 
        case APPDCM_PFEE_ACCESS_PENDING:
          PfeeJobResult = Pfee_GetJobResult();
 
          if (PMEMIF_JOB_OK == PfeeJobResult)
          {
            LddRetVal = RTE_E_OK;
          }
          else if (PMEMIF_JOB_PENDING == PfeeJobResult)
          {
            LddRetVal = RTE_E_SecurityAccess_L1_DCM_E_PENDING;
          }
          else
          {
            LddRetVal = RTE_E_SecurityAccess_L1_E_NOT_OK;
          }
          break;
 
        default:
          break;
      }
    }
    else
    {
      LddRetVal = RTE_E_SecurityAccess_L1_DCM_E_PENDING;
    }
  }
  else
  {
    /* Do Nothing. (If Pfee_Cancel() is supported, call Pfee_Cancel()). */
  }
 
  if ((RTE_E_OK == LddRetVal) || (RTE_E_SecurityAccess_L1_E_NOT_OK == LddRetVal))
  {
    AppDcm_PfeeWriteSequence_L1 = APPDCM_PFEE_ACCESS_START;
    AppDcm_SetSecurityAttemptCounterPendingCnt_L1 = 0u;
  }
 
  return LddRetVal;
} /* AppDcm_SetSecurityAttemptCounter_L1 */
#endif

#define SWC_DiagnosticService_STOP_SEC_CODE
#include "SWC_DiagnosticService_MemMap.h"

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
