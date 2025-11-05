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
 * MISRAC2012-1) Deviated Rule: 11.4 (advisory)
 *   A conversion should not be performed between a pointer to object and an integer type.
 *
 *   Reason:
 *   Access to memory mapped registers requires cast between a pointer type and an integral type.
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
#include <Eth_AddrFilt.h>     /* physical address filter */
#include <Eth_BdrBuffer.h>     /* tx and rx buffers */
#include <Eth_Trace.h>        /* debug and trace macros; must be last */

#if (ETH_QOS_SUPPORT == STD_ON)
#include <Eth_Qos.h>           /* QoS init function */
#endif /* (ETH_QOS_SUPPORT == STD_ON) */

/*==================[version check]=========================================*/

/*==================[macros]================================================*/

/** \brief Standard MMI register address for MMD access Control. */
#define ETH_BDR_MMD_REG_CTL   0x0DU

/** \brief Standard MMI register address for MMD access Register/Data. */
#define ETH_BDR_MMD_REG_DATA   0x0EU

/*==================[type definitions]======================================*/

/*==================[external function declarations]========================*/

/*==================[internal function declarations]========================*/

/*==================[external constants]====================================*/

/*==================[internal constants]====================================*/

/*==================[external data]=========================================*/

/*==================[internal data]=========================================*/

/*==================[external function definitions]=========================*/
#define ETH_START_SEC_CODE
#include <Eth_MemMap.h>
/* Deviation MISRAC2012-2 <+4> */
FUNC(void, ETH_CODE) Eth_FrameInit
(
  P2CONST(Eth_ConfigType, AUTOMATIC, ETH_APPL_CONST) CfgPtr
)
{
  uint8 Idx = 0U;

  DBG_ETH_FRAMEINIT_ENTRY(CfgPtr);

  /* configuration pointer is already stored */
  TS_PARAM_UNUSED(CfgPtr);

  for ( ; Idx < ETH_MAC_FUNC_LST_NO; Idx++)
  {
    Eth_MacFpLst[Idx].MacInitFp( );
  }

#if (ETH_QOS_SUPPORT == STD_ON) && (ETH_VIRT_ROLE == ETH_VIRT_ROLE_ETH)
  Eth_QosInit();
#endif /* (ETH_QOS_SUPPORT == STD_ON) && (ETH_VIRT_ROLE == ETH_VIRT_ROLE_ETH) */

  DBG_ETH_FRAMEINIT_EXIT(CfgPtr);
  return;
}

FUNC(Std_ReturnType, ETH_CODE) Eth_FrameControllerInit
(
  uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  Std_ReturnType Res = E_NOT_OK;

  DBG_ETH_FRAMECONTROLLERINIT_ENTRY(CtrlIdx);
  {
#if (ETH_PRECONDITION_ASSERT_ENABLED == STD_ON)
    uint32 Idx;
    Std_ReturnType MemAlignment;

    MemAlignment = E_OK;
    /* !LINKSTO Eth.SWS_Eth_00218, 1, Eth.EB.dsn.EthMemoryAligmentCheck, 1 */
    for(Idx=0; Idx < ETH_ARRAY_ELEM_COUNT(Eth_MemSecLst); Idx++)
    {
      /* Deviation MISRAC2012-1 */
      if( ! ETH_MAX_ALIGNED(Eth_MemSecLst[Idx]) )
      {
        ETH_DET_REPORT_ERROR(ETH_CONTROLLERINIT_SVCID, ETH_E_BUF_NOT_ALIGNED);
        MemAlignment = E_NOT_OK;
        break;
      }
    }

    if( E_OK == MemAlignment)
#endif /* (ETH_PRECONDITION_ASSERT_ENABLED == STD_ON) */
    {
      /* Reset eth controller */
      if( E_OK == Eth_MacFpLst[pCtrl->MacFpLstIdx].MacControllerResetFp( CtrlIdx))
      {
        /* check if one register has reset value */
        if( E_OK == Eth_MacFpLst[pCtrl->MacFpLstIdx].MacControllerCheckAfterResetFp( CtrlIdx) )
        {
          /* !LINKSTO Eth.SWS_Eth_00034, 1 */
          /* init the rx buffer descriptor and buffers */
          Eth_BdrInitBdRx( CtrlIdx );
          /* init the tx buffer descriptor and buffers */
          Eth_BdrInitBdTx( CtrlIdx );
          /* configure the eth controller */
          if( E_OK == Eth_MacFpLst[pCtrl->MacFpLstIdx].MacControllerInitFp( CtrlIdx))
          {
            /* init physical address filter */
#if (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON)
            Eth_AddrFiltPhysAddrFilterInit( CtrlIdx);
#endif /* (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON)*/
            Res = E_OK;
          }
        }
      }
    }
  }
  DBG_ETH_FRAMECONTROLLERINIT_EXIT(Res,CtrlIdx);
  return Res;
}

FUNC(Std_ReturnType, ETH_CODE) Eth_FrameSetControllerMode
(
  uint8 CtrlIdx,
  Eth_ModeType CtrlMode
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  Std_ReturnType Result = E_NOT_OK;

  DBG_ETH_FRAMESETCONTROLLERMODE_ENTRY(CtrlIdx,CtrlMode);

  if( ETH_MODE_ACTIVE == CtrlMode )
  {
    if( E_OK == Eth_MacFpLst[pCtrl->MacFpLstIdx].MacControllerActFp( CtrlIdx))
    {
      Result = E_OK;
    }
  }
  else
  {
    if( E_OK == Eth_MacFpLst[pCtrl->MacFpLstIdx].MacControllerDeactFp( CtrlIdx))
    {
#if (ETH_VIRT_ROLE == ETH_VIRT_ROLE_ETH)
      /* release internal buffers and resources */
      Eth_BdrInitBdRx( CtrlIdx );
      Eth_BdrInitBdTx( CtrlIdx );
#endif /* (ETH_VIRT_ROLE == ETH_VIRT_ROLE_ETH_VSWT) */
      Result = E_OK;
    }
  }

  DBG_ETH_FRAMESETCONTROLLERMODE_EXIT(Result, CtrlIdx,CtrlMode);

  return Result;
}

FUNC(void, ETH_CODE) Eth_FrameGetPhysAddr
(
  uint8 CtrlIdx,
  P2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) PhysAddrPtr
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);

  DBG_ETH_FRAMEGETPHYSADDR_ENTRY(CtrlIdx,PhysAddrPtr);

  Eth_MacFpLst[pCtrl->MacFpLstIdx].MacGetPhysAddrFp( CtrlIdx, PhysAddrPtr);

  DBG_ETH_FRAMEGETPHYSADDR_EXIT(CtrlIdx,PhysAddrPtr);

  return;
}

FUNC(void, ETH_CODE) Eth_FrameSetPhysAddr
(
  uint8 CtrlIdx,
  P2CONST(uint8, AUTOMATIC, ETH_APPL_DATA) PhysAddrPtr
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);

  DBG_ETH_FRAMESETPHYSADDR_ENTRY(CtrlIdx,PhysAddrPtr);

  Eth_MacFpLst[pCtrl->MacFpLstIdx].MacSetPhysAddrFp( CtrlIdx, PhysAddrPtr);

  DBG_ETH_FRAMESETPHYSADDR_EXIT(CtrlIdx,PhysAddrPtr);

  return;
}

FUNC(void, ETH_CODE) Eth_FrameGetCounterState
(
  uint8 CtrlIdx,
  uint16 CtrOffs,
  P2VAR(uint32, AUTOMATIC, ETH_APPL_DATA) CtrValPtr
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);

  DBG_ETH_FRAMEGETCOUNTERSTATE_ENTRY(CtrlIdx,CtrOffs,CtrValPtr);

  Eth_MacFpLst[pCtrl->MacFpLstIdx].MacGetCounterStateFp( CtrlIdx, CtrOffs, CtrValPtr);

  DBG_ETH_FRAMEGETCOUNTERSTATE_EXIT(CtrlIdx,CtrOffs,CtrValPtr);

  return;
}

#if (ETH_GETCOUNTERVALUES_SUPPORT == STD_ON)

FUNC(Std_ReturnType, ETH_CODE) Eth_FrameGetCounterValues
(
  uint8 CtrlIdx,
  P2VAR(Eth_CounterType, AUTOMATIC, EBSTUBS_APPL_DATA) CounterPtr
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  Eth_ReturnType Res;

  DBG_ETH_FRAMEGETCOUNTERVALUES_ENTRY(CtrlIdx,CounterPtr);

  Res = Eth_MacFpLst[pCtrl->MacFpLstIdx].MacGetCounterValuesFp(CtrlIdx,CounterPtr);
  /* Add of dropped multicast frames. */
  Eth_BdrRxGetCounterValues(CtrlIdx,CounterPtr);

  DBG_ETH_FRAMEGETCOUNTERVALUES_EXIT(Res,CtrlIdx,CounterPtr);
  return Res;
}

#endif /* (ETH_GETCOUNTERVALUES_SUPPORT == STD_ON) */

#if (ETH_GETRXSTATS_SUPPORT == STD_ON)

FUNC(Std_ReturnType, ETH_CODE) Eth_FrameGetRxStats
(
  uint8 CtrlIdx,
  P2VAR(Eth_RxStatsType, AUTOMATIC, EBSTUBS_APPL_DATA) RxStatsPtr
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  Eth_ReturnType Res;

  DBG_ETH_FRAMEGETRXSTATS_ENTRY(CtrlIdx,RxStatsPtr);

  Res = Eth_MacFpLst[pCtrl->MacFpLstIdx].MacGetRxStatsFp(CtrlIdx,RxStatsPtr);

  DBG_ETH_FRAMEGETRXSTATS_EXIT(Res,CtrlIdx,RxStatsPtr);
  return Res;
}

#endif /* (ETH_GETRXSTATS_SUPPORT == STD_ON) */

#if (ETH_GETTXSTATS_SUPPORT == STD_ON)

FUNC(Std_ReturnType, ETH_CODE) Eth_FrameGetTxStats
(
  uint8 CtrlIdx,
  P2VAR(Eth_TxStatsType, AUTOMATIC, EBSTUBS_APPL_DATA) TxStatsPtr
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  Eth_ReturnType Res;

  DBG_ETH_FRAMEGETTXSTATS_ENTRY(CtrlIdx,TxStatsPtr);

  Res = Eth_MacFpLst[pCtrl->MacFpLstIdx].MacGetTxStatsFp(CtrlIdx,TxStatsPtr);

  DBG_ETH_FRAMEGETTXSTATS_EXIT(Res,CtrlIdx,TxStatsPtr);
  return Res;
}

#endif /* (ETH_GETTXSTATS_SUPPORT == STD_ON) */

#if (ETH_GETTXERRORCOUNTERVALUES_SUPPORT == STD_ON)

FUNC(Std_ReturnType, ETH_CODE) Eth_FrameGetTxErrorCounterValues
(
  uint8 CtrlIdx,
  P2VAR(Eth_TxErrorCounterValuesType, AUTOMATIC, EBSTUBS_APPL_DATA) TxErrorCounterValues
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  Eth_ReturnType Res;

  DBG_ETH_FRAMEGETTXERRORCOUNTERVALUES_ENTRY(CtrlIdx,TxErrorCounterValues);

  Res = Eth_MacFpLst[pCtrl->MacFpLstIdx].MacGetTxErrorCounterValuesFp(CtrlIdx,TxErrorCounterValues);

  DBG_ETH_FRAMEGETTXERRORCOUNTERVALUES_EXIT(Res,CtrlIdx,TxErrorCounterValues);
  return Res;
}

#endif /* (ETH_GETTXERRORCOUNTERVALUES_SUPPORT == STD_ON) */

#if ( (ETH_ANY_MII_SUPPORT == STD_ON) || (ETH_ANY_MMD_SUPPORT == STD_ON) )
FUNC(Std_ReturnType, ETH_CODE) Eth_FrameMiiInit
(
  uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  Std_ReturnType Res = E_NOT_OK;

  DBG_ETH_FRAMEMIIINIT_ENTRY(CtrlIdx);

  Res = Eth_MacFpLst[pCtrl->MacFpLstIdx].MacMiiInitFp( CtrlIdx);

  DBG_ETH_FRAMEMIIINIT_EXIT(Res,CtrlIdx);

  return Res;
}
#endif /* ( (ETH_ANY_MII_SUPPORT == STD_ON) || (ETH_ANY_MMD_SUPPORT == STD_ON) ) */

#if (ETH_ANY_MII_SUPPORT == STD_ON)
FUNC(Eth_ReturnType, ETH_CODE) Eth_FrameWriteMii
(
  uint8 CtrlIdx,
  uint8 TrcvIdx,
  uint8 RegIdx,
  uint16 RegVal
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  Eth_ReturnType Ret;

  DBG_ETH_FRAMEWRITEMII_ENTRY(CtrlIdx,TrcvIdx,RegIdx,RegVal);

  Ret = Eth_MacFpLst[pCtrl->MacFpLstIdx].MacWriteMiiFp( CtrlIdx, TrcvIdx, RegIdx, RegVal);

  DBG_ETH_FRAMEWRITEMII_EXIT(Ret,CtrlIdx,TrcvIdx,RegIdx,RegVal);
  return Ret;
}

FUNC(Eth_ReturnType, ETH_CODE) Eth_FrameReadMii
(
  uint8 CtrlIdx,
  uint8 TrcvIdx,
  uint8 RegIdx,
  P2VAR(uint16, AUTOMATIC, ETH_APPL_DATA) RegValPtr
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  Eth_ReturnType Ret;

  DBG_ETH_FRAMEREADMII_ENTRY(CtrlIdx,TrcvIdx,RegIdx,RegValPtr);

  Ret = Eth_MacFpLst[pCtrl->MacFpLstIdx].MacReadMiiFp( CtrlIdx, TrcvIdx, RegIdx, RegValPtr);

  DBG_ETH_FRAMEREADMII_EXIT(Ret,CtrlIdx,TrcvIdx,RegIdx,RegValPtr);
  return Ret;
}
#endif /* (ETH_ANY_MII_SUPPORT == STD_ON) */

#if (ETH_ANY_MMD_SUPPORT == STD_ON)
FUNC(Std_ReturnType, ETH_CODE) Eth_FrameWriteMmd
(
  uint8 CtrlIdx,
  uint8 TrcvIdx,
  uint8 Mmd,
  uint16 RegAddress,
  uint16 RegVal
)
{
  Std_ReturnType Ret;

  DBG_ETH_FRAMEWRITEMMD_ENTRY(CtrlIdx,TrcvIdx,Mmd,RegAddress,RegVal);

  {
    CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);

    Ret = Eth_MacFpLst[pCtrl->MacFpLstIdx].MacWriteMmdFp( CtrlIdx, TrcvIdx, Mmd, RegAddress, RegVal);
  }

  DBG_ETH_FRAMEWRITEMMD_EXIT(Ret,CtrlIdx,TrcvIdx,Mmd,RegAddress,RegVal);
  return Ret;
}

FUNC(Std_ReturnType, ETH_CODE) Eth_FrameReadMmd
(
  uint8 CtrlIdx,
  uint8 TrcvIdx,
  uint8 Mmd,
  uint16 RegAddress,
  P2VAR(uint16, AUTOMATIC, ETH_APPL_DATA) RegValPtr
)
{
  Std_ReturnType Ret;

  DBG_ETH_FRAMEREADMMD_ENTRY(CtrlIdx,TrcvIdx,Mmd,RegAddress,RegValPtr);

  {
    CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);

    Ret = Eth_MacFpLst[pCtrl->MacFpLstIdx].MacReadMmdFp( CtrlIdx, TrcvIdx, Mmd, RegAddress, RegValPtr);
  }

  DBG_ETH_FRAMEREADMMD_EXIT(Ret,CtrlIdx,TrcvIdx,Mmd,RegAddress,RegValPtr);
  return Ret;
}
#endif /*(ETH_ANY_MMD_SUPPORT == STD_ON) */


#define ETH_STOP_SEC_CODE
#include <Eth_MemMap.h>

/*==================[internal function definitions]=========================*/

/*==================[end of file]===========================================*/

