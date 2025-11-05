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
**  SRC-MODULE: PduR_Grp.c                                                    **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR PDU Router                                            **
**                                                                            **
**  PURPOSE   : Provision of Enabling and Disabling Routing path groups       **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: no                                           **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision       Date          By          Description                       **
********************************************************************************
** 2.0.0_HF3      13-Jun-2025   MJ Kim      CP44STD-4912, CP44STD-4918        **
** 2.0.0_HF2      07-Apr-2025   JH Kim      CP44STD-46                        **
** 2.0.0_HF1      20-Feb-2024   Mj Kim      CP44-13672                        **
** 2.0.0          14-Nov-2024   LanNV3      CP44-12696                        **
** 1.0.9.0_Safety 08-Aug-2024   LanNV3      CP44-11291                        **
** 1.0.9.0_HF1    24-May-2024   Mj Kim      CP44-8274                         **
** 1.0.2          05-Oct-2021   PhucNHM     R44-Redmine #20586                **
** 1.0.1          22-Jun-2021   PhucNHM     R44-Redmine #18951                **
** 1.0.0          04-Dec-2020   AUTOEVER    Initial Version                   **
*******************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
/* @Trace: PduR_SUD_FILE_001 */
#include "PduR.h"
#include "SchM_PduR.h" /* Schm header file */
#include "string.h"    /* memcpy() */
/*******************************************************************************
**                      Version Information                                   **
*******************************************************************************/

/*******************************************************************************
**                      Version Check                                         **
*******************************************************************************/

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/

/*******************************************************************************
** Function Name        : PduR_EnableRouting                                  **
**                                                                            **
** Service ID           : 0xF3                                                **
**                                                                            **
** Description          : This Service initializes PDU Routing path groups    **
**                        If the configuration parameter                      **
**                        PDUR_ROUTINGPATH_GROUP_SUPPORT is enabled this      **
**                        service shall be realized as an empty function-like **
**                        macro                                               **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : grpId                                               **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s) :                                **
**                        PduR_InitStatus, PduR_RoutingPathGroupMaxId         **
** Function(s) invoked  : Det_ReportError(),                                  **
**                        SchM_Enter_PduR_GROUP_STATUS_PROTECTION_AREA(),     **
**                        SchM_Exit_PduR_GROUP_STATUS_PROTECTION_AREA()		    **
**                                                                            **
*******************************************************************************/
#if (PDUR_ZERO_COST_OPERATION == STD_OFF)
#if (PDUR_ROUTINGPATH_GROUP_SUPPORT == STD_ON)
#define PDUR_START_SEC_CODE
#include "MemMap.h"
/* @Traceability BEGIN -- SRS: SWS_PduR_00119 SWS_PduR_00100 SWS_PduR_00715
                               SWS_PduR_00615 SWS_PduR_00648 SWS_PduR_00647
                               SWS_PduR_00028*/
FUNC(void, PDUR_VAR) PduR_EnableRouting(PduR_RoutingPathGroupIdType grpId)
{
  uint16 indexBitmask;
  uint16 idConvert;
#if (PDUR_DEV_ERROR_DETECT == STD_ON)
  boolean errorFlag;
  errorFlag = TRUE;
  if (PDUR_UNINIT == PduR_InitStatus)
  {
    /* @Trace: PduR_SUD_API_008 */
    /* Report to DET */
    (void)Det_ReportError(PDUR_MODULE_ID, PDUR_INSTANCE_ID, PDUR_ENABLE_ROUTING_SID, PDUR_E_UNINIT);
    /* Set the return value to True */
    errorFlag = (boolean)FALSE;
  } /* End of if (PDUR_UNINIT == PduR_InitStatus) */
  else
  {
/* Check whether the Group Id Is present */
/* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
#if (PDUR_VARIANT_POSTBUID_SUPPORT == STD_ON)
    if (grpId > PduR_RoutingPathGroupMaxId)
/* @Trace: PduR_SUD_API_335 */
#else
    if (grpId > PDUR_MAX_ROUTINGPATH_GROUP_ID)
/* @Trace: PduR_SUD_API_080 */
#endif
    {
      /* Report to DET */
      (void)Det_ReportError(PDUR_MODULE_ID, PDUR_INSTANCE_ID, PDUR_ENABLE_ROUTING_SID,
                            PDUR_E_ROUTING_PATH_GROUP_ID_INVALID);
      errorFlag = (boolean)FALSE;
    }
  }
  /* Check whether any development errors are detected */
  if ((boolean)TRUE == errorFlag)
#endif /* #PDUR_DEV_ERROR_DETECT = STD_ON) */
  {
/* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
#if (PDUR_VARIANT_POSTBUID_SUPPORT == STD_ON)
    if (grpId <= PduR_RoutingPathGroupMaxId)
/* @Trace: PduR_SUD_API_335 */
#else
    if (grpId <= PDUR_MAX_ROUTINGPATH_GROUP_ID)
/* @Trace: PduR_SUD_API_080 */
#endif
    {
      /* @Trace: PduR_SUD_API_009 */
      /* @Trace: SRS_BSW_00312 */
      /* Disable relevant interrupts */
      SchM_Enter_PduR_GROUP_STATUS_PROTECTION_AREA();
      /* @Trace: SRS_PduR_06120 */
      /*Enable the routing path group*/
      indexBitmask                   = grpId / PDUR_BITMASK_UINT8;
      idConvert                      = grpId % PDUR_BITMASK_UINT8;
      PduR_GroupPathId[indexBitmask] = (uint8)(PduR_GroupPathId[indexBitmask] | (((uint32)PDUR_ONE) << idConvert));
      /* Enable relevant interrupts */
      SchM_Exit_PduR_GROUP_STATUS_PROTECTION_AREA();
    }
  }
} /* End of PduR_EnableRouting(PduR_RoutingPathGroupIdType grpId ) */
/* @Traceability END -- SRS: SWS_PduR_00119 SWS_PduR_00100 SWS_PduR_00715
                             SWS_PduR_00615 SWS_PduR_00648 SWS_PduR_00647
                             SWS_PduR_00028*/
#define PDUR_STOP_SEC_CODE
#include "MemMap.h"
#endif /* #if (PDUR_ROUTINGPATH_GROUP_SUPPORT == STD_ON) */
#endif /* #if (PDUR_ZERO_COST_OPERATION == STD_OFF) */

/*******************************************************************************
** Function Name        : PduR_DisableRouting                                 **
**                                                                            **
** Service ID           : 0xF4                                                **
**                                                                            **
** Description          : This Service Disables PDU Routing path groups If the**
**                        configuration parameter                             **
**                        PDUR_ROUTINGPATH_GROUP_SUPPORT is enabled this      **
**                        service shall be realized as an empty function-like **
**                        macro                                               **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : grpId, initialize                                   **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s) :                                **
**                        PduR_InitStatus                                     **
**                        PduR_RoutingPathGroupMaxId, PduR_LoTxConfig         **
**                        PduR_IfTpConfirmationMaxPduId,                      **
**                        PduR_LowIfTxConfirmation, PduR_TxBufferConfig       **
**                        PduR_IfTxBuffer                                     **
**                                                                            **
** Function(s) invoked  : Det_ReportError(),                                  **
**                        SchM_Enter_PduR_GROUP_STATUS_PROTECTION_AREA(),     **
**                        SchM_Exit_PduR_GROUP_STATUS_PROTECTION_AREA(),	    **
**                        SchM_Enter_PduR_DATA_BUFFER_PROTECTION_AREA(),      **
**                        SchM_Exit_PduR_DATA_BUFFER_PROTECTION_AREA          **
**                                                                            **
*******************************************************************************/

#if (PDUR_ZERO_COST_OPERATION == STD_OFF)
#if (PDUR_ROUTINGPATH_GROUP_SUPPORT == STD_ON)
#define PDUR_START_SEC_CODE
#include "MemMap.h"
/* @Traceability BEGIN -- SRS: SWS_PduR_00119 SWS_PduR_00100 SWS_PduR_00617
                               SWS_PduR_00805 SWS_PduR_00810 SWS_PduR_00649
                               SWS_PduR_00716 SWS_PduR_00028*/
/* polyspace-begin CODE-METRIC:PATH [Justified:Low] "High risk of code changes: Changes have wide impact" */
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "High risk of code changes: Changes have wide impact" */
/* polyspace-begin CODE-METRIC:LEVEL [Justified:Low] "High risk of code changes: Changes have wide impact" */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "High risk of code changes: Changes have wide impact" */
FUNC(void, PDUR_VAR) PduR_DisableRouting(PduR_RoutingPathGroupIdType grpId, boolean initialize)
{
#if (((PDUR_TP_BUFFER_ROUTING_COUNT > PDUR_ZERO) && (PDUR_TP_GATEWAY_OPERATION == STD_ON) &&                           \
      (PDUR_TP_GATEWAY_ROUTING_GROUP_SUPPORT == STD_ON)) ||                                                            \
     ((PDUR_TX_BUFFER_ROUTING_COUNT > PDUR_ZERO) && (PDUR_IF_GATEWAY_ROUTING_GROUP_SUPPORT == STD_ON)))
  uint16 prevNoOfPdu;
  uint16 noOfPdu;
  uint16 loopIndex;
  uint16 rxPduId;
  uint8 noOfRoutePdu;
  boolean groupDefined;
  uint16 groupIdValue;
  boolean flushFlag;
#if (PDUR_VARIANT_POSTBUID_SUPPORT == STD_ON)
  P2CONST(PduR_LoRxSource, AUTOMATIC, PDUR_CONST) ptrLoRxSource;
#endif
#endif

#if ((PDUR_TP_BUFFER_ROUTING_COUNT > PDUR_ZERO) && (PDUR_TP_GATEWAY_OPERATION == STD_ON) &&                            \
     (PDUR_TP_GATEWAY_ROUTING_GROUP_SUPPORT == STD_ON))
  uint16 countLoop;
  P2VAR(PduR_TpBuffer, AUTOMATIC, PDUR_VAR) ptrTpBuffer;
  P2CONST(PduR_TpRxIndication, AUTOMATIC, PDUR_CONST) ptrTpRxIndication;
  P2CONST(PduR_GWRxTpPdu, AUTOMATIC, PDUR_CONST) ptrGWTpPdu;
#if (PDUR_FIFO_TP_BUFFER_SUPPORT == STD_ON)
  P2VAR(PduR_TpQueueType, AUTOMATIC, PDUR_VAR) ptrTpQueue;
#endif
#endif

#if ((PDUR_TX_BUFFER_ROUTING_COUNT > PDUR_ZERO) && (PDUR_IF_GATEWAY_ROUTING_GROUP_SUPPORT == STD_ON))
  uint8 pduCount;
  P2VAR(PduR_TxBuffer, AUTOMATIC, PDUR_VAR) ptrTxBuffer;
  P2VAR(PduR_TxQueueType, AUTOMATIC, PDUR_VAR) ptrQueue;
  P2CONST(PduR_LoRxInd, AUTOMATIC, PDUR_CONST) ptrLoRxIndication;
  P2CONST(PduR_LoGWRxIndication, AUTOMATIC, PDUR_CONST) ptrGWIfPdu;
#if (PDUR_SHARED_GW_IF_BUFFER == STD_ON)
  P2VAR(PduR_TxQueueType, AUTOMATIC, PDUR_VAR) nextQueue;
  P2VAR(PduR_TxQueueType, AUTOMATIC, PDUR_VAR) firstQueue;
  P2VAR(PduR_TxQueueType, AUTOMATIC, PDUR_VAR) lastQueue;
#else
#if (PDUR_DEFAULTVALUE_SUPPORT == STD_ON)
  P2VAR(uint8, AUTOMATIC, PDUR_VAR) ptrDataBuffer;
  P2VAR(uint8, AUTOMATIC, PDUR_CONST) ptrDataDefault;
#endif
#endif
#endif

#if (((PDUR_TP_BUFFER_ROUTING_COUNT > PDUR_ZERO) && (PDUR_TP_GATEWAY_OPERATION == STD_ON) &&                           \
      (PDUR_TP_GATEWAY_ROUTING_GROUP_SUPPORT == STD_ON) && (PDUR_FIFO_TP_BUFFER_SUPPORT == STD_ON)) ||                 \
     ((PDUR_TX_BUFFER_ROUTING_COUNT > PDUR_ZERO) && (PDUR_IF_GATEWAY_ROUTING_GROUP_SUPPORT == STD_ON) &&               \
      ((PDUR_SHARED_GW_IF_BUFFER == STD_ON) || (PDUR_FIFO_TX_BUFFER_SUPPORT == STD_ON))))
  boolean detRunTimeErr = PDUR_FALSE;
#endif

  uint16 indexBitmask;
  uint16 idConvert;
#if (PDUR_DEV_ERROR_DETECT == STD_ON)
  boolean errorFlag;
  errorFlag = TRUE;
  if (PDUR_UNINIT == PduR_InitStatus)
  {
    /* @Trace: PduR_SUD_API_010 */
    /* Report to DET */
    (void)Det_ReportError(PDUR_MODULE_ID, PDUR_INSTANCE_ID, PDUR_DISABLE_ROUTING_SID, PDUR_E_UNINIT);
    /* Set the return value to FALSE */
    errorFlag = (boolean)FALSE;
  } /* End of if (PDUR_UNINIT == PduR_InitStatus) */
  else
  {
/* Check whether the Group Id Is present */
/* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
#if (PDUR_VARIANT_POSTBUID_SUPPORT == STD_ON)
    /* @Trace: PduR_SUD_API_336 */
    if (grpId > PduR_RoutingPathGroupMaxId)
#else
    /* @Trace: PduR_SUD_API_081 */
    if (grpId > PDUR_MAX_ROUTINGPATH_GROUP_ID)
#endif
    {
      /* Report to DET */
      (void)Det_ReportError(PDUR_MODULE_ID, PDUR_INSTANCE_ID, PDUR_DISABLE_ROUTING_SID,
                            PDUR_E_ROUTING_PATH_GROUP_ID_INVALID);
      errorFlag = (boolean)FALSE;
    }
  }
  /* Check whether any development errors are detected */
  if ((boolean)TRUE == errorFlag)
#endif /* #if(PDUR_DEV_ERROR_DETECT == STD_ON) */
  {
    /* @Trace: SRS_BSW_00312 */
    /* Disable relevant interrupts */
    SchM_Enter_PduR_GROUP_STATUS_PROTECTION_AREA();
    /* @Trace: SRS_PduR_06120 */
    /* @Trace: PduR_SUD_API_011 */
    /* Disable the routing path group*/
    indexBitmask                   = grpId / PDUR_BITMASK_UINT8;
    idConvert                      = grpId % PDUR_BITMASK_UINT8;
    PduR_GroupPathId[indexBitmask] = (uint8)(PduR_GroupPathId[indexBitmask] & (~(((uint32)PDUR_ONE) << idConvert)));
    /* Enable relevant interrupts */
    SchM_Exit_PduR_GROUP_STATUS_PROTECTION_AREA();

    if ((boolean)TRUE == initialize)
    {
#if ((PDUR_TX_BUFFER_ROUTING_COUNT > PDUR_ZERO) && (PDUR_IF_GATEWAY_ROUTING_GROUP_SUPPORT == STD_ON))
      prevNoOfPdu = 0;
#if (PDUR_VARIANT_POSTBUID_SUPPORT == STD_ON)
      for (uint16 groupCount = 0; groupCount < grpId; groupCount++)
      {
        prevNoOfPdu += PduR_IfGroupPathCount[groupCount];
      }
      noOfPdu = PduR_IfGroupPathCount[grpId];
#else
      for (uint16 groupCount = 0; groupCount < grpId; groupCount++)
      {
        prevNoOfPdu += PduR_IfRoutingPathGroupNum[groupCount];
      }
      noOfPdu = PduR_IfRoutingPathGroupNum[grpId];
#endif
      for (loopIndex = prevNoOfPdu; loopIndex < (prevNoOfPdu + noOfPdu); loopIndex++)
      {
#if (PDUR_VARIANT_POSTBUID_SUPPORT == STD_ON)
        rxPduId           = PduR_IfGroupPathSrcId[loopIndex];
        /* Get the pointer to ptrLoRxSource structure */
        ptrLoRxSource     = &PduR_LoRxConfig[rxPduId];
        /* Get the pointer to ptrIfTriggerTransmit structure */
        ptrLoRxIndication = (P2CONST(PduR_LoRxInd, AUTOMATIC, PDUR_CONST))(ptrLoRxSource->LoIfTpSource);
#else
        rxPduId           = PduR_IfRoutingPathGroupSrcId[loopIndex];
        /* Assign Local Pointer to Interface Rx Indication Structure */
        ptrLoRxIndication = &PduR_LowRxIndication[rxPduId];
#endif
        /* Assign Local Pointer to GWRxIndication Structure */
        ptrGWIfPdu = ptrLoRxIndication->GWIfPdu;
        if (ptrGWIfPdu != NULL_PTR)
        {
          /* Get the Number of Route for Source PDU */
          noOfRoutePdu = (ptrLoRxIndication->TargetIndexOrRoutePDU & (uint8)PDUR_NOOFROUTE_MASK);
          pduCount     = noOfRoutePdu;
          while ((uint8)PDUR_ZERO != pduCount)
          {
            /* Get the group mask value */
            groupDefined = ptrGWIfPdu->GroupDefined;
            groupIdValue = ptrGWIfPdu->GroupMaskValue;
            if (noOfRoutePdu == PDUR_ONE)
            {
              flushFlag = PDUR_TRUE;
            }
            else
            {
              /* Check if routing path is enabled */
              if ((PDUR_TRUE == groupDefined) && (groupIdValue == grpId))
              {
                flushFlag = PDUR_TRUE;
              }
              else
              {
                flushFlag = PDUR_FALSE;
              }
            }
            if (flushFlag == PDUR_TRUE)
            {
              if ((uint16)PDUR_GATEWAY_NOBUFFER != (ptrGWIfPdu->TxBufferIndex))
              {
#if (PDUR_VARIANT_POSTBUID_SUPPORT == STD_ON)
                /* Get the respective buffer into local pointer */
                ptrTxBuffer = &PduR_TxBufferConfig[ptrGWIfPdu->TxBufferIndex];
#else
                /* Get the respective buffer into local pointer */
                ptrTxBuffer = &PduR_IfTxBuffer[ptrGWIfPdu->TxBufferIndex];
#endif
                SchM_Enter_PduR_DATA_BUFFER_PROTECTION_AREA();
#if (PDUR_SHARED_GW_IF_BUFFER == STD_ON)
                if (ptrGWIfPdu->FirstQueueIndex != PDUR_INVALID_BUFFER)
                {
                  firstQueue = &PduR_TxFirstQueue[ptrGWIfPdu->FirstQueueIndex];
                  lastQueue  = &PduR_TxLastQueue[ptrGWIfPdu->FirstQueueIndex];

                  /* Get first queue pointer */
                  ptrQueue   = firstQueue->Next;

                  /* Free all queue about a targetPduId */
                  while (NULL_PTR != ptrQueue) // if head is not free
                  {
                    nextQueue             = ptrQueue->Next;

                    ptrQueue->Next        = NULL_PTR;
                    ptrQueue->FreeBuffer  = PDUR_EMPTY;
                    ptrQueue->TargetPduId = PDUR_INVALID_PDUID;

                    if (ptrTxBuffer->CurrentDepth > 0)
                    {
                      ptrTxBuffer->CurrentDepth--;
                    }
                    ptrQueue = nextQueue;
                  }

                  /* After disconnect all queue, process Head */
                  firstQueue->Next        = NULL_PTR;
                  firstQueue->FreeBuffer  = PDUR_EMPTY;
                  firstQueue->TargetPduId = PDUR_INVALID_PDUID;

                  lastQueue->Next         = NULL_PTR;

                  if (detRunTimeErr == PDUR_FALSE)
                  {
                    detRunTimeErr = PDUR_TRUE;
                  }
                }
#else  /* @ #if (PDUR_SHARED_GW_IF_BUFFER == STD_ON) */
                /* Check fifo is used */
                if ((uint8)PDUR_ONE != ptrTxBuffer->FIFODepth)
                {
/* @Trace: PduR_SUD_API_012 */
#if (PDUR_FIFO_TX_BUFFER_SUPPORT == STD_ON)
                  /* Clean queue in PduR buffer */
                  while (NULL_PTR != ptrTxBuffer->FirstQueuePtr)
                  {
                    /* Set ptrQueue to first queue */
                    ptrQueue                         = ptrTxBuffer->FirstQueuePtr;
                    ptrQueue->PduInfoPtr.SduDataPtr  = NULL_PTR;
                    ptrQueue->PduInfoPtr.MetaDataPtr = NULL_PTR;
                    ptrQueue->PduInfoPtr.SduLength   = 0xFFFF;
                    /* Clean FreeBuffer of ptrQueue*/
                    /* polyspace +1 RTE:IDP [Not a defect:Low] "this pointer in range of bound due to data flow" */
                    ptrQueue->FreeBuffer             = PDUR_EMPTY;
                    /* Set first queue to next queue */
                    ptrTxBuffer->FirstQueuePtr       = ptrQueue->Next;
                    /* polyspace MISRA-C:2012 D4.1 [Not a defect:Low] "initialized variable due to data flow" */ /* polyspace RTE:NIP [Not a defect:Unset] "initialized variable due to data flow" */
                    ptrQueue->Next                   = NULL_PTR;
                  }
                  /* Clean buffer to zero */
                  memset(
                      ptrTxBuffer->SduPtr, PDUR_ZERO,
                      ptrTxBuffer
                          ->TotalLength); /* polyspace RTE:STD_LIB [Justified:Low] "ptrTxBuffer->SduPtr can't NULL by it's controled by generator " */
                  /* Clean Depth FIFO of PduR buffer */
                  ptrTxBuffer->CurrentDepth = (uint8)PDUR_ZERO;
                  /* Increment HeadLength to TotalLength*/
                  ptrTxBuffer->HeadLength   = ptrTxBuffer->TotalLength;

                  if (detRunTimeErr == PDUR_FALSE)
                  {
                    detRunTimeErr = PDUR_TRUE;
                  }
#endif /* #if (PDUR_FIFO_TX_BUFFER_SUPPORT == STD_ON) */
                }
                else
                {
                  /* Clean buffer to zero */
                  memset(
                      ptrTxBuffer->SduPtr, PDUR_ZERO,
                      ptrTxBuffer
                          ->SduLengthUpdate); /* polyspace RTE:STD_LIB [Justified:Low] "ptrTxBuffer->SduPtr can't NULL by it's controled by generator " */
#if (PDUR_DEFAULTVALUE_SUPPORT == STD_ON)
                  /* Get the default data pointer into local variable */
                  ptrDataDefault = ptrTxBuffer->SduDefaultValuePtr;
                  /* Check default value is configured */
                  if (NULL_PTR != ptrDataDefault)
                  {
                    /* @Trace: PduR_SUD_API_013 */
                    /* Get the data pointer into local variable */
                    ptrDataBuffer = ptrTxBuffer->SduPtr;
                    memcpy((P2VAR(void, AUTOMATIC, PDUR_VAR))(ptrDataBuffer),
                           (P2CONST(void, AUTOMATIC, PDUR_CONST))(ptrDataDefault), ptrTxBuffer->SduLengthUpdate);
                  }
#endif /* #if (PDUR_DEFAULTVALUE_SUPPORT == STD_ON) */
                }
#endif /* @ #if (PDUR_SHARED_GW_IF_BUFFER == STD_ON) */
                SchM_Exit_PduR_DATA_BUFFER_PROTECTION_AREA();
              }
            }
            /* Increment the MulticastGWIfPdu Pointer */
            ptrGWIfPdu++;
            /* Decrement the Number of Route PDU */
            pduCount--;
          };
        }
      }
#endif /* @ #if ((PDUR_TX_BUFFER_ROUTING_COUNT > PDUR_ZERO) &&                                                         \
                 (PDUR_IF_GATEWAY_ROUTING_GROUP_SUPPORT == STD_ON)) */
#if ((PDUR_TP_GATEWAY_OPERATION == STD_ON) && (PDUR_TP_BUFFER_ROUTING_COUNT > PDUR_ZERO) &&                            \
     (PDUR_TP_GATEWAY_ROUTING_GROUP_SUPPORT == STD_ON))
      prevNoOfPdu = 0;
#if (PDUR_VARIANT_POSTBUID_SUPPORT == STD_ON)
      noOfPdu = PduR_TpGroupPathCount[grpId];
      for (countLoop = 0; countLoop < grpId; countLoop++)
      {
        prevNoOfPdu += PduR_TpGroupPathCount[countLoop];
      }
#else
      noOfPdu = PduR_TpRoutingPathGroupNum[grpId];
      for (countLoop = 0; countLoop < grpId; countLoop++)
      {
        prevNoOfPdu += PduR_TpRoutingPathGroupNum[countLoop];
      }
#endif

      for (loopIndex = prevNoOfPdu; loopIndex < (prevNoOfPdu + noOfPdu); loopIndex++)
      {
#if (PDUR_VARIANT_POSTBUID_SUPPORT == STD_ON)
        rxPduId           = PduR_TpGroupPathSrcId[loopIndex];
        /* Get the pointer to ptrLoRxSource structure */
        ptrLoRxSource     = &PduR_LoRxConfig[rxPduId];
        /* Get the pointer to ptrTpRxIndication structure */
        ptrTpRxIndication = (P2CONST(PduR_TpRxIndication, AUTOMATIC, PDUR_CONST))(ptrLoRxSource->LoIfTpSource);
        /* Assign Local Pointer to LoGWRxIndication Structure */
        ptrGWTpPdu        = ptrTpRxIndication->GWRxTpPdu;
        /* Get pointer to Tx Buffer Structure */
        ptrTpBuffer       = &PduR_TpBufferConfig[ptrGWTpPdu->TxBufferIndex];
#else

        rxPduId           = PduR_TpRoutingPathGroupSrcId[loopIndex];
        /* @Trace: PduR_SUD_API_376 */
        /* Get the pointer to TpRxIndication structure */
        ptrTpRxIndication = &PduR_LowTpRxIndication[rxPduId];
        /* Assign Local Pointer to LoGWRxIndication Structure */
        ptrGWTpPdu        = ptrTpRxIndication->GWRxTpPdu;
        /* Get pointer to Tx Buffer Structure */
        ptrTpBuffer       = &PduR_TpTxBuffer[ptrGWTpPdu->TxBufferIndex];
#endif

        noOfRoutePdu = ptrTpRxIndication->TargetIndexOrNoOfRoute & (uint8)PDUR_NOOFROUTE_MASK;
        flushFlag    = PDUR_TRUE;

        if (PDUR_ONE != noOfRoutePdu)
        {
          do
          {
            groupDefined = ptrGWTpPdu->GroupDefined;
            groupIdValue = ptrGWTpPdu->GroupMaskValue;
            indexBitmask = groupIdValue / PDUR_BITMASK_UINT8;
            idConvert    = groupIdValue % PDUR_BITMASK_UINT8;

            if ((PDUR_TRUE == groupDefined) &&
                ((uint32)PDUR_ZERO != (PduR_GroupPathId[indexBitmask] & (((uint32)PDUR_ONE) << idConvert))))
            {
              flushFlag = PDUR_FALSE;
            }
            --noOfRoutePdu;
            ++ptrGWTpPdu;
          } while ((noOfRoutePdu != PDUR_ZERO) && (flushFlag == PDUR_TRUE));
        }

        if (flushFlag == PDUR_TRUE)
        {
          SchM_Enter_PduR_DATA_BUFFER_PROTECTION_AREA();

#if (PDUR_FIFO_TP_BUFFER_SUPPORT == STD_ON)
          if (NULL_PTR == ptrTpBuffer->SinBufPtr)
          {
            /* @Trace: PduR_SUD_API_014 */
            if (NULL_PTR != ptrTpBuffer->FirstQueuePtr)
            {
              if (detRunTimeErr == PDUR_FALSE)
              {
                detRunTimeErr = PDUR_TRUE;
              }
            }
            /* Clean queue in PduR buffer */
            while (NULL_PTR != ptrTpBuffer->FirstQueuePtr)
            {
              /* Set ptrTpQueue to first queue */
              ptrTpQueue            = ptrTpBuffer->FirstQueuePtr;
              /* Clean TxConfirm of ptrQueue*/
              ptrTpQueue->TxConfirm = (uint8)
                  PDUR_ZERO; /* polyspace RTE:IDP [Not a defect:Low] "this pointer in range of bound due to design module" */
              /* Clean FreeBuffer of ptrQueue*/
              ptrTpQueue->FreeBuffer     = PDUR_EMPTY;
              /* Set RxState of ptrQueue to PDUR_RX_YETTOSTART*/
              ptrTpQueue->RxState        = PDUR_RX_YETTOSTART;
              /* Set first queue to next queue */
              ptrTpBuffer->FirstQueuePtr = ptrTpQueue->Next;
              /* polyspace MISRA-C:2012 D4.1 [Not a defect:Low] "initialized variable due to data flow" */ /* polyspace RTE:NIP [Not a defect:Unset] "initialized variable due to data flow" */
#if (PDUR_POOL_TP_BUFFER_SUPPORT == STD_ON)
              if ((boolean)PDUR_TRUE == ptrTpQueue->PoolStatus)
              {
                PduR_PoolPtr[ptrTpQueue->IndexPool].State = (boolean)PDUR_FALSE;
                ptrTpQueue->PoolStatus                    = (boolean)PDUR_FALSE;
              }
#endif
            }
            /* Increment HeadLength to TotalLength*/
            ptrTpBuffer->HeadLength   = ptrTpBuffer->TotalLength;
            /* Clean Depth FIFO of PduR buffer */
            ptrTpBuffer->CurrentDepth = (uint8)PDUR_ZERO;
          }
          else
#endif /* #if (PDUR_FIFO_TP_BUFFER_SUPPORT == STD_ON) */
          {
            /* @Trace: PduR_SUD_API_329 */
            /* Clean FreeBuffer of SinBufPtr struct*/
            ptrTpBuffer->SinBufPtr->FreeBuffer =
                PDUR_EMPTY; /* polyspace RTE:IDP [Not a defect:Low] "this pointer in range of bound due to design module" */
            /* Set RxState of SinBufPtr to PDUR_RX_YETTOSTART */
            ptrTpBuffer->SinBufPtr->RxState =
                PDUR_RX_YETTOSTART; /* polyspace RTE:IDP [Not a defect:Low] "this pointer in range of bound due to design module" */
            /* Clean TxConfirm of SinBufPtr struct*/
            ptrTpBuffer->SinBufPtr->TxConfirm = (uint8)
                PDUR_ZERO; /* polyspace RTE:IDP [Not a defect:Low] "this pointer in range of bound due to design module" */
#if (PDUR_POOL_TP_BUFFER_SUPPORT == STD_ON)
            if ((boolean)PDUR_TRUE == ptrTpBuffer->SinBufPtr->PoolStatus)
            {
              PduR_PoolPtr[ptrTpBuffer->SinBufPtr->IndexPool].State = (boolean)PDUR_FALSE;
              ptrTpBuffer->SinBufPtr->PoolStatus                    = (boolean)PDUR_FALSE;
            }
#endif
          }
          SchM_Exit_PduR_DATA_BUFFER_PROTECTION_AREA();
        }
      }
#endif /* @ #if ((PDUR_TP_GATEWAY_OPERATION == STD_ON) &&                                                              \
                 (PDUR_TP_BUFFER_ROUTING_COUNT > PDUR_ZERO) &&                                                         \
                 (PDUR_TP_GATEWAY_ROUTING_GROUP_SUPPORT == STD_ON)) */
#if (((PDUR_TP_BUFFER_ROUTING_COUNT > PDUR_ZERO) && (PDUR_TP_GATEWAY_OPERATION == STD_ON) &&                           \
      (PDUR_TP_GATEWAY_ROUTING_GROUP_SUPPORT == STD_ON) && (PDUR_FIFO_TP_BUFFER_SUPPORT == STD_ON)) ||                 \
     ((PDUR_TX_BUFFER_ROUTING_COUNT > PDUR_ZERO) && (PDUR_IF_GATEWAY_ROUTING_GROUP_SUPPORT == STD_ON) &&               \
      ((PDUR_SHARED_GW_IF_BUFFER == STD_ON) || (PDUR_FIFO_TX_BUFFER_SUPPORT == STD_ON))))
      if (detRunTimeErr == PDUR_TRUE)
      {
        /* Report to DET */
        (void)Det_ReportRuntimeError(PDUR_MODULE_ID, PDUR_INSTANCE_ID, PDUR_DISABLE_ROUTING_SID,
                                     PDUR_E_PDU_INSTANCES_LOST);
      }
#endif
      (void)0;
    }
  }
} /* End of PduR_DisableRouting(PduR_RoutingPathGroupIdType grpId) */
/* polyspace-end CODE-METRIC:PATH [Justified:Low] "High risk of code changes: Changes have wide impact" */
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "High risk of code changes: Changes have wide impact" */
/* polyspace-end CODE-METRIC:LEVEL [Justified:Low] "High risk of code changes: Changes have wide impact" */
/* polyspace-end CODE-METRIC:VG [Justified:Low] "High risk of code changes: Changes have wide impact" */
/* @Traceability END -- SRS: SWS_PduR_00119 SWS_PduR_00100 SWS_PduR_00617
                             SWS_PduR_00805 SWS_PduR_00810 SWS_PduR_00649
                             SWS_PduR_00716 SWS_PduR_00028 */
#define PDUR_STOP_SEC_CODE
#include "MemMap.h"
#endif /* #if (PDUR_ROUTINGPATH_GROUP_SUPPORT == STD_ON) */
#endif /* #if (PDUR_ZERO_COST_OPERATION == STD_OFF) */

/*******************************************************************************
** Function Name        : PduR_GetRoutingGroupStatus                          **
**                                                                            **
** Service ID           : 0xF3                                                **
**                                                                            **
** Description          : This Service initializes PDU Routing path groups    **
**                        If the configuration parameter                      **
**                        PDUR_ROUTINGPATH_GROUP_SUPPORT is enabled this      **
**                        service shall be realized as an empty function-like **
**                        macro                                               **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : PduR_RoutingPathGroupIdType grpId                   **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s) :                                **
**                        PduR_GulGroupMaskValue, PduR_GblInitStatus,         **
**                        PduR_Max_RoutingPath_Group_ID                       **
**                                                                            **
** Function(s) invoked  : Det_ReportError(),                                  **
**                        SchM_Enter_PduR_GROUP_STATUS_PROTECTION_AREA(),     **
**                        SchM_Exit_PduR_GROUP_STATUS_PROTECTION_AREA()		  **
**                                                                            **
*******************************************************************************/
#if (PDUR_ZERO_COST_OPERATION == STD_OFF)
#if (PDUR_ROUTINGPATH_GROUP_SUPPORT == STD_ON)
#define PDUR_START_SEC_CODE
#include "MemMap.h"
FUNC(void, PDUR_CODE)
PduR_GetRoutingPathGroupStatus(PduR_RoutingPathGroupIdType grpId, P2VAR(uint8, AUTOMATIC, PDUR_VAR) pStatus)
{
#if (PDUR_DEV_ERROR_DETECT == STD_ON)
  boolean errorFlag;
  errorFlag = TRUE;
  if (PDUR_UNINIT == PduR_InitStatus)
  {
    /* Report to DET */
    (void)Det_ReportError(PDUR_MODULE_ID, PDUR_INSTANCE_ID, PDUR_ENABLE_ROUTING_SID, PDUR_E_UNINIT);
    /* Set the return value to True */
    errorFlag = (boolean)FALSE;
  } /* End of if (PDUR_UNINIT == PduR_InitStatus) */
  else
  {
/* Check whether the Group Id Is present */
/* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
#if (PDUR_VARIANT_POSTBUID_SUPPORT == STD_ON)
    if (grpId > PduR_RoutingPathGroupMaxId)
#else
    if (grpId > PDUR_MAX_ROUTINGPATH_GROUP_ID)
#endif
    {
      /* Report to DET */
      (void)Det_ReportError(PDUR_MODULE_ID, PDUR_INSTANCE_ID, PDUR_ENABLE_ROUTING_SID,
                            PDUR_E_ROUTING_PATH_GROUP_ID_INVALID);
      errorFlag = (boolean)FALSE;
    }
  }

  /* Check whether any development errors are detected */
  if ((boolean)TRUE == errorFlag)
#endif /* #PDUR_DEV_ERROR_DETECT = STD_ON) */
  {
    /* Disable relevant interrupts */
    SchM_Enter_PduR_GROUP_STATUS_PROTECTION_AREA();
    /*Enable the routing path group*/
    if ((uint8)PDUR_ZERO == (PduR_GroupPathId[grpId >> 3] & ((uint8)1 << (uint8)(grpId % 8))))
    {
      /* polyspace<MISRA-C3:D4.14 :: Not a defect Justified> Pointer is not a NULL and valid */
      *pStatus = (uint8)PDUR_ROUTING_DISABLED;
    }
    else
    {
      /* polyspace<MISRA-C3:D4.14 :: Not a defect Justified> Pointer is not a NULL and valid */
      *pStatus = (uint8)PDUR_ROUTING_ENABLED;
    }
    /* Enable relevant interrupts */
    SchM_Exit_PduR_GROUP_STATUS_PROTECTION_AREA();
  }
} /* End of PduR_EnableRouting(PduR_RoutingPathGroupIdType grpid ) */

#define PDUR_STOP_SEC_CODE
#include "MemMap.h"
#endif /* #if (PDUR_ROUTINGPATH_GROUP_SUPPORT == STD_ON) */
#endif /* #if (PDUR_ZERO_COST_OPERATION == STD_OFF) */
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
