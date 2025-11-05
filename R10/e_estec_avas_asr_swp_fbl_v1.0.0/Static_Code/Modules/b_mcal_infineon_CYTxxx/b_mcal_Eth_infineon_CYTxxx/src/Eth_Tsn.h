#ifndef ETH_TSNINT_H
#define ETH_TSNINT_H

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

/*==================[inclusions]============================================*/
#include <Eth_GeneralTypes.h>  /* Eth types */
#include <Eth_Cfg.h>           /* Eth config data */

/*==================[macros]================================================*/
/*====== 1588 timer calculation ======*/

/*==================[macro checks]==========================================*/

/*==================[type definitions]======================================*/

/*==================[external function declarations]========================*/

#define ETH_START_SEC_CODE
#include <Eth_MemMap.h>

#if (ETH_GLOBAL_TIME_SUPPORT == STD_ON)
/** \brief Service to add two time stamps.
*
* This service adds two time stamps and returns the result in the first time stamp
* parameter if successful. In case that addition causes an overflow all struct members of the
* result are set to zero.
*
* \param[in,out] TimeStamp1Ptr Pointer to a time stamp for addition. It will return the result
*                                if service is successful or set all struct members to zero if
*                                overflow occurs.
* \param[in] TimeStamp2Ptr Pointer to a time stamp for addition.
* \return E_OK operation successful
*         E_OK operation successful
*/
extern FUNC(Std_ReturnType, ETH_CODE) Eth_TsnTimeStampAdd
(
  P2VAR(Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) TimeStamp1Ptr,
  P2CONST(Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) TimeStamp2Ptr
);

/** \brief Service to subtract two time stamps.
*
* This service subtracts two time stamps and returns the result in the first time stamp
* parameter if successful. In case that subtraction was not successful (negative result) the
* parameters are not changed.
*
* Note: A result can either be positive or negative. If service returns E_NOT_OK the call
*       with swapped parameters will always return E_OK.
*
* \param[in] TimeStampMinuendPtr - Minuend pointer to a time stamp for subtraction.
* \param[in] TimeStampSubtrahendPtr - Subtrahend pointer to a time stamp for subtraction.
* \param[in,out] TimeStampDifferencePtr - Result pointer provides a variable for the result of the
*                                      subtraction.
* \return E_OK Subtraction successful
*         E_NOT_OK operation failed - Result is negative
*/
extern FUNC(Std_ReturnType, ETH_CODE) Eth_TsnTimeStampSub
(
  P2CONST(Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) TimeStampMinuendPtr,
  P2CONST(Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) TimeStampSubtrahendPtr,
  P2VAR(Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) TimeStampDifferencePtr
);


/** \brief Service compare two time stamps.
*
* This service compares two time stamps to detect which one is bigger.
*
* \param[in] TimeStamp1Ptr - First pointer to a time stamp.
* \param[in] TimeStamp2Ptr - Second pointer to a time stamp.
* \return TRUE if TimeStamp1Ptr >= TimeStamp2Ptr
*         FALSE if TimeStamp1Ptr < TimeStamp2Ptr
*/
extern FUNC(boolean, ETH_CODE) Eth_TsnTimeStampIsGreaterOrEqual
(
  P2CONST(Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) TimeStamp1Ptr,
  P2CONST(Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) TimeStamp2Ptr
);

/**
 ** \brief Provide current time
 **
 ** Returns a time value out of the HW registers according to the capability of the HW.
 ** Is the HW resolution is lower than the Eth_TimeStampType resolution resp. range,
 ** than an the remaining bits will be filled with 0.
 ** Important Note: Eth_GetCurrentTime may be called within an exclusive area.
 **
 ** \param[in] CtrlIdx            Index of the addressed ETH controller.
 ** \param[out] timeQualPtr       Quality of HW time stamp, e.g. based on current drift.
 ** \param[out] timeStampPtr      Current time stamp.
 ** \return Std_ReturnType
 ** \retval E_OK Successul
 ** \retval E_NOT_OK Failed
 **
 ** \Reentrancy{Non Reentrant}
 ** \Synchronicity{Synchronous}
 **/
extern FUNC(Std_ReturnType, ETH_CODE) Eth_TsnGetCurrentTime
(
  uint8 CtrlIdx,
  P2VAR(Eth_TimeStampQualType, AUTOMATIC, ETH_APPL_DATA) TimeQualPtr,
  P2VAR(Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) TimeStampPtr
);

/**
 ** \brief Enable to generate the egress time stamp
 **
 ** Activates egress time stamping on a dedicated message object. Some HW does
 ** store once the egress time stamp marker and some HW needs it always before
 ** transmission. There will be no "disable" functionality, due to the fact, that the
 ** message type is always "time stamped" by network design.
 **
 ** \param[in] CtrlIdx            Index of the addresses ETH controller.
 ** \param[in] BufIdx             Index of the message buffer, where application expects egress
 **                               time stamping.
 ** \return void
 **
 ** \Reentrancy{Non Reentrant}
 ** \Synchronicity{Synchronous}
 **/
extern FUNC(void, ETH_CODE) Eth_TsnEnableEgressTimeStamp
(
  uint8 CtrlIdx,
  Eth_BufIdxType BufId
);

/**
 ** \brief Provide egress time stamp of a message object
 **
 ** Reads back the egress time stamp on a dedicated message object.
 ** It must be called within the the context of the TxConfirmation() function.
 **
 ** \param[in] CtrlIdx            Index of the addresses ETH controller.
 ** \param[in] BufIdx             Index of the message buffer, where application expects egress
 **                               time stamping
 ** \param[out] timeQualPtr       Quality of HW time stamp, e.g. based on current drift.
 ** \param[out] timeStampPtr      Current time stamp.
 ** \return Std_ReturnType
 ** \retval E_OK Successul
 ** \retval E_NOT_OK Failed
 **
 ** \Reentrancy{Non Reentrant}
 ** \Synchronicity{Synchronous}
 **/
extern FUNC(void, ETH_CODE) Eth_TsnGetEgressTimeStamp
(
  uint8 CtrlIdx,
  Eth_BufIdxType BufId,
  P2VAR(Eth_TimeStampQualType, AUTOMATIC, ETH_APPL_DATA) TimeQualPtr,
  P2VAR(Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) TimeStampPtr
);

/**
 ** \brief Provide ingress time stamp of a message object
 **
 ** Reads back the ingress time stamp on a dedicated message object.
 ** It must be called within the RxIndication() function.
 **
 ** \param[in] CtrlIdx            Index of the addresses ETH controller.
 ** \param[in] DataPtr            Pointer to the message buffer, where Application expects ingress
 **                               time stamping.
 ** \param[out] timeQualPtr       Quality of HW time stamp, e.g. based on current drift.
 ** \param[out] timeStampPtr      Current time stamp.
 ** \return Std_ReturnType
 ** \retval E_OK Success
 ** \retval E_NOT_OK Failed to read the time stamp.
 **
 ** \Reentrancy{Non Reentrant}
 ** \Synchronicity{Synchronous}
 **/
extern FUNC(void, ETH_CODE) Eth_TsnGetIngressTimeStamp
(
  uint8 CtrlIdx,
  P2CONST(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) DataPtr,
  P2VAR(Eth_TimeStampQualType, AUTOMATIC, ETH_APPL_DATA) TimeQualPtr,
  P2VAR(Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) TimeStampPtr
);

/**
 ** \brief Set of the local time
 **
 ** Allows the Time Slave to adjust the local ETH Reference clock in HW.
 **
 ** \param[in] CtrlIdx            Index of the addresses ETH controller.
 ** \param[in,out] timeOffsetPtr  Offset between time stamp grandmaster and time stamp by local clock
 **                               (OriginTimeStampSync minus IngressTimeStampSync) + Pdelay
 ** \param[in,out] rateRatioPtr   Time elements to calculate and to modify the ratio of the frequency
 **                               of the grandmaster in relation to the frequency of the local clock
 **                               with: ratio = OriginTimeStampDelta / IngressTimeStampDelta
 ** \return void
 **
 ** \Reentrancy{Non Reentrant}
 ** \Synchronicity{Synchronous}
 **/
extern FUNC(void, ETH_CODE) Eth_TsnSetCorrectionTime
(
  uint8 CtrlIdx,
  P2CONST(Eth_TimeIntDiffType, AUTOMATIC, ETH_APPL_DATA) TimeOffsetPtr,
  P2CONST(Eth_RateRatioType, AUTOMATIC, ETH_APPL_DATA) RateRatioPtr
);

/**
 ** \brief Set of global time on the HW
 **
 ** Allows the Time Master to adjust the global ETH Reference clock in HW.
 ** We can use this method to set a global time base on ETH in general or to synchronize the global
 ** ETH time base with another time base, e.g. FlexRay.
 **
 ** \param[in] CtrlIdx            Index of the addresses ETH controller.
 ** \param[in] timeStampPtr       New time stamp
 ** \return Std_ReturnType
 ** \retval E_OK Success
 ** \retval E_NOT_OK Global time could not be set
 **
 ** \Reentrancy{Non Reentrant}
 ** \Synchronicity{Synchronous}
 **/
extern FUNC(Std_ReturnType, ETH_CODE) Eth_TsnSetGlobalTime
(
  uint8 CtrlIdx,
  P2CONST(Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) TimeStampPtr
);

#endif /* (ETH_GLOBAL_TIME_SUPPORT == STD_ON) */


#define ETH_STOP_SEC_CODE
#include <Eth_MemMap.h>
/*==================[internal function declarations]========================*/

/*==================[external constants]====================================*/

/*==================[internal constants]====================================*/

/*==================[external data]=========================================*/

/*==================[internal data]=========================================*/

/*==================[external function definitions]=========================*/

/*==================[internal function definitions]=========================*/

#endif /* ifndef ETH_TSNINT_H */
/*==================[end of file]===========================================*/

