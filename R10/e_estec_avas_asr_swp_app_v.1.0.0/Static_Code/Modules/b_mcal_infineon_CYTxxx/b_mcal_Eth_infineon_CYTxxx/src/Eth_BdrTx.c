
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
 *
 * MISRAC2012-2) Deviated Rule: 2.7 (advisory)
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

#include <Eth_BdrInt.h>        /* Bdr internal definiations */
#include <Eth_Frame.h>         /* Frame handling function used by other sub modules */
#include <Eth_BdrBuffer.h>     /* tx and rx buffers */
#include <SchM_Eth.h>          /* critical sections */
#include <Eth_Trace.h>          /* debug and trace macros; must be last */
#include <TSMem.h>
#if (ETH_QOS_SUPPORT == STD_ON)
#include <Eth_Qos.h>           /* QoS functions */
#endif /* (ETH_QOS_SUPPORT == STD_ON) */

#ifndef ETH_NO_PBCFG_REQUIRED
#define ETH_NO_PBCFG_REQUIRED  /* Because EthIf_Cbk.h includes Eth.h but no PBCFG is needed. */
#endif /* ETH_NO_PBCFG_REQUIRED */
#include <EthIf_Cbk.h>



/*==================[version check]=========================================*/

/*==================[macros]================================================*/
/** \brief Macro to indicate that tx memory chunk is free */
#define ETH_BDRTX_MEMID_NONE    0xFFFFU
/* Following special values are used inside the Eth_BdrBufInfoTx.MemId to indicate that
 * a re-transmit with an other buffer was triggered. The index of this other buffer is stored in
 *  RtBufIdx, RtCtrlIdx, RtQueIdx
 */
/** \brief Re-transmitted buffer fields contains MemId, QueTxBufIdx.  */
#define ETH_BDRTX_MEMID_RTMEMID 0xFFFEU
/** \brief Re-transmitted buffer fields contains BufRxIdx, QueRxIdx.  */
#define ETH_BDRTX_MEMID_RTBUFRX 0xFFFDU

/** \brief Macro to increment the idx of the tx memory */
#define ETH_BDR_MEM_TX_IDX_INC( pQueTxBuf, MemIdx )  ETH_BDR_BUFTX_IDX_INC( pQueTxBuf, MemIdx )

#if (ETH_BUFFER_LIST_SUPPORT == STD_ON)
/** \brief Declaration for buffer list feature  */
#define ETH_BDRTXBUFLST_DEC( Var)  Var;
/** \brief Parameter definition with variable */
#define ETH_BDRTXBUFLST_PARAM_DEF(Type, Name)  ,Type Name
/** \brief Parameter call with variable */
#define ETH_BDRTXBUFLST_PARAM(Para)  ,(Para)

#else /* (ETH_BUFFER_LIST_SUPPORT == STD_ON) */
/** \brief Declaration for buffer list feature  */
#define ETH_BDRTXBUFLST_DEC( Var)
/** \brief Parameter definition with variable */
#define ETH_BDRTXBUFLST_PARAM_DEF(Type, Name)
/** \brief Parameter call with variable */
#define ETH_BDRTXBUFLST_PARAM(Para)

#endif /* (ETH_BUFFER_LIST_SUPPORT == STD_ON) */

#if (ETH_BUFFER_LIST_SUPPORT == STD_ON)
#define ETH_BDRTXBDNOCHECK STD_ON
#else /* (ETH_BUFFER_LIST_SUPPORT == STD_ON) */
#define ETH_BDRTXBDNOCHECK STD_OFF
#endif /* (ETH_BUFFER_LIST_SUPPORT == STD_ON) */

#if (ETH_BDRTXBDNOCHECK == STD_ON)

/** \brief Tx buffer descriptor number check is enabled.  */
/** \brief Declaration for buffer list feature  */
#define ETH_BDRTXBDNOCHECK_DEC( Var)  Var;
/** \brief Parameter definition with variable */
#define ETH_BDRTXBDNOCHECK_PARAM_DEF(Type, Name)  ,Type Name
/** \brief Parameter call with variable */
#define ETH_BDRTXBDNOCHECK_PARAM(Para)  ,(Para)

#else /* (ETH_BDRTXBDNOCHECK == STD_ON) */
/** \brief Tx buffer descriptor number check is not needed.  */
/** \brief Declaration for buffer list feature  */
#define ETH_BDRTXBDNOCHECK_DEC( Var)
/** \brief Parameter definition with variable */
#define ETH_BDRTXBDNOCHECK_PARAM_DEF(Type, Name)
/** \brief Parameter call with variable */
#define ETH_BDRTXBDNOCHECK_PARAM(Para)

#endif /* (ETH_BDRTXBDNOCHECK == STD_ON) */

/** \brief Check bound assert for array Eth_BdrBufInfoTx. */
#define ETH_BDRTX_ASSERTBOUND_SIZE_BUFINFOTX( BufTxIdxInt) \
  ETH_ASSERT_BOUND_ARRY2( ETH_ASSERT_BOUND_ARRY_BDRTXBUFINFOTX, (BufTxIdxInt), Eth_BdrBufInfoTx)

/** \brief Check bound assert for array Eth_BdrTxBdInfo. */
#define ETH_BDRTX_ASSERTBOUND_SIZE_BDINFO( BdIdx) \
  ETH_ASSERT_BOUND_ARRY2( ETH_ASSERT_BOUND_ARRY_BDRTXBDINFO, (BdIdx), Eth_BdrTxBdInfo)

/** \brief Check bound assert for array Eth_BdrTxQueBdInfo. */
#define ETH_BDRTX_ASSERTBOUND_SIZE_QUEBDINFO( QueTxBdIdx) \
  ETH_ASSERT_BOUND_ARRY2( ETH_ASSERT_BOUND_ARRY_BDRTXQUEBDINFO,(QueTxBdIdx),Eth_BdrTxQueBdInfo)

/** \brief Check bound assert for array Eth_BdrTxNxtFreeBufIdx. */
#define ETH_BDRTX_ASSERTBOUND_SIZE_NXTFREEBUFIDX( QueTxBufIdx) \
  ETH_ASSERT_BOUND_ARRY2( ETH_ASSERT_BOUND_ARRY_BDRTXNXTFREEBUFIDX,(QueTxBufIdx),Eth_BdrTxNxtFreeBufIdx)

/** \brief Check bound assert for array Eth_BdrMemTxId. */
#define ETH_BDRTX_ASSERTBOUND_SIZE_BDRMEMTXID( Idx) \
  ETH_ASSERT_BOUND_ARRY2( ETH_ASSERT_BOUND_ARRY_BDRMEMTXID, (Idx), Eth_BdrMemTxId)

/** \brief Check bound assert for array Eth_BdrMemTxNxt. */
#define ETH_BDRTX_ASSERTBOUND_SIZE_BDRMEMTXNXT( QueTxBufIdx) \
  ETH_ASSERT_BOUND_ARRY2( ETH_ASSERT_BOUND_ARRY_BDRMEMTXNXT, (QueTxBufIdx), Eth_BdrMemTxNxt)

/** \brief Check bound assert for array Eth_BdrBufTxConfPend. */
#define ETH_BDRTX_ASSERTBOUND_SIZE_BDRBUFTXCONFPEND( BdIdx) \
  ETH_ASSERT_BOUND_ARRY2( ETH_ASSERT_BOUND_ARRY_BDRBUFTXCONFPEND, (BdIdx), Eth_BdrBufTxConfPend)

/*==================[type definitions]======================================*/

/* Deviation MISRAC2012-1 <START> */
/** \brief Struct for infos to each Tx buffer */
typedef struct
{
  ETH_BDRTXBUFLST_DEC( P2CONST(Eth_BufListType, TYPEDEF, ETH_APPL_DATA) pBufLst)
                                                                      /* Pointer to buffer list. */
  ETH_BDRTXBUFLST_DEC( P2CONST(uint8, TYPEDEF, ETH_APPL_DATA) pUser) /* User pointer. */
  uint16 NxtFreeBufIdx; /* Indicates the next free buffer index. */
#if (ETH_DEV_ERROR_DETECT == STD_ON)
  uint16 MemLen; /* contains the length of the provided memory chunk */
#endif /* (ETH_DEV_ERROR_DETECT == STD_ON) */
  uint16 FrameLen; /* contains the length of the frame for transmitting */
  uint16 MemId; /* Id to the linked memory (used as buffer) resp. special meaning (see above) */
  Eth_BdrBufTxFlagType Flag; /* contains the status of tx buffers */
  uint8 QueTxBufIdx; /* contains tx buffer queue index of this buffer */
#if (ETH_SUPPORT_RETRANSMIT == STD_ON)
  uint16 RtBufIdx; /* BufRxIdx/MemId of the used retransmit buffer. */
  uint8 RtCtrlIdx; /* Controller index of the used retransmit buffer. */
  uint8 RtQueIdx; /* Rx queue index/tx buffer queue index of the used retransmit buffer. */
#endif /* (ETH_SUPPORT_RETRANSMIT == STD_ON) */
  ETH_BDRTXBUFLST_DEC( uint8 BufLstNo) /* Number of buffer list entry. */
} Eth_BdrBufInfoTxType;

/** \brief Struct for buffer descriptor specific info */
typedef struct
{
  Eth_MacBufIdxType TxBufIdxInt; /* Buffer index which is mappted to this buf desc
                                     (ETH_MAC_BUF_IDX_TX_NONE means that TxBD has no linked buffer.
                                   */
  ETH_BDRTXBDNOCHECK_DEC( uint8 RevMultBufCnt)
                         /* This counts the following buffer which are still part of this frame */
} Eth_BdrTxBdInfoType;

/** \brief Struct for tx queue info */
typedef struct
{
  uint16 ConfPendHead; /* Head index (= last queue entry) of the queue Eth_BdrBufTxConfPend */
  uint16 ConfPendTail; /* Tail index (= last processed entry) of queue Eth_BdrBufTxConfPend */
  boolean ConfPendFull; /* Indication if the queue Eth_BdrBufTxConfPend is full. */
  ETH_BDRTXBDNOCHECK_DEC( uint16 FreeTxBdNo) /* Number of free (unlinked) Tx buf desc */
} Eth_BdrTxQueBdInfoType;
/* Deviation MISRAC2012-1 <STOP> */

/*==================[external function declarations]========================*/

/*==================[internal function declarations]========================*/

#define ETH_START_SEC_CODE
#include <Eth_MemMap.h>

/** \brief Buffer descriptor ring Tx get queue tx index by prio
*
* This function retrieves the tx queue indexes for the provided priority.
*
* \param[in] CtrlIdx Controller index.
* \param[in] Priority Priority
* \param[out] pQueTxBufIdx Pointer to the returned queue tx buffer index
* \param[out] pQueTxBdIdx Pointer to the returned queue tx buffer descriptor index
*/
static FUNC( void, ETH_CODE) Eth_BdrTxGetQueTxIdxByPrio
(
  const uint8 CtrlIdx,
  const uint8 Priority,
  CONSTP2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) pQueTxBufIdx,
  CONSTP2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) pQueTxBdIdx
);

/** \brief Provide tx buffer
*
* This function is the implementation of the provide tx buffer API functions.
*
* \param[in] CtrlIdx Controller index.
* \param[in] BufIdxPtr Pointer to retured Tx buffer index
* \param[in] BufPtr Pinter to the returned Tx buffer
* \param[in] LenBytePtr Pointer to the requested and returned tx buffer length
* \param[in] QueTxBufIdx queue tx buffer index.
* \param[in] QueTxBdIdx queue tx buffer descriptor index.
* \retval BUFREQ_OK: success
* \retval BUFREQ_E_NOT_OK: development error detected
* \retval BUFREQ_E_BUSY: all buffers in use
* \retval BUFREQ_E_OVFL: requested buffer too large
*/
/* Deviation MISRAC2012-1 <START> */
static FUNC(BufReq_ReturnType, ETH_CODE) Eth_BdrProvideTxBuffer
(
  uint8 CtrlIdx,
  P2VAR(Eth_BufIdxType, AUTOMATIC, ETH_APPL_DATA) BufIdxPtr,
  P2VAR(P2VAR(Eth_DataType, TYPEDEF, ETH_APPL_DATA), AUTOMATIC, ETH_APPL_DATA) BufPtr,
  P2VAR(uint16, AUTOMATIC, ETH_APPL_DATA) LenBytePtr,
  uint8 QueTxBufIdx,
  uint8 QueTxBdIdx
);
/* Deviation MISRAC2012-1 <STOP> */

/** \brief Buffer descriptor ring Tx write Ethernet header
*
* This function writes the Ethernet header into the provided Tx buffer (before the buffer is
* transmitted).
*
* \param[in] CtrlIdx Controller index.
* \param[in] pBuf Pointer to tx buffer
* \param[in] FrameType Frame type
* \param[in] pPhysAddr Pointer to physical destination address (MAC)
*/
static FUNC(void, ETH_CODE) Eth_BdrTxWrtEthHead
(
  const uint8 CtrlIdx,
  P2VAR(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) pBuf,
  const Eth_FrameType FrameType,
  CONSTP2CONST(uint8, AUTOMATIC, ETH_APPL_DATA) pPhysAddr
);

/** \brief Unlink of the Tx buffer descriptor from the buffer idx
*
* This function unlink the Tx buffer descriptor info
*
* \param[in] CtrlIdx Controller index.
* \param[in] QueTxBdIdx Queue tx buffer descriptor index.
* \param[in] BufIdxInt Tx buffer internal index.
* \param[in] BdIdx The linked buffer descriptor index
*/
static FUNC(void, ETH_CODE) Eth_BdrTxUnlinkBdInfo
(
  const uint8 CtrlIdx,
  const uint8 QueTxBdIdx,
  const Eth_MacBufIdxType BufIdxInt,
  const uint16 BdIdx
);

/** \brief Unlink of the Tx buffer info
*
* This function unlink the Tx buffer info from the buffer descriptor.
*
* \param[in] CtrlIdx Controller index.
* \param[in] BufIdxInt Tx buffer internal index.
* \param[in] BdIdx The linked buffer descriptor index
*/
static FUNC(void, ETH_CODE) Eth_BdrTxUnlinkBufInfo
(
  const uint8 CtrlIdx,
  const Eth_MacBufIdxType BufIdxInt,
  const uint16 BdIdx
);

/** \brief Unlink and check if buffer can be released
*
* This function checks if the tx buffer descriptor is still linked. In this case the buffer
* descriptor is unlinked. It also checks if the buffer can be released. If no TxConfirmation
* is requested for this buffer the buffer is released too.
*
* \param[in] CtrlIdx Controller index.
* \param[in] QueTxBdIdx Queue tx buffer descriptor index.
* \param[in] BdIdx The linked buffer descriptor index
*/
static FUNC(void, ETH_CODE) Eth_BdrTxBdUnlinkCheckRel
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx,
  uint16 TxBdIdx
);

/** \brief buffer descriptor ring tx buffer free
*
* This function releases an linked Tx buffer.
*
* \param[in] CtrlIdx Controller index.
* \param[in] BufTxIdxInt Tx buffer index internal (absolute index).
*/
static FUNC(void, ETH_CODE) Eth_BdrTxBufFree
(
  const uint8 CtrlIdx,
  const Eth_MacBufIdxType BufTxIdxInt
);

/** \brief Returns if the tx confirmation pending queue is empty
*
* This function checks the tx confirmation pending queue and returns if the queue is empty.
*
* \param[in] CtrlIdx Controller index.
* \retval TRUE Tx confirmation pending queue for this controller is empty
* \retval FALSE Tx confirmation pending queue for this controller is not empty
*/
static FUNC(boolean, ETH_CODE) Eth_BdrBufTxConfPendQuEmpty
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx
);

/** \brief Add a buffer to the Tx confirmation pending queue
*
* This function add the provided buffer at the end of the tx confirmation pending queue.
*
* \param[in] CtrlIdx Controller index.
* \param[in] QueTxBdIdx Tx buffer descriptor queue index
* \param[in] BufIdxInt Tx buffer index internal
*/
static FUNC(void, ETH_CODE) Eth_BdrBufTxConfPendQuAdd
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx,
  Eth_MacBufIdxType BufIdxInt
);

/** \brief Returns the next buffer of the tx confirmation pending queue
*
* This function retrieve the next tx buffer index of the tx confirmation pending queue and returns
* it. The tx confirmation pending queue is a FIFO.
*
* \param[in] CtrlIdx Controller index.
* \retval Next tx buffer index internal
*/
static FUNC(Eth_MacBufIdxType, ETH_CODE) Eth_BdrBufTxConfPendQuNxt
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx
);

#if (ETH_DEV_ERROR_DETECT == STD_ON) && (ETH_SUPPORT_RETRANSMIT == STD_ON)
/** \brief Buffer descriptor ring transmit retransmit check tx buffer
*
* This function checks the state of the provided tx buffer if a retransmission is possible.
*
* \param[in] BufIdxIntOrig Tx buffer index internal from the origin buffer
* \retval TRUE Retransmission is possible
* \retval FALSE Retransmission is not possible
*/
static FUNC( boolean, ETH_CODE) Eth_BdrTxRetxCheckTxBuf
(
  const uint16 BufIdxIntOrig
);
#endif /* (ETH_SUPPORT_RETRANSMIT == STD_ON) && (ETH_DEV_ERROR_DETECT == STD_ON) */

/** \brief buffer descriptor ring transmit no free tx buffer descriptor
*
* The error handling in case there are no free tx buffer descriptor: Arise a DET and add the
* buffer into TxConfirmation pending queue.
*
* \param[in] CtrlIdx Controller index.
* \param[in] QueTxBdIdx Tx buffer queue index
* \param[in] BufIdxInt Tx buffer index internal
* \param[in] ForcFree Force to free the buffer
*/
static FUNC(void, ETH_CODE) Eth_BdrTxNoFreeTxBd
(
  const uint8 CtrlIdx,
  const uint8 QueTxBufIdx,
  const Eth_MacBufIdxType TxBufIdxInt,
  const boolean ForcFree
);

/** \brief Initialize of the tx memory manager
*
* This function initialize the Tx memory manager. The Tx memory manager maintains the memory
* chunks for the Tx buffers.
*
* \param[in] CtrlIdx Controller index.
*/
static FUNC(void, ETH_CODE) Eth_BdrMemTxInit
(
  uint8 CtrlIdx,
  uint8 QueTxBufIdx
);

/** \brief Request a memory chunk from memory manager
*
* This function search for a memory chunk inside the memory manager. It calculate the needed
* number of memory chunks and search for for free memory.
* When the requested free memory is found, the memory chunks are put into a reserved state
* and the begin of the memory chunk is return.
*
* \param[in] CtrlIdx Controller index.
* \param[out] MemIdPtr Return the memory id of the reserved memory chunk.
* \param[out] MemPtr Returns the begin of the reserved memory chunks
* \param[in,out] LenBytePtr Contains the requested memory size and returns the reserved memory size
*/
/* Deviation MISRAC2012-1 <START> */
static FUNC(Std_ReturnType, ETH_CODE) Eth_BdrMemTxRequest
(
  uint8 CtrlIdx,
  uint8 QueTxBufIdx,
  P2VAR(uint16, AUTOMATIC, ETH_APPL_DATA) MemIdPtr,
  P2VAR(P2VAR(Eth_DataType, TYPEDEF, ETH_APPL_DATA), AUTOMATIC, ETH_APPL_DATA) MemPtr,
  P2VAR(uint16, AUTOMATIC, ETH_APPL_DATA) LenBytePtr
);
/* Deviation MISRAC2012-1 <STOP> */

/** \brief Get the memory address of the provided memory chunk from memory manager
*
* This function returns the begin of the memory chunk of the provided memory chunk id.
*
* \param[in] CtrlIdx Controller index.
* \param[in] MemId Memory id
* \retval Address of the memory chunk
*/
static FUNC_P2VAR(Eth_DataType, AUTOMATIC, ETH_CODE) Eth_BdrMemTxGetAddr
(
  uint8 CtrlIdx,
  uint8 QueTxBufIdx,
  uint16 MemId
);

/** \brief Free of the memory chunk
*
* This function frees the memory chunk of the provided memory id.
*
* \param[in] CtrlIdx Controller index.
* \param[in] MemId Memory id
*/
static FUNC(void, ETH_CODE) Eth_BdrMemTxFree
(
  uint8 CtrlIdx,
  uint8 QueTxBufIdx,
  uint16 MemId
);

/** \brief buffer ring tx transmit 2
*
* This function continues with the transmit processing. It sets the internal state for the
* buffer and calls function for providing the buffer into the target Tx queue.
*
* \param[in] CtrlIdx Controller index.
* \param[in] BufIdxInt Tx buffer index internal
* \param[in] pBuf Pointer to Tx buffer for transmission
* \param[in] TxConfirmation Tx confirmation flag
* \param[in] LenByte Length of the provided frame
* \retval E_OK: Transmission was successful
* \retval E_NOT_OK: Transmission was not successful
*/
static FUNC(Std_ReturnType, ETH_CODE) Eth_BdrTxTransmit2
(
  const uint8 CtrlIdx,
  const Eth_MacBufIdxType BufIdxInt,
  CONSTP2VAR(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) pBuf,
  const boolean TxConfirmation,
  const uint16 LenByte
);

#if (ETH_QOS_SUPPORT == STD_ON) || (ETH_SUPPORT_RETRANSMIT == STD_ON)
/** \brief Buffer ring tx get buffer address
*
* This function returns the buffer address for the provided tx buffer index.
*
* \param[in] CtrlIdx Controller index.
* \param[in] BufIdxInt Tx buffer index internal
* \return Buffer address
*/
static FUNC_P2VAR(Eth_DataType, AUTOMATIC, ETH_CODE) Eth_BdrTxGetBufAddr
(
  const uint8 CtrlIdx,
  const Eth_MacBufIdxType BufIdxInt
);
#endif /* (ETH_QOS_SUPPORT == STD_ON) || (ETH_SUPPORT_RETRANSMIT == STD_ON) */

/** \brief Transmit buffer
*
* This function transmit the provided Tx buffer of the provided tx queue.
*
* \param[in] CtrlIdx Controller index.
* \param[in] QueTxBufIdx Tx buffer queue index
* \param[in] BufIdxInt Tx buffer index internal
* \param[in] pBuf Pointer to tx buffer for transmit
* \param[in] ErrForcFree Force to free buffer in case of an error
* \retval E_OK: Transmission was successful
* \retval E_NOT_OK: Transmission was not successful
*/
static FUNC(Std_ReturnType, ETH_CODE) Eth_BdrTxLnkBdTx
(
  const uint8 CtrlIdx,
  const uint8 QueTxBufIdx,
  const Eth_MacBufIdxType BufIdxInt,
  CONSTP2VAR(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) pBuf,
  const boolean ErrForcFree
);

/** \brief Buffer descriptor ring transmit fill frame info common
*
* This function fills up the common part of the frame info struct (as part of preparation to link
* the frame to a tx buffer descriptor).
*
* \param[in,out] pFramInfo Pointer to frame info struct
* \param[in] CtrlIdx Ctrl index
* \param[in] BufFlag Buffer flag
*/
static FUNC( void, ETH_CODE) Eth_BdrTxFillFramInfoCommon
(
  CONSTP2VAR(Eth_BdrTxFramInfoType, AUTOMATIC, ETH_APPL_DATA) pFramInfo,
  const uint8 CtrlIdx,
  const Eth_BdrBufTxFlagType BufFlag
);

#if (ETH_BDRTXBDNOCHECK == STD_ON)
/** \brief Buffer descriptor ring transmit buffer valid
*
* This function checks if the provided buffers are valid for transmission. It returns the number
* to link the frame to a tx buffer descriptor).
*
* \param[in] pFramInfo Pointer to frame info struct
* \retval: Number of valid buffer parts
*/
static FUNC( uint8, ETH_CODE) Eth_BdrTxBufValid
(
  CONSTP2VAR(Eth_BdrTxFramInfoType, AUTOMATIC, ETH_APPL_DATA) pFramInfo
);
#endif /* (ETH_BDRTXBDNOCHECK == STD_ON) */

/* Deviation MISRAC2012-1 <START> */
/** \brief Buffer descriptor ring transmit fill frame info
*
* This function fills up the buffer specific part of the frame info struct (as part of preparation
* to link the frame to a tx buffer descriptor).
*
* \param[in,out] pFramInfo Pointer to frame info struct
* \param[in] pBuf Pointer to the transmit buffer
* \param[in] BdIdx Buffer descriptor index
* \param[in] BufLstNo Buffer list number
* \param[in] BufIdx Buffer index
*/
static FUNC( void, ETH_CODE) Eth_BdrTxFillFramInfo
(
  CONSTP2VAR(Eth_BdrTxFramInfoType, AUTOMATIC, ETH_APPL_DATA) pFramInfo,
  CONSTP2VAR(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) pBuf
  ETH_BDRTXBDNOCHECK_PARAM_DEF( const uint16, BdIdx)
  ETH_BDRTXBDNOCHECK_PARAM_DEF( const uint8, BufLstNo)
  ETH_BDRTXBDNOCHECK_PARAM_DEF( const uint8, BufIdx)
);
/* Deviation MISRAC2012-1 <STOP> */

#define ETH_STOP_SEC_CODE
#include <Eth_MemMap.h>
/*==================[external constants]====================================*/

/*==================[internal constants]====================================*/

/*==================[external data]=========================================*/

/*==================[internal data]=========================================*/
#define ETH_START_SEC_VAR_CLEARED_UNSPECIFIED
#include <Eth_MemMap.h>

/** \brief Variable contains info to related Tx buffer (idx: BufTxIdxInt) */
Eth_BdrBufInfoTxType Eth_BdrBufInfoTx[ETH_TX_BUF_TOTAL_MAX];

/** \brief Variable contains info for each tx buffer descriptor (Idx: BdIdx) */
static VAR(Eth_BdrTxBdInfoType, ETH_VAR) Eth_BdrTxBdInfo[ETH_TX_BD_TOTAL_MAX];

/** \brief Variable contains info for each queue tx buffer descriptor queue (Idx: QueTxBdIdx) */
static VAR(Eth_BdrTxQueBdInfoType, ETH_VAR) Eth_BdrTxQueBdInfo[ETH_EGRESS_HW_QUE_MAX];

#define ETH_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include <Eth_MemMap.h>

#define ETH_START_SEC_VAR_CLEARED_16
#include <Eth_MemMap.h>

/** \brief Variable contains the index of the next free Tx buffer (idx: QueTxBufIdx). */
static VAR(Eth_MacBufIdxType, ETH_VAR) Eth_BdrTxNxtFreeBufIdx[ETH_EGRESS_FIFO_MAX];

/** \brief Variable contains the id of the memory chunk (which is used as Tx buffer)
 * Each memory chunk (raw tx buffer) is related to one entry of this array (index of array
 * is related to the raw tx buffer index.
 * When the memory chunk is
 * - free the Id == ETH_BDR_MEM_ID_TX_NONE
 * - used the id contains the idx number of the same memory chunk
 *
 * In case of ETH_MULTI_TX_BUFFER_FRAME_SUPPORT several memory chunks are grouped together
 * to one Tx buffer. In this case the id of these memory chunks are all the same and equal to
 * the index of the first memory chunk.
 * */
static VAR(uint16, ETH_VAR) Eth_BdrMemTxId[ETH_TX_BUF_TOTAL_MAX];

/** \brief Variable contains the index of the next free Tx memory chunk  (Idx: QueTxBufIdx). */
static VAR(uint16, ETH_VAR) Eth_BdrMemTxNxt[ETH_EGRESS_FIFO_MAX];

/** \brief Variable contains all BufIdx with pending TxConfirmation handling. Idx: BdIdx
 *  The value ETH_MAC_BUF_IDX_TX_NONE means that TxBD has no linked buffer.
 */
static VAR(Eth_MacBufIdxType, ETH_VAR) Eth_BdrBufTxConfPend[ETH_TX_BD_TOTAL_MAX];

#define ETH_STOP_SEC_VAR_CLEARED_16
#include <Eth_MemMap.h>
/*==================[external function definitions]=========================*/
#define ETH_START_SEC_CODE
#include <Eth_MemMap.h>


/* Deviation MISRAC2012-1 <START> */
FUNC(BufReq_ReturnType, ETH_CODE) Eth_FrameProvideTxBuffer
(
  uint8 CtrlIdx,
  uint8 Priority,
  P2VAR(Eth_BufIdxType, AUTOMATIC, ETH_APPL_DATA) BufIdxPtr,
  P2VAR(P2VAR(Eth_DataType, TYPEDEF, ETH_APPL_DATA), AUTOMATIC, ETH_APPL_DATA) BufPtr,
  P2VAR(uint16, AUTOMATIC, ETH_APPL_DATA) LenBytePtr
)
/* Deviation MISRAC2012-1 <STOP> */
{
  BufReq_ReturnType Ret;
  uint8 QueTxBufIdx;
  uint8 QueTxBdIdx;

  DBG_ETH_FRAMEPROVIDETXBUFFER_ENTRY(CtrlIdx,Priority,BufIdxPtr,BufPtr,LenBytePtr);

  /* Get the tx queue indexes from the prio. */
  Eth_BdrTxGetQueTxIdxByPrio( CtrlIdx, Priority, &QueTxBufIdx, &QueTxBdIdx);
  /* Retreive the Tx buffer. */
  Ret = Eth_BdrProvideTxBuffer(CtrlIdx,BufIdxPtr,BufPtr,LenBytePtr,QueTxBufIdx,QueTxBdIdx);

  DBG_ETH_FRAMEPROVIDETXBUFFER_EXIT(Ret,CtrlIdx,Priority,BufIdxPtr,BufPtr,LenBytePtr);

  return Ret;
}

/* !LINKSTO Eth.EB.Eth_Transmit_Len_0, 1 */
FUNC(Std_ReturnType, ETH_CODE) Eth_FrameTransmit
(
  uint8 CtrlIdx,
  Eth_BufIdxType BufId,
  Eth_FrameType FrameType,
  boolean TxConfirmation,
  uint16 LenByte,
  P2CONST(uint8, AUTOMATIC, ETH_APPL_DATA) PhysAddrPtr
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  Std_ReturnType Ret = E_NOT_OK;
  Eth_MacBufIdxType BufIdxInt;

  DBG_ETH_FRAMETRANSMIT_ENTRY(CtrlIdx,BufId,FrameType,TxConfirmation,LenByte,PhysAddrPtr);

  /* convert BufTxId into internal Tx buf idx */
  ETH_FRAME_BUFTXID_CONV_TXBUFIDX( pCtrl, BufId, BufIdxInt );
  ETH_BDRTX_ASSERTBOUND_SIZE_BUFINFOTX( BufIdxInt);
  {
    const uint8 QueTxBufIdx = Eth_BdrBufInfoTx[BufIdxInt].QueTxBufIdx;

#if (ETH_DEV_ERROR_DETECT == STD_ON)
    /* check if the buffer is in right state (was locked and not transmitted already) */
    if( ! Eth_FrameBufBeforTrans( CtrlIdx, BufIdxInt) )
    {
      ETH_ERROR_CNT_INC(ETH_ERROR_CNT_BDRTXTRANSMITSTATE);
      ETH_DET_REPORT_ERROR( ETH_TRANSMIT_SVCID, ETH_E_INV_PARAM);
      Eth_BdrTxNoFreeTxBd( CtrlIdx, QueTxBufIdx, BufIdxInt, TRUE);
    }
    else if( (LenByte + ETH_MAC_ETHFRAME_TX_OVERHEAD_LEN) > Eth_BdrBufInfoTx[BufIdxInt].MemLen)
    {
      ETH_ERROR_CNT_INC(ETH_ERROR_CNT_BDRTXTRANSLEN);
      ETH_DET_REPORT_ERROR( ETH_TRANSMIT_SVCID, ETH_E_INV_PARAM);
      Eth_BdrTxNoFreeTxBd( CtrlIdx, QueTxBufIdx, BufIdxInt, TRUE);
    }
    else if( LenByte  > (ETH_MAC_ETHFRAME_VLAN_LEN + ETH_MAC_ETHFRAME_PAYLOAD_LEN_MAX))
    {
      /* The provided frame is too long, thus exit. */
      ETH_ERROR_CNT_INC(ETH_ERROR_CNT_BDRTXTRANSLEN);
      ETH_DET_REPORT_ERROR( ETH_TRANSMIT_SVCID, ETH_E_INV_PARAM);
      Eth_BdrTxNoFreeTxBd( CtrlIdx, QueTxBufIdx, BufIdxInt, TRUE);
    }
    else
#endif /* ETH_DEV_ERROR_DETECT  */
    {
      if( 0U == LenByte)
      {
        /* No frame was provided, release of buffer and return E_NOT_OK. No DET is arised since
         * this is a valid call for upper layer when upper layer want to release a tx buffer
         * without to transmit any frame.
         */
        Eth_BdrTxNoFreeTxBd( CtrlIdx, QueTxBufIdx, BufIdxInt, TRUE);
      }
      else
      {
        P2VAR(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) pBuf;

        pBuf = Eth_BdrMemTxGetAddr( CtrlIdx, QueTxBufIdx, Eth_BdrBufInfoTx[BufIdxInt].MemId);
        /* Write the Ethernet headers. */
        Eth_BdrTxWrtEthHead( CtrlIdx, pBuf, FrameType, PhysAddrPtr);
        /* Continue with the Eth_Transmit processing. */
        Ret = Eth_BdrTxTransmit2( CtrlIdx, BufIdxInt, pBuf, TxConfirmation, LenByte);
      }
    }
  }
  DBG_ETH_FRAMETRANSMIT_EXIT(Ret,CtrlIdx,BufId,FrameType,TxConfirmation,LenByte,PhysAddrPtr);
  return Ret;
}
/* Deviation MISRAC2012-2 <+4> */
FUNC(void, ETH_CODE) Eth_FrameTxConfirmation
(
  uint8 CtrlIdx,
  boolean Irq
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  /* get queue Tx buffer descriptor index for best effort queue of this controller */
  const uint8 QueTxBdIdx = pCtrl->QueTxBdBeIdx;

  DBG_ETH_FRAMETXCONFIRMATION_ENTRY(CtrlIdx,Irq);

  Eth_BdrTxConfirmation( CtrlIdx, QueTxBdIdx);
#if (ETH_QOS_SUPPORT == STD_ON)
  /* Only in case of polling the TxConfirmation handling for prio queues is done here.
  * In case of interrupt the TxConfirmation handling for prio queues are called directly
  */
  if( ! Irq )
  {
    Eth_QosTxConfirmation( CtrlIdx);
  }
#else /* (ETH_QOS_SUPPORT == STD_ON) */
  TS_PARAM_UNUSED(Irq);
#endif /* (ETH_QOS_SUPPORT == STD_ON) */

  DBG_ETH_FRAMETXCONFIRMATION_EXIT(CtrlIdx,Irq);

  return;
}

FUNC(void, ETH_CODE) Eth_BdrTxConfirmation
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  Eth_MacBufIdxType BufTxIdxInt;
  Eth_BufIdxType BufTxId;

  DBG_ETH_BDRTXCONFIRMATION_ENTRY(CtrlIdx,QueTxBdIdx);

  /* Critical section because CheckTransmitUnlink is also called by other API function */
  ETH_ENTER_EXCLUSIVE_AREA_TX();
  /* Check all transmitted buffer descriptors and unlink the buffer */
  Eth_BdrTxBdCheckTransmitedUnlink( CtrlIdx, QueTxBdIdx);
  /* Process the next transmitted Tx buffer which have requested a TxConfirmation handling */
  BufTxIdxInt = Eth_BdrBufTxConfPendQuNxt( CtrlIdx, QueTxBdIdx);
  while( BufTxIdxInt != ETH_MAC_BUF_IDX_TX_NONE )
  {
    /* Convert the internal buffer idx to external buffer id */
    ETH_FRAME_BUFTXIDX_CONV_BUFTXID( pCtrl, BufTxIdxInt, BufTxId );
    ETH_BDRTX_ASSERTBOUND_SIZE_BUFINFOTX( BufTxIdxInt);

    /* Call of other module must be always outside critical section. */
    ETH_EXIT_EXCLUSIVE_AREA_TX();
#if (ETH_BUFFER_LIST_SUPPORT == STD_ON)
    if( NULL_PTR != Eth_BdrBufInfoTx[BufTxIdxInt].pBufLst)
    {
      /* The transmitted buffer was a buffer list. */
      EthIf_TxConfirmationBufList( pCtrl->EthIfPhysCtrlIdx, Eth_BdrBufInfoTx[BufTxIdxInt].pUser);
    }
    else
#endif /* (ETH_BUFFER_LIST_SUPPORT == STD_ON) */
    {
      /* Call TxConfirmation for this buffer */
#if ETH_SUPPORT_API >= ETH_SUPPORT_API_ASR430C
      EthIf_TxConfirmation( pCtrl->EthIfPhysCtrlIdx, BufTxId, E_OK);
#else
      EthIf_TxConfirmation( pCtrl->EthIfPhysCtrlIdx, BufTxId);
#endif
    }
    /* Enable again critical section, since following functions need to be called inside critical
     * sections: Eth_BdrTxBufFree(), Eth_BdrBufTxConfPendQuNxt()
     */
    ETH_ENTER_EXCLUSIVE_AREA_TX();
    {
#if (ETH_SUPPORT_RETRANSMIT == STD_ON)
      Eth_BdrBufTxFlagType BufTxFlag;

      TS_AtomicAssign8( BufTxFlag, Eth_BdrBufInfoTx[BufTxIdxInt].Flag);

      if( (BufTxFlag & ETH_BDR_BUFTX_LINK) == 0U)
#endif /* (ETH_SUPPORT_RETRANSMIT == STD_ON) */
      {
        /* No re-transmission was triggered for this buffer (otherwise the LINK flag would be set),
         * thus release buffer.
         */
        Eth_BdrTxBufFree( CtrlIdx, BufTxIdxInt );
      }
    }
    BufTxIdxInt = Eth_BdrBufTxConfPendQuNxt( CtrlIdx, QueTxBdIdx);
  }
  /* Disable critical section. */
  ETH_EXIT_EXCLUSIVE_AREA_TX();

  DBG_ETH_BDRTXCONFIRMATION_EXIT(CtrlIdx,QueTxBdIdx);
  return;
}

FUNC(void, ETH_CODE) Eth_BdrTxBdCheckTransmitedUnlink
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  uint16 BdIdx;

  DBG_ETH_BDRTXBDCHECKTRANSMITEDUNLINK_ENTRY(CtrlIdx,QueTxBdIdx);

  /* This function must be called in a critical section is necessary because
   * Eth_MacGetNxtTransmittedBdIdx and unlink could be also done by other API functions
   */
  BdIdx = Eth_MacFpLst[pCtrl->MacFpLstIdx].MacGetNxtTransmittedBdIdxFp( CtrlIdx, QueTxBdIdx);
  while( BdIdx != ETH_MAC_BUF_IDX_TX_NONE )
  {
    /* Unlink the TxBD from Tx buffer */
    Eth_BdrTxBdUnlinkCheckRel( CtrlIdx, QueTxBdIdx, BdIdx);
    BdIdx = Eth_MacFpLst[pCtrl->MacFpLstIdx].MacGetNxtTransmittedBdIdxFp( CtrlIdx, QueTxBdIdx );
  }

  DBG_ETH_BDRTXBDCHECKTRANSMITEDUNLINK_EXIT(CtrlIdx,QueTxBdIdx);

  return;
}

FUNC(void, ETH_CODE) Eth_BdrInitBdTx
(
  uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const uint8 QueTxBdIdx = pCtrl->QueTxBdBeIdx;
  const uint8 QueTxBufIdx = pCtrl->QueTxBufBeIdx;

  DBG_ETH_BDRINITBDTX_ENTRY(CtrlIdx);

  /* Critical section because this function can be called simultaneously with Tx processing
   * by Eth_SetControllerMode().
   */
  ETH_ENTER_EXCLUSIVE_AREA_TX();
  /* init all needed MAC specific registers */
  Eth_MacFpLst[pCtrl->MacFpLstIdx].MacInitTxBdRegistersFp(CtrlIdx, QueTxBdIdx);

  Eth_BdrInitBdTxQueue( CtrlIdx, QueTxBdIdx);
  /* initialize the Tx buf queue */
  Eth_BdrInitBufTxQueue( CtrlIdx, QueTxBufIdx);
#if (ETH_QOS_SUPPORT == STD_ON)
  Eth_QosInitPrioBdTx( CtrlIdx);
#endif /* (ETH_QOS_SUPPORT == STD_ON) */
  ETH_EXIT_EXCLUSIVE_AREA_TX();

  DBG_ETH_BDRINITBDTX_EXIT(CtrlIdx);

  return;
}

FUNC(void, ETH_CODE) Eth_BdrInitBufTxQueue
(
  uint8 CtrlIdx,
  uint8 QueTxBufIdx
)
{
  CONSTP2CONST(Eth_QueTxBufCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBuf =
                                                    ETH_CFG_GET_PTR_TO_QUETXBUFCFG(QueTxBufIdx);
  const uint16 BufTxIdxStart = pQueTxBuf->OffsetBufTxIdx;
  const uint16 BufTxIdxEnd = BufTxIdxStart + pQueTxBuf->TxBufTotal;
  uint16 BufTxIdx;

  DBG_ETH_BDRINITBUFTXQUEUE_ENTRY(CtrlIdx,QueTxBufIdx);

  for( BufTxIdx = BufTxIdxStart; BufTxIdx < BufTxIdxEnd; BufTxIdx++ )
  {
    ETH_BDRTX_ASSERTBOUND_SIZE_BUFINFOTX( BufTxIdx);
    /* Reset the tx buffer status */
    TS_AtomicAssign8( Eth_BdrBufInfoTx[BufTxIdx].Flag, 0U);
    /* Link all buf into free list. */
    Eth_BdrBufInfoTx[BufTxIdx].NxtFreeBufIdx = BufTxIdx + 1U;
#if (ETH_BUFFER_LIST_SUPPORT == STD_ON)
    /* Init the buffer list members. */
    Eth_BdrBufInfoTx[BufTxIdx].pBufLst = NULL_PTR;
    Eth_BdrBufInfoTx[BufTxIdx].BufLstNo = 0U;
#endif /* (ETH_BUFFER_LIST_SUPPORT == STD_ON) */
  }
  /* The last buf has no link to a next buf. */
  Eth_BdrBufInfoTx[BufTxIdx - 1U].NxtFreeBufIdx = ETH_MAC_BUF_IDX_TX_NONE;
  /* Next provide buffer should start with the first tx buffer */
  Eth_BdrTxNxtFreeBufIdx[QueTxBufIdx] = pQueTxBuf->OffsetBufTxIdx;
  ETH_BDRTX_ASSERTBOUND_SIZE_NXTFREEBUFIDX( QueTxBufIdx);

  /* Init the Tx memory chunks */
  Eth_BdrMemTxInit(CtrlIdx, QueTxBufIdx);

  DBG_ETH_BDRINITBUFTXQUEUE_EXIT(CtrlIdx,QueTxBufIdx);

  return;
}

FUNC(void, ETH_CODE) Eth_BdrInitBdTxQueue
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  CONSTP2CONST(Eth_QueTxBdCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBd =
                                                    ETH_CFG_GET_PTR_TO_QUETXBDCFG(QueTxBdIdx);
  /* Get the start index (first idx) and end index (last idx + 1) of the tx buffer descriptor
   * Remark: The start and end index for buffer and buffer descriptors are the same.
   */
  const uint16 BdTxIdxStart = pQueTxBd->OffsetBdTxIdx;
  const uint16 BdTxNo = (pQueTxBd->TxBdTotal);
  const uint16 BdTxIdxEnd = BdTxIdxStart + BdTxNo;
  uint16 BdIdx;

  DBG_ETH_BDRINITBDTXQUEUE_ENTRY(CtrlIdx,QueTxBdIdx);

    /* initialize all buffer descriptor */
  for( BdIdx = BdTxIdxStart; BdIdx < BdTxIdxEnd; BdIdx++ )
  {
    /* init the buffer descriptor */
    Eth_MacFpLst[pCtrl->MacFpLstIdx].MacInitTxBdFp( CtrlIdx, QueTxBdIdx, BdIdx);
    /* reset the BD to buffer mapping array */
    ETH_BDRTX_ASSERTBOUND_SIZE_BDINFO( BdIdx);
    Eth_BdrTxBdInfo[BdIdx].TxBufIdxInt = ETH_MAC_BUF_IDX_TX_NONE;
#if (ETH_BDRTXBDNOCHECK == STD_ON)
    Eth_BdrTxBdInfo[BdIdx].RevMultBufCnt = 0U;
#endif /* (ETH_BDRTXBDNOCHECK == STD_ON) */
    /* Clear the confirmation pending queue */
    Eth_BdrBufTxConfPend[BdIdx] = 0U;
    ETH_BDRTX_ASSERTBOUND_SIZE_BDRBUFTXCONFPEND( BdIdx);
  }
#if (ETH_BDRTXBDNOCHECK == STD_ON)
  /* Set free number of tx buffer descriptors. */
  Eth_BdrTxQueBdInfo[QueTxBdIdx].FreeTxBdNo = BdTxNo;
#endif /* (ETH_BDRTXBDNOCHECK == STD_ON) */
  ETH_BDRTX_ASSERTBOUND_SIZE_QUEBDINFO( QueTxBdIdx);
  /* Reset the indexes of the confirmation pending queue -> empty queue */
  Eth_BdrTxQueBdInfo[QueTxBdIdx].ConfPendHead = BdTxIdxStart;
  Eth_BdrTxQueBdInfo[QueTxBdIdx].ConfPendTail = BdTxIdxStart;
  Eth_BdrTxQueBdInfo[QueTxBdIdx].ConfPendFull = FALSE;

  DBG_ETH_BDRINITBDTXQUEUE_EXIT(CtrlIdx,QueTxBdIdx);

  return;
}
/* Deviation MISRAC2012-2 <+4> */
FUNC_P2VAR(Eth_DataType, AUTOMATIC, ETH_CODE) Eth_BdrBufTxGetAddr
(
  uint8 CtrlIdx,
  uint8 QueTxBufIdx,
  uint16 BufTxIdxInt
)
{
  CONSTP2CONST(Eth_QueTxBufCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBuf =
                                         ETH_CFG_GET_PTR_TO_QUETXBUFCFG_VED(CtrlIdx, QueTxBufIdx);
  /* get size of one Tx buffer */
  const uint32 BufTxSize = pQueTxBuf->CtrlTxBufLenByte;
  Eth_MacBufIdxType BufTxIdxRel;
  P2VAR(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) BufStartAddr;
  P2VAR(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) BufAddr;

  TS_PARAM_UNUSED( CtrlIdx );
  /* Convert internal buffer idx to buffer idx */
  ETH_FRAME_BUFTXIDX_CONV_REL( pQueTxBuf, BufTxIdxInt, BufTxIdxRel );
  /* get start address of Rx buffers */
  BufStartAddr = &Eth_MemSecLst[pQueTxBuf->BufTxMemSecIdx][pQueTxBuf->OffsetBufTx];

  /* calculate the address */
  BufAddr = &BufStartAddr[(BufTxSize * BufTxIdxRel)];

  return BufAddr;
}

#if (ETH_DEV_ERROR_DETECT == STD_ON)
/* Deviation MISRAC2012-2 <+4> */
FUNC(boolean, ETH_CODE) Eth_FrameBufBeforTrans
(
  uint8 CtrlIdx,
  uint16 BufTxIdxInt
)
{
  Eth_BdrBufTxFlagType BufTxFlag;
  boolean BeforeTrans = FALSE;

  DBG_ETH_FRAMEBUFBEFORTRANS_ENTRY(CtrlIdx,BufTxIdxInt);

  TS_PARAM_UNUSED( CtrlIdx );
  ETH_BDRTX_ASSERTBOUND_SIZE_BUFINFOTX( BufTxIdxInt);
  /* buffer is before transmit when following condition is valid:
   * LOCK == 1 && USR_TRANS == 0
   */
  TS_AtomicAssign8( BufTxFlag, Eth_BdrBufInfoTx[BufTxIdxInt].Flag);
  if( (BufTxFlag & (ETH_BDR_BUFTX_LOCK | ETH_BDR_BUFTX_USR_TRANS) ) == (ETH_BDR_BUFTX_LOCK))
  {
    BeforeTrans = TRUE;
  }
  DBG_ETH_FRAMEBUFBEFORTRANS_EXIT(BeforeTrans,CtrlIdx,BufTxIdxInt);

  return BeforeTrans;
}
#endif /* ETH_DEV_ERROR_DETECT  */

#if (ETH_GLOBAL_TIME_SUPPORT == STD_ON) && (ETH_EGRESS_SUPPORT == STD_ON)
/* Deviation MISRAC2012-2 <+4> */
FUNC(void, ETH_CODE) Eth_FrameBufTxSetEgress
(
  uint8 CtrlIdx,
  uint16 BufTxIdxInt
)
{
  DBG_ETH_FRAMEBUFTXSETEGRESS_ENTRY(CtrlIdx,BufTxIdxInt);

  TS_PARAM_UNUSED( CtrlIdx );
  ETH_BDRTX_ASSERTBOUND_SIZE_BUFINFOTX( BufTxIdxInt);
  TS_AtomicAssign8( Eth_BdrBufInfoTx[BufTxIdxInt].Flag,
                    (Eth_BdrBufInfoTx[BufTxIdxInt].Flag | ETH_BDR_BUFTX_EGRESS)
                  );

  DBG_ETH_FRAMEBUFTXSETEGRESS_EXIT(CtrlIdx,BufTxIdxInt);

  return;
}

#if (ETH_DEV_ERROR_DETECT == STD_ON)
/* Deviation MISRAC2012-2 <+4> */
FUNC(boolean, ETH_CODE) Eth_FrameBufReadyForEgress
(
  uint8 CtrlIdx,
  uint16 BufTxIdxInt
)
{
  Eth_BdrBufTxFlagType BufTxFlag;
  boolean ReadyForEgress = FALSE;

  DBG_ETH_FRAMEBUFREADYFOREGRESS_ENTRY(CtrlIdx,BufTxIdxInt);

  TS_PARAM_UNUSED( CtrlIdx );
  ETH_BDRTX_ASSERTBOUND_SIZE_BUFINFOTX( BufTxIdxInt);
  /* check if the buffer is in the right state
   * CTRL_TRANS == 1 && CONF == 1 && EGRESS == 1 && ERR == 0
   */
  TS_AtomicAssign8( BufTxFlag, Eth_BdrBufInfoTx[BufTxIdxInt].Flag);
  if( (BufTxFlag &
        (ETH_BDR_BUFTX_CTRL_TRANS | ETH_BDR_BUFTX_CONF | ETH_BDR_BUFTX_EGRESS | ETH_BDR_BUFTX_ERR)
      ) == (ETH_BDR_BUFTX_CTRL_TRANS | ETH_BDR_BUFTX_CONF | ETH_BDR_BUFTX_EGRESS)
    )
  {
    ReadyForEgress = TRUE;
  }
  DBG_ETH_FRAMEBUFREADYFOREGRESS_EXIT(ReadyForEgress,CtrlIdx,BufTxIdxInt);

  return ReadyForEgress;
}
#endif /* ETH_DEV_ERROR_DETECT  */
#endif /* (ETH_GLOBAL_TIME_SUPPORT == STD_ON) && (ETH_EGRESS_SUPPORT == STD_ON) */

#if (ETH_QOS_SUPPORT == STD_ON)
FUNC(void, ETH_CODE) Eth_BdrFrameTransmit
(
  uint8 CtrlIdx,
  Eth_MacBufIdxType BufIdxInt
)
{
  const uint8 QueTxBufIdx = Eth_BdrBufInfoTx[BufIdxInt].QueTxBufIdx;
  P2VAR(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) pBuf;

  DBG_ETH_BDRFRAMETRANSMIT_ENTRY(CtrlIdx,BufIdxInt);
  ETH_BDRTX_ASSERTBOUND_SIZE_BUFINFOTX( BufIdxInt);

  /* Retrieve the buffer address. */
  pBuf = Eth_BdrTxGetBufAddr( CtrlIdx, BufIdxInt);
  /* Link buffer to tx buf desc and transmit frame. */
  (void) Eth_BdrTxLnkBdTx( CtrlIdx, QueTxBufIdx, BufIdxInt, pBuf, FALSE);

  DBG_ETH_BDRFRAMETRANSMIT_EXIT(CtrlIdx,BufIdxInt);
  return;
}

FUNC(uint16, ETH_CODE) Eth_FrameBufGetFrameLen
(
  uint8 CtrlIdx,
  uint16 BufTxIdxInt
)
{
  const uint16 FrameLen = Eth_BdrBufInfoTx[BufTxIdxInt].FrameLen;

  DBG_ETH_FRAMEBUFGETFRAMELEN_ENTRY(CtrlIdx,BufTxIdxInt);

  ETH_BDRTX_ASSERTBOUND_SIZE_BUFINFOTX( BufTxIdxInt);
  TS_PARAM_UNUSED( CtrlIdx );

  DBG_ETH_FRAMEBUFGETFRAMELEN_EXIT(FrameLen,CtrlIdx,BufTxIdxInt);

  return FrameLen;
}
#endif /* (ETH_QOS_SUPPORT == STD_ON) */

#if (ETH_SUPPORT_RETRANSMIT == STD_ON)
FUNC(Std_ReturnType, ETH_CODE) Eth_FrameRetransmit
(
  const uint8 CtrlIdx,
  const uint8 OrigCtrlIdx,
  CONSTP2VAR(Eth_BufIdxType, AUTOMATIC, ETH_APPL_DATA) pBufId,
  CONSTP2CONST(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) pData,
  const Eth_FrameType FrameType,
  const uint16 LenByte,
  CONSTP2CONST(Eth_RetransmitInfoType, AUTOMATIC, ETH_APPL_DATA) pReInfo
)
{
  const Eth_BufIdxType BufIdOrig = *pBufId;
  P2VAR(Eth_MacRxInfoType, AUTOMATIC, ETH_APPL_DATA) pRxInfo = NULL_PTR;
  P2VAR(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) pBuf;
  Eth_MacBufIdxType BufIdxIntOrig = 0U;
  Eth_BufIdxType BufId = 0U;
  BufReq_ReturnType Ret = BUFREQ_E_NOT_OK;
  Std_ReturnType Result;
  uint8 QueTxBufIdx;
  uint8 QueTxBdIdx;

  DBG_ETH_FRAMERETRANSMIT_ENTRY(CtrlIdx,OrigCtrlIdx,pBufId,pData,FrameType,LenByte,pReInfo)
  /* Get the tx queue indexes from the prio. */
  Eth_BdrTxGetQueTxIdxByPrio( CtrlIdx, pReInfo->Priority, &QueTxBufIdx, &QueTxBdIdx);

  if( ETH_BUFIDXTYPE_INVALID == BufIdOrig)
  {
    /* Re-transmission is called inside EthIf_RxIndication context. Retrieve the RxInfo data. */
    pRxInfo = Eth_FrameBufRxGetRxInfo( OrigCtrlIdx, pData);

#if (ETH_DEV_ERROR_DETECT == STD_ON)
    if( NULL_PTR == pRxInfo)
    {
      /* The provided data pointer is not valid, exit function with error. */
      ETH_DET_REPORT_ERROR( ETH_RETRANSMIT_SVCID, ETH_E_INV_PARAM);
    }
    else if( pRxInfo->ReTxTrig )
    {
      /* The Eth_Retransmit() is called a second time inside the same EthIf_RxIndication(). */
      ETH_DET_REPORT_ERROR( ETH_RETRANSMIT_SVCID, ETH_E_INV_PARAM);
    }
    else
    {
      CONSTP2CONST(Eth_QueRxCfgType, AUTOMATIC, ETH_APPL_CONST) pQueRx =
                                                   ETH_CFG_GET_PTR_TO_QUERXCFG(pRxInfo->QueRxIdx);

      if( TRUE == pQueRx->MultiRxBuf)
      {
        /* For queues with multi buffer frames re-transmission is not supported. */
        ETH_DET_REPORT_ERROR( ETH_RETRANSMIT_SVCID, ETH_E_INV_PARAM);
      }
      else
#else /* (ETH_DEV_ERROR_DETECT == STD_ON) */
    {
#endif /* (ETH_DEV_ERROR_DETECT == STD_ON) */
      {
        /* A new tx buffer must be allocated (is indicated with BUSY). */
        Ret = BUFREQ_E_BUSY;
      }
    }
  }
  else
  {
    CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl =
                                                             ETH_CFG_GET_PTR_TO_CTRL(OrigCtrlIdx);
    /* Re-transmission is called inside EthIf_TxConformation data. */
    /* Convert BufTxId into internal Tx buf idx */
    ETH_FRAME_BUFTXID_CONV_TXBUFIDX( pCtrl, BufIdOrig, BufIdxIntOrig );
    ETH_BDRTX_ASSERTBOUND_SIZE_BUFINFOTX( BufIdxIntOrig);
    {
#if (ETH_DEV_ERROR_DETECT == STD_ON)
      if( Eth_BdrTxRetxCheckTxBuf( BufIdxIntOrig) )
#endif /* (ETH_DEV_ERROR_DETECT == STD_ON) */
      {
        /* Check if re-transmission shall be on same tx buffer queue. */
        if( Eth_BdrBufInfoTx[BufIdxIntOrig].QueTxBufIdx != QueTxBufIdx )
        {
          /* Target tx queue is different to current queue, a new tx buf id must be allocated. */
          Ret = BUFREQ_E_BUSY;
        }
        else
        {
          /* Target Tx queue is same as the current tx queue. No new tx buf id needed. */
          BufId = BufIdOrig;
          Ret = BUFREQ_OK;
          /* Reset the flag to LOCK (same as after Eth_ProvideTxBuffer().
           * No critical section is needed because it was already LOCK before (only the other flags
           * are cleared.)
           */
          TS_AtomicAssign8( Eth_BdrBufInfoTx[BufIdxIntOrig].Flag, ETH_BDR_BUFTX_LOCK);
        }
      }
    }
  }
  if( BUFREQ_E_BUSY == Ret)
  {
    uint16 BufLenDumy = 0U; /* Indication that no buffer is needed. */

    /* Retrieve a free buffer index (no buffer is allocated because length is 0). */
    Ret = Eth_BdrProvideTxBuffer(CtrlIdx,&BufId,NULL_PTR,&BufLenDumy,QueTxBufIdx,QueTxBdIdx);
  }
  if( BUFREQ_OK == Ret)
  {
    CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
    Eth_MacBufIdxType BufIdxInt;

    /* A free Tx buf idx was found, continue with transmit processing. Return the new tx buf id. */
    *pBufId = BufId;
    /* convert BufTxId into internal Tx buf idx */
    ETH_FRAME_BUFTXID_CONV_TXBUFIDX( pCtrl, BufId, BufIdxInt );
    ETH_BDRTX_ASSERTBOUND_SIZE_BUFINFOTX( BufIdxInt);
    /* Store needed meta data into tx buf context. */
    if( pRxInfo != NULL_PTR)
    {
      /* Retransmission was called inside EthIf_RxIndication. Mark Rx buffer is not released. */
      pRxInfo->ReTxTrig = TRUE;
      /* Store rx buffer index, ... */
      Eth_BdrBufInfoTx[BufIdxInt].MemId = ETH_BDRTX_MEMID_RTBUFRX;
      Eth_BdrBufInfoTx[BufIdxInt].RtCtrlIdx = pRxInfo->CtrlIdx;
      Eth_BdrBufInfoTx[BufIdxInt].RtQueIdx = pRxInfo->QueRxIdx;
      Eth_BdrBufInfoTx[BufIdxInt].RtBufIdx = pRxInfo->BufRxIdx;
    }
    else
    {
      const uint16 MemId = Eth_BdrBufInfoTx[BufIdxIntOrig].MemId;
      /* Retransmission was called inside EthIf_TxConfirmation. */
      if( (ETH_BDRTX_MEMID_RTMEMID == MemId) || (ETH_BDRTX_MEMID_RTBUFRX == MemId) )
      {
        /* The buffer was already re-transmitted before, re-use it. */
        Eth_BdrBufInfoTx[BufIdxInt].RtCtrlIdx = Eth_BdrBufInfoTx[BufIdxIntOrig].RtCtrlIdx;
        Eth_BdrBufInfoTx[BufIdxInt].RtQueIdx = Eth_BdrBufInfoTx[BufIdxIntOrig].RtQueIdx;
        Eth_BdrBufInfoTx[BufIdxInt].RtBufIdx = Eth_BdrBufInfoTx[BufIdxIntOrig].RtBufIdx;
        Eth_BdrBufInfoTx[BufIdxInt].MemId = Eth_BdrBufInfoTx[BufIdxIntOrig].MemId;
      }
      else
      {
        /* The buffer is from first transmission, re-use it. */
        Eth_BdrBufInfoTx[BufIdxInt].RtCtrlIdx = OrigCtrlIdx;
        Eth_BdrBufInfoTx[BufIdxInt].RtQueIdx = Eth_BdrBufInfoTx[BufIdxIntOrig].QueTxBufIdx;
        Eth_BdrBufInfoTx[BufIdxInt].RtBufIdx = Eth_BdrBufInfoTx[BufIdxIntOrig].MemId;
        Eth_BdrBufInfoTx[BufIdxInt].MemId = ETH_BDRTX_MEMID_RTMEMID;
      }
      if( BufIdxIntOrig != BufIdxInt)
      {
        /* A new buf id is used, thus indicate that origin buffer is not deleted. */
        Eth_BdrBufInfoTx[BufIdxIntOrig].MemId = ETH_BDRTX_MEMID_NONE;
      }
    }
    /* Retrieve the buffer address. */
    pBuf = Eth_BdrTxGetBufAddr( CtrlIdx, BufIdxInt);
    /* Write the Ethernet headers. */
    Eth_BdrTxWrtEthHead( CtrlIdx, pBuf, FrameType, pReInfo->PhysAddrPtr);
    /* Continue with the Eth_Transmit processing. */
    Result = Eth_BdrTxTransmit2( CtrlIdx, BufIdxInt, pBuf, pReInfo->TxConfirmation, LenByte);
  }
  else
  {
    /* No free tx buffer index, return E_NOT_OK. */
    Result = E_NOT_OK;
  }
  DBG_ETH_FRAMERETRANSMIT_EXIT(Result,CtrlIdx,OrigCtrlIdx,pBufId,pData,FrameType,LenByte,pReInfo)
  return Result;
}
#endif /* (ETH_SUPPORT_RETRANSMIT == STD_ON) */

#if (ETH_BUFFER_LIST_SUPPORT == STD_ON)
FUNC(Std_ReturnType, ETH_CODE) Eth_FrameTransmitBufList
(
  const uint8 CtrlIdx,
  const uint8 Priority,
  CONSTP2CONST(Eth_BufListType, AUTOMATIC, ETH_APPL_DATA) pBufLst,
  const uint8 BufLstNo,
  CONSTP2CONST(uint8, AUTOMATIC, ETH_APPL_DATA) pUser
)
{
  Eth_BufIdxType BufId;
  BufReq_ReturnType Ret = BUFREQ_E_NOT_OK;
  Std_ReturnType Result;
  uint8 QueTxBufIdx;
  uint8 QueTxBdIdx;

  DBG_ETH_FRAMETRANSMITBUFLIST_ENTRY(CtrlIdx,Priority,pBufLst,BufLstNo,pUser);

  /* Get the tx queue indexes from the prio. */
  Eth_BdrTxGetQueTxIdxByPrio( CtrlIdx, Priority, &QueTxBufIdx, &QueTxBdIdx);
  {
    uint16 BufLenDumy = 0U; /* Indication that no buffer is needed. */

    /* Retrieve a free buffer index (no buffer is allocated because length is 0). */
    Ret = Eth_BdrProvideTxBuffer(CtrlIdx,&BufId,NULL_PTR,&BufLenDumy,QueTxBufIdx,QueTxBdIdx);
  }
  if( BUFREQ_OK == Ret)
  {
    CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
    Eth_MacBufIdxType BufIdxInt;
    uint16 LenByte = 0U;
    uint16 BufLstIdx;

    /* A free Tx buf idx was found, continue with transmit processing. */
    /* convert BufTxId into internal Tx buf idx */
    ETH_FRAME_BUFTXID_CONV_TXBUFIDX( pCtrl, BufId, BufIdxInt );
    ETH_BDRTX_ASSERTBOUND_SIZE_BUFINFOTX( BufIdxInt);
    /* Store needed provided buffer list and user ptr into tx buf context. */
    Eth_BdrBufInfoTx[BufIdxInt].MemId = ETH_BDRTX_MEMID_NONE;
    Eth_BdrBufInfoTx[BufIdxInt].pBufLst = pBufLst;
    Eth_BdrBufInfoTx[BufIdxInt].BufLstNo = BufLstNo;
    Eth_BdrBufInfoTx[BufIdxInt].pUser = pUser;

    /* Count the buffer length. */
    for( BufLstIdx = 0U; BufLstIdx < BufLstNo; BufLstIdx++)
    {
      LenByte += pBufLst[BufLstIdx].LenByte;
    }
#if (ETH_DEV_ERROR_DETECT == STD_ON)
    /* Check minimum frame size. */
    if( LenByte < ETH_MAC_ETHFRAME_TX_OVERHEAD_LEN )
    {
      ETH_DET_REPORT_ERROR( ETH_TRANSMITBUFLIST_SVCID, ETH_E_INV_PARAM);
      Eth_BdrTxNoFreeTxBd( CtrlIdx, QueTxBufIdx, BufIdxInt, TRUE);
      Result = E_NOT_OK;
    }
    else if( LenByte > ETH_MAC_ETHFRAME_TX_DRIV_LEN_MAX )
    {
      ETH_DET_REPORT_ERROR( ETH_TRANSMITBUFLIST_SVCID, ETH_E_INV_PARAM);
      Eth_BdrTxNoFreeTxBd( CtrlIdx, QueTxBufIdx, BufIdxInt, TRUE);
      Result = E_NOT_OK;
    }
    else
#endif /* ETH_DEV_ERROR_DETECT  */
    {
      /* Continue with the Eth_Transmit processing (TxConfirmation is true if pUser is not NULL_PTR,
       * frame length is reduced of Ethernet header because header size is added later anyway).
       */
      const boolean TxConfirmation = (pUser != NULL_PTR) ? TRUE : FALSE;
      Result = Eth_BdrTxTransmit2
        ( CtrlIdx, BufIdxInt, NULL_PTR, TxConfirmation, LenByte - ETH_MAC_ETHFRAME_TX_OVERHEAD_LEN);
    }
  }
  else
  {
    /* No free tx buffer index, return E_NOT_OK. */
    Result = E_NOT_OK;
  }
  DBG_ETH_FRAMETRANSMITBUFLIST_EXIT(Result,CtrlIdx,Priority,pBufLst,BufLstNo,pUser);
  return Result;
}
#endif /* (ETH_BUFFER_LIST_SUPPORT == STD_ON) */

#if (ETH_ENABLE_TX_IRQ_CALLOUT_SUPPORT == STD_ON)
FUNC(void, ETH_CODE) Eth_FrameSetTxInterruptUsercalloutMode
(
  const uint8 CtrlIdx,
  const uint8 QueTxBufIdx,
  const Eth_ModeType Mode
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);

  DBG_ETH_FRAMESETTXINTERRUPTUSERCALLOUTMODE_ENTRY(CtrlIdx,QueTxBufIdx,Mode);

  Eth_MacFpLst[pCtrl->MacFpLstIdx].MacSetTxIrqModeFp( CtrlIdx, QueTxBufIdx, Mode);

  DBG_ETH_FRAMESETTXINTERRUPTUSERCALLOUTMODE_EXIT(CtrlIdx,QueTxBufIdx,Mode);
}
#endif /* (ETH_ENABLE_RX_IRQ_CALLOUT_SUPPORT == STD_ON) */

#define ETH_STOP_SEC_CODE
#include <Eth_MemMap.h>
/*==================[internal function definitions]=========================*/
#define ETH_START_SEC_CODE
#include <Eth_MemMap.h>
/* Deviation MISRAC2012-2 <+4> */
static FUNC( void, ETH_CODE) Eth_BdrTxGetQueTxIdxByPrio
(
  const uint8 CtrlIdx,
  const uint8 Priority,
  CONSTP2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) pQueTxBufIdx,
  CONSTP2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) pQueTxBdIdx
)
{
#if (ETH_QOS_SUPPORT == STD_ON)
  /* get the QueTxBufIdx from the priority */
  const uint8 QueTxBufIdx = Eth_QosGetQueTxBufIdxByPrio( CtrlIdx, Priority);

  DBG_ETH_BDRTXGETQUETXIDXBYPRIO_ENTRY(CtrlIdx,Priority,pQueTxBufIdx,pQueTxBdIdx);

  if( QueTxBufIdx != ETH_QOS_QUETXBD_IDX_NONE )
  {
    CONSTP2CONST(Eth_QueTxBufCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBuf =
                                                      ETH_CFG_GET_PTR_TO_QUETXBUFCFG(QueTxBufIdx);
    /* Return the found tx queue indexes. */
    *pQueTxBufIdx = QueTxBufIdx;
    *pQueTxBdIdx = pQueTxBuf->QueTxBdIdx;
  }
  else
  {
    /* The priority is zero or not configured, thus this frame will be sent by best effort queue.*/
#if (ETH_DEV_ERROR_DETECT == STD_ON) && (ETH_QOS_PRIORITY_CHECK_DET == STD_ON)
    if( Priority != 0U )
    {
      ETH_DET_REPORT_ERROR(ETH_PROVIDETXBUFFER_SVCID, ETH_E_INV_PARAM);
    }
#endif /* (ETH_DEV_ERROR_DETECT == STD_ON) */
#else /* (ETH_QOS_SUPPORT == STD_ON) */

  DBG_ETH_BDRTXGETQUETXIDXBYPRIO_ENTRY(CtrlIdx,Priority,pQueTxBufIdx,pQueTxBdIdx);

  TS_PARAM_UNUSED(Priority);
  {
#endif /* (ETH_QOS_SUPPORT == STD_ON) */
    {
      CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl=ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
      /* get queue Tx buffer index for best effort queue of this controller */
      *pQueTxBufIdx = pCtrl->QueTxBufBeIdx;
      *pQueTxBdIdx = pCtrl->QueTxBdBeIdx;
    }
  }

  DBG_ETH_BDRTXGETQUETXIDXBYPRIO_EXIT(CtrlIdx,Priority,pQueTxBufIdx,pQueTxBdIdx);

  return;
}

/* Deviation MISRAC2012-1 <START> */
static FUNC(BufReq_ReturnType, ETH_CODE) Eth_BdrProvideTxBuffer
(
  uint8 CtrlIdx,
  P2VAR(Eth_BufIdxType, AUTOMATIC, ETH_APPL_DATA) BufIdxPtr,
  P2VAR(P2VAR(Eth_DataType, TYPEDEF, ETH_APPL_DATA), AUTOMATIC, ETH_APPL_DATA) BufPtr,
  P2VAR(uint16, AUTOMATIC, ETH_APPL_DATA) LenBytePtr,
  uint8 QueTxBufIdx,
  uint8 QueTxBdIdx
)
/* Deviation MISRAC2012-1 <STOP> */
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  CONSTP2CONST(Eth_QueTxBufCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBuf =
                                                ETH_CFG_GET_PTR_TO_QUETXBUFCFG(QueTxBufIdx);

  BufReq_ReturnType Ret = BUFREQ_E_NOT_OK;
  uint16 BufTxLenMax;

  DBG_ETH_BDRPROVIDETXBUFFER_ENTRY(CtrlIdx,BufIdxPtr,BufPtr,LenBytePtr,QueTxBufIdx,QueTxBdIdx);

  /* Calculate the max buffer len for the application */
  BufTxLenMax = pQueTxBuf->TxFrameLenByte - ETH_MAC_ETHFRAME_HEADER_LEN;
  if( *LenBytePtr > BufTxLenMax )
  {
    *LenBytePtr = BufTxLenMax;
    ETH_ERROR_CNT_INC(ETH_ERROR_CNT_BDRTXPROVIDETXBUFFEROVFL);
    Ret = BUFREQ_E_OVFL;
  }
  else
  {
    Eth_MacBufIdxType BufIdxInt;

    /* Critical section because function is reentrant */
    ETH_ENTER_EXCLUSIVE_AREA_TX();
    /* Check all transmitted buffer descriptors and unlink the buffer */
    Eth_BdrTxBdCheckTransmitedUnlink( CtrlIdx, QueTxBdIdx);

    ETH_BDRTX_ASSERTBOUND_SIZE_NXTFREEBUFIDX( QueTxBufIdx);
    /* Get the next free tx buffer. */
    BufIdxInt = Eth_BdrTxNxtFreeBufIdx[QueTxBufIdx];
    if( BufIdxInt != ETH_MAC_BUF_IDX_TX_NONE)
    {
      Std_ReturnType MemTxReqRet;

      ETH_BDRTX_ASSERTBOUND_SIZE_BUFINFOTX( BufIdxInt);
#if (ETH_SUPPORT_RETRANSMIT == STD_ON) || (ETH_BUFFER_LIST_SUPPORT == STD_ON)
      if( 0U == *LenBytePtr)
      {
        /* No buffer is requested, thus lock buf idx and return. */
        MemTxReqRet = E_OK;
        Eth_BdrBufInfoTx[BufIdxInt].MemId = ETH_BDRTX_MEMID_NONE;
      }
      else
#endif /* (ETH_SUPPORT_RETRANSMIT == STD_ON) || (ETH_BUFFER_LIST_SUPPORT == STD_ON) */
      {
        uint16 MemId;
        uint16 MemBufLen;

        MemBufLen = *LenBytePtr + ETH_MAC_ETHFRAME_TX_OVERHEAD_LEN;
        /* Request needed memory chunk */
        MemTxReqRet = Eth_BdrMemTxRequest( CtrlIdx, QueTxBufIdx, &MemId, BufPtr, &MemBufLen );
        if( E_OK == MemTxReqRet )
        {
          Eth_BdrBufInfoTx[BufIdxInt].MemId = MemId;
          /* Consider the offset in the buffer pointer parameter and set length parameter */
          *BufPtr = &((*BufPtr)[ ETH_MAC_ETHFRAME_TX_OVERHEAD_LEN]);
          *LenBytePtr = MemBufLen - ETH_MAC_ETHFRAME_TX_OVERHEAD_LEN;
#if (ETH_DEV_ERROR_DETECT == STD_ON)
          /* Save the provided memory length for check in Eth_Transmit() */
          Eth_BdrBufInfoTx[BufIdxInt].MemLen = MemBufLen;
#endif /* (ETH_DEV_ERROR_DETECT == STD_ON) */
        }
        else
        {
          /* Not free memory chunk as requested, thus return with error. */
          Ret = BUFREQ_E_BUSY;
          ETH_ERROR_CNT_INC(ETH_ERROR_CNT_BDRTXPROVIDETXBUFFERBUSY);
        }
      }
      if( E_OK == MemTxReqRet )
      {
        /* Actual buffer is free, thus it is locked and return to application */
        TS_AtomicAssign8( Eth_BdrBufInfoTx[BufIdxInt].Flag, ETH_BDR_BUFTX_LOCK);
        Eth_BdrBufInfoTx[BufIdxInt].QueTxBufIdx = QueTxBufIdx;
#if (ETH_BUFFER_LIST_SUPPORT == STD_ON)
        /* Init the buffer list members. */
        Eth_BdrBufInfoTx[BufIdxInt].pBufLst = NULL_PTR;
        Eth_BdrBufInfoTx[BufIdxInt].BufLstNo = 0U;
#endif /* (ETH_BUFFER_LIST_SUPPORT == STD_ON) */
        /* Convert to the API buffer idx (remove buffer idx offset) */
        ETH_FRAME_BUFTXIDX_CONV_BUFTXID( pCtrl, BufIdxInt, *BufIdxPtr);
        Ret = BUFREQ_OK;
        /* Set next free buf idx to next linked buf (for next Eth_ProvideTxBuffer call). */
        Eth_BdrTxNxtFreeBufIdx[QueTxBufIdx] = Eth_BdrBufInfoTx[BufIdxInt].NxtFreeBufIdx;
      }
    }
    else
    {
      /* There is no free buffer, return with error. */
      Ret = BUFREQ_E_BUSY;
      ETH_ERROR_CNT_INC(ETH_ERROR_CNT_BDRTXPROVIDETXBUFFERBUSY);
    }
    ETH_EXIT_EXCLUSIVE_AREA_TX();
  }

  DBG_ETH_BDRPROVIDETXBUFFER_EXIT(Ret,CtrlIdx,BufIdxPtr,BufPtr,LenBytePtr,QueTxBufIdx,QueTxBdIdx);

  return Ret;
}

static FUNC(void, ETH_CODE) Eth_BdrTxWrtEthHead
(
  const uint8 CtrlIdx,
  P2VAR(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) pBuf,
  const Eth_FrameType FrameType,
  CONSTP2CONST(uint8, AUTOMATIC, ETH_APPL_DATA) pPhysAddr
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  P2VAR(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) pBufUpd = pBuf;

  DBG_ETH_BDRTXWRTETHHEAD_ENTRY(CtrlIdx,pBuf,FrameType,pPhysAddr);

  /* Consider offset of the header */
  ETH_MAC_CONSIDER_BUF_HEADER_TX(pBufUpd);

  /* construct the frame header: */
  /* - Destination MAC address: Copy into buffer (provided dest address is already in network
   *   byte order (big endian)
   */
  TS_MemCpy( pBufUpd, pPhysAddr, ETH_PHY_ADDRESS_LEN);
  /* - Insert source MAC address.*/
  Eth_MacFpLst[pCtrl->MacFpLstIdx].MacInsertSrcPhyAddrFp( CtrlIdx, pBufUpd);
  /* - Type field: Copy the provided type field (consider network byte order big endian)
   */
  pBufUpd[ETH_MAC_ETHFRAME_TYPE_OFFSET] = (uint8)(FrameType >> 8U);
  pBufUpd[ETH_MAC_ETHFRAME_TYPE_OFFSET + 1U] = (uint8)(FrameType & 0xFFU);

  DBG_ETH_BDRTXWRTETHHEAD_EXIT(CtrlIdx,pBuf,FrameType,pPhysAddr);

  return;
}

static FUNC(Std_ReturnType, ETH_CODE) Eth_BdrTxTransmit2
(
  const uint8 CtrlIdx,
  const Eth_MacBufIdxType BufIdxInt,
  CONSTP2VAR(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) pBuf,
  const boolean TxConfirmation,
  const uint16 LenByte
)
{
  const uint8 QueTxBufIdx = Eth_BdrBufInfoTx[BufIdxInt].QueTxBufIdx;
  Eth_BdrBufTxFlagType Flag;
  Std_ReturnType Ret;

  DBG_ETH_BDRTXTRANSMIT2_ENTRY(CtrlIdx,BufIdxInt,pBuf,TxConfirmation,LenByte);

  ETH_BDRTX_ASSERTBOUND_SIZE_BUFINFOTX( BufIdxInt);
  /* No critical section is needed since it is assumed that there is no API call for the some
   * buffer simultaneous.
   */
  TS_AtomicAssign8( Flag, Eth_BdrBufInfoTx[BufIdxInt].Flag);
  /* indicate that Eth_Transmit was called for this buffer */
  Flag |= ETH_BDR_BUFTX_USR_TRANS;
  if( TxConfirmation)
  {
    Flag |= ETH_BDR_BUFTX_CONF;
  }
  TS_AtomicAssign8( Eth_BdrBufInfoTx[BufIdxInt].Flag, Flag);
  /* store frame length */
  Eth_BdrBufInfoTx[BufIdxInt].FrameLen = (LenByte + ETH_MAC_ETHFRAME_TX_OVERHEAD_LEN );

#if (ETH_QOS_SUPPORT == STD_ON)
  {
    CONSTP2CONST(Eth_QueTxBufCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBuf =
                                                    ETH_CFG_GET_PTR_TO_QUETXBUFCFG(QueTxBufIdx);
    const uint8 QueTxBdIdx = pQueTxBuf->QueTxBdIdx;
    CONSTP2CONST(Eth_QueTxBdCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBd =
                                                      ETH_CFG_GET_PTR_TO_QUETXBDCFG(QueTxBdIdx);
    /* Only when there are more than one control stream assigned to this HW queue
     * call QoS handling for this frame.
     */
    if( pQueTxBd->CtrlStrmNo > 1U )
    {
      Eth_QosTxQueAdd( CtrlIdx, QueTxBufIdx, BufIdxInt);
      Ret = E_OK;
    }
    else
    {
      Ret = Eth_BdrTxLnkBdTx( CtrlIdx, QueTxBufIdx, BufIdxInt, pBuf, TRUE);
    }
  }
#else /* (ETH_QOS_SUPPORT == STD_ON) */
  Ret = Eth_BdrTxLnkBdTx( CtrlIdx, QueTxBufIdx, BufIdxInt, pBuf, TRUE);
#endif /* (ETH_QOS_SUPPORT == STD_ON) */

  DBG_ETH_BDRTXTRANSMIT2_EXIT(Ret,CtrlIdx,BufIdxInt,pBuf,TxConfirmation,LenByte);

  return Ret;
}

#if (ETH_QOS_SUPPORT == STD_ON) || (ETH_SUPPORT_RETRANSMIT == STD_ON)
/* Deviation MISRAC2012-2 <+4> */
static FUNC_P2VAR(Eth_DataType, AUTOMATIC, ETH_CODE) Eth_BdrTxGetBufAddr
(
  const uint8 CtrlIdx,
  const Eth_MacBufIdxType BufIdxInt
)
{
  const uint8 QueTxBufIdx = Eth_BdrBufInfoTx[BufIdxInt].QueTxBufIdx;
  P2VAR(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) pBuf;

  DBG_ETH_BDRTXGETBUFADDR_ENTRY(CtrlIdx,BufIdxInt);

  ETH_BDRTX_ASSERTBOUND_SIZE_BUFINFOTX( BufIdxInt);
#if (ETH_SUPPORT_RETRANSMIT == STD_ON)
  if( ETH_BDRTX_MEMID_RTBUFRX == Eth_BdrBufInfoTx[BufIdxInt].MemId)
  {
    /* The buffer is a Rx buffer which is re-transmitted. Retrieve buffer address. */
    pBuf = Eth_BdrRxGetBufAddrByBufRxIdx( Eth_BdrBufInfoTx[BufIdxInt].RtCtrlIdx,
                                          Eth_BdrBufInfoTx[BufIdxInt].RtQueIdx,
                                          Eth_BdrBufInfoTx[BufIdxInt].RtBufIdx
                                        );
    /* Consider offset of the header */
    ETH_MAC_CONSIDER_BUF_HEADER_RX(pBuf);
  }
  else if( ETH_BDRTX_MEMID_RTMEMID == Eth_BdrBufInfoTx[BufIdxInt].MemId)
  {
    /* The buffer is a tx buffer which was already re-transmitted. Retrieve buffer address. */
    pBuf = Eth_BdrMemTxGetAddr( Eth_BdrBufInfoTx[BufIdxInt].RtCtrlIdx,
                                Eth_BdrBufInfoTx[BufIdxInt].RtQueIdx,
                                Eth_BdrBufInfoTx[BufIdxInt].RtBufIdx
                              );
  }
  else
#endif /* (ETH_SUPPORT_RETRANSMIT == STD_ON) */
  {
    /* The buffer is a regular mem chunk of this tx buffer queue. */
    pBuf = Eth_BdrMemTxGetAddr( CtrlIdx, QueTxBufIdx, Eth_BdrBufInfoTx[BufIdxInt].MemId);
  }

  DBG_ETH_BDRTXGETBUFADDR_EXIT(pBuf,CtrlIdx,BufIdxInt);

  return pBuf;
}
#endif /* (ETH_QOS_SUPPORT == STD_ON) || (ETH_SUPPORT_RETRANSMIT == STD_ON) */

static FUNC( Std_ReturnType, ETH_CODE) Eth_BdrTxLnkBdTx
(
  const uint8 CtrlIdx,
  const uint8 QueTxBufIdx,
  const Eth_MacBufIdxType BufIdxInt,
  CONSTP2VAR(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) pBuf,
  const boolean ErrForcFree
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  CONSTP2CONST(Eth_QueTxBufCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBuf =
                                                    ETH_CFG_GET_PTR_TO_QUETXBUFCFG(QueTxBufIdx);
  const uint8 QueTxBdIdx = pQueTxBuf->QueTxBdIdx;
  Eth_BdrTxFramInfoType FramInfo;
  uint16 BdIdx;
  Eth_BdrBufTxFlagType BufFlag;
  Std_ReturnType Ret;
#if (ETH_BUFFER_LIST_SUPPORT == STD_ON)
  CONSTP2CONST(Eth_BufListType, AUTOMATIC, ETH_APPL_DATA) pBufLst =
                                                            Eth_BdrBufInfoTx[BufIdxInt].pBufLst;
#endif /* (ETH_BUFFER_LIST_SUPPORT == STD_ON) */
#if (ETH_BDRTXBDNOCHECK == STD_ON)
  uint8 BufIdx;
  uint8 BufLstNo;
#endif /* (ETH_BDRTXBDNOCHECK == STD_ON) */

  DBG_ETH_BDRTXLNKBDTX_ENTRY(CtrlIdx,QueTxBufIdx,BufIdxInt,pBuf,ErrForcFree);
  ETH_BDRTX_ASSERTBOUND_SIZE_BUFINFOTX( BufIdxInt);
  FramInfo.BufTxTyp = ETH_MAC_FBUFTX_FSINGLE;
  FramInfo.QueTxBufIdx = QueTxBufIdx;
  FramInfo.BufIdxInt = BufIdxInt;

  /* Critical section is necessary because
   *  - function is reentrant and thus Eth_MacGetNextTxBd(), Eth_MacTxBdFillTx and
   *    Eth_MacIncNextTxBd() must be atomic operation
   * - BdrTxBdUnlinkCheckRel could be also done by other API functions
   */
  ETH_ENTER_EXCLUSIVE_AREA_TX();

  /* Fill common part of frame info struct. */
  TS_AtomicAssign8( BufFlag, Eth_BdrBufInfoTx[BufIdxInt].Flag);
  Eth_BdrTxFillFramInfoCommon( &FramInfo, CtrlIdx, BufFlag);

#if (ETH_BDRTXBDNOCHECK == STD_ON)
  BufLstNo = Eth_BdrTxBufValid( &FramInfo);
  if(BufLstNo == 0U)
  {
    Ret = E_NOT_OK;
  }
  else
#endif /* (ETH_BDRTXBDNOCHECK == STD_ON) */
  {
    /* Buffer can be linked to buf desc, set link status for buffer flag. */
    BufFlag |= ETH_BDR_BUFTX_LINK;
    TS_AtomicAssign8( Eth_BdrBufInfoTx[BufIdxInt].Flag, BufFlag);

#if (ETH_BDRTXBDNOCHECK == STD_ON)
    for( BufIdx = 0U; BufIdx < BufLstNo; BufIdx++ )
#endif /* (ETH_BDRTXBDNOCHECK == STD_ON) */
    {
#if (ETH_BUFFER_LIST_SUPPORT == STD_ON)
      /* Empty (len == 0) buffers are skipped. */
      if( (NULL_PTR == pBufLst) || (pBufLst[BufIdx].LenByte > 0U) )
#endif /* (ETH_BUFFER_LIST_SUPPORT == STD_ON) */
      {
        /* Take the next tx buffer descriptor. It must be always free (already transmitted) because
         * the number of buffers is equal to the number of buffer descriptors (thus for each free
         * buffer there is a free buffer descriptor).
         */
        BdIdx = Eth_MacFpLst[pCtrl->MacFpLstIdx].MacGetNextTxBdFp(CtrlIdx, QueTxBdIdx);
        ETH_BDRTX_ASSERTBOUND_SIZE_BDINFO( BdIdx);
#if (ETH_PRECONDITION_ASSERT_ENABLED == STD_ON)
        /* CHECK: NOPARSE */
        /* Check if buffer descriptor is free. */
        if(Eth_BdrTxBdInfo[BdIdx].TxBufIdxInt != ETH_MAC_BUF_IDX_TX_NONE)
        {
          /* State error: Buffer descriptor is still used, release it. */
          Eth_BdrTxBdUnlinkCheckRel( CtrlIdx, QueTxBdIdx, BdIdx);
          ETH_PRECONDITION_ASSERT
              ( Eth_BdrTxBdInfo[BdIdx].TxBufIdxInt != ETH_MAC_BUF_IDX_TX_NONE, ETH_TRANSMIT_SVCID);
          ETH_ERROR_CNT_INC(ETH_ERROR_CNT_BDRTXTRANSMITSTATE);
        }
        /* CHECK: PARSE */
#endif /* (ETH_PRECONDITION_ASSERT_ENABLED == STD_ON) */
        /* Link the buffer to TxBD */
        Eth_BdrTxBdInfo[BdIdx].TxBufIdxInt = BufIdxInt;
        /* Fill up the frame info struct. */
        Eth_BdrTxFillFramInfo( &FramInfo, pBuf ETH_BDRTXBDNOCHECK_PARAM(BdIdx)
                               ETH_BDRTXBDNOCHECK_PARAM(BufLstNo) ETH_BDRTXBDNOCHECK_PARAM(BufIdx)
                             );
        /* Fill up the needed TxBD fields for transmission */
        Eth_MacFpLst[pCtrl->MacFpLstIdx].MacTxBdFillTxFp( CtrlIdx, QueTxBdIdx, BdIdx, &FramInfo);
        /* After TxBD is provided to MAC, set the counter to the next TxBD.
         * Remark: This must be done after the TxBD is provided to MAC otherwise the TxConfirmation
         * handling can become inconsistent!
         */
        Eth_MacFpLst[pCtrl->MacFpLstIdx].MacIncNextTxBdFp(CtrlIdx, QueTxBdIdx);
#if (ETH_BDRTXBDNOCHECK == STD_ON)
        ETH_BDRTX_ASSERTBOUND_SIZE_QUEBDINFO( QueTxBdIdx);
        Eth_BdrTxQueBdInfo[QueTxBdIdx].FreeTxBdNo--;
#endif /* (ETH_BDRTXBDNOCHECK == STD_ON) */
      }
    }
    /* At the end trigger the eth controller to check for transmit */
    Eth_MacFpLst[pCtrl->MacFpLstIdx].MacTrigTxFp( CtrlIdx, QueTxBdIdx);
    /* End of critical section (must be after MacTrigTx for some derivatives). */
    Ret = E_OK;
  }
  ETH_EXIT_EXCLUSIVE_AREA_TX();
#if (ETH_BUFFER_LIST_SUPPORT == STD_ON)
  if( Ret != E_OK)
  {
    /* DET must be called outside the critical function. Release the buffer. */
    ETH_DET_REPORT_ERROR( ETH_TRANSMIT_SVCID, ETH_E_FRAMES_LOST);
    Eth_BdrTxNoFreeTxBd( CtrlIdx, QueTxBufIdx, BufIdxInt, ErrForcFree);
  }
#else /* (ETH_BUFFER_LIST_SUPPORT == STD_ON) */
  TS_PARAM_UNUSED(ErrForcFree);
#endif /* (ETH_BUFFER_LIST_SUPPORT == STD_ON) */

  DBG_ETH_BDRTXLNKBDTX_EXIT(Ret,CtrlIdx,QueTxBufIdx,BufIdxInt,pBuf,ErrForcFree);
  return Ret;
}
/* Deviation MISRAC2012-2 <+6> */

static FUNC( void, ETH_CODE) Eth_BdrTxFillFramInfoCommon
(
  CONSTP2VAR(Eth_BdrTxFramInfoType, AUTOMATIC, ETH_APPL_DATA) pFramInfo,
  const uint8 CtrlIdx,
  const Eth_BdrBufTxFlagType BufFlag
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);

  if( (BufFlag & ETH_BDR_BUFTX_CONF) != 0U )
  {
    pFramInfo->BufTxTyp |= ETH_MAC_FBUFTX_CONF;
    if (pCtrl->CtrlEnableTxInterrupt == TRUE)
    {
      /* In case of tx confirmation request tx irq. */
      pFramInfo->BufTxTyp |= ETH_MAC_FBUFTX_IRQ;
    }
  }
#if (STD_ON == ETH_GLOBAL_TIME_SUPPORT)
  if( ETH_BDR_BUFTX_EGRESS == (BufFlag & ETH_BDR_BUFTX_EGRESS) )
  {
    pFramInfo->BufTxTyp |= ETH_MAC_FBUFTX_EGRESS_TS;
  }
#endif /* (ETH_VIRT_ROLE == ETH_VIRT_ROLE_ETH_VSWT) */
  return;
}
#if (ETH_BDRTXBDNOCHECK == STD_ON)
static FUNC( uint8, ETH_CODE) Eth_BdrTxBufValid
(
  CONSTP2VAR(Eth_BdrTxFramInfoType, AUTOMATIC, ETH_APPL_DATA) pFramInfo
)
{
  const uint8 QueTxBufIdx = pFramInfo->QueTxBufIdx;
  CONSTP2CONST(Eth_QueTxBufCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBuf =
                                                    ETH_CFG_GET_PTR_TO_QUETXBUFCFG(QueTxBufIdx);
  const uint8 QueTxBdIdx = pQueTxBuf->QueTxBdIdx;
#if (ETH_BUFFER_LIST_SUPPORT == STD_ON)
  const Eth_MacBufIdxType BufIdxInt = pFramInfo->BufIdxInt;
  CONSTP2CONST(Eth_BufListType, AUTOMATIC, ETH_APPL_DATA) pBufLst =
                                                            Eth_BdrBufInfoTx[BufIdxInt].pBufLst;
  uint8 BufLstNo = Eth_BdrBufInfoTx[BufIdxInt].BufLstNo;

  /* If no buffer list is used, set number of buffer to 1. */
  if(NULL_PTR == pBufLst)
  {
    BufLstNo = 1U;
  }
  else
  {
    /* For buffer list: Remove the last empty buffers. Remark: Loop can never run over first buffer
     * because before a frame len check > 0 was already done, thus no additional exit necessary.
     */
    while( pBufLst[BufLstNo - 1U].LenByte == 0U)
    {
      BufLstNo--;
    }
  }
#else /* (ETH_BUFFER_LIST_SUPPORT == STD_ON) */
  uint8 BufLstNo = 1U;
#endif /* (ETH_BUFFER_LIST_SUPPORT == STD_ON) */

  ETH_BDRTX_ASSERTBOUND_SIZE_QUEBDINFO( QueTxBdIdx);
  if(((uint16)BufLstNo + (uint16)ETH_TX_BD_OVERHEAD_NO) > Eth_BdrTxQueBdInfo[QueTxBdIdx].FreeTxBdNo)
  {
    /* No enough free tx buffer descriptors. Arise DET and do not transmit frame. */
    BufLstNo = 0U;
  }
  return BufLstNo;
}
#endif /* (ETH_BDRTXBDNOCHECK == STD_ON) */

/* Deviation MISRAC2012-1 <START> */
static FUNC( void, ETH_CODE) Eth_BdrTxFillFramInfo
(
  CONSTP2VAR(Eth_BdrTxFramInfoType, AUTOMATIC, ETH_APPL_DATA) pFramInfo,
  CONSTP2VAR(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) pBuf
  ETH_BDRTXBDNOCHECK_PARAM_DEF( const uint16, BdIdx)
  ETH_BDRTXBDNOCHECK_PARAM_DEF( const uint8, BufLstNo)
  ETH_BDRTXBDNOCHECK_PARAM_DEF( const uint8, BufIdx)
)
/* Deviation MISRAC2012-1 <STOP> */
{
  const Eth_MacBufIdxType BufIdxInt = pFramInfo->BufIdxInt;
#if (ETH_BUFFER_LIST_SUPPORT == STD_ON)
  CONSTP2CONST(Eth_BufListType, AUTOMATIC, ETH_APPL_DATA) pBufLst =
                                                            Eth_BdrBufInfoTx[BufIdxInt].pBufLst;
#endif /* (ETH_BUFFER_LIST_SUPPORT == STD_ON) */
#if (ETH_BDRTXBDNOCHECK == STD_ON)
  uint8 FirstBufIdx = 0U;

  /* Write of buffer count (starting with number of buffers till 0 for last buffer). */
  Eth_BdrTxBdInfo[BdIdx].RevMultBufCnt = BufLstNo - BufIdx - 1U;

  if( BufLstNo > 1U)
  {
    /* Multi buffer frame. */
    if( BufIdx == FirstBufIdx)
    {
      pFramInfo->BufTxTyp = ETH_MAC_BUFTXTYP_CLR(pFramInfo->BufTxTyp) | ETH_MAC_FBUFTX_FSTART;
    }
    else if( (BufIdx + 1U) == BufLstNo)
    {
      pFramInfo->BufTxTyp = ETH_MAC_BUFTXTYP_CLR(pFramInfo->BufTxTyp) | ETH_MAC_FBUFTX_FEND;
    }
    else
    {
      pFramInfo->BufTxTyp = ETH_MAC_BUFTXTYP_CLR(pFramInfo->BufTxTyp) | ETH_MAC_FBUFTX_FMID;
    }
  }
#endif /* (ETH_BDRTXBDNOCHECK == STD_ON) */
#if (ETH_BUFFER_LIST_SUPPORT == STD_ON)
  /* Fill up the needed TxBD fields for transmission */
  if( pBufLst != NULL_PTR)
  {
    /* Frame for transmit is a buffer list frame: */
    pFramInfo->BufLen = pBufLst[BufIdx - FirstBufIdx].LenByte;
    pFramInfo->pBuf = pBufLst[BufIdx - FirstBufIdx].BufPtr;
  }
  else
#endif /* (ETH_BUFFER_LIST_SUPPORT == STD_ON) */
  {
     /* Frame for transmit is a usual Tx buffer frame. */
    pFramInfo->BufLen = Eth_BdrBufInfoTx[BufIdxInt].FrameLen;
    pFramInfo->pBuf = pBuf;
  }
  return;
}

static FUNC(void, ETH_CODE) Eth_BdrTxUnlinkBdInfo
(
  const uint8 CtrlIdx,
  const uint8 QueTxBdIdx,
  const Eth_MacBufIdxType BufIdxInt,
  const uint16 BdIdx
)
{
  TS_PARAM_UNUSED(CtrlIdx);
  TS_PARAM_UNUSED(BufIdxInt);

  DBG_ETH_BDRTXUNLINKBDINFO_ENTRY(CtrlIdx,QueTxBdIdx,BufIdxInt,BdIdx);

  ETH_BDRTX_ASSERTBOUND_SIZE_BDINFO( BdIdx);
  /* Unlink the buffer descriptor info. */
  Eth_BdrTxBdInfo[BdIdx].TxBufIdxInt = ETH_MAC_BUF_IDX_TX_NONE;
#if (ETH_BDRTXBDNOCHECK == STD_ON)
  Eth_BdrTxBdInfo[BdIdx].RevMultBufCnt = 0U;
  ETH_BDRTX_ASSERTBOUND_SIZE_QUEBDINFO( QueTxBdIdx);
  /* Increment of free buffer descriptor count. */
  Eth_BdrTxQueBdInfo[QueTxBdIdx].FreeTxBdNo++;
#else /* (ETH_BDRTXBDNOCHECK == STD_ON) */
  TS_PARAM_UNUSED(QueTxBdIdx);
#endif /* (ETH_BDRTXBDNOCHECK == STD_ON) */

  DBG_ETH_BDRTXUNLINKBDINFO_EXIT(CtrlIdx,QueTxBdIdx,BufIdxInt,BdIdx);

  return;
}
/* Deviation MISRAC2012-2 <+5> */
static FUNC(void, ETH_CODE) Eth_BdrTxUnlinkBufInfo
(
  const uint8 CtrlIdx,
  const Eth_MacBufIdxType BufIdxInt,
  const uint16 BdIdx
)
{
  TS_PARAM_UNUSED(CtrlIdx);
  TS_PARAM_UNUSED(BdIdx);

  DBG_ETH_BDRTXUNLINKBUFINFO_ENTRY(CtrlIdx,BufIdxInt,BdIdx);
  ETH_BDRTX_ASSERTBOUND_SIZE_BUFINFOTX( BufIdxInt);

  /* Unlink the buffer info: Clear the link flag of the buffer state */
  TS_AtomicAssign8( Eth_BdrBufInfoTx[BufIdxInt].Flag,
                   (Eth_BdrBufInfoTx[BufIdxInt].Flag & (Eth_BdrBufTxFlagType)(~ETH_BDR_BUFTX_LINK))
                   );

  DBG_ETH_BDRTXUNLINKBUFINFO_EXIT(CtrlIdx,BufIdxInt,BdIdx);

  return;
}

static FUNC(void, ETH_CODE) Eth_BdrTxBdUnlinkCheckRel
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx,
  uint16 TxBdIdx
)
{
  const Eth_MacBufIdxType TxBufIdxInt = Eth_BdrTxBdInfo[TxBdIdx].TxBufIdxInt;
  Eth_BdrBufTxFlagType BufTxFlag;

  DBG_ETH_BDRTXBDUNLINKCHECKREL_ENTRY(CtrlIdx,QueTxBdIdx,TxBdIdx);

  ETH_BDRTX_ASSERTBOUND_SIZE_BDINFO( TxBdIdx);
  ETH_BDRTX_ASSERTBOUND_SIZE_BUFINFOTX( TxBufIdxInt);
  TS_AtomicAssign8( BufTxFlag, Eth_BdrBufInfoTx[TxBufIdxInt].Flag);
  /* TxBD is still linked, can be unlinked from buffer */
#if (STD_ON == ETH_GLOBAL_TIME_SUPPORT)
  /* Store needed 1588 time stamp before unlink if requested */
  if( (BufTxFlag & ETH_BDR_BUFTX_EGRESS) != 0U )
  {
    /* For BufList frames no egress timestamp can be requested, thus for all other fames only
     * one TxBD is used. Therefore no check that this is the last TxBD is needed.
     */
    CONSTP2CONST(Eth_CtrlType,AUTOMATIC,ETH_APPL_CONST) pCtrl=ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);

    Eth_MacFpLst[pCtrl->MacFpLstIdx].MacTxTimeStampSaveFp
                                                  ( CtrlIdx, QueTxBdIdx, TxBdIdx, TxBufIdxInt);
  }
#endif /* (STD_ON == ETH_GLOBAL_TIME_SUPPORT) */
#if (ETH_BDRTXBDNOCHECK == STD_ON)
  /* Only when the last buffer descriptor is unlinked the buffer info is unlinked too. */
  if( 0U == Eth_BdrTxBdInfo[TxBdIdx].RevMultBufCnt)
#endif /* (ETH_BDRTXBDNOCHECK == STD_ON) */
  {
    /* Unlink the buf info (buffer stays linked) */
    Eth_BdrTxUnlinkBufInfo( CtrlIdx, TxBufIdxInt, TxBdIdx);

    /* still check if the buffer can be free too (that means no TxConf is needed) */
    if( (BufTxFlag & ETH_BDR_BUFTX_CONF) == 0U )
    {
      /* Free the used buffer. */
      Eth_BdrTxBufFree( CtrlIdx, TxBufIdxInt );
    }
    else
    {
      /* set indication, that buffer was transmitted (use origin Flag because it is modified
       * already (BufTxFlag is not correct anymore).
       */
      TS_AtomicAssign8( Eth_BdrBufInfoTx[TxBufIdxInt].Flag,
                        (Eth_BdrBufInfoTx[TxBufIdxInt].Flag | ETH_BDR_BUFTX_CTRL_TRANS)
                      );
      /* buffer still need TxConirmatin handling, add into queue */
      Eth_BdrBufTxConfPendQuAdd( CtrlIdx, QueTxBdIdx, TxBufIdxInt);
    }
  }
  /* Unlink the tx buf desc info. */
  Eth_BdrTxUnlinkBdInfo( CtrlIdx, QueTxBdIdx, TxBufIdxInt, TxBdIdx);

  DBG_ETH_BDRTXBDUNLINKCHECKREL_EXIT(CtrlIdx,QueTxBdIdx,TxBdIdx);
  return;
}

static FUNC(void, ETH_CODE) Eth_BdrTxBufFree
(
  const uint8 CtrlIdx,
  const Eth_MacBufIdxType BufTxIdxInt
)
{
  const uint16 MemId = Eth_BdrBufInfoTx[BufTxIdxInt].MemId;
  const uint8 QueTxBufIdx = Eth_BdrBufInfoTx[BufTxIdxInt].QueTxBufIdx;

  DBG_ETH_BDRTXBUFFREE_ENTRY(CtrlIdx,BufTxIdxInt);

  ETH_BDRTX_ASSERTBOUND_SIZE_BUFINFOTX( BufTxIdxInt);
#if (ETH_SUPPORT_RETRANSMIT == STD_ON)
  if( ETH_BDRTX_MEMID_NONE == MemId)
  {
    ; /* No buffer need to be released (because it is re-used for re-transmission. */
  }
#if (ETH_BDRRX_RETRANS == STD_ON)
  else if( ETH_BDRTX_MEMID_RTBUFRX == MemId)
  {
    /* The used transmit buffer was a rx buffer (re-transmission was done), free it. */
    Eth_FrameBufRxBufRelease( Eth_BdrBufInfoTx[BufTxIdxInt].RtCtrlIdx,
                              Eth_BdrBufInfoTx[BufTxIdxInt].RtQueIdx,
                              Eth_BdrBufInfoTx[BufTxIdxInt].RtBufIdx
                             );
  }
#endif /* (ETH_BDRRX_RETRANS == STD_ON) */
  else if( ETH_BDRTX_MEMID_RTMEMID == MemId)
  {
    /* The used transmit buffer was a memory chunk, free it. */
    Eth_BdrMemTxFree( Eth_BdrBufInfoTx[BufTxIdxInt].RtCtrlIdx,
                      Eth_BdrBufInfoTx[BufTxIdxInt].RtQueIdx,
                      Eth_BdrBufInfoTx[BufTxIdxInt].RtBufIdx
                    );
  }
  else
#endif /* (ETH_SUPPORT_RETRANSMIT == STD_ON) */
#if (ETH_BUFFER_LIST_SUPPORT == STD_ON)
  if( NULL_PTR != Eth_BdrBufInfoTx[BufTxIdxInt].pBufLst)
  {
    /* The transmitted buffer was a buffer list, thus no buffer need to be freed. */
  }
  else
#endif /* (ETH_BUFFER_LIST_SUPPORT == STD_ON) */
  {
    /* The used transmit buffer was a memory chunk, free it. */
    Eth_BdrMemTxFree( CtrlIdx, Eth_BdrBufInfoTx[BufTxIdxInt].QueTxBufIdx, MemId );
  }
  /* Reset the buffer state to free buffer */
  TS_AtomicAssign8( Eth_BdrBufInfoTx[BufTxIdxInt].Flag, 0U);
  /* Add the buffer at begin of free buf list (last task in the function). */
  Eth_BdrBufInfoTx[BufTxIdxInt].NxtFreeBufIdx = Eth_BdrTxNxtFreeBufIdx[QueTxBufIdx];
  Eth_BdrTxNxtFreeBufIdx[QueTxBufIdx] = BufTxIdxInt;
  ETH_BDRTX_ASSERTBOUND_SIZE_NXTFREEBUFIDX( QueTxBufIdx);

  DBG_ETH_BDRTXBUFFREE_EXIT(CtrlIdx,BufTxIdxInt);

  return;
}

#if (ETH_DEV_ERROR_DETECT == STD_ON)
#if (ETH_SUPPORT_RETRANSMIT == STD_ON)
static FUNC( boolean, ETH_CODE) Eth_BdrTxRetxCheckTxBuf
(
  const uint16 BufIdxIntOrig
)
{
  Eth_BdrBufTxFlagType BufTxFlag;
  boolean BufOk = FALSE;

  DBG_ETH_BDRTXRETXCHECKTXBUF_ENTRY(BufIdxIntOrig);

  ETH_BDRTX_ASSERTBOUND_SIZE_BUFINFOTX( BufIdxIntOrig);
  TS_AtomicAssign8( BufTxFlag, Eth_BdrBufInfoTx[BufIdxIntOrig].Flag);

  if( (BufTxFlag & ETH_BDR_BUFTX_LINK) != 0U)
  {
    /* The LINK flag indicates that the API Eth_Retransmit was already called inside this
     * EthIf_TxConfirmation call. Return with an error.
     */
    ETH_DET_REPORT_ERROR( ETH_RETRANSMIT_SVCID, ETH_E_INV_PARAM);
  }
  else if( (BufTxFlag & (ETH_BDR_BUFTX_CTRL_TRANS | ETH_BDR_BUFTX_CONF) )
                     != (ETH_BDR_BUFTX_CTRL_TRANS | ETH_BDR_BUFTX_CONF)
         )
  {
    /* The provided buffer is in wrong state. */
    ETH_DET_REPORT_ERROR( ETH_RETRANSMIT_SVCID, ETH_E_INV_PARAM);
  }
  else
  {
#if (ETH_BUFFER_LIST_SUPPORT == STD_ON)
    P2CONST(Eth_BufListType, AUTOMATIC, ETH_APPL_DATA) pBufLst;

    /* Assumption: Pointer can use this macro. */
    TS_AtomicAssign32( pBufLst, Eth_BdrBufInfoTx[BufIdxIntOrig].pBufLst);

    if( pBufLst != NULL_PTR )
    {
      /* Retransmit for a buffer list is not allowed. */
      ETH_DET_REPORT_ERROR( ETH_RETRANSMIT_SVCID, ETH_E_INV_PARAM);
    }
    else
#endif /* (ETH_BUFFER_LIST_SUPPORT == STD_ON) */
    {
      BufOk = TRUE;
    }
  }

  DBG_ETH_BDRTXRETXCHECKTXBUF_EXIT(BufOk,BufIdxIntOrig);

  return BufOk;
}
#endif /* (ETH_SUPPORT_RETRANSMIT == STD_ON) */
#endif /* (ETH_DEV_ERROR_DETECT == STD_ON) */

/* Deviation MISRAC2012-2 <+7> */
static FUNC(void, ETH_CODE) Eth_BdrTxNoFreeTxBd
(
  const uint8 CtrlIdx,
  const uint8 QueTxBufIdx,
  const Eth_MacBufIdxType TxBufIdxInt,
  const boolean ForcFree
)
{
#if (ETH_QOS_SUPPORT == STD_ON)
  Eth_BdrBufTxFlagType BufTxFlag;

  DBG_ETH_BDRTXNOFREETXBD_ENTRY(CtrlIdx,QueTxBufIdx,TxBufIdxInt,ForcFree);

  ETH_BDRTX_ASSERTBOUND_SIZE_BUFINFOTX( TxBufIdxInt);
  /* Set an error indication for this tx buffer (no transmission was done. */
  TS_AtomicAssign8( BufTxFlag, Eth_BdrBufInfoTx[TxBufIdxInt].Flag);

  if( ((BufTxFlag & ETH_BDR_BUFTX_CONF) != 0U) && (ForcFree == FALSE) )
  {
    CONSTP2CONST(Eth_QueTxBufCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBuf =
                                                      ETH_CFG_GET_PTR_TO_QUETXBUFCFG(QueTxBufIdx);
    const uint8 QueTxBdIdx = pQueTxBuf->QueTxBdIdx;
    /* This case happens when
     * - Transmission of frame is done by TxDispatcher (QoS)
     * - TxConfirmation is requested
     * An error indication is set and we continue with TxConfirmation handling.
     */
    BufTxFlag |= ETH_BDR_BUFTX_ERR | ETH_BDR_BUFTX_CTRL_TRANS;
    TS_AtomicAssign8( Eth_BdrBufInfoTx[TxBufIdxInt].Flag, BufTxFlag);

    ETH_ENTER_EXCLUSIVE_AREA_TX();
    /* Buffer still need TxConirmatin handling, add into queue. */
    Eth_BdrBufTxConfPendQuAdd( CtrlIdx, QueTxBdIdx, TxBufIdxInt);
    ETH_EXIT_EXCLUSIVE_AREA_TX();
  }
  else
#else /* (ETH_QOS_SUPPORT == STD_ON) */
  TS_PARAM_UNUSED(ForcFree);
  TS_PARAM_UNUSED(QueTxBufIdx);

  DBG_ETH_BDRTXNOFREETXBD_ENTRY(CtrlIdx,QueTxBufIdx,TxBufIdxInt,ForcFree);

#endif /* (ETH_QOS_SUPPORT == STD_ON) */
  {
    ETH_ENTER_EXCLUSIVE_AREA_TX();
    /* In case there is no TxConformation requested or an error can be returned (ForcFree == TRUE)
     * the buffer is freed. Eth_BdrTxBufFree() must be always called inside a critical section.
     */
    Eth_BdrTxBufFree( CtrlIdx, TxBufIdxInt );
    ETH_EXIT_EXCLUSIVE_AREA_TX();
  }
  DBG_ETH_BDRTXNOFREETXBD_EXIT(CtrlIdx,QueTxBufIdx,TxBufIdxInt,ForcFree);
  return;
}

/* Deviation MISRAC2012-2 <+4> */
static FUNC(void, ETH_CODE) Eth_BdrMemTxInit
(
  uint8 CtrlIdx,
  uint8 QueTxBufIdx
)
{
  /* get pointer to associated eth controller object */
  P2CONST(Eth_QueTxBufCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBuf =
                                                    ETH_CFG_GET_PTR_TO_QUETXBUFCFG(QueTxBufIdx);
  /* Get the start index (first idx) and end index (last idx + 1) of the memory chunk
   * Remark: The start index and end index is the same as for the Tx buffers.
   */
  const uint16 MemIdxStart = pQueTxBuf->OffsetBufTxIdx;
  const uint16 MemIdxEnd = MemIdxStart + pQueTxBuf->TxBufTotal;
  uint16 Idx;

  TS_PARAM_UNUSED( CtrlIdx );
  for( Idx = MemIdxStart; Idx < MemIdxEnd; Idx++ )
  {
    /* Set the id for this memory chunk to None */
    Eth_BdrMemTxId[Idx] = ETH_BDRTX_MEMID_NONE;
    ETH_BDRTX_ASSERTBOUND_SIZE_BDRMEMTXID( Idx);
  }
  /* start with the first memory chunk */
  Eth_BdrMemTxNxt[QueTxBufIdx] = MemIdxStart;
  ETH_BDRTX_ASSERTBOUND_SIZE_BDRMEMTXNXT( QueTxBufIdx);
}

/* Deviation MISRAC2012-1 <START> */
static FUNC(Std_ReturnType, ETH_CODE) Eth_BdrMemTxRequest
(
  uint8 CtrlIdx,
  uint8 QueTxBufIdx,
  P2VAR(uint16, AUTOMATIC, ETH_APPL_DATA) MemIdPtr,
  P2VAR(P2VAR(Eth_DataType, TYPEDEF, ETH_APPL_DATA), AUTOMATIC, ETH_APPL_DATA) MemPtr,
  P2VAR(uint16, AUTOMATIC, ETH_APPL_DATA) LenBytePtr
)
/* Deviation MISRAC2012-1 <STOP> */
{
  P2CONST(Eth_QueTxBufCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBuf =
                                                    ETH_CFG_GET_PTR_TO_QUETXBUFCFG(QueTxBufIdx);
  /* This function is called inside a critical section thus no own critical section is needed */
  /* Get the start index (first idx) and end index (last idx + 1) of the memory chunk */
  const uint16 MemNo = pQueTxBuf->TxBufTotal;
  /* calculate the number of needed memory chunks */
  const uint16 MemSize = pQueTxBuf->CtrlTxBufLenByte;
  const uint16 NeedMem = (uint16)((((*LenBytePtr) + MemSize) - 1U) / MemSize);
  Std_ReturnType Ret = E_NOT_OK;
  uint16 MemId = 0U;  /* init with dummy value to avoid compiler warning */
  uint16 SearchIdx;
  uint16 LoopCnt;
  uint16 FoundMem = 0U;

  DBG_ETH_BDRMEMTXREQUEST_ENTRY(CtrlIdx,QueTxBufIdx,MemIdPtr,MemPtr,LenBytePtr);

  /* calculate the max needed loop count: (number of memory chunks + neededMemChunk - 1)
   * This insures that all possible chunks are checked
   */
  LoopCnt = (((uint16)MemNo + (uint16)NeedMem) - 1U);

  ETH_BDRTX_ASSERTBOUND_SIZE_BDRMEMTXNXT( QueTxBufIdx);
  SearchIdx = Eth_BdrMemTxNxt[QueTxBufIdx];
  while( (LoopCnt > 0U) && (FoundMem < NeedMem) )
  {
    if( SearchIdx == pQueTxBuf->OffsetBufTxIdx)
    {
      /* possible reset of already found memory chunks since there is a mem chunk wrap */
      FoundMem = 0U;
    }
    ETH_BDRTX_ASSERTBOUND_SIZE_BDRMEMTXID( SearchIdx);
    /* check if the memory chunk is free */
    if( ETH_BDRTX_MEMID_NONE == Eth_BdrMemTxId[SearchIdx])
    {
      /* check if this is the first free memory chunk */
      if( 0U == FoundMem )
      {
        /* save the current MemId */
        MemId = SearchIdx;
      }
      FoundMem++;
    }
    else
    {
      /* possible reset of already found memory chunks since there is a used memory chunk */
      FoundMem = 0U;
    }
    /* check next memory chunk */
    ETH_BDR_MEM_TX_IDX_INC( pQueTxBuf, SearchIdx );
    LoopCnt--;
  }
  if( FoundMem == NeedMem )
  {
    uint16 Idx;
    uint16 MemIdxLast = (MemId + FoundMem) - 1U;
    /* the requested memory chunks were found: Reserve them */
    for( Idx = MemId; Idx <= MemIdxLast; Idx++)
    {
      ETH_BDRTX_ASSERTBOUND_SIZE_BDRMEMTXID( Idx);
      Eth_BdrMemTxId[Idx] = MemId;
    }
    *MemIdPtr = MemId;
    *LenBytePtr = FoundMem * MemSize;
    *MemPtr = Eth_BdrMemTxGetAddr( CtrlIdx, QueTxBufIdx, MemId );
    /* store the index after the last used memory chunk (used in the next call to start search) */
    Eth_BdrMemTxNxt[QueTxBufIdx] = SearchIdx;
    Ret = E_OK;
  }

  DBG_ETH_BDRMEMTXREQUEST_EXIT(Ret,CtrlIdx,QueTxBufIdx,MemIdPtr,MemPtr,LenBytePtr);
  return Ret;
}

static FUNC_P2VAR(Eth_DataType, AUTOMATIC, ETH_CODE) Eth_BdrMemTxGetAddr
(
  uint8 CtrlIdx,
  uint8 QueTxBufIdx,
  uint16 MemId
)
{
  return Eth_BdrBufTxGetAddr( CtrlIdx, QueTxBufIdx, MemId );
}
/* Deviation MISRAC2012-2 <+5> */
static FUNC(void, ETH_CODE) Eth_BdrMemTxFree
(
  uint8 CtrlIdx,
  uint8 QueTxBufIdx,
  uint16 MemId
)
{
  P2CONST(Eth_QueTxBufCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBuf =
                                                    ETH_CFG_GET_PTR_TO_QUETXBUFCFG(QueTxBufIdx);
  const uint16 MemNo = pQueTxBuf->TxBufTotal;
  const uint16 MemIdxEnd = pQueTxBuf->OffsetBufTxIdx + MemNo;
  uint16 Idx;

  DBG_ETH_BDRMEMTXFREE_ENTRY(CtrlIdx,QueTxBufIdx,MemId);

  TS_PARAM_UNUSED( CtrlIdx );
  /* This function is called inside a critical section thus no own critical section is needed */
  Idx = MemId;
  ETH_BDRTX_ASSERTBOUND_SIZE_BDRMEMTXID( Idx);
  while( (Idx < MemIdxEnd) && (Eth_BdrMemTxId[Idx] == MemId) )
  {
    ETH_BDRTX_ASSERTBOUND_SIZE_BDRMEMTXID( Idx);
    /* reset the id for this memory chunk to free it */
    Eth_BdrMemTxId[Idx] = ETH_BDRTX_MEMID_NONE;
    Idx++;
  }

  DBG_ETH_BDRMEMTXFREE_EXIT(CtrlIdx,QueTxBufIdx,MemId);

  return;
}
/* Deviation MISRAC2012-2 <+4> */
static FUNC(boolean, ETH_CODE) Eth_BdrBufTxConfPendQuEmpty
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx
)
{
  boolean Ret = FALSE;

  TS_PARAM_UNUSED( CtrlIdx );

  DBG_ETH_BDRBUFTXCONFPENDQUEMPTY_ENTRY(CtrlIdx,QueTxBdIdx);

  ETH_BDRTX_ASSERTBOUND_SIZE_QUEBDINFO( QueTxBdIdx);

  if((Eth_BdrTxQueBdInfo[QueTxBdIdx].ConfPendHead == Eth_BdrTxQueBdInfo[QueTxBdIdx].ConfPendTail)&&
      (! Eth_BdrTxQueBdInfo[QueTxBdIdx].ConfPendFull)
    )
  {
    Ret = TRUE;
  }

  DBG_ETH_BDRBUFTXCONFPENDQUEMPTY_EXIT(CtrlIdx,QueTxBdIdx);

  return Ret;
}
/* Deviation MISRAC2012-2 <+5> */
static FUNC(void, ETH_CODE) Eth_BdrBufTxConfPendQuAdd
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx,
  Eth_MacBufIdxType BufIdxInt
)
{
  P2CONST(Eth_QueTxBdCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBd =
                                                        ETH_CFG_GET_PTR_TO_QUETXBDCFG(QueTxBdIdx);
  /* This function is called inside a critical section thus no own critical section is needed. */
  /* No check of full queue is required, because the queue size is equal to the number of buffers.
   * That means as long as there is a free buffer there must be also a free queue element.
   */
  uint16 Head = Eth_BdrTxQueBdInfo[QueTxBdIdx].ConfPendHead;

  DBG_ETH_BDRBUFTXCONFPENDQUADD_ENTRY(CtrlIdx,QueTxBdIdx,BufIdxInt);

  TS_PARAM_UNUSED( CtrlIdx );
  ETH_BDRTX_ASSERTBOUND_SIZE_QUEBDINFO( QueTxBdIdx);
  /* increment head idx and store buf idx */
  ETH_MAC_BDTX_IDX_INC( pQueTxBd, Head );
  Eth_BdrTxQueBdInfo[QueTxBdIdx].ConfPendHead = Head;

  ETH_BDRTX_ASSERTBOUND_SIZE_BDRBUFTXCONFPEND( Head);
  Eth_BdrBufTxConfPend[Head] = BufIdxInt;
  /* The queue can never be full because additional Tx buffer descriptors are used for this
   * derivate.
   */
  ETH_POSTCONDITION_ASSERT(Head != Eth_BdrTxQueBdInfo[QueTxBdIdx].ConfPendTail,ETH_INTERNAL_SVCID);

  DBG_ETH_BDRBUFTXCONFPENDQUADD_EXIT(CtrlIdx,QueTxBdIdx,BufIdxInt);

  return;
}

static FUNC(Eth_MacBufIdxType, ETH_CODE) Eth_BdrBufTxConfPendQuNxt
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx
)
{
  P2CONST(Eth_QueTxBdCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBd =
                                                        ETH_CFG_GET_PTR_TO_QUETXBDCFG(QueTxBdIdx);
  Eth_MacBufIdxType BufIdxInt = ETH_MAC_BUF_IDX_TX_NONE;

  DBG_ETH_BDRBUFTXCONFPENDQUNXT_ENTRY(CtrlIdx,QueTxBdIdx);

  ETH_BDRTX_ASSERTBOUND_SIZE_QUEBDINFO( QueTxBdIdx);
  /* This function is called inside a critical section thus no own critical section is needed. */
  if( ! Eth_BdrBufTxConfPendQuEmpty(CtrlIdx, QueTxBdIdx) )
  {
    uint16 Tail = Eth_BdrTxQueBdInfo[QueTxBdIdx].ConfPendTail;

    ETH_POSTCONDITION_ASSERT(Eth_BdrTxQueBdInfo[QueTxBdIdx].ConfPendHead!=Tail,ETH_INTERNAL_SVCID);
    ETH_MAC_BDTX_IDX_INC( pQueTxBd, Tail );
    Eth_BdrTxQueBdInfo[QueTxBdIdx].ConfPendTail = Tail;
    /* retrieve the next BufIdxInt */
    BufIdxInt = Eth_BdrBufTxConfPend[Tail];
    ETH_BDRTX_ASSERTBOUND_SIZE_BDRBUFTXCONFPEND( Tail);
  }

  DBG_ETH_BDRBUFTXCONFPENDQUNXT_EXIT(CtrlIdx,QueTxBdIdx);

  return BufIdxInt;
}

#define ETH_STOP_SEC_CODE
#include <Eth_MemMap.h>

/*==================[end of file]===========================================*/

