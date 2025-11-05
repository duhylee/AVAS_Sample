/*******************************************************************************
**                                                                            **
**  (C) 2021 HYUNDAI AUTOEVER Corp.                                           **
**  Confidential Proprietary Information. Distribution Limited.               **
**  This source code is permitted to be used only in projects contracted      **
**  with Hyundai Autoever, and any other use is prohibited.                   **
**  If you use it for other purposes or change the source code,               **
**  you may take legal responsibility.                                        **
**  In this case, There is no warranty and technical support.                 **
**                                                                            **
**  SRC-MODULE: PMemIf_Types.h                                                 **
**                                                                            **
**  TARGET    : ALL                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR Memory Abstraction Interface Module                   **
**                                                                            **
**  PURPOSE   :  Provision of Type Definitions                                **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: no                                           **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date          By               Description                       **
********************************************************************************
** 1.0.0     08-Aug-2024   CY Song          Initial Version                   **
*******************************************************************************/
#ifndef PMEMIF_TYPES_H
#define PMEMIF_TYPES_H

#include "Pfee_Features.h"
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/

/*******************************************************************************
**                      Version Information                                   **
*******************************************************************************/

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/

/* Type definition for MEMIF status types */
typedef enum
{
  PMEMIF_UNINIT = 0,
  PMEMIF_IDLE,
  PMEMIF_BUSY,
  PMEMIF_BUSY_INTERNAL
}PMemIf_StatusType;

/* Type definition for MEMIF job result types */
typedef enum
{
  PMEMIF_JOB_OK = 0,
  PMEMIF_JOB_FAILED,
  PMEMIF_JOB_PENDING,
  PMEMIF_JOB_CANCELED,
  PMEMIF_BLOCK_INCONSISTENT,
  PMEMIF_BLOCK_INVALID
}PMemIf_JobResultType;

/* Type definition for MEMIF mode types */
typedef enum
{
  PMEMIF_MODE_SLOW = 0,
  PMEMIF_MODE_FAST
}PMemIf_ModeType;

#endif /* PMEMIF_TYPES_H */
/*******************************************************************************
**                     End of File                                            **
*******************************************************************************/
