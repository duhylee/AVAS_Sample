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
 * MISRAC2012-1) Deviated Rule: 8.9 (advisory)
 *  An object should be defined at block scope if its identifier only appears in a single function.
 *
 *  Reason:
 *  The AUTOSAR memory mapping requires that functions are mapped to SEC_CODE memory sections.
 *  Objects at block scope require a different mapping e.g. to a SEC_VAR section, which leads
 *  to nested memory sections, which is not supported by some compilers.
 *
 * MISRAC2012-2) Deviated Rule: 2.7 (advisory)
 *   There should be no unused parameters in functions
 *
 *   Reason:
 *   This functions are mostly controller type specific and are usually called from the common layer
 *   via function pointers. It is expected that they contain the defined parameter footprint.
 *   Depending on the type of the controller some parameters could be left unused.
 *
 * MISRAC2012-3) Deviated Rule: 20.7 (required)
 *   Expressions resulting from the expansion of macro parameters shall be enclosed in parentheses.
 *
 *   Reason:
 *   The AUTOSAR compiler abstraction requires these definitions in this way. Declarations,
 *   function arguments and function return value cannot be enclosed in parentheses due to C
 *   syntax.
 *
 */

/*==================[inclusions]============================================*/
#define ETH_NO_CFGCLASSMIX_REQUIRED   /* no PBcfg symbolic ids required */

#include <Eth_BdrInt.h>        /* Bdr internal definiations */
#include <Eth_Frame.h>         /* Frame handling function used by other sub modules */
#include <Eth_BdrBuffer.h>     /* tx and rx buffers */
#include <Eth_AddrFilt.h>     /* physical address filtering */
#include <Eth_DrivInt.h>       /* Eth derivate specific defines */
#include <Eth_Lcfg.h>          /* Rx user call outs */
#include <TSMem.h>
#include <SchM_Eth.h>          /* critical sections */
#if (ETH_QOS_RX_SUPPORT == STD_ON)
#include <Eth_Qos.h>           /* QoS functions */
#endif /* (ETH_QOS_RX_SUPPORT == STD_ON) */
#include <Eth_Trace.h>         /* debug and trace macros; must be last */


#ifndef ETH_NO_PBCFG_REQUIRED
#define ETH_NO_PBCFG_REQUIRED  /* Because EthIf_Cbk.h includes Eth.h but no PBCFG is needed. */
#endif /* ETH_NO_PBCFG_REQUIRED */
#include <EthIf_Cbk.h>


/*==================[version check]=========================================*/

/*==================[macros]================================================*/

/** \brief Macro to save subtract from integer variable without underflow.  */
#define ETH_BDRRX_SUB_SAVE( Int, Sub) ((Int) = ((Int) <= (Sub)) ? 0U : ((Int) - (Sub)))

/** \brief Defines value when no rx user call out is defined.  */
#define ETH_BDRRX_USRCALLOUT_NONE 255U

/** \brief Define function which is used to get the next Tx buf from a ctrl stream. */
#define ETH_BDR_PROCESSRXFRAME Eth_BdrProcessRxFrame

#if (ETH_BDRRX_RETRANS == STD_ON)
/** \brief In case of re-transmission a critical section is needed to access the mapping table
 *  between buffer index and buffer descriptor index. We use the same exclusive area as for Tx
 *  processing because the release of the Rx buffer is also done from Tx side.
 */
#define ETH_RX_ENTER_EXCLUSIVE_AREA_0()  ETH_ENTER_EXCLUSIVE_AREA_TX()
#define ETH_RX_EXIT_EXCLUSIVE_AREA_0()  ETH_EXIT_EXCLUSIVE_AREA_TX()
#else /* (ETH_BDRRX_RETRANS == STD_ON) */
/** \brief In case of no re-transmission no critical section is needed at all (the rx buffer index
 * is always equal to rx buffer descriptor index.
 */
#define ETH_RX_ENTER_EXCLUSIVE_AREA_0()
#define ETH_RX_EXIT_EXCLUSIVE_AREA_0()
#endif /* (ETH_BDRRX_RETRANS == STD_ON) */

/** \brief Define function which is used to get the next Tx buf from a ctrl stream. */
#define ETH_BDRRX_FRAME_LEN_NONE 0xFFFFU

/** \brief Check bound assert for array Eth_BdrRxBdBufIdxMap (Array size must be used since array.
 * is not always available).
 */
#define ETH_BDRRX_ASSERTBOUND_SIZE_BDBUFIDXMAP( BdRxIdx) \
  ETH_ASSERT_BOUND_ARRY( ETH_ASSERT_BOUND_ARRY_BDRRXBDBUFIDXMAP, (BdRxIdx), ETH_RX_BUF_TOTAL_MAX)

/** \brief Check bound assert for array Eth_BdrRxNxtFreeRxBD. */
#define ETH_BDRRX_ASSERTBOUND_SIZE_NXTFREERXBD( QueRxIdx) \
  ETH_ASSERT_BOUND_ARRY2( ETH_ASSERT_BOUND_ARRY_BDRRXNXTFREERXBD, (QueRxIdx), Eth_BdrRxNxtFreeRxBD)

/** \brief Check bound assert for array Eth_BdrRxIndInfo. */
#define ETH_BDRRX_ASSERTBOUND_SIZE_INDINFO( QueRxIdx) \
  ETH_ASSERT_BOUND_ARRY2( ETH_ASSERT_BOUND_ARRY_ETH_BDRRXINDINFO, (QueRxIdx), Eth_BdrRxIndInfo)

/*==================[type definitions]======================================*/

/*==================[external function declarations]========================*/

/*==================[internal function declarations]========================*/
#define ETH_START_SEC_CODE
#include <Eth_MemMap.h>

/** \brief Clear of Rx buffer descriptors
*
* This function clears all Rx buffer descriptors of the provided range so that it can be used
* for receiving new frames.
*
* \param[in] CtrlIdx Controller index.
* \param[in] QueRxIdx Rx queue index
* \param[in] BdIdxStart Index of the first rx buffer descriptor which is cleared
* \param[in] BdIdxLast Index of the last rx buffer descriptor which is cleared
*/
static FUNC(void, ETH_CODE) Eth_BdrBdRxClear
(
  uint8 CtrlIdx,
  uint8 QueRxIdx,
  uint16 BdIdxStart,
  uint16 BdIdxLast
);

#if (ETH_PRECONDITION_ASSERT_ENABLED == STD_ON)
/** \brief Clear of Rx buffer descriptors
*
* This function clears all Rx buffer descriptors and arise an DET.
*
* \param[in] CtrlIdx Controller index.
* \param[in] QueRxIdx Rx queue index
*/
static FUNC(void, ETH_CODE) Eth_BdrRxClearAllBufferDet
(
  const uint8 CtrlIdx,
  const uint8 QueRxIdx
);
#endif /* (ETH_PRECONDITION_ASSERT_ENABLED == STD_ON) */

/** \brief Buffer descriptor ring rx frame received
*
* This function processes a received frame and released the buf desc afterwards (if no
* re-transmission happens).
*
* \param[in] CtrlIdx Controller index.
* \param[in] pRxInfo Pointer to the Rx info struct of the received frame
* \retval TRUE A valid frame was received and EthIf_RxIndication was called.
* \retval FALSE A not valid frame was received (no EthIf_RxIndication was called)
*/
static FUNC(boolean, ETH_CODE) Eth_BdrRxFramReceiv
(
  const uint8 CtrlIdx,
  CONSTP2VAR(Eth_MacRxInfoType, AUTOMATIC, ETH_APPL_DATA) pRxInfo
);

#if( ETH_RXUSERCALLOUTF_SUPPORT == STD_ON)
/** \brief Buffer descriptor ring rx user callout
*
* This function checks if a user callout function is configured with current rx queue and calls
* it.
*
* \param[in] pRxInfo Pointer to the Rx info struct of the received frame
* \param[in] pData Pointer to EtherType of received frame.
* \param[in] pLen Length of Eth frame.
* \retval TRUE Processing of frame should be continued (EthIf_RxIndication should be called).
* \retval FALSE Processing of frame should not be continued (no EthIf_RxIndication was called).
*/
/* Deviation MISRAC2012-3 <START> */
static FUNC(boolean, ETH_CODE) Eth_BdrRxUserCallout
(
  CONSTP2VAR(Eth_MacRxInfoType, AUTOMATIC, ETH_APPL_DATA) pRxInfo,
  P2VAR(P2VAR(Eth_DataType, TYPEDEF, ETH_APPL_DATA), AUTOMATIC, ETH_APPL_DATA) pData,
  P2VAR(uint16, AUTOMATIC, ETH_APPL_DATA) pLen
);
/* Deviation MISRAC2012-3 <STOP> */
#endif /* ( ETH_RXUSERCALLOUTF_SUPPORT == STD_ON) */


#define ETH_STOP_SEC_CODE
#include <Eth_MemMap.h>
/*==================[external constants]====================================*/

/*==================[internal constants]====================================*/
#define ETH_START_SEC_CONST_8
#include <Eth_MemMap.h>

/** \brief Map of internal states to the Eth_RxStatus of the function Eth_FrameReceive. */
/* Deviation MISRAC2012-1 */
static CONST(Eth_RxStatusType, ETH_CONST) Eth_BdrReceiveRxStatusMap[2U][2U][2U] =
  {                             /* ValidFrameReceived, InvalidFrameReceived, MoreValidFrameAvail*/
    {
      { ETH_NOT_RECEIVED,                 /* FALSE,    FALSE,                FALSE */
        ETH_NOT_RECEIVED                  /* FALSE,    FALSE,                TRUE  */
      },
      { ETH_NOT_RECEIVED,                 /* FALSE,    TRUE,                 FALSE */
        ETH_NOT_RECEIVED                  /* FALSE,    TRUE,                 TRUE  */
      }
    },
    {
      { ETH_RECEIVED,                     /* TRUE,     FALSE,                FALSE */
        ETH_RECEIVED_MORE_DATA_AVAILABLE  /* TRUE,     FALSE,                TRUE  */
      },
      { ETH_RECEIVED_FRAMES_LOST,         /* TRUE,     TRUE,                 FALSE */
        ETH_RECEIVED_MORE_DATA_AVAILABLE  /* TRUE,     TRUE,                 TRUE  */
      }
    }
  };

#define ETH_STOP_SEC_CONST_8
#include <Eth_MemMap.h>
/*==================[external data]=========================================*/

/*==================[internal data]=========================================*/
#if (ETH_BDRRX_RETRANS == STD_ON)
#define ETH_START_SEC_VAR_CLEARED_16
#include <Eth_MemMap.h>

/** \brief Variable contains the mapping of BdRxIdx (= idx) to BufRxIdx. */
static VAR(uint16, ETH_VAR) Eth_BdrRxBdBufIdxMap[ETH_RX_BUF_TOTAL_MAX];

/** \brief Variable contains the index of the next free BdRxIdx which can be used for the next
 * free buffer.
 */
static VAR(uint16, ETH_VAR) Eth_BdrRxNxtFreeRxBD[ETH_INGRESS_FIFO_MAX];

#define ETH_STOP_SEC_VAR_CLEARED_16
#include <Eth_MemMap.h>
#endif /* (ETH_BDRRX_RETRANS == STD_ON) */

#define ETH_START_SEC_VAR_CLEARED_UNSPECIFIED
#include <Eth_MemMap.h>

/** \brief Variable contains info about the actual processed Rx buffer for the current RxIndication
 *   The index of the array is the QueRxIdx.
 */
static VAR(Eth_MacRxInfoType, ETH_VAR) Eth_BdrRxIndInfo[ETH_INGRESS_FIFO_MAX];

#define ETH_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include <Eth_MemMap.h>

/*==================[external function definitions]=========================*/
#define ETH_START_SEC_CODE
#include <Eth_MemMap.h>

FUNC(void, ETH_CODE) Eth_FrameReceive
(
  uint8 CtrlIdx,
  uint8 QueRxIdx,
  P2VAR(Eth_RxStatusType, AUTOMATIC, ETH_APPL_DATA) RxStatus,
  boolean Irq
)
{
  CONSTP2CONST(Eth_CtrlType,AUTOMATIC,ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL_VED(CtrlIdx);
  P2VAR(Eth_MacRxInfoType, AUTOMATIC, ETH_APPL_DATA) pRxInfo;
  boolean EndLoop = FALSE;
  boolean ValidFrameReceived = FALSE;
  boolean InvalidLostFrameReceived = FALSE;
  boolean MoreValidFrameAvail = FALSE;
  boolean FrameLost;

  DBG_ETH_FRAMERECEIVE_ENTRY(CtrlIdx,QueRxIdx,RxStatus,Irq);

  /* Rx info pointer is set after possible update of QueRxIdx. */
  pRxInfo = &Eth_BdrRxIndInfo[QueRxIdx];
  ETH_BDRRX_ASSERTBOUND_SIZE_INDINFO( QueRxIdx);
  /* check if RxIndication is called in polling mode or ISR is called in interrupt mode */
#if (ETH_ENABLE_RX_INTERRUPT_SUPPORT == STD_ON)
  if( (pCtrl->CtrlEnableRxInterrupt) == Irq)
#endif /* (ETH_ENABLE_RX_INTERRUPT_SUPPORT == STD_ON) */
  {
    do
    {
      const boolean KeepValidFrame = ValidFrameReceived && (! Irq);
      /* Set default frame type. */
      pRxInfo->FrameRxType = ETH_MAC_FRAMERX_UNIQUE;
      /* Check next received frame:
      * - KeepValidFrame == FALSE: Retrieve the next valid frame because it will be processed
      * - KeepValidFrame == TRUE:  Only check if there is still a valid frame received but do
      *                            not retrieve it (info is needed for return RxStatus)
      */
      Eth_MacFpLst[pCtrl->MacFpLstIdx].MacGetNxtReceivedBdInfoFp( CtrlIdx, pRxInfo, KeepValidFrame
                                    );
      {
        CONSTP2CONST(Eth_QueRxCfgType, AUTOMATIC, ETH_APPL_CONST) pQueRx =
                                                         ETH_CFG_GET_PTR_TO_QUERXCFG_VED(QueRxIdx);
        if( (ETH_MAC_BUFRX_MULTI_COMPLETE == pRxInfo->BufRxType) && (! pQueRx->MultiRxBuf) )
        {
          /* Discard frame when queue does not support multiple buffer frame. To keep the MAC layer
           * synchron the MacGetNxtReceivedBdInfoFp() is called again but with KeepValidFrame FALSE.
           */
          if( KeepValidFrame)
          {
            Eth_MacFpLst[pCtrl->MacFpLstIdx].MacGetNxtReceivedBdInfoFp( CtrlIdx, pRxInfo, FALSE
                                                                      );
          }
          pRxInfo->BufRxType =  ETH_MAC_BUFRX_INVALID_FRAME;
        }
      }
      switch( pRxInfo->BufRxType )
      {
        case ETH_MAC_BUFRX_NO_FRAME:
        case ETH_MAC_BUFRX_MULTI_CONTINUE:
        {
          EndLoop = TRUE;
          break;
        }
        case ETH_MAC_BUFRX_MULTI_COMPLETE:
        case ETH_MAC_BUFRX_SINGLE:
        {
          if( (! ValidFrameReceived) || Irq )
          {
            /* This is the first valid frame, which was received, thus process the frame,
            *  in case of interrupt, process each frame
            */
            ValidFrameReceived = Eth_BdrRxFramReceiv( CtrlIdx, pRxInfo );
            /* continue to check if there is still a valid frame received but do not retrieve it
            * anymore (is done in next Eth_RxIndication() call).
            */
          }
          else
          {
            MoreValidFrameAvail = TRUE;
            EndLoop = TRUE;
          }
          break;
        }
        case ETH_MAC_BUFRX_INVALID_FRAME:
        {
          /* Discard all buffers of the frame and continue loop */
          /* The release of buffer must be always done inside critical section. */
          ETH_RX_ENTER_EXCLUSIVE_AREA_0();
          Eth_BdrBdRxClear( CtrlIdx, QueRxIdx, pRxInfo->BdIdx, pRxInfo->BdIdxLUsd );
          ETH_RX_EXIT_EXCLUSIVE_AREA_0();
          InvalidLostFrameReceived = TRUE;
          ETH_DET_REPORT_ERROR(ETH_RECEIVE_SVCID, ETH_E_FRAMES_LOST);
          break;
        }
#if (ETH_PRECONDITION_ASSERT_ENABLED == STD_ON)
        case ETH_MAC_BUFRX_MULTI_OVERFLOW:
        {
          Eth_BdrRxClearAllBufferDet( CtrlIdx, QueRxIdx);
          InvalidLostFrameReceived = TRUE;
          EndLoop = TRUE;
          break;
        }
#endif /* (ETH_PRECONDITION_ASSERT_ENABLED == STD_ON) */
        /* CHECK: NOPARSE */
        default:
        {
          ETH_UNREACHABLE_CODE_ASSERT(ETH_RECEIVE_SVCID);
          EndLoop = TRUE;
          break;
        }
        /* CHECK: PARSE */
      }
    } while( !EndLoop);
  }
  /* Check if other frames were lost (this check is always done in RxIndication call so that it
  * is also done when no other frame is received in interrupt mode)
  */
  FrameLost = Eth_MacFpLst[pCtrl->MacFpLstIdx].MacRxFrameLostFp( CtrlIdx, QueRxIdx );
  if( (! Irq) && FrameLost )
  {
    InvalidLostFrameReceived = TRUE;
    ETH_DET_REPORT_ERROR(ETH_RECEIVE_SVCID, ETH_E_FRAMES_LOST);
  }
  /* In the interrupt mode, all three flags are FALSE so, return value will be always
   * ETH_NOT_RECEIVED
   */
  *RxStatus =
        Eth_BdrReceiveRxStatusMap[ETH_CONV_BOOL_INT(ValidFrameReceived)]
                                 [ETH_CONV_BOOL_INT(InvalidLostFrameReceived)]
                                 [ETH_CONV_BOOL_INT(MoreValidFrameAvail)];

  DBG_ETH_FRAMERECEIVE_EXIT(CtrlIdx,QueRxIdx,RxStatus,Irq);
  return;
}

FUNC(void, ETH_CODE) Eth_BdrInitBdRx
(
  uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const uint8 QueRxIdx = pCtrl->QueRxBeIdx;

  DBG_ETH_BDRINITBDRX_ENTRY(CtrlIdx);

  /* Init all needed MAC specific registers */
  Eth_MacFpLst[pCtrl->MacFpLstIdx].MacInitRxBdRegistersFp(CtrlIdx, QueRxIdx);
  /* Init of rx buffer and rx buffer descriptors */
  Eth_BdrInitBdRxQueue( CtrlIdx, QueRxIdx);
#if (ETH_QOS_RX_SUPPORT == STD_ON)
  Eth_QosInitPrioBdRx( CtrlIdx);
#endif /* (ETH_QOS_RX_SUPPORT == STD_ON) */

  DBG_ETH_BDRINITBDRX_EXIT(CtrlIdx);
  return;
}

FUNC(void, ETH_CODE) Eth_BdrInitBdRxQueue
(
  uint8 CtrlIdx,
  uint8 QueRxIdx
)
{
  CONSTP2CONST(Eth_CtrlType,AUTOMATIC,ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL_VED(CtrlIdx);
  CONSTP2CONST(Eth_QueRxCfgType, AUTOMATIC, ETH_APPL_CONST) pQueRx =
                                                         ETH_CFG_GET_PTR_TO_QUERXCFG_VED(QueRxIdx);
  ETH_FRAME_CONST_BDRXIDX( pQueRx)
  /* get size of one Rx buffer */
  uint16 BufRxSize = pQueRx->CtrlRxBufLenByte;
  uint16 BdRxIdx;
  P2VAR(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) BufAddr;

  DBG_ETH_BDRINITBDRXQUEUE_ENTRY(CtrlIdx,QueRxIdx);

  TS_PARAM_UNUSED(CtrlIdx);

  /* Initialize the internal data struct for this rx queue. */
  ETH_BDRRX_ASSERTBOUND_SIZE_INDINFO( QueRxIdx);
  Eth_BdrRxIndInfo[QueRxIdx].QueRxIdx = QueRxIdx;
  Eth_BdrRxIndInfo[QueRxIdx].CtrlIdx = CtrlIdx;
#if (ETH_GETCOUNTERVALUES_SUPPORT == STD_ON)
  Eth_BdrRxIndInfo[QueRxIdx].DropMc = 0U;
#endif /* (ETH_GETCOUNTERVALUES_SUPPORT == STD_ON) */
#if (ETH_BDRRX_RETRANS == STD_ON)
  ETH_RX_ENTER_EXCLUSIVE_AREA_0();
  Eth_BdrRxIndInfo[QueRxIdx].ReTxTrig = FALSE;
  /* Set the index for next free buf desc at first begin of buf queue. */
  Eth_BdrRxNxtFreeRxBD[QueRxIdx] = BdRxIdxStart;
  ETH_BDRRX_ASSERTBOUND_SIZE_NXTFREERXBD( QueRxIdx);
  ETH_RX_EXIT_EXCLUSIVE_AREA_0();
#endif /* (ETH_BDRRX_RETRANS == STD_ON) */

  /* initialize all buffer descriptor */
  for( BdRxIdx = BdRxIdxStart; BdRxIdx < BdRxIdxEnd; BdRxIdx++ )
  {
#if (ETH_BDRRX_RETRANS == STD_ON)
    /* At the begin the BufRxIdx is always equal to BdRxIdx. */
    Eth_BdrRxBdBufIdxMap[BdRxIdx] = BdRxIdx;
    ETH_BDRRX_ASSERTBOUND_SIZE_BDBUFIDXMAP( BdRxIdx);
#endif /* (ETH_BDRRX_RETRANS == STD_ON) */
    /* get start address of actual buffer. */
    BufAddr = Eth_BdrRxGetBufAddrByBdRxIdx( CtrlIdx, QueRxIdx, BdRxIdx);
    /* init the buffer descriptor */
#if (ETH_MULTI_RX_BUFFER_FRAME_SUPPORT == STD_ON)
    /* the size of last buffer should be 1536 bytes to avoid frame wrapping */
    if( (pQueRx->MultiRxBuf == TRUE) && ((BdRxIdx + 1U) == BdRxIdxEnd) )
    {
      BufRxSize = ETH_ETHFRAME_LEN_MAX_ALIGN;
    }
#endif /* (ETH_MULTI_RX_BUFFER_FRAME_SUPPORT == STD_ON) */
    Eth_MacFpLst[pCtrl->MacFpLstIdx].MacInitRxBdFp( CtrlIdx, QueRxIdx, BdRxIdx, BufAddr, BufRxSize);
  }
  DBG_ETH_BDRINITBDRXQUEUE_EXIT(CtrlIdx,QueRxIdx);
  return;
}

FUNC_P2VAR(Eth_DataType, AUTOMATIC, ETH_CODE) Eth_BdrRxGetBufAddrByBdRxIdx
(
  const uint8 CtrlIdx,
  const uint8 QueRxIdx,
  const uint16 BdRxIdx
)
{
#if (ETH_BDRRX_RETRANS == STD_ON)
  const uint16 BufRxIdx = Eth_BdrRxBdBufIdxMap[BdRxIdx];
#else /* (ETH_BDRRX_RETRANS == STD_ON) */
  /* The buf rx idx is always equal to buf desc rx idx. */
  const uint16 BufRxIdx = BdRxIdx;
#endif /* (ETH_BDRRX_RETRANS == STD_ON) */
  P2VAR(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) BufAddr;

  DBG_ETH_BDRRXGETBUFADDRBYBDRXIDX_ENTRY(CtrlIdx,QueRxIdx,BdRxIdx);

#if (ETH_BDRRX_RETRANS == STD_ON)
  ETH_BDRRX_ASSERTBOUND_SIZE_BDBUFIDXMAP( BdRxIdx);
#endif /* (ETH_BDRRX_RETRANS == STD_ON) */

  BufAddr = Eth_BdrRxGetBufAddrByBufRxIdx( CtrlIdx, QueRxIdx, BufRxIdx);

  DBG_ETH_BDRRXGETBUFADDRBYBDRXIDX_EXIT(BufAddr,CtrlIdx,QueRxIdx,BufRxIdx);

  return BufAddr;
}
/* Deviation MISRAC2012-2 <+4> */
FUNC_P2VAR(Eth_DataType, AUTOMATIC, ETH_CODE) Eth_BdrRxGetBufAddrByBufRxIdx
(
  const uint8 CtrlIdx,
  const uint8 QueRxIdx,
  const uint16 BufRxIdx
)
{
  CONSTP2CONST(Eth_QueRxCfgType, AUTOMATIC, ETH_APPL_CONST) pQueRx =
                                                         ETH_CFG_GET_PTR_TO_QUERXCFG_VED(QueRxIdx);
  /* get size of one Rx buffer */
  const uint32 BufRxSize = pQueRx->CtrlRxBufLenByte;
  P2VAR(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) BufStartAddr;
  P2VAR(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) BufAddr;
  uint16 BufRxIdxRel;

  DBG_ETH_BDRRXGETBUFADDRBYBUFRXIDX_ENTRY(CtrlIdx,QueRxIdx,BufRxIdx);

  TS_PARAM_UNUSED( CtrlIdx );
  /* Convert internal buffer idx to relative buffer idx (started from the offset for this ctrl) */
  ETH_FRAME_BUFRXIDX_CONV_REL( pQueRx, BufRxIdx, BufRxIdxRel );
  /* Get start address of Rx buffers */
  BufStartAddr = &Eth_MemSecLst[pQueRx->BufRxMemSecIdx][pQueRx->OffsetBufRx];
  /* Calculate the address */
  BufAddr = &BufStartAddr[(BufRxSize * (uint32) BufRxIdxRel)];

  DBG_ETH_BDRRXGETBUFADDRBYBUFRXIDX_EXIT(BufAddr,CtrlIdx,QueRxIdx,BufRxIdx);

  return BufAddr;
}

#if (ETH_GLOBAL_TIME_SUPPORT == STD_ON) || (ETH_BDRRX_RETRANS == STD_ON)
FUNC_P2VAR(Eth_MacRxInfoType, AUTOMATIC, ETH_CODE) Eth_FrameBufRxGetRxInfo
(
  uint8 CtrlIdx,
  P2CONST(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) pData
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  ETH_FRAME_CONST_QUERXIDX(pCtrl)
  P2VAR(Eth_MacRxInfoType, AUTOMATIC, ETH_APPL_DATA) pBdRxInfo = NULL_PTR;
  uint8 QueRxIdx;

  DBG_ETH_FRAMEBUFRXINGRESSTSGETRXBDIDX_ENTRY(CtrlIdx,pData,QueRxIdxPtr);

  /* Search for the DataPtr to get the QueRxIdx */
  for( QueRxIdx = QueRxIdxStart; QueRxIdx < QueRxIdxEnd; QueRxIdx ++)
  {
    P2VAR(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) DataPtrTmp;

    ETH_BDRRX_ASSERTBOUND_SIZE_INDINFO( QueRxIdx);
    ETH_AtomicAssignPointer( DataPtrTmp, Eth_BdrRxIndInfo[QueRxIdx].pData);
    if(DataPtrTmp == pData)
    {
      /* The provided data pointer is valid and rx queue was found. */
      pBdRxInfo = &Eth_BdrRxIndInfo[QueRxIdx];
      break;
    }
  }
#if (ETH_DEV_ERROR_DETECT == STD_ON)
  if(QueRxIdx == QueRxIdxEnd)
  {
    ETH_DET_REPORT_ERROR(ETH_GETINGRESSTIMESTAMP_SVCID, ETH_E_INV_PARAM);
  }
#endif /* ETH_DEV_ERROR_DETECT  */

  DBG_ETH_FRAMEBUFRXINGRESSTSGETRXBDIDX_EXIT(RxBdIdx,CtrlIdx,pData,QueRxIdxPtr);

  return pBdRxInfo;
}
#endif /* (ETH_GLOBAL_TIME_SUPPORT == STD_ON) || (ETH_BDRRX_RETRANS == STD_ON) */

#if (ETH_BDRRX_RETRANS == STD_ON)
FUNC(void, ETH_CODE) Eth_FrameBufRxBufRelease
(
  const uint8 CtrlIdx,
  const uint8 QueRxIdx,
  const uint16 BufRxIdx
)
{
  /* This function must be always called inside a critical section. */
  const uint16 BdRxIdx = Eth_BdrRxNxtFreeRxBD[QueRxIdx];

  ETH_BDRRX_ASSERTBOUND_SIZE_NXTFREERXBD( QueRxIdx);
  /* The Eth_BdrRxNxtFreeRxBD[] shows always to the next free buf desc. Therefore the linked buf is
   * invalid. We link the provided buf to this buf desc and call Eth_BdrBdRxClear(). This results
   * that the next free buf desc is linked to provided buf and add to the empty list of the eth
   * controller.
   */
  Eth_BdrRxBdBufIdxMap[BdRxIdx] = BufRxIdx;
  ETH_BDRRX_ASSERTBOUND_SIZE_BDBUFIDXMAP( BdRxIdx);

  Eth_BdrBdRxClear( CtrlIdx, QueRxIdx, BdRxIdx, BdRxIdx);
  return;
}

#endif /* (ETH_BDRRX_RETRANS == STD_ON) */

FUNC(boolean, ETH_CODE) Eth_BdrProcessRxFrame
(
  const uint8 CtrlIdx,
  CONSTP2VAR(Eth_MacRxInfoType, AUTOMATIC, ETH_APPL_DATA) pRxInfo
)
{
  uint8 QueRxIdx = pRxInfo->QueRxIdx;
  uint16 FrameLen;
  P2VAR(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) BufAddr;
  boolean BCFrame;
  boolean RetVal = FALSE;

  DBG_ETH_BDRPROCESSRXFRAME_ENTRY(CtrlIdx,QueRxIdx,pRxInfo);

  FrameLen = pRxInfo->FrameLen;

  /* check for valid frame len and remove header len */
  if( FrameLen < ETH_MAC_ETHFRAME_HEADER_LEN )
  {
    FrameLen = 0U;
  }
#if (ETH_MULTI_RX_BUFFER_FRAME_SUPPORT == STD_ON)
  /* ensure that frame is not bigger than max frame size */
  else if( FrameLen > ETH_MAC_ETHFRAME_RX_BUF_LEN_MAX )
  {
    FrameLen = ETH_MAC_ETHFRAME_RX_PAYLOAD_LEN_MAX + ETH_MAC_ETHFRAME_TYPE_LEN;
  }
#endif /*(ETH_MULTI_RX_BUFFER_FRAME_SUPPORT == STD_ON)*/
  else
  {
    FrameLen -= ETH_MAC_ETHFRAME_RX_OVERHEAD_LEN;
  }

  /* RxBdIdx is equal to BufRxIdx */
  BufAddr = Eth_BdrRxGetBufAddrByBdRxIdx( CtrlIdx, QueRxIdx, pRxInfo->BdIdx);
  /* Consider offset of the header */
  ETH_MAC_CONSIDER_BUF_HEADER_RX(BufAddr);
  /* Check if physical address is multicast and located in pool and stop processing the frame if
   * not. The frame will be discarded after returning from function.
   */
#if (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON)
  /* Start of destination MAC address is at the beginning of the buffer, so we can pass BufAddr */
  if ( Eth_BdrAssertPhysAddrRxFrame( CtrlIdx, pRxInfo, BufAddr))
#endif /* (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON) */
  {
    CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
    P2VAR(Eth_DataType,AUTOMATIC,ETH_APPL_DATA) pData= &BufAddr[ETH_MAC_ETHFRAME_TYPE_OFFSET];

#if( ETH_RXUSERCALLOUTF_SUPPORT == STD_ON)
    if( Eth_BdrRxUserCallout(pRxInfo, &pData, &FrameLen))
#endif /* ( ETH_RXUSERCALLOUTF_SUPPORT == STD_ON) */
    {
      /* Retrieve the frame type from the buffer (consider network byte order big endian) */
      const Eth_FrameType FrameType =((uint16)(((uint16)pData[0U])<<8U)) + ( (uint16)pData[1U]);

      BCFrame = (ETH_MAC_FRAMERX_BROADCAST == pRxInfo->FrameRxType);
      /* Move data pointer after EtherType. */
      pData = &pData[ETH_MAC_ETHFRAME_TYPE_LEN];
      ETH_BDRRX_SUB_SAVE( FrameLen, ETH_MAC_ETHFRAME_TYPE_LEN);
      ETH_BDRRX_ASSERTBOUND_SIZE_INDINFO( QueRxIdx);
      /* Store the buffer address (used for the Eth_GetIngressTimeStamp() and Eth_Retransmit()) */
      ETH_AtomicAssignPointer( Eth_BdrRxIndInfo[QueRxIdx].pData, pData);
      /* Call the upper layer notification function */
      EthIf_RxIndication( pCtrl->EthIfPhysCtrlIdx,
                          FrameType,
                          BCFrame,
                          &BufAddr[ETH_PHY_ADDRESS_LEN],
                          pData,
                          FrameLen
                        );
    }
    RetVal = TRUE;
#if (ETH_GLOBAL_TIME_SUPPORT == STD_ON)
#if (ETH_DEV_ERROR_DETECT == STD_ON)
    /* Reset the actual pData (only needed for DET check) */
    ETH_AtomicAssignPointer( Eth_BdrRxIndInfo[QueRxIdx].pData, NULL_PTR);
#endif /* ETH_DEV_ERROR_DETECT  */
#endif /* (ETH_GLOBAL_TIME_SUPPORT == STD_ON) */
  }

  DBG_ETH_BDRPROCESSRXFRAME_EXIT(RetVal,CtrlIdx,QueRxIdx,pRxInfo);

  return RetVal;
}

#if (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON)
FUNC(boolean, ETH_CODE) Eth_BdrAssertPhysAddrRxFrame
(
  uint8 CtrlIdx,
  P2VAR(Eth_MacRxInfoType, AUTOMATIC, ETH_APPL_DATA) pRxInfo,
  P2CONST(uint8, AUTOMATIC, ETH_APPL_DATA) PhysAddrPtr
)
{
  boolean Ret;

  DBG_ETH_BDRASSERTPHYSADDRRXFRAME_ENTRY(CtrlIdx,pRxInfo,PhysAddrPtr);

  if( pRxInfo->FrameRxType == ETH_MAC_FRAMERX_MULTICAST)
  {
    Ret = Eth_AddrFiltCheckPhysAddrPool( CtrlIdx, PhysAddrPtr);
#if (ETH_GETCOUNTERVALUES_SUPPORT == STD_ON)
    if( ! Ret)
    {
      /* Multicast frame will be dropped, increment drop counter. */
      Eth_BdrRxIndInfo[pRxInfo->QueRxIdx].DropMc++;
    }
#endif /* (ETH_GETCOUNTERVALUES_SUPPORT == STD_ON) */
  }
  else
  {
    Ret = TRUE;
  }

  DBG_ETH_BDRASSERTPHYSADDRRXFRAME_EXIT(Ret,CtrlIdx,pRxInfo,PhysAddrPtr);

  return Ret;
}
#endif /* (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON) */


#if (ETH_ENABLE_RX_IRQ_CALLOUT_SUPPORT == STD_ON)
FUNC(void, ETH_CODE) Eth_FrameSetRxInterruptUsercalloutMode
(
  const uint8 CtrlIdx,
  const uint8 QueRxIdx,
  const Eth_ModeType Mode
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);

  DBG_ETH_FRAMESETRXINTERRUPTUSERCALLOUTMODE_ENTRY(CtrlIdx,QueRxIdx,Mode);

  Eth_MacFpLst[pCtrl->MacFpLstIdx].MacSetRxIrqModeFp( CtrlIdx, QueRxIdx, Mode);

  DBG_ETH_FRAMESETRXINTERRUPTUSERCALLOUTMODE_EXIT(CtrlIdx,QueRxIdx,Mode);
}
#endif /* (ETH_ENABLE_RX_IRQ_CALLOUT_SUPPORT == STD_ON) */

#if (ETH_GETCOUNTERVALUES_SUPPORT == STD_ON)
FUNC(void, ETH_CODE) Eth_BdrRxGetCounterValues
(
  const uint8 CtrlIdx,
  CONSTP2VAR(Eth_CounterType, AUTOMATIC, EBSTUBS_APPL_DATA) pCounter
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  ETH_FRAME_CONST_QUERXIDX( pCtrl)
  uint8 QueRxIdx;

  DBG_ETH_BDRRXGETCOUNTERVALUES_ENTRY(CtrlIdx,pCounter);

  pCounter->HwDepCtr0 = 0U;
  for( QueRxIdx = QueRxIdxStart; QueRxIdx < QueRxIdxEnd; QueRxIdx ++)
  {
    ETH_BDRRX_ASSERTBOUND_SIZE_INDINFO( QueRxIdx);
    pCounter->HwDepCtr0 += Eth_BdrRxIndInfo[QueRxIdx].DropMc;
  }
  DBG_ETH_BDRRXGETCOUNTERVALUES_EXIT(CtrlIdx,pCounter);
  return;
}
#endif /* (ETH_GETCOUNTERVALUES_SUPPORT == STD_ON) */


#define ETH_STOP_SEC_CODE
#include <Eth_MemMap.h>
/*==================[internal function definitions]=========================*/
#define ETH_START_SEC_CODE
#include <Eth_MemMap.h>

static FUNC(void, ETH_CODE) Eth_BdrBdRxClear
(
  uint8 CtrlIdx,
  uint8 QueRxIdx,
  uint16 BdIdxStart,
  uint16 BdIdxLast
)
{
  /* In case of re-transmission this function must be always called inside a critical section
   * because of access of Eth_BdrRxNxtFreeRxBD().
   */
  CONSTP2CONST(Eth_CtrlType,AUTOMATIC,ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL_VED(CtrlIdx);
  CONSTP2CONST(Eth_QueRxCfgType, AUTOMATIC, ETH_APPL_CONST) pQueRx =
                                                         ETH_CFG_GET_PTR_TO_QUERXCFG_VED(QueRxIdx);
  uint16 BdIdx;
  uint16 BdIdxEndLoop;

  BdIdx = BdIdxStart;
  /* calculate the end of the loop (next idx of BdIdxEnd) */
  BdIdxEndLoop = BdIdxLast;
  ETH_MAC_BDRX_IDX_INC( pQueRx, BdIdxEndLoop );

  do
  {
    uint16 BdIdxClr = BdIdx;
#if (ETH_BDRRX_RETRANS == STD_ON)
    /* Use the next free buffer descriptor with the provided buffers. Therefore link the actual
     * buffer to next free buffer descriptor.
     */
    BdIdxClr = Eth_BdrRxNxtFreeRxBD[QueRxIdx];
    ETH_BDRRX_ASSERTBOUND_SIZE_NXTFREERXBD( QueRxIdx);

    Eth_BdrRxBdBufIdxMap[BdIdxClr] = Eth_BdrRxBdBufIdxMap[BdIdx];
    ETH_BDRRX_ASSERTBOUND_SIZE_BDBUFIDXMAP( BdIdxClr);
    ETH_BDRRX_ASSERTBOUND_SIZE_BDBUFIDXMAP( BdIdx);
    /* Move index to the next free Rx buf desc. */
    ETH_MAC_BDRX_IDX_INC( pQueRx, Eth_BdrRxNxtFreeRxBD[QueRxIdx] );
#endif /* (ETH_BDRRX_RETRANS == STD_ON) */

    Eth_MacFpLst[pCtrl->MacFpLstIdx].MacBdRxClearFp( CtrlIdx, QueRxIdx, BdIdxClr);
    ETH_MAC_BDRX_IDX_INC( pQueRx, BdIdx );

  } while( BdIdx != BdIdxEndLoop );

  return;
}

#if (ETH_PRECONDITION_ASSERT_ENABLED == STD_ON)
static FUNC(void, ETH_CODE) Eth_BdrRxClearAllBufferDet
(
  const uint8 CtrlIdx,
  const uint8 QueRxIdx
)
{
  CONSTP2CONST(Eth_QueRxCfgType, AUTOMATIC, ETH_APPL_CONST) pQueRx =
                                                 ETH_CFG_GET_PTR_TO_QUERXCFG_VED(QueRxIdx);
  uint16 BufRxIdxEnd;
  uint16 BufRxNo;
  uint16 BufRxIdxStart;

  BufRxNo = pQueRx->RxBufTotal;
  /* Get the start index (first idx) and end index (last idx + 1) of the Rx buffer */
  BufRxIdxStart = pQueRx->OffsetBufRxIdx;
  BufRxIdxEnd = BufRxIdxStart + BufRxNo;
  /* The release of buffer must be always done inside critical section. */
  ETH_RX_ENTER_EXCLUSIVE_AREA_0();
  /* Discard all buffers and exit loop */
  Eth_BdrBdRxClear( CtrlIdx, QueRxIdx, BufRxIdxStart, (BufRxIdxEnd - 1U) );
  ETH_RX_EXIT_EXCLUSIVE_AREA_0();
  ETH_DET_REPORT_ERROR(ETH_RECEIVE_SVCID, ETH_E_FRAMES_LOST);
  return;
}
#endif /* (ETH_PRECONDITION_ASSERT_ENABLED == STD_ON) */

static FUNC(boolean, ETH_CODE) Eth_BdrRxFramReceiv
(
  const uint8 CtrlIdx,
  CONSTP2VAR(Eth_MacRxInfoType, AUTOMATIC, ETH_APPL_DATA) pRxInfo
)
{
  const uint8 QueRxIdx = pRxInfo->QueRxIdx;
  boolean ValidFramRec;

#if (ETH_BDRRX_RETRANS == STD_ON)
  ETH_BDRRX_ASSERTBOUND_SIZE_INDINFO( QueRxIdx);
  /* Reset the re-transmission flag and store the rx buf index. */
  Eth_BdrRxIndInfo[QueRxIdx].ReTxTrig = FALSE;
  Eth_BdrRxIndInfo[QueRxIdx].BufRxIdx = Eth_BdrRxBdBufIdxMap[pRxInfo->BdIdx];
  ETH_BDRRX_ASSERTBOUND_SIZE_BDBUFIDXMAP( pRxInfo->BdIdx);
#endif /* (ETH_BDRRX_RETRANS == STD_ON) */
  /* Process received frame. */
  ValidFramRec = ETH_BDR_PROCESSRXFRAME( CtrlIdx, pRxInfo );

#if (ETH_BDRRX_RETRANS == STD_ON)
  if( Eth_BdrRxIndInfo[QueRxIdx].ReTxTrig)
  {
    /* A re-transmission was triggered, no buffer descriptor can be cleared. */
  }
  else
#endif /* (ETH_BDRRX_RETRANS == STD_ON) */
  {
    /* No re-transmission was triggered, thus clear the buffer descriptor. */
    /* The release of buffer must be always done inside critical section. */
    ETH_RX_ENTER_EXCLUSIVE_AREA_0();
    Eth_BdrBdRxClear( CtrlIdx, QueRxIdx, pRxInfo->BdIdx, pRxInfo->BdIdxLUsd );
    ETH_RX_EXIT_EXCLUSIVE_AREA_0();
  }
  return ValidFramRec;
}

#if( ETH_RXUSERCALLOUTF_SUPPORT == STD_ON)
/* !LINKSTO Eth.EB.EthIngressFifoUserCallout1, 1 */
/* !LINKSTO Eth.EB.EthIngressFifoUserCallout2, 1 */
/* !LINKSTO Eth.EB.RxUserCallout.dsn.CallUserCallout, 1 */
/* !LINKSTO Eth.EB.RxUserCallout.dsn.ContinueProcessing1, 1 */
/* !LINKSTO Eth.EB.RxUserCallout.dsn.ContinueProcessing2, 1 */
/* Deviation MISRAC2012-3 <START> */
static FUNC(boolean, ETH_CODE) Eth_BdrRxUserCallout
(
  CONSTP2VAR(Eth_MacRxInfoType, AUTOMATIC, ETH_APPL_DATA) pRxInfo,
  P2VAR(P2VAR(Eth_DataType, TYPEDEF, ETH_APPL_DATA), AUTOMATIC, ETH_APPL_DATA) pData,
  P2VAR(uint16, AUTOMATIC, ETH_APPL_DATA) pLen
)
/* Deviation MISRAC2012-3 <STOP> */
{
  const uint8 QueRxIdx = pRxInfo->QueRxIdx;
  CONSTP2CONST(Eth_QueRxCfgType, AUTOMATIC, ETH_APPL_CONST) pQueRx =
                                                   ETH_CFG_GET_PTR_TO_QUERXCFG_VED(QueRxIdx);
  const uint8 CtrlIdx = pRxInfo->CtrlIdx;
  Std_ReturnType RetUC;
  boolean IsMgmtFrameOnly = FALSE;
  boolean CallRxInd = FALSE;
#if (ETH_DEV_ERROR_DETECT == STD_ON)
  const uint16 BufSize = pQueRx->CtrlRxBufLenByte;
  /* Calculate the end of the buffer (consider multi buffers and offset of pData pointer). */
  uint16 BufEnd = ((((*pLen)+ETH_MAC_ETHFRAME_RX_OVERHEAD_LEN+BufSize - 1U) / BufSize) * BufSize)
                   - ETH_MAC_ETHFRAME_RX_OVERHEAD_LEN;
  P2VAR(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) pDataOrig = *pData;
#endif /* ETH_DEV_ERROR_DETECT  */

  if( pQueRx->UsrCalloutFpIdx != ETH_BDRRX_USRCALLOUT_NONE)
  {
    RetUC = (*Eth_CtrlConfigIngressFifoUserCallout_FpList[pQueRx->UsrCalloutFpIdx])
                                                       ( CtrlIdx,
                                                         pRxInfo->BdIdx - pQueRx->OffsetBufRxIdx,
                                                         pData,
                                                         pLen,
                                                         &IsMgmtFrameOnly
                                                       );
#if (ETH_DEV_ERROR_DETECT == STD_ON)
    /* Check output parameter:
     * - Length must be at least 2 (for accessing EthType).
     * - Data pointer should be not before origin data pointer
     * - Calculated end of frame should be inside rx buffer
     */
    if( (*pLen < 2U) || ((*pData) < pDataOrig) || ((&((*pData)[*pLen])) > &(pDataOrig[BufEnd])) )
    {
      ETH_DET_REPORT_ERROR(ETH_RECEIVE_SVCID, ETH_E_INV_PARAM);
    }
    else
#endif /* ETH_DEV_ERROR_DETECT  */
    if(( E_OK == RetUC) && (! IsMgmtFrameOnly))
    {
      CallRxInd = TRUE;
    }
    else
    {
      ;
    }
  }
  else
  {
    CallRxInd = TRUE;
  }
  return CallRxInd;
}
#endif /* ( ETH_RXUSERCALLOUTF_SUPPORT == STD_ON) */


#define ETH_STOP_SEC_CODE
#include <Eth_MemMap.h>
/*==================[end of file]===========================================*/

