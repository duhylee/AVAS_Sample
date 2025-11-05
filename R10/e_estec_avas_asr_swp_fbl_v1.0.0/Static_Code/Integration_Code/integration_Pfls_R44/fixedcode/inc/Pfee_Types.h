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
**  SRC-MODULE: Pfee_Types.h                                                     **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : P-Fee Driver                                                  **
**                                                                            **
**  PURPOSE   : Provision of declaration of Cfg and Pfee Global Definition    **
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
#ifndef PFEE_TYPES_H
#define PFEE_TYPES_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Pfee_Features.h"
#include "PMemIf_Types.h"

/*******************************************************************************
**                      Version Information                                   **
*******************************************************************************/


/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/
#define PFEE_ZERO   0U
#define PFEE_ONE    1U

#define PFEE_SYNC    PFEE_ONE
#define PFEE_ASYNC   PFEE_ZERO

typedef struct 
{    
    uint16 u16BlockNumber;  /**< @brief Pfee block number */   
    uint16 u16BlockSize;    /**< @brief Size of Pfee block in bytes */    
}_Fee_BlockCfgType_;

typedef struct 
{
    uint32 u32SectorStartAddr;  /**< @brief Start Address of Partition in flash */
    uint32 u32PartitionSize;             /**< @brief Total Size of Partition in flash */
    uint32 u32WritePageSize;             /**< @brief Total Size of Partition in flash */
}_Fee_PartitionCfgType_;

typedef struct 
{   
    uint8 u8PartitionCnt;
    uint8 u8BlockCnt;
    uint16 u16FeeCfgReserved;
    const _Fee_PartitionCfgType_ *const PartitionCfg;       
    const _Fee_BlockCfgType_     *const BlockCfg;    
}_Fee_ConfigType_;

typedef _Fee_BlockCfgType_ Pfee_BlockCfgType;
typedef _Fee_PartitionCfgType_ Pfee_PartitionCfgType;
typedef _Fee_ConfigType_ Pfee_ConfigType;

#endif /* PFEE_TYPES_H */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
