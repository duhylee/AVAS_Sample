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
**  SRC-MODULE: Os_MulticoreMessage.c                                         **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR OS                                                    **
**                                                                            **
**  PURPOSE   : Provision of Inter-core Message functionality                 **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: no                                           **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date          By               Description                       **
********************************************************************************
** 2.0.0_HF3 30-Jun-2025   YJ.Kim           Jira CP44STD-5993                 **
** 2.0.0_HF2 13-Jun-2025   JH.Lee           Jira CP44STD-5501                 **
** 2.0.0     07-Mar-2025   HJ.Kim           Jira CP44-12058                   **
** 1.5.3     16-Feb-2024   HG.Kim           Jira CP44-3828                    **
** 1.5.0     26-Apr-2023   SH.Yoo           Jira CP44-2097                    **
**                                          Jira CP44-2006                    **
** 1.3.12.0  09-Mar-2023   TanHX            Jira CP44-1335                    **
** 1.3.9.1   23-Jun-2022   KhanhPQ8         Jira CP44-287                     **
** 1.3.3     23-Dec-2021   DatNXT           R44-Redmine #22670                **
** 1.3.0     20-Aug-2021   DatNXT           R44-Redmine #18022                **
** 1.2.0     17-Jun-2021   Thao             Redmine #18697                    **
** 1.0.6.0   23-Mar-2021   Thao             Redmine #18032                    **
** 1.0.7     13-Oct-2020   DanhDC1          R44-Redmine #16287 don't allow    **
**                                          Counter in case of cross core     **
** 1.0.6     07-Oct-2020   DanhDC1          R44-Redmine #15959                **
**                                          Remove un-used function           **
** 1.0.5     07-Oct-2020   DanhDC1          R44-Redmine #16251 Support the    **
**                                          parameter 4 in multicore system   **
** 1.0.4     14-Sep-2020   TamNN1           R44-Redmine #15236 Fixed warning  **
**                                          when Compile with SIT and SQT     **
** 1.0.3     25-Aug-2020   TamNN1           R44-Redmine #12870                **
**                                          Fixed Misra-C 15.7 10.7, 20.7,8.2 **
**                                          Add comment for Misra-C D4.5      **
** 1.0.2     14-Jul-2020   DanhDC1          R44-Redmine #13533 Enable         **
**                                          OS_CHECK_IC_MESSAGE               **
**                                          for fullfill Safety implementation**
** 1.0.1     16-Dec-2019   DanhDC1          R44-Redmine #11719 Remove         **
**                                          OS_CHECK_IC_MESSAGE               **
** 1.0.0     15-Dec-2019   Paul             R44-Redmine #1505 Initial version **
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-begin MISRA-C3:20.4 [Justified:Low] "Definition for function redirection does not use parenthesised expression" */
/* polyspace-begin MISRA-C3:20.1 [Justified:Low] "see SWS_MemMap_00003 of AUTOSAR" */
/* polyspace-begin MISRA-C3:D4.1 [Justified:Low] "Ptr points to a valid value and code is verified manually" */
/* polyspace-begin MISRA-C3:18.1 [Justified:Low] "Array index has been configured inside bounds and code is verified manually" */
/* polyspace-begin CERT-C:PRE00-C [Not a defect:Low] "Function like macro is used to improve performance" */
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Os_InternalTypes.h"     /* Os InternalTypes header file */
#include "Os_PortTypes.h"         /* Os PortTypes header file */
#include "Os_Ram.h"               /* Os RAM header file */
#include "Os_Error.h"             /* Os Error header file */

#if (OS_MULTICORE == STD_ON)
#include "Os_MulticoreMessage.h"
#include "Os_Panic.h"             /* Os Panic header file */

/*******************************************************************************
**                      Version Information                                   **
*******************************************************************************/

/*******************************************************************************
**                      Version Check                                         **
*******************************************************************************/

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
#define OS_START_SEC_CONST_ASIL_D_GLOBAL_UNSPECIFIED
#include "MemMap.h"
/* polyspace-begin MISRA-C3:17.12 [Justified:Low] "variable is provided by Compiler, and pointer conversion is required" */
CONST(Os_MessageHandler_T, OS_CONST) Os_GaaMessageHandler[OS_N_INTERCORE] =
{
  Os_RecvUnknownCall,                     /*  0 */
  OS_XC_RECVACTIVATETASK,                 /*  1 */
  OS_XC_RECVGETTASKSTATE,                 /*  2 */
  OS_XC_RECVSETEVENT,                     /*  3 */
  OS_XC_RECVGETEVENT,                     /*  4 */
  OS_XC_RECVGETALARM,                     /*  5 */
  OS_XC_RECVGETALARMBASE,                 /*  6 */
  OS_XC_RECVSETRELALARM,                  /*  7 */
  OS_XC_RECVSETABSALARM,                  /*  8 */
  OS_XC_RECVCANCELALARM,                  /*  9 */
  OS_XC_RECVSTARTSCHEDULETABLEREL,        /* 10 */
  OS_XC_RECVSTARTSCHEDULETABLEABS,        /* 11 */
  OS_XC_RECVNEXTSCHEDULETABLE,            /* 12 */
  OS_XC_RECVSTOPSCHEDULETABLE,            /* 13 */
  OS_XC_RECVGETSCHEDULETABLESTATUS,       /* 14 */
  OS_XC_RECVSTARTSCHEDULETABLESYNCHRON,   /* 15 */
  OS_XC_RECVSETSCHEDULETABLEASYNC,        /* 16 */
  OS_XC_RECVSYNCSCHEDULETABLE,            /* 17 */
  OS_XC_RECVTERMINATEAPPLICATION,         /* 18 */
  OS_XC_RECVGETAPPLICATIONSTATE,          /* 19 */
  OS_XC_RECVSHUTDOWNCORE,                 /* 20 */
  OS_XC_RECVIOCPULLCB,                    /* 21 */
  OS_XC_RECVACTIVATETASKASYN,             /* 22 */
  OS_XC_RECVERRORACTIVATETASKASYN,        /* 23 */
  OS_XC_RECVSETEVENTASYN,                 /* 24 */
  OS_XC_RECVERRORSETEVENTASYN,            /* 25 */
};
/* polyspace-end MISRA-C3:17.12 [Justified:Low] "variable is provided by Compiler, and pointer conversion is required" */
#define OS_STOP_SEC_CONST_ASIL_D_GLOBAL_UNSPECIFIED
#include "MemMap.h"

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#define OS_START_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"
/*******************************************************************************
** Function Name        : Os_InitMessageQueue                                 **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function initializes multicore message queue.  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : NA                                                  **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaInterCoreMsgQ                                 **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
FUNC(void, OS_CODE) Os_InitMessageQueue(void)
{
  Os_MessageQueueType *mq;
  Os_Int_T i;
  /* polyspace +1 MISRA-C3:11.3 [Justified:Low] "This typecast is needed in order to implement a common interface for multicore message" */
  mq = (Os_MessageQueueType*)&Os_GaaInterCoreMsgQ[Os_MyCore()];
  /* polyspace +1 DEFECT:OUT_BOUND_PTR CERT-C:MEM35-C CERT-C:ARR30-C [Justified:Low] "pointer points to a valid value and code is verified manually " */
  mq->fill = 0;
  mq->empty = 0;
  mq->msgCnt = 0;

  for (i = 0; i < OS_N_MESSAGES; i++)
  {
    mq->buffer[i] = 0;
  }
}

/*******************************************************************************
** Function Name        : Os_SendMessageWait                                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is sending a message to other core    **
**                        and wait until message is returned.                 **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : CoreID                                              **
**                                                                            **
** InOut parameter      : msg                                                 **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : StatusType                                          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaInterCoreMsgQ, Os_GblCoreShutdown             **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_SendMessage(),                                   **
**                        Os_ReceiveMessage(),                                **
**                        Os_MemCopy()                                        **
*******************************************************************************/
/* polyspace +2 CODE-METRIC:vg [Justified:Low] "The number of linearly independent paths through a function body is justified" */
/* polyspace +1 CODE-METRICS:CALLING [Not a defect:Low] "Function for sending a message to another core and waiting for acknowlegment" */
FUNC(StatusType, OS_CODE) Os_SendMessageWait(CoreIDType CoreID, Os_MessageType *msg)
{
  volatile uint32 *vMsgResultReady;
  Os_MessageQueueType *mq;
  Os_MessageType *mqmsg;
  uint16 MqFillReturn;
  /* polyspace +1 MISRA-C3:11.3 [Justified:Low] "This typecast is needed in order to implement a common interface for multicore message" */
  mq = (Os_MessageQueueType*)&Os_GaaInterCoreMsgQ[CoreID];

  /* Send the request to the other core.
   */
  MqFillReturn = Os_SendMessage(CoreID, msg);

  mqmsg = &mq->msg[MqFillReturn];
  vMsgResultReady = &mqmsg->resultReady;

  do
  {
      Os_ReceiveMessage(Os_MyCore());

    if(Os_GblCoreShutdown[CoreID] == OS_TRUE)
    {
      mqmsg->result = E_OS_SYS_CORE_IS_DOWN;
      *vMsgResultReady = OS_TRUE;
    }
  } while ( *vMsgResultReady == OS_FALSE );

  /* Update message parameter */
  Os_MemCopy(msg, mqmsg, sizeof(Os_MessageType));

  return (StatusType)mqmsg->result;
}

/*******************************************************************************
** Function Name        : Os_SendMessage                                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is sending a message and notifes      **
**                        to other core.                                      **
**                                                                            **
** Sync/Async           : Asynchronous                                        **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : CoreID                                              **
**                                                                            **
** InOut parameter      : msg                                                 **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : uint16                                              **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaInterCoreMsgQ                                 **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_GetSpinlock(),                                   **
**                        Os_NotifyCore(),                                    **
**                        Os_ReleaseSpinlock()                                **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:vg [Justified:Low] "The number of linearly independent paths through a function body is justified" */
FUNC(uint16, OS_CODE) Os_SendMessage(CoreIDType CoreID, P2CONST(Os_MessageType, AUTOMATIC, OS_CONST) msg)
{
  Os_MessageQueueType *mq;
  boolean issend = OS_FALSE;
  uint16 MqFillReturn;
  MqFillReturn = 0;
  StatusType LucIntState = E_OK;

  /* Get the message queue descriptor for the target core  */
  /* polyspace +1 MISRA-C3:11.3 [Justified:Low] "This typecast is needed in order to implement a common interface for multicore message" */
  mq = (Os_MessageQueueType*)&Os_GaaInterCoreMsgQ[CoreID];
  do
  {
    /* Lock message queue */
    Os_GetSpinlock(OS_MESSAGEQLOCKBASE+CoreID);

    if(mq->msgCnt < OS_N_MESSAGES)
    {
      /* Get the queue data */
      OS_MC_CHECK_MSGQ_STATUS(mq,CoreID)
      OS_MC_CHECK_MSG_COUNT_OVERFLOW(mq,CoreID)

      /* Update the fill pointer to the next slot and force the write */
      mq->msg[mq->fill].opcode = msg->opcode;

      mq->msg[mq->fill].parameter[0] = msg->parameter[0];

      mq->msg[mq->fill].parameter[1] = msg->parameter[1];

      mq->msg[mq->fill].parameter[2] = msg->parameter[2];

      mq->msg[mq->fill].parameter[3] = msg->parameter[3];

      mq->buffer[mq->fill] = (CoreIDType)Os_MyCore();

      if((msg->opcode != OS_IC_ShutdownCore) && (msg->opcode != OS_IC_IocPullCB) &&
         (msg->opcode != OS_IC_ErrorActivateTaskAsyn) && (msg->opcode != OS_IC_ErrorSetEventAsyn))
      {
        mq->msg[mq->fill].result = E_OS_SYS_INTERCOREMSG;
        mq->msg[mq->fill].resultReady = OS_FALSE;
      }
      /* Return the fill value of the message queue currently being processed */
      MqFillReturn = mq->fill;

      #if (OS_CORE_COUNT >= OS_THREE)
      mq->fill = ((mq->fill+OS_ONE) >= OS_N_MESSAGES) ?
                                                  OS_ZERO : (mq->fill+OS_ONE);
      #else
      mq->fill = OS_ZERO;
      #endif
      mq->msgCnt++;

      /* Inform the recipient that it has a message
       */
      Os_NotifyCore(CoreID);
      issend = OS_TRUE;
    }
    /* Unlock message queue */
    Os_ReleaseSpinlock(OS_MESSAGEQLOCKBASE+CoreID);

    if(issend == OS_FALSE)
    {
      OS_CHECK_INTERRUPT_LOCK(&LucIntState);
      if(LucIntState != E_OS_DISABLEDINT)
      {
        Os_ReceiveMessage(Os_MyCore());
      }
    }
  } while (issend == OS_FALSE);
  return MqFillReturn;
}

/*******************************************************************************
** Function Name        : Os_ReceiveMessage                                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Receives a message from other core.                 **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : CoreID                                              **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaInterCoreMsgQ, Os_GaaMessageHandler           **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_GetSpinlock(),                                   **
**                        Os_AckNotifyCore(),                                 **
**                        Os_ReleaseSpinlock()                                **
*******************************************************************************/
/* polyspace +2 CODE-METRIC:path [Justified:Low] the number of paths through a function is justified */
/* polyspace +1 CODE-METRIC:vg [Justified:Low] "The number of linearly independent paths through a function body is justified" */
FUNC(void, OS_CODE) Os_ReceiveMessage(CoreIDType CoreID)
{
  Os_MessageQueueType *mq;
  Os_MessageType *msg;
  /* Get the message queue descriptor for the target core*/
  /* polyspace +1 MISRA-C3:11.3 [Justified:Low] "This typecast is needed in order to implement a common interface for multicore message" */
  mq = (Os_MessageQueueType*)&Os_GaaInterCoreMsgQ[CoreID];

  /* Lock message queue */
  Os_GetSpinlock(OS_MESSAGEQLOCKBASE+CoreID);

  /* Acknowledge the interrupt */
  Os_AckNotifyCore(CoreID);

  /* Get the queue data */
  OS_MC_CHECK_MSGQ_STATUS(mq,CoreID)

  /* Process all messages in the queue.
  */
 /* polyspace +1 DEFECT:OUT_BOUND_PTR CERT-C:MEM35-C CERT-C:ARR30-C [Justified:Low] "pointer points to a valid value and code is verified manually " */
  while ( mq->msgCnt != 0 )
  {
    /* Get the buffer */
    OS_MC_CHECK_MSG_INDEX((mq->buffer[mq->empty]),CoreID)

    /* Process one message
    */
    msg = (Os_MessageType*)&(mq->msg[mq->empty]);
    OS_MC_CHECK_MSG_STATUS1(msg);
    if (Os_GaaMessageHandler[msg->opcode] != NULL_PTR)
    {
      (*Os_GaaMessageHandler[msg->opcode])(msg);
    }
    else
    {       
      msg->result = E_OS_CORE;
    }
    OS_MC_CHECK_MSG_STATUS2(msg)

    if((msg->opcode != OS_IC_ShutdownCore) && (msg->opcode != OS_IC_IocPullCB) &&
       (msg->opcode != OS_IC_ErrorActivateTaskAsyn) && (msg->opcode != OS_IC_ErrorSetEventAsyn))
    {
      msg->resultReady = OS_TRUE;
    }

    /* Move to next message and force pointer write */
    #if (OS_CORE_COUNT >= OS_THREE)
    mq->empty = ((mq->empty+OS_ONE) >= OS_N_MESSAGES) ?
                                                  OS_ZERO : (mq->empty+OS_ONE);
    #else
    mq->empty = OS_ZERO;
    #endif
    mq->msgCnt--;
  }
  /* Unlock message queue */
  Os_ReleaseSpinlock(OS_MESSAGEQLOCKBASE+CoreID);
}
#define OS_STOP_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"
#endif /* End of #if (OS_MULTICORE == STD_ON) */
/*******************************************************************************
**              PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-end CERT-C:PRE00-C [Not a defect:Low] "Function like macro is used to improve performance" */
/* polyspace-end MISRA-C3:20.4 [Justified:Low] "Definition for function redirection does not use parenthesised expression" */
/* polyspace-end MISRA-C3:20.1 [Justified:Low] "see SWS_MemMap_00003 of AUTOSAR" */
/* polyspace-end MISRA-C3:D4.1 [Justified:Low] "Ptr points to a valid value and code is verified manually" */
/* polyspace-end MISRA-C3:18.1 [Justified:Low] "Array index has been configured inside bounds and code is verified manually" */
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
