#ifndef ETH_TYPES_H
#define ETH_TYPES_H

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
 * MISRAC2012-1) Deviated Rule: 20.7 (required)
 *   Expressions resulting from the expansion of macro parameters shall be enclosed in parentheses.
 *
 *   Reason:
 *   The AUTOSAR compiler abstraction requires these definitions in this way. Declarations,
 *   function arguments and function return value cannot be enclosed in parentheses due to C
 *   syntax.
 *
 */

/*==================[inclusions]============================================*/

#include <Eth_GeneralTypes.h>  /* AUTOSAR Ethernet general types. */
#ifndef ETH_NO_CFG_REQUIRED
/* Always include pre-compile-time information - needed by own and foreign modules */
/* don't mix PBcfg or Lcfg symbolic name values into Cfg since those headerfiles are included
 * anyway right afterwards
 */
#define ETH_NO_CFGCLASSMIX_REQUIRED
#include <Eth_Cfg.h>              /* pre-compile-time configuration */
#endif /* ETH_NO_CFG_REQUIRED */

/*==================[macros]================================================*/

/* Maximum values of different types. */
#define ETH_32BIT_MAX   0xFFFFFFFFU
#define ETH_16BIT_MAX       0xFFFFU

#ifndef RxdStatsCrcAlignErrors
/** \brief Eth_RxStatsType was included in Eth_GeneralTypes.h file by Elektrobit long before it was
 *   specified in Autosar. The according RfC includes a typo (RxdStatsCrcAlignErrors) and it was
 *   used as it was defined there. In Eth_GeneralTypes.h this typo was fixed in Base version 5.0.28
 *   and additional a RxdStatsCrcAlignErrors define exists.
 *   This define is only created if RxdStatsCrcAlignErrors define does not exist and is used to
 *   prevent compile errors if this driver is used in an older ACG version */
#define RxStatsCrcAlignErrors RxdStatsCrcAlignErrors
#endif

#ifndef ETH_BUFIDXTYPE_INVALID
/** \brief Invalid buffer index (i.e. max value). Due to backward compatibility,
 * if the define is not part of the general Eth_GeneralTypes.h file it will be
 * defined in Eth_Types.h file.
 */
#define ETH_BUFIDXTYPE_INVALID ((Eth_BufIdxType) 0xFFFFFFFFU)
#endif

/* Eth_ReadMii RegVal invalid value */
#define ETH_READMII_REGVAL_INVALD ETH_16BIT_MAX

/* Eth_ReadMmd RegVal invalid value */
#define ETH_READMMD_REGVAL_INVALD ETH_16BIT_MAX

/* Eth_GetCounterState CtrlVal invalid value */
#define ETH_GETCOUNTERSTATE_CTRLVAL_INVALD ETH_32BIT_MAX

/* Eth_GetCounterValues Eth_CounterType fields invalid value */
#define ETH_GETCOUNTERVALUES_COUNTER_VALUE_INVALD ETH_32BIT_MAX

/*==================[type definitions]======================================*/
#ifndef ETH_RETRANSMITINFOTYPE_DEF
/** \brief Retransmit info type definition macro. Due to backward compartibility,
 * if this define is not part of the general Eth_GeneralTypes.h file it will be
 * defined in Eth_Types.h file.
 */
#define ETH_RETRANSMITINFOTYPE_DEF
/** \brief Retransmit info type (used for API Eth_Retransmit()) */
typedef struct {
  uint8 Priority;
  boolean TxConfirmation;
  P2VAR(uint8, TYPEDEF, AUTOSAR_COMSTACKDATA) PhysAddrPtr;
} Eth_RetransmitInfoType;
#endif

#ifndef ETH_BUFLISTTYPE_DEF
/** \brief Buffer list type definition macro. Due to backward compartibility,
 * if this define is not part of the general Eth_GeneralTypes.h file it will be
 * defined in Eth_Types.h file.
 */
#define ETH_BUFLISTTYPE_DEF
/** \brief Buffer list type (used for API Eth_TransmitBufList()). Due to backward
 * compartibility, if this struct is not part of the general Eth_GeneralTypes.h file
 * it will be defined in Eth_Types.h file.
 */
typedef struct
{
  P2VAR(Eth_DataType, TYPEDEF, AUTOSAR_COMSTACKDATA) BufPtr;
  uint16 LenByte;
} Eth_BufListType;
#endif

/** \brief Function pointer type for Rx indication user callout function.
 *
 * \param[in] CtrlIdx Ethernet Controller index
 * \param[in] BufIdx Ethernet Rx Buffer index
 * \param[inout] DataPtr IN: Pointer to the position of the EtherType of a common Ethernet frame
                        OUT: Pointer to the position of the EtherType in the management frame
 * \param[inout] LengthPtr IN: Pointer to the length of the frame received
                          OUT: Pointer to the length decreased by the management information length.
 * \param[out] IsMgmtFrameOnlyPtr Information about the kind of frame
                 FALSE: Frame is not only for management purpose, but also for normal communication.
                 TRUE: Frame is only for management purpose and must not be processed in common receive process
 ** \return E_OK Frame successfully processed
 ** \return E_NOT_OK Frame processing failed
 */
typedef P2FUNC(Std_ReturnType, ETH_CODE, Eth_CtrlConfigIngressFifoUserCallout_FpType)
(
  uint8 CtrlIdx,
  Eth_BufIdxType BufIdx,
  /* Deviation MISRAC2012-1 */
  P2VAR(P2VAR(Eth_DataType, TYPEDEF, ETH_APPL_DATA), AUTOMATIC, ETH_APPL_DATA) DataPtr,
  P2VAR(uint16, AUTOMATIC, ETH_APPL_DATA) LengthPtr,
  P2VAR(boolean, AUTOMATIC, ETH_APPL_DATA) IsMgmtFrameOnlyPtr
);


/*==================[external function declarations]========================*/

/*==================[internal function declarations]========================*/

/*==================[external constants]====================================*/

/*==================[internal constants]====================================*/

/*==================[external data]=========================================*/

/*==================[internal data]=========================================*/

/*==================[external function definitions]=========================*/

/*==================[internal function definitions]=========================*/

/**\brief @} doxygen end group definition */
#endif /* ifndef ETH_TYPES_H  */
/*==================[end of file]===========================================*/

