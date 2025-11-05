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
**  SRC-MODULE: Os_Arch_PowerManagerment.c                                    **
**                                                                            **
**  TARGET    : TriCore 1.6.2 (AURIX 2G)                                      **
**                                                                            **
**  PRODUCT   : AUTOSAR OS                                                    **
**                                                                            **
**  PURPOSE   : Provision of power management specific functionality          **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: yes                                          **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date          By               Description                       **
********************************************************************************
** 2.0.0_HF2 13-Jun-2025    JH.Lee       Jira    CP44STD-5505                 **
** 2.0.0     07-Mar-2025    HJKim        Jira    CP44-12057                   **
** 1.0.0     11-Jen-2023    HGKim        Jira    CP44-1488                    **
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-begin RTE: ABS_ADDR  [Justified:Low] "Absolute address is needed to access MCU register" */
/* polyspace-begin RTE:IDP [Not a defect:Low] "configured memory access index" */
/* polyspace-begin RTE:OBAI [Not a defect:Low] "configured array index" */
/* polyspace-begin MISRA-C:10.1 [Justified:Low] "It is used for consistency" */
/* polyspace-begin MISRA-C:11.3 [Justified:Low] "For implementation, conversion from function pointer to void pointer is needed to represent function address" */
/* polyspace-begin MISRA-C3:20.1 [Justified:Low] "see SWS_MemMap_00003 of AUTOSAR" */

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Os_InternalTypes.h"     /* Os InternalTypes header file */
#include "Os_PortTypes.h"         /* Os PortTypes header file */
#include "Os_Arch_Multicore.h"    /* Os Multi-core header file */
#include "Os_Arch_Context.h"
#include "Os_Arch_Idle.h" /* Os Power management header file */

/*******************************************************************************
**                      Version Information                                   **
*******************************************************************************/

/*******************************************************************************
**                      Version Check                                         **
*******************************************************************************/

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#define OS_START_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"
/*******************************************************************************
** Function Name        : Os_EnterIdle                                        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function used to perform idle mode             **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : IdleMode                                            **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : NA                                                  **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_Halt()                                           **
*******************************************************************************/
FUNC(void, OS_CODE) Os_EnterIdle(IdleModeType IdleMode)
{
  /* Checking the real of Idle Mode */
  switch(IdleMode)
  {
    case IDLE_NO_HALT:
      /* Do Nothing */
      break;

    case IDLE_CS_HALT:
      Os_Halt();
      break;

    default:
      /* Do Nothing */
      break;
  }
}
#define OS_STOP_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

/*******************************************************************************
**              PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                  **
*******************************************************************************/
/* polyspace-end RTE: ABS_ADDR  [Justified:Low] "Absolute address is needed to access MCU register" */
/* polyspace-end RTE:IDP [Not a defect:Low] "configured memory access index" */
/* polyspace-end RTE:OBAI [Not a defect:Low] "configured array index" */
/* polyspace-end MISRA-C:10.1 [Justified:Low] "It is used for consistency" */
/* polyspace-end MISRA-C:11.3 [Justified:Low] "For implementation, conversion from function pointer to void pointer is needed to represent function address" */
/* polyspace-end MISRA-C3:20.1 [Justified:Low] "see SWS_MemMap_00003 of AUTOSAR" */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
