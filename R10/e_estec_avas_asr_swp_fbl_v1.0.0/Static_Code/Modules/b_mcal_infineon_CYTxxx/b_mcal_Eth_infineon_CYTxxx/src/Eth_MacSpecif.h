#ifndef ETH_MACSPECIF_H
#define ETH_MACSPECIF_H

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
 * MISRAC2012-1) Deviated Rule: 8.12 (required)
 *    When an array is declared with external linkage, its size shall be stated explicitly or
 *    defined implicitly by initialization.
 *
 *    Reason:
 *    Array size dependent of the setting of precompile configuration parameters
 *
 */
/*==================[inclusions]============================================*/
#include <Eth_GeneralTypes.h>  /* Eth types */
#include <Eth_CfgInt.h>

/*==================[macros]================================================*/
/** \brief There is no buffer header offset. */
#define ETH_OFFSET_HEADER_LEN_TX   0U
#define ETH_OFFSET_HEADER_LEN_RX   0U

/** \brief Eth frame length definition:
 *
 * The following definitions are MAC dependent. It defines which fields are contained
 * in the provided buffer of a received frame (CRC included or not) and which fields must
 * be considered in the buffer for transmission (CRC considered or not).
 */
/** \brief Maximum buffer length of a received frame:
 *  Since MAC removes the CRC already before, it only contains the eth header, VALN and payload.
 */
#define ETH_MAC_ETHFRAME_RX_BUF_LEN_MAX \
       (ETH_MAC_ETHFRAME_PAYLOAD_LEN_MAX + ETH_MAC_ETHFRAME_HEADER_LEN + ETH_MAC_ETHFRAME_VLAN_LEN)
/** \brief Maximum payload length of a received frame:
 *  MAC can receive the max Eth frame size
 */
#define ETH_MAC_ETHFRAME_RX_PAYLOAD_LEN_MAX \
       (ETH_MAC_ETHFRAME_PAYLOAD_LEN_MAX + ETH_MAC_ETHFRAME_VLAN_LEN)

/** \brief Overhead of a received frame:
 *   Only eth header len because MAC removes the CRC already before)
 */
#define ETH_MAC_ETHFRAME_RX_OVERHEAD_LEN  (ETH_MAC_ETHFRAME_TYPE_OFFSET + ETH_OFFSET_HEADER_LEN_RX)

/** \brief Overhead of a frame for transmission:
 *   Only eth header len because MAC adds CRC during transmission (need not be inside buffer)
 */
#define ETH_MAC_ETHFRAME_TX_OVERHEAD_LEN  (ETH_MAC_ETHFRAME_HEADER_LEN + ETH_OFFSET_HEADER_LEN_TX)

/** \brief Maximum length of the tx ethernet frame which can be provided by the driver to the
 *   ethernet controller.
 */
#define ETH_MAC_ETHFRAME_TX_DRIV_LEN_MAX  \
        (ETH_MAC_ETHFRAME_HEADER_LEN + ETH_MAC_ETHFRAME_VLAN_LEN+ ETH_MAC_ETHFRAME_PAYLOAD_LEN_MAX)

/** \brief Overhead of the ethernet frame which is relevant for QoS CBS.
 */
#define ETH_MAC_ETHFRAME_OVERHEAD_QOS \
        (ETH_MAC_ETHFRAME_PREAMBLE_LEN + ETH_MAC_ETHFRAME_SFD_LEN + ETH_MAC_ETHFRAME_CRC_LEN)

/** \brief Switch for use of hardware address filter */
#define ETH_MAC_USE_HW_ADDR_FILTER() FALSE

/*==================[macro checks]==========================================*/

/*==================[type definitions]======================================*/

/*==================[external function declarations]========================*/
#define ETH_START_SEC_CODE
#include <Eth_MemMap.h>

/** \brief MAC check if tx or rx event interrupt flag is set
*
* This function checks if the tx or rx event interrupt flag is set
*
* \param[in] CtrlIdx Controller index
* \return TRUE The tx/rx event interrupt flag is set
* \return FALSE The tx/rx event interrupt flag is not set
*/
typedef P2FUNC(boolean, ETH_CODE, Eth_MacIsTxRxIrqFlagSetFpType)
(
  uint8 CtrlIdx
);

typedef struct
{
  Eth_MacIsTxRxIrqFlagSetFpType  MacIsTxRxIrqFlagSetFp;
} Eth_MacSpecifFpType;

#define ETH_STOP_SEC_CODE
#include <Eth_MemMap.h>
/*==================[internal function declarations]========================*/

/*==================[external constants]====================================*/
#define ETH_START_SEC_CONST_UNSPECIFIED
#include <Eth_MemMap.h>

/** \brief Function which processes the stream tree elements */
/* Deviation MISRAC2012-1 */
extern CONST(Eth_MacSpecifFpType, ETH_APPL_CONST) Eth_MacSpecifFpLst[];

#define ETH_STOP_SEC_CONST_UNSPECIFIED
#include <Eth_MemMap.h>
/*==================[internal constants]====================================*/

/*==================[external data]=========================================*/

/*==================[internal data]=========================================*/

/*==================[external function definitions]=========================*/

/*==================[internal function definitions]=========================*/

#endif /* ifndef ETH_MACSPECIF_H */
/*==================[end of file]===========================================*/

