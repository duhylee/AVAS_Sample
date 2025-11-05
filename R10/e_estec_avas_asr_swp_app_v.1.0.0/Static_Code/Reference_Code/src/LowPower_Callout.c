/*******************************************************************************
**                            HYUNDAI MOTORS GROUP                            **
**                                                                            **
**                            All rights reserved                             **
**                                                                            **
**            You can NOT use this sample code for Product Release            **
*******************************************************************************/
/*******************************************************************************
**                              Revision History                              **
********************************************************************************
** Revision   Date          By            Description                         **
********************************************************************************
*******************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/

#include "LowPower_Callout.h"
#include "Rte_IoHwAb.h"
#include "IoHwAb_IOManager.h"
#include "WdgStack_Callout.h"
#include "WdgM.h"
#include "Gpt.h"
#include "OsImp_Debug.h"
#include "Hsm_HostAPI_Traveo2.h"
#include "Hsm_HostAPI.h"
#include "Os.h"


/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
#define ECUM_SYST_CSR_ENABLE_MASK 0x00000001u
#define ECUM_SCR_SLEEPDEEP_MASK   0x00000004u

#if (ECUM_MULTI_CORE_SUPPORT == STD_ON)
/* IPC STURCT2 INTR Register Information */
#define ECUM_IPC_STRUCUT3_INTR_SET_REG               (*(volatile uint32*)0x40221064u)
#define ECUM_IPC_STRUCUT3_INTR_MASK_REG              (*(volatile uint32*)0x40221068u)

#define ECUM_IPC_STRUCUT4_INTR_SET_REG               (*(volatile uint32*)0x40221084u)
#define ECUM_IPC_STRUCUT4_INTR_MASK_REG              (*(volatile uint32*)0x40221088u)

#define ECUM_IPC_STRUCUT5_INTR_SET_REG               (*(volatile uint32*)0x402210a4u)
#define ECUM_IPC_STRUCUT5_INTR_MASK_REG              (*(volatile uint32*)0x402210a8u)

#define PERI_MS_PPU_FX_IPC_INTR_STRUCT6_SET_REG      (*(volatile uint32*)0x402210c4u)
#define PERI_MS_PPU_FX_IPC_INTR_STRUCT6_MASK_REG     (*(volatile uint32*)0x402210c8u)

#define PERI_MS_PPU_FX_IPC_INTR_STRUCT7_SET_REG      (*(volatile uint32*)0x402210e4u)
#define PERI_MS_PPU_FX_IPC_INTR_STRUCT7_MASK_REG     (*(volatile uint32*)0x402210e8u)

#define PERI_MS_PPU_FX_IPC_INTR_STRUCT8_SET_REG      (*(volatile uint32*)0x40221100u)
#define PERI_MS_PPU_FX_IPC_INTR_STRUCT8_MASK_REG     (*(volatile uint32*)0x40221108u)

#define PERI_MS_PPU_FX_IPC_INTR_STRUCT9_SET_REG      (*(volatile uint32*)0x40221124u)
#define PERI_MS_PPU_FX_IPC_INTR_STRUCT9_MASK_REG     (*(volatile uint32*)0x40221128u)


#endif

/* polyspace-begin MISRA-C3:11.4 [Justified:Low] "It is for accessing register address" */
/* polyspace-begin MISRA-C3:20.7 [Jusitifed:Low] "To access Register address" */
CONSTP2VAR(volatile Mcu_Cm4ScsRegType, AUTOMATIC, REGSPACE) EcuM_Cm4ScsRegBaseAddr =
                                    (volatile Mcu_Cm4ScsRegType *)MCU_SYSTEM_CM4_SCS_REG_BASE_ADDR;
/* polyspace-end MISRA-C3:11.4 [Justified:Low] "It is for accessing register address" */
/* polyspace-end MISRA-C3:20.7 [Jusitifed:Low] "To access Register address" */

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#define ECUM_START_SEC_CALLOUT_CODE
#include "MemMap.h"

/*******************************************************************************
 * Function Name        : EcuM_H2LTransition_Callout_Swp
 *
 * Service ID           : NA
 *
 * Description          : Callout for SWP in Sleep Sequence
 *
 * Sync/Async           : Synchronous
 *
 * Re-entrancy          : Non Re-entrant
 *
 * Parameters           : None
 *
 * @return              : void
 *
 * @pre                 : None
 *
 * @remarks             : Global Variable(s)     :
 *                        None
 *
 *                        Function(s) invoked    :
 *                        SchM_Enter_EcuM_WAKEUP_STATUS_PROTECTION(),
 *                        SchM_Exit_EcuM_WAKEUP_STATUS_PROTECTION(),
 *                        WdgStack_TransitHighToLow(),
 *                        IoHwAb_IOMH2L(), Os_DebugH2L(), Gpt_SetMode()
 ******************************************************************************/
FUNC(void, ECUM_CALLOUT_CODE) EcuM_H2LTransition_Callout_Swp(void)
{
  SchM_Enter_EcuM_WAKEUP_STATUS_PROTECTION();

  /* Stop OS Counter for Main Core */
  EcuM_Cm4ScsRegBaseAddr->SYST_CSR &= ~ECUM_SYST_CSR_ENABLE_MASK;

  SchM_Exit_EcuM_WAKEUP_STATUS_PROTECTION();

  #if (IOHWAB_USE_IO_MAN == STD_ON)
  (void)IoHwAb_IOMH2L();
  #endif
  (void)OsImp_DebugH2L();

  (void)WdgStack_TransitHighToLow();

  /* All Gpt channels that are not enabled for wakeup and
   * all enabled GPT Predef Timers are stopped. */
  Gpt_SetMode(GPT_MODE_SLEEP);
}

/*******************************************************************************
 * Function Name        : EcuM_H2LTransition_Callout_App
 *
 * Service ID           : NA
 *
 * Description          : User Callout for Sleep Sequence
 *                        The application should take the necessary action here
 *                        before switching to Low Power Mode
 *                        - Disable unnecessary peripherals in Low Power Mode
 *                        - Enable Wakeup sources(ex: Icu channel, Gpt channel)
 *                        - Check early wakeup
 *                        - Apply workaround for MCU Errata
 *                        - etc
 *
 * Sync/Async           : Synchronous
 *
 * Re-entrancy          : Non Re-entrant
 *
 * Parameters           : None
 *
 * @return              : void
 *
 * @pre                 : None
 *
 * @remarks             : Global Variable(s)     :
 *                        None
 *
 *                        Function(s) invoked    :
 *                        Icu_EnableEdgeDetection(), Icu_EnableNotification(),
 *                        Icu_DisableEdgeDetection(), Icu_DisableNotification(),
 *                        IoHwAb_DigDirReadDirect(), EcuM_SetWakeupEvent(),
 *                        SchM_Enter_EcuM_WAKEUP_STATUS_PROTECTION(),
 *                        SchM_Exit_EcuM_WAKEUP_STATUS_PROTECTION()
 ******************************************************************************/
FUNC(void, ECUM_CALLOUT_CODE) EcuM_H2LTransition_Callout_App(void)
{
  IoHwAb_LevelType LddLevel;
  EcuM_WakeupSourceType LddWakeupMask;
  uint16 irqList[1];
  uint8 Hsm_Status;
  Std_ReturnType ret = E_NOT_OK;

  SchM_Enter_EcuM_WAKEUP_STATUS_PROTECTION();

  LddWakeupMask = ECUM_WKSOURCE_NONE;

  /* Enable Wakeup Signals */
  (void)Icu_EnableEdgeDetection(IcuConf_IcuChannel_IcuChannel_FD_CAN_1_RX);
  (void)Icu_EnableNotification(IcuConf_IcuChannel_IcuChannel_FD_CAN_1_RX);
  
  /*****************************************************************************
   * Check that the pin level has already changed before ICU Edge Detection is
   * enabled
   ****************************************************************************/
  (void)IoHwAb_DigDirReadDirect((uint16)IoHwAbDigitalDirectLogical_FD_CAN_1_RX, &LddLevel);

  if (LddLevel == (IoHwAb_LevelType)IOHWAB_LOW)
  {
    LddWakeupMask |= ECUM_WKSOURCE_FD_CAN_1_RX_POLL;
  }
  
  if (LddWakeupMask != ECUM_WKSOURCE_NONE)
  {
    /* Disable all Wakeup Signals */
    (void)Icu_DisableEdgeDetection(IcuConf_IcuChannel_IcuChannel_FD_CAN_1_RX);
    (void)Icu_DisableNotification(IcuConf_IcuChannel_IcuChannel_FD_CAN_1_RX);
  }
  
  SchM_Exit_EcuM_WAKEUP_STATUS_PROTECTION();

  if ((LddWakeupMask & ECUM_WKSOURCE_FD_CAN_1_RX_POLL) == ECUM_WKSOURCE_FD_CAN_1_RX_POLL)
  {
    /* Do not execute in interrupt disabled region */
    (void)EcuM_SetWakeupEvent(ECUM_WKSOURCE_FD_CAN_1_RX_POLL);
  }


  /* FD_CAN_1_RX */
  irqList[0] = 36;

  /* set FD_CAN_1 to wakeup source of HSM core */
  ret = HSM_SetWakeupTrigger(irqList, 1);

  if (ret == E_OK)
  {
      /* request to sleep HSM core */
      ret = HSM_Sleep();
      if (ret == E_OK)
      {
        /* HSM_Sleep succeeded */
	    /* Check sleep status if HSM_Sleep succeeded */
    	Hsm_Status = HSM_IsSleepStatus();
	    if(Hsm_Status == TRUE)
	    {
		  /* HSM_Sleep succeeded */
	    }
	    if(Hsm_Status == FALSE)
	    {
		  while (1)
		  {

		  }
	    }
      }

      if (ret != E_OK)
      {
        /* HSM_Sleep failed */
    	  ret = HSM_Sleep();
      }
  }

  if (ret != E_OK)
  {
      /* HSM_SetWakeupTrigger failed */
  }

}

/*******************************************************************************
 * Function Name        : EcuM_L2HTransition_Callout_Swp
 *
 * Service ID           : NA
 *
 * Description          : Callout for SWP in Wakeup Sequence
 *
 * Sync/Async           : Synchronous
 *
 * Re-entrancy          : Non Re-entrant
 *
 * Parameters           : None
 *
 * @return              : void
 *
 * @pre                 : None
 *
 * @remarks             : Global Variable(s)     :
 *                        None
 *
 *                        Function(s) invoked    :
 *                        WdgStack_TransitLowToHigh(), WdgM_PmModeChange(),
 *                        SchM_Enter_EcuM_WAKEUP_STATUS_PROTECTION(),
 *                        SchM_Exit_EcuM_WAKEUP_STATUS_PROTECTION(),
 *                        IoHwAb_IOML2H(), Gpt_SetMode()
 ******************************************************************************/
FUNC(void, ECUM_CALLOUT_CODE) EcuM_L2HTransition_Callout_Swp(void)
{
  /* All channels and all enabled GPT Predef Timers are permitted to run.
   * Restart all enabled GPT Predef Timers
   * but does not restart any timer channels that were stopped */
#if (ECUM_MULTI_CORE_SUPPORT == STD_ON)
  /* Wakeup M7_1 Core */
	ECUM_IPC_STRUCUT3_INTR_SET_REG = 1u;
	ECUM_IPC_STRUCUT3_INTR_MASK_REG = 1u;

	ECUM_IPC_STRUCUT4_INTR_SET_REG = 1u;
	ECUM_IPC_STRUCUT4_INTR_MASK_REG = 1u;

    ECUM_IPC_STRUCUT5_INTR_SET_REG = 1u;
    ECUM_IPC_STRUCUT5_INTR_MASK_REG = 1u;

  /* Set interrupt for Core 0 */
    PERI_MS_PPU_FX_IPC_INTR_STRUCT6_SET_REG = 0x10000u;
  /* Set interrupt for Core 1 */
    PERI_MS_PPU_FX_IPC_INTR_STRUCT7_SET_REG = 0x10000u;
  /* Set interrupt for Core 1 */
    PERI_MS_PPU_FX_IPC_INTR_STRUCT8_SET_REG = 0x10000u;
   /* Set interrupt for Core 1 */
    PERI_MS_PPU_FX_IPC_INTR_STRUCT9_SET_REG = 0x10000u;

#endif
  (void)Gpt_SetMode(GPT_MODE_NORMAL);

  #if (IOHWAB_USE_IO_MAN == STD_ON)
//  (void)IoHwAb_IOML2H();
  #endif

  (void)WdgStack_TransitLowToHigh();

  SchM_Enter_EcuM_WAKEUP_STATUS_PROTECTION();

  /* Resume OS Counter for Main Core */
  EcuM_Cm4ScsRegBaseAddr->SYST_CSR |= ECUM_SYST_CSR_ENABLE_MASK;
  /* Clear SLEEPDEEP bit from System Control Register in Core */
  EcuM_Cm4ScsRegBaseAddr->SCR &= ~ECUM_SCR_SLEEPDEEP_MASK;

  SchM_Exit_EcuM_WAKEUP_STATUS_PROTECTION();
}

/*******************************************************************************
 * Function Name        : EcuM_L2HTransition_Callout_App
 *
 * Service ID           : NA
 *
 * Description          : User Callout for Wakeup Sequence
 *                        The application should take the necessary action here
 *                        before switching to RUN Mode
 *                        - Enable necessary peripherals in High Power Mode
 *                        - Disable Wakeup sources(ex: Icu channel, Gpt channel)
 *                        - Apply workaround for MCU Errata
 *                        - etc
 *
 * Sync/Async           : Synchronous
 *
 * Re-entrancy          : Non Re-entrant
 *
 * Parameters           : None
 *
 * @return              : void
 *
 * @pre                 : None
 *
 * @remarks             : Global Variable(s)     :
 *                        Lp_GaaAdcStatus, Lp_GulPitStatus, Lp_GaaStm0Status,
 *                        Lp_GaaStm2Status
 *
 *                        Function(s) invoked    :
 *                        Icu_DisableEdgeDetection(), Icu_DisableNotification(),
 *                        SchM_Enter_EcuM_WAKEUP_STATUS_PROTECTION(),
 *                        SchM_Exit_EcuM_WAKEUP_STATUS_PROTECTION()
 ******************************************************************************/
FUNC(void, ECUM_CALLOUT_CODE) EcuM_L2HTransition_Callout_App(void)
{
  SchM_Enter_EcuM_WAKEUP_STATUS_PROTECTION();

  /* Disable all Wakeup Signals */
  (void)Icu_DisableEdgeDetection(IcuConf_IcuChannel_IcuChannel_FD_CAN_1_RX);
  (void)Icu_DisableNotification(IcuConf_IcuChannel_IcuChannel_FD_CAN_1_RX);
  
  SchM_Exit_EcuM_WAKEUP_STATUS_PROTECTION();
}

/*******************************************************************************
 * Function Name        : EcuM_Boot_Callout
 *
 * Service ID           : NA
 *
 * Description          : User Callout for Before SWP Start
 *                        If MCU wakes up in Low Power Mode and operates as a
 *                        reset sequence. This callout can be used to identify
 *                        the wakeup and implement the required behavior.
 *
 * Sync/Async           : Synchronous
 *
 * Re-entrancy          : Non Re-entrant
 *
 * Parameters           : None
 *
 * @return              : void
 *
 * @pre                 : Interrupt cannot be used because it is before StartOS
 *                        Can not use SWP and MCAL API
 *
 * @remarks             : Global Variable(s)     :
 *                        None
 *
 *                        Function(s) invoked    :
 *                        None
 ******************************************************************************/
FUNC(void, ECUM_CALLOUT_CODE) EcuM_Boot_Callout(void)
{
  /* Example: Check Wakeup Factor and action
   * If <Wakeup Factor == External Wakeup>
   * {
   *   <Necessary Functionality Initialize>
   *   <User Action>
   *   <Enter LP Again or Proceed to SWP Init>
   * }
   */
}
/*******************************************************************************
 * Function Name        : EcuM_PostInitUser
 *
 * Service ID           : NA
 *
 * Description          : User Callout called after DriverInitOne
 *
 * Sync/Async           : Synchronous
 *
 * Re-entrancy          : Non Re-entrant
 *
 * Parameters           : None
 *
 * @return              : void
 *
 * @pre                 : None
 *
 * @remarks             : Global Variable(s)     :
 *                        None
 *
 *                        Function(s) invoked    :
 *                        Icu_DisableEdgeDetection()
 ******************************************************************************/
FUNC(void, ECUM_CALLOUT_CODE) EcuM_PostInitUser(void)
{

}

/***************************************************************************//**
 * Function Name        : CheckWakeup_FD_CAN_1_RX
 *
 * Service ID           : NA
 *
 * Description          : Notification for IcuChannel_FD_CAN_1_RX
 *
 * Sync/Async           : Synchronous
 *
 * Re-entrancy          : Non Re-entrant
 *
 * Parameters           : None
 *
 * @return              : void
 *
 * @pre                 : The function name shall be set in the Signal
 *                        Notification field of the corresponding ICU Channel
 *
 * @remarks             : Global Variable(s)     :
 *                        None
 *
 *                        Function(s) invoked    :
 *                        Icu_DisableEdgeDetection(), Icu_DisableNotification(),
 *                        SchM_Enter_EcuM_WAKEUP_STATUS_PROTECTION(),
 *                        SchM_Exit_EcuM_WAKEUP_STATUS_PROTECTION(),
 *                        EcuM_SetWakeupEvent()
 ******************************************************************************/
FUNC(void, ECUM_CALLOUT_CODE) CheckWakeup_FD_CAN_1_RX(void)
{
  SchM_Enter_EcuM_WAKEUP_STATUS_PROTECTION();

  (void)Icu_DisableEdgeDetection(IcuConf_IcuChannel_IcuChannel_FD_CAN_1_RX);
  (void)Icu_DisableNotification(IcuConf_IcuChannel_IcuChannel_FD_CAN_1_RX);

  (void)EcuM_SetWakeupEvent(ECUM_WKSOURCE_FD_CAN_1_RX);

  /* Wakeup Sequence */
  SchM_Exit_EcuM_WAKEUP_STATUS_PROTECTION();
}

/*******************************************************************************
 * Function Name        : ProtectionHook
 *
 * Service ID           : NA
 *
 * Description          : NA
 *
 * Sync/Async           : Synchronous
 *
 * Re-entrancy          : Non Re-entrant
 *
 * Parameters           : None
 *
 * @return              : void
 *
 * @pre                 : None
 *
 * @remarks             : Global Variable(s)     :
 *                        None
 *
 *                        Function(s) invoked    :
 *                        None
 ******************************************************************************/
//FUNC(ProtectionReturnType, OS_CODE) ProtectionHook(StatusType Fatalerror)
//{
//
//}

#if (ECUM_MULTI_CORE_SUPPORT == STD_ON)
/*******************************************************************************
 * ISR Name             : EcuMIsr_Wakeup_CM7_1
 *
 * Service ID           : NA
 *
 * Description          : ISR to wakeup M7_1 Core
 *                        (It is generated in M7_1 Core)
 *
 * Sync/Async           : Synchronous
 *
 * Re-entrancy          : Non Re-entrant
 *
 * Parameters           : None
 *
 * @return              : None
 *
 * @pre                 : None
 *
 * @remarks             : None
 *
 ******************************************************************************/
ISR(EcuMIsr_Wakeup_CM7_1)
{
  ECUM_IPC_STRUCUT3_INTR_MASK_REG = 0u;
  ECUM_IPC_STRUCUT3_INTR_SET_REG = 0u;
}
/*******************************************************************************
 * ISR Name             : EcuMIsr_Wakeup_CM7_2
 *
 * Service ID           : NA
 *
 * Description          : ISR to wakeup M7_2 Core
 *                        (It is generated in M7_2 Core)
 *
 * Sync/Async           : Synchronous
 *
 * Re-entrancy          : Non Re-entrant
 *
 * Parameters           : None
 *
 * @return              : None
 *
 * @pre                 : None
 *
 * @remarks             : None
 *
 ******************************************************************************/
ISR(EcuMIsr_Wakeup_CM7_2)
{
  ECUM_IPC_STRUCUT4_INTR_MASK_REG = 0u;
  ECUM_IPC_STRUCUT4_INTR_SET_REG = 0u;
}
/*******************************************************************************
 * ISR Name             : EcuMIsr_Wakeup_CM7_3
 *
 * Service ID           : NA
 *
 * Description          : ISR to wakeup M7_3 Core
 *                        (It is generated in M7_3 Core)
 *
 * Sync/Async           : Synchronous
 *
 * Re-entrancy          : Non Re-entrant
 *
 * Parameters           : None
 *
 * @return              : None
 *
 * @pre                 : None
 *
 * @remarks             : None
 *
 ******************************************************************************/
ISR(EcuMIsr_Wakeup_CM7_3)
{
  ECUM_IPC_STRUCUT5_INTR_MASK_REG = 0u;
  ECUM_IPC_STRUCUT5_INTR_SET_REG = 0u;
}
#endif

#define ECUM_STOP_SEC_CALLOUT_CODE
#include "MemMap.h"
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
