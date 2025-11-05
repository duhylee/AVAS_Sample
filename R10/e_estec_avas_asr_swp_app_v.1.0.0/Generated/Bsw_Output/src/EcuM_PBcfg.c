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
**  SRC-MODULE: EcuM_PBcfg.c                                                  **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR EcuM Module                                           **
**                                                                            **
**  PURPOSE   : Define post-build configuration data                          **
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
#include "EcuM.h"
#include "EcuM_PBCfg.h"
#include "EcuM_Ram.h"
#include "EcuM_Generated_Types.h"
#include "Rte_Main.h"
#include "BswM.h"
#include "Os.h"



/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
#define ECUM_START_SEC_CONST_32
#include "MemMap.h"

/* Global array for Hash Value configured in the consistency hash parameter */
/* polyspace +1 VARIABLE:ALL [Not a defect:Low] "Polyspace tool limitation, part of code is verified manually" */
CONST(uint32, ECUM_CONST) EcuM_PBcfgHashValue[ECUM_NO_OF_HASH_SEGMENTS] = {
  0x00000001, 0x23456789
};

#define ECUM_STOP_SEC_CONST_32
#include "MemMap.h"

#define ECUM_START_SEC_CONST_UNSPECIFIED
#include "MemMap.h"
/* polyspace-begin VARIABLE:ALL [Not a defect:Low] "Polyspace tool limitation, part of code is verified manually" */


/* Config structure Variant_FL - 0 */
CONST(EcuM_ConfigType, ECUM_CONST) EcuM_Config_Variant_FL =
{
  /* *ptrEcuMConfigConsistencyHash */
  &EcuM_PBcfgHashValue[0],
  /* EcuMDefaultState */
  ECUM_SHUTDOWN_TARGET_SLEEP,
  /* EcuMDefaultResetMode */
  ECUM_RESET_MCU,
  /* EcuMDefaultSleepMode */
  ECUM_SLEEP_MODE,
  /* EcuMDefaultAppMode */
  OsAppMode0,
    /*BswMConfig*/
  NULL_PTR,
  /*SchMConfig*/
  NULL_PTR
};


/* polyspace-end VARIABLE:ALL [Not a defect:Low] "Polyspace tool limitation, part of code is verified manually" */
#define ECUM_STOP_SEC_CONST_UNSPECIFIED
#include "MemMap.h"

/*******************************************************************************
**                      Function Prototypes                                   **
*******************************************************************************/

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
