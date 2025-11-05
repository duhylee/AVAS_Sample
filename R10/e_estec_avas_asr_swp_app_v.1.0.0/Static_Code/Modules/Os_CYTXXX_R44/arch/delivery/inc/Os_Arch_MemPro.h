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
**  SRC-MODULE: Os_Arch_MemPro.h                                              **
**                                                                            **
**  TARGET    : CYTXXX                                                        **
**                                                                            **
**  PRODUCT   : AUTOSAR OS                                                    **
**                                                                            **
**  PURPOSE   : Header file for CYTXXX related memory protection API          **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]:     Yes                                      **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]:  No                                       **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date           By            Description                         **
********************************************************************************
** 2.0.0_HF2 13-Jun-2025    JH.Lee       Jira    CP44STD-5505                 **
** 2.0.0     07-Mar-2025    HJKim        Jira    CP44-12057                   **
** 1.0.1     16-Feb-2024    HGKim        Jira    CP44-4415                    **
** 1.0.0     01-Sep-2023    HGKim        Jira    CP44-1488                    **
*******************************************************************************/
#ifndef OS_ARCH_MEMPRO_H_
#define OS_ARCH_MEMPRO_H_

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-begin MISRA-C3:2.5 [Justified:Low] "Macro is used for memory mapping" */

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Os_Arch_Regs.h"
#include "Os_Arch_Interrupt.h"

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/

#if (OS_MEMORY_PROTECTION == STD_ON)
#define OS_START_SEC_CONST_ASIL_D_GLOBAL_UNSPECIFIED
#include "MemMap.h"
extern CONST(Tdd_Os_MemoryBlock, OS_CONST) Os_GaaStaticMemBlock[];
#define OS_STOP_SEC_CONST_ASIL_D_GLOBAL_UNSPECIFIED
#include "MemMap.h"
#endif /*#if (OS_MEMORY_PROTECTION == STD_ON)*/

#if (OS_MEMORY_PROTECTION == STD_ON)
#define OS_START_SEC_CONST_ASIL_D_GLOBAL_32
#include "MemMap.h"
extern CONST(uint32, OS_CONST) Os_MemBlk_Count;
#define OS_STOP_SEC_CONST_ASIL_D_GLOBAL_32
#include "MemMap.h"
#endif /*#if (OS_MEMORY_PROTECTION == STD_ON)*/

/*******************************************************************************
**                      Function Prototypes                                   **
*******************************************************************************/

#if(OS_MEMORY_PROTECTION == STD_ON)
extern FUNC(void, OS_CODE) Os_HandleMemoryBlock(P2CONST(Tdd_Os_StaticTask,
    AUTOMATIC, OS_CONST) LpStaticTask);
extern FUNC(void, OS_CODE) Os_InitializeDedicatedMemBlock(void);

#if (OS_SCALABILITY_CLASS >= OS_SC3)
extern FUNC(AccessType, OS_CODE) Os_CheckMemoryAccessService(ObjectTypeType
        LddTaskID, MemoryStartAddressType LddStartAddr, MemorySizeType LulSize);
#endif
#endif /* End of if (OS_MEMORY_PROTECTION == STD_ON) */
#if((OS_CAT2_ISR_COUNT != OS_ZERO) && (OS_APPLICATION == STD_ON))
extern FUNC(void, OS_CODE) Os_DisableAppInterrupts(ApplicationType Application);
extern FUNC(void, OS_CODE) Os_EnableAppInterrupts(void);
#endif

#endif /* OS_ARCH_MEMPRO_H_ */

/*******************************************************************************
**              PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-end MISRA-C3:2.5 [Justified:Low] "Macro is used for memory mapping" */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
