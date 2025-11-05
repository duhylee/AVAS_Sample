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
** Revision    Date          By           Description                         **
********************************************************************************
** 1.1.9.0     10-Jul-2025   KJShim       NA(U2A R22-11)                      **
**                           MGPark       CP44STD-7100                        **
** 1.1.8.0     15-Apr-2025   JSKang       CP44STD-3448                        **
**                           MGPark       CP44-14105                          **
** 1.1.7.0     10-Mar-2025   JSKang       CP44STD-1662                        **
**                           HJOh         CP44STD-3162                        **
** 1.1.6.0	   18-Feb-2025   KJShim       CP44-16439                          **
*******************************************************************************/

/*******************************************************************************
**                              Include Section                               **
*******************************************************************************/
/* polyspace-begin MISRA-C3:17.11 [Justified:Low] "Not a defect" */
/* polyspace-begin MISRA-C3:20.9 [Justified:Low] "Not a defect" */
#include "Fota_User_Callouts.h"
#include "Fota_Callout_Fixed.h"

#ifndef FOTA_INTEGRATION_SINGLEMEM_PLATFORM

#include "Fota_IntTypes.h"
#include "Fota_Globals.h"

#include "Fota_PflsInterface.h"

#include "EcuM.h"

#if (HWRESOURCE_FAMILY(HWRESOURCE_S32K31X))
#include "Power_Ip_MC_RGM.h"
#endif
#if (HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX)) || (HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX)) || \
    (HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX)) || (HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX))
#include "arm_ghs.h"
#endif
#if ( HWRESOURCE_FAMILY(HWRESOURCE_TC33X) || HWRESOURCE_FAMILY(HWRESOURCE_TC35X) || HWRESOURCE_FAMILY(HWRESOURCE_TC36X) || \
      HWRESOURCE_FAMILY(HWRESOURCE_TC37X) || HWRESOURCE_FAMILY(HWRESOURCE_TC38X) || HWRESOURCE_FAMILY(HWRESOURCE_TC39X) )
#include "Mem_76_Pfls_Cfg.h"
#include "Mem_76_Pfls_Regs.h"
#include "McalLib.h"
#endif

#if HWRESOURCE_FAMILY(HWRESOURCE_RH850U2AX)
#include "Mem_76_Pfls_Cfg.h"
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
/* polyspace-begin MISRA-C3:4.9,11.4,D4.9 [Justified:Low] "Not a defect" */
#if ( HWRESOURCE_FAMILY(HWRESOURCE_TC33X) || HWRESOURCE_FAMILY(HWRESOURCE_TC35X) || HWRESOURCE_FAMILY(HWRESOURCE_TC36X) || \
      HWRESOURCE_FAMILY(HWRESOURCE_TC37X) || HWRESOURCE_FAMILY(HWRESOURCE_TC38X) || HWRESOURCE_FAMILY(HWRESOURCE_TC39X) )
#define Fota_WritePeripEndInitProtReg(RegAdd, Data) Mcal_WritePeripEndInitProtReg(RegAdd, Data)
/* polyspace-end MISRA-C3:4.9,11.4,D4.9 [Justified:Low] "Not a defect" */

uint32 Fota_Restore_FlashCon2[6];
#endif

#if (HWRESOURCE_FAMILY(HWRESOURCE_SPC58XH) ||\
     HWRESOURCE_FAMILY(HWRESOURCE_RH850U2AX))
boolean Fota_DestructiveResetEnable = FOTA_FALSE;
#endif

#if ((HWRESOURCE_MCU(HWRESOURCE_RH850F1K)) |\
     (HWRESOURCE_MCU(HWRESOURCE_RH850F1L)))
void WritetProtectRegister( uint32 *regadrr, uint32 value, uint32 *protadrr);
#endif

/*******************************************************************************
**                          Function Definitions                              **
*******************************************************************************/
#if FOTA_BOOT_MANAGER_USED

/*******************************************************************************
** Function Name        : Fota_FlashInit                                      **
**                                                                            **
** Description          : Function Initializing Flash.                        **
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
********************************************************************************/
static FUNC(void, FOTA_CODE) Fota_FlashInit(void)
{
#if (HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX)) || (HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX)) || \
    (HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX)) || (HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX))
  /*Enable writting main flash*/
  FOTA_REG(FOTA_MAIN_FLASH_SAFETY) = 1U;
  /*Disables CM0 cache*/
  FOTA_REG(FOTA_FLASHC_CM0_CA_CTL0) &= ~FOTA_FLASHC_CM0_CA_CTL0_CA_EN_MASK; /* CA_EN = 0U */
  /*Invalidates the flash cache and buffer*/
  FOTA_REG(FOTA_FLASHC_FLASH_CMD) |= FOTA_FLASHC_FLASH_CMD_INV_MASK; /* INV = 1U */
  /* Setting the Silent mode for avoid bus error (Hard Fault) */
  FOTA_REG(FOTA_FLASHC_FLASH_CTL) &= ~FOTA_FLASHC_FLASH_CTL_MAIN_ERR_SILENT_MASK; /* MAIN_ERR_SILENT = 0UL */
#else

#endif
}

/*******************************************************************************
** Function Name        : Fota_PrepareForApplEntry                            **
**                                                                            **
** Description          : The Fota_PrepareForApplEntry API is called just     **
**                        before entering to valid application.               **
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
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
*******************************************************************************/
FUNC(void, FOTA_CODE) Fota_PrepareForApplEntry(void)
{
  /* Initializing Flash. */
  /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "if-condition depends on the MCU." */
  Fota_FlashInit();
  /* polyspace-end MISRA-C3:2.2 [Justified:Low] "if-condition depends on the MCU." */
  
  #if (HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX)) || (HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX)) || \
    (HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX))
  /* Disable ECC ERROR Interrupt for Jump RTSW*/
  FOTA_REG(FOTA_FAULT_STRUCT3_MASK1) = 0x00000000UL;

  /* Set PRIMASK to 0 (Initial Value) for jump RTSW
   * Enable Interrupts(instruction is equivalent to writing a 0 into PRIMASK)
   * It should be located before Icu_SetMode(), because ICU ISR should be
   * executed before peripheral flag cleared by Icu_SetMode()
   */
  __CPS(__CPS_ENABLE, __CPS_I, __CPS_DEFAULT);
  __ISB();
  #else
  #endif
}

#endif /* FOTA_BOOT_MANAGER_USED */

#if (HWRESOURCE_FAMILY(HWRESOURCE_S32K31X))
/* polyspace-begin MISRA-C3:8.4,8.9,11.4 [Justified:Low] "No Impact of this rule violation" */
static Power_Ip_MC_RGM_Type * Fota_Power_Ip_pxMC_RGM = (Power_Ip_MC_RGM_Type *)IP_MC_RGM_BASE;
/* polyspace-end MISRA-C3:8.4,8.9,11.4 [Justified:Low] "No Impact of this rule violation" */
static FUNC(Std_ReturnType, FOTA_CODE) Mcu_s32k3xx_GetResetReason(void)
{
	/* Temporary variables for DES and FES registers value. */
	uint32 RegValue = 0U;
	Std_ReturnType retVal;
	/* Check "Destructive Reset Reason" from DES Status Register. */
	RegValue = Fota_Power_Ip_pxMC_RGM->DES & MC_RGM_DES_RWBITS_MASK32;

	if ((uint32)0U != RegValue)
	{
		/* Cold start */
		retVal = E_NOT_OK;
	}
	else
	{
		/* Warm start */
		retVal = E_OK;
	}

	return retVal;
}
#endif /* HWRESOURCE_FAMILY(HWRESOURCE_S32K31X) */

#if (HWRESOURCE_FAMILY(HWRESOURCE_S32K14X))
static FUNC(Std_ReturnType, FOTA_CODE) Mcu_s32k14x_GetResetReason(void)
{
  Std_ReturnType retVal;
  if ((REG_READ32(RCM_SRS_ADDR32) & RCM_SRS_SW_MASK32) == RCM_SRS_SW_MASK32)
  {
    /* warm start(software reset) is executed */
    retVal = E_OK;
  }
  else
  {
    retVal = E_NOT_OK;
  }
  return retVal;
}
#endif /* HWRESOURCE_FAMILY(HWRESOURCE_S32K14X) */

#if (HWRESOURCE_FAMILY(HWRESOURCE_TC21X) ||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC22X) ||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC23X) ||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC26X) ||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC27X) ||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC29X) ||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC33X) ||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC36X) ||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC37X) ||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC38X) ||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC39X))
static FUNC(Std_ReturnType, FOTA_CODE) Mcu_tcxxx_GetResetReason(void)
{
  Std_ReturnType retVal;
  Ifx_SCU_RSTSTAT resetState = SCU_RSTSTAT;
  /* Check for reset warm start */
  if (0x1 == (resetState.B.SW))
  {
    retVal = E_OK;
  }
  else
  {
    retVal = E_NOT_OK;
  }
  return retVal;
}
#endif /* #if (HWRESOURCE_FAMILY(HWRESOURCE_TC21X) */

#if ((HWRESOURCE_FAMILY(HWRESOURCE_MPC5606X)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_MPC5606X)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_MPC5607X)))
static FUNC(Std_ReturnType, FOTA_CODE) Mcu_mpc560xb_GetResetReason(void)
{
  Std_ReturnType retVal;
  /* polyspace-begin DEFECT:DEAD_CODE, MISRA-C3:14.3,2.1 [Justified:Low] "if-condition depends on the MCU." */
  if ((RGM_FES_F_SOFT & (uint32)RGM_FES_SOFT) == TRUE)
  {
    /* warm start(software reset) is executed */
    retVal = E_OK;
  }
  else
  {
    retVal = E_NOT_OK;
  }
  /* polyspace-end DEFECT:DEAD_CODE, MISRA-C3:14.3,2.1 [Justified:Low] "if-condition depends on the MCU." */
  return retVal;
}
#endif /* #if (HWRESOURCE_FAMILY(HWRESOURCE_MPC560XB)) */

#if ((HWRESOURCE_FAMILY(HWRESOURCE_SPC58XC)) ||\
      (HWRESOURCE_FAMILY(HWRESOURCE_SPC58XB)) ||\
      (HWRESOURCE_FAMILY(HWRESOURCE_SPC58XG)) ||\
      (HWRESOURCE_FAMILY(HWRESOURCE_SPC58XH)))
static FUNC(Std_ReturnType, FOTA_CODE) Mcu_spc58x_GetResetReason(void)
{
  uint32 porValue;
  Std_ReturnType retVal;

  porValue = SYST_MC_POWER_ON_START();
  if(FALSE != porValue)
  {
    /* Clear the power on reset. It is required for detection of warm start
     * and to clear the BTL and APP shared memory.
     * APPLICATION may also need Power on reset bit to trigger further
     * actions. For now it is a work around but bootloader
     * should not modify this bit for proper functioning of application
     * software.
     */

   /* Cold start - The start-up of the ECU from a powered-down or off state */
    retVal = E_NOT_OK;
  }
  else
  {
    /* Warm start means that the MCU does have a continuous power supply
     * and the RESET is not from the change of Vcc,
     * he reset was generated by watchdog, software, etc etc ..
     */
    retVal = E_OK;
  }
  return retVal;
}
#endif /* #if (HWRESOURCE_FAMILY(HWRESOURCE_SPC58XC)) */

#if ((HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX)))
static FUNC(Std_ReturnType, FOTA_CODE) Mcu_cytxxx_GetResetReason(void)
{
  Std_ReturnType Ldt_retvalue;

  /* Reset Status Register - Power-On Reset Status
   * 1 A Power-On Reset has occurred.
   * 0 No Power-On Reset has occurred.
   */

  if ((CY_SYSRESET_SOFT != (*CYTXXX_SRSS & CY_SYSRESET_MASK)))
  {
    /* Clear the power on reset. It is required for detection of warm start
     * and to clear the BTL and APP shared memory.
     * APPLICATION may also need Power on reset bit to trigger further
     * actions. For now it is a work around but bootloader
     * should not modify this bit for proper functioning of application
     * software.
     * It is valid only when only SW Reset bit is set */

    /* Cold start - The start-up of the ECU from a powered-down or off state */
    Ldt_retvalue = E_NOT_OK;
  }
  else
  {
    /* Warm start means that the MCU does have a continuous power supply
     * and the RESET is not from the change of Vcc,
     * he reset was generated by watchdog, software, etc etc ..
     */
    Ldt_retvalue = E_OK;
  }
  return Ldt_retvalue;
}

#endif /* #if ((HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX)) */

#if (HWRESOURCE_MCU(HWRESOURCE_RH850F1KM))
static FUNC(Std_ReturnType, FOTA_CODE) Mcu_Rh850F1km_GetResetReason(void)
{
  Std_ReturnType Ldt_retvalue;

  /* Reset Status Register - Power-On Reset Status
   * 1 Soft Reset has occurred.
   * 0 No Soft Reset has occurred.
   */
  if (1 != SYST_MC_SOFT_RESET_ON_START())
  {
    /* Clear the power on reset. It is required for detection of warm start
     * and to clear the BTL and APP shared memory.
     * APPLICATION may also need Power on reset bit to trigger further
     * actions. For now it is a work around but bootloader
     * should not modify this bit for proper functioning of application
     * software.
     */

   /* Cold start - The start-up of the ECU from a powered-down or off state */
    Ldt_retvalue = E_NOT_OK;
  }
  else
  {
    /* Warm start means that the MCU does have a continuous power supply
     * and the RESET is not from the change of Vcc,
     * he reset was generated by watchdog, software, etc etc ..
     */
    Ldt_retvalue = E_OK;
  }

  return Ldt_retvalue;
}
#endif /* #if (HWRESOURCE_MCU(HWRESOURCE_RH850F1KM)) */

#if ((HWRESOURCE_MCU(HWRESOURCE_RH850F1K)) |\
     (HWRESOURCE_MCU(HWRESOURCE_RH850F1L)))
static FUNC(Std_ReturnType, FOTA_CODE) Mcu_Rh850F1x_GetResetReason(void)
{
  Std_ReturnType Ldt_retvalue;

  /* Reset Status Register - Power-On Reset Status
   * 1 A Power-On Reset has occurred.
   * 0 No Power-On Reset has occurred.
   */
  if(TRUE == SYST_MC_POWER_ON_START_F1X())
  {
    /* Cold start - The start-up of the ECU from a powered-down or off state */
    Ldt_retvalue = E_NOT_OK;
  }
  else
  {
    /* Warm start means that the MCU does have a continuous power supply
     * and the RESET is not from the change of Vcc,
     * he reset was generated by watchdog, software, etc etc ..
     */
    Ldt_retvalue = E_OK;
  }
  return Ldt_retvalue;
}
#endif /* #if ((HWRESOURCE_MCU(HWRESOURCE_RH850F1K)) */

#if HWRESOURCE_FAMILY(HWRESOURCE_RH850U2AX)
/* polyspace-begin MISRA-C3:8.4 [Justified:Low] "Not a defect" */
static FUNC(Std_ReturnType, FOTA_CODE) Mcu_u2ax_GetResetReason(void)
{
  Std_ReturnType Ldt_retvalue;
  if ((MCU_RESF & U2A_PRESF) == U2A_PRESF)
  {
    Ldt_retvalue = E_NOT_OK;
  }
  else
  {
    Ldt_retvalue = E_OK;
  }
  return Ldt_retvalue;
}
/* polyspace-end MISRA-C3:8.4 [Justified:Low] "Not a defect" */
#endif /* #if HWRESOURCE_FAMILY(HWRESOURCE_RH850U2AX) */

FUNC(Std_ReturnType, FOTA_CODE) Fota_IsWarmReset(void)
{
	Std_ReturnType retVal = E_NOT_OK;
  #if (HWRESOURCE_FAMILY(HWRESOURCE_S32K31X))
	retVal = Mcu_s32k3xx_GetResetReason();
  #elif (HWRESOURCE_FAMILY(HWRESOURCE_TC21X) ||\
         HWRESOURCE_FAMILY(HWRESOURCE_TC22X) ||\
         HWRESOURCE_FAMILY(HWRESOURCE_TC23X) ||\
         HWRESOURCE_FAMILY(HWRESOURCE_TC26X) ||\
         HWRESOURCE_FAMILY(HWRESOURCE_TC27X) ||\
         HWRESOURCE_FAMILY(HWRESOURCE_TC29X) ||\
         HWRESOURCE_FAMILY(HWRESOURCE_TC33X) ||\
         HWRESOURCE_FAMILY(HWRESOURCE_TC36X) ||\
         HWRESOURCE_FAMILY(HWRESOURCE_TC37X) ||\
         HWRESOURCE_FAMILY(HWRESOURCE_TC38X) ||\
         HWRESOURCE_FAMILY(HWRESOURCE_TC39X))
  retVal = Mcu_tcxxx_GetResetReason();
  #elif (HWRESOURCE_FAMILY(HWRESOURCE_S32K14X))
  retVal = Mcu_s32k14x_GetResetReason();
  #elif (HWRESOURCE_FAMILY(HWRESOURCE_S32K31X))
  retVal = Mcu_s32k3xx_GetResetReason();
  #elif ((HWRESOURCE_FAMILY(HWRESOURCE_MPC5606X)) ||\
         (HWRESOURCE_FAMILY(HWRESOURCE_MPC5606X)) ||\
         (HWRESOURCE_FAMILY(HWRESOURCE_MPC5607X)))
  retVal = Mcu_mpc560xb_GetResetReason();
  #elif ((HWRESOURCE_FAMILY(HWRESOURCE_SPC58XC)) ||\
         (HWRESOURCE_FAMILY(HWRESOURCE_SPC58XB)) ||\
         (HWRESOURCE_FAMILY(HWRESOURCE_SPC58XG)) ||\
         (HWRESOURCE_FAMILY(HWRESOURCE_SPC58XH)))
  retVal = Mcu_spc58x_GetResetReason();
  #elif ((HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX)) ||\
         (HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX)) ||\
         (HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX)) ||\
         (HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX)))
  retVal = Mcu_cytxxx_GetResetReason();
  #elif (HWRESOURCE_MCU(HWRESOURCE_RH850F1KM))
  retVal = Mcu_Rh850F1km_GetResetReason();
  #elif ((HWRESOURCE_MCU(HWRESOURCE_RH850F1K)) |\
         (HWRESOURCE_MCU(HWRESOURCE_RH850F1L)))
  retVal = Mcu_Rh850F1x_GetResetReason();
  #elif (HWRESOURCE_FAMILY(HWRESOURCE_RH850U2AX))
  retVal = Mcu_u2ax_GetResetReason();
  #else
  #endif

  return retVal;
}

FUNC(void, FOTA_CODE) Fota_DestructiveResetSet(void)
{
  #if (HWRESOURCE_FAMILY(HWRESOURCE_SPC58XH) ||\
       HWRESOURCE_FAMILY(HWRESOURCE_RH850U2AX))
  Fota_DestructiveResetEnable = TRUE;
  #else
  (void)0; /* Do Nothing */
  #endif
}

#if ( HWRESOURCE_FAMILY(HWRESOURCE_TC33X) || HWRESOURCE_FAMILY(HWRESOURCE_TC35X) || HWRESOURCE_FAMILY(HWRESOURCE_TC36X) || \
      HWRESOURCE_FAMILY(HWRESOURCE_TC37X) || HWRESOURCE_FAMILY(HWRESOURCE_TC38X) || HWRESOURCE_FAMILY(HWRESOURCE_TC39X) )

  #if ((MEM_76_PFLS_DISABLE_ECC_TRAP == STD_OFF) && \
      ((MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC39X) || \
      (MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC38X) || \
      (MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC37X) || \
      (MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC35X) || \
      (MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC36X) || \
      (MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC33X)))
  /* polyspace-begin MISRA-C3:8.4 [Justified:Low] "Not a defect" */
  FUNC(void, FOTA_CODE) Fota_BeforeFlashReadFunc_Mcu_tc3xx(void)
  {
    uint32 eccControlValue;

    #if(MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC39X)
    eccControlValue = (MEM_76_PFLS_CPU0_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_DIS);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU0_FLASHCON1.U, (uint32)eccControlValue);
    eccControlValue = (MEM_76_PFLS_CPU1_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_DIS);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU1_FLASHCON1.U, eccControlValue);
    eccControlValue = (MEM_76_PFLS_CPU2_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_DIS);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU2_FLASHCON1.U, eccControlValue);
    eccControlValue = (MEM_76_PFLS_CPU3_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_DIS);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU3_FLASHCON1.U, eccControlValue);
    eccControlValue = (MEM_76_PFLS_CPU4_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_DIS);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU4_FLASHCON1.U, eccControlValue);
    eccControlValue = (MEM_76_PFLS_CPU5_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_DIS);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU5_FLASHCON1.U, eccControlValue);
    
    #elif(MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC38X)
    eccControlValue = (MEM_76_PFLS_CPU0_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_DIS);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU0_FLASHCON1.U, eccControlValue);
    eccControlValue = (MEM_76_PFLS_CPU1_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_DIS);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU1_FLASHCON1.U, eccControlValue);
    eccControlValue = (MEM_76_PFLS_CPU2_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_DIS);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU2_FLASHCON1.U, eccControlValue);
    eccControlValue = (MEM_76_PFLS_CPU3_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_DIS);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU3_FLASHCON1.U, eccControlValue);
    
    #elif((MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC37X) || \
          (MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC35X))
    eccControlValue = (MEM_76_PFLS_CPU0_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_DIS);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU0_FLASHCON1.U, eccControlValue);
    eccControlValue = (MEM_76_PFLS_CPU1_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_DIS);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU1_FLASHCON1.U, eccControlValue);
    eccControlValue = (MEM_76_PFLS_CPU2_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_DIS);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU2_FLASHCON1.U, eccControlValue);
    #elif(MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC36X)
    eccControlValue = (MEM_76_PFLS_CPU0_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_DIS);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU0_FLASHCON1.U, eccControlValue);
    eccControlValue = (MEM_76_PFLS_CPU1_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_DIS);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU1_FLASHCON1.U, eccControlValue);
    #elif(MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC33X)
    eccControlValue = (MEM_76_PFLS_CPU0_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_DIS);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU0_FLASHCON1.U, eccControlValue);
    #endif
  }

  FUNC(void, FOTA_CODE) Fota_AfterFlashReadFunc_Mcu_tc3xx(void)
  {
    uint32 eccControlValue;

    #if(MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC39X)
    eccControlValue = (MEM_76_PFLS_CPU0_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_EN);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU0_FLASHCON1.U, eccControlValue);
    eccControlValue = (MEM_76_PFLS_CPU1_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_EN);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU1_FLASHCON1.U, eccControlValue);
    eccControlValue = (MEM_76_PFLS_CPU2_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_EN);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU2_FLASHCON1.U, eccControlValue);
    eccControlValue = (MEM_76_PFLS_CPU3_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_EN);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU3_FLASHCON1.U, eccControlValue);
    eccControlValue = (MEM_76_PFLS_CPU4_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_EN);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU4_FLASHCON1.U, eccControlValue);
    eccControlValue = (MEM_76_PFLS_CPU5_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_EN);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU5_FLASHCON1.U, eccControlValue);
    
    #elif(MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC38X)
    eccControlValue = (MEM_76_PFLS_CPU0_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_EN);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU0_FLASHCON1.U, eccControlValue);
    eccControlValue = (MEM_76_PFLS_CPU1_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_EN);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU1_FLASHCON1.U, eccControlValue);
    eccControlValue = (MEM_76_PFLS_CPU2_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_EN);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU2_FLASHCON1.U, eccControlValue);
    eccControlValue = (MEM_76_PFLS_CPU3_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_EN);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU3_FLASHCON1.U, eccControlValue);
    
    #elif((MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC37X) || \
          (MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC35X))
    eccControlValue = (MEM_76_PFLS_CPU0_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_EN);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU0_FLASHCON1.U, eccControlValue);
    eccControlValue = (MEM_76_PFLS_CPU1_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_EN);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU1_FLASHCON1.U, eccControlValue);
    eccControlValue = (MEM_76_PFLS_CPU2_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_EN);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU2_FLASHCON1.U, eccControlValue);
    
    #elif(MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC36X)
    eccControlValue = (MEM_76_PFLS_CPU0_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_EN);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU0_FLASHCON1.U, eccControlValue);
    eccControlValue = (MEM_76_PFLS_CPU1_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_EN);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU1_FLASHCON1.U, eccControlValue);
    
    #elif(MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC33X)
    eccControlValue = (MEM_76_PFLS_CPU0_FLASHCON1.U & MEM_76_PFLS_MASKUECC_CLR);
    eccControlValue = (eccControlValue | MEM_76_PFLS_MASKUECC_EN);
    Fota_WritePeripEndInitProtReg(&MEM_76_PFLS_CPU0_FLASHCON1.U, eccControlValue);
    
    #endif /* #if(MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC3XX) */
  }
  /* polyspace-end MISRA-C3:8.4 [Justified:Low] "Not a defect" */
  #endif
#endif

#if ((HWRESOURCE_FAMILY(HWRESOURCE_RH850U2AX)) && \
     (MEM_76_PFLS_DISABLE_ECC_TRAP == STD_OFF))
FUNC(void, FOTA_CODE) Fota_BeforeFlashReadFunc_Mcu_u2axx(void)
{
  SchM_Enter_Fota_CRITICAL_SECTION();
  #if (MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_U2A6) || \
      (MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_U2A8) || \
      (MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_U2A16) || \
      (MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_U2A_EVA_8_MODE) || \
      (MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_U2A_EVA_16_MODE)
  MCU_ECCKCPROT = U2A_ECC_DISABLE_REG_PROTECT_VALUE;
  U2A_ECCCNT_CFP_PE0CL0 = U2A_ECC_DISABLE_CFP_PEnCLn_VALUE;
  U2A_ECCCNT_CFP_PE1CL0 = U2A_ECC_DISABLE_CFP_PEnCLn_VALUE;
  U2A_ECCCNT_CFCCL0 = U2A_ECC_DISABLE_CFCCLn_VALUE;
  U2A_ECCCNT_CFS = U2A_ECC_DISABLE_CFS_VALUE;
  
  #if (MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_U2A16) || \
      (MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_U2A_EVA_16_MODE)
  U2A_ECCCNT_CFP_PE2CL1 = U2A_ECC_DISABLE_CFP_PEnCLn_VALUE;
  U2A_ECCCNT_CFP_PE3CL1 = U2A_ECC_DISABLE_CFP_PEnCLn_VALUE;
  U2A_ECCCNT_CFCCL1 = U2A_ECC_DISABLE_CFCCLn_VALUE;
  #endif /* if MEM_76_PFLS_SUPPORT_MCU is U2A16 */
  MCU_ECCKCPROT = U2A_ECC_ENABLE_REG_PROTECT_VALUE;
  #endif 
  SchM_Exit_Fota_CRITICAL_SECTION();
}

FUNC(void, FOTA_CODE) Fota_AfterFlashReadFunc_Mcu_u2axx(void)
{
  SchM_Enter_Fota_CRITICAL_SECTION();
  #if (MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_U2A6) || \
      (MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_U2A8) || \
      (MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_U2A16) || \
      (MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_U2A_EVA_8_MODE) || \
      (MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_U2A_EVA_16_MODE)
  MCU_ECCKCPROT = U2A_ECC_DISABLE_REG_PROTECT_VALUE;
  U2A_ECCCNT_CFP_PE0CL0 = U2A_ECC_ENABLE_CFP_PEnCLn_VALUE;
  U2A_ECCCNT_CFP_PE1CL0 = U2A_ECC_ENABLE_CFP_PEnCLn_VALUE;
  U2A_ECCCNT_CFCCL0 = U2A_ECC_ENABLE_CFCCLn_VALUE;
  U2A_ECCCNT_CFS = U2A_ECC_ENABLE_CFS_VALUE;
  
  #if (MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_U2A16) || \
      (MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_U2A_EVA_16_MODE)
  U2A_ECCCNT_CFP_PE2CL1 = U2A_ECC_ENABLE_CFP_PEnCLn_VALUE;
  U2A_ECCCNT_CFP_PE3CL1 = U2A_ECC_ENABLE_CFP_PEnCLn_VALUE;
  U2A_ECCCNT_CFCCL1 = U2A_ECC_ENABLE_CFCCLn_VALUE;
  #endif /* if MEM_76_PFLS_SUPPORT_MCU is U2A16 */
  
  MCU_ECCKCPROT = U2A_ECC_ENABLE_REG_PROTECT_VALUE;
  #endif 
  SchM_Exit_Fota_CRITICAL_SECTION();
}
#endif
FUNC(void, FOTA_CODE) Fota_DisableEccErrorRecord(void)
{
  #if ( HWRESOURCE_FAMILY(HWRESOURCE_TC33X) || HWRESOURCE_FAMILY(HWRESOURCE_TC35X) || HWRESOURCE_FAMILY(HWRESOURCE_TC36X) || \
      HWRESOURCE_FAMILY(HWRESOURCE_TC37X) || HWRESOURCE_FAMILY(HWRESOURCE_TC38X) || HWRESOURCE_FAMILY(HWRESOURCE_TC39X) )
    uint32 eccControl_CPU[6];

    #if(MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC39X)
    /* Store current value*/
    Fota_Restore_FlashCon2[0] = CPU0_FLASHCON2.U;
    Fota_Restore_FlashCon2[1] = CPU1_FLASHCON2.U;
    Fota_Restore_FlashCon2[2] = CPU2_FLASHCON2.U;
    Fota_Restore_FlashCon2[3] = CPU3_FLASHCON2.U;
    Fota_Restore_FlashCon2[4] = CPU4_FLASHCON2.U;
    Fota_Restore_FlashCon2[5] = CPU5_FLASHCON2.U;
    /* polyspace-begin MISRA-C3:10.1,10.4,12.1 CERT-C:INT30-C [Justified:Low] "Not a defect" */
    /* Disable ECC error recording */
    eccControl_CPU[0] = ((CPU0_FLASHCON2.U & ~(1 << 1)) | (1 << 0));
    Fota_WritePeripEndInitProtReg(&CPU0_FLASHCON2.U, eccControl_CPU[0]);
    eccControl_CPU[1] = ((CPU1_FLASHCON2.U & ~(1 << 1)) | (1 << 0));
    Fota_WritePeripEndInitProtReg(&CPU1_FLASHCON2.U, eccControl_CPU[1]);
    eccControl_CPU[2] = ((CPU2_FLASHCON2.U & ~(1 << 1)) | (1 << 0));
    Fota_WritePeripEndInitProtReg(&CPU2_FLASHCON2.U, eccControl_CPU[2]);
    eccControl_CPU[3] = ((CPU3_FLASHCON2.U & ~(1 << 1)) | (1 << 0));
    Fota_WritePeripEndInitProtReg(&CPU3_FLASHCON2.U, eccControl_CPU[3]);
    eccControl_CPU[4] = ((CPU4_FLASHCON2.U & ~(1 << 1)) | (1 << 0));
    Fota_WritePeripEndInitProtReg(&CPU4_FLASHCON2.U, eccControl_CPU[4]);
    eccControl_CPU[5] = ((CPU5_FLASHCON2.U & ~(1 << 1)) | (1 << 0));
    Fota_WritePeripEndInitProtReg(&CPU5_FLASHCON2.U, eccControl_CPU[5]);
    /* polyspace-end MISRA-C3:10.1,10.4,12.1 CERT-C:INT30-C [Justified:Low] "Not a defect" */

    #elif(MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC38X)
    /* Store current value*/
    Fota_Restore_FlashCon2[0] = CPU0_FLASHCON2.U;
    Fota_Restore_FlashCon2[1] = CPU1_FLASHCON2.U;
    Fota_Restore_FlashCon2[2] = CPU2_FLASHCON2.U;
    Fota_Restore_FlashCon2[3] = CPU3_FLASHCON2.U;
    /* Disable ECC error recording */
    eccControl_CPU[0] = ((CPU0_FLASHCON2.U & ~(1 << 1)) | (1 << 0));
    Fota_WritePeripEndInitProtReg(&CPU0_FLASHCON2.U, eccControl_CPU[0]);
    eccControl_CPU[1] = ((CPU1_FLASHCON2.U & ~(1 << 1)) | (1 << 0));
    Fota_WritePeripEndInitProtReg(&CPU1_FLASHCON2.U, eccControl_CPU[1]);
    eccControl_CPU[2] = ((CPU2_FLASHCON2.U & ~(1 << 1)) | (1 << 0));
    Fota_WritePeripEndInitProtReg(&CPU2_FLASHCON2.U, eccControl_CPU[2]);
    eccControl_CPU[3] = ((CPU3_FLASHCON2.U & ~(1 << 1)) | (1 << 0));
    Fota_WritePeripEndInitProtReg(&CPU3_FLASHCON2.U, eccControl_CPU[3]);

    #elif((MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC37X) || \
        (MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC35X))
    eccControl_CPU[0] = ((CPU0_FLASHCON2.U & ~(1 << 1)) | (1 << 0));
    Fota_WritePeripEndInitProtReg(&CPU0_FLASHCON2.U, eccControl_CPU[0]);
    eccControl_CPU[1] = ((CPU1_FLASHCON2.U & ~(1 << 1)) | (1 << 0));
    Fota_WritePeripEndInitProtReg(&CPU1_FLASHCON2.U, eccControl_CPU[1]);
    eccControl_CPU[2] = ((CPU2_FLASHCON2.U & ~(1 << 1)) | (1 << 0));
    Fota_WritePeripEndInitProtReg(&CPU2_FLASHCON2.U, eccControl_CPU[2]);
    /* Store current value*/
    Fota_Restore_FlashCon2[0] = CPU0_FLASHCON2.U;
    Fota_Restore_FlashCon2[1] = CPU1_FLASHCON2.U;
    Fota_Restore_FlashCon2[2] = CPU2_FLASHCON2.U;
    /* Disable ECC error recording */

    #elif(MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC36X)
    /* Store current value*/
    Fota_Restore_FlashCon2[0] = CPU0_FLASHCON2.U;
    Fota_Restore_FlashCon2[1] = CPU1_FLASHCON2.U;
    /* Disable ECC error recording */
    eccControl_CPU[0] = ((CPU0_FLASHCON2.U & ~(1 << 1)) | (1 << 0));
    Fota_WritePeripEndInitProtReg(&CPU0_FLASHCON2.U, eccControl_CPU[0]);
    eccControl_CPU[1] = ((CPU1_FLASHCON2.U & ~(1 << 1)) | (1 << 0));
    Fota_WritePeripEndInitProtReg(&CPU1_FLASHCON2.U, eccControl_CPU[1]);

    #elif(MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC33X)
    /* Store current value*/
    Fota_Restore_FlashCon2[0] = CPU0_FLASHCON2.U;
    /* Disable ECC error recording */
    eccControl_CPU[0] = ((CPU0_FLASHCON2.U & ~(1 << 1)) | (1 << 0));
    Fota_WritePeripEndInitProtReg(&CPU0_FLASHCON2.U, eccControl_CPU[0]);

    #endif /* #if(MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC3XX) */
  #else
  (void)0; /* Do Nothing */
  #endif
}

FUNC(void, FOTA_CODE) Fota_EnableEccErrorRecord(void)
{
  #if ( HWRESOURCE_FAMILY(HWRESOURCE_TC33X) || HWRESOURCE_FAMILY(HWRESOURCE_TC35X) || HWRESOURCE_FAMILY(HWRESOURCE_TC36X) || \
      HWRESOURCE_FAMILY(HWRESOURCE_TC37X) || HWRESOURCE_FAMILY(HWRESOURCE_TC38X) || HWRESOURCE_FAMILY(HWRESOURCE_TC39X) )  
    /* Refer Aurix FLASHCON2 register */
    /* ZBABCLR : 01 (clear) | MBABCLR : 01 (clear) | DBABCLR : 01 (clear) | SBABCLR : 01 (clear) */
    /* ECCSCLR : 01 (clear) */
    uint32 eccControl_Clear = 0x55010A0A;

    #if(MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC39X)
    /* Clear ZBAB,MBAB,DBAB,SBAB,ECCS */
    Fota_WritePeripEndInitProtReg(&CPU0_FLASHCON2.U, eccControl_Clear);
    Fota_WritePeripEndInitProtReg(&CPU1_FLASHCON2.U, eccControl_Clear);
    Fota_WritePeripEndInitProtReg(&CPU2_FLASHCON2.U, eccControl_Clear);
    Fota_WritePeripEndInitProtReg(&CPU3_FLASHCON2.U, eccControl_Clear);
    Fota_WritePeripEndInitProtReg(&CPU4_FLASHCON2.U, eccControl_Clear);
    Fota_WritePeripEndInitProtReg(&CPU5_FLASHCON2.U, eccControl_Clear);
    /* Enable ECC error recording */
    Fota_WritePeripEndInitProtReg(&CPU0_FLASHCON2.U, Fota_Restore_FlashCon2[0]);
    Fota_WritePeripEndInitProtReg(&CPU1_FLASHCON2.U, Fota_Restore_FlashCon2[1]);
    Fota_WritePeripEndInitProtReg(&CPU2_FLASHCON2.U, Fota_Restore_FlashCon2[2]);
    Fota_WritePeripEndInitProtReg(&CPU3_FLASHCON2.U, Fota_Restore_FlashCon2[3]);
    Fota_WritePeripEndInitProtReg(&CPU4_FLASHCON2.U, Fota_Restore_FlashCon2[4]);
    Fota_WritePeripEndInitProtReg(&CPU5_FLASHCON2.U, Fota_Restore_FlashCon2[5]);

    #elif(MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC38X)
    /* Clear ZBAB,MBAB,DBAB,SBAB,ECCS */
    Fota_WritePeripEndInitProtReg(&CPU0_FLASHCON2.U, eccControl_Clear);
    Fota_WritePeripEndInitProtReg(&CPU1_FLASHCON2.U, eccControl_Clear);
    Fota_WritePeripEndInitProtReg(&CPU2_FLASHCON2.U, eccControl_Clear);
    Fota_WritePeripEndInitProtReg(&CPU3_FLASHCON2.U, eccControl_Clear);
    /* Enable ECC error recording */
    Fota_WritePeripEndInitProtReg(&CPU0_FLASHCON2.U, Fota_Restore_FlashCon2[0]);
    Fota_WritePeripEndInitProtReg(&CPU1_FLASHCON2.U, Fota_Restore_FlashCon2[1]);
    Fota_WritePeripEndInitProtReg(&CPU2_FLASHCON2.U, Fota_Restore_FlashCon2[2]);
    Fota_WritePeripEndInitProtReg(&CPU3_FLASHCON2.U, Fota_Restore_FlashCon2[3]);

    #elif((MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC37X) || \
        (MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC35X))
    /* Clear ZBAB,MBAB,DBAB,SBAB,ECCS */
    Fota_WritePeripEndInitProtReg(&CPU0_FLASHCON2.U, eccControl_Clear);
    Fota_WritePeripEndInitProtReg(&CPU1_FLASHCON2.U, eccControl_Clear);
    Fota_WritePeripEndInitProtReg(&CPU2_FLASHCON2.U, eccControl_Clear);
    /* Enable ECC error recording */
    Fota_WritePeripEndInitProtReg(&CPU0_FLASHCON2.U, Fota_Restore_FlashCon2[0]);
    Fota_WritePeripEndInitProtReg(&CPU1_FLASHCON2.U, Fota_Restore_FlashCon2[1]);
    Fota_WritePeripEndInitProtReg(&CPU2_FLASHCON2.U, Fota_Restore_FlashCon2[2]);

    #elif(MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC36X)
    /* Clear ZBAB,MBAB,DBAB,SBAB,ECCS */
    Fota_WritePeripEndInitProtReg(&CPU0_FLASHCON2.U, eccControl_Clear);
    Fota_WritePeripEndInitProtReg(&CPU1_FLASHCON2.U, eccControl_Clear);
    /* Enable ECC error recording */
    Fota_WritePeripEndInitProtReg(&CPU0_FLASHCON2.U, Fota_Restore_FlashCon2[0]);
    Fota_WritePeripEndInitProtReg(&CPU1_FLASHCON2.U, Fota_Restore_FlashCon2[1]);

    #elif(MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC33X)
    /* Clear ZBAB,MBAB,DBAB,SBAB,ECCS */
    Fota_WritePeripEndInitProtReg(&CPU0_FLASHCON2.U, eccControl_Clear);
    /* Enable ECC error recording */
    Fota_WritePeripEndInitProtReg(&CPU0_FLASHCON2.U, Fota_Restore_FlashCon2[0]);
    #endif /* #if(MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC3XX) */
  #else
  (void)0; /* Do Nothing */
  #endif
}

/* polyspace +1 MISRA-C3:8.4,8.9,11.4 [Justified:Low] "No Impact of this rule violation" */
FUNC(void, FOTA_CODE) Fota_BeforeFlashReadFunc_Invalidate(void)
{
#if(defined(SWP_ENABLE_DCACHE) && \
          (SWP_ENABLE_DCACHE == STD_ON))
  #if(HWRESOURCE_FAMILY(HWRESOURCE_TC33X) || HWRESOURCE_FAMILY(HWRESOURCE_TC35X) || HWRESOURCE_FAMILY(HWRESOURCE_TC36X) || \
      HWRESOURCE_FAMILY(HWRESOURCE_TC37X) || HWRESOURCE_FAMILY(HWRESOURCE_TC38X) || HWRESOURCE_FAMILY(HWRESOURCE_TC39X))
    #if(MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC39X)
    Mcal_WriteSafetyEndInitProtReg(SCU_OVCCON.U, SCU_OVCCON.U | (uint32)0x0004003F);
    #elif(MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC38X)
    Mcal_WriteSafetyEndInitProtReg(SCU_OVCCON.U, SCU_OVCCON.U | (uint32)0x0004000F);
    #elif((MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC37X) || \
          (MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC35X))
    Mcal_WriteSafetyEndInitProtReg(SCU_OVCCON.U, SCU_OVCCON.U | (uint32)0x00040007);
    #elif(MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC36X)
    Mcal_WriteSafetyEndInitProtReg(SCU_OVCCON.U, SCU_OVCCON.U | (uint32)0x00040003);
    #elif(MEM_76_PFLS_SUPPORT_MCU == MEM_76_PFLS_MCU_TC33X)
    Mcal_WriteSafetyEndInitProtReg(SCU_OVCCON.U, SCU_OVCCON.U | (uint32)0x00040001);
    #endif
  #elif(HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX) || HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX))
    uint32 cacheSetSize;
    uint32 cacheWaySize;
    uint32 setIdx;
    uint32 wayIdx;
    uint32 invalidate;
 
    /* CACHE Type shall be selected before any other operation */
    FOTA_SCB->FOTA_CSSELR = DCACHE_CSSELR_EN(FOTA_SCB->FOTA_CSSELR);
    cacheSetSize = CACHE_CCSIDR_SET_SIZE(FOTA_SCB->FOTA_CCSIDR);
    cacheWaySize = CACHE_CCSIDR_WAY_SIZE(FOTA_SCB->FOTA_CCSIDR);
    for(setIdx = 0; setIdx < cacheSetSize; setIdx++)
    {
      for(wayIdx = 0; wayIdx < cacheWaySize; wayIdx++)
      {
        invalidate = ((setIdx << DCACHE_DCCXSW_SET_SHIFT) & DCACHE_DCCXSW_SET_MASK);
        invalidate |= ((wayIdx << DCACHE_DCCXSW_WAY_SHIFT) & DCACHE_DCCXSW_WAY_MASK);
        FOTA_SCB->FOTA_DCISW = invalidate;
        __DSB();
        __ISB();
      }
    }
    __DSB();
    __ISB();
  #elif(HWRESOURCE_FAMILY(HWRESOURCE_S32K31X))
    Cache_Ip_Invalidate(MCL_CACHE_CORE, CACHE_IP_DATA);
  #else
    (void)0; /* Do Nothing */
  #endif
#else
  (void)0; /* Do Nothing*/
#endif
}

FUNC(void, FOTA_CODE) Fota_BeforeFlashReadFunc(void)
{
#if (defined(MEM_76_PFLS_DISABLE_ECC_TRAP) && \
            (MEM_76_PFLS_DISABLE_ECC_TRAP == STD_OFF))

  #if (HWRESOURCE_FAMILY(HWRESOURCE_TC33X) ||\
      HWRESOURCE_FAMILY(HWRESOURCE_TC35X) ||\
      HWRESOURCE_FAMILY(HWRESOURCE_TC36X) ||\
      HWRESOURCE_FAMILY(HWRESOURCE_TC37X) ||\
      HWRESOURCE_FAMILY(HWRESOURCE_TC38X) ||\
      HWRESOURCE_FAMILY(HWRESOURCE_TC39X))
  Fota_BeforeFlashReadFunc_Mcu_tc3xx();
  Fota_DisableEccErrorRecord();
  #elif HWRESOURCE_FAMILY(HWRESOURCE_RH850U2AX)
  Fota_BeforeFlashReadFunc_Mcu_u2axx();
  #else
  #endif
#else
  (void)0; /* Do Nothing */
#endif /* if MEM_76_PFLS_DISABLE_ECC_TRAP option is STD_OFF */

#if (defined(SWP_ENABLE_DCACHE) && \
            (SWP_ENABLE_DCACHE == STD_ON))

  Fota_BeforeFlashReadFunc_Invalidate();
#else
  (void)0; /* Do Nothing */
#endif /* if D-cache is enabled */
}

FUNC(void, FOTA_CODE) Fota_AfterFlashReadFunc(void)
{
#if (defined(MEM_76_PFLS_DISABLE_ECC_TRAP) && \
            (MEM_76_PFLS_DISABLE_ECC_TRAP == STD_OFF))

  #if (HWRESOURCE_FAMILY(HWRESOURCE_TC33X) ||\
      HWRESOURCE_FAMILY(HWRESOURCE_TC35X) ||\
      HWRESOURCE_FAMILY(HWRESOURCE_TC36X) ||\
      HWRESOURCE_FAMILY(HWRESOURCE_TC37X) ||\
      HWRESOURCE_FAMILY(HWRESOURCE_TC38X) ||\
      HWRESOURCE_FAMILY(HWRESOURCE_TC39X))
  Fota_AfterFlashReadFunc_Mcu_tc3xx();
  Fota_EnableEccErrorRecord();
  #elif HWRESOURCE_FAMILY(HWRESOURCE_RH850U2AX)
  Fota_AfterFlashReadFunc_Mcu_u2axx();
  #else
  #endif
#else
  (void)0; /* Do Nothing */
#endif /* if MEM_76_PFLS_DISABLE_ECC_TRAP option is STD_OFF */
}

#endif /* #ifndef FOTA_INTEGRATION_SINGLEMEM_PLATFORM */

#if (HWRESOURCE_FAMILY(HWRESOURCE_S32K31X))
FUNC (Fota_EccStatusType, FOTA_CODE) Fota_EccHandler
(
  VAR(uint32, AUTOMATIC) FaultAddress
)
{
  Fota_EccStatusType Ret_Ecc;

  #ifndef FOTA_INTEGRATION_SINGLEMEM_PLATFORM
  Std_ReturnType Ret_Offset;

  uint8 Lu8_AltAddress[FOTA_MCU_FOUR];
  uint8 Lu8_GetAltAddressFlag;
  uint8 Lu8_Index;
  uint8 blockIndex;
  uint32 Lu32_Length_Dummy;
  uint32 Lu32_AltAddress;
  uint32 Lu32_TargetAddress;
  uint32 Lu32_Offset;
  const Fota_SwModule* SwModulePtr;
  const Fota_TargetBlockType* TargetBlockTypePtr;
  const Fota_TargetBlockSwUnitType* TargetBlockSwUnitTypePtr;

  Ret_Ecc = FOTA_ECC_NONE;
  Lu32_Length_Dummy = FOTA_MCU_ONE;

  /* Loop Each SwUnit (Fota_Gast_SwUnitTable) */
  for(Lu8_Index = FOTA_MCU_ZERO; Lu8_Index < FOTA_NUM_OF_SWUNIT; Lu8_Index++)
  {
    Lu8_GetAltAddressFlag = E_NOT_OK;

    SwModulePtr = &Fota_Gast_SwUnitTable[Lu8_Index];
    TargetBlockTypePtr = SwModulePtr->TargetBlockInfoPtr;
    TargetBlockSwUnitTypePtr = TargetBlockTypePtr->TargetBlockSwUnitPtr;

    /* Loop Each TargetBlock of Each SwUnit (Fota_Gast_SwUnitTable) */
    for(blockIndex = FOTA_MCU_ZERO; blockIndex < TargetBlockTypePtr->NumOfBlock; blockIndex++)
    {
      /* BlockType : FIRMWARE, PARTITION_FLAG, SIGNATURE */
      if(TargetBlockSwUnitTypePtr[blockIndex].BlockType != FOTA_METADATA)
      {
        /* Get AltAddress to Calculate AltAddress Offset*/
        if(Lu8_GetAltAddressFlag == E_NOT_OK)
        {
          /* Find AltAddress only once for each SwUnit */
          Lu8_GetAltAddressFlag = E_OK;

          /* Pre-Job of Getting AltAddress Offset */
          /* TargetBlockSwUnitTypePtr[blockIndex].StartAddress to Lu8_AltAddress[0~3] */
          #if(CPU_BYTE_ORDER == LOW_BYTE_FIRST)
          Lu8_AltAddress[FOTA_MCU_ZERO] = (uint8)(TargetBlockSwUnitTypePtr[blockIndex].StartAddress & FOTA_MCU_0xFF);
          Lu8_AltAddress[FOTA_MCU_ONE] = (uint8)((TargetBlockSwUnitTypePtr[blockIndex].StartAddress >> FOTA_MCU_EIGHT) & FOTA_MCU_0xFF);
          Lu8_AltAddress[FOTA_MCU_TWO] = (uint8)((TargetBlockSwUnitTypePtr[blockIndex].StartAddress >> FOTA_MCU_SIXTEEN) & FOTA_MCU_0xFF);
          Lu8_AltAddress[FOTA_MCU_THREE] = (uint8)((TargetBlockSwUnitTypePtr[blockIndex].StartAddress >> FOTA_MCU_TWENTYFOUR) & FOTA_MCU_0xFF);
          #else
          Lu8_AltAddress[FOTA_MCU_THREE] = (uint8)(TargetBlockSwUnitTypePtr[blockIndex].StartAddress & FOTA_MCU_0xFF);
          Lu8_AltAddress[FOTA_MCU_TWO] = (uint8)((TargetBlockSwUnitTypePtr[blockIndex].StartAddress >> FOTA_MCU_EIGHT) & FOTA_MCU_0xFF);
          Lu8_AltAddress[FOTA_MCU_ONE] = (uint8)((TargetBlockSwUnitTypePtr[blockIndex].StartAddress >> FOTA_MCU_SIXTEEN) & FOTA_MCU_0xFF);
          Lu8_AltAddress[FOTA_MCU_ZERO] = (uint8)((TargetBlockSwUnitTypePtr[blockIndex].StartAddress >> FOTA_MCU_TWENTYFOUR) & FOTA_MCU_0xFF);
          #endif

          /* Get AltAddress of current SwUnit */
          /* If AltAddress exists, Lu8_AltAddress will be converted to address of inactive bank */
          Ret_Offset = Mem_76_Pfls_HwSpecificService(SwModulePtr->PflsInstanceId, MEM_76_PFLS_GET_OFFSET_STD_ALT,Lu8_AltAddress, &Lu32_Length_Dummy);

          /* AltAddress Exists in current SwUnit */
          if(Ret_Offset == E_OK)
          {
            /* convert Lu8_AltAddress[0~3] to 32 bytes Address */
            #if(CPU_BYTE_ORDER == LOW_BYTE_FIRST)
            Lu32_AltAddress = (uint32)(Lu8_AltAddress[FOTA_MCU_ZERO] & FOTA_MCU_0xFF) |
                              ((uint32)(Lu8_AltAddress[FOTA_MCU_ONE] & FOTA_MCU_0xFF) << FOTA_MCU_EIGHT) |
                              ((uint32)(Lu8_AltAddress[FOTA_MCU_TWO] & FOTA_MCU_0xFF) << FOTA_MCU_SIXTEEN) |
                              ((uint32)(Lu8_AltAddress[FOTA_MCU_THREE] & FOTA_MCU_0xFF) << FOTA_MCU_TWENTYFOUR);
            #else
            Lu32_AltAddress = (uint32)(Lu8_AltAddress[FOTA_MCU_THREE] & FOTA_MCU_0xFF) |
                              ((uint32)(Lu8_AltAddress[FOTA_MCU_TWO] & FOTA_MCU_0xFF) << FOTA_MCU_EIGHT) |
                              ((uint32)(Lu8_AltAddress[FOTA_MCU_ONE] & FOTA_MCU_0xFF) << FOTA_MCU_SIXTEEN) |
                              ((uint32)(Lu8_AltAddress[FOTA_MCU_ZERO] & FOTA_MCU_0xFF) << FOTA_MCU_TWENTYFOUR);
            #endif

            /* Get AltAddress OffSet : inactive bank address - active bank address */
            Lu32_Offset = Lu32_AltAddress - TargetBlockSwUnitTypePtr[blockIndex].StartAddress;

            /* Set Target Address */
            if((FaultAddress & Lu32_Offset) == Lu32_Offset) /* FaultAddress is in inactive bank */
            {
              Lu32_TargetAddress = FaultAddress - Lu32_Offset;
            }
            else /* FaultAddress is in active bank */
            {
              Lu32_TargetAddress = FaultAddress;
            }
          }
          else /* Ret_Offset != E_OK (No AltAddress Exists)*/
          {
            /* Set Target Address */
            Lu32_TargetAddress = FaultAddress;
          }
        }

        /* Check If TargetAddress is in Fota SwUnits' Address Range */
        if((Lu32_TargetAddress >= TargetBlockSwUnitTypePtr[blockIndex].StartAddress)
              && (Lu32_TargetAddress <= TargetBlockSwUnitTypePtr[blockIndex].EndAddress))
        {
          /* TargetAddress is in Fota SwUnits' address Range */
          /* return FOTA_ECC_FLAG to OsImp */
          Ret_Ecc = FOTA_ECC_FLAG;
          break;
        }
      }
    }
  }
  #else
  Ret_Ecc = FOTA_ECC_NONE;
  #endif
  return Ret_Ecc;
}
#endif /* HWRESOURCE_FAMILY(HWRESOURCE_S32K31X) */

/* polyspace-end MISRA-C3:20.9 [Justified:Low] "Not a defect" */
/* polyspace-end MISRA-C3:17.11 [Justified:Low] "Not a defect" */
/*******************************************************************************
**                             End of File                                    **
*******************************************************************************/
