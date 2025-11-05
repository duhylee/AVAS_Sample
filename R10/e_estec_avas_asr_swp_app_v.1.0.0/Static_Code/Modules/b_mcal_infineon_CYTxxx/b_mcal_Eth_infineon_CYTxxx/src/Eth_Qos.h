#ifndef ETH_QOS_H
#define ETH_QOS_H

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
#include <Eth_Frame.h>         /* Eth internal defines */

/*==================[macros]================================================*/
/** \brief Invalid tx bd queue stream idx  */
#define ETH_QOS_QUETXBD_IDX_NONE  255U
/** \brief highest priority  */
#define ETH_QOS_PRIO_HIGH  7U

/*==================[macro checks]==========================================*/

/*==================[type definitions]======================================*/

/** \brief Struct for stream tree info. */
typedef struct
{
  uint32 CycleSeqNxt; /* Contains the cycle sequence where a frame for tx is checked again. */
  uint16 StmIdxNxt; /* Index of the next stream which will be handled in next call. */
} Eth_QosStrmTreeInfoType;

/*==================[external function declarations]========================*/
#define ETH_START_SEC_CODE
#include <Eth_MemMap.h>

/** \brief Initialize of the QoS unit
*
* This function initializes the QoS unit.
*/
extern FUNC(void, ETH_CODE) Eth_QosInit
(
  void
);

/** \brief Initialize of the priority Rx buffer descriptors
*
* This function initializes the priority Rx buffer descriptors.
*
* \param[in] CtrlIdx - Controller index.
*/
extern FUNC(void, ETH_CODE) Eth_QosInitPrioBdRx
(
  uint8 CtrlIdx
);

/** \brief Initialize of the priority Tx buffer descriptors
*
* This function initializes the priority Tx buffer descriptors.
*
* \param[in] CtrlIdx - Controller index.
*/
extern FUNC(void, ETH_CODE) Eth_QosInitPrioBdTx
(
  uint8 CtrlIdx
);

/** \brief QoS initialization priority buffer Tx queue info
*
* This function initializes the queue info struct of the priority Tx buffer queue.
*
* \param[in] CtrlIdx Controller index.
* \param[in] QueTxBufIdx Tx buffer queue index
*/
extern FUNC(void, ETH_CODE) Eth_QosInitPrioBufTxQueInfo
(
  const uint8 CtrlIdx,
  const uint8 QueTxBufIdx
);

/** \brief Get queue Tx buffer index by priority
*
* This function returns the queue tx buffer index (is equal with control stream index) for the
* provided priority of the provided eth controller.
*
* \param[in] CtrlIdx - Controller index.
* \param[in] Priority - Priority (includes bit 0..2: Priority of the frame,
*                       bit 3..7 Control stream id)
* \retval Queue Tx buffer index
* \retval ETH_QOS_QUETXBD_IDX_NONE in case no queue tx buffer index is assigned for this priority
*/
extern FUNC(uint8, ETH_CODE) Eth_QosGetQueTxBufIdxByPrio
(
  uint8 CtrlIdx,
  uint8 Priority
);

/** \brief Add Tx buffer to Tx queue
*
* This function adds the provided Tx buffer to the provided Tx queue.
*
* \param[in] CtrlIdx - Controller index.
* \param[in] QueTxBufIdx - Tx buffer queue index.
* \param[in] BufIdxInt - Tx buffer index internal.
*/
extern FUNC(void, ETH_CODE) Eth_QosTxQueAdd
(
  uint8 CtrlIdx,
  uint8 QueTxBufIdx,
  Eth_MacBufIdxType BufIdxInt
);

/** \brief Query next stream
*
* This function processes the provided stream (either HW stream or AVB stream) in the stream tree.
* It queries the next stream on the next higher level for an outsending frame via round robin
* mechanism. If non of the next higher level streams has a frame for transmission it returns with
* ETH_MAC_BUF_IDX_TX_NONE.
* In case a frame is ready for transmission to corresponding stream is stored so that with the
* next call the next stream is queried for the next transmission.
*
* \param[in] CtrlIdx Controller index.
* \param[in] StrmTreeIdx Stream tree index for this query.
* \param[in] CycleSeqAct Actual cycle sequence from the Tx dispatcher.
* \param[out] pCycleSeqNxt The cycle sequence when the next frame is expected.
* \retval Tx buffer index internal of the next buffer for transmission.
* \retval ETH_MAC_BUF_IDX_TX_NONE - No buffer ready for transmission.
*/
extern FUNC(Eth_MacBufIdxType, ETH_CODE) Eth_QosQueryNxtStrm
(
  uint8 CtrlIdx,
  uint16 StrmTreeIdx,
  uint32 CycleSeqAct,
  P2VAR( uint32, AUTOMATIC, ETH_APPL_DATA) pCycleSeqNxt
);

/** \brief QoS Tx confirmation handling
*
* This function performs the Tx confirmation handling for all priority queues of the provided
* controller.
*
* \param[in] CtrlIdx - Controller index.
*/
extern FUNC(void, ETH_CODE) Eth_QosTxConfirmation
(
  uint8 CtrlIdx
);

#if (ETH_VIRT_ROLE == ETH_VIRT_ROLE_ETH)
extern FUNC(void, ETH_CODE) Eth_QosTxDispatcher
(
  void
);
#endif /* (ETH_VIRT_ROLE == ETH_VIRT_ROLE_ETH) */

#if (ETH_SUPPORT_API == ETH_SUPPORT_API_ASR422)
extern FUNC(void, ETH_CODE) Eth_QosPriorityReceive
(
  uint8 CtrlIdx,
  uint8  Priority,
  boolean FilterPriority,
  P2VAR(Eth_RxStatusType, AUTOMATIC, ETH_APPL_DATA) RxStatusPtr,
  boolean Irq
);
#endif /*(ETH_SUPPORT_API == ETH_SUPPORT_API_ASR422)*/



#define ETH_STOP_SEC_CODE
#include <Eth_MemMap.h>
/*==================[internal function declarations]========================*/

/*==================[external constants]====================================*/

/*==================[internal constants]====================================*/

/*==================[external data]=========================================*/
#if (ETH_QOS_SUPPORT == STD_ON)

#define ETH_START_SEC_VAR_CLEARED_32
#include <Eth_MemMap.h>

/** \brief Variable contains actual cycle sequence */
extern VAR(uint32, ETH_VAR) Eth_QosCtrlCycleSeq;

#if (ETH_QOS_CTRL_STRM_SUPPORT == STD_ON)
/** \brief Variable contains the number of overflow sent bytes of the last TxDispatcher call
 * The index of this is QueTxBd
 */
extern VAR(uint32, ETH_VAR) Eth_QosHwStrmByteSentOF[ETH_EGRESS_HW_QUE_MAX];
#endif /* (ETH_QOS_CTRL_STRM_SUPPORT == STD_ON) */

#define ETH_STOP_SEC_VAR_CLEARED_32
#include <Eth_MemMap.h>

#define ETH_START_SEC_VAR_CLEARED_UNSPECIFIED
#include <Eth_MemMap.h>

/** \brief This variable stores the stream releated infos. The index of this array is the
 * StrmTreeIdx. The size of the array is HwStrmNo + AvbStrmNo + CtrlStrmNo which is
 *    EgressFifoNo - BestEffortFifo + EgressSchedulerNo - BestEffortScheduler.
 * Remark: One additional dummy entry is added to avoid compiler error when ETH_EGRESS_FIFO_MAX is
 * 1 and ETH_QOS_EGRESS_SCHEDL_MAX is 1.
 */
extern VAR(Eth_QosStrmTreeInfoType, ETH_VAR)
                     Eth_QosStrmTreeInfo[ (ETH_EGRESS_FIFO_MAX + ETH_QOS_EGRESS_SCHEDL_MAX) - 1U ];

#define ETH_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include <Eth_MemMap.h>

#endif /* (ETH_QOS_SUPPORT == STD_ON) */
/*==================[internal data]=========================================*/

/*==================[external function definitions]=========================*/

/*==================[internal function definitions]=========================*/

#endif /* ifndef ETH_QOS_H */
/*==================[end of file]===========================================*/

