/*******************************************************************************
**                            HYUNDAI MOTORS GROUP                            **
**                                                                            **
**                            All rights reserved                             **
**                                                                            **
**            You can NOT use this sample code for Product Release            **
*******************************************************************************/
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "App_OsHook.h"
#include "EcuM.h"
#include "Os.h"
#include "OsImp_Debug.h"
#include "OsImp.h"

#define OS_ERRM_USED (STD_OFF)
#define OS_OPF_USED  (STD_ON)

#if (OS_ERRM_USED == STD_ON)
#include "ErrM.h"
#endif
#if (OS_OPF_USED == STD_ON)
#include "Opf_OsProfiler.h"
#else
#define OPF_PROFILE_ENABLED STD_OFF
#endif

#if ((HWRESOURCE_FAMILY(HWRESOURCE_TC33X)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_TC35X)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_TC36X)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_TC37X)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_TC38X)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_TC39X)))
#include "Det_Cfg.h"
#endif

#if (HWRESOURCE_FAMILY(HWRESOURCE_VCP3))
#include "Os_Arch_Regs.h"
#define OSIMP_TIMER_CTRL_NOISR (TIMER_CTRL_FREERUN | TIMER_CTRL_ENABLE | TIMER_CTRL_DIV1 | TIMER_CTRL_32BIT)
#endif

/* If you want to use T1, please block below macro and 
 * remove comment for T1Ad.h header file.
 */
#define T1AD_ENABLE_FUNCTION STD_OFF
/* #include "T1Ad.h" */

#if(T1AD_ENABLE_FUNCTION == STD_ON)
#include "T1_AppInterface.h"
#define T1_ENABLE_WAITEVENT  STD_OFF
#endif


/*******************************************************************************
**                      Function Prototypes                                   **
*******************************************************************************/
#if (OSIMP_DEBUG_CPULOAD == STD_ON)
/* Wrapper functions which are MCU-dependent */
static inline FUNC(void, OS_CODE) InitCPULoad(void);
static inline FUNC(void, OS_CODE) ITEntryForCPULoad(CoreIDType LddCoreId);
static inline FUNC(void, OS_CODE) SetIdleForCPULoad(CoreIDType LddCoreId);
static inline FUNC(void, OS_CODE) ExitIdleMode(CoreIDType LddCoreId);
#endif

#if ((HWRESOURCE_FAMILY(HWRESOURCE_TC33X)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_TC35X)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_TC36X)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_TC37X)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_TC38X)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_TC39X)))
static inline FUNC(void, OS_CODE) CeilISRPriority(CoreIDType LddCoreId, ISRType LddIsrId);
#endif

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#define OSIMP_START_SEC_CODE
#include "MemMap.h"

#if (OS_PROTECTION_HOOK == STD_ON)
FUNC(ProtectionReturnType, OS_CODE) ProtectionHook(StatusType Fatalerror)
{
  return PRO_SHUTDOWN;
}
#endif /* End of if (OS_PROTECTION_HOOK == STD_ON) */


#if (OS_ERROR_HOOK == STD_ON)
FUNC(void, OS_CODE) ErrorHook(StatusType Error)
{
  #if (OPF_PROFILE_ENABLED == STD_ON)
  #if (OS_MULTICORE == STD_ON)
  CoreIDType LddCoreId = GetCoreID();
  #endif
  /* Do not modify : Start */
  if (E_OS_LIMIT == Error)
  {
    #if (OPF_MULTICORE_ENABLED == STD_ON)
    if (LddCoreId < OPF_CORE_COUNT)
    #else
    #if (OS_MULTICORE == STD_ON)
    if (LddCoreId == OS_CORE_ZERO)
    #endif
    #endif
    {
      Opf_SetLimitErrorEvent();
    }
  }
  #endif
  AppCallbackOnSystemError(Error);
  /* Do not modify : End */
}
#endif /* End of if (OS_ERROR_HOOK == STD_ON) */


#if (OS_PRETASK_HOOK == STD_ON)
FUNC(void, OS_CODE) PreTaskHook(void)
{
}
#endif /* End of if (OS_PRETASK_HOOK == STD_ON) */


#if (OS_POSTTASK_HOOK == STD_ON)
FUNC(void, OS_CODE) PostTaskHook(void)
{
}
#endif /* End of if (OS_POSTTASK_HOOK == STD_ON) */


#if (OS_STARTUP_HOOK == STD_ON)
FUNC(void, OS_CODE) StartupHook(void)
{
  /* Do not modify : Start */
  #if (OPF_PROFILE_ENABLED == STD_ON)
  #if (OS_MULTICORE == STD_ON)
  CoreIDType LddCoreId = GetCoreID();
  #else
  CoreIDType LddCoreId = (CoreIDType)OS_ZERO;
  #endif

  #if (OPF_MULTICORE_ENABLED == STD_ON)
  if (LddCoreId < OPF_CORE_COUNT)
  #else
  #if (OS_MULTICORE == STD_ON)
  if (LddCoreId == OS_CORE_ZERO)
  #endif
  #endif
  {
    Opf_InitOsProfiler();
    Opf_StartOsProfiler();
  }
  #endif

  #if (OSIMP_DEBUG_STACKDEPTH == STD_ON)
  OsImp_FillStackPattern();
  #endif

  #if (OSIMP_DEBUG_CPULOAD == STD_ON)
  InitCPULoad();
  #endif
  /* Do not modify : End */
}
#endif /* End of if (OS_STARTUP_HOOK == STD_ON) */


#if (OS_SHUTDOWN_HOOK == STD_ON)
FUNC(void, OS_CODE) ShutdownHook(StatusType Error)
{
  /* Do not modify : Start */
  AppCallbackOnSystemError(Error);
  EcuM_Shutdown();
  /* Do not modify : End */
}
#endif /* End of if (OS_SHUTDOWN_HOOK == STD_ON) */


FUNC(void, OS_CODE) AppCallbackOnSystemError(StatusType ErrorId)
{
  /* Do not modify : Start */
  OsImp_UpdateOsErrorInfo(ErrorId);
  #if (OS_ERRM_USED == STD_ON)
  ErrM_OsErrorNotification(Error);
  #endif
  /* Do not modify : End */
}


#if (OS_PROFILING_HOOK == STD_ON)
FUNC(void, OS_CODE) Os_IsrEntryHook(CoreIDType LddCoreId, ISRType LddIsrId)
{
  #if (HWRESOURCE_FAMILY(HWRESOURCE_TC33X)) || (HWRESOURCE_FAMILY(HWRESOURCE_TC35X)) \
   || (HWRESOURCE_FAMILY(HWRESOURCE_TC36X)) || (HWRESOURCE_FAMILY(HWRESOURCE_TC37X)) \
   || (HWRESOURCE_FAMILY(HWRESOURCE_TC38X)) || (HWRESOURCE_FAMILY(HWRESOURCE_TC39X))
  CeilISRPriority(LddCoreId, LddIsrId);
  #endif

  /* Do not modify : Start */
  #if (OPF_PROFILE_ENABLED == STD_ON)
  #if (OPF_MULTICORE_ENABLED == STD_ON)
  if (LddCoreId < OPF_CORE_COUNT)
  #else
  #if (OS_MULTICORE == STD_ON)
  if (LddCoreId == OS_CORE_ZERO)
  #endif
  #endif
  {
    Opf_SetPreIsrEvent();
  }
  #endif

  /* CPU/Interrupt load */
  #if (OSIMP_DEBUG_CPULOAD == STD_ON)
  ITEntryForCPULoad(LddCoreId);
  #endif

  /* T1 Integration */
  #if(T1AD_ENABLE_FUNCTION == STD_ON)
    T1_START_Hook( LddCoreId, T1_START, LddIsrId);
  #endif /* T1 Integration */
  /* Do not modify : End */
}


FUNC(void, OS_CODE) Os_IsrExitHook(CoreIDType LddCoreId, ISRType LddIsrId)
{
  /* Do not modify : Start */
  #if (OPF_PROFILE_ENABLED == STD_ON)
  #if (OPF_MULTICORE_ENABLED == STD_ON)
  if (LddCoreId < OPF_CORE_COUNT)
  #else
  #if (OS_MULTICORE == STD_ON)
  if (LddCoreId == OS_CORE_ZERO)
  #endif
  #endif
  {
    Opf_SetPostIsrEvent();
  }
  #endif

  /* CPU/Interrupt load */
  #if (OSIMP_DEBUG_CPULOAD == STD_ON)
  OsImp_ITExitForCPULoad();

  SetIdleForCPULoad(LddCoreId);
  #endif

  /* T1 Integration */
  #if(T1AD_ENABLE_FUNCTION == STD_ON)
    T1_STOP_Hook( LddCoreId, T1_STOP, LddIsrId);
  #endif /* T1 Integration */
  /* Do not modify : End */
}


FUNC(void, OS_CODE) Os_TaskActivationHook(CoreIDType LddCoreId, TaskType LddTaskId)
{
  /* Do not modify : Start */
  #if (OPF_PROFILE_ENABLED == STD_ON)
  #if (OPF_MULTICORE_ENABLED == STD_ON)
  if (LddCoreId < OPF_CORE_COUNT)
  #else
  #if (OS_MULTICORE == STD_ON)
  if (LddCoreId == OS_CORE_ZERO)
  #endif
  #endif
  {
    Opf_SetTaskEvent((OpfTaskIDType)LddTaskId, OPF_TASK_ACTIVATED);
  }
  #endif

  /* T1 Integration */
  #if(T1AD_ENABLE_FUNCTION == STD_ON)
    T1_ACTIVATION_Hook( LddCoreId, T1_ACTIVATION, LddTaskId);
  #endif /* T1 Integration */
  /* Do not modify : End */
}


FUNC(void, OS_CODE) Os_TaskTerminationHook(CoreIDType LddCoreId, TaskType LddTaskId)
{
  /* Do not modify : Start */
  #if (OPF_PROFILE_ENABLED == STD_ON)
  #if (OPF_MULTICORE_ENABLED == STD_ON)
  if (LddCoreId < OPF_CORE_COUNT)
  #else
  #if (OS_MULTICORE == STD_ON)
  if (LddCoreId == OS_CORE_ZERO)
  #endif
  #endif
  {
    Opf_SetTaskEvent((OpfTaskIDType)LddTaskId, OPF_TASK_SUSPENDED);
  }
  #endif

  /* T1 Integration */
  #if(T1AD_ENABLE_FUNCTION == STD_ON)
    T1_STOP_Hook(LddCoreId, T1_STOP, LddTaskId);
  #endif /* T1 Integration */
  /* Do not modify : End */
}


FUNC(void, OS_CODE) Os_TaskPreemptionHook(CoreIDType LddCoreId, TaskType LddTaskId)
{
  /* Do not modify : Start */
  #if (OPF_PROFILE_ENABLED == STD_ON)
  #if (OPF_MULTICORE_ENABLED == STD_ON)
  if (LddCoreId < OPF_CORE_COUNT)
  #else
  #if (OS_MULTICORE == STD_ON)
  if (LddCoreId == OS_CORE_ZERO)
  #endif
  #endif
  {
    Opf_SetTaskEvent((OpfTaskIDType)LddTaskId, OPF_TASK_READY);
  }
  #endif
  /* Do not modify : End */
}


FUNC(void, OS_CODE) Os_TaskRunningHook(CoreIDType LddCoreId, TaskType LddTaskId, TaskStateType LddTaskState)
{
  /* Do not modify : Start */
  #if (OPF_PROFILE_ENABLED == STD_ON)
  OpfRecModeType LddOpfMode;
  LddOpfMode = Opf_GetOsProfilerRecMode();

  #if (OPF_MULTICORE_ENABLED == STD_ON)
  if (LddCoreId < OPF_CORE_COUNT)
  #else
  #if (OS_MULTICORE == STD_ON)
  if (LddCoreId == OS_CORE_ZERO)
  #endif
  #endif
  {
    /* Check restart */
    if (LddOpfMode == OPF_RECMODE_RESTART)
    {
      Opf_RestartOsProfiler();
    }
    Opf_SetTaskEvent((OpfTaskIDType)LddTaskId, OPF_TASK_RUNNING);
  }
  #endif

  /* T1 Integration */
  #if(T1AD_ENABLE_FUNCTION == STD_ON)
    if(LddTaskState == OS_READY_AND_WAITING)
      #if(T1_ENABLE_WAITEVENT == STD_ON)
        T1_RESUME_Hook(LddCoreId, T1_RESUME, LddTaskId);
      #else
        T1_START_Hook(LddCoreId, T1_START, LddTaskId);
      #endif
    else if(LddTaskState == OS_READY_AND_NEW)
      T1_START_Hook(LddCoreId, T1_START, LddTaskId);
  #endif  /* T1 Integration */

  /* Do not modify : End */
}


FUNC(void, OS_CODE) Os_TaskWaitingHook(CoreIDType LddCoreId, TaskType LddTaskId)
{
  /* Do not modify : Start */
  #if (OPF_PROFILE_ENABLED == STD_ON)
  #if (OPF_MULTICORE_ENABLED == STD_ON)
  if (LddCoreId < OPF_CORE_COUNT)
  #else
  #if (OS_MULTICORE == STD_ON)
  if (LddCoreId == OS_CORE_ZERO)
  #endif
  #endif
  {
    Opf_SetTaskEvent((OpfTaskIDType)LddTaskId, OPF_TASK_WAITING);
  }
  #endif

  /* T1 Integration */
  #if(T1AD_ENABLE_FUNCTION == STD_ON)
    #if(T1_ENABLE_WAITEVENT == STD_ON)
      T1_WAIT_Hook(LddCoreId, T1_WAIT, LddTaskId); // <-- 2019.07.04 inwon.kang edit from MDS
    #else
      T1_STOP_Hook(LddCoreId, T1_STOP, LddTaskId);
    #endif
  #endif /* T1 Integration */
  /* Do not modify : End */
}


FUNC(void, OS_CODE) Os_TaskReleaseHook(CoreIDType LddCoreId, TaskType LddTaskId)
{
  /* Do not modify : Start */
  #if (OPF_PROFILE_ENABLED == STD_ON)
  #if (OPF_MULTICORE_ENABLED == STD_ON)
  if (LddCoreId < OPF_CORE_COUNT)
  #else
  #if (OS_MULTICORE == STD_ON)
  if (LddCoreId == OS_CORE_ZERO)
  #endif
  #endif
  {
    Opf_SetTaskEvent((OpfTaskIDType)LddTaskId, OPF_TASK_READY);
  }
  #endif

  /* T1 Integration */
  #if(T1AD_ENABLE_FUNCTION == STD_ON)
    #if(T1_ENABLE_WAITEVENT == STD_ON)
      T1_RELEASE_Hook(LddCoreId, T1_RELEASE, LddTaskId);
    #else
      T1_ACTIVATION_Hook(LddCoreId, T1_ACTIVATION, LddTaskId);
    #endif
  #endif
  /* Do not modify : End */
}


FUNC(void, OS_CODE) Os_TaskKillHook(CoreIDType LddCoreId, TaskType LddTaskId)
{
}


FUNC(void, OS_CODE) Os_IsrKillHook(CoreIDType LddCoreId, ISRType LddIsrId)
{
  #if (OSIMP_DEBUG_CPULOAD == STD_ON)
  OsImp_ITExitForCPULoad();
  #endif
}


FUNC(void, OS_CODE) Os_IdleEntryHook(CoreIDType LddCoreId)
{
  /* Do not modify : Start */
  /* T1 Integration */
  #if(T1AD_ENABLE_FUNCTION == STD_ON)
  T1_AppBackgroundHandler();
  #endif /* T1 Integration */
  #if (OSIMP_DEBUG_CPULOAD == STD_ON)
  OsImp_SetIdleForCPULoad();
  #endif
  /* Do not modify : End */
}


FUNC(void, OS_CODE) Os_IdleExitHook(CoreIDType LddCoreId)
{
  /* Do not modify : Start */
  #if (OSIMP_DEBUG_CPULOAD == STD_ON)
  ExitIdleMode(LddCoreId);
  #endif
  /* Do not modify : End */
}
#endif /* if (OS_PROFILING_HOOK == STD_ON) */
/* polyspace-end DEFECT:UNUSED_PARAMETER */
/* polyspace-end MISRA-C3:2.7 */



/*******************************************************************************
**                      Mcu-dependent Function                                **
*******************************************************************************/
#if (OSIMP_DEBUG_CPULOAD == STD_ON)
#if (HWRESOURCE_FAMILY(HWRESOURCE_VCP3))
static inline FUNC(void, OS_CODE) InitCPULoad(void)
{
  /** initailize TIMER_8_1 for CPULoad Timer */
  OS_SETREG32(0u, TIMER_REG_TIMER1CONTROL(8));  //disable
  OS_SETREG32(1u, TIMER_REG_TIMER1INTCLR(8)); //clear interrupt
  //OS_SETREG32(uiTick, uiLoadValue); /* use free-run mode */
  /* Set Timer */
  OS_SETREG32(OSIMP_TIMER_CTRL_NOISR, TIMER_REG_TIMER1CONTROL(8));

  OsImp_InitCPULoad();
}
#else
static inline FUNC(void, OS_CODE) InitCPULoad(void)
{
  OsImp_InitCPULoad();
}
#endif


#if ((HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX)) ||\
	   (HWRESOURCE_FAMILY(HWRESOURCE_S32K31X)) ||\
	   (HWRESOURCE_FAMILY(HWRESOURCE_AXON)))
static inline FUNC(void, OS_CODE) ITEntryForCPULoad(CoreIDType LddCoreId)
{
  #if (OSIMP_USE_HW_TIMER == STD_OFF)
  OsImp_InITEntryhook[LddCoreId] = OSIMP_TRUE;
  #endif
  OsImp_ITEntryForCPULoad();
  #if (OSIMP_USE_HW_TIMER == STD_OFF)
  OsImp_InITEntryhook[LddCoreId] = OSIMP_FALSE;
  #endif
}
#elif (HWRESOURCE_FAMILY(HWRESOURCE_TC33X) ||\
       HWRESOURCE_FAMILY(HWRESOURCE_TC35X) ||\
       HWRESOURCE_FAMILY(HWRESOURCE_TC36X) ||\
       HWRESOURCE_FAMILY(HWRESOURCE_TC37X) ||\
       HWRESOURCE_FAMILY(HWRESOURCE_TC38X) ||\
       HWRESOURCE_FAMILY(HWRESOURCE_TC39X) ||\
	     HWRESOURCE_FAMILY(HWRESOURCE_VCP3)  ||\
       HWRESOURCE_FAMILY(HWRESOURCE_RH850U2AX))
static inline FUNC(void, OS_CODE) ITEntryForCPULoad(CoreIDType LddCoreId)
{
  (void)LddCoreId;
  OsImp_ITEntryForCPULoad();
}
#endif


#if ((HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX)) ||\
	   (HWRESOURCE_FAMILY(HWRESOURCE_S32K31X)) ||\
	   (HWRESOURCE_FAMILY(HWRESOURCE_AXON))    ||\
	   (HWRESOURCE_FAMILY(HWRESOURCE_VCP3)))
static inline FUNC(void, OS_CODE) SetIdleForCPULoad(CoreIDType LddCoreId)
{
  if(Os_GddCurIdleMode[LddCoreId] == IDLE_CS_HALT)
  {
    if ((*(Os_GpLinkTask[LddCoreId])).pLinkList != NULL_PTR)
    {
      if(Os_GpLinkTask[LddCoreId]->pLinkList->ddTaskID == LddCoreId)
      {
        OsImp_SetIdleForCPULoad();
      }
    }
  }
}
#elif ((HWRESOURCE_FAMILY(HWRESOURCE_TC33X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC35X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC36X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC37X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC38X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC39X)))
static inline FUNC(void, OS_CODE) SetIdleForCPULoad(CoreIDType LddCoreId)
{
  if ((*(Os_GpLinkTask[LddCoreId])).pLinkList != NULL_PTR)
  {
    if(Os_GpLinkTask[LddCoreId]->pLinkList->ddTaskID == LddCoreId)
    {
      OsImp_SetIdleForCPULoad();
    }
  }
}
#elif (HWRESOURCE_FAMILY(HWRESOURCE_RH850U2AX))
static inline FUNC(void, OS_CODE) SetIdleForCPULoad(CoreIDType LddCoreId)
{

}
#endif


#if ((HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX)) ||\
	   (HWRESOURCE_FAMILY(HWRESOURCE_S32K31X)) ||\
	   (HWRESOURCE_FAMILY(HWRESOURCE_AXON))    ||\
	   (HWRESOURCE_FAMILY(HWRESOURCE_VCP3))    ||\
	   (HWRESOURCE_FAMILY(HWRESOURCE_RH850U2AX)))
static inline FUNC(void, OS_CODE) ExitIdleMode(CoreIDType LddCoreId)
{
  if(Os_GddCurIdleMode[LddCoreId] == IDLE_CS_HALT)
  {
    OsImp_GblInIdleMode[LddCoreId] = OS_FALSE;
  }
}
#elif ((HWRESOURCE_FAMILY(HWRESOURCE_TC33X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC35X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC36X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC37X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC38X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC39X)))
static inline FUNC(void, OS_CODE) ExitIdleMode(CoreIDType LddCoreId)
{
  OsImp_GblInIdleMode[LddCoreId] = OS_FALSE;
}
#endif


#if ((HWRESOURCE_FAMILY(HWRESOURCE_TC33X)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_TC35X)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_TC36X)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_TC37X)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_TC38X)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_TC39X)))
static inline FUNC(void, OS_CODE) CeilISRPriority(CoreIDType LddCoreId, ISRType LddIsrId)
{
  /* Adjust ISR Priority to prevent Nesting ISR Operation */
  uint32 oldIcr;
  uint32 newIcr;

  if ((LddCoreId == OS_CORE_ZERO) && (LddIsrId != OsIsrOsCounter_Main))
  {
	oldIcr = (uint32)__mfcr(OS_ICR);
	newIcr = ((oldIcr & ~(uint32)OS_ICR_CCPN) | 254u);
	(void)__mtcr(OS_ICR, newIcr);
  }
  #if OS_CORE_COUNT > OS_CORE_ONE
  if ((LddCoreId == OS_CORE_ONE) && (LddIsrId != OsIsrOsCounter_Sub1))
  {
	oldIcr = (uint32)__mfcr(OS_ICR);
	newIcr = ((oldIcr & ~(uint32)OS_ICR_CCPN) | 254u);
	(void)__mtcr(OS_ICR, newIcr);
  }
  #endif
  #if OS_CORE_COUNT > OS_CORE_TWO
  if ((LddCoreId == OS_CORE_TWO) && (LddIsrId != OsIsrOsCounter_Sub2))
  {
	oldIcr = (uint32)__mfcr(OS_ICR);
	newIcr = ((oldIcr & ~(uint32)OS_ICR_CCPN) | 254u);
	(void)__mtcr(OS_ICR, newIcr);
  }
  #endif
  #if OS_CORE_COUNT > OS_CORE_THREE
  if ((LddCoreId == OS_CORE_THREE) && (LddIsrId != OsIsrOsCounter_Sub3))
  {
	oldIcr = (uint32)__mfcr(OS_ICR);
	newIcr = ((oldIcr & ~(uint32)OS_ICR_CCPN) | 254u);
	(void)__mtcr(OS_ICR, newIcr);
  }
  #endif
  #if OS_CORE_COUNT > OS_CORE_FOUR
  if ((LddCoreId == OS_CORE_FOUR) && (LddIsrId != OsIsrOsCounter_Sub4))
  {
	oldIcr = (uint32)__mfcr(OS_ICR);
	newIcr = ((oldIcr & ~(uint32)OS_ICR_CCPN) | 254u);
	(void)__mtcr(OS_ICR, newIcr);
  }
  #endif
  #if OS_CORE_COUNT > OS_CORE_FIVE
  if ((LddCoreId == OS_CORE_FIVE) && (LddIsrId != OsIsrOsCounter_Sub5))
  {
	oldIcr = (uint32)__mfcr(OS_ICR);
	newIcr = ((oldIcr & ~(uint32)OS_ICR_CCPN) | 254u);
	(void)__mtcr(OS_ICR, newIcr);
  }
  #endif
}


ISR (GPSR03_ISR)
{
	// dummy interrupt to use interrupt block
}
#endif
#endif /* end of #if (OSIMP_DEBUG_CPULOAD == STD_ON) */


#if (!HWRESOURCE_FAMILY(HWRESOURCE_RH850U2AX))
Std_ReturnType Det_ErrorHook(uint16 LusModuleId, uint8 LucInstanceId,
  uint8 LucApiId, uint8 LucErrorId)
{
	return E_OK;
}
#endif

#define OSIMP_STOP_SEC_CODE
#include "MemMap.h"
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/

