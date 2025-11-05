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
**  SRC-MODULE: Pfee_LogicIf.h                                                **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : P-Fee Driver                                                  **
**                                                                            **
**  PURPOSE   : Extern Pfee_Logic APIs for Pfee.c                             **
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
** 1.0.0    24-07-2024    LMT          CP44-10815                             **
*******************************************************************************/

#ifndef PFEE_LOGICINTERFACE_H
#define PFEE_LOGICINTERFACE_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Pfee_Features.h"

/*******************************************************************************
**                      Version Information                                   **
*******************************************************************************/

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/
#define MEM_76_PFLS_START_SEC_CODE
#include MEMMAPFILE

extern Std_ReturnType PFLogic_Init(const Pfee_ConfigType * const ConfigPtr);
extern Std_ReturnType PFLogic_WriteDataBlockHead(uint16 u16BlockNum);
extern Std_ReturnType PFLogic_WriteDataBlockBody(uint16 u16BlockNum, const uint8 * const pu8Data);
extern Std_ReturnType PFLogic_WriteDataBlockTrailer(uint16 u16BlockNum);
extern Std_ReturnType PFLogic_ReadBlockReq(uint16 u16BlockNumber, uint16 u16BlockOffset, const uint8 * const pu8DataBufferPtr, uint16 u16Len);
extern Std_ReturnType PFLogic_GetBlockStatus(uint16 u16BlockNumber, Pfee_BlockStatusType *pBlockStatus);
extern Std_ReturnType PFLogic_ReadBlockDone(uint16 u16BlockNumber, uint16 u16BlockOffset, uint8 * const pu8DataBufferPtr, uint16 u16Len);
extern void PFLogic_WriteBlockDone(void);
extern Std_ReturnType PFLogic_IsBlockWritable(void);
extern PMemIf_JobResultType PFLogic_GetJobResult(void);
extern Std_ReturnType PFLogic_PartitionErase(uint8 u8PartitionId);
extern Std_ReturnType PFLogic_SwapNextPartitionMngWrite(void);
extern void PFLogic_SwapNextPartitionDone(void);
extern uint8 PFLogic_GetCurrentPatition(void);
extern uint8 PFLogic_GetNextPatition(uint8 u8PartitionId);
extern Std_ReturnType PFLogic_GetMngStatus(void);

#define MEM_76_PFLS_STOP_SEC_CODE
#include MEMMAPFILE

#endif /* PFEE_LOGICINTERFACE_H */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
