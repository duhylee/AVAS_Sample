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
**  FILE-NAME : EcuM_Callout_Stubs.c                                          **
**                                                                            **
**  TARGET    : CYTxxx                                                        **
**                                                                            **
**  PRODUCT   : AUTOSAR EcuM Module                                           **
**                                                                            **
**  PURPOSE   : Callouts implementation for EcuM module                       **
**                EcuM_AL_DriverInitZero                                      **
**                EcuM_AL_DriverInitOne                                       **
**                EcuM_AL_DriverRestart                                       **
**                EcuM_OnGoOffOne                                             **
**                EcuM_OnGoOffTwo                                             **
**                EcuM_AL_SwitchOff                                           **
**                EcuM_AL_Reset                                               **
**                EcuM_EnableWakeupSources                                    **
**                EcuM_DisableWakeupSources                                   **
**                EcuM_CheckWakeup                                            **
**                EcuM_StartWakeupSources                                     **
**                EcuM_StopWakeupSources                                      **
**                EcuM_CheckValidation                                        **
**                EcuM_GenerateRamHash                                        **
**                EcuM_SleepActivity                                          **
**                EcuM_CheckRamHash                                           **
**                EcuM_DeterminePbConfiguration                               **
**                EcuM_ErrorHook                                              **
**                EcuM_SetMode                                                **
**                EcuM_Enable_Pcache                                          **
**                EcuM_Enable_FPU                                             **
**                EcuM_Enable_MPU                                             **
**                EcuM_Enable_Dma                                             **
**                EcuM_PreInit                                                **
**                EcuM_PostInit                                               **
**                EcuM_PreSleep                                               **
**                EcuM_PostSleep                                              **
**                EcuM_RequestSleep                                           **
**                EcuM_RequestReset                                           **
**                EcuM_RequestOff                                             **
**                EcuM_StartCheckWakeup                                       **
**                EcuM_EndCheckWakeup                                         **
**                EcuM_AL_DriverInitCoreWise_PreOs                            **
**                EcuM_AL_DriverInitCoreWise_PostOs                           **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: yes                                          **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: yes                                       **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision    Date          By            Description                        **
********************************************************************************
** 1.4.5       30-May-2025   Sunhyuck ChungCP44STD-3682                       **
** 1.4.4       31-Mar-2025   Junyoung Jung CP44-13950 CP44STD-800             **
** 1.4.3       15-Jan-2025   Hongsuk Kim   CP44-15294                         **
** 1.4.1_HF1   21-May-2024   HS Park       CP44-4958 CP44-8873                **
** 1.2.1       11-Aug-2023   Eugean Kim    CP44-2699                          **
** 1.2.0       25-Jul-2023   Eugean Kim    CP44-2600                          **
** 1.1.0       07-Jul-2023   Eugean Kim    CP44-2365                          **
** 1.0.6       29-Mar-2023   Manje Woo     CP44-1919                          **
** 1.0.5       18-Nov-2022   Manje Woo     CP44-1137                          **
** 1.0.4       08-Aug-2022   Manje Woo     CP44-727                           **
** 1.0.3.1     19-Jul-2022   Manje Woo     CP44-624                           **
** 1.0.3       24-Feb-2022   TriBD         R44_2021 #23445                    **
** 1.0.2       17-Jan-2022   TriBD         R44_2021 #23275                    **
** 1.0.1       28-Sep-2021   TriBD         R44_2021 #20029                    **
** 1.0.0       28-Sep-2021   TriBD         Initial version                    **
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "EcuM.h"
#include "EcuM_Generated_Callouts.h"
#include "EcuM_Ram.h"
#include "EcuM_Cbk.h"
#include "BswM_EcuM.h"
#include "BswM.h"
#include "Mcu.h"
#include "SchM_EcuM.h"
#include "Rte_EcuM.h"
#include "WdgM.h"
#include "HwResource.h"
#include "arm_ghs.h"

#if (OS_FPU_SUPPORT == STD_ON)
#include "Os_Arch_Regs.h"
#endif

#if (ECUM_ALARM_CLOCK_PRESENT == STD_ON)
#include "Gpt.h"
#endif

#if (ECUM_LP_CALLOUT_ENABLED == STD_ON)
#include "LowPower_Callout.h"
#endif

#if (SWP_USE_DATALOG == STD_ON)
#include "DataLog.h"
#endif

/*******************************************************************************
**                      Macros                                                **
*******************************************************************************/
/* Peripheral ECUM_DMACTL address */
#ifndef ECUM_DMACTL
#define ECUM_DMACTL                                               (0x402A0000UL)
#endif

/* Peripheral ECUM_MPU base address */
#ifndef ECUM_SCB_BASE
#define ECUM_SCS_BASE                                             (0xE000E000UL)
#define ECUM_SCB_BASE                                 (ECUM_SCS_BASE + 0x0D00UL)
#endif

/* Instruction cache enable bit Mask */
#define ECUM_SCB_CCR_IC_Pos                                                (17U)
#define ECUM_SCB_CCR_IC_Msk                         (1UL << ECUM_SCB_CCR_IC_Pos)

/* Slave-core enter low power mode bit Mask */
#define ECUM_SCB_SCR_SLEEPDEEP_Pos                                          (2U)
#define ECUM_SCB_SCR_SLEEPDEEP_Msk           (1UL << ECUM_SCB_SCR_SLEEPDEEP_Pos)

#if (HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX) || HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX) || HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX))

/* Peripheral ECUM_MPU base address */
#ifndef ECUM_MPU_BASE
#define ECUM_MPU_BASE                                             (0xE000E000UL)
#endif

/* CTRL Bit Fields */
#define ECUM_MPU_CTRL_ENABLE_MASK                                         (0x1U)

/* ECUM_MPU - Size of Registers Arrays */
#define ECUM_MPU_A_COUNT                                                    (3U)

#if (HWRESOURCE_MCU(HWRESOURCE_CYT6BJXX))
#define CPU_MPU_MEMORY_COUNT                                               (11U)
#else
#define CPU_MPU_MEMORY_COUNT                                                (8U)
#endif

#endif /* End of (HWRESOURCE_FAMILY(HWRESOURCE_CYTXXXX)) */

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/
#if (HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX) || HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX) || HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX))

/**
  \brief  Structure type to access the System Control Block (SCB).
 */
typedef struct
{
  uint32 ECUM_CPUID;                  /*!< Offset: 0x000 (R/ )  CPUID Base Register */
  uint32 ECUM_ICSR;                   /*!< Offset: 0x004 (R/W)  Interrupt Control and State Register */
  uint32 ECUM_VTOR;                   /*!< Offset: 0x008 (R/W)  Vector Table Offset Register */
  uint32 ECUM_AIRCR;                  /*!< Offset: 0x00C (R/W)  Application Interrupt and Reset Control Register */
  uint32 ECUM_SCR;                    /*!< Offset: 0x010 (R/W)  System Control Register */
  uint32 ECUM_CCR;                    /*!< Offset: 0x014 (R/W)  Configuration Control Register */
  uint8  ECUM_SHPR[12U];              /*!< Offset: 0x018 (R/W)  System Handlers Priority Registers (4-7, 8-11, 12-15) */
  uint32 ECUM_SHCSR;                  /*!< Offset: 0x024 (R/W)  System Handler Control and State Register */
  uint32 ECUM_CFSR;                   /*!< Offset: 0x028 (R/W)  Configurable Fault Status Register */
  uint32 ECUM_HFSR;                   /*!< Offset: 0x02C (R/W)  HardFault Status Register */
  uint32 ECUM_DFSR;                   /*!< Offset: 0x030 (R/W)  Debug Fault Status Register */
  uint32 ECUM_MMFAR;                  /*!< Offset: 0x034 (R/W)  MemManage Fault Address Register */
  uint32 ECUM_BFAR;                   /*!< Offset: 0x038 (R/W)  BusFault Address Register */
  uint32 ECUM_AFSR;                   /*!< Offset: 0x03C (R/W)  Auxiliary Fault Status Register */
  uint32 ECUM_ID_PFR[2U];             /*!< Offset: 0x040 (R/ )  Processor Feature Register */
  uint32 ECUM_ID_DFR;                 /*!< Offset: 0x048 (R/ )  Debug Feature Register */
  uint32 ECUM_ID_AFR;                 /*!< Offset: 0x04C (R/ )  Auxiliary Feature Register */
  uint32 ECUM_ID_MFR[4U];             /*!< Offset: 0x050 (R/ )  Memory Model Feature Register */
  uint32 ECUM_ID_ISAR[5U];            /*!< Offset: 0x060 (R/ )  Instruction Set Attributes Register */
  uint32 ECUM_RESERVED0[1U];
  uint32 ECUM_CLIDR;                  /*!< Offset: 0x078 (R/ )  Cache Level ID register */
  uint32 ECUM_CTR;                    /*!< Offset: 0x07C (R/ )  Cache Type register */
  uint32 ECUM_CCSIDR;                 /*!< Offset: 0x080 (R/ )  Cache Size ID Register */
  uint32 ECUM_CSSELR;                 /*!< Offset: 0x084 (R/W)  Cache Size Selection Register */
  uint32 ECUM_CPACR;                  /*!< Offset: 0x088 (R/W)  Coprocessor Access Control Register */
  uint32 ECUM_RESERVED3[93U];
  uint32 ECUM_STIR;                   /*!< Offset: 0x200 ( /W)  Software Triggered Interrupt Register */
  uint32 ECUM_RESERVED4[15U];
  uint32 ECUM_MVFR0;                  /*!< Offset: 0x240 (R/ )  Media and VFP Feature Register 0 */
  uint32 ECUM_MVFR1;                  /*!< Offset: 0x244 (R/ )  Media and VFP Feature Register 1 */
  uint32 ECUM_MVFR2;                  /*!< Offset: 0x248 (R/ )  Media and VFP Feature Register 2 */
  uint32 ECUM_RESERVED5[1U];
  uint32 ECUM_ICIALLU;                /*!< Offset: 0x250 ( /W)  I-Cache Invalidate All to PoU */
  uint32 ECUM_RESERVED6[1U];
  uint32 ECUM_ICIMVAU;                /*!< Offset: 0x258 ( /W)  I-Cache Invalidate by MVA to PoU */
  uint32 ECUM_DCIMVAC;                /*!< Offset: 0x25C ( /W)  D-Cache Invalidate by MVA to PoC */
  uint32 ECUM_DCISW;                  /*!< Offset: 0x260 ( /W)  D-Cache Invalidate by Set-way */
  uint32 ECUM_DCCMVAU;                /*!< Offset: 0x264 ( /W)  D-Cache Clean by MVA to PoU */
  uint32 ECUM_DCCMVAC;                /*!< Offset: 0x268 ( /W)  D-Cache Clean by MVA to PoC */
  uint32 ECUM_DCCSW;                  /*!< Offset: 0x26C ( /W)  D-Cache Clean by Set-way */
  uint32 ECUM_DCCIMVAC;               /*!< Offset: 0x270 ( /W)  D-Cache Clean and Invalidate by MVA to PoC */
  uint32 ECUM_DCCISW;                 /*!< Offset: 0x274 ( /W)  D-Cache Clean and Invalidate by Set-way */
  uint32 ECUM_RESERVED7[6U];
  uint32 ECUM_ITCMCR;                 /*!< Offset: 0x290 (R/W)  Instruction Tightly-Coupled Memory Control Register */
  uint32 ECUM_DTCMCR;                 /*!< Offset: 0x294 (R/W)  Data Tightly-Coupled Memory Control Registers */
  uint32 ECUM_AHBPCR;                 /*!< Offset: 0x298 (R/W)  AHBP Control Register */
  uint32 ECUM_CACR;                   /*!< Offset: 0x29C (R/W)  L1 Cache Control Register */
  uint32 ECUM_AHBSCR;                 /*!< Offset: 0x2A0 (R/W)  AHB Slave Control Register */
  uint32 ECUM_RESERVED8[1U];
  uint32 ECUM_ABFSR;                  /*!< Offset: 0x2A8 (R/W)  Auxiliary Bus Fault Status Register */
} ECUM_SCB_Type;

/**
  \brief  Structure type to Register.
 */
typedef struct {
  uint8  ECUM_RESERVED0[3472U];
  uint32 ECUM_TYPE;                  /**< MPU Type Register, offset: 0xD90 */
  uint32 ECUM_CTRL;                  /**< MPU Control Register, offset: 0xD94 */
  uint32 ECUM_RNR;                   /**< MPU Region Number Register, offset: 0xD98 */
  uint32 ECUM_RBAR;                  /**< MPU Region Base Address Register, offset: 0xD9C */
  uint32 ECUM_RASR;                  /**< MPU Region Attribute and Size Register, offset: 0xDA0 */
  struct {                           /* offset: 0xDA4, array step: 0x8 */
    uint32 ECUM_RBAR;                /**< Alias of RBAR0..Alias of RBAR2, array offset: 0xDA4, array step: 0x8 */
    uint32 ECUM_RASR;                /**< Alias of RASR0..Alias of RASR2, array offset: 0xDA8, array step: 0x8 */
  } ECUM_Alias[ECUM_MPU_A_COUNT];
} ECUM_MPU_Type;

#endif /* (HWRESOURCE_FAMILY(HWRESOURCE_CYTXXXX)) */

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
#if (HWRESOURCE_MCU(HWRESOURCE_CYT4BFXX) && (SWP_USE_DUALM == STD_OFF))
/**
  \brief  CYT4BF Memory region tables. (Single Bank)

  Region  Description                   Start       End           Size[KB]  permission                attribute                 execute              srd     enable
--------  ----------------------------  ----------  ----------  ----------  ------------------------  ------------------------  -------------------  ------  ---------- 
       0  BACKGROUND_REGION             0x0         0xFFFFFFFF     4194304  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_STR_ORD_DEV      MPU_INST_ACCESS_DIS  0x00    MPU_ENABLE 
       1  CM7_SELF_ITCM_REGION          0x0         0x00003FFF          16  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_EN   0x00    MPU_ENABLE
       2  CODE_FLASH_REGION_ADDR_0      0x10000000  0x107FFFFF        8192  MPU_ACCESS_P_PRIV_RO      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_EN   0x00    MPU_ENABLE
       3  CODE_FLASH_REGION_ADDR_1      0x10800000  0x1082FFFF         192  MPU_ACCESS_P_PRIV_RO      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_EN   0xC0    MPU_ENABLE
       4  WORK_FLASH_REGION_ADDR        0x14000000  0x1403FFFF         256  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_DIS  0x00    MPU_ENABLE
       5  CM7_SELF_DTCM_REGION_ADDR     0x20000000  0x20003FFF          16  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_DIS  0x00    MPU_ENABLE
       6  SRAM_REGION_ADDR              0x28000000  0x280FFFFF        1024  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_EN   0x00    MPU_ENABLE
       7  PERI_REGISTER_REGION_ADDR     0x40000000  0x43FFFFFF       65536  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_SHR_DEV          MPU_INST_ACCESS_DIS  0x00    MPU_ENABLE
*/
static const uint32 EcuM_Rbar[CPU_MPU_MEMORY_COUNT] = {0x00000000UL, 0x00000000UL, 0x10000000UL, 0x10800000UL, 0x14000000UL, 0x20000000UL, 0x28000000UL, 0x40000000UL};
static const uint32 EcuM_Rasr[CPU_MPU_MEMORY_COUNT] = {0x1100003FUL, 0x0102001BUL, 0x0502002DUL, 0x0502C023UL, 0x11020023UL, 0x1102001BUL, 0x01020027UL, 0x11010033UL};
#endif /* (HWRESOURCE_MCU(HWRESOURCE_CYT4BFXX) && (SWP_USE_DUALM == STD_OFF)) */

#if (HWRESOURCE_MCU(HWRESOURCE_CYT4BFXX) && (SWP_USE_DUALM == STD_ON))
/**
  \brief  CYT4BF Memory region tables. (Dual Bank)

  Region  Description                   Start       End           Size[KB]  permission                attribute                 execute              srd     enable
--------  ----------------------------  ----------  ----------  ----------  ------------------------  ------------------------  -------------------  ------  ---------- 
       0  BACKGROUND_REGION             0x0         0xFFFFFFFF     4194304  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_STR_ORD_DEV      MPU_INST_ACCESS_DIS  0x00    MPU_ENABLE 
       1  CM7_SELF_ITCM_REGION          0x0         0x00003FFF          16  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_EN   0x00    MPU_ENABLE
       2  CODE_FLASH_REGION_ADDR_0      0x10000000  0x103FFFFF        4096  MPU_ACCESS_P_PRIV_RO      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_EN   0x00    MPU_ENABLE
       3  CODE_FLASH_REGION_ADDR_1      0x10400000  0x10417FFF          96  MPU_ACCESS_P_PRIV_RO      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_EN   0xC0    MPU_ENABLE
       4  WORK_FLASH_REGION_ADDR        0x14000000  0x1403FFFF         256  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_DIS  0x00    MPU_ENABLE
       5  CM7_SELF_DTCM_REGION_ADDR     0x20000000  0x20003FFF          16  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_DIS  0x00    MPU_ENABLE
       6  SRAM_REGION_ADDR              0x28000000  0x280FFFFF        1024  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_EN   0x00    MPU_ENABLE
       7  PERI_REGISTER_REGION_ADDR     0x40000000  0x43FFFFFF       65536  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_SHR_DEV          MPU_INST_ACCESS_DIS  0x00    MPU_ENABLE
*/
static const uint32 EcuM_Rbar[CPU_MPU_MEMORY_COUNT] = {0x00000000UL, 0x00000000UL, 0x10000000UL, 0x10400000UL, 0x14000000UL, 0x20000000UL, 0x28000000UL, 0x40000000UL};
static const uint32 EcuM_Rasr[CPU_MPU_MEMORY_COUNT] = {0x1100003FUL, 0x0102001BUL, 0x0502002BUL, 0x0502C021UL, 0x11020023UL, 0x1102001BUL, 0x01020027UL, 0x11010033UL};
#endif /* (HWRESOURCE_MCU(HWRESOURCE_CYT4BFXX) && (SWP_USE_DUALM == STD_ON)) */

#if ((HWRESOURCE_MCU(HWRESOURCE_CYT3BBXX) || HWRESOURCE_MCU(HWRESOURCE_CYT4BBXX)) && (SWP_USE_DUALM == STD_OFF))
/**
  \brief  CYT4BB/3BB Memory region tables. (Single Bank)

  Region  Description                   Start       End           Size[KB]  permission                attribute                 execute              srd     enable
--------  ----------------------------  ----------  ----------  ----------  ------------------------  ------------------------  -------------------  ------  ---------- 
       0  BACKGROUND_REGION             0x0         0xFFFFFFFF     4194304  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_STR_ORD_DEV      MPU_INST_ACCESS_DIS  0x00    MPU_ENABLE 
       1  CM7_SELF_ITCM_REGION          0x0         0x00003FFF          16  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_EN   0x00    MPU_ENABLE
       2  CODE_FLASH_REGION_ADDR_0      0x10000000  0x103FFFFF        4096  MPU_ACCESS_P_PRIV_RO      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_EN   0x00    MPU_ENABLE
       3  CODE_FLASH_REGION_ADDR_1      0x10400000  0x1040FFFF          64  MPU_ACCESS_P_PRIV_RO      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_EN   0x00    MPU_ENABLE
       4  WORK_FLASH_REGION_ADDR        0x14000000  0x1403FFFF         256  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_DIS  0x00    MPU_ENABLE
       5  CM7_SELF_DTCM_REGION_ADDR     0x20000000  0x20003FFF          16  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_DIS  0x00    MPU_ENABLE
       6  SRAM_REGION_ADDR              0x28000000  0x280BFFFF         768  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_EN   0xC0    MPU_ENABLE
       7  PERI_REGISTER_REGION_ADDR     0x40000000  0x43FFFFFF       65536  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_SHR_DEV          MPU_INST_ACCESS_DIS  0x00    MPU_ENABLE
*/
static const uint32 EcuM_Rbar[CPU_MPU_MEMORY_COUNT] = {0x00000000UL, 0x00000000UL, 0x10000000UL, 0x10400000UL, 0x14000000UL, 0x20000000UL, 0x28000000UL, 0x40000000UL};
static const uint32 EcuM_Rasr[CPU_MPU_MEMORY_COUNT] = {0x1100003FUL, 0x0102001BUL, 0x0502002BUL, 0x0502001FUL, 0x11020023UL, 0x1102001BUL, 0x0102C027UL, 0x11010033UL};
#endif /* ((HWRESOURCE_MCU(HWRESOURCE_CYT3BBXX) || HWRESOURCE_MCU(HWRESOURCE_CYT4BBXX)) && (SWP_USE_DUALM == STD_OFF)) */

#if ((HWRESOURCE_MCU(HWRESOURCE_CYT3BBXX) || HWRESOURCE_MCU(HWRESOURCE_CYT4BBXX)) && (SWP_USE_DUALM == STD_ON))
/**
  \brief  CYT4BB/3BB Memory region tables. (Dual Bank)

  Region  Description                   Start       End           Size[KB]  permission                attribute                 execute              srd     enable
--------  ----------------------------  ----------  ----------  ----------  ------------------------  ------------------------  -------------------  ------  ---------- 
       0  BACKGROUND_REGION             0x0         0xFFFFFFFF     4194304  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_STR_ORD_DEV      MPU_INST_ACCESS_DIS  0x00    MPU_ENABLE 
       1  CM7_SELF_ITCM_REGION          0x0         0x00003FFF          16  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_EN   0x00    MPU_ENABLE
       2  CODE_FLASH_REGION_ADDR_0      0x10000000  0x101FFFFF        2048  MPU_ACCESS_P_PRIV_RO      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_EN   0x00    MPU_ENABLE
       3  CODE_FLASH_REGION_ADDR_1      0x10200000  0x10207FFF          32  MPU_ACCESS_P_PRIV_RO      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_EN   0x00    MPU_ENABLE
       4  WORK_FLASH_REGION_ADDR        0x14000000  0x1403FFFF         256  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_DIS  0x00    MPU_ENABLE
       5  CM7_SELF_DTCM_REGION_ADDR     0x20000000  0x20003FFF          16  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_DIS  0x00    MPU_ENABLE
       6  SRAM_REGION_ADDR              0x28000000  0x280BFFFF         768  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_EN   0xC0    MPU_ENABLE
       7  PERI_REGISTER_REGION_ADDR     0x40000000  0x43FFFFFF       65536  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_SHR_DEV          MPU_INST_ACCESS_DIS  0x00    MPU_ENABLE
*/
static const uint32 EcuM_Rbar[CPU_MPU_MEMORY_COUNT] = {0x00000000UL, 0x00000000UL, 0x10000000UL, 0x10200000UL, 0x14000000UL, 0x20000000UL, 0x28000000UL, 0x40000000UL};
static const uint32 EcuM_Rasr[CPU_MPU_MEMORY_COUNT] = {0x1100003FUL, 0x0102001BUL, 0x05020029UL, 0x0502001DUL, 0x11020023UL, 0x1102001BUL, 0x0102C027UL, 0x11010033UL};
#endif /* ((HWRESOURCE_MCU(HWRESOURCE_CYT3BBXX) || HWRESOURCE_MCU(HWRESOURCE_CYT4BBXX)) && (SWP_USE_DUALM == STD_ON)) */

#if (HWRESOURCE_MCU(HWRESOURCE_CYT6BJXX) && (SWP_USE_DUALM == STD_OFF))
/**
  \brief  CYT6BJ Memory region tables. (Single Bank)

  Region  Description                   Start       End           Size[KB]  permission                attribute                 execute              srd     enable
--------  ----------------------------  ----------  ----------  ----------  ------------------------  ------------------------  -------------------  ------  ---------- 
       0  BACKGROUND_REGION             0x0         0xFFFFFFFF     4194304  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_STR_ORD_DEV      MPU_INST_ACCESS_DIS  0x00    MPU_ENABLE 
       1  CM7_SELF_ITCM_REGION          0x0         0x00003FFF          16  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_EN   0x00    MPU_ENABLE 
       2  CODE_FLASH_REGION_ADDR_0      0x10000000  0x107FFFFF        8192  MPU_ACCESS_P_PRIV_RO      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_EN   0x00    MPU_ENABLE 
       3  CODE_FLASH_REGION_ADDR_1      0x10800000  0x1082FFFF         192  MPU_ACCESS_P_PRIV_RO      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_EN   0xC0    MPU_ENABLE 
       4  WORK_FLASH_REGION_ADDR        0x14000000  0x1403FFFF         256  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_DIS  0x00    MPU_ENABLE 
       5  CODE_FLASH_1_REGION_ADDR_0    0x18000000  0x187FFFFF        8192  MPU_ACCESS_P_PRIV_RO      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_EN   0x00    MPU_ENABLE 
       6  CODE_FLASH_1_REGION_ADDR_1    0x18800000  0x1882FFFF         192  MPU_ACCESS_P_PRIV_RO      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_EN   0xC0    MPU_ENABLE 
       7  WORK_1_FLASH_1_REGION_ADDR_0  0x1C000000  0x1C03FFFF         256  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_DIS  0x00    MPU_ENABLE 
       8  CM7_SELF_DTCM_REGION_ADDR     0x20000000  0x20003FFF          16  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_DIS  0x00    MPU_ENABLE 
       9  SRAM_REGION_ADDR              0x28000000  0x281FFFFF        2048  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_EN   0x00    MPU_ENABLE 
       10 PERI_REGISTER_REGION_ADDR     0x40000000  0x43FFFFFF       65536  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_SHR_DEV          MPU_INST_ACCESS_DIS  0x00    MPU_ENABLE 
*/
static const uint32 EcuM_Rbar[CPU_MPU_MEMORY_COUNT] = {0x00000000UL, 0x00000000UL, 0x10000000UL, 0x10800000UL, 0x14000000UL, 0x18000000UL, 0x18800000UL, 0x1C000000UL, 0x20000000UL, 0x28000000UL, 0x40000000UL};
static const uint32 EcuM_Rasr[CPU_MPU_MEMORY_COUNT] = {0x1100003FUL, 0x0102001BUL, 0x0502002DUL, 0x0502C023UL, 0x11020023UL, 0x0502002DUL, 0x0502C023UL, 0x11020023UL, 0x1102001BUL, 0x01020029UL, 0x11010033UL};
#endif /* (HWRESOURCE_MCU(HWRESOURCE_CYT6BJXX) && (SWP_USE_DUALM == STD_OFF)) */

#if (HWRESOURCE_MCU(HWRESOURCE_CYT6BJXX) && (SWP_USE_DUALM == STD_ON))
/**
  \brief  CYT6BJ Memory region tables. (Dual Bank)

  Region  Description                   Start       End           Size[KB]  permission                attribute                 execute              srd     enable
--------  ----------------------------  ----------  ----------  ----------  ------------------------  ------------------------  -------------------  ------  ---------- 
       0  BACKGROUND_REGION             0x0         0xFFFFFFFF     4194304  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_STR_ORD_DEV      MPU_INST_ACCESS_DIS  0x00    MPU_ENABLE 
       1  CM7_SELF_ITCM_REGION          0x0         0x00003FFF          16  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_EN   0x00    MPU_ENABLE 
       2  CODE_FLASH_REGION_ADDR_0      0x10000000  0x103FFFFF        4096  MPU_ACCESS_P_PRIV_RO      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_EN   0x00    MPU_ENABLE 
       3  CODE_FLASH_REGION_ADDR_1      0x10800000  0x10417FFF          96  MPU_ACCESS_P_PRIV_RO      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_EN   0xC0    MPU_ENABLE 
       4  WORK_FLASH_REGION_ADDR        0x14000000  0x1403FFFF         256  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_DIS  0x00    MPU_ENABLE 
       5  CODE_FLASH_1_REGION_ADDR_0    0x18000000  0x183FFFFF        4096  MPU_ACCESS_P_PRIV_RO      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_EN   0x00    MPU_ENABLE 
       6  CODE_FLASH_1_REGION_ADDR_1    0x18400000  0x18417FFF          96  MPU_ACCESS_P_PRIV_RO      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_EN   0xC0    MPU_ENABLE 
       7  WORK_1_FLASH_1_REGION_ADDR_0  0x1C000000  0x1C03FFFF         256  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_DIS  0x00    MPU_ENABLE 
       8  CM7_SELF_DTCM_REGION_ADDR     0x20000000  0x20003FFF          16  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_DIS  0x00    MPU_ENABLE 
       9  SRAM_REGION_ADDR              0x28000000  0x281FFFFF        2048  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_NORM_MEM_WT      MPU_INST_ACCESS_EN   0x00    MPU_ENABLE 
       10 PERI_REGISTER_REGION_ADDR     0x40000000  0x43FFFFFF       65536  MPU_ACCESS_P_PRIV_RW      MPU_ATTR_SHR_DEV          MPU_INST_ACCESS_DIS  0x00    MPU_ENABLE 
*/
static const uint32 EcuM_Rbar[CPU_MPU_MEMORY_COUNT] = {0x00000000UL, 0x00000000UL, 0x10000000UL, 0x10400000UL, 0x14000000UL, 0x18000000UL, 0x18400000UL, 0x1C000000UL, 0x20000000UL, 0x28000000UL, 0x40000000UL};
static const uint32 EcuM_Rasr[CPU_MPU_MEMORY_COUNT] = {0x1100003FUL, 0x0102001BUL, 0x0502002BUL, 0x0502C021UL, 0x11020023UL, 0x0502002BUL, 0x0502C021UL, 0x11020023UL, 0x1102001BUL, 0x01020029UL, 0x11010033UL};
#endif /* (HWRESOURCE_MCU(HWRESOURCE_CYT6BJXX) && (SWP_USE_DUALM == STD_ON)) */

/**
  \brief Specifies access permission of the MPU region

  Macro                         AP[26:24]  Description
  ----------------------------  ---------  ------------------------------------------------------------
  MPU_ACCESS_P_NO_ACCESS        000        All accesses generate a permission fault
  MPU_ACCESS_P_PRIV_RW          001        Access from privileged software only
  MPU_ACCESS_P_PRIV_RW_USER_RO  010        Writes by unprivileged software generate a permission fault
  MPU_ACCESS_P_FULL_ACCESS      011        Full access
  MPU_ACCESS_P_PRIV_RO          101        Reads by privileged software only
  MPU_ACCESS_P_RO               110        Read only, by privileged or unprivileged software


  \brief Specifies attribute of the MPU region

  Macro                               TEX[21:19] C B S  Description
  ----------------------------------  ----------------  --------------------------------------------------------------------------
  MPU_ATTR_STR_ORD_DEV                000        0 0 0  Strongly-ordered, shareable
  MPU_ATTR_SHR_DEV                    000        0 1 0  Device, shareable
  MPU_ATTR_NORM_MEM_WT                000        1 0 0  Normal, Not shareable, Outer and inner write-through, No write allocate
  MPU_ATTR_NORM_SHR_MEM_WT            000        1 0 1  Normal, shareable,     Outer and inner write-through, No write allocate
  MPU_ATTR_NORM_MEM_WB                000        1 1 0  Normal, Not shareable, Outer and inner write-back,    No write allocate
  MPU_ATTR_NORM_SHR_MEM_WB            000        1 1 1  Normal, shareable,     Outer and inner write-back,    No write allocate
  MPU_ATTR_NORM_MEM_NC                001        0 0 0  Normal, Not shareable, Outer and inner non-cacheable
  MPU_ATTR_NORM_SHR_MEM_NC            001        0 0 1  Normal, shareable,     Outer and inner non-cacheable
  MPU_ATTR_NORM_MEM_WA                001        1 1 0  Normal, Not shareable, Outer and inner Write-Back, Write and read allocate
  MPU_ATTR_NORM_SHR_MEM_WA            001        1 1 1  Normal, shareable,     Outer and inner Write-Back, Write and read allocate
  MPU_ATTR_DEV                        002        0 0 0  Device, Not-shareable


  \brief Attribute for different policy for outer and inter cache

  Macro                               TEX[21:19] C B S  Description
  ----------------------------------  ----------------  ---------------------------------------------------------------------------------------------------------------------------------
  MPU_ATTR_NORM_MEM_IN_NC_OUT_NC      004        0 0 0  Normal, Not-shareable, inner policy: Non-cachealbe,                          outer policy: Non-cacheable
  MPU_ATTR_NORM_MEM_IN_WA_OUT_NC      004        0 1 0  Normal, Not-shareable, inner policy: Write back,    write and read-Allocate, outer policy: Non-cacheable
  MPU_ATTR_NORM_MEM_IN_WT_OUT_NC      004        1 0 0  Normal, Not-shareable, inner policy: Write through, no Write-Allocate,       outer policy: Non-cacheable
  MPU_ATTR_NORM_MEM_IN_WB_OUT_NC      004        1 1 0  Normal, Not-shareable, inner policy: Write back,    no Write-Allocate,       outer policy: Non-cacheable
  MPU_ATTR_NORM_SHR_MEM_IN_NC_OUT_NC  004        0 0 1  Normal, shareable,     inner policy: Non-cachealbe,                          outer policy: Non-cacheable
  MPU_ATTR_NORM_SHR_MEM_IN_WA_OUT_NC  004        0 1 1  Normal, shareable,     inner policy: Write back,    write and read-Allocate, outer policy: Non-cacheable
  MPU_ATTR_NORM_SHR_MEM_IN_WT_OUT_NC  004        1 0 1  Normal, shareable,     inner policy: Write through, no Write-Allocate,       outer policy: Non-cacheable
  MPU_ATTR_NORM_SHR_MEM_IN_WB_OUT_NC  004        1 1 1  Normal, shareable,     inner policy: Write back,    no Write-Allocate,       outer policy: Non-cacheable
  MPU_ATTR_NORM_MEM_IN_NC_OUT_WA      005        0 0 0  Normal, Not-shareable, inner policy: Non-cachealbe,                          outer policy: Write back,    write and read-Allocate
  MPU_ATTR_NORM_MEM_IN_WA_OUT_WA      005        0 1 0  Normal, Not-shareable, inner policy: Write back,    write and read-Allocate, outer policy: Write back,    write and read-Allocate
  MPU_ATTR_NORM_MEM_IN_WT_OUT_WA      005        1 0 0  Normal, Not-shareable, inner policy: Write through, no Write-Allocate,       outer policy: Write back,    write and read-Allocate
  MPU_ATTR_NORM_MEM_IN_WB_OUT_WA      005        1 1 0  Normal, Not-shareable, inner policy: Write back,    no Write-Allocate,       outer policy: Write back,    write and read-Allocate
  MPU_ATTR_NORM_SHR_MEM_IN_NC_OUT_WA  005        0 0 1  Normal, shareable,     inner policy: Non-cachealbe,                          outer policy: Write back,    write and read-Allocate
  MPU_ATTR_NORM_SHR_MEM_IN_WA_OUT_WA  005        0 1 1  Normal, shareable,     inner policy: Write back,    write and read-Allocate, outer policy: Write back,    write and read-Allocate
  MPU_ATTR_NORM_SHR_MEM_IN_WT_OUT_WA  005        1 0 1  Normal, shareable,     inner policy: Write through, no Write-Allocate,       outer policy: Write back,    write and read-Allocate
  MPU_ATTR_NORM_SHR_MEM_IN_WB_OUT_WA  005        1 1 1  Normal, shareable,     inner policy: Write back,    no Write-Allocate,       outer policy: Write back,    write and read-Allocate
  MPU_ATTR_NORM_MEM_IN_NC_OUT_WT      006        0 0 0  Normal, Not-shareable, inner policy: Non-cachealbe,                          outer policy: Write through, no Write-Allocate
  MPU_ATTR_NORM_MEM_IN_WA_OUT_WT      006        0 1 0  Normal, Not-shareable, inner policy: Write back,    write and read-Allocate, outer policy: Write through, no Write-Allocate
  MPU_ATTR_NORM_MEM_IN_WT_OUT_WT      006        1 0 0  Normal, Not-shareable, inner policy: Write through, no Write-Allocate,       outer policy: Write through, no Write-Allocate
  MPU_ATTR_NORM_MEM_IN_WB_OUT_WT      006        1 1 0  Normal, Not-shareable, inner policy: Write back,    no Write-Allocate,       outer policy: Write through, no Write-Allocate
  MPU_ATTR_NORM_SHR_MEM_IN_NC_OUT_WT  006        0 0 1  Normal, shareable,     inner policy: Non-cachealbe,                          outer policy: Write through, no Write-Allocate
  MPU_ATTR_NORM_SHR_MEM_IN_WA_OUT_WT  006        0 1 1  Normal, shareable,     inner policy: Write back,    write and read-Allocate, outer policy: Write through, no Write-Allocate
  MPU_ATTR_NORM_SHR_MEM_IN_WT_OUT_WT  006        1 0 1  Normal, shareable,     inner policy: Write through, no Write-Allocate,       outer policy: Write through, no Write-Allocate
  MPU_ATTR_NORM_SHR_MEM_IN_WB_OUT_WT  006        1 1 1  Normal, shareable,     inner policy: Write back,    no Write-Allocate,       outer policy: Write through, no Write-Allocate
  MPU_ATTR_NORM_MEM_IN_NC_OUT_WB      007        0 0 0  Normal, Not-shareable, inner policy: Non-cachealbe,                          outer policy: Write back,    no Write-Allocate
  MPU_ATTR_NORM_MEM_IN_WA_OUT_WB      007        0 1 0  Normal, Not-shareable, inner policy: Write back,    write and read-Allocate, outer policy: Write back,    no Write-Allocate
  MPU_ATTR_NORM_MEM_IN_WT_OUT_WB      007        1 0 0  Normal, Not-shareable, inner policy: Write through, no Write-Allocate,       outer policy: Write back,    no Write-Allocate
  MPU_ATTR_NORM_MEM_IN_WB_OUT_WB      007        1 1 0  Normal, Not-shareable, inner policy: Write back,    no Write-Allocate,       outer policy: Write back,    no Write-Allocate
  MPU_ATTR_NORM_SHR_MEM_IN_NC_OUT_WB  007        0 0 1  Normal, shareable,     inner policy: Non-cachealbe,                          outer policy: Write back,    no Write-Allocate
  MPU_ATTR_NORM_SHR_MEM_IN_WA_OUT_WB  007        0 1 1  Normal, shareable,     inner policy: Write back,    write and read-Allocate  outer policy: Write back,    no Write-Allocate
  MPU_ATTR_NORM_SHR_MEM_IN_WT_OUT_WB  007        1 0 1  Normal, shareable,     inner policy: Write through, no Write-Allocate,       outer policy: Write back,    no Write-Allocate
  MPU_ATTR_NORM_SHR_MEM_IN_WB_OUT_WB  007        1 1 1  Normal, shareable,     inner policy: Write back,    no Write-Allocate,       outer policy: Write back,    no Write-Allocate


  \brief Specifies enable/disable of instruction access of the MPU region

  Macro                XN   Description
  -------------------  ---  -----------------------------
  MPU_INST_ACCESS_EN   0    Instruction fetches enabled
  MPU_INST_ACCESS_DIS  1    Instruction fetches disabled


  \brief Specifies enable/disable of the MPU region

  Macro        ENABLE  Description
  -----------  ------  ------------
  MPU_DISABLE  0       Disable
  MPU_ENABLE   1       Enable

*/

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#define ECUM_START_SEC_CALLOUT_CODE
#include "MemMap.h"

/*******************************************************************************
** Function Name        : EcuM_AL_DriverInitZero                              **
**                                                                            **
** Service ID           : 0x31                                                **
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
**                          EcuM_Gen_AL_DriverInitZero                        **
*******************************************************************************/
FUNC(void, ECUM_CALLOUT_CODE) EcuM_AL_DriverInitZero(void)
{
  #if (ECUM_DRIVER_INIT_ZERO == STD_ON)
  EcuM_Gen_AL_DriverInitZero();
  #endif
} /* End EcuM_AL_DriverInitZero() */

/*******************************************************************************
** Function Name        : EcuM_AL_DriverInitOne                               **
**                                                                            **
** Service ID           : 0x33                                                **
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
**                          EcuM_Gen_AL_DriverInitOne                         **
*******************************************************************************/
FUNC(void, ECUM_CALLOUT_CODE) EcuM_AL_DriverInitOne(void)
{
  #if (ECUM_DRIVER_INIT_ONE == STD_ON)
  EcuM_Gen_AL_DriverInitOne();
  #endif
} /* End EcuM_AL_DriverInitOne() */

/*******************************************************************************
** Function Name        : EcuM_AL_DriverRestart                               **
**                                                                            **
** Service ID           : 0x45                                                **
**                                                                            **
** Description          : This callout shall provide driver initialization    **
**                        and other hardware-related startup activities in    **
**                        the wakeup case.                                    **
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
**                          EcuM_Gen_AL_DriverRestart                         **
*******************************************************************************/
/* polyspace +2 CWE:1071 [Justified:Low] "It depends on user configuration" */
FUNC(void, ECUM_CALLOUT_CODE) EcuM_AL_DriverRestart(void)
{
  #if (ECUM_DRIVER_RESTART == STD_ON)
  EcuM_Gen_AL_DriverRestart();
  #endif
} /* End EcuM_AL_DriverRestart() */

/*******************************************************************************
** Function Name        : EcuM_OnGoOffOne                                     **
**                                                                            **
** Service ID           : 0x3C                                                **
**                                                                            **
** Description          : This call allows the system designer to notify that **
**                        the GO OFF I state is about to be entered.          **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Non-Reentrant                                       **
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
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_State                                        **
**                        Function(s) invoked    :                            **
**                          GetCoreID, BswM_EcuM_CurrentState,                **
**                          EcuM_Gen_AL_DriverDeInitCoreWise_PostOs           **
*******************************************************************************/
FUNC(void, ECUM_CALLOUT_CODE) EcuM_OnGoOffOne(void)
{
  #if (ECUM_MULTI_CORE_SUPPORT == STD_ON)
  CoreIdType coreId;
  coreId = GetCoreID();

  #if (ECUM_DRIVER_DEINIT_CORE_WISE_POST_OS == STD_ON)
  /* Driver De-Initialize modules per cores */
  EcuM_Gen_AL_DriverDeInitCoreWise_PostOs(coreId);
  #endif

  /* Set state to ECUM_STATE_GO_OFF_ONE if core is master*/
  if (OS_CORE_ID_MASTER == coreId)
  {
    /* Switch EcuM state to GO OFF ONE */
    EcuM_State = ECUM_STATE_GO_OFF_ONE;

    /* Indicate state change to BswM */
    BswM_EcuM_CurrentState(EcuM_State);
  }
  
  #else
  /* Switch EcuM state to GO OFF ONE */
  EcuM_State = ECUM_STATE_GO_OFF_ONE;

  /* Indicate state change to BswM */
  BswM_EcuM_CurrentState(EcuM_State);
  #endif /* (ECUM_MULTI_CORE_SUPPORT == STD_ON) */
} /* End EcuM_OnGoOffOne() */

/*******************************************************************************
** Function Name        : EcuM_OnGoOffTwo                                     **
**                                                                            **
** Service ID           : 0x3D                                                **
**                                                                            **
** Description          : This call allows the system designer to notify that **
**                        the GO OFF II state is about to be entered.         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Non-Reentrant                                       **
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
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_State                                        **
**                        Function(s) invoked    :                            **
**                          GetCoreID, EcuM_Gen_AL_DriverDeInitCoreWise_OffOs **
*******************************************************************************/
FUNC(void, ECUM_CALLOUT_CODE) EcuM_OnGoOffTwo(void)
{
  #if (ECUM_MULTI_CORE_SUPPORT == STD_ON)
  CoreIdType coreId;
  coreId = GetCoreID();

  #if (ECUM_DRIVER_DEINIT_CORE_WISE_OFF_OS == STD_ON)
  /* Driver De-Initialize modules per cores */
  EcuM_Gen_AL_DriverDeInitCoreWise_OffOs(coreId);
  #endif

  /* Set state to ECUM_STATE_GO_OFF_TWO if core is master*/
  if (OS_CORE_ID_MASTER == coreId)
  {
    /* Sitch EcuM State to GO OFF TWO */
    EcuM_State = ECUM_STATE_GO_OFF_TWO;
  }
  
  #else
  /* Switch EcuM state to GO OFF TWO */
  EcuM_State = ECUM_STATE_GO_OFF_TWO;
  #endif /* (ECUM_MULTI_CORE_SUPPORT == STD_ON) */
} /* End EcuM_OnGoOffTwo() */

/*******************************************************************************
** Function Name        : EcuM_AL_SwitchOff                                   **
**                                                                            **
** Service ID           : 0x3E                                                **
**                                                                            **
** Description          : This callout shall take the code for shutting off   **
**                        the power supply of the ECU. If the ECU cannot      **
**                        unpower itself, a reset may be an adequate reaction.**
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Non-Reentrant                                       **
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
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_State                                        **
**                        Function(s) invoked    :                            **
*******************************************************************************/
FUNC(void, ECUM_CALLOUT_CODE) EcuM_AL_SwitchOff(void)
{
  /* Switch EcuM state to OFF */
  EcuM_State = ECUM_STATE_OFF;
} /* End EcuM_AL_SwitchOff() */

/*******************************************************************************
** Function Name        : EcuM_AL_Reset                                       **
**                                                                            **
** Service ID           : 0x4C                                                **
**                                                                            **
** Description          : This callout shall take the code for resetting      **
**                        the ECU.                                            **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : reset                                               **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_State                                        **
**                        Function(s) invoked    :                            **
**                          Mcu_PerformReset, WdgM_PerformReset               **
*******************************************************************************/
FUNC(void, ECUM_CALLOUT_CODE) EcuM_AL_Reset(EcuM_ResetType reset)
{
  /* Switch EcuM state to RESET */
  EcuM_State = ECUM_STATE_RESET;

  switch(reset)
  {
    case ECUM_RESET_MCU:
      Mcu_PerformReset();
      break;

    case ECUM_RESET_WDG:
      /* Indicate reset WdgM module */
      WdgM_PerformReset();
      break;

    case ECUM_RESET_HARD:
      /*
       * The mobilgene OTA needs to perform a Functional Reset.
       * If a Destructive Reset is required, review and refer to the following pseudo code.
       * 
       * @ if (When the user needs to do Destructive Reset)
       * @ {
       * @   UserFunc_Destructive_Reset();
       * @   break;
       * @ }
      */
     
    case ECUM_RESET_SOFT:
      Mcu_PerformReset();
      break;

    default:
      /*
       * Seperate ECUM_INVALID_SHUTDOWN from switch function
       * for memory efficiency, since ECUM_INVALID_SHUTDOWN is 0xff
       */ 
      if (reset == ECUM_INVALID_SHUTDOWN)
      {
        Mcu_PerformReset();
      }
      /* Do nothing */
      break;
  }
} /* End EcuM_AL_Reset() */

/*******************************************************************************
** Function Name        : EcuM_EnableWakeupSources                            **
**                                                                            **
** Service ID           : 0x3F                                                **
**                                                                            **
** Description          : The ECU Manager Module calls EcuM_EnableWakeupSource**
**                        to allow the system designer to notify wakeup       **
**                        sources defined in the wakeupSource bitfield that   **
**                        SLEEP will be entered and to adjust their source    **
**                        accordingly.                                        **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Non-Reentrant                                       **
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
** Remarks              : Global Variable(s)     :                            **
**                        Function(s) invoked    :                            **
**                          EcuM_IsMasterCore, EcuM_Gen_EnableWakeupSources,  **
**                          DataLog_SetSleepOKLog,                            **
**                          EcuM_H2LTransition_Callout_Swp,                   **
**                          EcuM_H2LTransition_Callout_App                    **
*******************************************************************************/
FUNC(void, ECUM_CODE) EcuM_EnableWakeupSources(
  EcuM_WakeupSourceType wakeupSource)
{
  boolean isMasterCore;

  /* Check current core is master core */
  isMasterCore = EcuM_IsMasterCore();

  if (TRUE == isMasterCore)
  {
    /* execute enable wakeup resource */
    EcuM_Gen_EnableWakeupSources(wakeupSource);

    #if (SWP_USE_DATALOG == STD_ON)
    DataLog_SetSleepOKLog();
    #endif
  }

  #if (ECUM_LP_CALLOUT_ENABLED == STD_ON)
  /* Callout For Platform */
  EcuM_H2LTransition_Callout_Swp();

  /* Callout For User */
  EcuM_H2LTransition_Callout_App();
  #endif
} /* End EcuM_EnableWakeupSources() */

/*******************************************************************************
** Function Name        : EcuM_DisableWakeupSources                           **
**                                                                            **
** Service ID           : 0x44                                                **
**                                                                            **
** Description          : The ECU Manager Module calls                        **
**                        EcuM_DisableWakeupSources to set the                **
**                        wakeup source(s) defined in the wakeupSource        **
**                        bitfield so that they are not able to wake          **
**                        the ECU up.                                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Non-Reentrant                                       **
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
** Remarks              : Global Variable(s)     :                            **
**                        Function(s) invoked    :                            **
**                          EcuM_IsMasterCore, EcuM_Gen_DisableWakeupSources, **
**                          DataLog_SetWakeupEventLog,                        **
**                          EcuM_L2HTransition_Callout_Swp,                   **
**                          EcuM_L2HTransition_Callout_App                    **
*******************************************************************************/
FUNC(void, ECUM_CODE) EcuM_DisableWakeupSources(
  EcuM_WakeupSourceType wakeupSource)
{
  boolean isMasterCore;

  /* Check current core is master core */
  isMasterCore = EcuM_IsMasterCore();

  if (TRUE == isMasterCore)
  {
    /* Execute disable wakeup source */
    EcuM_Gen_DisableWakeupSources(wakeupSource);

    #if (SWP_USE_DATALOG == STD_ON)
    DataLog_SetWakeupEventLog();
    #endif
  }

  #if (ECUM_LP_CALLOUT_ENABLED == STD_ON)
  /* Callout For Platform */
  EcuM_L2HTransition_Callout_Swp();

  /* Callout For User */
  EcuM_L2HTransition_Callout_App();
  #endif
} /* End EcuM_DisableWakeupSources() */

/*******************************************************************************
** Function Name        : EcuM_CheckWakeup                                    **
**                                                                            **
** Service ID           : 0x42                                                **
**                                                                            **
** Description          : This callout is called by the EcuM to poll a wakeup **
**                        source. It shall also be called by the ISR of a     **
**                        wakeup source to set up the PLL and check other     **
**                        wakeup sources that may be connected to the same    **
**                        interrupt.                                          **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Non-Reentrant                                       **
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
** Remarks              : Global Variable(s)     :                            **
**                        Function(s) invoked    :                            **
**                          Gpt_CheckWakeup, EcuM_Gen_CheckWakeup             **
*******************************************************************************/
FUNC(void, ECUM_CALLOUT_CODE) EcuM_CheckWakeup(
  EcuM_WakeupSourceType wakeupSource)
{
  #if (ECUM_ALARM_CLOCK_PRESENT == STD_ON)
  if (ECUM_ZERO != (wakeupSource & ECUM_ALARM_WAKEUP_SOURCE_ID))
  {
    SchM_Enter_EcuM_ALARM_TIME_PROTECTION();

    /* Check wakeup source ID in Gpt */
    Gpt_CheckWakeup(ECUM_ALARM_WAKEUP_SOURCE_ID);

    SchM_Exit_EcuM_ALARM_TIME_PROTECTION();
  }
  else
  #endif
  {
    /* check EcuM wakeup of request source */
    EcuM_Gen_CheckWakeup(wakeupSource);
  }
} /* End EcuM_CheckWakeup() */

/*******************************************************************************
** Function Name        : EcuM_StartWakeupSources                             **
**                                                                            **
** Service ID           : 0x46                                                **
**                                                                            **
** Description          : The callout shall start the given wakeup source(s)  **
**                        so that they are ready to perform wakeup validation.**
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Non-Reentrant                                       **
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
** Remarks              : Global Variable(s)     :                            **
**                        Function(s) invoked    :                            **
*******************************************************************************/
FUNC(void, ECUM_CALLOUT_CODE) EcuM_StartWakeupSources(
  EcuM_WakeupSourceType wakeupSource)
{
  /* Callout shall be filled by the system designer */
  ECUM_UNUSED(wakeupSource);
} /* End EcuM_StartWakeupSources() */

/*******************************************************************************
** Function Name        : EcuM_StopWakeupSources                              **
**                                                                            **
** Service ID           : 0x48                                                **
**                                                                            **
** Description          : The callout shall stop the given wakeup source(s)   **
**                        after unsuccessful wakeup validation.               **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Non-Reentrant                                       **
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
** Remarks              : Global Variable(s)     :                            **
**                        Function(s) invoked    :                            **
*******************************************************************************/
FUNC(void, ECUM_CALLOUT_CODE) EcuM_StopWakeupSources(
  EcuM_WakeupSourceType wakeupSource)
{
  /* Callout shall be filled by the system designer */
  ECUM_UNUSED(wakeupSource);
} /* End EcuM_StopWakeupSources() */

/*******************************************************************************
** Function Name        : EcuM_CheckValidation                                **
**                                                                            **
** Service ID           : 0x47                                                **
**                                                                            **
** Description          : This callout is called by the EcuM to validate a    **
**                        wakeup source. If a valid wakeup has been detected, **
**                        it shall be reported to EcuM via                    **
**                        EcuM_ValidateWakeupEvent().                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Non-Reentrant                                       **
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
** Remarks              : Global Variable(s)     :                            **
**                        Function(s) invoked    :                            **
*******************************************************************************/
FUNC(void, ECUM_CALLOUT_CODE) EcuM_CheckValidation(
  EcuM_WakeupSourceType wakeupSource)
{
  /* Callout shall be filled by the system designer */
  ECUM_UNUSED(wakeupSource);
} /* End EcuM_CheckValidation() */

/*******************************************************************************
** Function Name        : EcuM_GenerateRamHash                                **
**                                                                            **
** Service ID           : 0x40                                                **
**                                                                            **
** Description          : See EcuM_CheckRamHash.                              **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Non-Reentrant                                       **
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
** Remarks              : Global Variable(s)     :                            **
**                        Function(s) invoked    :                            **
*******************************************************************************/
/* polyspace +2 CWE:1071 [Justified:Low] "Callout shall be filled by the system designer" */
FUNC(void, ECUM_CALLOUT_CODE) EcuM_GenerateRamHash(void)
{
  /* Callout shall be filled by the system designer */
} /* End EcuM_GenerateRamHash() */

/*******************************************************************************
** Function Name        : EcuM_SleepActivity                                  **
**                                                                            **
** Service ID           : 0x41                                                **
**                                                                            **
** Description          : This callout is invoked periodically in all reduced **
**                        clock sleep modes. It is explicitly allowed to poll **
**                        wakeup sources from this callout and to call wakeup **
**                        notification functions to indicate the end of the   **
**                        sleep state to the ECU State Manager.               **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Non-Reentrant                                       **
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
** Remarks              : Global Variable(s)     :                            **
**                        Function(s) invoked    :                            **
*******************************************************************************/
/* polyspace +2 CWE:1071 [Justified:Low] "Callout shall be filled by the system designer" */
FUNC(void, ECUM_CALLOUT_CODE) EcuM_SleepActivity(void)
{
  /* Callout shall be filled by the system designer */
} /* End EcuM_SleepActivity() */

/*******************************************************************************
** Function Name        : EcuM_CheckRamHash                                   **
**                                                                            **
** Service ID           : 0x43                                                **
**                                                                            **
** Description          : This callout is intended to provide a RAM integrity **
**                        test.                                               **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : uint8 - 0: RAM integrity test failed                **
**                              - else: RAM integrity test passed             **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Function(s) invoked    :                            **
*******************************************************************************/
FUNC(uint8, ECUM_CALLOUT_CODE) EcuM_CheckRamHash(void)
{
  return (1);
} /* End EcuM_CheckRamHash() */

/*******************************************************************************
** Function Name        : EcuM_DeterminePbConfiguration                       **
**                                                                            **
** Service ID           : 0x32                                                **
**                                                                            **
** Description          : This callout should evaluate some condition,        **
**                        like port pin or NVRAM value, to determine which    **
**                        post-build configuration shall be used in the       **
**                        remainder of the startup process. It shall load     **
**                        this configuration data into a piece of memory that **
**                        is accessible by all BSW modules and shall return a **
**                        pointer to the EcuM post-build configuration as a   **
**                        base for all BSW module post-build configurations.  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : EcuM_ConfigType*                                    **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_Config_<PredefinedVariant.shortName>         **
**                        Function(s) invoked    :                            **
*******************************************************************************/
/* polyspace +1 MISRA-C3:20.7 [Justified:Low] "Macro defined by compiler configuration, Parentheses is not needed" */
FUNC(P2CONST(EcuM_ConfigType, ECUM_CONST, ECUM_CONST), ECUM_CALLOUT_CODE)
  EcuM_DeterminePbConfiguration(void)
{
  P2CONST(EcuM_ConfigType, ECUM_CONST, ECUM_CONST) ptrConfigPtr;

  /* 
   * The return value is updated only for compilation purpose.
   * Valid address of EcuM_Config structure needs to be provided here.
   * - Name of EcuM_Config structure: EcuM_Config_<PredefinedVariant.shortName>
   *   A list of 'PredefinedVariant.shortName' can be found in
   *   'EcuC/EcucPostBuildVariants' in the Ecud_EcuC.arxml file
   */
  ptrConfigPtr = &EcuM_Config_Variant_FL;

  return (ptrConfigPtr);
} /* End EcuM_DeterminePbConfiguration() */

/*******************************************************************************
** Function Name        : EcuM_ErrorHook                                      **
**                                                                            **
** Service ID           : 0x30                                                **
**                                                                            **
** Description          : In unrecoverable error situations, the ECU State    **
**                        Manager will call this callout. It is up the        **
**                        system integrator to react accordingly              **
**                        (reset, halt, restart, safe state etc. )            **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : reason                                              **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Function(s) invoked    :                            **
*******************************************************************************/
FUNC(void, ECUM_CALLOUT_CODE) EcuM_ErrorHook(uint16 reason)
{
  /* Callout shall be filled by the system designer */
  ECUM_UNUSED(reason);
} /* End EcuM_ErrorHook() */

/*******************************************************************************
** Function Name        : EcuM_SetMode                                        **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : This callout shall provide set MCU mode             **
**                        for sleep sequence.                                 **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : McuMode                                             **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          ECUM_SCB                                          **
**                        Function(s) invoked    :                            **
**                          EcuM_IsMasterCore, EnableAllInterrupts,           **
**                          Mcu_SetMode, DisableAllInterrupts                 **
*******************************************************************************/
FUNC(void, ECUM_CALLOUT_CODE) EcuM_SetMode(Mcu_ModeType McuMode)
{
  #if (ECUM_MULTI_CORE_SUPPORT == STD_ON)
  boolean isMasterCore;
  
  /* System Control Block ECUM_SCB base pointer */
  /* polyspace +1 MISRA-C3:11.4 [Not a defect:Low] "Conversion is needed for implementation" */
  volatile ECUM_SCB_Type *ECUM_SCB = ((ECUM_SCB_Type*)ECUM_SCB_BASE);

  isMasterCore = EcuM_IsMasterCore();
  #endif

  /*
   * Disable Interrupts(instruction is equivalent to writing a 1 into PRIMASK)
   * It should be located before EnableAllInterrupts()
   */
  __CPS(__CPS_DISABLE, __CPS_I, __CPS_DEFAULT);
  EnableAllInterrupts();

  #if (ECUM_MULTI_CORE_SUPPORT == STD_ON)
  if (TRUE == isMasterCore)
  {
    /* Master Core: Enter Low Power Mode */
    Mcu_SetMode(McuMode);
  }
  else
  {
    /* Sub Core: Enter Low Power Mode */
    ECUM_SCB->ECUM_SCR |= ECUM_SCB_SCR_SLEEPDEEP_Msk;
    __WFI();
  }
  #else
  /* Master Core: Enter Low Power Mode */
  Mcu_SetMode(McuMode);
  #endif

  /* 
   * Enable Interrupts(instruction is equivalent to writing a 0 into PRIMASK)
   * It should be located before Icu_SetMode(), because ICU ISR should be
   * executed before peripheral flag cleared by Icu_SetMode()
   */
  __CPS(__CPS_ENABLE, __CPS_I, __CPS_DEFAULT);
  __ISB();
  DisableAllInterrupts();
} /* End EcuM_SetMode() */

#if (HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX) || \
     HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX) || \
     HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX))
/*******************************************************************************
** Function Name        : EcuM_Enable_Pcache                                  **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : Enable PCache of each cores                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Non-Reentrant                                       **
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
** Remarks              : Global Variable(s)     :                            **
**                        Function(s) invoked    :                            **
*******************************************************************************/
static FUNC(void, ECUM_CALLOUT_CODE) EcuM_Enable_Pcache(void)
{
  /* System Control Block ECUM_SCB base pointer */
  /* polyspace +1 MISRA-C3:11.4 [Not a defect:Low] "Conversion is needed for implementation" */
  volatile ECUM_SCB_Type *ECUM_SCB = ((ECUM_SCB_Type*)ECUM_SCB_BASE);

  /* Enable I-Cache */
  __DSB();
  __ISB();
  ECUM_SCB->ECUM_ICIALLU = 0UL;                       /* invalidate I-Cache */
  __DSB();
  __ISB();
  ECUM_SCB->ECUM_CCR |= (uint32)ECUM_SCB_CCR_IC_Msk;  /* enable I-Cache */
  __DSB();
  __ISB();

  /* Disable D-Cache */
  /* D-Cache is already disabled as default */
} /* End EcuM_Enable_Pcache() */

#if (OS_FPU_SUPPORT == STD_ON)
/*******************************************************************************
** Function Name        : EcuM_Enable_FPU                                     **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : Enable FPU for floating-point calculation           **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Non-Reentrant                                       **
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
** Remarks              : Global Variable(s)     :                            **
**                        Function(s) invoked    :                            **
*******************************************************************************/
static FUNC(void, ECUM_CALLOUT_CODE) EcuM_Enable_FPU(void)
{
  OS_SCB_CPACR.B.CP10 = OS_SCB_CPACR_CP10_FULL_ACCESS;
  OS_SCB_CPACR.B.CP11 = OS_SCB_CPACR_CP11_FULL_ACCESS;

  OS_FPU_FPCCR.B.LSPEN = OS_FPU_FPCCR_LSPEN_DISABLE;
  OS_FPU_FPCCR.B.ASPEN = OS_FPU_FPCCR_ASPEN_DISABLE;

  __DSB();
  __ISB();
} /* End EcuM_Enable_FPU() */
#endif /* (OS_FPU_SUPPORT == STD_ON) */

/*******************************************************************************
** Function Name        : EcuM_Enable_MPU                                     **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : Enable MPU of each cores                            **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Non-Reentrant                                       **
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
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_Rbar, EcuM_Rasr                              **
**                        Function(s) invoked    :                            **
*******************************************************************************/
static FUNC(void, ECUM_CALLOUT_CODE) EcuM_Enable_MPU(void)
{
  uint8 EcuM_LddRegionNum;

  /* Peripheral ECUM_MPU base pointer */
  /* polyspace +1 MISRA-C3:11.4 [Not a defect:Low] "Conversion is needed for implementation" */
  volatile ECUM_MPU_Type *ECUM_MPU = ((ECUM_MPU_Type*)ECUM_MPU_BASE);

  __DMB();

  /* Set default memory regions */
  for (EcuM_LddRegionNum = ECUM_ZERO; EcuM_LddRegionNum < CPU_MPU_MEMORY_COUNT; EcuM_LddRegionNum++)
  {
    ECUM_MPU->ECUM_RNR = EcuM_LddRegionNum;
    ECUM_MPU->ECUM_RBAR = EcuM_Rbar[EcuM_LddRegionNum];
    ECUM_MPU->ECUM_RASR = EcuM_Rasr[EcuM_LddRegionNum];
  }

  /* Enable MPU */
  ECUM_MPU->ECUM_CTRL |= ECUM_MPU_CTRL_ENABLE_MASK;
  __DSB();
  __ISB();
} /* End EcuM_Enable_MPU() */
#endif /* End of (HWRESOURCE_FAMILY(HWRESOURCE_CYTXXXX)) */

/*******************************************************************************
** Function Name        : EcuM_Enable_Dma                                     **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : Enable Dma for Fls                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Non-Reentrant                                       **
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
** Remarks              : Global Variable(s)     :                            **
**                        Function(s) invoked    :                            **
*******************************************************************************/
static FUNC(void, ECUM_CALLOUT_CODE) EcuM_Enable_Dma(void)
{
  /* polyspace +1 MISRA-C3:11.4 [Not a defect:Low] "Conversion is needed for implementation" */
  volatile uint32 *dmactl = ((uint32*)ECUM_DMACTL);

  *dmactl |= 0x80000000U;
}

/*******************************************************************************
** Function Name        : EcuM_PreInit                                        **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : Callout used for before EcuM Init                   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Non-Reentrant                                       **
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
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_ResetReason                                  **
**                        Function(s) invoked    :                            **
**                          EcuM_IsMasterCore, EcuM_Enable_Pcache,            **
**                          EcuM_Enable_FPU, EcuM_Enable_MPU, EcuM_Enable_Dma **
*******************************************************************************/
FUNC(void, ECUM_CALLOUT_CODE) EcuM_PreInit(void)
{
  boolean isMasterCore;

  /* Check current core is master core */
  isMasterCore = EcuM_IsMasterCore();

  if (TRUE == isMasterCore)
  {
    /* Set default reset reason */
    EcuM_ResetReason = MCU_POWER_ON_RESET;
  }

  #if (HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX) || \
      HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX) || \
      HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX))
  /* Enable Pcache */
  EcuM_Enable_Pcache();

  #if (OS_FPU_SUPPORT == STD_ON)
  /* Enable FPU */
  EcuM_Enable_FPU();
  #endif

  /* Enable MPU */
  EcuM_Enable_MPU();
  #endif

  /* Enable DMA */
  EcuM_Enable_Dma();
} /* End EcuM_PreInit() */

/*******************************************************************************
** Function Name        : EcuM_PostInit                                       **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : Callout used for after Mcal Init                    **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Non-Reentrant                                       **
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
** Remarks              : Global Variable(s)     :                            **
**                        Function(s) invoked    :                            **
*******************************************************************************/
/* polyspace +2 CWE:1071 [Justified:Low] "Callout shall be filled by the system designer" */
FUNC(void, ECUM_CALLOUT_CODE) EcuM_PostInit(void)
{
  /* Callout shall be filled by the system designer */
} /* End EcuM_PostInit() */

/*******************************************************************************
** Function Name        : EcuM_PreSleep                                       **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : Pre Callout for Go Halt Sequence                    **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Reentrant                                           **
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
** Remarks              : Global Variable(s)     :                            **
**                        Function(s) invoked    :                            **
**                          EcuM_ClearWakeupEvent                             **
*******************************************************************************/
FUNC(void, ECUM_CALLOUT_CODE) EcuM_PreSleep(void)
{
  /* Clear All Wakeup Sources */
  EcuM_ClearWakeupEvent(ECUM_WKSOURCE_ALL_SOURCES);
} /* End EcuM_PreSleep() */

/*******************************************************************************
** Function Name        : EcuM_PostSleep                                      **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : Post Callout for Go Halt Sequence                   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Reentrant                                           **
**                                                                            **
** Input Parameters     : GoHaltResult                                        **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Function(s) invoked    :                            **
**                          BswM_EcuM_CurrentState                            **
*******************************************************************************/
FUNC(void, ECUM_CALLOUT_CODE) EcuM_PostSleep(Std_ReturnType GoHaltResult)
{
  /* Set wakeup validation state */
  BswM_EcuM_CurrentState(ECUM_STATE_WAKEUP_VALIDATION);

  ECUM_UNUSED(GoHaltResult);
} /* End EcuM_PostSleep() */

/*******************************************************************************
** Function Name        : EcuM_RequestSleep                                   **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : Integration Code For Request Sleep using Release    **
**                        Run API                                             **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Reentrant                                           **
**                                                                            **
** Input Parameters     : user                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : sleepCondition                                      **
**                                                                            **
** Return parameter     : Std_ReturnType (E_OK or E_NOT_OK)                   **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_FlexUsers, EcuM_ptrEcuMConfigPtr             **
**                        Function(s) invoked    :                            **
**                          GetCoreID, DataLog_SetSleepConditionLog,          **
**                          DataLog_GetSleepConditionLog,                     **
**                          EcuM_SelectShutdownTarget, EcuM_ReleaseRUN        **
*******************************************************************************/
FUNC(Std_ReturnType, ECUM_CALLOUT_CODE) EcuM_RequestSleep(
  EcuM_UserType user, P2VAR(uint32, AUTOMATIC, ECUM_APPL_DATA) sleepCondition)
{
  Std_ReturnType stdRetVal;

  if (NULL_PTR != sleepCondition)
  {
    uint8 index;

    #if (ECUM_MULTI_CORE_SUPPORT == STD_ON)
    CoreIdType coreId;
    coreId = GetCoreID();
    #endif

    #if (SWP_USE_DATALOG == STD_ON)
    /* Update sleep conditions */
    DataLog_SetSleepConditionLog();
    #endif

    for (index = ECUM_ZERO; index < ECUM_NO_OF_USERS; index++)
    {
      #if (ECUM_MULTI_CORE_SUPPORT == STD_ON)
      /* Check is the request user valid or not */
      if ((EcuM_FlexUsers[index].User == user) && (EcuM_FlexUsers[index].CoreId == coreId))
      #else
      if (EcuM_FlexUsers[index].User == user)
      #endif
      {
        #if (SWP_USE_DATALOG == STD_ON)
        /* Get current sleep condition */
        *sleepCondition = DataLog_GetSleepConditionLog();

        /* Check sleep conditions are prepared */
        if ((uint32)ECUM_ZERO != *sleepCondition)
        {
          /* If sleep conditions are not prepared, return E_NOT_OK */
          stdRetVal = (Std_ReturnType)E_NOT_OK;
        }
        else
        #else /* (SWP_USE_DATALOG == STD_ON) */
        /* Update void value */
        *sleepCondition = (uint32)ECUM_ZERO;
        #endif /* (SWP_USE_DATALOG == STD_ON) */
        {
          /* invoke callout select shutdown target */
          (void)EcuM_SelectShutdownTarget(ECUM_SHUTDOWN_TARGET_SLEEP,
            EcuM_ptrEcuMConfigPtr->EcuMDefaultSleepMode);

          stdRetVal = EcuM_ReleaseRUN(user);
        }

        break;
      }
      else
      {
        /* If user is invalid, return E_NOT_OK */
        stdRetVal = (Std_ReturnType)E_NOT_OK;
      }
    }
  }
  else
  {
    /* if sleepCondition is NULL_PTR, return E_NOT_OK */
    stdRetVal = (Std_ReturnType)E_NOT_OK;
  }

  return stdRetVal;
} /* End EcuM_RequestSleep() */

/*******************************************************************************
** Function Name        : EcuM_RequestReset                                   **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : Integration Code For Request Reset using Release    **
**                        Run API                                             **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Reentrant                                           **
**                                                                            **
** Input Parameters     : user                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType (E_OK or E_NOT_OK)                   **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_FlexUsers, EcuM_ptrEcuMConfigPtr             **
**                        Function(s) invoked    :                            **
**                          GetCoreID, EcuM_SelectShutdownTarget              **
**                          EcuM_ReleaseRUN                                   **
*******************************************************************************/
FUNC(Std_ReturnType, ECUM_CALLOUT_CODE) EcuM_RequestReset(EcuM_UserType user)
{
  Std_ReturnType stdRetVal;
  uint8 index;

  #if (ECUM_MULTI_CORE_SUPPORT == STD_ON)
  CoreIdType coreId;
  coreId = GetCoreID();
  #endif

  for (index = ECUM_ZERO; index < ECUM_NO_OF_USERS; index++)
  {
    #if (ECUM_MULTI_CORE_SUPPORT == STD_ON)
    /* Check is the request user valid or not */
    if ((EcuM_FlexUsers[index].User == user) && (EcuM_FlexUsers[index].CoreId == coreId))
    #else
    if (EcuM_FlexUsers[index].User == user)
    #endif
    {
      /* invoke callout select shutdown target */
      (void)EcuM_SelectShutdownTarget(ECUM_SHUTDOWN_TARGET_RESET, 
        EcuM_ptrEcuMConfigPtr->EcuMDefaultResetMode);

      (void)EcuM_ReleaseRUN(user);

      stdRetVal = (Std_ReturnType)E_OK;

      break;
    }
    else
    {
      /* If user is not valid, return E_NOT_OK */
      stdRetVal = (Std_ReturnType)E_NOT_OK;
    }
  }

  return stdRetVal;
} /* End EcuM_RequestReset() */

/*******************************************************************************
** Function Name        : EcuM_RequestOff                                     **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : Integration Code For Request Off using Release Run  **
**                        API                                                 **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Reentrant                                           **
**                                                                            **
** Input Parameters     : user                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType (E_OK or E_NOT_OK)                   **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_FlexUsers                                    **
**                        Function(s) invoked    :                            **
**                          GetCoreID, EcuM_SelectShutdownTarget              **
**                          EcuM_ReleaseRUN                                   **
*******************************************************************************/
FUNC(Std_ReturnType, ECUM_CALLOUT_CODE) EcuM_RequestOff(EcuM_UserType user)
{
  Std_ReturnType stdRetVal;
  uint8 index;

  #if (ECUM_MULTI_CORE_SUPPORT == STD_ON)
  CoreIdType coreId;
  coreId = GetCoreID();
  #endif

  for (index = ECUM_ZERO; index < ECUM_NO_OF_USERS; index++)
  {
	#if (ECUM_MULTI_CORE_SUPPORT == STD_ON)
    /* Check is the request user valid or not */
    if ((EcuM_FlexUsers[index].User == user) && (EcuM_FlexUsers[index].CoreId == coreId))
    #else
    if (EcuM_FlexUsers[index].User == user)
    #endif
    {
      /* invoke callout select shutdown target */
      (void)EcuM_SelectShutdownTarget(ECUM_SHUTDOWN_TARGET_OFF,
        (EcuM_ShutdownModeType)ECUM_ZERO);

      (void)EcuM_ReleaseRUN(user);

      stdRetVal = (Std_ReturnType)E_OK;

      break;
    }
    else
    {
      /* If user is not valid, return E_NOT_OK */
      stdRetVal = (Std_ReturnType)E_NOT_OK;
    }
  }

  return stdRetVal;
} /* End EcuM_RequestOff() */

/*******************************************************************************
** Function Name        : EcuM_StartCheckWakeup                               **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : This API is called by the ECU Firmware to start the **
**                        CheckWakeupTimer for the corresponding WakeupSource.**
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Non-Reentrant                                       **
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
** Remarks              : Global Variable(s)     :                            **
**                        Function(s) invoked    :                            **
*******************************************************************************/
FUNC(void, ECUM_CALLOUT_CODE) EcuM_StartCheckWakeup(
  EcuM_WakeupSourceType wakeupSource)
{
  /* Callout shall be filled by the system designer */
  ECUM_UNUSED(wakeupSource);
} /* End EcuM_StartCheckWakeup() */

/*******************************************************************************
** Function Name        : EcuM_EndCheckWakeup                                 **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : This API is called by any SW Module whose wakeup    **
**                        source is checked asynchronously and the Check of   **
**                        the Wakeup returns a negative Result.               **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Non-Reentrant                                       **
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
** Remarks              : Global Variable(s)     :                            **
**                        Function(s) invoked    :                            **
*******************************************************************************/
FUNC(void, ECUM_CALLOUT_CODE) EcuM_EndCheckWakeup(
  EcuM_WakeupSourceType wakeupSource)
{
  /* Callout shall be filled by the system designer */
  ECUM_UNUSED(wakeupSource);
} /* End EcuM_EndCheckWakeup() */

/*******************************************************************************
** Function Name        : EcuM_AL_DriverInitCoreWise_PreOs                    **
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
**                          EcuM_Gen_AL_DriverIniCoreWise_PreOs               **
*******************************************************************************/
FUNC(void, ECUM_CALLOUT_CODE) EcuM_AL_DriverInitCoreWise_PreOs(
  CoreIdType CoreId)
{
  #if (ECUM_DRIVER_INIT_CORE_WISE_PRE_OS == STD_ON)
  EcuM_Gen_AL_DriverInitCoreWise_PreOs(CoreId);
  #else
  ECUM_UNUSED(CoreId);
  #endif
} /* End EcuM_AL_DriverInitCoreWise_PreOs() */

/*******************************************************************************
** Function Name        : EcuM_AL_DriverInitCoreWise_PostOs                   **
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
**                          EcuM_Gen_AL_DriverInitCoreWise_PostOs             **
*******************************************************************************/
FUNC(void, ECUM_CALLOUT_CODE) EcuM_AL_DriverInitCoreWise_PostOs(
  CoreIdType CoreId)
{
  #if (ECUM_DRIVER_INIT_CORE_WISE_POST_OS == STD_ON)
  EcuM_Gen_AL_DriverInitCoreWise_PostOs(CoreId);
  #else
  ECUM_UNUSED(CoreId);
  #endif
} /* End EcuM_AL_DriverInitCoreWise_PostOs() */

#define ECUM_STOP_SEC_CALLOUT_CODE
#include "MemMap.h"

/*******************************************************************************
**               PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                 **
*******************************************************************************/

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/

