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
**  SRC-MODULE: Fota_LzmaApi.c                                                **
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
#include "Fota_LzmaApi.h"
#include "Fota_LzmaInterface.h"
#if (FOTA_LZMA_USED == STD_ON)

/* polyspace-begin CWE:1071 [Not a defect:Low] "depending on generated code" */
/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
#define Fota_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Fota_MemMap.h"
Byte Prob_Buf[PROB_BUFFER_SIZE];
Byte Dictionary[DIC_BUFFER_SIZE];
#define Fota_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Fota_MemMap.h"

#define Fota_START_SEC_CONST_UNSPECIFIED
#include "Fota_MemMap.h"
const Byte *paub_CompDataBuff;
#define Fota_STOP_SEC_CONST_UNSPECIFIED
#include "Fota_MemMap.h"

static ISzAlloc alloc;
static CLzmaDec SSL_Dec_State;
static Byte  raub_LzmaHeader[LZMA_PROPS_SIZE + LZMA_FILESIZE_BYTE];
static UInt32 rul_DecompRemainSize;

static UInt32 rul_compInDataSize;
static UInt32 rul_compInPos;
static Fota_DecompProcState Fota_LzmaExpectState=FOTA_LZMADECOMPDEFAULT;

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
FUNC(void, FOTA_CODE) Fota_LzmaDecompMemInit(void);
FUNC(Fota_DecompInitState, FOTA_CODE) Fota_LzmaDecompHeaderParse(const uint8 *paud_inBuff);

#define Fota_START_SEC_CODE
#include "Fota_MemMap.h"
/*******************************************************************************
** Function Name        : Fota_LzmaDecompSetDataFirst                         **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Set the first data of the sequence for decompress   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Reentrant                                       **
**                                                                            **
** Input Parameters     : paub_rx_buff                                        **
**                        rul_inDataSize                                      **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Fota_DecompInitState rub_RetVal                     **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        rul_compInDataSize                                  **
**                        paub_CompDataBuff                                   **
**                        rul_compInPos                                       **
**                        Fota_LzmaExpectState                                **
**                        Function(s) invoked :                               **
**                        Fota_LzmaDecompMemInit                              **
**                        Fota_LzmaDecompHeaderParse                          **
**                        Fota_DetReportErr                                   **
*******************************************************************************/
FUNC(Fota_DecompInitState, FOTA_CODE) Fota_LzmaDecompSetDataFirst(
  const Byte *paub_rx_buff,
  UInt32 rul_inDataSize)
{
  Fota_DecompInitState rub_RetVal=FOTA_INIT_OK;

  /* Memory Init */
  Fota_LzmaDecompMemInit();
  /* Read & parse header */
  rub_RetVal = Fota_LzmaDecompHeaderParse(paub_rx_buff);
  if(rub_RetVal == FOTA_INIT_OK)
  {
    /* input data block length except header*/
    rul_compInDataSize = rul_inDataSize - (LZMA_PROPS_SIZE + LZMA_FILESIZE_BYTE);
    /* input data array setup except header */
    paub_CompDataBuff = &paub_rx_buff[LZMA_PROPS_SIZE + LZMA_FILESIZE_BYTE];
    /* compInPos int */
    rul_compInPos = 0UL;

    Fota_LzmaExpectState = FOTA_LZMDDECOMPGETDATA;
  }
  #if (FOTA_DEV_ERROR_DETECT == STD_ON)
  else
  {
    /* Report Det Error */
    Fota_DetReportErr(FOTA_MODULE_ID, FOTA_INSTANCE_ID,
      FOTA_LZMA_DECOMP_SET_DATA_FIRST_SID, FOTA_E_LZMA_INIT_FAILED, FOTA_ZERO);
  }
  #endif

  return rub_RetVal;
}

/*******************************************************************************
** Function Name        : Fota_LzmaDecompSetDataConsequte                     **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Set the subsequent data of the sequence             **
**                        for decompress                                      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Reentrant                                       **
**                                                                            **
** Input Parameters     : paub_rx_buff                                        **
**                        rul_inDataSize                                      **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Fota_DecompInitState rub_RetVal                     **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Fota_LzmaExpectState                                **
**                        rul_compInDataSize                                  **
**                        paub_CompDataBuff                                   **
**                        rul_compInPos                                       **
**                        Function(s) invoked :                               **
**                        Fota_DetReportErr                                   **
*******************************************************************************/
FUNC(Fota_DecompInitState, FOTA_CODE) Fota_LzmaDecompSetDataConsequte(
  const Byte *paub_rx_buff,
  UInt32 rul_inDataSize)
{
  Fota_DecompInitState rub_RetVal=FOTA_INIT_OK;

  if(Fota_LzmaExpectState == FOTA_LZMADECOMPSETDATACONSEQUTE)
  {
    /* input data array setup */
    /* polyspace-begin MISRA-C3:18.6 [Justified:Low] "This pointer is just used for global array variable"	*/
    paub_CompDataBuff = paub_rx_buff;
    /* polyspace-end MISRA-C3:18.6 [Justified:Low] "This pointer is just used for global array variable"	*/
    /* input data block length */
    rul_compInDataSize = rul_inDataSize;
    /* compInPos init */
    rul_compInPos = 0UL;

    Fota_LzmaExpectState = FOTA_LZMDDECOMPGETDATA;
  }
  else
  {
    rub_RetVal = FOTA_INIT_SEQUENCE_ERR;
    #if (FOTA_DEV_ERROR_DETECT == STD_ON)
      /* Report Det Error */
      Fota_DetReportErr(FOTA_MODULE_ID, FOTA_INSTANCE_ID,
        FOTA_LZMA_DECOMP_SET_DATA_CONSEQUTE_SID, FOTA_E_LZMA_SEQUENCE_ERR, FOTA_ZERO);
    #endif
  }
  return rub_RetVal;
}

/*******************************************************************************
** Function Name        : Fota_LzmaDecompGetData                              **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Get the decompressed data                           **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Reentrant                                       **
**                                                                            **
** Input Parameters     : paub_out_buff                                       **
**                                                                            **
** InOut parameter      : prul_outDataSize                                    **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Fota_DecompSeqState rub_RetVal                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Fota_LzmaExpectState                                **
**                        rul_compInDataSize                                  **
**                        paub_CompDataBuff                                   **
**                        rul_compInPos                                       **
**                        SSL_Dec_State                                       **
**                        rul_DecompRemainSize                                **
**                        Function(s) invoked :                               **
**                        LzmaDec_DecodeToBuf                                 **
**                        Fota_DetReportErr                                   **
*******************************************************************************/
FUNC(Fota_DecompSeqState, FOTA_CODE) Fota_LzmaDecompGetData(
  Byte *paub_out_buff,
  UInt32 *prul_outDataSize)
{
  SRes res;
  Fota_DecompSeqState rub_RetVal=FOTA_DECOMP_FINSH_BLOCK_OK;
  ELzmaFinishMode finishMode;
  ELzmaStatus status;
  UInt32 rul_compinDataRemainSize;
  UInt32 rul_compinDataResultSize;


  if(Fota_LzmaExpectState == FOTA_LZMDDECOMPGETDATA)
  {
    rul_compinDataRemainSize = rul_compInDataSize - rul_compInPos;
    rul_compinDataResultSize = rul_compinDataRemainSize;


    if (rul_DecompRemainSize <= *prul_outDataSize)
    {
      *prul_outDataSize = (UInt32)rul_DecompRemainSize;
      finishMode = LZMA_FINISH_END;
    }
    else
    {
      finishMode = LZMA_FINISH_ANY;
    }

    /*Misra Rule 17.4 8.1? : This Code is made by User's Intents*/
    res = LzmaDec_DecodeToBuf(&SSL_Dec_State, (Byte *)paub_out_buff, prul_outDataSize, \
            &paub_CompDataBuff[rul_compInPos], &rul_compinDataResultSize, finishMode, &status);

    rul_compInPos        += rul_compinDataResultSize;
    rul_DecompRemainSize -= *prul_outDataSize;

    if(res == SZ_OK)
    {
      if(rul_DecompRemainSize==0)
      {
        rub_RetVal = FOTA_DECOMP_FINSH_ALL_OK;
        Fota_LzmaExpectState = FOTA_LZMADECOMPDEFAULT;
      }
      else if(rul_compinDataResultSize < rul_compinDataRemainSize)
      {
        rub_RetVal = FOTA_DECOMP_REMAINED_INBUFF_OK;
        Fota_LzmaExpectState = FOTA_LZMDDECOMPGETDATA;
      }
      else if(rul_compinDataResultSize == rul_compinDataRemainSize)
      {
        rub_RetVal = FOTA_DECOMP_FINSH_BLOCK_OK;
        Fota_LzmaExpectState = FOTA_LZMADECOMPSETDATACONSEQUTE;
      }
      else
      {
        rub_RetVal = FOTA_DECOMP_FAIL;
        Fota_LzmaExpectState = FOTA_LZMADECOMPDEFAULT;
        #if (FOTA_DEV_ERROR_DETECT == STD_ON)
        /* Report Det Error */
        Fota_DetReportErr(FOTA_MODULE_ID, FOTA_INSTANCE_ID,
          FOTA_LZMA_DECOMP_GET_DATA_SID, FOTA_E_LZMA_DECOMP_FAILED, FOTA_ZERO);
        #endif
      }
    }
    else
    {
      rub_RetVal = FOTA_DECOMP_INSIZE_ERR;
      Fota_LzmaExpectState = FOTA_LZMADECOMPDEFAULT;
      #if (FOTA_DEV_ERROR_DETECT == STD_ON)
      /* Report Det Error */
      Fota_DetReportErr(FOTA_MODULE_ID, FOTA_INSTANCE_ID,
        FOTA_LZMA_DECOMP_GET_DATA_SID, FOTA_E_LZMA_DECODE_BUF_FAILED, FOTA_ZERO);
      #endif
    }
  }
  else
  {
    rub_RetVal = FOTA_DECOMP_SEQUENCE_ERR;
    Fota_LzmaExpectState = FOTA_LZMADECOMPDEFAULT;
    #if (FOTA_DEV_ERROR_DETECT == STD_ON)
    /* Report Det Error */
    Fota_DetReportErr(FOTA_MODULE_ID, FOTA_INSTANCE_ID,
      FOTA_LZMA_DECOMP_GET_DATA_SID, FOTA_E_LZMA_SEQUENCE_ERR, FOTA_ZERO);
    #endif
  }
  return rub_RetVal;
}

/*******************************************************************************
** Function Name        : Fota_LzmaDecompMemInit                              **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Init the memory for using decomp Api                **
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
**                        Prob_Buf                                            **
**                        Dictionary                                          **
**                        Function(s) invoked :                               **
**                        None                                                **
*******************************************************************************/
FUNC(void, FOTA_CODE) Fota_LzmaDecompMemInit(void)
{
  /* memory init */
  FOTA_MEMSET((Byte *)Prob_Buf, 0x00, sizeof(Prob_Buf));
  FOTA_MEMSET((Byte *)Dictionary, 0x00, sizeof(Dictionary));
}

/*******************************************************************************
** Function Name        : Fota_LzmaDecompHeaderParse                          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Parse and validate the Lzma header and              **
**                        allocate the memory for prob buff and dictionary    **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Reentrant                                       **
**                                                                            **
** Input Parameters     : paud_inBuff                                         **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Fota_DecompInitState rub_RetVal                     **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        raub_LzmaHeader                                     **
**                        rul_DecompRemainSize                                **
**                        SSL_Dec_State                                       **
**                        alloc                                               **
**                        Function(s) invoked :                               **
**                        LzmaDec_Construct                                   **
**                        LzmaDec_Allocate                                    **
**                        LzmaDec_Init                                        **
*******************************************************************************/
FUNC(Fota_DecompInitState, FOTA_CODE) Fota_LzmaDecompHeaderParse(const uint8 *paud_inBuff)
{
  Fota_DecompInitState rub_RetVal;
  UInt32 Reserved_DecompSize = 0UL;
  static UInt32 rul_DecompTotalSize;

  (void)FOTA_MEMCPY(raub_LzmaHeader,paud_inBuff,sizeof(raub_LzmaHeader));  /*Misra Rule 3.1 11.3 : This Code is made by User's Intents*/
  /* unpacksize read */

  /* data size is less then 4Gbyte */
  rul_DecompTotalSize = ((uint32)raub_LzmaHeader[LZMA_PROPS_SIZE  ]    )|
                        ((uint32)raub_LzmaHeader[LZMA_PROPS_SIZE+1]<<8 )|
                        ((uint32)raub_LzmaHeader[LZMA_PROPS_SIZE+2]<<16)|
                        ((uint32)raub_LzmaHeader[LZMA_PROPS_SIZE+3]<<24);

  Reserved_DecompSize = ((uint32)raub_LzmaHeader[LZMA_PROPS_SIZE+4]    )|
                        ((uint32)raub_LzmaHeader[LZMA_PROPS_SIZE+5]<<8 )|
                        ((uint32)raub_LzmaHeader[LZMA_PROPS_SIZE+6]<<16)|
                        ((uint32)raub_LzmaHeader[LZMA_PROPS_SIZE+7]<<24);

  /* DecompRemainSize Init */
  rul_DecompRemainSize = rul_DecompTotalSize;
  /* SSL_Dec_State Init */
  LzmaDec_Construct(&SSL_Dec_State);

  if (SZ_OK == LzmaDec_Allocate(&SSL_Dec_State, raub_LzmaHeader, LZMA_PROPS_SIZE, &alloc))
  {
    (void)LzmaDec_Init(&SSL_Dec_State);  /*Misra Rule 8.1 ? : This Code is made by User's Intents*/

    if (SSL_Dec_State.dicBufSize != DIC_BUFFER_SIZE) /* dicSize over */
    {
      rub_RetVal = FOTA_INIT_FORMAT_INVALID;
    } 
    else if (!((SSL_Dec_State.prop.lc == LZMA_PROP_LC) &&
               (SSL_Dec_State.prop.lp == LZMA_PROP_LP) &&
               (SSL_Dec_State.prop.pb == LZMA_PROP_PB))) /* lzma prob comfiguration valid check */
    {
      rub_RetVal = FOTA_INIT_FORMAT_INVALID;
    } 
    else if (Reserved_DecompSize != 0x00000000UL) /* high 4byte should be 0 */
    {
      rub_RetVal = FOTA_INIT_FORMAT_INVALID;
    } 
    else if (!((rul_DecompTotalSize >= LZMA_VALID_SIZE_MIN) && 
               (rul_DecompTotalSize <= LZMA_VALID_SIZE_MAX))) /* out of memory check */
    {
      rub_RetVal = FOTA_INIT_FORMAT_INVALID;
    }
    else
    {
      rub_RetVal = FOTA_INIT_OK;
    }
  }
  else
  {
    /* memory allocation fail */
    rub_RetVal = FOTA_INIT_MEM_ALLOC_FAILED;
  }
  return rub_RetVal;
}
#define Fota_STOP_SEC_CODE
#include "Fota_MemMap.h"

#endif /* if FOTA_LZMA_USED is STD_ON */
/* polyspace-end CWE:1071 [Not a defect:Low] "depending on generated code" */
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
