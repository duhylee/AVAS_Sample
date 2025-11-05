#ifndef ETH_IRQ_H
#define ETH_IRQ_H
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
#include <Eth_Cfg.h>          /* Eth configuration */
#include <Os.h>

/*==================[macros]================================================*/

/*==================[macro checks]==========================================*/

/*==================[type definitions]======================================*/

/*==================[external function declarations]========================*/
#define ETH_START_SEC_CODE
#include <Eth_MemMap.h>

#if (ETH_ENABLE_IRQ_ANY == STD_ON)

#if (ETH_HW_CTRL_INST_NO > 1U)
/* In case of AUTOSAR OS the declaration of the ISR is done in the OS */
#if ( !(defined OS_AUTOSAROS_VER && defined Eth_TxRxIrqHdlr_Ctrl1_q0) )
/** \brief Rx interrupt handler
 **
 ** Handles frame reception and transmission interrupts of the controller 0
 **
 ** \ServiceID{0x10}
 ** \Reentrancy{NonReentrant}
 ** \Synchronicity{Synchronous}
 **/
extern ISR(Eth_TxRxIrqHdlr_Ctrl1_q0);
#endif /* ( !(defined OS_AUTOSAROS_VER && defined Eth_TxRxIrqHdlr_Ctrl1_q0) ) */

#if (ETH_QOS_SUPPORT == STD_ON)
#if ( !(defined OS_AUTOSAROS_VER && defined Eth_TxRxIrqHdlr_Ctrl1_q1) )
/** \brief Rx interrupt handler
 **
 ** Handles frame reception and transmission interrupts of the controller 0
 **
 ** \ServiceID{0x10}
 ** \Reentrancy{NonReentrant}
 ** \Synchronicity{Synchronous}
 **/
extern ISR(Eth_TxRxIrqHdlr_Ctrl1_q1);
#endif /* ( !(defined OS_AUTOSAROS_VER && defined Eth_TxRxIrqHdlr_Ctrl1_q1) ) */

#if ( !(defined OS_AUTOSAROS_VER && defined Eth_TxRxIrqHdlr_Ctrl1_q2) )
/** \brief Rx interrupt handler
 **
 ** Handles frame reception and transmission interrupts of the controller 0
 **
 ** \ServiceID{0x10}
 ** \Reentrancy{NonReentrant}
 ** \Synchronicity{Synchronous}
 **/
extern ISR(Eth_TxRxIrqHdlr_Ctrl1_q2);
#endif /* ( !(defined OS_AUTOSAROS_VER && defined Eth_TxRxIrqHdlr_Ctrl1_q2) ) */
#endif /* (ETH_QOS_SUPPORT == STD_ON) */
#endif /* (ETH_HW_CTRL_INST_NO > 1U) */

/* In case of AUTOSAR OS the declaration of the ISR is done in the OS */
#if ( !(defined OS_AUTOSAROS_VER && defined Eth_TxRxIrqHdlr_Ctrl0_q0) )
/** \brief Rx interrupt handler
 **
 ** Handles frame reception and transmission interrupts of the controller 0
 **
 ** \ServiceID{0x10}
 ** \Reentrancy{NonReentrant}
 ** \Synchronicity{Synchronous}
 **/
extern ISR(Eth_TxRxIrqHdlr_Ctrl0_q0);
#endif /* ( !(defined OS_AUTOSAROS_VER && defined Eth_TxRxIrqHdlr_Ctrl0_q0) ) */

#if (ETH_QOS_SUPPORT == STD_ON)
#if ( !(defined OS_AUTOSAROS_VER && defined Eth_TxRxIrqHdlr_Ctrl0_q1) )
/** \brief Rx interrupt handler
 **
 ** Handles frame reception and transmission interrupts of the controller 0
 **
 ** \ServiceID{0x10}
 ** \Reentrancy{NonReentrant}
 ** \Synchronicity{Synchronous}
 **/
extern ISR(Eth_TxRxIrqHdlr_Ctrl0_q1);
#endif /* ( !(defined OS_AUTOSAROS_VER && defined Eth_TxRxIrqHdlr_Ctrl0_q1) ) */

#if ( !(defined OS_AUTOSAROS_VER && defined Eth_TxRxIrqHdlr_Ctrl0_q2) )
/** \brief Rx interrupt handler
 **
 ** Handles frame reception and transmission interrupts of the controller 0
 **
 ** \ServiceID{0x10}
 ** \Reentrancy{NonReentrant}
 ** \Synchronicity{Synchronous}
 **/
extern ISR(Eth_TxRxIrqHdlr_Ctrl0_q2);
#endif /* ( !(defined OS_AUTOSAROS_VER && defined Eth_TxRxIrqHdlr_Ctrl0_q2) ) */
#endif /* (ETH_QOS_SUPPORT == STD_ON) */

#endif /* (ETH_ENABLE_IRQ_ANY == STD_ON) */

#define ETH_STOP_SEC_CODE
#include <Eth_MemMap.h>
/*==================[internal function declarations]========================*/

/*==================[external constants]====================================*/

/*==================[internal constants]====================================*/

/*==================[external data]=========================================*/

/*==================[internal data]=========================================*/

/*==================[external function definitions]=========================*/

/*==================[internal function definitions]=========================*/

#endif /* ifndef ETH_IRQ_H */
/*==================[end of file]===========================================*/

