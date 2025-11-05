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
**  SRC-MODULE: Pfee_SharedType.h                                               **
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

#ifndef PFEE_SHARED_H
#define PFEE_SHARED_H


/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Platform_Types.h"
#include "Std_Types.h"

/*******************************************************************************
**                      Function Prototypes                                   **
*******************************************************************************/


/*******************************************************************************
**                      Version Information                                   **
*******************************************************************************/


/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/
#if defined(__GHS__)
    #define PFEE__SHARED_ALIGNED__PACKED __attribute__((aligned(4), packed))  
#elif defined(__TASKING__)
    #define PFEE__SHARED_ALIGNED__PACKED 
    #pragma pack 0    
#else
    #error "Compiler is not defined"
#endif

#define SHARED_STATIC_ASSERT(condition) extern uint32 SHARED_CHECK_TYPE_SIZE[(condition) ? 1 : -1]

#define SHARED_PFEE_LENGTH      80U
#define SHARED_SYNC_INFO_MAX    4U
#define SHARED_SECURITY_LV_MAX  64U

typedef struct PFEE__SHARED_ALIGNED__PACKED{
    uint32 au32SyncInfo[SHARED_SYNC_INFO_MAX];      /* Information for determining the latest data */
    uint8 au8SALvAttCnt[SHARED_SECURITY_LV_MAX];    /* Attem Cnt for each Security Lv */
}_SharedSecurityLevelAttCntType_;

typedef _SharedSecurityLevelAttCntType_ SharedSecurityLevelAttCntType;

SHARED_STATIC_ASSERT(sizeof(_SharedSecurityLevelAttCntType_) == SHARED_PFEE_LENGTH);

#if defined(__GHS__)
    /* Nothing */
#elif defined(__TASKING__)    
    #pragma pack restore
#else
    #error "Compiler is not defined"
#endif

#endif /* PFEE_SHARED_H */
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
