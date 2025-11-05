/*!
  @file Crypto_76_HaeModule_Cfg.c
  @brief Crypto configuration source file
  @note Copyright 2020 by HYUNDAI AUTOEVER Corp. All rights reserved.
*/
#if 0 /* mobilgene doesn't support this header file */
#include "StandardTypes.h"
#else
#include "Std_Types.h"
#endif
#include "Csm.h"
#include "Crypto_76_HaeModule_Cfg.h"
#include "Crypto_76_HaeModule_Crypto.h"
#include "Crypto_76_HaeModule_Job.h"
#include "Crypto_76_HaeModule_HsmPrimitive.h"
#include "Crypto_76_HaeModule_CryptoLibPrimitive.h"

CryptoKey gHaeModule_CryptoKeys[HAEMODULE_CRYPTOKEYS_NUM];
CryptoDriverObject gHaeModule_CryptoDriverObjects[HAEMODULE_CRYPTOOBJECTS_NUM];

#define CRYPTO_76_HAEMODULE_START_ROM_CONST
#include "Crypto_76_HaeModule_MemMap.h"		/* polyspace MISRA-C-2023:20.1 [Justified:Low] "Indicate target memorymap of file" */
/* polyspace-begin MISRA-C-2023:5.2 [Not a defect:Unset] "Tooling error;distinguished by a clear identifier" */
/* polyspace-begin MISRA-C-2023:9.3 [Not a defect:Unset] "Initialization of variables depends on mobilgene settings" */
static const uint8 CryptoKeyElement_RandomSeed_L1_InitValue[4] = {0x01, 0x00, 0x00, 0x00};
static const uint8 CryptoKeyElement_Hash_Dummy_Fota_InitValue[32] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static const uint8 CryptoKeyElement_KeyDerivation_Algorithm_PBKDF2_InitValue[4] = {0x81, 0x00, 0x00, 0x00};
static const uint8 CryptoKeyElement_KeyDerivation_Password_PBKDF2_InitValue[504] = {0x15, 0x5a, 0x47, 0x59, 0xc9, 0xd4, 0x5f, 0xc8, 0xd3, 0xb8, 0x21, 0x7d, 0x2e, 0xa6, 0x44, 0xfc, 0x11, 0x35, 0xfa, 0x15, 0x9c, 0x3b, 0xa1, 0x17, 0x07, 0x57, 0xc0, 0xc2, 0xff, 0xeb, 0xa5, 0xf7, 0x58, 0xf8, 0x52, 0xc0, 0x18, 0x5d, 0xb1, 0x9b, 0x30, 0x0c, 0xb1, 0xde, 0xa8, 0xfa, 0x73, 0xc0, 0xd2, 0x96, 0x84, 0xce, 0x43, 0x2f, 0xae, 0x69, 0xb0, 0x8f, 0x72, 0x04, 0x86, 0x15, 0xa1, 0x26, 0xd9, 0x51, 0xd9, 0x15, 0x91, 0xae, 0x4e, 0x04, 0x5b, 0x5d, 0xa5, 0x97, 0xee, 0x43, 0x83, 0x7f, 0xc7, 0xbb, 0x0e, 0x12, 0x32, 0x9b, 0xbc, 0x25, 0xf5, 0x4b, 0xda, 0x89, 0x4c, 0x35, 0x27, 0xeb, 0x65, 0xb0, 0x39, 0x70, 0x0e, 0x44, 0xf5, 0x67, 0x00, 0xe8, 0x19, 0xa4, 0x3a, 0xd6, 0x83, 0x2e, 0x2e, 0x90, 0x36, 0x0d, 0xd7, 0xc4, 0xa7, 0x09, 0xc4, 0xcb, 0xa9, 0x77, 0x27, 0x1a, 0x0b, 0x91, 0xf6, 0xbe, 0xb5, 0xa5, 0x91, 0xf7, 0xce, 0x17, 0x10, 0x6f, 0xd6, 0x30, 0x4e, 0x7b, 0xe8, 0xd0, 0x60, 0xd9, 0x9b, 0xa1, 0x11, 0x9f, 0x61, 0x6c, 0xb2, 0x6b, 0x13, 0xa6, 0x79, 0xaa, 0xe0, 0xc9, 0x2c, 0xbf, 0x28, 0xd2, 0x06, 0x85, 0x11, 0xf7, 0x0b, 0xbe, 0x16, 0xcd, 0x82, 0xb2, 0xe5, 0xb1, 0xe7, 0xca, 0x9e, 0x0b, 0x5b, 0x12, 0x2f, 0x7a, 0x63, 0xea, 0x8a, 0x95, 0x82, 0xb6, 0x85, 0xea, 0x42, 0x2b, 0x6f, 0x6e, 0xa5, 0x27, 0x5d, 0xc1, 0x5e, 0x1f, 0xce, 0x4e, 0xcf, 0xaa, 0x19, 0x89, 0x88, 0xe5, 0xe4, 0xb7, 0xbb, 0xeb, 0x31, 0x42, 0x02, 0x1e, 0xb4, 0x6e, 0xbb, 0x4d, 0x86, 0x9b, 0x6f, 0x6b, 0x3a, 0x05, 0x64, 0xe5, 0xab, 0x7c, 0xcb, 0x59, 0xe7, 0x41, 0x4b, 0xa0, 0x3e, 0x89, 0xe2, 0xaf, 0x0a, 0x66, 0x46, 0x84, 0x1b, 0xfa, 0x17, 0x8e, 0x68, 0x9c, 0xa6, 0xe2, 0x59, 0x5d, 0x9d, 0x04, 0xa3, 0xbf, 0x10, 0x2e, 0x59, 0x76, 0x52, 0xb1, 0x25, 0xcd, 0xa1, 0x28, 0xdd, 0x69, 0x4f, 0x9a, 0x2f, 0xff, 0x85, 0xdc, 0x9e, 0x25, 0xc1, 0xb8, 0x79, 0xc5, 0x18, 0x3b, 0xba, 0x10, 0x5c, 0x6d, 0xc0, 0x8b, 0xde, 0xbb, 0xdf, 0xb5, 0xb1, 0xca, 0xb3, 0xc0, 0x55, 0x8e, 0x84, 0x44, 0x30, 0xe0, 0xa9, 0x4d, 0x8d, 0x4a, 0xd4, 0xa0, 0x4b, 0xf6, 0x0d, 0xbc, 0xc4, 0x63, 0xe5, 0x4d, 0x9f, 0x70, 0x8a, 0x2c, 0x50, 0x92, 0x69, 0xe9, 0xbd, 0x38, 0x40, 0x10, 0x48, 0xfa, 0x8b, 0xf1, 0xa2, 0x6d, 0x29, 0xaf, 0x40, 0x66, 0x54, 0x94, 0xb0, 0x19, 0x73, 0xbc, 0x9d, 0x74, 0xa1, 0x93, 0x10, 0x7c, 0xd2, 0x2c, 0x8b, 0x48, 0xdd, 0xb0, 0xae, 0xce, 0x05, 0xc7, 0x25, 0x86, 0x4a, 0xcc, 0x28, 0xa3, 0x48, 0x73, 0x7b, 0x4e, 0xa7, 0x0e, 0xe9, 0xbc, 0xa0, 0x10, 0x57, 0x46, 0x55, 0x94, 0x90, 0xaa, 0xa9, 0x31, 0x1e, 0x32, 0x68, 0xa0, 0x62, 0x47, 0x0d, 0x02, 0x05, 0x4d, 0x93, 0x95, 0x7b, 0xc8, 0x57, 0xe6, 0xd2, 0xb4, 0x80, 0xbd, 0x80, 0xe3, 0xe7, 0xcd, 0x11, 0xde, 0x77, 0xd1, 0x7b, 0x41, 0x5d, 0x00, 0xe4, 0x19, 0xdb, 0x60, 0xb4, 0x49, 0xd1, 0x64, 0x54, 0x3a, 0x5d, 0x06, 0xad, 0x0e, 0x22, 0xbf, 0x16, 0xd1, 0x8b, 0x78, 0x4e, 0x8d, 0x6e, 0x11, 0xd2, 0x6e, 0x2a, 0x6a, 0xee, 0x31, 0x09, 0xeb, 0x67, 0xb0, 0xdb, 0x1b, 0x5c, 0xe7, 0x84, 0x3c, 0x0b, 0x4c, 0xb1, 0x5e, 0x12, 0x32, 0x85, 0xbb, 0x33, 0x5e, 0x8f, 0x81, 0x49, 0x47, 0x52, 0xaf, 0x1e, 0xef, 0x26, 0x4e, 0x37, 0xb4, 0x32, 0xc3, 0xe2, 0xac, 0x08, 0x5f, 0x39, 0xb1, 0xef, 0xa1, 0x15, 0x8a, 0x9d, 0xf5, 0x23, 0x66, 0x8c, 0x72, 0xfe, 0x5a, 0x6b, 0xb5};
static const uint8 CryptoKeyElement_Dummy_InitValue[32] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
/* polyspace-end MISRA-C-2023:9.3 [Not a defect:Unset] "Initialization of variables depends on mobilgene settings" */
#define CRYPTO_76_HAEMODULE_STOP_ROM_CONST
#include "Crypto_76_HaeModule_MemMap.h"		/* polyspace MISRA-C-2023:20.1 [Justified:Low] "Indicate target memorymap of file" */

#define CRYPTO_76_HAEMODULE_START_RAM_VAR_CLEARED
#include "Crypto_76_HaeModule_MemMap.h"		/* polyspace MISRA-C-2023:20.1 [Justified:Low] "Indicate target memorymap of file" */
static uint8 CryptoKeyElement_RandomSeed_L1_Value[4];
static uint8 CryptoKeyElement_Hash_Dummy_Fota_Value[32];
static uint8 CryptoKeyElement_RSASSA_PKCS1_v1_5_Asims_Public_Key_Value[260];
static uint8 CryptoKeyElement_KeyDerivation_Algorithm_PBKDF2_Value[4];
static uint8 CryptoKeyElement_KeyDerivation_HsmKeyIndex_PBKDF2_Value[4];
static uint8 CryptoKeyElement_KeyDerivation_Iterations_PBKDF2_Value[4];
static uint8 CryptoKeyElement_KeyDerivation_Password_PBKDF2_Value[504];
static uint8 CryptoKeyElement_KeyDerivation_Salt_PBKDF2_Value[504];
static uint8 CryptoKeyElement_KeyDerivation_TargetKey_PBKDF2_Value[32];
static uint8 CryptoKeyElement_Fota_Decrypt0Cipher_Value[16];
static uint8 CryptoKeyElement_Fota_Decrypt0IV_Value[16];
static uint8 CryptoKeyElement_Fota_Mac0Key_Value[16];
static uint8 CryptoKeyElement_Dummy_Value[32];
#define CRYPTO_76_HAEMODULE_STOP_RAM_VAR_CLEARED
#include "Crypto_76_HaeModule_MemMap.h"		/* polyspace MISRA-C-2023:20.1 [Justified:Low] "Indicate target memorymap of file" */

#define CRYPTO_76_HAEMODULE_START_RAM_VAR_INIT
#include "Crypto_76_HaeModule_MemMap.h"		/* polyspace MISRA-C-2023:20.1 [Justified:Low] "Indicate target memorymap of file" */
static CryptoKeyElement CryptoKeyElement_RandomSeed_L1 = {4, 4, CryptoKeyElement_RandomSeed_L1_InitValue, CRYPTO_RA_ALLOWED, FALSE, FALSE, CRYPTO_WA_ALLOWED, CRYPTO_KE_FORMAT_BIN_OCTET, FALSE, 0, CryptoKeyElement_RandomSeed_L1_Value, HAEHSM_KEY_TYPE_NONE, 0};
static CryptoKeyElement CryptoKeyElement_Hash_Dummy_Fota = {1, 32, CryptoKeyElement_Hash_Dummy_Fota_InitValue, CRYPTO_RA_ALLOWED, FALSE, FALSE, CRYPTO_WA_ALLOWED, CRYPTO_KE_FORMAT_BIN_OCTET, FALSE, 0, CryptoKeyElement_Hash_Dummy_Fota_Value, HAEHSM_KEY_TYPE_NONE, 0};
static CryptoKeyElement CryptoKeyElement_RSASSA_PKCS1_v1_5_Asims_Public_Key = {1, 260, NULL, CRYPTO_RA_ALLOWED, FALSE, FALSE, CRYPTO_WA_ALLOWED, CRYPTO_KE_FORMAT_BIN_IDENT_PUBLICKEY, FALSE, 0, CryptoKeyElement_RSASSA_PKCS1_v1_5_Asims_Public_Key_Value, HAEHSM_KEY_TYPE_NONE, 0};
static CryptoKeyElement CryptoKeyElement_KeyDerivation_Algorithm_PBKDF2 = {15, 4, CryptoKeyElement_KeyDerivation_Algorithm_PBKDF2_InitValue, CRYPTO_RA_ALLOWED, FALSE, FALSE, CRYPTO_WA_ALLOWED, CRYPTO_KE_FORMAT_BIN_OCTET, FALSE, 0, CryptoKeyElement_KeyDerivation_Algorithm_PBKDF2_Value, HAEHSM_KEY_TYPE_NONE, 0};
static CryptoKeyElement CryptoKeyElement_KeyDerivation_HsmKeyIndex_PBKDF2 = {1001, 4, NULL, CRYPTO_RA_ALLOWED, TRUE, FALSE, CRYPTO_WA_ALLOWED, CRYPTO_KE_FORMAT_BIN_OCTET, FALSE, 0, CryptoKeyElement_KeyDerivation_HsmKeyIndex_PBKDF2_Value, HAEHSM_KEY_TYPE_NONE, 0};
static CryptoKeyElement CryptoKeyElement_KeyDerivation_Iterations_PBKDF2 = {14, 4, NULL, CRYPTO_RA_ALLOWED, FALSE, FALSE, CRYPTO_WA_ALLOWED, CRYPTO_KE_FORMAT_BIN_OCTET, FALSE, 0, CryptoKeyElement_KeyDerivation_Iterations_PBKDF2_Value, HAEHSM_KEY_TYPE_NONE, 0};
static CryptoKeyElement CryptoKeyElement_KeyDerivation_Password_PBKDF2 = {1, 504, CryptoKeyElement_KeyDerivation_Password_PBKDF2_InitValue, CRYPTO_RA_ALLOWED, TRUE, FALSE, CRYPTO_WA_ALLOWED, CRYPTO_KE_FORMAT_BIN_OCTET, FALSE, 0, CryptoKeyElement_KeyDerivation_Password_PBKDF2_Value, HAEHSM_KEY_TYPE_NONE, 0};
static CryptoKeyElement CryptoKeyElement_KeyDerivation_Salt_PBKDF2 = {13, 504, NULL, CRYPTO_RA_ALLOWED, TRUE, FALSE, CRYPTO_WA_ALLOWED, CRYPTO_KE_FORMAT_BIN_OCTET, FALSE, 0, CryptoKeyElement_KeyDerivation_Salt_PBKDF2_Value, HAEHSM_KEY_TYPE_NONE, 0};
static CryptoKeyElement CryptoKeyElement_KeyDerivation_TargetKey_PBKDF2 = {1, 32, NULL, CRYPTO_RA_ALLOWED, TRUE, FALSE, CRYPTO_WA_ALLOWED, CRYPTO_KE_FORMAT_BIN_OCTET, FALSE, 0, CryptoKeyElement_KeyDerivation_TargetKey_PBKDF2_Value, HAEHSM_KEY_TYPE_NONE, 0};
static CryptoKeyElement CryptoKeyElement_Fota_Decrypt0Cipher = {1, 16, NULL, CRYPTO_RA_ALLOWED, FALSE, FALSE, CRYPTO_WA_ALLOWED, CRYPTO_KE_FORMAT_BIN_OCTET, FALSE, 0, CryptoKeyElement_Fota_Decrypt0Cipher_Value, HAEHSM_KEY_TYPE_NONE, 0};
static CryptoKeyElement CryptoKeyElement_Fota_Decrypt0IV = {5, 16, NULL, CRYPTO_RA_ALLOWED, FALSE, FALSE, CRYPTO_WA_ALLOWED, CRYPTO_KE_FORMAT_BIN_OCTET, FALSE, 0, CryptoKeyElement_Fota_Decrypt0IV_Value, HAEHSM_KEY_TYPE_NONE, 0};
static CryptoKeyElement CryptoKeyElement_Fota_Mac0Key = {1, 16, NULL, CRYPTO_RA_ALLOWED, FALSE, FALSE, CRYPTO_WA_ALLOWED, CRYPTO_KE_FORMAT_BIN_OCTET, FALSE, 0, CryptoKeyElement_Fota_Mac0Key_Value, HAEHSM_KEY_TYPE_NONE, 0};
static CryptoKeyElement CryptoKeyElement_Dummy = {1, 32, CryptoKeyElement_Dummy_InitValue, CRYPTO_RA_ALLOWED, FALSE, FALSE, CRYPTO_WA_ALLOWED, CRYPTO_KE_FORMAT_BIN_OCTET, FALSE, 0, CryptoKeyElement_Dummy_Value, HAEHSM_KEY_TYPE_NONE, 0};
/* polyspace-end MISRA-C-2023:5.2 [Not a defect:Unset] "Tooling error;distinguished by a clear identifier" */
#define CRYPTO_76_HAEMODULE_STOP_RAM_VAR_INIT
#include "Crypto_76_HaeModule_MemMap.h"		/* polyspace MISRA-C-2023:20.1 [Justified:Low] "Indicate target memorymap of file" */

#define CRYPTO_76_HAEMODULE_START_RAM_VAR_INIT
#include "Crypto_76_HaeModule_MemMap.h"		/* polyspace MISRA-C-2023:20.1 [Justified:Low] "Indicate target memorymap of file" */
static CryptoKeyElement* CryptoKeyType_RandomSeed_L1_Elements[] = {&CryptoKeyElement_RandomSeed_L1};
static CryptoKeyElement* CryptoKeyType_Hash_Dummy_Fota_Elements[] = {&CryptoKeyElement_Hash_Dummy_Fota};
static CryptoKeyElement* CryptoKeyType_RSASSA_PKCS1_v1_5_Asims_Public_Key_Elements[] = {&CryptoKeyElement_RSASSA_PKCS1_v1_5_Asims_Public_Key};
static CryptoKeyElement* CryptoKeyType_PBKDF2_KeyDerivation_Key_Fota_Elements[] = {&CryptoKeyElement_KeyDerivation_Algorithm_PBKDF2, &CryptoKeyElement_KeyDerivation_HsmKeyIndex_PBKDF2, &CryptoKeyElement_KeyDerivation_Iterations_PBKDF2, &CryptoKeyElement_KeyDerivation_Password_PBKDF2, &CryptoKeyElement_KeyDerivation_Salt_PBKDF2};
static CryptoKeyElement* CryptoKeyType_KeyDerivation_TargetKey_PBKDF2_Elements[] = {&CryptoKeyElement_KeyDerivation_TargetKey_PBKDF2};
static CryptoKeyElement* CryptoKeyType_Fota_Decrypt0Key_Type_Elements[] = {&CryptoKeyElement_Fota_Decrypt0Cipher, &CryptoKeyElement_Fota_Decrypt0IV};
static CryptoKeyElement* CryptoKeyType_Fota_MacVerify0Key_Type_Elements[] = {&CryptoKeyElement_Fota_Mac0Key};
static CryptoKeyElement* CryptoKeyType_Dummy_Elements[] = {&CryptoKeyElement_Dummy};
#define CRYPTO_76_HAEMODULE_STOP_RAM_VAR_INIT
#include "Crypto_76_HaeModule_MemMap.h"		/* polyspace MISRA-C-2023:20.1 [Justified:Low] "Indicate target memorymap of file" */

#define CRYPTO_76_HAEMODULE_START_RAM_VAR_INIT
#include "Crypto_76_HaeModule_MemMap.h"		/* polyspace MISRA-C-2023:20.1 [Justified:Low] "Indicate target memorymap of file" */
static CryptoKeyType CryptoKeyType_RandomSeed_L1 = {CryptoKeyType_RandomSeed_L1_Elements, 1};
static CryptoKeyType CryptoKeyType_Hash_Dummy_Fota = {CryptoKeyType_Hash_Dummy_Fota_Elements, 1};
static CryptoKeyType CryptoKeyType_RSASSA_PKCS1_v1_5_Asims_Public_Key = {CryptoKeyType_RSASSA_PKCS1_v1_5_Asims_Public_Key_Elements, 1};
static CryptoKeyType CryptoKeyType_PBKDF2_KeyDerivation_Key_Fota = {CryptoKeyType_PBKDF2_KeyDerivation_Key_Fota_Elements, 5};
static CryptoKeyType CryptoKeyType_KeyDerivation_TargetKey_PBKDF2 = {CryptoKeyType_KeyDerivation_TargetKey_PBKDF2_Elements, 1};
static CryptoKeyType CryptoKeyType_Fota_Decrypt0Key_Type = {CryptoKeyType_Fota_Decrypt0Key_Type_Elements, 2};
static CryptoKeyType CryptoKeyType_Fota_MacVerify0Key_Type = {CryptoKeyType_Fota_MacVerify0Key_Type_Elements, 1};
static CryptoKeyType CryptoKeyType_Dummy = {CryptoKeyType_Dummy_Elements, 1};
#define CRYPTO_76_HAEMODULE_STOP_RAM_VAR_INIT
#include "Crypto_76_HaeModule_MemMap.h"		/* polyspace MISRA-C-2023:20.1 [Justified:Low] "Indicate target memorymap of file" */

#define CRYPTO_76_HAEMODULE_START_RAM_VAR_INIT
#include "Crypto_76_HaeModule_MemMap.h"		/* polyspace MISRA-C-2023:20.1 [Justified:Low] "Indicate target memorymap of file" */
CryptoKey gHaeModule_CryptoKeys[HAEMODULE_CRYPTOKEYS_NUM] = {
	{CRYPTOKEY_RANDOMSEED_L1, &CryptoKeyType_RandomSeed_L1, FALSE},
	{CRYPTOKEY_HASH_DUMMY_FOTA, &CryptoKeyType_Hash_Dummy_Fota, FALSE},
	{CRYPTOKEY_RSASSA_PKCS1_V1_5_ASIMS_PUBLIC_KEY, &CryptoKeyType_RSASSA_PKCS1_v1_5_Asims_Public_Key, FALSE},
	{CRYPTOKEY_PBKDF2_KEYDERIVATION_KEY_FOTA, &CryptoKeyType_PBKDF2_KeyDerivation_Key_Fota, FALSE},
	{CRYPTOKEY_PBKDF2_KEYDERIVATION_TARGETKEY_FOTA, &CryptoKeyType_KeyDerivation_TargetKey_PBKDF2, FALSE},
	{CRYPTOKEY_FOTA_DECRYPT0KEY, &CryptoKeyType_Fota_Decrypt0Key_Type, FALSE},
	{CRYPTOKEY_FOTA_MACVERIFY0KEY, &CryptoKeyType_Fota_MacVerify0Key_Type, FALSE},
	{CRYPTOKEY_DUMMY, &CryptoKeyType_Dummy, FALSE},
};
#define CRYPTO_76_HAEMODULE_STOP_RAM_VAR_INIT
#include "Crypto_76_HaeModule_MemMap.h"		/* polyspace MISRA-C-2023:20.1 [Justified:Low] "Indicate target memorymap of file" */

#define CRYPTO_76_HAEMODULE_START_ROM_CONST
#include "Crypto_76_HaeModule_MemMap.h"		/* polyspace MISRA-C-2023:20.1 [Justified:Low] "Indicate target memorymap of file" */
/* polyspace-begin MISRA-C-2023:17.12 [Not a defect:Unset] "The input format of these function identifiers depends on the mobilgene settings" */
static const CryptoPrimitive HaeCryptoLib_CryptoPrimtives[] = {
	{CRYPTO_MACVERIFY, CRYPTO_ALGOFAM_AES, CRYPTO_ALGOFAM_NOT_SET, CRYPTO_ALGOMODE_CMAC, (Crypto_PrimitiveProcess)HaeCryptoLib_Primitive_AesCmac_Verify},
	{CRYPTO_DECRYPT, CRYPTO_ALGOFAM_AES, CRYPTO_ALGOFAM_NOT_SET, CRYPTO_ALGOMODE_CTR, (Crypto_PrimitiveProcess)HaeCryptoLib_Primitive_AesCtr_Decrypt},
	{CRYPTO_RANDOMGENERATE, CRYPTO_ALGOFAM_RNG, CRYPTO_ALGOFAM_NOT_SET, CRYPTO_ALGOMODE_NOT_SET, (Crypto_PrimitiveProcess)HaeCryptoLib_Primitive_HashDrbgSha256_Generate},
	{CRYPTO_RANDOMSEED, CRYPTO_ALGOFAM_DRBG, CRYPTO_ALGOFAM_SHA2_256, CRYPTO_ALGOMODE_NOT_SET, (Crypto_PrimitiveProcess)HaeCryptoLib_Primitive_HashDrbgSha256_Seed},
	{CRYPTO_SIGNATUREVERIFY, CRYPTO_ALGOFAM_RSA, CRYPTO_ALGOFAM_SHA2_256, CRYPTO_ALGOMODE_RSASSA_PKCS1_v1_5, (Crypto_PrimitiveProcess)HaeCryptoLib_Primitive_RsassaPkcs15Sha256_Verify},
	{CRYPTO_HASH, CRYPTO_ALGOFAM_SHA2_256, CRYPTO_ALGOFAM_NOT_SET, CRYPTO_ALGOMODE_NOT_SET, (Crypto_PrimitiveProcess)HaeCryptoLib_Primitive_Sha256},
};
/* polyspace-end MISRA-C-2023:17.12 [Not a defect:Unset] "The input format of these function identifiers depends on the mobilgene settings" */
/* polyspace-begin MISRA-C-2023:17.12 [Not a defect:Unset] "The input format of these function identifiers depends on the mobilgene settings" */
static const CryptoPrimitive HaeHsm_CryptoPrimtives[] = {
	{CRYPTO_KEYDERIVE, CRYPTO_ALGOFAM_PBKDF2, CRYPTO_ALGOFAM_SHA2_256, CRYPTO_ALGOMODE_HMAC, (Crypto_PrimitiveProcess)HaeHsm_Primitive_KeyDerive},
	{CRYPTO_RANDOMGENERATE, CRYPTO_ALGOFAM_RNG, CRYPTO_ALGOFAM_NOT_SET, CRYPTO_ALGOMODE_NOT_SET, (Crypto_PrimitiveProcess)HaeHsm_Primitive_PseudoRandomGenerate},
	{CRYPTO_RANDOMGENERATE, CRYPTO_ALGOFAM_RNG, CRYPTO_ALGOFAM_NOT_SET, CRYPTO_ALGOMODE_CUSTOM, (Crypto_PrimitiveProcess)HaeHsm_Primitive_TrueRandomGenerate},
};
/* polyspace-end MISRA-C-2023:17.12 [Not a defect:Unset] "The input format of these function identifiers depends on the mobilgene settings" */
#define CRYPTO_76_HAEMODULE_STOP_ROM_CONST
#include "Crypto_76_HaeModule_MemMap.h"		/* polyspace MISRA-C-2023:20.1 [Justified:Low] "Indicate target memorymap of file" */

#define CRYPTO_76_HAEMODULE_START_RAM_VAR_CLEARED
#include "Crypto_76_HaeModule_MemMap.h"		/* polyspace MISRA-C-2023:20.1 [Justified:Low] "Indicate target memorymap of file" */
static CryptoObjectQueue HaeCryptoLib_Queue[10];
static CryptoObjectQueue HaeHsm_Queue[10];
#define CRYPTO_76_HAEMODULE_STOP_RAM_VAR_CLEARED
#include "Crypto_76_HaeModule_MemMap.h"		/* polyspace MISRA-C-2023:20.1 [Justified:Low] "Indicate target memorymap of file" */

#define CRYPTO_76_HAEMODULE_START_RAM_VAR_INIT
#include "Crypto_76_HaeModule_MemMap.h"		/* polyspace MISRA-C-2023:20.1 [Justified:Low] "Indicate target memorymap of file" */
CryptoDriverObject gHaeModule_CryptoDriverObjects[HAEMODULE_CRYPTOOBJECTS_NUM] = {
	{1, 10, HaeCryptoLib_CryptoPrimtives, 6, NULL, HaeCryptoLib_Queue, NULL, {(uint32)HAEMODULE_JOBSTATE_IDLE,0,NULL,0,NULL,0,0,0}, NULL, 0, 0},
	{0, 10, HaeHsm_CryptoPrimtives, 3, NULL, HaeHsm_Queue, NULL, {(uint32)HAEMODULE_JOBSTATE_IDLE,0,NULL,0,NULL,0,0,0}, NULL, 0, 0},
};
#define CRYPTO_76_HAEMODULE_STOP_RAM_VAR_INIT
#include "Crypto_76_HaeModule_MemMap.h"		/* polyspace MISRA-C-2023:20.1 [Justified:Low] "Indicate target memorymap of file" */

#define CRYPTO_76_HAEMODULE_START_SEC_CODE
#include "Crypto_76_HaeModule_MemMap.h"		/* polyspace MISRA-C-2023:20.1 [Justified:Low] "Indicate target memorymap of file" */
/*!
  @brief If asynchronous job processing is configured and there are job queues, the function is called cyclically to process queued jobs.
  @details Service ID[hex]: 0x0C \n
        It is necessary for asynchronous job processing. For synchronous job processing providing the main function is optional.
  @param[in] None
  @return None
*/
/* polyspace-begin MISRA-C-2023:5.1 [Not a defect:Unset] "These function Names depend on mobilgene settings" */
void Crypto_76_HaeModule_HaeCryptoLib_MainFunction( void )
{
    HaeModule_Crypto_MainFunction(1);
}
void Crypto_76_HaeModule_HaeHsm_MainFunction( void )
{
    HaeModule_Crypto_MainFunction(0);
}
/* polyspace-end MISRA-C-2023:5.1 [Not a defect:Unset] "These function Names depend on mobilgene settings" */
#define CRYPTO_76_HAEMODULE_STOP_SEC_CODE
#include "Crypto_76_HaeModule_MemMap.h"		/* polyspace MISRA-C-2023:20.1 [Justified:Low] "Indicate target memorymap of file" */

