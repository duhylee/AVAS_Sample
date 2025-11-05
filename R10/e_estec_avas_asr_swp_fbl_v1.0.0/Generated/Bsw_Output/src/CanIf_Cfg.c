
/*******************************************************************************
**                                                                            **
**  (C) 2021 HYUNDAI AUTOEVER Co., Ltd.                                       **
**  Confidential Proprietary Information. Distribution Limited.               **
**  This source code is permitted to be used only in projects contracted      **
**  with Hyundai Autoever, and any other use is prohibited.                   **
**  If you use it for other purposes or change the source code,               **
**  you may take legal responsibility.                                        **
**  In this case, There is no warranty and technical support.                 **
**                                                                            **
**  Generate On : The time-stamp is removed                                   **
**                                                                            **
**  SRC-MODULE:           CanIf_Cfg.c                                         **
**                                                                            **
**  PRODUCT   :           AUTOSAR CAN Interface Module                        **
**                                                                            **
**  PURPOSE   :           This file contain function body for generic public  **
**                        API's.                                              **
**                                                                            **
**  HARDWARE DEPENDANT [Yes/No]: No                                           **
**                                                                            **
**  AUTOSAR RELEASE:  4.4.0                                                   **
********************************************************************************

********************************************************************************
**                      Generation Tool Information                           **
********************************************************************************
**  Framework version : 1.2.6.2                                               **
**                                                                            **
**  Module version : 2.0.0.0                                                  **
**                                                                            **
**  Change History: Refer log file (use -l option to generate log file)       **
**                                                                            ** 
********************************************************************************
**                      File Generation Information                           **
*******************************************************************************/
/*
* INPUT FILE:      Configuration\Definition\CanTrcv_ECU_Configuration_PDF.arxml
*                  Configuration\Definition\ECUConfigurationParameters.arxml
*                  Configuration\Ecu\Ecud_CanIf.arxml           
*                  Configuration\Ecu\Ecud_CanSM.arxml           
*                  Configuration\Ecu\Ecud_CanTp.arxml           
*                  Configuration\Ecu\Ecud_CanTrcv.arxml         
*                  Configuration\Ecu\Ecud_EcuC.arxml            
*                  Configuration\Ecu\Ecud_EcuM.arxml            
*                  Configuration\Ecu\Ecud_PduR.arxml            
*                  Configuration\Ecu\Mcal\Ecud_Can.arxml        
*                  Configuration\System\Bswmd\Bswmd_Can.arxml   
*                  Generated\Bsw_Output\bswmd\Bswmd_CanIf.arxml 
*                  Generated\Bsw_Output\bswmd\Bswmd_CanTp.arxml 
*                  Generated\Bsw_Output\bswmd\Bswmd_CanTrcv.arxml
*                  Static_Code\Modules\b_mcal_infineon_CYTxxx\b_mcal_Can_infineon_CYTxxx\autosar\Can.arxml
*                  Static_Code\Modules\CanIf_R44\generator\CanIf_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\CanSM_R44\generator\CanSM_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\CanTp_R44\generator\CanTp_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\EcuM_R44\generator\EcuM_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\PduR_R44\generator\PduR_ECU_Configuration_PDF.arxml
* GENERATED ON: The time-stamp is removed
*/


/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "CanIf_PCTypes.h"
#include "CanIf_Ram.h"

/*******************************************************************************
**                      Version Information                                   **
*******************************************************************************/
/* AUTOSAR SPECIFICATION VERSION INFORMATION */
#define    CANIF_CFG_C_AR_RELEASE_MAJOR_VERSION          0x04u
#define    CANIF_CFG_C_AR_RELEASE_MINOR_VERSION          0x04u
#define    CANIF_CFG_C_AR_RELEASE_REVISION_VERSION       0x00u
#define    CANIF_CFG_C_SW_MAJOR_VERSION                  0x02u
#define    CANIF_CFG_C_SW_MINOR_VERSION                  0x00u
#define    CANIF_CFG_C_SW_PATCH_VERSION                  0x00u

/*******************************************************************************
**                      Version Check                                         **
*******************************************************************************/
#if (CANIF_PCTYPES_AR_RELEASE_MAJOR_VERSION != CANIF_CFG_C_AR_RELEASE_MAJOR_VERSION)
   #error "CanIf_Cfg.c : Mismatch in Specification Major Version"
#endif
#if (CANIF_PCTYPES_AR_RELEASE_MINOR_VERSION != CANIF_CFG_C_AR_RELEASE_MINOR_VERSION)
   #error "CanIf_Cfg.c : Mismatch in Specification Minor Version"
#endif
#if (CANIF_PCTYPES_AR_RELEASE_REVISION_VERSION != CANIF_CFG_C_AR_RELEASE_REVISION_VERSION)
   #error "CanIf_Cfg.c : Mismatch in Specification Revision Version"
#endif
#if (CANIF_PCTYPES_SW_MAJOR_VERSION != CANIF_CFG_C_SW_MAJOR_VERSION)
   #error "CanIf_Cfg.c : Mismatch in Software Major Version"
#endif
#if (CANIF_PCTYPES_SW_MINOR_VERSION != CANIF_CFG_C_SW_MINOR_VERSION)
   #error "CanIf_Cfg.c : Mismatch in Software Minor Version"
#endif


/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/

/*******************************************************************************
**                      Initialization Structure                              **
*******************************************************************************/
/* Structure for CAN Driver */
/* CONST(CanIf_CanDriverType, CANIF_CONST)CanIf_CanDriver[]; */

/* Structure for Transciever */
/* CONST(CanIf_TransceiverConfigType, CANIF_CONST)CanIf_CanTrcv[]; */

/* Function pointer to CanTrcv Driver */
/* CONST(CanIf_CanTrcvDriverType, CANIF_CONST)CanIf_CanTrcvDriver[]; */

#define CANIF_START_SEC_CONFIG_DATA_PREBUILD_UNSPECIFIED
#include "MemMap.h"
/* Structure for HRH Init */
CONST(CanIf_HrhInitType, CANIF_CONST)CanIf_HrhInit[] =
{
    /* HRH_INIT 0 - CanGeneral_CanIfCtrlDrvCfg0 */
    {
        /* usMaxHrhId */
        0x0001
    }
};

#define CANIF_STOP_SEC_CONFIG_DATA_PREBUILD_UNSPECIFIED
#include "MemMap.h"

/*  Structure for Rx callback user  */
/* CONST(CanIf_RxCbkUserType, CANIF_CONST)CanIf_RxCbkUser[]; */

#define CANIF_START_SEC_CONFIG_DATA_PREBUILD_UNSPECIFIED
#include "MemMap.h"
/* Structure for Rx L-PDU(Range Or List) */
CONST(CanIf_RxLpduType, CANIF_VAR) CanIf_RxLpdu[] =
{
    /* RX-LIST-RANGE 0 - CanIfRxPduCfg_IN_FBL_FD_CAN_1_0x736_FD_CAN_1_GST_VESS */
    {
        /* rxPduCanId */
        0x00000736uL,

        /* rxLowerCanId */
        0x00000000uL,

        /* rxUpperCanId */
        0xFFFFFFFFuL,

        /* ddRxPduId */
        0x0000,

        /* ddTargetId */
        0x0000,

        /* ulCanIfRxPduCanIdMask */
        0x000007FFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x00,

        /* Dlc */
        0x00,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x01,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x04
    },
    /* RX-LIST-RANGE 1 - CanIfRxPduCfg_IN_FBL_FD_CAN_1_0x7df_FD_CAN_1_GST_ALL */
    {
        /* rxPduCanId */
        0x000007DFuL,

        /* rxLowerCanId */
        0x00000000uL,

        /* rxUpperCanId */
        0xFFFFFFFFuL,

        /* ddRxPduId */
        0x0001,

        /* ddTargetId */
        0x0001,

        /* ulCanIfRxPduCanIdMask */
        0x000007FFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x00,

        /* Dlc */
        0x00,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x01,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x04
    }
};

#define CANIF_STOP_SEC_CONFIG_DATA_PREBUILD_UNSPECIFIED
#include "MemMap.h"

#define CANIF_START_SEC_CONFIG_DATA_PREBUILD_UNSPECIFIED
#include "MemMap.h"
/* Structure for HRH */
CONST(CanIf_HrhType, CANIF_CONST) CanIf_Hrh[] =
{
    /* HRH 0 - CanIfHrhCfg_IN_0x736_0x736_FBL_FD_CAN_1 */
    {
        /* ddRxLpduIndex */
        0x0000,

        /* hrhsoftwarefilter */
        CANIF_TRUE,

        /* NoOfHrhRange */
        0x00,

        /* hrhcanidlower */
        0x00000000uL,

        /* hrhcanidupper */
        0x00000000uL,

        /* hrhRangeMask */
        0x00000000uL,

        /* hrhRangeBaseId */
        0x00000000uL,

        /* ddNoOfRxLpdusList */
        0x01,

        /* ucFilterMethod */
        0x00
    },
    /* HRH 1 - CanIfHrhCfg_IN_0x7df_0x7df_FBL_FD_CAN_1 */
    {
        /* ddRxLpduIndex */
        0x0001,

        /* hrhsoftwarefilter */
        CANIF_TRUE,

        /* NoOfHrhRange */
        0x00,

        /* hrhcanidlower */
        0x00000000uL,

        /* hrhcanidupper */
        0x00000000uL,

        /* hrhRangeMask */
        0x00000000uL,

        /* hrhRangeBaseId */
        0x00000000uL,

        /* ddNoOfRxLpdusList */
        0x01,

        /* ucFilterMethod */
        0x00
    }
};

#define CANIF_STOP_SEC_CONFIG_DATA_PREBUILD_UNSPECIFIED
#include "MemMap.h"

#define CANIF_START_SEC_CONFIG_DATA_PREBUILD_16
#include "MemMap.h"
/* Structure for HRH Map array */
CONST(uint16, CANIF_CONST) CanIf_HrhMapArray[] =
{
    0x0000,

    0x0001
};
                    
#define CANIF_STOP_SEC_CONFIG_DATA_PREBUILD_16
#include "MemMap.h"

#define CANIF_START_SEC_CONFIG_DATA_PREBUILD_16
#include "MemMap.h"
/* Structure for Basic TxPdu Index Map array */
CONST(uint16, CANIF_CONST) CanIf_TxBasicPduIndexMapping[] =
{
    CANIF_INVALID
};
                    
#define CANIF_STOP_SEC_CONFIG_DATA_PREBUILD_16
#include "MemMap.h"

/* Structure for Tx Buffer */
/* CONST(CanIf_TxBufferType, CANIF_CONST) CanIf_TxBuffer[]; */

/* Structure for Tx callback user */
/* CONST(CanIf_TxCbkUserType, CANIF_CONST)CanIf_TxCbkUser[]; */

#define CANIF_START_SEC_CONFIG_DATA_PREBUILD_UNSPECIFIED
#include "MemMap.h"
/* Structure for Transmit L-PDU */
CONST(CanIf_TxLpduType, CANIF_CONST)CanIf_TxLpdu[] =
{
    /* TX LPDU 0 - CanIfTxPduCfg_OUT_FBL_FD_CAN_1_0x73e_FD_CAN_1_VESS_GST */
    {
        /* ddCanId */
        0x4000073EUL,

        /* ddHthIdorBufferId */
        0x02,

        /* ddTxConfirmPduId */
        0x0000,

        /* ddTxPduId */
        0x0000,

        /* ucCallbackIndex */
        0xFF,

        /* ucTxCbkUser */
        0x01,

        /* ucHTHTypeOrTXPN */
        0x01,

        /* ucCanIdType */
        0x01,

        /* TriggerTransmit */
        0x00,

        /* Truncation */
        0x01,

        /* ddCanIdMask */
        0x000007FFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE
    }
};

#define CANIF_STOP_SEC_CONFIG_DATA_PREBUILD_UNSPECIFIED
#include "MemMap.h"

#define CANIF_START_SEC_CONFIG_DATA_PREBUILD_UNSPECIFIED
#include "MemMap.h"
/* Structure for Controller */
CONST(CanIf_ControllerConfigType, CANIF_CONST)CanIf_ControllerConfig[] =
{
    /* CONTROLLER 0 - CanIf_0 */
    {
        /* *pTxLpdu */
        &CanIf_TxLpdu[0],

        /* ddNoOfTxPdu */
        0x01
    }
};

#define CANIF_STOP_SEC_CONFIG_DATA_PREBUILD_UNSPECIFIED
#include "MemMap.h"

/* Structure for TxPduInfoPtr */
/* VAR(PduInfoType, CANIF_VAR)CanIf_TxPduInfoPtr[]; */

/* Structure for Tx Pdu To Queue Mapping */
/* VAR(CanIf_TxPduIdType, CANIF_VAR) CanIf_TxPduToQueueMapping[]; */

/* Structure for wakeup source information */
/* CONST(CanIf_WakeupSourceInfoType, CANIF_CONST)CanIf_WakeupSource[CANIF_NO_OF_WAKEUP_SOURCES]; */


/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
