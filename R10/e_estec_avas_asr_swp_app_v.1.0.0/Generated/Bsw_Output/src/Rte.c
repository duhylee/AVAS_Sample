/*******************************************************************************
**                           HYUNDAI AUTOEVER Corp.                           **
********************************************************************************
** (C) 2021 HYUNDAI AUTOEVER Corp.                                            **
** Confidential Proprietary Information. Distribution Limited.                **
** This source code is permitted to be used only in projects contracted       **
** with Hyundai Autoever, and any other use is prohibited.                    **
** If you use it for other purposes or change the source code,                **
** you may take legal responsibility.                                         **
** In this case, There is no warranty and technical support.                  **
********************************************************************************
**  Module Name : RTE                                                         **
**                                                                            **
**  File Name : Rte.c                                                         **
**                                                                            **
**  Generated On : The time-stamp is removed
**                                                                            **
**  Generated from :                                                          **
**  Configuration\Definition\Os_ECU_Configuration_PDF_CYT3BB.arxml            **
**  Configuration\Ecu\ECUCD_EcucValueCollection.arxml                         **
**  Configuration\Ecu\Ecud_BswM.arxml                                         **
**  Configuration\Ecu\Ecud_CanCM.arxml                                        **
**  Configuration\Ecu\Ecud_CanIf.arxml                                        **
**  Configuration\Ecu\Ecud_CanNm.arxml                                        **
**  Configuration\Ecu\Ecud_CanSM.arxml                                        **
**  Configuration\Ecu\Ecud_CanTp.arxml                                        **
**  Configuration\Ecu\Ecud_CanTrcv.arxml                                      **
**  Configuration\Ecu\Ecud_Com.arxml                                          **
**  Configuration\Ecu\Ecud_ComM.arxml                                         **
**  Configuration\Ecu\Ecud_ComXf.arxml                                        **
**  Configuration\Ecu\Ecud_Crc.arxml                                          **
**  Configuration\Ecu\Ecud_CryIf.arxml                                        **
**  Configuration\Ecu\Ecud_Crypto_76_HaeModule.arxml                          **
**  Configuration\Ecu\Ecud_Csm.arxml                                          **
**  Configuration\Ecu\Ecud_Dcm.arxml                                          **
**  Configuration\Ecu\Ecud_Dem.arxml                                          **
**  Configuration\Ecu\Ecud_Det.arxml                                          **
**  Configuration\Ecu\Ecud_E2EXf.arxml                                        **
**  Configuration\Ecu\Ecud_EcuC.arxml                                         **
**  Configuration\Ecu\Ecud_EcuM.arxml                                         **
**  Configuration\Ecu\Ecud_FiM.arxml                                          **
**  Configuration\Ecu\Ecud_Fota.arxml                                         **
**  Configuration\Ecu\Ecud_HwResource.arxml                                   **
**  Configuration\Ecu\Ecud_IoHwAb.arxml                                       **
**  Configuration\Ecu\Ecud_KeyM.arxml                                         **
**  Configuration\Ecu\Ecud_MemIf.arxml                                        **
**  Configuration\Ecu\Ecud_Mem_76_Pfls.arxml                                  **
**  Configuration\Ecu\Ecud_Nm.arxml                                           **
**  Configuration\Ecu\Ecud_NvM.arxml                                          **
**  Configuration\Ecu\Ecud_Os.arxml                                           **
**  Configuration\Ecu\Ecud_OsImp.arxml                                        **
**  Configuration\Ecu\Ecud_PduR.arxml                                         **
**  Configuration\Ecu\Ecud_Rte.arxml                                          **
**  Configuration\Ecu\Ecud_WdgIf.arxml                                        **
**  Configuration\Ecu\Ecud_WdgM.arxml                                         **
**  Configuration\Ecu\Mcal\Ecud_Adc.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Can.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Dio.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Fee.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Fls.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Gpt.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Icu.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Mcu.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Port.arxml                                    **
**  Configuration\Ecu\Mcal\Ecud_Pwm.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Resource.arxml                                **
**  Configuration\Ecu\Mcal\Ecud_Spi.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Wdg.arxml                                     **
**  Configuration\System\Bswmd\Bswmd_Adc.arxml                                **
**  Configuration\System\Bswmd\Bswmd_BswM.arxml                               **
**  Configuration\System\Bswmd\Bswmd_Can.arxml                                **
**  Configuration\System\Bswmd\Bswmd_ComXf.arxml                              **
**  Configuration\System\Bswmd\Bswmd_DataLog.arxml                            **
**  Configuration\System\Bswmd\Bswmd_Dio.arxml                                **
**  Configuration\System\Bswmd\Bswmd_E2EXf.arxml                              **
**  Configuration\System\Bswmd\Bswmd_Fee.arxml                                **
**  Configuration\System\Bswmd\Bswmd_Fls.arxml                                **
**  Configuration\System\Bswmd\Bswmd_Gpt.arxml                                **
**  Configuration\System\Bswmd\Bswmd_Icu.arxml                                **
**  Configuration\System\Bswmd\Bswmd_Mcu.arxml                                **
**  Configuration\System\Bswmd\Bswmd_Port.arxml                               **
**  Configuration\System\Bswmd\Bswmd_Pwm.arxml                                **
**  Configuration\System\Bswmd\Bswmd_Spi.arxml                                **
**  Configuration\System\Bswmd\Bswmd_Wdg.arxml                                **
**  Configuration\System\Composition\EcuExtract.arxml                         **
**  Configuration\System\DBImport\FD_CAN_1.arxml                              **
**  Configuration\System\DataTypes\AUTOSAR_DataTypes.arxml                    **
**  Configuration\System\DataTypes\CanStack_DataTypes.arxml                   **
**  Configuration\System\DataTypes\ComStack_DataTypes.arxml                   **
**  Configuration\System\Swcd_App\App_Dcm.arxml                               **
**  Configuration\System\Swcd_App\App_Dem.arxml                               **
**  Configuration\System\Swcd_App\App_E2EXf.arxml                             **
**  Configuration\System\Swcd_App\App_Mode.arxml                              **
**  Configuration\System\Swcd_App\App_WdgM.arxml                              **
**  Configuration\System\Swcd_Bsw\MODE_PortInterfaces.arxml                   **
**  Configuration\System\Swcd_Bsw\Swcd_Bsw_BswM.arxml                         **
**  Configuration\System\Swcd_Bsw\Swcd_Bsw_DataLog.arxml                      **
**  Configuration\System\Swcd_Bsw\Swcd_Nml.arxml                              **
**  Configuration\System\Transformer\Transformer.arxml                        **
**  Generated\Bsw_Output\bswmd\Bswmd_CanCM.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_CanIf.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_CanNm.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_CanSM.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_CanTp.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_CanTrcv.arxml                            **
**  Generated\Bsw_Output\bswmd\Bswmd_Com.arxml                                **
**  Generated\Bsw_Output\bswmd\Bswmd_ComM.arxml                               **
**  Generated\Bsw_Output\bswmd\Bswmd_Crc.arxml                                **
**  Generated\Bsw_Output\bswmd\Bswmd_CryIf.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_Crypto_76_HaeModule.arxml                **
**  Generated\Bsw_Output\bswmd\Bswmd_Csm.arxml                                **
**  Generated\Bsw_Output\bswmd\Bswmd_Dcm.arxml                                **
**  Generated\Bsw_Output\bswmd\Bswmd_Dem.arxml                                **
**  Generated\Bsw_Output\bswmd\Bswmd_Det.arxml                                **
**  Generated\Bsw_Output\bswmd\Bswmd_EcuM.arxml                               **
**  Generated\Bsw_Output\bswmd\Bswmd_FiM.arxml                                **
**  Generated\Bsw_Output\bswmd\Bswmd_Fota.arxml                               **
**  Generated\Bsw_Output\bswmd\Bswmd_IoHwAb.arxml                             **
**  Generated\Bsw_Output\bswmd\Bswmd_IpduM.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_KeyM.arxml                               **
**  Generated\Bsw_Output\bswmd\Bswmd_MemIf.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_Mem_76_Pfls.arxml                        **
**  Generated\Bsw_Output\bswmd\Bswmd_Nm.arxml                                 **
**  Generated\Bsw_Output\bswmd\Bswmd_NvM.arxml                                **
**  Generated\Bsw_Output\bswmd\Bswmd_Os.arxml                                 **
**  Generated\Bsw_Output\bswmd\Bswmd_OsImp.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_PduR.arxml                               **
**  Generated\Bsw_Output\bswmd\Bswmd_WdgIf.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_WdgM.arxml                               **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_ComM.arxml                             **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_Csm.arxml                              **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_Dcm.arxml                              **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_Dem.arxml                              **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_Det.arxml                              **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_EcuM.arxml                             **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_FiM.arxml                              **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_Fota.arxml                             **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_IoHwAb.arxml                           **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_KeyM.arxml                             **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_NvM.arxml                              **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_Os.arxml                               **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_WdgM.arxml                             **
**  Static_Code\Modules\EcuM_R44\generator\EcuM_PortInterface.arxml           **
**                                                                            **
**  Generator version : 1.10.1.0                                              **
**                                                                            **
**  NOTE: This is a generated file, Please DO NOT EDIT manually!              **
**                                                                           **/
/******************************************************************************/
/*                              File Inclusions                               */
/******************************************************************************/
#define RTE_ALLOW_CROSS_HEADER_INCLUSION
#include "Com.h"
#include "ComXf.h"
#include "E2EXf.h"
#include "Rte_BswM_Partition_Main.h"
#include "Rte_ComM.h"
#include "Rte_Csm.h"
#include "Rte_DET.h"
#include "Rte_DataLog.h"
#include "Rte_Dcm.h"
#include "Rte_Dem.h"
#include "Rte_EcuM.h"
#include "Rte_FiM.h"
#include "Rte_Fota.h"
#include "Rte_IoHwAb.h"
#include "Rte_KeyM.h"
#include "Rte_Nml.h"
#include "Rte_NvM.h"
#include "Rte_Os_Master.h"
#include "Rte_SWC_AppMode.h"
#include "Rte_SWC_DiagnosticMonitor.h"
#include "Rte_SWC_DiagnosticService.h"
#include "Rte_SWC_E2EXf.h"
#include "Rte_SWC_WdgMTest.h"
#include "Rte_WdgM.h"
#include "SchM_Adc.h"
#include "SchM_BswM.h"
#include "SchM_Can.h"
#include "SchM_CanCM.h"
#include "SchM_CanIf.h"
#include "SchM_CanNm.h"
#include "SchM_CanSM.h"
#include "SchM_CanTp.h"
#include "SchM_CanTrcv.h"
#include "SchM_Com.h"
#include "SchM_ComM.h"
#include "SchM_Crypto_76_HaeModule.h"
#include "SchM_Csm.h"
#include "SchM_DataLog.h"
#include "SchM_Dcm.h"
#include "SchM_Dem.h"
#include "SchM_Det.h"
#include "SchM_Dio.h"
#include "SchM_EcuM.h"
#include "SchM_Fee.h"
#include "SchM_FiM.h"
#include "SchM_Fls.h"
#include "SchM_Fota.h"
#include "SchM_Gpt.h"
#include "SchM_Icu.h"
#include "SchM_IoHwAb.h"
#include "SchM_IpduM.h"
#include "SchM_KeyM.h"
#include "SchM_Mcu.h"
#include "SchM_Mem_76_Pfls.h"
#include "SchM_Nm.h"
#include "SchM_NvM.h"
#include "SchM_OsImp.h"
#include "SchM_PduR.h"
#include "SchM_Port.h"
#include "SchM_Pwm.h"
#include "SchM_Spi.h"
#include "SchM_WdgM.h"
#include "SchM_Wdg_66_IA.h"
#include "Rte_Hook.h"
#include "Rte_Main.h"
#include "Rte_Cbk.h"
#include "Rte_Internal.h"
#include "Rte_User.h"
#include "Rte_Static.h"
#include "Ioc.h"

/******************************************************************************/
/*                          Initialization of Macros                          */
/******************************************************************************/
#define RTE_START_SET_SR_FLAGS_DEFAULTPARTITION

/******************************************************************************/
/*                         RTE Global Variables START                         */
/******************************************************************************/
/* polyspace-begin MISRA-C3:8.9 [Justified:Low] "Variable usage depends on user configuation" */
#define RTE_COMMON_START_SEC_VAR_CLEARED_ASIL_D_8
#include "Rte_MemMap.h"
VAR(uint8, RTE_DATA) Rte_Gu8_InitFlag[4];
#define RTE_COMMON_STOP_SEC_VAR_CLEARED_ASIL_D_8
#include "Rte_MemMap.h"

/* polyspace-end MISRA-C3:8.9 [Justified:Low] "Variable usage depends on user configuation" */
/******************************************************************************/
/*                         RTE Global Variables STOP                          */
/******************************************************************************/

/* polyspace-begin MISRA-C3:5.8 [Justified:Low] "Rte is using 'Data' as common name for input parameter in almost functions." */
/******************************************************************************/
/*                      Generated RTE Internal Functions                      */
/******************************************************************************/
/* Internal API to check whether RTE on the calling core is running or not */
#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLING [Not a defect:Low] "Rte_CheckInitFlag API is called by user configuration in application code according to AUTOSAR spec." */
FUNC(boolean, RTE_CODE) Rte_CheckInitFlag(uint8 FunctionType)
{
  return(Rte_Gu8_InitFlag[FunctionType]);
}
/* polyspace-end CODE-METRIC:CALLING [Not a defect:Low] "Rte_CheckInitFlag API is called by user configuration in application code according to AUTOSAR spec." */
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/******************************************************************************/
/*                        Generated RTE and SchM APIs                         */
/******************************************************************************/

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "SchM_StartTiming API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Not a defect:Low] "SchM_StartTiming API is generated according to user configuration." */
FUNC(void, RTE_CODE) SchM_StartTiming(void)
{
  SchM_StartTimingHook_Start();

    Rte_Gu8_InitFlag[RTE_SCHM_STARTTIMING] = RTE_SET;

    /* Activate Task OsTask_BSW_BG_KeyM_Main: Extended Task */
    SCHMSTARTAPI_M_OSActivateTask(OsTask_BSW_BG_KeyM_Main);

    /* Activate Task OsTask_BSW_BG_Fota_Main: Extended Task */
    SCHMSTARTAPI_M_OSActivateTask(OsTask_BSW_BG_Fota_Main);

    /* Activate Task OsTask_BSW_BG_Crypto_Main: Extended Task */
    SCHMSTARTAPI_M_OSActivateTask(OsTask_BSW_BG_Crypto_Main);

    /* Set Alarm OsAlarm_BSW_10ms */
    SCHMSTARTAPI_M_OSSetRelAlarm(OsAlarm_BSW_10ms, 5U, 10U);

    /* Set Alarm OsAlarm_BSW_100ms */
    SCHMSTARTAPI_M_OSSetRelAlarm(OsAlarm_BSW_100ms, 20U, 100U);

    /* Set Alarm OsAlarm_BSW_BG_Crypto_Main */
    SCHMSTARTAPI_M_OSSetRelAlarm(OsAlarm_BSW_BG_Crypto_Main, 1U, 100U);

    /* Set Alarm OsAlarm_BSW_5ms_Com */
    SCHMSTARTAPI_M_OSSetRelAlarm(OsAlarm_BSW_5ms_Com, 2U, 5U);

    /* Set Alarm OsAlarm_BSW_BG_Fota_Main */
    SCHMSTARTAPI_M_OSSetRelAlarm(OsAlarm_BSW_BG_Fota_Main, 1U, 5U);

    /* Set Alarm OsAlarm_BSW_BG_KeyM_Main */
    SCHMSTARTAPI_M_OSSetRelAlarm(OsAlarm_BSW_BG_KeyM_Main, 1U, 100U);

  SchM_StartTimingHook_Return();

}
/* polyspace-end CODE-METRIC:VG [Not a defect:Low] "SchM_StartTiming API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "SchM_StartTiming API is generated according to user configuration." */
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(void, RTE_CODE) SchM_IntStartPartition_EcucPartition_Main(void)
{

  Rte_MemCpy((void *)&Rte_Gst_ActiveMode_Dcm_DcmApplicationUpdated,(const void *)&Rte_Kdt_Initializer_Gst_ActiveMode_Dcm_DcmApplicationUpdated,(uint32)sizeof(Rte_Gst_ActiveMode_Dcm_DcmApplicationUpdated));
  Rte_MemSet((void *)&Rte_Gun_BitVector_ComM_BswSE_ComM_MainFunction_ComMChannel_FD_CAN_1,(uint8)0U,(uint32)sizeof(Rte_Gun_BitVector_ComM_BswSE_ComM_MainFunction_ComMChannel_FD_CAN_1));
  Rte_MemCpy((void *)&Rte_Gst_ActiveMode_Dcm_DcmSecurityAccess,(const void *)&Rte_Kdt_Initializer_Gst_ActiveMode_Dcm_DcmSecurityAccess,(uint32)sizeof(Rte_Gst_ActiveMode_Dcm_DcmSecurityAccess));
  Rte_MemSet((void *)&Rte_Gun_BitVector_IoHwAb_BswSE_IoHwAb_IOM_10ms,(uint8)0U,(uint32)sizeof(Rte_Gun_BitVector_IoHwAb_BswSE_IoHwAb_IOM_10ms));
  Rte_MemSet((void *)&Rte_Gun_BitVector_KeyM_BswSE_KeyM_MainFunction,(uint8)0U,(uint32)sizeof(Rte_Gun_BitVector_KeyM_BswSE_KeyM_MainFunction));
  Rte_MemSet((void *)&Rte_Gun_BitVector_DataLog_BswSE_DataLog_MainFunction,(uint8)0U,(uint32)sizeof(Rte_Gun_BitVector_DataLog_BswSE_DataLog_MainFunction));
  Rte_MemSet((void *)&Rte_Gun_BitVector_KeyM_BswSE_KeyM_MainBackgroundFunction,(uint8)0U,(uint32)sizeof(Rte_Gun_BitVector_KeyM_BswSE_KeyM_MainBackgroundFunction));
  Rte_MemCpy((void *)&Rte_Gst_ActiveMode_Dcm_DcmDiagnosticSessionControl,(const void *)&Rte_Kdt_Initializer_Gst_ActiveMode_Dcm_DcmDiagnosticSessionControl,(uint32)sizeof(Rte_Gst_ActiveMode_Dcm_DcmDiagnosticSessionControl));
  Rte_MemSet((void *)&Rte_Gun_BitVector_CanCM_BswSE_CanCM_MainFunction,(uint8)0U,(uint32)sizeof(Rte_Gun_BitVector_CanCM_BswSE_CanCM_MainFunction));
  Rte_MemCpy((void *)&Rte_Gst_ActiveMode_Dcm_DcmControlDTCSetting,(const void *)&Rte_Kdt_Initializer_Gst_ActiveMode_Dcm_DcmControlDTCSetting,(uint32)sizeof(Rte_Gst_ActiveMode_Dcm_DcmControlDTCSetting));
  Rte_MemCpy((void *)&Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode,(const void *)&Rte_Kdt_Initializer_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode,(uint32)sizeof(Rte_Gst_ActiveMode_BswM_modeSwitchPort_CurrentMode));
  Rte_MemSet((void *)&Rte_Gun_BitVector_WdgM_BswSE_WdgM_MainFunction,(uint8)0U,(uint32)sizeof(Rte_Gun_BitVector_WdgM_BswSE_WdgM_MainFunction));
  Rte_MemCpy((void *)&Rte_Gst_ActiveMode_Dcm_DcmEcuReset,(const void *)&Rte_Kdt_Initializer_Gst_ActiveMode_Dcm_DcmEcuReset,(uint32)sizeof(Rte_Gst_ActiveMode_Dcm_DcmEcuReset));
  Rte_MemSet((void *)&Rte_Gun_BitVector_Csm_BswSE_Csm_MainFunction,(uint8)0U,(uint32)sizeof(Rte_Gun_BitVector_Csm_BswSE_Csm_MainFunction));
  Rte_MemCpy((void *)&Rte_Gst_ActiveMode_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1,(const void *)&Rte_Kdt_Initializer_Gst_ActiveMode_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1,(uint32)sizeof(Rte_Gst_ActiveMode_Dcm_DcmCommunicationControl_ComMChannel_FD_CAN_1));

  SCHM_MODE_MACHINE_INITIALIZATION_ECUCPARTITION_MAIN();

}
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_NonTrusted_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(void, RTE_CODE) SchM_IntStartPartition_EcucPartition_NonTrusted(void)
{

  SCHM_MODE_MACHINE_INITIALIZATION_ECUCPARTITION_NONTRUSTED();

}
#define RTE_EcucPartition_NonTrusted_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Justified:Low] "SchM_Init API allocates and initializes system resources for the core on which it is called and this is based on user configuration." */
FUNC(void, RTE_CODE) SchM_Init(P2CONST(SchM_ConfigType,AUTOMATIC,RTE_CONST) ConfigPtr)
{
  Std_ReturnType Ldt_ReturnStatus = SCHM_E_OK;

  SchM_InitHook_Start();

  RTE_UNUSED(ConfigPtr);
  SchM_IntStartPartition_EcucPartition_NonTrusted();
  (void)IocWrite_SchMIntStartPartition_EcucPartition_Main(RTE_TRUE);
  Rte_Gu8_InitFlag[RTE_SCHM_INIT] = RTE_SET;

  RTE_UNUSED(Ldt_ReturnStatus);

  SchM_InitHook_Return();
}
/* polyspace-end CODE-METRIC:CALLS [Justified:Low] "SchM_Init API allocates and initializes system resources for the core on which it is called and this is based on user configuration." */
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(void, RTE_CODE) SchM_Start(void)
{
  SchM_StartHook_Start();

  Rte_Gu8_InitFlag[RTE_SCHM_START] = RTE_SET;

  SchM_StartHook_Return();

}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "SchM_Deinit API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Not a defect:Low] "SchM_Deinit API is generated according to user configuration." */
FUNC(void, RTE_CODE) SchM_Deinit(void)
{
  SchM_DeinitHook_Start();

  Rte_Gu8_InitFlag[RTE_SCHM_STARTTIMING] = RTE_CLEAR;
  Rte_Gu8_InitFlag[RTE_SCHM_START] = RTE_CLEAR;
  Rte_Gu8_InitFlag[RTE_SCHM_INIT] = RTE_CLEAR;

  /* Cancel Alarm OsAlarm_BSW_BG_Fota_Main */
  SCHMDEINITAPI_M_OSCancelAlarm(OsAlarm_BSW_BG_Fota_Main);

  /* Cancel Alarm OsAlarm_BSW_BG_KeyM_Main */
  SCHMDEINITAPI_M_OSCancelAlarm(OsAlarm_BSW_BG_KeyM_Main);

  /* Cancel Alarm OsAlarm_BSW_BG_Crypto_Main */
  SCHMDEINITAPI_M_OSCancelAlarm(OsAlarm_BSW_BG_Crypto_Main);

  /* Cancel Alarm OsAlarm_BSW_10ms */
  SCHMDEINITAPI_M_OSCancelAlarm(OsAlarm_BSW_10ms);

  /* Cancel Alarm OsAlarm_BSW_100ms */
  SCHMDEINITAPI_M_OSCancelAlarm(OsAlarm_BSW_100ms);

  /* Cancel Alarm OsAlarm_BSW_5ms_Com */
  SCHMDEINITAPI_M_OSCancelAlarm(OsAlarm_BSW_5ms_Com);

  SchM_DeinitHook_Return();

}
/* polyspace-end CODE-METRIC:VG [Not a defect:Low] "SchM_Deinit API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "SchM_Deinit API is generated according to user configuration." */
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(void, RTE_CODE) Rte_SyncStart(void)
{
  #if (RTE_SYNC_START == STD_ON)
  do
  {
    RTE_MISRA_NOOP();
  } while(Rte_Gu8_InitFlag[RTE_START] < RTE_CORE_COUNT);
  #else
  RTE_MISRA_NOOP();
  #endif
}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_NonTrusted_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_PartitionTerminated API is generated based on AUTOSAR spec and user configuration." */
FUNC(void, RTE_CODE) Rte_PartitionTerminated_EcucPartition_NonTrusted(void)
{
  Rte_PartitionTerminatedHook_EcucPartition_NonTrusted_Start();
  if((Rte_CheckInitFlag(RTE_START) == RTE_CLEAR) || (Rte_Gu8_PartitionRunning_EcucPartition_NonTrusted == RTE_PARTITION_STOPPED))
  {
    RTE_MISRA_NOOP();
  }
  else
  {
    Rte_Gu8_PartitionRunning_EcucPartition_NonTrusted = (uint8)RTE_PARTITION_STOPPED;

  }

  Rte_PartitionTerminatedHook_EcucPartition_NonTrusted_Return();
}
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_PartitionTerminated API is generated based on AUTOSAR spec and user configuration." */
#define RTE_EcucPartition_NonTrusted_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_IntStartTiming API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Not a defect:Low] "Rte_IntStartTiming API is generated based on AUTOSAR spec and user configuration." */
static FUNC(Std_ReturnType, RTE_CODE) Rte_IntStartTiming_EcucPartition_Main(void)
{
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  /* Set Alarm OsAlarm_ASW_100ms */
  RTESTARTAPI_M_OSSetRelAlarm_BEGIN(OsAlarm_ASW_100ms, 18U, 100U, Ldt_ReturnStatus);
  /* Set Alarm OsAlarm_ASW_10ms */
  RTESTARTAPI_M_OSSetRelAlarm(OsAlarm_ASW_10ms, 3U, 10U, Ldt_ReturnStatus);

  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Not a defect:Low] "Rte_IntStartTiming API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_IntStartTiming API is generated according to user configuration." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:FXLN [Justified:Low] "Rte_IntStartPartition API is generated according to user configuration." */
FUNC(void, RTE_CODE) Rte_IntStartPartition_EcucPartition_Main(void)
{
  Rte_Gu32_TotalBufferLength_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms = RTE_BUFFER_SIZE_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms;
  /* polyspace-begin MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  Rte_MemSet((void *)Rte_Gau8_XfrmBuffer_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms,(uint8)0U,(uint32)sizeof(Rte_Gau8_XfrmBuffer_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms));
  /* polyspace-end MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  /* polyspace-begin MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  Rte_MemSet((void *)Rte_Gdt_MSQ_c5d478a01163f838,(uint8)0U,(uint32)sizeof(Rte_Gdt_MSQ_c5d478a01163f838));
  /* polyspace-end MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  /* polyspace-begin MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  Rte_MemSet((void *)&Rte_Gdt_WriteCntr_c5d478a01163f838,(uint8)0U,(uint32)sizeof(Rte_Gdt_WriteCntr_c5d478a01163f838));
  /* polyspace-end MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  /* polyspace-begin MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  Rte_MemCpy((void *)&Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32,(const void *)&Rte_Kdt_Initializer_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32,(uint32)sizeof(Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupRx_FD_CAN_1_PNC32_PduGroupRx_FD_CAN_1_PNC32));
  /* polyspace-end MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  /* polyspace-begin MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  Rte_MemSet((void *)&Rte_Gst_MSFlags_Tx_WdgM_globalMode_currentMode,(uint8)0U,(uint32)sizeof(Rte_Gst_MSFlags_Tx_WdgM_globalMode_currentMode));
  /* polyspace-end MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  /* polyspace-begin MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  Rte_MemSet((void *)&Rte_Gst_MSFlags_Rx_WdgM_globalMode_currentMode,(uint8)0U,(uint32)sizeof(Rte_Gst_MSFlags_Rx_WdgM_globalMode_currentMode));
  /* polyspace-end MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  /* polyspace-begin MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  Rte_MemCpy((void *)&Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1,(const void *)&Rte_Kdt_Initializer_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1,(uint32)sizeof(Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_FD_CAN_1_ComMMode_FD_CAN_1));
  /* polyspace-end MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  /* polyspace-begin MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  Rte_MemCpy((void *)&Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface,(const void *)&Rte_Kdt_Initializer_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface,(uint32)sizeof(Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_Dcm_DiagnosticSessionControlModeSwitchInterface_Dcm_DiagnosticSessionControlModeSwitchInterface));
  /* polyspace-end MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  Rte_Gu8_BswM_Partition_Main_modeRequestPort_ComMMode_PNC32_ComMMode_PNC32 = Rte_InitValue_BswM_Partition_Main_modeRequestPort_ComMMode_PNC32_ComMMode_PNC32;
  /* polyspace-begin MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  Rte_MemSet((void *)&Rte_Gdt_ReadCntr_c5d478a01163f838,(uint8)0U,(uint32)sizeof(Rte_Gdt_ReadCntr_c5d478a01163f838));
  /* polyspace-end MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  /* polyspace-begin MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  Rte_MemSet((void *)Rte_Gau8_E2EXfBuffer_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms,(uint8)0U,(uint32)sizeof(Rte_Gau8_E2EXfBuffer_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms));
  /* polyspace-end MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  /* polyspace-begin MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  Rte_MemCpy((void *)&Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1,(const void *)&Rte_Kdt_Initializer_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1,(uint32)sizeof(Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_CanSMBORState_FD_CAN_1_CanSMBORState_FD_CAN_1));
  /* polyspace-end MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  /* polyspace-begin MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  Rte_MemCpy((void *)&Rte_Gst_ValidValue_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms,(const void *)&Rte_Kdt_Initializer_Gst_ValidValue_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms,(uint32)sizeof(Rte_Gst_ValidValue_SWC_E2EXf_Gr_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms_MsgGr_E2E_FD_CAN_1_VESS_01_1000ms));
  /* polyspace-end MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  /* polyspace-begin MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  Rte_MemSet((void *)&Rte_Gu16_TaskCounterValue_OsTask_ASW_FG1_10ms,(uint8)0U,(uint32)sizeof(Rte_Gu16_TaskCounterValue_OsTask_ASW_FG1_10ms));
  /* polyspace-end MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  /* polyspace-begin MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  Rte_MemCpy((void *)&Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_InitState_InitState,(const void *)&Rte_Kdt_Initializer_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_InitState_InitState,(uint32)sizeof(Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_InitState_InitState));
  /* polyspace-end MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  /* polyspace-begin MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  Rte_MemCpy((void *)&Rte_Gst_ActiveMode_EcuM_currentMode_currentMode,(const void *)&Rte_Kdt_Initializer_Gst_ActiveMode_EcuM_currentMode_currentMode,(uint32)sizeof(Rte_Gst_ActiveMode_EcuM_currentMode_currentMode));
  /* polyspace-end MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  /* polyspace-begin MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  Rte_MemCpy((void *)&Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32,(const void *)&Rte_Kdt_Initializer_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32,(uint32)sizeof(Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_ComMMode_PNC32_ComMMode_PNC32));
  /* polyspace-end MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  /* polyspace-begin MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  Rte_MemCpy((void *)&Rte_Gst_ActiveMode_WdgM_mode_SE_Init_currentMode,(const void *)&Rte_Kdt_Initializer_Gst_ActiveMode_WdgM_mode_SE_Init_currentMode,(uint32)sizeof(Rte_Gst_ActiveMode_WdgM_mode_SE_Init_currentMode));
  /* polyspace-end MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  /* polyspace-begin MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  Rte_MemCpy((void *)&Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32,(const void *)&Rte_Kdt_Initializer_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32,(uint32)sizeof(Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_PduGroupTx_FD_CAN_1_PNC32_PduGroupTx_FD_CAN_1_PNC32));
  /* polyspace-end MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  /* polyspace-begin MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  Rte_MemCpy((void *)&Rte_Gst_ActiveMode_WdgM_globalMode_currentMode,(const void *)&Rte_Kdt_Initializer_Gst_ActiveMode_WdgM_globalMode_currentMode,(uint32)sizeof(Rte_Gst_ActiveMode_WdgM_globalMode_currentMode));
  /* polyspace-end MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  /* polyspace-begin MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */
  Rte_MemCpy((void *)&Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent,(const void *)&Rte_Kdt_Initializer_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent,(uint32)sizeof(Rte_Gst_ActiveMode_BswM_Partition_Main_modeSwitchPort_WakeupEvent_WakeupEvent));
  /* polyspace-end MISRA-C3:11.8 [Justified:Low] "Cast on a const value is followed by AUTOSAR Specification (SWS_Rte_05143,SWS_Rte_05140,SWS_Rte_05155) so it will not impact the performance." */

  RTE_MODE_MACHINE_INITIALIZATION_ECUCPARTITION_MAIN();

  Rte_Gu8_PartitionRunning_EcucPartition_Main = (uint8)RTE_PARTITION_RUNNING;

}
/* polyspace-end CODE-METRIC:FXLN [Justified:Low] "Rte_IntStartPartition API is generated according to user configuration." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_NonTrusted_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:FXLN [Justified:Low] "Rte_IntStartPartition API is generated according to user configuration." */
FUNC(void, RTE_CODE) Rte_IntStartPartition_EcucPartition_NonTrusted(void)
{

  RTE_MODE_MACHINE_INITIALIZATION_ECUCPARTITION_NONTRUSTED();

  Rte_Gu8_PartitionRunning_EcucPartition_NonTrusted = (uint8)RTE_PARTITION_RUNNING;

}
/* polyspace-end CODE-METRIC:FXLN [Justified:Low] "Rte_IntStartPartition API is generated according to user configuration." */
#define RTE_EcucPartition_NonTrusted_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_Start API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_Start API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Not a defect:Low] "Rte_Start API is generated according to user mode configuration and specification to provide functionality." */
FUNC(Std_ReturnType, RTE_CODE) Rte_Start(void)
{
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_StartHook_Start();
  if(Rte_CheckInitFlag(RTE_SCHM_INIT) == RTE_CLEAR)
  {
    Ldt_ReturnStatus = RTE_E_UNINIT;
  }
  else
  {
    Rte_Gu8_InitFlag[RTE_START] = RTE_SET;
    Rte_IntStartPartition_EcucPartition_NonTrusted();
    Ldt_ReturnStatus |= IocWrite_RteIntStartPartition_EcucPartition_Main(RTE_TRUE);
    Ldt_ReturnStatus |= Rte_IntStartTiming_EcucPartition_Main();
  }
  Rte_StartHook_Return();

  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Not a defect:Low] "Rte_Start API is generated according to user mode configuration and specification to provide functionality." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_Start API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_Start API is generated based on AUTOSAR spec and user configuration." */
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLS [Not a defect:Low] "Rte_PartitionTerminated API is generated based on AUTOSAR spec and user configuration." */
FUNC(void, RTE_CODE) Rte_PartitionTerminated_EcucPartition_Main(void)
{
  Rte_PartitionTerminatedHook_EcucPartition_Main_Start();
  if((Rte_CheckInitFlag(RTE_START) == RTE_CLEAR) || (Rte_Gu8_PartitionRunning_EcucPartition_Main == RTE_PARTITION_STOPPED))
  {
    RTE_MISRA_NOOP();
  }
  else
  {
    Rte_Gu8_PartitionRunning_EcucPartition_Main = (uint8)RTE_PARTITION_STOPPED;

  }

  Rte_PartitionTerminatedHook_EcucPartition_Main_Return();
}
/* polyspace-end CODE-METRIC:CALLS [Not a defect:Low] "Rte_PartitionTerminated API is generated based on AUTOSAR spec and user configuration." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:PATH [Not a defect:Low] "Rte_IntStopTiming API is generated according to user configuration." */
/* polyspace-begin CODE-METRIC:VG [Not a defect:Low] "Rte_IntStopTiming API is generated based on AUTOSAR spec and user configuration." */
static FUNC(Std_ReturnType, RTE_CODE) Rte_IntStopTiming_EcucPartition_Main(void)
{
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  /* Cancel Alarm OsAlarm_ASW_100ms */
  RTESTOPAPI_M_OSCancelAlarm_BEGIN(OsAlarm_ASW_100ms, Ldt_ReturnStatus);
  /* Cancel Alarm OsAlarm_ASW_10ms */
  RTESTOPAPI_M_OSCancelAlarm(OsAlarm_ASW_10ms, Ldt_ReturnStatus);

  /* Return the status */
  return Ldt_ReturnStatus;
}
/* polyspace-end CODE-METRIC:VG [Not a defect:Low] "Rte_IntStopTiming API is generated based on AUTOSAR spec and user configuration." */
/* polyspace-end CODE-METRIC:PATH [Not a defect:Low] "Rte_IntStopTiming API is generated according to user configuration." */
#define RTE_EcucPartition_Main_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
FUNC(Std_ReturnType, RTE_CODE) Rte_Stop(void)
{
  Std_ReturnType Ldt_ReturnStatus = RTE_E_OK;

  Rte_StopHook_Start();

  Rte_Gu8_InitFlag[RTE_START] = RTE_CLEAR;
  if(Rte_Gu8_PartitionRunning_EcucPartition_Main == RTE_PARTITION_RUNNING)
  {
    Ldt_ReturnStatus |= Rte_IntStopTiming_EcucPartition_Main();
  }

  Rte_StopHook_Return();

  return Ldt_ReturnStatus;
}
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/* polyspace-end MISRA-C3:5.8 [Justified:Low] "Rte is using 'Data' as common name for input parameter in almost functions." */

/******************************************************************************/
/*                           Generated Task Bodies                            */
/******************************************************************************/

