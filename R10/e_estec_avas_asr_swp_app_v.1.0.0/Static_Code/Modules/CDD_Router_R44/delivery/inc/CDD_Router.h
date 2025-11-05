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
**  SRC-MODULE: CDD_Router.h                                                  **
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
** 2.0.1     20-Feb-2025   JH Kim      CP44-16182                             **
** 2.0.0     09-Aug-2024   JH Kim      CP44-3937 [Safety]CDD_Router           **
** 1.1.0     12-Apr-2024   JH Kim      CP44-2229 Commonization of R40,R44     **
** 1.0.2     31-Oct-2022   HieuTM8     CP44-1039                              **
** 1.0.0.1   20-Jun-2022   SMKwon      CP44-125                               **
** 1.0.0.0   05-Jul-2021   Autoever    Initial Version                        **
*******************************************************************************/
#ifndef CDD_ROUTER_H
#define CDD_ROUTER_H
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "CDD_Router_Cfg.h"
#include "CDD_Router_PCTypes.h"
#if (STD_ON == CDD_ROUTER_VARIANT_POSTBUILD_SUPPORT) 
#include "CDD_Router_PBcfg.h"
#endif
#include "CDD_Router_Globals.h"
#include "CDD_RouterIF.h"
#include "CDD_RouterTP.h"
#include "CDD_IPC_IF.h"
#include "CDD_IPC_TP.h"


/*******************************************************************************
**                      Service Id                                            **
*******************************************************************************/
/* Service ID for CDD_Router_Init API */
#define CDD_ROUTER_INIT_SID                          ((uint8)0x00)
/* Service ID for CDD_Router_DeInit API */
#define CDD_ROUTER_UNINIT_SID                        ((uint8)0x01)
/* Service ID for CDD_RouterIF_TxConfirmation API */
#define CDD_ROUTER_IF_TX_CONFIRMATION_SID            ((uint8)0x02)
/* Service ID for CDD_RouterIF_SoAdIfTxConfirmation API */
#define CDD_ROUTER_SOAD_IF_TX_CONFIRMATION_SID       ((uint8)0x03)
/* Service ID for CDD_RouterIF_SoAdIfRxIndication API */
#define CDD_ROUTER_SOADIF_RXINDICATION_SID           ((uint8)0x04)


/* CDD Router Instance Id */
#define  CDD_ROUTER_INSTANCE_ID                      ((uint8)0x00)

/*******************************************************************************
**                      Global Declaration Section                            **
*******************************************************************************/
#if(CDD_ROUTER_MAX_LOWER_IF_TX_PDU_COUNT > CDD_ROUTER_ZERO)
#if(CDD_ROUTER_MAX_UPPER_IF_TX_PDU_COUNT > CDD_ROUTER_ZERO)
#define CDD_ROUTER_CANIF_TXPDU(x) (CDD_Router_GaaLowerIfTxPduInfo[CDD_Router_GaaUpperIfTxPduInfo[x].ddLoTargetPduHandleId].ddTxPduHandleId)
#define CDD_ROUTER_TXPDU_TARGET(x)  (CDD_Router_GaaUpperIfTxPduInfo[x].ddLayerType)
#endif
#endif

/*******************************************************************************
**                      API Declare Section                                   **
*******************************************************************************/
#define CDD_ROUTER_START_SEC_CODE
#include "MemMap.h"
/* Initialization API */
extern FUNC(void, CDD_ROUTER_CODE) CDD_Router_Init(P2CONST(CDD_Router_ConfigType,
  AUTOMATIC, CDD_ROUTER_APPL_CONST) ConfigPtr);

/* De-Initialization API */
extern FUNC(void, CDD_ROUTER_CODE) CDD_Router_DeInit(void);

#define CDD_ROUTER_STOP_SEC_CODE
#include "MemMap.h"

#endif /* CDD_ROUTER_H */

/*******************************************************************************
**                       End of File                                          **
*******************************************************************************/
