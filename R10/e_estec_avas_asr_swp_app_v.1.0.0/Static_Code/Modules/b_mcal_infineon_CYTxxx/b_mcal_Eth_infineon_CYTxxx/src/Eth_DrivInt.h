#ifndef ETH_DRIVINT_H
#define ETH_DRIVINT_H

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

/*==================[macros]================================================*/
#ifdef TS_POLYSPACE
#include<Eth_Polyspace_01.h>
/* Polyspace test: To catch all register accesses an dummy array is introduced */
#define ETH_DRIV_CTRL_BASE_ADDR_INIT           &Tst_EbTestRegisterMem,&Tst_EbTestRegisterMem
#else /* TS_POLYSPACE */
/* Eth controller base address */
#define ETH_DRIV_CTRL0_BASE_ADDR   ((P2VAR(volatile Eth_GemRegLayoutType, ETH_CONST, REGSPACE))0x40480000U)
#define ETH_DRIV_CTRL1_BASE_ADDR   ((P2VAR(volatile Eth_GemRegLayoutType, ETH_CONST, REGSPACE))0x40490000U)

#define ETH_DRIV_CTRL_BASE_ADDR_INIT           ETH_DRIV_CTRL0_BASE_ADDR,ETH_DRIV_CTRL1_BASE_ADDR
#endif /* TS_POLYSPACE */

/** \brief Derivative specific macros */
/* ETH_GEM.CTL  */
#define ETH_GEM_CTL_ETH_MODE_Pos                                                                 0U
#define ETH_GEM_CTL_ETH_MODE_Msk                                                        0x00000003U
#define ETH_GEM_CTL_ETH_MODE_MII                                                                 0U
#define ETH_GEM_CTL_ETH_MODE_GMII                                                                1U
#define ETH_GEM_CTL_ETH_MODE_RGMII                                                               2U
#define ETH_GEM_CTL_ETH_MODE_RMII                                                                3U
#define ETH_GEM_CTL_REFCLK_SRC_SEL_Pos                                                           2U
#define ETH_GEM_CTL_REFCLK_SRC_SEL_Msk                                                  0x00000004U
#define ETH_GEM_CTL_REFCLK_DIV_Pos                                                               8U
#define ETH_GEM_CTL_REFCLK_DIV_Msk                                                      0x0000FF00U
#define ETH_GEM_CTL_ENABLED_Pos                                                                 31U
#define ETH_GEM_CTL_ENABLED_Msk                                                         0x80000000U
/* ETH_GEM.STATUS */
#define ETH_GEM_STATUS_PFC_NEGOTIATE_Pos                                                         0U
#define ETH_GEM_STATUS_PFC_NEGOTIATE_Msk                                                0x00000001U
#define ETH_GEM_STATUS_RX_PFC_PAUSED_Pos                                                         8U
#define ETH_GEM_STATUS_RX_PFC_PAUSED_Msk                                                0x0000FF00U

#define ETH_GEM_CTRL_ENABLE( CtrlIdx ) \
  do \
  { \
    uint32 RegValTmp; \
    /* Enable the Eth controller. */ \
    RegValTmp = ETH_GEM_CTRL_READ( CtrlInstIdx, CTL); \
    ETH_GEM_PREP_SET_BITS( RegValTmp, CTL_ENABLED); \
    ETH_GEM_CTRL_WRITE( CtrlInstIdx, CTL, RegValTmp); \
    ETH_DRIV_DSB(); \
  } while( 0U )

#define ETH_GEM_CTRL_DISABLE( CtrlIdx ) \
  do \
  { \
    uint32 RegValTmp; \
    /* Disable the Eth controller. */ \
    RegValTmp = ETH_GEM_CTRL_READ( CtrlInstIdx, CTL); \
    ETH_GEM_PREP_CLEAR_BITS( RegValTmp, CTL_ENABLED); \
    ETH_GEM_CTRL_WRITE( CtrlInstIdx, CTL, RegValTmp); \
    ETH_DRIV_DSB(); \
  } while( 0U )

/*==================[macro checks]==========================================*/

/*==================[type definitions]======================================*/

/*==================[external function declarations]========================*/

/*==================[internal function declarations]========================*/

/*==================[external constants]====================================*/

/*==================[internal constants]====================================*/

/*==================[external data]=========================================*/

/*==================[internal data]=========================================*/

/*==================[external function definitions]=========================*/

/*==================[internal function definitions]=========================*/

#endif /* ifndef ETH_DRIVINT_H */
/*==================[end of file]===========================================*/

