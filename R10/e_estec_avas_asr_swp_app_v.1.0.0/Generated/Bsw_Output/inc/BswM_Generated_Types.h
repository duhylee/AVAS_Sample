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
**  SRC-MODULE: BswM_Generated_Types.h                                        **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR BswM Module                                           **
**                                                                            **
**  PURPOSE   : Define global data type                                       **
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

#ifndef BSWM_GENERATED_TYPES_H
#define BSWM_GENERATED_TYPES_H


/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "BswM_Cfg.h"
#include "Std_Types.h"
#include "Rte_Type.h"


#include "Os.h"
#include "CanSM.h"
#include "ComM.h"
#include "Dcm.h"
#include "EcuM.h"
#include "NvM.h"
#include "Com.h"

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/
typedef struct
{
  /*
   * Rule evaluation result. 
   * BSWM_FALSE -> 0x00, BSWM_TRUE -> 0x01 or BSWM_UNDEFINED -> 0x02.
   */
  uint8 RulePreviousResult;
  
  /* Rule Trigger Status: BSWM_IDLE -> 0 or BSWM_READY -> 1 */
  boolean RuleStatus;
} BswM_RuleEvaluationType;

typedef struct
{
  /* Head position in queue */
  uint32 Head;

  /* Tail position in queue */
  uint32 Tail;

  /* Count of Request */
  uint32 Count;

  /* Queue of BswM Mode Request/Indication API Service ID */
  uint32 ApiIdQueue[BSWM_TOTAL_RULE_IDS];

  /* Queue of BswM Mode Request/Indication API 1st parameter */
  uint32 Param1Queue[BSWM_TOTAL_RULE_IDS];

  /* Queue of BswM Mode Request/Indication API 2nd parameter */
  uint32 Param2Queue[BSWM_TOTAL_RULE_IDS];

  #if ((STD_ON == BSWM_J1939NM_ENABLED)   \
          || (STD_ON == BSWM_CANSM_ICOM_ENABLED))
  /* Queue of BswM Mode Request/Indication API 3rd parameter */
  uint32 Param3Queue[BSWM_TOTAL_RULE_IDS];
  #endif
} BswM_ModeRequestQueueType;


typedef P2FUNC(void, BSWM_CODE, BswM_FuncPtrType)(void);

typedef struct
{
  /* Rule function pointer */
  CONST(BswM_FuncPtrType, BSWM_CONST) PtrRuleFunction;
      
  /*
   Either BSWM_FALSE -> 0x00, BSWM_TRUE -> 0x01, BSWM_UNDEFINED -> 0x02.
   This will be used as previous rule evaluation result.
  */
  uint8 RuleInitState;
  
  /* Rule Nested Execution Only Status: BSWM_FALSE -> 0 or BSWM_TRUE -> 1 */
  boolean NestedExecutionOnly;
} BswM_RuleInitPropertyType;

/* Structure for Bsw Mode Notification Property */
typedef struct
{
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONFIG_CONST) PtrRuleId;
                    
  BswM_RuleIdType TotalRules;

  BswM_ModeDeclarationType ModeInitValue;/* init value */

  boolean ModeInitValueStatus;

/* Either BSWM_IMMEDIATE -> 0 / BSWM_DEFERRED -> 1 */
  boolean RequestProcessing;
} BswM_BswModeNotificationPropertyType;

typedef struct
{
  /* Current state */
  BswM_ModeDeclarationType CurrentMode;

  boolean ModeValueStatus;

} BswM_BswModeNotificationType;

/* Structure for CanSM Indication Property */ 
typedef struct
{
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONFIG_CONST) PtrRuleId;
                    
  BswM_RuleIdType TotalRules;

  NetworkHandleType NetworkId;

  CanSM_BswMCurrentStateType ModeInitValue;/* init value */

  boolean ModeInitValueStatus;

/* Either BSWM_IMMEDIATE -> 0 / BSWM_DEFERRED -> 1 */
  boolean RequestProcessing;
} BswM_CanSMIndicationPropertyType;

typedef struct
{
  /* Current state */
  CanSM_BswMCurrentStateType CurrentState;

  boolean ModeValueStatus;

} BswM_CanSMCurrentStateType;

/* Structure for ComM Indication Property */
typedef struct
{
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONFIG_CONST) PtrRuleId;
                    
  BswM_RuleIdType TotalRules;

  NetworkHandleType NetworkId;

  ComM_ModeType ModeInitValue;/* init value */

  boolean ModeInitValueStatus;

/* Either BSWM_IMMEDIATE -> 0 / BSWM_DEFERRED -> 1 */
  boolean RequestProcessing;
} BswM_ComMIndicationPropertyType;

typedef struct
{
  /* Current state */
  ComM_ModeType CurrentMode;

  boolean ModeValueStatus;

} BswM_ComMCurrentModeType;

/* Structure for ComM PNC Indication Property */
typedef struct
{
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONFIG_CONST) PtrRuleId;
                    
  BswM_RuleIdType TotalRules;

  PNCHandleType NetworkId;

  ComM_PncModeType ModeInitValue;/* init value */

  boolean ModeInitValueStatus;

/* Either BSWM_IMMEDIATE -> 0 / BSWM_DEFERRED -> 1 */
  boolean RequestProcessing;
} BswM_ComMPNCIndicationPropertyType;

typedef struct
{
  /* Current state */
  ComM_PncModeType CurrentMode;

  boolean ModeValueStatus;

} BswM_ComMPNCCurrentModeType;

/* Structure for Dcm Commnunication Request Property */
typedef struct
{
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONFIG_CONST) PtrRuleId;
                    
  BswM_RuleIdType TotalRules;

  NetworkHandleType NetworkId;

  Dcm_CommunicationModeType ModeInitValue;/* init value */

  boolean ModeInitValueStatus;

/* Either BSWM_IMMEDIATE -> 0 / BSWM_DEFERRED -> 1 */
  boolean RequestProcessing;
} BswM_DcmCommunicationRequestPropertyType;

typedef struct
{
  /* Current state */
  Dcm_CommunicationModeType RequestedMode;

  boolean ModeValueStatus;

} BswM_DcmReqCommunicationType;

/* Structure for EcuM Indication Property */
typedef struct
{
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONFIG_CONST) PtrRuleId;
                    
  BswM_RuleIdType TotalRules;

  EcuM_StateType ModeInitValue;/* init value */

  boolean ModeInitValueStatus;

/* Either BSWM_IMMEDIATE -> 0 / BSWM_DEFERRED -> 1 */
  boolean RequestProcessing;
} BswM_EcuMIndicationPropertyType;

typedef struct
{
  /* Current state */
  EcuM_StateType CurrentState;

  boolean ModeValueStatus;

} BswM_EcuMCurrentStateType;

/* Structure for EcuM Run Request Indication Property */
typedef struct
{
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONFIG_CONST) PtrRuleId;
                    
  BswM_RuleIdType TotalRules;

  EcuM_StateType RUNRequestIndication;

  EcuM_RunStatusType ModeInitValue;/* init value */

  boolean ModeInitValueStatus;

/* Either BSWM_IMMEDIATE -> 0 / BSWM_DEFERRED -> 1 */
  boolean RequestProcessing;
} BswM_EcuMRunRequestPropertyType;

typedef struct
{
  /* Current status */
  EcuM_RunStatusType CurrentStatus;

  boolean ModeValueStatus;

} BswM_EcuMRunRequestStatusType;

/* Structure for EcuM Wakeup Indication Property */
typedef struct
{
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONFIG_CONST) PtrRuleId;
                    
  BswM_RuleIdType TotalRules;

  EcuM_WakeupSourceType EcuMWakeupSourceId;

  EcuM_WakeupStatusType ModeInitValue;/* init value */

  boolean ModeInitValueStatus;

/* Either BSWM_IMMEDIATE -> 0 / BSWM_DEFERRED -> 1 */
  boolean RequestProcessing;
} BswM_EcuMWakeupIndicationPropertyType;

typedef struct
{

  boolean ModeValueStatus;

  /* Current state */
  EcuM_WakeupStatusType State;
} BswM_EcuMCurrentWakeupType;

/* Structure for Generic Request Property */
typedef struct
{
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONFIG_CONST) PtrRuleId;
                    
  BswM_RuleIdType TotalRules;

  uint16 ModeRequesterId;

  BswM_ModeType ModeInitValue;/* init value */

  boolean ModeInitValueStatus;

/* Either BSWM_IMMEDIATE -> 0 / BSWM_DEFERRED -> 1 */
  boolean RequestProcessing;
} BswM_GenericRequestPropertyType;

typedef struct
{
  /* Current state */
  BswM_ModeType RequestedState;

  boolean ModeValueStatus;

} BswM_GenericRequestModeType;

/* Structure for NvM Current Job Mode Property */
typedef struct
{
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONFIG_CONST) PtrRuleId;
                    
  BswM_RuleIdType TotalRules;

  NvM_MultiBlockRequestType MultiBlockRequest;

  NvM_RequestResultType ModeInitValue;/* init value */

  boolean ModeInitValueStatus;

/* Either BSWM_IMMEDIATE -> 0 / BSWM_DEFERRED -> 1 */
  boolean RequestProcessing;
} BswM_NvMJobModeIndicationPropertyType;

typedef struct
{
  /* Current state */
  NvM_RequestResultType CurrentJobMode;

  boolean ModeValueStatus;

} BswM_NvMCurrentJobModeType;

/* Structure for Swc Mode Request Property */
typedef struct
{
  P2CONST(BswM_RuleIdType, AUTOMATIC, BSWM_CONFIG_CONST) PtrRuleId;
                    
  BswM_RuleIdType TotalRules;

  boolean ModeInitValueStatus;

/* Either BSWM_IMMEDIATE -> 0 / BSWM_DEFERRED -> 1 */
  boolean RequestProcessing;
} BswM_SwcModeRequestPropertyType;

typedef struct
{
  /* Current state */
  BswM_ModeDeclarationType RequestedMode;

  boolean ModeValueStatus;

} BswM_SwcModeRequestType;

/* For Available Actions BswMPduGroupSwitch */
typedef struct
{
  boolean Reinit;
  
  /* the index of BswM_%sPduGroupList */
  uint16 IdEnable;
  
  uint16 IdDisable;
  
  /* the number of selected Pdu Groups */
  uint16 TotalEnable;
  
  uint16 TotalDisable;
} BswM_PduGroupSwitchType;

/* For Available Actions BswMDeadlineMonitoringControl */
typedef struct
{
  /* the index of BswM_%sDMPduGroupList */
  uint16 IdEnable;
  
  uint16 IdDisable;
  
  /* the number of selected Pdu Groups */
  uint16 TotalEnable;
  
  uint16 TotalDisable;
  
} BswM_DMControlType;



#define BSWM_ECUCPARTITION_MAIN_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
/* Global Array to store Rule Init Property */
extern  CONST(BswM_RuleInitPropertyType, BSWM_CONST) BswM_ECUCPARTITION_MAIN_RuleInitProperty[BSWM_ECUCPARTITION_MAIN_TOTAL_RULES];
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_ECUCPARTITION_MAIN_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
/* Global Array for Total Rules of Mode Request Port */
extern  CONST(BswM_RuleIdType, BSWM_CONST) BswM_ECUCPARTITION_MAIN_RuleIdList[BSWM_ECUCPARTITION_MAIN_TOTAL_RULE_IDS];
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"

#define BSWM_ECUCPARTITION_MAIN_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
/* Global Array for Index Map of Pnc Port */
extern  CONST(uint32, BSWM_CONST) BswM_ECUCPARTITION_MAIN_ComMPncPropertyIndexMap[BSWM_ECUCPARTITION_MAIN_NO_OF_PNC_PROPERTY_INDEX_MAP];
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"


#define BSWM_ECUCPARTITION_MAIN_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
/* Global Array to store BSW Mode Notification Property */
extern CONST(BswM_BswModeNotificationPropertyType, BSWM_CONST)
BswM_ECUCPARTITION_MAIN_BswModeNotificationProperty[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_BSW_MODE_NOTIFICATION];
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"


#define BSWM_ECUCPARTITION_MAIN_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
/* Global Array to store CanSM Indication Property */
extern CONST(BswM_CanSMIndicationPropertyType, BSWM_CONST)
BswM_ECUCPARTITION_MAIN_CanSMIndicationProperty[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_CANSM_INDICATION];
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"


#define BSWM_ECUCPARTITION_MAIN_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
/* Global Array to store ComM Indication Property */
extern CONST(BswM_ComMIndicationPropertyType, BSWM_CONST)
BswM_ECUCPARTITION_MAIN_ComMIndicationProperty[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_COMM_INDICATION];
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"


#define BSWM_ECUCPARTITION_MAIN_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
/* Global Array to store ComM PNC Indication Property */
extern CONST(BswM_ComMPNCIndicationPropertyType, BSWM_CONST)
BswM_ECUCPARTITION_MAIN_ComMPncIndicationProperty[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_COMM_PNC_REQUEST];
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"


#define BSWM_ECUCPARTITION_MAIN_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
/* Global Array to store DcM Communication Request Property */
extern CONST(BswM_DcmCommunicationRequestPropertyType, BSWM_CONST)
BswM_ECUCPARTITION_MAIN_DcmComRequestProperty[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_DCM_COM_REQUEST];
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"


#define BSWM_ECUCPARTITION_MAIN_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
/* Global Array to store EcuM CurrentState Indication Property */
extern CONST(BswM_EcuMIndicationPropertyType, BSWM_CONST)
BswM_ECUCPARTITION_MAIN_EcuMIndicationProperty[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_ECUM_INDICATION];
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"


#define BSWM_ECUCPARTITION_MAIN_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
/* Global Array to store EcuM Run Request Indication Property */
extern CONST(BswM_EcuMRunRequestPropertyType, BSWM_CONST)
BswM_ECUCPARTITION_MAIN_EcuMRunRequestProperty[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_ECUM_RUN_REQUEST_INDICATION];
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"


#define BSWM_ECUCPARTITION_MAIN_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
/* Global Array to store EcuM Wakeup Indication Property */
extern CONST(BswM_EcuMWakeupIndicationPropertyType, BSWM_CONST)
BswM_ECUCPARTITION_MAIN_EcuMWakeupIndicationProperty[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_ECUM_WAKEUP_SOURCE];
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"


#define BSWM_ECUCPARTITION_MAIN_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
/* Global Array to store Generic Requestport Property */
extern CONST(BswM_GenericRequestPropertyType, BSWM_CONST)
BswM_ECUCPARTITION_MAIN_GenericRequestProperty[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_GENERIC_REQUEST];
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"


#define BSWM_ECUCPARTITION_MAIN_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
/* Global Array to store NvM Current Job Requestport Property */
extern CONST(BswM_NvMJobModeIndicationPropertyType, BSWM_CONST)
BswM_ECUCPARTITION_MAIN_NvMJobModeIndicationProperty[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_NVM_CURRENT_JOB_MODE];
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"


#define BSWM_ECUCPARTITION_MAIN_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
/* Global Array to store SWC Mode Request Property */
extern CONST(BswM_SwcModeRequestPropertyType, BSWM_CONST)
BswM_ECUCPARTITION_MAIN_SwcModeRequestProperty[BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_SWC_MODE_REQUEST];
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"


#define BSWM_ECUCPARTITION_MAIN_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
extern CONST(BswM_DMControlType, BSWM_CONST)
BswM_ECUCPARTITION_MAIN_DMControlProperty[BSWM_ECUCPARTITION_MAIN_NO_OF_DM_CONTROL];

extern CONST(Com_IpduGroupIdType, BSWM_CONST)
BswM_ECUCPARTITION_MAIN_DMPduGroupList[BSWM_ECUCPARTITION_MAIN_NO_OF_DM_PDU_GROUP_LIST];
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"


#define BSWM_ECUCPARTITION_MAIN_START_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"
extern CONST(BswM_PduGroupSwitchType, BSWM_CONST)
BswM_ECUCPARTITION_MAIN_PduGroupSwitchProperty[BSWM_ECUCPARTITION_MAIN_NO_OF_PDU_GROUP_SWITCH];

extern CONST(Com_IpduGroupIdType, BSWM_CONST)
BswM_ECUCPARTITION_MAIN_PduGroupList[BSWM_ECUCPARTITION_MAIN_NO_OF_PDU_GROUP_LIST];
#define BSWM_ECUCPARTITION_MAIN_STOP_SEC_CONST_UNSPECIFIED
#include "BswM_MemMap.h"




#endif /* BSWM_GENERATED_TYPES_H */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
