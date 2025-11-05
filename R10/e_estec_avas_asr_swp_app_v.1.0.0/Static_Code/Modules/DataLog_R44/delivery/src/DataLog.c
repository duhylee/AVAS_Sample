/*******************************************************************************
**                                                                            **
**  (C) 2021 HYUNDAI AUTOEVER Corp.                                           **
**  Confidential Proprietary Information. Distribution Limited.               **
**  This source code is permitted to be used only in projects contracted      **
**  with Hyundai Autoever, and any other use is prohibited.                   **
**  If you use it for other purposes or change the source code,               **
**  you may take legal responsibility.                                        **
**  In this case, There is no warranty and technical support.                 **
**                                                                            **
**  SRC-MODULE: DataLog.c                                                     **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : DataLog                                                       **
**                                                                            **
**  PURPOSE   : Provision of functions for DataLog                            **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: no                                           **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date           By            Description                         **
********************************************************************************
** 2.0.3     29-Aug-2025    Hongsuk Kim   CP44-6741                           **
** 2.0.2_HF1 30-May-2025    Hongsuk Kim   CP44STD-4469                        **
** 2.0.2     31-Mar-2025    Hongsuk Kim   CP44-14187 CP44STD-802              **
** 2.0.0     30-Aug-2024    Junyoung Jung CP44-7635                           **
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Rte_DataLog.h"
#include "SchM_DataLog.h"
#include "DataLog.h"
#include "Det.h"

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
#define DATALOG_START_SEC_VAR_CLEARED_32
#include "MemMap.h"

#if (SWP_USE_DATALOG == STD_ON)

/*
 * DataLog_SleepDelayCount is used to check how long SLEEP has been delayed.
 * Overflow can occur after about 4971 days(MainFunction period: 100ms)
 */
static uint32 DataLog_SleepDelayCount;

/*
 * DataLog_WakeupDelayCount is used to check how long RUN has been delayed
 * after wakeup.
 * Overflow can occur after about 4971 days(MainFunction period: 100ms)
 */
static uint32 DataLog_WakeupDelayCount;

#endif /* (SWP_USE_DATALOG == STD_ON) */

#define DATALOG_STOP_SEC_VAR_CLEARED_32
#include "MemMap.h"

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#define DATALOG_START_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
** Function Name        : DataLog_GenericMode                                 **
**                                                                            **
** Service ID           : 0x01                                                **
**                                                                            **
** Description          : Saving the Generic Allow state to the DataLog       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : id, allow                                           **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          DataLog_SleepConditionData                        **
**                        Function(s) invoked    :                            **
**                          Det_ReportError()                                 **
*******************************************************************************/
FUNC(void, DATALOG_CODE) DataLog_GenericMode(uint8 id, boolean allow)
{
#if (SWP_USE_DATALOG == STD_ON)

  if (DATALOG_GENERIC_MODE_ID_MAX >= id)
  {
    if (DATALOG_FALSE == allow)
    {
      SchM_Enter_DataLog_DATA_PROTECTION();
      DataLog_SleepConditionData.GenericMode &= (~((uint32)DATALOG_TOP_BIT >> id));
      SchM_Exit_DataLog_DATA_PROTECTION();
    }
    else
    {
      SchM_Enter_DataLog_DATA_PROTECTION();
      DataLog_SleepConditionData.GenericMode |= ((uint32)DATALOG_TOP_BIT >> id);
      SchM_Exit_DataLog_DATA_PROTECTION();
    }
  }
  else
  {
    (void)Det_ReportError(DATALOG_MODULE_ID, DATALOG_INSTANCE_ID, DATALOG_GENERICMODE_SID,
                          DATALOG_E_GENERIC_MODE_OUT_OF_RANGE);
  }

#else  /* (SWP_USE_DATALOG == STD_ON) */

  DATALOG_UNUSED(id);
  DATALOG_UNUSED(allow);

#endif /* (SWP_USE_DATALOG == STD_ON) */
}

/*******************************************************************************
** Function Name        : DataLog_ComMMode                                    **
**                                                                            **
** Service ID           : 0x02                                                **
**                                                                            **
** Description          : Saving the ComM Mode to the DataLog                 **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : channel, mode                                       **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          DataLog_SleepConditionData                        **
**                        Function(s) invoked    :                            **
**                          Det_ReportError()                                 **
*******************************************************************************/
FUNC(void, DATALOG_CODE) DataLog_ComMMode(NetworkHandleType channel, ComM_ModeType mode)
{
#if (SWP_USE_DATALOG == STD_ON)

  if (DATALOG_COMM_CHANNEL_ID_MAX >= channel)
  {
    if (COMM_NO_COMMUNICATION == mode)
    {
      SchM_Enter_DataLog_DATA_PROTECTION();
      DataLog_SleepConditionData.ComMMode &= (~(((uint32)DATALOG_ONE << channel)));
      SchM_Exit_DataLog_DATA_PROTECTION();
    }
    else
    {
      SchM_Enter_DataLog_DATA_PROTECTION();
      DataLog_SleepConditionData.ComMMode |= ((uint32)DATALOG_ONE << channel);
      SchM_Exit_DataLog_DATA_PROTECTION();
    }
  }
  else
  {
    (void)Det_ReportError(DATALOG_MODULE_ID, DATALOG_INSTANCE_ID, DATALOG_COMMODE_SID,
                          DATALOG_E_COMM_CHANNEL_OUT_OF_RANGE);
  }

#else  /* (SWP_USE_DATALOG == STD_ON) */

  DATALOG_UNUSED(channel);
  DATALOG_UNUSED(mode);

#endif /* (SWP_USE_DATALOG == STD_ON) */
}

/*******************************************************************************
** Function Name        : DataLog_NvMLowPowerAllow                            **
**                                                                            **
** Service ID           : 0x03                                                **
**                                                                            **
** Description          : Saving the NvM LowPowerAllow state to the DataLog   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : allow                                               **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          DataLog_SleepConditionData                        **
**                        Function(s) invoked    :                            **
*******************************************************************************/
FUNC(void, DATALOG_CODE) DataLog_NvMLowPowerAllow(boolean allow)
{
#if (SWP_USE_DATALOG == STD_ON)

  SchM_Enter_DataLog_DATA_PROTECTION();
  DataLog_SleepConditionData.LpAllowNvM = allow;
  SchM_Exit_DataLog_DATA_PROTECTION();

#else  /* (SWP_USE_DATALOG == STD_ON) */

  DATALOG_UNUSED(allow);

#endif /* (SWP_USE_DATALOG == STD_ON) */
}

/*******************************************************************************
** Function Name        : DataLog_RamTstLowPowerAllow                         **
**                                                                            **
** Service ID           : 0x04                                                **
**                                                                            **
** Description          : Saving the RamTst LowPowerAllow state to the DataLog**
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : allow                                               **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          DataLog_SleepConditionData                        **
**                        Function(s) invoked    :                            **
*******************************************************************************/
FUNC(void, DATALOG_CODE) DataLog_RamTstLowPowerAllow(boolean allow)
{
#if (SWP_USE_DATALOG == STD_ON)

  SchM_Enter_DataLog_DATA_PROTECTION();
  DataLog_SleepConditionData.LpAllowRamTst = allow;
  SchM_Exit_DataLog_DATA_PROTECTION();

#else  /* (SWP_USE_DATALOG == STD_ON) */

  DATALOG_UNUSED(allow);

#endif /* (SWP_USE_DATALOG == STD_ON) */
}

/*******************************************************************************
** Function Name        : DataLog_RomTstLowPowerAllow                         **
**                                                                            **
** Service ID           : 0x05                                                **
**                                                                            **
** Description          : Saving the RomTst LowPowerAllow state to the DataLog**
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : allow                                               **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          DataLog_SleepConditionData                        **
**                        Function(s) invoked    :                            **
*******************************************************************************/
FUNC(void, DATALOG_CODE) DataLog_RomTstLowPowerAllow(boolean allow)
{
#if (SWP_USE_DATALOG == STD_ON)

  SchM_Enter_DataLog_DATA_PROTECTION();
  DataLog_SleepConditionData.LpAllowRomTst = allow;
  SchM_Exit_DataLog_DATA_PROTECTION();

#else  /* (SWP_USE_DATALOG == STD_ON) */

  DATALOG_UNUSED(allow);

#endif /* (SWP_USE_DATALOG == STD_ON) */
}

/*******************************************************************************
** Function Name        : DataLog_IoHwAbLowPowerAllow                         **
**                                                                            **
** Service ID           : 0x06                                                **
**                                                                            **
** Description          : Saving the IoHwAb LowPowerAllow state to the DataLog**
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : allow                                               **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          DataLog_SleepConditionData                        **
**                        Function(s) invoked    :                            **
*******************************************************************************/
FUNC(void, DATALOG_CODE) DataLog_IoHwAbLowPowerAllow(boolean allow)
{
#if (SWP_USE_DATALOG == STD_ON)

  SchM_Enter_DataLog_DATA_PROTECTION();
  DataLog_SleepConditionData.LpAllowIoHwAb = allow;
  SchM_Exit_DataLog_DATA_PROTECTION();

#else  /* (SWP_USE_DATALOG == STD_ON) */

  DATALOG_UNUSED(allow);

#endif /* (SWP_USE_DATALOG == STD_ON) */
}

/*******************************************************************************
** Function Name        : DataLog_EcuMMode                                    **
**                                                                            **
** Service ID           : 0x07                                                **
**                                                                            **
** Description          : Saving the EcuM Mode to the DataLog                 **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : mode                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          DataLog_SleepConditionData                        **
**                        Function(s) invoked    :                            **
*******************************************************************************/
FUNC(void, DATALOG_CODE) DataLog_EcuMMode(DataLog_EcuMModeType mode)
{
#if (SWP_USE_DATALOG == STD_ON)

  SchM_Enter_DataLog_DATA_PROTECTION();
  DataLog_SleepConditionData.EcuMMode = mode;
  SchM_Exit_DataLog_DATA_PROTECTION();

#else  /* (SWP_USE_DATALOG == STD_ON) */

  DATALOG_UNUSED(mode);

#endif /* (SWP_USE_DATALOG == STD_ON) */
}

/*******************************************************************************
** Function Name        : DataLog_SetSleepSequence                            **
**                                                                            **
** Service ID           : 0x08                                                **
**                                                                            **
** Description          : This function sets Sleep and Wakeup sequence        **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : seq                                                 **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          DataLog_Data                                      **
**                        Function(s) invoked    :                            **
*******************************************************************************/
FUNC(void, DATALOG_CODE) DataLog_SetSleepSequence(DataLog_SleepSeqType seq)
{
#if (SWP_USE_DATALOG == STD_ON)

  SchM_Enter_DataLog_DATA_PROTECTION();
  DataLog_Data.SleepSequence = seq;
  SchM_Exit_DataLog_DATA_PROTECTION();

#else  /* (SWP_USE_DATALOG == STD_ON) */

  DATALOG_UNUSED(seq);

#endif /* (SWP_USE_DATALOG == STD_ON) */
}

/*******************************************************************************
** Function Name        : DataLog_GetSleepSequence                            **
**                                                                            **
** Service ID           : 0x09                                                **
**                                                                            **
** Description          : This function provides Sleep and Wakeup sequence    **
**                        information                                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : DataLog_SleepSeqType                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          DataLog_Data                                      **
**                        Function(s) invoked    :                            **
*******************************************************************************/
FUNC(DataLog_SleepSeqType, DATALOG_CODE) DataLog_GetSleepSequence(void)
{
#if (SWP_USE_DATALOG == STD_ON)

  return DataLog_Data.SleepSequence;

#else  /* (SWP_USE_DATALOG == STD_ON) */

  return DATALOG_SEQ_INIT;

#endif /* (SWP_USE_DATALOG == STD_ON) */
}

/*******************************************************************************
** Function Name        : DataLog_SetSleepConditionLog                        **
**                                                                            **
** Service ID           : 0x0a                                                **
**                                                                            **
** Description          : It clear previous SLEEP related data and            **
**                        updates SLEEP condition in DataLog_Data             **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          DataLog_Data, DataLog_SleepConditionData,         **
**                          DataLog_NvLog, DataLog_SleepDelayCount,           **
**                          DataLog_WakeupDelayCount                          **
**                        Function(s) invoked    :                            **
**                          Det_ReportError()                                 **
*******************************************************************************/
/* polyspace +2 CWE:1071 [Justified:Low] "It depends on user configuration" */
FUNC(void, DATALOG_CODE) DataLog_SetSleepConditionLog(void)
{
#if (SWP_USE_DATALOG == STD_ON)

  /* To prevent clearing DataLog_SleepDelayCount when multiple sleep request */
  if (DATALOG_SEQ_SLEEP_REQ != DataLog_Data.SleepSequence)
  {
    SchM_Enter_DataLog_DATA_PROTECTION();

    /* Set Sequence to Requesting sleep */
    DataLog_Data.SleepSequence        = DATALOG_SEQ_SLEEP_REQ;

    /* Clear DataLog_Data before new sleep */
    DataLog_Data.WakeupEvent          = DATALOG_ZERO;
    DataLog_Data.ViolationGenericMode = DATALOG_ZERO;
    DataLog_Data.SleepOK              = DATALOG_FALSE;
    DataLog_Data.ViolationComMMode    = DATALOG_FALSE;
    DataLog_Data.ViolationNvMMode     = DATALOG_FALSE;
    DataLog_Data.ViolationRamTstMode  = DATALOG_FALSE;
    DataLog_Data.ViolationRomTstMode  = DATALOG_FALSE;
    DataLog_Data.ViolationIoHwAbMode  = DATALOG_FALSE;
    DataLog_Data.ViolationEcuMMode    = DATALOG_FALSE;

    /* Clear Delay Count */
    DataLog_SleepDelayCount           = DATALOG_ZERO;
    DataLog_WakeupDelayCount          = DATALOG_ZERO;

    /* When requesting sleep, Preventing Generic Mode exists */
    if ((uint32)DATALOG_ZERO != DataLog_SleepConditionData.GenericMode)
    {
      DataLog_Data.ViolationGenericMode = DataLog_SleepConditionData.GenericMode;
      DataLog_NvLog |= DataLog_SleepConditionData.GenericMode & DATALOG_ERROR_GENERIC_MODE;
    }

    /* When requesting sleep, non NO_COM ComM channels exists */
    if ((uint32)DATALOG_ZERO != DataLog_SleepConditionData.ComMMode)
    {
      DataLog_Data.ViolationComMMode = DATALOG_TRUE;
      DataLog_NvLog |= DATALOG_ERROR_COMM_MODE;
    }

    /* When requesting sleep, a running NvM job exists */
    if (DATALOG_FALSE == DataLog_SleepConditionData.LpAllowNvM)
    {
      DataLog_Data.ViolationNvMMode = DATALOG_TRUE;
      DataLog_NvLog |= DATALOG_ERROR_NVM_MODE;
    }

    /* When requesting sleep, a running RamTst job exists */
    if (DATALOG_FALSE == DataLog_SleepConditionData.LpAllowRamTst)
    {
      DataLog_Data.ViolationRamTstMode = DATALOG_TRUE;
      DataLog_NvLog |= DATALOG_ERROR_RAMTST_MODE;
    }

    /* When requesting sleep, a running RomTst job exists */
    if (DATALOG_FALSE == DataLog_SleepConditionData.LpAllowRomTst)
    {
      DataLog_Data.ViolationRomTstMode = DATALOG_TRUE;
      DataLog_NvLog |= DATALOG_ERROR_ROMTST_MODE;
    }

    /* When requesting sleep, a running IO job exists */
    if (DATALOG_FALSE == DataLog_SleepConditionData.LpAllowIoHwAb)
    {
      DataLog_Data.ViolationIoHwAbMode = DATALOG_TRUE;
      DataLog_NvLog |= DATALOG_ERROR_IOHWAB_MODE;
    }

    /* When requesting sleep, EcuM State is not RUN */
    if (DATALOG_ECUM_RUN != DataLog_SleepConditionData.EcuMMode)
    {
      DataLog_Data.ViolationEcuMMode = DATALOG_TRUE;
      DataLog_NvLog |= DATALOG_ERROR_ECUM_MODE;
    }

    SchM_Exit_DataLog_DATA_PROTECTION();

    /* When requesting sleep, Preventing Generic Mode exists */
    if ((uint32)DATALOG_ZERO != DataLog_Data.ViolationGenericMode)
    {
      (void)Det_ReportError(DATALOG_MODULE_ID, DATALOG_INSTANCE_ID, DATALOG_SETSLEEPCONDITIONLOG_SID,
                            DATALOG_E_GENERIC_MODE);
    }

    /* When requesting sleep, non NO_COM ComM channels exists */
    if (DATALOG_FALSE != DataLog_Data.ViolationComMMode)
    {
      (void)Det_ReportError(DATALOG_MODULE_ID, DATALOG_INSTANCE_ID, DATALOG_SETSLEEPCONDITIONLOG_SID,
                            DATALOG_E_COMM_MODE);
    }

    /* When requesting sleep, a running NvM job exists */
    if (DATALOG_FALSE != DataLog_Data.ViolationNvMMode)
    {
      (void)Det_ReportError(DATALOG_MODULE_ID, DATALOG_INSTANCE_ID, DATALOG_SETSLEEPCONDITIONLOG_SID,
                            DATALOG_E_NVM_MODE);
    }

    /* When requesting sleep, a running RamTst job exists */
    if (DATALOG_FALSE != DataLog_Data.ViolationRamTstMode)
    {
      (void)Det_ReportError(DATALOG_MODULE_ID, DATALOG_INSTANCE_ID, DATALOG_SETSLEEPCONDITIONLOG_SID,
                            DATALOG_E_RAMTST_MODE);
    }

    /* When requesting sleep, a running RomTst job exists */
    if (DATALOG_FALSE != DataLog_Data.ViolationRomTstMode)
    {
      (void)Det_ReportError(DATALOG_MODULE_ID, DATALOG_INSTANCE_ID, DATALOG_SETSLEEPCONDITIONLOG_SID,
                            DATALOG_E_ROMTST_MODE);
    }

    /* When requesting sleep, a running IO job exists */
    if (DATALOG_FALSE != DataLog_Data.ViolationIoHwAbMode)
    {
      (void)Det_ReportError(DATALOG_MODULE_ID, DATALOG_INSTANCE_ID, DATALOG_SETSLEEPCONDITIONLOG_SID,
                            DATALOG_E_IOHWAB_MODE);
    }

    /* When requesting sleep, EcuM State is not RUN */
    if (DATALOG_FALSE != DataLog_Data.ViolationEcuMMode)
    {
      (void)Det_ReportError(DATALOG_MODULE_ID, DATALOG_INSTANCE_ID, DATALOG_SETSLEEPCONDITIONLOG_SID,
                            DATALOG_E_ECUM_MODE);
    }
  } /* (DataLog_Data.SleepSequence != DATALOG_SEQ_SLEEP_REQ) */

#endif /* (SWP_USE_DATALOG == STD_ON) */
}

/*******************************************************************************
** Function Name        : DataLog_GetSleepConditionLog                        **
**                                                                            **
** Service ID           : 0x0b                                                **
**                                                                            **
** Description          : This function provides SLEEP condition              **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : uint32                                              **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          DataLog_Data                                      **
**                        Function(s) invoked    :                            **
*******************************************************************************/
FUNC(uint32, DATALOG_CODE) DataLog_GetSleepConditionLog(void)
{
  uint32 condition = (uint32)DATALOG_ZERO;

#if (SWP_USE_DATALOG == STD_ON)
  SchM_Enter_DataLog_DATA_PROTECTION();

  /* Set Generic Condition */
  condition |= (DataLog_Data.ViolationGenericMode & DATALOG_ERROR_GENERIC_MODE);

  /* Set ComM Condition */
  if (DATALOG_TRUE == DataLog_Data.ViolationComMMode)
  {
    condition |= DATALOG_ERROR_COMM_MODE;
  }

  /* Set NvM Condition */
  if (DATALOG_TRUE == DataLog_Data.ViolationNvMMode)
  {
    condition |= DATALOG_ERROR_NVM_MODE;
  }

  /* Set RamTst Condition */
  if (DATALOG_TRUE == DataLog_Data.ViolationRamTstMode)
  {
    condition |= DATALOG_ERROR_RAMTST_MODE;
  }

  /* Set RomTst Condition */
  if (DATALOG_TRUE == DataLog_Data.ViolationRomTstMode)
  {
    condition |= DATALOG_ERROR_ROMTST_MODE;
  }

  /* Set IO Condition */
  if (DATALOG_TRUE == DataLog_Data.ViolationIoHwAbMode)
  {
    condition |= DATALOG_ERROR_IOHWAB_MODE;
  }

  /* Set EcuM Condition */
  if (DATALOG_TRUE == DataLog_Data.ViolationEcuMMode)
  {
    condition |= DATALOG_ERROR_ECUM_MODE;
  }

  SchM_Exit_DataLog_DATA_PROTECTION();
#endif /* (SWP_USE_DATALOG == STD_ON) */

  return condition;
}

/*******************************************************************************
** Function Name        : DataLog_SetSleepOKLog                               **
**                                                                            **
** Service ID           : 0x0c                                                **
**                                                                            **
** Description          : It sets SleepOK to DataLog_Data.                    **
**                        It means that all BswM SLEEP related Rule conditions**
**                        have been passed                                    **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          DataLog_Data                                      **
**                        Function(s) invoked    :                            **
*******************************************************************************/
/* polyspace +2 CWE:1071 [Justified:Low] "It depends on user configuration" */
FUNC(void, DATALOG_CODE) DataLog_SetSleepOKLog(void)
{
#if (SWP_USE_DATALOG == STD_ON)

  SchM_Enter_DataLog_DATA_PROTECTION();
  DataLog_Data.SleepSequence = DATALOG_SEQ_H2L;
  DataLog_Data.SleepOK       = DATALOG_TRUE;
  SchM_Exit_DataLog_DATA_PROTECTION();

#endif /* (SWP_USE_DATALOG == STD_ON) */
}

/*******************************************************************************
** Function Name        : DataLog_SetWakeupEventLog                           **
**                                                                            **
** Service ID           : 0x0d                                                **
**                                                                            **
** Description          : It updates Wakeup event in DataLog_Data             **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          DataLog_Data                                      **
**                        Function(s) invoked    :                            **
**                          EcuM_GetValidatedWakeupEvents()                   **
*******************************************************************************/
/* polyspace +2 CWE:1071 [Justified:Low] "It depends on user configuration" */
FUNC(void, DATALOG_CODE) DataLog_SetWakeupEventLog(void)
{
#if (SWP_USE_DATALOG == STD_ON)

  SchM_Enter_DataLog_DATA_PROTECTION();
  DataLog_Data.SleepSequence = DATALOG_SEQ_L2H;
  DataLog_Data.WakeupEvent   = EcuM_GetValidatedWakeupEvents();
  SchM_Exit_DataLog_DATA_PROTECTION();

#endif /* (SWP_USE_DATALOG == STD_ON) */
}

/*******************************************************************************
** Function Name        : DataLog_MainFunction                                **
**                                                                            **
** Service ID           : 0x00                                                **
**                                                                            **
** Description          : It works periodically(100ms) to check for errors in **
**                        Sleep/Wakeup related logs and save them to NvM      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : NvM_ReadAll() should be done                        **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          DataLog_InitStatus, DataLog_NvLog,                **
**                          DataLog_Data, DataLog_SleepConditionData,         **
**                          DataLog_SleepDelayCount, DataLog_WakeupDelayCount **
**                        Function(s) invoked    :                            **
**                          EcuM_GetResetReason(), Det_ReportError()          **
**                          NvM_GetErrorStatus(), NvM_WriteBlock()            **
*******************************************************************************/
/* polyspace +2 CWE:1071 [Justified:Low] "It depends on user configuration" */
FUNC(void, DATALOG_CODE) DataLog_MainFunction(void)
{
#if (SWP_USE_DATALOG == STD_ON)

  Std_ReturnType result;
  uint32 buffer;
  NvM_RequestResultType nvmResult;
  static DataLog_InitStatusType DataLog_InitStatus = DATALOG_INIT_NONE;

  /* Used to check for changes to a previously saved NvLog value */
  static uint32 DataLog_PrevNvLog                  = DATALOG_ZERO;

  /*
   * Initialize DataLog
   * - This section will be executed once when the MCU operation starts.
   */
  if ((DATALOG_INIT_NONE == DataLog_InitStatus) && (DATALOG_ECUM_RUN == DataLog_SleepConditionData.EcuMMode))
  {
    DataLog_Data.RunOK = DATALOG_TRUE;

    (void)EcuM_GetResetReason(&DataLog_Data.ResetReason);

    /* Copy DataLog_NvLog(Updated in NvM_ReadAll) to previous log variable */
    DataLog_PrevNvLog  = DataLog_NvLog;

    DataLog_InitStatus = DATALOG_INIT_COMPLETED;
  }

  /*
   * Check and Update Sleep/Wakeup log
   */
  SchM_Enter_DataLog_DATA_PROTECTION();

  switch (DataLog_Data.SleepSequence)
  {
  /* Enter Sleep delayed */
  case DATALOG_SEQ_SLEEP_REQ:
    DataLog_SleepDelayCount++;
    if (DATALOG_DELAY_SLEEP_LIMIT == DataLog_SleepDelayCount)
    {
      DataLog_Data.SleepSequence = DATALOG_SEQ_SLEEP_DELAYED;
      DataLog_NvLog |= DATALOG_ERROR_SLEEP_DELAY;
      (void)Det_ReportError(DATALOG_MODULE_ID, DATALOG_INSTANCE_ID, DATALOG_MAINFUNCTION_SID, DATALOG_E_SLEEP_DELAY);
    }
    break;

  /* Enter Sleep delay exceeds the limit */
  case DATALOG_SEQ_SLEEP_DELAYED:
    /* Do nothing */
    break;

  /* Normal Wakeup */
  case DATALOG_SEQ_L2H:

  /* Incomplete wakeup */
  case DATALOG_SEQ_RUN_DELAYED:
    /* Wakeup and RUN OK */
    if (DATALOG_ECUM_RUN == DataLog_SleepConditionData.EcuMMode)
    {
      DataLog_Data.SleepSequence = DATALOG_SEQ_RUN;
      DataLog_Data.RunOK         = TRUE;
    }
    /* Wakeup but RUN NOT OK */
    else
    {
      DataLog_WakeupDelayCount++;

      if (DATALOG_DELAY_WAKEUP_LIMIT == DataLog_WakeupDelayCount)
      {
        DataLog_Data.RunOK         = FALSE;
        DataLog_Data.SleepSequence = DATALOG_SEQ_RUN_DELAYED;
        DataLog_NvLog |= DATALOG_ERROR_WAKEUP_DELAY;
        (void)Det_ReportError(DATALOG_MODULE_ID, DATALOG_INSTANCE_ID, DATALOG_MAINFUNCTION_SID, DATALOG_E_WAKEUP_DELAY);
      }
    }
    break;

  default:
    /* Do nothing */
    break;
  }

  SchM_Exit_DataLog_DATA_PROTECTION();

  /*
   * Save updated log to NvM
   * - If all the conditions for sleep are satisfied,
   *   NvM will not operate, since there will be no changes in the log.
   */
  if (DataLog_PrevNvLog != DataLog_NvLog)
  {
    result = NvM_GetErrorStatus(DATALOG_NVMBLOCK_ID, &nvmResult);

    if (((Std_ReturnType)E_OK == result) && (NVM_REQ_PENDING != nvmResult))
    {
      /* backup previous data */
      buffer            = DataLog_PrevNvLog;

      /* Update data */
      DataLog_PrevNvLog = DataLog_NvLog;

      /* Request Write NvM */
      result            = NvM_WriteBlock(DATALOG_NVMBLOCK_ID, &DataLog_PrevNvLog);
      if ((Std_ReturnType)E_OK != result)
      {
        /* If NvM_WriteBlock failed, revert to backup data */
        DataLog_PrevNvLog = buffer;
      }
    }
  }

#endif /* (SWP_USE_DATALOG == STD_ON) */
}

/*******************************************************************************
** Function Name        : DataLog_ConditionCheckRead                          **
**                                                                            **
** Service ID           : 0x0e                                                **
**                                                                            **
** Description          : This function is defined for every data of          **
**                        each Diagnostic Data Identifier with read access    **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : ErrorCode                                           **
**                                                                            **
** Return parameter     : Std_ReturnType (E_OK, E_NOT_OK)                     **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Function(s) invoked    :                            **
**                          Det_ReportError()                                 **
*******************************************************************************/
FUNC(Std_ReturnType, DATALOG_CODE)
DataLog_ConditionCheckRead(P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, DATALOG_APPL_DATA) ErrorCode)
{
  Std_ReturnType LddRetVal;

#if (SWP_USE_DATALOG == STD_ON)

  if (NULL_PTR != ErrorCode)
  {
#if (DCM_VERSION_AR_RELEASE_MAJOR_VERSION == DCM_VERSION_AR_RELEASE_MAJOR_VERSION_FOUR) &&                             \
    (DCM_VERSION_AR_RELEASE_MINOR_VERSION < DCM_VERSION_AR_RELEASE_MINOR_VERSION_THREE)
    /* DCM R40 */
    *ErrorCode = DCM_E_POSITIVERESPONSE;

#elif (DCM_VERSION_AR_RELEASE_MAJOR_VERSION == DCM_VERSION_AR_RELEASE_MAJOR_VERSION_FOUR) &&                           \
    (DCM_VERSION_AR_RELEASE_MINOR_VERSION >= DCM_VERSION_AR_RELEASE_MINOR_VERSION_THREE)
    /* DCM R44 */
    *ErrorCode = DCM_POS_RESP;
#endif

    LddRetVal = (Std_ReturnType)E_OK;
  }
  else
  {
    (void)Det_ReportError(DATALOG_MODULE_ID, DATALOG_INSTANCE_ID, DATALOG_CONDITIONCHECKREAD_SID,
                          DATALOG_E_PARAM_POINTER);

    LddRetVal = (Std_ReturnType)E_NOT_OK;
  }

#else  /* (SWP_USE_DATALOG == STD_ON) */

  if (NULL_PTR != ErrorCode)
  {
    *ErrorCode = DCM_E_SERVICENOTSUPPORTED;
  }
  else
  {
    (void)Det_ReportError(DATALOG_MODULE_ID, DATALOG_INSTANCE_ID, DATALOG_CONDITIONCHECKREAD_SID,
                          DATALOG_E_PARAM_POINTER);
  }

  LddRetVal = (Std_ReturnType)E_NOT_OK;

#endif /* (SWP_USE_DATALOG == STD_ON) */

  return LddRetVal;
}

/*******************************************************************************
** Function Name        : DataLog_ReadData                                    **
**                                                                            **
** Service ID           : 0x0f                                                **
**                                                                            **
** Description          : This function provides NvLog to Dcm                 **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : Data                                                **
**                                                                            **
** Return parameter     : Std_ReturnType (E_OK, E_NOT_OK)                     **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          DataLog_NvLog                                     **
**                        Function(s) invoked    :                            **
**                          Det_ReportError()                                 **
*******************************************************************************/
#if (SWP_USE_DATALOG == STD_ON)
FUNC(Std_ReturnType, DATALOG_CODE) DataLog_ReadData(P2VAR(uint8, AUTOMATIC, DATALOG_APPL_DATA) Data)
#else  /* (SWP_USE_DATALOG == STD_ON) */
FUNC(Std_ReturnType, DATALOG_CODE) DataLog_ReadData(P2CONST(uint8, AUTOMATIC, DATALOG_APPL_DATA) Data)
#endif /* (SWP_USE_DATALOG == STD_ON) */
{
  Std_ReturnType LddRetVal;

#if (SWP_USE_DATALOG == STD_ON)

  /* Read NvLog value to Data */
  if (NULL_PTR != Data)
  {
    SchM_Enter_DataLog_DATA_PROTECTION();
    Data[0] = (uint8)((DataLog_NvLog >> 24) & (uint32)0xFF);
    Data[1] = (uint8)((DataLog_NvLog >> 16) & (uint32)0xFF);
    Data[2] = (uint8)((DataLog_NvLog >> 8) & (uint32)0xFF);
    Data[3] = (uint8)((DataLog_NvLog) & (uint32)0xFF);
    SchM_Exit_DataLog_DATA_PROTECTION();

    LddRetVal = (Std_ReturnType)E_OK;
  }
  else
  {
    (void)Det_ReportError(DATALOG_MODULE_ID, DATALOG_INSTANCE_ID, DATALOG_READDATA_SID, DATALOG_E_PARAM_POINTER);

    LddRetVal = (Std_ReturnType)E_NOT_OK;
  }

#else  /* (SWP_USE_DATALOG == STD_ON) */

  DATALOG_UNUSED_PTR(Data);
  LddRetVal = (Std_ReturnType)E_NOT_OK;

#endif /* (SWP_USE_DATALOG == STD_ON) */

  return LddRetVal;
}

/*******************************************************************************
** Function Name        : DataLog_WriteData                                   **
**                                                                            **
** Service ID           : 0x10                                                **
**                                                                            **
** Description          : This function clears NvLog when input data is same  **
**                        with NvLog                                          **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : Data                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : ErrorCode                                           **
**                                                                            **
** Return parameter     : Std_ReturnType (E_OK, E_NOT_OK)                     **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          DataLog_NvLog                                     **
**                        Function(s) invoked    :                            **
**                          Det_ReportError                                   **
*******************************************************************************/
FUNC(Std_ReturnType, DATALOG_CODE)
DataLog_WriteData(P2CONST(uint8, AUTOMATIC, DATALOG_APPL_DATA) Data,
                  P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, DATALOG_APPL_DATA) ErrorCode)
{
  Std_ReturnType LddRetVal;

#if (SWP_USE_DATALOG == STD_ON)

  /* Set Data to NvLog */
  if (NULL_PTR != Data)
  {
    SchM_Enter_DataLog_DATA_PROTECTION();
    DataLog_NvLog =
        ((uint32)(Data[0]) << 24) + ((uint32)(Data[1]) << 16) + ((uint32)(Data[2]) << 8) + (uint32)(Data[3]);
    SchM_Exit_DataLog_DATA_PROTECTION();

    LddRetVal = (Std_ReturnType)E_OK;
  }
  else
  {
    (void)Det_ReportError(DATALOG_MODULE_ID, DATALOG_INSTANCE_ID, DATALOG_WRITEDATA_SID, DATALOG_E_PARAM_POINTER);

    LddRetVal = (Std_ReturnType)E_NOT_OK;
  }

  /* Set Response to DCM */
  if (NULL_PTR != ErrorCode)
  {
    if ((Std_ReturnType)E_OK == LddRetVal)
    {
#if (DCM_VERSION_AR_RELEASE_MAJOR_VERSION == DCM_VERSION_AR_RELEASE_MAJOR_VERSION_FOUR) &&                             \
    (DCM_VERSION_AR_RELEASE_MINOR_VERSION < DCM_VERSION_AR_RELEASE_MINOR_VERSION_THREE)
      /* DCM R40 */
      *ErrorCode = DCM_E_POSITIVERESPONSE;

#elif (DCM_VERSION_AR_RELEASE_MAJOR_VERSION == DCM_VERSION_AR_RELEASE_MAJOR_VERSION_FOUR) &&                           \
    (DCM_VERSION_AR_RELEASE_MINOR_VERSION >= DCM_VERSION_AR_RELEASE_MINOR_VERSION_THREE)
      /* DCM R44 */
      *ErrorCode = DCM_POS_RESP;
#endif
    }
    else
    {
      /* DCM R40 & R44 */
      *ErrorCode = DCM_E_CONDITIONSNOTCORRECT;
    }
  }
  else
  {
    (void)Det_ReportError(DATALOG_MODULE_ID, DATALOG_INSTANCE_ID, DATALOG_WRITEDATA_SID, DATALOG_E_PARAM_POINTER);

    LddRetVal = (Std_ReturnType)E_NOT_OK;
  }

#else  /* (SWP_USE_DATALOG == STD_ON) */

  DATALOG_UNUSED_PTR(Data);
  LddRetVal = (Std_ReturnType)E_NOT_OK;
  if (NULL_PTR != ErrorCode)
  {
    *ErrorCode = DCM_E_SERVICENOTSUPPORTED;
  }

#endif /* (SWP_USE_DATALOG == STD_ON) */

  return LddRetVal;
}

/*******************************************************************************
** Function Name        : DataLog_GetNvLog                                    **
**                                                                            **
** Service ID           : 0x11                                                **
**                                                                            **
** Description          : This function provides NvLog                        **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : uint32                                              **
**                                                                            **
** Return parameter     : Std_ReturnType (E_OK, E_NOT_OK)                     **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          DataLog_NvLog                                     **
**                        Function(s) invoked    :                            **
**                          Det_ReportError                                   **
*******************************************************************************/
/* polyspace +2 MISRA-C3:8.13 [Justified:Low] "This parameter type is required by AUTOSAR specification" */
FUNC(Std_ReturnType, DATALOG_CODE) DataLog_GetNvLog(P2VAR(uint32, AUTOMATIC, DATALOG_APPL_DATA) NvLog)
{
  Std_ReturnType LddRetVal;

#if (SWP_USE_DATALOG == STD_ON)

  if (NULL_PTR != NvLog)
  {
    *NvLog    = (uint32)DataLog_NvLog;
    LddRetVal = (Std_ReturnType)E_OK;
  }
  else
  {
    (void)Det_ReportError(DATALOG_MODULE_ID, DATALOG_INSTANCE_ID, DATALOG_GETNVLOG_SID, DATALOG_E_PARAM_POINTER);

    LddRetVal = (Std_ReturnType)E_NOT_OK;
  }

#else  /* (SWP_USE_DATALOG == STD_ON) */

  DATALOG_UNUSED_PTR(NvLog);
  LddRetVal = (Std_ReturnType)E_NOT_OK;

#endif /* (SWP_USE_DATALOG == STD_ON) */

  return LddRetVal;
}

#define DATALOG_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
**               PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                 **
*******************************************************************************/

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
