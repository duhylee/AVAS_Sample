/*******************************************************************************
**                                                                            **
**  (C) 2022 HYUNDAI AUTOEVER Co., Ltd.                                       **
**  Confidential Proprietary Information. Distribution Limited.               **
**  Do Not Copy Without Prior Permission                                      **
**                                                                            **
**  SRC-MODULE:                                                               **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : BOOTLOADER                                                    **
**                                                                            **
**  PURPOSE   :          **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                             Revision History                               **
********************************************************************************
** Revision  Date          By           Description                           **
********************************************************************************
** 1.0.0.0   24-Jul-2024   cmk          Initial version                       **
*******************************************************************************/

#ifndef MEM_76_PFLS_FIXED_CALLOUTS_H
#define MEM_76_PFLS_FIXED_CALLOUTS_H

/*******************************************************************************
**                              Include Section                               **
*******************************************************************************/

#include "Std_Types.h"
/*******************************************************************************
**                            Global Data Types                               **
*******************************************************************************/
  /* Os Alarm for trigger PFee Mainfunction */
#define PFEE_OS_ALARM                        (OsAlarm_BSW_PFee_Process)

#define PMEM_FALSE                                       (0U)
#define PMEM_TRUE                                        (1U)

#define PMEM_ZERO                                        (0U)
#define PMEM_ONE                                         (1U)

/*******************************************************************************
**                        Global Function Declaration                         **
*******************************************************************************/
#define MEM_76_PFLS_START_SEC_CODE
#include "MemMap.h"

extern FUNC(void, MEM_76_PFLS_CODE) PMem_Driver_StartUp(void);
TASK( OsTask_BSW_PFee_Process );
#define MEM_76_PFLS_STOP_SEC_CODE
#include "MemMap.h"

#endif /* MEM_76_PFLS_FIXED_CALLOUTS_H */
/*******************************************************************************
**                                End of File                                 **
*******************************************************************************/
