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
**  SRC-MODULE: BswM_Ram.c                                                    **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR BswM Module                                           **
**                                                                            **
**  PURPOSE   : Define global data                                            **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: no                                           **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Generation Tool Information                           **
********************************************************************************
**  Framework Version: 1.2.6.2                                                **
**  Module Version: 2.0.3.0                                                   **
**                                                                            **
**  Change History: Refer log file (use -l option to generate log file)       **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-begin MISRA-C3:D4.4 [Justified:Medium] "Comment for explain aspects of the code" */

/*******************************************************************************
**                      File Generation Information                           **
*******************************************************************************/
/*
* INPUT FILE:      Configuration\Definition\ECUConfigurationParameters.arxml
*                  Configuration\Definition\Os_ECU_Configuration_PDF_CYT3BB.arxml
*                  Configuration\Ecu\Ecud_BswM.arxml            
*                  Configuration\Ecu\Ecud_Com.arxml             
*                  Configuration\Ecu\Ecud_ComM.arxml            
*                  Configuration\Ecu\Ecud_Crc.arxml             
*                  Configuration\Ecu\Ecud_EcuC.arxml            
*                  Configuration\Ecu\Ecud_EcuM.arxml            
*                  Configuration\Ecu\Ecud_NvM.arxml             
*                  Configuration\Ecu\Ecud_Os.arxml              
*                  Configuration\Ecu\Ecud_Rte.arxml             
*                  Configuration\System\Bswmd\Bswmd_BswM.arxml  
*                  Configuration\System\DataTypes\AUTOSAR_DataTypes.arxml
*                  Configuration\System\Swcd_Bsw\MODE_PortInterfaces.arxml
*                  Configuration\System\Swcd_Bsw\Swcd_Bsw_BswM.arxml
*                  Generated\Bsw_Output\bswmd\Bswmd_Dcm.arxml   
*                  Generated\Bsw_Output\bswmd\Bswmd_EcuM.arxml  
*                  Static_Code\Modules\BswM_R44\generator\BswM_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\Com_R44\generator\Com_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\ComM_R44\generator\ComM_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\EcuM_R44\generator\EcuM_ECU_Configuration_PDF.arxml
*                  Static_Code\Modules\EcuM_R44\generator\EcuM_PortInterface.arxml
*                  Static_Code\Modules\NvM_R44\generator\NvM_ECU_Configuration_PDF.arxml
* GENERATED ON: The time-stamp is removed
*/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "BswM_Ram.h"



/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
#define BSWM_START_SEC_VAR_INIT_BOOLEAN
#include "BswM_MemMap.h"


/* Global variable to store Initialization status of BswM */
VAR(boolean, BSWM_VAR_INIT) BswM_InitStatus = 0x00u;


#define BSWM_STOP_SEC_VAR_INIT_BOOLEAN
#include "BswM_MemMap.h"


#define BSWM_START_SEC_VAR_INIT_16
#include "BswM_MemMap.h"

/* polyspace +3 DEFECT:DATA_RACE [Justified:Low] "BswM_InitMask is used to synchronize
the initialization status among cores. It will be safely written by the protection
of Os SpinLock. It's not logically a DataRace violation" */
VAR(uint16, BSWM_VAR_INIT) BswM_InitMask = 0x1u;

#define BSWM_STOP_SEC_VAR_INIT_16
#include "BswM_MemMap.h"



/* Defines all global variables inside ECUCPARTITION_MAIN_ partition */
#define BSWM_ECUCPARTITION_MAIN_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "BswM_MemMap.h"

#if (BSWM_ECUCPARTITION_MAIN_TOTAL_RULES> BSWM_ZERO)
VAR(BswM_RuleEvaluationType, BSWM_VAR_CLEARED) BswM_ECUCPARTITION_MAIN_RuleEvaluation[BSWM_ECUCPARTITION_MAIN_TOTAL_RULES];
VAR(BswM_ModeRequestQueueType, BSWM_VAR_CLEARED) BswM_ECUCPARTITION_MAIN_ModeRequestQueue;
#endif

VAR(BswM_CanSMCurrentStateType, BSWM_VAR_CLEARED) BswM_ECUCPARTITION_MAIN_CanSMCurrentState[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_CANSM_INDICATION];

VAR(BswM_ComMCurrentModeType, BSWM_VAR_CLEARED) BswM_ECUCPARTITION_MAIN_ComMCurrentMode[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_COMM_INDICATION];

VAR(BswM_ComMPNCCurrentModeType, BSWM_VAR_CLEARED) BswM_ECUCPARTITION_MAIN_ComMPNCCurrentMode[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_COMM_PNC_REQUEST];

VAR(BswM_DcmReqCommunicationType, BSWM_VAR_CLEARED) BswM_ECUCPARTITION_MAIN_DcmReqCommunication[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_DCM_COM_REQUEST];

VAR(BswM_EcuMCurrentStateType, BSWM_VAR_CLEARED) BswM_ECUCPARTITION_MAIN_EcuMCurrentState[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_ECUM_INDICATION];

VAR(BswM_NvMCurrentJobModeType, BSWM_VAR_CLEARED) BswM_ECUCPARTITION_MAIN_NvMCurrentJobMode[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_NVM_CURRENT_JOB_MODE];

VAR(BswM_BswModeNotificationType, BSWM_VAR_CLEARED) BswM_ECUCPARTITION_MAIN_BswModeNotification[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_BSW_MODE_NOTIFICATION];

VAR(BswM_SwcModeRequestType, BSWM_VAR_CLEARED) BswM_ECUCPARTITION_MAIN_SwcModeRequest[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_SWC_MODE_REQUEST];

VAR(BswM_EcuMCurrentWakeupType, BSWM_VAR_CLEARED) BswM_ECUCPARTITION_MAIN_EcuMCurrentWakeup[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_ECUM_WAKEUP_SOURCE];

VAR(BswM_GenericRequestModeType, BSWM_VAR_CLEARED) BswM_ECUCPARTITION_MAIN_GenericCurrentState[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_GENERIC_REQUEST];

VAR(BswM_EcuMRunRequestStatusType, BSWM_VAR_CLEARED) BswM_ECUCPARTITION_MAIN_EcuMRunRequestStatus[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_ECUM_RUN_REQUEST_INDICATION];

#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "BswM_MemMap.h"



/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/

/*******************************************************************************
**                PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-end MISRA-C3:D4.4 [Justified:Medium] "Comment for explain aspects of the code" */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
