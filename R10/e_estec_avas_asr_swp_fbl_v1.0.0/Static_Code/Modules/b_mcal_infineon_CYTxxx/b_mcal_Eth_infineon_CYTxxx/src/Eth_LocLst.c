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
 * MISRAC2012-1) Deviated Rule: 11.3 (required)
 *    A cast shall not be performed between a pointer to object type and a pointer to a different
 *    object type.
 *
 *    Reason:
 *    The Eth buffer alignment ensures that the pointer cast is always aligned correctly. The
 *    endianness does not have any affected because the value is only used for comparing with a
 *    value of the same pointer cast.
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

#include <Eth_AddrFilt.h>     /* internal module API */
#include <Eth_Int.h>           /* prototype of function */
#include <Eth_Mac.h>           /* Enet functions prototypes */
#include <TSMem.h>
#include <SchM_Eth.h>          /* critical sections */
#include <Eth_Trace.h>         /* debug and trace macros; must be last */


/*==================[version check]=========================================*/

/*==================[macros]================================================*/

/** \brief Definiation of no address index */
#define ETH_LOC_ADDRIDX_NONE 0xFFFFU

#if (ETH_ASSERT_CRITSEC_ENABLED == STD_ON)

/** \brief Mapping of exclusive area enter and exit function for local list processing.  */
#define ETH_ENTER_EXCLUSIVE_AREA_LOCLST() \
  do { \
    SchM_Enter_Eth_SCHM_ETH_EXCLUSIVE_AREA_2(); \
    ETH_ASSERT_CRITSEC_BEGIN( ETH_ASSERT_CRITSEC_2); \
  } while(0U)

#define ETH_EXIT_EXCLUSIVE_AREA_LOCLST() \
  do { \
    ETH_ASSERT_CRITSEC_END( ETH_ASSERT_CRITSEC_2); \
    SchM_Exit_Eth_SCHM_ETH_EXCLUSIVE_AREA_2(); \
  } while(0U)

#else /* (ETH_ASSERT_CRITSEC_ENABLED == STD_ON) */

/** \brief Mapping of exclusive area enter and exit function for local list processing.  */
#define ETH_ENTER_EXCLUSIVE_AREA_LOCLST()  SchM_Enter_Eth_SCHM_ETH_EXCLUSIVE_AREA_2()
#define ETH_EXIT_EXCLUSIVE_AREA_LOCLST()  SchM_Exit_Eth_SCHM_ETH_EXCLUSIVE_AREA_2()

#endif /* (ETH_ASSERT_CRITSEC_ENABLED == STD_ON) */

#define ETH_MULTIUNI_MASK     0x01U         /* multi/uni cast bit */


#if (ETH_UPD_ADDR_FILTER_REFCNT_SUPPORT == STD_ON)

/** \brief Address list: Assigned the reference counter */
#define ETH_LOC_ADDRLST_CNT_ASSIGN( AddrIdx, Value) \
      Eth_AddrFiltPhysAddrPool[(AddrIdx)].Cnt = (Value)

#else /* (ETH_UPD_ADDR_FILTER_REFCNT_SUPPORT == STD_ON) */

/** \brief Address list: Assigned the reference counter: Empty since reference count is disabled.*/
#define ETH_LOC_ADDRLST_CNT_ASSIGN( AddrIdx, Value)

#endif /* (ETH_UPD_ADDR_FILTER_REFCNT_SUPPORT == STD_ON) */

/** \brief Macro to clear a address list entry  */
#define ETH_LOC_ADDRLST_CLEAR( AddrIdx) \
  do { \
    Eth_AddrFiltPhysAddrPool[(AddrIdx)].Addr.AddrHi = 0U; \
    Eth_AddrFiltPhysAddrPool[(AddrIdx)].Addr.AddrLo = 0U; \
    ETH_LOC_ADDRLST_CNT_ASSIGN( (AddrIdx), 0U); \
    Eth_AddrFiltPhysAddrPool[(AddrIdx)].Hash = 0U; \
  } while( 0U )

/** \brief Macro to copy a address list entry  */
#define ETH_LOC_ADDLST_CPY( DestAddrIdx, SrcAddrIdx ) \
  do { \
    Eth_AddrFiltPhysAddrPool[(DestAddrIdx)] = Eth_AddrFiltPhysAddrPool[(SrcAddrIdx)]; \
  } while( 0U )

/*==================[type definitions]======================================*/

#define ETH_ALLZEROS 0U
#define ETH_ALLONES 1U
#define ETH_MULTI_PHYSADDR 2U
#define ETH_UNI_PHYSADDR 3U
typedef uint8 Eth_PhysAddrAssertType;

/*==================[external function declarations]========================*/

/*==================[internal function declarations]========================*/

#define ETH_START_SEC_CODE
#include <Eth_MemMap.h>

#if (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON)

/** \brief Add MAC address to the filter address pool
*
* This function adds provided physical (MAC) Address to the physical address filter pool.
* Remark: This function also updates HW physical address filter.
*
* \param[in] CtrlIdx Controller index
* \param[in] Physical (MAC) Address
* \return E_OK Physical address added to the pool
* \return E_NOT_OK Physical address not added to the pool
*
*/
static FUNC(Std_ReturnType, ETH_CODE) Eth_LocLstAddAddr
(
  uint8 CtrlIdx,
  P2CONST(uint8, AUTOMATIC, ETH_APPL_DATA) PhysAddrPtr
);
/** \brief Removes MAC address from the filter address pool
*
* This function adds provided physical (MAC) Address from the physical address filter pool.
* Remark: This function also updates HW physical address filter.
*
* \param[in] CtrlIdx Controller index
* \param[in] Physical (MAC) Address
* \return E_OK Physical address removed from the pool
* \return E_NOT_OK Physical address not removed from the pool
*
*/
static FUNC(Std_ReturnType, ETH_CODE) Eth_LocLstRemoveAddr
(
  uint8 CtrlIdx,
  P2CONST(uint8, AUTOMATIC, ETH_APPL_DATA) PhysAddrPtr
);
/** \brief Removes all MAC address from the filter address pool
*
* This function removes all physical (MAC) Address from the physical address filter pool.
* Remark: This function also updates HW physical address filter.
*
* \param[in] CtrlIdx Controller index
* \return E_OK Physical address added to the pool
* \return E_NOT_OK Physical address not added to the pool
*
*/
static FUNC(void, ETH_CODE) Eth_LocLstFlush
(
  uint8 CtrlIdx
);
/** \brief Enables promiscuous mode.
*
* This function enables promiscuous mode of the controller and thus all frames are received without
* consideration of the physical address
*
* \param[in] CtrlIdx Controller index
* \return E_OK Promiscuous mode successfully enabled
* \return E_NOT_OK Promiscuous mode was not enabled
*
*/
static FUNC(void, ETH_CODE) Eth_LocLstEnablePromiscuous
(
  uint8 CtrlIdx
);
/** \brief Disables promiscuous mode.
*
* This function disables promiscuous mode of the controller and thus all received multi cast frames
* are filtered if not added to the pool of physical addresses.
*
* \param[in] CtrlIdx Controller index
* \return E_OK Promiscuous mode successfully enabled
* \return E_NOT_OK Promiscuous mode was not enabled
*
*/
static FUNC(void, ETH_CODE) Eth_LocLstDisablePromiscuous
(
  uint8 CtrlIdx
);
/** \brief Local address pool find
*
* This functions searches the local address pool of the provided physical addresses and returns
* TRUE or FALSE if the address is located in the pool
*
* \param[in] CtrlIdx - Controller index
* \param[in] AddrHi - Physical address upper for 4 bytes
* \param[in] AddrLo - Physical address lower for 2 bytes
* \param[out] pAddrIdx - Address index of the found entry in the address pool
* \return TRUE Physical address is in the pool
* \return FALSEE_NOT_OK Physical address is not in the pool
*
*/
static FUNC(boolean, ETH_CODE) Eth_LocAddrPoolFind
(
  const uint8 CtrlIdx,
  const uint32 AddrHi,
  const uint16 AddrLo,
  CONSTP2VAR(uint16, AUTOMATIC, ETH_APPL_DATA) pAddrIdx
);

/** \brief Asserts physical address and returns its type
*
* This function asserts provided physical (MAC) Address and returns its type.
* Remark: This function is used to distinct multicast and unicast addresses and addresses
* 00:00:00:00:00:00 and FF:FF:FF:FF:FF:FF for enabling and disabling promiscuous mode of the
* controller.
*
* \param[in] PhysAddrPtr Physical (MAC) Address
* \return ETH_ALLZEROS Physical address 00:00:00:00:00:00
* \return ETH_ALLONES Physical address FF:FF:FF:FF:FF:FF
* \return ETH_MULTI_PHYSADDR Multicast physical address
* \return ETH_UNI_PHYSADDR Unicast physical address
*/
static FUNC(Eth_PhysAddrAssertType, ETH_CODE) Eth_PhysAddrAssert
(
  P2CONST(uint8, AUTOMATIC, ETH_VAR) PhysAddrPtr
);
/** \brief Compares two physical addresses
*
* This function compares two provided physical addresses and returns TRUE if same and FALSE if
* different
*
* \param[in] PhysAddrPtr1 Physical (MAC) Address 1
* \param[in] PhysAddrPtr2 Physical (MAC) Address 2
* \return TRUE Physical addresses are same
* \return FALSE Physical addresses are different
*
*/
static FUNC(boolean, ETH_CODE) Eth_PhysAddrComp
(
  P2CONST(uint8, AUTOMATIC, ETH_VAR) PhysAddrPtr1,
  P2CONST(uint8, AUTOMATIC, ETH_VAR) PhysAddrPtr2
);
#endif /* (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON) */

#define ETH_STOP_SEC_CODE
#include <Eth_MemMap.h>

/*==================[external constants]====================================*/

/*==================[internal constants]====================================*/
#define ETH_START_SEC_CONST_8
#include <Eth_MemMap.h>

#if (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON)
/* Deviation MISRAC2012-2 */
static CONST(uint8, ETH_CONST) PhysAddrAllOnes[ETH_PHY_ADDRESS_LEN] =
                        { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };
/* Deviation MISRAC2012-2 */
static CONST(uint8, ETH_CONST) PhysAddrAllZeros[ETH_PHY_ADDRESS_LEN] =
                        { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
#endif /* (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON) */

#define ETH_STOP_SEC_CONST_8
#include <Eth_MemMap.h>
/*==================[external data]=========================================*/
#if (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON)

#define ETH_START_SEC_VAR_CLEARED_UNSPECIFIED
#include <Eth_MemMap.h>

/** \brief Variable contains pool of physical addresses for address filtering */
VAR(Eth_AddrFiltPhysAddrPoolType, ETH_VAR) Eth_AddrFiltPhysAddrPool[ETH_RX_MULTICAST_POOL_SIZE_TOTAL_MAX];

#define ETH_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include <Eth_MemMap.h>

#define ETH_START_SEC_VAR_CLEARED_16
#include <Eth_MemMap.h>

/** \brief Variable contains the number of physacal addresses in filter pool */
VAR(uint16, AUTOMATIC) Eth_AddrFiltPhysAddrPoolNo[ETH_CTRL_NO];

#define ETH_STOP_SEC_VAR_CLEARED_16
#include <Eth_MemMap.h>

#endif /* (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON) */
/*==================[internal data]=========================================*/
#define ETH_START_SEC_VAR_CLEARED_8
#include <Eth_MemMap.h>

#if (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON)
/** \brief Variable contains the flag that indicates if controller is set in promiscuous mode */
STATIC VAR(boolean, AUTOMATIC) Eth_PromiscuousModeFlag[ETH_CTRL_NO];
#endif /* (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON) */

#define ETH_STOP_SEC_VAR_CLEARED_8
#include <Eth_MemMap.h>
/*==================[external function definitions]=========================*/

#define ETH_START_SEC_CODE
#include <Eth_MemMap.h>

#if (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON)

FUNC(Std_ReturnType, ETH_CODE) Eth_AddrFiltUpdatePhysAddrFilter
(
  uint8 CtrlIdx,
  P2CONST(uint8, AUTOMATIC, ETH_APPL_DATA) PhysAddrPtr,
  Eth_FilterActionType Action
)
{
  /*check if phys addr is all zeroes, broadcast, unicast or multicast */
  const Eth_PhysAddrAssertType AddrType = Eth_PhysAddrAssert( PhysAddrPtr);
  Std_ReturnType Ret = E_NOT_OK;

  DBG_ETH_ADDRFILTUPDATEPHYSADDRFILTER_ENTRY(CtrlIdx,PhysAddrPtr,Action);

#if (ETH_DEV_ERROR_DETECT == STD_ON)
  if( AddrType == ETH_UNI_PHYSADDR)
  {
    ETH_DET_REPORT_ERROR(ETH_UPDATEPHYSADDRFILTER_SVCID, ETH_E_INV_PARAM);
  }
  else
#endif /* (ETH_DEV_ERROR_DETECT == STD_ON) */
  {
    /* action can be ADD or REMOVE */
    if ( Action == ETH_ADD_TO_FILTER)
    {
      switch (AddrType)
      {
        case ETH_ALLZEROS:
        {
          Eth_LocLstFlush( CtrlIdx);
          Eth_LocLstDisablePromiscuous( CtrlIdx);
          Ret = E_OK;
          break;
        }
        case ETH_ALLONES:
        {
          Eth_LocLstEnablePromiscuous( CtrlIdx);
          Ret = E_OK;
          break;
        }
        case ETH_MULTI_PHYSADDR:
        {
          Ret = Eth_LocLstAddAddr( CtrlIdx, PhysAddrPtr);
          break;
        }
        /* CHECK: NOPARSE */
        case ETH_UNI_PHYSADDR:
        default:
        {
          ETH_UNREACHABLE_CODE_ASSERT(ETH_UPDATEPHYSADDRFILTER_SVCID);
          break;
        }
        /* CHECK: PARSE */
      }
    }
    else
    {
      switch(AddrType)
      {
        case ETH_ALLZEROS:
        {
          Eth_LocLstFlush( CtrlIdx);
          Eth_LocLstDisablePromiscuous( CtrlIdx);
          Ret = E_OK;
          break;
        }
        case ETH_ALLONES:
        {
          Eth_LocLstDisablePromiscuous( CtrlIdx);
          Ret = E_OK;
          break;
        }
        case ETH_MULTI_PHYSADDR:
        {
          Ret = Eth_LocLstRemoveAddr( CtrlIdx, PhysAddrPtr);
          break;
        }
        /* CHECK: NOPARSE */
        case ETH_UNI_PHYSADDR:
        default:
        {
          ETH_UNREACHABLE_CODE_ASSERT(ETH_UPDATEPHYSADDRFILTER_SVCID);
          break;
        }
        /* CHECK: PARSE */
      }
    }
  }

  DBG_ETH_ADDRFILTUPDATEPHYSADDRFILTER_EXIT(Ret,CtrlIdx,PhysAddrPtr,Action);

  return Ret;
}

FUNC(boolean, ETH_CODE) Eth_AddrFiltCheckPhysAddrPool
(
  uint8 CtrlIdx,
  P2CONST(uint8, AUTOMATIC, ETH_APPL_DATA) PhysAddrPtr
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  boolean Ret = FALSE;
  boolean PromFlag;

  DBG_ETH_ADDRFILTCHECKPHYSADDRPOOL_ENTRY(CtrlIdx,PhysAddrPtr);

  TS_AtomicAssign8( PromFlag, Eth_PromiscuousModeFlag[CtrlIdx]);
  if ( PromFlag)
  {
    Ret = TRUE;
  }
  else
  {
    /* Since the physical destination address is always at the begin of the Ethernet frame and
     * the Ethernet frame is always address aligned, we can access to it via pointer.
     */
    /* Deviation MISRAC2012-1 */
    const uint32 AddrHi = *( (P2CONST(uint32, AUTOMATIC, ETH_APPL_DATA)) &PhysAddrPtr[0U] );
    const uint16 AddrLo = *( (P2CONST(uint16, AUTOMATIC, ETH_APPL_DATA)) &PhysAddrPtr[4U] );
    uint16 AddrIdx;

    /* !LINKSTO Eth.EB.EthEnableAllRxMulticast , 1 */
    if((pCtrl->EthEnableAllRxMulticast == FALSE) && (!ETH_MAC_USE_HW_ADDR_FILTER()))
    {
      /* Critical section because this function is called inside Eth_Receive and the local address
       * list can be updated by function Eth_UpdatePhysAddrFilter().
       */
       ETH_ENTER_EXCLUSIVE_AREA_LOCLST();

       Ret = Eth_LocAddrPoolFind( CtrlIdx, AddrHi, AddrLo, &AddrIdx);

       ETH_EXIT_EXCLUSIVE_AREA_LOCLST();
    }
    else
    {
      Ret=TRUE;
    }
  }

  DBG_ETH_ADDRFILTCHECKPHYSADDRPOOL_EXIT(Ret,CtrlIdx,PhysAddrPtr);
  return Ret;
}

FUNC(void, ETH_CODE) Eth_AddrFiltPhysAddrFilterInit
(
  uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const uint16 PoolIdxStart = pCtrl->OffsetRxMulticastPoolIdx;
  const uint16 PoolIdxEnd = PoolIdxStart + pCtrl->RxMulticastPoolSize;
  uint16 Idx;

  DBG_ETH_ADDRFILTPHYSADDRFILTERINIT_ENTRY(CtrlIdx);

  /* Reset of whole local address list */
  for( Idx = PoolIdxStart; Idx < PoolIdxEnd; Idx++)
  {
    ETH_LOC_ADDRLST_CLEAR( Idx);
  }
  Eth_LocLstFlush( CtrlIdx);

  TS_AtomicAssign8( Eth_PromiscuousModeFlag[CtrlIdx], pCtrl->EnablePromiscuousMode);

  DBG_ETH_ADDRFILTPHYSADDRFILTERINIT_EXIT(CtrlIdx);

  return;
}

#endif /* (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON)*/

#define ETH_STOP_SEC_CODE
#include <Eth_MemMap.h>

/*==================[internal function definitions]=========================*/

#define ETH_START_SEC_CODE
#include <Eth_MemMap.h>

#if (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON)

/* !LINKSTO Eth.EB.UpdatePhysAddrFilterRefCount.01, 1 */
/* !LINKSTO Eth.EB.UpdatePhysAddrFilterRefCount.OverflowDet, 1 */
static FUNC(Std_ReturnType, ETH_CODE) Eth_LocLstAddAddr
(
  uint8 CtrlIdx,
  P2CONST(uint8, AUTOMATIC, ETH_APPL_DATA) PhysAddrPtr
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const uint16 AddrIdxStart = pCtrl->OffsetRxMulticastPoolIdx;
  const uint16 AddrIdxEnd = AddrIdxStart + Eth_AddrFiltPhysAddrPoolNo[CtrlIdx];
  Std_ReturnType Ret = E_NOT_OK;
  boolean ReportDet = FALSE;

  DBG_ETH_LOCLSTADDADDR_ENTRY(CtrlIdx,PhysAddrPtr);

  /* Critical section because Eth_AddrFiltPhysAddrPool and Eth_AddrFiltPhysAddrPoolNo can be read during
   * Eth_Receive handling.
   */
  ETH_ENTER_EXCLUSIVE_AREA_LOCLST();
  /* Check if physical address filter pool is not full */
  if ( AddrIdxEnd < (AddrIdxStart + pCtrl->RxMulticastPoolSize))
  {
    uint32 AddrHi;
    uint16 AddrLo;
    uint16 InsAddrIdx;
    boolean Found;

    /* Split destination MAC into AddHi and AddLo */
    ETH_ADDRFILT_ADDRSPLIT( AddrHi, AddrLo, PhysAddrPtr );

    /* Search for the address in the pool. */
    Found = Eth_LocAddrPoolFind( CtrlIdx, AddrHi, AddrLo, &InsAddrIdx);

    if( ! Found )
    {
      /* Address is not in the pool, thus add the address at position InsAddIdx */
      uint16 AddrIdx;

      /* Move of the following/upper entries to make free space for new entry */
      for( AddrIdx = AddrIdxEnd; AddrIdx > InsAddrIdx; AddrIdx--)
      {
        ETH_LOC_ADDLST_CPY( AddrIdx, AddrIdx - 1U );
      }
      /* Add new entry and increase the index of the next free entry in the pool. */
      Eth_AddrFiltPhysAddrPool[AddrIdx].Addr.AddrHi = AddrHi;
      Eth_AddrFiltPhysAddrPool[AddrIdx].Addr.AddrLo = AddrLo;
      ETH_LOC_ADDRLST_CNT_ASSIGN( (AddrIdx), 1U);
      /* increase number of addresses in pool */
      Eth_AddrFiltPhysAddrPoolNo[CtrlIdx]++;

      /* !LINKSTO Eth.EB.EthEnableAllRxMulticast , 1 */
      if( pCtrl->EthEnableAllRxMulticast  == FALSE)
      {
        /* Add to HW hash table */
        Eth_MacFpLst[pCtrl->MacFpLstIdx].MacAddPhysAddrFilterFp( CtrlIdx, PhysAddrPtr, InsAddrIdx);
      }
      Ret = E_OK;
    }
#if (ETH_UPD_ADDR_FILTER_REFCNT_SUPPORT == STD_ON)
    else
    {
      /* Address is already in pool, increment ref counter. */
      if( Eth_AddrFiltPhysAddrPool[InsAddrIdx].Cnt < ETH_16BIT_MAX )
      {
        Eth_AddrFiltPhysAddrPool[InsAddrIdx].Cnt++;
        Ret = E_OK;
      }
      else
      {
        ReportDet = TRUE;
      }
    }
#endif /* (ETH_UPD_ADDR_FILTER_REFCNT_SUPPORT == STD_ON) */
  }
  else
  {
    ReportDet = TRUE;
  }
  /* End of critical section. */
  ETH_EXIT_EXCLUSIVE_AREA_LOCLST();
  /* External API shall not be called inside a critical section, thus we call DET here. */
  if( TRUE == ReportDet)
  {
    ETH_DET_REPORT_ERROR(ETH_UPDATEPHYSADDRFILTER_SVCID, ETH_E_PHYSADDRFILTER_POOL_FULL);
  }

  DBG_ETH_LOCLSTADDADDR_EXIT(Ret,CtrlIdx,PhysAddrPtr);
  return Ret;
}

/* !LINKSTO Eth.EB.UpdatePhysAddrFilterRefCount.01, 1 */
static FUNC(Std_ReturnType, ETH_CODE) Eth_LocLstRemoveAddr
(
  uint8 CtrlIdx,
  P2CONST(uint8, AUTOMATIC, ETH_APPL_DATA) PhysAddrPtr
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const uint16 AddrIdxStart = pCtrl->OffsetRxMulticastPoolIdx;
  const uint16 AddrIdxEnd = AddrIdxStart + Eth_AddrFiltPhysAddrPoolNo[CtrlIdx];
  uint32 AddrHi;
  uint16 AddrLo;
  uint16 RemAddrIdx;
  boolean Found;
  Std_ReturnType Ret = E_NOT_OK;

  DBG_ETH_LOCLSTREMOVEADDR_ENTRY(CtrlIdx,PhysAddrPtr);

  /* Split destination MAC into AddHi and AddLo */
  ETH_ADDRFILT_ADDRSPLIT( AddrHi, AddrLo, PhysAddrPtr );

  /* Critical section because PhyAddrPool and PhysAddrPoolIdx can be read during Eth_Receive
   * handling.
   */
  ETH_ENTER_EXCLUSIVE_AREA_LOCLST();
  /* Search for the address in the pool. */
  Found = Eth_LocAddrPoolFind( CtrlIdx, AddrHi, AddrLo, &RemAddrIdx);

  if( Found )
  {
#if (ETH_UPD_ADDR_FILTER_REFCNT_SUPPORT == STD_ON)
    if( Eth_AddrFiltPhysAddrPool[RemAddrIdx].Cnt > 1U)
    {
      /* Decrement the reference counter only (MC stays in the filter). */
      Eth_AddrFiltPhysAddrPool[RemAddrIdx].Cnt--;
      Ret = E_OK;
    }
    else
#endif /* (ETH_UPD_ADDR_FILTER_REFCNT_SUPPORT == STD_ON) */
    {
      uint16 AddrIdx;
#if ( ETH_VIRT_ROLE == ETH_VIRT_ROLE_ETH)
      /* !LINKSTO Eth.EB.EthEnableAllRxMulticast , 1 */
      if( pCtrl->EthEnableAllRxMulticast  == FALSE)
      {
        /* Remove from HW hash table */
        Eth_MacFpLst[pCtrl->MacFpLstIdx].MacRemovePhysAddrFilterFp( CtrlIdx, PhysAddrPtr, RemAddrIdx);
      }
#endif /* ( ETH_VIRT_ROLE != ETH_VIRT_ROLE_ETH) */

      /* Move of the upper entries one step down */
      for( AddrIdx = RemAddrIdx; AddrIdx < (AddrIdxEnd - 1U); AddrIdx++)
      {
        ETH_LOC_ADDLST_CPY( AddrIdx, AddrIdx + 1U );
      }
      /* Decrease number of entry in the pool */
      Eth_AddrFiltPhysAddrPoolNo[CtrlIdx]--;

      Ret = E_OK;
    }
  }
  ETH_EXIT_EXCLUSIVE_AREA_LOCLST();

  DBG_ETH_LOCLSTREMOVEADDR_EXIT(Ret,CtrlIdx,PhysAddrPtr);
  return Ret;
}

static FUNC(void, ETH_CODE) Eth_LocLstFlush
(
  uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);

  DBG_ETH_LOCLSTFLUSH_ENTRY(CtrlIdx);

  /* Critical section because variable is accessed by Eth_Receive() too. */
  ETH_ENTER_EXCLUSIVE_AREA_LOCLST();
  /* Reset last pool member index
   * No need to erase previous entries to the pool as they will be rewritten */
  Eth_AddrFiltPhysAddrPoolNo[CtrlIdx] = 0U;

  ETH_EXIT_EXCLUSIVE_AREA_LOCLST();

   /* !LINKSTO Eth.EB.EthEnableAllRxMulticast , 1 */
  if( pCtrl->EthEnableAllRxMulticast  == FALSE)
  {
    /* Reset GAUR & GALR */
    Eth_MacFpLst[pCtrl->MacFpLstIdx].MacFlushPhysAddrFilterFp( CtrlIdx);
  }

  DBG_ETH_LOCLSTFLUSH_EXIT(CtrlIdx);

  return;
}

static FUNC(void, ETH_CODE) Eth_LocLstEnablePromiscuous
(
  uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);

  DBG_ETH_LOCLSTENABLEPROMISCUOUS_ENTRY(CtrlIdx);

  Eth_MacFpLst[pCtrl->MacFpLstIdx].MacPromiscuousModeFp( CtrlIdx, TRUE);
  TS_AtomicAssign8( Eth_PromiscuousModeFlag[CtrlIdx], TRUE);

  DBG_ETH_LOCLSTENABLEPROMISCUOUS_EXIT(CtrlIdx);
  return;
}

static FUNC(void, ETH_CODE) Eth_LocLstDisablePromiscuous
(
  uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);

  DBG_ETH_LOCLSTDISABLEPROMISCUOUS_ENTRY(CtrlIdx);

  Eth_MacFpLst[pCtrl->MacFpLstIdx].MacPromiscuousModeFp( CtrlIdx, FALSE);
  TS_AtomicAssign8( Eth_PromiscuousModeFlag[CtrlIdx], FALSE);

  DBG_ETH_LOCLSTDISABLEPROMISCUOUS_EXIT(CtrlIdx);

  return;
}

static FUNC(boolean, ETH_CODE) Eth_LocAddrPoolFind
(
  const uint8 CtrlIdx,
  const uint32 AddrHi,
  const uint16 AddrLo,
  CONSTP2VAR(uint16, AUTOMATIC, ETH_APPL_DATA) pAddrIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const sint32 AddrIdxStart = (sint32)pCtrl->OffsetRxMulticastPoolIdx;
  sint32 AddrIdxRight = AddrIdxStart + (sint32)Eth_AddrFiltPhysAddrPoolNo[CtrlIdx] - 1;
  sint32 AddrIdxLeft = AddrIdxStart;
  sint32 AddrIdx = 0;
  boolean Found = FALSE;

  /* The address list is sorted AddLo (first criteria) and AddHi (second criteria) because
   * it is probable that AddHi are the same for most entries.
   */
  while(AddrIdxLeft <= AddrIdxRight) /* binary search */
  {
    AddrIdx = (AddrIdxLeft + AddrIdxRight)/2 ;
    if( AddrLo > Eth_AddrFiltPhysAddrPool[AddrIdx].Addr.AddrLo )
    {
      AddrIdxLeft = AddrIdx+1;
    }
    else if(AddrLo < Eth_AddrFiltPhysAddrPool[AddrIdx].Addr.AddrLo)
    {
      AddrIdxRight = AddrIdx-1 ;
    }
    else
    {
      if( AddrHi > Eth_AddrFiltPhysAddrPool[AddrIdx].Addr.AddrHi )
      {
        AddrIdxLeft = AddrIdx+1;
      }
      else if( AddrHi < Eth_AddrFiltPhysAddrPool[AddrIdx].Addr.AddrHi )
      {
        AddrIdxRight = AddrIdx-1;
      }
      else
      {
        /* The address is found in the pool, exit loop */
        Found = TRUE;
        AddrIdxLeft = AddrIdx;
        break;
      }
    }
  }
  /* Return the index of the found address resp. where the address shall be insert */
  *pAddrIdx = (uint16)AddrIdxLeft;

  return Found;
}

static FUNC(Eth_PhysAddrAssertType, ETH_CODE) Eth_PhysAddrAssert
(
  P2CONST(uint8, AUTOMATIC, ETH_VAR) PhysAddrPtr
)
{
  Eth_PhysAddrAssertType Ret;

  if( Eth_PhysAddrComp( PhysAddrPtr, PhysAddrAllOnes) == TRUE)
  {
    Ret = ETH_ALLONES;
  }
  else if( Eth_PhysAddrComp( PhysAddrPtr, PhysAddrAllZeros) == TRUE)
  {
    Ret = ETH_ALLZEROS;
  }
  else
  {
    if( ( PhysAddrPtr[0] & ETH_MULTIUNI_MASK) != 0x00U)
    {
      Ret = ETH_MULTI_PHYSADDR;
    }
    else
    {
      Ret = ETH_UNI_PHYSADDR;
    }
  }
  return Ret;
}

static FUNC(boolean, ETH_CODE) Eth_PhysAddrComp
(
  P2CONST(uint8, AUTOMATIC, ETH_VAR) PhysAddrPtr1,
  P2CONST(uint8, AUTOMATIC, ETH_VAR) PhysAddrPtr2
)
{
  const Std_ReturnType RetCmp = TS_MemCmp(PhysAddrPtr1, PhysAddrPtr2, ETH_PHY_ADDRESS_LEN);
  boolean Ret;

  if( RetCmp == E_OK )
  {
    Ret = TRUE;
  }
  else
  {
    Ret = FALSE;
  }
  return Ret;
}
#endif /* (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON) */

#define ETH_STOP_SEC_CODE
#include <Eth_MemMap.h>

/*==================[end of file]===========================================*/

