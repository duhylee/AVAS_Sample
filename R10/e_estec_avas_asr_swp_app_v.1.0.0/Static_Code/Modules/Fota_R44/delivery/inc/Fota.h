/*******************************************************************************
**                                                                            **
**  (C) 2022 HYUNDAI AUTOEVER Corp.                                           **
**  Confidential Proprietary Information. Distribution Limited.               **
**  Do Not Copy Without Prior Permission                                      **
**                                                                            **
**  SRC-MODULE: FOTA.h                                                        **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR FOTA                                                  **
**                                                                            **
**  PURPOSE   : Provides all marcos and definitions for internal module       **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: no                                           **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date          By             Description                         **
********************************************************************************
** 2.1.2.0   31-Jul-2025   YSShin         #CP44STD-3038                       **
** 2.1.0.0   30-Apr-2025   HJOh           #CP44-9195                          **
** 2.0.0.0   31-Dec-2024   ThanhTVP2      #CP44-12051                         **
** 1.1.1.0   19-Jul-2024   KJShim         #CP44-9249, #CP44-8822, #CP44-7803  **
**                         KhanhHC        #CP44-8128, #CP44-9351              **
*******************************************************************************/
#ifndef FOTA_H
#define FOTA_H
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Std_Types.h"
#include "Fota_IntTypes.h"
#include "Dcm_Types.h"
#include "Fota_Types.h"
#include "string.h"
#include "Fota_IntFunc.h"
#include "SchM_Fota.h"

#if (FOTA_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"                  /* DET module header */
#endif
/*******************************************************************************
**                        Service IDs                                         **
*******************************************************************************/

#define FOTA_INSTANCE_ID                              ((uint8)0x00)

#define FOTA_PROCESS_ACTIVATE_SINGLE_MEM_SID          ((uint8)0x01)
#define FOTA_PROCESS_ACTIVATE_DUAL_MEM_SID            ((uint8)0x02)
#define FOTA_PROCESS_ERASE_TARGET_AREA_SID            ((uint8)0x03)
#define FOTA_PROCESS_VERIFY_GEN_ONE_SID               ((uint8)0x04)
#define FOTA_PROCESS_VERIFY_GEN_TWO_SID               ((uint8)0x05)

#define FOTA_GET_VERSION_INFO_SID                     ((uint8)0x06)
#define FOTA_AREA_SYNC_MAIN_SID                       ((uint8)0x07)
#define FOTA_VALIDATE_METADATA_SID                    ((uint8)0x08)
#define FOTA_PROCESS_METADATA_SID                     ((uint8)0x09)
#define FOTA_DERIVE_KEY_SID                           ((uint8)0x0A)

#define FOTA_DECRYPT_START_SID                        ((uint8)0x0B)
#define FOTA_DECRYPT_UPDATE_SID                       ((uint8)0x0C)
#define FOTA_DECRYPT_FINISH_SID                       ((uint8)0x0D)
#define FOTA_FREE_DECRYPT_PROCESSING_SID              ((uint8)0x0E)
#define FOTA_START_FINISH_UPDATE_SID                  ((uint8)0x0F)
#define FOTA_START_CHECK_MEMORY_SID                   ((uint8)0x10)

#define FOTA_START_CHECK_PROGRAMMING_DEPENDENCY_SID   ((uint8)0x11)
#define FOTA_START_READ_ACTIVE_AREA_SID               ((uint8)0x12)
#define FOTA_START_SWAP_ACTIVE_AREA_SID               ((uint8)0x13)
#define FOTA_START_ERASE_TARGET_AREA_SID              ((uint8)0x14)
#define FOTA_START_ERASE_MEMORY_SID                   ((uint8)0x15)

#define FOTA_USER_CALL_OUT_PROCESSING_SID             ((uint8)0x16)
#define FOTA_META_DATA_PROCESSING_SID                 ((uint8)0x17)
#define FOTA_VALIDATE_MEMORY_AREA_SID                 ((uint8)0x18)

#define FOTA_GET_MEM_INSTANCE_BY_SW_UNIT_SID          ((uint8)0x19)
#define FOTA_GET_SW_UNIT_BY_LABEL_SID                 ((uint8)0x1A)
#define FOTA_GET_SOFTWARE_MODULE_BLK_BY_SW_TYPE_SID   ((uint8)0x1B)
#define FOTA_GET_SOFTWARE_MODULE_BLK_BY_RUN_AREA_SID  ((uint8)0x1C)

#define FOTA_VALIDATE_ADDRESS_LENGTH_ALIGNMENT_SID    ((uint8)0x1D)
#define FOTA_CHECK_ALL_SW_UNIT_VERSION_CHECK_SID      ((uint8)0x1E)
#define FOTA_MAIN_VERSION_CHECK_SID                   ((uint8)0x1F)
#define FOTA_SVC_ERASE_BLK_SID                        ((uint8)0x20)
#define FOTA_SVC_RECOVERY_BLK_SID                     ((uint8)0x21)

#define FOTA_SVC_UPDATE_BLK_SID                       ((uint8)0x22)
#define FOTA_SVC_VERIFY_AND_COPY_BLK_SID              ((uint8)0x23)
#define FOTA_VERSION_CHECK_DOWNGRADE_SID              ((uint8)0x24)
#define FOTA_JOB_VERIFY_PROCESS_SID                   ((uint8)0x25)

#define FOTA_PROCESS_READ_ACTIVE_AREA_SID             ((uint8)0x26)
#define FOTA_PROCESS_REQUEST_DOWNLOAD_SID             ((uint8)0x27)
#define FOTA_PROCESS_REQUEST_TRANSFER_EXIT_SID        ((uint8)0x28)
#define FOTA_PROCESS_TRANSFER_DATA_WRITE_SID          ((uint8)0x29)
#define FOTA_MAIN_FUNCTION_SID                        ((uint8)0x2A)

#define FOTA_LZMA_CODE_FLASH_WRITE_MAIN_SID           ((uint8)0x2B)
#define FOTA_LZMA_WRITE_REQUEST_SID                   ((uint8)0x2C)
#define FOTA_LZMA_DECOMP_SET_DATA_FIRST_SID           ((uint8)0x2D)
#define FOTA_LZMA_DECOMP_SET_DATA_CONSEQUTE_SID       ((uint8)0x2E)
#define FOTA_LZMA_DECOMP_GET_DATA_SID                 ((uint8)0x2F)


#define FOTA_SIGNATURE_BLOCK_LENGTH                   ((uint16)0x0108U)
/*******************************************************************************
**                      DET Error Codes                                       **
*******************************************************************************/

/*******************************************************************************
**                     Macros                                                 **
*******************************************************************************/
#define FOTA_MEMCPY(dst, src, size)              (memcpy((dst), (src), (size)))
#define FOTA_MEMSET(dst, src, size)              (memset((dst), (src), (size)))
#define FOTA_UNUSED_PTR(x)                        do { \
                                                    if((x) != NULL_PTR) {} \
                                                  } while(0)
#ifndef FOTA_UNUSED                              /* Check for unused parameter
                                                                      warnings*/
  #define FOTA_UNUSED(variable) (void) variable
#endif

#define CMPMETHODCHECK(x)                         ((uint8)x&0xF0U)
#define LZMA                                      0xA0U
#define NO_CMP_METHOD                             0x00U

/*******************************************************************************
**                     Global Data Types                                      **
*******************************************************************************/

/*******************************************************************************
**                     Global Data                                            **
*******************************************************************************/
extern Fota_RetransferType Fota_Retransfer;

/*******************************************************************************
**                     Function Prototypes                                    **
*******************************************************************************/
	
#define FOTA_START_SEC_CODE
#include "MemMap.h"

extern FUNC(void, FOTA_CODE) Fota_MainFunction(void);

#define FOTA_STOP_SEC_CODE
#include "MemMap.h"

#define Fota_START_SEC_CODE
#include "Fota_MemMap.h"

extern FUNC(void, FOTA_CODE) Fota_Init(void);

extern FUNC(void, FOTA_CODE) Fota_DeInit(void);

extern FUNC (Std_ReturnType, FOTA_CODE) Fota_ProcessReadActiveArea
(
  VAR(uint16, AUTOMATIC) InEcuSwUnit,
  VAR(uint8, AUTOMATIC) OpStatus,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpOut_MemoryArea,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpErrorCode
);

#if ((FOTA_IMPLEMENTATION_RULE == FOTA_OTA_ES98765_02) &&\
  (FOTA_MCU_MEMORY_ACCESS_TYPE == FOTA_SINGLE_TYPE))
extern FUNC (Std_ReturnType, FOTA_CODE) Fota_ProcessActivateSingleMem
(
  VAR(uint8, AUTOMATIC) InMemArea,
  VAR(uint16, AUTOMATIC) InEcuSwUnit,
  VAR(uint8, AUTOMATIC) OpStatus,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpErrorCode
);
#endif

#if (FOTA_MCU_MEMORY_ACCESS_TYPE!=FOTA_SINGLE_TYPE)
extern FUNC (Std_ReturnType, FOTA_CODE) Fota_ProcessActivateDualMem
(
  VAR(uint8, AUTOMATIC) InMemArea,
  VAR(uint16, AUTOMATIC) InEcuSwUnit,
  VAR(uint8, AUTOMATIC) OpStatus,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpErrorCode
);
#endif

extern FUNC (Std_ReturnType, FOTA_CODE) Fota_ProcessEraseTargetArea
(
  VAR(uint8, AUTOMATIC) InMemArea,
  VAR(uint16, AUTOMATIC) InEcuSwUnit,
  VAR(uint8, AUTOMATIC) OpStatus,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpOut_MemoryArea,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpErrorCode
);

extern FUNC(Std_ReturnType, FOTA_CODE) Fota_ProcessRequestDownload(
  Dcm_OpStatusType OpStatus,
  uint8 DataFormatIdentifier,
  uint32 MemoryAddress,
  uint32 MemorySize,
  P2VAR(uint32, AUTOMATIC, FOTA_PRIVATE_DATA) LpBlockLength,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpErrorCode
);

extern FUNC(Dcm_ReturnWriteMemoryType, FOTA_CODE) Fota_ProcessTransferDataWrite
(
  Dcm_OpStatusType OpStatus,
  uint8 MemoryIdentifier /* Not Supported Argument */,
  uint32 MemoryAddress,
  uint32 MemoryWriteLen,
  P2CONST(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) pWriteData
);

extern FUNC (Std_ReturnType, FOTA_CODE) Fota_ProcessRequestTransferExit
(
  Dcm_OpStatusType OpStatus,
  P2VAR(uint8, AUTOMATIC, DCM_APPL_DATA) LpMemoryData,
  uint32* LulParameterRecordSize,
  P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, FOTA_PRIVATE_DATA)LpErrorCode
);

#if (FOTA_IMPLEMENTATION_RULE == FOTA_OTA_ES98765_01)
extern FUNC (Std_ReturnType, FOTA_CODE) Fota_ProcessVerifyGenOne
(
  VAR(uint8, AUTOMATIC) InMemArea,
  VAR(uint16, AUTOMATIC) InEcuSwUnit,
  VAR(uint8, AUTOMATIC) OpStatus,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpOut_MemoryArea,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpErrorCode
);
#endif

#if (FOTA_IMPLEMENTATION_RULE == FOTA_OTA_ES98765_02)
extern FUNC (Std_ReturnType, FOTA_CODE) Fota_ProcessVerifyGenTwo
(
  VAR(uint8, AUTOMATIC) InMemArea,
  VAR(uint16, AUTOMATIC) InEcuSwUnit,
  VAR(uint8, AUTOMATIC) OpStatus,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpOut_MemoryArea,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpErrorCode
);
#endif

extern FUNC (Std_ReturnType, FOTA_CODE) Fota_ProcessAreaDataSync
(
  VAR(uint8, AUTOMATIC) OpStatus,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpErrorCode
);


#if (FOTA_VERSION_INFO_API == STD_ON)
extern FUNC(void, FOTA_CODE) Fota_GetVersionInfo(P2VAR(Std_VersionInfoType, AUTOMATIC,
    FOTA_PRIVATE_DATA) versioninfo);
#endif

#define Fota_STOP_SEC_CODE
#include "Fota_MemMap.h"

#endif /* FOTA_H */
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
