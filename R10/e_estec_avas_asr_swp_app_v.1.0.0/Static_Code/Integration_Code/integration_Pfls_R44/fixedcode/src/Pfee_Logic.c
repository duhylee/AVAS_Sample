/*******************************************************************************
**                                                                            **
**  (C) 2024 HYUNDAI AUTOEVER Corp.                                           **
**  Confidential Proprietary Information. Distribution Limited.               **
**  This source code is permitted to be used only in projects contracted      **
**  with Hyundai Autoever, and any other use is prohibited.                   **
**  If you use it for other purposes or change the source code,               **
**  you may take legal responsibility.                                        **
**  In this case, There is no warranty and technical support.                 **
**                                                                            **
**  SRC-MODULE: Pfee_Logic.c                                                  **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : P-Fee Driver                                                  **
**                                                                            **
**  PURPOSE   : Provide definition of P-Flash Contorl function                **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: no                                           **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/
/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date          By          Description                            **
********************************************************************************
** 1.3.5.0      25-05-2025    JYW               CP44STD-4185                  **
** 1.3.2.0      11-Oct-2024   LMT               #CP44-13736                   **
** 1.0.0.0      24-Jul-2024   LMT               #CP44-10815                   **
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Pfee_InternalTypes.h"
#include "Pfee_ExtIf.h"
#include "Pfee_Types.h"
#include "Pfee_Logic.h"

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
#define MEM_76_PFLS_START_SEC_VAR_CLEARED_UNSPECIFIED
#include MEMMAPFILE

static Pfee_RunTimeMngType PFee_RunTimeMng;
static Pfee_PartitionInfoType PFee_PartitionInfo[PFEE_NUMBER_OF_PARTITIONS];
/* polyspace-begin MISRA-C3:D1.1 [Justified:Low] "No Impact of this rule violation" */
/* polyspace-begin MISRA-C3:8.15 [Justified:Low] "Depends on MCU" */
#if defined(__GHS__)
    __attribute__ ((aligned(4))) static uint8 PFee_aDataBuffer[PFEE_DATA_BUFFER_SIZE];
#elif defined(__TASKING__)
    #pragma align 4
    static uint8 PFee_aDataBuffer[PFEE_DATA_BUFFER_SIZE];
    #pragma align restore
#else
    /* Nothing */
#endif
/* polyspace-end MISRA-C3:8.15 [Justified:Low] "Depends on MCU" */
/* polyspace-end MISRA-C3:D1.1 [Justified:Low] "No Impact of this rule violation" */

uint32 PFEE_CHECK_TYPE_SIZE[PFEE_ONE];

#define MEM_76_PFLS_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include MEMMAPFILE
/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#define MEM_76_PFLS_START_SEC_CODE
#include MEMMAPFILE

static uint16 PFLogic_Checksum16(const uint8 * const pu8Data, uint16 u16Len);
static uint32 PFLogic_GetWriteSizeWithPadding(uint32 u32WriteSize, uint32 u32Len);
static Std_ReturnType PFLogic_ValidatePartition(uint32 u32PartitionAddr, uint8 u8PartitionCfgId);
static Std_ReturnType PFLogic_ScanPartition(void);
static Std_ReturnType PFLogic_Erase(uint32 u32TargetAddr, uint32 u32Len);
static Std_ReturnType PFLogic_Write(uint32 u32TargetAddr, const uint8 * const pu8Data, uint32 u32Len);
static Std_ReturnType PFLogic_Read(uint32 u32TargetAddr, uint8 * const pu8Data, uint32 u32Len);
static Std_ReturnType PFLogic_WritePartitionMng(uint8 u8PartitionId);
static uint16 PFLogic_SearchBlock(uint8 u8PartitionId);
static void PFLogic_ScanBlock(void);
static void PFLogic_InitBlockInfo(uint8 u8BlockCnt, const Pfee_BlockCfgType * const  pBlockCfg);
static uint16 PFLogic_GetNextDataPoolId(void);
static uint32 PFLogic_GetPoolAddress(uint8 u8PartitionId, uint16 u16PooId);
static Std_ReturnType PFLogic_MakePartitionInfo(uint8 u8PartitionId, const Pfee_PartitionCfgType * const pPartitionCfg);

/*******************************************************************************
** Function Name        : PFLogic_Checksum16                                  **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Checksum Function                                   **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : pu8Data, lu16Len                                    **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : uint16                                              **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    :                             **
**                        Function(s) invoked   :                             **  
*******************************************************************************/
static uint16 PFLogic_Checksum16(const uint8 * const pu8Data, uint16 u16Len)
{
    uint16 u16Checksum = PFEE_ZERO;
    uint16 u16Cnt = PFEE_ZERO;
    if(NULL != pu8Data)
    {
        for(u16Cnt = PFEE_ZERO; u16Cnt < u16Len; u16Cnt++)
        {
            u16Checksum = u16Checksum + (uint16)(pu8Data[u16Cnt]);
        }
    }   
    return u16Checksum;
}

/*******************************************************************************
** Function Name        : PFLogic_GetWriteSizeWithPadding                     **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Return the size with padding to match the size of   **
**                          the block write data                              **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : u32WriteSize, u32Len                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : uint32                                              **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    :                             **
**                        Function(s) invoked   :                             **  
*******************************************************************************/
static uint32 PFLogic_GetWriteSizeWithPadding(uint32 u32WriteSize, uint32 u32Len)
{
    uint32 u32Size = PFEE_ZERO;
    uint32 u32Quotient = PFEE_ZERO;
    uint32 u32Remainder = PFEE_ZERO;

    if(PFEE_ZERO != u32WriteSize)
    {
        u32Quotient = u32Len / (uint32)u32WriteSize;    
        u32Remainder = u32Len % (uint32)u32WriteSize;

        if(u32Quotient != 0)
        {
            if(PFEE_ZERO == u32Remainder){
                u32Size = u32Len;
            }
            else
            {
                u32Size = u32Len + (u32WriteSize - u32Remainder);
            }
            
        }
        else
        {
            u32Size = u32WriteSize;
        }    
    }

    return u32Size;
}

/*******************************************************************************
** Function Name        : PFLogic_ValidatePartition                           **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Compare partition information with partition        **
**                          information written in memory                     **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : u32PartitionAddr                                    **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_PartitionInfo          **
**                        Function(s) invoked   : PFLogic_Checksum16          **  
*******************************************************************************/
static Std_ReturnType PFLogic_ValidatePartition(uint32 u32PartitionAddr, uint8 u8PartitionCfgId)
{
    Std_ReturnType ret = E_NOT_OK;    
    uint8 u8PartitionId = PFEE_ZERO;   
    uint32 u32Tmp = PFEE_ZERO;   
    uint16 u16PartitionChecksum = PFEE_ZERO;
    /* polyspace-begin CERT-C:INT36-C MISRA2012:11.4 [Justified:Low] "Access data to physical memory addresses with structural type data structures."*/    
    /* polyspace +1 CWE:119, CWE:704, CWE:843 [Justified:Low] "Access data to physical memory addresses with structural type data structures."*/ 
    const Pfee_PartitionInfoType * const pPartitionMng = (const Pfee_PartitionInfoType *)u32PartitionAddr;
    /* polyspace-end CERT-C:INT36-C MISRA2012:11.4 */
    if(NULL != pPartitionMng)
    {
        u8PartitionId = pPartitionMng->u8PartitionId;
        u16PartitionChecksum = pPartitionMng->u16Checksum;

        /*Header-Trailer-PartitionId Check*/
        if((PFEE_PARTITION_HEADER_CODE == pPartitionMng->u16Header) &&
            (PFEE_PARTITION_TRAILER_CODE  == pPartitionMng->u16Trailer) &&
            (PFEE_NUMBER_OF_PARTITIONS > u8PartitionId))
        {
            u32Tmp = PFee_PartitionInfo[u8PartitionId].u32PartitionSwapCnt;
            /*Update Partition Info & Compare Checksum */
            PFee_PartitionInfo[u8PartitionId].u32PartitionSwapCnt = pPartitionMng->u32PartitionSwapCnt;
            PFee_PartitionInfo[u8PartitionId].u16Checksum = PFLogic_Checksum16((const uint8 *)&PFee_PartitionInfo[u8PartitionId], \
                                                                                (uint16)sizeof(Pfee_PartitionInfoType) - (uint16)sizeof(PFee_PartitionInfo[u8PartitionId].u16Checksum)); 
            if(PFee_PartitionInfo[u8PartitionId].u16Checksum == u16PartitionChecksum)
            {
                if(u8PartitionCfgId != u8PartitionId)
                {                
                    PFee_PartitionInfo[u8PartitionCfgId].u32PartitionSwapCnt = pPartitionMng->u32PartitionSwapCnt;
                    PFee_PartitionInfo[u8PartitionId].u32PartitionSwapCnt = u32Tmp;
                }
                ret = E_OK;   
            }            
        }
    }

    return ret;
}

/*******************************************************************************
** Function Name        : PFLogic_ScanPartition                               **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Identify the active and recovery partitions to be used**
**                        from the memory                                     **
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
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_RunTimeMng             **
**                                                PFee_PartitionInfo          **
**                        Function(s) invoked   : PFLogic_ValidatePartition   **  
*******************************************************************************/
/* polyspace-begin CODE-METRIC:LEVEL [Justified:Low] "High risk of code changes: Changes have wide impact" */
static Std_ReturnType PFLogic_ScanPartition(void)
/* polyspace-end CODE-METRIC:LEVEL */  
{
    Std_ReturnType ret = E_NOT_OK;
    Std_ReturnType val_ret = E_NOT_OK;
    uint8 u8Cnt = PFEE_ZERO;  
    uint32 u32NextCnt = PFEE_ZERO;  
    uint32 u32PrevCnt = PFEE_ZERO;  

    PFee_RunTimeMng.u8ActivePartitionId = PFEE_PARTITION_INVALID_ID;
    PFee_RunTimeMng.u8RecoveryPartitionId = PFEE_PARTITION_INVALID_ID;

    if(PFEE_NUMBER_OF_PARTITIONS >= PFee_RunTimeMng.u8PartitionCnt)
    {
        for(u8Cnt = PFEE_ZERO; u8Cnt < PFee_RunTimeMng.u8PartitionCnt; u8Cnt++)
        {
            val_ret = PFLogic_ValidatePartition(PFee_PartitionInfo[u8Cnt].u32SectorStartAddr, u8Cnt);
                    
            if(E_OK == val_ret)
            {
                /* First Valid Partition */
                if(PFEE_PARTITION_INVALID_ID == PFee_RunTimeMng.u8ActivePartitionId)
                {
                    PFee_RunTimeMng.u8ActivePartitionId = u8Cnt;
                    PFee_RunTimeMng.u32LastPartitionSwapCnt =  PFee_PartitionInfo[u8Cnt].u32PartitionSwapCnt;
                    ret = E_OK;
                }
                /* Check Last Partition */
                else
                {
                    if(PFEE_PARTITION_INVALID_SWAP_MARK == PFee_PartitionInfo[PFee_RunTimeMng.u8ActivePartitionId].u32PartitionSwapCnt)
                    {
                        u32NextCnt = PFEE_ZERO;
                        u32PrevCnt = PFee_PartitionInfo[PFee_RunTimeMng.u8ActivePartitionId].u32PartitionSwapCnt - PFEE_ONE;
                    }
                    else if(PFEE_ZERO == PFee_PartitionInfo[PFee_RunTimeMng.u8ActivePartitionId].u32PartitionSwapCnt)
                    {
                        u32NextCnt = PFee_PartitionInfo[PFee_RunTimeMng.u8ActivePartitionId].u32PartitionSwapCnt + PFEE_ONE;
                        u32PrevCnt = PFEE_PARTITION_INVALID_SWAP_MARK;
                    }
                    else
                    {
                        u32NextCnt = PFee_PartitionInfo[PFee_RunTimeMng.u8ActivePartitionId].u32PartitionSwapCnt + PFEE_ONE;
                        u32PrevCnt = PFee_PartitionInfo[PFee_RunTimeMng.u8ActivePartitionId].u32PartitionSwapCnt - PFEE_ONE;
                    }                                        

                    if(PFee_PartitionInfo[u8Cnt].u32PartitionSwapCnt == u32NextCnt)
                    {
                        /*Backup For Block Scan Error Detection*/
                        PFee_RunTimeMng.u8RecoveryPartitionId = PFee_RunTimeMng.u8ActivePartitionId;
                        PFee_RunTimeMng.u8ActivePartitionId = u8Cnt;  
                        PFee_RunTimeMng.u32LastPartitionSwapCnt =  PFee_PartitionInfo[u8Cnt].u32PartitionSwapCnt;                                        
                    }
                    else if(PFee_PartitionInfo[u8Cnt].u32PartitionSwapCnt == u32PrevCnt)
                    {
                        PFee_RunTimeMng.u8RecoveryPartitionId = u8Cnt;
                    }
                    else
                    {
                        /* No Operation */
                        (void) 0;
                    }
                }
            }
        }
    }
    return ret;
}

/*******************************************************************************
** Function Name        : PFLogic_Erase                                       **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Flash Erase Wrapper Function                        **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : u32TargetAddr, u32Len                               **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    :                             **
**                                                                            **
**                        Function(s) invoked   : pFLS_ERASE_API              **  
*******************************************************************************/
static Std_ReturnType PFLogic_Erase(uint32 u32TargetAddr, uint32 u32Len)
{
    Std_ReturnType ret = E_NOT_OK;
#if (PFEE_MEM_76_PFLS_INTERFACE == STD_ON)
    ret = pFLS_ERASE_API(FLS_INSTANCE_ID_FOR_PFEE, u32TargetAddr, u32Len);
#else
    ret = (Std_ReturnType)pFLS_ERASE_API(u32TargetAddr, u32Len);
    if(ret != E_OK)
    {
        ret = E_NOT_OK;
    }
#endif
    return ret;
}

/*******************************************************************************
** Function Name        : PFLogic_Write                                       **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Flash Write Wrapper Function                        **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : u32TargetAddr, pu8Data, u32Len                      **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    :                             **
**                                                                            **
**                        Function(s) invoked   : pFLS_WRITE_API              **  
*******************************************************************************/
static Std_ReturnType PFLogic_Write(uint32 u32TargetAddr, const uint8 * const pu8Data, uint32 u32Len)
{
    Std_ReturnType ret = E_NOT_OK;
#if (PFEE_MEM_76_PFLS_INTERFACE == STD_ON)
    ret = pFLS_WRITE_API(FLS_INSTANCE_ID_FOR_PFEE, u32TargetAddr, pu8Data, u32Len);
#else
    ret = (Std_ReturnType)pFLS_WRITE_API(u32TargetAddr, pu8Data, u32Len);
    if(ret != E_OK)
    {
        ret = E_NOT_OK;
    }
#endif    
    return ret;
}

/*******************************************************************************
** Function Name        : PFLogic_Read                                        **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Flash Read Wrapper Function                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : u32TargetAddr, pu8Data, u32Len                      **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    :                             **
**                                                                            **
**                        Function(s) invoked   : pFLS_READ_API               **  
*******************************************************************************/
static Std_ReturnType PFLogic_Read(uint32 u32TargetAddr, uint8 * const pu8Data, uint32 u32Len)
{
    Std_ReturnType ret = E_NOT_OK;
#if (PFEE_MEM_76_PFLS_INTERFACE == STD_ON)
    ret = pFLS_READ_API(FLS_INSTANCE_ID_FOR_PFEE, u32TargetAddr, pu8Data, u32Len);
#else
    ret = (Std_ReturnType)pFLS_READ_API(u32TargetAddr, pu8Data, u32Len);
    if(ret != E_OK)
    {
        ret = E_NOT_OK;
    }
#endif
    return ret;
}

/*******************************************************************************
** Function Name        : PFLogic_WritePartitionMng                           **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : write to specific memory that Update the number of  **
**                       swaps and checksum                                   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : u8PartitionId                                       **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_PartitionInfo          **
**                                                PFee_RunTimeMng             **
**                                                PFee_aDataBuffer            **
**                        Function(s) invoked   : PFLogic_Write, PFEE_MEMCPY  **
**                                                PFLogic_Checksum16          **  
*******************************************************************************/
static Std_ReturnType PFLogic_WritePartitionMng(uint8 u8PartitionId)
{
    Std_ReturnType ret = E_NOT_OK;    

    if(PFEE_NUMBER_OF_PARTITIONS > u8PartitionId)
    {
        if(PFEE_PARTITION_INVALID_SWAP_MARK != PFee_RunTimeMng.u32LastPartitionSwapCnt)
        {
            PFee_PartitionInfo[u8PartitionId].u32PartitionSwapCnt = PFee_RunTimeMng.u32LastPartitionSwapCnt + PFEE_ONE;
        }
        else
        {
            PFee_PartitionInfo[u8PartitionId].u32PartitionSwapCnt = PFEE_ZERO;
        }
        PFee_PartitionInfo[u8PartitionId].u16Checksum = PFLogic_Checksum16((const uint8 *)&PFee_PartitionInfo[u8PartitionId], \
                                                                    (uint16)sizeof(Pfee_PartitionInfoType) - (uint16)sizeof(PFee_PartitionInfo[u8PartitionId].u16Checksum)); 
        
        #if (PFEE_MEM_76_PFLS_INTERFACE == STD_ON)        
            PFEE_MEMCPY(PFee_aDataBuffer, &PFee_PartitionInfo[u8PartitionId], sizeof(Pfee_PartitionInfoType));            
        #else
            PFEE_MEMCPY(PFee_aDataBuffer, (const uint8*)&PFee_PartitionInfo[u8PartitionId], sizeof(Pfee_PartitionInfoType));
        #endif
                    

        ret = PFLogic_Write(PFee_PartitionInfo[u8PartitionId].u32SectorStartAddr, \
                    (const uint8 *)PFee_aDataBuffer,
                    PFee_PartitionInfo[u8PartitionId].u32DataOffsetAddr);
               
    }

    return ret;
}

/*******************************************************************************
** Function Name        : PFLogic_SearchBlock                                 **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Returns a valid data pool ID within the partition   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : u8PartitionId                                       **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : uint16                                              **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_PartitionInfo          **
**                        Function(s) invoked   : PFLogic_GetPoolAddress      **  
*******************************************************************************/
static uint16 PFLogic_SearchBlock(uint8 u8PartitionId)
{    
    uint16 u16PoolCnt = PFEE_ZERO;    
    uint16 u16LastValidPoolId = PFEE_POOL_INVALID_ID;    
    Pfee_DataPoolType *pDataPool = NULL;
    uint32 u32DataPoolAddr = PFEE_ZERO;

    if(PFEE_NUMBER_OF_PARTITIONS > u8PartitionId)
    {
        for(u16PoolCnt = PFEE_ZERO; u16PoolCnt < PFee_PartitionInfo[u8PartitionId].u16DataPoolCnt; u16PoolCnt++)
        {
            /* polyspace-begin CERT-C:INT36-C MISRA2012:11.4 [Justified:Low] "Access data to physical memory addresses with structural type data structures."*/    
            u32DataPoolAddr = PFLogic_GetPoolAddress(u8PartitionId, u16PoolCnt);
           /* polyspace +1 CWE:119, CWE:704, CWE:843 [Justified:Low] "Access data in the form of Pfee_DataPoolType to the buffer of u32DataPoolAddr."*/ 
            pDataPool = (Pfee_DataPoolType *)u32DataPoolAddr;
            /* polyspace-end CERT-C:INT36-C MISRA2012:11.4 */
            if(NULL != pDataPool)
            {
                /*Check Header & Trailer & Pool Id*/
                if((PFEE_DATAPOOL_HEADER_CODE == pDataPool->u16Header) && 
                   (PFEE_DATAPOOL_TRAILER_CODE == pDataPool->u16Trailer) && 
                   (u16PoolCnt == pDataPool->u16DataPoolId))
                {                    
                    u16LastValidPoolId = u16PoolCnt;                    
                }       
                else
                {
                    break;
                }         
            }
        }
    }
    
    return u16LastValidPoolId;
}


/*******************************************************************************
** Function Name        : PFLogic_ScanBlock                                   **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Scan the valid block of the active partition is     **
**                        identified as a problem when there is no valid block**
**                        and check the valid block of the return partition   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : u8PartitionId                                       **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_RunTimeMng             **
**                        Function(s) invoked   : PFLogic_SearchBlock,        **  
**                                                PFEE_MEMSET,                **
**                                                PFLogic_GetPoolAddress,     **
**                                                PFLogic_Checksum16          **
*******************************************************************************/
static void PFLogic_ScanBlock(void)
{
    uint8 u8PartitionId = PFEE_ZERO;
    uint8 u8ErrFlg = PFEE_ONE;
    uint8 u8BlockStatus = (uint8)PFEE_BLOCK_INCONSISTENT; 
    uint16 u16PoolId = PFEE_ZERO;
    uint16 u16Checksum = PFEE_ZERO;
    uint16 u16DataBlockCnt = PFEE_ZERO;
    uint32 u32DataPoolAddr = PFEE_ZERO;
    Pfee_DataPoolType *pDataPool = NULL;

    PFee_RunTimeMng.u8FirstTime = PFEE_ZERO;
    /* 1. Search Valid Data Pool in Active Partition*/
    u16PoolId = PFLogic_SearchBlock(PFee_RunTimeMng.u8ActivePartitionId);
       
    /* 2. Exceptional Case Handling */
    /* case : reset or fault ocurred while writing block */
    if((PFEE_POOL_INVALID_ID == u16PoolId) &&
       (PFEE_PARTITION_INVALID_ID != PFee_RunTimeMng.u8RecoveryPartitionId))
    {
        /*Recovery Last Valid Partition and Last DataPool ID */
        PFee_RunTimeMng.u8ActivePartitionId = PFee_RunTimeMng.u8RecoveryPartitionId;
        u16PoolId = PFLogic_SearchBlock(PFee_RunTimeMng.u8ActivePartitionId);
    }

    /* If there is no valid block & partition*/
    if((PFEE_POOL_INVALID_ID == u16PoolId) ||            
            (PFEE_ZERO == PFee_RunTimeMng.u8MngValidFlg))
    {        
        u16PoolId = PFEE_ZERO;        
        PFee_RunTimeMng.u8ActivePartitionId = PFEE_ZERO;
        PFee_RunTimeMng.u8FirstTime = PFEE_ONE;
        PFee_RunTimeMng.u8MngValidFlg = PFEE_ZERO;
        u8BlockStatus = (uint8)PFEE_BLOCK_NEVER_WRITTEN; 
    /* DataPool Value & Status Update*/    
    }    
    else
    {
        u8PartitionId = PFee_RunTimeMng.u8ActivePartitionId;   
        u32DataPoolAddr = PFLogic_GetPoolAddress(u8PartitionId, u16PoolId);
        
        /* polyspace-begin CERT-C:INT36-C MISRA2012:11.4 [Justified:Low] "Access data to physical memory addresses with structural type data structures."*/                    
        /* polyspace +1 CWE:119, CWE:704, CWE:843 [Justified:Low] "Access data in the form of Pfee_DataPoolType to the buffer of u32DataPoolAddr."*/ 
        pDataPool = (Pfee_DataPoolType *)u32DataPoolAddr;
        /* polyspace-end CERT-C:INT36-C MISRA2012:11.4 */

        if(NULL != pDataPool)
        {
            u16Checksum = PFLogic_Checksum16((const uint8 *)pDataPool, \
                                        (uint16)sizeof(Pfee_DataPoolType) - (uint16)sizeof(pDataPool->u16Checksum)); 

            if(u16Checksum == pDataPool->u16Checksum)
            {               
                PFee_RunTimeMng.DataPool = *pDataPool;
                u8ErrFlg = PFEE_ZERO;
            }
        }         
    }
    
    if(PFEE_ONE == u8ErrFlg)
    {
        for(u16DataBlockCnt = PFEE_ZERO; u16DataBlockCnt < PFEE_NUMBER_OF_BLOCK; u16DataBlockCnt++)
        {

            PFee_RunTimeMng.DataPool.u8BlockStatus[u16DataBlockCnt] = (uint8)u8BlockStatus;
            PFEE_MEMSET(&PFee_RunTimeMng.DataPool.u8Data[PFee_RunTimeMng.DataBlockInfo.u16DataOffset[u16DataBlockCnt]], \
                    PFEE_DATA_INVALID_VALUE, \
                    PFee_RunTimeMng.DataBlockInfo.u16BlockSize[u16DataBlockCnt]);                   
        }       
    }      

    PFee_RunTimeMng.u16CurDataPoolId = u16PoolId;    
}

/*******************************************************************************
** Function Name        : PFLogic_InitBlockInfo                               **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Initialize Block information based on Configuration **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : u8BlockCnt, pBlockCfg                               **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_RunTimeMng             **
**                                                                            **
**                        Function(s) invoked   :                             **
*******************************************************************************/
static void PFLogic_InitBlockInfo(uint8 u8BlockCnt, const Pfee_BlockCfgType * const  pBlockCfg)
{
    uint8 u8Cnt = PFEE_ZERO;
    uint16 u16DataOffset = PFEE_ZERO;

    if(u8BlockCnt <= PFEE_NUMBER_OF_BLOCK)
    {
        
        for(u8Cnt = PFEE_ZERO; u8Cnt < u8BlockCnt; u8Cnt++)
        {
            (void)pBlockCfg->u16BlockNumber;
            PFee_RunTimeMng.DataBlockInfo.u16BlockSize[u8Cnt] = pBlockCfg[u8Cnt].u16BlockSize;
                      
            if(PFEE_ZERO < u8Cnt)
            {
                u16DataOffset = pBlockCfg[u8Cnt-PFEE_ONE].u16BlockSize + u16DataOffset;  
                PFee_RunTimeMng.DataBlockInfo.u16DataOffset[u8Cnt] = u16DataOffset;
            }
            else
            {
                PFee_RunTimeMng.DataBlockInfo.u16DataOffset[PFEE_ZERO] = PFEE_ZERO;
            }
            
        }
    }
}

/*******************************************************************************
** Function Name        : PFLogic_GetNextDataPoolId                           **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Return writable Data Pool ID                       **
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
** Return parameter     : uint16                                              **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_RunTimeMng             **
**                                                PFee_PartitionInfo          **
**                        Function(s) invoked   :                             **
*******************************************************************************/
static uint16 PFLogic_GetNextDataPoolId(void)
{
    uint16 u16DataPoolId = PFEE_POOL_INVALID_ID;

    if(PFEE_ONE == PFee_RunTimeMng.u8FirstTime)
    {
        u16DataPoolId = PFEE_ZERO;
    }
    else 
    {
        if(PFEE_NUMBER_OF_PARTITIONS > PFee_RunTimeMng.u8ActivePartitionId)
        {
            if((PFee_RunTimeMng.u16CurDataPoolId + PFEE_ONE) < PFee_PartitionInfo[PFee_RunTimeMng.u8ActivePartitionId].u16DataPoolCnt)
            {
                u16DataPoolId = PFee_RunTimeMng.u16CurDataPoolId + PFEE_ONE;
            }
        }
    }
    return u16DataPoolId;
}

/*******************************************************************************
** Function Name        : PFLogic_GetPoolAddress                              **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Return memory address based on partition/pool ID    **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : u8PartitionId, u16PooId                             **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : uint32                                              **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_PartitionInfo          **
**                                                                            **
**                        Function(s) invoked   :                             **
*******************************************************************************/
static uint32 PFLogic_GetPoolAddress(uint8 u8PartitionId, uint16 u16PooId)
{    
    uint32 u32Addr = PFEE_ZERO;    

    if(PFEE_NUMBER_OF_PARTITIONS > u8PartitionId)
    {
        if(u16PooId < PFee_PartitionInfo[u8PartitionId].u16DataPoolCnt)
        {
            u32Addr =   PFee_PartitionInfo[u8PartitionId].u32SectorStartAddr + \
                        PFee_PartitionInfo[u8PartitionId].u32DataOffsetAddr + \
                              (PFee_PartitionInfo[u8PartitionId].u32DataPoolSize * (uint32)u16PooId);
        }
    }
    return u32Addr;
}


/*******************************************************************************
** Function Name        : PFLogic_MakePartitionInfo                           **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Create partition information based on configuration **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : u8PartitionId, pPartitionCfg                        **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_PartitionInfo          **
**                        Function(s) invoked   : PFLogic_GetWriteSizeWithPadding**
*******************************************************************************/
static Std_ReturnType PFLogic_MakePartitionInfo(uint8 u8PartitionId, const Pfee_PartitionCfgType * const pPartitionCfg)
{    
    Std_ReturnType ret = E_NOT_OK;
    uint32 u32RemainSize = PFEE_ZERO;
    uint32 u32DataPoolSize = PFEE_ZERO;

    if((NULL != pPartitionCfg) &&
       (PFEE_NUMBER_OF_PARTITIONS > u8PartitionId))
    {        
        PFee_PartitionInfo[u8PartitionId].u16Header = PFEE_PARTITION_HEADER_CODE;
        
        PFee_PartitionInfo[u8PartitionId].u8PartitionId = u8PartitionId;

        if((u8PartitionId + PFEE_ONE) < PFEE_NUMBER_OF_PARTITIONS){
            PFee_PartitionInfo[u8PartitionId].u8NextPartitionId = PFee_PartitionInfo[u8PartitionId].u8PartitionId + 1;            
        }
        else
        {
            PFee_PartitionInfo[u8PartitionId].u8NextPartitionId = PFEE_ZERO;            
        }
        
        PFee_PartitionInfo[u8PartitionId].u32SectorStartAddr = pPartitionCfg->u32SectorStartAddr;
        PFee_PartitionInfo[u8PartitionId].u32SectorSize = pPartitionCfg->u32PartitionSize;
        PFee_PartitionInfo[u8PartitionId].u32WritePageSize = pPartitionCfg->u32WritePageSize;
        PFee_PartitionInfo[u8PartitionId].u32DataOffsetAddr = PFLogic_GetWriteSizeWithPadding(PFee_PartitionInfo[u8PartitionId].u32WritePageSize, (uint32)sizeof(Pfee_PartitionInfoType));

        u32RemainSize = PFee_PartitionInfo[u8PartitionId].u32SectorSize - PFee_PartitionInfo[u8PartitionId].u32DataOffsetAddr;
        u32DataPoolSize = PFLogic_GetWriteSizeWithPadding(PFee_PartitionInfo[u8PartitionId].u32WritePageSize, (uint32)sizeof(Pfee_DataPoolType));

        if((PFEE_ZERO) != u32DataPoolSize)
        {
            PFee_PartitionInfo[u8PartitionId].u16DataPoolCnt = (uint16)(u32RemainSize / u32DataPoolSize);
        }
        else
        {
            PFee_PartitionInfo[u8PartitionId].u16DataPoolCnt = PFEE_ZERO;
        }
        
        PFee_PartitionInfo[u8PartitionId].u32DataPoolSize = u32DataPoolSize;
        PFee_PartitionInfo[u8PartitionId].u16Trailer = PFEE_PARTITION_TRAILER_CODE;

        /*This Variable should be update when partition scan*/
        /*After partition scan, Do CheckSum and Validate with Scan Checksum*/
        PFee_PartitionInfo[u8PartitionId].u32PartitionSwapCnt = PFEE_PARTITION_INVALID_SWAP_MARK;                
        PFee_PartitionInfo[u8PartitionId].u16Checksum = PFEE_ZERO;        

        ret = E_OK;
    }
    return ret;
}

/*******************************************************************************
** Function Name        : PFLogic_WriteDataBlockHead                          **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Data Pool Header Information Update                 **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : u16BlockNum                                         **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_RunTimeMng             **
**                        Function(s) invoked   : PFLogic_GetNextDataPoolId   **
*******************************************************************************/
Std_ReturnType PFLogic_WriteDataBlockHead(uint16 u16BlockNum)
{
    Std_ReturnType ret = E_NOT_OK;
    uint16 u16PoolId = PFEE_ZERO;
    /* polyspace-begin CERT-C:INT36-C,EXP36-C,EXP39-C MISRA2012:11.3 [Justified:Low] "Access data in the form of Pfee_DataPoolType to the buffer of PFee_aDataBuffer."*/
    /* polyspace +1 CWE:119, CWE:704, CWE:843 [Justified:Low] "Access data in the form of Pfee_DataPoolType to the buffer of PFee_aDataBuffer."*/ 
    Pfee_DataPoolType *pDataPool = (Pfee_DataPoolType *)PFee_aDataBuffer;
    /* polyspace-end CERT-C:INT36-C,EXP36-C,EXP39-C MISRA2012:11.3 */
    
    u16PoolId = PFLogic_GetNextDataPoolId();
    if(PFEE_POOL_INVALID_ID != u16PoolId)
    {
        (void)u16BlockNum;
        PFee_RunTimeMng.u16DataPoolIdInProg = u16PoolId;
        pDataPool->u16Header = PFEE_DATAPOOL_HEADER_CODE;
        pDataPool->u16DataPoolId = u16PoolId;    
        pDataPool->u32Reserved = PFEE_ZERO;
        ret = E_OK;
    }

    return ret;
}

/*******************************************************************************
** Function Name        : PFLogic_WriteDataBlockBody                          **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Update Data Block Area in Data Pool                 **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : u16BlockNum, pu8Data                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_RunTimeMng             **
**                                                PFee_aDataBuffer            **
**                        Function(s) invoked   :                             **
*******************************************************************************/
Std_ReturnType PFLogic_WriteDataBlockBody(uint16 u16BlockNum, const uint8 * const pu8Data)
{   
    Std_ReturnType ret = E_NOT_OK;    
    /* polyspace-begin CERT-C:INT36-C,EXP36-C,EXP39-C MISRA2012:11.3 [Justified:Low] "Access data in the form of Pfee_DataPoolType to the buffer of PFee_aDataBuffer."*/
    /* polyspace +1 CWE:119, CWE:704, CWE:843 [Justified:Low] "Access data in the form of Pfee_DataPoolType to the buffer of PFee_aDataBuffer."*/ 
    Pfee_DataPoolType *pDataPool = (Pfee_DataPoolType *)PFee_aDataBuffer;
    /* polyspace-end CERT-C:INT36-C,EXP36-C,EXP39-C MISRA2012:11.3 */

    if((NULL != pDataPool) &&
        (NULL != pu8Data) &&
       (u16BlockNum < PFEE_NUMBER_OF_BLOCK))
    {
        /* Load DataPool*/
        /* Never change blow 3 line, Keep Copy Sequence.*/
        PFEE_MEMCPY(&pDataPool->u8Data[PFEE_ZERO], &PFee_RunTimeMng.DataPool.u8Data[PFEE_ZERO], sizeof(PFee_RunTimeMng.DataPool.u8Data));        
        PFEE_MEMCPY(&pDataPool->u8BlockStatus[PFEE_ZERO], &PFee_RunTimeMng.DataPool.u8BlockStatus[PFEE_ZERO], sizeof(PFee_RunTimeMng.DataPool.u8BlockStatus));
        pDataPool->u8BlockStatus[u16BlockNum] = (uint8)PFEE_BLOCK_VALID;

        /* Update Block*/
        PFEE_MEMCPY(&pDataPool->u8Data[PFee_RunTimeMng.DataBlockInfo.u16DataOffset[u16BlockNum]], pu8Data, PFee_RunTimeMng.DataBlockInfo.u16BlockSize[u16BlockNum]);
        
        ret = E_OK;
    }
    return ret;
}

/*******************************************************************************
** Function Name        : PFLogic_WriteDataBlockTrailer                       **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Update Trailer Information in Data Pool             **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : u16BlockNum                                         **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_RunTimeMng             **
**                                                PFee_PartitionInfo          **
**                        Function(s) invoked   : PFLogic_GetPoolAddress      **
**                                                PFEE_MEMSET, PFLogic_Checksum16**
**                                                PFLogic_Write               **
*******************************************************************************/
Std_ReturnType PFLogic_WriteDataBlockTrailer(uint16 u16BlockNum)
{
    Std_ReturnType ret = E_NOT_OK;
    uint32 u32Addr = PFEE_ZERO;
    /* polyspace-begin CERT-C:INT36-C,EXP36-C,EXP39-C MISRA2012:11.3 [Justified:Low] "Access data in the form of Pfee_DataPoolType to the buffer of PFee_aDataBuffer."*/
    /* polyspace +1 CWE:119, CWE:843, CWE:704 [Justified:Low] "Access data in the form of Pfee_DataPoolType to the buffer of PFee_aDataBuffer."*/
    Pfee_DataPoolType *pDataPool = (Pfee_DataPoolType *)PFee_aDataBuffer;
    /* polyspace-end CERT-C:INT36-C,EXP36-C,EXP39-C MISRA2012:11.3 */

    if((NULL != pDataPool) &&
       (PFEE_NUMBER_OF_PARTITIONS > PFee_RunTimeMng.u8ActivePartitionId))
    {
        (void)u16BlockNum;
        u32Addr = PFLogic_GetPoolAddress(PFee_RunTimeMng.u8ActivePartitionId, PFee_RunTimeMng.u16DataPoolIdInProg);
        if(PFEE_ZERO != u32Addr)
        {            
            pDataPool->u16Trailer = PFEE_DATAPOOL_TRAILER_CODE;
#if (((PFEE_BLOCK_DATA_SIZE + PFEE_NUMBER_OF_BLOCK)%4) > 0)            
    #if (PFEE_MEM_76_PFLS_INTERFACE == STD_ON)
            PFEE_MEMSET(pDataPool->u8Padding, PFEE_ZERO, sizeof(pDataPool->u8Padding));
    #else
            PFEE_MEMSET(pDataPool->u8Padding, PFEE_ZERO, (uint16)sizeof(pDataPool->u8Padding));
    #endif            
#endif            
            pDataPool->u16Checksum = PFLogic_Checksum16((uint8*)pDataPool, (uint16)sizeof(Pfee_DataPoolType) - (uint16)sizeof(pDataPool->u16Checksum));          
            ret = PFLogic_Write(u32Addr, \
                        (const uint8 *)pDataPool,
                        PFee_PartitionInfo[PFee_RunTimeMng.u8ActivePartitionId].u32DataPoolSize);        
        }
    }
    return ret;
}

/*******************************************************************************
** Function Name        : PFLogic_GetBlockStatus                              **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Change data in uint8 to enum type for coding rule   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : u16BlockNumber, pBlockStatus                        **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_RunTimeMng             **
**                        Function(s) invoked   :                             **
*******************************************************************************/
Std_ReturnType PFLogic_GetBlockStatus(uint16 u16BlockNumber, Pfee_BlockStatusType *pBlockStatus)
{
    Std_ReturnType ret = E_NOT_OK;
    if(PFEE_NUMBER_OF_BLOCK > u16BlockNumber)
    {
        if(NULL != pBlockStatus)
        {
            switch(PFee_RunTimeMng.DataPool.u8BlockStatus[u16BlockNumber])
            {
                case (uint8)PFEE_BLOCK_VALID: *pBlockStatus = PFEE_BLOCK_VALID;
                    break;
                case (uint8)PFEE_BLOCK_INVALID: *pBlockStatus = PFEE_BLOCK_INVALID;
                    break;
                case (uint8)PFEE_BLOCK_INCONSISTENT: *pBlockStatus = PFEE_BLOCK_INCONSISTENT;
                    break;
                case (uint8)PFEE_BLOCK_HEADER_INVALID: *pBlockStatus = PFEE_BLOCK_HEADER_INVALID;
                    break;
                case (uint8)PFEE_BLOCK_INVALIDATED: *pBlockStatus = PFEE_BLOCK_INVALIDATED;
                    break;
                case (uint8)PFEE_BLOCK_HEADER_BLANK: *pBlockStatus = PFEE_BLOCK_HEADER_BLANK;
                    break;
                case (uint8)PFEE_BLOCK_NEVER_WRITTEN: *pBlockStatus = PFEE_BLOCK_NEVER_WRITTEN;
                    break;
                default :
                    /* Default*/
                    *pBlockStatus = PFEE_BLOCK_NEVER_WRITTEN;
                break;
            }
            ret = E_OK;
        }
    }
    return ret;
}


/*******************************************************************************
** Function Name        : PFLogic_ReadBlockReq                                **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Read data from memory for requested block           **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : u16BlockNumber, u16BlockOffset, pu8DataBufferPtr, u16Len**
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_RunTimeMng             **
**                        Function(s) invoked   : PFLogic_GetPoolAddress      **
**                                                PFLogic_Read                **
*******************************************************************************/
Std_ReturnType PFLogic_ReadBlockReq(uint16 u16BlockNumber, uint16 u16BlockOffset, const uint8 * const pu8DataBufferPtr, uint16 u16Len)
{       
    Std_ReturnType ret = E_NOT_OK;
    uint32 u32Addr = PFEE_ZERO;    

    (void)u16BlockNumber;
    (void)u16BlockOffset;    
    (void)u16Len;
    (void)pu8DataBufferPtr;
    if(PFEE_NUMBER_OF_PARTITIONS > PFee_RunTimeMng.u8ActivePartitionId)
    {   
        u32Addr = PFLogic_GetPoolAddress(PFee_RunTimeMng.u8ActivePartitionId, PFee_RunTimeMng.u16CurDataPoolId);  
        if(PFEE_ZERO != u32Addr)
        {
            PFee_RunTimeMng.u16DataPoolSize = sizeof(Pfee_DataPoolType);
            ret = PFLogic_Read(u32Addr, PFee_aDataBuffer, PFee_RunTimeMng.u16DataPoolSize);
        }
    }    
    return ret;    
}


/*******************************************************************************
** Function Name        : PFLogic_ReadBlockDone                               **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Returns the value of the requested data block after **
**                        validating the data upon completion of data read    **
**                        from memory                                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : u16BlockNumber, u16BlockOffset, u16Len              **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : pu8DataBufferPtr                                    **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_RunTimeMng             **
**                                                PFee_aDataBuffer            **
**                        Function(s) invoked   : PFLogic_Checksum16          **
*******************************************************************************/
Std_ReturnType PFLogic_ReadBlockDone(uint16 u16BlockNumber, uint16 u16BlockOffset, uint8 * const pu8DataBufferPtr, uint16 u16Len)
{   
    Std_ReturnType ret = E_NOT_OK;
    uint16 u16Offset = PFEE_ZERO;
    uint16 u16Cnt = PFEE_ZERO;
    /* polyspace-begin CERT-C:INT36-C,EXP36-C,EXP39-C MISRA2012:11.3 [Justified:Low] "Access data in the form of Pfee_DataPoolType to the buffer of PFee_aDataBuffer."*/
    /* polyspace +1 CWE:119, CWE:704, CWE:843 [Justified:Low] "Access data in the form of Pfee_DataPoolType to the buffer of PFee_aDataBuffer."*/   
    Pfee_DataPoolType *pDataPool = (Pfee_DataPoolType *)PFee_aDataBuffer;
    /* polyspace-end CERT-C:INT36-C,EXP36-C,EXP39-C MISRA2012:11.3 */
    uint16 u16Checksum = PFEE_ZERO;
    if((NULL != pDataPool) &&
       (NULL != pu8DataBufferPtr) &&
       (PFEE_NUMBER_OF_BLOCK > u16BlockNumber))
    {
        u16Checksum = PFLogic_Checksum16((const uint8 *)pDataPool, \
                                        (uint16)sizeof(Pfee_DataPoolType) - (uint16)sizeof(pDataPool->u16Checksum)); 

        /* Validation */
        if(pDataPool->u16Checksum == u16Checksum){
        
            /*Update to Fee */
            u16Offset = PFee_RunTimeMng.DataBlockInfo.u16DataOffset[u16BlockNumber] + u16BlockOffset;
            
            for(u16Cnt = PFEE_ZERO; u16Cnt < u16Len; u16Cnt++)
            {
                pu8DataBufferPtr[u16Cnt] = pDataPool->u8Data[u16Offset + u16Cnt];
            }
            ret = E_OK;
        }
        else
        {
            for(u16Cnt = PFEE_ZERO; u16Cnt < PFEE_NUMBER_OF_BLOCK; u16Cnt++)
            {
                pDataPool->u8BlockStatus[u16Cnt] = (uint8)PFEE_BLOCK_INCONSISTENT;
            }
        }
        /*Update to RuntimeInfo*/
        PFee_RunTimeMng.DataPool = *pDataPool;
    }

    return ret;
}


/*******************************************************************************
** Function Name        : PFLogic_IsBlockWritable                             **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Check Block Write is enable for the current active  **
**                        partition                                           **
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
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_RunTimeMng             **
**                        Function(s) invoked   : PFLogic_GetNextDataPoolId   **
*******************************************************************************/
Std_ReturnType PFLogic_IsBlockWritable(void)
{
    Std_ReturnType ret = E_NOT_OK;
    uint16 u16DataPoolId = PFEE_POOL_INVALID_ID;
    
    if(PFEE_ONE == PFee_RunTimeMng.u8MngValidFlg)
    {
        u16DataPoolId = PFLogic_GetNextDataPoolId();
        if(PFEE_POOL_INVALID_ID != u16DataPoolId)
        {
            ret = E_OK;
        }
    }
    return ret;
}


/*******************************************************************************
** Function Name        : PFLogic_GetJobResult                                **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Check the job result of pFls and convert it to      **
**                        PMemIf_JobResultType                                 **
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
** Return parameter     : PMemIf_JobResultType                                 **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    :                             **
**                                                                            **
**                        Function(s) invoked   : pFLS_GET_JOB_RESULT_API     **
*******************************************************************************/
PMemIf_JobResultType PFLogic_GetJobResult(void)
{
    PMemIf_JobResultType ret = PMEMIF_JOB_FAILED;
    #if (PFEE_MEM_76_PFLS_INTERFACE == STD_ON)
        Mem_76_Pfls_JobResultType pFlsResult = MEM_JOB_FAILED;
        pFlsResult = pFLS_GET_JOB_RESULT_API(FLS_INSTANCE_ID_FOR_PFEE);
    #else
        MemDrv_JobResultType pFlsResult = MEM_JOB_FAILED;
        pFlsResult = pFLS_GET_JOB_RESULT_API();
    #endif

    switch(pFlsResult)
    {
        case MEM_JOB_OK:
            ret = PMEMIF_JOB_OK;
            break;

        case MEM_JOB_PENDING:
            ret = PMEMIF_JOB_PENDING;
            break;

        case MEM_JOB_FAILED:
            ret = PMEMIF_JOB_FAILED;
            break;

        case MEM_INCONSISTENT:
            ret = PMEMIF_BLOCK_INCONSISTENT;
            break;

        case MEM_ECC_UNCORRECTED:
            ret = PMEMIF_BLOCK_INVALID;
            break;

        case MEM_ECC_CORRECTED:
            ret = PMEMIF_BLOCK_INVALID;
            break;

        default:
            /* Default */
            break;
    }
    return ret;
}


/*******************************************************************************
** Function Name        : PFLogic_GetCurrentPatition                           **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Return ative partition id                           **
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
** Return parameter     : uint8                                               **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_RunTimeMng             **
**                        Function(s) invoked   :                             **
*******************************************************************************/
uint8 PFLogic_GetCurrentPatition(void)
{
    return PFee_RunTimeMng.u8ActivePartitionId;
}

/*******************************************************************************
** Function Name        : PFLogic_GetNextPatition                             **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Return Next Partition                               **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : u8PartitionId                                       **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : uint8                                               **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_PartitionInfo          **
**                        Function(s) invoked   :                             **
*******************************************************************************/
uint8 PFLogic_GetNextPatition(uint8 u8PartitionId)
{
    uint8 u8NextPartitionId = PFEE_PARTITION_INVALID_ID;
    if(PFEE_NUMBER_OF_PARTITIONS > u8PartitionId)
    {
        u8NextPartitionId = PFee_PartitionInfo[u8PartitionId].u8NextPartitionId;
    }
    return u8NextPartitionId;
}

/*******************************************************************************
** Function Name        : PFLogic_PartitionErase                              **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Erase Memory of Partition                           **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : u8PartitionId                                       **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_RunTimeMng             **
**                                                PFee_PartitionInfo          **
**                        Function(s) invoked   : PFLogic_Erase               **
*******************************************************************************/
Std_ReturnType PFLogic_PartitionErase(uint8 u8PartitionId)
{
    Std_ReturnType ret = E_NOT_OK;    

    if(PFEE_NUMBER_OF_PARTITIONS > u8PartitionId)
    {
        PFee_RunTimeMng.u8PartitionIdInProg = u8PartitionId;        
        ret = PFLogic_Erase(PFee_PartitionInfo[PFee_RunTimeMng.u8PartitionIdInProg].u32SectorStartAddr, \
                            PFee_PartitionInfo[PFee_RunTimeMng.u8PartitionIdInProg].u32SectorSize);                                
    }    
    
    return ret;
}

/*******************************************************************************
** Function Name        : PFLogic_SwapNextPartitionMngWrite                   **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : write partition mng data to memory                  **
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
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : After Partition Erase                               **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_RunTimeMng             **
**                        Function(s) invoked   : PFLogic_WritePartitionMng   **
*******************************************************************************/
Std_ReturnType PFLogic_SwapNextPartitionMngWrite(void)
{
    Std_ReturnType ret = E_NOT_OK;

    ret = PFLogic_WritePartitionMng(PFee_RunTimeMng.u8PartitionIdInProg);

    return ret;
}


/*******************************************************************************
** Function Name        : PFLogic_WriteBlockDone                              **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Update Runtime Information After Block Write Success**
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
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_RunTimeMng             **
**                        Function(s) invoked   :                             **
*******************************************************************************/
void PFLogic_WriteBlockDone(void)
{   
    /* polyspace-begin CERT-C:INT36-C,EXP36-C,EXP39-C MISRA2012:11.3 [Justified:Low] "Access data in the form of Pfee_DataPoolType to the buffer of PFee_aDataBuffer."*/    
    /* polyspace +1 CWE:119, CWE:704, CWE:843 [Justified:Low] "Access data in the form of Pfee_DataPoolType to the buffer of PFee_aDataBuffer."*/   
    Pfee_DataPoolType *pDataPool = (Pfee_DataPoolType *)PFee_aDataBuffer;
    /* polyspace-end CERT-C:INT36-C,EXP36-C,EXP39-C MISRA2012:11.3 */

    PFee_RunTimeMng.DataPool = *pDataPool;
    PFee_RunTimeMng.u16CurDataPoolId = PFee_RunTimeMng.u16DataPoolIdInProg;    
    PFee_RunTimeMng.u8FirstTime = PFEE_ZERO;
}

/*******************************************************************************
** Function Name        : PFLogic_SwapNextPartitionDone                       **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Update Runtime Information After Partition Write Success**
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
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_RunTimeMng             **
**                                                PFee_PartitionInfo          **
**                        Function(s) invoked   :                             **
*******************************************************************************/
void PFLogic_SwapNextPartitionDone(void)
{
    PFee_RunTimeMng.u8ActivePartitionId = PFee_RunTimeMng.u8PartitionIdInProg;
    PFee_RunTimeMng.u8FirstTime = PFEE_ONE;
    PFee_RunTimeMng.u16CurDataPoolId = PFEE_ZERO;
    PFee_RunTimeMng.u8MngValidFlg = PFEE_ONE; 
    if(PFEE_NUMBER_OF_PARTITIONS > PFee_RunTimeMng.u8ActivePartitionId)
    {
        PFee_RunTimeMng.u32LastPartitionSwapCnt = PFee_PartitionInfo[PFee_RunTimeMng.u8ActivePartitionId].u32PartitionSwapCnt;
    }
    else
    {
        PFee_RunTimeMng.u32LastPartitionSwapCnt = PFEE_PARTITION_INVALID_SWAP_MARK;
    }
}


/*******************************************************************************
** Function Name        : PFLogic_GetMngStatus                                **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Returns if a valid mng area exists                  **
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
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_RunTimeMng             **
**                        Function(s) invoked   :                             **
*******************************************************************************/
Std_ReturnType PFLogic_GetMngStatus(void)
{
    Std_ReturnType ret = E_NOT_OK;
    if(PFEE_ONE == PFee_RunTimeMng.u8MngValidFlg)
    {
        ret = E_OK;
    }
    return ret;
}

/*******************************************************************************
** Function Name        : PFLogic_Init                                        **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : Pfee initialization logic, Find a valid partition/block**
**                        based on the configuration information. If there is **
**                        no valid partition, the partition is initialized at **
**                        the time of the user's write request.               **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : ConfigPtr                                           **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     : PFee_RunTimeMng,           **
**                                                 PFee_PartitionInfo         **
**                                                                            **
**                                                                            **
**                        Function(s) invoked   : PFEE_MEMSET                 **
**                                                PFLogic_InitBlockInfo       **
**                                                PFLogic_MakePartitionInfo   **
**                                                PFLogic_ScanPartition       **
**                                                PFLogic_ScanBlock           **
*******************************************************************************/
Std_ReturnType PFLogic_Init(const Pfee_ConfigType * const ConfigPtr)
{
    uint8 u8Cnt = PFEE_ZERO;    
    Std_ReturnType ret = E_NOT_OK;

    PFee_RunTimeMng.u8MngValidFlg = PFEE_ZERO;    
    PFee_RunTimeMng.u8PartitionCnt = PFEE_ZERO;
#if (PFEE_MEM_76_PFLS_INTERFACE == STD_ON)
    PFEE_MEMSET(&PFee_RunTimeMng, PFEE_ZERO, sizeof(PFee_RunTimeMng));
    PFEE_MEMSET(PFee_aDataBuffer, PFEE_ZERO, sizeof(PFee_aDataBuffer));
#else
    PFEE_MEMSET((uint8*)&PFee_RunTimeMng, PFEE_ZERO, (uint16)sizeof(PFee_RunTimeMng));
    PFEE_MEMSET(PFee_aDataBuffer, PFEE_ZERO, (uint16)sizeof(PFee_aDataBuffer));
#endif
    

    /* 1. Load Block Info */
    PFLogic_InitBlockInfo(ConfigPtr->u8BlockCnt, ConfigPtr->BlockCfg);

    /* 2. Make Partition Cfg */
    for(u8Cnt = PFEE_ZERO; u8Cnt < ConfigPtr->u8PartitionCnt; u8Cnt++)
    {
#if (PFEE_MEM_76_PFLS_INTERFACE == STD_ON)
        PFEE_MEMSET(&PFee_PartitionInfo[u8Cnt], PFEE_ZERO, sizeof(PFee_PartitionInfo[u8Cnt]));
#else
        PFEE_MEMSET((uint8*)&PFee_PartitionInfo[u8Cnt], PFEE_ZERO, (uint16)sizeof(PFee_PartitionInfo[u8Cnt]));
#endif
        ret = PFLogic_MakePartitionInfo(u8Cnt, &ConfigPtr->PartitionCfg[u8Cnt]);
        
        if(E_OK == ret)
        {
            PFee_RunTimeMng.u8PartitionCnt = PFee_RunTimeMng.u8PartitionCnt + PFEE_ONE;
        }
        else
        {
            break;
        }
    }
    
    if(PFEE_ZERO < PFee_RunTimeMng.u8PartitionCnt)
    {
        /* 3. Scall All Partition */
        ret = PFLogic_ScanPartition();        
        if(E_OK == ret)
        {
            PFee_RunTimeMng.u8MngValidFlg = PFEE_ONE;                   
        } 

        PFLogic_ScanBlock(); 

        ret = E_OK;
    }    
    else
    {
        ret = E_NOT_OK;
    }

    return ret;    
}
#define MEM_76_PFLS_STOP_SEC_CODE
#include MEMMAPFILE
/*******************************************************************************
**                             End of File                                    **
*******************************************************************************/

