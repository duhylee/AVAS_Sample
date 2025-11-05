#ifndef ETH_COUNTER_H
#define ETH_COUNTER_H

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
/*
 ********************************************************************************
 * MMC counter offset macros (for API Eth_GetCounterState())
 ********************************************************************************
 */

/*  MMC Registers  */
#define ETH_GEM_OCTETS_TXED_BOTTOM                                                            0x00U
#define ETH_GEM_OCTETS_TXED_TOP                                                               0x04U
#define ETH_GEM_FRAMES_TXED_OK                                                                0x08U
#define ETH_GEM_BROADCAST_TXED                                                                0x0CU
#define ETH_GEM_MULTICAST_TXED                                                                0x10U
#define ETH_GEM_PAUSE_FRAMES_TXED                                                             0x14U
#define ETH_GEM_FRAMES_TXED_64                                                                0x18U
#define ETH_GEM_FRAMES_TXED_65                                                                0x1CU
#define ETH_GEM_FRAMES_TXED_128                                                               0x20U
#define ETH_GEM_FRAMES_TXED_256                                                               0x24U
#define ETH_GEM_FRAMES_TXED_512                                                               0x28U
#define ETH_GEM_FRAMES_TXED_1024                                                              0x2CU
#define ETH_GEM_FRAMES_TXED_1519                                                              0x30U
#define ETH_GEM_TX_UNDERRUNS                                                                  0x34U
#define ETH_GEM_SINGLE_COLLISIONS                                                             0x38U
#define ETH_GEM_MULTIPLE_COLLISIONS                                                           0x3CU
#define ETH_GEM_EXCESSIVE_COLLISIONS                                                          0x40U
#define ETH_GEM_LATE_COLLISIONS                                                               0x44U
#define ETH_GEM_DEFERRED_FRAMES                                                               0x48U
#define ETH_GEM_CRS_ERRORS                                                                    0x4CU
#define ETH_GEM_OCTETS_RXED_BOTTOM                                                            0x50U
#define ETH_GEM_OCTETS_RXED_TOP                                                               0x54U
#define ETH_GEM_FRAMES_RXED_OK                                                                0x58U
#define ETH_GEM_BROADCAST_RXED                                                                0x5CU
#define ETH_GEM_MULTICAST_RXED                                                                0x60U
#define ETH_GEM_PAUSE_FRAMES_RXED                                                             0x64U
#define ETH_GEM_FRAMES_RXED_64                                                                0x68U
#define ETH_GEM_FRAMES_RXED_65                                                                0x6CU
#define ETH_GEM_FRAMES_RXED_128                                                               0x70U
#define ETH_GEM_FRAMES_RXED_256                                                               0x74U
#define ETH_GEM_FRAMES_RXED_512                                                               0x78U
#define ETH_GEM_FRAMES_RXED_1024                                                              0x7CU
#define ETH_GEM_FRAMES_RXED_1519                                                              0x80U
#define ETH_GEM_UNDERSIZE_FRAMES                                                              0x84U
#define ETH_GEM_EXCESSIVE_RX_LENGTH                                                           0x88U
#define ETH_GEM_RX_JABBERS                                                                    0x8CU
#define ETH_GEM_FCS_ERRORS                                                                    0x90U
#define ETH_GEM_RX_LENGTH_ERRORS                                                              0x94U
#define ETH_GEM_RX_SYMBOL_ERRORS                                                              0x98U
#define ETH_GEM_ALIGNMENT_ERRORS                                                              0x9CU
#define ETH_GEM_RX_RESOURCE_ERRORS                                                            0xA0U
#define ETH_GEM_RX_OVERRUNS                                                                   0xA4U
#define ETH_GEM_RX_IP_CK_ERRORS                                                               0xA8U
#define ETH_GEM_RX_TCP_CK_ERRORS                                                              0xACU
#define ETH_GEM_RX_UDP_CK_ERRORS                                                              0xB0U
#define ETH_GEM_AUTO_FLUSHED_PKTS                                                             0xB4U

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

#endif /* ifndef ETH_COUNTER_H */
/*==================[end of file]===========================================*/
