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
**  SRC-MODULE: Pfee.h                                                     **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : P-Fee Driver                                                  **
**                                                                            **
**  PURPOSE   : Provision of declaration of APIs                              **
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

#ifndef PFEE_H
#define PFEE_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Pfee_Cfg.h"

/*******************************************************************************
**                      Version Information                                   **
*******************************************************************************/
#define PFEE_SW_MAJOR_VERSION             1
#define PFEE_SW_MINOR_VERSION             0
#define PFEE_SW_PATCH_VERSION             0

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/

/* AUTOSAR module vendor identification */
#define PFEE_VENDOR_ID            0

/* AUTOSAR module identification */
#define PFEE_MODULE_ID            21

 /* AUTOSAR module instance identification */
#define PFEE_INSTANCE_ID          0U

#define PFEE_CRITICAL_SECTION_ENTER
#define PFEE_CRITICAL_SECTION_EXIT

/*******************************************************************************
**                      Function Prototypes                                   **
*******************************************************************************/
#define MEM_76_PFLS_START_SEC_CODE
#include MEMMAPFILE

extern void Pfee_Init(const Pfee_ConfigType *ConfigPtr);
extern Std_ReturnType Pfee_Read(uint16 BlockNumber, uint16 BlockOffset, uint8 *DataBufferPtr, uint16 Length);
extern Std_ReturnType Pfee_Write(uint16 BlockNumber, const uint8 *DataBufferPtr);
#if (PFEE_CANCEL_SUPPORT == STD_ON) 
    extern void Pfee_Cancel(void);
#endif
extern PMemIf_StatusType Pfee_GetStatus(void);
extern PMemIf_JobResultType Pfee_GetJobResult(void);
extern void Pfee_GetVersionInfo(Std_VersionInfoType *VersionInfoPtr);
extern void Pfee_MainFunction(void);

#define MEM_76_PFLS_STOP_SEC_CODE
#include MEMMAPFILE

#endif /* PFEE_H */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
