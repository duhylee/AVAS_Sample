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
**  File Name : Rte_DataLog_Type.h                                            **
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
/*                 Multiple Header Inclusion Protection Start                 */
/******************************************************************************/
#ifndef RTE_DATALOG_TYPE_H
#define RTE_DATALOG_TYPE_H

/******************************************************************************/
/*                              Header Inclusion                              */
/******************************************************************************/
#include "Rte_Type.h"

/******************************************************************************/
/*                Compatibility between C/C++ Languages Start                 */
/******************************************************************************/
#ifdef __cplusplus
extern "C" 
{

#endif

/******************************************************************************/
/*                           Enumeration DataTypes                            */
/******************************************************************************/
#ifndef DATALOG_GENERIC_MODE_0
#define DATALOG_GENERIC_MODE_0                                                0x80000000U
#endif /* DATALOG_GENERIC_MODE_0 */

#ifndef DATALOG_GENERIC_MODE_22
#define DATALOG_GENERIC_MODE_22                                               0x00000200U
#endif /* DATALOG_GENERIC_MODE_22 */

#ifndef DATALOG_GENERIC_MODE_2
#define DATALOG_GENERIC_MODE_2                                                0x20000000U
#endif /* DATALOG_GENERIC_MODE_2 */

#ifndef DATALOG_GENERIC_MODE_15
#define DATALOG_GENERIC_MODE_15                                               0x00010000U
#endif /* DATALOG_GENERIC_MODE_15 */

#ifndef DATALOG_UNUSED_2
#define DATALOG_UNUSED_2                                                      0x00000002U
#endif /* DATALOG_UNUSED_2 */

#ifndef DATALOG_RAMTST_PREVENT
#define DATALOG_RAMTST_PREVENT                                                0x00000010U
#endif /* DATALOG_RAMTST_PREVENT */

#ifndef DATALOG_GENERIC_MODE_18
#define DATALOG_GENERIC_MODE_18                                               0x00002000U
#endif /* DATALOG_GENERIC_MODE_18 */

#ifndef DATALOG_GENERIC_MODE_3
#define DATALOG_GENERIC_MODE_3                                                0x10000000U
#endif /* DATALOG_GENERIC_MODE_3 */

#ifndef DATALOG_GENERIC_MODE_17
#define DATALOG_GENERIC_MODE_17                                               0x00004000U
#endif /* DATALOG_GENERIC_MODE_17 */

#ifndef DATALOG_GENERIC_MODE_8
#define DATALOG_GENERIC_MODE_8                                                0x00800000U
#endif /* DATALOG_GENERIC_MODE_8 */

#ifndef DATALOG_GENERIC_MODE_4
#define DATALOG_GENERIC_MODE_4                                                0x08000000U
#endif /* DATALOG_GENERIC_MODE_4 */

#ifndef DATALOG_UNUSED_1
#define DATALOG_UNUSED_1                                                      0x00000001U
#endif /* DATALOG_UNUSED_1 */

#ifndef DATALOG_GENERIC_MODE_9
#define DATALOG_GENERIC_MODE_9                                                0x00400000U
#endif /* DATALOG_GENERIC_MODE_9 */

#ifndef DATALOG_IOHWAB_PREVENT
#define DATALOG_IOHWAB_PREVENT                                                0x00000040U
#endif /* DATALOG_IOHWAB_PREVENT */

#ifndef DATALOG_COMM_PREVENT
#define DATALOG_COMM_PREVENT                                                  0x00000004U
#endif /* DATALOG_COMM_PREVENT */

#ifndef DATALOG_GENERIC_MODE_13
#define DATALOG_GENERIC_MODE_13                                               0x00040000U
#endif /* DATALOG_GENERIC_MODE_13 */

#ifndef DATALOG_NVM_PREVENT
#define DATALOG_NVM_PREVENT                                                   0x00000008U
#endif /* DATALOG_NVM_PREVENT */

#ifndef DATALOG_GENERIC_MODE_5
#define DATALOG_GENERIC_MODE_5                                                0x04000000U
#endif /* DATALOG_GENERIC_MODE_5 */

#ifndef DATALOG_GENERIC_MODE_11
#define DATALOG_GENERIC_MODE_11                                               0x00100000U
#endif /* DATALOG_GENERIC_MODE_11 */

#ifndef DATALOG_GENERIC_MODE_16
#define DATALOG_GENERIC_MODE_16                                               0x00008000U
#endif /* DATALOG_GENERIC_MODE_16 */

#ifndef DATALOG_GENERIC_MODE_19
#define DATALOG_GENERIC_MODE_19                                               0x00001000U
#endif /* DATALOG_GENERIC_MODE_19 */

#ifndef DATALOG_GENERIC_MODE_10
#define DATALOG_GENERIC_MODE_10                                               0x00200000U
#endif /* DATALOG_GENERIC_MODE_10 */

#ifndef DATALOG_GENERIC_MODE_21
#define DATALOG_GENERIC_MODE_21                                               0x00000400U
#endif /* DATALOG_GENERIC_MODE_21 */

#ifndef DATALOG_ECUM_PREVENT
#define DATALOG_ECUM_PREVENT                                                  0x00000080U
#endif /* DATALOG_ECUM_PREVENT */

#ifndef DATALOG_GENERIC_MODE_23
#define DATALOG_GENERIC_MODE_23                                               0x00000100U
#endif /* DATALOG_GENERIC_MODE_23 */

#ifndef DATALOG_GENERIC_MODE_12
#define DATALOG_GENERIC_MODE_12                                               0x00080000U
#endif /* DATALOG_GENERIC_MODE_12 */

#ifndef DATALOG_GENERIC_MODE_6
#define DATALOG_GENERIC_MODE_6                                                0x02000000U
#endif /* DATALOG_GENERIC_MODE_6 */

#ifndef DATALOG_GENERIC_MODE_20
#define DATALOG_GENERIC_MODE_20                                               0x00000800U
#endif /* DATALOG_GENERIC_MODE_20 */

#ifndef DATALOG_ROMTST_PREVENT
#define DATALOG_ROMTST_PREVENT                                                0x00000020U
#endif /* DATALOG_ROMTST_PREVENT */

#ifndef DATALOG_GENERIC_MODE_14
#define DATALOG_GENERIC_MODE_14                                               0x00020000U
#endif /* DATALOG_GENERIC_MODE_14 */

#ifndef DATALOG_ALLOW
#define DATALOG_ALLOW                                                         0x00000000U
#endif /* DATALOG_ALLOW */

#ifndef DATALOG_GENERIC_MODE_1
#define DATALOG_GENERIC_MODE_1                                                0x40000000U
#endif /* DATALOG_GENERIC_MODE_1 */

#ifndef DATALOG_GENERIC_MODE_7
#define DATALOG_GENERIC_MODE_7                                                0x01000000U
#endif /* DATALOG_GENERIC_MODE_7 */

/******************************************************************************/
/*                 Compatibility between C/C++ Languages End                  */
/******************************************************************************/
#ifdef __cplusplus
}
#endif

/******************************************************************************/
/*                  Multiple Header Inclusion Protection End                  */
/******************************************************************************/
#endif

/******************************************************************************/
/*                              End of the file                               */
/******************************************************************************/
