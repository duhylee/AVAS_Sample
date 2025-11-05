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
**  SRC-MODULE: Os_PortTypes.h                                                **
**                                                                            **
**  TARGET    : CYTXXX                                                        **
**                                                                            **
**  PRODUCT   : AUTOSAR OS                                                    **
**                                                                            **
**  PURPOSE   : Header file for CYTXXX related register                       **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]:       Yes                                    **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]:    No                                     **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date           By            Description                         **
********************************************************************************
** 2.0.0_HF2 13-Jun-2025    JH.Lee       Jira    CP44STD-5505                 **
** 2.0.0     07-Mar-2025    HJKim        Jira    CP44-12057                   **
** 1.0.0     13-Jun-2022    TinHV        Redmine #24717                       **
*******************************************************************************/

#ifndef OS_PORTTYPES_H
#define OS_PORTTYPES_H

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-begin MISRA-C3:D4.8 [Justified:Low] "Reviewed and tested code" */
/* polyspace-begin MISRA-C3:2.4 [Justified:Low] "Tags may be used for cross reference" */
/* polyspace-begin MISRA-C3:2.5 [Justified:Low] "Informative macro is defined" */
/* polyspace-begin MISRA-C3:D4.9 [Justified:Low] "Function like macro is used to improve performance" */
/* polyspace-begin CERT-C:PRE00-C [Not a defect:Low] "Function like macro is used to improve performance" */
/* polyspace-begin MISRA-C3:8.5 [Justified:Low] "Redundant declaration for generated code" */

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Os_Arch_Types.h"
#include "Os_Arch_Ram.h"
#include "Os_Arch_SystemCall.h"
#include "Os_Arch_Context.h"
#include "Os_Arch_Init.h"
#include "Os_Arch_Interrupt.h"
#include "Os_Arch_Timer.h"

#if (OS_MULTICORE == STD_ON)
#include "Os_Arch_Multicore.h"
#endif
#if (OS_TIMING_PROTECTION == STD_ON)
#include "Os_Arch_TimingProtection.h"
#endif
#if((OS_MEMORY_PROTECTION == STD_ON) || ((OS_CAT2_ISR_COUNT != OS_ZERO) && (OS_APPLICATION == STD_ON)))
#include "Os_Arch_MemPro.h"
#endif
#include "Os_Arch_Idle.h"
/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/

#endif /* End of ifndef OS_PORTTYPES_H */

/*******************************************************************************
**              PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-end MISRA-C3:D4.8 */
/* polyspace-end MISRA-C3:2.4 [Justified:Low] "Tags may be used for cross reference" */
/* polyspace-end MISRA-C3:2.5 [Justified:Low] "Informative macro is defined" */
/* polyspace-end CERT-C:PRE00-C [Not a defect:Low] "Function like macro is used to improve performance" */
/* polyspace-end MISRA-C3:D4.9 [Justified:Low] "Function like macro is used to improve performance" */
/* polyspace-end MISRA-C3:8.5 [Justified:Low] "Redundant declaration for generated code" */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
