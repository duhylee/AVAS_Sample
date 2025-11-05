
#ifndef ETH_MAC_H
#define ETH_MAC_H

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
#include <Eth_Types.h>         /* Eth types */
#include <Eth_Cfg.h>           /* Eth config data */
#include <Eth_MacSpecif.h>     /* MAC common defines */

/*==================[macros]================================================*/

/** \brief Generic macro for increment idx */
#define ETH_MAC_IDX_INC( Idx, LastIdxCheck, IdxStart )  \
  do                                                         \
  {                                                          \
    if(LastIdxCheck)                                         \
    {                                                        \
      (Idx) = (IdxStart);                                    \
    }                                                        \
    else                                                     \
    {                                                        \
      (Idx)++;                                               \
    }                                                        \
  } while( 0U )

/** \brief Check if it is the last BD index */
#define ETH_MAC_LAST_BDTX_IDX( pQueTxBd, BdIdx )                    \
  ( ( (BdIdx) + 1U) >= (((pQueTxBd)->OffsetBdTxIdx) + ((pQueTxBd)->TxBdTotal)) )

#define ETH_MAC_LAST_BDRX_IDX( pQueRx, BdIdx ) \
  ( ( (BdIdx) + 1U) >= (((pQueRx)->OffsetBdRxIdx) + ((pQueRx)->RxBdTotal)) )

/** \brief Increment of the TxBD idx */
#define ETH_MAC_BDTX_IDX_INC( pQueTxBd, BdIdx )  \
  ETH_MAC_IDX_INC( (BdIdx), ETH_MAC_LAST_BDTX_IDX((pQueTxBd), (BdIdx)), (pQueTxBd)->OffsetBdTxIdx )

/** \brief Increment of the RxBD idx */
#define ETH_MAC_BDRX_IDX_INC( pQueRx, BdIdx )  \
  ETH_MAC_IDX_INC( (BdIdx), ETH_MAC_LAST_BDRX_IDX((pQueRx), (BdIdx)), (pQueRx)->OffsetBdRxIdx )

/** \brief Convert of internal RxBD idx (contains offset) into relative RxBdIdx */
#define ETH_MAC_BDRXIDX_CONV_REL( pQueRx, BdRxIdx, BdRxIdxRel ) \
  do                                                               \
  {                                                                \
    (BdRxIdxRel) = (BdRxIdx) - (pQueRx)->OffsetBdRxIdx ;              \
  } while( 0U )

/** \brief Convert of internal TxBD idx (contains offset) into relative TxBdIdx */
#define ETH_MAC_BDTXIDX_CONV_REL( pQueTxBd, BdTxIdxInt, BdTxIdxRel ) \
  do                                                               \
  {                                                                \
    (BdTxIdxRel) = (BdTxIdxInt) - (pQueTxBd)->OffsetBdTxIdx ;           \
  } while( 0U )

/** \brief Macro to indicate no Tx buffer index (valid buffer indexes are 0..0xFFFE) */
#define ETH_MAC_BUF_IDX_TX_NONE 0xFFFFU

/** \brief Macro to clear the frame type from buffer tx type field (see Eth_MacBufTxTypeType) */
#define ETH_MAC_BUFTXTYP_CLR(TxTyp) ((TxTyp) & ( (Eth_MacBufTxTypeType)~ETH_MAC_FBUFTX_FMASK))


/** \brief Eth frame field length definition
 *
 * The following definitions are MAC independent.
 *
 * Remark: Preamble and SFD (Start of frame delimiter) are usually added by by the ctrl and thus
 *         they are not part of the driver frame.
 */
#define ETH_MAC_ETHFRAME_PREAMBLE_LEN     7U
#define ETH_MAC_ETHFRAME_SFD_LEN          1U
#define ETH_MAC_ETHFRAME_CRC_LEN          4U
#define ETH_MAC_ETHFRAME_VLAN_LEN         4U
#define ETH_MAC_ETHFRAME_TYPE_LEN         2U
#define ETH_MAC_ETHFRAME_PAYLOAD_LEN_MAX  1500U
/** \brief Eth frame field offset definition */
#define ETH_MAC_ETHFRAME_TYPE_OFFSET      (ETH_PHY_ADDRESS_LEN * 2U)
/** \brief Eth frame field lengths definition */
#define ETH_MAC_ETHFRAME_HEADER_LEN       ((ETH_PHY_ADDRESS_LEN * 2U) + ETH_MAC_ETHFRAME_TYPE_LEN)
#define ETH_MAC_ETHFRAME_OVERHEAD_LEN \
        (ETH_MAC_ETHFRAME_HEADER_LEN + ETH_MAC_ETHFRAME_CRC_LEN + ETH_MAC_ETHFRAME_VLAN_LEN)
#define ETH_MAC_ETHFRAME_HEADER_PAYLOAD_LEN_MAX \
        (ETH_MAC_ETHFRAME_HEADER_LEN + ETH_MAC_ETHFRAME_PAYLOAD_LEN_MAX)
#define ETH_MAC_ETHFRAME_LEN_MAX  (ETH_MAC_ETHFRAME_OVERHEAD_LEN + ETH_MAC_ETHFRAME_PAYLOAD_LEN_MAX)

#define ETH_CRC32_BITS_IN_WORD        32U
#define ETH_CRC32_INITVAL     0xFFFFFFFFU   /* CRC32 initial value */
#define ETH_CRC32_POLY        0xEDB88320U   /* CRC32 polynominal */

/** \brief Macro to consider header in provided buffer:
* If not defined in MAC specific than it is empty.
*/
#ifndef ETH_MAC_CONSIDER_BUF_HEADER_TX
#define ETH_MAC_CONSIDER_BUF_HEADER_TX( BufAddr)
#endif
#ifndef ETH_MAC_CONSIDER_BUF_HEADER_RX
#define ETH_MAC_CONSIDER_BUF_HEADER_RX( BufAddr)
#endif

/** \brief Set macro re-transmit for received frame. */
#define ETH_BDRRX_RETRANS  ETH_SUPPORT_RETRANSMIT

/** \brief Definition of VLAN tag */
#define ETH_MAC_VLAN_TAG_BYTE1 0x81U
#define ETH_MAC_VLAN_TAG_BYTE2 0x00U

/** \brief Definition of VLAN TCI offset */
#define ETH_MAC_VLAN_TCI_OFFSET 2U
/** \brief Definition of VLAN frame type offset */
#define ETH_MAC_VLAN_TYPE_OFFSET 4U

/** \brief Definition of VLAN priority field bit mask */
#define ETH_MAC_VLAN_PRIO_MASK 0x07U         /* VLAN priority field bit mask */
/** \brief Definition of VLAN priority field bit shift */
#define ETH_MAC_VLAN_PRIO_BIT_SHIFT 5U       /* VLAN priority field bit shift */

/** \brief Number of possible priorities */
#define ETH_MAC_VLAN_PRIO_NUM_MAX  8U

#if (ETH_QOS_SUPPORT == STD_ON)
#define ETH_MAC_HW_QUEUE_TX_MAX  ETH_QOS_HW_QUE_TX_NO_CTRL_MAX
#else /* (ETH_QOS_SUPPORT == STD_ON) */
#define ETH_MAC_HW_QUEUE_TX_MAX (ETH_CTRL_CFG_INST_NO)
#endif /* (ETH_QOS_SUPPORT == STD_ON) */

/** \brief Macro returns the VLAN priority (3 bit) from a byte */
#define ETH_MAC_VLAN_PRIO_CONVERT( Byte) \
  ((uint8) ( ( (Byte) >> ETH_MAC_VLAN_PRIO_BIT_SHIFT ) & ETH_MAC_VLAN_PRIO_MASK ) )

#if (ETH_QOS_SUPPORT == STD_ON)
#define ETH_MAC_HW_QUEUE_RX_MAX  ETH_QOS_HW_QUE_RX_NO_CTRL_MAX
#else /* (ETH_QOS_SUPPORT == STD_ON) */
#define ETH_MAC_HW_QUEUE_RX_MAX (ETH_CTRL_CFG_INST_NO)
#endif /* (ETH_QOS_SUPPORT == STD_ON) */


/** \brief Check if a memory block is inside a memory range */
#define ETH_MAC_INSIDE_MEMRANGE( pBlk, BlkLen, pMemStart, MemSize) \
  (  ((pBlk) >= (pMemStart)) && ( ((pBlk)+(BlkLen)) <= ((pMemStart)+(MemSize)) ) && (BlkLen > 0U) )

/** \brief Check if a memory block is inside a memory section */
#define ETH_MAC_INSIDE_MEMSEC( pBlk, BlkLen, MemSecIdx) \
  ETH_MAC_INSIDE_MEMRANGE((pBlk),(BlkLen),Eth_MemSecLst[(MemSecIdx)],Eth_MemSecSizeLst[(MemSecIdx)])

/** \brief MAC function list number */
#define ETH_MAC_FUNC_LST_NO  1U

/*==================[macro checks]==========================================*/

/*==================[type definitions]======================================*/

/** \brief Type of buffer index which is used Eth internally.
 *
 * Since the number of all tx buffers of all controllers are limited to 65536 only uint16
 * is used internally.
 */
typedef uint16 Eth_MacBufIdxType;

/** \brief Defines the type of the received buffer */
#define ETH_MAC_BUFRX_NO_FRAME        0x00U  /* no buffer received */
#define ETH_MAC_BUFRX_SINGLE          0x01U  /* single buffer frame */
#define ETH_MAC_BUFRX_MULTI_CONTINUE  0x02U  /* a multiple buffer frame which is not complete */
#define ETH_MAC_BUFRX_MULTI_COMPLETE  0x03U  /* a multiple buffer frame which is complete */
#define ETH_MAC_BUFRX_INVALID_FRAME   0x04U  /* a invalid single/multiple buffer frame */
#define ETH_MAC_BUFRX_MULTI_OVERFLOW  0x05U  /* a multiple buffer frame which is too big for all
                                              * buffers
                                              */
typedef uint8 Eth_MacBufRxTypeType;

/** \brief Defines the type of the received frame */
#define ETH_MAC_FRAMERX_UNIQUE        0U  /* unique cast frame */
#define ETH_MAC_FRAMERX_BROADCAST     1U  /* broad cast frame */
#define ETH_MAC_FRAMERX_MULTICAST     2U  /* multi cast frame */
#define ETH_MAC_FRAMERX_MNG           3U  /* multi cast network management frame */
#define ETH_MAC_FRAMERX_SKIP        255U  /* Skip to request the frame type. */
typedef uint8 Eth_MacFrameTypeType;

/** \brief Contains info about the actual rx frame. */
typedef struct
{
#if (ETH_GETCOUNTERVALUES_SUPPORT == STD_ON)
  uint32 DropMc;      /* Count the dropped multicast frames for this rx queue */
#endif /* (ETH_GETCOUNTERVALUES_SUPPORT == STD_ON) */
  uint16 BdIdx;      /* holds RxBD index of the rx frame, in case of multi buffer the first one */
  uint16 BdIdxLast; /* holds RxBDIdx which is linked to the last buf (in case of multi buf.) */
  uint16 BdIdxLUsd; /* holds the last used RxBDIdx (could be ctxt buf desc or equal to BdIdxLast).*/
  uint16 FrameLen;
  Eth_MacBufRxTypeType BufRxType;
  Eth_MacFrameTypeType FrameRxType;
  uint8 CtrlIdx;  /* Index of the controller for this Rx queue. */
  uint8 QueRxIdx; /* Index of the Rx queue (is equal with index of the array). */
  boolean NxtBufAvail;
  P2VAR( Eth_DataType, AUTOMATIC, ETH_APPL_DATA) pData; /* Actual data ptr. */
#if (ETH_SUPPORT_RETRANSMIT == STD_ON)
  uint16 BufRxIdx; /* Rx buffer index */
  boolean ReTxTrig; /* Indication if a re-transmission was triggered. */
#endif /* (ETH_SUPPORT_RETRANSMIT == STD_ON) */
} Eth_MacRxInfoType;

/** \brief MAC function pointer to init the MAC layer
*
* This function inits the MAC layer and prepares the MAC for further calls.
*
*/
typedef P2FUNC(void, ETH_CODE, Eth_MacInitFpType )
(
  void
);

/** \brief MAC function pointer to reset controller
*
* This function reset the eth controller and clears all pending eth interrupts.
*
* \param[in] CtrlIdx Controller index.
*/
typedef P2FUNC(Std_ReturnType, ETH_CODE, Eth_MacControllerResetFpType )
(
  uint8 CtrlIdx
);

/** \brief MAC function pointer to controller check after reset
*
* This function checks if the eth controller is in the state after the reset.
*
* \param[in] CtrlIdx Controller index.
* \return TRUE The eth controller is in the state after reset
* \return FALSE The eth controller is not in the state after reset
*/
typedef P2FUNC(Std_ReturnType, ETH_CODE, Eth_MacControllerCheckAfterResetFpType)
(
  uint8 CtrlIdx
);

/** \brief MAC function pointer to mii initialize
*
* This function initializes the MII interface of the eth controller (all needed registers of the
* eth controller to enable MII communication (Eth_ReadMii() and Eth_WriteMii()).
*
* \param[in] CtrlIdx Controller index.
*/
typedef P2FUNC(Std_ReturnType, ETH_CODE, Eth_MacMiiInitFpType)
(
  uint8 CtrlIdx
);

/** \brief MAC function pointer to controller initialize
*
* This function initializes the eth controller (all needed registers of the eth controllers are
* written according the configuration).
*
* \param[in] CtrlIdx Controller index.
*/
typedef P2FUNC(Std_ReturnType, ETH_CODE, Eth_MacControllerInitFpType)
(
  uint8 CtrlIdx
);

/** \brief MAC function ponter to controller activation
*
* This function activates the eth controller.
*
* \param[in] CtrlIdx Controller index.
*/
typedef P2FUNC(Std_ReturnType, ETH_CODE, Eth_MacControllerActFpType)
(
  uint8 CtrlIdx
);

/** \brief MAC function ponter to controller deactivation
*
* This function de activates the eth controller.
*
* \param[in] CtrlIdx Controller index.
*/
typedef P2FUNC(Std_ReturnType, ETH_CODE, Eth_MacControllerDeactFpType)
(
  uint8 CtrlIdx
);

/** \brief MAC function ponter to initialize rx buffer descriptor
*
* This function initializes the provided rx buffer descriptors.
*
* \param[in] CtrlIdx Controller index
* \param[in] BdRxIdx Rx buffer descriptor index
* \param[in] BufAddr Buffer address for this buffer descriptor
* \param[in] BufLen Buffer length
*/
typedef P2FUNC(void, ETH_CODE, Eth_MacInitRxBdFpType)
(
  uint8 CtrlIdx,
  uint8 QueRxIdx,
  uint16 BdRxIdx,
  P2VAR(Eth_DataType, TYPEDEF, ETH_APPL_DATA) BufAddr,
  uint16 BufLen
);

/** \brief MAC function ponter to clear rx buffer descriptor
*
* This function clears the provided rx buffer descriptors.
*
* \param[in] CtrlIdx Controller index
* \param[in] BdRxIdx Rx buffer descriptor index
*/
typedef P2FUNC(void, ETH_CODE, Eth_MacBdRxClearFpType)
(
  uint8 CtrlIdx,
  uint8 QueRxIdx,
  uint16 BdRxIdx
);

/** \brief MAC function ponter to initialize tx buffer descriptor
*
* This function initializes the provided tx buffer descriptors.
*
* \param[in] CtrlIdx Controller index
* \param[in] BdTxIdx Tx buffer descriptor index
* \param[in] BufAddr Buffer address for this buffer descriptor
* \param[in] BdLast Indication if this buffer descriptor is the last one in the sequence
*/
typedef P2FUNC(void, ETH_CODE, Eth_MacInitTxBdFpType)
(
    uint8 CtrlIdx,
    uint8 QueTxBdIdx,
    uint16 BdTxIdx
);

/** \brief MAC function ponter to initialize rx buffer descriptor registers
*
* This function initializes the rx buffer descriptors registers.
*
* \param[in] CtrlIdx Controller index
*/
typedef P2FUNC(void, ETH_CODE, Eth_MacInitRxBdRegistersFpType)
(
  uint8 CtrlIdx,
  uint8 QueRxIdx
);

/** \brief MAC function ponter to initialize tx buffer descriptor registers
*
* This function initializes the tx buffer descriptors registers.
*
* \param[in] CtrlIdx Controller index
*/
typedef P2FUNC(void, ETH_CODE, Eth_MacInitTxBdRegistersFpType)
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx
);

/** \brief MAC function ponter to get next free tx buffer descriptor
*
* This function returns the next free tx buffer descriptor
*
* \param[in] CtrlIdx Controller index
* \return Index of the next free tx buffer descriptor
*/
typedef P2FUNC(uint16, ETH_CODE, Eth_MacGetNextTxBdFpType)
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx
);

/** \brief MAC function pointer to increment to next free tx buffer descriptor
*
* This function increments the index so that it leads to the next free tx buffer descriptor
*
* \param[in] CtrlIdx Controller index
*/
typedef P2FUNC(void, ETH_CODE, Eth_MacIncNextTxBdFpType)
(
    uint8 CtrlIdx,
    uint8 QueTxBdIdx
);

/** \brief Defines the flags for transmitting a buffer */
#define ETH_MAC_FBUFTX_FSINGLE     0x00U /* Single buffer frame */
#define ETH_MAC_FBUFTX_FSTART      0x01U /* Start buffer of a multiple buffer frame */
#define ETH_MAC_FBUFTX_FMID        0x02U /* Middle buffer of a multiple buffer frame */
#define ETH_MAC_FBUFTX_FEND        0x03U /* End buffer of a multiple buffer frame */
#define ETH_MAC_FBUFTX_FCTX        0x04U /* Ctx buffer descriptor should be written */
#define ETH_MAC_FBUFTX_FMASK       0x07U /* Mask of frame buffer type */
#define ETH_MAC_FBUFTX_CONF        0x10U /* TxConfirmation should be called */
#define ETH_MAC_FBUFTX_NEEDS_CSUM  0x20U /* Request HW csum offloaing */
#define ETH_MAC_FBUFTX_IRQ         0x40U /* Request tx interrupt */
#define ETH_MAC_FBUFTX_EGRESS_TS   0x80U /* Egress time stamp is requested */
typedef uint8 Eth_MacBufTxTypeType;

/** \brief Struct for tx frame (used for MacTxBdFillTxFp call) */
typedef struct
{
  P2VAR(Eth_DataType, TYPEDEF, ETH_APPL_DATA) pBuf;
  uint32 BufLen;
  Eth_MacBufIdxType BufIdxInt;
  Eth_MacBufTxTypeType BufTxTyp;  /* Tx buffer type */
  uint8 QueTxBufIdx;
} Eth_BdrTxFramInfoType;

/** \brief MAC function pointer to fill tx buffer descriptor
*
* This function fill up the provided Tx buffer descriptor for transmission
*
* \param[in] CtrlIdx Controller index
* \param[in] BdTxIdx Tx buffer descriptor index
* \param[in] BufLen buffer length
* \param[in] BufAddr Buffer address
* \param[in] EgressReq Indication if egress time stamp is requested
*/
typedef P2FUNC(void, ETH_CODE, Eth_MacTxBdFillTxFpType)
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx,
  uint16 BdTxIdx,
  CONSTP2VAR(Eth_BdrTxFramInfoType, TYPEDEF, ETH_APPL_DATA) pFramInfo
);

/** \brief MAC function pointer to trigger transmission
*
* This function triggers a transmission (of the already provided buffer descriptor)
*
* \param[in] CtrlIdx Controller index
*/
typedef P2FUNC(void, ETH_CODE, Eth_MacTrigTxFpType)
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx
);

/** \brief MAC function pointer to get next transmitted tx buffer descriptor
*
* This function returns the next transmitted buffer descriptor
*
* \param[in] CtrlIdx Controller index
* \return Index of the next transmitted tx buffer descriptor
* \return ETH_MAC_BUF_IDX_TX_NONE No new tx buffer descriptor was transmitted
*/
typedef P2FUNC(uint16, ETH_CODE, Eth_MacGetNxtTransmittedBdIdxFpType)
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx
);

/** \brief MAC function pointer to get next received buffer descriptor info
*
* This function checks if there is a new frame received and returns info data about this received
* frame.
*
* \param[in] CtrlIdx Controller index
* \param[out] BdRxInfoPtr Pointer to the info data, which will be filled by this function
* \param[in] KeepValidFrame Indication if a received valid frame should be also retrieved from the
*                           queue or should be kept into the queue so that it can be retrieved
*                           with the next function call (invalid frames are always retrieved from
*                           the queue)
* \param[in] - PrioQue - Indicates if the processing is done for a prio queue
*/
typedef P2FUNC(void, ETH_CODE, Eth_MacGetNxtReceivedBdInfoFpType)
(
  const uint8 CtrlIdx,
  CONSTP2VAR(Eth_MacRxInfoType, AUTOMATIC, ETH_APPL_DATA) pRxInfo,
  const boolean KeepValidFrame
);

/** \brief MAC function pointer to clear rx event interrupt flag
*
* This function clears the rx event interrupt flag.
*
* \param[in] CtrlIdx Controller index
*/
typedef P2FUNC(void, ETH_CODE, Eth_MacClearRxIrqFlagFpType)
(
  uint8 CtrlIdx
);

/** \brief MAC function pointer to check if rx event interrupt flag is set
*
* This function checks if the rx event interrupt flag is set
*
* \param[in] CtrlIdx Controller index
* \return TRUE The rx event interrupt flag is set
* \return FALSE The rx event interrupt flag is not set
*/
typedef P2FUNC(boolean, ETH_CODE, Eth_MacIsRxIrqFlagSetFpType)
(
  uint8 CtrlIdx
);

/** \brief MAC function pointer to check if rx interrupt is enabled
*
* This function checks if the rx interrupt is enabled.
*
* \param[in] CtrlIdx Controller index
* \return TRUE The rx interrupt is enabled
* \return FALSE The rx interrupt flag is not enabled
*/
typedef P2FUNC(boolean, ETH_CODE, Eth_MacIsRxIrqEnabledFpType)
(
  uint8 CtrlIdx
);

/** \brief Eth set rx interrupt usercallout mode
*
* This function set the mode of the rx interrupt usercallout.
*
* \param[in] CtrlIdx Controller index
* \param[in] QueRxIdx Rx queue index
* \param[in] Mode New mode
*/
typedef P2FUNC(void, ETH_CODE, Eth_MacSetRxIrqModeFpType)
(
  const uint8 CtrlIdx,
  const uint8 QueRxIdx,
  const Eth_ModeType Mode
);

/** \brief MAC function pointer to clears the tx event interrupt flag
*
* This function clears the tx event interrupt flag.
*
* \param[in] CtrlIdx Controller index
*/
typedef P2FUNC(void, ETH_CODE, Eth_MacClearTxIrqFlagFpType)
(
  uint8 CtrlIdx
);

/** \brief MAC function pointer to check if tx event interrupt flag is set
*
* This function checks if the tx event interrupt flag is set
*
* \param[in] CtrlIdx Controller index
* \return TRUE The tx event interrupt flag is set
* \return FALSE The tx event interrupt flag is not set
*/
typedef P2FUNC(boolean, ETH_CODE, Eth_MacIsTxIrqFlagSetFpType)
(
  uint8 CtrlIdx
);

/** \brief MAC function pointer to check if tx interrupt is enabled
*
* This function checks if the tx interrupt is enabled.
*
* \param[in] CtrlIdx Controller index
* \return TRUE The tx interrupt is enabled
* \return FALSE The tx interrupt flag is not enabled
*/
typedef P2FUNC(boolean, ETH_CODE, Eth_MacIsTxIrqEnabledFpType)
(
  uint8 CtrlIdx
);

/** \brief Eth set rx interrupt usercallout mode
*
* This function set the mode of the rx interrupt usercallout.
*
* \param[in] CtrlIdx Controller index
* \param[in] QueTxBufIdx Tx buffer queue index
* \param[in] Mode New mode
*/
typedef P2FUNC(void, ETH_CODE, Eth_MacSetTxIrqModeFpType)
(
  const uint8 CtrlIdx,
  const uint8 QueTxBufIdx,
  const Eth_ModeType Mode
);

/** \brief MAC function pointer to rx frame lost
*
* This function checks a rx frame was lost (because the provided buffers were too small)
*
* \param[in] CtrlIdx Controller index
* \return TRUE A rx frame was lost
* \return FALSE No rx frame was lost
*/
typedef P2FUNC(boolean, ETH_CODE, Eth_MacRxFrameLostFpType)
(
    uint8 CtrlIdx,
    uint8 QueRxIdx
);

/** \brief MAC function pointer to insert source physical address
*
* This function copies the source physical into the frame before it is transmitted
*
* \param[in] CtrlIdx - Controller index
* \param[in] BufAddr - Buffer address, start address of the tx frame
*/
typedef P2FUNC( void, ETH_CODE, Eth_MacInsertSrcPhyAddrFpType)
(
  uint8 CtrlIdx,
  P2VAR(Eth_DataType, TYPEDEF, ETH_APPL_DATA) BufAddr
);

/** \brief Process of a received frame
*
* This function processed a received frame. It make some checks, calculate the payload
* address and finaly it calls the EthIf_RxIndication function with the received frame.
*
* \param[in] CtrlIdx Controller index.
* \param[in] pRxInfo Pointer to the Rx info struct of the received frame
* \retval TRUE A valid frame was received and EthIf_RxIndication was called.
* \retval FALSE A not valid frame was received (no EthIf_RxIndication was called)
*/
typedef P2FUNC(boolean, ETH_CODE, Eth_BdrProcessRxFrameFpType)
(
  const uint8 CtrlIdx,
  CONSTP2VAR(Eth_MacRxInfoType, AUTOMATIC, ETH_APPL_DATA) pRxInfo
);

#if (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON)
/** \brief MAC function pointer to add physical address into filter
*
* This function add the provided physical address into the multi cast filter so that frames to
* this address are passing the filter and are received.
* Remark: Filtering is done on a CRC hash value (thus it is not unique).
*
* \param[in] CtrlIdx Controller index
* \param[in] PhysAddrPtr Pointer to the physical address (MAC address)
* \param[in] AddrIdx - Index of the address which is added to the pool
*/
typedef P2FUNC(void, ETH_CODE, Eth_MacAddPhysAddrFilterFpType)
(
  uint8 CtrlIdx,
  P2CONST(uint8, AUTOMATIC, ETH_APPL_DATA) PhysAddrPtr,
  uint16 AddrIdx
);

/** \brief MAC function pointer to remove physical address from filter
*
* This function remove the provided physical address from the multi cast filter so that frames to
* this address are filtered and discarded
* Remark: Filtering is done on a CRC hash value (thus it is not unique).
*
* \param[in] CtrlIdx - Controller index
* \param[in] PhysAddrPtr - Pointer to the physical address (MAC address)
* \param[in] AddrIdx - Index of the address which is removed from the pool
*/
typedef P2FUNC(void, ETH_CODE, Eth_MacRemovePhysAddrFilterFpType)
(
  uint8 CtrlIdx,
  P2CONST(uint8, AUTOMATIC, ETH_APPL_DATA) PhysAddrPtr,
  uint16 AddrIdx
);

/** \brief MAC function pointer to flush of the physical address filter
*
* This function flash the multi cast filter so that afterwards all frames are received.
*
* \param[in] CtrlIdx Controller index
*/
typedef P2FUNC(void, ETH_CODE, Eth_MacFlushPhysAddrFilterFpType)
(
  uint8 CtrlIdx
);

/** \brief MAC function pointer to switch the promiscuous mode
*
* This function enable or disable the promiscuous mode of the eth controller.
*
* \param[in] CtrlIdx Controller index
* \param[in] Action Enable the promiscuous mode (TRUE) or disable it (FALSE)
*/
typedef P2FUNC(void, ETH_CODE, Eth_MacPromiscuousModeFpType)
(
  uint8 CtrlIdx,
  boolean Action
);

#endif /* (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON) */
/** \brief MAC function pointer to get the physical address of the controller
*
* This function retrieves physical address of the controller
*
* \param[in] CtrlIdx Controller index
* \param[out] PhysAddrPtr Physical address pointer
*/
typedef P2FUNC(void, ETH_CODE, Eth_MacGetPhysAddrFpType)
(
  uint8 CtrlIdx,
  P2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) PhysAddrPtr
);

/** \brief MAC function pointer to set the physical address of the controller
*
* This function sets physical address of the controller
*
* \param[in] CtrlIdx Controller index
* \param[in] PhysAddrPtr Physical address pointer
*/
typedef P2FUNC(void, ETH_CODE, Eth_MacSetPhysAddrFpType)
(
  uint8 CtrlIdx,
  P2CONST(uint8, AUTOMATIC, ETH_APPL_DATA) PhysAddrPtr
);

#if (ETH_ANY_MII_SUPPORT == STD_ON)
/** \brief MAC function pointer to write operation for MII interface
*
* This function performs write MII operation
*
* \param[in] CtrlIdx Controller index
* \param[in] TrcvIdx Index of the transceiver
* \param[in] RegIdx Index of the register on which write operation is performed
* \param[in] RegVal Value to be written to the register
* \return E_OK Value was successfuly written to the register
* \return ETH_E_NO_ACCESS Value could not be written to the register
*/
typedef P2FUNC(Eth_ReturnType, ETH_CODE, Eth_MacWriteMiiFpType)
(
  uint8 CtrlIdx,
  uint8 TrcvIdx,
  uint8 RegIdx,
  uint16 RegVal
);

/** \brief MAC function pointer to read operation for MII interface
*
* This function performs read MII operation
*
* \param[in] CtrlIdx Controller index
* \param[in] TrcvIdx Index of the transceiver
* \param[in] RegIdx Index of the register on which read operation is performed
* \param[out] RegValPtr Pointer to store Value read from the register
* \return E_OK Value was successfuly read from the register
* \return ETH_E_NO_ACCESS Value could not be read from the register
*/
typedef P2FUNC(Eth_ReturnType, ETH_CODE, Eth_MacReadMiiFpType)
(
  uint8 CtrlIdx,
  uint8 TrcvIdx,
  uint8 RegIdx,
  P2VAR(uint16, AUTOMATIC, ETH_APPL_DATA) RegValPtr
);
#endif /* ETH_ANY_MII_SUPPORT == STD_ON */

#if (ETH_ANY_MMD_SUPPORT == STD_ON)
/** \brief MAC function pointer to write operation for MMD interface
*
* This function performs write MMD operation
*
* \param[in] CtrlIdx Controller index
* \param[in] TrcvIdx Index of the transceiver
* \param[in] Mmd Index of the MDIO manageable device
* \param[in] RegAddress Address of the register on which write operation is performed
* \param[in] RegVal Value to be written to the register
* \return E_OK Value was successfuly written to the register
* \return E_NOT_OK Value could not be written to the register
*/
typedef P2FUNC(Std_ReturnType, ETH_CODE, Eth_MacWriteMmdFpType)
(
  uint8 CtrlIdx,
  uint8 TrcvIdx,
  uint8 Mmd,
  uint16 RegAddress,
  uint16 RegVal
);

/** \brief MAC function pointer to read operation for MMD interface
*
* This function performs read MMD operation
*
* \param[in] CtrlIdx Controller index
* \param[in] TrcvIdx Index of the transceiver
* \param[in] Mmd Index of the MDIO manageable device
* \param[in] RegAddress Address of the register on which read operation is performed
* \param[out] RegValPtr Pointer to store Value read from the register
* \return E_OK Value was successfuly read from the register
* \return E_NOT_OK Value could not be read from the register
*/
typedef P2FUNC(Std_ReturnType, ETH_CODE, Eth_MacReadMmdFpType)
(
  uint8 CtrlIdx,
  uint8 TrcvIdx,
  uint8 Mmd,
  uint16 RegAddress,
  P2VAR(uint16, AUTOMATIC, ETH_APPL_DATA) RegValPtr
);
#endif /* (ETH_ANY_MMD_SUPPORT == STD_ON) */

/** \brief MAC function pointer to read operation for statistical counters of the controller
*
* This function performs read operation on statistical counters of the controller
*
* \param[in] CtrlIdx Controller index
* \param[in] CtrOffs Offset of the statistical counter register
* \param[out] CtrValPtr Value read from the register
*/
typedef P2FUNC(void, ETH_CODE, Eth_MacGetCounterStateFpType)
(
  uint8 CtrlIdx,
  uint16 CtrOffs,
  P2VAR(uint32, AUTOMATIC, ETH_APPL_DATA) CtrValPtr
);

#if (ETH_ANY_COUNTER_SUPPORT == STD_ON)

/** \brief MAC function pointer to read operation for statistical counters of the controller
*
* This function performs read operation on statistical counters of the controller
*
* \param[in] CtrlIdx Controller index
* \param[out] CtrValPtr Values to read from the register
* \return E_OK At least one counter is present
* \return E_NOT_OK No counters present
*/
typedef P2FUNC(Std_ReturnType, ETH_CODE, Eth_MacGetCounterValuesFpType)
(
  uint8 CtrlIdx,
  P2VAR(Eth_CounterType, AUTOMATIC, EBSTUBS_APPL_DATA) CounterPtr
);

/** \brief MAC function pointer to read operation for statistical counters related to Rx operation
*
* This function performs read operation on statistical counters of the controller
*
* \param[in] CtrlIdx Controller index
* \param[out] RxStatsPtr Values to read from the register
* \return E_OK At least one counter is present
* \return E_NOT_OK No counters present
*/
typedef P2FUNC(Std_ReturnType, ETH_CODE, Eth_MacGetRxStatsFpType)
(
  uint8 CtrlIdx,
  P2VAR(Eth_RxStatsType, AUTOMATIC, EBSTUBS_APPL_DATA) RxStatsPtr
);

/** \brief MAC function pointer to read operation for statistical counters related to Tx operation
*
* This function performs read operation on statistical counters of the controller
*
* \param[in] CtrlIdx Controller index
* \param[out] TxStatsPtr Values to read from the register
* \return E_OK At least one counter is present
* \return E_NOT_OK No counters present
*/
typedef P2FUNC(Std_ReturnType, ETH_CODE, Eth_MacGetTxStatsFpType)
(
  uint8 CtrlIdx,
  P2VAR(Eth_TxStatsType, AUTOMATIC, EBSTUBS_APPL_DATA) TxStatsPtr
);

/** \brief MAC function pointer to read operation for statistical counters related to Tx operation errors
*
* This function performs read operation on statistical counters of the controller
*
* \param[in] CtrlIdx Controller index
* \param[out] TxErrorCounterValuesPtr Values to read from the register
* \return E_OK At least one counter is present
* \return E_NOT_OK No counters present
*/
typedef P2FUNC(Std_ReturnType, ETH_CODE, Eth_MacGetTxErrorCounterValuesFpType)
(
  uint8 CtrlIdx,
  P2VAR(Eth_TxErrorCounterValuesType, AUTOMATIC, EBSTUBS_APPL_DATA) TxErrorCounterValuesPtr
);

#endif /* (ETH_ANY_COUNTER_SUPPORT == STD_ON) */

#if (ETH_GLOBAL_TIME_SUPPORT == STD_ON)

/** \brief MAC function pointer to get global time of the PTP counter
*
* This function gets current PTP counter value
*
* \param[in] CtrlIdx Controller index
* \param[out] TimeQualPtr Quality of the provided time stamp
* \param[out] TimeStampPtr Current global time value
* \return E_OK Time stamp successfuly retrieved
* \return E_NOT_OK Time stamp not successfuly retrieved
*/
typedef P2FUNC(Std_ReturnType, ETH_CODE, Eth_MacGetCurrentTimeFpType)
(
  uint8 CtrlIdx,
  P2VAR(Eth_TimeStampQualType, AUTOMATIC, ETH_APPL_DATA) TimeQualPtr,
  P2VAR(Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) TimeStampPtr
);

/** \brief MAC function pointer to set global time of the PTP counter
*
* This function sets provided time stamp as current PTP counter value
*
* \param[in] CtrlIdx Controller index
* \param[in] TimeStampPtr Time stamp to be set
* \return E_OK Time stamp successfuly set
* \return E_NOT_OK Time stamp not successfuly set
*/

typedef P2FUNC(Std_ReturnType, ETH_CODE, Eth_MacSetGlobalTimeFpType)
(
  uint8 CtrlIdx,
  P2CONST(Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) TimeStampPtr
);

/** \brief MAC function pointer to save tx time stamp
*
* This function saves the tx time stamp into the memory (for later retrieving).
*
* \param[in] CtrlIdx Controller index
* \param[in] BdTxIdx Tx buffer descriptor index
* \param[in] BufTxIdxInt Internal tx buffer index
*/
typedef P2FUNC(void, ETH_CODE, Eth_MacTxTimeStampSaveFpType)
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx,
  uint16 BdTxIdx,
  uint16 BufTxIdxInt
);

/** \brief MAC function pointer to get rx time stamp
*
* This function returns the rx time stamp from the provided tx buffer.
*
* \param[in] CtrlIdx Controller index
* \param[in] BufTxIdxInt Internal tx buffer index
* \param[out] TimeStampPtr Pointer to the time stamp quality
* \param[out] TimeStampPtr Pointer to the time stamp struct which will be filled
*/
typedef P2FUNC(void, ETH_CODE, Eth_MacGetEgressTimeStampFpType)
(
  uint8 CtrlIdx,
  uint16 BufTxIdxInt,
  P2VAR(Eth_TimeStampQualType, AUTOMATIC, ETH_APPL_DATA) TimeQualPtr,
  P2VAR(Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) TimeStampPtr
);

/** \brief MAC function pointer to get ingress time stamp
*
* This function returns the ingress time stamp from the provided rx buffer.
*
* \param[in] CtrlIdx Controller index
* \param[in] BdRxIdx Rx buffer descriptor index
* \param[out] TimeQualPtr Pointer to the time stamp quality struct which will be filled
* \param[out] TimeStampPtr Pointer to the time stamp struct which will be filled
*/
typedef P2FUNC(void, ETH_CODE, Eth_MacGetIngressTimeStampFpType)
(
  const uint8 CtrlIdx,
  CONSTP2CONST(Eth_MacRxInfoType, AUTOMATIC, ETH_APPL_DATA) BdRxInfoPtr,
  CONSTP2VAR(Eth_TimeStampQualType, AUTOMATIC, ETH_APPL_DATA) TimeQualPtr,
  CONSTP2VAR(Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) TimeStampPtr
);

#endif /* (ETH_GLOBAL_TIME_SUPPORT == STD_ON) */
#if (ETH_QOS_SUPPORT == STD_ON)
/** \brief MAC function pointer to initialization transmit priority buffer descriptor registers
*
* This function initializes the registers for the priority transmit buffer descriptors of the
* provided HW stream.
*
* \param[in] CtrlIdx - Controller index
* \param[in] QueTxBdIdx - Tx buffer descriptor queue index
*/
typedef P2FUNC(void, ETH_CODE, Eth_MacInitTxPrioBdRegistersFpType)
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx
);

/** \brief MAC function pointer to clear priority tx event interrupt flag
*
* This function clears the priority tx event interrupt flag of the provided HW queue.
*
* \param[in] CtrlIdx - Controller index
* \param[in] HwQueTx - Tx HW queue
*/
typedef P2FUNC(void, ETH_CODE, Eth_MacClearPrioTxIrqFlagFpType)
(
    uint8 CtrlIdx,
    Eth_HwQueTxType HwQueTx
);

/** \brief MAC function pointer to check if tx priority event interrupt flag is set
*
* This function checks if the tx priority event interrupt flag of the provided HW queue is set.
*
* \param[in] CtrlIdx - Controller index
* \param[in] HwQueTx - Tx HW queue
* \return TRUE The tx event interrupt flag is set
* \return FALSE The tx event interrupt flag is not set
*/
typedef P2FUNC(uint8, ETH_CODE, Eth_MacIsPrioTxIrqGetQueTxBdIdxFpType)
(
    uint8 CtrlIdx,
    Eth_HwQueTxType HwQueTx
);

/** \brief MAC function pointer to check if tx priority interrupt is enabled
*
* This function checks if the tx priority interrupt of the provided HW queue is enabled.
*
* \param[in] CtrlIdx - Controller index
* \param[in] HwQueTx - Tx HW queue
* \return TRUE The tx interrupt is enabled
* \return FALSE The tx interrupt flag is not enabled
*/
typedef P2FUNC(boolean, ETH_CODE, Eth_MacIsPrioTxIrqEnabledFpType)
(
    uint8 CtrlIdx,
    Eth_HwQueTxType HwQueTx
);
#endif /* (ETH_QOS_SUPPORT == STD_ON) */
#if (ETH_QOS_SUPPORT == STD_ON)
/** \brief MAC function pointer to initialization receive priority buffer descriptor registers
*
* This function initializes the registers for the priority receive buffer descriptors of the
* provided HW stream.
*
* \param[in] CtrlIdx - Controller index
* \param[in] QueRxIdx - Rx queue index
*/
typedef P2FUNC(void, ETH_CODE, Eth_MacInitRxPrioBdRegistersFpType)
(
  uint8 CtrlIdx,
  uint8 QueRxIdx
);

/** \brief MAC function pointer to clear priority rx event interrupt flag
*
* This function clears the priority rx event interrupt flag of the provided HW queue.
*
* \param[in] CtrlIdx - Controller index
* \param[in] HwQueRx - Rx HW queue
*/
typedef P2FUNC(void, ETH_CODE, Eth_MacClearPrioRxIrqFlagFpType)
(
  uint8 CtrlIdx,
  Eth_HwQueRxType HwQueRx
);

/** \brief MAC function pointer to check if rx priority event interrupt flag is set
*
* This function checks if the rx priority event interrupt flag of the provided HW queue is set.
*
* \param[in] CtrlIdx - Controller index
* \param[in] HwQueRx - Rx HW queue
* \return TRUE The rx event interrupt flag is set
* \return FALSE The rx event interrupt flag is not set
*/
typedef P2FUNC(uint8, ETH_CODE, Eth_MacIsPrioRxIrqGetQueRxIdxFpType)
(
    uint8 CtrlIdx,
    Eth_HwQueRxType HwQueRx
);

/** \brief MAC function pointer to check if rx priority interrupt is enabled
*
* This function checks if the rx priority interrupt of the provided HW queue is enabled.
*
* \param[in] CtrlIdx - Controller index
* \param[in] HwQueRx - Rx HW queue
* \return TRUE The rx interrupt is enabled
* \return FALSE The rx interrupt flag is not enabled
*/
typedef P2FUNC(boolean, ETH_CODE, Eth_MacIsPrioRxIrqEnabledFpType)
(
    uint8 CtrlIdx,
    Eth_HwQueRxType HwQueRx
);
#endif /* (ETH_QOS_SUPPORT == STD_ON) */

/** \brief Function pointer type of all MAC functions */
typedef struct
{
  Eth_MacInitFpType                       MacInitFp;
  Eth_MacControllerResetFpType            MacControllerResetFp;
  Eth_MacControllerCheckAfterResetFpType  MacControllerCheckAfterResetFp;
  Eth_MacMiiInitFpType                    MacMiiInitFp;
  Eth_MacControllerInitFpType             MacControllerInitFp;
  Eth_MacControllerActFpType              MacControllerActFp;
  Eth_MacControllerDeactFpType            MacControllerDeactFp;
  Eth_MacInitRxBdFpType                   MacInitRxBdFp;
  Eth_MacBdRxClearFpType                  MacBdRxClearFp;
  Eth_MacInitTxBdFpType                   MacInitTxBdFp;
  Eth_MacInitRxBdRegistersFpType          MacInitRxBdRegistersFp;
  Eth_MacInitTxBdRegistersFpType          MacInitTxBdRegistersFp;
  Eth_MacGetNextTxBdFpType                MacGetNextTxBdFp;
  Eth_MacIncNextTxBdFpType                MacIncNextTxBdFp;
  Eth_MacTxBdFillTxFpType                 MacTxBdFillTxFp;
  Eth_MacTrigTxFpType                     MacTrigTxFp;
  Eth_MacGetNxtTransmittedBdIdxFpType     MacGetNxtTransmittedBdIdxFp;
  Eth_MacGetNxtReceivedBdInfoFpType       MacGetNxtReceivedBdInfoFp;
  Eth_MacClearRxIrqFlagFpType             MacClearRxIrqFlagFp;
  Eth_MacIsRxIrqFlagSetFpType             MacIsRxIrqFlagSetFp;
  Eth_MacIsRxIrqEnabledFpType             MacIsRxIrqEnabledFp;
  Eth_MacSetRxIrqModeFpType               MacSetRxIrqModeFp;
  Eth_MacClearTxIrqFlagFpType             MacClearTxIrqFlagFp;
  Eth_MacIsTxIrqFlagSetFpType             MacIsTxIrqFlagSetFp;
  Eth_MacIsTxIrqEnabledFpType             MacIsTxIrqEnabledFp;
  Eth_MacSetTxIrqModeFpType               MacSetTxIrqModeFp;
  Eth_MacRxFrameLostFpType                MacRxFrameLostFp;
  Eth_MacInsertSrcPhyAddrFpType           MacInsertSrcPhyAddrFp;
  Eth_BdrProcessRxFrameFpType             BdrProcessRxFrameFp;
#if (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON)
  Eth_MacAddPhysAddrFilterFpType          MacAddPhysAddrFilterFp;
  Eth_MacRemovePhysAddrFilterFpType       MacRemovePhysAddrFilterFp;
  Eth_MacFlushPhysAddrFilterFpType        MacFlushPhysAddrFilterFp;
  Eth_MacPromiscuousModeFpType            MacPromiscuousModeFp;
#endif /* (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON) */
  Eth_MacGetPhysAddrFpType                MacGetPhysAddrFp;
  Eth_MacSetPhysAddrFpType                MacSetPhysAddrFp;
  Eth_MacGetCounterStateFpType            MacGetCounterStateFp;
#if (ETH_ANY_COUNTER_SUPPORT == STD_ON)
  Eth_MacGetCounterValuesFpType           MacGetCounterValuesFp;
  Eth_MacGetRxStatsFpType                 MacGetRxStatsFp;
  Eth_MacGetTxStatsFpType                 MacGetTxStatsFp;
  Eth_MacGetTxErrorCounterValuesFpType    MacGetTxErrorCounterValuesFp;
#endif /* (ETH_ANY_COUNTER_SUPPORT == STD_ON) */
#if (ETH_ANY_MII_SUPPORT == STD_ON)
  Eth_MacWriteMiiFpType                   MacWriteMiiFp;
  Eth_MacReadMiiFpType                    MacReadMiiFp;
#endif /* #if (ETH_ANY_MII_SUPPORT == STD_ON) */
#if (ETH_ANY_MMD_SUPPORT == STD_ON)
  Eth_MacWriteMmdFpType                   MacWriteMmdFp;
  Eth_MacReadMmdFpType                    MacReadMmdFp;
#endif /* (ETH_ANY_MMD_SUPPORT == STD_ON) */
#if (ETH_GLOBAL_TIME_SUPPORT == STD_ON)
  Eth_MacGetCurrentTimeFpType             MacGetCurrentTimeFp;
  Eth_MacSetGlobalTimeFpType              MacSetGlobalTimeFp;
  Eth_MacTxTimeStampSaveFpType            MacTxTimeStampSaveFp;
  Eth_MacGetEgressTimeStampFpType         MacGetEgressTimeStampFp;
  Eth_MacGetIngressTimeStampFpType        MacGetIngressTimeStampFp;
#endif /* (ETH_GLOBAL_TIME_SUPPORT == STD_ON) */
#if (ETH_QOS_SUPPORT == STD_ON)
  Eth_MacInitTxPrioBdRegistersFpType      MacInitTxPrioBdRegistersFp;
  Eth_MacClearPrioTxIrqFlagFpType         MacClearPrioTxIrqFlagFp;
  Eth_MacIsPrioTxIrqGetQueTxBdIdxFpType   MacIsPrioTxIrqGetQueTxBdIdxFp;
  Eth_MacIsPrioTxIrqEnabledFpType         MacIsPrioTxIrqEnabledFp;
#endif /* (ETH_QOS_SUPPORT == STD_ON) */
#if (ETH_QOS_SUPPORT == STD_ON)
  Eth_MacInitRxPrioBdRegistersFpType      MacInitRxPrioBdRegistersFp;
  Eth_MacClearPrioRxIrqFlagFpType         MacClearPrioRxIrqFlagFp;
  Eth_MacIsPrioRxIrqGetQueRxIdxFpType     MacIsPrioRxIrqGetQueRxIdxFp;
  Eth_MacIsPrioRxIrqEnabledFpType         MacIsPrioRxIrqEnabledFp;
#endif /* (ETH_QOS_SUPPORT == STD_ON) */
} Eth_MacFpType;

/*==================[external function declarations]========================*/
#define ETH_START_SEC_CODE
#include <Eth_MemMap.h>


/** \brief Process of a received frame
*
* This function processed a received frame. It make some checks, calculate the payload
* address and finaly it calls the EthIf_RxIndication function with the received frame.
*
* \param[in] CtrlIdx Controller index.
* \param[in] pRxInfoPtr Pointer to the Rx info struct of the received frame
* \retval TRUE A valid frame was received and EthIf_RxIndication was called.
* \retval FALSE A not valid frame was received (no EthIf_RxIndication was called)
*/
extern FUNC(boolean, ETH_CODE) Eth_BdrProcessRxFrame
(
  const uint8 CtrlIdx,
  CONSTP2VAR(Eth_MacRxInfoType, AUTOMATIC, ETH_APPL_DATA) pRxInfo
);

#if (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON)
/** \brief Assert physical address of received frame
*
* This function checks the destination address (MAC address) of the frame and reply if the frame
* should be filtered (dropped) or continued to processed.
*
* \param[in] CtrlIdx Controller index.
* \param[in] BdRxInfoPtr Pointer to the Rx info struct of the received frame
* \param[in] PhysAddrPtr Pointer to the destination physical address (MAC address)
* \retval TRUE The frame should not be filtered.
* \retval FALSE Thre frame should be filtered (dropped)
*/
extern FUNC(boolean, ETH_CODE) Eth_BdrAssertPhysAddrRxFrame
(
  uint8 CtrlIdx,
  P2VAR(Eth_MacRxInfoType, AUTOMATIC, ETH_APPL_DATA) pRxInfo,
  P2CONST(uint8, AUTOMATIC, ETH_APPL_DATA) PhysAddrPtr
);
#endif /* (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON) */




#define ETH_STOP_SEC_CODE
#include <Eth_MemMap.h>
/*==================[internal function declarations]========================*/

/*==================[external constants]====================================*/
#define ETH_START_SEC_CONST_UNSPECIFIED
#include <Eth_MemMap.h>

/** \brief Function which processes the stream tree elements */
extern CONST(Eth_MacFpType, ETH_APPL_CONST) Eth_MacFpLst[];

#define ETH_STOP_SEC_CONST_UNSPECIFIED
#include <Eth_MemMap.h>
/*==================[internal constants]====================================*/

/*==================[external data]=========================================*/

/*==================[internal data]=========================================*/

/*==================[external function definitions]=========================*/

/*==================[internal function definitions]=========================*/

#endif /* ifndef ETH_MAC_H */
/*==================[end of file]===========================================*/

