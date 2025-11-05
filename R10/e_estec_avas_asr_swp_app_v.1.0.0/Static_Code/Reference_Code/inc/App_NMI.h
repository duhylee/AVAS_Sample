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

#if (HWRESOURCE_FAMILY(HWRESOURCE_S32K31X))
#define MC_ME_CTL_KEY            0x00005AF0u
#define MC_ME_CTL_INVERTED_KEY   0x0000A50Fu
#endif

#if (HWRESOURCE_FAMILY(HWRESOURCE_TC33X)||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC35X)||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC36X)||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC37X)||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC38X)||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC39X))
/* Macros for ENDINIT protection */
#define APP_MCAL_ENDINIT_WDT_PWD_INV                   (0x3FU)
#define APP_MCAL_ENDINIT_WDT_PWD_MASK                  (0x0000FFFCU)
/* Macros for Peripheral ENDINIT protection */
#define APP_MCAL_PER_ENDINIT_PROTECTED                 (0x1U)
#define APP_MCAL_PER_ENDINIT_WDT_TIMER_REL             (0xFFFC0000U)
/* Macros for SW Reset */
#define SW_RESET_REQUEST                               (0x2U)
#endif

#if (HWRESOURCE_FAMILY(HWRESOURCE_TC33X)||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC35X)||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC36X)||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC37X)||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC38X)||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC39X))
extern Os_Size_T *lc_ub_pspr0;       /* PSPR0 begin */
extern Os_Size_T *lc_ue_pspr0;       /* PSPR0 end */
extern Os_Size_T *lc_ub_dspr0;       /* DSPR0 begin */
extern Os_Size_T *lc_ue_dspr0;       /* DSPR0 end */
extern Os_Size_T *lc_ub_dlmu0;       /* DLMU0 begin */
extern Os_Size_T *lc_ue_dlmu0;       /* DLMU0 end */
#if (HWRESOURCE_FAMILY(HWRESOURCE_TC36X)||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC37X)||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC38X)||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC39X))
extern Os_Size_T *lc_ub_pspr1;       /* PSPR1 begin */
extern Os_Size_T *lc_ue_pspr1;       /* PSPR1 end */
extern Os_Size_T *lc_ub_dspr1;       /* DSPR1 begin */
extern Os_Size_T *lc_ue_dspr1;       /* DSPR1 end */
extern Os_Size_T *lc_ub_dlmu1;       /* DLMU1 begin */
extern Os_Size_T *lc_ue_dlmu1;       /* DLMU1 end */
#endif
#if (HWRESOURCE_FAMILY(HWRESOURCE_TC37X)||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC38X)||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC39X))
extern Os_Size_T *lc_ub_pspr2;       /* PSPR2 begin */
extern Os_Size_T *lc_ue_pspr2;       /* PSPR2 end */
extern Os_Size_T *lc_ub_dspr2;       /* DSPR2 begin */
extern Os_Size_T *lc_ue_dspr2;       /* DSPR2 end */
extern Os_Size_T *lc_ub_dlmu2;       /* DLMU2 begin */
extern Os_Size_T *lc_ue_dlmu2;       /* DLMU2 end */
#endif
#if (HWRESOURCE_FAMILY(HWRESOURCE_TC38X)||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC39X))
extern Os_Size_T *lc_ub_pspr3;       /* PSPR3 begin */
extern Os_Size_T *lc_ue_pspr3;       /* PSPR3 end */
extern Os_Size_T *lc_ub_dspr3;       /* DSPR3 begin */
extern Os_Size_T *lc_ue_dspr3;       /* DSPR3 end */
extern Os_Size_T *lc_ub_dlmu3;       /* DLMU3 begin */
extern Os_Size_T *lc_ue_dlmu3;       /* DLMU3 end */
#endif
#if (HWRESOURCE_FAMILY(HWRESOURCE_TC39X))
extern Os_Size_T *lc_ub_pspr4;       /* PSPR4 begin */
extern Os_Size_T *lc_ue_pspr4;       /* PSPR4 end */
extern Os_Size_T *lc_ub_dspr4;       /* DSPR4 begin */
extern Os_Size_T *lc_ue_dspr4;       /* DSPR4 end */
extern Os_Size_T *lc_ub_dlmu4;       /* DLMU4 begin */
extern Os_Size_T *lc_ue_dlmu4;       /* DLMU4 end */
extern Os_Size_T *lc_ub_pspr5;       /* PSPR5 begin */
extern Os_Size_T *lc_ue_pspr5;       /* PSPR5 end */
extern Os_Size_T *lc_ub_dspr5;       /* DSPR5 begin */
extern Os_Size_T *lc_ue_dspr5;       /* DSPR5 end */
extern Os_Size_T *lc_ub_dlmu5;       /* DLMU5 begin */
extern Os_Size_T *lc_ue_dlmu5;       /* DLMU5 end */
#endif
#if (HWRESOURCE_FAMILY(HWRESOURCE_TC38X)||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC39X))
extern Os_Size_T *lc_ub_lmuram0;       /* LMURAM0 begin */
extern Os_Size_T *lc_ue_lmuram0;       /* LMURAM0 end */
#endif
#if (HWRESOURCE_FAMILY(HWRESOURCE_TC39X))
extern Os_Size_T *lc_ub_lmuram1;       /* LMURAM1 begin */
extern Os_Size_T *lc_ue_lmuram1;       /* LMURAM1 end */
extern Os_Size_T *lc_ub_lmuram2;       /* LMURAM2 begin */
extern Os_Size_T *lc_ue_lmuram2;       /* LMURAM2 end */
#endif
#endif

#if(HWRESOURCE_FAMILY(HWRESOURCE_RH850U2AX))
/* Software Application Reset Assertion Register */
#define OSIMP_SWARESA             (*((volatile uint32 *)0xFF988410U))
/* Software System Reset Assertion Register */
#define OSIMP_SWSRESA             (*((volatile uint32 *)0xFF98840CU))
/* Reset Controller Register Key Code Protection Register 0 */
#define OSIMP_RESKCPROT0          (*((volatile uint32 *)0xFF980F00U))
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

#if (HWRESOURCE_FAMILY(HWRESOURCE_TC33X)||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC35X)||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC36X)||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC37X)||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC38X)||\
     HWRESOURCE_FAMILY(HWRESOURCE_TC39X))
static inline FUNC(void, OS_CODE) App_InitRAM(Os_Size_T *Start, Os_Size_T *End);
#endif

#if(HWRESOURCE_FAMILY(HWRESOURCE_RH850U2AX))
FUNC(void, OS_CALLOUT_CODE) Os_CallBackFEInterrupt(void);
#endif

#endif /* APP_NMI_H */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
