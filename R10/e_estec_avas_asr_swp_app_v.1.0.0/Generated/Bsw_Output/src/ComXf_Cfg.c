/*******************************************************************************
**                                                                            **
**  (C) 2021 HYUNDAI AUTOEVER Corp.                                           **
**  Confidential Proprietary Information. Distribution Limited.               **
**  This source code is permitted to be used only in projects contracted      **
**  with Hyundai Autoever, and any other use is prohibited.                   **
**  If you use it for other purposes or change the source code,               **
**  you may take legal responsibility.                                        **
**  In this case, There is no warranty and technical support.                 **
**                                                                            **
**  Generate On : The time-stamp is removed                                   **
**                                                                            **
**  SRC-MODULE:           ComXf_Cfg.c                                         **
**                                                                            **
**  PRODUCT   :           AUTOSAR COM Based Transformer Module                **
**                                                                            **
**  PURPOSE   :           This file contain function body for generic public  **
**                        API's.                                              **
**                                                                            **
**  HARDWARE DEPENDANT [Yes/No]: No                                           **
**                                                                            **
**  AUTOSAR RELEASE:  4.4.0                                                   **
*******************************************************************************/

/*******************************************************************************
**                      Generation Tool Information                           **
********************************************************************************
**  FrameWork  Version: 1.2.6.2                                               **
**                                                                            **
**  Module Version: 2.0.0.0                                                   **
**                                                                            **
**  Change History: Refer log file (use -l option to generate log file)       **
**                                                                            ** 
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA RULE CHECKER)                  **
*******************************************************************************/
/* polyspace-begin MISRA2012:20.1 [Not a defect:Low] "see SWS_MemMap_00003 of AUTOSAR" */

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
/* @Trace: SafeComXf_SUD_FILE_001 */
/*include for ComXf.h*/
#include "ComXf.h"
/*include for ComXf_Cfg.h*/
#include "ComXf_Cfg.h"

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/

#if (COMXF_PRECOMPILE_CONFIG == STD_ON)
/* @Trace: SafeComXf_SUD_CONSTANT_002 */

#define COMXF_START_SEC_CONFIG_DATA_ASIL_D_UNSPECIFIED
#include "MemMap.h"
CONST(ComXf_PackSigType, COMXF_CONST) ComXf_Kast_SigPackInfo[COMXF_PACK_INFO_COUNT] =
{
/* ComXf_FD_CAN_1_VESS_01_1000ms_VESS_CLU_Warning */
  {
    /* startORClearBitMask */
    0x3fU,
    
    /* setOREndMsk */
    0x3fU,
    
    /* noOfBytes */
    1U,
    
    /* shiftBits */
    6U

  },
/* ComXf_FD_CAN_1_VESS_01_1000ms_VESS_LogSnapshotState */
  {
    /* startORClearBitMask */
    0xe7U,
    
    /* setOREndMsk */
    0xe7U,
    
    /* noOfBytes */
    1U,
    
    /* shiftBits */
    3U

  },
/* ComXf_FD_CAN_1_VESS_01_1000ms_VESS_ChgGuideMdLvlSt */
  {
    /* startORClearBitMask */
    0x1fU,
    
    /* setOREndMsk */
    0x1fU,
    
    /* noOfBytes */
    1U,
    
    /* shiftBits */
    5U

  },
/* ComXf_FD_CAN_1_VESS_01_1000ms_VESS_SWVerMajor */
  {
    /* startORClearBitMask */
    0x0U,
    
    /* setOREndMsk */
    0x0U,
    
    /* noOfBytes */
    1U,
    
    /* shiftBits */
    0U

  },
/* ComXf_FD_CAN_1_VESS_01_1000ms_VESS_SWVerMinor */
  {
    /* startORClearBitMask */
    0x0U,
    
    /* setOREndMsk */
    0x0U,
    
    /* noOfBytes */
    1U,
    
    /* shiftBits */
    0U

  },
/* ComXf_FD_CAN_1_VESS_01_1000ms_VESS_Binary1Ver */
  {
    /* startORClearBitMask */
    0x0U,
    
    /* setOREndMsk */
    0x0U,
    
    /* noOfBytes */
    1U,
    
    /* shiftBits */
    0U

  },
/* ComXf_FD_CAN_1_VESS_01_1000ms_VESS_Binary2Ver */
  {
    /* startORClearBitMask */
    0x0U,
    
    /* setOREndMsk */
    0x0U,
    
    /* noOfBytes */
    1U,
    
    /* shiftBits */
    0U

  },
/* ComXf_FD_CAN_1_VESS_01_1000ms_VESS_Binary3Ver */
  {
    /* startORClearBitMask */
    0x0U,
    
    /* setOREndMsk */
    0x0U,
    
    /* noOfBytes */
    1U,
    
    /* shiftBits */
    0U

  },
/* ComXf_FD_CAN_1_VESS_01_1000ms_VESS_Binary4Ver */
  {
    /* startORClearBitMask */
    0x0U,
    
    /* setOREndMsk */
    0x0U,
    
    /* noOfBytes */
    1U,
    
    /* shiftBits */
    0U

  },
/* ComXf_FD_CAN_1_VESS_02_200ms_VESS_SwReleaseDate */
  {
    /* startORClearBitMask */
    0x0U,
    
    /* setOREndMsk */
    0x0U,
    
    /* noOfBytes */
    3U,
    
    /* shiftBits */
    0U

  },
/* ComXf_FD_CAN_1_VESS_02_200ms_VESS_TuningMajorVer */
  {
    /* startORClearBitMask */
    0x0U,
    
    /* setOREndMsk */
    0x0U,
    
    /* noOfBytes */
    1U,
    
    /* shiftBits */
    0U

  },
/* ComXf_FD_CAN_1_VESS_02_200ms_VESS_TuningMinorVer */
  {
    /* startORClearBitMask */
    0x0U,
    
    /* setOREndMsk */
    0x0U,
    
    /* noOfBytes */
    1U,
    
    /* shiftBits */
    0U

  },
/* ComXf_FD_CAN_1_VESS_02_200ms_VESS_MakerID */
  {
    /* startORClearBitMask */
    0x0U,
    
    /* setOREndMsk */
    0x0U,
    
    /* noOfBytes */
    1U,
    
    /* shiftBits */
    0U

  },
/* ComXf_FD_CAN_1_VESS_02_200ms_VESS_UpdateStat */
  {
    /* startORClearBitMask */
    0xf8U,
    
    /* setOREndMsk */
    0xf8U,
    
    /* noOfBytes */
    1U,
    
    /* shiftBits */
    0U

  },
/* ComXf_FD_CAN_1_VESS_02_200ms_VESS_ResetOpSta */
  {
    /* startORClearBitMask */
    0xe7U,
    
    /* setOREndMsk */
    0xe7U,
    
    /* noOfBytes */
    1U,
    
    /* shiftBits */
    3U

  },
/* ComXf_FD_CAN_1_VESS_02_200ms_VESS_LoggingID */
  {
    /* startORClearBitMask */
    0x1fU,
    
    /* setOREndMsk */
    0x1fU,
    
    /* noOfBytes */
    1U,
    
    /* shiftBits */
    5U

  },
/* ComXf_FD_CAN_1_VESS_02_200ms_VESS_02_200ms_E2EReserved */
  {
    /* startORClearBitMask */
    0x7fU,
    
    /* setOREndMsk */
    0x80U,
    
    /* noOfBytes */
    1U,
    
    /* shiftBits */
    7U

  }
};
#define COMXF_STOP_SEC_CONFIG_DATA_ASIL_D_UNSPECIFIED
#include "MemMap.h"

/* @Trace: SafeComXf_SUD_CONSTANT_003 */
#define COMXF_START_SEC_CONFIG_DATA_ASIL_D_UNSPECIFIED
#include "MemMap.h"
CONST(ComXf_UnPackSigType, COMXF_CONST) ComXf_Kast_SigUnPackInfo[COMXF_UNPACK_INFO_COUNT] =
{
/* ComXf_FD_CAN_1_PDC_FD_15_300ms_PDC_ResetPreWrngForOthers */
  {
    /* sigSignMsk64 */
    0x00U,

    /* sigSignMsk32 */
    0x00U,

    /* rxEndMsk */
    0xcU,

    /* noOfBytes */
    1U,
    
    /* shiftBits */
    2U   
    
  },
/* ComXf_FD_CAN_1_PDC_FD_15_300ms_PDC_ResetReqForOthers */
  {
    /* sigSignMsk64 */
    0x00U,

    /* sigSignMsk32 */
    0x00U,

    /* rxEndMsk */
    0xc0U,

    /* noOfBytes */
    1U,
    
    /* shiftBits */
    6U   
    
  },
/* ComXf_FD_CAN_1_PDC_FD_15_300ms_PDC_FD_15_300ms_E2EReserved */
  {
    /* sigSignMsk64 */
    0x00U,

    /* sigSignMsk32 */
    0x00U,

    /* rxEndMsk */
    0x80U,

    /* noOfBytes */
    1U,
    
    /* shiftBits */
    7U   
    
  }
};
#define COMXF_STOP_SEC_CONFIG_DATA_ASIL_D_UNSPECIFIED
#include "MemMap.h"


#endif /*End of (COMXF_PRECOMPILE_CONFIG == STD_ON)*/
/* polyspace-end MISRA2012:20.1*/
/*******************************************************************************
**                      Initialization Structure                              **
*******************************************************************************/

/*******************************************************************************
**               PRE-JUSTIFICATION END (MISRA RULE CHECKER)                   **
*******************************************************************************/
/* polyspace-end MISRA-C3:20.1 */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
