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
**  SRC-MODULE: IoHwAb_Util.h                                                 **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR INTEGRATION IOHWAB                                    **
**                                                                            **
**  PURPOSE   : Utils for IoHwAb                                              **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: no                                           **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date          By               Description                       **
********************************************************************************
** 1.1.0     25-Feb-2025  YongEun.Lee       #CP44-15609, CP44-17350           **
** 1.0.0     31-May-2024  YongEun.Lee       #CP44-8848                        **
*******************************************************************************/
#ifndef IOHWAB_UTIL_H
#define IOHWAB_UTIL_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "HwResource.h"
#include "IoHwAb.h"

#if ((IOHWAB_USE_ANA_IN == STD_ON) || (IOHWAB_USE_ANA_IN_DIR == STD_ON))

#if (HWRESOURCE_FAMILY(HWRESOURCE_RH850U2AX))
#include "Adc_Cfg.h"
#include ADC_HWIP_PBTYPES_H_FILE
#include "Adc_PBTypes.h"
#include "Adc_LLDriver.h"
#elif (HWRESOURCE_FAMILY(HWRESOURCE_TC33X) || HWRESOURCE_FAMILY(HWRESOURCE_TC36X) \
    || HWRESOURCE_FAMILY(HWRESOURCE_TC37X) || HWRESOURCE_FAMILY(HWRESOURCE_TC38X) \
    || HWRESOURCE_FAMILY(HWRESOURCE_TC39X))
#include "IfxPort_reg.h"
#include "IfxSrc_reg.h"

#elif (HWRESOURCE_FAMILY(HWRESOURCE_S32G2X))
#include "StdRegMacros.h"
#include "Adc.h"

#elif (HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX) || HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX) \
    || HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX) || HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX))
#include "Adc_Data.h"
#include "Adc_Internal.h"
#elif (HWRESOURCE_FAMILY(HWRESOURCE_VCP3))
#include "Adc_Target.h"
#elif (HWRESOURCE_FAMILY(HWRESOURCE_AXON))
#include "Adc_Target.h"
#endif

#endif /* ((IOHWAB_USE_ANA_IN == STD_ON) || (IOHWAB_USE_ANA_IN_DIR == STD_ON)) */

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/

/*******************************************************************************
**                      Mcu Dependent Macros                                  **
*******************************************************************************/
/* polyspace:begin<MISRA-C:11.3:Not a defect:Justify with annotations> No Impact of this rule violation */
/* polyspace:begin<MISRA-C:19.7:Not a defect:Justify with annotations> No Impact of this rule violation */
/* polyspace-begin MISRA-C3:10.7 [Justified:Low] "Validated by test cases. It works as intended." */

/*******************************************************************************
**                              Adc Util                                      **
*******************************************************************************/
#if ((IOHWAB_USE_ANA_IN == STD_ON) || (IOHWAB_USE_ANA_IN_DIR == STD_ON))

/* Renesas RH850U2A */
#if (HWRESOURCE_FAMILY(HWRESOURCE_RH850U2AX))

#define IOHWAB_NOP()            do{__asm("nop");}\
while(0)

/* EIC227 : SG0 end interrupt control*/
#define IOHWAB_ADC_CONV_BASE_ADDRESS 0xFFF801C6ul

/* Incase of INT sequence */
/* SG0 only for AdcReadDirect */
#define IOHWAB_ADC_CONV_COMPLETED(ADC_HWUNIT_NUM) \
(uint32)((*(volatile uint16*)(IOHWAB_ADC_CONV_BASE_ADDRESS + (0xCul*(ADC_HWUNIT_NUM))))&(0x1000u))

#define IOHWAB_ADC_ACKNOWLEDGED(ADC_HWUNIT_NUM) \
do{(((*(volatile uint16*)(IOHWAB_ADC_CONV_BASE_ADDRESS + (0xCul*(ADC_HWUNIT_NUM)))))&=( (uint16)0xEFFFu ));}\
while(0)

#define IOHWAB_ADC_CONV_PROC(ADC_HWUNIT_NUM)  do{Adc_Isr( (uint8)(ADC_HWUNIT_NUM), (uint8)(ADC_HWUNIT_NUM) );}\
while(0)

/* TC38X, TC39X */
#elif (HWRESOURCE_FAMILY(HWRESOURCE_TC33X) || HWRESOURCE_FAMILY(HWRESOURCE_TC36X) \
    || HWRESOURCE_FAMILY(HWRESOURCE_TC37X) || HWRESOURCE_FAMILY(HWRESOURCE_TC38X) \
    || HWRESOURCE_FAMILY(HWRESOURCE_TC39X))

#define IOHWAB_NOP()            __nop()
#define IOHWAB_ADC_CONV_BASE_ADDRESS 0xF0038670u
#define IOHWAB_ADC_CONV_COMPLETED(ADC_HWUNIT_NUM) \
(((uint32)(*(volatile uint32*)(IOHWAB_ADC_CONV_BASE_ADDRESS + (0x10u*(ADC_HWUNIT_NUM)))))&(((uint32)1U)<<24))
#define IOHWAB_ADC_ACKNOWLEDGED(ADC_HWUNIT_NUM) \
do{(((*(volatile uint32*)(IOHWAB_ADC_CONV_BASE_ADDRESS + (0x10u*(ADC_HWUNIT_NUM)))))|=(((uint32)1U)<<25));}\
while(0)
#define IOHWAB_ADC_CONV_PROC(ADC_HWUNIT_NUM)  do{Adc_RS0EventInterruptHandler(ADC_HWUNIT_NUM);}\
while(0)

/* NXP S32G2X */
#elif (HWRESOURCE_FAMILY(HWRESOURCE_S32G2X))
#define IOHWAB_NOP()            do { \
                                  __asm("  nop"); \
                                }while(0)
#define IOHWAB_ADC_BASE         (0x401F8000u)
#define IOHWAB_ADC_ISR_OFFSET   (0x00000010u)
#define IOHWAB_ADC_ISR_ADDRESS  (IOHWAB_ADC_BASE + IOHWAB_ADC_ISR_OFFSET)
#define IOHWAB_ADC_HWUNIT_OFFSET (0x000F0000u)

#define IOHWAB_ADC_CONV_COMPLETED(ADC_HWUNIT_NUM) (((uint32)(*(volatile uint32*)((IOHWAB_ADC_ISR_ADDRESS) + (IOHWAB_ADC_HWUNIT_OFFSET*(ADC_HWUNIT_NUM)))))&(((uint32)1U)<<0))

#if (ADC_SW_MAJOR_VERSION >= 2)
#define IOHWAB_ADC_ACKNOWLEDGED(ADC_HWUNIT_NUM) do { if((uint8)(ADC_HWUNIT_NUM) != (uint8)0) {}} while(0)
#else
#define IOHWAB_ADC_ACKNOWLEDGED(ADC_HWUNIT_NUM) do { \
                                                  (((*(volatile uint32*)(IOHWAB_ADC_ISR_ADDRESS + (IOHWAB_ADC_HWUNIT_OFFSET*(ADC_HWUNIT_NUM)))))|=(((uint32)1U)<<0)); \
                                                } while(0)
#endif /* end of if(ADC_SW_MAJOR_VERSION >= 2) */

/* NXP S32K31X */
#elif (HWRESOURCE_FAMILY(HWRESOURCE_S32K31X))
#define IOHWAB_NOP()            do { \
                                  __asm("  nop"); \
                                }while(0)

#define IOHWAB_ADC_BASE         (0x400A0000u)
#define IOHWAB_ADC_ISR_OFFSET   (0x00000010u)
#define IOHWAB_ADC_ISR_ADDRESS  (IOHWAB_ADC_BASE + IOHWAB_ADC_ISR_OFFSET)
#define IOHWAB_ADC_HWUNIT_OFFSET (0x00004000u)

#define IOHWAB_ADC_CONV_COMPLETED(ADC_HWUNIT_NUM) (((uint32)(*(volatile uint32*)((IOHWAB_ADC_ISR_ADDRESS) + (IOHWAB_ADC_HWUNIT_OFFSET*(ADC_HWUNIT_NUM)))))&(((uint32)1U)<<0))

#define IOHWAB_ADC_ACKNOWLEDGED(ADC_HWUNIT_NUM)

/* Cypress CYTXXX */
#elif (HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX) || HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX) \
    || HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX) || HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX))
#define IOHWAB_ADC_CONV_PROC(ADC_HWUNIT_NUM)  do{Adc_IsrGroupConversionFinished(ADC_HWUNIT_NUM);}\
while(0)

#define IOHWAB_ADC_CONV_COMPLETED(IOHWAB_ADC_BASE_ADDRESS) ((uint32)( (*(volatile uint32*)((IOHWAB_ADC_BASE_ADDRESS) + 0x1CUL)) & (uint32)0x00000001U ))

 /* Telechips TCC71xx */
#elif (HWRESOURCE_FAMILY(HWRESOURCE_VCP3))
#define IOHWAB_NOP()            do { \
                                  __asm("  nop"); \
                                }while(0)

#define IOHWAB_ADC_BASE               (0xC0458100u)
#define IOHWAB_ADC_ISR_OFFSET         (0x00000014u)
#define IOHWAB_ADC_ISR_ADDRESS        (IOHWAB_ADC_BASE + IOHWAB_ADC_ISR_OFFSET)
#define IOHWAB_ADC_HWUNIT_OFFSET      (0x00002000u)

/* check conversion status via ADCD_INTR_GR */
#define IOHWAB_ADC_CONV_COMPLETED(ADC_HWUNIT_NUM) ((uint32)(*(volatile uint32*)((IOHWAB_ADC_ISR_ADDRESS) + (IOHWAB_ADC_HWUNIT_OFFSET*(ADC_HWUNIT_NUM)))))

/* acknowlodge interrupt via ADCD_INT_CLR_GR */
/* clear 0~15 bit */
/* Acknowledged excuted in Adc Isr */
#define IOHWAB_ADC_ACKNOWLEDGED(ADC_HWUNIT_NUM)

#define IOHWAB_ADC_CONV_PROC(ADC_HWUNIT_NUM) do { \
  if ((ADC_HWUNIT_NUM) == (uint8)(0)) { \
    ISR_Adc0_Module_Isr(); \
  } else if ((ADC_HWUNIT_NUM) == (uint8)(1)) { \
    ISR_Adc1_Module_Isr(); \
  } \
} while(0)

/* Telechips TCN100x */
#elif (HWRESOURCE_FAMILY(HWRESOURCE_AXON))
#define IOHWAB_NOP()            do { \
                                __asm("  nop"); \
                            }while(0)

#define IOHWAB_ADC_BASE               (0x4A400000)
#define IOHWAB_ADC_ISR_OFFSET         (0x00000004u)
#define IOHWAB_ADC_ISR_ADDRESS        (IOHWAB_ADC_BASE + IOHWAB_ADC_ISR_OFFSET)

#define IOHWAB_ADC_CONV_COMPLETED(ADC_HWUNIT_NUM) ((uint32)(*(volatile uint32*)(IOHWAB_ADC_ISR_ADDRESS))&(((uint32)1U)<<0))
#define IOHWAB_ADC_ACKNOWLEDGED(ADC_HWUNIT_NUM)
#define IOHWAB_ADC_CONV_PROC(ADC_HWUNIT_NUM) do { \
  if ((ADC_HWUNIT_NUM) == (uint8)(0)) { \
    ISR_Adc0_Module_Isr(); \
  } \
} while(0)
#endif

#endif /* ((IOHWAB_USE_ANA_IN == STD_ON) || (IOHWAB_USE_ANA_IN_DIR == STD_ON)) */

/*******************************************************************************
**                      Function Prototypes                                   **
*******************************************************************************/

#define IOHWAB_START_SEC_CODE
#include "MemMap.h"
#if (IOHWAB_USE_ANA_IN == STD_ON) 
extern FUNC(Std_ReturnType, IOHWAB_CODE) IoHwAb_AnaInConvCompleted(IoHwAb_IndexType ChIdx,
CONSTP2VAR(IoHwAb_ValueType, AUTOMATIC, IOHWAB_APPL_DATA) Value);
#endif
#if (IOHWAB_USE_ANA_IN_DIR == STD_ON) 
extern FUNC(Std_ReturnType, IOHWAB_CODE) IoHwAb_AnaInDirConvCompleted(IoHwAb_IndexType ChIdx);
#endif
#define IOHWAB_STOP_SEC_CODE
#include "MemMap.h"


/*******************************************************************************
**                      For MISRA-C                                           **
*******************************************************************************/
#define IOHWAB_UNUSED(x) do { if((uint32)(x) != (uint32)0) {}} while(0)
#define IOHWAB_UNUSED_PTR(x) do { if((x) != NULL_PTR) {}} while(0)
/* polyspace:end<MISRA-C:19.7:Not a defect:Justify with annotations> No Impact of this rule violation */
/* polyspace:end<MISRA-C:11.3:Not a defect:Justify with annotations> No Impact of this rule violation */
/* polyspace-end MISRA-C3:10.7 [Justified:Low] "Validated by test cases. It works as intended." */
#endif /* IOHWAB_UTIL_H */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
