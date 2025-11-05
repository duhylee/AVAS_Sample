#ifndef ETH_GEMBD_H
#define ETH_GEMBD_H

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

#include <Eth_Counter.h>
#include <Eth_Mac.h>
/*==================[macros]================================================*/

/*
 ********************************************************************************
 * register bit macros
 ********************************************************************************
 */
/* hege: can be deleted (not used) BEGIN ? */
#define GEM_GXL_MODULE_ID_V0    0x0007U
#define GEM_GXL_MODULE_ID_V1    0x0107U
#define GEM_XL_MODULE_ID        0x0008U

#define XGM_GXL_MODULE_ID       0x000BU

#define OFFLOADS_GEM_GXL_REV    0x0107U

#define ETH_GEM_MIN_TXBD           1U
#define ETH_GEM_MIN_RXBD           1U

#define MAX_JUMBO_FRAME_LENGTH  16383U
/* hege: can be deleted (not used) BEGIN ? */

/* Tx buffer descriptor word offsets. */
#define ETH_GEM_BDTX_WORD0                  0x00U
#define ETH_GEM_BDTX_WORD1                  0x04U
#define ETH_GEM_BDTX_WORD2                  0x08U
#define ETH_GEM_BDTX_WORD3                  0x0CU

/* Tx Descriptor flags/status - word 1 only */
#define ETH_GEM_TXD_LAST_BUF       ((uint32)1U << 15U)
#define ETH_GEM_TXD_NO_AUTO_CRC    ((uint32)1U << 16U)
#define ETH_GEM_TXD_UFO_ENABLE     ((uint32)1U << 17U)
#define ETH_GEM_TXD_TSO_ENABLE     ((uint32)1U << 18U)
#define ETH_GEM_TXD_AUTOSEQ_SEL    ((uint32)1U << 19U)
#define ETH_GEM_TXD_CHKOFF_SHIFT   (20U)
#define ETH_GEM_TXD_CHKOFF_MASK    ((uint32)1U << ETH_GEM_TXD_CHKOFF_SHIFT)
#define ETH_GEM_TXD_TS_VALID       ((uint32)1U << 23U)
#define ETH_GEM_TXD_STREAM_SHIFT   (24U)
#define ETH_GEM_TXD_STREAM_MASK    (3U << ETH_GEM_TXD_STREAM_SHIFT)
#define ETH_GEM_TXD_LATE_COLL      ((uint32)1U << 26U)
#define ETH_GEM_TXD_FR_CORR        ((uint32)1U << 27U)
#define ETH_GEM_TXD_UNDERRUN       ((uint32)1U << 28U)
#define ETH_GEM_TXD_RETRY_EXC      ((uint32)1U << 29U)
#define ETH_GEM_TXD_WRAP           ((uint32)1U << 30U)
#define ETH_GEM_TXD_USED           ((uint32)1U << 31U)
/* MSS/MFS only used on word 1 of 2nd descriptor */
#define ETH_GEM_TXD_MSSMFS_SHIFT   (16U)
#define ETH_GEM_TXD_MSSMFS_MASK    (0x3FFFU << ETH_GEM_TXD_MSSMFS_SHIFT)
#define ETH_GEM_TXD_LEN_MASK       (((uint32)1U << 14U) - 1U)

/* Rx buffer descriptor word offsets. */
#define ETH_GEM_BDRX_WORD0                  0x00U
#define ETH_GEM_BDRX_WORD1                  0x04U
#define ETH_GEM_BDRX_WORD2                  0x08U
#define ETH_GEM_BDRX_WORD3                  0x0CU

/* Rx Descriptor flags - word 0 */
#define ETH_GEM_RXD_USED        ((uint32)1U << 0U) /* OWN */
#define ETH_GEM_RXD_WRAP        ((uint32)1U << 1U)
#define ETH_GEM_RXD_TS_VALID    ((uint32)1U)
#define ETH_GEM_RXD_ADDR_MASK   (0xFFFFFFFCU) /* hege: shall be 0xFFFFFFF8U */
#define ETH_GEM_RXD_ADDR_SHIFT  (2U)

/* Rx Descriptor flags/status - word 1 */
#define ETH_GEM_RXD_LEN_MASK        (((uint32)1U << 13U) - 1U)
/* need to include bit 13 if jumbo frames enabled */
#define ETH_GEM_RXD_LEN13_FCS_STAT  ((uint32)1U << 13U)
#define ETH_GEM_RXD_SOF             ((uint32)1U << 14U)
#define ETH_GEM_RXD_EOF             ((uint32)1U << 15U)
#define ETH_GEM_RXD_CFI             ((uint32)1U << 16U)
#define ETH_GEM_RXD_VLAN_PRI_SHIFT  (17U)
#define ETH_GEM_RXD_VLAN_PRI_MASK   ((uint32)7U << ETH_GEM_RXD_VLAN_PRI_SHIFT)
/* if header-data splitting, these definitions are valid when not EOF: */
#define ETH_GEM_RXD_HDR             ((uint32)1U << 16U)  /* header buffer */
#define ETH_GEM_RXD_EOH             ((uint32)1U << 17U)  /* end of header */

#define ETH_GEM_RXD_PRI_TAG         ((uint32)1U << 20U)
#define ETH_GEM_RXD_VLAN_TAG        ((uint32)1U << 21U)
                /* either Type ID match register or
                 (if Rx chksum offload enabled) checksum status */
#define ETH_GEM_RXD_TYP_IDR_CHK_STA_SHIFT (22U)
#define ETH_GEM_RXD_TYP_IDR_CHK_STA_MASK ((uint32)3U << ETH_GEM_RXD_TYP_IDR_CHK_STA_SHIFT)
                /* either Type ID matched or
                 (if Rx chksum offload enabled) SNAP encoded and no CFI */
#define ETH_GEM_RXD_TYP_MAT_SNP_NCFI   ((uint32)1U << 24U)
#define ETH_GEM_RXD_SPEC_REG_SHIFT     (25U)
#define ETH_GEM_RXD_SPEC_REG_MASK      ((uint32)3U << ETH_GEM_RXD_SPEC_REG_SHIFT)
#define ETH_GEM_RXD_SPEC_ADD_MAT       ((uint32)1U << 27U)
#define ETH_GEM_RXD_EXT_ADD_MAT        ((uint32)1U << 28U)
#define ETH_GEM_RXD_UNI_HASH_MAT       ((uint32)1U << 29U)
#define ETH_GEM_RXD_MULTI_HASH_MAT     ((uint32)1U << 30U)
#define ETH_GEM_RXD_BROADCAST_DET      ((uint32)1U << 31U)

/* For Tx/Rx time stamp extraction from descriptor words*/
#define ETH_GEM_TS_NANO_SEC_MASK       (0x3FFFFFFFU)
#define ETH_GEM_TS_SEC0_SHIFT          (30U)
#define ETH_GEM_TS_SEC1_MASK           (0x03FFU)
#define ETH_GEM_TS_SEC1_POS_SHIFT      (2U)
#define ETH_GEM_TS_SEC_WIDTH           (12U)
#define ETH_GEM_TS_SEC_TOP             ((uint32)1U << ETH_GEM_TS_SEC_WIDTH)
#define ETH_GEM_TS_SEC_MASK            (ETH_GEM_TS_SEC_TOP - 1U)

/* Mask for selection top or bottom register of the hash table */
#define ETH_GEM_HASH_SEL_MASK          0x20U

/* ------------------------------------------------------------------*/
#define ETH_GEM_PHY_ADDR_OP             0U
#define ETH_GEM_PHY_WRITE_OP            1U
#define ETH_GEM_PHY_CL22_READ_OP        2U
#define ETH_GEM_PHY_CL45_READ_INC_OP    2U
#define ETH_GEM_PHY_CL45_READ_OP        3U

#define ETH_GEM_TWO_BD_WORD_SIZE        8U    /* Size required for two buffer descriptor word (in bytes). */
#define ETH_GEM_BYTES_PER_WORD_SHIFT    2U    /* Shift variable for number of bytes in a word */
#define ETH_GEM_DESC_WORD_NUM_MAX       6U    /* Maximum number of words allowed in a descriptor. */

#define ETH_GEM_AMBD_BURST_LEN_1     0x01U    /* for ETH_GEM_DMA_DBUR_LEN_1 */
#define ETH_GEM_AMBD_BURST_LEN_4     0x04U    /* for ETH_GEM_DMA_DBUR_LEN_4 */
#define ETH_GEM_AMBD_BURST_LEN_8     0x08U    /* for ETH_GEM_DMA_DBUR_LEN_8 */
#define ETH_GEM_AMBD_BURST_LEN_16    0x10U    /* for ETH_GEM_DMA_DBUR_LEN_16 */





#endif /* ifndef ETH_GEMBD_H */
/*==================[end of file]===========================================*/

