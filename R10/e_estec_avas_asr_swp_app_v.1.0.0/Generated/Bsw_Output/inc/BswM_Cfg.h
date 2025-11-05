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
**  SRC-MODULE: BswM_Cfg.h                                                    **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR BswM Module                                           **
**                                                                            **
**  PURPOSE   : C header for BswM_Cfg                                         **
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

#ifndef BSWM_CFG_H
#define BSWM_CFG_H


/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Std_Types.h"

/*******************************************************************************
**                      Common Published Information                          **
*******************************************************************************/
#define    BSWM_AR_RELEASE_MAJOR_VERSION                 0x04u
#define    BSWM_AR_RELEASE_MINOR_VERSION                 0x04u
#define    BSWM_AR_RELEASE_REVISION_VERSION              0x00u
#define    BSWM_SW_MAJOR_VERSION                         0x02u
#define    BSWM_SW_MINOR_VERSION                         0x00u
#define    BSWM_SW_PATCH_VERSION                         0x03u
#define    BSWM_VENDOR_ID                                0x004Cu
#define    BSWM_MODULE_ID                                0x002Au

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/
#define BSWM_INVALID                                                       0x00U
#define BSWM_VALID                                                         0x01U
#define BSWM_MIXED                                                         0x02U
#define BSWM_INVALID_PNC                                                 0xFFFFU

#define BSWM_IDLE                                                          0x00U
#define BSWM_READY                                                         0x01U

#define BSWM_ZERO                                                          0x00U
#define BSWM_ONE                                                           0x01U

#define BSWM_FALSE                                                         0x00U
#define BSWM_TRUE                                                          0x01U

#define BSWM_IMMEDIATE                                                     0x00U
#define BSWM_DEFERRED                                                      0x01U
#define BSWM_UNDEFINED                                                     0xDEU
#define BSWM_RESERVED                                                      0xFFU

/* Macro define for condition of Event Request Port*/
#define BSWM_EVENT_IS_CLEARED                                              0x00U
#define BSWM_EVENT_IS_SET                                                  0x01U

/* Macro define for J1939Dcm to arbitrate enable/disable channel*/
#define BSWM_J1939DCM_NETWORK_DISABLED                                     0x00U
#define BSWM_J1939DCM_NETWORK_ENABLED                                      0x01U

/* Macro define for Timer*/
#define BSWM_TIMER_STARTED                                                 0x00U
#define BSWM_TIMER_STOPPED                                                 0x01U
#define BSWM_TIMER_EXPIRED                                                 0x02U


/* Macro define for Pre-compile option */
       
/* Pre-compile option to enable/disable the indication/request from CanSM */
#define   BSWM_CANSM_ENABLED                                              STD_ON

/* Pre-compile option to enable/disable the indication/request CanSM Icom */
#define   BSWM_CANSM_ICOM_ENABLED                                        STD_OFF

/* Pre-compile option to enable/disable the indication/request from ComM */
#define   BSWM_COMM_ENABLED                                               STD_ON

/* Pre-compile option to enable/disable the indication/request from Dcm */
#define   BSWM_DCM_ENABLED                                                STD_ON

/* Pre-compile option to enable/disable the indication/request from EcuM */
#define   BSWM_ECUM_ENABLED                                               STD_ON

/* Pre-compile option to enable/disable the indication/request from EthSM */
#define   BSWM_ETHSM_ENABLED                                             STD_OFF

/* Pre-compile option to enable/disable the Generic indication/request */
#define   BSWM_GENERIC_REQUEST_ENABLED                                    STD_ON

/* Pre-compile option to enable/disable the indication/request LinSM */
#define   BSWM_LINSM_ENABLED                                             STD_OFF

/* Pre-compile option to enable/disable the indication/request LinTP */
#define   BSWM_LINTP_ENABLED                                             STD_OFF

/* Pre-compile option to enable/disable the indication/request NvM */
#define   BSWM_NVM_ENABLED                                                STD_ON

/* Pre-compile option to enable/disable the indication/request SchM */
#define   BSWM_SCHM_ENABLED                                               STD_ON

/* Pre-compile option to enable/disable the indication/request WdgM */
#define   BSWM_WDGM_ENABLED                                               STD_ON

/* Pre-compile option to enable/disable the indication/request J1939 Dcm */
#define   BSWM_J1939DCM_ENABLED                                          STD_OFF

/* Pre-compile option to enable/disable the indication/request J1939 Nm */
#define   BSWM_J1939NM_ENABLED                                           STD_OFF

/* Pre-compile option for Development Error Checking */
#define   BSWM_DEV_ERROR_DETECT                                           STD_ON

/* Pre-compile option for Version Info API */
#define   BSWM_VERSION_INFO_API                                           STD_ON

/* Macro for variant post-build support */
#define   BSWM_VARIANT_POSTBUILD_SUPPORT                                 STD_OFF

/* Pre-compile option to enable/disable the indication/request EthIf */
#define   BSWM_ETHIF_ENABLED                                             STD_OFF

/* Pre-compile option to enable/disable the indication/request Nm */
#define   BSWM_NM_ENABLED                                                 STD_ON

/* Pre-compile option to enable/disable the indication/request Sd */
#define   BSWM_SD_ENABLED                                                STD_OFF

/* Main function period */
#define   BSWM_MAIN_FUNCTION_PERIOD                                         0.01

/* Pre-compile option for Swc Notification support  */
#define   BSWM_SWC_MODE_NOTIFICATION_ENABLED                             STD_OFF

/* Pre-compile option for Bsw Notification support */
#define   BSWM_BSW_MODE_NOTIFICATION_ENABLED                              STD_ON

/* Pre-compile option for Swc Request support */
#define   BSWM_SWC_MODE_REQUEST_ENABLED                                   STD_ON

/* Pre-compile option for Partition Restarted support */
#define   BSWM_PARTITION_RESTARTED_ENABLED                               STD_OFF

/* Pre-compile option for Timer support */
#define   BSWM_TIMER_ENABLED                                             STD_OFF

/* BSWM_LIN_SCHEDULE_INDICATION_INIT_STATUS init status */
#define   BSWM_ECUCPARTITION_MAIN_LIN_SCHEDULE_INDICATION_INIT_STATUS               (0)

/* BSWM_BSW_MODE_NOTIFICATION_INIT_STATUS init status */
#define   BSWM_ECUCPARTITION_MAIN_BSW_MODE_NOTIFICATION_INIT_STATUS      (BSWM_VALID)

/* BSWM_CANSM_ICOM_INDICATION_INIT_STATUS init status */
#define   BSWM_ECUCPARTITION_MAIN_CANSM_ICOM_INDICATION_INIT_STATUS               (0)

/* BSWM_CANSM_INDICATION_INIT_STATUS init status */
#define   BSWM_ECUCPARTITION_MAIN_CANSM_INDICATION_INIT_STATUS      (BSWM_VALID)

/* BSWM_COMM_INDICATION_INIT_STATUS init status */
#define   BSWM_ECUCPARTITION_MAIN_COMM_INDICATION_INIT_STATUS       (BSWM_VALID)

/* BSWM_COMM_PNC_REQUEST_INIT_STATUS init status */
#define   BSWM_ECUCPARTITION_MAIN_COMM_PNC_REQUEST_INIT_STATUS      (BSWM_VALID)

/* BSWM_DCM_COM_REQUEST_INIT_STATUS init status */
#define   BSWM_ECUCPARTITION_MAIN_DCM_COM_REQUEST_INIT_STATUS       (BSWM_VALID)

/* BSWM_ECUM_INDICATION_INIT_STATUS init status */
#define   BSWM_ECUCPARTITION_MAIN_ECUM_INDICATION_INIT_STATUS       (BSWM_VALID)

/* BSWM_ECUM_RUN_REQUEST_INDICATION_INIT_STATUS init status */
#define   BSWM_ECUCPARTITION_MAIN_ECUM_RUN_REQUEST_INDICATION_INIT_STATUS      (BSWM_VALID)

/* BSWM_ECUM_WAKEUP_SOURCE_INIT_STATUS init status */
#define   BSWM_ECUCPARTITION_MAIN_ECUM_WAKEUP_SOURCE_INIT_STATUS      (BSWM_VALID)

/* BSWM_ETHIF_PORT_GROUP_LINK_STATE_CHG_INIT_STATUS init status */
#define   BSWM_ECUCPARTITION_MAIN_ETHIF_PORT_GROUP_LINK_STATE_CHG_INIT_STATUS               (0)

/* BSWM_ETHSM_INDICATION_INIT_STATUS init status */
#define   BSWM_ECUCPARTITION_MAIN_ETHSM_INDICATION_INIT_STATUS               (0)

/* BSWM_GENERIC_REQUEST_INIT_STATUS init status */
#define   BSWM_ECUCPARTITION_MAIN_GENERIC_REQUEST_INIT_STATUS       (BSWM_VALID)

/* BSWM_J1939DCM_BROADCAST_STATUS_INIT_STATUS init status */
#define   BSWM_ECUCPARTITION_MAIN_J1939DCM_BROADCAST_STATUS_INIT_STATUS               (0)

/* BSWM_J1939NM_INDICATION_INIT_STATUS init status */
#define   BSWM_ECUCPARTITION_MAIN_J1939NM_INDICATION_INIT_STATUS               (0)

/* BSWM_LINSM_INDICATION_INIT_STATUS init status */
#define   BSWM_ECUCPARTITION_MAIN_LINSM_INDICATION_INIT_STATUS               (0)

/* BSWM_LINTP_MODE_REQUEST_INIT_STATUS init status */
#define   BSWM_ECUCPARTITION_MAIN_LINTP_MODE_REQUEST_INIT_STATUS               (0)

/* BSWM_NVM_CURRENT_JOB_MODE_INIT_STATUS init status */
#define   BSWM_ECUCPARTITION_MAIN_NVM_CURRENT_JOB_MODE_INIT_STATUS      (BSWM_VALID)

/* BSWM_NVM_CURRENT_BLOCK_MODE_INIT_STATUS init status */
#define   BSWM_ECUCPARTITION_MAIN_NVM_CURRENT_BLOCK_MODE_INIT_STATUS               (0)

/* BSWM_SD_CLIENT_SERVICE_CURRENT_STATE_INIT_STATUS init status */
#define   BSWM_ECUCPARTITION_MAIN_SD_CLIENT_SERVICE_CURRENT_STATE_INIT_STATUS               (0)

/* BSWM_SD_CONSUMED_EVENT_GROUP_CURRENT_STATE_INIT_STATUS init status */
#define   BSWM_ECUCPARTITION_MAIN_SD_CONSUMED_EVENT_GROUP_CURRENT_STATE_INIT_STATUS               (0)

/* BSWM_SD_EVENT_HANDLER_CURRENT_STATE_INIT_STATUS init status */
#define   BSWM_ECUCPARTITION_MAIN_SD_EVENT_HANDLER_CURRENT_STATE_INIT_STATUS               (0)

/* BSWM_SWC_MODE_NOTIFICATION_INIT_STATUS init status */
#define   BSWM_ECUCPARTITION_MAIN_SWC_MODE_NOTIFICATION_INIT_STATUS               (0)

/* BSWM_SWC_MODE_REQUEST_INIT_STATUS init status */
#define   BSWM_ECUCPARTITION_MAIN_SWC_MODE_REQUEST_INIT_STATUS    (BSWM_INVALID)

/* Total Deferred Rules of Bsw Indication */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_DEFERRED_RULES_OF_BSW_INDICATION                0U

/* Total Rules */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_RULES                                70U

/* Total Number of Trigger Ipdu Send Actions */
#define   BSWM_ECUCPARTITION_MAIN_NO_OF_TRIGGER_IPDU_SEND                     0U

/* Total Number of Ipdu List */
#define   BSWM_ECUCPARTITION_MAIN_NO_OF_IPDU_LIST                             0U

/* Total Number of Pdu Router Control Actions */
#define   BSWM_ECUCPARTITION_MAIN_NO_OF_PDUR_ROUTER_CONTROL                   0U

/* Total Number of Pdu Routing List */
#define   BSWM_ECUCPARTITION_MAIN_NO_OF_PDU_ROUTING_LIST                      0U

/* Total Number of Pdu Group Switch Actions */
#define   BSWM_ECUCPARTITION_MAIN_NO_OF_PDU_GROUP_SWITCH                      4U

/* Total Number of Pdu Group List */
#define   BSWM_ECUCPARTITION_MAIN_NO_OF_PDU_GROUP_LIST                        4U

/* Total Number of Deadline Monitoring Control Actions */
#define   BSWM_ECUCPARTITION_MAIN_NO_OF_DM_CONTROL                            2U

/* Total Number of DM Pdu Group List */
#define   BSWM_ECUCPARTITION_MAIN_NO_OF_DM_PDU_GROUP_LIST                     2U

/* Total Number of Rule IDs */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_RULE_IDS                            115U

/* Total J1939 Nm Indication Rules */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_J1939NM_INDICATION                0U

/* Total J1939 Dcm Broadcast Status Rules */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_J1939DCM_BROADCAST_STATUS                0U

/* Total Mode Request Ports of Bsw Mode Notification */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_BSW_MODE_NOTIFICATION                4U

/* Total Mode Request Ports of Swc Mode Notification */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_SWC_MODE_NOTIFICATION                0U

/* Total Mode Request Ports of Swc Mode Request */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_SWC_MODE_REQUEST                1U

/* Total Mode Request Ports of WdgM Partition Reset */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_WDGM_REQUEST_PARTITION_RESET                0U

/* Total Mode Request Ports of NvM Job Mode Indication */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_NVM_CURRENT_JOB_MODE                2U

/* Total Mode Request Ports of NvM Block Mode Indication */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_NVM_CURRENT_BLOCK_MODE                0U

/* Total Mode Request Ports of LinTp Mode Request */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_LINTP_MODE_REQUEST                0U

/* Total Mode Request Ports of Lin Schedule Indication */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_LIN_SCHEDULE_INDICATION                0U

/* Total Mode Request Ports of LinSM Indication */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_LINSM_INDICATION                0U

/* Total Mode Request Ports of Generic Request */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_GENERIC_REQUEST                7U

/* Total Mode Request Ports of EthSM Indication */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_ETHSM_INDICATION                0U

/* Total Mode Request Ports of EcuM Wakeup Source */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_ECUM_WAKEUP_SOURCE                8U

/* Total Mode Request Ports of EcuM Indication */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_ECUM_INDICATION                1U

/* Total Mode Request Ports of Dcm Application Updated Indication */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_DCM_APP_UPDATED_INDICATION                0U

/* Total Mode Request Ports of Dcm Com Request */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_DCM_COM_REQUEST                1U

/* Total Mode Request Ports of ComM Pnc Request */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_COMM_PNC_REQUEST                2U

/* Total Mode Request Ports of ComM Indication */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_COMM_INDICATION                1U

/* Total Mode Request Ports of CanSM Indication */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_CANSM_INDICATION                1U

/* Total Mode Request Ports of ComM Initiate Reset */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_COMM_INITIATE_RESET                0U

/* Total Mode Request Ports of Mode Switch Error Event */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_MODE_SWITCH_ERROR_EVENT                0U

/* Total Mode Request Ports of Nm Car Wakeup Indication */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_NM_CAR_WAKEUP_INDICATION                0U

/* Total Mode Request Ports of Partition Restarted */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_PARTITION_RESTARTED                0U

/* Total Mode Request Ports of CanSM Icom Indication */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_CANSM_ICOM_INDICATION                0U

/* Total Mode Request Ports of EcuM Run Request Indication */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_ECUM_RUN_REQUEST_INDICATION                2U

/* Total Mode Request Ports of EthIf Port Group Link State Chg */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_ETHIF_PORT_GROUP_LINK_STATE_CHG                0U

/* Total Mode Request Ports of Sd Client Service Current State */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_SD_CLIENT_SERVICE                0U

/* Total Mode Request Ports of Sd Consumed Event Group Current State */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_SD_CONSUMED_EVENT_GROUP                0U

/* Total Mode Request Ports of Sd Event Handler Current State */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_SD_EVENT_HANDLER                0U

/* Total Mode Request Ports of Timer */
#define   BSWM_ECUCPARTITION_MAIN_TOTAL_PORTS_OF_TIMER                        0U

/* Total Number of Pnc Property Index Map */
#define   BSWM_ECUCPARTITION_MAIN_NO_OF_PNC_PROPERTY_INDEX_MAP                1U

/* Max Pnc Ports Per MRP */
#define   BSWM_ECUCPARTITION_MAIN_MAX_PNC_PORTS_PER_MRP                       2U

/* Start PNC ID */
#define   BSWM_ECUCPARTITION_MAIN_START_PNC_ID                               32U

/* Spin Lock for multi-partition data protection */
#define   BSWM_OS_SPIN_LOCK                                    (OsSpinlock_BswM)

/* Macro define core id by bitwise */
#define   BSWM_CORE_ID_0                                                    0x1U

/* Total Number of Rule IDs */
#define   BSWM_TOTAL_RULE_IDS                                               115U



/* Type definition for rules */
typedef uint8 BswM_RuleIdType;

/* Type definition for modes */
typedef uint16 BswM_ModeType;

/* Type definition for users */
typedef uint16 BswM_UserType;

/* Type definition for modes */
typedef uint8 BswM_ModeDeclarationType;

typedef uint8 BswM_ConfigType;


#endif /* BSWM_CFG_H */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
