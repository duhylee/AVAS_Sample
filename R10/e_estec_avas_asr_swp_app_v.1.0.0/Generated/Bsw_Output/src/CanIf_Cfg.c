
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
*                  Configuration\Definition\CDD_Router_ECU_Configuration_PDF_R44.arxml
*                  Configuration\Definition\ECUConfigurationParameters.arxml
*                  Configuration\Ecu\Ecud_CanIf.arxml           
*                  Configuration\Ecu\Ecud_CanNm.arxml           
*                  Configuration\Ecu\Ecud_CanSM.arxml           
*                  Configuration\Ecu\Ecud_CanTp.arxml           
*                  Configuration\Ecu\Ecud_CanTrcv.arxml         
*                  Configuration\Ecu\Ecud_CDD_Router.arxml      
*                  Configuration\Ecu\Ecud_EcuC.arxml            
*                  Configuration\Ecu\Ecud_EcuM.arxml            
*                  Configuration\Ecu\Ecud_PduR.arxml            
*                  Configuration\Ecu\Mcal\Ecud_Can.arxml        
*                  Configuration\System\Bswmd\Bswmd_Can.arxml   
*                  Configuration\System\Bswmd\Bswmd_CDD_Router.arxml
*                  Generated\Bsw_Output\bswmd\Bswmd_CanIf.arxml 
*                  Generated\Bsw_Output\bswmd\Bswmd_CanTp.arxml 
*                  Generated\Bsw_Output\bswmd\Bswmd_CanTrcv.arxml
*                  Static_Code\Modules\b_mcal_infineon_CYTxxx\b_mcal_Can_infineon_CYTxxx\autosar\Can.arxml
*                  Static_Code\Modules\CanIf_R44\generator\CanIf_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\CanNm_R44\generator\CanNm_ECU_Configuration_PDF.arxml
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
        0x001C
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
    /* RX-LIST-RANGE 0 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_0x736_FD_CAN_1_GST_VESS */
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
    /* RX-LIST-RANGE 1 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_0x7df_FD_CAN_1_GST_ALL */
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
    },
    /* RX-LIST-RANGE 2 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_0x1ff11500_FD_CAN_1_SOUND_TEST_00ms */
    {
        /* rxPduCanId */
        0x1FF11500uL,

        /* rxLowerCanId */
        0x00000000uL,

        /* rxUpperCanId */
        0xFFFFFFFFuL,

        /* ddRxPduId */
        0x0002,

        /* ddTargetId */
        0x000D,

        /* ulCanIfRxPduCanIdMask */
        0x1FFFFFFFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x01,

        /* Dlc */
        0x08,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x00,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x05
    },
    /* RX-LIST-RANGE 3 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_0x6fd_FD_CAN_1_TP_HU_VESS_Dev_Req */
    {
        /* rxPduCanId */
        0x000006FDuL,

        /* rxLowerCanId */
        0x00000000uL,

        /* rxUpperCanId */
        0xFFFFFFFFuL,

        /* ddRxPduId */
        0x0003,

        /* ddTargetId */
        0x000F,

        /* ulCanIfRxPduCanIdMask */
        0x000007FFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x01,

        /* Dlc */
        0x08,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x00,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x04
    },
    /* RX-LIST-RANGE 4 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_0x4d1_FD_CAN_1_CLU_05_00ms */
    {
        /* rxPduCanId */
        0x000004D1uL,

        /* rxLowerCanId */
        0x00000000uL,

        /* rxUpperCanId */
        0xFFFFFFFFuL,

        /* ddRxPduId */
        0x0004,

        /* ddTargetId */
        0x0001,

        /* ulCanIfRxPduCanIdMask */
        0x000007FFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x01,

        /* Dlc */
        0x08,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x00,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x04
    },
    /* RX-LIST-RANGE 5 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_0x4d0_FD_CAN_1_CLU_04_00ms */
    {
        /* rxPduCanId */
        0x000004D0uL,

        /* rxLowerCanId */
        0x00000000uL,

        /* rxUpperCanId */
        0xFFFFFFFFuL,

        /* ddRxPduId */
        0x0005,

        /* ddTargetId */
        0x000A,

        /* ulCanIfRxPduCanIdMask */
        0x000007FFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x01,

        /* Dlc */
        0x08,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x00,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x04
    },
    /* RX-LIST-RANGE 6 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_0x41c_FD_CAN_1_HU_CLU_02_1000ms */
    {
        /* rxPduCanId */
        0x0000041CuL,

        /* rxLowerCanId */
        0x00000000uL,

        /* rxUpperCanId */
        0xFFFFFFFFuL,

        /* ddRxPduId */
        0x0006,

        /* ddTargetId */
        0x000B,

        /* ulCanIfRxPduCanIdMask */
        0x000007FFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x01,

        /* Dlc */
        0x10,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x00,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x04
    },
    /* RX-LIST-RANGE 7 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_0x417_FD_CAN_1_GNSS_05_1000ms */
    {
        /* rxPduCanId */
        0x00000417uL,

        /* rxLowerCanId */
        0x00000000uL,

        /* rxUpperCanId */
        0xFFFFFFFFuL,

        /* ddRxPduId */
        0x0007,

        /* ddTargetId */
        0x000E,

        /* ulCanIfRxPduCanIdMask */
        0x000007FFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x01,

        /* Dlc */
        0x20,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x00,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x04
    },
    /* RX-LIST-RANGE 8 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_0x3d1_FD_CAN_1_BDC_FD_02_200ms */
    {
        /* rxPduCanId */
        0x000003D1uL,

        /* rxLowerCanId */
        0x00000000uL,

        /* rxUpperCanId */
        0xFFFFFFFFuL,

        /* ddRxPduId */
        0x0008,

        /* ddTargetId */
        0x0012,

        /* ulCanIfRxPduCanIdMask */
        0x000007FFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x01,

        /* Dlc */
        0x20,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x00,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x04
    },
    /* RX-LIST-RANGE 9 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_0x3ca_FD_CAN_1_CLU_19_1000ms */
    {
        /* rxPduCanId */
        0x000003CAuL,

        /* rxLowerCanId */
        0x00000000uL,

        /* rxUpperCanId */
        0xFFFFFFFFuL,

        /* ddRxPduId */
        0x0009,

        /* ddTargetId */
        0x0015,

        /* ulCanIfRxPduCanIdMask */
        0x000007FFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x01,

        /* Dlc */
        0x10,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x00,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x04
    },
    /* RX-LIST-RANGE 10 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_0x366_FD_CAN_1_HU_GW_03_200ms */
    {
        /* rxPduCanId */
        0x00000366uL,

        /* rxLowerCanId */
        0x00000000uL,

        /* rxUpperCanId */
        0xFFFFFFFFuL,

        /* ddRxPduId */
        0x000A,

        /* ddTargetId */
        0x000C,

        /* ulCanIfRxPduCanIdMask */
        0x000007FFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x01,

        /* Dlc */
        0x18,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x00,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x04
    },
    /* RX-LIST-RANGE 11 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_0x351_FD_CAN_1_IAU_FD_04_200ms */
    {
        /* rxPduCanId */
        0x00000351uL,

        /* rxLowerCanId */
        0x00000000uL,

        /* rxUpperCanId */
        0xFFFFFFFFuL,

        /* ddRxPduId */
        0x000B,

        /* ddTargetId */
        0x0010,

        /* ulCanIfRxPduCanIdMask */
        0x000007FFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x01,

        /* Dlc */
        0x20,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x00,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x04
    },
    /* RX-LIST-RANGE 12 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_0x325_FD_CAN_1_BMS_06_100ms */
    {
        /* rxPduCanId */
        0x00000325uL,

        /* rxLowerCanId */
        0x00000000uL,

        /* rxUpperCanId */
        0xFFFFFFFFuL,

        /* ddRxPduId */
        0x000C,

        /* ddTargetId */
        0x0009,

        /* ulCanIfRxPduCanIdMask */
        0x000007FFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x01,

        /* Dlc */
        0x20,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x00,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x04
    },
    /* RX-LIST-RANGE 13 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_0x31b_FD_CAN_1_V2LC_02_200ms */
    {
        /* rxPduCanId */
        0x0000031BuL,

        /* rxLowerCanId */
        0x00000000uL,

        /* rxUpperCanId */
        0xFFFFFFFFuL,

        /* ddRxPduId */
        0x000D,

        /* ddTargetId */
        0x0013,

        /* ulCanIfRxPduCanIdMask */
        0x000007FFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x01,

        /* Dlc */
        0x20,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x00,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x04
    },
    /* RX-LIST-RANGE 14 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_0x30a_FD_CAN_1_VCMS_02_100ms */
    {
        /* rxPduCanId */
        0x0000030AuL,

        /* rxLowerCanId */
        0x00000000uL,

        /* rxUpperCanId */
        0xFFFFFFFFuL,

        /* ddRxPduId */
        0x000E,

        /* ddTargetId */
        0x001A,

        /* ulCanIfRxPduCanIdMask */
        0x000007FFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x01,

        /* Dlc */
        0x20,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x00,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x04
    },
    /* RX-LIST-RANGE 15 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_0x2e9_FD_CAN_1_PDC_FD_15_300ms */
    {
        /* rxPduCanId */
        0x000002E9uL,

        /* rxLowerCanId */
        0x00000000uL,

        /* rxUpperCanId */
        0xFFFFFFFFuL,

        /* ddRxPduId */
        0x000F,

        /* ddTargetId */
        0x0005,

        /* ulCanIfRxPduCanIdMask */
        0x000007FFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x01,

        /* Dlc */
        0x20,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x00,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x04
    },
    /* RX-LIST-RANGE 16 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_0x2e5_FD_CAN_1_OBC_01_100ms */
    {
        /* rxPduCanId */
        0x000002E5uL,

        /* rxLowerCanId */
        0x00000000uL,

        /* rxUpperCanId */
        0xFFFFFFFFuL,

        /* ddRxPduId */
        0x0010,

        /* ddTargetId */
        0x0008,

        /* ulCanIfRxPduCanIdMask */
        0x000007FFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x01,

        /* Dlc */
        0x20,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x00,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x04
    },
    /* RX-LIST-RANGE 17 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_0x22a_FD_CAN_1_HCU_04_100ms */
    {
        /* rxPduCanId */
        0x0000022AuL,

        /* rxLowerCanId */
        0x00000000uL,

        /* rxUpperCanId */
        0xFFFFFFFFuL,

        /* ddRxPduId */
        0x0011,

        /* ddTargetId */
        0x0007,

        /* ulCanIfRxPduCanIdMask */
        0x000007FFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x01,

        /* Dlc */
        0x20,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x00,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x04
    },
    /* RX-LIST-RANGE 18 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_0x21b_FD_CAN_1_V2LC_01_100ms */
    {
        /* rxPduCanId */
        0x0000021BuL,

        /* rxLowerCanId */
        0x00000000uL,

        /* rxUpperCanId */
        0xFFFFFFFFuL,

        /* ddRxPduId */
        0x0012,

        /* ddTargetId */
        0x001B,

        /* ulCanIfRxPduCanIdMask */
        0x000007FFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x01,

        /* Dlc */
        0x20,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x00,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x04
    },
    /* RX-LIST-RANGE 19 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_0x114_FD_CAN_1_HU_USM_04_00ms */
    {
        /* rxPduCanId */
        0x00000114uL,

        /* rxLowerCanId */
        0x00000000uL,

        /* rxUpperCanId */
        0xFFFFFFFFuL,

        /* ddRxPduId */
        0x0013,

        /* ddTargetId */
        0x0006,

        /* ulCanIfRxPduCanIdMask */
        0x000007FFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x01,

        /* Dlc */
        0x20,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x00,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x04
    },
    /* RX-LIST-RANGE 20 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_0x112_FD_CAN_1_HU_USM_02_00ms */
    {
        /* rxPduCanId */
        0x00000112uL,

        /* rxLowerCanId */
        0x00000000uL,

        /* rxUpperCanId */
        0xFFFFFFFFuL,

        /* ddRxPduId */
        0x0014,

        /* ddTargetId */
        0x0004,

        /* ulCanIfRxPduCanIdMask */
        0x000007FFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x01,

        /* Dlc */
        0x20,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x00,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x04
    },
    /* RX-LIST-RANGE 21 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_0xfa_FD_CAN_1_HCU_03_10ms */
    {
        /* rxPduCanId */
        0x000000FAuL,

        /* rxLowerCanId */
        0x00000000uL,

        /* rxUpperCanId */
        0xFFFFFFFFuL,

        /* ddRxPduId */
        0x0015,

        /* ddTargetId */
        0x0016,

        /* ulCanIfRxPduCanIdMask */
        0x000007FFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x01,

        /* Dlc */
        0x20,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x00,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x04
    },
    /* RX-LIST-RANGE 22 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_0xba_FD_CAN_1_HCU_01_10ms */
    {
        /* rxPduCanId */
        0x000000BAuL,

        /* rxLowerCanId */
        0x00000000uL,

        /* rxUpperCanId */
        0xFFFFFFFFuL,

        /* ddRxPduId */
        0x0016,

        /* ddTargetId */
        0x0014,

        /* ulCanIfRxPduCanIdMask */
        0x000007FFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x01,

        /* Dlc */
        0x20,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x00,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x04
    },
    /* RX-LIST-RANGE 23 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_0xa0_FD_CAN_1_WHL_01_10ms */
    {
        /* rxPduCanId */
        0x000000A0uL,

        /* rxLowerCanId */
        0x00000000uL,

        /* rxUpperCanId */
        0xFFFFFFFFuL,

        /* ddRxPduId */
        0x0017,

        /* ddTargetId */
        0x0011,

        /* ulCanIfRxPduCanIdMask */
        0x000007FFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x01,

        /* Dlc */
        0x18,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x00,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x04
    },
    /* RX-LIST-RANGE 24 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_0x73_FD_CAN_1_HU_AMP_02_00ms */
    {
        /* rxPduCanId */
        0x00000073uL,

        /* rxLowerCanId */
        0x00000000uL,

        /* rxUpperCanId */
        0xFFFFFFFFuL,

        /* ddRxPduId */
        0x0018,

        /* ddTargetId */
        0x0017,

        /* ulCanIfRxPduCanIdMask */
        0x000007FFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x01,

        /* Dlc */
        0x20,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x00,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x04
    },
    /* RX-LIST-RANGE 25 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_0x70_FD_CAN_1_HTCU_05_10ms */
    {
        /* rxPduCanId */
        0x00000070uL,

        /* rxLowerCanId */
        0x00000000uL,

        /* rxUpperCanId */
        0xFFFFFFFFuL,

        /* ddRxPduId */
        0x0019,

        /* ddTargetId */
        0x0019,

        /* ulCanIfRxPduCanIdMask */
        0x000007FFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x01,

        /* Dlc */
        0x20,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x00,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x04
    },
    /* RX-LIST-RANGE 26 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_0x45_FD_CAN_1_HTCU_04_10ms */
    {
        /* rxPduCanId */
        0x00000045uL,

        /* rxLowerCanId */
        0x00000000uL,

        /* rxUpperCanId */
        0xFFFFFFFFuL,

        /* ddRxPduId */
        0x001A,

        /* ddTargetId */
        0x0003,

        /* ulCanIfRxPduCanIdMask */
        0x000007FFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x01,

        /* Dlc */
        0x18,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x00,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x04
    },
    /* RX-LIST-RANGE 27 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_0x40_FD_CAN_1_TCU_01_10ms */
    {
        /* rxPduCanId */
        0x00000040uL,

        /* rxLowerCanId */
        0x00000000uL,

        /* rxUpperCanId */
        0xFFFFFFFFuL,

        /* ddRxPduId */
        0x001B,

        /* ddTargetId */
        0x0002,

        /* ulCanIfRxPduCanIdMask */
        0x000007FFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x01,

        /* Dlc */
        0x20,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x00,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x04
    },
    /* RX-LIST-RANGE 28 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_0x35_FD_CAN_1_VCU_01_10ms */
    {
        /* rxPduCanId */
        0x00000035uL,

        /* rxLowerCanId */
        0x00000000uL,

        /* rxUpperCanId */
        0xFFFFFFFFuL,

        /* ddRxPduId */
        0x001C,

        /* ddTargetId */
        0x0018,

        /* ulCanIfRxPduCanIdMask */
        0x000007FFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x01,

        /* Dlc */
        0x20,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x00,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x04
    },
    /* RX-LIST-RANGE 29 - CanIfRxPduCfg_IN_AVAS_FD_CAN_1_CANNM_MESSAGE */
    {
        /* rxPduCanId */
        0x17FC00E7uL,

        /* rxLowerCanId */
        0x17FC0000uL,

        /* rxUpperCanId */
        0x17FC00FEuL,

        /* ddRxPduId */
        0x001D,

        /* ddTargetId */
        0x0000,

        /* ulCanIfRxPduCanIdMask */
        0x1FFFFFFFuL,

        /* ucMetaDataItemType */
        CANIF_INVALID_METADATA_TYPE,

        /* DataLengthCheck */
        0x01,

        /* Dlc */
        0x20,

        /* ucCallbackIndex */
        0xFF,

        /* ucRxUserOrNotifSts */
        0x02,

        /* ucControllerId */
        0x00,

        /* ucRxPduCanIdType */
        0x05
    }
};

#define CANIF_STOP_SEC_CONFIG_DATA_PREBUILD_UNSPECIFIED
#include "MemMap.h"

#define CANIF_START_SEC_CONFIG_DATA_PREBUILD_UNSPECIFIED
#include "MemMap.h"
/* Structure for HRH */
CONST(CanIf_HrhType, CANIF_CONST) CanIf_Hrh[] =
{
    /* HRH 0 - CanIfHrhCfg_IN_0x716_0x7ff_AVAS_FD_CAN_1 */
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
        0x02,

        /* ucFilterMethod */
        0x00
    },
    /* HRH 1 - CanIfHrhCfg_IN_AVAS_FD_CAN_1_0x1ff11500_FD_CAN_1_SOUND_TEST_00ms */
    {
        /* ddRxLpduIndex */
        0x0002,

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
        0x04
    },
    /* HRH 2 - CanIfHrhCfg_IN_AVAS_FD_CAN_1_0x6fd_FD_CAN_1_TP_HU_VESS_Dev_Req */
    {
        /* ddRxLpduIndex */
        0x0003,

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
        0x03
    },
    /* HRH 3 - CanIfHrhCfg_IN_AVAS_FD_CAN_1_0x4d1_FD_CAN_1_CLU_05_00ms */
    {
        /* ddRxLpduIndex */
        0x0004,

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
        0x03
    },
    /* HRH 4 - CanIfHrhCfg_IN_AVAS_FD_CAN_1_0x4d0_FD_CAN_1_CLU_04_00ms */
    {
        /* ddRxLpduIndex */
        0x0005,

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
        0x03
    },
    /* HRH 5 - CanIfHrhCfg_IN_AVAS_FD_CAN_1_0x41c_FD_CAN_1_HU_CLU_02_1000ms */
    {
        /* ddRxLpduIndex */
        0x0006,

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
        0x03
    },
    /* HRH 6 - CanIfHrhCfg_IN_AVAS_FD_CAN_1_0x417_FD_CAN_1_GNSS_05_1000ms */
    {
        /* ddRxLpduIndex */
        0x0007,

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
        0x03
    },
    /* HRH 7 - CanIfHrhCfg_IN_AVAS_FD_CAN_1_0x3d1_FD_CAN_1_BDC_FD_02_200ms */
    {
        /* ddRxLpduIndex */
        0x0008,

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
        0x03
    },
    /* HRH 8 - CanIfHrhCfg_IN_AVAS_FD_CAN_1_0x3ca_FD_CAN_1_CLU_19_1000ms */
    {
        /* ddRxLpduIndex */
        0x0009,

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
        0x03
    },
    /* HRH 9 - CanIfHrhCfg_IN_AVAS_FD_CAN_1_0x366_FD_CAN_1_HU_GW_03_200ms */
    {
        /* ddRxLpduIndex */
        0x000A,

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
        0x03
    },
    /* HRH 10 - CanIfHrhCfg_IN_AVAS_FD_CAN_1_0x351_FD_CAN_1_IAU_FD_04_200ms */
    {
        /* ddRxLpduIndex */
        0x000B,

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
        0x03
    },
    /* HRH 11 - CanIfHrhCfg_IN_AVAS_FD_CAN_1_0x325_FD_CAN_1_BMS_06_100ms */
    {
        /* ddRxLpduIndex */
        0x000C,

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
        0x03
    },
    /* HRH 12 - CanIfHrhCfg_IN_AVAS_FD_CAN_1_0x31b_FD_CAN_1_V2LC_02_200ms */
    {
        /* ddRxLpduIndex */
        0x000D,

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
        0x03
    },
    /* HRH 13 - CanIfHrhCfg_IN_AVAS_FD_CAN_1_0x30a_FD_CAN_1_VCMS_02_100ms */
    {
        /* ddRxLpduIndex */
        0x000E,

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
        0x03
    },
    /* HRH 14 - CanIfHrhCfg_IN_AVAS_FD_CAN_1_0x2e9_FD_CAN_1_PDC_FD_15_300ms */
    {
        /* ddRxLpduIndex */
        0x000F,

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
        0x03
    },
    /* HRH 15 - CanIfHrhCfg_IN_AVAS_FD_CAN_1_0x2e5_FD_CAN_1_OBC_01_100ms */
    {
        /* ddRxLpduIndex */
        0x0010,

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
        0x03
    },
    /* HRH 16 - CanIfHrhCfg_IN_AVAS_FD_CAN_1_0x22a_FD_CAN_1_HCU_04_100ms */
    {
        /* ddRxLpduIndex */
        0x0011,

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
        0x03
    },
    /* HRH 17 - CanIfHrhCfg_IN_AVAS_FD_CAN_1_0x21b_FD_CAN_1_V2LC_01_100ms */
    {
        /* ddRxLpduIndex */
        0x0012,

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
        0x03
    },
    /* HRH 18 - CanIfHrhCfg_IN_AVAS_FD_CAN_1_0x114_FD_CAN_1_HU_USM_04_00ms */
    {
        /* ddRxLpduIndex */
        0x0013,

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
        0x03
    },
    /* HRH 19 - CanIfHrhCfg_IN_AVAS_FD_CAN_1_0x112_FD_CAN_1_HU_USM_02_00ms */
    {
        /* ddRxLpduIndex */
        0x0014,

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
        0x03
    },
    /* HRH 20 - CanIfHrhCfg_IN_AVAS_FD_CAN_1_0xfa_FD_CAN_1_HCU_03_10ms */
    {
        /* ddRxLpduIndex */
        0x0015,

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
        0x03
    },
    /* HRH 21 - CanIfHrhCfg_IN_AVAS_FD_CAN_1_0xba_FD_CAN_1_HCU_01_10ms */
    {
        /* ddRxLpduIndex */
        0x0016,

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
        0x03
    },
    /* HRH 22 - CanIfHrhCfg_IN_AVAS_FD_CAN_1_0xa0_FD_CAN_1_WHL_01_10ms */
    {
        /* ddRxLpduIndex */
        0x0017,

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
        0x03
    },
    /* HRH 23 - CanIfHrhCfg_IN_AVAS_FD_CAN_1_0x73_FD_CAN_1_HU_AMP_02_00ms */
    {
        /* ddRxLpduIndex */
        0x0018,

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
        0x03
    },
    /* HRH 24 - CanIfHrhCfg_IN_AVAS_FD_CAN_1_0x70_FD_CAN_1_HTCU_05_10ms */
    {
        /* ddRxLpduIndex */
        0x0019,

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
        0x03
    },
    /* HRH 25 - CanIfHrhCfg_IN_AVAS_FD_CAN_1_0x45_FD_CAN_1_HTCU_04_10ms */
    {
        /* ddRxLpduIndex */
        0x001A,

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
        0x03
    },
    /* HRH 26 - CanIfHrhCfg_IN_AVAS_FD_CAN_1_0x40_FD_CAN_1_TCU_01_10ms */
    {
        /* ddRxLpduIndex */
        0x001B,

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
        0x03
    },
    /* HRH 27 - CanIfHrhCfg_IN_AVAS_FD_CAN_1_0x35_FD_CAN_1_VCU_01_10ms */
    {
        /* ddRxLpduIndex */
        0x001C,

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
        0x03
    },
    /* HRH 28 - CanIfHrhCfg_IN_0x17fc0000_0x17fc00ff_AVAS_FD_CAN_1 */
    {
        /* ddRxLpduIndex */
        0x001D,

        /* hrhsoftwarefilter */
        CANIF_TRUE,

        /* NoOfHrhRange */
        0x01,

        /* hrhcanidlower */
        0x17FC0000uL,

        /* hrhcanidupper */
        0x17FC00FEuL,

        /* hrhRangeMask */
        0x00000000uL,

        /* hrhRangeBaseId */
        0x00000000uL,

        /* ddNoOfRxLpdusList */
        0x01,

        /* ucFilterMethod */
        0x01
    }
};

#define CANIF_STOP_SEC_CONFIG_DATA_PREBUILD_UNSPECIFIED
#include "MemMap.h"

#define CANIF_START_SEC_CONFIG_DATA_PREBUILD_16
#include "MemMap.h"
/* Structure for HRH Map array */
CONST(uint16, CANIF_CONST) CanIf_HrhMapArray[] =
{
    0x0001,

    0x0002,

    0x0003,

    0x0004,

    0x0005,

    0x0006,

    0x0007,

    0x0008,

    0x0009,

    0x000A,

    0x000B,

    0x000C,

    0x000D,

    0x000E,

    0x000F,

    0x0010,

    0x0011,

    0x0012,

    0x0013,

    0x0014,

    0x0015,

    0x0016,

    0x0017,

    0x0018,

    0x0019,

    0x001A,

    0x001B,

    0x0000,

    0x001C
};
                    
#define CANIF_STOP_SEC_CONFIG_DATA_PREBUILD_16
#include "MemMap.h"

#define CANIF_START_SEC_CONFIG_DATA_PREBUILD_16
#include "MemMap.h"
/* Structure for Basic TxPdu Index Map array */
CONST(uint16, CANIF_CONST) CanIf_TxBasicPduIndexMapping[] =
{
    CANIF_INVALID,

    CANIF_INVALID,

    CANIF_INVALID,

    CANIF_INVALID,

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
    /* TX LPDU 0 - CanIfTxPduCfg_OUT_AVAS_FD_CAN_1_0x390_FD_CAN_1_VESS_02_200ms */
    {
        /* ddCanId */
        0x40000390UL,

        /* ddHthIdorBufferId */
        0x1D,

        /* ddTxConfirmPduId */
        0x0002,

        /* ddTxPduId */
        0x0000,

        /* ucCallbackIndex */
        0xFF,

        /* ucTxCbkUser */
        0x00,

        /* ucHTHTypeOrTXPN */
        0x11,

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
    },
    /* TX LPDU 1 - CanIfTxPduCfg_OUT_AVAS_FD_CAN_1_0x430_FD_CAN_1_VESS_01_1000ms */
    {
        /* ddCanId */
        0x40000430UL,

        /* ddHthIdorBufferId */
        0x1E,

        /* ddTxConfirmPduId */
        0x0003,

        /* ddTxPduId */
        0x0001,

        /* ucCallbackIndex */
        0xFF,

        /* ucTxCbkUser */
        0x00,

        /* ucHTHTypeOrTXPN */
        0x11,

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
    },
    /* TX LPDU 2 - CanIfTxPduCfg_OUT_AVAS_FD_CAN_1_0x6fc_FD_CAN_1_TP_VESS_HU_Dev_Res */
    {
        /* ddCanId */
        0x400006FCUL,

        /* ddHthIdorBufferId */
        0x1F,

        /* ddTxConfirmPduId */
        0x0001,

        /* ddTxPduId */
        0x0002,

        /* ucCallbackIndex */
        0xFF,

        /* ucTxCbkUser */
        0x00,

        /* ucHTHTypeOrTXPN */
        0x11,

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
    },
    /* TX LPDU 3 - CanIfTxPduCfg_OUT_AVAS_FD_CAN_1_0x73e_FD_CAN_1_VESS_GST */
    {
        /* ddCanId */
        0x4000073EUL,

        /* ddHthIdorBufferId */
        0x20,

        /* ddTxConfirmPduId */
        0x0000,

        /* ddTxPduId */
        0x0003,

        /* ucCallbackIndex */
        0xFF,

        /* ucTxCbkUser */
        0x01,

        /* ucHTHTypeOrTXPN */
        0x11,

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
    },
    /* TX LPDU 4 - CanIfTxPduCfg_OUT_AVAS_FD_CAN_1_0x17fc00e5_FD_CAN_1_NM_VESS_FD */
    {
        /* ddCanId */
        0xD7FC00E5UL,

        /* ddHthIdorBufferId */
        0x21,

        /* ddTxConfirmPduId */
        0x0000,

        /* ddTxPduId */
        0x0004,

        /* ucCallbackIndex */
        0xFF,

        /* ucTxCbkUser */
        0x02,

        /* ucHTHTypeOrTXPN */
        0x11,

        /* ucCanIdType */
        0x03,

        /* TriggerTransmit */
        0x00,

        /* Truncation */
        0x01,

        /* ddCanIdMask */
        0x1FFFFFFFuL,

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
        0x05,

        /* blPartialNWEnabled */
        CANIF_TRUE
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
