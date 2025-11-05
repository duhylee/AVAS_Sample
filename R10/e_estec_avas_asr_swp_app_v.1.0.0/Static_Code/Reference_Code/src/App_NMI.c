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
#include "App_NMI.h"
#include "OsImp_Arch_EccConfig.h"
#include "OsImp.h"

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/

#define OSIMP_START_SEC_CODE
#include "MemMap.h"
/*******************************************************************************
* Function             : Os_CallBackNMInterrupt
*
* Service ID           : NA
*
* Description          : This function is a callback function for Non-Maskable Interrupts
*
* Sync/Async           : NA
*
* Re-entrancy          : Non Re-entrant
*
* Parameters           : None
*
* @return              : None
*
* @pre                 : OsImp_Init() should be called
*
* @remarks             : Global Variable(s)     :
*                        None
*
*                        Function(s) invoked    :
*                        OS_GET_CORE_ID, OS_INFINITELOOP, App_ResetMCU,
*                        App_CheckRamEccStatus, App_CheckPFlashEccStatus,
*                        ShutdownOs
******************************************************************************/
FUNC(void, OS_CALLOUT_CODE) Os_CallBackNMInterrupt(void)
{
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  Std_ReturnType LddError;

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);
  
  LddError = App_CheckRamEccStatus();

  /* SRAM ECC error!! */
  if (LddError != E_OK)
  {
    /* Do system reset in master core */
    #if (OS_MULTICORE == STD_ON)
    if(OS_CORE_ID == OS_CORE_ID_MASTER)
    #endif
    {
      /* user code - start */
	  
      /* user code - emd */
      /* reset */
      App_ResetMCU();
    }
    #if (OS_MULTICORE == STD_ON)
    else
    {
      /* slave core wait until master core request reset */
      OS_INFINITELOOP();
    }
    #endif
  }

  LddError = App_CheckPFlashEccStatus();

  /* Code Flash ECC error!! */
  if (LddError != E_OK)
  {
    #if (OS_MULTICORE == STD_ON)
    if(OS_CORE_ID == OS_CORE_ID_MASTER)
    #endif
    {
      /* user code - start */
	  
      /* user code - emd */
      /* reset */
      App_ResetMCU();
    }
    #if (OS_MULTICORE == STD_ON)
    else
    {
      /* sub core wait until master core request reset */
      /* need to check WDT timeout, it can make WDT reset */
      OS_INFINITELOOP();
    }
    #endif
  }
  ShutdownOS(E_OS_SYS_NMI);
}

/*******************************************************************************
* Function             : App_ResetMCU
*
* Service ID           : NA
*
* Description          : This function is for Software reset
*                        without using RAM area
*
* Sync/Async           : NA
*
* Re-entrancy          : Non Re-entrant
*
* Parameters           : None
*
* @return              : None
*
* @pre                 : None
*
* @remarks             : Global Variable(s)     :
*                        None
*
*                        Function(s) invoked    :
*                        None
******************************************************************************/
#if ((HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX))||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX))||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX))||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX)))
static inline FUNC(void, OS_COCE) App_ResetMCU(void)
{
  OsImp_ResetMCU();
}
#endif

/*******************************************************************************
* Function             : App_CheckRamEccStatus
*
* Service ID           : NA
*
* Description          : This function check Ram Ecc status
*
* Sync/Async           : NA
*
* Re-entrancy          : Non Re-entrant
*
* Parameters           : None
*
* @return              : LddError
*
* @pre                 : None
*
* @remarks             : Global Variable(s)     :
*                        None
*
*                        Function(s) invoked    :
*                        None
******************************************************************************/
#if ((HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX))||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX))||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX))||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX)))
static inline FUNC(Std_ReturnType, OS_COCE) App_CheckRamEccStatus(void)
{
  Std_ReturnType LddError = E_OK;
  
  /* Do not modify : Start */
  CONSTP2VAR(OsImp_FaultStructType, OS_CONST, REG_SPACE) faultStructPtr = OSIMP_FAULT_STRUCT1;
  uint32 LulRamEccFlag = 0;

  /* check RAM ECC Flag */
  LulRamEccFlag = faultStructPtr->STATUS.U;

  #if (HWRESOURCE_MCU(HWRESOURCE_CYT6BJXX))
  if (((LulRamEccFlag & OSIMP_FAULT_RAMC0_NC_ECC) == OSIMP_FAULT_RAMC0_NC_ECC)
  || ((LulRamEccFlag & OSIMP_FAULT_RAMC1_NC_ECC) == OSIMP_FAULT_RAMC1_NC_ECC)
  || ((LulRamEccFlag & OSIMP_FAULT_RAMC2_NC_ECC) == OSIMP_FAULT_RAMC2_NC_ECC)
  || ((LulRamEccFlag & OSIMP_FAULT_CM7_0_TCM_NC_ECC) == OSIMP_FAULT_CM7_0_TCM_NC_ECC)
  || ((LulRamEccFlag & OSIMP_FAULT_CM7_1_TCM_NC_ECC) == OSIMP_FAULT_CM7_1_TCM_NC_ECC)
  || ((LulRamEccFlag & OSIMP_FAULT_CM7_2_TCM_NC_ECC) == OSIMP_FAULT_CM7_2_TCM_NC_ECC)
  || ((LulRamEccFlag & OSIMP_FAULT_CM7_3_TCM_NC_ECC) == OSIMP_FAULT_CM7_3_TCM_NC_ECC))
  #elif (HWRESOURCE_MCU(HWRESOURCE_CYT4BFXX))
  if (((LulRamEccFlag & OSIMP_FAULT_RAMC0_NC_ECC) == OSIMP_FAULT_RAMC0_NC_ECC)
  || ((LulRamEccFlag & OSIMP_FAULT_RAMC1_NC_ECC) == OSIMP_FAULT_RAMC1_NC_ECC)
  || ((LulRamEccFlag & OSIMP_FAULT_RAMC2_NC_ECC) == OSIMP_FAULT_RAMC2_NC_ECC)
  || ((LulRamEccFlag & OSIMP_FAULT_CM7_0_TCM_NC_ECC) == OSIMP_FAULT_CM7_0_TCM_NC_ECC)
  || ((LulRamEccFlag & OSIMP_FAULT_CM7_1_TCM_NC_ECC) == OSIMP_FAULT_CM7_1_TCM_NC_ECC))
  #elif ((HWRESOURCE_MCU(HWRESOURCE_CYT4BBXX)) || (HWRESOURCE_MCU(HWRESOURCE_CYT3BBXX)))
  if (((LulRamEccFlag & OSIMP_FAULT_RAMC0_NC_ECC) == OSIMP_FAULT_RAMC0_NC_ECC)
  || ((LulRamEccFlag & OSIMP_FAULT_RAMC1_NC_ECC) == OSIMP_FAULT_RAMC1_NC_ECC)
  || ((LulRamEccFlag & OSIMP_FAULT_CM7_0_TCM_NC_ECC) == OSIMP_FAULT_CM7_0_TCM_NC_ECC)
  || ((LulRamEccFlag & OSIMP_FAULT_CM7_1_TCM_NC_ECC) == OSIMP_FAULT_CM7_1_TCM_NC_ECC))
  #else
  if (((LulRamEccFlag & OSIMP_FAULT_RAMC0_NC_ECC) == OSIMP_FAULT_RAMC0_NC_ECC)
  || ((LulRamEccFlag & OSIMP_FAULT_RAMC1_NC_ECC) == OSIMP_FAULT_RAMC1_NC_ECC))
  #endif
  {
    LddError = E_NOT_OK;
  }

  return LddError;
}
#endif


/*******************************************************************************
* Function             : App_CheckPFlashEccStatus
*
* Service ID           : NA
*
* Description          : This function check PFlash Ecc status
*
* Sync/Async           : NA
*
* Re-entrancy          : Non Re-entrant
*
* Parameters           : None
*
* @return              : LddError
*
* @pre                 : None
*
* @remarks             : Global Variable(s)     :
*                        None
*
*                        Function(s) invoked    :
*                        None
******************************************************************************/
#if ((HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX))||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX))||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX))||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX)))
static inline FUNC(Std_ReturnType, OS_COCE) App_CheckPFlashEccStatus(void)
{
  Std_ReturnType LddError = E_OK;
    /* Do not modify : Start */
  CONSTP2VAR(OsImp_FaultStructType, OS_CONST, REG_SPACE) faultStructPtr = OSIMP_FAULT_STRUCT1;
  uint32 LulPFlashEccFlag = 0;

  /* check FLASH ECC Flag */
  LulPFlashEccFlag = faultStructPtr->STATUS.U;

  if ((LulPFlashEccFlag & OSIMP_FAULT_FLASHC_MAIN_NC_ECC) == OSIMP_FAULT_FLASHC_MAIN_NC_ECC)
  {
    LddError = E_NOT_OK;
  }


  return LddError;
}
#endif

#define OSIMP_STOP_SEC_CODE
#include "MemMap.h"
