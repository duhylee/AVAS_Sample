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
#define ETH_NO_CFGCLASSMIX_REQUIRED   /* no PBcfg symbolic ids required */

#include <Eth_GemRegister.h>

#include <Eth_Irq.h>
#include <Eth_Int.h>           /* internal module API and DET macro */
#include <Eth_Frame.h>         /* Frame handling functions */
#include <Eth_Version.h>       /* Module Version Info */
#include <Eth_Api.h>           /* Module public API */
#include <Eth_Mac.h>           /* helper function for ISR */
#include <Eth_Frame.h>
#include <Eth_Trace.h>         /* debug and trace macros; must be last */

#if (ETH_ENABLE_IRQ_CALLOUT == STD_ON)
#include <Eb_Intgr_Eth_IrqUserCallout.h> /* User call out functions for rx and tx interrupts */
#endif /* (ETH_ENABLE_IRQ_CALLOUT == STD_ON) */

#if (ETH_QOS_SUPPORT == STD_ON)
#include <Eth_BdrInt.h>        /* for prio frame queue handling */
#endif /* (ETH_QOS_SUPPORT == STD_ON) */


/*==================[version check]=========================================*/

/*==================[macros]================================================*/

#define ETH_IRQ_MAX_ISR_LOOPS         32U

/*==================[type definitions]======================================*/

/*==================[external function declarations]========================*/

/*==================[internal function declarations]========================*/
#define ETH_START_SEC_CODE
#include <Eth_MemMap.h>

#if (ETH_ENABLE_IRQ_ANY == STD_ON)
/** \brief Tx and Rx interrupt handler
*
* This function checks if a Tx or Rx interrupt was arisen and call sub functions for processing
* the interrupt.
*
* \param[in] CtrlInstIdx Controller instance index.
* \param[in] HwQueIdx Hardware queue index.
*/
static FUNC(void, ETH_CODE) Eth_TxRxIrqHdlr
(
  const Eth_CtrlInstIdxType CtrlInstIdx,
  const Eth_HwQueRxType HwQueIdx
);
#endif /* (ETH_ENABLE_IRQ_ANY == STD_ON) */

#if (ETH_ENABLE_RX_IRQ_ANY == STD_ON)
/** \brief Rx interrupt handler
*
* This function checks if the interrupt event was arisen and perform handling of received frames.
*
* \param[in] CtrlIdx Controller index.
*/
static FUNC(void, ETH_CODE) Eth_RxIrqHdlr( uint8 CtrlIdx);
#if (ETH_QOS_SUPPORT == STD_ON)
/** \brief Rx prio interrupt handler
*
* This function checks if the interrupt event was arisen in priority queue and perform handling of
* received frames.
*
* \param[in] CtrlIdx Controller index.
* \param[in] IrqQueRxIdx QueRxIdx where the interrupt is arisen
*/
static FUNC(void, ETH_CODE) Eth_RxIrqHdlrPrio
(
  const uint8 CtrlIdx,
  const uint8 IrqQueRxIdx,
  const Eth_HwQueRxType HwQueIdx
);
#endif /* (ETH_QOS_SUPPORT == STD_ON) */
#endif /* (ETH_ENABLE_RX_IRQ_ANY == STD_ON) */

#if (ETH_ENABLE_TX_IRQ_ANY == STD_ON)
/** \brief Tx interrupt handler
*
* This function checks if the interrupt event was arisen and perform handling of transmission
* confirmation.
*
* \param[in] CtrlIdx Controller index.
*/
static FUNC(void, ETH_CODE) Eth_TxIrqHdlr
(
  const uint8 CtrlIdx
);
#if (ETH_QOS_SUPPORT == STD_ON)
/** \brief Tx prio interrupt handler
*
* This function checks if the interrupt event was arisen in priority queue and perform handling of
* transmission confirmation.
*
* \param[in] CtrlIdx Controller index.
* \param[in] IrqQueTxBdIdx Queue tx buffer descriptor index where interrupt is arisen
*/
static FUNC(void, ETH_CODE) Eth_TxIrqHdlrPrio
(
  const uint8 CtrlIdx,
  const uint8 IrqQueTxBdIdx,
  const Eth_HwQueRxType HwQueIdx
);
#endif /* (ETH_QOS_SUPPORT == STD_ON) */
#endif /* (ETH_ENABLE_TX_IRQ_ANY == STD_ON) */

#define ETH_STOP_SEC_CODE
#include <Eth_MemMap.h>
/*==================[external constants]====================================*/

/*==================[internal constants]====================================*/

/*==================[external data]=========================================*/

/*==================[internal data]=========================================*/

/*==================[external function definitions]=========================*/
#define ETH_START_SEC_CODE
#include <Eth_MemMap.h>

#if (ETH_ENABLE_IRQ_ANY == STD_ON)

#if (ETH_HW_CTRL_INST_NO > 1U)
/* Some GEM sub-derivates do not have a second Eth controller,
 * so the function is skipped for code coverage
 */
/* CHECK: NOPARSE */
ISR( Eth_TxRxIrqHdlr_Ctrl1_q0)
{
  Eth_TxRxIrqHdlr( 1U, ETH_HWQUERX_BESTEFFORT );
}

#if (ETH_QOS_SUPPORT == STD_ON)
ISR(Eth_TxRxIrqHdlr_Ctrl1_q1)
{
  Eth_TxRxIrqHdlr( 1U, ETH_HWQUERX_1 );
}

ISR(Eth_TxRxIrqHdlr_Ctrl1_q2)
{
  Eth_TxRxIrqHdlr( 1U, ETH_HWQUERX_2 );
}
#endif /* (ETH_QOS_SUPPORT == STD_ON) */
/* CHECK: PARSE */
#endif /* (ETH_HW_CTRL_INST_NO > 1U) */

ISR( Eth_TxRxIrqHdlr_Ctrl0_q0)
{
  Eth_TxRxIrqHdlr( 0U, ETH_HWQUERX_BESTEFFORT );
}

#if (ETH_QOS_SUPPORT == STD_ON)
ISR(Eth_TxRxIrqHdlr_Ctrl0_q1)
{
  Eth_TxRxIrqHdlr( 0U, ETH_HWQUERX_1 );
}

ISR(Eth_TxRxIrqHdlr_Ctrl0_q2)
{
  Eth_TxRxIrqHdlr( 0U, ETH_HWQUERX_2 );
}
#endif /* (ETH_QOS_SUPPORT == STD_ON) */
#endif /* (ETH_ENABLE_IRQ_ANY == STD_ON) */

#define ETH_STOP_SEC_CODE
#include <Eth_MemMap.h>
/*==================[internal function definitions]=========================*/
#define ETH_START_SEC_CODE
#include <Eth_MemMap.h>

#if (ETH_ENABLE_IRQ_ANY == STD_ON)
static FUNC(void, ETH_CODE) Eth_TxRxIrqHdlr
(
  const Eth_CtrlInstIdxType CtrlInstIdx,
  const Eth_HwQueRxType HwQueIdx
)
{
  const uint8              CtrlIdx          = Eth_GemCtrlInstIdxArray[CtrlInstIdx];
  CONSTP2CONST( Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST)
                     pCtrl            = ETH_CFG_GET_PTR_TO_CTRL( CtrlIdx);
  uint32             CountISRMax      = ETH_IRQ_MAX_ISR_LOOPS;
#if (ETH_ENABLE_RX_IRQ_ANY == STD_ON)
  uint8 IrqQueRxIdx;
#endif /* (ETH_ENABLE_RX_IRQ_ANY == STD_ON) */
#if (ETH_ENABLE_TX_IRQ_ANY == STD_ON)
  uint8 IrqQueTxBdIdx;
#endif /* (ETH_ENABLE_TX_IRQ_ANY == STD_ON) */

  DBG_ETH_GEMTXRXIRQHDLR_ENTRY(CtrlIdx);

  ETH_GEM_ASSERTBOUND_SIZE_CTRLINSTIDXARRAY( CtrlInstIdx);
  do
  {
#if (ETH_ENABLE_RX_IRQ_ANY == STD_ON)
    if( HwQueIdx == ETH_HWQUERX_BESTEFFORT )
    {
      /* Check if interrupt for rx best effort queue is set and clear it. */
      if( Eth_MacFpLst[pCtrl->MacFpLstIdx].MacIsRxIrqFlagSetFp( CtrlIdx))
      {
        /* Clear the interrupt flag and store queue */
        Eth_MacFpLst[pCtrl->MacFpLstIdx].MacClearRxIrqFlagFp( CtrlIdx);
        IrqQueRxIdx = pCtrl->QueRxBeIdx;
      }
      else
      {
        IrqQueRxIdx = ETH_FRAME_QUE_RX_IDX_NONE;
      }
    }
#if (ETH_QOS_SUPPORT == STD_ON)
    else
    {
      /* Check for which prio Rx HW queue the Irq is set (best effort queue is skipped). */
      IrqQueRxIdx =
                Eth_MacFpLst[ pCtrl->MacFpLstIdx].MacIsPrioRxIrqGetQueRxIdxFp( CtrlIdx, HwQueIdx);

      if( IrqQueRxIdx != ETH_FRAME_QUE_RX_IDX_NONE)
      {
        /* Clear the interrupt flag */
        Eth_MacFpLst[pCtrl->MacFpLstIdx].MacClearPrioRxIrqFlagFp( CtrlIdx, HwQueIdx);
      }
    }
#endif /*(ETH_QOS_SUPPORT == STD_ON)*/
#endif /* (ETH_ENABLE_RX_IRQ_ANY == STD_ON) */

#if (ETH_ENABLE_TX_IRQ_ANY == STD_ON)
    if( HwQueIdx == ETH_HWQUERX_BESTEFFORT )
    {
      /* Check if interrupt for tx best effort queue is set and clear it. */
      if( Eth_MacFpLst[pCtrl->MacFpLstIdx].MacIsTxIrqFlagSetFp( CtrlIdx) )
      {
        Eth_MacFpLst[pCtrl->MacFpLstIdx].MacClearTxIrqFlagFp( CtrlIdx);
        IrqQueTxBdIdx = pCtrl->QueTxBdBeIdx;
      }
      else
      {
        IrqQueTxBdIdx = ETH_FRAME_QUE_TX_BD_IDX_NONE;
      }
    }
#if (ETH_QOS_SUPPORT == STD_ON)
    else
    {
      /* Check for which Tx HW queue the Irq is set (best effort queue was already checked). */
      IrqQueTxBdIdx =
              Eth_MacFpLst[ pCtrl->MacFpLstIdx].MacIsPrioTxIrqGetQueTxBdIdxFp( CtrlIdx, HwQueIdx);

      if( IrqQueTxBdIdx != ETH_FRAME_QUE_TX_BD_IDX_NONE)
      {
        /* Clear the interrupt flag */
        Eth_MacFpLst[pCtrl->MacFpLstIdx].MacClearPrioTxIrqFlagFp( CtrlIdx, HwQueIdx);
      }
    }
#endif /*(ETH_QOS_SUPPORT == STD_ON)*/
#endif /* (ETH_ENABLE_TX_IRQ_ANY == STD_ON) */
#if (STD_ON == ETH_DEV_ERROR_DETECT)
  {
    Eth_ModeType       CtrlMode;
    TS_AtomicAssign8( CtrlMode, Eth_CtrlMode[ CtrlIdx]);

    if (CtrlMode != ETH_MODE_ACTIVE)
    {
      ETH_DET_REPORT_ERROR( ETH_RXIRQHDLR_SVCID, ETH_E_INV_MODE);
    }
    else
    {
#endif /* ETH_DEV_ERROR_DETECT  */

#if (ETH_ENABLE_RX_IRQ_ANY == STD_ON)
    if( HwQueIdx == ETH_HWQUERX_BESTEFFORT )
    {
      if( IrqQueRxIdx != ETH_FRAME_QUE_RX_IDX_NONE)
      {
        Eth_RxIrqHdlr( CtrlIdx);
      }
    }
#if (ETH_QOS_SUPPORT == STD_ON)
    else
    {
      /* Call of Rx prio queue handling. The check of if irq was triggered (IsRxIrqFLagSet) is
      * done inside this function.
      */
      Eth_RxIrqHdlrPrio( CtrlIdx, IrqQueRxIdx, HwQueIdx);
    }
#endif /*(ETH_QOS_SUPPORT == STD_ON)*/
#endif /* (ETH_ENABLE_RX_IRQ_ANY == STD_ON) */
#if (ETH_ENABLE_TX_IRQ_ANY == STD_ON)
    if( HwQueIdx == ETH_HWQUERX_BESTEFFORT )
    {
      if( IrqQueTxBdIdx != ETH_FRAME_QUE_TX_BD_IDX_NONE)
      {
        Eth_TxIrqHdlr( CtrlIdx);
      }
    }
#if (ETH_QOS_SUPPORT == STD_ON)
    else
    {
      /* Call of Tx prio queue handling. The check of if irq was triggered (IsTxIrqFLagSet) is
      * done inside this function.
      */
      Eth_TxIrqHdlrPrio( CtrlIdx, IrqQueTxBdIdx, HwQueIdx);
    }
#endif /*(ETH_QOS_SUPPORT == STD_ON)*/
#endif /* (ETH_ENABLE_TX_IRQ_ANY == STD_ON) */
#if (STD_ON == ETH_DEV_ERROR_DETECT)
    }
  }
#endif /* ETH_DEV_ERROR_DETECT  */
    CountISRMax--;
  } while( Eth_MacSpecifFpLst[pCtrl->MacFpLstIdx].MacIsTxRxIrqFlagSetFp( CtrlIdx) &&
          ( CountISRMax != 0U)
         );

  DBG_ETH_GEMTXRXIRQHDLR_EXIT(CtrlIdx);
}
#endif /* (ETH_ENABLE_IRQ_ANY == STD_ON) */

#if (ETH_ENABLE_RX_IRQ_ANY == STD_ON)
static FUNC(void, ETH_CODE) Eth_RxIrqHdlr
(
  uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType,AUTOMATIC,ETH_APPL_CONST) pCtrl=ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);

  if( Eth_MacFpLst[pCtrl->MacFpLstIdx].MacIsRxIrqEnabledFp(CtrlIdx) )
  {
#if (ETH_ENABLE_RX_INTERRUPT_SUPPORT == STD_ON)
    ETH_FRAME_CONST_QUERXIDX(pCtrl)
    Eth_RxStatusType RxStatus;
    uint8 QueRxIdx;

    if (pCtrl->RxIrqWdgCnt != 0U)
    {
      /* When watchdog is enabled than queue0 irq is used for all rx queues, thus check also the
       * other queues.
       */
      for( QueRxIdx = QueRxIdxStart; QueRxIdx < QueRxIdxEnd; QueRxIdx++)
      {
        /* Process possible received of all rx queues. */
        Eth_FrameReceive( CtrlIdx, QueRxIdx, &RxStatus, TRUE);
      }
    }
    else
    {
      /* Process received best effort frames */
      Eth_FrameReceive( CtrlIdx, pCtrl->QueRxBeIdx, &RxStatus, TRUE);
    }
#endif /* (ETH_ENABLE_RX_INTERRUPT_SUPPORT == STD_ON) */
#if (ETH_ENABLE_RX_IRQ_CALLOUT_SUPPORT == STD_ON)
    const uint8 FifoIdx = pCtrl->QueRxBeIdx - pCtrl->OffsetQueRxIdx;
    /* Call the user call out for rx interrupt */
    /* !LINKSTO Eth.EB.EthEnableRxInterruptUsercalloutSupport, 1 */
    Eb_Intgr_EthIrqRxUsercallout( CtrlIdx, FifoIdx );
#endif /* (ETH_ENABLE_RX_IRQ_CALLOUT_SUPPORT == STD_ON) */
  }
  return;
}

#if (ETH_QOS_SUPPORT == STD_ON)
static FUNC(void, ETH_CODE) Eth_RxIrqHdlrPrio
(
  const uint8 CtrlIdx,
  const uint8 IrqQueRxIdx,
  const Eth_HwQueRxType HwQueIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);

  if( IrqQueRxIdx != ETH_FRAME_QUE_RX_IDX_NONE)
  {
    if( Eth_MacFpLst[pCtrl->MacFpLstIdx].MacIsPrioRxIrqEnabledFp(CtrlIdx, HwQueIdx) )
    {
#if (ETH_ENABLE_RX_INTERRUPT_SUPPORT == STD_ON)
      Eth_RxStatusType RxStatus;
      /* Process received priority frames */
      Eth_FrameReceive( CtrlIdx, IrqQueRxIdx, &RxStatus, TRUE);
#endif /* (ETH_ENABLE_RX_INTERRUPT_SUPPORT == STD_ON) */
#if (ETH_ENABLE_RX_IRQ_CALLOUT_SUPPORT == STD_ON)
      {
        const uint8 FifoIdx = IrqQueRxIdx - pCtrl->OffsetQueRxIdx;
        /* Call the user call out for rx interrupt */
        /* !LINKSTO Eth.EB.EthEnableRxInterruptUsercalloutSupport, 1 */
        Eb_Intgr_EthIrqRxUsercallout( CtrlIdx, FifoIdx );
      }
#endif /* (ETH_ENABLE_RX_IRQ_CALLOUT_SUPPORT == STD_ON) */
    }
  }
  return;
}
#endif /* (ETH_QOS_SUPPORT == STD_ON) */
#endif /* (ETH_ENABLE_RX_IRQ_ANY == STD_ON) */

#if (ETH_ENABLE_TX_IRQ_ANY == STD_ON)
static FUNC(void, ETH_CODE) Eth_TxIrqHdlr
(
  const uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);

  if( Eth_MacFpLst[pCtrl->MacFpLstIdx].MacIsTxIrqEnabledFp( CtrlIdx) )
  {
#if (ETH_ENABLE_TX_INTERRUPT_SUPPORT == STD_ON)
    /* process of transmitted frames */
    Eth_FrameTxConfirmation( CtrlIdx, TRUE);
#endif /* (ETH_ENABLE_TX_INTERRUPT_SUPPORT == STD_ON) */
#if (ETH_ENABLE_TX_IRQ_CALLOUT_SUPPORT == STD_ON)
    /* Call the user call out for tx interrupt */
    /* !LINKSTO Eth.EB.EthEnableTxInterruptUsercalloutSupport, 1 */
    Eb_Intgr_EthIrqTxUsercallout( CtrlIdx );
#endif /* (ETH_ENABLE_TX_IRQ_CALLOUT_SUPPORT == STD_ON) */
  }
  return;
}

#if (ETH_QOS_SUPPORT == STD_ON)
static FUNC(void, ETH_CODE) Eth_TxIrqHdlrPrio
(
  const uint8 CtrlIdx,
  const uint8 IrqQueTxBdIdx,
  const Eth_HwQueRxType HwQueIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);

  if( IrqQueTxBdIdx != ETH_FRAME_QUE_TX_BD_IDX_NONE)
  {
    if( Eth_MacFpLst[pCtrl->MacFpLstIdx].MacIsPrioTxIrqEnabledFp(CtrlIdx, HwQueIdx) )
    {
#if (ETH_ENABLE_TX_INTERRUPT_SUPPORT == STD_ON)
      /* Process transmitted priority frames */
      Eth_BdrTxConfirmation( CtrlIdx, IrqQueTxBdIdx);
#endif /* (ETH_ENABLE_TX_INTERRUPT_SUPPORT == STD_ON) */
#if (ETH_ENABLE_TX_IRQ_CALLOUT_SUPPORT == STD_ON)
      /* Call the user call out for tx interrupt */
      /* !LINKSTO Eth.EB.EthEnableTxInterruptUsercalloutSupport, 1 */
      Eb_Intgr_EthIrqTxUsercallout( CtrlIdx );
#endif /* (ETH_ENABLE_TX_IRQ_CALLOUT_SUPPORT == STD_ON) */
    }
  }
  return;
}
#endif /* (ETH_QOS_SUPPORT == STD_ON) */
#endif /* (ETH_ENABLE_TX_IRQ_ANY == STD_ON) */

#define ETH_STOP_SEC_CODE
#include <Eth_MemMap.h>

/*==================[end of file]===========================================*/

