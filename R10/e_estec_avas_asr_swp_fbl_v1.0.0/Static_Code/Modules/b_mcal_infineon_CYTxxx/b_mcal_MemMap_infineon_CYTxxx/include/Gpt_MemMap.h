/* polyspace +1 MISRA2012:D4.10 [Justified:Medium] "To realize memory mapping, dare to exclude the include guard." */
/******************************************************************************
** \brief AUTOSAR Memory Mapping Header
** 
** This file is the sample file for the Autosar memory mapping.
** This file contains the template implementation of the Autosar memory mapping.
** See document "Specification of Memory Mapping"
**
** \version 1.2.0
**
** Product: SW-MCAL42-DRV
******************************************************************************/
/*****************************************************************************/
/* __DISCLAIMER_START__                                                      */
/******************************************************************************
** (c) 2017-2025, Infineon Technologies AG,
** or an affiliate of Infineon Technologies AG. All rights reserved.
** This software, associated documentation and materials ("Software") is owned
** by Infineon Technologies AG or one of its affiliates ("Infineon") and is
** protected by and subject to worldwide patent protection, worldwide
** copyright laws, and international treaty provisions. Therefore, you may use
** this Software only as provided in the license agreement accompanying the
** software package from which you obtained this Software. If no license
** agreement applies, then any use, reproduction, modification, translation,
** or compilation of this Software is prohibited without the express written
** permission of Infineon.
** Disclaimer: UNLESS OTHERWISE EXPRESSLY AGREED WITH INFINEON, THIS SOFTWARE
** IS PROVIDED AS-IS, WITH NO WARRANTY OF ANY KIND, EXPRESS OR IMPLIED,
** INCLUDING, BUT NOT LIMITED TO, ALL WARRANTIES OF NON-INFRINGEMENT OF
** THIRD-PARTY RIGHTS AND IMPLIED WARRANTIES SUCH AS WARRANTIES OF FITNESS FOR
** A SPECIFIC USE/PURPOSE OR MERCHANTABILITY. Infineon reserves the right to
** make changes to the Software without notice. You are responsible for
** properly designing, programming, and testing the functionality and safety
** of your intended application of the Software, as well as complying with any
** legal requirements related to its use. Infineon does not guarantee that the
** Software will be free from intrusion, data theft or loss, or other breaches
** ("Security Breaches"), and Infineon shall have no liability arising out of
** any Security Breaches. Unless otherwise explicitly approved by Infineon,
** the Software may not be used in any application where a failure of the
** Product or any consequences of the use thereof can reasonably be expected
** to result in personal injury.
******************************************************************************/
/* __DISCLAIMER_END__                                                        */

/*==================[inclusions]=============================================*/

/*==================[macros]=================================================*/

/*------------------[MemMap error checking]----------------------------------*/

#if (defined MEMMAP_ERROR) /* to prevent double definition */
#error MEMMAP_ERROR defined, wrong MemMap.h usage
#endif /* if (defined MEMMAP_ERROR) */

/** \brief Checks if this file has been correctly used
 **
 ** This definition checks if this file has been correctly included
 ** the last time.
 ** We do it here, before the big if-elif. */
#define MEMMAP_ERROR


/*------------------[Start of module GPT ]--------------------------------------*/

/* polyspace-begin MISRA2012:20.5 [Justified:Medium] "To realize common memory mapping mechanism." */
/* Justify all lines between the begin and end of the line */
#ifdef GPT_START_SEC_CODE_ASIL_B
  #undef GPT_START_SEC_CODE_ASIL_B
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_CODE_ASIL_B_STARTED
#endif

#ifdef GPT_STOP_SEC_CODE_ASIL_B
  #undef GPT_STOP_SEC_CODE_ASIL_B
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_CODE_ASIL_B_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_CODE_ASIL_B_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_CALLOUT_CODE_ASIL_B
  #undef GPT_START_SEC_CALLOUT_CODE_ASIL_B
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_CALLOUT_CODE_ASIL_B_STARTED
#endif

#ifdef GPT_STOP_SEC_CALLOUT_CODE_ASIL_B
  #undef GPT_STOP_SEC_CALLOUT_CODE_ASIL_B
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_CALLOUT_CODE_ASIL_B_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_CALLOUT_CODE_ASIL_B_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_CODE_FAST_ASIL_B
  #undef GPT_START_SEC_CODE_FAST_ASIL_B
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_CODE_FAST_ASIL_B_STARTED
#endif

#ifdef GPT_STOP_SEC_CODE_FAST_ASIL_B
  #undef GPT_STOP_SEC_CODE_FAST_ASIL_B
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_CODE_FAST_ASIL_B_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_CODE_FAST_ASIL_B_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_CODE_SLOW_ASIL_B
  #undef GPT_START_SEC_CODE_SLOW_ASIL_B
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_CODE_SLOW_ASIL_B_STARTED
#endif

#ifdef GPT_STOP_SEC_CODE_SLOW_ASIL_B
  #undef GPT_STOP_SEC_CODE_SLOW_ASIL_B
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_CODE_SLOW_ASIL_B_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_CODE_SLOW_ASIL_B_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_CONST_ASIL_B_BOOLEAN
  #undef GPT_START_SEC_CONST_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_CONST_ASIL_B_BOOLEAN_STARTED
#endif

#ifdef GPT_STOP_SEC_CONST_ASIL_B_BOOLEAN
  #undef GPT_STOP_SEC_CONST_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_CONST_ASIL_B_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_CONST_ASIL_B_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_CONST_ASIL_B_8
  #undef GPT_START_SEC_CONST_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_CONST_ASIL_B_8_STARTED
#endif

#ifdef GPT_STOP_SEC_CONST_ASIL_B_8
  #undef GPT_STOP_SEC_CONST_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_CONST_ASIL_B_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_CONST_ASIL_B_8_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_CONST_ASIL_B_16
  #undef GPT_START_SEC_CONST_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_CONST_ASIL_B_16_STARTED
#endif

#ifdef GPT_STOP_SEC_CONST_ASIL_B_16
  #undef GPT_STOP_SEC_CONST_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_CONST_ASIL_B_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_CONST_ASIL_B_16_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_CONST_ASIL_B_32
  #undef GPT_START_SEC_CONST_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_CONST_ASIL_B_32_STARTED
#endif

#ifdef GPT_STOP_SEC_CONST_ASIL_B_32
  #undef GPT_STOP_SEC_CONST_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_CONST_ASIL_B_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_CONST_ASIL_B_32_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_CONST_ASIL_B_UNSPECIFIED
  #undef GPT_START_SEC_CONST_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_CONST_ASIL_B_UNSPECIFIED_STARTED
#endif

#ifdef GPT_STOP_SEC_CONST_ASIL_B_UNSPECIFIED
  #undef GPT_STOP_SEC_CONST_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_CONST_ASIL_B_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_CONST_ASIL_B_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_BOOLEAN
  #undef GPT_START_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_BOOLEAN_STARTED
#endif

#ifdef GPT_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_BOOLEAN
  #undef GPT_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_8
  #undef GPT_START_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_8_STARTED
#endif

#ifdef GPT_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_8
  #undef GPT_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_8_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_16
  #undef GPT_START_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_16_STARTED
#endif

#ifdef GPT_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_16
  #undef GPT_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_16_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_32
  #undef GPT_START_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_32_STARTED
#endif

#ifdef GPT_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_32
  #undef GPT_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_32_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_UNSPECIFIED
  #undef GPT_START_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_UNSPECIFIED_STARTED
#endif

#ifdef GPT_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_UNSPECIFIED
  #undef GPT_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_CONST_SAVED_RECOVERY_ZONE_ASIL_B_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_CALIB_ASIL_B_BOOLEAN
  #undef GPT_START_SEC_CALIB_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_CALIB_ASIL_B_BOOLEAN_STARTED
#endif

#ifdef GPT_STOP_SEC_CALIB_ASIL_B_BOOLEAN
  #undef GPT_STOP_SEC_CALIB_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_CALIB_ASIL_B_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_CALIB_ASIL_B_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_CALIB_ASIL_B_8
  #undef GPT_START_SEC_CALIB_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_CALIB_ASIL_B_8_STARTED
#endif

#ifdef GPT_STOP_SEC_CALIB_ASIL_B_8
  #undef GPT_STOP_SEC_CALIB_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_CALIB_ASIL_B_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_CALIB_ASIL_B_8_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_CALIB_ASIL_B_16
  #undef GPT_START_SEC_CALIB_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_CALIB_ASIL_B_16_STARTED
#endif

#ifdef GPT_STOP_SEC_CALIB_ASIL_B_16
  #undef GPT_STOP_SEC_CALIB_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_CALIB_ASIL_B_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_CALIB_ASIL_B_16_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_CALIB_ASIL_B_32
  #undef GPT_START_SEC_CALIB_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_CALIB_ASIL_B_32_STARTED
#endif

#ifdef GPT_STOP_SEC_CALIB_ASIL_B_32
  #undef GPT_STOP_SEC_CALIB_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_CALIB_ASIL_B_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_CALIB_ASIL_B_32_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_CALIB_ASIL_B_UNSPECIFIED
  #undef GPT_START_SEC_CALIB_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_CALIB_ASIL_B_UNSPECIFIED_STARTED
#endif

#ifdef GPT_STOP_SEC_CALIB_ASIL_B_UNSPECIFIED
  #undef GPT_STOP_SEC_CALIB_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_CALIB_ASIL_B_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_CALIB_ASIL_B_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_CONFIG_DATA_ASIL_B_BOOLEAN
  #undef GPT_START_SEC_CONFIG_DATA_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_CONFIG_DATA_ASIL_B_BOOLEAN_STARTED
#endif

#ifdef GPT_STOP_SEC_CONFIG_DATA_ASIL_B_BOOLEAN
  #undef GPT_STOP_SEC_CONFIG_DATA_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_CONFIG_DATA_ASIL_B_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_CONFIG_DATA_ASIL_B_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_CONFIG_DATA_ASIL_B_8
  #undef GPT_START_SEC_CONFIG_DATA_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_CONFIG_DATA_ASIL_B_8_STARTED
#endif

#ifdef GPT_STOP_SEC_CONFIG_DATA_ASIL_B_8
  #undef GPT_STOP_SEC_CONFIG_DATA_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_CONFIG_DATA_ASIL_B_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_CONFIG_DATA_ASIL_B_8_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_CONFIG_DATA_ASIL_B_16
  #undef GPT_START_SEC_CONFIG_DATA_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_CONFIG_DATA_ASIL_B_16_STARTED
#endif

#ifdef GPT_STOP_SEC_CONFIG_DATA_ASIL_B_16
  #undef GPT_STOP_SEC_CONFIG_DATA_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_CONFIG_DATA_ASIL_B_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_CONFIG_DATA_ASIL_B_16_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_CONFIG_DATA_ASIL_B_32
  #undef GPT_START_SEC_CONFIG_DATA_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_CONFIG_DATA_ASIL_B_32_STARTED
#endif

#ifdef GPT_STOP_SEC_CONFIG_DATA_ASIL_B_32
  #undef GPT_STOP_SEC_CONFIG_DATA_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_CONFIG_DATA_ASIL_B_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_CONFIG_DATA_ASIL_B_32_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_CONFIG_DATA_ASIL_B_UNSPECIFIED
  #undef GPT_START_SEC_CONFIG_DATA_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_CONFIG_DATA_ASIL_B_UNSPECIFIED_STARTED
#endif

#ifdef GPT_STOP_SEC_CONFIG_DATA_ASIL_B_UNSPECIFIED
  #undef GPT_STOP_SEC_CONFIG_DATA_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_CONFIG_DATA_ASIL_B_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_CONFIG_DATA_ASIL_B_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_NO_INIT_ASIL_B_BOOLEAN
  #undef GPT_START_SEC_VAR_NO_INIT_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_NO_INIT_ASIL_B_BOOLEAN_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_NO_INIT_ASIL_B_BOOLEAN
  #undef GPT_STOP_SEC_VAR_NO_INIT_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_NO_INIT_ASIL_B_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_NO_INIT_ASIL_B_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_NO_INIT_ASIL_B_8
  #undef GPT_START_SEC_VAR_NO_INIT_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_NO_INIT_ASIL_B_8_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_NO_INIT_ASIL_B_8
  #undef GPT_STOP_SEC_VAR_NO_INIT_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_NO_INIT_ASIL_B_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_NO_INIT_ASIL_B_8_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_NO_INIT_ASIL_B_16
  #undef GPT_START_SEC_VAR_NO_INIT_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_NO_INIT_ASIL_B_16_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_NO_INIT_ASIL_B_16
  #undef GPT_STOP_SEC_VAR_NO_INIT_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_NO_INIT_ASIL_B_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_NO_INIT_ASIL_B_16_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_NO_INIT_ASIL_B_32
  #undef GPT_START_SEC_VAR_NO_INIT_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_NO_INIT_ASIL_B_32_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_NO_INIT_ASIL_B_32
  #undef GPT_STOP_SEC_VAR_NO_INIT_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_NO_INIT_ASIL_B_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_NO_INIT_ASIL_B_32_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_NO_INIT_ASIL_B_UNSPECIFIED
  #undef GPT_START_SEC_VAR_NO_INIT_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_NO_INIT_ASIL_B_UNSPECIFIED_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_NO_INIT_ASIL_B_UNSPECIFIED
  #undef GPT_STOP_SEC_VAR_NO_INIT_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_NO_INIT_ASIL_B_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_NO_INIT_ASIL_B_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_CLEARED_ASIL_B_BOOLEAN
  #undef GPT_START_SEC_VAR_CLEARED_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_CLEARED_ASIL_B_BOOLEAN_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_CLEARED_ASIL_B_BOOLEAN
  #undef GPT_STOP_SEC_VAR_CLEARED_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_CLEARED_ASIL_B_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_CLEARED_ASIL_B_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_CLEARED_ASIL_B_8
  #undef GPT_START_SEC_VAR_CLEARED_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_CLEARED_ASIL_B_8_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_CLEARED_ASIL_B_8
  #undef GPT_STOP_SEC_VAR_CLEARED_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_CLEARED_ASIL_B_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_CLEARED_ASIL_B_8_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_CLEARED_ASIL_B_16
  #undef GPT_START_SEC_VAR_CLEARED_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_CLEARED_ASIL_B_16_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_CLEARED_ASIL_B_16
  #undef GPT_STOP_SEC_VAR_CLEARED_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_CLEARED_ASIL_B_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_CLEARED_ASIL_B_16_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_CLEARED_ASIL_B_32
  #undef GPT_START_SEC_VAR_CLEARED_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_CLEARED_ASIL_B_32_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_CLEARED_ASIL_B_32
  #undef GPT_STOP_SEC_VAR_CLEARED_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_CLEARED_ASIL_B_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_CLEARED_ASIL_B_32_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_CLEARED_ASIL_B_UNSPECIFIED
  #undef GPT_START_SEC_VAR_CLEARED_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_CLEARED_ASIL_B_UNSPECIFIED_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_CLEARED_ASIL_B_UNSPECIFIED
  #undef GPT_STOP_SEC_VAR_CLEARED_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_CLEARED_ASIL_B_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_CLEARED_ASIL_B_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_POWER_ON_CLEARED_ASIL_B_BOOLEAN
  #undef GPT_START_SEC_VAR_POWER_ON_CLEARED_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_POWER_ON_CLEARED_ASIL_B_BOOLEAN_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_POWER_ON_CLEARED_ASIL_B_BOOLEAN
  #undef GPT_STOP_SEC_VAR_POWER_ON_CLEARED_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_POWER_ON_CLEARED_ASIL_B_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_POWER_ON_CLEARED_ASIL_B_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_POWER_ON_CLEARED_ASIL_B_8
  #undef GPT_START_SEC_VAR_POWER_ON_CLEARED_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_POWER_ON_CLEARED_ASIL_B_8_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_POWER_ON_CLEARED_ASIL_B_8
  #undef GPT_STOP_SEC_VAR_POWER_ON_CLEARED_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_POWER_ON_CLEARED_ASIL_B_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_POWER_ON_CLEARED_ASIL_B_8_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_POWER_ON_CLEARED_ASIL_B_16
  #undef GPT_START_SEC_VAR_POWER_ON_CLEARED_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_POWER_ON_CLEARED_ASIL_B_16_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_POWER_ON_CLEARED_ASIL_B_16
  #undef GPT_STOP_SEC_VAR_POWER_ON_CLEARED_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_POWER_ON_CLEARED_ASIL_B_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_POWER_ON_CLEARED_ASIL_B_16_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_POWER_ON_CLEARED_ASIL_B_32
  #undef GPT_START_SEC_VAR_POWER_ON_CLEARED_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_POWER_ON_CLEARED_ASIL_B_32_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_POWER_ON_CLEARED_ASIL_B_32
  #undef GPT_STOP_SEC_VAR_POWER_ON_CLEARED_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_POWER_ON_CLEARED_ASIL_B_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_POWER_ON_CLEARED_ASIL_B_32_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_POWER_ON_CLEARED_ASIL_B_UNSPECIFIED
  #undef GPT_START_SEC_VAR_POWER_ON_CLEARED_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_POWER_ON_CLEARED_ASIL_B_UNSPECIFIED_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_POWER_ON_CLEARED_ASIL_B_UNSPECIFIED
  #undef GPT_STOP_SEC_VAR_POWER_ON_CLEARED_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_POWER_ON_CLEARED_ASIL_B_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_POWER_ON_CLEARED_ASIL_B_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_INIT_ASIL_B_BOOLEAN
  #undef GPT_START_SEC_VAR_INIT_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_INIT_ASIL_B_BOOLEAN_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_INIT_ASIL_B_BOOLEAN
  #undef GPT_STOP_SEC_VAR_INIT_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_INIT_ASIL_B_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_INIT_ASIL_B_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_INIT_ASIL_B_8
  #undef GPT_START_SEC_VAR_INIT_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_INIT_ASIL_B_8_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_INIT_ASIL_B_8
  #undef GPT_STOP_SEC_VAR_INIT_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_INIT_ASIL_B_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_INIT_ASIL_B_8_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_INIT_ASIL_B_16
  #undef GPT_START_SEC_VAR_INIT_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_INIT_ASIL_B_16_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_INIT_ASIL_B_16
  #undef GPT_STOP_SEC_VAR_INIT_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_INIT_ASIL_B_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_INIT_ASIL_B_16_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_INIT_ASIL_B_32
  #undef GPT_START_SEC_VAR_INIT_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_INIT_ASIL_B_32_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_INIT_ASIL_B_32
  #undef GPT_STOP_SEC_VAR_INIT_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_INIT_ASIL_B_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_INIT_ASIL_B_32_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_INIT_ASIL_B_UNSPECIFIED
  #undef GPT_START_SEC_VAR_INIT_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_INIT_ASIL_B_UNSPECIFIED_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_INIT_ASIL_B_UNSPECIFIED
  #undef GPT_STOP_SEC_VAR_INIT_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_INIT_ASIL_B_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_INIT_ASIL_B_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_POWER_ON_INIT_ASIL_B_BOOLEAN
  #undef GPT_START_SEC_VAR_POWER_ON_INIT_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_POWER_ON_INIT_ASIL_B_BOOLEAN_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_POWER_ON_INIT_ASIL_B_BOOLEAN
  #undef GPT_STOP_SEC_VAR_POWER_ON_INIT_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_POWER_ON_INIT_ASIL_B_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_POWER_ON_INIT_ASIL_B_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_POWER_ON_INIT_ASIL_B_8
  #undef GPT_START_SEC_VAR_POWER_ON_INIT_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_POWER_ON_INIT_ASIL_B_8_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_POWER_ON_INIT_ASIL_B_8
  #undef GPT_STOP_SEC_VAR_POWER_ON_INIT_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_POWER_ON_INIT_ASIL_B_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_POWER_ON_INIT_ASIL_B_8_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_POWER_ON_INIT_ASIL_B_16
  #undef GPT_START_SEC_VAR_POWER_ON_INIT_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_POWER_ON_INIT_ASIL_B_16_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_POWER_ON_INIT_ASIL_B_16
  #undef GPT_STOP_SEC_VAR_POWER_ON_INIT_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_POWER_ON_INIT_ASIL_B_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_POWER_ON_INIT_ASIL_B_16_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_POWER_ON_INIT_ASIL_B_32
  #undef GPT_START_SEC_VAR_POWER_ON_INIT_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_POWER_ON_INIT_ASIL_B_32_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_POWER_ON_INIT_ASIL_B_32
  #undef GPT_STOP_SEC_VAR_POWER_ON_INIT_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_POWER_ON_INIT_ASIL_B_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_POWER_ON_INIT_ASIL_B_32_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_POWER_ON_INIT_ASIL_B_UNSPECIFIED
  #undef GPT_START_SEC_VAR_POWER_ON_INIT_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_POWER_ON_INIT_ASIL_B_UNSPECIFIED_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_POWER_ON_INIT_ASIL_B_UNSPECIFIED
  #undef GPT_STOP_SEC_VAR_POWER_ON_INIT_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_POWER_ON_INIT_ASIL_B_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_POWER_ON_INIT_ASIL_B_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_FAST_NO_INIT_ASIL_B_BOOLEAN
  #undef GPT_START_SEC_VAR_FAST_NO_INIT_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_FAST_NO_INIT_ASIL_B_BOOLEAN_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_FAST_NO_INIT_ASIL_B_BOOLEAN
  #undef GPT_STOP_SEC_VAR_FAST_NO_INIT_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_FAST_NO_INIT_ASIL_B_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_FAST_NO_INIT_ASIL_B_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_FAST_NO_INIT_ASIL_B_8
  #undef GPT_START_SEC_VAR_FAST_NO_INIT_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_FAST_NO_INIT_ASIL_B_8_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_FAST_NO_INIT_ASIL_B_8
  #undef GPT_STOP_SEC_VAR_FAST_NO_INIT_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_FAST_NO_INIT_ASIL_B_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_FAST_NO_INIT_ASIL_B_8_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_FAST_NO_INIT_ASIL_B_16
  #undef GPT_START_SEC_VAR_FAST_NO_INIT_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_FAST_NO_INIT_ASIL_B_16_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_FAST_NO_INIT_ASIL_B_16
  #undef GPT_STOP_SEC_VAR_FAST_NO_INIT_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_FAST_NO_INIT_ASIL_B_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_FAST_NO_INIT_ASIL_B_16_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_FAST_NO_INIT_ASIL_B_32
  #undef GPT_START_SEC_VAR_FAST_NO_INIT_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_FAST_NO_INIT_ASIL_B_32_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_FAST_NO_INIT_ASIL_B_32
  #undef GPT_STOP_SEC_VAR_FAST_NO_INIT_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_FAST_NO_INIT_ASIL_B_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_FAST_NO_INIT_ASIL_B_32_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_FAST_NO_INIT_ASIL_B_UNSPECIFIED
  #undef GPT_START_SEC_VAR_FAST_NO_INIT_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_FAST_NO_INIT_ASIL_B_UNSPECIFIED_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_FAST_NO_INIT_ASIL_B_UNSPECIFIED
  #undef GPT_STOP_SEC_VAR_FAST_NO_INIT_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_FAST_NO_INIT_ASIL_B_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_FAST_NO_INIT_ASIL_B_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_FAST_CLEARED_ASIL_B_BOOLEAN
  #undef GPT_START_SEC_VAR_FAST_CLEARED_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_FAST_CLEARED_ASIL_B_BOOLEAN_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_FAST_CLEARED_ASIL_B_BOOLEAN
  #undef GPT_STOP_SEC_VAR_FAST_CLEARED_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_FAST_CLEARED_ASIL_B_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_FAST_CLEARED_ASIL_B_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_FAST_CLEARED_ASIL_B_8
  #undef GPT_START_SEC_VAR_FAST_CLEARED_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_FAST_CLEARED_ASIL_B_8_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_FAST_CLEARED_ASIL_B_8
  #undef GPT_STOP_SEC_VAR_FAST_CLEARED_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_FAST_CLEARED_ASIL_B_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_FAST_CLEARED_ASIL_B_8_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_FAST_CLEARED_ASIL_B_16
  #undef GPT_START_SEC_VAR_FAST_CLEARED_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_FAST_CLEARED_ASIL_B_16_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_FAST_CLEARED_ASIL_B_16
  #undef GPT_STOP_SEC_VAR_FAST_CLEARED_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_FAST_CLEARED_ASIL_B_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_FAST_CLEARED_ASIL_B_16_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_FAST_CLEARED_ASIL_B_32
  #undef GPT_START_SEC_VAR_FAST_CLEARED_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_FAST_CLEARED_ASIL_B_32_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_FAST_CLEARED_ASIL_B_32
  #undef GPT_STOP_SEC_VAR_FAST_CLEARED_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_FAST_CLEARED_ASIL_B_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_FAST_CLEARED_ASIL_B_32_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_FAST_CLEARED_ASIL_B_UNSPECIFIED
  #undef GPT_START_SEC_VAR_FAST_CLEARED_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_FAST_CLEARED_ASIL_B_UNSPECIFIED_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_FAST_CLEARED_ASIL_B_UNSPECIFIED
  #undef GPT_STOP_SEC_VAR_FAST_CLEARED_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_FAST_CLEARED_ASIL_B_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_FAST_CLEARED_ASIL_B_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_BOOLEAN
  #undef GPT_START_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_BOOLEAN_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_BOOLEAN
  #undef GPT_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_8
  #undef GPT_START_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_8_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_8
  #undef GPT_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_8_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_16
  #undef GPT_START_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_16_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_16
  #undef GPT_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_16_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_32
  #undef GPT_START_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_32_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_32
  #undef GPT_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_32_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_UNSPECIFIED
  #undef GPT_START_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_UNSPECIFIED_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_UNSPECIFIED
  #undef GPT_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_FAST_POWER_ON_CLEARED_ASIL_B_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_FAST_INIT_ASIL_B_BOOLEAN
  #undef GPT_START_SEC_VAR_FAST_INIT_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_FAST_INIT_ASIL_B_BOOLEAN_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_FAST_INIT_ASIL_B_BOOLEAN
  #undef GPT_STOP_SEC_VAR_FAST_INIT_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_FAST_INIT_ASIL_B_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_FAST_INIT_ASIL_B_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_FAST_INIT_ASIL_B_8
  #undef GPT_START_SEC_VAR_FAST_INIT_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_FAST_INIT_ASIL_B_8_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_FAST_INIT_ASIL_B_8
  #undef GPT_STOP_SEC_VAR_FAST_INIT_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_FAST_INIT_ASIL_B_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_FAST_INIT_ASIL_B_8_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_FAST_INIT_ASIL_B_16
  #undef GPT_START_SEC_VAR_FAST_INIT_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_FAST_INIT_ASIL_B_16_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_FAST_INIT_ASIL_B_16
  #undef GPT_STOP_SEC_VAR_FAST_INIT_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_FAST_INIT_ASIL_B_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_FAST_INIT_ASIL_B_16_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_FAST_INIT_ASIL_B_32
  #undef GPT_START_SEC_VAR_FAST_INIT_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_FAST_INIT_ASIL_B_32_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_FAST_INIT_ASIL_B_32
  #undef GPT_STOP_SEC_VAR_FAST_INIT_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_FAST_INIT_ASIL_B_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_FAST_INIT_ASIL_B_32_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_FAST_INIT_ASIL_B_UNSPECIFIED
  #undef GPT_START_SEC_VAR_FAST_INIT_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_FAST_INIT_ASIL_B_UNSPECIFIED_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_FAST_INIT_ASIL_B_UNSPECIFIED
  #undef GPT_STOP_SEC_VAR_FAST_INIT_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_FAST_INIT_ASIL_B_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_FAST_INIT_ASIL_B_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_BOOLEAN
  #undef GPT_START_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_BOOLEAN_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_BOOLEAN
  #undef GPT_STOP_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_8
  #undef GPT_START_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_8_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_8
  #undef GPT_STOP_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_8_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_16
  #undef GPT_START_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_16_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_16
  #undef GPT_STOP_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_16_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_32
  #undef GPT_START_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_32_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_32
  #undef GPT_STOP_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_32_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_UNSPECIFIED
  #undef GPT_START_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_UNSPECIFIED_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_UNSPECIFIED
  #undef GPT_STOP_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_FAST_POWER_ON_INIT_ASIL_B_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SLOW_NO_INIT_ASIL_B_BOOLEAN
  #undef GPT_START_SEC_VAR_SLOW_NO_INIT_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SLOW_NO_INIT_ASIL_B_BOOLEAN_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SLOW_NO_INIT_ASIL_B_BOOLEAN
  #undef GPT_STOP_SEC_VAR_SLOW_NO_INIT_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SLOW_NO_INIT_ASIL_B_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SLOW_NO_INIT_ASIL_B_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SLOW_NO_INIT_ASIL_B_8
  #undef GPT_START_SEC_VAR_SLOW_NO_INIT_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SLOW_NO_INIT_ASIL_B_8_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SLOW_NO_INIT_ASIL_B_8
  #undef GPT_STOP_SEC_VAR_SLOW_NO_INIT_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SLOW_NO_INIT_ASIL_B_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SLOW_NO_INIT_ASIL_B_8_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SLOW_NO_INIT_ASIL_B_16
  #undef GPT_START_SEC_VAR_SLOW_NO_INIT_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SLOW_NO_INIT_ASIL_B_16_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SLOW_NO_INIT_ASIL_B_16
  #undef GPT_STOP_SEC_VAR_SLOW_NO_INIT_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SLOW_NO_INIT_ASIL_B_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SLOW_NO_INIT_ASIL_B_16_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SLOW_NO_INIT_ASIL_B_32
  #undef GPT_START_SEC_VAR_SLOW_NO_INIT_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SLOW_NO_INIT_ASIL_B_32_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SLOW_NO_INIT_ASIL_B_32
  #undef GPT_STOP_SEC_VAR_SLOW_NO_INIT_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SLOW_NO_INIT_ASIL_B_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SLOW_NO_INIT_ASIL_B_32_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SLOW_NO_INIT_ASIL_B_UNSPECIFIED
  #undef GPT_START_SEC_VAR_SLOW_NO_INIT_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SLOW_NO_INIT_ASIL_B_UNSPECIFIED_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SLOW_NO_INIT_ASIL_B_UNSPECIFIED
  #undef GPT_STOP_SEC_VAR_SLOW_NO_INIT_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SLOW_NO_INIT_ASIL_B_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SLOW_NO_INIT_ASIL_B_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SLOW_CLEARED_ASIL_B_BOOLEAN
  #undef GPT_START_SEC_VAR_SLOW_CLEARED_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SLOW_CLEARED_ASIL_B_BOOLEAN_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SLOW_CLEARED_ASIL_B_BOOLEAN
  #undef GPT_STOP_SEC_VAR_SLOW_CLEARED_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SLOW_CLEARED_ASIL_B_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SLOW_CLEARED_ASIL_B_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SLOW_CLEARED_ASIL_B_8
  #undef GPT_START_SEC_VAR_SLOW_CLEARED_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SLOW_CLEARED_ASIL_B_8_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SLOW_CLEARED_ASIL_B_8
  #undef GPT_STOP_SEC_VAR_SLOW_CLEARED_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SLOW_CLEARED_ASIL_B_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SLOW_CLEARED_ASIL_B_8_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SLOW_CLEARED_ASIL_B_16
  #undef GPT_START_SEC_VAR_SLOW_CLEARED_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SLOW_CLEARED_ASIL_B_16_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SLOW_CLEARED_ASIL_B_16
  #undef GPT_STOP_SEC_VAR_SLOW_CLEARED_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SLOW_CLEARED_ASIL_B_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SLOW_CLEARED_ASIL_B_16_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SLOW_CLEARED_ASIL_B_32
  #undef GPT_START_SEC_VAR_SLOW_CLEARED_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SLOW_CLEARED_ASIL_B_32_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SLOW_CLEARED_ASIL_B_32
  #undef GPT_STOP_SEC_VAR_SLOW_CLEARED_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SLOW_CLEARED_ASIL_B_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SLOW_CLEARED_ASIL_B_32_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SLOW_CLEARED_ASIL_B_UNSPECIFIED
  #undef GPT_START_SEC_VAR_SLOW_CLEARED_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SLOW_CLEARED_ASIL_B_UNSPECIFIED_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SLOW_CLEARED_ASIL_B_UNSPECIFIED
  #undef GPT_STOP_SEC_VAR_SLOW_CLEARED_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SLOW_CLEARED_ASIL_B_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SLOW_CLEARED_ASIL_B_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_BOOLEAN
  #undef GPT_START_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_BOOLEAN_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_BOOLEAN
  #undef GPT_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_8
  #undef GPT_START_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_8_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_8
  #undef GPT_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_8_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_16
  #undef GPT_START_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_16_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_16
  #undef GPT_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_16_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_32
  #undef GPT_START_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_32_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_32
  #undef GPT_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_32_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_UNSPECIFIED
  #undef GPT_START_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_UNSPECIFIED_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_UNSPECIFIED
  #undef GPT_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SLOW_POWER_ON_CLEARED_ASIL_B_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SLOW_INIT_ASIL_B_BOOLEAN
  #undef GPT_START_SEC_VAR_SLOW_INIT_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SLOW_INIT_ASIL_B_BOOLEAN_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SLOW_INIT_ASIL_B_BOOLEAN
  #undef GPT_STOP_SEC_VAR_SLOW_INIT_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SLOW_INIT_ASIL_B_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SLOW_INIT_ASIL_B_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SLOW_INIT_ASIL_B_8
  #undef GPT_START_SEC_VAR_SLOW_INIT_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SLOW_INIT_ASIL_B_8_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SLOW_INIT_ASIL_B_8
  #undef GPT_STOP_SEC_VAR_SLOW_INIT_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SLOW_INIT_ASIL_B_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SLOW_INIT_ASIL_B_8_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SLOW_INIT_ASIL_B_16
  #undef GPT_START_SEC_VAR_SLOW_INIT_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SLOW_INIT_ASIL_B_16_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SLOW_INIT_ASIL_B_16
  #undef GPT_STOP_SEC_VAR_SLOW_INIT_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SLOW_INIT_ASIL_B_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SLOW_INIT_ASIL_B_16_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SLOW_INIT_ASIL_B_32
  #undef GPT_START_SEC_VAR_SLOW_INIT_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SLOW_INIT_ASIL_B_32_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SLOW_INIT_ASIL_B_32
  #undef GPT_STOP_SEC_VAR_SLOW_INIT_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SLOW_INIT_ASIL_B_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SLOW_INIT_ASIL_B_32_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SLOW_INIT_ASIL_B_UNSPECIFIED
  #undef GPT_START_SEC_VAR_SLOW_INIT_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SLOW_INIT_ASIL_B_UNSPECIFIED_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SLOW_INIT_ASIL_B_UNSPECIFIED
  #undef GPT_STOP_SEC_VAR_SLOW_INIT_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SLOW_INIT_ASIL_B_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SLOW_INIT_ASIL_B_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_BOOLEAN
  #undef GPT_START_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_BOOLEAN_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_BOOLEAN
  #undef GPT_STOP_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_8
  #undef GPT_START_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_8_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_8
  #undef GPT_STOP_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_8_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_16
  #undef GPT_START_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_16_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_16
  #undef GPT_STOP_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_16_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_32
  #undef GPT_START_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_32_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_32
  #undef GPT_STOP_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_32_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_UNSPECIFIED
  #undef GPT_START_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_UNSPECIFIED_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_UNSPECIFIED
  #undef GPT_STOP_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SLOW_POWER_ON_INIT_ASIL_B_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_BOOLEAN
  #undef GPT_START_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_BOOLEAN_STARTED
#endif

#ifdef GPT_STOP_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_BOOLEAN
  #undef GPT_STOP_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_8
  #undef GPT_START_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_8_STARTED
#endif

#ifdef GPT_STOP_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_8
  #undef GPT_STOP_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_8_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_16
  #undef GPT_START_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_16_STARTED
#endif

#ifdef GPT_STOP_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_16
  #undef GPT_STOP_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_16_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_32
  #undef GPT_START_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_32_STARTED
#endif

#ifdef GPT_STOP_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_32
  #undef GPT_STOP_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_32_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_UNSPECIFIED
  #undef GPT_START_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_UNSPECIFIED_STARTED
#endif

#ifdef GPT_STOP_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_UNSPECIFIED
  #undef GPT_STOP_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_INTERNAL_VAR_NO_INIT_ASIL_B_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_INTERNAL_VAR_CLEARED_ASIL_B_BOOLEAN
  #undef GPT_START_SEC_INTERNAL_VAR_CLEARED_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_INTERNAL_VAR_CLEARED_ASIL_B_BOOLEAN_STARTED
#endif

#ifdef GPT_STOP_SEC_INTERNAL_VAR_CLEARED_ASIL_B_BOOLEAN
  #undef GPT_STOP_SEC_INTERNAL_VAR_CLEARED_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_INTERNAL_VAR_CLEARED_ASIL_B_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_INTERNAL_VAR_CLEARED_ASIL_B_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_INTERNAL_VAR_CLEARED_ASIL_B_8
  #undef GPT_START_SEC_INTERNAL_VAR_CLEARED_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_INTERNAL_VAR_CLEARED_ASIL_B_8_STARTED
#endif

#ifdef GPT_STOP_SEC_INTERNAL_VAR_CLEARED_ASIL_B_8
  #undef GPT_STOP_SEC_INTERNAL_VAR_CLEARED_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_INTERNAL_VAR_CLEARED_ASIL_B_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_INTERNAL_VAR_CLEARED_ASIL_B_8_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_INTERNAL_VAR_CLEARED_ASIL_B_16
  #undef GPT_START_SEC_INTERNAL_VAR_CLEARED_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_INTERNAL_VAR_CLEARED_ASIL_B_16_STARTED
#endif

#ifdef GPT_STOP_SEC_INTERNAL_VAR_CLEARED_ASIL_B_16
  #undef GPT_STOP_SEC_INTERNAL_VAR_CLEARED_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_INTERNAL_VAR_CLEARED_ASIL_B_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_INTERNAL_VAR_CLEARED_ASIL_B_16_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_INTERNAL_VAR_CLEARED_ASIL_B_32
  #undef GPT_START_SEC_INTERNAL_VAR_CLEARED_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_INTERNAL_VAR_CLEARED_ASIL_B_32_STARTED
#endif

#ifdef GPT_STOP_SEC_INTERNAL_VAR_CLEARED_ASIL_B_32
  #undef GPT_STOP_SEC_INTERNAL_VAR_CLEARED_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_INTERNAL_VAR_CLEARED_ASIL_B_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_INTERNAL_VAR_CLEARED_ASIL_B_32_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_INTERNAL_VAR_CLEARED_ASIL_B_UNSPECIFIED
  #undef GPT_START_SEC_INTERNAL_VAR_CLEARED_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_INTERNAL_VAR_CLEARED_ASIL_B_UNSPECIFIED_STARTED
#endif

#ifdef GPT_STOP_SEC_INTERNAL_VAR_CLEARED_ASIL_B_UNSPECIFIED
  #undef GPT_STOP_SEC_INTERNAL_VAR_CLEARED_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_INTERNAL_VAR_CLEARED_ASIL_B_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_INTERNAL_VAR_CLEARED_ASIL_B_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_BOOLEAN
  #undef GPT_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_BOOLEAN_STARTED
#endif

#ifdef GPT_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_BOOLEAN
  #undef GPT_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_8
  #undef GPT_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_8_STARTED
#endif

#ifdef GPT_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_8
  #undef GPT_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_8_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_16
  #undef GPT_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_16_STARTED
#endif

#ifdef GPT_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_16
  #undef GPT_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_16_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_32
  #undef GPT_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_32_STARTED
#endif

#ifdef GPT_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_32
  #undef GPT_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_32_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_UNSPECIFIED
  #undef GPT_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_UNSPECIFIED_STARTED
#endif

#ifdef GPT_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_UNSPECIFIED
  #undef GPT_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_ASIL_B_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_INTERNAL_VAR_INIT_ASIL_B_BOOLEAN
  #undef GPT_START_SEC_INTERNAL_VAR_INIT_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_INTERNAL_VAR_INIT_ASIL_B_BOOLEAN_STARTED
#endif

#ifdef GPT_STOP_SEC_INTERNAL_VAR_INIT_ASIL_B_BOOLEAN
  #undef GPT_STOP_SEC_INTERNAL_VAR_INIT_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_INTERNAL_VAR_INIT_ASIL_B_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_INTERNAL_VAR_INIT_ASIL_B_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_INTERNAL_VAR_INIT_ASIL_B_8
  #undef GPT_START_SEC_INTERNAL_VAR_INIT_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_INTERNAL_VAR_INIT_ASIL_B_8_STARTED
#endif

#ifdef GPT_STOP_SEC_INTERNAL_VAR_INIT_ASIL_B_8
  #undef GPT_STOP_SEC_INTERNAL_VAR_INIT_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_INTERNAL_VAR_INIT_ASIL_B_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_INTERNAL_VAR_INIT_ASIL_B_8_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_INTERNAL_VAR_INIT_ASIL_B_16
  #undef GPT_START_SEC_INTERNAL_VAR_INIT_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_INTERNAL_VAR_INIT_ASIL_B_16_STARTED
#endif

#ifdef GPT_STOP_SEC_INTERNAL_VAR_INIT_ASIL_B_16
  #undef GPT_STOP_SEC_INTERNAL_VAR_INIT_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_INTERNAL_VAR_INIT_ASIL_B_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_INTERNAL_VAR_INIT_ASIL_B_16_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_INTERNAL_VAR_INIT_ASIL_B_32
  #undef GPT_START_SEC_INTERNAL_VAR_INIT_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_INTERNAL_VAR_INIT_ASIL_B_32_STARTED
#endif

#ifdef GPT_STOP_SEC_INTERNAL_VAR_INIT_ASIL_B_32
  #undef GPT_STOP_SEC_INTERNAL_VAR_INIT_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_INTERNAL_VAR_INIT_ASIL_B_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_INTERNAL_VAR_INIT_ASIL_B_32_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_INTERNAL_VAR_INIT_ASIL_B_UNSPECIFIED
  #undef GPT_START_SEC_INTERNAL_VAR_INIT_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_INTERNAL_VAR_INIT_ASIL_B_UNSPECIFIED_STARTED
#endif

#ifdef GPT_STOP_SEC_INTERNAL_VAR_INIT_ASIL_B_UNSPECIFIED
  #undef GPT_STOP_SEC_INTERNAL_VAR_INIT_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_INTERNAL_VAR_INIT_ASIL_B_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_INTERNAL_VAR_INIT_ASIL_B_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_BOOLEAN
  #undef GPT_START_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_BOOLEAN_STARTED
#endif

#ifdef GPT_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_BOOLEAN
  #undef GPT_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_8
  #undef GPT_START_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_8_STARTED
#endif

#ifdef GPT_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_8
  #undef GPT_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_8_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_16
  #undef GPT_START_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_16_STARTED
#endif

#ifdef GPT_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_16
  #undef GPT_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_16_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_32
  #undef GPT_START_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_32_STARTED
#endif

#ifdef GPT_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_32
  #undef GPT_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_32_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_UNSPECIFIED
  #undef GPT_START_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_UNSPECIFIED_STARTED
#endif

#ifdef GPT_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_UNSPECIFIED
  #undef GPT_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_INTERNAL_VAR_POWER_ON_INIT_ASIL_B_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SAVED_ZONE_ASIL_B_BOOLEAN
  #undef GPT_START_SEC_VAR_SAVED_ZONE_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SAVED_ZONE_ASIL_B_BOOLEAN_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SAVED_ZONE_ASIL_B_BOOLEAN
  #undef GPT_STOP_SEC_VAR_SAVED_ZONE_ASIL_B_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SAVED_ZONE_ASIL_B_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SAVED_ZONE_ASIL_B_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SAVED_ZONE_ASIL_B_8
  #undef GPT_START_SEC_VAR_SAVED_ZONE_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SAVED_ZONE_ASIL_B_8_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SAVED_ZONE_ASIL_B_8
  #undef GPT_STOP_SEC_VAR_SAVED_ZONE_ASIL_B_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SAVED_ZONE_ASIL_B_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SAVED_ZONE_ASIL_B_8_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SAVED_ZONE_ASIL_B_16
  #undef GPT_START_SEC_VAR_SAVED_ZONE_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SAVED_ZONE_ASIL_B_16_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SAVED_ZONE_ASIL_B_16
  #undef GPT_STOP_SEC_VAR_SAVED_ZONE_ASIL_B_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SAVED_ZONE_ASIL_B_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SAVED_ZONE_ASIL_B_16_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SAVED_ZONE_ASIL_B_32
  #undef GPT_START_SEC_VAR_SAVED_ZONE_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SAVED_ZONE_ASIL_B_32_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SAVED_ZONE_ASIL_B_32
  #undef GPT_STOP_SEC_VAR_SAVED_ZONE_ASIL_B_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SAVED_ZONE_ASIL_B_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SAVED_ZONE_ASIL_B_32_STARTED
  #endif
#endif

#ifdef GPT_START_SEC_VAR_SAVED_ZONE_ASIL_B_UNSPECIFIED
  #undef GPT_START_SEC_VAR_SAVED_ZONE_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_START_SEC_VAR_SAVED_ZONE_ASIL_B_UNSPECIFIED_STARTED
#endif

#ifdef GPT_STOP_SEC_VAR_SAVED_ZONE_ASIL_B_UNSPECIFIED
  #undef GPT_STOP_SEC_VAR_SAVED_ZONE_ASIL_B_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_START_SEC_VAR_SAVED_ZONE_ASIL_B_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_START_SEC_VAR_SAVED_ZONE_ASIL_B_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_GLOBAL_BOOLEAN
  #undef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_GLOBAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_GLOBAL_BOOLEAN_STARTED
#endif

#ifdef GPT_CORE0_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_BOOLEAN
  #undef GPT_CORE0_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_GLOBAL_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_GLOBAL_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_GLOBAL_8
  #undef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_GLOBAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_GLOBAL_8_STARTED
#endif

#ifdef GPT_CORE0_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_8
  #undef GPT_CORE0_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_GLOBAL_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_GLOBAL_8_STARTED
  #endif
#endif

#ifdef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_GLOBAL_16
  #undef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_GLOBAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_GLOBAL_16_STARTED
#endif

#ifdef GPT_CORE0_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_16
  #undef GPT_CORE0_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_GLOBAL_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_GLOBAL_16_STARTED
  #endif
#endif

#ifdef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_GLOBAL_32
  #undef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_GLOBAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_GLOBAL_32_STARTED
#endif

#ifdef GPT_CORE0_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_32
  #undef GPT_CORE0_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_GLOBAL_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_GLOBAL_32_STARTED
  #endif
#endif

#ifdef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_GLOBAL_UNSPECIFIED
  #undef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_GLOBAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_GLOBAL_UNSPECIFIED_STARTED
#endif

#ifdef GPT_CORE0_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_UNSPECIFIED
  #undef GPT_CORE0_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_GLOBAL_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_GLOBAL_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_LOCAL_BOOLEAN
  #undef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_LOCAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_LOCAL_BOOLEAN_STARTED
#endif

#ifdef GPT_CORE0_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_BOOLEAN
  #undef GPT_CORE0_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_LOCAL_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_LOCAL_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_LOCAL_8
  #undef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_LOCAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_LOCAL_8_STARTED
#endif

#ifdef GPT_CORE0_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_8
  #undef GPT_CORE0_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_LOCAL_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_LOCAL_8_STARTED
  #endif
#endif

#ifdef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_LOCAL_16
  #undef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_LOCAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_LOCAL_16_STARTED
#endif

#ifdef GPT_CORE0_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_16
  #undef GPT_CORE0_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_LOCAL_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_LOCAL_16_STARTED
  #endif
#endif

#ifdef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_LOCAL_32
  #undef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_LOCAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_LOCAL_32_STARTED
#endif

#ifdef GPT_CORE0_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_32
  #undef GPT_CORE0_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_LOCAL_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_LOCAL_32_STARTED
  #endif
#endif

#ifdef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_LOCAL_UNSPECIFIED
  #undef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_LOCAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_LOCAL_UNSPECIFIED_STARTED
#endif

#ifdef GPT_CORE0_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_UNSPECIFIED
  #undef GPT_CORE0_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_LOCAL_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE0_START_SEC_VAR_INIT_ASIL_B_LOCAL_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_BOOLEAN
  #undef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_BOOLEAN_STARTED
#endif

#ifdef GPT_CORE0_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_BOOLEAN
  #undef GPT_CORE0_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_8
  #undef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_8_STARTED
#endif

#ifdef GPT_CORE0_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_8
  #undef GPT_CORE0_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_8_STARTED
  #endif
#endif

#ifdef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_16
  #undef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_16_STARTED
#endif

#ifdef GPT_CORE0_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_16
  #undef GPT_CORE0_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_16_STARTED
  #endif
#endif

#ifdef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_32
  #undef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_32_STARTED
#endif

#ifdef GPT_CORE0_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_32
  #undef GPT_CORE0_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_32_STARTED
  #endif
#endif

#ifdef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_UNSPECIFIED
  #undef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_UNSPECIFIED_STARTED
#endif

#ifdef GPT_CORE0_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_UNSPECIFIED
  #undef GPT_CORE0_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_BOOLEAN
  #undef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_BOOLEAN_STARTED
#endif

#ifdef GPT_CORE0_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_BOOLEAN
  #undef GPT_CORE0_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_8
  #undef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_8_STARTED
#endif

#ifdef GPT_CORE0_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_8
  #undef GPT_CORE0_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_8_STARTED
  #endif
#endif

#ifdef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_16
  #undef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_16_STARTED
#endif

#ifdef GPT_CORE0_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_16
  #undef GPT_CORE0_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_16_STARTED
  #endif
#endif

#ifdef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_32
  #undef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_32_STARTED
#endif

#ifdef GPT_CORE0_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_32
  #undef GPT_CORE0_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_32_STARTED
  #endif
#endif

#ifdef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_UNSPECIFIED
  #undef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_UNSPECIFIED_STARTED
#endif

#ifdef GPT_CORE0_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_UNSPECIFIED
  #undef GPT_CORE0_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE0_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_GLOBAL_BOOLEAN
  #undef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_GLOBAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_GLOBAL_BOOLEAN_STARTED
#endif

#ifdef GPT_CORE1_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_BOOLEAN
  #undef GPT_CORE1_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_GLOBAL_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_GLOBAL_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_GLOBAL_8
  #undef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_GLOBAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_GLOBAL_8_STARTED
#endif

#ifdef GPT_CORE1_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_8
  #undef GPT_CORE1_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_GLOBAL_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_GLOBAL_8_STARTED
  #endif
#endif

#ifdef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_GLOBAL_16
  #undef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_GLOBAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_GLOBAL_16_STARTED
#endif

#ifdef GPT_CORE1_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_16
  #undef GPT_CORE1_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_GLOBAL_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_GLOBAL_16_STARTED
  #endif
#endif

#ifdef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_GLOBAL_32
  #undef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_GLOBAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_GLOBAL_32_STARTED
#endif

#ifdef GPT_CORE1_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_32
  #undef GPT_CORE1_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_GLOBAL_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_GLOBAL_32_STARTED
  #endif
#endif

#ifdef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_GLOBAL_UNSPECIFIED
  #undef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_GLOBAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_GLOBAL_UNSPECIFIED_STARTED
#endif

#ifdef GPT_CORE1_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_UNSPECIFIED
  #undef GPT_CORE1_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_GLOBAL_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_GLOBAL_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_LOCAL_BOOLEAN
  #undef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_LOCAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_LOCAL_BOOLEAN_STARTED
#endif

#ifdef GPT_CORE1_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_BOOLEAN
  #undef GPT_CORE1_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_LOCAL_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_LOCAL_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_LOCAL_8
  #undef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_LOCAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_LOCAL_8_STARTED
#endif

#ifdef GPT_CORE1_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_8
  #undef GPT_CORE1_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_LOCAL_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_LOCAL_8_STARTED
  #endif
#endif

#ifdef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_LOCAL_16
  #undef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_LOCAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_LOCAL_16_STARTED
#endif

#ifdef GPT_CORE1_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_16
  #undef GPT_CORE1_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_LOCAL_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_LOCAL_16_STARTED
  #endif
#endif

#ifdef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_LOCAL_32
  #undef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_LOCAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_LOCAL_32_STARTED
#endif

#ifdef GPT_CORE1_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_32
  #undef GPT_CORE1_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_LOCAL_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_LOCAL_32_STARTED
  #endif
#endif

#ifdef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_LOCAL_UNSPECIFIED
  #undef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_LOCAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_LOCAL_UNSPECIFIED_STARTED
#endif

#ifdef GPT_CORE1_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_UNSPECIFIED
  #undef GPT_CORE1_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_LOCAL_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE1_START_SEC_VAR_INIT_ASIL_B_LOCAL_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_BOOLEAN
  #undef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_BOOLEAN_STARTED
#endif

#ifdef GPT_CORE1_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_BOOLEAN
  #undef GPT_CORE1_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_8
  #undef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_8_STARTED
#endif

#ifdef GPT_CORE1_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_8
  #undef GPT_CORE1_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_8_STARTED
  #endif
#endif

#ifdef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_16
  #undef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_16_STARTED
#endif

#ifdef GPT_CORE1_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_16
  #undef GPT_CORE1_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_16_STARTED
  #endif
#endif

#ifdef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_32
  #undef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_32_STARTED
#endif

#ifdef GPT_CORE1_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_32
  #undef GPT_CORE1_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_32_STARTED
  #endif
#endif

#ifdef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_UNSPECIFIED
  #undef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_UNSPECIFIED_STARTED
#endif

#ifdef GPT_CORE1_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_UNSPECIFIED
  #undef GPT_CORE1_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_BOOLEAN
  #undef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_BOOLEAN_STARTED
#endif

#ifdef GPT_CORE1_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_BOOLEAN
  #undef GPT_CORE1_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_8
  #undef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_8_STARTED
#endif

#ifdef GPT_CORE1_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_8
  #undef GPT_CORE1_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_8_STARTED
  #endif
#endif

#ifdef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_16
  #undef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_16_STARTED
#endif

#ifdef GPT_CORE1_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_16
  #undef GPT_CORE1_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_16_STARTED
  #endif
#endif

#ifdef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_32
  #undef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_32_STARTED
#endif

#ifdef GPT_CORE1_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_32
  #undef GPT_CORE1_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_32_STARTED
  #endif
#endif

#ifdef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_UNSPECIFIED
  #undef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_UNSPECIFIED_STARTED
#endif

#ifdef GPT_CORE1_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_UNSPECIFIED
  #undef GPT_CORE1_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE1_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_GLOBAL_BOOLEAN
  #undef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_GLOBAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_GLOBAL_BOOLEAN_STARTED
#endif

#ifdef GPT_CORE2_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_BOOLEAN
  #undef GPT_CORE2_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_GLOBAL_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_GLOBAL_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_GLOBAL_8
  #undef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_GLOBAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_GLOBAL_8_STARTED
#endif

#ifdef GPT_CORE2_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_8
  #undef GPT_CORE2_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_GLOBAL_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_GLOBAL_8_STARTED
  #endif
#endif

#ifdef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_GLOBAL_16
  #undef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_GLOBAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_GLOBAL_16_STARTED
#endif

#ifdef GPT_CORE2_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_16
  #undef GPT_CORE2_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_GLOBAL_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_GLOBAL_16_STARTED
  #endif
#endif

#ifdef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_GLOBAL_32
  #undef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_GLOBAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_GLOBAL_32_STARTED
#endif

#ifdef GPT_CORE2_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_32
  #undef GPT_CORE2_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_GLOBAL_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_GLOBAL_32_STARTED
  #endif
#endif

#ifdef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_GLOBAL_UNSPECIFIED
  #undef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_GLOBAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_GLOBAL_UNSPECIFIED_STARTED
#endif

#ifdef GPT_CORE2_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_UNSPECIFIED
  #undef GPT_CORE2_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_GLOBAL_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_GLOBAL_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_LOCAL_BOOLEAN
  #undef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_LOCAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_LOCAL_BOOLEAN_STARTED
#endif

#ifdef GPT_CORE2_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_BOOLEAN
  #undef GPT_CORE2_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_LOCAL_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_LOCAL_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_LOCAL_8
  #undef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_LOCAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_LOCAL_8_STARTED
#endif

#ifdef GPT_CORE2_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_8
  #undef GPT_CORE2_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_LOCAL_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_LOCAL_8_STARTED
  #endif
#endif

#ifdef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_LOCAL_16
  #undef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_LOCAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_LOCAL_16_STARTED
#endif

#ifdef GPT_CORE2_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_16
  #undef GPT_CORE2_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_LOCAL_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_LOCAL_16_STARTED
  #endif
#endif

#ifdef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_LOCAL_32
  #undef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_LOCAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_LOCAL_32_STARTED
#endif

#ifdef GPT_CORE2_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_32
  #undef GPT_CORE2_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_LOCAL_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_LOCAL_32_STARTED
  #endif
#endif

#ifdef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_LOCAL_UNSPECIFIED
  #undef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_LOCAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_LOCAL_UNSPECIFIED_STARTED
#endif

#ifdef GPT_CORE2_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_UNSPECIFIED
  #undef GPT_CORE2_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_LOCAL_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE2_START_SEC_VAR_INIT_ASIL_B_LOCAL_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_BOOLEAN
  #undef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_BOOLEAN_STARTED
#endif

#ifdef GPT_CORE2_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_BOOLEAN
  #undef GPT_CORE2_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_8
  #undef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_8_STARTED
#endif

#ifdef GPT_CORE2_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_8
  #undef GPT_CORE2_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_8_STARTED
  #endif
#endif

#ifdef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_16
  #undef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_16_STARTED
#endif

#ifdef GPT_CORE2_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_16
  #undef GPT_CORE2_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_16_STARTED
  #endif
#endif

#ifdef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_32
  #undef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_32_STARTED
#endif

#ifdef GPT_CORE2_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_32
  #undef GPT_CORE2_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_32_STARTED
  #endif
#endif

#ifdef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_UNSPECIFIED
  #undef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_UNSPECIFIED_STARTED
#endif

#ifdef GPT_CORE2_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_UNSPECIFIED
  #undef GPT_CORE2_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_BOOLEAN
  #undef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_BOOLEAN_STARTED
#endif

#ifdef GPT_CORE2_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_BOOLEAN
  #undef GPT_CORE2_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_8
  #undef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_8_STARTED
#endif

#ifdef GPT_CORE2_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_8
  #undef GPT_CORE2_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_8_STARTED
  #endif
#endif

#ifdef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_16
  #undef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_16_STARTED
#endif

#ifdef GPT_CORE2_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_16
  #undef GPT_CORE2_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_16_STARTED
  #endif
#endif

#ifdef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_32
  #undef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_32_STARTED
#endif

#ifdef GPT_CORE2_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_32
  #undef GPT_CORE2_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_32_STARTED
  #endif
#endif

#ifdef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_UNSPECIFIED
  #undef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_UNSPECIFIED_STARTED
#endif

#ifdef GPT_CORE2_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_UNSPECIFIED
  #undef GPT_CORE2_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE2_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_GLOBAL_BOOLEAN
  #undef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_GLOBAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_GLOBAL_BOOLEAN_STARTED
#endif

#ifdef GPT_CORE3_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_BOOLEAN
  #undef GPT_CORE3_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_GLOBAL_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_GLOBAL_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_GLOBAL_8
  #undef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_GLOBAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_GLOBAL_8_STARTED
#endif

#ifdef GPT_CORE3_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_8
  #undef GPT_CORE3_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_GLOBAL_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_GLOBAL_8_STARTED
  #endif
#endif

#ifdef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_GLOBAL_16
  #undef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_GLOBAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_GLOBAL_16_STARTED
#endif

#ifdef GPT_CORE3_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_16
  #undef GPT_CORE3_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_GLOBAL_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_GLOBAL_16_STARTED
  #endif
#endif

#ifdef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_GLOBAL_32
  #undef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_GLOBAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_GLOBAL_32_STARTED
#endif

#ifdef GPT_CORE3_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_32
  #undef GPT_CORE3_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_GLOBAL_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_GLOBAL_32_STARTED
  #endif
#endif

#ifdef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_GLOBAL_UNSPECIFIED
  #undef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_GLOBAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_GLOBAL_UNSPECIFIED_STARTED
#endif

#ifdef GPT_CORE3_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_UNSPECIFIED
  #undef GPT_CORE3_STOP_SEC_VAR_INIT_ASIL_B_GLOBAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_GLOBAL_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_GLOBAL_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_LOCAL_BOOLEAN
  #undef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_LOCAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_LOCAL_BOOLEAN_STARTED
#endif

#ifdef GPT_CORE3_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_BOOLEAN
  #undef GPT_CORE3_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_LOCAL_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_LOCAL_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_LOCAL_8
  #undef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_LOCAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_LOCAL_8_STARTED
#endif

#ifdef GPT_CORE3_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_8
  #undef GPT_CORE3_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_LOCAL_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_LOCAL_8_STARTED
  #endif
#endif

#ifdef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_LOCAL_16
  #undef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_LOCAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_LOCAL_16_STARTED
#endif

#ifdef GPT_CORE3_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_16
  #undef GPT_CORE3_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_LOCAL_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_LOCAL_16_STARTED
  #endif
#endif

#ifdef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_LOCAL_32
  #undef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_LOCAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_LOCAL_32_STARTED
#endif

#ifdef GPT_CORE3_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_32
  #undef GPT_CORE3_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_LOCAL_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_LOCAL_32_STARTED
  #endif
#endif

#ifdef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_LOCAL_UNSPECIFIED
  #undef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_LOCAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_LOCAL_UNSPECIFIED_STARTED
#endif

#ifdef GPT_CORE3_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_UNSPECIFIED
  #undef GPT_CORE3_STOP_SEC_VAR_INIT_ASIL_B_LOCAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_LOCAL_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE3_START_SEC_VAR_INIT_ASIL_B_LOCAL_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_BOOLEAN
  #undef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_BOOLEAN_STARTED
#endif

#ifdef GPT_CORE3_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_BOOLEAN
  #undef GPT_CORE3_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_8
  #undef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_8_STARTED
#endif

#ifdef GPT_CORE3_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_8
  #undef GPT_CORE3_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_8_STARTED
  #endif
#endif

#ifdef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_16
  #undef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_16_STARTED
#endif

#ifdef GPT_CORE3_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_16
  #undef GPT_CORE3_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_16_STARTED
  #endif
#endif

#ifdef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_32
  #undef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_32_STARTED
#endif

#ifdef GPT_CORE3_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_32
  #undef GPT_CORE3_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_32_STARTED
  #endif
#endif

#ifdef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_UNSPECIFIED
  #undef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_UNSPECIFIED_STARTED
#endif

#ifdef GPT_CORE3_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_UNSPECIFIED
  #undef GPT_CORE3_STOP_SEC_VAR_CLEARED_ASIL_B_GLOBAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_GLOBAL_UNSPECIFIED_STARTED
  #endif
#endif

#ifdef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_BOOLEAN
  #undef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_BOOLEAN_STARTED
#endif

#ifdef GPT_CORE3_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_BOOLEAN
  #undef GPT_CORE3_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_BOOLEAN
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_BOOLEAN_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_BOOLEAN_STARTED
  #endif
#endif

#ifdef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_8
  #undef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_8_STARTED
#endif

#ifdef GPT_CORE3_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_8
  #undef GPT_CORE3_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_8
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_8_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_8_STARTED
  #endif
#endif

#ifdef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_16
  #undef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_16_STARTED
#endif

#ifdef GPT_CORE3_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_16
  #undef GPT_CORE3_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_16
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_16_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_16_STARTED
  #endif
#endif

#ifdef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_32
  #undef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_32_STARTED
#endif

#ifdef GPT_CORE3_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_32
  #undef GPT_CORE3_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_32
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_32_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_32_STARTED
  #endif
#endif

#ifdef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_UNSPECIFIED
  #undef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifdef MEMMAP_STARTED
    #error "MemMap error: Section started without stopping of previous section."
  #else
    #define MEMMAP_STARTED
  #endif
  #define GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_UNSPECIFIED_STARTED
#endif

#ifdef GPT_CORE3_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_UNSPECIFIED
  #undef GPT_CORE3_STOP_SEC_VAR_CLEARED_ASIL_B_LOCAL_UNSPECIFIED
  #ifndef MEMMAP_ERROR
    #error "MemMap error: Multiple sections selected."
  #endif
  #undef MEMMAP_ERROR
  #ifndef MEMMAP_STARTED
    #error "MemMap error: Section must be started before stopping."
  #else
    #undef MEMMAP_STARTED
  #endif
  #ifndef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_UNSPECIFIED_STARTED
    #error "MemMap error: Stop section does not match start section."
  #else
    #undef GPT_CORE3_START_SEC_VAR_CLEARED_ASIL_B_LOCAL_UNSPECIFIED_STARTED
  #endif
#endif

/* polyspace-end MISRA2012:20.5 [Justified:Medium] "To realize common memory mapping mechanism." */
/*------------------[MemMap error checking]----------------------------------*/

#if (defined MEMMAP_ERROR) /* to prevent double definition */
#error MEMMAP_ERROR defined, wrong MemMap.h usage
#endif /* if (defined MEMMAP_ERROR) */

/*==================[type definitions]=======================================*/

/*==================[external function declarations]=========================*/

/*==================[internal function declarations]=========================*/

/*==================[external constants]=====================================*/

/*==================[internal constants]=====================================*/

/*==================[external data]==========================================*/

/*==================[internal data]==========================================*/

/*==================[external function definitions]==========================*/

/*==================[internal function definitions]==========================*/

/*==================[end of file]============================================*/
