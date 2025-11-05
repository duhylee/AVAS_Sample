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
**  SRC-MODULE: Fota_LzmaWrite.c                                              **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR FOTA                                                  **
**                                                                            **
**  PURPOSE   : Define the functions to decompress the firmware data          **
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
** 2.1.2.0   31-Jul-2025   YSShin         #CP44STD-3038                       **
** 2.1.0.0   30-Apr-2025   HJOh           #CP44-9195                          **
** 1.0.0.0   25-Sep-2024   cmk            Initial version                     **
********************************************************************************
*******************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Fota.h"
#include "Fota_LzmaInterface.h"
#if (FOTA_LZMA_USED == STD_ON)

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
#define Fota_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Fota_MemMap.h"
Fota_LzmaWrite_CmdType    gstLzmaCodeFlashWriteCmd = {0, 0, NULL, LZMACODEFLASH_WRITE_FIRSTBLOCK};
#define Fota_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Fota_MemMap.h"

static Fota_LzmaWrite_StatType   genLzmaCodeFlashWriteState=LZMACODEFLASH_STAT_INACTIVE;
static Fota_LzmaWrite_ReportType genFota_LzmaCodeWriteReport;

static Fota_LzmaWrite_CancelStatType genLzmaCodeFlashWriteCancelState=LZMACODEFLASH_WRITE_CANCEL_OFF;

#if defined __TASKING__
  #pragma align 4
#elif defined __GHS__
  #pragma alignvar (4)
#endif

static uint8 raub_LzmaDecmpBuf[LZMADECOMPBUFFSIZE];

#if defined __TASKING__
  #pragma align restore
#elif defined __GHS__
  /* nothing */
#endif

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
static FUNC(void, FOTA_CODE) Fota_LzmaCodeFlashWriteEnd_Cbk(void);
static FUNC(void, FOTA_CODE) Fota_LzmaCodeFlashWriteErr_Cbk(void);

FUNC(Fota_LzmaWrite_CancelStatType, FOTA_CODE) Fota_LzmaCodeFlashWriteCancelReqStateChk(void);

#define Fota_START_SEC_CODE
#include "Fota_MemMap.h"
/*******************************************************************************
** Function Name        : Fota_LzmaCodeFlashWriteMain                         **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function to overall feature Lzma decompression      **
**                        and code flash writing                              **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Reentrant                                       **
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
** Remarks              : Global Variable(s)  :                               **
**                        genLzmaCodeFlashWriteState                          **
**                        gstLzmaCodeFlashWriteCmd                            **
**                        Fota_MemoryInstance                                 **
**                        raub_LzmaDecmpBuf                                   **
**                        Function(s) invoked :                               **
**                        Fota_LzmaDecompSetDataFirst                         **
**                        Fota_LzmaDecompSetDataConsequte                     **
**                        Fota_LzmaCodeFlashWriteCancelReqStateChk            **
**                        Fota_LzmaCodeFlashWriteCancelReq                    **
**                        Fota_LzmaDecompGetData                              **
**                        Fota_PflsWriteRequest                               **
**                        Fota_PflsGetJobResult                               **
**                        Fota_LzmaCodeFlashWriteEnd_Cbk                      **
**                        Fota_LzmaCodeFlashWriteErr_Cbk                      **
**                        Fota_DetReportErr                                   **
*******************************************************************************/
/* polyspace-begin CODE-METRIC:VG,LEVEL,CALLS,FXLN [Justified:Low] "High risk of code changes: Changes have wide impact" */
FUNC(void, FOTA_CODE) Fota_LzmaCodeFlashWriteMain(void)
{
  static uint32 rul_WriteStartAddr;
  static uint32 rul_RemainLength;
  static uint32 rul_DecompLenFlashAlign;

  uint32 Lul_TargetLength;
  Fota_DecompSeqState      ret_FOTA;
  Mem_76_Pfls_JobResultType jobResult;
  static uint32 rul_DecompCallCnt = 0UL;
  static uint8  raub_TempDecompBuff[LZMAPAGESIZE];

  switch(genLzmaCodeFlashWriteState)
  {
    case LZMACODEFLASH_STAT_INACTIVE:
      /* do nothing */
    break;

    case LZMACODEFLASH_STAT_START:

      if(gstLzmaCodeFlashWriteCmd.LzmaCodeFlash_WriteFirstBlockFlag == LZMACODEFLASH_WRITE_FIRSTBLOCK)
      {
        if(Fota_LzmaDecompSetDataFirst(gstLzmaCodeFlashWriteCmd.rup_LzmaWritebuff,\
             gstLzmaCodeFlashWriteCmd.rul_LzmaWritecnt)==FOTA_INIT_OK)
        {
          FOTA_MEMSET((uint8 *)raub_LzmaDecmpBuf, 0x00, LZMADECOMPBUFFSIZE);

          rul_WriteStartAddr = gstLzmaCodeFlashWriteCmd.rul_LzmaWriteaddr;
          rul_RemainLength   = 0UL;
          rul_DecompCallCnt  = 0UL;

          genLzmaCodeFlashWriteState = LZMACODEFLASH_STAT_WRITE_SEND_CMD;
        }
        else
        {
          genLzmaCodeFlashWriteState = LZMACODEFLASH_STAT_ERR;
          #if (FOTA_DEV_ERROR_DETECT == STD_ON)
            /* Report Det Error */
            Fota_DetReportErr(FOTA_MODULE_ID, FOTA_INSTANCE_ID,
              FOTA_LZMA_CODE_FLASH_WRITE_MAIN_SID, FOTA_E_LZMA_SET_FIRST_SEQ_DATA_FAILED, FOTA_ZERO);
          #endif
        }
      }
      else
      {
        if(Fota_LzmaDecompSetDataConsequte(gstLzmaCodeFlashWriteCmd.rup_LzmaWritebuff,\
             gstLzmaCodeFlashWriteCmd.rul_LzmaWritecnt)==FOTA_INIT_OK)
        {
          genLzmaCodeFlashWriteState = LZMACODEFLASH_STAT_WRITE_SEND_CMD;
          rul_DecompCallCnt  = 0UL;
        }
        else
        {
          genLzmaCodeFlashWriteState = LZMACODEFLASH_STAT_ERR;
          #if (FOTA_DEV_ERROR_DETECT == STD_ON)
            /* Report Det Error */
            Fota_DetReportErr(FOTA_MODULE_ID, FOTA_INSTANCE_ID,
              FOTA_LZMA_CODE_FLASH_WRITE_MAIN_SID, FOTA_E_LZMA_SET_CONSECUTE_DATA_FAILED, FOTA_ZERO);
          #endif
        }
      }

    break;

    case LZMACODEFLASH_STAT_WRITE_SEND_CMD:

      if(Fota_LzmaCodeFlashWriteCancelReqStateChk()==LZMACODEFLASH_WRITE_CANCEL_ON)
      {
        genLzmaCodeFlashWriteState = LZMACODEFLASH_STAT_ERR;
        Fota_LzmaCodeFlashWriteCancelReq(LZMACODEFLASH_WRITE_CANCEL_OFF);
      }
      else
      {
        Lul_TargetLength = LZMADECOMPBUFFSIZE - rul_RemainLength;
        /* polyspace-begin DEFECT:PTR_CAST [Justified:Medium] "The integer value represents the register address. It should be casted to an address so that
         * the register value can be read via the address" */
        /* polyspace-begin MISRA-C3:11.3 [Not a defect:Medium] "AUTOEVER_MISRA_11_3. This type caseting for OSS. This code has already been verified and no impact of this rule violation"	*/
        ret_FOTA = Fota_LzmaDecompGetData(&raub_LzmaDecmpBuf[rul_RemainLength], (UInt32 *)&Lul_TargetLength);
        /* polyspace-end MISRA-C3:11.3 [Not a defect:Medium] "AUTOEVER_MISRA_11_3. This type caseting for OSS. This code has already been verified and no impact of this rule violation"	*/
        /* polyspace-end DEFECT:PTR_CAST [Justified:Medium] "The integer value represents the register address. It should be casted to an address so that
         * the register value can be read via the address" */

        if(LZMADECMPMAXCNT < rul_DecompCallCnt)
        {
          genLzmaCodeFlashWriteState = LZMACODEFLASH_STAT_ERR;
          #if (FOTA_DEV_ERROR_DETECT == STD_ON)
            /* Report Det Error */
            Fota_DetReportErr(FOTA_MODULE_ID, FOTA_INSTANCE_ID,
              FOTA_LZMA_CODE_FLASH_WRITE_MAIN_SID, FOTA_E_LZMA_MAX_CALLCNT_ERR, FOTA_ZERO);
          #endif
        }
        else
        {
          rul_DecompCallCnt++;

          if((ret_FOTA == FOTA_DECOMP_REMAINED_INBUFF_OK)||
             (ret_FOTA == FOTA_DECOMP_FINSH_BLOCK_OK    )||
             (ret_FOTA == FOTA_DECOMP_FINSH_ALL_OK      ))
          {
            Lul_TargetLength        += rul_RemainLength;
            rul_DecompLenFlashAlign = ((uint32)Lul_TargetLength/LZMAPAGESIZE)*LZMAPAGESIZE;
            rul_RemainLength        = ((uint32)Lul_TargetLength%LZMAPAGESIZE);

            if(ret_FOTA == FOTA_DECOMP_FINSH_ALL_OK)
            {
              if(rul_RemainLength>0UL)
              {
                rul_DecompLenFlashAlign += rul_RemainLength;
                if(rul_DecompLenFlashAlign > LZMADECOMPBUFFSIZE)
                {
                  rul_DecompLenFlashAlign = LZMADECOMPBUFFSIZE;
                }
              }
            }

            if(rul_DecompLenFlashAlign>0UL)
            {
              if(E_OK==Fota_PflsWriteRequest(Fota_MemoryInstance, rul_WriteStartAddr, \
                         raub_LzmaDecmpBuf, rul_DecompLenFlashAlign))
              {
                if(ret_FOTA==FOTA_DECOMP_REMAINED_INBUFF_OK)
                {
                  genLzmaCodeFlashWriteState = LZMACODEFLASH_STAT_WRITE_CHK_REMAIN;
                }
                else
                {
                  genLzmaCodeFlashWriteState = LZMACODEFLASH_STAT_WRITE_CHK_FINAL;
                }
              }
              else
              {
                genLzmaCodeFlashWriteState = LZMACODEFLASH_STAT_ERR;
                #if (FOTA_DEV_ERROR_DETECT == STD_ON)
                  /* Report Det Error */
                  Fota_DetReportErr(FOTA_MODULE_ID, FOTA_INSTANCE_ID,
                    FOTA_LZMA_CODE_FLASH_WRITE_MAIN_SID, FOTA_E_LZMA_PFLS_WRITE_FAILED, FOTA_ZERO);
                #endif
              }
            }
            else
            {
              if(rul_RemainLength>0UL)
              {
                (void)FOTA_MEMCPY(raub_TempDecompBuff,&raub_LzmaDecmpBuf[rul_DecompLenFlashAlign], rul_RemainLength);
                (void)FOTA_MEMCPY(raub_LzmaDecmpBuf  ,raub_TempDecompBuff, rul_RemainLength);
              }
              genLzmaCodeFlashWriteState = LZMACODEFLASH_STAT_END;
            }
          }
          else
          {
            genLzmaCodeFlashWriteState = LZMACODEFLASH_STAT_ERR;
            #if (FOTA_DEV_ERROR_DETECT == STD_ON)
              /* Report Det Error */
              Fota_DetReportErr(FOTA_MODULE_ID, FOTA_INSTANCE_ID,
                FOTA_LZMA_CODE_FLASH_WRITE_MAIN_SID, FOTA_E_LZMA_DECOMP_FAILED, FOTA_ZERO);
            #endif
          }
        }
      }

    break;

    case LZMACODEFLASH_STAT_WRITE_CHK_REMAIN:

      jobResult = Fota_PflsGetJobResult(Fota_MemoryInstance);

      if(jobResult == MEM_JOB_OK)
      {
        if(rul_RemainLength <= LZMAPAGESIZE)
        {
          if (rul_RemainLength > 0UL)
          {
            (void)FOTA_MEMCPY(raub_TempDecompBuff,&raub_LzmaDecmpBuf[rul_DecompLenFlashAlign], rul_RemainLength);
            (void)FOTA_MEMCPY(raub_LzmaDecmpBuf  ,raub_TempDecompBuff, rul_RemainLength);
          }
          rul_WriteStartAddr+=rul_DecompLenFlashAlign;
          genLzmaCodeFlashWriteState = LZMACODEFLASH_STAT_WRITE_SEND_CMD;
        }
        else
        {
          genLzmaCodeFlashWriteState = LZMACODEFLASH_STAT_ERR;
          #if (FOTA_DEV_ERROR_DETECT == STD_ON)
            /* Report Det Error */
            Fota_DetReportErr(FOTA_MODULE_ID, FOTA_INSTANCE_ID,
              FOTA_LZMA_CODE_FLASH_WRITE_MAIN_SID, FOTA_E_LZMA_LENGTH_CHK_FAILED, FOTA_ZERO);
          #endif
        }
      }
      else if(jobResult == MEM_JOB_FAILED)
      {
        genLzmaCodeFlashWriteState = LZMACODEFLASH_STAT_ERR;
        #if (FOTA_DEV_ERROR_DETECT == STD_ON)
          /* Report Det Error */
          Fota_DetReportErr(FOTA_MODULE_ID, FOTA_INSTANCE_ID,
            FOTA_LZMA_CODE_FLASH_WRITE_MAIN_SID, FOTA_E_LZMA_PFLS_WRITE_FAILED, FOTA_ZERO);
        #endif
      }
      else
      {
        (void)0;
        /* Do nothing */
      }

    break;

    case LZMACODEFLASH_STAT_WRITE_CHK_FINAL:

      jobResult = Fota_PflsGetJobResult(Fota_MemoryInstance);

      if(jobResult == MEM_JOB_OK)
      {
        if(rul_RemainLength <= LZMAPAGESIZE)
        {
          if (rul_RemainLength > 0UL)
          {
            (void)FOTA_MEMCPY(raub_TempDecompBuff,&raub_LzmaDecmpBuf[rul_DecompLenFlashAlign], rul_RemainLength);
            (void)FOTA_MEMCPY(raub_LzmaDecmpBuf  ,raub_TempDecompBuff, rul_RemainLength);
          }
          rul_WriteStartAddr += rul_DecompLenFlashAlign;
          genLzmaCodeFlashWriteState = LZMACODEFLASH_STAT_END;
        }
        else
        {
          genLzmaCodeFlashWriteState = LZMACODEFLASH_STAT_ERR;
          #if (FOTA_DEV_ERROR_DETECT == STD_ON)
            /* Report Det Error */
            Fota_DetReportErr(FOTA_MODULE_ID, FOTA_INSTANCE_ID,
              FOTA_LZMA_CODE_FLASH_WRITE_MAIN_SID, FOTA_E_LZMA_LENGTH_CHK_FAILED, FOTA_ZERO);
          #endif
        }
      }
      else if(jobResult == MEM_JOB_FAILED)
      {
        genLzmaCodeFlashWriteState = LZMACODEFLASH_STAT_ERR;
        #if (FOTA_DEV_ERROR_DETECT == STD_ON)
          /* Report Det Error */
          Fota_DetReportErr(FOTA_MODULE_ID, FOTA_INSTANCE_ID,
            FOTA_LZMA_CODE_FLASH_WRITE_MAIN_SID, FOTA_E_LZMA_PFLS_WRITE_FAILED, FOTA_ZERO);
        #endif
      }
      else
      {
        (void)0;
        /* Do nothing */
      }

    break;

    case LZMACODEFLASH_STAT_END:
      Fota_LzmaCodeFlashWriteEnd_Cbk();
    break;

    case LZMACODEFLASH_STAT_ERR:
    default:
      Fota_LzmaCodeFlashWriteErr_Cbk();
    break;
  }
}
/* polyspace-end CODE-METRIC:VG,LEVEL,CALLS,FXLN [Justified:Low] "High risk of code changes: Changes have wide impact" */

/*******************************************************************************
** Function Name        : Fota_LzmaCodeFlashWriteInit                         **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function to change the state for Lzma Flash init    **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Reentrant                                       **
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
** Remarks              : Global Variable(s)  :                               **
**                        genLzmaCodeFlashWriteState                          **
**                        genFota_LzmaCodeWriteReport                         **
**                        Function(s) invoked :                               **
**                        Fota_LzmaCodeFlashWriteCancelReq                    **
*******************************************************************************/
FUNC(void, FOTA_CODE) Fota_LzmaCodeFlashWriteInit(void)
{
  genLzmaCodeFlashWriteState        = LZMACODEFLASH_STAT_INACTIVE;
  genFota_LzmaCodeWriteReport       = LZMACODEFLASH_WRITE_REPORT_ERR;

  Fota_LzmaCodeFlashWriteCancelReq(LZMACODEFLASH_WRITE_CANCEL_OFF);
}

/*******************************************************************************
** Function Name        : Fota_LzmaCodeFlashWriteStart                        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function to change the state for Lzma flash write   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Fota_LzmaWrite_ReturnType ret_val                   **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        genLzmaCodeFlashWriteState                          **
**                        genFota_LzmaCodeWriteReport                         **
**                        Function(s) invoked :                               **
**                        Fota_LzmaCodeFlashWriteCancelReq                    **
*******************************************************************************/
FUNC(Fota_LzmaWrite_ReturnType, FOTA_CODE) Fota_LzmaCodeFlashWriteStart(void)
{
  Fota_LzmaWrite_ReturnType ret_val = LZMACODEFLASH_WRITE_ERR;

  Fota_LzmaCodeFlashWriteCancelReq(LZMACODEFLASH_WRITE_CANCEL_OFF);

  if(genLzmaCodeFlashWriteState==LZMACODEFLASH_STAT_INACTIVE)
  {
    genFota_LzmaCodeWriteReport     = LZMACODEFLASH_WRITE_REPORT_WAIT;
    genLzmaCodeFlashWriteState      = LZMACODEFLASH_STAT_START;
    ret_val = LZMACODEFLASH_WRITE_OK;
  }
  else
  {
    ret_val = LZMACODEFLASH_WRITE_ERR;
    #if (FOTA_DEV_ERROR_DETECT == STD_ON)
      /* Report Det Error */
      Fota_DetReportErr(FOTA_MODULE_ID, FOTA_INSTANCE_ID,
        FOTA_MAIN_FUNCTION_SID, FOTA_E_LZMA_WRITE_STAT_ERR, FOTA_ZERO);
    #endif
  }
  return ret_val;
}

/*******************************************************************************
** Function Name        : Fota_LzmaCodeFlashWriteResultChk                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function to get the Lzma flash write result state   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Fota_LzmaWrite_ReportType                           **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        genFota_LzmaCodeWriteReport                         **
**                        Function(s) invoked :                               **
**                        None                                                **
*******************************************************************************/
FUNC(Fota_LzmaWrite_ReportType, FOTA_CODE) Fota_LzmaCodeFlashWriteResultChk(void)
{
  return genFota_LzmaCodeWriteReport;
}

/*******************************************************************************
** Function Name        : Fota_LzmaCodeFlashWriteEnd_Cbk                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function to change the states to normal end state   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Reentrant                                       **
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
** Remarks              : Global Variable(s)  :                               **
**                        genLzmaCodeFlashWriteState                          **
**                        genFota_LzmaCodeWriteReport                         **
**                        Function(s) invoked :                               **
**                        None                                                **
*******************************************************************************/
static FUNC(void, FOTA_CODE) Fota_LzmaCodeFlashWriteEnd_Cbk(void)
{
  genLzmaCodeFlashWriteState      = LZMACODEFLASH_STAT_INACTIVE;
  genFota_LzmaCodeWriteReport     = LZMACODEFLASH_WRITE_REPORT_FINISHED;
}

/*******************************************************************************
** Function Name        : Fota_LzmaCodeFlashWriteErr_Cbk                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function to change the states to abnormal err state **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Reentrant                                       **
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
** Remarks              : Global Variable(s)  :                               **
**                        genLzmaCodeFlashWriteState                          **
**                        genFota_LzmaCodeWriteReport                         **
**                        Function(s) invoked :                               **
**                        None                                                **
*******************************************************************************/
static FUNC(void, FOTA_CODE) Fota_LzmaCodeFlashWriteErr_Cbk(void)
{
  genLzmaCodeFlashWriteState      = LZMACODEFLASH_STAT_INACTIVE;
  genFota_LzmaCodeWriteReport     = LZMACODEFLASH_WRITE_REPORT_ERR;
}

/*******************************************************************************
** Function Name        : Fota_LzmaCodeFlashWriteCancelReq                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function to set state to cancel request state       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Reentrant                                       **
**                                                                            **
** Input Parameters     : reqType                                             **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        genLzmaCodeFlashWriteCancelState                    **
**                        Function(s) invoked :                               **
**                        None                                                **
*******************************************************************************/
FUNC(void, FOTA_CODE) Fota_LzmaCodeFlashWriteCancelReq(Fota_LzmaWrite_CancelStatType reqType)
{
  genLzmaCodeFlashWriteCancelState = reqType;
}

/*******************************************************************************
** Function Name        : Fota_LzmaCodeFlashWriteCancelReqStateChk            **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function to get state of cancel request state       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Fota_LzmaWrite_CancelStatType                       **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        genLzmaCodeFlashWriteCancelState                    **
**                        Function(s) invoked :                               **
**                        None                                                **
*******************************************************************************/
FUNC(Fota_LzmaWrite_CancelStatType, FOTA_CODE) Fota_LzmaCodeFlashWriteCancelReqStateChk(void)
{
  return genLzmaCodeFlashWriteCancelState;
}

#define Fota_STOP_SEC_CODE
#include "Fota_MemMap.h"

#endif /* if FOTA_LZMA_USED is STD_ON */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
