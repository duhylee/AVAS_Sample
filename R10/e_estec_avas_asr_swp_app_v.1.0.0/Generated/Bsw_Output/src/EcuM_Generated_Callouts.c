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
**  SRC-MODULE: EcuM_Generated_Callouts.c                                     **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR EcuM Module                                           **
**                                                                            **
**  PURPOSE   : Define Callouts                                               **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: no                                           **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Generation Tool Information                           **
********************************************************************************
**  Framework Version: 1.2.6.2                                                **
**  Module Version: 2.0.2.0                                                   **
**                                                                            **
**  Change History: Refer log file (use -l option to generate log file)       **
**                                                                            ** 
*******************************************************************************/

/*******************************************************************************
**                      File Generation Information                           **
*******************************************************************************/
/*
* INPUT FILE:      Configuration\Definition\CanTrcv_ECU_Configuration_PDF.arxml
*                  Configuration\Definition\ECUConfigurationParameters.arxml
*                  Configuration\Definition\Os_ECU_Configuration_PDF_CYT3BB.arxml
*                  Configuration\Ecu\Ecud_BswM.arxml            
*                  Configuration\Ecu\Ecud_CanCM.arxml           
*                  Configuration\Ecu\Ecud_CanIf.arxml           
*                  Configuration\Ecu\Ecud_CanNm.arxml           
*                  Configuration\Ecu\Ecud_CanSM.arxml           
*                  Configuration\Ecu\Ecud_CanTp.arxml           
*                  Configuration\Ecu\Ecud_CanTrcv.arxml         
*                  Configuration\Ecu\Ecud_Com.arxml             
*                  Configuration\Ecu\Ecud_ComM.arxml            
*                  Configuration\Ecu\Ecud_ComXf.arxml           
*                  Configuration\Ecu\Ecud_Crc.arxml             
*                  Configuration\Ecu\Ecud_CryIf.arxml           
*                  Configuration\Ecu\Ecud_Crypto_76_HaeModule.arxml
*                  Configuration\Ecu\Ecud_Csm.arxml             
*                  Configuration\Ecu\Ecud_Dcm.arxml             
*                  Configuration\Ecu\Ecud_Dem.arxml             
*                  Configuration\Ecu\Ecud_Det.arxml             
*                  Configuration\Ecu\Ecud_E2EXf.arxml           
*                  Configuration\Ecu\Ecud_EcuC.arxml            
*                  Configuration\Ecu\Ecud_EcuM.arxml            
*                  Configuration\Ecu\Ecud_FiM.arxml             
*                  Configuration\Ecu\Ecud_Fota.arxml            
*                  Configuration\Ecu\Ecud_IoHwAb.arxml          
*                  Configuration\Ecu\Ecud_IpduM.arxml           
*                  Configuration\Ecu\Ecud_KeyM.arxml            
*                  Configuration\Ecu\Ecud_Mem_76_Pfls.arxml     
*                  Configuration\Ecu\Ecud_Nm.arxml              
*                  Configuration\Ecu\Ecud_Os.arxml              
*                  Configuration\Ecu\Ecud_OsImp.arxml           
*                  Configuration\Ecu\Ecud_PduR.arxml            
*                  Configuration\Ecu\Ecud_Rte.arxml             
*                  Configuration\Ecu\Ecud_WdgM.arxml            
*                  Configuration\Ecu\Mcal\Ecud_Adc.arxml        
*                  Configuration\Ecu\Mcal\Ecud_Can.arxml        
*                  Configuration\Ecu\Mcal\Ecud_Dio.arxml        
*                  Configuration\Ecu\Mcal\Ecud_Gpt.arxml        
*                  Configuration\Ecu\Mcal\Ecud_Icu.arxml        
*                  Configuration\Ecu\Mcal\Ecud_Mcu.arxml        
*                  Configuration\Ecu\Mcal\Ecud_Port.arxml       
*                  Configuration\Ecu\Mcal\Ecud_Pwm.arxml        
*                  Configuration\Ecu\Mcal\Ecud_Spi.arxml        
*                  Configuration\Ecu\Mcal\Ecud_Wdg.arxml        
*                  Configuration\PostBuildManager\PostBuildVariants.arxml
*                  Configuration\System\Bswmd\Bswmd_Adc.arxml   
*                  Configuration\System\Bswmd\Bswmd_Can.arxml   
*                  Configuration\System\Bswmd\Bswmd_ComXf.arxml 
*                  Configuration\System\Bswmd\Bswmd_Dio.arxml   
*                  Configuration\System\Bswmd\Bswmd_E2EXf.arxml 
*                  Configuration\System\Bswmd\Bswmd_Gpt.arxml   
*                  Configuration\System\Bswmd\Bswmd_Icu.arxml   
*                  Configuration\System\Bswmd\Bswmd_Mcu.arxml   
*                  Configuration\System\Bswmd\Bswmd_Port.arxml  
*                  Configuration\System\Bswmd\Bswmd_Pwm.arxml   
*                  Configuration\System\Bswmd\Bswmd_Spi.arxml   
*                  Configuration\System\Bswmd\Bswmd_Wdg.arxml   
*                  Configuration\System\DataTypes\AUTOSAR_DataTypes.arxml
*                  Generated\Bsw_Output\bswmd\Bswmd_CanCM.arxml 
*                  Generated\Bsw_Output\bswmd\Bswmd_CanIf.arxml 
*                  Generated\Bsw_Output\bswmd\Bswmd_CanSM.arxml 
*                  Generated\Bsw_Output\bswmd\Bswmd_CanTp.arxml 
*                  Generated\Bsw_Output\bswmd\Bswmd_CanTrcv.arxml
*                  Generated\Bsw_Output\bswmd\Bswmd_Com.arxml   
*                  Generated\Bsw_Output\bswmd\Bswmd_ComM.arxml  
*                  Generated\Bsw_Output\bswmd\Bswmd_Crc.arxml   
*                  Generated\Bsw_Output\bswmd\Bswmd_CryIf.arxml 
*                  Generated\Bsw_Output\bswmd\Bswmd_Crypto_76_HaeModule.arxml
*                  Generated\Bsw_Output\bswmd\Bswmd_Csm.arxml   
*                  Generated\Bsw_Output\bswmd\Bswmd_Dcm.arxml   
*                  Generated\Bsw_Output\bswmd\Bswmd_Dem.arxml   
*                  Generated\Bsw_Output\bswmd\Bswmd_Det.arxml   
*                  Generated\Bsw_Output\bswmd\Bswmd_EcuM.arxml  
*                  Generated\Bsw_Output\bswmd\Bswmd_FiM.arxml   
*                  Generated\Bsw_Output\bswmd\Bswmd_Fota.arxml  
*                  Generated\Bsw_Output\bswmd\Bswmd_IoHwAb.arxml
*                  Generated\Bsw_Output\bswmd\Bswmd_Mem_76_Pfls.arxml
*                  Generated\Bsw_Output\bswmd\Bswmd_OsImp.arxml 
*                  Generated\Bsw_Output\bswmd\Bswmd_PduR.arxml  
*                  Generated\Bsw_Output\swcd\Swcd_Bsw_EcuM.arxml
*                  Static_Code\Modules\b_mcal_infineon_CYTxxx\b_mcal_Adc_infineon_CYTxxx\autosar\Adc.arxml
*                  Static_Code\Modules\b_mcal_infineon_CYTxxx\b_mcal_Can_infineon_CYTxxx\autosar\Can.arxml
*                  Static_Code\Modules\b_mcal_infineon_CYTxxx\b_mcal_Dio_infineon_CYTxxx\autosar\Dio.arxml
*                  Static_Code\Modules\b_mcal_infineon_CYTxxx\b_mcal_Gpt_infineon_CYTxxx\autosar\Gpt.arxml
*                  Static_Code\Modules\b_mcal_infineon_CYTxxx\b_mcal_Icu_infineon_CYTxxx\autosar\Icu.arxml
*                  Static_Code\Modules\b_mcal_infineon_CYTxxx\b_mcal_Mcu_infineon_CYTxxx\autosar\Mcu.arxml
*                  Static_Code\Modules\b_mcal_infineon_CYTxxx\b_mcal_Port_infineon_CYTxxx\autosar\Port.arxml
*                  Static_Code\Modules\b_mcal_infineon_CYTxxx\b_mcal_Pwm_infineon_CYTxxx\autosar\Pwm.arxml
*                  Static_Code\Modules\b_mcal_infineon_CYTxxx\b_mcal_Spi_infineon_CYTxxx\autosar\Spi.arxml
*                  Static_Code\Modules\b_mcal_infineon_CYTxxx\b_mcal_Wdg_infineon_CYTxxx\autosar\Wdg.arxml
*                  Static_Code\Modules\BswM_R44\generator\BswM_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\CanCM_R44\generator\CanCM_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\CanIf_R44\generator\CanIf_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\CanNm_R44\generator\CanNm_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\CanSM_R44\generator\CanSM_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\CanTp_R44\generator\CanTp_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\Com_R44\generator\Com_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\ComM_R44\generator\ComM_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\ComXf_R44\generator\ComXf_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\Crc_R44\generator\Crc_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\CryIf_R44\generator\CryIf_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\Crypto_76_HaeModule_R44\generator\AUTOSAR_Crypto_76_HaeModule_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\Csm_R44\generator\Csm_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\Dcm_R44\generator\Dcm_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\Dem_R44\generator\Dem_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\Det_R44\generator\Det_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\E2EXf_R44\generator\E2EXf_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\EcuM_R44\generator\EcuM_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\EcuM_R44\generator\EcuM_PortInterface.arxml
*                  Static_Code\Modules\FiM_R44\generator\FiM_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\Fota_R44\generator\Fota_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\IoHwAb_R44\generator\IoHwAb_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\IpduM_R44\generator\IpduM_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\KeyM_R44\generator\KeyM_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\Mem_R44\generator\Mem_76_Pfls_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\Nm_R44\generator\Nm_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\OsImp_CYTxxx_R44\generator\OsImp_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\PduR_R44\generator\PduR_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\WdgM_R44\generator\WdgM_ECU_Configuration_PDF.arxml
* GENERATED ON: The time-stamp is removed
*/ 

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "EcuM_Generated_Callouts.h"
#include "Wdg.h"
#include "Mem_Integration.h"
#include "Fota.h"
#include "Mem_76_Pfls.h"
#include "Mcal_Stubs.h"
#include "Dem.h"
#include "Mcu.h"
#include "Port.h"
#include "Adc.h"
#include "Gpt.h"
#include "Spi.h"
#include "Pwm.h"
#include "Icu.h"
#include "Can.h"
#include "CanIf.h"
#include "CanSM.h"
#include "CanTp.h"
#include "CanTrcv.h"
#include "PduR.h"
#include "Com.h"
#include "ComM.h"
#include "Det.h"
#include "IoHwAb.h"
#include "Dcm.h"
#include "Csm.h"
#include "E2EXf.h"
#include "ComXf.h"
#include "CanCM.h"
#include "Nm.h"
#include "CanNm.h"
#include "CryIf.h"
#include "FiM.h"
#include "OsImp.h"
#include "Wdg_66_IA.h"
#include "WdgM.h"
#include "KeyM.h"
#include "HwResource.h"

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/

/*******************************************************************************
**                      Initialization Structure                              **
*******************************************************************************/

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#define ECUM_START_SEC_CODE
#include "MemMap.h"

#if (STD_ON == ECUM_DRIVER_INIT_ZERO)
/*******************************************************************************
** Function Name        : EcuM_Gen_AL_DriverInitZero                          **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : This callout shall provide driver initialization    **
**                        and other hardware-related startup activities for   **
**                        loading the post-build configuration data. Note:    **
**                        Here only pre-compile and link-time configurable    **
**                        modules may be used.                                **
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
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                         Fota_Init()                                        **
*******************************************************************************/
FUNC(void, ECUM_CODE) EcuM_Gen_AL_DriverInitZero(void)
{
  (void)Fota_Init();
}
#endif /* (STD_ON == ECUM_DRIVER_INIT_ZERO) */

#if (STD_ON == ECUM_DRIVER_INIT_ONE)
/*******************************************************************************
** Function Name        : EcuM_Gen_AL_DriverInitOne                           **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : This callout shall provide driver initialization    **
**                        and other hardware-related startup activities in    **
**                        case of a power on reset                            **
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
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                         Dem_PreInit()                                      **
**                         Mcu_Init()                                         **
**                         Port_Init()                                        **
**                         Adc_Init()                                         **
**                         Gpt_Init()                                         **
**                         Spi_Init()                                         **
**                         Pwm_Init()                                         **
**                         Icu_Init()                                         **
**                         Can_Init()                                         **
**                         CanIf_Init()                                       **
**                         CanSM_Init()                                       **
**                         CanTp_Init()                                       **
**                         CanTrcv_Init()                                     **
**                         PduR_Init()                                        **
**                         Com_Init()                                         **
**                         ComM_Init()                                        **
**                         Det_Init()                                         **
**                         IoHwAb_Init()                                      **
**                         Dcm_Init()                                         **
**                         Csm_Init()                                         **
**                         E2EXf_Init()                                       **
**                         ComXf_Init()                                       **
**                         CanCM_Init()                                       **
**                         Nm_Init()                                          **
**                         CanNm_Init()                                       **
**                         CryIf_Init()                                       **
**                         FiM_Init()                                         **
**                         OsImp_Init()                                       **
**                         Wdg_66_IA_Init()                                   **
**                         WdgM_Init()                                        **
**                         Mem_Driver_Init()                                  **
*******************************************************************************/
FUNC(void, ECUM_CODE) EcuM_Gen_AL_DriverInitOne(void)
{
  (void)Dem_PreInit(NULL_PTR);

  EcuM_PllCnt = 0UL;
  (void)Mcu_Init(&Mcu_Config[0]);
  #if HWRESOURCE_VENDOR(HWRESOURCE_INFINEON)
  #ifdef MCU_CLR_COLD_RESET_STAT_API
  /* polyspace-begin MISRA-C3:2.2 [Not a defect:Low] "Not a defect" */
  Mcu_ClearColdResetStatus();
  #endif
  #endif
  /* polyspace-end MISRA-C3:2.2 [Not a defect:Low] "Not a defect" */
  (void)Mcu_InitClock(ECUM_MCU_NORMAL_CLOCK);
  while(Mcu_GetPllStatus() != MCU_PLL_LOCKED)
  {
    if (EcuM_PllCnt > ECUM_LOOP_COUNT_MAX)
    {
      #if (ECUM_DEV_ERROR_DETECT == STD_ON)
      (void)Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, ECUM_INIT_SID, ECUM_E_INVALID_PAR);
      #endif
      Mcu_PerformReset();
    }
    else
    /* polyspace +1 CWE:1071 [Justified:Low] "The statement is used only to avoid compilation warning." */
    {
      /* Do nothing */
    }
    EcuM_PllCnt++;
  }
  (void)Mcu_DistributePllClock();
  
  (void)Port_Init(&Port_Config[0]);

  (void)Adc_Init(&Adc_Config[0]);

  (void)Gpt_Init(&Gpt_Config[0]);

  (void)Spi_Init(NULL_PTR);

  (void)Pwm_Init(&Pwm_Config[0]);

  (void)Icu_Init(&Icu_Config[0]);

  (void)Can_Init(&CanConfigSet);

  (void)CanIf_Init(NULL_PTR);

  (void)CanSM_Init(NULL_PTR);

  (void)CanTp_Init(NULL_PTR);

  (void)CanTrcv_Init(NULL_PTR);

  (void)PduR_Init(NULL_PTR);

  (void)Com_Init(NULL_PTR);

  (void)ComM_Init(NULL_PTR);

  (void)Det_Init(NULL_PTR);

  (void)IoHwAb_Init(NULL_PTR);

  (void)Dcm_Init(NULL_PTR);

  (void)Csm_Init(NULL_PTR);

  (void)E2EXf_Init(NULL_PTR);

  (void)ComXf_Init(NULL_PTR);

  (void)CanCM_Init();

  (void)Nm_Init(NULL_PTR);

  (void)CanNm_Init(NULL_PTR);

  (void)CryIf_Init(NULL_PTR);

  (void)FiM_Init(NULL_PTR);

  (void)OsImp_Init();

  (void)Wdg_66_IA_Init(&Wdg_66_IA_Config);

  (void)WdgM_Init(NULL_PTR);

  (void)Mem_Driver_Init();
}
#endif /* (STD_ON == ECUM_DRIVER_INIT_ONE) */

#if (STD_ON == ECUM_DRIVER_RESTART)
/*******************************************************************************
** Function Name        : EcuM_Gen_AL_DriverRestart                           **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : This callout shall provide driver initialization    **
**                        and other hardware-related startup activities in    **
**                        case of a power on reset                            **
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
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                                                                            **
*******************************************************************************/
FUNC(void, ECUM_CODE)EcuM_Gen_AL_DriverRestart(void)
{
}
#endif /* (STD_ON == ECUM_DRIVER_RESTART) */

#if (STD_ON == ECUM_DRIVER_INIT_CORE_WISE_PRE_OS)
/*******************************************************************************
** Function Name        : EcuM_Gen_AL_DriverInitCoreWise_PreOs                **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : This callout shall provide driver initialization    **
**                        and other hardware-related startup preOs activities **
**                        in case of multi-core support                       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : CoreId                                              **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                                                                            **
*******************************************************************************/
FUNC(void, ECUM_CODE) EcuM_Gen_AL_DriverInitCoreWise_PreOs(CoreIdType CoreId)
{
}
#endif /* (STD_ON == ECUM_DRIVER_INIT_CORE_WISE_PRE_OS) */

#if (STD_ON == ECUM_DRIVER_INIT_CORE_WISE_POST_OS)
/*******************************************************************************
** Function Name        : EcuM_Gen_AL_DriverInitCoreWise_PostOs               **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : This callout shall provide driver initialization    **
**                        and other hardware-related startup postOs activities**
**                        in case of multi-core support                       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : CoreId                                              **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                                                                            **
*******************************************************************************/
/* polyspace-begin MISRA-C3:18.1 [Not a defect:Low] "The pointer is verified manually and has no impact" */
/* polyspace-begin RTE:IDP [Not a defect:Low] "The pointer has already been NULL checked" */
FUNC(void, ECUM_CODE) EcuM_Gen_AL_DriverInitCoreWise_PostOs(CoreIdType CoreId)
{
}
/* polyspace-end RTE:IDP [Not a defect:Low] "The pointer has already been NULL checked" */
/* polyspace-end MISRA-C3:18.1 [Not a defect:Low] "The pointer is verified manually and has no impact" */
#endif /* (STD_ON == ECUM_DRIVER_INIT_CORE_WISE_POST_OS) */

#if (STD_ON == ECUM_DRIVER_DEINIT_CORE_WISE_POST_OS)
/*******************************************************************************
** Function Name        : EcuM_Gen_AL_DriverDeInitCoreWise_PostOs             **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : This callout shall provide driver De-initialization **
**                        and other hardware-related startup Off PostOs       **
**                        activities  in case of multi-core support           **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : CoreId                                              **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                                                                            **
*******************************************************************************/
FUNC(void, ECUM_CODE) EcuM_Gen_AL_DriverDeInitCoreWise_PostOs(CoreIdType CoreId)
{
}
#endif /* (STD_ON == ECUM_DRIVER_DEINIT_CORE_WISE_POST_OS) */

#if (STD_ON == ECUM_DRIVER_DEINIT_CORE_WISE_OFF_OS)
/*******************************************************************************
** Function Name        : EcuM_Gen_AL_DriverDeInitCoreWise_OffOs              **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : This callout shall provide driver De-initialization **
**                        and other hardware-related startup Off PostOs       **
**                        activities  in case of multi-core support           **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : CoreIdType CoreId                                   **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                                                                            **
*******************************************************************************/
FUNC(void, ECUM_CODE) EcuM_Gen_AL_DriverDeInitCoreWise_OffOs(CoreIdType CoreId)
{
}
#endif /* (STD_ON == ECUM_DRIVER_DEINIT_CORE_WISE_OFF_OS) */

/*******************************************************************************
** Function Name        : EcuM_Gen_CheckWakeup                                **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : This callout shall provide APIs to poll a wakeup    **
**                        source.                                             **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : wakeupSource                                        **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                         CanCM_CheckWakeup()                                **
*******************************************************************************/
FUNC(void, ECUM_CODE) EcuM_Gen_CheckWakeup(
  EcuM_WakeupSourceType wakeupSource)
{
  if(wakeupSource == ECUM_WKSOURCE_FD_CAN_1_RX_POLL)
  {
    CanCM_CheckWakeup(wakeupSource);
  }
  else
  /* polyspace +1 CWE:1071 [Justified:Low] "The statement is used only to avoid compilation warning." */
  {
    /* Do nothing */
  }
}

/*******************************************************************************
** Function Name        : EcuM_Gen_EnableWakeupSources                        **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : This callout shall provide APIs to allow the system **
**                        designer to notify wakeup sources defined in        **
**                        the wakeupSource bitfield that SLEEP will be        **
**                         entered and to adjust their source accordingly.    **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : wakeupSource                                        **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **

*******************************************************************************/
FUNC(void, ECUM_CODE) EcuM_Gen_EnableWakeupSources(
  EcuM_WakeupSourceType wakeupSource)
{
  ECUM_UNUSED(wakeupSource);
}

/*******************************************************************************
** Function Name        : EcuM_Gen_DisableWakeupSources                       **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : This callout shall provide APIs to set up the given **
**                        wakeup source(s) so that they are not able to       **
**                        wakeup the ECU.                                     **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : wakeupSource                                        **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **

*******************************************************************************/
FUNC(void, ECUM_CODE) EcuM_Gen_DisableWakeupSources(
  EcuM_WakeupSourceType wakeupSource)
{
  ECUM_UNUSED(wakeupSource);
}

#if (STD_ON == ECUM_DRIVER_INIT_BSWM)
/*******************************************************************************
** Function Name        : EcuM_AL_DriverInitBswM_EcuMDriverInitListThree       **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : This callback shall provide BSW module              **
**                        initializations to be called by the BSW Mode Manager**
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
** Remarks              : Global Variable(s)  :                               **
**                        Function(s) invoked :                               **
**                         Dem_Init()                                         **
**                         KeyM_Init()                                        **
*******************************************************************************/
FUNC(void, ECUM_CODE) EcuM_AL_DriverInitBswM_EcuMDriverInitListThree(void)
{
  #if (STD_ON == ECUM_DEV_ERROR_DETECT)
  /* Is module not initialized */
  if (ECUM_UNINITIALIZED == EcuM_InitStatus)
  {
    /* Report to DET */
    (void)Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID,
             ECUM_AL_DRIVERINITBSWM_SID, ECUM_E_UNINIT);
  }
  else
  #endif /* End of if (STD_ON == ECUM_DEV_ERROR_DETECT) */
  {
    (void)Dem_Init();

    (void)KeyM_Init(NULL_PTR);
  }
}
#endif /* (STD_ON == ECUM_DRIVER_INIT_BSWM) */




#define ECUM_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
