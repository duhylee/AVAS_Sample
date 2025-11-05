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
**  SRC-MODULE: Pfee_ExtIf.h                                                  **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : P-Fee Driver                                                  **
**                                                                            **
**  PURPOSE   : External Reference for FLS API                                **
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
** 1.0.0    24-07-2024    LMT          CP44-10815                             **
*******************************************************************************/
#ifndef PFEE_EXTIF_H
#define PFEE_EXTIF_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Pfee_Features.h"
#if (PFEE_DEV_PFLS_STUB == STD_OFF)    
    #if (PFEE_MEM_76_PFLS_INTERFACE == STD_ON)
        #include "Mem_76_Pfls.h"
        #include "SchM_Mem_76_Pfls.h"
    #else
        #include "FlsIf.h"
    #endif    
#endif

/*******************************************************************************
**                      Version Information                                   **
*******************************************************************************/

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/
#if (PFEE_DEV_PFLS_STUB == STD_OFF)
    #if (PFEE_MEM_76_PFLS_INTERFACE == STD_ON)
        #define pFLS_ERASE_API           Mem_76_Pfls_Erase
        #define pFLS_READ_API            Mem_76_Pfls_Read
        #define pFLS_WRITE_API           Mem_76_Pfls_Write
        #define pFLS_GET_JOB_RESULT_API  Mem_76_Pfls_GetJobResult
        #define PFEE_ENTER_CRITICAL_SECTION SchM_Enter_Mem_76_Pfls_CRITICAL_SECTION();
        #define PFEE_EXTI_CRITICAL_SECTION  SchM_Exit_Mem_76_Pfls_CRITICAL_SECTION();

        #define PFEE_MEMCPY(dst, src, size)  (memcpy((dst), (src), (size)))
        #define PFEE_MEMSET(dst, src, size)  (memset((dst), (src), (size)))
    #else
        #define pFLS_ERASE_API            FlsIf_Erase
        #define pFLS_READ_API             FlsIf_Read
        #define pFLS_WRITE_API            FlsIf_Write
        #define pFLS_GET_JOB_RESULT_API   FlsIf_GetJobResult
        #define PFEE_ENTER_CRITICAL_SECTION 
        #define PFEE_EXTI_CRITICAL_SECTION          

        #define PFEE_MEMCPY(dst, src, size)  (Util_Memcpy((dst), (src), (size)))
        #define PFEE_MEMSET(dst, src, size)  (Util_Memset((dst), (src), (size)))

        typedef FlsIf_JobResultType MemDrv_JobResultType;

        #define MEM_JOB_OK          FLSIF_JOB_OK
        #define MEM_JOB_PENDING     FLSIF_JOB_PENDING
        #define MEM_JOB_FAILED      FLSIF_JOB_FAILED
        #define MEM_INCONSISTENT    FLSIF_INCONSISTENT       
        #define MEM_ECC_UNCORRECTED FLSIF_ECC_UNCORRECTED
        #define MEM_ECC_CORRECTED   FLSIF_ECC_CORRECTED        
    #endif
#else
  extern Std_ReturnType Mem_76_Pfls_Erase_Stub(\
    VAR(Mem_76_Pfls_InstanceIdType, AUTOMATIC) instanceId, \
    VAR(Mem_76_Pfls_AddressType, AUTOMATIC) targetAddress, \
    VAR(Mem_76_Pfls_LengthType, AUTOMATIC) length);
  extern FUNC(Std_ReturnType, MEM_76_PFLS_CODE) Mem_76_Pfls_Read_Stub(\
    VAR(Mem_76_Pfls_InstanceIdType, AUTOMATIC) instanceId, \
    VAR(Mem_76_Pfls_AddressType, AUTOMATIC) sourceAddress, \
    P2VAR(Mem_76_Pfls_DataType, AUTOMATIC, MEM_76_PFLS_APPL_DATA) destinationDataPtr, \
    VAR(Mem_76_Pfls_LengthType, AUTOMATIC) length);
  extern FUNC(Std_ReturnType, MEM_76_PFLS_CODE) Mem_76_Pfls_Write_Stub(\
    VAR(Mem_76_Pfls_InstanceIdType, AUTOMATIC) instanceId, \
    VAR(Mem_76_Pfls_AddressType, AUTOMATIC) targetAddress, \
    P2CONST(Mem_76_Pfls_DataType, AUTOMATIC, MEM_76_PFLS_APPL_CONST) sourceDataPtr, \
    VAR(Mem_76_Pfls_LengthType, AUTOMATIC) length);
  extern FUNC(Mem_76_Pfls_JobResultType, MEM_76_PFLS_CODE) Mem_76_Pfls_GetJobResult_Stub(\
    VAR(Mem_76_Pfls_InstanceIdType, AUTOMATIC) instanceId);

    #define pFLS_ERASE_API           Mem_76_Pfls_Erase_Stub
    #define pFLS_READ_API            Mem_76_Pfls_Read_Stub
    #define pFLS_WRITE_API           Mem_76_Pfls_Write_Stub
    #define pFLS_GET_JOB_RESULT_API  Mem_76_Pfls_GetJobResult_Stub

    #define PFEE_ENTER_CRITICAL_SECTION 
    #define PFEE_EXTI_CRITICAL_SECTION  
#endif

#endif /* PFEE_EXTIF_H */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/

