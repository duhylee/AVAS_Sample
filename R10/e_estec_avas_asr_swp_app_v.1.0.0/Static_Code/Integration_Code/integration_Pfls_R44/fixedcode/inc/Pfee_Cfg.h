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
**  SRC-MODULE: Pfee_Cfg.h                                                     **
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

#ifndef PFEE_CFG_H
#define PFEE_CFG_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Pfee_Types.h"
#include "Pfee_SharedType.h"

#if (PFEE_PFLS_CFG_SUPPORT == STD_ON)
    #include "Mem_76_Pfls_Cfg.h"    
#endif
/*******************************************************************************
**                      Version Information                                   **
*******************************************************************************/
#define PFEE_SW_MAJOR_VERSION_CFG             1
#define PFEE_SW_MINOR_VERSION_CFG             0
#define PFEE_SW_PATCH_VERSION_CFG             0

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/
#if(PFEE_MEM_76_PFLS_INTERFACE == STD_ON)
    #if (PFEE_PFLS_CFG_SUPPORT == STD_ON)
        #define FLS_INSTANCE_ID_FOR_PFEE    MEM_76_PFLS_ATTEMPT_COUNTER_BLOCK_FOR_FBL
    #else                
        #define FLS_INSTANCE_ID_FOR_PFEE    1U  /* User Configuration */
    #endif
#endif  

#if (PFEE_PFLS_CFG_SUPPORT == STD_ON)
    #define PFEE_NUMBER_OF_PARTITIONS   2U
#else
    #define PFEE_NUMBER_OF_PARTITIONS   2U
#endif

#define PFEE_NUMBER_OF_BLOCK        11U
#define PFEE_BLOCK_DATA_SIZE        100U

#if (PFEE_NUMBER_OF_PARTITIONS == PFEE_ZERO)
    #error PFEE_NUMBER_OF_PARTITIONS is 0
#endif
#if (PFEE_NUMBER_OF_BLOCK == PFEE_ZERO)
    #error PFEE_NUMBER_OF_BLOCK is 0
#endif
#if (PFEE_BLOCK_DATA_SIZE == PFEE_ZERO)
    #error PFEE_BLOCK_DATA_SIZE is 0
#endif

/* Symbolic names of configured Pfee blocks */
#define PfeeConf_FeeBlock_ATT_CNT       (0U)
#define PfeeConf_FeeBlock_2BYTE_RES1    (1U)
#define PfeeConf_FeeBlock_2BYTE_RES2    (2U)
#define PfeeConf_FeeBlock_2BYTE_RES3    (3U)
#define PfeeConf_FeeBlock_2BYTE_RES4    (4U)
#define PfeeConf_FeeBlock_1BYTE_RES1    (5U)
#define PfeeConf_FeeBlock_1BYTE_RES2    (6U)
#define PfeeConf_FeeBlock_1BYTE_RES3    (7U)
#define PfeeConf_FeeBlock_1BYTE_RES4    (8U)
#define PfeeConf_FeeBlock_4BYTE_RES1    (9U)
#define PfeeConf_FeeBlock_4BYTE_RES2    (10U)


#define PfeeConf_FeeBlock_ATT_CNT_LEN   	SHARED_PFEE_LENGTH
#define PfeeConf_FeeBlock_2BYTE_RES1_LEN	(2U)
#define PfeeConf_FeeBlock_2BYTE_RES2_LEN	(2U)
#define PfeeConf_FeeBlock_2BYTE_RES3_LEN	(2U)
#define PfeeConf_FeeBlock_2BYTE_RES4_LEN	(2U)
#define PfeeConf_FeeBlock_1BYTE_RES1_LEN	(1U)
#define PfeeConf_FeeBlock_1BYTE_RES2_LEN	(1U)
#define PfeeConf_FeeBlock_1BYTE_RES3_LEN	(1U)
#define PfeeConf_FeeBlock_1BYTE_RES4_LEN	(1U)
#define PfeeConf_FeeBlock_4BYTE_RES1_LEN	(4U)
#define PfeeConf_FeeBlock_4BYTE_RES2_LEN	(4U)


#if (PFEE_BLOCK_DATA_SIZE != \
     (PfeeConf_FeeBlock_ATT_CNT_LEN    + \
    PfeeConf_FeeBlock_2BYTE_RES1_LEN + \
    PfeeConf_FeeBlock_2BYTE_RES2_LEN + \
    PfeeConf_FeeBlock_2BYTE_RES3_LEN + \
    PfeeConf_FeeBlock_2BYTE_RES4_LEN + \
    PfeeConf_FeeBlock_1BYTE_RES1_LEN + \
    PfeeConf_FeeBlock_1BYTE_RES2_LEN + \
    PfeeConf_FeeBlock_1BYTE_RES3_LEN + \
    PfeeConf_FeeBlock_1BYTE_RES4_LEN + \
    PfeeConf_FeeBlock_4BYTE_RES1_LEN + \
    PfeeConf_FeeBlock_4BYTE_RES2_LEN))
    #error Sum of Blocks Data Length should be equal to PFEE_BLOCK_DATA_SIZE.
#endif

/* Configuration of Partition set */
#if (PFEE_PFLS_CFG_SUPPORT == STD_ON)
    extern Pfee_PartitionCfgType Pfee_PartitionCfg[PFEE_NUMBER_OF_PARTITIONS];
#else
    extern const Pfee_PartitionCfgType Pfee_PartitionCfg[PFEE_NUMBER_OF_PARTITIONS];
#endif
/* Configuration of Pfee blocks */
extern const Pfee_BlockCfgType Pfee_BlockConfig[PFEE_NUMBER_OF_BLOCK];

/* Configuration of Pfee Config */
extern const Pfee_ConfigType Pfee_Cfg;


/*******************************************************************************
**                      Function Prototypes                                   **
*******************************************************************************/
#if (PFEE_NOTIFICATION_SUPPORT == STD_ON)
    extern void Pfee_UpperJobEndNotification(void);
    extern void Pfee_UpperJobErrorNotification(void);

    #define PFEE_NVM_JOB_END_NOTIFICATION              Pfee_UpperJobEndNotification();
    #define PFEE_NVM_JOB_ERROR_NOTIFICATION            Pfee_UpperJobErrorNotification();
#else
    #define PFEE_NVM_JOB_END_NOTIFICATION
    #define PFEE_NVM_JOB_ERROR_NOTIFICATION
#endif

#endif /* PFEE_CFG_H */

