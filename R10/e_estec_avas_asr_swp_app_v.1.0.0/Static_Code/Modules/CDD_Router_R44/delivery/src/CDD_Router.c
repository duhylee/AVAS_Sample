/*******************************************************************************
NOTE : This file is a template code to use CDD_ROUTER. 
User should implement the logic inside of each API.
*******************************************************************************/

/*******************************************************************************
**                                                                            **
**  (C) 2021 HYUNDAI AUTOEVER Co., Ltd.                                       **
**                                                                            **
**  SRC-MODULE: CDD_Router.c                                                  **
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
** 2.0.0_HF1 13-Jun-2025   JH Kim      CP44STD-4516, CP44STD-2293             **
** 2.0.1     20-Feb-2024   JH Kim      CP44-16182                             **
** 2.0.0     24-Oct-2024   NamNT1      CP44-12247, CP44-3937                  **
** 1.1.3     18-Oct-2024   JH Kim      CP44-13990                             **
** 1.1.2     30-Sep-2024   JH Kim      CP44-13426                             **
** 1.1.0     12-Apr-2024   JH Kim      CP44-2229 Commonization of R40,R44     **
** 1.0.3     29-Nov-2022   HieuTM8     CP44-1161                              **
** 1.0.2     31-Oct-2022   HieuTM8     CP44-1039                              **
** 1.0.1.0   08-Sep-2022   HieuTM8     CP44-815                               **
** 1.0.0.1   20-Jun-2022   SMKwon      CP44-125                               **
** 1.0.0.0   05-Jul-2021   Autoever    Initial Version                        **
*******************************************************************************/

/*******************************************************************************
**                      Version Information                                   **
*******************************************************************************/

/* AUTOSAR Specification Version Information */
#define CDD_ROUTER_C_AR_RELEASE_MAJOR_VERSION     4
#define CDD_ROUTER_C_AR_RELEASE_MINOR_VERSION     4
#define CDD_ROUTER_C_AR_RELEASE_REVISION_VERSION  0

/* Software Version Information */
#define CDD_ROUTER_C_SW_MAJOR_VERSION  2
#define CDD_ROUTER_C_SW_MINOR_VERSION  0

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/

#include "CDD_Router.h"
#if ((CDD_ROUTER_MAX_LOWER_IF_TX_PDU_COUNT > 0) || (CDD_ROUTER_MAX_LOWER_IF_RX_PDU_COUNT > 0))
#include "CanIf.h"
#endif
#if ((CDD_ROUTER_MAX_LOWER_SOAD_IF_TX_PDU_COUNT > 0) || (CDD_ROUTER_MAX_LOWER_SOAD_IF_RX_PDU_COUNT > 0))
#include "SoAd.h"
#endif
#if ((CDD_ROUTER_MAX_UPPER_CANTP_IF_TX_PDU_COUNT > 0) || (CDD_ROUTER_MAX_UPPER_CANTP_IF_RX_PDU_COUNT > 0))
#include "CanTp.h"
#endif
#include "Det.h"
/* @CTEC :  Justify and exclude from coverage - Sample code */
#ifdef CDD_ROUTER_ENABLE /* disable sample code */
#include "Rte_CDD_Router_SwComponentType.h"
#endif

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/

#define CDD_ROUTER_START_SEC_CODE
#include "MemMap.h"
/*******************************************************************************
** Function Name        : CDD_Router_Init                                     **
**                                                                            **
** Service ID           : 0x00                                                **
**                                                                            **
** Description          : Performs complete initialization of the CDD_Router  **
**                        Module.                                             **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : ConfigPtr                                           **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        CDD_Router_InitStatus                               **
**                        CDD_Router_ConfigPtr                                **
**                                                                            **
**                        Function(s) invoked : Det_ReportError               **
*******************************************************************************/
/* Initialization API to support either pre-compile or post-build selectable configure */
FUNC(void, CDD_ROUTER_CODE) CDD_Router_Init(P2CONST(CDD_Router_ConfigType,
  AUTOMATIC, CDD_ROUTER_APPL_CONST) ConfigPtr)
{
  /* Check initialization status of CDD Router */
  if (CDD_ROUTER_UNINITIALIZED == CDD_Router_InitStatus) {
     /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
    #if (CDD_ROUTER_VARIANT_POSTBUILD_SUPPORT == STD_ON)
      /* Module is uninitialized */
      if (NULL_PTR != ConfigPtr)
      {
        /* Assign module configuration to global pointer */
        CDD_Router_ConfigPtr = ConfigPtr;
        /* Update the initialization status to initialized*/
        CDD_Router_InitStatus = CDD_ROUTER_INITIALIZED;
      }
      else
      {
          /* Raise DET error */
          /* Report to DET  */
          (void)(Det_ReportError(CDD_ROUTER_MODULE_ID, CDD_ROUTER_INSTANCE_ID, CDD_ROUTER_INIT_SID,
            CDD_ROUTER_E_NULL_PTR));
      }
    #else
      /* in case of Pre-Compile variant, ConfigPtr is allowed to be NULL */
      /* @Trace: SRS_BSW_00414 */
      CDD_ROUTER_UNUSED(ConfigPtr);
      /* Assign predefined pre-compile module configuration to global pointer */
      CDD_Router_ConfigPtr = &CDD_Router_Config;

      /* Update the initialization status to initialized*/
      CDD_Router_InitStatus = CDD_ROUTER_INITIALIZED;
    #endif
  } else {
    (void)0;
    /* CDD Router already init, skip */
  }
}
#define CDD_ROUTER_STOP_SEC_CODE
#include "MemMap.h"

#define CDD_ROUTER_START_SEC_CODE
#include "MemMap.h"
/*******************************************************************************
** Function Name        : CDD_Router_DeInit                                   **
**                                                                            **
** Service ID           : 0x01                                                **
**                                                                            **
** Description          : Performs complete de-initialization of the          **
**                        CDD_Router Module.                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        CDD_Router_InitStatus                               **
**                        CDD_Router_ConfigPtr                                **
**                                                                            **
**                        Function(s) invoked : None                          **
*******************************************************************************/
/* De-Initialization API to support either pre-compile or post-build selectable configure */
FUNC(void, CDD_ROUTER_CODE) CDD_Router_DeInit(void)
{
  /* Assign predefined pre-compile module configuration to global pointer */
  CDD_Router_ConfigPtr = NULL_PTR;
  
  /* Update the initialization status to un-initialized*/
  CDD_Router_InitStatus = CDD_ROUTER_UNINITIALIZED;
}
#define CDD_ROUTER_STOP_SEC_CODE
#include "MemMap.h"


#ifndef CDD_ROUTER_TEST
#define CDD_ROUTER_TEST
/*This function is provided as a sample.
Purpose: Forward Tx Confirmation from Canif to Upper Layer Module
It can be deleted at the user's judgment*/
#if (CDD_ROUTER_MAX_LOWER_IF_TX_PDU_COUNT > 0)
/*******************************************************************************
** Function Name        : CDD_RouterIF_TxConfirmation                         **
**                                                                            **
** Service ID           : 0x02                                                **
**                                                                            **
** Description          : This API is called when the transmission            **
**                        is completed by a transmission request to CanIf     **
**                        This function is used by user.                      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : No Re-entrancy                                      **
**                                                                            **
** Input Parameters     : CddTxPduId                                          **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Based on user decision.       **
**                        Function(s) invoked : Based on user decision.       **
*******************************************************************************/
#define CDD_ROUTER_START_SEC_CODE
#include "MemMap.h"
FUNC(void, CDD_ROUTER_CODE) CDD_RouterIF_TxConfirmation(
  PduIdType CddTxPduId
  #if (CDD_Router_R44_SUPPORT == STD_ON)
  , Std_ReturnType result
  #endif
)
{
  /* @CTEC :  Justify and exclude from coverage - Sample code */
  #ifdef CDD_ROUTER_ENABLE /* disable sample code */
  if(CddTxPduId < (PduIdType)CDD_ROUTER_MAX_LOWER_IF_TX_PDU_COUNT)  
  {
    if(CddTxPduId == CDD_Router_LowerIfTxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/)
    {
      #if (CDD_Router_R44_SUPPORT == STD_ON)
      /* Confirmation process for PduR Module in R44 Environment*/
      PduR_CDD_RouterIFTxConfirmation((PduIdType)CDD_Router_GaaUpperIfTxPduInfo
      [CDD_Router_UpperIfTxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/].ddTxPduHandleId, result);
      #else
      /* Confirmation process for PduR Module in R40 Environment*/
      PduR_CDD_RouterIFTxConfirmation((PduIdType)CDD_Router_GaaUpperIfTxPduInfo
      [CDD_Router_UpperIfTxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/].ddTxPduHandleId);
      #endif

    }
    else if(CddTxPduId == CDD_Router_LowerIfTxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/)
    {
      #if (CDD_Router_R44_SUPPORT == STD_ON)
      /* Confirmation process for PduR Module in R44 Environment*/
      PduR_CDD_RouterIFTxConfirmation((PduIdType)CDD_Router_GaaUpperIfTxPduInfo
      [CDD_Router_UpperIfTxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/].ddTxPduHandleId, result);
      #else
      /* Confirmation process for PduR Module in R40 Environment*/
      PduR_CDD_RouterIFTxConfirmation((PduIdType)CDD_Router_GaaUpperIfTxPduInfo
      [CDD_Router_UpperIfTxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/].ddTxPduHandleId);
      #endif
    }
    else if(CddTxPduId == CDD_Router_LowerIfTxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/)
    {
      #if (CDD_Router_R44_SUPPORT == STD_ON)
      /* Confirmation process for CanTp Module in R44 Environment */
      CanTp_TxConfirmation((PduIdType)CDD_Router_GaaUpperCanTpIfTxPduInfo
      [CDD_Router_UpperIfTxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/].ddTxPduHandleId, result);
      #else
      /* Confirmation process for CanTp Module in R40 Environment*/
      CanTp_TxConfirmation((PduIdType)CDD_Router_GaaUpperCanTpIfTxPduInfo
      [CDD_Router_UpperIfTxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/].ddTxPduHandleId);
      #endif
    }
    else
    {
      /* Discard */
    }
  }
  else
  {
    /* Error handling */
  }
  #endif
  CDD_ROUTER_UNUSED(CddTxPduId);
  CDD_ROUTER_UNUSED(result);
}
#define CDD_ROUTER_STOP_SEC_CODE
#include "MemMap.h"
#endif  //CDD_ROUTER_MAX_LOWER_IF_TX_PDU_COUNT > 0



/*This function is provided as a sample.
Purpose: Forward Tx Confirmation from SoAd to Upper Layer Module
It can be deleted at the user's judgment*/
#if (CDD_ROUTER_MAX_LOWER_SOAD_IF_TX_PDU_COUNT > 0)
/*******************************************************************************
** Function Name        : CDD_RouterIF_SoAdIfTxConfirmation                   **
**                                                                            **
** Service ID           : 0x03                                                **
**                                                                            **
** Description          : This API is called when the transmission            **
**                        is completed by a transmission request to SoAd.     **
**                        This function is used by user.                      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : No Re-entrancy                                      **
**                                                                            **
** Input Parameters     : CddTxPduId                                          **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Based on user decision.       **
**                        Function(s) invoked : Based on user decision.       **
*******************************************************************************/
#define CDD_ROUTER_START_SEC_CODE
#include "MemMap.h"
FUNC(void, CDD_ROUTER_CODE) CDD_RouterIF_SoAdIfTxConfirmation(
  PduIdType CddTxPduId
  #if (CDD_Router_R44_SUPPORT == STD_ON)
  , Std_ReturnType result
  #endif
)
{
  /* @CTEC :  Justify and exclude from coverage - Sample code */
  #ifdef CDD_ROUTER_ENABLE /* disable sample code */
  if(CddTxPduId < (PduIdType)CDD_ROUTER_MAX_LOWER_SOAD_IF_TX_PDU_COUNT)  
  {
    if(CddTxPduId == CDD_Router_LowerSoAdIfTxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/)
    {
      #if (CDD_Router_R44_SUPPORT == STD_ON)
      /* Confirmation process for PduR Module */
      PduR_CDD_RouterIFTxConfirmation((PduIdType)CDD_Router_GaaUpperIfTxPduInfo
      [CDD_Router_UpperIfTxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/].ddTxPduHandleId, result);
      #else
      /* Confirmation process for PduR Module */
      PduR_CDD_RouterIFTxConfirmation((PduIdType)CDD_Router_GaaUpperIfTxPduInfo
      [CDD_Router_UpperIfTxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/].ddTxPduHandleId);
      #endif
    }
    else if(CddTxPduId == CDD_Router_LowerSoAdIfTxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/)
    {
      #if (CDD_Router_R44_SUPPORT == STD_ON)
      /* Confirmation process for PduR Module */
      PduR_CDD_RouterIFTxConfirmation((PduIdType)CDD_Router_GaaUpperIfTxPduInfo
      [CDD_Router_UpperIfTxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/].ddTxPduHandleId, result);
      #else
      /* Confirmation process for PduR Module */
      PduR_CDD_RouterIFTxConfirmation((PduIdType)CDD_Router_GaaUpperIfTxPduInfo
      [CDD_Router_UpperIfTxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/].ddTxPduHandleId);
      #endif
    }
    else
    {
      /* Discard */
    }
  }
  else
  {
    /* Error handling */
  }
  #endif
  CDD_ROUTER_UNUSED(CddTxPduId);
  CDD_ROUTER_UNUSED(result);
}
#define CDD_ROUTER_STOP_SEC_CODE
#include "MemMap.h"
#endif  //(CDD_ROUTER_MAX_LOWER_SOAD_IF_TX_PDU_COUNT >0)

/*This function is provided as a sample.
Purpose: Forward Transmit from PduR to lower layer module
It can be deleted at the user's judgment*/
#if ((CDD_ROUTER_MAX_LOWER_IF_TX_PDU_COUNT > 0) || (CDD_ROUTER_MAX_LOWER_SOAD_IF_TX_PDU_COUNT > 0))
/*******************************************************************************
** Function Name        : CDD_RouterIF_Transmit                               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This API is called when PduR request a transmission **
**                        to CDD Router. This function is used by user.       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : No Re-entrancy                                      **
**                                                                            **
** Input Parameters     : CddTxPduId, PduInfoPtr                              **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : E_OK, E_NOT_OK                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Based on user decision.       **
**                        Function(s) invoked : Based on user decision.       **
*******************************************************************************/
#define CDD_ROUTER_START_SEC_CODE
#include "MemMap.h"
FUNC(Std_ReturnType, CDD_ROUTER_CODE) CDD_RouterIF_Transmit(PduIdType CddTxPduId, 
  P2CONST(PduInfoType, AUTOMATIC, CDD_ROUTER_APPL_DATA)PduInfoPtr)
{
  Std_ReturnType Ldd_ReturnValue = E_NOT_OK;
  /* @CTEC :  Justify and exclude from coverage - Sample code */
  #ifdef CDD_ROUTER_ENABLE /* disable sample code */   
  if(CddTxPduId < CDD_ROUTER_MAX_UPPER_IF_TX_PDU_COUNT)
  {
    if(CddTxPduId == CDD_Router_UpperIfTxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/)
    {
      Ldd_ReturnValue = CanIf_Transmit((PduIdType)CDD_Router_GaaLowerIfTxPduInfo
        [CDD_Router_LowerIfTxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/]
        .ddTxPduHandleId, PduInfoPtr);
    }
    else if(CddTxPduId == CDD_Router_UpperIfTxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/)
    {
      Ldd_ReturnValue = SoAdIf_Transmit((PduIdType)CDD_Router_GaaLowerSoAdIfTxPduInfo
        [CDD_Router_LowerSoAdIfTxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/]
        .ddTxPduHandleId, PduInfoPtr);
    }
    else
    {
      /* Discard */
    }
  }
  else
  {
    /* Error handling */
  }
  /* If you configure 'CddIfUpperLayerPduRef', then you can use below sample code 
   * /AUTRON/Cdd/CddComStackContribution/CddPduRLowerLayerContribution/CddPduRLowerLayerTxPdu/CddIfUpperLayerPduRef 
   */
  if(CddTxPduId < CDD_ROUTER_MAX_UPPER_IF_TX_PDU_COUNT)
  {
    if (CDD_Router_GaaUpperIfTxPduInfo[CddTxPduId].ddLayerType == CddComIfUpperLayer)
    {
      #if (CDD_ROUTER_MAX_LOWER_IF_TX_PDU_COUNT > 0)
      Ldd_ReturnValue = CanIf_Transmit((PduIdType)(CDD_Router_GaaLowerIfTxPduInfo[
      CDD_Router_GaaUpperIfTxPduInfo[CddTxPduId].ddLoTargetPduHandleId].ddTxPduHandleId), PduInfoPtr);
      #endif
    }
    else 
    {
      #if (CDD_ROUTER_MAX_LOWER_SOAD_IF_TX_PDU_COUNT > 0)
      Ldd_ReturnValue = SoAd_IfTransmit((PduIdType)(CDD_Router_GaaLowerIfTxPduInfo[
      CDD_Router_GaaUpperIfTxPduInfo[CddTxPduId].ddLoTargetPduHandleId].ddTxPduHandleId), PduInfoPtr);
      #endif
    }
  }
  #endif

  CDD_ROUTER_UNUSED(CddTxPduId);
  CDD_ROUTER_UNUSED(PduInfoPtr);
  return Ldd_ReturnValue;
}
#define CDD_ROUTER_STOP_SEC_CODE
#include "MemMap.h"
#endif



/*This function is provided as a sample.
Purpose: Forward Transmit from CanTp to lower layer module
It can be deleted at the user's judgment*/
#if (CDD_ROUTER_MAX_UPPER_CANTP_IF_TX_PDU_COUNT > 0)
/*******************************************************************************
** Function Name        : CDD_RouterIF_CanTpTransmit                          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : The API called when a request to transmit Tx Pdu    **
**                        is made from CanTP module to CDD Router.            **
**                        This function is used by user.                      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : No Re-entrancy                                      **
**                                                                            **
** Input Parameters     : CddTxPduId, PduInfoPtr                              **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : E_OK, E_NOT_OK                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Based on user decision.       **
**                        Function(s) invoked : Based on user decision.       **
*******************************************************************************/
#define CDD_ROUTER_START_SEC_CODE
#include "MemMap.h"
FUNC(Std_ReturnType, CDD_ROUTER_CODE) CDD_RouterIF_CanTpTransmit(PduIdType CddTxPduId, 
  P2CONST(PduInfoType, AUTOMATIC, CDD_ROUTER_APPL_DATA)PduInfoPtr)
{
  Std_ReturnType Ldd_ReturnValue = E_NOT_OK;
  /* @CTEC :  Justify and exclude from coverage - Sample code */
  #ifdef CDD_ROUTER_ENABLE /* disable sample code */  
  if(CddTxPduId < CDD_ROUTER_MAX_UPPER_IF_TX_PDU_COUNT)
  {
    if(CddTxPduId == CDD_Router_UpperIfTxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/)
    {
      Ldd_ReturnValue = CanIf_Transmit((PduIdType)CDD_Router_GaaLowerIfTxPduInfo
        [CDD_Router_LowerIfTxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/]
        .ddTxPduHandleId, PduInfoPtr);
    }
    else
    {
      /* Discard */
    }
  }
  else
  {
    /* Error handling */
  }
  /* If you configure 'CddIfUpperLayerPduRef' in 'CddIfUpperLayerPduRef of 'CddCanTpLowerLayerTxPdu',
     then you can use below sample code 
   * /AUTRON/Cdd/CddComStackContribution/CddCanTpLowerLayerContribution/CddCanTpLowerLayerTxPdu/CddIfUpperLayerPduRef 
   */
  #if(CDD_ROUTER_MAX_UPPER_CANTP_IF_TX_PDU_COUNT > 0)
  if(CddTxPduId < CDD_ROUTER_MAX_UPPER_CANTP_IF_TX_PDU_COUNT)
  {
    #if(CDD_ROUTER_MAX_LOWER_IF_TX_PDU_COUNT > 0)
    if (CDD_Router_GaaUpperCanTpIfTxPduInfo[CddTxPduId].ddLayerType == CddComIfUpperLayer)
    {
      Ldd_ReturnValue = CanIf_Transmit((PduIdType)(CDD_Router_GaaLowerIfTxPduInfo[
      CDD_Router_GaaUpperCanTpIfTxPduInfo[CddTxPduId].ddLoTargetPduHandleId].ddTxPduHandleId), PduInfoPtr);
    }
    #endif /* #if(CDD_ROUTER_MAX_LOWER_IF_TX_PDU_COUNT > 0) */
  }
  #endif /* #if(CDD_ROUTER_MAX_UPPER_CANTP_IF_TX_PDU_COUNT > 0) */
  #endif /* #if 0 */

  CDD_ROUTER_UNUSED(CddTxPduId);
  CDD_ROUTER_UNUSED(PduInfoPtr);

  return Ldd_ReturnValue;
}
#define CDD_ROUTER_STOP_SEC_CODE
#include "MemMap.h"
#endif  // #if ((CDD_ROUTER_MAX_LOWER_IF_TX_PDU_COUNT > 0) || (CDD_ROUTER_MAX_LOWER_SOAD_IF_TX_PDU_COUNT >0))



/*This function is provided as a sample.
Purpose: Forward RxIndication from CanIf to upper layer module
It can be deleted at the user's judgment*/
#if (CDD_ROUTER_MAX_LOWER_IF_RX_PDU_COUNT > 0)
/*******************************************************************************
** Function Name        : CDD_RouterIF_RxIndication                           **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This API is called by CanIf to deliver              **
**                        the data received. This function is used by user.   **
**                                                                            **
** Sync/Async           : Synchronous.                                        **
**                                                                            **
** Re-entrancy          : No Re-entrancy                                      **
**                                                                            **
** Input Parameters     : CddRxPduId, PduInfoPtr                              **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Based on user decision.       **
**                        Function(s) invoked : Based on user decision.       **
*******************************************************************************/
#define CDD_ROUTER_START_SEC_CODE
#include "MemMap.h"
FUNC(void, CDD_ROUTER_CODE) CDD_RouterIF_RxIndication(PduIdType CddRxPduId, 
  P2CONST(PduInfoType, AUTOMATIC, CDD_ROUTER_APPL_DATA)PduInfoPtr)
{
  /* @CTEC :  Justify and exclude from coverage - Sample code */
  #ifdef CDD_ROUTER_ENABLE /* disable sample code */
  Std_ReturnType Ldd_ReturnValue = E_NOT_OK;
  PduLengthType TpLength = 0;
  #if(STD_ON == CDD_Router_R44_SUPPORT)
  Std_ReturnType StdResult = E_NOT_OK;
  #else
  NotifResultType NotiResult = NTFRSLT_E_NOT_OK;
  #endif
  PduInfoType LddPduInfo;
  if(CddRxPduId == CDD_Router_LowerIfRxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/)
  {
    /* IF message handling */
    /* It is possible to transmit the PDU via CanIf/SoAd module directly(Sample1), but we do not recommend to use this gateway.*/
    /* For using functioniality of PduR module, we recomment to deliver received PDU to PduR module by using PduR_CDD_RouterIFRxIndication function(Sample2) */
    /* Sample 1 */
    Ldd_ReturnValue = CanIf_Transmit((PduIdType)CDD_Router_GaaLowerIfTxPduInfo
      [CDD_Router_LowerIfTxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/]
      .ddTxPduHandleId, PduInfoPtr);

    /* Sample 2 */
    PduR_CDD_RouterIFRxIndication((PduIdType)CDD_Router_GaaUpperIfRxPduInfo
      [CDD_Router_UpperIfRxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/]
      .ddRxPduHandleId, PduInfoPtr);
  }
  else if(CddRxPduId == CDD_Router_LowerIfRxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/)
  {
    /* TP message handling */

    /* Sample for handling 0x7DF message CDD_RouterTP -> PduR -> Dcm */
    LddPduInfo.SduLength = PduInfoPtr->SduDataPtr[0];
    LddPduInfo.SduDataPtr = (PduInfoPtr->SduDataPtr + 1);

    #if ((STD_ON == CDD_Router_START_OF_RECPT_FOUR_ONE_ONE) || (STD_ON == CDD_Router_R44_SUPPORT))
    if(BUFREQ_OK == PduR_CDD_RouterTPStartOfReception(
      (PduIdType)CDD_Router_GaaUpperTpRxPduInfo
      [CDD_Router_UpperTpRxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/].ddRxPduHandleId,
      (PduInfoType*)&LddPduInfo, LddPduInfo.SduLength, (PduLengthType*)&TpLength))
    {
      if(BUFREQ_OK == PduR_CDD_RouterTPCopyRxData(
        (PduIdType)CDD_Router_GaaUpperTpRxPduInfo
        [CDD_Router_UpperTpRxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/]
        .ddRxPduHandleId, &LddPduInfo, (PduLengthType*)&TpLength))
      {
        #if(STD_ON == CDD_Router_R44_SUPPORT)
        StdResult = E_OK;
        #else
        NotiResult = NTFRSLT_OK;
        #endif
      }
    }    
    #else
    if(BUFREQ_OK == PduR_CDD_RouterTPStartOfReception(
      (PduIdType)CDD_Router_GaaUpperTpRxPduInfo
      [CDD_Router_UpperTpRxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/].ddRxPduHandleId,
      LddPduInfo.SduLength, (PduLengthType*)&TpLength))
    {
      if(BUFREQ_OK == PduR_CDD_RouterTPCopyRxData(
        (PduIdType)CDD_Router_GaaUpperTpRxPduInfo
        [CDD_Router_UpperTpRxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/]
        .ddRxPduHandleId, &LddPduInfo, (PduLengthType*)&TpLength))
      {
        #if(STD_ON == CDD_Router_R44_SUPPORT)
        StdResult = E_OK;
        #else
        NotiResult = NTFRSLT_OK;
        #endif
      }
    }
    #endif /* (STD_ON == CDD_Router_START_OF_RECPT_FOUR_ONE_ONE || STD_ON == CDD_Router_R44_SUPPORT) */
    #if(STD_ON == CDD_Router_R44_SUPPORT)
    PduR_CDD_RouterTPRxIndication(
      (PduIdType)CDD_Router_GaaUpperTpRxPduInfo
      [CDD_Router_UpperTpRxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/]
      .ddRxPduHandleId, StdResult);
    #else
    PduR_CDD_RouterTPRxIndication(
      (PduIdType)CDD_Router_GaaUpperTpRxPduInfo
      [CDD_Router_UpperTpRxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/]
      .ddRxPduHandleId, NotiResult);
    #endif // (STD_ON == CDD_Router_R44_SUPPORT)

    /* Sample for handling 0x7DF message CDD_RouterIF -> PduR -> CanIf */
    PduR_CDD_RouterIFRxIndication((PduIdType)CDD_Router_GaaUpperIfRxPduInfo
      [CDD_Router_UpperIfRxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/]
      .ddRxPduHandleId, PduInfoPtr);
  }
  else if((CddRxPduId == CDD_Router_LowerIfRxPduId_XXXXXXXX) || (CddRxPduId == CDD_Router_LowerIfRxPduId_XXXXXXXX)/*Use MACRO which defined in CDD_Router_Cfg.h*/)
  {
    /* N : 1 Gateway handling */
    
    /* Sample for report gateway status to application */
    Rte_Call_CDDRoutingGroupHandlingClientServerInterface_CDD_RouterRequestMode(PDU_ID, PDU_STATUS);

    /* Sample for normal gateway status to application */
    PduR_CDD_RouterIFRxIndication((PduIdType)CDD_Router_GaaUpperIfRxPduInfo
      [CDD_Router_UpperIfRxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/]
      .ddRxPduHandleId, PduInfoPtr);
  }
  else if(CddRxPduId == CDD_Router_LowerIfRxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/)
  {
    /* CanTp IF message handling */

    /* Call CanTp_RxIndication */
    CanTp_RxIndication((PduIdType)CDD_Router_GaaUpperCanTpIfRxPduInfo
    [CDD_Router_UpperIfRxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/]
    .ddRxPduHandleId, PduInfoPtr);

  }
  else
  {
    
    /* Error handling */  
  }
  #endif
  CDD_ROUTER_UNUSED(CddRxPduId);
  CDD_ROUTER_UNUSED(PduInfoPtr);
}  
#define CDD_ROUTER_STOP_SEC_CODE
#include "MemMap.h"
#endif  //(CDD_ROUTER_MAX_LOWER_IF_RX_PDU_COUNT > 0)


/*This function is provided as a sample.
Purpose: Forward RxIndication from SoAd to upper layer module
It can be deleted at the user's judgment*/
#if (CDD_ROUTER_MAX_LOWER_SOAD_IF_RX_PDU_COUNT > 0)
/*******************************************************************************
** Function Name        : CDD_RouterIF_SoAdIfRxIndication                     **
**                                                                            **
** Service ID           : 0x04                                                **
**                                                                            **
** Description          : This API is called by SoAd to deliver               **
**                        the data received. This function is used by user.   **
**                                                                            **
** Sync/Async           : synchronous.                                        **
**                                                                            **
** Re-entrancy          : No Re-entrancy                                      **
**                                                                            **
** Input Parameters     : CddRxPduId, PduInfoPtr                              **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Based on user decision.       **
**                        Function(s) invoked : Based on user decision.       **
*******************************************************************************/
#define CDD_ROUTER_START_SEC_CODE
#include "MemMap.h"
FUNC(void, CDD_ROUTER_CODE) CDD_RouterIF_SoAdIfRxIndication(PduIdType CddRxPduId, 
  P2CONST(PduInfoType, AUTOMATIC, CDD_ROUTER_APPL_DATA)PduInfoPtr)
{
  /* @CTEC :  Justify and exclude from coverage - Sample code */
  #ifdef CDD_ROUTER_ENABLE /* disable sample code */
  Std_ReturnType Ldd_ReturnValue = E_NOT_OK;
  PduLengthType TpLength = 0;
  NotifResultType NotiResult = NTFRSLT_E_NOT_OK;
  PduInfoType LddPduInfo;
  if(CddRxPduId == CDD_Router_LowerSoAdIfRxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/)
  {
    /* IF message handling */
    /* It is possible to transmit the PDU via CanIf/SoAd module directly(Sample1), but we do not recommend to use this gateway.*/
    /* For using functioniality of PduR module, we recomment to deliver received PDU to PduR module by using PduR_CDD_RouterIFRxIndication function(Sample2) */
    /* Sample 1 */
    Ldd_ReturnValue = SoAdIf_Transmit((PduIdType)CDD_Router_GaaLowerSoAdIfTxPduInfo
        [CDD_Router_LowerSoAdIfTxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/]
        .ddTxPduHandleId, PduInfoPtr);

    /* Sample 2 */
    PduR_CDD_RouterIFRxIndication((PduIdType)CDD_Router_GaaUpperIfRxPduInfo
      [CDD_Router_UpperIfRxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/]
      .ddRxPduHandleId, PduInfoPtr);
  }
  else if((CddRxPduId == CDD_Router_LowerSoAdIfRxPduId_XXXXXXXX) || (CddRxPduId == CDD_Router_LowerSoAdIfRxPduId_XXXXXXXX)/*Use MACRO which defined in CDD_Router_Cfg.h*/)
  {
    /* N : 1 Gateway handling */
    
    /* Sample for report gateway status to application */
    Rte_Call_CDDRoutingGroupHandlingClientServerInterface_CDD_RouterRequestMode(PDU_ID, PDU_STATUS);

    /* Sample for normal gateway status to application */
    PduR_CDD_RouterIFRxIndication((PduIdType)CDD_Router_GaaUpperIfRxPduInfo
      [CDD_Router_UpperIfRxPduId_XXXXXXXX/*Use MACRO which defined in CDD_Router_Cfg.h*/]
      .ddRxPduHandleId, PduInfoPtr);
  }
  else
  {
    
    /* Error handling */  
  }
  #endif
  CDD_ROUTER_UNUSED(CddRxPduId);
  CDD_ROUTER_UNUSED(PduInfoPtr);
}  
#define CDD_ROUTER_STOP_SEC_CODE
#include "MemMap.h"
#endif  //(CDD_ROUTER_MAX_LOWER_SOAD_IF_RX_PDU_COUNT > 0)




/*This function is provided as a sample.
Purpose: Forward Transmit from PduR to lower layer module
It can be deleted at the user's judgment*/
#if (CDD_ROUTER_MAX_IPC_IF_TX_PDU_COUNT > 0)
/*******************************************************************************
** Function Name        : CDD_IPC_IF_Transmit                                 **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This API is called by PduR to request transmission  **
**                        This function is used by user.                      **
**                                                                            **
** Sync/Async           : synchronous.                                        **
**                                                                            **
** Re-entrancy          : No Re-entrancy                                      **
**                                                                            **
** Input Parameters     : CddTxPduId, PduInfoPtr                              **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : E_OK, E_NOT_OK                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Based on user decision.       **
**                        Function(s) invoked : Based on user decision.       **
*******************************************************************************/
#define CDD_ROUTER_START_SEC_CODE
#include "MemMap.h"
FUNC(Std_ReturnType, CDD_ROUTER_CODE) CDD_IPC_IF_Transmit(PduIdType CddTxPduId,
  P2CONST(PduInfoType, AUTOMATIC, CDD_ROUTER_APPL_DATA)PduInfoPtr)
{
  Std_ReturnType Ldd_ReturnValue = E_NOT_OK;

  CDD_ROUTER_UNUSED(CddTxPduId);
  CDD_ROUTER_UNUSED(PduInfoPtr);

  return Ldd_ReturnValue;
}
#define CDD_ROUTER_STOP_SEC_CODE
#include "MemMap.h"
#endif  //(CDD_ROUTER_MAX_IPC_IF_TX_PDU_COUNT > 0)



/*This function is provided as a sample.
Purpose: Forward Tx Confirmation from IPC IF to Upper Layer Module
It can be deleted at the user's judgment*/
#if (CDD_ROUTER_MAX_IPC_IF_TX_PDU_COUNT > 0)
/*******************************************************************************
** Function Name        : CDD_IPC_IF_TxConfirmation                           **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This API is called when the transmission            **
**                        is completed by a transmission request to IPC IF    **
**                        This function is used by user.                      **
**                                                                            **
** Sync/Async           : synchronous.                                        **
**                                                                            **
** Re-entrancy          : No Re-entrancy                                      **
**                                                                            **
** Input Parameters     : CddTxPduId                                          **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Based on user decision.       **
**                        Function(s) invoked : Based on user decision.       **
*******************************************************************************/
#define CDD_ROUTER_START_SEC_CODE
#include "MemMap.h"
FUNC(void, CDD_ROUTER_CODE) CDD_IPC_IF_TxConfirmation(
  PduIdType CddTxPduId
  #if (CDD_Router_R44_SUPPORT == STD_ON)
  , Std_ReturnType result
  #endif
)
{
  CDD_ROUTER_UNUSED(CddTxPduId);
  #if (CDD_Router_R44_SUPPORT == STD_ON)
  CDD_ROUTER_UNUSED(result);
  #endif
}
#define CDD_ROUTER_STOP_SEC_CODE
#include "MemMap.h"
#endif  //(CDD_ROUTER_MAX_IPC_IF_TX_PDU_COUNT > 0)



/*This function is provided as a sample.
Purpose: Forward Transmit TP message from PduR to lower layer module
It can be deleted at the user's judgment*/
#if (CDD_ROUTER_MAX_IPC_TP_TX_PDU_COUNT > 0)
/*******************************************************************************
** Function Name        : CDD_IPC_TP_Transmit                                 **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This API is called by PduR to request               **
**                        TP transmission. This function is used by user.     **
**                                                                            **
** Sync/Async           : synchronous.                                        **
**                                                                            **
** Re-entrancy          : No Re-entrancy                                      **
**                                                                            **
** Input Parameters     : CddTxPduId, PduInfoPtr                              **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : E_OK, E_NOT_OK                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Based on user decision.       **
**                        Function(s) invoked : Based on user decision.       **
*******************************************************************************/
#define CDD_ROUTER_START_SEC_CODE
#include "MemMap.h"
FUNC(Std_ReturnType, CDD_ROUTER_CODE) CDD_IPC_TP_Transmit(PduIdType CddTxPduId,
  P2CONST(PduInfoType, AUTOMATIC, CDD_ROUTER_APPL_DATA)PduInfoPtr)
{
  Std_ReturnType Ldd_ReturnValue = E_NOT_OK;

  CDD_ROUTER_UNUSED(CddTxPduId);
  CDD_ROUTER_UNUSED(PduInfoPtr);

  return Ldd_ReturnValue;
}
#define CDD_ROUTER_STOP_SEC_CODE
#include "MemMap.h"
#endif //(CDD_ROUTER_MAX_IPC_TP_TX_PDU_COUNT > 0)



/*This function is provided as a sample.
Purpose: Forward Tx Confirmation from IPC TP to Upper Layer Module
It can be deleted at the user's judgment*/
#if (CDD_ROUTER_MAX_IPC_TP_TX_PDU_COUNT > 0)
/*******************************************************************************
** Function Name        : CDD_IPC_TP_TxConfirmation                           **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This API is called when the transmission            **
**                        is completed by a transmission request to IPC TP    **
**                        This function is used by user.                      **
**                                                                            **
** Sync/Async           : synchronous.                                        **
**                                                                            **
** Re-entrancy          : No Re-entrancy                                      **
**                                                                            **
** Input Parameters     : CddTxPduId                                          **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Based on user decision.       **
**                        Function(s) invoked : Based on user decision.       **
*******************************************************************************/
#define CDD_ROUTER_START_SEC_CODE
#include "MemMap.h"
FUNC(void, CDD_ROUTER_CODE) CDD_IPC_TP_TxConfirmation(
  PduIdType CddTxPduId
  #if (CDD_Router_R44_SUPPORT == STD_ON)
  , Std_ReturnType result
  #endif
)
{
  CDD_ROUTER_UNUSED(CddTxPduId);
  #if (CDD_Router_R44_SUPPORT == STD_ON)
  CDD_ROUTER_UNUSED(result);
  #endif
}
#define CDD_ROUTER_STOP_SEC_CODE
#include "MemMap.h"
#endif //(CDD_ROUTER_MAX_IPC_TP_TX_PDU_COUNT > 0)


/*This function is provided as a sample.
Purpose: Forward RxIndication from IPC Driver to upper layer module
It can be deleted at the user's judgment*/
#if ((CDD_ROUTER_MAX_IPC_IF_RX_PDU_COUNT > 0) || (CDD_ROUTER_MAX_IPC_TP_RX_PDU_COUNT > 0))
/*******************************************************************************
** Function Name        : CDD_IPC_RxIndication                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This API is called by IPC Driver to deliver         **
**                        the data received. This function is used by user.   **
**                                                                            **
** Sync/Async           : synchronous.                                        **
**                                                                            **
** Re-entrancy          : No Re-entrancy                                      **
**                                                                            **
** Input Parameters     : DataPtr                                             **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Based on user decision.       **
**                        Function(s) invoked : Based on user decision.       **
*******************************************************************************/
#define CDD_ROUTER_START_SEC_CODE
#include "MemMap.h"
FUNC(void, CDD_ROUTER_CODE) CDD_IPC_RxIndication(
  P2CONST(uint8, AUTOMATIC, CDD_ROUTER_APPL_DATA)DataPtr)
{
  /* @CTEC :  Justify and exclude from coverage - Sample code */
  #ifdef CDD_ROUTER_ENABLE    
  /* Process Data Format and Make Pdu
   * If DataPtr is formed 2B-ID, 2B-Length and Data
   */
  PduInfoType LddPduPtr;
  uint8 LucData[64];
  uint8 loop;

  /* User should get Id and DataLength, Below is just example */
  CddMsgIdType LusTargetId = 0x17ff07DF;
  PduLengthType LusDataLength = 0x00FF;
  PduIdType LusUpperLayerPduHandleId;

  for (loop = 0; loop < CDD_ROUTER_MAX_UPPER_IF_TX_PDU_COUNT; loop++)
  {
    if(CDD_IPC_GaaUpperIfRxPduInfo[loop].ddTargetAddressId == LusTargetId)
    {
      LusUpperLayerPduHandleId = CDD_IPC_GaaUpperIfRxPduInfo[loop].ddRxPduHandleId;
      memcpy(LucData, &DataPtr[4], LusDataLength);
      LddPduPtr.SduDataPtr = LucData;
      LddPduPtr.SduLength = LusDataLength;

      PduR_CDD_IPC_IFRxIndication(LusUpperLayerPduHandleId, (const)&LddPduPtr);
    }
    else if(CDD_IPC_GaaUpperTpRxPduInfo[loop].ddTargetAddressId == LusTargetId)
    {
      LusUpperLayerPduHandleId = CDD_IPC_GaaUpperTpRxPduInfo[loop].ddRxPduHandleId;
      memcpy(LucData, &DataPtr[4], LusDataLength);
      LddPduPtr.SduDataPtr = LucData;
      LddPduPtr.SduLength = LusDataLength;
      
      /* Do TP-Processing flow */            
    }
  }
  #endif
  CDD_ROUTER_UNUSED(DataPtr);
}
#define CDD_ROUTER_STOP_SEC_CODE
#include "MemMap.h"
#endif //((CDD_ROUTER_MAX_IPC_IF_RX_PDU_COUNT > 0) || (CDD_ROUTER_MAX_IPC_TP_RX_PDU_COUNT > 0))


/* Not Supported Functions */
/* @CTEC :  Justify and exclude from coverage - Not supported */
#ifdef CDD_ROUTER_ENABLE
/*******************************************************************************
** Function Name        : CDD_RouterIF_CancelTransmit                         **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This API is called by PduR to cancel the            **
**                        transmission. This function is used by user.        **
**                                                                            **
** Sync/Async           : synchronous.                                        **
**                                                                            **
** Re-entrancy          : No Re-entrancy                                      **
**                                                                            **
** Input Parameters     : CddTxPduId                                          **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : E_OK, E_NOT_OK                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Based on user decision.       **
**                        Function(s) invoked : Based on user decision.       **
*******************************************************************************/
#define CDD_ROUTER_START_SEC_CODE
#include "MemMap.h"
FUNC(Std_ReturnType, CDD_ROUTER_CODE) CDD_RouterIF_CancelTransmit
  (PduIdType CddTxPduId)
{
  /* Not Supported */
  return E_NOT_OK;
}
#define CDD_ROUTER_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
** Function Name        : CDD_RouterTP_Transmit                               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This API is called by PduR to request TP            **
**                        transmission. This function is used by user.        **
**                                                                            **
** Sync/Async           : synchronous.                                        **
**                                                                            **
** Re-entrancy          : No Re-entrancy                                      **
**                                                                            **
** Input Parameters     : CddTxPduId, PduInfoPtr                              **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : E_OK, E_NOT_OK                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Based on user decision.       **
**                        Function(s) invoked : Based on user decision.       **
*******************************************************************************/
#define CDD_ROUTER_START_SEC_CODE
#include "MemMap.h"
FUNC(Std_ReturnType, CDD_ROUTER_CODE) CDD_RouterTP_Transmit
  (PduIdType CddTxPduId, 
  P2CONST(PduInfoType, AUTOMATIC, CDD_ROUTER_APPL_DATA)PduInfoPtr)
{
  /* Not Supported */
  return E_NOT_OK;
}
#define CDD_ROUTER_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
** Function Name        : CDD_RouterTP_CancelTransmit                         **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This API is called by PduR to cancel TP transmission**
**                        This function is used by user.                      **
**                                                                            **
** Sync/Async           : synchronous.                                        **
**                                                                            **
** Re-entrancy          : No Re-entrancy                                      **
**                                                                            **
** Input Parameters     : CddTxPduId                                          **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : E_OK, E_NOT_OK                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Based on user decision.       **
**                        Function(s) invoked : Based on user decision.       **
*******************************************************************************/
#define CDD_ROUTER_START_SEC_CODE
#include "MemMap.h"
FUNC(Std_ReturnType, CDD_ROUTER_CODE) CDD_RouterTP_CancelTransmit
  (PduIdType CddTxPduId)
{
  /* Not Supported */
  return E_NOT_OK;
}
#define CDD_ROUTER_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
** Function Name        : CDD_RouterTP_CancelReceive                          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This API is called by PduR to cancel TP reception   **
**                        This function is used by user.                      **
**                                                                            **
** Sync/Async           : synchronous.                                        **
**                                                                            **
** Re-entrancy          : No Re-entrancy                                      **
**                                                                            **
** Input Parameters     : CddTxPduId                                          **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : E_OK, E_NOT_OK                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Based on user decision.       **
**                        Function(s) invoked : Based on user decision.       **
*******************************************************************************/
#define CDD_ROUTER_START_SEC_CODE
#include "MemMap.h"
FUNC(Std_ReturnType, CDD_ROUTER_CODE) CDD_RouterTP_CancelReceive
  (CONST(PduIdType, CDD_ROUTER_CODE) CddRxPduId)
{
  /* Not Supported */
  return E_NOT_OK;
}
#define CDD_ROUTER_STOP_SEC_CODE
#include "MemMap.h"

#endif /* Not Supported Functions */
#endif /* #ifndef CDD_ROUTER_TEST */

/*******************************************************************************
**                       End of File                                          **
*******************************************************************************/

