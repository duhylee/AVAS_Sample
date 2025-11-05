/**
 * \file
 *
 * \brief AUTOSAR Eth
 *
 * This file contains the implementation of the AUTOSAR
 * module Eth.
 *
 * \version 1.1.0
 *
 * \author Elektrobit Automotive GmbH, 91058 Erlangen, Germany
 *
 * Copyright 2011 - 2024 Elektrobit Automotive GmbH
 * All rights exclusively reserved for Elektrobit Automotive GmbH,
 * unless expressly agreed to otherwise.
 */

/* MISRA-C:2012 Deviation List
 *
 * MISRAC2012-1) Deviated Rule: 2.7 (advisory)
 *   There should be no unused parameters in functions
 *
 *   Reason:
 *   This functions are mostly controller type specific and are usually called from the common layer
 *   via function pointers. It is expected that they contain the defined parameter footprint.
 *   Depending on the type of the controller some parameters could be left unused.
 *
 */

/*==================[inclusions]============================================*/
#define ETH_NO_CFGCLASSMIX_REQUIRED   /* no PBcfg symbolic ids required */

#include <Eth_Int.h>           /* internal module API */
#include <Eth_Tsn.h>           /* Eth time sync network specific functions */
#include <Eth_Mac.h>           /* Eth MAC specific functions */
#include <Eth_Frame.h>         /* Frame handling function used by other sub modules */
#include <Eth_Trace.h>         /* debug and trace macros; must be last */


/*==================[version check]=========================================*/

/*==================[macros]================================================*/
/** \brief 1 second expressed in nanoseconds */
#define ETH_TSN_NS_PER_SEC        1000000000U

/*==================[type definitions]======================================*/

/*==================[external function declarations]========================*/

/*==================[internal function declarations]========================*/

/*==================[external constants]====================================*/

/*==================[internal constants]====================================*/

/*==================[external data]=========================================*/

/*==================[internal data]=========================================*/

/*==================[external function definitions]=========================*/

#define ETH_START_SEC_CODE
#include <Eth_MemMap.h>

#if (ETH_GLOBAL_TIME_SUPPORT == STD_ON)

FUNC(Std_ReturnType, ETH_CODE) Eth_TsnGetCurrentTime
(
  uint8 CtrlIdx,
  P2VAR(Eth_TimeStampQualType, AUTOMATIC, ETH_APPL_DATA) TimeQualPtr,
  P2VAR(Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) TimeStampPtr
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  Std_ReturnType Ret;

  DBG_ETH_TSNGETCURRENTTIME_ENTRY(CtrlIdx,TimeQualPtr,TimeStampPtr);

  Ret = Eth_MacFpLst[pCtrl->MacFpLstIdx].MacGetCurrentTimeFp( CtrlIdx, TimeQualPtr, TimeStampPtr);

  DBG_ETH_TSNGETCURRENTTIME_EXIT(Ret,CtrlIdx,TimeQualPtr,TimeStampPtr);

  return Ret;
}

FUNC(Std_ReturnType, ETH_CODE) Eth_TsnSetGlobalTime
(
  uint8 CtrlIdx,
  P2CONST(Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) TimeStampPtr
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  Std_ReturnType Ret;

  DBG_ETH_TSNSETGLOBALTIME_ENTRY(CtrlIdx,TimeStampPtr);

  Ret = Eth_MacFpLst[pCtrl->MacFpLstIdx].MacSetGlobalTimeFp( CtrlIdx, TimeStampPtr);

  DBG_ETH_TSNSETGLOBALTIME_EXIT(Ret,CtrlIdx,TimeStampPtr);

  return Ret;
}

/* Deviation MISRAC2012-1 <+4> */
FUNC(void, ETH_CODE) Eth_TsnSetCorrectionTime
(
  uint8 CtrlIdx,
  P2CONST(Eth_TimeIntDiffType, AUTOMATIC, ETH_APPL_DATA) TimeOffsetPtr,
  P2CONST(Eth_RateRatioType, AUTOMATIC, ETH_APPL_DATA) RateRatioPtr
)
{
  Eth_TimeStampQualType TSQual;
  Eth_TimeStampType TSAct;
  Std_ReturnType Ret;

  DBG_ETH_TSNSETCORRECTIONTIME_ENTRY(CtrlIdx,TimeOffsetPtr,RateRatioPtr);

  /* the rate ratio correction is not supported */
  TS_PARAM_UNUSED(RateRatioPtr);

  Ret = Eth_TsnGetCurrentTime( CtrlIdx, &TSQual, &TSAct );

  if( E_OK == Ret )
  {
    if( TimeOffsetPtr->sign)
    {
      (void) Eth_TsnTimeStampAdd( &TSAct, &(TimeOffsetPtr->diff) );
      (void) Eth_TsnSetGlobalTime( CtrlIdx, &TSAct );
    }
    else
    {
#if (ETH_DEV_ERROR_DETECT == STD_ON)
      /* check if the neg. correction time is not greater than the actual time */
      if( ! Eth_TsnTimeStampIsGreaterOrEqual( &TSAct, &(TimeOffsetPtr->diff) ) )
      {
        ETH_DET_REPORT_ERROR(ETH_SETCORRECTIONTIME_SVCID, ETH_E_INV_PARAM);
      }
      else
#endif /* ETH_DEV_ERROR_DETECT  */
      {
        Eth_TimeStampType TSDif;
        (void) Eth_TsnTimeStampSub( &TSAct, &(TimeOffsetPtr->diff), &TSDif);
        (void) Eth_TsnSetGlobalTime( CtrlIdx, &TSDif );
      }
    }
  }
#if (ETH_DEV_ERROR_DETECT == STD_ON)
  else
  {
    ETH_DET_REPORT_ERROR(ETH_SETCORRECTIONTIME_SVCID, ETH_E_CRTL_ACCESS_FAILING);
  }
#endif /* ETH_DEV_ERROR_DETECT  */

  DBG_ETH_TSNSETCORRECTIONTIME_EXIT(CtrlIdx,TimeOffsetPtr,RateRatioPtr);

  return;
}

#if (ETH_EGRESS_SUPPORT == STD_ON)
FUNC(void, ETH_CODE) Eth_TsnEnableEgressTimeStamp
(
  uint8 CtrlIdx,
  Eth_BufIdxType BufId
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  Eth_MacBufIdxType BufIdxInt;

  DBG_ETH_TSNENABLEEGRESSTIMESTAMP_ENTRY(CtrlIdx,BufId);

  /* convert BufTxId into internal Tx buf idx */
  ETH_FRAME_BUFTXID_CONV_TXBUFIDX( pCtrl, BufId, BufIdxInt );

#if (ETH_DEV_ERROR_DETECT == STD_ON)
  /* check if the buffer is in right state (was locked and not transmitted already) */
  if( ! Eth_FrameBufBeforTrans( CtrlIdx, BufIdxInt) )
  {
    ETH_DET_REPORT_ERROR(ETH_ENABLEEGRESSTIMESTAMP_SVCID, ETH_E_INV_PARAM);
  }
  else
#endif /* ETH_DEV_ERROR_DETECT  */
  {
    /* Enable flag for egress time stamp */
    Eth_FrameBufTxSetEgress( CtrlIdx, BufIdxInt );
  }

  DBG_ETH_TSNENABLEEGRESSTIMESTAMP_EXIT(CtrlIdx,BufId);

  return;
}

FUNC(void, ETH_CODE) Eth_TsnGetEgressTimeStamp
(
  uint8 CtrlIdx,
  Eth_BufIdxType BufId,
  P2VAR(Eth_TimeStampQualType, AUTOMATIC, ETH_APPL_DATA) TimeQualPtr,
  P2VAR(Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) TimeStampPtr
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  Eth_MacBufIdxType BufIdxInt;

  DBG_ETH_TSNGETEGRESSTIMESTAMP_ENTRY(CtrlIdx,BufId,TimeQualPtr,TimeStampPtr);

  /* convert BufTxId into internal Tx buf idx */
  ETH_FRAME_BUFTXID_CONV_TXBUFIDX( pCtrl, BufId, BufIdxInt );

#if (ETH_DEV_ERROR_DETECT == STD_ON)
  /* check if the buffer is in the right state */
  if( ! Eth_FrameBufReadyForEgress( CtrlIdx, BufIdxInt) )
  {
    ETH_DET_REPORT_ERROR(ETH_GETEGRESSTIMESTAMP_SVCID, ETH_E_INV_PARAM);
    *TimeQualPtr = ETH_INVALID;
  }
  else
#endif /* ETH_DEV_ERROR_DETECT  */
  {
    Eth_MacFpLst[pCtrl->MacFpLstIdx].MacGetEgressTimeStampFp( CtrlIdx, BufIdxInt,
                                                              TimeQualPtr, TimeStampPtr
                                                            );
  }
  DBG_ETH_TSNGETEGRESSTIMESTAMP_EXIT(CtrlIdx,BufId,TimeQualPtr,TimeStampPtr);

  return;
}
#endif /* (ETH_EGRESS_SUPPORT == STD_ON) */


FUNC(void, ETH_CODE) Eth_TsnGetIngressTimeStamp
(
  uint8 CtrlIdx,
  P2CONST(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) DataPtr,
  P2VAR(Eth_TimeStampQualType, AUTOMATIC, ETH_APPL_DATA) TimeQualPtr,
  P2VAR(Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) TimeStampPtr
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  P2VAR(Eth_MacRxInfoType, AUTOMATIC, ETH_APPL_DATA) pBdRxInfo;

  DBG_ETH_TSNGETINGRESSTIMESTAMP_ENTRY(CtrlIdx,DataPtr,TimeQualPtr,TimeStampPtr);

  pBdRxInfo = Eth_FrameBufRxGetRxInfo( CtrlIdx, DataPtr);
  if( NULL_PTR == pBdRxInfo)
  {
    *TimeQualPtr = ETH_INVALID;
  }
  else
  {
    Eth_MacFpLst[pCtrl->MacFpLstIdx].MacGetIngressTimeStampFp
                                                ( CtrlIdx, pBdRxInfo, TimeQualPtr, TimeStampPtr );
  }
  DBG_ETH_TSNGETINGRESSTIMESTAMP_EXIT(CtrlIdx,DataPtr,TimeQualPtr,TimeStampPtr);

  return;
}

FUNC(Std_ReturnType, ETH_CODE) Eth_TsnTimeStampAdd
(
  P2VAR(Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) TimeStamp1Ptr,
  P2CONST(Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) TimeStamp2Ptr
)
{
  Std_ReturnType retval = E_NOT_OK;

  /* ignore overflow, since each nanosecond element should not reach 10^9 */
  uint32 NsSum = TimeStamp1Ptr->nanoseconds + TimeStamp2Ptr->nanoseconds;
  /* calculate seconds sum, overflow detection happens later */
  uint32 SecSum = TimeStamp1Ptr->seconds + TimeStamp2Ptr->seconds;
  /* store carry to add it to the seconds later */
  uint8 NsCarry = ((NsSum / ETH_TSN_NS_PER_SEC) > 0U) ? 1U : 0U;
  /* carry to add it to the high parts of seconds */
  uint8 SecCarry = 0U;

  DBG_ETH_TSNTIMESTAMPADD_ENTRY(TimeStamp1Ptr,TimeStamp2Ptr);

  /* Some important information for this algorithm:
   * If the sum of our (low-)seconds reaches the maximum value but we have a nanoseconds
   * carry we have also an overflow for the seconds.
   * The maximum carry value for the (low-)seconds is always 1.
   * Consider the worst case:
   * Augend: 0xffffffff, Addend: 0xffffffff, Nanoseconds overflow.
   * The sum of Augend and Addend is: 0xfffffffe, so the Nanoseconds can not cause
   * an additional overflow! */

  /* detect if sum of seconds causes an overflow */
  if ((0xffffffffU - TimeStamp1Ptr->seconds) < TimeStamp2Ptr->seconds)
  {
    SecCarry = 1U;
  }

  /* detect if nanoseconds overflow causes an overflow of the seconds */
  if ((SecSum == 0xffffffffU) && (NsCarry == 1U))
  {
    SecCarry = 1U;
  }

  /* check for overflow */
  if ((  (uint32)TimeStamp1Ptr->secondsHi
       + (uint32)TimeStamp2Ptr->secondsHi
       + (uint32)SecCarry
      ) <= (uint32)0xffffU
     )
  {
    /* write back nanosecond part */
    TimeStamp1Ptr->nanoseconds = NsSum % ETH_TSN_NS_PER_SEC;
    /* write back (low-)second part considering the Nanosecond carry */
    TimeStamp1Ptr->seconds = SecSum + NsCarry;
    /* write back (high-)second part
     * Don't consider overflows, this might happen in thousand of years. */
    TimeStamp1Ptr->secondsHi =
        TimeStamp1Ptr->secondsHi
      + TimeStamp2Ptr->secondsHi
      + SecCarry;
    /* no overflow */
    retval = E_OK;
  }
  else
  {
  }
  DBG_ETH_TSNTIMESTAMPADD_EXIT(retval,TimeStamp1Ptr,TimeStamp2Ptr);

  return retval;
}

FUNC(Std_ReturnType, ETH_CODE) Eth_TsnTimeStampSub
(
  P2CONST( Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) TimeStampMinuendPtr,
  P2CONST( Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) TimeStampSubtrahendPtr,
  P2VAR( Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) TimeStampDifferencePtr
)
{
  Std_ReturnType retval = E_NOT_OK;
  /* Difference between the nanoseconds part of Minuend and Subtrahend */
  uint32 NsDiff;
  /* Difference between the seconds part of Minuend and Subtrahend */
  uint32 SecDiff;
  /* Helper variable to take carry value into accound for seconds part */
  uint32 SecSubtrahend;
  /* Helper variable to take carry value into accound for seconds High part */
  uint32 SecHiSubtrahend;
  /* store seconds carry to subtract it to the seconds (high) later */
  uint8 SecCarry;
  /* store nanoseconds carry to subtract it to the seconds later */
  uint8 NsCarry;

  DBG_ETH_TSNTIMESTAMPSUB_ENTRY(TimeStampMinuendPtr,TimeStampSubtrahendPtr,TimeStampDifferencePtr);

  /* Part 1: calculation for nanoseconds part of timestamp */

  /* We need some special arithmetic. Normal underflow is not sufficient.
   * If the subtrahend is bigger than the minuend, calculate from a base value of 10^9 */
  if( TimeStampSubtrahendPtr->nanoseconds > TimeStampMinuendPtr->nanoseconds)
  {
    /* Subtrahend bigger - calculate with underflow */
    NsDiff = (ETH_TSN_NS_PER_SEC + TimeStampMinuendPtr->nanoseconds)
      - TimeStampSubtrahendPtr->nanoseconds;
    NsCarry = 1U;
  }
  else
  {
    NsDiff = TimeStampMinuendPtr->nanoseconds - TimeStampSubtrahendPtr->nanoseconds;
    NsCarry = 0U;
  }

  /* Part 2: calculation for seconds (low) part of timestamp */

  /* Take carry value into account */
  SecSubtrahend = TimeStampSubtrahendPtr->seconds + NsCarry;
  /* underflow of unsigned variables is defined in C */
  SecDiff = TimeStampMinuendPtr->seconds - SecSubtrahend;
  /* check if we had an underflow */
  SecCarry = ( (SecSubtrahend > TimeStampMinuendPtr->seconds) ||
             (SecSubtrahend < TimeStampSubtrahendPtr->seconds)
             ) ? 1U : 0U;

  /* Part 3: calculation for seconds (high) part of timestamp (including error check) */

  /* check for "total" underflow (to avoid negative results) */
  SecHiSubtrahend = (uint32)TimeStampSubtrahendPtr->secondsHi + (uint32)SecCarry;

  if (SecHiSubtrahend <= TimeStampMinuendPtr->secondsHi)
  {
    /* calculation valid - store differenc result to OUT parameter */
    TimeStampDifferencePtr->nanoseconds = NsDiff;
    TimeStampDifferencePtr->seconds = SecDiff;
    TimeStampDifferencePtr->secondsHi = TimeStampMinuendPtr->secondsHi - (uint16)SecHiSubtrahend;
    /* no underflow */
    retval = E_OK;
  }

  DBG_ETH_TSNTIMESTAMPSUB_EXIT(retval,TimeStampMinuendPtr,TimeStampSubtrahendPtr,TimeStampDifferencePtr);

  return retval;
}

FUNC(boolean, ETH_CODE) Eth_TsnTimeStampIsGreaterOrEqual
(
  P2CONST(Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) TimeStamp1Ptr,
  P2CONST(Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) TimeStamp2Ptr
)
{
  boolean Sign;

  DBG_ETH_TSNTIMESTAMPISGREATEROREQUAL_ENTRY(TimeStamp1Ptr,TimeStamp2Ptr);

  if(TimeStamp1Ptr->secondsHi > TimeStamp2Ptr->secondsHi)
  {
    Sign = TRUE;
  }
  else if(TimeStamp1Ptr->secondsHi < TimeStamp2Ptr->secondsHi)
  {
    Sign = FALSE;
  }
  /* TimeStamp1Ptr->secondsHi == TimeStamp2Ptr->secondsHi */
  else if(TimeStamp1Ptr->seconds > TimeStamp2Ptr->seconds)
  {
    Sign = TRUE;
  }
  else if(TimeStamp1Ptr->seconds < TimeStamp2Ptr->seconds)
  {
    Sign = FALSE;
  }
  /* TimeStamp1Ptr->secondsHi == TimeStamp2Ptr->secondsHi */
  /* TimeStamp1Ptr->seconds == TimeStamp2Ptr->seconds */
  else if(TimeStamp1Ptr->nanoseconds > TimeStamp2Ptr->nanoseconds)
  {
    Sign = TRUE;
  }
  else if(TimeStamp1Ptr->nanoseconds < TimeStamp2Ptr->nanoseconds)
  {
    Sign = FALSE;
  }
  else
  {
    /* Time stamps are equal. */
    Sign = TRUE;
  }
  DBG_ETH_TSNTIMESTAMPISGREATEROREQUAL_EXIT(Sign, TimeStamp1Ptr,TimeStamp2Ptr);

  return Sign;
}

#endif /* (ETH_GLOBAL_TIME_SUPPORT == STD_ON) */

#define ETH_STOP_SEC_CODE
#include <Eth_MemMap.h>

/*==================[internal function definitions]=========================*/

/*==================[end of file]===========================================*/

