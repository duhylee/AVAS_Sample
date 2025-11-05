/*******************************************************************************
**                                                                            **
**  (C) 2024 HYUNDAI AUTOEVER Corp.                                           **
**  Confidential Proprietary Information. Distribution Limited.               **
**  This source code is permitted to be used only in projects contracted      **
**  with Hyundai Autoever, and any other use is prohibited.                   **
**  If you use it for other purposes or change the source code,               **
**  you may take legal responsibility.                                        **
**  In this case, There is no warranty and technical support.                 **
**                                                                            **
**  SRC-MODULE: Pfee.c                                                        **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : P-Fee Driver                                                  **
**                                                                            **
**  PURPOSE   : Provide definition of P-Fee's function                        **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: no                                           **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/
/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date          By          Description                            **
********************************************************************************
** 1.3.5.0  25-05-2025    JYW          CP44STD-4185                           **
** 1.0.0    24-07-2024    LMT          CP44-10815                             **
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Pfee.h"
#include "Pfee_InternalTypes.h"
#include "Pfee_Cbk.h"
#include "Pfee_Arb.h"
#include "Det.h"
#include "Pfee_ExtIf.h"
/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
#define MEM_76_PFLS_START_SEC_VAR_INIT_UNSPECIFIED
#include MEMMAPFILE

static Pfee_JobType PFee_eJob = PFEE_JOB_DONE;
static PMemIf_StatusType PFee_eModuleStatus;  /* implicit zero initialization to PMEMIF_UNINIT */
static PMemIf_JobResultType PFee_eJobResult;  /* implicit zero initialization to PMEMIF_JOB_OK */

static uint8 *pu8FeeDataBufferRd = NULL;
static uint16 u16FeeBlockNumberRd = PFEE_ZERO;
static uint16 u16FeeLengthRd = PFEE_ZERO;
static uint16 u16FeeBlockOffsetRd = PFEE_ZERO;

static const uint8 *pu8FeeDataBufferWr = NULL;
static uint16 u16FeeBlockNumberWr = PFEE_ZERO;

static uint8 u8PartitionSwapTryCnt = PFEE_ZERO;
static uint8 u8ActPartitionId = PFEE_ZERO;
static uint8 u8SwapPartitionId = PFEE_ZERO;

#define MEM_76_PFLS_STOP_SEC_VAR_INIT_UNSPECIFIED
#include MEMMAPFILE
/*******************************************************************************
**                      GLOBAL FUNCTION DECLARATION                           **
*******************************************************************************/
#define MEM_76_PFLS_START_SEC_CODE
#include MEMMAPFILE

static PMemIf_JobResultType Pfee_Sch_JOB_READ(void);
#if (PFEE_PFLASH_SUPPORT == STD_ON)
static PMemIf_JobResultType Pfee_Sch_JOB_READ_DONE(void);
#endif
static PMemIf_JobResultType Pfee_Sch_JOB_WRITE(void);
#if (PFEE_PFLASH_SUPPORT == STD_OFF) 
static PMemIf_JobResultType Pfee_Sch_JOB_WRITE_HEADER(void);
static PMemIf_JobResultType Pfee_Sch_JOB_WRITE_DATABLOCK(void);
#endif
static PMemIf_JobResultType Pfee_Sch_JOB_WRITE_TRAILER(void);
static PMemIf_JobResultType Pfee_Sch_JOB_WRITE_DONE(void);
static PMemIf_JobResultType Pfee_Sch_JOB_WRITE_FAIL(void);
static PMemIf_JobResultType Pfee_Sch_JOB_WRITE_SWAP_ERASE(void);
static PMemIf_JobResultType Pfee_Sch_JOB_WRITE_SWAP_MNG(void);
static PMemIf_JobResultType Pfee_Sch_JOB_WRITE_SWAP_DONE(void);
static PMemIf_JobResultType Pfee_Sch_JOB_INIT_SCAN(void);
static PMemIf_JobResultType Pfee_Sch_JOB_DONE(void);
static PMemIf_JobResultType Pfee_JobSchedule(void);

#define MEM_76_PFLS_STOP_SEC_CODE
#include MEMMAPFILE

#define MEM_76_PFLS_START_SEC_CONST_32
#include MEMMAPFILE

static PMemIf_JobResultType (*Pfee_JobScheduleLookupTable[PFEE_JOB_MAX])(void) =
{
    &Pfee_Sch_JOB_READ,                      /*PFEE_JOB_READ*/
#if (PFEE_PFLASH_SUPPORT == STD_ON)     
    &Pfee_Sch_JOB_READ_DONE,                 /*PFEE_JOB_READ_DONE*/
#endif    
    &Pfee_Sch_JOB_WRITE,                     /*PFEE_JOB_WRITE*/
#if (PFEE_PFLASH_SUPPORT == STD_OFF)          
    &Pfee_Sch_JOB_WRITE_HEADER,              /*PFEE_JOB_WRITE_HEADER*/
    &Pfee_Sch_JOB_WRITE_DATABLOCK,           /*PFEE_JOB_WRITE_DATABLOCK*/    
#endif    
    &Pfee_Sch_JOB_WRITE_TRAILER,             /*PFEE_JOB_WRITE_TRAILER*/    
    &Pfee_Sch_JOB_WRITE_DONE,                /*PFEE_JOB_WRITE_DONE*/
    &Pfee_Sch_JOB_WRITE_FAIL,                /*PFEE_JOB_WRITE_FAIL*/    
    &Pfee_Sch_JOB_WRITE_SWAP_ERASE,          /*PFEE_JOB_WRITE_SWAP_ERASE*/
    &Pfee_Sch_JOB_WRITE_SWAP_MNG,            /*PFEE_JOB_WRITE_SWAP_MNG*/   
    &Pfee_Sch_JOB_WRITE_SWAP_DONE,           /*PFEE_JOB_WRITE_SWAP_DONE*/ 
    &Pfee_Sch_JOB_INIT_SCAN,                 /*PFEE_JOB_INIT_SCAN*/ 
    &Pfee_Sch_JOB_DONE                       /*PFEE_JOB_DONE*/    
};

#define MEM_76_PFLS_STOP_SEC_CONST_32
#include MEMMAPFILE

#define MEM_76_PFLS_START_SEC_CODE
#include MEMMAPFILE

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
/*******************************************************************************
** Function Name        : Pfee_JobSchedule                                    **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Pfee Job Scheduler according to PFee_eJob           **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : PMemIf_JobResultType                                 **
**                                                                            **
** Preconditions        : Called in Period Task After Pfee_Init               **  
**                                                                            **
**                                                                            **
** Remarks              : Global Variable(s)     : PFee_eJob,                 **
**                        Pfee_JobScheduleLookupTable, PFee_eJob              **
**                        Function(s) invoked    : Pfee_JobScheduleLookupTable**
*******************************************************************************/
static PMemIf_JobResultType Pfee_JobSchedule(void)
{
    PMemIf_JobResultType ret = PMEMIF_JOB_FAILED;
    /* Jump to the current Fee job through function pointer */
    if(PFee_eJob < PFEE_JOB_MAX)
    {
        if(NULL != Pfee_JobScheduleLookupTable[PFee_eJob])
        {
            ret = Pfee_JobScheduleLookupTable[PFee_eJob]();
        }
    }
    return ret;
}
/*******************************************************************************
** Function Name        : Pfee_Init                                           **
**                                                                            **
** Service ID           : 0x00                                                **
**                                                                            **
** Description          : Service to initialize the PFEE module.              **
**                                                                            **
** Sync/Async           : Asynchronous                                        **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : ConfigPtr-Pointer to the selected configuration set.**
**                        (It should be Null)                                 **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The PFEE module’s environment shall not call the    **  
**                        function Pfee_Init during a running operation of    **
**                        the PFEE module.                                    **
**                                                                            **
** Remarks              : Global Variable(s)     : PFee_eModuleStatus,        **
**                        u8PartitionSwapTryCnt, Pfee_Cfg,                    **
**                        PFee_eJob, PFee_eJobResult, PFee_eModuleStatus      **
**                        Function(s) invoked    :                            **
*******************************************************************************/
void Pfee_Init(const Pfee_ConfigType *ConfigPtr)
{   
    if (NULL_PTR != ConfigPtr)
    {   
        /* Det_ReportError */
        (void)0; /*CWE 1071*/
    }
    else if (PMEMIF_BUSY == PFee_eModuleStatus)
    {
        /* Det_ReportRuntimeError */
        (void)0; /*CWE 1071*/
    }
    else
    {  
        (void)ConfigPtr;        
        u8PartitionSwapTryCnt = PFEE_ZERO;

        PFee_eJob = PFEE_JOB_INIT_SCAN;        
        PFee_eJobResult = PMEMIF_JOB_PENDING;            
    }
}
/*******************************************************************************
** Function Name         : Pfee_Read                                           **
**                                                                            **
** Service ID            : 0x02                                               **
**                                                                            **
** Description           : This API performs the initiation of read job.      **
**                                                                            **
** Sync/Async            : Asynchronous                                       **
**                                                                            **
** Reentrancy            : Non Reentrant                                      **
**                                                                            **
** Input Parameters      : BlockNumber, BlockOffset, Length                   **
**                                                                            **
** InOut Parameters      : None                                               **
**                                                                            **
** Output Parameters     : DataBufferPtr                                      **
**                                                                            **
** Return parameter      : Std_ReturnType                                     **
**                                                                            **
** Preconditions         : PFEE module should be initialized.                  **
**                                                                            **
** Remarks              : Global Variable(s)     : ,                          **
**                        Function(s) invoked    :                            **
*******************************************************************************/
Std_ReturnType Pfee_Read(uint16 BlockNumber, uint16 BlockOffset, uint8 *DataBufferPtr, uint16 Length)
{
    Std_ReturnType ret = E_NOT_OK;

    PFEE_ENTER_CRITICAL_SECTION

    if (PMEMIF_UNINIT == PFee_eModuleStatus)
    {
        /* Det_ReportError */
        (void)0; /*CWE 1071*/
    }
    else if (PMEMIF_BUSY == PFee_eModuleStatus)
    {
        /* Det_ReportRuntimeError */
        (void)0; /*CWE 1071*/
    }
    else if (BlockNumber >= PFEE_NUMBER_OF_BLOCK)
    {
        /* Det_ReportError */        
        (void)0; /*CWE 1071*/
    }
    else if ((0U == Length) || ((BlockOffset + Length) > Pfee_BlockConfig[BlockNumber].u16BlockSize))
    {
        /* Det_ReportError */        
        (void)0; /*CWE 1071*/
    }
    else if (NULL == DataBufferPtr)
    {
        /* Det_ReportError */        
        (void)0; /*CWE 1071*/
    }
    else
    {
        u16FeeBlockNumberRd = BlockNumber;
        u16FeeBlockOffsetRd = BlockOffset;
        /* polyspace-begin MISRA2012:18.6 [Justified:Low] "Save the requested buffer pointer to global variables to operate as Async and use it later."*/
        pu8FeeDataBufferRd = DataBufferPtr;        
        /* polyspace-end MISRA2012:18.6 */
        u16FeeLengthRd = Length;        

        PFee_eJob = PFEE_JOB_READ;
        PFee_eModuleStatus = PMEMIF_BUSY;
        PFee_eJobResult = PMEMIF_JOB_PENDING;       
        ret = E_OK;
    }

    PFEE_EXTI_CRITICAL_SECTION

    return ret;
}

/*******************************************************************************
** Function Name         : Pfee_Write                                         **
**                                                                            **
** Service ID            : 0x03                                               **
**                                                                            **
** Description           : This API performs the initiation of write job.     **
**                                                                            **
** Sync/Async            : Asynchronous                                       **
**                                                                            **
** Reentrancy            : Non Reentrant                                      **
**                                                                            **
** Input Parameters      : BlockNumber, DataBufferPtr                         **
**                                                                            **
** InOut Parameters      : None                                               **
**                                                                            **
** Output Parameters     : None                                               **
**                                                                            **
** Return parameter      : Std_ReturnType                                     **
**                                                                            **
** Preconditions         : PFEE module should be initialized.                 **
**                                                                            **
** Remarks              : Global Variable(s)     : PFee_eModuleStatus,        **
**                        pu8FeeDataBufferWr, u16FeeBlockNumberWr, PFee_eJob  **
**                        PFee_eModuleStatus, PFee_eJobResult                 **
**                                                                            **
**                        Function(s) invoked    :                            **
*******************************************************************************/
Std_ReturnType Pfee_Write(uint16 BlockNumber, const uint8 *DataBufferPtr)
{
    Std_ReturnType ret = E_NOT_OK;

    PFEE_ENTER_CRITICAL_SECTION
    
    if(PMEMIF_UNINIT == PFee_eModuleStatus)
    {
        /*Det_ReportError*/
        (void)0; /*CWE 1071*/
    }
    else if (PMEMIF_BUSY == PFee_eModuleStatus)
    {
        /*Det_ReportRuntimeError*/     
        (void)0; /*CWE 1071*/   
    }
    else if (BlockNumber >= PFEE_NUMBER_OF_BLOCK)
    {
        /* Det_ReportError */        
        (void)0; /*CWE 1071*/
    }    
    else if (NULL == DataBufferPtr)
    {
        /* Det_ReportError */        
        (void)0; /*CWE 1071*/
    }
    else
    {
        /* polyspace-begin MISRA2012:18.6 [Justified:Low] "Save the requested buffer pointer to global variables to operate as Async and use it later."*/
        pu8FeeDataBufferWr = DataBufferPtr;
        /* polyspace-end MISRA2012:18.6 */
        u16FeeBlockNumberWr = BlockNumber;

        PFee_eJob = PFEE_JOB_WRITE;
        PFee_eModuleStatus = PMEMIF_BUSY;
        PFee_eJobResult = PMEMIF_JOB_PENDING;
        ret = E_OK;
    }
    
    PFEE_EXTI_CRITICAL_SECTION
    
    return ret;
}

#if (PFEE_CANCEL_SUPPORT == STD_ON) 
/*******************************************************************************
** Function Name         : Pfee_Cancel                                         **
**                                                                            **
** Service ID            : 0x04                                               **
**                                                                            **
** Description           : This API performs the cancellation of the current  **
**                         request that is being processed.                   **
**                                                                            **
** Sync/Async            : Synchronous (As per Autosar BugZilla RfC #38961,   **
**                         Pfee_Cancel is synchronous from its behavior but is **
**                         asynchronous with respect to the ongoing job in the**
**                         flash memory. i.e. the underlying device driver    **
**                         shall only be called from the                      **
**                         module's main function.)                           **
**                                                                            **
** Reentrancy            : Non Reentrant                                      **
**                                                                            **
** Input Parameters      : None                                               **
**                                                                            **
** InOut Parameters      : None                                               **
**                                                                            **
** Output Parameters     : None                                               **
**                                                                            **
** Return parameter      : None                                               **
**                                                                            **
** Preconditions         : PFEE module should be initialized.                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        PFee_eJob, PFee_eModuleStatus, PFee_eJobResult      **
**                                                                            **
**                        Function(s) invoked    :                            **
*******************************************************************************/
void Pfee_Cancel(void)
{    
    /* If PFEE_CANCEL_API == STD_OFF Pfee_Cancel set only a Det Error Notification
    Note: this is to avoid robustness issues (in term of internal variables) */

    if (PMEMIF_UNINIT == PFee_eModuleStatus)
    {
        /*Det_ReportError*/
    }
    else
    {
        if (PMEMIF_JOB_PENDING == PFee_eJobResult)
        {
            /* Cancel ongoing Fls job if any */
            if (PMEMIF_BUSY == PFee_eModuleStatus)
            {
                PFee_eJobResult = PMEMIF_JOB_CANCELED;
                PFee_eJob = PFEE_JOB_DONE;
                Fee_Logic_Cancel();
                PFee_eModuleStatus = PMEMIF_IDLE;
                PFEE_NVM_JOB_ERROR_NOTIFICATION
            }
            else
            {
                /*Det_ReportRuntimeError*/
                PFEE_NVM_JOB_ERROR_NOTIFICATION
            }
        }
        else
        {
            /* Leave the job result unchanged */
        }
    }
}
#endif
/*******************************************************************************
** Function Name         : Pfee_GetStatus                                     **
**                                                                            **
** Service ID            : 0x06                                               **
**                                                                            **
** Description           : This API performs to return the job result of      **
**                         PFEE module.                                       **
**                                                                            **
** Sync/Async            : Synchronous                                        **
**                                                                            **
** Reentrancy            : Non Reentrant                                      **
**                                                                            **
** Input Parameters      : None                                               **
**                                                                            **
** InOut Parameters      : None                                               **
**                                                                            **
** Output Parameters     : None                                               **
**                                                                            **
** Return parameter      : PMemIf_StatusType                                   **
**                                                                            **
** Preconditions         : PFEE module should be initialized.                 **
**                                                                            **
** Remarks              : Global Variable(s)     : PFee_eModuleStatus         **
**                                                                            **
**                        Function(s) invoked    :                            **
*******************************************************************************/
PMemIf_StatusType Pfee_GetStatus(void)
{
    return(PFee_eModuleStatus);
}
/*******************************************************************************
** Function Name         : Pfee_GetJobResult                                  **
**                                                                            **
** Service ID            : 0x06                                               **
**                                                                            **
** Description           : This API performs to return the job result of      **
**                         PFEE module.                                       **
**                                                                            **
** Sync/Async            : Synchronous                                        **
**                                                                            **
** Reentrancy            : Non Reentrant                                      **
**                                                                            **
** Input Parameters      : None                                               **
**                                                                            **
** InOut Parameters      : None                                               **
**                                                                            **
** Output Parameters     : None                                               **
**                                                                            **
** Return parameter      : PMemIf_JobResultType                                **
**                                                                            **
** Preconditions         : PFEE module should be initialized.                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        PFee_eModuleStatus, PFee_eJobResult                 **
**                        Function(s) invoked    :                            **
*******************************************************************************/
PMemIf_JobResultType Pfee_GetJobResult(void)
{
    PMemIf_JobResultType RetVal = PFee_eJobResult;

    if (PMEMIF_UNINIT == PFee_eModuleStatus)
    {
        /*Det_ReportError*/
        RetVal = PMEMIF_JOB_FAILED;
    }

    return RetVal;
}

/*******************************************************************************
** Function Name        : Pfee_GetVersionInfo                                 **
**                                                                            **
** Service ID           : 0x08                                                **
**                                                                            **
** Description          : This API reads the version information of PFEE module**
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : VersionInfoPtr                                      **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     : ,                          **
**                        Function(s) invoked    :                            **
*******************************************************************************/
void Pfee_GetVersionInfo(Std_VersionInfoType *VersionInfoPtr)
{
	if (VersionInfoPtr != NULL_PTR)
	{
		/* Copy the vendor Id */
		VersionInfoPtr->vendorID = (uint16)PFEE_VENDOR_ID;
		/* Copy the module Id */
		VersionInfoPtr->moduleID = (uint16)PFEE_MODULE_ID;
		/* Copy Software Major Version */
		VersionInfoPtr->sw_major_version = (uint8)PFEE_SW_MAJOR_VERSION;
		/* Copy Software Minor Version */
		VersionInfoPtr->sw_minor_version = (uint8)PFEE_SW_MINOR_VERSION;
		/* Copy Software Patch Version */
		VersionInfoPtr->sw_patch_version = (uint8)PFEE_SW_PATCH_VERSION;
        
	} 
	else
	{
		/* Det_ReportError */
        (void)0; /*CWE 1071*/
	}
}

#if (PFEE_NOTIFICATION_SUPPORT == STD_ON)
/*******************************************************************************
** Function Name        : Pfee_JobEndNotification                              **
**                                                                            **
** Service ID           :                                                     **
**                                                                            **
** Description          : Service to report the PFEE module the successful end **
**                        of an asynchronous operation.                       **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The module must be initialized.                     **
**                                                                            **
** Remarks              : Global Variable(s)     : PFee_eJobResult, PFee_eJob **
**                                                 PFee_eModuleStatus         **
**                        Function(s) invoked    : Pfee_JobSchedule           **
**                                             PFEE_NVM_JOB_END_NOTIFICATION  **
**                                             PFEE_NVM_JOB_ERROR_NOTIFICATION**                                                
*******************************************************************************/
void Pfee_JobEndNotification(void)
{
    if ((PMEMIF_UNINIT == PFee_eModuleStatus) && (PMEMIF_JOB_OK == PFee_eJobResult) && (PFEE_JOB_DONE == PFee_eJob))
    {
        /*Det_ReportError*/
    }
    else
    {
        if (PFEE_JOB_DONE == PFee_eJob)
        {
            /* Last schedule Fls job finished */
            PFee_eJobResult = Fee_Logic_Get_FlsJobResult();
            PFee_eModuleStatus = PMEMIF_IDLE;

            /* Call job end notification function */
            PFEE_NVM_JOB_END_NOTIFICATION
        }
        else
        {
            PFee_eJobResult = Pfee_JobSchedule();
            if (PMEMIF_JOB_OK == PFee_eJobResult)
            {
                PFee_eModuleStatus = PMEMIF_IDLE;

                /* Call job end notification function */
                PFEE_NVM_JOB_END_NOTIFICATION
            }
            else if (PMEMIF_JOB_PENDING == PFee_eJobResult)
            {
                /* Nothing to do (ongoing Fls job) */
            }
            else
            {
                PFee_eModuleStatus = PMEMIF_IDLE;

                /* Call job error notification function */
                PFEE_NVM_JOB_ERROR_NOTIFICATION
            }
        }
    }    
}

/*******************************************************************************
** Function Name        : Pfee_JobErrorNotification                           **
**                                                                            **
** Service ID           :                                                     **
**                                                                            **
** Description          : Service to report to this module the failure of an  **
**                        asynchronous operation.                             **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The module must be initialized.                     **
**                                                                            **
** Remarks              : Global Variable(s)     : PFee_eJobResult, PFee_eJob **
**                                                 PFee_eModuleStatus         **
**                        Function(s) invoked    : Pfee_JobSchedule           **  
*******************************************************************************/
void Pfee_JobErrorNotification(void)
{
    if ((PMEMIF_UNINIT == PFee_eModuleStatus) && (PMEMIF_JOB_OK == PFee_eJobResult) && (PFEE_JOB_DONE == PFee_eJob))
    {

        /*Det_ReportError*/
    }
    else
    {
#if (PFEE_CANCEL_SUPPORT == STD_ON)         
        if (PMEMIF_JOB_CANCELED == PFee_eJobResult)
        {
            /* Fls job has been canceled. Do nothing in this callback.
            The NvM_JobErrorNotification() callback will be called from the Fee_Cancel()function which called the Fls_Cancel() function */
        }
        else
#endif        
        {          
            PFee_eJobResult = Pfee_JobSchedule();
            if (PMEMIF_JOB_OK == PFee_eJobResult)
            {
                /*Det_ReportRuntimeError*/ 
                PFee_eModuleStatus = PMEMIF_IDLE;
                PFEE_NVM_JOB_END_NOTIFICATION
            }
            else if (PMEMIF_JOB_PENDING == PFee_eJobResult)
            {
                /* Nothing to do (ongoing Fls job) */
            }
            else
            {
                PFee_eModuleStatus = PMEMIF_IDLE;

                /* Call job error notification function */
                PFEE_NVM_JOB_ERROR_NOTIFICATION
            }
        }
    }
}
#endif

/*******************************************************************************
** Function Name        : Pfee_Sch_JOB_READ                                   **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Check Fee Block Status                              **
                          and If it`s Valid, read data from Memory            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : PMemIf_JobResultType                                 **
**                                                                            **
** Preconditions        : Pfee_Read function needs to be called               **
**                                                                            **
** Remarks              : Global Variable(s)     : PFee_eJob                  **
**                                    u16FeeBlockNumberRd, pu8FeeDataBufferRd **
**                                    u16FeeBlockOffsetRd, u16FeeLengthRd     **
**                        Function(s) invoked    : Fee_Logic_GetBlockStatus   **
**                                                 Fee_Logic_ReadBlockReq     **  
*******************************************************************************/
static PMemIf_JobResultType Pfee_Sch_JOB_READ(void)
{
    PMemIf_JobResultType mem_ret = PMEMIF_JOB_FAILED;
    Pfee_BlockStatusType BlockStatus = PFEE_BLOCK_MAX;
    Std_ReturnType std_ret = E_NOT_OK;

    (void)Fee_Logic_GetBlockStatus(u16FeeBlockNumberRd, &BlockStatus);

    if (PFEE_BLOCK_VALID == BlockStatus)
    {
        std_ret = Fee_Logic_ReadBlockReq(u16FeeBlockNumberRd, u16FeeBlockOffsetRd, pu8FeeDataBufferRd, u16FeeLengthRd);
        if (E_OK != std_ret)
        {
            mem_ret = PMEMIF_JOB_FAILED;            
        }
        else
        {
            mem_ret = PMEMIF_JOB_PENDING;
        }
    }
    else if (PFEE_BLOCK_NEVER_WRITTEN == BlockStatus)
    {
        mem_ret = PMEMIF_BLOCK_INCONSISTENT;        
    }
    else if (PFEE_BLOCK_INVALID == BlockStatus)
    {
        mem_ret = PMEMIF_BLOCK_INVALID;        
    }
    else
    {
        /* Something is wrong... PMEMIF_JOB_FAILED */
        (void)0; /*CWE 1071*/
    }
    
#if (PFEE_PFLASH_SUPPORT == STD_ON)    
    if(PMEMIF_JOB_PENDING == mem_ret)
    {
         
        PFee_eJob = PFEE_JOB_READ_DONE;   
    }   
    else     
    {   
        PFee_eJob = PFEE_JOB_DONE; 
    }
#else 
    PFee_eJob = PFEE_JOB_DONE; 
#endif 

    return mem_ret;
}

#if (PFEE_PFLASH_SUPPORT == STD_ON)
/*******************************************************************************
** Function Name        : Pfee_Sch_JOB_READ_DONE                              **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : PFlash's block management algorithm extracts block  ** 
**                        data after data acquisition from memory             **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : PMemIf_JobResultType                                 **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)     : PFee_eJob                  **
**                                    u16FeeBlockNumberRd, pu8FeeDataBufferRd **
**                                    u16FeeBlockOffsetRd, u16FeeLengthRd     **
**                        Function(s) invoked    : Fee_Logic_ReadBlockDone    **  
*******************************************************************************/
static PMemIf_JobResultType Pfee_Sch_JOB_READ_DONE(void)
{
    PMemIf_JobResultType mem_ret = PMEMIF_JOB_FAILED;
    Std_ReturnType std_ret = E_NOT_OK;

    mem_ret = Fee_Logic_Get_FlsJobResult();
    if(PMEMIF_JOB_OK == mem_ret)
    {
        std_ret = Fee_Logic_ReadBlockDone(u16FeeBlockNumberRd, u16FeeBlockOffsetRd, pu8FeeDataBufferRd, u16FeeLengthRd);
        if(E_OK == std_ret)
        {
            mem_ret = PMEMIF_JOB_OK;
        }
        else
        {
            mem_ret = PMEMIF_BLOCK_INCONSISTENT;
        }
        PFee_eJob = PFEE_JOB_DONE; 
    }    
    else if(PMEMIF_JOB_PENDING != mem_ret)
    {
        mem_ret = PMEMIF_JOB_FAILED;
        PFee_eJob = PFEE_JOB_DONE; 
    }
    else
    {
        /* No Operation */
        (void)0; /*CWE 1071*/
    }    

    return mem_ret;
}
#endif

/*******************************************************************************
** Function Name        : Pfee_Sch_JOB_WRITE                                  **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Perform write operations or partition swaps after   **
**                        confirming that Block is writable.                  **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : PMemIf_JobResultType                                 **
**                                                                            **
** Preconditions        : Pfee_Write function needs to be called              **
**                                                                            **
** Remarks              : Global Variable(s)     : PFee_eJob                  **
**                                    u8PartitionSwapTryCnt                   **
**                        Function(s) invoked    : Fee_Logic_IsBlockWritable  **  
*******************************************************************************/
static PMemIf_JobResultType Pfee_Sch_JOB_WRITE(void)
{
    PMemIf_JobResultType mem_ret = PMEMIF_JOB_FAILED;
    Std_ReturnType std_ret = E_NOT_OK;

    std_ret = Fee_Logic_IsBlockWritable();

    if(E_OK == std_ret)
    {            
#if (PFEE_PFLASH_SUPPORT == STD_ON)             
        PFee_eJob = PFEE_JOB_WRITE_TRAILER; 
#else
        PFee_eJob = PFEE_JOB_WRITE_HEADER; 
#endif            
    }
    else
    {            
        u8PartitionSwapTryCnt = PFEE_ZERO;
        PFee_eJob = PFEE_JOB_WRITE_SWAP_ERASE;         
    }
    mem_ret = PMEMIF_JOB_PENDING;
    
    return mem_ret;
}
#if (PFEE_PFLASH_SUPPORT == STD_OFF)      
/*******************************************************************************
** Function Name        : Pfee_Sch_JOB_WRITE_HEADER                           **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Data Block Header Write                             **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : PMemIf_JobResultType                                 **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_eJob                   **
**                                                u16FeeBlockNumberWr         **
**                        Function(s) invoked   : Fee_Logic_WriteDataBlockHead**  
*******************************************************************************/
static PMemIf_JobResultType Pfee_Sch_JOB_WRITE_HEADER(void)
{
    PMemIf_JobResultType mem_ret = PMEMIF_JOB_FAILED;
    Std_ReturnType std_ret = E_NOT_OK;
    std_ret = Fee_Logic_WriteDataBlockHead(u16FeeBlockNumberWr);
    if(E_OK == std_ret)
    {
        mem_ret = PMEMIF_JOB_PENDING;
        PFee_eJob = PFEE_JOB_WRITE_DATABLOCK; 
    }
    else
    {        
        PFee_eJob = PFEE_JOB_DONE;         
    }
    return mem_ret;
}

/*******************************************************************************
** Function Name        : Pfee_Sch_JOB_WRITE_DATABLOCK                        **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Data Block Body Write                               **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : PMemIf_JobResultType                                 **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_eJob, pu8FeeDataBufferWr**
**                                                u16FeeBlockNumberWr         **
**                        Function(s) invoked   : Fee_Logic_Get_FlsJobResult  **  
**                                                Fee_Logic_WriteDataBlock    **
*******************************************************************************/
static PMemIf_JobResultType Pfee_Sch_JOB_WRITE_DATABLOCK(void)
{
    PMemIf_JobResultType mem_ret = PMEMIF_JOB_FAILED;
    Std_ReturnType std_ret = E_NOT_OK;

    mem_ret = Fee_Logic_Get_FlsJobResult();
    if(PMEMIF_JOB_OK == mem_ret)
    {     
        std_ret = Fee_Logic_WriteDataBlockBody(u16FeeBlockNumberWr, pu8FeeDataBufferWr);
        if(E_OK == std_ret)
        {
            mem_ret = PMEMIF_JOB_PENDING;
            PFee_eJob = PFEE_JOB_WRITE_TRAILER; 
        }
        else
        {            
            PFee_eJob = PFEE_JOB_DONE;         
        }     
    }
    else if(PMEMIF_JOB_PENDING != mem_ret)
    {
        mem_ret = PMEMIF_JOB_PENDING;
        PFee_eJob = PFEE_JOB_WRITE_FAIL;
    }
    else
    {
        /* No Operation */
        (void)0; /*CWE 1071*/
    }    
    return mem_ret;
}
#endif
/*******************************************************************************
** Function Name        : Pfee_Sch_JOB_WRITE_TRAILER                          **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Data Block Trailer Write                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : PMemIf_JobResultType                                 **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_eJob,                  **
**                                                u16FeeBlockNumberWr         **
**                        Function(s) invoked   : Fee_Logic_Get_FlsJobResult  **  
**                                           Fee_Logic_WriteDataBlockTrailer  **
*******************************************************************************/
static PMemIf_JobResultType Pfee_Sch_JOB_WRITE_TRAILER(void)
{
    PMemIf_JobResultType mem_ret = PMEMIF_JOB_FAILED;
    Std_ReturnType std_ret = E_NOT_OK;
    Pfee_JobType eJob = PFEE_JOB_DONE;
#if (PFEE_PFLASH_SUPPORT == STD_OFF)        
    mem_ret = Fee_Logic_Get_FlsJobResult();
    if(PMEMIF_JOB_OK == mem_ret)
#endif    
    {
        
#if (PFEE_PFLASH_SUPPORT == STD_ON)        
        std_ret = Fee_Logic_WriteDataBlockHead(u16FeeBlockNumberWr);
        if(E_OK == std_ret)
        {
            std_ret = Fee_Logic_WriteDataBlockBody(u16FeeBlockNumberWr, pu8FeeDataBufferWr);
            if(E_OK == std_ret)
            {
#endif                
                std_ret = Fee_Logic_WriteDataBlockTrailer(u16FeeBlockNumberWr);
                if(E_OK == std_ret)
                {
                    mem_ret = PMEMIF_JOB_PENDING;
                    eJob = PFEE_JOB_WRITE_DONE; 
                }
                else
                {
#if (PFEE_PFLASH_SUPPORT == STD_ON)    
                    /*In case PFEE_PFLASH_SUPPORT, Actual Fls Write when WriteDataBlockTrailer.
                    If return value of WriteDataBlockTrailer API is Not OK, Just Return Fail
                    */         
                    mem_ret = PMEMIF_JOB_FAILED;
                    eJob = PFEE_JOB_DONE;      
#else
                    /*In case Not PFEE_PFLASH_SUPPORT, Actual Fls Write when write header/data/trailer.
                    So If return value of WriteDataBlockTrailer API is Not OK, Try again on Next Partition
                    */
                    mem_ret = PMEMIF_JOB_PENDING;
                    eJob = PFEE_JOB_WRITE_FAIL;
#endif
                }                
            }            
#if (PFEE_PFLASH_SUPPORT == STD_ON)             
        }        
#endif        
    }
#if (PFEE_PFLASH_SUPPORT == STD_OFF)        
    else if(PMEMIF_JOB_PENDING != mem_ret)
    {
        mem_ret = PMEMIF_JOB_PENDING;
        eJob = PFEE_JOB_WRITE_FAIL;
    }
    else
    {
        /* No Operation */
        (void)0; /*CWE 1071*/
    }   
#endif    
    PFee_eJob = eJob; 
    return mem_ret;
}

/*******************************************************************************
** Function Name        : Pfee_Sch_JOB_WRITE_DONE                             **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Check Fls write results. Transition to a state of   **
**                        failure.                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : PMemIf_JobResultType                                 **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_eJob,                  **
**                        Function(s) invoked   : Fee_Logic_Get_FlsJobResult  **  
**                                                Fee_Logic_WriteBlockDone    **
*******************************************************************************/
static PMemIf_JobResultType Pfee_Sch_JOB_WRITE_DONE(void)
{
    PMemIf_JobResultType mem_ret = PMEMIF_JOB_FAILED;
    
    mem_ret = Fee_Logic_Get_FlsJobResult();
    
    if(PMEMIF_JOB_OK == mem_ret)
    {
        Fee_Logic_WriteBlockDone();
        mem_ret = PMEMIF_JOB_OK;
        PFee_eJob = PFEE_JOB_DONE; 
    }
    else if(PMEMIF_JOB_PENDING != mem_ret)
    {
        mem_ret = PMEMIF_JOB_PENDING;
        PFee_eJob = PFEE_JOB_WRITE_FAIL;
    }
    else
    {
        /* No Operation */
        (void)0; /*CWE 1071*/
    }   
    
    return mem_ret;
}

/*******************************************************************************
** Function Name        : Pfee_Sch_JOB_WRITE_FAIL                             **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Transition to a state of Swap Process.              **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : PMemIf_JobResultType                                 **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_eJob,                  **
**                                                u8PartitionSwapTryCnt       **
*******************************************************************************/
static PMemIf_JobResultType Pfee_Sch_JOB_WRITE_FAIL(void)
{
    PMemIf_JobResultType mem_ret = PMEMIF_JOB_FAILED;    

    /*Although the three states of Erase-Mng Write-Data Block are distinguished, 
      if the waste value is written during the Data Block Write(reset while write), 
      Swap must be done unconditionally because there is no Blank Check API.*/    
    mem_ret = PMEMIF_JOB_PENDING;
    u8PartitionSwapTryCnt = PFEE_ZERO;
    PFee_eJob = PFEE_JOB_WRITE_SWAP_ERASE;         
    
    return mem_ret;
}

/*******************************************************************************
** Function Name        : Pfee_Sch_JOB_WRITE_SWAP_ERASE                       **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Check the number of partition swap attempts to      **
**                        derive the next partition                           **
**                         are the same).                                     **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : PMemIf_JobResultType                                 **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_eJob, u8ActPartitionId **
**                                                u8PartitionSwapTryCnt       **
**                                                u8SwapPartitionId,          **
**                        Function(s) invoked   : Fee_Logic_GetCurrentPatition**  
**                                                Fee_Logic_GetNextPatition   **
**                                                Fee_Logic_PartitionErase    **
*******************************************************************************/
static PMemIf_JobResultType Pfee_Sch_JOB_WRITE_SWAP_ERASE(void)
{
    PMemIf_JobResultType mem_ret = PMEMIF_JOB_FAILED;
    Std_ReturnType std_ret = E_NOT_OK;

    if(PFEE_ZERO == u8PartitionSwapTryCnt)
    {           
        std_ret = Fee_Logic_GetMngStatus();
        if(E_OK == std_ret) 
        {
            u8ActPartitionId =  Fee_Logic_GetCurrentPatition();  
            u8SwapPartitionId = Fee_Logic_GetNextPatition(u8ActPartitionId);
        }
        else
        {
            u8SwapPartitionId = PFEE_ZERO;
            u8ActPartitionId = 0xFFU;
        }
    }
    else
    {
        u8SwapPartitionId = Fee_Logic_GetNextPatition(u8SwapPartitionId);
    }
    
    if(PFEE_NUMBER_OF_PARTITIONS > (u8PartitionSwapTryCnt +PFEE_ONE))
    {
        std_ret = Fee_Logic_PartitionErase(u8SwapPartitionId);
        if(E_OK == std_ret)
        {            
            /* Success, Wait for the results */
            PFee_eJob = PFEE_JOB_WRITE_SWAP_MNG; 
        }       
        else
        {            
            /* Fail, Try to erase it to the next partition. */
            PFee_eJob = PFEE_JOB_WRITE_SWAP_ERASE; 
        } 
        mem_ret = PMEMIF_JOB_PENDING;
        u8PartitionSwapTryCnt = u8PartitionSwapTryCnt + PFEE_ONE;
    }
    else
    {        
        PFee_eJob = PFEE_JOB_DONE;
    }
    
    return mem_ret;
}

/*******************************************************************************
** Function Name        : Pfee_Sch_JOB_WRITE_SWAP_MNG                         **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Check the Erase result and write the Manager area in**
**                        the partition.                                      **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : PMemIf_JobResultType                                 **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_eJob                   **
**                        Function(s) invoked   : Fee_Logic_Get_FlsJobResult  **  
**                                      Fee_Logic_SwapNextPartitionMngWrite   **
*******************************************************************************/
static PMemIf_JobResultType Pfee_Sch_JOB_WRITE_SWAP_MNG(void)
{
    PMemIf_JobResultType mem_ret = PMEMIF_JOB_FAILED;    
    Std_ReturnType std_ret = E_NOT_OK;
    
    mem_ret = Fee_Logic_Get_FlsJobResult();
    
    /* Erase Success! */
    if(PMEMIF_JOB_OK == mem_ret)
    {
        std_ret = Fee_Logic_SwapNextPartitionMngWrite();        
        if(E_OK == std_ret)
        {
            mem_ret = PMEMIF_JOB_PENDING;
            PFee_eJob = PFEE_JOB_WRITE_SWAP_DONE; 
        }
        else
        {
            mem_ret = PMEMIF_JOB_FAILED;
            PFee_eJob = PFEE_JOB_DONE;            
        }
    }
    /* Erase Fail, Try to erase it to the next partition. */
    else if(PMEMIF_JOB_PENDING != mem_ret)
    {
        mem_ret = PMEMIF_JOB_PENDING;
        PFee_eJob = PFEE_JOB_WRITE_SWAP_ERASE;
    }
    else
    {
        /* No Operation */
        (void)0; /*CWE 1071*/
    } 
    return mem_ret;
}

/*******************************************************************************
** Function Name        : Pfee_Sch_JOB_WRITE_SWAP_DONE                        **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : If the management area writing is successful, the   **
**                        requested write operation is performed by changing  **
**                        to the Write State.                                 **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : PMemIf_JobResultType                                 **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_eJob                   **
**                        Function(s) invoked   : Fee_Logic_Get_FlsJobResult  **  
**                                             Fee_Logic_SwapNextPartitionDone**
*******************************************************************************/
static PMemIf_JobResultType Pfee_Sch_JOB_WRITE_SWAP_DONE(void)
{
    PMemIf_JobResultType mem_ret = PMEMIF_JOB_FAILED;
        
    mem_ret = Fee_Logic_Get_FlsJobResult();    
    
    /* Mng Write Success! */
    if(PMEMIF_JOB_OK == mem_ret)
    {
        Fee_Logic_SwapNextPartitionDone();        
        /* Attempt to write to a swapped partition */
        mem_ret = PMEMIF_JOB_PENDING;
        PFee_eJob = PFEE_JOB_WRITE; 

        (void)u8ActPartitionId;
        (void)u8SwapPartitionId;
    }
    /* Mng Write Fail, Retry Swap Next Partition */
    else if(PMEMIF_JOB_PENDING != mem_ret)
    {
        mem_ret = PMEMIF_JOB_PENDING;       
        PFee_eJob = PFEE_JOB_WRITE_SWAP_ERASE;
    }
    else
    {
        /* No Operation */
        (void)0; /*CWE 1071*/
    } 
    
    return mem_ret;
}

/*******************************************************************************
** Function Name        : Pfee_Sch_JOB_INIT_SCAN                              **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : Scan Mng, Data Block                                **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : PMemIf_JobResultType                                 **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    : PFee_eJob, PFee_eModuleStatus**
**                        Function(s) invoked   : Fee_Logic_Init              **  
*******************************************************************************/
static PMemIf_JobResultType Pfee_Sch_JOB_INIT_SCAN(void)
{
    PMemIf_JobResultType mem_ret = PMEMIF_JOB_FAILED;    
    Std_ReturnType std_ret = E_NOT_OK;

    std_ret = Fee_Logic_Init(&Pfee_Cfg);

    PFee_eJob = PFEE_JOB_DONE; 
    
    if(E_OK == std_ret)
    {        
        mem_ret = PMEMIF_JOB_OK;  
        PFee_eModuleStatus = PMEMIF_IDLE;               
    }
    else
    {        
        mem_ret = PMEMIF_JOB_FAILED;
        PFee_eModuleStatus = PMEMIF_UNINIT;
    }  
    return mem_ret;
}

/*******************************************************************************
** Function Name        : Pfee_Sch_JOB_DONE                                   **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : idle function of Job done state                     **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : PMemIf_JobResultType                                 **
**                                                                            **
** Preconditions        : N/A                                                 **
**                                                                            **
** Remarks              : Global Variable(s)    :                             **
**                        Function(s) invoked   :                             **  
*******************************************************************************/
static PMemIf_JobResultType Pfee_Sch_JOB_DONE(void)
{
    PMemIf_JobResultType mem_ret = PMEMIF_JOB_OK;
    (void)mem_ret;
    return mem_ret;
}

/*******************************************************************************
** Function Name        : Pfee_MainFunction                                   **
**                                                                            **
** Service ID           : 0x12                                                **
**                                                                            **
** Description          : Service to handle the requested read / write / erase** 
**                        jobs and the internal management operations.        **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : ConfigPtr-Pointer to the selected configuration set.**
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The PFEE module’s environment shall not call the    **  
**                        function Pfee_Init during a running operation of    **
**                        the PFEE module.                                    **
**                                                                            **
** Remarks              : Global Variable(s)     : PFee_eJobResult, PFee_eJob **
**                                                 PFee_eModuleStatus         **
**                        Function(s) invoked    : Pfee_JobSchedule           **
*******************************************************************************/
void Pfee_MainFunction(void)
{
    if (PMEMIF_JOB_PENDING == PFee_eJobResult)
    {
        if(PFEE_JOB_MAX > PFee_eJob)
        {
            PFee_eJobResult = Pfee_JobSchedule();                
        }

        if (PMEMIF_JOB_PENDING == PFee_eJobResult)
        {
            /* Nothing to do */
            (void)0; /*CWE 1071*/
        }        
        else if (PMEMIF_JOB_OK == PFee_eJobResult)
        {
            PFee_eModuleStatus = PMEMIF_IDLE;
            /* Call job end notification function */
            PFEE_NVM_JOB_END_NOTIFICATION
        }
        else
        {
            if(PMEMIF_UNINIT != PFee_eModuleStatus)
            {
                PFee_eModuleStatus = PMEMIF_IDLE;
            }
            /* Call job error notification function */
            PFEE_NVM_JOB_ERROR_NOTIFICATION
        }
    }
}

#define MEM_76_PFLS_STOP_SEC_CODE
#include MEMMAPFILE
/*******************************************************************************
**                             End of File                                    **
*******************************************************************************/
