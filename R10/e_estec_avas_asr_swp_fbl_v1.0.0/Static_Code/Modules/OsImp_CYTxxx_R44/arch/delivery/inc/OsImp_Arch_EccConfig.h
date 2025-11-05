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
**  SRC-MODULE: OsImp_Arch_EccConfig.h                                        **
**                                                                            **
**  TARGET    : CYTxxx                                                        **
**                                                                            **
**  PRODUCT   : AUTOSAR OS Improvement Code                                   **
**                                                                            **
**  PURPOSE   : Header file for OS Improvement Code                           **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: Yes                                          **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: No                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision       Date           By           Description                     **
********************************************************************************
** 1.0.0.0_HF2    28-Jul-2025    YE.Lee       CP44STD-7565                    **
** 1.0.0          11-Jul-2024    YE.Lee       CP44-8032,CP44-10312            **
*******************************************************************************/

#ifndef OSIMP_ARCH_ECCCONFIG_H
#define OSIMP_ARCH_ECCCONFIG_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Os.h"
#include "OsImp.h"
#include "HwResource.h"

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/


/** FAULT STRUCT Driver errors redefine for easy to see in debugger */
typedef enum 
{
    _E_OS_SYSFLT_CPUSS_MPU_VIO_0                         = 0x0000u,    /**< CM0+ MPU/SMPU violation */
    _E_OS_SYSFLT_CPUSS_MPU_VIO_1                         = 0x0001u,    /**< CRYPTO MPU/SMPU violation */
    _E_OS_SYSFLT_CPUSS_MPU_VIO_2                         = 0x0002u,    /**< DW0 MPU/SMPU violation */
    _E_OS_SYSFLT_CPUSS_MPU_VIO_3                         = 0x0003u,    /**< DW1 MPU/SMPU violation */
    _E_OS_SYSFLT_CPUSS_MPU_VIO_4                         = 0x0004u,    /**< Bus master #4 MPU/SMPU violation (when used) */
    _E_OS_SYSFLT_CPUSS_MPU_VIO_5                         = 0x0005u,    /**< Bus master #5 MPU/SMPU violation (when used) */
    _E_OS_SYSFLT_CPUSS_MPU_VIO_9                         = 0x0009u,    /**< Bus master #9 MPU/SMPU violation (when used) */
    _E_OS_SYSFLT_CPUSS_MPU_VIO_10                        = 0x000Au,    /**< Bus master #10 MPU/SMPU violation (when used) */
    _E_OS_SYSFLT_CPUSS_MPU_VIO_13                        = 0x000Du,    /**< Bus master #13 MPU/SMPU violation (when used) */
    _E_OS_SYSFLT_CPUSS_MPU_VIO_14                        = 0x000Eu,    /**< Bus master #14 MPU/SMPU violation (when used) */
    _E_OS_SYSFLT_CPUSS_MPU_VIO_15                        = 0x000Fu,    /**< Bus master #15 MPU/SMPU violation (when used) */
    _E_OS_SYSFLT_CPUSS_CM7_1_TCM_C_ECC                   = 0x0010u,    /**< Correctable ECC error in CM7_1 TCM memory. See CM7_0_TCM_C_ECC descripption. */
    _E_OS_SYSFLT_CPUSS_CM7_1_TCM_NC_ECC                  = 0x0011u,    /**< Non Correctable ECC error in CM7_1 TCM memory. See CM7_0_TCM_C_ECC descripption. */
    _E_OS_SYSFLT_CPUSS_CM7_0_CACHE_C_ECC                 = 0x0012u,    /**< Correctable ECC error in CM7_0 Cache memories
                                                                            DATA0[16:2]: location information: Tag/Data SRAM, Way, Index and  line Offset, see CM7 UGRM IEBR0/DEBR0 description for details. 
                                                                            DATA0[31]: 0=Instruction cache, 1= Data cache */
    _E_OS_SYSFLT_CPUSS_CM7_0_CACHE_NC_ECC                = 0x0013u,    /**< Non Correctable ECC error in CM7_0 Cache memories. See CM7_0_CACHE_C_ECC descripption */
    _E_OS_SYSFLT_CPUSS_CM7_1_CACHE_C_ECC                 = 0x0014u,    /**< Correctable ECC error in CM7_1 Cache memories. See CM7_0_CACHE_C_ECC descripption. */
    _E_OS_SYSFLT_CPUSS_CM7_1_CACHE_NC_ECC                = 0x0015u,    /**< Non Correctable ECC error in CM7_1 Cache memories. See CM7_0_CACHE_C_ECC descripption. */
    _E_OS_SYSFLT_PERI_MS_VIO_4                           = 0x0019u,    /**< Peripheral interconnect, master interface 4 PPU. See MS_PPU_0 description. */
    _E_OS_SYSFLT_PERI_PERI_C_ECC                         = 0x001Au,    /**< Peri protection SRAM correctable ECC violation */
    _E_OS_SYSFLT_PERI_PERI_NC_ECC                        = 0x001Bu,    /**< Peri protection SRAM non-correctable ECC violation */
    _E_OS_SYSFLT_PERI_MS_VIO_0                           = 0x001Cu,    /**< CM0+ Peripheral Master Interface PPU violation */
    _E_OS_SYSFLT_PERI_MS_VIO_1                           = 0x001Du,    /**< CM7_0 Peripheral Master Interface PPU violation */
    _E_OS_SYSFLT_PERI_MS_VIO_2                           = 0x001Eu,    /**< CM7_1 Peripheral Master Interface PPU violation */
    _E_OS_SYSFLT_PERI_MS_VIO_3                           = 0x001Fu,    /**< DW0 Peripheral Master Interface PPU violation */
    _E_OS_SYSFLT_PERI_GROUP_VIO_0                        = 0x0020u,    /**< Peripheral group #0 violation */
    _E_OS_SYSFLT_PERI_GROUP_VIO_1                        = 0x0021u,    /**< Peripheral group #1 violation */
    _E_OS_SYSFLT_PERI_GROUP_VIO_2                        = 0x0022u,    /**< Peripheral group #2 violation */
    _E_OS_SYSFLT_PERI_GROUP_VIO_3                        = 0x0023u,    /**< Peripheral group #3 violation */
    _E_OS_SYSFLT_PERI_GROUP_VIO_4                        = 0x0024u,    /**< Peripheral group #4 violation */
    _E_OS_SYSFLT_PERI_GROUP_VIO_5                        = 0x0025u,    /**< Peripheral group #5 violation */
    _E_OS_SYSFLT_PERI_GROUP_VIO_6                        = 0x0026u,    /**< Peripheral group #6 violation */
    _E_OS_SYSFLT_PERI_GROUP_VIO_8                        = 0x0028u,    /**< Peripheral group #8 violation */
    _E_OS_SYSFLT_PERI_GROUP_VIO_9                        = 0x0029u,    /**< Peripheral group #9 violation */
    _E_OS_SYSFLT_CPUSS_FLASHC_MAIN_BUS_ERR               = 0x0030u,    /**< Flash controller main flash bus error */
    _E_OS_SYSFLT_CPUSS_FLASHC_MAIN_C_ECC                 = 0x0031u,    /**< Flash controller main flash correctable ECC violation */
    _E_OS_SYSFLT_CPUSS_FLASHC_MAIN_NC_ECC                = 0x0032u,    /**< Flash controller main flash non-correctable ECC violation */
    _E_OS_SYSFLT_CPUSS_FLASHC_WORK_BUS_ERR               = 0x0033u,    /**< Flash controller work flash bus error */
    _E_OS_SYSFLT_CPUSS_FLASHC_WORK_C_ECC                 = 0x0034u,    /**< Flash controller work flash correctable ECC violation */
    _E_OS_SYSFLT_CPUSS_FLASHC_WORK_NC_ECC                = 0x0035u,    /**< Flash controller work flash non-correctable ECC violation */
    _E_OS_SYSFLT_CPUSS_FLASHC_CM0_CA_C_ECC               = 0x0036u,    /**< Flash controller CM0+ cache correctable ECC violation */
    _E_OS_SYSFLT_CPUSS_FLASHC_CM0_CA_NC_ECC              = 0x0037u,    /**< Flash controller CM0+ cache non-correctable ECC violation */
    _E_OS_SYSFLT_CPUSS_CM7_0_TCM_C_ECC                   = 0x0038u,    /**< Correctable ECC error in CM7_0 TCM memory
                                                                            DATA0[23:2]: Violating address.
                                                                            DATA1[7:0]: Syndrome of code word (at address offset 0x0).
                                                                            DATA1[31:30]: 0= ITCM, 2=D0TCM, 3=D1TCM */
    _E_OS_SYSFLT_CPUSS_CM7_0_TCM_NC_ECC                  = 0x0039u,    /**< Non Correctable ECC error in CM7_0 TCM memory. See CM7_0_TCM_C_ECC descripption. */
    _E_OS_SYSFLT_CPUSS_RAMC0_C_ECC                       = 0x003Au,    /**< System SRAM 0 correctable ECC error:
                                                                            DATA0[31:0]: Violating address.
                                                                            DATA1[6:0]: Syndrome of 32-bit SRAM code word. */
    _E_OS_SYSFLT_CPUSS_RAMC0_NC_ECC                      = 0x003Bu,    /**< System memory controller 0 non-correctable ECC violation */
    _E_OS_SYSFLT_CPUSS_RAMC1_C_ECC                       = 0x003Cu,    /**< System memory controller 1 correctable ECC violation */
    _E_OS_SYSFLT_CPUSS_RAMC1_NC_ECC                      = 0x003Du,    /**< System memory controller 1 non-correctable ECC violation */
    _E_OS_SYSFLT_CPUSS_RAMC2_C_ECC                       = 0x003Eu,    /**< System memory controller 2 correctable ECC violation */
    _E_OS_SYSFLT_CPUSS_RAMC2_NC_ECC                      = 0x003Fu,    /**< System memory controller 2 non-correctable ECC violation */
    _E_OS_SYSFLT_CPUSS_CRYPTO_C_ECC                      = 0x0040u,    /**< Crypto memory correctable ECC violation */
    _E_OS_SYSFLT_CPUSS_CRYPTO_NC_ECC                     = 0x0041u,    /**< Crypto memory non-correctable ECC violation */
    _E_OS_SYSFLT_CPUSS_DW0_C_ECC                         = 0x0046u,    /**< DataWire 0 SRAM 1 correctable ECC error:
                                                                            DATA0[11:0]: Violating DW SRAM address (word address, assuming byte addressible).
                                                                            DATA1[6:0]: Syndrome of 32-bit SRAM code word. */
    _E_OS_SYSFLT_CPUSS_DW0_NC_ECC                        = 0x0047u,    /**< Datawire0 memory non-correctable ECC violation */
    _E_OS_SYSFLT_CPUSS_DW1_C_ECC                         = 0x0048u,    /**< Datawire1 memory correctable ECC violation */
    _E_OS_SYSFLT_CPUSS_DW1_NC_ECC                        = 0x0049u,    /**< Datawire1 memory non-correctable ECC violation */
    _E_OS_SYSFLT_CPUSS_FM_SRAM_C_ECC                     = 0x004Au,    /**< Flash code storage sram memory correctable ECC violation */
    _E_OS_SYSFLT_CPUSS_FM_SRAM_NC_ECC                    = 0x004Bu,    /**< Flash code storage sram memory non-correctable ECC violation */
    _E_OS_SYSFLT_CANFD_0_CAN_C_ECC                       = 0x0050u,    /**< CAN0 message buffer correctable ECC violation */
    _E_OS_SYSFLT_CANFD_0_CAN_NC_ECC                      = 0x0051u,    /**< CAN0 message buffer non-correctable ECC violation */
    _E_OS_SYSFLT_CANFD_1_CAN_C_ECC                       = 0x0052u,    /**< CAN1 message buffer correctable ECC violation */
    _E_OS_SYSFLT_CANFD_1_CAN_NC_ECC                      = 0x0053u,    /**< CAN1 message buffer non-correctable ECC violation */
    _E_OS_SYSFLT_SRSS_FAULT_CSV                          = 0x005Au,    /**< SRSS Clock SuperVisor (CSV) violation detected. Multiple CSV can detect a violation at the same time.
                                                                            DATA0[15:0]: clk_hf* root CSV violation flags.
                                                                            DATA0[24]: clk_ref CSV violation flag (reference clock for clk_hf CSVs)
                                                                            DATA0[25]: clk_lf CSV violation flag
                                                                            DATA0[26]: clk_hvilo CSV violation flag */
    _E_OS_SYSFLT_SRSS_FAULT_SSV                          = 0x005Bu,    /**< SRSS Clock SuperVisor (CSV) violation detected. Multiple CSV can detect a violation at the same time.
                                                                            DATA0[0]: BOD on VDDA
                                                                            DATA[1]: OVD on VDDA
                                                                            DATA[16]: LVD/HVD #1
                                                                            DATA0[17]: LVD/HVD #2 */
    _E_OS_SYSFLT_SRSS_FAULT_MCWDT0                       = 0x005Cu,    /**< Fault output for MCWDT0 (all sub-counters) */
    _E_OS_SYSFLT_SRSS_FAULT_MCWDT1                       = 0x005Du,    /**< Fault output for MCWDT1 (all sub-counters) */
    _E_OS_SYSFLT_SRSS_FAULT_MCWDT2                       = 0x005Eu,    /**< Fault output for MCWDT2 (all sub-counters) */
	  _E_OS_SYSFLT_NO_FAULT
} OsImp_FaultStructErrorType;

/** This union is defined for member variable of structure OsImp_FaultStructType */
typedef union
{
  struct
  {
    uint32 FAULT         : 1;  /* This field set to 1 when an enabled pending fault source is captured */
    uint32 Reserved_31_1 : 31;
  } B;
  sint32 I;
  uint32 U;
} OsImp_FAULT_STRUCT_INTR;

/** This union is defined for member variable of structure OsImp_FaultStructType */
typedef union
{
  struct
  {
    uint32 FAULT         : 1;  /* Mask bit for corresponding field in the INTR register */
    uint32 Reserved_31_1 : 31;
  } B;
  sint32 I;
  uint32 U;
} OsImp_FAULT_STRUCT_INTR_MASK;

/** This union is defined for member variable of structure OsImp_FaultStructType */
typedef union
{
  struct
  {
    uint32 FAULT         : 1;  /* Logical and of corresponding INTR and INTR_MASK fields */
    uint32 Reserved_31_1 : 31;
  } B;
  sint32 I;
  uint32 U;
} OsImp_FAULT_STRUCT_INTR_MASKED;

/** This union is defined for member variable of structure OsImp_FaultStructType */
typedef union
{
  struct
  {
    uint32 IDX            :7;   /* The fault source index for which fault information is captured in DATA0 through DATA3 */
    uint32 Reserved_30_7 :24;
    uint32 VALID          :1;   /* Valid indication */
  } B;
  sint32 I;
  uint32 U;
} OsImp_FAULT_STRUCT_STATUS;

/** Structure of FAULT_STRUCT Registers */
typedef volatile struct
{
  uint32 CTL;                                   /*!< 0x00000000 Fault control */
  uint32 reserved[2];
  OsImp_FAULT_STRUCT_STATUS STATUS;             /*!< 0x0000000C Fault status */
  uint32 DATA[4];                               /*!< 0x00000010 Fault data */
  uint32 reserved1[8];
  uint32 PENDING0;                              /*!< 0x00000040 Fault pending 0 */
  uint32 PENDING1;                              /*!< 0x00000044 Fault pending 1 */
  uint32 PENDING2;                              /*!< 0x00000048 Fault pending 2 */
  uint32 reserved2;
  uint32 MASK0;                                 /*!< 0x00000050 Fault mask 0 */
  uint32 MASK1;                                 /*!< 0x00000054 Fault mask 1 */
  uint32 MASK2;                                 /*!< 0x00000058 Fault mask 2 */
  uint32 reserved3[25];
  OsImp_FAULT_STRUCT_INTR INTR;                 /*!< 0x000000C0 Interrupt */
  uint32 INTR_SET;                              /*!< 0x000000C4 Interrupt set */
  OsImp_FAULT_STRUCT_INTR_MASK INTR_MASK;       /*!< 0x000000C8 Interrupt mask */
  OsImp_FAULT_STRUCT_INTR_MASKED INTR_MASKED;   /*!< 0x000000CC Interrupt masked */
  uint32 reserved4[12];
} OsImp_FaultStructType;


/** This union is defined for member variable of structure OsImp_FaultStructType */
typedef union
{
  struct
  {
    uint32 SYSTEM_INT_IDX : 10;  /* System interrupt select for CPU NMI */
    uint32 Reserved_31_10 : 22;
  } B;
  sint32 I;
  uint32 U;
} OsImp_CPUSS_CMx_NMI_CTL;


/* polyspace-begin MISRA-C3:11.4 [Justified:Low] "Required for register access" */
#define OSIMP_FAULT_STRUCT0            ((OsImp_FaultStructType *)0x40210000u)
#define OSIMP_FAULT_STRUCT1            ((OsImp_FaultStructType *)0x40210100u)
#define OSIMP_FAULT_STRUCT2            ((OsImp_FaultStructType *)0x40210200u)
#define OSIMP_FAULT_STRUCT3            ((OsImp_FaultStructType *)0x40210300u)
/* polyspace-end MISRA-C3:11.4 */

#define OSIMP_CPUSS_CMx_NMI_CTL0_BASE        0x40200240u
/* NMI Control register of CM4 and CM7 */
#define OSIMP_CPUSS_CMx_NMI_CTL0(CoreID)        (*(volatile OsImp_CPUSS_CMx_NMI_CTL*)(OSIMP_CPUSS_CMx_NMI_CTL0_BASE + (0x400u * CoreID)))

/* Number of CPUSS Fault Structure #1 Interrupt */
#if (HWRESOURCE_MCU(HWRESOURCE_CYT6BJXX))
#define OSIMP_SYSTEM_INT_NUM_FAULT1        17u
#else
#define OSIMP_SYSTEM_INT_NUM_FAULT1        9u
#endif

/* Fault Assignments for Fault Structure #1 MASKn register */
#if ((HWRESOURCE_MCU(HWRESOURCE_CYT6BJXX)) || (HWRESOURCE_MCU(HWRESOURCE_CYT4BFXX)))
/* CPUSS_FLASHC_MAIN_NC_ECC(50), CPUSS_CM7_0_TCM_NC_ECC(57), CPUSS_RAMC0_NC_ECC(59), CPUSS_RAMC1_NC_ECC(61), CPUSS_RAMC2_NC_ECC(63) */ 
#define OSIMP_FAULT_STRUCT1_MASK1_VALUE    0xAA040000u
#elif ((HWRESOURCE_MCU(HWRESOURCE_CYT4BBXX)) || (HWRESOURCE_MCU(HWRESOURCE_CYT3BBXX)))
/* CPUSS_FLASHC_MAIN_NC_ECC(50), CPUSS_CM7_0_TCM_NC_ECC(57), CPUSS_RAMC0_NC_ECC(59), CPUSS_RAMC1_NC_ECC(61) */ 
#define OSIMP_FAULT_STRUCT1_MASK1_VALUE    0x2A040000u
#else /* CYT2B9, CYT2BL, CYT2B7 */
/* CPUSS_FLASHC_MAIN_NC_ECC(50), CPUSS_RAMC0_NC_ECC(59), CPUSS_RAMC1_NC_ECC(61) */ 
#define OSIMP_FAULT_STRUCT1_MASK1_VALUE    0x28040000u
#endif /* if (HWRESOURCE_MCU(HWRESOURCE_CYT6BJXX)) */

/* CPUSS_CM7_1_TCM_NC_ECC(17)*/ 
#define OSIMP_FAULT_STRUCT1_MASK0_VALUE_TCM_1    0x00020000u
/* CPUSS_CM7_2_TCM_NC_ECC(23) */ 
#define OSIMP_FAULT_STRUCT1_MASK0_VALUE_TCM_2    0x00800000u
/* CPUSS_CM7_3_TCM_NC_ECC(67) */ 
#define OSIMP_FAULT_STRUCT1_MASK2_VALUE_TCM_3    0x00000008u

/*******************************************************************************
**                      Function Prototypes                                   **
*******************************************************************************/
extern FUNC(void, OSIMP_CODE) OsImp_ClearEccStatus(void);
extern FUNC(void, OSIMP_CODE) OsImp_SetEccConfig(void);

#endif /* OSIMP_ARCH_ECCCONFIG_H */
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/

