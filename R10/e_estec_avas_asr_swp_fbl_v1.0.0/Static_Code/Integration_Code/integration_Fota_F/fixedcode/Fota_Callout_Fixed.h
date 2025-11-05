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
** 1.1.6.0	   18-Feb-2025   KJShim       CP44-16439                          **
*******************************************************************************/

#ifndef FOTA_CALLOUT_FIXED_H
#define FOTA_CALLOUT_FIXED_H
/*******************************************************************************
**                              Include Section                               **
*******************************************************************************/
/* polyspace-begin MISRA-C3:2.2, MISRA-C-2023:D4.9 [Justified:Low] "Use function-like macro for reduce execution time and stack" */
#include "Fota_User_Callouts.h"
#include "HwResource.h"

#ifndef FOTA_INTEGRATION_SINGLEMEM_PLATFORM
#include "Std_Types.h"
#endif

#if (defined(SWP_ENABLE_DCACHE) && \
            (SWP_ENABLE_DCACHE == STD_ON))
#if(HWRESOURCE_FAMILY(HWRESOURCE_S32K31X))
#include "CDD_Mcl.h"
#include "Cache_Ip.h"
#endif
#endif
/* polyspace-begin MISRA-C3:20.9 [Justified:Low] "Not a defect" */
/*******************************************************************************
**                            Global Data Types                               **
*******************************************************************************/
typedef enum
{
	FOTA_ECC_NONE = 0,
	FOTA_ECC_FLAG
}Fota_EccStatusType;

#ifndef FOTA_INTEGRATION_SINGLEMEM_PLATFORM
  #if ( HWRESOURCE_FAMILY(HWRESOURCE_TC33X) || HWRESOURCE_FAMILY(HWRESOURCE_TC35X) || HWRESOURCE_FAMILY(HWRESOURCE_TC36X) || \
        HWRESOURCE_FAMILY(HWRESOURCE_TC37X) || HWRESOURCE_FAMILY(HWRESOURCE_TC38X) || HWRESOURCE_FAMILY(HWRESOURCE_TC39X) )
  extern uint32 Fota_Restore_FlashCon2[6]; /* CPUx_FLASHCON2 Register */
  #endif /* #if (HWRESOURCE_FAMILY(HWRESOURCE_TC3X)) */
#endif /* #ifndef FOTA_INTEGRATION_SINGLEMEM_PLATFORM */

#if (HWRESOURCE_FAMILY(HWRESOURCE_SPC58XH) ||\
     HWRESOURCE_FAMILY(HWRESOURCE_RH850U2AX))
extern boolean Fota_DestructiveResetEnable;
#endif

/*******************************************************************************
**                             Macro Definition                               **
*******************************************************************************/
#ifndef FOTA_INTEGRATION_SINGLEMEM_PLATFORM

#if (HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX)) || (HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX)) || \
    (HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX)) || (HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX))

/* polyspace-begin MISRA-C3:D4.9 [Justified:Low] "use function like-macro for reduce execution time and stack" */
/* polyspace-begin MISRA-C3:11.4 [Justified:Low] "The integer value represents the register address. It should be casted to an address so that
* the register value can be read via the address" */
#define FOTA_REG(ADDR)                                             (*(volatile uint32 *)(ADDR))
/* polyspace-end MISRA-C3:D4.9 [Justified:Low] "use function like-macro for reduce execution time and stack" */

#define FOTA_FLASHC                                                      ((uint32)0x40240000UL)
#define FOTA_FLASHC_FLASH_CTL                                            ((uint32)0x40240000UL)
#define FOTA_FLASHC_FLASH_CMD                                            ((uint32)0x40240408UL)
#define FOTA_FLASHC_CM0_CA_CTL0                                          ((uint32)0x40240400UL)
#define FOTA_MAIN_FLASH_SAFETY                                           ((uint32)0x4024F400UL)
#define FOTA_FAULT_STRUCT3_MASK1                                         ((uint32)0x40210354UL)

#define FOTA_FLASHC_CM0_CA_CTL0_CA_EN_MASK                               ((uint32)0x80000000UL)
#define FOTA_FLASHC_FLASH_CMD_INV_MASK                                   ((uint32)0x80000000UL)
#define FOTA_FLASHC_FLASH_CTL_MAIN_ERR_SILENT_MASK                       ((uint32)0x00040000UL)
#define FOTA_FLASHC_FLASH_CTL_MAIN_BANK_MODE_MASK                        ((uint32)0x00001000UL)
#define FOTA_FLASHC_FLASH_CTL_MAIN_MAP_MASK                              ((uint32)0x00000100UL)

#endif  /* #if HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX) */

#if ((HWRESOURCE_FAMILY(HWRESOURCE_MPC5606X)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_MPC5606X)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_MPC5607X)))
#define RGM_FES_F_SOFT                (*(volatile uint32*)MC_RGM_FES_R)
#endif /* #if (HWRESOURCE_FAMILY(HWRESOURCE_MPC560XB)) */

#if ((HWRESOURCE_FAMILY(HWRESOURCE_SPC58XC)) ||\
      (HWRESOURCE_FAMILY(HWRESOURCE_SPC58XB)) ||\
      (HWRESOURCE_FAMILY(HWRESOURCE_SPC58XG)) ||\
      (HWRESOURCE_FAMILY(HWRESOURCE_SPC58XH)))
#define SYST_MC_DES_REG_OFFSET                                            0x00UL
#define SYST_MC_FPOR                                                0x00000001UL
#define SYST_MC_FPORST                                              0x00000002UL
#define SYST_MC_FSOFT_DEST                                          0x00000008UL
#define SYST_MC_FFFRR                                               0x00000010UL
#define SYST_MC_FSUF                                                0x00000020UL
#define SYST_MC_FEDR                                                0x00000100UL
#define SYST_MC_FFIF                                                0x00000200UL
#define SYST_MC_FJTAGDEST                                           0x00000400UL
#define SYST_MC_FSSCMDEST                                           0x00004000UL
#define SYST_MC_FHSMDEST                                            0x00008000UL
#define SYST_MC_FTSRDEST                                            0x00800000UL
#define SYST_MC_FVORDEST                                            0x01000000UL
#define SYST_MC_FVORSTDBY                                           0x02000000UL

/* 0x0380C73BUL */
#define SYST_MC_FALLDES \
                                                      ((SYST_MC_FPOR      ) | \
                                                      (SYST_MC_FSOFT_DEST ) | \
                                                      (SYST_MC_FFFRR      ) | \
                                                      (SYST_MC_FSUF       ) | \
                                                      (SYST_MC_FEDR       ) | \
                                                      (SYST_MC_FFIF       ) | \
                                                      (SYST_MC_FJTAGDEST  ) | \
                                                      (SYST_MC_FSSCMDEST  ) | \
                                                      (SYST_MC_FHSMDEST   ) | \
                                                      (SYST_MC_FTSRDEST   ) | \
                                                      (SYST_MC_FVORDEST   ) | \
                                                      (SYST_MC_FVORSTDBY  ))

#define SYST_MC_REG(SYST_MC_REG_OFFSET)     \
  *(uint32 *)((MC_RGM_BASEADDR + SYST_MC_REG_OFFSET))

#define SYST_MC_POWER_ON_START()             \
  ((SYST_MC_REG(SYST_MC_DES_REG_OFFSET) & SYST_MC_FALLDES))
#endif /* #if (HWRESOURCE_FAMILY(HWRESOURCE_SPC58XC)) */

#if ((HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX)))
#define CYTXXX_SRSS_RES_CAUSE                  (0x40260000UL + 0x00001800)
/* 0x40260000 */
#define CYTXXX_SRSS                 ((volatile uint32*) CYTXXX_SRSS_RES_CAUSE)
/** The CPU requested a system reset through it's SYSRESETREQ. This can be done via a debugger probe or in firmware. */
#define CY_SYSRESET_SOFT                (0x00000010u)
#define CY_SYSRESET_MASK                (0x00000010u)
#endif /* #if (HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX) */

#if (HWRESOURCE_MCU(HWRESOURCE_RH850F1KM))
#define SYST_MC_SOFT_RESET_ON_START()             \
  ((RESFREG.ulRESF & (uint32)0x00000001) == (uint32)0x00000001)

/* protected write register */
#define protected_write(preg,pstatus,reg,value)   do{\
                                                  (preg)=0xa5u;\
                                                  (reg)=(value);\
                                                  (reg)=~(value);\
                                                  (reg)=(value);\
                                                  }while((pstatus)==1u)
#endif /* #if (HWRESOURCE_MCU(HWRESOURCE_RH850F1KM)) */

#if ((HWRESOURCE_MCU(HWRESOURCE_RH850F1K)) |\
     (HWRESOURCE_MCU(HWRESOURCE_RH850F1L)))
#define RESF  (*((volatile unsigned long*)0xFFF80760))
#define SYST_MC_POWER_ON_START_F1X()          (( RESF & 0x200UL) == 0x200UL)
#endif

#if HWRESOURCE_FAMILY(HWRESOURCE_RH850U2AX)
#define MCU_RESF                                    (*((volatile uint32 *)0xFF988500UL))
#define MCU_ECCKCPROT                               (*((volatile uint32 *)0xFFFB2800UL))

#define U2A_PRESF                                  (0x00000001UL)

#define U2A_ECC_DISABLE_REG_PROTECT_VALUE          (0xA5A5A501UL)
#define U2A_ECC_ENABLE_REG_PROTECT_VALUE           (0xA5A5A500UL)

#define U2A_ECCCNT_CFP_PE0CL0                      (*((volatile uint32*)0xFFC48000))
#define U2A_ECCCNT_CFP_PE1CL0                      (*((volatile uint32*)0xFFC48080))
#define U2A_ECCCNT_CFCCL0                          (*((volatile uint32*)0xFFC48800))
#define U2A_ECCCNT_CFS                             (*((volatile uint32*)0xFFC48A00))

#define U2A_ECC_DISABLE_CFP_PEnCLn_VALUE           (0x00000003UL)
#define U2A_ECC_DISABLE_CFCCLn_VALUE               (0x01000007UL)
#define U2A_ECC_DISABLE_CFS_VALUE                  (0x00000003UL)

#define U2A_ECC_ENABLE_CFP_PEnCLn_VALUE           (0x00000000UL)
#define U2A_ECC_ENABLE_CFCCLn_VALUE               (0x00000000UL)
#define U2A_ECC_ENABLE_CFS_VALUE                  (0x00000000UL)

#define U2A_ECCCNT_CFP_PE2CL1                   (*((volatile uint32*)0xFFC48100))
#define U2A_ECCCNT_CFP_PE3CL1                   (*((volatile uint32*)0xFFC48180))
#define U2A_ECCCNT_CFCCL1                       (*((volatile uint32*)0xFFC48880))
#endif /* #if HWRESOURCE_FAMILY(HWRESOURCE_RH850U2AX) */

#if (defined(SWP_ENABLE_DCACHE) && \
            (SWP_ENABLE_DCACHE == STD_ON))
  #if(HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX) || HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX))
  /* polyspace-begin MISRA-C-2023:D4.9 [Justified:Low] "Use function-like macro to ensure inline execution and reduce overhead" */ 
  typedef struct
  {
    uint32 FOTA_CPUID;                  /*!< Offset: 0x000 (R/ )  CPUID Base Register */
    uint32 FOTA_ICSR;                   /*!< Offset: 0x004 (R/W)  Interrupt Control and State Register */
    uint32 FOTA_VTOR;                   /*!< Offset: 0x008 (R/W)  Vector Table Offset Register */
    uint32 FOTA_AIRCR;                  /*!< Offset: 0x00C (R/W)  Application Interrupt and Reset Control Register */
    uint32 FOTA_SCR;                    /*!< Offset: 0x010 (R/W)  System Control Register */
    uint32 FOTA_CCR;                    /*!< Offset: 0x014 (R/W)  Configuration Control Register */
    uint8  FOTA_SHPR[12U];              /*!< Offset: 0x018 (R/W)  System Handlers Priority Registers (4-7, 8-11, 12-15) */
    uint32 FOTA_SHCSR;                  /*!< Offset: 0x024 (R/W)  System Handler Control and State Register */
    uint32 FOTA_CFSR;                   /*!< Offset: 0x028 (R/W)  Configurable Fault Status Register */
    uint32 FOTA_HFSR;                   /*!< Offset: 0x02C (R/W)  HardFault Status Register */
    uint32 FOTA_DFSR;                   /*!< Offset: 0x030 (R/W)  Debug Fault Status Register */
    uint32 FOTA_MMFAR;                  /*!< Offset: 0x034 (R/W)  MemManage Fault Address Register */
    uint32 FOTA_BFAR;                   /*!< Offset: 0x038 (R/W)  BusFault Address Register */
    uint32 FOTA_AFSR;                   /*!< Offset: 0x03C (R/W)  Auxiliary Fault Status Register */
    uint32 FOTA_ID_PFR[2U];             /*!< Offset: 0x040 (R/ )  Processor Feature Register */
    uint32 FOTA_ID_DFR;                 /*!< Offset: 0x048 (R/ )  Debug Feature Register */
    uint32 FOTA_ID_AFR;                 /*!< Offset: 0x04C (R/ )  Auxiliary Feature Register */
    uint32 FOTA_ID_MFR[4U];             /*!< Offset: 0x050 (R/ )  Memory Model Feature Register */
    uint32 FOTA_ID_ISAR[5U];            /*!< Offset: 0x060 (R/ )  Instruction Set Attributes Register */
    uint32 FOTA_RESERVED0[1U];
    uint32 FOTA_CLIDR;                  /*!< Offset: 0x078 (R/ )  Cache Level ID register */
    uint32 FOTA_CTR;                    /*!< Offset: 0x07C (R/ )  Cache Type register */
    uint32 FOTA_CCSIDR;                 /*!< Offset: 0x080 (R/ )  Cache Size ID Register */
    uint32 FOTA_CSSELR;                 /*!< Offset: 0x084 (R/W)  Cache Size Selection Register */
    uint32 FOTA_CPACR;                  /*!< Offset: 0x088 (R/W)  Coprocessor Access Control Register */
    uint32 FOTA_RESERVED3[93U];
    uint32 FOTA_STIR;                   /*!< Offset: 0x200 ( /W)  Software Triggered Interrupt Register */
    uint32 FOTA_RESERVED4[15U];
    uint32 FOTA_MVFR0;                  /*!< Offset: 0x240 (R/ )  Media and VFP Feature Register 0 */
    uint32 FOTA_MVFR1;                  /*!< Offset: 0x244 (R/ )  Media and VFP Feature Register 1 */
    uint32 FOTA_MVFR2;                  /*!< Offset: 0x248 (R/ )  Media and VFP Feature Register 2 */
    uint32 FOTA_RESERVED5[1U];
    uint32 FOTA_ICIALLU;                /*!< Offset: 0x250 ( /W)  I-Cache Invalidate All to PoU */
    uint32 FOTA_RESERVED6[1U];
    uint32 FOTA_ICIMVAU;                /*!< Offset: 0x258 ( /W)  I-Cache Invalidate by MVA to PoU */
    uint32 FOTA_DCIMVAC;                /*!< Offset: 0x25C ( /W)  D-Cache Invalidate by MVA to PoC */
    uint32 FOTA_DCISW;                  /*!< Offset: 0x260 ( /W)  D-Cache Invalidate by Set-way */
    uint32 FOTA_DCCMVAU;                /*!< Offset: 0x264 ( /W)  D-Cache Clean by MVA to PoU */
    uint32 FOTA_DCCMVAC;                /*!< Offset: 0x268 ( /W)  D-Cache Clean by MVA to PoC */
    uint32 FOTA_DCCSW;                  /*!< Offset: 0x26C ( /W)  D-Cache Clean by Set-way */
    uint32 FOTA_DCCIMVAC;               /*!< Offset: 0x270 ( /W)  D-Cache Clean and Invalidate by MVA to PoC */
    uint32 FOTA_DCCISW;                 /*!< Offset: 0x274 ( /W)  D-Cache Clean and Invalidate by Set-way */
    uint32 FOTA_RESERVED7[6U];
    uint32 FOTA_ITCMCR;                 /*!< Offset: 0x290 (R/W)  Instruction Tightly-Coupled Memory Control Register */
    uint32 FOTA_DTCMCR;                 /*!< Offset: 0x294 (R/W)  Data Tightly-Coupled Memory Control Registers */
    uint32 FOTA_AHBPCR;                 /*!< Offset: 0x298 (R/W)  AHBP Control Register */
    uint32 FOTA_CACR;                   /*!< Offset: 0x29C (R/W)  L1 Cache Control Register */
    uint32 FOTA_AHBSCR;                 /*!< Offset: 0x2A0 (R/W)  AHB Slave Control Register */
    uint32 FOTA_RESERVED8[1U];
    uint32 FOTA_ABFSR;                  /*!< Offset: 0x2A8 (R/W)  Auxiliary Bus Fault Status Register */
  } FOTA_SCB_Type;
 
  #define FOTA_SCS_BASE                  (0xE000E000UL)                      /*!< System Control Space Base Address */
  #define FOTA_SCB_BASE                  (FOTA_SCS_BASE + 0x0D00UL)          /*!< System Control Block Base Address */
  #define FOTA_SCB                       ((FOTA_SCB_Type *) FOTA_SCB_BASE)   /*!< SCB configuration struct */
 
  /* Data Cache masks */
  #define DCACHE_CSSELR_EN(x)            ((uint32)((x) & (~1U)))
  #define DCACHE_DCCXSW_SET_MASK         ((uint32)0x3FE0U)
  #define DCACHE_DCCXSW_SET_SHIFT        ((uint32)5U)
  #define DCACHE_DCCXSW_WAY_MASK         ((uint32)0xC0000000U)
  #define DCACHE_DCCXSW_WAY_SHIFT        ((uint32)30U)
 
  /* Cache set, way and line size */
  #define CACHE_CCSIDR_SET_MASK          ((uint32)0xFFFE000U)
  #define CACHE_CCSIDR_SET_SHIFT         ((uint32)13U)
  #define CACHE_CCSIDR_SET_SIZE(x)       ((uint32)((((uint32)(x) & CACHE_CCSIDR_SET_MASK) >> CACHE_CCSIDR_SET_SHIFT) + 1U))
  #define CACHE_CCSIDR_WAY_MASK          ((uint32)0x1FF8U)
  #define CACHE_CCSIDR_WAY_SHIFT         ((uint32)3U)
  #define CACHE_CCSIDR_WAY_SIZE(x)       ((uint32)((((uint32)(x) & CACHE_CCSIDR_WAY_MASK) >> CACHE_CCSIDR_WAY_SHIFT) + 1U))
  #endif /* if(HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX) || HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX)) */
#endif /* if D-cache is enabled */

/* polyspace-end MISRA-C3:11.4 [Justified:Low] "The integer value represents the register address. It should be casted to an address so that
* the register value can be read via the address" */
/* polyspace-end MISRA-C3:2.2, MISRA-C-2023:D4.9 [Justified:Low] "Use function-like macro for reduce execution time and stack" */
/*******************************************************************************
**                        Global Function Declaration                         **
*******************************************************************************/
extern FUNC(void, FOTA_CODE) Fota_PrepareForApplEntry(void);
/* polyspace-end MISRA-C3:20.9 [Justified:Low] "Not a defect" */

extern FUNC(Std_ReturnType, FOTA_CODE) Fota_IsWarmReset(void);

extern FUNC(void, FOTA_CODE) Fota_DestructiveResetSet(void);

extern FUNC(void, FOTA_CODE) Fota_BeforeFlashReadFunc(void);

extern FUNC(void, FOTA_CODE) Fota_AfterFlashReadFunc(void);

extern FUNC(void, FOTA_CODE) Fota_DisableEccErrorRecord(void);

extern FUNC(void, FOTA_CODE) Fota_EnableEccErrorRecord(void);
#endif /* #ifndef FOTA_INTEGRATION_SINGLEMEM_PLATFORM */

#if (HWRESOURCE_FAMILY(HWRESOURCE_S32K31X))
extern FUNC (Fota_EccStatusType, FOTA_CODE) Fota_EccHandler
(
  VAR(uint32, AUTOMATIC) FaultAddress
);
#endif /* HWRESOURCE_FAMILY(HWRESOURCE_S32K31X) */

#endif /* FOTA_CALLOUT_FIXED_H */

/*******************************************************************************
**                                End of File                                 **
*******************************************************************************/
