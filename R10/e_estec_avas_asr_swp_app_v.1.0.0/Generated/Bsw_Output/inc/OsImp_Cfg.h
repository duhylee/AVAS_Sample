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
**  SRC-MODULE:           OsImp_Cfg.h                                        **
**                                                                            **
**  PRODUCT   :           AUTOSAR OsImp Module                                **
**                                                                            **
**  PURPOSE   :           This file contain internal macros, externs etc.     **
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

#ifndef OSIMP_CFG_H
#define OSIMP_CFG_H
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
/* Inclusion for Os Stack types */
#include "Os.h"

/*******************************************************************************
**                      Published Information                                 **
*******************************************************************************/
/* AUTOSAR Specification Version Information */
/* @Trace: OsImp_mSUD_MACRO_001 */
#define    OSIMP_AR_RELEASE_MAJOR_VERSION                0x04u
#define    OSIMP_AR_RELEASE_MINOR_VERSION                0x04u
#define    OSIMP_AR_RELEASE_REVISION_VERSION             0x00u
#define    OSIMP_SW_MAJOR_VERSION                        0x01u
#define    OSIMP_SW_MINOR_VERSION                        0x00u
#define    OSIMP_SW_PATCH_VERSION                        0x00u
#define    OSIMP_VENDOR_ID                               0x004Cu
#define    OSIMP_MODULE_ID                               0x00FFu
/*******************************************************************************
**                      Version Check                                         **
*******************************************************************************/

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
/* @Trace: OsImp_SUD_MACRO_008 */
/* This structure defines Ram Sector information */
typedef struct
{
  uint32 ulDefaultValue;  /** <The Data pre-setting to be initialized>  */
  
  uint32 ulBaseAddress;  /** <RAM section base address> */
  
  uint32 ulSize;  /** <RAM section size in bytes>  */
}OsImp_RamSectorType;

/*******************************************************************************
**                      Pre-compile options/Macros                            **
*******************************************************************************/
/* Measure CPU/IT Load */
#define OSIMP_DEBUG_CPULOAD                           (STD_ON)

/* Enable or Disable Stack Depth feature */
#define OSIMP_DEBUG_STACKDEPTH                        (STD_ON)

/* Number of RAM Sector configured 
that RamInit Property is PowerOnReset */
#define OSIMP_RAM_SECTOR_POR_COUNT                    (1)

/* Selection of Timer for CPU/IT Load */
#define OSIMP_USE_HW_TIMER                            (STD_ON)

/* Address of counter register */
#define OSIMP_COUNTER_ADDR                            (0x40590008u)

/* Max value of counter register */
#define OSIMP_COUNTER_MAX_VAL                         (4294967295u)

/* OS_CORE_COUNT */
#define OSIMP_CORE_COUNT                              (OS_CORE_COUNT)

/* OS_MULTICORE */
#define OSIMP_MULTICORE                               (OS_MULTICORE)

/*OS_MEMORY_PROTECTION*/
#define OSIMP_MEMORY_PROTECTION                       (OS_MEMORY_PROTECTION)

/* OS_TRUSTED_FUNC_COUNT*/
#define OSIMP_TRUSTED_FUNC_COUNT                      (OS_TRUSTED_FUNC_COUNT)

/* OS_APPLICATION*/
#define OSIMP_APPLICATION                             (OS_APPLICATION)

/* OS_ISR_COUNT*/
#define OSIMP_ISR_COUNT                               (OS_ISR_COUNT)

/* OS_STACK_MONITORING*/
#define OSIMP_STACK_MONITORING                        (OS_STACK_MONITORING)

/* OS_STACK_COUNT */
#define OSIMP_STACK_COUNT                             (OS_STACK_COUNT)

/* OS_CAT2_ISR_COUNT*/
#define OSIMP_CAT2_ISR_COUNT                          (OS_CAT2_ISR_COUNT)

/* OS_USER_PARAMETER_ACCESS*/
#define OSIMP_USER_PARAMETER_ACCESS                   (OS_USER_PARAMETER_ACCESS)

/* OS_USE_GET_SERVICE_ID*/
#define OSIMP_USE_GET_SERVICE_ID                      (OS_USE_GET_SERVICE_ID)

/* OS_ERROR_HOOK*/
#define OSIMP_ERROR_HOOK                              (OS_ERROR_HOOK)

/* OS_PERIPHERAL*/
#define OSIMP_PERIPHERAL                              (OS_PERIPHERAL)

/* OS_TRUSTED_START_INDX*/
#define OSIMP_TRUSTED_START_INDX                      (OS_TRUSTED_START_INDX)

/* OS_SPINLOCK*/
#define OSIMP_SPINLOCK                                (OS_SPINLOCK)

/* OS_SCHED_EXPLICIT_SYNC*/
#define OSIMP_SCHED_EXPLICIT_SYNC                     (OS_SCHED_EXPLICIT_SYNC)

/* OS_SCHEDTABLE*/
#define OSIMP_SCHEDTABLE                              (OS_SCHEDTABLE)

/* OS_COUNTER*/
#define OSIMP_COUNTER                                 (OS_COUNTER)

/* OS_ALARM*/
#define OSIMP_ALARM                                   (OS_ALARM)

/* OS_EVENT*/
#define OSIMP_EVENT                                   (OS_EVENT)

/* OS_RESOURCE*/
#define OSIMP_RESOURCE                                (OS_RESOURCE)

/* OS_TASK*/
#define OSIMP_TASK                                    (OS_TASK)
    
    

#define OSIMP_START_SEC_CONST_32
#include "MemMap.h"

extern CONST(uint32, OSIMP_CONST) OsImp_Ram_Sector_Por_Count;

#define OSIMP_STOP_SEC_CONST_32
#include "MemMap.h"

#define OSIMP_START_SEC_CONST_UNSPECIFIED
#include "MemMap.h"

extern CONST(OsImp_RamSectorType, OSIMP_CONST) OsImp_GaaRamSectorInitPowerOnReset[];

#define OSIMP_STOP_SEC_CONST_UNSPECIFIED
#include "MemMap.h"

#if (OSIMP_DEBUG_CPULOAD == STD_ON)
#define OSIMP_START_SEC_CODE
#include "MemMap.h"
extern FUNC(void, OSIMP_CODE) OsImp_MeasureCPULoad(void);
#define OSIMP_STOP_SEC_CODE
#include "MemMap.h"
#endif /* end of if (OSIMP_DEBUG_CPULOAD == STD_ON) */


#endif /* #ifndef OSIMP_CFG_H */
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
