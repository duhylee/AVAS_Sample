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
 * MISRAC2012-1) Deviated Rule: 20.10 (advisory)
 *   The # and ## preprocessor operators should not be used.
 *
 *   Reason:
 *   A macro parameter that is used as an operand of a # or ## operator is not  expanded prior to
 *   being used. The same parameter appearing elsewhere in the replacement text is expanded. If the
 *   macro parameter is itself subject to macro replacement, its use in mixed contexts within a
 *   macro replacement may not meet developer expectations.
 *
 * MISRAC2012-2) Deviated Rule: 11.4 (advisory)
 *   A conversion should not be performed between a pointer to object and an integer type.
 *
 *   Reason:
 *   Access to memory mapped registers requires cast between a pointer type and an integral type.
 *
 * MISRAC2012-3) Deviated Rule: 20.7 (required)
 *   Expressions resulting from the expansion of macro parameters shall be enclosed in parentheses.
 *
 *   Reason:
 *   The AUTOSAR compiler abstraction requires these definitions in this way. Declarations,
 *   function arguments and function return value cannot be enclosed in parentheses due to C
 *   syntax.
 *
 * MISRAC2012-4) Deviated Rule: 2.7 (advisory)
 *   There should be no unused parameters in functions
 *
 *   Reason:
 *   This functions are mostly controller type specific and are usually called from the common layer
 *   via function pointers. It is expected that they contain the defined parameter footprint.
 *   Depending on the type of the controller some parameters could be left unused.
 *
 * MISRAC2012-5) Deviated Rule: 11.3 (required)
 *   A cast shall not be performed between a pointer to object type and a pointer to a different
 *   object type.
 *
 *   Reason:
 *   The Eth buffer alignment ensures that the pointer cast is always aligned correctly. The
 *   endianness does not have any affected because the value is only used for comparing with a
 *   value of the same pointer cast.
 *
 * MISRAC2012-6) Deviated Rule: 8.9 (advisory)
 *   An object should be defined at block scope if its identifier only appears in a single function.
 *
 *   Reason:
 *   The AUTOSAR memory mapping requires that functions are mapped to SEC_CODE memory sections.
 *   Objects at block scope require a different mapping e.g. to a SEC_VAR section, which leads
 *   to nested memory sections, which is not supported by some compilers.
 *
 */



/*==================[inclusions]============================================*/
#define ETH_NO_CFGCLASSMIX_REQUIRED   /* no PBcfg symbolic ids required */

#include <TSAutosar.h>        /* EB specific standard types */
#include <Eth_GeneralTypes.h> /* Eth buffer type */

#include <Eth_GemRegister.h>
#include <Eth_GemBd.h>

#include <Eth_Mac.h>          /* MAC specifics (these functions are implemented here) */
#include <Eth_Int.h>          /* Eth internal module API */
#include <Eth_Frame.h>
#include <Eth_BdrInt.h>       /* Pointer to Eth configuration */
#include <Eth_DrivInt.h>      /* Eth derivate specific defines */
#include <Eth_BdrBuffer.h>    /* Eth buffers */
#include <TSMem.h>            /* clear of memory */
#include <Eth_AddrFilt.h>    /* Physical Address filter*/
#include <Eth_Trace.h>        /* debug and trace macros; must be last */

#if (ETH_SUPPORT_API >= ETH_SUPPORT_API_ASR430B)
#define ETH_NO_PBCFG_REQUIRED  /* because EthIf_Cbk.h includes Eth.h but no PBCFG is needed */
#include <EthIf_Cbk.h>
#endif /* (ETH_SUPPORT_API >= ETH_SUPPORT_API_ASR430B) */
#if (ETH_QOS_SUPPORT == STD_ON)
#include <Eth_Qos.h>           /* QoS functions */
#endif /* (ETH_QOS_SUPPORT == STD_ON) */


/*==================[macros]================================================*/

/** \brief Macro to set bits into temporary RegVal variable*/
/* Deviation MISRAC2012-1 <START> */
#define ETH_GEM_PREP_SET_BITS( RegVal, Bits) ETH_GEM_REG_SET_BITS(RegVal, (uint32)(ETH_GEM_##Bits##_Msk))
/** \brief Macro to clear bits into temporary RegVal variable*/
#define ETH_GEM_PREP_CLEAR_BITS( RegVal, Bits) \
  ETH_GEM_REG_CLEAR_BITS(RegVal, (uint32)(ETH_GEM_##Bits##_Msk))
/** \brief Macro to shift and write value into specific position in temporary RegVal variable*/
#define ETH_GEM_PREP_WRITE_MASK( RegVal, Bits, Value) ETH_GEM_PREP_CLEAR_BITS( RegVal, Bits); \
  ETH_GEM_REG_SET_BITS \
  ( \
    RegVal, (((uint32)Value) << ETH_GEM_##Bits##_Pos)&((uint32)ETH_GEM_##Bits##_Msk) \
  )
/** \brief Macro to write value into temporary RegVal variable without shifting*/
#define ETH_GEM_PREP_WRITE_BITS( RegVal, Bits, Value) ETH_GEM_PREP_CLEAR_BITS( RegVal, Bits); \
  ETH_GEM_REG_SET_BITS \
  ( \
    RegVal, ((uint32)(Value))&((uint32)ETH_GEM_##Bits##_Msk) \
  )
  /* Deviation MISRAC2012-1 <STOP> */
/** \brief Macro to read a register from the eth controller */
#define ETH_GEM_CTRL_READ( CtrlInstIdx, Register) \
 ETH_GEM_REG_READ32( (Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->Register) )

#define ETH_GEM_CTRL_WRITE( CtrlInstIdx, Register, value) \
 ETH_GEM_REG_WRITE32( (Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->Register), (uint32)(value))

#define ETH_GEM_CTRL_WRITE_READ( CtrlInstIdx, Register, value) \
  do \
  { \
    CONSTP2VAR(volatile uint32, ETH_CONST, REGSPACE) pReg = \
                                                  &Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->Register; \
    ETH_GEM_REG_WRITE32( *pReg, (uint32)(value)); \
    ETH_DRIV_DSB(); \
    (void) ETH_GEM_REG_READ32( *pReg ); \
  } while( 0U )

#define ETH_GEM_CTRL_SET_BITS( CtrlInstIdx, Register, mask) \
 ETH_GEM_REG_SET_BITS( (Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->Register), (uint32)(mask))

#define ETH_GEM_CTRL_GET_BIT( CtrlInstIdx, Register, mask) \
 ETH_GEM_REG_GET_BIT( (Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->Register), (uint32)(mask))

#define ETH_GEM_CTRL_CLEAR_BITS( CtrlInstIdx, Register, mask) \
  ETH_GEM_REG_CLEAR_BITS( (Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->Register), (uint32)(mask))

/** \brief Get the address of the first priority queue of a provided priority queue specific
 * register
 */
#define ETH_GEM_GET_ABS_REG_ADDRESS(Address, CtrlInstIdx, Register) \
                                     (Address = &(Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->Register))
#ifdef TS_POLYSPACE
/* Skip this assignment for Polyspace, because it cannot resolve it correctly. */
#define ETH_GEM_PRIOQUERX_REG_W(BaseAddr, HwQueRx, Value)
#define ETH_GEM_PRIOQUETX_REG_W(BaseAddr, HwQueTxPrioIdx, Value)
#else /* TS_POLYSPACE */
/** \brief Write provided value to the provided priority rx queue register */
#define ETH_GEM_PRIOQUERX_REG_W(BaseAddr, HwQueRx, Value) \
                                          (BaseAddr[ ETH_GEM_HWQUERX2REGIDX(HwQueRx)] = Value)

/** \brief Write provided value to the provided priority tx queue register */
#define ETH_GEM_PRIOQUETX_REG_W(BaseAddr, HwQueTxPrioIdx, Value) \
                                      (BaseAddr[ ETH_GEM_HWQUETX2PRIOIDX(HwQueTxPrioIdx)] = Value)
#endif /* TS_POLYSPACE */

/* --BD: buffer address macros-- */
#define ETH_GEM_PUT_RXBD_BUFADDR( CtrlIdx, QueRxIdx, RxBdIdx, BufAddr) \
  Eth_GemBdRxWrite32( (CtrlIdx), (QueRxIdx), (RxBdIdx), ETH_GEM_BDRX_WORD0, \
                       (uint32)(BufAddr & ETH_GEM_RXD_ADDR_MASK ))

/* Deviation MISRAC2012-2 */
#define ETH_GEM_PUT_TXBD_BUFADDR( Bd0Addr, BufAddr) \
  Eth_GemBdTxWrite32( (Bd0Addr), ETH_GEM_BDTX_WORD0, (uint32) (BufAddr))

#if (ETH_SAFE_MEMORY_WRITE == STD_ON)
/** \brief Tx buf desc write with following read (to ensure that memory is real updated). */
#define ETH_GEM_BDTX_WR32( Bd0Addr, Offset, Data ) \
  do \
  { \
    Eth_GemBdTxWrite32( Bd0Addr, Offset, Data ); \
    ETH_DRIV_DSB(); \
    (void) Eth_GemBdTxRead32( Bd0Addr, Offset); \
  } while( 0U )
#else /* (ETH_SAFE_MEMORY_WRITE == STD_ON) */
/** \brief Tx buf desc write without following read (because not needed). */
#define ETH_GEM_BDTX_WR32( Bd0Addr, Offset, Data ) Eth_GemBdTxWrite32( Bd0Addr, Offset, Data );
#endif /* (ETH_SAFE_MEMORY_WRITE == STD_ON) */

/** \brief Convert of internal RxBD idx (contains offset) into relative RxBdIdx */
#define ETH_GEM_BDRXIDX_CONV_REL( pQueRx, BdRxIdx, BdRxIdxRel ) \
                              ETH_MAC_BDRXIDX_CONV_REL( (pQueRx), (BdRxIdx), (BdRxIdxRel) )

/** \brief Convert of internal TxBD idx (contains offset) into relative TxBdIdx */
#define ETH_GEM_BDTXIDX_CONV_REL( pQueTxBd, BdTxIdxInt, BdTxIdxRel ) \
                                ETH_MAC_BDTXIDX_CONV_REL( (pQueTxBd), (BdTxIdxInt), (BdTxIdxRel) )

#define ETH_GEM_LAST_BDRX_IDX( pQueRx, BdIdx ) ETH_MAC_LAST_BDRX_IDX( (pQueRx), (BdIdx) )

#define ETH_GEM_TIMESTAMP_INVALID    0xFFFFFFFFU

/** \brief Check if provided counter offset is out of limits */
#define ETH_GEM_COUNTER_OFFSET_OUT_OF_LIMITS( CtrOffs) ( CtrOffs > ETH_GEM_CNT_OFFSET_MAX)

/** \brief Loop counter value for emergency exit in case of blocking situation */
#define ETH_GEM_EXIT_LOOP           0xFFFFU
#define ETH_GEM_BC_BYTE               0xFFU
#define ETH_GEM_MC_BIT                0x01U
#define ETH_GEM_BYTE_MASK             0xFFU
#define ETH_GEM_BYTE_SHIFT               8U

#define ETH_GEM_MII_MNG_LOOP_MAX    0xFFFFU
#define ETH_GEM_MII_WRITE                0U
#define ETH_GEM_MII_READ                 1U

/** \brief Number of bytes of the register TSU_TIMER_INCR_SUB_NSEC */
#define ETH_GEM_TSUTIMNSSHFT_NO           3U

/** \brief Number of rx HW queues (including not used HW queues). */
#define ETH_GEM_HWQUERX_NO          (ETH_QUE_RX_DUMMY_NO + 1U)

/** \brief Number of Tx HW queues (including not used HW queues). */
#define ETH_GEM_HWQUETX_NO          (ETH_QUE_TX_DUMMY_NO + 1U)

/** \brief Convert of Hw queue rx into register index. */
#define ETH_GEM_HWQUERX2REGIDX(HwQueRx) ( (HwQueRx) - 1U)
/** \brief Convert of Hw queue tx into HwQueTxPrioIdx. */
#define ETH_GEM_HWQUETX2PRIOIDX(HwQueTx) ( ((uint32)(HwQueTx)) - 1U )

/** \brief Not used HW queue prio index (used for HwQueTxPrioIdx). */
#define ETH_GEM_HWQUETXPRIOIDX_NONE 255U

/** \brief Check bound assert for array Eth_GemBdRxIndNxt. */
#define ETH_GEM_ASSERTBOUND_SIZE_BDRXINDNXT( QueRxIdx) \
  ETH_ASSERT_BOUND_ARRY2( ETH_ASSERT_BOUND_ARRY_GEMBDRXINDNXT, (QueRxIdx), Eth_GemBdRxIndNxt)

/** \brief Check bound assert for array Eth_GemBufTx1588Ts. */
#define ETH_GEM_ASSERTBOUND_SIZE_BUFTX1588TS( BufTxIdxInt) \
  ETH_ASSERT_BOUND_ARRY2( ETH_ASSERT_BOUND_ARRY_GEMBUFTX1588TS, (BufTxIdxInt), Eth_GemBufTx1588Ts)

/** \brief Check bound assert for array Eth_GemQueTxInfo. */
#define ETH_GEM_ASSERTBOUND_SIZE_QUETXINFO( QueTxBdIdx) \
  ETH_ASSERT_BOUND_ARRY2( ETH_ASSERT_BOUND_ARRY_GEMQUETXINFO, (QueTxBdIdx), Eth_GemQueTxInfo)

/** \brief Check bound assert for array Eth_GemSrcAddr. */
#define ETH_GEM_ASSERTBOUND_SIZE_SRCADDR( CtrlIdx) \
  ETH_ASSERT_BOUND_ARRY2( ETH_ASSERT_BOUND_ARRY_GEMSRCADDR, (CtrlIdx), Eth_GemSrcAddr)

/** \brief Check bound assert for array Eth_GemHwQueRxMapQueRx[CtrlIdx][HwQueRx]. */
#define ETH_GEM_ASSERTBOUND_SIZE_HWQUERXMAPQUERX( CtrlIdx, HwQueRx) \
  do { \
    ETH_ASSERT_BOUND_ARRY( ETH_ASSERT_BOUND_ARRY_GEMHWQUERXMAPQUERX, (CtrlIdx), ETH_CTRL_CFG_INST_NO); \
    ETH_ASSERT_BOUND_ARRY( ETH_ASSERT_BOUND_ARRY_GEMHWQUERXMAPQUERX, (HwQueRx), ETH_QOS_HW_QUE_RX_NO_MAX); \
  } while( 0U )

/** \brief Check bound assert for array Eth_GemHwQueTxMapQueTxBd[CtrlIdx][HwQueTx] */
#define ETH_GEM_ASSERTBOUND_SIZE_HWQUETXMAPQUETXBD( CtrlIdx, HwQueTx) \
  do { \
    ETH_ASSERT_BOUND_ARRY( ETH_ASSERT_BOUND_ARRY_GEMHWQUETXMAPQUETXBD, (CtrlIdx), ETH_CTRL_CFG_INST_NO); \
    ETH_ASSERT_BOUND_ARRY( ETH_ASSERT_BOUND_ARRY_GEMHWQUETXMAPQUETXBD, (HwQueTx), ETH_QOS_HW_QUE_TX_NO_MAX); \
  } while( 0U )


/*==================[type definitions]======================================*/

/** \brief Defines buf desc word 0 value for the buf desc with index. */
typedef struct
{
  P2VAR(uint8, TYPEDEF, ETH_APPL_DATA) Bd0Addr;
  uint32 Bd1;
} Eth_GemBdType;

/** \brief Defines Tx buf desc queue releated values (idx: QueTxBdIdx) */
typedef struct
{
  Eth_GemBdType BdFrst;  /* Value of the first buf desc of actual frame (is written at last). */
  boolean TxedOngo; /* Indicates that the handling of a transmitted frame is ongoing. */
  uint16 TransNxt; /* Index of the next free TxBD for transmit */
  uint16 AftTransNxt; /* Index of the next TxBD for after transmit handling. */
  boolean TransIncFlag; /* Flag that indicates that TxBD increase happened. */
  uint8 HwQueTxPrioIdx; /* Index of the mapped prio Tx HW queue. */
} Eth_GemQueTxInfoType;

/** \brief Struct for src MAC address */
typedef struct
{
  uint16 AddrHi;  /* Upper 2 bypte of the src MAC address */
  uint32 AddrLo;  /* Lower 4 bytes of the src MAC address */
} Eth_GemSrcAddrType;

/** \brief Struct for temporary storage of egress time stamp. */
typedef struct
{
  uint32 Ns;  /* Nano sec part */
  uint32 Sec;  /* Second part */
} Eth_GemBufTx1588TsType;

/*==================[external function declarations]========================*/

/*==================[internal function declarations]========================*/

#define ETH_START_SEC_CODE
#include <Eth_MemMap.h>

/** \brief Write to rx buffer descriptor
*
* This function writes the provided uint32 value to the provided rx buffer descriptor with the
* provided offset.
*
* \param[in] Bd0Addr Address of buffer descriptor field 0.
* \param[in] Offset Buffer descriptor offset in bytes
* \param[in] Data Data which is written
*/
static FUNC(void, ETH_CODE) Eth_GemBdRxWrite32
(
  CONSTP2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) Bd0Addr,
  const uint8 Offset,
  const uint32 Data
);

/** \brief Read of rx buffer descriptor
*
* This function reads the provided Rx buffer descriptor with the provided offset and return it.
*
* \param[in] Bd0Addr Address of buffer descriptor field 0.
* \param[in] Offset Buffer descriptor offset in bytes
* \retval Buffer descriptor data value
*/
static FUNC(uint32, ETH_CODE) Eth_GemBdRxRead32
(
  CONSTP2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) Bd0Addr,
  const uint8 Offset
);

/** \brief Write to tx buffer descriptor
*
* This function writes the provided uint32 value to the provided tx buffer descriptor with the
* provided offset.
*
* \param[in] Bd0Addr Address of buffer descriptor field 0.
* \param[in] Offset Buffer descriptor offset in bytes
* \param[in] Data Data which is written
*/
static FUNC(void, ETH_CODE) Eth_GemBdTxWrite32
(
  CONSTP2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) Bd0Addr,
  const uint8 Offset,
  const uint32 Data
);

/** \brief Read of tx buffer descriptor
*
* This function reads the provided tx buffer descriptor with the provided offset and return it.
*
* \param[in] Bd0Addr Address of buffer descriptor field 0.
* \param[in] Offset Buffer descriptor offset in bytes
* \retval Buffer descriptor data value
*/
static FUNC(uint32, ETH_CODE) Eth_GemBdTxRead32
(
  CONSTP2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) Bd0Addr,
  const uint8 Offset
);

/** \brief Clear tx buffer descriptor
*
* This function clears the tx buffer descriptor (set of Used bit).
*
* \param[in] Bd0Addr Address of buffer descriptor field 0.
* \param[in] QueTxBdIdx Index of the Tx buffer descriptor queue
* \param[in] BdTxIdx Tx buffer descriptor index
*/
static FUNC(void, ETH_CODE) Eth_GemClearTxBd
(
  CONSTP2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) Bd0Addr,
  const uint8 QueTxBdIdx,
  const uint16 BdTxIdx
);


/** \brief Return address of rx buffer descriptor
*
* This function calculates and returns the address of the provided Rx buffer descriptor
* (considering the provided offset).
*
* \param[in] CtrlIdx Controller index.
* \param[in] QueRxIdx Queue Rx index
* \param[in] BdRxIdx Rx buffer descriptor index
* \param[in] Offset Buffer descriptor offset in bytes
* \retval Buffer descriptor address
*/
static FUNC_P2VAR(uint8, AUTOMATIC, ETH_CODE) Eth_GemGetBdRxAddr
(
  const uint8 CtrlIdx,
  const uint8 QueRxIdx,
  const uint16 BdRxIdx,
  const uint8 Offset
);

/** \brief Return address of Tx buffer descriptor
*
* This function calculates and returns the address of the provided Tx buffer descriptor
* (considering the provided offset).
*
* \param[in] CtrlIdx Controller index.
* \param[in] BdRxIdx Tx buffer descriptor index
* \param[in] Offset Buffer descriptor offset in bytes
* \retval Buffer descriptor address
*/
static FUNC_P2VAR(uint8, AUTOMATIC, ETH_CODE) Eth_GemGetBdTxAddr
(
  const uint8 CtrlIdx,
  const uint8 QueTxBdIdx,
  const uint16 BdTxIdx,
  const uint8 Offset
);

/** \brief MII mode initialization
*
* This function initializes the MII mode.
*
* \param[in] CtrlIdx Controller index.
*/
static FUNC(void, ETH_CODE) Eth_GemMiiModeInit
(
  const uint8 CtrlIdx
);

/** \brief MAC initialize rx buffer descriptor internal
*
* This function initializes the provided rx buffer descriptors.
*
* \param[in] CtrlIdx Controller index
* \param[in] QueRxIdx Queue Rx index
* \param[in] BdRxIdx Rx buffer descriptor index
* \param[in] BufAddr Buffer address for this buffer descriptor
* \param[in] BufLen Buffer length
*/
static FUNC(void, ETH_CODE) Eth_GemInitRxBdInt
(
  const uint8 CtrlIdx,
  const uint8 QueRxIdx,
  const uint16 BdRxIdx,
  CONSTP2VAR(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) BufAddr,
  const uint16 BufLen
);

#if ( (ETH_ENABLE_MII_SUPPORT == STD_ON) || (ETH_ENABLE_MMD_SUPPORT == STD_ON) )

/** \brief Wait for PHY management logic idle (i.e. has completed).
*
* \param[in] CtrlIdx Controller instance index.
* \param[in] TimeOut How long to wait.
* \retval E_OK PHY operation has completed.
* \retval E_NOT_OK Time has expired before operation has completed.
*/

static FUNC(StatusType, ETH_CODE) Eth_GemWaitForPhyManDone
(
  const Eth_CtrlInstIdxType CtrlInstIdx,
  const uint32 TimeOut
);

#endif /* ( (ETH_ENABLE_MII_SUPPORT == STD_ON) || (ETH_ENABLE_MMD_SUPPORT == STD_ON) ) */

#if (ETH_ANY_MII_SUPPORT == STD_ON)
/** \brief Create and execute a MII management access
*
* This function creates a MII management read and write access. In case of read access the
* received data are return. In case of write access the data must be provided.
*
* \param[in] CtrlIdx Controller index.
* \param[in] TrcvIdx Eth transeiver index
* \param[in] RegIdx Register index which should be read/written
* \param[in] RegValPtr Pointer to the data
* \param[in] MiiOper Operation (either read or write)
* \retval ETH_OK The read/write access was successful
* \retval ETH_E_NO_ACCESS The read write was not successful, a timeout happened
*/
static FUNC(Eth_ReturnType, ETH_CODE) Eth_GemMiiAccess
(
  const uint8 CtrlIdx,
  const uint8 TrcvIdx,
  const uint8 RegIdx,
  CONSTP2VAR(uint16, AUTOMATIC, ETH_APPL_DATA) RegValPtr,
  const uint32 MiiOper
);
#endif /* ETH_ENABLE_MII_SUPPORT == STD_ON */

#if (ETH_ENABLE_MMD_SUPPORT == STD_ON)
/** \brief Create and execute a MII management access
*
* This function creates a MII management read and write access. In case of read access the
* received data are return. In case of write access the data must be provided.
*
* \param[in] CtrlIdx Controller index.
* \param[in] TrcvIdx Eth transeiver index
* \param[in] RegAddress Register index which should be read/written
* \param[in] RegValPtr Pointer to the data
* \param[in] MiiOper Operation (either read or write)
* \retval ETH_OK The read/write access was successful
* \retval ETH_E_NO_ACCESS The read write was not successful, a timeout happened
*/
static FUNC(Std_ReturnType, ETH_CODE) Eth_GemMiiAccessMmd
(
  const uint8 CtrlIdx,
  const uint8 TrcvIdx,
  const uint8 Mmd,
  const uint16 RegAddress,
  CONSTP2VAR(uint16, AUTOMATIC, ETH_APPL_DATA) RegValPtr,
  const uint32 MiiOper
);
#endif /* ETH_ENABLE_MMD_SUPPORT == STD_ON */

/** \brief Initialization of Interrupts Disble Register
*
* This function disbles all interrupts.
*
* \param[in] CtrlIdx Controller index.
*/
static FUNC(void, ETH_CODE) Eth_GemDisableAllInterrupts
(
  const uint8 CtrlIdx
);
/** \brief Clear all Interrupts Register
*
* This function clear all interrupts.
*
* \param[in] CtrlIdx Controller index.
*/
static FUNC(void, ETH_CODE) Eth_GemClearAllInterrupts
(
  const uint8 CtrlIdx
);
/** \brief Clear all statistic counters
*
* This function clears all statistic counters.
*
* \param[in] CtrlIdx Controller index.
*/
static FUNC(void, ETH_CODE) Eth_GemClearStats
(
  const uint8 CtrlIdx
);

/** \brief Initialization of Net Control Register
*
* This function initializes the eth Net Control Register.
*
* \param[in] CtrlIdx Controller index.
*/
static FUNC(void, ETH_CODE) Eth_GemInitNetControlReg
(
  const uint8 CtrlIdx
);

/** \brief Initialization of Net Config Register
*
* This function initializes the eth Net Config Register.
*
* \param[in] CtrlIdx Controller index.
*/
static FUNC(void, ETH_CODE) Eth_GemInitNetConfigReg
(
  const uint8 CtrlIdx
);

#if (ETH_BUS_USED == ETH_BUS_AXI)
/** \brief Initialization of Axi Max Pipeline Register (DMA)
*
* This function initializes the Axi Max Pipeline Register.
*
* \param[in] CtrlIdx Controller index.
*/
static FUNC(void, ETH_CODE) Eth_GemInitAxiMaxPipelineReg
(
  const uint8 CtrlIdx
);
#endif /*(ETH_BUS_USED == ETH_BUS_AXI)*/

/** \brief Initialization of Interrupt Enable Register
*
* This function initializes the eth Interrupt Enable Register.
*
* \param[in] CtrlIdx Controller index.
*/
static FUNC(void, ETH_CODE) Eth_GemInterruptEnableRegInit
(
  const uint8 CtrlIdx
);

#if (ETH_QOS_SUPPORT == STD_ON)
/** \brief Initialization of transmit priority queue Interrupt Enable Register
*
* This function initializes the eth transmit priority queue Interrupt Enable Register.
*
* \param[in] CtrlIdx Controller index.
*
*/
static FUNC(void, ETH_CODE) Eth_GemPrioTxInterruptEnableRegInit
(
  const uint8 CtrlIdx
);

/** \brief Map priority queues
*
* This function maps the configured priority queues to the HW priority queues.
*
* \param[in] CtrlIdx Controller index.
*/
static FUNC(void, ETH_CODE) Eth_GemMapPrioQue
(
  const uint8 CtrlIdx
);

/** \brief Quality of service credit base shaping
*
* This function configures the QoS CBS registers for the priority tx queues.
*
* \param[in] CtrlIdx Controller index.
*/
static FUNC(void, ETH_CODE) Eth_GemQosCbsConfig
(
  const uint8 CtrlIdx
);

/** \brief Initialization of recieve priority queue Interrupt Enable Register
*
* This function initializes the eth recieve priority queue Interrupt Enable Register.
*
* \param[in] CtrlIdx Controller index.
*/
static FUNC(void, ETH_CODE) Eth_GemPrioRxInterruptEnableRegInit
(
  const uint8 CtrlIdx
);

/** \brief Eth set tx interrupt mode internal
*
* This function set the mode of the tx interrupt.
*
* \param[in] CtrlInstIdx Controller HW instance index
* \param[in] QueTxBdIdx Tx buffer descriptor queue index
* \param[in] Mode New mode
*/
FUNC(void, ETH_CODE) Eth_GemSetTxIrqModeInt
(
  const uint8 CtrlInstIdx,
  const uint8 QueTxBdIdx,
  const Eth_ModeType Mode
);
#endif /* ETH_QOS_SUPPORT == STD_ON */

/** \brief Initialization of DMA configuration Register
*
* This function initializes the DMA configuration Register.
*
* \param[in] CtrlIdx Controller index.
*/
static FUNC(void, ETH_CODE) Eth_GemInitDmaConfigReg
(
  const uint8 CtrlIdx
);

/** \brief Initialization of MAC Address 1 registers
*
* This function initializes the eth MAC Address 1 registers.
*
* \param[in] CtrlIdx Controller index.
*/
static FUNC(void, ETH_CODE) Eth_GemMacAddrRegInit
(
  const uint8 CtrlIdx
);

/** \brief Check of received frame type
*
* This function checks destination MAC address in received frame to determine if frame is
* broadcast, multicast or unicast
*
* \param[in] CtrlIdx     Controller index.
* \param[in,out] pRxInfo Pointer to frame info struct, fills in the FrameType
*/
static FUNC(void, ETH_CODE) Eth_GemCheckFrameType
(
  const uint8 CtrlIdx,
  CONSTP2VAR(Eth_MacRxInfoType, AUTOMATIC, ETH_APPL_DATA) pRxInfo
);

#if (ETH_QOS_SUPPORT == STD_ON)
/** \brief Initialize of rx settings registers
*
* This function initialized the eth controller tx and rx routing settings registers.
*
* \param[in] CtrlIdx Controller index.
*/
static FUNC(void, ETH_CODE) Eth_GemTxRxRoutingRegInit
(
  const uint8 CtrlIdx
);
#endif /* ETH_QOS_SUPPORT == STD_ON */

/** \brief Initialize of time stamp registers
*
* This function initialized the eth controller time stamp registers.
*
* \param[in] CtrlIdx Controller index.
*/
static FUNC(Std_ReturnType, ETH_CODE) Eth_GemTimeStampSupportRegInit
(
  const uint8 CtrlIdx
);

#if (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON)
/** \brief Physical address CRC calculation
*
* This function calculate the CRC for a provided physical address.
*
* Hash algorithm:
*
*  hash_index[05] = da[05] ^ da[11] ^ da[17] ^ da[23] ^ da[29] ^ da[35] ^ da[41] ^ da[47]
*  hash_index[04] = da[04] ^ da[10] ^ da[16] ^ da[22] ^ da[28] ^ da[34] ^ da[40] ^ da[46]
*  hash_index[03] = da[03] ^ da[09] ^ da[15] ^ da[21] ^ da[27] ^ da[33] ^ da[39] ^ da[45]
*  hash_index[02] = da[02] ^ da[08] ^ da[14] ^ da[20] ^ da[26] ^ da[32] ^ da[38] ^ da[44]
*  hash_index[01] = da[01] ^ da[07] ^ da[13] ^ da[19] ^ da[25] ^ da[31] ^ da[37] ^ da[43]
*  hash_index[00] = da[00] ^ da[06] ^ da[12] ^ da[18] ^ da[24] ^ da[30] ^ da[36] ^ da[42]
*
* \param[in] PhysAddrPtr Pointer to the physical address
* \retval Calculated CRC value
*/
static FUNC(uint8, ETH_CODE) Eth_PhysAddrHashBit
(
  CONSTP2CONST(uint8, AUTOMATIC, ETH_VAR) PhysAddrPtr
);
#endif /* (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON) */

/** \brief Disable special MAC addresses
*
* This disables special MAC addresses.
*
* \param[in] CtrlIdx Controller index
* \param[in] addrNum address number
*/
static FUNC(void, ETH_CODE) Eth_DisableSpecAddr
(
  const uint8 CtrlIdx,
  const uint8 addrNum
);

/** \brief Set MAC addresses hash filter
*
* Sets MAC addresses hash filter .
*
* \param[in] CtrlIdx Controller index
* \param[in] hAddrTop upper address register value
* \param[in] hAddrBot lower address register value
*/
static FUNC(void, ETH_CODE) Eth_SetPhysAddrHash
(
  const uint8 CtrlIdx,
  const uint32 hAddrTop,
  const uint32 hAddrBot
);

/** \brief Initialization of MAC address filter registers
*
* Initialize MAC filter registers .
*
* \param[in] CtrlIdx Controller index
*/
static FUNC(void, ETH_CODE) Eth_GemFrameFilterRegInit
(
  const uint8 CtrlIdx
);

#if (STD_ON == ETH_GLOBAL_TIME_SUPPORT)
/** \brief MAC read IEEE 1588 time stamp counter
*
* This function read and returns the IEEE 1588 time stamp counter
*
* \param[in] CtrlIdx - Controller index
* \param[out] Nanoseconds - Read nano seconds
* \param[out] Seconds - Read Seconds
* \param[out] SecondsHi - Read SecondsHi
*/

static FUNC(void, ETH_CODE) Eth_GemRead1588Counter
(
  const uint8 CtrlIdx,
  CONSTP2VAR( uint32, AUTOMATIC, ETH_APPL_DATA) NanosecondsPtr,
  CONSTP2VAR( uint32, AUTOMATIC, ETH_APPL_DATA) SecondsPtr,
  CONSTP2VAR( uint16, AUTOMATIC, ETH_APPL_DATA) SecondsHiPtr
);
/** \brief MAC write IEEE 1588 time stamp counter
*
* This function write the IEEE 1588 time stamp counter
*
* \param[in] CtrlIdx Controller index
* \param[in] nanoseconds value of the IEEE 1588 time stamp value (only the ns part)
* \param[in] seconds value of the IEEE 1588 time stamp value (only the s part)
* \param[in] secondsHi value of the IEEE 1588 time stamp value (only the sHi part)
*/
static FUNC(Std_ReturnType, ETH_CODE) Eth_GemWrite1588Counter
(
  const uint8 CtrlIdx,
  const uint32 nanoseconds,
  const uint32 seconds,
  const uint16 secondsHi
);

/** \brief MAC get buffer descriptor time stamp
*
* This function read and returns the IEEE 1588 time stamp from the provided buffer descriptor
* word and the registers.
*
* \param[in] CtrlIdx Controller index
* \param[in] BD2 Buffer descriptor word2
* \param[in] BD3 Buffer descriptor word3
* \param[out] pTs Time stamp pointer
*/
static FUNC(void, ETH_CODE) Eth_GemGetBdTs
(
  const uint8 CtrlIdx,
  const uint32 BD2,
  const uint32 BD3,
  CONSTP2VAR(Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) pTs
);
#endif /* (ETH_GLOBAL_TIME_SUPPORT == STD_ON) */

/** \brief MAC check if tx frame is transmitted
*
* This function checks if the frame of the provided tx buffer descriptors is already transmitted.
*
* \param[in] CtrlIdx Controller index
* \param[in] BdTxIdx Tx buffer descriptor index
* \param[out] pLastBuf Pointer indication if this is the last buffer of a frame
* \return TRUE The frame is already transmitted
* \return FALSE The frame is not transmitted
*/
static FUNC(boolean, ETH_CODE) Eth_GemTxFrameTransmitted
(
  const uint8 CtrlIdx,
  const uint8 QueTxBdIdx,
  const uint16 BdTxIdx,
  CONSTP2VAR(boolean, AUTOMATIC, ETH_APPL_DATA) pLastBuf
);

#define ETH_STOP_SEC_CODE
#include <Eth_MemMap.h>

/*==================[external constants]====================================*/
#define ETH_START_SEC_CONST_UNSPECIFIED
#include <Eth_MemMap.h>

/** \brief Function which processes the stream tree elements */
CONST(Eth_MacFpType, ETH_APPL_CONST) Eth_MacFpLst[ETH_MAC_FUNC_LST_NO] =
{
  {
    Eth_GemInit,
    Eth_GemControllerReset,
    Eth_GemControllerCheckAfterReset,
    Eth_GemMiiInit,
    Eth_GemControllerInit,
    Eth_GemControllerAct,
    Eth_GemControllerDeact,
    Eth_GemInitRxBd,
    Eth_GemBdRxClear,
    Eth_GemInitTxBd,
    Eth_GemInitRxBdRegisters,
    Eth_GemInitTxBdRegisters,
    Eth_GemGetNextTxBd,
    Eth_GemIncNextTxBd,
    Eth_GemTxBdFillTx,
    Eth_GemTrigTx,
    Eth_GemGetNxtTransmittedBdIdx,
    Eth_GemGetNxtReceivedBdInfo,
    Eth_GemClearRxIrqFlag,
    Eth_GemIsRxIrqFlagSet,
    Eth_GemIsRxIrqEnabled,
    Eth_GemSetRxIrqMode,
    Eth_GemClearTxIrqFlag,
    Eth_GemIsTxIrqFlagSet,
    Eth_GemIsTxIrqEnabled,
    Eth_GemSetTxIrqMode,
    Eth_GemRxFrameLost,
    Eth_GemInsertSrcPhyAddr,
    Eth_BdrProcessRxFrame,
#if (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON)
    Eth_GemAddPhysAddrFilter,
    Eth_GemRemovePhysAddrFilter,
    Eth_GemFlushPhysAddrFilter,
    Eth_GemPromiscuousMode,
#endif /* (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON) */
    Eth_GemGetPhysAddr,
    Eth_GemSetPhysAddr,
    Eth_GemGetCounterState,
#if (ETH_ANY_COUNTER_SUPPORT == STD_ON)
    Eth_GemGetCounterValues,
    Eth_GemGetRxStats,
    Eth_GemGetTxStats,
    Eth_GemGetTxErrorCounterValues,
#endif /* (ETH_ANY_COUNTER_SUPPORT == STD_ON) */
#if (ETH_ENABLE_MII_SUPPORT == STD_ON)
    Eth_GemWriteMii,
    Eth_GemReadMii,
#endif /* (ETH_ENABLE_MII_SUPPORT == STD_ON) */
#if (ETH_ENABLE_MMD_SUPPORT == STD_ON)
    Eth_GemWriteMmd,
    Eth_GemReadMmd,
#endif /* (ETH_ENABLE_MMD_SUPPORT == STD_ON) */
#if (ETH_GLOBAL_TIME_SUPPORT == STD_ON)
    Eth_GemGetCurrentTime,
    Eth_GemSetGlobalTime,
    Eth_GemTxTimeStampSave,
    Eth_GemGetEgressTimeStamp,
    Eth_GemGetIngressTimeStamp,
#endif /* (ETH_GLOBAL_TIME_SUPPORT == STD_ON) */
#if (ETH_QOS_SUPPORT == STD_ON)
    Eth_GemInitTxPrioBdRegisters,
    Eth_GemClearPrioTxIrqFlag,
    Eth_GemIsPrioTxIrqGetQueTxBdIdx,
    Eth_GemIsPrioTxIrqEnabled,
    Eth_GemInitRxPrioBdRegisters,
    Eth_GemClearPrioRxIrqFlag,
    Eth_GemIsPrioRxIrqGetQueRxIdx,
    Eth_GemIsPrioRxIrqEnabled
#endif /* (ETH_QOS_SUPPORT == STD_ON) */
  }
};

CONST(Eth_MacSpecifFpType, ETH_APPL_CONST) Eth_MacSpecifFpLst[] =
{
  {
    Eth_GemIsTxRxIrqFlagSet
  }
};

#define ETH_STOP_SEC_CONST_UNSPECIFIED
#include <Eth_MemMap.h>
/*==================[internal constants]====================================*/
#define ETH_START_SEC_CONST_UNSPECIFIED
#include <Eth_MemMap.h>

/** \brief Const contains the base address of the eth controller
 *
 * Remark: We use pointer to uint8 since the offset addresses are in bytes.
 */
/* Deviation MISRAC2012-3 */
static CONSTP2VAR(volatile Eth_GemRegLayoutType, ETH_CONST, REGSPACE)
  Eth_GemCtrlBaseAddr[ETH_HW_CTRL_INST_NO] = {ETH_DRIV_CTRL_BASE_ADDR_INIT};

#define ETH_STOP_SEC_CONST_UNSPECIFIED
#include <Eth_MemMap.h>

#define ETH_START_SEC_CONST_8
#include <Eth_MemMap.h>

#if (STD_ON == ETH_GLOBAL_TIME_SUPPORT)
/** \brief Shift values of the register TSU_TIMER_INCR_SUB_NSEC (starting with MSB). */
/* Deviation MISRAC2012-6 */
static CONST(uint8, ETH_APPL_CONST) Eth_GemTsuTimNsShft[ETH_GEM_TSUTIMNSSHFT_NO] = { 8U, 0U, 24U};
#endif /* (STD_ON == ETH_GLOBAL_TIME_SUPPORT) */

#define ETH_STOP_SEC_CONST_8
#include <Eth_MemMap.h>
/*==================[external data]=========================================*/
#define ETH_START_SEC_VAR_CLEARED_8
#include <Eth_MemMap.h>

/** \brief Array that stores which hardware index is assigned to controller instance */
VAR(uint8, ETH_VAR) Eth_GemCtrlInstIdxArray[ETH_HW_CTRL_INST_NO];

#define ETH_STOP_SEC_VAR_CLEARED_8
#include <Eth_MemMap.h>
/*==================[internal data]=========================================*/
#define ETH_START_SEC_VAR_CLEARED_16
#include <Eth_MemMap.h>

/** \brief Contains index of the next RxBD for checking RxIndication handling (idx: QueRxIdx) */
static VAR(uint16, ETH_VAR) Eth_GemBdRxIndNxt[ETH_INGRESS_FIFO_MAX];

#define ETH_STOP_SEC_VAR_CLEARED_16
#include <Eth_MemMap.h>

#define ETH_START_SEC_VAR_CLEARED_UNSPECIFIED
#include <Eth_MemMap.h>
#if (ETH_GLOBAL_TIME_SUPPORT == STD_ON)
/** \brief Tx buffer descriptor 1588 time stamp
 *
 * This variable contains the 1588 time stamp from the Tx buffer descriptor of a transmitted
 * frame. The time stamp must be stored here additional because the BD is unlinked before
 * the TxConfirmation processing is done.
 * Use buffer index for indexing this array.
 */
static VAR(Eth_GemBufTx1588TsType, ETH_VAR) Eth_GemBufTx1588Ts[ETH_TX_BUF_TOTAL_MAX];
#endif /* (ETH_GLOBAL_TIME_SUPPORT == STD_ON) */
/** \brief Variable contains Tx buf desc queue related infos (index: QueTxBdIdx). */
static VAR(Eth_GemQueTxInfoType, ETH_VAR) Eth_GemQueTxInfo[ETH_EGRESS_HW_QUE_MAX];

/** \brief Variable contains the own physical address of the eth controller */
static VAR(Eth_GemSrcAddrType, ETH_VAR) Eth_GemSrcAddr[ETH_CTRL_CFG_INST_NO];

#define ETH_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include <Eth_MemMap.h>

#define ETH_START_SEC_VAR_CLEARED_8
#include <Eth_MemMap.h>

#if (ETH_ENABLE_RX_IRQ_ANY == STD_ON) && (ETH_QOS_SUPPORT == STD_ON)
/** \brief Mapping between CtrlIdx & HwQueRx into QueRxIdx (idx: CtrlIdx, HwQueRx). */
static VAR(uint8, ETH_VAR) Eth_GemHwQueRxMapQueRx[ETH_CTRL_CFG_INST_NO][ETH_QOS_HW_QUE_RX_NO_MAX];
#endif /* (ETH_ENABLE_RX_IRQ_ANY == STD_ON) && (ETH_QOS_SUPPORT == STD_ON) */

#if (ETH_ENABLE_TX_IRQ_ANY == STD_ON) && (ETH_QOS_SUPPORT == STD_ON)
/** \brief Mapping between CtrlIdx & HwQueTx into QueTxBdIdx (idx: CtrlIdx, HwQueTx). */
static VAR(uint8, ETH_VAR) Eth_GemHwQueTxMapQueTxBd[ETH_CTRL_CFG_INST_NO][ETH_QOS_HW_QUE_TX_NO_MAX];
#endif /* (ETH_ENABLE_TX_IRQ_ANY == STD_ON) && (ETH_QOS_SUPPORT == STD_ON) */

#define ETH_STOP_SEC_VAR_CLEARED_8
#include <Eth_MemMap.h>
/*==================[external function definitions]=========================*/
#define ETH_START_SEC_CODE
#include <Eth_MemMap.h>

FUNC(void, ETH_CODE) Eth_GemInit
(
  void
)
{
  DBG_ETH_GEMINIT_ENTRY();

  /* this derivate does not need to initialize anything */

  DBG_ETH_GEMINIT_EXIT();

  return;
}

FUNC(Std_ReturnType, ETH_CODE) Eth_GemControllerReset
(
  uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  uint32 RegVal;
  volatile uint32 TimeOut;
  Std_ReturnType Ret;

  DBG_ETH_GEMCONTROLLERRESET_ENTRY(CtrlIdx);

  /* Reset of the controller. */
  ETH_GEM_CTRL_DISABLE( CtrlIdx);

  /* reset the transmit and receive enable flags */
  RegVal = ETH_GEM_CTRL_READ( CtrlInstIdx, NETWORK_CONTROL);
  ETH_GEM_PREP_CLEAR_BITS( RegVal, NETWORK_CONTROL_ENABLE_RECEIVE);
  ETH_GEM_PREP_CLEAR_BITS( RegVal, NETWORK_CONTROL_ENABLE_TRANSMIT);
  ETH_GEM_CTRL_WRITE( CtrlInstIdx, NETWORK_CONTROL, RegVal);
  ETH_DRIV_DSB();

  /* clear all pending interrupts */
  Eth_GemClearAllInterrupts( CtrlIdx);
  /* Before the Eth controller is enabled the other field in the register ETH_CTL must be set
   * (see register description). This is done inside Eth_GemMiiModeInit().
   */
  Eth_GemMiiModeInit( CtrlIdx);
  ETH_DRIV_DSB();

  /* Enable the controller. */
  ETH_GEM_CTRL_ENABLE( CtrlIdx );

  Ret = E_OK;

  DBG_ETH_GEMCONTROLLERRESET_EXIT(Ret,CtrlIdx);
  return Ret;
}

/* Deviation MISRAC2012-4 <+4> */
FUNC(Std_ReturnType, ETH_CODE) Eth_GemControllerCheckAfterReset
(
  uint8 CtrlIdx
)
{
  Std_ReturnType Ret;

  DBG_ETH_GEMCONTROLLERCHECKAFTERRESET_ENTRY(CtrlIdx);

  TS_PARAM_UNUSED( CtrlIdx);
  /* Because the Eth controller does not have any SW reset, there is also no check if reset
   * is successful. Thus this function is empty.
   */

#if (ETH_QOS_SUPPORT == STD_ON)
  /* Mapping of prio queues: Must be done already here because init of queues is done before init
   * of controller.
   */
  Eth_GemMapPrioQue( CtrlIdx);
#endif /* ETH_QOS_SUPPORT == STD_ON */

  Ret = E_OK;

  DBG_ETH_GEMCONTROLLERCHECKAFTERRESET_EXIT(Ret, CtrlIdx);
  return Ret;
}
/* Deviation MISRAC2012-4 <+4> */
FUNC(Std_ReturnType, ETH_CODE) Eth_GemMiiInit
(
  uint8 CtrlIdx
)
{
  Std_ReturnType Res;

  DBG_ETH_GEMMIIINIT_ENTRY(CtrlIdx);

  /* This Eth controller has no SW reset and also do not need any clock from the EthTrcv for
   * initialization, thus the usual controller init sequence is called.
   */
  (void) Eth_GemControllerReset( CtrlIdx);
  Res = Eth_GemControllerInit( CtrlIdx);

  DBG_ETH_GEMMIIINIT_EXIT(Res, CtrlIdx);
  return Res;
}

FUNC(Std_ReturnType, ETH_CODE) Eth_GemControllerInit
(
  uint8 CtrlIdx
)
{
  CONSTP2CONST( Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL( CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  Std_ReturnType Ret;

  DBG_ETH_GEMCONTROLLERINIT_ENTRY(CtrlIdx);

  /* ensure all interrupt sources disabled */
  Eth_GemDisableAllInterrupts( CtrlIdx);
  /* ensure ISRs are cleared */
  Eth_GemClearAllInterrupts( CtrlIdx);

  /* Initialise DMA Config registr*/
  Eth_GemInitDmaConfigReg( CtrlIdx);
   /* Network control register */
  Eth_GemInitNetControlReg( CtrlIdx);
  /* Network config register */
  Eth_GemInitNetConfigReg( CtrlIdx);
#if (ETH_BUS_USED == ETH_BUS_AXI)
  /* AXI Max pipeline register */
  Eth_GemInitAxiMaxPipelineReg( CtrlIdx);
#endif /*(ETH_BUS_USED == ETH_BUS_AXI)*/
  /* Init: Interrupt Enable Register */
  Eth_GemInterruptEnableRegInit( CtrlIdx);
  /* and hash match register cleared */
  Eth_GemFrameFilterRegInit( CtrlIdx);
  /* Init: MAC Address Register */
  Eth_GemMacAddrRegInit( CtrlIdx);
  /* Clear stats registers */
  Eth_GemClearStats( CtrlIdx);

#if (ETH_QOS_SUPPORT == STD_ON)
  /* Init the sending / receiving routing registers */
  Eth_GemTxRxRoutingRegInit( CtrlIdx);
#endif /* ETH_QOS_SUPPORT == STD_ON */

  /* Init: Time stamp registers */
  Ret = Eth_GemTimeStampSupportRegInit( CtrlIdx);

  /* Store controller index to array */
  ETH_GEM_ASSERTBOUND_SIZE_CTRLINSTIDXARRAY( CtrlInstIdx);
  Eth_GemCtrlInstIdxArray[CtrlInstIdx] = CtrlIdx;

  DBG_ETH_GEMCONTROLLERINIT_EXIT( Ret, CtrlIdx);

  return Ret;
}

FUNC(Std_ReturnType, ETH_CODE) Eth_GemControllerAct
(
  uint8 CtrlIdx
)
{
  CONSTP2CONST( Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL( CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  uint32 RegVal;
  Std_ReturnType Ret;

  DBG_ETH_GEMCONTROLLERACT_ENTRY( CtrlIdx);

#if (ETH_QOS_SUPPORT == STD_ON)
  /* Configure of QoS Tx CBS: Tests shows that the CBS_CONTROL is changed during writing of the
   * TRANSMIT_Q2_PTR register. To ensure that CBS is enabled correctly it is just done before
   * enabling the transmission and reception.
   */
  Eth_GemQosCbsConfig( CtrlIdx);
#endif /* ETH_QOS_SUPPORT == STD_ON */

  /* clear all pending interrupts. */
  Eth_GemClearAllInterrupts( CtrlIdx);
  ETH_DRIV_DSB();
  /* Clear all pending interrupts. */
  Eth_GemInterruptEnableRegInit( CtrlIdx);
  ETH_DRIV_DSB();
  /* Set the transmit and receive enable flags (read back ensures that write was real done). */
  RegVal = ETH_GEM_CTRL_READ( CtrlInstIdx, NETWORK_CONTROL);
  ETH_GEM_PREP_SET_BITS( RegVal, NETWORK_CONTROL_ENABLE_RECEIVE);
  ETH_GEM_PREP_SET_BITS( RegVal, NETWORK_CONTROL_ENABLE_TRANSMIT);
  /* !LINKSTO Eth.EB.EthSafeMemoryWrite, 1 */
  /* Deviation MISRAC2012-3 */
  ETH_GEM_CTRL_WRITE_READ( CtrlInstIdx, NETWORK_CONTROL, RegVal);

#if (ETH_SUPPORT_API >= ETH_SUPPORT_API_ASR430B)
  /* Inform the EthIf that controller mode activation is finished. */
  EthIf_CtrlModeIndication( pCtrl->EthIfPhysCtrlIdx, ETH_MODE_ACTIVE);
#endif /* (ETH_SUPPORT_API >= ETH_SUPPORT_API_ASR430B) */

  Ret = E_OK;

  DBG_ETH_GEMCONTROLLERACT_EXIT( Ret, CtrlIdx);

  return Ret;
}

FUNC(Std_ReturnType, ETH_CODE) Eth_GemControllerDeact
(
  uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL( CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  uint32 RegVal;
  volatile uint32 TimeOut = ETH_GEM_EXIT_LOOP;
  Std_ReturnType Ret;

  DBG_ETH_GEMCONTROLLERDEACT_ENTRY(CtrlIdx);

  /* Halt transmission as soon as current frame Tx has finished. */
  RegVal = ETH_GEM_CTRL_READ( CtrlInstIdx, NETWORK_CONTROL);
  ETH_GEM_PREP_SET_BITS( RegVal, NETWORK_CONTROL_TX_HALT_PCLK);
  ETH_GEM_CTRL_WRITE( CtrlInstIdx, NETWORK_CONTROL, RegVal);
  ETH_DRIV_DSB();
  do
  {
    RegVal = ETH_GEM_CTRL_READ( CtrlInstIdx, TRANSMIT_STATUS);
    RegVal &= ETH_GEM_TRANSMIT_STATUS_TRANSMIT_GO_Msk;
    TimeOut--;
  }while( ( RegVal == ETH_GEM_TRANSMIT_STATUS_TRANSMIT_GO_Msk) && ( TimeOut > 0U));

  /* Reset the transmit and receive enable flags. */
  RegVal = ETH_GEM_CTRL_READ( CtrlInstIdx, NETWORK_CONTROL);
  ETH_GEM_PREP_CLEAR_BITS( RegVal, NETWORK_CONTROL_ENABLE_RECEIVE);
  ETH_GEM_PREP_CLEAR_BITS( RegVal, NETWORK_CONTROL_ENABLE_TRANSMIT);
  ETH_GEM_CTRL_WRITE( CtrlInstIdx, NETWORK_CONTROL, RegVal);
  ETH_DRIV_DSB();
  /* Clear all pending interrupts. */
  Eth_GemDisableAllInterrupts( CtrlIdx);

  Ret = E_OK;

#if (ETH_SUPPORT_API >= ETH_SUPPORT_API_ASR430B)
  /* Only in case of E_OK inform the EthIf that controller mode de-activation is finished. */
  EthIf_CtrlModeIndication( pCtrl->EthIfPhysCtrlIdx, ETH_MODE_DOWN);
#endif /* (ETH_SUPPORT_API >= ETH_SUPPORT_API_ASR430B) */

  DBG_ETH_GEMCONTROLLERDEACT_EXIT( Ret, CtrlIdx);

  return Ret;
}

FUNC(void, ETH_CODE) Eth_GemInitRxBdRegisters
(
  uint8 CtrlIdx,
  uint8 QueRxIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  CONSTP2CONST(Eth_QueRxCfgType, AUTOMATIC, ETH_APPL_CONST) pQueRx =
                                                           ETH_CFG_GET_PTR_TO_QUERXCFG(QueRxIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  /* Get the start index (first idx) of the rx buffer descriptor idx (same as buffer idx) */
  const uint16 BdRxIdxStart = pQueRx->OffsetBdRxIdx;
  P2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) RxBdAddr;

  DBG_ETH_GEMINITRXBDREGISTERS_ENTRY(CtrlIdx,QueRxIdx);

  /* Get the start address of the Rx buffer descriptor (equal to first RxBD) */
  RxBdAddr = Eth_GemGetBdRxAddr(CtrlIdx, QueRxIdx, BdRxIdxStart, ETH_GEM_BDRX_WORD0);
  /* Set the start address into eth controller */
  ETH_GEM_CTRL_WRITE(CtrlInstIdx, RECEIVE_Q_PTR, (uint32) RxBdAddr);
  /* Reset index for the check for the next RxIndication */
  ETH_GEM_ASSERTBOUND_SIZE_BDRXINDNXT( QueRxIdx);
  TS_AtomicAssign16( Eth_GemBdRxIndNxt[QueRxIdx], BdRxIdxStart);

  /* Disable of not used Rx queues.*/
  {
    /* Deviation MISRAC2012-3 */
    P2VAR(volatile uint32, AUTOMATIC, ETH_APPL_CONST) BaseReceivePrioQPtrAddress;
    Eth_HwQueRxType HwQueRx;

    ETH_GEM_GET_ABS_REG_ADDRESS(BaseReceivePrioQPtrAddress, CtrlInstIdx, RECEIVE_Q1_PTR);
    for( HwQueRx = 1U; HwQueRx < ETH_GEM_HWQUERX_NO; HwQueRx++)
    {
      ETH_GEM_PRIOQUERX_REG_W
                 ( BaseReceivePrioQPtrAddress, HwQueRx, ETH_GEM_RECEIVE_Q1_PTR_DMA_RX_DIS_Q_Msk);
    }
  }

#if (ETH_ENABLE_RX_IRQ_ANY == STD_ON) && (ETH_QOS_SUPPORT == STD_ON)
  ETH_GEM_ASSERTBOUND_SIZE_HWQUERXMAPQUERX( CtrlIdx, pQueRx->HwQueRx);
  /* Store mapping from HwQueRx into QueRxIdx. */
  Eth_GemHwQueRxMapQueRx[CtrlIdx][pQueRx->HwQueRx] = QueRxIdx;
  {
    Eth_HwQueRxType HwQueRx;

    for( HwQueRx = 1U; HwQueRx < ETH_GEM_HWQUERX_NO; HwQueRx++)
    {
      ETH_GEM_ASSERTBOUND_SIZE_HWQUERXMAPQUERX( CtrlIdx, HwQueRx);
      Eth_GemHwQueRxMapQueRx[CtrlIdx][HwQueRx] = ETH_FRAME_QUE_RX_IDX_NONE;
    }
  }
#endif /* (ETH_ENABLE_RX_IRQ_ANY == STD_ON) && (ETH_QOS_SUPPORT == STD_ON) */

  DBG_ETH_GEMINITRXBDREGISTERS_EXIT(CtrlIdx,QueRxIdx);
  return;
}

FUNC(void, ETH_CODE) Eth_GemInitTxBdRegisters
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  CONSTP2CONST(Eth_QueTxBdCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBd =
                                                       ETH_CFG_GET_PTR_TO_QUETXBDCFG(QueTxBdIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  /* Get the start index (first idx) of the tx buffer descriptor idx (same as buffer idx) */
  const uint16 BdTxIdxStart = pQueTxBd->OffsetBdTxIdx;
  P2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) TxBdAddr;

  DBG_ETH_GEMINITTXBDREGISTERS_ENTRY(CtrlIdx,QueTxBdIdx);

  /* Get the start address of the Tx buffer descriptor (equal to first TxBD) */
  TxBdAddr = Eth_GemGetBdTxAddr( CtrlIdx, QueTxBdIdx, BdTxIdxStart, ETH_GEM_BDTX_WORD0);
  /* Set the start address into eth controller */
  ETH_GEM_CTRL_WRITE( CtrlInstIdx, TRANSMIT_Q_PTR, (uint32) TxBdAddr);

  /* Next transmit should start with the first tx buffer, also the next TxConfirmation handling */
  ETH_GEM_ASSERTBOUND_SIZE_QUETXINFO( QueTxBdIdx);
  Eth_GemQueTxInfo[QueTxBdIdx].TransNxt = BdTxIdxStart;
  Eth_GemQueTxInfo[QueTxBdIdx].AftTransNxt = BdTxIdxStart;
  Eth_GemQueTxInfo[QueTxBdIdx].TransIncFlag = FALSE;
  Eth_GemQueTxInfo[QueTxBdIdx].TxedOngo = FALSE;
  Eth_GemQueTxInfo[QueTxBdIdx].HwQueTxPrioIdx = ETH_GEM_HWQUETXPRIOIDX_NONE;
  /* Disable of not used Tx queue.*/
  {
    /* Deviation MISRAC2012-3 */
    P2VAR(volatile uint32, AUTOMATIC, ETH_APPL_CONST) BaseTransmitPrioQPtrAddress;
    uint8 HwQueTxPrioIdx;

    ETH_GEM_GET_ABS_REG_ADDRESS(BaseTransmitPrioQPtrAddress, CtrlInstIdx, TRANSMIT_Q1_PTR);
    for( HwQueTxPrioIdx = 1U; HwQueTxPrioIdx < ETH_GEM_HWQUERX_NO; HwQueTxPrioIdx++)
    {
      ETH_GEM_PRIOQUETX_REG_W
         ( BaseTransmitPrioQPtrAddress, HwQueTxPrioIdx, ETH_GEM_TRANSMIT_Q1_PTR_DMA_TX_DIS_Q_Msk);
    }
  }
  DBG_ETH_GEMINITTXBDREGISTERS_EXIT(CtrlIdx,QueTxBdIdx);
  return;
}

FUNC(void, ETH_CODE) Eth_GemInitRxBd
(
  uint8 CtrlIdx,
  uint8 QueRxIdx,
  uint16 BdRxIdx,
  P2VAR(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) BufAddr,
  uint16 BufLen
)
{
  DBG_ETH_GEMINITRXBD_ENTRY(CtrlIdx,QueRxIdx,BdRxIdx,BufAddr,BufLen);

  Eth_GemInitRxBdInt(CtrlIdx, QueRxIdx, BdRxIdx, BufAddr, BufLen);

  DBG_ETH_GEMINITRXBD_EXIT(CtrlIdx,QueRxIdx,BdRxIdx,BufAddr,BufLen);
  return;
}

FUNC(void, ETH_CODE) Eth_GemBdRxClear
(
  uint8 CtrlIdx,
  uint8 QueRxIdx,
  uint16 BdRxIdx
)
{
  P2VAR(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) BufAddr = \
                                        Eth_BdrRxGetBufAddrByBdRxIdx( CtrlIdx, QueRxIdx, BdRxIdx );

  DBG_ETH_GEMBDRXCLEAR_ENTRY(CtrlIdx,QueRxIdx,BdRxIdx);

  /* New initialization clears the current buffer descriptor
   * (parameter length is not used anyway).
   */
  Eth_GemInitRxBdInt(CtrlIdx, QueRxIdx, BdRxIdx, BufAddr, 0U);

  /* According the RM the Eth ctrl do not need any trigger to inform about new empty Rx buffer. */

  DBG_ETH_GEMBDRXCLEAR_EXIT(CtrlIdx,QueRxIdx,BdRxIdx);

  return;
}

FUNC(void, ETH_CODE) Eth_GemInitTxBd
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx,
  uint16 BdTxIdx
)
{
  CONSTP2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) Bd0Addr =
                       Eth_GemGetBdTxAddr( CtrlIdx, QueTxBdIdx, BdTxIdx, ETH_GEM_BDTX_WORD0 );

  DBG_ETH_GEMINITTXBD_ENTRY(CtrlIdx,QueTxBdIdx,BdTxIdx);

  /* Clear the buffer address field in buf desc. */
  Eth_GemBdTxWrite32( Bd0Addr, ETH_GEM_BDTX_WORD0, 0U);

#if (STD_ON == ETH_GLOBAL_TIME_SUPPORT)
  /* clear WORD2 & WORD3. */
  Eth_GemBdTxWrite32( Bd0Addr, ETH_GEM_BDTX_WORD2, 0U);
  Eth_GemBdTxWrite32( Bd0Addr, ETH_GEM_BDTX_WORD3, 0U);
#endif /* (STD_ON == ETH_GLOBAL_TIME_SUPPORT) */
  ETH_DRIV_DSB();
  /* Set USED bit so that no transmission is done (this is always done as last step). */
  Eth_GemClearTxBd( Bd0Addr, QueTxBdIdx, BdTxIdx);

  DBG_ETH_GEMINITTXBD_EXIT(CtrlIdx,QueTxBdIdx,BdTxIdx);
  return;
}
/* Deviation MISRAC2012-4 <+5> */
FUNC(uint16, ETH_CODE) Eth_GemGetNextTxBd
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx
)
{
  uint16 Res;

  DBG_ETH_GEMGETNEXTTXBD_ENTRY(CtrlIdx,QueTxBdIdx);

  TS_PARAM_UNUSED( CtrlIdx);
  ETH_GEM_ASSERTBOUND_SIZE_QUETXINFO( QueTxBdIdx);
  Res = Eth_GemQueTxInfo[QueTxBdIdx].TransNxt;

  DBG_ETH_GEMGETNEXTTXBD_EXIT(Res,CtrlIdx,QueTxBdIdx);

  return Res;
}
/* Deviation MISRAC2012-4 <+5> */
FUNC(void, ETH_CODE) Eth_GemIncNextTxBd
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx
)
{
  CONSTP2CONST(Eth_QueTxBdCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBd =
                                                       ETH_CFG_GET_PTR_TO_QUETXBDCFG(QueTxBdIdx);
  uint16 BdIdx = Eth_GemQueTxInfo[QueTxBdIdx].TransNxt;

  DBG_ETH_GEMINCNEXTTXBD_ENTRY(CtrlIdx,QueTxBdIdx);

  TS_PARAM_UNUSED(CtrlIdx);

  ETH_GEM_ASSERTBOUND_SIZE_QUETXINFO( QueTxBdIdx);
  ETH_MAC_BDTX_IDX_INC( pQueTxBd, BdIdx );
  Eth_GemQueTxInfo[QueTxBdIdx].TransNxt = BdIdx;
  Eth_GemQueTxInfo[QueTxBdIdx].TransIncFlag = TRUE;

  DBG_ETH_GEMINCNEXTTXBD_EXIT(CtrlIdx,QueTxBdIdx);
  return;
}

FUNC(void, ETH_CODE) Eth_GemTxBdFillTx
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx,
  uint16 BdTxIdx,
  CONSTP2VAR(Eth_BdrTxFramInfoType, AUTOMATIC, ETH_APPL_DATA) pFramInfo
)
{
  CONSTP2CONST(Eth_QueTxBdCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBd =
                                                       ETH_CFG_GET_PTR_TO_QUETXBDCFG(QueTxBdIdx);
  CONSTP2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) Bd0Addr =
                       Eth_GemGetBdTxAddr( CtrlIdx, QueTxBdIdx, BdTxIdx, ETH_GEM_BDTX_WORD0 );
  uint32 BdFlagsW1;

  DBG_ETH_GEMTXBDFILLTX_ENTRY(CtrlIdx,QueTxBdIdx,BdTxIdx,pFramInfo);

  /* Write the Buffer address */
  ETH_GEM_PUT_TXBD_BUFADDR( Bd0Addr, pFramInfo->pBuf);

  BdFlagsW1 = pFramInfo->BufLen & ETH_GEM_TXD_LEN_MASK;
  if( ETH_MAC_LAST_BDTX_IDX( pQueTxBd, BdTxIdx ) )
  {
    BdFlagsW1 |= ETH_GEM_TXD_WRAP;
  }
  ETH_GEM_ASSERTBOUND_SIZE_QUETXINFO( QueTxBdIdx);
  /* According the HW reference manual in case of split frames the first tx buf desc must be
   * written as last one. The ETH_MAC_FBUFTX_EGRESS_TS is not used (egress time stamp is always
   * written).
  */
  switch( pFramInfo->BufTxTyp & ETH_MAC_FBUFTX_FMASK )
  {
    case ETH_MAC_FBUFTX_FSINGLE:
    {
      BdFlagsW1 |= ETH_GEM_TXD_LAST_BUF;
      ETH_DRIV_DSB();
      /* Write the Buffer length and status bits to tx buf desc. */
      /* !LINKSTO Eth.EB.EthSafeMemoryWrite, 1 */
      ETH_GEM_BDTX_WR32( Bd0Addr, ETH_GEM_BDTX_WORD1, BdFlagsW1);
      break;
    }
    case ETH_MAC_FBUFTX_FSTART:
    {
      /* Store buf desc word 1 (will be written after last buf desc). */
      Eth_GemQueTxInfo[QueTxBdIdx].BdFrst.Bd0Addr = Bd0Addr;
      Eth_GemQueTxInfo[QueTxBdIdx].BdFrst.Bd1 = BdFlagsW1;
      break;
    }
    case ETH_MAC_FBUFTX_FMID:
    {
      Eth_GemBdTxWrite32( Bd0Addr, ETH_GEM_BDTX_WORD1, BdFlagsW1);
      break;
    }
    case ETH_MAC_FBUFTX_FEND:
    {
      BdFlagsW1 |= ETH_GEM_TXD_LAST_BUF;
      /* Write the last buffer descriptor. */
      Eth_GemBdTxWrite32( Bd0Addr, ETH_GEM_BDTX_WORD1, BdFlagsW1);
      ETH_DRIV_DSB();
      /* As last step the first buffer descriptor is written. */
      /* !LINKSTO Eth.EB.EthSafeMemoryWrite, 1 */
      ETH_GEM_BDTX_WR32( Eth_GemQueTxInfo[QueTxBdIdx].BdFrst.Bd0Addr,
                           ETH_GEM_BDTX_WORD1, Eth_GemQueTxInfo[QueTxBdIdx].BdFrst.Bd1);
      break;
    }
    /* CHECK: NOPARSE */
    default:
    {
      ETH_UNREACHABLE_CODE_ASSERT( ETH_TRANSMIT_SVCID);
      break;
    }
    /* CHECK: PARSE */
  }

  DBG_ETH_GEMTXBDFILLTX_EXIT(CtrlIdx,QueTxBdIdx,BdTxIdx,pFramInfo);
  return;
}
/* Deviation MISRAC2012-4 <+5> */
FUNC(void, ETH_CODE) Eth_GemTrigTx
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;

  DBG_ETH_GEMTRIGTX_ENTRY(CtrlIdx,QueTxBdIdx);

  TS_PARAM_UNUSED(QueTxBdIdx);
  ETH_DRIV_DSB();
  /* Trigger eth controller to check possible Tx frames */
  ETH_GEM_CTRL_SET_BITS( CtrlInstIdx, NETWORK_CONTROL, ETH_GEM_NETWORK_CONTROL_TX_START_PCLK_Msk);

  DBG_ETH_GEMTRIGTX_EXIT(CtrlIdx,QueTxBdIdx);

  return;
}

FUNC(uint16, ETH_CODE) Eth_GemGetNxtTransmittedBdIdx
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx
)
{
  uint16 BdIdx = ETH_MAC_BUF_IDX_TX_NONE;

  DBG_ETH_GEMGETNXTTRANSMITTEDBDIDX_ENTRY(CtrlIdx,QueTxBdIdx);

  ETH_GEM_ASSERTBOUND_SIZE_QUETXINFO( QueTxBdIdx);
  /* Loop from the last TxBD of the last check till the TxBD of the last transmit */
  if( (Eth_GemQueTxInfo[QueTxBdIdx].AftTransNxt != Eth_GemQueTxInfo[QueTxBdIdx].TransNxt) ||
      Eth_GemQueTxInfo[QueTxBdIdx].TransIncFlag
    )
  {
    const uint16 AftTransNxt = Eth_GemQueTxInfo[QueTxBdIdx].AftTransNxt;
    boolean FramTxed;
    boolean LastBuf;

    FramTxed = Eth_GemTxFrameTransmitted( CtrlIdx, QueTxBdIdx, AftTransNxt, &LastBuf);
    /* Check if the TxBD is already transmitted or the buffer is part of an already transmitted
     * frame.
     * Remark: In case multiple Tx buffer descriptors are used for a single frame this
     * controller mark only the first tx buffer descriptor as transmitted (Used flag is set).
     * Thus we have the flag TxedOngo to indicate if the following tx buffer are still part of an
     * already transmitted frame.
     */
    if( FramTxed || Eth_GemQueTxInfo[QueTxBdIdx].TxedOngo )
    {
      P2CONST(Eth_QueTxBdCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBd =
                                                        ETH_CFG_GET_PTR_TO_QUETXBDCFG(QueTxBdIdx);
      uint16 BdIdxNxt;
      /* Store the BD idx for returning and increase index to next TxBD for next call */
      BdIdx = AftTransNxt;
      BdIdxNxt = AftTransNxt;
      ETH_MAC_BDTX_IDX_INC( pQueTxBd, BdIdxNxt);
      Eth_GemQueTxInfo[QueTxBdIdx].AftTransNxt = BdIdxNxt;
      /* Reset the increase indication flag as it serves only to enter this part in case
       * of BdIdx number overflow
       */
      Eth_GemQueTxInfo[QueTxBdIdx].TransIncFlag = FALSE;
      /* In case this is not the last buffer of a transmitted frame, store indication. */
      Eth_GemQueTxInfo[QueTxBdIdx].TxedOngo = ! LastBuf;
      /* Set the Used bit in case it is not set. This ensures that the buffer is not unwanted
       * transmitted again when the previous buffer descriptor is used for a new transmit.
       */
      if( ! FramTxed)
      {
        CONSTP2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) Bd0Addr =
                       Eth_GemGetBdTxAddr( CtrlIdx, QueTxBdIdx, AftTransNxt, ETH_GEM_BDTX_WORD0 );
        Eth_GemClearTxBd( Bd0Addr, QueTxBdIdx, AftTransNxt);
      }
    }
  }
  DBG_ETH_GEMGETNXTTRANSMITTEDBDIDX_EXIT(BdIdx,CtrlIdx,QueTxBdIdx);
  return BdIdx;
}

FUNC(void, ETH_CODE) Eth_GemGetNxtReceivedBdInfo
(
  const uint8 CtrlIdx,
  CONSTP2VAR(Eth_MacRxInfoType, AUTOMATIC, ETH_APPL_DATA) pRxInfo,
  const boolean KeepValidFrame
)
{
  const uint8 QueRxIdx = pRxInfo->QueRxIdx;
  CONSTP2CONST(Eth_QueRxCfgType, AUTOMATIC, ETH_APPL_CONST) pQueRx =
                                                           ETH_CFG_GET_PTR_TO_QUERXCFG(QueRxIdx);
  /* Index of RxBd to start for checking of received frames. Continue with the next RxBD from
   * the last check
   */
  uint16 BdIdx;
  uint32 BdFlagsW0;
  uint32 BdFlagsW1;
  boolean EndLoop;
  uint16 BdIdxStart;

  DBG_ETH_GEMGETNXTRECEIVEDBDINFO_ENTRY(CtrlIdx,pRxInfo,KeepValidFrame,FALSE);

  ETH_GEM_ASSERTBOUND_SIZE_BDRXINDNXT( QueRxIdx);
  TS_AtomicAssign16( BdIdxStart, Eth_GemBdRxIndNxt[QueRxIdx]);

  /* Initialize the return variable (in case of a received frame they will be overwritten)
   * Not all parameters are checked in all cases thus they do not need to be initialized.
   */
  pRxInfo->BufRxType = ETH_MAC_BUFRX_NO_FRAME;
  pRxInfo->FrameRxType = ETH_MAC_FRAMERX_UNIQUE;

  BdIdx = BdIdxStart;
  EndLoop = FALSE;
  do
  {
    CONSTP2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) Bd0Addr =
                             Eth_GemGetBdRxAddr( CtrlIdx, QueRxIdx, BdIdx, ETH_GEM_BDRX_WORD0 );

    BdFlagsW0 = Eth_GemBdRxRead32( Bd0Addr, ETH_GEM_BDRX_WORD0);
    if( (BdFlagsW0 & ETH_GEM_RXD_USED ) != 0U )
    {
      /* actual buffer is filled with received data, read status bits. */
      BdFlagsW1 = Eth_GemBdRxRead32( Bd0Addr, ETH_GEM_BDRX_WORD1);
      if( (BdFlagsW1 & ETH_GEM_RXD_EOF ) != 0U )
      {
        /* actual buffer is the last one of the frame, store the indexes and len. */
        pRxInfo->BdIdx = BdIdxStart;
        pRxInfo->BdIdxLast = BdIdx;
        pRxInfo->BdIdxLUsd = BdIdx;
        /* 4 CRC bytes are kept in the buffer, so the actual frame length is -4U */
        pRxInfo->FrameLen = (uint16) ( ( BdFlagsW1 & ETH_GEM_RXD_LEN_MASK)) - 4U;
        /* There is no error indication for each frame, error frames are discarded. */
        if( BdIdxStart == BdIdx )
        {
          /* actual buffer is a single buffer frame */
          pRxInfo->BufRxType = ETH_MAC_BUFRX_SINGLE;
        }
        else
        {
          /* actual buffer is the last buffer of a multi buffer frame. */
          pRxInfo->BufRxType = ETH_MAC_BUFRX_MULTI_COMPLETE;
        }
        /* Invalid frames are always retrieved, valid frames are only retrieved when flag
         * KeepValidFrame == FALSE (that means otherwise in the next call the valid frame is
         * found again)
         */
        if( (! KeepValidFrame) || (ETH_MAC_BUFRX_INVALID_FRAME == pRxInfo->BufRxType) )
        {
          /* Check if the frame is broadcast, multicast or unique frame. This needs only be when
           * the frame is processed (KeepValidFrame is FALSE). Otherwise we always return
           * ETH_MAC_FRAMERX_UNIQUE which is OK since we only need to know if we have a valid frame.
           */
          Eth_GemCheckFrameType( CtrlIdx, pRxInfo);
          /* Store the next index for the next check (call of this function). */
          ETH_MAC_BDRX_IDX_INC( pQueRx, BdIdx);
          TS_AtomicAssign16( Eth_GemBdRxIndNxt[QueRxIdx], BdIdx);
        }
        EndLoop = TRUE;
      }
      else
      {
        /* actual buffer is not the last of the frame, thus check next buffer */
        pRxInfo->BufRxType = ETH_MAC_BUFRX_MULTI_CONTINUE;
        ETH_MAC_BDRX_IDX_INC( pQueRx, BdIdx);

#if (ETH_PRECONDITION_ASSERT_ENABLED == STD_ON) && (!defined TS_POLYSPACE)
        /* CHECK: NOPARSE */
        if( BdIdx == BdIdxStart)
        {
          /* All RxBD where check without to find the last buffer of the frame, that means
           * there is a buffer overflow (frame size > size of all buffers).
           * In the generation this error case is already prevented, but because of an HW
           * issue we check this error condition to avoid a endless loop.
           * -> All buffers must be released and frame is lost.
           * Remark: Skip for Polyspace test because it would lead to not correct finding.
           */
          ETH_PRECONDITION_ASSERT( BdIdx != BdIdxStart, ETH_RECEIVE_SVCID);
          pRxInfo->BufRxType = ETH_MAC_BUFRX_MULTI_OVERFLOW;
          EndLoop = TRUE;
        }
        /* CHECK: PARSE */
#endif /* (ETH_PRECONDITION_ASSERT_ENABLED == STD_ON) && (!defined TS_POLYSPACE) */
      }
    }
    else
    {
      /* actual buffer is still empty, thus break loop */
      EndLoop = TRUE;
    }
  } while( ! EndLoop );

  DBG_ETH_GEMGETNXTRECEIVEDBDINFO_EXIT(CtrlIdx,pRxInfo,KeepValidFrame,FALSE);
  return;
}

FUNC(void, ETH_CODE) Eth_GemGetPhysAddr
(
  uint8 CtrlIdx,
  P2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) PhysAddrPtr
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  uint32 RegVal;

  DBG_ETH_GEMGETPHYSADDR_ENTRY(CtrlIdx,PhysAddrPtr);

  RegVal = ETH_GEM_CTRL_READ( CtrlInstIdx, SPEC_ADD1_TOP);
  PhysAddrPtr[4U] =  ((uint8) (RegVal & 0xFFU));
  RegVal >>= 8U;
  PhysAddrPtr[5U] =  ((uint8) (RegVal & 0xFFU));
  RegVal = ETH_GEM_CTRL_READ( CtrlInstIdx, SPEC_ADD1_BOTTOM);
  PhysAddrPtr[0U] =  ((uint8) (RegVal & 0xFFU));
  RegVal >>= 8U;
  PhysAddrPtr[1U] =  ((uint8) (RegVal & 0xFFU));
  RegVal >>= 8U;
  PhysAddrPtr[2U] =  ((uint8) (RegVal & 0xFFU));
  RegVal >>= 8U;
  PhysAddrPtr[3U] =  ((uint8) (RegVal & 0xFFU));

  DBG_ETH_GEMGETPHYSADDR_EXIT(CtrlIdx,PhysAddrPtr);
  return;
}

FUNC(void, ETH_CODE) Eth_GemSetPhysAddr
(
  uint8 CtrlIdx,
  P2CONST(uint8, AUTOMATIC, ETH_APPL_DATA) PhysAddrPtr
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  uint32 RegVal;

  DBG_ETH_GEMSETPHYSADDR_ENTRY(CtrlIdx,PhysAddrPtr);

  RegVal  =  (uint32)PhysAddrPtr[0U];
  RegVal |= ((uint32)PhysAddrPtr[1U]) << 8U;
  RegVal |= ((uint32)PhysAddrPtr[2U]) << 16U;
  RegVal |= ((uint32)PhysAddrPtr[3U]) << 24U;
  ETH_GEM_CTRL_WRITE( CtrlInstIdx, SPEC_ADD1_BOTTOM, RegVal);
  RegVal  = ((uint32)PhysAddrPtr[4U]);
  RegVal |= ((uint32)PhysAddrPtr[5U]) << 8U;

  /* This control bit selects whether this filter should be comparing the MAC source address or
  the MAC destination address */
  ETH_GEM_PREP_CLEAR_BITS( RegVal, SPEC_ADD1_TOP_FILTER_TYPE);

  ETH_GEM_CTRL_WRITE( CtrlInstIdx, SPEC_ADD1_TOP, RegVal);

  ETH_GEM_ASSERTBOUND_SIZE_SRCADDR( CtrlIdx);
  /* Store local address to write the src address into Tx frame (with 2 accesses only). */
  TS_MemCpy( &(Eth_GemSrcAddr[CtrlIdx].AddrHi), &PhysAddrPtr[0U], sizeof(uint16));
  TS_MemCpy( &(Eth_GemSrcAddr[CtrlIdx].AddrLo), &PhysAddrPtr[2U], sizeof(uint32));

  DBG_ETH_GEMSETPHYSADDR_EXIT(CtrlIdx,PhysAddrPtr);
  return;
}

#if (ETH_ENABLE_MII_SUPPORT == STD_ON)
FUNC(Eth_ReturnType, ETH_CODE) Eth_GemWriteMii
(
  uint8 CtrlIdx,
  uint8 TrcvIdx,
  uint8 RegIdx,
  uint16 RegVal
)
{
  Eth_ReturnType RetVal;
  /* Temporary value defined to avoid MISRA violation 17.8 */
  uint16 RegValTemp = RegVal;

  DBG_ETH_GEMWRITEMII_ENTRY(CtrlIdx,TrcvIdx,RegIdx,RegVal);

  RetVal = Eth_GemMiiAccess( CtrlIdx, TrcvIdx, RegIdx, &RegValTemp, ETH_GEM_MII_WRITE);

  DBG_ETH_GEMWRITEMII_EXIT(RetVal,CtrlIdx,TrcvIdx,RegIdx,RegVal);
  return RetVal;
}

FUNC(Eth_ReturnType, ETH_CODE) Eth_GemReadMii
(
  uint8 CtrlIdx,
  uint8 TrcvIdx,
  uint8 RegIdx,
  P2VAR(uint16, AUTOMATIC, ETH_APPL_DATA) RegValPtr
)
{
  Eth_ReturnType RetVal;

  DBG_ETH_GEMREADMII_ENTRY(CtrlIdx,TrcvIdx,RegIdx,RegValPtr);

  RetVal = Eth_GemMiiAccess( CtrlIdx, TrcvIdx, RegIdx, RegValPtr, ETH_GEM_MII_READ);

  DBG_ETH_GEMREADMII_EXIT(RetVal,CtrlIdx,TrcvIdx,RegIdx,RegValPtr);
  return RetVal;
}
#endif /* ETH_ENABLE_MII_SUPPORT == STD_ON */

#if (ETH_ENABLE_MMD_SUPPORT == STD_ON)
FUNC(Std_ReturnType, ETH_CODE) Eth_GemWriteMmd
(
  uint8 CtrlIdx,
  uint8 TrcvIdx,
  uint8 Mmd,
  uint16 RegAddress,
  uint16 RegVal
)
{
  uint16 RegValTmp = RegVal;
  Std_ReturnType RetVal;

  DBG_ETH_GEMWRITEMMD_ENTRY(CtrlIdx,TrcvIdx,Mmd,RegAddress,RegVal);

  RetVal = Eth_GemMiiAccessMmd( CtrlIdx, TrcvIdx, Mmd, RegAddress, &RegValTmp, ETH_GEM_MII_WRITE);

  DBG_ETH_GEMWRITEMMD_EXIT(RetVal,CtrlIdx,TrcvIdx,Mmd,RegAddress,RegVal);
  return RetVal;
}

FUNC(Std_ReturnType, ETH_CODE) Eth_GemReadMmd
(
  uint8 CtrlIdx,
  uint8 TrcvIdx,
  uint8 Mmd,
  uint16 RegAddress,
  P2VAR(uint16, AUTOMATIC, ETH_APPL_DATA) RegValPtr
)
{
  Std_ReturnType RetVal;

  DBG_ETH_GEMREADMMD_ENTRY(CtrlIdx,TrcvIdx,Mmd,RegAddress,RegValPtr);

  RetVal = Eth_GemMiiAccessMmd( CtrlIdx, TrcvIdx, Mmd, RegAddress, RegValPtr, ETH_GEM_MII_READ);

  DBG_ETH_GEMREADMMD_EXIT(RetVal,CtrlIdx,TrcvIdx,Mmd,RegAddress,RegValPtr);
  return RetVal;
}
#endif /*(ETH_ENABLE_MMD_SUPPORT == STD_ON)*/

FUNC(void, ETH_CODE) Eth_GemGetCounterState
(
  uint8 CtrlIdx,
  uint16 CtrOffs,
  P2VAR(uint32, AUTOMATIC, ETH_APPL_DATA) CtrValPtr
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  volatile uint32* BaseCounterAddress;

  DBG_ETH_GEMGETCOUNTERSTATE_ENTRY(CtrlIdx,CtrOffs,CtrValPtr);

#if (ETH_DEV_ERROR_DETECT == STD_ON)
  if( ETH_GEM_COUNTER_OFFSET_OUT_OF_LIMITS( CtrOffs))
  {
    ETH_DET_REPORT_ERROR(ETH_GETCOUNTERSTATE_SVCID, ETH_E_INV_PARAM);
  }
  else
#endif /* (ETH_DEV_ERROR_DETECT == STD_ON) */
  {
    BaseCounterAddress = &(Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->OCTETS_TXED_BOTTOM);
    *CtrValPtr = BaseCounterAddress[CtrOffs/4U];
  }
  DBG_ETH_GEMGETCOUNTERSTATE_EXIT(CtrlIdx,CtrOffs,CtrValPtr);
  return;
}

#if (ETH_ANY_COUNTER_SUPPORT == STD_ON)

FUNC(Std_ReturnType, ETH_CODE) Eth_GemGetCounterValues
(
  uint8 CtrlIdx,
  P2VAR(Eth_CounterType, AUTOMATIC, EBSTUBS_APPL_DATA) CounterPtr
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  Std_ReturnType Ret;

  DBG_ETH_GEMGETCOUNTERVALUES_ENTRY(CtrlIdx,CounterPtr);

  Ret = E_OK;
  /*
   * dropped packets due to buffer overrun
   */
  CounterPtr->DropPktBufOverrun = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->RX_OVERRUNS;
  /*
    dropped packets due to CRC errors
   */
  CounterPtr->DropPktCrc = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->FCS_ERRORS;
  /*
    number of undersize packets which were less than 64 octets long
    (excluding framing bits, but including FCS octets) and were otherwise
    well formed. (see IETF RFC 1757)
  */
  CounterPtr->UndersizePkt = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->UNDERSIZE_FRAMES;
  /*
    number of oversize packets which are longer than 1518 octets
    (excluding framing bits, but including FCS octets) and were otherwise
    well formed. (see IETF RFC 1757)
   */
  CounterPtr->OversizePkt = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->EXCESSIVE_RX_LENGTH+
      Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->FRAMES_RXED_1519;
  /*
    number of alignment errors, i.e. packets which are received and are
    not an integral number of octets in length and do not pass the CRC.
   */
  CounterPtr->AlgnmtErr = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->ALIGNMENT_ERRORS;
  /*
    SQE test error according to IETF RFC1643 dot3StatsSQETestErrors
  */
  CounterPtr->SqeTestErr = ETH_GETCOUNTERVALUES_COUNTER_VALUE_INVALD;
  /*
    The number of inbound packets which were chosen to be discarded
    even though no errors had been detected to prevent their being
    deliverable to a higher-layer protocol. One possible reason for
    discarding such a packet could be to free up buffer space. (see IETF RFC 2233 ifInDiscards)
   */
  CounterPtr->DiscInbdPkt = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->RX_OVERRUNS;

  /*
    total number of erroneous inbound packets
   */
  CounterPtr->ErrInbdPkt = ETH_GETCOUNTERVALUES_COUNTER_VALUE_INVALD;
  /*
    The number of outbound packets which were chosen to be discarded
    even though no errors had been detected to prevent their being
    transmitted. One possible reason for discarding such a packet could
    be to free up buffer space. (see IETF RFC 2233 ifOutDiscards)
   */
  CounterPtr->DiscOtbdPkt = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->TX_UNDERRUNS;
  /*
    total number of erroneous outbound packets
  */
  CounterPtr->ErrOtbdPkt = ETH_GETCOUNTERVALUES_COUNTER_VALUE_INVALD;
  /*
    Single collision frames: A count of successfully transmitted frames on
    a particular interface for which transmission is inhibited by exactly one
    collision. (see IETF RFC1643 dot3StatsSingleCollisionFrames)
   */
  CounterPtr->SnglCollPkt = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->SINGLE_COLLISIONS;
  /*
    Multiple collision frames: A count of successfully transmitted frames on
    a particular interface for which transmission is inhibited by more than
    one collision. (see IETF RFC1643 dot3StatsMultipleCollisionFrames)
   */
  CounterPtr->MultCollPkt = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->MULTIPLE_COLLISIONS;
  /*
    Number of deferred transmission: A count of frames for which the first
    transmission attempt on a particular interface is delayed because the
    medium is busy. (see IETF RFC1643 dot3StatsDeferred
    Transmissions)
   */
  CounterPtr->DfrdPkt = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->DEFERRED_FRAMES;
  /*
    Number of late collisions: The number of times that a collision is
    detected on a particular interface later than 512 bit-times into the
    transmission of a packet. (see IETF RFC1643 dot3StatsLateCollisions)
   */
  CounterPtr->LatCollPkt = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->LATE_COLLISIONS;

  /* hardware dependent counter value */
  CounterPtr->HwDepCtr0 = ETH_GETCOUNTERVALUES_COUNTER_VALUE_INVALD;
  CounterPtr->HwDepCtr1 = ETH_GETCOUNTERVALUES_COUNTER_VALUE_INVALD;
  CounterPtr->HwDepCtr2 = ETH_GETCOUNTERVALUES_COUNTER_VALUE_INVALD;
  CounterPtr->HwDepCtr3 = ETH_GETCOUNTERVALUES_COUNTER_VALUE_INVALD;

  DBG_ETH_GEMGETCOUNTERVALUES_EXIT(Ret,CtrlIdx,CounterPtr);

  return Ret;
}

FUNC(Std_ReturnType, ETH_CODE) Eth_GemGetRxStats
(
  uint8 CtrlIdx,
  P2VAR(Eth_RxStatsType, AUTOMATIC, EBSTUBS_APPL_DATA) RxStatsPtr
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  Std_ReturnType Ret;

  DBG_ETH_GEMGETRXSTATS_ENTRY(CtrlIdx,RxStatsPtr);

  Ret = E_OK;
  /*
    The total number of events in which packets were dropped by the
    probe due to lack of resources. Also described in IETF RFC 2819 MIB
    etherStatsDropEvents.
   */
  RxStatsPtr->RxStatsDropEvents = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->RX_RESOURCE_ERRORS;
  /*
    The total number of octets of data (including those in bad packets)
    received on the network (excluding framing bits but including FCS
    octets). Also described in IETF RFC 2819 MIB etherStatsOctets.
  */
  RxStatsPtr->RxStatsOctets = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->OCTETS_RXED_BOTTOM;
  /*
    The total number of packets (including bad packets, broadcast
    packets, and multicast packets) received. Also described in IETF RFC
    2819 MIB etherStatsPkts
  */
  RxStatsPtr->RxStatsPkts = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->FRAMES_RXED_OK;
  /*
    The total number of good packets received that were directed to the
    broadcast address. Also described in IETF RFC 2819 MIB etherStats
    BroadcastPkts
  */
  RxStatsPtr->RxStatsBroadcastPkts = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->BROADCAST_RXED;
  /*
    The total number of good packets received that were directed to a
    multicast address. Also described in IETF RFC 2819 MIB etherStats
    MulticastPkts.
  */
  RxStatsPtr->RxStatsMulticastPkts = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->MULTICAST_RXED;
  /*
    The total number of packets received that had a length of bertween 64
    and 1518 octets that had either a bad Frame Check Sequence (FCS)
    with an integral number of octets (FCS Error) or a bad FCS with a
    non-integral number of octets (Alignment Error). Also described in
    IETF RFC 2819 MIB etherStatsCRCAlignErrors
  */
  RxStatsPtr->RxdStatsCrcAlignErrors = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->FCS_ERRORS;
  /*
    The total number of packets received that were less than 64 octets
    long (excluding framing bits, but including FCS octets) and were
    otherwise well formed. Also described in IETF RFC 2819 MIB ether
    StatsUndersizePkts.
  */
  RxStatsPtr->RxStatsUndersizePkts = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->UNDERSIZE_FRAMES;
  /*
    The total number of packets received that were longer than 1518
    octets (excluding framing bits, but including FCS octets) and were
    otherwise well formed. Also described in IETF RFC 2819 MIB ether
    StatsOversizePkts
  */
  RxStatsPtr->RxStatsOversizePkts = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->EXCESSIVE_RX_LENGTH +
                                    Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->FRAMES_RXED_1519;

  /*
    The total number of packets received that were less than 64 octets in
    length (excluding framing bits but including FCS octets) and had either
    a bad Frame Check Sequence (FCS) with an integral number of octets
    (FCS Error) or a bad FCS with a non-integral number of octets
    (Alignment Error). Also described in IETF RFC 2819 MIB etherStats
    Fragments.
   */
  RxStatsPtr->RxStatsFragments = ETH_GETCOUNTERVALUES_COUNTER_VALUE_INVALD;
  /*
    The total number of packets received that were longer than 1518
    octets, and had either a bad Frame Check Sequence (FCS) with an
    integral number of octets (FCS Error) or a bad FCS with a non-integral
    number of octets (Alignment Error). Also described in IETF RFC 2819
    MIB etherStatsJabbers.
  */
  RxStatsPtr->RxStatsJabbers = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->RX_JABBERS;

  /*
    The best estimate of the total number of collisions on this Ethernet
    segment. Also described in IETF RFC 2819 MIB etherStatsCollisions
   */
  RxStatsPtr->RxStatsCollisions = ETH_GETCOUNTERVALUES_COUNTER_VALUE_INVALD;
  /*
    The total number of packets (including bad packets) received that were
    64 octets in length. Also described in IETF RFC 2819 MIB etherStats
    Pkts64Octets
  */
  RxStatsPtr->RxStatsPkts64Octets = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->FRAMES_RXED_64;
  /*
    The total number of packets (including bad packets) received that were
    between 65 and 127 octets in length. Also described in IETF RFC
    2819 MIB etherStatsPkts65to127Octets
  */
  RxStatsPtr->RxStatsPkts65to127Octets = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->FRAMES_RXED_65;
  /*
    The total number of packets (including bad packets) received that were
    between 128 and 255 octets in length. Also described in IETF RFC
    2819 MIB etherStatsPkts128to255Octets
  */
  RxStatsPtr->RxStatsPkts128to255Octets = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->FRAMES_RXED_128;
  /*
    The total number of packets (including bad packets) received that were
    between 256 and 511 octets in length. Also described in IETF RFC
    2819 MIB etherStatsPkts256to511Octets
  */
  RxStatsPtr->RxStatsPkts256to511Octets = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->FRAMES_RXED_256;
  /*
    The total number of packets (including bad packets) received that were
    between 512 and 1023 octets in length. Also described in IETF RFC
    2819 MIB etherStatsPkts512to1023Octets
  */
  RxStatsPtr->RxStatsPkts512to1023Octets = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->FRAMES_RXED_512;
  /*
    The total number of packets (including bad packets) received that were
    between 1024 and 1518 octets in length. Also described in IETF RFC
    2819 MIB etherStatsPkts1024to1518Octets
  */
  RxStatsPtr->RxStatsPkts1024to1518Octets = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->FRAMES_RXED_1024;
#if(ETH_RXSTATSTYPE_RXUNICASTFRAMES == STD_ON)
  /*
    The number of subnetwork-unicast packets delivered to a higher-layer
    protocol. Also described in IETF RFC1213 MIB ifInUcastPkts
  */
  RxStatsPtr->RxUnicastFrames = RxStatsPtr->RxStatsPkts
                              - RxStatsPtr->RxStatsBroadcastPkts
                              - RxStatsPtr->RxStatsMulticastPkts;
#endif /* (ETH_RXSTATSTYPE_RXUNICASTFRAMES == STD_ON)*/

  DBG_ETH_GEMGETRXSTATS_EXIT(Ret,CtrlIdx,RxStatsPtr);

  return Ret;
}

FUNC(Std_ReturnType, ETH_CODE) Eth_GemGetTxStats
(
  uint8 CtrlIdx,
  P2VAR(Eth_TxStatsType, AUTOMATIC, EBSTUBS_APPL_DATA) TxStatsPtr
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  Std_ReturnType Ret;

  DBG_ETH_GEMGETTXSTATS_ENTRY(CtrlIdx,TxStatsPtr);

  Ret = E_OK;
  /*
    The total number of octets transmitted out of the interface, including
    framing characters. Also described in IETF RFC1213 MIB ifOutOctets.
  */
  TxStatsPtr->TxNumberOfOctets = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->OCTETS_TXED_BOTTOM;
  /*
    The total number of packets that higher-level protocols requested be
    transmitted to a non-unicast (i.e., a subnetwork-broadcast or
    subnetwork-multicast) address, including those that were discarded or
    not sent. Also described in IETF RFC1213 MIB ifOutNUcastPkts
  */
  TxStatsPtr->TxNUcastPkts = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->BROADCAST_TXED
                           + Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->MULTICAST_TXED;
  /*
    The total number of packets that higher-level protocols requested be
    transmitted to a subnetwork-unicast address, including those that were
    discarded or not sent. Also described in IETF RFC1213 MIB ifOut
    UcastPkts.
  */
  TxStatsPtr->TxUniCastPkts = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->FRAMES_TXED_OK
                            - TxStatsPtr->TxNUcastPkts;

  DBG_ETH_GEMGETTXSTATS_EXIT(Ret,CtrlIdx,TxStatsPtr);

  return Ret;
}


FUNC(Std_ReturnType, ETH_CODE) Eth_GemGetTxErrorCounterValues
(
  uint8 CtrlIdx,
  P2VAR(Eth_TxErrorCounterValuesType, AUTOMATIC, EBSTUBS_APPL_DATA) TxErrorCounterValuesPtr
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  Std_ReturnType Ret;

  DBG_ETH_GEMGETTXERRORCOUNTERVALUES_ENTRY(CtrlIdx,TxErrorCounterValuesPtr);

  Ret = E_OK;
  /*
    The number of outbound packets which were chosen to be discarded
    even though no errors had been detected to prevent their being
    transmitted. One possible reason for discarding such a packet could
    be to free up buffer space. Also described in IETF RFC1213 MIB ifOut
    Discards
   */
  TxErrorCounterValuesPtr->TxDroppedNoErrorPkts = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->TX_UNDERRUNS;
  /*
    Not transmitted because of errors. Also described in IETF RFC1213 MIB if
    OutErrors
  */
  TxErrorCounterValuesPtr->TxDroppedErrorPkts = ETH_GETCOUNTERVALUES_COUNTER_VALUE_INVALD;
  /*
    A count of frames for which the first transmission attempt on a
    particular interface is delayed because the medium is busy. The count
    represented by an instance of this object does not include frames
    involved in collisions. Also described in IETF RFC1643 MIB dot3Stats
    DeferredTransmissions
  */
  TxErrorCounterValuesPtr->TxDeferredTrans = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->DEFERRED_FRAMES;
  /*
    A count of successfully transmitted frames on a particular interface for
    which transmission is inhibited by exactly one collision. A frame that is
    counted by an instance of this object is also counted by the
    corresponding instance of either the TxUniCastPkts and TxNUcast
    Pkts and is not counted by the corresponding instance of the Tx
    MultipleCollision object. Also described in IETF RFC1643 MIB
    dot3StatsSingleCollisionFrames
  */
  TxErrorCounterValuesPtr->TxSingleCollision = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->SINGLE_COLLISIONS;
  /*
    A count of successfully transmitted frames on a particular interface for
    which transmission is inhibited by more than one collision. A frame
    that is counted by an instance of this object is also counted by the
    corresponding instance of either the TxUniCastPkts and TxNUcast
    Pkts and is not counted by the corresponding instance of the TxSingle
    Collision object. Also described in IETF RFC1643 MIB dot3Stats
    MultipleCollisionFrames.
  */
  TxErrorCounterValuesPtr->TxMultipleCollision = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->MULTIPLE_COLLISIONS;
  /*
    The number of times that a collision is detected on a particular
    interface later than 512 bit-times into the transmission of a packet. Five
    hundred and twelve bit-times corresponds to 51.2 microseconds on a
    10 Mbit/s system. A (late) collision included in a count represented by
    an instance of this object is also considered as a (generic) collision for
    purposes of other collision-related statistics. Also described in IETF
    RFC1643 MIB dot3StatsLateCollisions
  */
  TxErrorCounterValuesPtr->TxLateCollision = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->LATE_COLLISIONS;
  /*
    A count of frames for which transmission on a particular interface fails
    due to excessive collisions. Also described in IETF RFC1643 MIB
    dot3StatsExcessiveCollisions
  */
  TxErrorCounterValuesPtr->TxExcessiveCollison = Eth_GemCtrlBaseAddr[(CtrlInstIdx)]->EXCESSIVE_COLLISIONS;

  DBG_ETH_GEMGETTXERRORCOUNTERVALUES_EXIT(Ret,CtrlIdx,TxErrorCounterValuesPtr);

  return Ret;
}
#endif /* (ETH_ANY_COUNTER_SUPPORT == STD_ON) */


FUNC(void, ETH_CODE) Eth_GemClearRxIrqFlag
(
  uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  uint32 RegVal;

  DBG_ETH_GEMCLEARRXIRQFLAG_ENTRY(CtrlIdx);

  /* write of 1 clears the interrupt flag */
  RegVal = 0U;
  ETH_GEM_PREP_SET_BITS( RegVal, INT_STATUS_RECEIVE_COMPLETE);
  /* !LINKSTO Eth.EB.EthSafeMemoryWrite, 1 */
  /* Deviation MISRAC2012-3 */
  ETH_GEM_CTRL_WRITE_READ( CtrlInstIdx, INT_STATUS, RegVal);
  ETH_DRIV_DSB();

  DBG_ETH_GEMCLEARRXIRQFLAG_EXIT(CtrlIdx);
  return;
}

FUNC(void, ETH_CODE) Eth_GemClearTxIrqFlag
(
  uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  uint32 RegVal;

  DBG_ETH_GEMCLEARTXIRQFLAG_ENTRY(CtrlIdx);

  /* write of 1 clears the interrupt flag */
  RegVal = 0U;
  ETH_GEM_PREP_SET_BITS( RegVal, INT_STATUS_TRANSMIT_COMPLETE);
  /* !LINKSTO Eth.EB.EthSafeMemoryWrite, 1 */
  /* Deviation MISRAC2012-3 */
  ETH_GEM_CTRL_WRITE_READ( CtrlInstIdx, INT_STATUS, RegVal);
  ETH_DRIV_DSB();

  DBG_ETH_GEMCLEARTXIRQFLAG_EXIT(CtrlIdx);
  return;
}

FUNC(boolean, ETH_CODE) Eth_GemIsRxIrqFlagSet
(
  uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  uint32 RegVal;
  boolean Ret = FALSE;

  DBG_ETH_GEMISRXIRQFLAGSET_ENTRY(CtrlIdx);

  RegVal = ETH_GEM_CTRL_READ( CtrlInstIdx, INT_STATUS);
  /* Check whether the bit is set */
  if( (RegVal & ETH_GEM_INT_STATUS_RECEIVE_COMPLETE_Msk) != 0U )
  {
    Ret = TRUE;
  }

  DBG_ETH_GEMISRXIRQFLAGSET_EXIT(Ret,CtrlIdx);
  return Ret;
}

FUNC(boolean, ETH_CODE) Eth_GemIsTxRxIrqFlagSet
(
  uint8 CtrlIdx
)
{
  boolean Ret;
  boolean RetTx;
  boolean RetRx;

  DBG_ETH_GEMISTXRXIRQFLAGSET_ENTRY(CtrlIdx);

  /* Check whether the bit is set */
  RetTx = Eth_GemIsTxIrqFlagSet(CtrlIdx);
  RetRx = Eth_GemIsRxIrqFlagSet(CtrlIdx);
  Ret = RetTx || RetRx;

  DBG_ETH_GEMISTXRXIRQFLAGSET_EXIT(Ret,CtrlIdx);
  return Ret;
}

extern FUNC( void, ETH_CODE) Eth_GemInsertSrcPhyAddr
(
  uint8 CtrlIdx,
  P2VAR(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) BufAddr
)
{
  /* Deviation MISRAC2012-5 <START> */
  P2VAR(uint16, AUTOMATIC, ETH_APPL_DATA) pAddrHi =
                            (P2VAR(uint16, AUTOMATIC, ETH_APPL_DATA)) &BufAddr[ETH_PHY_ADDRESS_LEN];
  P2VAR(uint32, AUTOMATIC, ETH_APPL_DATA) pAddrLo =
                       (P2VAR(uint32, AUTOMATIC, ETH_APPL_DATA)) &BufAddr[ETH_PHY_ADDRESS_LEN + 2U];
  /* Deviation MISRAC2012-5 <STOP> */

  ETH_GEM_ASSERTBOUND_SIZE_SRCADDR( CtrlIdx);
  /* Copy source physical address after the destination MAC address into tx frame. Because our
   * buffers are always at least 4 byte aligned we can use uint16/uint32 write accesses.
   */
  *pAddrHi = Eth_GemSrcAddr[CtrlIdx].AddrHi;
  *pAddrLo = Eth_GemSrcAddr[CtrlIdx].AddrLo;
  return;
}

FUNC(boolean, ETH_CODE) Eth_GemIsTxIrqFlagSet
(
  uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  uint32 RegVal;
  boolean Ret = FALSE;

  DBG_ETH_GEMISTXIRQFLAGSET_ENTRY(CtrlIdx);

  RegVal = ETH_GEM_CTRL_READ( CtrlInstIdx, INT_STATUS);
  /* Check whether the bit is set */
  if( (RegVal & ETH_GEM_INT_STATUS_TRANSMIT_COMPLETE_Msk) != 0U )
  {
    Ret = TRUE;
  }

  DBG_ETH_GEMISTXIRQFLAGSET_EXIT(Ret, CtrlIdx);
  return Ret;
}

FUNC(boolean, ETH_CODE) Eth_GemIsRxIrqEnabled
(
  uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  uint32 RegVal;
  boolean Ret = FALSE;

  DBG_ETH_GEMISRXIRQENABLED_ENTRY(CtrlIdx);

  RegVal = ETH_GEM_CTRL_READ( CtrlInstIdx, INT_MASK);
  /* Check whether the bit is reset, if bit is reset the ineterupt is enabled */
  if( (RegVal & ETH_GEM_INT_MASK_RECEIVE_COMPLETE_INTERRUPT_MASK_Msk) == 0U )
  {
    Ret = TRUE;
  }

  DBG_ETH_GEMISRXIRQENABLED_EXIT(Ret,CtrlIdx);
  return Ret;
}

FUNC(boolean, ETH_CODE) Eth_GemIsTxIrqEnabled
(
  uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  uint32 RegVal;
  boolean Ret = FALSE;

  DBG_ETH_GEMISTXIRQENABLED_ENTRY(CtrlIdx);

  RegVal = ETH_GEM_CTRL_READ( CtrlInstIdx, INT_MASK);
  /* Check whether the bit is reset, if bit is reset the ineterupt is enabled */
  if( (RegVal & ETH_GEM_INT_MASK_TRANSMIT_COMPLETE_INTERRUPT_MASK_Msk) == 0U )
  {
    Ret = TRUE;
  }

  DBG_ETH_GEMISTXIRQENABLED_EXIT(Ret,CtrlIdx);
  return Ret;
}

FUNC(void, ETH_CODE) Eth_GemSetRxIrqMode
(
  const uint8 CtrlIdx,
  const uint8 QueRxIdx,
  const Eth_ModeType Mode
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;

  DBG_ETH_GEMSETRXIRQMODE_ENTRY(CtrlIdx,QueRxIdx,Mode);

#if (ETH_QOS_SUPPORT == STD_ON)
  /* In case of prio rx queue enable the irq flag of prio queue; execption: when a irq delay is
   * configured than rx queue 0 irq is always triggered, in this case we do not enable the prio
   * queue irq.
   */
  if((pCtrl->QueRxBeIdx != QueRxIdx) && (pCtrl->RxIrqWdgCnt == 0U))
  {
    /* Provided rx queue index is a prio rx queue. */
    CONSTP2CONST(Eth_QueRxCfgType, AUTOMATIC, ETH_APPL_CONST) pQueRx =
                                                             ETH_CFG_GET_PTR_TO_QUERXCFG(QueRxIdx);
    const Eth_HwQueRxType HwQueRx = pQueRx->HwQueRx;
    /* Deviation MISRAC2012-3 */
    P2VAR(volatile uint32, AUTOMATIC, ETH_APPL_DATA) BaseIntQAddress;

    if( Mode == ETH_MODE_ACTIVE )
    {
      ETH_GEM_GET_ABS_REG_ADDRESS(BaseIntQAddress, CtrlInstIdx, INT_Q1_ENABLE);
      /* Write of 1 enables the interrupt. */
      BaseIntQAddress[ETH_GEM_HWQUERX2REGIDX(HwQueRx)] =
                                    ETH_GEM_INT_Q1_ENABLE_ENABLE_RECEIVE_COMPLETE_INTERRUPT_Msk;
    }
    else
    {
      ETH_GEM_GET_ABS_REG_ADDRESS(BaseIntQAddress, CtrlInstIdx, INT_Q1_DISABLE);
      /* Write of 1 disables the interrupt. */
      BaseIntQAddress[ETH_GEM_HWQUERX2REGIDX(HwQueRx)] =
                                     ETH_GEM_INT_Q1_ENABLE_ENABLE_RECEIVE_COMPLETE_INTERRUPT_Msk;
    }

  }
  else
#else /* (ETH_QOS_SUPPORT == STD_ON) */
  TS_PARAM_UNUSED(QueRxIdx);
#endif /* (ETH_QOS_SUPPORT == STD_ON) */
  {
    /* Provided you is the best effort tx queue. */
    if( Mode == ETH_MODE_ACTIVE )
    {
      /* Write of 1 enables the interrupt. */
      ETH_GEM_CTRL_WRITE
              ( CtrlInstIdx, INT_ENABLE, ETH_GEM_INT_ENABLE_ENABLE_RECEIVE_COMPLETE_INTERRUPT_Msk);
    }
    else
    {
      /* Write of 1 disables the interrupt. */
      ETH_GEM_CTRL_WRITE
             ( CtrlInstIdx, INT_DISABLE, ETH_GEM_INT_ENABLE_ENABLE_RECEIVE_COMPLETE_INTERRUPT_Msk);
    }
  }
  ETH_DRIV_DSB();

  DBG_ETH_GEMSETRXIRQMODE_EXIT(CtrlIdx,QueRxIdx,Mode);
  return;
}

FUNC(void, ETH_CODE) Eth_GemSetTxIrqMode
(
  const uint8 CtrlIdx,
  const uint8 QueTxBufIdx,
  const Eth_ModeType Mode
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;

  DBG_ETH_GEMSETTXIRQMODE_ENTRY(CtrlIdx,QueTxBufIdx,Mode);

#if (ETH_QOS_SUPPORT == STD_ON)
  if( pCtrl->QueTxBufBeIdx != QueTxBufIdx)
  {
    /* Provided queue is a prio tx queue. Retrieve the tx buffer descriptor queue. */
    CONSTP2CONST(Eth_QueTxBufCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBuf =
                                                      ETH_CFG_GET_PTR_TO_QUETXBUFCFG(QueTxBufIdx);

    Eth_GemSetTxIrqModeInt( CtrlInstIdx, pQueTxBuf->QueTxBdIdx, Mode);
  }
  else
#else /* (ETH_QOS_SUPPORT == STD_ON) */
  TS_PARAM_UNUSED(QueTxBufIdx);
#endif /* (ETH_QOS_SUPPORT == STD_ON) */
  {
    /* Provided you is the best effort tx queue. */
    if( Mode == ETH_MODE_ACTIVE )
    {
      /* Write of 1 enables the interrupt. */
      ETH_GEM_CTRL_WRITE
           ( CtrlInstIdx, INT_ENABLE, ETH_GEM_INT_ENABLE_ENABLE_TRANSMIT_COMPLETE_INTERRUPT_Msk);
    }
    else
    {
      /* Write of 1 disables the interrupt. */
      ETH_GEM_CTRL_WRITE
        ( CtrlInstIdx, INT_DISABLE, ETH_GEM_INT_DISABLE_DISABLE_TRANSMIT_COMPLETE_INTERRUPT_Msk);
    }
    ETH_DRIV_DSB();
  }

  DBG_ETH_GEMSETTXIRQMODE_EXIT(CtrlIdx,QueTxBufIdx,Mode);
  return;
}

/* Deviation MISRAC2012-4 <+5> */
extern FUNC(boolean, ETH_CODE) Eth_GemRxFrameLost
(
  uint8 CtrlIdx,
  uint8 QueRxIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  uint32 RegVal;
  boolean Ret = FALSE;

  TS_PARAM_UNUSED( QueRxIdx);

  RegVal = ETH_GEM_CTRL_READ( CtrlInstIdx, RECEIVE_STATUS);
  /* Check if Rx buffer overflow happened during reception */
  if( (RegVal & ETH_GEM_RECEIVE_STATUS_RECEIVE_OVERRUN123_Msk) != 0U )
  {
    RegVal = ETH_GEM_RECEIVE_STATUS_RECEIVE_OVERRUN123_Msk;
    ETH_GEM_CTRL_WRITE( CtrlInstIdx, RECEIVE_STATUS, RegVal);
    Ret = TRUE;
  }
  /* Check if bresp is not OK */
  /* CHECK: NOPARSE */
  if( (RegVal & ETH_GEM_RECEIVE_STATUS_RESP_NOT_OK1234_Msk) != 0U )
  {
    RegVal = ETH_GEM_RECEIVE_STATUS_RESP_NOT_OK1234_Msk;
    ETH_GEM_CTRL_WRITE( CtrlInstIdx, RECEIVE_STATUS, RegVal);
    Ret = TRUE;
  }
  /* CHECK: PARSE */

  return Ret;
}

#if (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON)
FUNC(void, ETH_CODE) Eth_GemAddPhysAddrFilter
(
  uint8 CtrlIdx,
  P2CONST(uint8, AUTOMATIC, ETH_APPL_DATA) PhysAddrPtr,
  uint16 AddrIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  uint32 RegPos;
  uint32 RegVal;

  DBG_ETH_GEMADDPHYSADDRFILTER_ENTRY(CtrlIdx,PhysAddrPtr,AddrIdx);

  /* Select register and get position of bit to write in hash table */
  RegPos = Eth_PhysAddrHashBit( PhysAddrPtr);
  Eth_AddrFiltPhysAddrPool[AddrIdx].Hash = (uint8)RegPos;
  if( (RegPos & ETH_GEM_HASH_SEL_MASK) != 0U)
  {
    /* HASH TOP */
    RegPos &= ~((uint32)ETH_GEM_HASH_SEL_MASK);
    RegVal = ((uint32)1U) << RegPos;
    ETH_GEM_CTRL_SET_BITS( CtrlInstIdx, HASH_TOP, RegVal);
  }
  else
  {
    /* HASH BOTTOM */
    RegPos &= ~((uint32)ETH_GEM_HASH_SEL_MASK);
    RegVal = ((uint32)1U) << RegPos;
    ETH_GEM_CTRL_SET_BITS( CtrlInstIdx, HASH_BOTTOM, RegVal);
  }
  DBG_ETH_GEMADDPHYSADDRFILTER_EXIT(CtrlIdx,PhysAddrPtr,AddrIdx);

  return;
}
/* Deviation MISRAC2012-4 <+6> */
FUNC(void, ETH_CODE) Eth_GemRemovePhysAddrFilter
(
  uint8 CtrlIdx,
  P2CONST(uint8, AUTOMATIC, ETH_APPL_DATA) PhysAddrPtr,
  uint16 AddrIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const uint16 AddrIdxStart = pCtrl->OffsetRxMulticastPoolIdx;
  const uint16 AddrIdxEnd = AddrIdxStart + Eth_AddrFiltPhysAddrPoolNo[CtrlIdx];
  uint32 RegPos;
  uint32 RegVal;
  uint8 Crc32Cnt;
  uint16 Idx;

  DBG_ETH_GEMREMOVEPHYSADDRFILTER_ENTRY(CtrlIdx,PhysAddrPtr,AddrIdx);

  TS_PARAM_UNUSED(PhysAddrPtr);
  Crc32Cnt = 0U;
  /* Instead of recalculation of hash take the already stored hash for this address */
  RegPos = Eth_AddrFiltPhysAddrPool[AddrIdx].Hash;

  /* Check if there is Physical Address with same hash value in the pool */
  for ( Idx = AddrIdxStart; Idx < AddrIdxEnd; Idx++)
  {
    if( Eth_AddrFiltPhysAddrPool[Idx].Hash == (uint8)RegPos)
    {
      Crc32Cnt++;
    }
  }
  /* If there is only one address that corresponds to hash value,
   * select register and get position of bit to clear in hash table */
  if ( Crc32Cnt == 1U)
  {
    const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;

    if( (RegPos & ETH_GEM_HASH_SEL_MASK) != 0U)
    {
      /* HASH TOP */
      RegPos &= ~((uint32)ETH_GEM_HASH_SEL_MASK);
      RegVal = (uint32)1U << RegPos;
      ETH_GEM_CTRL_CLEAR_BITS( CtrlInstIdx, HASH_TOP, RegVal);
    }
    else
    {
      /* HASH BOTTOM */
      RegPos &= ~((uint32)ETH_GEM_HASH_SEL_MASK);
      RegVal = (uint32)1U << RegPos;
      ETH_GEM_CTRL_CLEAR_BITS( CtrlInstIdx, HASH_BOTTOM, RegVal);
    }
  }

  DBG_ETH_GEMREMOVEPHYSADDRFILTER_EXIT(CtrlIdx,PhysAddrPtr,AddrIdx);

  return;
}

FUNC(void, ETH_CODE) Eth_GemFlushPhysAddrFilter
(
  uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;

  DBG_ETH_GEMFLUSHPHYSADDRFILTER_ENTRY(CtrlIdx);

  ETH_GEM_CTRL_WRITE( CtrlInstIdx, HASH_TOP, ETH_GEM_HASH_TOP_ADDRESS_FLUSH);
  ETH_GEM_CTRL_WRITE( CtrlInstIdx, HASH_BOTTOM, ETH_GEM_HASH_BOTTOM_ADDRESS_FLUSH);

  DBG_ETH_GEMFLUSHPHYSADDRFILTER_EXIT(CtrlIdx);

  return;
}

FUNC(void, ETH_CODE) Eth_GemPromiscuousMode
(
  uint8 CtrlIdx,
  boolean Action
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  uint32 RegVal;

  DBG_ETH_GEMPROMISCUOUSMODE_ENTRY(CtrlIdx,Action);

  RegVal = ETH_GEM_NETWORK_CONFIG_COPY_ALL_FRAMES_Msk;
  if ( Action)
  {
    ETH_GEM_CTRL_SET_BITS( CtrlInstIdx, NETWORK_CONFIG, RegVal);
  }
  else
  {
    ETH_GEM_CTRL_CLEAR_BITS( CtrlInstIdx, NETWORK_CONFIG, RegVal);
  }

  DBG_ETH_GEMPROMISCUOUSMODE_EXIT(CtrlIdx,Action);

  return;
}
#endif /* (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON) */

#if (ETH_GLOBAL_TIME_SUPPORT == STD_ON)
FUNC(Std_ReturnType, ETH_CODE) Eth_GemGetCurrentTime
(
  uint8 CtrlIdx,
  P2VAR(Eth_TimeStampQualType, AUTOMATIC, ETH_APPL_DATA) TimeQualPtr,
  P2VAR(Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) TimeStampPtr
)
{
  uint32 TempNsec;
  uint32 TempSec;
  uint16 TempSecHi;
  Std_ReturnType Res;

  DBG_ETH_GEMGETCURRENTTIME_ENTRY(CtrlIdx,TimeQualPtr,TimeStampPtr);

  Eth_GemRead1588Counter( CtrlIdx, &TempNsec, &TempSec, &TempSecHi );

  TimeStampPtr->nanoseconds = TempNsec;
  TimeStampPtr->seconds = TempSec;
  TimeStampPtr->secondsHi = TempSecHi;
  *TimeQualPtr = ETH_VALID;
  Res = E_OK;

  DBG_ETH_GEMGETCURRENTTIME_EXIT(Res,CtrlIdx,TimeQualPtr,TimeStampPtr);

  return Res;
}

FUNC(void, ETH_CODE) Eth_GemTxTimeStampSave
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx,
  uint16 BdTxIdx,
  uint16 BufTxIdxInt
)
{
  CONSTP2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) Bd0Addr =
                       Eth_GemGetBdTxAddr( CtrlIdx, QueTxBdIdx, BdTxIdx, ETH_GEM_BDTX_WORD0 );
  const uint32 BD2 = Eth_GemBdTxRead32( Bd0Addr, ETH_GEM_BDTX_WORD2);
  const uint32 BD3 = Eth_GemBdTxRead32( Bd0Addr, ETH_GEM_BDTX_WORD3);
  Eth_TimeStampType Ts;

  DBG_ETH_GEMTXTIMESTAMPSAVE_ENTRY(CtrlIdx,QueTxBdIdx,BdTxIdx,BufTxIdxInt);

  /* Get the time stamp from buf desc and save the time stamp of the transmitted frame in
   * internal array.
   */
  Eth_GemGetBdTs( CtrlIdx, BD2, BD3, &Ts );

  ETH_GEM_ASSERTBOUND_SIZE_BUFTX1588TS( BufTxIdxInt);
  Eth_GemBufTx1588Ts[BufTxIdxInt].Ns = Ts.nanoseconds;
  Eth_GemBufTx1588Ts[BufTxIdxInt].Sec = Ts.seconds;

  DBG_ETH_GEMTXTIMESTAMPSAVE_EXIT(CtrlIdx,QueTxBdIdx,BdTxIdx,BufTxIdxInt);
  return;
}
/* Deviation MISRAC2012-4 <+4> */
FUNC(void, ETH_CODE) Eth_GemGetEgressTimeStamp
(
  uint8 CtrlIdx,
  uint16 BufTxIdxInt,
  P2VAR(Eth_TimeStampQualType, AUTOMATIC, ETH_APPL_DATA) TimeQualPtr,
  P2VAR(Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) TimeStampPtr
)
{
  uint32 TempNsec;
  uint32 TempSec;
  uint16 TempSecHi;

  DBG_ETH_GEMGETEGRESSTIMESTAMP_ENTRY(CtrlIdx,BufTxIdxInt,TimeQualPtr,TimeStampPtr);

  ETH_GEM_ASSERTBOUND_SIZE_BUFTX1588TS( BufTxIdxInt);
  TimeStampPtr->nanoseconds = Eth_GemBufTx1588Ts[BufTxIdxInt].Ns;
  TimeStampPtr->seconds = Eth_GemBufTx1588Ts[BufTxIdxInt].Sec;

  /* Get Seconds Hi value from controller. */
  Eth_GemRead1588Counter( CtrlIdx, &TempNsec, &TempSec, &TempSecHi);
  if ( TempSec < Eth_GemBufTx1588Ts[BufTxIdxInt].Sec )
  {
    /* There was a second wrap around, thus decrement TempSecHi. */
    TempSecHi--;
  }
  TimeStampPtr->secondsHi = TempSecHi;

  *TimeQualPtr = ETH_VALID;

  TS_PARAM_UNUSED(CtrlIdx);

  DBG_ETH_GEMGETEGRESSTIMESTAMP_EXIT(CtrlIdx,BufTxIdxInt,TimeQualPtr,TimeStampPtr);

  return;
}

FUNC(void, ETH_CODE) Eth_GemGetIngressTimeStamp
(
  const uint8 CtrlIdx,
  CONSTP2CONST(Eth_MacRxInfoType, AUTOMATIC, ETH_APPL_DATA) pRxInfo,
  CONSTP2VAR(Eth_TimeStampQualType, AUTOMATIC, ETH_APPL_DATA) pTimeQual,
  CONSTP2VAR(Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) pTimeStamp
)
{
  const uint8 QueRxIdx = pRxInfo->QueRxIdx;
  const uint16 BdRxIdx = pRxInfo->BdIdxLUsd; /* Time stamp is in the last used buf des. */
  CONSTP2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) Bd0Addr =
                           Eth_GemGetBdRxAddr( CtrlIdx, QueRxIdx, BdRxIdx, ETH_GEM_BDRX_WORD0 );
  const uint32 BD2 = Eth_GemBdRxRead32( Bd0Addr, ETH_GEM_BDRX_WORD2);
  const uint32 BD3 = Eth_GemBdRxRead32( Bd0Addr, ETH_GEM_BDRX_WORD3);

  DBG_ETH_GEMGETINGRESSTIMESTAMP_ENTRY(CtrlIdx,pRxInfo,pTimeQual,pTimeStamp);

  /* Get the time stamp from buf desc and registers. */
  Eth_GemGetBdTs( CtrlIdx, BD2, BD3, pTimeStamp );

  *pTimeQual = ETH_VALID;

  DBG_ETH_GEMGETINGRESSTIMESTAMP_EXIT(CtrlIdx,pRxInfo,pTimeQual,pTimeStamp);
  return;
}

FUNC(Std_ReturnType, ETH_CODE) Eth_GemSetGlobalTime
(
  uint8 CtrlIdx,
  P2CONST(Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) TimeStampPtr
)
{
  Std_ReturnType Ret;

  DBG_ETH_GEMSETGLOBALTIME_ENTRY(CtrlIdx,TimeStampPtr);

  Ret = Eth_GemWrite1588Counter( CtrlIdx, TimeStampPtr->nanoseconds,
                                          TimeStampPtr->seconds,
                                          TimeStampPtr->secondsHi);

  DBG_ETH_GEMSETGLOBALTIME_EXIT(Ret,CtrlIdx,TimeStampPtr);

  return Ret;
}
#endif /* (ETH_GLOBAL_TIME_SUPPORT == STD_ON) */

#if (ETH_QOS_SUPPORT == STD_ON)
FUNC(void, ETH_CODE) Eth_GemInitTxPrioBdRegisters
(
  uint8 CtrlIdx,
  uint8 QueTxBdIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  CONSTP2CONST(Eth_QueTxBdCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBd =
                                                       ETH_CFG_GET_PTR_TO_QUETXBDCFG(QueTxBdIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  const uint16 BdTxIdxStart = pQueTxBd->OffsetBdTxIdx;
  const uint8 HwQueTxPrioIdx = Eth_GemQueTxInfo[QueTxBdIdx].HwQueTxPrioIdx;
  /* Deviation MISRAC2012-3 */
  P2VAR(volatile uint32, AUTOMATIC, ETH_APPL_DATA) BaseTransmitPrioQPtrAddress;
  /* get the start index (first idx) of the tx buffer descriptor idx (same as buffer idx) */
  P2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) TxBdAddr;

  DBG_ETH_GEMINITTXPRIOBDREGISTERS_ENTRY(CtrlIdx,QueTxBdIdx);

  ETH_GEM_ASSERTBOUND_SIZE_QUETXINFO( QueTxBdIdx);

  ETH_GEM_GET_ABS_REG_ADDRESS(BaseTransmitPrioQPtrAddress, CtrlInstIdx, TRANSMIT_Q1_PTR);

  /* Get the start address of the Tx buffer descriptor (equal to first TxBD) */
  TxBdAddr = Eth_GemGetBdTxAddr( CtrlIdx, QueTxBdIdx, BdTxIdxStart, ETH_GEM_BDTX_WORD0);
  /* Set the start address into eth controller */
  BaseTransmitPrioQPtrAddress[HwQueTxPrioIdx] = (uint32)TxBdAddr;
  /* next transmit should start with the first tx buffer, also the next TxConfirmation handling */
  Eth_GemQueTxInfo[QueTxBdIdx].TransNxt = BdTxIdxStart;
  Eth_GemQueTxInfo[QueTxBdIdx].AftTransNxt = BdTxIdxStart;
  Eth_GemQueTxInfo[QueTxBdIdx].TransIncFlag = FALSE;
  Eth_GemQueTxInfo[QueTxBdIdx].TxedOngo = FALSE;

  DBG_ETH_GEMINITTXPRIOBDREGISTERS_EXIT(CtrlIdx,QueTxBdIdx);
  return;
}

FUNC(void, ETH_CODE) Eth_GemClearPrioTxIrqFlag
(
  uint8 CtrlIdx,
  Eth_HwQueTxType HwQueTx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  /* Deviation MISRAC2012-3 */
  P2VAR(volatile uint32, AUTOMATIC, ETH_APPL_DATA) BaseIntQStatusAddress;

  DBG_ETH_GEMCLEARPRIOTXIRQFLAG_ENTRY(CtrlIdx,HwQueTx);

  ETH_GEM_GET_ABS_REG_ADDRESS(BaseIntQStatusAddress, CtrlInstIdx, INT_Q1_STATUS);

  /* Write of 1 clears the interrupt flag, following read ensures that write was real done. */
  /* !LINKSTO Eth.EB.EthSafeMemoryWrite, 1 */
  BaseIntQStatusAddress[ETH_GEM_HWQUETX2PRIOIDX(HwQueTx)] =
                                                      ETH_GEM_INT_Q1_STATUS_TRANSMIT_COMPLETE_Msk;
  ETH_DRIV_DSB();
  (void) BaseIntQStatusAddress[ETH_GEM_HWQUETX2PRIOIDX(HwQueTx)];

  DBG_ETH_GEMCLEARPRIOTXIRQFLAG_EXIT(CtrlIdx,HwQueTx);
  return;
}

FUNC(uint8, ETH_CODE) Eth_GemIsPrioTxIrqGetQueTxBdIdx
(
  uint8 CtrlIdx,
  Eth_HwQueTxType HwQueTx
)
{
#if (ETH_ENABLE_TX_IRQ_ANY == STD_ON)
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  /* Deviation MISRAC2012-3 */
  P2VAR(volatile uint32, AUTOMATIC, ETH_APPL_DATA) BaseIntQStatusAddress;
  uint32 RegVal;
  uint8 QueTxBdIdx = ETH_FRAME_QUE_TX_BD_IDX_NONE;

  DBG_ETH_GEMISPRIOTXIRQGETQUETXBDIDX_ENTRY(CtrlIdx,HwQueTx);

  ETH_GEM_GET_ABS_REG_ADDRESS(BaseIntQStatusAddress, CtrlInstIdx, INT_Q1_STATUS);

  RegVal = BaseIntQStatusAddress[ ETH_GEM_HWQUETX2PRIOIDX(HwQueTx)];

  /* Check whether the bit is set */
  if( (RegVal & ETH_GEM_INT_Q1_STATUS_TRANSMIT_COMPLETE_Msk) != 0U )
  {
    ETH_GEM_ASSERTBOUND_SIZE_HWQUETXMAPQUETXBD( CtrlIdx, HwQueTx);
    /* Map the HwQueTx (which is equal to real used prio tx HW queue into QueTxBdIdx. */
    QueTxBdIdx = Eth_GemHwQueTxMapQueTxBd[CtrlIdx][HwQueTx];

    if( ETH_FRAME_QUE_TX_BD_IDX_NONE == QueTxBdIdx )
    {
      /* When no tx prio queue is configured than clear the interrupt here (is a invalid irq). */
      Eth_GemClearPrioTxIrqFlag( CtrlIdx, HwQueTx);
    }
  }
#else /* (ETH_ENABLE_TX_IRQ_ANY == STD_ON) */
  const uint8 QueTxBdIdx = ETH_FRAME_QUE_TX_BD_IDX_NONE;

  TS_PARAM_UNUSED(CtrlIdx);
  TS_PARAM_UNUSED(HwQueTx);
#endif /* (ETH_ENABLE_TX_IRQ_ANY == STD_ON) */
  DBG_ETH_GEMISPRIOTXIRQGETQUETXBDIDX_EXIT(Ret, CtrlIdx,HwQueTx);
  return QueTxBdIdx;
}

FUNC(boolean, ETH_CODE) Eth_GemIsPrioTxIrqEnabled
(
  uint8 CtrlIdx,
  Eth_HwQueTxType HwQueTx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  uint32 RegVal;
  boolean Ret = FALSE;
  /* Deviation MISRAC2012-3 */
  P2VAR(volatile uint32, AUTOMATIC, ETH_APPL_DATA) BaseIntQMaskAddress;

  DBG_ETH_GEMISPRIOTXIRQENABLED_ENTRY(CtrlIdx,HwQueTx);

  ETH_GEM_GET_ABS_REG_ADDRESS(BaseIntQMaskAddress, CtrlInstIdx, INT_Q1_MASK);

  RegVal = BaseIntQMaskAddress[ ETH_GEM_HWQUETX2PRIOIDX(HwQueTx)];

  /* Check whether the bit is reset, if bit is reset the ineterupt is enabled */
  if( (RegVal & ETH_GEM_INT_Q1_MASK_TRANSMIT_COMPLETE_INTERRUPT_MASK_Msk) == 0U )
  {
    Ret = TRUE;
  }

  DBG_ETH_GEMISPRIOTXIRQENABLED_EXIT(Ret,CtrlIdx,HwQueTx);
  return Ret;
}

FUNC(void, ETH_CODE) Eth_GemInitRxPrioBdRegisters
(
  uint8 CtrlIdx,
  uint8 QueRxIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  CONSTP2CONST(Eth_QueRxCfgType, AUTOMATIC, ETH_APPL_CONST) pQueRx =
                                                           ETH_CFG_GET_PTR_TO_QUERXCFG(QueRxIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  /* Deviation MISRAC2012-3 */
  P2VAR(volatile uint32, AUTOMATIC, ETH_APPL_DATA) BaseReceivePrioQPtrAddress;
  /* get the start index (first idx) of the rx buffer descriptor idx (same as buffer idx) */
  const uint16 BdRxIdxStart = pQueRx->OffsetBdRxIdx;
  const Eth_HwQueRxType HwQueRx = pQueRx->HwQueRx;
  P2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) RxBdAddr;
  uint32 BufSize64;
  uint32 RegVal = 0U;

  DBG_ETH_GEMINITRXPRIOBDREGISTERS_ENTRY(CtrlIdx,QueRxIdx);

  ETH_GEM_GET_ABS_REG_ADDRESS(BaseReceivePrioQPtrAddress, CtrlInstIdx, RECEIVE_Q1_PTR);

  /* Get the start address of the Rx buffer descriptor (equal to first RxBD) */
  RxBdAddr = Eth_GemGetBdRxAddr(CtrlIdx, QueRxIdx, BdRxIdxStart, ETH_GEM_BDRX_WORD0);
  /* Set the start address into eth controller */
  BaseReceivePrioQPtrAddress[ ETH_GEM_HWQUERX2REGIDX(HwQueRx)] = (uint32)RxBdAddr;

  /* Set the Rx buffer size: The register value is in 64 byte unites. */
  BufSize64 = (((uint32)pQueRx->CtrlRxBufLenByte)/((uint32)ETH_RXBUFSIZE_ALIGN));
  ETH_GEM_PREP_WRITE_MASK(RegVal, DMA_RXBUF_SIZE_Q1_DMA_RX_Q_BUF_SIZE, BufSize64);

  ETH_GEM_GET_ABS_REG_ADDRESS(BaseReceivePrioQPtrAddress, CtrlInstIdx, DMA_RXBUF_SIZE_Q1);
  BaseReceivePrioQPtrAddress[ ETH_GEM_HWQUERX2REGIDX(HwQueRx)] = RegVal;

  /* Reset index for the check for the next RxIndication */
  ETH_GEM_ASSERTBOUND_SIZE_BDRXINDNXT( QueRxIdx);
  TS_AtomicAssign16( Eth_GemBdRxIndNxt[QueRxIdx], BdRxIdxStart);

#if (ETH_ENABLE_RX_IRQ_ANY == STD_ON) && (ETH_QOS_SUPPORT == STD_ON)
  ETH_GEM_ASSERTBOUND_SIZE_HWQUERXMAPQUERX( CtrlIdx, HwQueRx);
  /* Store mapping from HwQueRx into QueRxIdx. */
  Eth_GemHwQueRxMapQueRx[CtrlIdx][HwQueRx] = QueRxIdx;
#endif /* (ETH_ENABLE_RX_IRQ_ANY == STD_ON) && (ETH_QOS_SUPPORT == STD_ON) */

  DBG_ETH_GEMINITRXPRIOBDREGISTERS_EXIT(CtrlIdx,QueRxIdx);
  return;
}

FUNC(void, ETH_CODE) Eth_GemClearPrioRxIrqFlag
(
  uint8 CtrlIdx,
  Eth_HwQueRxType HwQueRx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  /* Deviation MISRAC2012-3 */
  P2VAR(volatile uint32, AUTOMATIC, ETH_APPL_CONST) BaseIntQStatusAddress;

  DBG_ETH_GEMCLEARPRIORXIRQFLAG_ENTRY(CtrlIdx,HwQueRx);

  ETH_GEM_GET_ABS_REG_ADDRESS(BaseIntQStatusAddress, CtrlInstIdx, INT_Q1_STATUS);

  /* Write of 1 clears the interrupt flag, following read ensures that write was real done. */
  /* !LINKSTO Eth.EB.EthSafeMemoryWrite, 1 */
  BaseIntQStatusAddress[ ETH_GEM_HWQUERX2REGIDX(HwQueRx)] =
                                                        ETH_GEM_INT_Q1_STATUS_RECEIVE_COMPLETE_Msk;
  ETH_DRIV_DSB();
  (void) BaseIntQStatusAddress[ ETH_GEM_HWQUERX2REGIDX(HwQueRx)];

  DBG_ETH_GEMCLEARPRIORXIRQFLAG_EXIT(CtrlIdx,HwQueRx);
  return;
}

FUNC(uint8, ETH_CODE) Eth_GemIsPrioRxIrqGetQueRxIdx
(
  uint8 CtrlIdx,
  Eth_HwQueRxType HwQueRx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  uint32 RegVal;
  uint8 QueRxIdx = ETH_FRAME_QUE_RX_IDX_NONE;
  /* Deviation MISRAC2012-3 */
  P2VAR(volatile uint32, AUTOMATIC, ETH_APPL_DATA) BaseIntQStatusAddress;

  DBG_ETH_GEMISPRIORXIRQGETQUERXIDX_ENTRY(CtrlIdx,HwQueRx);

  ETH_GEM_GET_ABS_REG_ADDRESS(BaseIntQStatusAddress, CtrlInstIdx, INT_Q1_STATUS);

  RegVal = BaseIntQStatusAddress[ ETH_GEM_HWQUERX2REGIDX(HwQueRx)];

  /* Check whether the bit is set */
  if( (RegVal & ETH_GEM_INT_Q1_STATUS_RECEIVE_COMPLETE_Msk) != 0U )
  {
#if (ETH_ENABLE_RX_IRQ_ANY == STD_ON) && (ETH_QOS_SUPPORT == STD_ON)
    ETH_GEM_ASSERTBOUND_SIZE_HWQUERXMAPQUERX( CtrlIdx, HwQueRx);
    /* Map the HwQueRx into QueRxIdx. */
    QueRxIdx = Eth_GemHwQueRxMapQueRx[CtrlIdx][HwQueRx];

    if( ETH_FRAME_QUE_TX_BD_IDX_NONE == QueRxIdx )
    {
      /* When no rx prio queue is configured than clear the interrupt here (is a invalid irq). */
      Eth_GemClearPrioRxIrqFlag( CtrlIdx, HwQueRx);
    }
#else /* (ETH_ENABLE_RX_IRQ_ANY == STD_ON) && (ETH_QOS_SUPPORT == STD_ON) */
    /* Only to avoid compiler warnings. */
    QueRxIdx = HwQueRx;
#endif /* (ETH_ENABLE_RX_IRQ_ANY == STD_ON) && (ETH_QOS_SUPPORT == STD_ON) */
  }

  DBG_ETH_GEMISPRIORXIRQGETQUERXIDX_EXIT(Ret,CtrlIdx,HwQueRx);
  return QueRxIdx;
}

FUNC(boolean, ETH_CODE) Eth_GemIsPrioRxIrqEnabled
(
  uint8 CtrlIdx,
  Eth_HwQueRxType HwQueRx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  uint32 RegVal;
  boolean Ret = FALSE;
  /* Deviation MISRAC2012-3 */
  P2VAR(volatile uint32, AUTOMATIC, ETH_APPL_DATA) BaseIntQMaskAddress;

  DBG_ETH_GEMISPRIORXIRQENABLED_ENTRY(CtrlIdx,HwQueRx);

  ETH_GEM_GET_ABS_REG_ADDRESS(BaseIntQMaskAddress, CtrlInstIdx, INT_Q1_MASK);

  RegVal = BaseIntQMaskAddress[ ETH_GEM_HWQUERX2REGIDX(HwQueRx)];

  /* Check whether the bit is set */
  if( (RegVal & ETH_GEM_INT_Q1_MASK_RECEIVE_COMPLETE_INTERRUPT_MASK_Msk) == 0U )
  {
    Ret = TRUE;
  }

  DBG_ETH_GEMISPRIORXIRQENABLED_EXIT(Ret,CtrlIdx,HwQueRx);
  return Ret;
}

#endif /* (ETH_QOS_SUPPORT == STD_ON) */

#define ETH_STOP_SEC_CODE
#include <Eth_MemMap.h>
/*==================[internal function definitions]=========================*/
#define ETH_START_SEC_CODE
#include <Eth_MemMap.h>

/* Deviation MISRAC2012-4 <+7> */
static FUNC_P2VAR(uint8, AUTOMATIC, ETH_CODE) Eth_GemGetBdRxAddr
(
  const uint8 CtrlIdx,
  const uint8 QueRxIdx,
  const uint16 BdRxIdx,
  const uint8 Offset
)
{
  CONSTP2CONST(Eth_QueRxCfgType, AUTOMATIC, ETH_APPL_CONST) pQueRx =
                                                           ETH_CFG_GET_PTR_TO_QUERXCFG(QueRxIdx);
  uint16 BdRxIdxRel;
  P2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) BdStartAddr;
  P2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) BdAddr;

  TS_PARAM_UNUSED(CtrlIdx);

  ETH_GEM_BDRXIDX_CONV_REL( pQueRx, BdRxIdx, BdRxIdxRel );
  /* get start address of all Rx buffer descriptors */
  BdStartAddr = &Eth_MemSecLst[pQueRx->BdRxMemSecIdx][pQueRx->OffsetBdRx];

  BdAddr = &BdStartAddr[ (((uint32)BdRxIdxRel) * ETH_BDRX_SIZE) + Offset];
  return BdAddr;
}
/* Deviation MISRAC2012-4 <+7> */
static FUNC_P2VAR(uint8, AUTOMATIC, ETH_CODE) Eth_GemGetBdTxAddr
(
  const uint8 CtrlIdx,
  const uint8 QueTxBdIdx,
  const uint16 BdTxIdx,
  const uint8 Offset
)
{
  CONSTP2CONST(Eth_QueTxBdCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBd =
                                                       ETH_CFG_GET_PTR_TO_QUETXBDCFG(QueTxBdIdx);
  uint16 BdTxIdxRel;
  P2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) BdStartAddr;
  P2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) BdAddr;

  TS_PARAM_UNUSED(CtrlIdx);

  ETH_GEM_BDTXIDX_CONV_REL( pQueTxBd, BdTxIdx, BdTxIdxRel );
  /* get start address of all Tx buffer descriptors */
  BdStartAddr = &Eth_MemSecLst[pQueTxBd->BdTxMemSecIdx][pQueTxBd->OffsetBdTx];

  BdAddr = &BdStartAddr[ (((uint32)BdTxIdxRel) * ETH_BDTX_SIZE) + Offset];
  return BdAddr;
}

static FUNC(void, ETH_CODE) Eth_GemBdRxWrite32
(
  CONSTP2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) Bd0Addr,
  const uint8 Offset,
  const uint32 Data
)
{
  /* Deviation MISRAC2012-3, MISRAC2012-5 */
  *( (P2VAR(volatile uint32, AUTOMATIC, ETH_APPL_DATA)) &Bd0Addr[Offset]) = Data;
  return;
}

static FUNC(uint32, ETH_CODE) Eth_GemBdRxRead32
(
  CONSTP2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) Bd0Addr,
  const uint8 Offset
)
{
  /* Deviation MISRAC2012-3, MISRAC2012-5 */
  return *( (P2VAR(volatile uint32, AUTOMATIC, ETH_APPL_DATA)) &Bd0Addr[Offset]);
}

static FUNC(void, ETH_CODE) Eth_GemBdTxWrite32
(
  CONSTP2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) Bd0Addr,
  const uint8 Offset,
  const uint32 Data
)
{
  /* Deviation MISRAC2012-3, MISRAC2012-5 */
  *( (P2VAR(volatile uint32, AUTOMATIC, ETH_APPL_DATA)) &Bd0Addr[Offset]) = Data;

  return;
}

static FUNC(uint32, ETH_CODE) Eth_GemBdTxRead32
(
  CONSTP2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) Bd0Addr,
  const uint8 Offset
)
{
  /* Deviation MISRAC2012-3, MISRAC2012-5 */
  return *( (P2VAR(volatile uint32, AUTOMATIC, ETH_APPL_DATA)) &Bd0Addr[Offset]);
}

static FUNC(void, ETH_CODE) Eth_GemClearTxBd
(
  CONSTP2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) Bd0Addr,
  const uint8 QueTxBdIdx,
  const uint16 BdTxIdx
)
{
  CONSTP2CONST(Eth_QueTxBdCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBd =
                                                       ETH_CFG_GET_PTR_TO_QUETXBDCFG(QueTxBdIdx);
  uint32 BdFlags;

  /* Set USED bit so that no transmission is done. */
  BdFlags = ETH_GEM_TXD_USED;
  if( ETH_MAC_LAST_BDTX_IDX( pQueTxBd, BdTxIdx ) )
  {
    BdFlags  |= ETH_GEM_TXD_WRAP;
  }
  ETH_DRIV_DSB();
  /* Init the TxBD control bits */
  Eth_GemBdTxWrite32( Bd0Addr, ETH_GEM_BDTX_WORD1, BdFlags);
  return;
}


/* Deviation MISRAC2012-4 <+8> */
static FUNC(void, ETH_CODE) Eth_GemInitRxBdInt
(
  const uint8 CtrlIdx,
  const uint8 QueRxIdx,
  const uint16 BdRxIdx,
  CONSTP2VAR(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) BufAddr,
  const uint16 BufLen
)
{
  CONSTP2CONST(Eth_QueRxCfgType, AUTOMATIC, ETH_APPL_CONST) pQueRx =
                                                           ETH_CFG_GET_PTR_TO_QUERXCFG(QueRxIdx);
  CONSTP2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) Bd0Addr =
                           Eth_GemGetBdRxAddr( CtrlIdx, QueRxIdx, BdRxIdx, ETH_GEM_BDRX_WORD0 );
  uint32 BdFlags = 0U;

  /* !LINKSTO Eth.SWS_Eth_00216, 1 */
#if (ETH_CTRL_ENABLE_OFFLOAD_CHECKSUM_SUPPORT == STD_ON)
  BdFlags |= ETH_GEM_RXD_TYP_MAT_SNP_NCFI;
#else /* (ETH_CTRL_ENABLE_OFFLOAD_CHECKSUM_SUPPORT == STD_ON) */
  BdFlags &= ~(ETH_GEM_RXD_TYP_MAT_SNP_NCFI);
#endif /* (ETH_CTRL_ENABLE_OFFLOAD_CHECKSUM_SUPPORT == STD_ON) */
  Eth_GemBdRxWrite32( Bd0Addr, ETH_GEM_BDRX_WORD1, BdFlags);

#if (STD_ON == ETH_GLOBAL_TIME_SUPPORT)
  /* clear WORD2 & WORD3. */
  Eth_GemBdRxWrite32( Bd0Addr, ETH_GEM_BDRX_WORD2, 0U);
  Eth_GemBdRxWrite32( Bd0Addr, ETH_GEM_BDRX_WORD3, 0U);
#endif /* (STD_ON == ETH_GLOBAL_TIME_SUPPORT) */

  /* Set the data buffer pointer into RxBD - RDES0; LSBs has own meaning:
   * Bit 0: USED bit, is 0
   * Bit 1: Wrap bit
   *  */
  /* Deviation MISRAC2012-2 */
  BdFlags = ((uint32)BufAddr) & ETH_GEM_RXD_ADDR_MASK;
    /* If last RxBD RER indication must be set */
  if( ETH_MAC_LAST_BDRX_IDX( pQueRx, BdRxIdx) )
  {
    BdFlags |= ETH_GEM_RXD_WRAP;
  }
  /* Update of buf desc word 0 with the ownership bit is done as last step (before all other
   * buf desc words must be written).
   */
  ETH_DRIV_DSB();
  Eth_GemBdRxWrite32( Bd0Addr, ETH_GEM_BDRX_WORD0, BdFlags);

  TS_PARAM_UNUSED(BufLen);
  return;
}

/* Deviation MISRAC2012-4 <+4> */
static FUNC(void, ETH_CODE) Eth_GemMiiModeInit
(
  const uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  uint32 RegVal;

  RegVal = ETH_GEM_CTRL_READ( CtrlInstIdx, CTL);
  /* The field CTL_ETH_MODE Following is set according table 31-6 in HW ref manual.
   * - MII:   0
   * - RMII:  3
   * - GMII:  1
   * - RGMII: 2
   */
  if ( pCtrl->PhyIfType == ETH_PHYIF_TYPE_XMII)
  {
    if ( pCtrl->PhyIfSubType == ETH_PHYIF_SUBTYPE_STD)
    {
      ETH_GEM_PREP_WRITE_MASK( RegVal, CTL_ETH_MODE, ETH_GEM_CTL_ETH_MODE_MII);
    }
    else
    {
      ETH_GEM_PREP_WRITE_MASK( RegVal, CTL_ETH_MODE, ETH_GEM_CTL_ETH_MODE_RMII);
    }
  }
  else /* ( pCtrl->PhyIfType == ETH_PHYIF_TYPE_XGMII) */
  {
    if ( (pCtrl->PhyIfSubType == ETH_PHYIF_SUBTYPE_STD) || (pCtrl->PhyIfSubType == ETH_PHYIF_SUBTYPE_SERIAL))
    {
      ETH_GEM_PREP_WRITE_MASK( RegVal, CTL_ETH_MODE, ETH_GEM_CTL_ETH_MODE_GMII);
    }
    else
    {
      ETH_GEM_PREP_WRITE_MASK( RegVal, CTL_ETH_MODE, ETH_GEM_CTL_ETH_MODE_RGMII);
    }
  }

  /* !LINKSTO Eth.EB.EthRefClkSrcSel, 1 */
  ETH_GEM_PREP_WRITE_MASK( RegVal, CTL_REFCLK_SRC_SEL, (uint32)pCtrl->EthRefClkSrcSel);
  /* !LINKSTO Eth.EB.EthRefClkDiv, 1 */
  ETH_GEM_PREP_WRITE_MASK( RegVal, CTL_REFCLK_DIV, (uint32)pCtrl->EthRefClkDiv);

  ETH_GEM_CTRL_WRITE( CtrlInstIdx, CTL, RegVal);

  return;
}

#if ( (ETH_ENABLE_MII_SUPPORT == STD_ON) || (ETH_ENABLE_MMD_SUPPORT == STD_ON) )

static FUNC(Eth_ReturnType, ETH_CODE) Eth_GemWaitForPhyManDone
(
  const Eth_CtrlInstIdxType CtrlInstIdx,
  const uint32 TimeOut
)
{
  uint32 RegVal;
  uint32 TimeOutTmp = TimeOut;
  Eth_ReturnType RetVal = ETH_E_NOT_OK;

  DBG_ETH_GEMWAITFORPHYMANDONE_ENTRY(CtrlInstIdx,TimeOut);

  /* Check (busy) flag. Since this possible HW issue cannot be tested we skip for code coverage. */
  /* CHECK: NOPARSE */
  do
  {
    RegVal = ETH_GEM_CTRL_READ( CtrlInstIdx, NETWORK_STATUS);
    RegVal &= ETH_GEM_NETWORK_STATUS_MAN_DONE_Msk;
    TimeOutTmp--;
  }while( ( RegVal == 0U) && ( TimeOutTmp > 0U));

  if (TimeOutTmp > 0)
  {
    RetVal = ETH_OK;
  }
  /* CHECK: PARSE */
  DBG_ETH_GEMWAITFORPHYMANDONE_EXIT(RetVal,CtrlInstIdx,TimeOut);
  return RetVal;
}

#endif /* ( (ETH_ENABLE_MII_SUPPORT == STD_ON) || (ETH_ENABLE_MMD_SUPPORT == STD_ON) ) */


#if (ETH_ENABLE_MII_SUPPORT == STD_ON)
static FUNC(Eth_ReturnType, ETH_CODE) Eth_GemMiiAccess
(
  const uint8 CtrlIdx,
  const uint8 TrcvIdx,
  const uint8 RegIdx,
  CONSTP2VAR(uint16, AUTOMATIC, ETH_APPL_DATA) RegValPtr,
  const uint32 MiiOper
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  uint32 RegVal;
  Eth_ReturnType RetVal = ETH_E_NOT_OK;
  Eth_ReturnType PhyDone;

  PhyDone = Eth_GemWaitForPhyManDone(CtrlInstIdx, ETH_GEM_MII_MNG_LOOP_MAX);
  /* If flag is cleared, MII registers are ready for read/write*/
  if(PhyDone == ETH_OK)
  {
    RegVal = 0U;
    ETH_GEM_PREP_WRITE_MASK( RegVal, PHY_MANAGEMENT_WRITE10, 2U);
    ETH_GEM_PREP_WRITE_MASK( RegVal, PHY_MANAGEMENT_REGISTER_ADDRESS, (uint32)RegIdx);
    ETH_GEM_PREP_WRITE_MASK( RegVal, PHY_MANAGEMENT_PHY_ADDRESS, (uint32)TrcvIdx);

    if( MiiOper == ETH_GEM_MII_READ)
    {
      ETH_GEM_PREP_WRITE_MASK( RegVal, PHY_MANAGEMENT_OPERATION, ETH_GEM_PHY_CL22_READ_OP);
    }
    else
    {
      ETH_GEM_PREP_WRITE_MASK( RegVal, PHY_MANAGEMENT_PHY_WRITE_READ_DATA, (uint32)(*RegValPtr));
      ETH_GEM_PREP_WRITE_MASK( RegVal, PHY_MANAGEMENT_OPERATION, ETH_GEM_PHY_WRITE_OP);
    }

    /* begin read/write */
    ETH_GEM_PREP_SET_BITS( RegVal, PHY_MANAGEMENT_WRITE1);
    ETH_GEM_CTRL_WRITE( CtrlInstIdx, PHY_MANAGEMENT, RegVal);
    ETH_DRIV_DSB();

    PhyDone = Eth_GemWaitForPhyManDone(CtrlInstIdx, ETH_GEM_MII_MNG_LOOP_MAX);
  }

  /* If flag is cleared, MII registers are ready for read*/
  if(PhyDone == ETH_OK)
  {
    if( MiiOper == ETH_GEM_MII_READ)
    {
      *RegValPtr= (uint16)(ETH_GEM_CTRL_READ( CtrlInstIdx, PHY_MANAGEMENT) \
                & ETH_GEM_PHY_MANAGEMENT_PHY_WRITE_READ_DATA_Msk);
    }
    RetVal = ETH_OK;
  }
  else
  {
    RetVal = ETH_E_NO_ACCESS;
    ETH_DET_REPORT_ERROR( ETH_INTERNAL_API_ID, ETH_E_CRTL_MII_MNG_FAILING);
  }

  return RetVal;
}
#endif /* (ETH_ENABLE_MII_SUPPORT == STD_ON) */

#if (ETH_ENABLE_MMD_SUPPORT == STD_ON)
static FUNC(Std_ReturnType, ETH_CODE) Eth_GemMiiAccessMmd
(
  const uint8 CtrlIdx,
  const uint8 TrcvIdx,
  const uint8 Mmd,
  const uint16 RegAddress,
  CONSTP2VAR(uint16, AUTOMATIC, ETH_APPL_DATA) RegValPtr,
  const uint32 MiiOper
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  uint32 RegVal[2U]={0U,0U};
  Std_ReturnType RetVal = E_NOT_OK;
  Eth_ReturnType PhyDone;


  ETH_GEM_PREP_WRITE_MASK( RegVal[0U], PHY_MANAGEMENT_WRITE10, 2U);
  ETH_GEM_PREP_WRITE_MASK( RegVal[0U], PHY_MANAGEMENT_REGISTER_ADDRESS, (uint32)Mmd);
  ETH_GEM_PREP_WRITE_MASK( RegVal[0U], PHY_MANAGEMENT_PHY_ADDRESS, (uint32)TrcvIdx);

  RegVal[1U] = RegVal[0U];

  ETH_GEM_PREP_WRITE_MASK( RegVal[0U], PHY_MANAGEMENT_PHY_WRITE_READ_DATA, (uint32)RegAddress);
  ETH_GEM_PREP_WRITE_MASK( RegVal[0U], PHY_MANAGEMENT_OPERATION, ETH_GEM_PHY_ADDR_OP);

  if( MiiOper == ETH_GEM_MII_READ)
  {
    ETH_GEM_PREP_WRITE_MASK( RegVal[1U], PHY_MANAGEMENT_OPERATION, ETH_GEM_PHY_CL45_READ_OP);
  }
  else
  {
    ETH_GEM_PREP_WRITE_MASK( RegVal[1U], PHY_MANAGEMENT_PHY_WRITE_READ_DATA, (uint32)(*RegValPtr));
    ETH_GEM_PREP_WRITE_MASK( RegVal[1U], PHY_MANAGEMENT_OPERATION, ETH_GEM_PHY_WRITE_OP);
  }

  /* Check the flag. If flag is cleared, MII registers are ready for read/write*/
  PhyDone = Eth_GemWaitForPhyManDone(CtrlInstIdx, ETH_GEM_MII_MNG_LOOP_MAX);

  /* begin read/write */
  if(PhyDone == ETH_OK)
  {
    ETH_GEM_CTRL_WRITE( CtrlInstIdx, PHY_MANAGEMENT, RegVal[0U]);
    ETH_DRIV_DSB();
    PhyDone = Eth_GemWaitForPhyManDone(CtrlInstIdx, ETH_GEM_MII_MNG_LOOP_MAX);
  }

  if(PhyDone == ETH_OK)
  {
    ETH_GEM_CTRL_WRITE( CtrlInstIdx, PHY_MANAGEMENT, RegVal[1U]);
    ETH_DRIV_DSB();
    PhyDone = Eth_GemWaitForPhyManDone(CtrlInstIdx, ETH_GEM_MII_MNG_LOOP_MAX);
  }

  if(PhyDone == ETH_OK)
  {
    if (MiiOper == ETH_GEM_MII_READ)
    {
      *RegValPtr= (uint16)(ETH_GEM_CTRL_READ( CtrlInstIdx, PHY_MANAGEMENT) \
          & ETH_GEM_PHY_MANAGEMENT_PHY_WRITE_READ_DATA_Msk);
    }
    RetVal = E_OK;
  }
  else
  {
    RetVal = E_NOT_OK;
    ETH_DET_REPORT_ERROR( ETH_INTERNAL_API_ID, ETH_E_CRTL_MMD_MNG_FAILING);
  }
  return RetVal;
}
#endif /* (ETH_ENABLE_MMD_SUPPORT == STD_ON) */

static FUNC(void, ETH_CODE) Eth_GemDisableAllInterrupts
(
  const uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  const uint32 RegVal = 0xFFFFFFFFU;


  /* Disable of all interrupts of best effort queue (rx and tx). */
  ETH_GEM_CTRL_WRITE( CtrlInstIdx, INT_DISABLE, RegVal);

  /* Disable interrupts of prio queue. There is only one interrupt register for
  * both tx and rx prio queue.
  */
  ETH_GEM_CTRL_WRITE( CtrlInstIdx, INT_Q1_DISABLE, RegVal);
  ETH_GEM_CTRL_WRITE( CtrlInstIdx, INT_Q2_DISABLE, RegVal);

  ETH_DRIV_DSB();
  return;
}
/* Deviation MISRAC2012-4 <+4> */
static FUNC(void, ETH_CODE) Eth_GemClearAllInterrupts
(
  const uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  const uint32 RegVal = 0xFFFFFFFFU;

  ETH_GEM_CTRL_WRITE( CtrlInstIdx, INT_STATUS, RegVal);

  /* Clear interrupts of prio queue by writing 1. There is only one interrupt register for
  * both tx and rx prio queue.
  */
  ETH_GEM_CTRL_WRITE( CtrlInstIdx, INT_Q1_STATUS, RegVal);
  ETH_GEM_CTRL_WRITE( CtrlInstIdx, INT_Q2_STATUS, RegVal);

  ETH_DRIV_DSB();
  return;
}

static FUNC(void, ETH_CODE) Eth_GemInitNetControlReg
(
  const uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  uint32 RegVal;

  RegVal = 0U;

  /* Disable everything first to be safe */
  ETH_GEM_CTRL_WRITE( CtrlInstIdx, NETWORK_CONTROL, RegVal);
  ETH_DRIV_DSB();
  /* Enable Mii */
  if ((pCtrl->CtrlEnableMii)==TRUE)
  {
    ETH_GEM_PREP_SET_BITS( RegVal, NETWORK_CONTROL_MAN_PORT_EN);
  }
  /* Clear statistic counter register. */
  ETH_GEM_PREP_SET_BITS( RegVal, NETWORK_CONTROL_CLEAR_ALL_STATS_REGS);

 /* Only for test purpose: Enable of controller loopback. */
#if (ETH_CTRL_LOOPBACK == STD_ON)
  ETH_GEM_PREP_SET_BITS( RegVal, NETWORK_CONTROL_LOOPBACK_LOCAL);
  ETH_GEM_PREP_SET_BITS( RegVal, NETWORK_CONTROL_LOOPBACK);
#endif /* (ETH_CTRL_LOOPBACK == STD_ON) */
  /* Write prepared RegVal to NETWORK_CONTROL register */
  ETH_GEM_CTRL_WRITE( CtrlInstIdx, NETWORK_CONTROL, RegVal);
  ETH_DRIV_DSB();
  return;
}

static FUNC(void, ETH_CODE) Eth_GemInitNetConfigReg
(
  const uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  uint32 RegVal;

  RegVal = 0U;
  /* Following bits are set according table 31-6 in HW ref manual.
   * NETWORK_CONFIG_GIGABIT_MODE_ENABLE: 1G
   * NETWORK_CONFIG_SPEED: Only in case of 100M
   * In case of 10Mbps both are cleared.
   */
  /* !LINKSTO Eth.ECUC_Eth_00063, 1 */
  if ( ETH_PHYIF_SPEED_100M == pCtrl->PhyIfSpeed)
  {
    ETH_GEM_PREP_SET_BITS( RegVal, NETWORK_CONFIG_SPEED);
  }
  else if ( ETH_PHYIF_SPEED_1G == pCtrl->PhyIfSpeed)
  {
    ETH_GEM_PREP_SET_BITS( RegVal, NETWORK_CONFIG_GIGABIT_MODE_ENABLE);
  }
  else
  {
    /* In case of 10Mbps no flag need to be set. */
  }
  /* !LINKSTO Eth.EB.EthFullDuplexEnable, 1 */
  if (pCtrl->FullDuplexEnable == TRUE)
  {
    ETH_GEM_PREP_SET_BITS( RegVal, NETWORK_CONFIG_FULL_DUPLEX);
  }


  ETH_GEM_PREP_SET_BITS( RegVal, NETWORK_CONFIG_RECEIVE_1536_BYTE_FRAMES);

  /* !LINKSTO Eth.EB.Eth_Receive_04, 1 */
  /* We keep FCS in the buffer so that we can have additional 4 bytes at the end (thus bit
   * NETWORK_CONFIG_FCS_REMOVE is not set).
   * On frame receive we subtract 4 from reported buffer length.
   */

#if (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON)
  /* Initiate filtering of multicast frames filtering by hash table */
  ETH_GEM_PREP_SET_BITS( RegVal, NETWORK_CONFIG_MULTICAST_HASH_ENABLE);
#endif

  /* !LINKSTO Eth.EB.EthEnableAllRxMulticast , 1 */
  if (pCtrl->EthEnableAllRxMulticast == TRUE)
  {
    ETH_GEM_CTRL_WRITE( CtrlInstIdx, HASH_TOP, ETH_GEM_HASH_TOP_ADDRESS_PASS_ALL);
    ETH_GEM_CTRL_WRITE( CtrlInstIdx, HASH_BOTTOM, ETH_GEM_HASH_BOTTOM_ADDRESS_PASS_ALL);
    ETH_GEM_PREP_SET_BITS( RegVal, NETWORK_CONFIG_MULTICAST_HASH_ENABLE);
  }

  /* !LINKSTO Eth.EB.EthEnablePromiscuousMode, 1 */
  if( pCtrl->EnablePromiscuousMode == TRUE)
  {
    /* Promiscuous mode configuration */
    ETH_GEM_PREP_SET_BITS( RegVal, NETWORK_CONFIG_COPY_ALL_FRAMES);
  }

  /* !LINKSTO Eth.EB.EthDropBroadcastFrame, 1 */
  if( pCtrl->DropBroadcastFrame == TRUE)
  {
    ETH_GEM_PREP_SET_BITS( RegVal, NETWORK_CONFIG_NO_BROADCAST);
  }

  /* !LINKSTO Eth.EB.EthReceiveInvalidFrame, 1 */
  if( pCtrl->ReceiveInvalidFrame == TRUE)
  {
    ETH_GEM_PREP_SET_BITS( RegVal, NETWORK_CONFIG_IGNORE_RX_FCS);
  }

  /* !LINKSTO Eth.EB.EthDisableFlowControl, 1 */
  /* The flow control (PAUSE frames) is disabled. Following flags are disabled:
   * NETWORK_CONTROL.pfc_enable
   * NETWORK_CONTROL.pfc_ctrl
   * NETWORK_CONFIG.PAUSE_ENABLE
   * NETWORK_CONFIG.DISABLE_COPY_OF_PAUSE_FRAMES
   */

  ETH_GEM_PREP_SET_BITS( RegVal, NETWORK_CONFIG_NSP_CHANGE);

  #if (ETH_ENABLE_MII_SUPPORT == STD_ON)
  /* !LINKSTO Eth.EB.EthMIICsrClockRange, 1 */
  ETH_GEM_PREP_WRITE_MASK( RegVal, NETWORK_CONFIG_MDC_CLOCK_DIVISION, (pCtrl->MIICsrClockRange));
  #endif /* (ETH_ENABLE_MII_SUPPORT == STD_ON) */

  /* The data bus is 64bit even it has only a 32bit core. */
#if (ETH_BUS_USED == ETH_BUS_AXI)
  ETH_GEM_PREP_WRITE_MASK( RegVal, NETWORK_CONFIG_DATA_BUS_WIDTH, ETH_GEM_DMA_BUS_WIDTH_64);
#else /*(ETH_BUS_USED == ETH_BUS_AXI)*/
  ETH_GEM_PREP_WRITE_MASK( RegVal, NETWORK_CONFIG_DATA_BUS_WIDTH, ETH_GEM_DMA_BUS_WIDTH_32);
#endif /*(ETH_BUS_USED == ETH_BUS_AXI)*/
  /* !LINKSTO Eth.SWS_Eth_00217, 1 */
#if (ETH_CTRL_ENABLE_OFFLOAD_CHECKSUM_SUPPORT == STD_ON)
  ETH_GEM_PREP_SET_BITS( RegVal, NETWORK_CONFIG_RECEIVE_CHECKSUM_OFFLOAD_ENABLE);
#else /* (ETH_CTRL_ENABLE_OFFLOAD_CHECKSUM_SUPPORT == STD_ON) */
  ETH_GEM_PREP_CLEAR_BITS( RegVal, NETWORK_CONFIG_RECEIVE_CHECKSUM_OFFLOAD_ENABLE);
#endif /* (ETH_CTRL_ENABLE_OFFLOAD_CHECKSUM_SUPPORT == STD_ON) */
  /* !LINKSTO Eth.EB.EthTxInterFrameGap, 1 */
  ETH_GEM_PREP_SET_BITS( RegVal, NETWORK_CONFIG_IPG_STRETCH_ENABLE);
  ETH_GEM_CTRL_WRITE( CtrlInstIdx, STRETCH_RATIO, (uint32)pCtrl->EthTxInterFrameGap);
  /* Write prepared RegVal to NETWORK_CONFIG register */
  ETH_GEM_CTRL_WRITE( CtrlInstIdx, NETWORK_CONFIG, RegVal);

  return;
}

#if (ETH_BUS_USED == ETH_BUS_AXI)
/* Some GEM sub-derivates do not use AXI bus for Ethernet,
 * so the function is skipped for code coverage
 */
/* CHECK: NOPARSE */
static FUNC(void, ETH_CODE) Eth_GemInitAxiMaxPipelineReg
(
  const uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  uint32 RegVal;

  RegVal = ETH_GEM_CTRL_READ( CtrlInstIdx, AXI_MAX_PIPELINE);

  ETH_GEM_PREP_WRITE_MASK( RegVal, AXI_MAX_PIPELINE_AW2W_MAX_PIPELINE, 2U);
  ETH_GEM_PREP_WRITE_MASK( RegVal, AXI_MAX_PIPELINE_AR2R_MAX_PIPELINE, 2U);

  /* Write prepared RegVal to AXI_MAX_PIPELINE register */
  ETH_GEM_CTRL_WRITE( CtrlInstIdx, AXI_MAX_PIPELINE, RegVal);

  return;
}
/* CHECK: PARSE */
#endif /*(ETH_BUS_USED == ETH_BUS_AXI)*/


static FUNC(void, ETH_CODE) Eth_GemInitDmaConfigReg
(
  const uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  CONSTP2CONST(Eth_QueRxCfgType, AUTOMATIC, ETH_APPL_CONST) pQueRx =
                                                  ETH_CFG_GET_PTR_TO_QUERXCFG(pCtrl->QueRxBeIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  uint32 RegVal;
  RegVal = 0;

  /* Default programable burst length = 8 */
  ETH_GEM_PREP_WRITE_MASK(RegVal, DMA_CONFIG_AMBA_BURST_LENGTH, ETH_GEM_AMBD_BURST_LEN_4);

  /* Keep default endian setup */
  ETH_GEM_PREP_CLEAR_BITS(RegVal, DMA_CONFIG_ENDIAN_SWAP_MANAGEMENT);
  ETH_GEM_PREP_CLEAR_BITS(RegVal, DMA_CONFIG_ENDIAN_SWAP_PACKET);

  /* Receiver / Transmit packet buffer memory size select (hard coded to max)*/
  ETH_GEM_PREP_SET_BITS(RegVal, DMA_CONFIG_RX_PBUF_SIZE);

  ETH_GEM_PREP_SET_BITS(RegVal, DMA_CONFIG_TX_PBUF_SIZE);

  /* Setup DMA receive buffer size in external AMBA (AXI) system memory. Buffer size is in
   * 64 byte unites (equal to buffer alignment). The best effort Rx buffer size is used.
   */
  ETH_GEM_PREP_WRITE_MASK(RegVal, DMA_CONFIG_RX_BUF_SIZE,
                              (((uint32)pQueRx->CtrlRxBufLenByte)/((uint32)ETH_RXBUFSIZE_ALIGN))
                 );
  /* Used to have the last Rx buffer 1536 bytes */
  ETH_GEM_PREP_SET_BITS(RegVal, DMA_CONFIG_INFINITE_LAST_DBUF_SIZE_EN);

  /* DMA address bus width, 0=32b, 1=64b, MXETH only supports 32b DMA address bus width,
   * so must set it 0.
   */
  ETH_GEM_PREP_CLEAR_BITS(RegVal, DMA_CONFIG_DMA_ADDR_BUS_WIDTH_1);

  ETH_GEM_PREP_SET_BITS(RegVal, DMA_CONFIG_FORCE_MAX_AMBA_BURST_TX);

#if (STD_ON == ETH_GLOBAL_TIME_SUPPORT)
  ETH_GEM_PREP_SET_BITS(RegVal, DMA_CONFIG_TX_BD_EXTENDED_MODE_EN);
  ETH_GEM_PREP_SET_BITS(RegVal, DMA_CONFIG_RX_BD_EXTENDED_MODE_EN);
#endif /* (STD_ON == ETH_GLOBAL_TIME_SUPPORT) */
  /* !LINKSTO Eth.SWS_Eth_00217, 1 */
#if (ETH_CTRL_ENABLE_OFFLOAD_CHECKSUM_SUPPORT == STD_ON)
  ETH_GEM_PREP_SET_BITS(RegVal, DMA_CONFIG_TX_PBUF_TCP_EN);
#else /* (ETH_CTRL_ENABLE_OFFLOAD_CHECKSUM_SUPPORT == STD_ON) */
  ETH_GEM_PREP_CLEAR_BITS(RegVal, DMA_CONFIG_TX_PBUF_TCP_EN);
#endif /* (ETH_CTRL_ENABLE_OFFLOAD_CHECKSUM_SUPPORT == STD_ON) */

  /* Write prepared RegVal to DMA_CONFIG register */
  ETH_GEM_CTRL_WRITE( CtrlInstIdx, DMA_CONFIG, RegVal);
  return;
}

static FUNC(void, ETH_CODE) Eth_GemClearStats
(
  const uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  uint32 RegVal;

  RegVal = ETH_GEM_CTRL_READ( CtrlInstIdx, NETWORK_CONTROL);
  ETH_GEM_PREP_SET_BITS( RegVal, NETWORK_CONTROL_CLEAR_ALL_STATS_REGS);

  /* Write prepared RegVal to NETWORK_CONTROL register */
  ETH_GEM_CTRL_WRITE( CtrlInstIdx, NETWORK_CONTROL, RegVal);

  return;
}

static FUNC(void, ETH_CODE) Eth_GemInterruptEnableRegInit
(
  const uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  uint32 RegVal;

  ETH_DRIV_DSB();
  RegVal = 0U;
  if( pCtrl->CtrlEnableTxInterrupt == TRUE )
  {
    RegVal |= ETH_GEM_INT_ENABLE_ENABLE_TRANSMIT_COMPLETE_INTERRUPT_Msk;
  }
  if( pCtrl->CtrlEnableRxInterrupt == TRUE )
  {
    RegVal |= ETH_GEM_INT_ENABLE_ENABLE_RECEIVE_COMPLETE_INTERRUPT_Msk;
  }
  ETH_GEM_CTRL_SET_BITS( CtrlInstIdx, INT_ENABLE, RegVal);

  /* !LINKSTO Eth.EB.Eth_RxIrqDelay_Controller, 1 */
  if (pCtrl->RxIrqWdgCnt != 0U)
  {
    RegVal = (((uint32)pCtrl->RxIrqWdgCnt) << ETH_GEM_INT_MODERATION_RX_INT_MODERATION_Pos)
           & ETH_GEM_INT_MODERATION_RX_INT_MODERATION_Msk;

    ETH_GEM_CTRL_WRITE( CtrlInstIdx, INT_MODERATION, RegVal);
  }

#if (ETH_QOS_SUPPORT == STD_ON)
  if( pCtrl->CtrlEnableTxInterrupt == TRUE )
  {
    Eth_GemPrioTxInterruptEnableRegInit(CtrlIdx);
  }
  if( pCtrl->CtrlEnableRxInterrupt == TRUE )
  {
    Eth_GemPrioRxInterruptEnableRegInit(CtrlIdx);
  }
#endif /* ETH_QOS_SUPPORT == STD_ON */
  return;
}

static FUNC(void, ETH_CODE) Eth_GemMacAddrRegInit
(
  const uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  P2CONST(uint8, AUTOMATIC, ETH_APPL_DATA) PhyAddr;

  PhyAddr = pCtrl->CtrlPhyAddress;

  Eth_GemSetPhysAddr(CtrlIdx, PhyAddr);

  return;
}

static FUNC(void, ETH_CODE) Eth_GemCheckFrameType
(
  const uint8 CtrlIdx,
  CONSTP2VAR(Eth_MacRxInfoType, AUTOMATIC, ETH_APPL_DATA) pRxInfo
)
{
  const uint8 QueRxIdx = pRxInfo->QueRxIdx;
  const uint16 BdIdxStart = pRxInfo->BdIdx;
  P2VAR(Eth_DataType, AUTOMATIC, ETH_APPL_DATA) BufAddr;
  uint32 AddrHi;
  uint16 AddrLo;

  DBG_ETH_GEMCHECKFRAMETYPE_ENTRY(CtrlIdx,pRxInfo);

  BufAddr = Eth_BdrRxGetBufAddrByBdRxIdx( CtrlIdx, QueRxIdx, BdIdxStart);

  /* Since the physical destination address is always at the begin of the Ethernet frame and
   * the Ethernet frame is always address aligned, we can access to it via 32bit/16bit pointer.
   */
  /* Deviation MISRAC2012-5 */
  AddrHi = *( (P2VAR(uint32, AUTOMATIC, ETH_APPL_DATA)) &BufAddr[0U] );
  AddrLo = *( (P2VAR(uint16, AUTOMATIC, ETH_APPL_DATA)) &BufAddr[4U] );
  /* Check if the frame is unicast: We check if bit0 of byte 0 of the destination address is set.
   * Since this controller is only used for ARM architecture the endianness is always little.
   */
  if( ( (*((P2VAR(uint8, AUTOMATIC, ETH_APPL_DATA)) &AddrHi)) & ETH_GEM_MC_BIT) == 0U)
  {
    pRxInfo->FrameRxType = ETH_MAC_FRAMERX_UNIQUE;
  }
  else if( (ETH_32BIT_MAX == AddrHi) && (ETH_16BIT_MAX == AddrLo) )
  {
    pRxInfo->FrameRxType = ETH_MAC_FRAMERX_BROADCAST;
  }
  else
  {
    pRxInfo->FrameRxType = ETH_MAC_FRAMERX_MULTICAST;
  }
  DBG_ETH_GEMCHECKFRAMETYPE_EXIT(CtrlIdx,pRxInfo);
  return;
}

#if (ETH_QOS_SUPPORT == STD_ON)
static FUNC(void, ETH_CODE) Eth_GemTxRxRoutingRegInit
(
  const uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  /* Deviation MISRAC2012-3 */
  P2VAR(volatile uint32, AUTOMATIC, ETH_APPL_DATA) BaseScreeningRegisterAddress;

  uint32 RegVal = 0U;
  ETH_FRAME_CONST_QUERXBEIDX(pCtrl)
  uint8 PrioSet = 0U;
  uint8 QueRxIdx;
  uint8 PrioCount = 0U;
  uint8 i = 0U;

  ETH_GEM_GET_ABS_REG_ADDRESS(BaseScreeningRegisterAddress, CtrlInstIdx, SCREENING_TYPE_2_REGISTER_0);

  for( QueRxIdx = QueRxIdxStart; QueRxIdx < QueRxIdxEnd; QueRxIdx++)
  {
    CONSTP2CONST(Eth_QueRxCfgType, AUTOMATIC, ETH_APPL_CONST) pQueRx =
                                                             ETH_CFG_GET_PTR_TO_QUERXCFG(QueRxIdx);
    /* get priorities of the HW RX Queues. Ignore BE queue */
    if( QueRxIdx != QueRxBeIdx)
    {
      for( i = 0U; i <= ETH_QOS_PRIO_HIGH; i++)
      {
        if ( ((pQueRx->PrioSet >> i) & 0x01U) == 0x01U)
        {
          PrioSet = i;

          RegVal = 0U;
          ETH_GEM_PREP_SET_BITS( RegVal, SCREENING_TYPE_2_REGISTER_0_VLAN_ENABLE);
          ETH_GEM_PREP_WRITE_MASK( RegVal, SCREENING_TYPE_2_REGISTER_0_VLAN_PRIORITY, PrioSet);
          ETH_GEM_PREP_WRITE_MASK( RegVal, SCREENING_TYPE_2_REGISTER_0_QUEUE_NUMBER, (pQueRx->HwQueRx));

#ifdef TS_POLYSPACE
          /* Skip this assignment for Polyspace, because it cannot resolve it correctly. */
#else /* TS_POLYSPACE */
          BaseScreeningRegisterAddress[PrioCount] = RegVal;
#endif /* TS_POLYSPACE */

          PrioCount++;
        }
      }
    }
  }
  return;
}
#endif /* ETH_QOS_SUPPORT == STD_ON */

/* Deviation MISRAC2012-4 <+4> */
static FUNC(Std_ReturnType, ETH_CODE) Eth_GemTimeStampSupportRegInit
(
  const uint8 CtrlIdx
)
{
  Std_ReturnType Ret;
#if (STD_ON == ETH_GLOBAL_TIME_SUPPORT)
  {
    CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
    const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
    const uint32 GlobalTimeClock = pCtrl->GlobalTimeClock;
    uint32 RegVal;
    uint32 Rest;
    uint32 Divisor;
    /* !LINKSTO Eth.EB.EthGlobalTimeClock, 1 */
    uint8 Itr;

    /* Enable TS for all frames: Mode = 3 */
    /* TX buf desc */
    RegVal = ETH_GEM_CTRL_READ(CtrlInstIdx, TX_BD_CONTROL);
    ETH_GEM_PREP_WRITE_MASK( RegVal, TX_BD_CONTROL_TX_BD_TS_MODE, 3U);
    ETH_GEM_CTRL_WRITE( CtrlInstIdx, TX_BD_CONTROL, RegVal );
    /* RX buf desc */
    RegVal = ETH_GEM_CTRL_READ(CtrlInstIdx, RX_BD_CONTROL);
    ETH_GEM_PREP_WRITE_MASK( RegVal, RX_BD_CONTROL_RX_BD_TS_MODE, 3U);
    ETH_GEM_CTRL_WRITE( CtrlInstIdx, RX_BD_CONTROL, RegVal );

    /* Initialization of the 1588 timer increment registers. */
    /* Before the TSU_TIMER_INCR_NS_INCREMENT register is written the TSU_TIMER_INCR_SUB_NSEC is
     * written: The rest of the division is always taken to calculate the bytes of the sub ns:
     *   SubNsec byte1 =   ( (10E9 % Clock) * 256) / clock
     * To avoid overflow following calculation is done following:
     *   SubNsec byte1 =   ( 10E9 % Clock)  / (clock / 256)
     * This is continued for byte2 and byte2 of sub ns.
     */
    RegVal = 0U;
    Rest = ETH_GEM_NSEC_IN_ONE_SEC;
    Divisor = GlobalTimeClock;
    for( Itr = 0U; Itr < 3U; Itr ++)
    {
      uint32 IncVal;

      Rest = Rest % Divisor;
      Divisor /= 256U;
      IncVal = Rest / Divisor;

      RegVal |= IncVal << Eth_GemTsuTimNsShft[Itr];
    }
    ETH_GEM_CTRL_WRITE( CtrlInstIdx, TSU_TIMER_INCR_SUB_NSEC, RegVal);
    ETH_DRIV_DSB();
    /* Initialization of the ns increment register: Increment set to:  10E9 / GlobalTimeClk */
    RegVal = ETH_GEM_CTRL_READ(CtrlInstIdx, TSU_TIMER_INCR);
    ETH_GEM_PREP_WRITE_MASK( RegVal, TSU_TIMER_INCR_NS_INCREMENT,
                               (((uint32)ETH_GEM_NSEC_IN_ONE_SEC) / ((uint32)GlobalTimeClock))
                   );
    ETH_GEM_CTRL_WRITE( CtrlInstIdx, TSU_TIMER_INCR, RegVal );

    /* Init values for global time nsec, sec and sec hi */
    ETH_GEM_CTRL_WRITE( CtrlInstIdx, TSU_TIMER_MSB_SEC, 0U);
    ETH_GEM_CTRL_WRITE( CtrlInstIdx, TSU_TIMER_SEC, 0U);
    ETH_GEM_CTRL_WRITE( CtrlInstIdx, TSU_TIMER_NSEC, 0U);

    Ret = E_OK;
  }
#else /* (STD_ON == ETH_GLOBAL_TIME_SUPPORT) */
  TS_PARAM_UNUSED(CtrlIdx);
  Ret = E_OK;
#endif /* (STD_ON == ETH_GLOBAL_TIME_SUPPORT) */
  return Ret;
}

static FUNC(void, ETH_CODE) Eth_SetPhysAddrHash
(
  const uint8 CtrlIdx,
  const uint32 hAddrTop,
  const uint32 hAddrBot
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;

  ETH_GEM_CTRL_WRITE( CtrlInstIdx, HASH_TOP, hAddrTop);
  ETH_GEM_CTRL_WRITE( CtrlInstIdx, HASH_BOTTOM, hAddrBot);

  return;
}

static FUNC(void, ETH_CODE) Eth_DisableSpecAddr
(
  const uint8 CtrlIdx,
  const uint8 addrNum
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;

  switch(addrNum)
  {
    case (0U):
      ETH_GEM_CTRL_WRITE( CtrlInstIdx, SPEC_ADD1_BOTTOM, 0U);
      ETH_GEM_CTRL_WRITE( CtrlInstIdx, SPEC_ADD1_TOP, 0U);
      break;
    case (1U):
      ETH_GEM_CTRL_WRITE( CtrlInstIdx, SPEC_ADD2_BOTTOM, 0U);
      ETH_GEM_CTRL_WRITE( CtrlInstIdx, SPEC_ADD2_TOP, 0U);
      break;
    case (2U):
      ETH_GEM_CTRL_WRITE( CtrlInstIdx, SPEC_ADD3_BOTTOM, 0U);
      ETH_GEM_CTRL_WRITE( CtrlInstIdx, SPEC_ADD3_TOP, 0U);
      break;
    default:
      ETH_GEM_CTRL_WRITE( CtrlInstIdx, SPEC_ADD4_BOTTOM, 0U);
      ETH_GEM_CTRL_WRITE( CtrlInstIdx, SPEC_ADD4_TOP, 0U);
      break;
  }

  return;
}
#if (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON)
static FUNC(uint8, ETH_CODE) Eth_PhysAddrHashBit
(
  CONSTP2CONST(uint8, AUTOMATIC, ETH_VAR) PhysAddrPtr
)
{
  uint32 PhysAddrBottom;
  uint32 PhysAddrTop;
  uint8 hash_index = 0U;
  uint8 i;

  /* Divide the PhysAddrPtr to 2 temporary variables to use it in the hash algorithm */
  TS_MemCpy( &PhysAddrBottom, &(PhysAddrPtr[0U]), 4U);
  PhysAddrTop = 0U;
  TS_MemCpy( &PhysAddrTop, &(PhysAddrPtr[3U]), 3U);

  for ( i = 0U; i < 8U; i++)
  {
    if ( i < 4U)
    {
      hash_index ^= (uint8)(PhysAddrBottom >> ( i*6U));
    }
    else
    {
      hash_index ^= (uint8)(PhysAddrTop >> (( i-4U) * 6U));
    }
  }
  return ( hash_index & 0x3FU);
}
#endif /* (ETH_UPDATE_PHYS_ADDR_FILTER_SUPPORT == STD_ON) */

static FUNC(void, ETH_CODE) Eth_GemFrameFilterRegInit
(
  const uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  uint8 i;

  for ( i=0U; i<ETH_GEM_NUM_SPEC_ADD_FILTERS; i++)
  {
    Eth_DisableSpecAddr( CtrlIdx, i);
  }
  if (pCtrl->EthEnableAllRxMulticast != TRUE)
  {
    Eth_SetPhysAddrHash( CtrlIdx, 0U, 0U);
  }
  return;
}

#if (STD_ON == ETH_GLOBAL_TIME_SUPPORT)
static FUNC(void, ETH_CODE) Eth_GemRead1588Counter
(
  const uint8 CtrlIdx,
  CONSTP2VAR( uint32, AUTOMATIC, ETH_APPL_DATA) NanosecondsPtr,
  CONSTP2VAR( uint32, AUTOMATIC, ETH_APPL_DATA) SecondsPtr,
  CONSTP2VAR( uint16, AUTOMATIC, ETH_APPL_DATA) SecondsHiPtr
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  uint32 NanosecondsTemp;

  *NanosecondsPtr =         ETH_GEM_CTRL_READ( CtrlInstIdx, TSU_TIMER_NSEC);
  ETH_DRIV_DSB();
  *SecondsPtr =             ETH_GEM_CTRL_READ( CtrlInstIdx, TSU_TIMER_SEC);
  *SecondsHiPtr =   (uint16)ETH_GEM_CTRL_READ( CtrlInstIdx, TSU_TIMER_MSB_SEC);
  ETH_DRIV_DSB();
  /* Check if wrap around happened */
  NanosecondsTemp =         ETH_GEM_CTRL_READ( CtrlInstIdx, TSU_TIMER_NSEC);
  /* CHECK: NOPARSE */
  if( NanosecondsTemp < *NanosecondsPtr)
  {
    *SecondsPtr =           ETH_GEM_CTRL_READ( CtrlInstIdx, TSU_TIMER_SEC);
    *SecondsHiPtr = (uint16)ETH_GEM_CTRL_READ( CtrlInstIdx, TSU_TIMER_MSB_SEC);
    *NanosecondsPtr = NanosecondsTemp;
  }
  /* CHECK: PARSE */
  return;
}

static FUNC(Std_ReturnType, ETH_CODE) Eth_GemWrite1588Counter
(
  const uint8 CtrlIdx,
  const uint32 nanoseconds,
  const uint32 seconds,
  const uint16 secondsHi
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  Std_ReturnType Ret;

  ETH_GEM_CTRL_WRITE( CtrlInstIdx, TSU_TIMER_MSB_SEC, ((uint32)secondsHi));
  ETH_GEM_CTRL_WRITE( CtrlInstIdx, TSU_TIMER_SEC, seconds);
  ETH_GEM_CTRL_WRITE( CtrlInstIdx, TSU_TIMER_NSEC, nanoseconds);

  Ret = E_OK;

  return Ret;
}

static FUNC(void, ETH_CODE) Eth_GemGetBdTs
(
  const uint8 CtrlIdx,
  const uint32 BD2,
  const uint32 BD3,
  CONSTP2VAR(Eth_TimeStampType, AUTOMATIC, ETH_APPL_DATA) pTs
)
{
  uint32 Sec;
  uint32 TempNsec;
  uint32 TempSec;
  uint32 TempSecUpd;
  uint16 TempSecHi;

  /* Nano sec are in buf desc word 2 bit 0..29. */
  pTs->nanoseconds = ( BD2 & ETH_GEM_TS_NANO_SEC_MASK);

  /* Lower bits of sec are in word 2 bit 30..31 and word 3 lower bits. */
  Sec = (  ( BD2 >> ETH_GEM_TS_SEC0_SHIFT) |
              (( BD3 & ETH_GEM_TS_SEC1_MASK) << ETH_GEM_TS_SEC1_POS_SHIFT )
        );

  /* Add the upper bits of sec count from 1588 timer */
  Eth_GemRead1588Counter( CtrlIdx, &TempNsec, &TempSec, &TempSecHi );
  /* If the MSB is set in the timestamp, but not in current time than there was a rolled over.
   * For correction subtract the max sec value in the buffer desc.
   */
  if(((Sec & (ETH_GEM_TS_SEC_TOP >> 1U)) != 0U)&&(( TempSec & (ETH_GEM_TS_SEC_TOP >> 1U)) == 0U))
  {
    TempSecUpd = TempSec - ETH_GEM_TS_SEC_TOP;
  }
  else
  {
    TempSecUpd = TempSec;
  }
  Sec += ((~ETH_GEM_TS_SEC_MASK) & TempSecUpd);
  pTs->seconds = Sec;

  /* Correct a possible overflow in SecHi. */
  if ( TempSec < Sec )
  {
    /* There was a second wrap around, thus decrement TempSecHi */
    TempSecHi--;
  }
  pTs->secondsHi = TempSecHi;
}
#endif /* (STD_ON == ETH_GLOBAL_TIME_SUPPORT) */

static FUNC(boolean, ETH_CODE) Eth_GemTxFrameTransmitted
(
  const uint8 CtrlIdx,
  const uint8 QueTxBdIdx,
  const uint16 BdTxIdx,
  CONSTP2VAR(boolean, AUTOMATIC, ETH_APPL_DATA) pLastBuf
)
{
  CONSTP2VAR(uint8, AUTOMATIC, ETH_APPL_DATA) Bd0Addr =
                       Eth_GemGetBdTxAddr( CtrlIdx, QueTxBdIdx, BdTxIdx, ETH_GEM_BDTX_WORD0 );
  uint32 BdFlags;
  boolean Trans;

  BdFlags = Eth_GemBdTxRead32( Bd0Addr, ETH_GEM_BDTX_WORD1);
  /* When the USED flag is set, the frame was transmitted */
  Trans = ((BdFlags & ETH_GEM_TXD_USED) != 0U) ? TRUE : FALSE;
  /* Return if this is the last buffer of a frame. */
  *pLastBuf = ((BdFlags & ETH_GEM_TXD_LAST_BUF) != 0U) ? TRUE : FALSE;
  return Trans;
}

#if (ETH_QOS_SUPPORT == STD_ON)
static FUNC(void, ETH_CODE) Eth_GemPrioTxInterruptEnableRegInit
(
  const uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  ETH_FRAME_CONST_QUETXBDBEIDX( pCtrl)
  uint8 QueTxBdIdx;

  for( QueTxBdIdx = QueTxBdIdxStart; QueTxBdIdx < QueTxBdIdxEnd; QueTxBdIdx ++)
  {
    /* Best effort queue need not be handled. */
    if( QueTxBdBeIdx != QueTxBdIdx)
    {
      Eth_GemSetTxIrqModeInt( CtrlInstIdx, QueTxBdIdx, ETH_MODE_ACTIVE);
    }
  }
  return;
}

static FUNC(void, ETH_CODE) Eth_GemMapPrioQue
(
  const uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  ETH_FRAME_CONST_QUETXBDBEIDX( pCtrl)
  uint8 QueTxBdIdxPrio;
  Eth_HwQueTxType HwQueTx;
  uint8 HwQueTxPrioIdx = 0U;

#if (ETH_ENABLE_TX_IRQ_ANY == STD_ON)
  /* Initialize the mapping table. For configured queues it will be overwritten below. */
  for( HwQueTx = ETH_HWQUETX_BESTEFFORT; HwQueTx < ETH_GEM_HWQUETX_NO; HwQueTx++)
  {
    ETH_GEM_ASSERTBOUND_SIZE_HWQUETXMAPQUETXBD( CtrlIdx, HwQueTx);
    Eth_GemHwQueTxMapQueTxBd[CtrlIdx][HwQueTx] = ETH_FRAME_QUE_TX_BD_IDX_NONE;
  }
  {
    CONSTP2CONST(Eth_QueTxBdCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBd =
                                                ETH_CFG_GET_PTR_TO_QUETXBDCFG(pCtrl->QueTxBdBeIdx);

    ETH_GEM_ASSERTBOUND_SIZE_HWQUETXMAPQUETXBD( CtrlIdx, pQueTxBd->HwQueTx);
    /* Store mapping from best effort HwQueTx into QueTxBdBeIdx. */
    Eth_GemHwQueTxMapQueTxBd[CtrlIdx][pQueTxBd->HwQueTx] = QueTxBdBeIdx;
  }
#endif /* (ETH_ENABLE_TX_IRQ_ANY == STD_ON) */

  /* According the HW ref manual the used prio queues must be always start with the first prio
   * queue and must be consecutive. To fulfill this we make a new assignment of the configured
   * prio queues to the HW prio queues (starting with the first HW prio queue). The last HW prio
   * queue has the highest priority (Class A).
   */
  for( HwQueTx = (ETH_GEM_HWQUETX_NO - 1U); HwQueTx > ETH_HWQUETX_BESTEFFORT; HwQueTx--)
  {
    for( QueTxBdIdxPrio = QueTxBdIdxStart; QueTxBdIdxPrio < QueTxBdIdxEnd; QueTxBdIdxPrio ++)
    {
      CONSTP2CONST(Eth_QueTxBdCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBdPrio =
                                                   ETH_CFG_GET_PTR_TO_QUETXBDCFG(QueTxBdIdxPrio);

      if( (QueTxBdBeIdx != QueTxBdIdxPrio) && (pQueTxBdPrio->HwQueTx == HwQueTx) )
      {
        /* This priority is configured, allocate the next HW prio tx queue. */
        ETH_GEM_ASSERTBOUND_SIZE_QUETXINFO( QueTxBdIdxPrio);
        Eth_GemQueTxInfo[QueTxBdIdxPrio].HwQueTxPrioIdx = HwQueTxPrioIdx;

#if (ETH_ENABLE_TX_IRQ_ANY == STD_ON)
        /* Store mapping from the used prio tx HW queue (HwQueTxPrioIdx) into QueTxBdIdx. */
        Eth_GemHwQueTxMapQueTxBd[CtrlIdx][HwQueTxPrioIdx + 1U] = QueTxBdIdxPrio;
#endif /* (ETH_ENABLE_TX_IRQ_ANY == STD_ON) */

        /* Prepare of allocation the next prio queue. */
        HwQueTxPrioIdx++;
        break;
      }
    }
  }
  return;
}

static FUNC(void, ETH_CODE) Eth_GemQosCbsConfig
(
  const uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  const Eth_CtrlInstIdxType CtrlInstIdx = pCtrl->CtrlInstIdx;
  uint32 RegCbsControl = 0U;
  Eth_HwQueTxType HwQueTx;
  uint8 CbsRegIdx = 0U;

  /* According the register description (and also tests) the register ETH0_cbs_idleslope_q_a is
   * valid for the highest prio queue. This is independent how many prio queues are configured.
   * E.g. when only one prio queue is configured than it is valid for q1, when 2 prio queues are
   * configured than it is valid for q2.
   * Therefore we iterate from the most prio (ClassA) down.
   */

  for( HwQueTx = ETH_HWQUETX_CLASSA; HwQueTx < ETH_GEM_HWQUETX_NO; HwQueTx++)
  {
    ETH_FRAME_CONST_QUETXBDIDX( pCtrl)
    uint8 QueTxBdIdx;

    for( QueTxBdIdx = QueTxBdIdxStart; QueTxBdIdx < QueTxBdIdxEnd; QueTxBdIdx ++)
    {
      CONSTP2CONST(Eth_QueTxBdCfgType, AUTOMATIC, ETH_APPL_CONST) pQueTxBd =
                                                   ETH_CFG_GET_PTR_TO_QUETXBDCFG(QueTxBdIdx);
      if(pQueTxBd->HwQueTx == HwQueTx)
      {
        switch( CbsRegIdx )
        {
          case 0U:
          {
            /* Prio queue 0 is used Remark: Register description is misleading, tests shows that this
             * register is for prio queue 0.
             */
            ETH_GEM_CTRL_WRITE( CtrlInstIdx, CBS_IDLESLOPE_Q_A, pQueTxBd->BandwidthPara);
            ETH_DRIV_DSB();
            /* Enable of CBS for this queue. */
            ETH_GEM_PREP_SET_BITS( RegCbsControl, CBS_CONTROL_CBS_ENABLE_QUEUE_A);
            break;
          }
          case 1U:
          {
            /* Prio queue 1 is used, configure idle slope. */
            ETH_GEM_CTRL_WRITE( CtrlInstIdx, CBS_IDLESLOPE_Q_B, pQueTxBd->BandwidthPara);
            ETH_DRIV_DSB();
            /* Enable of CBS for this queue. */
            ETH_GEM_PREP_SET_BITS( RegCbsControl, CBS_CONTROL_CBS_ENABLE_QUEUE_B);
            break;
          }
          /* CHECK: NOPARSE */
          default:
          {
            ETH_UNREACHABLE_CODE_ASSERT( ETH_TRANSMIT_SVCID);
            break;
          }
          /* CHECK: PARSE */
        }
        /* For next prio use next CBS register. */
        CbsRegIdx++;
      }
    }
  }
  ETH_GEM_CTRL_WRITE( CtrlInstIdx, CBS_CONTROL, RegCbsControl);
  return;
}

static FUNC(void, ETH_CODE) Eth_GemPrioRxInterruptEnableRegInit
(
  const uint8 CtrlIdx
)
{
  CONSTP2CONST(Eth_CtrlType, AUTOMATIC, ETH_APPL_CONST) pCtrl = ETH_CFG_GET_PTR_TO_CTRL(CtrlIdx);
  ETH_FRAME_CONST_QUERXIDX( pCtrl)
  uint8 QueRxIdx;

  for( QueRxIdx = QueRxIdxStart; QueRxIdx < QueRxIdxEnd; QueRxIdx ++)
  {
    Eth_GemSetRxIrqMode( CtrlIdx, QueRxIdx, ETH_MODE_ACTIVE);
  }
  return;
}

FUNC(void, ETH_CODE) Eth_GemSetTxIrqModeInt
(
  const uint8 CtrlInstIdx,
  const uint8 QueTxBdIdx,
  const Eth_ModeType Mode
)
{
  const uint8  HwQueTxPrioIdx = Eth_GemQueTxInfo[QueTxBdIdx].HwQueTxPrioIdx;
  /* Deviation MISRAC2012-3 */
  P2VAR(volatile uint32, AUTOMATIC, ETH_APPL_DATA) BaseIntQAddress;

  ETH_GEM_ASSERTBOUND_SIZE_QUETXINFO( QueTxBdIdx);

  if( Mode == ETH_MODE_ACTIVE )
  {
    ETH_GEM_GET_ABS_REG_ADDRESS(BaseIntQAddress, CtrlInstIdx, INT_Q1_ENABLE);
    /* Write of 1 enables the interrupt. */
    BaseIntQAddress[HwQueTxPrioIdx] = ETH_GEM_INT_Q1_ENABLE_ENABLE_TRANSMIT_COMPLETE_INTERRUPT_Msk;
  }
  else
  {
    ETH_GEM_GET_ABS_REG_ADDRESS(BaseIntQAddress, CtrlInstIdx, INT_Q1_DISABLE);
    /* Write of 1 disables the interrupt. */
    BaseIntQAddress[HwQueTxPrioIdx]=ETH_GEM_INT_Q1_DISABLE_DISABLE_TRANSMIT_COMPLETE_INTERRUPT_Msk;
  }
  ETH_DRIV_DSB();

  return;
}

#endif /* (ETH_QOS_SUPPORT == STD_ON) */
#define ETH_STOP_SEC_CODE
#include <Eth_MemMap.h>
/*==================[end of file]===========================================*/

