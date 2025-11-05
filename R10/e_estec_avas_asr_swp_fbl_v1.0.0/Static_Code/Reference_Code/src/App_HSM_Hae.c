/*******************************************************************************
**                                                                            **
**  (C) 2017 HYUNDAI AUTRON Co., Ltd.                                         **
**  Confidential Proprietary Information. Distribution Limited.               **
**  Do Not Copy Without Prior Permission                                      **
**                                                                            **
**  SRC-MODULE: App_HSM_Hae.c                                                 **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : Hsm (Hardware Security Module)                                **
**                                                                            **
**  PURPOSE   : Implementation file for HSM                                   **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: no                                           **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date          By           Description                           **
********************************************************************************
** 1.0.0     22-Jun-2020   JaeHyun      Redmine #22362                        **

*******************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "App_HSM_Hae.h"
#include "Hsm_HostAPI.h"
#include "Os.h"
/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
void UserCallout_HsmDriverInit(void);


TASK(OsTask_BSW_HSM_Init)
{
  /* initialize HSM driver */
  UserCallout_HsmDriverInit();

  (void)TerminateTask();
}

void UserCallout_HsmDriverInit(void)
{
  Std_ReturnType LddRT = E_OK;

  if (LddRT == E_OK)
  {
	LddRT = HSM_DriverInitialize();
  }

  if (LddRT != E_OK)
  {
    /*HSM initialize Fail*/
  }
}

#if HWRESOURCE_VENDOR(HWRESOURCE_CYPRESS)
#if ((defined(HWRESOURCE_CYT2BXX)) && HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX))
/*CYT2BX Serise : You must configure the only IPC4 to Ecud_Os.arxml */
ISR(Hsm_Isr_Vector_4_Cat2)
{
  HSM_IrqHandler();
}
#elif ((defined(HWRESOURCE_CYT4BXX)) && HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX))
/*CYT4BX Serise : You must configure the only IPC6 to Ecud_Os.arxml */
ISR(Hsm_Isr_Vector_3_Cat2)
{
  HSM_IrqHandler();
}
#elif ((defined(HWRESOURCE_CYT3BXX)) && HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX))
/*CYT4BX Serise : You must configure the only IPC6 to Ecud_Os.arxml */
ISR(Hsm_Isr_Vector_3_Cat2)
{
  HSM_IrqHandler();
}
#elif ((defined(HWRESOURCE_CYT6BXX)) && HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX))
/* CYT6BX Serise : You must configure the only IPC14 to Ecud_Os.arxml */
ISR(Hsm_Isr_Vector_14_Cat2)
{
  HSM_IrqHandler();
}
#endif
#endif /* HWRESOURCE_VENDOR(HWRESOURCE_CYPRESS) */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
