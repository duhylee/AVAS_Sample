/*******************************************************************************
**                                                                            **
**  (C) 2022 HYUNDAI AUTOEVER Corp.                                           **
**  Confidential Proprietary Information. Distribution Limited.               **
**  Do Not Copy Without Prior Permission                                      **
**                                                                            **
**  SRC-MODULE: Fota_LzmaApi.h                                                **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR FOTA                                                  **
**                                                                            **
**  PURPOSE   : Provides all marcos and definitions for using LZMA API        **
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
** 2.1.0.0   30-Apr-2025   HJOh           #CP44-9195                          **
** 2.1.0.0   25-Sep-2025   cmk            Initial version                     **
*******************************************************************************/
#ifndef FOTA_LZMAAPI_H
#define FOTA_LZMAAPI_H
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Std_Types.h"
#include "Platform_Types.h"
#include "string.h"
#include "Fota_Cfg.h"
#if (FOTA_LZMA_USED == STD_ON)
#include  "LzmaDec.h"

/*******************************************************************************
**                      Types                                                 **
*******************************************************************************/
#define LZMA_FILESIZE_BYTE 8
#define PROB_BUFFER_SIZE  0x4000u /*0x3F00u*/ /*65024*/
#define DIC_BUFFER_SIZE   0x1000u

#define LZMA_PROP_LC 3U
#define LZMA_PROP_LP 0U
#define LZMA_PROP_PB 2U

#define LZMA_VALID_SIZE_MIN 0x00000001UL /* 1byte */
#define LZMA_VALID_SIZE_MAX 0x10000000UL /* 256 Mbyte */

typedef enum
{
  FOTA_INIT_FAIL,                     /* general fail */
  FOTA_INIT_SEQUENCE_ERR,             /* fuction call sequence error */
  FOTA_INIT_FORMAT_INVALID,           /* data format invalid */
  FOTA_INIT_BLOCK_SIZE_TO_SMALL_ERR,  /* block size too small */
  FOTA_INIT_MEM_ALLOC_FAILED,         /* mem allocation fail */
  FOTA_INIT_OK                        /* ok */
} Fota_DecompInitState;


typedef enum
{
  FOTA_DECOMP_FAIL,                   /* general fail */
  FOTA_DECOMP_SEQUENCE_ERR,			/* decompress sequence fail */
  FOTA_DECOMP_INSIZE_ERR,				/* decode buff error */
  FOTA_DECOMP_REMAINED_INBUFF_OK,     /* remained inbuff */
  FOTA_DECOMP_FINSH_BLOCK_OK,         /* block finished */
  FOTA_DECOMP_FINSH_ALL_OK,           /* decomp finished */
} Fota_DecompSeqState;

typedef enum
{
  FOTA_LZMADECOMPDEFAULT,
  FOTA_LZMADECOMPSETDATAFIRST,        /* general fail */
  FOTA_LZMADECOMPSETDATACONSEQUTE,
  FOTA_LZMDDECOMPGETDATA,
} Fota_DecompProcState;

/* Prototypes */

extern FUNC(Fota_DecompInitState, FOTA_CODE) Fota_LzmaDecompSetDataFirst(
  const Byte *paub_rx_buff,
  UInt32 rul_inDataSize);

extern FUNC(Fota_DecompInitState, FOTA_CODE) Fota_LzmaDecompSetDataConsequte(
  const Byte *paub_rx_buff,
  UInt32 rul_inDataSize);

extern FUNC(Fota_DecompSeqState, FOTA_CODE) Fota_LzmaDecompGetData(
  Byte *paub_out_buff,
  UInt32 *prul_outDataSize);

#define Fota_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Fota_MemMap.h"
extern Byte Prob_Buf[PROB_BUFFER_SIZE];
extern Byte Dictionary[DIC_BUFFER_SIZE];
#define Fota_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Fota_MemMap.h"

#define Fota_START_SEC_CONST_UNSPECIFIED
#include "Fota_MemMap.h"
extern const Byte *paub_CompDataBuff;
#define Fota_STOP_SEC_CONST_UNSPECIFIED
#include "Fota_MemMap.h"

#endif /* FOTA_LZMA_USED == STD_ON */
#endif /* FOTA_LZMAAPI_H */
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
