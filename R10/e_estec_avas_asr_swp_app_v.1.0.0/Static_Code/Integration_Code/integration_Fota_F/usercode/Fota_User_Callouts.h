/*******************************************************************************
**                                                                            **
**  (C) 2022 HYUNDAI AUTOEVER Co., Ltd.                                       **
**  Confidential Proprietary Information. Distribution Limited.               **
**  Do Not Copy Without Prior Permission                                      **
**                                                                            **
**  SRC-MODULE: Fota_User_Callouts.h                                          **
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
** 1.1.9.0     07-Jul-2025   YWJung       CP44STD-4182                        **
** 1.1.8.0     07-Apr-2025   JSKang       CP44STD-3073, CP44STD-3098          **
** 1.1.7.0_HF1 22-May-2025   LMT          CP44STD-4583                        **
** 1.1.7.0	   28-Jan-2025   JSKang       CP44STD-1660, CP44STD-1663          **
** 1.1.6.0	   20-Jan-2025   KJShim       CP44-16439                          **
** 1.1.3.0     30-Nov-2024   HJOh         CP44-9336, CP44-14684               **
** 1.1.1.0     30-Sep-2024   MGPark       CP44-10933                          **
** 1.0.5.0     20-Sep-2024   YWJung       CP44-10580                          **
** 1.0.4.0     21-Aug-2024   JSKang       CP44-11940                          **
** 1.0.3.0     09-Apr-2024   YSJ          CP44-7948                           **
** 1.0.0.0     31-Oct-2023   Autoever     Initial Version                     **
*******************************************************************************/

#ifndef FOTA_USER_CALLOUTS_H
#define FOTA_USER_CALLOUTS_H
/*******************************************************************************
**                              Include Section                               **
*******************************************************************************/
/* polyspace-begin MISRA-C3:20.9 [Justified:Low] "Not a defect" */
/* polyspace-begin MISRA-C3:D4.9,2.2 [Justified:Low] "use function like-macro for reduce execution time and stack" */
/* polyspace-begin MISRA-C3:11.4 [Justified:Low] "The integer value represents the register address. It should be casted to an address so that
* the register value can be read via the address" */
#include "Std_Types.h"

#ifdef FOTA_INTEGRATION_SINGLEMEM_PLATFORM

  #define    FBL_COMMON_RAM_ADDRESS                        (0x2800A010U)
  #define    FBL_STARTUP_COMMAND_ADDRESS                   (0x2800A000U)
  #define    FBL_STARTUP_COMMAND_VALUE                     (0xA5430911U)
  #define    FOTA_SECURITY_KEY_VALUE                       (0x90482442U)
  #define    FOTA_CPD_KEY_VALUE                            (0x19801217U)
  #define    FOTA_ZERO                                            (0x0u)

#else /* #ifdef FOTA_INTEGRATION_SINGLEMEM_PLATFORM */

#include "HwResource.h"
#include "Dcm_Types.h"
#include "Fota_AreaSyncMgr.h"
#include "Fota_Callout_Fixed.h"
#if (HWRESOURCE_MCU(HWRESOURCE_RH850F1KM))
#include "Iocommon_Defines.h"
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
#include "IfxScu_reg.h"
#include "IfxSmu_reg.h"
#include "IfxCpu_reg.h"
#elif ((HWRESOURCE_FAMILY(HWRESOURCE_SPC58XC)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_SPC58XB)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_SPC58XG)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_SPC58XH)))
#include "Reg_eSys.h"
#elif ((HWRESOURCE_FAMILY(HWRESOURCE_MPC5606X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_MPC5606X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_MPC5607X)))
#include "Reg_eSys.h"
#include "Reg_eSys_MagicCarpet.h"
#include "Mcu_LLD.h"
#elif (HWRESOURCE_FAMILY(HWRESOURCE_S32K14X))
#include "Reg_eSys_CortexM4.h"
#include "StdRegMacros.h"
#include "Reg_eSys_RCM.h"
#include "Mcal.h"
#endif

#if (FOTA_MODE == FOTA_FBL_MODE)
  #if ((HWRESOURCE_FAMILY(HWRESOURCE_S32K31X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC21X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC22X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC23X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC26X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC27X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC29X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC33X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC36X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC37X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC38X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC39X)))
  /* From integration_Fota_F-1.1.7.0_HF1, GPT is mandatory for Fota of FBL, because of RCRRP Response in case of (RAMCodeOption = true). */
  #include "Gpt_Cfg.h"
  #endif
#endif

#ifdef GptConf_GptChannelConfiguration_GptChannelConfiguration_Fota
  #define FOTA_RCRRP_PROCESS_BY_GPT                    STD_ON  
  #define FOTA_GPT_CHANNEL                             GptConf_GptChannelConfiguration_GptChannelConfiguration_Fota
#else
  #define FOTA_RCRRP_PROCESS_BY_GPT                    STD_OFF
  #if (FOTA_MODE == FOTA_FBL_MODE)
    #if ((HWRESOURCE_FAMILY(HWRESOURCE_S32K31X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC21X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC22X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC23X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC26X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC27X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC29X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC33X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC36X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC37X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC38X)) ||\
       (HWRESOURCE_FAMILY(HWRESOURCE_TC39X)))
      #error "From integration_Fota_F-1.1.7.0_HF1, GPT is mandatory for Fota of FBL, because of RCRRP Response in case of (RAMCodeOption = true)."
    #endif
  #endif
#endif

/*************************************************************************************/
/* It needs to be set according to your GPT Clock Config                             */
/*    Example : GPT Frequency : 5000Hz, Max Tick = 65535                             */
/*              1 Tick Time = 200us, TickCounter for 1.5sec =  7500, for 100ms = 500 */
/*************************************************************************************/
/* User should configure below three definition.                                     */
/**************************************************************************************************************************/
/* #1. FOTA_RAMCODE_MAX_TIME : TickCounter For Pending Response Time (1.5sec, fixed value)                                */
/* #2. FOTA_RCRRP_TIMEOUT : TickCounter For RCRRP Tx Confirmation Timeout(100ms, fixed value)                             */
/* #3. FOTA_GPT_MAX_TICK : Max number of Tick for GPT Channle, It depends on each mcu. (16bit: 65535, 32bit: 4294967295)  */
#define FOTA_RAMCODE_MAX_TIME                        (uint32)(7500U)   /* TickCounter For 1.5sec                          */
#define FOTA_RCRRP_TIMEOUT                           (uint32)(500U)    /* TickCounter For 100ms                           */
#define FOTA_GPT_MAX_TICK                            (uint32)(65535U)  /*  Max number of Tick of GPT                      */
/**************************************************************************************************************************/
/*******************************************************************************
**                            Global Data Types                               **
*******************************************************************************/
#define FOTA_MCU_ZERO                                                       (0U)
#define FOTA_MCU_ONE                                                        (1U)
#define FOTA_MCU_TWO                                                        (2U)
#define FOTA_MCU_THREE                                                      (3U)
#define FOTA_MCU_FOUR                                                       (4U)
#define FOTA_MCU_EIGHT                                                      (8U)
#define FOTA_MCU_SIXTEEN                                                   (16U)
#define FOTA_MCU_TWENTYFOUR                                                (24U)
#define FOTA_MCU_0xFF                                                     (0xFF)

/* rollback case (OEUK)*/
#define FOTA_SECURITY_ROW_L10                                              (10u)

/* RSA public key modulus length */
#define SEC_RSA_PUBLIC_KEY_MODULUS_LENGTH                                 (256U)

#define FBL_SIGN_ASIMS_DELIMITER_NUM                                         (8)
#define FBL_SIGN_FST_DELIMITER_NUM                                          (10)

/* HSM Version of SecureBoot for FOTA */
#define FOTA_SUP_HSM_VER                                          (0x00020800UL)

#define FOTA_KDF_NO_OF_HSMPRESHAREDKEY                                     (10u)

/* Fw write block length for finish update (User should set FOTA_FINISH_UPDATE_BLOCK_LENGTH to value aligned with MCU write page size)*/
#define FOTA_FINISH_UPDATE_BLOCK_LENGTH                                 (0x800u)

typedef enum
{
  FOTA_STD_ADDR_CALL_OUT = 0x00U,
  FOTA_ALT_ADDR_CALL_OUT = 0x01U
} Fota_HwSpSvAddrType_CallOut;

typedef enum
{
  /* The last job has been finished successfully */
  FOTA_JOB_OK_CALL_OUT = 0x00U,
  /* A job is currently being processed */
  FOTA_JOB_PENDING_CALL_OUT,
  /* Job failed for some unspecific reason */
  FOTA_JOB_FAILED_CALL_OUT
} Fota_JobResultType_CallOut;

/* Asynchronous job result type */
typedef enum
{
  /* The last job has been finished successfully */
  MEM_JOB_OK_CALL_OUT = 0x00U,
  /* A job is currently being processed */
  MEM_JOB_PENDING_CALL_OUT,
  /* Job failed for some unspecific reason */
  MEM_JOB_FAILED_CALL_OUT,
  /* The checked page is not blank */
  MEM_INCONSISTENT_CALL_OUT,
  /* Uncorrectable ECC errors occurred during memory access */
  MEM_ECC_UNCORRECTED_CALL_OUT,
  /* Correctable ECC errors occurred during memory access */
  MEM_ECC_CORRECTED_CALL_OUT
} Mem_76_Pfls_JobResultType_CallOut;

/*******************************************************************************
**                        Global Function Declaration                         **
*******************************************************************************/
extern const uint8 Fota_MetadataBlock_Length_64[4];
extern const uint8 Fota_MetadataBlock_Length_32[1];
extern const uint8 Fota_MetadataBlock_Delimiter[4];

extern const uint8 Sec_Gau8_Signature_Length[4];
extern const uint8 Sec_Gau8_Asims_Delimiter[FBL_SIGN_ASIMS_DELIMITER_NUM][4];
extern const uint8 Sec_Gau8_Fst_Delimiter[FBL_SIGN_FST_DELIMITER_NUM][4];
extern const uint8 Fota_Sec_Gau8_ImageServPubKeyAsims[
	                                   SEC_RSA_PUBLIC_KEY_MODULUS_LENGTH + 4U];
extern const uint8 Fota_Sec_Gau8_ImageServPubKeyFst[
	                                   SEC_RSA_PUBLIC_KEY_MODULUS_LENGTH + 4U];
extern const uint16 Fota_Gau16_CRCA001_8[256];

extern FUNC(void, FOTA_CODE) Fota_S32k3_Hse_Psk_injection(void);

extern FUNC(Fota_JobResultType_CallOut, FOTA_CODE) Fota_S32k3_SecureBootProcess(void);

extern FUNC(Std_ReturnType, FOTA_CODE) Fota_DecryptStart_UserCallout
(
  P2CONST(uint8, AUTOMATIC, FOTA_CODE) iv,
  P2CONST(uint8, AUTOMATIC, FOTA_CODE) firmwareKey,
  CONST(uint8, AUTOMATIC) firmwareKeyLen,
  P2CONST(uint8, AUTOMATIC, FOTA_CODE) macOfFirmwareKey,
  P2CONST(uint8, AUTOMATIC, FOTA_CODE) macKey,
  CONST(uint8, AUTOMATIC) macKeyLen
);

extern FUNC(Std_ReturnType, FOTA_CODE) Fota_DecryptUpdate_UserCallout
(
  P2VAR(uint8, AUTOMATIC, FOTA_CODE) output,
  P2CONST(uint8, AUTOMATIC, FOTA_CODE) input,
  CONST(uint32, AUTOMATIC) dataLen
);

extern FUNC(Std_ReturnType, FOTA_CODE) Fota_DecryptFinish_UserCallout
(
  P2VAR(uint32, AUTOMATIC, FOTA_CODE) totalLen
);

extern FUNC(Std_ReturnType, FOTA_CODE) Fota_DeriveKeyRequest_UserCallout
(
  uint8 *Lpu8_MetaDataBuffer,
  uint8 MDBlockId,
  uint32 KDFKeyId,
  uint32 KDFResultKeyId,
  uint32 Csm_Meta_Header_Length,
  uint32 Csm_Meta_SK_Length
);

extern FUNC(Std_ReturnType, FOTA_CODE) Fota_Use_EraseSwUnitSync(void);

extern FUNC(Std_ReturnType, FOTA_CODE) Fota_OutDelayTime_UserCallout(void);

extern FUNC(Fota_JobResultType_CallOut, FOTA_CODE) Fota_DualMemDownGradeChk_UserCallout(void);

extern FUNC(Fota_JobResultType_CallOut, FOTA_CODE) Fota_DualMemSwUnitsVerDependChk_UserCallout(void);

extern FUNC(Std_ReturnType, FOTA_CODE) Fota_SvcCheckVersion(uint8 *newVer, uint8 lengthNewVer,
                                           uint8 *currentVersion, uint8 lengthCurrent);

extern FUNC(Fota_JobResultType_CallOut, FOTA_CODE) Fota_SecureBootMacUpdate(void);

extern FUNC (Std_ReturnType, FOTA_CODE) Fota_ProcessReadActiveArea_UserCallout
(
  VAR(uint16, AUTOMATIC) InEcuSwUnit,
  VAR(uint8, AUTOMATIC) OpStatus,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpOut_MemoryArea,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpErrorCode
);

extern FUNC (Std_ReturnType, FOTA_CODE) Fota_ProcessActivate_UserCallout
(
  VAR(uint8, AUTOMATIC) InMemArea,
  VAR(uint16, AUTOMATIC) InEcuSwUnit,
  VAR(uint8, AUTOMATIC) OpStatus,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpErrorCode
);

extern FUNC (Std_ReturnType, FOTA_CODE) Fota_ProcessEraseTargetArea_UserCallout
(
  VAR(uint8, AUTOMATIC) InMemArea,
  VAR(uint16, AUTOMATIC) InEcuSwUnit,
  VAR(uint8, AUTOMATIC) OpStatus,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpOut_MemoryArea,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpErrorCode
);

extern FUNC(Std_ReturnType, FOTA_CODE) Fota_ProcessRequestDownload_UserCallout
(
  Dcm_OpStatusType OpStatus,
  uint8 DataFormatIdentifier,
  uint32 MemoryAddress,
  uint32 MemorySize,
  P2VAR(uint32, AUTOMATIC, FOTA_PRIVATE_DATA) LpBlockLength,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpErrorCode
);

extern FUNC(Dcm_ReturnWriteMemoryType, FOTA_CODE) Fota_ProcessTransferDataWrite_UserCallout
(
  Dcm_OpStatusType OpStatus,
  uint8 MemoryIdentifier /* Not Supported Argument */,
  uint32 MemoryAddress,
  uint32 MemoryWriteLen,
  P2CONST(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) pWriteData
);

extern FUNC (Std_ReturnType, FOTA_CODE) Fota_ProcessRequestTransferExit_UserCallout
(
  Dcm_OpStatusType OpStatus,
  P2VAR(uint8, AUTOMATIC, DCM_APPL_DATA) LpMemoryData,
  uint32* LulParameterRecordSize,
  P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, FOTA_PRIVATE_DATA)LpErrorCode
);

extern FUNC (Std_ReturnType, FOTA_CODE) Fota_ProcessVerify_UserCallout
(
  VAR(uint8, AUTOMATIC) InMemArea,
  VAR(uint16, AUTOMATIC) InEcuSwUnit,
  VAR(uint8, AUTOMATIC) OpStatus,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpOut_MemoryArea,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpErrorCode
);

extern FUNC (Std_ReturnType, FOTA_CODE) Fbl_SelectEntryPoint
(
  P2VAR(uint32, AUTOMATIC, FOTA_PRIVATE_DATA) Lu32_EntryPointAddress
);

extern FUNC (Std_ReturnType, FOTA_CODE) Fota_DualMemSwUnitsEraseChk_UserCallout
(
  VAR(uint8, AUTOMATIC) SwUnitId
);

extern FUNC (void, FOTA_CODE) Fota_GetAreaSyncState_UserCallout
(
  VAR(Fota_SyncStatType, AUTOMATIC) Fota_AreaSync_State
);

extern FUNC (Std_ReturnType, FOTA_CODE) Fota_Use_Sync_UserCallout(void);

/* Start Pfls user callout */
extern FUNC(Std_ReturnType, FOTA_CODE) Fota_PflsUseCallout
(
  VAR(uint32, AUTOMATIC) rul_MemoryInstance
);

extern FUNC (void, FOTA_CODE) Fota_PflsInit_UserCallout
(
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) Fota_Lu8_UseInternal
);

extern FUNC (void, FOTA_CODE) Fota_PflsDeinit_UserCallout
(
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) Fota_Lu8_UseInternal
);

extern FUNC (Std_ReturnType, FOTA_CODE) Fota_PflsCancelReq_UserCallout
(
  VAR(uint32, AUTOMATIC) rul_MemoryInstance
);

extern FUNC(Std_ReturnType, FOTA_CODE) Fota_PflsEraseRequest_UserCallout
(
  VAR(uint32, AUTOMATIC) rul_MemoryInstance,
  VAR(uint32, AUTOMATIC) areaAddress,
  VAR(uint32, AUTOMATIC) eraseLen
);

extern FUNC(Std_ReturnType, FOTA_CODE) Fota_PflsWriteRequest_UserCallout
(
  VAR(uint32, AUTOMATIC) rul_MemoryInstance,
  VAR(uint32, AUTOMATIC) rul_WriteStartAddr,
  P2CONST(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) rup_Write_buff,
  VAR(uint32, AUTOMATIC) rul_write_size
);

extern FUNC (Std_ReturnType, FOTA_CODE) Fota_PflsReadRequest_UserCallout
(
  VAR(uint32, AUTOMATIC) rul_MemoryInstance,
  VAR(uint32, AUTOMATIC) rul_ReadStartAddr,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) rup_Read_buff,
  VAR(uint32, AUTOMATIC) rul_read_size
);

extern FUNC (Std_ReturnType, FOTA_CODE) Fota_PflsSwapBankRequest_UserCallout
(
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) Fota_Lu8_UseInternal
);

extern FUNC (Std_ReturnType, FOTA_CODE) Fota_PflsResumeRequest_UserCallout
(
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) Fota_Lu8_UseInternal
);

extern FUNC (Std_ReturnType, FOTA_CODE) Fota_PflsSuspendRequest_UserCallout
(
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) Fota_Lu8_UseInternal
);

extern FUNC (Mem_76_Pfls_JobResultType_CallOut, FOTA_CODE) Fota_PflsGetJobResult_UserCallout
(
  VAR(uint32, AUTOMATIC) rul_MemoryInstance
);

extern FUNC (Std_ReturnType, FOTA_CODE) Fota_PflsGetActiveBank_UserCallout
(
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) pReadBank,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) Fota_Lu8_UseInternal
);

extern FUNC (Std_ReturnType, FOTA_CODE) Fota_PflsGetCovAddr_UserCallout
(
  VAR(uint32, AUTOMATIC) rul_MemoryInstance,
  VAR(Fota_HwSpSvAddrType_CallOut, AUTOMATIC) ren_Fota_HwSpSvAddrType,
  P2VAR(uint32, AUTOMATIC, FOTA_PRIVATE_DATA) rup_StdAddr,
  P2VAR(uint32, AUTOMATIC, FOTA_PRIVATE_DATA) rup_length
);

extern FUNC (Std_ReturnType, FOTA_CODE) Fota_PflsTgtAreaSet_UserCallout
(
  VAR(uint32, AUTOMATIC) rul_MemoryInstance,
  VAR(Fota_HwSpSvAddrType_CallOut, AUTOMATIC) rue_HwSpSvAddrType
);

extern FUNC (Std_ReturnType, FOTA_CODE) Fota_PflsGetFlashAlignment_UserCallout
(
  VAR(uint32, AUTOMATIC) rul_MemoryInstance,
  P2VAR(uint32, AUTOMATIC, FOTA_PRIVATE_DATA) rup_AlineVal
);

extern FUNC (Std_ReturnType, FOTA_CODE) Fota_PflsGetSectorSize_UserCallout
(
  VAR(uint32, AUTOMATIC) rul_MemoryInstance,
  P2VAR(uint32, AUTOMATIC, FOTA_PRIVATE_DATA) rup_AlineVal,
  VAR(uint32, AUTOMATIC) address
);

extern FUNC (Std_ReturnType, FOTA_CODE) Fota_PostCheckMemory_UserCallout
(
  VAR(uint8, AUTOMATIC) InMemArea,
  VAR(uint16, AUTOMATIC) InEcuSwUnit,
  VAR(uint8, AUTOMATIC) OpStatus,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpOut_MemoryArea,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpErrorCode
);

extern FUNC (Std_ReturnType, FOTA_CODE) Fota_SingleMemDependencyVersionCheck_UserCallout
(
  Fota_SvcOrVerifyKeyType option
);

extern FUNC(uint32, FOTA_CODE) Fota_Gpt_Get_Counter_UserCallout(void);
extern FUNC(void, FOTA_CODE) Fota_Gpt_Start_UserCallout(void);
extern FUNC(void, FOTA_CODE) Fota_Gpt_Stop_UserCallout(void);
extern FUNC(uint32, FOTA_CODE) Fota_Get_GptTimeElaspsed_UserCallout(uint32 pre, uint32 cur);
extern FUNC(boolean, FOTA_CODE) Fota_Gpt_IsApplied_UserCallout(void);

/* End Pfls user callout */

#endif /* #ifdef FOTA_INTEGRATION_SINGLEMEM_PLATFORM */

#endif /* FOTA_USER_CALLOUTS_H */

/* polyspace-end MISRA-C3:20.9 [Justified:Low] "Not a defect" */
/* polyspace-end MISRA-C3:D4.9,2.2 [Justified:Low] "use function like-macro for reduce execution time and stack" */
/* polyspace-end MISRA-C3:11.4 [Justified:Low] "The integer value represents the register address. It should be casted to an address so that
* the register value can be read via the address" */
/*******************************************************************************
**                                End of File                                 **
*******************************************************************************/
