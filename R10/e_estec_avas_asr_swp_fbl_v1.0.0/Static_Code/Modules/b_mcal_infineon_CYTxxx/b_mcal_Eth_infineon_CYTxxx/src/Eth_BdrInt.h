#ifndef ETH_BDRINT_H
#define ETH_BDRINT_H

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
#include <Eth_Int.h>
#include <Eth_Mac.h>

/*==================[macros]================================================*/
/** \brief Defines the eth frame fields length */

/* reserved value for Eth_Enet_RxIndActRxBuf */
#define ENET_RXBUF_EMPTY   0xFFU /* no Rx buffer is active */

/** \brief Check if it is the last buffer index */
#define ETH_BDR_LAST_BUFTX_IDX( pQueTxBuf, BufIdx ) \
  (( (BufIdx) + 1U) >= ((pQueTxBuf)->OffsetBufTxIdx + (pQueTxBuf)->TxBufTotal))
#define ETH_BDR_LAST_BUFRX_IDX( pMemRx, BufIdx ) \
  (( (BufIdx) + 1U) >= ((pMemRx)->OffsetBufRxIdx + (pMemRx)->RxBufTotal))

/** \brief Increment of the TxBuf idx */
#define ETH_BDR_BUFTX_IDX_INC( pQueTxBuf, BufIdx )  \
  ETH_MAC_IDX_INC((BufIdx),ETH_BDR_LAST_BUFTX_IDX((pQueTxBuf),(BufIdx)),(pQueTxBuf)->OffsetBufTxIdx)

/** \brief Increment of the RxBuf idx */
#define ETH_BDR_BUFRX_IDX_INC( pQueRx, BufIdx )  \
  ETH_MAC_IDX_INC( (BufIdx), ETH_BDR_LAST_BUFRX_IDX((pQueRx), (BufIdx)), (pQueRx)->OffsetBufRxIdx )

/** \brief Index of the start addresses in Eth_BdrBufAddr */
#define ETH_BDR_STAR_ADDR_RXBD_IDX  0U
#define ETH_BDR_STAR_ADDR_RXBUF_SPAC_FRONT_IDX 1U
#define ETH_BDR_STAR_ADDR_RXBUF_IDX 2U
#define ETH_BDR_STAR_ADDR_TXBD_IDX  3U
#define ETH_BDR_STAR_ADDR_TXBUF_IDX 4U
#define ETH_BDR_STAR_ADDR_NO (ETH_BDR_STAR_ADDR_TXBUF_IDX + 1U)


#if (ETH_ASSERT_CRITSEC_ENABLED == STD_ON)

/** \brief Mapping of exclusive area enter and exit function for Tx processing.  */
#define ETH_ENTER_EXCLUSIVE_AREA_TX() \
  do { \
    SchM_Enter_Eth_SCHM_ETH_EXCLUSIVE_AREA_0(); \
    ETH_ASSERT_CRITSEC_BEGIN( ETH_ASSERT_CRITSEC_0); \
  } while(0U)

#define ETH_EXIT_EXCLUSIVE_AREA_TX() \
  do { \
    ETH_ASSERT_CRITSEC_END( ETH_ASSERT_CRITSEC_0); \
    SchM_Exit_Eth_SCHM_ETH_EXCLUSIVE_AREA_0(); \
  } while(0U)

#else /* (ETH_ASSERT_CRITSEC_ENABLED == STD_ON) */

/** \brief Mapping of exclusive area enter and exit function for Tx processing.  */
#define ETH_ENTER_EXCLUSIVE_AREA_TX()  SchM_Enter_Eth_SCHM_ETH_EXCLUSIVE_AREA_0()
#define ETH_EXIT_EXCLUSIVE_AREA_TX()  SchM_Exit_Eth_SCHM_ETH_EXCLUSIVE_AREA_0()

#endif /* (ETH_ASSERT_CRITSEC_ENABLED == STD_ON) */

/*==================[macro checks]==========================================*/

/*==================[type definitions]======================================*/

/** \brief Defines the Tx buffer flags */
#define ETH_BDR_BUFTX_LOCK        0x01U  /* buffer is locked by user */
#define ETH_BDR_BUFTX_USR_TRANS   0x02U  /* the user called Eth_Transmit for this buffer */
#define ETH_BDR_BUFTX_LINK        0x04U  /* buffer is linked to a buffer descriptor */
#define ETH_BDR_BUFTX_CTRL_TRANS  0x08U  /* the buffer was transmitted by the ctrl */
#define ETH_BDR_BUFTX_CONF        0x10U  /* for this buffer a TxConfirmation should be called */
#define ETH_BDR_BUFTX_EGRESS      0x20U  /* for this buffer a egress time stamp is requested */
#define ETH_BDR_BUFTX_ERR         0x80U  /* this buffer was not transmitted because of an error */
typedef uint8 Eth_BdrBufTxFlagType;

/*  Example to set the BdrBufTxFlag for different use cases (call flow sequences of calling
 *  different API functions):
 *
 *  LOCK,
 *   .   USR_TRANS,
 *   .    .   LINK,
 *   .    .    .   CTRL_TRANS,
 *   .    .    .    .   CONF,
 *   .    .    .    .    .   EGRESS   API calls
 *   |                               ProvideTxBuffer: lock of free buffer
 *   |    |    |                     Transmit(Conf == FALSE): Link of free BD
 *   |    |    |                     EthController transmits frame
 *   |    |    |    |                TxConfirm unlink BD and release buffer
 *                                    ...
 *
 *                                    API calls
 *    |                               ProvideTxBuffer: lock of free buffer
 *    |   |    |                      Transmit(Conf == FALSE): Link of free BD
 *    |   |    |                      EthController transmits frame
 *    |   |    |                      ProvideTxBuffer unlink BD and lock buffer again
 *    |                               ...
 *
 *                                    API calls
 *    |                               ProvideTxBuffer: lock of free buffer
 *    |   |    |         |            Transmit(Conf == TRUE): Link of free BD
 *    |   |    |         |            EthController transmits frame
 *    |   |    |    |    |            TxConfirm unlink BD and release buffer
 *                                    ...
 *
 *                                    API calls
 *    |                               ProvideTxBuffer: lock of free buffer
 *    |   |    |         |            Transmit(Conf == TRUE): Link of free BD
 *    |   |    |         |            EthController transmits frame
 *    |   |    |    |    |            Transmit(other buffer) unlink BD and use this BD for own buf.
 *    |   |         |    |            TxConfirm release buffer
 *                                    ...
 *
#if (ETH_QOS_SUPPORT == STD_ON)
 *                                    API calls
 *    |                               ProvidePriorityTxBuffer: lock of free buffer
 *    |   |                           Transmit(Conf == FALSE)
 *    |   |    |                      TxDispatcher: Link of free BD
 *    |   |    |                      EthController transmits frame
 *    |   |    |                      TxConfirm unlink BD and release buffer
 *                                    ...
#endif
 */

/*==================[external function declarations]========================*/
#define ETH_START_SEC_CODE
#include <Eth_MemMap.h>

/** \brief Initialize of the Rx buffer descriptors
*
* This function initializes the Rx buffer descriptors.
*
* \param[in] CtrlIdx Controller index.
*/
extern FUNC(void, ETH_CODE) Eth_BdrInitBdRx
(
  uint8 CtrlIdx
);

/** \brief Initialize of the Tx buffer descriptors
*
* This function initializes the Tx buffer descriptors.
*
* \param[in] CtrlIdx Controller index.
*/
extern FUNC(void, ETH_CODE) Eth_BdrInitBdTx
(
  uint8 CtrlIdx
);

/** \brief Buffer ring rx get buffer address by buffer descriptor index
*
* This function returns the address of the Rx buffer of the provided rx buffer descriptor index.
*
* \param[in] CtrlIdx Controller index.
* \param[in] QueRxIdx Rx buffer queue index.
* \param[in] BdRxIdx Rx buffer descriptor index.
* \retval Address of the Rx buffer
*/
extern FUNC_P2VAR(Eth_DataType, AUTOMATIC, ETH_CODE) Eth_BdrRxGetBufAddrByBdRxIdx
(
  const uint8 CtrlIdx,
  const uint8 QueRxIdx,
  const uint16 BdRxIdx
);

#if (ETH_GETCOUNTERVALUES_SUPPORT == STD_ON)
/** \brief Buffer descriptor ring rx get counter value
*
* This function adds the received multicast frames which are dropped by Eth driver.
*
* \param[in] CtrlIdx Controller index.
* \param[out] pCounter Pointer to counter struct.
*/
extern FUNC(void, ETH_CODE) Eth_BdrRxGetCounterValues
(
  const uint8 CtrlIdx,
  CONSTP2VAR(Eth_CounterType, AUTOMATIC, EBSTUBS_APPL_DATA) pCounter
);
#endif /* (ETH_GETCOUNTERVALUES_SUPPORT == STD_ON) */

/** \brief buffer ring rx get buffer address by buffer rx index
*
* This function returns the address of the Rx buffer of the provided rx buffer index.
*
* \param[in] CtrlIdx Controller index.
* \param[in] QueRxIdx Rx buffer queue index.
* \param[in] BufRxIdx Rx buffer index.
* \retval Address of the Rx buffer
*/
extern FUNC_P2VAR(Eth_DataType, AUTOMATIC, ETH_CODE) Eth_BdrRxGetBufAddrByBufRxIdx
(
  const uint8 CtrlIdx,
  const uint8 QueRxIdx,
  const uint16 BufRxIdx
);

/** \brief Get address of Tx buffer descriptor
*
* This function returns the address of the provided Tx buffer index.
*
* \param[in] CtrlIdx - Controller index.
* \param[in] QueTxBufIdx - Tx buffer queue index.
* \param[in] BufTxIdxInt - Tx buffer index internal.
* \retval Address of the Tx buffer
*/
extern FUNC_P2VAR(Eth_DataType, AUTOMATIC, ETH_CODE) Eth_BdrBufTxGetAddr
(
  uint8 CtrlIdx,
  uint8 QueTxBufIdx,
  uint16 BufTxIdxInt
);

/** \brief Transmit confirmation
*
* This function processes the transmit confirmation hanlding for the provided Tx buffer descriptor
* queue of the provided eth controller.
*
* \param[in] CtrlIdx - Controller index.
* \param[in] QueTxBdIdx - Tx buffer descriptor queue index
*/
extern FUNC(void, ETH_CODE) Eth_BdrTxConfirmation
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx
);

/** \brief Check of transmitted buffers and unlink the buffer
*
* This function checks if there are already transmitted buffers. Tansmitted buffers are unlinked
* from the buffer descriptors.
*
* \param[in] CtrlIdx Controller index.
*/
FUNC(void, ETH_CODE) Eth_BdrTxBdCheckTransmitedUnlink
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx
);

/** \brief Initialization of receive queue
*
* This function initialized the provided rx queue of the provided eth controller.
*
* \param[in] CtrlIdx - Controller index.
* \param[in] QueRxIdx - Rx queue index
*/
extern FUNC(void, ETH_CODE) Eth_BdrInitBdRxQueue
(
  uint8 CtrlIdx,
  uint8 QueRxIdx
);

/** \brief Initialization of transmit buffer descriptor queue
*
* This function initialized the provided tx buffer descriptor queue of the provided eth controller.
*
* \param[in] CtrlIdx - Controller index.
* \param[in] QueRxIdx - Rx queue index
*/
extern FUNC(void, ETH_CODE) Eth_BdrInitBdTxQueue
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx
);

/** \brief Initialization of transmit buffer queue
*
* This function initialized the provided tx buffer queue of the provided eth controller.
*
* \param[in] CtrlIdx - Controller index.
* \param[in] QueRxIdx - Rx queue index
*/
extern FUNC(void, ETH_CODE) Eth_BdrInitBufTxQueue
(
  uint8 CtrlIdx,
  uint8 QueTxBufIdx
);



/**
 ** \brief Transmit a filled buffer
 **
 ** Triggers transmission of a previously filled transmit buffer.
 **
 ** \param[in] CtrlIdx Index of the controller within the context of the Ethernet Driver.
 ** \param[in] BufIdx Index of the buffer resource.
 ** \return void
 **
 ** \Reentrancy{Reentrant for different buffer indexes and Ctrl indexes}
 ** \Synchronicity{Synchrounous}
 **/
extern FUNC(void, ETH_CODE) Eth_BdrFrameTransmit
(
  uint8 CtrlIdx,
  Eth_MacBufIdxType BufIdxInt
);


#define ETH_STOP_SEC_CODE
#include <Eth_MemMap.h>
/*==================[internal function declarations]========================*/

/*==================[external constants]====================================*/

/*==================[internal constants]====================================*/

/*==================[external data]=========================================*/

/*==================[internal data]=========================================*/

/*==================[external function definitions]=========================*/

/*==================[internal function definitions]=========================*/

#endif /* ifndef ETH_BDRINT_H */
/*==================[end of file]===========================================*/

