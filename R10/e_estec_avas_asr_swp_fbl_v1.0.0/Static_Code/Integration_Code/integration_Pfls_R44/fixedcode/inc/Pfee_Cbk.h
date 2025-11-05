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
**  SRC-MODULE: Pfee_Cbk.h                                                    **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : P-Fee Driver                                                  **
**                                                                            **
**  PURPOSE   : Provision of Fee Notification Function for Fls                **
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

#ifndef PFEE_CBK_H
#define PFEE_CBK_H

/*******************************************************************************
**                      Function Prototypes                                   **
*******************************************************************************/
#if (PFEE_NOTIFICATION_SUPPORT == STD_ON)
    #define MEM_76_PFLS_START_SEC_CODE
    #include MEMMAPFILE

    extern void Pfee_JobEndNotification(void);
    extern void Pfee_JobErrorNotification(void);

    #define MEM_76_PFLS_STOP_SEC_CODE
    #include MEMMAPFILE
#endif

#endif /* _PFEE_CBK_H_ */
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/

