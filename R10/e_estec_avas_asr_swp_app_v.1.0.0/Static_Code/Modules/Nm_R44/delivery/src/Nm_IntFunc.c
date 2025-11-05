/*******************************************************************************
**  (C) 2021 HYUNDAI AUTOEVER Corp.                                           **
**  Confidential Proprietary Information. Distribution Limited.               **
**  This source code is permitted to be used only in projects contracted      **
**  with Hyundai Autoever, and any other use is prohibited.                   **
**  If you use it for other purposes or change the source code,               **
**  you may take legal responsibility.                                        **
**  In this case, There is no warranty and technical support.                 **
**                                                                            **
**  SRC-MODULE: Nm_IntFunc.c                                                  **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR Nm Module                                             **
**                                                                            **
**  PURPOSE   : Provides definition of Internal Functions:                    **
**              Nm_GetChannelIndex                                            **
**              Nm_DelayShutdown                                              **
**              Nm_StartShutdown                                              **
**              Nm_AbortShutdown                                              **
**              Nm_PerformShutdown                                            **
**              Nm_SetRequest                                                 **
**              Nm_CheckShutdown                                              **
**              Nm_HandleAbnormalModeChange                                   **
**              Nm_CheckClusterSleepInd                                       **
**              Nm_WakeupBus                                                  **
**              Nm_ReleasePassivechannel                                      **
**              Nm_NwRequestForPassiveChannel                                 **
**              Nm_ClusterShutdownCheck                                       **
**              Nm_PassiveChannelReleaseCheck                                 **
**              Nm_EnterExclusiveArea                                         **
**              Nm_ExitExclusiveArea                                          **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: no                                           **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision   Date          By           Description                          **
********************************************************************************
** 2.0.0      15-Oct-2024   NamNT1       CP44-11297, CP44-12724, CP44-14081   **
**                                       CP44-15046                           **
** 1.0.5      19-Feb-2024   DHKim        CP44-3592, CP44-3813, CP44-3884      **
** 1.0.4.0    21-Apr-2023   NamNT1       CP44-1709                            **
** 1.0.1.1    20-Jun-2022   SMKwon       CP44-105                             **
** 1.0.1      16-Mar-2022   LiemNT4      Implement support Post-Build and add **
**                                       comment polyspace                    **
** 1.0.0      04-Dec-2020   Autoever     Initial Version                      **
*******************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
/* Inclusion of Internal functions header file */
#include "Nm_IntFunc.h"
/* Inclusion for Global Variables */
#include "Nm_Globals.h"

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#if (NM_COORDINATOR_SUPPORT_ENABLED == STD_ON)

static FUNC(void, NM_CODE) Nm_HandleAbnormalModeChange(
  VAR(uint8, NM_APPL_DATA) clusterIdx,
  VAR(uint8, NM_APPL_DATA) networkIdx);

static FUNC(Std_ReturnType, NM_CODE) Nm_WakeupBus(
    VAR(uint8, NM_APPL_DATA) networkIdx,
    VAR(uint8, NM_APPL_DATA) chnlId,
    VAR(uint8, NM_APPL_DATA) exceptionNetworkIdx);

#if (NM_COORDINATOR_SYNC_SUPPORT == STD_ON)
static FUNC(void, NM_CODE) Nm_ReleasePassivechannel(
    VAR(uint8, NM_APPL_DATA) startIdx,
    VAR(uint8, NM_APPL_DATA) clusterIdx,
    VAR(uint8, NM_APPL_DATA) clusterSize);
#endif /* (NM_COORDINATOR_SYNC_SUPPORT == STD_ON) */
#endif /* (NM_COORDINATOR_SUPPORT_ENABLED == STD_ON) */


/*******************************************************************************
** Function Name        : Nm_GetChannelIndex                                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This API is called to get channel index from        **
**                        channel id.                                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : chnlId : Identification of the NM-channel           **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : ptrChnlIdx : Index in configuration channels array  **
**                                                                            **
** Return parameter     : TRUE  : If NM-channel is valid                      **
**                        FALSE : If NM-channel is invalid                    **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s) : Nm_ChannelIndexArray           **
**                                                                            **
**                        Function(s) Invoked : None                          **
*******************************************************************************/
#define NM_START_SEC_CODE
#include "MemMap.h"
/* polyspace-begin CODE-METRIC:CALLING [Justified:Low] "High frequence use" */
FUNC(boolean, NM_CODE) Nm_GetChannelIndex(
  VAR(NetworkHandleType, NM_APPL_DATA) chnlId,
  P2VAR(uint8, AUTOMATIC, NM_APPL_DATA) ptrChnlIdx)
{
  /* For storing return value */
  boolean returnVal;

  /* Initiate return value to false */
  /* @Trace: Nm_SUD_API_174 */
  returnVal = FALSE;

  /* Check if channel Id is not larger than maximum of configured channel id */
  /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
  #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
  if ((NetworkHandleType)Nm_MaxChannelId >= chnlId)
  #else
  if ((NetworkHandleType)NM_MAX_CHANNEL_ID >= chnlId)
  #endif  /* (NM_VARIANT_POSTBUID_SUPPORT == STD_ON) */
  {
    /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
    #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
    /* Check if channel index is valid */
    /* polyspace +1 RTE:IDP [Not a defect:Low] "This pointer will not outside since checked manually. It has no impact." */
    if ((uint8)Nm_NumberOfChannel > Nm_PtrChannelIndexArray[chnlId]) 
    {
      /* Get index of channel in Nm_ChannelConfig */
      *ptrChnlIdx = Nm_PtrChannelIndexArray[chnlId];
      /* Set return value to true */
      returnVal = TRUE;
    }
    #else
    /* Check if channel index is valid */
    /* polyspace-begin RTE:UNR [Not a defect:Low] "This condition shall be false if ChannelID(ComMChannelId) are not sequential. Then, 0XFF will be generated." */
    /* polyspace +1 MISRA-C3:14.3 CWE:571 [Not a defect:Low] "This condition shall be false if ChannelID(ComMChannelId) are not sequential. Then, 0XFF will be generated." */
    if (NM_NO_OF_CHANNELS > Nm_ChannelIndexArray[chnlId])
    {
      /* Get index of channel in Nm_ChannelConfig */
      /* @Trace: Nm_SUD_API_173 */
      *ptrChnlIdx = Nm_ChannelIndexArray[chnlId];
      /* Set return value to true */
      returnVal = TRUE;
    }
    /* polyspace-end RTE:UNR [Not a defect:Low] "This condition shall be false if ChannelID(ComMChannelId) are not sequential. Then, 0XFF will be generated." */
    #endif  /* (NM_VARIANT_POSTBUID_SUPPORT == STD_ON) */
  }
  return returnVal;
} /* End of Nm_GetChannelIndex() */
/* polyspace-end CODE-METRIC:CALLING [Justified:Low] "High frequence use" */
#define NM_STOP_SEC_CODE
#include "MemMap.h"
/*******************************************************************************
** Function Name        : Nm_CheckShutdown                                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This API is called to check if the network mode     **
**                        changed unexpectedly.                               **
**                        Then determine when all conditions for initiating   **
**                        the coordinated shutdown are met.                   **
**                                                                            **
** Sync/Async           : None                                                **
**                                                                            **
** Re-entrancy          : NA                                                  **
**                                                                            **
** Input Parameters     : chnlStartIdx:The starting index to the channel array**
**                        clusterIndex : Cluster Index in Cluster Array       **
**                        clusterSize: Number of channels belong to cluster   **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s) :  Nm_ChannelArray,              **
**                        Nm_ChannelConfig, Nm_SyncPointIndFlag,              **
**                        Nm_NetworkStatusFlag, Nm_ClusterStatusFlag,         **
**                        Nm_AbnormalModeChangeFlag,                          **
**                        Nm_SchMEnterFunc, Nm_SchMExitFunc                   **
**                        Function(s) Invoked : <BusNm>_NetworkRelease        **
*******************************************************************************/
/* @Trace: SRS_Nm_02514 SRS_Nm_00047 SRS_Nm_02516
 * SRS_Nm_00044 SRS_Nm_AR_00001
 */
#if (NM_COORDINATOR_SUPPORT_ENABLED == STD_ON)
#define NM_START_SEC_CODE
#include "MemMap.h"
FUNC(void, NM_CODE) Nm_CheckShutdown(
  VAR(uint8, NM_APPL_DATA) chnlStartIdx,
  VAR(uint8, NM_APPL_DATA) clusterIndex,
  VAR(uint8, NM_APPL_DATA) clusterSize)
{
  #if (NM_COORDINATOR_SYNC_SUPPORT == STD_ON)
  /* Variable to detect whether the Passive channel is in bus sleep mode. */
  boolean passiveChannelAwake;
  /* Variable to detect TopMost coordinator cluster */
  boolean isTopMost;

  /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
  #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
  isTopMost = Nm_PtrClusterInfo[clusterIndex].IsTopMost;
  #else
  isTopMost = Nm_ClusterInfo[clusterIndex].IsTopMost;
  #endif /* (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)  */

  /* Checking for Nested cluster. */
  /* polyspace +1 DEFECT:DEAD_CODE MISRA-C3:14.3 MISRA-C3:2.1 CWE:571,561,570 [Justified:Low] "Depend on configuraion" */
  if (FALSE == isTopMost)
  {
    passiveChannelAwake = Nm_PassiveChannelReleaseCheck(chnlStartIdx, clusterIndex, clusterSize);
  }
  /* Checking for TopMost and Non-Gateway Nm Cluster.
   * If the Passive channel is in Bus Sleep mode, It's not a part of the cluster anymore.
   * The checking Logic of the TopMost cluster shall be applied. */
  /* polyspace +1 MISRA-C3:14.3 CWE:571 [Not a defect:Low] "Controlling expressions shall  be variant in other configure" */
  if ((TRUE == isTopMost) || (E_NOT_OK == passiveChannelAwake))
  #endif /* (NM_COORDINATOR_SYNC_SUPPORT == STD_ON) */
  {
    Nm_ClusterShutdownCheck(chnlStartIdx, clusterIndex, clusterSize);
  }
} /* End of Nm_CheckShutdown() */
#define NM_STOP_SEC_CODE
#include "MemMap.h"
#endif /* (NM_COORDINATOR_SUPPORT_ENABLED == STD_ON) */

/*******************************************************************************
** Function Name        : Nm_DelayShutdown                                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This API is called to check if a network that is    **
**                        configured as synchronizing network for this        **
**                        coordination cluster invoked                        **
**                        Nm_SynchronizationPoint().                          **
**                                                                            **
** Sync/Async           : None                                                **
**                                                                            **
** Re-entrancy          : NA                                                  **
**                                                                            **
** Input Parameters     : startIdx   : The starting index to the channel array**
**                        clusterIdx : Cluster Index in Cluster Array         **
**                        clusterSize: Number of channels belong to cluster   **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s) :  Nm_ChannelArray,              **
**                        Nm_ChannelConfig, Nm_SyncPointIndFlag,              **
**                        Nm_NetworkStatusFlag, Nm_ClusterStatusFlag,         **
**                        Function(s) Invoked : None                          **
*******************************************************************************/
/* @Trace: SRS_Nm_00044 */
#if (NM_COORDINATOR_SUPPORT_ENABLED == STD_ON)
#define NM_START_SEC_CODE
#include "MemMap.h"
FUNC(void, NM_CODE) Nm_DelayShutdown(
  VAR(uint8, NM_APPL_DATA) startIdx,
  VAR(uint8, NM_APPL_DATA) clusterIdx,
  VAR(uint8, NM_APPL_DATA) clusterSize)
{
  NM_UNUSED(clusterSize);
  /* For storing the index of first channel in the cluster */
  uint8 startChannelIdx;

  /* Get the index of the first channel in the cluster */
  /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
  #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
  /* polyspace +1 RTE:IDP [Not a defect:Low] "This pointer will not outside since checked manually. It has no impact." */
  startChannelIdx = Nm_PtrChannelArray[startIdx]; 
  #else
  startChannelIdx = Nm_ChannelArray[startIdx];
  #endif  /* (NM_VARIANT_POSTBUID_SUPPORT == STD_ON) */

  /*
   * Check if the Sync Point Indication has been occurred
   */
  /* Enter Data Protection */
  Nm_EnterExclusiveArea(startChannelIdx);
  if (FALSE == Nm_SyncPointIndFlag[clusterIdx])
  {
    /* @Trace: Nm_SUD_API_196 */
    /*
     * Reset flag of waiting synchronizing point to true for when the
     * coordinated shutdown is evaluated again
     */
    Nm_SyncPointIndFlag[clusterIdx] = TRUE;
    /* Set the Cluster Status to initiate the shutdown */
    Nm_ClusterStatusFlag[clusterIdx] = NM_CLUSTER_SHUTDOWN_READY;
  }
  /* Exit Data Protection */
  Nm_ExitExclusiveArea(startChannelIdx);

} /* End of Nm_DelayShutdown() */
#define NM_STOP_SEC_CODE
#include "MemMap.h"
#endif /* (NM_COORDINATOR_SUPPORT_ENABLED == STD_ON) */

/*******************************************************************************
** Function Name        : Nm_StartShutdown                                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This API is called to initiate the coordination     **
**                        shutdown such as initiate the shutdown delay timer  **
**                        and set the NMCoordinatorSleepReady bit to SET (1). **
**                                                                            **
** Sync/Async           : None                                                **
**                                                                            **
** Re-entrancy          : NA                                                  **
**                                                                            **
** Input Parameters     : startIdx   : The starting index to the channel array**
**                        clusterIdx : Cluster Index in Cluster Array         **
**                        clusterSize: Number of channels belong to cluster   **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s) :  Nm_ChannelArray,              **
**                        Nm_ChannelConfig, Nm_ShutdownTimer,                 **
**                        Nm_ClusterStatusFlag, Nm_SchMEnterFunc,             **
**                        Nm_SchMExitFunc                                     **
**                        Function(s) Invoked : <BusNm>_SetSleepReadyBit      **
*******************************************************************************/
/* @Trace: SRS_Nm_00149 SRS_Nm_02516 SRS_Nm_02535 SWS_Nm_00261 */
#if (NM_COORDINATOR_SUPPORT_ENABLED == STD_ON)
#define NM_START_SEC_CODE
#include "MemMap.h"
FUNC(void, NM_CODE) Nm_StartShutdown(
  VAR(uint8, NM_APPL_DATA) startIdx,
  VAR(uint8, NM_APPL_DATA) clusterIdx,
  VAR(uint8, NM_APPL_DATA) clusterSize)
{
  /* For storing the index to the channel config structure */
  uint8 networkIdx;
  /* Counter variable for all networks in a cluster */
  uint8 channelCount;
  #if (NM_COORDINATOR_SYNC_SUPPORT == STD_ON)
  /* For storing the channel Id in the channel config structure */
  NetworkHandleType chnlId;
  #endif
  /* For storing the index of first channel in the cluster */
  uint8 startChannelIdx;

  /* Set to initial value */
  channelCount = (uint8)NM_ZERO;
  /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
  #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
  /* Get the index of the first channel in the cluster */
  /* polyspace +1 RTE:IDP [Not a defect:Low] "This pointer will not outside since checked manually. It has no impact." */
  startChannelIdx = Nm_PtrChannelArray[startIdx]; 

  /* Loop for all networks belongs to cluster */
  while (channelCount < clusterSize)
  {
    /* Get the next channel in the cluster */
    /* @Trace: Nm_SUD_API_197 */
    networkIdx = Nm_PtrChannelArray[startIdx + channelCount];

    #if (NM_COORDINATOR_SYNC_SUPPORT == STD_ON)
    /*
     * Check if the channel is actively coordinated channel and
     * NmBusType is not set to NM_BUSNM_LOCALNM
     */
    /* polyspace +1 RTE:IDP [Not a defect:Low] "This pointer will not outside since checked manually. It has no impact." */
    if ((TRUE == Nm_PtrChannelConfig[networkIdx].ActiveCoordinator) && 
        (NM_BUSNM_LOCALNM != Nm_PtrChannelConfig[networkIdx].BusType))
    {
      /* @Trace: Nm_SUD_API_199 */
      /* Get the Channel Id */
      chnlId = Nm_PtrChannelConfig[networkIdx].ChannelId;
      /* Set the NM Coordinator Sleep Ready bit to SET (1) */
      (void)Nm_PtrChannelConfig[networkIdx].SetSleepReadyBitFuncPtr( /* polyspace RTE:COR [Not a defect:Low] "This function pointer will be generated by the Generator and checked manually. It has no impact." */
                                                  chnlId, NM_SLEEP_BIT_SET);
    }
    #endif
    /* Set the shutdown delay timers for Awake and Active coordinator channels */
    /* @Trace: Nm_SUD_API_200 */
    #if (NM_COORDINATOR_SYNC_SUPPORT == STD_ON)
    if ((Nm_NetworkStatusFlag[networkIdx] != (uint32)(NM_SLEEP_INDICATED)) &&
       (FALSE != Nm_PtrChannelConfig[networkIdx].ActiveCoordinator))
    #else
    if (Nm_NetworkStatusFlag[networkIdx] != (uint32)(NM_SLEEP_INDICATED))
    #endif
    {
      Nm_ShutdownTimer[networkIdx] = \
                                    Nm_PtrChannelConfig[networkIdx].DelayTimerTick;
    }
    /* Increase channelCounter for next channel */
    channelCount++;
  }

  /* Enter Data Protection */
  Nm_EnterExclusiveArea(startChannelIdx);
  /* Set the Cluster Status to start the coordinated shutdown */
  Nm_ClusterStatusFlag[clusterIdx] = NM_CLUSTER_SHUTDOWN_STARTED;
  /* Exit Data Protection */
  Nm_ExitExclusiveArea(startChannelIdx);

  #else /* else of #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON) */
  startChannelIdx = Nm_ChannelArray[startIdx];

  /* Loop for all networks belongs to cluster */
  while (channelCount < clusterSize)
  {
    /* Get the next channel in the cluster */
    /* @Trace: Nm_SUD_API_197 */
    networkIdx = Nm_ChannelArray[startIdx + channelCount];

    #if (NM_COORDINATOR_SYNC_SUPPORT == STD_ON)
    /*
     * Check if the channel is actively coordinated channel and
     * NmBusType is not set to NM_BUSNM_LOCALNM
     */

    if ((TRUE == Nm_ChannelConfig[networkIdx].ActiveCoordinator) &&
        (NM_BUSNM_LOCALNM != Nm_ChannelConfig[networkIdx].BusType))
    {
      /* @Trace: Nm_SUD_API_199 */
      /* Get the Channel Id */
      chnlId = Nm_ChannelConfig[networkIdx].ChannelId;
      /* Set the NM Coordinator Sleep Ready bit to SET (1) */
      (void)Nm_ChannelConfig[networkIdx].SetSleepReadyBitFuncPtr(
                                                  chnlId, NM_SLEEP_BIT_SET);
    }
    #endif
    /* Set the shutdown delay timers for Awake and Active coordinator channels */
    /* @Trace: Nm_SUD_API_200 */
    #if (NM_COORDINATOR_SYNC_SUPPORT == STD_ON)
    if ((Nm_NetworkStatusFlag[networkIdx] != (uint32)(NM_SLEEP_INDICATED)) &&
       (FALSE != Nm_ChannelConfig[networkIdx].ActiveCoordinator))
    #else
    if (Nm_NetworkStatusFlag[networkIdx] != (uint32)(NM_SLEEP_INDICATED))
    #endif
    {
      Nm_ShutdownTimer[networkIdx] = \
                                    Nm_ChannelConfig[networkIdx].DelayTimerTick;
    }
    /* Increase channelCounter for next channel */
    channelCount++;
  }

  /* @Trace: Nm_SUD_API_201 */
  /* Enter Data Protection */
  Nm_EnterExclusiveArea(startChannelIdx);
  /* Set the Cluster Status to start the coordinated shutdown */
  Nm_ClusterStatusFlag[clusterIdx] = NM_CLUSTER_SHUTDOWN_STARTED;
  /* Exit Data Protection */
  Nm_ExitExclusiveArea(startChannelIdx);
  #endif
} /* End of Nm_StartShutdown() */
#define NM_STOP_SEC_CODE
#include "MemMap.h"
#endif /* (NM_COORDINATOR_SUPPORT_ENABLED == STD_ON) */

/*******************************************************************************
** Function Name        : Nm_PerformShutdown                                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This API is called to perform the coordinated       **
**                        shutdown. In case, Nm receives E_NOT_OK on a        **
**                        <BusNm>_NetworkRelease, the shutdown shall be       **
**                        immediately aborted.                                **
**                                                                            **
** Sync/Async           : None                                                **
**                                                                            **
** Re-entrancy          : NA                                                  **
**                                                                            **
** Input Parameters     : startIdx   : The starting index to the channel array**
**                        clusterIdx : Cluster Index in Cluster Array         **
**                        clusterSize: Number of channels belong to cluster   **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s) :  Nm_ChannelArray,              **
**                        Nm_ChannelConfig, Nm_ShutdownTimer,                 **
**                        Nm_ClusterStatusFlag, Nm_NetworkStatusFlag,         **
**                        Nm_NetworkModeFlag,                                 **
**                        Nm_SchMEnterFunc, Nm_SchMExitFunc                   **
**                        Function(s) Invoked : <BusNm>_NetworkRelease,       **
**                        <BusNm>_RequestBusSynchronization,                  **
**                        ComM_Nm_BusSleepMode                                **
*******************************************************************************/
/* @Trace: SRS_Nm_02516 SRS_Nm_02537 */
#if (NM_COORDINATOR_SUPPORT_ENABLED == STD_ON)
#define NM_START_SEC_CODE
#include "MemMap.h"
FUNC(void, NM_CODE) Nm_PerformShutdown(
  VAR(uint8, NM_APPL_DATA) startIdx,
  VAR(uint8, NM_APPL_DATA) clusterIdx,
  VAR(uint8, NM_APPL_DATA) clusterSize)
{
  /* For storing the index to the channel config structure */
  uint8 networkIdx;
  /* For storing the channel Id in the channel config structure */
  NetworkHandleType chnlId;
  /* channelCounter variable for all networks in a cluster */
  uint8 channelCount;
  /* For storing return value of <BusNm>_NetworkRelease() */
  Std_ReturnType returnVal;

  channelCount = (uint8)NM_ZERO;
  /* Loop for all networks belongs to cluster */
  while (channelCount < clusterSize)
  {
    /* Get the next channel in the cluster */
    /* @Trace: Nm_SUD_API_202 */
    /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
    #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
    networkIdx = Nm_PtrChannelArray[startIdx + channelCount];
    #else
    networkIdx = Nm_ChannelArray[startIdx + channelCount];
    #endif  /* (NM_VARIANT_POSTBUID_SUPPORT == STD_ON) */

    /* Checking if this Network has been ready to sleep */
    if ((uint32)NM_COMM_RELEASE_BUSNM_RSI == Nm_NetworkStatusFlag[networkIdx]) /* polyspace RTE:OBAI [Not a defect:Low] "This networkIdx is manually checked and has no impact." */
    {
      /* Check if the Shutdown Delay Time is expired */
      if ((uint32)NM_ZERO == Nm_ShutdownTimer[networkIdx])
      {
        /* Get channel Id */
        /* @Trace: Nm_SUD_API_204 */
        /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
        #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
        /* polyspace +1 RTE:IDP [Not a defect:Low] "This pointer will not outside since checked manually. It has no impact." */
        chnlId = Nm_PtrChannelConfig[networkIdx].ChannelId; 
        #else
        chnlId = Nm_ChannelConfig[networkIdx].ChannelId;
        #endif  /* (NM_VARIANT_POSTBUID_SUPPORT == STD_ON) */

        /* Check if the NmBusType is not configured to NM_BUSNM_LOCALNM */
        /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
        #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
        if (NM_BUSNM_LOCALNM != Nm_PtrChannelConfig[networkIdx].BusType)
        #else
        if (NM_BUSNM_LOCALNM != Nm_ChannelConfig[networkIdx].BusType)
        #endif  /* (NM_VARIANT_POSTBUID_SUPPORT == STD_ON) */
        {
          /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
          #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
          #if (NM_BUS_SYNCHRONIZATION_ENABLED == STD_ON)
          /* Call <BusNm>_RequestBusSynchronization() */
          (void)Nm_PtrChannelConfig[networkIdx].RequestBusSyncFuncPtr(chnlId); /* polyspace RTE:COR [Not a defect:Low] "This function pointer will be generated by the Generator and checked manually. It has no impact." */
          #endif  /* (NM_BUS_SYNCHRONIZATION_ENABLED == STD_ON) */

          /* Call <BusNm>_NetworkRelease() */
          returnVal = \
                Nm_PtrChannelConfig[networkIdx].NetworkReleaseFuncPtr(chnlId); /* polyspace RTE:COR [Not a defect:Low] "This function pointer will be generated by the Generator and checked manually. It has no impact." */
          #else
          #if (NM_BUS_SYNCHRONIZATION_ENABLED == STD_ON)
          /* Call <BusNm>_RequestBusSynchronization() */
          /* @Trace: Nm_SUD_API_205 */
          (void)Nm_ChannelConfig[networkIdx].RequestBusSyncFuncPtr(chnlId);
          #endif  /* (NM_BUS_SYNCHRONIZATION_ENABLED == STD_ON) */

          /* Call <BusNm>_NetworkRelease() */
          /* @Trace: Nm_SUD_API_206 */
          returnVal = \
                Nm_ChannelConfig[networkIdx].NetworkReleaseFuncPtr(chnlId);
          #endif  /* (NM_VARIANT_POSTBUID_SUPPORT == STD_ON) */

          /* Check if releasing bus is failed */
          if (E_NOT_OK == returnVal)
          {
            /* @Trace: Nm_SUD_API_208 */
            Nm_AbortShutdown(startIdx, clusterIdx, clusterSize, NM_INVALID_IDX);

            /* Set channelCounter for breaking while-loop */
            channelCount = clusterSize - 1;
          }
          else
          {
            /* Enter Data Protection */
            Nm_EnterExclusiveArea(networkIdx);
            /* Change the Network Status as BusNm has been released by Nm */
            Nm_NetworkStatusFlag[networkIdx] |= (uint32)(NM_BUSNM_RELEASE);
            /* Exit Data Protection */
            Nm_ExitExclusiveArea(networkIdx);
          }
        }
        else
        {
          /* @Trace: Nm_SUD_API_209 */
          /* Inform to ComM by calling ComM_Nm_BusSleepMode() */
          ComM_Nm_BusSleepMode(chnlId);
          /* Enter Data Protection */
          Nm_EnterExclusiveArea(networkIdx);
          /*
           * Set the Network Status to indicate the LocalNm has been entered
           * "bus-sleep mode"
           */
          Nm_NetworkStatusFlag[networkIdx] = (uint32)NM_SLEEP_INDICATED;
          /* Set Network Mode flag to NM_MODE_BUS_SLEEP */
          Nm_NetworkModeFlag[networkIdx] = NM_MODE_BUS_SLEEP;
          /* Exit Data Protection */
          Nm_ExitExclusiveArea(networkIdx);

          /* Check whether all Local networks in the cluster have sleep indications to set the cluster to NM_CLUSTER_SLEEP. */
          (void)Nm_CheckClusterSleepInd(startIdx, clusterIdx, clusterSize);
        }
      }
      else
      {
        /* Descrease Shutdown Delay Timer */
        /* @Trace: Nm_SUD_API_203 */
        Nm_ShutdownTimer[networkIdx]--;
      }
    }
    /* Increase channelCounter to the next channel */
    channelCount++;
  }
} /* End of Nm_PerformShutdown() */
#define NM_STOP_SEC_CODE
#include "MemMap.h"
#endif /* (NM_COORDINATOR_SUPPORT_ENABLED == STD_ON) */

/*******************************************************************************
** Function Name        : Nm_AbortShutdown                                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This API is called to keep all the networks in a    **
**                        particular cluster requested.                       **
**                                                                            **
** Sync/Async           : None                                                **
**                                                                            **
** Re-entrancy          : NA                                                  **
**                                                                            **
** Input Parameters     : startIdx   : The starting index to the channel array**
**                        clusterIdx : Cluster Index in Cluster Array         **
**                        clusterSize: Number of channels belong to cluster   **
**                        exceptionNetworkIdx: Channel excluded from wake-up  **
**                        handling.                                           **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s) :  Nm_ChannelArray,              **
**                        Nm_ChannelConfig, Nm_ShutdownTimer,                 **
**                        Nm_NetworkStatusFlag, Nm_ClusterStatusFlag,         **
**                        Nm_SchMEnterFunc, Nm_SchMExitFunc                   **
**                        Function(s) Invoked : <BusNm>_SetSleepReadyBit,     **
**                        ComM_Nm_NetworkMode, ComM_Nm_RestartIndication,     **
**                        <BusNm>_NetworkRequest                              **
*******************************************************************************/
/* @Trace: SRS_Nm_02516 SRS_Nm_02535 SRS_Nm_02537 */
#if (NM_COORDINATOR_SUPPORT_ENABLED == STD_ON)
#define NM_START_SEC_CODE
#include "MemMap.h"
/* polyspace-begin CODE-METRIC:CALLING [Justified:Low] "High frequence use" */
FUNC(void, NM_CODE) Nm_AbortShutdown(
  VAR(uint8, NM_APPL_DATA) startIdx,
  VAR(uint8, NM_APPL_DATA) clusterIdx,
  VAR(uint8, NM_APPL_DATA) clusterSize,
  VAR(uint8, NM_APPL_DATA) exceptionNetworkIdx)
{
  /* For storing the index to the channel config structure */
  uint8 networkIdx;
  /* For storing the channel Id in the channel config structure */
  NetworkHandleType chnlId;
  /* Counter variable for all networks in a cluster */
  uint8 channelCount;
  /* For storing the index of first channel in the cluster */
  uint8 startChannelIdx;
  /* Variable to access the  network state */
  Nm_StateType LenState;
  /* Variable to access the network mode */
  Nm_ModeType LenMode;
  /* This flag will be set whenever <BusNm>_NetworkRequest return fails
   * to perform a sleep indication checking. */
  boolean BusNmReqFailedflag;

  /* Set default value as NM_FALSE */
  BusNmReqFailedflag = FALSE;
  /* Get the index of the first channel in the cluster */
  /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
  #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
  /* polyspace +1 RTE:IDP [Not a defect:Low] "This pointer will not outside since checked manually. It has no impact." */
  startChannelIdx = Nm_PtrChannelArray[startIdx]; 
  #else
  startChannelIdx = Nm_ChannelArray[startIdx];
  #endif  /* (NM_VARIANT_POSTBUID_SUPPORT == STD_ON) */

  /* Loop for all networks belong to same cluster */
  for (channelCount = (uint8)NM_ZERO; channelCount < clusterSize; channelCount++)
  {
    /* @Trace: Nm_SUD_API_213 */
    /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */    
    #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
    /* Get the next channel in the cluster */
    networkIdx = Nm_PtrChannelArray[startIdx + channelCount];
    /* Get the Channel Id */
    /* polyspace +1 RTE:IDP [Not a defect:Low] "This pointer will not outside since checked manually. It has no impact." */
    chnlId = Nm_PtrChannelConfig[networkIdx].ChannelId; 
    #else
    /* Get the next channel in the cluster */
    networkIdx = Nm_ChannelArray[startIdx + channelCount];
    /* Get the Channel Id */
    chnlId = Nm_ChannelConfig[networkIdx].ChannelId;
    #endif  /* (NM_VARIANT_POSTBUID_SUPPORT == STD_ON) */
    
    #if (NM_COORDINATOR_SYNC_SUPPORT == STD_ON)
    /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
    #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
    /*
     * Check if the channel is actively coordinated channel and
     * NmBusType is not set to NM_BUSNM_LOCALNM
     */
    /* @Trace: Nm_SUD_API_214 */
    if ((TRUE == Nm_PtrChannelConfig[networkIdx].ActiveCoordinator) &&
        (NM_BUSNM_LOCALNM != Nm_PtrChannelConfig[networkIdx].BusType))
    {
      /* Set the NM Coordinator Sleep Ready bit to RESET (0) */
      (void)Nm_PtrChannelConfig[networkIdx].SetSleepReadyBitFuncPtr( /* polyspace RTE:COR [Not a defect:Low] "This function pointer will be generated by the Generator and checked manually. It has no impact." */
                                                chnlId, NM_SLEEP_BIT_RESET);
    }
    #else
    /*
     * Check if the channel is actively coordinated channel and
     * NmBusType is not set to NM_BUSNM_LOCALNM
     */
    if ((TRUE == Nm_ChannelConfig[networkIdx].ActiveCoordinator) &&
        (NM_BUSNM_LOCALNM != Nm_ChannelConfig[networkIdx].BusType))
    {
      /* Set the NM Coordinator Sleep Ready bit to RESET (0) */
      (void)Nm_ChannelConfig[networkIdx].SetSleepReadyBitFuncPtr(
                                                chnlId, NM_SLEEP_BIT_RESET);
    }
    #endif  /* (NM_VARIANT_POSTBUID_SUPPORT == STD_ON) */
    #endif /* (NM_COORDINATOR_SYNC_SUPPORT == STD_ON) */

    /* Reset the shutdown delay timers to zero */
    /* @Trace: Nm_SUD_API_215 */
    Nm_ShutdownTimer[networkIdx] = (uint32)NM_ZERO; /* polyspace RTE:OBAI [Not a defect:Low] "This networkIdx is manually checked and has no impact." */

    /* Wake-up handling for each Bus in the cluster. */
    if (E_NOT_OK == Nm_WakeupBus(networkIdx, chnlId, exceptionNetworkIdx))
    {
      BusNmReqFailedflag = TRUE;
    }
    /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
    #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
    if ((NM_BUSNM_LOCALNM != Nm_PtrChannelConfig[networkIdx].BusType) &&
       (NM_BUSNM_GENERICNM != Nm_PtrChannelConfig[networkIdx].BusType))
    #else
    if ((NM_BUSNM_LOCALNM != Nm_ChannelConfig[networkIdx].BusType) &&
       (NM_BUSNM_GENERICNM != Nm_ChannelConfig[networkIdx].BusType))
    #endif
    {
      /* @Trace: Nm_SUD_API_219 */
       /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
      #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
      /* polyspace-begin RTE:COR [Not a defect:Low] "This function pointer SchMFuncPtr will be generated by the Generator and checked manually. It has no impact." */
      /* Get BusNm state*/
      (void)Nm_PtrChannelConfig[networkIdx].GetStateFuncPtr(chnlId, &LenState, &LenMode);
      #else
      /* Get BusNm state*/
      (void)Nm_ChannelConfig[networkIdx].GetStateFuncPtr(chnlId, &LenState, &LenMode);
      #endif  /* (NM_VARIANT_POSTBUID_SUPPORT == STD_ON) */

      /* Enter Data Protection */
      Nm_EnterExclusiveArea(networkIdx);
      /* The remote Sleep Indication status bit isn't reset if CanNm or UdpNm are in a Normal Operation state
       * because them won't indicate "Nm_RemoteSleepIndication" again. */
      if (NM_STATE_NORMAL_OPERATION != LenState)
      {
        Nm_NetworkStatusFlag[networkIdx] &= ~((uint32)NM_BUSNM_RSI);
      }
      /* Exit Data Protection */
      Nm_ExitExclusiveArea(networkIdx);
    }
  }
  /* Nm only needs the current <BusNm> state to avoid resetting the remote sleep indication in the Normal Operation State. */
  (void)NM_UNUSED(LenMode);
  /* Check whether all networks in the cluster have sleep indications. */

  /* Enter Data Protection */
  Nm_EnterExclusiveArea(startChannelIdx);
  if (TRUE == BusNmReqFailedflag)
  {
    /* @Trace: Nm_SUD_API_222 */
    /* Change the cluster state to indicate that the cluster is now awake */
    if (E_OK != Nm_CheckClusterSleepInd(startIdx, clusterIdx, clusterSize))
    {
      Nm_ClusterStatusFlag[clusterIdx] = NM_CLUSTER_AWAKE;
    }
  }
  else
  {
    Nm_ClusterStatusFlag[clusterIdx] = NM_CLUSTER_AWAKE;
  }
  /* Exit Data Protection */
  Nm_ExitExclusiveArea(startChannelIdx);
} /* End of Nm_AbortShutdown() */
/* polyspace-end CODE-METRIC:CALLING [Justified:Low] "High frequence use" */
#define NM_STOP_SEC_CODE
#include "MemMap.h"
#endif /* (NM_COORDINATOR_SUPPORT_ENABLED == STD_ON) */

/*******************************************************************************
** Function Name        : Nm_SetRequest                                       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : In case a network is part of a coordinated cluster, **
**                        this API is called to forward a call of             **
**                        <BusNm>_NetworkRequest to the lower layer if        **
**                        BusNmType is not set to NM_BUSNM_LOCALNM to keep    **
**                        netowrk as requested. If the shutdown is aborted,   **
**                        the entire cluster will be kept requested.          **
**                                                                            **
** Sync/Async           : None                                                **
**                                                                            **
** Re-entrancy          : NA                                                  **
**                                                                            **
** Input Parameters     : networkHandle : Identification of the NM-channel    **
**                        networkIdx : Index in configuration channels array  **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s) :  Nm_ComMRequestFlag,           **
**                        Nm_ChannelConfig, Nm_NetworkStatusFlag,             **
**                        Nm_ClusterStatusFlag, Nm_NetworkModeFlag,           **
**                        Nm_SchMEnterFunc, Nm_SchMExitFunc                   **
**                                                                            **
**                        Function(s) Invoked : <BusNm>_NetworkRequest,       **
**                        ComM_Nm_NetworkMode                                 **
**                                                                            **
*******************************************************************************/
/* @Trace: SRS_Nm_02536 SRS_Nm_02537 SRS_Nm_AR_00002 */
#if (NM_COORDINATOR_SUPPORT_ENABLED == STD_ON)
#define NM_START_SEC_CODE
#include "MemMap.h"
FUNC(Std_ReturnType, NM_CODE) Nm_SetRequest(
  VAR(NetworkHandleType, NM_APPL_DATA) networkHandle,
  VAR(uint8, NM_APPL_DATA) networkIdx)
{
  /* For storing the starting index to the channel array */
  uint8 startIdx;
  /* For storing the index to the Cluster List structure */
  uint8 clusterIdx;
  /* For storing the number of channels belong to same cluster */
  uint8 clusterSize;
  /* For storing return value */
  Std_ReturnType returnVal;
  /* For storing the index of first channel in the cluster */
  uint8 startChannelIdx;
  /* Set return value to E_OK */
  returnVal = E_OK;
  /* This flag will be set whenever <BusNm>_NetworkRequest return fails
   * to perform a sleep indication checking. */
  boolean BusNmReqFailedflag;
  /* Set default value as NM_FALSE */
  BusNmReqFailedflag = FALSE;
  /* Get the index to the array Nm_ClusterInfo */
  /* @Trace: Nm_SUD_API_177 */
   /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
  #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
  /* Get the cluster index */
  clusterIdx = Nm_PtrChannelConfig[networkIdx].ClusterListIndex;
  #else
  /* Get the cluster index */
  clusterIdx = Nm_ChannelConfig[networkIdx].ClusterListIndex;
  #endif  /* (NM_VARIANT_POSTBUID_SUPPORT == STD_ON) */

  if (NM_NO_OF_CLUSTERS > clusterIdx)
  {
    /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
    #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
    /* Get a start mapping index to the array Nm_ChannelArray */
    startIdx = Nm_PtrClusterInfo[clusterIdx].ChnlStartIndex;
    /* Get the cluster size */
    clusterSize = Nm_PtrClusterInfo[clusterIdx].Size;
    /* Get the index of the first channel in the cluster */
    startChannelIdx = Nm_PtrChannelArray[startIdx];
    #else
    /* Get a start mapping index to the array Nm_ChannelArray */
    startIdx = Nm_ClusterInfo[clusterIdx].ChnlStartIndex;
    /* Get the cluster size */
    clusterSize = Nm_ClusterInfo[clusterIdx].Size;
    /* Get the index of the first channel in the cluster */
    startChannelIdx = Nm_ChannelArray[startIdx];
    #endif  /* (NM_VARIANT_POSTBUID_SUPPORT == STD_ON) */

    /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
    #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
    /* Check if the NmBusType is not configured to NM_BUSNM_LOCALNM */
    if (NM_BUSNM_LOCALNM != Nm_PtrChannelConfig[networkIdx].BusType)
    {
      /* Forward a call of <BusNm>_NetworkRequest() */
      returnVal = \
                 Nm_PtrChannelConfig[networkIdx].NetworkRequestFuncPtr(networkHandle); /* polyspace RTE:COR [Not a defect:Low] "This function pointer will be generated by the Generator and checked manually. It has no impact." */
    #else
    /* Check if the NmBusType is not configured to NM_BUSNM_LOCALNM */
    if (NM_BUSNM_LOCALNM != Nm_ChannelConfig[networkIdx].BusType)
    {
      /* Forward a call of <BusNm>_NetworkRequest() */
      returnVal = \
               Nm_ChannelConfig[networkIdx].NetworkRequestFuncPtr(networkHandle); /* polyspace RTE:COR [Not a defect:Low] "This function pointer will be generated by Tool Generator and checked manually and has  no impact." */
      #endif  /* (NM_VARIANT_POSTBUID_SUPPORT == STD_ON) */

      /* Enter Data Protection */
      Nm_EnterExclusiveArea(networkIdx);
      if (E_OK == returnVal)
      {
        if (Nm_NetworkStatusFlag[networkIdx] == (uint32)NM_SLEEP_INDICATED)
        {
          Nm_NetworkStatusFlag[networkIdx] = (uint32)NM_NO_RELEASE;
        }
        else
        {
          Nm_NetworkStatusFlag[networkIdx] &= ~((uint32)NM_COMM_BUSNM_RELEASE);
        }
      }/* @ if (E_OK == returnVal) */
      else
      {
        Nm_NetworkStatusFlag[networkIdx] = (uint32)NM_SLEEP_INDICATED;
        BusNmReqFailedflag = TRUE;
      }
      /* Exit Data Protection */
      Nm_ExitExclusiveArea(networkIdx);
    }
    else
    {
      /* Enter Data Protection */
      Nm_EnterExclusiveArea(networkIdx);
      /* Set Network Mode flag to NM_NO_RELEASE */
      Nm_NetworkStatusFlag[networkIdx] = ((uint32)NM_NO_RELEASE);
      /* Set Network Mode flag to NM_MODE_NETWORK */
      Nm_NetworkModeFlag[networkIdx] = NM_MODE_NETWORK;
      /* Exit Data Protection */
      Nm_ExitExclusiveArea(networkIdx);

      /* Call ComM_Nm_NetworkMode() */
      ComM_Nm_NetworkMode(networkHandle);
    }

    /* Check if Cluster Status is sleep */
    if ((E_OK == returnVal) &&
        (NM_CLUSTER_SLEEP == Nm_ClusterStatusFlag[clusterIdx]))
    {
      /* Enter Data Protection */
      Nm_EnterExclusiveArea(startChannelIdx);
      /* Set cluster status to Awake */
      Nm_ClusterStatusFlag[clusterIdx] = NM_CLUSTER_AWAKE;
      /* Exit Data Protection */
      Nm_ExitExclusiveArea(startChannelIdx);
    }
    /*
     * Check if Cluster Status is set to
     * appropriated flag of indicating shutdown
     */
    /* polyspace +2 MISRA-C3:D4.1 [Justified:Low] "This clusterIdx is manually checked and has no impact." */
    /* polyspace +1 MISRA-C3:18.1 [Justified:Low] "This clusterIdx is manually checked and has no impact." */
    if ((NM_CLUSTER_SYNC_POINT_DELAY == Nm_ClusterStatusFlag[clusterIdx]) ||
        (NM_CLUSTER_SHUTDOWN_READY == Nm_ClusterStatusFlag[clusterIdx]) ||
        (NM_CLUSTER_SHUTDOWN_STARTED == Nm_ClusterStatusFlag[clusterIdx]))
    {
      /* @Trace: Nm_SUD_API_178 */
      Nm_AbortShutdown(startIdx, clusterIdx, clusterSize, networkIdx);
    }
    #if (NM_COORDINATOR_SYNC_SUPPORT == STD_ON)
    else
    {
      /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
      #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
      if (FALSE == Nm_PtrClusterInfo[clusterIdx].IsTopMost)
      #else
      /* polyspace-begin RTE:UNR [Justified:Low] "Controlling expressions shall  be variant in other configure" */
      /* polyspace +3 MISRA-C3:14.3 [Not a defect:Low] "Controlling expressions shall  be variant in other configure" */
      /* polyspace +2 MISRA-C3:2.1 CWE:571,570,561 [Not a defect:Low] "The condition evaluates to different values depend on the diversity of configuration" */
      /* polyspace +1 DEFECT:DEAD_CODE [Not a defect:Low] "This condition be true with different configuration" */
      if (FALSE == Nm_ClusterInfo[clusterIdx].IsTopMost)
      #endif
      {
        Nm_NwRequestForPassiveChannel(startIdx, clusterSize);
      }
      /* polyspace-end RTE:UNR [Justified:Low] "Controlling expressions shall  be variant in other configure" */
    }
    #endif
    if (TRUE == BusNmReqFailedflag)
    {
      /* @Trace: Nm_SUD_API_182 */
      (void)Nm_CheckClusterSleepInd(startIdx, clusterIdx, clusterSize);
    }
  } /* (NM_NO_OF_CLUSTERS > clusterIdx) */
  return returnVal;
} /* End of Nm_SetRequest() */
#define NM_STOP_SEC_CODE
#include "MemMap.h"
#endif /* (NM_COORDINATOR_SUPPORT_ENABLED == STD_ON) */

#if (NM_COORDINATOR_SUPPORT_ENABLED == STD_ON)
/*******************************************************************************
** Function Name        : Nm_HandleAbnormalModeChange                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Sub function of that Check if                       **
**                        flag to indicate mode is changed                    **
**                                                                            **
** Sync/Async           : None                                                **
**                                                                            **
** Re-entrancy          : None                                                **
**                                                                            **
** Input Parameters     : clusterIdx : The starting index to the channel array**
**                        networkIdx : Cluster Index in network Array         **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : NM_COORDINATOR_SUPPORT_ENABLED == STD_ON            **
**                                                                            **
** Remarks              : Global Variable(s) :  Nm_PtrChannelConfig,          **
**                        Nm_ChannelConfig                                    **
**                        Nm_SyncPointIndFlag, Nm_NetworkStatusFlag           **
**                                                                            **
**                        Function(s) Invoked : NetworkReleaseFuncPtr,        **
*******************************************************************************/
/* @Trace: SRS_Nm_02516 SRS_Nm_02537 */
#define NM_START_SEC_CODE
#include "MemMap.h"
static FUNC(void, NM_CODE) Nm_HandleAbnormalModeChange(
	VAR(uint8, NM_APPL_DATA) clusterIdx,
  VAR(uint8, NM_APPL_DATA) networkIdx)
{
  /* For storing the channel Id in the channel config structure */
  NetworkHandleType chnlId;

  /* Check if this network is synchronizing */
  /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
  #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
  /* polyspace +2 RTE:UNR [Not a defect:Low] "Controlling expressions shall  be variant in other configure" */
  /* polyspace +1 RTE:IDP [Not a defect:Low] "This pointer will not outside since checked manually. It has no impact." */
  if (TRUE == Nm_PtrChannelConfig[networkIdx].SynchronizingNetwork) 
  #else
  /* polyspace-begin RTE:UNR [Justified:Low] "Controlling expressions shall  be variant in other configure" */
  if (TRUE == Nm_ChannelConfig[networkIdx].SynchronizingNetwork)
  #endif  /* (NM_VARIANT_POSTBUID_SUPPORT == STD_ON) */
  {
    /* Set Flag of waiting Synchronization Point to false */
    /* @Trace: Nm_SUD_API_185 */
    Nm_SyncPointIndFlag[clusterIdx] = FALSE;
  }
  /* polyspace-end RTE:UNR [Justified:Low] "Controlling expressions shall  be variant in other configure" */

  /* Enter Data Protection */
  Nm_EnterExclusiveArea(networkIdx);
  /* Check if the channel has indicated local ECU ready to sleep */
  if ((uint32)NM_COMM_RELEASE == Nm_NetworkStatusFlag[networkIdx])
  {
    /* Set flag to indicate that local ECU and bus are ready to sleep */
    /* @Trace: Nm_SUD_API_186 */
    Nm_NetworkStatusFlag[networkIdx] = (uint32)NM_COMM_RELEASE_BUSNM_RSI;
  }
  /* else if channel has not indicated local ECU ready to sleep yet */
  else if ((uint32)NM_NO_RELEASE == Nm_NetworkStatusFlag[networkIdx])
  {
    /* Set flag to indicate that the bus ready to sleep */
    /* @Trace: Nm_SUD_API_187 */
    Nm_NetworkStatusFlag[networkIdx] = (uint32)NM_BUSNM_RSI;
  }
  else
  {
    /* No action */
    NM_UNUSED(networkIdx);
  }
  /* Exit Data Protection */
  Nm_ExitExclusiveArea(networkIdx);
  /* Get Channel ID belongs to cluster */
  /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
  #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
  /* Exit Data Protection */
  chnlId = Nm_PtrChannelConfig[networkIdx].ChannelId;
  if (Nm_PtrChannelConfig[networkIdx].BusType != NM_BUSNM_LOCALNM)
  {
     /* Call <BusNm>_NetworkRelease for this network */
     (void)Nm_PtrChannelConfig[networkIdx].NetworkReleaseFuncPtr(chnlId); /* polyspace RTE:COR [Not a defect:Low] "This function pointer will be generated by the Generator and checked manually. It has no impact." */
  }
  #else
  /* @Trace: Nm_SUD_API_188 */
  chnlId = Nm_ChannelConfig[networkIdx].ChannelId;
  /* Call <BusNm>_NetworkRelease for this network */
  if (Nm_ChannelConfig[networkIdx].BusType != NM_BUSNM_LOCALNM)
  {
     /* Call <BusNm>_NetworkRelease for this network */
     (void)Nm_ChannelConfig[networkIdx].NetworkReleaseFuncPtr(chnlId); /* polyspace RTE:COR [Not a defect:Low] "This function pointer will be generated by the Generator and checked manually. It has no impact." */
  }
  #endif  /* (NM_VARIANT_POSTBUID_SUPPORT == STD_ON) */
}
#define NM_STOP_SEC_CODE
#include "MemMap.h"
#endif /* (NM_COORDINATOR_SUPPORT_ENABLED == STD_ON) */

#if (NM_COORDINATOR_SUPPORT_ENABLED == STD_ON)
/*******************************************************************************
** Function Name        : Nm_CheckClusterSleepInd                             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Whenever BusNm indicates Nm_BusSleepMode() and Nm   **
**                        requests <BusNm>NetworkRequest,                     **
**                        <BusNm>NetworkRelease fails (Return E_NOT_OK).      **
**                        This function will be invoked to check whether all  **
**                        networks in the cluster are not considered Awake.   **
**                                                                            **
** Sync/Async           : None                                                **
**                                                                            **
** Re-entrancy          : NA                                                  **
**                                                                            **
** Input Parameters     : startIdx   : The starting index to the channel array**
**                        clusterIdx : Cluster Index in Cluster Array         **
**                        clusterSize: Number of channels belong to cluster   **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s) :  Nm_NetworkStatusFlag,         **
**                        Nm_ClusterStatusFlag,                               **
**                        Nm_SchMEnterFunc, Nm_SchMExitFunc                   **
**                                                                            **
**                        Function(s) Invoked : NA                            **
**                                                                            **
*******************************************************************************/
#define NM_START_SEC_CODE
#include "MemMap.h"
FUNC(Std_ReturnType, NM_CODE) Nm_CheckClusterSleepInd(
    VAR(uint8, NM_APPL_DATA) startIdx,
    VAR(uint8, NM_APPL_DATA) clusterIdx,
    VAR(uint8, NM_APPL_DATA) clusterSize)
{
  /* Counter variable for all networks in a cluster */
  uint8 channelCount;
  /* For channelCounting the networks in cluster have indicated sleep */
  uint8 sleepCnt;
  /* For storing return value */
  Std_ReturnType returnVal;
  /* For storing the index to the channel config structure */
  uint8 networkIdx;
  
  /* Set the default return value to E_NOT_OK. */
  returnVal = E_NOT_OK;
  /* Set the default as no channel in the cluster in Bus Sleep Mode. */
  sleepCnt = NM_ZERO;

  for (channelCount = startIdx; channelCount < (startIdx + clusterSize) ; channelCount++)
  {
    /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
    #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
    networkIdx = Nm_PtrChannelArray[channelCount];
    if ((uint32)NM_SLEEP_INDICATED == Nm_NetworkStatusFlag[networkIdx])
    #else
    networkIdx = Nm_ChannelArray[channelCount];
    if ((uint32)NM_SLEEP_INDICATED == Nm_NetworkStatusFlag[networkIdx])
    #endif
    {
      /* Increase the channelCounter when network has indicated sleep */
      sleepCnt++;
    }
  }
  if (sleepCnt == clusterSize)
  {
    /* Enter Data Protection */
    Nm_EnterExclusiveArea(startIdx);
    /* Set the Cluster Status to indicate the shutdown has been finished */
    Nm_ClusterStatusFlag[clusterIdx] = NM_CLUSTER_SLEEP;
    /* Exit Data Protection */
    Nm_ExitExclusiveArea(startIdx);

    returnVal = E_OK;
  }
  return returnVal;
} /* End of Nm_SetRequest() */
#define NM_STOP_SEC_CODE
#include "MemMap.h"
#endif /* (NM_COORDINATOR_SUPPORT_ENABLED == STD_ON) */

#if (NM_COORDINATOR_SUPPORT_ENABLED == STD_ON)
/*******************************************************************************
** Function Name        : Nm_WakeupBus                                        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Check bus type and perform wake-up handling         **
**                        for a channel in cluster.                           **
**                                                                            **
** Sync/Async           : None                                                **
**                                                                            **
** Re-entrancy          : NA                                                  **
**                                                                            **
** Input Parameters     : networkIdx : The starting index to the channel array**
**                        chnlId     : ComMChannelId if Bus                   **
**                        exceptionNetworkIdx: Channel excluded from wake-up  **
**                        handling.                                           **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s) :  Nm_NetworkStatusFlag,         **
**                        Nm_ClusterStatusFlag,                               **
**                        Nm_SchMEnterFunc, Nm_SchMExitFunc                   **
**                                                                            **
**                        Function(s) Invoked : ComM_Nm_NetworkMode,          **
**                        ComM_Nm_RestartIndication, <BusNm>_NetworkRequest   **
**                                                                            **
*******************************************************************************/
#define NM_START_SEC_CODE
#include "MemMap.h"
static FUNC(Std_ReturnType, NM_CODE) Nm_WakeupBus(
    VAR(uint8, NM_APPL_DATA) networkIdx,
    VAR(uint8, NM_APPL_DATA) chnlId,
    VAR(uint8, NM_APPL_DATA) exceptionNetworkIdx)
{
  /* For storing return value */
  Std_ReturnType returnVal;

  /* Set default return value */
  returnVal = E_NOT_OK;
  /* If the channel already calls <BusNm>_NetworkRequest or ComM_Nm_NetworkMode, Nm shall not call it again. */
  if (networkIdx != exceptionNetworkIdx)
  {
    if (NM_MODE_BUS_SLEEP != Nm_NetworkModeFlag[networkIdx])
    {
      /* Check if BusNmType is not set to NM_BUSNM_LOCALNM */
      /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
      #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
      if (NM_BUSNM_LOCALNM != Nm_PtrChannelConfig[networkIdx].BusType)
      #else
      if (NM_BUSNM_LOCALNM != Nm_ChannelConfig[networkIdx].BusType)
      #endif
      {
        /* Re-request the network and get current state from <BusNm> */
        /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
        #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
        if (E_OK != Nm_PtrChannelConfig[networkIdx].NetworkRequestFuncPtr(chnlId))
        #else
        if (E_OK != Nm_ChannelConfig[networkIdx].NetworkRequestFuncPtr(chnlId))
        #endif
        {
          /* Enter Data Protection */
          Nm_EnterExclusiveArea(networkIdx);
          /* BusNm_NetworkRequest return E_NOT_OK. That channel won't be considered as awake. */
          Nm_NetworkStatusFlag[networkIdx] = (uint32)NM_SLEEP_INDICATED;
          /* Exit Data Protection */
          Nm_ExitExclusiveArea(networkIdx);
        }
        else
        {
          /* Successful request BusNm, return E_OK. */
          returnVal = E_OK;
          /* Enter Data Protection */
          Nm_EnterExclusiveArea(networkIdx);
          /* BusNm_NetworkRequest return E_OK, reset "BUSNM_RELEASE" status bit. */
          Nm_NetworkStatusFlag[networkIdx] &= ~((uint32)NM_BUSNM_RELEASE);
          /* Exit Data Protection */
          Nm_ExitExclusiveArea(networkIdx);
        }
      } /* if (NM_BUSNM_LOCALNM != Nm_ChannelConfig[networkIdx].BusType) */
      else
      {
        /* Call ComM_Nm_NetworkMode() */
        ComM_Nm_NetworkMode(chnlId);
      }
    } /* if (NM_MODE_BUS_SLEEP != Nm_NetworkModeFlag[networkIdx]) */
    else
    {
      /* This network has already indicated "bus sleep", Call ComM_Nm_RestartIndication() */
      ComM_Nm_RestartIndication(chnlId);
    }
  } /* if (networkIdx != exceptionNetworkIdx) */
  else
  {
    returnVal = E_OK;
  }
  return returnVal;
}
#define NM_STOP_SEC_CODE
#include "MemMap.h"
#endif /* (NM_COORDINATOR_SUPPORT_ENABLED == STD_ON) */

#if ((NM_COORDINATOR_SUPPORT_ENABLED == STD_ON) && (NM_COORDINATOR_SYNC_SUPPORT == STD_ON))
/*******************************************************************************
** Function Name        : Nm_ReleasePassivechannel                            **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Meet all shutdown conditions of the passive channel **
**                        in a cluster. Call <BusNm>_NetworkRequest           **
**                        immediately regardless of the delay shutdown timer  **
**                                                                            **
** Sync/Async           : None                                                **
**                                                                            **
** Re-entrancy          : NA                                                  **
**                                                                            **
** Input Parameters     : startIdx   : The starting index to the channel array**
**                        clusterIdx : Cluster Index in Cluster Array         **
**                        clusterSize: Number of channels belong to cluster   **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s) :  Nm_NetworkStatusFlag,         **
**                        Nm_ChannelConfig    ,                               **
**                        Nm_SchMEnterFunc, Nm_SchMExitFunc                   **
**                                                                            **
**                        Function(s) Invoked : <BusNm>_NetworkRelease,       **
**                        Nm_AbortShutdown                                    **
**                                                                            **
*******************************************************************************/
/* [SWS_Nm_00257] In the case of the cluster is the Nested coordinator.
 * The passive channel will be immediately released(No need to wait for the shutdown delay timer to expire.)
 * When it has ComM release, and all other active channels meet the shutdown conditions.
 */
#define NM_START_SEC_CODE
#include "MemMap.h"
static FUNC(void, NM_CODE) Nm_ReleasePassivechannel(
    VAR(uint8, NM_APPL_DATA) startIdx,
    VAR(uint8, NM_APPL_DATA) clusterIdx,
    VAR(uint8, NM_APPL_DATA) clusterSize)
{
  /* Counter variable for all networks in a cluster */
  uint8 channelCount;
  /* For storing the index to the index of channels in cluster */
  NetworkHandleType networkIdx;
  /* For storing the index passive channels in cluster */
  NetworkHandleType PassiveChlId;

  for (channelCount = startIdx; channelCount < (startIdx + clusterSize) ; channelCount++)
  {
    /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
    #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
    networkIdx = Nm_PtrChannelArray[channelCount];
    if ((FALSE == Nm_PtrChannelConfig[networkIdx].ActiveCoordinator) &&
        (Nm_NetworkStatusFlag[networkIdx] != (uint32)NM_SLEEP_INDICATED))
    #else
    networkIdx = Nm_ChannelArray[channelCount];
    if ((FALSE == Nm_ChannelConfig[networkIdx].ActiveCoordinator) &&
        (Nm_NetworkStatusFlag[networkIdx] != (uint32)NM_SLEEP_INDICATED))
    #endif
    {
      /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
      #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
      PassiveChlId = Nm_PtrChannelConfig[networkIdx].ChannelId;
      if (E_OK == Nm_PtrChannelConfig[networkIdx].NetworkReleaseFuncPtr(PassiveChlId))
      #else
      PassiveChlId = Nm_ChannelConfig[networkIdx].ChannelId;
      if (E_OK == Nm_ChannelConfig[networkIdx].NetworkReleaseFuncPtr(PassiveChlId))
      #endif
      {
        Nm_NetworkStatusFlag[networkIdx] |= (uint32)NM_BUSNM_RELEASE;
      }
      else
      {
        Nm_AbortShutdown(startIdx, clusterIdx, clusterSize, NM_INVALID_IDX);
      }
    } /*@ End for (channelCount = startIdx; channelCount < (startIdx + clusterSize) ; channelCount++) */
  } /*@ End if (TRUE == passiveReleaseFlag) */
}
#define NM_STOP_SEC_CODE
#include "MemMap.h"
#endif /* ((NM_COORDINATOR_SUPPORT_ENABLED == STD_ON) && (NM_COORDINATOR_SYNC_SUPPORT == STD_ON)) */

#if ((NM_COORDINATOR_SUPPORT_ENABLED == STD_ON) && (NM_COORDINATOR_SYNC_SUPPORT == STD_ON))
/*******************************************************************************
** Function Name        : Nm_NwRequestForPassiveChannel                       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Check the wake-up conditions for the Passive channel**
**                        in a coordinator cluster.                           **
**                        (Used before cluster ready to sleep)                **
**                                                                            **
** Sync/Async           : None                                                **
**                                                                            **
** Re-entrancy          : NA                                                  **
**                                                                            **
** Input Parameters     : startIdx   : The starting index to the channel array**
**                        clusterSize: Number of channels belong to cluster   **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s) :  Nm_NetworkStatusFlag,         **
**                        Nm_ClusterStatusFlag, Nm_ChannelArray,              **
**                        Nm_ClusterInfo                                      **
**                        Nm_SchMEnterFunc, Nm_SchMExitFunc                   **
**                                                                            **
**                        Function(s) Invoked : <BusNm>_NetworkRequest        **
**                                                                            **
*******************************************************************************/
/* [SWS_Nm_00257] After the Passive channel in a coordinator cluster is released,
 * passive channels can send messages again  (Call <BusNm>_NetworkRequest) if it get network requests or
 * connect with an Active channel that is no longer ready to sleep.
 * This use case only happened before Cluster is ready to sleep.*/
#define NM_START_SEC_CODE
#include "MemMap.h"
FUNC(void, NM_CODE) Nm_NwRequestForPassiveChannel(
    VAR(uint8, NM_APPL_DATA) startIdx,
    VAR(uint8, NM_APPL_DATA) clusterSize)
{
  /* Counter variable for all networks in a cluster */
  uint8 channelCount;
  /* For storing the ComM ID of passive channels in cluster */
  NetworkHandleType passiveChlId;
  /* For storing the Nm network index in cluster */
  NetworkHandleType networkIdx;

  /* Loop for all networks belong to same cluster */
  for (channelCount = (uint8)NM_ZERO; channelCount < clusterSize; channelCount++)
  {
    /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
    #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
    /* Get the next channel in the cluster */
    networkIdx = Nm_PtrChannelArray[startIdx + channelCount];

    if ((FALSE == Nm_PtrChannelConfig[networkIdx].ActiveCoordinator) &&
        ((Nm_NetworkStatusFlag[networkIdx] & (uint32)NM_BUSNM_RELEASE) == (uint32)NM_BUSNM_RELEASE))
    #else
    /* Get the next channel in the cluster */
      networkIdx = Nm_ChannelArray[startIdx + channelCount];

    if ((FALSE == Nm_ChannelConfig[networkIdx].ActiveCoordinator) &&
        ((Nm_NetworkStatusFlag[networkIdx] & (uint32)NM_BUSNM_RELEASE) == (uint32)NM_BUSNM_RELEASE))
    #endif  /* (NM_VARIANT_POSTBUID_SUPPORT == STD_ON) */
    {
      /* Call of <BusNm>_NetworkRequest() for passive channel */
      /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
      #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
      passiveChlId = Nm_PtrChannelConfig[networkIdx].ChannelId;
      (void)Nm_PtrChannelConfig[networkIdx].NetworkRequestFuncPtr(passiveChlId); /* polyspace RTE:COR [Not a defect:Low] "This function pointer will be generated by the Generator and checked manually. It has no impact." */
      #else
      passiveChlId = Nm_ChannelConfig[networkIdx].ChannelId;
      (void)Nm_ChannelConfig[networkIdx].NetworkRequestFuncPtr(passiveChlId); /* polyspace RTE:COR [Not a defect:Low] "This function pointer will be generated by the Generator and checked manually. It has no impact." */
      #endif  /* (NM_VARIANT_POSTBUID_SUPPORT == STD_ON) */

      /* Enter Data Protection */
      Nm_EnterExclusiveArea(networkIdx);

      Nm_NetworkStatusFlag[networkIdx] &= ~((uint32)NM_BUSNM_RELEASE);

      /* Exit Data Protection */
      Nm_ExitExclusiveArea(networkIdx);
    } /* If this channel is a passive channel, all BusNm has already been released. */
  } /*@ for (channelCount = (uint8)NM_ZERO; channelCount < clusterSize; channelCount++)  */
}
#define NM_STOP_SEC_CODE
#include "MemMap.h"
#endif /* ((NM_COORDINATOR_SUPPORT_ENABLED == STD_ON) && (NM_COORDINATOR_SYNC_SUPPORT == STD_ON)) */

#if (NM_COORDINATOR_SUPPORT_ENABLED == STD_ON)
/*******************************************************************************
** Function Name        : Nm_ClusterShutdownCheck                             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Check shutdown conditions for an Active coordinator **
**                        cluster.                                            **
**                                                                            **
** Sync/Async           : None                                                **
**                                                                            **
** Re-entrancy          : NA                                                  **
**                                                                            **
** Input Parameters     : startIdx   : The starting index to the channel array**
**                        clusterIdx     :  Cluster Index in Cluster Array    **
**                        clusterSize: Number of channels belong to cluster   **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s) :  Nm_NetworkStatusFlag,         **
**                        Nm_ClusterStatusFlag,                               **
**                        Nm_SchMEnterFunc, Nm_SchMExitFunc                   **
**                                                                            **
**                        Function(s) Invoked : ComM_Nm_NetworkMode,          **
**                        ComM_Nm_RestartIndication, <BusNm>_NetworkRequest   **
**                                                                            **
*******************************************************************************/
#define NM_START_SEC_CODE
#include "MemMap.h"
FUNC(void, NM_CODE) Nm_ClusterShutdownCheck(
    VAR(uint8, NM_APPL_DATA) startIdx,
    VAR(uint8, NM_APPL_DATA) clusterIdx,
    VAR(uint8, NM_APPL_DATA) clusterSize)
{
  /* Counter variable for all networks in a cluster */
  uint8 channelCount;
  /* For storing the index to the index of channels in cluster */
  NetworkHandleType networkIdx;
  /* Local flag to indicate if all the networks can sleep */
  boolean sleepFlag = TRUE;

  for (channelCount = startIdx; channelCount < (startIdx + clusterSize) ; channelCount++)
  {
    /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
    #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
    networkIdx = Nm_PtrChannelArray[channelCount];
    #else
    networkIdx = Nm_ChannelArray[channelCount];
    #endif

    /* Check if flag to indicate mode is changed unexpectedly is set to true */
    if (TRUE == Nm_AbnormalModeChangeFlag[networkIdx]) /* polyspace RTE:OBAI [Not a defect:Low] "This networkIdx is manually checked and has no impact." */
    {
      /* Reset flag to FALSE */
      Nm_AbnormalModeChangeFlag[networkIdx] = FALSE;
      Nm_HandleAbnormalModeChange(clusterIdx, networkIdx);
    }

    /* The cluster can't be released if it connects with any channel that isn't ready to sleep.
     * For channels in Bus Sleep mode, shutdown conditions shall not be checked.
     * They are considered to be always ready to sleep.*/
    if ((Nm_NetworkStatusFlag[networkIdx] != (uint32)NM_COMM_RELEASE_BUSNM_RSI)
        && (Nm_NetworkStatusFlag[networkIdx] != (uint32)NM_SLEEP_INDICATED))
    {
      sleepFlag = FALSE;
    }
  }
  /* If the cluster is ready to sleep */
  if (TRUE == sleepFlag)
  {
    /* Set the Cluster Status to initiate the shutdown */
    /* @Trace: Nm_SUD_API_192*/
    Nm_StartShutdown(startIdx, clusterIdx, clusterSize);
  }
}

#define NM_STOP_SEC_CODE
#include "MemMap.h"
#endif /* (NM_COORDINATOR_SUPPORT_ENABLED == STD_ON) */

#if ((NM_COORDINATOR_SUPPORT_ENABLED == STD_ON) && (NM_COORDINATOR_SYNC_SUPPORT == STD_ON))
/*******************************************************************************
** Function Name        : Nm_PassiveChannelReleaseCheck                       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Check bus type and perform wake-up handling         **
**                        for a channel in cluster.                           **
**                                                                            **
** Sync/Async           : None                                                **
**                                                                            **
** Re-entrancy          : NA                                                  **
**                                                                            **
** Input Parameters     : startIdx   : The starting index to the channel array**
**                        clusterIdx : ComMChannelId if Bus                   **
**                        clusterSize: Number of channels belong to cluster   **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s) :  Nm_NetworkStatusFlag,         **
**                        Nm_ClusterStatusFlag,                               **
**                        Nm_SchMEnterFunc, Nm_SchMExitFunc                   **
**                                                                            **
**                        Function(s) Invoked : ComM_Nm_NetworkMode,          **
**                        ComM_Nm_RestartIndication, <BusNm>_NetworkRequest   **
**                                                                            **
*******************************************************************************/
#define NM_START_SEC_CODE
#include "MemMap.h"
FUNC(Std_ReturnType, NM_CODE) Nm_PassiveChannelReleaseCheck(
    VAR(uint8, NM_APPL_DATA) startIdx,
    VAR(uint8, NM_APPL_DATA) clusterIdx,
    VAR(uint8, NM_APPL_DATA) clusterSize)
{
  /* Counter variable for all networks in a cluster */
  uint8 channelCount;
  /* For storing the index to the index of channels in cluster */
  NetworkHandleType networkIdx;
  /* Indicate that the Passive channel meets release conditions. */
  boolean passiveReleaseFlag;
  /* Set default value for Passive channel release flag. */
  passiveReleaseFlag = TRUE;
  /* Variable to detect whether the Passive channel is in bus sleep mode. */
  boolean passiveChannelAwake;

  /* Set default value after checking. */
  passiveChannelAwake = E_NOT_OK;

  for (channelCount = startIdx; channelCount < (startIdx + clusterSize) ; channelCount++)
  {
    /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
    #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
    networkIdx = Nm_PtrChannelArray[channelCount];
    #else
    networkIdx = Nm_ChannelArray[channelCount];
    #endif

    /* Check if flag to indicate mode is changed unexpectedly is set to true */
    if (TRUE == Nm_AbnormalModeChangeFlag[networkIdx]) /* polyspace RTE:OBAI [Not a defect:Low] "This networkIdx is manually checked and has no impact." */
    {
      /* Reset flag to FALSE */
      Nm_AbnormalModeChangeFlag[networkIdx] = FALSE;
      Nm_HandleAbnormalModeChange(clusterIdx, networkIdx);
    }

    /* Shutdown conditions of channels in Bus Sleep mode shall not be checked.
     * It's considered to be always ready to sleep. */
    if (Nm_NetworkStatusFlag[networkIdx] != (uint32)NM_SLEEP_INDICATED)
    {
      /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
      #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
      if (TRUE == Nm_PtrChannelConfig[networkIdx].ActiveCoordinator)
      #else
      if (TRUE == Nm_ChannelConfig[networkIdx].ActiveCoordinator)
      #endif  /* (NM_VARIANT_POSTBUID_SUPPORT == STD_ON) */
      {
        /* Active channels condition: The passive channel can't be released if it connects with any Active channel that isn't ready to sleep. */
        if (Nm_NetworkStatusFlag[networkIdx] != (uint32)NM_COMM_RELEASE_BUSNM_RSI)
        {
          passiveReleaseFlag = FALSE;
        }
      }
      else
      {
        /* Passive channel detected. */
        passiveChannelAwake = E_OK;

        /* Passive channel condition: The passive channel can't be released If the user didn't request NO_COM
         * or the Passive channel has already been released.*/
        if (((Nm_NetworkStatusFlag[networkIdx]
              & (uint32)NM_COMM_RELEASE) != (uint32)NM_COMM_RELEASE)||
           ((Nm_NetworkStatusFlag[networkIdx]
             & (uint32)NM_BUSNM_RELEASE) == (uint32)NM_BUSNM_RELEASE))
        {
          passiveReleaseFlag = FALSE;
        }
      }
    } /*@ if (Nm_NetworkStatusFlag[networkIdx] != (uint32)NM_SLEEP_INDICATED) */
  } /*@ for (channelCount = startIdx; channelCount < (startIdx + clusterSize) ; channelCount++) */

  if (TRUE == passiveReleaseFlag)
  {
    Nm_ReleasePassivechannel(startIdx, clusterIdx, clusterSize);
  }

  return passiveChannelAwake;
}

#define NM_STOP_SEC_CODE
#include "MemMap.h"
#endif /* ((NM_COORDINATOR_SUPPORT_ENABLED == STD_ON) && (NM_COORDINATOR_SYNC_SUPPORT == STD_ON)) */

#if (NM_COORDINATOR_SUPPORT_ENABLED == STD_ON)
/*******************************************************************************
** Function Name        : Nm_EnterExclusiveArea                               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Enter exclusive areas to prevent interrupts that    **
**                        can affect global variables.                        **
**                        This function is only used for channels belonging   **
**                        to an Nm coordinator cluster.                       **
**                                                                            **
** Sync/Async           : None                                                **
**                                                                            **
** Re-entrancy          : NA                                                  **
**                                                                            **
** Input Parameters     : networkIdx   : Internal converted ComM channel ID   **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s) :  Nm_ChannelConfig              **
**                                                                            **
**                        Function(s) Invoked : Nm_SchMEnterFunc              **
*******************************************************************************/
#define NM_START_SEC_CODE
#include "MemMap.h"
/* polyspace-begin CODE-METRIC:CALLING [Justified:Low] "High frequence use" */
FUNC(void, NM_CODE) Nm_EnterExclusiveArea(
    VAR(uint8, NM_APPL_DATA) networkIdx)
{
  /* For storing the index to the Cluster List structure */
  uint8 clusterIdx;

  if (networkIdx < NM_NO_OF_CHANNELS)
  {
    /* Get the cluster index */
    /* @CTEC : Justify and exclude from coverage - Postbuild pre-processing */
    #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
    clusterIdx = Nm_PtrChannelConfig[networkIdx].ClusterListIndex;
    #else
    clusterIdx = Nm_ChannelConfig[networkIdx].ClusterListIndex;
    #endif
    /* Exclusive Area is only used for channels belonging to a Nm Coordinator. */
    if (clusterIdx < NM_NO_OF_CLUSTERS)
    {
      /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
      #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
      Nm_PtrSchMEnterFunc[networkIdx].SchMFuncPtr();
      #else
      /* Enter Data Protection */
      Nm_SchMEnterFunc[networkIdx].SchMFuncPtr();
      #endif  /* (NM_VARIANT_POSTBUID_SUPPORT == STD_ON) */
    }
  }
}
/* polyspace-end CODE-METRIC:CALLING [Justified:Low] "High frequence use" */
#define NM_STOP_SEC_CODE
#include "MemMap.h"
#endif /* #if (NM_COORDINATOR_SUPPORT_ENABLED == STD_ON) */

#if (NM_COORDINATOR_SUPPORT_ENABLED == STD_ON)
/*******************************************************************************
** Function Name        : Nm_ExitExclusiveArea                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Enter exclusive areas to prevent interrupts that    **
**                        can affect global variables.                        **
**                        This function is only used for channels belonging   **
**                        to an Nm coordinator cluster.                       **
**                                                                            **
** Sync/Async           : None                                                **
**                                                                            **
** Re-entrancy          : NA                                                  **
**                                                                            **
** Input Parameters     : networkIdx   : Internal converted ComM channel ID   **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s) :  Nm_ChannelConfig              **
**                                                                            **
**                        Function(s) Invoked : Nm_SchMExitFunc               **
*******************************************************************************/
#define NM_START_SEC_CODE
#include "MemMap.h"
/* polyspace-begin CODE-METRIC:CALLING [Justified:Low] "High frequence use" */
FUNC(void, NM_CODE) Nm_ExitExclusiveArea(
    VAR(uint8, NM_APPL_DATA) networkIdx)
{
  /* For storing the index to the Cluster List structure */
  uint8 clusterIdx;

  if (networkIdx < NM_NO_OF_CHANNELS)
  {
    /* Get the cluster index */
    /* @CTEC : Justify and exclude from coverage - Postbuild pre-processing */
    #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
    clusterIdx = Nm_PtrChannelConfig[networkIdx].ClusterListIndex;
    #else
    clusterIdx = Nm_ChannelConfig[networkIdx].ClusterListIndex;
    #endif
    /* Exclusive Area is only used for channels belonging to a Nm Coordinator. */
    if (clusterIdx < NM_NO_OF_CLUSTERS)
    {
      /* @CTEC :  Justify and exclude from coverage - Postbuild pre-processing */
      #if (NM_VARIANT_POSTBUID_SUPPORT == STD_ON)
      /* Exit Data Protection */
      Nm_PtrSchMExitFunc[networkIdx].SchMFuncPtr();
      #else
      /* Exit Data Protection */
      Nm_SchMExitFunc[networkIdx].SchMFuncPtr();
      #endif  /* (NM_VARIANT_POSTBUID_SUPPORT == STD_ON) */
    }
  }
}
/* polyspace-end CODE-METRIC:CALLING [Justified:Low] "High frequence use" */
#define NM_STOP_SEC_CODE
#include "MemMap.h"
#endif /* #if (NM_COORDINATOR_SUPPORT_ENABLED == STD_ON) */
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
