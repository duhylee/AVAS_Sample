
#ifndef ETH_ADDRFILT_H
#define ETH_ADDRFILT_H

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
#include <Eth_GeneralTypes.h>
#include <Eth_Cfg.h>           /* Eth configuration */

/*==================[macros]================================================*/
/** \brief Macro to split MAC address from byte array into AddrHi and AddLo  */
#define ETH_ADDRFILT_ADDRSPLIT( AddrHi, AddrLo, pPhysAddr ) \
  do { \
    TS_MemCpy( &(AddrHi), &(pPhysAddr)[0U], sizeof(uint32)); \
    TS_MemCpy( &(AddrLo), &(pPhysAddr)[sizeof(uint32)], sizeof(uint16)); \
  } while( 0U )

/** \brief Macro to join MAC address from AddrHi and AddLo into byte array */
#define ETH_ADDRFILT_ADDRJOIN( pPhysAddr, AddrHi, AddrLo ) \
  do { \
    TS_MemCpy( (P2VAR(void,AUTOMATIC,ETH_APPL_DATA))&(pPhysAddr)[0U],&(AddrHi),sizeof(uint32)); \
    TS_MemCpy( (P2VAR(void,AUTOMATIC,ETH_APPL_DATA))&(pPhysAddr)[sizeof(uint32)], &(AddrLo), \
                                                                                sizeof(uint16)); \
  } while( 0U )

/** \brief Macro to join MAC address from AddrHi and AddLo into byte array */
#define ETH_ADDRFILT_ADDRLST_GET_MAC( pPhysAddr, AddrIdx ) \
    ETH_ADDRFILT_ADDRJOIN( pPhysAddr, Eth_AddrFiltPhysAddrPool[(AddrIdx)].Addr.AddrHi, \
                                 Eth_AddrFiltPhysAddrPool[(AddrIdx)].Addr.AddrLo \
                    )

/*==================[macro checks]==========================================*/

/*==================[type definitions]======================================*/
/** \brief Struct for dest MAC address */
typedef struct
{
  uint32 AddrHi;  /* Upper 4 bypte of the dest MAC address */
  uint16 AddrLo;  /* Lower 2 bytes of the dest MAC addres */
} Eth_AddrFiltDestAddrType;

typedef struct
{
  /** \brief phys address in pool  */
  Eth_AddrFiltDestAddrType Addr;
#if (ETH_UPD_ADDR_FILTER_REFCNT_SUPPORT == STD_ON)
  /** \brief Reference counter */
  uint16 Cnt;
#endif /* (ETH_UPD_ADDR_FILTER_REFCNT_SUPPORT == STD_ON) */
  /** \brief phys address hash value */
  uint8 Hash;
} Eth_AddrFiltPhysAddrPoolType;
/*==================[external function declarations]========================*/

#define ETH_START_SEC_CODE
#include <Eth_MemMap.h>

#if (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON)

/** \brief Address filter update physcial adddress filter
*
* This functions add or remove the provided multicast address in the multicast filter for filterting
* received frames.
*
* \param[in] CtrlIdx Controller index
* \param[in] PhysAddrPtr Pointer to physical address
* \param[in] Action Indication to add or remove the provided physical address in the filter
* \return E_OK Update of physcal address was successful
* \return E_NOT_OK Update of physcal address was not successful
*
*/
extern FUNC(Std_ReturnType, ETH_CODE) Eth_AddrFiltUpdatePhysAddrFilter
(
  uint8 CtrlIdx,
  P2CONST(uint8, AUTOMATIC, ETH_APPL_DATA) PhysAddrPtr,
  Eth_FilterActionType Action
);

/** \brief Check if the physical address is located in the pool of addresses.
*
* This functions searches the pool of physical addresses and returns TRUE or FALSE if the address
* is located in the pool. If promiscuous mode is enabled, function always returns TRUE
*
* \param[in] CtrlIdx Controller index
* \param[in] PhysAddrPtr Pointer to physical address
* \return TRUE Physical address is in the pool and promiscuous mode is enabled
* \return FALSEE_NOT_OK Physical address is not in the pool
*
*/
extern FUNC(boolean, ETH_CODE) Eth_AddrFiltCheckPhysAddrPool
(
  uint8 CtrlIdx,
  P2CONST(uint8, AUTOMATIC, ETH_APPL_DATA) PhysAddrPtr
);
/** \brief Initialization of the physical address filter.
*
* This functions reads the configuration setting of the promiscuous mode for the controller and
* sets the promiscuous mode flag accordingly.
*
* \param[in] CtrlIdx Controller index
*
*/
extern FUNC(void, ETH_CODE) Eth_AddrFiltPhysAddrFilterInit
(
  uint8 CtrlIdx
);
#endif /* (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON) */

#define ETH_STOP_SEC_CODE
#include <Eth_MemMap.h>

/*==================[internal function declarations]========================*/

/*==================[external constants]====================================*/

/*==================[internal constants]====================================*/

/*==================[external data]=========================================*/
#if (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON)

#define ETH_START_SEC_VAR_CLEARED_UNSPECIFIED
#include <Eth_MemMap.h>

/** \brief Variable contains pool of physical addresses for address filtering */
extern VAR(Eth_AddrFiltPhysAddrPoolType, ETH_VAR)
                                        Eth_AddrFiltPhysAddrPool[ETH_RX_MULTICAST_POOL_SIZE_TOTAL_MAX];

#define ETH_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include <Eth_MemMap.h>

#define ETH_START_SEC_VAR_CLEARED_16
#include <Eth_MemMap.h>

/** \brief Variable contains the number of physacal addresses in filter pool */
extern VAR(uint16, AUTOMATIC) Eth_AddrFiltPhysAddrPoolNo[ETH_CTRL_NO];

#define ETH_STOP_SEC_VAR_CLEARED_16
#include <Eth_MemMap.h>

#endif /*(ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON)*/
/*==================[internal data]=========================================*/

/*==================[external function definitions]=========================*/

/*==================[internal function definitions]=========================*/

#endif /* ifndef ETH_ADDRFILT_H */
/*==================[end of file]===========================================*/

