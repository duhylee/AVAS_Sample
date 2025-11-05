/*******************************************************************************
**                                                                            **
**  (C) 2022 HYUNDAI AUTOEVER Corp.                                           **
**  Confidential Proprietary Information. Distribution Limited.               **
**  Do Not Copy Without Prior Permission                                      **
**                                                                            **
**  SRC-MODULE: Fota_LzmaWrite.h                                              **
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
** 1.0.0.0   25-Sep-2024   cmk            Initial version                     **
*******************************************************************************/
#ifndef FOTA_LZMAWRITE_H
#define FOTA_LZMAWRITE_H
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Fota_Cfg.h"
#if (FOTA_LZMA_USED == STD_ON)

/*******************************************************************************
**                      Macros                                                **
*******************************************************************************/
#define LZMADECMPMAXCNT    5000U
#define LZMADECOMPBUFFSIZE FOTA_LZMA_DECOMP_BUFF_SIZE
#define LZMAPAGESIZE       512U /*CFLASH_PAGE_SIZE*/

/*******************************************************************************
**                      Types                                                **
*******************************************************************************/

typedef enum
{
  LZMACODEFLASH_WRITE_FIRSTBLOCK                = 0,
  LZMACODEFLASH_WRITE_CONSECUTEBLOCK            = 1,
} Fota_LzmaWrite_FirstBlockFlagType;

typedef struct _tag_lzma_write_cmd {
  uint32 rul_LzmaWriteaddr;
  uint32 rul_LzmaWritecnt;
  const uint8* rup_LzmaWritebuff;
  Fota_LzmaWrite_FirstBlockFlagType LzmaCodeFlash_WriteFirstBlockFlag;
} Fota_LzmaWrite_CmdType;

/*******************************************************************************
**                      enum                                                  **
*******************************************************************************/

typedef enum
{
  LZMACODEFLASH_STAT_INACTIVE             = 0,
  LZMACODEFLASH_STAT_START                = 1, /* Decomp Set data */
  LZMACODEFLASH_STAT_WRITE_SEND_CMD       = 2, /* Decomp Get data and Write request */
  LZMACODEFLASH_STAT_WRITE_CHK_REMAIN     = 3, /* Write check and decomp again */
  LZMACODEFLASH_STAT_WRITE_CHK_FINAL      = 4, /* write check */
  LZMACODEFLASH_STAT_END                  = 5,
  LZMACODEFLASH_STAT_ERR                  = 6
} Fota_LzmaWrite_StatType;

/* Report Lzma Decomp and Flashing after execution */
typedef enum
{
  LZMACODEFLASH_WRITE_REPORT_WAIT               = 0,
  LZMACODEFLASH_WRITE_REPORT_FINISHED           = 1,
  LZMACODEFLASH_WRITE_REPORT_ERR                = 2,
} Fota_LzmaWrite_ReportType;

/* Result of Lzma Decomp and Flashing before execution */
typedef enum
{
  LZMACODEFLASH_WRITE_OK                        = 0,
  LZMACODEFLASH_WRITE_ERR                       = 1,
} Fota_LzmaWrite_ReturnType;

typedef enum
{
  LZMACODEFLASH_WRITE_CANCEL_OFF        		= 0,
  LZMACODEFLASH_WRITE_CANCEL_ON         		= 1,
} Fota_LzmaWrite_CancelStatType;

/*******************************************************************************
**                             Global Variables                               **
*******************************************************************************/

#define Fota_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Fota_MemMap.h"
extern Fota_LzmaWrite_CmdType    gstLzmaCodeFlashWriteCmd;
#define Fota_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Fota_MemMap.h"

/*******************************************************************************
**                        Global Function Declaration                         **
*******************************************************************************/

extern FUNC(void, FOTA_CODE) Fota_LzmaCodeFlashWriteInit(void);
extern FUNC(void, FOTA_CODE) Fota_LzmaCodeFlashWriteMain(void);
extern FUNC(Fota_LzmaWrite_ReturnType, FOTA_CODE) Fota_LzmaCodeFlashWriteStart(void);
extern FUNC(Fota_LzmaWrite_ReportType, FOTA_CODE) Fota_LzmaCodeFlashWriteResultChk(void);
extern FUNC(void, FOTA_CODE) Fota_LzmaCodeFlashWriteCancelReq(Fota_LzmaWrite_CancelStatType reqType);

#endif /* FOTA_LZMA_USED == STD_ON */
#endif /* FOTA_LZMAWRITE_H */
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
