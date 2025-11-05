/*******************************************************************************
**                            HYUNDAI MOTORS GROUP                            **
**                                                                            **
**                            All rights reserved                             **
**                                                                            **
**            You can NOT use this sample code for Product Release            **
*******************************************************************************/

#ifndef APP_NMI_H
#define APP_NMI_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "HwResource.h"
#include "Os_PortTypes.h"
/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/
#if ((HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX))||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX))||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX))||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX)))
#define OSIMP_FAULT_FLASHC_MAIN_NC_ECC     0x80000032u
#define OSIMP_FAULT_RAMC0_NC_ECC           0x8000003Bu
#define OSIMP_FAULT_RAMC1_NC_ECC           0x8000003Du
/* for CYT4BF, CYT6BJ */
#define OSIMP_FAULT_RAMC2_NC_ECC           0x8000003Du
/* for CYT4BB, CYT4BF, CYT6BJ */
#define OSIMP_FAULT_CM7_0_TCM_NC_ECC       0x80000039u
#define OSIMP_FAULT_CM7_1_TCM_NC_ECC       0x80000011u
/* for CYT6BJ */
#define OSIMP_FAULT_CM7_2_TCM_NC_ECC       0x80000017u
#define OSIMP_FAULT_CM7_3_TCM_NC_ECC       0x80000043u
#endif

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
extern FUNC(void, OS_CODE) Os_CallBackNMInterrupt(void);

static inline FUNC(void, OS_CODE) App_ResetMCU(void);
static inline FUNC(Std_ReturnType, OS_COCE) App_CheckRamEccStatus(void);
static inline FUNC(Std_ReturnType, OS_COCE) App_CheckPFlashEccStatus(void);

#if ((HWRESOURCE_FAMILY(HWRESOURCE_CYT2BXX))||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT3BXX))||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT4BXX))||\
     (HWRESOURCE_FAMILY(HWRESOURCE_CYT6BXX)))
extern FUNC(void, OSIMP_CODE) OsImp_ResetMCU(void);
#endif

#endif /* APP_NMI_H */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
