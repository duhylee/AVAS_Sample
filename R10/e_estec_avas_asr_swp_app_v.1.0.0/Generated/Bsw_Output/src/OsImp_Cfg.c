/*******************************************************************************
**                                                                            **
**  (C) 2021 HYUNDAI AUTOEVER Co., Ltd.                                       **
**  Confidential Proprietary Information. Distribution Limited.               **
**  This source code is permitted to be used only in projects contracted      **
**  with Hyundai Autoever, and any other use is prohibited.                   **
**  If you use it for other purposes or change the source code,               **
**  you may take legal responsibility.                                        **
**  In this case, There is no warranty and technical support.                 **
**                                                                            **
**  SRC-MODULE:           OsImp_Cfg.c                                        **
**                                                                            **
**  PRODUCT   :           AUTOSAR OsImp Module                                **
**                                                                            **
**  PURPOSE   :           This file contain function body for generic public  **
**                        API's.                                              **
**                                                                            **
**  HARDWARE DEPENDANT [Yes/No]: No                                           **
**                                                                            **
**  AUTOSAR RELEASE:  4.4.0                                                   **
*******************************************************************************/

/*******************************************************************************
**                      Generation Tool Information                           **
********************************************************************************
**  Framework Version: 1.2.6.2                                                **
**  Module Version   : 1.0.0.0                                                **
**                                                                            **
**  Change History: Refer log file (use -l option to generate log file)       **
**                                                                            **
*******************************************************************************/

/* polyspace-begin MISRA-C3:8.4 [Not a Defect] "The variable is constant, so can't declaration previous" */
 
/*******************************************************************************
**                      File Generation Information                           **
*******************************************************************************/
/*
* INPUT FILE:      Configuration\Definition\Os_ECU_Configuration_PDF_CYT3BB.arxml
*                  Configuration\Ecu\Ecud_CanSM.arxml           
*                  Configuration\Ecu\Ecud_Os.arxml              
*                  Configuration\Ecu\Ecud_OsImp.arxml           
*                  Configuration\Ecu\Ecud_Rte.arxml             
*                  Generated\Bsw_Output\bswmd\Bswmd_OsImp.arxml 
*                  Static_Code\Modules\CanSM_R44\generator\CanSM_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\OsImp_CYTxxx_R44\generator\OsImp_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\Rte_R44\generator\Rte_ECU_Configuration_PDF.arxml
* GENERATED ON: The time-stamp is removed
*/
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
/* Inclusion for OsImp Header File */
#include "OsImp_Cfg.h"

/*******************************************************************************
**                      Version Information                                   **
*******************************************************************************/

/*******************************************************************************
**                      Version Check                                         **
*******************************************************************************/

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
#define OSIMP_START_SEC_CONST_32
#include "MemMap.h"

CONST(uint32, OSIMP_CONST) OsImp_Ram_Sector_Por_Count =
								(uint32)OSIMP_RAM_SECTOR_POR_COUNT;
  
#define OSIMP_STOP_SEC_CONST_32
#include "MemMap.h"

#define OSIMP_START_SEC_CONST_UNSPECIFIED
#include "MemMap.h"

/* Ram Sectors to be initialized when power on reset */
CONST(OsImp_RamSectorType, OSIMP_CONST) OsImp_GaaRamSectorInitPowerOnReset[] =
{
  /* Ram Sector: 0 - SRAM */
  {
    /* ulDefaultValue  */
    0u,
    
    /* ulBaseAddress */
    0x2800a000u,
    
    /* ulSize  */
    0x76000u
  }
};

#define OSIMP_STOP_SEC_CONST_UNSPECIFIED
#include "MemMap.h"


/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/

/* polyspace-end MISRA-C3:8.4 [Not a Defect] "The variable is constant, so can't declaration previous" */
 
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
