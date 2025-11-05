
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
 * MISRAC2012-1) Deviated Rule: 17.2 (required)
 *  Functions shall not call themselves, either directly or indirectly.
 *
 *  Reason:
 *  The recusive function call is controlled by the configuration data. This ensures that the
 *  recusive level is limited to three only.
 *
 * MISRAC2012-2) Deviated Rule: 8.9 (advisory)
 *  An object should be defined at block scope if its identifier only appears in a single function.
 *
 *  Reason:
 *  The AUTOSAR memory mapping requires that functions are mapped to SEC_CODE memory sections.
 *  Objects at block scope require a different mapping e.g. to a SEC_VAR section, which leads
 *  to nested memory sections, which is not supported by some compilers.
 */

/*==================[inclusions]============================================*/
#define ETH_NO_CFGCLASSMIX_REQUIRED   /* no PBcfg symbolic ids required */

#include <Eth_Qos.h>           /* Eth quality of service specific functions */
#include <Eth_Int.h>           /* internal module API */
#include <Eth_Mac.h>           /* MAC specific functions */
#include <Eth_BdrInt.h>        /* BDR specific functions */
#include <SchM_Eth.h>          /* critical sections */
#include <Eth_Trace.h>         /* debug and trace macros; must be last */



/*==================[version check]=========================================*/

/*==================[macros]================================================*/
/** \brief Check if it is the last stream tree index */
#define ETH_QOS_LAST_STRMTREE_IDX( pStrmTree, StrmTreeIdx ) \
  (((pStrmTree)->linkStrmOffset + (pStrmTree)->linkStrmNo) == ( (StrmTreeIdx) + 1U))

/** \brief Increment of stream tree idx */
#define ETH_QOS_STRMTREE_IDX_INC( pStrmTree, StrmTreeIdx )  \
  ETH_MAC_IDX_INC( StrmTreeIdx, ETH_QOS_LAST_STRMTREE_IDX((pStrmTree), (StrmTreeIdx)), \
                   (pStrmTree)->linkStrmOffset \
                 )


/** \brief Define function which is used to get the next Tx buf from a ctrl stream. */
#define ETH_QOS_CTRLSTRMQUENXT Eth_QosCtrlStrmQueNxt

/** \brief Define function for retrieving buffer length. */
#define ETH_QOS_GETFRAMELEN Eth_FrameBufGetFrameLen

/** \brief Return if cycle sequence SeqA is less or equal than SeqB. A wrap of the CycleSeqB is
* considered, a wrap of SeqNxtA is ignored (because it means only that a new check is done).
*/
#define ETH_QOS_CYCLSEQ_LE( SeqA, SeqB) ((SeqA <= SeqB) || ((SeqA - SeqB) > (ETH_32BIT_MAX / 2U)))

/*==================[type definitions]======================================*/
/** \brief Struct for ctrl stream queue
* CycleSeqPeriod contains the class A cycle sequence number when the period for this
*   ctrl stream was started
* CycleSeqNxt contains the cycle sequence number when a new check if the buf queues is done for
*   fetch next tx frame.
* ByteSent contains the number of bytes which was sent in the actual period (defined with
*  CycleSeqPeriod)
* Head contains the head index of the queue Eth_QosCtrlStrmQue
*  The head idx always points to the last added queue entry.
* Tail contains the tail index of the queue Eth_QosCtrlStrmQue
*  The tail idx always points to the last processed entry.
* Full contains an indication if the queue Eth_QosCtrlStrmQue is full
*/
typedef struct
{
  uint32 CycleSeqPeriod;
  uint32 CycleSeqNxt;
  uint32 ByteSent;
  uint16 Head;
  uint16 Tail;
  boolean Full;
} Eth_QosCtrlStrmQueInfoType;

/** \brief Function pointer type for tree stream handler */
typedef P2FUNC(Eth_MacBufIdxType, ETH_CODE, Eth_QosStrmTreeFncType )
(
  uint8 CtrlIdx,
  uint16 StrmTreeIdx, /* Index of the stream tree element for this function call */
  uint32 CycleSeqAct, /* Actual class A period sequence counter */
  P2VAR( uint32, AUTOMATIC, ETH_APPL_DATA) pCycleSeqNxt /* Cycle sequence of expected next frame.*/
);
/*==================[external function declarations]========================*/
#if (ETH_QOS_SUPPORT == STD_ON)

/*==================[internal function declarations]========================*/
#define ETH_START_SEC_CODE
#include <Eth_MemMap.h>


#if (ETH_VIRT_ROLE == ETH_VIRT_ROLE_ETH)
/** \brief Control stream queue empty
*
* This function returns if the provided control stream queue for the provided priority is empty.
*
* \param[in] CtrlIdx - Controller index.
* \param[in] QueTxBufIdx - Tx buffer queue index.
* \retval TRUE - The control stream is empty.
* \retval FLASE - The control stream is not empty.
*/
static FUNC(boolean, ETH_CODE) Eth_QosCtrlStrmQueEmpty
(
  uint8 CtrlIdx,
  uint8 QueTxBufIdx
);
#endif /* (ETH_VIRT_ROLE == ETH_VIRT_ROLE_ETH) */

/** \brief Control stream queue add buffer
*
* This function adds the provided buffer to the the provided control stream queue for the
* provided controller.
*
* \param[in] CtrlIdx - Controller index.
* \param[in] QueTxBufIdx - Tx buffer queue idx.
* \param[in] BufIdxInt - Tx buffer index internal.
*/
static FUNC(void, ETH_CODE) Eth_QosCtrlStrmQueAdd
(
  uint8 CtrlIdx,
  uint8 QueTxBufIdx,
  Eth_MacBufIdxType BufIdxInt
);

/** \brief Query next frame
*
* This function processes the provided control stream in the stream tree. It checks the tx buffer
* queue of the linked control stream if a frame is available and is allowed for transmission (tspec
* limits are not reached already for this control stream). In this case the next frame is retrieved
* from the tx buffer queue and returned.
*
* \param[in] CtrlIdx Controller index.
* \param[in] StrmTreeIdx Stream tree index for this query.
* \param[in] CycleSeqAct Actual cycle sequence from the Tx dispatcher.
* \param[out] pCycleSeqNxt The cycle sequence when the next frame is expected.
* \retval Tx buffer index internal of the next buffer for transmission.
* \retval ETH_MAC_BUF_IDX_TX_NONE - No buffer ready for transmission.
*/
static FUNC(Eth_MacBufIdxType, ETH_CODE) Eth_QosQueryNxtFrame
(
  uint8 CtrlIdx,
  uint16 StrmTreeIdx,
  uint32 CycleSeqAct,
  P2VAR( uint32, AUTOMATIC, ETH_APPL_DATA) pCycleSeqNxt
);

#if (ETH_VIRT_ROLE == ETH_VIRT_ROLE_ETH)
/** \brief Control stream queue next buffer
*
* This function returns the next buffer of the provided control stream queue for the provided
* controller.
*
* \param[in] CtrlIdx - Controller index.
* \param[in] QueTxBufIdx - Tx buffer queue idx.
* \retval Next tx buffer index internal.
*/
static FUNC(Eth_MacBufIdxType, ETH_CODE) Eth_QosCtrlStrmQueNxt
(
  uint8 CtrlIdx,
  uint8 QueTxBufIdx
);
#endif /* (ETH_VIRT_ROLE == ETH_VIRT_ROLE_ETH) */

#define ETH_STOP_SEC_CODE
#include <Eth_MemMap.h>
/*==================[external constants]====================================*/

/*==================[internal constants]====================================*/
#define ETH_START_SEC_CONST_UNSPECIFIED
#include <Eth_MemMap.h>


/** \brief Function which processes the stream tree elements */
/* Deviation MISRAC2012-2 */
static CONST(Eth_QosStrmTreeFncType, ETH_APPL_CONST) Eth_QosStrmTreeFnc[] =
                                                   { Eth_QosQueryNxtStrm, Eth_QosQueryNxtFrame
                                                   };


#define ETH_STOP_SEC_CONST_UNSPECIFIED
#include <Eth_MemMap.h>
/*==================[external data]=========================================*/
#define ETH_START_SEC_VAR_CLEARED_32
#include <Eth_MemMap.h>

VAR(uint32, ETH_VAR) Eth_QosCtrlCycleSeq;

#if (ETH_QOS_CTRL_STRM_SUPPORT == STD_ON)
VAR(uint32, ETH_VAR) Eth_QosHwStrmByteSentOF[ETH_EGRESS_HW_QUE_MAX];
#endif /* (ETH_QOS_CTRL_STRM_SUPPORT == STD_ON) */

#define ETH_STOP_SEC_VAR_CLEARED_32
#include <Eth_MemMap.h>

#define ETH_START_SEC_VAR_CLEARED_UNSPECIFIED
#include <Eth_MemMap.h>

/** \brief QoS Stream tree info array (idx: StrmTreeIdx). */
VAR(Eth_QosStrmTreeInfoType, ETH_VAR)
                     Eth_QosStrmTreeInfo[ (ETH_EGRESS_FIFO_MAX + ETH_QOS_EGRESS_SCHEDL_MAX) - 1U ];

#define ETH_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include <Eth_MemMap.h>
/*==================[internal data]=========================================*/
#define ETH_START_SEC_VAR_CLEARED_16
#include <Eth_MemMap.h>

/** \brief Ctrl stream fifo of the BufIdx (for each ctrl stream). */
static VAR(Eth_MacBufIdxType, ETH_VAR) Eth_QosCtrlStrmQue[ETH_TX_BUF_TOTAL_MAX];

#define ETH_STOP_SEC_VAR_CLEARED_16
#include <Eth_MemMap.h>

#define ETH_START_SEC_VAR_CLEARED_UNSPECIFIED
#include <Eth_MemMap.h>

/** \brief Variable contains the infos for the ctrl stream queues */
static VAR(Eth_QosCtrlStrmQueInfoType, ETH_VAR) Eth_QosCtrlStrmQueInfo[ETH_EGRESS_FIFO_MAX];

#define ETH_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include <Eth_MemMap.h>
/*==================[external function definitions]=========================*/

#define ETH_START_SEC_CODE
#include <Eth_MemMap.h>

FUNC(void, ETH_CODE) Eth_QosInit
(
  void
)
{
  DBG_ETH_QOSINIT_ENTRY();
  /* initialize of the module specific variables */
  TS_AtomicAssign32( Eth_QosCtrlCycleSeq, 0U);

  DBG_ETH_QOSINIT_EXIT();
  return;
}

FUNC(void, ETH_CODE) Eth_QosInitPrioBdRx
(
  uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  ETH_FRAME_CONST_QUERXBEIDX( pCtrl)
  uint8 QueRxIdx;

  DBG_ETH_QOSINITPRIOBDRX_ENTRY(CtrlIdx);

  for( QueRxIdx = QueRxIdxStart; QueRxIdx < QueRxIdxEnd; QueRxIdx ++)
  {
    /* Init of Rx prio queues (except BE queue which was already init). */
    if( QueRxBeIdx != QueRxIdx)
    {
      /* Init of igress prio registers */
      Eth_MacFpLst[pCtrl->MacFpLstIdx].MacInitRxPrioBdRegistersFp(CtrlIdx, QueRxIdx);
      /* Init of igress prio queues */
      Eth_BdrInitBdRxQueue( CtrlIdx, QueRxIdx);
    }
  }

  DBG_ETH_QOSINITPRIOBDRX_EXIT(CtrlIdx);

  return;
}

FUNC(void, ETH_CODE) Eth_QosInitPrioBdTx
(
  uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  ETH_FRAME_CONST_QUETXBDBEIDX( pCtrl)
  uint8 QueTxBdIdx;

  DBG_ETH_QOSINITPRIOBDTX_ENTRY(CtrlIdx);

  for( QueTxBdIdx = QueTxBdIdxStart; QueTxBdIdx < QueTxBdIdxEnd; QueTxBdIdx ++)
  {
    /* Init of Tx prio queues (except BE queue which was already init). */
    if( QueTxBdBeIdx != QueTxBdIdx)
    {
      /* Init of necessary registers. */
      Eth_MacFpLst[pCtrl->MacFpLstIdx].MacInitTxPrioBdRegistersFp(CtrlIdx, QueTxBdIdx);
      /* Init of HW prio queues: HwStrmIdx is always equal to QueTxBdIdx. */
      Eth_BdrInitBdTxQueue( CtrlIdx, QueTxBdIdx);
      {
        CONSTP2CONST(Eth_QueTxBdCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBd =
                                                      ETH_CFG_GET_PTR_TO_QUETXBDCFG_VE(QueTxBdIdx);
        const uint16 StrmTreeIdxNo = pQueTxBd->StrmTreeElementNo;
        const uint16 StrmTreeIdxStart = pQueTxBd->StrmTreeRootIdx;
        const uint16 StrmTreeIdxEnd = StrmTreeIdxStart + StrmTreeIdxNo;
        uint16 StrmTreeIdx;

        /* init the strm tree elements */
        for( StrmTreeIdx = StrmTreeIdxStart; StrmTreeIdx < StrmTreeIdxEnd; StrmTreeIdx++)
        {
          CONSTP2CONST(Eth_StrmTreeCfgType, AUTOMATIC, ETH_APPL_CONST) pStrmTree =
                                                      ETH_CFG_GET_PTR_TO_STRMTREECFG(StrmTreeIdx);
          TS_AtomicAssign16( Eth_QosStrmTreeInfo[StrmTreeIdx].StmIdxNxt, pStrmTree->linkStrmOffset);
          /* Cycle sequence next is always initialized with actual cycle sequence. */
          TS_AtomicAssign32( Eth_QosStrmTreeInfo[StrmTreeIdx].CycleSeqNxt, Eth_QosCtrlCycleSeq);
        }
      }
#if (ETH_QOS_CTRL_STRM_SUPPORT == STD_ON)
      /* init the sentByte overflow for this hw stream */
      TS_AtomicAssign32( Eth_QosHwStrmByteSentOF[QueTxBdIdx], 0U);
#endif /* (ETH_QOS_CTRL_STRM_SUPPORT == STD_ON) */
    }
  }

  {
    /* initialize of the tx buffers for the control stream queues */
    ETH_FRAME_CONST_QUETXBUFBEIDX( pCtrl)
    uint8 QueTxBufIdx;

    for( QueTxBufIdx = QueTxBufIdxStart; QueTxBufIdx < QueTxBufIdxEnd; QueTxBufIdx ++)
    {
      /* Init of HW prio queues (except BE queue which was already init). */
      if( QueTxBufBeIdx != QueTxBufIdx)
      {
        Eth_QosInitPrioBufTxQueInfo( CtrlIdx, QueTxBufIdx);
      }
      /* initialize the Tx buf queue */
      Eth_BdrInitBufTxQueue( CtrlIdx, QueTxBufIdx);
    }
  }

  DBG_ETH_QOSINITPRIOBDTX_EXIT(CtrlIdx);

  return;
}

FUNC(void, ETH_CODE) Eth_QosInitPrioBufTxQueInfo
(
  const uint8 CtrlIdx,
  const uint8 QueTxBufIdx
)
{
  CONSTP2CONST(Eth_QueTxBufCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBuf =
                                                 ETH_CFG_GET_PTR_TO_QUETXBUFCFG_VE(QueTxBufIdx);

  /* retrieve the start index for this tx buffer queue and initialize the prio queue */
  const uint16 BufTxIdxStart = pQueTxBuf->OffsetBufTxIdx;

  DBG_ETH_QOSINITPRIOBUFTXQUEINFO_ENTRY(CtrlIdx,QueTxBufIdx);
  TS_PARAM_UNUSED(CtrlIdx);

  Eth_QosCtrlStrmQueInfo[QueTxBufIdx].Head = BufTxIdxStart;
  Eth_QosCtrlStrmQueInfo[QueTxBufIdx].Tail = BufTxIdxStart;
  Eth_QosCtrlStrmQueInfo[QueTxBufIdx].Full = FALSE;
  TS_AtomicAssign32( Eth_QosCtrlStrmQueInfo[QueTxBufIdx].CycleSeqNxt, Eth_QosCtrlCycleSeq);
  TS_AtomicAssign32( Eth_QosCtrlStrmQueInfo[QueTxBufIdx].CycleSeqPeriod, 0U);
  TS_AtomicAssign32( Eth_QosCtrlStrmQueInfo[QueTxBufIdx].ByteSent, 0U);

  DBG_ETH_QOSINITPRIOBUFTXQUEINFO_EXIT(CtrlIdx,QueTxBufIdx);
}

FUNC(uint8, ETH_CODE) Eth_QosGetQueTxBufIdxByPrio
(
  uint8 CtrlIdx,
  uint8 Priority
)
{
  uint8 Res;

  DBG_ETH_QOSGETQUETXBUFIDXBYPRIO_ENTRY(CtrlIdx,Priority);

  {
    CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);

    if( Priority >= pCtrl->PrioIdxNo)
    {
      /* Priority is not in configuration table (was not configured). */
      Res = ETH_QOS_QUETXBD_IDX_NONE;
    }
    else
    {
      Res = ETH_CFG_GET_PRIOCTRLSTRMMAPCFG(pCtrl, Priority);
    }
  }
  DBG_ETH_QOSGETQUETXBUFIDXBYPRIO_EXIT(Res,CtrlIdx,Priority);
  return Res;
}

FUNC(void, ETH_CODE) Eth_QosTxQueAdd
(
  uint8 CtrlIdx,
  uint8 QueTxBufIdx,
  Eth_MacBufIdxType BufIdxInt
)
{
  DBG_ETH_QOSTXQUEADD_ENTRY(CtrlIdx,QueTxBufIdx,BufIdxInt);

  /* add the provided buffer to the ctrl stream queue for transmission */
  Eth_QosCtrlStrmQueAdd( CtrlIdx, QueTxBufIdx, BufIdxInt);

  DBG_ETH_QOSTXQUEADD_EXIT(CtrlIdx,QueTxBufIdx,BufIdxInt);

  return;
}

FUNC(Eth_MacBufIdxType, ETH_CODE) Eth_QosQueryNxtStrm
(
  uint8 CtrlIdx,
  uint16 StrmTreeIdx,
  uint32 CycleSeqAct,
  P2VAR( uint32, AUTOMATIC, ETH_APPL_DATA) pCycleSeqNxt
)
{
  CONSTP2CONST(Eth_StrmTreeCfgType, AUTOMATIC, ETH_APPL_CONST) pStrmTree =
                                                      ETH_CFG_GET_PTR_TO_STRMTREECFG(StrmTreeIdx);
  uint32 SeqNxtRet;
  uint32 SeqNxt;
  Eth_MacBufIdxType BufIdx = ETH_MAC_BUF_IDX_TX_NONE;
  uint16 StmIdxNxt;
  uint16 QosStrmTreeInfoTemp;

  DBG_ETH_QOSQUERYNXTSTRM_ENTRY(CtrlIdx,StrmTreeIdx,CycleSeqAct,pCycleSeqNxt);

  /* Check if for actual cycle sequence a possible frame is expected. */
  TS_AtomicAssign32( SeqNxt, Eth_QosStrmTreeInfo[StrmTreeIdx].CycleSeqNxt);
  if( ETH_QOS_CYCLSEQ_LE( SeqNxt, CycleSeqAct) )
  {
    CONSTP2CONST(Eth_CtrlType,AUTOMATIC,ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL_VE(CtrlIdx);
    /* Check for new tx frame for transmission, the default value of the next cycle sequence is to
     * skip the next 100 cycles. When Tx queues return earlier need it is anyway overwritten.
     */
    SeqNxt = CycleSeqAct + (pCtrl->TxDispatcherPeriod * 100U);
    /* continue to the next stream tree idx of the last call */
    TS_AtomicAssign16( QosStrmTreeInfoTemp, Eth_QosStrmTreeInfo[StrmTreeIdx].StmIdxNxt);
    StmIdxNxt = QosStrmTreeInfoTemp;
    do
    {
      CONSTP2CONST(Eth_StrmTreeCfgType, AUTOMATIC, ETH_APPL_CONST) pStrmTreeNxt =
                                                         ETH_CFG_GET_PTR_TO_STRMTREECFG(StmIdxNxt);
      /* call function handler for next stream tree element */
      /* Deviation MISRAC2012-1 */
      BufIdx = Eth_QosStrmTreeFnc[pStrmTreeNxt->funcIdx]( CtrlIdx, StmIdxNxt,CycleSeqAct,&SeqNxtRet);

      /* Check if the returned SeqNxt is earlier than stored SeqNxt, consider the possible wrap:
       * Max stream period: 3600 s = 28.800.000 cycles -> use of (0xFFFFFFFF / 2) to check wrap.
       */
      if( ( (SeqNxtRet < SeqNxt) && ((SeqNxt - SeqNxtRet) < (ETH_32BIT_MAX / 2U) ) ) ||
          ( (SeqNxtRet > SeqNxt) && ((SeqNxtRet - SeqNxt) > (ETH_32BIT_MAX / 2U) ) )
        )
      {
        /* This stream expects the next tx frame earlier than the other stream, thus take this. */
        SeqNxt = SeqNxtRet;
      }
      /* increment the next stream idx to select next leaf in tree in the next call */
      ETH_QOS_STRMTREE_IDX_INC( pStrmTree, StmIdxNxt );
    } while( (StmIdxNxt != QosStrmTreeInfoTemp) && (ETH_MAC_BUF_IDX_TX_NONE == BufIdx));

    /* Store the next stream tree index, so that for next call it is continued here */
    TS_AtomicAssign16( Eth_QosStrmTreeInfo[StrmTreeIdx].StmIdxNxt, StmIdxNxt);
    /* Store the cycle seq when the next frame is expected. */
    TS_AtomicAssign32( Eth_QosStrmTreeInfo[StrmTreeIdx].CycleSeqNxt, SeqNxt);
  }
  /* Return the cycle sequence where the next Tx frame is expected. */
  *pCycleSeqNxt = SeqNxt;

  DBG_ETH_QOSQUERYNXTSTRM_EXIT(BufIdx, CtrlIdx,StrmTreeIdx,CycleSeqAct,pCycleSeqNxt);
  return BufIdx;
}

#if (ETH_VIRT_ROLE == ETH_VIRT_ROLE_ETH)
/* !LINKSTO Eth.EB.QoS.dsn.HWQueues, 1 */
FUNC(void, ETH_CODE) Eth_QosTxDispatcher
(
  void
)
{
#if (ETH_QOS_CTRL_STRM_SUPPORT == STD_ON)
  /* In case of QoS without ctrl strm the priority frames are transmitted already during
   * Eth_Transmit(), thus nothing to to inside Eth_TxDispatcher.
   */
  uint8 CtrlIdx = 0U;
  uint32 CtrlCycleSeq;

  DBG_ETH_QOSTXDISPATCHER_ENTRY();

  {
    CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(0U);
    /* Increment the class A circle period counter for this TxDispatcher call
    *  Since all ctrl have the same period, we take the period from the first ctrl.
    */
    TS_AtomicAssign32( CtrlCycleSeq, Eth_QosCtrlCycleSeq);
    CtrlCycleSeq += pCtrl->TxDispatcherPeriod;
    TS_AtomicAssign32( Eth_QosCtrlCycleSeq, CtrlCycleSeq);
  }


  for( ; CtrlIdx < ETH_CTRL_NO; CtrlIdx++ )
  {
    Eth_CtrlStateType CtrlState;

    TS_AtomicAssign8( CtrlState, Eth_CtrlState[CtrlIdx]);
    if (CtrlState == ETH_CTRL_STATE_INIT)
    {
      CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl=ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
      ETH_FRAME_CONST_QUETXBDBEIDX( pCtrl)
      uint8 QueTxBdIdx;

      /* loop over all hw strms of this controller */
      for( QueTxBdIdx = QueTxBdIdxStart; QueTxBdIdx < QueTxBdIdxEnd; QueTxBdIdx ++)
      {
        /* Skip the best effort queue. */
        if( QueTxBdBeIdx != QueTxBdIdx)
        {
          CONSTP2CONST(Eth_QueTxBdCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBd =
                                                      ETH_CFG_GET_PTR_TO_QUETXBDCFG_VE(QueTxBdIdx);
          const uint32 ByteSentLimit = pQueTxBd->ByteTxDispPeriod;
          uint32 ByteSent;
          Eth_MacBufIdxType BufIdx = 0U; /* set with dummy value to enter while loop */

          /* get the number of overflow byte from the last TxDispatcher call */
          TS_AtomicAssign32( ByteSent, Eth_QosHwStrmByteSentOF[QueTxBdIdx]);

          while( (BufIdx != ETH_MAC_BUF_IDX_TX_NONE) && (ByteSent < ByteSentLimit) )
          {
            uint32 SeqNxt;
            /* get the next frame for transmitting */
            BufIdx = Eth_QosQueryNxtStrm( CtrlIdx, pQueTxBd->StrmTreeRootIdx,CtrlCycleSeq,&SeqNxt);

            if( BufIdx != ETH_MAC_BUF_IDX_TX_NONE)
            {
              /* Remark: A overflow of ByteSent cannot happen since TspecByte per CtrlStrm is
               * limited to 65535 and max. 255 CtrlStrm are possible.
               */
              ByteSent += (uint32) Eth_FrameBufGetFrameLen( CtrlIdx, BufIdx)
                                                                   + ETH_MAC_ETHFRAME_OVERHEAD_QOS;
              /* transmit the frame */
              Eth_BdrFrameTransmit( CtrlIdx, BufIdx);
            }
          }
          /* store the overflow bytes */
          if(ByteSent > ByteSentLimit)
          {
            TS_AtomicAssign32( Eth_QosHwStrmByteSentOF[QueTxBdIdx], (ByteSent - ByteSentLimit));
          }
          else
          {
            TS_AtomicAssign32( Eth_QosHwStrmByteSentOF[QueTxBdIdx], 0U);
          }
        }
      }
    }
  }
#endif /*(ETH_QOS_CTRL_STRM_SUPPORT == STD_ON)*/

  DBG_ETH_QOSTXDISPATCHER_EXIT();

  return;
}
#endif /* (ETH_VIRT_ROLE == ETH_VIRT_ROLE_ETH) */
FUNC(void, ETH_CODE) Eth_QosTxConfirmation
(
  uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  ETH_FRAME_CONST_QUETXBDBEIDX( pCtrl)
  uint8 QueTxBdIdx;

  DBG_ETH_QOSTXCONFIRMATION_ENTRY(CtrlIdx);

  for( QueTxBdIdx = QueTxBdIdxStart; QueTxBdIdx < QueTxBdIdxEnd; QueTxBdIdx ++)
  {
    /* Best effort queue need not be handled. */
    if( QueTxBdBeIdx != QueTxBdIdx)
    {
      /* Call TxConfirmation handling */
      Eth_BdrTxConfirmation( CtrlIdx, QueTxBdIdx);
    }
  }
  DBG_ETH_QOSTXCONFIRMATION_EXIT(CtrlIdx);

  return;
}

#if (ETH_SUPPORT_API == ETH_SUPPORT_API_ASR422)
FUNC(void, ETH_CODE) Eth_QosPriorityReceive
(
  uint8 CtrlIdx,
  uint8  Priority,
  boolean FilterPriority,
  P2VAR(Eth_RxStatusType, AUTOMATIC, ETH_APPL_DATA) RxStatusPtr,
  boolean Irq
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);

  DBG_ETH_QOSPRIORITYRECEIVE_ENTRY(CtrlIdx,Priority,FilterPriority,RxStatusPtr,Irq);

  /* The parameter Priority and FilterPriority are ignored, all Rx queues of this ctrl are
  *  processed (tracked by ASCETH-70).
  */
  TS_PARAM_UNUSED(Priority);
  TS_PARAM_UNUSED(FilterPriority);
  {
    ETH_FRAME_CONST_QUERXBEIDX( pCtrl)
    uint8 QueRxIdx;

    for( QueRxIdx = QueRxIdxStart; QueRxIdx < QueRxIdxEnd; QueRxIdx ++)
    {
      /* Skip the best effort Rx queue. */
      if( QueRxBeIdx != QueRxIdx)
      {
        Eth_FrameReceive( CtrlIdx, QueRxIdx, RxStatusPtr, Irq);
        if ( ( *RxStatusPtr == ETH_RECEIVED) || (*RxStatusPtr == ETH_RECEIVED_MORE_DATA_AVAILABLE))
        {
          break;
        }
      }
    }
  }
  DBG_ETH_QOSPRIORITYRECEIVE_EXIT(CtrlIdx,Priority,FilterPriority,RxStatusPtr,Irq);

  return;
}
#endif /*(ETH_SUPPORT_API == ETH_SUPPORT_API_ASR422)*/




#define ETH_STOP_SEC_CODE
#include <Eth_MemMap.h>
/*==================[internal function definitions]=========================*/
#define ETH_START_SEC_CODE
#include <Eth_MemMap.h>

#if (ETH_VIRT_ROLE == ETH_VIRT_ROLE_ETH)
static FUNC(boolean, ETH_CODE) Eth_QosCtrlStrmQueEmpty
(
  uint8 CtrlIdx,
  uint8 QueTxBufIdx
)
{
  boolean Ret = FALSE;

  TS_PARAM_UNUSED( CtrlIdx );

  if( (Eth_QosCtrlStrmQueInfo[QueTxBufIdx].Head == Eth_QosCtrlStrmQueInfo[QueTxBufIdx].Tail) &&
      (! Eth_QosCtrlStrmQueInfo[QueTxBufIdx].Full)
    )
  {
    Ret = TRUE;
  }
  return Ret;
}
#endif /* (ETH_VIRT_ROLE == ETH_VIRT_ROLE_ETH_VSWT) */

static FUNC(void, ETH_CODE) Eth_QosCtrlStrmQueAdd
(
  uint8 CtrlIdx,
  uint8 QueTxBufIdx,
  Eth_MacBufIdxType BufIdxInt
)
{
  CONSTP2CONST(Eth_QueTxBufCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBuf =
                                                    ETH_CFG_GET_PTR_TO_QUETXBUFCFG_VE(QueTxBufIdx);

  TS_PARAM_UNUSED( CtrlIdx );
  /* critical section is necessary because function is reentrant */
  ETH_ENTER_EXCLUSIVE_AREA_TX();
  /* No check of full queue is required, because the queue size is equal to the number of buffers.
   * That means as long as there is a free buffer there must be also a free queue element.
   */
  {
    uint16 Head = Eth_QosCtrlStrmQueInfo[QueTxBufIdx].Head;
    /* increment head idx and store buf idx */
    ETH_BDR_BUFTX_IDX_INC( pQueTxBuf, Head );
    Eth_QosCtrlStrmQueInfo[QueTxBufIdx].Head = Head;
    /* Store BufIdxInt at end of strm queue */
    Eth_QosCtrlStrmQue[Head] = BufIdxInt;
    /* check if queue is full */
    if( Head == Eth_QosCtrlStrmQueInfo[QueTxBufIdx].Tail )
    {
      Eth_QosCtrlStrmQueInfo[QueTxBufIdx].Full = TRUE;
    }
  }
  /* end of critical section */
  ETH_EXIT_EXCLUSIVE_AREA_TX();
  return;
}

static FUNC(Eth_MacBufIdxType, ETH_CODE) Eth_QosQueryNxtFrame
(
  uint8 CtrlIdx,
  uint16 StrmTreeIdx,
  uint32 CycleSeqAct,
  P2VAR( uint32, AUTOMATIC, ETH_APPL_DATA) pCycleSeqNxt
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL_VE( 0U);
  CONSTP2CONST(Eth_StrmTreeCfgType, AUTOMATIC, ETH_APPL_CONST) pStrmTree =
                                                      ETH_CFG_GET_PTR_TO_STRMTREECFG(StrmTreeIdx);
  const uint8 QueTxBufIdx = (uint8) pStrmTree->linkStrmOffset; /* QueTxBufIdx are always < 255 */
  CONSTP2CONST(Eth_QueTxBufCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBuf =
                                                    ETH_CFG_GET_PTR_TO_QUETXBUFCFG_VE(QueTxBufIdx);
  const uint32 CtrlStrmCycleNo = pQueTxBuf->TspecCycleNo;
  uint32 CtrlStrmCycPeriodStart;
  uint32 CtrlStrmCycPeriodEnd;
  boolean CycleSeqActOF;
  boolean CtrlStrmCycPeriodEndOF;
  uint32 ByteSent;
  uint32 SeqNxt;
  Eth_MacBufIdxType BufIdx = ETH_MAC_BUF_IDX_TX_NONE;

  /* Check if for actual cycle sequence a possible frame is expected. */
  TS_AtomicAssign32( SeqNxt, Eth_QosCtrlStrmQueInfo[QueTxBufIdx].CycleSeqNxt);
  if( ETH_QOS_CYCLSEQ_LE( SeqNxt, CycleSeqAct) )
  {
    TS_AtomicAssign32( CtrlStrmCycPeriodStart, Eth_QosCtrlStrmQueInfo[QueTxBufIdx].CycleSeqPeriod);
    CtrlStrmCycPeriodEnd = (CtrlStrmCycPeriodStart + CtrlStrmCycleNo);

    CycleSeqActOF = (CycleSeqAct < CtrlStrmCycPeriodStart) ? TRUE:FALSE;
    CtrlStrmCycPeriodEndOF = (CtrlStrmCycPeriodEnd < CtrlStrmCycPeriodStart)?TRUE:FALSE;

    TS_AtomicAssign32( ByteSent, Eth_QosCtrlStrmQueInfo[QueTxBufIdx].ByteSent);

    /* consider the sequence counter overflow for compare */
    if( ( (CycleSeqAct >= CtrlStrmCycPeriodEnd) && (CycleSeqActOF == CtrlStrmCycPeriodEndOF) ) ||
        ( ( TRUE == CycleSeqActOF) && ( FALSE == CtrlStrmCycPeriodEndOF ) )
      )
    {
      /* a new period for this control stream starts */
      const uint32 TspecByteNo = pQueTxBuf->TspecByteNo;
      uint32 ByteOF;

      /* consider a possible sent byte overflow from the previous period */
      if( ByteSent > TspecByteNo )
      {
        ByteOF =  ByteSent - TspecByteNo;
      }
      else
      {
        ByteOF =  0U;
      }

      if( ByteOF < TspecByteNo)
      {
        /* the overflow of last period is less than allowed byte, thus a new frame can be sent */
        BufIdx = ETH_QOS_CTRLSTRMQUENXT( CtrlIdx, QueTxBufIdx);

        if( BufIdx != ETH_MAC_BUF_IDX_TX_NONE)
        {
          /* a frame for transmission is available */
          TS_AtomicAssign32( Eth_QosCtrlStrmQueInfo[QueTxBufIdx].CycleSeqPeriod, CycleSeqAct);
          TS_AtomicAssign32( Eth_QosCtrlStrmQueInfo[QueTxBufIdx].ByteSent,
            (ETH_QOS_GETFRAMELEN( CtrlIdx, BufIdx) + ByteOF + ETH_MAC_ETHFRAME_OVERHEAD_QOS)
                           );
          /* A possible next frame can be checked in this period again, thus return act cycle seq. */
          SeqNxt = CycleSeqAct;
        }
        else
        {
          /* Queue is empty: check if there was an overflow from last period */
          if( ByteOF > 0U)
          {
            TS_AtomicAssign32( Eth_QosCtrlStrmQueInfo[QueTxBufIdx].CycleSeqPeriod, CycleSeqAct);
          }
          else
          {
            /* there was no overflow from last period and no frame for transmit, thus
             * reset the CycleSeqPeriod so that with next call a new period can start.
             */
            TS_AtomicAssign32( Eth_QosCtrlStrmQueInfo[QueTxBufIdx].CycleSeqPeriod,
                               (CycleSeqAct - CtrlStrmCycleNo)
                             );
          }
          TS_AtomicAssign32( Eth_QosCtrlStrmQueInfo[QueTxBufIdx].ByteSent, 0U);
          /* A possible next frame can be checked only in next Tx dispatcher call. */
          SeqNxt = CycleSeqAct + pCtrl->TxDispatcherPeriod;
        }
      }
      else
      {
        /* There is still a too big overflow from the last period, no frame can be sent */
        TS_AtomicAssign32( Eth_QosCtrlStrmQueInfo[QueTxBufIdx].CycleSeqPeriod, CycleSeqAct);
        TS_AtomicAssign32( Eth_QosCtrlStrmQueInfo[QueTxBufIdx].ByteSent, ByteOF);
        /* Next frame can only be transmitted after this period. */
        SeqNxt = CtrlStrmCycPeriodEnd;
      }
    }
    else
    {
      /* the ctrl stream period is still ongoing, check if max allowed sent bytes is not reached */
      if( ByteSent < pQueTxBuf->TspecByteNo)
      {
        BufIdx = ETH_QOS_CTRLSTRMQUENXT( CtrlIdx, QueTxBufIdx);

        if( BufIdx != ETH_MAC_BUF_IDX_TX_NONE)
        {
          /* A frame for transmission is available */
          const uint32 ByteSentUpdate = ByteSent +
               ((uint32) ETH_QOS_GETFRAMELEN( CtrlIdx, BufIdx)) + ETH_MAC_ETHFRAME_OVERHEAD_QOS;

          TS_AtomicAssign32( Eth_QosCtrlStrmQueInfo[QueTxBufIdx].ByteSent, ByteSentUpdate);
          SeqNxt = CycleSeqAct;
        }
        else
        {
          /* Queue is empty, thus check in next Tx dispatcher period. */
          SeqNxt = CycleSeqAct + pCtrl->TxDispatcherPeriod;
        }
      }
      else
      {
        /* No more frame is allowed to send in this ctrl stream period, thus set cycl seq to end of
         * period.
         */
        SeqNxt = CtrlStrmCycPeriodEnd;
      }
    }
    TS_AtomicAssign32( Eth_QosCtrlStrmQueInfo[QueTxBufIdx].CycleSeqNxt, SeqNxt);
  }
  /* Return the cycle sequence where the next Tx frame is expected. */
  *pCycleSeqNxt = SeqNxt;

  return BufIdx;
}

#if (ETH_VIRT_ROLE == ETH_VIRT_ROLE_ETH)
static FUNC(Eth_MacBufIdxType, ETH_CODE) Eth_QosCtrlStrmQueNxt
(
  uint8 CtrlIdx,
  uint8 QueTxBufIdx
)
{
  P2CONST(Eth_QueTxBufCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBuf =
                                                    ETH_CFG_GET_PTR_TO_QUETXBUFCFG_VE(QueTxBufIdx);
  Eth_MacBufIdxType BufIdxInt = ETH_MAC_BUF_IDX_TX_NONE;

  /* Critical section for check, inc and get of BufIdx is necessary because
   * a new buffer can be simultaneous added to the same queue the function Eth_QosCtrlStrmQueAdd
   */
  ETH_ENTER_EXCLUSIVE_AREA_TX();
  if( ! Eth_QosCtrlStrmQueEmpty(CtrlIdx, QueTxBufIdx) )
  {
    uint16 Tail = Eth_QosCtrlStrmQueInfo[QueTxBufIdx].Tail;
    if( Eth_QosCtrlStrmQueInfo[QueTxBufIdx].Head == Tail )
    {
      Eth_QosCtrlStrmQueInfo[QueTxBufIdx].Full = FALSE;
    }
    ETH_BDR_BUFTX_IDX_INC( pQueTxBuf, Tail );
    Eth_QosCtrlStrmQueInfo[QueTxBufIdx].Tail = Tail;
    /* retrieve next BufIdxInt from queue */
    BufIdxInt = Eth_QosCtrlStrmQue[Tail];
  }
  /* end of critical section */
  ETH_EXIT_EXCLUSIVE_AREA_TX();
  return BufIdxInt;
}
#endif /* (ETH_VIRT_ROLE == ETH_VIRT_ROLE_ETH) */

#define ETH_STOP_SEC_CODE
#include <Eth_MemMap.h>

#endif /* (ETH_QOS_SUPPORT == STD_ON) */
/*==================[end of file]===========================================*/

