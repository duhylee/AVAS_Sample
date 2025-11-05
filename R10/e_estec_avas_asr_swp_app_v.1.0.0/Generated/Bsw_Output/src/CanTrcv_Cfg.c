
/*******************************************************************************
**                                                                            **
**  (C) 2021 HYUNDAI AUTOEVER Co., Ltd.                                       **
**                                                                            **
**  Confidential Proprietary Information. Distribution Limited.               **
**  This source code is permitted to be used only in projects contracted      **
**  with Hyundai Autoever, and any other use is prohibited.                   **
**  If you use it for other purposes or change the source code,               **
**  you may take legal responsibility.                                        **
**  In this case, There is no warranty and technical support.                 **
**                                                                            **
**  SRC-MODULE:           CanTrcv_Cfg.c                                       **
**                                                                            **
**  PRODUCT   :           AUTOSAR CAN Tranceiver Module                       **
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
**  Module version :    2.0.0.0                                               **
**                                                                            **
**  Change History: Refer log file (use -l option to generate log file)       **
**                                                                            **
********************************************************************************
**                      File Generation Information                           **
*******************************************************************************/
/*
* INPUT FILE:      Configuration\Definition\CanTrcv_ECU_Configuration_PDF.arxml
*                  Configuration\Ecu\Ecud_CanIf.arxml           
*                  Configuration\Ecu\Ecud_CanSM.arxml           
*                  Configuration\Ecu\Ecud_CanTrcv.arxml         
*                  Configuration\Ecu\Ecud_EcuM.arxml            
*                  Configuration\Ecu\Mcal\Ecud_Can.arxml        
*                  Configuration\Ecu\Mcal\Ecud_Dio.arxml        
*                  Configuration\Ecu\Mcal\Ecud_Spi.arxml        
*                  Configuration\System\Bswmd\Bswmd_Dio.arxml   
*                  Configuration\System\Bswmd\Bswmd_Spi.arxml   
*                  Configuration\System\DataTypes\AUTOSAR_DataTypes.arxml
*                  Configuration\System\DataTypes\CanStack_DataTypes.arxml
*                  Generated\Bsw_Output\bswmd\Bswmd_CanTrcv.arxml
*                  Static_Code\Modules\b_mcal_infineon_CYTxxx\b_mcal_Dio_infineon_CYTxxx\autosar\Dio.arxml
*                  Static_Code\Modules\b_mcal_infineon_CYTxxx\b_mcal_Spi_infineon_CYTxxx\autosar\Spi.arxml
*                  Static_Code\Modules\EcuM_R44\generator\EcuM_ECU_Configuration_PDF.arxml
* GENERATED ON: The time-stamp is removed
*/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "CanTrcv_IntTypes.h"
#include "CanTrcv_Globals.h"
#include "Spi.h"
#include "EcuM.h"


/*******************************************************************************
**                      Version Information                                   **
*******************************************************************************/

/*******************************************************************************
**                      Version Check                                         **
*******************************************************************************/

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
#define CANTRCV_START_SEC_CONFIG_DATA_PREBUILD_UNSPECIFIED
#include "MemMap.h"
/* Frame Mask configuration structure */
/* polyspace +2 VARIABLE:* [Justified:Low] "Static variable CanTrcv_PnFrameMaskSpec definition." */
static CONST(CanTrcv_PnFrameMaskSpecType, CANTRCV_CONST)
  CanTrcv_PnFrameMaskSpec0[] =
{
  /*CanTrcvChannel_FD_CAN_1 - 0 */
  {
    /*PnFrameDataMask0*/
     0x01U,
    
    /*PnFrameDataMask1*/
     0x00U,
    
    /*PnFrameDataMask2*/
     0x00U,
    
    /*PnFrameDataMask3*/
     0x00U,
    
    /*PnFrameDataMask4*/
     0x00U,
    
    /*PnFrameDataMask5*/
     0x00U,
    
    /*PnFrameDataMask6*/
     0x00U,
    
    /*PnFrameDataMask7*/
     0x00U
  }
};

#define CANTRCV_STOP_SEC_CONFIG_DATA_PREBUILD_UNSPECIFIED
#include "MemMap.h"

#define CANTRCV_START_SEC_CONFIG_DATA_PREBUILD_UNSPECIFIED
#include "MemMap.h"
/* CAN Transceiver Partial Network Structure */
/* polyspace +1 VARIABLE:* [Justified:Low] "Global variable CanTrcv_PartialNetwork definition." */
CONST(CanTrcv_PartialNetworkType, CANTRCV_CONST) CanTrcv_PartialNetwork[] =
{
  /*CanTrcvChannel_FD_CAN_1 - 0 */
  {
    /* PnEnabled */
     CANTRCV_TRUE,
    
    /* BusErrFlag */
     CANTRCV_FALSE,
    
    /* PnCanIdIsExtended */
     CANTRCV_FALSE,
    
    /* PowerOnFlag */
     CANTRCV_TRUE,
    
    /* BaudRate */
     5,
    
    /* PnFrameDlc */
     8,
    
    /* PnDlcMatchingCondition */
     0x00,
    
    /* PnFrameCanId */
     0X00000505UL,
    
    /* PnFrameCanIdMask */
     0X00000007UL,
    
    /* PnFrameMaskSpec */
    &CanTrcv_PnFrameMaskSpec0[0]
  }
};

#define CANTRCV_STOP_SEC_CONFIG_DATA_PREBUILD_UNSPECIFIED
#include "MemMap.h"

#define CANTRCV_START_SEC_CONFIG_DATA_PREBUILD_UNSPECIFIED
#include "MemMap.h"
/* CAN Transceiver Driver Network Structure */
/* polyspace +1 VARIABLE:* [Justified:Low] "Global variable CanTrcv_CanTrcvNetwork definition." */
CONST(CanTrcv_NetworkType, CANTRCV_CONST) CanTrcv_CanTrcvNetwork[] =
{
  /*CanTrcvChannel_FD_CAN_1 - 0 */
  {
    /* ChannelUsed */
     CANTRCV_TRUE,
    
    /* ControlPowerSupply */
     CANTRCV_FALSE,
    
    /* WakeupByBusUsed */
     CANTRCV_FALSE,
    
    /* SleepModeUsed */
     CANTRCV_SLEEPMODE_USED,
    
    /* SpiAccessSynchronous */
     CANTRCV_TRUE,
    
    /* PnNetworkIndex */
     0,
    
    /* SelectPin1 */
     SpiConf_SpiChannel_TCAN_CMD_FD_CAN_1_CanTrcv,
    
    /* SelectPin2 */
     SpiConf_SpiSequence_TCAN_SEQ_CMD_FD_CAN_1_CanTrcv,
    
    /* SelectPin3 */
     DioConf_DioChannel_DioChannel_P018_3,
    
    /* CanTrcvHwDev */
     CANTRCV_TCAN1145,
    
    /* InitState */
     CANTRCV_TRCVMODE_STANDBY,
    
    /* LocalWakeupDirection */
     CANTRCV_NEGATIVE_EDGE,
    
    /* PorWakeupSource */
     0,
    
    /* SyserrWakeupSource */
     6,
    
    /* WakeupSource */
     CANTRCV_UNUSED
  }
};

#define CANTRCV_STOP_SEC_CONFIG_DATA_PREBUILD_UNSPECIFIED
#include "MemMap.h"


/*******************************************************************************
**                          End Of File                                       **
*******************************************************************************/
