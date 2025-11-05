#ifndef DUMMY_CONFIG_H_
#define DUMMY_CONFIG_H_

// Include
// Marco
#define DUMMY_WRAP_UNUSED(x)                            ((void)(x))

// Data types
#if !defined(uint8_defined)
    /** 8 bit unsigned integer. */
#ifndef DUMMY_WRAP_SUPPORT_NON8BIT
    typedef unsigned char       uint8;
#else
    typedef unsigned short       uint8;
#endif
    #define uint8_defined
#endif
#ifndef uint16_defined
    /** 16 bit unsigned integer. */
    typedef unsigned short      uint16;
    #define uint16_defined
#endif
#ifndef uint32_defined
    /** 32 bit unsigned integer. */
    typedef unsigned int        uint32;
    #define uint32_defined
#endif
#ifndef uint64_defined
    /** 64 bit unsigned integer. */
    typedef unsigned long long  uint64;
    #define uint64_defined
#endif
#ifndef sint8_defined
    /** 8 bit signed integer. */
#ifndef DUMMY_WRAP_SUPPORT_NON8BIT
    typedef signed char         sint8;
#else
    typedef signed short         sint8;
#endif
    #define sint8_defined
#endif
#ifndef sint16_defined
    /** 16 bit signed integer. */
    typedef signed short        sint16;
    #define sint16_defined
#endif
#ifndef sint32_defined
    /** 32 bit signed integer. */
    typedef signed int          sint32;
    #define sint32_defined
#endif
#ifndef sint64_defined
    /** 64 bit signed integer. */
    typedef signed long long    sint64;
    #define sint64_defined
#endif
#ifndef float32_defined
    /** 32 bit floating point number. */
    typedef float               float32;
    #define float32_defined
#endif
#ifndef float64_defined
    /** 64 bit floating point number. */
    typedef double              float64;
    #define float64_defined
#endif
#ifndef boolean_defined
    /** simple return data. */
#ifndef DUMMY_WRAP_SUPPORT_NON8BIT
    typedef unsigned char       boolean;
#else
    typedef unsigned short      boolean;
#endif
    #define boolean_defined
#endif

#ifdef Polyspace
#include <stddef.h>
#define DUMMY_WRAP_NULL    NULL
#else
#define DUMMY_WRAP_NULL    (void *)0
#endif

#define DUMMY_WRAP_ENABLE_ECC_ALL

// Crypto primitives information
#define DUMMY_WRAP_SHA160_DIGEST_SIZE               (20U)
#define DUMMY_WRAP_SHA224_DIGEST_SIZE               (28U)
#define DUMMY_WRAP_SHA256_DIGEST_SIZE               (32U)
#define DUMMY_WRAP_SHA384_DIGEST_SIZE               (48U)
#define DUMMY_WRAP_SHA512_DIGEST_SIZE               (64U)

// Returned values
#define DUMMY_WRAP_SUCCESS                          (0U)
#define DUMMY_WRAP_FAILURE                          (1U)
#define DUMMY_WRAP_UNSUPPORTED                      (9U)

//#define DUMMY_WRAP_RSA_USE_CRT // rsa algorithm using CRT mode
#define DUMMY_WRAP_RSA_BIT_SIZE 2048U // rsa algorithm bit length size
#define DUMMY_WRAP_SLICE_PUBLIC 4U // rsa the number of slice: 1, 2, 4 in RSA2048 public key
#define DUMMY_WRAP_SLICE_PRIVATE 256U // rsa the number of slice: 1, 2, 4, 8, 16, 32, 64, 128, 256 in RSA2048 private key

// Returned values
#define DUMMY_WRAP_ENCRYPTION                   (0U)
#define DUMMY_WRAP_DECRYPTION                   (1U)

#define DUMMY_WRAP_AES_N_BLOCK                 16U
#define DUMMY_WRAP_AES_N_ROUND                 14U
#define DUMMY_WRAP_AES_CMAC_TAG_LEN            16U

/** Type of the hash function: hashAlgorithm */
#define DUMMY_WRAP_SHA_160         (1U)
#define DUMMY_WRAP_SHA_224         (2U)
#define DUMMY_WRAP_SHA_256         (3U)
#define DUMMY_WRAP_SHA_384         (4U)
#define DUMMY_WRAP_SHA_512         (5U)
#define DUMMY_WRAP_SHA_512_224     (6U)
#define DUMMY_WRAP_SHA_512_256     (7U)


/** \brief rsa algorithm byte length size */
#define DUMMY_WRAP_RSA_BYTES_SIZE  (DUMMY_WRAP_RSA_BIT_SIZE / 8U)

// not implementation: 192U, 384U, 521U
#define SECP_CURVE_P160r1   160u
#define NIST_CURVE_P192r1   192u //x
#define NIST_CURVE_P224r1   224u
#define NIST_CURVE_P256r1   256u
#define NIST_CURVE_P384r1   384u //x
#define NIST_CURVE_P521r1   521u

#define ECC_CURVE_TYPE       NIST_CURVE_P256r1

    /** Size of WORD and BYTE of Eecc curve */
#if (ECC_CURVE_TYPE == NIST_CURVE_P521r1)
#   define DUMMY_WRAP_ECC_BYTES_SIZE        68U
#   define DUMMY_WRAP_ECC_WORDS_SIZE        17U
#elif (ECC_CURVE_TYPE == NIST_CURVE_P384r1)
#   define DUMMY_WRAP_ECC_BYTES_SIZE        48U
#   define DUMMY_WRAP_ECC_WORDS_SIZE        12U
#elif (ECC_CURVE_TYPE == NIST_CURVE_P256r1)
#   define DUMMY_WRAP_ECC_BYTES_SIZE        32U
#   define DUMMY_WRAP_ECC_WORDS_SIZE         8U
#elif (ECC_CURVE_TYPE == NIST_CURVE_P224r1)
#   define DUMMY_WRAP_ECC_BYTES_SIZE        28U
#   define DUMMY_WRAP_ECC_WORDS_SIZE         7U
#elif (ECC_CURVE_TYPE == NIST_CURVE_P192r1)
#   define DUMMY_WRAP_ECC_BYTES_SIZE        24U
#   define DUMMY_WRAP_ECC_WORDS_SIZE         6U
#elif (ECC_CURVE_TYPE == SECP_CURVE_P160r1)
#   define DUMMY_WRAP_ECC_BYTES_SIZE        20U
#   define DUMMY_WRAP_ECC_WORDS_SIZE         5U
#endif
#   define DUMMY_WRAP_ECC_MAX_BYTES_SIZE        68U
#   define DUMMY_WRAP_ECC_MAX_WORDS_SIZE        17U


#define DUMMY_WRAP_X448_BYTES 56

#define DUMMY_WRAP_ED448_KEY_BYTES 57
#define DUMMY_WRAP_ED448_SIGN_BYTES 114

#define DUMMY_WRAP_ENTROPY_LEN     16u




/** \brief Byte size for DES one-block */
#define DUMMY_WRAP_DES_BLOCK_BYTE_SIZE		8U

/** \brief Number of TDES keys */
#define	DUMMY_WRAP_TDES_THREE_KEY		3U


#define DUMMY_WRAP_GCM_TAG_SIZE    16U

/** \brief DES key size */
#define	DUMMY_WRAP_DES_KEY_BYTE_SIZE		8U

#endif // DUMMY_CONFIG_H_
