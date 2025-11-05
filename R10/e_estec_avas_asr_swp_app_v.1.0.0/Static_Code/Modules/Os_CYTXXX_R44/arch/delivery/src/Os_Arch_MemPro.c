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
**  SRC-MODULE: Os_Arch_MemPro.c                                              **
**                                                                            **
**  TARGET    : CYTXXX                                                       **
**                                                                            **
**  PRODUCT   : AUTOSAR OS                                                    **
**                                                                            **
**  PURPOSE   : Provision of memory protection specific functionality         **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: Yes                                          **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: No                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date           By            Description                         **
********************************************************************************
** 2.0.0     17-Apr-2025    HJKim        Jira    CP44-                        **
** 2.0.0     07-Mar-2025    HJKim        Jira    CP44-12057                   **
** 1.0.1     16-Feb-2024    HGKim        Jira    CP44-4415                    **
** 1.0.0     01-Sep-2023    HGKim        Jira    CP44-1488                    **
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-begin RTE:NIV [Justified:Low] "Variable initialized at other location" */
/* polyspace-begin RTE:ABS_ADDR [Justified:Low] "MCU register access" */
/* polyspace-begin RTE:IDP [Justified:Low] "Configured memory access index" */
/* polyspace-begin MISRA-C3:2.5 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-begin MISRA-C3:5.4 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-begin MISRA-C3:11.3 [Justified:Low] "Cast is needed for implementation" */
/* polyspace-begin MISRA-C3:11.4 [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-begin ISO-17961:intptrconv [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-begin MISRA-C3:11.5 [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-begin MISRA-C3:11.8 [Justified:Low] "Cast is needed for implementation" */
/* polyspace-begin MISRA-C3:18.4 [Justified:Low] "Operators on pointer is used for better performance" */
/* polyspace-begin MISRA-C3:20.1 [Justified:Low] "Macro is used for memory mapping" */

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Os_PortTypes.h"         /* Os PortTypes header file */
#include "Os_Ram.h"               /* Os Ram header file */
#if (OS_MEMORY_PROTECTION == STD_ON)
#include "Os_Application.h"       /* Os Application header file */
#include "Os_kernel.h"
#endif
#include "Os_Arch_Interrupt.h"    /* Os Interrupt header file */
#include "Os_Arch_Multicore.h"    /* Os Multi-core header file */
#if (OS_MULTICORE == STD_ON)
#include "Os_MulticoreMessage.h"
#endif
#include "Os_Arch_Regs.h"
#include "Os_Arch_MemPro.h"

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#define OS_START_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

#if(OS_MEMORY_PROTECTION == STD_ON)
static FUNC(void, OS_CODE) Os_EnableMPU(void);
static FUNC(void, OS_CODE) Os_DisableMPU(void);
#if(OS_APP_MEMBLK_CNT != OS_ZERO)
static FUNC(void, OS_CODE) Os_EnableMemBlock(ApplicationType LddAppId);
static FUNC(void, OS_CODE) Os_DisableMemBlock(ApplicationType LddAppId);
#endif
static FUNC(void, OS_CODE) Os_InitSpvsrMemBlock(void);
static FUNC(void, OS_CODE) Os_InitializeStackMemoryBlock(uint32 LulStackIndex);
static FUNC(os_cy_en_mpu_region_size_t, OS_CODE) Os_ConvMpuRegion(uint32 LulSize);
static FUNC(os_cy_en_mpu_status_t, OS_CODE) Os_SetMpuRegion(
                                                      const uint32 LuiRegionNumber, 
                                                      const uint32 LuiRegionBaseAddress, 
                                                      const uint32 LuiRegionSizeAndEnable);
#endif
#if (OS_SCALABILITY_CLASS >= OS_SC3)
FUNC(AccessType, OS_CODE) Os_CheckMemoryRWPermission(uint8 LucStartIndex, 
                                                     uint8 LucEndIndex, 
                                                     uint32 LulTagetAddr, 
                                                     MemorySizeType LulSize);
FUNC(AccessType, OS_CODE) Os_CheckMemoryTrustedRWPermission(uint8 LucStartIndex, 
                                                     uint8 LucEndIndex, 
                                                     uint32 LulTagetAddr, 
                                                     MemorySizeType LulSize);
#endif

/*******************************************************************************
** Function Name        : Os_DisableAppInterrupts                             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is called to Disable All interrupts of**
**                        current application.                                **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : Application - Application ID                        **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : StartOs() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaISRPriority                                   **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
#if((OS_CAT2_ISR_COUNT != OS_ZERO) && (OS_APPLICATION == STD_ON))
FUNC(void, OS_CODE) Os_DisableAppInterrupts (ApplicationType Application)
{
  P2CONST(Tdd_Os_ISRPriority, AUTOMATIC, OS_PRIVATE_CONST)LpISRPriority;
  uint32 LucCount;
  LucCount = Os_ISR_Count;

  while(LucCount != OS_ZERO)
  {
    LucCount--;
    /* Take a pointer to the structure */
    LpISRPriority = &Os_GaaISRPriority[LucCount];
    /* Check if the interrupt is category 2 and it belongs to current
      application */
    if((LpISRPriority->ucISRType == OS_CAT2_ISR) &&
                                        (LpISRPriority->ddAppId == Application))
    {
      Os_IntSetDisable((uint32)(LpISRPriority->pICRAddress)
                                                         - OS_ARM_M_IRQ_IPR_START);
    }
  }
}
#endif

/*******************************************************************************
** Function Name        : Os_EnableAppInterrupts                              **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is called to Enable All interrupts of **
**                        current application.                                **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : StartOs() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaISRPriority, Os_GddAppId                      **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
#if((OS_CAT2_ISR_COUNT != OS_ZERO) && (OS_APPLICATION == STD_ON))
FUNC(void, OS_CODE) Os_EnableAppInterrupts (void)
{
  P2CONST(Tdd_Os_ISRPriority, AUTOMATIC, OS_PRIVATE_CONST)LpISRPriority;
  uint32 LucCount;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  /* Get the current core ID */
  OS_GET_CORE_ID(OS_CORE_ID);
  LucCount = Os_ISR_Count;
  while(LucCount != OS_ZERO)
  {
    LucCount--;
    /* Take a pointer to the structure */
    LpISRPriority = &Os_GaaISRPriority[LucCount];
    /* Check if the interrupt is category 2 and it belongs to current
      application */
    if((LpISRPriority->ucISRType == OS_CAT2_ISR) &&
                           (LpISRPriority->ddAppId == Os_GddAppId[OS_CORE_ID]))
    {
      Os_IntSetEnable((uint32)(LpISRPriority->pICRAddress) -
                                                           OS_ARM_M_IRQ_IPR_START);
    }
  }
}
#endif
/*******************************************************************************
** Function Name        : Os_EnableMPU                                        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is used to enable or disable MPU      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LblEnable                                           **
**                                    : OS_TRUE - Enable                      **
**                                    : OS_FALSE - Disable                    **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
#if (OS_MEMORY_PROTECTION == STD_ON)
static FUNC(void, OS_CODE) Os_EnableMPU(void)
{
  /* polyspace-begin MISRA-C3:D4.3,1.1 [Justified:Low] "need to use assembly code" */
  /* Ensure all memory accesses are completed before new memory access is committed */
  __DSB();

  /* Enable the MPU */
  OS_MPU.ulCtrl |= OS_MPU_CTRL_ENABLE_MSK;

  /* Ensure all memory accesses are completed before next instruction is executed */
  __DSB();

  /* Flush the pipeline and ensure all previous instructions are completed before executing new instructions */
  __ISB();
  /* polyspace-end MISRA-C3:D4.3,1.1 [Justified:Low] "need to use assembly code" */
}
#endif

/*******************************************************************************
** Function Name        : Os_DisableMPU                                       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is used to enable or disable MPU      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LblEnable                                           **
**                                    : OS_TRUE - Enable                      **
**                                    : OS_FALSE - Disable                    **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
#if (OS_MEMORY_PROTECTION == STD_ON)
static FUNC(void, OS_CODE) Os_DisableMPU(void)
{
  /* Ensure all memory accesses are completed before new memory access is committed */
  /* polyspace-begin MISRA-C3:D4.3,1.1 [Justified:Low] "need to use assembly code" */
  __DSB();

  /* Disable the MPU */
  OS_MPU.ulCtrl &= (~OS_MPU_CTRL_ENABLE_MSK);

  /* Ensure all memory accesses are completed before next instruction is executed */
  __DSB();

  /* Flush the pipeline and ensure all previous instructions are completed before executing new instructions */
  __ISB();
   /* polyspace-end MISRA-C3:D4.3,1.1 [Justified:Low] "need to use assembly code" */
}
#endif

/*******************************************************************************
** Function Name        : Os_EnableMemBlock                                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function enables the MPU regions belonging     **
**                        to an OS-Application                                **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LblEnable - Id of an OS-Application                 **
**                                    (range : 0 ~ OS_APPLICATION_COUNT - 1)  **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaStaticApplication, Os_GaaStaticMemBlock       **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        __DSB(), __ISB()                                    **
*******************************************************************************/
#if ((OS_MEMORY_PROTECTION == STD_ON) && (OS_APP_MEMBLK_CNT != OS_ZERO))
static FUNC(void, OS_CODE) Os_EnableMemBlock(ApplicationType LddAppId)
{
  volatile uint8 LucIndex;
  volatile uint8 LucCount;
  volatile uint8 LucMemBlkIdx;

  LucMemBlkIdx = Os_GaaStaticApplication[LddAppId].ucBaseMemBlockIndex;
  LucCount = Os_GaaStaticApplication[LddAppId].ucNoOfMemBlk;
  /* polyspace +2 CERT-C:EXP30-C [Justified:Low] "This code is verified manually and has no impact" */
  /* polyspace +1 MISRA-C3:13.2 [Justified:Low] "This code is verified manually and has no impact" */
  for(LucIndex = LucMemBlkIdx; LucIndex < (LucMemBlkIdx + LucCount); LucIndex++)
  /* polyspace-begin CERT-C:ARR30-C [Justified:Low] "The implementation has been tested many time by IT and QT, the violation does not impact to the use of the module" */
  /* polyspace-begin DEFECT:OUT_BOUND_ARRAY [Justified:Low] "The implementation has been tested many time by IT and QT, the violation does not impact to the use of the module" */
  /* polyspace-begin MISRA-C3:18.1 [Justified:Low] "The implementation has been tested many time by IT and QT, the violation does not impact to the use of the module" */
  {
    (void)Os_SetMpuRegion(Os_GaaStaticMemBlock[LucIndex].ddRegionNumber, 
                    Os_GaaStaticMemBlock[LucIndex].ddRegionBaseAddress, 
                    Os_GaaStaticMemBlock[LucIndex].ddRegionSizeAndEnable);
  }
  /* polyspace-end MISRA-C3:18.1 [Justified:Low] "The implementation has been tested many time by IT and QT, the violation does not impact to the use of the module" */
  /* polyspace-end DEFECT:OUT_BOUND_ARRAY [Justified:Low] "The implementation has been tested many time by IT and QT, the violation does not impact to the use of the module" */
  /* polyspace-end CERT-C:ARR30-C [Justified:Low] "The implementation has been tested many time by IT and QT, the violation does not impact to the use of the module" */
}
#endif

/*******************************************************************************
** Function Name        : Os_DisableMemBlock                                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function disables the MPU regions belonging    **
**                        to an OS-Application                                **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LddAppId - Id of an OS-Application                  **
**                                   (range : 0 ~ OS_APPLICATION_COUNT - 1)   **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaStaticApplication, Os_GaaStaticMemBlock       **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        __DSB(), __ISB()                                    **
*******************************************************************************/
#if ((OS_MEMORY_PROTECTION == STD_ON) && (OS_APP_MEMBLK_CNT != OS_ZERO))
static FUNC(void, OS_CODE) Os_DisableMemBlock(ApplicationType LddAppId)
{
  volatile uint8 LucIndex;
  volatile uint8 LucCount;
  volatile uint8 LucMemBlkIdx;

  LucMemBlkIdx = Os_GaaStaticApplication[LddAppId].ucBaseMemBlockIndex;
  LucCount = Os_GaaStaticApplication[LddAppId].ucNoOfMemBlk;
  /* polyspace +2 CERT-C:EXP30-C [Justified:Low] "This code is verified manually and has no impact" */
  /* polyspace +1 MISRA-C3:13.2 [Justified:Low] "This code is verified manually and has no impact" */
  for(LucIndex = LucMemBlkIdx; LucIndex < (LucMemBlkIdx + LucCount); LucIndex++)
  /* polyspace-begin CERT-C:ARR30-C [Justified:Low] "The implementation has been tested many time by IT and QT, the violation does not impact to the use of the module" */
  /* polyspace-begin MISRA-C3:18.1 [Justified:Low] "The implementation has been tested many time by IT and QT, the violation does not impact to the use of the module" */
  /* polyspace-begin DEFECT:OUT_BOUND_ARRAY [Justified:Low] "The implementation has been tested many time by IT and QT, the violation does not impact to the use of the module" */
  {
    (void)Os_SetMpuRegion(Os_GaaStaticMemBlock[LucIndex].ddRegionNumber, 
                    (Os_GaaStaticMemBlock[LucIndex].ddRegionBaseAddress), 
                    Os_GaaStaticMemBlock[LucIndex].ddRegionSizeAndEnable & (~OS_MPU_RASR_ENABLE_MSK));
  }
  /* polyspace-end DEFECT:OUT_BOUND_ARRAY [Justified:Low] "The implementation has been tested many time by IT and QT, the violation does not impact to the use of the module" */
  /* polyspace-end MISRA-C3:18.1 [Justified:Low] "The implementation has been tested many time by IT and QT, the violation does not impact to the use of the module" */
  /* polyspace-end CERT-C:ARR30-C [Justified:Low] "The implementation has been tested many time by IT and QT, the violation does not impact to the use of the module" */
}
#endif

/*******************************************************************************
** Function Name        : Os_InitializeStackMemoryBlock                       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is used to initialize MPU region of   **
**                        the stack memory.                                   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LulStackIndex - Index of stack info array           **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : Address must be aligned 32byte                      **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaStack                                         **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_ConvMpuRegion(), Os_SetMpuRegion()               **
*******************************************************************************/
#if (OS_MEMORY_PROTECTION == STD_ON)
static FUNC(void, OS_CODE) Os_InitializeStackMemoryBlock(uint32 LulStackIndex)
{
  volatile Os_Reg32 LulRegionBaseAddress;
  volatile Os_Reg32 LulRegionSizeAndEnable;
  volatile os_cy_en_mpu_region_size_t LddRegSize;
  volatile uint32 LulStackSize;

  LulRegionBaseAddress = (Os_Reg32)Os_GaaStack[LulStackIndex].pStackArea;

  /* LulStackSize should be power of 2 */
  LulStackSize = Os_GaaStack[LulStackIndex].usStackSize * sizeof(Os_StackType);
  /* polyspace +2 CERT-C:EXP30-C [Justified:Low] "This code is verified manually and has no impact" */
  /* polyspace +1 MISRA-C3:13.2 [Justified:Low] "This code is verified manually and has no impact" */
  LddRegSize = Os_ConvMpuRegion(LulStackSize);

  LulRegionSizeAndEnable = ((uint32) LddRegSize |
                            (uint32) OS_CY_MPU_ACCESS_P_FULL_ACCESS |
                            (uint32) OS_CY_MPU_ATTR_NORM_MEM_WB |
                            (uint32) OS_CY_MPU_INST_ACCESS_DIS |
                            (uint32) 0x0 |
                            (uint32) OS_CY_MPU_ENABLE);
  /* polyspace +2 CERT-C:EXP30-C [Justified:Low] "This code is verified manually and has no impact" */
  /* polyspace +1 MISRA-C3:13.2 [Justified:Low] "This code is verified manually and has no impact" */
  (void)Os_SetMpuRegion(OS_MPU_REGION_STACK, LulRegionBaseAddress, LulRegionSizeAndEnable);
}
#endif

/*******************************************************************************
** Function Name        : Os_InitSpvsrMemBlock                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service is used to Initialize and access       **
**                        the supervisor memory block                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : Address must be aligned 32byte                      **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaStaticMemBlock                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_SetMpuRegion(),                                  **
**                        Os_EnableMPU(), Os_DisableMPU()                     **
*******************************************************************************/
#if (OS_MEMORY_PROTECTION == STD_ON)
static FUNC(void, OS_CODE) Os_InitSpvsrMemBlock(void)
{
  volatile uint8 LucIdx;

  for (LucIdx = 0u; LucIdx < Os_MemBlk_Count; LucIdx++)
  {
    /* polyspace +1 MISRA-C3:14.3 CWE:571 [Justified:Low] "condition is depend on configuration" */
    if (Os_GaaStaticMemBlock[LucIdx].blEnabledOnStart == TRUE)
    {
      (void)Os_SetMpuRegion(Os_GaaStaticMemBlock[LucIdx].ddRegionNumber, 
                      Os_GaaStaticMemBlock[LucIdx].ddRegionBaseAddress, 
                      Os_GaaStaticMemBlock[LucIdx].ddRegionSizeAndEnable);
    }
  }
}
#endif /* #if(OS_MEMORY_PROTECTION == STD_ON) */

/*******************************************************************************
** Function Name        : Os_HandleMemoryBlock                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service switch memory blocks for non-trusted   **
**                        OS-Application                                      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LpStaticTask - Pointer of new Task struct           **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : Address must be aligned 32byte                      **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaStaticApplication, Os_GaaStaticMemBlock,      **
**                        Os_GaaStack                                         **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_EnableMPU(),                                     **
**                        Os_InitializeStackMemoryBlock()                     **
*******************************************************************************/
#if(OS_MEMORY_PROTECTION == STD_ON)
FUNC(void, OS_CODE) Os_HandleMemoryBlock(P2CONST(Tdd_Os_StaticTask,
                                              AUTOMATIC, OS_CONST) LpStaticTask)
{
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);

  /* Disable MPU */
  Os_DisableMPU();
  #if (OS_TRUSTED_START_INDX != OS_ZERO)
  if(Os_GddPrevAppId[OS_CORE_ID] != LpStaticTask->ddAppId)
  {
    #if(OS_APP_MEMBLK_CNT != OS_ZERO)
    /* Clear the previously configured Memory Blocks */
    /* If current Application is non-trusted, disable used MPU regions */
    if (Os_GddPrevAppId[OS_CORE_ID] < Os_Trusted_Start_Indx)
    {
      Os_DisableMemBlock(Os_GddPrevAppId[OS_CORE_ID]);
    }

    /* Set the Memory Blocks for a newly executed Application */
    if (LpStaticTask->ddAppId < Os_Trusted_Start_Indx)
    {
      Os_EnableMemBlock(LpStaticTask->ddAppId);
    }
    #endif /* @(OS_APP_MEMBLK_CNT != OS_ZERO) */

    /* Update the application Id */
    Os_GddPrevAppId[OS_CORE_ID] = LpStaticTask->ddAppId;
  }
  #endif /* @(OS_TRUSTED_START_INDX != OS_ZERO) */

  /* If LddNewAppId is INVALID_OSAPPLICATION, User Stack is used */
  if (LpStaticTask->ddAppId != (ApplicationType)INVALID_OSAPPLICATION)
  {
    /* Switch stack memory block */
    Os_InitializeStackMemoryBlock(LpStaticTask->ucStackIndex);
  }

  /* Enable MPU */                                
  Os_EnableMPU();
} /* End of Os_HandleMemoryBlock(P2CONST(Tdd_Os_StaticTask, AUTOMATIC,
   * OS_CONST) LpStaticTask) */
#endif /* End of if ((OS_MEMORY_PROTECTION == STD_ON) && (OS_APP_MEMBLK_CNT !=
        *OS_ZERO)) */

/*******************************************************************************
** Function Name        : Os_InitializeDedicatedMemBlock                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function initializes dedicated memory blocks   **
**                        during  StartOS                                     **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LpStaticTask - Pointer of new Task struct           **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : Address must be aligned 32byte                      **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GddAppId                                         **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
#if (OS_MEMORY_PROTECTION == STD_ON)
FUNC(void, OS_CODE) Os_InitializeDedicatedMemBlock(void)
{
  #if(OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);
  /* Initialize application id with invalid value */
  Os_GddAppId[OS_CORE_ID] = (ApplicationType)INVALID_OSAPPLICATION;
  #if (OS_TRUSTED_START_INDX != OS_ZERO)
  Os_GddPrevAppId[OS_CORE_ID] = (ApplicationType)INVALID_OSAPPLICATION; 
  #endif
  /* Enable MPU */
  Os_DisableMPU();

  /* polyspace-begin MISRA-C3:D4.3,1.1 [Justified:Low] "need to use assembly code" */
  /* Ensure all memory accesses are completed before new memory access is committed */
  __DSB();

  /* Enables the default memory map */
  OS_MPU.ulCtrl |= OS_MPU_CTRL_PRIVDEFENA_MSK;

  /* Ensure all memory accesses are completed before next instruction is executed */
  __DSB();

  /* Flush the pipeline and ensure all previous instructions are completed before executing new instructions */
  __ISB();  
  /* polyspace-end MISRA-C3:D4.3,1.1 [Justified:Low] "need to use assembly code" */

  /* Initialize Supervisor Memory Block */
  Os_InitSpvsrMemBlock();

  /* Diable MPU */
  Os_EnableMPU();
}
#endif /* End of if (OS_MEMORY_PROTECTION == STD_ON) */

/*******************************************************************************
** Function Name        : Os_CheckMemoryAccessService                         **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service returns the access rights of           **
**                        the Memory                                          **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LddTaskId - Task or CAT2 ISR reference              **
**                                     (range : 0 ~ OS_TASK_COUNT             **
**                                     + OS_CAT2_ISR_COUNT                    **
**                                     + OS_CORE_COUNT - 1)                   **
**                        LddStartAddr - Start of memory area                 **
**                                       (range : 0u ~ 0xFFFFFFFFu)           **
**                        LulSize - Size of memory area                       **
**                                  (range : 0u ~ 0xFFFFFFFFu)                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : AccessType                                          **
**                       - OS_READ_ONLY                                       **
**                       - OS_READ_WRITE                                      **
**                       - OS_EXECUTE                                         **
**                       - OS_STACKSPACE                                      **
**                                                                            **
** Preconditions        : LddTaskId should be checked                         **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaStaticMemBlock, Os_GaaStaticApplication,      **
**                        Os_GaaStaticTask, Os_GaaStack, Os_GulOsAppSPBtm,    **
**                        Os_GulOsAppSPTop, Os_GulUserSPBtm, Os_GulUserSPTop  **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_CheckMemoryRWPermission                          **
*******************************************************************************/
#if ((OS_SCALABILITY_CLASS >= OS_SC3) && (OS_MEMORY_PROTECTION == STD_ON))
FUNC(AccessType, OS_CODE) Os_CheckMemoryAccessService(ObjectTypeType
         LddTaskID, MemoryStartAddressType LddStartAddr, MemorySizeType LulSize)
{
  P2CONST(Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpStaticTask;
  AccessType LucReturnVal;
  uint32 LulStackTop;
  uint32 LulStackBtm;
  uint32 LulStartAddr;
  #if (OS_APP_MEMBLK_CNT != OS_ZERO)
  P2CONST(Tdd_Os_Application, AUTOMATIC, OS_CONST) LpStaticApplication;
  uint8 LucCount;
  uint8 LucMemBlkIdx;
  uint32 LulBaseXNAddr;
  uint32 LulMpuExPermission;
  uint8 LucIndex;
  #endif

  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get the core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LulStartAddr = (uint32)LddStartAddr;

  LpStaticTask = &Os_GaaStaticTask[LddTaskID];
  /* polyspace +1 RTE:IDP [Justified:Low] "configured memory access index" */
  #if (OS_APP_MEMBLK_CNT != OS_ZERO)
  LpStaticApplication = &Os_GaaStaticApplication[LpStaticTask->ddAppId];
  #endif
  /* Check if the application is Trusted */
  /* polyspace +1 RTE:IDP [Justified:Low] "configured memory access index" */

  /* Store the pointer to the stack area of the task in the local pointer */
  #if (OS_EVENT == STD_ON)
  if(LpStaticTask->usType == OS_TASK_EXTENDED)
  {
    /* polyspace-begin MISRA-C:10.1 [Justified:Low] "It is used for consistency" */
    /* polyspace-begin MISRA-C:17.4 [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
    LulStackBtm = (uint32)(&Os_GaaStack[LpStaticTask->ucStackIndex].pStackArea[Os_GaaStack[LpStaticTask->ucStackIndex].usStackSize]);
    /* polyspace-end MISRA-C:17.4 [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
    /* polyspace-end MISRA-C:10.1 [Justified:Low] "It is used for consistency" */
    LulStackTop = (uint32)Os_GaaStack[LpStaticTask->ucStackIndex].pStackArea;
  }
  else /* BASIC TASK, CAT2 ISR */
  #endif
  {
    if(LpStaticTask->ddTaskId != OS_CORE_ID)
    {
      LulStackBtm = Os_GulOsAppSPBtm[LpStaticTask->ddAppId];
      LulStackTop = Os_GulOsAppSPTop[LpStaticTask->ddAppId];
    }
    else
    {
      LulStackBtm = Os_GulUserSPBtm[OS_CORE_ID];
      LulStackTop = Os_GulUserSPTop[OS_CORE_ID];
    }
  }

  /* Check if the memory belongs to the stack area */
  if ((LulStartAddr >= LulStackTop) && ((LulStartAddr + LulSize) < LulStackBtm))
  {
    /* Return Read Write access */
    LucReturnVal = (AccessType) OS_READ_WRITE | (AccessType) OS_STACKSPACE;
  }
  /* Else check Application Memory Blocks */
  #if (OS_APP_MEMBLK_CNT != OS_ZERO)
  /* polyspace +3 MISRA-C3:2.1 [Justified:Low] "This condition does not always evaluates to true. It is determined by configuration" */
  /* polyspace +2 MISRA-C3:14.3 [Justified:Low] "This condition does not always evaluates to true. It is determined by configuration" */
  /* polyspace +1 DEFECT:DEAD_CODE [Not a defect] "This condition does not always evaluates to true. It is determined by configuration" */
  else if (LpStaticApplication->ucType != OS_TRUSTED)
  {
  /*Check if the application is Trusted with protection*/
    LucMemBlkIdx = LpStaticApplication->ucBaseMemBlockIndex;
    LucCount = LpStaticApplication->ucNoOfMemBlk;

    LucReturnVal = Os_CheckMemoryRWPermission(LucMemBlkIdx, LucMemBlkIdx + LucCount, LulStartAddr, LulSize);

    if(LucReturnVal == NO_ACCESS)
    {
      LucReturnVal = Os_CheckMemoryRWPermission((uint8)OS_APP_MEMBLK_CNT, (uint8)OS_MEMBLK_COUNT, LulStartAddr, LulSize);
    }
  } /* End of if (LpStaticApplication->ucType != OS_TRUSTED) */
  else
  {
    /* Return Full access */
    LucReturnVal = Os_CheckMemoryTrustedRWPermission((uint8)OS_APP_MEMBLK_CNT, (uint8)OS_MEMBLK_COUNT, LulStartAddr, LulSize);
  }
  #endif
  /* polyspace +1 MISRA-C3:9.1 CERT-C:EXP33-C CWE:457 [justified:Low] "The implementation has been tested many time by IT and QT, the violation doesn't impact the use cases of the module"*/
  return (LucReturnVal);
} /* End of Os_CheckMemoryAccessService(ObjectTypeType LddTaskID,
   *MemoryStartAddressType LddStartAddr, MemorySizeType LulSize) */


/*******************************************************************************
** Function Name        : Os_CheckMemoryRWPermission                          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service returns the Read Write permission      **
**                        of the Memory                                       **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LucStartIndex - Start of memory area                **
**                                        (range : 0u ~ OS_MEMBLK_COUNT)      **
**                        LucEndIndex   - Start of memory area                **
**                                        (range : 0u ~ OS_MEMBLK_COUNT)      **
**                        LulTagetAddr  - Start of memory area                **
**                                        (range : 0u ~ 0xFFFFFFFFu)          **
**                        LulSize       - Size of memory area                 **
**                                        (range : 0u ~ 0xFFFFFFFFu)          **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : AccessType                                          **
**                       - OS_READ_ONLY                                       **
**                       - OS_READ_WRITE                                      **
**                       - OS_EXECUTE                                         **
**                                                                            **
** Preconditions        : LddTaskID should be checked                         **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaStaticMemBlock                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
#if (OS_APP_MEMBLK_CNT != OS_ZERO)
FUNC(AccessType, OS_CODE) Os_CheckMemoryRWPermission(uint8 LucStartIndex, 
                                                     uint8 LucEndIndex, 
                                                     uint32 LulTagetAddr, 
                                                     MemorySizeType LulSize)
{
  uint8 LucIndex;
  uint32 LulBaseAddr;
  uint32 LulMpuRegionSize;
  uint32 LulRegionAccess;
  uint32 LulBaseXNAddr;
  AccessType LucReturnVal = NO_ACCESS;
  uint32 LulMaxAddress = 0xFFFFFFFFu;

  for (LucIndex = LucStartIndex; LucIndex < LucEndIndex; LucIndex++)
  {
    LulBaseAddr = Os_GaaStaticMemBlock[LucIndex].ddRegionBaseAddress;
    /* MPU Region Size = 2^(x+1), x is a MPU region size bits */
    LulMpuRegionSize = Os_GaaStaticMemBlock[LucIndex].ddRegionSizeAndEnable;
    LulMpuRegionSize = (LulMpuRegionSize & OS_MPU_RASR_SIZE_MSK) >> 1;
    /* polyspace +3 MISRA-C3:2.1 [Justified:Low] "This condition does not always evaluates to false. It is determined by configuration" */
    /* polyspace +2 MISRA-C3:14.3 [Justified:Low] "This condition does not always evaluates to false. It is determined by configuration" */
    /* polyspace +1 DEFECT:DEAD_CODE [Not a defect] "This condition does not always evaluates to false. It is determined by configuration" */
    if(LulMpuRegionSize == OS_MPU_MAX_SIZE_MSK)
    {
      LulMpuRegionSize = OS_MPU_MAX_SIZE;
    }
    else
    {
      LulMpuRegionSize = (uint32)1 << (LulMpuRegionSize + 1u);
    }

    /* Check if target size and MPU region size are overflow */
    if (((LulMaxAddress - LulSize) >= LulTagetAddr) && ((LulMaxAddress - LulMpuRegionSize) >= LulBaseAddr))
    {
    /* Check if the memory belongs to the descriptor configured */
      if ((LulTagetAddr >= LulBaseAddr) && ((LulTagetAddr + LulSize) < (LulBaseAddr + LulMpuRegionSize)))
    {
      LulRegionAccess = Os_GaaStaticMemBlock[LucIndex].ddRegionSizeAndEnable;
      LulRegionAccess &= OS_MPU_RASR_AP_MSK;
      /* polyspace +3 MISRA-C3:2.1 [Justified:Low] "This condition does not always evaluates to false. It is determined by configuration" */
      /* polyspace +2 MISRA-C3:14.3 [Justified:Low] "This condition does not always evaluates to false. It is determined by configuration" */
      /* polyspace +1 DEFECT:DEAD_CODE [Not a defect] "This condition does not always evaluates to false. It is determined by configuration" */
      if (LulRegionAccess == (uint32)OS_CY_MPU_ACCESS_P_FULL_ACCESS)
      {
        LucReturnVal = OS_READ_WRITE;
      }
      /* polyspace +1 MISRA-C3:14.3 [Justified:Low] "This condition does not always evaluates to true. It is determined by configuration" */
      else if ((LulRegionAccess == (uint32)OS_CY_MPU_ACCESS_P_PRIV_RW_USER_RO) ||
              (LulRegionAccess == (uint32)OS_CY_MPU_ACCESS_P_RO))
      {
        LucReturnVal = OS_READ_ONLY;
      }
      /* polyspace-begin CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
      else
      {
        /* continue loop */
      }
      /* polyspace-end CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
      /* polyspace +1 MISRA-C3:14.3 [Justified:Low] "This condition does not always evaluates to true. The value of LucReturnVal can be change or not" */
      if (LucReturnVal != NO_ACCESS)
      {
          LulBaseXNAddr = Os_GaaStaticMemBlock[LucIndex].ddRegionSizeAndEnable;
          LulBaseXNAddr = LulBaseXNAddr & OS_MPU_RASR_XN_MSK;
          /* polyspace +3 MISRA-C3:2.1 [Justified:Low] "This condition does not always evaluates to false. It is determined by configuration" */
          /* polyspace +2 MISRA-C3:14.3 [Justified:Low] "This condition does not always evaluates to false. It is determined by configuration" */
          /* polyspace +1 DEFECT:DEAD_CODE [Not a defect] "This condition does not always evaluates to false. It is determined by configuration" */
          if(LulBaseXNAddr == (uint32)OS_ZERO)
          {
            LucReturnVal |= (AccessType)OS_EXECUTE;
          }
          break;
        }
      }
    }
  }
  return LucReturnVal;
}

/*******************************************************************************
** Function Name        : Os_CheckMemoryTrustedRWPermission                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service returns the Read Write permission      **
**                        of the Trusted Memory                               **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LucStartIndex - Start of memory area                **
**                                        (range : 0u ~ OS_MEMBLK_COUNT)      **
**                        LucEndIndex   - Start of memory area                **
**                                        (range : 0u ~ OS_MEMBLK_COUNT)      **
**                        LulTagetAddr  - Start of memory area                **
**                                        (range : 0u ~ 0xFFFFFFFFu)          **
**                        LulSize       - Size of memory area                 **
**                                        (range : 0u ~ 0xFFFFFFFFu)          **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : AccessType                                          **
**                       - OS_READ_ONLY                                       **
**                       - OS_READ_WRITE                                      **
**                       - OS_EXECUTE                                         **
**                                                                            **
** Preconditions        : LddTaskID should be checked                         **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaStaticMemBlock                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
FUNC(AccessType, OS_CODE) Os_CheckMemoryTrustedRWPermission(uint8 LucStartIndex, 
                                                     uint8 LucEndIndex, 
                                                     uint32 LulTagetAddr, 
                                                     MemorySizeType LulSize)
{
  uint8 LucIndex;
  uint32 LulBaseAddr;
  uint32 LulMpuRegionSize;
  uint32 LulRegionAccess;
  uint32 LulBaseXNAddr;
  AccessType LucReturnVal = NO_ACCESS;
  uint32 LulMaxAddress = 0xFFFFFFFFu;

  for (LucIndex = LucStartIndex; LucIndex < LucEndIndex; LucIndex++)
  {
    LulBaseAddr = Os_GaaStaticMemBlock[LucIndex].ddRegionBaseAddress;
    /* MPU Region Size = 2^(x+1), x is a MPU region size bits */
    LulMpuRegionSize = Os_GaaStaticMemBlock[LucIndex].ddRegionSizeAndEnable;
    LulMpuRegionSize = (LulMpuRegionSize & OS_MPU_RASR_SIZE_MSK) >> 1;
    /* polyspace +3 MISRA-C3:2.1 [Justified:Low] "This condition does not always evaluates to false. It is determined by configuration" */
    /* polyspace +2 MISRA-C3:14.3 [Justified:Low] "This condition does not always evaluates to false. It is determined by configuration" */
    /* polyspace +1 DEFECT:DEAD_CODE [Not a defect] "This condition does not always evaluates to false. It is determined by configuration" */
    if(LulMpuRegionSize == OS_MPU_MAX_SIZE_MSK)
    {
      LulMpuRegionSize = OS_MPU_MAX_SIZE;
    }
    else
    {
      LulMpuRegionSize = (uint32)1 << (LulMpuRegionSize + 1u);
    }
    
    /* Check if target size and MPU region size are overflow */
    if (((LulMaxAddress - LulSize) >= LulTagetAddr) && ((LulMaxAddress - LulMpuRegionSize) >= LulBaseAddr))
    {
    /* Check if the memory belongs to the descriptor configured */
      if ((LulTagetAddr >= LulBaseAddr) && ((LulTagetAddr + LulSize) < (LulBaseAddr + LulMpuRegionSize)))
    {
      LulRegionAccess = Os_GaaStaticMemBlock[LucIndex].ddRegionSizeAndEnable;
      LulRegionAccess &= OS_MPU_RASR_AP_MSK;
      /* polyspace-begin MISRA-C3:2.1 [Justified:Low] "This condition does not always evaluates to true. It is determined by configuration" */
      /* polyspace-begin MISRA-C3:14.3 [Justified:Low] "This condition does not always evaluates to true. It is determined by configuration" */
      /* polyspace-begin DEFECT:DEAD_CODE [Not a defect] "This condition does not always evaluates to true. It is determined by configuration" */
      if ((LulRegionAccess == (uint32)OS_CY_MPU_ACCESS_P_PRIV_RW) ||
          (LulRegionAccess == (uint32)OS_CY_MPU_ACCESS_P_PRIV_RW_USER_RO) ||
          (LulRegionAccess == (uint32)OS_CY_MPU_ACCESS_P_FULL_ACCESS))
      {
        LucReturnVal = OS_READ_WRITE;
      }
      /* polyspace-end DEFECT:DEAD_CODE [Not a defect] "This condition does not always evaluates to true. It is determined by configuration" */
      /* polyspace-end MISRA-C3:14.3 [Justified:Low] "This condition does not always evaluates to true. It is determined by configuration" */
      /* polyspace-end MISRA-C3:2.1 [Justified:Low] "This condition does not always evaluates to true. It is determined by configuration" */

      /* polyspace-begin MISRA-C3:2.1 [Justified:Low] "This condition does not always evaluates to false. It is determined by configuration" */
      /* polyspace-begin MISRA-C3:14.3 [Justified:Low] "This condition does not always evaluates to false. It is determined by configuration" */
      /* polyspace-begin DEFECT:DEAD_CODE [Not a defect] "This condition does not always evaluates to false. It is determined by configuration" */
      else if ((LulRegionAccess == (uint32)OS_CY_MPU_ACCESS_P_PRIV_RO) ||
              (LulRegionAccess == (uint32)OS_CY_MPU_ACCESS_P_RO))
      {
        LucReturnVal = OS_READ_ONLY;
      }
      /* polyspace-end DEFECT:DEAD_CODE [Not a defect] "This condition does not always evaluates to false. It is determined by configuration" */
      /* polyspace-end MISRA-C3:14.3 [Justified:Low] "This condition does not always evaluates to false. It is determined by configuration" */
      /* polyspace-end MISRA-C3:2.1 [Justified:Low] "This condition does not always evaluates to false. It is determined by configuration" */
      /* polyspace-begin CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
      else
      {
        /* continue loop */
      }
      /* polyspace-end CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
      /* polyspace +1 MISRA-C3:14.3 [Justified:Low] "This condition does not always evaluates to true. The value of LucReturnVal can be change or not" */
      if (LucReturnVal != NO_ACCESS)
      {
          LulBaseXNAddr = Os_GaaStaticMemBlock[LucIndex].ddRegionSizeAndEnable;
          LulBaseXNAddr = LulBaseXNAddr & OS_MPU_RASR_XN_MSK;
          /* polyspace +3 MISRA-C3:2.1 [Justified:Low] "This condition does not always evaluates to false. It is determined by configuration" */
          /* polyspace +2 MISRA-C3:14.3 [Justified:Low] "This condition does not always evaluates to false. It is determined by configuration" */
          /* polyspace +1 DEFECT:DEAD_CODE [Not a defect] "This condition does not always evaluates to false. It is determined by configuration" */
          if(LulBaseXNAddr == (uint32)OS_ZERO)
          {
            LucReturnVal |= (AccessType)OS_EXECUTE;
          }
          break;
        }
      }
    }
  }
  return LucReturnVal;
}
#endif /* End of if  (OS_APP_MEMBLK_CNT != OS_ZERO)*/
#endif /* End of if (OS_SCALABILITY_CLASS >= OS_SC3) */

#if (OS_MEMORY_PROTECTION == STD_ON)
/*******************************************************************************
** Function Name        : Os_ConvMpuRegion                                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Convert MPU region size                             **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LulSize - Input MPU region size                     **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Output MPU region size                              **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
/* polyspace +3 CODE-METRIC:vg [Justified:Low] "The number of linearly independent paths through a function body is justified" */
/* polyspace +2 CODE-METRIC:FXLN [Justified:Low] "The display of specific values of the number of Executable Lines is justified" */
/* polyspace +1 CODE-METRIC:LEVEL [Justified:Low] "The display of specific values of the number of Executable Lines is justified" */
static FUNC(os_cy_en_mpu_region_size_t, OS_CODE) Os_ConvMpuRegion(uint32 LulSize)
{
  volatile os_cy_en_mpu_region_size_t LddRegSize = OS_CY_MPU_SIZE_2B;

  if (LulSize == 0x00000020u)
  {
    LddRegSize = OS_CY_MPU_SIZE_32B;
  }
  else if (LulSize == 0x00000040u)
  {
    LddRegSize = OS_CY_MPU_SIZE_64B;
  }
  else if (LulSize == 0x00000080u)
  {
    LddRegSize = OS_CY_MPU_SIZE_128B;
  }
  else if (LulSize == 0x00000100u)
  {
    LddRegSize = OS_CY_MPU_SIZE_256B;
  }
  else if (LulSize == 0x00000200u)
  {
    LddRegSize = OS_CY_MPU_SIZE_512B;
  }
  else if (LulSize == 0x00000400u)
  {
    LddRegSize = OS_CY_MPU_SIZE_1KB;
  }
  else if (LulSize == 0x00000800u)
  {
    LddRegSize = OS_CY_MPU_SIZE_2KB;
  }
  else if (LulSize == 0x00001000u)
  {
    LddRegSize = OS_CY_MPU_SIZE_4KB;
  }
  else if (LulSize == 0x00002000u)
  {
    LddRegSize = OS_CY_MPU_SIZE_8KB;
  }
  else if (LulSize == 0x00004000u)
  {
    LddRegSize = OS_CY_MPU_SIZE_16KB;
  }
  else if (LulSize == 0x00008000u)
  {
    LddRegSize = OS_CY_MPU_SIZE_32KB;
  }
  else if (LulSize == 0x00010000u)
  {
    LddRegSize = OS_CY_MPU_SIZE_64KB;
  }
  else if (LulSize == 0x00020000u)
  {
    LddRegSize = OS_CY_MPU_SIZE_128KB;
  }
  else if (LulSize == 0x00040000u)
  {
    LddRegSize = OS_CY_MPU_SIZE_256KB;
  }
  else if (LulSize == 0x00080000u)
  {
    LddRegSize = OS_CY_MPU_SIZE_512KB;
  }
  else if (LulSize == 0x00100000u)
  {
    LddRegSize = OS_CY_MPU_SIZE_1MB;
  }
  else if (LulSize == 0x00200000u)
  {
    LddRegSize = OS_CY_MPU_SIZE_2MB;
  }
  else if (LulSize == 0x00400000u)
  {
    LddRegSize = OS_CY_MPU_SIZE_4MB;
  }
  else if (LulSize == 0x00800000u)
  {
    LddRegSize = OS_CY_MPU_SIZE_8MB;
  }
  else if (LulSize == 0x01000000u)
  {
    LddRegSize = OS_CY_MPU_SIZE_16MB;
  }
  else if (LulSize == 0x02000000u)
  {
    LddRegSize = OS_CY_MPU_SIZE_32MB;
  }
  else if (LulSize == 0x04000000u)
  {
    LddRegSize = OS_CY_MPU_SIZE_64MB;
  }
  else if (LulSize == 0x08000000u)
  {
    LddRegSize = OS_CY_MPU_SIZE_128MB;
  }
  else if (LulSize == 0x10000000u)
  {
    LddRegSize = OS_CY_MPU_SIZE_256MB;
  }
  else if (LulSize == 0x20000000u)
  {
    LddRegSize = OS_CY_MPU_SIZE_512MB;
  }
  else if (LulSize == 0x40000000u)
  {
    LddRegSize = OS_CY_MPU_SIZE_1GB;
  }
  else if (LulSize == 0x80000000u)
  {
    LddRegSize = OS_CY_MPU_SIZE_2GB;
  }
  else
  {
    LddRegSize = OS_CY_MPU_SIZE_4GB;
  }

  return LddRegSize;
}

/*******************************************************************************
** Function Name        : Os_SetMpuRegion                                     **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Set MPU region                                      **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LuiRegionNumber - MPU region number to configure    **
**                        LuiRegionBaseAddress - MPU region base address      **
**                                               register                     **
**                        LuiRegionSizeAndEnable - MPU region attribute       **
**                                                 and size register          **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        __DMB(), __DSB(), __ISB()                           **
*******************************************************************************/
static FUNC(os_cy_en_mpu_status_t, OS_CODE) Os_SetMpuRegion(
                                                      const uint32 LuiRegionNumber, 
                                                      const uint32 LuiRegionBaseAddress, 
                                                      const uint32 LuiRegionSizeAndEnable)
{
  volatile os_cy_en_mpu_status_t LddReturnvalue = OS_CY_MPU_SUCCESS;

  if (OS_MPU.ulType == 0x0u)
  {
    LddReturnvalue = OS_CY_MPU_FAILURE;
  }

  if (LddReturnvalue == OS_CY_MPU_SUCCESS)
  {
    if (LuiRegionNumber >= OS_MPU_MAX_NUM)
    {
      LddReturnvalue = OS_CY_MPU_FAILURE;
    }
  }

  if (LddReturnvalue == OS_CY_MPU_SUCCESS)
  {
    /* polyspace-begin MISRA-C3:D4.3 [Justified:Low] "need to use assembly code" */
    /* polyspace-begin MISRA-C3:1.1 [Justified:Low] "need to use assembly code" */
    /* Ensure all memory accesses are completed before new memory access is committed */
    __DMB();

    /* Select which MPU region to configure */
    OS_MPU.ulRnr = LuiRegionNumber;

    /* Configure  region  base  address register */
    /* VALID and REGION field of RBAR register will be 0 since this function sets RNR register manually. */
    OS_MPU.ulRbar = (LuiRegionBaseAddress & OS_MPU_RBAR_ADDR_MSK);

    /* Configure region attribute and size register */
    OS_MPU.ulRasr = LuiRegionSizeAndEnable;

    /* Ensure all memory accesses are completed before next instruction is executed */
    __DSB();

    /* Flush the pipeline and ensure all previous instructions are completed before executing new instructions */
    __ISB();
    /* polyspace-end MISRA-C3:D4.3 */
    /* polyspace-end MISRA-C3:1.1 */
  }

  return LddReturnvalue;
}
#endif /* End of if (OS_MEMORY_PROTECTION == STD_ON) */
#define OS_STOP_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

/*******************************************************************************
**              PRE-JUSTIFICATION END(MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-end RTE:NIV [Justified:Low] "Variable initialized at other location" */
/* polyspace-end RTE:ABS_ADDR [Justified:Low] "MCU register access" */
/* polyspace-end RTE:IDP [Justified:Low] "Configured memory access index" */
/* polyspace-end MISRA-C3:2.5 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-end MISRA-C3:5.4 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-end MISRA-C3:11.3 [Justified:Low] "Cast is needed for implementation" */
/* polyspace-end MISRA-C3:11.4 [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-end ISO-17961:intptrconv [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-end MISRA-C3:11.5 [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-end MISRA-C3:11.8 [Justified:Low] "Cast is needed for implementation" */
/* polyspace-end MISRA-C3:18.4 [Justified:Low] "Operators on pointer is used for better performance" */
/* polyspace-end MISRA-C3:20.1 [Justified:Low] "Macro is used for memory mapping" */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
