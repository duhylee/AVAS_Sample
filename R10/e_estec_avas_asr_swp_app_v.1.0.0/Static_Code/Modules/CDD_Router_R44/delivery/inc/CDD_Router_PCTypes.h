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
**  SRC-MODULE: CDD_Router_PCTypes.h                                          **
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
** 1.1.3     18-Oct-2024   JH Kim      CP44-13986                             **
** 2.0.0     09-Aug-2024   JH Kim      CP44-3937 [Safety]CDD_Router           **
** 1.1.0     12-Apr-2024   JH Kim      CP44-2229 Commonization of R40,R44     **
** 1.0.0.1   20-Jun-2022   SMKwon      CP44-125                               **
** 1.0.0.0   05-Jul-2021   Autoever    Initial Version                        **
*******************************************************************************/

#ifndef CDD_ROUTER_PCTYPES_H
#define CDD_ROUTER_PCTYPES_H

/*******************************************************************************
**                      Version Information                                   **
*******************************************************************************/

/* AUTOSAR Specification Version Information */
#define CDD_ROUTER_PCTYPES_AR_RELEASE_MAJOR_VERSION  4
#define CDD_ROUTER_PCTYPES_AR_RELEASE_MINOR_VERSION  4
#define CDD_ROUTER_PCTYPES_AR_RELEASE_REVISION_VERSION  0

/* Software Version Information */
#define CDD_ROUTER_PCTYPES_SW_MAJOR_VERSION  2
#define CDD_ROUTER_PCTYPES_SW_MINOR_VERSION  0

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "ComStack_Types.h" /* Com Stack Types header file */

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/
/* Variables of the type CddMsgIdType shall be used to store the CDD_IPC Target Address Id */
typedef uint32        CddMsgIdType;
/*******************************************************************************
**               Structure related to Router                                  **
*******************************************************************************/
#define CDD_ROUTER_ZERO                       0

typedef enum
{
  CddComIfUpperLayer,
  CddSoAdIfUpperLayer,
  CddNone,
}Cdd_Router_Layer;

/* Structure for Lower Layer IF Tx PDU */
typedef struct
{
  PduIdType ddTxPduHandleId;
  PduLengthType ddPduLength;
}CDD_Router_LowerIfTxPduInfo;

/* Structure for Lower Layer IF Rx PDU */
typedef struct
{
  PduIdType ddRxPduHandleId;
  PduLengthType ddPduLength;
}CDD_Router_LowerIfRxPduInfo;

/* Structure for Upper Layer IF Tx PDU */
typedef struct
{
  PduIdType ddTxPduHandleId;
  PduLengthType ddPduLength;

  /* PduId used for lower layer data transfer communication */
  PduIdType ddLoTargetPduHandleId;
  Cdd_Router_Layer ddLayerType;
}CDD_Router_UpperIfTxPduInfo;

/* Structure for Upper Layer IF CanTp Tx PDU */
typedef struct
{
  PduIdType ddTxPduHandleId;
  PduLengthType ddPduLength;

  /* PduId used for lower layer data transfer communication */
  PduIdType ddLoTargetPduHandleId;
  Cdd_Router_Layer ddLayerType;
}CDD_Router_UpperCanTpIfTxPduInfo;

/* Structure for Upper Layer TP Rx PDU */
typedef struct
{
  PduIdType ddRxPduHandleId;
  PduLengthType ddPduLength;
}CDD_Router_UpperTpRxPduInfo;

/* Structure for Upper Layer IF Rx PDU */
typedef struct
{
  PduIdType ddRxPduHandleId;
  PduLengthType ddPduLength;
}CDD_Router_UpperIfRxPduInfo;

/* Structure for Upper Layer CanTp IF Rx PDU */
typedef struct
{
  PduIdType ddRxPduHandleId;
  PduLengthType ddPduLength;
}CDD_Router_UpperCanTpIfRxPduInfo;

/* Structure for IPC-If Rx PDU */
typedef struct
{
  PduIdType ddRxPduHandleId;
  PduLengthType ddPduLength;
  CddMsgIdType ddTargetAddressId;
}CDD_IPC_UpperIfRxPduInfo;

/* Structure for IPC-If Tx PDU */
typedef struct
{
  PduIdType ddTxPduHandleId;
  PduLengthType ddPduLength;
  CddMsgIdType ddTargetAddressId;
}CDD_IPC_UpperIfTxPduInfo;

/* Structure for IPC-Tp Rx PDU */
typedef struct
{
  PduIdType ddRxPduHandleId;
  PduLengthType ddPduLength;
  CddMsgIdType ddTargetAddressId;
}CDD_IPC_UpperTpRxPduInfo;

/* Structure for IPC-Tp Tx PDU */
typedef struct
{
  PduIdType ddTxPduHandleId;
  PduLengthType ddPduLength;
  CddMsgIdType ddTargetAddressId;
}CDD_IPC_UpperTpTxPduInfo;


/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/

/* Structure for CDD Router Configuration Type, for one postbuild variant */
typedef struct STagCDD_Router_ConfigType
{
  /*Tx Lower Layer IF PDU Count*/
  CONST(uint16, CDD_ROUTER_CONST) maxLowerIfTxPduCount;
  /*Rx Lower Layer IF PDU Count*/
  CONST(uint16, CDD_ROUTER_CONST) maxLowerIfRxPduCount;
  /*Tx Lower Layer SoAd IF PDU Count*/
  CONST(uint16, CDD_ROUTER_CONST) maxLowerIfSoAdTxPduCount;
  /*Rx Lower Layer SoAd IF PDU Count*/
  CONST(uint16, CDD_ROUTER_CONST) maxLowerIfSoAdRxPduCount;
  /*Tx Upper Layer IF PDU Count*/
  CONST(uint16, CDD_ROUTER_CONST) maxUpperIfTxPduCount;
  /*Rx Upper Layer IF PDU Count*/
  CONST(uint16, CDD_ROUTER_CONST) maxUpperIfRxPduCount;
  /*Rx Upper Layer TP PDU Count*/
  CONST(uint16, CDD_ROUTER_CONST) maxUpperTpRxPduCount;
  /*Tx Upper Layer CanTp If PDU Count*/
  CONST(uint16, CDD_ROUTER_CONST) maxUpperCanTpTxPduCount;
  /*Rx Upper Layer CanTp If PDU Count*/
  CONST(uint16, CDD_ROUTER_CONST) maxUpperCanTpRxPduCount;
  /*IPC Rx Upper Layer IF PDU Count*/
  CONST(uint16, CDD_ROUTER_CONST) maxIpcUpperIfRxPduCount;
  /*IPC Tx Upper Layer IF PDU Count*/
  CONST(uint16, CDD_ROUTER_CONST) maxIpcUpperIfTxPduCount;
  /*IPC Rx Upper Layer TP PDU Count*/
  CONST(uint16, CDD_ROUTER_CONST) maxIpcUpperTpRxPduCount;
  /*IPC Tx Upper Layer TP PDU Count*/
  CONST(uint16, CDD_ROUTER_CONST) maxIpcUpperTpTxPduCount;

  /* Pointer to the array defines the attributes of Tx Lower IF Module I-PDU */
  P2CONST(CDD_Router_LowerIfTxPduInfo, AUTOMATIC, CDD_ROUTER_CONST) pTxLowerIfPduInfo;

  /* Pointer to the array defines the attributes of Rx Lower IF Module I-PDU */
  P2CONST(CDD_Router_LowerIfRxPduInfo, AUTOMATIC, CDD_ROUTER_CONST) pRxLowerIfPduInfo;

  /* Pointer to the array defines the attributes of Tx Lower SoAd IF Module I-PDU */
  P2CONST(CDD_Router_LowerIfTxPduInfo, AUTOMATIC, CDD_ROUTER_CONST) pTxLowerSoAdIfPduInfo;

  /* Pointer to the array defines the attributes of Rx Lower SoAd IF Module I-PDU */
  P2CONST(CDD_Router_LowerIfRxPduInfo, AUTOMATIC, CDD_ROUTER_CONST) pRxLowerSoAdIfPduInfo;

  /* Pointer to the array defines the attributes of Tx Upper IF Module I-PDU */
  P2CONST(CDD_Router_UpperIfTxPduInfo, AUTOMATIC, CDD_ROUTER_CONST) pTxUpperIfPduInfo;

  /* Pointer to the array defines the attributes of Rx Upper IF Module I-PDU */
  P2CONST(CDD_Router_UpperIfRxPduInfo, AUTOMATIC, CDD_ROUTER_CONST) pRxUpperIfPduInfo;

  /* Pointer to the array defines the attributes of Rx Upper TP Module I-PDU */
  P2CONST(CDD_Router_UpperTpRxPduInfo, AUTOMATIC, CDD_ROUTER_CONST) pRxUpperTpPduInfo;

  /* Pointer to the array defines the attributes of Tx Upper CanTp IF Module I-PDU */
  P2CONST(CDD_Router_UpperIfTxPduInfo, AUTOMATIC, CDD_ROUTER_CONST) pUpperCanTpIfTxPduInfo;
              
  /* Pointer to the array defines the attributes of Rx Upper CanTp IF Module I-PDU */
  P2CONST(CDD_Router_UpperIfRxPduInfo, AUTOMATIC, CDD_ROUTER_CONST) pUpperCanTpIfRxPduInfo;

  /* Pointer to the array defines the attributes of IPC Rx Upper If Module I-PDU */
  P2CONST(CDD_IPC_UpperIfRxPduInfo, AUTOMATIC, CDD_ROUTER_CONST) pIpcRxUpperIfPduInfo;

  /* Pointer to the array defines the attributes of IPC Tx Upper If Module I-PDU */
  P2CONST(CDD_IPC_UpperIfTxPduInfo, AUTOMATIC, CDD_ROUTER_CONST) pIpcTxUpperIfPduInfo;

  /* Pointer to the array defines the attributes of IPC Rx Upper TP Module I-PDU */
  P2CONST(CDD_IPC_UpperTpRxPduInfo, AUTOMATIC, CDD_ROUTER_CONST) pIpcRxUpperTpPduInfo;

  /* Pointer to the array defines the attributes of IPC Tx Upper TP Module I-PDU */
  P2CONST(CDD_IPC_UpperTpTxPduInfo, AUTOMATIC, CDD_ROUTER_CONST) pIpcTxUpperTpPduInfo;
} CDD_Router_ConfigType;

#endif /* CDD_ROUTER_PCTYPES_H */
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
