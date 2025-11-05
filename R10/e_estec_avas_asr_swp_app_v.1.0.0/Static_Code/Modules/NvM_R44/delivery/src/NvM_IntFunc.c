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
**  SRC-MODULE: NvM_IntFunc.c                                                 **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR NvM Module                                            **
**                                                                            **
**  PURPOSE   : Internal Function Definitions of NVRAM Module                 **
**              NvM_ByteOrderDispatch16                                       **
**              NvM_ReOrderByte16                                             **
**              NvM_ByteOrderDispatch32                                       **
**              NvM_ReOrderByte32                                             **
**              NvM_CalculateCRCStaticID                                      **
**              NvM_CompareCRCSID                                             **
**              NvM_CalcBlkNumber                                             **
**              NvM_EndProcessBlock                                           **
**              NvM_UpdateRamStateStatus                                      **
**              NvM_CalculateCrcOffset                                        **
**              NvM_StoreCrcOffset                                            **
**              NvM_CheckConfigId                                             **
**              NvM_StdQueueRead                                              **
**              NvM_StdQueuePosClear                                          **
**              NvM_ImmQueuePosClear                                          **
**              NvM_UpdateGlobalVars                                          **
**              NvM_ProcessEraseInvalidBlk                                    **
**              NvM_ProcessFirstInitAllBlocks                                 **
**              NvM_ProcessReadAllBlocks                                      **
**              NvM_ProcessReadBlock                                          **
**              NvM_ProcessRestoreBlock                                       **
**              NvM_ScanQueue                                                 **
**              NvM_StdQueueWrite                                             **
**              NvM_StdQueueCancel                                            **
**              NvM_ImmQueueCancel                                            **
**              NvM_ImmQueueRead                                              **
**              NvM_ImmQueueWrite                                             **
**              NvM_ProcessValidateAllBlocks                                  **
**              NvM_ProcessWriteBlock                                         **
**              NvM_ProcessWriteAllBlocks                                     **
**              NvM_ProcessImmdWrite                                          **
**              NvM_CalculateCRC                                              **
**              NvM_CompareCrcMechanism                                       **
**              NvM_FirstInitAllProcess                                       **
**              NvM_ReadAllProcess                                            **
**              NvM_WriteAllProcess                                           **
**              NvM_ValidateAllProcess                                        **
**              NvM_ProcessWriteVerify                                        **
**              NvM_WriteProcessNvBlock                                       **
**              NvM_SubWriteProcessNvBlock                                    **
**              NvM_WriteNvBlockProcess                                       **
**              NvM_RestoreBlockProcess                                       **
**              NvM_ProcessReadStart                                          **
**              NvM_ProcessReadNvBlock                                        **
**              NvM_ProcessReadNotOkJob                                       **
**              NvM_ProcessReadOkJob                                          **
**              NvM_MainFunctionMultiProcess                                  **
**              NvM_MainFunctionProcessImmediate                              **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: no                                           **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision    Date          By          Description                          **
********************************************************************************
** 0.0.1       19-Dec-2019    VinhLV5     Initial version                     **
** 0.0.2       04-May-2020    VinhLV5     Update traceability, apply          **
**                                        new v cycle, Fix Misra              **
** 0.0.3       24-Jul-2020    VinhLV5     R44-Redmine #9958                   **
** 1.0.2       27-Aug-2021    JH Lim      R44-Redmine #19726                  **
** 1.1.1.1     29-Jun-2022    SH Park     Improvement mobilegence             **
**                                          Classic <CP44-221>                **
** 1.1.2.0     12-Aug-2022    SH Park     Improvement mobilegence             **
**                                          Classic <CP44-76>                 **
** 1.3.0.0     20-Dec-2022    ThuanLD5    Fix MISRA-C violations              **
** 1.3.2.0     10-May-2022    MK Choi     Improvement mobilegence             **
**                                          Classic <CP44-8070>               **
** 1.4.0.0     03-May-2024    YJ Yun      #CP44-7893                          **
** 1.5.0.0     30-Sep-2024    HJ Lee      #CP44-10337                         **
** 2.0.0.0     17-Oct-2024    ThanhTVP2   #CP44-12040 #CP44-14482             **
** 2.0.1.0     14-Apr-2024    HJ Lee      #CP44STD-1674  #CP44STD-1685        **
**                                        #CP44STD-1687                       **
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-begin MISRA2012:11.5 [Not a defect:Low] "Pointer cast is valid" */

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "NvM.h"
#include "NvM_IntTypes.h"
#include "NvM_Globals.h"
#include "MemIf.h"                    /* MemIf header file */
#if(STD_ON == NVM_DEMERROR_REPORT)
#include "NvM_Dem_Cfg.h"              /* Dem header file */
#endif
#if(STD_ON == NVM_CRC_SUPPORT)
#include "Crc.h"                      /* Crc header file */
#endif
#if(STD_ON == NVM_DEV_ERROR_DETECT)
#include "Det.h"                      /* Det header file */
#endif
#include "BswM.h"
#include "BswM_NvM.h"                 /* BswM_NvM header header file */
#include "SchM_NvM.h"                 /* SchM_NvM header file */
#include "NvM_IntFunc.h"

#define NVM_START_SEC_CODE
#include "MemMap.h"
/* @Trace: ECUC_NvM_00028 ECUC_NvM_00491 ECUC_NvM_00539 ECUC_NvM_00557 */
#if((0 < NVM_TOTAL_NUM_OF_VALIDATEALL_BLOCKS) && \
    (NVM_API_CONFIG_CLASS_1 != NVM_API_CONFIG_CLASS))
NVM_STATIC FUNC(void, NVM_CODE) NvM_ValidateAllProcess(void);
#endif
/* @Trace: ECUC_NvM_00028 ECUC_NvM_00117 ECUC_NvM_00491 ECUC_NvM_00539 */
/*         ECUC_NvM_00549 */
#if((NVM_API_CONFIG_CLASS_1 != NVM_API_CONFIG_CLASS) || \
  (0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS) || \
  (0 < NVM_TOTAL_NUM_OF_WRITEALL_BLOCKS))
/* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
/*         ECUC_NvM_00532 */
#if(((STD_ON == NVM_CRC16_SUPPORT) && (STD_ON == NVM_CRC_SUPPORT)) || \
  (STD_ON == NVM_STATIC_ID_CHECK))
NVM_STATIC FUNC(void, NVM_CODE) NvM_ByteOrderDispatch16(
  VAR(uint16, AUTOMATIC) val16);
/* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
#if((STD_ON == NVM_CRC16_SUPPORT) && (STD_ON == NVM_CRC_SUPPORT))
NVM_STATIC FUNC(uint16, NVM_CODE) NvM_ReOrderByte16(
  CONSTP2CONST(uint8, AUTOMATIC, NVM_APPL_CONST) varCrcData);
#endif
#endif
/* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
#if((STD_ON == NVM_CRC32_SUPPORT) && (STD_ON == NVM_CRC_SUPPORT))
NVM_STATIC FUNC(void, NVM_CODE) NvM_ByteOrderDispatch32(
  VAR(uint32, AUTOMATIC) val32);
NVM_STATIC FUNC(uint32, NVM_CODE) NvM_ReOrderByte32(
  CONSTP2CONST(uint8, AUTOMATIC, NVM_APPL_CONST) varCrcData);
#endif
/* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
#if(STD_ON == NVM_CRC_SUPPORT)
NVM_STATIC FUNC(void, NVM_CODE) NvM_CalculateCRC(
  P2VAR(uint8, AUTOMATIC, NVM_APPL_CONST) ptrCrcCalAddrin,
  P2VAR(uint8, AUTOMATIC, NVM_VAR_NOINIT) ptrRamBlkData);
#endif
/* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
/*         ECUC_NvM_00532 */
#if((STD_ON == NVM_STATIC_ID_CHECK) || (STD_ON == NVM_CRC_SUPPORT))
NVM_STATIC FUNC(void, NVM_CODE) NvM_CalculateCRCStaticID(void);
NVM_STATIC FUNC(Std_ReturnType, NVM_CODE) NvM_CompareCRCSID(void);
#endif

/* NvM_CalcBlkNumber Prototype Declarations */
NVM_STATIC FUNC(uint16, NVM_CODE) NvM_CalcBlkNumber(void);
/* NvM_EndProcessBlock Prototype Declarations */
NVM_STATIC FUNC(void, NVM_CODE) NvM_EndProcessBlock(
  VAR(NvM_RequestResultType, AUTOMATIC) requestResult);

#if(STD_ON == UPDATE_RAM_STATUS_ENABLE)
/* NvM_UpdateRamStateStatus Prototype Declarations */
NVM_STATIC FUNC(void, NVM_CODE) NvM_UpdateRamStateStatus(
  VAR(uint8, AUTOMATIC) status);
#endif

/* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
/*         ECUC_NvM_00556 */
#if((STD_ON == NVM_CRC_SUPPORT) && \
  (STD_ON == NVM_BLOCK_USE_CRC_COMP_MECHANISM))
/* @Trace: ECUC_NvM_00028 ECUC_NvM_00117 ECUC_NvM_00491 ECUC_NvM_00539 */
/*         ECUC_NvM_00549 */
#if((0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS) || \
  (0 < NVM_TOTAL_NUM_OF_WRITEALL_BLOCKS) || (NVM_API_CONFIG_CLASS != \
  NVM_API_CONFIG_CLASS_1))
NVM_STATIC FUNC(void, NVM_CODE) NvM_CalculateCrcOffset(
  VAR(NvM_BlockIdType, AUTOMATIC) blockId);
#endif

NVM_STATIC FUNC(boolean, NVM_CODE) NvM_CompareCrcMechanism(
  VAR(uint8, AUTOMATIC) varCrcLength,
  VAR(uint8, AUTOMATIC) varCRCSIDIndex);
NVM_STATIC FUNC(void, NVM_CODE) NvM_StoreCrcOffset(void);
#endif
/* @Trace: ECUC_NvM_00028 ECUC_NvM_00117 ECUC_NvM_00497 ECUC_NvM_00539 */
#if((STD_ON == NVM_DYNAMIC_CONFIGURATION) && \
  (0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS))
NVM_STATIC FUNC(void, NVM_CODE) NvM_CheckConfigId(void);
#endif
/* @Trace: ECUC_NvM_00028 ECUC_NvM_00491 ECUC_NvM_00539 */
#if (NVM_API_CONFIG_CLASS_1 != NVM_API_CONFIG_CLASS)
NVM_STATIC FUNC(boolean, NVM_CODE) NvM_ScanQueue(void);
NVM_STATIC FUNC(boolean, NVM_CODE) NvM_StdQueueRead(
  CONSTP2VAR(NvM_JobQueue, AUTOMATIC, NVM_APPL_DATA) ptrDataPtr);
NVM_STATIC FUNC(void, NVM_CODE) NvM_StdQueuePosClear(void);
#endif

#if(STD_ON == NVM_JOB_PRIO)
NVM_STATIC FUNC(void, NVM_CODE) NvM_ImmQueuePosClear(void);
NVM_STATIC FUNC(boolean, NVM_CODE) NvM_ImmQueueRead(
  CONSTP2VAR(NvM_JobQueue, AUTOMATIC, NVM_APPL_DATA) ptrDataPtr);
NVM_STATIC FUNC(void, NVM_CODE) NvM_ProcessImmdWrite(void);
#endif

/* @Trace: ECUC_NvM_00028 ECUC_NvM_00116 ECUC_NvM_00491 ECUC_NvM_00539 */
#if((NVM_API_CONFIG_CLASS_3 == NVM_API_CONFIG_CLASS) && \
  (0 < NVM_TOTAL_NUM_OF_FIRSTINITALL_BLOCKS))
NVM_STATIC FUNC(void, NVM_CODE) NvM_FirstInitAllProcess(void);
#endif
/* @Trace: ECUC_NvM_00117 */
#if(0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS)
NVM_STATIC FUNC(void, NVM_CODE) NvM_ReadAllProcess(void);
NVM_STATIC FUNC(void, NVM_CODE) NvM_ProcessReadAllBlocks(void);
NVM_STATIC FUNC(void, NVM_CODE) NvM_IncreaseReadAllCnt(void);
#endif

/* @Trace: ECUC_NvM_00549 */
#if(0 < NVM_TOTAL_NUM_OF_WRITEALL_BLOCKS)
NVM_STATIC FUNC(void, NVM_CODE) NvM_WriteAllProcess(void);
#endif
/* @Trace: ECUC_NvM_00534 */
#if(STD_ON == NVM_WRITE_VERIFICATION)
NVM_STATIC FUNC(void, NVM_CODE) NvM_ProcessWriteVerify(void);
#endif

NVM_STATIC FUNC(void, NVM_CODE) NvM_WriteProcessNvBlock(void);
NVM_STATIC FUNC(void, NVM_CODE) NvM_SubWriteProcessNvBlock(void);
NVM_STATIC FUNC(void, NVM_CODE) NvM_WriteNvBlockProcess(void);

NVM_STATIC FUNC(void, NVM_CODE) NvM_RestoreBlockProcess(void);

NVM_STATIC FUNC(void, NVM_CODE) NvM_ProcessReadStart(void);
NVM_STATIC FUNC(void, NVM_CODE) NvM_ProcessReadNvBlock(void);
NVM_STATIC FUNC(void, NVM_CODE) NvM_ProcessReadNotOkJob(
  VAR(Std_ReturnType, AUTOMATIC) status,
  VAR(MemIf_JobResultType, AUTOMATIC) memStatusin);
NVM_STATIC FUNC(void, NVM_CODE) NvM_ProcessReadOkJob(void);
/* @Trace: ECUC_NvM_00028 ECUC_NvM_00117 ECUC_NvM_00491 ECUC_NvM_00539 */
/*         ECUC_NvM_00549 */
#if((0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS) || \
  (0 < NVM_TOTAL_NUM_OF_WRITEALL_BLOCKS) || (NVM_API_CONFIG_CLASS != \
  NVM_API_CONFIG_CLASS_1))
/* NvM_UpdateGlobalVars Prototype Declarations */
NVM_STATIC FUNC(void, NVM_CODE) NvM_UpdateGlobalVars(void);
#endif
/* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
/*         ECUC_NvM_00532 */
#if(((STD_ON == NVM_CRC16_SUPPORT) && (STD_ON == NVM_CRC_SUPPORT)) || \
  (STD_ON == NVM_STATIC_ID_CHECK))
/*******************************************************************************
** Function Name        : NvM_ByteOrderDispatch16                             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function returns the bytes                     **
**                                                                            **
** Re-entrancy          : NA                                                  **
**                                                                            **
** Input Parameters     : val16                                               **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     : NvM_Msb, NvM_Lsb           **
**                        Function(s) invoked    : None                       **
*******************************************************************************/
NVM_STATIC FUNC(void, NVM_CODE) NvM_ByteOrderDispatch16(
  VAR(uint16, AUTOMATIC) val16)
{
  /* @Trace: SWS_NvM_00544 */
  /* @CTEC : Justify and exclude from coverage - Platform type check pre-processing */
  #if(HIGH_BYTE_FIRST == CPU_BYTE_ORDER)
    NvM_Msb = (uint8)(val16 & (uint16)NVM_FF);
    NvM_Lsb = (uint8)((val16 >> NVM_EIGHT) & (uint16)NVM_FF);
  #else
    NvM_Lsb = (uint8)(val16 & (uint16)NVM_FF);
    NvM_Msb = (uint8)((val16 >> NVM_EIGHT) & (uint16)NVM_FF);
  #endif
} /* End of function body */
/* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
#if((STD_ON == NVM_CRC16_SUPPORT) && (STD_ON == NVM_CRC_SUPPORT))
/*******************************************************************************
** Function Name        : NvM_ReOrderByte16                                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function reorder the bytes                     **
**                                                                            **
** Re-entrancy          : NA                                                  **
**                                                                            **
** Input Parameters     : varCrcData                                          **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : returnValue                                         **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : None                          **
**                                                                            **
**                        Function(s) invoked : None                          **
*******************************************************************************/
NVM_STATIC FUNC(uint16, NVM_CODE) NvM_ReOrderByte16(
  CONSTP2CONST(uint8, AUTOMATIC, NVM_APPL_CONST) varCrcData)
{
  /* @Trace: SWS_NvM_00544 SWS_NvM_00954 */
  VAR(uint16, AUTOMATIC) returnValue;
  /* @CTEC : Justify and exclude from coverage - Platform type check pre-processing */
  #if(HIGH_BYTE_FIRST == CPU_BYTE_ORDER)
    returnValue = (uint16)varCrcData[NVM_ZERO];
    returnValue |= (uint16)varCrcData[NVM_ONE] << NVM_EIGHT;
  #else
    returnValue = (uint16)varCrcData[NVM_ONE];
    returnValue |= (uint16)varCrcData[NVM_ZERO] << NVM_EIGHT;
  #endif
    return returnValue;
} /* End of function body */
#endif
#endif
/* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
#if((STD_ON == NVM_CRC32_SUPPORT) && (STD_ON == NVM_CRC_SUPPORT))
/*******************************************************************************
** Function Name        : NvM_ByteOrderDispatch32                             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function returns the bytes                     **
**                                                                            **
** Re-entrancy          : NA                                                  **
**                                                                            **
** Input Parameters     : val32                                               **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     : NvM_Msb, NvM_MidHi,        **
**                        NvM_MidLow, NvM_Lsb                                 **
**                        Function(s) invoked    : None                       **
*******************************************************************************/
NVM_STATIC FUNC(void, NVM_CODE) NvM_ByteOrderDispatch32(
  VAR(uint32, AUTOMATIC) val32)
{
  /* @Trace: SWS_NvM_00544 */
  /* @CTEC : Justify and exclude from coverage - Platform type check pre-processing */
  #if(HIGH_BYTE_FIRST == CPU_BYTE_ORDER)
    NvM_Msb = (uint8)(val32 & (uint32)NVM_FF);
    NvM_MidHi = (uint8)((val32 >> NVM_EIGHT) & (uint32)NVM_FF);
    NvM_MidLow = (uint8)((val32 >> NVM_SIXTEEN) & (uint32)NVM_FF);
    NvM_Lsb = (uint8)((val32 >> NVM_TWENTYFOUR) & (uint32)NVM_FF);
  #else
    NvM_Lsb = (uint8)(val32 & (uint32)NVM_FF);
    NvM_MidLow = (uint8)((val32 >> NVM_EIGHT) & (uint32)NVM_FF);
    NvM_MidHi = (uint8)((val32 >> NVM_SIXTEEN) & (uint32)NVM_FF);
    NvM_Msb = (uint8)((val32 >> NVM_TWENTYFOUR) & (uint32)NVM_FF);
  #endif
} /* End of function body */
/*******************************************************************************
** Function Name        : NvM_ReOrderByte32                                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function reorder the bytes                     **
**                                                                            **
** Re-entrancy          : NA                                                  **
**                                                                            **
** Input Parameters     : varCrcData                                          **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : returnValue                                         **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : None                          **
**                                                                            **
**                        Function(s) invoked : None                          **
*******************************************************************************/
NVM_STATIC FUNC(uint32, NVM_CODE) NvM_ReOrderByte32(
  CONSTP2CONST(uint8, AUTOMATIC, NVM_APPL_CONST) varCrcData)
{
  /* @Trace: SWS_NvM_00544 */
  VAR(uint32, AUTOMATIC) returnValue;
  /* @CTEC : Justify and exclude from coverage - Platform type check pre-processing */
  #if(HIGH_BYTE_FIRST == CPU_BYTE_ORDER)
    returnValue = (uint32)varCrcData[NVM_ZERO];
    returnValue |= (uint32)varCrcData[NVM_ONE] << NVM_EIGHT;
    returnValue |= (uint32)varCrcData[NVM_TWO] << NVM_SIXTEEN;
    returnValue |= (uint32)varCrcData[NVM_THREE] << NVM_TWENTYFOUR;
  #else
    returnValue = (uint32)varCrcData[NVM_THREE];
    returnValue |= (uint32)varCrcData[NVM_TWO] << NVM_EIGHT;
    returnValue |= (uint32)varCrcData[NVM_ONE] << NVM_SIXTEEN;
    returnValue |= (uint32)varCrcData[NVM_ZERO] << NVM_TWENTYFOUR;
  #endif
    return returnValue;
} /* End of function body */
#endif

/*******************************************************************************
** Function Name        : NvM_CalculateCRC                                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function to calculate CRC                           **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : ptrCrcCalAddr, ptrRamBlkData                        **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : NvM_NvmBlkDescTbl, NvM_Msb,   **
**                        NvM_CrcStepCnt, NvM_Lsb, NvM_MidLow, NvM_MidHi      **
**                        Function(s) invoked : Crc_CalculateCRC8(),          **
**                        Crc_CalculateCRC16(), Crc_CalculateCRC32(),         **
**                        NvM_ReOrderByte16(), NvM_ReOrderByte32(),           **
**                        NvM_ByteOrderDispatch16(), NvM_ByteOrderDispatch32()**
*******************************************************************************/
/* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
#if(STD_ON == NVM_CRC_SUPPORT)
NVM_STATIC FUNC(void, NVM_CODE) NvM_CalculateCRC(
  P2VAR(uint8, AUTOMATIC, NVM_APPL_CONST) ptrCrcCalAddrin,
  P2VAR(uint8, AUTOMATIC, NVM_VAR_NOINIT) ptrRamBlkData)
{
  VAR(uint32, AUTOMATIC) startValue;
  VAR(boolean, AUTOMATIC) isFirstCall;
  VAR(uint16, AUTOMATIC) lengthData;
  VAR(uint16, AUTOMATIC) varOffset;
  VAR(uint8, AUTOMATIC) varCrcLength;
  P2VAR(uint8, AUTOMATIC, NVM_APPL_CONST) ptrCrcCalAddr;
  /* @Trace: ECUC_NvM_00061 ECUC_NvM_00476 */
  #if(STD_ON == NVM_CRC16_SUPPORT)
    VAR(NvM_Word16, AUTOMATIC) varCrc16Value;
  #endif
  /* @Trace: ECUC_NvM_00061 ECUC_NvM_00476 */
  #if(STD_ON == NVM_CRC32_SUPPORT)
    VAR(NvM_DWord32, AUTOMATIC) varCrc32Value;
  #endif
  /* @Trace: ECUC_NvM_00061 ECUC_NvM_00476 */
  #if(STD_ON == NVM_CRC8_SUPPORT)
    VAR(uint8, AUTOMATIC) varCrc8bit;
  #endif
  /* @Trace: ECUC_NvM_00061 ECUC_NvM_00476 */
  #if((STD_ON == NVM_CRC16_SUPPORT) || (STD_ON == NVM_CRC32_SUPPORT))
    VAR(uint8, AUTOMATIC) varCount;
  #endif
  /* @Trace: SWS_NvM_00165 */
  ptrCrcCalAddr = ptrCrcCalAddrin;
  varCrcLength = NvM_NvmBlkDescTbl->ucCrcLength;
  startValue = NVM_ZERO;
  lengthData = NvM_NvmBlkDescTbl->usNvBlkDataLength;
  if(NVM_ZERO == NvM_CrcStepCnt)
  {
    /* @Trace: SWS_NvM_00165 SWS_NvM_00351 */
    isFirstCall = NVM_TRUE;
    /* @Trace: ECUC_NvM_00061 ECUC_NvM_00476 */
    #if(STD_ON == NVM_CRC8_SUPPORT)
      if(NVM_CRC_1BYTE == varCrcLength)
      {
        startValue = NVM_1BYECRC_STARTVALUE;
      }
    #endif
    /* @Trace: ECUC_NvM_00061 ECUC_NvM_00476 */
    #if(STD_ON == NVM_CRC16_SUPPORT)
      if(NVM_CRC_2BYTE == varCrcLength)
      {
        startValue = NVM_2BYECRC_STARTVALUE;
      }
    #endif
    /* @Trace: ECUC_NvM_00061 ECUC_NvM_00476 */
    #if(STD_ON == NVM_CRC32_SUPPORT)
      if(NVM_CRC_4BYTE == varCrcLength)
      {
        startValue = NVM_4BYECRC_STARTVALUE;
      }
    #endif
  } /* @End of if(NVM_ZERO == NvM_CrcStepCnt) */
  else
  {
    /* @Trace: SWS_NvM_00165 SWS_NvM_00180 */
    isFirstCall = NVM_FALSE;
    /* @Trace: ECUC_NvM_00061 ECUC_NvM_00476 */
    #if(STD_ON == NVM_CRC8_SUPPORT)
      if(NVM_CRC_1BYTE == varCrcLength)
      {
        startValue = *ptrRamBlkData;
      }
    #endif
    /* @Trace: ECUC_NvM_00061 ECUC_NvM_00476 */
    #if(STD_ON == NVM_CRC16_SUPPORT)
      if(NVM_CRC_2BYTE == varCrcLength)
      {
        startValue = NvM_ReOrderByte16(ptrRamBlkData);
      }
    #endif
    /* @Trace: ECUC_NvM_00061 ECUC_NvM_00476 */
    #if(STD_ON == NVM_CRC32_SUPPORT)
      if(NVM_CRC_4BYTE == varCrcLength)
      {
        startValue = NvM_ReOrderByte32(ptrRamBlkData);
      }
    #endif
  } /* End else part of if(NVM_ZERO == NvM_CrcStepCnt) */
  /* @Trace: ECUC_NvM_00028 ECUC_NvM_00493 ECUC_NvM_00539 SWS_NvM_00165 */
  /*         SWS_NvM_00180 */
  varOffset = NVM_CRC_NUM_OF_BYTES * NvM_CrcStepCnt;
  /* polyspace-begin DEFECT:DEAD_CODE [Not a defect:Low] "NvM does not know user configuration" */
  /* polyspace-begin MISRA-C3:2.1 [Not a defect:Low] "NvM does not know user configuration" */
  /* polyspace-begin MISRA-C3:14.3 [Not a defect:Low] "NvM does not know user configuration" */
  /* polyspace-begin CWE:561 CWE:570 CWE:571 [Not a defect:Low] "NvM does not know user configuration" */
  if(NVM_CRC_NUM_OF_BYTES >= (lengthData - varOffset))
  {
    if (lengthData >= varOffset)
    {
      lengthData = lengthData - varOffset;
    }
    else
    {
      lengthData = NVM_ZERO;
    }
    NvM_CrcStepCnt = NVM_ZERO;
  }
  else
  {
    /* @Trace: ECUC_NvM_00028 ECUC_NvM_00493 ECUC_NvM_00539 */
    lengthData = NVM_CRC_NUM_OF_BYTES;
    NvM_CrcStepCnt++;
  }
  /* polyspace-end DEFECT:DEAD_CODE [Not a defect:Low] "NvM does not know user configuration" */
  /* polyspace-end MISRA-C3:2.1 [Not a defect:Low] "NvM does not know user configuration" */
  /* polyspace-end MISRA-C3:14.3 [Not a defect:Low] "NvM does not know user configuration" */
  /* polyspace-end CWE:561 CWE:570 CWE:571 [Not a defect:Low] "NvM does not know user configuration" */
  ptrCrcCalAddr = &ptrCrcCalAddr[varOffset];
  /* @Trace: ECUC_NvM_00061 ECUC_NvM_00476 */
  #if(STD_ON == NVM_CRC8_SUPPORT)
    if(NVM_CRC_1BYTE == varCrcLength)
    {
      /* @Trace: SWS_NvM_00165 SWS_NvM_00466 */
      /* Invoke 8-bit CRC calculation routine */
      varCrc8bit = Crc_CalculateCRC8(
        (P2CONST(void, AUTOMATIC, NVM_CONST))ptrCrcCalAddr,
        (uint32)lengthData, (uint8)startValue, isFirstCall);
      *ptrRamBlkData = varCrc8bit;
    }
  #endif
  /* @Trace: ECUC_NvM_00061 ECUC_NvM_00476 */
  #if(STD_ON == NVM_CRC16_SUPPORT)
    if(NVM_CRC_2BYTE == varCrcLength)
    {
      /* @Trace: SWS_NvM_00165 SWS_NvM_00466 */
      varCount = (uint8)NVM_ZERO;
      /* Invoke 16-bit CRC calculation routine */
      varCrc16Value.usWordReg16 = Crc_CalculateCRC16(
        (P2CONST(void, AUTOMATIC, NVM_CONST))ptrCrcCalAddr,
        (uint32)lengthData, (uint16)startValue, isFirstCall);

      NvM_ByteOrderDispatch16(varCrc16Value.usWordReg16);

      ptrRamBlkData[varCount] = NvM_Msb;
      varCount++;
      ptrRamBlkData[varCount] = NvM_Lsb;
    }
  #endif
  /* @Trace: ECUC_NvM_00061 ECUC_NvM_00476 */
  #if(STD_ON == NVM_CRC32_SUPPORT)
    if(NVM_CRC_4BYTE == varCrcLength)
    {
      /* @Trace: SWS_NvM_00165 SWS_NvM_00466 */
      varCount = (uint8)NVM_ZERO;
      /* Invoke 32-bit CRC calculation routine */
      varCrc32Value.ulLongReg32 = Crc_CalculateCRC32(
        (P2CONST(void, AUTOMATIC, NVM_CONST))ptrCrcCalAddr,
        (uint32)lengthData, (uint32)startValue, isFirstCall);

      NvM_ByteOrderDispatch32(varCrc32Value.ulLongReg32);

      ptrRamBlkData[varCount] = NvM_Msb;
      varCount++;
      ptrRamBlkData[varCount] = NvM_MidHi;
      varCount++;
      ptrRamBlkData[varCount] = NvM_MidLow;
      varCount++;
      ptrRamBlkData[varCount] = NvM_Lsb;
    } /* @ End of if(NVM_CRC_4BYTE == varCrcLength) */
  #endif
}
#endif

/*******************************************************************************
** Function Name        : NvM_CalculateCRCStaticID                            **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function to calculate CRC Static ID                 **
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
** Remarks              : Global Variable(s)  : NvM_NvmBlkDescTbl, NvM_Msb,   **
**                        NvM_RamAddr, NvM_ReadCRCSID, NvM_DataBuffer,        **
**                        NvM_SubState, NvM_BlockIdx, NvM_State, NvM_Lsb      **
**                                                                            **
**                        Function(s) invoked : NvM_CalculateCRC(),           **
**                        NvM_ByteOrderDispatch16()                           **
*******************************************************************************/
/* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
/*         ECUC_NvM_00532 */
#if((STD_ON == NVM_STATIC_ID_CHECK) || (STD_ON == NVM_CRC_SUPPORT))
/* polyspace-begin CODE-METRIC:LEVEL [Justified:Low] "Conditional Pass : Changes have wide impact" */
NVM_STATIC FUNC(void, NVM_CODE) NvM_CalculateCRCStaticID(void)
{
  P2VAR(uint8, AUTOMATIC, NVM_VAR_NOINIT) ptrRamBlkData;
  /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
  #if(STD_ON == NVM_CRC_SUPPORT)
    P2VAR(uint8, AUTOMATIC, NVM_APPL_CONST) ptrCrcCalAddr;
    VAR(uint16, AUTOMATIC) varCnt;
  #endif
    VAR(uint16, AUTOMATIC) blkParams;
  /* @Trace: ECUC_NvM_00532 */
  #if(STD_ON == NVM_STATIC_ID_CHECK)
    VAR(NvM_Word16, AUTOMATIC) staticID;
    VAR(uint8, AUTOMATIC) varCount;
  #endif
  NvM_DataWordType nvmBufferTmp;

    if(NULL_PTR != NvM_NvmBlkDescTbl)
    {
      /* @Trace: SWS_NvM_00127 SWS_NvM_00165 */
      blkParams = NvM_NvmBlkDescTbl->usBlkParams;
      ptrRamBlkData = &NvM_ReadCRCSID[NVM_ZERO];
      /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
      #if(STD_ON == NVM_CRC_SUPPORT)
        /* case read */
        if(((NVM_READBLOCK_SID == NvM_State) || 
          (NVM_READPRAMBLOCK_SID == NvM_State) || 
          (NVM_READALL_SID == NvM_State)) && 
          (NVM_READ_NVBLOCK == NvM_SubState))
        {
          /* @Trace: SWS_NvM_00165 */
          if(NVM_STATIC_BLOCK_ID_CHECK == 
            (blkParams & NVM_STATIC_BLOCK_ID_CHECK))
          {
            ptrCrcCalAddr = &NvM_DataBuffer[NVM_TWO];
          }
          else
          {
            ptrCrcCalAddr = &NvM_DataBuffer[NVM_ZERO];
          }
        }
        else if(((NVM_WRITEBLOCK_SID == NvM_State) || 
          (NVM_WRITEPRAMBLOCK_SID == NvM_State) || 
          (NVM_WRITEALL_SID == NvM_State)) && (NVM_ONE == NvM_BlockIdx))
        {
          /* polyspace-begin RTE:IDP [Justified:Low] "NvM_DataBuffer has the size greater than STATIC_ID + Crc + NvBlock length" */
          /* @Trace: SWS_NvM_00547 */
          nvmBufferTmp.u_uint16 = NVM_COMPILED_CONFIG_ID;
          NvM_DataBuffer[0] = nvmBufferTmp.u_uint8[0];
          NvM_DataBuffer[1] = nvmBufferTmp.u_uint8[1];
          /* @Trace: ECUC_NvM_00028 ECUC_NvM_00492 ECUC_NvM_00539 */
          ptrCrcCalAddr = &NvM_DataBuffer[NVM_ZERO];
          if(NULL_PTR != NvM_RamAddr)
          {
            for(varCnt = NVM_TWO; varCnt < 
              NvM_NvmBlkDescTbl->usNvBlkDataLength; varCnt++)
            {
              /* move data from RamAddr to NvM_DataBuffer to calculate Crc */
              NvM_DataBuffer[varCnt] = NvM_RamAddr[varCnt];
            }
          }
        }
        else
        {
          /* @Trace: SWS_NvM_00333 */
          ptrCrcCalAddr = NvM_RamAddr;
        }
      #endif
      /* @Trace: ECUC_NvM_00532 */
      #if(STD_ON == NVM_STATIC_ID_CHECK)
        /* @Trace: SWS_NvM_00522 */
        varCount = (uint8)NVM_ZERO;
        if(NVM_STATIC_BLOCK_ID_CHECK == (blkParams & NVM_STATIC_BLOCK_ID_CHECK))
        {
          staticID.usWordReg16 = NvM_BlockIdx;
          NvM_ByteOrderDispatch16(staticID.usWordReg16);

          ptrRamBlkData[varCount] = NvM_Msb;
          varCount++;
          ptrRamBlkData[varCount] = NvM_Lsb;
          varCount++;
        }
        ptrRamBlkData = &ptrRamBlkData[varCount];
      #endif
      /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
      #if(STD_ON == NVM_CRC_SUPPORT)
        if(NVM_CALC_RAM_BLK_CRC == (blkParams & NVM_CALC_RAM_BLK_CRC))
        {
          /* @Trace: SWS_NvM_00333 SWS_NvM_00786 */
          NvM_CalculateCRC(ptrCrcCalAddr, ptrRamBlkData);
        } /* @End of if(NVM_CALC_RAM_BLK_CRC == (blkParams & NVM_CALC_RAM_BLK_CRC)) */
      #endif
    } /* End of if(NULL_PTR != NvM_NvmBlkDescTbl) */
} /* End of function body */
/* polyspace-end CODE-METRIC:LEVEL [Justified:Low] "Conditional Pass : Changes have wide impact" */
#endif

/*******************************************************************************
** Function Name        : NvM_CompareCRCSID                                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function to compare CRC static ID                   **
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
** Remarks              : Global Variable(s)  : NvM_SubState, NvM_DataBuffer, **
**                        NvM_NvmBlkDescTbl, NvM_JobResultLowLevel,           **
**                        NvM_ReadCRCSID,  NvM_State, NvM_BlkMngmntType,      **
**                        NvM_ReStatus, NvM_RetryCount, NvM_DemEvent          **
**                        Function(s) invoked : None                          **
*******************************************************************************/
/* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
/*         ECUC_NvM_00532 SRS_Mem_00030 */
#if((STD_ON == NVM_STATIC_ID_CHECK) || (STD_ON == NVM_CRC_SUPPORT))
/* polyspace-begin CODE-METRICS:VG CODE-METRICS:PATH [Justified:Low] "High risk of code changes: Changes have wide impact" */
NVM_STATIC FUNC(Std_ReturnType, NVM_CODE) NvM_CompareCRCSID(void)
{
  P2VAR(uint8, AUTOMATIC, NVM_VAR_NOINIT) ptrCRCSIDMainBlock;
  P2CONST(uint8, AUTOMATIC, NVM_VAR_NOINIT) ptrCRCSIDData;
  VAR(uint16, AUTOMATIC) blkParams;
  VAR(uint8, AUTOMATIC) indexCnt;
  VAR(Std_ReturnType, AUTOMATIC) returnValue;
  
/* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
#if(STD_ON == NVM_CRC_SUPPORT)
  VAR(uint8, AUTOMATIC) varCrcLength;
  VAR(boolean, AUTOMATIC) varCrcMatch;
#endif
  /* @Trace: ECUC_NvM_00532 */
#if(STD_ON == NVM_STATIC_ID_CHECK)
  VAR(boolean, AUTOMATIC) varStaticMatch;
#endif

  ptrCRCSIDData = &NvM_DataBuffer[NVM_ZERO];
  ptrCRCSIDMainBlock = &NvM_ReadCRCSID[NVM_ZERO];
  returnValue = E_OK;

  /* @Trace: SWS_NvM_00040 SWS_NvM_00164 SWS_NvM_00165 SWS_NvM_00571 */
  /*         SWS_NvM_00724 */
  indexCnt = (uint8)NVM_ZERO;
  blkParams = NvM_NvmBlkDescTbl->usBlkParams;

/* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
#if(STD_ON == NVM_CRC_SUPPORT)
  varCrcLength = NvM_NvmBlkDescTbl->ucCrcLength;
  varCrcMatch = NVM_TRUE;
#endif

/* @Trace: ECUC_NvM_00532 */
#if (STD_ON == NVM_STATIC_ID_CHECK)
  /* @Trace: SWS_NvM_00524 SWS_NvM_00525 SWS_NvM_00593 SWS_NvM_00866 */
  /*         SWS_NvM_00871 SWS_NvM_00874 */
  varStaticMatch = NVM_TRUE;

  if(NVM_STATIC_BLOCK_ID_CHECK == (blkParams & NVM_STATIC_BLOCK_ID_CHECK))
  {
    indexCnt = (uint8)NVM_ZERO;
    while(indexCnt < NVM_TWO)
    {
      if(ptrCRCSIDMainBlock[indexCnt] != ptrCRCSIDData[indexCnt])
      {
        varStaticMatch = NVM_FALSE;
        indexCnt = (uint8)NVM_TWO;
      }
      indexCnt++;
    }

    ptrCRCSIDMainBlock = &ptrCRCSIDMainBlock[indexCnt];

    if(NVM_TRUE != varStaticMatch)
    {
/* @Trace: ECUC_NvM_00541 ECUC_NvM_00542 ECUC_NvM_00543 ECUC_NvM_00544 */
/*         ECUC_NvM_00545 ECUC_NvM_00546 ECUC_NvM_00548 ECUC_NvM_00553 */
#if(STD_ON == NVM_DEMERROR_REPORT)    
      NvM_DemEvent.wrongBlockIdEvent = NVM_TRUE;
#endif
      NvM_JobResultLowLevel = NVM_REQ_NOT_OK;
      returnValue = E_NOT_OK;
    }
  } /* @End of if(NVM_STATIC_BLOCK_ID_CHECK == (blkParams & NVM_STATIC_BLOCK_ID_CHECK)) */
  if(NVM_TRUE == varStaticMatch)
#endif
  {
/* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
#if(STD_ON == NVM_CRC_SUPPORT)
    /* @Trace: SWS_NvM_00040 SWS_NvM_00164 SWS_NvM_00165 SWS_NvM_00571 */
    /*         SWS_NvM_00724 */
    ptrCRCSIDData = &ptrCRCSIDData[(uint16)indexCnt + NvM_BlockLength];
    if(NVM_CALC_RAM_BLK_CRC == (blkParams & NVM_CALC_RAM_BLK_CRC))
    {
      /* @Trace: SWS_NvM_00040 SWS_NvM_00164 SWS_NvM_00165 SWS_NvM_00571 */
      /*         SWS_NvM_00724 SWS_NvM_00787 */
      indexCnt = (uint8)NVM_ZERO;
      while(indexCnt < varCrcLength)
      {
        if(ptrCRCSIDMainBlock[indexCnt] != ptrCRCSIDData[indexCnt])
        {
          varCrcMatch = NVM_FALSE;
          break;
        }
        indexCnt++;
      }
    } /* End of if(NVM_CALC_RAM_BLK_CRC == (blkParams & NVM_CALC_RAM_BLK_CRC)) */
    /* polyspace-end RTE:IDP */
    if(NVM_TRUE != varCrcMatch)
    {
      /* @Trace: SWS_NvM_00169 SWS_NvM_00202 SWS_NvM_00203 SWS_NvM_00204 */
      /*         SWS_NvM_00294 SWS_NvM_00295 SWS_NvM_00591 SWS_NvM_00790 */
      /*         SWS_NvM_00791 SWS_NvM_00835 SWS_NvM_00864 SWS_NvM_00871 */
      /*         SWS_NvM_00872 */
      returnValue = E_NOT_OK;
      NvM_JobResultLowLevel = NVM_REQ_INTEGRITY_FAILED;
/* @Trace: ECUC_NvM_00541 ECUC_NvM_00542 ECUC_NvM_00543 ECUC_NvM_00544 */
/*         ECUC_NvM_00545 ECUC_NvM_00546 ECUC_NvM_00548 ECUC_NvM_00553 */
#if(STD_ON == NVM_DEMERROR_REPORT)      
      NvM_DemEvent.integrityFailedEvent = NVM_TRUE;
      NvM_DemEvent.hardwareEvent = NVM_TRUE; 
#endif
    } /* End of if(NVM_TRUE != varCrcMatch) */
#endif
  } /* @End of if(NVM_TRUE == varStaticMatch) */

  return returnValue;
} /* End of function body */
/* polyspace-end CODE-METRICS:VG CODE-METRICS:PATH [Justified:Low] "High risk of code changes: Changes have wide impact" */
#endif
/* @Trace: ECUC_NvM_00028 ECUC_NvM_00491 ECUC_NvM_00539 */
#if(NVM_API_CONFIG_CLASS_3 == NVM_API_CONFIG_CLASS)
/*******************************************************************************
** Function Name        : NvM_ProcessEraseInvalidBlk                          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function implemented job functions follow:     **
**                        NvM_InvalidateBlock() and NvM_EraseNvBlock()        **
**                        this function Invalidates/Erases a NV block.        **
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
** Return parameter     : varStatus                                           **
**                                                                            **
** Preconditions        : NvM should be initialized.                          **
**                                                                            **
** Remarks              : Global Variable(s)     :  NvM_SubState, NvM_State,  **
**                        NvM_NvmBlkDescTbl, NvM_BlkMngmntType, NvM_ReStatus, **
**                        NvM_JobResultLowLevel, NvM_BlockIdx                 **
**                        Function(s) invoked   :  NvM_CalcBlkNumber(),       **
**                        MemIf_EraseImmediateBlock(), NvM_EndProcessBlock(), **
**                        MemIf_InvalidateBlock(), Det_ReportError(),         **
**                        Dem_SetEventStatus()                                **
*******************************************************************************/
/* @Trace: SRS_BSW_00337 SRS_BSW_00386 SRS_Mem_00011 SRS_Mem_08000 */
/*         SRS_Mem_08011 SRS_Mem_08544 */
/* polyspace-begin CODE-METRIC:VG CODE-METRIC:LEVEL [Justified:Low] "Conditional Pass : Changes have wide impact" */
FUNC(void,NVM_CODE) NvM_ProcessEraseInvalidBlk(void)
{
  VAR(Std_ReturnType, AUTOMATIC) varStatus;
  VAR(uint16, AUTOMATIC) blkNumber;

  if(NULL_PTR != NvM_NvmBlkDescTbl)
  {
    /* @Trace: ECUC_NvM_00028 ECUC_NvM_00495 ECUC_NvM_00539 */
    #if(STD_ON == NVM_DEV_ERROR_DETECT)
      if((NVM_WRITE_BLOCK_ONCE == (NvM_NvmBlkDescTbl->usBlkParams & 
        NVM_WRITE_BLOCK_ONCE)) && (NVM_CHECK_READ_PRIOR != 
        (NvM_RamStatus[NvM_BlockIdx] & NVM_CHECK_READ_PRIOR)) && 
        (NVM_FIRSTINITALL_SID != NvM_State))
      {
        /* @Trace: SWS_NvM_00957 SWS_NvM_00958 */
        (void)Det_ReportError(NVM_MODULE_ID, NVM_INSTANCE_ID, 
          NvM_State, NVM_E_WRITE_ONCE_STATUS_UNKNOWN);
      }
      else
    #endif
      { /* Start of block comment 1 */
        switch (NvM_SubState)
        {
          case NVM_ERASEINVALIDATE_START:
            /* @Trace: SWS_NvM_00122 SWS_NvM_00123 */
            /* Invoke function to calculate the block number */
            blkNumber = NvM_CalcBlkNumber();
            NvM_JobResultLowLevel = NVM_REQ_PENDING;
            if(NVM_ERASENVBLOCK_SID == NvM_State)
            {
              /* @Trace: SWS_NvM_00415 SWS_NvM_00465 */
              /* If Erase operation is to be processed */
              /* Invoke MemIf_EraseImmediateBlock to erase a NV block */
              varStatus = MemIf_EraseImmediateBlock(
                NvM_NvmBlkDescTbl->ucNvramDeviceId, blkNumber);
            } 
            else
            {
              /* @Trace: SWS_NvM_00421 SWS_NvM_00422 SWS_NvM_00465 SWS_NvM_00960 */
              /* If Invalidate operation is to be processed */
              varStatus = MemIf_InvalidateBlock(
                NvM_NvmBlkDescTbl->ucNvramDeviceId, blkNumber);
            }
            if(E_OK == varStatus)
            {
              /* @Trace: SWS_NvM_00415 SWS_NvM_00421 */
              /* If MEMIF layer accepts the request  */
              NvM_SubState = NVM_ERASEINVALIDATE_PROCESSING;
            }
            else
            {
              /*
               * If MEMIF layer does not accept the request, update RAM status as
               * unsuccessful and end the processing.
               */
              NvM_JobResultLowLevel = NVM_REQ_NOT_OK;
              /* @Trace: ECUC_NvM_00541 ECUC_NvM_00542 ECUC_NvM_00543 ECUC_NvM_00544 */
              /*         ECUC_NvM_00545 ECUC_NvM_00546 ECUC_NvM_00548 ECUC_NvM_00553 */
              #if(STD_ON == NVM_DEMERROR_REPORT)
                /* @Trace: SWS_NvM_00591 SWS_NvM_00592 SWS_NvM_00593 SWS_NvM_00594 */
                /*         SWS_NvM_00595 SWS_NvM_00723 SWS_NvM_00865 SWS_NvM_00871 */
                /*         SWS_NvM_00873 */
                (void)Dem_SetEventStatus(
                  NVM_E_REQ_FAILED, DEM_EVENT_STATUS_FAILED);
              #endif
              /* @Trace: ECUC_NvM_00116 */
              #if(0 < NVM_TOTAL_NUM_OF_FIRSTINITALL_BLOCKS)
                if(NvM_State == NVM_FIRSTINITALL_SID)
                {
                  /* @Trace: SWS_NvM_00663 SWS_NvM_00929 */
                  NvM_SubState = NVM_SUB_IDLE;
                }
                else
              #endif
                {
                  /* @Trace: SWS_NvM_00271 */
                  NvM_EndProcessBlock(NVM_REQ_NOT_OK);
                }
            }
          break;

          case NVM_ERASEINVALIDATE_PROCESSING :
            /* Wait for the MEMIF layer to process the request 
             * by using callback from underlying layer 
             * or polling by NvM_MainFunction()
             */
            if(NVM_REQ_PENDING != NvM_JobResultLowLevel)
            {
              if(NVM_REQ_OK == NvM_JobResultLowLevel)
              {
                /*
                 * If the Block management type is Redundant block, invalidate
                 * 2nd NV block of Redundant block or erase 2nd NV block of Redundant block
                 */
                if((NVM_BLOCK_REDUNDANT == NvM_BlkMngmntType)
                  && (NVM_RE_CHK_NONE == NvM_ReStatus))
                {
                  /* @Trace: SWS_NvM_00269 SWS_NvM_00274 */
                  /* If the Block management type is Redundant block, 
                   * SubState NVM_ERASEINVALIDATE_START shall run again with 2nd nv block
                   */
                  NvM_SubState = NVM_ERASEINVALIDATE_START;
                  NvM_ReStatus = NVM_RE_CHKED_ORIGIN;
                }
                else
                {
                  /* @Trace: ECUC_NvM_00116 SWS_NvM_00269 SWS_NvM_00274 */
                  #if(0 < NVM_TOTAL_NUM_OF_FIRSTINITALL_BLOCKS)
                  if(NvM_State == NVM_FIRSTINITALL_SID)
                  {
                    NvM_SubState = NVM_SUB_IDLE;
                    NvM_JobResultLowLevel = NVM_REQ_OK;
                  }
                  else
                  #endif
                  {
                    NvM_EndProcessBlock(NVM_REQ_OK);
                  }
                }
              } /* @End of if(NVM_REQ_OK == NvM_JobResultLowLevel) */
              else
              {
                /* @Trace: ECUC_NvM_00541 ECUC_NvM_00542 ECUC_NvM_00543 ECUC_NvM_00544 */
                /*         ECUC_NvM_00545 ECUC_NvM_00546 ECUC_NvM_00548 ECUC_NvM_00553 */
                /* If MEMIF layer returns job failure, Update the RAM status */
                #if(STD_ON == NVM_DEMERROR_REPORT)
                  /* @Trace: SWS_NvM_00592 SWS_NvM_00666 SWS_NvM_00835 SWS_NvM_00865 */
                  /*         SWS_NvM_00871 SWS_NvM_00873 */
                  (void)Dem_SetEventStatus(
                    NVM_E_REQ_FAILED, DEM_EVENT_STATUS_FAILED);
                  (void)Dem_SetEventStatus(
                    NVM_E_HARDWARE, DEM_EVENT_STATUS_FAILED);
                #endif
                  /* @Trace: ECUC_NvM_00116 SWS_NvM_00271 SWS_NvM_00275 SWS_NvM_00929 */
                  #if(0 < NVM_TOTAL_NUM_OF_FIRSTINITALL_BLOCKS)
                  if(NvM_State == NVM_FIRSTINITALL_SID)
                  {
                    NvM_SubState = NVM_SUB_IDLE;
                    NvM_JobResultLowLevel = NVM_REQ_NOT_OK;
                  }
                  else
                  #endif
                  {
                    NvM_EndProcessBlock(NVM_REQ_NOT_OK);
                  }
              } /* End else part of if(NVM_REQ_OK == NvM_JobResultLowLevel) */
            }  /* end if(NVM_REQ_PENDING != NvM_JobResultLowLevel) */
          break;

          default :
            /* Do nothing */
            break;
        }   /* end switch (NvM_SubState) */
      } /* End of block comment 1 */
  } /* End of (NULL_PTR != NvM_NvmBlkDescTbl) */
} /* End of function body */
/* polyspace-end CODE-METRIC:VG CODE-METRIC:LEVEL [Justified:Low] "Conditional Pass : Changes have wide impact" */
#endif  /* (NVM_API_CONFIG_CLASS_3 == NVM_API_CONFIG_CLASS) */

/*******************************************************************************
** Function Name        : NvM_FirstInitAllProcess                             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function implemented job functions follow:     **
**                        NvM_FirstInitAll()                                  **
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
** Return parameter     : varStatus                                           **
**                                                                            **
** Preconditions        : NvM should be initialized.                          **
**                                                                            **
** Remarks              : Global Variable(s)    : NvM_FirstInitAllCnt,        **
**                        NvM_BlockIdx, NvM_NvmBlkDescTbl, NvM_RamAddr,       **
**                        NvM_RamIndex, NvM_SubState, NvM_FirstInitAllState,  **
**                        NvM_RestoreBlockstate, NvM_NotifiedGlobalStatus,    **
**                        NvM_State, NvM_FirstInitAllRequest, NvM_MirrorCount,**
**                        NvM_JobResultLowLevel, NvM_RetryCount               **
**                                                                            **
**                        Function(s) invoked   : SchM_Exit_NvM_RAM_INDEX(),  **
**                        SchM_Enter_NvM_RAM_INDEX(), NVM_MULTI_BLOCK_CBK(),  **
**                        NvM_UpdateGlobalVars(), NvM_ProcessRestoreBlock(),  **
**                        BswM_NvM_CurrentJobMode(), NvM_CalculateCrcOffset() **
*******************************************************************************/
/* @Trace: SRS_Mem_08014 */
/* @Trace: ECUC_NvM_00028 ECUC_NvM_00116 ECUC_NvM_00491 ECUC_NvM_00539 */
#if((NVM_API_CONFIG_CLASS_3 == NVM_API_CONFIG_CLASS) && \
  (0 < NVM_TOTAL_NUM_OF_FIRSTINITALL_BLOCKS))
/* polyspace-begin CODE-METRIC:VG CODE-METRIC:LEVEL CODE-METRIC:CALLS [Justified:Low] "Conditional Pass : Changes have wide impact" */
NVM_STATIC FUNC(void, NVM_CODE) NvM_FirstInitAllProcess(void)
{
  if (NVM_FIRSTINITALL_PROCESS == NvM_FirstInitAllState)
  {
    /* @Trace: ECUC_NvM_00116 */
    if(NVM_TOTAL_NUM_OF_FIRSTINITALL_BLOCKS > NvM_FirstInitAllCnt)
    {
      /* @Trace: ECUC_NvM_00116 SWS_NvM_00069 */
      NvM_BlockIdx = NvM_FirstInitAllBlocks[NvM_FirstInitAllCnt];
      NvM_NvmBlkDescTbl = &NvM_BlkDescTbls[NvM_BlockIdx];
      NvM_UpdateGlobalVars();
      /* @Trace: ECUC_NvM_00028 ECUC_NvM_00497 ECUC_NvM_00539 */
      #if(STD_OFF == NVM_DYNAMIC_CONFIGURATION)
        /* polyspace +4 DEFECT:DEAD_CODE [Not a defect:Low] "The value of NvM_BlockIdx is a configuration value, It can be changed by user" */
        /* polyspace +3 MISRA-C3:14.3 [Justified:Low] "The value of NvM_BlockIdx is a configuration value, It can be changed by user" */
        /* polyspace +2 CWE:561 CWE:570 CWE:571 [Justified:Low] "The value of NvM_BlockIdx is a configuration value, It can be changed by user" */
        /* polyspace-begin MISRA-C3:2.1 [Not a defect:Low] "NvM does not know the number of NvBlocks" */
        if(NVM_ONE != NvM_BlockIdx)
      #endif
        {
          /* @Trace: ECUC_NvM_00482 */
          #if(STD_ON == NVM_RAM_BLOCK_DATA_ADDRESS)
            if(NULL_PTR != NvM_NvmBlkDescTbl->pRamBlkData)
            {
              /* polyspace-begin CERT-C:EXP36-C [Justified:Low] "Follow AUTOSAR specification, NvM does not know user data type so It need to be cast from (void*) to (uint8*) " */
              /* @Trace: SWS_NvM_00915 SWS_NvM_00918 */
              NvM_RamAddr = NvM_NvmBlkDescTbl->pRamBlkData;
              /* polyspace-end CERT-C:EXP36-C [Justified:Low] "Follow AUTOSAR specification, NvM does not know user data type so It need to be cast from (void*) to (uint8*) " */

            }
            else
          #endif
            {
              /* @Trace: SWS_NvM_00914 SWS_NvM_00915 SWS_NvM_00917 SWS_NvM_00918 */
              /* Use internal buffer or ram mirror */
              NvM_RamAddr = &NvM_MirrorBuffer[0];
            }
          /* @Trace: ECUC_NvM_00028 ECUC_NvM_00062 ECUC_NvM_00494 ECUC_NvM_00539 */
          #if(STD_ON == NVM_DATASET_PRESENT)
            if(NVM_BLOCK_DATASET == NvM_BlkMngmntType)
            {
              /* @Trace: SWS_NvM_00924 */
              SchM_Enter_NvM_RAM_INDEX();
              NvM_RamIndex[NvM_BlockIdx] = 
                NvM_NvmBlkDescTbl->ucNumOfNvBlks - (uint8)NVM_ONE;
              SchM_Exit_NvM_RAM_INDEX();
              NvM_SubState = NVM_ERASEINVALIDATE_START;
              NvM_FirstInitAllState = NVM_FIRSTINITALL_INVALI_PROCESS;
            }
            else
          #endif
            {
              if((NULL_PTR != NvM_NvmBlkDescTbl->pRomBlkData)
                /* @Trace: ECUC_NvM_00116 */
                #if(STD_ON == NVM_INIT_CALLBACK)
                  || ((NULL_PTR != 
                    NvM_NvmBlkDescTbl->pNvMInitNotification_BlockId) &&
                    (
                      /* if NvM has permanent ram config or use explicit to get 
                       * default data from ram block after call initblock callback
                       */
                      /* @Trace: ECUC_NvM_00519 ECUC_NvM_00520 ECUC_NvM_00521 */
                      #if(STD_ON == NVM_BLOCK_USE_SYNC_MECHANISM)
                      ((NvM_NvmBlkDescTbl->usBlkParams & 
                      NVM_BLOCK_USE_SYNC_MECHANISM_ENABLE) == 
                      NVM_BLOCK_USE_SYNC_MECHANISM_ENABLE) ||
                      #endif
                      (NVM_FALSE == NVM_TRUE)
                      /* @Trace: ECUC_NvM_00482 */
                      #if(STD_ON == NVM_RAM_BLOCK_DATA_ADDRESS)
                      || (NULL_PTR != (NvM_NvmBlkDescTbl->pRamBlkData))
                      #endif
                    )
                  )
                #endif
              )
              {
                /* @Trace: SWS_NvM_00915 SWS_NvM_00918 */
                #if(STD_ON == UPDATE_RAM_STATUS_ENABLE)
                  NvM_UpdateRamStateStatus(NVM_INVALID_UNCHANGED);
                #endif
                NvM_RestoreBlockstate = NVM_RESTORE_START;
                NvM_FirstInitAllState = NVM_FIRSTINITALL_ROMBLK_PROCESS;
              }
              else
              {
                /* @Trace: SWS_NvM_00919 */
                NvM_SubState = NVM_ERASEINVALIDATE_START;
                NvM_FirstInitAllState = NVM_FIRSTINITALL_INVALI_PROCESS;
              }
            } /* End else part of if(NVM_BLOCK_DATASET == NvM_BlkMngmntType) */
        /* polyspace +2 MISRA-C3:2.1 [Justified:Low] "The value of NvM_BlockIdx is a configuration value, 
        * It can be changed by user" */
        } /* End of if(NVM_ONE != NvM_BlockIdx) */
        /* polyspace-end MISRA-C3:2.1 [Not a defect:Low] "NvM does not know the number of NvBlocks" */
      /* @Trace: ECUC_NvM_00028 ECUC_NvM_00497 ECUC_NvM_00539 */
      #if(STD_OFF == NVM_DYNAMIC_CONFIGURATION)
        else
        {
          NvM_FirstInitAllCnt++;
        }
      #endif
    } /* End of if(NVM_TOTAL_NUM_OF_FIRSTINITALL_BLOCKS > NvM_FirstInitAllCnt) */
    else
    {
      /* @Trace: SWS_NvM_00179 SWS_NvM_00889 SWS_NvM_00950 */
      NvM_FirstInitAllCnt = NVM_ZERO;
      NvM_NvmBlkDescTbl = &NvM_BlkDescTbls[NVM_ZERO];
      NVM_SET_JOB_RESULT(NVM_RESERVED_BLOCK_ID, NvM_NotifiedGlobalStatus);
      /* @Trace: ECUC_NvM_00028 ECUC_NvM_00539 ECUC_NvM_00550 */
      #if(STD_ON == NVM_BSWM_MULTI_BLOCK_JOB_STATUS_INFORMATION)
        (void)BswM_NvM_CurrentJobMode(NVM_FIRST_INIT_ALL, 
          NvM_NotifiedGlobalStatus);
      /* @Trace: ECUC_NvM_00028 ECUC_NvM_00500 ECUC_NvM_00539 */
      #elif(STD_ON == NVM_MULTIBLKCBK_ENABLE)
        (void)NVM_MULTI_BLOCK_CBK(NVM_FIRST_INIT_ALL,
                            NvM_NotifiedGlobalStatus);
      #endif
        /* Reset state of nvm */
        NvM_FirstInitAllState = NVM_IDLE;
        NvM_State = NVM_IDLE;
        NvM_SubState = NVM_SUB_IDLE;
        /* Update first init all request flag */
        NvM_FirstInitAllRequest = NVM_MULTIBLK_UNREQUESTED;
    } /* End else part of if(NVM_TOTAL_NUM_OF_FIRSTINITALL_BLOCKS > NvM_FirstInitAllCnt) */
  } /* @ End of if(NVM_FIRSTINITALL_PROCESS == NvM_FirstInitAllState) */

  if (NVM_FIRSTINITALL_ROMBLK_PROCESS == NvM_FirstInitAllState)
  {
    /* @Trace: SWS_NvM_00913 */
    NvM_ProcessRestoreBlock();
    if((NVM_IDLE == NvM_RestoreBlockstate) && (NULL_PTR != NvM_NvmBlkDescTbl))
    {
      if((NULL_PTR == NvM_NvmBlkDescTbl->pRomBlkData) &&
        (NVM_REQ_RESTORED_FROM_ROM != NvM_JobResultLowLevel))
      {
        /* @Trace: SWS_NvM_00919 SWS_NvM_00920 SWS_NvM_00921 SWS_NvM_00922 */
        NvM_SubState = NVM_ERASEINVALIDATE_START;
        NvM_FirstInitAllState = NVM_FIRSTINITALL_INVALI_PROCESS;
      }
      else
      { /* Start of block comment 1 */
        /* @Trace: SWS_NvM_00913 */
        NvM_RetryCount = NvM_NvmBlkDescTbl->ucMaxNumOfWriteRetries;
        NvM_SubState = NVM_WRITE_NVBLOCK;
        NvM_FirstInitAllState = NVM_FIRSTINITALL_WRITEBLK_PROCESS;
        /* @Trace: ECUC_NvM_00519 ECUC_NvM_00520 ECUC_NvM_00521 */
        #if(STD_ON == NVM_BLOCK_USE_SYNC_MECHANISM)
          /* @Trace: ECUC_NvM_00028 ECUC_NvM_00518 ECUC_NvM_00539 */
          NvM_MirrorCount = NVM_REPEAT_MIRROR_OPERATIONS;
        #endif
        /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
        /*         ECUC_NvM_00556 */
        #if((STD_ON == NVM_CRC_SUPPORT) && \
          (STD_ON == NVM_BLOCK_USE_CRC_COMP_MECHANISM))
          if((NVM_BLOCK_USE_CRC_COMP_MASK == 
            (NvM_NvmBlkDescTbl->usBlkParams & NVM_BLOCK_USE_CRC_COMP_MASK))
            && (NVM_CALC_RAM_BLK_CRC == (NvM_NvmBlkDescTbl->usBlkParams & 
            NVM_CALC_RAM_BLK_CRC)))
          {
            NvM_CalculateCrcOffset(NvM_BlockIdx);
          }
        #endif
      } /* End of block comment 1 */
    } /* @ End of if(NVM_IDLE == NvM_RestoreBlockstate) */
  } /* @ End of if(NVM_FIRSTINITALL_ROMBLK_PROCESS == NvM_FirstInitAllState) */
}
/* polyspace-end CODE-METRIC:VG CODE-METRIC:LEVEL CODE-METRIC:CALLS [Justified:Low] "Conditional Pass : Changes have wide impact" */
#endif

/* @Trace: ECUC_NvM_00028 ECUC_NvM_00116 ECUC_NvM_00491 ECUC_NvM_00539 */
#if((NVM_API_CONFIG_CLASS_3 == NVM_API_CONFIG_CLASS) && \
  (0 < NVM_TOTAL_NUM_OF_FIRSTINITALL_BLOCKS))
/*******************************************************************************
** Function Name        : NvM_ProcessFirstInitAllBlocks                       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function implemented job functions follow:     **
**                        NvM_FirstInitAll()                                  **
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
** Return parameter     : varStatus                                           **
**                                                                            **
** Preconditions        : NvM should be initialized.                          **
**                                                                            **
** Remarks              : Global Variable(s)    : NvM_FirstInitAllState,      **
**                        NvM_BlockIdx, NvM_FirstInitAllCnt,                  **
**                        NvM_SubState, NvM_RamIndex, NvM_BlkMngmntType       **
**                                                                            **
**                        Function(s) invoked   : BswM_NvM_CurrentBlockMode(),**
**                        NvM_FirstInitAllProcess(), NvM_EndProcessBlock(),   **
**                        NvM_ProcessEraseInvalidBlk(),                       **
**                        SchM_Enter_NvM_RAM_INDEX(),                         **
**                        SchM_Exit_NvM_RAM_INDEX(), NvM_ProcessWriteBlock()  **
*******************************************************************************/
/* polyspace-begin CODE-METRIC:VG CODE-METRIC:LEVEL CODE-METRIC:CALLS [Justified:Low] "Conditional Pass : Changes have wide impact" */
FUNC(void, NVM_CODE) NvM_ProcessFirstInitAllBlocks(void)
{
  VAR(uint16, AUTOMATIC) indexCnt;
  VAR(NvM_BlockIdType, AUTOMATIC) blockId;
  VAR(uint16, AUTOMATIC) blkParams;
  switch (NvM_FirstInitAllState)
  {
    case NVM_FIRSTINITALL_INIT:
      /* @Trace: ECUC_NvM_00116 SWS_NvM_00892 SWS_NvM_00912 SWS_NvM_00930 */
      /*         SWS_NvM_00933 */
      for(indexCnt = NVM_ZERO; indexCnt < 
        NVM_TOTAL_NUM_OF_FIRSTINITALL_BLOCKS; indexCnt++)
      {
        /* @Trace: ECUC_NvM_00028 ECUC_NvM_00497 ECUC_NvM_00539 */
        #if(STD_OFF == NVM_DYNAMIC_CONFIGURATION)
          if(NVM_ONE != NvM_BlockIdx)
        #endif
          {
            blockId = NvM_FirstInitAllBlocks[indexCnt];
            blkParams = NvM_BlkDescTbls[blockId].usBlkParams;
            NVM_SET_JOB_RESULT(blockId, NVM_REQ_PENDING);
            if(NVM_BSWM_BLOCK_STATUS_INFORMATION == 
              (blkParams & NVM_BSWM_BLOCK_STATUS_INFORMATION))
            {
              BswM_NvM_CurrentBlockMode(blockId, NVM_REQ_PENDING);
            }
          }
      }

      NvM_FirstInitAllCnt = NVM_ZERO;
      NvM_FirstInitAllState = NVM_FIRSTINITALL_PROCESS;
    break;
    case NVM_FIRSTINITALL_PROCESS:
      /* @Trace: SWS_NvM_00913 */
      NvM_FirstInitAllProcess();
    break;

    case NVM_FIRSTINITALL_ROMBLK_PROCESS:
      /* @Trace: SWS_NvM_00913 */
      NvM_FirstInitAllProcess();
    break;

    case NVM_FIRSTINITALL_INVALI_PROCESS:
      if(NVM_ONE == NvM_BlockIdx)
      {
        /* @Trace: SWS_NvM_00312 */
        NvM_EndProcessBlock(NVM_REQ_NOT_OK);
        NvM_FirstInitAllCnt++;
        NvM_FirstInitAllState = NVM_FIRSTINITALL_PROCESS;
      }
      else
      {
        /* @Trace: SWS_NvM_00927 SWS_NvM_00928 */
        NvM_ProcessEraseInvalidBlk();
        if(NVM_SUB_IDLE == NvM_SubState)
        {
          /* @Trace: ECUC_NvM_00028 ECUC_NvM_00062 ECUC_NvM_00494 ECUC_NvM_00539 */
          #if(STD_ON == NVM_DATASET_PRESENT)
            if(NVM_BLOCK_DATASET == NvM_BlkMngmntType)
            {
              /* End of loop NVblock and set request result if have error */
              if((NVM_REQ_NOT_OK == NvM_JobResultLowLevel) ||
                (NVM_ZERO == NvM_RamIndex[NvM_BlockIdx]))
              {
                /* @Trace: SWS_NvM_00923 */
                NvM_EndProcessBlock(NvM_JobResultLowLevel);
                NvM_FirstInitAllCnt++;
                NvM_FirstInitAllState = NVM_FIRSTINITALL_PROCESS;
              }
              else
              {
                /* @Trace: SWS_NvM_00929 */
                SchM_Enter_NvM_RAM_INDEX();
                NvM_RamIndex[NvM_BlockIdx]--;
                SchM_Exit_NvM_RAM_INDEX();
                NvM_SubState = NVM_ERASEINVALIDATE_START;
              }
            } /* @ End of if(NVM_BLOCK_DATASET == NvM_BlkMngmntType) */
            else
          #endif
            {
              NvM_EndProcessBlock(NvM_JobResultLowLevel);
              NvM_FirstInitAllCnt++;
              NvM_FirstInitAllState = NVM_FIRSTINITALL_PROCESS;
            }
        } /* @ End of if(NVM_IDLE == NvM_SubState) */
      } /* @ End else part of if(NVM_ONE == NvM_BlockIdx) */
    break;

    case NVM_FIRSTINITALL_WRITEBLK_PROCESS:
      /* @Trace: SWS_NvM_00913 SWS_NvM_00916 SWS_NvM_00931 */
      NvM_ProcessWriteBlock();
      if(NVM_IDLE == NvM_SubState)
      {
        NvM_FirstInitAllCnt++;
        NvM_FirstInitAllState = NVM_FIRSTINITALL_PROCESS;
      }
    break;

    default:
      /* Do nothing */
      break;
  } /* End of switch (NvM_FirstInitAllState) */
} /* End of function body */
/* polyspace-end CODE-METRIC:VG CODE-METRIC:LEVEL CODE-METRIC:CALLS [Justified:Low] "Conditional Pass : Changes have wide impact" */
#endif

/*******************************************************************************
** Function Name        : NvM_UpdateRamStateStatus                            **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This is the internal function to change the RAM     **
**                        status                                              **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : status                                              **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : NvM should be initialized                           **
**                                                                            **
** Remarks              : Global Variable(s)    : NvM_RamStatus, NvM_RamAddr, **
**                        NvM_NvmBlkDescTbl, NvM_BlockIdx, NvM_MirrorBuffer   **
**                                                                            **
**                        Function(s) invoked   :                             **
**                        SchM_Exit_NvM_RAM_STATUS_PROTECTION()               **
**                        SchM_Enter_NvM_RAM_STATUS_PROTECTION()              **
*******************************************************************************/
#if(STD_ON == UPDATE_RAM_STATUS_ENABLE)
/* polyspace-begin CODE-METRIC:CALLING [Justified:Low] "Conditional Pass : Changes have wide impact" */
NVM_STATIC FUNC(void, NVM_CODE) NvM_UpdateRamStateStatus(
  VAR(uint8, AUTOMATIC) status)
{
  P2VAR(uint16, AUTOMATIC, NVM_VAR_NOINIT) ptrRamStatus;
  if((NULL_PTR != NvM_NvmBlkDescTbl) && 
    (NVM_TOTAL_NUM_OF_NVRAM_BLOCKS > NvM_BlockIdx))
  { /* Start of block comment 1 */
    /* @Trace: SWS_NvM_00129 */
    ptrRamStatus = &NvM_RamStatus[NvM_BlockIdx];

    /*
     * Checking with NvM_RamAddr is required because RAM Address
     * pointer can be passed though the permanent block is configured and the
     * status maintained in this block is only for content of the RAM block
     */
    if(((NvM_NvmBlkDescTbl->usBlkParams & NVM_BLOCK_USE_SETRAMBLOCKSTATUS)
      == NVM_BLOCK_USE_SETRAMBLOCKSTATUS) && (
    /* @Trace: ECUC_NvM_00482 */
    #if(STD_ON == NVM_RAM_BLOCK_DATA_ADDRESS)
      (NvM_NvmBlkDescTbl->pRamBlkData == NvM_RamAddr) ||
    #endif
      (NVM_FALSE == NVM_TRUE)
    /* @Trace: ECUC_NvM_00519 ECUC_NvM_00520 ECUC_NvM_00521 */
    #if(STD_ON == NVM_BLOCK_USE_SYNC_MECHANISM)
      || ((&NvM_MirrorBuffer[0] == NvM_RamAddr) && 
      (NVM_BLOCK_USE_SYNC_MECHANISM_ENABLE ==
      (NvM_NvmBlkDescTbl->usBlkParams & NVM_BLOCK_USE_SYNC_MECHANISM_ENABLE)))
    #endif
    ))
    { /* Start of block comment 2 */
      /* @Trace: SWS_NvM_00128 SWS_NvM_00132 SWS_NvM_00133 SWS_NvM_00548 */
      /*         SWS_NvM_00935 */
      SchM_Enter_NvM_RAM_STATUS_PROTECTION();
      /* Set the RAM status */
      *(ptrRamStatus) = ((*ptrRamStatus) & NVM_CLEAR_RAM_INTERNAL_STATE) |
        status;
      SchM_Exit_NvM_RAM_STATUS_PROTECTION();
    } /* End of block comment 2 */
  } /* End of block comment 1 */
} /* End of function body */
/* polyspace-end CODE-METRIC:CALLING [Justified:Low] "Conditional Pass : Changes have wide impact" */
#endif

/*******************************************************************************
** Function Name        : NvM_CalcBlkNumber                                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function to be used to calculate the block number   **
**                        based on Block Management type.                     **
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
** Return parameter     : blkNumber                                           **
**                                                                            **
** Preconditions        : NvM should be initialized.                          **
**                                                                            **
** Remarks              : Global Variable(s)     : NvM_BlkMngmntType,         **
**                        NvM_NvmBlkDescTbl, NvM_ReStatus, NvM_FirstBlock,    **
**                        NvM_RamIndex                                        **
**                        Function(s) invoked    : None                       **
*******************************************************************************/
/* @Trace: SRS_Mem_08528 */
NVM_STATIC FUNC(uint16, NVM_CODE) NvM_CalcBlkNumber(void)
{
  VAR(uint16, AUTOMATIC) blkNumber;
  VAR(uint8, AUTOMATIC) indexCnt;
  /* @Trace: ECUC_NvM_00028 ECUC_NvM_00062 ECUC_NvM_00494 ECUC_NvM_00539 */
  #if(STD_ON == NVM_DATASET_PRESENT)
    if(NVM_BLOCK_DATASET == NvM_BlkMngmntType)
    {
      /* @Trace: SWS_NvM_00006 SWS_NvM_00051 SWS_NvM_00122 SWS_NvM_00137 */
      /*         SWS_NvM_00144 SWS_NvM_00338 SWS_NvM_00340 SWS_NvM_00374 */
      /*         SWS_NvM_00559 SWS_NvM_00769 */
      /* Update the index to value in RAM index field */
      indexCnt = NvM_RamIndex[NvM_BlockIdx];
    }
    else
  #endif
    if(NVM_BLOCK_REDUNDANT == NvM_BlkMngmntType)
    {
      /* @Trace: SWS_NvM_00001 SWS_NvM_00047 SWS_NvM_00051 SWS_NvM_00122 */
      /*         SWS_NvM_00137 SWS_NvM_00343 SWS_NvM_00558 */
      if (NVM_RE_CHK_NONE != NvM_ReStatus)
      {
        if (NVM_RE_COPY_FIRST != NvM_FirstBlock)
        {
          /* Update the index to one for 2nd NV block of Redundant block */
          indexCnt = (uint8)NVM_ONE;
        }
        else
        {
          indexCnt = (uint8)NVM_ZERO;
        }
      }
      else
      {
        if (NVM_RE_COPY_FIRST != NvM_FirstBlock)
        {
          /*
           * Update the index to one for Native block and for 1st NV block of
           * Redundant block
           */
          indexCnt = (uint8)NVM_ZERO;
        }
        else
        {
          indexCnt = (uint8)NVM_ONE;
        }
      }
    } /* @End of if(NVM_BLOCK_REDUNDANT == NvM_BlkMngmntType) */
    else /* @(NvM_BlkMngmntType == NVM_BLOCK_NATIVE) */
    {
      /* @Trace: SWS_NvM_00000 SWS_NvM_00051 SWS_NvM_00122 SWS_NvM_00137 */
      /*         SWS_NvM_00557 */
      indexCnt = (uint8)NVM_ZERO;
    }
    /* @Trace: SWS_NvM_00051 SWS_NvM_00122 SWS_NvM_00123 SWS_NvM_00125 */
    /*         SWS_NvM_00138 */
    blkNumber = NvM_NvmBlkDescTbl->usNvBlkBaseNumber + indexCnt;

  return(blkNumber);

} /* End of function body */

/*******************************************************************************
** Function Name        : NvM_UpdateGlobalVars                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function to be used to update global variables.     **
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
** Preconditions        : NvM should be initialized                           **
**                                                                            **
**                                                                            **
** Remarks              : Global Variable(s)     : NvM_BlkMngmntType,         **
**                        NvM_BlockLength, NvM_RamAddr, NvM_State,            **
**                        NvM_NvmBlkDescTbl, NvM_MirrorCount, NvM_CrcStepCnt, **
**                        NvM_WriteVerify, NvM_MirrorBuffer, NvM_ReStatus,    **
**                        NvM_FirstBlock, NvM_BackUp, NvM_DemEvent            **
**                        Function(s) invoked   : None                        **
*******************************************************************************/
/* @Trace: ECUC_NvM_00028 ECUC_NvM_00117 ECUC_NvM_00491 ECUC_NvM_00539 */
/*         ECUC_NvM_00549 */
#if((0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS) || \
  (0 < NVM_TOTAL_NUM_OF_WRITEALL_BLOCKS) || (NVM_API_CONFIG_CLASS != \
  NVM_API_CONFIG_CLASS_1))
NVM_STATIC FUNC(void, NVM_CODE) NvM_UpdateGlobalVars(void)
{
  /* @Trace: SWS_NvM_00143 */
  /* Update the commonly used Global variables */
  NvM_BlockLength = NvM_NvmBlkDescTbl->usNvBlkDataLength;
  NvM_BlkMngmntType = NvM_NvmBlkDescTbl->enBlkMngmntType;
  /* @Trace: ECUC_NvM_00519 ECUC_NvM_00520 ECUC_NvM_00521 */
  #if(STD_ON == NVM_BLOCK_USE_SYNC_MECHANISM)
    /* @Trace: ECUC_NvM_00028 ECUC_NvM_00518 ECUC_NvM_00539 */
    NvM_MirrorCount = NVM_REPEAT_MIRROR_OPERATIONS;
  #endif
  /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
  #if(STD_ON == NVM_CRC_SUPPORT)
    NvM_CrcStepCnt = NVM_ZERO;
  #endif
  /* @Trace: ECUC_NvM_00479 ECUC_NvM_00520 ECUC_NvM_00534 */
  #if(STD_ON == NVM_WRITE_VERIFICATION)
    NvM_WriteVerify = NVM_ZERO;
  #endif

  if((NVM_READALL_SID == NvM_State) || 
    (NVM_WRITEALL_SID == NvM_State))
  { /* Start block comment 1 */
    /* @Trace: ECUC_NvM_00482 */
    #if(STD_ON == NVM_RAM_BLOCK_DATA_ADDRESS)
      if(NULL_PTR != NvM_NvmBlkDescTbl->pRamBlkData)
      {
        /* polyspace-begin CERT-C:EXP36-C [Justified:Low] "Follow AUTOSAR specification, NvM does not know user data type so It need to be cast from (void*) to (uint8*) " */
        NvM_RamAddr = (uint8*)NvM_NvmBlkDescTbl->pRamBlkData;
        /* polyspace-end CERT-C:EXP36-C [Justified:Low] "Follow AUTOSAR specification, NvM does not know user data type so It need to be cast from (void*) to (uint8*) " */
      }
    #endif
    /* @Trace: ECUC_NvM_00519 ECUC_NvM_00520 ECUC_NvM_00521 */
    #if(STD_ON == NVM_BLOCK_USE_SYNC_MECHANISM)
      if(NVM_BLOCK_USE_SYNC_MECHANISM_ENABLE == 
        (NvM_NvmBlkDescTbl->usBlkParams & 
        NVM_BLOCK_USE_SYNC_MECHANISM_ENABLE))
      {
        NvM_RamAddr = (uint8*)&NvM_MirrorBuffer[0];
      }
    #endif
  } /* End block comment 1 */
  /* Clear the Redundant status flag */
  NvM_ReStatus = NVM_RE_CHK_NONE;
  NvM_FirstBlock = NVM_RE_ORIGINAL_FIRST;
  NvM_BackUp = NVM_FALSE;

  NvM_DemEvent.hardwareEvent = NVM_FALSE;
  NvM_DemEvent.integrityFailedEvent = NVM_FALSE;
  NvM_DemEvent.reqFailedEvent = NVM_FALSE;
  NvM_DemEvent.verifyFailedEvent = NVM_FALSE;
  NvM_DemEvent.writeProtectedEvent = NVM_FALSE;
  NvM_DemEvent.wrongBlockIdEvent = NVM_FALSE;
  NvM_DemEvent.lossOfRedundancy = NVM_FALSE;
} /* End of function body */
#endif
/*******************************************************************************
** Function Name        : NvM_EndProcessBlock                                 **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function to end the processing of any request.      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : requestResult                                       **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : NvM should be initialized                           **
**                                                                            **
** Remarks              : Global Variable(s)     : NvM_State, NvM_ReStatus,   **
**                        NvM_RamStatus, NvM_BlockIdx, NvM_SubState,          **
**                        NvM_HighPriorityRequest, NvM_FirstInitAllState,     **
**                        NvM_NotifiedGlobalStatus, NvM_ValidateAllState,     **
**                        NvM_BlkDescTbls, NvM_FirstBlock, NvM_MirrorCount    **
**                        NvM_DemEvent                                        **
**                        Function(s) invoked    :                            **
**                        SchM_Enter_NvM_RAM_STATUS_PROTECTION(),             **
**                        SchM_Exit_NvM_RAM_STATUS_PROTECTION(),              **
**                        BswM_NvM_CurrentBlockMode(), NvM_ImmQueuePosClear(),**
**                        NvM_StdQueuePosClear(), Dem_SetEventStatus()        **
*******************************************************************************/
/* @Trace: SRS_Mem_00125 */
/* polyspace-begin CODE-METRICS:VG CODE-METRIC:LEVEL CODE-METRIC:CALLS CODE-METRIC:CALLING CODE-METRICS:PATH [Justified:Low] "High risk of code changes: Changes have wide impact" */
NVM_STATIC FUNC(void, NVM_CODE) NvM_EndProcessBlock(
  VAR(NvM_RequestResultType, AUTOMATIC) requestResult)
{
  P2CONST(NvM_BlkDescTbl, AUTOMATIC, NVM_CONST) ptrBlkDescTbl;
  /* @Trace: ECUC_NvM_00506 */
  #if(STD_ON == NVM_SINGLE_BLOCK_CALLBACK)
    /* @Trace: SWS_NvM_91002 */
    VAR(NvM_BlockRequestType, AUTOMATIC) blockRequest;
    VAR(boolean, AUTOMATIC) isCallback;
    /* @Trace: SWS_NvM_00176 */
    isCallback = NVM_TRUE;
  #endif

    /* @Trace: SWS_NvM_00301 SWS_NvM_00318 SWS_NvM_00940 */
    ptrBlkDescTbl = &NvM_BlkDescTbls[NvM_BlockIdx];
    /* @Trace: ECUC_NvM_00028 ECUC_NvM_00116 ECUC_NvM_00117 ECUC_NvM_00491 */
    /*         ECUC_NvM_00539 ECUC_NvM_00549 ECUC_NvM_00557 */
    #if((0 < NVM_TOTAL_NUM_OF_WRITEALL_BLOCKS) || \
      (0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS) || \
      ((0 < NVM_TOTAL_NUM_OF_VALIDATEALL_BLOCKS) && \
      (NVM_API_CONFIG_CLASS_1 != NVM_API_CONFIG_CLASS)) || \
      ((0 < NVM_TOTAL_NUM_OF_FIRSTINITALL_BLOCKS) && \
      (NVM_API_CONFIG_CLASS_3 == NVM_API_CONFIG_CLASS)))
    if((NVM_READALL_SID != NvM_State) && (NVM_WRITEALL_SID != NvM_State)
      && (NVM_FIRSTINITALL_SID != NvM_State) && 
      (NVM_VALIDATEALL_SID != NvM_State))
    #endif
    { /* Start block comment 1 */
      /* @Trace: ECUC_NvM_00028 ECUC_NvM_00491 ECUC_NvM_00498 ECUC_NvM_00539 */
      #if(NVM_API_CONFIG_CLASS_1 != NVM_API_CONFIG_CLASS)
        #if(STD_ON == NVM_JOB_PRIORITIZATION) && \
          (STD_ON == NVM_IMM_JOB_PRIORITY)
          if(((NVM_WRITEBLOCK_SID == NvM_State) || 
            (NVM_WRITEPRAMBLOCK_SID == NvM_State)) && 
            (NVM_IMM_PRIORITY == ptrBlkDescTbl->ucBlkJobPriority))
          {
            /* Clear the Queue for the particular request */
            NvM_ImmQueuePosClear();
          }
          else
        #endif
          {
            NvM_StdQueuePosClear();
          }
      #else
        NVM_UNUSED(NvM_State);
      #endif
    } /* End block comment 1 */
    /* @Trace: ECUC_NvM_00028 ECUC_NvM_00116 ECUC_NvM_00117 ECUC_NvM_00491 */
    /*         ECUC_NvM_00539 ECUC_NvM_00549 ECUC_NvM_00557 */
    #if((0 < NVM_TOTAL_NUM_OF_WRITEALL_BLOCKS) || \
      (0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS) || \
      ((0 < NVM_TOTAL_NUM_OF_VALIDATEALL_BLOCKS) && \
      (NVM_API_CONFIG_CLASS_1 != NVM_API_CONFIG_CLASS)) || \
      ((0 < NVM_TOTAL_NUM_OF_FIRSTINITALL_BLOCKS) && \
      (NVM_API_CONFIG_CLASS_3 == NVM_API_CONFIG_CLASS)))
    else
    {
      if(NVM_REQ_OK != requestResult)
      {
        NvM_NotifiedGlobalStatus = NVM_REQ_NOT_OK;
      }
    }
    #endif
    /* Update the block specific RAM status */
    SchM_Enter_NvM_RAM_STATUS_PROTECTION();
    {
      NvM_RamStatus[NvM_BlockIdx] =
      ((NvM_RamStatus[NvM_BlockIdx] & NVM_NOT_ERROR_BIT_MASK)
        | (requestResult));
    }
    SchM_Exit_NvM_RAM_STATUS_PROTECTION();

    if(NVM_BSWM_BLOCK_STATUS_INFORMATION == ((ptrBlkDescTbl->usBlkParams) & 
      NVM_BSWM_BLOCK_STATUS_INFORMATION))
    {
      /* @Trace: SWS_NvM_00891 SWS_NvM_00949 */
      BswM_NvM_CurrentBlockMode(NvM_BlockIdx, requestResult);
    }
    /* @Trace: ECUC_NvM_00506 */
    #if(STD_ON == NVM_SINGLE_BLOCK_CALLBACK)
      if(NULL_PTR != ptrBlkDescTbl->pNvMNotification_BlockId)
      {
        /* @Trace: SWS_NvM_00113 SWS_NvM_00176 SWS_NvM_00383 SWS_NvM_00384 */
        /*         SWS_NvM_00467 SWS_NvM_00694 SWS_NvM_00698 SWS_NvM_00699 */
        /*         SWS_NvM_00700 SWS_NvM_00701 SWS_NvM_00702 SWS_NvM_00705 */
        /*         SWS_NvM_00706 */
        /* Invoke the single block callback notification, if configured */
        if((NVM_READBLOCK_SID == NvM_State) || 
          (NVM_READPRAMBLOCK_SID == NvM_State))
        {
          blockRequest = NVM_READ_BLOCK;
        }
        else if((NVM_WRITEBLOCK_SID == NvM_State) || 
          (NVM_WRITEPRAMBLOCK_SID == NvM_State))
        {
          blockRequest = NVM_WRITE_BLOCK;
        }
        else if((NVM_RESTOREBLOCKDEFAULTS_SID == NvM_State) || 
          (NVM_RESTOREPRAMBLOCKDEFAULTS_SID == NvM_State))
        {
          blockRequest = NVM_RESTORE_BLOCK_DEFAULTS;
        }
        else if(NVM_ERASENVBLOCK_SID == NvM_State)
        {
          blockRequest = NVM_ERASE_NV_BLOCK;
        }
        else if(NVM_INVALIDATENVBLOCK_SID == NvM_State)
        {
          blockRequest = NVM_INVALIDATE_NV_BLOCK;
        }
        /* @Trace: ECUC_NvM_00117 */
        #if(0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS)
        else if(NVM_READALL_SID == NvM_State)
        {
          blockRequest = NVM_READ_ALL_BLOCK;
        }
        #endif
        else
        {
          blockRequest = NVM_READ_BLOCK;
          isCallback = NVM_FALSE;
        }
        if(NVM_TRUE == isCallback)
        {
          /* @Trace: SWS_NvM_00176 SWS_NvM_00347 SWS_NvM_00383 SWS_NvM_00384 */
          /*         SWS_NvM_00467 SWS_NvM_00694 SWS_NvM_00698 SWS_NvM_00699 */
          /*         SWS_NvM_00700 SWS_NvM_00701 SWS_NvM_00702 SWS_NvM_00705 */
          /*         SWS_NvM_00706 SWS_NvM_00735 SWS_NvM_00740 SWS_NvM_00742 */
          /*         SWS_NvM_00846 */
          (void)ptrBlkDescTbl->pNvMNotification_BlockId(
            blockRequest, requestResult);
        }
      } /* if(NULL_PTR != ptrBlkDescTbl->pNvMNotification_BlockId) */
    #endif
    /* @Trace: SWS_NvM_00175 */
    /* Clear the Redundant status flag  */
    NvM_ReStatus = NVM_RE_CHK_NONE;
    NvM_FirstBlock = NVM_RE_ORIGINAL_FIRST;

    /* Clear sub state */
    NvM_SubState = NVM_SUB_IDLE;

    if(NVM_REQ_OK != requestResult)
    {
      /* Report error to Dem */
      NVM_UNUSED(requestResult);
#if defined(NVM_E_HARDWARE)
      if (NVM_TRUE == NvM_DemEvent.hardwareEvent)
      {
        NvM_DemEvent.hardwareEvent = NVM_FALSE;
        (void)Dem_SetEventStatus(NVM_E_HARDWARE, DEM_EVENT_STATUS_FAILED);
      }
  #endif
#if defined(NVM_E_INTEGRITY_FAILED)
      if (NVM_TRUE == NvM_DemEvent.integrityFailedEvent)
      {
        NvM_DemEvent.integrityFailedEvent = NVM_FALSE;
        (void)Dem_SetEventStatus(NVM_E_INTEGRITY_FAILED, DEM_EVENT_STATUS_FAILED);
      }
#endif
#if defined(NVM_E_REQ_FAILED)
      if (NVM_TRUE == NvM_DemEvent.reqFailedEvent)
      {
        NvM_DemEvent.reqFailedEvent = NVM_FALSE;
        (void)Dem_SetEventStatus(NVM_E_REQ_FAILED, DEM_EVENT_STATUS_FAILED);
      }
#endif
#if defined(NVM_E_VERIFY_FAILED)
      if (NVM_TRUE == NvM_DemEvent.verifyFailedEvent)
      {
        NvM_DemEvent.verifyFailedEvent = NVM_FALSE;
        (void)Dem_SetEventStatus(NVM_E_VERIFY_FAILED, DEM_EVENT_STATUS_FAILED);
      }
#endif
#if defined(NVM_E_WRITE_PROTECTED)
      if (NVM_TRUE == NvM_DemEvent.writeProtectedEvent)
      {
        NvM_DemEvent.writeProtectedEvent = NVM_FALSE;
        (void)Dem_SetEventStatus(NVM_E_WRITE_PROTECTED, DEM_EVENT_STATUS_FAILED);
      }
#endif
#if defined(NVM_E_WRONG_BLOCK_ID)
      if (NVM_TRUE == NvM_DemEvent.wrongBlockIdEvent)
      {
        NvM_DemEvent.wrongBlockIdEvent = NVM_FALSE;
        (void)Dem_SetEventStatus(NVM_E_WRONG_BLOCK_ID, DEM_EVENT_STATUS_FAILED);
      }
#endif
#if defined(NVM_E_LOSS_OF_REDUNDANCY)
      if (NVM_TRUE == NvM_DemEvent.lossOfRedundancy)
      {
        NvM_DemEvent.lossOfRedundancy = NVM_FALSE;
        (void)Dem_SetEventStatus(NVM_E_LOSS_OF_REDUNDANCY, DEM_EVENT_STATUS_FAILED);
      }
#endif
    }
    /* @Trace: ECUC_NvM_00028 ECUC_NvM_00116 ECUC_NvM_00117 ECUC_NvM_00491 */
    /*         ECUC_NvM_00539 ECUC_NvM_00549 ECUC_NvM_00557 SWS_NvM_00570 */
    /*         SWS_NvM_00937 */
    #if((0 < NVM_TOTAL_NUM_OF_WRITEALL_BLOCKS) || \
      (0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS) || \
      ((0 < NVM_TOTAL_NUM_OF_VALIDATEALL_BLOCKS) && \
      (NVM_API_CONFIG_CLASS_1 != NVM_API_CONFIG_CLASS)) || \
      ((0 < NVM_TOTAL_NUM_OF_FIRSTINITALL_BLOCKS) && \
      (NVM_API_CONFIG_CLASS_3 == NVM_API_CONFIG_CLASS)))
      if((NVM_READALL_SID != NvM_State) && (NVM_WRITEALL_SID != NvM_State) 
        && (NVM_FIRSTINITALL_SID != NvM_State) && 
        (NVM_VALIDATEALL_SID != NvM_State))
    #endif
      {
        /* Clear the main state only in case of single block requests */
        NvM_State = NVM_IDLE;
      }
      /* @Trace: ECUC_NvM_00028 ECUC_NvM_00491 ECUC_NvM_00498 ECUC_NvM_00539 */
    #if((NVM_API_CONFIG_CLASS_1 != NVM_API_CONFIG_CLASS) && \
      (STD_ON == NVM_JOB_PRIORITIZATION) && (STD_ON == NVM_IMM_JOB_PRIORITY))
      if(NVM_TRUE == NvM_HighPriorityRequest)
      {
        /* @Trace: ECUC_NvM_00028 ECUC_NvM_00116 ECUC_NvM_00491 ECUC_NvM_00539 */
        #if((0 < NVM_TOTAL_NUM_OF_FIRSTINITALL_BLOCKS) && \
          (NVM_API_CONFIG_CLASS_3 == NVM_API_CONFIG_CLASS))
          if(NVM_IDLE != NvM_FirstInitAllState)
          {
            NvM_FirstInitAllState = NVM_FIRSTINITALL_PROCESS;
            NvM_State = NVM_FIRSTINITALL_SID;
          }
          else
        #endif
        /* @Trace: ECUC_NvM_00028 ECUC_NvM_00491 ECUC_NvM_00539 ECUC_NvM_00557 */
        #if((0 < NVM_TOTAL_NUM_OF_VALIDATEALL_BLOCKS) && \
          (NVM_API_CONFIG_CLASS_1 != NVM_API_CONFIG_CLASS))
          if(NVM_VALIDATEALL_IDLE != NvM_ValidateAllState)
          {
            NvM_State = NVM_VALIDATEALL_SID;
            /* @Trace: ECUC_NvM_00519 ECUC_NvM_00520 ECUC_NvM_00521 */
            #if(STD_ON == NVM_BLOCK_USE_SYNC_MECHANISM)
              /* @Trace: ECUC_NvM_00028 ECUC_NvM_00518 ECUC_NvM_00539 */
              NvM_MirrorCount = NVM_REPEAT_MIRROR_OPERATIONS;
            #endif
          }
          else
        #endif
          {
            /* Else loop added to avoid QAC warning */
            NVM_UNUSED(NvM_State);
          }
          NvM_HighPriorityRequest = NVM_FALSE;
      } /* @End of if(NVM_TRUE == NvM_HighPriorityRequest) */
    #endif
} /* End of function body */
/* polyspace-end CODE-METRICS:VG CODE-METRIC:LEVEL CODE-METRIC:CALLS CODE-METRIC:CALLING CODE-METRICS:PATH [Justified:Low] "High risk of code changes: Changes have wide impact" */

/* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
/*         ECUC_NvM_00556 */
#if((STD_ON == NVM_CRC_SUPPORT) && \
  (STD_ON == NVM_BLOCK_USE_CRC_COMP_MECHANISM)) 
/*******************************************************************************
** Function Name        : NvM_CalculateCrcOffset                              **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function implemented job functions follow:     **
**                        NvM_CalculateCrcOffset()                            **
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
** Return parameter     : varStatus                                           **
**                                                                            **
** Preconditions        : NvM should be initialized.                          **
**                                                                            **
** Remarks              : Global Variable(s)    : NvM_CompareBlocks,          **
**                        NvM_NvmBlkDescTbl, NvM_CrcOffSet, NvM_RamIndex      **
**                        Function(s) invoked   : None                        **
*******************************************************************************/
/* @Trace: ECUC_NvM_00028 ECUC_NvM_00117 ECUC_NvM_00491 ECUC_NvM_00539 */
/*         ECUC_NvM_00549 */
#if((0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS) || \
  (0 < NVM_TOTAL_NUM_OF_WRITEALL_BLOCKS) || (NVM_API_CONFIG_CLASS != \
  NVM_API_CONFIG_CLASS_1))
NVM_STATIC FUNC(void, NVM_CODE) NvM_CalculateCrcOffset(
  VAR(NvM_BlockIdType, AUTOMATIC) blockId)
{
  /* @Trace: SWS_NvM_00212 SWS_NvM_00852 */
  /* Calculate crc offset */
  VAR(uint16, AUTOMATIC) varCnt;
  VAR(NvM_BlockIdType, AUTOMATIC) varBlockIdx;
  NvM_CrcOffSet = NVM_ZERO;
  /* @Trace: ECUC_NvM_00476 */
  for(varCnt = NVM_ZERO; varCnt < NVM_COMPARE_NUM_NVRAM_BLOCK; varCnt++)
  {
    varBlockIdx = NvM_CompareBlocks[varCnt];
    if(varBlockIdx == blockId)
    {
      break;
    }
    else
    {
      /* @Trace: ECUC_NvM_00028 ECUC_NvM_00062 ECUC_NvM_00494 ECUC_NvM_00539 */
      #if(STD_ON == NVM_DATASET_PRESENT)
        if (NVM_BLOCK_DATASET == NvM_NvmBlkDescTbl->enBlkMngmntType)
        {
          NvM_CrcOffSet += (uint32)(NvM_NvmBlkDescTbl->ucNumOfNvBlks);
        }
        else
      #endif
        {
          NvM_CrcOffSet += (uint32)NVM_ONE;
        }
    }
  } /* End of for(varCnt = NVM_ZERO; ... */
  /* @Trace: ECUC_NvM_00028 ECUC_NvM_00062 ECUC_NvM_00494 ECUC_NvM_00539 */
  #if(STD_ON == NVM_DATASET_PRESENT)
    if (NVM_BLOCK_DATASET == NvM_NvmBlkDescTbl->enBlkMngmntType)
    {
      NvM_CrcOffSet += NvM_RamIndex[blockId];
    }
  #endif
} /* End of function body */
#endif
/*******************************************************************************
** Function Name        : NvM_CompareCrcMechanism                             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function implemented job functions follow:     **
**                        NvM_CompareCrcMechanism()                           **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : varCrcLength, varCRCSIDIndex                        **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : cmpMatch                                            **
**                                                                            **
** Preconditions        : NvM should be initialized.                          **
**                                                                            **
** Remarks              : Global Variable(s)    : NvM_LsbArray, NvM_CrcOffSet,**
**                        NvM_ReadCRCSID                                      **
**                        Function(s) invoked   : None                        **
*******************************************************************************/
NVM_STATIC FUNC(boolean, NVM_CODE) NvM_CompareCrcMechanism(
  VAR(uint8, AUTOMATIC) varCrcLength,
  VAR(uint8, AUTOMATIC) varCRCSIDIndex)
{
  VAR(boolean, AUTOMATIC) cmpMatch;

  cmpMatch = NVM_FALSE;
  /* @Trace: ECUC_NvM_00476 */
  NvM_CrcOffSet %= NVM_COMPARE_NUM_NV_BLOCK;
  /* @Trace: ECUC_NvM_00061 ECUC_NvM_00476 */
  #if(STD_ON == NVM_CRC8_SUPPORT)
    if(NVM_CRC_1BYTE == varCrcLength)
    {
      if(NvM_ReadCRCSID[varCRCSIDIndex] == NvM_LsbArray[NvM_CrcOffSet])
      {
        /* @Trace: SWS_NvM_00852 */
        cmpMatch = NVM_TRUE;
      }
    }
  #endif
  /* @Trace: ECUC_NvM_00061 ECUC_NvM_00476 */
  #if(STD_ON == NVM_CRC16_SUPPORT)
    if(NVM_CRC_2BYTE == varCrcLength)
    {
      if((NvM_ReadCRCSID[varCRCSIDIndex] == NvM_MsbArray[NvM_CrcOffSet]) && (
        NvM_ReadCRCSID[varCRCSIDIndex + NVM_ONE] == 
        NvM_LsbArray[NvM_CrcOffSet]))
      {
        /* @Trace: SWS_NvM_00852 */
        cmpMatch = NVM_TRUE;
      }
    }
  #endif
  /* @Trace: ECUC_NvM_00061 ECUC_NvM_00476 */
  #if(STD_ON == NVM_CRC32_SUPPORT)
    if(NVM_CRC_4BYTE == varCrcLength)
    {
      if((NvM_ReadCRCSID[varCRCSIDIndex] == NvM_MsbArray[NvM_CrcOffSet]) &&
        (NvM_ReadCRCSID[varCRCSIDIndex + NVM_ONE] == 
        NvM_MidHiArray[NvM_CrcOffSet]) &&
        (NvM_ReadCRCSID[varCRCSIDIndex + NVM_TWO] == 
        NvM_MidLowArray[NvM_CrcOffSet]) &&
        (NvM_ReadCRCSID[varCRCSIDIndex + NVM_THREE] == 
        NvM_LsbArray[NvM_CrcOffSet]))
      {
        /* @Trace: SWS_NvM_00852 */
        cmpMatch = NVM_TRUE;
      }
    }
  #endif
  return cmpMatch;
}

/*******************************************************************************
** Function Name        : NvM_StoreCrcOffset                                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function implemented job functions follow:     **
**                        NvM_StoreCrcOffset()                                **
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
** Preconditions        : NvM should be initialized.                          **
**                                                                            **
** Remarks              : Global Variable(s)    : NvM_NvmBlkDescTbl,          **
**                        NvM_ReadCRCSID, NvM_MsbArray, NvM_MidHiArray,       **
**                        NvM_MidLowArray, NvM_LsbArray                       **
**                        Function(s) invoked   : None                        **
*******************************************************************************/
NVM_STATIC FUNC(void, NVM_CODE) NvM_StoreCrcOffset(void)
{
  /* @Trace: SWS_NvM_00212 SWS_NvM_00852 */
  VAR(uint8, AUTOMATIC) varCrcLength;
  VAR(uint8, AUTOMATIC) varCRCSIDIndex;
  /* @Trace: ECUC_NvM_00532 */
  #if(STD_ON == NVM_STATIC_ID_CHECK)
    VAR(uint16, AUTOMATIC) blkParams;
  #endif

  varCRCSIDIndex = (uint8)NVM_ZERO;
  /* @Trace: ECUC_NvM_00476 */
  NvM_CrcOffSet %= NVM_COMPARE_NUM_NV_BLOCK;
  /* @Trace: ECUC_NvM_00532 */
  #if(STD_ON == NVM_STATIC_ID_CHECK)
    blkParams = NvM_NvmBlkDescTbl->usBlkParams;
    if(NVM_STATIC_BLOCK_ID_CHECK == (blkParams & NVM_STATIC_BLOCK_ID_CHECK))
    {
      varCRCSIDIndex = (uint8)NVM_TWO;
    }
  #endif
    varCrcLength = NvM_NvmBlkDescTbl->ucCrcLength;
  /* @Trace: ECUC_NvM_00061 ECUC_NvM_00476 */
  #if(STD_ON == NVM_CRC8_SUPPORT)
    if(NVM_CRC_1BYTE == varCrcLength)
    {
      NvM_LsbArray[NvM_CrcOffSet] = NvM_ReadCRCSID[varCRCSIDIndex];
    }
  #endif
  /* @Trace: ECUC_NvM_00061 ECUC_NvM_00476 */
  #if(STD_ON == NVM_CRC16_SUPPORT)
    if(NVM_CRC_2BYTE == varCrcLength)
    {
      NvM_MsbArray[NvM_CrcOffSet] = NvM_ReadCRCSID[varCRCSIDIndex];
      NvM_LsbArray[NvM_CrcOffSet] = NvM_ReadCRCSID[varCRCSIDIndex + NVM_ONE];
    }
  #endif
  /* @Trace: ECUC_NvM_00061 ECUC_NvM_00476 */
  #if(STD_ON == NVM_CRC32_SUPPORT)
    if(NVM_CRC_4BYTE == varCrcLength)
    {
      NvM_MsbArray[NvM_CrcOffSet] = NvM_ReadCRCSID[varCRCSIDIndex];
      NvM_MidHiArray[NvM_CrcOffSet] = NvM_ReadCRCSID[varCRCSIDIndex + NVM_ONE];
      NvM_MidLowArray[NvM_CrcOffSet] = NvM_ReadCRCSID[varCRCSIDIndex + NVM_TWO];
      NvM_LsbArray[NvM_CrcOffSet] = NvM_ReadCRCSID[varCRCSIDIndex + NVM_THREE];
    }
  #endif
} /* End of function body */
#endif

/*******************************************************************************
** Function Name        : NvM_ReadAllProcess                                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This is NVRAM Manager internal function.            **
**                        This function checks and loads the RAM contents     **
**                        and reports the Global error/status                 **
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
** Preconditions        : NvM should be initialized                           **
**                                                                            **
** Remarks              : Global Variable(s)     : NvM_ReadAllState,          **
**                        NvM_ReadAllBlocks, NvM_BlockIdx, NvM_NvmBlkDescTbl, **
**                        NvM_BlkDescTbls, NvM_SubState, NvM_ReadAllCnt,      **
**                        NvM_ConfigIdMatch, NvM_NotifiedGlobalStatus,        **
**                        NvM_ReadAllRequest, NvM_RetryCount,                 **
**                        NvM_RestoreBlockstate, NvM_JobResultLowLevel,       **
**                        NvM_SetModeStatus, NvM_State                        **
**                        Function(s) invoked    : NvM_UpdateGlobalVars(),    **
**                        MemIf_SetMode(), NvM_CalculateCrcOffset(),          **
**                        SchM_Exit_NvM_RAM_STATUS_PROTECTION(),              **
**                        SchM_Enter_NvM_RAM_STATUS_PROTECTION(),             **
**                        BswM_NvM_CurrentJobMode(), NVM_MULTI_BLOCK_CBK()    **
*******************************************************************************/
/* @Trace: ECUC_NvM_00117 */
#if(0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS)
NVM_STATIC FUNC(void, NVM_CODE) NvM_ReadAllProcess(void)
{
  if(NVM_TOTAL_NUM_OF_READALL_BLOCKS > NvM_ReadAllCnt)
  {
    /* @Trace: ECUC_NvM_00117 SWS_NvM_00244 SWS_NvM_00245 */
    NvM_BlockIdx = NvM_ReadAllBlocks[NvM_ReadAllCnt];
    NvM_NvmBlkDescTbl = &NvM_BlkDescTbls[NvM_BlockIdx];
    NvM_UpdateGlobalVars();
    if(NVM_REQ_PENDING == NVM_GET_JOB_RESULT(NvM_BlockIdx))
    {
      /* @Trace: ECUC_NvM_00028 ECUC_NvM_00497 ECUC_NvM_00539 */
#if(STD_ON == NVM_DYNAMIC_CONFIGURATION)
      /* extended runtime */
        /* polyspace-begin DEFECT:DEAD_CODE [Not a defect:Low] "Result of this condition depends on the configuration of each NV block" */
        /* polyspace-begin MISRA-C3:14.3 [Not a defect:Low] "Result of this condition depends on the configuration of each NV block" */
        /* polyspace-begin MISRA-C3:2.1 [Not a defect:Low] "Result of this condition depends on the configuration of each NV block" */
        /* polyspace-begin CWE:561 CWE:570 CWE:571 CWE:1071 [Not a defect:Low] "Result of this condition depends on the configuration of each NV block" */
      if(
        (NVM_ONE != NvM_BlockIdx) 
        && 
        (NVM_FALSE == NvM_ConfigIdMatch) 
        && 
        (NVM_RESISTANT_TO_CHANGED_SW != (NvM_NvmBlkDescTbl->usBlkParams & NVM_RESISTANT_TO_CHANGED_SW))
      )
      {
        /* @Trace: SWS_NvM_00249 SWS_NvM_00688 */
        NvM_RestoreBlockstate = NVM_RESTORE_START;
        NvM_ReadAllState = NVM_READALL_ROMBLK_PROCESS;
#if(STD_ON == UPDATE_RAM_STATUS_ENABLE)
        NvM_UpdateRamStateStatus(NVM_INVALID_UNCHANGED);
#endif
      }
      else
#endif
      { /* start block comment 1 */
        /* @Trace: SWS_NvM_00226 SWS_NvM_00248 SWS_NvM_00345 SWS_NvM_00674 */
        /*         SWS_NvM_00688 */
        /* normal runtime*/
        NvM_ReadAllState = NVM_READALL_BLKPROCESS;
        NvM_SubState = NVM_READ_START;
        NvM_RetryCount = NvM_NvmBlkDescTbl->ucMaxNumOfReadRetries;
#if(STD_ON == UPDATE_RAM_STATUS_ENABLE)
        NvM_UpdateRamStateStatus(NVM_INVALID_UNCHANGED);
#endif
        /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
        /*         ECUC_NvM_00556 */
#if((STD_ON == NVM_CRC_SUPPORT) && (STD_ON == NVM_BLOCK_USE_CRC_COMP_MECHANISM))
        if((NVM_BLOCK_USE_CRC_COMP_MASK == 
          (NvM_NvmBlkDescTbl->usBlkParams & NVM_BLOCK_USE_CRC_COMP_MASK)) 
          && (NVM_CALC_RAM_BLK_CRC == (NvM_NvmBlkDescTbl->usBlkParams & 
          NVM_CALC_RAM_BLK_CRC)))
        {
          NvM_CalculateCrcOffset(NvM_BlockIdx);
        }
#endif
      } /* end block comment 1 */
      /* polyspace-end DEFECT:DEAD_CODE [Not a defect:Low] "Result of this condition depends on the configuration of each NV block" */
      /* polyspace-end MISRA-C3:14.3 [Not a defect:Low] "Result of this condition depends on the configuration of each NV block" */
      /* polyspace-end MISRA-C3:2.1 [Not a defect:Low] "Result of this condition depends on the configuration of each NV block" */
      /* polyspace-end CWE:561 CWE:570 CWE:571 CWE:1071 [Not a defect:Low] "Result of this condition depends on the configuration of each NV block" */
    } /* @End of if(NVM_REQ_PENDING == NVM_GET_JOB_RESULT(NvM_BlockIdx)) */
  } /* end of if(NVM_TOTAL_NUM_OF_READALL_BLOCKS > NvM_ReadAllCnt) */
  else
  {
    /* @Trace: ECUC_NvM_00028 ECUC_NvM_00496 ECUC_NvM_00539 */
#if(STD_ON == NVM_DRV_MODE_SWITCH)
    /* @Trace: SWS_NvM_00427 */
    if(NVM_FALSE == NvM_SetModeStatus)
    {
      MemIf_SetMode(MEMIF_MODE_SLOW);
      NvM_JobResultLowLevel = NVM_REQ_PENDING;
      NvM_SetModeStatus = NVM_TRUE;
    }
    else
    {
      NvM_SetModeStatus = NVM_FALSE;
#endif
      /* @Trace: SWS_NvM_00179 SWS_NvM_00281 SWS_NvM_00701 SWS_NvM_00889 */
      /*         SWS_NvM_00950 */
      /* If processing of all blocks is complete, update the Global status */
      NvM_BlockIdx = NVM_ZERO;
      /* Update the Global Pointer */
      NvM_NvmBlkDescTbl = &NvM_BlkDescTbls[NVM_ZERO];
      NVM_SET_JOB_RESULT(NVM_RESERVED_BLOCK_ID, NvM_NotifiedGlobalStatus);
      /* Invoke multiblock callback, if configured */
      /* @Trace: ECUC_NvM_00028 ECUC_NvM_00539 ECUC_NvM_00550 SWS_NvM_91003 */
#if(STD_ON == NVM_BSWM_MULTI_BLOCK_JOB_STATUS_INFORMATION)
      (void)BswM_NvM_CurrentJobMode(NVM_READ_ALL, NvM_NotifiedGlobalStatus);
      /* @Trace: ECUC_NvM_00028 ECUC_NvM_00500 ECUC_NvM_00539 */
#elif(STD_ON == NVM_MULTIBLKCBK_ENABLE)
      (void)NVM_MULTI_BLOCK_CBK(NVM_READ_ALL, NvM_NotifiedGlobalStatus);
#endif
      /*
      * Invoke function(if configured) to put the memory devices back to
      * 'Slow' mode when cancelling the WriteAll request
      */

      /* Clear the main state and flags */
      NvM_ReadAllState = NVM_IDLE;
      NvM_State = NVM_IDLE;
      NvM_SubState = NVM_SUB_IDLE;
      /* Update the ReadAll request flag */
      NvM_ReadAllRequest = NVM_MULTIBLK_UNREQUESTED;
#if(STD_ON == NVM_DRV_MODE_SWITCH)
      }
#endif
  } /* end else part of if(NVM_TOTAL_NUM_OF_READALL_BLOCKS > NvM_ReadAllCnt) */
}
#endif

/*******************************************************************************
** Function Name        : NvM_IncreaseReadAllCnt                              **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This is NVRAM Manager internal function.            **
**                        This function increase NvM_ReadAllCnt.              **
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
** Remarks              : Global Variable(s)     : NvM_ReadAllCnt,            **
**                        NvM_ReadAllBlocks, NvM_RamStatus                    **
**                        Function(s) invoked    : None                       **
*******************************************************************************/
/* @Trace: SRS_Mem_00135 SRS_Mem_08533 */
#if(0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS)
NVM_STATIC FUNC(void, NVM_CODE) NvM_IncreaseReadAllCnt(void)
{
#if(STD_ON == NVM_READALL_CALLBACK)
  VAR(NvM_RequestResultType, AUTOMATIC) RequestStatus;
  VAR(NvM_BlockIdType, AUTOMATIC) BlockId;

  /* Find the next block Id for readall (blockStatus is pending) */
  do
  {
    RequestStatus = NVM_REQ_PENDING;
    NvM_ReadAllCnt++;

    if (NVM_TOTAL_NUM_OF_READALL_BLOCKS > NvM_ReadAllCnt)
    { 
      BlockId = NvM_ReadAllBlocks[NvM_ReadAllCnt];
      RequestStatus = NVM_GET_JOB_RESULT(BlockId);
    }
  } while (RequestStatus != NVM_REQ_PENDING);
#else
  NvM_ReadAllCnt++;
#endif
}
#endif
/*******************************************************************************
** Function Name        : NvM_ProcessReadAllBlocks                            **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This is NVRAM Manager internal function.            **
**                        This function checks and loads the RAM contents     **
**                        and reports the Global error/status                 **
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
** Preconditions        : NvM should be initialized                           **
**                                                                            **
** Remarks              : Global Variable(s)     : NvM_ReadAllState,          **
**                        NvM_ReadAllCnt, NvM_NotReadAll, NvM_ReadAllBlocks,  **
**                        NvM_NvmBlkDescTbl, NvM_JobResultLowLevel,           **
**                        NvM_BlkDescTbls, NvM_SubState, NvM_SetModeStatus    **
**                        Function(s) invoked    : MemIf_GetStatus(),         **
**                        BswM_NvM_CurrentBlockMode(), NvM_ReadAllProcess(),  **
**                        NvM_ProcessRestoreBlock(), NvM_ProcessReadBlock(),  **
**                        BswM_RequestMode()                                  **
*******************************************************************************/
/* @Trace: SRS_Mem_00011  SRS_Mem_08533 SRS_Mem_08549 SRS_NvM_CUS_00427 */
/*         ECUC_NvM_00117 SRS_NvM_CUS_00436 */
#if(0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS)
/* polyspace-begin CODE-METRIC:VG CODE-METRIC:LEVEL CODE-METRIC:calls [Justified:Low] "Conditional Pass : Changes have wide impact" */
NVM_STATIC FUNC(void, NVM_CODE) NvM_ProcessReadAllBlocks(void)
{
  VAR(uint16, AUTOMATIC) i;
  VAR(NvM_RequestResultType, AUTOMATIC) RequestStatus;
  #if (STD_ON == NVM_READALL_CALLBACK)
    VAR(Std_ReturnType, AUTOMATIC) ConditionChk;
  #endif

  /* @Trace: ECUC_NvM_00028 ECUC_NvM_00496 ECUC_NvM_00539 */
  #if(STD_ON == NVM_DRV_MODE_SWITCH)
  if((NVM_TRUE == NvM_SetModeStatus) && 
    (NVM_REQ_PENDING == NvM_JobResultLowLevel))
  {
    if(MEMIF_BUSY != MemIf_GetStatus(MEMIF_BROADCAST_ID))
    {
      /* @Trace: SWS_NvM_00426 SWS_NvM_00427 */
      /* Finish SetMode job */
      NvM_JobResultLowLevel = NVM_REQ_OK;
    }
  }

  if((NVM_TRUE != NvM_SetModeStatus) || 
    (NVM_REQ_PENDING != NvM_JobResultLowLevel))
  #endif
  {
    switch (NvM_ReadAllState)
    {
      case NVM_READALL_INIT:
        BswM_RequestMode((BswM_UserType)NVM_MODULE_ID,
                        (BswM_ModeType)NVM_LOWPOWER_PREVENT);
        /* @Trace: ECUC_NvM_00028 ECUC_NvM_00496 ECUC_NvM_00539 */
        #if(STD_ON == NVM_DRV_MODE_SWITCH)
        NvM_SetModeStatus = NVM_FALSE;
        #endif
        /* @Trace: ECUC_NvM_00117 */
        #if(NVM_BLOCKS_NOT_CONFIG_READALL > 0)
        for(i = 0; i < NVM_BLOCKS_NOT_CONFIG_READALL; i++)
        {
          /* @Trace: ECUC_NvM_00117 SWS_NvM_00287 SWS_NvM_00304 */
          NvM_NvmBlkDescTbl = &NvM_BlkDescTbls[NvM_NotReadAll[i]];
          NVM_SET_JOB_RESULT(NvM_NotReadAll[i], NVM_REQ_BLOCK_SKIPPED);
          if(NVM_BSWM_BLOCK_STATUS_INFORMATION == 
            (NvM_NvmBlkDescTbl->usBlkParams 
            & NVM_BSWM_BLOCK_STATUS_INFORMATION))
          {
            BswM_NvM_CurrentBlockMode(NvM_NotReadAll[i], NVM_REQ_BLOCK_SKIPPED);
          }
        }
        #endif
        /* @Trace: ECUC_NvM_00117 */
        for(i = 0; i < NVM_TOTAL_NUM_OF_READALL_BLOCKS; i++)
        {
          /* @Trace: ECUC_NvM_00117 SWS_NvM_00118 SWS_NvM_00304 SWS_NvM_00667 */
          /*         SWS_NvM_00892 */
          NvM_NvmBlkDescTbl = &NvM_BlkDescTbls[NvM_ReadAllBlocks[i]];
          RequestStatus = NVM_REQ_PENDING;
		  
          /* @Trace: SWS_NvM_CUS_00961 SWS_NvM_CUS_00962 SWS_NvM_CUS_00963 */
          #if (STD_ON == NVM_READALL_CALLBACK)
            if (NvM_NvmBlkDescTbl->pNvMReadAllCallback_BlockId != NULL_PTR)
            {
              ConditionChk = (*NvM_NvmBlkDescTbl->pNvMReadAllCallback_BlockId)(NvM_ReadAllBlocks[i]);

              if (ConditionChk == NVM_READALL_INCLUDED)
              {
                RequestStatus = NVM_REQ_PENDING;
              }
              else if (ConditionChk == NVM_READALL_SKIPPED)
              {
                RequestStatus = NVM_REQ_OK;
              }
              else 
              {
                /* Not Support; Just maintain a NVM_REQ_PENDING status */
                NVM_UNUSED(ConditionChk);
              }
            }
          #endif
          
          NVM_SET_JOB_RESULT(NvM_ReadAllBlocks[i], RequestStatus);
          if(NVM_BSWM_BLOCK_STATUS_INFORMATION == 
            (NvM_NvmBlkDescTbl->usBlkParams 
            & NVM_BSWM_BLOCK_STATUS_INFORMATION))
          {
            BswM_NvM_CurrentBlockMode(NvM_ReadAllBlocks[i], RequestStatus);
          }
        }
        /* @Trace: SWS_NvM_00356 */
        NvM_ReadAllState = NVM_READALL_PROCESS;
        NvM_ReadAllCnt = NVM_ZERO;

        #if((0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS) && \
            (STD_ON == NVM_READALL_CALLBACK))
          if (NVM_GET_JOB_RESULT(NvM_ReadAllBlocks[NVM_ZERO]) != NVM_REQ_PENDING)
          {
            NvM_IncreaseReadAllCnt();
          }
        #endif
      break;

      case NVM_READALL_PROCESS:
        /* @Trace: SWS_NvM_00356 */
        NvM_ReadAllProcess();
      break;

      case NVM_READALL_BLKPROCESS:
        /* @Trace: SWS_NvM_00247 */
        NvM_ProcessReadBlock();
        if(NVM_SUB_IDLE == NvM_SubState)
        {
            /* Increment the block index to process the next block */
            NvM_IncreaseReadAllCnt();
            NvM_ReadAllState = NVM_READALL_PROCESS;
        }
      break;
      /* @Trace: ECUC_NvM_00028 ECUC_NvM_00497 ECUC_NvM_00539 */
      #if(STD_ON == NVM_DYNAMIC_CONFIGURATION)
      case NVM_READALL_ROMBLK_PROCESS:
        /*
         * Load the default values if ROM block is configured for the blocks
         * when read of the block fails or when Configuration Id mismatches and
         * Resistant to changed software is configured FALSE
         */
        /* @Trace: SWS_NvM_00249 */
        NvM_ProcessRestoreBlock();
        if(NVM_IDLE == NvM_RestoreBlockstate)
        {
          if(NULL_PTR != NvM_NvmBlkDescTbl)
          {
            SET_READ_PRIOR();
          }
          
          NvM_IncreaseReadAllCnt();
          /*
           * Update the state to repeat the process until all blocks are 
           * processed
           */
          NvM_ReadAllState = NVM_READALL_PROCESS;
        }
      break;
      #endif /* end if(STD_ON == NVM_DYNAMIC_CONFIGURATION) */

      default:
        /* Do nothing */
        break;
    }  /* end switch (NvM_ReadAllState) */ 
  }

} /* End of function body */
/* polyspace-end CODE-METRIC:VG CODE-METRIC:LEVEL CODE-METRIC:calls [Justified:Low] "Conditional Pass : Changes have wide impact" */
#endif

/*******************************************************************************
** Function Name        : NvM_CheckConfigId                                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This is NVRAM Manager internal function.            **
**                        This function calculates the Configuration Id       **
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
** Preconditions        : NvM should be initialized                           **
**                                                                            **
** Remarks              : Global Variable(s)   : NvM_RamAddr,                 **
**                        NvM_JobResultLowLevel, NvM_ConfigIdMatch            **
**                        Function(s) invoked  : None                         **
*******************************************************************************/
/* @Trace: ECUC_NvM_00028 ECUC_NvM_00117 ECUC_NvM_00497 ECUC_NvM_00539 */
/*         SRS_Mem_08555 */
#if((STD_ON == NVM_DYNAMIC_CONFIGURATION) && \
  (0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS))
NVM_STATIC FUNC(void, NVM_CODE) NvM_CheckConfigId(void)
{
  P2VAR(uint16, AUTOMATIC, NVM_APPL_DATA) ptrRamBlkData;

  /* pointer types (this comment should be removed) */
  /* polyspace +1 CERT-C:EXP36-C [Justified:Low] "Follow AUTOSAR specification, NvM does not know user data type (AUTOSAR Standard : NVM455, EA087)" */
  ptrRamBlkData = (void*)NvM_RamAddr;
  if(NULL_PTR != ptrRamBlkData)
  {
    /* @Trace: ECUC_NvM_00028 ECUC_NvM_00492 ECUC_NvM_00539 */
    if(NVM_COMPILED_CONFIG_ID == *ptrRamBlkData)
    {
      /* @Trace: SWS_NvM_00030 SWS_NvM_00034 SWS_NvM_00052 SWS_NvM_00073 */
      /*         SWS_NvM_00246 */
      NvM_ConfigIdMatch = NVM_TRUE;
    }
    else
    {
      /* @Trace: SWS_NvM_00030 SWS_NvM_00034 SWS_NvM_00052 SWS_NvM_00073 */
      /*         SWS_NvM_00246 SWS_NvM_00673 */
      NvM_JobResultLowLevel = NVM_REQ_NOT_OK;
      NvM_ConfigIdMatch = NVM_FALSE;
      /* @Trace: ECUC_NvM_00028 ECUC_NvM_00492 ECUC_NvM_00539 */
      *ptrRamBlkData = NVM_COMPILED_CONFIG_ID;
    }
  }
}
#endif

/*******************************************************************************
** Function Name        : NvM_ProcessReadOkJob                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Request to copy the data of the NV block to its     **
**                        corresponding RAM block.                            **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : status, memStatus                                   **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : NvM should be initialized.                          **
**                                                                            **
** Remarks              : Global Variable(s)     : NvM_SubState, NvM_State,   **
**                        NvM_BlkMngmntType, NvM_NvmBlkDescTbl, NvM_RamAddr,  **
**                        NvM_JobResultLowLevel, NvM_BlockLength,             **
**                        NvM_BlockIdx, NvM_RamStatus, NvM_ReStatus,          **
**                        NvM_DataBuffer, NvM_BackUp                          **
**                        Function(s) invoked    : NvM_CheckConfigId(),       **
**                        NvM_EndProcessBlock(),                              **
**                        SchM_Enter_NvM_RAM_STATUS_PROTECTION(),             **
**                        SchM_Exit_NvM_RAM_STATUS_PROTECTION(),              **
*******************************************************************************/
/* polyspace-begin CODE-METRICS:VG CODE-METRICS:PATH [Justified:Low] "High risk of code changes: Changes have wide impact" */
NVM_STATIC FUNC(void, NVM_CODE) NvM_ProcessReadOkJob(void)
{
  VAR(uint16, AUTOMATIC) varCnt;
  VAR(uint16, AUTOMATIC) lengthIndex;
  VAR(uint16, AUTOMATIC) blkParams;
  P2VAR(uint16, AUTOMATIC, NVM_VAR_NOINIT) ptrRamStatus;

  blkParams = NvM_NvmBlkDescTbl->usBlkParams;
  ptrRamStatus = &NvM_RamStatus[NvM_BlockIdx];

    /* @Trace: ECUC_NvM_00532 SWS_NvM_00765 */
  #if(STD_ON == NVM_STATIC_ID_CHECK)
    if(NVM_STATIC_BLOCK_ID_CHECK == (blkParams & NVM_STATIC_BLOCK_ID_CHECK))
    {
      lengthIndex = NVM_TWO;
    }
    else
  #endif
    {
      lengthIndex = NVM_ZERO;
    }

    if((NULL_PTR != NvM_RamAddr) && (NULL_PTR != NvM_DataBuffer))
    {
      for(varCnt = NVM_ZERO; varCnt < NvM_BlockLength; varCnt++)
      {
        /* @Trace: SWS_NvM_00010 SWS_NvM_00038 SWS_NvM_00141 SWS_NvM_00356 */
        /*         SWS_NvM_00765 */
        NvM_RamAddr[varCnt] = NvM_DataBuffer[lengthIndex];
        lengthIndex++;
      }
    }

    if((NVM_BLOCK_REDUNDANT == NvM_BlkMngmntType) &&
      (NVM_RE_CHK_NONE == NvM_ReStatus))
    {
      /* @Trace: SWS_NvM_00761 */
      SchM_Enter_NvM_RAM_STATUS_PROTECTION();
      *(ptrRamStatus) |= NVM_FIR_REDUNDANT_MASK;
      *(ptrRamStatus) &= NVM_CHECK_DONE_REDUNDANT_MASK;
      SchM_Exit_NvM_RAM_STATUS_PROTECTION();
    }
    /* @Trace: SWS_NvM_00200 SWS_NvM_00251 SWS_NvM_00773 */
    /*If CRC matches, update RAM status and end the read process*/
    #if(STD_ON == UPDATE_RAM_STATUS_ENABLE)
      NvM_UpdateRamStateStatus(NVM_VALID_UNCHANGED);
    #endif
    if(NVM_WRITE_BLOCK_ONCE == (blkParams & NVM_WRITE_BLOCK_ONCE))
    {
      /* @Trace: SWS_NvM_00314 SWS_NvM_00316 SWS_NvM_00724 SWS_NvM_00784 */
      SchM_Enter_NvM_RAM_STATUS_PROTECTION();
      /* Set write protect bit */
      NvM_RamStatus[NvM_BlockIdx] |= NVM_WRITE_PROTECT_MASK;
      SchM_Exit_NvM_RAM_STATUS_PROTECTION();
    }
    /* @Trace: SWS_NvM_00954 SWS_NvM_00955 SWS_NvM_00956 SWS_NvM_00957 */
    /*         SWS_NvM_00958 */
    SET_READ_PRIOR();
  /* @Trace: ECUC_NvM_00028 ECUC_NvM_00117 ECUC_NvM_00497 ECUC_NvM_00539 */
  #if((STD_ON == NVM_DYNAMIC_CONFIGURATION) && \
    (0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS))
    if((NVM_ONE == NvM_BlockIdx) && (NVM_READALL_SID == NvM_State))
    {
      /* @Trace: SWS_NvM_00073 */
      NvM_CheckConfigId();
    }
    if(NVM_REQ_NOT_OK == NvM_JobResultLowLevel) 
    {
      /* @Trace: SWS_NvM_00307 SWS_NvM_00573 SWS_NvM_00574 */
      NvM_EndProcessBlock(NvM_JobResultLowLevel);
      NvM_JobResultLowLevel = NVM_REQ_OK; /* To avoid case fail below */
    }
    else
  #endif
    {
      /* Write attemp to redundant block */
      /* Explicit */
      if(NVM_RE_CHKED_COPY == NvM_ReStatus)
      {
        /* @Trace: SWS_NvM_00531 SWS_NvM_00573 SWS_NvM_00574 */
        NvM_State = NVM_WRITEBLOCK_SID;
        NvM_SubState = NVM_PROCESS_WRITE_ACCEPT;
        NvM_BackUp = NVM_TRUE;
      }
      else
      /* @Trace: ECUC_NvM_00519 ECUC_NvM_00520 ECUC_NvM_00521 */
      #if(STD_ON == NVM_BLOCK_USE_SYNC_MECHANISM)
        if((&NvM_MirrorBuffer[0] == NvM_RamAddr) && (
          NVM_BLOCK_USE_SYNC_MECHANISM_ENABLE 
          == (blkParams & NVM_BLOCK_USE_SYNC_MECHANISM_ENABLE)))
        {
          /* @Trace: SWS_NvM_00198 SWS_NvM_00573 SWS_NvM_00574 SWS_NvM_00767 */
          NvM_SubState = NVM_READ_REPEAT;
          #if(STD_ON == UPDATE_RAM_STATUS_ENABLE)
            NvM_UpdateRamStateStatus(NVM_INVALID_UNCHANGED);
          #endif
        }
        else
      #endif
        {
          /* @Trace: SWS_NvM_00206 SWS_NvM_00279 SWS_NvM_00290 SWS_NvM_00291 */
          /*         SWS_NvM_00364 SWS_NvM_00573 SWS_NvM_00574 SWS_NvM_00655 */
          /*         SWS_NvM_00670 SWS_NvM_00775 SWS_NvM_00782 SWS_NvM_00783 */
          NvM_EndProcessBlock(NVM_REQ_OK);
        }
    } /* end else part of if(NVM_REQ_NOT_OK == NvM_JobResultLowLevel) */
}
/* polyspace-end CODE-METRICS:VG CODE-METRICS:PATH [Justified:Low] "High risk of code changes: Changes have wide impact" */

/*******************************************************************************
** Function Name        : NvM_ProcessReadNotOkJob                             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Request to copy the data of the NV block to its     **
**                        corresponding RAM block.                            **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : status, memStatusin                                 **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : NvM should be initialized.                          **
**                                                                            **
** Remarks              : Global Variable(s)     : NvM_SubState, NvM_RamAddr, **
**                        NvM_BlkMngmntType, NvM_NvmBlkDescTbl,               **
**                        NvM_JobResultLowLevel, NvM_State, NvM_BlockIdx,     **
**                        NvM_RamStatus, NvM_RetryCount, NvM_ReStatus,        **
**                        NvM_JobResultFirstBlock, NvM_ConfigIdMatch,         **
**                        NvM_RestoreBlockstate, NvM_DemEvent                 **
**                        Function(s) invoked    : NvM_EndProcessBlock(),     **
**                        SchM_Enter_NvM_RAM_STATUS_PROTECTION(),             **
**                        SchM_Exit_NvM_RAM_STATUS_PROTECTION(),              **
*******************************************************************************/
/* polyspace-begin CODE-METRICS:VG CODE-METRICS:PATH [Justified:Low] "High risk of code changes: Changes have wide impact" */
NVM_STATIC FUNC(void, NVM_CODE) NvM_ProcessReadNotOkJob(
  VAR(Std_ReturnType, AUTOMATIC) status,
  VAR(MemIf_JobResultType, AUTOMATIC) memStatusin)
{
  VAR(uint8, AUTOMATIC) readRetry;
  P2VAR(uint16, AUTOMATIC, NVM_VAR_NOINIT) ptrRamStatus;
  VAR(MemIf_JobResultType, AUTOMATIC) memStatus;
  /* @Trace: ECUC_NvM_00028 ECUC_NvM_00117 ECUC_NvM_00497 ECUC_NvM_00539 */
  #if((STD_ON == NVM_DYNAMIC_CONFIGURATION) && \
    (0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS))
    P2VAR(uint16, AUTOMATIC, NVM_VAR_NOINIT) ptrTempBuffer;
  #endif

  readRetry = NvM_NvmBlkDescTbl->ucMaxNumOfReadRetries;
  ptrRamStatus = &NvM_RamStatus[NvM_BlockIdx];
  memStatus = memStatusin;

  if(NVM_ZERO != NvM_RetryCount)
  {
    /* @Trace: SWS_NvM_00526 SWS_NvM_00580 SWS_NvM_00581 SWS_NvM_00582 */
    /*         SWS_NvM_00583 */
    NvM_RetryCount--;
    NvM_SubState = NVM_READ_START;
  }
  else
  {
    /* Type is Redundant block and the reading of the first read is finished */
    if ((NVM_BLOCK_REDUNDANT == NvM_BlkMngmntType) && (NVM_RE_CHK_NONE == NvM_ReStatus))
    { 
      /* @Trace: SWS_NvM_00199 SWS_NvM_00288 SWS_NvM_00390 SWS_NvM_00768 */
      NvM_SubState = NVM_READ_START;
      /* Read redundant block accepted for processing */
      if(MEMIF_BLOCK_INVALID == memStatus)
      {
        NvM_ReStatus = NVM_RE_CHKED_COPY;
      }
      else
      {
        NvM_ReStatus = NVM_RE_CHKED_ORIGIN;
      }

      /* Hold previous job result */
      NvM_JobResultFirstBlock = NvM_JobResultLowLevel;
      /* Reloading Read retires counter */
      NvM_RetryCount = readRetry;
      SchM_Enter_NvM_RAM_STATUS_PROTECTION();
      /* @Trace: SWS_NvM_00761 */
      *(ptrRamStatus) &= NVM_SEC_REDUNDANT_MASK;
      *(ptrRamStatus) &= NVM_CHECK_DONE_REDUNDANT_MASK;
      *(ptrRamStatus) |= NVM_CHECK_LOSS_OF_REDUNDANCY;
      SchM_Exit_NvM_RAM_STATUS_PROTECTION();
    } /* end block comment 5 */
    else
    { /* start block comment 6 */
      /* production  error NVM_E_LOSS_OF_REDUNDANCY */
      /* @Trace: ECUC_NvM_00541 ECUC_NvM_00542 ECUC_NvM_00543 ECUC_NvM_00544 */
      /*         ECUC_NvM_00545 ECUC_NvM_00546 ECUC_NvM_00548 ECUC_NvM_00553 */
#if defined(NVM_E_LOSS_OF_REDUNDANCY)
      if ((NVM_BLOCK_REDUNDANT == NvM_BlkMngmntType) && (MEMIF_BLOCK_INVALID != memStatus))
      {
        /* @Trace: SWS_NvM_00546 SWS_NvM_00595 SWS_NvM_00868 SWS_NvM_00871 */
        /*         SWS_NvM_00876 */
        NvM_DemEvent.lossOfRedundancy = NVM_TRUE;
      }
#endif      
#if defined(NVM_E_REQ_FAILED)
      /* Request is rejected */
      if(E_NOT_OK == status)
      {
        /* @Trace: SWS_NvM_00592 SWS_NvM_00865 SWS_NvM_00871 SWS_NvM_00873 */
        NvM_DemEvent.reqFailedEvent = NVM_TRUE;          
      }
#endif

      /* Only 2 nv block is invalid, NVRAM block is invalid */
      if (
        (NVM_BLOCK_REDUNDANT == NvM_BlkMngmntType) 
        && 
        (MEMIF_BLOCK_INVALID == memStatus) 
        &&
        (NVM_REQ_NV_INVALIDATED != NvM_JobResultFirstBlock)
      )
      {
        /* @Trace: SWS_NvM_00315 SWS_NvM_00317 SWS_NvM_00785 */
        NvM_JobResultLowLevel = NvM_JobResultFirstBlock;
        memStatus = MEMIF_JOB_FAILED;
      }

      /* TD
        [SWS_NvM_00673] NvM_ReadAll: In case the NvM module can not read the
        configuration ID because the corresponding NV blocks are empty or invalidated,
        NVM module shall update the configuration ID from the RAM block assigned to the
        reserved NVRAM block with ID 1 according to the new (compiled) configuration ID.
        The NvM module shall behave the same way as if the configuration ID matched. 
      */
      /* @Trace: ECUC_NvM_00028 ECUC_NvM_00117 ECUC_NvM_00497 ECUC_NvM_00539 */
#if ((STD_ON == NVM_DYNAMIC_CONFIGURATION) && (0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS))
      if((NVM_ONE == NvM_BlockIdx) && (NVM_READALL_SID == NvM_State))
      {
        /* @Trace: SWS_NvM_00673 */
        /* polyspace +1 CERT-C:EXP36-C [Justified:Low] "Follow AUTOSAR specification, NvM does not know user data type (AUTOSAR Standard : NVM455, EA087)" */
        ptrTempBuffer = (void *)NvM_RamAddr;
        if(NULL_PTR != ptrTempBuffer)
        {
          /* @Trace: ECUC_NvM_00028 ECUC_NvM_00492 ECUC_NvM_00539 */
          *ptrTempBuffer = NVM_COMPILED_CONFIG_ID;
        }
        /* Config ID is match in case 2 nv block is invalid */
        if(MEMIF_BLOCK_INVALID == memStatus)
        {
          /* @Trace: SWS_NvM_00673 */
          NvM_ConfigIdMatch = NVM_TRUE;
        }
        else
        {
          /* @Trace: SWS_NvM_00673 */
          NvM_ConfigIdMatch = NVM_FALSE;
        }
      }
#endif
      /* Two block of redundant can't be read => report loss of redundancy and mark block as loss of redundancy */
      /* in case readall and block 1 not report */

      if (
        ((MEMIF_BLOCK_INCONSISTENT == memStatus) || (MEMIF_BLOCK_INVALID == memStatus) || (MEMIF_JOB_FAILED == memStatus))
        &&
        (NVM_BLOCK_DATASET != NvM_BlkMngmntType)
        /* @Trace: ECUC_NvM_00028 ECUC_NvM_00117 ECUC_NvM_00497 ECUC_NvM_00539 */
#if((STD_ON == NVM_DYNAMIC_CONFIGURATION) && (0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS))
        && 
        ((NVM_READALL_SID != NvM_State) || (NVM_ONE != NvM_BlockIdx))
#endif
      )
      {
        /* @Trace: SWS_NvM_00171 SWS_NvM_00293 SWS_NvM_00388 SWS_NvM_00389 */
        /*         SWS_NvM_00575 SWS_NvM_00679 SWS_NvM_00680 SWS_NvM_00789 */
        /*         SWS_NvM_00951 */
        NvM_RestoreBlockstate = NVM_RESTORE_START;
        NvM_SubState = NVM_READ_ROM;
      }
      else
      {
        /* @Trace: SWS_NvM_00341 SWS_NvM_00572 SWS_NvM_00652 */
        SET_READ_PRIOR();
        NvM_EndProcessBlock(NvM_JobResultLowLevel);
      }
    } /* end block comment 6 */
  } /* end else part of if(NVM_ZERO != NvM_RetryCount) */
  NVM_UNUSED(status);
}
/* polyspace-end CODE-METRICS:VG CODE-METRICS:PATH [Justified:Low] "High risk of code changes: Changes have wide impact" */

/*******************************************************************************
** Function Name        : NvM_ProcessReadNvBlock                              **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Request to copy the data of the NV block to its     **
**                        corresponding RAM block.                            **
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
** Preconditions        : NvM should be initialized.                          **
**                                                                            **
** Remarks              : Global Variable(s)     : NvM_SubState, NvM_State,   **
**                        NvM_NvmBlkDescTbl, NvM_BlockIdx, NvM_DemEvent       **
**                        NvM_JobResultLowLevel, NvM_ReStatus, NvM_CrcStepCnt,**
**                        NvM_BlockLength, NvM_WriteVerify                    **
**                        Function(s) invoked    : NvM_ProcessWriteBlock(),   **
**                        NvM_CompareCRCSID(), NvM_StoreCrcOffset(),          **
**                        MemIf_GetJobResult(), NvM_CalculateCRCStaticID(),   **
**                        NvM_ProcessReadOkJob(), NvM_ProcessReadNotOkJob()   **
*******************************************************************************/
/* @Trace: SRS_Mem_00011 */
/* polyspace-begin CODE-METRICS:VG CODE-METRIC:LEVEL CODE-METRIC:CALLS CODE-METRICS:PATH [Justified:Low] "High risk of code changes: Changes have wide impact" */
NVM_STATIC FUNC(void, NVM_CODE) NvM_ProcessReadNvBlock(void)
{
  VAR(MemIf_JobResultType, AUTOMATIC) memStatus;
  VAR(Std_ReturnType, AUTOMATIC) returnValue;
  VAR(Std_ReturnType, AUTOMATIC) status;
  VAR(uint8, AUTOMATIC) deviceID;
  /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
  /*         ECUC_NvM_00532 */
#if((STD_ON == NVM_STATIC_ID_CHECK) || (STD_ON == NVM_CRC_SUPPORT))
  VAR(uint16, AUTOMATIC) blkParams;
#endif

  memStatus = MEMIF_JOB_FAILED;
  returnValue = E_OK;
  status = E_OK;
  /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
  /*         ECUC_NvM_00532 */
#if((STD_ON == NVM_STATIC_ID_CHECK) || (STD_ON == NVM_CRC_SUPPORT))
  /* @Trace: SWS_NvM_00143 */
  blkParams = NvM_NvmBlkDescTbl->usBlkParams;
#endif
  deviceID = NvM_NvmBlkDescTbl->ucNvramDeviceId;
  /* Wait for the MEMIF layer to process the request */
  if(NVM_REQ_PENDING != NvM_JobResultLowLevel)
  {
    /* @Trace: ECUC_NvM_00534 */
    /* If the Read of NV block is successful */
#if(STD_ON == NVM_WRITE_VERIFICATION)
    if(NVM_ZERO != NvM_WriteVerify)
    {
      /* @Trace: SWS_NvM_00527 SWS_NvM_00530 */
      NvM_State = NVM_WRITEBLOCK_SID;
      NvM_SubState = NVM_PROCESS_WRITE_VERIFY;
      NvM_ProcessWriteBlock();
    }
    else
#endif
    {
      /* @Trace: ECUC_NvM_00479 ECUC_NvM_00518 ECUC_NvM_00519 ECUC_NvM_00521 */
      if ((NVM_REQ_OK == NvM_JobResultLowLevel) &&(NVM_MIRROR_BUFFER >= NvM_BlockLength))
      { /* start block comment 3 */
        /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
        /*         ECUC_NvM_00532 */
#if((STD_ON == NVM_STATIC_ID_CHECK) || (STD_ON == NVM_CRC_SUPPORT))
        if (
          (NVM_CALC_RAM_BLK_CRC == (blkParams & NVM_CALC_RAM_BLK_CRC)) || 
          (NVM_STATIC_BLOCK_ID_CHECK == (blkParams & NVM_STATIC_BLOCK_ID_CHECK))
        )
        { /* start block comment 4 */
          /* @Trace: SWS_NvM_00201 SWS_NvM_00292 SWS_NvM_00362 SWS_NvM_00786 */
          /* calculate CRC and SID for Read data */
          NvM_CalculateCRCStaticID();
          /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
#if(STD_ON == NVM_CRC_SUPPORT)
          if(NVM_ZERO == NvM_CrcStepCnt)
#endif
          {
            /* if CRC or StaticId check is failed, NvM_JobResultLowLevel will be changed to NOT OK 
             * in the function NvM_CompareCRCSID */
            /* @Trace: SWS_NvM_00169 SWS_NvM_00171 SWS_NvM_00202 SWS_NvM_00387 */
            /*         SWS_NvM_00787 */
            returnValue = NvM_CompareCRCSID();
            /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
            /*         ECUC_NvM_00556 */
#if((STD_ON == NVM_CRC_SUPPORT) && (STD_ON == NVM_BLOCK_USE_CRC_COMP_MECHANISM)) 
            if (
              (NVM_BLOCK_USE_CRC_COMP_MASK == (blkParams & NVM_BLOCK_USE_CRC_COMP_MASK)) && 
              (NVM_CALC_RAM_BLK_CRC == (blkParams & NVM_CALC_RAM_BLK_CRC))
            )
            {
              NvM_StoreCrcOffset();
            }
#endif
          }
/* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
#if(STD_ON == NVM_CRC_SUPPORT)
          else
          {
            /* Since crc is calculated by the unit size, 
             * if the NvM_CrcStepCnt value is not 0, 
             * the CRC calculation should continue. 
             * E_NOT_OK does not mean failure. 
             * It means that there is still data left to calculate CRC. */
            /* @Trace: SWS_NvM_00180 SWS_NvM_00787 */
            returnValue = E_NOT_OK;
          }
#endif
        } /* end block comment 4 */
        if(E_OK == returnValue)
#endif
        {
          /* @Trace: SWS_NvM_00364 */
          NvM_ProcessReadOkJob();
        } /* @End of if(E_OK == returnValue) */
      } /* end block comment 3 */

      if(NVM_REQ_OK != NvM_JobResultLowLevel)
      {
        if(NVM_REQ_NV_INVALIDATED == NvM_JobResultLowLevel)
        {
          /* @Trace: SWS_NvM_00865 */
          NvM_JobResultLowLevel = NVM_REQ_NOT_OK;
          status = E_NOT_OK;
        }

        if((E_OK == status) && (E_OK == returnValue))
        {
          /* @Trace: SWS_NvM_00465 */
          memStatus = MemIf_GetJobResult(deviceID);
          if(MEMIF_BLOCK_INVALID == memStatus)
          {
            /* @Trace: SWS_NvM_00174 SWS_NvM_00306 SWS_NvM_00341 SWS_NvM_00342 */
            /*         SWS_NvM_00355 SWS_NvM_00652 SWS_NvM_00672 SWS_NvM_00676 */
            /*         SWS_NvM_00770 SWS_NvM_00776 SWS_NvM_00777 */
            NvM_JobResultLowLevel = NVM_REQ_NV_INVALIDATED;
          }
/* @Trace: ECUC_NvM_00117 */
#if(0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS)
          else if ((NVM_READALL_SID == NvM_State) && (NVM_ONE == NvM_BlockIdx))
          {
            /* @Trace: SWS_NvM_00305 SWS_NvM_00575 SWS_NvM_00592 SWS_NvM_00671 */
            /*         SWS_NvM_00835 SWS_NvM_00865 SWS_NvM_00871 SWS_NvM_00873 */
            NvM_JobResultLowLevel = NVM_REQ_INTEGRITY_FAILED;

              /* @Trace: ECUC_NvM_00541 ECUC_NvM_00542 ECUC_NvM_00543 ECUC_NvM_00544 */
              /*         ECUC_NvM_00545 ECUC_NvM_00546 ECUC_NvM_00548 ECUC_NvM_00553 */
#if(STD_ON == NVM_DEMERROR_REPORT)
            NvM_DemEvent.reqFailedEvent = NVM_TRUE;
            NvM_DemEvent.hardwareEvent = NVM_TRUE;               
#endif        
          }
#endif
          else if(MEMIF_BLOCK_INCONSISTENT == memStatus)
          {
            /* @Trace: SWS_NvM_00174 SWS_NvM_00358 SWS_NvM_00360 SWS_NvM_00575 */
            /*         SWS_NvM_00591 SWS_NvM_00651 SWS_NvM_00653 SWS_NvM_00657 */
            /*         SWS_NvM_00677 SWS_NvM_00771 SWS_NvM_00778 SWS_NvM_00779 */
            /*         SWS_NvM_00835 SWS_NvM_00864 SWS_NvM_00871 SWS_NvM_00872 */
            NvM_JobResultLowLevel = NVM_REQ_INTEGRITY_FAILED;
            /* @Trace: ECUC_NvM_00541 ECUC_NvM_00542 ECUC_NvM_00543 ECUC_NvM_00544 */
            /*         ECUC_NvM_00545 ECUC_NvM_00546 ECUC_NvM_00548 ECUC_NvM_00553 */
#if(STD_ON == NVM_DEMERROR_REPORT)              
            NvM_DemEvent.integrityFailedEvent = NVM_TRUE;
            NvM_DemEvent.hardwareEvent = NVM_TRUE;              
#endif
          } /* end of else if(MEMIF_BLOCK_INCONSISTENT == memStatus) */
          else if(MEMIF_JOB_FAILED == memStatus)
          {
            /* @Trace: SWS_NvM_00302 SWS_NvM_00359 SWS_NvM_00361 SWS_NvM_00591 */
            /*         SWS_NvM_00654 SWS_NvM_00657 SWS_NvM_00678 SWS_NvM_00780 */
            /*         SWS_NvM_00781 SWS_NvM_00835 SWS_NvM_00864 SWS_NvM_00871 */
            /*         SWS_NvM_00872 */
            NvM_JobResultLowLevel = NVM_REQ_NOT_OK;
            /* @Trace: ECUC_NvM_00541 ECUC_NvM_00542 ECUC_NvM_00543 ECUC_NvM_00544 */
            /*         ECUC_NvM_00545 ECUC_NvM_00546 ECUC_NvM_00548 ECUC_NvM_00553 */
#if (STD_ON == NVM_DEMERROR_REPORT)              
            NvM_DemEvent.reqFailedEvent = NVM_TRUE;
            NvM_DemEvent.hardwareEvent = NVM_TRUE;                              
#endif
          } /* end of else if(MEMIF_JOB_FAILED == memStatus) */
          else
          {
            NVM_UNUSED(memStatus);
          }
        } /* end of if((E_OK == status) && (E_OK == returnValue)) */
        /* @Trace: SWS_NvM_00010 */
        NvM_ProcessReadNotOkJob(status, memStatus);
      } /* end of if(NVM_REQ_OK != NvM_JobResultLowLevel) */
    } /* end else part of if(NVM_ZERO != NvM_WriteVerify) */
  } /* end of if(NVM_REQ_PENDING != NvM_JobResultLowLevel) */
}
/* polyspace-end CODE-METRICS:VG CODE-METRIC:LEVEL CODE-METRIC:CALLS CODE-METRICS:PATH [Justified:Low] "High risk of code changes: Changes have wide impact" */

/*******************************************************************************
** Function Name        : NvM_ProcessReadStart                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Request to copy the data of the NV block to its     **
**                        corresponding RAM block.                            **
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
** Preconditions        : NvM should be initialized.                          **
**                                                                            **
** Remarks              : Global Variable(s)     : NvM_JobResultLowLevel,     **
**                        NvM_BlkMngmntType, NvM_NvmBlkDescTbl, NvM_BlockIdx, **
**                        NvM_SubState, NvM_WriteVerify, NvM_MirrorBuffer,    **
**                        NvM_BlockLength, NvM_RamIndex, NvM_DataBuffer,      **
**                        NvM_RestoreBlockstate                               **
**                        Function(s) invoked    : NvM_CalcBlkNumber(),       **
**                        MemIf_Read()                                        **
*******************************************************************************/
/* @Trace: SRS_Mem_00011 SRS_Mem_08000 */
NVM_STATIC FUNC(void, NVM_CODE) NvM_ProcessReadStart(void)
{
  VAR(Std_ReturnType, AUTOMATIC) status;
  /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
  #if(STD_ON == NVM_CRC_SUPPORT)
    VAR(uint8, AUTOMATIC) varCrcLength;
  #endif
    VAR(uint8, AUTOMATIC) deviceID;
    VAR(uint16, AUTOMATIC) blkNumber;
  /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
  /*         ECUC_NvM_00532 */
  #if((STD_ON == NVM_CRC_SUPPORT) || (STD_ON == NVM_STATIC_ID_CHECK))
    VAR(uint16, AUTOMATIC) blkParams;
  #endif
    VAR(uint16, AUTOMATIC) totalLength;
  /* @Trace: ECUC_NvM_00534 */
  #if(STD_ON == NVM_WRITE_VERIFICATION)
    VAR(uint16, AUTOMATIC) verifyDataSize;
    VAR(uint16, AUTOMATIC) varOffset;
  #endif
  /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
  /*         ECUC_NvM_00532 SWS_NvM_00143 */
  #if((STD_ON == NVM_CRC_SUPPORT) || (STD_ON == NVM_STATIC_ID_CHECK))
    blkParams = NvM_NvmBlkDescTbl->usBlkParams;
  #endif
  deviceID = NvM_NvmBlkDescTbl->ucNvramDeviceId;
  /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
  #if(STD_ON == NVM_CRC_SUPPORT)
    varCrcLength = NvM_NvmBlkDescTbl->ucCrcLength;
  #endif
  /* @Trace: ECUC_NvM_00028 ECUC_NvM_00062 ECUC_NvM_00494 ECUC_NvM_00539 */
  #if(STD_ON == NVM_DATASET_PRESENT)
    /* If atleast one Dataset block is configured */
    /*
    * RamBlock Index : RamIndex < ucNumOfNvBlks
    * RomBlock Index : RamIndex >= ucNumOfNvBlks
    */
    if((NVM_BLOCK_DATASET == NvM_BlkMngmntType) &&
      ((NvM_NvmBlkDescTbl->ucNumOfNvBlks) <= NvM_RamIndex[NvM_BlockIdx]))
    {
      /* @Trace: SWS_NvM_00354 SWS_NvM_00772 */
      /* Index of Dataset ROM block is pointing to ROM block area */
      NvM_RestoreBlockstate = NVM_RESTORE_START;
      NvM_SubState = NVM_READ_ROM;
    }
    else
  #endif
    { /* start block comment 2 */
      /* @Trace: SWS_NvM_00769 */
      blkNumber = NvM_CalcBlkNumber();
      /* Calculate Length */
      totalLength = NVM_ZERO;
      /* @Trace: ECUC_NvM_00532 */
      #if(STD_ON == NVM_STATIC_ID_CHECK)
        if(NVM_STATIC_BLOCK_ID_CHECK == (blkParams & NVM_STATIC_BLOCK_ID_CHECK))
        {
          totalLength = NVM_TWO;
        }
      #endif
      /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
      #if(STD_ON == NVM_CRC_SUPPORT)
        if(NVM_CALC_RAM_BLK_CRC == (blkParams & NVM_CALC_RAM_BLK_CRC))
        {
          totalLength += varCrcLength;
        }
      #endif
        NvM_JobResultLowLevel = NVM_REQ_PENDING;
      /* Read NV block */
      /* @Trace: ECUC_NvM_00534 */
      #if(STD_ON == NVM_WRITE_VERIFICATION)
        if(NVM_ZERO != NvM_WriteVerify)
        {
          /* @Trace: SWS_NvM_00465 SWS_NvM_00527 */
          /* verify data size is always lower or equal NvBlock size in validate rule */
          verifyDataSize = NvM_NvmBlkDescTbl->usWriteVerificationDataSize;
          varOffset = (NvM_WriteVerify - NVM_ONE) * verifyDataSize;
          if(((NvM_BlockLength + totalLength) - varOffset) < verifyDataSize)
          {
            verifyDataSize = (NvM_BlockLength + totalLength) - varOffset;
          }
          status = MemIf_Read(deviceID, blkNumber,
            varOffset, &NvM_MirrorBuffer[0], verifyDataSize);
        } /* end of if(NVM_ZERO != NvM_WriteVerify) */
        else
      #endif
        {
          /* @Trace: SWS_NvM_00171 SWS_NvM_00180 SWS_NvM_00387 SWS_NvM_00465 */
          /*         SWS_NvM_00769 */
          status = MemIf_Read(deviceID, blkNumber, NVM_ZERO, NvM_DataBuffer, 
            NvM_BlockLength + totalLength);
        }

        /* If MEMIF layer accepts the request */
        if (E_OK != status)
        {
          /* @Trace: SWS_NvM_00865 */
          /* Read data is being processed */
          NvM_JobResultLowLevel = NVM_REQ_NV_INVALIDATED;
        }
        else
        {
          /* No Action */
          NVM_UNUSED(status);
        }
        NvM_SubState = NVM_READ_NVBLOCK;
    } /* end block comment 2 */
}

/*******************************************************************************
** Function Name        : NvM_ProcessReadBlock                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Request to copy the data of the NV block to its     **
**                        corresponding RAM block.                            **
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
** Preconditions        : NvM should be initialized.                          **
**                                                                            **
** Remarks              : Global Variable(s)     : NvM_MirrorCount,           **
**                        NvM_BlkMngmntType, NvM_NvmBlkDescTbl, NvM_BlockIdx, **
**                        NvM_SubState, NvM_JobResultLowLevel, NvM_RamIndex,  **
**                        NvM_MirrorBuffer, NvM_RestoreBlockstate             **
**                        NvM_DemEvent                                        **
**                        Function(s) invoked    : NvM_ProcessRestoreBlock(), **
**                        NvM_ProcessReadStart(), NvM_ProcessReadNvBlock(),   **
**                        NvM_EndProcessBlock()                               **
*******************************************************************************/
/* @Trace: SRS_BSW_00339 SRS_LIBS_08533 SRS_Mem_00016 SRS_Mem_00027 */
/*         SRS_Mem_00129 SRS_Mem_08529 SRS_Mem_08547 SRS_Mem_08554 */
/* polyspace-begin CODE-METRIC:VG CODE-METRIC:LEVEL CODE-METRIC:CALLS [Justified:Low] "Conditional Pass : Changes have wide impact" */
FUNC(void, NVM_CODE) NvM_ProcessReadBlock(void)
{
  /* @Trace: ECUC_NvM_00519 ECUC_NvM_00520 ECUC_NvM_00521 */
  #if(STD_ON == NVM_BLOCK_USE_SYNC_MECHANISM)
    VAR(Std_ReturnType, AUTOMATIC) returnValue;
  #endif
  
  if((NULL_PTR != NvM_NvmBlkDescTbl) && 
    (NVM_TOTAL_NUM_OF_NVRAM_BLOCKS > NvM_BlockIdx))
  { /* start block comment 1 */
    switch (NvM_SubState)
    {
      case NVM_READ_START:
        /* @Trace: SWS_NvM_00010 */
        NvM_ProcessReadStart();
      break;

      case NVM_READ_NVBLOCK:
        /* @Trace: SWS_NvM_00010 */
        NvM_ProcessReadNvBlock();
      break;

      case NVM_READ_ROM:
        /* @Trace: SWS_NvM_00171 SWS_NvM_00172 SWS_NvM_00388 SWS_NvM_00389 */
        /*         SWS_NvM_00772 */
        /* Restore from the ROM, if read request to MEMIF is unsuccessful */
        NvM_ProcessRestoreBlock();
        if(NVM_IDLE == NvM_RestoreBlockstate)
        {
          /* @Trace: SWS_NvM_00171 SWS_NvM_00354 SWS_NvM_00388 SWS_NvM_00389 */
          SET_READ_PRIOR();
          /* @Trace: ECUC_NvM_00028 ECUC_NvM_00062 ECUC_NvM_00494 ECUC_NvM_00539 */
          #if(STD_ON == NVM_DATASET_PRESENT)
            /* If atleast one Dataset block is configured */
            /*
            * RamBlock Index : RamIndex < ucNumOfNvBlks
            * RomBlock Index : RamIndex >= ucNumOfNvBlks
            */
            if((NVM_BLOCK_DATASET == NvM_BlkMngmntType) &&
              ((NvM_NvmBlkDescTbl->ucNumOfNvBlks) <=
              NvM_RamIndex[NvM_BlockIdx]))
            {
              /* Index of Dataset ROM block is pointing to ROM block area */
              if(NVM_REQ_RESTORED_FROM_ROM == NvM_JobResultLowLevel)
              {
                NvM_EndProcessBlock(NVM_REQ_OK);
              }
              else
              {
                NvM_EndProcessBlock(NvM_JobResultLowLevel);
              }
            }
            else
          #endif
            {
              NvM_EndProcessBlock(NvM_JobResultLowLevel);
            }
        } /* @End of if(NVM_IDLE == NvM_RestoreBlockstate) */
      break;
      /* @Trace: ECUC_NvM_00519 ECUC_NvM_00520 ECUC_NvM_00521 */
      #if(STD_ON == NVM_BLOCK_USE_SYNC_MECHANISM)
        case NVM_READ_REPEAT:
          /* @Trace: SWS_NvM_00356 SWS_NvM_00516 SWS_NvM_00540 SWS_NvM_00542 */
          /*         SWS_NvM_00706 SWS_NvM_00738 SWS_NvM_00844 */
          returnValue = E_OK;
          if(NULL_PTR != NvM_NvmBlkDescTbl->pNvMReadRamBlockFromNvm)
          {
            returnValue = (NvM_NvmBlkDescTbl->pNvMReadRamBlockFromNvm)
              ((void *)(&NvM_MirrorBuffer[0]));
          }
          if(E_OK == returnValue)
          {
            /* @Trace: SWS_NvM_00206 SWS_NvM_00773 SWS_NvM_00775 SWS_NvM_00782 */
            /*         SWS_NvM_00783 */
            #if(STD_ON == UPDATE_RAM_STATUS_ENABLE)
              NvM_UpdateRamStateStatus(NVM_VALID_UNCHANGED);
            #endif
            NvM_EndProcessBlock(NVM_REQ_OK);
          }
          else
          {
            if(NVM_ZERO == NvM_MirrorCount)
            {
              /* @Trace: ECUC_NvM_00541 ECUC_NvM_00542 ECUC_NvM_00543 ECUC_NvM_00544 */
              /*         ECUC_NvM_00545 ECUC_NvM_00546 ECUC_NvM_00548 ECUC_NvM_00553 */
#if(STD_ON == NVM_DEMERROR_REPORT)
                /* @Trace: SWS_NvM_00517 SWS_NvM_00592 SWS_NvM_00706 SWS_NvM_00838 */
                /*         SWS_NvM_00865 SWS_NvM_00871 SWS_NvM_00873 */
                NvM_DemEvent.reqFailedEvent = NVM_TRUE;
#endif
                /* @Trace: SWS_NvM_00517 SWS_NvM_00706 SWS_NvM_00838 */
                NvM_EndProcessBlock(NVM_REQ_NOT_OK);
            }
            else
            {
              /* @Trace: SWS_NvM_00517 SWS_NvM_00706 SWS_NvM_00838 SWS_NvM_00839 */
              NvM_MirrorCount--;
            }
          }
          break;
      #endif

      default:
        /* Do nothing */
      break;
    } /* end switch (NvM_SubState) */
  } /* end block comment 1 */
} /* end of function body */
/* polyspace-end CODE-METRIC:VG CODE-METRIC:LEVEL CODE-METRIC:CALLS [Justified:Low] "Conditional Pass : Changes have wide impact" */

/*******************************************************************************
** Function Name        : NvM_RestoreBlockProcess                             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function Restore the contents of ROM in to RAM **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : NvM should be initialized                           **
**                                                                            **
** Remarks              : Global Variable(s)     : NvM_RamAddr,               **
**                        NvM_BlkDescTbls, NvM_BlockIdx, NvM_State,           **
**                        NvM_JobResultLowLevel, NvM_ReadAllRequest,          **
**                        NvM_FirstInitAllRequest, NvM_ConfigIdMatch,         **
**                        NvM_RestoreBlockstate, NvM_MirrorBuffer             **
**                                                                            **
**                        Function(s) invoked    : None                       **
*******************************************************************************/
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Conditional Pass : Changes have wide impact" */
NVM_STATIC FUNC(void, NVM_CODE) NvM_RestoreBlockProcess(void)
{
  P2CONST(uint8, AUTOMATIC, NVM_CONST) ptrRomBlkDataAddrs;
  P2CONST(NvM_BlkDescTbl, AUTOMATIC, NVM_CONST) ptrBlkDescTbl;
  /* @Trace: ECUC_NvM_00116 */
#if(STD_ON == NVM_INIT_CALLBACK)
  VAR(Std_ReturnType, AUTOMATIC) status;
  /* @Trace: SWS_NvM_91123 */
  VAR(NvM_InitBlockRequestType, AUTOMATIC) initRequest;
#endif
  /* @Trace: ECUC_NvM_00028 ECUC_NvM_00062 ECUC_NvM_00494 ECUC_NvM_00539 */
#if(STD_ON == NVM_DATASET_PRESENT)
  VAR(uint16, AUTOMATIC) romOffset;
#endif

  VAR(uint16, AUTOMATIC) romBlockLength;
  VAR(uint16, AUTOMATIC) count;
  /* @Trace: ECUC_NvM_00028 ECUC_NvM_00117 ECUC_NvM_00497 ECUC_NvM_00519 */
  /*         ECUC_NvM_00520 ECUC_NvM_00521 ECUC_NvM_00539 */
#if(((STD_ON == NVM_DYNAMIC_CONFIGURATION) && \
    (0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS)) || \
    (STD_ON == NVM_BLOCK_USE_SYNC_MECHANISM))
  VAR(uint16, AUTOMATIC) blkParams;
  #endif

  /* @Trace: ECUC_NvM_00028 ECUC_NvM_00117 ECUC_NvM_00497 ECUC_NvM_00519 */
  /*         ECUC_NvM_00520 ECUC_NvM_00521 ECUC_NvM_00539 SWS_NvM_00020 */
  ptrBlkDescTbl = &NvM_BlkDescTbls[NvM_BlockIdx];
#if(((STD_ON == NVM_DYNAMIC_CONFIGURATION) && \
    (0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS)) || \
    (STD_ON == NVM_BLOCK_USE_SYNC_MECHANISM))
  blkParams = ptrBlkDescTbl->usBlkParams;
#endif
  ptrRomBlkDataAddrs = ptrBlkDescTbl->pRomBlkData;

  if(NULL_PTR == ptrRomBlkDataAddrs)
  {
    /*
     * If ROM is not configured, check if InitCallback function is
     * configured for the block
     */
/* @Trace: ECUC_NvM_00116 */
#if(STD_ON == NVM_INIT_CALLBACK)
    if(NULL_PTR != ptrBlkDescTbl->pNvMInitNotification_BlockId)
    {
      /* @Trace: SWS_NvM_00012 */
      if((NVM_RESTOREBLOCKDEFAULTS_SID == NvM_State) || 
        (NVM_RESTOREPRAMBLOCKDEFAULTS_SID == NvM_State))
      {
        initRequest = NVM_INIT_RESTORE_BLOCK_DEFAULTS;
      }
      /* @Trace: ECUC_NvM_00117 */
#if(0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS)
      else if(NVM_MULTIBLK_IN_PROGRESS == NvM_ReadAllRequest)
      {
        initRequest = NVM_INIT_READ_ALL_BLOCK;
      }
#endif
      /* @Trace: ECUC_NvM_00028 ECUC_NvM_00116 ECUC_NvM_00491 ECUC_NvM_00539 */
#if((0 < NVM_TOTAL_NUM_OF_FIRSTINITALL_BLOCKS) && \
  (NVM_API_CONFIG_CLASS_3 == NVM_API_CONFIG_CLASS))
      else if(NVM_MULTIBLK_IN_PROGRESS == NvM_FirstInitAllRequest)
      {
        initRequest = NVM_INIT_FIRST_INIT_ALL;
      }
  #endif
      else
      {
        initRequest = NVM_INIT_READ_BLOCK;
      }

      /* @Trace: SWS_NvM_00012 SWS_NvM_00469 SWS_NvM_00736 SWS_NvM_00814 */
      /*         SWS_NvM_00817 SWS_NvM_00845 */
      status = ptrBlkDescTbl->pNvMInitNotification_BlockId(initRequest);

      if(E_OK == status)
      {
        /*
          * If InitCallback function returns E_OK, then update the RAM
          * status
          */
        if((NVM_RESTOREBLOCKDEFAULTS_SID == NvM_State) || 
          (NVM_RESTOREPRAMBLOCKDEFAULTS_SID == NvM_State))
        {
          /* @Trace: SWS_NvM_00270 */
          NvM_JobResultLowLevel = NVM_REQ_OK;
        }
        else
        {
          /* @Trace: SWS_NvM_00202 SWS_NvM_00657 SWS_NvM_00882 */
          NvM_JobResultLowLevel = NVM_REQ_RESTORED_FROM_ROM;
        }
      }
      else
      {
        /* @Trace: SWS_NvM_00369 */
        NvM_JobResultLowLevel = NVM_REQ_NOT_OK;
      }
    } /* end of if(NULL_PTR != ptrBlkDescTbl->pNvMInitNotification_BlockId) */
    else
#endif
    {
      /* @Trace: SWS_NvM_00085 SWS_NvM_00788 */
      /* Even not INIT_CALLBACK&ROM Block, result should be NVM_REQ_NOT_OK */
      if(
        (NVM_READBLOCK_SID != NvM_State) 
        && 
        (NVM_READPRAMBLOCK_SID != NvM_State)
        /* @Trace: ECUC_NvM_00117 */
#if(0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS)
        && 
        (
          (NVM_READALL_SID != NvM_State) 
        /* @Trace: ECUC_NvM_00028 ECUC_NvM_00497 ECUC_NvM_00539 */
#if(STD_ON == NVM_DYNAMIC_CONFIGURATION)
          || 
          (
            (NVM_FALSE == NvM_ConfigIdMatch) 
            && 
            (NVM_RESISTANT_TO_CHANGED_SW != (blkParams & NVM_RESISTANT_TO_CHANGED_SW))
          )
#endif
        )
#endif
          )
        {
          NvM_JobResultLowLevel = NVM_REQ_NOT_OK;
        }
      }
      NvM_RestoreBlockstate = NVM_RESTORE_END;
  }  /* @End of if(NULL_PTR == ptrRomBlkDataAddrs) */
  else
  {
    /* Load the total number of bytes to be copied from ROM */
    romBlockLength = (ptrBlkDescTbl->usNvBlkDataLength);
    /* @Trace: ECUC_NvM_00028 ECUC_NvM_00062 ECUC_NvM_00494 ECUC_NvM_00539 */
#if(STD_ON == NVM_DATASET_PRESENT)
    if((NVM_BLOCK_DATASET == ptrBlkDescTbl->enBlkMngmntType) &&
      ((ptrBlkDescTbl->ucNumOfNvBlks) <= NvM_RamIndex[NvM_BlockIdx]))
    {
      /* @Trace: SWS_NvM_00146 SWS_NvM_00445 */
      /* In case of dataset ROM calculate ROM Offset */
      romOffset = (uint16)NvM_RamIndex[NvM_BlockIdx] -
        (uint16)(ptrBlkDescTbl->ucNumOfNvBlks);
      ptrRomBlkDataAddrs = &ptrRomBlkDataAddrs[(uint32)romBlockLength *
        (uint32)romOffset];
    }
#endif

    /*
      * Update the Permanent RAM (if configured) status to 'valid and
      * changed' after loading the default values
      */

    /* @Trace: SWS_NvM_00012 SWS_NvM_00038 SWS_NvM_00141 SWS_NvM_00267 */
    /*         SWS_NvM_00814 SWS_NvM_00816 */
    count = NVM_ZERO;
    /* Copy ROM data to RAM block */
    if(NULL_PTR != NvM_RamAddr)
    {
      while(NVM_ZERO != romBlockLength)
      {
        NvM_RamAddr[count] = ptrRomBlkDataAddrs[count];
        count++;
        romBlockLength--;
      }
    }
    /* @Trace: ECUC_NvM_00519 ECUC_NvM_00520 ECUC_NvM_00521 */
#if(STD_ON == NVM_BLOCK_USE_SYNC_MECHANISM)
    if((&NvM_MirrorBuffer[0] == NvM_RamAddr) && (
      NVM_BLOCK_USE_SYNC_MECHANISM_ENABLE == 
      (blkParams & NVM_BLOCK_USE_SYNC_MECHANISM_ENABLE)))
    {
      /* @Trace: SWS_NvM_00227 SWS_NvM_00228 */
      NvM_RestoreBlockstate = NVM_RESTORE_REPEAT;
    }
    else
#endif
    {
      /* @Trace: SWS_NvM_00202 SWS_NvM_00657 SWS_NvM_00882 */
      if((NVM_RESTOREBLOCKDEFAULTS_SID == NvM_State) || 
        (NVM_RESTOREPRAMBLOCKDEFAULTS_SID == NvM_State))
      {
        NvM_JobResultLowLevel = NVM_REQ_OK;
      }
      else
      {
        NvM_JobResultLowLevel = NVM_REQ_RESTORED_FROM_ROM;
      }
      NvM_RestoreBlockstate = NVM_RESTORE_END;
    }
  } /* end else part of if(NULL_PTR == ptrRomBlkDataAddrs) */
}
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Conditional Pass : Changes have wide impact" */

/*******************************************************************************
** Function Name        : NvM_ProcessRestoreBlock                             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function Restore the contents of ROM in to RAM **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : NvM should be initialized                           **
**                                                                            **
** Remarks              : Global Variable(s)     : NvM_BlockIdx,              **
**                        NvM_BlkDescTbls ,NvM_State, NvM_RestoreBlockstate,  **
**                        NvM_ReadAllState, NvM_JobResultLowLevel,            **
**                        NvM_MirrorBuffer, NvM_MirrorCount, NvM_DemEvent     **
**                        NvM_ConfigIdMatch, NvM_CrcStepCnt                   **
**                        Function(s) invoked    : NvM_CalculateCRCStaticID() **
**                        NvM_RestoreBlockProcess(), NvM_EndProcessBlock()    **
*******************************************************************************/
/* @Trace: SRS_Mem_00018 SRS_Mem_08010 SRS_Mem_08542 SRS_Mem_08548 */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Conditional Pass : Changes have wide impact" */
FUNC(void, NVM_CODE) NvM_ProcessRestoreBlock(void)
{
  P2CONST(NvM_BlkDescTbl, AUTOMATIC, NVM_CONST) ptrBlkDescTbl;
  /* @Trace: ECUC_NvM_00519 ECUC_NvM_00520 ECUC_NvM_00521 */
  #if(STD_ON == NVM_BLOCK_USE_SYNC_MECHANISM)
    VAR(Std_ReturnType, AUTOMATIC) status;
  #endif
  /* @Trace: ECUC_NvM_00028 ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00117 */
  /*         ECUC_NvM_00119 ECUC_NvM_00476 ECUC_NvM_00497 ECUC_NvM_00539 */
  #if((STD_ON == NVM_CRC_SUPPORT) || \
    ((STD_ON == NVM_DYNAMIC_CONFIGURATION) && \
    (0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS)))
    VAR(uint16, AUTOMATIC) blkParams;
  #endif

  switch (NvM_RestoreBlockstate)
  {
    /* Check if ROM block is configured */
    case NVM_RESTORE_START:
      /* @Trace: SWS_NvM_00012 */
      NvM_RestoreBlockProcess();
    break;
    /* @Trace: ECUC_NvM_00519 ECUC_NvM_00520 ECUC_NvM_00521 */
    #if(STD_ON == NVM_BLOCK_USE_SYNC_MECHANISM)
      case NVM_RESTORE_REPEAT:
        /* @Trace: SWS_NvM_00819 */
        status = E_OK;
        if(NULL_PTR != NvM_NvmBlkDescTbl)
        {
          if(NULL_PTR != NvM_NvmBlkDescTbl->pNvMReadRamBlockFromNvm)
          {
            status = (NvM_NvmBlkDescTbl->pNvMReadRamBlockFromNvm)
              ((void *)&NvM_MirrorBuffer[0]);
          }
        }
        if(E_OK != status)
        {
          if(NVM_ZERO == NvM_MirrorCount)
          {
            /* @Trace: SWS_NvM_00592 SWS_NvM_00865 SWS_NvM_00871 SWS_NvM_00873 */
            NvM_JobResultLowLevel = NVM_REQ_NOT_OK;
            /* @Trace: ECUC_NvM_00541 ECUC_NvM_00542 ECUC_NvM_00543 ECUC_NvM_00544 */
            /*         ECUC_NvM_00545 ECUC_NvM_00546 ECUC_NvM_00548 ECUC_NvM_00553 */
#if(STD_ON == NVM_DEMERROR_REPORT)              
            NvM_DemEvent.reqFailedEvent = NVM_TRUE;
#endif
            NvM_RestoreBlockstate = NVM_RESTORE_END;
          }
          else
          {
            /* @Trace: SWS_NvM_00517 */
            NvM_MirrorCount--;
          }
        }
        else
        {
          /* @Trace: SWS_NvM_00202 SWS_NvM_00657 */
          if((NVM_RESTOREBLOCKDEFAULTS_SID == NvM_State) || 
            (NVM_RESTOREPRAMBLOCKDEFAULTS_SID == NvM_State))
          {
            NvM_JobResultLowLevel = NVM_REQ_OK;
          }
          else
          {
            NvM_JobResultLowLevel = NVM_REQ_RESTORED_FROM_ROM;
          }
          NvM_RestoreBlockstate = NVM_RESTORE_END;
        }
      break;
    #endif

    case NVM_RESTORE_END:
      /* @Trace: SWS_NvM_00143 */
      ptrBlkDescTbl = &NvM_BlkDescTbls[NvM_BlockIdx];
      /* @Trace: ECUC_NvM_00028 ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00117 */
      /*         ECUC_NvM_00119 ECUC_NvM_00476 ECUC_NvM_00497 ECUC_NvM_00539 */
      #if((STD_ON == NVM_CRC_SUPPORT) || \
        ((STD_ON == NVM_DYNAMIC_CONFIGURATION) && \
        (0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS)))
        blkParams = ptrBlkDescTbl->usBlkParams;
      #endif

      if((NVM_REQ_OK == NvM_JobResultLowLevel) || 
        (NVM_REQ_RESTORED_FROM_ROM == NvM_JobResultLowLevel))
      { /* start block comment 1 */
      /* @Trace: ECUC_NvM_00028 ECUC_NvM_00117 ECUC_NvM_00497 ECUC_NvM_00539 */
        #if((STD_ON == NVM_DYNAMIC_CONFIGURATION) && \
          (0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS))
          if((NVM_FALSE == NvM_ConfigIdMatch) &&
            (NVM_RESISTANT_TO_CHANGED_SW != (blkParams & 
            NVM_RESISTANT_TO_CHANGED_SW)) && (NVM_READALL_SID == NvM_State))
          {
            /* @Trace: SWS_NvM_00308 SWS_NvM_00309 */
            #if(STD_ON == UPDATE_RAM_STATUS_ENABLE)
              NvM_UpdateRamStateStatus(NVM_INVALID_UNCHANGED);
            #endif
            /* Switch to NVM_REQ_OK for extended runtime */
            NvM_JobResultLowLevel = NVM_REQ_OK;
          }
          else
        #endif
          {
            /* @Trace: SWS_NvM_00228 SWS_NvM_00366 SWS_NvM_00367 SWS_NvM_00774 */
            /*         SWS_NvM_00820 */
            #if(STD_ON == UPDATE_RAM_STATUS_ENABLE)
              NvM_UpdateRamStateStatus(NVM_VALID_CHANGED);
            #else
              NVM_UNUSED(NvM_JobResultLowLevel);
            #endif
          }

          if(ptrBlkDescTbl->pRomBlkData != NULL_PTR)
          {
            /* If CRC is configured to calculate CRC on ROM data */
            /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
            #if(STD_ON == NVM_CRC_SUPPORT)
            if(NVM_CALC_RAM_BLK_CRC == (blkParams & NVM_CALC_RAM_BLK_CRC))
            {
              /* @Trace: SWS_NvM_00180 SWS_NvM_00229 SWS_NvM_00821 */
              NvM_CalculateCRCStaticID();
            }
            #else
            NVM_UNUSED(NvM_JobResultLowLevel);
            #endif
          }
      } /* end block comment 1 */
    /* Restoring the data form ROM is done in cycles */

    /*
     * If the restore operation is complete update the global variables by
     * considering from where 'restore' function was invoked
     * (Read/ReadAll/restore)
     */
      /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
      #if(STD_ON == NVM_CRC_SUPPORT)
        if(NVM_ZERO == NvM_CrcStepCnt)
      #endif
        {
          /* @Trace: SWS_NvM_00658 */
          if((NVM_RESTOREBLOCKDEFAULTS_SID == NvM_State)
            || (NVM_READALL_ROMBLK_PROCESS == NvM_ReadAllState)
            || (NVM_RESTOREPRAMBLOCKDEFAULTS_SID == NvM_State))
          {
            NvM_EndProcessBlock(NvM_JobResultLowLevel);
          }
          NvM_RestoreBlockstate = NVM_IDLE;
        }
    break;

    default:
      /* Do nothing */
    break;
  } /* end of switch (NvM_RestoreBlockstate) */
} /* End of function body */
/* polyspace-end CODE-METRIC:VG [Justified:Low] "Conditional Pass : Changes have wide impact" */

/*******************************************************************************
** Function Name        : NvM_ScanQueue                                       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function performs the scanning operation of all     **
**                        the queues and triggers the task according to the   **
**                        priority                                            **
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
** Return parameter     : status                                              **
**                                                                            **
** Preconditions        : NvM should be initialized                           **
**                                                                            **
** Remarks              : Global Variable(s)     : NvM_PrevReqImm,            **
**                        NvM_StdPrevReq, NvM_NvmBlkDescTbl, NvM_State        **
**                        NvM_BlkDescTbls, NvM_RamAddr, NvM_BlockIdx,         **
**                        NvM_SubState, NvM_RetryCount, NvM_MirrorBuffer,     **
**                        NvM_RestoreBlockstate                               **
**                        Function(s) invoked    : NvM_ProcessReadBlock(),    **
**                        NvM_UpdateGlobalVars(), NvM_CalculateCrcOffset(),   **
**                        NvM_ProcessEraseInvalidBlk(), NvM_StdQueueRead(),   **
**                        NvM_ProcessRestoreBlock()                           **
*******************************************************************************/
/* @Trace: ECUC_NvM_00028 ECUC_NvM_00491 ECUC_NvM_00539 SRS_Mem_08534 */
#if(NVM_API_CONFIG_CLASS_1 != NVM_API_CONFIG_CLASS)
/* polyspace-begin CODE-METRIC:VG CODE-METRIC:CALLS [Justified:Low] "Conditional Pass : Changes have wide impact" */
NVM_STATIC FUNC(boolean, NVM_CODE) NvM_ScanQueue(void)
{
  VAR(NvM_JobQueue, AUTOMATIC) jobQueueVal;
  VAR(boolean, AUTOMATIC) status;
  /* @Trace: ECUC_NvM_00028 ECUC_NvM_00498 ECUC_NvM_00539 */
  #if((STD_ON == NVM_JOB_PRIORITIZATION) && (STD_ON == NVM_IMM_JOB_PRIORITY))
    /* If a standard request was pre-empted by a immediate priority request */
    if(NVM_TRUE == NvM_PrevReqImm)
    {
      /* @Trace: SWS_NvM_00258 SWS_NvM_00570 */
      /* Process the previously aborted stored standard request */
      jobQueueVal = NvM_StdPrevReq;
      NvM_PrevReqImm = NVM_FALSE;
      status = NVM_TRUE;
    }
    else
  #endif
    {
      /* @Trace: SWS_NvM_00162 */
      /* Process the request in the standard queue */
      status = NvM_StdQueueRead(&jobQueueVal);
    }

    if(NVM_TRUE == status)
    {
      /* @Trace: SWS_NvM_00570 */
      /* Store the Service Id and Block Id of the current request */
      NvM_StdPrevReq.ucService_Id = (jobQueueVal.ucService_Id);
      NvM_StdPrevReq.ddBlock_Idx = (jobQueueVal.ddBlock_Idx);
      NvM_BlockIdx = jobQueueVal.ddBlock_Idx;

      /*
       * Update the global pointer to point to the block index of the block
       * to be processed
       */
      /* NvM_BlockIdx is zero, it detects when calling memif function */
      /* @Trace: SWS_NvM_00000 SWS_NvM_00001 SWS_NvM_00006 SWS_NvM_00047 */
      /*         SWS_NvM_00088 SWS_NvM_00126 SWS_NvM_00130 SWS_NvM_00138 */
      /*         SWS_NvM_00373 SWS_NvM_00511 SWS_NvM_00512 SWS_NvM_00514 */
      /*         SWS_NvM_00692 SWS_NvM_00898 SWS_NvM_00899 SWS_NvM_00900 */
      /*         SWS_NvM_00901 SWS_NvM_00902 SWS_NvM_00903 SWS_NvM_00904 */
      NvM_NvmBlkDescTbl = &NvM_BlkDescTbls[NvM_BlockIdx];
      NvM_RamAddr = jobQueueVal.pTempRamBlkData;
      /* @Trace: ECUC_NvM_00519 ECUC_NvM_00520 ECUC_NvM_00521 */
      #if(STD_ON == NVM_BLOCK_USE_SYNC_MECHANISM)
        if((NVM_BLOCK_USE_SYNC_MECHANISM_ENABLE == (
          NvM_NvmBlkDescTbl->usBlkParams & 
          NVM_BLOCK_USE_SYNC_MECHANISM_ENABLE)) && (NULL_PTR == NvM_RamAddr))
        {
          NvM_RamAddr = &NvM_MirrorBuffer[0];
        }
        else
      #endif
        {
          /* If not temporary ram or using ram mirror => using permanent ram */
          if(NULL_PTR == NvM_RamAddr)
          {
            /* @Trace: ECUC_NvM_00482 */
            #if(STD_ON == NVM_RAM_BLOCK_DATA_ADDRESS)
              if(NULL_PTR != NvM_NvmBlkDescTbl->pRamBlkData)
              {
                /* polyspace-begin CERT-C:EXP36-C [Justified:Low] "Follow AUTOSAR specification, NvM does not know user data type so It need to be cast from (void*) to (uint8*) (AUTOSAR Standard : NVM455, EA087) " */
                NvM_RamAddr = (uint8*)NvM_NvmBlkDescTbl->pRamBlkData;
                /* polyspace-end CERT-C:EXP36-C [Justified:Low] "Follow AUTOSAR specification, NvM does not know user data type so It need to be cast from (void*) to (uint8*) (AUTOSAR Standard : NVM455, EA087) " */
              }
            #endif
          }
        }
        NvM_UpdateGlobalVars();
        NvM_State = NvM_StdPrevReq.ucService_Id;

        /* Based on the service request, update the main state and sub state */
        switch (NvM_State)
        {
          case NVM_WRITEBLOCK_SID:
          case NVM_WRITEPRAMBLOCK_SID:
            /* @Trace: SWS_NvM_00216 SWS_NvM_00303 SWS_NvM_00803 */
            /* Load the retry counter */
            NvM_RetryCount = NvM_NvmBlkDescTbl->ucMaxNumOfWriteRetries;
            NvM_SubState = NVM_WRITE_NVBLOCK;
            #if(STD_ON == UPDATE_RAM_STATUS_ENABLE)
              NvM_UpdateRamStateStatus(NVM_VALID_CHANGED);
            #endif
            /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
            /*         ECUC_NvM_00556 SWS_NvM_00410 */
            #if((STD_ON == NVM_CRC_SUPPORT) && \
              (STD_ON == NVM_BLOCK_USE_CRC_COMP_MECHANISM))
              if((NVM_BLOCK_USE_CRC_COMP_MASK == 
                (NvM_NvmBlkDescTbl->usBlkParams &
                NVM_BLOCK_USE_CRC_COMP_MASK)) && (NVM_CALC_RAM_BLK_CRC == 
                (NvM_NvmBlkDescTbl->usBlkParams & NVM_CALC_RAM_BLK_CRC)))
              {
                NvM_CalculateCrcOffset(NvM_BlockIdx);
              }
            #endif
              NvM_ProcessWriteBlock();
          break;

          case NVM_READBLOCK_SID:
          case NVM_READPRAMBLOCK_SID:
            /* @Trace: SWS_NvM_00198 SWS_NvM_00767 */
            NvM_SubState = NVM_READ_START;
            #if(STD_ON == UPDATE_RAM_STATUS_ENABLE)
              NvM_UpdateRamStateStatus(NVM_INVALID_UNCHANGED);
            #endif
            NvM_RetryCount = NvM_NvmBlkDescTbl->ucMaxNumOfReadRetries;
            /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
            /*         ECUC_NvM_00556 SWS_NvM_00010 */
            #if((STD_ON == NVM_CRC_SUPPORT) && \
              (STD_ON == NVM_BLOCK_USE_CRC_COMP_MECHANISM))
              if((NVM_BLOCK_USE_CRC_COMP_MASK == (
                NvM_NvmBlkDescTbl->usBlkParams &
                NVM_BLOCK_USE_CRC_COMP_MASK)) && (NVM_CALC_RAM_BLK_CRC == 
                (NvM_NvmBlkDescTbl->usBlkParams & NVM_CALC_RAM_BLK_CRC)))
              {
                NvM_CalculateCrcOffset(NvM_BlockIdx);
              }
            #endif
              NvM_ProcessReadBlock();
          break;

          case NVM_RESTOREPRAMBLOCKDEFAULTS_SID:
          case NVM_RESTOREBLOCKDEFAULTS_SID:
            /* @Trace: SWS_NvM_00227 */
            /* Update ram state status before copy default data or call the callback */
            #if(STD_ON == UPDATE_RAM_STATUS_ENABLE)
              NvM_UpdateRamStateStatus(NVM_INVALID_UNCHANGED);
            #endif
            NvM_RestoreBlockstate = NVM_RESTORE_START;
            NvM_ProcessRestoreBlock();
          break;
          /* @Trace: ECUC_NvM_00028 ECUC_NvM_00491 ECUC_NvM_00539 */
          #if(NVM_API_CONFIG_CLASS_3 == NVM_API_CONFIG_CLASS)
            /* Update the sub states to process erase request */
            case NVM_ERASENVBLOCK_SID :
            case NVM_INVALIDATENVBLOCK_SID:
              /* @Trace: SWS_NvM_00415 SWS_NvM_00421 */
              NvM_SubState = NVM_ERASEINVALIDATE_START;
              NvM_ProcessEraseInvalidBlk();
            break;
          #endif

          default:
            /* Do nothing */
            break;
        }  /* end switch (NvM_State) */
    }  /* @End of if(NVM_TRUE == status) */
    return (status);
} /* End of function body */
/* polyspace-end CODE-METRIC:VG CODE-METRIC:CALLS [Justified:Low] "Conditional Pass : Changes have wide impact" */
#endif  /* (NVM_API_CONFIG_CLASS_1 != NVM_API_CONFIG_CLASS) */

/*******************************************************************************
** Function Name        : NvM_ImmQueueRead                                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function performs the read operation of             **
**                        Immediate queues                                    **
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
** Return parameter     : ptrDataPtr                                          **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     : NvM_ImmFreeIndx,           **
**                        NvM_ImmQueueBuffer, NvM_ImmQueStartPos,             **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        SchM_Enter_NvM_RAM_STATUS_PROTECTION(),             **
**                        SchM_Exit_NvM_RAM_STATUS_PROTECTION(),              **
**                        BswM_RequestMode()                                  **
*******************************************************************************/
/* @Trace: SRS_Mem_00034 */
#if(STD_ON == NVM_JOB_PRIO)
NVM_STATIC FUNC(boolean, NVM_CODE) NvM_ImmQueueRead(
  CONSTP2VAR(NvM_JobQueue, AUTOMATIC, NVM_APPL_DATA) ptrDataPtr)
{
  VAR(boolean, AUTOMATIC) returnValue;
  VAR(uint16, AUTOMATIC) preIndex;
  VAR(uint16, AUTOMATIC) nextIndex;
  returnValue = NVM_FALSE;
  SchM_Enter_NvM_RAM_STATUS_PROTECTION();
  /* @Trace: ECUC_NvM_00028 ECUC_NvM_00503 ECUC_NvM_00539 */
  if(NVM_SIZE_IMMEDIATE_JOB_QUEUE != NvM_ImmFreeIndx)
  {
    BswM_RequestMode((BswM_UserType)NVM_MODULE_ID,
                    (BswM_ModeType)NVM_LOWPOWER_PREVENT);
    /* @Trace: SWS_NvM_00162 */
    nextIndex = NvM_ImmQueueBuffer[NvM_ImmQueStartPos].ucNextIndex;
    preIndex = NvM_ImmQueueBuffer[NvM_ImmQueStartPos].ucPreviousIndex;
    NvM_ImmQueueBuffer[preIndex].ucNextIndex = nextIndex;
    NvM_ImmQueueBuffer[nextIndex].ucPreviousIndex = preIndex;    
    *ptrDataPtr = NvM_ImmQueueBuffer[NvM_ImmQueStartPos];
    NvM_ImmQueueBuffer[NvM_ImmQueStartPos].ddBlock_Idx = NVM_ZERO;
    NvM_ImmQueStartPos = nextIndex;
    NvM_ImmFreeIndx++;
    returnValue = NVM_TRUE;
  }
  SchM_Exit_NvM_RAM_STATUS_PROTECTION();
  return(returnValue);
} /* End of function body */

#endif  /* (NVM_API_CONFIG_CLASS_1 != NVM_API_CONFIG_CLASS) */

/*******************************************************************************
** Function Name        : NvM_StdQueueRead                                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function performs the read operation of             **
**                        Standard queues                                     **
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
** Return parameter     : ptrDataPtr                                          **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     : NvM_StdFreeIndx,           **
**                        NvM_StdQueueBuffer, NvM_StdQueEndPos,               **
**                        NvM_StdQueStartPos                                  **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        SchM_Enter_NvM_RAM_STATUS_PROTECTION(),             **
**                        SchM_Exit_NvM_RAM_STATUS_PROTECTION(),              **
**                        BswM_RequestMode()                                  **
*******************************************************************************/
/* @Trace: ECUC_NvM_00028 ECUC_NvM_00491 ECUC_NvM_00539 SRS_Mem_00034 */
#if(NVM_API_CONFIG_CLASS_1 != NVM_API_CONFIG_CLASS)
NVM_STATIC FUNC(boolean, NVM_CODE) NvM_StdQueueRead(
  CONSTP2VAR(NvM_JobQueue, AUTOMATIC, NVM_APPL_DATA) ptrDataPtr)
{
  VAR(boolean, AUTOMATIC) returnValue;
  VAR(uint16, AUTOMATIC) preIndex;
  VAR(uint16, AUTOMATIC) nextIndex;
  VAR(uint16, AUTOMATIC) presentIndex;
  /* @Trace: ECUC_NvM_00498 */
  #if(STD_ON == NVM_JOB_PRIORITIZATION)
    VAR(uint8, AUTOMATIC) lowPrio;
    VAR(uint16, AUTOMATIC) lowPrioIndex;
  #endif
    returnValue = NVM_FALSE;
    /* @Trace: ECUC_NvM_00028 ECUC_NvM_00504 ECUC_NvM_00539 */
    if(NVM_SIZE_STANDARD_JOB_QUEUE != NvM_StdFreeIndx)
    {
      BswM_RequestMode((BswM_UserType)NVM_MODULE_ID,
                      (BswM_ModeType)NVM_LOWPOWER_PREVENT);
      /* @Trace: SWS_NvM_00162 SWS_NvM_00379 */
      presentIndex = NvM_StdQueStartPos;
      /* @Trace: ECUC_NvM_00498 */
      #if(STD_ON == NVM_JOB_PRIORITIZATION)
        /* @Trace: SWS_NvM_00155 SWS_NvM_00162 */
        lowPrio = NvM_StdQueueBuffer[presentIndex].ucPriority;
        lowPrioIndex = presentIndex;
        /* polyspace-begin RTE:NTL [Not a defect:Low] "It was checked manually. The loop always be stopped" */
        while(presentIndex != NvM_StdQueEndPos)
        {
          presentIndex = 
            NvM_StdQueueBuffer[presentIndex].ucNextIndex;
          if(NvM_StdQueueBuffer[presentIndex].ucPriority < lowPrio)
          {
            lowPrio = NvM_StdQueueBuffer[presentIndex].ucPriority;
            lowPrioIndex = presentIndex;
          }
        }
        /* polyspace-end RTE:NTL [Not a defect:Low] "It was checked manually. The loop always be stopped" */
        presentIndex = lowPrioIndex;
      #endif
        /* @Trace: SWS_NvM_00155 SWS_NvM_00162 */
        SchM_Enter_NvM_RAM_STATUS_PROTECTION();
        if(presentIndex == NvM_StdQueStartPos)
        {
          NvM_StdQueStartPos = NvM_StdQueueBuffer[presentIndex].ucNextIndex;
        }
        else if(presentIndex == NvM_StdQueEndPos)
        {
          NvM_StdQueEndPos = NvM_StdQueueBuffer[presentIndex].ucPreviousIndex;
        }
        else
        {
          NVM_UNUSED(presentIndex);
        }
        *ptrDataPtr = NvM_StdQueueBuffer[presentIndex];
        nextIndex = NvM_StdQueueBuffer[presentIndex].ucNextIndex;
        preIndex = NvM_StdQueueBuffer[presentIndex].ucPreviousIndex;
        NvM_StdQueueBuffer[preIndex].ucNextIndex = nextIndex;
        NvM_StdQueueBuffer[nextIndex].ucPreviousIndex = preIndex;
        NvM_StdQueueBuffer[presentIndex].ddBlock_Idx = NVM_ZERO;
        NvM_StdFreeIndx++;
        returnValue = NVM_TRUE;
        SchM_Exit_NvM_RAM_STATUS_PROTECTION();
    } /* end of if(NVM_SIZE_STANDARD_JOB_QUEUE != NvM_StdFreeIndx) */
    return(returnValue);
} /* End of function body */

#endif  /* (NVM_API_CONFIG_CLASS_1 != NVM_API_CONFIG_CLASS) */

/*******************************************************************************
** Function Name        : NvM_ImmQueueWrite                                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function performs the write operation of Immediate  **
**                        queue                                               **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : ptrDataPtr                                          **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : putQueueResult                                      **
**                                                                            **
** Preconditions        : NA                                                  **
**                                                                            **
** Remarks              : Global Variable(s)     : NvM_RamStatus,             **
**                        NvM_ImmQueueBuffer, NvM_ImmFreeSlotsAvail,          **
**                        NvM_ImmQueStartPos, NvM_ImmQueEndPos,               **
**                        NvM_ImmFreeIndx                                     **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        SchM_Exit_NvM_RAM_STATUS_PROTECTION(),              **
**                        SchM_Enter_NvM_RAM_STATUS_PROTECTION()              **
*******************************************************************************/
/* @Trace: SRS_Mem_00013 */
#if(STD_ON == NVM_JOB_PRIO)
FUNC(Std_ReturnType, NVM_CODE) NvM_ImmQueueWrite(
  CONSTP2CONST(NvM_JobQueue, AUTOMATIC, NVM_APPL_DATA) ptrDataPtr)
{
  P2VAR(uint16, AUTOMATIC, NVM_VAR_NOINIT) ptrRamStatus;
  VAR(Std_ReturnType, AUTOMATIC) putQueueResult;
  VAR(uint16, AUTOMATIC) presentIndex;

  putQueueResult = E_NOT_OK;

  /* @Trace: SWS_NvM_00136 */
  ptrRamStatus = &NvM_RamStatus[ptrDataPtr->ddBlock_Idx];
  SchM_Enter_NvM_RAM_STATUS_PROTECTION();
  /*- check queue full */
  if(NVM_ZERO != NvM_ImmFreeSlotsAvail)
  {
    /* @Trace: SWS_NvM_00181 SWS_NvM_00185 */
    NvM_ImmFreeSlotsAvail--;
    NvM_ImmFreeIndx--;
    *ptrRamStatus = ((*ptrRamStatus) & NVM_NOT_ERROR_BIT_MASK) | 
      NVM_REQ_PENDING;
    presentIndex = NvM_ImmQueEndPos;
    /* polyspace-begin RTE:NTL [Not a defect:Low] "It was checked manually. The loop always be stopped" */
    while(NvM_ImmQueueBuffer[presentIndex].ddBlock_Idx != NVM_ZERO)
    {
      /* @Trace: ECUC_NvM_00028 ECUC_NvM_00503 ECUC_NvM_00539 */
      presentIndex = (presentIndex + (uint16)NVM_ONE) % 
        (NVM_SIZE_IMMEDIATE_JOB_QUEUE);
    }
    /* polyspace-end RTE:NTL [Not a defect:Low] "It was checked manually. The loop always be stopped" */
    NvM_ImmQueueBuffer[presentIndex].ucService_Id = ptrDataPtr->ucService_Id;
    NvM_ImmQueueBuffer[presentIndex].ddBlock_Idx = ptrDataPtr->ddBlock_Idx;
    NvM_ImmQueueBuffer[presentIndex].pTempRamBlkData = 
      ptrDataPtr->pTempRamBlkData;
    NvM_ImmQueueBuffer[presentIndex].ucPriority = ptrDataPtr->ucPriority;
    NvM_ImmQueueBuffer[presentIndex].ucPreviousIndex = NvM_ImmQueEndPos;
    NvM_ImmQueueBuffer[presentIndex].ucNextIndex = NvM_ImmQueStartPos;
    NvM_ImmQueueBuffer[NvM_ImmQueStartPos].ucPreviousIndex = presentIndex;
    NvM_ImmQueueBuffer[NvM_ImmQueEndPos].ucNextIndex = presentIndex;
    NvM_ImmQueEndPos = presentIndex;
    putQueueResult = E_OK;
  } /* end of if(NVM_ZERO != NvM_ImmFreeSlotsAvail) */
  /* @Trace: SWS_NvM_00332 */
  SchM_Exit_NvM_RAM_STATUS_PROTECTION();
  /* @Trace: SWS_NvM_00184 SWS_NvM_00386 */
  return(putQueueResult);
} /* End of function body */

#endif  /* (NVM_API_CONFIG_CLASS_1 != NVM_API_CONFIG_CLASS) */

/*******************************************************************************
** Function Name        : NvM_StdQueueWrite                                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function performs the write operation of Standerd   **
**                        queue                                               **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : ptrDataPtr                                          **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : putQueueResult                                      **
**                                                                            **
** Preconditions        : NA                                                  **
**                                                                            **
** Remarks              : Global Variable(s)     : NvM_RamStatus,             **
**                        NvM_StdFreeSlotsAvail, NvM_StdFreeIndx,             **
**                        NvM_StdQueueBuffer, NvM_StdQueStartPos,             **
**                        NvM_StdQueEndPos                                    **
**                        Function(s) invoked    :                            **
**                        SchM_Exit_NvM_RAM_STATUS_PROTECTION(),              **
**                        SchM_Enter_NvM_RAM_STATUS_PROTECTION()              **
*******************************************************************************/
/* @Trace: ECUC_NvM_00028 ECUC_NvM_00491 ECUC_NvM_00539 SRS_Mem_00013 */
#if(NVM_API_CONFIG_CLASS_1 != NVM_API_CONFIG_CLASS)
/* polyspace-begin CODE-METRIC:CALLING [Justified:Low] "Conditional Pass : Changes have wide impact" */
FUNC(Std_ReturnType, NVM_CODE) NvM_StdQueueWrite(
  CONSTP2CONST(NvM_JobQueue, AUTOMATIC, NVM_APPL_DATA) ptrDataPtr)
{
  P2VAR(uint16, AUTOMATIC, NVM_VAR_NOINIT) ptrRamStatus;
  VAR(Std_ReturnType, AUTOMATIC) putQueueResult;
  VAR(uint16, AUTOMATIC) presentIndex;

  putQueueResult = E_NOT_OK;
  /* @Trace: SWS_NvM_00136 */
  ptrRamStatus = &NvM_RamStatus[ptrDataPtr->ddBlock_Idx];
  SchM_Enter_NvM_RAM_STATUS_PROTECTION();
  /*- check queue full */
  if(NVM_ZERO != NvM_StdFreeSlotsAvail)
  {
    /* @Trace: SWS_NvM_00181 SWS_NvM_00185 */
    NvM_StdFreeSlotsAvail--;
    NvM_StdFreeIndx--;
    *ptrRamStatus = ((*ptrRamStatus) & NVM_NOT_ERROR_BIT_MASK) | 
      NVM_REQ_PENDING;
    presentIndex = NvM_StdQueEndPos;
    /* polyspace-begin RTE:NTL [Not a defect:Low] "It was checked manually. The loop always be stopped" */
    while(NvM_StdQueueBuffer[presentIndex].ddBlock_Idx != NVM_ZERO)
    {
      /* @Trace: ECUC_NvM_00028 ECUC_NvM_00504 ECUC_NvM_00539 */
      presentIndex = (presentIndex + (uint16)NVM_ONE) % 
        (NVM_SIZE_STANDARD_JOB_QUEUE);
    }
    /* polyspace-end RTE:NTL [Not a defect:Low] "It was checked manually. The loop always be stopped" */
    NvM_StdQueueBuffer[presentIndex].ucService_Id = ptrDataPtr->ucService_Id;
    NvM_StdQueueBuffer[presentIndex].ddBlock_Idx = ptrDataPtr->ddBlock_Idx;
    NvM_StdQueueBuffer[presentIndex].pTempRamBlkData = 
      ptrDataPtr->pTempRamBlkData;
    /* @Trace: ECUC_NvM_00498 */
    #if(STD_ON == NVM_JOB_PRIORITIZATION)
      NvM_StdQueueBuffer[presentIndex].ucPriority = ptrDataPtr->ucPriority;
    #endif
    NvM_StdQueueBuffer[presentIndex].ucPreviousIndex = NvM_StdQueEndPos;
    NvM_StdQueueBuffer[presentIndex].ucNextIndex = NvM_StdQueStartPos;
    NvM_StdQueueBuffer[NvM_StdQueStartPos].ucPreviousIndex = presentIndex;
    NvM_StdQueueBuffer[NvM_StdQueEndPos].ucNextIndex = presentIndex;
    NvM_StdQueEndPos = presentIndex;
    putQueueResult = E_OK;
  } /* end of if(NVM_ZERO != NvM_StdFreeSlotsAvail) */
  /* @Trace: SWS_NvM_00332 */
  SchM_Exit_NvM_RAM_STATUS_PROTECTION();  
  /* @Trace: SWS_NvM_00184 SWS_NvM_00386 */
  return(putQueueResult);
} /* End of function body */
/* polyspace-end CODE-METRIC:CALLING [Justified:Low] "Conditional Pass : Changes have wide impact" */
#endif  /* (NVM_API_CONFIG_CLASS_1 != NVM_API_CONFIG_CLASS) */

/*******************************************************************************
** Function Name        : NvM_ImmQueueCancel                                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function performs the Immediate QueueCancel         **
**                        operation                                           **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : blockId                                             **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : returnValue                                         **
**                                                                            **
** Preconditions        : NA                                                  **
**                                                                            **
** Remarks              : Global Variable(s)     : NvM_ImmFreeSlotsAvail,     **
**                        NvM_ImmQueueBuffer, NvM_ImmQueStartPos,             **
**                        NvM_ImmQueEndPos, NvM_ImmFreeIndx                   **
**                        Function(s) invoked    :                            **
**                        SchM_Enter_NvM_RAM_STATUS_PROTECTION(),             **
**                        SchM_Exit_NvM_RAM_STATUS_PROTECTION()               **
*******************************************************************************/
/* @Trace: SRS_Mem_08558 SRS_Mem_08560 */
#if(STD_ON == NVM_JOB_PRIO)
FUNC(Std_ReturnType, NVM_CODE) NvM_ImmQueueCancel(
  VAR(NvM_BlockIdType, AUTOMATIC) blockId)
{
  /* @Trace: SWS_NvM_00536 SWS_NvM_00537 */
  VAR(Std_ReturnType, AUTOMATIC) returnValue;
  VAR(uint16, AUTOMATIC) indexCnt;
  VAR(uint16, AUTOMATIC) preIndex;
  VAR(uint16, AUTOMATIC) nextIndex;
  returnValue = E_NOT_OK;
  /* @Trace: ECUC_NvM_00028 ECUC_NvM_00503 ECUC_NvM_00539 */
  if(NVM_SIZE_IMMEDIATE_JOB_QUEUE > NvM_ImmFreeIndx)
  {
    SchM_Enter_NvM_RAM_STATUS_PROTECTION();
    indexCnt = NvM_ImmQueStartPos;
    while(indexCnt != NvM_ImmQueEndPos)
    {
      if(NvM_ImmQueueBuffer[indexCnt].ddBlock_Idx == blockId)
      {
        break;
      }
      else
      {
        indexCnt = NvM_ImmQueueBuffer[indexCnt].ucNextIndex;
      }
    }

    if(NvM_ImmQueueBuffer[indexCnt].ddBlock_Idx == blockId)
    {
      returnValue = E_OK;
      NvM_ImmFreeIndx++;
      NvM_ImmFreeSlotsAvail++;
      nextIndex = NvM_ImmQueueBuffer[indexCnt].ucNextIndex;
      preIndex = NvM_ImmQueueBuffer[indexCnt].ucPreviousIndex;
      if(indexCnt == NvM_ImmQueStartPos)
      {
        NvM_ImmQueStartPos = nextIndex;
      }
      else if(indexCnt == NvM_ImmQueEndPos)
      {
        NvM_ImmQueEndPos = preIndex;
      }
      else
      {
        NVM_UNUSED(indexCnt);
      }

      NvM_ImmQueueBuffer[preIndex].ucNextIndex = nextIndex;
      NvM_ImmQueueBuffer[nextIndex].ucPreviousIndex = preIndex;
      NvM_ImmQueueBuffer[indexCnt].ddBlock_Idx = NVM_ZERO;
    } /* @End of if(NvM_ImmQueueBuffer[index].ddBlock_Idx == blockId) */
    SchM_Exit_NvM_RAM_STATUS_PROTECTION();
  } /* end of if(NVM_ZERO != NvM_ImmFreeIndx) */
  return(returnValue);
} /* End of function body */

#endif

/*******************************************************************************
** Function Name        : NvM_StdQueueCancel                                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function performs the  operation of Standard        **
**                        queue Cancel operation                              **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : blockId                                             **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : returnValue                                         **
**                                                                            **
** Preconditions        : NA                                                  **
**                                                                            **
** Remarks              : Global Variable(s)     : NvM_StdFreeSlotsAvail,     **
**                        NvM_StdQueStartPos, NvM_StdQueueBuffer,             **
**                        NvM_StdQueEndPos, NvM_StdFreeIndx                   **
**                        Function(s) invoked    :                            **
**                        SchM_Enter_NvM_RAM_STATUS_PROTECTION(),             **
**                        SchM_Exit_NvM_RAM_STATUS_PROTECTION()               **
*******************************************************************************/
/* @Trace: ECUC_NvM_00028 ECUC_NvM_00491 ECUC_NvM_00539 SRS_Mem_08558 */
/*         SRS_Mem_08560 */
#if(NVM_API_CONFIG_CLASS_1 != NVM_API_CONFIG_CLASS)
FUNC(Std_ReturnType, NVM_CODE) NvM_StdQueueCancel(
  VAR(NvM_BlockIdType, AUTOMATIC) blockId)
{
  /* @Trace: SWS_NvM_00536 SWS_NvM_00537 */
  VAR(Std_ReturnType, AUTOMATIC) returnValue;
  VAR(uint16, AUTOMATIC) indexCnt;
  VAR(uint16, AUTOMATIC) preIndex;
  VAR(uint16, AUTOMATIC) nextIndex;
  returnValue = E_NOT_OK;
  /* @Trace: ECUC_NvM_00028 ECUC_NvM_00504 ECUC_NvM_00539 */
  if(NVM_SIZE_STANDARD_JOB_QUEUE > NvM_StdFreeIndx)
  {
    SchM_Enter_NvM_RAM_STATUS_PROTECTION();
    indexCnt = NvM_StdQueStartPos;
    while(indexCnt != NvM_StdQueEndPos)
    {
      if(NvM_StdQueueBuffer[indexCnt].ddBlock_Idx == blockId)
      {
        break;
      }
      else
      {
        indexCnt = NvM_StdQueueBuffer[indexCnt].ucNextIndex;
      }
    }

    if(NvM_StdQueueBuffer[indexCnt].ddBlock_Idx == blockId)
    {
      returnValue = E_OK;
      NvM_StdFreeIndx++;
      NvM_StdFreeSlotsAvail++;
      nextIndex = NvM_StdQueueBuffer[indexCnt].ucNextIndex;
      preIndex = NvM_StdQueueBuffer[indexCnt].ucPreviousIndex;
      if(indexCnt == NvM_StdQueStartPos)
      {
        NvM_StdQueStartPos = nextIndex;
      }
      else if(indexCnt == NvM_StdQueEndPos)
      {
        NvM_StdQueEndPos = preIndex;
      }
      else
      {
        NVM_UNUSED(indexCnt);
      }
      NvM_StdQueueBuffer[preIndex].ucNextIndex = nextIndex;
      NvM_StdQueueBuffer[nextIndex].ucPreviousIndex = preIndex;
      NvM_StdQueueBuffer[indexCnt].ddBlock_Idx = NVM_ZERO;
    } /* @End of if(NvM_StdQueueBuffer[indexCnt].ddBlock_Idx == blockId) */
    SchM_Exit_NvM_RAM_STATUS_PROTECTION();
  } /* end of if(NVM_ZERO != NvM_StdFreeIndx) */
  return(returnValue);
} /* End of function body */

#endif

/*******************************************************************************
** Function Name        : NvM_StdQueuePosClear                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function performs the  operation of Standard        **
**                        queue position  clear operation                     **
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
** Preconditions        : NA                                                  **
**                                                                            **
** Remarks              : Global Variable(s)     : NvM_StdFreeSlotsAvail      **
**                        Function(s) invoked    :                            **
**                        SchM_Enter_NvM_RAM_STATUS_PROTECTION(),             **
**                        SchM_Exit_NvM_RAM_STATUS_PROTECTION()               **
*******************************************************************************/
/* @Trace: ECUC_NvM_00028 ECUC_NvM_00491 ECUC_NvM_00539 SRS_Mem_00034 */
#if(NVM_API_CONFIG_CLASS_1 != NVM_API_CONFIG_CLASS)
NVM_STATIC FUNC(void, NVM_CODE) NvM_StdQueuePosClear(void)
{
  /* @Trace: ECUC_NvM_00028 ECUC_NvM_00504 ECUC_NvM_00539 SWS_NvM_00162 */
  if(NVM_SIZE_STANDARD_JOB_QUEUE > NvM_StdFreeSlotsAvail)
  {
    SchM_Enter_NvM_RAM_STATUS_PROTECTION();
    NvM_StdFreeSlotsAvail++;
    SchM_Exit_NvM_RAM_STATUS_PROTECTION();
  }
}
#endif

/*******************************************************************************
** Function Name        : NvM_ImmQueuePosClear                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function performs the  operation of Immediate       **
**                        queue position clear operation                      **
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
** Preconditions        : NA                                                  **
**                                                                            **
** Remarks              : Global Variable(s)     : NvM_ImmFreeSlotsAvail      **
**                        Function(s) invoked    :                            **
**                        SchM_Enter_NvM_RAM_STATUS_PROTECTION(),             **
**                        SchM_Exit_NvM_RAM_STATUS_PROTECTION()               **
*******************************************************************************/
/* @Trace: SRS_Mem_00034 */
#if(STD_ON == NVM_JOB_PRIO)
NVM_STATIC FUNC(void, NVM_CODE) NvM_ImmQueuePosClear(void)
{
  /* @Trace: ECUC_NvM_00028 ECUC_NvM_00503 ECUC_NvM_00539 SWS_NvM_00162 */
  if(NVM_SIZE_IMMEDIATE_JOB_QUEUE > NvM_ImmFreeSlotsAvail)
  {
    SchM_Enter_NvM_RAM_STATUS_PROTECTION();
    NvM_ImmFreeSlotsAvail++;
    SchM_Exit_NvM_RAM_STATUS_PROTECTION();
  }
} /* End of function body */
#endif

/*******************************************************************************
** Function Name        : NvM_WriteNvBlockProcess                             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service writes data and CRC from RAM           **
**                        to NV block.                                        **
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
** Preconditions        : NvM should be initialized                           **
**                                                                            **
** Remarks              : Global Variable(s)   : NvM_MirrorBuffer,            **
**                        NvM_MirrorCount, NvM_BlockIdx, NvM_State,           **
**                        NvM_RamAddr, NvM_SubState, NvM_NvmBlkDescTbl,       **
**                        NvM_RetryCount, NvM_RamStatus, NvM_CrcStepCnt,      **
**                        NvM_ReadCRCSID                                      **
**                        Function(s) invoked  : NvM_CompareCrcMechanism(),   **
**                        NvM_CalculateCRCStaticID(), NvM_EndProcessBlock(),  **
**                        SchM_Enter_NvM_RAM_STATUS_PROTECTION(),             **
**                        SchM_Exit_NvM_RAM_STATUS_PROTECTION(),              **
**                        Dem_SetEventStatus()                                **
*******************************************************************************/
/* polyspace-begin CODE-METRICS:VG CODE-METRICS:PATH [Justified:Low] "High risk of code changes: Changes have wide impact" */
NVM_STATIC FUNC(void, NVM_CODE) NvM_WriteNvBlockProcess(void)
{
  /* @Trace: ECUC_NvM_00519 ECUC_NvM_00520 ECUC_NvM_00521 */
  #if(STD_ON == NVM_BLOCK_USE_SYNC_MECHANISM)
    VAR(Std_ReturnType, AUTOMATIC) status;
  #endif
  /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
  /*         ECUC_NvM_00532 */
  #if((STD_ON == NVM_STATIC_ID_CHECK) || (STD_ON == NVM_CRC_SUPPORT))
    VAR(uint16, AUTOMATIC) blkParams;
    VAR(uint8, AUTOMATIC) varCRCSIDIndex;
  #endif
  VAR(uint16, AUTOMATIC) varCnt;
  P2VAR(uint8, AUTOMATIC, NVM_VAR_NOINIT) ptrDataBuffer;
  NvM_DataWordType nvmBufferTmp;
  /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
  #if(STD_ON == NVM_CRC_SUPPORT)
    VAR(uint8, AUTOMATIC) varCrcLength;
  #endif
  /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
  /*         ECUC_NvM_00556 */
  #if((STD_ON == NVM_CRC_SUPPORT) && \
    (STD_ON == NVM_BLOCK_USE_CRC_COMP_MECHANISM))
    VAR(boolean, AUTOMATIC) cmpMatch;
  #endif

  /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
  /*         ECUC_NvM_00532 SWS_NvM_00852 */
  #if((STD_ON == NVM_STATIC_ID_CHECK) || (STD_ON == NVM_CRC_SUPPORT))
    blkParams = NvM_NvmBlkDescTbl->usBlkParams;
    varCRCSIDIndex = (uint8)NVM_ZERO;
  #endif
  /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
  /*         ECUC_NvM_00556 */
  #if((STD_ON == NVM_CRC_SUPPORT) && \
    (STD_ON == NVM_BLOCK_USE_CRC_COMP_MECHANISM))
    cmpMatch = NVM_FALSE;
  #endif
  /* If Explicit mechanism is configured, callback copy data from ram to ram mirror */
  /* @Trace: ECUC_NvM_00519 ECUC_NvM_00520 ECUC_NvM_00521 */
  #if(STD_ON == NVM_BLOCK_USE_SYNC_MECHANISM)
    /* @Trace: SWS_NvM_00515 */
    status = E_OK;
    if((&NvM_MirrorBuffer[0] == NvM_RamAddr) && ((NVM_ONE != NvM_BlockIdx)
      /* @Trace: ECUC_NvM_00028 ECUC_NvM_00116 ECUC_NvM_00491 ECUC_NvM_00539 */
      #if((0 < NVM_TOTAL_NUM_OF_FIRSTINITALL_BLOCKS) && \
        (NVM_API_CONFIG_CLASS_3 == NVM_API_CONFIG_CLASS))
      || (NVM_FIRSTINITALL_SID == NvM_State)
      #endif
      ) 
      /* @Trace: ECUC_NvM_00028 ECUC_NvM_00116 ECUC_NvM_00491 ECUC_NvM_00539 */
      #if((0 < NVM_TOTAL_NUM_OF_FIRSTINITALL_BLOCKS) && \
        (NVM_API_CONFIG_CLASS_3 == NVM_API_CONFIG_CLASS))
      && ((NVM_FIRSTINITALL_SID != NvM_State) || 
      (NULL_PTR == NvM_NvmBlkDescTbl->pRomBlkData)) /* First init all only copy default data to NvBlock */
      #endif
      /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
      #if(STD_ON == NVM_CRC_SUPPORT)
        && (NVM_ZERO == NvM_CrcStepCnt) /* Skip read callback to avoid time */
      #endif
    )
    { /* start block comment 1 */
      /* Invoke callback to copy data from Ram to Ram Mirror */
      /* @Trace: SWS_NvM_00018 SWS_NvM_00515 SWS_NvM_00539 SWS_NvM_00541 */
      /*         SWS_NvM_00705 SWS_NvM_00738 SWS_NvM_00844 SWS_NvM_00906 */
      if(NULL_PTR != NvM_NvmBlkDescTbl->pNvMWriteRamBlockToNvm)
      {
        status = (NvM_NvmBlkDescTbl->pNvMWriteRamBlockToNvm)(
          (void *)(&NvM_MirrorBuffer[0]));
      }
      /* Copy success */  
      /* @Trace: SWS_NvM_00909 */
      if(E_OK != status)
      {
        /* descrease retryCount */
        if(NVM_ZERO != NvM_MirrorCount)
        {
          /* @Trace: SWS_NvM_00579 SWS_NvM_00705 SWS_NvM_00837 SWS_NvM_00840 */
          /*         SWS_NvM_00907 SWS_NvM_00908 */
          NvM_MirrorCount--;
        }
        else
        {
          /* @Trace: ECUC_NvM_00541 ECUC_NvM_00542 ECUC_NvM_00543 ECUC_NvM_00544 */
          /*         ECUC_NvM_00545 ECUC_NvM_00546 ECUC_NvM_00548 ECUC_NvM_00553 */
          #if(STD_ON == NVM_DEMERROR_REPORT)
            /* @Trace: SWS_NvM_00579 SWS_NvM_00592 SWS_NvM_00705 SWS_NvM_00837 */
            /*         SWS_NvM_00865 SWS_NvM_00871 SWS_NvM_00873 */
            (void)Dem_SetEventStatus(NVM_E_REQ_FAILED, DEM_EVENT_STATUS_FAILED);
          #endif
            /* @Trace: SWS_NvM_00579 SWS_NvM_00705 SWS_NvM_00837 */
            NvM_EndProcessBlock(NVM_REQ_NOT_OK);
        }
      }
    } /* end block comment 1 */
    if(E_OK == status)
  #endif
    {
      /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
      /*         ECUC_NvM_00532 */
      #if((STD_ON == NVM_STATIC_ID_CHECK) || \
        (STD_ON == NVM_CRC_SUPPORT))
        if((NVM_CALC_RAM_BLK_CRC == (blkParams & 
          NVM_CALC_RAM_BLK_CRC)) || (NVM_STATIC_BLOCK_ID_CHECK == (
          blkParams & NVM_STATIC_BLOCK_ID_CHECK)))
        {
          /* @Trace: SWS_NvM_00121 SWS_NvM_00180 SWS_NvM_00212 SWS_NvM_00253 */
          /*         SWS_NvM_00334 SWS_NvM_00801 SWS_NvM_00911 */
          NvM_CalculateCRCStaticID();
        }
      #endif
      /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
      #if(STD_ON == NVM_CRC_SUPPORT)
        /* @Trace: SWS_NvM_00212 */
        varCrcLength = NvM_NvmBlkDescTbl->ucCrcLength;
        if(NVM_ZERO == NvM_CrcStepCnt)
      #endif
        {
          /* polyspace-begin RTE:IDP [Justified:Low] "NvM_DataBuffer has the size greater than STATIC_ID + Crc + NvBlock length" */
          /* @Trace: SWS_NvM_00523 */
          ptrDataBuffer = &NvM_DataBuffer[0];
          /* @Trace: ECUC_NvM_00532 */
          #if(STD_ON == NVM_STATIC_ID_CHECK)
            if(NVM_STATIC_BLOCK_ID_CHECK == (blkParams & 
              NVM_STATIC_BLOCK_ID_CHECK))
            {
              for(varCnt = NVM_ZERO; varCnt < NVM_TWO; varCnt++)
              {
                *ptrDataBuffer = NvM_ReadCRCSID[varCRCSIDIndex];
                ptrDataBuffer++;
                varCRCSIDIndex++;
              }
            }
          #endif

          /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
          /*         ECUC_NvM_00556 */
          /* Compare machanism */
          #if((STD_ON == NVM_CRC_SUPPORT) && \
            (STD_ON == NVM_BLOCK_USE_CRC_COMP_MECHANISM)) 
            if((NVM_BLOCK_USE_CRC_COMP_MASK == (blkParams & 
              NVM_BLOCK_USE_CRC_COMP_MASK)) && (NVM_CALC_RAM_BLK_CRC 
              == (blkParams & NVM_CALC_RAM_BLK_CRC)))
            { /* start block comment 2 */
              /* @Trace: SWS_NvM_00854 */
              cmpMatch = NvM_CompareCrcMechanism(varCrcLength, varCRCSIDIndex);
            } /* end block comment 2 */
          #endif

            if((NVM_FIRSTINITALL_SID != NvM_State) && (NVM_ONE == NvM_BlockIdx))
            {
              /* @Trace: SWS_NvM_00812 */
              nvmBufferTmp.u_uint16 = NVM_COMPILED_CONFIG_ID;
              ptrDataBuffer[0] = nvmBufferTmp.u_uint8[0];
              ptrDataBuffer[1] = nvmBufferTmp.u_uint8[1];
              /* @Trace: ECUC_NvM_00028 ECUC_NvM_00492 ECUC_NvM_00539 */
              ptrDataBuffer++;
              ptrDataBuffer++;
              varCnt = NVM_TWO;
            }
            else
            {
              /* @Trace: SWS_NvM_00547 */
              varCnt = NVM_ZERO;
            }
            if(NULL_PTR != NvM_RamAddr)
            {
              for(; varCnt < NvM_NvmBlkDescTbl->usNvBlkDataLength; varCnt++)
              {
                /* @Trace: SWS_NvM_00038 SWS_NvM_00141 SWS_NvM_00410 SWS_NvM_00696 */
                /*         SWS_NvM_00697 SWS_NvM_00794 */
                *ptrDataBuffer = NvM_RamAddr[varCnt];
                ptrDataBuffer++;
              }
            }
          /* 
           * This section - BEGIN: Add crc value to tail of NV block + 
           * Implement crc comparing mechanims
           */
          /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
          #if(STD_ON == NVM_CRC_SUPPORT)
            /* @Trace: SWS_NvM_00212 */
            if(NVM_CALC_RAM_BLK_CRC == (blkParams & NVM_CALC_RAM_BLK_CRC))
            { /* start block comment 3 */
              for(varCnt = NVM_ZERO; varCnt < varCrcLength; varCnt++)
              {
                *ptrDataBuffer = NvM_ReadCRCSID[varCRCSIDIndex];
                ptrDataBuffer++;
                varCRCSIDIndex++;
              }
            } /* end block comment 3 */
          #endif
          /* 
           * This section - END: Add crc value to tail of NV block + 
           * Implement crc comparing mechanims
           */
          /* polyspace-end RTE:IDP */
          /* after prepare data buffer, invoke MemIf_Write to write data */

          /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
          /*         ECUC_NvM_00556 */
          #if((STD_ON == NVM_CRC_SUPPORT) && \
            (STD_ON == NVM_BLOCK_USE_CRC_COMP_MECHANISM)) 
            if((NVM_TRUE == cmpMatch) && (NVM_CHECK_LOSS_OF_REDUNDANCY != 
              (NvM_RamStatus[NvM_BlockIdx] & NVM_CHECK_LOSS_OF_REDUNDANCY)))
            {
              /* @Trace: SWS_NvM_00849 SWS_NvM_00850 SWS_NvM_00853 */
              #if(STD_ON == UPDATE_RAM_STATUS_ENABLE)
                NvM_UpdateRamStateStatus(NVM_VALID_UNCHANGED);
              #endif
              if((NVM_WRITE_BLOCK_ONCE == (blkParams & 
                NVM_WRITE_BLOCK_ONCE)) && (NVM_FIRSTINITALL_SID != NvM_State))
              {
                /* @Trace: SWS_NvM_00849 SWS_NvM_00850 SWS_NvM_00853 */
                SchM_Enter_NvM_RAM_STATUS_PROTECTION();
                NvM_RamStatus[NvM_BlockIdx] |= NVM_WRITE_PROTECT_MASK;
                SchM_Exit_NvM_RAM_STATUS_PROTECTION();
              }
              /* @Trace: SWS_NvM_00849 SWS_NvM_00850 SWS_NvM_00852 SWS_NvM_00853 */
              NvM_EndProcessBlock(NVM_REQ_OK);
            }
            else
          #endif
            {
              /* @Trace: SWS_NvM_00410 */
              NvM_SubState = NVM_PROCESS_WRITE_ACCEPT;
            }
        } /* @End of if(NVM_ZERO == NvM_CrcStepCnt) */
    } /* @End of if(E_OK == status) */
}
/* polyspace-end CODE-METRICS:VG CODE-METRICS:PATH [Justified:Low] "High risk of code changes: Changes have wide impact" */

/*******************************************************************************
** Function Name        : NvM_SubWriteProcessNvBlock                          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service writes data and CRC from RAM           **
**                        to NV block.                                        **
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
** Preconditions        : NvM should be initialized                           **
**                                                                            **
** Remarks              : Global Variable(s)   : NvM_SubState, NvM_ReStatus,  **
**                        NvM_BlkMngmntType, NvM_NvmBlkDescTbl, NvM_RamStatus,**
**                        NvM_RetryCount                                      **
**                        Function(s) invoked  : Dem_SetEventStatus(),        **
**                        SchM_Enter_NvM_RAM_STATUS_PROTECTION(),             **
**                        SchM_Exit_NvM_RAM_STATUS_PROTECTION(),              **
**                        NvM_EndProcessBlock(), NvM_StoreCrcOffset()         **
*******************************************************************************/
NVM_STATIC FUNC(void, NVM_CODE) NvM_SubWriteProcessNvBlock(void)
{
  /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
  /*         ECUC_NvM_00556 */
  #if((STD_ON == NVM_CRC_SUPPORT) && \
    (STD_ON == NVM_BLOCK_USE_CRC_COMP_MECHANISM))
    VAR(uint16, AUTOMATIC) blkParams;
    /* @Trace: SWS_NvM_00143 */
    blkParams = NvM_NvmBlkDescTbl->usBlkParams;
  #endif
  if(NVM_ZERO != NvM_RetryCount)
  {
    /* @Trace: SWS_NvM_00168 SWS_NvM_00213 SWS_NvM_00296 SWS_NvM_00529 */
    /*         SWS_NvM_00804 SWS_NvM_00806 */
    NvM_RetryCount--;
    NvM_SubState = NVM_PROCESS_WRITE_ACCEPT;
  }
  else
  {
    /* Write 1st nv block fail => write 2nd nv block */
    /* @Trace: ECUC_NvM_00541 ECUC_NvM_00542 ECUC_NvM_00543 ECUC_NvM_00544 */
    /*         ECUC_NvM_00545 ECUC_NvM_00546 ECUC_NvM_00548 ECUC_NvM_00553 */
    #if(STD_ON == NVM_DEMERROR_REPORT)
      /* @Trace: SWS_NvM_00592 SWS_NvM_00659 SWS_NvM_00684 SWS_NvM_00685 */
      /*         SWS_NvM_00805 SWS_NvM_00865 SWS_NvM_00871 SWS_NvM_00873 */
      (void)Dem_SetEventStatus(NVM_E_REQ_FAILED, DEM_EVENT_STATUS_FAILED);
    #endif
      if((NVM_BLOCK_REDUNDANT == NvM_BlkMngmntType) &&
        (NVM_RE_CHK_NONE == NvM_ReStatus))
      { /* start block comment 5 */
        /*
         * If the Write to 1st NV block fails when block is of Redundant
         * type, process the 2nd NV block of Redundant block
         */
        /* @Trace: SWS_NvM_00760 */
        NvM_SubState = NVM_PROCESS_WRITE_ACCEPT;
        NvM_ReStatus = NVM_RE_CHKED_ORIGIN;
        /* Reloading Write retires counter */
        NvM_RetryCount = NvM_NvmBlkDescTbl->ucMaxNumOfWriteRetries;
        SchM_Enter_NvM_RAM_STATUS_PROTECTION();
        /* @Trace: SWS_NvM_00852 */
        NvM_RamStatus[NvM_BlockIdx] |= NVM_CHECK_LOSS_OF_REDUNDANCY;
        SchM_Exit_NvM_RAM_STATUS_PROTECTION();
      } /* end block comment 5 */
      else if(NVM_RE_CHKED_COPY == NvM_ReStatus)
      {
        /* @Trace: SWS_NvM_00284 SWS_NvM_00337 SWS_NvM_00809 */
        #if(STD_ON == UPDATE_RAM_STATUS_ENABLE)
          NvM_UpdateRamStateStatus(NVM_VALID_UNCHANGED);
        #endif
        /*
         * If writing of both NV blocks are complete in case of
         * Redundant block, end the write processing
         */
        NvM_EndProcessBlock(NVM_REQ_OK);
        /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
        /*         ECUC_NvM_00556 */
        #if((STD_ON == NVM_CRC_SUPPORT) && \
          (STD_ON == NVM_BLOCK_USE_CRC_COMP_MECHANISM)) 
          if((NVM_BLOCK_USE_CRC_COMP_MASK == (blkParams & 
            NVM_BLOCK_USE_CRC_COMP_MASK)) && (NVM_CALC_RAM_BLK_CRC == 
            (blkParams & NVM_CALC_RAM_BLK_CRC)))
          {
            NvM_StoreCrcOffset();
          }
        #endif
      } /* end of else if(NVM_RE_CHKED_COPY == NvM_ReStatus) */
      else
      {
        /* @Trace: SWS_NvM_00213 SWS_NvM_00683 SWS_NvM_00804 SWS_NvM_00897 */
        /*         SWS_NvM_00925 SWS_NvM_00926 */
        NvM_EndProcessBlock(NVM_REQ_NOT_OK);
      }

  }  /* end else part of if(NVM_ZERO != NvM_RetryCount) */
}

/*******************************************************************************
** Function Name        : NvM_WriteProcessNvBlock                             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service writes data and CRC from RAM           **
**                        to NV block.                                        **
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
** Preconditions        : NvM should be initialized                           **
**                                                                            **
** Remarks              : Global Variable(s)   : NvM_MirrorBuffer, NvM_State, **
**                        NvM_JobResultLowLevel, NvM_SubState, NvM_RamStatus, **
**                        NvM_BlkMngmntType, NvM_ReStatus, NvM_NvmBlkDescTbl, **
**                        NvM_RetryCount, NvM_BackUp, NvM_BlockIdx,           **
**                        NvM_RamAddr, NvM_WriteVerify, NvM_ReadAllRequest,   **
**                        NvM_FirstBlock                                      **
**                        Function(s) invoked  : NvM_StoreCrcOffset(),        **
**                        SchM_Enter_NvM_RAM_STATUS_PROTECTION(),             **
**                        SchM_Exit_NvM_RAM_STATUS_PROTECTION(),              **
**                        NvM_EndProcessBlock(), NvM_SubWriteProcessNvBlock(),**
**                        Dem_SetEventStatus()                                **
*******************************************************************************/
/* polyspace-begin CODE-METRICS:VG CODE-METRIC:LEVEL CODE-METRICS:PATH [Justified:Low] "High risk of code changes: Changes have wide impact" */
NVM_STATIC FUNC(void, NVM_CODE) NvM_WriteProcessNvBlock(void)
{
  VAR(Std_ReturnType, AUTOMATIC) status;
  VAR(uint16, AUTOMATIC) blkParams;

  status = E_OK;
  blkParams = NvM_NvmBlkDescTbl->usBlkParams;
  /* Wait for the MEMIF layer to process the request */
  if(NVM_REQ_PENDING != NvM_JobResultLowLevel)
  {
    /* Check if MEMIF returns the job result as NVM_REQ_OK */
    if(NVM_REQ_OK == NvM_JobResultLowLevel)
    {
      /* @Trace: ECUC_NvM_00534 */
      #if(STD_ON == NVM_WRITE_VERIFICATION)
        if((NVM_WRITE_VERIFICATION_ENABLE == (blkParams & 
          NVM_WRITE_VERIFICATION_ENABLE)) && (NvM_WriteVerify == NVM_ZERO))
        {
          /* @Trace: SWS_NvM_00527 */
          NvM_WriteVerify = NVM_ONE;
          NvM_SubState = NVM_READ_START;
          NvM_State = NVM_READBLOCK_SID;
          NvM_JobResultLowLevel = NVM_REQ_NOT_OK;
          status = E_NOT_OK;
        }
        else
      #endif
        if(NVM_TRUE == NvM_BackUp)
        {
          /* @Trace: SWS_NvM_00246 SWS_NvM_00531 SWS_NvM_00669 */
          SchM_Enter_NvM_RAM_STATUS_PROTECTION();
          NvM_RamStatus[NvM_BlockIdx] &= NVM_CLEAR_LOSS_OF_REDUNDANCY;
          SchM_Exit_NvM_RAM_STATUS_PROTECTION();
        }
        else
        {
          /* @Trace: SWS_NvM_00270 SWS_NvM_00472 SWS_NvM_00760 SWS_NvM_00762 */
          /*         SWS_NvM_00807 SWS_NvM_00934 */
          if((NVM_BLOCK_REDUNDANT == NvM_BlkMngmntType) &&
            (NVM_RE_CHK_NONE == NvM_ReStatus))
          {
            NvM_ReStatus = NVM_RE_CHKED_COPY;
            NvM_RetryCount = NvM_NvmBlkDescTbl->ucMaxNumOfWriteRetries;
            NvM_SubState = NVM_PROCESS_WRITE_ACCEPT;
          }
          else
          { /* start block comment 4 */
            #if(STD_ON == UPDATE_RAM_STATUS_ENABLE)
              NvM_UpdateRamStateStatus(NVM_VALID_UNCHANGED);
            #endif
            if(NVM_RE_CHKED_COPY == NvM_ReStatus)
            {
              SchM_Enter_NvM_RAM_STATUS_PROTECTION();
              NvM_RamStatus[NvM_BlockIdx] &= NVM_CLEAR_LOSS_OF_REDUNDANCY;
              SchM_Exit_NvM_RAM_STATUS_PROTECTION();
            }
            /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
            /*         ECUC_NvM_00556 */
            #if((STD_ON == NVM_CRC_SUPPORT) && \
              (STD_ON == NVM_BLOCK_USE_CRC_COMP_MECHANISM)) 
              if((NVM_BLOCK_USE_CRC_COMP_MASK == (blkParams & 
                NVM_BLOCK_USE_CRC_COMP_MASK)) && (NVM_CALC_RAM_BLK_CRC
                == (blkParams & NVM_CALC_RAM_BLK_CRC)))
              {
                NvM_StoreCrcOffset();
              }
            #endif
            NvM_EndProcessBlock(NVM_REQ_OK);
          } /* end block comment 4 */
          if((NVM_WRITE_BLOCK_ONCE == (blkParams & 
            NVM_WRITE_BLOCK_ONCE)) && (NVM_FIRSTINITALL_SID != NvM_State))
          {
            /* @Trace: SWS_NvM_00328 SWS_NvM_00329 SWS_NvM_00810 SWS_NvM_00932 */
            SchM_Enter_NvM_RAM_STATUS_PROTECTION();
            NvM_RamStatus[NvM_BlockIdx] |= NVM_WRITE_PROTECT_MASK;
            SchM_Exit_NvM_RAM_STATUS_PROTECTION();
          }
        } /* end else part of if(NVM_TRUE == NvM_BackUp) */
    }  /* @End of if(NVM_REQ_OK == NvM_JobResultLowLevel) */
    else
    {
      /*
       * Checks if Write Retry counter is exceeded when write operation
       * fails
       */
      /* @Trace: ECUC_NvM_00541 ECUC_NvM_00542 ECUC_NvM_00543 ECUC_NvM_00544 */
      /*         ECUC_NvM_00545 ECUC_NvM_00546 ECUC_NvM_00548 ECUC_NvM_00553 */
#if(STD_ON == NVM_DEMERROR_REPORT)
      if( 
        (NVM_REQ_NOT_OK == NvM_JobResultLowLevel) 
        && 
        (
          (NVM_FALSE == NvM_BackUp) || 
          (NVM_MULTIBLK_IN_PROGRESS == NvM_ReadAllRequest))
      )
      {
        /* @Trace: SWS_NvM_00835 */
        (void)Dem_SetEventStatus(NVM_E_HARDWARE, DEM_EVENT_STATUS_FAILED);
      }
#endif
      if(NVM_TRUE == NvM_BackUp)
      {
        /* @Trace: ECUC_NvM_00541 ECUC_NvM_00542 ECUC_NvM_00543 ECUC_NvM_00544 */
        /*         ECUC_NvM_00545 ECUC_NvM_00546 ECUC_NvM_00548 ECUC_NvM_00553 */
#if defined(NVM_E_LOSS_OF_REDUNDANCY)
          /* @Trace: SWS_NvM_00531 SWS_NvM_00546 SWS_NvM_00595 SWS_NvM_00868 */
          /*         SWS_NvM_00871 SWS_NvM_00876 */
          (void)Dem_SetEventStatus(
            NVM_E_LOSS_OF_REDUNDANCY, DEM_EVENT_STATUS_FAILED);
#else
          (void)NvM_BackUp;
#endif
      }
      else
      {
        /* @Trace: SWS_NvM_00410 */
        NvM_SubWriteProcessNvBlock();
      } /* end else part of if(NVM_TRUE == NvM_BackUp) */
    }  /* end else part of if(NvM_JobResultLowLevel ==
        * NVM_REQ_OK)
        */
    if((NVM_TRUE == NvM_BackUp) && (E_OK == status))
    {
      /* @Trace: ECUC_NvM_00117 SWS_NvM_00531 */
      #if(0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS)
      if(NVM_MULTIBLK_IN_PROGRESS == NvM_ReadAllRequest)
      {
        NvM_State = NVM_READALL_SID;
      }
      else
      #endif
      {
        NvM_State = NVM_READBLOCK_SID;
      }
      /* @Trace: ECUC_NvM_00519 ECUC_NvM_00520 ECUC_NvM_00521 */
      #if(STD_ON == NVM_BLOCK_USE_SYNC_MECHANISM)
        if((&NvM_MirrorBuffer[0] == NvM_RamAddr) &&
          (NVM_BLOCK_USE_SYNC_MECHANISM_ENABLE == (blkParams & 
          NVM_BLOCK_USE_SYNC_MECHANISM_ENABLE)))
        {
          /* @Trace: SWS_NvM_00198 SWS_NvM_00531 */
          NvM_SubState = NVM_READ_REPEAT;
          #if(STD_ON == UPDATE_RAM_STATUS_ENABLE)
            NvM_UpdateRamStateStatus(NVM_INVALID_UNCHANGED);
          #endif
        }
        else
      #endif
        {
          /* @Trace: SWS_NvM_00206 SWS_NvM_00531 */
          NvM_EndProcessBlock(NVM_REQ_OK);
        }
    } /* @End of if((NVM_TRUE == NvM_BackUp) && (E_OK == status)) */
  } /* end if(NVM_REQ_PENDING != NvM_JobResultLowLevel) */
}
/* polyspace-end CODE-METRICS:VG CODE-METRIC:LEVEL CODE-METRICS:PATH [Justified:Low] "High risk of code changes: Changes have wide impact" */

/*******************************************************************************
** Function Name        : NvM_ProcessWriteVerify                              **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service verify data and CRC from RAM           **
**                        with NV block.                                      **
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
** Preconditions        : NvM should be initialized                           **
**                                                                            **
** Remarks              : Global Variable(s)   : NvM_MirrorBuffer, NvM_State, **
**                        NvM_JobResultLowLevel, NvM_SubState, NvM_RamAddr,   **
**                        NvM_NvmBlkDescTbl, NvM_WriteVerify, NvM_BlockLength,**
**                        NvM_DataBuffer, NvM_WriteAllRequest, NvM_BackUp,    **
**                        NvM_FirstInitAllRequest, NvM_HighPriorityRequest    **
**                        Function(s) invoked  : Dem_SetEventStatus()         **
*******************************************************************************/
/* @Trace: ECUC_NvM_00534 */
#if(STD_ON == NVM_WRITE_VERIFICATION)
/* polyspace-begin CODE-METRIC:VG CODE-METRIC:PATH [Justified:Low] "Conditional Pass : Changes have wide impact" */
NVM_STATIC FUNC(void, NVM_CODE) NvM_ProcessWriteVerify(void)
{
  VAR(uint16, AUTOMATIC) varCRCSIDIndex;
  VAR(uint16, AUTOMATIC) varCnt;
  VAR(boolean, AUTOMATIC) result;
  VAR(uint16, AUTOMATIC) verifyDataSize;
  VAR(uint16, AUTOMATIC) varOffset;
  /* polyspace +1 MISRA-C3:2.2 [Justified:Low] "optimization process by Compiler detected as dead code" */
  CONST(uint32, AUTOMATIC) mirrorBufferSize = (uint32)NVM_MIRROR_BUFFER + (uint32)NVM_CRC_SID_SIZE;

  /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
  /*         ECUC_NvM_00532 */
  #if((STD_ON == NVM_CRC_SUPPORT) || (STD_ON == NVM_STATIC_ID_CHECK))
    VAR(uint16, AUTOMATIC) blkParams;
  #endif
  /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
  #if(STD_ON == NVM_CRC_SUPPORT)
    VAR(uint8, AUTOMATIC) varCrcLength;
  #endif

  /* @Trace: SWS_NvM_00527 */
  result = NVM_TRUE;
  varOffset = NVM_ZERO;
  verifyDataSize = NVM_ZERO;
  /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
  /*         ECUC_NvM_00532 */
  #if((STD_ON == NVM_CRC_SUPPORT) || (STD_ON == NVM_STATIC_ID_CHECK))
    blkParams = NvM_NvmBlkDescTbl->usBlkParams;
  #endif

  varCRCSIDIndex = NVM_ZERO;
  /* @Trace: ECUC_NvM_00532 */
  #if(STD_ON == NVM_STATIC_ID_CHECK)
    if(NVM_STATIC_BLOCK_ID_CHECK == (blkParams & NVM_STATIC_BLOCK_ID_CHECK))
    {
      varCRCSIDIndex = NVM_TWO;
    }
  #endif
  /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
  #if(STD_ON == NVM_CRC_SUPPORT)
    if(NVM_CALC_RAM_BLK_CRC == (blkParams & NVM_CALC_RAM_BLK_CRC))
    { /* start block comment 7 */
      varCrcLength = NvM_NvmBlkDescTbl->ucCrcLength;
      varCRCSIDIndex += varCrcLength;
    } /* end block comment 7 */
  #endif

    if(NVM_REQ_OK == NvM_JobResultLowLevel)
    {
      /* verify data size is always lower or equal NvBlock size in validate rule */
      verifyDataSize = NvM_NvmBlkDescTbl->usWriteVerificationDataSize;
      varOffset = (NvM_WriteVerify - NVM_ONE) * verifyDataSize;
      if(((NvM_BlockLength + varCRCSIDIndex) - varOffset) < verifyDataSize)
      {
        verifyDataSize = (NvM_BlockLength + varCRCSIDIndex) - varOffset;
      }
      /* @Trace: ECUC_NvM_00036 ECUC_NvM_00119 ECUC_NvM_00479 ECUC_NvM_00518 */
      /*         ECUC_NvM_00519 ECUC_NvM_00521 */
      if((((uint32)varOffset + (uint32)verifyDataSize) <= mirrorBufferSize)
        && (NULL_PTR != NvM_DataBuffer))
      {
        verifyDataSize %= (NVM_MIRROR_BUFFER + 1);
        for(varCnt = NVM_ZERO; varCnt < verifyDataSize; varCnt++)
        {
          if(NvM_DataBuffer[varOffset + varCnt] != NvM_MirrorBuffer[varCnt])
          {
            result = NVM_FALSE;
            break;
          }
        }
      }
    } /* @End of if(NVM_REQ_OK == NvM_JobResultLowLevel) */
    else
    {
      result = NVM_FALSE;
    }

    /* @Trace: SWS_NvM_00527 */
    if(NVM_MULTIBLK_IN_PROGRESS == NvM_WriteAllRequest)
    {
      NvM_State = NVM_WRITEALL_SID;
    }
  /* @Trace: ECUC_NvM_00028 ECUC_NvM_00116 ECUC_NvM_00491 ECUC_NvM_00539 */
  #if((0 < NVM_TOTAL_NUM_OF_FIRSTINITALL_BLOCKS) && \
    (NVM_API_CONFIG_CLASS_3 == NVM_API_CONFIG_CLASS))
    else if((NVM_MULTIBLK_IN_PROGRESS == NvM_FirstInitAllRequest)
      #if(STD_ON == NVM_JOB_PRIO)
        && (NVM_FALSE == NvM_HighPriorityRequest)
      #endif
    )
    {
      NvM_State = NVM_FIRSTINITALL_SID;
    }
    else
    {
      NVM_UNUSED(NvM_State);
    }
  #endif

    if(NVM_FALSE == result)
    {
      /* @Trace: ECUC_NvM_00541 ECUC_NvM_00542 ECUC_NvM_00543 ECUC_NvM_00544 */
      /*         ECUC_NvM_00545 ECUC_NvM_00546 ECUC_NvM_00548 ECUC_NvM_00553 */
      /*         SWS_NvM_00528 SWS_NvM_00531 SWS_NvM_00594 SWS_NvM_00867 */
      /*         SWS_NvM_00871 SWS_NvM_00875 */
      #if(STD_ON == NVM_DEMERROR_REPORT)
        if((NVM_FALSE == NvM_BackUp) || 
          (NVM_MULTIBLK_IN_PROGRESS == NvM_ReadAllRequest))
        {
          /* @Trace: SWS_NvM_00446 SWS_NvM_00591 SWS_NvM_00592 SWS_NvM_00593 */
          /*         SWS_NvM_00594 SWS_NvM_00595 SWS_NvM_00723 SWS_NvM_00871 */
          (void)Dem_SetEventStatus(NVM_E_VERIFY_FAILED, 
            DEM_EVENT_STATUS_FAILED);
        }
      #endif
        NvM_SubState = NVM_WRITE_PROCESS_NV_BLOCK;
        NvM_JobResultLowLevel = NVM_REQ_INTEGRITY_FAILED;
    }
    else
    {
      /* @Trace: SWS_NvM_00527 */
      /* End the verify */
      if((varOffset + verifyDataSize) == (NvM_BlockLength + varCRCSIDIndex))
      {
        NvM_SubState = NVM_WRITE_PROCESS_NV_BLOCK;
      }
      else
      /* Continue verify */
      {
        NvM_WriteVerify++;
        NvM_SubState = NVM_READ_START;
        NvM_State = NVM_READBLOCK_SID;
        NvM_JobResultLowLevel = NVM_REQ_NOT_OK;
      }
    } /* end else part of if(NVM_FALSE == result) */

    /* reload GpRamData */
    /* if verify ok or fail, perform reload data to original ram */
    /* @Trace: ECUC_NvM_00519 ECUC_NvM_00520 ECUC_NvM_00521 */
    #if(STD_ON == NVM_BLOCK_USE_SYNC_MECHANISM)
      if((NVM_READBLOCK_SID != NvM_State) && ((NVM_TRUE == NvM_BackUp) && 
        (NvM_RamAddr == &NvM_MirrorBuffer[0])))
      {
        /* if the content of NvM_RamAddr is same as NvM_DataBuffer,
         * do not reload NvM_RamAddr
         */
        if((NVM_ZERO == varCRCSIDIndex) && (NVM_TRUE == result)
          && (NVM_ONE == NvM_WriteVerify))
        {
          NVM_UNUSED(result);
        }
        else
        {
          /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
          /*         SWS_NvM_00531 */
          #if(STD_ON == NVM_CRC_SUPPORT)
            if(NVM_CALC_RAM_BLK_CRC == (blkParams & NVM_CALC_RAM_BLK_CRC))
            { /* start block comment 7 */
              varCRCSIDIndex -= (uint16)varCrcLength;
            } /* end block comment 7 */
          #endif
            /* polyspace-begin RTE:IDP [Justified:Low] "NvM_RamAddr is pointing to NvM_MirrorBuffer and is a valid buffer" */
            if((NVM_TWO >= varCRCSIDIndex) && (NULL_PTR != NvM_DataBuffer))
            {
              for(varCnt = NVM_ZERO; varCnt < NvM_BlockLength; varCnt++)
              {
                NvM_RamAddr[varCnt] = NvM_DataBuffer[varCRCSIDIndex];
                varCRCSIDIndex++;
              }
            }
            /* polyspace-end RTE:IDP */
        }
      }
    #endif
}
/* polyspace-end CODE-METRIC:VG CODE-METRIC:PATH [Justified:Low] "Conditional Pass : Changes have wide impact" */
#endif

/*******************************************************************************
** Function Name        : NvM_ProcessWriteBlock                               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service writes data and CRC from RAM           **
**                        to NV block.                                        **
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
** Preconditions        : NvM should be initialized                           **
**                                                                            **
** Remarks              : Global Variable(s)   : NvM_SubState,                **
**                        NvM_NvmBlkDescTbl, NvM_FirstBlock,                  **
**                        NvM_BackUp, NvM_DataBuffer, NvM_BlockIdx,           **
**                        NvM_JobResultLowLevel, NvM_BlkMngmntType,           **
**                        NvM_RamStatus, NvM_WriteVerify                      **
**                        Function(s) invoked  : NvM_WriteNvBlockProcess(),   **
**                        NvM_CalcBlkNumber(), NvM_ProcessWriteVerify(),      **
**                        NvM_WriteProcessNvBlock(), MemIf_Write()            **
*******************************************************************************/
/* @Trace: SRS_BSW_00339 SRS_LIBS_08535 SRS_Mem_00011 SRS_Mem_00017 */
/*         SRS_Mem_00027 SRS_Mem_00136 SRS_Mem_08000 SRS_Mem_08554 */
/*         SRS_Mem_08556 */
/* polyspace-begin CODE-METRIC:VG CODE-METRIC:LEVEL CODE-METRIC:CALLING [Justified:Low] "Conditional Pass : Changes have wide impact" */
FUNC(void, NVM_CODE) NvM_ProcessWriteBlock(void)
{
  VAR(Std_ReturnType, AUTOMATIC) status;
  VAR(uint8, AUTOMATIC) deviceID;
  VAR(uint16, AUTOMATIC) blkNumber;
  P2VAR(uint16, AUTOMATIC, NVM_VAR_NOINIT) ptrRamStatus;

  if(NULL_PTR != NvM_NvmBlkDescTbl)
  {
    switch (NvM_SubState)
    {
      case NVM_WRITE_NVBLOCK:
      case NVM_PROCESS_WRITE_ACCEPT:
        if (NVM_WRITE_NVBLOCK == NvM_SubState)
        {
          /* @Trace: SWS_NvM_00410 */
          NvM_WriteNvBlockProcess();
        }
        /* polyspace-begin CWE:571 CWE:1071 [Justified:Low] "It depends on user configuration, It is not dead code." */
        /* polyspace +2 MISRA-C3:14.3 [Justified:Low] "if-condition is not always true, the left side of the comparison depends on the configuration.
        * The if-condition can be false if a different configuration is applied" */
        if (NVM_PROCESS_WRITE_ACCEPT == NvM_SubState)
        {
          deviceID = NvM_NvmBlkDescTbl->ucNvramDeviceId;
          /* set up block 1st nv to write */
          if(NVM_BLOCK_REDUNDANT == NvM_BlkMngmntType)
          {
            /* @Trace: SWS_NvM_00531 SWS_NvM_00761 SWS_NvM_00763 SWS_NvM_00808 */
            ptrRamStatus = &NvM_RamStatus[NvM_BlockIdx];
            if((NVM_FIR_REDUNDANT_MASK == (*(ptrRamStatus) & 
              NVM_FIR_REDUNDANT_MASK)) || (NVM_TRUE == NvM_BackUp))
            {
              NvM_FirstBlock = NVM_RE_COPY_FIRST;
            }
          }
          /* @Trace: SWS_NvM_00339 SWS_NvM_00410 SWS_NvM_00465 SWS_NvM_00794 */
          /*         SWS_NvM_00802 */
          blkNumber = NvM_CalcBlkNumber();
          NvM_JobResultLowLevel = NVM_REQ_PENDING;
          if (NVM_ZERO != blkNumber)
          {
            status = MemIf_Write(deviceID, blkNumber, NvM_DataBuffer);
          }
          else
          {
            status = E_NOT_OK;
          }

          if (E_OK != status)
          {
            NvM_JobResultLowLevel = NVM_REQ_INTEGRITY_FAILED;
          }
          else
          {
            /* Writing of data is being processed */
            NVM_UNUSED(status);
          }
          NvM_SubState = NVM_WRITE_PROCESS_NV_BLOCK;
          /* @Trace: ECUC_NvM_00479 ECUC_NvM_00520 ECUC_NvM_00534 */
          #if(STD_ON == NVM_WRITE_VERIFICATION)
            NvM_WriteVerify = NVM_ZERO;
          #endif
        }
        /* polyspace-end CWE:1071 [Justified:Low] "It depends on user configuration, It is not dead code." */
      break;

      case NVM_WRITE_PROCESS_NV_BLOCK:
        /* @Trace: SWS_NvM_00410 */
        NvM_WriteProcessNvBlock();
      break;
      /* @Trace: ECUC_NvM_00534 */
      /* write verification after read data from NV */
      #if(STD_ON == NVM_WRITE_VERIFICATION)
        case NVM_PROCESS_WRITE_VERIFY:
          /* @Trace: SWS_NvM_00527 */
          NvM_ProcessWriteVerify();
        break;
      #endif

      default:
        /* Do nothing */
        break;

    }  /* end switch (NvM_SubState) */
  } /* end of if(NULL_PTR != NvM_NvmBlkDescTbl) */
} /* End of function body */
/* polyspace-end CODE-METRIC:VG CODE-METRIC:LEVEL CODE-METRIC:CALLING [Justified:Low] "Conditional Pass : Changes have wide impact" */

/*******************************************************************************
** Function Name        : NvM_WriteAllProcess                                 **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Processes request to synchronize the contents of RAM**
**                        blocks to their corresponding NV blocks during      **
**                        shutdown.                                           **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : NvM should be initialized                           **
**                                                                            **
** Remarks              : Global Variable(s)  : NvM_WriteAllSubState,         **
**                        NvM_RamStatus, NvM_CancelWriteAllRequest,           **
**                        NvM_SubState, NvM_NotifiedGlobalStatus,             **
**                        NvM_RetryCount, NvM_WriteAllCnt, NvM_SetModeStatus, **
**                        NvM_BlockIdx, NvM_BlkDescTbls, NvM_WriteAllBlocks,  **
**                        NvM_NvmBlkDescTbl, NvM_JobResultLowLevel            **
**                        Function(s) invoked  : NvM_UpdateGlobalVars(),      **
**                        MemIf_SetMode(), BswM_NvM_CurrentBlockMode(),       **
**                        NvM_CalculateCrcOffset()                            **
*******************************************************************************/
/* @Trace: ECUC_NvM_00549 */
#if(0 < NVM_TOTAL_NUM_OF_WRITEALL_BLOCKS)
/* polyspace-begin CODE-METRIC:LEVEL [Justified:Low] "Conditional Pass : Changes have wide impact" */
NVM_STATIC FUNC(void, NVM_CODE) NvM_WriteAllProcess(void)
{
  P2VAR(uint16, AUTOMATIC, NVM_VAR_NOINIT) ptrRamStatus;
  VAR(uint16, AUTOMATIC) writeAllCnt;
  VAR(NvM_BlockIdType, AUTOMATIC) blockIdx;
  VAR(uint16, AUTOMATIC) blkParams;
  VAR(boolean, AUTOMATIC) varFlag;

  if(NVM_TRUE == NvM_CancelWriteAllRequest)
  {
    /* - set all single block that has not yet write from pending to cancel */
    /* @Trace: ECUC_NvM_00549 SWS_NvM_00236 SWS_NvM_00238 */
    for(writeAllCnt = NvM_WriteAllCnt; writeAllCnt <
      NVM_TOTAL_NUM_OF_WRITEALL_BLOCKS; writeAllCnt++)
    {
      /* @Trace: ECUC_NvM_00549 SWS_NvM_00236 SWS_NvM_00238 SWS_NvM_00891 */
      blockIdx = NvM_WriteAllBlocks[writeAllCnt];
      if(NVM_REQ_PENDING == NVM_GET_JOB_RESULT(blockIdx))
      {
        NVM_SET_JOB_RESULT(blockIdx, NVM_REQ_CANCELED);
        /* Inform to BswM */
        NvM_NvmBlkDescTbl = &NvM_BlkDescTbls[blockIdx];
        blkParams = NvM_NvmBlkDescTbl->usBlkParams;
        if(NVM_BSWM_BLOCK_STATUS_INFORMATION == 
          (blkParams & NVM_BSWM_BLOCK_STATUS_INFORMATION))
        {
          BswM_NvM_CurrentBlockMode(blockIdx, NVM_REQ_CANCELED);
        }
      }
    } /* @End of for(writeAllCnt = NvM_WriteAllCnt; ... */

    /* @Trace: SWS_NvM_00019 SWS_NvM_00235 SWS_NvM_00237 SWS_NvM_00238 */
    NvM_NotifiedGlobalStatus = NVM_REQ_CANCELED;

    /* Clear the sub states and the flags */
    NvM_WriteAllSubState = NVM_WRITE_ALL_IDLE;
    NvM_SubState = NVM_SUB_IDLE;

    /*
     * Invoke function (if configured) to put the memory devices back to
     * 'Slow' mode when cancelling the WriteAll request 
     * - note: when NVM_DRV_MODE_SWTCH == STD_ON, NVM will change mode fast 
     * when ReadAll or WriteAll
     */
    /* @Trace: ECUC_NvM_00028 ECUC_NvM_00496 ECUC_NvM_00539 */
    #if(STD_ON == NVM_DRV_MODE_SWITCH)
      /* @Trace: SWS_NvM_00238 SWS_NvM_00446 SWS_NvM_00681 */
      MemIf_SetMode(MEMIF_MODE_SLOW);
      NvM_JobResultLowLevel = NVM_REQ_PENDING;
      NvM_SetModeStatus = NVM_TRUE;
    #endif

  }  /* end if(NVM_TRUE == NvM_CancelWriteAllRequest) */
  /* Continue processing, if processing of all blocks is not complete */
  else
  {
    /* @Trace: ECUC_NvM_00549 */
    if(NVM_TOTAL_NUM_OF_WRITEALL_BLOCKS > NvM_WriteAllCnt)
    {
      do
      {
        /* @Trace: ECUC_NvM_00549 SWS_NvM_00069 SWS_NvM_00143 */
        NvM_BlockIdx = NvM_WriteAllBlocks[NvM_WriteAllCnt];
        NvM_NvmBlkDescTbl = &NvM_BlkDescTbls[NvM_BlockIdx];
        ptrRamStatus = &NvM_RamStatus[NvM_BlockIdx];
        /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
        /*         ECUC_NvM_00556 */
        #if((STD_ON == NVM_CRC_SUPPORT) && \
        (STD_ON == NVM_BLOCK_USE_CRC_COMP_MECHANISM))
          blkParams = NvM_NvmBlkDescTbl->usBlkParams;
        #endif

        if(NVM_REQ_PENDING == (*(ptrRamStatus) & NVM_ERROR_BIT_MASK))
        {
          /* @Trace: SWS_NvM_00018 */
          varFlag = NVM_TRUE;
          /* Load the Retry counter */
          NvM_RetryCount = NvM_NvmBlkDescTbl->ucMaxNumOfWriteRetries;
          NvM_UpdateGlobalVars();
          NvM_SubState = NVM_WRITE_NVBLOCK;
          NvM_WriteAllSubState = NVM_WRITE_ALL_PROCESS;
          /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
          /*         ECUC_NvM_00556 */
          #if((STD_ON == NVM_CRC_SUPPORT) && \
          (STD_ON == NVM_BLOCK_USE_CRC_COMP_MECHANISM)) 
            if((NVM_BLOCK_USE_CRC_COMP_MASK == (blkParams & 
              NVM_BLOCK_USE_CRC_COMP_MASK)) && (NVM_CALC_RAM_BLK_CRC ==
              (blkParams & NVM_CALC_RAM_BLK_CRC)))
            {
              NvM_CalculateCrcOffset(NvM_BlockIdx);
            }
          #endif
        } /* @End of if(NVM_REQ_PENDING == (*(ptrRamStatus) & NVM_ERROR_BIT_MASK)) */
        else
        {
          /* @Trace: SWS_NvM_00549 */
          NvM_WriteAllCnt++;
          varFlag = NVM_FALSE;
        }
      /* @Trace: ECUC_NvM_00549 */
      }while((varFlag == NVM_FALSE) &&
        (NvM_WriteAllCnt < NVM_TOTAL_NUM_OF_WRITEALL_BLOCKS));
    } /* end of if(NVM_TOTAL_NUM_OF_WRITEALL_BLOCKS > NvM_WriteAllCnt) */
    /* @Trace: ECUC_NvM_00549 */
    if(NVM_TOTAL_NUM_OF_WRITEALL_BLOCKS <= NvM_WriteAllCnt)
    {
      /* If processing of all blocks is complete, update the Global status */
      /* @Trace: SWS_NvM_00896 */
      NvM_BlockIdx = NVM_ZERO;

      NvM_NvmBlkDescTbl = &NvM_BlkDescTbls[NVM_ZERO];
      /*
       * Invoke function (if configured) to put the memory devices back to
       * 'Slow' mode after completion of WriteAll request
       */
      NvM_WriteAllSubState = NVM_WRITE_ALL_IDLE;
      /* @Trace: ECUC_NvM_00028 ECUC_NvM_00496 ECUC_NvM_00539 */
      #if(STD_ON == NVM_DRV_MODE_SWITCH)
        /* @Trace: SWS_NvM_00431 */
        MemIf_SetMode(MEMIF_MODE_SLOW);
        NvM_JobResultLowLevel = NVM_REQ_PENDING;
        NvM_SetModeStatus = NVM_TRUE;
      #endif
    } /* end if(NVM_TOTAL_NUM_OF_WRITEALL_BLOCKS <= NvM_WriteAllCnt) */
  } /* end else part of if(NVM_TRUE == NvM_CancelWriteAllRequest) */
}
/* polyspace-end CODE-METRIC:LEVEL [Justified:Low] "Conditional Pass : Changes have wide impact" */
#endif

/*******************************************************************************
** Function Name        : NvM_ProcessWriteAllBlocks                           **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Processes request to synchronize the contents of RAM**
**                        blocks to their corresponding NV blocks during      **
**                        shutdown.                                           **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : NvM should be initialized                           **
**                                                                            **
** Remarks              : Global Variable(s)  : NvM_WriteAllSubState,         **
**                        NvM_RamStatus, NvM_NotWriteAll, NvM_BlkDescTbls,    **
**                        NvM_SubState, NvM_WriteAllCnt, NvM_NvmBlkDescTbl,   **
**                        NvM_WriteAllBlocks, NvM_SetModeStatus,              **
**                        NvM_JobResultLowLevel, NvM_ConfigIdMatch            **
**                        Function(s) invoked  : NvM_WriteAllProcess(),       **
**                        Det_ReportError(), NvM_ProcessWriteBlock(),         **
**                        MemIf_GetStatus(), BswM_NvM_CurrentBlockMode(),     **
**                        BswM_RequestMode()                                  **
*******************************************************************************/
/* @Trace: ECUC_NvM_00549 SRS_Mem_00011 SRS_Mem_08535 SRS_Mem_08540 */
#if(0 < NVM_TOTAL_NUM_OF_WRITEALL_BLOCKS)
/* polyspace-begin CODE-METRICS:VG CODE-METRIC:LEVEL CODE-METRICS:PATH [Justified:Low] "High risk of code changes: Changes have wide impact" */
FUNC(void, NVM_CODE) NvM_ProcessWriteAllBlocks(void)
{
  P2VAR(uint16, AUTOMATIC, NVM_VAR_NOINIT) ptrRamStatus;
  VAR(uint16, AUTOMATIC) writeAllCnt;
  VAR(NvM_BlockIdType, AUTOMATIC) blockIdx;
  VAR(NvM_RequestResultType, AUTOMATIC) result;
  VAR(uint16, AUTOMATIC) blkParams;

  /* @Trace: ECUC_NvM_00028 ECUC_NvM_00496 ECUC_NvM_00539 */
  #if(STD_ON == NVM_DRV_MODE_SWITCH)
  if((NVM_TRUE == NvM_SetModeStatus) && 
    (NVM_REQ_PENDING == NvM_JobResultLowLevel))
  {
    if((MEMIF_BUSY != MemIf_GetStatus(MEMIF_BROADCAST_ID)) && \
      (MEMIF_BUSY_INTERNAL != MemIf_GetStatus(MEMIF_BROADCAST_ID)))
    {
      /* Finish SetMode job */
      /* @Trace: SWS_NvM_00430 SWS_NvM_00431 */
      NvM_JobResultLowLevel = NVM_REQ_OK;
      NvM_SetModeStatus = NVM_FALSE;
    }
  }
  else
  {
    NvM_SetModeStatus = NVM_FALSE;
  }

  if((NVM_TRUE != NvM_SetModeStatus) || 
    (NVM_REQ_PENDING != NvM_JobResultLowLevel))
  #endif
  {
    switch (NvM_WriteAllSubState)
    {
      /* Holds the count of blocks to be processed for WriteAll operation */
      case NVM_WRITE_ALL_INIT:
        BswM_RequestMode((BswM_UserType)NVM_MODULE_ID,
                        (BswM_ModeType)NVM_LOWPOWER_PREVENT);
        NvM_WriteAllCnt = NVM_ZERO;
        /* @Trace: ECUC_NvM_00549 */
        #if(NVM_BLOCKS_NOT_CONFIG_WRITEALL > 0)
        /* @Trace: ECUC_NvM_00549 SWS_NvM_00298 */
        for(writeAllCnt = NVM_ZERO; NVM_BLOCKS_NOT_CONFIG_WRITEALL >
          writeAllCnt; writeAllCnt++)
        {
          /* @Trace: ECUC_NvM_00549 */
          blockIdx = NvM_NotWriteAll[writeAllCnt];

          NVM_SET_JOB_RESULT(blockIdx, NVM_REQ_BLOCK_SKIPPED);

          /* Inform to BswM */
          NvM_NvmBlkDescTbl = &NvM_BlkDescTbls[blockIdx];
          blkParams = NvM_NvmBlkDescTbl->usBlkParams;
          if(NVM_BSWM_BLOCK_STATUS_INFORMATION == 
            (blkParams & NVM_BSWM_BLOCK_STATUS_INFORMATION))
          {
            BswM_NvM_CurrentBlockMode(blockIdx, NVM_REQ_BLOCK_SKIPPED);
          }
        } /* @End of for(writeAllCnt = NVM_ZERO; ... */
        #endif
        /* @Trace: ECUC_NvM_00549 */
        for(writeAllCnt = NVM_ZERO; NVM_TOTAL_NUM_OF_WRITEALL_BLOCKS > 
          writeAllCnt; writeAllCnt++)
        {
          /* @Trace: ECUC_NvM_00549 SWS_NvM_00143 */
          blockIdx = NvM_WriteAllBlocks[writeAllCnt];
          ptrRamStatus = &NvM_RamStatus[blockIdx];
          NvM_NvmBlkDescTbl = &NvM_BlkDescTbls[blockIdx];
          blkParams = NvM_NvmBlkDescTbl->usBlkParams;
          /*Check protection and "valid/modified" in advanced */
          if((NVM_LOCK_RAM_MASK != (*(ptrRamStatus) & NVM_LOCK_RAM_MASK)) &&
            ((NVM_CHECK_LOSS_OF_REDUNDANCY == (*(ptrRamStatus) & 
            NVM_CHECK_LOSS_OF_REDUNDANCY)) || (NVM_WRITE_PROTECT_MASK != 
            (*(ptrRamStatus) & NVM_WRITE_PROTECT_MASK)))
            /* @Trace: ECUC_NvM_00028 ECUC_NvM_00482 ECUC_NvM_00502 ECUC_NvM_00519 */
            /*         ECUC_NvM_00520 ECUC_NvM_00521 ECUC_NvM_00539 ECUC_NvM_00552 */
            #if((STD_ON == NVM_SET_RAM_BLOCK_STATUS_API) && \
              ((STD_ON == NVM_RAM_BLOCK_DATA_ADDRESS) || \
              (STD_ON == NVM_BLOCK_USE_SYNC_MECHANISM)))
              && ((NVM_BLOCK_USE_SETRAMBLOCKSTATUS != 
                (blkParams & NVM_BLOCK_USE_SETRAMBLOCKSTATUS)) ||
                (NVM_VALID_CHANGED == (*(ptrRamStatus) & NVM_RAM_STATUS_MASK)) 
                /* @Trace: ECUC_NvM_00028 ECUC_NvM_00497 ECUC_NvM_00539 */
                #if(STD_ON == NVM_DYNAMIC_CONFIGURATION)
                || ((NVM_ONE == blockIdx) && (NVM_FALSE == NvM_ConfigIdMatch))
                #endif
                )
            #endif
            && ((NVM_ONE != blockIdx)
            #if(STD_ON == NVM_DYNAMIC_CONFIGURATION)
              || (NVM_FALSE == NvM_ConfigIdMatch)
            #endif
            )
            #if(STD_ON == NVM_DATASET_PRESENT)
              && ((NVM_BLOCK_DATASET != NvM_NvmBlkDescTbl->enBlkMngmntType) ||
              (NvM_NvmBlkDescTbl->ucNumOfNvBlks > NvM_RamIndex[blockIdx]))
            #endif
          )
          { /* start block comment 1 */
            /* @Trace: SWS_NvM_00252 SWS_NvM_00344 SWS_NvM_00433 SWS_NvM_00474 */
            /*         SWS_NvM_00549 SWS_NvM_00733 SWS_NvM_00892 SWS_NvM_00956 */
            if((NVM_WRITE_BLOCK_ONCE == (blkParams & NVM_WRITE_BLOCK_ONCE)) && (
              NVM_CHECK_READ_PRIOR != (*(ptrRamStatus) & NVM_CHECK_READ_PRIOR)))
            {
              result = NVM_REQ_BLOCK_SKIPPED;
              /* @Trace: ECUC_NvM_00028 ECUC_NvM_00495 ECUC_NvM_00539 */
              #if(STD_ON == NVM_DEV_ERROR_DETECT)
                (void)Det_ReportError(NVM_MODULE_ID, NVM_INSTANCE_ID, 
                  NVM_WRITEALL_SID, NVM_E_WRITE_ONCE_STATUS_UNKNOWN);
              #endif
            }
            else
            {
              result = NVM_REQ_PENDING;
            }
          } /* end block comment 1 */
          else
          {
            /* @Trace: SWS_NvM_00310 SWS_NvM_00313 SWS_NvM_00432 SWS_NvM_00434 */
            /*         SWS_NvM_00682 SWS_NvM_00750 */
            result = NVM_REQ_BLOCK_SKIPPED;
          }
          /* @Trace: SWS_NvM_00892 */
          NVM_SET_JOB_RESULT(blockIdx, result);
          if(NVM_BSWM_BLOCK_STATUS_INFORMATION == (blkParams & 
            NVM_BSWM_BLOCK_STATUS_INFORMATION))
          {
            BswM_NvM_CurrentBlockMode(blockIdx, result);
          }
        } /* end of for(writeAllCnt = NVM_ZERO; ... */
        /* @Trace: SWS_NvM_00018 */
        NvM_WriteAllSubState = NVM_WRITE_ALL_BLOCK;
      break;

      case NVM_WRITE_ALL_BLOCK:
        /* @Trace: SWS_NvM_00018 */
        NvM_WriteAllProcess();
      break;

      case NVM_WRITE_ALL_PROCESS:
        /* Call the function to copy the RAM data to NV block */
        /* @Trace: SWS_NvM_00018 */
        NvM_ProcessWriteBlock();

        if(NVM_SUB_IDLE == NvM_SubState)
        {
          /*
           * If the processing of the block is complete, increment block index to
           * process the next block
           */
          NvM_WriteAllCnt++;
          NvM_WriteAllSubState = NVM_WRITE_ALL_BLOCK;
        }
      break;

      default:
        /* Do nothing */
        break;

    }  /* end switch (NvM_WriteAllSubState) */
  }
}  /* End of function body */
/* polyspace-end CODE-METRICS:VG CODE-METRIC:LEVEL CODE-METRICS:PATH [Justified:Low] "High risk of code changes: Changes have wide impact" */
#endif

/*******************************************************************************
** Function Name        : NvM_ProcessImmdWrite                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function which performs the immediate          **
**                        write operation                                     **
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
** Preconditions        : NvM should be initialized                           **
**                                                                            **
** Remarks              : Global Variable(s)     : NvM_State, NvM_BlockIdx,   **
**                        NvM_RetryCount, NvM_SubState, NvM_NvmBlkDescTbl,    **
**                        Function(s) invoked    : NvM_CalculateCrcOffset(),  **
**                        NvM_ProcessWriteBlock()                             **
*******************************************************************************/
/* @Trace: ECUC_NvM_00028 ECUC_NvM_00491 ECUC_NvM_00498 ECUC_NvM_00539 */
#if((NVM_API_CONFIG_CLASS_1 != NVM_API_CONFIG_CLASS) && \
    (STD_ON == NVM_JOB_PRIORITIZATION) && (STD_ON == NVM_IMM_JOB_PRIORITY))
NVM_STATIC FUNC(void, NVM_CODE) NvM_ProcessImmdWrite(void)
{
  /* @Trace: SWS_NvM_00303 */
  if((NULL_PTR != NvM_NvmBlkDescTbl) && 
    (NVM_TOTAL_NUM_OF_NVRAM_BLOCKS > NvM_BlockIdx))
  { /* start block comment 1 */
    if(NVM_IMMD_WRITE_PENDING == NvM_State)
    {
      NvM_State = NVM_WRITEBLOCK_SID;
    }
    else
    {
      NvM_State = NVM_WRITEPRAMBLOCK_SID;
    }

    NvM_RetryCount = NvM_NvmBlkDescTbl->ucMaxNumOfWriteRetries;
    NvM_SubState = NVM_WRITE_NVBLOCK;
    /* @Trace: ECUC_NvM_00036 ECUC_NvM_00061 ECUC_NvM_00119 ECUC_NvM_00476 */
    /*         ECUC_NvM_00556 */
    #if((STD_ON == NVM_CRC_SUPPORT) && \
      (STD_ON == NVM_BLOCK_USE_CRC_COMP_MECHANISM)) 
      if((NVM_BLOCK_USE_CRC_COMP_MASK == (NvM_NvmBlkDescTbl->usBlkParams & 
        NVM_BLOCK_USE_CRC_COMP_MASK)) && (NVM_CALC_RAM_BLK_CRC == 
        (NvM_NvmBlkDescTbl->usBlkParams & NVM_CALC_RAM_BLK_CRC)))
      {
        NvM_CalculateCrcOffset(NvM_BlockIdx);
      }
    #endif
    #if(STD_ON == UPDATE_RAM_STATUS_ENABLE)
      NvM_UpdateRamStateStatus(NVM_VALID_CHANGED);
    #endif
      NvM_ProcessWriteBlock();
  } /* end block comment 1 */
} /* end of function body */
#endif

#endif /* end #if((NVM_API_CONFIG_CLASS_1 != NVM_API_CONFIG_CLASS) || \
  (0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS) || \
  (0 < NVM_TOTAL_NUM_OF_WRITEALL_BLOCKS)) */

/*******************************************************************************
** Function Name        : NvM_ValidateAllProcess                              **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This is NVRAM Manager internal function.            **
**                        This function checks and loads the RAM contents     **
**                        and reports the Global error/status                 **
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
** Preconditions        : NvM should be initialized                           **
**                                                                            **
** Remarks              : Global Variable(s)     : NvM_ValidateAllCnt,        **
**                        NvM_BlockIdx, NvM_NvmBlkDescTbl, NvM_MirrorBuffer,  **
**                        NvM_BlkDescTbls, NvM_ValidateAllBlocks, NvM_State,  **
**                        NvM_NotifiedGlobalStatus, NvM_MirrorCount,          **
**                        NvM_ValidateAllState, NvM_ValidateAllRequest        **
**                                                                            **
**                        Function(s) invoked    : Dem_SetEventStatus(),      **
**                        BswM_NvM_CurrentBlockMode(),                        **
**                        BswM_NvM_CurrentJobMode, NVM_MULTI_BLOCK_CBK(),     **
*******************************************************************************/
/* @Trace: ECUC_NvM_00028 ECUC_NvM_00491 ECUC_NvM_00539 ECUC_NvM_00557 */
#if((0 < NVM_TOTAL_NUM_OF_VALIDATEALL_BLOCKS) && \
  (NVM_API_CONFIG_CLASS_1 != NVM_API_CONFIG_CLASS))
/* polyspace-begin CODE-METRIC:VG CODE-METRIC:LEVEL [Justified:Low] "Conditional Pass : Changes have wide impact" */
NVM_STATIC FUNC(void, NVM_CODE) NvM_ValidateAllProcess(void)
{
  /* @Trace: ECUC_NvM_00519 ECUC_NvM_00520 ECUC_NvM_00521 */
  #if(STD_ON == NVM_BLOCK_USE_SYNC_MECHANISM)
    VAR(Std_ReturnType, AUTOMATIC) returnValue;
    VAR(boolean, AUTOMATIC) isFail;
    /* @Trace: SWS_NvM_00862 */
    returnValue = E_OK;
    isFail = NVM_FALSE;
  #endif
  /* @Trace: ECUC_NvM_00557 */
  if(NVM_TOTAL_NUM_OF_VALIDATEALL_BLOCKS > NvM_ValidateAllCnt)
  {
    /* @Trace: ECUC_NvM_00557 SWS_NvM_00069 SWS_NvM_00143 */
    NvM_BlockIdx = NvM_ValidateAllBlocks[NvM_ValidateAllCnt];
    NvM_NvmBlkDescTbl = &NvM_BlkDescTbls[NvM_BlockIdx];
    if(NVM_REQ_PENDING == NVM_GET_JOB_RESULT(NvM_BlockIdx))
    {
      /* @Trace: ECUC_NvM_00519 ECUC_NvM_00520 ECUC_NvM_00521 */
      #if(STD_ON == NVM_BLOCK_USE_SYNC_MECHANISM)
        if(NVM_BLOCK_USE_SYNC_MECHANISM_ENABLE == (
          NvM_NvmBlkDescTbl->usBlkParams & NVM_BLOCK_USE_SYNC_MECHANISM_ENABLE))
        { /* start block comment 1 */
          /* @Trace: SWS_NvM_00860 */
          if(NULL_PTR !=  NvM_NvmBlkDescTbl->pNvMWriteRamBlockToNvm)
          {
            returnValue = (NvM_NvmBlkDescTbl->pNvMWriteRamBlockToNvm)
              ((void *)(&NvM_MirrorBuffer[0]));
          }

          if(E_OK == returnValue)
          {
            /* @Trace: ECUC_NvM_00028 ECUC_NvM_00518 ECUC_NvM_00539 SWS_NvM_00579 */
            NvM_MirrorCount = NVM_REPEAT_MIRROR_OPERATIONS;
          }
          else
          {
            /* @Trace: SWS_NvM_00592 SWS_NvM_00865 SWS_NvM_00871 SWS_NvM_00873 */
            if(NVM_ZERO != NvM_MirrorCount)
            {
              NvM_MirrorCount--;
            }
            else
            {
              /* @Trace: ECUC_NvM_00541 ECUC_NvM_00542 ECUC_NvM_00543 ECUC_NvM_00544 */
              /*         ECUC_NvM_00545 ECUC_NvM_00546 ECUC_NvM_00548 ECUC_NvM_00553 */
              #if(STD_ON == NVM_DEMERROR_REPORT)
                (void)Dem_SetEventStatus(NVM_E_REQ_FAILED, 
                  DEM_EVENT_STATUS_FAILED);
              #endif
                isFail = NVM_TRUE;
            }
          }
        } /* end block comment 1 */
      #else
        NVM_UNUSED(NvM_BlockIdx);
      #endif
    } /* end of if(NVM_REQ_PENDING == NVM_GET_JOB_RESULT(NvM_BlockIdx)) */
    /* @Trace: ECUC_NvM_00519 ECUC_NvM_00520 ECUC_NvM_00521 */
    #if(STD_ON == NVM_BLOCK_USE_SYNC_MECHANISM)
      if((NVM_BLOCK_USE_SYNC_MECHANISM_ENABLE == (NvM_NvmBlkDescTbl->usBlkParams 
        & NVM_BLOCK_USE_SYNC_MECHANISM_ENABLE)) && (NVM_TRUE == isFail))
      {
        /* @Trace: ECUC_NvM_00028 ECUC_NvM_00518 ECUC_NvM_00539 SWS_NvM_00579 */
        NvM_MirrorCount = NVM_REPEAT_MIRROR_OPERATIONS;
        NVM_SET_JOB_RESULT(NvM_BlockIdx, NVM_REQ_NOT_OK);
        /* @Trace: SWS_NvM_00746 */
        if(NVM_BSWM_BLOCK_STATUS_INFORMATION == (
          NvM_NvmBlkDescTbl->usBlkParams & NVM_BSWM_BLOCK_STATUS_INFORMATION))
        {
          BswM_NvM_CurrentBlockMode(NvM_BlockIdx, NVM_REQ_NOT_OK);
        }
        NvM_ValidateAllCnt++;
        NvM_NotifiedGlobalStatus = NVM_REQ_NOT_OK;
      }
      else if(E_OK == returnValue)
    #endif
      {
        /* @Trace: SWS_NvM_00862 */
        NvM_ValidateAllCnt++;
        NVM_SET_JOB_RESULT(NvM_BlockIdx, NVM_REQ_OK);
        if(NVM_BSWM_BLOCK_STATUS_INFORMATION == (
          NvM_NvmBlkDescTbl->usBlkParams & NVM_BSWM_BLOCK_STATUS_INFORMATION))
        {
          BswM_NvM_CurrentBlockMode(NvM_BlockIdx, NVM_REQ_OK);
        }
      }
    /* @Trace: ECUC_NvM_00519 ECUC_NvM_00520 ECUC_NvM_00521 */
    #if(STD_ON == NVM_BLOCK_USE_SYNC_MECHANISM)
      else
      {
        NVM_UNUSED(returnValue);
      }
    #endif
  } /* end of if(NVM_TOTAL_NUM_OF_VALIDATEALL_BLOCKS > NvM_ValidateAllCnt) */
  else
  {
    /* If processing of all blocks is complete, update the Global status */
    /* @Trace: SWS_NvM_00393 */
    NvM_BlockIdx = NVM_ZERO;
    NvM_NvmBlkDescTbl = &NvM_BlkDescTbls[NVM_ZERO];
    /* Update the Global status */
    NVM_SET_JOB_RESULT(NVM_RESERVED_BLOCK_ID, NvM_NotifiedGlobalStatus);
    /* @Trace: ECUC_NvM_00028 ECUC_NvM_00539 ECUC_NvM_00550 SWS_NvM_00179 */
    /*         SWS_NvM_00889 SWS_NvM_00950 */
    #if(STD_ON == NVM_BSWM_MULTI_BLOCK_JOB_STATUS_INFORMATION)
      (void)BswM_NvM_CurrentJobMode(NVM_VALIDATE_ALL, NvM_NotifiedGlobalStatus);
    /* @Trace: ECUC_NvM_00028 ECUC_NvM_00500 ECUC_NvM_00539 */
    #elif(STD_ON == NVM_MULTIBLKCBK_ENABLE)
      (void)NVM_MULTI_BLOCK_CBK(NVM_VALIDATE_ALL, NvM_NotifiedGlobalStatus);
    #endif
      /* @Trace: SWS_NvM_00855 */
      NvM_ValidateAllState = NVM_VALIDATEALL_IDLE;
      NvM_State = NVM_IDLE;
      NvM_ValidateAllRequest = NVM_MULTIBLK_UNREQUESTED;
  } /* end else (NVM_TOTAL_NUM_OF_NVRAM_BLOCKS > NvM_BlockIdx) */
}
/* polyspace-end CODE-METRIC:VG CODE-METRIC:LEVEL [Justified:Low] "Conditional Pass : Changes have wide impact" */
#endif

/*******************************************************************************
** Function Name        : NvM_ProcessValidateAllBlocks                        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This is NVRAM Manager internal function.            **
**                        This function checks and loads the RAM contents     **
**                        and reports the Global error/status                 **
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
** Preconditions        : NvM should be initialized                           **
**                                                                            **
** Remarks              : Global Variable(s)     : NvM_ValidateAllState,      **
**                        NvM_NvmBlkDescTbl, NvM_ValidateAllBlocks,           **
**                        NvM_BlkDescTbls, NvM_MirrorCount,                   **
**                        NvM_ValidateAllCnt                                  **
**                                                                            **
**                        Function(s) invoked    : NvM_ValidateAllProcess()   **
*******************************************************************************/
/* @Trace: ECUC_NvM_00028 ECUC_NvM_00491 ECUC_NvM_00539 ECUC_NvM_00557 */
/*         SRS_Mem_00137 */
#if((0 < NVM_TOTAL_NUM_OF_VALIDATEALL_BLOCKS) && \
  (NVM_API_CONFIG_CLASS_1 != NVM_API_CONFIG_CLASS))
FUNC(void, NVM_CODE) NvM_ProcessValidateAllBlocks(void)
{
  VAR(uint16, AUTOMATIC) indexCnt;

  switch (NvM_ValidateAllState)
  {
    case NVM_VALIDATEALL_INIT:
      /* @Trace: ECUC_NvM_00557 */
      for(indexCnt = NVM_ZERO; indexCnt < NVM_TOTAL_NUM_OF_VALIDATEALL_BLOCKS;
        indexCnt++)
      {
        /* @Trace: ECUC_NvM_00557 SWS_NvM_00861 SWS_NvM_00892 */
        NvM_NvmBlkDescTbl = &NvM_BlkDescTbls[NvM_ValidateAllBlocks[indexCnt]];
        NVM_SET_JOB_RESULT(NvM_ValidateAllBlocks[indexCnt], NVM_REQ_PENDING);
        if(NVM_BSWM_BLOCK_STATUS_INFORMATION == (
          NvM_NvmBlkDescTbl->usBlkParams & NVM_BSWM_BLOCK_STATUS_INFORMATION))
        {
          BswM_NvM_CurrentBlockMode
            (NvM_ValidateAllBlocks[indexCnt], NVM_REQ_PENDING);
        }
      }
        /* @Trace: ECUC_NvM_00519 ECUC_NvM_00520 ECUC_NvM_00521 SWS_NvM_00862 */
      #if(STD_ON == NVM_BLOCK_USE_SYNC_MECHANISM)
        /* @Trace: ECUC_NvM_00028 ECUC_NvM_00518 ECUC_NvM_00539 */
        NvM_MirrorCount = NVM_REPEAT_MIRROR_OPERATIONS;
      #endif
        NvM_ValidateAllState = NVM_VALIDATEALL_PROCESS;
        NvM_ValidateAllCnt = NVM_ZERO;
    break;

    case NVM_VALIDATEALL_PROCESS:
      /* @Trace: SWS_NvM_00860 SWS_NvM_00862 */
      NvM_ValidateAllProcess();
    break;

    default:
      /* Do nothing */
      break;

  }  /* end switch (NvM_ValidateAllState) */

} /* End of function body */
#endif

/*******************************************************************************
** Function Name        : NvM_MainFunctionMultiProcess                        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function which performs the immediate          **
**                        write operation                                     **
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
** Preconditions        : NvM should be initialized                           **
**                                                                            **
** Remarks              : Global Variable(s)    : NvM_State, NvM_SubState,    **
**                        NvM_ReadAllRequest, NvM_WriteAllRequest,            **
**                        NvM_FirstInitAllRequest, NvM_ValidateAllRequest     **
**                        NvM_JobResultLowLevel, NvM_NotifiedGlobalStatus,    **
**                        NvM_ReadAllState, NvM_WriteAllSubState,             **
**                        NvM_SetModeStatus, NvM_ValidateAllState,            **
**                        NvM_FirstInitAllState, NvM_PMCount                  **
**                        Function(s) invoked   : NvM_ProcessWriteAllBlocks(),**
**                        NvM_ProcessReadAllBlocks(), NvM_ScanQueue(),        **
**                        BswM_NvM_CurrentJobMode(), MemIf_SetMode(),         **
**                        SchM_Enter_NvM_RAM_STATUS_PROTECTION(),             **
**                        SchM_Exit_NvM_RAM_STATUS_PROTECTION(),              **
**                        NVM_MULTI_BLOCK_CBK(), BswM_RequestMode(),          **
**                        NvM_ProcessValidateAllBlocks(),                     **
**                        NvM_ProcessFirstInitAllBlocks()                     **
*******************************************************************************/
/* polyspace-begin CODE-METRIC:LEVEL CODE-METRIC:CALLS [Justified:Low] "Conditional Pass : Changes have wide impact" */
FUNC(void, NVM_CODE) NvM_MainFunctionMultiProcess(void)
{
  switch (NvM_State)
  {
    case NVM_IDLE:
      /*
       * The queue implementations are available only for API
       * Configuration Class 2 and 3
       */
      /* @Trace: ECUC_NvM_00028 ECUC_NvM_00491 ECUC_NvM_00539 */
      #if(NVM_API_CONFIG_CLASS_1 != NVM_API_CONFIG_CLASS)
      /* Scan the standard priority queue */
        if(NVM_FALSE == NvM_ScanQueue())
      #endif
        { /* Start of Block comment-2 */
          /*
           * If none of the queued requests are in progress and ReadAll
           * is requested
           */
          if(NVM_MULTIBLK_REQUESTED == NvM_ReadAllRequest)
          {
            /* @Trace: ECUC_NvM_00117 */
            #if(0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS)
              /* @Trace: SWS_NvM_00243 SWS_NvM_00426 */
              NvM_State = NVM_READALL_SID;
              NvM_ReadAllRequest = NVM_MULTIBLK_IN_PROGRESS;

              /* MemIf_SetMode function to be invoked with fast mode before
               * the start of the read activity
               */
              /* @Trace: ECUC_NvM_00028 ECUC_NvM_00496 ECUC_NvM_00539 */
              #if(STD_ON == NVM_DRV_MODE_SWITCH)
                /* @Trace: SWS_NvM_00446 */
                MemIf_SetMode(MEMIF_MODE_FAST);
                NvM_JobResultLowLevel = NVM_REQ_PENDING;
                NvM_SetModeStatus = NVM_TRUE;
              #endif
                /* @Trace: SWS_NvM_00243 SWS_NvM_00895 */
                NvM_NotifiedGlobalStatus = NVM_REQ_OK;
                NvM_ReadAllState = NVM_READALL_INIT;
                NvM_ProcessReadAllBlocks();
            #else
              /* @Trace: ECUC_NvM_00028 ECUC_NvM_00539 ECUC_NvM_00550 SWS_NvM_00243 */
              NVM_SET_JOB_RESULT(NVM_RESERVED_BLOCK_ID, NVM_REQ_OK);
              #if(STD_ON == NVM_BSWM_MULTI_BLOCK_JOB_STATUS_INFORMATION)
                /* @Trace: SWS_NvM_00701 SWS_NvM_00889 */
                (void)BswM_NvM_CurrentJobMode(NVM_READ_ALL, NVM_REQ_OK);
              /* @Trace: ECUC_NvM_00028 ECUC_NvM_00500 ECUC_NvM_00539 */
              #elif(STD_ON == NVM_MULTIBLKCBK_ENABLE)
                /* @Trace: ECUC_NvM_00028 ECUC_NvM_00500 ECUC_NvM_00539 SWS_NvM_00179 */
                /*         SWS_NvM_00701 SWS_NvM_00950 */
                (void)NVM_MULTI_BLOCK_CBK(NVM_READ_ALL, NvM_NotifiedGlobalStatus);
              #endif
                /* Clear the main state and flags */
                /* Update the ReadAll request flag */
                /* @Trace: SWS_NvM_00243 */
                NvM_ReadAllRequest = NVM_MULTIBLK_UNREQUESTED;
            #endif
          } /* End of if(NVM_MULTIBLK_REQUESTED == NvM_ReadAllRequest) */
          /*
           * If none of the queued requests are in progress and WriteAll
           * is requested
           */
          else if(NVM_MULTIBLK_REQUESTED == NvM_WriteAllRequest)
          {
            /* Update the Write and WriteAll sub states */
            /* @Trace: SWS_NvM_00254 SWS_NvM_00896 */
            NvM_State = NVM_WRITEALL_SID;
            NvM_WriteAllRequest = NVM_MULTIBLK_IN_PROGRESS;
            /* @Trace: ECUC_NvM_00549 */
            #if(0 < NVM_TOTAL_NUM_OF_WRITEALL_BLOCKS)
              /* @Trace: SWS_NvM_00254 SWS_NvM_00430 */
              NvM_NotifiedGlobalStatus = NVM_REQ_OK;
              NvM_WriteAllSubState = NVM_WRITE_ALL_INIT;
              /* Update the global error status */
              /* @Trace: ECUC_NvM_00028 ECUC_NvM_00496 ECUC_NvM_00539 */
              #if(STD_ON == NVM_DRV_MODE_SWITCH)
                MemIf_SetMode(MEMIF_MODE_FAST);
                NvM_JobResultLowLevel = NVM_REQ_PENDING;
                NvM_SetModeStatus = NVM_TRUE;
              #endif
                NvM_ProcessWriteAllBlocks();
            #else
              /* @Trace: SWS_NvM_00254 */
              NvM_NotifiedGlobalStatus = NVM_REQ_OK;
              NvM_WriteAllSubState = NVM_WRITE_ALL_IDLE;
            #endif
          } /* End of else if(NVM_MULTIBLK_REQUESTED == NvM_WriteAllRequest) */
          /* @Trace: ECUC_NvM_00028 ECUC_NvM_00491 ECUC_NvM_00539 */
          #if(NVM_API_CONFIG_CLASS_1 != NVM_API_CONFIG_CLASS)
            else if(NVM_MULTIBLK_REQUESTED == NvM_ValidateAllRequest)
            {
              /* @Trace: SWS_NvM_00858 */
              NvM_State = NVM_VALIDATEALL_SID;

              /* Update the global error status */
              NvM_NotifiedGlobalStatus = NVM_REQ_OK;

              NvM_ValidateAllRequest = NVM_MULTIBLK_IN_PROGRESS;
              /* @Trace: ECUC_NvM_00557 */
              #if(0 < NVM_TOTAL_NUM_OF_VALIDATEALL_BLOCKS)
                /* @Trace: SWS_NvM_00858 */
                NvM_ValidateAllState = NVM_VALIDATEALL_INIT;
                NvM_ProcessValidateAllBlocks();
              #else
                /* @Trace: SWS_NvM_00858 */
                NVM_SET_JOB_RESULT(NVM_RESERVED_BLOCK_ID, NVM_REQ_OK);
                /* @Trace: ECUC_NvM_00028 ECUC_NvM_00539 ECUC_NvM_00550 SWS_NvM_00179 */
                /*         SWS_NvM_00858 SWS_NvM_00889 SWS_NvM_00950 */
                #if(STD_ON == NVM_BSWM_MULTI_BLOCK_JOB_STATUS_INFORMATION)
                  (void)BswM_NvM_CurrentJobMode(NVM_VALIDATE_ALL, NVM_REQ_OK);
                /* @Trace: ECUC_NvM_00028 ECUC_NvM_00500 ECUC_NvM_00539 */
                #elif(STD_ON == NVM_MULTIBLKCBK_ENABLE)
                  (void)NVM_MULTI_BLOCK_CBK(NVM_VALIDATE_ALL, 
                    NvM_NotifiedGlobalStatus);
                #endif
                  NvM_State = NVM_IDLE;
                  NvM_ValidateAllRequest = NVM_MULTIBLK_UNREQUESTED;
              #endif
            } /* End of else if(NVM_MULTIBLK_REQUESTED == NvM_ValidateAllRequest) */
          #endif
          /* @Trace: ECUC_NvM_00028 ECUC_NvM_00491 ECUC_NvM_00539 */
          #if(NVM_API_CONFIG_CLASS_3 == NVM_API_CONFIG_CLASS)
            else if(NVM_MULTIBLK_REQUESTED == NvM_FirstInitAllRequest)
            {
              /* Update the FirstInitAll sub states */
              /* @Trace: ECUC_NvM_00116 */
              #if(0 < NVM_TOTAL_NUM_OF_FIRSTINITALL_BLOCKS)
                /* @Trace: SWS_NvM_00936 */
                NvM_State = NVM_FIRSTINITALL_SID;
                NvM_NotifiedGlobalStatus = NVM_REQ_OK;
                NvM_FirstInitAllRequest = NVM_MULTIBLK_IN_PROGRESS;
                NvM_FirstInitAllState = NVM_FIRSTINITALL_INIT;
                NvM_ProcessFirstInitAllBlocks();
              #else
                /* @Trace: SWS_NvM_00936 */
                /* Clear main state and flag */
                NvM_State = NVM_IDLE;
                NvM_SubState = NVM_SUB_IDLE;
                NVM_SET_JOB_RESULT(NVM_RESERVED_BLOCK_ID, NVM_REQ_OK);
                /* @Trace: ECUC_NvM_00028 ECUC_NvM_00539 ECUC_NvM_00550 SWS_NvM_00179 */
                /*         SWS_NvM_00889 SWS_NvM_00936 SWS_NvM_00950 */
                #if(STD_ON == NVM_BSWM_MULTI_BLOCK_JOB_STATUS_INFORMATION)
                  (void)BswM_NvM_CurrentJobMode(NVM_FIRST_INIT_ALL, NVM_REQ_OK);
                /* @Trace: ECUC_NvM_00028 ECUC_NvM_00500 ECUC_NvM_00539 */
                #elif(STD_ON == NVM_MULTIBLKCBK_ENABLE)
                  (void)NVM_MULTI_BLOCK_CBK(NVM_FIRST_INIT_ALL, NVM_REQ_OK);
                #endif
                /* Update the firstinitall request flag */
                  NvM_FirstInitAllRequest = NVM_MULTIBLK_UNREQUESTED;
              #endif
            } /* End of else if(NVM_MULTIBLK_REQUESTED == NvM_FirstInitAllRequest) */
          #endif
            else
            {
              /* @Trace: SWS_NvM_00349 */
              SchM_Enter_NvM_RAM_STATUS_PROTECTION();
              if (NVM_ZERO == NvM_PMCount)
              {
                SchM_Exit_NvM_RAM_STATUS_PROTECTION();
                BswM_RequestMode((BswM_UserType)NVM_MODULE_ID,
                              (BswM_ModeType)NVM_LOWPOWER_ALLOW);
              }
              else
              {
                SchM_Exit_NvM_RAM_STATUS_PROTECTION();
              }
            }
        }
    break;
    /* @Trace: ECUC_NvM_00028 ECUC_NvM_00491 ECUC_NvM_00539 ECUC_NvM_00557 */
    #if((0 < NVM_TOTAL_NUM_OF_VALIDATEALL_BLOCKS) && \
    (NVM_API_CONFIG_CLASS_1 != NVM_API_CONFIG_CLASS))
      case NVM_VALIDATEALL_SID :
        /* @Trace: SWS_NvM_00256 */
        NvM_ProcessValidateAllBlocks();
      break;
    #endif
    /* @Trace: ECUC_NvM_00028 ECUC_NvM_00116 ECUC_NvM_00491 ECUC_NvM_00539 */
    #if((0 < NVM_TOTAL_NUM_OF_FIRSTINITALL_BLOCKS) && \
      (NVM_API_CONFIG_CLASS_3 == NVM_API_CONFIG_CLASS))
      case NVM_FIRSTINITALL_SID :
        /* @Trace: SWS_NvM_00256 */
        NvM_ProcessFirstInitAllBlocks();
      break;
    #endif
    /* @Trace: ECUC_NvM_00117 */
    #if(0 < NVM_TOTAL_NUM_OF_READALL_BLOCKS)
      case NVM_READALL_SID :
        /* @Trace: SWS_NvM_00256 */
        NvM_ProcessReadAllBlocks();
      break;
    #endif

    /* polyspace-begin RTE:UNR [Justified:Low] " Default case to avoid misra and warning" */
    default: 
      /* Do nothing */
    break;
    /* polyspace-end RTE:UNR */
  }
}
/* polyspace-end CODE-METRIC:LEVEL CODE-METRIC:CALLS [Justified:Low] "Conditional Pass : Changes have wide impact" */

/*******************************************************************************
** Function Name        : NvM_MainFunctionProcessImmediate                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function which performs the immediate          **
**                        write operation                                     **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : jobSwitch                                           **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : processImm                                          **
**                                                                            **
** Preconditions        : NvM should be initialized                           **
**                                                                            **
** Remarks              : Global Variable(s)     : NvM_State, NvM_BlkDescTbls,**
**                        NvM_HighPriorityRequest, NvM_JobResultLowLevel,     **
**                        NvM_NvmBlkDescTbl, NvM_WriteAllRequest,             **
**                        NvM_ReadAllRequest, NvM_BlockIdx, NvM_RamAddr,      **
**                        NvM_MirrorBuffer                                    **
**                        Function(s) invoked    : NvM_ProcessImmdWrite(),    **
**                        NvM_ProcessWriteBlock(), NvM_ProcessReadBlock(),    **
**                        NvM_ImmQueueRead(), MemIf_GetStatus(),              **
**                        NvM_UpdateGlobalVars(), MemIf_Cancel()              **
*******************************************************************************/
/* @Trace: SRS_Mem_00011 */
#if(STD_ON == NVM_JOB_PRIO)
/* polyspace-begin CODE-METRIC:VG CODE-METRIC:LEVEL CODE-METRIC:PATH [Justified:Low] "Conditional Pass : Changes have wide impact" */
FUNC(boolean, NVM_CODE) NvM_MainFunctionProcessImmediate(
  VAR(uint8, AUTOMATIC) jobSwitch)
{
  VAR(NvM_JobQueue, AUTOMATIC) varCheckQueue;
  VAR(boolean, AUTOMATIC) pending;
  VAR(boolean, AUTOMATIC) immQueuecheck;
  VAR(boolean, AUTOMATIC) processImm;
  processImm = NVM_FALSE;

  if(NVM_WRITE_IMM_JOB == jobSwitch)
  {
    if(NVM_TRUE == NvM_HighPriorityRequest)
    {
      /* @Trace: SWS_NvM_00259 */
      processImm = NVM_TRUE;
      /* Immediate priority 'Write' request is being processed */
      switch (NvM_State)
      {
        case NVM_IMMD_WRITE_PENDING :
        case NVM_IMMD_WRITE_PRAM_PENDING:
          if(NVM_REQ_PENDING != NvM_JobResultLowLevel)
          {
            /* @Trace: SWS_NvM_00300 */
            NvM_ProcessImmdWrite();
          }
          break;
        case NVM_WRITEBLOCK_SID :
        case NVM_WRITEPRAMBLOCK_SID:
          /* @Trace: SWS_NvM_00300 */
          NvM_ProcessWriteBlock();
          break;
        case NVM_READBLOCK_SID:
          /* @Trace: SWS_NvM_00300 */
          NvM_ProcessReadBlock();
          break;
        default:
          /* Do nothing */
          break;
      }
    }
  }
  else
  {
    /* @Trace: SWS_NvM_00182 SWS_NvM_00259 SWS_NvM_00300 SWS_NvM_00381 */
    /*         SWS_NvM_00465 SWS_NvM_00567 SWS_NvM_00570 SWS_NvM_00800 */
    if((NVM_MULTIBLK_IN_PROGRESS != NvM_WriteAllRequest) &&
      (NVM_MULTIBLK_IN_PROGRESS != NvM_ReadAllRequest))
    {
      immQueuecheck = NvM_ImmQueueRead(&varCheckQueue);
    }
    else
    {
      immQueuecheck = NVM_FALSE;
    }
    /* Check if immediate priority queue is not empty */
    if(NVM_TRUE == immQueuecheck)
    { /* Start block comment 4 */
      pending = NVM_FALSE;
      processImm = NVM_TRUE;
      /*
       * If the request is in progress, cancel the request to process
       * immediate priority job
       */
      if ((NULL_PTR != NvM_NvmBlkDescTbl) && (NVM_REQ_PENDING == 
        NvM_JobResultLowLevel))
      {
        pending = NVM_TRUE;
      
        MemIf_Cancel(NvM_NvmBlkDescTbl->ucNvramDeviceId);
        /* @Trace: SWS_NvM_00446 */
        if(MEMIF_IDLE == MemIf_GetStatus(NvM_NvmBlkDescTbl->ucNvramDeviceId))
        {
          NvM_JobResultLowLevel = NVM_REQ_OK;
        }
      }

      if((NVM_IDLE != NvM_State) && (NvM_FirstInitAllRequest != 
        NVM_MULTIBLK_IN_PROGRESS) && (NvM_ValidateAllRequest != 
        NVM_MULTIBLK_IN_PROGRESS))
      {
        /*
         * Set a flag to indicate that a immediate request is aborting the
         * standard request and save the states to resume the aborted request
         */
        NvM_PrevReqImm = NVM_TRUE;
        NvM_StdPrevReq.pTempRamBlkData = NvM_RamAddr;
      }

      /*
       * Update the Global Descriptor pointer to process the immediate
       * priority request
       */
      NvM_NvmBlkDescTbl = &NvM_BlkDescTbls[varCheckQueue.ddBlock_Idx];

      NvM_UpdateGlobalVars();
      NvM_BlockIdx = varCheckQueue.ddBlock_Idx;
      NvM_RamAddr = varCheckQueue.pTempRamBlkData;
      /* @Trace: ECUC_NvM_00519 ECUC_NvM_00520 ECUC_NvM_00521 */
      #if(STD_ON == NVM_BLOCK_USE_SYNC_MECHANISM)
        if((NVM_BLOCK_USE_SYNC_MECHANISM_ENABLE == 
          (NvM_NvmBlkDescTbl->usBlkParams & 
          NVM_BLOCK_USE_SYNC_MECHANISM_ENABLE)) && (NULL_PTR == NvM_RamAddr))
        {
          /* @Trace: SWS_NvM_00300 */
          NvM_RamAddr = NvM_MirrorBuffer;
        }
        else
      #endif
        {
          /* If not temporary ram or using ram mirror => using permanent ram */
          if(NULL_PTR == NvM_RamAddr)
          {
            /* @Trace: ECUC_NvM_00482 */
            #if(STD_ON == NVM_RAM_BLOCK_DATA_ADDRESS)
              if(NULL_PTR != NvM_NvmBlkDescTbl->pRamBlkData)
              {
                /* @Trace: SWS_NvM_00300 */
                /* polyspace-begin CERT-C:EXP36-C [Justified:Low] "Follow AUTOSAR specification, NvM does not know user data type so It need to be cast from (void*) to (uint8*) " */
                NvM_RamAddr = (uint8*)NvM_NvmBlkDescTbl->pRamBlkData;
                /* polyspace-end CERT-C:EXP36-C [Justified:Low] "Follow AUTOSAR specification, NvM does not know user data type so It need to be cast from (void*) to (uint8*) " */
              }
            #endif
          }
        }
        /* Indicate immediate priority request is under progress */
        /* @Trace: SWS_NvM_00300 */
        NvM_HighPriorityRequest = NVM_TRUE;

        if(NVM_WRITEBLOCK_SID == varCheckQueue.ucService_Id)
        {
          NvM_State = NVM_IMMD_WRITE_PENDING;
        }
        else
        {
          NvM_State = NVM_IMMD_WRITE_PRAM_PENDING;
        }

        if(NVM_TRUE == pending)
        {
          /* update the global status to check for the pending immediate write */
          NVM_UNUSED(pending);
        }
        else
        {
          NvM_ProcessImmdWrite();
        }
    }  /* End block comment 4 */
  }

  return processImm;
}
/* polyspace-end CODE-METRIC:VG CODE-METRIC:LEVEL CODE-METRIC:PATH [Justified:Low] "Conditional Pass : Changes have wide impact" */
#endif

#define NVM_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
**               PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                 **
*******************************************************************************/
/* polyspace-end MISRA2012:11.5 */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
