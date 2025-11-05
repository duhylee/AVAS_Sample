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

#ifndef ETH_TRACE_INTERNAL_H
#define ETH_TRACE_INTERNAL_H
/*==================[inclusions]============================================*/

#include <Std_Types.h>

/* Check if BASE_DBG_ENABLE is defined and set to STD_ON.
 * If so, include Base_Dbg.h which includes a custom header file */
#if (defined BASE_DBG_ENABLE)
#if (BASE_DBG_ENABLE == STD_ON)

#include <Base_Dbg.h>

#endif
#endif


/*==================[macros]================================================*/
/* Place internal debug instrumentation macros in this file, i.e. all
   macros that are not generated for the public api instrumentation.
*/


/* Trace macros for file Eth.c (only internal functions). */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_DETREPORTERROR_ENTRY
/** \brief Entry point of function Eth_DetReportError()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_DETREPORTERROR_ENTRY(ModuleId,InstanceId,ErrorId)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_DETREPORTERROR_EXIT
/** \brief Exit point of function Eth_DetReportError()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_DETREPORTERROR_EXIT(Ret,ModuleId,InstanceId,ErrorId)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */


/* == Trace macros for sub module AddrFilt == */
/* -- Trace macros for sub module LocLst -- */
/* Trace macros for file Eth_LocLst.c */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_ADDRFILTUPDATEPHYSADDRFILTER_ENTRY
/** \brief Entry point of function Eth_AddrFiltUpdatePhysAddrFilter()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_ADDRFILTUPDATEPHYSADDRFILTER_ENTRY(CtrlIdx,PhysAddrPtr,Action)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_ADDRFILTUPDATEPHYSADDRFILTER_EXIT
/** \brief Exit point of function Eth_AddrFiltUpdatePhysAddrFilter()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_ADDRFILTUPDATEPHYSADDRFILTER_EXIT(Ret,CtrlIdx,PhysAddrPtr,Action)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_ADDRFILTCHECKPHYSADDRPOOL_ENTRY
/** \brief Entry point of function Eth_AddrFiltCheckPhysAddrPool()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_ADDRFILTCHECKPHYSADDRPOOL_ENTRY(CtrlIdx,PhysAddrPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_ADDRFILTCHECKPHYSADDRPOOL_EXIT
/** \brief Exit point of function Eth_AddrFiltCheckPhysAddrPool()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_ADDRFILTCHECKPHYSADDRPOOL_EXIT(Ret,CtrlIdx,PhysAddrPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_ADDRFILTPHYSADDRFILTERINIT_ENTRY
/** \brief Entry point of function Eth_AddrFiltPhysAddrFilterInit()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_ADDRFILTPHYSADDRFILTERINIT_ENTRY(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_ADDRFILTPHYSADDRFILTERINIT_EXIT
/** \brief Exit point of function Eth_AddrFiltPhysAddrFilterInit()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_ADDRFILTPHYSADDRFILTERINIT_EXIT(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_LOCLSTADDADDR_ENTRY
/** \brief Entry point of function Eth_LocLstAddAddr()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_LOCLSTADDADDR_ENTRY(CtrlIdx,PhysAddrPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_LOCLSTADDADDR_EXIT
/** \brief Exit point of function Eth_LocLstAddAddr()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_LOCLSTADDADDR_EXIT(Ret,CtrlIdx,PhysAddrPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_LOCLSTREMOVEADDR_ENTRY
/** \brief Entry point of function Eth_LocLstRemoveAddr()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_LOCLSTREMOVEADDR_ENTRY(CtrlIdx,PhysAddrPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_LOCLSTREMOVEADDR_EXIT
/** \brief Exit point of function Eth_LocLstRemoveAddr()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_LOCLSTREMOVEADDR_EXIT(Ret,CtrlIdx,PhysAddrPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_LOCLSTFLUSH_ENTRY
/** \brief Entry point of function Eth_LocLstFlush()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_LOCLSTFLUSH_ENTRY(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_LOCLSTFLUSH_EXIT
/** \brief Exit point of function Eth_LocLstFlush()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_LOCLSTFLUSH_EXIT(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_LOCLSTENABLEPROMISCUOUS_ENTRY
/** \brief Entry point of function Eth_LocLstEnablePromiscuous()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_LOCLSTENABLEPROMISCUOUS_ENTRY(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_LOCLSTENABLEPROMISCUOUS_EXIT
/** \brief Exit point of function Eth_LocLstEnablePromiscuous()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_LOCLSTENABLEPROMISCUOUS_EXIT(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_LOCLSTDISABLEPROMISCUOUS_ENTRY
/** \brief Entry point of function Eth_LocLstDisablePromiscuous()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_LOCLSTDISABLEPROMISCUOUS_ENTRY(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_LOCLSTDISABLEPROMISCUOUS_EXIT
/** \brief Exit point of function Eth_LocLstDisablePromiscuous()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_LOCLSTDISABLEPROMISCUOUS_EXIT(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */


/* == Trace macros for sub module Frame == */
/* -- Trace macros for sub module BDR -- */
/* Trace macros for file Eth_Bdr.c */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEINIT_ENTRY
/** \brief Entry point of function Eth_FrameInit()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMEINIT_ENTRY(CfgPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEINIT_EXIT
/** \brief Exit point of function Eth_FrameInit()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMEINIT_EXIT(CfgPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEMIIINIT_ENTRY
/** \brief Entry point of function Eth_FrameMiiInit()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMEMIIINIT_ENTRY(CfgPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEMIIINIT_EXIT
/** \brief Exit point of function Eth_FrameMiiInit()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_FRAMEMIIINIT_EXIT(Res,CfgPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMECONTROLLERINIT_ENTRY
/** \brief Entry point of function Eth_FrameControllerInit()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMECONTROLLERINIT_ENTRY(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMECONTROLLERINIT_EXIT
/** \brief Exit point of function Eth_FrameControllerInit()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_FRAMECONTROLLERINIT_EXIT(Res,CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMESETCONTROLLERMODE_ENTRY
/** \brief Entry point of function Eth_FrameSetControllerMode()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMESETCONTROLLERMODE_ENTRY(CtrlIdx,CtrlMode)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMESETCONTROLLERMODE_EXIT
/** \brief Exit point of function Eth_FrameSetControllerMode()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_FRAMESETCONTROLLERMODE_EXIT(Result,CtrlIdx,CtrlMode)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEGETPHYSADDR_ENTRY
/** \brief Entry point of function Eth_FrameGetPhysAddr()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMEGETPHYSADDR_ENTRY(CtrlIdx,PhysAddrPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEGETPHYSADDR_EXIT
/** \brief Exit point of function Eth_FrameGetPhysAddr()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMEGETPHYSADDR_EXIT(CtrlIdx,PhysAddrPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMESETPHYSADDR_ENTRY
/** \brief Entry point of function Eth_FrameSetPhysAddr()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMESETPHYSADDR_ENTRY(CtrlIdx,PhysAddrPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMESETPHYSADDR_EXIT
/** \brief Exit point of function Eth_FrameSetPhysAddr()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMESETPHYSADDR_EXIT(CtrlIdx,PhysAddrPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEGETCOUNTERSTATE_ENTRY
/** \brief Entry point of function Eth_FrameGetCounterState()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMEGETCOUNTERSTATE_ENTRY(CtrlIdx,CtrOffs,CtrValPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEGETCOUNTERSTATE_EXIT
/** \brief Exit point of function Eth_FrameGetCounterState()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMEGETCOUNTERSTATE_EXIT(CtrlIdx,CtrOffs,CtrValPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEGETCOUNTERVALUES_ENTRY
/** \brief Entry point of function Eth_FrameGetCounterValues()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMEGETCOUNTERVALUES_ENTRY(CtrlIdx,CounterPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEGETCOUNTERVALUES_EXIT
/** \brief Exit point of function Eth_FrameGetCounterValues()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_FRAMEGETCOUNTERVALUES_EXIT(Ret,CtrlIdx,CounterPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEGETRXSTATS_ENTRY
/** \brief Entry point of function Eth_FrameGetRxStats()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMEGETRXSTATS_ENTRY(CtrlIdx,RxStatsPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEGETRXSTATS_EXIT
/** \brief Exit point of function Eth_FrameGetRxStats()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_FRAMEGETRXSTATS_EXIT(Ret,CtrlIdx,RxStatsPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEGETTXSTATS_ENTRY
/** \brief Entry point of function Eth_FrameGetTxStats()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMEGETTXSTATS_ENTRY(CtrlIdx,TxStatsPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEGETTXSTATS_EXIT
/** \brief Exit point of function Eth_FrameGetTxStats()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_FRAMEGETTXSTATS_EXIT(Ret,CtrlIdx,TxStatsPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEGETTXERRORCOUNTERVALUES_ENTRY
/** \brief Entry point of function Eth_FrameGetTxErrorCounterValues()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMEGETTXERRORCOUNTERVALUES_ENTRY(CtrlIdx,TxErrorCounterValues)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEGETTXERRORCOUNTERVALUES_EXIT
/** \brief Exit point of function Eth_FrameGetTxErrorCounterValues()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_FRAMEGETTXERRORCOUNTERVALUES_EXIT(Ret,CtrlIdx,TxErrorCounterValues)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEWRITEMII_ENTRY
/** \brief Entry point of function Eth_FrameWriteMii()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMEWRITEMII_ENTRY(CtrlIdx,TrcvIdx,RegIdx,RegVal)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEWRITEMII_EXIT
/** \brief Exit point of function Eth_FrameWriteMii()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_FRAMEWRITEMII_EXIT(Ret,CtrlIdx,TrcvIdx,RegIdx,RegVal)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEREADMII_ENTRY
/** \brief Entry point of function Eth_FrameReadMii()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMEREADMII_ENTRY(CtrlIdx,TrcvIdx,RegIdx,RegValPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEREADMII_EXIT
/** \brief Exit point of function Eth_FrameReadMii()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_FRAMEREADMII_EXIT(Ret,CtrlIdx,TrcvIdx,RegIdx,RegValPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEWRITEMMD_ENTRY
/** \brief Entry point of function Eth_FrameWriteMmd()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMEWRITEMMD_ENTRY(CtrlIdx,TrcvIdx,Mmd,RegAddress,RegVal)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEWRITEMMD_EXIT
/** \brief Exit point of function Eth_FrameWriteMmd()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_FRAMEWRITEMMD_EXIT(Ret,CtrlIdx,TrcvIdx,Mmd,RegAddress,RegVal)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEREADMMD_ENTRY
/** \brief Entry point of function Eth_FrameReadMmd()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMEREADMMD_ENTRY(CtrlIdx,TrcvIdx,Mmd,RegAddress,RegValPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEREADMMD_EXIT
/** \brief Exit point of function Eth_FrameReadMmd()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_FRAMEREADMMD_EXIT(Ret,CtrlIdx,TrcvIdx,Mmd,RegAddress,RegValPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */


/* Trace macros for file Eth_BdrRx.c */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMERECEIVE_ENTRY
/** \brief Entry point of function Eth_FrameReceive()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMERECEIVE_ENTRY(CtrlIdx,QueRxIdx,RxStatus,Irq)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMERECEIVE_EXIT
/** \brief Exit point of function Eth_FrameReceive()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMERECEIVE_EXIT(CtrlIdx,QueRxIdx,RxStatus,Irq)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRINITBDRX_ENTRY
/** \brief Entry point of function Eth_BdrInitBdRx()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRINITBDRX_ENTRY(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRINITBDRX_EXIT
/** \brief Exit point of function Eth_BdrInitBdRx()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRINITBDRX_EXIT(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRINITBDRXQUEUE_ENTRY
/** \brief Entry point of function Eth_BdrInitBdRxQueue()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRINITBDRXQUEUE_ENTRY(CtrlIdx,QueRxIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRINITBDRXQUEUE_EXIT
/** \brief Exit point of function Eth_BdrInitBdRxQueue()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRINITBDRXQUEUE_EXIT(CtrlIdx,QueRxIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRRXGETBUFADDRBYBDRXIDX_ENTRY
/** \brief Entry point of function Eth_BdrRxGetBufAddrByBdRxIdx()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRRXGETBUFADDRBYBDRXIDX_ENTRY(CtrlIdx,QueRxIdx,BdRxIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRRXGETBUFADDRBYBDRXIDX_EXIT
/** \brief Exit point of function Eth_BdrRxGetBufAddrByBdRxIdx()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_BDRRXGETBUFADDRBYBDRXIDX_EXIT(BufAddr,CtrlIdx,QueRxIdx,BdRxIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRRXGETBUFADDRBYBUFRXIDX_ENTRY
/** \brief Entry point of function Eth_BdrRxGetBufAddrByBufRxIdx()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRRXGETBUFADDRBYBUFRXIDX_ENTRY(CtrlIdx,QueRxIdx,BufRxIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRRXGETBUFADDRBYBUFRXIDX_EXIT
/** \brief Exit point of function Eth_BdrRxGetBufAddrByBufRxIdx()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_BDRRXGETBUFADDRBYBUFRXIDX_EXIT(BufAddr,CtrlIdx,QueRxIdx,BufRxIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEBUFRXINGRESSTSGETRXBDIDX_ENTRY
/** \brief Entry point of function Eth_FrameBufRxIngressTsGetRxBdIdx()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMEBUFRXINGRESSTSGETRXBDIDX_ENTRY(CtrlIdx,DataPtr,QueRxIdxPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEBUFRXINGRESSTSGETRXBDIDX_EXIT
/** \brief Exit point of function Eth_FrameBufRxIngressTsGetRxBdIdx()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_FRAMEBUFRXINGRESSTSGETRXBDIDX_EXIT(RxBdIdx,CtrlIdx,DataPtr,QueRxIdxPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRPROCESSRXFRAME_ENTRY
/** \brief Entry point of function Eth_BdrProcessRxFrame()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRPROCESSRXFRAME_ENTRY(CtrlIdx,QueRxIdx,pRxInfo)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRPROCESSRXFRAME_EXIT
/** \brief Exit point of function Eth_BdrProcessRxFrame()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_BDRPROCESSRXFRAME_EXIT(RetVal,CtrlIdx,QueRxIdx,pRxInfo)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRASSERTPHYSADDRRXFRAME_ENTRY
/** \brief Entry point of function Eth_BdrAssertPhysAddrRxFrame()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRASSERTPHYSADDRRXFRAME_ENTRY(CtrlIdx,pRxInfo,PhysAddrPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRASSERTPHYSADDRRXFRAME_EXIT
/** \brief Exit point of function Eth_BdrAssertPhysAddrRxFrame()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_BDRASSERTPHYSADDRRXFRAME_EXIT(Ret,CtrlIdx,pRxInfo,PhysAddrPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMESETRXINTERRUPTUSERCALLOUTMODE_ENTRY
/** \brief Entry point of function Eth_FrameSetRxInterruptUsercalloutMode()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMESETRXINTERRUPTUSERCALLOUTMODE_ENTRY(CtrlIdx,QueRxIdx,Mode)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMESETRXINTERRUPTUSERCALLOUTMODE_EXIT
/** \brief Exit point of function Eth_FrameSetRxInterruptUsercalloutMode()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMESETRXINTERRUPTUSERCALLOUTMODE_EXIT(CtrlIdx,QueRxIdx,Mode)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRRXGETCOUNTERVALUES_ENTRY
/** \brief Entry point of function Eth_BdrRxGetCounterValues()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRRXGETCOUNTERVALUES_ENTRY(CtrlIdx,pCounter)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRRXGETCOUNTERVALUES_EXIT
/** \brief Exit point of function Eth_BdrRxGetCounterValues()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRRXGETCOUNTERVALUES_EXIT(CtrlIdx,pCounter)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */


/* Trace macros for file Eth_BdrTx.c */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEPROVIDETXBUFFER_ENTRY
/** \brief Entry point of function Eth_FrameProvideTxBuffer()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMEPROVIDETXBUFFER_ENTRY(CtrlIdx,Priority,BufIdxPtr,BufPtr,LenBytePtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEPROVIDETXBUFFER_EXIT
/** \brief Exit point of function Eth_FrameProvideTxBuffer()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_FRAMEPROVIDETXBUFFER_EXIT(Ret,CtrlIdx,Priority,BufIdxPtr,BufPtr,LenBytePtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMETRANSMIT_ENTRY
/** \brief Entry point of function Eth_FrameTransmit()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMETRANSMIT_ENTRY(CtrlIdx,BufId,FrameType,TxConfirmation,LenByte,PhysAddrPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMETRANSMIT_EXIT
/** \brief Exit point of function Eth_FrameTransmit()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_FRAMETRANSMIT_EXIT(Ret,CtrlIdx,BufId,FrameType,TxConfirmation,LenByte,PhysAddrPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMETXCONFIRMATION_ENTRY
/** \brief Entry point of function Eth_FrameTxConfirmation()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMETXCONFIRMATION_ENTRY(CtrlIdx,Irq)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMETXCONFIRMATION_EXIT
/** \brief Exit point of function Eth_FrameTxConfirmation()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMETXCONFIRMATION_EXIT(CtrlIdx,Irq)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRTXCONFIRMATION_ENTRY
/** \brief Entry point of function Eth_BdrTxConfirmation()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRTXCONFIRMATION_ENTRY(CtrlIdx,QueTxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRTXCONFIRMATION_EXIT
/** \brief Exit point of function Eth_BdrTxConfirmation()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRTXCONFIRMATION_EXIT(CtrlIdx,QueTxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRTXBDCHECKTRANSMITEDUNLINK_ENTRY
/** \brief Entry point of function Eth_BdrTxBdCheckTransmitedUnlink()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRTXBDCHECKTRANSMITEDUNLINK_ENTRY(CtrlIdx,QueTxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRTXBDCHECKTRANSMITEDUNLINK_EXIT
/** \brief Exit point of function Eth_BdrTxBdCheckTransmitedUnlink()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRTXBDCHECKTRANSMITEDUNLINK_EXIT(CtrlIdx,QueTxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRINITBDTX_ENTRY
/** \brief Entry point of function Eth_BdrInitBdTx()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRINITBDTX_ENTRY(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRINITBDTX_EXIT
/** \brief Exit point of function Eth_BdrInitBdTx()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRINITBDTX_EXIT(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRINITBUFTXQUEUE_ENTRY
/** \brief Entry point of function Eth_BdrInitBufTxQueue()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRINITBUFTXQUEUE_ENTRY(CtrlIdx,QueTxBufIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRINITBUFTXQUEUE_EXIT
/** \brief Exit point of function Eth_BdrInitBufTxQueue()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRINITBUFTXQUEUE_EXIT(CtrlIdx,QueTxBufIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRINITBDTXQUEUE_ENTRY
/** \brief Entry point of function Eth_BdrInitBdTxQueue()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRINITBDTXQUEUE_ENTRY(CtrlIdx,QueTxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRINITBDTXQUEUE_EXIT
/** \brief Exit point of function Eth_BdrInitBdTxQueue()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRINITBDTXQUEUE_EXIT(CtrlIdx,QueTxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEBUFBEFORTRANS_ENTRY
/** \brief Entry point of function Eth_FrameBufBeforTrans()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMEBUFBEFORTRANS_ENTRY(CtrlIdx,BufTxIdxInt)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEBUFBEFORTRANS_EXIT
/** \brief Exit point of function Eth_FrameBufBeforTrans()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_FRAMEBUFBEFORTRANS_EXIT(BeforeTrans,CtrlIdx,BufTxIdxInt)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEBUFTXSETEGRESS_ENTRY
/** \brief Entry point of function Eth_FrameBufTxSetEgress()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMEBUFTXSETEGRESS_ENTRY(CtrlIdx,BufTxIdxInt)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEBUFTXSETEGRESS_EXIT
/** \brief Exit point of function Eth_FrameBufTxSetEgress()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMEBUFTXSETEGRESS_EXIT(CtrlIdx,BufTxIdxInt)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEBUFREADYFOREGRESS_ENTRY
/** \brief Entry point of function Eth_FrameBufReadyForEgress()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMEBUFREADYFOREGRESS_ENTRY(CtrlIdx,BufTxIdxInt)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEBUFREADYFOREGRESS_EXIT
/** \brief Exit point of function Eth_FrameBufReadyForEgress()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_FRAMEBUFREADYFOREGRESS_EXIT(ReadyForEgress,CtrlIdx,BufTxIdxInt)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRFRAMETRANSMIT_ENTRY
/** \brief Entry point of function Eth_BdrFrameTransmit()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRFRAMETRANSMIT_ENTRY(CtrlIdx,BufIdxInt)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRFRAMETRANSMIT_EXIT
/** \brief Exit point of function Eth_BdrFrameTransmit()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRFRAMETRANSMIT_EXIT(CtrlIdx,BufIdxInt)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEBUFGETFRAMELEN_ENTRY
/** \brief Entry point of function Eth_FrameBufGetFrameLen()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMEBUFGETFRAMELEN_ENTRY(CtrlIdx,BufTxIdxInt)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMEBUFGETFRAMELEN_EXIT
/** \brief Exit point of function Eth_FrameBufGetFrameLen()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_FRAMEBUFGETFRAMELEN_EXIT(FrameLen,CtrlIdx,BufTxIdxInt)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMERETRANSMIT_ENTRY
/** \brief Entry point of function Eth_FrameRetransmit()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMERETRANSMIT_ENTRY(CtrlIdx,OrigCtrlIdx,pBufId,pData,FrameType,LenByte,pReInfo)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMERETRANSMIT_EXIT
/** \brief Exit point of function Eth_FrameRetransmit()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_FRAMERETRANSMIT_EXIT(Result,CtrlIdx,OrigCtrlIdx,pBufId,pData,FrameType,LenByte,pReInfo)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMETRANSMITBUFLIST_ENTRY
/** \brief Entry point of function Eth_FrameTransmitBufList()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMETRANSMITBUFLIST_ENTRY(CtrlIdx,Priority,pBufLst,BufLstNo,pUser)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMETRANSMITBUFLIST_EXIT
/** \brief Exit point of function Eth_FrameTransmitBufList()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_FRAMETRANSMITBUFLIST_EXIT(Result,CtrlIdx,Priority,pBufLst,BufLstNo,pUser)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMESETTXINTERRUPTUSERCALLOUTMODE_ENTRY
/** \brief Entry point of function Eth_FrameSetTxInterruptUsercalloutMode()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMESETTXINTERRUPTUSERCALLOUTMODE_ENTRY(CtrlIdx,QueTxBufIdx,Mode)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_FRAMESETTXINTERRUPTUSERCALLOUTMODE_EXIT
/** \brief Exit point of function Eth_FrameSetTxInterruptUsercalloutMode()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_FRAMESETTXINTERRUPTUSERCALLOUTMODE_EXIT(CtrlIdx,QueTxBufIdx,Mode)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/* Trace macros for file Eth_BdrTx.c - internal functions */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRTXGETQUETXIDXBYPRIO_ENTRY
/** \brief Entry point of function Eth_BdrTxGetQueTxIdxByPrio()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRTXGETQUETXIDXBYPRIO_ENTRY(CtrlIdx,Priority,pQueTxBufIdx,pQueTxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRTXGETQUETXIDXBYPRIO_EXIT
/** \brief Exit point of function Eth_BdrTxGetQueTxIdxByPrio()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRTXGETQUETXIDXBYPRIO_EXIT(CtrlIdx,Priority,pQueTxBufIdx,pQueTxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRPROVIDETXBUFFER_ENTRY
/** \brief Entry point of function Eth_BdrProvideTxBuffer()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRPROVIDETXBUFFER_ENTRY(CtrlIdx,BufIdxPtr,BufPtr,LenBytePtr,QueTxBufIdx,QueTxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRPROVIDETXBUFFER_EXIT
/** \brief Exit point of function Eth_BdrProvideTxBuffer()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_BDRPROVIDETXBUFFER_EXIT(Ret,CtrlIdx,BufIdxPtr,BufPtr,LenBytePtr,QueTxBufIdx,QueTxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRTXWRTETHHEAD_ENTRY
/** \brief Entry point of function Eth_BdrTxWrtEthHead()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRTXWRTETHHEAD_ENTRY(CtrlIdx,pBuf,FrameType,pPhysAddr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRTXWRTETHHEAD_EXIT
/** \brief Exit point of function Eth_BdrTxWrtEthHead()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRTXWRTETHHEAD_EXIT(CtrlIdx,pBuf,FrameType,pPhysAddr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRTXTRANSMIT2_ENTRY
/** \brief Entry point of function Eth_BdrTxTransmit2()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRTXTRANSMIT2_ENTRY(CtrlIdx,BufIdxInt,pBuf,TxConfirmation,LenByte)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRTXTRANSMIT2_EXIT
/** \brief Exit point of function Eth_BdrTxTransmit2()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_BDRTXTRANSMIT2_EXIT(Ret,CtrlIdx,BufIdxInt,pBuf,TxConfirmation,LenByte)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRTXGETBUFADDR_ENTRY
/** \brief Entry point of function Eth_BdrTxGetBufAddr()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRTXGETBUFADDR_ENTRY(CtrlIdx,BufIdxInt)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRTXGETBUFADDR_EXIT
/** \brief Exit point of function Eth_BdrTxGetBufAddr()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_BDRTXGETBUFADDR_EXIT(pBuf,CtrlIdx,BufIdxInt)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRTXLNKBDTX_ENTRY
/** \brief Entry point of function Eth_BdrTxLnkBdTx()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRTXLNKBDTX_ENTRY(CtrlIdx,QueTxBufIdx,BufIdxInt,pBuf,ErrForcFree)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRTXLNKBDTX_EXIT
/** \brief Exit point of function Eth_BdrTxLnkBdTx()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_BDRTXLNKBDTX_EXIT(Ret,CtrlIdx,QueTxBufIdx,BufIdxInt,pBuf,ErrForcFree)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRTXUNLINKBDINFO_ENTRY
/** \brief Entry point of function Eth_BdrTxUnlinkBdInfo()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRTXUNLINKBDINFO_ENTRY(CtrlIdx,QueTxBdIdx,BufIdxInt,BdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRTXUNLINKBDINFO_EXIT
/** \brief Exit point of function Eth_BdrTxUnlinkBdInfo()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRTXUNLINKBDINFO_EXIT(CtrlIdx,QueTxBdIdx,BufIdxInt,BdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRTXUNLINKBUFINFO_ENTRY
/** \brief Entry point of function Eth_BdrTxUnlinkBufInfo()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRTXUNLINKBUFINFO_ENTRY(CtrlIdx,BufIdxInt,BdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRTXUNLINKBUFINFO_EXIT
/** \brief Exit point of function Eth_BdrTxUnlinkBufInfo()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRTXUNLINKBUFINFO_EXIT(CtrlIdx,BufIdxInt,BdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRTXBDUNLINKCHECKREL_ENTRY
/** \brief Entry point of function Eth_BdrTxBdUnlinkCheckRel()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRTXBDUNLINKCHECKREL_ENTRY(CtrlIdx,QueTxBdIdx,TxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRTXBDUNLINKCHECKREL_EXIT
/** \brief Exit point of function Eth_BdrTxBdUnlinkCheckRel()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRTXBDUNLINKCHECKREL_EXIT(CtrlIdx,QueTxBdIdx,TxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRTXBUFFREE_ENTRY
/** \brief Entry point of function Eth_BdrTxBufFree()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRTXBUFFREE_ENTRY(CtrlIdx,BufTxIdxInt)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRTXBUFFREE_EXIT
/** \brief Exit point of function Eth_BdrTxBufFree()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRTXBUFFREE_EXIT(CtrlIdx,BufTxIdxInt)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRTXRETXCHECKTXBUF_ENTRY
/** \brief Entry point of function Eth_BdrTxRetxCheckTxBuf()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRTXRETXCHECKTXBUF_ENTRY(BufIdxIntOrig)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRTXRETXCHECKTXBUF_EXIT
/** \brief Exit point of function Eth_BdrTxRetxCheckTxBuf()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_BDRTXRETXCHECKTXBUF_EXIT(BufOk,BufIdxIntOrig)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRTXNOFREETXBD_ENTRY
/** \brief Entry point of function Eth_BdrTxNoFreeTxBd()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRTXNOFREETXBD_ENTRY(CtrlIdx,QueTxBufIdx,TxBufIdxInt,ForcFree)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRTXNOFREETXBD_EXIT
/** \brief Exit point of function Eth_BdrTxNoFreeTxBd()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRTXNOFREETXBD_EXIT(CtrlIdx,QueTxBufIdx,TxBufIdxInt,ForcFree)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRMEMTXREQUEST_ENTRY
/** \brief Entry point of function Eth_BdrMemTxRequest()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRMEMTXREQUEST_ENTRY(CtrlIdx,QueTxBufIdx,MemIdPtr,MemPtr,LenBytePtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRMEMTXREQUEST_EXIT
/** \brief Exit point of function Eth_BdrMemTxRequest()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_BDRMEMTXREQUEST_EXIT(Ret,CtrlIdx,QueTxBufIdx,MemIdPtr,MemPtr,LenBytePtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRMEMTXFREE_ENTRY
/** \brief Entry point of function Eth_BdrMemTxFree()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRMEMTXFREE_ENTRY(CtrlIdx,QueTxBufIdx,MemId)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRMEMTXFREE_EXIT
/** \brief Exit point of function Eth_BdrMemTxFree()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRMEMTXFREE_EXIT(CtrlIdx,QueTxBufIdx,MemId)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRBUFTXCONFPENDQUEMPTY_ENTRY
/** \brief Entry point of function Eth_BdrBufTxConfPendQuEmpty()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRBUFTXCONFPENDQUEMPTY_ENTRY(CtrlIdx,QueTxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRBUFTXCONFPENDQUEMPTY_EXIT
/** \brief Exit point of function Eth_BdrBufTxConfPendQuEmpty()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRBUFTXCONFPENDQUEMPTY_EXIT(CtrlIdx,QueTxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRBUFTXCONFPENDQUADD_ENTRY
/** \brief Entry point of function Eth_BdrBufTxConfPendQuAdd()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRBUFTXCONFPENDQUADD_ENTRY(CtrlIdx,QueTxBdIdx,BufIdxInt)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRBUFTXCONFPENDQUADD_EXIT
/** \brief Exit point of function Eth_BdrBufTxConfPendQuAdd()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRBUFTXCONFPENDQUADD_EXIT(CtrlIdx,QueTxBdIdx,BufIdxInt)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRBUFTXCONFPENDQUNXT_ENTRY
/** \brief Entry point of function Eth_BdrBufTxConfPendQuNxt()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRBUFTXCONFPENDQUNXT_ENTRY(CtrlIdx,QueTxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_BDRBUFTXCONFPENDQUNXT_EXIT
/** \brief Exit point of function Eth_BdrBufTxConfPendQuNxt()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_BDRBUFTXCONFPENDQUNXT_EXIT(CtrlIdx,QueTxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */


/* == Trace macros for sub module MAC == */










/* -- Trace macros for sub module GEM -- */
/* Trace macros for file Eth_Gem.c */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMINIT_ENTRY
/** \brief Entry point of function Eth_GemInit()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMINIT_ENTRY()
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMINIT_EXIT
/** \brief Exit point of function Eth_GemInit()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMINIT_EXIT()
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMCONTROLLERRESET_ENTRY
/** \brief Entry point of function Eth_GemControllerReset()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMCONTROLLERRESET_ENTRY(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMCONTROLLERRESET_EXIT
/** \brief Exit point of function Eth_GemControllerReset()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_GEMCONTROLLERRESET_EXIT(Ret,CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMCONTROLLERCHECKAFTERRESET_ENTRY
/** \brief Entry point of function Eth_GemControllerCheckAfterReset()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMCONTROLLERCHECKAFTERRESET_ENTRY(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMCONTROLLERCHECKAFTERRESET_EXIT
/** \brief Exit point of function Eth_GemControllerCheckAfterReset()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_GEMCONTROLLERCHECKAFTERRESET_EXIT(Ret,CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMMIIINIT_ENTRY
/** \brief Entry point of function Eth_GemMiiInit()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMMIIINIT_ENTRY(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMMIIINIT_EXIT
/** \brief Exit point of function Eth_GemMiiInit()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_GEMMIIINIT_EXIT(Res,CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMCONTROLLERINIT_ENTRY
/** \brief Entry point of function Eth_GemControllerInit()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMCONTROLLERINIT_ENTRY(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMCONTROLLERINIT_EXIT
/** \brief Exit point of function Eth_GemControllerInit()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_GEMCONTROLLERINIT_EXIT(Ret,CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMCONTROLLERACT_ENTRY
/** \brief Entry point of function Eth_GemControllerAct()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMCONTROLLERACT_ENTRY(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMCONTROLLERACT_EXIT
/** \brief Exit point of function Eth_GemControllerAct()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_GEMCONTROLLERACT_EXIT(Ret,CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMCONTROLLERDEACT_ENTRY
/** \brief Entry point of function Eth_GemControllerDeact()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMCONTROLLERDEACT_ENTRY(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMCONTROLLERDEACT_EXIT
/** \brief Exit point of function Eth_GemControllerDeact()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_GEMCONTROLLERDEACT_EXIT(Ret,CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMINITRXBDREGISTERS_ENTRY
/** \brief Entry point of function Eth_GemInitRxBdRegisters()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMINITRXBDREGISTERS_ENTRY(CtrlIdx,QueRxIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMINITRXBDREGISTERS_EXIT
/** \brief Exit point of function Eth_GemInitRxBdRegisters()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMINITRXBDREGISTERS_EXIT(CtrlIdx,QueRxIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMINITTXBDREGISTERS_ENTRY
/** \brief Entry point of function Eth_GemInitTxBdRegisters()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMINITTXBDREGISTERS_ENTRY(CtrlIdx,QueTxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMINITTXBDREGISTERS_EXIT
/** \brief Exit point of function Eth_GemInitTxBdRegisters()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMINITTXBDREGISTERS_EXIT(CtrlIdx,QueTxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMINITRXBD_ENTRY
/** \brief Entry point of function Eth_GemInitRxBd()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMINITRXBD_ENTRY(CtrlIdx,QueRxIdx,BdRxIdx,BufAddr,BufLen)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMINITRXBD_EXIT
/** \brief Exit point of function Eth_GemInitRxBd()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMINITRXBD_EXIT(CtrlIdx,QueRxIdx,BdRxIdx,BufAddr,BufLen)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMBDRXCLEAR_ENTRY
/** \brief Entry point of function Eth_GemBdRxClear()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMBDRXCLEAR_ENTRY(CtrlIdx,QueRxIdx,BdRxIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMBDRXCLEAR_EXIT
/** \brief Exit point of function Eth_GemBdRxClear()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMBDRXCLEAR_EXIT(CtrlIdx,QueRxIdx,BdRxIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMINITTXBD_ENTRY
/** \brief Entry point of function Eth_GemInitTxBd()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMINITTXBD_ENTRY(CtrlIdx,QueTxBdIdx,BdTxIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMINITTXBD_EXIT
/** \brief Exit point of function Eth_GemInitTxBd()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMINITTXBD_EXIT(CtrlIdx,QueTxBdIdx,BdTxIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMGETNEXTTXBD_ENTRY
/** \brief Entry point of function Eth_GemGetNextTxBd()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMGETNEXTTXBD_ENTRY(CtrlIdx,QueTxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMGETNEXTTXBD_EXIT
/** \brief Exit point of function Eth_GemGetNextTxBd()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_GEMGETNEXTTXBD_EXIT(Res,CtrlIdx,QueTxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMINCNEXTTXBD_ENTRY
/** \brief Entry point of function Eth_GemIncNextTxBd()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMINCNEXTTXBD_ENTRY(CtrlIdx,QueTxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMINCNEXTTXBD_EXIT
/** \brief Exit point of function Eth_GemIncNextTxBd()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMINCNEXTTXBD_EXIT(CtrlIdx,QueTxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMTXBDFILLTX_ENTRY
/** \brief Entry point of function Eth_GemTxBdFillTx()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMTXBDFILLTX_ENTRY(CtrlIdx,QueTxBdIdx,BdTxIdx,pFramInfo)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMTXBDFILLTX_EXIT
/** \brief Exit point of function Eth_GemTxBdFillTx()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMTXBDFILLTX_EXIT(CtrlIdx,QueTxBdIdx,BdTxIdx,pFramInfo)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMTRIGTX_ENTRY
/** \brief Entry point of function Eth_GemTrigTx()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMTRIGTX_ENTRY(CtrlIdx,QueTxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMTRIGTX_EXIT
/** \brief Exit point of function Eth_GemTrigTx()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMTRIGTX_EXIT(CtrlIdx,QueTxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMGETNXTTRANSMITTEDBDIDX_ENTRY
/** \brief Entry point of function Eth_GemGetNxtTransmittedBdIdx()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMGETNXTTRANSMITTEDBDIDX_ENTRY(CtrlIdx,QueTxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMGETNXTTRANSMITTEDBDIDX_EXIT
/** \brief Exit point of function Eth_GemGetNxtTransmittedBdIdx()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_GEMGETNXTTRANSMITTEDBDIDX_EXIT(BdIdx,CtrlIdx,QueTxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMGETNXTRECEIVEDBDINFO_ENTRY
/** \brief Entry point of function Eth_GemGetNxtReceivedBdInfo()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMGETNXTRECEIVEDBDINFO_ENTRY(CtrlIdx,pRxInfo,KeepValidFrame,PrioQue)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMGETNXTRECEIVEDBDINFO_EXIT
/** \brief Exit point of function Eth_GemGetNxtReceivedBdInfo()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMGETNXTRECEIVEDBDINFO_EXIT(CtrlIdx,pRxInfo,KeepValidFrame,PrioQue)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMGETPHYSADDR_ENTRY
/** \brief Entry point of function Eth_GemGetPhysAddr()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMGETPHYSADDR_ENTRY(CtrlIdx,PhysAddrPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMGETPHYSADDR_EXIT
/** \brief Exit point of function Eth_GemGetPhysAddr()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMGETPHYSADDR_EXIT(CtrlIdx,PhysAddrPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMSETPHYSADDR_ENTRY
/** \brief Entry point of function Eth_GemSetPhysAddr()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMSETPHYSADDR_ENTRY(CtrlIdx,PhysAddrPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMSETPHYSADDR_EXIT
/** \brief Exit point of function Eth_GemSetPhysAddr()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMSETPHYSADDR_EXIT(CtrlIdx,PhysAddrPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMWRITEMII_ENTRY
/** \brief Entry point of function Eth_GemWriteMii()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMWRITEMII_ENTRY(CtrlIdx,TrcvIdx,RegIdx,RegVal)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMWRITEMII_EXIT
/** \brief Exit point of function Eth_GemWriteMii()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_GEMWRITEMII_EXIT(RetVal,CtrlIdx,TrcvIdx,RegIdx,RegVal)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMREADMII_ENTRY
/** \brief Entry point of function Eth_GemReadMii()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMREADMII_ENTRY(CtrlIdx,TrcvIdx,RegIdx,RegValPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMREADMII_EXIT
/** \brief Exit point of function Eth_GemReadMii()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_GEMREADMII_EXIT(RetVal,CtrlIdx,TrcvIdx,RegIdx,RegValPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMWAITFORPHYMANDONE_ENTRY
/** \brief Entry point of function Eth_GemWaitForPhyManDone()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMWAITFORPHYMANDONE_ENTRY(CtrlInstIdx,TimeOut)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMWAITFORPHYMANDONE_EXIT
/** \brief Exit point of function Eth_GemWaitForPhyManDone()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_GEMWAITFORPHYMANDONE_EXIT(RetVal,CtrlInstIdx,TimeOut)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMWRITEMMD_ENTRY
/** \brief Entry point of function Eth_GemWriteMmd()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMWRITEMMD_ENTRY(CtrlIdx,TrcvIdx,Mmd,RegAddress,RegVal)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMWRITEMMD_EXIT
/** \brief Exit point of function Eth_GemWriteMmd()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_GEMWRITEMMD_EXIT(RetVal,CtrlIdx,TrcvIdx,Mmd,RegAddress,RegVal)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMREADMMD_ENTRY
/** \brief Entry point of function Eth_GemReadMmd()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMREADMMD_ENTRY(CtrlIdx,TrcvIdx,Mmd,RegAddress,RegValPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMREADMMD_EXIT
/** \brief Exit point of function Eth_GemReadMmd()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_GEMREADMMD_EXIT(RetVal,CtrlIdx,TrcvIdx,Mmd,RegAddress,RegValPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMGETCOUNTERSTATE_ENTRY
/** \brief Entry point of function Eth_GemGetCounterState()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMGETCOUNTERSTATE_ENTRY(CtrlIdx,CtrOffs,CtrValPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMGETCOUNTERSTATE_EXIT
/** \brief Exit point of function Eth_GemGetCounterState()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMGETCOUNTERSTATE_EXIT(CtrlIdx,CtrOffs,CtrValPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMGETCOUNTERVALUES_ENTRY
/** \brief Entry point of function Eth_GemGetCounterValues()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMGETCOUNTERVALUES_ENTRY(CtrlIdx,CounterPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMGETCOUNTERVALUES_EXIT
/** \brief Exit point of function Eth_GemGetCounterValues()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_GEMGETCOUNTERVALUES_EXIT(Ret,CtrlIdx,CounterPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMGETRXSTATS_ENTRY
/** \brief Entry point of function Eth_GemGetRxStats()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMGETRXSTATS_ENTRY(CtrlIdx,RxStatsPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMGETRXSTATS_EXIT
/** \brief Exit point of function Eth_GemGetRxStats()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_GEMGETRXSTATS_EXIT(Ret,CtrlIdx,RxStatsPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMGETTXSTATS_ENTRY
/** \brief Entry point of function Eth_GemGetTxStats()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMGETTXSTATS_ENTRY(CtrlIdx,TxStatsPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMGETTXSTATS_EXIT
/** \brief Exit point of function Eth_GemGetTxStats()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_GEMGETTXSTATS_EXIT(Ret,CtrlIdx,TxStatsPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMGETTXERRORCOUNTERVALUES_ENTRY
/** \brief Entry point of function Eth_GemGetTxErrorCounterValues()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMGETTXERRORCOUNTERVALUES_ENTRY(CtrlIdx,TxErrorCounterValues)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMGETTXERRORCOUNTERVALUES_EXIT
/** \brief Exit point of function Eth_GemGetTxErrorCounterValues()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_GEMGETTXERRORCOUNTERVALUES_EXIT(Ret,CtrlIdx,TxErrorCounterValues)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMCLEARRXIRQFLAG_ENTRY
/** \brief Entry point of function Eth_GemClearRxIrqFlag()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMCLEARRXIRQFLAG_ENTRY(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMCLEARRXIRQFLAG_EXIT
/** \brief Exit point of function Eth_GemClearRxIrqFlag()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMCLEARRXIRQFLAG_EXIT(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMCLEARTXIRQFLAG_ENTRY
/** \brief Entry point of function Eth_GemClearTxIrqFlag()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMCLEARTXIRQFLAG_ENTRY(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMCLEARTXIRQFLAG_EXIT
/** \brief Exit point of function Eth_GemClearTxIrqFlag()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMCLEARTXIRQFLAG_EXIT(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMISRXIRQFLAGSET_ENTRY
/** \brief Entry point of function Eth_GemIsRxIrqFlagSet()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMISRXIRQFLAGSET_ENTRY(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMISRXIRQFLAGSET_EXIT
/** \brief Exit point of function Eth_GemIsRxIrqFlagSet()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_GEMISRXIRQFLAGSET_EXIT(Ret,CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMISTXRXIRQFLAGSET_ENTRY
/** \brief Entry point of function Eth_GemIsTxRxIrqFlagSet()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMISTXRXIRQFLAGSET_ENTRY(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMISTXRXIRQFLAGSET_EXIT
/** \brief Exit point of function Eth_GemIsTxRxIrqFlagSet()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_GEMISTXRXIRQFLAGSET_EXIT(Ret,CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMISTXIRQFLAGSET_ENTRY
/** \brief Entry point of function Eth_GemIsTxIrqFlagSet()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMISTXIRQFLAGSET_ENTRY(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMISTXIRQFLAGSET_EXIT
/** \brief Exit point of function Eth_GemIsTxIrqFlagSet()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_GEMISTXIRQFLAGSET_EXIT(Ret,CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMISRXIRQENABLED_ENTRY
/** \brief Entry point of function Eth_GemIsRxIrqEnabled()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMISRXIRQENABLED_ENTRY(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMISRXIRQENABLED_EXIT
/** \brief Exit point of function Eth_GemIsRxIrqEnabled()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_GEMISRXIRQENABLED_EXIT(Ret,CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMISTXIRQENABLED_ENTRY
/** \brief Entry point of function Eth_GemIsTxIrqEnabled()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMISTXIRQENABLED_ENTRY(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMISTXIRQENABLED_EXIT
/** \brief Exit point of function Eth_GemIsTxIrqEnabled()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_GEMISTXIRQENABLED_EXIT(Ret,CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMSETRXIRQMODE_ENTRY
/** \brief Entry point of function Eth_GemSetRxIrqMode()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMSETRXIRQMODE_ENTRY(CtrlIdx,QueRxIdx,Mode)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMSETRXIRQMODE_EXIT
/** \brief Exit point of function Eth_GemSetRxIrqMode()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMSETRXIRQMODE_EXIT(CtrlIdx,QueRxIdx,Mode)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMSETTXIRQMODE_ENTRY
/** \brief Entry point of function Eth_GemSetTxIrqMode()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMSETTXIRQMODE_ENTRY(CtrlIdx,QueTxBufIdx,Mode)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMSETTXIRQMODE_EXIT
/** \brief Exit point of function Eth_GemSetTxIrqMode()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMSETTXIRQMODE_EXIT(CtrlIdx,QueTxBufIdx,Mode)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMADDPHYSADDRFILTER_ENTRY
/** \brief Entry point of function Eth_GemAddPhysAddrFilter()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMADDPHYSADDRFILTER_ENTRY(CtrlIdx,PhysAddrPtr,AddrIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMADDPHYSADDRFILTER_EXIT
/** \brief Exit point of function Eth_GemAddPhysAddrFilter()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMADDPHYSADDRFILTER_EXIT(CtrlIdx,PhysAddrPtr,AddrIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMREMOVEPHYSADDRFILTER_ENTRY
/** \brief Entry point of function Eth_GemRemovePhysAddrFilter()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMREMOVEPHYSADDRFILTER_ENTRY(CtrlIdx,PhysAddrPtr,AddrIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMREMOVEPHYSADDRFILTER_EXIT
/** \brief Exit point of function Eth_GemRemovePhysAddrFilter()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMREMOVEPHYSADDRFILTER_EXIT(CtrlIdx,PhysAddrPtr,AddrIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMFLUSHPHYSADDRFILTER_ENTRY
/** \brief Entry point of function Eth_GemFlushPhysAddrFilter()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMFLUSHPHYSADDRFILTER_ENTRY(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMFLUSHPHYSADDRFILTER_EXIT
/** \brief Exit point of function Eth_GemFlushPhysAddrFilter()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMFLUSHPHYSADDRFILTER_EXIT(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMPROMISCUOUSMODE_ENTRY
/** \brief Entry point of function Eth_GemPromiscuousMode()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMPROMISCUOUSMODE_ENTRY(CtrlIdx,Action)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMPROMISCUOUSMODE_EXIT
/** \brief Exit point of function Eth_GemPromiscuousMode()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMPROMISCUOUSMODE_EXIT(CtrlIdx,Action)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMGETCURRENTTIME_ENTRY
/** \brief Entry point of function Eth_GemGetCurrentTime()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMGETCURRENTTIME_ENTRY(CtrlIdx,TimeQualPtr,TimeStampPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMGETCURRENTTIME_EXIT
/** \brief Exit point of function Eth_GemGetCurrentTime()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_GEMGETCURRENTTIME_EXIT(Res,CtrlIdx,TimeQualPtr,TimeStampPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMTXTIMESTAMPSAVE_ENTRY
/** \brief Entry point of function Eth_GemTxTimeStampSave()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMTXTIMESTAMPSAVE_ENTRY(CtrlIdx,QueTxBdIdx,BdTxIdx,BufTxIdxInt)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMTXTIMESTAMPSAVE_EXIT
/** \brief Exit point of function Eth_GemTxTimeStampSave()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMTXTIMESTAMPSAVE_EXIT(CtrlIdx,QueTxBdIdx,BdTxIdx,BufTxIdxInt)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMGETEGRESSTIMESTAMP_ENTRY
/** \brief Entry point of function Eth_GemGetEgressTimeStamp()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMGETEGRESSTIMESTAMP_ENTRY(CtrlIdx,BufTxIdxInt,TimeQualPtr,TimeStampPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMGETEGRESSTIMESTAMP_EXIT
/** \brief Exit point of function Eth_GemGetEgressTimeStamp()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMGETEGRESSTIMESTAMP_EXIT(CtrlIdx,BufTxIdxInt,TimeQualPtr,TimeStampPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMGETINGRESSTIMESTAMP_ENTRY
/** \brief Entry point of function Eth_GemGetIngressTimeStamp()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMGETINGRESSTIMESTAMP_ENTRY(CtrlIdx,pRxInfo,pTimeQual,pTimeStamp)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMGETINGRESSTIMESTAMP_EXIT
/** \brief Exit point of function Eth_GemGetIngressTimeStamp()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMGETINGRESSTIMESTAMP_EXIT(CtrlIdx,pRxInfo,pTimeQual,pTimeStamp)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMSETGLOBALTIME_ENTRY
/** \brief Entry point of function Eth_GemSetGlobalTime()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMSETGLOBALTIME_ENTRY(CtrlIdx,TimeStampPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMSETGLOBALTIME_EXIT
/** \brief Exit point of function Eth_GemSetGlobalTime()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_GEMSETGLOBALTIME_EXIT(Ret,CtrlIdx,TimeStampPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMINITTXPRIOBDREGISTERS_ENTRY
/** \brief Entry point of function Eth_GemInitTxPrioBdRegisters()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMINITTXPRIOBDREGISTERS_ENTRY(CtrlIdx,QueTxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMINITTXPRIOBDREGISTERS_EXIT
/** \brief Exit point of function Eth_GemInitTxPrioBdRegisters()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMINITTXPRIOBDREGISTERS_EXIT(CtrlIdx,QueTxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMCLEARPRIOTXIRQFLAG_ENTRY
/** \brief Entry point of function Eth_GemClearPrioTxIrqFlag()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMCLEARPRIOTXIRQFLAG_ENTRY(CtrlIdx,HwQueTx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMCLEARPRIOTXIRQFLAG_EXIT
/** \brief Exit point of function Eth_GemClearPrioTxIrqFlag()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMCLEARPRIOTXIRQFLAG_EXIT(CtrlIdx,HwQueTx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMISPRIOTXIRQGETQUETXBDIDX_ENTRY
/** \brief Entry point of function Eth_GemIsPrioTxIrqGetQueTxBdIdx()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMISPRIOTXIRQGETQUETXBDIDX_ENTRY(CtrlIdx,HwQueTx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMISPRIOTXIRQGETQUETXBDIDX_EXIT
/** \brief Exit point of function Eth_GemIsPrioTxIrqGetQueTxBdIdx()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_GEMISPRIOTXIRQGETQUETXBDIDX_EXIT(Ret,CtrlIdx,HwQueTx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMISPRIOTXIRQENABLED_ENTRY
/** \brief Entry point of function Eth_GemIsPrioTxIrqEnabled()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMISPRIOTXIRQENABLED_ENTRY(CtrlIdx,HwQueTx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMISPRIOTXIRQENABLED_EXIT
/** \brief Exit point of function Eth_GemIsPrioTxIrqEnabled()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_GEMISPRIOTXIRQENABLED_EXIT(Ret,CtrlIdx,HwQueTx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMINITRXPRIOBDREGISTERS_ENTRY
/** \brief Entry point of function Eth_GemInitRxPrioBdRegisters()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMINITRXPRIOBDREGISTERS_ENTRY(CtrlIdx,QueRxIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMINITRXPRIOBDREGISTERS_EXIT
/** \brief Exit point of function Eth_GemInitRxPrioBdRegisters()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMINITRXPRIOBDREGISTERS_EXIT(CtrlIdx,QueRxIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMCLEARPRIORXIRQFLAG_ENTRY
/** \brief Entry point of function Eth_GemClearPrioRxIrqFlag()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMCLEARPRIORXIRQFLAG_ENTRY(CtrlIdx,HwQueRx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMCLEARPRIORXIRQFLAG_EXIT
/** \brief Exit point of function Eth_GemClearPrioRxIrqFlag()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMCLEARPRIORXIRQFLAG_EXIT(CtrlIdx,HwQueRx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMISPRIORXIRQGETQUERXIDX_ENTRY
/** \brief Entry point of function Eth_GemIsPrioRxIrqGetQueRxIdx()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMISPRIORXIRQGETQUERXIDX_ENTRY(CtrlIdx,HwQueRx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMISPRIORXIRQGETQUERXIDX_EXIT
/** \brief Exit point of function Eth_GemIsPrioRxIrqGetQueRxIdx()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_GEMISPRIORXIRQGETQUERXIDX_EXIT(Ret,CtrlIdx,HwQueRx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMISPRIORXIRQENABLED_ENTRY
/** \brief Entry point of function Eth_GemIsPrioRxIrqEnabled()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMISPRIORXIRQENABLED_ENTRY(CtrlIdx,HwQueRx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMISPRIORXIRQENABLED_EXIT
/** \brief Exit point of function Eth_GemIsPrioRxIrqEnabled()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_GEMISPRIORXIRQENABLED_EXIT(Ret,CtrlIdx,HwQueRx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMCHECKFRAMETYPE_ENTRY
/** \brief Entry point of function Eth_GemCheckFrameType()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMCHECKFRAMETYPE_ENTRY(CtrlIdx,pRxInfo)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMCHECKFRAMETYPE_EXIT
/** \brief Exit point of function Eth_GemCheckFrameType()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMCHECKFRAMETYPE_EXIT(CtrlIdx,pRxInfo)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/* Trace macros for file Eth_Irq.c */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMTXRXIRQHDLR_ENTRY
/** \brief Entry point of function Eth_GemTxRxIrqHdlr()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMTXRXIRQHDLR_ENTRY(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_GEMTXRXIRQHDLR_EXIT
/** \brief Exit point of function Eth_GemTxRxIrqHdlr()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_GEMTXRXIRQHDLR_EXIT(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */







/* -- Trace macros for sub module QoS -- */
/* Trace macros for file Eth_Qos.c */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_QOSGETQUETXBUFIDXBYPRIO_ENTRY
/** \brief Entry point of function Eth_QosGetQueTxBufIdxByPrio()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_QOSGETQUETXBUFIDXBYPRIO_ENTRY(CtrlIdx,Priority)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_QOSGETQUETXBUFIDXBYPRIO_EXIT
/** \brief Exit point of function Eth_QosGetQueTxBufIdxByPrio()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_QOSGETQUETXBUFIDXBYPRIO_EXIT(Res,CtrlIdx,Priority)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_QOSTXQUEADD_ENTRY
/** \brief Entry point of function Eth_QosTxQueAdd()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_QOSTXQUEADD_ENTRY(CtrlIdx,QueTxBufIdx,BufIdxInt)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_QOSTXQUEADD_EXIT
/** \brief Exit point of function Eth_QosTxQueAdd()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_QOSTXQUEADD_EXIT(CtrlIdx,QueTxBufIdx,BufIdxInt)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_QOSTXDISPATCHER_ENTRY
/** \brief Entry point of function Eth_QosTxDispatcher()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_QOSTXDISPATCHER_ENTRY()
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_QOSTXDISPATCHER_EXIT
/** \brief Exit point of function Eth_QosTxDispatcher()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_QOSTXDISPATCHER_EXIT()
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_QOSQUERYNXTSTRM_ENTRY
/** \brief Entry point of function Eth_QosQueryNxtStrm()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_QOSQUERYNXTSTRM_ENTRY(CtrlIdx,StrmTreeIdx,CycleSeqAct,pCycleSeqNxt)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_QOSQUERYNXTSTRM_EXIT
/** \brief Exit point of function Eth_QosQueryNxtStrm()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_QOSQUERYNXTSTRM_EXIT(BufIdx,CtrlIdx,StrmTreeIdx,CycleSeqAct,pCycleSeqNxt)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_QOSTXCONFIRMATION_ENTRY
/** \brief Entry point of function Eth_QosTxConfirmation()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_QOSTXCONFIRMATION_ENTRY(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_QOSTXCONFIRMATION_EXIT
/** \brief Exit point of function Eth_QosTxConfirmation()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_QOSTXCONFIRMATION_EXIT(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_QOSPRIORITYRECEIVE_ENTRY
/** \brief Entry point of function Eth_QosPriorityReceive()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_QOSPRIORITYRECEIVE_ENTRY(CtrlIdx,Priority,FilterPriority,RxStatusPtr,Irq)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_QOSPRIORITYRECEIVE_EXIT
/** \brief Exit point of function Eth_QosPriorityReceive()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_QOSPRIORITYRECEIVE_EXIT(CtrlIdx,Priority,FilterPriority,RxStatusPtr,Irq)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_QOSINIT_ENTRY
/** \brief Entry point of function Eth_QosInit()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_QOSINIT_ENTRY()
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_QOSINIT_EXIT
/** \brief Exit point of function Eth_QosInit()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_QOSINIT_EXIT()
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_QOSINITPRIOBDRX_ENTRY
/** \brief Entry point of function Eth_QosInitPrioBdRx()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_QOSINITPRIOBDRX_ENTRY(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_QOSINITPRIOBDRX_EXIT
/** \brief Exit point of function Eth_QosInitPrioBdRx()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_QOSINITPRIOBDRX_EXIT(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_QOSINITPRIOBDTX_ENTRY
/** \brief Entry point of function Eth_QosInitPrioBdTx()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_QOSINITPRIOBDTX_ENTRY(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_QOSINITPRIOBDTX_EXIT
/** \brief Exit point of function Eth_QosInitPrioBdTx()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_QOSINITPRIOBDTX_EXIT(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_QOSINITPRIOBUFTXQUEINFO_ENTRY
/** \brief Entry point of function Eth_QosInitPrioBufTxQueInfo()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_QOSINITPRIOBUFTXQUEINFO_ENTRY(CtrlIdx,QueTxBufIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_QOSINITPRIOBUFTXQUEINFO_EXIT
/** \brief Exit point of function Eth_QosInitPrioBufTxQueInfo()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_QOSINITPRIOBUFTXQUEINFO_EXIT(CtrlIdx,QueTxBufIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_QOSCHECKPRIO_ENTRY
/** \brief Entry point of function Eth_QosCheckPrio()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_QOSCHECKPRIO_ENTRY(CtrlIdx,QueTxBufIdx,RxBdIdx,PrioQue)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_QOSCHECKPRIO_EXIT
/** \brief Exit point of function Eth_QosCheckPrio()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_QOSCHECKPRIO_EXIT(FramePrioQue,CtrlIdx,QueTxBufIdx,RxBdIdx,PrioQue)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_QOSVSWTBEQUENXT_ENTRY
/** \brief Entry point of function Eth_QosVswtBeQueNxt()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_QOSVSWTBEQUENXT_ENTRY(CtrlIdx,StrmTreeIdx,CycleSeqAct,pCycleSeqNxt)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_QOSVSWTBEQUENXT_EXIT
/** \brief Exit point of function Eth_QosVswtBeQueNxt()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_QOSVSWTBEQUENXT_EXIT(Ret,CtrlIdx,StrmTreeIdx,CycleSeqAct,pCycleSeqNxt)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */


/* == Trace macros for sub module TSN == */
/* Trace macros for file Eth_Tsn.c */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_TSNGETCURRENTTIME_ENTRY
/** \brief Entry point of function Eth_TsnGetCurrentTime()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_TSNGETCURRENTTIME_ENTRY(CtrlIdx,TimeQualPtr,TimeStampPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_TSNGETCURRENTTIME_EXIT
/** \brief Exit point of function Eth_TsnGetCurrentTime()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_TSNGETCURRENTTIME_EXIT(Ret,CtrlIdx,TimeQualPtr,TimeStampPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_TSNSETGLOBALTIME_ENTRY
/** \brief Entry point of function Eth_TsnSetGlobalTime()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_TSNSETGLOBALTIME_ENTRY(CtrlIdx,TimeStampPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_TSNSETGLOBALTIME_EXIT
/** \brief Exit point of function Eth_TsnSetGlobalTime()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_TSNSETGLOBALTIME_EXIT(Ret,CtrlIdx,TimeStampPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_TSNSETCORRECTIONTIME_ENTRY
/** \brief Entry point of function Eth_TsnSetCorrectionTime()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_TSNSETCORRECTIONTIME_ENTRY(CtrlIdx,TimeOffsetPtr,RateRatioPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_TSNSETCORRECTIONTIME_EXIT
/** \brief Exit point of function Eth_TsnSetCorrectionTime()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_TSNSETCORRECTIONTIME_EXIT(CtrlIdx,TimeOffsetPtr,RateRatioPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_TSNSETGLOBALTIME_ENTRY
/** \brief Entry point of function Eth_TsnSetGlobalTime()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_TSNSETGLOBALTIME_ENTRY(CtrlIdx,TimeStampPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_TSNSETGLOBALTIME_EXIT
/** \brief Exit point of function Eth_TsnSetGlobalTime()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_TSNSETGLOBALTIME_EXIT(Ret,CtrlIdx,TimeStampPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_TSNSETCORRECTIONTIME_ENTRY
/** \brief Entry point of function Eth_TsnSetCorrectionTime()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_TSNSETCORRECTIONTIME_ENTRY(CtrlIdx,TimeOffsetPtr,RateRatioPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_TSNSETCORRECTIONTIME_EXIT
/** \brief Exit point of function Eth_TsnSetCorrectionTime()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_TSNSETCORRECTIONTIME_EXIT(CtrlIdx,TimeOffsetPtr,RateRatioPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_TSNENABLEEGRESSTIMESTAMP_ENTRY
/** \brief Entry point of function Eth_TsnEnableEgressTimeStamp()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_TSNENABLEEGRESSTIMESTAMP_ENTRY(CtrlIdx,BufId)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_TSNENABLEEGRESSTIMESTAMP_EXIT
/** \brief Exit point of function Eth_TsnEnableEgressTimeStamp()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_TSNENABLEEGRESSTIMESTAMP_EXIT(CtrlIdx,BufId)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_TSNGETEGRESSTIMESTAMP_ENTRY
/** \brief Entry point of function Eth_TsnGetEgressTimeStamp()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_TSNGETEGRESSTIMESTAMP_ENTRY(CtrlIdx,BufId,TimeQualPtr,TimeStampPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_TSNGETEGRESSTIMESTAMP_EXIT
/** \brief Exit point of function Eth_TsnGetEgressTimeStamp()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_TSNGETEGRESSTIMESTAMP_EXIT(CtrlIdx,BufId,TimeQualPtr,TimeStampPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_TSNGETINGRESSTIMESTAMP_ENTRY
/** \brief Entry point of function Eth_TsnGetIngressTimeStamp()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_TSNGETINGRESSTIMESTAMP_ENTRY(CtrlIdx,pRxInfo,pTimeQual,pTimeStamp)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_TSNGETINGRESSTIMESTAMP_EXIT
/** \brief Exit point of function Eth_TsnGetIngressTimeStamp()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_TSNGETINGRESSTIMESTAMP_EXIT(CtrlIdx,pRxInfo,pTimeQual,pTimeStamp)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_TSNTIMESTAMPADD_ENTRY
/** \brief Entry point of function Eth_TsnTimeStampAdd()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_TSNTIMESTAMPADD_ENTRY(TimeStamp1Ptr,TimeStamp2Ptr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_TSNTIMESTAMPADD_EXIT
/** \brief Exit point of function Eth_TsnTimeStampAdd()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_TSNTIMESTAMPADD_EXIT(retval,TimeStamp1Ptr,TimeStamp2Ptr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_TSNTIMESTAMPSUB_ENTRY
/** \brief Entry point of function Eth_TsnTimeStampSub()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_TSNTIMESTAMPSUB_ENTRY(TimeStampMinuendPtr,TimeStampSubtrahendPtr,TimeStampDifferencePt)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_TSNTIMESTAMPSUB_EXIT
/** \brief Exit point of function Eth_TsnTimeStampSub()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_TSNTIMESTAMPSUB_EXIT(retval,TimeStampMinuendPtr,TimeStampSubtrahendPtr,TimeStampDifferencePt)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_TSNTIMESTAMPISGREATEROREQUAL_ENTRY
/** \brief Entry point of function Eth_TsnTimeStampIsGreaterOrEqual()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_TSNTIMESTAMPISGREATEROREQUAL_ENTRY(TimeStamp1Ptr,TimeStamp2Ptr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_TSNTIMESTAMPISGREATEROREQUAL_EXIT
/** \brief Exit point of function Eth_TsnTimeStampIsGreaterOrEqual()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_TSNTIMESTAMPISGREATEROREQUAL_EXIT(Sign,TimeStamp1Ptr,TimeStamp2Ptr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */


/* == Trace macros for sub module TSN == */
/* -- Trace macros for sub module SWC -- */
/* Trace macros for file Eth_Swc.c */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_SWCINIT_ENTRY
/** \brief Entry point of function Eth_SwcInit()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_SWCINIT_ENTRY(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_SWCINIT_EXIT
/** \brief Exit point of function Eth_SwcInit()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_SWCINIT_EXIT(CtrlIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_SWCINITQUEUE_ENTRY
/** \brief Entry point of function Eth_SwcInitQueue()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_SWCINITQUEUE_ENTRY(CtrlIdx,QueTxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_SWCINITQUEUE_EXIT
/** \brief Exit point of function Eth_SwcInitQueue()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_SWCINITQUEUE_EXIT(CtrlIdx,QueTxBdIdx)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_SWCGETCURRENTTIME_ENTRY
/** \brief Entry point of function Eth_SwcGetCurrentTime()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_SWCGETCURRENTTIME_ENTRY(CtrlIdx,TimeQualPtr,TimeStampPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_SWCGETCURRENTTIME_EXIT
/** \brief Exit point of function Eth_SwcGetCurrentTime()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_SWCGETCURRENTTIME_EXIT(CtrlIdx,TimeQualPtr,TimeStampPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_SWCTXTIMESTAMPSAVE_ENTRY
/** \brief Entry point of function Eth_SwcTxTimeStampSave()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_SWCTXTIMESTAMPSAVE_ENTRY(CtrlIdx,QueTxBdIdx,BdTxIdx,BufTxIdxInt)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_SWCTXTIMESTAMPSAVE_EXIT
/** \brief Exit point of function Eth_SwcTxTimeStampSave()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_SWCTXTIMESTAMPSAVE_EXIT(CtrlIdx,QueTxBdIdx,BdTxIdx,BufTxIdxInt)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_SWCGETEGRESSTIMESTAMP_ENTRY
/** \brief Entry point of function Eth_SwcGetEgressTimeStamp()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_SWCGETEGRESSTIMESTAMP_ENTRY(CtrlIdx,BufTxIdxInt,TimeQualPtr,TimeStampPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_SWCGETEGRESSTIMESTAMP_EXIT
/** \brief Exit point of function Eth_SwcGetEgressTimeStamp()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_SWCGETEGRESSTIMESTAMP_EXIT(CtrlIdx,BufTxIdxInt,TimeQualPtr,TimeStampPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_SWCGETINGRESSTIMESTAMP_ENTRY
/** \brief Entry point of function Eth_SwcGetIngressTimeStamp()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_SWCGETINGRESSTIMESTAMP_ENTRY(CtrlIdx,pRxInfo,pTimeQual,pTimeStamp)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_SWCGETINGRESSTIMESTAMP_EXIT
/** \brief Exit point of function Eth_SwcGetIngressTimeStamp()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_SWCGETINGRESSTIMESTAMP_EXIT(CtrlIdx,pRxInfo,pTimeQual,pTimeStamp)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_SWCSETGLOBALTIME_ENTRY
/** \brief Entry point of function Eth_SwcSetGlobalTime()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_SWCSETGLOBALTIME_ENTRY(CtrlIdx,TimeStampPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_SWCSETGLOBALTIME_EXIT
/** \brief Exit point of function Eth_SwcSetGlobalTime()
 **
 ** The first parameter of the macro is the return
 ** value of the function, followed by the arguments
 ** of the function.
 */
#define DBG_ETH_SWCSETGLOBALTIME_EXIT(RetVal,CtrlIdx,TimeStampPtr)
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_TSNTIMESTAMPMAINFUNCTION_ENTRY
/** \brief Entry point of function Eth_TsnTimeStampMainFunction()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_TSNTIMESTAMPMAINFUNCTION_ENTRY()
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_TSNTIMESTAMPMAINFUNCTION_EXIT
/** \brief Exit point of function Eth_TsnTimeStampMainFunction()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_TSNTIMESTAMPMAINFUNCTION_EXIT()
#endif
/** \brief Exclude section from doxygen
 ** @endcond */

/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_SWCMAINFUNCTION_ENTRY
/** \brief Entry point of function Eth_SwcMainFunction()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_SWCMAINFUNCTION_ENTRY()
#endif
/** \brief Exclude section from doxygen
 ** @endcond */
/** @cond
 ** \brief Exclude section from doxygen */
#ifndef DBG_ETH_SWCMAINFUNCTION_EXIT
/** \brief Exit point of function Eth_SwcMainFunction()
 **
 ** The macro takes the function arguments as parameters.
 */
#define DBG_ETH_SWCMAINFUNCTION_EXIT()
#endif
/** \brief Exclude section from doxygen
 ** @endcond */





/*==================[type definitions]======================================*/

/*=================[external function declarations]========================*/

/*==================[internal function declarations]========================*/

/*==================[external constants]====================================*/

/*==================[internal constants]====================================*/

/*==================[external data]=========================================*/

/*==================[internal data]=========================================*/

/*==================[external function definitions]=========================*/

/*==================[internal function definitions]=========================*/

#endif /* ifndef ETH_TRACE_INTERNAL_H */
/*==================[end of file]===========================================*/


