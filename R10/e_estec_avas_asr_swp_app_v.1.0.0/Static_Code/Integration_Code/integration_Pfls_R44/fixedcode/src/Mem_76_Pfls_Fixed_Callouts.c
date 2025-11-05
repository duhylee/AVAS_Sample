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
**  PURPOSE   :                                                               **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                             Revision History                               **
********************************************************************************
** Revision  Date          By           Description                           **
********************************************************************************
** 1.3.2.0   23-dec-2024   lmt          Improvement Coding Rule               **
** 1.0.0.0   24-Jul-2024   cmk          Initial version                       **
*******************************************************************************/

/*******************************************************************************
**                              Include Section                               **
*******************************************************************************/
#include "Os.h"
#include "Mem_76_Pfls_Fixed_Callouts.h"
#include "Mem_76_Pfls.h"
#include "Pfee.h"
#if (PFEE_PFLS_CFG_SUPPORT == STD_ON)
  #include "Mem_76_Pfls_Types.h"
  #include "Mem_76_Pfls_Cfg.h"
  #include "Mem_76_Pfls_Globals.h"
  #include "Pfee_Cfg.h"
#endif

/*******************************************************************************
**                             Macro Definition                               **
*******************************************************************************/

/*******************************************************************************
**                            Global Data Types                               **
*******************************************************************************/

/*******************************************************************************
**                              Global Data                                   **
*******************************************************************************/

/*******************************************************************************
**                          Function Definitions                              **
*******************************************************************************/
#define MEM_76_PFLS_START_SEC_CODE
#include "MemMap.h"

#if (PFEE_PFLS_CFG_SUPPORT == STD_ON)
static FUNC(Std_ReturnType, MEM_76_PFLS_CODE) PMem_Driver_Pre_Init(void);

/*******************************************************************************
** Function Name        : PMem_Driver_Pre_Init                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Pfls Configuration Setup                            **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : None                          **
**                        Function(s) invoked : Mem_76_Pfls_HwSpecificService **
*******************************************************************************/
static FUNC(Std_ReturnType, MEM_76_PFLS_CODE) PMem_Driver_Pre_Init(void)
{
    uint32 u32Cnt = PFEE_ZERO;
    Std_ReturnType ret = E_NOT_OK;
    Mem_76_Pfls_SectorBatchType  const *pSectorBatchesInfo = NULL;

    /* polyspace-begin MISRA2012:14.3 [Justified:Low] "MEM_76_PFLS_NUMBER_OF_INSTANCES is generated from pFls arxml."*/
    if(MEM_76_PFLS_NUMBER_OF_INSTANCES > PFEE_ONE)
    /* polyspace-end MISRA2012:14.3 */
    {
        if(PFEE_NUMBER_OF_PARTITIONS == 
           Mem_76_Pfls_InstancesConfiguration[FLS_INSTANCE_ID_FOR_PFEE].NumberOfSectors)
        {
            for(u32Cnt = PFEE_ZERO; u32Cnt < PFEE_NUMBER_OF_PARTITIONS; u32Cnt++)
            {
                pSectorBatchesInfo = &Mem_76_Pfls_InstancesConfiguration[FLS_INSTANCE_ID_FOR_PFEE].SectorBatchesInfo[u32Cnt];
                Pfee_PartitionCfg[u32Cnt].u32SectorStartAddr = pSectorBatchesInfo->StartAddress;
                Pfee_PartitionCfg[u32Cnt].u32PartitionSize = pSectorBatchesInfo->EndAddress - pSectorBatchesInfo->StartAddress + PFEE_ONE;
                Pfee_PartitionCfg[u32Cnt].u32WritePageSize = pSectorBatchesInfo->WritePageSize;
            }
            ret = E_OK;
        }        
    }
    return ret;
}

/*******************************************************************************
** Function Name        : PMem_Driver_StartUp                                 **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Service for P-Flash Memory Module Initialization    **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : None                          **
**                        Function(s) invoked : Pfee_Init, Pfee_MainFunction  **
*******************************************************************************/
FUNC(void, MEM_76_PFLS_CODE) PMem_Driver_StartUp(void)
{
#if (PFEE_PFLS_CFG_SUPPORT == STD_ON)  
    Std_ReturnType ret = E_NOT_OK;
#endif    
    uint8 u8LoopBrk = PMEM_TRUE;
    uint32 u32Timeout = 0xFFFFFFUL;

/* polyspace-begin MISRA-C3:14.3,2.1 DEFECT:DEAD_CODE [Justified:Low] "if-condition depends on the configuration." */
#if (PFEE_PFLS_CFG_SUPPORT == STD_ON)
    ret = PMem_Driver_Pre_Init();
/* polyspace +1 CWE:561, CWE:570, CWE:571 [Justified:Low] "if-condition depends on the configuration" */    
    if(E_OK == ret)    
#endif
/* polyspace-end MISRA-C3:14.3,2.1 DEFECT:DEAD_CODE [Justified:Low] "if-condition depends on the configuration." */
    {
    
        Pfee_Init(NULL);
        
        while(PMEM_TRUE == u8LoopBrk)
        {
            
            Pfee_MainFunction(); 
            
            u32Timeout--;

            if (u32Timeout == 0U)
            {
                  u8LoopBrk = PMEM_FALSE;
            }
            else if (Pfee_GetStatus() == PMEMIF_IDLE)
            {
                  u8LoopBrk = PMEM_FALSE;
            }
            else if (Pfee_GetJobResult() == PMEMIF_JOB_FAILED)
            {
                  u8LoopBrk = PMEM_FALSE;
            }
            else
            {
                  /* do nothing */
                  (void)0;
            }
        } 
    }

    if (E_OK != ActivateTask(OsTask_BSW_PFee_Process))
    {
      /* DET */
      (void)0;
    }
}

/*******************************************************************************
** Function Name        : TASK_OsTask_BSW_PFee_Process                        **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Service for Call PFee Mainfunction                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : This function is invoked by OsAlarm                 **
**                        Function(s) invoked : SetEvent, WaitEvent, GetEvent **
**                                              ClearEvent, Pfee_MainFunction,**
**                                              SetRelAlarm, TerminateTask    **
**                                                                            **
*******************************************************************************/
TASK( OsTask_BSW_PFee_Process ) /* polyspace MISRA-C3:8.3 [Justified:Low] "The code generated by Rte is the result of user configuration. The user's name definition can be changed for convenience." */
{
    EventMaskType eventMask;
    #if defined(PFEE_OS_ALARM)
    TickType alarmOffset=4;
    #endif
    /* polyspace-begin MISRA-C3:14.3 DEFECT:DEAD_CODE CERT-C:MSC12-C [Justified:Low] "It depends on Os code, currently Os does not implement return E_NOT_OK" */
    if (E_OK ==  SetEvent(OsTask_BSW_PFee_Process, OsEvent_BSW_PFee_Process))
    {
    /* polyspace-end MISRA-C3:14.3 DEFECT:DEAD_CODE CERT-C:MSC12-C [Justified:Low] "It depends on Os code, currently Os does not implement return E_NOT_OK" */

        while(PMEM_TRUE)
        {
            (void)WaitEvent(OsEvent_BSW_PFee_Process);
            (void)GetEvent(OsTask_BSW_PFee_Process, &eventMask);
            (void)ClearEvent(OsEvent_BSW_PFee_Process);

            Pfee_MainFunction(); 
            
            #if defined(PFEE_OS_ALARM)
            /* polyspace-begin MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CERT-C:MSC12-C [Justified:Low] "It depends on Os code, currently Os does not implement return E_NOT_OK" */
            if (E_OK != SetRelAlarm(PFEE_OS_ALARM, alarmOffset, 0))
            {
              /* DET */
              break;
            }
            /* polyspace-end MISRA-C3:2.1,14.3 DEFECT:DEAD_CODE CERT-C:MSC12-C [Justified:Low] "It depends on Os code, currently Os does not implement return E_NOT_OK" */
            #endif
          
        }
    }
    else
    {
      /* DET */
      (void)0;
    }

    (void)TerminateTask();
}
#endif

#define MEM_76_PFLS_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
**                             End of File                                    **
*******************************************************************************/
