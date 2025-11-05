/*******************************************************************************
**  (C) 2021 HYUNDAI AUTOEVER Co., Ltd.                                       **
**                                                                            **
**  Confidential Proprietary Information. Distribution Limited.               **
**  This source code is permitted to be used only in projects contracted      **
**  with Hyundai Autoever, and any other use is prohibited.                   **
**  If you use it for other purposes or change the source code,               **
**  you may take legal responsibility.                                        **
**  In this case, There is no warranty and technical support.                 **
**                                                                            **
**  SRC-MODULE: CDD_RouterTP.h                                                **
**                                                                            **
**  PRODUCT   : CDD_Router Module                                             **
**                                                                            **
**  NOTE      : The provided static and generated codes of CDD_Router Module  **
**              are just for the understanding of the relationship between    **
**              communication Modules. The user must make sure that there are **
**              no problems with the operation through the full verification. **
**                                                                            **
*******************************************************************************/


/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date          By          Description                            **
********************************************************************************
** 2.0.0     09-Aug-2024   JH Kim      CP44-3937 [Safety]CDD_Router           **
** 1.1.0     12-Apr-2024   JH Kim      CP44-2229 Commonization of R40,R44     **
** 1.0.0.1   20-Jun-2022   SMKwon      CP44-125                               **
** 1.0.0.0   05-Jul-2021   Autoever    Initial Version                        **
*******************************************************************************/
  
#ifndef CDD_ROUTERTP_H
#define CDD_ROUTERTP_H
    
/*******************************************************************************
**                      Version Information                                   **
*******************************************************************************/
    
    /* AUTOSAR Specification Version Information */
#define CDD_ROUTERTP_AR_RELEASE_MAJOR_VERSION  4
#define CDD_ROUTERTP_AR_RELEASE_MINOR_VERSION  4
#define CDD_ROUTERTP_AR_RELEASE_REVISION_VERSION  0
    
    /* Software Version Information */
#define CDD_ROUTERTP_SW_MAJOR_VERSION  2
#define CDD_ROUTERTP_SW_MINOR_VERSION  0

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "CDD_Router_Cfg.h"
#include "CDD_Router_PCTypes.h"
#if(CDD_ROUTER_MAX_UPPER_TP_RX_PDU_COUNT > CDD_ROUTER_ZERO)
#include "PduR_CDD_RouterTP.h"
#endif

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#define CDD_ROUTER_START_SEC_CODE
#include "MemMap.h"
extern FUNC(Std_ReturnType, CDD_ROUTER_CODE) CDD_RouterTP_Transmit
  (PduIdType CddTxPduId, 
  P2CONST(PduInfoType, AUTOMATIC, CDD_ROUTER_APPL_DATA)PduInfoPtr);
#define CDD_ROUTER_STOP_SEC_CODE
#include "MemMap.h"


#define CDD_ROUTER_START_SEC_CODE
#include "MemMap.h"
extern FUNC(Std_ReturnType, CDD_ROUTER_CODE) CDD_RouterTP_CancelTransmit
  (PduIdType CddTxPduId);
#define CDD_ROUTER_STOP_SEC_CODE
#include "MemMap.h"

#define CDD_ROUTER_START_SEC_CODE
#include "MemMap.h"
extern FUNC(Std_ReturnType, CDD_ROUTER_CODE) CDD_RouterTP_CancelReceive
  (CONST(PduIdType, CDD_ROUTER_APPL_DATA) CddRxPduId);
#define CDD_ROUTER_STOP_SEC_CODE
#include "MemMap.h"


#endif /* CDD_ROUTERTP_H */

/*******************************************************************************
**                       End of File                                          **
*******************************************************************************/
