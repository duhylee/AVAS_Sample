/*******************************************************************************
**                                                                            **
**  (C) 2021 HYUNDAI AUTOEVER Corp.                                           **
**                                                                            **
**  Confidential Proprietary Information. Distribution Limited.               **
**  This source code is permitted to be used only in projects contracted      **
**  with Hyundai Autoever, and any other use is prohibited.                   **
**  If you use it for other purposes or change the source code,               **
**  you may take legal responsibility.                                        **
**  In this case, There is no warranty and technical support.                 **
**                                                                            **
**  SRC-MODULE: Com_IpduGrp.c                                                 **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR Com Module                                            **
**                                                                            **
**  PURPOSE   : Provision of start/stop of I-PDU group & deadline monitoring  **
**              system.                                                       **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: no                                           **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision         Date          By          Description                     **
********************************************************************************
** 2.0.0.0_HF5      29-AUG-2025   ES Choi     CP44STD-8239                    **
** 2.0.0.0_HF3      27-JUN-2025   ES Choi     CP44STD-4397 CP44STD-4553       **
**                                            CP44STD-4936 CP44STD-4935       **
** 2.0.0.0_HF2      31-MAR-2025   HJ Lee      CP44-15976, CP44STD-1907        **
** 2.0.0.0_HF1      20-Feb-2025   HD Seo      CP44-16417,17416,16414,16226    **
**                                            CP44-11444                      **
** 2.0.0.0_HF1      20-Feb-2025   HJ Lee      CP44-16762                      **
** 2.0.0.0_HF1      20-Feb-2025   ES Choi     CP44-16471 CP44-15678           **
** 2.0.0            14-Nov-2024   LanNV3      Safety_Merge                    **
** 1.1.11.0_HF2     17-Oct-2024   HD Seo      CP44-11448 CP44-13076           **
** 1.1.11.0_HF1     29-Jul-2024   ES Choi     CP44-4010                       **
** 1.1.11.0         10-Oct-2023   PhucNHM     CP44-2759                       **
** 1.1.9.0          28-Mar-2023   PhucNHM     CP44-267                        **
** 1.1.6.0          07-Dec-2022   PhucNHM     CP44-1269                       **
** 1.1.4.0          11-Oct-2022   HaoTA4      CP44-771                        **
** 1.1.4.0          27-Jul-2022   PhucNHM     R44-Redmine #29406 #28007 #28012**
** 1.1.3.1          21-Jun-2022   SMKwon      CP44-109                        **
** 1.1.2            25-Apr-2022   PhucNHM     R44-Redmine #25517 #25617 #25631**
**                                                 #25654 #26755              **
** 1.1.1            25-Mar-2022   PhuPV10     R44-Redmine #25573 #25073       **
** 1.1.0            10-Feb-2022   PhucNHM     R44-Redmine #19316 #23495 #23725**
**                                                 #23982 #24211              **
** 1.0.1            28-Sep-2021   DuyNGB      R44-Redmine #20139              **
** 1.0.0            04-Dec-2020   SMKwon      Initial Version                 **
*******************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/

#include "Com.h"          /* Com header file */
#include "Com_Main.h"     /* Com Main header file */
#include "Com_Error.h"    /* Com Error header file */
#include "Com_IpduGrp.h"  /* Com Ipdu Group header file */
#include "SchM_Com.h"     /* SchM Com header file */
#if(COM_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"          /* Det header file */
#endif
#if (STD_ON == COM_MULTI_CORE_SUPPORT)
#include "Os.h"
#endif /* STD_ON == COM_MULTI_CORE_SUPPORT */
#include "string.h"       /* memcpy() */

/*******************************************************************************
**                      Version Information                                   **
*******************************************************************************/


/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/


/*******************************************************************************
**                      Function Declaration                                  **
*******************************************************************************/
#if((COM_BUFFER_INITIATE_ON_PDU_START_TIME == STD_ON) || (COM_BUFFER_INITIATE_ON_USER_CALLOUT == STD_ON))
#if(COM_RX_IPDU == STD_ON)
#if((COM_RX_SIGGROUP == STD_ON) || \
  ((COM_RX_SIGNAL_FILTER == STD_ON) && (COM_RX_SIGNAL == STD_ON)) || \
  ((COM_RX_SIGGROUP_FILTER == STD_ON) && (COM_RX_SIGGROUP == STD_ON)))
#define COM_START_SEC_CODE
#include "MemMap.h"
FUNC(void, COM_CODE) Com_RxBuffersReInit(PduIdType LddIpduHandleId);
#define COM_STOP_SEC_CODE
#include "MemMap.h"
#endif
#endif
#endif

#if(COM_TX_IPDU == STD_ON)
#if (((COM_VARIANT_POSTBUILD_SUPPORT == STD_OFF) && (COM_TX_IPDU_GROUP_COUNT > COM_MACRO_ZERO))\
    || ((COM_VARIANT_POSTBUILD_SUPPORT == STD_ON) && (COM_TX_IPDU_GROUP_COUNT_MAX > COM_MACRO_ZERO)))
#define COM_START_SEC_CODE
#include "MemMap.h"
static FUNC(void, COM_CODE) Com_StopTxIPDUs(
  P2CONST(Com_IpduGroup, AUTOMATIC, COM_CONST) LpIpduGroup);
#define COM_STOP_SEC_CODE
#include "MemMap.h"
#endif
#endif

#if(COM_RX_IPDU == STD_ON)
#if (((COM_VARIANT_POSTBUILD_SUPPORT == STD_OFF) && (COM_RX_IPDU_GROUP_COUNT > COM_MACRO_ZERO))\
    || ((COM_VARIANT_POSTBUILD_SUPPORT == STD_ON) && (COM_RX_IPDU_GROUP_COUNT_MAX > COM_MACRO_ZERO)))
#define COM_START_SEC_CODE
#include "MemMap.h"
static FUNC(void, COM_CODE) Com_StopRxIPDUs(
  P2CONST(Com_IpduGroup, AUTOMATIC, COM_CONST) LpIpduGroup);
#define COM_STOP_SEC_CODE
#include "MemMap.h"
#endif
#endif

/*********************************************************************************
**                      Function Definitions                                    **
*********************************************************************************/

/*********************************************************************************
** Function Name        : Com_IpduGroupStart                                    **
**                                                                              **
** Service ID           : NA                                                    **
**                                                                              **
** Description          : This function starts a pre-configured I-PDU group.    **
**                                                                              **
** Sync/Async           : Synchronous                                           **
**                                                                              **
** Re-entrancy          : Reentrant for different I-PDU groups.                 **
**                        Non-Reentrant for same I-PDU group.                   **
**                                                                              **
** Input Parameters     : IpduGroupId, Initialize                               **
**                                                                              **
** InOut parameter      : None                                                  **
**                                                                              **
** Output Parameters    : None                                                  **
**                                                                              **
** Return parameter     : None                                                  **
**                                                                              **
** Preconditions        : None                                                  **
**                                                                              **
** Remarks              : Global Variable(s)     : Com_GaaIpduGroup             **
**                                                 Com_GaaIpduGrpEnStatus       **
**                                                 Com_GaaIpduGrpDmStatus       **
**                                                 Com_GaaTxIpduGroup           **
**                                                 Com_GaaTxIpduStatus          **
**                                                 Com_GaaTxIpduStatusBit       **
**                                                 Com_GaaRxIpduGroup           **
**                                                 Com_GaaRxIpduStatus          **
**                                                 Com_GaaIpduGroupEnableCounter**
**                                                 Com_GaaIpduGroupDMCounter    **
**                        Function(s) invoked    : SchM_Enter_xxx()             **
**                                                 SchM_Exit_xxx()              **
*********************************************************************************/
#if ((((COM_VARIANT_POSTBUILD_SUPPORT == STD_ON) &&\
  ((COM_TX_IPDU_GROUP_COUNT_MAX>0) || (COM_RX_IPDU_GROUP_COUNT_MAX >0))) || \
  ((COM_TX_IPDU_GROUP_COUNT>0) || (COM_RX_IPDU_GROUP_COUNT >0))) && \
  (COM_IPDUGROUP_COUNTER_SIZE>0))
#define COM_START_SEC_CODE
#include "MemMap.h"
/* @Trace: SRS_Com_00218, SRS_Com_02090, SRS_Com_02099*/
/* polyspace-begin CODE-METRIC:PATH [Justified:Low] "High risk of code changes: Changes have wide impact" */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "High risk of code changes: High frequency of use" */
FUNC(void, COM_CODE) Com_IpduGroupStart(Com_IpduGroupIdType IpduGroupId,
  boolean Initialize)
{
  /* @Trace: Com_SUD_API_00187 */
  /* polyspace:begin<MISRA-C:1.1:Not a defect:Justify with annotations> Code structure for optimal performance */
  /* Pointer to Ipdu group structure */
  P2CONST(Com_IpduGroup, AUTOMATIC, COM_CONST) LpIpduGroup;
  PduIdType LddPduIndex;

  /* Local variable to store no. Of Ipdus */
  PduIdType LddNoOfIpdus;

  #if(COM_TX_IPDU == STD_ON)
  boolean blIpduGrp;
  #endif

  Com_IpduGroupIdType LddIpduGroupId;
  /* Local variable carrying I-PDU Group Enable status */
  uint8 LucIpduGrpEnStatus;
  uint16 LusIpduGroupEnableCounter;
  #if(COM_DEV_ERROR_DETECT == STD_ON)
  uint8 LucReturnValue;
  LucReturnValue = E_OK;
  /* Check whether module is initialized */
  COM_DET_INIT_STATUS_CHECK_FLAG(COMSERVICEID_IPDUGROUPSTART);
  /* Check whether I-PDU group ID is out of range */
  #if (COM_VARIANT_POSTBUILD_SUPPORT == STD_OFF)
  /* @Trace: Com_SUD_API_01311 */
  COM_DET_IPDUGROUPID_RANGE_CHECK_FLAG(COMSERVICEID_IPDUGROUPSTART);
  /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
  #else
  /* @Trace: Com_SUD_API_01312 */
  COM_DET_IPDUGROUPID_RANGE_CHECK_FLAG_PB(COMSERVICEID_IPDUGROUPSTART);
  #endif
  if(LucReturnValue == (uint8)E_OK)
  #endif
  {
    /* @Trace: Com_SUD_API_00188 */
    LddIpduGroupId = IpduGroupId;
    /* Get the pointer to the I-PDU group structure */
    LpIpduGroup = &Com_GaaIpduGroup[LddIpduGroupId];
    /* Get the enable status of I-PDU Group */
    LucIpduGrpEnStatus = Com_GaaIpduGrpEnStatus[LpIpduGroup->usGroupIndex];

    if((LucIpduGrpEnStatus & (LpIpduGroup->ucStatusMask)) == COM_FALSE)
    /*Check this IPDU Grp is already enable */
    {
      SchM_Enter_Com_IPDU_GROUP_STATUS_PROTECTION();
      Com_GaaIpduGroupEnableCounter[LpIpduGroup->usIpduGroupCounterIndex]++;
      LusIpduGroupEnableCounter = Com_GaaIpduGroupEnableCounter[LpIpduGroup->usIpduGroupCounterIndex];
      SchM_Exit_Com_IPDU_GROUP_STATUS_PROTECTION();
      if (LusIpduGroupEnableCounter == (uint16)COM_ONE)
      {
        #if(COM_TX_IPDU == STD_ON)
        blIpduGrp = COM_TRUE;
        /* Get the number of Tx I-PDUs  */
        LddNoOfIpdus = (PduIdType) LpIpduGroup->ddNoOfTxIpdus;
        LddPduIndex = (PduIdType) LpIpduGroup->ddTxIpduIndex;
        /*Check this IPDu grp has Tx Ipdu */
        /* polyspace +1 DEFECT:DEAD_CODE MISRA-C3:14.3 MISRA-C3:2.1 [Justified:Low] "Dead Code by Configuration" */
        if(LddNoOfIpdus != 0)
        {
          while(LddNoOfIpdus != (PduIdType)COM_ZERO)
          {
            /* @Trace: Com_SUD_API_00211 */
            --LddNoOfIpdus;
            /* Start Tx IPDUs in this IPDU grp */
            Com_StartTxIPDUs(LddPduIndex, Initialize, blIpduGrp);
            ++LddPduIndex;
          }
        }
        #endif /*end of (COM_TX_IPDU == STD_ON) */

        #if(COM_RX_IPDU == STD_ON)
        /* @Trace: Com_SUD_API_00191 */
        /* Get the number of Tx I-PDUs  */
        LddNoOfIpdus = (PduIdType) LpIpduGroup->ddNoOfRxIpdus;
        /* Get the group index */
        LddPduIndex = (PduIdType) LpIpduGroup->ddRxIpduIndex;
        /*Check this IPDu grp has Tx Ipdu */
        /* polyspace-begin CWE:561 CWE:570 CWE:571 [Justified:Low] "Depends on CanIf Configurations" */
        /* polyspace +1 DEFECT:DEAD_CODE MISRA-C3:14.3 MISRA-C3:2.1 [Justified:Low] "Dead Code by Configuration" */
        if(LddNoOfIpdus != 0)
        {
          while(LddNoOfIpdus != (PduIdType)COM_ZERO)
          {
            /* @Trace: Com_SUD_API_00192 */
            --LddNoOfIpdus;
            /* Start Rx IPDUs in this IPDU grp */
            /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
            #if (COM_VARIANT_POSTBUILD_SUPPORT == STD_ON)
            /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
            #if (COM_RX_IPDU_GROUP_COUNT_MAX > COM_MACRO_ZERO)
            Com_StartRxIPDUs(LddPduIndex, Initialize, IpduGroupId);
            #endif
            #else
            #if (COM_RX_IPDU_GROUP_COUNT > COM_MACRO_ZERO)
            Com_StartRxIPDUs(LddPduIndex, Initialize, IpduGroupId);
            #endif
            #endif
            ++LddPduIndex;
          }
        }
        /* polyspace-end CWE:561 CWE:570 CWE:571 [Justified:Low] "Depends on CanIf Configurations" */
        #endif /*end of (COM_RX_IPDU == STD_ON) */
      }
      /* @Trace: Com_SUD_API_00189 */
      /* Enable Ipdu Group Status */
      SchM_Enter_Com_IPDU_GROUP_STATUS_PROTECTION();
      Com_GaaIpduGrpEnStatus[LpIpduGroup->usGroupIndex] |=
                                                (LpIpduGroup->ucStatusMask);
      /* polyspace-begin CWE:561 CWE:570 CWE:571 [Justified:Low] "Depends on CanIf Configurations" */
      /* polyspace +1 DEFECT:DEAD_CODE MISRA-C3:14.3 MISRA-C3:2.1 [Justified:Low] "Dead Code by Configuration" */
      if(COM_TRUE == (LpIpduGroup->blRxDmEnabled))
      {
        if (COM_FALSE == (Com_GaaIpduGrpDmStatus[LpIpduGroup->usGroupIndex] & (LpIpduGroup->ucStatusMask)))
        {
          /* @Trace: Com_SUD_API_00189 */
          /* Enable Ipdu Group DM Status */
          Com_GaaIpduGrpDmStatus[LpIpduGroup->usGroupIndex] |=
                                                    (LpIpduGroup->ucStatusMask);
          Com_GaaIpduGroupDMCounter[LpIpduGroup->usIpduGroupCounterIndex] ++;
        }
      }
      /* polyspace-end CWE:561 CWE:570 CWE:571 [Justified:Low] "Depends on CanIf Configurations" */
      SchM_Exit_Com_IPDU_GROUP_STATUS_PROTECTION();
    } /* @End if(((Com_GaaIpduGrpEnStatus[LpIpduGroup->usGroupIndex] &
            (LpIpduGroup->ucStatusMask)) == COM_FALSE) &&
            (LddIpduGroupId <= ((uint8)COM_IPDUGROUP_COUNT - COM_ONE))) */
  }
}
/* polyspace-end CODE-METRIC:PATH [Justified:Low] "High risk of code changes: Changes have wide impact" */
/* polyspace-end CODE-METRIC:VG [Justified:Low] "High risk of code changes: High frequency of use" */
#define COM_STOP_SEC_CODE
#include "MemMap.h"
#else
#define COM_START_SEC_CODE
#include "MemMap.h"
FUNC(void, COM_CODE) Com_IpduGroupStart(Com_IpduGroupIdType IpduGroupId,
  boolean Initialize)
{
  /* @Trace: Com_SUD_API_01313 */
  COM_UNUSED(IpduGroupId);
  COM_UNUSED(Initialize);
}
#define COM_STOP_SEC_CODE
#include "MemMap.h"
#endif

/*******************************************************************************
** Function Name        : Com_StopTxIPDUs                                     **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Sub function of Com_IpduGroupStop                   **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Cyclic                                              **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Function(s) invoked    :                            **
*******************************************************************************/

#if(COM_TX_IPDU == STD_ON)
#if (((COM_VARIANT_POSTBUILD_SUPPORT == STD_OFF) && (COM_TX_IPDU_GROUP_COUNT > COM_MACRO_ZERO))\
    || ((COM_VARIANT_POSTBUILD_SUPPORT == STD_ON) && (COM_TX_IPDU_GROUP_COUNT_MAX > COM_MACRO_ZERO)))
#define COM_START_SEC_CODE
#include "MemMap.h"
/* polyspace-begin CODE-METRIC:LEVEL [Justified:Low] "High risk of code changes: High frequency of use" */
static FUNC(void, COM_CODE) Com_StopTxIPDUs(
  P2CONST(Com_IpduGroup, AUTOMATIC, COM_CONST) LpIpduGroup)
{
  /* @Trace: Com_SUD_API_01407 */
  /* Local variable to store no. Of Ipdus */
  PduIdType LddNoOfIpdus;
  /* Local variable to store Com Ipdu handle ID */
  PduIdType LddPduIndex;
  PduIdType LddIpduHandleId;
  #if((COM_TX_IPDU_ERRORNOTIFY == STD_ON) || \
    (COM_TX_IPDU_COUNTER_ENABLED == STD_ON))
  P2CONST(Com_TxIpdu, AUTOMATIC, COM_CONST) LpTxIpdu;
  #endif
  #if(COM_TX_IPDU_ERRORNOTIFY == STD_ON)
  /* Pointer to Tx Ipdu confirm structure */
  P2CONST(Com_TxIpduConfirm, AUTOMATIC, COM_CONST) LpTxIpduConfirm;
  /* Pointer to signal error Call back structure */
  P2CONST(Com_SigErrorCbk, AUTOMATIC, COM_CONST) LpSigErrorCbk;
  #endif
  #if(COM_TX_IPDU_ERRORNOTIFY == STD_ON)
  uint8 LddNoOfCount;
  Com_ErrCbkCountType LddSigErrorCbkIndex;
  #if (STD_ON == COM_MULTI_CORE_SUPPORT)
  uint8 CoreMaskCheck;
  uint8 CoreIdCheck;
  uint8 CoreIdMask;
  CoreIdType CoreId;
  /* create mask of core id */
  CoreId = GetCoreID();
  CoreIdMask = COM_ONE<<CoreId;
  #endif /* (STD_ON == COM_MULTI_CORE_SUPPORT) */
  #endif
  #if(COM_TX_IPDU_COUNTER_ENABLED == STD_ON)
  P2CONST(Com_TxIpduCounter, AUTOMATIC, COM_CONST) LpTxIpduCounter;
  P2CONST(Com_TxPack, AUTOMATIC, COM_CONST) LpTxPack;
  uint8 LucTxIpduCntVal;
  #endif
  /* Get the number of Tx I-PDUs  */
  LddNoOfIpdus = (PduIdType) LpIpduGroup->ddNoOfTxIpdus;
  LddPduIndex = (PduIdType) LpIpduGroup->ddTxIpduIndex;
  /* Loop for all PDUs */
  while(LddNoOfIpdus != (PduIdType)COM_ZERO)
  {
    /* @Trace: Com_SUD_API_00196 */
    --LddNoOfIpdus;
    /* polyspace +1 RTE:OBAI [Not a defect:Low] "Array access index is in-bounds. This is assured by generator" */
    LddIpduHandleId = (PduIdType)Com_GaaTxIpduGroup[LddPduIndex];
    LddPduIndex++;
    if((uint16)COM_ZERO < Com_GaaTxIpduStatus[LddIpduHandleId])
    {
      /* @Trace: Com_SUD_API_01794 */
      /* change the status */
      Com_GaaTxIpduStatus[LddIpduHandleId]--;
    }

    if(Com_GaaTxIpduStatus[LddIpduHandleId] == (PduIdType)COM_ZERO)
    {
      /* @Trace: Com_SUD_API_00197 */
      #if((COM_TX_IPDU_ERRORNOTIFY == STD_ON) || \
      (COM_TX_IPDU_COUNTER_ENABLED == STD_ON))
      /* Get the pointer to Tx Ipdu */
      LpTxIpdu = &Com_GaaTxIpdu[LddIpduHandleId];
      #endif
      #if(COM_TX_IPDU_ERRORNOTIFY == STD_ON)
      if((Com_GaaTxIpduStatusBit[LddIpduHandleId] &
                                    COM_TX_REQ_STATUS_MASK) != COM_FALSE)
      {
        if(LpTxIpdu->ddTxPduConfirmIndex != COM_INVALID_TXID_PARAM)
        {
          /* @Trace: Com_SUD_API_00198*/
          /* Get the pointer to Tx Confirmation Structure */
          LpTxIpduConfirm =
                    &Com_GaaTxIpduConfirm[LpTxIpdu->ddTxPduConfirmIndex];
          /* Get the number of signals configured for call-back
            notification */
          LddNoOfCount = LpTxIpduConfirm->ucNoOfSigErrorCbk;
          /* Check whether number of signal call-back notification
          count is not equal to zero */
          /* polyspace-begin CWE:571 [Not a defect:Low] "Depends on CanIf Configurations" */
          /* polyspace +1 MISRA-C3:14.3 DEFECT:DEAD_CODE [Not a defect:Low] "Config-dependent variable from struct, unpredictable by static analysis." */
          if(LddNoOfCount != COM_ZERO)
          {
            /* @Trace: Com_SUD_API_00199 */
            /* Get the pointer to SigErrorCbk structure */
            LddSigErrorCbkIndex = LpTxIpduConfirm->ddSigErrCbkIndex;
            LpSigErrorCbk =
                &Com_GaaSigErrorCbk[LddSigErrorCbkIndex];
            /* Loop for all the signals configured for timeout error

            notification */
            do
            {
              #if (STD_ON == COM_MULTI_CORE_SUPPORT)
              /* @Trace: Com_SUD_API_00200 */
              CoreMaskCheck =
                Com_GaaSigErrorCbkPositionMask[LddSigErrorCbkIndex];
              if(COM_ZERO != (CoreMaskCheck & CoreIdMask))
              {
                /* @Trace: Com_SUD_API_00201 */
                #endif /* (STD_ON == COM_MULTI_CORE_SUPPORT) */
                /* Invoke the error notification function  */
                /* polyspace +1 RTE:IDP [Not a defect:Low] "Pointer is not null and inside its bound. This is assured by generator" */
                (LpSigErrorCbk->pSigErrorCbk)();
                #if (STD_ON == COM_MULTI_CORE_SUPPORT)
              }
              else
              {
                /* @Trace: Com_SUD_API_00202 */
                SchM_Enter_Com_SWITCH_CORE_PROTECTION_AREA();
                Com_GaaSigErrorCbkFlag[LddSigErrorCbkIndex] = CoreMaskCheck;
                SchM_Exit_Com_SWITCH_CORE_PROTECTION_AREA();
                /* Get ptr of notify function */
                CoreIdCheck = CoreMaskCheck >> COM_ONE;
                /* Trigger Ioc write */
                (void)Com_GaaMulticoreNotifyList[CoreIdCheck](COM_TRUE);
              }
              #endif /* (STD_ON == COM_MULTI_CORE_SUPPORT) */

              /* @Trace: Com_SUD_API_00203 */
              /* Get the pointer to n SigErrorCbk structure */
              LddSigErrorCbkIndex++;
              LpSigErrorCbk =
                &Com_GaaSigErrorCbk[LddSigErrorCbkIndex];
              /* Decrement the signal error notification
              call-back count */
              LddNoOfCount--;
            }while(LddNoOfCount != COM_ZERO);

          } /* Check whether number of error callback is configured */
          /* polyspace-end CWE:571 [Not a defect:Low] "Depends on CanIf Configurations" */
        }
      } /* Check whether Tx Request bit is set to true */
      #endif /*#if(COM_TX_IPDU_ERRORNOTIFY == STD_ON))*/

      #if(COM_TX_IPDU_COUNTER_ENABLED == STD_ON)
      if(LpTxIpdu->ddTxIpduCounter != COM_INVALID_TXID_PARAM)
      {
        /* @Trace: Com_SUD_API_00204 */
        /* Get the pointer to Tx I-PDU counter structure */
        LpTxIpduCounter =
          &Com_GaaTxIpduCounter[LpTxIpdu->ddTxIpduCounter];
        Com_GaaTxIpduCountVal[LpTxIpduCounter->ucTxIpduCountData] =
              COM_ZERO;
        /* Get the pointer to TxPack structure */
        LpTxPack = &Com_GaaTxPack[LpTxIpduCounter->ddTxPackIndex];
        /* Get the present counter data */
        LucTxIpduCntVal =
          Com_GaaTxIpduCountVal[LpTxIpduCounter->ucTxIpduCountData];
        /* Apply wrap around mask to the counter data */
        LucTxIpduCntVal &= LpTxIpduCounter->ucTxIpduCntWrpMask;
        #if(COM_SIG_WR_FUNC_COUNT > COM_MACRO_ZERO)
        /* @Trace: SWS_Com_00472, SWS_Com_00674, SWS_Com_00829 */
        /* Invoke write function to pack counter data to I-PDU buffer */

        (void)Com_PackRequestWrite(LpTxPack,
        (P2CONST(void, AUTOMATIC, COM_CONST))&LucTxIpduCntVal);
        #endif
        /* Load present counter data in buffer */
        Com_GaaTxIpduCountVal[LpTxIpduCounter->ucTxIpduCountData] =
        LucTxIpduCntVal;
      }
      #endif
    }
  }
}
/* polyspace-end CODE-METRIC:LEVEL [Justified:Low] "High risk of code changes: High frequency of use" */
#define COM_STOP_SEC_CODE
#include "MemMap.h"
#endif
#endif /*End of Tx IPDU*/


/*******************************************************************************
** Function Name        : Com_StopRxIPDUs                                     **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Sub function of Com_IpduGroupStop                   **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Cyclic                                              **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Function(s) invoked    :                            **
*******************************************************************************/

#if(COM_RX_IPDU == STD_ON)
#if (((COM_VARIANT_POSTBUILD_SUPPORT == STD_OFF) && (COM_RX_IPDU_GROUP_COUNT > COM_MACRO_ZERO))\
    || ((COM_VARIANT_POSTBUILD_SUPPORT == STD_ON) && (COM_RX_IPDU_GROUP_COUNT_MAX > COM_MACRO_ZERO)))
#define COM_START_SEC_CODE
#include "MemMap.h"
static FUNC(void, COM_CODE) Com_StopRxIPDUs(
  P2CONST(Com_IpduGroup, AUTOMATIC, COM_CONST) LpIpduGroup)
{
  /* @Trace: Com_SUD_API_00205 */
  /* Local variable to store no. Of Ipdus */
  PduIdType LddNoOfIpdus;
  /* Local variable to store Com Ipdu handle ID */
  PduIdType LddPduIndex;
  PduIdType LddIpduHandleId;
  /* Get the number of Rx I-PDUs  */
  LddNoOfIpdus = (PduIdType) LpIpduGroup->ddNoOfRxIpdus;
  LddPduIndex = (PduIdType) LpIpduGroup->ddRxIpduIndex;
  /* Loop for all PDUs */
  while(LddNoOfIpdus != (PduIdType)COM_ZERO)
  {
    /* @Trace: Com_SUD_API_00206 */
    /* polyspace +1 RTE:OBAI [Not a defect:Low] "Array access index is in-bounds. This is assured by generator" */
    LddIpduHandleId = (PduIdType)Com_GaaRxIpduGroup[LddPduIndex];
    --LddNoOfIpdus;
    LddPduIndex++;
    if((uint16) COM_ZERO < Com_GaaRxIpduStatus[LddIpduHandleId])
    {
      /* @Trace: Com_SUD_API_01795 */
      Com_GaaRxIpduStatus[LddIpduHandleId]--;
    }
  }
  #if((COM_RX_IPDU_DM == STD_ON) || \
      (COM_RX_SIGNAL_UBDM == STD_ON) || \
      (COM_RX_SIGGROUP_UBDM == STD_ON))
  /* Check whether requested I-PDU group is active for Deadline
    monitoring */
  if((Com_GaaIpduGrpDmStatus[LpIpduGroup->usGroupIndex] &
                              (LpIpduGroup->ucStatusMask)) != COM_FALSE)
  {
    /* Get the number of Rx I-PDUs  */
    LddNoOfIpdus = (PduIdType) LpIpduGroup->ddNoOfRxIpdus;

    LddPduIndex = (PduIdType) LpIpduGroup->ddRxIpduIndex;
    /* Loop for all PDUs */
    while(LddNoOfIpdus != (PduIdType)COM_ZERO)
    {
      /* @Trace: Com_SUD_API_00208 */
      LddIpduHandleId = Com_GaaRxIpduGroup[LddPduIndex];
      --LddNoOfIpdus;
      LddPduIndex++;
      /* polyspace +1 RTE:UNR [Not a defect:Low] "The section is reachable in another configuration" */
      if((Com_GaaRxIpdu[LddIpduHandleId].ucRxConfig &
                                      COM_RX_DM_CONFIG_MASK) != COM_FALSE)
      {
        #if(COM_RX_IPDU_DM == STD_ON)
        if((uint16)COM_ZERO <
          Com_GaaRxDmStatus[Com_GaaRxIpdu[LddIpduHandleId].ddRxIpduDmIndex])
        {
          if(Com_GaaIpduGroupDMCounter[LpIpduGroup->usIpduGroupCounterIndex] == COM_ONE)
          {
            /* @Trace: Com_SUD_API_00209 */
            Com_GaaRxDmStatus[Com_GaaRxIpdu[LddIpduHandleId].ddRxIpduDmIndex]--;
          }
        }
        #else
          /* Do nothing */
          (void)0;
        #endif
      }
    }
  } /* Check whether deadline monitoring is active */
  #endif /* Dead line Monitoring */
}
#define COM_STOP_SEC_CODE
#include "MemMap.h"
#endif
#endif /*End of Rx IPDU*/


/*********************************************************************************
** Function Name        : Com_IpduGroupStop                                     **
**                                                                              **
** Service ID           : NA                                                    **
**                                                                              **
** Description          : This Internal function stops a                        **
**                        pre-configured I-PDU group.                           **
**                                                                              **
** Sync/Async           : Synchronous                                           **
**                                                                              **
** Re-entrancy          : Reentrant for different I-PDU groups.                 **
**                        Non-Reentrant for same I-PDU group.                   **
**                                                                              **
** Input Parameters     : IpduGroupId                                           **
**                                                                              **
** InOut parameter      : None                                                  **
**                                                                              **
** Output Parameters    : None                                                  **
**                                                                              **
** Return parameter     : None                                                  **
**                                                                              **
** Preconditions        : None                                                  **
**                                                                              **
** Remarks              : Global Variable(s)     : Com_GaaIpduGroup             **
**                                                 Com_GaaIpduGrpEnStatus       **
**                                                 Com_GaaTxIpduGroup           **
**                                                 Com_GaaTxIpduStatus          **
**                                                 Com_GaaTxIpduStatusBit       **
**                                                 Com_GaaTxIpdu                **
**                                                 Com_GaaTxIpduConfirm         **
**                                                 Com_GaaSigErrorCbk           **
**                                                 Com_GaaTxIpduCounter         **
**                                                 Com_GaaTxIpduCountVal        **
**                                                 Com_GaaRxIpduGroup           **
**                                                 Com_GaaRxIpduStatus          **
**                                                 Com_GaaIpduGrpDmStatus       **
**                                                 Com_GaaRxIpdu                **
**                                                 Com_GaaRxDmStatus            **
**                                                 Com_GaaIpduGroupEnableCounter**
**                                                 Com_GaaIpduGroupDMCounter    **
**                        Function(s) invoked    : SchM_Enter_xxx()             **
**                                                 SchM_Exit_xxx()              **
**                                                 pSigErrorCbk                 **
**                                                 Com_TxZeroCounterUpdate()    **
*********************************************************************************/
#if ((((COM_VARIANT_POSTBUILD_SUPPORT == STD_ON) &&\
  ((COM_TX_IPDU_GROUP_COUNT_MAX>0) || (COM_RX_IPDU_GROUP_COUNT_MAX >0))) || \
  ((COM_TX_IPDU_GROUP_COUNT>0) || (COM_RX_IPDU_GROUP_COUNT >0))) && \
  (COM_IPDUGROUP_COUNTER_SIZE>0))
/* @Trace: Com_SUD_API_01319 */
#define COM_START_SEC_CODE
#include "MemMap.h"
/* @Trace: SRS_Com_00218, SRS_Com_02090*/
/* polyspace-begin CODE-METRIC:PATH [Justified:High] "High risk of code changes: Changes have wide impact" */
FUNC(void, COM_CODE) Com_IpduGroupStop(Com_IpduGroupIdType IpduGroupId)
{
  /* @Trace: Com_SUD_API_00193 */
  /* Pointer to Ipdu group structure */
  P2CONST(Com_IpduGroup, AUTOMATIC, COM_CONST) LpIpduGroup;
  /* Local variable carrying I-PDU Group Enable status */
  uint8 LucIpduGrpEnStatus;
  uint16 LusIpduGroupEnableCounter;
  #if(COM_DEV_ERROR_DETECT == STD_ON)
  uint8 LucReturnValue;
  LucReturnValue = E_OK;
  /* Check whether module is initialized */
  COM_DET_INIT_STATUS_CHECK_FLAG(COMSERVICEID_IPDUGROUPSTOP);
  /* Check whether I-PDU group ID is out of range */
  #if (COM_VARIANT_POSTBUILD_SUPPORT == STD_OFF)
  /* @Trace: Com_SUD_API_01314 */
  COM_DET_IPDUGROUPID_RANGE_CHECK_FLAG(COMSERVICEID_IPDUGROUPSTOP);
  /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
  #else
  /* @Trace: Com_SUD_API_01315 */
  COM_DET_IPDUGROUPID_RANGE_CHECK_FLAG_PB(COMSERVICEID_IPDUGROUPSTOP);
  #endif
  /* Get the pointer to the I-PDU group structure */
  if(LucReturnValue == (uint8)E_OK)
  #endif
  {
    /* @Trace: Com_SUD_API_00194 */
    LpIpduGroup = &Com_GaaIpduGroup[IpduGroupId];
    /* Get the enable status of I-PDU Group */
    LucIpduGrpEnStatus = Com_GaaIpduGrpEnStatus[LpIpduGroup->usGroupIndex];
      /* stops only one Ipdu group since an Ipdu can be
    stopped only if it is stopped in all the Ipdu Groups
    it is contained in */
    /* IpduGroupId range checked at COM_DET_IPDUGROUPID_RANGE_CHECK_FLAG_PB */
    if((LucIpduGrpEnStatus & (LpIpduGroup->ucStatusMask)) != COM_FALSE)
    {
      SchM_Enter_Com_IPDU_GROUP_STATUS_PROTECTION();
      if (Com_GaaIpduGroupEnableCounter[LpIpduGroup->usIpduGroupCounterIndex] > 0) {
        Com_GaaIpduGroupEnableCounter[LpIpduGroup->usIpduGroupCounterIndex]--;
        LusIpduGroupEnableCounter = Com_GaaIpduGroupEnableCounter[LpIpduGroup->usIpduGroupCounterIndex];
      }
      else {
        LusIpduGroupEnableCounter = COM_INVALID_VALUE_PARAM;
      }
      SchM_Exit_Com_IPDU_GROUP_STATUS_PROTECTION();
      if (LusIpduGroupEnableCounter == (uint16)COM_ZERO)
      {
        #if(COM_TX_IPDU == STD_ON)
        Com_StopTxIPDUs(LpIpduGroup);
        #endif
        #if(COM_RX_IPDU == STD_ON)
        #if (((COM_VARIANT_POSTBUILD_SUPPORT == STD_OFF) && (COM_RX_IPDU_GROUP_COUNT > COM_MACRO_ZERO))\
        || ((COM_VARIANT_POSTBUILD_SUPPORT == STD_ON) && (COM_RX_IPDU_GROUP_COUNT_MAX > COM_MACRO_ZERO)))
        Com_StopRxIPDUs(LpIpduGroup);
        #endif
        #endif
      }
      /* @Trace: Com_SUD_API_00195 */
      SchM_Enter_Com_IPDU_GROUP_STATUS_PROTECTION();
	    /* Disable Ipdu Group Status */
      Com_GaaIpduGrpEnStatus[LpIpduGroup->usGroupIndex] &=
                                          (uint8)(~(LpIpduGroup->ucStatusMask));
      /* polyspace-begin CWE:561 CWE:570 CWE:571 [Justified:Low] "Depends on CanIf Configurations" */
      /* polyspace +1 DEFECT:DEAD_CODE MISRA-C3:14.3 MISRA-C3:2.1 [Justified:Low] "Dead Code by Configuration" */
      if (COM_TRUE == (LpIpduGroup->blRxDmEnabled))
      {
        if ((Com_GaaIpduGrpDmStatus[LpIpduGroup->usGroupIndex] & (LpIpduGroup->ucStatusMask)) != COM_FALSE)
        {
          if ((uint16)COM_ZERO < Com_GaaIpduGroupDMCounter[LpIpduGroup->usIpduGroupCounterIndex])
          {
            Com_GaaIpduGroupDMCounter[LpIpduGroup->usIpduGroupCounterIndex]--;
          }
		      /* Disable Ipdu Group DM Status */
          Com_GaaIpduGrpDmStatus[LpIpduGroup->usGroupIndex] &= (uint8)(~(LpIpduGroup->ucStatusMask));
        }
      }
      /* polyspace-end CWE:561 CWE:570 CWE:571 [Justified:Low] "Depends on CanIf Configurations" */
      SchM_Exit_Com_IPDU_GROUP_STATUS_PROTECTION();
    }
  }
}
/* polyspace-end CODE-METRIC:PATH [Justified:High] "High risk of code changes: Changes have wide impact" */
#define COM_STOP_SEC_CODE
#include "MemMap.h"
#else
#define COM_START_SEC_CODE
#include "MemMap.h"
FUNC(void, COM_CODE) Com_IpduGroupStop(Com_IpduGroupIdType IpduGroupId)
{
  /* @Trace: Com_SUD_API_01316 */
  COM_UNUSED(IpduGroupId);
}
#define COM_STOP_SEC_CODE
#include "MemMap.h"
#endif

#if (((COM_VARIANT_POSTBUILD_SUPPORT == STD_ON) &&\
  ((COM_TX_IPDU_GROUP_COUNT_MAX>0) || (COM_RX_IPDU_GROUP_COUNT_MAX >0))) || \
  ((COM_TX_IPDU_GROUP_COUNT>0) || (COM_RX_IPDU_GROUP_COUNT >0)))
/*******************************************************************************
** Function Name        : Com_IpduStatusInit                                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This internal function init IpduStatus              **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Reentrant                                       **
**                                                                            **
** Input Parameters     :                                                     **
**                                                                            **
** InOut parameter      :                                                     **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Com_GaaIpduGroup              **
**                        Function(s) invoked : Det_ReportError()             **
*******************************************************************************/
#if(COM_TX_IPDU == STD_ON)
#define COM_START_SEC_CODE
#include "MemMap.h"
static FUNC(void, COM_CODE) Com_IpduStatusInit(PduIdType LddIpduHandleId,
  boolean Initialize)
{
  /* Check if initialization is equal to true then clear all bits */
  if(COM_TRUE == Initialize)
  {
    /* @Trace: Com_SUD_API_00214 */
    Com_GaaTxIpduStatusBit[LddIpduHandleId] &= (COM_TX_TMS_STATUS_MASK);
  }
  else
  {
    /* @Trace: Com_SUD_API_00215 */
    Com_GaaTxIpduStatusBit[LddIpduHandleId] &= ((COM_TX_TMS_STATUS_MASK) |
                                                (COM_TX_PT_STATUS_MASK) |
                                                (COM_TX_RETRY_STATUS_MASK));
  }
}
#define COM_STOP_SEC_CODE
#include "MemMap.h"
#endif

/*******************************************************************************
** Function Name        : Com_ProcessIpduFilterStatus                         **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This internal function start for Ipdu filter status **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Reentrant                                       **
**                                                                            **
** Input Parameters     :                                                     **
**                                                                            **
** InOut parameter      :                                                     **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Com_GaaIpduGroup              **
**                        Function(s) invoked : Det_ReportError()             **
*******************************************************************************/
#define COM_START_SEC_CODE
#include "MemMap.h"
#if(COM_TX_IPDU == STD_ON)
#if((COM_TX_IPDU_TMS_EXPLICIT == STD_ON) || \
    (COM_TX_IPDU_TMS_SIG_BASED == STD_ON) || \
    (COM_TX_IPDU_PT == STD_ON))
static FUNC(void, COM_CODE) Com_ProcessIpduFilterStatus(PduIdType LddIpduHandleId,
                             P2CONST(Com_TxIpdu, AUTOMATIC, COM_CONST) LpTxIpdu)
{
  /* @Trace: Com_SUD_API_01409 */
  #if(COM_TX_IPDU_TMS_SIG_BASED == STD_ON)
  #if(COM_FILTER_STATUS_COUNT > COM_MACRO_ZERO)
  P2CONST(Com_TxIpduModeSel, AUTOMATIC, COM_CONST) LpTxModeSelect;
  P2VAR(uint8, AUTOMATIC, COM_VAR) LpFilterStatus;
  uint8 LucFilterStatusIndex;
  #endif
  #endif

  #if((COM_TX_IPDU_TMS_SIG_BASED == STD_ON) ||\
    (COM_TX_IPDU_TMS_EXPLICIT == STD_ON))
  boolean LblFilterResult;
  #endif

  #if((COM_TX_IPDU_TMS_SIG_BASED == STD_ON) ||\
    (COM_TX_IPDU_TMS_EXPLICIT==STD_ON))

  #if(COM_TX_IPDU_PT == STD_ON)
  /* Pointer to Tx mode structure */
  P2CONST(Com_TxMode, AUTOMATIC, COM_CONST) LpTxMode;
  #endif

  LblFilterResult = COM_TRUE;

  #if(COM_TX_IPDU_TMS_EXPLICIT == STD_ON)
  if(LpTxIpdu->ucTxConfigExtn == COM_TRUE)
  {
    /* @Trace: Com_SUD_API_00217 */
    LblFilterResult = (boolean)
      (Com_GaaTxIpduStatusBit[LddIpduHandleId] & COM_TX_TMS_STATUS_MASK);
  }
  #endif

  #if(COM_TX_IPDU_TMS_SIG_BASED == STD_ON)
  if((LpTxIpdu->ucTxConfig & COM_TX_IPDU_TMS_CONFIG_MASK) != COM_FALSE)
  {
    /* @Trace: Com_SUD_API_00218 */
    LblFilterResult = COM_FALSE;
    /* polyspace +1 RTE:IDP [Not a defect:Low] "Pointer is not null and inside its bound. This is assured by generator" */
    #if(COM_FILTER_STATUS_COUNT > COM_MACRO_ZERO)
    LpTxModeSelect = LpTxIpdu->pTxModeSelect;
    /* Get the pointer to filter status */
    LucFilterStatusIndex = LpTxModeSelect->ucFilterStatusIndex;
    LpFilterStatus =
          &Com_GaaFilterStatus[LucFilterStatusIndex];
    /* Update filter status */
    Com_IpduFilterStatusUpdate(LpTxModeSelect, LpFilterStatus,
      &LblFilterResult, &LucFilterStatusIndex);
    #endif
  }
  #endif /* #if(COM_TX_IPDU_TMS_SIG_BASED == STD_ON) */

  #if(COM_TX_IPDU_PT == STD_ON)
  if((Com_GaaTxIpduStatusBit[LddIpduHandleId]&COM_TX_TMS_STATUS_MASK) !=
    LblFilterResult)
  {
    /* @Trace: Com_SUD_API_00219 */
    /* Get the pointer to Tx Mode */
    LpTxMode = &Com_GaaTxMode[LpTxIpdu->ddTrueTxModeIndex];

    if(COM_FALSE == LblFilterResult)
    {
      /* @Trace: Com_SUD_API_00220 */
      LpTxMode =
      &Com_GaaTxMode[LpTxIpdu->ddTrueTxModeIndex
      +(PduIdType)COM_ONE];
    }
    if(((LpTxMode->ucTxMode) <= COM_TX_MIXEDNTIMES_MODE) &&
                      ((LpTxMode->ucTxMode) != COM_TX_NONE_MODE))
    {
      /* @Trace: Com_SUD_API_00221 */
      /* Load the the periodic timer with offset value */
      /* polyspace +1 RTE:OBAI [Not a defect:Low] "Array access index is in-bounds. This is assured by generator" */
      Com_GaaTxPeriodicTimer[LpTxIpdu->ddTxPeriodicTimerIndex] =
                                  (LpTxMode->usOffsetValue);
    } /* Check whether Tx mode of the I-PDU is periodic or mixed */
  }
  #endif

  /* @Trace: Com_SUD_API_00222 */
  Com_GaaTxIpduStatusBit[LddIpduHandleId]
      &= (uint16)(COM_TX_TMS_STATUS_CLEAR_MASK);
  Com_GaaTxIpduStatusBit[LddIpduHandleId]
      |= LblFilterResult;
  #else
  /* @Trace: Com_SUD_API_01317 */
  Com_GaaTxIpduStatusBit[LddIpduHandleId]
    |= (COM_TX_TMS_STATUS_MASK);
  #endif

  #if((COM_TX_IPDU_TMS_SIG_BASED == STD_OFF) && \
    (COM_TX_IPDU_TMS_EXPLICIT == STD_OFF))
  COM_UNUSED_PTR(LpTxIpdu);
  #endif
}
#endif
#endif
#define COM_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
** Function Name        : Com_ProcessIpduGrpStart                             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This internal function start initialization for     **
**                        IPDUs in group                                      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Reentrant                                       **
**                                                                            **
** Input Parameters     :                                                     **
**                                                                            **
** InOut parameter      :                                                     **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Com_GaaIpduGroup              **
**                        Function(s) invoked : Det_ReportError()             **
*******************************************************************************/
#define COM_START_SEC_CODE
#include "MemMap.h"
#if(COM_TX_IPDU == STD_ON)
#if((COM_TX_IPDU_TMS_SIG_BASED == STD_ON) ||\
  (COM_TX_IPDU_TMS_EXPLICIT == STD_ON))
static FUNC(void, COM_CODE) Com_ProcessIpduGrpStart(PduIdType LddIpduHandleId,
  boolean blIpduGrp, P2CONST(Com_TxIpdu, AUTOMATIC, COM_CONST) LpTxIpdu)
{
  /* @Trace: Com_SUD_API_01410 */
  #if(COM_TX_IPDU_DM == STD_ON)
  P2CONST(Com_TxMode, AUTOMATIC, COM_CONST) LpTxModeTrue;
  #if((COM_TX_IPDU_TMS_SIG_BASED == STD_ON) ||\
    (COM_TX_IPDU_TMS_EXPLICIT == STD_ON))
  P2CONST(Com_TxMode, AUTOMATIC, COM_CONST) LpTxModeFalse;
  #endif
  #endif

  /* polyspace-begin CWE:1071 [Not a defect:Low] "Depends on CanIf Configurations" */
  if (blIpduGrp == COM_TRUE)
  {
    #if(COM_TX_IPDU_DM == STD_ON)
    #if((COM_TX_IPDU_TMS_SIG_BASED == STD_ON) ||\
      (COM_TX_IPDU_TMS_EXPLICIT == STD_ON))
    if((COM_FALSE == (LpTxIpdu->ucTxConfig & COM_TX_IPDU_TMS_CONFIG_MASK))
        ||(COM_FALSE == LpTxIpdu->ucTxConfigExtn))
    #endif
    {
      /* @Trace: Com_SUD_API_00235 */
      LpTxModeTrue = &Com_GaaTxMode[LpTxIpdu->ddTrueTxModeIndex];
      #if((COM_TX_IPDU_TMS_SIG_BASED == STD_ON) ||\
        (COM_TX_IPDU_TMS_EXPLICIT == STD_ON))
      LpTxModeFalse = LpTxModeTrue;
      #endif
      #if((COM_TX_IPDU_TMS_SIG_BASED == STD_ON) ||\
        (COM_TX_IPDU_TMS_EXPLICIT == STD_ON))
      if((((LpTxIpdu->ucTxConfig & COM_TX_IPDU_TMS_CONFIG_MASK)!= COM_ZERO) ||
        (LpTxIpdu->ucTxConfigExtn!=COM_FALSE))&&
        ((Com_GaaTxIpduStatusBit[LddIpduHandleId]&COM_TX_TMS_STATUS_MASK) !=
          COM_ZERO))
      {
        /* @Trace: Com_SUD_API_00236 */
        LpTxModeFalse =
        &Com_GaaTxMode[LpTxIpdu->ddTrueTxModeIndex
        +(PduIdType)COM_ONE];
      }
      #endif
      /* polyspace-begin CWE:561 CWE:570 CWE:571 [Justified:Low] "Depends on CanIf Configurations" */
      /* polyspace-begin MISRA-C3:14.3,2.1 DEFECT:DEAD_CODE RTE:UNR [Not a defect:Low] "The section is reachable in another configuration" */
      if((COM_TX_NONE_MODE == LpTxModeTrue->ucTxMode) &&
        (((LpTxIpdu->ucTxConfig & COM_TX_IPDU_TMS_CONFIG_MASK)
        != COM_FALSE)
        #if(COM_TX_IPDU_TMS_EXPLICIT == STD_ON)
        ||(LpTxIpdu->ucTxConfigExtn != COM_FALSE)
        #endif
        ))
      {
        /* @Trace: Com_SUD_API_00237 */
        #if((COM_TX_IPDU_TMS_SIG_BASED == STD_ON) ||\
          (COM_TX_IPDU_TMS_EXPLICIT == STD_ON))
        /* polyspace-begin CWE:561 CWE:570 CWE:571 [Justified:Low] "Depends on CanIf Configurations" */
        if(COM_TX_NONE_MODE == LpTxModeFalse->ucTxMode)
        #endif
        {
          /* polyspace +2 RTE:OBAI [Not a defect:Low] "Array access index is in-bounds. This is assured by generator" */
          Com_GaaTxDMTimer[LpTxIpdu->ddTxIpduDmIndex] =
          Com_GaaTxIpduDm[LpTxIpdu->ddTxIpduDmIndex].usDmTimeout
          + (uint16)COM_ONE;
          /* Set Request bit */
          Com_GaaTxIpduStatusBit[LddIpduHandleId]
            |= COM_TX_REQ_STATUS_MASK;
        }
        /* polyspace-end CWE:561 CWE:570 CWE:571 [Justified:Low] "Depends on CanIf Configurations" */
      }
      /* polyspace-end CWE:561 CWE:570 CWE:571 [Justified:Low] "Depends on CanIf Configurations" */
      /* polyspace-end MISRA-C3:14.3,2.1 DEFECT:DEAD_CODE RTE:UNR [Not a defect:Low] "The section is reachable in another configuration" */
    }
    #else
    /* Do nothing */
    (void)0;
    #endif
  }
  /* polyspace-end CWE:1071 [Not a defect:Low] "Depends on CanIf Configurations" */
  #if(COM_TX_IPDU_DM == STD_OFF)
  /* @Trace: Com_SUD_API_01551 */
  COM_UNUSED(LddIpduHandleId);
  COM_UNUSED_PTR(LpTxIpdu);
  #endif
}
#endif
#endif
#define COM_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
** Function Name        : Com_ProcessIpduTiming                               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This internal function start initialization for     **
**                        IPDUs related to timing                             **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Reentrant                                       **
**                                                                            **
** Input Parameters     :                                                     **
**                                                                            **
** InOut parameter      :                                                     **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Com_GaaIpduGroup              **
**                        Function(s) invoked : Det_ReportError()             **
*******************************************************************************/
#define COM_START_SEC_CODE
#include "MemMap.h"
#if(COM_TX_IPDU == STD_ON)
#if((COM_TX_IPDU_DM == STD_ON) || \
    (COM_TX_IPDU_PT == STD_ON))
static FUNC(void, COM_CODE) Com_ProcessIpduTiming(PduIdType LddIpduHandleId,
  P2CONST(Com_TxIpdu, AUTOMATIC, COM_CONST) LpTxIpdu,
  P2CONST(Com_TxMode, AUTOMATIC, COM_CONST) LpTxMode)
{
  #if(COM_TX_IPDU_DM == STD_ON)
  if((LpTxIpdu->ucTxConfig & COM_TX_IPDU_DM_CONFIG_MASK) != COM_FALSE)
  {
    /* @Trace: Com_SUD_API_00228 */
    /* polyspace +1 RTE:OBAI [Not a defect:Low] "Array access index is in-bounds. This is assured by generator" */
    Com_GaaTxDMTimer[LpTxIpdu->ddTxIpduDmIndex] = (uint16)COM_ZERO;
    if((((LpTxIpdu->ucTxConfig & COM_TX_IPDU_TMS_CONFIG_MASK) == COM_FALSE)
    #if(COM_TX_IPDU_TMS_EXPLICIT == STD_ON)
    ||(LpTxIpdu->ucTxConfigExtn == COM_FALSE)
    #endif
    )&& (LpTxMode->ucTxMode == COM_TX_NONE_MODE))
    {
      /* @Trace: Com_SUD_API_00229 */
      Com_GaaTxIpduStatusBit[LddIpduHandleId]
        |= COM_TX_DM_STATUS_MASK;
    }

      /* @Trace: Com_SUD_API_00230 */
      Com_GaaTxIpduStatusBit[LddIpduHandleId]
        |= COM_TX_DM_STATUS_MASK_1ST;
  }
  #endif
  #if(COM_TX_IPDU_PT == STD_ON)
  if(((LpTxMode->ucTxMode) <= COM_TX_MIXEDNTIMES_MODE) &&
          ((LpTxMode->ucTxMode) != COM_TX_NONE_MODE))
  {
    /* @Trace: Com_SUD_API_00231 */
    /* Load the the periodic timer with offset value */
    /* polyspace +1 RTE:OBAI [Not a defect:Low] "Array access index is in-bounds. This is assured by generator" */
    Com_GaaTxPeriodicTimer[LpTxIpdu->ddTxPeriodicTimerIndex] =
                      (LpTxMode->usOffsetValue);

  } /* Check whether Tx mode of the I-PDU is periodic or mixed */
  #endif
  #if(COM_TX_IPDU_DM == STD_OFF)
  /* @Trace: Com_SUD_API_01550 */
  COM_UNUSED(LddIpduHandleId);
  #endif
}
#endif
#endif
#define COM_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
** Function Name        : Com_StartTxIPDUs_TpIpduStatus                       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This internal function start initialization for     **
**                        IP IPDU status                                      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Reentrant                                       **
**                                                                            **
** Input Parameters     :                                                     **
**                                                                            **
** InOut parameter      :                                                     **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Com_GaaIpduGroup              **
**                        Function(s) invoked : Det_ReportError()             **
*******************************************************************************/
#define COM_START_SEC_CODE
#include "MemMap.h"
#if(COM_TX_IPDU == STD_ON)
#if(COM_TX_TP_SUPPORT == STD_ON)
static FUNC(void, COM_CODE) Com_StartTxIPDUs_TpIpduStatus(
  P2CONST(Com_TxIpdu, AUTOMATIC, COM_CONST) LpTxIpdu)
{
  /* @Trace: Com_SUD_API_01411 */
  /* Pointer to TP Ipdu structure */
  P2CONST(Com_TxTPIpdu, AUTOMATIC, COM_CONST) LpTxTPIpdu;
  /* #1632 : Initialize TP status */
  /* Get the pointer to Tx Ipdu */
  if(LpTxIpdu->ucTxTPRef != COM_INVALID_PARAM)
  {
    /* @Trace: Com_SUD_API_00239 */
    LpTxTPIpdu = &Com_GaaTxTPIpdu[LpTxIpdu->ucTxTPRef];
    Com_GaaTxTPStatus[LpTxTPIpdu->ucTxTPStatusRef] &=
                          (uint8)~(LpTxTPIpdu->ucTxTPStatusMask);
  }
}
#endif
#endif
#define COM_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
** Function Name        : Com_ProcessFilterOneEveryN                          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This internal function start initialization for     **
**                        filter one every N                                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Reentrant                                       **
**                                                                            **
** Input Parameters     :                                                     **
**                                                                            **
** InOut parameter      :                                                     **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Com_GaaIpduGroup              **
**                        Function(s) invoked : Det_ReportError()             **
*******************************************************************************/
#define COM_START_SEC_CODE
#include "MemMap.h"
#if(COM_TX_IPDU == STD_ON)
#if((COM_TX_IPDU_TMS_SIG_BASED == STD_ON) &&\
  (COM_FILTER_ONEEVERYN == STD_ON))
static FUNC(void, COM_CODE) Com_ProcessFilterOneEveryN(PduIdType LddIpduHandleId,
  P2CONST(Com_TxIpdu, AUTOMATIC, COM_CONST) LpTxIpdu)
{
  /* @Trace: Com_SUD_API_01412 */

  uint8 LucFilterStsCount;

  if((LpTxIpdu->ucTxConfig & COM_TX_IPDU_TMS_CONFIG_MASK)
    != COM_FALSE)
  {
    /* @Trace: Com_SUD_API_00232 */
    LucFilterStsCount = COM_NO_OF_FILTER_ONEVERYN;
    do
    {
      /* @Trace: Com_SUD_API_00233 */
      --LucFilterStsCount;
      if(Com_GaaFilterOneEveryN[LucFilterStsCount].ddComPduId ==
                                                    LddIpduHandleId)
      {
        #if(COM_RX_SIGNAL_FILTER == STD_ON)
        if(Com_GaaFilterOneEveryN[LucFilterStsCount].ucFltrStsMask
                                                        != COM_ZERO)
        #endif
        /* polyspace +1 RTE:UNR [Not a defect:Low] "The section is reachable in another configuration" */
        {
          /* @Trace: Com_SUD_API_00234 */
          *Com_GaaFilterOneEveryN[LucFilterStsCount].pCounter =
                                                        (uint16)COM_ZERO;
        }
      }
    }while(LucFilterStsCount != COM_ZERO);
  }
}
#endif
#endif
#define COM_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
** Function Name        : Com_ProcessIpduCounter                              **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This internal function start initialization for     **
**                        IPDUs counter                                       **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Reentrant                                       **
**                                                                            **
** Input Parameters     :                                                     **
**                                                                            **
** InOut parameter      :                                                     **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Com_GaaIpduGroup              **
**                        Function(s) invoked : Det_ReportError()             **
*******************************************************************************/
#define COM_START_SEC_CODE
#include "MemMap.h"
#if(COM_TX_IPDU == STD_ON)
#if(COM_TX_IPDU_COUNTER_ENABLED == STD_ON)
static FUNC(void, COM_CODE) Com_ProcessIpduCounter(
  P2CONST(Com_TxIpdu, AUTOMATIC, COM_CONST) LpTxIpdu)
{
  /* @Trace: Com_SUD_API_01413 */
  P2CONST(Com_TxIpduCounter, AUTOMATIC, COM_CONST) LpTxIpduCounter;

  if(LpTxIpdu->ddTxIpduCounter != COM_INVALID_TXID_PARAM)
  {
    /* @Trace: Com_SUD_API_00227 */
    LpTxIpduCounter
      = &Com_GaaTxIpduCounter[LpTxIpdu->ddTxIpduCounter];
    Com_GaaTxIpduCountVal[LpTxIpduCounter->ucTxIpduCountData] &=
              (uint8)(~(LpTxIpduCounter->ucTxIpduCntWrpMask));
  }
}
#endif
#endif
#define COM_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
** Function Name        : Com_ProcessIpduRepetition                           **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This internal function start initialization for     **
**                        IPDUs repetition arrays                             **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Reentrant                                       **
**                                                                            **
** Input Parameters     :                                                     **
**                                                                            **
** InOut parameter      :                                                     **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Com_GaaIpduGroup              **
**                        Function(s) invoked : Det_ReportError()             **
*******************************************************************************/
#define COM_START_SEC_CODE
#include "MemMap.h"
#if(COM_TX_IPDU == STD_ON)
#if(COM_TX_IPDU_REPETITION == STD_ON)
static FUNC(void, COM_CODE) Com_ProcessIpduRepetition(
  P2CONST(Com_TxIpdu, AUTOMATIC, COM_CONST) LpTxIpdu)
{
  if((LpTxIpdu->ddTxReptIndex) != COM_INVALID_TXID_PARAM)
  {
    /* @Trace: Com_SUD_API_00238 */
    Com_GaaTxReptTimer[LpTxIpdu->ddTxReptIndex] = (uint16)COM_ZERO;
    Com_GaaTxReptCount[LpTxIpdu->ddTxReptIndex] = COM_ZERO;
    Com_GaaTxReptSubCount[LpTxIpdu->ddTxReptIndex] = COM_ZERO;
  }
}
#endif
#endif
#define COM_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
** Function Name        : Com_StartTxIPDUs                                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This internal function startTx IPDUs                **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Reentrant                                       **
**                                                                            **
** Input Parameters     :                                                     **
**                                                                            **
** InOut parameter      :                                                     **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Com_GaaIpduGroup              **
**                        Function(s) invoked : Det_ReportError()             **
*******************************************************************************/
#define COM_START_SEC_CODE
#include "MemMap.h"
#if(COM_TX_IPDU == STD_ON)
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "High risk of code changes: High frequency of use" */
FUNC(void, COM_CODE) Com_StartTxIPDUs(PduIdType IpduIndex, boolean Initialize,
  boolean blIpduGrp)
{
  /* @Trace: Com_SUD_API_00210 */
  /* Pointer to Ipdu group structure */
  PduIdType LddIpduHandleId;
  /* Pointer to Tx Ipdu */
  #if((COM_TX_IPDU_TMS_SIG_BASED == STD_ON) ||\
    (COM_TX_IPDU_TMS_EXPLICIT == STD_ON) || (COM_TX_IPDU_PT == STD_ON) ||\
    (COM_TX_IPDU_DM == STD_ON) || (COM_TX_TP_SUPPORT == STD_ON) ||\
    (COM_TX_IPDU_REPETITION == STD_ON) ||\
    (COM_TX_IPDU_COUNTER_ENABLED == STD_ON) ||\
    (COM_TX_SIGNAL_UB == STD_ON) || (COM_TX_SIGGROUP_UB == STD_ON) ||\
    (COM_TX_IPDU_MINDELAY_ENABLED == STD_ON))
  P2CONST(Com_TxIpdu, AUTOMATIC, COM_CONST) LpTxIpdu;
  #endif

  #if((COM_TX_IPDU_TMS_SIG_BASED == STD_ON)||(COM_TX_IPDU_PT == STD_ON) \
  ||(COM_TX_IPDU_DM == STD_ON)||(COM_TX_IPDU_TMS_EXPLICIT == STD_ON))
  /* Pointer to Tx mode structure */
  P2CONST(Com_TxMode, AUTOMATIC, COM_CONST) LpTxMode;
  #endif

  if (blIpduGrp == COM_TRUE)
  {
    /* @Trace: Com_SUD_API_00212 */
    /* polyspace +1 RTE:OBAI [Not a defect:Low] "Array access index is in-bounds. This is assured by generator" */
    LddIpduHandleId = (PduIdType)Com_GaaTxIpduGroup[IpduIndex];
  }
  else
  {
    /* @Trace: Com_SUD_API_00213 */
    LddIpduHandleId = IpduIndex;
  }

  if(Com_GaaTxIpduStatus[LddIpduHandleId] == (PduIdType)COM_ZERO)
  {
    /* @Trace: Com_SUD_API_00216 */
    Com_IpduStatusInit(LddIpduHandleId, Initialize);

    #if((COM_TX_IPDU_TMS_SIG_BASED == STD_ON) ||\
      (COM_TX_IPDU_TMS_EXPLICIT == STD_ON) || (COM_TX_IPDU_PT == STD_ON) ||\
      (COM_TX_IPDU_DM == STD_ON) || (COM_TX_TP_SUPPORT == STD_ON) ||\
      (COM_TX_IPDU_REPETITION == STD_ON) ||\
      (COM_TX_IPDU_COUNTER_ENABLED == STD_ON) ||\
      (COM_TX_SIGNAL_UB == STD_ON) || (COM_TX_SIGGROUP_UB == STD_ON) ||\
      (COM_TX_IPDU_MINDELAY_ENABLED == STD_ON))
    LpTxIpdu = &Com_GaaTxIpdu[LddIpduHandleId];
    #endif

    #if((COM_TX_IPDU_TMS_EXPLICIT == STD_ON) || \
        (COM_TX_IPDU_TMS_SIG_BASED == STD_ON) || \
        (COM_TX_IPDU_PT == STD_ON))
    Com_ProcessIpduFilterStatus(LddIpduHandleId, LpTxIpdu);
    #endif

    if(COM_TRUE == Initialize)
    {
      #if(COM_BUFFER_INITIATE_ON_PDU_START_TIME == STD_ON)
      #if((COM_TX_IPDU_TMS_SIG_BASED == STD_ON) ||\
        (COM_TX_IPDU_TMS_EXPLICIT == STD_ON) || (COM_TX_IPDU_PT == STD_ON) ||\
        (COM_TX_IPDU_DM == STD_ON) || (COM_TX_TP_SUPPORT == STD_ON) ||\
        (COM_TX_IPDU_REPETITION == STD_ON) ||\
        (COM_TX_IPDU_COUNTER_ENABLED == STD_ON) ||\
        (COM_TX_SIGNAL_UB == STD_ON) || (COM_TX_SIGGROUP_UB == STD_ON) ||\
        (COM_TX_IPDU_MINDELAY_ENABLED == STD_ON) ||(COM_TX_SIGGROUP == STD_ON))
      /* @Trace: Com_SUD_API_00389 */
      Com_TxBuffersReInit(LddIpduHandleId);
      #endif
      #endif
      /* @Trace: Com_SUD_API_00223 */
      #if((COM_TX_IPDU_TMS_SIG_BASED == STD_ON)||(COM_TX_IPDU_PT == STD_ON) \
      ||(COM_TX_IPDU_DM == STD_ON)||(COM_TX_IPDU_TMS_EXPLICIT == STD_ON))
      /* Get the pointer to Tx Mode */
      LpTxMode = &Com_GaaTxMode[LpTxIpdu->ddTrueTxModeIndex];
      #endif
      #if((COM_TX_IPDU_TMS_SIG_BASED == STD_ON)||(COM_TX_IPDU_PT == STD_ON)\
      ||(COM_TX_IPDU_TMS_EXPLICIT == STD_ON))
      if(COM_FALSE ==
      (Com_GaaTxIpduStatusBit[LddIpduHandleId] & COM_TX_TMS_STATUS_MASK))
      {
        /* @Trace: Com_SUD_API_00224 */
        LpTxMode =
        &Com_GaaTxMode[LpTxIpdu->ddTrueTxModeIndex
        +(PduIdType)COM_ONE];
      }
      #endif
      #if (COM_TX_IPDU_MINDELAY_ENABLED == STD_ON)
      /* polyspace +1 RTE:UNR [Not a defect:Low] "The section is reachable in another configuration" */
      if((LpTxIpdu->ucTxConfig & COM_TX_IPDU_MDT_CONFIG_MASK)
        != COM_FALSE)
      {
        /* @Trace: Com_SUD_API_00225 */
        Com_GaaTxMDTimer[LpTxIpdu->ddTxMDTimerIndex] = (uint16)COM_ZERO;
      }
      #endif
      #if((COM_TX_SIGNAL_UB == STD_ON) || \
                      (COM_TX_SIGGROUP_UB == STD_ON))
      if((LpTxIpdu->ucTxConfig & COM_TX_IPDU_UB_CONFIG_MASK) != COM_FALSE)
      {
        /* @Trace: Com_SUD_API_00226 */
        Com_TxClearUpdateBit(LpTxIpdu,
                Com_GaaTxPduInfoPtr[LddIpduHandleId].SduDataPtr);
      }
      #endif
      /* @Trace: Com_SUD_API_01552 */
      #if(COM_TX_IPDU_COUNTER_ENABLED == STD_ON)
      Com_ProcessIpduCounter(LpTxIpdu);
      #endif

      #if((COM_TX_IPDU_DM == STD_ON) || \
          (COM_TX_IPDU_PT == STD_ON))
      Com_ProcessIpduTiming(LddIpduHandleId, LpTxIpdu, LpTxMode);
      #endif

      #if((COM_TX_IPDU_TMS_SIG_BASED == STD_ON) &&\
        (COM_FILTER_ONEEVERYN == STD_ON))
      Com_ProcessFilterOneEveryN(LddIpduHandleId, LpTxIpdu);
      #endif
    } /* @End if(Initialize == COM_TRUE) */

    /* @Trace: Com_SUD_API_01553 */
    #if((COM_TX_IPDU_TMS_SIG_BASED == STD_ON) ||\
      (COM_TX_IPDU_TMS_EXPLICIT == STD_ON))
    Com_ProcessIpduGrpStart(LddIpduHandleId, blIpduGrp, LpTxIpdu);
    #endif

    #if(COM_TX_IPDU_REPETITION == STD_ON)
    Com_ProcessIpduRepetition(LpTxIpdu);
    #endif

    #if(COM_TX_TP_SUPPORT == STD_ON)
    Com_StartTxIPDUs_TpIpduStatus(LpTxIpdu);
    #endif
  }

  if((Com_GaaTxIpduStatus[LddIpduHandleId] < Com_GaaTxIpduBelongGroup
    [LddIpduHandleId]) ||((uint16)COM_ZERO == Com_GaaTxIpduBelongGroup
    [LddIpduHandleId]))
  {
    /* polyspace +1 MISRA-C3:14.3 [Justified:Low] "Dead Code by Configuration" */
    if (Com_GaaTxIpduStatus[LddIpduHandleId] < (PduIdType)COM_INVALID_TXID_PARAM)
    {
      /* @Trace: Com_SUD_API_01796 */
      Com_GaaTxIpduStatus[LddIpduHandleId]++;
    }
  }
}
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "High risk of code changes: High frequency of use" */
#endif
#define COM_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
** Function Name        : Com_RxBuffersReInit                                 **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This internal function reinitialize Rx Com buffers  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Reentrant                                       **
**                                                                            **
** Input Parameters     :                                                     **
**                                                                            **
** InOut parameter      :                                                     **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Com_GaaIpduGroup              **
**                        Function(s) invoked : Det_ReportError()             **
*******************************************************************************/
#if((COM_BUFFER_INITIATE_ON_PDU_START_TIME == STD_ON) || (COM_BUFFER_INITIATE_ON_USER_CALLOUT == STD_ON))
#define COM_START_SEC_CODE
#include "MemMap.h"
#if(COM_RX_IPDU == STD_ON)
#if((COM_RX_SIGGROUP == STD_ON) || \
  ((COM_RX_SIGNAL_FILTER == STD_ON) && (COM_RX_SIGNAL == STD_ON)) || \
  ((COM_RX_SIGGROUP_FILTER == STD_ON) && (COM_RX_SIGGROUP == STD_ON)))
/* polyspace-begin CODE-METRIC:PATH [Justified:Low] "High risk of code changes: High frequency of use" */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "High risk of code changes: High frequency of use" */
FUNC(void, COM_CODE) Com_RxBuffersReInit(PduIdType LddIpduHandleId)
{
  #if((COM_RX_SIGNAL_FILTER == STD_ON) && (COM_RX_SIGNAL == STD_ON))
  uint16 numNonContiguousRange;
  uint16 startIndex;
  #endif



  #if((COM_RX_SIGNAL_FILTER == STD_ON) && (COM_RX_SIGNAL == STD_ON))
  /* Pointer to Rx Signal Array */
  P2CONST(Com_RxSignal, AUTOMATIC, COM_CONST) pRxSig;
  #endif

  #if((COM_RX_SIGGROUP_FILTER == STD_ON) && (COM_RX_SIGGROUP == STD_ON))
  /* Pointer to Rx Signal Group Array */
  P2CONST(Com_RxSigInGrp, AUTOMATIC, COM_CONST) pRxSigGrp;
  #endif

  #if(COM_RX_SIGGROUP == STD_ON)
  /* Shadow buffer local index*/
  uint16 rxSigGrpIdx;
  #if(COM_VARIANT_POSTBUILD_SUPPORT == STD_OFF)
  rxSigGrpIdx= Com_GaaSignalGroupMappedRxIpdus[LddIpduHandleId];
  /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
  #else
  if (Com_GaaSignalGroupMappedRxIpdus != NULL_PTR)
  {
	  rxSigGrpIdx= Com_GaaSignalGroupMappedRxIpdus[LddIpduHandleId];
  }
  #endif
  #endif

  #if(COM_RX_SIGGROUP == STD_ON)
  /* Initialize shadow buffer of included signal groups */
  /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
  #if(COM_VARIANT_POSTBUILD_SUPPORT == STD_ON)
  if (Com_GlNoOfRxSigGrp > (uint16)COM_MACRO_ZERO)
  #endif
  {
    /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
    #if (COM_VARIANT_POSTBUILD_SUPPORT == STD_ON)
    if (rxSigGrpIdx < Com_GlNoOfRxSigGrp)
    #else
    /* polyspace-begin CWE:571 [Not a defect:Low] "Depends on CanIf Configurations" */
    /* polyspace +1 DEFECT: MISRA-C3:14.3[Justified:Low] "Dead Code by Configuration" */
    if (rxSigGrpIdx < COM_RX_SIGGROUP_COUNT)
    #endif
    {
      /* polyspace-begin CWE:571 [Not a defect:Low] "Depends on CanIf Configurations" */
      /* polyspace +1 MISRA2012:14.3 [Justified:Low] "Value of rxSigGrpIdx is generated by generator and has checked manual and it is not having any impact" */
      if (rxSigGrpIdx != COM_SIGNAL_GROUP_UNMAPPED_IPDU_VALUE)
      {
        #if(COM_RX_SIGGROUP_ARRAY_ACCESS == STD_ON)
        if(Com_GaaRxSigGroup[rxSigGrpIdx].blArrayAccess == COM_FALSE)
        #endif
        {
          memcpy((Com_GaaRxSigGroup[rxSigGrpIdx].pPackShadowBuffer)->pWrBuffer,
          Com_GaaRxSigGroup[rxSigGrpIdx].pReInitBuffer,
          Com_GaaTxPack[Com_GaaRxSigGroup[rxSigGrpIdx].ddTxSigGrpPackIndex].ddSigTypeOrSize);
        }
      }
      /* polyspace-end CWE:571 [Not a defect:Low] "Depends on CanIf Configurations" */
    }
    /* polyspace-end CWE:571 [Not a defect:Low] "Depends on CanIf Configurations" */
  }
  #endif

  /* Intialize old_value of filter mechanisms for each signal */
  /*For Signal*/

  #if((COM_RX_SIGNAL_FILTER == STD_ON) && (COM_RX_SIGNAL == STD_ON))
  /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
  #if (COM_VARIANT_POSTBUILD_SUPPORT == STD_ON)
  if (Com_GaaRxIpduToFilteredSignalIndexMap != NULL_PTR)
  #endif
  {
    if (Com_GaaRxIpduToFilteredSignalIndexMap[LddIpduHandleId].numNonContiguousRanges != 0U)
    {
      uint16 rangeIdx;
      numNonContiguousRange = Com_GaaRxIpduToFilteredSignalIndexMap[LddIpduHandleId].numNonContiguousRanges;
      startIndex = Com_GaaRxIpduToFilteredSignalIndexMap[LddIpduHandleId].startIdxOfIpduInGaaFilteredRxSignalStartEnd;

      for (rangeIdx = startIndex; rangeIdx < (startIndex + numNonContiguousRange) ; rangeIdx++)
      {
        uint16 IdxRxSig;
        uint16 rangeStart = Com_GaaFilteredRxSignalStartEnd[rangeIdx].signalRangeStart;
        uint16 rangeEnd = Com_GaaFilteredRxSignalStartEnd[rangeIdx].signalRangeEnd;
        for (IdxRxSig = rangeStart; IdxRxSig <= rangeEnd; IdxRxSig++)
        {
          /* Initialize pointer pRxSig */
          pRxSig = &Com_GaaRxSignal[IdxRxSig];
          /* polyspace-begin RTE:UNR [Not a defect:Low] "The section is reachable in another configuration" */
          /* Initialize old value only apply for Signal has filter type is MASKED_NEW_DIFFERS_MASKED_OLD */
          if((pRxSig->pFilter != NULL_PTR) &&\
            (pRxSig->blfilterMasked == COM_TRUE) &&\
            (pRxSig->ddRxpduId == LddIpduHandleId))
          {
            memcpy(
              ((P2CONST(Com_FilterMaskedNew, AUTOMATIC, COM_CONST))
                (pRxSig->pFilter))->pSignalBuffer,
              ((P2CONST(Com_FilterMaskedNew, AUTOMATIC, COM_CONST))
                (pRxSig->pFilter))->pReInitBuffer,
              (Com_GaaRxUnpack[pRxSig->ddRxUnpackIndex].ddSignalSize));
          }
        }
      }
    }
  }
  #endif
  /*For Signal Group*/
  #if((COM_RX_SIGGROUP_FILTER == STD_ON) && (COM_RX_SIGGROUP == STD_ON))
  /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
  #if (COM_VARIANT_POSTBUILD_SUPPORT == STD_ON)
  if (Com_GaaRxIpduFilteredGrpSigMap != NULL_PTR)
  #endif
  {
    /* polyspace-begin CWE:571 [Not a defect:Low] "Depends on CanIf Configurations" */
    /* polyspace +1 DEFECT: MISRA-C3:14.3 [Justified:Low] "Dead Code by Configuration" */
    if (Com_GaaRxIpduFilteredGrpSigMap[LddIpduHandleId].usSignalIndex != INVALID_INDEX)
    {
      uint16 rangeIdx;
      uint16 lusIdxComGaaRxSigInGrp = Com_GaaRxIpduFilteredGrpSigMap[LddIpduHandleId].usSignalIndex;
      uint16 lusRxIpduFilterCount = Com_GaaRxIpduFilteredGrpSigMap[LddIpduHandleId].usSignalLength;

      for (rangeIdx = lusIdxComGaaRxSigInGrp; rangeIdx < (lusIdxComGaaRxSigInGrp + lusRxIpduFilterCount); rangeIdx++)
      {
      /* @Trace: Com_SUD_API_01826 */
        /* Initialize pointer pRxSigGrp */
        pRxSigGrp = &Com_GaaRxSigInGrp[Com_GaaRxSigInGrpFilteredIndexes[rangeIdx]];
      /* polyspace +6 MISRA-C3:14.3,2.1 DEFECT:DEAD_CODE [Not a defect:Low] "Config-dependent variable, unpredictable by static analysis." */
      /* Initialize old value only apply for Signal has filter type is MASKED_NEW_DIFFERS_MASKED_OLD */
        if(pRxSigGrp->blfilterMasked == COM_TRUE)
        {
          /* @Trace: Com_SUD_API_01828 */
          memcpy(((P2CONST(Com_FilterMaskedNew, AUTOMATIC, COM_CONST))(pRxSigGrp->pFilter))->pSignalBuffer,
                ((P2CONST(Com_FilterMaskedNew, AUTOMATIC, COM_CONST))(pRxSigGrp->pFilter))->pReInitBuffer,
                (Com_GaaRxUnpack[pRxSigGrp->ddRxUnpackIndex].ddSignalSize));
        }
      }
    }
    /* polyspace-end CWE:571 [Not a defect:Low] "Depends on CanIf Configurations" */
  }
  #endif
}
/* polyspace-end CODE-METRIC:PATH [Justified:Low] "High risk of code changes: High frequency of use" */
/* polyspace-end CODE-METRIC:VG [Justified:Low] "High risk of code changes: High frequency of use" */
#endif
#endif
#define COM_STOP_SEC_CODE
#include "MemMap.h"
#endif

/*******************************************************************************
** Function Name        : Com_ProcessRxIpduTiming                             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Sub function of Com_StartRxIPDUs                    **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : NA                                                  **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Function(s) invoked    :                            **
*******************************************************************************/
#define COM_START_SEC_CODE
#include "MemMap.h"
#if((COM_RX_IPDU_DM == STD_ON) || \
  (COM_RX_SIGNAL_UBDM == STD_ON) || \
  (COM_RX_SIGGROUP_UBDM == STD_ON))
static FUNC(void, COM_CODE) Com_ProcessRxIpduTiming(PduIdType LddIpduHandleId,
  P2CONST(Com_RxIpdu, AUTOMATIC, COM_CONST) LpRxIpdu)
{
  /* @Trace: Com_SUD_API_01415 */
  #if(COM_RX_IPDU_DM == STD_ON)
  P2CONST(Com_RxDm, AUTOMATIC, COM_CONST) LpRxDm;
  PduIdType LddRxDmTimerIndex;
  #if ((COM_RX_SIGNAL_UBDM == STD_ON) || (COM_RX_SIGGROUP_UBDM == STD_ON))
  uint16 LusCount;
  #endif
  #endif
  /* polyspace +1 RTE:UNR [Not a defect:Low] "The section is reachable in another configuration" */
  if((Com_GaaRxIpdu[LddIpduHandleId].ucRxConfig &
                  COM_RX_DM_CONFIG_MASK) != COM_FALSE)
  {
    #if(COM_RX_IPDU_DM == STD_ON)
    if(((PduIdType)COM_ZERO ==
                Com_GaaRxDmStatus[Com_GaaRxIpdu[LddIpduHandleId]
                .ddRxIpduDmIndex]))
    {
      /* @Trace: Com_SUD_API_00249 */
      LddRxDmTimerIndex = LpRxIpdu->ddRxIpduDmIndex;
      #if ((COM_RX_SIGNAL_UBDM == STD_ON) || (COM_RX_SIGGROUP_UBDM == STD_ON))
      LusCount = Com_GaaRxDm[LddRxDmTimerIndex].usRxDmCount;
      do
      {
      #endif
        /* @Trace: Com_SUD_API_00250 */
        LpRxDm = &Com_GaaRxDm[LddRxDmTimerIndex];
        Com_GaaRxDMTimer[LddRxDmTimerIndex] = LpRxDm->ulRxDmFirstTimeout;
      #if ((COM_RX_SIGNAL_UBDM == STD_ON) || (COM_RX_SIGGROUP_UBDM == STD_ON))
        LddRxDmTimerIndex++;
        --LusCount;
      }while(LusCount != COM_ZERO);
      #endif
    }
    #else
    (void)LpRxIpdu;
    #endif
  }
}
#endif
#define COM_STOP_SEC_CODE
#include "MemMap.h"


/*******************************************************************************
** Function Name        : Com_ProcessRxFilterOneEveryN                        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Sub function of Com_StartRxIPDUs                    **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : NA                                                  **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Function(s) invoked    :                            **
*******************************************************************************/
#define COM_START_SEC_CODE
#include "MemMap.h"
#if(COM_RX_IPDU == STD_ON)
#if((COM_FILTER_ONEEVERYN == STD_ON) && \
  (COM_RX_SIGNAL_FILTER == STD_ON))
static FUNC(void, COM_CODE) Com_ProcessRxFilterOneEveryN(PduIdType LddIpduHandleId)
{
  /* @Trace: Com_SUD_API_01416 */
  uint8 LucFilterStsCount;

  if(((Com_GaaRxIpdu[LddIpduHandleId].ucRxConfig &
    COM_RX_ONEVERYN_CONFIG_MASK) != COM_FALSE))
  {
    /* @Trace: Com_SUD_API_00246 */
    LucFilterStsCount = COM_NO_OF_FILTER_ONEVERYN;
    do
    {
      /* @Trace: Com_SUD_API_00247 */
      --LucFilterStsCount;
      #if(COM_TX_IPDU_TMS_SIG_BASED == STD_ON)
      if(Com_GaaFilterOneEveryN[LucFilterStsCount].ddComPduId ==
                                          LddIpduHandleId)
      #endif
      {
        #if((COM_TX_IPDU_TMS_SIG_BASED == STD_ON) \
        && (COM_NO_OF_FILTER_ONEVERYN > COM_MACRO_ZERO))
        /* polyspace +1 RTE:UNR [Not a defect:Low] "The section is reachable in another configuration" */
        if(COM_ZERO
          == Com_GaaFilterOneEveryN[LucFilterStsCount].ucFltrStsMask)
        #endif
        {
          /* @Trace: Com_SUD_API_00248 */
          *Com_GaaFilterOneEveryN[LucFilterStsCount].pCounter
            = (uint16)COM_ZERO;
        }
      }
    }while(LucFilterStsCount != COM_ZERO);
  }
}
#endif
#endif
#define COM_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
** Function Name        : Com_ProcessRxIpduCounter                            **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Sub function of Com_StartRxIPDUs                    **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : NA                                                  **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Function(s) invoked    :                            **
*******************************************************************************/
#define COM_START_SEC_CODE
#include "MemMap.h"
#if(COM_RX_IPDU_COUNTER_ENABLED == STD_ON)
static FUNC(void, COM_CODE) Com_ProcessRxIpduCounter(P2CONST(Com_RxIpdu, AUTOMATIC, COM_CONST) LpRxIpdu)
{
  /* @Trace: Com_SUD_API_01417 */
  P2CONST(Com_RxIpduCounter, AUTOMATIC, COM_CONST) LpRxIpduCounter;

  SchM_Enter_Com_RX_IPDU_STS_PROTECTION_AREA();
  if((LpRxIpdu->ddRxIpduCounter != COM_INVALID_RXID_PARAM))
  {
    /* @Trace: Com_SUD_API_00252 */
    LpRxIpduCounter
      = &Com_GaaRxIpduCounter[LpRxIpdu->ddRxIpduCounter];

    Com_GaaRxIpduCountVal[LpRxIpduCounter->ucRxIpduCountData] &=
    (uint8)(~(LpRxIpduCounter->ucRxIpduCntWrpMask));
    Com_GaaRamIpduCounterSts[LpRxIpduCounter->ucIpduCnterStsIndex] &=
    (uint8)(~(LpRxIpduCounter->ucIpduCounterEnMask));
  }
  /* @Trace: Com_SUD_API_01922 */
  SchM_Exit_Com_RX_IPDU_STS_PROTECTION_AREA();
}
#endif
#define COM_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
** Function Name        : Com_ProcessRxIpduReplication                        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Sub function of Com_StartRxIPDUs                    **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : NA                                                  **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Function(s) invoked    :                            **
*******************************************************************************/
#define COM_START_SEC_CODE
#include "MemMap.h"
#if(COM_RX_REPLICATION == STD_ON)
static FUNC(void, COM_CODE) Com_ProcessRxIpduReplication(
  P2CONST(Com_RxIpdu, AUTOMATIC, COM_CONST) LpRxIpdu)
{
  /* @Trace: Com_SUD_API_01418 */
  P2CONST(Com_RxIpduReplication, AUTOMATIC, COM_CONST) LpRxIpduRepl;

  if((LpRxIpdu->ucRxIpduRepliIndex != COM_INVALID_NONE))
  {
    /* @Trace: Com_SUD_API_00253 */
    LpRxIpduRepl
      = &Com_GaaRxIpduReplication[LpRxIpdu->ucRxIpduRepliIndex];
    Com_GaaRxRepliCount[LpRxIpduRepl->ucIpduRepliCountIndex] &=
      (uint8)(~(uint8)((COM_REPLICATION_MASK <<
      (COM_EIGHT - (LpRxIpduRepl->ucIpduRepliCountShift)))));
    Com_GaaRamIpduRepliSts[LpRxIpduRepl->ucIpduRepliStsIndex] &=
      (uint8)(~(LpRxIpduRepl->ucIpduRepliEnMask));
  }
}
#endif
#define COM_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
** Function Name        : Com_ProcessRxTpIpduStatus                           **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Sub function of Com_StartRxIPDUs                    **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : NA                                                  **
**                                                                            **
** Input Parameters     : LpRxIpdu                                            **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Function(s) invoked    :                            **
*******************************************************************************/
#define COM_START_SEC_CODE
#include "MemMap.h"
#if(COM_RX_TP_SUPPORT == STD_ON)
static FUNC(void, COM_CODE) Com_ProcessRxTpIpduStatus(P2CONST(Com_RxIpdu, AUTOMATIC, COM_CONST) LpRxIpdu)
{
  /* @Trace: Com_SUD_API_01419 */
  /* Pointer to TP Ipdu structure */
  P2CONST(Com_RxTPIpdu, AUTOMATIC, COM_CONST) LpRxTPIpdu;
  /* Get the pointer to Rx Ipdu */
  if(LpRxIpdu->ucRxTPRef != COM_INVALID_PARAM)
  {
    /* @Trace: Com_SUD_API_00254 */
    /* Get the pointer to Rx TP structure */
    LpRxTPIpdu = &Com_GaaRxTPIpdu[LpRxIpdu->ucRxTPRef];
    Com_GaaRxTPStatus[LpRxTPIpdu->ucRxTPStatusRef]
      &= (uint8)(~(LpRxTPIpdu->ucRxTPStatusMask));
    /* Set the length of Ipdu copied to zero */
    Com_GaaRxIpduTPLength[LpRxTPIpdu->ucRxIpduTPLengthRef] = COM_ZERO;
  }
}
#endif
#define COM_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
** Function Name        : Com_StartRxIPDUs                                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This internal function start Rx IPDUs               **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Reentrant                                       **
**                                                                            **
** Input Parameters     :                                                     **
**                                                                            **
** InOut parameter      :                                                     **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Com_GaaIpduGroup              **
**                        Function(s) invoked : Det_ReportError()             **
*******************************************************************************/
#define COM_START_SEC_CODE
#include "MemMap.h"
#if(COM_RX_IPDU == STD_ON)
FUNC(void, COM_CODE) Com_StartRxIPDUs(PduIdType IpduIndex, boolean Initialize,
  Com_IpduGroupIdType IpduGroupId)
{
  /* @Trace: Com_SUD_API_00241 */
  PduIdType LddIpduHandleId;

  #if((COM_RX_IPDU_DM == STD_ON) || \
    (COM_RX_SIGNAL_UBDM == STD_ON) || \
    (COM_RX_SIGGROUP_UBDM == STD_ON) || \
    (COM_RX_IPDU_COUNTER_ENABLED == STD_ON) || \
    (COM_RX_TP_SUPPORT == STD_ON) || \
    (COM_RX_REPLICATION == STD_ON))
  P2CONST(Com_RxIpdu, AUTOMATIC, COM_CONST) LpRxIpdu;
  #endif

  if (IpduGroupId != COM_INVALID_PDUGRID_PARAM)
  {
    /* @Trace: Com_SUD_API_00243 */
    /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
    #if (COM_VARIANT_POSTBUILD_SUPPORT == STD_ON)
    /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
    #if (COM_RX_IPDU_GROUP_COUNT_MAX > COM_MACRO_ZERO)
    /* polyspace +1 RTE:OBAI [Not a defect:Low] "Array access index is in-bounds. This is assured by generator" */
    LddIpduHandleId = (PduIdType)Com_GaaRxIpduGroup[IpduIndex];
    #else
    LddIpduHandleId = IpduIndex;
    #endif
    #else
    #if (COM_RX_IPDU_GROUP_COUNT > COM_MACRO_ZERO)
    /* polyspace +1 RTE:OBAI [Not a defect:Low] "Array access index is in-bounds. This is assured by generator" */
    LddIpduHandleId = (PduIdType)Com_GaaRxIpduGroup[IpduIndex];
    #else
    LddIpduHandleId = IpduIndex;
    #endif
    #endif
  }
  else
  {
    /* @Trace: Com_SUD_API_00244 */
    LddIpduHandleId = IpduIndex;
  }
  /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
  #if (COM_VARIANT_POSTBUILD_SUPPORT == STD_ON)
  if(LddIpduHandleId < COM_RX_IPDU_COUNT_MAX)
  #else
  if (LddIpduHandleId < COM_RX_IPDU_COUNT)
  #endif
  {
    /* Check if the I-PDU has already been started */
    if((PduIdType)COM_ZERO == Com_GaaRxIpduStatus[LddIpduHandleId])
    {
      #if((COM_RX_IPDU_DM == STD_ON) || \
        (COM_RX_SIGNAL_UBDM == STD_ON) || \
        (COM_RX_SIGGROUP_UBDM == STD_ON) || \
        (COM_RX_IPDU_COUNTER_ENABLED == STD_ON) || \
        (COM_RX_TP_SUPPORT == STD_ON) || \
        (COM_RX_REPLICATION == STD_ON))
      /* @Trace: Com_SUD_API_00245 */
      LpRxIpdu = &Com_GaaRxIpdu[LddIpduHandleId];
      #endif

      if(COM_TRUE == Initialize)
      {
        #if((COM_RX_IPDU_DM == STD_ON) || \
          (COM_RX_SIGNAL_UBDM == STD_ON) || \
          (COM_RX_SIGGROUP_UBDM == STD_ON) || \
          (COM_RX_IPDU_COUNTER_ENABLED == STD_ON) || \
          (COM_RX_TP_SUPPORT == STD_ON) || \
          (COM_RX_REPLICATION == STD_ON))
        /* @Trace: Com_SUD_API_01815 */
        /* Initialize Data of the I-PDU */
        memcpy((void *)Com_GaaRxPduInfoPtr[LddIpduHandleId].SduDataPtr, \
          (const void *)(LpRxIpdu->pReInitBuffer),
          (uint16)LpRxIpdu->ddRxIpduLength);
        #endif

        #if(COM_BUFFER_INITIATE_ON_PDU_START_TIME == STD_ON)
        #if((COM_RX_SIGGROUP == STD_ON) || \
          ((COM_RX_SIGNAL_FILTER == STD_ON) && (COM_RX_SIGNAL == STD_ON)) || \
          ((COM_RX_SIGGROUP_FILTER == STD_ON) && (COM_RX_SIGGROUP == STD_ON)))
        Com_RxBuffersReInit(LddIpduHandleId);
        #endif
        #endif

        #if((COM_FILTER_ONEEVERYN == STD_ON) && \
          (COM_RX_SIGNAL_FILTER == STD_ON))
        Com_ProcessRxFilterOneEveryN(LddIpduHandleId);
        #endif

        #if((COM_RX_IPDU_DM == STD_ON) || \
          (COM_RX_SIGNAL_UBDM == STD_ON) || \
          (COM_RX_SIGGROUP_UBDM == STD_ON))
        Com_ProcessRxIpduTiming(LddIpduHandleId, LpRxIpdu);
        #endif

        #if(COM_RX_IPDU_COUNTER_ENABLED == STD_ON)
        Com_ProcessRxIpduCounter(LpRxIpdu);
        #endif

        #if(COM_RX_REPLICATION == STD_ON)
        Com_ProcessRxIpduReplication(LpRxIpdu);
        #endif
      }
      /* @Trace: Com_SUD_API_01554 */
      /* #1632 : Initialize TP status */
      #if(COM_RX_TP_SUPPORT == STD_ON)
      Com_ProcessRxTpIpduStatus(LpRxIpdu);
      #endif
    }
    /* polyspace-begin CWE:571 [Not a defect:Low] "Depends on CanIf Configurations" */
    /* polyspace +3 MISRA-C3:14.3 [Justified:Low] "Dead Code by Configuration" */
    if((Com_GaaRxIpduStatus[LddIpduHandleId] < Com_GaaRxIpduBelongGroup
      [LddIpduHandleId]) || ((uint16)COM_ZERO == Com_GaaRxIpduBelongGroup
      [LddIpduHandleId]))
    {
      /* polyspace +1 MISRA-C3:14.3 [Justified:Low] "Dead Code by Configuration" */
      if (Com_GaaRxIpduStatus[LddIpduHandleId] < (PduIdType)COM_INVALID_RXID_PARAM)
      {
        /* @Trace: Com_SUD_API_01797 */
        Com_GaaRxIpduStatus[LddIpduHandleId]++;
      }
    }
    /* polyspace-end CWE:571 [Not a defect:Low] "Depends on CanIf Configurations" */

    #if((COM_RX_IPDU_DM == STD_ON) || \
      (COM_RX_SIGNAL_UBDM == STD_ON) || \
      (COM_RX_SIGGROUP_UBDM == STD_ON))
    /* polyspace-begin CWE:1071 [Not a defect:Low] "Depends on CanIf Configurations" */
    /* polyspace +1 RTE:UNR [Not a defect:Low] "The section is reachable in another configuration" */
    if((Com_GaaRxIpdu[LddIpduHandleId].ucRxConfig &
                    COM_RX_DM_CONFIG_MASK) != COM_FALSE)
    {
      #if(COM_RX_IPDU_DM == STD_ON)
      #if (COM_VARIANT_POSTBUILD_SUPPORT == STD_OFF)
      if(Com_GaaRxIpdu[LddIpduHandleId].ddRxIpduDmIndex < COM_RX_IPDU_DM_COUNT)
      /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
      #else
      if(Com_GaaRxIpdu[LddIpduHandleId].ddRxIpduDmIndex < COM_RX_IPDU_DM_COUNT_MAX)
      #endif
      {
        /* polyspace-begin CWE:571 [Not a defect:Low] "Depends on CanIf Configurations" */
        /* polyspace +1 DEFECT: MISRA-C3:14.3[Justified:Low] "Dead Code by Configuration" */
        if((Com_GaaRxIpduDmBelongGroup[LddIpduHandleId] > Com_GaaRxDmStatus
          [Com_GaaRxIpdu[LddIpduHandleId].ddRxIpduDmIndex]) ||
          ((uint16)COM_ZERO == Com_GaaRxIpduDmBelongGroup[LddIpduHandleId]))
        {
          if((IpduGroupId == COM_INVALID_PDUGRID_PARAM) ||
             (COM_ZERO == Com_GaaIpduGroupDMCounter[Com_GaaIpduGroup[IpduGroupId].usIpduGroupCounterIndex]))
          {
            /* @Trace: Com_SUD_API_00251 */
            Com_GaaRxDmStatus[Com_GaaRxIpdu[LddIpduHandleId]
              .ddRxIpduDmIndex]++;
          }
        }
        /* polyspace-end CWE:571 [Not a defect:Low] "Depends on CanIf Configurations" */
      }
      #endif
    }
    /* polyspace-end CWE:1071 [Not a defect:Low] "Depends on CanIf Configurations" */
    #endif
  }
}
#endif
#define COM_STOP_SEC_CODE
#include "MemMap.h"
/*******************************************************************************
** Function Name        : Com_EnableReceptionDM                               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function enables the reception deadline        **
**                        monitoring for the I-PDU(s) within the requested    **
**                        Rx I-PDU group.                                     **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant for different I-PDU groups.               **
**                        Non-Reentrant for same I-PDU group.                 **
**                                                                            **
** Input Parameters     : IpduGroupId                                         **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :Com_GaaIpduGroup            **
**                                                Com_GaaIpduGrpDmStatus      **
**                                                Com_GaaRxIpduGroup          **
**                                                Com_GaaRxIpdu               **
**                                                Com_GaaRxDmStatus           **
**                                                Com_GaaRxDm                 **
**                                                Com_GaaRxDMTimer            **
**                                                Com_GaaIpduGroupDMCounter   **
**                        Function(s) invoked    :SchM_Enter_xxx()            **
**                                                SchM_Exit_xxx()             **
*******************************************************************************/
#if((COM_RX_IPDU_DM == STD_ON) || \
     (COM_RX_SIGNAL_UBDM == STD_ON) || \
     (COM_RX_SIGGROUP_UBDM == STD_ON))
#define COM_START_SEC_CODE
#include "MemMap.h"
/* @Trace: SRS_Com_00192*/
/* polyspace-begin CODE-METRIC:LEVEL [Justified:Low] "High risk of code changes: High frequency of use" */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "High risk of code changes: High frequency of use" */
FUNC(void, COM_CODE) Com_EnableReceptionDM(Com_IpduGroupIdType IpduGroupId)
{
  #if(COM_IPDUGROUP_COUNTER_SIZE > COM_MACRO_ZERO)
  uint16 LusIpduGroupDMCounter;
  #endif
  /* @Trace: Com_SUD_API_00256 */
  #if(COM_DEV_ERROR_DETECT == STD_ON)
  uint8 LucReturnValue;
  LucReturnValue = E_OK;
  /* Check whether module is initialized */
  COM_DET_INIT_STATUS_CHECK_FLAG(COMSERVICEID_RECEPTIONDMENABLE);
  /* Check whether I-PDU group ID is out of range */
  #if (COM_VARIANT_POSTBUILD_SUPPORT == STD_OFF)
  /* @Trace: Com_SUD_API_01318 */
  COM_DET_IPDUGROUPID_RANGE_CHECK_FLAG(COMSERVICEID_RECEPTIONDMENABLE);
  /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
  #else
  /* @Trace: Com_SUD_API_01319 */
  COM_DET_IPDUGROUPID_RANGE_CHECK_FLAG_PB(COMSERVICEID_RECEPTIONDMENABLE);
  #endif
  /* Get the pointer to the I-PDU group structure */
  if(LucReturnValue == (uint8)E_OK)
  #endif
  {
    /* @Trace: Com_SUD_API_00257 */
    Com_IpduGroupIdType LddIpduGroupId;
    P2CONST(Com_IpduGroup, AUTOMATIC, COM_CONST) LpIpduGroup;
    LddIpduGroupId = IpduGroupId;
    /* Get the pointer to the I-PDU group structure */
    LpIpduGroup = &Com_GaaIpduGroup[LddIpduGroupId];
    /* polyspace-begin CWE:561 CWE:570 CWE:571 [Justified:Low] "Depends on CanIf Configurations" */
    /* polyspace +2 MISRA-C3:14.3,2.1 DEFECT:DEAD_CODE [Not a defect:Low] "Config-dependent struct values, unpredictable by static analysis." */
    /*Check this IPDU grp is enable API Rx En/Dis ReceptionDM*/
    if(COM_TRUE == (LpIpduGroup->blRxDmEnabled))
    {
      /* @Trace: Com_SUD_API_00258 */
      /* Pointer to Rx Ipdu structure */
      #if(COM_RX_IPDU_DM == STD_ON)
      P2CONST(Com_RxIpdu, AUTOMATIC, COM_CONST) LpRxIpdu;
      /* Pointer to RxDm structure */
      P2CONST(Com_RxDm, AUTOMATIC, COM_CONST) LpRxDm;
      PduIdType LddIpduIndex = COM_ZERO;
      #endif
      /* Local variable to store Com Ipdu handle ID */
      PduIdType LddPduIndex;
      /* Local variable to store no. Of Ipdus */
      PduIdType LddNoOfIpdus;
      #if(COM_RX_IPDU_DM == STD_ON)
      /* Local variable to store RxDm timer index*/
      PduIdType LddRxDmTimerIndex;
      #if ((COM_RX_SIGNAL_UBDM == STD_ON) || (COM_RX_SIGGROUP_UBDM == STD_ON))
      /* Local variable to store count */
      uint16 LusCount;
      #endif
      #endif

      /* Check whether requested I-PDU group deadline monitoring is stopped */
      if((COM_FALSE == (Com_GaaIpduGrpDmStatus[LpIpduGroup->usGroupIndex] & (LpIpduGroup->ucStatusMask))) &&
          (COM_FALSE != (Com_GaaIpduGrpEnStatus[LpIpduGroup->usGroupIndex] & (LpIpduGroup->ucStatusMask))))
      {
        #if(COM_IPDUGROUP_COUNTER_SIZE > COM_MACRO_ZERO)
        SchM_Enter_Com_RX_DM_STS_PROTECTION_AREA();
        Com_GaaIpduGroupDMCounter[LpIpduGroup->usIpduGroupCounterIndex]++;
        LusIpduGroupDMCounter = Com_GaaIpduGroupDMCounter[LpIpduGroup->usIpduGroupCounterIndex];
        SchM_Exit_Com_RX_DM_STS_PROTECTION_AREA();
        /* If the super group is enabled we have to enable all
        the groups contained */
        if (LusIpduGroupDMCounter == (uint16)COM_ONE)
        #endif
        {
          /* Get the number of Rx I-PDUs  */
          LddNoOfIpdus = LpIpduGroup->ddNoOfRxIpdus;
          LddPduIndex = (LpIpduGroup->ddRxIpduIndex + LddNoOfIpdus) - (PduIdType)COM_ONE;
          /* Loop for all PDUs */
          while(LddNoOfIpdus != (PduIdType)COM_ZERO)
          {
            /* @Trace: Com_SUD_API_00260 */
            /* polyspace +1 RTE:OBAI [Not a defect:Low] "Array access index is in-bounds. This is assured by generator" */
            #if(COM_RX_IPDU_DM == STD_ON)
            /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
            #if (COM_VARIANT_POSTBUILD_SUPPORT == STD_ON)
            /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
            #if (COM_RX_IPDU_GROUP_COUNT_MAX > COM_MACRO_ZERO)
            LddIpduIndex = Com_GaaRxIpduGroup[LddPduIndex];
            #endif
            #else
            #if (COM_RX_IPDU_GROUP_COUNT > COM_MACRO_ZERO)
            LddIpduIndex = Com_GaaRxIpduGroup[LddPduIndex];
            #endif
            #endif
            LpRxIpdu = &Com_GaaRxIpdu[LddIpduIndex];
            LddRxDmTimerIndex = LpRxIpdu->ddRxIpduDmIndex;
            /* polyspace +1 RTE:UNR [Not a defect:Low] "The section is reachable in another configuration" */
            if(((Com_GaaRxIpdu[LddIpduIndex].ucRxConfig &
                    COM_RX_DM_CONFIG_MASK) != COM_FALSE) &&
            ((COM_INVALID_RXID_PARAM) != LddRxDmTimerIndex))
            {
              /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
              #if (COM_VARIANT_POSTBUILD_SUPPORT == STD_ON)
              if(((PduIdType)(COM_RX_IPDU_DM_COUNT_MAX) > LddRxDmTimerIndex) &&
              #else
              if(((PduIdType)(COM_RX_IPDU_DM_COUNT) > LddRxDmTimerIndex) &&
              #endif
              ((PduIdType)COM_ZERO == Com_GaaRxDmStatus[LddRxDmTimerIndex]))
              {

                #if(COM_RX_IPDU_DM == STD_ON)
                /* @Trace: Com_SUD_API_01799 */
                #if ((COM_RX_SIGNAL_UBDM == STD_ON) || (COM_RX_SIGGROUP_UBDM == STD_ON))
                LusCount = Com_GaaRxDm[LddRxDmTimerIndex].usRxDmCount;
                do
                {
                #endif
                  LpRxDm = &Com_GaaRxDm[LddRxDmTimerIndex];
                  /* @Trace: Com_SUD_API_00262 */
                  #if(COM_RX_INTERRUPT_BASED_PROCESS == STD_OFF)
                  SchM_Enter_Com_RX_DM_STS_PROTECTION_AREA();
                  #endif
                  Com_GaaRxDMTimer[LddRxDmTimerIndex] = LpRxDm->ulRxDmFirstTimeout;
                  #if(COM_RX_INTERRUPT_BASED_PROCESS == STD_OFF)
                  SchM_Exit_Com_RX_DM_STS_PROTECTION_AREA();
                  #endif
                #if ((COM_RX_SIGNAL_UBDM == STD_ON) || (COM_RX_SIGGROUP_UBDM == STD_ON))
                  LddRxDmTimerIndex++;
                  --LusCount;
                }while(LusCount != COM_ZERO);
                #endif
                #endif
              }
              if((Com_GaaRxIpduDmBelongGroup[LddIpduIndex] > Com_GaaRxDmStatus
                [Com_GaaRxIpdu[LddIpduIndex].ddRxIpduDmIndex]) ||
                ((uint16)COM_ZERO == Com_GaaRxIpduDmBelongGroup[LddIpduIndex]))
              {
                SchM_Enter_Com_RX_DM_STS_PROTECTION_AREA();
                /* @Trace: Com_SUD_API_00263 */
                Com_GaaRxDmStatus[Com_GaaRxIpdu[LddIpduIndex].ddRxIpduDmIndex]++;
                SchM_Exit_Com_RX_DM_STS_PROTECTION_AREA();
              }
            }
            #endif
            /* @Trace: Com_SUD_API_00264 */
            LddNoOfIpdus--;
            LddPduIndex--;
          }
        }
        SchM_Enter_Com_RX_DM_STS_PROTECTION_AREA();
        /* @Trace: Com_SUD_API_00259 */
        /* Disable Ipdu Group Dm Status */
        Com_GaaIpduGrpDmStatus[LpIpduGroup->usGroupIndex] |=
                                                    (LpIpduGroup->ucStatusMask);
        SchM_Exit_Com_RX_DM_STS_PROTECTION_AREA();
      }
    }
    /* polyspace-end CWE:561 CWE:570 CWE:571 [Justified:Low] "Depends on CanIf Configurations" */
  }
}
/* polyspace-end CODE-METRIC:LEVEL [Justified:Low] "High risk of code changes: High frequency of use" */
/* polyspace-end CODE-METRIC:VG [Justified:Low] "High risk of code changes: High frequency of use" */
#define COM_STOP_SEC_CODE
#include "MemMap.h"
#else
#define COM_START_SEC_CODE
#include "MemMap.h"
FUNC(void, COM_CODE) Com_EnableReceptionDM(Com_IpduGroupIdType IpduGroupId)
{
  /* @Trace: Com_SUD_API_01320 */
	COM_UNUSED(IpduGroupId);
}
#define COM_STOP_SEC_CODE
#include "MemMap.h"
#endif

/*******************************************************************************
** Function Name        : Com_DisableReceptionDM                              **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function disables the reception deadline       **
**                        monitoring for the I-PDU(s) within the requested    **
**                        Rx I-PDU group.                                     **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant for different I-PDU groups.               **
**                        Non-Reentrant for same I-PDU group.                 **
**                                                                            **
** Input Parameters     : IpduGroupId                                         **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     : Com_GaaIpduGroup           **
**                                                 Com_GaaIpduGrpDmStatus     **
**                                                 Com_GaaRxIpduGroup         **
**                                                 Com_GaaRxIpdu              **
**                                                 Com_GaaRxDmStatus          **
**                                                 Com_GaaIpduGroupDMCounter  **
**                        Function(s) invoked    : SchM_Enter_xxx()           **
**                                                 SchM_Exit_xxx()            **
*******************************************************************************/
#if((COM_RX_IPDU_DM == STD_ON) || \
     (COM_RX_SIGNAL_UBDM == STD_ON) || \
     (COM_RX_SIGGROUP_UBDM == STD_ON))
#define COM_START_SEC_CODE
#include "MemMap.h"
/* @Trace: SRS_Com_00192*/
/* polyspace-begin CODE-METRIC:LEVEL [Justified:Low] "High risk of code changes: High frequency of use" */
/* polyspace-begin CODE-METRIC:VG [Justified:High] "High risk of code changes: High frequency of use" */
FUNC(void, COM_CODE) Com_DisableReceptionDM(Com_IpduGroupIdType IpduGroupId)
{
  #if(COM_IPDUGROUP_COUNTER_SIZE > COM_MACRO_ZERO)
  uint16 LusIpduGroupDMCounter;
  #endif
  /* @Trace: Com_SUD_API_00265 */
  #if(COM_DEV_ERROR_DETECT == STD_ON)
  uint8 LucReturnValue;
  LucReturnValue = E_OK;
  /* Check whether module is initialized */
  COM_DET_INIT_STATUS_CHECK_FLAG(COMSERVICEID_RECEPTIONDMDISABLE);
  /* Check whether I-PDU group ID is out of range */
  #if (COM_VARIANT_POSTBUILD_SUPPORT == STD_OFF)
  /* @Trace: Com_SUD_API_01321 */
  COM_DET_IPDUGROUPID_RANGE_CHECK_FLAG(COMSERVICEID_RECEPTIONDMDISABLE);
  /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
  #else
  /* @Trace: Com_SUD_API_01322 */
  COM_DET_IPDUGROUPID_RANGE_CHECK_FLAG_PB(COMSERVICEID_RECEPTIONDMDISABLE);
  #endif
  /* Get the pointer to the I-PDU group structure */
  if(LucReturnValue == (uint8)E_OK)
  #endif
  {
    /* @Trace: Com_SUD_API_00266 */
    /* Pointer to Ipdu group structure */
    P2CONST(Com_IpduGroup, AUTOMATIC, COM_CONST) LpIpduGroup;
    /* Get the pointer to the I-PDU group structure */
    LpIpduGroup = &Com_GaaIpduGroup[IpduGroupId];
    /* polyspace-begin CWE:561 CWE:570 CWE:571 [Justified:Low] "Depends on CanIf Configurations" */
    /* polyspace +2 MISRA-C3:14.3,2.1 DEFECT:DEAD_CODE [Not a defect:Low] "Config-dependent struct values, unpredictable by static analysis." */
    /*Check this IPDU grp is enable API Rx En/Dis ReceptionDM*/
    if(COM_TRUE == (LpIpduGroup->blRxDmEnabled))
    {
      /* @Trace: Com_SUD_API_00267 */
      /* Local variable to store Com Ipdu handle ID */
      PduIdType LddIpduIndex = COM_ZERO;
      PduIdType LddPduIndex;
      /* Local variable to store no Of Ipdus */
      PduIdType LddNoOfIpdus;
      /* Check whether its parent Ipdu Group */
      if(((Com_GaaIpduGrpDmStatus[LpIpduGroup->usGroupIndex] & (LpIpduGroup->ucStatusMask)) != COM_FALSE) &&
          ((Com_GaaIpduGrpEnStatus[LpIpduGroup->usGroupIndex] & (LpIpduGroup->ucStatusMask)) != COM_FALSE))
      {
        #if(COM_IPDUGROUP_COUNTER_SIZE > COM_MACRO_ZERO)
        SchM_Enter_Com_RX_DM_STS_PROTECTION_AREA();
        if (Com_GaaIpduGroupDMCounter[LpIpduGroup->usIpduGroupCounterIndex] > 0) {
          Com_GaaIpduGroupDMCounter[LpIpduGroup->usIpduGroupCounterIndex]--;
          LusIpduGroupDMCounter = Com_GaaIpduGroupDMCounter[LpIpduGroup->usIpduGroupCounterIndex];
        }
        else {
          LusIpduGroupDMCounter = COM_INVALID_VALUE_PARAM;
        }
        SchM_Exit_Com_RX_DM_STS_PROTECTION_AREA();
        if (LusIpduGroupDMCounter == (uint16)COM_ZERO)
        #endif
        {
          /* Get the number of Rx I-PDUs  */
          LddNoOfIpdus = LpIpduGroup->ddNoOfRxIpdus;
          LddPduIndex = (LpIpduGroup->ddRxIpduIndex + LddNoOfIpdus)
          - (PduIdType)COM_ONE;
          /* Loop for all PDUs */
          while(LddNoOfIpdus != (PduIdType)COM_ZERO)
          {
            /* @Trace: Com_SUD_API_00269 */
            /* polyspace +1 RTE:OBAI [Not a defect:Low] "Array access index is in-bounds. This is assured by generator" */
            /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
            #if (COM_VARIANT_POSTBUILD_SUPPORT == STD_ON)
            /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
            #if (COM_RX_IPDU_GROUP_COUNT_MAX > COM_MACRO_ZERO)
            LddIpduIndex = Com_GaaRxIpduGroup[LddPduIndex];
            #endif
            #else
            #if (COM_RX_IPDU_GROUP_COUNT > COM_MACRO_ZERO)
            LddIpduIndex = Com_GaaRxIpduGroup[LddPduIndex];
            #endif
            #endif
            /* polyspace-begin CWE:1071 [Not a defect:Low] "Depends on CanIf Configurations" */
            /* polyspace +1 RTE:UNR [Not a defect:Low] "The section is reachable in another configuration" */
            if((Com_GaaRxIpdu[LddIpduIndex].ucRxConfig &
                                              COM_RX_DM_CONFIG_MASK) != COM_FALSE)
            {
              #if(COM_RX_IPDU_DM == STD_ON)
              if((uint16)COM_ZERO <
                Com_GaaRxDmStatus[Com_GaaRxIpdu[LddIpduIndex].ddRxIpduDmIndex])
              {
                /* @Trace: Com_SUD_API_00270 */
                SchM_Enter_Com_RX_DM_STS_PROTECTION_AREA();
                Com_GaaRxDmStatus[Com_GaaRxIpdu[LddIpduIndex].ddRxIpduDmIndex]--;
                SchM_Exit_Com_RX_DM_STS_PROTECTION_AREA();
              }
              #endif
            }
            /* polyspace-end CWE:1071 [Not a defect:Low] "Depends on CanIf Configurations" */
            /* @Trace: Com_SUD_API_00271 */
            LddNoOfIpdus--;
            LddPduIndex--;
          }
        }
        SchM_Enter_Com_RX_DM_STS_PROTECTION_AREA();
        /* @Trace: Com_SUD_API_00268 */
        /* Enable Ipdu Group Status */
        Com_GaaIpduGrpDmStatus[LpIpduGroup->usGroupIndex] &=
                                          (uint8)(~(LpIpduGroup->ucStatusMask));
        SchM_Exit_Com_RX_DM_STS_PROTECTION_AREA();
      } /* Check whether deadline monitoring is active */
    } /* @End if(COM_TRUE == (LpIpduGroup->blRxDmEnabled)) */
    /* polyspace-end CWE:561 CWE:570 CWE:571 [Justified:Low] "Depends on CanIf Configurations" */
  }
}
/* polyspace-end CODE-METRIC:LEVEL [Justified:Low] "High risk of code changes: High frequency of use" */
/* polyspace-end CODE-METRIC:VG [Justified:High] "High risk of code changes: High frequency of use" */
#define COM_STOP_SEC_CODE
#include "MemMap.h"
#else
#define COM_START_SEC_CODE
#include "MemMap.h"
FUNC(void, COM_CODE) Com_DisableReceptionDM(Com_IpduGroupIdType IpduGroupId)
{
  /* @Trace: Com_SUD_API_01323 */
  COM_UNUSED(IpduGroupId);
}
#define COM_STOP_SEC_CODE
#include "MemMap.h"
#endif
#endif /*#if (((COM_VARIANT_POSTBUILD_SUPPORT == STD_ON) && ((COM_TX_IPDU_GROUP_COUNT_MAX>0) || (COM_RX_IPDU_GROUP_COUNT_MAX >0))) || \
((COM_TX_IPDU_GROUP_COUNT>0) || (COM_RX_IPDU_GROUP_COUNT >0)))*/
/*******************************************************************************
** Function Name        : Com_TxCounterUpdate                                 **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function added for cyclomatic complexity reduction. **
**                        Updates counter value in the I-PDU buffer           **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : NA                                                  **
**                                                                            **
** Input Parameters     : LpTxIpduCounter                                     **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Com_GaaTxPack                 **
**                                              Com_GaaTxIpduCountVal         **
**                        Function(s) invoked : SchM_Enter_xxx()              **
**                                              SchM_Exit_xxx()               **
**                                              pWrFuncPtr                    **
*******************************************************************************/
#if(COM_TX_IPDU_COUNTER_ENABLED == STD_ON)
#define COM_START_SEC_CODE
#include "MemMap.h"
FUNC(void, COM_CODE) Com_TxCounterUpdate
   (P2CONST(Com_TxIpduCounter, AUTOMATIC, COM_CONST) LpTxIpduCounter)
{
  /* @Trace: Com_SUD_API_00272 */
  P2CONST(Com_TxPack, AUTOMATIC, COM_CONST) LpTxPack;
  uint8 LucTxIpduCntVal;
  /* Get the pointer to TxPack structure */
  LpTxPack = &Com_GaaTxPack[LpTxIpduCounter->ddTxPackIndex];
  /* Get the present counter data */
  LucTxIpduCntVal =
    Com_GaaTxIpduCountVal[LpTxIpduCounter->ucTxIpduCountData];
  /* Increment I-PDU count value */
  LucTxIpduCntVal++;
  /* Apply wrap around mask to the counter data */
  LucTxIpduCntVal &= LpTxIpduCounter->ucTxIpduCntWrpMask;
  #if(COM_SIG_WR_FUNC_COUNT > COM_MACRO_ZERO)
  /* Invoke write function to pack counter data to I-PDU buffer */
  (void)Com_PackRequestWrite(LpTxPack,
  (P2CONST(void, AUTOMATIC, COM_CONST)) &LucTxIpduCntVal);
  #endif
  /* Enter protection area */
  SchM_Enter_Com_IPDU_COUNTER_PROTECTION();
  /* Load present counter data in buffer */
  Com_GaaTxIpduCountVal[LpTxIpduCounter->ucTxIpduCountData] =
  LucTxIpduCntVal;
  /* Exit Critical Area */
  SchM_Exit_Com_IPDU_COUNTER_PROTECTION();
}
#define COM_STOP_SEC_CODE
#include "MemMap.h"
#endif

/*******************************************************************************
** Function Name        : Com_ReadReceiveIpduList                             **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : Get ComRxPduId form ring buffer. This function will **
**                          return E_NOT_OK when don't have any unread data   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : ComRxPduId: Com_SignalIdType*                       **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     : Com_GaaReceiveIpduList     **
**                                                 Com_GaaReceiveIpduValue    **
**                        Function(s) invoked    : None                       **
*******************************************************************************/

#define COM_START_SEC_CODE
#include "MemMap.h"

FUNC(Std_ReturnType, COM_CODE) Com_ReadReceiveIpduList(
                                                   PduIdType* ComRxPduId)
{
  /* @Trace: Com_SUD_API_00273 */
  Std_ReturnType lddReturnVal;
  #if (STD_ON == COM_MULTI_CORE_SUPPORT)
  CoreIdType CoreId;
  #endif /* STD_ON == COM_MULTI_CORE_SUPPORT */
  uint16 lusReadIndex;
  uint16 lusCount;
  uint16 lusSize;

  P2VAR(Com_ReceiveIpduListType, AUTOMATIC, COM_VAR) lpReceiveIpduList;

  #if (STD_ON == COM_MULTI_CORE_SUPPORT)
  /* @Trace: Com_SUD_API_01400 */
  lddReturnVal = E_NOT_OK;
  CoreId = GetCoreID();
  /* check core id vaild*/
  if(CoreId <= COM_MULTI_CORE_MAX)
  {
    if(NULL_PTR != Com_GaaReceiveIpduList[CoreId].ptr)
    {
      /* @Trace: Com_SUD_API_00274 */
      /* Get address of buffer */
      lpReceiveIpduList = Com_GaaReceiveIpduList[CoreId].ptr;
      lddReturnVal = E_OK;
    }
  }

  if(E_OK==lddReturnVal)
  #else
  /* @Trace: Com_SUD_API_01324 */
  /* If multi core isn't support, only a buffer is generated */
  lpReceiveIpduList = &Com_GaaReceiveIpduValue[COM_ZERO];
  #endif /* STD_ON == COM_MULTI_CORE_SUPPORT */
  {
    /* @Trace: Com_SUD_API_00275 */
    /* check number of unread cell  */
    SchM_Enter_Com_RX_IPDU_STS_PROTECTION_AREA();
    lusCount = lpReceiveIpduList->usCount;
    /* size of buffer  */
    if((uint16)COM_ZERO < lusCount)
    {
      /* @Trace: Com_SUD_API_00276 */
      lusSize = lpReceiveIpduList->usSize;
      if(((uint16)COM_ONE) <= lusSize)
      {
        /* @Trace: Com_SUD_API_00277 */
        /*read data form ring buffer*/
        lusReadIndex = lpReceiveIpduList->usReadIndex;
        /* polyspace +1 RTE:IDP [Not a defect:Low] "Pointer is inside its bound. This is assured by generator" */
        *ComRxPduId = (PduIdType)(lpReceiveIpduList->pList[lusReadIndex]);
        /* inc pointer to next cell */
        if((lusSize - (uint16)COM_ONE) <= lusReadIndex)
        {
          /* @Trace: Com_SUD_API_00278 */
          /* reset pointer to start */
          lusReadIndex = (uint16)COM_ZERO;
        }
        else
        {
          /* @Trace: Com_SUD_API_00279 */
          lusReadIndex++;
        }
        /* @Trace: Com_SUD_API_00280 */
        /* backup value */
        lpReceiveIpduList->usReadIndex = lusReadIndex;
        /* update number of unread cell */
        lusCount--;
      }
      else
      {
        /* @Trace: Com_SUD_API_00281 */
        /* if only a IpduR is config, read data form Com_GaaRxIpdu */
        *ComRxPduId = (uint16)COM_ZERO;
        /* update number of unread cell */
        lusCount = (uint16)COM_ZERO;
      }
      /* @Trace: Com_SUD_API_00282 */
      /* backup value */
      lpReceiveIpduList->usCount = lusCount;
      /* set return ok */
      lddReturnVal = E_OK;
    }
    else
    {
      /* @Trace: Com_SUD_API_00283 */
      /* Don't have any unread data */
      lddReturnVal = E_NOT_OK;
    }
    SchM_Exit_Com_RX_IPDU_STS_PROTECTION_AREA();
  }
  /* @Trace: Com_SUD_API_00284 */
  /* Return value */
  return lddReturnVal;
}

#define COM_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
** Function Name        : Com_WriteReceiveIpduList                            **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : Put ComRxPduId to ring buffer. When ring buffer is  **
**                          full, oldest data will overwrite                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : ComRxPduId                                          **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     : Com_GaaReceiveIpduList     **
**                                                 Com_GaaReceiveIpduValue    **
**                        Function(s) invoked    : None                       **
*******************************************************************************/

#define COM_START_SEC_CODE
#include "MemMap.h"

FUNC(void, COM_CODE) Com_WriteReceiveIpduList(PduIdType ComRxPduId)
{
  /* @Trace: Com_SUD_API_00285 */
  #if (STD_ON == COM_MULTI_CORE_SUPPORT)
  Std_ReturnType lddReturnVal;
  CoreIdType CoreId;
  #endif /* STD_ON == COM_MULTI_CORE_SUPPORT */
  uint16 lusReadIndex;
  uint16 lusWriteIndex;
  uint16 lusCount;
  uint16 lusSize;

  P2VAR(Com_ReceiveIpduListType, AUTOMATIC, COM_VAR) lpReceiveIpduList;

  #if (STD_ON == COM_MULTI_CORE_SUPPORT)
  /* @Trace: Com_SUD_API_01401 */
  lddReturnVal = E_NOT_OK;
  CoreId = GetCoreID();
  /* check core id vaild*/
  if(CoreId <= COM_MULTI_CORE_MAX)
  {
    if(NULL_PTR != Com_GaaReceiveIpduList[CoreId].ptr)
    {
      /* @Trace: Com_SUD_API_00286 */
      /* Get address of buffer */
      lpReceiveIpduList = Com_GaaReceiveIpduList[CoreId].ptr;
      lddReturnVal = E_OK;
    }
  }

  if(E_OK==lddReturnVal)
  #else
  /* @Trace: Com_SUD_API_01325 */
  /* If multi core isn't support, only a buffer is generated */
  lpReceiveIpduList = &Com_GaaReceiveIpduValue[COM_ZERO];
  #endif /* STD_ON == COM_MULTI_CORE_SUPPORT */
  {
    /* @Trace: Com_SUD_API_00287 */
    /* check number of unread cell  */
    SchM_Enter_Com_RX_IPDU_STS_PROTECTION_AREA();
    lusSize = lpReceiveIpduList->usSize;
    lusCount = lpReceiveIpduList->usCount;
    /* size of buffer  */
    if(((uint16)COM_ONE) <= lusSize)
    {
      /* @Trace: Com_SUD_API_00288 */
      /*write data form ring buffer*/
      lusWriteIndex = lpReceiveIpduList->usWriteIndex;
      /* polyspace +1 RTE:IDP [Not a defect:Low] "Pointer is not null. This is assured by generator" */
      lpReceiveIpduList->pList[lusWriteIndex] = (PduIdType)ComRxPduId;
      /* inc pointer to next cell */
      if((lusSize - (uint16)COM_ONE) <= lusWriteIndex)
      {
        /* @Trace: Com_SUD_API_00289 */
        /* reset pointer to start */
        lusWriteIndex = (uint16)COM_ZERO;
      }
      else
      {
        /* @Trace: Com_SUD_API_00290 */
        lusWriteIndex++;
      }
      /* @Trace: Com_SUD_API_00291 */
      lpReceiveIpduList->usWriteIndex = lusWriteIndex;
      /* check if buffer is full */
      if(lusSize <= lusCount)
      {
        /* @Trace: Com_SUD_API_00292 */
        lusReadIndex = lpReceiveIpduList->usReadIndex;
        /* Remove a unread data */
        if((lusSize + (uint16)COM_ONE) <= lusReadIndex)
        {
          /* @Trace: Com_SUD_API_00293 */
          /* reset pointer to start */
          lusReadIndex = (uint16)COM_ZERO;
        }
        else
        {
          /* @Trace: Com_SUD_API_00294 */
          lusReadIndex++;
        }
        /* @Trace: Com_SUD_API_00295 */
        /* backup value */
        lpReceiveIpduList->usReadIndex = lusReadIndex;
      }
      else
      {
        /* @Trace: Com_SUD_API_00296 */
        /* update number of unread cell */
        lusCount++;
      }
    }
    else
    {
      /* @Trace: Com_SUD_API_00297 */
      /* if only a IpduR is config, don't need to store data */
    	lpReceiveIpduList->usCount = (uint16)COM_ONE;
    }
    /* @Trace: Com_SUD_API_00298 */
    /* backup value */
    lpReceiveIpduList->usCount = lusCount;
    SchM_Exit_Com_RX_IPDU_STS_PROTECTION_AREA();
  }
}

#define COM_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
** Function Name        : Com_ResetReceiveIpduList                            **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : Return number of unread data                        **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : ComRxPduId                                          **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : uint16                                              **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     : Com_GaaReceiveIpduList     **
**                                                 Com_GaaReceiveIpduValue    **
**                        Function(s) invoked    : None                       **
*******************************************************************************/

#define COM_START_SEC_CODE
#include "MemMap.h"

FUNC(void, COM_CODE) Com_ResetReceiveIpduList(void)
{
  /* @Trace: Com_SUD_API_00299 */
  #if (STD_ON == COM_MULTI_CORE_SUPPORT)
  Std_ReturnType lddReturnVal;
  CoreIdType CoreId;
  #endif /* STD_ON == COM_MULTI_CORE_SUPPORT */

  P2VAR(Com_ReceiveIpduListType, AUTOMATIC, COM_VAR) lpReceiveIpduList;

  #if (STD_ON == COM_MULTI_CORE_SUPPORT)
  /* @Trace: Com_SUD_API_01402 */
  lddReturnVal = E_NOT_OK;
  CoreId = GetCoreID();
  /* check core id vaild*/
  if(CoreId <= COM_MULTI_CORE_MAX)
  {
    if(NULL_PTR != Com_GaaReceiveIpduList[CoreId].ptr)
    {
      /* @Trace: Com_SUD_API_00300 */
      /* Get address of buffer */
      lpReceiveIpduList = Com_GaaReceiveIpduList[CoreId].ptr;
      lddReturnVal = E_OK;
    }
  }

  if(E_OK==lddReturnVal)
  #else
  /* @Trace: Com_SUD_API_01326 */
  /* If multi core isn't support, only a buffer is generated */
  lpReceiveIpduList = &Com_GaaReceiveIpduValue[COM_ZERO];
  #endif /* STD_ON == COM_MULTI_CORE_SUPPORT */
  {
    /* @Trace: Com_SUD_API_00301 */
    /* check number of unread cell  */
	SchM_Enter_Com_RX_IPDU_STS_PROTECTION_AREA();
    lpReceiveIpduList->usWriteIndex = (uint16)COM_ZERO;
    lpReceiveIpduList->usReadIndex = (uint16)COM_ZERO;
    lpReceiveIpduList->usCount = (uint16)COM_ZERO;
	SchM_Exit_Com_RX_IPDU_STS_PROTECTION_AREA();
  }
}

#define COM_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
** Function Name        : Com_IpduFilterStatusUpdate                          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function update global data prepare for        **
**                        Tx IPDU TMS filter status                           **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Cyclic                                              **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :   Com_GaaTxDMTimer         **
**                                                   Com_GaaTxIpduDm          **
**                                                   Com_GaaTxMDTimer         **
**                                                   Com_GaaTxIpduStatusBit   **
**                        Function(s) invoked    :   SchM_Enter_Com()         **
**                                                   SchM_Exit_Com()          **
*******************************************************************************/
#if(COM_TX_IPDU_TMS_SIG_BASED == STD_ON)
#define COM_START_SEC_CODE
#include "MemMap.h"
FUNC(void, COM_CODE) Com_IpduFilterStatusUpdate(
  P2CONST(Com_TxIpduModeSel, AUTOMATIC, COM_CONST) LpTxModeSelect,
  P2VAR(uint8, AUTOMATIC, COM_VAR) LpFilterStatus,
  P2VAR(boolean, AUTOMATIC, COM_VAR) LpFilterResult,
  P2VAR(uint8, AUTOMATIC, COM_VAR) LucFilterStatusIndex)
{
  /* @Trace: Com_SUD_API_00302 */
  uint8 LucFilterStsCount;
  P2VAR(uint8, AUTOMATIC, COM_VAR) LpFilterStatusLocal;

  LpFilterStatusLocal = LpFilterStatus;

  /* Get the counter */
  LucFilterStsCount = LpTxModeSelect->ucFilterStatusCount;
  /* Loop for all the signals configured for filtering */
  do
  {
    /* @Trace: Com_SUD_API_00303 */
    /* Decrement the filter status count */
    LucFilterStsCount--;
    /* Check whether filter status is set to true */
    if(*LpFilterStatusLocal != COM_ZERO)
    {
      /* @Trace: Com_SUD_API_00304 */
      /* Set filter status count to zero to break the loop */
      LucFilterStsCount = COM_ZERO;
      /* Set the return value to true */
      *LpFilterResult = COM_TRUE;

    } /* if(*LpFilterStatus != COM_ZERO) */

    /* @Trace: Com_SUD_API_00305 */
    /* Increment the filter status pointer to point to n
        filter status area */
    (*LucFilterStatusIndex)++;
    #if(COM_FILTER_STATUS_COUNT > COM_MACRO_ZERO)
    LpFilterStatusLocal =
        &Com_GaaFilterStatus[(*LucFilterStatusIndex)];
    #endif
  }while(LucFilterStsCount != COM_ZERO);
}
#define COM_STOP_SEC_CODE
#include "MemMap.h"
#endif

/*******************************************************************************
** Function Name        : Com_TxBuffersReInit                                 **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This subfunction for startTx IPDUs                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Reentrant                                       **
**                                                                            **
** Input Parameters     :                                                     **
**                                                                            **
** InOut parameter      :                                                     **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Com_GaaIpduGroup              **
*******************************************************************************/
/* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
#if((COM_BUFFER_INITIATE_ON_PDU_START_TIME == STD_ON) || (COM_BUFFER_INITIATE_ON_USER_CALLOUT == STD_ON))
#if (((COM_VARIANT_POSTBUILD_SUPPORT == STD_ON) &&\
  ((COM_TX_IPDU_GROUP_COUNT_MAX>0) || (COM_RX_IPDU_GROUP_COUNT_MAX >0))) || \
  ((COM_TX_IPDU_GROUP_COUNT>0) || (COM_RX_IPDU_GROUP_COUNT >0)))
#define COM_START_SEC_CODE
#include "MemMap.h"
#if(COM_TX_IPDU == STD_ON)
/* polyspace-begin CODE-METRIC:PATH [Justified:Low] "High risk of code changes: High frequency of use" */
/* polyspace-begin CODE-METRIC:VG [Justified:High] "High risk of code changes: High frequency of use" */
FUNC(void, COM_CODE) Com_TxBuffersReInit(PduIdType LddIpduHandleId)
{
  #if(COM_TX_SIGGROUP == STD_ON)
  /* Shadow buffer local index*/
  uint16 txSigGrpIdx;
  #if((COM_TX_SIGGROUP_TRIGONCHANGE == STD_ON) &&\
      (COM_TX_SIGGROUP_GROUPSIG_TRIGONCHANGE == STD_ON))
  /* Local variable to store no of signal or size */
  uint16 LusNoOfSigOrSize;
  /* Local variable to store Tx Signal InGroup index */
  Com_SignalIdType LddTxSigInGrpIndex;
  P2CONST(Com_TxSigInGrp, AUTOMATIC, COM_CONST) LpTxSigInGrp;
  #endif
  #if(COM_TX_IPDU_TMS_SIG_BASED == STD_ON)
  #if((COM_TX_SIGNAL == STD_ON) && (COM_TX_SIGNAL_FILTER == STD_ON))
  /* Local Index */
  uint16 numNonContiguousRange;
  uint16 startIndex;
  /* Pointer to Tx Signal Array */
  P2CONST(Com_TxSignal, AUTOMATIC, COM_CONST) pTxSig;
  #endif

  #if((COM_TX_SIGGROUP_FILTER == STD_ON) && (COM_TX_SIGGROUP == STD_ON))
  /* Pointer to Tx Signal Group Array */
  P2CONST(Com_TxSigInGrp, AUTOMATIC, COM_CONST) pTxSigGrp;
  #endif
  #endif

  #if(COM_TX_IPDU_TMS_SIG_BASED == STD_ON)
  #if((COM_TX_SIGNAL == STD_ON) && (COM_TX_SIGNAL_FILTER == STD_ON))
  PduLengthType LddNoOfByteComFilterSig;
  uint8 LucSizeOrDataComFilterSig;
  #endif
  #endif

	#if(COM_TX_IPDU_TMS_SIG_BASED == STD_ON)
	#if((COM_TX_SIGGROUP_FILTER == STD_ON) && (COM_TX_SIGGROUP == STD_ON))
  PduLengthType LddNoOfByteComFilterSigGrp;
  uint8 LucSizeOrDataComFilterSigGrp;
  #endif
  #endif
  #if(COM_VARIANT_POSTBUILD_SUPPORT == STD_OFF)
  txSigGrpIdx= Com_GaaSignalGroupMappedTxIpdus[LddIpduHandleId];
  /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
  #else
  if (Com_GaaSignalGroupMappedTxIpdus != NULL_PTR)
  {
	  txSigGrpIdx= Com_GaaSignalGroupMappedTxIpdus[LddIpduHandleId];
  }
  #endif
  #endif

	#if((COM_TX_IPDU_TMS_SIG_BASED == STD_ON) ||\
	 (COM_TX_IPDU_TMS_EXPLICIT == STD_ON) || (COM_TX_IPDU_PT == STD_ON) ||\
	 (COM_TX_IPDU_DM == STD_ON) || (COM_TX_TP_SUPPORT == STD_ON) ||\
	 (COM_TX_IPDU_REPETITION == STD_ON) ||\
	 (COM_TX_IPDU_COUNTER_ENABLED == STD_ON) ||\
	 (COM_TX_SIGNAL_UB == STD_ON) || (COM_TX_SIGGROUP_UB == STD_ON) ||\
	 (COM_TX_IPDU_MINDELAY_ENABLED == STD_ON))

	/* @Trace: Com_SUD_API_01801 */
	/* Initialize Data of the I-PDU */
	/* polyspace +1 RTE:STD_LIB [Not a defect:Low] "All pointers are available and in range. This is assured by generator" */
	memcpy((void *)Com_GaaTxPduInfoPtr[LddIpduHandleId].SduDataPtr, \
	  (const void *)(Com_GaaTxIpdu[LddIpduHandleId].pReInitBuffer),
	  Com_GaaTxPduInfoPtr[LddIpduHandleId].SduLength);
  #endif

  #if(COM_TX_SIGGROUP == STD_ON)
  /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
	#if(COM_VARIANT_POSTBUILD_SUPPORT == STD_ON)
  if (Com_GlNoOfTxSigGrp > (uint16)COM_MACRO_ZERO)
  #endif
  {
    /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
    #if (COM_VARIANT_POSTBUILD_SUPPORT == STD_ON)
    if (txSigGrpIdx < Com_GlNoOfTxSigGrp)
    #else
    /* polyspace-begin CWE:571 [Not a defect:Low] "Depends on CanIf Configurations" */
    /* polyspace +1 DEFECT: MISRA-C3:14.3[Justified:Low] "Dead Code by Configuration" */
    if (txSigGrpIdx < COM_TX_SIGGROUP_COUNT)
    #endif
    {
      /* polyspace-begin CWE:571 [Not a defect:Low] "Depends on CanIf Configurations" */
      /* polyspace-begin DEFECT:DEAD_CODE DEFECT:USELESS_IF [Not a defect:Low] "It depends on configuration" */
      /* polyspace-begin MISRA-C3:14.3 MISRA-C3:2.1 [Justified:Low] "It depends on configuration" */
      if (txSigGrpIdx != COM_SIGNAL_GROUP_UNMAPPED_IPDU_VALUE)
      {
        #if(COM_TX_SIGGROUP_ARRAY_ACCESS == STD_ON)
        if(Com_GaaTxSigGroup[txSigGrpIdx].blArrayAccess == COM_FALSE)
        #endif
        /* polyspace-end DEFECT:DEAD_CODE DEFECT:USELESS_IF [Not a defect:Low] "It depends on configuration" */
        /* polyspace-end MISRA-C3:14.3 MISRA-C3:2.1 [Justified:Low] "It depends on configuration" */
        {
          #if((COM_TX_SIGGROUP_TRIGONCHANGE == STD_ON) &&\
          (COM_TX_SIGGROUP_GROUPSIG_TRIGONCHANGE == STD_ON))
          LusNoOfSigOrSize = Com_GaaTxSigGroup[txSigGrpIdx].usGroupSignalCount;
          LddTxSigInGrpIndex = Com_GaaTxSigGroup[txSigGrpIdx].ddTxGrpSigIndex;
          LpTxSigInGrp = &Com_GaaTxSigInGrp[LddTxSigInGrpIndex];

          /* Intialize old_value of old signal buffer for each signal */
          do
          {
            if (LpTxSigInGrp->pSignalBuffer != NULL_PTR){
              memcpy(LpTxSigInGrp->pSignalBuffer,
              LpTxSigInGrp->pReInitBuffer,
              LpTxSigInGrp->usSignalBufferSize);
            }

            LusNoOfSigOrSize--;
            /* Increment the Index of Tx Group Signal by one and get the next one. */
            LddTxSigInGrpIndex++;
            LpTxSigInGrp = &(Com_GaaTxSigInGrp[LddTxSigInGrpIndex]);
          }while(LusNoOfSigOrSize != COM_ZERO);
          #endif
          /* Initialize shadow buffer of included signal groups */
          /* @Trace: Com_SUD_API_01804 */
          /* For Signal Group, The Total Length of Group is ddSigTypeOrSize element*/
          /* polyspace +1 RTE:STD_LIB [Not a defect:Low] "All pointers are available and in range. This is assured by generator" */
          memcpy(Com_GaaTxSigGroup[txSigGrpIdx].pShadowBuffer,
          Com_GaaTxSigGroup[txSigGrpIdx].pReInitBuffer,
          Com_GaaTxPack[Com_GaaTxSigGroup[txSigGrpIdx].ddTxSigGrpPackIndex].ddSigTypeOrSize);
        }
      }
      /* polyspace-end CWE:571 [Not a defect:Low] "Depends on CanIf Configurations" */
    }
    /* polyspace-end CWE:571 [Not a defect:Low] "Depends on CanIf Configurations" */
	}
	#endif

	/* Intialize old_value of filter mechanisms for each signal */
	#if(COM_TX_IPDU_TMS_SIG_BASED == STD_ON)
	#if((COM_TX_SIGNAL == STD_ON) && (COM_TX_SIGNAL_FILTER == STD_ON))
	/* For Signal */
  #if (COM_VARIANT_POSTBUILD_SUPPORT == STD_ON)
  if (Com_GaaTxIpduToFilteredSignalIndexMap != NULL_PTR)
  #endif
  {
    /* polyspace-begin CWE:571 [Not a defect:Low] "Depends on CanIf Configurations" */
    /* polyspace +1 DEFECT: MISRA-C3:14.3 [Justified:Low] "Dead Code by Configuration" */
    if (Com_GaaTxIpduToFilteredSignalIndexMap[LddIpduHandleId].numNonContiguousRanges != 0U)
    {
      uint16 rangeIdx;
      numNonContiguousRange = Com_GaaTxIpduToFilteredSignalIndexMap[LddIpduHandleId].numNonContiguousRanges;
      startIndex = Com_GaaTxIpduToFilteredSignalIndexMap[LddIpduHandleId].startIdxOfIpduInGaaFilteredTxSignalStartEnd;

      for (rangeIdx = startIndex; rangeIdx < (startIndex + numNonContiguousRange); rangeIdx++)
      {
        uint16 IdxTxSig;
        uint16 rangeStart = Com_GaaFilteredTxSignalStartEnd[rangeIdx].signalRangeStart;
        uint16 rangeEnd = Com_GaaFilteredTxSignalStartEnd[rangeIdx].signalRangeEnd;
        for (IdxTxSig = rangeStart; IdxTxSig <= rangeEnd; IdxTxSig++)
        {
          /* Initialize pointer pTxSig */
          pTxSig = &Com_GaaTxSignal[IdxTxSig];
          /* polyspace +1 RTE:UNR [Not a defect:Low] "The section is reachable in another configuration" */
          if (pTxSig->ddTxPackIndex != COM_INVALID_PACK_INDEX_PARAM)
          {
            /* @Trace: Com_SUD_API_01808 */
            LddNoOfByteComFilterSig = (PduLengthType)(Com_GaaTxPack[pTxSig->ddTxPackIndex].ddSigTypeOrSize);
            /* polyspace-begin RTE:UNR [Not a defect:Low] "The section is reachable in another configuration" */
            /* Initialize old value only apply for Signal has filter type is MASKED_NEW_DIFFERS_MASKED_OLD */
            if((pTxSig->pFilter != NULL_PTR) &&\
              (pTxSig->blfilterMasked == COM_TRUE) &&\
              (pTxSig->ddTxIpduIndex == LddIpduHandleId))
            {
            /* polyspace-end RTE:UNR [Not a defect:Low] "The section is reachable in another configuration" */
              /* @Trace: Com_SUD_API_01809 */
              LucSizeOrDataComFilterSig = ((uint8)(LddNoOfByteComFilterSig & COM_SIG_SIZE_MASK_VALUE) >> COM_FOUR);
              memcpy(
              ((P2CONST(Com_FilterMaskedNew, AUTOMATIC, COM_CONST))
                (pTxSig->pFilter))->pSignalBuffer,
              ((P2CONST(Com_FilterMaskedNew, AUTOMATIC, COM_CONST))
                (pTxSig->pFilter))->pReInitBuffer,
              ((uint8)LucSizeOrDataComFilterSig));
            }
          }
        }
      }
    }
    /* polyspace-end CWE:571 [Not a defect:Low] "Depends on CanIf Configurations" */
  }
	#endif  /* end #if((COM_TX_SIGNAL == STD_ON) && (COM_TX_SIGNAL_FILTER == STD_ON)) */
	#endif  /* end #if(COM_TX_IPDU_TMS_SIG_BASED == STD_ON) */

	/* For Signal Group */
	#if(COM_TX_IPDU_TMS_SIG_BASED == STD_ON)
	#if((COM_TX_SIGGROUP_FILTER == STD_ON) && (COM_TX_SIGGROUP == STD_ON))
  /* @Trace: Com_SUD_API_01812 */
  #if (COM_VARIANT_POSTBUILD_SUPPORT == STD_ON)
  if (Com_GaaTxIpduFilteredGrpSigMap != NULL_PTR)
  #endif
  {
    /* polyspace-begin CWE:571 [Not a defect:Low] "Depends on CanIf Configurations" */
    /* polyspace +1 DEFECT: MISRA-C3:14.3 [Justified:Low] "Dead Code by Configuration" */
    if (Com_GaaTxIpduFilteredGrpSigMap[LddIpduHandleId].usSignalIndex != INVALID_INDEX)
    {
      uint16 rangeIdx;
      uint16 lusIdxComGaaTxSigInGrp = Com_GaaTxIpduFilteredGrpSigMap[LddIpduHandleId].usSignalIndex;
      uint16 lusTxIpduFilterCount = Com_GaaTxIpduFilteredGrpSigMap[LddIpduHandleId].usSignalLength;
      for (rangeIdx = lusIdxComGaaTxSigInGrp; rangeIdx < (lusIdxComGaaTxSigInGrp + lusTxIpduFilterCount); rangeIdx++)
      {
        /* Initialize pointer pTxSigGrp */
        pTxSigGrp = &Com_GaaTxSigInGrp[Com_GaaTxSigInGrpFilteredIndexes[rangeIdx]];
        if (pTxSigGrp->ddTxPackIndex != COM_INVALID_PACK_INDEX_PARAM)
        {
          /* polyspace-begin RTE:UNR [Not a defect:Low] "The section is reachable in another configuration" */
          /* Initialize old value only apply for Signal has filter type is MASKED_NEW_DIFFERS_MASKED_OLD */
          #if(COM_TX_SIGINGRP_FILTER_SUPPORT == STD_ON)
          /* @Trace: Com_SUD_API_01813 */
          LddNoOfByteComFilterSigGrp = (PduLengthType)(Com_GaaTxPack[pTxSigGrp->ddTxPackIndex].ddSigTypeOrSize);
          if((pTxSigGrp->blfilterMasked == COM_TRUE) && (pTxSigGrp->pFilter != NULL_PTR))
          {
          /* polyspace-end RTE:UNR [Not a defect:Low] "The section is reachable in another configuration" */
            /* When SignalGroup doesn't use signal array access, the group singal will be available in Com_GaaTxPack
            otherwise, if SignalGroup uses Arrayaccess, and the group signal with filter differ NULL_PTR will be
            available in Com_GaaRxUnpack*/
            #if(COM_TX_SIGGROUP_ARRAY_ACCESS == STD_ON)
            if(Com_GaaTxSigGroup[pTxSigGrp->ddSigGrpIndex].blArrayAccess == COM_FALSE)
            #endif
            {
              /* @Trace: Com_SUD_API_01814 */
              LucSizeOrDataComFilterSigGrp = ((uint8)(LddNoOfByteComFilterSigGrp & COM_SIG_SIZE_MASK_VALUE) >> COM_FOUR);
              memcpy(
                ((P2CONST(Com_FilterMaskedNew, AUTOMATIC, COM_CONST))
                (pTxSigGrp->pFilter))->pSignalBuffer,
                ((P2CONST(Com_FilterMaskedNew, AUTOMATIC, COM_CONST))
                (pTxSigGrp->pFilter))->pReInitBuffer,
                ((uint8)LucSizeOrDataComFilterSigGrp));
            }
            #if((COM_TX_SIGGROUP_ARRAY_ACCESS == STD_ON) &&\
            (COM_TX_SIGGROUP_ARRAY_TMS == STD_ON))
            else
            {
              /* @Trace: Com_SUD_API_01830 */
              memcpy(
              ((P2CONST(Com_FilterMaskedNew, AUTOMATIC, COM_CONST))
                (pTxSigGrp->pFilter))->pSignalBuffer,
              ((P2CONST(Com_FilterMaskedNew, AUTOMATIC, COM_CONST))
                (pTxSigGrp->pFilter))->pReInitBuffer,
              (Com_GaaRxUnpack[pTxSigGrp->ddTxUnpackIndex].ddSignalSize));
            }
            #endif
          }
          #endif  /* end #if(COM_TX_SIGINGRP_FILTER_SUPPORT == STD_ON) */
        }
      }
    }
    /* polyspace-end CWE:571 [Not a defect:Low] "Depends on CanIf Configurations" */
  }
	#endif
	#endif
}
/* polyspace-end CODE-METRIC:PATH [Justified:Low] "High risk of code changes: High frequency of use" */
/* polyspace-end CODE-METRIC:VG [Justified:High] "High risk of code changes: High frequency of use" */
#endif
#define COM_STOP_SEC_CODE
#include "MemMap.h"
#endif
#endif

#if(COM_BUFFER_INITIATE_ON_USER_CALLOUT == STD_ON)
#if((COM_TX_IPDU == STD_ON) || (COM_RX_IPDU == STD_ON))
#define COM_START_SEC_CODE
#include "MemMap.h"
/* Ensure that the Com_BufferInitCallout function is called only by the BswM Action. */
/* Do not directly call the Com_BufferInitCallout function within the User logic. */
FUNC(void, COM_CODE) Com_BufferInitCallout(void)
{
  uint8 LucReturnValue = (uint8)E_OK;
  if(Com_GddComStatus == COM_UNINIT)
  {
    LucReturnValue = (uint8)E_NOT_OK;
    #if(COM_DEV_ERROR_DETECT ==  STD_ON)
    COM_DET_INIT_STATUS_CHECK_FLAG(COMSERVICEID_BUFFERINITCALLOUT);
    #endif
  }
  if(LucReturnValue == (uint8)E_OK)
  {
    #if(COM_TX_IPDU == STD_ON)
    /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
    #if (((COM_VARIANT_POSTBUILD_SUPPORT == STD_ON) &&\
    ((COM_TX_IPDU_GROUP_COUNT_MAX>0) || (COM_RX_IPDU_GROUP_COUNT_MAX >0))) || \
    ((COM_TX_IPDU_GROUP_COUNT>0) || (COM_RX_IPDU_GROUP_COUNT >0)))

    PduIdType LusTxIpduHandleId = (PduIdType)COM_TX_IPDU_COUNT;

    do {
      LusTxIpduHandleId--;
      Com_TxBuffersReInit(LusTxIpduHandleId);
    } while(LusTxIpduHandleId > (PduIdType)COM_ZERO);

    #else
    (void)0;
    #endif
    #endif

    #if(COM_RX_IPDU == STD_ON)
    #if((COM_RX_SIGGROUP == STD_ON) || \
      ((COM_RX_SIGNAL_FILTER == STD_ON) && (COM_RX_SIGNAL == STD_ON)) || \
      ((COM_RX_SIGGROUP_FILTER == STD_ON) && (COM_RX_SIGGROUP == STD_ON)))

    /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
    #if (COM_VARIANT_POSTBUILD_SUPPORT == STD_ON)
    PduIdType LusRxIpduHandleId = Com_GlNoOfRxIpdu;
    #else
    PduIdType LusRxIpduHandleId = (PduIdType)COM_RX_IPDU_COUNT;
    #endif

    do {
      LusRxIpduHandleId--;
      Com_RxBuffersReInit(LusRxIpduHandleId);
    } while(LusRxIpduHandleId > (PduIdType)COM_ZERO);

    #else
    (void)0;
    #endif
    #endif
  }
}
#define COM_STOP_SEC_CODE
#include "MemMap.h"
#endif
#endif

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
