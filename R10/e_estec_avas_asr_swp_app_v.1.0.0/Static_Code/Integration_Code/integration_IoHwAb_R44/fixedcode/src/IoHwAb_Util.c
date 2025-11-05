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
**  SRC-MODULE: IoHwAb_Util.c                                                 **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR INTEGRATION IOHWAB                                    **
**                                                                            **
**  PURPOSE   : provide Mcu dependant function for IOHWAB                     **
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
** 1.1.0     19-Mar-2025  YongEun.Lee       #CP44-17350, CP44-17738           **
** 1.0.0     04-Oct-2024  YongEun.Lee       #CP44-5150, CP44-13753            **
*******************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "IoHwAb_Config.h"
#include "SchM_IoHwAb.h"
#include "IoHwAb_Util.h"

#if ((IOHWAB_USE_ANA_IN == STD_ON) || (IOHWAB_USE_ANA_IN_DIR == STD_ON))
#include "Adc.h"
#endif

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/

/*******************************************************************************
**                      Function Prototypes                                   **
*******************************************************************************/
#if ((IOHWAB_USE_ANA_IN == STD_ON) || (IOHWAB_USE_ANA_IN_DIR == STD_ON))

#define IOHWAB_START_SEC_CODE
#include "MemMap.h"
/* polyspace-begin MISRA-C3:5.9 [Justified:Unset] "Not a defect" */
#if (HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX) || HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX) \
  || HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX) || HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX))
static FUNC(Std_ReturnType, IOHWAB_CODE)IoHwAb_AnaInWaitConvCompleted(const Adc_GroupConfigType * IoHwAb_AdcGroupCfg);
#else
static FUNC(Std_ReturnType, IOHWAB_CODE)IoHwAb_AnaInWaitConvCompleted(uint8 IoHwAb_AdcHwUnitNum);
#endif
#define IOHWAB_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/

/*******************************************************************************
** Function Name        : IoHwAb_AnaInConvCompleted                           **
**                                                                            **
** Service ID           : Not yet defined                                     **
**                                                                            **
** Description          :                                                     **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Reentrant                                           **
**                                                                            **
** Input Parameters     : IoHwAb_AdcHwUnitId                                  **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : IoHwAb_AdcHwUnitNum                                 **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     : none                       **
**                        Function(s) invoked    : none                       **
*******************************************************************************/
#if (IOHWAB_USE_ANA_IN == STD_ON)
/* polyspace +1 CODE-METRIC:calls [Not a defect:Low] "The number of functions depends on MCU" */
FUNC(Std_ReturnType, IOHWAB_CODE) IoHwAb_AnaInConvCompleted(IoHwAb_IndexType ChIdx,
  CONSTP2VAR(IoHwAb_ValueType, AUTOMATIC, IOHWAB_APPL_DATA) Value)
{
  Std_ReturnType LddError = E_OK;
  
  #if !(HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX) || HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX) \
    || HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX) || HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX))
  uint8 LucAdcHwUnitNum;
  #endif
  #if (HWRESOURCE_FAMILY(HWRESOURCE_TC33X) || HWRESOURCE_FAMILY(HWRESOURCE_TC36X) \
  || HWRESOURCE_FAMILY(HWRESOURCE_TC37X) || HWRESOURCE_FAMILY(HWRESOURCE_TC38X) \
  || HWRESOURCE_FAMILY(HWRESOURCE_TC39X) || HWRESOURCE_FAMILY(HWRESOURCE_RH850U2AX))
  uint8 LucAdcHwUnitId;
  #endif /* When Arix, RH850 */

  #if !(HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX) || HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX) \
    || HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX) || HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX))
  LucAdcHwUnitNum = IoHwAb_GaaAnaInInfos[ChIdx].ucAdcHwUnitNum;
  #endif

  #if (HWRESOURCE_FAMILY(HWRESOURCE_TC33X) || HWRESOURCE_FAMILY(HWRESOURCE_TC36X) \
  || HWRESOURCE_FAMILY(HWRESOURCE_TC37X) || HWRESOURCE_FAMILY(HWRESOURCE_TC38X) \
  || HWRESOURCE_FAMILY(HWRESOURCE_TC39X) || HWRESOURCE_FAMILY(HWRESOURCE_RH850U2AX))
  LucAdcHwUnitId = IoHwAb_GaaAnaInInfos[ChIdx].ucAdcHwUnitId;
  #endif /* When Arix, RH850 */

  SchM_Enter_IoHwAb_IoHwAbProtection();
  Adc_StartGroupConversion(IoHwAb_GaaAnaInInfos[ChIdx].ddAdcGroupType);

  #if (HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX) || HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX) \
    || HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX) || HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX)) /* CYTxxx */
  LddError = IoHwAb_AnaInWaitConvCompleted(
  (const Adc_GroupConfigType *) Adc_GetGroupConfig(IoHwAb_GaaAnaInInfos[ChIdx].ddAdcGroupType));
  if (LddError == E_OK)
  {
    IOHWAB_ADC_CONV_PROC((const Adc_GroupConfigType *)Adc_GetGroupConfig(
      IoHwAb_GaaAnaInInfos[ChIdx].ddAdcGroupType));
  }
  else
  {
    Adc_StopGroupConversion(IoHwAb_GaaAnaInInfos[ChIdx].ddAdcGroupType);
  }
  SchM_Exit_IoHwAb_IoHwAbProtection();
  (void)Adc_ReadGroup( IoHwAb_GaaAnaInInfos[ChIdx].ddAdcGroupType, Value);

  #elif (HWRESOURCE_FAMILY(HWRESOURCE_S32K31X) || HWRESOURCE_FAMILY(HWRESOURCE_S32G2X)) /* S32K31x, S32G */ 
  LddError = IoHwAb_AnaInWaitConvCompleted(LucAdcHwUnitNum);
  if(LddError != E_OK)
  {
    Adc_StopGroupConversion(IoHwAb_GaaAnaInDirInfos[ChIdx].ddAdcGroupType);
  }
  SchM_Exit_IoHwAb_IoHwAbProtection();
  (void)Adc_ReadGroup(IoHwAb_GaaAnaInInfos[ChIdx].ddAdcGroupType, Value);

  #elif (HWRESOURCE_FAMILY(HWRESOURCE_VCP3) || HWRESOURCE_FAMILY(HWRESOURCE_AXON)) /* TCC71xx, TCN100x */
  LddError = IoHwAb_AnaInWaitConvCompleted(LucAdcHwUnitNum);
  if(LddError == E_OK)
  {
    IOHWAB_ADC_CONV_PROC(LucAdcHwUnitNum);
  }
  else
  {
    Adc_StopGroupConversion(IoHwAb_GaaAnaInDirInfos[ChIdx].ddAdcGroupType);
  }
  SchM_Exit_IoHwAb_IoHwAbProtection();
  if(LddError == E_OK)
  {
    (void)Adc_ReadGroup(IoHwAb_GaaAnaInInfos[ChIdx].ddAdcGroupType, Value);
  }

  #else/* Aurix, RH850*/
  LddError = IoHwAb_AnaInWaitConvCompleted(LucAdcHwUnitNum);
  IOHWAB_ADC_CONV_PROC(LucAdcHwUnitNum);
  SchM_Exit_IoHwAb_IoHwAbProtection(); 
  if ((Value != NULL_PTR) && (LucAdcHwUnitId < IOHWAB_ADCHWUNIT_MAX_NUM))
  {
    *Value = IoHwAb_GaaAnaInAdcResults.usOneChBuffer[LucAdcHwUnitId];
  }    
  Adc_StopGroupConversion(IoHwAb_GaaAnaInInfos[ChIdx].ddAdcGroupType);
  #endif

  return LddError;
}
#endif /* if (IOHWAB_USE_ANA_IN == STD_ON) */

/*******************************************************************************
** Function Name        : IoHwAb_AnaInDirConvCompleted                        **
**                                                                            **
** Service ID           : Not yet defined                                     **
**                                                                            **
** Description          :                                                     **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Reentrant                                           **
**                                                                            **
** Input Parameters     : IoHwAb_AdcHwUnitId                                  **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : IoHwAb_AdcHwUnitNum                                 **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     : none                       **
**                        Function(s) invoked    : none                       **
*******************************************************************************/
#if (IOHWAB_USE_ANA_IN_DIR == STD_ON)
/* polyspace +1 CODE-METRIC:calls [Not a defect:Low] "The number of functions depends on MCU" */
FUNC(Std_ReturnType, IOHWAB_CODE) IoHwAb_AnaInDirConvCompleted(IoHwAb_IndexType ChIdx)
{
  Std_ReturnType LddError = E_OK;
  #if !(HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX) || HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX) \
    || HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX) || HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX)) 
  uint8 LucAdcHwUnitNum;
  #endif /* When Aurix, RH850, S32K31x, S32G */
  #if (HWRESOURCE_FAMILY(HWRESOURCE_S32K31X) || HWRESOURCE_FAMILY(HWRESOURCE_S32G2X))
  uint8 LucAdcHwUnitId;
  #endif /* When S32K31x, S32G */
  #if (HWRESOURCE_FAMILY(HWRESOURCE_VCP3) || HWRESOURCE_FAMILY(HWRESOURCE_AXON))
  uint8 LucAdcHwUnitId;
  uint8 LucAdcGroupLen;
  #endif /* When TCC71xx, TCN100x */
  #if (HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX) || HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX) \
    || HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX) || HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX)) 
  uint8 LucAdcHwUnitId;
  #endif /* When CYTxxx */

  #if !(HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX) || HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX) \
  || HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX) || HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX)) /* When Aurix, RH850, S32K31x, S32G */
  LucAdcHwUnitNum = IoHwAb_GaaAnaInDirInfos[ChIdx].ucAdcHwUnitNum;
  #endif

  SchM_Enter_IoHwAb_IoHwAbProtection();
  Adc_StartGroupConversion(IoHwAb_GaaAnaInDirInfos[ChIdx].ddAdcGroupType);

  #if (HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX) || HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX) \
    || HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX) || HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX)) /* When CYTxxx */
  LucAdcHwUnitId = IoHwAb_GaaAnaInDirInfos[ChIdx].ucAdcHwUnitId;
  LddError = IoHwAb_AnaInWaitConvCompleted(
  (const Adc_GroupConfigType *) Adc_GetGroupConfig(IoHwAb_GaaAnaInDirInfos[ChIdx].ddAdcGroupType));
  if (LddError == E_OK){
    IOHWAB_ADC_CONV_PROC((const Adc_GroupConfigType *)Adc_GetGroupConfig(
      IoHwAb_GaaAnaInDirInfos[ChIdx].ddAdcGroupType));
  }
  else
  {
    Adc_StopGroupConversion(IoHwAb_GaaAnaInDirInfos[ChIdx].ddAdcGroupType);
  }
  SchM_Exit_IoHwAb_IoHwAbProtection();
  (void)Adc_ReadGroup(IoHwAb_GaaAnaInDirInfos[ChIdx].ddAdcGroupType,
                      IoHwAb_GaaAnaInDirAdcResults[LucAdcHwUnitId]);

  #elif (HWRESOURCE_FAMILY(HWRESOURCE_S32K31X) || HWRESOURCE_FAMILY(HWRESOURCE_S32G2X)) /* When S32K31x, S32G */
  LucAdcHwUnitId = IoHwAb_GaaAnaInDirInfos[ChIdx].ucAdcHwUnitId;
  LddError = IoHwAb_AnaInWaitConvCompleted(LucAdcHwUnitNum);
  if(LddError != E_OK)
  {
    Adc_StopGroupConversion(IoHwAb_GaaAnaInDirInfos[ChIdx].ddAdcGroupType);
  }
  SchM_Exit_IoHwAb_IoHwAbProtection();
  (void)Adc_ReadGroup(IoHwAb_GaaAnaInDirInfos[ChIdx].ddAdcGroupType, IoHwAb_GaaAnaInDirAdcResults[LucAdcHwUnitId]);
  
  #elif (HWRESOURCE_FAMILY(HWRESOURCE_VCP3) || HWRESOURCE_FAMILY(HWRESOURCE_AXON)) /* When TCC71xx, TCN100x */
  LucAdcHwUnitId = IoHwAb_GaaAnaInDirInfos[ChIdx].ucAdcHwUnitId;
  /* TIMS : IM346B-83 */
  /* HW limitation - interrupts occur corresponding to the number of ADC channels */
  LucAdcGroupLen = IoHwAb_GaaAnaInDirInfos[ChIdx].ucAdcGroupLength;
  while (LucAdcGroupLen != 0)
  {
    LddError = IoHwAb_AnaInWaitConvCompleted(LucAdcHwUnitNum);
    if(LddError == E_OK)
    {
      IOHWAB_ADC_CONV_PROC(LucAdcHwUnitNum);
    }
    else
    {
      Adc_StopGroupConversion(IoHwAb_GaaAnaInDirInfos[ChIdx].ddAdcGroupType);
      break;
    }      
    LucAdcGroupLen--;
  }

  SchM_Exit_IoHwAb_IoHwAbProtection();
  if(LddError == E_OK)
  {
    (void)Adc_ReadGroup(IoHwAb_GaaAnaInDirInfos[ChIdx].ddAdcGroupType, IoHwAb_GaaAnaInDirAdcResults[LucAdcHwUnitId]);
  }

  #else /* When Aurix, RH850*/
  LddError = IoHwAb_AnaInWaitConvCompleted(LucAdcHwUnitNum);
  IOHWAB_ADC_CONV_PROC(LucAdcHwUnitNum);
  SchM_Exit_IoHwAb_IoHwAbProtection();
  Adc_StopGroupConversion(IoHwAb_GaaAnaInDirInfos[ChIdx].ddAdcGroupType);
  #endif

  return LddError;
}
#endif /* if (IOHWAB_USE_ANA_IN_DIR == STD_ON) */
/*******************************************************************************
** Function Name        : IoHwAb_AnaInWaitConvCompleted                       **
**                                                                            **
** Service ID           : Not yet defined                                     **
**                                                                            **
** Description          :                                                     **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Reentrancy           : Reentrant                                           **
**                                                                            **
** Input Parameters     : IoHwAb_AdcHwUnitId                                  **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : IoHwAb_AdcHwUnitNum                                 **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     : none                       **
**                        Function(s) invoked    : none                       **
*******************************************************************************/
/* @Trace: SRS_IoHwAb_12339 */
/* @Trace: SWR_IOHWAB_Safety_002 */
/* @Trace: IoHwAb_SUD_API_022 */
#if (HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX) || HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX) \
  || HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX) || HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX))
static FUNC(Std_ReturnType, IOHWAB_CODE)IoHwAb_AnaInWaitConvCompleted(
  const Adc_GroupConfigType * IoHwAb_AdcGroupCfg)
{
  volatile uint16 LulAdcDelayCounter;
  Std_ReturnType LddError;
  volatile uint32 LulAdcChBaseAddress;
  const Adc_ChannelConfigType * LpAdcChConfig;

  LulAdcDelayCounter = IOHWAB_ADC_READDIRECT_MAX_DELAY;
  LddError = (Std_ReturnType)E_OK;
  if (IoHwAb_AdcGroupCfg != NULL_PTR)
  {
    LpAdcChConfig =
      Adc_GetChannelConfig(IoHwAb_AdcGroupCfg->LastLogicalChannelConfigIndex);
    if (LpAdcChConfig != NULL_PTR)
    {
      LulAdcChBaseAddress = LpAdcChConfig->RegisterBase;
    }
    else
    {
      LulAdcChBaseAddress = 0U;
    }
  }
  else 
  {
    LpAdcChConfig = NULL_PTR;
    LulAdcChBaseAddress = 0U;
  }
/* polyspace-begin RTE:NIV [Not a defect:Low] "LulAdcChBaseAddress are assigned value before passing to function" */
/* polyspace-begin MISRA-C3:18.1 [Not a defect:Low] "LulAdcChBaseAddress are checked before passing to function" */
/* polyspace-begin RTE:IDP [Not a defect:Low] "LulAdcChBaseAddress are checked before passing to function" */
  if (LulAdcChBaseAddress != 0U)
  {
    while( IOHWAB_ADC_CONV_COMPLETED(LulAdcChBaseAddress) == 0U )
    {
      if(LulAdcDelayCounter > 0)
      {
        LulAdcDelayCounter--;
      }
      else
      {
        break;
      }
    }

    if (LulAdcDelayCounter == 0U)
    {
      LddError = (Std_ReturnType)E_NOT_OK;
    }
  }
  else
  {
    LddError = (Std_ReturnType)E_NOT_OK;
  }
  return LddError;
}
/* polyspace-end RTE:NIV [Not a defect:Low] "LulAdcChBaseAddress are assigned value before passing to function" */
/* polyspace-end MISRA-C3:18.1 [Not a defect:Low] "LulAdcChBaseAddress are checked before passing to function" */
/* polyspace-end RTE:IDP [Not a defect:Low] "LulAdcChBaseAddress are checked before passing to function" */
#else /* Aurix, RH850, S32K31x, S32G, TCC71xx, TCN100x */
static FUNC(Std_ReturnType, IOHWAB_CODE)IoHwAb_AnaInWaitConvCompleted(uint8 IoHwAb_AdcHwUnitNum)
{
  volatile uint16 LulAdcDelayCounter = IOHWAB_ADC_READDIRECT_MAX_DELAY ;
  Std_ReturnType LddError = (Std_ReturnType)E_OK;
  if (IoHwAb_AdcHwUnitNum < 0xFFU)
  {
    /* polyspace +3 RTE:NIV [Not a defect:Low] "IoHwAb_AdcHwUnitNum are checked before passing to function" */
    /* polyspace +2 MISRA-C3:18.1 [Not a defect:Low] "IoHwAb_AdcHwUnitNum are checked before passing to function" */
    /* polyspace +1 RTE:IDP [Not a defect:Low] "IoHwAb_AdcHwUnitNum are checked before passing to function" */
    while( IOHWAB_ADC_CONV_COMPLETED(IoHwAb_AdcHwUnitNum) == 0U )
    {
      if(LulAdcDelayCounter > 0)
      {
        LulAdcDelayCounter--;
      }
      else
      {
        break;
      }
    }

    if (LulAdcDelayCounter == 0U)
    {
      LddError = (Std_ReturnType)E_NOT_OK;
    }
    /* polyspace +3 RTE:NIV [Not a defect:Low] "IoHwAb_AdcHwUnitNum are checked before passing to function" */
    /* polyspace +2 MISRA-C3:18.1 [Not a defect:Low] "IoHwAb_AdcHwUnitNum are checked before passing to function" */
    /* polyspace +1 RTE:IDP [Not a defect:Low] "IoHwAb_AdcHwUnitNum are checked before passing to function" */
    IOHWAB_ADC_ACKNOWLEDGED(IoHwAb_AdcHwUnitNum);
  }
  else
  {
    LddError = (Std_ReturnType)E_NOT_OK;
  }
  return LddError;
}
#endif

#endif /* ((IOHWAB_USE_ANA_IN == STD_ON) || (IOHWAB_USE_ANA_IN_DIR == STD_ON)) */
/*******************************************************************************
**                      For MISRA-C                                           **
*******************************************************************************/


/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
