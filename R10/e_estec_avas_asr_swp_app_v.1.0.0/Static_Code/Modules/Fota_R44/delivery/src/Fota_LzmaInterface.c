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
**  SRC-MODULE: Fota_LzmaInterface.c                                          **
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

/* polyspace-begin CWE:1071 [Not a defect:Low] "depending on generated code" */
/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
static Fota_LzmaFlash_InitType rue_LzmaInitialized = LZMAFLASH_DEINITIALIZED;
static Fota_LzmaFlash_BlockStartType rue_LzmaBlockStart = LZMAFLASH_BLOCKSTART;

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#define Fota_START_SEC_CODE
#include "Fota_MemMap.h"
/*******************************************************************************
** Function Name        : Fota_LzmaFlashInit                                  **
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
**                        rue_LzmaInitialized                                 **
**                        Function(s) invoked :                               **
**                        Fota_LzmaCodeFlashWriteInit                         **
*******************************************************************************/
FUNC(void, FOTA_CODE) Fota_LzmaFlashInit(void)
{
  if(rue_LzmaInitialized!=LZMAFLASH_INITIALIZED)
  {
	  Fota_LzmaCodeFlashWriteInit();
	  rue_LzmaInitialized = LZMAFLASH_INITIALIZED;
  }
}

/*******************************************************************************
** Function Name        : Fota_LzmaFlashDeinit                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function to change the state for Lzma Flash deinit  **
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
**                        rue_LzmaInitialized                                 **
**                        Function(s) invoked :                               **
**                        None                                                **
*******************************************************************************/
FUNC(void, FOTA_CODE) Fota_LzmaFlashDeinit(void)
{
	rue_LzmaInitialized = LZMAFLASH_DEINITIALIZED;
}

/*******************************************************************************
** Function Name        : Fota_LzmaBlockStart                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function to change the Block State for              **
**                        write the first block                               **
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
**                        rue_LzmaBlockStart                                  **
**                        Function(s) invoked :                               **
**                        None                                                **
*******************************************************************************/
FUNC(void, FOTA_CODE) Fota_LzmaBlockStart(void)
{
	rue_LzmaBlockStart = LZMAFLASH_BLOCKSTART;
}

/*******************************************************************************
** Function Name        : Fota_LzmaFlashMain                                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function to interfacing the main function of        **
**                        Lzma flash write                                    **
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
**                        rue_LzmaInitialized                                 **
**                        Function(s) invoked :                               **
**                        Fota_LzmaCodeFlashWriteMain                         **
*******************************************************************************/
FUNC(void, FOTA_CODE) Fota_LzmaFlashMain(void)
{
  if(rue_LzmaInitialized == LZMAFLASH_INITIALIZED)
  {
    Fota_LzmaCodeFlashWriteMain();
  }
}

/*******************************************************************************
** Function Name        : Fota_LzmaWriteRequest                               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function to request decompress and flash write      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Reentrant                                       **
**                                                                            **
** Input Parameters     : rul_WriteStartAddr                                  **
**                        rup_Write_buff                                      **
**                        rul_write_size                                      **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType en_ret                               **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        rue_LzmaInitialized                                 **
**                        gstLzmaCodeFlashWriteCmd                            **
**                        rue_LzmaBlockStart                                  **
**                        Function(s) invoked :                               **
**                        Fota_LzmaCodeFlashWriteStart                        **
**                        Fota_DetReportErr                                   **
*******************************************************************************/
FUNC(Std_ReturnType, FOTA_CODE) Fota_LzmaWriteRequest(
  VAR(uint32, AUTOMATIC) rul_WriteStartAddr,
  P2CONST(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) rup_Write_buff,
  VAR(uint32, AUTOMATIC) rul_write_size)
{
  Std_ReturnType en_ret = E_NOT_OK;

  if(rue_LzmaInitialized == LZMAFLASH_INITIALIZED)
  {
    gstLzmaCodeFlashWriteCmd.rul_LzmaWriteaddr      = rul_WriteStartAddr;
    gstLzmaCodeFlashWriteCmd.rul_LzmaWritecnt       = rul_write_size;
    gstLzmaCodeFlashWriteCmd.rup_LzmaWritebuff      = rup_Write_buff;

    if(rue_LzmaBlockStart == LZMAFLASH_BLOCKSTART)
    {
    	gstLzmaCodeFlashWriteCmd.LzmaCodeFlash_WriteFirstBlockFlag=	LZMACODEFLASH_WRITE_FIRSTBLOCK;
    	rue_LzmaBlockStart = LZMAFLASH_BLOCKCONSECUTE;
    }
    else
    {
    	gstLzmaCodeFlashWriteCmd.LzmaCodeFlash_WriteFirstBlockFlag=	LZMACODEFLASH_WRITE_CONSECUTEBLOCK;
    }

    if(Fota_LzmaCodeFlashWriteStart()==LZMACODEFLASH_WRITE_OK) { en_ret = E_OK; }
  }
  else
  {
    #if (FOTA_DEV_ERROR_DETECT == STD_ON)
      /* Report Det Error */
      Fota_DetReportErr(FOTA_MODULE_ID, FOTA_INSTANCE_ID,
        FOTA_LZMA_WRITE_REQUEST_SID, FOTA_E_LZMA_UNINIT, FOTA_ZERO);
    #endif
  }

  return en_ret;
}

/*******************************************************************************
** Function Name        : Fota_LzmaWriteResult                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function to get result decompress and flash write   **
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
** Return parameter     : Mem_76_Pfls_JobResultType en_report                 **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        None                                                **
**                        Function(s) invoked :                               **
**                        Fota_LzmaCodeFlashWriteResultChk                    **
*******************************************************************************/
FUNC(Mem_76_Pfls_JobResultType, FOTA_CODE) Fota_LzmaWriteResult(void)
{

  Fota_LzmaWrite_ReportType en_write_report;
  Mem_76_Pfls_JobResultType     en_report;
  
  en_write_report = Fota_LzmaCodeFlashWriteResultChk();
  if     (en_write_report == LZMACODEFLASH_WRITE_REPORT_WAIT)    {en_report = MEM_JOB_PENDING;}
  else if(en_write_report == LZMACODEFLASH_WRITE_REPORT_FINISHED){en_report = MEM_JOB_OK;     }
  else if(en_write_report == LZMACODEFLASH_WRITE_REPORT_ERR)     {en_report = MEM_JOB_FAILED; }
  else                                                           {en_report = MEM_JOB_FAILED; }

  return en_report;
}

/*******************************************************************************
** Function Name        : Fota_LzmaCancelReq                                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function to request cancel the decompress process   **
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
**                        None                                                **
**                        Function(s) invoked :                               **
**                        Fota_LzmaCodeFlashWriteCancelReq                    **
*******************************************************************************/
FUNC(void, FOTA_CODE) Fota_LzmaCancelReq(void)
{
	Fota_LzmaCodeFlashWriteCancelReq(LZMACODEFLASH_WRITE_CANCEL_ON);
}

#define Fota_STOP_SEC_CODE
#include "Fota_MemMap.h"

#endif /* if FOTA_LZMA_USED is STD_ON */
/* polyspace-end CWE:1071 [Not a defect:Low] "depending on generated code" */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
