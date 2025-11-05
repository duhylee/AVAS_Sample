/*******************************************************************************
**                                                                            **
**  (C) 2022 HYUNDAI AUTOEVER Corp.                                           **
**  Confidential Proprietary Information. Distribution Limited.               **
**  Do Not Copy Without Prior Permission                                      **
**                                                                            **
**  SRC-MODULE: Fota_Types.h                                                  **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR FOTA                                                  **
**                                                                            **
**  PURPOSE   : Provides all of the user type definitions                     **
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
** 2.0.0.0   31-Dec-2024   ThanhTVP2      #CP44-12051                         **
** 1.1.1.0   19-Jul-2024   KhanhHC        #CP44-8128, #CP44-9351              **
** 1.0.0.0   28-Dec-2022   VuPH6          Initial version                     **
*******************************************************************************/
#ifndef FOTA_TYPES_H
#define FOTA_TYPES_H
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/
/* Error Id for valid check argument of function */
#define FOTA_E_NULL_POINTER                                   ((uint8)0x00)
#define FOTA_E_BLOCKID_INVALID                                ((uint8)0x01)
#define FOTA_E_ADDRESS_INVALID                                ((uint8)0x02)
#define FOTA_E_ADDRESS_LENGTH_INVALID                         ((uint8)0x03)

/* Error Id for memory function */
#define FOTA_E_ERASE_REQUEST_FAILED                           ((uint8)0x04)
#define FOTA_E_ERASE_RESULT_FAILED                            ((uint8)0x05)
#define FOTA_E_ERASE_JOB_FAILED                               ((uint8)0x06)
#define FOTA_E_ERASE_SWUNIT_WAIT_CNT_FAILED                   ((uint8)0x07)
#define FOTA_E_WRITE_REQUEST_FAILED                           ((uint8)0x08)
#define FOTA_E_WRITE_FW_REQUEST_FAILED                        ((uint8)0x09)
#define FOTA_E_WRITE_SIG_REQUEST_FAILED                       ((uint8)0x0A)
#define FOTA_E_WRITE_VERIFY_KEY_CHECK_FAILED                  ((uint8)0x0B)
#define FOTA_E_WRITE_JOB_FAILED                               ((uint8)0x0C)
#define FOTA_E_WRITE_FW_JOB_FAILED                            ((uint8)0x0D)
#define FOTA_E_WRITE_SIG_JOB_FAILED                           ((uint8)0x0E)
#define FOTA_E_WRITE_MAGIC_KEY_JOB_FAILED                     ((uint8)0x0F)
#define FOTA_E_WRITE_CHECK_FAILED                             ((uint8)0x10)
#define FOTA_E_WRITE_METADATA_REQUEST_FAILED                  ((uint8)0x11)
#define FOTA_E_WRITE_VERIFY_KEY_REQUEST_FAILED                ((uint8)0x12)
#define FOTA_E_WRITE_FW_WAIT_CNT_FAILED                       ((uint8)0x13)
#define FOTA_E_WRITE_SIG_WAIT_CNT_FAILED                      ((uint8)0x14)

/* Error Id for verification process */
#define FOTA_E_VERIFY_JOB_FAILED                              ((uint8)0x15)
#define FOTA_E_VERIFY_SWAP_JOB_FAILED                         ((uint8)0x16)
#define FOTA_E_VERIFY_ERASE_JOB_FAILED                        ((uint8)0x17)
#define FOTA_E_VERIFY_CSM_START_FAILED                        ((uint8)0x18)
#define FOTA_E_VERIFY_CSM_UPDATE_FAILED                       ((uint8)0x19)
#define FOTA_E_VERIFY_CSM_FINIISH_FAILED                      ((uint8)0x1A)

/* Error Id for software version check from Fota.c */
#define FOTA_E_SVC_ERASE_CHECK_FAILED                         ((uint8)0x1B)
#define FOTA_E_SVC_UPDATE_REQUEST_FAILED                      ((uint8)0x1C)
#define FOTA_E_SVC_UPDATE_HEADER_FAILED                       ((uint8)0x1D)
#define FOTA_E_SVC_UPDATE_TRAILER_FAILED                      ((uint8)0x1E)
#define FOTA_E_SVC_RECOVERY_TRAILER_FAILED                    ((uint8)0x1F)
#define FOTA_E_SVC_ERASE_LENGTH_INVALID                       ((uint8)0x20)

/* Other memory-related error codes */
#define FOTA_E_PFLS_SWAP_BANK_FAILED                          ((uint8)0x21)
#define FOTA_E_PFLS_ERASE_REQUEST_FAILED                      ((uint8)0x22)
#define FOTA_E_PFLS_GET_ACTIVE_BANK_FAILED                    ((uint8)0x23)
#define FOTA_E_PFLS_GET_SECTOR_SIZE_FAILED                    ((uint8)0x24)
#define FOTA_E_PFLS_GET_ACTIVE_BANK_MISMATCHED                ((uint8)0x25)

#define FOTA_E_MAC_UPDATE_RESULT_FAILED                       ((uint8)0x26)

#define FOTA_E_SVC_INIT_FAILED                                ((uint8)0x27)
#define FOTA_E_SVC_SW_UNIT_FAILED                             ((uint8)0x28)
#define FOTA_E_PROGRAMING_SW_UNIT_ID_FAILED                   ((uint8)0x29)
#define FOTA_E_GET_SW_UNIT_ID_FAILED                          ((uint8)0x2A)
#define FOTA_E_GET_SW_MODULE_FAILED                           ((uint8)0x2B)
#define FOTA_E_GET_TARGET_PARTITION_FAILED                    ((uint8)0x2C)
#define FOTA_E_GET_TARGET_PARTITION_MISMATCHED                ((uint8)0x2D)
#define FOTA_E_MEMORY_ACCESS_TYPE_IMPLEMENTATION_RULE_INVALID ((uint8)0x2E)

#define FOTA_E_VERIFY_KEY_SW_UNIT_ID_FAILED                   ((uint8)0x2F)
#define FOTA_E_STORAGE_FAILED                                 ((uint8)0x30)

#define FOTA_E_CHECK_STATE_FAILED                             ((uint8)0x31)
#define FOTA_E_CHECK_DOWNLOAD_STATE_FAILED                    ((uint8)0x32)

#define FOTA_E_VALIDATE_META_FAILED                           ((uint8)0x33)
#define FOTA_E_VALIDATE_MEMORY_AREA_FAILED                    ((uint8)0x34)
#define FOTA_E_MEMORY_INSTANCE_FAILED                         ((uint8)0x35)
#define FOTA_E_PROCESS_META_FAILED                            ((uint8)0x36)
#define FOTA_E_USER_CALL_OUT_FAILED                           ((uint8)0x37)
#define FOTA_E_DIAG_CMD_SEQ_FAILED                            ((uint8)0x38)
#define FOTA_E_TRANSFER_DATA_AFTER_REQUEST_OFF                ((uint8)0x39)
#define FOTA_E_CHECK_JOB_FAIL                                 ((uint8)0x3A)
#define FOTA_E_DOWNLOAD_STATE_INVALID                         ((uint8)0x3B)
#define FOTA_E_OPSTATUS_INVALID                               ((uint8)0x3C)
#define FOTA_E_OPSTATUS_CANCEL                                ((uint8)0x3D)
#define FOTA_E_DATA_FORMAT_IDENTIFIER_INVALID                 ((uint8)0x3E)

#define FOTA_E_STD_ALT_FW_PFLS_COMPARE_FAILED                 ((uint8)0x3F)
#define FOTA_E_STD_ALT_SIG_PFLS_COMPARE_FAILED                ((uint8)0x40)

/* Error Id for software version check from Fota_SoftwareVersionCheck.c */
#define FOTA_E_SVC_ERASE_REQUEST_FAILED                       ((uint8)0x41)
#define FOTA_E_SVC_WRITE_REQUEST_FAILED                       ((uint8)0x42)
#define FOTA_E_SVC_CRC_CHECK_FAILED                           ((uint8)0x43)
#define FOTA_E_SVC_MEM_JOB_FAILED                             ((uint8)0x44)
#define FOTA_E_SVC_DOWNGRADE_DETECT                           ((uint8)0x45)
#define FOTA_E_BLK_UPDATE_FAIL                                ((uint8)0x46)

/* Error Id for secure flash 2.0 */
#define FOTA_E_DECRYPT_START_FAILED                           ((uint8)0x47)
#define FOTA_E_DECRYPT_UPDATE_FAILED                          ((uint8)0x48)
#define FOTA_E_DECRYPT_FINISH_FAILED                          ((uint8)0x49)
#define FOTA_E_DERIVE_KEY_FAILED                              ((uint8)0x4A)
#define FOTA_E_FREE_DECRYPT_PROCESSING_FAILED                 ((uint8)0x4B)

/* Error Id for downgrade check from Fota.c */
#define FOTA_E_DUALMEM_DOWNGRADE_DETECT                       ((uint8)0x4C)
#define FOTA_E_SW_UNIT_DEPENDENCY_FAILED                      ((uint8)0x4D)

/* Error Id for LZMA Decompress*/
#define FOTA_E_LZMA_INIT_FAILED                               ((uint8)0x4E)
#define FOTA_E_LZMA_UNINIT                                    ((uint8)0x4F)
#define FOTA_E_LZMA_SEQUENCE_ERR                              ((uint8)0x50)
#define FOTA_E_LZMA_DECOMP_FAILED                             ((uint8)0x51)
#define FOTA_E_LZMA_DECODE_BUF_FAILED                         ((uint8)0x52)
#define FOTA_E_LZMA_SET_FIRST_SEQ_DATA_FAILED                 ((uint8)0x53)
#define FOTA_E_LZMA_SET_CONSECUTE_DATA_FAILED                 ((uint8)0x54)
#define FOTA_E_LZMA_MAX_CALLCNT_ERR                           ((uint8)0x55)
#define FOTA_E_LZMA_PFLS_WRITE_FAILED                         ((uint8)0x56)
#define FOTA_E_LZMA_LENGTH_CHK_FAILED                         ((uint8)0x57)
#define FOTA_E_LZMA_WRITE_STAT_ERR                            ((uint8)0x58)
/*******************************************************************************
**                      Function Prototypes                                   **
*******************************************************************************/

#endif /* FOTA_TYPES_H */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
