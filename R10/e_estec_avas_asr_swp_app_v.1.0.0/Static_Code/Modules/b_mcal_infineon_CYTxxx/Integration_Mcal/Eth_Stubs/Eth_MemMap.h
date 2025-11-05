/**
 * \file
 *
 * \brief AUTOSAR MemMap
 *
 * This file contains the implementation of the AUTOSAR
 * module MemMap.
 *
 * \version 1.3.13
 *
 * \author Elektrobit Automotive GmbH, 91058 Erlangen, Germany
 *
 * Copyright 2005 - 2022 Elektrobit Automotive GmbH
 * All rights exclusively reserved for Elektrobit Automotive GmbH,
 * unless expressly agreed to otherwise.
 */

/*==================[inclusions]=============================================*/

#define MEMMAP_ERROR_ETH

/*------------------[Start of a module]--------------------------------------*/

/* Memory section macros for Eth */

#if (defined ETH_START_SEC_CODE)
  #ifdef MEMMAP_SECTION_OPENED
    #undef MEMMAP_ERROR_ETH
    #error Tried to open section ETH_START_SEC_CODE within an already open section.
  #else
    #define MEMMAP_SECTION_OPENED
    #define MEMMAP_SECTION_OPENED_STARTSEC_CODE
    #undef ETH_START_SEC_CODE
    #undef MEMMAP_ERROR_ETH
  #endif
#elif (defined ETH_STOP_SEC_CODE)
  #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_STARTSEC_CODE)
    #undef MEMMAP_SECTION_OPENED
    #undef MEMMAP_SECTION_OPENED_STARTSEC_CODE
    #undef ETH_STOP_SEC_CODE
    #undef MEMMAP_ERROR_ETH
  #else
    #undef MEMMAP_ERROR_ETH
    #error Tried to close section ETH_STOP_SEC_CODE without prior opening ETH_START_SEC_CODE.
  #endif

#elif (defined ETH_START_SEC_CONFIG_DATA_UNSPECIFIED)
  #ifdef MEMMAP_SECTION_OPENED
    #undef MEMMAP_ERROR_ETH
    #error Tried to open section ETH_START_SEC_CONFIG_DATA_UNSPECIFIED within an already open section.
  #else
    #define MEMMAP_SECTION_OPENED
    #define MEMMAP_SECTION_OPENED_STARTSEC_CONFIG_DATA_UNSPECIFIED
    #undef ETH_START_SEC_CONFIG_DATA_UNSPECIFIED
    #undef MEMMAP_ERROR_ETH
  #endif
#elif (defined ETH_STOP_SEC_CONFIG_DATA_UNSPECIFIED)
  #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_STARTSEC_CONFIG_DATA_UNSPECIFIED)
    #undef MEMMAP_SECTION_OPENED
    #undef MEMMAP_SECTION_OPENED_STARTSEC_CONFIG_DATA_UNSPECIFIED
    #undef ETH_STOP_SEC_CONFIG_DATA_UNSPECIFIED
    #undef MEMMAP_ERROR_ETH
  #else
    #undef MEMMAP_ERROR_ETH
    #error Tried to close section ETH_STOP_SEC_CONFIG_DATA_UNSPECIFIED without prior opening ETH_START_SEC_CONFIG_DATA_UNSPECIFIED.
  #endif

#elif (defined ETH_START_CONFIG_DATA_UNSPECIFIED)
  #ifdef MEMMAP_SECTION_OPENED
    #undef MEMMAP_ERROR_ETH
    #error Tried to open section ETH_START_CONFIG_DATA_UNSPECIFIED within an already open section.
  #else
    #define MEMMAP_SECTION_OPENED
    #define MEMMAP_SECTION_OPENED_STARTCONFIG_DATA_UNSPECIFIED
    #undef ETH_START_CONFIG_DATA_UNSPECIFIED
    #undef MEMMAP_ERROR_ETH
  #endif
#elif (defined ETH_STOP_CONFIG_DATA_UNSPECIFIED)
  #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_STARTCONFIG_DATA_UNSPECIFIED)
    #undef MEMMAP_SECTION_OPENED
    #undef MEMMAP_SECTION_OPENED_STARTCONFIG_DATA_UNSPECIFIED
    #undef ETH_STOP_CONFIG_DATA_UNSPECIFIED
    #undef MEMMAP_ERROR_ETH
  #else
    #undef MEMMAP_ERROR_ETH
    #error Tried to close section ETH_STOP_CONFIG_DATA_UNSPECIFIED without prior opening ETH_START_CONFIG_DATA_UNSPECIFIED.
  #endif

#elif (defined ETH_START_SEC_CONST_16)
  #ifdef MEMMAP_SECTION_OPENED
    #undef MEMMAP_ERROR_ETH
    #error Tried to open section ETH_START_SEC_CONST_16 within an already open section.
  #else
    #define MEMMAP_SECTION_OPENED
    #define MEMMAP_SECTION_OPENED_STARTSEC_CONST_16
    #undef ETH_START_SEC_CONST_16
    #undef MEMMAP_ERROR_ETH
  #endif
#elif (defined ETH_STOP_SEC_CONST_16)
  #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_STARTSEC_CONST_16)
    #undef MEMMAP_SECTION_OPENED
    #undef MEMMAP_SECTION_OPENED_STARTSEC_CONST_16
    #undef ETH_STOP_SEC_CONST_16
    #undef MEMMAP_ERROR_ETH
  #else
    #undef MEMMAP_ERROR_ETH
    #error Tried to close section ETH_STOP_SEC_CONST_16 without prior opening ETH_START_SEC_CONST_16.
  #endif

#elif (defined ETH_START_SEC_CONST_32)
  #ifdef MEMMAP_SECTION_OPENED
    #undef MEMMAP_ERROR_ETH
    #error Tried to open section ETH_START_SEC_CONST_32 within an already open section.
  #else
    #define MEMMAP_SECTION_OPENED
    #define MEMMAP_SECTION_OPENED_STARTSEC_CONST_32
    #undef ETH_START_SEC_CONST_32
    #undef MEMMAP_ERROR_ETH
  #endif
#elif (defined ETH_STOP_SEC_CONST_32)
  #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_STARTSEC_CONST_32)
    #undef MEMMAP_SECTION_OPENED
    #undef MEMMAP_SECTION_OPENED_STARTSEC_CONST_32
    #undef ETH_STOP_SEC_CONST_32
    #undef MEMMAP_ERROR_ETH
  #else
    #undef MEMMAP_ERROR_ETH
    #error Tried to close section ETH_STOP_SEC_CONST_32 without prior opening ETH_START_SEC_CONST_32.
  #endif

#elif (defined ETH_START_SEC_CONST_8)
  #ifdef MEMMAP_SECTION_OPENED
    #undef MEMMAP_ERROR_ETH
    #error Tried to open section ETH_START_SEC_CONST_8 within an already open section.
  #else
    #define MEMMAP_SECTION_OPENED
    #define MEMMAP_SECTION_OPENED_STARTSEC_CONST_8
    #undef ETH_START_SEC_CONST_8
    #undef MEMMAP_ERROR_ETH
  #endif
#elif (defined ETH_STOP_SEC_CONST_8)
  #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_STARTSEC_CONST_8)
    #undef MEMMAP_SECTION_OPENED
    #undef MEMMAP_SECTION_OPENED_STARTSEC_CONST_8
    #undef ETH_STOP_SEC_CONST_8
    #undef MEMMAP_ERROR_ETH
  #else
    #undef MEMMAP_ERROR_ETH
    #error Tried to close section ETH_STOP_SEC_CONST_8 without prior opening ETH_START_SEC_CONST_8.
  #endif

#elif (defined ETH_START_SEC_CONST_UNSPECIFIED)
  #ifdef MEMMAP_SECTION_OPENED
    #undef MEMMAP_ERROR_ETH
    #error Tried to open section ETH_START_SEC_CONST_UNSPECIFIED within an already open section.
  #else
    #define MEMMAP_SECTION_OPENED
    #define MEMMAP_SECTION_OPENED_STARTSEC_CONST_UNSPECIFIED
    #undef ETH_START_SEC_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR_ETH
  #endif
#elif (defined ETH_STOP_SEC_CONST_UNSPECIFIED)
  #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_STARTSEC_CONST_UNSPECIFIED)
    #undef MEMMAP_SECTION_OPENED
    #undef MEMMAP_SECTION_OPENED_STARTSEC_CONST_UNSPECIFIED
    #undef ETH_STOP_SEC_CONST_UNSPECIFIED
    #undef MEMMAP_ERROR_ETH
  #else
    #undef MEMMAP_ERROR_ETH
    #error Tried to close section ETH_STOP_SEC_CONST_UNSPECIFIED without prior opening ETH_START_SEC_CONST_UNSPECIFIED.
  #endif

#elif (defined ETH_START_SEC_VAR_CLEARED_16)
  #ifdef MEMMAP_SECTION_OPENED
    #undef MEMMAP_ERROR_ETH
    #error Tried to open section ETH_START_SEC_VAR_CLEARED_16 within an already open section.
  #else
    #define MEMMAP_SECTION_OPENED
    #define MEMMAP_SECTION_OPENED_STARTSEC_VAR_CLEARED_16
    #undef ETH_START_SEC_VAR_CLEARED_16
    #undef MEMMAP_ERROR_ETH
  #endif
#elif (defined ETH_STOP_SEC_VAR_CLEARED_16)
  #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_STARTSEC_VAR_CLEARED_16)
    #undef MEMMAP_SECTION_OPENED
    #undef MEMMAP_SECTION_OPENED_STARTSEC_VAR_CLEARED_16
    #undef ETH_STOP_SEC_VAR_CLEARED_16
    #undef MEMMAP_ERROR_ETH
  #else
    #undef MEMMAP_ERROR_ETH
    #error Tried to close section ETH_STOP_SEC_VAR_CLEARED_16 without prior opening ETH_START_SEC_VAR_CLEARED_16.
  #endif

#elif (defined ETH_START_SEC_VAR_CLEARED_32)
  #ifdef MEMMAP_SECTION_OPENED
    #undef MEMMAP_ERROR_ETH
    #error Tried to open section ETH_START_SEC_VAR_CLEARED_32 within an already open section.
  #else
    #define MEMMAP_SECTION_OPENED
    #define MEMMAP_SECTION_OPENED_STARTSEC_VAR_CLEARED_32
    #undef ETH_START_SEC_VAR_CLEARED_32
    #undef MEMMAP_ERROR_ETH
  #endif
#elif (defined ETH_STOP_SEC_VAR_CLEARED_32)
  #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_STARTSEC_VAR_CLEARED_32)
    #undef MEMMAP_SECTION_OPENED
    #undef MEMMAP_SECTION_OPENED_STARTSEC_VAR_CLEARED_32
    #undef ETH_STOP_SEC_VAR_CLEARED_32
    #undef MEMMAP_ERROR_ETH
  #else
    #undef MEMMAP_ERROR_ETH
    #error Tried to close section ETH_STOP_SEC_VAR_CLEARED_32 without prior opening ETH_START_SEC_VAR_CLEARED_32.
  #endif

#elif (defined ETH_START_SEC_VAR_CLEARED_8)
  #ifdef MEMMAP_SECTION_OPENED
    #undef MEMMAP_ERROR_ETH
    #error Tried to open section ETH_START_SEC_VAR_CLEARED_8 within an already open section.
  #else
    #define MEMMAP_SECTION_OPENED
    #define MEMMAP_SECTION_OPENED_STARTSEC_VAR_CLEARED_8
    #undef ETH_START_SEC_VAR_CLEARED_8
    #undef MEMMAP_ERROR_ETH
  #endif
#elif (defined ETH_STOP_SEC_VAR_CLEARED_8)
  #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_STARTSEC_VAR_CLEARED_8)
    #undef MEMMAP_SECTION_OPENED
    #undef MEMMAP_SECTION_OPENED_STARTSEC_VAR_CLEARED_8
    #undef ETH_STOP_SEC_VAR_CLEARED_8
    #undef MEMMAP_ERROR_ETH
  #else
    #undef MEMMAP_ERROR_ETH
    #error Tried to close section ETH_STOP_SEC_VAR_CLEARED_8 without prior opening ETH_START_SEC_VAR_CLEARED_8.
  #endif

#elif (defined ETH_START_SEC_VAR_CLEARED_ETHMEMSECTIONDEFAULT_UNSPECIFIED)
  #ifdef MEMMAP_SECTION_OPENED
    #undef MEMMAP_ERROR_ETH
    #error Tried to open section ETH_START_SEC_VAR_CLEARED_ETHMEMSECTIONDEFAULT_UNSPECIFIED within an already open section.
  #else
    #if defined EB_STATIC_CHECK
    /* do nothing for (Eth_BufferEthMemSectionDefault) */
   #elif defined __ghs__
   #pragma alignvar (8)
   #pragma ghs section bss=".EthBuffer1.bss"
   #else
   #error unsupported/wrong compiler. Please update ETH_BUFFER_ETHMEMSECTION_DEFAULT_START in m4_Eth_macros.m4inc file.
    #endif
    #define MEMMAP_SECTION_OPENED
    #define MEMMAP_SECTION_OPENED_STARTSEC_VAR_CLEARED_ETHMEMSECTIONDEFAULT_UNSPECIFIED
    #undef ETH_START_SEC_VAR_CLEARED_ETHMEMSECTIONDEFAULT_UNSPECIFIED
    #undef MEMMAP_ERROR_ETH
  #endif
#elif (defined ETH_STOP_SEC_VAR_CLEARED_ETHMEMSECTIONDEFAULT_UNSPECIFIED)
  #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_STARTSEC_VAR_CLEARED_ETHMEMSECTIONDEFAULT_UNSPECIFIED)
    #if defined EB_STATIC_CHECK
    /* do nothing */
   #elif defined __ghs__
   #pragma alignvar (1)
   #pragma ghs section bss=default
   #else
   #error unsupported/wrong compiler. Please update ETH_BUFFER_ETHMEMSECTION_DEFAULT_STOP in m4_Eth_macros.m4inc file.
    #endif
    #undef MEMMAP_SECTION_OPENED
    #undef MEMMAP_SECTION_OPENED_STARTSEC_VAR_CLEARED_ETHMEMSECTIONDEFAULT_UNSPECIFIED
    #undef ETH_STOP_SEC_VAR_CLEARED_ETHMEMSECTIONDEFAULT_UNSPECIFIED
    #undef MEMMAP_ERROR_ETH
  #else
    #undef MEMMAP_ERROR_ETH
    #error Tried to close section ETH_STOP_SEC_VAR_CLEARED_ETHMEMSECTIONDEFAULT_UNSPECIFIED without prior opening ETH_START_SEC_VAR_CLEARED_ETHMEMSECTIONDEFAULT_UNSPECIFIED.
  #endif

#elif (defined ETH_START_SEC_VAR_CLEARED_UNSPECIFIED)
  #ifdef MEMMAP_SECTION_OPENED
    #undef MEMMAP_ERROR_ETH
    #error Tried to open section ETH_START_SEC_VAR_CLEARED_UNSPECIFIED within an already open section.
  #else
    #define MEMMAP_SECTION_OPENED
    #define MEMMAP_SECTION_OPENED_STARTSEC_VAR_CLEARED_UNSPECIFIED
    #undef ETH_START_SEC_VAR_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR_ETH
  #endif
#elif (defined ETH_STOP_SEC_VAR_CLEARED_UNSPECIFIED)
  #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_STARTSEC_VAR_CLEARED_UNSPECIFIED)
    #undef MEMMAP_SECTION_OPENED
    #undef MEMMAP_SECTION_OPENED_STARTSEC_VAR_CLEARED_UNSPECIFIED
    #undef ETH_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #undef MEMMAP_ERROR_ETH
  #else
    #undef MEMMAP_ERROR_ETH
    #error Tried to close section ETH_STOP_SEC_VAR_CLEARED_UNSPECIFIED without prior opening ETH_START_SEC_VAR_CLEARED_UNSPECIFIED.
  #endif

#elif (defined ETH_START_SEC_VAR_INIT_8)
  #ifdef MEMMAP_SECTION_OPENED
    #undef MEMMAP_ERROR_ETH
    #error Tried to open section ETH_START_SEC_VAR_INIT_8 within an already open section.
  #else
    #define MEMMAP_SECTION_OPENED
    #define MEMMAP_SECTION_OPENED_STARTSEC_VAR_INIT_8
    #undef ETH_START_SEC_VAR_INIT_8
    #undef MEMMAP_ERROR_ETH
  #endif
#elif (defined ETH_STOP_SEC_VAR_INIT_8)
  #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_STARTSEC_VAR_INIT_8)
    #undef MEMMAP_SECTION_OPENED
    #undef MEMMAP_SECTION_OPENED_STARTSEC_VAR_INIT_8
    #undef ETH_STOP_SEC_VAR_INIT_8
    #undef MEMMAP_ERROR_ETH
  #else
    #undef MEMMAP_ERROR_ETH
    #error Tried to close section ETH_STOP_SEC_VAR_INIT_8 without prior opening ETH_START_SEC_VAR_INIT_8.
  #endif

#elif (defined ETH_START_SEC_VAR_INIT_UNSPECIFIED)
  #ifdef MEMMAP_SECTION_OPENED
    #undef MEMMAP_ERROR_ETH
    #error Tried to open section ETH_START_SEC_VAR_INIT_UNSPECIFIED within an already open section.
  #else
    #define MEMMAP_SECTION_OPENED
    #define MEMMAP_SECTION_OPENED_STARTSEC_VAR_INIT_UNSPECIFIED
    #undef ETH_START_SEC_VAR_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR_ETH
  #endif
#elif (defined ETH_STOP_SEC_VAR_INIT_UNSPECIFIED)
  #if (defined MEMMAP_SECTION_OPENED) && (defined MEMMAP_SECTION_OPENED_STARTSEC_VAR_INIT_UNSPECIFIED)
    #undef MEMMAP_SECTION_OPENED
    #undef MEMMAP_SECTION_OPENED_STARTSEC_VAR_INIT_UNSPECIFIED
    #undef ETH_STOP_SEC_VAR_INIT_UNSPECIFIED
    #undef MEMMAP_ERROR_ETH
  #else
    #undef MEMMAP_ERROR_ETH
    #error Tried to close section ETH_STOP_SEC_VAR_INIT_UNSPECIFIED without prior opening ETH_START_SEC_VAR_INIT_UNSPECIFIED.
  #endif

#endif

#if ((!defined MEMMAP_ERROR_ETH) && (defined MEMMAP_ERROR))
  #undef MEMMAP_ERROR
#elif ((defined MEMMAP_ERROR_ETH) && (!defined MEMMAP_ERROR))
  #undef MEMMAP_ERROR_ETH
  #error MEMMAP_ERROR_ETH the included memory section was not defined within the BSW-IMPLEMENTATION of Eth.
#endif
