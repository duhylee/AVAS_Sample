#ifndef ETH_FRAMEINT_H
#define ETH_FRAMEINT_H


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
 * MISRAC2012-1) Deviated Rule: 20.7 (required)
 *   Expressions resulting from the expansion of macro parameters shall be enclosed in parentheses.
 *
 *   Reason:
 *   The AUTOSAR compiler abstraction requires these definitions in this way. Declarations,
 *   function arguments and function return value cannot be enclosed in parentheses due to C
 *   syntax.
 */

/*==================[inclusions]============================================*/
#include <Eth_Types.h>
#include <Eth_TypesInt.h>
#include <Eth_Mac.h>

/*==================[macros]================================================*/
/** \brief Macro to indicate no Rx buffer index (valid buffer indexes are 0..0xFFFE) */
#define ETH_FRAME_BUF_IDX_RX_NONE 0xFFFFU
/** \brief Macro to indicate no Rx queue index (valid rx queue indexes are 0..0xFE) */
#define ETH_FRAME_QUE_RX_IDX_NONE 0xFFU
/** \brief Macro to indicate no Tx buffer descriptor queue index (valid values are 0..0xFE) */
#define ETH_FRAME_QUE_TX_BD_IDX_NONE 0xFFU

/** \brief Declaration of start and end index for QueTxBd  */
#define ETH_FRAME_CONST_QUETXBDIDX( pCtrl) \
  const uint8 QueTxBdNo = (pCtrl)->QueTxBdNo; \
  const uint8 QueTxBdIdxStart = (pCtrl)->OffsetQueTxBdIdx; \
  const uint8 QueTxBdIdxEnd = QueTxBdIdxStart + QueTxBdNo;
/** \brief Declaration of start, end and best effort index for QueTxBd  */
#define ETH_FRAME_CONST_QUETXBDBEIDX( pCtrl) \
  ETH_FRAME_CONST_QUETXBDIDX( pCtrl) \
  const uint8 QueTxBdBeIdx = (pCtrl)->QueTxBdBeIdx;

/** \brief Declaration of start and end index for QueTxBuf  */
#define ETH_FRAME_CONST_QUETXBUFIDX( pCtrl) \
  const uint8 QueTxBufNo = (pCtrl)->QueTxBufNo; \
  const uint8 QueTxBufIdxStart = (pCtrl)->OffsetQueTxBufIdx; \
  const uint8 QueTxBufIdxEnd = QueTxBufIdxStart + QueTxBufNo;
/** \brief Declaration of start, end and best effort index for QueTxBuf  */
#define ETH_FRAME_CONST_QUETXBUFBEIDX( pCtrl) \
  ETH_FRAME_CONST_QUETXBUFIDX( pCtrl) \
  const uint8 QueTxBufBeIdx = (pCtrl)->QueTxBufBeIdx;

/** \brief Declaration of start and end index for QueRx  */
#define ETH_FRAME_CONST_QUERXIDX( pCtrl) \
  const uint8 QueRxNo = (pCtrl)->QueRxNo; \
  const uint8 QueRxIdxStart = (pCtrl)->OffsetQueRxIdx; \
  const uint8 QueRxIdxEnd = QueRxIdxStart + QueRxNo;
/** \brief Declaration of start, end and best effort index for QueRx  */
#define ETH_FRAME_CONST_QUERXBEIDX( pCtrl) \
  ETH_FRAME_CONST_QUERXIDX( pCtrl) \
  const uint8 QueRxBeIdx = (pCtrl)->QueRxBeIdx;

/** \brief Declaration of start and end index for RxBdIdx of provided rx queue.  */
#define ETH_FRAME_CONST_BDRXIDX( pQueRx) \
  const uint16 BdRxNo = (pQueRx)->RxBdTotal; \
  const uint16 BdRxIdxStart = (pQueRx)->OffsetBdRxIdx; \
  const uint16 BdRxIdxEnd = BdRxIdxStart + BdRxNo;

/*==================[macro checks]==========================================*/
/** \brief Convert of internal RxBuf idx (contains offset) into relative RxBufIdx */
#define ETH_FRAME_BUFRXIDX_CONV_REL( pQueRx, BufRxIdx, BufRxIdxRel ) \
  do                                                               \
  {                                                                \
    (BufRxIdxRel) = ((BufRxIdx) - (pQueRx)->OffsetBufRxIdx) ;   \
  } while( 0U )

/** \brief Convert of internal TxBuf idx (contains offset) into relative TxBufIdx */
#define ETH_FRAME_BUFTXIDX_CONV_REL( pQueTxBuf, BufTxIdx, BufTxIdxRel ) \
  do                                                               \
  {                                                                \
    (BufTxIdxRel) = ((BufTxIdx) - (pQueTxBuf)->OffsetBufTxIdx) ;   \
  } while( 0U )

/** \brief Convert of internal TxBuf idx (contains offset) into TxBufId (used on API) */
#define ETH_FRAME_BUFTXIDX_CONV_BUFTXID( pCtrl, BufTxIdxInt, BufTxId ) \
  do                                                               \
  {                                                                \
    (BufTxId) = ((Eth_BufIdxType) (BufTxIdxInt)) - ((Eth_BufIdxType) (pCtrl)->OffsetBufId) ;  \
  } while( 0U )

/** \brief Convert of relative RxBuf idx into internal RxBufIdx (contains offset) */
#define ETH_FRAME_BUFRXIDX_CONV_INT( pQueRx, BufRxIdxRel, BufRxIdx ) \
  do                                                                    \
  {                                                                     \
    (BufRxIdx) = (BufRxIdxRel) + (pQueRx)->OffsetBufRxIdx ;             \
  } while( 0U )

/** \brief Convert of relative TxBuf id (used on API) into internal TxBufIdx (contains offset) */
#define ETH_FRAME_BUFTXID_CONV_TXBUFIDX( pCtrl, BufTxId, BufTxIdxInt ) \
  do                                                               \
  {                                                                \
    (BufTxIdxInt) = (Eth_MacBufIdxType) ((BufTxId) + (pCtrl)->OffsetBufId); \
  } while( 0U )
/*==================[type definitions]======================================*/

/*==================[external function declarations]========================*/

#define ETH_START_SEC_CODE
#include <Eth_MemMap.h>

/** \brief Buffer before transmit
*
* This function checks if the provided tx buffer is in the state before transmit.
* (buffer was requested by Eth_ProvideTxBuffer but no Eth_Transmit was called).
*
* \param[in] CtrlIdx Controller index.
* \param[in] BufTxIdxInt Internal index of the tx buffer
* \retval TRUE Buffer is in the state before transmission.
* \retval FALSE Buffer is not in the state before transmission.
*/
extern FUNC(boolean, ETH_CODE) Eth_FrameBufBeforTrans
(
  uint8 CtrlIdx,
  uint16 BufTxIdxInt
);

#if (ETH_GLOBAL_TIME_SUPPORT == STD_ON)
#if (ETH_EGRESS_SUPPORT == STD_ON)
/** \brief Buffer set egress time stamp
*
* This function set the request to get egress time stamp should be recorded for this buffer.
*
* \param[in] CtrlIdx Controller index.
* \param[in] BufTxIdxInt Internal index of the tx buffer
*/
extern FUNC(void, ETH_CODE) Eth_FrameBufTxSetEgress
(
  uint8 CtrlIdx,
  uint16 BufTxIdxInt
);

#if (ETH_DEV_ERROR_DETECT == STD_ON)
/** \brief Buffer ready for egress time stamp
*
* This function checks if the buffer is in the right state to get the egress time stamp.
*
* \param[in] CtrlIdx Controller index.
* \param[in] BufTxIdxInt Internal index of the tx buffer
* \retval TRUE Buffer is in the state to request the egress time stamp.
* \retval FALSE Buffer is not in the state to request the egress time stamp.
*/
extern FUNC(boolean, ETH_CODE) Eth_FrameBufReadyForEgress
(
  uint8 CtrlIdx,
  uint16 BufTxIdxInt
);
#endif /* ETH_DEV_ERROR_DETECT && ETH_EGRESS_SUPPORT */
#endif /* (ETH_EGRESS_SUPPORT == STD_ON) */
#endif /* (ETH_GLOBAL_TIME_SUPPORT == STD_ON) */

#if (ETH_GLOBAL_TIME_SUPPORT == STD_ON) || (ETH_BDRRX_RETRANS == STD_ON)
/** \brief Frame buffer rx get Rx info
*
* This function checks the provided DataPtr and returns the the address of the related Rx info
* which is used for the EthIf_RxIndication handling.
*
* \param[in] CtrlIdx Controller index.
* \param[in] pData Actual data pointer to the received Rx frame.
* \retval NULL_PTR The provided data pointer is not valid
* \retval Address of the related Rx info
*/
extern FUNC_P2VAR( Eth_MacRxInfoType, AUTOMATIC, ETH_CODE) Eth_FrameBufRxGetRxInfo
(
  uint8 CtrlIdx,
  P2CONST(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) pData
);
#endif /* (ETH_GLOBAL_TIME_SUPPORT == STD_ON) || (ETH_BDRRX_RETRANS == STD_ON) */

#if (ETH_BDRRX_RETRANS == STD_ON)
/** \brief Frame buffer rx buffer release
*
* This function releases a rx buffer.
*
* \param[in] CtrlIdx Controller index
* \param[in] QueRxIdx Queue Rx index
* \param[in] BufRxIdx Buffer rx index
*/
extern FUNC(void, ETH_CODE) Eth_FrameBufRxBufRelease
(
  const uint8 CtrlIdx,
  const uint8 QueRxIdx,
  const uint16 BufRxIdx
);

#endif /* (ETH_BDRRX_RETRANS == STD_ON) */

#if (ETH_QOS_SUPPORT == STD_ON)
/** \brief Get the frame length of tx buffer
*
* This function returns the frame length of the provided tx buffer.
*
* \param[in] CtrlIdx - Controller index.
* \param[in] BufTxIdxInt - Tx buffer index internal
* \retval frame length in bytes
*/
extern FUNC(uint16, ETH_CODE) Eth_FrameBufGetFrameLen
(
  uint8 CtrlIdx,
  uint16 BufTxIdxInt
);
#endif /* (ETH_QOS_SUPPORT == STD_ON) */

/**
 ** \brief Initialize Ethernet Driver
 **
 ** Initializes the Ethernet Driver.
 **
 ** \param[in] PBCfgPtr Pointer to the implementation specific structure.
 ** \return void
 **
 ** \ServiceID{0x01}
 ** \Reentrancy{Non Reentrant}
 ** \Synchronicity{Synchronous}
 **/
extern FUNC(void, ETH_CODE) Eth_FrameInit
(
  P2CONST(Eth_ConfigType, AUTOMATIC, ETH_APPL_CONST) CfgPtr
);

/**
 ** \brief Mii initialization
 **
 ** Initializes the Mii interface between controller and transceiver.
 **
 ** \param[in] CtrlIdx Index of the controller within the context of the Ethernet Driver.
 ** \return Std_ReturnType
 ** \retval E_OK In case of successful call of the function.
 ** \retval E_NOT_OK In case of unsuccessful call of the function.
 **
 ** \Reentrancy{Non Reentrant}
 ** \Synchronicity{Synchronous}
 **/
extern FUNC(Std_ReturnType, ETH_CODE) Eth_FrameMiiInit
(
  uint8 CtrlIdx
);

/**
 ** \brief Controller initialization
 **
 ** Initializes the HW controller.
 **
 ** \param[in] CtrlIdx Index of the addresses Eth controller.
 ** \return Std_ReturnType
 ** \retval E_OK Controller initialized correctly.
 ** \retval E_NOT_OK Controller could not be initialized.
 **
 ** \Reentrancy{Non Reentrant}
 ** \Synchronicity{Synchronous}
 **/
extern FUNC(Std_ReturnType, ETH_CODE) Eth_FrameControllerInit
(
  uint8 CtrlIdx
);

/**
 ** \brief Set Controller mode
 **
 ** Enables / disables the indexed controller.
 **
 ** \param[in] CtrlIdx Index of the controller within the context of the Ethernet Driver.
 ** \param[in] CtrlMode
 **                     - ETH_MODE_DOWN: disable the controller.
 **                     - ETH_MODE_ACTIVE: enable the controller.
 ** \return Std_ReturnType
 ** \retval E_OK Success
 ** \retval E_NOT_OK Controller mode could not be changed.
 **
 ** \Reentrancy{Non Reentrant}
 ** \Synchronicity{Asynchronous}
 **/
extern FUNC(Std_ReturnType, ETH_CODE) Eth_FrameSetControllerMode
(
  uint8 CtrlIdx,
  Eth_ModeType CtrlMode
);

/**
 ** \brief Get MAC source address
 **
 ** Obtains the physical source address used by the indexed controller.
 **
 ** \param[in] CtrlIdx Index of the controller within the context of the Ethernet Driver.
 ** \param[out] PhysAddrPtr Physical source address (MAC address) in network byte order.
 ** \return void
 **
 ** \Reentrancy{Non Reentrant}
 ** \Synchronicity{Synchronous}
 **/
extern FUNC(void, ETH_CODE) Eth_FrameGetPhysAddr
(
  uint8 CtrlIdx,
  P2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) PhysAddrPtr
);

/**
 ** \brief Set MAC source address
 **
 ** Sets the physical source address used by the indexed controller.
 **
 ** \param[in] CtrlIdx Index of the controller within the context of the Ethernet Driver.
 ** \param[in] PhysAddrPtr Pointer to memory containin the physical source address (MAC address) in network byte order.
 ** \return void
 **
 ** \Reentrancy{Non Reentrant for the same CtrlIdx\, Reentrant for different CtrlIdx}
 ** \Synchronicity{Synchronous}
 **/
extern FUNC(void, ETH_CODE) Eth_FrameSetPhysAddr
(
    uint8 CtrlIdx,
    P2CONST(uint8, AUTOMATIC, ETH_APPL_DATA) PhysAddrPtr
);

#if (ETH_ANY_MII_SUPPORT == STD_ON)
/**
 ** \brief Write to the Mii interface
 **
 ** Configures a transceiver register or triggers a function offered by the receiver.
 **
 ** \param[in] CtrlIdx Index of the controller within the context of the Ethernet Driver.
 ** \param[in] TrcvIdx Index of the transceiver on the MII.
 ** \param[in] RegIdx Index of the transceiver register on the MII.
 ** \param[in] RegVal Value to be written into the indexed register.
 ** \return Eth_ReturnType
 ** \retval ETH_OK MII register written.
 ** \retval ETH_E_NOT_OK MII register write failure.
 ** \retval ETH_E_NO_ACCESS Ethernet transceiver access failure.
 **
 ** \Reentrancy{Non Reentrant}
 ** \Synchronicity{Synchronous}
 **/
extern FUNC(Eth_ReturnType, ETH_CODE) Eth_FrameWriteMii
(
  uint8 CtrlIdx,
  uint8 TrcvIdx,
  uint8 RegIdx,
  uint16 RegVal
);

/**
 ** \brief Read from the Mii interface
 **
 ** Reads a transceiver register.
 **
 ** \param[in] CtrlIdx Index of the controller within the context of the Ethernet Driver.
 ** \param[in] TrcvIdx Index of the transceiver on the MII.
 ** \param[in] RegIdx Index of the transceiver register on the MII.
 ** \param[out] RegValPtr Filled with the register content of the indexed register.
 ** \return Eth_ReturnType
 ** \retval ETH_OK MII register read.
 ** \retval ETH_E_NOT_OK MII register read failure.
 ** \retval ETH_E_NO_ACCESS Ethernet transceiver access failure.
 **
 ** \Reentrancy{Non Reentrant}
 ** \Synchronicity{Synchronous}
 **/
extern FUNC(Eth_ReturnType, ETH_CODE) Eth_FrameReadMii
(
  uint8 CtrlIdx,
  uint8 TrcvIdx,
  uint8 RegIdx,
  P2VAR(uint16, AUTOMATIC, ETH_APPL_DATA) RegValPtr
);
#endif /* ETH_ANY_MII_SUPPORT == STD_ON */

#if (ETH_ANY_MMD_SUPPORT == STD_ON)
/**
 ** \brief Write to the Mii interface using Clause 45
 **
 ** Writes into a Clause 45 register offered by the transceiver.
 **
 ** \param[in] CtrlIdx Index of the controller within the context of the Ethernet Driver.
 ** \param[in] TrcvIdx Index of the transceiver on the MII.
 ** \param[in] Mmd Index of the MDIO Manageable Device (MMD) on the MII.
 ** \param[in] RegAdress Address of the transceiver register on the MMD.
 ** \param[in] RegVal Value to be written into the addressed register.
 ** \return Std_ReturnType
 ** \retval E_OK Service accepted
 ** \retval E_NOT_OK Service denied
 **
 ** \Reentrancy{Non Reentrant}
 ** \Synchronicity{Synchronous}
 **/
extern FUNC(Std_ReturnType, ETH_CODE) Eth_FrameWriteMmd
(
  uint8 CtrlIdx,
  uint8 TrcvIdx,
  uint8 Mmd,
  uint16 RegAddress,
  uint16 RegVal
);

/**
 ** \brief Read from the Mii interface using Clause 45
 **
 ** Reads a transceiver register using Clause 45.
 **
 ** \param[in] CtrlIdx Index of the controller within the context of the Ethernet Driver.
 ** \param[in] TrcvIdx Index of the transceiver on th MII.
 ** \param[in] Mmd Index of the MDIO Manageable Device (MMD) on the MII.
 ** \param[in] RegAddress Address of the transceiver register on the MMD.
 ** \param[out] RegValPtr Filled with the register content of the addressed register.
 ** \return Std_ReturnType
 ** \retval E_OK Service accepted
 ** \retval E_NOT_OK Service denied
 **
 ** \Reentrancy{Non Reentrant}
 ** \Synchronicity{Synchronous}
 **/
extern FUNC(Std_ReturnType, ETH_CODE) Eth_FrameReadMmd
(
  uint8 CtrlIdx,
  uint8 TrcvIdx,
  uint8 Mmd,
  uint16 RegAddress,
  P2VAR(uint16, AUTOMATIC, ETH_APPL_DATA) RegValPtr
);
#endif /* (ETH_ANY_MMD_SUPPORT == STD_ON) */

/**
 ** \brief Reads the state of a counter of the controller
 **
 ** Reads the value of a counter specified with its memory offset.
 ** The meaning of these values is described at Eth_CounterType.
 **
 ** \param[in] CtrlIdx Index of the controller within the context of the Ethernet Driver.
 ** \param[in] CtrlOffs Memory offset of the counter. The offset is controller specific.
 ** \param[out] CtrValPtr Counter value according to IETF RFC 1757, RFC 1643 and RFC 2233.
 ** \return void
 **
 ** \Reentrancy{Non Reentrant}
 ** \Synchronicity{Synchronous}
 **/
extern FUNC(void, ETH_CODE) Eth_FrameGetCounterState
(
  uint8 CtrlIdx,
  uint16 CtrOffs,
  P2VAR(uint32, AUTOMATIC, ETH_APPL_DATA) CtrValPtr
);

/* Deviation MISRAC2012-1 <START> */
/**
 ** \brief Provide a buffer for transmission
 **
 ** Provides access to a transmit buffer of the FIFO related to the specified priority.
 **
 ** \param[in] CtrlIdx Index of the controller within the context of the Ethernet Driver.
 ** \param[in] Priority Frame priority for transmit buffer FIFO selection.
 ** \param[in,out] LenBytePtr
 **                           - In: desired length in bytes.
 **                           - Out: granted length in bytes.
 ** \param[out] BufIdxPtr Index to the granted buffer resource. To be used for subsequent requests.
 ** \param[out] BufPtr Pointer to the granted buffer.
 ** \return BufReq_ReturnType
 ** \retval BUFREQ_OK Success
 ** \retval BUFREQ_E_NOT_OK Development error detected
 ** \retval BUFREQ_E_BUSY All buffers in use
 ** \retval BUFREQ_E_OVFL Requested buffer too large
 **
 ** \Reentrancy{Reentrant}
 ** \Synchronicity{Synchrounous}
 **/
extern FUNC(BufReq_ReturnType, ETH_CODE) Eth_FrameProvideTxBuffer
(
  uint8 CtrlIdx,
  uint8 Priority,
  P2VAR(Eth_BufIdxType, AUTOMATIC, ETH_APPL_DATA) BufIdxPtr,
  P2VAR(P2VAR(Eth_DataType, TYPEDEF, ETH_APPL_DATA), AUTOMATIC, ETH_APPL_DATA) BufPtr,
  P2VAR(uint16, AUTOMATIC, ETH_APPL_DATA) LenBytePtr
);
/* Deviation MISRAC2012-1 <STOP> */

/**
 ** \brief Transmit a filled buffer
 **
 ** Triggers transmission of a previously filled transmit buffer.
 **
 ** \param[in] CtrlIdx Index of the controller within the context of the Ethernet Driver.
 ** \param[in] BufIdx Index of the buffer resource.
 ** \param[in] FrameType Ehernet frame type.
 ** \param[in] TxConfirmation Activates transmission confirmation.
 ** \param[in] LenByte Data length in byte.
 ** \param[in] PhysAddrPtr Physical target address (MAC address) in network byte order.
 ** \return Std_ReturnType
 ** \retval E_OK Success
 ** \retval E_NOT_OK Transmission failed
 **
 ** \Reentrancy{Reentrant for different buffer indexes and Ctrl indexes}
 ** \Synchronicity{Synchrounous}
 **/
extern FUNC(Std_ReturnType, ETH_CODE) Eth_FrameTransmit
(
  uint8 CtrlIdx,
  Eth_BufIdxType BufId,
  Eth_FrameType FrameType,
  boolean TxConfirmation,
  uint16 LenByte,
  P2CONST(uint8, AUTOMATIC, ETH_APPL_DATA) PhysAddrPtr
);

/**
 ** \brief Receive a frame
 **
 ** Receive a frame from the related fifo.
 **
 ** \param[in] CtrlIdx Index of the controller within the context of the Ethernet Driver.
 ** \param[in] FifoIdx Specifies the related fifo.
 ** \param[out] RxStatusPtr Indicates whether a frame has been received and if so, whether more
 **                         frames are available for the related fifo.
 ** \return void
 **
 ** \Reentrancy{Reentrant for different FIFOs. Non Reentrant for the same FIFO.}
 ** \Synchronicity{Synchrounous}
 **/
extern FUNC(void, ETH_CODE) Eth_FrameReceive
(
  uint8 CtrlIdx,
  uint8 QueRxIdx,
  P2VAR(Eth_RxStatusType, AUTOMATIC, ETH_APPL_DATA) RxStatus,
  boolean Irq
);

#if (ETH_GETCOUNTERVALUES_SUPPORT == STD_ON)
/**
 ** \brief Reads counter values of the controller
 **
 ** Reads a list with drop counter values of the corresponding controller.
 ** The meaning of these values is described at Eth_CounterType.
 ** The member HwDepCtr0 contains the number of received multicast frames which are dropped by
 ** the Eth driver because these multicast MAC were not enabled.
 **
 ** \param[in] CtrlIdx Index of the controller within the context of the Ethernet Driver.
 ** \param[out] CounterPtr Counter values according to IETF RFC 1757, RFC 1643 and RFC 2233.
 ** \return Std_ReturnType
 ** \retval E_OK Success
 ** \retval E_NOT_OK Counter values read failure
 **
 ** \Reentrancy{Non Reentrant}
 ** \Synchronicity{Synchronous}
 **/
extern FUNC(Std_ReturnType, ETH_CODE) Eth_FrameGetCounterValues
(
  uint8 CtrlIdx,
  P2VAR(Eth_CounterType, AUTOMATIC, EBSTUBS_APPL_DATA) CounterPtr
);
#endif /* (ETH_GETCOUNTERVALUES_SUPPORT == STD_ON) */

#if (ETH_GETRXSTATS_SUPPORT == STD_ON)
/**
 ** \brief Get Rx stats according to IETF RFC2819
 **
 ** Returns the following list according to IETF RFC2819, where the maximal possible
 ** value shall denote an invalid value, e.g. if this counter is not available:
 **  -# etherStatsDropEvents
 **  -# etherStatsOctets
 **  -# etherStatsPkts
 **  -# etherStatsBroadcastPkts
 **  -# etherStatsMulticastPkts
 **  -# etherStatsCrcAlignErrors
 **  -# etherStatsUndersizePkts
 **  -# etherStatsOversizePkts
 **  -# etherStatsFragments
 **  -# etherStatsJabbers
 **  -# etherStatsCollisions
 **  -# etherStatsPkts64Octets
 **  -# etherStatsPkts65to127Octets
 **  -# etherStatsPkts128to255Octets
 **  -# etherStatsPkts256to511Octets
 **  -# etherStatsPkts512to1023Octets
 **  -# etherStatsPkts1024to1518Octets
 **
 ** \param[in] CtrlIdx Index of the controller within the context of the Ethernet Driver.
 ** \param[out] RxStats List of values according to IETF RFC2819 (Remote Network
 **                     Monitoring Management Information Base)
 ** \return Std_ReturnType
 ** \retval E_OK Success
 ** \retval E_NOT_OK Drop counter could not be obtained.
 **
 ** \Reentrancy{Non Reentrant}
 ** \Synchronicity{Synchrounous}
 **/
 extern FUNC(Std_ReturnType, ETH_CODE) Eth_FrameGetRxStats
(
  uint8 CtrlIdx,
  P2VAR(Eth_RxStatsType, AUTOMATIC, EBSTUBS_APPL_DATA) RxStatsPtr
);
#endif /* (ETH_GETRXSTATS_SUPPORT == STD_ON) */

#if (ETH_GETTXSTATS_SUPPORT == STD_ON)
/**
 ** \brief Get Tx stats according to IETF RFC1213
 **
 ** Returns the list of Transmission Statistics out of IETF RFC1213 defined with Eth_Tx
 ** StatsType, where the maximal possible value shall denote an invalid value, e.g. this
 ** counter is not available.
 **
 ** \param[in] CtrlIdx Index of the controller within the context of the Ethernet Driver.
 ** \param[out] TxStats List of values to read statistic values for transmission
 **                     according to IETF RFC1213.
 ** \return Std_ReturnType
 ** \retval E_OK Success
 ** \retval E_NOT_OK Tx-statistics could not be obtained.
 **
 ** \Reentrancy{Non Reentrant}
 ** \Synchronicity{Synchrounous}
 **/
extern FUNC(Std_ReturnType, ETH_CODE) Eth_FrameGetTxStats
(
  uint8 CtrlIdx,
  P2VAR(Eth_TxStatsType, AUTOMATIC, EBSTUBS_APPL_DATA) TxStatsPtr
);
#endif /* (ETH_GETTXSTATS_SUPPORT == STD_ON) */

#if (ETH_GETTXERRORCOUNTERVALUES_SUPPORT == STD_ON)
/**
 ** \brief Get Tx Error counterss according to IETF RFC1213 and RFC1643
 **
 ** Returns the list of Transmission Error Counters out of IETF RFC1213 and RFC1643
 ** defined with Eth_TxErrorCounterValuesType, where the maximal possible value
 ** shall denote an invalid value, e.g. this counter is not available.
 **
 ** \param[in] CtrlIdx Index of the controller within the context of the Ethernet Driver.
 ** \param[out] TxStats List of values to read statistic error counter values for transmission.
 ** \return Std_ReturnType
 ** \retval E_OK Success
 ** \retval E_NOT_OK Tx-statistics could not be obtained.
 **
 ** \Reentrancy{Non Reentrant}
 ** \Synchronicity{Synchrounous}
 **/
extern FUNC(Std_ReturnType, ETH_CODE) Eth_FrameGetTxErrorCounterValues
(
  uint8 CtrlIdx,
  P2VAR(Eth_TxErrorCounterValuesType, AUTOMATIC, EBSTUBS_APPL_DATA) TxErrorCounterValues
);
#endif /* (ETH_GETTXERRORCOUNTERVALUES_SUPPORT == STD_ON) */


#if (ETH_SUPPORT_RETRANSMIT == STD_ON)
/**
 ** \brief Retransmit a received/transmitted frame
 **
 ** This function retransmits the current buffer. This function can be called inside
 ** EthIfRx_Indication() function (OrigCtrlIdx and DataPtr of current buffer must be provided, the
 ** BufIdxPtr must point the value ETH_BUFIDXTYPE_INVALID) and inside the EthIf_TxConfirmation()
 ** function (OrigCtrlIdx and BufIdxPtr of current buffer must be provided).
 ** The current buffer is not released when the related EthIf_RxIndication function or
 ** EthIf_TxConfirmation function returns. In both cases the function returns an buffer index
 ** (parameter BufIdxPtr).
 ** If TxConfirmation is true the Eth driver calls EthIf_TxConfirmation() function with this buffer
 ** index after transmission.
 ** This function returns E_NOT_OK if it is not called in a related EthIf_RxIndication() or
 ** EthIf_TxConfirmation() function.
 **
 ** \param[in] CtrlIdx         Index of the controller where frame shall be re-transmit
 ** \param[in] OrigCtrlIdx     Index of the controller of the provided buffer
 ** \param[in] DataPtr         Buffer pointer of retransmitted frame (only in case of
 **                            EthIf_RxIndication context) else it is NULL_PTR
 ** \param[in] FrameType       Ethernet type of the related payload for the transmission.
 ** \param[in] LenByte         Length of the payload contained in the tx buffer to transmit.
 ** \param[in] RetransmitInfoPtr  Pointer to additional retransmit info.
 ** \param[in,out] BufIdxPtr   Buffer index of the retransmitted frame (in case of calling inside
 **                            EthIfRx_Indication() the buffer index must be ETH_BUFIDXTYPE_INVALID)
 ** \return Std_ReturnType
 ** \retval E_OK The re-transmission of the buffer was successful
 ** \retval E_NOT_OK The re-transmission of the buffer was not successful
 **
 ** \Reentrancy{Non Reentrant}
 ** \Synchronicity{Asynchronous}
 **/
extern FUNC(Std_ReturnType, ETHIF_CODE) Eth_FrameRetransmit
(
  const uint8 CtrlIdx,
  const uint8 OrigCtrlIdx,
  CONSTP2VAR(Eth_BufIdxType, AUTOMATIC, ETH_APPL_DATA) pBufId,
  CONSTP2CONST(Eth_DataType, AUTOMATIC, ETHIF_APPL_DATA) pData,
  const Eth_FrameType FrameType,
  const uint16 LenByte,
  CONSTP2CONST(Eth_RetransmitInfoType, AUTOMATIC, ETH_APPL_DATA) pReInfo
);
#endif /* (ETH_SUPPORT_RETRANSMIT == STD_ON) */

#if (ETH_BUFFER_LIST_SUPPORT == STD_ON)
/**
 ** \brief Ethernet transmit buffer list
 **
 ** Transmit a single Ethernet frame with the provided buffer list. The provided buffers must also
 ** contain the Ethernet frame header (destination MAC, source MAC, EtherType).
 ** The ownership of the provided BufList itself and the linked buffers goes to the Eth driver
 ** till the EthIf_TxConfirmationBufList() for this transmission is called.
 **
 ** When the frame is transmitted the function EthIf_TxConfirmationBufList() is called
 ** with the provided UserPtr. This returns the ownership of the BufList and the buffers
 ** back to the user.
 **
 ** \param[in] CtrlIdx     Index of the addresses Eth controller.
 ** \param[in] Priority    Frame priority for transmit buffer FIFO selection
 ** \param[in] BufListPtr  Pointer to the provided buffer list.
 ** \param[in] BufListNo   Number of buffers in the provided buffer list.
 ** \param[in] UserPtr     User pointer.
 ** \return Std_ReturnType
 ** \retval E_OK Success
 ** \retval E_NOT_OK Failed
 **
 ** \Reentrancy{Reentrant for different buffer indexes and Ctrl indexes}
 ** \Synchronicity{Synchronous}
 **/
extern FUNC(Std_ReturnType, ETHIF_CODE) Eth_FrameTransmitBufList
(
  const uint8 CtrlIdx,
  const uint8 Priority,
  CONSTP2CONST(Eth_BufListType, AUTOMATIC, ETH_APPL_DATA) pBufLst,
  const uint8 BufLstNo,
  CONSTP2CONST(uint8, AUTOMATIC, ETH_APPL_DATA) pUser
);
#endif /* (ETH_BUFFER_LIST_SUPPORT == STD_ON) */


/**
 ** \brief Trigger Tx confirmation
 **
 ** Triggers frame transmission confirmation.
 **
 ** \param[in] CtrlIdx Index of the controller within the context of the Ethernet Driver.
 ** \return void
 **
 ** \Reentrancy{Non Reentrant}
 ** \Synchronicity{Synchrounous}
 **/
 extern FUNC(void, ETH_CODE) Eth_FrameTxConfirmation
(
    uint8 CtrlIdx,
    boolean Irq
);

#if (ETH_ENABLE_RX_IRQ_CALLOUT_SUPPORT == STD_ON)
/** \brief Eth set rx interrupt usercallout mode
*
* This function set the mode of the rx interrupt usercallout.
*
* \param[in] CtrlIdx Controller index
* \param[in] QueRxIdx Rx queue index
* \param[in] Mode New mode
*/
extern FUNC(void, ETH_CODE) Eth_FrameSetRxInterruptUsercalloutMode
(
  const uint8 CtrlIdx,
  const uint8 QueRxIdx,
  const Eth_ModeType Mode
);
#endif /* (ETH_ENABLE_RX_IRQ_CALLOUT_SUPPORT == STD_ON) */

#if (ETH_ENABLE_TX_IRQ_CALLOUT_SUPPORT == STD_ON)
/** \brief Eth set tx interrupt usercallout mode
*
* This function set the mode of the tx interrupt usercallout.
*
* \param[in] CtrlIdx Controller index
* \param[in] QueTxBufIdx Tx buffer queue index
* \param[in] Mode New mode
*/
extern FUNC(void, ETH_CODE) Eth_FrameSetTxInterruptUsercalloutMode
(
  const uint8 CtrlIdx,
  const uint8 QueTxBufIdx,
  const Eth_ModeType Mode
);
#endif /* (ETH_ENABLE_TX_IRQ_CALLOUT_SUPPORT == STD_ON) */

#define ETH_STOP_SEC_CODE
#include <Eth_MemMap.h>


/*==================[internal function declarations]========================*/

/*==================[external constants]====================================*/

/*==================[internal constants]====================================*/

/*==================[external data]=========================================*/

/*==================[internal data]=========================================*/

/*==================[external function definitions]=========================*/

/*==================[internal function definitions]=========================*/

#endif /* ifndef ETH_FRAMEINT_H */
/*==================[end of file]===========================================*/

