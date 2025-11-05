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
**  SRC-MODULE: Pfee_Logic.h                                                  **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : P-Fee Driver                                                  **
**                                                                            **
**  PURPOSE   : Provision of declaration of Types/APIs                        **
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
** 1.3.2.0   23-dec-2024   lmt          Improvement Coding Rule               **
** 1.0.0.0   24-07-2024    LMT          CP44-10815                             **
*******************************************************************************/

#ifndef PFEE_LOGIC_H
#define PFEE_LOGIC_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Pfee_Features.h"
#include "Std_Types.h"


/*******************************************************************************
**                      Version Information                                   **
*******************************************************************************/

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/
#define PFEE_STATIC_ASSERT(condition) extern uint32 PFEE_CHECK_TYPE_SIZE[(condition) ? 1 : -1]

#define PFEE_PARTITION_HEADER_CODE      (uint16)0xEAEBU
#define PFEE_PARTITION_TRAILER_CODE     (uint16)0xEBEAU

#define PFEE_DATAPOOL_HEADER_CODE       (uint16)0xA3B3U
#define PFEE_DATAPOOL_TRAILER_CODE      (uint16)0xB3A3U

#define PFEE_PARTITION_INVALID_ID           (uint8)0xFFU
#define PFEE_PARTITION_INVALID_SWAP_MARK    (uint32)0xFFFFFFFFU

#define PFEE_POOL_INVALID_ID    0xFFFFU
#define PFEE_DATA_INVALID_VALUE 0xFFU

#define PFEE_TIMEOUT_CNT    (uint32)0xFFFFFFFFU
#define PFEE_DATA_BUFFER_SIZE    512U    /*Max : U2A*/

#define PFEE_ALIGN4 4U

#if defined(__GHS__)
    #define PFEE__ALIGNED__PACKED __attribute__((aligned(4), packed))  
#elif defined(__TASKING__)
    #define PFEE__ALIGNED__PACKED 
    #pragma pack 0    
#else
    #error "Compiler is not defined"
#endif

typedef struct PFEE__ALIGNED__PACKED
{   
    uint16 u16Header;
    uint8 u8PartitionId;
    uint8 u8NextPartitionId;
    uint32 u32SectorStartAddr;
    uint32 u32SectorSize;
    uint32 u32DataOffsetAddr;
    uint16 u16DataPoolCnt;
    uint16 u16Reserved0;
    uint32 u32PartitionSwapCnt;
    uint32 u32DataPoolSize;
    uint32 u32WritePageSize;
    uint16 u16Trailer;
    uint16 u16Checksum; /*From u16Header To u16MngReserved0*/
}_Pfee_PartitionInfoType_;

typedef struct PFEE__ALIGNED__PACKED
{   
    uint16 u16Header;
    uint16 u16DataPoolId;
    uint32 u32Reserved;      
    uint8 u8Data[PFEE_BLOCK_DATA_SIZE];
    uint8 u8BlockStatus[PFEE_NUMBER_OF_BLOCK];    
#if (((PFEE_BLOCK_DATA_SIZE + PFEE_NUMBER_OF_BLOCK)%4) > 0)
    uint8 u8Padding[PFEE_ALIGN4 - ((PFEE_BLOCK_DATA_SIZE + PFEE_NUMBER_OF_BLOCK)%4)];
#endif
    uint16 u16Trailer;
    uint16 u16Checksum;
}_Pfee_DataPoolType_;

typedef struct PFEE__ALIGNED__PACKED
{  
    uint16 u16DataOffset[PFEE_NUMBER_OF_BLOCK];    
    uint16 u16BlockSize[PFEE_NUMBER_OF_BLOCK];             
}_Pfee_BlockInoType_;

typedef struct PFEE__ALIGNED__PACKED
{
    uint8 u8MngValidFlg;
    uint8 u8ActivePartitionId;        
    uint8 u8RecoveryPartitionId;        
    uint8 u8PartitionCnt;        
    uint8 u8FirstTime;
    uint8 u8PartitionIdInProg;
    uint16 u16DataPoolIdInProg;
    uint32 u32LastPartitionSwapCnt;    
    uint16 u16DataPoolSize;    
    uint16 u16CurDataPoolId;    
    _Pfee_BlockInoType_ DataBlockInfo;
    _Pfee_DataPoolType_ DataPool;
}_Pfee_RunTimeMngType_;

typedef _Pfee_PartitionInfoType_ Pfee_PartitionInfoType;
typedef _Pfee_DataPoolType_ Pfee_DataPoolType;
typedef _Pfee_RunTimeMngType_ Pfee_RunTimeMngType;
typedef _Pfee_BlockInoType_ Pfee_BlockInoType;

#if defined(__GHS__)
    /* Nothing */
#elif defined(__TASKING__)    
    #pragma pack restore
#else
    #error "Compiler is not defined"
#endif

PFEE_STATIC_ASSERT(sizeof(Pfee_PartitionInfoType) < PFEE_DATA_BUFFER_SIZE);


/*******************************************************************************
**                      Function Prototypes                                   **
*******************************************************************************/
#define MEM_76_PFLS_START_SEC_CODE
#include MEMMAPFILE

Std_ReturnType PFLogic_Init(const Pfee_ConfigType * const ConfigPtr);
Std_ReturnType PFLogic_WriteDataBlockHead(uint16 u16BlockNum);
Std_ReturnType PFLogic_WriteDataBlockBody(uint16 u16BlockNum, const uint8 * const pu8Data);
Std_ReturnType PFLogic_WriteDataBlockTrailer(uint16 u16BlockNum);
Std_ReturnType PFLogic_GetBlockStatus(uint16 u16BlockNumber, Pfee_BlockStatusType *pBlockStatus);
Std_ReturnType PFLogic_ReadBlockReq(uint16 u16BlockNumber, uint16 u16BlockOffset, const uint8 * const pu8DataBufferPtr, uint16 u16Len);
Std_ReturnType PFLogic_ReadBlockDone(uint16 u16BlockNumber, uint16 u16BlockOffset, uint8 * const pu8DataBufferPtr, uint16 u16Len);
Std_ReturnType PFLogic_IsBlockWritable(void);
PMemIf_JobResultType PFLogic_GetJobResult(void);
Std_ReturnType PFLogic_PartitionErase(uint8 u8PartitionId);
Std_ReturnType PFLogic_SwapNextPartitionMngWrite(void);
uint8 PFLogic_GetCurrentPatition(void);
uint8 PFLogic_GetNextPatition(uint8 u8PartitionId);
void PFLogic_WriteBlockDone(void);
void PFLogic_SwapNextPartitionDone(void);
Std_ReturnType PFLogic_GetMngStatus(void);

#define MEM_76_PFLS_STOP_SEC_CODE
#include MEMMAPFILE

#endif /* PFEE_LOGIC_H */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
