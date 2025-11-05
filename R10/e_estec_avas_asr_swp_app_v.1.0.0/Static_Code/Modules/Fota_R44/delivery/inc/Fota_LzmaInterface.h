/*******************************************************************************
**                                                                            **
**  (C) 2022 HYUNDAI AUTOEVER Corp.                                           **
**  Confidential Proprietary Information. Distribution Limited.               **
**  Do Not Copy Without Prior Permission                                      **
**                                                                            **
**  SRC-MODULE: Fota_LzmaInterface.h                                          **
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
#ifndef FOTA_LZMAINTERFACE_H
#define FOTA_LZMAINTERFACE_H
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Fota_Cfg.h"
#include "Fota_Globals.h"
#if (FOTA_LZMA_USED == STD_ON)
#include "Fota_LzmaApi.h"
#include "Fota_LzmaWrite.h"
#include "Mem_76_Pfls.h"
#include "Fota_PflsInterface.h"

/*******************************************************************************
**                      Types                                                 **
*******************************************************************************/

typedef enum
{
  LZMAFLASH_DEINITIALIZED             = 0,
  LZMAFLASH_INITIALIZED               = 1,
} Fota_LzmaFlash_InitType;

typedef enum
{
  LZMAFLASH_BLOCKSTART               = 0,
  LZMAFLASH_BLOCKCONSECUTE           = 1,
} Fota_LzmaFlash_BlockStartType;

/*******************************************************************************
**                      Configure                                             **
*******************************************************************************/

/*******************************************************************************
**                      Macros                                                **
*******************************************************************************/

/*******************************************************************************
**                        Global Function Declaration                         **
*******************************************************************************/

extern FUNC(void, FOTA_CODE) Fota_LzmaFlashInit(void);
extern FUNC(void, FOTA_CODE) Fota_LzmaFlashDeinit(void);
extern FUNC(void, FOTA_CODE) Fota_LzmaBlockStart(void);

extern FUNC(void, FOTA_CODE) Fota_LzmaFlashMain(void);
extern FUNC(Std_ReturnType, FOTA_CODE) Fota_LzmaWriteRequest(
  VAR(uint32, AUTOMATIC) rul_WriteStartAddr,
  P2CONST(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) rup_Write_buff,
  VAR(uint32, AUTOMATIC) rul_write_size);

extern FUNC(Mem_76_Pfls_JobResultType, FOTA_CODE) Fota_LzmaWriteResult(void);

extern FUNC(void, FOTA_CODE) Fota_LzmaCancelReq(void);

#endif /* FOTA_LZMA_USED == STD_ON */
#endif /* FOTA_LZMAINTERFACE_H */
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
