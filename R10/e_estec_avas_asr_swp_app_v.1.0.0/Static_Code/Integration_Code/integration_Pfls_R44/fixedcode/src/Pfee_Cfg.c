/*******************************************************************************
**                                                                            **
**  (C) 2024 HYUNDAI AUTOEVER Corp.                                           **
**  Confidential Proprietary Information. Distribution Limited.               **
**  This source code is permitted to be used only in projects contracted      **
**  with Hyundai Autoever, and any other use is prohibited.                   **
**  If you use it for other purposes or change the source code,               **
**  you may take legal responsibility.                                        **
**  In this case, There is no warranty and technical support.                 **
**                                                                            **
**  SRC-MODULE: Pfee_Cfg.c                                                     **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : P-Fee Driver                                                  **
**                                                                            **
**  PURPOSE   : Provision of Information of User Configuration                **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: no                                           **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/
/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date          By          Description                            **
********************************************************************************
** 1.0.0    24-07-2024    LMT          CP44-10815                             **
*******************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Pfee_Cfg.h"

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
#if (PFEE_PFLS_CFG_SUPPORT == STD_ON)
    Pfee_PartitionCfgType Pfee_PartitionCfg[PFEE_NUMBER_OF_PARTITIONS];
#else
    /* Configurations of PfeePartitionCfg */
    const Pfee_PartitionCfgType Pfee_PartitionCfg[PFEE_NUMBER_OF_PARTITIONS] =
    {
        /* PfeePartition_0 */
        {
            0x2000, /* u32SectorStartAddr */
            8192U,  /* u32PartitionSize */
            256U    /* u32WritePageSize */
        },
        /* PfeePartition_1 */
        {
            0x4000, /* u32SectorStartAddr */
            8192U,  /* u32PartitionSize */
            256U    /* u32WritePageSize */
        }
    };
#endif

/* Configuration of Pfee blocks */
const Pfee_BlockCfgType Pfee_BlockConfig[PFEE_NUMBER_OF_BLOCK] =
{
    /* SecurityLevel Att_Cnt */
    {
        PfeeConf_FeeBlock_ATT_CNT, /* u16BlockNumber */
        PfeeConf_FeeBlock_ATT_CNT_LEN /* u16BlockSize */
    },
    /* Reserved */
    {
        PfeeConf_FeeBlock_2BYTE_RES1, /* u16BlockNumber */
        PfeeConf_FeeBlock_2BYTE_RES1_LEN /* u16BlockSize */        
    },
    /* Reserved */
    {
        PfeeConf_FeeBlock_2BYTE_RES2, /* u16BlockNumber */
        PfeeConf_FeeBlock_2BYTE_RES2_LEN /* u16BlockSize */        
    },
    /* Reserved */
    {
        PfeeConf_FeeBlock_2BYTE_RES3, /* u16BlockNumber */
        PfeeConf_FeeBlock_2BYTE_RES3_LEN /* u16BlockSize */
    },
    /* Reserved */
    {
        PfeeConf_FeeBlock_2BYTE_RES4, /* u16BlockNumber */
        PfeeConf_FeeBlock_2BYTE_RES4_LEN /* u16BlockSize */        
    },
    /* Reserved */
    {
        PfeeConf_FeeBlock_1BYTE_RES1, /* u16BlockNumber */
        PfeeConf_FeeBlock_1BYTE_RES1_LEN /* u16BlockSize */        
    },
    /* Reserved */
    {
        PfeeConf_FeeBlock_1BYTE_RES2, /* u16BlockNumber */
        PfeeConf_FeeBlock_1BYTE_RES2_LEN /* u16BlockSize */        
    },
    /* Reserved */
    {
        PfeeConf_FeeBlock_1BYTE_RES3, /* u16BlockNumber */
        PfeeConf_FeeBlock_1BYTE_RES3_LEN /* u16BlockSize */        
    },
    /* Reserved */
    {
        PfeeConf_FeeBlock_1BYTE_RES4, /* u16BlockNumber */
        PfeeConf_FeeBlock_1BYTE_RES4_LEN /* u16BlockSize */        
    },
    /* Reserved */
    {
        PfeeConf_FeeBlock_4BYTE_RES1, /* u16BlockNumber */
        PfeeConf_FeeBlock_4BYTE_RES1_LEN /* u16BlockSize */        
    },
    /* Reserved */
    {
        PfeeConf_FeeBlock_4BYTE_RES2, /* u16BlockNumber */
        PfeeConf_FeeBlock_4BYTE_RES2_LEN /* u16BlockSize */        
    }
};

const Pfee_ConfigType Pfee_Cfg =
{
    PFEE_NUMBER_OF_PARTITIONS,
    PFEE_NUMBER_OF_BLOCK,
    PFEE_ZERO,
    Pfee_PartitionCfg,
    Pfee_BlockConfig    
};

