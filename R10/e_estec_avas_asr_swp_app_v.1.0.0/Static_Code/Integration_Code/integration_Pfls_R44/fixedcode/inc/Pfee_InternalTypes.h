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
**  SRC-MODULE: Pfee_InternalTypes.h                                          **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : P-Fee Driver                                                  **
**                                                                            **
**  PURPOSE   : Pfee Job/Result Definition                                    **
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

#ifndef PFEE_INTERNALTYPES_H
#define PFEE_INTERNALTYPES_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Pfee_Features.h"
#include "Pfee_Cfg.h"
/*******************************************************************************
**                      Version Information                                   **
*******************************************************************************/


/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/
/**
* @brief        Status of Pfee block header
* @api
*/
typedef enum
{
    PFEE_BLOCK_VALID = 0,           /**< @brief Pfee block is valid */
    PFEE_BLOCK_INVALID,             /**< @brief Pfee block is invalid (has been invalidated) */
    PFEE_BLOCK_INCONSISTENT,        /**< @brief Pfee block is inconsistent (contains bogus data) */
    PFEE_BLOCK_HEADER_INVALID,      /**< @brief Pfee block header is garbled */
    PFEE_BLOCK_INVALIDATED,         /**< @brief Pfee block header is invalidated by Pfee_InvalidateBlock(BlockNumber)(not used when
                                      PFEE_BLOCK_ALWAYS_AVAILABLE == STD_OFF) */
    PFEE_BLOCK_HEADER_BLANK,        /**< @brief Fee block header is blank, it is used to mark the end of Fee block header list
                                      when parsing the memory at initialization*/    
    PFEE_BLOCK_NEVER_WRITTEN,         /**< @brief FEE block was never written in data flash */
    PFEE_BLOCK_MAX
} Pfee_BlockStatusType;

typedef enum
{    
    PFEE_JOB_READ, 
#if (PFEE_PFLASH_SUPPORT == STD_ON)     
    PFEE_JOB_READ_DONE,
#endif    
    PFEE_JOB_WRITE,
#if (PFEE_PFLASH_SUPPORT == STD_OFF)      
    PFEE_JOB_WRITE_HEADER,    
    PFEE_JOB_WRITE_DATABLOCK,    
#endif    
    PFEE_JOB_WRITE_TRAILER,    
    PFEE_JOB_WRITE_DONE,    
    PFEE_JOB_WRITE_FAIL,
    PFEE_JOB_WRITE_SWAP_ERASE,
    PFEE_JOB_WRITE_SWAP_MNG,    
    PFEE_JOB_WRITE_SWAP_DONE,  
    PFEE_JOB_INIT_SCAN,      
    PFEE_JOB_DONE,        
    PFEE_JOB_MAX
} Pfee_JobType;


#endif /* PFEE_INTERNALTYPES_H */
