/*******************************************************************************
 **  (C) 2014 Hyundai AUTRON                                                   **
 **  Confidential Proprietary Information. Distribution Limited.               **
 **  Do Not Copy Without Prior Permission                                      **
 **                                                                            **
 **  SRC-MODULE: App_DiagnosticMonitor.c                                       **
 **                                                                            **
 **  TARGET    : All                                                           **
 **                                                                            **
 **  PRODUCT   : AUTOSAR Dem                                                   **
 **                                                                            **
 **  PURPOSE   : Sample code for testing Dem module                            **
 **                                                                            **
 **  PLATFORM DEPENDANT [yes/no]: no                                           **
 **                                                                            **
 **  TO BE CHANGED BY USER [yes/no]: yes                                       **
 **                                                                            **
 *******************************************************************************/

/*******************************************************************************
 **                      Include Section                                      **
 ******************************************************************************/
#include "Rte_SWC_DiagnosticMonitor.h"
#include "App_DiagnosticMonitor.h"
#include "Det.h"
#include "Dem.h"
/*******************************************************************************
 **                       Global Data                                          **
 *******************************************************************************/
typedef enum {
  DEM_TEST_FAILED,
  DEM_TEST_PASSED,
  DEM_TEST_PENDING,
  FIM_TEST_FAILED,
  FIM_TEST_PASSED,
  FIM_TEST_PENDING
}Dem_TestStateType_e;

#define SWC_DiagnosticMonitor_START_SEC_VAR_CLEARED_8
#include "SWC_DiagnosticMonitor_MemMap.h"
uint8 SwcDem_ComponentStatusChangedInvoked = 0U;
uint8 SwcDem_EventStatusChangedInvoked = 0U;
uint8 SwcDem_InitMonitorForEventInvoked = 0U;
#define SWC_DiagnosticMonitor_STOP_SEC_VAR_CLEARED_8
#include "SWC_DiagnosticMonitor_MemMap.h"

#define SWC_DiagnosticMonitor_START_SEC_VAR_CLEARED_32
#include "SWC_DiagnosticMonitor_MemMap.h"
uint32 SwcDem_TestPhase = 0U;
boolean SwcFim_Permission = FALSE;
#define SWC_DiagnosticMonitor_STOP_SEC_VAR_CLEARED_32
#include "SWC_DiagnosticMonitor_MemMap.h"

Dem_TestStateType_e IntTst_Diag_TestCase[4] = {
		DEM_TEST_FAILED,
		DEM_TEST_FAILED,
		DEM_TEST_FAILED,
		FIM_TEST_FAILED
};
/*******************************************************************************
 **                      Function Definitions                                  **
 *******************************************************************************/
#define SWC_DiagnosticMonitor_START_SEC_CODE
#include "SWC_DiagnosticMonitor_MemMap.h"

/*******************************************************************************
 ** Function Name        : InitMonitorForEvent_DEM_E_TEST                      **
 **                                                                            **
 ** Service ID           : None                                                **
 **                                                                            **
 ** Description          : The Dem module provides the interface               **
 **                        InitMonitorForEvent* to trigger the initalization   **
 **                        of a diagnostic monitor                             **
 **                                                                            **
 ** Sync/Async           : Synchronous                                         **
 **                                                                            **
 ** Re-entrancy          : Non Reentrant                                       **
 **                                                                            **
 ** Input Parameters     : InitMonitorReason                                   **
 **                        - DEM_INIT_MONITOR_CLEAR: Event was cleared         **
 **                          and all internal values and states are reset      **
 **                                                                            **
 **                        - DEM_INIT_MONITOR_RESTART: Operation cycle of      **
 **                          the event was (re-)started.                       **
 **                                                                            **
 ** InOut parameter      : None                                                **
 **                                                                            **
 ** Output Parameters    : None                                                **
 **                                                                            **
 ** Return parameter     : RTE_E_OK                                            **
 **                                                                            **
 ** Preconditions        :                                                     **
 **                                                                            **
 ** Remarks              :                                                     **
 *******************************************************************************/
FUNC(Std_ReturnType, SWC_DiagnosticMonitor_CODE) InitMonitorForEvent_DEM_E_TEST(
	VAR(Dem_InitMonitorReasonType, AUTOMATIC) InitMonitorReason)
{
	switch (InitMonitorReason)
	{
		case DEM_INIT_MONITOR_CLEAR:
		break;
		
		case DEM_INIT_MONITOR_RESTART:
		break;
		
		default:
		break;
	}

	SwcDem_InitMonitorForEventInvoked = 1;

	return RTE_E_OK;
}

/*******************************************************************************
 ** Function Name        : CBReadData_DE_0001                                  **
 **                                                                            **
 ** Service ID           : None                                                **
 **                                                                            **
 ** Description          : Requests the current value of the data element      **
 **                                                                            **
 ** Sync/Async           : Synchronous                                         **
 **                                                                            **
 ** Re-entrancy          : Non Reentrant                                       **
 **                                                                            **
 ** Input Parameters     : Data -containing the value of the data element      **
 **                                                                            **
 ** InOut parameter      : None                                                **
 **                                                                            **
 ** Output Parameters    : None                                                **
 **                                                                            **
 ** Return parameter     :                                                     **
 **  - RTE_E_OK : Operation was successful                                     **
 *  - RTE_E_CSDataServices_DE_0001_E_NOT_OK : Operation failed                **
 **                                                                            **
 ** Preconditions        :                                                     **
 **                                                                            **
 ** Remarks              :                                                     **
 *******************************************************************************/
FUNC(Std_ReturnType, SWC_DiagnosticMonitor_CODE) CBReadData_DE_0001(
	P2VAR(uint8, AUTOMATIC, RTE_APPL_DATA) Data,  VAR(Dem_MonitorDataType, AUTOMATIC) monitorData0)
{
	Data[0] = 0xA5;
	Data[1] = 0xB5;
	Data[2] = 0xC5;

	return RTE_E_OK;
}

/*******************************************************************************
 ** Function Name        : CBStatusEvt_DEM_E_TEST_EVENT1                       **
 **                                                                            **
 ** Service ID           : None                                                **
 **                                                                            **
 ** Description          : Triggers on changes of the event status byte        **
 **                                                                            **
 ** Sync/Async           : Synchronous                                         **
 **                                                                            **
 ** Re-entrancy          : Non Reentrant                                       **
 **                                                                            **
 ** Input Parameters     : EventStatusOld                                      **
 **                        - UDS DTC status byte of event before change        **
 **                        EventStatusNew                                      **
 **                       - UDS DTC status byte of event after change          **
 **                                                                            **
 ** InOut parameter      : None                                                **
 **                                                                            **
 ** Output Parameters    : None                                                **
 **                                                                            **
 ** Return parameter     : RTE_E_OK                                            **
 **                                                                            **
 ** Preconditions        :                                                     **
 **                                                                            **
 ** Remarks              :                                                     **
 *******************************************************************************/
 FUNC(void, SWC_DiagnosticMonitor_CODE) CBStatusEvt_DEM_E_TEST_EVENT1(
 VAR(Dem_UdsStatusByteType, AUTOMATIC) EventStatusByteOld,
 VAR(Dem_UdsStatusByteType, AUTOMATIC) EventStatusByteNew)
{
	SwcDem_EventStatusChangedInvoked = 1;
	//  return RTE_E_OK;
}

/*******************************************************************************
 ** Function Name        : DiagnosticMonitor                                   **
 **                                                                            **
 ** Service ID           : None                                                **
 **                                                                            **
 ** Description          : Sample runnable                                     **
 **                                                                            **
 ** Sync/Async           : Synchronous                                         **
 **                                                                            **
 ** Re-entrancy          : Non Reentrant                                       **
 **                                                                            **
 ** Input Parameters     : None                                                **
 **                                                                            **
 ** InOut parameter      : None                                                **
 **                                                                            **
 ** Output Parameters    : None                                                **
 **                                                                            **
 ** Return parameter     : None                                                **
 **                                                                            **
 ** Preconditions        :                                                     **
 **                                                                            **
 ** Remarks              :                                                     **
 *******************************************************************************/
FUNC(void, SWC_DiagnosticMonitor_CODE) DiagnosticMonitor(void)
{
	VAR(Std_ReturnType, RTE_DATA) LddRetVal = RTE_E_OK;
	
	switch (SwcDem_TestPhase)
	{
		/* Dem Test Case 1*/
		case 1:
			SwcDem_InitMonitorForEventInvoked = 0U;
			LddRetVal = Rte_Call_SWC_DiagnosticMonitor_OpCycle_POWER_CYCLE_RestartOperationCycle();
			if (RTE_E_OK != LddRetVal)
				break;
			SwcDem_TestPhase += 1;
		break;
		case 2:
			if (1U != SwcDem_InitMonitorForEventInvoked)
			{
				LddRetVal = RTE_E_DiagnosticMonitor_E_NOT_OK;
				break;
			}
			IntTst_Diag_TestCase[0] = DEM_TEST_PASSED;
			SwcDem_TestPhase += 1;
		break;
		/* Dem Test Case 2*/
		case 3:
			if (Dem_PrimaryEventMemory[0].EventIdRef != 0U || Dem_PrimaryEventMemory[1].EventIdRef != 0U)
			{
				LddRetVal = RTE_E_DiagnosticMonitor_E_NOT_OK;
				break;
			}
			LddRetVal = Rte_Call_Event_DEM_E_TEST_EVENT1_SetEventStatus(DEM_EVENT_STATUS_FAILED);
			if (RTE_E_OK != LddRetVal)
				break;
			LddRetVal = Rte_Call_Event_DEM_E_TEST_EVENT2_SetEventStatus(DEM_EVENT_STATUS_FAILED);
			if (RTE_E_OK != LddRetVal)
				break;
			if (DemConf_DemEventParameter_DEM_E_TEST_EVENT1 != Dem_PrimaryEventMemory[0].EventIdRef || DemConf_DemEventParameter_DEM_E_TEST_EVENT2 != Dem_PrimaryEventMemory[1].EventIdRef)
			{
				LddRetVal = RTE_E_DiagnosticMonitor_E_NOT_OK;
				break;
			}
			IntTst_Diag_TestCase[1] = DEM_TEST_PASSED;
			SwcDem_TestPhase += 1;
		break;
		/* Dem Test Case 3*/
		case 4:
			SwcDem_EventStatusChangedInvoked = 0;
			LddRetVal = Rte_Call_Event_DEM_E_TEST_EVENT1_SetEventStatus(DEM_EVENT_STATUS_PASSED);
			if (RTE_E_OK != LddRetVal)
				break;
			IntTst_Diag_TestCase[2] = DEM_TEST_PENDING;
			SwcDem_TestPhase += 1;
		break;
		case 5:
			if (SwcDem_EventStatusChangedInvoked != 1)
			{
				LddRetVal = RTE_E_DiagnosticMonitor_E_NOT_OK;
				break;
			}
			IntTst_Diag_TestCase[2] = DEM_TEST_PASSED;
			SwcDem_TestPhase += 1;
		break;
		/* FiM Test Case 1*/
		case 6:
			LddRetVal = Rte_Call_SWC_DiagnosticMonitor_OpCycle_POWER_CYCLE_RestartOperationCycle();
			if (RTE_E_OK != LddRetVal)
				break;
			SwcDem_TestPhase += 1;
		break;
		case 7:
			LddRetVal = Rte_Call_Event_DEM_E_TEST_EVENT1_SetEventStatus(DEM_EVENT_STATUS_PASSED);
			if (RTE_E_OK != LddRetVal)
				break;
			SwcDem_TestPhase += 1;
		break;
		case 8:
			LddRetVal = Rte_Call_SWC_DiagnosticMonitor_FiM01_FunctionInhibition_GetFunctionPermission(&SwcFim_Permission);
			if (RTE_E_OK != LddRetVal)
				break;
			if (SwcFim_Permission == FALSE)
			{
				LddRetVal = RTE_E_DiagnosticMonitor_E_NOT_OK;
				break;
			}
			IntTst_Diag_TestCase[3] = FIM_TEST_PENDING;
			SwcDem_TestPhase += 1;
		break;
		case 9:
			LddRetVal = Rte_Call_Event_DEM_E_TEST_EVENT1_SetEventStatus(DEM_EVENT_STATUS_FAILED);
			if (RTE_E_OK != LddRetVal)
				break;
			SwcDem_TestPhase += 1;
		break;
		case 10:
			LddRetVal = Rte_Call_SWC_DiagnosticMonitor_FiM01_FunctionInhibition_GetFunctionPermission(&SwcFim_Permission);
			if (RTE_E_OK != LddRetVal)
				break;
			if (SwcFim_Permission == TRUE)
			{
				LddRetVal = RTE_E_DiagnosticMonitor_E_NOT_OK;
				break;
			}
			IntTst_Diag_TestCase[3] = FIM_TEST_PASSED;
			SwcDem_TestPhase += 1;
		break;
	}
	if(LddRetVal != RTE_E_OK || SwcDem_TestPhase == 11)
		SwcDem_TestPhase = 0U;
}
#define SWC_DiagnosticMonitor_STOP_SEC_CODE
#include "SWC_DiagnosticMonitor_MemMap.h"
/*******************************************************************************
 **                      End of File                                           **
 *******************************************************************************/

