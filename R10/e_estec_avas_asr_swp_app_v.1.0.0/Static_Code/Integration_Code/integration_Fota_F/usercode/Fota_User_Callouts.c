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
** 1.1.9.0     07-Jul-2025   YWJung       CP44STD-4182                        **
** 1.1.8.0     30-Jun-2025   JSChoi       CP44STD-3086                        **
**                           JSKang       CP44STD-3073, CP44STD-3098          **
** 1.1.7.0_HF1 22-May-2025   LMT          CP44STD-4583                        **
** 1.1.7.0	   28-Jan-2025   JSKang       CP44STD-1660, CP44STD-1663,         **
**                                        CP44STD-1665                        **
** 1.1.6.0	   14-Apr-2025   KJShim       CP44-15734                          **
** 1.1.5.0	   02-Jan-2025   JSKang       CP44-16199, CP44-16200              **
** 1.1.4.0	   16-Dec-2024   KJShim       CP44-15734                          **
** 1.1.3.0     30-Nov-2024   HJOh         CP44-9336, CP44-14684               **
** 1.1.2.0     04-Oct-2024   MGPark       CP44-9458                           **
**                           HJOh         CP44-10838, CP44-10841              **
** 1.1.1.0     30-Sep-2024   MGPark       CP44-10933                          **
**                           HJOh         CP44-10837                          **
** 1.1.0.0     14-May-2024   HJOh         CP44-5056, CP44-6871                **
**                           JYS          CP44-7948                           **
** 1.0.5.0     20-Sep-2024   YWJung       CP44-10580                          **
** 1.0.4.0     21-Aug-2024   JSKang       CP44-11940                          **
** 1.0.2.0     10-Jan-2024   JYS          CP44-3725                           **
** 1.0.0.0     31-Oct-2023   Autoever     Initial Version                     **
*******************************************************************************/

/*******************************************************************************
**                              Include Section                               **
*******************************************************************************/
/* polyspace-begin MISRA-C3:20.9 [Justified:Low] "Not a defect" */
/* polyspace-begin CODE-METRIC:VG,LEVEL,PATH,FXLN,PARAM [Justified:Low] "Conditional Pass : User Code" */
/* polyspace-begin CWE:128,704 [Not a defect:Low] "Not a defect" */ 
#include "Fota_User_Callouts.h"
#include "Fota_MagicKeyMgr.h"

#ifndef FOTA_INTEGRATION_SINGLEMEM_PLATFORM

#include "Std_Types.h"
#include "Fota_Globals.h"
#include "Fota_PflsInterface.h" /* for S32k3 SecureBoot */
#include "Fota_Verify.h"
#include "Csm.h"
#include "Fota_Cfg.h"
#include "Fota_IntFunc.h"
#include "Fota.h"
#include "Fota_NonMmuSubFunc.h"
#if (FOTA_STD_ON == FOTA_SF20_ENABLE)
#include "Fota_Decrypt.h"
#if (HWRESOURCE_VENDOR(HWRESOURCE_NXP))
#include "Crypto_Cfg.h"
#include "Crypto_Util.h"
#include "Crypto.h"
#include "Crypto_ASRExtension.h"
#include "Hse_Ip.h"
#else
#include "Hsm_HostAPI.h"
#include "SecurityApp_SecureBoot.h"
#endif
#endif
#if HWRESOURCE_FAMILY(HWRESOURCE_SPC58XH)
#include "Mcu.h"
#include "Mcu_LLD.h"
#include "Mcu_MagicCarpet_LLD.h"
#endif

#include "Rte_Type.h"
#include "EcuM.h"
#include "Dcm.h"

#if ((HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX)) ||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX)))
#include "arm_ghs.h"
#endif

#if (FOTA_RCRRP_PROCESS_BY_GPT == STD_ON)
  #include "Gpt.h"
#endif
/*******************************************************************************
**                             Macro Definition                               **
*******************************************************************************/
#if (FOTA_STD_ON == FOTA_SF20_ENABLE)
  #if (HWRESOURCE_VENDOR(HWRESOURCE_NXP))
  #define SEC_SF_PBKDF2_ENCRYPT_KEY                                           (CryptoConf_CryptoKey_PBKDF2_Encrypt_Key)                 /*Crypto_Cfh.h*/
  #define SEC_SF_PBKDF2_DECRYPT_KEY                                           (CryptoConf_CryptoKey_PBKDF2_Decrypt_Key)                 /*Crypto_Cfh.h*/
  #define SEC_SF_PBKDF2_SOURCE_KEY_PSK_OFFSET                                 (CryptoConf_CryptoKey_PBKDF2_Source_Key_PSK0)             /*Crypto_Cfh.h*/
  #define SEC_SF_PBKDF2_EXTRACTED_ELEMENT                                     (CryptoConf_CryptoKeyElement_PBKDF2_ExtractedKey)         /*Crypto_Cfh.h*/
  #define SEC_SF_PBKDF2_TARGET_ELEMENT                                        (CryptoConf_CryptoKeyElement_PBKDF2_Target_Key)           /*Crypto_Cfh.h*/
  #define KEY_SIZE                                                            16U
  #else
    #if defined(DUMMY_HAEHSMDRIVER_H)
    #define KEY_SIZE                    16U
    #endif
  #endif
#endif

#if ((FOTA_DOWNGRADE_PROTECTION_SINGLE == STD_ON) &&\
  (FOTA_MCU_MEMORY_ACCESS_TYPE == FOTA_SINGLE_TYPE))
typedef enum
{
  FOTA_VERSION_CHECK_CALLOUT_EQUAL = 0,
  FOTA_VERSION_CHECK_CALLOUT_SMALLER,
  FOTA_VERSION_CHECK_CALLOUT_GREATER
} Fota_VersionCompareCallOutType;
#endif

/* polyspace-begin MISRA-C3:2.2 [Not a defect:Low] "No Impact of this rule violation" */

/*******************************************************************************
**                            Global Data Types                               **
*******************************************************************************/

/*******************************************************************************
**                              Global Data                                   **
*******************************************************************************/

const uint8 Fota_MetadataBlock_Length_64[4] =
{ 0x00, 0x00, 0x00, 0x40 };

const uint8 Fota_MetadataBlock_Length_32[1] =
{ 0x38 };

const uint8 Fota_MetadataBlock_Delimiter[4] =
{ 0x3B, 0x49, 0x0C, 0x30 };

const uint8 Sec_Gau8_Signature_Length[4] =
{ 0x00, 0x00, 0x01, 0x00 };

const uint8 Sec_Gau8_Asims_Delimiter[FBL_SIGN_ASIMS_DELIMITER_NUM][4] =
{
  /* aSIMS Delimiter */
  {0x3B, 0x49, 0x21, 0x1B},

  {0x3B, 0x49, 0x1B, 0x21},

  {0x3B, 0x49, 0x22, 0x2B},

  {0x3B, 0x49, 0x2B, 0x22},

  {0x3B, 0x49, 0x23, 0x3B},

  {0x3B, 0x49, 0x3B, 0x23},

  {0x3B, 0x49, 0x24, 0x4B},

  {0x3B, 0x49, 0x4B, 0x24}
};

const uint8 Sec_Gau8_Fst_Delimiter[FBL_SIGN_FST_DELIMITER_NUM][4] =
{
  /* FST Delimiter */
  {0x3B, 0x49, 0x31, 0x1C},

  {0x3B, 0x49, 0x1C, 0x31},

  {0x3B, 0x49, 0x32, 0x2C},

  {0x3B, 0x49, 0x2C, 0x32},

  {0x3B, 0x49, 0x33, 0x3C},

  {0x3B, 0x49, 0x3C, 0x33},

  {0x3B, 0x49, 0x34, 0x4C},

  {0x3B, 0x49, 0x4C, 0x34},

  {0x3B, 0x49, 0x35, 0x5C},

  {0x3B, 0x49, 0x5C, 0x35}
};

/* ASIMs public key*/
const uint8 Fota_Sec_Gau8_ImageServPubKeyAsims[SEC_RSA_PUBLIC_KEY_MODULUS_LENGTH + 4U] = {
  /* Modulus N*/
  /* Need to change only modulus when user get the publickey to verify */
  0xB4U, 0xD0U, 0x84U, 0xE9U, 0x8CU, 0x88U, 0x50U, 0x7CU, 0x20U, 0x01U, 0x18U, 0x37U, 0xD8U, 0x43U, 0xC0U, 0xE4U,
  0xE1U, 0x0AU, 0x99U, 0xC7U, 0x52U, 0x20U, 0x28U, 0x3FU, 0xABU, 0x74U, 0x74U, 0xCDU, 0x87U, 0xBAU, 0x84U, 0xBFU,
  0xC2U, 0xE7U, 0xADU, 0x2CU, 0xB4U, 0xCCU, 0xF0U, 0xC3U, 0xABU, 0x1EU, 0x5CU, 0xEAU, 0x14U, 0x45U, 0x6BU, 0x8CU,
  0xDCU, 0xE7U, 0xCEU, 0xA1U, 0x1EU, 0x36U, 0xD9U, 0xE7U, 0xFDU, 0xA4U, 0x1AU, 0xD4U, 0x16U, 0x82U, 0xD3U, 0x47U,
  0xE8U, 0x5EU, 0xDBU, 0x9BU, 0x6DU, 0x00U, 0xFDU, 0xC8U, 0x15U, 0x14U, 0xB3U, 0xE8U, 0xB4U, 0x7EU, 0xECU, 0x2CU,
  0xFEU, 0xB7U, 0xFDU, 0x9FU, 0x30U, 0xBCU, 0x22U, 0x80U, 0x63U, 0xC2U, 0x40U, 0x7FU, 0x55U, 0x34U, 0x4BU, 0x04U,
  0x65U, 0xFFU, 0xD2U, 0x53U, 0xEFU, 0x89U, 0xBEU, 0xE3U, 0x5CU, 0xCBU, 0xA8U, 0x54U, 0x34U, 0xD5U, 0xB5U, 0xAAU,
  0x92U, 0x9AU, 0xB9U, 0x22U, 0x2EU, 0x67U, 0x3AU, 0xF4U, 0x2AU, 0x7FU, 0x48U, 0xA8U, 0xE5U, 0x88U, 0x85U, 0x07U,
  0x16U, 0xC4U, 0x37U, 0x4DU, 0xC3U, 0x51U, 0x2FU, 0x65U, 0x29U, 0x39U, 0xCEU, 0x3CU, 0x7BU, 0x0BU, 0x8CU, 0xE5U,
  0x50U, 0x15U, 0x3EU, 0xAEU, 0xEFU, 0xA3U, 0x0BU, 0xCEU, 0x18U, 0xF8U, 0x00U, 0x20U, 0x35U, 0xC6U, 0x37U, 0x78U,
  0x2EU, 0xA7U, 0x5CU, 0xDAU, 0x79U, 0x80U, 0xB5U, 0xB8U, 0x09U, 0xDFU, 0x1EU, 0x0FU, 0x0FU, 0xE4U, 0xC4U, 0x62U,
  0xA0U, 0x4EU, 0x6CU, 0x33U, 0x1CU, 0x07U, 0x2EU, 0x18U, 0x06U, 0x6EU, 0xE6U, 0x9EU, 0x23U, 0x89U, 0xEDU, 0x7AU,
  0x23U, 0x4AU, 0xC4U, 0xA1U, 0xA3U, 0xF5U, 0x11U, 0xCAU, 0x5DU, 0x84U, 0x13U, 0x9FU, 0xC2U, 0x63U, 0xB9U, 0x14U,
  0xFCU, 0x75U, 0x58U, 0x51U, 0x52U, 0xEDU, 0x77U, 0xF7U, 0xE1U, 0x3FU, 0x69U, 0xC1U, 0x72U, 0xEBU, 0xF1U, 0xD3U,
  0x3EU, 0x57U, 0x51U, 0x91U, 0xBCU, 0x19U, 0x13U, 0xA5U, 0x89U, 0xBAU, 0x0CU, 0x81U, 0x14U, 0x45U, 0xFFU, 0x77U,
  0x32U, 0xE3U, 0x44U, 0xC4U, 0x3BU, 0xF5U, 0x50U, 0x4CU, 0x48U, 0xE7U, 0x7BU, 0xF8U, 0xB2U, 0xA6U, 0xB5U, 0x9BU,

  /* Exponent E*/
    0x01, 0x00, 0x01, 0x00
};

/* User must changes this to use FST public key*/
const uint8 Fota_Sec_Gau8_ImageServPubKeyFst[SEC_RSA_PUBLIC_KEY_MODULUS_LENGTH + 4U] = {
  /* Modulus N*/
  /* Need to change only modulus when user get the publickey to verify */
  0xD6U, 0xE5U, 0xA8U, 0xD3U, 0x44U, 0x70U, 0x98U, 0xD3U, 0x44U, 0xBEU, 0x8EU, 0x7AU, 0x60U, 0x4BU, 0x96U, 0x2FU,
  0x14U, 0x89U, 0x4EU, 0x59U, 0xEBU, 0xCCU, 0xA7U, 0xC6U, 0x1CU, 0x2CU, 0x2BU, 0x1AU, 0x3CU, 0x1FU, 0x8EU, 0xB2U,
  0xCCU, 0xD7U, 0x67U, 0x5EU, 0x6DU, 0xF2U, 0x3CU, 0x20U, 0x5FU, 0xC9U, 0x78U, 0x81U, 0xBAU, 0x61U, 0xECU, 0x93U,
  0x14U, 0x85U, 0xB1U, 0x5AU, 0x01U, 0x96U, 0x7AU, 0xF9U, 0xE2U, 0xECU, 0xDDU, 0xEAU, 0x61U, 0x95U, 0x0BU, 0xF2U,
  0xD9U, 0x89U, 0xBDU, 0x3AU, 0x63U, 0xBEU, 0x44U, 0x98U, 0xC4U, 0xEDU, 0xA4U, 0xB5U, 0x34U, 0xDBU, 0x97U, 0x10U,
  0x89U, 0x3DU, 0x8BU, 0xDFU, 0x99U, 0xF1U, 0x32U, 0x9FU, 0x64U, 0x88U, 0xC5U, 0xCDU, 0x08U, 0xA9U, 0xC4U, 0xBDU,
  0x66U, 0x51U, 0xFBU, 0x81U, 0x7FU, 0x8AU, 0xE3U, 0xABU, 0x6AU, 0x83U, 0x59U, 0x7EU, 0xDDU, 0x88U, 0x69U, 0x8EU,
  0x88U, 0xBFU, 0x9AU, 0xF8U, 0x64U, 0xABU, 0x7DU, 0xD7U, 0xA5U, 0x82U, 0xF3U, 0x1BU, 0x05U, 0xDBU, 0x36U, 0x0FU,
  0x5AU, 0x83U, 0x9AU, 0xD3U, 0x70U, 0xE2U, 0x5BU, 0x9EU, 0x5FU, 0xBFU, 0x6AU, 0xC4U, 0x11U, 0xE6U, 0x09U, 0x8AU,
  0x06U, 0xB1U, 0x63U, 0x22U, 0xCBU, 0xF1U, 0x50U, 0xA4U, 0xADU, 0x2FU, 0x97U, 0x97U, 0xC0U, 0xF7U, 0x5EU, 0x94U,
  0x48U, 0x39U, 0x41U, 0x54U, 0x92U, 0x92U, 0xA8U, 0xCFU, 0xABU, 0xEEU, 0xE4U, 0x12U, 0x8AU, 0xF8U, 0xB3U, 0x7FU,
  0x0DU, 0xE5U, 0xBDU, 0x27U, 0x69U, 0xF1U, 0xF4U, 0x8BU, 0xBBU, 0x87U, 0xB0U, 0x1FU, 0x0DU, 0xCDU, 0x00U, 0x24U,
  0x5AU, 0x6DU, 0x36U, 0xE2U, 0xD5U, 0xB9U, 0xDFU, 0x42U, 0x80U, 0x47U, 0x0EU, 0x34U, 0x89U, 0x27U, 0xDFU, 0xB6U,
  0x02U, 0xF6U, 0x1DU, 0xE0U, 0x94U, 0x4DU, 0xDAU, 0x2AU, 0x40U, 0x85U, 0xACU, 0x66U, 0xE7U, 0x38U, 0x8CU, 0x3CU,
  0x69U, 0xA0U, 0xA4U, 0x9AU, 0xFCU, 0x96U, 0x1BU, 0x65U, 0x2BU, 0xBAU, 0xC6U, 0x45U, 0x54U, 0x67U, 0x1EU, 0xB9U,
  0xB8U, 0xDBU, 0x01U, 0x66U, 0x75U, 0xA4U, 0xC8U, 0xFEU, 0x3AU, 0x1BU, 0x7AU, 0x35U, 0xEDU, 0xB4U, 0x72U, 0xDDU,

  /* Exponent E*/
    0x01, 0x00, 0x01, 0x00
};

const uint16 Fota_Gau16_CRCA001_8[256] = {
  0x0000, 0xC0C1, 0xC181, 0x0140, 0xC301, 0x03C0, 0x0280, 0xC241,
  0xC601, 0x06C0, 0x0780, 0xC741, 0x0500, 0xC5C1, 0xC481, 0x0440,
  0xCC01, 0x0CC0, 0x0D80, 0xCD41, 0x0F00, 0xCFC1, 0xCE81, 0x0E40,
  0x0A00, 0xCAC1, 0xCB81, 0x0B40, 0xC901, 0x09C0, 0x0880, 0xC841,
  0xD801, 0x18C0, 0x1980, 0xD941, 0x1B00, 0xDBC1, 0xDA81, 0x1A40,
  0x1E00, 0xDEC1, 0xDF81, 0x1F40, 0xDD01, 0x1DC0, 0x1C80, 0xDC41,
  0x1400, 0xD4C1, 0xD581, 0x1540, 0xD701, 0x17C0, 0x1680, 0xD641,
  0xD201, 0x12C0, 0x1380, 0xD341, 0x1100, 0xD1C1, 0xD081, 0x1040,
  0xF001, 0x30C0, 0x3180, 0xF141, 0x3300, 0xF3C1, 0xF281, 0x3240,
  0x3600, 0xF6C1, 0xF781, 0x3740, 0xF501, 0x35C0, 0x3480, 0xF441,
  0x3C00, 0xFCC1, 0xFD81, 0x3D40, 0xFF01, 0x3FC0, 0x3E80, 0xFE41,
  0xFA01, 0x3AC0, 0x3B80, 0xFB41, 0x3900, 0xF9C1, 0xF881, 0x3840,
  0x2800, 0xE8C1, 0xE981, 0x2940, 0xEB01, 0x2BC0, 0x2A80, 0xEA41,
  0xEE01, 0x2EC0, 0x2F80, 0xEF41, 0x2D00, 0xEDC1, 0xEC81, 0x2C40,
  0xE401, 0x24C0, 0x2580, 0xE541, 0x2700, 0xE7C1, 0xE681, 0x2640,
  0x2200, 0xE2C1, 0xE381, 0x2340, 0xE101, 0x21C0, 0x2080, 0xE041,
  0xA001, 0x60C0, 0x6180, 0xA141, 0x6300, 0xA3C1, 0xA281, 0x6240,
  0x6600, 0xA6C1, 0xA781, 0x6740, 0xA501, 0x65C0, 0x6480, 0xA441,
  0x6C00, 0xACC1, 0xAD81, 0x6D40, 0xAF01, 0x6FC0, 0x6E80, 0xAE41,
  0xAA01, 0x6AC0, 0x6B80, 0xAB41, 0x6900, 0xA9C1, 0xA881, 0x6840,
  0x7800, 0xB8C1, 0xB981, 0x7940, 0xBB01, 0x7BC0, 0x7A80, 0xBA41,
  0xBE01, 0x7EC0, 0x7F80, 0xBF41, 0x7D00, 0xBDC1, 0xBC81, 0x7C40,
  0xB401, 0x74C0, 0x7580, 0xB541, 0x7700, 0xB7C1, 0xB681, 0x7640,
  0x7200, 0xB2C1, 0xB381, 0x7340, 0xB101, 0x71C0, 0x7080, 0xB041,
  0x5000, 0x90C1, 0x9181, 0x5140, 0x9301, 0x53C0, 0x5280, 0x9241,
  0x9601, 0x56C0, 0x5780, 0x9741, 0x5500, 0x95C1, 0x9481, 0x5440,
  0x9C01, 0x5CC0, 0x5D80, 0x9D41, 0x5F00, 0x9FC1, 0x9E81, 0x5E40,
  0x5A00, 0x9AC1, 0x9B81, 0x5B40, 0x9901, 0x59C0, 0x5880, 0x9841,
  0x8801, 0x48C0, 0x4980, 0x8941, 0x4B00, 0x8BC1, 0x8A81, 0x4A40,
  0x4E00, 0x8EC1, 0x8F81, 0x4F40, 0x8D01, 0x4DC0, 0x4C80, 0x8C41,
  0x4400, 0x84C1, 0x8581, 0x4540, 0x8701, 0x47C0, 0x4680, 0x8641,
  0x8201, 0x42C0, 0x4380, 0x8341, 0x4100, 0x81C1, 0x8081, 0x4040
};

#if (FOTA_STD_ON == FOTA_SF20_ENABLE)
  #if (HWRESOURCE_VENDOR(HWRESOURCE_NXP))
    /* polyspace-begin MISRA-C3:8.9 [Justified:Low] "No Impact of this rule violation" */
    static uint8 test_flag;
    /* polyspace-end MISRA-C3:8.9 [Justified:Low] "No Impact of this rule violation" */

    static uint8 re_val[10]={0xFFu,0xFFu,0xFFu,0xFFu,0xFFu,0xFFu,0xFFu,0xFFu,0xFFu,0xFFu};

    static const uint8 FST_PSKKey[10][KEY_SIZE] =
    {
      {0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f},
      {0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f},
      {0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f},
      {0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f},
      {0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5a, 0x5b, 0x5c, 0x5d, 0x5e, 0x5f},

      {0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x6b, 0x6c, 0x6d, 0x6e, 0x6f},
      {0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7a, 0x7b, 0x7c, 0x7d, 0x7e, 0x7f},
      {0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f},
      {0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9a, 0x9b, 0x9c, 0x9d, 0x9e, 0x9f},
      {0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7, 0xA8, 0xA9, 0xAa, 0xAb, 0xAc, 0xAd, 0xAe, 0xAf}
    };

    static const uint8 AES_ECBKey[KEY_SIZE] =
    {
      0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f
    };

    static const uint8 Sha256_HMAC_Key[KEY_SIZE+KEY_SIZE] =
    {
      0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f,
      0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f
    };

  #else
    #if defined(DUMMY_HAEHSMDRIVER_H)
      static const uint8 FST_PSKKey[11][KEY_SIZE] =
      {
        {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF},

        {0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f},
        {0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f},
        {0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f},
        {0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f},
        {0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5a, 0x5b, 0x5c, 0x5d, 0x5e, 0x5f},

        {0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x6b, 0x6c, 0x6d, 0x6e, 0x6f},
        {0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7a, 0x7b, 0x7c, 0x7d, 0x7e, 0x7f},
        {0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8a, 0x8b, 0x8c, 0x8d, 0x8e, 0x8f},
        {0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9a, 0x9b, 0x9c, 0x9d, 0x9e, 0x9f},
        {0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7, 0xA8, 0xA9, 0xAa, 0xAb, 0xAc, 0xAd, 0xAe, 0xAf}
      };
    #endif
  #endif
#endif

/*******************************************************************************
**                          Function Definitions                              **
*******************************************************************************/

FUNC(uint32, FOTA_CODE) Fota_Gpt_Get_Counter_UserCallout(void)
{  
  #if (FOTA_RCRRP_PROCESS_BY_GPT == STD_ON)
  return Gpt_GetTimeElapsed(FOTA_GPT_CHANNEL);
  #else
  /* No Operation */
  (void)0;
  return FOTA_ZERO;
  #endif
}

FUNC(uint32, FOTA_CODE) Fota_Get_GptTimeElaspsed_UserCallout(uint32 pre, uint32 cur)
{
  uint32 u32Elaspsed = FOTA_ZERO;
  if(pre > cur)
  {
    u32Elaspsed = (FOTA_GPT_MAX_TICK - pre) + cur;
  }
  else
  {
    u32Elaspsed = cur - pre;
  }
  return u32Elaspsed;
}

FUNC(boolean, FOTA_CODE) Fota_Gpt_IsApplied_UserCallout(void)
{
  #if (FOTA_RCRRP_PROCESS_BY_GPT == STD_ON)
  static boolean Fota_GptApplied = FOTA_TRUE;
  #else
  static boolean Fota_GptApplied = FOTA_FALSE;
  #endif
  
  return Fota_GptApplied;
}

FUNC(void, FOTA_CODE) Fota_Gpt_Stop_UserCallout(void)
{    
  #if (FOTA_RCRRP_PROCESS_BY_GPT == STD_ON)
  Gpt_StopTimer(FOTA_GPT_CHANNEL);
  #else
  /* No Operation */
  (void)0;
  #endif
}

FUNC(void, FOTA_CODE) Fota_Gpt_Start_UserCallout(void)
{  
  #if (FOTA_RCRRP_PROCESS_BY_GPT == STD_ON)
  Fota_Gpt_Stop_UserCallout();  
  /* If necessary, users can call some apis (e.g., configuring prescaler) */
  Gpt_StartTimer(FOTA_GPT_CHANNEL, FOTA_GPT_MAX_TICK);    
  #else
  /* No Operation */
  (void)0;
  #endif
}

#if (FOTA_STD_ON == FOTA_SF20_ENABLE)
  FUNC(Std_ReturnType, FOTA_CODE) Fota_DecryptStart_UserCallout
  (
    P2CONST(uint8, AUTOMATIC, FOTA_CODE) iv,
    P2CONST(uint8, AUTOMATIC, FOTA_CODE) firmwareKey,
    CONST(uint8, AUTOMATIC) firmwareKeyLen,
    P2CONST(uint8, AUTOMATIC, FOTA_CODE) macOfFirmwareKey,
    P2CONST(uint8, AUTOMATIC, FOTA_CODE) macKey,
    CONST(uint8, AUTOMATIC) macKeyLen
  )
  {
    Std_ReturnType retVal = E_NOT_OK;
    FOTA_UNUSED(iv);
    FOTA_UNUSED(firmwareKey);
    FOTA_UNUSED(firmwareKeyLen);
    FOTA_UNUSED(macOfFirmwareKey);
    FOTA_UNUSED(macKey);
    FOTA_UNUSED(macKeyLen);

    /**************************************************************************/
    /* This is sample code for using SFM                                      */
    /* Need to fill the code when using usercallout                           */
    /**************************************************************************/
    /*@ if(RT_SUCCESS==SecureFlash_DecryptStart(iv, firmwareKey, \            */
    /*@                firmwareKeyLen, macOfFirmwareKey, macKey, macKeyLen))  */
    /*@ {                                                                     */
  	/*@   retVal=E_OK;                                                        */
    /*@ }                                                                     */
    /*@ else                                                                  */
    /*@ {                                                                     */
  	/*@   retVal=E_NOT_OK;                                                    */
    /*@ }                                                                     */

    return retVal;
  }
  /* polyspace-begin MISRA-C3:8.13 [Justified:Low] "Not a defect" */
  FUNC(Std_ReturnType, FOTA_CODE) Fota_DecryptUpdate_UserCallout
  (
    P2VAR(uint8, AUTOMATIC, FOTA_CODE) output,
    P2CONST(uint8, AUTOMATIC, FOTA_CODE) input,
    CONST(uint32, AUTOMATIC) dataLen
  )
  /* polyspace-end MISRA-C3:8.13 [Justified:Low] "Not a defect" */
  {
    Std_ReturnType retVal = E_NOT_OK;
    FOTA_UNUSED(output);
    FOTA_UNUSED(input);
    FOTA_UNUSED(dataLen);
    /**************************************************************************/
    /* This is sample code for using SFM                                      */
    /* Need to fill the code when using usercallout                           */
    /**************************************************************************/
    /*@ if(RT_SUCCESS==SecureFlash_DecryptUpdate(output, input, dataLen))     */
    /*@ {                                                                     */
  	/*@   retVal=E_OK;                                                        */
    /*@ }                                                                     */
    /*@ else                                                                  */
    /*@ {                                                                     */
  	/*@   retVal=E_NOT_OK;                                                    */
    /*@ }                                                                     */
    return retVal;
  }
  /* polyspace-begin MISRA-C3:8.13 [Justified:Low] "Not a defect" */
  FUNC(Std_ReturnType, FOTA_CODE) Fota_DecryptFinish_UserCallout
  (
    P2VAR(uint32, AUTOMATIC, FOTA_CODE) totalLen
  )
  /* polyspace-end MISRA-C3:8.13 [Justified:Low] "Not a defect" */
  {
    Std_ReturnType retVal = E_NOT_OK;
    FOTA_UNUSED(totalLen);
    /**************************************************************************/
    /* This is sample code for using SFM                                      */
    /* Need to fill the code when using usercallout                           */
    /**************************************************************************/
    /*@ if(RT_SUCCESS==SecureFlash_DecryptFinish(totalLen))                   */
    /*@ {                                                                     */
    /*@   retVal=E_OK;                                                        */
    /*@ }                                                                     */
    /*@ else                                                                  */
    /*@ {                                                                     */
    /*@   retVal=E_NOT_OK;                                                    */
    /*@ }                                                                     */
    return retVal;
  }

  FUNC(void, FOTA_CODE) Fota_S32k3_Hse_Psk_injection(void)
  {
    #if (HWRESOURCE_VENDOR(HWRESOURCE_NXP))
    if(test_flag == 9)
    {
      (void)Crypto_Exts_FormatKeyCatalogs();  /* initial KeyCatalogs(RAM/NvM) */
      test_flag = 0;
      re_val[0] = Crypto_KeyElementSet(\
        CryptoConf_CryptoKey_PBKDF2_Encrypt_Key,\
        CryptoConf_CryptoKeyElement_PBKDF2_Encrypt_Key,\
        AES_ECBKey,\
        KEY_SIZE);
      re_val[0] |= Crypto_KeySetValid(CryptoConf_CryptoKey_PBKDF2_Encrypt_Key);
      re_val[0] |= Crypto_KeyElementSet(\
        CryptoConf_CryptoKey_PBKDF2_Decrypt_Key,\
        CryptoConf_CryptoKeyElement_PBKDF2_Decrypt_Key,\
        AES_ECBKey,\
        KEY_SIZE);
      re_val[0] |= Crypto_KeySetValid(CryptoConf_CryptoKey_PBKDF2_Decrypt_Key);
      re_val[0] |= Crypto_KeyElementSet(\
          CryptoConf_CryptoKey_PBKDF2_Source_Key_PSK0,\
          CryptoConf_CryptoKeyElement_PBKDF2_Source_Key_PSK0,\
          &FST_PSKKey[0][0],\
          KEY_SIZE);
      re_val[0] |= Crypto_KeySetValid(CryptoConf_CryptoKey_PBKDF2_Source_Key_PSK0);

      re_val[0] |= Crypto_KeyElementSet(\
          CryptoConf_CryptoKey_PBKDF2_Source_Key_PSK1,\
          CryptoConf_CryptoKeyElement_PBKDF2_Source_Key_PSK1,\
          &FST_PSKKey[1][0],\
          KEY_SIZE);
      re_val[0] |= Crypto_KeySetValid(CryptoConf_CryptoKey_PBKDF2_Source_Key_PSK1);
      re_val[0] |= Crypto_KeyElementSet(\
          CryptoConf_CryptoKey_PBKDF2_Source_Key_PSK2,\
          CryptoConf_CryptoKeyElement_PBKDF2_Source_Key_PSK2,\
          &FST_PSKKey[2][0],\
          KEY_SIZE);
      re_val[0] |= Crypto_KeySetValid(CryptoConf_CryptoKey_PBKDF2_Source_Key_PSK2);
      re_val[0] |= Crypto_KeyElementSet(\
          CryptoConf_CryptoKey_PBKDF2_Source_Key_PSK3,\
          CryptoConf_CryptoKeyElement_PBKDF2_Source_Key_PSK3,\
          &FST_PSKKey[3][0],\
          KEY_SIZE);
      re_val[0] |= Crypto_KeySetValid(CryptoConf_CryptoKey_PBKDF2_Source_Key_PSK3);
      re_val[0] |= Crypto_KeyElementSet(\
          CryptoConf_CryptoKey_PBKDF2_Source_Key_PSK4,\
          CryptoConf_CryptoKeyElement_PBKDF2_Source_Key_PSK4,\
          &FST_PSKKey[4][0],\
          KEY_SIZE);
      re_val[0] |= Crypto_KeySetValid(CryptoConf_CryptoKey_PBKDF2_Source_Key_PSK4);

      re_val[0] |= Crypto_KeyElementSet(\
          CryptoConf_CryptoKey_PBKDF2_Source_Key_PSK5,\
          CryptoConf_CryptoKeyElement_PBKDF2_Source_Key_PSK5,\
          &FST_PSKKey[5][0],\
          KEY_SIZE);
      re_val[0] |= Crypto_KeySetValid(CryptoConf_CryptoKey_PBKDF2_Source_Key_PSK5);
      re_val[0] |= Crypto_KeyElementSet(\
          CryptoConf_CryptoKey_PBKDF2_Source_Key_PSK6,\
          CryptoConf_CryptoKeyElement_PBKDF2_Source_Key_PSK6,\
          &FST_PSKKey[6][0],\
          KEY_SIZE);
      re_val[0] |= Crypto_KeySetValid(CryptoConf_CryptoKey_PBKDF2_Source_Key_PSK6);
      re_val[0] |= Crypto_KeyElementSet(\
          CryptoConf_CryptoKey_PBKDF2_Source_Key_PSK7,\
          CryptoConf_CryptoKeyElement_PBKDF2_Source_Key_PSK7,\
          &FST_PSKKey[7][0],\
          KEY_SIZE);
      re_val[0] |= Crypto_KeySetValid(CryptoConf_CryptoKey_PBKDF2_Source_Key_PSK7);
      re_val[0] |= Crypto_KeyElementSet(\
          CryptoConf_CryptoKey_PBKDF2_Source_Key_PSK8,\
          CryptoConf_CryptoKeyElement_PBKDF2_Source_Key_PSK8,\
          &FST_PSKKey[8][0],\
          KEY_SIZE);
      re_val[0] |= Crypto_KeySetValid(CryptoConf_CryptoKey_PBKDF2_Source_Key_PSK8);
      re_val[0] |= Crypto_KeyElementSet(\
          CryptoConf_CryptoKey_PBKDF2_Source_Key_PSK9,\
          CryptoConf_CryptoKeyElement_PBKDF2_Source_Key_PSK9,\
          &FST_PSKKey[9][0],\
          KEY_SIZE);
      re_val[0] |= Crypto_KeySetValid(CryptoConf_CryptoKey_PBKDF2_Source_Key_PSK9);

      /* for Secure Boot */
      re_val[0] = Crypto_KeyElementSet(\
        CryptoConf_CryptoKey_MacGen_Sha256_HMAC_key,\
        CryptoConf_CryptoKeyElement_MacGen_Sha256_HMAC_key,\
        Sha256_HMAC_Key,\
        KEY_SIZE+KEY_SIZE);

      re_val[0] |= Crypto_KeySetValid(CryptoConf_CryptoKey_MacGen_Sha256_HMAC_key);

      re_val[0] = Crypto_KeyElementSet(\
        CryptoConf_CryptoKey_MacVer_Sha256_HMAC_key,\
        CryptoConf_CryptoKeyElement_MacVer_Sha256_HMAC_key,\
        Sha256_HMAC_Key,\
        KEY_SIZE+KEY_SIZE);

        re_val[0] |= Crypto_KeySetValid(CryptoConf_CryptoKey_MacVer_Sha256_HMAC_key);
    }
    #else
    (void)0; /* Do Nothing */
    #endif
  }

  #if (HWRESOURCE_VENDOR(HWRESOURCE_NXP))
  FUNC(Fota_JobResultType_CallOut, FOTA_CODE) Fota_S32k3_SecureBootProcess(void)
  {
    Fota_JobResultType_CallOut secureBootProcessResult=FOTA_JOB_FAILED_CALL_OUT;
    #if(FOTA_STD_ON == FOTA_FBL_SWUNIT_USED)
    /* After Implementation, comment or erase the #error line */
    #error "--------------------------------------------------------------------Please Implement Fota_S32k3_SecureBootProcess--------------------------------------------------------------------"
	  #endif
	  return secureBootProcessResult;
    }
  #endif /* HWRESOURCE_VENDOR(HWRESOURCE_NXP) */

  /* polyspace-begin MISRA-C3:2.7,8.13,18.1 [Justified:Low] "Not a defect" */
  FUNC(Std_ReturnType, FOTA_CODE) Fota_DeriveKeyRequest_UserCallout
  (
    uint8 *Lpu8_MetaDataBuffer,
    uint8 MDBlockId,
    uint32 KDFKeyId,
    uint32 KDFResultKeyId,
    uint32 Csm_Meta_Header_Length,
    uint32 Csm_Meta_SK_Length
  )
  /* polyspace-end MISRA-C3:2.7,8.13,18.1 [Justified:Low] "Not a defect" */
  {
    Std_ReturnType retVal = E_NOT_OK;
    uint8 Lu8_Index;
    uint32 KDFcounter[1] = {1024};
    uint32 KDFResultLen = (uint32)FOTA_DERIVEKEY_LENGTH;
    uint8 Lau8_SecureFlashDerivedKey[FOTA_DERIVEKEY_LENGTH];

    #if (HWRESOURCE_VENDOR(HWRESOURCE_NXP))
    uint8 rul_ExtractedKey[FOTA_DERIVEKEY_LENGTH];
    uint8 Pbkdf2_Encrypted_DerivedKey[FOTA_DERIVEKEY_LENGTH];
    uint32 ElementIndex = 0; /* Temparary value for Crypto Defect */
    uint32 KDFcounterLen = 4;
	  #elif defined(DUMMY_HAEHSMDRIVER_H)
	  #else
    uint32 KDFPSKindexLen = 1u; /* for HSM index */
    uint32 KDFAlgorithm[1] = {0x81}; /* for HSM index */
    #endif

    FOTA_UNUSED(MDBlockId);
    FOTA_MEMSET(Lau8_SecureFlashDerivedKey, 0, FOTA_DERIVEKEY_LENGTH);

    #if (HWRESOURCE_VENDOR(HWRESOURCE_NXP))
      #if(FOTA_CRYPTO_INFO_USED == STD_OFF)
      {
        #error "Need to set CryptoInfo [Fota/FotaSwUnit/FotaBlockInfo/FotaBlock_Meta/CryptoInfo]"
      }
      #else
      retVal = Csm_KeyElementSet(\
        (KDFKeyId+(uint32)(Fota_Gu8_MetadataPSKidx)),\
        FOTA_CSM_KE_ID_SALT,\
        &Lpu8_MetaDataBuffer[Csm_Meta_Header_Length],\
        Csm_Meta_SK_Length);

      retVal |= Csm_KeyElementSet(\
        (KDFKeyId+(uint32)(Fota_Gu8_MetadataPSKidx)),\
        FOTA_CSM_KE_ID_ITERATION,\
        (uint8 *)KDFcounter,\
        KDFcounterLen);

      retVal |= Csm_KeyElementSet(\
        KDFResultKeyId,\
        FOTA_CSM_KE_ID_MAINKEY,\
        rul_ExtractedKey,\
        FOTA_DERIVEKEY_LENGTH);

      retVal |= Csm_KeySetValid(FOTA_MD_ENC_KEY_ID);
      retVal |= Csm_KeySetValid(FOTA_MD_DEC_KEY_ID);
      retVal |= Csm_KeySetValid(KDFKeyId+(uint32)(Fota_Gu8_MetadataPSKidx));

      /* polyspace-begin DEFECT:OUT_BOUND_ARRAY, CERT-C:ARR30-C, MISRA-C3:18.1 [Justified:High] "It gets array index in range" */
      ElementIndex = Crypto_Util_GetKeyElementIdx (Crypto_Util_GetKeyIdx(SEC_SF_PBKDF2_ENCRYPT_KEY), CRYPTO_KE_CIPHER_KEY);
        *Crypto_aKeyElementList[ElementIndex].pu32CryptoElementActualSize = 16U;
      ElementIndex = Crypto_Util_GetKeyElementIdx (Crypto_Util_GetKeyIdx(SEC_SF_PBKDF2_DECRYPT_KEY), CRYPTO_KE_CIPHER_KEY);
        *Crypto_aKeyElementList[ElementIndex].pu32CryptoElementActualSize = 16U;
      ElementIndex = Crypto_Util_GetKeyElementIdx (Crypto_Util_GetKeyIdx(SEC_SF_PBKDF2_SOURCE_KEY_PSK_OFFSET+(uint32)(Fota_Gu8_MetadataPSKidx)), CRYPTO_KE_KEYDERIVATION_PASSWORD);
        *Crypto_aKeyElementList[ElementIndex].pu32CryptoElementActualSize = 16U;
      /* polyspace-end DEFECT:OUT_BOUND_ARRAY, CERT-C:ARR30-C, MISRA-C3:18.1 [Justified:High] "It gets array index in range" */


      if(E_OK == retVal)
      {
        retVal |= Csm_KeyDerive(
                  (KDFKeyId + (uint32)(Fota_Gu8_MetadataPSKidx)),
                  FOTA_MD_TARGET_KEY_ID);

        #if 0
        retVal |= Csm_KeyCopy(SEC_SF_PBKDF2_TARGET_KEY, SEC_SF_PBKDF2_EXTRACTED_KEY);
        #else
        retVal |= Csm_KeyElementCopyPartial(FOTA_MD_TARGET_KEY_ID,SEC_SF_PBKDF2_TARGET_ELEMENT,0U,0U,\
                    FOTA_DERIVEKEY_LENGTH,KDFResultKeyId,SEC_SF_PBKDF2_EXTRACTED_ELEMENT);
        #endif

        retVal |= Csm_KeyElementGet(KDFResultKeyId,\
                    FOTA_CSM_KE_ID_MAINKEY,\
                    Pbkdf2_Encrypted_DerivedKey,\
                    &KDFResultLen);

        retVal |= Csm_Decrypt(FOTA_MD_DEC_JOB_ID,\
                  CRYPTO_OPERATIONMODE_SINGLECALL,\
                  Pbkdf2_Encrypted_DerivedKey,\
                  KDFResultLen,\
                  Lau8_SecureFlashDerivedKey,\
                  &KDFResultLen);
      }
      #endif
    #else /* HWRESOURCE_VENDOR(HWRESOURCE_NXP) */
      #if defined(DUMMY_HAEHSMDRIVER_H)
      retVal = \
          Csm_KeyElementSet(KDFKeyId, \
            FOTA_CSM_KE_ID_SALT, \
            &Lpu8_MetaDataBuffer[Csm_Meta_Header_Length], \
            Csm_Meta_SK_Length);

      /* KeyElementId : Iteration */
      retVal |= \
          Csm_KeyElementSet(KDFKeyId, \
            FOTA_CSM_KE_ID_ITERATION, \
            (uint8*)KDFcounter, \
            sizeof(KDFcounter));

      /* KeyElementId : Password for FST */
      retVal |= \
          Csm_KeyElementSet(KDFKeyId, \
            FOTA_CSM_KE_ID_MAINKEY, \
            &FST_PSKKey[Fota_Gu8_MetadataPSKidx][0], \
            KEY_SIZE);

      retVal |= Csm_KeySetValid(KDFKeyId);
      #else
      retVal = \
          Csm_KeyElementSet(KDFKeyId, \
            FOTA_CSM_KE_ID_HSMINDEX, \
            &Fota_Gu8_MetadataPSKidx, \
            KDFPSKindexLen);

      retVal |= \
          Csm_KeyElementSet(KDFKeyId, \
            FOTA_CSM_KE_ID_SALT, \
            &Lpu8_MetaDataBuffer[Csm_Meta_Header_Length], \
            Csm_Meta_SK_Length);

      /* KeyElementId : Iteration */
      retVal |= \
          Csm_KeyElementSet(KDFKeyId, \
            FOTA_CSM_KE_ID_ITERATION, \
            (uint8*)KDFcounter, \
            sizeof(KDFcounter));

      retVal |= \
          Csm_KeyElementSet(KDFKeyId, \
            FOTA_CSM_KE_ID_ALGORITHM, \
            (uint8*)KDFAlgorithm, \
            sizeof(KDFAlgorithm));

      retVal |= Csm_KeySetValid(KDFKeyId);

      retVal |= \
          Csm_KeyElementSet(KDFResultKeyId, \
            FOTA_CSM_KE_ID_MAINKEY, \
            Lau8_SecureFlashDerivedKey, \
            sizeof(Lau8_SecureFlashDerivedKey));

      retVal |= Csm_KeySetValid(KDFResultKeyId);
      #endif

      if(E_OK == retVal)
      {
        retVal |= Csm_KeyDerive(KDFKeyId, KDFResultKeyId);

        retVal |= Csm_KeyElementGet(KDFResultKeyId, FOTA_CSM_KE_ID_MAINKEY, \
          Lau8_SecureFlashDerivedKey, &KDFResultLen);
      }
    #endif /* HWRESOURCE_VENDOR(HWRESOURCE_NXP) */

    /* polyspace-begin MISRA-C3:18.1 [Justified:Low] "It gets array index in range" */
    if (E_OK == retVal)
    {
      for (Lu8_Index = 0U; Lu8_Index < FOTA_DEC_KEY_LENGTH; Lu8_Index++)
      {
        rst_MetaPars.FirmwareKeyPtr[Lu8_Index]
          = Lau8_SecureFlashDerivedKey[Lu8_Index];
      }

      for (Lu8_Index = 0U; Lu8_Index < FOTA_MAC_LENGTH; Lu8_Index++)
      {
        rst_MetaPars.MacKeyPtr[Lu8_Index]
          = Lau8_SecureFlashDerivedKey[FOTA_DEC_KEY_LENGTH + Lu8_Index];
      }
    }
  /* polyspace-end MISRA-C3:18.1 [Justified:Low] "It gets array index in range" */
    return retVal;
  }
#endif /* (FOTA_STD_ON == FOTA_SF20_ENABLE)*/

FUNC(Std_ReturnType, FOTA_CODE) Fota_Use_EraseSwUnitSync(void)
{
  Std_ReturnType retVal = E_OK;
  /* If User don't want to use SwUnitSync on Erase step, return E_NOT_OK */

  return retVal;
}

FUNC(Std_ReturnType, FOTA_CODE) Fota_DualMemSwUnitsEraseChk_UserCallout(
  VAR(uint8, AUTOMATIC) SwUnitId
)
{
  Std_ReturnType retVal = E_OK;
  /* If User don't want to Erase SwUnits at CPD, return E_NOT_OK */
  FOTA_UNUSED(SwUnitId);
  return retVal;
}

FUNC(Std_ReturnType, FOTA_CODE) Fota_OutDelayTime_UserCallout(void)
{
  Std_ReturnType LddRetVal = 0x03U;

  return LddRetVal;
}

#if ((FOTA_DOWNGRADE_PROTECTION_DUAL==STD_ON) && (FOTA_MCU_MEMORY_ACCESS_TYPE!=FOTA_SINGLE_TYPE))
FUNC(Fota_JobResultType_CallOut, FOTA_CODE) Fota_DualMemDownGradeChk_UserCallout(void)
{
	/* Downgrade check rule                                       */
	/* if Target Partition Version >= Active Partition Version    */
	/* then return FOTA_JOB_OK_CALL_OUT (upgrade or same version case)            */
	/* job is not finished return FOTA_JOB_PENDING_CALL_OUT (pending case)        */
	/* else return FOTA_JOB_FAILED_CALL_OUT (downgrade case)                      */
	/* refer to UM if you want more information                   */
	/* check All of SwUnit                                        */
	/* if security level is OEUK, return E_OK                     */


	VAR(Fota_JobResultType_CallOut, FOTA_CODE) retVal = FOTA_JOB_FAILED_CALL_OUT;
	Dcm_SecLevelType			   ren_SecLevel;

#if (FOTA_MCU_MEMORY_ACCESS_TYPE!=FOTA_MMU_TYPE)
	Fota_PartitionType             LenActivePartition;
#endif

	if(Dcm_GetSecurityLevel(&ren_SecLevel)==E_OK)
	{
		/* rollback case (OEUK)*/
		if(ren_SecLevel == FOTA_SECURITY_ROW_L10)
		{
		  retVal = FOTA_JOB_OK_CALL_OUT;
		}
		else
		{
			/* Version comare code should be bellow for downgrade check  */
			/* All of SwUnit should be checked                           */

			/*********************************************************/
			/* Version Check Rule                                    */
			/*            Running Partitition   Target Partition     */
			/* TV II     : Always A part (STD)   Always B part (ALT) */
			/* Aurix 2G	 : Always A part (STD)   Always B part (ALT) */
			/* S32K3     : Always A part (STD)   Always B part (ALT) */
			/* SPC58xH   : Always A part (STD)   Always B part (ALT) */
			/* SPC58xC   : Depends on PC         Depends on PC       */
			/* RH850     : Depends on PC         Depends on PC       */
			/*********************************************************/

			 #if (FOTA_MCU_MEMORY_ACCESS_TYPE == FOTA_MMU_TYPE)
			 /**************************************************************************************************/
			 /*                                    MMU MCU                                                     */
			 /* version compare rutine should be hear                                                          */
			 /* Upgrade Case   : return CODEFLASH_RET_OK  (Version in Inactive area >= Version in Active area) */
			 /* Downgrade Case : return CODEFLASH_RET_ERR (Version in Inactive area <  Version in Active area) */
			 /**************************************************************************************************/

			 /* Always Running Partition is A */

            /* user should fill below code if MMU*/
			 /*@ if((*(uint32*)(ACTIVE_AREA_VERSION_ADDR_SWUNIT1) <= *(uint32*)(INACTIVE_AREA_VERSION_ADDR_SWUNIT1)) &&    */
			 /*@    (*(uint32*)(ACTIVE_AREA_VERSION_ADDR_SWUNIT2) <= *(uint32*)(INACTIVE_AREA_VERSION_ADDR_SWUNIT2)) &&    */
			 /*@     ... Number of SwUnits      		                                                                   */
			 /*@ {	                                                                                                       */
			 /*@   ren_Ret=FOTA_JOB_OK_CALL_OUT;                                                                                         */
			 /*@ }                                                                                                         */
			 /*@ else                                                                                                      */
			 /*@ {                                                                                                         */
			 /*@   ren_Ret=FOTA_JOB_FAILED_CALL_OUT;                                                                                     */
			 /*@ }                                                                                                         */

			 #else

			  if(Fota_GetActivePartition(&LenActivePartition)==E_OK)
			  {
				  if(LenActivePartition==FOTA_PARTITION_A)
				  {
				  /**************************************************************************************************/
				  /*                                  Non MMU MCU (Partition_A Active case)                         */
				  /* version compare rutine should be hear                                                          */
				  /* Upgrade Case   : return FOTA_JOB_OK_CALL_OUT  (Version in Partition B >= Version in Partition A)               */
				  /* Downgrade Case : return FOTA_JOB_FAILED_CALL_OUT (Version in Partition B < Version in Partition A)             */
				  /**************************************************************************************************/

				 /* user should fill below code if Non MMU*/
				 /*@    if(*(uint32*)(PARTA_VERSION_ADDR) <= *(uint32*)(PARTB_VERSION_ADDR))            */
				 /*@    {                                                                               */
				 /*@      retVal = FOTA_JOB_OK_CALL_OUT;                                                              */
				 /*@    }                                                                               */
				 /*@    else                                                                            */
				 /*@    {                                                                               */
				 /*@   	  retVal = FOTA_JOB_FAILED_CALL_OUT;                                                          */
				 /*@    }                                                                               */

				  }
				  else if(LenActivePartition==FOTA_PARTITION_B)
				  {

				  /**************************************************************************************************/
				  /*                                  Non MMU MCU (Partition_B Active case)                         */
				  /* version compare rutine should be hear                                                          */
				  /* Upgrade Case   : return FOTA_JOB_OK_CALL_OUT  (Version in Partition A >= Version in Partition B)               */
				  /* Downgrade Case : return FOTA_JOB_FAILED_CALL_OUT (Version in Partition A < Version in Partition B)             */
				  /**************************************************************************************************/

				 /* user should fill below code if Non MMU*/
				 /*@    if(*(uint32*)(PARTB_VERSION_ADDR) <= *(uint32*)(PARTA_VERSION_ADDR))            */
				 /*@    {                                                                               */
				 /*@ 	  retVal = FOTA_JOB_OK_CALL_OUT;                                                              */
				 /*@    }                                                                               */
				 /*@    else                                                                            */
				 /*@    {                                                                               */
				 /*@   	  retVal = FOTA_JOB_FAILED_CALL_OUT;                                                          */
				 /*@    }                                                                               */

				  }
				  else
				  {
				    retVal = FOTA_JOB_FAILED_CALL_OUT;
				  }
			  }
			  else
			  {
			    retVal = FOTA_JOB_FAILED_CALL_OUT;
			  }

		     #endif

		}
	}
	else
	{
	  retVal = FOTA_JOB_FAILED_CALL_OUT;
	}

	return retVal;
}
#endif


#if (FOTA_MCU_MEMORY_ACCESS_TYPE!=FOTA_SINGLE_TYPE)
FUNC(Fota_JobResultType_CallOut, FOTA_CODE) Fota_DualMemSwUnitsVerDependChk_UserCallout(void)
{
	VAR(Fota_JobResultType_CallOut, FOTA_CODE) retVal = FOTA_JOB_FAILED_CALL_OUT;
	/* version check rule                                                                      */
	/* You must check the version dependencies of all SwUnit                                   */
	/* Here, version dependency between SwUnits is checked.                                    */
	/* The version location is the SwUnit location in the inactive area                        */
	/* In the case of Non MMU, only a single SwUnit is supported, so it always returns as E_OK */

	#if(FOTA_MCU_MEMORY_ACCESS_TYPE==FOTA_MMU_TYPE)
	/* Version comare code should be bellow */






	  retVal = FOTA_JOB_OK_CALL_OUT;

	#else
	  retVal = FOTA_JOB_OK_CALL_OUT;
    #endif


	return retVal;
}
#endif


#if ((FOTA_DOWNGRADE_PROTECTION_SINGLE == STD_ON) &&\
  (FOTA_MCU_MEMORY_ACCESS_TYPE == FOTA_SINGLE_TYPE))
/* polyspace-begin MISRA-C3:8.13 [Justified:Low] "Not a defect" */
static FUNC(Fota_VersionCompareCallOutType, FOTA_CODE) Fota_CompareVersion_UserCallout(
                                        uint8 *newVer, uint8 lengthNewVer,
                                        uint8 *currentVersion, uint8 lengthCurrent)
/* polyspace-end MISRA-C3:8.13 [Justified:Low] "Not a defect" */
{
  Fota_VersionCompareCallOutType result=FOTA_VERSION_CHECK_CALLOUT_EQUAL;
  uint8 index;

  if (lengthNewVer > lengthCurrent)
  {
    result = FOTA_VERSION_CHECK_CALLOUT_GREATER;
  }
  else if (lengthCurrent > lengthNewVer)
  {
    result = FOTA_VERSION_CHECK_CALLOUT_SMALLER;
  }
  else
  {
    /* Check the Header is fully written */
    for (index = 0; index < lengthCurrent; index++)
    {
      if (currentVersion[index] == newVer[index])
      {
        result = FOTA_VERSION_CHECK_CALLOUT_EQUAL;
      }
      else if (newVer[index] > currentVersion[index])
      {
        result = FOTA_VERSION_CHECK_CALLOUT_GREATER;
      }
      else
      {
        result = FOTA_VERSION_CHECK_CALLOUT_SMALLER;
      }

      if (result!=FOTA_VERSION_CHECK_CALLOUT_EQUAL)
      {
        break;
      }
    }
  }
  return result;
}
#endif /* #if (FOTA_DOWNGRADE_PROTECTION_DUAL == FOTA_STD_ON) */

#if ((FOTA_DOWNGRADE_PROTECTION_SINGLE == STD_ON) &&\
  (FOTA_MCU_MEMORY_ACCESS_TYPE == FOTA_SINGLE_TYPE))
/* polyspace-begin MISRA-C3:2.7,8.13 [Justified:Low] "Not a defect" */
FUNC(Std_ReturnType, FOTA_CODE) Fota_SvcCheckVersion(uint8 *newVer, uint8 lengthNewVer,
                                    uint8 *currentVersion, uint8 lengthCurrent)
/* polyspace-end MISRA-C3:2.7,8.13 [Justified:Low] "Not a defect" */
{
  Std_ReturnType retVal=E_NOT_OK;
  Dcm_SecLevelType  secLevel;
  Fota_VersionCompareCallOutType result;
  if (Dcm_GetSecurityLevel(&secLevel) == (Std_ReturnType)E_OK)
  {
    /* rollback case (OEUK)*/
    if (secLevel == FOTA_SECURITY_ROW_L10)
    {
      retVal = E_OK;
    }
    else
    {
      result = Fota_CompareVersion_UserCallout(newVer, lengthNewVer,
                                          currentVersion, lengthCurrent);
      /* This is HAE test code, Do not use this. */
      if ((FOTA_VERSION_CHECK_CALLOUT_GREATER == result) ||
        (FOTA_VERSION_CHECK_CALLOUT_EQUAL == result))
      {
        retVal = E_OK;
      }
      else
      {
        retVal = E_NOT_OK;
      }
    }
    if (E_OK == retVal)
    {
      /* version check rule                                                                      */
      /* You must check the version dependencies of all SwUnit                                   */
      /* Here, version dependency between SwUnits is checked.                                    */
    }
  }
  /* User should make own version check logic here. */
  return retVal;
}
#endif /* #if ((FOTA_DOWNGRADE_PROTECTION_SINGLE == STD_ON) && (FOTA_MCU_MEMORY_ACCESS_TYPE==FOTA_SINGLE_TYPE)) */

FUNC(Fota_JobResultType_CallOut, FOTA_CODE) Fota_SecureBootMacUpdate(void)
{
	Fota_JobResultType_CallOut jobResult = FOTA_JOB_FAILED_CALL_OUT;


#if(FOTA_STD_ON == FOTA_FBL_SWUNIT_USED)
  /* After Implementation, comment or erase the #error line */
  #error "--------------------------------------------------------------------Please Implement Fota_SecureBootMacUpdate when FBL SwUnit is configured & HSM Version Must be upper than or equal to 2.8.0.0 --------------------------------------------------------------------"
#endif
	/* Hae HSM Use Case */
#if (FOTA_STD_ON == FOTA_SF20_ENABLE)

#if (HWRESOURCE_VENDOR(HWRESOURCE_NXP))
	  jobResult=Fota_S32k3_SecureBootProcess();

#else


	HSM_SECURITY_INFO_t rst_HsmSecInfo;
	HSM_VERSION_CTX_t   rst_HsmVerInfo;
	uint32              rul_HsmVer;

	FOTA_MEMSET(&rst_HsmSecInfo, 0, sizeof(rst_HsmSecInfo));
	FOTA_MEMSET(&rst_HsmVerInfo, 0, sizeof(rst_HsmVerInfo));

	if((HSM_GetAllSecurityInfo(&rst_HsmSecInfo)==E_OK) &&
	   (HSM_GetVersionInfo(&rst_HsmVerInfo)==E_OK))
	{

		/* SecureBoot Not Enabled */
    /* polyspace-begin MISRA-C3:10.4 [Justified:Low] "No Impact of this rule violation" */
		if((rst_HsmSecInfo.secureBootState == HSM_SECUREBOOT_DISABLE) ||
		   (rst_HsmSecInfo.secureBootState == HSM_SECUREBOOT_NOT_PERFORMED))
    /* polyspace-end MISRA-C3:10.4 [Justified:Low] "No Impact of this rule violation" */
		{
			jobResult = FOTA_JOB_OK_CALL_OUT;
		}
		else /* SecureBoot Enabled */
		{
			rul_HsmVer = (uint32)FOTA_ZERO;
			rul_HsmVer|= (uint32)(rst_HsmVerInfo.hsmMajorVersion)<<16;
			rul_HsmVer|= (uint32)(rst_HsmVerInfo.hsmMinorVersion)<<8;
			rul_HsmVer|= (uint32)(rst_HsmVerInfo.hsmPatchVersion);
      /* polyspace-begin CWE:1071 [Not a defect:Low] "Not a defect : User Code" */ 
 		  if(rul_HsmVer>=FOTA_SUP_HSM_VER)
			{
 	        /*****************************************/
 	        /* User Should fill Mac Update code here */
 	        /* Mac Update OK : retVal = E_OK         */
 	        /* Mac Update NG : retVal = E_NOT_OK     */
 	        /*****************************************/









 	        /*****************************************/
			}
      /* polyspace-end CWE:1071 [Not a defect:Low] "Not a defect : User Code" */ 
 		  else /* in case of Not Support Version, It should return E_NOT_OK for fail of activation */
 		  {
 		  	jobResult = FOTA_JOB_FAILED_CALL_OUT;
 		  }
		}
	}
	else /* HSM is not working */
	{
		jobResult = FOTA_JOB_FAILED_CALL_OUT;
	}

#endif
#endif
	return jobResult;
}

/* polyspace-begin MISRA-C3:2.7,8.13,18.1 [Justified:Low] "Not a defect" */

FUNC (Std_ReturnType, FOTA_CODE) Fota_ProcessReadActiveArea_UserCallout
(
  VAR(uint16, AUTOMATIC) InEcuSwUnit,
  VAR(uint8, AUTOMATIC) OpStatus,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpOut_MemoryArea,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpErrorCode
)
{
  FOTA_UNUSED(InEcuSwUnit);
  FOTA_UNUSED(OpStatus);
  FOTA_UNUSED(LpOut_MemoryArea);
	/* if It is not used, LddRetVal should be E_NOT_OK */
  *LpErrorCode = DCM_E_REQUESTOUTOFRANGE;
  return (E_NOT_OK);

}

FUNC (Std_ReturnType, FOTA_CODE) Fota_ProcessActivate_UserCallout
(
  VAR(uint8, AUTOMATIC) InMemArea,
  VAR(uint16, AUTOMATIC) InEcuSwUnit,
  VAR(uint8, AUTOMATIC) OpStatus,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpErrorCode
)
{
  VAR(Std_ReturnType, AUTOMATIC) retVal;

  FOTA_UNUSED(InMemArea);
  FOTA_UNUSED(InEcuSwUnit);
  FOTA_UNUSED(OpStatus);

  #if (FOTA_IMPLEMENTATION_RULE==FOTA_OTA_ES98765_01)
  /* if It is not used, LddRetVal should be E_NOT_OK in ES98765_01 */
  *LpErrorCode = DCM_E_REQUESTOUTOFRANGE;
  retVal = E_NOT_OK;
  #elif (FOTA_IMPLEMENTATION_RULE==FOTA_OTA_ES98765_02)
  /* if It is not used, LddRetVal should be E_OK in ES98765_02 */
  FOTA_UNUSED(LpErrorCode);
  retVal = E_OK;
  #endif

  return (retVal);
}

FUNC (Std_ReturnType, FOTA_CODE) Fota_ProcessEraseTargetArea_UserCallout
(
  VAR(uint8, AUTOMATIC) InMemArea,
  VAR(uint16, AUTOMATIC) InEcuSwUnit,
  VAR(uint8, AUTOMATIC) OpStatus,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpOut_MemoryArea,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpErrorCode
)
{
  FOTA_UNUSED(InMemArea);
  FOTA_UNUSED(InEcuSwUnit);
  FOTA_UNUSED(OpStatus);
  FOTA_UNUSED(LpOut_MemoryArea);
	/* if It is not used, LddRetVal should be E_NOT_OK */
  *LpErrorCode = DCM_E_REQUESTOUTOFRANGE;
  return (E_NOT_OK);
}

FUNC(Std_ReturnType, FOTA_CODE) Fota_ProcessRequestDownload_UserCallout
(
  Dcm_OpStatusType OpStatus,
  uint8 DataFormatIdentifier,
  uint32 MemoryAddress,
  uint32 MemorySize,
  P2VAR(uint32, AUTOMATIC, FOTA_PRIVATE_DATA) LpBlockLength,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpErrorCode
)
{
  FOTA_UNUSED(OpStatus);
  FOTA_UNUSED(DataFormatIdentifier);
  FOTA_UNUSED(MemoryAddress);
  FOTA_UNUSED(MemorySize);
  FOTA_UNUSED(LpBlockLength);
	/* if It is not used, LddRetVal should be E_NOT_OK */
  *LpErrorCode = DCM_E_REQUESTOUTOFRANGE;
  return (E_NOT_OK);
}

FUNC(Dcm_ReturnWriteMemoryType, FOTA_CODE) Fota_ProcessTransferDataWrite_UserCallout
(
  Dcm_OpStatusType OpStatus,
  uint8 MemoryIdentifier /* Not Supported Argument */,
  uint32 MemoryAddress,
  uint32 MemoryWriteLen,
  P2CONST(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) pWriteData
)
{
  FOTA_UNUSED(OpStatus);
  FOTA_UNUSED(MemoryIdentifier);
  FOTA_UNUSED(MemoryAddress);
  FOTA_UNUSED(MemoryWriteLen);
  FOTA_UNUSED(pWriteData);
	/* if It is not used, LddRetVal should be E_NOT_OK */
  return (E_NOT_OK);
}

FUNC (Std_ReturnType, FOTA_CODE) Fota_ProcessRequestTransferExit_UserCallout
(
  Dcm_OpStatusType OpStatus,
  P2VAR(uint8, AUTOMATIC, DCM_APPL_DATA) LpMemoryData,
  uint32* LulParameterRecordSize,
  P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, FOTA_PRIVATE_DATA)LpErrorCode
)
{
  FOTA_UNUSED(OpStatus);
  FOTA_UNUSED(LpMemoryData);
  FOTA_UNUSED(LulParameterRecordSize);
	/* if It is not used, LddRetVal should be E_NOT_OK */
  *LpErrorCode = DCM_E_REQUESTOUTOFRANGE;
  return (E_NOT_OK);
}

FUNC (Std_ReturnType, FOTA_CODE) Fota_ProcessVerify_UserCallout
(
  VAR(uint8, AUTOMATIC) InMemArea,
  VAR(uint16, AUTOMATIC) InEcuSwUnit,
  VAR(uint8, AUTOMATIC) OpStatus,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpOut_MemoryArea,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpErrorCode
)
{
  FOTA_UNUSED(InMemArea);
  FOTA_UNUSED(InEcuSwUnit);
  FOTA_UNUSED(OpStatus);
  FOTA_UNUSED(LpOut_MemoryArea);
	/* if It is not used, LddRetVal should be E_NOT_OK */
  *LpErrorCode = DCM_E_REQUESTOUTOFRANGE;
  return (E_NOT_OK);
}

FUNC (Std_ReturnType, FOTA_CODE) Fbl_SelectEntryPoint(
  P2VAR(uint32, AUTOMATIC, FOTA_PRIVATE_DATA) Lu32_EntryPointAddress)
{
  #if 0
  Std_ReturnType retVal = E_NOT_OK;
  *Lu32_EntryPointAddress = 0UL;
  #else
  Std_ReturnType retVal = E_OK;
  FOTA_UNUSED(Lu32_EntryPointAddress);
  #endif
  /* user code */
  return (retVal);
}

FUNC (void, FOTA_CODE) Fota_GetAreaSyncState_UserCallout
(
  VAR(Fota_SyncStatType, AUTOMATIC) Fota_AreaSync_State
)
{
  /* if It is not used, LddRetVal should be E_OK */
  FOTA_UNUSED(Fota_AreaSync_State);
}

FUNC (Std_ReturnType, FOTA_CODE) Fota_Use_Sync_UserCallout(void)
{
  Std_ReturnType retVal = E_OK;
  /* After checking below error, comment or erase the #error line */
  #if ((FOTA_MCU_MEMORY_ACCESS_TYPE == FOTA_MMU_TYPE) && (FOTA_NUM_OF_SWUNIT > 1U))
    #error "If there are more than two SwUnits, sync operation must be performed."
  #endif
  
   /* 
   * If FOTA_NUM_OF_SWUNIT == 1U
   * If you don't want to use sync operation while finish update service, set retVal to E_NOT_OK
   * retVal = E_NOT_OK;
   * 
   * If FOTA_NUM_OF_SWUNIT > 1U 
   * retVal must be E_OK if number of SwUnit is more than 1U.
   */
  
  return retVal;
}

/*******************************************************************************
** Function Name        : Fota_ChkActKey                                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : request function to set top priority SwUnit idx     **
**                                                                            **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Reentrant                                       **
**                                                                            **
** Input Parameters     : KeyMgr,EcuSwUnitIdx                                 **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : none                                                **
**                                                                            **
** Remarks              :                                                     **
*******************************************************************************/
FUNC(Std_ReturnType,FOTA_CODE) Fota_ChkActKey(
		  VAR(uint8,AUTOMATIC) EcuSwUnitIdx,
			VAR(Fota_ChkKeyAreaType,AUTOMATIC) KeyArea)
{
	const Fota_TargetBlockSwUnitType *pActPartBlockPtr;
	#if(FOTA_MCU_MEMORY_ACCESS_TYPE==FOTA_MMU_TYPE) /* MMU TYPE */
	VAR(uint8,AUTOMATIC)             ActMemoryInstance;
	VAR(uint32,AUTOMATIC)            ActMagicKeyAreaSize;
	#endif
	VAR(uint32,AUTOMATIC)            ActMagicKeyAreaAddr;
	Fota_MagicKeyAreaType            *pActMagicKeyArea;

	VAR(Std_ReturnType,AUTOMATIC)    retVal=E_NOT_OK;

	VAR(uint32,AUTOMATIC) ActActKeyCnt;

	Fota_BeforeFlashReadFunc();

	pActPartBlockPtr  = Fota_Gast_SwUnitTable[EcuSwUnitIdx].PartitionInfoPtr;
	ActMagicKeyAreaAddr = (uint32)(pActPartBlockPtr->StartAddress);

	#if(FOTA_MCU_MEMORY_ACCESS_TYPE==FOTA_MMU_TYPE) /* MMU TYPE */
	ActMemoryInstance = Fota_Gast_SwUnitTable[EcuSwUnitIdx].PflsInstanceId;
	ActMagicKeyAreaSize = sizeof(Fota_MagicKeyAreaType);
	#endif

	/* polyspace-begin DEFECT:PTR_CAST, CERT-C:INT36-C, MISRA-C3:11.3,11.4 [Justified:Medium] "The integer value represents the register address. It should be casted to an address so that
	* the register value can be read via the address" */
	if(KeyArea==FOTA_TARGET_AREA)
	{
	  #if(FOTA_MCU_MEMORY_ACCESS_TYPE==FOTA_MMU_TYPE) /* MMU TYPE */
		/* polyspace-begin CERT-C:EXP39-C [Justified:Low] "This conversion is used for OSS. they are same type" */
		if(E_OK == Fota_PflsGetCovAddr(ActMemoryInstance, \
									   FOTA_ALT_ADDR, \
									   &ActMagicKeyAreaAddr, \
									   &ActMagicKeyAreaSize))
		/* polyspace-end CERT-C:EXP39-C [Justified:Low] "This conversion is used for OSS. they are same type" */
	  #endif
		{
			pActMagicKeyArea = (Fota_MagicKeyAreaType *)(ActMagicKeyAreaAddr);
			ActActKeyCnt = Fota_ReadActKeyCnt(pActMagicKeyArea);

			if(ActActKeyCnt>FOTA_ZERO)
			{
				retVal=E_OK;
			}
		}
	}
	else
	{
		pActMagicKeyArea = (Fota_MagicKeyAreaType *)(ActMagicKeyAreaAddr);
		ActActKeyCnt = Fota_ReadActKeyCnt(pActMagicKeyArea);

		if(ActActKeyCnt>FOTA_ZERO)
		{
			retVal=E_OK;
		}
	}
	/* polyspace-end DEFECT:PTR_CAST, CERT-C:INT36-C, MISRA-C3:11.3,11.4 [Justified:Medium] "The integer value represents the register address. It should be casted to an address so that
	* the register value can be read via the address" */

	Fota_AfterFlashReadFunc();

	return retVal;
}

/*******************************************************************************
** Function Name        : Fota_ChkVfyKey                                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Check verify key in SwUnit Area                     **
**                                                                            **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Reentrant                                       **
**                                                                            **
** Input Parameters     : EcuSwUnitIdx                                        **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : none                                                **
**                                                                            **
** Remarks              :                                                     **
*******************************************************************************/
FUNC(Std_ReturnType,FOTA_CODE) Fota_ChkVfyKey(
		  VAR(uint8,AUTOMATIC) EcuSwUnitIdx,
			VAR(Fota_ChkKeyAreaType,AUTOMATIC) KeyArea)
{
	VAR(Std_ReturnType,AUTOMATIC)    retVal=E_NOT_OK;

	const Fota_TargetBlockSwUnitType *pTgtPartBlockPtr;
	Fota_MagicKeyAreaType            *pTgtMagicKeyArea;

	#if(FOTA_MCU_MEMORY_ACCESS_TYPE==FOTA_MMU_TYPE) /* MMU TYPE */
	VAR(uint8,AUTOMATIC)             TgtMemoryInstance;
	VAR(uint32,AUTOMATIC)            TgtMagicKeyAreaSize;
	#endif

	VAR(uint32,AUTOMATIC)            TgtMagicKeyAreaAddr;

	Fota_BeforeFlashReadFunc();


	pTgtPartBlockPtr = Fota_Gast_SwUnitTable[EcuSwUnitIdx].PartitionInfoPtr;
	TgtMagicKeyAreaAddr = (uint32)(pTgtPartBlockPtr->StartAddress);

	#if(FOTA_MCU_MEMORY_ACCESS_TYPE==FOTA_MMU_TYPE) /* MMU TYPE */
	TgtMemoryInstance = Fota_Gast_SwUnitTable[EcuSwUnitIdx].PflsInstanceId;
	TgtMagicKeyAreaSize = sizeof(Fota_MagicKeyAreaType);
	#endif

	/* polyspace-begin DEFECT:PTR_CAST, CERT-C:INT36-C, MISRA-C3:11.3,11.4 [Justified:Medium] "The integer value represents the register address. It should be casted to an address so that
	* the register value can be read via the address" */
	if(KeyArea==FOTA_TARGET_AREA)
	{
	  #if(FOTA_MCU_MEMORY_ACCESS_TYPE==FOTA_MMU_TYPE) /* MMU TYPE */
		/* polyspace-begin CERT-C:EXP39-C [Justified:Low] "This conversion is used for OSS. they are same type" */
		if(E_OK == Fota_PflsGetCovAddr(TgtMemoryInstance, \
									   FOTA_ALT_ADDR, \
									   &TgtMagicKeyAreaAddr, \
									   &TgtMagicKeyAreaSize))
		/* polyspace-end CERT-C:EXP39-C [Justified:Low] "This conversion is used for OSS. they are same type" */
	  #endif
		{
			pTgtMagicKeyArea = (Fota_MagicKeyAreaType *)TgtMagicKeyAreaAddr;

			if((pTgtMagicKeyArea->VfyKeyPage.KeyElement.OrgKey==FOTA_VERIFY_SECURITY_KEY_VALUE)&&
			   (pTgtMagicKeyArea->VfyKeyPage.KeyElement.CpyKey==FOTA_VERIFY_SECURITY_KEY_VALUE))
			{
				retVal=E_OK;
			}
		}
	}
	else
	{
		pTgtMagicKeyArea = (Fota_MagicKeyAreaType *)TgtMagicKeyAreaAddr;

		if((pTgtMagicKeyArea->VfyKeyPage.KeyElement.OrgKey==FOTA_VERIFY_SECURITY_KEY_VALUE)&&
		   (pTgtMagicKeyArea->VfyKeyPage.KeyElement.CpyKey==FOTA_VERIFY_SECURITY_KEY_VALUE))
		{
			retVal=E_OK;
		}
	}
	/* polyspace-end DEFECT:PTR_CAST, CERT-C:INT36-C, MISRA-C3:11.311.4 [Justified:Medium] "The integer value represents the register address. It should be casted to an address so that
	* the register value can be read via the address" */

  Fota_AfterFlashReadFunc();

	return retVal;
}

/* Start Pfls user callout */
/*******************************************************************************
** Function Name        : Fota_PflsUseCallout                               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Determine whether to use user callout or not        **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : none                                                **
**                                                                            **
** Remarks              :                                                     **
*******************************************************************************/
FUNC(Std_ReturnType, FOTA_CODE) Fota_PflsUseCallout
(
  VAR(uint32, AUTOMATIC) rul_MemoryInstance
)
{
  /* If current memory instance do not use user callout, return E_NOT_OK*/
  Std_ReturnType retVal = E_NOT_OK;
  FOTA_UNUSED(rul_MemoryInstance);
  return (retVal);
}

FUNC (void, FOTA_CODE) Fota_PflsInit_UserCallout
(
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) Fota_Lu8_UseInternal
)
{
	/* if *Fota_Lu8_UseInternal is FALSE, internal function will be not called */
  FOTA_UNUSED(Fota_Lu8_UseInternal);
}

FUNC (void, FOTA_CODE) Fota_PflsDeinit_UserCallout
(
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) Fota_Lu8_UseInternal
)
{
	/* if *Fota_Lu8_UseInternal is FALSE, internal function will be not called */
  FOTA_UNUSED(Fota_Lu8_UseInternal);
}

FUNC (Std_ReturnType, FOTA_CODE) Fota_PflsCancelReq_UserCallout
(
  VAR(uint32, AUTOMATIC) rul_MemoryInstance
)
{
	/* if It is not used, LddRetVal should be E_OK */
  FOTA_UNUSED(rul_MemoryInstance);
  return (E_OK);
}

FUNC(Std_ReturnType, FOTA_CODE) Fota_PflsEraseRequest_UserCallout
(
  VAR(uint32, AUTOMATIC) rul_MemoryInstance,
  VAR(uint32, AUTOMATIC) areaAddress,
  VAR(uint32, AUTOMATIC) eraseLen
)
{
	/* if It is not used, LddRetVal should be E_OK */
  FOTA_UNUSED(rul_MemoryInstance);
  FOTA_UNUSED(areaAddress);
  FOTA_UNUSED(eraseLen);
  return (E_OK);
}

FUNC(Std_ReturnType, FOTA_CODE) Fota_PflsWriteRequest_UserCallout
(
  VAR(uint32, AUTOMATIC) rul_MemoryInstance,
  VAR(uint32, AUTOMATIC) rul_WriteStartAddr,
  P2CONST(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) rup_Write_buff,
  VAR(uint32, AUTOMATIC) rul_write_size
)
{
	/* if It is not used, LddRetVal should be E_OK */
  FOTA_UNUSED(rul_MemoryInstance);
  FOTA_UNUSED(rul_WriteStartAddr);
  FOTA_UNUSED(rup_Write_buff);
  FOTA_UNUSED(rul_write_size);
  return (E_OK);
}

FUNC (Std_ReturnType, FOTA_CODE) Fota_PflsReadRequest_UserCallout
(
  VAR(uint32, AUTOMATIC) rul_MemoryInstance,
  VAR(uint32, AUTOMATIC) rul_ReadStartAddr,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) rup_Read_buff,
  VAR(uint32, AUTOMATIC) rul_read_size
)
{
	/* if It is not used, LddRetVal should be E_OK */
  FOTA_UNUSED(rul_MemoryInstance);
  FOTA_UNUSED(rul_ReadStartAddr);
  FOTA_UNUSED(rup_Read_buff);
  FOTA_UNUSED(rul_read_size);
  return (E_OK);
}

FUNC (Std_ReturnType, FOTA_CODE) Fota_PflsSwapBankRequest_UserCallout
(
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) Fota_Lu8_UseInternal
)
{
  /* if *Fota_Lu8_UseInternal is FALSE, internal function will be not called */
  FOTA_UNUSED(Fota_Lu8_UseInternal);
  /* if It is not used, LddRetVal should be E_OK */
  return (E_OK);
}

FUNC (Std_ReturnType, FOTA_CODE) Fota_PflsResumeRequest_UserCallout
(
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) Fota_Lu8_UseInternal
)
{
  /* if *Fota_Lu8_UseInternal is FALSE, internal function will be not called */
  FOTA_UNUSED(Fota_Lu8_UseInternal);
  /* if It is not used, LddRetVal should be E_OK */
  return (E_OK);
}

FUNC (Std_ReturnType, FOTA_CODE) Fota_PflsSuspendRequest_UserCallout
(
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) Fota_Lu8_UseInternal
)
{
  /* if *Fota_Lu8_UseInternal is FALSE, internal function will be not called */
  FOTA_UNUSED(Fota_Lu8_UseInternal);
  /* if It is not used, LddRetVal should be E_OK */
  return (E_OK);
}

FUNC (Mem_76_Pfls_JobResultType_CallOut, FOTA_CODE) Fota_PflsGetJobResult_UserCallout
(
  VAR(uint32, AUTOMATIC) rul_MemoryInstance
)
{
	Mem_76_Pfls_JobResultType_CallOut jobResult;
  /* if It is not used, LddRetVal should be E_OK */
  FOTA_UNUSED(rul_MemoryInstance);
  jobResult = MEM_JOB_OK_CALL_OUT;
  return (jobResult);
}

FUNC (Std_ReturnType, FOTA_CODE) Fota_PflsGetActiveBank_UserCallout
(
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) pReadBank,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) Fota_Lu8_UseInternal
)
{
  /* if *Fota_Lu8_UseInternal is FALSE, internal function will be not called */
  /* Using both Fota_PflsGetActiveBank_UserCallout and internal function is not allowed */
  FOTA_UNUSED(Fota_Lu8_UseInternal);
  /* if It is not used, LddRetVal should be E_OK */
  FOTA_UNUSED(pReadBank);
  return (E_OK);
}

FUNC (Std_ReturnType, FOTA_CODE) Fota_PflsGetCovAddr_UserCallout
(
  VAR(uint32, AUTOMATIC) rul_MemoryInstance,
  VAR(Fota_HwSpSvAddrType_CallOut ,AUTOMATIC) ren_Fota_HwSpSvAddrType,
  P2VAR(uint32, AUTOMATIC, FOTA_PRIVATE_DATA) rup_StdAddr,
  P2VAR(uint32, AUTOMATIC, FOTA_PRIVATE_DATA) rup_length
)
{
  /* if It is not used, LddRetVal should be E_OK */
  FOTA_UNUSED(rul_MemoryInstance);
  FOTA_UNUSED(ren_Fota_HwSpSvAddrType);
  FOTA_UNUSED(rup_StdAddr);
  FOTA_UNUSED(rup_length);
  return (E_OK);
}

FUNC (Std_ReturnType, FOTA_CODE) Fota_PflsTgtAreaSet_UserCallout
(
  VAR(uint32, AUTOMATIC) rul_MemoryInstance,
  VAR(Fota_HwSpSvAddrType_CallOut, AUTOMATIC) rue_HwSpSvAddrType
)
{
  /* if It is not used, LddRetVal should be E_OK */
  FOTA_UNUSED(rul_MemoryInstance);
  FOTA_UNUSED(rue_HwSpSvAddrType);
  return (E_OK);
}

FUNC (Std_ReturnType, FOTA_CODE) Fota_PflsGetFlashAlignment_UserCallout
(
  VAR(uint32, AUTOMATIC) rul_MemoryInstance,
  P2VAR(uint32, AUTOMATIC, FOTA_PRIVATE_DATA) rup_AlineVal
)
{
  /* if It is not used, LddRetVal should be E_OK */
  FOTA_UNUSED(rul_MemoryInstance);
  FOTA_UNUSED(rup_AlineVal);
  return (E_OK);
}

FUNC (Std_ReturnType, FOTA_CODE) Fota_PflsGetSectorSize_UserCallout
(
  VAR(uint32, AUTOMATIC) rul_MemoryInstance,
  P2VAR(uint32, AUTOMATIC, FOTA_PRIVATE_DATA) rup_AlineVal,
  VAR(uint32, AUTOMATIC) address
)
{
  /* if It is not used, LddRetVal should be E_OK */
  FOTA_UNUSED(rul_MemoryInstance);
  FOTA_UNUSED(rup_AlineVal);
  FOTA_UNUSED(address);
  return (E_OK);
}

FUNC (Std_ReturnType, FOTA_CODE) Fota_PostCheckMemory_UserCallout
(
  VAR(uint8, AUTOMATIC) InMemArea,
  VAR(uint16, AUTOMATIC) InEcuSwUnit,
  VAR(uint8, AUTOMATIC) OpStatus,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpOut_MemoryArea,
  P2VAR(uint8, AUTOMATIC, FOTA_PRIVATE_DATA) LpErrorCode
)
{
  /* if It is not used, LddRetVal should be E_OK */
  FOTA_UNUSED(InMemArea);
  FOTA_UNUSED(InEcuSwUnit);
  FOTA_UNUSED(OpStatus);
  FOTA_UNUSED(LpOut_MemoryArea);
  FOTA_UNUSED(LpErrorCode);
  return (E_OK);
}

FUNC (Std_ReturnType, FOTA_CODE) Fota_SingleMemDependencyVersionCheck_UserCallout(Fota_SvcOrVerifyKeyType option)
{
  Std_ReturnType retVal;
  /* Erase Action Sample Cases for FOTA_SVC_CHECK
   * ------------------------------------------------------------------------
   * If retVal is E_OK :
   * 1) case SwUnit1-VERSION_OK, SwUnit2-VERSION_OK : NO Erase (Reprogram Success)
   * 2) case SwUnit1-VERSION_NOK, SwUnit2-VERSION_OK : erase SwUnit1 and SwUnit2
   * 3) case SwUnit1-VERSION_OK, SwUnit2-VERSION_NOK : erase SwUnit1 and SwUnit2
   * 4) case SwUnit1-VERSION_NOK, SwUnit2-VERSION_NOK : erase SwUnit1 and SwUnit2
   * -------------------------------------------------------------------------
   * If retVal is E_NOT_OK :
   * 1) case SwUnit1-VERSION_OK, SwUnit2-VERSION_OK : NO Erase (Reprogram Success)
   * 2) case SwUnit1-VERSION_NOK, SwUnit2-VERSION_OK : only erase SwUnit1
   * 3) case SwUnit1-VERSION_OK, SwUnit2-VERSION_NOK : only erase SwUnit2
   * 4) case SwUnit1-VERSION_NOK, SwUnit2-VERSION_NOK : erase SwUnit1 and SwUnit2
   * ------------------------------------------------------------------------
   */
  /* Sample Cases for FOTA_VERIFY_KEY_CHECK
   * ------------------------------------------------------------------------
   * If retVal is E_OK :
   * 1) case SwUnit1-VERIFY_KEY_OK, SwUnit2-VERIFY_KEY_OK : NO Erase (Reprogram Success)
   * 2) case SwUnit1-VERIFY_KEY_NOT_OK, SwUnit2-VERIFY_KEY_OK : erase SwUnit1 and SwUnit2
   * 3) case SwUnit1-VERIFY_KEY_OK, SwUnit2-VERIFY_KEY_NOT_OK : erase SwUnit1 and SwUnit2
   * 4) case SwUnit1-VERIFY_KEY_NOT_OK, SwUnit2-VERIFY_KEY_NOT_OK : erase SwUnit1 and SwUnit2
   * -------------------------------------------------------------------------
   * If retVal is E_NOT_OK :
   * 1) case SwUnit1-VERIFY_KEY_OK, SwUnit2-VERIFY_KEY_OK : NO Erase (Reprogram Success)
   * 2) case SwUnit1-VERIFY_KEY_NOT_OK, SwUnit2-VERIFY_KEY_OK : erase SwUnit1
   * 3) case SwUnit1-VERIFY_KEY_OK, SwUnit2-VERIFY_KEY_NOT_OK : erase SwUnit2
   * 4) case SwUnit1-VERIFY_KEY_NOT_OK, SwUnit2-VERIFY_KEY_NOT_OK : erase SwUnit1 and SwUnit2
   * ------------------------------------------------------------------------
   */

  if (FOTA_SVC_CHECK == option)
  {
    retVal = E_NOT_OK;
  }
  else
  {
    retVal = E_NOT_OK;
  }

  return retVal;
}

#endif /* #ifndef FOTA_INTEGRATION_SINGLEMEM_PLATFORM */

/* End Pfls user callout */
/* polyspace-end MISRA-C3:2.7,8.13,18.1 [Justified:Low] "Not a defect" */
/* polyspace-end MISRA-C3:20.9 [Justified:Low] "Not a defect" */
/* polyspace-end MISRA-C3:2.2 [Not a defect:Low] "No Impact of this rule violation" */
/* polyspace-end CODE-METRIC:VG,LEVEL,PATH,FXLN,PARAM [Justified:Low] "Conditional Pass : User Code" */
/* polyspace-end CWE:128,704 [Not a defect:Low] "Not a defect" */ 
/*******************************************************************************
**                             End of File                                    **
*******************************************************************************/
