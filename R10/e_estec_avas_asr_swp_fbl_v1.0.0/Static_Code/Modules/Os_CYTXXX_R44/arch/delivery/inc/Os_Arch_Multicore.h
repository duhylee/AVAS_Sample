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
**  SRC-MODULE: Os_Arch_Multicore.h                                           **
**                                                                            **
**  TARGET    : CYTXXX                                                       **
**                                                                            **
**  PRODUCT   : AUTOSAR OS                                                    **
**                                                                            **
**  PURPOSE   : Header file for CYTXXX related multicore API                 **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]:    Yes                                       **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: No                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date           By            Description                         **
********************************************************************************
** 2.0.0_HF2 13-Jun-2025    JH.Lee       Jira    CP44STD-5505                 **
** 2.0.0     07-Mar-2025    HJKim        Jira    CP44-12057                   **
** 1.0.0     25-Aug-2023    JHLim         JIRA #CP44-2010                     **
*******************************************************************************/
#ifndef OS_ARCH_MULTICORE_H_
#define OS_ARCH_MULTICORE_H_

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Os_Arch_Regs.h"
#include "Os_PortTypes.h"
#include "Os_Multicore.h"

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
#if (OS_MULTICORE == STD_ON)
/* Defines IPC Index */
#if (OS_PROCESSOR_SERIES == CYT6BJ) 
/* 4-core. System uses IPC Channel 0~5 by default */
#define  OS_IC_0_IPC_INDEX             (6u)
#define  OS_IC_1_IPC_INDEX             (7u)
#define  OS_IC_2_IPC_INDEX             (8u)
#define  OS_IC_3_IPC_INDEX             (9u)
#define  OS_SPINLOCK_IPC_INDEX         (10u)
#else 
/* 4BB, 4BF : 2-core. System uses IPC Channel 0~3 by default */
#define  OS_IC_0_IPC_INDEX             (4u)
#define  OS_IC_1_IPC_INDEX             (5u)
#define  OS_SPINLOCK_IPC_INDEX         (6u)
#endif

/* Defines a value to indicate that no notification events are needed */
#define OS_IPC_NO_NOTIFICATION         (uint32)(0x00000000ul)

/* Defines function return status */
#define OS_IPC_DRV_SUCCESS             (0u)
#define OS_IPC_DRV_ERROR               (1u)

/* Pointer to IPC structure used for semaphores */
static volatile OS_IPC_STRUCT_type* os_semaIpcStruct = &OS_IPC_ADDR->STRUCT[OS_SPINLOCK_IPC_INDEX];

#endif /* if (OS_MULTICORE == STD_ON) */
/*******************************************************************************
**                      Function Prototypes                                   **
*******************************************************************************/
#if (OS_MULTICORE == STD_ON)
extern FUNC(void, OS_CODE) Os_NotifyCore(uint32 Core);
extern FUNC(void, OS_CODE) Os_AckNotifyCore(uint32 Core);
extern FUNC(void, OS_CODE) Os_InterCoreInterruptHandler(void);

/*******************************************************************************
** Function Name        : OS_IPC_Drv_LockAcquire                              **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is used to acquire the IPC channel.   **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : base                                                **
**                        : This parameter is a handle that represents the    **
**                          base address of the registers of the IPC channel. **                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : OS_IPC_DRV_SUCCESS                                  **
**                        : Function was successfully executed                **
**                        OS_IPC_DRV_ERROR                                    **
**                        : The IPC was not acquired because it was           **
**                          already acquired by another master                **
**                                                                            **
** Return parameter     : 0: Success, 1: Error                                **
**                                                                            **
** Preconditions        : StartOs() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
static inline uint8 OS_IPC_Drv_LockAcquire (volatile OS_IPC_STRUCT_type const * base)
{
  uint8 retStatus;

  if( 0ul != base->ACQUIRE.B.SUCCESS )
  {
    retStatus = OS_IPC_DRV_SUCCESS;
  }
  else
  {
    retStatus = OS_IPC_DRV_ERROR;
  }
  return(retStatus);
}

/*******************************************************************************
** Function Name        : OS_IPC_Drv_ReleaseNotify                            **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : The function generates a notify event to            **
**                        an IPC interrupt structure.                         **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : base                                                **
**                        : This parameter is a handle that represents the    **
**                          base address of the registers of the IPC channel. **                                                **
**                        : Bit encoded list of IPC interrupt lines that      **
**                          are triggered by a notification                   **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Void                                                **
**                                                                            **
** Preconditions        : StartOs() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
static inline void  OS_IPC_Drv_ReleaseNotify (volatile OS_IPC_STRUCT_type* base, uint32 notifyEventIntr)
{
  OS_IPC_STRUCT_RELEASE_type reg = { 0 };
  reg.B.INTR_RELEASE = notifyEventIntr;
  base->RELEASE.U = reg.U;
}

/*******************************************************************************
** Function Name        : OS_IPC_Drv_IsLockAcquired                           **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : The function is used to test the status of          **
**                        an IPC channel. The function tells the reader if    **
**                        the IPC channel was in the locked or released state.**
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : base                                                **
**                        : This parameter is a handle that represents the    ** 
**                          base address of the registers of the IPC channel. **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : true                                                **
**                        : The IPC channel is in the Locked state.           **
**                        false                                               **
**                        : The IPC channel is in the Released state.         **
**                                                                            **
** Preconditions        : StartOs() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
static inline uint8 OS_IPC_Drv_IsLockAcquired (volatile OS_IPC_STRUCT_type const * base)
{
  return ( 0u != base->LOCK_STATUS.B.ACQUIRED );
}

/*******************************************************************************
** Function Name        : OS_IPC_Drv_LockRelease                              **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : The function is used to release an IPC channel      **
**                        from the locked state.                              **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : base                                                **
**                        : This parameter is a handle that represents the    **
**                          base address of the registers of the IPC channel. **
**                        releaseEventIntr                                    **
**                        : Bit encoded list of IPC interrupt lines that      **
**                          are triggered by a release event.                 **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : OS_IPC_DRV_SUCCESS                                  **
**                        : The function executed successfully                **
**                          and the IPC channel was released.                 **
**                        OS_IPC_DRV_ERROR                                    **
**                        : The IPC channel is in the Released state.         **
**                                                                            **
** Preconditions        : StartOs() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
static inline uint8 OS_IPC_Drv_LockRelease (volatile OS_IPC_STRUCT_type* base, uint32 releaseEventIntr)
{
  uint8 retStatus;

  /* Check to make sure the IPC is Acquired */
  if( OS_IPC_Drv_IsLockAcquired(base) )
  {
    /* The IPC was acquired, release the IPC channel */
    OS_IPC_Drv_ReleaseNotify(base, releaseEventIntr);

    retStatus = OS_IPC_DRV_SUCCESS;
  }
  else   /* The IPC channel was already released (not acquired) */
  {
    retStatus = OS_IPC_DRV_ERROR;
  }
  return(retStatus);
}

#endif /* if (OS_MULTICORE == STD_ON) */
#endif /* OS_ARCH_MULTICORE_H_ */
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/

