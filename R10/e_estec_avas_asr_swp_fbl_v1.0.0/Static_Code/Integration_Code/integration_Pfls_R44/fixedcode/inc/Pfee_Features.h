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
**  SRC-MODULE: Pfee_Features.h                                               **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : P-Fee Driver                                                  **
**                                                                            **
**  PURPOSE   : Provision of Pfee Featuring                                   **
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

#ifndef PFEE_FEATURES_H
#define PFEE_FEATURES_H


/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Platform_Types.h"
#include "Std_Types.h"
#include "Mem_76_Pfls_Cfg.h"
/*******************************************************************************
**                      Function Prototypes                                   **
*******************************************************************************/


/*******************************************************************************
**                      Version Information                                   **
*******************************************************************************/


/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/
#define PFEE_PFLASH_SUPPORT         STD_ON
#define PFEE_CANCEL_SUPPORT         STD_OFF
#define PFEE_DEV_ERROR_DETECT       STD_OFF
#define PFEE_DEV_PFLS_STUB          STD_OFF
#define PFEE_NOTIFICATION_SUPPORT   STD_OFF
#if (MEM_76_PFLS_USE_MEM_PROCESS_TASK == STD_ON)
    #define PFEE_PFLS_CFG_SUPPORT       STD_OFF
#else
    #define PFEE_PFLS_CFG_SUPPORT       STD_ON
#endif
#define PFEE_MEM_76_PFLS_INTERFACE  STD_ON


#if (PFEE_PFLASH_SUPPORT == STD_OFF)
    #error "PFEE_PFLASH_SUPPORT == STD_OFF - Not Supported"
#endif

#if (PFEE_CANCEL_SUPPORT == STD_ON)
    #error "PFEE_CANCEL_SUPPORT == STD_ON - Not Supported"
#endif

#if (PFEE_DEV_ERROR_DETECT == STD_ON)
    #error "PFEE_DEV_ERROR_DETECT == STD_ON - Not Supported"
#endif

#if (PFEE_NOTIFICATION_SUPPORT == STD_ON)
    #error "PFEE_NOTIFICATION_SUPPORT == STD_ON - Not Supported"
#endif

#if (PFEE_MEM_76_PFLS_INTERFACE == STD_ON)
    #define MEMMAPFILE  "MemMap.h"
#else
    #define MEMMAPFILE  "Btl_MemMap.h"
#endif
#endif /* PFEE_FEATURES_H */
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
