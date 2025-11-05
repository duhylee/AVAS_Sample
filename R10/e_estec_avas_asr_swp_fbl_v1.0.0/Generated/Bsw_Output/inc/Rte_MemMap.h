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
**  File Name : Rte_MemMap.h                                                  **
**                                                                            **
**  Generated On : The time-stamp is removed
**                                                                            **
**  Generated from :                                                          **
**  Configuration\Definition\ECUConfigurationParameters.arxml                 **
**  Configuration\Definition\Os_ECU_Configuration_PDF_CYT3BB.arxml            **
**  Configuration\Ecu\ECUCD_EcucValueCollection.arxml                         **
**  Configuration\Ecu\Ecud_BswM.arxml                                         **
**  Configuration\Ecu\Ecud_CanIf.arxml                                        **
**  Configuration\Ecu\Ecud_CanSM.arxml                                        **
**  Configuration\Ecu\Ecud_CanTp.arxml                                        **
**  Configuration\Ecu\Ecud_CanTrcv.arxml                                      **
**  Configuration\Ecu\Ecud_Com.arxml                                          **
**  Configuration\Ecu\Ecud_ComM.arxml                                         **
**  Configuration\Ecu\Ecud_Crc.arxml                                          **
**  Configuration\Ecu\Ecud_CryIf.arxml                                        **
**  Configuration\Ecu\Ecud_Crypto_76_HaeModule.arxml                          **
**  Configuration\Ecu\Ecud_Csm.arxml                                          **
**  Configuration\Ecu\Ecud_Dcm.arxml                                          **
**  Configuration\Ecu\Ecud_Det.arxml                                          **
**  Configuration\Ecu\Ecud_EcuC.arxml                                         **
**  Configuration\Ecu\Ecud_EcuM.arxml                                         **
**  Configuration\Ecu\Ecud_Fota.arxml                                         **
**  Configuration\Ecu\Ecud_HwResource.arxml                                   **
**  Configuration\Ecu\Ecud_KeyM.arxml                                         **
**  Configuration\Ecu\Ecud_Mem_76_Pfls.arxml                                  **
**  Configuration\Ecu\Ecud_Os.arxml                                           **
**  Configuration\Ecu\Ecud_OsImp.arxml                                        **
**  Configuration\Ecu\Ecud_PduR.arxml                                         **
**  Configuration\Ecu\Ecud_Rte.arxml                                          **
**  Configuration\Ecu\Ecud_WdgIf.arxml                                        **
**  Configuration\Ecu\Ecud_WdgM.arxml                                         **
**  Configuration\Ecu\Mcal\Ecud_Can.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Dio.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Gpt.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Mcu.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Port.arxml                                    **
**  Configuration\Ecu\Mcal\Ecud_Resource.arxml                                **
**  Configuration\Ecu\Mcal\Ecud_Spi.arxml                                     **
**  Configuration\Ecu\Mcal\Ecud_Wdg.arxml                                     **
**  Configuration\System\Bswmd\Bswmd_Adc.arxml                                **
**  Configuration\System\Bswmd\Bswmd_BswM.arxml                               **
**  Configuration\System\Bswmd\Bswmd_Can.arxml                                **
**  Configuration\System\Bswmd\Bswmd_Dio.arxml                                **
**  Configuration\System\Bswmd\Bswmd_Gpt.arxml                                **
**  Configuration\System\Bswmd\Bswmd_Mcu.arxml                                **
**  Configuration\System\Bswmd\Bswmd_Port.arxml                               **
**  Configuration\System\Bswmd\Bswmd_Spi.arxml                                **
**  Configuration\System\Bswmd\Bswmd_Wdg.arxml                                **
**  Configuration\System\Composition\EcuExtract.arxml                         **
**  Configuration\System\DBImport\FD_CAN_1.arxml                              **
**  Configuration\System\DataTypes\AUTOSAR_DataTypes.arxml                    **
**  Configuration\System\DataTypes\CanStack_DataTypes.arxml                   **
**  Configuration\System\DataTypes\ComStack_DataTypes.arxml                   **
**  Configuration\System\Swcd_App\App_Dcm.arxml                               **
**  Configuration\System\Swcd_App\App_Mode.arxml                              **
**  Configuration\System\Swcd_App\App_WdgM.arxml                              **
**  Configuration\System\Swcd_Bsw\MODE_PortInterfaces.arxml                   **
**  Configuration\System\Swcd_Bsw\Swcd_Bsw_BswM.arxml                         **
**  Generated\Bsw_Output\bswmd\Bswmd_CanIf.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_CanSM.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_CanTp.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_CanTrcv.arxml                            **
**  Generated\Bsw_Output\bswmd\Bswmd_ComM.arxml                               **
**  Generated\Bsw_Output\bswmd\Bswmd_Crc.arxml                                **
**  Generated\Bsw_Output\bswmd\Bswmd_CryIf.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_Crypto_76_HaeModule.arxml                **
**  Generated\Bsw_Output\bswmd\Bswmd_Csm.arxml                                **
**  Generated\Bsw_Output\bswmd\Bswmd_Dcm.arxml                                **
**  Generated\Bsw_Output\bswmd\Bswmd_Det.arxml                                **
**  Generated\Bsw_Output\bswmd\Bswmd_EcuM.arxml                               **
**  Generated\Bsw_Output\bswmd\Bswmd_Fota.arxml                               **
**  Generated\Bsw_Output\bswmd\Bswmd_KeyM.arxml                               **
**  Generated\Bsw_Output\bswmd\Bswmd_Mem_76_Pfls.arxml                        **
**  Generated\Bsw_Output\bswmd\Bswmd_Os.arxml                                 **
**  Generated\Bsw_Output\bswmd\Bswmd_OsImp.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_PduR.arxml                               **
**  Generated\Bsw_Output\bswmd\Bswmd_WdgIf.arxml                              **
**  Generated\Bsw_Output\bswmd\Bswmd_WdgM.arxml                               **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_ComM.arxml                             **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_Csm.arxml                              **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_Dcm.arxml                              **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_Det.arxml                              **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_EcuM.arxml                             **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_Fota.arxml                             **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_KeyM.arxml                             **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_Os.arxml                               **
**  Generated\Bsw_Output\swcd\Swcd_Bsw_WdgM.arxml                             **
**  Static_Code\Modules\EcuM_R44\generator\EcuM_PortInterface.arxml           **
**                                                                            **
**  Generator version : 1.10.1.0                                              **
**                                                                            **
**  NOTE: This is a generated file, Please DO NOT EDIT manually!              **
**                                                                           **/
 /******************************************************************************/
 /*                Compatibility between C/C++ Languages Start                 */
 /******************************************************************************/
 #ifdef __cplusplus
 extern "C" 
 {

 #endif

 /******************************************************************************/
 /*                            Version Information                             */
 /******************************************************************************/
 /* AUTOSAR Major Version */
 #define RTE_MEMMAP_AR_RELEASE_MAJOR_VERSION                                   0x04

 /* AUTOSAR Minor Version */
 #define RTE_MEMMAP_AR_RELEASE_MINOR_VERSION                                   0x04

 /* AUTOSAR Revision Version */
 #define RTE_MEMMAP_AR_RELEASE_REVISION_VERSION                                0x00

 /* Software Major Version */
 #define RTE_MEMMAP_SW_MAJOR_VERSION                                           0x01

 /* Software Minor Version */
 #define RTE_MEMMAP_SW_MINOR_VERSION                                           0x02

 /******************************************************************************/
 /*                            Memory Mapping macro                            */
 /******************************************************************************/
 #if defined (START_RTE_MEMMAP)

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CALIB_16)
   #undef RTE_BswM_Partition_Main_START_SEC_CALIB_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CALIB_32)
   #undef RTE_BswM_Partition_Main_START_SEC_CALIB_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CALIB_8)
   #undef RTE_BswM_Partition_Main_START_SEC_CALIB_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CALIB_BOOLEAN)
   #undef RTE_BswM_Partition_Main_START_SEC_CALIB_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CALIB_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_START_SEC_CALIB_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CALLOUT_CODE)
   #undef RTE_BswM_Partition_Main_START_SEC_CALLOUT_CODE
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_CALLOUT_CODE memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CARTO_16)
   #undef RTE_BswM_Partition_Main_START_SEC_CARTO_16
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_CARTO_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CARTO_32)
   #undef RTE_BswM_Partition_Main_START_SEC_CARTO_32
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_CARTO_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CARTO_8)
   #undef RTE_BswM_Partition_Main_START_SEC_CARTO_8
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_CARTO_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CARTO_BOOLEAN)
   #undef RTE_BswM_Partition_Main_START_SEC_CARTO_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_CARTO_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CARTO_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_START_SEC_CARTO_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_CARTO_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CODE)
   #undef RTE_BswM_Partition_Main_START_SEC_CODE
   #pragma ghs section text=".text.DEFAULT_CODE"
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CODE_ASIL_D)
   #undef RTE_BswM_Partition_Main_START_SEC_CODE_ASIL_D
   #pragma ghs section text=".text.DEFAULT_CODE"
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CODE_FAST)
   #undef RTE_BswM_Partition_Main_START_SEC_CODE_FAST
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_CODE_FAST memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CODE_SLOW)
   #undef RTE_BswM_Partition_Main_START_SEC_CODE_SLOW
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_CODE_SLOW memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CONFIG_DATA_16)
   #undef RTE_BswM_Partition_Main_START_SEC_CONFIG_DATA_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CONFIG_DATA_32)
   #undef RTE_BswM_Partition_Main_START_SEC_CONFIG_DATA_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CONFIG_DATA_8)
   #undef RTE_BswM_Partition_Main_START_SEC_CONFIG_DATA_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CONFIG_DATA_BOOLEAN)
   #undef RTE_BswM_Partition_Main_START_SEC_CONFIG_DATA_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_START_SEC_CONFIG_DATA_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CONST_16)
   #undef RTE_BswM_Partition_Main_START_SEC_CONST_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CONST_32)
   #undef RTE_BswM_Partition_Main_START_SEC_CONST_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CONST_8)
   #undef RTE_BswM_Partition_Main_START_SEC_CONST_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_START_SEC_CONST_ASIL_D_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CONST_BOOLEAN)
   #undef RTE_BswM_Partition_Main_START_SEC_CONST_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CONST_SAVED_RECOVERY_ZONE_16)
   #undef RTE_BswM_Partition_Main_START_SEC_CONST_SAVED_RECOVERY_ZONE_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CONST_SAVED_RECOVERY_ZONE_32)
   #undef RTE_BswM_Partition_Main_START_SEC_CONST_SAVED_RECOVERY_ZONE_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CONST_SAVED_RECOVERY_ZONE_8)
   #undef RTE_BswM_Partition_Main_START_SEC_CONST_SAVED_RECOVERY_ZONE_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN)
   #undef RTE_BswM_Partition_Main_START_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_CONST_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_START_SEC_CONST_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_CLEARED_16)
   #undef RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_CLEARED_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_CLEARED_32)
   #undef RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_CLEARED_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_CLEARED_8)
   #undef RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_CLEARED_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_CLEARED_BOOLEAN)
   #undef RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_INIT_16)
   #undef RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_INIT_16
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_INIT_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_INIT_32)
   #undef RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_INIT_32
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_INIT_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_INIT_8)
   #undef RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_INIT_8
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_INIT_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_INIT_BOOLEAN)
   #undef RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_INIT_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_INIT_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_NO_INIT_16)
   #undef RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_NO_INIT_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_NO_INIT_32)
   #undef RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_NO_INIT_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_NO_INIT_8)
   #undef RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_NO_INIT_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN)
   #undef RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16)
   #undef RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32)
   #undef RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8)
   #undef RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16)
   #undef RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32)
   #undef RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8)
   #undef RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_CLEARED_16)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_CLEARED_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_CLEARED_32)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_CLEARED_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_CLEARED_8)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_CLEARED_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_CLEARED_BOOLEAN)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_FAST_CLEARED_16)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_FAST_CLEARED_16
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_FAST_CLEARED_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_FAST_CLEARED_32)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_FAST_CLEARED_32
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_FAST_CLEARED_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_FAST_CLEARED_8)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_FAST_CLEARED_8
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_FAST_CLEARED_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_FAST_CLEARED_BOOLEAN)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_FAST_CLEARED_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_FAST_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_FAST_INIT_16)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_FAST_INIT_16
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_FAST_INIT_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_FAST_INIT_32)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_FAST_INIT_32
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_FAST_INIT_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_FAST_INIT_8)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_FAST_INIT_8
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_FAST_INIT_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_FAST_INIT_BOOLEAN)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_FAST_INIT_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_FAST_INIT_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_FAST_INIT_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_FAST_INIT_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_FAST_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_FAST_NO_INIT_16)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_FAST_NO_INIT_16
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_FAST_NO_INIT_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_FAST_NO_INIT_32)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_FAST_NO_INIT_32
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_FAST_NO_INIT_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_FAST_NO_INIT_8)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_FAST_NO_INIT_8
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_FAST_NO_INIT_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_FAST_NO_INIT_BOOLEAN)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_FAST_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_FAST_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_CLEARED_16)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_CLEARED_32)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_CLEARED_8)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_INIT_16)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_INIT_16
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_INIT_32)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_INIT_32
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_INIT_8)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_INIT_8
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_INIT_16)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_INIT_16
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_INIT_32)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_INIT_32
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_INIT_8)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_INIT_8
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_INIT_BOOLEAN)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_INIT_BOOLEAN
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_INIT_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_INIT_UNSPECIFIED
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_NO_INIT_16)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_NO_INIT_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_NO_INIT_32)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_NO_INIT_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_NO_INIT_8)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_NO_INIT_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_NO_INIT_BOOLEAN)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_CLEARED_16)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_CLEARED_32)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_CLEARED_8)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_INIT_16)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_INIT_32)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_INIT_8)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SAVED_ZONE_16)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SAVED_ZONE_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SAVED_ZONE_32)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SAVED_ZONE_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SAVED_ZONE_8)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SAVED_ZONE_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SAVED_ZONE_BOOLEAN)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SAVED_ZONE_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_CLEARED_16)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_CLEARED_16
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_CLEARED_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_CLEARED_32)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_CLEARED_32
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_CLEARED_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_CLEARED_8)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_CLEARED_8
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_CLEARED_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_CLEARED_BOOLEAN)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_CLEARED_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_INIT_16)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_INIT_16
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_INIT_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_INIT_32)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_INIT_32
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_INIT_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_INIT_8)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_INIT_8
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_INIT_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_INIT_BOOLEAN)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_INIT_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_INIT_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_INIT_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_INIT_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_NO_INIT_16)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_NO_INIT_16
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_NO_INIT_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_NO_INIT_32)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_NO_INIT_32
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_NO_INIT_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_NO_INIT_8)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_NO_INIT_8
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_NO_INIT_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_INIT_16)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_INIT_16
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_INIT_32)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_INIT_32
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_INIT_8)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_INIT_8
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CALIB_16)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CALIB_16
   #pragma ghs section rodata=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CALIB_32)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CALIB_32
   #pragma ghs section rodata=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CALIB_8)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CALIB_8
   #pragma ghs section rodata=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CALIB_BOOLEAN)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CALIB_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CALIB_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CALIB_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CALLOUT_CODE)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CALLOUT_CODE
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_CALLOUT_CODE memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CARTO_16)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CARTO_16
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_CARTO_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CARTO_32)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CARTO_32
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_CARTO_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CARTO_8)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CARTO_8
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_CARTO_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CARTO_BOOLEAN)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CARTO_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_CARTO_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CARTO_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CARTO_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_CARTO_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CODE)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CODE
   #pragma ghs section data=default
   #pragma ghs section bss=default
   #pragma ghs section rodata=default
   #pragma ghs section text=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CODE_ASIL_D)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CODE_ASIL_D
   #pragma ghs section data=default
   #pragma ghs section bss=default
   #pragma ghs section rodata=default
   #pragma ghs section text=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CODE_FAST)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CODE_FAST
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_CODE_FAST memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CODE_SLOW)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CODE_SLOW
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_CODE_SLOW memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CONFIG_DATA_16)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CONFIG_DATA_16
   #pragma ghs section rodata=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CONFIG_DATA_32)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CONFIG_DATA_32
   #pragma ghs section rodata=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CONFIG_DATA_8)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CONFIG_DATA_8
   #pragma ghs section rodata=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CONFIG_DATA_BOOLEAN)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CONFIG_DATA_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CONFIG_DATA_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CONST_16)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CONST_16
   #pragma ghs section rodata=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CONST_32)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CONST_32
   #pragma ghs section rodata=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CONST_8)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CONST_8
   #pragma ghs section rodata=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CONST_BOOLEAN)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CONST_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16
   #pragma ghs section rodata=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32
   #pragma ghs section rodata=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8
   #pragma ghs section rodata=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_CONST_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_STOP_SEC_CONST_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_CLEARED_16)
   #undef RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_CLEARED_16
   #pragma ghs section bss=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_CLEARED_32)
   #undef RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_CLEARED_32
   #pragma ghs section bss=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_CLEARED_8)
   #undef RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_CLEARED_8
   #pragma ghs section bss=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_CLEARED_BOOLEAN)
   #undef RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_INIT_16)
   #undef RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_INIT_16
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_INIT_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_INIT_32)
   #undef RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_INIT_32
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_INIT_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_INIT_8)
   #undef RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_INIT_8
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_INIT_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN)
   #undef RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_NO_INIT_16)
   #undef RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_NO_INIT_16
   #pragma ghs section bss=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_NO_INIT_32)
   #undef RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_NO_INIT_32
   #pragma ghs section bss=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_NO_INIT_8)
   #undef RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_NO_INIT_8
   #pragma ghs section bss=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN)
   #undef RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16)
   #undef RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32)
   #undef RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8)
   #undef RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16)
   #undef RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32)
   #undef RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8)
   #undef RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_CLEARED_16)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_CLEARED_16
   #pragma ghs section bss=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_CLEARED_32)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_CLEARED_32
   #pragma ghs section bss=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_CLEARED_8)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_CLEARED_8
   #pragma ghs section bss=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_CLEARED_BOOLEAN)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_CLEARED_16)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_CLEARED_16
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_CLEARED_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_CLEARED_32)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_CLEARED_32
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_CLEARED_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_CLEARED_8)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_CLEARED_8
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_CLEARED_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_INIT_16)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_INIT_16
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_INIT_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_INIT_32)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_INIT_32
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_INIT_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_INIT_8)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_INIT_8
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_INIT_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_INIT_BOOLEAN)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_INIT_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_INIT_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_NO_INIT_16)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_NO_INIT_16
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_NO_INIT_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_NO_INIT_32)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_NO_INIT_32
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_NO_INIT_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_NO_INIT_8)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_NO_INIT_8
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_NO_INIT_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_INIT_16)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_INIT_16
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_INIT_32)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_INIT_32
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_INIT_8)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_INIT_8
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_INIT_16)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_INIT_16
   #pragma ghs section data=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_INIT_32)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_INIT_32
   #pragma ghs section data=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_INIT_8)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_INIT_8
   #pragma ghs section data=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
   #pragma ghs section data=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_INIT_BOOLEAN)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_INIT_BOOLEAN
   #pragma ghs section data=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_INIT_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_INIT_UNSPECIFIED
   #pragma ghs section data=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_NO_INIT_16)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_NO_INIT_16
   #pragma ghs section bss=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_NO_INIT_32)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_NO_INIT_32
   #pragma ghs section bss=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_NO_INIT_8)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_NO_INIT_8
   #pragma ghs section bss=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_NO_INIT_BOOLEAN)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_CLEARED_16)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_CLEARED_32)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_CLEARED_8)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_INIT_16)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_INIT_32)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_INIT_8)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SAVED_ZONE_16)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SAVED_ZONE_16
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SAVED_ZONE_32)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SAVED_ZONE_32
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SAVED_ZONE_8)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SAVED_ZONE_8
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SAVED_ZONE_BOOLEAN)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SAVED_ZONE_BOOLEAN
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_CLEARED_16)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_CLEARED_16
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_CLEARED_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_CLEARED_32)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_CLEARED_32
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_CLEARED_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_CLEARED_8)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_CLEARED_8
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_CLEARED_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_INIT_16)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_INIT_16
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_INIT_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_INIT_32)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_INIT_32
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_INIT_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_INIT_8)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_INIT_8
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_INIT_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_INIT_BOOLEAN)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_INIT_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_INIT_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_NO_INIT_16)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_NO_INIT_16
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_NO_INIT_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_NO_INIT_32)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_NO_INIT_32
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_NO_INIT_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_NO_INIT_8)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_NO_INIT_8
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_NO_INIT_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_BswM_Partition_Main_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_COMMON_START_SEC_CODE_ASIL_D)
   #undef RTE_COMMON_START_SEC_CODE_ASIL_D
   #pragma ghs section text=".text.COMMON_CODE"
   #pragma ghs section rodata=".rodata.COMMON_ROM_CONST"
   #pragma ghs section bss=".bss.COMMON_RAM_VAR_CLEARED"
   #pragma ghs section data=".data.COMMON_RAM_VAR_INIT"

 #elif defined (RTE_COMMON_START_SEC_VAR_CLEARED_ASIL_D_8)
   #undef RTE_COMMON_START_SEC_VAR_CLEARED_ASIL_D_8
   #pragma ghs section bss=".bss.COMMON_VAR_CLEARED_8_RAM_VAR_CLEARED"

 #elif defined (RTE_COMMON_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED)
   #undef RTE_COMMON_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_COMMON_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED)
   #undef RTE_COMMON_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_COMMON_STOP_SEC_CODE_ASIL_D)
   #undef RTE_COMMON_STOP_SEC_CODE_ASIL_D
   #pragma ghs section data=default
   #pragma ghs section bss=default
   #pragma ghs section rodata=default
   #pragma ghs section text=default

 #elif defined (RTE_COMMON_STOP_SEC_VAR_CLEARED_ASIL_D_8)
   #undef RTE_COMMON_STOP_SEC_VAR_CLEARED_ASIL_D_8
   #pragma ghs section bss=default

 #elif defined (RTE_COMMON_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED)
   #undef RTE_COMMON_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_COMMON_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED)
   #undef RTE_COMMON_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
   #pragma ghs section data=default

 #elif defined (RTE_ComM_START_SEC_CALIB_16)
   #undef RTE_ComM_START_SEC_CALIB_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_ComM_START_SEC_CALIB_32)
   #undef RTE_ComM_START_SEC_CALIB_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_ComM_START_SEC_CALIB_8)
   #undef RTE_ComM_START_SEC_CALIB_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_ComM_START_SEC_CALIB_BOOLEAN)
   #undef RTE_ComM_START_SEC_CALIB_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_ComM_START_SEC_CALIB_UNSPECIFIED)
   #undef RTE_ComM_START_SEC_CALIB_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_ComM_START_SEC_CALLOUT_CODE)
   #undef RTE_ComM_START_SEC_CALLOUT_CODE
   #error "RTE does not support RTE_ComM_START_SEC_CALLOUT_CODE memory section"

 #elif defined (RTE_ComM_START_SEC_CARTO_16)
   #undef RTE_ComM_START_SEC_CARTO_16
   #error "RTE does not support RTE_ComM_START_SEC_CARTO_16 memory section"

 #elif defined (RTE_ComM_START_SEC_CARTO_32)
   #undef RTE_ComM_START_SEC_CARTO_32
   #error "RTE does not support RTE_ComM_START_SEC_CARTO_32 memory section"

 #elif defined (RTE_ComM_START_SEC_CARTO_8)
   #undef RTE_ComM_START_SEC_CARTO_8
   #error "RTE does not support RTE_ComM_START_SEC_CARTO_8 memory section"

 #elif defined (RTE_ComM_START_SEC_CARTO_BOOLEAN)
   #undef RTE_ComM_START_SEC_CARTO_BOOLEAN
   #error "RTE does not support RTE_ComM_START_SEC_CARTO_BOOLEAN memory section"

 #elif defined (RTE_ComM_START_SEC_CARTO_UNSPECIFIED)
   #undef RTE_ComM_START_SEC_CARTO_UNSPECIFIED
   #error "RTE does not support RTE_ComM_START_SEC_CARTO_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_START_SEC_CODE)
   #undef RTE_ComM_START_SEC_CODE
   #pragma ghs section text=".text.DEFAULT_CODE"
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_ComM_START_SEC_CODE_ASIL_D)
   #undef RTE_ComM_START_SEC_CODE_ASIL_D
   #pragma ghs section text=".text.DEFAULT_CODE"
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_ComM_START_SEC_CODE_FAST)
   #undef RTE_ComM_START_SEC_CODE_FAST
   #error "RTE does not support RTE_ComM_START_SEC_CODE_FAST memory section"

 #elif defined (RTE_ComM_START_SEC_CODE_SLOW)
   #undef RTE_ComM_START_SEC_CODE_SLOW
   #error "RTE does not support RTE_ComM_START_SEC_CODE_SLOW memory section"

 #elif defined (RTE_ComM_START_SEC_CONFIG_DATA_16)
   #undef RTE_ComM_START_SEC_CONFIG_DATA_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_ComM_START_SEC_CONFIG_DATA_32)
   #undef RTE_ComM_START_SEC_CONFIG_DATA_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_ComM_START_SEC_CONFIG_DATA_8)
   #undef RTE_ComM_START_SEC_CONFIG_DATA_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_ComM_START_SEC_CONFIG_DATA_BOOLEAN)
   #undef RTE_ComM_START_SEC_CONFIG_DATA_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_ComM_START_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef RTE_ComM_START_SEC_CONFIG_DATA_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_ComM_START_SEC_CONST_16)
   #undef RTE_ComM_START_SEC_CONST_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_ComM_START_SEC_CONST_32)
   #undef RTE_ComM_START_SEC_CONST_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_ComM_START_SEC_CONST_8)
   #undef RTE_ComM_START_SEC_CONST_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_ComM_START_SEC_CONST_ASIL_D_UNSPECIFIED)
   #undef RTE_ComM_START_SEC_CONST_ASIL_D_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_ComM_START_SEC_CONST_BOOLEAN)
   #undef RTE_ComM_START_SEC_CONST_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_ComM_START_SEC_CONST_SAVED_RECOVERY_ZONE_16)
   #undef RTE_ComM_START_SEC_CONST_SAVED_RECOVERY_ZONE_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_ComM_START_SEC_CONST_SAVED_RECOVERY_ZONE_32)
   #undef RTE_ComM_START_SEC_CONST_SAVED_RECOVERY_ZONE_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_ComM_START_SEC_CONST_SAVED_RECOVERY_ZONE_8)
   #undef RTE_ComM_START_SEC_CONST_SAVED_RECOVERY_ZONE_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_ComM_START_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN)
   #undef RTE_ComM_START_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_ComM_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED)
   #undef RTE_ComM_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_ComM_START_SEC_CONST_UNSPECIFIED)
   #undef RTE_ComM_START_SEC_CONST_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_ComM_START_SEC_INTERNAL_VAR_CLEARED_16)
   #undef RTE_ComM_START_SEC_INTERNAL_VAR_CLEARED_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_ComM_START_SEC_INTERNAL_VAR_CLEARED_32)
   #undef RTE_ComM_START_SEC_INTERNAL_VAR_CLEARED_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_ComM_START_SEC_INTERNAL_VAR_CLEARED_8)
   #undef RTE_ComM_START_SEC_INTERNAL_VAR_CLEARED_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_ComM_START_SEC_INTERNAL_VAR_CLEARED_BOOLEAN)
   #undef RTE_ComM_START_SEC_INTERNAL_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_ComM_START_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_ComM_START_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_ComM_START_SEC_INTERNAL_VAR_INIT_16)
   #undef RTE_ComM_START_SEC_INTERNAL_VAR_INIT_16
   #error "RTE does not support RTE_ComM_START_SEC_INTERNAL_VAR_INIT_16 memory section"

 #elif defined (RTE_ComM_START_SEC_INTERNAL_VAR_INIT_32)
   #undef RTE_ComM_START_SEC_INTERNAL_VAR_INIT_32
   #error "RTE does not support RTE_ComM_START_SEC_INTERNAL_VAR_INIT_32 memory section"

 #elif defined (RTE_ComM_START_SEC_INTERNAL_VAR_INIT_8)
   #undef RTE_ComM_START_SEC_INTERNAL_VAR_INIT_8
   #error "RTE does not support RTE_ComM_START_SEC_INTERNAL_VAR_INIT_8 memory section"

 #elif defined (RTE_ComM_START_SEC_INTERNAL_VAR_INIT_BOOLEAN)
   #undef RTE_ComM_START_SEC_INTERNAL_VAR_INIT_BOOLEAN
   #error "RTE does not support RTE_ComM_START_SEC_INTERNAL_VAR_INIT_BOOLEAN memory section"

 #elif defined (RTE_ComM_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
   #undef RTE_ComM_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
   #error "RTE does not support RTE_ComM_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_START_SEC_INTERNAL_VAR_NO_INIT_16)
   #undef RTE_ComM_START_SEC_INTERNAL_VAR_NO_INIT_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_ComM_START_SEC_INTERNAL_VAR_NO_INIT_32)
   #undef RTE_ComM_START_SEC_INTERNAL_VAR_NO_INIT_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_ComM_START_SEC_INTERNAL_VAR_NO_INIT_8)
   #undef RTE_ComM_START_SEC_INTERNAL_VAR_NO_INIT_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_ComM_START_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN)
   #undef RTE_ComM_START_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_ComM_START_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_ComM_START_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16)
   #undef RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32)
   #undef RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8)
   #undef RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16)
   #undef RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32)
   #undef RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8)
   #undef RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_ComM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_CLEARED_16)
   #undef RTE_ComM_START_SEC_VAR_CLEARED_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_ComM_START_SEC_VAR_CLEARED_32)
   #undef RTE_ComM_START_SEC_VAR_CLEARED_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_ComM_START_SEC_VAR_CLEARED_8)
   #undef RTE_ComM_START_SEC_VAR_CLEARED_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_ComM_START_SEC_VAR_CLEARED_BOOLEAN)
   #undef RTE_ComM_START_SEC_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_ComM_START_SEC_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_ComM_START_SEC_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_ComM_START_SEC_VAR_FAST_CLEARED_16)
   #undef RTE_ComM_START_SEC_VAR_FAST_CLEARED_16
   #error "RTE does not support RTE_ComM_START_SEC_VAR_FAST_CLEARED_16 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_FAST_CLEARED_32)
   #undef RTE_ComM_START_SEC_VAR_FAST_CLEARED_32
   #error "RTE does not support RTE_ComM_START_SEC_VAR_FAST_CLEARED_32 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_FAST_CLEARED_8)
   #undef RTE_ComM_START_SEC_VAR_FAST_CLEARED_8
   #error "RTE does not support RTE_ComM_START_SEC_VAR_FAST_CLEARED_8 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_FAST_CLEARED_BOOLEAN)
   #undef RTE_ComM_START_SEC_VAR_FAST_CLEARED_BOOLEAN
   #error "RTE does not support RTE_ComM_START_SEC_VAR_FAST_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
   #undef RTE_ComM_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_ComM_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_FAST_INIT_16)
   #undef RTE_ComM_START_SEC_VAR_FAST_INIT_16
   #error "RTE does not support RTE_ComM_START_SEC_VAR_FAST_INIT_16 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_FAST_INIT_32)
   #undef RTE_ComM_START_SEC_VAR_FAST_INIT_32
   #error "RTE does not support RTE_ComM_START_SEC_VAR_FAST_INIT_32 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_FAST_INIT_8)
   #undef RTE_ComM_START_SEC_VAR_FAST_INIT_8
   #error "RTE does not support RTE_ComM_START_SEC_VAR_FAST_INIT_8 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_FAST_INIT_BOOLEAN)
   #undef RTE_ComM_START_SEC_VAR_FAST_INIT_BOOLEAN
   #error "RTE does not support RTE_ComM_START_SEC_VAR_FAST_INIT_BOOLEAN memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_FAST_INIT_UNSPECIFIED)
   #undef RTE_ComM_START_SEC_VAR_FAST_INIT_UNSPECIFIED
   #error "RTE does not support RTE_ComM_START_SEC_VAR_FAST_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_FAST_NO_INIT_16)
   #undef RTE_ComM_START_SEC_VAR_FAST_NO_INIT_16
   #error "RTE does not support RTE_ComM_START_SEC_VAR_FAST_NO_INIT_16 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_FAST_NO_INIT_32)
   #undef RTE_ComM_START_SEC_VAR_FAST_NO_INIT_32
   #error "RTE does not support RTE_ComM_START_SEC_VAR_FAST_NO_INIT_32 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_FAST_NO_INIT_8)
   #undef RTE_ComM_START_SEC_VAR_FAST_NO_INIT_8
   #error "RTE does not support RTE_ComM_START_SEC_VAR_FAST_NO_INIT_8 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_FAST_NO_INIT_BOOLEAN)
   #undef RTE_ComM_START_SEC_VAR_FAST_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_ComM_START_SEC_VAR_FAST_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED)
   #undef RTE_ComM_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_ComM_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_FAST_POWER_ON_CLEARED_16)
   #undef RTE_ComM_START_SEC_VAR_FAST_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_ComM_START_SEC_VAR_FAST_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_FAST_POWER_ON_CLEARED_32)
   #undef RTE_ComM_START_SEC_VAR_FAST_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_ComM_START_SEC_VAR_FAST_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_FAST_POWER_ON_CLEARED_8)
   #undef RTE_ComM_START_SEC_VAR_FAST_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_ComM_START_SEC_VAR_FAST_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_ComM_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_ComM_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_ComM_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_ComM_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_FAST_POWER_ON_INIT_16)
   #undef RTE_ComM_START_SEC_VAR_FAST_POWER_ON_INIT_16
   #error "RTE does not support RTE_ComM_START_SEC_VAR_FAST_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_FAST_POWER_ON_INIT_32)
   #undef RTE_ComM_START_SEC_VAR_FAST_POWER_ON_INIT_32
   #error "RTE does not support RTE_ComM_START_SEC_VAR_FAST_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_FAST_POWER_ON_INIT_8)
   #undef RTE_ComM_START_SEC_VAR_FAST_POWER_ON_INIT_8
   #error "RTE does not support RTE_ComM_START_SEC_VAR_FAST_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN)
   #undef RTE_ComM_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_ComM_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_ComM_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_ComM_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_INIT_16)
   #undef RTE_ComM_START_SEC_VAR_INIT_16
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_ComM_START_SEC_VAR_INIT_32)
   #undef RTE_ComM_START_SEC_VAR_INIT_32
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_ComM_START_SEC_VAR_INIT_8)
   #undef RTE_ComM_START_SEC_VAR_INIT_8
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_ComM_START_SEC_VAR_INIT_BOOLEAN)
   #undef RTE_ComM_START_SEC_VAR_INIT_BOOLEAN
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_ComM_START_SEC_VAR_INIT_UNSPECIFIED)
   #undef RTE_ComM_START_SEC_VAR_INIT_UNSPECIFIED
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_ComM_START_SEC_VAR_NO_INIT_16)
   #undef RTE_ComM_START_SEC_VAR_NO_INIT_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_ComM_START_SEC_VAR_NO_INIT_32)
   #undef RTE_ComM_START_SEC_VAR_NO_INIT_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_ComM_START_SEC_VAR_NO_INIT_8)
   #undef RTE_ComM_START_SEC_VAR_NO_INIT_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_ComM_START_SEC_VAR_NO_INIT_BOOLEAN)
   #undef RTE_ComM_START_SEC_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_ComM_START_SEC_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_ComM_START_SEC_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_ComM_START_SEC_VAR_POWER_ON_CLEARED_16)
   #undef RTE_ComM_START_SEC_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_ComM_START_SEC_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_POWER_ON_CLEARED_32)
   #undef RTE_ComM_START_SEC_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_ComM_START_SEC_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_POWER_ON_CLEARED_8)
   #undef RTE_ComM_START_SEC_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_ComM_START_SEC_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_ComM_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_ComM_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_ComM_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_ComM_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_POWER_ON_INIT_16)
   #undef RTE_ComM_START_SEC_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_ComM_START_SEC_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_POWER_ON_INIT_32)
   #undef RTE_ComM_START_SEC_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_ComM_START_SEC_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_POWER_ON_INIT_8)
   #undef RTE_ComM_START_SEC_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_ComM_START_SEC_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_ComM_START_SEC_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_ComM_START_SEC_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_ComM_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_ComM_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_SAVED_ZONE_16)
   #undef RTE_ComM_START_SEC_VAR_SAVED_ZONE_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_ComM_START_SEC_VAR_SAVED_ZONE_32)
   #undef RTE_ComM_START_SEC_VAR_SAVED_ZONE_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_ComM_START_SEC_VAR_SAVED_ZONE_8)
   #undef RTE_ComM_START_SEC_VAR_SAVED_ZONE_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_ComM_START_SEC_VAR_SAVED_ZONE_BOOLEAN)
   #undef RTE_ComM_START_SEC_VAR_SAVED_ZONE_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_ComM_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED)
   #undef RTE_ComM_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_ComM_START_SEC_VAR_SLOW_CLEARED_16)
   #undef RTE_ComM_START_SEC_VAR_SLOW_CLEARED_16
   #error "RTE does not support RTE_ComM_START_SEC_VAR_SLOW_CLEARED_16 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_SLOW_CLEARED_32)
   #undef RTE_ComM_START_SEC_VAR_SLOW_CLEARED_32
   #error "RTE does not support RTE_ComM_START_SEC_VAR_SLOW_CLEARED_32 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_SLOW_CLEARED_8)
   #undef RTE_ComM_START_SEC_VAR_SLOW_CLEARED_8
   #error "RTE does not support RTE_ComM_START_SEC_VAR_SLOW_CLEARED_8 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_SLOW_CLEARED_BOOLEAN)
   #undef RTE_ComM_START_SEC_VAR_SLOW_CLEARED_BOOLEAN
   #error "RTE does not support RTE_ComM_START_SEC_VAR_SLOW_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
   #undef RTE_ComM_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_ComM_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_SLOW_INIT_16)
   #undef RTE_ComM_START_SEC_VAR_SLOW_INIT_16
   #error "RTE does not support RTE_ComM_START_SEC_VAR_SLOW_INIT_16 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_SLOW_INIT_32)
   #undef RTE_ComM_START_SEC_VAR_SLOW_INIT_32
   #error "RTE does not support RTE_ComM_START_SEC_VAR_SLOW_INIT_32 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_SLOW_INIT_8)
   #undef RTE_ComM_START_SEC_VAR_SLOW_INIT_8
   #error "RTE does not support RTE_ComM_START_SEC_VAR_SLOW_INIT_8 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_SLOW_INIT_BOOLEAN)
   #undef RTE_ComM_START_SEC_VAR_SLOW_INIT_BOOLEAN
   #error "RTE does not support RTE_ComM_START_SEC_VAR_SLOW_INIT_BOOLEAN memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_SLOW_INIT_UNSPECIFIED)
   #undef RTE_ComM_START_SEC_VAR_SLOW_INIT_UNSPECIFIED
   #error "RTE does not support RTE_ComM_START_SEC_VAR_SLOW_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_SLOW_NO_INIT_16)
   #undef RTE_ComM_START_SEC_VAR_SLOW_NO_INIT_16
   #error "RTE does not support RTE_ComM_START_SEC_VAR_SLOW_NO_INIT_16 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_SLOW_NO_INIT_32)
   #undef RTE_ComM_START_SEC_VAR_SLOW_NO_INIT_32
   #error "RTE does not support RTE_ComM_START_SEC_VAR_SLOW_NO_INIT_32 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_SLOW_NO_INIT_8)
   #undef RTE_ComM_START_SEC_VAR_SLOW_NO_INIT_8
   #error "RTE does not support RTE_ComM_START_SEC_VAR_SLOW_NO_INIT_8 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN)
   #undef RTE_ComM_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_ComM_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED)
   #undef RTE_ComM_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_ComM_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16)
   #undef RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32)
   #undef RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8)
   #undef RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_INIT_16)
   #undef RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_INIT_16
   #error "RTE does not support RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_INIT_32)
   #undef RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_INIT_32
   #error "RTE does not support RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_INIT_8)
   #undef RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_INIT_8
   #error "RTE does not support RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN)
   #undef RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_ComM_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_STOP_SEC_CALIB_16)
   #undef RTE_ComM_STOP_SEC_CALIB_16
   #pragma ghs section rodata=default

 #elif defined (RTE_ComM_STOP_SEC_CALIB_32)
   #undef RTE_ComM_STOP_SEC_CALIB_32
   #pragma ghs section rodata=default

 #elif defined (RTE_ComM_STOP_SEC_CALIB_8)
   #undef RTE_ComM_STOP_SEC_CALIB_8
   #pragma ghs section rodata=default

 #elif defined (RTE_ComM_STOP_SEC_CALIB_BOOLEAN)
   #undef RTE_ComM_STOP_SEC_CALIB_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_ComM_STOP_SEC_CALIB_UNSPECIFIED)
   #undef RTE_ComM_STOP_SEC_CALIB_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_ComM_STOP_SEC_CALLOUT_CODE)
   #undef RTE_ComM_STOP_SEC_CALLOUT_CODE
   #error "RTE does not support RTE_ComM_STOP_SEC_CALLOUT_CODE memory section"

 #elif defined (RTE_ComM_STOP_SEC_CARTO_16)
   #undef RTE_ComM_STOP_SEC_CARTO_16
   #error "RTE does not support RTE_ComM_STOP_SEC_CARTO_16 memory section"

 #elif defined (RTE_ComM_STOP_SEC_CARTO_32)
   #undef RTE_ComM_STOP_SEC_CARTO_32
   #error "RTE does not support RTE_ComM_STOP_SEC_CARTO_32 memory section"

 #elif defined (RTE_ComM_STOP_SEC_CARTO_8)
   #undef RTE_ComM_STOP_SEC_CARTO_8
   #error "RTE does not support RTE_ComM_STOP_SEC_CARTO_8 memory section"

 #elif defined (RTE_ComM_STOP_SEC_CARTO_BOOLEAN)
   #undef RTE_ComM_STOP_SEC_CARTO_BOOLEAN
   #error "RTE does not support RTE_ComM_STOP_SEC_CARTO_BOOLEAN memory section"

 #elif defined (RTE_ComM_STOP_SEC_CARTO_UNSPECIFIED)
   #undef RTE_ComM_STOP_SEC_CARTO_UNSPECIFIED
   #error "RTE does not support RTE_ComM_STOP_SEC_CARTO_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_STOP_SEC_CODE)
   #undef RTE_ComM_STOP_SEC_CODE
   #pragma ghs section data=default
   #pragma ghs section bss=default
   #pragma ghs section rodata=default
   #pragma ghs section text=default

 #elif defined (RTE_ComM_STOP_SEC_CODE_ASIL_D)
   #undef RTE_ComM_STOP_SEC_CODE_ASIL_D
   #pragma ghs section data=default
   #pragma ghs section bss=default
   #pragma ghs section rodata=default
   #pragma ghs section text=default

 #elif defined (RTE_ComM_STOP_SEC_CODE_FAST)
   #undef RTE_ComM_STOP_SEC_CODE_FAST
   #error "RTE does not support RTE_ComM_STOP_SEC_CODE_FAST memory section"

 #elif defined (RTE_ComM_STOP_SEC_CODE_SLOW)
   #undef RTE_ComM_STOP_SEC_CODE_SLOW
   #error "RTE does not support RTE_ComM_STOP_SEC_CODE_SLOW memory section"

 #elif defined (RTE_ComM_STOP_SEC_CONFIG_DATA_16)
   #undef RTE_ComM_STOP_SEC_CONFIG_DATA_16
   #pragma ghs section rodata=default

 #elif defined (RTE_ComM_STOP_SEC_CONFIG_DATA_32)
   #undef RTE_ComM_STOP_SEC_CONFIG_DATA_32
   #pragma ghs section rodata=default

 #elif defined (RTE_ComM_STOP_SEC_CONFIG_DATA_8)
   #undef RTE_ComM_STOP_SEC_CONFIG_DATA_8
   #pragma ghs section rodata=default

 #elif defined (RTE_ComM_STOP_SEC_CONFIG_DATA_BOOLEAN)
   #undef RTE_ComM_STOP_SEC_CONFIG_DATA_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_ComM_STOP_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef RTE_ComM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_ComM_STOP_SEC_CONST_16)
   #undef RTE_ComM_STOP_SEC_CONST_16
   #pragma ghs section rodata=default

 #elif defined (RTE_ComM_STOP_SEC_CONST_32)
   #undef RTE_ComM_STOP_SEC_CONST_32
   #pragma ghs section rodata=default

 #elif defined (RTE_ComM_STOP_SEC_CONST_8)
   #undef RTE_ComM_STOP_SEC_CONST_8
   #pragma ghs section rodata=default

 #elif defined (RTE_ComM_STOP_SEC_CONST_ASIL_D_UNSPECIFIED)
   #undef RTE_ComM_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_ComM_STOP_SEC_CONST_BOOLEAN)
   #undef RTE_ComM_STOP_SEC_CONST_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_ComM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16)
   #undef RTE_ComM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16
   #pragma ghs section rodata=default

 #elif defined (RTE_ComM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32)
   #undef RTE_ComM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32
   #pragma ghs section rodata=default

 #elif defined (RTE_ComM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8)
   #undef RTE_ComM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8
   #pragma ghs section rodata=default

 #elif defined (RTE_ComM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN)
   #undef RTE_ComM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_ComM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED)
   #undef RTE_ComM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_ComM_STOP_SEC_CONST_UNSPECIFIED)
   #undef RTE_ComM_STOP_SEC_CONST_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_ComM_STOP_SEC_INTERNAL_VAR_CLEARED_16)
   #undef RTE_ComM_STOP_SEC_INTERNAL_VAR_CLEARED_16
   #pragma ghs section bss=default

 #elif defined (RTE_ComM_STOP_SEC_INTERNAL_VAR_CLEARED_32)
   #undef RTE_ComM_STOP_SEC_INTERNAL_VAR_CLEARED_32
   #pragma ghs section bss=default

 #elif defined (RTE_ComM_STOP_SEC_INTERNAL_VAR_CLEARED_8)
   #undef RTE_ComM_STOP_SEC_INTERNAL_VAR_CLEARED_8
   #pragma ghs section bss=default

 #elif defined (RTE_ComM_STOP_SEC_INTERNAL_VAR_CLEARED_BOOLEAN)
   #undef RTE_ComM_STOP_SEC_INTERNAL_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_ComM_STOP_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_ComM_STOP_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_ComM_STOP_SEC_INTERNAL_VAR_INIT_16)
   #undef RTE_ComM_STOP_SEC_INTERNAL_VAR_INIT_16
   #error "RTE does not support RTE_ComM_STOP_SEC_INTERNAL_VAR_INIT_16 memory section"

 #elif defined (RTE_ComM_STOP_SEC_INTERNAL_VAR_INIT_32)
   #undef RTE_ComM_STOP_SEC_INTERNAL_VAR_INIT_32
   #error "RTE does not support RTE_ComM_STOP_SEC_INTERNAL_VAR_INIT_32 memory section"

 #elif defined (RTE_ComM_STOP_SEC_INTERNAL_VAR_INIT_8)
   #undef RTE_ComM_STOP_SEC_INTERNAL_VAR_INIT_8
   #error "RTE does not support RTE_ComM_STOP_SEC_INTERNAL_VAR_INIT_8 memory section"

 #elif defined (RTE_ComM_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN)
   #undef RTE_ComM_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN
   #error "RTE does not support RTE_ComM_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN memory section"

 #elif defined (RTE_ComM_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
   #undef RTE_ComM_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
   #error "RTE does not support RTE_ComM_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_STOP_SEC_INTERNAL_VAR_NO_INIT_16)
   #undef RTE_ComM_STOP_SEC_INTERNAL_VAR_NO_INIT_16
   #pragma ghs section bss=default

 #elif defined (RTE_ComM_STOP_SEC_INTERNAL_VAR_NO_INIT_32)
   #undef RTE_ComM_STOP_SEC_INTERNAL_VAR_NO_INIT_32
   #pragma ghs section bss=default

 #elif defined (RTE_ComM_STOP_SEC_INTERNAL_VAR_NO_INIT_8)
   #undef RTE_ComM_STOP_SEC_INTERNAL_VAR_NO_INIT_8
   #pragma ghs section bss=default

 #elif defined (RTE_ComM_STOP_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN)
   #undef RTE_ComM_STOP_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_ComM_STOP_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_ComM_STOP_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16)
   #undef RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32)
   #undef RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8)
   #undef RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16)
   #undef RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32)
   #undef RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8)
   #undef RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_ComM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_CLEARED_16)
   #undef RTE_ComM_STOP_SEC_VAR_CLEARED_16
   #pragma ghs section bss=default

 #elif defined (RTE_ComM_STOP_SEC_VAR_CLEARED_32)
   #undef RTE_ComM_STOP_SEC_VAR_CLEARED_32
   #pragma ghs section bss=default

 #elif defined (RTE_ComM_STOP_SEC_VAR_CLEARED_8)
   #undef RTE_ComM_STOP_SEC_VAR_CLEARED_8
   #pragma ghs section bss=default

 #elif defined (RTE_ComM_STOP_SEC_VAR_CLEARED_BOOLEAN)
   #undef RTE_ComM_STOP_SEC_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_ComM_STOP_SEC_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_ComM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_ComM_STOP_SEC_VAR_FAST_CLEARED_16)
   #undef RTE_ComM_STOP_SEC_VAR_FAST_CLEARED_16
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_FAST_CLEARED_16 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_FAST_CLEARED_32)
   #undef RTE_ComM_STOP_SEC_VAR_FAST_CLEARED_32
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_FAST_CLEARED_32 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_FAST_CLEARED_8)
   #undef RTE_ComM_STOP_SEC_VAR_FAST_CLEARED_8
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_FAST_CLEARED_8 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN)
   #undef RTE_ComM_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
   #undef RTE_ComM_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_FAST_INIT_16)
   #undef RTE_ComM_STOP_SEC_VAR_FAST_INIT_16
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_FAST_INIT_16 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_FAST_INIT_32)
   #undef RTE_ComM_STOP_SEC_VAR_FAST_INIT_32
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_FAST_INIT_32 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_FAST_INIT_8)
   #undef RTE_ComM_STOP_SEC_VAR_FAST_INIT_8
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_FAST_INIT_8 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_FAST_INIT_BOOLEAN)
   #undef RTE_ComM_STOP_SEC_VAR_FAST_INIT_BOOLEAN
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_FAST_INIT_BOOLEAN memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED)
   #undef RTE_ComM_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_FAST_NO_INIT_16)
   #undef RTE_ComM_STOP_SEC_VAR_FAST_NO_INIT_16
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_FAST_NO_INIT_16 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_FAST_NO_INIT_32)
   #undef RTE_ComM_STOP_SEC_VAR_FAST_NO_INIT_32
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_FAST_NO_INIT_32 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_FAST_NO_INIT_8)
   #undef RTE_ComM_STOP_SEC_VAR_FAST_NO_INIT_8
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_FAST_NO_INIT_8 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN)
   #undef RTE_ComM_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED)
   #undef RTE_ComM_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16)
   #undef RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32)
   #undef RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8)
   #undef RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_INIT_16)
   #undef RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_INIT_16
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_INIT_32)
   #undef RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_INIT_32
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_INIT_8)
   #undef RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_INIT_8
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN)
   #undef RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_INIT_16)
   #undef RTE_ComM_STOP_SEC_VAR_INIT_16
   #pragma ghs section data=default

 #elif defined (RTE_ComM_STOP_SEC_VAR_INIT_32)
   #undef RTE_ComM_STOP_SEC_VAR_INIT_32
   #pragma ghs section data=default

 #elif defined (RTE_ComM_STOP_SEC_VAR_INIT_8)
   #undef RTE_ComM_STOP_SEC_VAR_INIT_8
   #pragma ghs section data=default

 #elif defined (RTE_ComM_STOP_SEC_VAR_INIT_BOOLEAN)
   #undef RTE_ComM_STOP_SEC_VAR_INIT_BOOLEAN
   #pragma ghs section data=default

 #elif defined (RTE_ComM_STOP_SEC_VAR_INIT_UNSPECIFIED)
   #undef RTE_ComM_STOP_SEC_VAR_INIT_UNSPECIFIED
   #pragma ghs section data=default

 #elif defined (RTE_ComM_STOP_SEC_VAR_NO_INIT_16)
   #undef RTE_ComM_STOP_SEC_VAR_NO_INIT_16
   #pragma ghs section bss=default

 #elif defined (RTE_ComM_STOP_SEC_VAR_NO_INIT_32)
   #undef RTE_ComM_STOP_SEC_VAR_NO_INIT_32
   #pragma ghs section bss=default

 #elif defined (RTE_ComM_STOP_SEC_VAR_NO_INIT_8)
   #undef RTE_ComM_STOP_SEC_VAR_NO_INIT_8
   #pragma ghs section bss=default

 #elif defined (RTE_ComM_STOP_SEC_VAR_NO_INIT_BOOLEAN)
   #undef RTE_ComM_STOP_SEC_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_ComM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_ComM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_ComM_STOP_SEC_VAR_POWER_ON_CLEARED_16)
   #undef RTE_ComM_STOP_SEC_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_POWER_ON_CLEARED_32)
   #undef RTE_ComM_STOP_SEC_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_POWER_ON_CLEARED_8)
   #undef RTE_ComM_STOP_SEC_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_ComM_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_ComM_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_POWER_ON_INIT_16)
   #undef RTE_ComM_STOP_SEC_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_POWER_ON_INIT_32)
   #undef RTE_ComM_STOP_SEC_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_POWER_ON_INIT_8)
   #undef RTE_ComM_STOP_SEC_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_ComM_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_ComM_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_SAVED_ZONE_16)
   #undef RTE_ComM_STOP_SEC_VAR_SAVED_ZONE_16
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_ComM_STOP_SEC_VAR_SAVED_ZONE_32)
   #undef RTE_ComM_STOP_SEC_VAR_SAVED_ZONE_32
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_ComM_STOP_SEC_VAR_SAVED_ZONE_8)
   #undef RTE_ComM_STOP_SEC_VAR_SAVED_ZONE_8
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_ComM_STOP_SEC_VAR_SAVED_ZONE_BOOLEAN)
   #undef RTE_ComM_STOP_SEC_VAR_SAVED_ZONE_BOOLEAN
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_ComM_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED)
   #undef RTE_ComM_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_ComM_STOP_SEC_VAR_SLOW_CLEARED_16)
   #undef RTE_ComM_STOP_SEC_VAR_SLOW_CLEARED_16
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_SLOW_CLEARED_16 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_SLOW_CLEARED_32)
   #undef RTE_ComM_STOP_SEC_VAR_SLOW_CLEARED_32
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_SLOW_CLEARED_32 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_SLOW_CLEARED_8)
   #undef RTE_ComM_STOP_SEC_VAR_SLOW_CLEARED_8
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_SLOW_CLEARED_8 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN)
   #undef RTE_ComM_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
   #undef RTE_ComM_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_SLOW_INIT_16)
   #undef RTE_ComM_STOP_SEC_VAR_SLOW_INIT_16
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_SLOW_INIT_16 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_SLOW_INIT_32)
   #undef RTE_ComM_STOP_SEC_VAR_SLOW_INIT_32
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_SLOW_INIT_32 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_SLOW_INIT_8)
   #undef RTE_ComM_STOP_SEC_VAR_SLOW_INIT_8
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_SLOW_INIT_8 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_SLOW_INIT_BOOLEAN)
   #undef RTE_ComM_STOP_SEC_VAR_SLOW_INIT_BOOLEAN
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_SLOW_INIT_BOOLEAN memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED)
   #undef RTE_ComM_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_SLOW_NO_INIT_16)
   #undef RTE_ComM_STOP_SEC_VAR_SLOW_NO_INIT_16
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_SLOW_NO_INIT_16 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_SLOW_NO_INIT_32)
   #undef RTE_ComM_STOP_SEC_VAR_SLOW_NO_INIT_32
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_SLOW_NO_INIT_32 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_SLOW_NO_INIT_8)
   #undef RTE_ComM_STOP_SEC_VAR_SLOW_NO_INIT_8
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_SLOW_NO_INIT_8 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN)
   #undef RTE_ComM_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED)
   #undef RTE_ComM_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16)
   #undef RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32)
   #undef RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8)
   #undef RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16)
   #undef RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32)
   #undef RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8)
   #undef RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN)
   #undef RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_ComM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_START_SEC_CALIB_16)
   #undef RTE_Csm_START_SEC_CALIB_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_Csm_START_SEC_CALIB_32)
   #undef RTE_Csm_START_SEC_CALIB_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_Csm_START_SEC_CALIB_8)
   #undef RTE_Csm_START_SEC_CALIB_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_Csm_START_SEC_CALIB_BOOLEAN)
   #undef RTE_Csm_START_SEC_CALIB_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_Csm_START_SEC_CALIB_UNSPECIFIED)
   #undef RTE_Csm_START_SEC_CALIB_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_Csm_START_SEC_CALLOUT_CODE)
   #undef RTE_Csm_START_SEC_CALLOUT_CODE
   #error "RTE does not support RTE_Csm_START_SEC_CALLOUT_CODE memory section"

 #elif defined (RTE_Csm_START_SEC_CARTO_16)
   #undef RTE_Csm_START_SEC_CARTO_16
   #error "RTE does not support RTE_Csm_START_SEC_CARTO_16 memory section"

 #elif defined (RTE_Csm_START_SEC_CARTO_32)
   #undef RTE_Csm_START_SEC_CARTO_32
   #error "RTE does not support RTE_Csm_START_SEC_CARTO_32 memory section"

 #elif defined (RTE_Csm_START_SEC_CARTO_8)
   #undef RTE_Csm_START_SEC_CARTO_8
   #error "RTE does not support RTE_Csm_START_SEC_CARTO_8 memory section"

 #elif defined (RTE_Csm_START_SEC_CARTO_BOOLEAN)
   #undef RTE_Csm_START_SEC_CARTO_BOOLEAN
   #error "RTE does not support RTE_Csm_START_SEC_CARTO_BOOLEAN memory section"

 #elif defined (RTE_Csm_START_SEC_CARTO_UNSPECIFIED)
   #undef RTE_Csm_START_SEC_CARTO_UNSPECIFIED
   #error "RTE does not support RTE_Csm_START_SEC_CARTO_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_START_SEC_CODE)
   #undef RTE_Csm_START_SEC_CODE
   #pragma ghs section text=".text.DEFAULT_CODE"
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_Csm_START_SEC_CODE_FAST)
   #undef RTE_Csm_START_SEC_CODE_FAST
   #error "RTE does not support RTE_Csm_START_SEC_CODE_FAST memory section"

 #elif defined (RTE_Csm_START_SEC_CODE_SLOW)
   #undef RTE_Csm_START_SEC_CODE_SLOW
   #error "RTE does not support RTE_Csm_START_SEC_CODE_SLOW memory section"

 #elif defined (RTE_Csm_START_SEC_CONFIG_DATA_16)
   #undef RTE_Csm_START_SEC_CONFIG_DATA_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_Csm_START_SEC_CONFIG_DATA_32)
   #undef RTE_Csm_START_SEC_CONFIG_DATA_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_Csm_START_SEC_CONFIG_DATA_8)
   #undef RTE_Csm_START_SEC_CONFIG_DATA_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_Csm_START_SEC_CONFIG_DATA_BOOLEAN)
   #undef RTE_Csm_START_SEC_CONFIG_DATA_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_Csm_START_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef RTE_Csm_START_SEC_CONFIG_DATA_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_Csm_START_SEC_CONST_16)
   #undef RTE_Csm_START_SEC_CONST_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_Csm_START_SEC_CONST_32)
   #undef RTE_Csm_START_SEC_CONST_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_Csm_START_SEC_CONST_8)
   #undef RTE_Csm_START_SEC_CONST_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_Csm_START_SEC_CONST_ASIL_D_UNSPECIFIED)
   #undef RTE_Csm_START_SEC_CONST_ASIL_D_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_Csm_START_SEC_CONST_BOOLEAN)
   #undef RTE_Csm_START_SEC_CONST_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_Csm_START_SEC_CONST_SAVED_RECOVERY_ZONE_16)
   #undef RTE_Csm_START_SEC_CONST_SAVED_RECOVERY_ZONE_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_Csm_START_SEC_CONST_SAVED_RECOVERY_ZONE_32)
   #undef RTE_Csm_START_SEC_CONST_SAVED_RECOVERY_ZONE_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_Csm_START_SEC_CONST_SAVED_RECOVERY_ZONE_8)
   #undef RTE_Csm_START_SEC_CONST_SAVED_RECOVERY_ZONE_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_Csm_START_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN)
   #undef RTE_Csm_START_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_Csm_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED)
   #undef RTE_Csm_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_Csm_START_SEC_CONST_UNSPECIFIED)
   #undef RTE_Csm_START_SEC_CONST_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_Csm_START_SEC_INTERNAL_VAR_CLEARED_16)
   #undef RTE_Csm_START_SEC_INTERNAL_VAR_CLEARED_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_Csm_START_SEC_INTERNAL_VAR_CLEARED_32)
   #undef RTE_Csm_START_SEC_INTERNAL_VAR_CLEARED_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_Csm_START_SEC_INTERNAL_VAR_CLEARED_8)
   #undef RTE_Csm_START_SEC_INTERNAL_VAR_CLEARED_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_Csm_START_SEC_INTERNAL_VAR_CLEARED_BOOLEAN)
   #undef RTE_Csm_START_SEC_INTERNAL_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_Csm_START_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_Csm_START_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_Csm_START_SEC_INTERNAL_VAR_INIT_16)
   #undef RTE_Csm_START_SEC_INTERNAL_VAR_INIT_16
   #error "RTE does not support RTE_Csm_START_SEC_INTERNAL_VAR_INIT_16 memory section"

 #elif defined (RTE_Csm_START_SEC_INTERNAL_VAR_INIT_32)
   #undef RTE_Csm_START_SEC_INTERNAL_VAR_INIT_32
   #error "RTE does not support RTE_Csm_START_SEC_INTERNAL_VAR_INIT_32 memory section"

 #elif defined (RTE_Csm_START_SEC_INTERNAL_VAR_INIT_8)
   #undef RTE_Csm_START_SEC_INTERNAL_VAR_INIT_8
   #error "RTE does not support RTE_Csm_START_SEC_INTERNAL_VAR_INIT_8 memory section"

 #elif defined (RTE_Csm_START_SEC_INTERNAL_VAR_INIT_BOOLEAN)
   #undef RTE_Csm_START_SEC_INTERNAL_VAR_INIT_BOOLEAN
   #error "RTE does not support RTE_Csm_START_SEC_INTERNAL_VAR_INIT_BOOLEAN memory section"

 #elif defined (RTE_Csm_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
   #undef RTE_Csm_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Csm_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_START_SEC_INTERNAL_VAR_NO_INIT_16)
   #undef RTE_Csm_START_SEC_INTERNAL_VAR_NO_INIT_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_Csm_START_SEC_INTERNAL_VAR_NO_INIT_32)
   #undef RTE_Csm_START_SEC_INTERNAL_VAR_NO_INIT_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_Csm_START_SEC_INTERNAL_VAR_NO_INIT_8)
   #undef RTE_Csm_START_SEC_INTERNAL_VAR_NO_INIT_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_Csm_START_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN)
   #undef RTE_Csm_START_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_Csm_START_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_Csm_START_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16)
   #undef RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32)
   #undef RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8)
   #undef RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16)
   #undef RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32)
   #undef RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8)
   #undef RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Csm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_CLEARED_16)
   #undef RTE_Csm_START_SEC_VAR_CLEARED_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_Csm_START_SEC_VAR_CLEARED_32)
   #undef RTE_Csm_START_SEC_VAR_CLEARED_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_Csm_START_SEC_VAR_CLEARED_8)
   #undef RTE_Csm_START_SEC_VAR_CLEARED_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_Csm_START_SEC_VAR_CLEARED_BOOLEAN)
   #undef RTE_Csm_START_SEC_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_Csm_START_SEC_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_Csm_START_SEC_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_Csm_START_SEC_VAR_FAST_CLEARED_16)
   #undef RTE_Csm_START_SEC_VAR_FAST_CLEARED_16
   #error "RTE does not support RTE_Csm_START_SEC_VAR_FAST_CLEARED_16 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_FAST_CLEARED_32)
   #undef RTE_Csm_START_SEC_VAR_FAST_CLEARED_32
   #error "RTE does not support RTE_Csm_START_SEC_VAR_FAST_CLEARED_32 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_FAST_CLEARED_8)
   #undef RTE_Csm_START_SEC_VAR_FAST_CLEARED_8
   #error "RTE does not support RTE_Csm_START_SEC_VAR_FAST_CLEARED_8 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_FAST_CLEARED_BOOLEAN)
   #undef RTE_Csm_START_SEC_VAR_FAST_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Csm_START_SEC_VAR_FAST_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
   #undef RTE_Csm_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Csm_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_FAST_INIT_16)
   #undef RTE_Csm_START_SEC_VAR_FAST_INIT_16
   #error "RTE does not support RTE_Csm_START_SEC_VAR_FAST_INIT_16 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_FAST_INIT_32)
   #undef RTE_Csm_START_SEC_VAR_FAST_INIT_32
   #error "RTE does not support RTE_Csm_START_SEC_VAR_FAST_INIT_32 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_FAST_INIT_8)
   #undef RTE_Csm_START_SEC_VAR_FAST_INIT_8
   #error "RTE does not support RTE_Csm_START_SEC_VAR_FAST_INIT_8 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_FAST_INIT_BOOLEAN)
   #undef RTE_Csm_START_SEC_VAR_FAST_INIT_BOOLEAN
   #error "RTE does not support RTE_Csm_START_SEC_VAR_FAST_INIT_BOOLEAN memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_FAST_INIT_UNSPECIFIED)
   #undef RTE_Csm_START_SEC_VAR_FAST_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Csm_START_SEC_VAR_FAST_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_FAST_NO_INIT_16)
   #undef RTE_Csm_START_SEC_VAR_FAST_NO_INIT_16
   #error "RTE does not support RTE_Csm_START_SEC_VAR_FAST_NO_INIT_16 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_FAST_NO_INIT_32)
   #undef RTE_Csm_START_SEC_VAR_FAST_NO_INIT_32
   #error "RTE does not support RTE_Csm_START_SEC_VAR_FAST_NO_INIT_32 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_FAST_NO_INIT_8)
   #undef RTE_Csm_START_SEC_VAR_FAST_NO_INIT_8
   #error "RTE does not support RTE_Csm_START_SEC_VAR_FAST_NO_INIT_8 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_FAST_NO_INIT_BOOLEAN)
   #undef RTE_Csm_START_SEC_VAR_FAST_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_Csm_START_SEC_VAR_FAST_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED)
   #undef RTE_Csm_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Csm_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_FAST_POWER_ON_CLEARED_16)
   #undef RTE_Csm_START_SEC_VAR_FAST_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Csm_START_SEC_VAR_FAST_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_FAST_POWER_ON_CLEARED_32)
   #undef RTE_Csm_START_SEC_VAR_FAST_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Csm_START_SEC_VAR_FAST_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_FAST_POWER_ON_CLEARED_8)
   #undef RTE_Csm_START_SEC_VAR_FAST_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Csm_START_SEC_VAR_FAST_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Csm_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Csm_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Csm_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Csm_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_FAST_POWER_ON_INIT_16)
   #undef RTE_Csm_START_SEC_VAR_FAST_POWER_ON_INIT_16
   #error "RTE does not support RTE_Csm_START_SEC_VAR_FAST_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_FAST_POWER_ON_INIT_32)
   #undef RTE_Csm_START_SEC_VAR_FAST_POWER_ON_INIT_32
   #error "RTE does not support RTE_Csm_START_SEC_VAR_FAST_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_FAST_POWER_ON_INIT_8)
   #undef RTE_Csm_START_SEC_VAR_FAST_POWER_ON_INIT_8
   #error "RTE does not support RTE_Csm_START_SEC_VAR_FAST_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Csm_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Csm_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Csm_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Csm_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_INIT_16)
   #undef RTE_Csm_START_SEC_VAR_INIT_16
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_Csm_START_SEC_VAR_INIT_32)
   #undef RTE_Csm_START_SEC_VAR_INIT_32
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_Csm_START_SEC_VAR_INIT_8)
   #undef RTE_Csm_START_SEC_VAR_INIT_8
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_Csm_START_SEC_VAR_INIT_BOOLEAN)
   #undef RTE_Csm_START_SEC_VAR_INIT_BOOLEAN
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_Csm_START_SEC_VAR_INIT_UNSPECIFIED)
   #undef RTE_Csm_START_SEC_VAR_INIT_UNSPECIFIED
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_Csm_START_SEC_VAR_NO_INIT_16)
   #undef RTE_Csm_START_SEC_VAR_NO_INIT_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_Csm_START_SEC_VAR_NO_INIT_32)
   #undef RTE_Csm_START_SEC_VAR_NO_INIT_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_Csm_START_SEC_VAR_NO_INIT_8)
   #undef RTE_Csm_START_SEC_VAR_NO_INIT_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_Csm_START_SEC_VAR_NO_INIT_BOOLEAN)
   #undef RTE_Csm_START_SEC_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_Csm_START_SEC_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_Csm_START_SEC_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_Csm_START_SEC_VAR_POWER_ON_CLEARED_16)
   #undef RTE_Csm_START_SEC_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Csm_START_SEC_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_POWER_ON_CLEARED_32)
   #undef RTE_Csm_START_SEC_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Csm_START_SEC_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_POWER_ON_CLEARED_8)
   #undef RTE_Csm_START_SEC_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Csm_START_SEC_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Csm_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Csm_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Csm_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Csm_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_POWER_ON_INIT_16)
   #undef RTE_Csm_START_SEC_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_Csm_START_SEC_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_POWER_ON_INIT_32)
   #undef RTE_Csm_START_SEC_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_Csm_START_SEC_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_POWER_ON_INIT_8)
   #undef RTE_Csm_START_SEC_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_Csm_START_SEC_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Csm_START_SEC_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Csm_START_SEC_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Csm_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Csm_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_SAVED_ZONE_16)
   #undef RTE_Csm_START_SEC_VAR_SAVED_ZONE_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_Csm_START_SEC_VAR_SAVED_ZONE_32)
   #undef RTE_Csm_START_SEC_VAR_SAVED_ZONE_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_Csm_START_SEC_VAR_SAVED_ZONE_8)
   #undef RTE_Csm_START_SEC_VAR_SAVED_ZONE_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_Csm_START_SEC_VAR_SAVED_ZONE_BOOLEAN)
   #undef RTE_Csm_START_SEC_VAR_SAVED_ZONE_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_Csm_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED)
   #undef RTE_Csm_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_Csm_START_SEC_VAR_SLOW_CLEARED_16)
   #undef RTE_Csm_START_SEC_VAR_SLOW_CLEARED_16
   #error "RTE does not support RTE_Csm_START_SEC_VAR_SLOW_CLEARED_16 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_SLOW_CLEARED_32)
   #undef RTE_Csm_START_SEC_VAR_SLOW_CLEARED_32
   #error "RTE does not support RTE_Csm_START_SEC_VAR_SLOW_CLEARED_32 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_SLOW_CLEARED_8)
   #undef RTE_Csm_START_SEC_VAR_SLOW_CLEARED_8
   #error "RTE does not support RTE_Csm_START_SEC_VAR_SLOW_CLEARED_8 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_SLOW_CLEARED_BOOLEAN)
   #undef RTE_Csm_START_SEC_VAR_SLOW_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Csm_START_SEC_VAR_SLOW_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
   #undef RTE_Csm_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Csm_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_SLOW_INIT_16)
   #undef RTE_Csm_START_SEC_VAR_SLOW_INIT_16
   #error "RTE does not support RTE_Csm_START_SEC_VAR_SLOW_INIT_16 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_SLOW_INIT_32)
   #undef RTE_Csm_START_SEC_VAR_SLOW_INIT_32
   #error "RTE does not support RTE_Csm_START_SEC_VAR_SLOW_INIT_32 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_SLOW_INIT_8)
   #undef RTE_Csm_START_SEC_VAR_SLOW_INIT_8
   #error "RTE does not support RTE_Csm_START_SEC_VAR_SLOW_INIT_8 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_SLOW_INIT_BOOLEAN)
   #undef RTE_Csm_START_SEC_VAR_SLOW_INIT_BOOLEAN
   #error "RTE does not support RTE_Csm_START_SEC_VAR_SLOW_INIT_BOOLEAN memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_SLOW_INIT_UNSPECIFIED)
   #undef RTE_Csm_START_SEC_VAR_SLOW_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Csm_START_SEC_VAR_SLOW_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_SLOW_NO_INIT_16)
   #undef RTE_Csm_START_SEC_VAR_SLOW_NO_INIT_16
   #error "RTE does not support RTE_Csm_START_SEC_VAR_SLOW_NO_INIT_16 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_SLOW_NO_INIT_32)
   #undef RTE_Csm_START_SEC_VAR_SLOW_NO_INIT_32
   #error "RTE does not support RTE_Csm_START_SEC_VAR_SLOW_NO_INIT_32 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_SLOW_NO_INIT_8)
   #undef RTE_Csm_START_SEC_VAR_SLOW_NO_INIT_8
   #error "RTE does not support RTE_Csm_START_SEC_VAR_SLOW_NO_INIT_8 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN)
   #undef RTE_Csm_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_Csm_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED)
   #undef RTE_Csm_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Csm_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16)
   #undef RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32)
   #undef RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8)
   #undef RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_INIT_16)
   #undef RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_INIT_16
   #error "RTE does not support RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_INIT_32)
   #undef RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_INIT_32
   #error "RTE does not support RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_INIT_8)
   #undef RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_INIT_8
   #error "RTE does not support RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Csm_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_STOP_SEC_CALIB_16)
   #undef RTE_Csm_STOP_SEC_CALIB_16
   #pragma ghs section rodata=default

 #elif defined (RTE_Csm_STOP_SEC_CALIB_32)
   #undef RTE_Csm_STOP_SEC_CALIB_32
   #pragma ghs section rodata=default

 #elif defined (RTE_Csm_STOP_SEC_CALIB_8)
   #undef RTE_Csm_STOP_SEC_CALIB_8
   #pragma ghs section rodata=default

 #elif defined (RTE_Csm_STOP_SEC_CALIB_BOOLEAN)
   #undef RTE_Csm_STOP_SEC_CALIB_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_Csm_STOP_SEC_CALIB_UNSPECIFIED)
   #undef RTE_Csm_STOP_SEC_CALIB_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_Csm_STOP_SEC_CALLOUT_CODE)
   #undef RTE_Csm_STOP_SEC_CALLOUT_CODE
   #error "RTE does not support RTE_Csm_STOP_SEC_CALLOUT_CODE memory section"

 #elif defined (RTE_Csm_STOP_SEC_CARTO_16)
   #undef RTE_Csm_STOP_SEC_CARTO_16
   #error "RTE does not support RTE_Csm_STOP_SEC_CARTO_16 memory section"

 #elif defined (RTE_Csm_STOP_SEC_CARTO_32)
   #undef RTE_Csm_STOP_SEC_CARTO_32
   #error "RTE does not support RTE_Csm_STOP_SEC_CARTO_32 memory section"

 #elif defined (RTE_Csm_STOP_SEC_CARTO_8)
   #undef RTE_Csm_STOP_SEC_CARTO_8
   #error "RTE does not support RTE_Csm_STOP_SEC_CARTO_8 memory section"

 #elif defined (RTE_Csm_STOP_SEC_CARTO_BOOLEAN)
   #undef RTE_Csm_STOP_SEC_CARTO_BOOLEAN
   #error "RTE does not support RTE_Csm_STOP_SEC_CARTO_BOOLEAN memory section"

 #elif defined (RTE_Csm_STOP_SEC_CARTO_UNSPECIFIED)
   #undef RTE_Csm_STOP_SEC_CARTO_UNSPECIFIED
   #error "RTE does not support RTE_Csm_STOP_SEC_CARTO_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_STOP_SEC_CODE)
   #undef RTE_Csm_STOP_SEC_CODE
   #pragma ghs section data=default
   #pragma ghs section bss=default
   #pragma ghs section rodata=default
   #pragma ghs section text=default

 #elif defined (RTE_Csm_STOP_SEC_CODE_FAST)
   #undef RTE_Csm_STOP_SEC_CODE_FAST
   #error "RTE does not support RTE_Csm_STOP_SEC_CODE_FAST memory section"

 #elif defined (RTE_Csm_STOP_SEC_CODE_SLOW)
   #undef RTE_Csm_STOP_SEC_CODE_SLOW
   #error "RTE does not support RTE_Csm_STOP_SEC_CODE_SLOW memory section"

 #elif defined (RTE_Csm_STOP_SEC_CONFIG_DATA_16)
   #undef RTE_Csm_STOP_SEC_CONFIG_DATA_16
   #pragma ghs section rodata=default

 #elif defined (RTE_Csm_STOP_SEC_CONFIG_DATA_32)
   #undef RTE_Csm_STOP_SEC_CONFIG_DATA_32
   #pragma ghs section rodata=default

 #elif defined (RTE_Csm_STOP_SEC_CONFIG_DATA_8)
   #undef RTE_Csm_STOP_SEC_CONFIG_DATA_8
   #pragma ghs section rodata=default

 #elif defined (RTE_Csm_STOP_SEC_CONFIG_DATA_BOOLEAN)
   #undef RTE_Csm_STOP_SEC_CONFIG_DATA_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_Csm_STOP_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef RTE_Csm_STOP_SEC_CONFIG_DATA_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_Csm_STOP_SEC_CONST_16)
   #undef RTE_Csm_STOP_SEC_CONST_16
   #pragma ghs section rodata=default

 #elif defined (RTE_Csm_STOP_SEC_CONST_32)
   #undef RTE_Csm_STOP_SEC_CONST_32
   #pragma ghs section rodata=default

 #elif defined (RTE_Csm_STOP_SEC_CONST_8)
   #undef RTE_Csm_STOP_SEC_CONST_8
   #pragma ghs section rodata=default

 #elif defined (RTE_Csm_STOP_SEC_CONST_ASIL_D_UNSPECIFIED)
   #undef RTE_Csm_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_Csm_STOP_SEC_CONST_BOOLEAN)
   #undef RTE_Csm_STOP_SEC_CONST_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_Csm_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16)
   #undef RTE_Csm_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16
   #pragma ghs section rodata=default

 #elif defined (RTE_Csm_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32)
   #undef RTE_Csm_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32
   #pragma ghs section rodata=default

 #elif defined (RTE_Csm_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8)
   #undef RTE_Csm_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8
   #pragma ghs section rodata=default

 #elif defined (RTE_Csm_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN)
   #undef RTE_Csm_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_Csm_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED)
   #undef RTE_Csm_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_Csm_STOP_SEC_CONST_UNSPECIFIED)
   #undef RTE_Csm_STOP_SEC_CONST_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_Csm_STOP_SEC_INTERNAL_VAR_CLEARED_16)
   #undef RTE_Csm_STOP_SEC_INTERNAL_VAR_CLEARED_16
   #pragma ghs section bss=default

 #elif defined (RTE_Csm_STOP_SEC_INTERNAL_VAR_CLEARED_32)
   #undef RTE_Csm_STOP_SEC_INTERNAL_VAR_CLEARED_32
   #pragma ghs section bss=default

 #elif defined (RTE_Csm_STOP_SEC_INTERNAL_VAR_CLEARED_8)
   #undef RTE_Csm_STOP_SEC_INTERNAL_VAR_CLEARED_8
   #pragma ghs section bss=default

 #elif defined (RTE_Csm_STOP_SEC_INTERNAL_VAR_CLEARED_BOOLEAN)
   #undef RTE_Csm_STOP_SEC_INTERNAL_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_Csm_STOP_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_Csm_STOP_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_Csm_STOP_SEC_INTERNAL_VAR_INIT_16)
   #undef RTE_Csm_STOP_SEC_INTERNAL_VAR_INIT_16
   #error "RTE does not support RTE_Csm_STOP_SEC_INTERNAL_VAR_INIT_16 memory section"

 #elif defined (RTE_Csm_STOP_SEC_INTERNAL_VAR_INIT_32)
   #undef RTE_Csm_STOP_SEC_INTERNAL_VAR_INIT_32
   #error "RTE does not support RTE_Csm_STOP_SEC_INTERNAL_VAR_INIT_32 memory section"

 #elif defined (RTE_Csm_STOP_SEC_INTERNAL_VAR_INIT_8)
   #undef RTE_Csm_STOP_SEC_INTERNAL_VAR_INIT_8
   #error "RTE does not support RTE_Csm_STOP_SEC_INTERNAL_VAR_INIT_8 memory section"

 #elif defined (RTE_Csm_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN)
   #undef RTE_Csm_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN
   #error "RTE does not support RTE_Csm_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN memory section"

 #elif defined (RTE_Csm_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
   #undef RTE_Csm_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Csm_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_STOP_SEC_INTERNAL_VAR_NO_INIT_16)
   #undef RTE_Csm_STOP_SEC_INTERNAL_VAR_NO_INIT_16
   #pragma ghs section bss=default

 #elif defined (RTE_Csm_STOP_SEC_INTERNAL_VAR_NO_INIT_32)
   #undef RTE_Csm_STOP_SEC_INTERNAL_VAR_NO_INIT_32
   #pragma ghs section bss=default

 #elif defined (RTE_Csm_STOP_SEC_INTERNAL_VAR_NO_INIT_8)
   #undef RTE_Csm_STOP_SEC_INTERNAL_VAR_NO_INIT_8
   #pragma ghs section bss=default

 #elif defined (RTE_Csm_STOP_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN)
   #undef RTE_Csm_STOP_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_Csm_STOP_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_Csm_STOP_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16)
   #undef RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32)
   #undef RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8)
   #undef RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16)
   #undef RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32)
   #undef RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8)
   #undef RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Csm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_CLEARED_16)
   #undef RTE_Csm_STOP_SEC_VAR_CLEARED_16
   #pragma ghs section bss=default

 #elif defined (RTE_Csm_STOP_SEC_VAR_CLEARED_32)
   #undef RTE_Csm_STOP_SEC_VAR_CLEARED_32
   #pragma ghs section bss=default

 #elif defined (RTE_Csm_STOP_SEC_VAR_CLEARED_8)
   #undef RTE_Csm_STOP_SEC_VAR_CLEARED_8
   #pragma ghs section bss=default

 #elif defined (RTE_Csm_STOP_SEC_VAR_CLEARED_BOOLEAN)
   #undef RTE_Csm_STOP_SEC_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_Csm_STOP_SEC_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_Csm_STOP_SEC_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_Csm_STOP_SEC_VAR_FAST_CLEARED_16)
   #undef RTE_Csm_STOP_SEC_VAR_FAST_CLEARED_16
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_FAST_CLEARED_16 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_FAST_CLEARED_32)
   #undef RTE_Csm_STOP_SEC_VAR_FAST_CLEARED_32
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_FAST_CLEARED_32 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_FAST_CLEARED_8)
   #undef RTE_Csm_STOP_SEC_VAR_FAST_CLEARED_8
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_FAST_CLEARED_8 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN)
   #undef RTE_Csm_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
   #undef RTE_Csm_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_FAST_INIT_16)
   #undef RTE_Csm_STOP_SEC_VAR_FAST_INIT_16
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_FAST_INIT_16 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_FAST_INIT_32)
   #undef RTE_Csm_STOP_SEC_VAR_FAST_INIT_32
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_FAST_INIT_32 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_FAST_INIT_8)
   #undef RTE_Csm_STOP_SEC_VAR_FAST_INIT_8
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_FAST_INIT_8 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_FAST_INIT_BOOLEAN)
   #undef RTE_Csm_STOP_SEC_VAR_FAST_INIT_BOOLEAN
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_FAST_INIT_BOOLEAN memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED)
   #undef RTE_Csm_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_FAST_NO_INIT_16)
   #undef RTE_Csm_STOP_SEC_VAR_FAST_NO_INIT_16
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_FAST_NO_INIT_16 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_FAST_NO_INIT_32)
   #undef RTE_Csm_STOP_SEC_VAR_FAST_NO_INIT_32
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_FAST_NO_INIT_32 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_FAST_NO_INIT_8)
   #undef RTE_Csm_STOP_SEC_VAR_FAST_NO_INIT_8
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_FAST_NO_INIT_8 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN)
   #undef RTE_Csm_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED)
   #undef RTE_Csm_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16)
   #undef RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32)
   #undef RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8)
   #undef RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_INIT_16)
   #undef RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_INIT_16
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_INIT_32)
   #undef RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_INIT_32
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_INIT_8)
   #undef RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_INIT_8
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_INIT_16)
   #undef RTE_Csm_STOP_SEC_VAR_INIT_16
   #pragma ghs section data=default

 #elif defined (RTE_Csm_STOP_SEC_VAR_INIT_32)
   #undef RTE_Csm_STOP_SEC_VAR_INIT_32
   #pragma ghs section data=default

 #elif defined (RTE_Csm_STOP_SEC_VAR_INIT_8)
   #undef RTE_Csm_STOP_SEC_VAR_INIT_8
   #pragma ghs section data=default

 #elif defined (RTE_Csm_STOP_SEC_VAR_INIT_BOOLEAN)
   #undef RTE_Csm_STOP_SEC_VAR_INIT_BOOLEAN
   #pragma ghs section data=default

 #elif defined (RTE_Csm_STOP_SEC_VAR_INIT_UNSPECIFIED)
   #undef RTE_Csm_STOP_SEC_VAR_INIT_UNSPECIFIED
   #pragma ghs section data=default

 #elif defined (RTE_Csm_STOP_SEC_VAR_NO_INIT_16)
   #undef RTE_Csm_STOP_SEC_VAR_NO_INIT_16
   #pragma ghs section bss=default

 #elif defined (RTE_Csm_STOP_SEC_VAR_NO_INIT_32)
   #undef RTE_Csm_STOP_SEC_VAR_NO_INIT_32
   #pragma ghs section bss=default

 #elif defined (RTE_Csm_STOP_SEC_VAR_NO_INIT_8)
   #undef RTE_Csm_STOP_SEC_VAR_NO_INIT_8
   #pragma ghs section bss=default

 #elif defined (RTE_Csm_STOP_SEC_VAR_NO_INIT_BOOLEAN)
   #undef RTE_Csm_STOP_SEC_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_Csm_STOP_SEC_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_Csm_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_Csm_STOP_SEC_VAR_POWER_ON_CLEARED_16)
   #undef RTE_Csm_STOP_SEC_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_POWER_ON_CLEARED_32)
   #undef RTE_Csm_STOP_SEC_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_POWER_ON_CLEARED_8)
   #undef RTE_Csm_STOP_SEC_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Csm_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Csm_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_POWER_ON_INIT_16)
   #undef RTE_Csm_STOP_SEC_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_POWER_ON_INIT_32)
   #undef RTE_Csm_STOP_SEC_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_POWER_ON_INIT_8)
   #undef RTE_Csm_STOP_SEC_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Csm_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Csm_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_SAVED_ZONE_16)
   #undef RTE_Csm_STOP_SEC_VAR_SAVED_ZONE_16
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_Csm_STOP_SEC_VAR_SAVED_ZONE_32)
   #undef RTE_Csm_STOP_SEC_VAR_SAVED_ZONE_32
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_Csm_STOP_SEC_VAR_SAVED_ZONE_8)
   #undef RTE_Csm_STOP_SEC_VAR_SAVED_ZONE_8
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_Csm_STOP_SEC_VAR_SAVED_ZONE_BOOLEAN)
   #undef RTE_Csm_STOP_SEC_VAR_SAVED_ZONE_BOOLEAN
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_Csm_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED)
   #undef RTE_Csm_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_Csm_STOP_SEC_VAR_SLOW_CLEARED_16)
   #undef RTE_Csm_STOP_SEC_VAR_SLOW_CLEARED_16
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_SLOW_CLEARED_16 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_SLOW_CLEARED_32)
   #undef RTE_Csm_STOP_SEC_VAR_SLOW_CLEARED_32
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_SLOW_CLEARED_32 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_SLOW_CLEARED_8)
   #undef RTE_Csm_STOP_SEC_VAR_SLOW_CLEARED_8
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_SLOW_CLEARED_8 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN)
   #undef RTE_Csm_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
   #undef RTE_Csm_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_SLOW_INIT_16)
   #undef RTE_Csm_STOP_SEC_VAR_SLOW_INIT_16
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_SLOW_INIT_16 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_SLOW_INIT_32)
   #undef RTE_Csm_STOP_SEC_VAR_SLOW_INIT_32
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_SLOW_INIT_32 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_SLOW_INIT_8)
   #undef RTE_Csm_STOP_SEC_VAR_SLOW_INIT_8
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_SLOW_INIT_8 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_SLOW_INIT_BOOLEAN)
   #undef RTE_Csm_STOP_SEC_VAR_SLOW_INIT_BOOLEAN
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_SLOW_INIT_BOOLEAN memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED)
   #undef RTE_Csm_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_SLOW_NO_INIT_16)
   #undef RTE_Csm_STOP_SEC_VAR_SLOW_NO_INIT_16
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_SLOW_NO_INIT_16 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_SLOW_NO_INIT_32)
   #undef RTE_Csm_STOP_SEC_VAR_SLOW_NO_INIT_32
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_SLOW_NO_INIT_32 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_SLOW_NO_INIT_8)
   #undef RTE_Csm_STOP_SEC_VAR_SLOW_NO_INIT_8
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_SLOW_NO_INIT_8 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN)
   #undef RTE_Csm_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED)
   #undef RTE_Csm_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16)
   #undef RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32)
   #undef RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8)
   #undef RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16)
   #undef RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32)
   #undef RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8)
   #undef RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Csm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_DET_START_SEC_CALIB_16)
   #undef RTE_DET_START_SEC_CALIB_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_DET_START_SEC_CALIB_32)
   #undef RTE_DET_START_SEC_CALIB_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_DET_START_SEC_CALIB_8)
   #undef RTE_DET_START_SEC_CALIB_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_DET_START_SEC_CALIB_BOOLEAN)
   #undef RTE_DET_START_SEC_CALIB_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_DET_START_SEC_CALIB_UNSPECIFIED)
   #undef RTE_DET_START_SEC_CALIB_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_DET_START_SEC_CALLOUT_CODE)
   #undef RTE_DET_START_SEC_CALLOUT_CODE
   #error "RTE does not support RTE_DET_START_SEC_CALLOUT_CODE memory section"

 #elif defined (RTE_DET_START_SEC_CARTO_16)
   #undef RTE_DET_START_SEC_CARTO_16
   #error "RTE does not support RTE_DET_START_SEC_CARTO_16 memory section"

 #elif defined (RTE_DET_START_SEC_CARTO_32)
   #undef RTE_DET_START_SEC_CARTO_32
   #error "RTE does not support RTE_DET_START_SEC_CARTO_32 memory section"

 #elif defined (RTE_DET_START_SEC_CARTO_8)
   #undef RTE_DET_START_SEC_CARTO_8
   #error "RTE does not support RTE_DET_START_SEC_CARTO_8 memory section"

 #elif defined (RTE_DET_START_SEC_CARTO_BOOLEAN)
   #undef RTE_DET_START_SEC_CARTO_BOOLEAN
   #error "RTE does not support RTE_DET_START_SEC_CARTO_BOOLEAN memory section"

 #elif defined (RTE_DET_START_SEC_CARTO_UNSPECIFIED)
   #undef RTE_DET_START_SEC_CARTO_UNSPECIFIED
   #error "RTE does not support RTE_DET_START_SEC_CARTO_UNSPECIFIED memory section"

 #elif defined (RTE_DET_START_SEC_CODE)
   #undef RTE_DET_START_SEC_CODE
   #pragma ghs section text=".text.DEFAULT_CODE"
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_DET_START_SEC_CODE_FAST)
   #undef RTE_DET_START_SEC_CODE_FAST
   #error "RTE does not support RTE_DET_START_SEC_CODE_FAST memory section"

 #elif defined (RTE_DET_START_SEC_CODE_SLOW)
   #undef RTE_DET_START_SEC_CODE_SLOW
   #error "RTE does not support RTE_DET_START_SEC_CODE_SLOW memory section"

 #elif defined (RTE_DET_START_SEC_CONFIG_DATA_16)
   #undef RTE_DET_START_SEC_CONFIG_DATA_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_DET_START_SEC_CONFIG_DATA_32)
   #undef RTE_DET_START_SEC_CONFIG_DATA_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_DET_START_SEC_CONFIG_DATA_8)
   #undef RTE_DET_START_SEC_CONFIG_DATA_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_DET_START_SEC_CONFIG_DATA_BOOLEAN)
   #undef RTE_DET_START_SEC_CONFIG_DATA_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_DET_START_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef RTE_DET_START_SEC_CONFIG_DATA_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_DET_START_SEC_CONST_16)
   #undef RTE_DET_START_SEC_CONST_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_DET_START_SEC_CONST_32)
   #undef RTE_DET_START_SEC_CONST_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_DET_START_SEC_CONST_8)
   #undef RTE_DET_START_SEC_CONST_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_DET_START_SEC_CONST_ASIL_D_UNSPECIFIED)
   #undef RTE_DET_START_SEC_CONST_ASIL_D_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_DET_START_SEC_CONST_BOOLEAN)
   #undef RTE_DET_START_SEC_CONST_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_DET_START_SEC_CONST_SAVED_RECOVERY_ZONE_16)
   #undef RTE_DET_START_SEC_CONST_SAVED_RECOVERY_ZONE_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_DET_START_SEC_CONST_SAVED_RECOVERY_ZONE_32)
   #undef RTE_DET_START_SEC_CONST_SAVED_RECOVERY_ZONE_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_DET_START_SEC_CONST_SAVED_RECOVERY_ZONE_8)
   #undef RTE_DET_START_SEC_CONST_SAVED_RECOVERY_ZONE_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_DET_START_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN)
   #undef RTE_DET_START_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_DET_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED)
   #undef RTE_DET_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_DET_START_SEC_CONST_UNSPECIFIED)
   #undef RTE_DET_START_SEC_CONST_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_DET_START_SEC_INTERNAL_VAR_CLEARED_16)
   #undef RTE_DET_START_SEC_INTERNAL_VAR_CLEARED_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_DET_START_SEC_INTERNAL_VAR_CLEARED_32)
   #undef RTE_DET_START_SEC_INTERNAL_VAR_CLEARED_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_DET_START_SEC_INTERNAL_VAR_CLEARED_8)
   #undef RTE_DET_START_SEC_INTERNAL_VAR_CLEARED_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_DET_START_SEC_INTERNAL_VAR_CLEARED_BOOLEAN)
   #undef RTE_DET_START_SEC_INTERNAL_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_DET_START_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_DET_START_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_DET_START_SEC_INTERNAL_VAR_INIT_16)
   #undef RTE_DET_START_SEC_INTERNAL_VAR_INIT_16
   #error "RTE does not support RTE_DET_START_SEC_INTERNAL_VAR_INIT_16 memory section"

 #elif defined (RTE_DET_START_SEC_INTERNAL_VAR_INIT_32)
   #undef RTE_DET_START_SEC_INTERNAL_VAR_INIT_32
   #error "RTE does not support RTE_DET_START_SEC_INTERNAL_VAR_INIT_32 memory section"

 #elif defined (RTE_DET_START_SEC_INTERNAL_VAR_INIT_8)
   #undef RTE_DET_START_SEC_INTERNAL_VAR_INIT_8
   #error "RTE does not support RTE_DET_START_SEC_INTERNAL_VAR_INIT_8 memory section"

 #elif defined (RTE_DET_START_SEC_INTERNAL_VAR_INIT_BOOLEAN)
   #undef RTE_DET_START_SEC_INTERNAL_VAR_INIT_BOOLEAN
   #error "RTE does not support RTE_DET_START_SEC_INTERNAL_VAR_INIT_BOOLEAN memory section"

 #elif defined (RTE_DET_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
   #undef RTE_DET_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
   #error "RTE does not support RTE_DET_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_DET_START_SEC_INTERNAL_VAR_NO_INIT_16)
   #undef RTE_DET_START_SEC_INTERNAL_VAR_NO_INIT_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_DET_START_SEC_INTERNAL_VAR_NO_INIT_32)
   #undef RTE_DET_START_SEC_INTERNAL_VAR_NO_INIT_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_DET_START_SEC_INTERNAL_VAR_NO_INIT_8)
   #undef RTE_DET_START_SEC_INTERNAL_VAR_NO_INIT_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_DET_START_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN)
   #undef RTE_DET_START_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_DET_START_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_DET_START_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16)
   #undef RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32)
   #undef RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8)
   #undef RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16)
   #undef RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32)
   #undef RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8)
   #undef RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_DET_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_DET_START_SEC_VAR_CLEARED_16)
   #undef RTE_DET_START_SEC_VAR_CLEARED_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_DET_START_SEC_VAR_CLEARED_32)
   #undef RTE_DET_START_SEC_VAR_CLEARED_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_DET_START_SEC_VAR_CLEARED_8)
   #undef RTE_DET_START_SEC_VAR_CLEARED_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_DET_START_SEC_VAR_CLEARED_BOOLEAN)
   #undef RTE_DET_START_SEC_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_DET_START_SEC_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_DET_START_SEC_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_DET_START_SEC_VAR_FAST_CLEARED_16)
   #undef RTE_DET_START_SEC_VAR_FAST_CLEARED_16
   #error "RTE does not support RTE_DET_START_SEC_VAR_FAST_CLEARED_16 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_FAST_CLEARED_32)
   #undef RTE_DET_START_SEC_VAR_FAST_CLEARED_32
   #error "RTE does not support RTE_DET_START_SEC_VAR_FAST_CLEARED_32 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_FAST_CLEARED_8)
   #undef RTE_DET_START_SEC_VAR_FAST_CLEARED_8
   #error "RTE does not support RTE_DET_START_SEC_VAR_FAST_CLEARED_8 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_FAST_CLEARED_BOOLEAN)
   #undef RTE_DET_START_SEC_VAR_FAST_CLEARED_BOOLEAN
   #error "RTE does not support RTE_DET_START_SEC_VAR_FAST_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_DET_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
   #undef RTE_DET_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_DET_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_DET_START_SEC_VAR_FAST_INIT_16)
   #undef RTE_DET_START_SEC_VAR_FAST_INIT_16
   #error "RTE does not support RTE_DET_START_SEC_VAR_FAST_INIT_16 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_FAST_INIT_32)
   #undef RTE_DET_START_SEC_VAR_FAST_INIT_32
   #error "RTE does not support RTE_DET_START_SEC_VAR_FAST_INIT_32 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_FAST_INIT_8)
   #undef RTE_DET_START_SEC_VAR_FAST_INIT_8
   #error "RTE does not support RTE_DET_START_SEC_VAR_FAST_INIT_8 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_FAST_INIT_BOOLEAN)
   #undef RTE_DET_START_SEC_VAR_FAST_INIT_BOOLEAN
   #error "RTE does not support RTE_DET_START_SEC_VAR_FAST_INIT_BOOLEAN memory section"

 #elif defined (RTE_DET_START_SEC_VAR_FAST_INIT_UNSPECIFIED)
   #undef RTE_DET_START_SEC_VAR_FAST_INIT_UNSPECIFIED
   #error "RTE does not support RTE_DET_START_SEC_VAR_FAST_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_DET_START_SEC_VAR_FAST_NO_INIT_16)
   #undef RTE_DET_START_SEC_VAR_FAST_NO_INIT_16
   #error "RTE does not support RTE_DET_START_SEC_VAR_FAST_NO_INIT_16 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_FAST_NO_INIT_32)
   #undef RTE_DET_START_SEC_VAR_FAST_NO_INIT_32
   #error "RTE does not support RTE_DET_START_SEC_VAR_FAST_NO_INIT_32 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_FAST_NO_INIT_8)
   #undef RTE_DET_START_SEC_VAR_FAST_NO_INIT_8
   #error "RTE does not support RTE_DET_START_SEC_VAR_FAST_NO_INIT_8 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_FAST_NO_INIT_BOOLEAN)
   #undef RTE_DET_START_SEC_VAR_FAST_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_DET_START_SEC_VAR_FAST_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_DET_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED)
   #undef RTE_DET_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_DET_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_DET_START_SEC_VAR_FAST_POWER_ON_CLEARED_16)
   #undef RTE_DET_START_SEC_VAR_FAST_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_DET_START_SEC_VAR_FAST_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_FAST_POWER_ON_CLEARED_32)
   #undef RTE_DET_START_SEC_VAR_FAST_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_DET_START_SEC_VAR_FAST_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_FAST_POWER_ON_CLEARED_8)
   #undef RTE_DET_START_SEC_VAR_FAST_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_DET_START_SEC_VAR_FAST_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_DET_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_DET_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_DET_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_DET_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_DET_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_DET_START_SEC_VAR_FAST_POWER_ON_INIT_16)
   #undef RTE_DET_START_SEC_VAR_FAST_POWER_ON_INIT_16
   #error "RTE does not support RTE_DET_START_SEC_VAR_FAST_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_FAST_POWER_ON_INIT_32)
   #undef RTE_DET_START_SEC_VAR_FAST_POWER_ON_INIT_32
   #error "RTE does not support RTE_DET_START_SEC_VAR_FAST_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_FAST_POWER_ON_INIT_8)
   #undef RTE_DET_START_SEC_VAR_FAST_POWER_ON_INIT_8
   #error "RTE does not support RTE_DET_START_SEC_VAR_FAST_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN)
   #undef RTE_DET_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_DET_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_DET_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_DET_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_DET_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_DET_START_SEC_VAR_INIT_16)
   #undef RTE_DET_START_SEC_VAR_INIT_16
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_DET_START_SEC_VAR_INIT_32)
   #undef RTE_DET_START_SEC_VAR_INIT_32
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_DET_START_SEC_VAR_INIT_8)
   #undef RTE_DET_START_SEC_VAR_INIT_8
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_DET_START_SEC_VAR_INIT_BOOLEAN)
   #undef RTE_DET_START_SEC_VAR_INIT_BOOLEAN
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_DET_START_SEC_VAR_INIT_UNSPECIFIED)
   #undef RTE_DET_START_SEC_VAR_INIT_UNSPECIFIED
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_DET_START_SEC_VAR_NO_INIT_16)
   #undef RTE_DET_START_SEC_VAR_NO_INIT_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_DET_START_SEC_VAR_NO_INIT_32)
   #undef RTE_DET_START_SEC_VAR_NO_INIT_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_DET_START_SEC_VAR_NO_INIT_8)
   #undef RTE_DET_START_SEC_VAR_NO_INIT_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_DET_START_SEC_VAR_NO_INIT_BOOLEAN)
   #undef RTE_DET_START_SEC_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_DET_START_SEC_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_DET_START_SEC_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_DET_START_SEC_VAR_POWER_ON_CLEARED_16)
   #undef RTE_DET_START_SEC_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_DET_START_SEC_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_POWER_ON_CLEARED_32)
   #undef RTE_DET_START_SEC_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_DET_START_SEC_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_POWER_ON_CLEARED_8)
   #undef RTE_DET_START_SEC_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_DET_START_SEC_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_DET_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_DET_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_DET_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_DET_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_DET_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_DET_START_SEC_VAR_POWER_ON_INIT_16)
   #undef RTE_DET_START_SEC_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_DET_START_SEC_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_POWER_ON_INIT_32)
   #undef RTE_DET_START_SEC_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_DET_START_SEC_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_POWER_ON_INIT_8)
   #undef RTE_DET_START_SEC_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_DET_START_SEC_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_DET_START_SEC_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_DET_START_SEC_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_DET_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_DET_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_DET_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_DET_START_SEC_VAR_SAVED_ZONE_16)
   #undef RTE_DET_START_SEC_VAR_SAVED_ZONE_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_DET_START_SEC_VAR_SAVED_ZONE_32)
   #undef RTE_DET_START_SEC_VAR_SAVED_ZONE_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_DET_START_SEC_VAR_SAVED_ZONE_8)
   #undef RTE_DET_START_SEC_VAR_SAVED_ZONE_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_DET_START_SEC_VAR_SAVED_ZONE_BOOLEAN)
   #undef RTE_DET_START_SEC_VAR_SAVED_ZONE_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_DET_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED)
   #undef RTE_DET_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_DET_START_SEC_VAR_SLOW_CLEARED_16)
   #undef RTE_DET_START_SEC_VAR_SLOW_CLEARED_16
   #error "RTE does not support RTE_DET_START_SEC_VAR_SLOW_CLEARED_16 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_SLOW_CLEARED_32)
   #undef RTE_DET_START_SEC_VAR_SLOW_CLEARED_32
   #error "RTE does not support RTE_DET_START_SEC_VAR_SLOW_CLEARED_32 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_SLOW_CLEARED_8)
   #undef RTE_DET_START_SEC_VAR_SLOW_CLEARED_8
   #error "RTE does not support RTE_DET_START_SEC_VAR_SLOW_CLEARED_8 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_SLOW_CLEARED_BOOLEAN)
   #undef RTE_DET_START_SEC_VAR_SLOW_CLEARED_BOOLEAN
   #error "RTE does not support RTE_DET_START_SEC_VAR_SLOW_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_DET_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
   #undef RTE_DET_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_DET_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_DET_START_SEC_VAR_SLOW_INIT_16)
   #undef RTE_DET_START_SEC_VAR_SLOW_INIT_16
   #error "RTE does not support RTE_DET_START_SEC_VAR_SLOW_INIT_16 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_SLOW_INIT_32)
   #undef RTE_DET_START_SEC_VAR_SLOW_INIT_32
   #error "RTE does not support RTE_DET_START_SEC_VAR_SLOW_INIT_32 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_SLOW_INIT_8)
   #undef RTE_DET_START_SEC_VAR_SLOW_INIT_8
   #error "RTE does not support RTE_DET_START_SEC_VAR_SLOW_INIT_8 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_SLOW_INIT_BOOLEAN)
   #undef RTE_DET_START_SEC_VAR_SLOW_INIT_BOOLEAN
   #error "RTE does not support RTE_DET_START_SEC_VAR_SLOW_INIT_BOOLEAN memory section"

 #elif defined (RTE_DET_START_SEC_VAR_SLOW_INIT_UNSPECIFIED)
   #undef RTE_DET_START_SEC_VAR_SLOW_INIT_UNSPECIFIED
   #error "RTE does not support RTE_DET_START_SEC_VAR_SLOW_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_DET_START_SEC_VAR_SLOW_NO_INIT_16)
   #undef RTE_DET_START_SEC_VAR_SLOW_NO_INIT_16
   #error "RTE does not support RTE_DET_START_SEC_VAR_SLOW_NO_INIT_16 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_SLOW_NO_INIT_32)
   #undef RTE_DET_START_SEC_VAR_SLOW_NO_INIT_32
   #error "RTE does not support RTE_DET_START_SEC_VAR_SLOW_NO_INIT_32 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_SLOW_NO_INIT_8)
   #undef RTE_DET_START_SEC_VAR_SLOW_NO_INIT_8
   #error "RTE does not support RTE_DET_START_SEC_VAR_SLOW_NO_INIT_8 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN)
   #undef RTE_DET_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_DET_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_DET_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED)
   #undef RTE_DET_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_DET_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_DET_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16)
   #undef RTE_DET_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_DET_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32)
   #undef RTE_DET_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_DET_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8)
   #undef RTE_DET_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_DET_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_DET_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_DET_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_DET_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_DET_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_DET_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_DET_START_SEC_VAR_SLOW_POWER_ON_INIT_16)
   #undef RTE_DET_START_SEC_VAR_SLOW_POWER_ON_INIT_16
   #error "RTE does not support RTE_DET_START_SEC_VAR_SLOW_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_SLOW_POWER_ON_INIT_32)
   #undef RTE_DET_START_SEC_VAR_SLOW_POWER_ON_INIT_32
   #error "RTE does not support RTE_DET_START_SEC_VAR_SLOW_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_SLOW_POWER_ON_INIT_8)
   #undef RTE_DET_START_SEC_VAR_SLOW_POWER_ON_INIT_8
   #error "RTE does not support RTE_DET_START_SEC_VAR_SLOW_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_DET_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN)
   #undef RTE_DET_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_DET_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_DET_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_DET_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_DET_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_DET_STOP_SEC_CALIB_16)
   #undef RTE_DET_STOP_SEC_CALIB_16
   #pragma ghs section rodata=default

 #elif defined (RTE_DET_STOP_SEC_CALIB_32)
   #undef RTE_DET_STOP_SEC_CALIB_32
   #pragma ghs section rodata=default

 #elif defined (RTE_DET_STOP_SEC_CALIB_8)
   #undef RTE_DET_STOP_SEC_CALIB_8
   #pragma ghs section rodata=default

 #elif defined (RTE_DET_STOP_SEC_CALIB_BOOLEAN)
   #undef RTE_DET_STOP_SEC_CALIB_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_DET_STOP_SEC_CALIB_UNSPECIFIED)
   #undef RTE_DET_STOP_SEC_CALIB_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_DET_STOP_SEC_CALLOUT_CODE)
   #undef RTE_DET_STOP_SEC_CALLOUT_CODE
   #error "RTE does not support RTE_DET_STOP_SEC_CALLOUT_CODE memory section"

 #elif defined (RTE_DET_STOP_SEC_CARTO_16)
   #undef RTE_DET_STOP_SEC_CARTO_16
   #error "RTE does not support RTE_DET_STOP_SEC_CARTO_16 memory section"

 #elif defined (RTE_DET_STOP_SEC_CARTO_32)
   #undef RTE_DET_STOP_SEC_CARTO_32
   #error "RTE does not support RTE_DET_STOP_SEC_CARTO_32 memory section"

 #elif defined (RTE_DET_STOP_SEC_CARTO_8)
   #undef RTE_DET_STOP_SEC_CARTO_8
   #error "RTE does not support RTE_DET_STOP_SEC_CARTO_8 memory section"

 #elif defined (RTE_DET_STOP_SEC_CARTO_BOOLEAN)
   #undef RTE_DET_STOP_SEC_CARTO_BOOLEAN
   #error "RTE does not support RTE_DET_STOP_SEC_CARTO_BOOLEAN memory section"

 #elif defined (RTE_DET_STOP_SEC_CARTO_UNSPECIFIED)
   #undef RTE_DET_STOP_SEC_CARTO_UNSPECIFIED
   #error "RTE does not support RTE_DET_STOP_SEC_CARTO_UNSPECIFIED memory section"

 #elif defined (RTE_DET_STOP_SEC_CODE)
   #undef RTE_DET_STOP_SEC_CODE
   #pragma ghs section data=default
   #pragma ghs section bss=default
   #pragma ghs section rodata=default
   #pragma ghs section text=default

 #elif defined (RTE_DET_STOP_SEC_CODE_FAST)
   #undef RTE_DET_STOP_SEC_CODE_FAST
   #error "RTE does not support RTE_DET_STOP_SEC_CODE_FAST memory section"

 #elif defined (RTE_DET_STOP_SEC_CODE_SLOW)
   #undef RTE_DET_STOP_SEC_CODE_SLOW
   #error "RTE does not support RTE_DET_STOP_SEC_CODE_SLOW memory section"

 #elif defined (RTE_DET_STOP_SEC_CONFIG_DATA_16)
   #undef RTE_DET_STOP_SEC_CONFIG_DATA_16
   #pragma ghs section rodata=default

 #elif defined (RTE_DET_STOP_SEC_CONFIG_DATA_32)
   #undef RTE_DET_STOP_SEC_CONFIG_DATA_32
   #pragma ghs section rodata=default

 #elif defined (RTE_DET_STOP_SEC_CONFIG_DATA_8)
   #undef RTE_DET_STOP_SEC_CONFIG_DATA_8
   #pragma ghs section rodata=default

 #elif defined (RTE_DET_STOP_SEC_CONFIG_DATA_BOOLEAN)
   #undef RTE_DET_STOP_SEC_CONFIG_DATA_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_DET_STOP_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef RTE_DET_STOP_SEC_CONFIG_DATA_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_DET_STOP_SEC_CONST_16)
   #undef RTE_DET_STOP_SEC_CONST_16
   #pragma ghs section rodata=default

 #elif defined (RTE_DET_STOP_SEC_CONST_32)
   #undef RTE_DET_STOP_SEC_CONST_32
   #pragma ghs section rodata=default

 #elif defined (RTE_DET_STOP_SEC_CONST_8)
   #undef RTE_DET_STOP_SEC_CONST_8
   #pragma ghs section rodata=default

 #elif defined (RTE_DET_STOP_SEC_CONST_ASIL_D_UNSPECIFIED)
   #undef RTE_DET_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_DET_STOP_SEC_CONST_BOOLEAN)
   #undef RTE_DET_STOP_SEC_CONST_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_DET_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16)
   #undef RTE_DET_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16
   #pragma ghs section rodata=default

 #elif defined (RTE_DET_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32)
   #undef RTE_DET_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32
   #pragma ghs section rodata=default

 #elif defined (RTE_DET_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8)
   #undef RTE_DET_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8
   #pragma ghs section rodata=default

 #elif defined (RTE_DET_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN)
   #undef RTE_DET_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_DET_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED)
   #undef RTE_DET_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_DET_STOP_SEC_CONST_UNSPECIFIED)
   #undef RTE_DET_STOP_SEC_CONST_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_DET_STOP_SEC_INTERNAL_VAR_CLEARED_16)
   #undef RTE_DET_STOP_SEC_INTERNAL_VAR_CLEARED_16
   #pragma ghs section bss=default

 #elif defined (RTE_DET_STOP_SEC_INTERNAL_VAR_CLEARED_32)
   #undef RTE_DET_STOP_SEC_INTERNAL_VAR_CLEARED_32
   #pragma ghs section bss=default

 #elif defined (RTE_DET_STOP_SEC_INTERNAL_VAR_CLEARED_8)
   #undef RTE_DET_STOP_SEC_INTERNAL_VAR_CLEARED_8
   #pragma ghs section bss=default

 #elif defined (RTE_DET_STOP_SEC_INTERNAL_VAR_CLEARED_BOOLEAN)
   #undef RTE_DET_STOP_SEC_INTERNAL_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_DET_STOP_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_DET_STOP_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_DET_STOP_SEC_INTERNAL_VAR_INIT_16)
   #undef RTE_DET_STOP_SEC_INTERNAL_VAR_INIT_16
   #error "RTE does not support RTE_DET_STOP_SEC_INTERNAL_VAR_INIT_16 memory section"

 #elif defined (RTE_DET_STOP_SEC_INTERNAL_VAR_INIT_32)
   #undef RTE_DET_STOP_SEC_INTERNAL_VAR_INIT_32
   #error "RTE does not support RTE_DET_STOP_SEC_INTERNAL_VAR_INIT_32 memory section"

 #elif defined (RTE_DET_STOP_SEC_INTERNAL_VAR_INIT_8)
   #undef RTE_DET_STOP_SEC_INTERNAL_VAR_INIT_8
   #error "RTE does not support RTE_DET_STOP_SEC_INTERNAL_VAR_INIT_8 memory section"

 #elif defined (RTE_DET_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN)
   #undef RTE_DET_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN
   #error "RTE does not support RTE_DET_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN memory section"

 #elif defined (RTE_DET_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
   #undef RTE_DET_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
   #error "RTE does not support RTE_DET_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_DET_STOP_SEC_INTERNAL_VAR_NO_INIT_16)
   #undef RTE_DET_STOP_SEC_INTERNAL_VAR_NO_INIT_16
   #pragma ghs section bss=default

 #elif defined (RTE_DET_STOP_SEC_INTERNAL_VAR_NO_INIT_32)
   #undef RTE_DET_STOP_SEC_INTERNAL_VAR_NO_INIT_32
   #pragma ghs section bss=default

 #elif defined (RTE_DET_STOP_SEC_INTERNAL_VAR_NO_INIT_8)
   #undef RTE_DET_STOP_SEC_INTERNAL_VAR_NO_INIT_8
   #pragma ghs section bss=default

 #elif defined (RTE_DET_STOP_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN)
   #undef RTE_DET_STOP_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_DET_STOP_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_DET_STOP_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16)
   #undef RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32)
   #undef RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8)
   #undef RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16)
   #undef RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32)
   #undef RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8)
   #undef RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_DET_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_CLEARED_16)
   #undef RTE_DET_STOP_SEC_VAR_CLEARED_16
   #pragma ghs section bss=default

 #elif defined (RTE_DET_STOP_SEC_VAR_CLEARED_32)
   #undef RTE_DET_STOP_SEC_VAR_CLEARED_32
   #pragma ghs section bss=default

 #elif defined (RTE_DET_STOP_SEC_VAR_CLEARED_8)
   #undef RTE_DET_STOP_SEC_VAR_CLEARED_8
   #pragma ghs section bss=default

 #elif defined (RTE_DET_STOP_SEC_VAR_CLEARED_BOOLEAN)
   #undef RTE_DET_STOP_SEC_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_DET_STOP_SEC_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_DET_STOP_SEC_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_DET_STOP_SEC_VAR_FAST_CLEARED_16)
   #undef RTE_DET_STOP_SEC_VAR_FAST_CLEARED_16
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_FAST_CLEARED_16 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_FAST_CLEARED_32)
   #undef RTE_DET_STOP_SEC_VAR_FAST_CLEARED_32
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_FAST_CLEARED_32 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_FAST_CLEARED_8)
   #undef RTE_DET_STOP_SEC_VAR_FAST_CLEARED_8
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_FAST_CLEARED_8 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN)
   #undef RTE_DET_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
   #undef RTE_DET_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_FAST_INIT_16)
   #undef RTE_DET_STOP_SEC_VAR_FAST_INIT_16
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_FAST_INIT_16 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_FAST_INIT_32)
   #undef RTE_DET_STOP_SEC_VAR_FAST_INIT_32
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_FAST_INIT_32 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_FAST_INIT_8)
   #undef RTE_DET_STOP_SEC_VAR_FAST_INIT_8
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_FAST_INIT_8 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_FAST_INIT_BOOLEAN)
   #undef RTE_DET_STOP_SEC_VAR_FAST_INIT_BOOLEAN
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_FAST_INIT_BOOLEAN memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED)
   #undef RTE_DET_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_FAST_NO_INIT_16)
   #undef RTE_DET_STOP_SEC_VAR_FAST_NO_INIT_16
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_FAST_NO_INIT_16 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_FAST_NO_INIT_32)
   #undef RTE_DET_STOP_SEC_VAR_FAST_NO_INIT_32
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_FAST_NO_INIT_32 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_FAST_NO_INIT_8)
   #undef RTE_DET_STOP_SEC_VAR_FAST_NO_INIT_8
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_FAST_NO_INIT_8 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN)
   #undef RTE_DET_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED)
   #undef RTE_DET_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16)
   #undef RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32)
   #undef RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8)
   #undef RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_INIT_16)
   #undef RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_INIT_16
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_INIT_32)
   #undef RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_INIT_32
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_INIT_8)
   #undef RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_INIT_8
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN)
   #undef RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_INIT_16)
   #undef RTE_DET_STOP_SEC_VAR_INIT_16
   #pragma ghs section data=default

 #elif defined (RTE_DET_STOP_SEC_VAR_INIT_32)
   #undef RTE_DET_STOP_SEC_VAR_INIT_32
   #pragma ghs section data=default

 #elif defined (RTE_DET_STOP_SEC_VAR_INIT_8)
   #undef RTE_DET_STOP_SEC_VAR_INIT_8
   #pragma ghs section data=default

 #elif defined (RTE_DET_STOP_SEC_VAR_INIT_BOOLEAN)
   #undef RTE_DET_STOP_SEC_VAR_INIT_BOOLEAN
   #pragma ghs section data=default

 #elif defined (RTE_DET_STOP_SEC_VAR_INIT_UNSPECIFIED)
   #undef RTE_DET_STOP_SEC_VAR_INIT_UNSPECIFIED
   #pragma ghs section data=default

 #elif defined (RTE_DET_STOP_SEC_VAR_NO_INIT_16)
   #undef RTE_DET_STOP_SEC_VAR_NO_INIT_16
   #pragma ghs section bss=default

 #elif defined (RTE_DET_STOP_SEC_VAR_NO_INIT_32)
   #undef RTE_DET_STOP_SEC_VAR_NO_INIT_32
   #pragma ghs section bss=default

 #elif defined (RTE_DET_STOP_SEC_VAR_NO_INIT_8)
   #undef RTE_DET_STOP_SEC_VAR_NO_INIT_8
   #pragma ghs section bss=default

 #elif defined (RTE_DET_STOP_SEC_VAR_NO_INIT_BOOLEAN)
   #undef RTE_DET_STOP_SEC_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_DET_STOP_SEC_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_DET_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_DET_STOP_SEC_VAR_POWER_ON_CLEARED_16)
   #undef RTE_DET_STOP_SEC_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_POWER_ON_CLEARED_32)
   #undef RTE_DET_STOP_SEC_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_POWER_ON_CLEARED_8)
   #undef RTE_DET_STOP_SEC_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_DET_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_DET_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_POWER_ON_INIT_16)
   #undef RTE_DET_STOP_SEC_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_POWER_ON_INIT_32)
   #undef RTE_DET_STOP_SEC_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_POWER_ON_INIT_8)
   #undef RTE_DET_STOP_SEC_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_DET_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_DET_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_SAVED_ZONE_16)
   #undef RTE_DET_STOP_SEC_VAR_SAVED_ZONE_16
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_DET_STOP_SEC_VAR_SAVED_ZONE_32)
   #undef RTE_DET_STOP_SEC_VAR_SAVED_ZONE_32
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_DET_STOP_SEC_VAR_SAVED_ZONE_8)
   #undef RTE_DET_STOP_SEC_VAR_SAVED_ZONE_8
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_DET_STOP_SEC_VAR_SAVED_ZONE_BOOLEAN)
   #undef RTE_DET_STOP_SEC_VAR_SAVED_ZONE_BOOLEAN
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_DET_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED)
   #undef RTE_DET_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_DET_STOP_SEC_VAR_SLOW_CLEARED_16)
   #undef RTE_DET_STOP_SEC_VAR_SLOW_CLEARED_16
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_SLOW_CLEARED_16 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_SLOW_CLEARED_32)
   #undef RTE_DET_STOP_SEC_VAR_SLOW_CLEARED_32
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_SLOW_CLEARED_32 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_SLOW_CLEARED_8)
   #undef RTE_DET_STOP_SEC_VAR_SLOW_CLEARED_8
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_SLOW_CLEARED_8 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN)
   #undef RTE_DET_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
   #undef RTE_DET_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_SLOW_INIT_16)
   #undef RTE_DET_STOP_SEC_VAR_SLOW_INIT_16
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_SLOW_INIT_16 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_SLOW_INIT_32)
   #undef RTE_DET_STOP_SEC_VAR_SLOW_INIT_32
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_SLOW_INIT_32 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_SLOW_INIT_8)
   #undef RTE_DET_STOP_SEC_VAR_SLOW_INIT_8
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_SLOW_INIT_8 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_SLOW_INIT_BOOLEAN)
   #undef RTE_DET_STOP_SEC_VAR_SLOW_INIT_BOOLEAN
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_SLOW_INIT_BOOLEAN memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED)
   #undef RTE_DET_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_SLOW_NO_INIT_16)
   #undef RTE_DET_STOP_SEC_VAR_SLOW_NO_INIT_16
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_SLOW_NO_INIT_16 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_SLOW_NO_INIT_32)
   #undef RTE_DET_STOP_SEC_VAR_SLOW_NO_INIT_32
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_SLOW_NO_INIT_32 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_SLOW_NO_INIT_8)
   #undef RTE_DET_STOP_SEC_VAR_SLOW_NO_INIT_8
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_SLOW_NO_INIT_8 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN)
   #undef RTE_DET_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED)
   #undef RTE_DET_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16)
   #undef RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32)
   #undef RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8)
   #undef RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16)
   #undef RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32)
   #undef RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8)
   #undef RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN)
   #undef RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_DET_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_START_SEC_CALIB_16)
   #undef RTE_Dcm_START_SEC_CALIB_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_Dcm_START_SEC_CALIB_32)
   #undef RTE_Dcm_START_SEC_CALIB_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_Dcm_START_SEC_CALIB_8)
   #undef RTE_Dcm_START_SEC_CALIB_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_Dcm_START_SEC_CALIB_BOOLEAN)
   #undef RTE_Dcm_START_SEC_CALIB_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_Dcm_START_SEC_CALIB_UNSPECIFIED)
   #undef RTE_Dcm_START_SEC_CALIB_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_Dcm_START_SEC_CALLOUT_CODE)
   #undef RTE_Dcm_START_SEC_CALLOUT_CODE
   #error "RTE does not support RTE_Dcm_START_SEC_CALLOUT_CODE memory section"

 #elif defined (RTE_Dcm_START_SEC_CARTO_16)
   #undef RTE_Dcm_START_SEC_CARTO_16
   #error "RTE does not support RTE_Dcm_START_SEC_CARTO_16 memory section"

 #elif defined (RTE_Dcm_START_SEC_CARTO_32)
   #undef RTE_Dcm_START_SEC_CARTO_32
   #error "RTE does not support RTE_Dcm_START_SEC_CARTO_32 memory section"

 #elif defined (RTE_Dcm_START_SEC_CARTO_8)
   #undef RTE_Dcm_START_SEC_CARTO_8
   #error "RTE does not support RTE_Dcm_START_SEC_CARTO_8 memory section"

 #elif defined (RTE_Dcm_START_SEC_CARTO_BOOLEAN)
   #undef RTE_Dcm_START_SEC_CARTO_BOOLEAN
   #error "RTE does not support RTE_Dcm_START_SEC_CARTO_BOOLEAN memory section"

 #elif defined (RTE_Dcm_START_SEC_CARTO_UNSPECIFIED)
   #undef RTE_Dcm_START_SEC_CARTO_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_START_SEC_CARTO_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_START_SEC_CODE)
   #undef RTE_Dcm_START_SEC_CODE
   #pragma ghs section text=".text.DEFAULT_CODE"
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_Dcm_START_SEC_CODE_ASIL_D)
   #undef RTE_Dcm_START_SEC_CODE_ASIL_D
   #pragma ghs section text=".text.DEFAULT_CODE"
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_Dcm_START_SEC_CODE_FAST)
   #undef RTE_Dcm_START_SEC_CODE_FAST
   #error "RTE does not support RTE_Dcm_START_SEC_CODE_FAST memory section"

 #elif defined (RTE_Dcm_START_SEC_CODE_SLOW)
   #undef RTE_Dcm_START_SEC_CODE_SLOW
   #error "RTE does not support RTE_Dcm_START_SEC_CODE_SLOW memory section"

 #elif defined (RTE_Dcm_START_SEC_CONFIG_DATA_16)
   #undef RTE_Dcm_START_SEC_CONFIG_DATA_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_Dcm_START_SEC_CONFIG_DATA_32)
   #undef RTE_Dcm_START_SEC_CONFIG_DATA_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_Dcm_START_SEC_CONFIG_DATA_8)
   #undef RTE_Dcm_START_SEC_CONFIG_DATA_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_Dcm_START_SEC_CONFIG_DATA_BOOLEAN)
   #undef RTE_Dcm_START_SEC_CONFIG_DATA_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_Dcm_START_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef RTE_Dcm_START_SEC_CONFIG_DATA_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_Dcm_START_SEC_CONST_16)
   #undef RTE_Dcm_START_SEC_CONST_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_Dcm_START_SEC_CONST_32)
   #undef RTE_Dcm_START_SEC_CONST_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_Dcm_START_SEC_CONST_8)
   #undef RTE_Dcm_START_SEC_CONST_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_Dcm_START_SEC_CONST_ASIL_D_UNSPECIFIED)
   #undef RTE_Dcm_START_SEC_CONST_ASIL_D_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_Dcm_START_SEC_CONST_BOOLEAN)
   #undef RTE_Dcm_START_SEC_CONST_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_Dcm_START_SEC_CONST_SAVED_RECOVERY_ZONE_16)
   #undef RTE_Dcm_START_SEC_CONST_SAVED_RECOVERY_ZONE_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_Dcm_START_SEC_CONST_SAVED_RECOVERY_ZONE_32)
   #undef RTE_Dcm_START_SEC_CONST_SAVED_RECOVERY_ZONE_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_Dcm_START_SEC_CONST_SAVED_RECOVERY_ZONE_8)
   #undef RTE_Dcm_START_SEC_CONST_SAVED_RECOVERY_ZONE_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_Dcm_START_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN)
   #undef RTE_Dcm_START_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_Dcm_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED)
   #undef RTE_Dcm_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_Dcm_START_SEC_CONST_UNSPECIFIED)
   #undef RTE_Dcm_START_SEC_CONST_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_Dcm_START_SEC_INTERNAL_VAR_CLEARED_16)
   #undef RTE_Dcm_START_SEC_INTERNAL_VAR_CLEARED_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_Dcm_START_SEC_INTERNAL_VAR_CLEARED_32)
   #undef RTE_Dcm_START_SEC_INTERNAL_VAR_CLEARED_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_Dcm_START_SEC_INTERNAL_VAR_CLEARED_8)
   #undef RTE_Dcm_START_SEC_INTERNAL_VAR_CLEARED_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_Dcm_START_SEC_INTERNAL_VAR_CLEARED_BOOLEAN)
   #undef RTE_Dcm_START_SEC_INTERNAL_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_Dcm_START_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_Dcm_START_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_Dcm_START_SEC_INTERNAL_VAR_INIT_16)
   #undef RTE_Dcm_START_SEC_INTERNAL_VAR_INIT_16
   #error "RTE does not support RTE_Dcm_START_SEC_INTERNAL_VAR_INIT_16 memory section"

 #elif defined (RTE_Dcm_START_SEC_INTERNAL_VAR_INIT_32)
   #undef RTE_Dcm_START_SEC_INTERNAL_VAR_INIT_32
   #error "RTE does not support RTE_Dcm_START_SEC_INTERNAL_VAR_INIT_32 memory section"

 #elif defined (RTE_Dcm_START_SEC_INTERNAL_VAR_INIT_8)
   #undef RTE_Dcm_START_SEC_INTERNAL_VAR_INIT_8
   #error "RTE does not support RTE_Dcm_START_SEC_INTERNAL_VAR_INIT_8 memory section"

 #elif defined (RTE_Dcm_START_SEC_INTERNAL_VAR_INIT_BOOLEAN)
   #undef RTE_Dcm_START_SEC_INTERNAL_VAR_INIT_BOOLEAN
   #error "RTE does not support RTE_Dcm_START_SEC_INTERNAL_VAR_INIT_BOOLEAN memory section"

 #elif defined (RTE_Dcm_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
   #undef RTE_Dcm_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_START_SEC_INTERNAL_VAR_NO_INIT_16)
   #undef RTE_Dcm_START_SEC_INTERNAL_VAR_NO_INIT_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_Dcm_START_SEC_INTERNAL_VAR_NO_INIT_32)
   #undef RTE_Dcm_START_SEC_INTERNAL_VAR_NO_INIT_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_Dcm_START_SEC_INTERNAL_VAR_NO_INIT_8)
   #undef RTE_Dcm_START_SEC_INTERNAL_VAR_NO_INIT_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_Dcm_START_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN)
   #undef RTE_Dcm_START_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_Dcm_START_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_Dcm_START_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16)
   #undef RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32)
   #undef RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8)
   #undef RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16)
   #undef RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32)
   #undef RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8)
   #undef RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_CLEARED_16)
   #undef RTE_Dcm_START_SEC_VAR_CLEARED_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_Dcm_START_SEC_VAR_CLEARED_32)
   #undef RTE_Dcm_START_SEC_VAR_CLEARED_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_Dcm_START_SEC_VAR_CLEARED_8)
   #undef RTE_Dcm_START_SEC_VAR_CLEARED_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_Dcm_START_SEC_VAR_CLEARED_BOOLEAN)
   #undef RTE_Dcm_START_SEC_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_Dcm_START_SEC_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_Dcm_START_SEC_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_Dcm_START_SEC_VAR_FAST_CLEARED_16)
   #undef RTE_Dcm_START_SEC_VAR_FAST_CLEARED_16
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_FAST_CLEARED_16 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_FAST_CLEARED_32)
   #undef RTE_Dcm_START_SEC_VAR_FAST_CLEARED_32
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_FAST_CLEARED_32 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_FAST_CLEARED_8)
   #undef RTE_Dcm_START_SEC_VAR_FAST_CLEARED_8
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_FAST_CLEARED_8 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_FAST_CLEARED_BOOLEAN)
   #undef RTE_Dcm_START_SEC_VAR_FAST_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_FAST_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
   #undef RTE_Dcm_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_FAST_INIT_16)
   #undef RTE_Dcm_START_SEC_VAR_FAST_INIT_16
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_FAST_INIT_16 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_FAST_INIT_32)
   #undef RTE_Dcm_START_SEC_VAR_FAST_INIT_32
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_FAST_INIT_32 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_FAST_INIT_8)
   #undef RTE_Dcm_START_SEC_VAR_FAST_INIT_8
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_FAST_INIT_8 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_FAST_INIT_BOOLEAN)
   #undef RTE_Dcm_START_SEC_VAR_FAST_INIT_BOOLEAN
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_FAST_INIT_BOOLEAN memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_FAST_INIT_UNSPECIFIED)
   #undef RTE_Dcm_START_SEC_VAR_FAST_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_FAST_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_FAST_NO_INIT_16)
   #undef RTE_Dcm_START_SEC_VAR_FAST_NO_INIT_16
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_FAST_NO_INIT_16 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_FAST_NO_INIT_32)
   #undef RTE_Dcm_START_SEC_VAR_FAST_NO_INIT_32
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_FAST_NO_INIT_32 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_FAST_NO_INIT_8)
   #undef RTE_Dcm_START_SEC_VAR_FAST_NO_INIT_8
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_FAST_NO_INIT_8 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_FAST_NO_INIT_BOOLEAN)
   #undef RTE_Dcm_START_SEC_VAR_FAST_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_FAST_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED)
   #undef RTE_Dcm_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_CLEARED_16)
   #undef RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_CLEARED_32)
   #undef RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_CLEARED_8)
   #undef RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_INIT_16)
   #undef RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_INIT_16
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_INIT_32)
   #undef RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_INIT_32
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_INIT_8)
   #undef RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_INIT_8
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_INIT_16)
   #undef RTE_Dcm_START_SEC_VAR_INIT_16
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_Dcm_START_SEC_VAR_INIT_32)
   #undef RTE_Dcm_START_SEC_VAR_INIT_32
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_Dcm_START_SEC_VAR_INIT_8)
   #undef RTE_Dcm_START_SEC_VAR_INIT_8
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_Dcm_START_SEC_VAR_INIT_BOOLEAN)
   #undef RTE_Dcm_START_SEC_VAR_INIT_BOOLEAN
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_Dcm_START_SEC_VAR_INIT_UNSPECIFIED)
   #undef RTE_Dcm_START_SEC_VAR_INIT_UNSPECIFIED
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_Dcm_START_SEC_VAR_NO_INIT_16)
   #undef RTE_Dcm_START_SEC_VAR_NO_INIT_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_Dcm_START_SEC_VAR_NO_INIT_32)
   #undef RTE_Dcm_START_SEC_VAR_NO_INIT_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_Dcm_START_SEC_VAR_NO_INIT_8)
   #undef RTE_Dcm_START_SEC_VAR_NO_INIT_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_Dcm_START_SEC_VAR_NO_INIT_BOOLEAN)
   #undef RTE_Dcm_START_SEC_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_Dcm_START_SEC_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_Dcm_START_SEC_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_Dcm_START_SEC_VAR_POWER_ON_CLEARED_16)
   #undef RTE_Dcm_START_SEC_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_POWER_ON_CLEARED_32)
   #undef RTE_Dcm_START_SEC_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_POWER_ON_CLEARED_8)
   #undef RTE_Dcm_START_SEC_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Dcm_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Dcm_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_POWER_ON_INIT_16)
   #undef RTE_Dcm_START_SEC_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_POWER_ON_INIT_32)
   #undef RTE_Dcm_START_SEC_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_POWER_ON_INIT_8)
   #undef RTE_Dcm_START_SEC_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Dcm_START_SEC_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Dcm_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_SAVED_ZONE_16)
   #undef RTE_Dcm_START_SEC_VAR_SAVED_ZONE_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_Dcm_START_SEC_VAR_SAVED_ZONE_32)
   #undef RTE_Dcm_START_SEC_VAR_SAVED_ZONE_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_Dcm_START_SEC_VAR_SAVED_ZONE_8)
   #undef RTE_Dcm_START_SEC_VAR_SAVED_ZONE_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_Dcm_START_SEC_VAR_SAVED_ZONE_BOOLEAN)
   #undef RTE_Dcm_START_SEC_VAR_SAVED_ZONE_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_Dcm_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED)
   #undef RTE_Dcm_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_Dcm_START_SEC_VAR_SLOW_CLEARED_16)
   #undef RTE_Dcm_START_SEC_VAR_SLOW_CLEARED_16
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_SLOW_CLEARED_16 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_SLOW_CLEARED_32)
   #undef RTE_Dcm_START_SEC_VAR_SLOW_CLEARED_32
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_SLOW_CLEARED_32 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_SLOW_CLEARED_8)
   #undef RTE_Dcm_START_SEC_VAR_SLOW_CLEARED_8
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_SLOW_CLEARED_8 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_SLOW_CLEARED_BOOLEAN)
   #undef RTE_Dcm_START_SEC_VAR_SLOW_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_SLOW_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
   #undef RTE_Dcm_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_SLOW_INIT_16)
   #undef RTE_Dcm_START_SEC_VAR_SLOW_INIT_16
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_SLOW_INIT_16 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_SLOW_INIT_32)
   #undef RTE_Dcm_START_SEC_VAR_SLOW_INIT_32
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_SLOW_INIT_32 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_SLOW_INIT_8)
   #undef RTE_Dcm_START_SEC_VAR_SLOW_INIT_8
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_SLOW_INIT_8 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_SLOW_INIT_BOOLEAN)
   #undef RTE_Dcm_START_SEC_VAR_SLOW_INIT_BOOLEAN
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_SLOW_INIT_BOOLEAN memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_SLOW_INIT_UNSPECIFIED)
   #undef RTE_Dcm_START_SEC_VAR_SLOW_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_SLOW_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_SLOW_NO_INIT_16)
   #undef RTE_Dcm_START_SEC_VAR_SLOW_NO_INIT_16
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_SLOW_NO_INIT_16 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_SLOW_NO_INIT_32)
   #undef RTE_Dcm_START_SEC_VAR_SLOW_NO_INIT_32
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_SLOW_NO_INIT_32 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_SLOW_NO_INIT_8)
   #undef RTE_Dcm_START_SEC_VAR_SLOW_NO_INIT_8
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_SLOW_NO_INIT_8 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN)
   #undef RTE_Dcm_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED)
   #undef RTE_Dcm_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16)
   #undef RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32)
   #undef RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8)
   #undef RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_INIT_16)
   #undef RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_INIT_16
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_INIT_32)
   #undef RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_INIT_32
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_INIT_8)
   #undef RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_INIT_8
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_STOP_SEC_CALIB_16)
   #undef RTE_Dcm_STOP_SEC_CALIB_16
   #pragma ghs section rodata=default

 #elif defined (RTE_Dcm_STOP_SEC_CALIB_32)
   #undef RTE_Dcm_STOP_SEC_CALIB_32
   #pragma ghs section rodata=default

 #elif defined (RTE_Dcm_STOP_SEC_CALIB_8)
   #undef RTE_Dcm_STOP_SEC_CALIB_8
   #pragma ghs section rodata=default

 #elif defined (RTE_Dcm_STOP_SEC_CALIB_BOOLEAN)
   #undef RTE_Dcm_STOP_SEC_CALIB_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_Dcm_STOP_SEC_CALIB_UNSPECIFIED)
   #undef RTE_Dcm_STOP_SEC_CALIB_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_Dcm_STOP_SEC_CALLOUT_CODE)
   #undef RTE_Dcm_STOP_SEC_CALLOUT_CODE
   #error "RTE does not support RTE_Dcm_STOP_SEC_CALLOUT_CODE memory section"

 #elif defined (RTE_Dcm_STOP_SEC_CARTO_16)
   #undef RTE_Dcm_STOP_SEC_CARTO_16
   #error "RTE does not support RTE_Dcm_STOP_SEC_CARTO_16 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_CARTO_32)
   #undef RTE_Dcm_STOP_SEC_CARTO_32
   #error "RTE does not support RTE_Dcm_STOP_SEC_CARTO_32 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_CARTO_8)
   #undef RTE_Dcm_STOP_SEC_CARTO_8
   #error "RTE does not support RTE_Dcm_STOP_SEC_CARTO_8 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_CARTO_BOOLEAN)
   #undef RTE_Dcm_STOP_SEC_CARTO_BOOLEAN
   #error "RTE does not support RTE_Dcm_STOP_SEC_CARTO_BOOLEAN memory section"

 #elif defined (RTE_Dcm_STOP_SEC_CARTO_UNSPECIFIED)
   #undef RTE_Dcm_STOP_SEC_CARTO_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_STOP_SEC_CARTO_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_STOP_SEC_CODE)
   #undef RTE_Dcm_STOP_SEC_CODE
   #pragma ghs section data=default
   #pragma ghs section bss=default
   #pragma ghs section rodata=default
   #pragma ghs section text=default

 #elif defined (RTE_Dcm_STOP_SEC_CODE_ASIL_D)
   #undef RTE_Dcm_STOP_SEC_CODE_ASIL_D
   #pragma ghs section data=default
   #pragma ghs section bss=default
   #pragma ghs section rodata=default
   #pragma ghs section text=default

 #elif defined (RTE_Dcm_STOP_SEC_CODE_FAST)
   #undef RTE_Dcm_STOP_SEC_CODE_FAST
   #error "RTE does not support RTE_Dcm_STOP_SEC_CODE_FAST memory section"

 #elif defined (RTE_Dcm_STOP_SEC_CODE_SLOW)
   #undef RTE_Dcm_STOP_SEC_CODE_SLOW
   #error "RTE does not support RTE_Dcm_STOP_SEC_CODE_SLOW memory section"

 #elif defined (RTE_Dcm_STOP_SEC_CONFIG_DATA_16)
   #undef RTE_Dcm_STOP_SEC_CONFIG_DATA_16
   #pragma ghs section rodata=default

 #elif defined (RTE_Dcm_STOP_SEC_CONFIG_DATA_32)
   #undef RTE_Dcm_STOP_SEC_CONFIG_DATA_32
   #pragma ghs section rodata=default

 #elif defined (RTE_Dcm_STOP_SEC_CONFIG_DATA_8)
   #undef RTE_Dcm_STOP_SEC_CONFIG_DATA_8
   #pragma ghs section rodata=default

 #elif defined (RTE_Dcm_STOP_SEC_CONFIG_DATA_BOOLEAN)
   #undef RTE_Dcm_STOP_SEC_CONFIG_DATA_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_Dcm_STOP_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef RTE_Dcm_STOP_SEC_CONFIG_DATA_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_Dcm_STOP_SEC_CONST_16)
   #undef RTE_Dcm_STOP_SEC_CONST_16
   #pragma ghs section rodata=default

 #elif defined (RTE_Dcm_STOP_SEC_CONST_32)
   #undef RTE_Dcm_STOP_SEC_CONST_32
   #pragma ghs section rodata=default

 #elif defined (RTE_Dcm_STOP_SEC_CONST_8)
   #undef RTE_Dcm_STOP_SEC_CONST_8
   #pragma ghs section rodata=default

 #elif defined (RTE_Dcm_STOP_SEC_CONST_ASIL_D_UNSPECIFIED)
   #undef RTE_Dcm_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_Dcm_STOP_SEC_CONST_BOOLEAN)
   #undef RTE_Dcm_STOP_SEC_CONST_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_Dcm_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16)
   #undef RTE_Dcm_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16
   #pragma ghs section rodata=default

 #elif defined (RTE_Dcm_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32)
   #undef RTE_Dcm_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32
   #pragma ghs section rodata=default

 #elif defined (RTE_Dcm_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8)
   #undef RTE_Dcm_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8
   #pragma ghs section rodata=default

 #elif defined (RTE_Dcm_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN)
   #undef RTE_Dcm_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_Dcm_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED)
   #undef RTE_Dcm_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_Dcm_STOP_SEC_CONST_UNSPECIFIED)
   #undef RTE_Dcm_STOP_SEC_CONST_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_Dcm_STOP_SEC_INTERNAL_VAR_CLEARED_16)
   #undef RTE_Dcm_STOP_SEC_INTERNAL_VAR_CLEARED_16
   #pragma ghs section bss=default

 #elif defined (RTE_Dcm_STOP_SEC_INTERNAL_VAR_CLEARED_32)
   #undef RTE_Dcm_STOP_SEC_INTERNAL_VAR_CLEARED_32
   #pragma ghs section bss=default

 #elif defined (RTE_Dcm_STOP_SEC_INTERNAL_VAR_CLEARED_8)
   #undef RTE_Dcm_STOP_SEC_INTERNAL_VAR_CLEARED_8
   #pragma ghs section bss=default

 #elif defined (RTE_Dcm_STOP_SEC_INTERNAL_VAR_CLEARED_BOOLEAN)
   #undef RTE_Dcm_STOP_SEC_INTERNAL_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_Dcm_STOP_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_Dcm_STOP_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_Dcm_STOP_SEC_INTERNAL_VAR_INIT_16)
   #undef RTE_Dcm_STOP_SEC_INTERNAL_VAR_INIT_16
   #error "RTE does not support RTE_Dcm_STOP_SEC_INTERNAL_VAR_INIT_16 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_INTERNAL_VAR_INIT_32)
   #undef RTE_Dcm_STOP_SEC_INTERNAL_VAR_INIT_32
   #error "RTE does not support RTE_Dcm_STOP_SEC_INTERNAL_VAR_INIT_32 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_INTERNAL_VAR_INIT_8)
   #undef RTE_Dcm_STOP_SEC_INTERNAL_VAR_INIT_8
   #error "RTE does not support RTE_Dcm_STOP_SEC_INTERNAL_VAR_INIT_8 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN)
   #undef RTE_Dcm_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN
   #error "RTE does not support RTE_Dcm_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN memory section"

 #elif defined (RTE_Dcm_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
   #undef RTE_Dcm_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_STOP_SEC_INTERNAL_VAR_NO_INIT_16)
   #undef RTE_Dcm_STOP_SEC_INTERNAL_VAR_NO_INIT_16
   #pragma ghs section bss=default

 #elif defined (RTE_Dcm_STOP_SEC_INTERNAL_VAR_NO_INIT_32)
   #undef RTE_Dcm_STOP_SEC_INTERNAL_VAR_NO_INIT_32
   #pragma ghs section bss=default

 #elif defined (RTE_Dcm_STOP_SEC_INTERNAL_VAR_NO_INIT_8)
   #undef RTE_Dcm_STOP_SEC_INTERNAL_VAR_NO_INIT_8
   #pragma ghs section bss=default

 #elif defined (RTE_Dcm_STOP_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN)
   #undef RTE_Dcm_STOP_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_Dcm_STOP_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_Dcm_STOP_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16)
   #undef RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32)
   #undef RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8)
   #undef RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16)
   #undef RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32)
   #undef RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8)
   #undef RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_CLEARED_16)
   #undef RTE_Dcm_STOP_SEC_VAR_CLEARED_16
   #pragma ghs section bss=default

 #elif defined (RTE_Dcm_STOP_SEC_VAR_CLEARED_32)
   #undef RTE_Dcm_STOP_SEC_VAR_CLEARED_32
   #pragma ghs section bss=default

 #elif defined (RTE_Dcm_STOP_SEC_VAR_CLEARED_8)
   #undef RTE_Dcm_STOP_SEC_VAR_CLEARED_8
   #pragma ghs section bss=default

 #elif defined (RTE_Dcm_STOP_SEC_VAR_CLEARED_BOOLEAN)
   #undef RTE_Dcm_STOP_SEC_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_Dcm_STOP_SEC_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_Dcm_STOP_SEC_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_Dcm_STOP_SEC_VAR_FAST_CLEARED_16)
   #undef RTE_Dcm_STOP_SEC_VAR_FAST_CLEARED_16
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_FAST_CLEARED_16 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_FAST_CLEARED_32)
   #undef RTE_Dcm_STOP_SEC_VAR_FAST_CLEARED_32
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_FAST_CLEARED_32 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_FAST_CLEARED_8)
   #undef RTE_Dcm_STOP_SEC_VAR_FAST_CLEARED_8
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_FAST_CLEARED_8 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN)
   #undef RTE_Dcm_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
   #undef RTE_Dcm_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_FAST_INIT_16)
   #undef RTE_Dcm_STOP_SEC_VAR_FAST_INIT_16
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_FAST_INIT_16 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_FAST_INIT_32)
   #undef RTE_Dcm_STOP_SEC_VAR_FAST_INIT_32
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_FAST_INIT_32 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_FAST_INIT_8)
   #undef RTE_Dcm_STOP_SEC_VAR_FAST_INIT_8
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_FAST_INIT_8 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_FAST_INIT_BOOLEAN)
   #undef RTE_Dcm_STOP_SEC_VAR_FAST_INIT_BOOLEAN
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_FAST_INIT_BOOLEAN memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED)
   #undef RTE_Dcm_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_FAST_NO_INIT_16)
   #undef RTE_Dcm_STOP_SEC_VAR_FAST_NO_INIT_16
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_FAST_NO_INIT_16 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_FAST_NO_INIT_32)
   #undef RTE_Dcm_STOP_SEC_VAR_FAST_NO_INIT_32
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_FAST_NO_INIT_32 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_FAST_NO_INIT_8)
   #undef RTE_Dcm_STOP_SEC_VAR_FAST_NO_INIT_8
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_FAST_NO_INIT_8 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN)
   #undef RTE_Dcm_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED)
   #undef RTE_Dcm_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16)
   #undef RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32)
   #undef RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8)
   #undef RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_INIT_16)
   #undef RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_INIT_16
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_INIT_32)
   #undef RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_INIT_32
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_INIT_8)
   #undef RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_INIT_8
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_INIT_16)
   #undef RTE_Dcm_STOP_SEC_VAR_INIT_16
   #pragma ghs section data=default

 #elif defined (RTE_Dcm_STOP_SEC_VAR_INIT_32)
   #undef RTE_Dcm_STOP_SEC_VAR_INIT_32
   #pragma ghs section data=default

 #elif defined (RTE_Dcm_STOP_SEC_VAR_INIT_8)
   #undef RTE_Dcm_STOP_SEC_VAR_INIT_8
   #pragma ghs section data=default

 #elif defined (RTE_Dcm_STOP_SEC_VAR_INIT_BOOLEAN)
   #undef RTE_Dcm_STOP_SEC_VAR_INIT_BOOLEAN
   #pragma ghs section data=default

 #elif defined (RTE_Dcm_STOP_SEC_VAR_INIT_UNSPECIFIED)
   #undef RTE_Dcm_STOP_SEC_VAR_INIT_UNSPECIFIED
   #pragma ghs section data=default

 #elif defined (RTE_Dcm_STOP_SEC_VAR_NO_INIT_16)
   #undef RTE_Dcm_STOP_SEC_VAR_NO_INIT_16
   #pragma ghs section bss=default

 #elif defined (RTE_Dcm_STOP_SEC_VAR_NO_INIT_32)
   #undef RTE_Dcm_STOP_SEC_VAR_NO_INIT_32
   #pragma ghs section bss=default

 #elif defined (RTE_Dcm_STOP_SEC_VAR_NO_INIT_8)
   #undef RTE_Dcm_STOP_SEC_VAR_NO_INIT_8
   #pragma ghs section bss=default

 #elif defined (RTE_Dcm_STOP_SEC_VAR_NO_INIT_BOOLEAN)
   #undef RTE_Dcm_STOP_SEC_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_Dcm_STOP_SEC_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_Dcm_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_Dcm_STOP_SEC_VAR_POWER_ON_CLEARED_16)
   #undef RTE_Dcm_STOP_SEC_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_POWER_ON_CLEARED_32)
   #undef RTE_Dcm_STOP_SEC_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_POWER_ON_CLEARED_8)
   #undef RTE_Dcm_STOP_SEC_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Dcm_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Dcm_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_POWER_ON_INIT_16)
   #undef RTE_Dcm_STOP_SEC_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_POWER_ON_INIT_32)
   #undef RTE_Dcm_STOP_SEC_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_POWER_ON_INIT_8)
   #undef RTE_Dcm_STOP_SEC_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Dcm_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Dcm_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SAVED_ZONE_16)
   #undef RTE_Dcm_STOP_SEC_VAR_SAVED_ZONE_16
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SAVED_ZONE_32)
   #undef RTE_Dcm_STOP_SEC_VAR_SAVED_ZONE_32
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SAVED_ZONE_8)
   #undef RTE_Dcm_STOP_SEC_VAR_SAVED_ZONE_8
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SAVED_ZONE_BOOLEAN)
   #undef RTE_Dcm_STOP_SEC_VAR_SAVED_ZONE_BOOLEAN
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED)
   #undef RTE_Dcm_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SLOW_CLEARED_16)
   #undef RTE_Dcm_STOP_SEC_VAR_SLOW_CLEARED_16
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_SLOW_CLEARED_16 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SLOW_CLEARED_32)
   #undef RTE_Dcm_STOP_SEC_VAR_SLOW_CLEARED_32
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_SLOW_CLEARED_32 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SLOW_CLEARED_8)
   #undef RTE_Dcm_STOP_SEC_VAR_SLOW_CLEARED_8
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_SLOW_CLEARED_8 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN)
   #undef RTE_Dcm_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
   #undef RTE_Dcm_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SLOW_INIT_16)
   #undef RTE_Dcm_STOP_SEC_VAR_SLOW_INIT_16
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_SLOW_INIT_16 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SLOW_INIT_32)
   #undef RTE_Dcm_STOP_SEC_VAR_SLOW_INIT_32
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_SLOW_INIT_32 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SLOW_INIT_8)
   #undef RTE_Dcm_STOP_SEC_VAR_SLOW_INIT_8
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_SLOW_INIT_8 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SLOW_INIT_BOOLEAN)
   #undef RTE_Dcm_STOP_SEC_VAR_SLOW_INIT_BOOLEAN
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_SLOW_INIT_BOOLEAN memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED)
   #undef RTE_Dcm_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SLOW_NO_INIT_16)
   #undef RTE_Dcm_STOP_SEC_VAR_SLOW_NO_INIT_16
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_SLOW_NO_INIT_16 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SLOW_NO_INIT_32)
   #undef RTE_Dcm_STOP_SEC_VAR_SLOW_NO_INIT_32
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_SLOW_NO_INIT_32 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SLOW_NO_INIT_8)
   #undef RTE_Dcm_STOP_SEC_VAR_SLOW_NO_INIT_8
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_SLOW_NO_INIT_8 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN)
   #undef RTE_Dcm_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED)
   #undef RTE_Dcm_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16)
   #undef RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32)
   #undef RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8)
   #undef RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16)
   #undef RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32)
   #undef RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8)
   #undef RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Dcm_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_START_SEC_CALIB_16)
   #undef RTE_EcuM_START_SEC_CALIB_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_EcuM_START_SEC_CALIB_32)
   #undef RTE_EcuM_START_SEC_CALIB_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_EcuM_START_SEC_CALIB_8)
   #undef RTE_EcuM_START_SEC_CALIB_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_EcuM_START_SEC_CALIB_BOOLEAN)
   #undef RTE_EcuM_START_SEC_CALIB_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_EcuM_START_SEC_CALIB_UNSPECIFIED)
   #undef RTE_EcuM_START_SEC_CALIB_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_EcuM_START_SEC_CALLOUT_CODE)
   #undef RTE_EcuM_START_SEC_CALLOUT_CODE
   #error "RTE does not support RTE_EcuM_START_SEC_CALLOUT_CODE memory section"

 #elif defined (RTE_EcuM_START_SEC_CARTO_16)
   #undef RTE_EcuM_START_SEC_CARTO_16
   #error "RTE does not support RTE_EcuM_START_SEC_CARTO_16 memory section"

 #elif defined (RTE_EcuM_START_SEC_CARTO_32)
   #undef RTE_EcuM_START_SEC_CARTO_32
   #error "RTE does not support RTE_EcuM_START_SEC_CARTO_32 memory section"

 #elif defined (RTE_EcuM_START_SEC_CARTO_8)
   #undef RTE_EcuM_START_SEC_CARTO_8
   #error "RTE does not support RTE_EcuM_START_SEC_CARTO_8 memory section"

 #elif defined (RTE_EcuM_START_SEC_CARTO_BOOLEAN)
   #undef RTE_EcuM_START_SEC_CARTO_BOOLEAN
   #error "RTE does not support RTE_EcuM_START_SEC_CARTO_BOOLEAN memory section"

 #elif defined (RTE_EcuM_START_SEC_CARTO_UNSPECIFIED)
   #undef RTE_EcuM_START_SEC_CARTO_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_START_SEC_CARTO_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_START_SEC_CODE)
   #undef RTE_EcuM_START_SEC_CODE
   #pragma ghs section text=".text.DEFAULT_CODE"
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_EcuM_START_SEC_CODE_ASIL_D)
   #undef RTE_EcuM_START_SEC_CODE_ASIL_D
   #pragma ghs section text=".text.DEFAULT_CODE"
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_EcuM_START_SEC_CODE_FAST)
   #undef RTE_EcuM_START_SEC_CODE_FAST
   #error "RTE does not support RTE_EcuM_START_SEC_CODE_FAST memory section"

 #elif defined (RTE_EcuM_START_SEC_CODE_SLOW)
   #undef RTE_EcuM_START_SEC_CODE_SLOW
   #error "RTE does not support RTE_EcuM_START_SEC_CODE_SLOW memory section"

 #elif defined (RTE_EcuM_START_SEC_CONFIG_DATA_16)
   #undef RTE_EcuM_START_SEC_CONFIG_DATA_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_EcuM_START_SEC_CONFIG_DATA_32)
   #undef RTE_EcuM_START_SEC_CONFIG_DATA_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_EcuM_START_SEC_CONFIG_DATA_8)
   #undef RTE_EcuM_START_SEC_CONFIG_DATA_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_EcuM_START_SEC_CONFIG_DATA_BOOLEAN)
   #undef RTE_EcuM_START_SEC_CONFIG_DATA_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_EcuM_START_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef RTE_EcuM_START_SEC_CONFIG_DATA_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_EcuM_START_SEC_CONST_16)
   #undef RTE_EcuM_START_SEC_CONST_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_EcuM_START_SEC_CONST_32)
   #undef RTE_EcuM_START_SEC_CONST_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_EcuM_START_SEC_CONST_8)
   #undef RTE_EcuM_START_SEC_CONST_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_EcuM_START_SEC_CONST_ASIL_D_UNSPECIFIED)
   #undef RTE_EcuM_START_SEC_CONST_ASIL_D_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_EcuM_START_SEC_CONST_BOOLEAN)
   #undef RTE_EcuM_START_SEC_CONST_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_EcuM_START_SEC_CONST_SAVED_RECOVERY_ZONE_16)
   #undef RTE_EcuM_START_SEC_CONST_SAVED_RECOVERY_ZONE_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_EcuM_START_SEC_CONST_SAVED_RECOVERY_ZONE_32)
   #undef RTE_EcuM_START_SEC_CONST_SAVED_RECOVERY_ZONE_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_EcuM_START_SEC_CONST_SAVED_RECOVERY_ZONE_8)
   #undef RTE_EcuM_START_SEC_CONST_SAVED_RECOVERY_ZONE_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_EcuM_START_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN)
   #undef RTE_EcuM_START_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_EcuM_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED)
   #undef RTE_EcuM_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_EcuM_START_SEC_CONST_UNSPECIFIED)
   #undef RTE_EcuM_START_SEC_CONST_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_EcuM_START_SEC_INTERNAL_VAR_CLEARED_16)
   #undef RTE_EcuM_START_SEC_INTERNAL_VAR_CLEARED_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_EcuM_START_SEC_INTERNAL_VAR_CLEARED_32)
   #undef RTE_EcuM_START_SEC_INTERNAL_VAR_CLEARED_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_EcuM_START_SEC_INTERNAL_VAR_CLEARED_8)
   #undef RTE_EcuM_START_SEC_INTERNAL_VAR_CLEARED_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_EcuM_START_SEC_INTERNAL_VAR_CLEARED_BOOLEAN)
   #undef RTE_EcuM_START_SEC_INTERNAL_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_EcuM_START_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_EcuM_START_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_EcuM_START_SEC_INTERNAL_VAR_INIT_16)
   #undef RTE_EcuM_START_SEC_INTERNAL_VAR_INIT_16
   #error "RTE does not support RTE_EcuM_START_SEC_INTERNAL_VAR_INIT_16 memory section"

 #elif defined (RTE_EcuM_START_SEC_INTERNAL_VAR_INIT_32)
   #undef RTE_EcuM_START_SEC_INTERNAL_VAR_INIT_32
   #error "RTE does not support RTE_EcuM_START_SEC_INTERNAL_VAR_INIT_32 memory section"

 #elif defined (RTE_EcuM_START_SEC_INTERNAL_VAR_INIT_8)
   #undef RTE_EcuM_START_SEC_INTERNAL_VAR_INIT_8
   #error "RTE does not support RTE_EcuM_START_SEC_INTERNAL_VAR_INIT_8 memory section"

 #elif defined (RTE_EcuM_START_SEC_INTERNAL_VAR_INIT_BOOLEAN)
   #undef RTE_EcuM_START_SEC_INTERNAL_VAR_INIT_BOOLEAN
   #error "RTE does not support RTE_EcuM_START_SEC_INTERNAL_VAR_INIT_BOOLEAN memory section"

 #elif defined (RTE_EcuM_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
   #undef RTE_EcuM_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_START_SEC_INTERNAL_VAR_NO_INIT_16)
   #undef RTE_EcuM_START_SEC_INTERNAL_VAR_NO_INIT_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_EcuM_START_SEC_INTERNAL_VAR_NO_INIT_32)
   #undef RTE_EcuM_START_SEC_INTERNAL_VAR_NO_INIT_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_EcuM_START_SEC_INTERNAL_VAR_NO_INIT_8)
   #undef RTE_EcuM_START_SEC_INTERNAL_VAR_NO_INIT_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_EcuM_START_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN)
   #undef RTE_EcuM_START_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_EcuM_START_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_EcuM_START_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16)
   #undef RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32)
   #undef RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8)
   #undef RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16)
   #undef RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32)
   #undef RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8)
   #undef RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_CLEARED_16)
   #undef RTE_EcuM_START_SEC_VAR_CLEARED_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_EcuM_START_SEC_VAR_CLEARED_32)
   #undef RTE_EcuM_START_SEC_VAR_CLEARED_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_EcuM_START_SEC_VAR_CLEARED_8)
   #undef RTE_EcuM_START_SEC_VAR_CLEARED_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_EcuM_START_SEC_VAR_CLEARED_BOOLEAN)
   #undef RTE_EcuM_START_SEC_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_EcuM_START_SEC_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_EcuM_START_SEC_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_EcuM_START_SEC_VAR_FAST_CLEARED_16)
   #undef RTE_EcuM_START_SEC_VAR_FAST_CLEARED_16
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_FAST_CLEARED_16 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_FAST_CLEARED_32)
   #undef RTE_EcuM_START_SEC_VAR_FAST_CLEARED_32
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_FAST_CLEARED_32 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_FAST_CLEARED_8)
   #undef RTE_EcuM_START_SEC_VAR_FAST_CLEARED_8
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_FAST_CLEARED_8 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_FAST_CLEARED_BOOLEAN)
   #undef RTE_EcuM_START_SEC_VAR_FAST_CLEARED_BOOLEAN
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_FAST_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
   #undef RTE_EcuM_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_FAST_INIT_16)
   #undef RTE_EcuM_START_SEC_VAR_FAST_INIT_16
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_FAST_INIT_16 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_FAST_INIT_32)
   #undef RTE_EcuM_START_SEC_VAR_FAST_INIT_32
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_FAST_INIT_32 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_FAST_INIT_8)
   #undef RTE_EcuM_START_SEC_VAR_FAST_INIT_8
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_FAST_INIT_8 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_FAST_INIT_BOOLEAN)
   #undef RTE_EcuM_START_SEC_VAR_FAST_INIT_BOOLEAN
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_FAST_INIT_BOOLEAN memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_FAST_INIT_UNSPECIFIED)
   #undef RTE_EcuM_START_SEC_VAR_FAST_INIT_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_FAST_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_FAST_NO_INIT_16)
   #undef RTE_EcuM_START_SEC_VAR_FAST_NO_INIT_16
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_FAST_NO_INIT_16 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_FAST_NO_INIT_32)
   #undef RTE_EcuM_START_SEC_VAR_FAST_NO_INIT_32
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_FAST_NO_INIT_32 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_FAST_NO_INIT_8)
   #undef RTE_EcuM_START_SEC_VAR_FAST_NO_INIT_8
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_FAST_NO_INIT_8 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_FAST_NO_INIT_BOOLEAN)
   #undef RTE_EcuM_START_SEC_VAR_FAST_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_FAST_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED)
   #undef RTE_EcuM_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_CLEARED_16)
   #undef RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_CLEARED_32)
   #undef RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_CLEARED_8)
   #undef RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_INIT_16)
   #undef RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_INIT_16
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_INIT_32)
   #undef RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_INIT_32
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_INIT_8)
   #undef RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_INIT_8
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN)
   #undef RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_INIT_16)
   #undef RTE_EcuM_START_SEC_VAR_INIT_16
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_EcuM_START_SEC_VAR_INIT_32)
   #undef RTE_EcuM_START_SEC_VAR_INIT_32
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_EcuM_START_SEC_VAR_INIT_8)
   #undef RTE_EcuM_START_SEC_VAR_INIT_8
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_EcuM_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED)
   #undef RTE_EcuM_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_EcuM_START_SEC_VAR_INIT_BOOLEAN)
   #undef RTE_EcuM_START_SEC_VAR_INIT_BOOLEAN
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_EcuM_START_SEC_VAR_INIT_UNSPECIFIED)
   #undef RTE_EcuM_START_SEC_VAR_INIT_UNSPECIFIED
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_EcuM_START_SEC_VAR_NO_INIT_16)
   #undef RTE_EcuM_START_SEC_VAR_NO_INIT_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_EcuM_START_SEC_VAR_NO_INIT_32)
   #undef RTE_EcuM_START_SEC_VAR_NO_INIT_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_EcuM_START_SEC_VAR_NO_INIT_8)
   #undef RTE_EcuM_START_SEC_VAR_NO_INIT_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_EcuM_START_SEC_VAR_NO_INIT_BOOLEAN)
   #undef RTE_EcuM_START_SEC_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_EcuM_START_SEC_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_EcuM_START_SEC_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_EcuM_START_SEC_VAR_POWER_ON_CLEARED_16)
   #undef RTE_EcuM_START_SEC_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_POWER_ON_CLEARED_32)
   #undef RTE_EcuM_START_SEC_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_POWER_ON_CLEARED_8)
   #undef RTE_EcuM_START_SEC_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_EcuM_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_EcuM_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_POWER_ON_INIT_16)
   #undef RTE_EcuM_START_SEC_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_POWER_ON_INIT_32)
   #undef RTE_EcuM_START_SEC_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_POWER_ON_INIT_8)
   #undef RTE_EcuM_START_SEC_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_EcuM_START_SEC_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_EcuM_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_SAVED_ZONE_16)
   #undef RTE_EcuM_START_SEC_VAR_SAVED_ZONE_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_EcuM_START_SEC_VAR_SAVED_ZONE_32)
   #undef RTE_EcuM_START_SEC_VAR_SAVED_ZONE_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_EcuM_START_SEC_VAR_SAVED_ZONE_8)
   #undef RTE_EcuM_START_SEC_VAR_SAVED_ZONE_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_EcuM_START_SEC_VAR_SAVED_ZONE_BOOLEAN)
   #undef RTE_EcuM_START_SEC_VAR_SAVED_ZONE_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_EcuM_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED)
   #undef RTE_EcuM_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_EcuM_START_SEC_VAR_SLOW_CLEARED_16)
   #undef RTE_EcuM_START_SEC_VAR_SLOW_CLEARED_16
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_SLOW_CLEARED_16 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_SLOW_CLEARED_32)
   #undef RTE_EcuM_START_SEC_VAR_SLOW_CLEARED_32
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_SLOW_CLEARED_32 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_SLOW_CLEARED_8)
   #undef RTE_EcuM_START_SEC_VAR_SLOW_CLEARED_8
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_SLOW_CLEARED_8 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_SLOW_CLEARED_BOOLEAN)
   #undef RTE_EcuM_START_SEC_VAR_SLOW_CLEARED_BOOLEAN
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_SLOW_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
   #undef RTE_EcuM_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_SLOW_INIT_16)
   #undef RTE_EcuM_START_SEC_VAR_SLOW_INIT_16
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_SLOW_INIT_16 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_SLOW_INIT_32)
   #undef RTE_EcuM_START_SEC_VAR_SLOW_INIT_32
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_SLOW_INIT_32 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_SLOW_INIT_8)
   #undef RTE_EcuM_START_SEC_VAR_SLOW_INIT_8
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_SLOW_INIT_8 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_SLOW_INIT_BOOLEAN)
   #undef RTE_EcuM_START_SEC_VAR_SLOW_INIT_BOOLEAN
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_SLOW_INIT_BOOLEAN memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_SLOW_INIT_UNSPECIFIED)
   #undef RTE_EcuM_START_SEC_VAR_SLOW_INIT_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_SLOW_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_SLOW_NO_INIT_16)
   #undef RTE_EcuM_START_SEC_VAR_SLOW_NO_INIT_16
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_SLOW_NO_INIT_16 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_SLOW_NO_INIT_32)
   #undef RTE_EcuM_START_SEC_VAR_SLOW_NO_INIT_32
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_SLOW_NO_INIT_32 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_SLOW_NO_INIT_8)
   #undef RTE_EcuM_START_SEC_VAR_SLOW_NO_INIT_8
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_SLOW_NO_INIT_8 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN)
   #undef RTE_EcuM_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED)
   #undef RTE_EcuM_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16)
   #undef RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32)
   #undef RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8)
   #undef RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_INIT_16)
   #undef RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_INIT_16
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_INIT_32)
   #undef RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_INIT_32
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_INIT_8)
   #undef RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_INIT_8
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN)
   #undef RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_STOP_SEC_CALIB_16)
   #undef RTE_EcuM_STOP_SEC_CALIB_16
   #pragma ghs section rodata=default

 #elif defined (RTE_EcuM_STOP_SEC_CALIB_32)
   #undef RTE_EcuM_STOP_SEC_CALIB_32
   #pragma ghs section rodata=default

 #elif defined (RTE_EcuM_STOP_SEC_CALIB_8)
   #undef RTE_EcuM_STOP_SEC_CALIB_8
   #pragma ghs section rodata=default

 #elif defined (RTE_EcuM_STOP_SEC_CALIB_BOOLEAN)
   #undef RTE_EcuM_STOP_SEC_CALIB_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_EcuM_STOP_SEC_CALIB_UNSPECIFIED)
   #undef RTE_EcuM_STOP_SEC_CALIB_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_EcuM_STOP_SEC_CALLOUT_CODE)
   #undef RTE_EcuM_STOP_SEC_CALLOUT_CODE
   #error "RTE does not support RTE_EcuM_STOP_SEC_CALLOUT_CODE memory section"

 #elif defined (RTE_EcuM_STOP_SEC_CARTO_16)
   #undef RTE_EcuM_STOP_SEC_CARTO_16
   #error "RTE does not support RTE_EcuM_STOP_SEC_CARTO_16 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_CARTO_32)
   #undef RTE_EcuM_STOP_SEC_CARTO_32
   #error "RTE does not support RTE_EcuM_STOP_SEC_CARTO_32 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_CARTO_8)
   #undef RTE_EcuM_STOP_SEC_CARTO_8
   #error "RTE does not support RTE_EcuM_STOP_SEC_CARTO_8 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_CARTO_BOOLEAN)
   #undef RTE_EcuM_STOP_SEC_CARTO_BOOLEAN
   #error "RTE does not support RTE_EcuM_STOP_SEC_CARTO_BOOLEAN memory section"

 #elif defined (RTE_EcuM_STOP_SEC_CARTO_UNSPECIFIED)
   #undef RTE_EcuM_STOP_SEC_CARTO_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_STOP_SEC_CARTO_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_STOP_SEC_CODE)
   #undef RTE_EcuM_STOP_SEC_CODE
   #pragma ghs section data=default
   #pragma ghs section bss=default
   #pragma ghs section rodata=default
   #pragma ghs section text=default

 #elif defined (RTE_EcuM_STOP_SEC_CODE_ASIL_D)
   #undef RTE_EcuM_STOP_SEC_CODE_ASIL_D
   #pragma ghs section data=default
   #pragma ghs section bss=default
   #pragma ghs section rodata=default
   #pragma ghs section text=default

 #elif defined (RTE_EcuM_STOP_SEC_CODE_FAST)
   #undef RTE_EcuM_STOP_SEC_CODE_FAST
   #error "RTE does not support RTE_EcuM_STOP_SEC_CODE_FAST memory section"

 #elif defined (RTE_EcuM_STOP_SEC_CODE_SLOW)
   #undef RTE_EcuM_STOP_SEC_CODE_SLOW
   #error "RTE does not support RTE_EcuM_STOP_SEC_CODE_SLOW memory section"

 #elif defined (RTE_EcuM_STOP_SEC_CONFIG_DATA_16)
   #undef RTE_EcuM_STOP_SEC_CONFIG_DATA_16
   #pragma ghs section rodata=default

 #elif defined (RTE_EcuM_STOP_SEC_CONFIG_DATA_32)
   #undef RTE_EcuM_STOP_SEC_CONFIG_DATA_32
   #pragma ghs section rodata=default

 #elif defined (RTE_EcuM_STOP_SEC_CONFIG_DATA_8)
   #undef RTE_EcuM_STOP_SEC_CONFIG_DATA_8
   #pragma ghs section rodata=default

 #elif defined (RTE_EcuM_STOP_SEC_CONFIG_DATA_BOOLEAN)
   #undef RTE_EcuM_STOP_SEC_CONFIG_DATA_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_EcuM_STOP_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef RTE_EcuM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_EcuM_STOP_SEC_CONST_16)
   #undef RTE_EcuM_STOP_SEC_CONST_16
   #pragma ghs section rodata=default

 #elif defined (RTE_EcuM_STOP_SEC_CONST_32)
   #undef RTE_EcuM_STOP_SEC_CONST_32
   #pragma ghs section rodata=default

 #elif defined (RTE_EcuM_STOP_SEC_CONST_8)
   #undef RTE_EcuM_STOP_SEC_CONST_8
   #pragma ghs section rodata=default

 #elif defined (RTE_EcuM_STOP_SEC_CONST_ASIL_D_UNSPECIFIED)
   #undef RTE_EcuM_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_EcuM_STOP_SEC_CONST_BOOLEAN)
   #undef RTE_EcuM_STOP_SEC_CONST_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_EcuM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16)
   #undef RTE_EcuM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16
   #pragma ghs section rodata=default

 #elif defined (RTE_EcuM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32)
   #undef RTE_EcuM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32
   #pragma ghs section rodata=default

 #elif defined (RTE_EcuM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8)
   #undef RTE_EcuM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8
   #pragma ghs section rodata=default

 #elif defined (RTE_EcuM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN)
   #undef RTE_EcuM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_EcuM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED)
   #undef RTE_EcuM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_EcuM_STOP_SEC_CONST_UNSPECIFIED)
   #undef RTE_EcuM_STOP_SEC_CONST_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_EcuM_STOP_SEC_INTERNAL_VAR_CLEARED_16)
   #undef RTE_EcuM_STOP_SEC_INTERNAL_VAR_CLEARED_16
   #pragma ghs section bss=default

 #elif defined (RTE_EcuM_STOP_SEC_INTERNAL_VAR_CLEARED_32)
   #undef RTE_EcuM_STOP_SEC_INTERNAL_VAR_CLEARED_32
   #pragma ghs section bss=default

 #elif defined (RTE_EcuM_STOP_SEC_INTERNAL_VAR_CLEARED_8)
   #undef RTE_EcuM_STOP_SEC_INTERNAL_VAR_CLEARED_8
   #pragma ghs section bss=default

 #elif defined (RTE_EcuM_STOP_SEC_INTERNAL_VAR_CLEARED_BOOLEAN)
   #undef RTE_EcuM_STOP_SEC_INTERNAL_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_EcuM_STOP_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_EcuM_STOP_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_EcuM_STOP_SEC_INTERNAL_VAR_INIT_16)
   #undef RTE_EcuM_STOP_SEC_INTERNAL_VAR_INIT_16
   #error "RTE does not support RTE_EcuM_STOP_SEC_INTERNAL_VAR_INIT_16 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_INTERNAL_VAR_INIT_32)
   #undef RTE_EcuM_STOP_SEC_INTERNAL_VAR_INIT_32
   #error "RTE does not support RTE_EcuM_STOP_SEC_INTERNAL_VAR_INIT_32 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_INTERNAL_VAR_INIT_8)
   #undef RTE_EcuM_STOP_SEC_INTERNAL_VAR_INIT_8
   #error "RTE does not support RTE_EcuM_STOP_SEC_INTERNAL_VAR_INIT_8 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN)
   #undef RTE_EcuM_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN
   #error "RTE does not support RTE_EcuM_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN memory section"

 #elif defined (RTE_EcuM_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
   #undef RTE_EcuM_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_STOP_SEC_INTERNAL_VAR_NO_INIT_16)
   #undef RTE_EcuM_STOP_SEC_INTERNAL_VAR_NO_INIT_16
   #pragma ghs section bss=default

 #elif defined (RTE_EcuM_STOP_SEC_INTERNAL_VAR_NO_INIT_32)
   #undef RTE_EcuM_STOP_SEC_INTERNAL_VAR_NO_INIT_32
   #pragma ghs section bss=default

 #elif defined (RTE_EcuM_STOP_SEC_INTERNAL_VAR_NO_INIT_8)
   #undef RTE_EcuM_STOP_SEC_INTERNAL_VAR_NO_INIT_8
   #pragma ghs section bss=default

 #elif defined (RTE_EcuM_STOP_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN)
   #undef RTE_EcuM_STOP_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_EcuM_STOP_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_EcuM_STOP_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16)
   #undef RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32)
   #undef RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8)
   #undef RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16)
   #undef RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32)
   #undef RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8)
   #undef RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_CLEARED_16)
   #undef RTE_EcuM_STOP_SEC_VAR_CLEARED_16
   #pragma ghs section bss=default

 #elif defined (RTE_EcuM_STOP_SEC_VAR_CLEARED_32)
   #undef RTE_EcuM_STOP_SEC_VAR_CLEARED_32
   #pragma ghs section bss=default

 #elif defined (RTE_EcuM_STOP_SEC_VAR_CLEARED_8)
   #undef RTE_EcuM_STOP_SEC_VAR_CLEARED_8
   #pragma ghs section bss=default

 #elif defined (RTE_EcuM_STOP_SEC_VAR_CLEARED_BOOLEAN)
   #undef RTE_EcuM_STOP_SEC_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_EcuM_STOP_SEC_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_EcuM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_EcuM_STOP_SEC_VAR_FAST_CLEARED_16)
   #undef RTE_EcuM_STOP_SEC_VAR_FAST_CLEARED_16
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_FAST_CLEARED_16 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_FAST_CLEARED_32)
   #undef RTE_EcuM_STOP_SEC_VAR_FAST_CLEARED_32
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_FAST_CLEARED_32 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_FAST_CLEARED_8)
   #undef RTE_EcuM_STOP_SEC_VAR_FAST_CLEARED_8
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_FAST_CLEARED_8 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN)
   #undef RTE_EcuM_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
   #undef RTE_EcuM_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_FAST_INIT_16)
   #undef RTE_EcuM_STOP_SEC_VAR_FAST_INIT_16
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_FAST_INIT_16 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_FAST_INIT_32)
   #undef RTE_EcuM_STOP_SEC_VAR_FAST_INIT_32
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_FAST_INIT_32 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_FAST_INIT_8)
   #undef RTE_EcuM_STOP_SEC_VAR_FAST_INIT_8
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_FAST_INIT_8 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_FAST_INIT_BOOLEAN)
   #undef RTE_EcuM_STOP_SEC_VAR_FAST_INIT_BOOLEAN
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_FAST_INIT_BOOLEAN memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED)
   #undef RTE_EcuM_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_FAST_NO_INIT_16)
   #undef RTE_EcuM_STOP_SEC_VAR_FAST_NO_INIT_16
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_FAST_NO_INIT_16 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_FAST_NO_INIT_32)
   #undef RTE_EcuM_STOP_SEC_VAR_FAST_NO_INIT_32
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_FAST_NO_INIT_32 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_FAST_NO_INIT_8)
   #undef RTE_EcuM_STOP_SEC_VAR_FAST_NO_INIT_8
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_FAST_NO_INIT_8 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN)
   #undef RTE_EcuM_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED)
   #undef RTE_EcuM_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16)
   #undef RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32)
   #undef RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8)
   #undef RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_INIT_16)
   #undef RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_INIT_16
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_INIT_32)
   #undef RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_INIT_32
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_INIT_8)
   #undef RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_INIT_8
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN)
   #undef RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_INIT_16)
   #undef RTE_EcuM_STOP_SEC_VAR_INIT_16
   #pragma ghs section data=default

 #elif defined (RTE_EcuM_STOP_SEC_VAR_INIT_32)
   #undef RTE_EcuM_STOP_SEC_VAR_INIT_32
   #pragma ghs section data=default

 #elif defined (RTE_EcuM_STOP_SEC_VAR_INIT_8)
   #undef RTE_EcuM_STOP_SEC_VAR_INIT_8
   #pragma ghs section data=default

 #elif defined (RTE_EcuM_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED)
   #undef RTE_EcuM_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
   #pragma ghs section data=default

 #elif defined (RTE_EcuM_STOP_SEC_VAR_INIT_BOOLEAN)
   #undef RTE_EcuM_STOP_SEC_VAR_INIT_BOOLEAN
   #pragma ghs section data=default

 #elif defined (RTE_EcuM_STOP_SEC_VAR_INIT_UNSPECIFIED)
   #undef RTE_EcuM_STOP_SEC_VAR_INIT_UNSPECIFIED
   #pragma ghs section data=default

 #elif defined (RTE_EcuM_STOP_SEC_VAR_NO_INIT_16)
   #undef RTE_EcuM_STOP_SEC_VAR_NO_INIT_16
   #pragma ghs section bss=default

 #elif defined (RTE_EcuM_STOP_SEC_VAR_NO_INIT_32)
   #undef RTE_EcuM_STOP_SEC_VAR_NO_INIT_32
   #pragma ghs section bss=default

 #elif defined (RTE_EcuM_STOP_SEC_VAR_NO_INIT_8)
   #undef RTE_EcuM_STOP_SEC_VAR_NO_INIT_8
   #pragma ghs section bss=default

 #elif defined (RTE_EcuM_STOP_SEC_VAR_NO_INIT_BOOLEAN)
   #undef RTE_EcuM_STOP_SEC_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_EcuM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_EcuM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_EcuM_STOP_SEC_VAR_POWER_ON_CLEARED_16)
   #undef RTE_EcuM_STOP_SEC_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_POWER_ON_CLEARED_32)
   #undef RTE_EcuM_STOP_SEC_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_POWER_ON_CLEARED_8)
   #undef RTE_EcuM_STOP_SEC_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_EcuM_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_EcuM_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_POWER_ON_INIT_16)
   #undef RTE_EcuM_STOP_SEC_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_POWER_ON_INIT_32)
   #undef RTE_EcuM_STOP_SEC_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_POWER_ON_INIT_8)
   #undef RTE_EcuM_STOP_SEC_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_EcuM_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_EcuM_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SAVED_ZONE_16)
   #undef RTE_EcuM_STOP_SEC_VAR_SAVED_ZONE_16
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SAVED_ZONE_32)
   #undef RTE_EcuM_STOP_SEC_VAR_SAVED_ZONE_32
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SAVED_ZONE_8)
   #undef RTE_EcuM_STOP_SEC_VAR_SAVED_ZONE_8
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SAVED_ZONE_BOOLEAN)
   #undef RTE_EcuM_STOP_SEC_VAR_SAVED_ZONE_BOOLEAN
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED)
   #undef RTE_EcuM_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SLOW_CLEARED_16)
   #undef RTE_EcuM_STOP_SEC_VAR_SLOW_CLEARED_16
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_SLOW_CLEARED_16 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SLOW_CLEARED_32)
   #undef RTE_EcuM_STOP_SEC_VAR_SLOW_CLEARED_32
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_SLOW_CLEARED_32 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SLOW_CLEARED_8)
   #undef RTE_EcuM_STOP_SEC_VAR_SLOW_CLEARED_8
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_SLOW_CLEARED_8 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN)
   #undef RTE_EcuM_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
   #undef RTE_EcuM_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SLOW_INIT_16)
   #undef RTE_EcuM_STOP_SEC_VAR_SLOW_INIT_16
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_SLOW_INIT_16 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SLOW_INIT_32)
   #undef RTE_EcuM_STOP_SEC_VAR_SLOW_INIT_32
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_SLOW_INIT_32 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SLOW_INIT_8)
   #undef RTE_EcuM_STOP_SEC_VAR_SLOW_INIT_8
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_SLOW_INIT_8 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SLOW_INIT_BOOLEAN)
   #undef RTE_EcuM_STOP_SEC_VAR_SLOW_INIT_BOOLEAN
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_SLOW_INIT_BOOLEAN memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED)
   #undef RTE_EcuM_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SLOW_NO_INIT_16)
   #undef RTE_EcuM_STOP_SEC_VAR_SLOW_NO_INIT_16
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_SLOW_NO_INIT_16 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SLOW_NO_INIT_32)
   #undef RTE_EcuM_STOP_SEC_VAR_SLOW_NO_INIT_32
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_SLOW_NO_INIT_32 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SLOW_NO_INIT_8)
   #undef RTE_EcuM_STOP_SEC_VAR_SLOW_NO_INIT_8
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_SLOW_NO_INIT_8 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN)
   #undef RTE_EcuM_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED)
   #undef RTE_EcuM_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16)
   #undef RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32)
   #undef RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8)
   #undef RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16)
   #undef RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32)
   #undef RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8)
   #undef RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN)
   #undef RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_EcuM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_START_SEC_CALIB_16)
   #undef RTE_Fota_START_SEC_CALIB_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_Fota_START_SEC_CALIB_32)
   #undef RTE_Fota_START_SEC_CALIB_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_Fota_START_SEC_CALIB_8)
   #undef RTE_Fota_START_SEC_CALIB_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_Fota_START_SEC_CALIB_BOOLEAN)
   #undef RTE_Fota_START_SEC_CALIB_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_Fota_START_SEC_CALIB_UNSPECIFIED)
   #undef RTE_Fota_START_SEC_CALIB_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_Fota_START_SEC_CALLOUT_CODE)
   #undef RTE_Fota_START_SEC_CALLOUT_CODE
   #error "RTE does not support RTE_Fota_START_SEC_CALLOUT_CODE memory section"

 #elif defined (RTE_Fota_START_SEC_CARTO_16)
   #undef RTE_Fota_START_SEC_CARTO_16
   #error "RTE does not support RTE_Fota_START_SEC_CARTO_16 memory section"

 #elif defined (RTE_Fota_START_SEC_CARTO_32)
   #undef RTE_Fota_START_SEC_CARTO_32
   #error "RTE does not support RTE_Fota_START_SEC_CARTO_32 memory section"

 #elif defined (RTE_Fota_START_SEC_CARTO_8)
   #undef RTE_Fota_START_SEC_CARTO_8
   #error "RTE does not support RTE_Fota_START_SEC_CARTO_8 memory section"

 #elif defined (RTE_Fota_START_SEC_CARTO_BOOLEAN)
   #undef RTE_Fota_START_SEC_CARTO_BOOLEAN
   #error "RTE does not support RTE_Fota_START_SEC_CARTO_BOOLEAN memory section"

 #elif defined (RTE_Fota_START_SEC_CARTO_UNSPECIFIED)
   #undef RTE_Fota_START_SEC_CARTO_UNSPECIFIED
   #error "RTE does not support RTE_Fota_START_SEC_CARTO_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_START_SEC_CODE)
   #undef RTE_Fota_START_SEC_CODE
   #pragma ghs section text=".text.DEFAULT_CODE"
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_Fota_START_SEC_CODE_ASIL_D)
   #undef RTE_Fota_START_SEC_CODE_ASIL_D
   #pragma ghs section text=".text.DEFAULT_CODE"
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_Fota_START_SEC_CODE_FAST)
   #undef RTE_Fota_START_SEC_CODE_FAST
   #error "RTE does not support RTE_Fota_START_SEC_CODE_FAST memory section"

 #elif defined (RTE_Fota_START_SEC_CODE_SLOW)
   #undef RTE_Fota_START_SEC_CODE_SLOW
   #error "RTE does not support RTE_Fota_START_SEC_CODE_SLOW memory section"

 #elif defined (RTE_Fota_START_SEC_CONFIG_DATA_16)
   #undef RTE_Fota_START_SEC_CONFIG_DATA_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_Fota_START_SEC_CONFIG_DATA_32)
   #undef RTE_Fota_START_SEC_CONFIG_DATA_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_Fota_START_SEC_CONFIG_DATA_8)
   #undef RTE_Fota_START_SEC_CONFIG_DATA_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_Fota_START_SEC_CONFIG_DATA_BOOLEAN)
   #undef RTE_Fota_START_SEC_CONFIG_DATA_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_Fota_START_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef RTE_Fota_START_SEC_CONFIG_DATA_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_Fota_START_SEC_CONST_16)
   #undef RTE_Fota_START_SEC_CONST_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_Fota_START_SEC_CONST_32)
   #undef RTE_Fota_START_SEC_CONST_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_Fota_START_SEC_CONST_8)
   #undef RTE_Fota_START_SEC_CONST_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_Fota_START_SEC_CONST_ASIL_D_UNSPECIFIED)
   #undef RTE_Fota_START_SEC_CONST_ASIL_D_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_Fota_START_SEC_CONST_BOOLEAN)
   #undef RTE_Fota_START_SEC_CONST_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_Fota_START_SEC_CONST_SAVED_RECOVERY_ZONE_16)
   #undef RTE_Fota_START_SEC_CONST_SAVED_RECOVERY_ZONE_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_Fota_START_SEC_CONST_SAVED_RECOVERY_ZONE_32)
   #undef RTE_Fota_START_SEC_CONST_SAVED_RECOVERY_ZONE_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_Fota_START_SEC_CONST_SAVED_RECOVERY_ZONE_8)
   #undef RTE_Fota_START_SEC_CONST_SAVED_RECOVERY_ZONE_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_Fota_START_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN)
   #undef RTE_Fota_START_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_Fota_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED)
   #undef RTE_Fota_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_Fota_START_SEC_CONST_UNSPECIFIED)
   #undef RTE_Fota_START_SEC_CONST_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_Fota_START_SEC_INTERNAL_VAR_CLEARED_16)
   #undef RTE_Fota_START_SEC_INTERNAL_VAR_CLEARED_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_Fota_START_SEC_INTERNAL_VAR_CLEARED_32)
   #undef RTE_Fota_START_SEC_INTERNAL_VAR_CLEARED_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_Fota_START_SEC_INTERNAL_VAR_CLEARED_8)
   #undef RTE_Fota_START_SEC_INTERNAL_VAR_CLEARED_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_Fota_START_SEC_INTERNAL_VAR_CLEARED_BOOLEAN)
   #undef RTE_Fota_START_SEC_INTERNAL_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_Fota_START_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_Fota_START_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_Fota_START_SEC_INTERNAL_VAR_INIT_16)
   #undef RTE_Fota_START_SEC_INTERNAL_VAR_INIT_16
   #error "RTE does not support RTE_Fota_START_SEC_INTERNAL_VAR_INIT_16 memory section"

 #elif defined (RTE_Fota_START_SEC_INTERNAL_VAR_INIT_32)
   #undef RTE_Fota_START_SEC_INTERNAL_VAR_INIT_32
   #error "RTE does not support RTE_Fota_START_SEC_INTERNAL_VAR_INIT_32 memory section"

 #elif defined (RTE_Fota_START_SEC_INTERNAL_VAR_INIT_8)
   #undef RTE_Fota_START_SEC_INTERNAL_VAR_INIT_8
   #error "RTE does not support RTE_Fota_START_SEC_INTERNAL_VAR_INIT_8 memory section"

 #elif defined (RTE_Fota_START_SEC_INTERNAL_VAR_INIT_BOOLEAN)
   #undef RTE_Fota_START_SEC_INTERNAL_VAR_INIT_BOOLEAN
   #error "RTE does not support RTE_Fota_START_SEC_INTERNAL_VAR_INIT_BOOLEAN memory section"

 #elif defined (RTE_Fota_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
   #undef RTE_Fota_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Fota_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_START_SEC_INTERNAL_VAR_NO_INIT_16)
   #undef RTE_Fota_START_SEC_INTERNAL_VAR_NO_INIT_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_Fota_START_SEC_INTERNAL_VAR_NO_INIT_32)
   #undef RTE_Fota_START_SEC_INTERNAL_VAR_NO_INIT_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_Fota_START_SEC_INTERNAL_VAR_NO_INIT_8)
   #undef RTE_Fota_START_SEC_INTERNAL_VAR_NO_INIT_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_Fota_START_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN)
   #undef RTE_Fota_START_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_Fota_START_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_Fota_START_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16)
   #undef RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32)
   #undef RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8)
   #undef RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16)
   #undef RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32)
   #undef RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8)
   #undef RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Fota_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_CLEARED_16)
   #undef RTE_Fota_START_SEC_VAR_CLEARED_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_Fota_START_SEC_VAR_CLEARED_32)
   #undef RTE_Fota_START_SEC_VAR_CLEARED_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_Fota_START_SEC_VAR_CLEARED_8)
   #undef RTE_Fota_START_SEC_VAR_CLEARED_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_Fota_START_SEC_VAR_CLEARED_BOOLEAN)
   #undef RTE_Fota_START_SEC_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_Fota_START_SEC_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_Fota_START_SEC_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_Fota_START_SEC_VAR_FAST_CLEARED_16)
   #undef RTE_Fota_START_SEC_VAR_FAST_CLEARED_16
   #error "RTE does not support RTE_Fota_START_SEC_VAR_FAST_CLEARED_16 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_FAST_CLEARED_32)
   #undef RTE_Fota_START_SEC_VAR_FAST_CLEARED_32
   #error "RTE does not support RTE_Fota_START_SEC_VAR_FAST_CLEARED_32 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_FAST_CLEARED_8)
   #undef RTE_Fota_START_SEC_VAR_FAST_CLEARED_8
   #error "RTE does not support RTE_Fota_START_SEC_VAR_FAST_CLEARED_8 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_FAST_CLEARED_BOOLEAN)
   #undef RTE_Fota_START_SEC_VAR_FAST_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Fota_START_SEC_VAR_FAST_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
   #undef RTE_Fota_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Fota_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_FAST_INIT_16)
   #undef RTE_Fota_START_SEC_VAR_FAST_INIT_16
   #error "RTE does not support RTE_Fota_START_SEC_VAR_FAST_INIT_16 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_FAST_INIT_32)
   #undef RTE_Fota_START_SEC_VAR_FAST_INIT_32
   #error "RTE does not support RTE_Fota_START_SEC_VAR_FAST_INIT_32 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_FAST_INIT_8)
   #undef RTE_Fota_START_SEC_VAR_FAST_INIT_8
   #error "RTE does not support RTE_Fota_START_SEC_VAR_FAST_INIT_8 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_FAST_INIT_BOOLEAN)
   #undef RTE_Fota_START_SEC_VAR_FAST_INIT_BOOLEAN
   #error "RTE does not support RTE_Fota_START_SEC_VAR_FAST_INIT_BOOLEAN memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_FAST_INIT_UNSPECIFIED)
   #undef RTE_Fota_START_SEC_VAR_FAST_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Fota_START_SEC_VAR_FAST_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_FAST_NO_INIT_16)
   #undef RTE_Fota_START_SEC_VAR_FAST_NO_INIT_16
   #error "RTE does not support RTE_Fota_START_SEC_VAR_FAST_NO_INIT_16 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_FAST_NO_INIT_32)
   #undef RTE_Fota_START_SEC_VAR_FAST_NO_INIT_32
   #error "RTE does not support RTE_Fota_START_SEC_VAR_FAST_NO_INIT_32 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_FAST_NO_INIT_8)
   #undef RTE_Fota_START_SEC_VAR_FAST_NO_INIT_8
   #error "RTE does not support RTE_Fota_START_SEC_VAR_FAST_NO_INIT_8 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_FAST_NO_INIT_BOOLEAN)
   #undef RTE_Fota_START_SEC_VAR_FAST_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_Fota_START_SEC_VAR_FAST_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED)
   #undef RTE_Fota_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Fota_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_FAST_POWER_ON_CLEARED_16)
   #undef RTE_Fota_START_SEC_VAR_FAST_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Fota_START_SEC_VAR_FAST_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_FAST_POWER_ON_CLEARED_32)
   #undef RTE_Fota_START_SEC_VAR_FAST_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Fota_START_SEC_VAR_FAST_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_FAST_POWER_ON_CLEARED_8)
   #undef RTE_Fota_START_SEC_VAR_FAST_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Fota_START_SEC_VAR_FAST_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Fota_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Fota_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Fota_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Fota_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_FAST_POWER_ON_INIT_16)
   #undef RTE_Fota_START_SEC_VAR_FAST_POWER_ON_INIT_16
   #error "RTE does not support RTE_Fota_START_SEC_VAR_FAST_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_FAST_POWER_ON_INIT_32)
   #undef RTE_Fota_START_SEC_VAR_FAST_POWER_ON_INIT_32
   #error "RTE does not support RTE_Fota_START_SEC_VAR_FAST_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_FAST_POWER_ON_INIT_8)
   #undef RTE_Fota_START_SEC_VAR_FAST_POWER_ON_INIT_8
   #error "RTE does not support RTE_Fota_START_SEC_VAR_FAST_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Fota_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Fota_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Fota_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Fota_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_INIT_16)
   #undef RTE_Fota_START_SEC_VAR_INIT_16
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_Fota_START_SEC_VAR_INIT_32)
   #undef RTE_Fota_START_SEC_VAR_INIT_32
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_Fota_START_SEC_VAR_INIT_8)
   #undef RTE_Fota_START_SEC_VAR_INIT_8
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_Fota_START_SEC_VAR_INIT_BOOLEAN)
   #undef RTE_Fota_START_SEC_VAR_INIT_BOOLEAN
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_Fota_START_SEC_VAR_INIT_UNSPECIFIED)
   #undef RTE_Fota_START_SEC_VAR_INIT_UNSPECIFIED
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_Fota_START_SEC_VAR_NO_INIT_16)
   #undef RTE_Fota_START_SEC_VAR_NO_INIT_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_Fota_START_SEC_VAR_NO_INIT_32)
   #undef RTE_Fota_START_SEC_VAR_NO_INIT_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_Fota_START_SEC_VAR_NO_INIT_8)
   #undef RTE_Fota_START_SEC_VAR_NO_INIT_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_Fota_START_SEC_VAR_NO_INIT_BOOLEAN)
   #undef RTE_Fota_START_SEC_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_Fota_START_SEC_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_Fota_START_SEC_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_Fota_START_SEC_VAR_POWER_ON_CLEARED_16)
   #undef RTE_Fota_START_SEC_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Fota_START_SEC_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_POWER_ON_CLEARED_32)
   #undef RTE_Fota_START_SEC_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Fota_START_SEC_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_POWER_ON_CLEARED_8)
   #undef RTE_Fota_START_SEC_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Fota_START_SEC_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Fota_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Fota_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Fota_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Fota_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_POWER_ON_INIT_16)
   #undef RTE_Fota_START_SEC_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_Fota_START_SEC_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_POWER_ON_INIT_32)
   #undef RTE_Fota_START_SEC_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_Fota_START_SEC_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_POWER_ON_INIT_8)
   #undef RTE_Fota_START_SEC_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_Fota_START_SEC_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Fota_START_SEC_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Fota_START_SEC_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Fota_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Fota_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_SAVED_ZONE_16)
   #undef RTE_Fota_START_SEC_VAR_SAVED_ZONE_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_Fota_START_SEC_VAR_SAVED_ZONE_32)
   #undef RTE_Fota_START_SEC_VAR_SAVED_ZONE_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_Fota_START_SEC_VAR_SAVED_ZONE_8)
   #undef RTE_Fota_START_SEC_VAR_SAVED_ZONE_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_Fota_START_SEC_VAR_SAVED_ZONE_BOOLEAN)
   #undef RTE_Fota_START_SEC_VAR_SAVED_ZONE_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_Fota_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED)
   #undef RTE_Fota_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_Fota_START_SEC_VAR_SLOW_CLEARED_16)
   #undef RTE_Fota_START_SEC_VAR_SLOW_CLEARED_16
   #error "RTE does not support RTE_Fota_START_SEC_VAR_SLOW_CLEARED_16 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_SLOW_CLEARED_32)
   #undef RTE_Fota_START_SEC_VAR_SLOW_CLEARED_32
   #error "RTE does not support RTE_Fota_START_SEC_VAR_SLOW_CLEARED_32 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_SLOW_CLEARED_8)
   #undef RTE_Fota_START_SEC_VAR_SLOW_CLEARED_8
   #error "RTE does not support RTE_Fota_START_SEC_VAR_SLOW_CLEARED_8 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_SLOW_CLEARED_BOOLEAN)
   #undef RTE_Fota_START_SEC_VAR_SLOW_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Fota_START_SEC_VAR_SLOW_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
   #undef RTE_Fota_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Fota_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_SLOW_INIT_16)
   #undef RTE_Fota_START_SEC_VAR_SLOW_INIT_16
   #error "RTE does not support RTE_Fota_START_SEC_VAR_SLOW_INIT_16 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_SLOW_INIT_32)
   #undef RTE_Fota_START_SEC_VAR_SLOW_INIT_32
   #error "RTE does not support RTE_Fota_START_SEC_VAR_SLOW_INIT_32 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_SLOW_INIT_8)
   #undef RTE_Fota_START_SEC_VAR_SLOW_INIT_8
   #error "RTE does not support RTE_Fota_START_SEC_VAR_SLOW_INIT_8 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_SLOW_INIT_BOOLEAN)
   #undef RTE_Fota_START_SEC_VAR_SLOW_INIT_BOOLEAN
   #error "RTE does not support RTE_Fota_START_SEC_VAR_SLOW_INIT_BOOLEAN memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_SLOW_INIT_UNSPECIFIED)
   #undef RTE_Fota_START_SEC_VAR_SLOW_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Fota_START_SEC_VAR_SLOW_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_SLOW_NO_INIT_16)
   #undef RTE_Fota_START_SEC_VAR_SLOW_NO_INIT_16
   #error "RTE does not support RTE_Fota_START_SEC_VAR_SLOW_NO_INIT_16 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_SLOW_NO_INIT_32)
   #undef RTE_Fota_START_SEC_VAR_SLOW_NO_INIT_32
   #error "RTE does not support RTE_Fota_START_SEC_VAR_SLOW_NO_INIT_32 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_SLOW_NO_INIT_8)
   #undef RTE_Fota_START_SEC_VAR_SLOW_NO_INIT_8
   #error "RTE does not support RTE_Fota_START_SEC_VAR_SLOW_NO_INIT_8 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN)
   #undef RTE_Fota_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_Fota_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED)
   #undef RTE_Fota_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Fota_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16)
   #undef RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32)
   #undef RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8)
   #undef RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_INIT_16)
   #undef RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_INIT_16
   #error "RTE does not support RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_INIT_32)
   #undef RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_INIT_32
   #error "RTE does not support RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_INIT_8)
   #undef RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_INIT_8
   #error "RTE does not support RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Fota_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_STOP_SEC_CALIB_16)
   #undef RTE_Fota_STOP_SEC_CALIB_16
   #pragma ghs section rodata=default

 #elif defined (RTE_Fota_STOP_SEC_CALIB_32)
   #undef RTE_Fota_STOP_SEC_CALIB_32
   #pragma ghs section rodata=default

 #elif defined (RTE_Fota_STOP_SEC_CALIB_8)
   #undef RTE_Fota_STOP_SEC_CALIB_8
   #pragma ghs section rodata=default

 #elif defined (RTE_Fota_STOP_SEC_CALIB_BOOLEAN)
   #undef RTE_Fota_STOP_SEC_CALIB_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_Fota_STOP_SEC_CALIB_UNSPECIFIED)
   #undef RTE_Fota_STOP_SEC_CALIB_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_Fota_STOP_SEC_CALLOUT_CODE)
   #undef RTE_Fota_STOP_SEC_CALLOUT_CODE
   #error "RTE does not support RTE_Fota_STOP_SEC_CALLOUT_CODE memory section"

 #elif defined (RTE_Fota_STOP_SEC_CARTO_16)
   #undef RTE_Fota_STOP_SEC_CARTO_16
   #error "RTE does not support RTE_Fota_STOP_SEC_CARTO_16 memory section"

 #elif defined (RTE_Fota_STOP_SEC_CARTO_32)
   #undef RTE_Fota_STOP_SEC_CARTO_32
   #error "RTE does not support RTE_Fota_STOP_SEC_CARTO_32 memory section"

 #elif defined (RTE_Fota_STOP_SEC_CARTO_8)
   #undef RTE_Fota_STOP_SEC_CARTO_8
   #error "RTE does not support RTE_Fota_STOP_SEC_CARTO_8 memory section"

 #elif defined (RTE_Fota_STOP_SEC_CARTO_BOOLEAN)
   #undef RTE_Fota_STOP_SEC_CARTO_BOOLEAN
   #error "RTE does not support RTE_Fota_STOP_SEC_CARTO_BOOLEAN memory section"

 #elif defined (RTE_Fota_STOP_SEC_CARTO_UNSPECIFIED)
   #undef RTE_Fota_STOP_SEC_CARTO_UNSPECIFIED
   #error "RTE does not support RTE_Fota_STOP_SEC_CARTO_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_STOP_SEC_CODE)
   #undef RTE_Fota_STOP_SEC_CODE
   #pragma ghs section data=default
   #pragma ghs section bss=default
   #pragma ghs section rodata=default
   #pragma ghs section text=default

 #elif defined (RTE_Fota_STOP_SEC_CODE_ASIL_D)
   #undef RTE_Fota_STOP_SEC_CODE_ASIL_D
   #pragma ghs section data=default
   #pragma ghs section bss=default
   #pragma ghs section rodata=default
   #pragma ghs section text=default

 #elif defined (RTE_Fota_STOP_SEC_CODE_FAST)
   #undef RTE_Fota_STOP_SEC_CODE_FAST
   #error "RTE does not support RTE_Fota_STOP_SEC_CODE_FAST memory section"

 #elif defined (RTE_Fota_STOP_SEC_CODE_SLOW)
   #undef RTE_Fota_STOP_SEC_CODE_SLOW
   #error "RTE does not support RTE_Fota_STOP_SEC_CODE_SLOW memory section"

 #elif defined (RTE_Fota_STOP_SEC_CONFIG_DATA_16)
   #undef RTE_Fota_STOP_SEC_CONFIG_DATA_16
   #pragma ghs section rodata=default

 #elif defined (RTE_Fota_STOP_SEC_CONFIG_DATA_32)
   #undef RTE_Fota_STOP_SEC_CONFIG_DATA_32
   #pragma ghs section rodata=default

 #elif defined (RTE_Fota_STOP_SEC_CONFIG_DATA_8)
   #undef RTE_Fota_STOP_SEC_CONFIG_DATA_8
   #pragma ghs section rodata=default

 #elif defined (RTE_Fota_STOP_SEC_CONFIG_DATA_BOOLEAN)
   #undef RTE_Fota_STOP_SEC_CONFIG_DATA_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_Fota_STOP_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef RTE_Fota_STOP_SEC_CONFIG_DATA_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_Fota_STOP_SEC_CONST_16)
   #undef RTE_Fota_STOP_SEC_CONST_16
   #pragma ghs section rodata=default

 #elif defined (RTE_Fota_STOP_SEC_CONST_32)
   #undef RTE_Fota_STOP_SEC_CONST_32
   #pragma ghs section rodata=default

 #elif defined (RTE_Fota_STOP_SEC_CONST_8)
   #undef RTE_Fota_STOP_SEC_CONST_8
   #pragma ghs section rodata=default

 #elif defined (RTE_Fota_STOP_SEC_CONST_ASIL_D_UNSPECIFIED)
   #undef RTE_Fota_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_Fota_STOP_SEC_CONST_BOOLEAN)
   #undef RTE_Fota_STOP_SEC_CONST_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_Fota_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16)
   #undef RTE_Fota_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16
   #pragma ghs section rodata=default

 #elif defined (RTE_Fota_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32)
   #undef RTE_Fota_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32
   #pragma ghs section rodata=default

 #elif defined (RTE_Fota_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8)
   #undef RTE_Fota_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8
   #pragma ghs section rodata=default

 #elif defined (RTE_Fota_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN)
   #undef RTE_Fota_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_Fota_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED)
   #undef RTE_Fota_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_Fota_STOP_SEC_CONST_UNSPECIFIED)
   #undef RTE_Fota_STOP_SEC_CONST_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_Fota_STOP_SEC_INTERNAL_VAR_CLEARED_16)
   #undef RTE_Fota_STOP_SEC_INTERNAL_VAR_CLEARED_16
   #pragma ghs section bss=default

 #elif defined (RTE_Fota_STOP_SEC_INTERNAL_VAR_CLEARED_32)
   #undef RTE_Fota_STOP_SEC_INTERNAL_VAR_CLEARED_32
   #pragma ghs section bss=default

 #elif defined (RTE_Fota_STOP_SEC_INTERNAL_VAR_CLEARED_8)
   #undef RTE_Fota_STOP_SEC_INTERNAL_VAR_CLEARED_8
   #pragma ghs section bss=default

 #elif defined (RTE_Fota_STOP_SEC_INTERNAL_VAR_CLEARED_BOOLEAN)
   #undef RTE_Fota_STOP_SEC_INTERNAL_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_Fota_STOP_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_Fota_STOP_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_Fota_STOP_SEC_INTERNAL_VAR_INIT_16)
   #undef RTE_Fota_STOP_SEC_INTERNAL_VAR_INIT_16
   #error "RTE does not support RTE_Fota_STOP_SEC_INTERNAL_VAR_INIT_16 memory section"

 #elif defined (RTE_Fota_STOP_SEC_INTERNAL_VAR_INIT_32)
   #undef RTE_Fota_STOP_SEC_INTERNAL_VAR_INIT_32
   #error "RTE does not support RTE_Fota_STOP_SEC_INTERNAL_VAR_INIT_32 memory section"

 #elif defined (RTE_Fota_STOP_SEC_INTERNAL_VAR_INIT_8)
   #undef RTE_Fota_STOP_SEC_INTERNAL_VAR_INIT_8
   #error "RTE does not support RTE_Fota_STOP_SEC_INTERNAL_VAR_INIT_8 memory section"

 #elif defined (RTE_Fota_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN)
   #undef RTE_Fota_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN
   #error "RTE does not support RTE_Fota_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN memory section"

 #elif defined (RTE_Fota_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
   #undef RTE_Fota_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Fota_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_STOP_SEC_INTERNAL_VAR_NO_INIT_16)
   #undef RTE_Fota_STOP_SEC_INTERNAL_VAR_NO_INIT_16
   #pragma ghs section bss=default

 #elif defined (RTE_Fota_STOP_SEC_INTERNAL_VAR_NO_INIT_32)
   #undef RTE_Fota_STOP_SEC_INTERNAL_VAR_NO_INIT_32
   #pragma ghs section bss=default

 #elif defined (RTE_Fota_STOP_SEC_INTERNAL_VAR_NO_INIT_8)
   #undef RTE_Fota_STOP_SEC_INTERNAL_VAR_NO_INIT_8
   #pragma ghs section bss=default

 #elif defined (RTE_Fota_STOP_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN)
   #undef RTE_Fota_STOP_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_Fota_STOP_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_Fota_STOP_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16)
   #undef RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32)
   #undef RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8)
   #undef RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16)
   #undef RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32)
   #undef RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8)
   #undef RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Fota_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_CLEARED_16)
   #undef RTE_Fota_STOP_SEC_VAR_CLEARED_16
   #pragma ghs section bss=default

 #elif defined (RTE_Fota_STOP_SEC_VAR_CLEARED_32)
   #undef RTE_Fota_STOP_SEC_VAR_CLEARED_32
   #pragma ghs section bss=default

 #elif defined (RTE_Fota_STOP_SEC_VAR_CLEARED_8)
   #undef RTE_Fota_STOP_SEC_VAR_CLEARED_8
   #pragma ghs section bss=default

 #elif defined (RTE_Fota_STOP_SEC_VAR_CLEARED_BOOLEAN)
   #undef RTE_Fota_STOP_SEC_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_Fota_STOP_SEC_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_Fota_STOP_SEC_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_Fota_STOP_SEC_VAR_FAST_CLEARED_16)
   #undef RTE_Fota_STOP_SEC_VAR_FAST_CLEARED_16
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_FAST_CLEARED_16 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_FAST_CLEARED_32)
   #undef RTE_Fota_STOP_SEC_VAR_FAST_CLEARED_32
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_FAST_CLEARED_32 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_FAST_CLEARED_8)
   #undef RTE_Fota_STOP_SEC_VAR_FAST_CLEARED_8
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_FAST_CLEARED_8 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN)
   #undef RTE_Fota_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
   #undef RTE_Fota_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_FAST_INIT_16)
   #undef RTE_Fota_STOP_SEC_VAR_FAST_INIT_16
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_FAST_INIT_16 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_FAST_INIT_32)
   #undef RTE_Fota_STOP_SEC_VAR_FAST_INIT_32
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_FAST_INIT_32 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_FAST_INIT_8)
   #undef RTE_Fota_STOP_SEC_VAR_FAST_INIT_8
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_FAST_INIT_8 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_FAST_INIT_BOOLEAN)
   #undef RTE_Fota_STOP_SEC_VAR_FAST_INIT_BOOLEAN
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_FAST_INIT_BOOLEAN memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED)
   #undef RTE_Fota_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_FAST_NO_INIT_16)
   #undef RTE_Fota_STOP_SEC_VAR_FAST_NO_INIT_16
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_FAST_NO_INIT_16 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_FAST_NO_INIT_32)
   #undef RTE_Fota_STOP_SEC_VAR_FAST_NO_INIT_32
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_FAST_NO_INIT_32 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_FAST_NO_INIT_8)
   #undef RTE_Fota_STOP_SEC_VAR_FAST_NO_INIT_8
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_FAST_NO_INIT_8 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN)
   #undef RTE_Fota_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED)
   #undef RTE_Fota_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16)
   #undef RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32)
   #undef RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8)
   #undef RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_INIT_16)
   #undef RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_INIT_16
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_INIT_32)
   #undef RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_INIT_32
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_INIT_8)
   #undef RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_INIT_8
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_INIT_16)
   #undef RTE_Fota_STOP_SEC_VAR_INIT_16
   #pragma ghs section data=default

 #elif defined (RTE_Fota_STOP_SEC_VAR_INIT_32)
   #undef RTE_Fota_STOP_SEC_VAR_INIT_32
   #pragma ghs section data=default

 #elif defined (RTE_Fota_STOP_SEC_VAR_INIT_8)
   #undef RTE_Fota_STOP_SEC_VAR_INIT_8
   #pragma ghs section data=default

 #elif defined (RTE_Fota_STOP_SEC_VAR_INIT_BOOLEAN)
   #undef RTE_Fota_STOP_SEC_VAR_INIT_BOOLEAN
   #pragma ghs section data=default

 #elif defined (RTE_Fota_STOP_SEC_VAR_INIT_UNSPECIFIED)
   #undef RTE_Fota_STOP_SEC_VAR_INIT_UNSPECIFIED
   #pragma ghs section data=default

 #elif defined (RTE_Fota_STOP_SEC_VAR_NO_INIT_16)
   #undef RTE_Fota_STOP_SEC_VAR_NO_INIT_16
   #pragma ghs section bss=default

 #elif defined (RTE_Fota_STOP_SEC_VAR_NO_INIT_32)
   #undef RTE_Fota_STOP_SEC_VAR_NO_INIT_32
   #pragma ghs section bss=default

 #elif defined (RTE_Fota_STOP_SEC_VAR_NO_INIT_8)
   #undef RTE_Fota_STOP_SEC_VAR_NO_INIT_8
   #pragma ghs section bss=default

 #elif defined (RTE_Fota_STOP_SEC_VAR_NO_INIT_BOOLEAN)
   #undef RTE_Fota_STOP_SEC_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_Fota_STOP_SEC_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_Fota_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_Fota_STOP_SEC_VAR_POWER_ON_CLEARED_16)
   #undef RTE_Fota_STOP_SEC_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_POWER_ON_CLEARED_32)
   #undef RTE_Fota_STOP_SEC_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_POWER_ON_CLEARED_8)
   #undef RTE_Fota_STOP_SEC_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Fota_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Fota_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_POWER_ON_INIT_16)
   #undef RTE_Fota_STOP_SEC_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_POWER_ON_INIT_32)
   #undef RTE_Fota_STOP_SEC_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_POWER_ON_INIT_8)
   #undef RTE_Fota_STOP_SEC_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Fota_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Fota_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_SAVED_ZONE_16)
   #undef RTE_Fota_STOP_SEC_VAR_SAVED_ZONE_16
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_Fota_STOP_SEC_VAR_SAVED_ZONE_32)
   #undef RTE_Fota_STOP_SEC_VAR_SAVED_ZONE_32
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_Fota_STOP_SEC_VAR_SAVED_ZONE_8)
   #undef RTE_Fota_STOP_SEC_VAR_SAVED_ZONE_8
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_Fota_STOP_SEC_VAR_SAVED_ZONE_BOOLEAN)
   #undef RTE_Fota_STOP_SEC_VAR_SAVED_ZONE_BOOLEAN
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_Fota_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED)
   #undef RTE_Fota_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_Fota_STOP_SEC_VAR_SLOW_CLEARED_16)
   #undef RTE_Fota_STOP_SEC_VAR_SLOW_CLEARED_16
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_SLOW_CLEARED_16 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_SLOW_CLEARED_32)
   #undef RTE_Fota_STOP_SEC_VAR_SLOW_CLEARED_32
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_SLOW_CLEARED_32 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_SLOW_CLEARED_8)
   #undef RTE_Fota_STOP_SEC_VAR_SLOW_CLEARED_8
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_SLOW_CLEARED_8 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN)
   #undef RTE_Fota_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
   #undef RTE_Fota_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_SLOW_INIT_16)
   #undef RTE_Fota_STOP_SEC_VAR_SLOW_INIT_16
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_SLOW_INIT_16 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_SLOW_INIT_32)
   #undef RTE_Fota_STOP_SEC_VAR_SLOW_INIT_32
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_SLOW_INIT_32 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_SLOW_INIT_8)
   #undef RTE_Fota_STOP_SEC_VAR_SLOW_INIT_8
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_SLOW_INIT_8 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_SLOW_INIT_BOOLEAN)
   #undef RTE_Fota_STOP_SEC_VAR_SLOW_INIT_BOOLEAN
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_SLOW_INIT_BOOLEAN memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED)
   #undef RTE_Fota_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_SLOW_NO_INIT_16)
   #undef RTE_Fota_STOP_SEC_VAR_SLOW_NO_INIT_16
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_SLOW_NO_INIT_16 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_SLOW_NO_INIT_32)
   #undef RTE_Fota_STOP_SEC_VAR_SLOW_NO_INIT_32
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_SLOW_NO_INIT_32 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_SLOW_NO_INIT_8)
   #undef RTE_Fota_STOP_SEC_VAR_SLOW_NO_INIT_8
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_SLOW_NO_INIT_8 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN)
   #undef RTE_Fota_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED)
   #undef RTE_Fota_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16)
   #undef RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32)
   #undef RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8)
   #undef RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16)
   #undef RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32)
   #undef RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8)
   #undef RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Fota_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_START_SEC_CALIB_16)
   #undef RTE_KeyM_START_SEC_CALIB_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_KeyM_START_SEC_CALIB_32)
   #undef RTE_KeyM_START_SEC_CALIB_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_KeyM_START_SEC_CALIB_8)
   #undef RTE_KeyM_START_SEC_CALIB_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_KeyM_START_SEC_CALIB_BOOLEAN)
   #undef RTE_KeyM_START_SEC_CALIB_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_KeyM_START_SEC_CALIB_UNSPECIFIED)
   #undef RTE_KeyM_START_SEC_CALIB_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_KeyM_START_SEC_CALLOUT_CODE)
   #undef RTE_KeyM_START_SEC_CALLOUT_CODE
   #error "RTE does not support RTE_KeyM_START_SEC_CALLOUT_CODE memory section"

 #elif defined (RTE_KeyM_START_SEC_CARTO_16)
   #undef RTE_KeyM_START_SEC_CARTO_16
   #error "RTE does not support RTE_KeyM_START_SEC_CARTO_16 memory section"

 #elif defined (RTE_KeyM_START_SEC_CARTO_32)
   #undef RTE_KeyM_START_SEC_CARTO_32
   #error "RTE does not support RTE_KeyM_START_SEC_CARTO_32 memory section"

 #elif defined (RTE_KeyM_START_SEC_CARTO_8)
   #undef RTE_KeyM_START_SEC_CARTO_8
   #error "RTE does not support RTE_KeyM_START_SEC_CARTO_8 memory section"

 #elif defined (RTE_KeyM_START_SEC_CARTO_BOOLEAN)
   #undef RTE_KeyM_START_SEC_CARTO_BOOLEAN
   #error "RTE does not support RTE_KeyM_START_SEC_CARTO_BOOLEAN memory section"

 #elif defined (RTE_KeyM_START_SEC_CARTO_UNSPECIFIED)
   #undef RTE_KeyM_START_SEC_CARTO_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_START_SEC_CARTO_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_START_SEC_CODE)
   #undef RTE_KeyM_START_SEC_CODE
   #pragma ghs section text=".text.DEFAULT_CODE"
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_KeyM_START_SEC_CODE_ASIL_D)
   #undef RTE_KeyM_START_SEC_CODE_ASIL_D
   #pragma ghs section text=".text.DEFAULT_CODE"
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_KeyM_START_SEC_CODE_FAST)
   #undef RTE_KeyM_START_SEC_CODE_FAST
   #error "RTE does not support RTE_KeyM_START_SEC_CODE_FAST memory section"

 #elif defined (RTE_KeyM_START_SEC_CODE_SLOW)
   #undef RTE_KeyM_START_SEC_CODE_SLOW
   #error "RTE does not support RTE_KeyM_START_SEC_CODE_SLOW memory section"

 #elif defined (RTE_KeyM_START_SEC_CONFIG_DATA_16)
   #undef RTE_KeyM_START_SEC_CONFIG_DATA_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_KeyM_START_SEC_CONFIG_DATA_32)
   #undef RTE_KeyM_START_SEC_CONFIG_DATA_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_KeyM_START_SEC_CONFIG_DATA_8)
   #undef RTE_KeyM_START_SEC_CONFIG_DATA_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_KeyM_START_SEC_CONFIG_DATA_BOOLEAN)
   #undef RTE_KeyM_START_SEC_CONFIG_DATA_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_KeyM_START_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef RTE_KeyM_START_SEC_CONFIG_DATA_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_KeyM_START_SEC_CONST_16)
   #undef RTE_KeyM_START_SEC_CONST_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_KeyM_START_SEC_CONST_32)
   #undef RTE_KeyM_START_SEC_CONST_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_KeyM_START_SEC_CONST_8)
   #undef RTE_KeyM_START_SEC_CONST_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_KeyM_START_SEC_CONST_ASIL_D_UNSPECIFIED)
   #undef RTE_KeyM_START_SEC_CONST_ASIL_D_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_KeyM_START_SEC_CONST_BOOLEAN)
   #undef RTE_KeyM_START_SEC_CONST_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_KeyM_START_SEC_CONST_SAVED_RECOVERY_ZONE_16)
   #undef RTE_KeyM_START_SEC_CONST_SAVED_RECOVERY_ZONE_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_KeyM_START_SEC_CONST_SAVED_RECOVERY_ZONE_32)
   #undef RTE_KeyM_START_SEC_CONST_SAVED_RECOVERY_ZONE_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_KeyM_START_SEC_CONST_SAVED_RECOVERY_ZONE_8)
   #undef RTE_KeyM_START_SEC_CONST_SAVED_RECOVERY_ZONE_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_KeyM_START_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN)
   #undef RTE_KeyM_START_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_KeyM_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED)
   #undef RTE_KeyM_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_KeyM_START_SEC_CONST_UNSPECIFIED)
   #undef RTE_KeyM_START_SEC_CONST_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_KeyM_START_SEC_INTERNAL_VAR_CLEARED_16)
   #undef RTE_KeyM_START_SEC_INTERNAL_VAR_CLEARED_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_KeyM_START_SEC_INTERNAL_VAR_CLEARED_32)
   #undef RTE_KeyM_START_SEC_INTERNAL_VAR_CLEARED_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_KeyM_START_SEC_INTERNAL_VAR_CLEARED_8)
   #undef RTE_KeyM_START_SEC_INTERNAL_VAR_CLEARED_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_KeyM_START_SEC_INTERNAL_VAR_CLEARED_BOOLEAN)
   #undef RTE_KeyM_START_SEC_INTERNAL_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_KeyM_START_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_KeyM_START_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_KeyM_START_SEC_INTERNAL_VAR_INIT_16)
   #undef RTE_KeyM_START_SEC_INTERNAL_VAR_INIT_16
   #error "RTE does not support RTE_KeyM_START_SEC_INTERNAL_VAR_INIT_16 memory section"

 #elif defined (RTE_KeyM_START_SEC_INTERNAL_VAR_INIT_32)
   #undef RTE_KeyM_START_SEC_INTERNAL_VAR_INIT_32
   #error "RTE does not support RTE_KeyM_START_SEC_INTERNAL_VAR_INIT_32 memory section"

 #elif defined (RTE_KeyM_START_SEC_INTERNAL_VAR_INIT_8)
   #undef RTE_KeyM_START_SEC_INTERNAL_VAR_INIT_8
   #error "RTE does not support RTE_KeyM_START_SEC_INTERNAL_VAR_INIT_8 memory section"

 #elif defined (RTE_KeyM_START_SEC_INTERNAL_VAR_INIT_BOOLEAN)
   #undef RTE_KeyM_START_SEC_INTERNAL_VAR_INIT_BOOLEAN
   #error "RTE does not support RTE_KeyM_START_SEC_INTERNAL_VAR_INIT_BOOLEAN memory section"

 #elif defined (RTE_KeyM_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
   #undef RTE_KeyM_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_START_SEC_INTERNAL_VAR_NO_INIT_16)
   #undef RTE_KeyM_START_SEC_INTERNAL_VAR_NO_INIT_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_KeyM_START_SEC_INTERNAL_VAR_NO_INIT_32)
   #undef RTE_KeyM_START_SEC_INTERNAL_VAR_NO_INIT_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_KeyM_START_SEC_INTERNAL_VAR_NO_INIT_8)
   #undef RTE_KeyM_START_SEC_INTERNAL_VAR_NO_INIT_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_KeyM_START_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN)
   #undef RTE_KeyM_START_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_KeyM_START_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_KeyM_START_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16)
   #undef RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32)
   #undef RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8)
   #undef RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16)
   #undef RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32)
   #undef RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8)
   #undef RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_CLEARED_16)
   #undef RTE_KeyM_START_SEC_VAR_CLEARED_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_KeyM_START_SEC_VAR_CLEARED_32)
   #undef RTE_KeyM_START_SEC_VAR_CLEARED_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_KeyM_START_SEC_VAR_CLEARED_8)
   #undef RTE_KeyM_START_SEC_VAR_CLEARED_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_KeyM_START_SEC_VAR_CLEARED_BOOLEAN)
   #undef RTE_KeyM_START_SEC_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_KeyM_START_SEC_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_KeyM_START_SEC_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_KeyM_START_SEC_VAR_FAST_CLEARED_16)
   #undef RTE_KeyM_START_SEC_VAR_FAST_CLEARED_16
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_FAST_CLEARED_16 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_FAST_CLEARED_32)
   #undef RTE_KeyM_START_SEC_VAR_FAST_CLEARED_32
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_FAST_CLEARED_32 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_FAST_CLEARED_8)
   #undef RTE_KeyM_START_SEC_VAR_FAST_CLEARED_8
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_FAST_CLEARED_8 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_FAST_CLEARED_BOOLEAN)
   #undef RTE_KeyM_START_SEC_VAR_FAST_CLEARED_BOOLEAN
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_FAST_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
   #undef RTE_KeyM_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_FAST_INIT_16)
   #undef RTE_KeyM_START_SEC_VAR_FAST_INIT_16
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_FAST_INIT_16 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_FAST_INIT_32)
   #undef RTE_KeyM_START_SEC_VAR_FAST_INIT_32
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_FAST_INIT_32 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_FAST_INIT_8)
   #undef RTE_KeyM_START_SEC_VAR_FAST_INIT_8
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_FAST_INIT_8 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_FAST_INIT_BOOLEAN)
   #undef RTE_KeyM_START_SEC_VAR_FAST_INIT_BOOLEAN
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_FAST_INIT_BOOLEAN memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_FAST_INIT_UNSPECIFIED)
   #undef RTE_KeyM_START_SEC_VAR_FAST_INIT_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_FAST_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_FAST_NO_INIT_16)
   #undef RTE_KeyM_START_SEC_VAR_FAST_NO_INIT_16
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_FAST_NO_INIT_16 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_FAST_NO_INIT_32)
   #undef RTE_KeyM_START_SEC_VAR_FAST_NO_INIT_32
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_FAST_NO_INIT_32 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_FAST_NO_INIT_8)
   #undef RTE_KeyM_START_SEC_VAR_FAST_NO_INIT_8
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_FAST_NO_INIT_8 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_FAST_NO_INIT_BOOLEAN)
   #undef RTE_KeyM_START_SEC_VAR_FAST_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_FAST_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED)
   #undef RTE_KeyM_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_CLEARED_16)
   #undef RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_CLEARED_32)
   #undef RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_CLEARED_8)
   #undef RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_INIT_16)
   #undef RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_INIT_16
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_INIT_32)
   #undef RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_INIT_32
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_INIT_8)
   #undef RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_INIT_8
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN)
   #undef RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_INIT_16)
   #undef RTE_KeyM_START_SEC_VAR_INIT_16
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_KeyM_START_SEC_VAR_INIT_32)
   #undef RTE_KeyM_START_SEC_VAR_INIT_32
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_KeyM_START_SEC_VAR_INIT_8)
   #undef RTE_KeyM_START_SEC_VAR_INIT_8
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_KeyM_START_SEC_VAR_INIT_BOOLEAN)
   #undef RTE_KeyM_START_SEC_VAR_INIT_BOOLEAN
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_KeyM_START_SEC_VAR_INIT_UNSPECIFIED)
   #undef RTE_KeyM_START_SEC_VAR_INIT_UNSPECIFIED
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_KeyM_START_SEC_VAR_NO_INIT_16)
   #undef RTE_KeyM_START_SEC_VAR_NO_INIT_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_KeyM_START_SEC_VAR_NO_INIT_32)
   #undef RTE_KeyM_START_SEC_VAR_NO_INIT_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_KeyM_START_SEC_VAR_NO_INIT_8)
   #undef RTE_KeyM_START_SEC_VAR_NO_INIT_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_KeyM_START_SEC_VAR_NO_INIT_BOOLEAN)
   #undef RTE_KeyM_START_SEC_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_KeyM_START_SEC_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_KeyM_START_SEC_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_KeyM_START_SEC_VAR_POWER_ON_CLEARED_16)
   #undef RTE_KeyM_START_SEC_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_POWER_ON_CLEARED_32)
   #undef RTE_KeyM_START_SEC_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_POWER_ON_CLEARED_8)
   #undef RTE_KeyM_START_SEC_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_KeyM_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_KeyM_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_POWER_ON_INIT_16)
   #undef RTE_KeyM_START_SEC_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_POWER_ON_INIT_32)
   #undef RTE_KeyM_START_SEC_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_POWER_ON_INIT_8)
   #undef RTE_KeyM_START_SEC_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_KeyM_START_SEC_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_KeyM_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_SAVED_ZONE_16)
   #undef RTE_KeyM_START_SEC_VAR_SAVED_ZONE_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_KeyM_START_SEC_VAR_SAVED_ZONE_32)
   #undef RTE_KeyM_START_SEC_VAR_SAVED_ZONE_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_KeyM_START_SEC_VAR_SAVED_ZONE_8)
   #undef RTE_KeyM_START_SEC_VAR_SAVED_ZONE_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_KeyM_START_SEC_VAR_SAVED_ZONE_BOOLEAN)
   #undef RTE_KeyM_START_SEC_VAR_SAVED_ZONE_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_KeyM_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED)
   #undef RTE_KeyM_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_KeyM_START_SEC_VAR_SLOW_CLEARED_16)
   #undef RTE_KeyM_START_SEC_VAR_SLOW_CLEARED_16
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_SLOW_CLEARED_16 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_SLOW_CLEARED_32)
   #undef RTE_KeyM_START_SEC_VAR_SLOW_CLEARED_32
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_SLOW_CLEARED_32 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_SLOW_CLEARED_8)
   #undef RTE_KeyM_START_SEC_VAR_SLOW_CLEARED_8
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_SLOW_CLEARED_8 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_SLOW_CLEARED_BOOLEAN)
   #undef RTE_KeyM_START_SEC_VAR_SLOW_CLEARED_BOOLEAN
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_SLOW_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
   #undef RTE_KeyM_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_SLOW_INIT_16)
   #undef RTE_KeyM_START_SEC_VAR_SLOW_INIT_16
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_SLOW_INIT_16 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_SLOW_INIT_32)
   #undef RTE_KeyM_START_SEC_VAR_SLOW_INIT_32
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_SLOW_INIT_32 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_SLOW_INIT_8)
   #undef RTE_KeyM_START_SEC_VAR_SLOW_INIT_8
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_SLOW_INIT_8 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_SLOW_INIT_BOOLEAN)
   #undef RTE_KeyM_START_SEC_VAR_SLOW_INIT_BOOLEAN
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_SLOW_INIT_BOOLEAN memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_SLOW_INIT_UNSPECIFIED)
   #undef RTE_KeyM_START_SEC_VAR_SLOW_INIT_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_SLOW_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_SLOW_NO_INIT_16)
   #undef RTE_KeyM_START_SEC_VAR_SLOW_NO_INIT_16
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_SLOW_NO_INIT_16 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_SLOW_NO_INIT_32)
   #undef RTE_KeyM_START_SEC_VAR_SLOW_NO_INIT_32
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_SLOW_NO_INIT_32 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_SLOW_NO_INIT_8)
   #undef RTE_KeyM_START_SEC_VAR_SLOW_NO_INIT_8
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_SLOW_NO_INIT_8 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN)
   #undef RTE_KeyM_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED)
   #undef RTE_KeyM_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16)
   #undef RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32)
   #undef RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8)
   #undef RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_INIT_16)
   #undef RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_INIT_16
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_INIT_32)
   #undef RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_INIT_32
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_INIT_8)
   #undef RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_INIT_8
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN)
   #undef RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_STOP_SEC_CALIB_16)
   #undef RTE_KeyM_STOP_SEC_CALIB_16
   #pragma ghs section rodata=default

 #elif defined (RTE_KeyM_STOP_SEC_CALIB_32)
   #undef RTE_KeyM_STOP_SEC_CALIB_32
   #pragma ghs section rodata=default

 #elif defined (RTE_KeyM_STOP_SEC_CALIB_8)
   #undef RTE_KeyM_STOP_SEC_CALIB_8
   #pragma ghs section rodata=default

 #elif defined (RTE_KeyM_STOP_SEC_CALIB_BOOLEAN)
   #undef RTE_KeyM_STOP_SEC_CALIB_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_KeyM_STOP_SEC_CALIB_UNSPECIFIED)
   #undef RTE_KeyM_STOP_SEC_CALIB_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_KeyM_STOP_SEC_CALLOUT_CODE)
   #undef RTE_KeyM_STOP_SEC_CALLOUT_CODE
   #error "RTE does not support RTE_KeyM_STOP_SEC_CALLOUT_CODE memory section"

 #elif defined (RTE_KeyM_STOP_SEC_CARTO_16)
   #undef RTE_KeyM_STOP_SEC_CARTO_16
   #error "RTE does not support RTE_KeyM_STOP_SEC_CARTO_16 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_CARTO_32)
   #undef RTE_KeyM_STOP_SEC_CARTO_32
   #error "RTE does not support RTE_KeyM_STOP_SEC_CARTO_32 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_CARTO_8)
   #undef RTE_KeyM_STOP_SEC_CARTO_8
   #error "RTE does not support RTE_KeyM_STOP_SEC_CARTO_8 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_CARTO_BOOLEAN)
   #undef RTE_KeyM_STOP_SEC_CARTO_BOOLEAN
   #error "RTE does not support RTE_KeyM_STOP_SEC_CARTO_BOOLEAN memory section"

 #elif defined (RTE_KeyM_STOP_SEC_CARTO_UNSPECIFIED)
   #undef RTE_KeyM_STOP_SEC_CARTO_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_STOP_SEC_CARTO_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_STOP_SEC_CODE)
   #undef RTE_KeyM_STOP_SEC_CODE
   #pragma ghs section data=default
   #pragma ghs section bss=default
   #pragma ghs section rodata=default
   #pragma ghs section text=default

 #elif defined (RTE_KeyM_STOP_SEC_CODE_ASIL_D)
   #undef RTE_KeyM_STOP_SEC_CODE_ASIL_D
   #pragma ghs section data=default
   #pragma ghs section bss=default
   #pragma ghs section rodata=default
   #pragma ghs section text=default

 #elif defined (RTE_KeyM_STOP_SEC_CODE_FAST)
   #undef RTE_KeyM_STOP_SEC_CODE_FAST
   #error "RTE does not support RTE_KeyM_STOP_SEC_CODE_FAST memory section"

 #elif defined (RTE_KeyM_STOP_SEC_CODE_SLOW)
   #undef RTE_KeyM_STOP_SEC_CODE_SLOW
   #error "RTE does not support RTE_KeyM_STOP_SEC_CODE_SLOW memory section"

 #elif defined (RTE_KeyM_STOP_SEC_CONFIG_DATA_16)
   #undef RTE_KeyM_STOP_SEC_CONFIG_DATA_16
   #pragma ghs section rodata=default

 #elif defined (RTE_KeyM_STOP_SEC_CONFIG_DATA_32)
   #undef RTE_KeyM_STOP_SEC_CONFIG_DATA_32
   #pragma ghs section rodata=default

 #elif defined (RTE_KeyM_STOP_SEC_CONFIG_DATA_8)
   #undef RTE_KeyM_STOP_SEC_CONFIG_DATA_8
   #pragma ghs section rodata=default

 #elif defined (RTE_KeyM_STOP_SEC_CONFIG_DATA_BOOLEAN)
   #undef RTE_KeyM_STOP_SEC_CONFIG_DATA_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_KeyM_STOP_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef RTE_KeyM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_KeyM_STOP_SEC_CONST_16)
   #undef RTE_KeyM_STOP_SEC_CONST_16
   #pragma ghs section rodata=default

 #elif defined (RTE_KeyM_STOP_SEC_CONST_32)
   #undef RTE_KeyM_STOP_SEC_CONST_32
   #pragma ghs section rodata=default

 #elif defined (RTE_KeyM_STOP_SEC_CONST_8)
   #undef RTE_KeyM_STOP_SEC_CONST_8
   #pragma ghs section rodata=default

 #elif defined (RTE_KeyM_STOP_SEC_CONST_ASIL_D_UNSPECIFIED)
   #undef RTE_KeyM_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_KeyM_STOP_SEC_CONST_BOOLEAN)
   #undef RTE_KeyM_STOP_SEC_CONST_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_KeyM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16)
   #undef RTE_KeyM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16
   #pragma ghs section rodata=default

 #elif defined (RTE_KeyM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32)
   #undef RTE_KeyM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32
   #pragma ghs section rodata=default

 #elif defined (RTE_KeyM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8)
   #undef RTE_KeyM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8
   #pragma ghs section rodata=default

 #elif defined (RTE_KeyM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN)
   #undef RTE_KeyM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_KeyM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED)
   #undef RTE_KeyM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_KeyM_STOP_SEC_CONST_UNSPECIFIED)
   #undef RTE_KeyM_STOP_SEC_CONST_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_KeyM_STOP_SEC_INTERNAL_VAR_CLEARED_16)
   #undef RTE_KeyM_STOP_SEC_INTERNAL_VAR_CLEARED_16
   #pragma ghs section bss=default

 #elif defined (RTE_KeyM_STOP_SEC_INTERNAL_VAR_CLEARED_32)
   #undef RTE_KeyM_STOP_SEC_INTERNAL_VAR_CLEARED_32
   #pragma ghs section bss=default

 #elif defined (RTE_KeyM_STOP_SEC_INTERNAL_VAR_CLEARED_8)
   #undef RTE_KeyM_STOP_SEC_INTERNAL_VAR_CLEARED_8
   #pragma ghs section bss=default

 #elif defined (RTE_KeyM_STOP_SEC_INTERNAL_VAR_CLEARED_BOOLEAN)
   #undef RTE_KeyM_STOP_SEC_INTERNAL_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_KeyM_STOP_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_KeyM_STOP_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_KeyM_STOP_SEC_INTERNAL_VAR_INIT_16)
   #undef RTE_KeyM_STOP_SEC_INTERNAL_VAR_INIT_16
   #error "RTE does not support RTE_KeyM_STOP_SEC_INTERNAL_VAR_INIT_16 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_INTERNAL_VAR_INIT_32)
   #undef RTE_KeyM_STOP_SEC_INTERNAL_VAR_INIT_32
   #error "RTE does not support RTE_KeyM_STOP_SEC_INTERNAL_VAR_INIT_32 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_INTERNAL_VAR_INIT_8)
   #undef RTE_KeyM_STOP_SEC_INTERNAL_VAR_INIT_8
   #error "RTE does not support RTE_KeyM_STOP_SEC_INTERNAL_VAR_INIT_8 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN)
   #undef RTE_KeyM_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN
   #error "RTE does not support RTE_KeyM_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN memory section"

 #elif defined (RTE_KeyM_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
   #undef RTE_KeyM_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_STOP_SEC_INTERNAL_VAR_NO_INIT_16)
   #undef RTE_KeyM_STOP_SEC_INTERNAL_VAR_NO_INIT_16
   #pragma ghs section bss=default

 #elif defined (RTE_KeyM_STOP_SEC_INTERNAL_VAR_NO_INIT_32)
   #undef RTE_KeyM_STOP_SEC_INTERNAL_VAR_NO_INIT_32
   #pragma ghs section bss=default

 #elif defined (RTE_KeyM_STOP_SEC_INTERNAL_VAR_NO_INIT_8)
   #undef RTE_KeyM_STOP_SEC_INTERNAL_VAR_NO_INIT_8
   #pragma ghs section bss=default

 #elif defined (RTE_KeyM_STOP_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN)
   #undef RTE_KeyM_STOP_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_KeyM_STOP_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_KeyM_STOP_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16)
   #undef RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32)
   #undef RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8)
   #undef RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16)
   #undef RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32)
   #undef RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8)
   #undef RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_CLEARED_16)
   #undef RTE_KeyM_STOP_SEC_VAR_CLEARED_16
   #pragma ghs section bss=default

 #elif defined (RTE_KeyM_STOP_SEC_VAR_CLEARED_32)
   #undef RTE_KeyM_STOP_SEC_VAR_CLEARED_32
   #pragma ghs section bss=default

 #elif defined (RTE_KeyM_STOP_SEC_VAR_CLEARED_8)
   #undef RTE_KeyM_STOP_SEC_VAR_CLEARED_8
   #pragma ghs section bss=default

 #elif defined (RTE_KeyM_STOP_SEC_VAR_CLEARED_BOOLEAN)
   #undef RTE_KeyM_STOP_SEC_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_KeyM_STOP_SEC_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_KeyM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_KeyM_STOP_SEC_VAR_FAST_CLEARED_16)
   #undef RTE_KeyM_STOP_SEC_VAR_FAST_CLEARED_16
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_FAST_CLEARED_16 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_FAST_CLEARED_32)
   #undef RTE_KeyM_STOP_SEC_VAR_FAST_CLEARED_32
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_FAST_CLEARED_32 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_FAST_CLEARED_8)
   #undef RTE_KeyM_STOP_SEC_VAR_FAST_CLEARED_8
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_FAST_CLEARED_8 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN)
   #undef RTE_KeyM_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
   #undef RTE_KeyM_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_FAST_INIT_16)
   #undef RTE_KeyM_STOP_SEC_VAR_FAST_INIT_16
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_FAST_INIT_16 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_FAST_INIT_32)
   #undef RTE_KeyM_STOP_SEC_VAR_FAST_INIT_32
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_FAST_INIT_32 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_FAST_INIT_8)
   #undef RTE_KeyM_STOP_SEC_VAR_FAST_INIT_8
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_FAST_INIT_8 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_FAST_INIT_BOOLEAN)
   #undef RTE_KeyM_STOP_SEC_VAR_FAST_INIT_BOOLEAN
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_FAST_INIT_BOOLEAN memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED)
   #undef RTE_KeyM_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_FAST_NO_INIT_16)
   #undef RTE_KeyM_STOP_SEC_VAR_FAST_NO_INIT_16
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_FAST_NO_INIT_16 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_FAST_NO_INIT_32)
   #undef RTE_KeyM_STOP_SEC_VAR_FAST_NO_INIT_32
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_FAST_NO_INIT_32 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_FAST_NO_INIT_8)
   #undef RTE_KeyM_STOP_SEC_VAR_FAST_NO_INIT_8
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_FAST_NO_INIT_8 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN)
   #undef RTE_KeyM_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED)
   #undef RTE_KeyM_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16)
   #undef RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32)
   #undef RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8)
   #undef RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_INIT_16)
   #undef RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_INIT_16
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_INIT_32)
   #undef RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_INIT_32
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_INIT_8)
   #undef RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_INIT_8
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN)
   #undef RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_INIT_16)
   #undef RTE_KeyM_STOP_SEC_VAR_INIT_16
   #pragma ghs section data=default

 #elif defined (RTE_KeyM_STOP_SEC_VAR_INIT_32)
   #undef RTE_KeyM_STOP_SEC_VAR_INIT_32
   #pragma ghs section data=default

 #elif defined (RTE_KeyM_STOP_SEC_VAR_INIT_8)
   #undef RTE_KeyM_STOP_SEC_VAR_INIT_8
   #pragma ghs section data=default

 #elif defined (RTE_KeyM_STOP_SEC_VAR_INIT_BOOLEAN)
   #undef RTE_KeyM_STOP_SEC_VAR_INIT_BOOLEAN
   #pragma ghs section data=default

 #elif defined (RTE_KeyM_STOP_SEC_VAR_INIT_UNSPECIFIED)
   #undef RTE_KeyM_STOP_SEC_VAR_INIT_UNSPECIFIED
   #pragma ghs section data=default

 #elif defined (RTE_KeyM_STOP_SEC_VAR_NO_INIT_16)
   #undef RTE_KeyM_STOP_SEC_VAR_NO_INIT_16
   #pragma ghs section bss=default

 #elif defined (RTE_KeyM_STOP_SEC_VAR_NO_INIT_32)
   #undef RTE_KeyM_STOP_SEC_VAR_NO_INIT_32
   #pragma ghs section bss=default

 #elif defined (RTE_KeyM_STOP_SEC_VAR_NO_INIT_8)
   #undef RTE_KeyM_STOP_SEC_VAR_NO_INIT_8
   #pragma ghs section bss=default

 #elif defined (RTE_KeyM_STOP_SEC_VAR_NO_INIT_BOOLEAN)
   #undef RTE_KeyM_STOP_SEC_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_KeyM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_KeyM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_KeyM_STOP_SEC_VAR_POWER_ON_CLEARED_16)
   #undef RTE_KeyM_STOP_SEC_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_POWER_ON_CLEARED_32)
   #undef RTE_KeyM_STOP_SEC_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_POWER_ON_CLEARED_8)
   #undef RTE_KeyM_STOP_SEC_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_KeyM_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_KeyM_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_POWER_ON_INIT_16)
   #undef RTE_KeyM_STOP_SEC_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_POWER_ON_INIT_32)
   #undef RTE_KeyM_STOP_SEC_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_POWER_ON_INIT_8)
   #undef RTE_KeyM_STOP_SEC_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_KeyM_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_KeyM_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SAVED_ZONE_16)
   #undef RTE_KeyM_STOP_SEC_VAR_SAVED_ZONE_16
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SAVED_ZONE_32)
   #undef RTE_KeyM_STOP_SEC_VAR_SAVED_ZONE_32
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SAVED_ZONE_8)
   #undef RTE_KeyM_STOP_SEC_VAR_SAVED_ZONE_8
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SAVED_ZONE_BOOLEAN)
   #undef RTE_KeyM_STOP_SEC_VAR_SAVED_ZONE_BOOLEAN
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED)
   #undef RTE_KeyM_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SLOW_CLEARED_16)
   #undef RTE_KeyM_STOP_SEC_VAR_SLOW_CLEARED_16
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_SLOW_CLEARED_16 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SLOW_CLEARED_32)
   #undef RTE_KeyM_STOP_SEC_VAR_SLOW_CLEARED_32
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_SLOW_CLEARED_32 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SLOW_CLEARED_8)
   #undef RTE_KeyM_STOP_SEC_VAR_SLOW_CLEARED_8
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_SLOW_CLEARED_8 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN)
   #undef RTE_KeyM_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
   #undef RTE_KeyM_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SLOW_INIT_16)
   #undef RTE_KeyM_STOP_SEC_VAR_SLOW_INIT_16
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_SLOW_INIT_16 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SLOW_INIT_32)
   #undef RTE_KeyM_STOP_SEC_VAR_SLOW_INIT_32
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_SLOW_INIT_32 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SLOW_INIT_8)
   #undef RTE_KeyM_STOP_SEC_VAR_SLOW_INIT_8
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_SLOW_INIT_8 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SLOW_INIT_BOOLEAN)
   #undef RTE_KeyM_STOP_SEC_VAR_SLOW_INIT_BOOLEAN
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_SLOW_INIT_BOOLEAN memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED)
   #undef RTE_KeyM_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SLOW_NO_INIT_16)
   #undef RTE_KeyM_STOP_SEC_VAR_SLOW_NO_INIT_16
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_SLOW_NO_INIT_16 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SLOW_NO_INIT_32)
   #undef RTE_KeyM_STOP_SEC_VAR_SLOW_NO_INIT_32
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_SLOW_NO_INIT_32 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SLOW_NO_INIT_8)
   #undef RTE_KeyM_STOP_SEC_VAR_SLOW_NO_INIT_8
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_SLOW_NO_INIT_8 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN)
   #undef RTE_KeyM_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED)
   #undef RTE_KeyM_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16)
   #undef RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32)
   #undef RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8)
   #undef RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16)
   #undef RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32)
   #undef RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8)
   #undef RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN)
   #undef RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_KeyM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_START_SEC_CALIB_16)
   #undef RTE_Os_Master_START_SEC_CALIB_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_Os_Master_START_SEC_CALIB_32)
   #undef RTE_Os_Master_START_SEC_CALIB_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_Os_Master_START_SEC_CALIB_8)
   #undef RTE_Os_Master_START_SEC_CALIB_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_Os_Master_START_SEC_CALIB_BOOLEAN)
   #undef RTE_Os_Master_START_SEC_CALIB_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_Os_Master_START_SEC_CALIB_UNSPECIFIED)
   #undef RTE_Os_Master_START_SEC_CALIB_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_Os_Master_START_SEC_CALLOUT_CODE)
   #undef RTE_Os_Master_START_SEC_CALLOUT_CODE
   #error "RTE does not support RTE_Os_Master_START_SEC_CALLOUT_CODE memory section"

 #elif defined (RTE_Os_Master_START_SEC_CARTO_16)
   #undef RTE_Os_Master_START_SEC_CARTO_16
   #error "RTE does not support RTE_Os_Master_START_SEC_CARTO_16 memory section"

 #elif defined (RTE_Os_Master_START_SEC_CARTO_32)
   #undef RTE_Os_Master_START_SEC_CARTO_32
   #error "RTE does not support RTE_Os_Master_START_SEC_CARTO_32 memory section"

 #elif defined (RTE_Os_Master_START_SEC_CARTO_8)
   #undef RTE_Os_Master_START_SEC_CARTO_8
   #error "RTE does not support RTE_Os_Master_START_SEC_CARTO_8 memory section"

 #elif defined (RTE_Os_Master_START_SEC_CARTO_BOOLEAN)
   #undef RTE_Os_Master_START_SEC_CARTO_BOOLEAN
   #error "RTE does not support RTE_Os_Master_START_SEC_CARTO_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_START_SEC_CARTO_UNSPECIFIED)
   #undef RTE_Os_Master_START_SEC_CARTO_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_START_SEC_CARTO_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_START_SEC_CODE)
   #undef RTE_Os_Master_START_SEC_CODE
   #pragma ghs section text=".text.DEFAULT_CODE"
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_Os_Master_START_SEC_CODE_FAST)
   #undef RTE_Os_Master_START_SEC_CODE_FAST
   #error "RTE does not support RTE_Os_Master_START_SEC_CODE_FAST memory section"

 #elif defined (RTE_Os_Master_START_SEC_CODE_SLOW)
   #undef RTE_Os_Master_START_SEC_CODE_SLOW
   #error "RTE does not support RTE_Os_Master_START_SEC_CODE_SLOW memory section"

 #elif defined (RTE_Os_Master_START_SEC_CONFIG_DATA_16)
   #undef RTE_Os_Master_START_SEC_CONFIG_DATA_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_Os_Master_START_SEC_CONFIG_DATA_32)
   #undef RTE_Os_Master_START_SEC_CONFIG_DATA_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_Os_Master_START_SEC_CONFIG_DATA_8)
   #undef RTE_Os_Master_START_SEC_CONFIG_DATA_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_Os_Master_START_SEC_CONFIG_DATA_BOOLEAN)
   #undef RTE_Os_Master_START_SEC_CONFIG_DATA_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_Os_Master_START_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef RTE_Os_Master_START_SEC_CONFIG_DATA_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_Os_Master_START_SEC_CONST_16)
   #undef RTE_Os_Master_START_SEC_CONST_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_Os_Master_START_SEC_CONST_32)
   #undef RTE_Os_Master_START_SEC_CONST_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_Os_Master_START_SEC_CONST_8)
   #undef RTE_Os_Master_START_SEC_CONST_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_Os_Master_START_SEC_CONST_ASIL_D_UNSPECIFIED)
   #undef RTE_Os_Master_START_SEC_CONST_ASIL_D_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_Os_Master_START_SEC_CONST_BOOLEAN)
   #undef RTE_Os_Master_START_SEC_CONST_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_Os_Master_START_SEC_CONST_SAVED_RECOVERY_ZONE_16)
   #undef RTE_Os_Master_START_SEC_CONST_SAVED_RECOVERY_ZONE_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_Os_Master_START_SEC_CONST_SAVED_RECOVERY_ZONE_32)
   #undef RTE_Os_Master_START_SEC_CONST_SAVED_RECOVERY_ZONE_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_Os_Master_START_SEC_CONST_SAVED_RECOVERY_ZONE_8)
   #undef RTE_Os_Master_START_SEC_CONST_SAVED_RECOVERY_ZONE_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_Os_Master_START_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN)
   #undef RTE_Os_Master_START_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_Os_Master_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED)
   #undef RTE_Os_Master_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_Os_Master_START_SEC_CONST_UNSPECIFIED)
   #undef RTE_Os_Master_START_SEC_CONST_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_Os_Master_START_SEC_INTERNAL_VAR_CLEARED_16)
   #undef RTE_Os_Master_START_SEC_INTERNAL_VAR_CLEARED_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_Os_Master_START_SEC_INTERNAL_VAR_CLEARED_32)
   #undef RTE_Os_Master_START_SEC_INTERNAL_VAR_CLEARED_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_Os_Master_START_SEC_INTERNAL_VAR_CLEARED_8)
   #undef RTE_Os_Master_START_SEC_INTERNAL_VAR_CLEARED_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_Os_Master_START_SEC_INTERNAL_VAR_CLEARED_BOOLEAN)
   #undef RTE_Os_Master_START_SEC_INTERNAL_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_Os_Master_START_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_Os_Master_START_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_Os_Master_START_SEC_INTERNAL_VAR_INIT_16)
   #undef RTE_Os_Master_START_SEC_INTERNAL_VAR_INIT_16
   #error "RTE does not support RTE_Os_Master_START_SEC_INTERNAL_VAR_INIT_16 memory section"

 #elif defined (RTE_Os_Master_START_SEC_INTERNAL_VAR_INIT_32)
   #undef RTE_Os_Master_START_SEC_INTERNAL_VAR_INIT_32
   #error "RTE does not support RTE_Os_Master_START_SEC_INTERNAL_VAR_INIT_32 memory section"

 #elif defined (RTE_Os_Master_START_SEC_INTERNAL_VAR_INIT_8)
   #undef RTE_Os_Master_START_SEC_INTERNAL_VAR_INIT_8
   #error "RTE does not support RTE_Os_Master_START_SEC_INTERNAL_VAR_INIT_8 memory section"

 #elif defined (RTE_Os_Master_START_SEC_INTERNAL_VAR_INIT_BOOLEAN)
   #undef RTE_Os_Master_START_SEC_INTERNAL_VAR_INIT_BOOLEAN
   #error "RTE does not support RTE_Os_Master_START_SEC_INTERNAL_VAR_INIT_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
   #undef RTE_Os_Master_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_START_SEC_INTERNAL_VAR_NO_INIT_16)
   #undef RTE_Os_Master_START_SEC_INTERNAL_VAR_NO_INIT_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_Os_Master_START_SEC_INTERNAL_VAR_NO_INIT_32)
   #undef RTE_Os_Master_START_SEC_INTERNAL_VAR_NO_INIT_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_Os_Master_START_SEC_INTERNAL_VAR_NO_INIT_8)
   #undef RTE_Os_Master_START_SEC_INTERNAL_VAR_NO_INIT_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_Os_Master_START_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN)
   #undef RTE_Os_Master_START_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_Os_Master_START_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_Os_Master_START_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16)
   #undef RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32)
   #undef RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8)
   #undef RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16)
   #undef RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32)
   #undef RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8)
   #undef RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_CLEARED_16)
   #undef RTE_Os_Master_START_SEC_VAR_CLEARED_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_Os_Master_START_SEC_VAR_CLEARED_32)
   #undef RTE_Os_Master_START_SEC_VAR_CLEARED_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_Os_Master_START_SEC_VAR_CLEARED_8)
   #undef RTE_Os_Master_START_SEC_VAR_CLEARED_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_Os_Master_START_SEC_VAR_CLEARED_BOOLEAN)
   #undef RTE_Os_Master_START_SEC_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_Os_Master_START_SEC_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_Os_Master_START_SEC_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_Os_Master_START_SEC_VAR_FAST_CLEARED_16)
   #undef RTE_Os_Master_START_SEC_VAR_FAST_CLEARED_16
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_FAST_CLEARED_16 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_FAST_CLEARED_32)
   #undef RTE_Os_Master_START_SEC_VAR_FAST_CLEARED_32
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_FAST_CLEARED_32 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_FAST_CLEARED_8)
   #undef RTE_Os_Master_START_SEC_VAR_FAST_CLEARED_8
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_FAST_CLEARED_8 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_FAST_CLEARED_BOOLEAN)
   #undef RTE_Os_Master_START_SEC_VAR_FAST_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_FAST_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
   #undef RTE_Os_Master_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_FAST_INIT_16)
   #undef RTE_Os_Master_START_SEC_VAR_FAST_INIT_16
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_FAST_INIT_16 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_FAST_INIT_32)
   #undef RTE_Os_Master_START_SEC_VAR_FAST_INIT_32
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_FAST_INIT_32 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_FAST_INIT_8)
   #undef RTE_Os_Master_START_SEC_VAR_FAST_INIT_8
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_FAST_INIT_8 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_FAST_INIT_BOOLEAN)
   #undef RTE_Os_Master_START_SEC_VAR_FAST_INIT_BOOLEAN
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_FAST_INIT_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_FAST_INIT_UNSPECIFIED)
   #undef RTE_Os_Master_START_SEC_VAR_FAST_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_FAST_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_FAST_NO_INIT_16)
   #undef RTE_Os_Master_START_SEC_VAR_FAST_NO_INIT_16
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_FAST_NO_INIT_16 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_FAST_NO_INIT_32)
   #undef RTE_Os_Master_START_SEC_VAR_FAST_NO_INIT_32
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_FAST_NO_INIT_32 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_FAST_NO_INIT_8)
   #undef RTE_Os_Master_START_SEC_VAR_FAST_NO_INIT_8
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_FAST_NO_INIT_8 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_FAST_NO_INIT_BOOLEAN)
   #undef RTE_Os_Master_START_SEC_VAR_FAST_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_FAST_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED)
   #undef RTE_Os_Master_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_CLEARED_16)
   #undef RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_CLEARED_32)
   #undef RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_CLEARED_8)
   #undef RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_INIT_16)
   #undef RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_INIT_16
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_INIT_32)
   #undef RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_INIT_32
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_INIT_8)
   #undef RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_INIT_8
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_INIT_16)
   #undef RTE_Os_Master_START_SEC_VAR_INIT_16
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_Os_Master_START_SEC_VAR_INIT_32)
   #undef RTE_Os_Master_START_SEC_VAR_INIT_32
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_Os_Master_START_SEC_VAR_INIT_8)
   #undef RTE_Os_Master_START_SEC_VAR_INIT_8
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_Os_Master_START_SEC_VAR_INIT_BOOLEAN)
   #undef RTE_Os_Master_START_SEC_VAR_INIT_BOOLEAN
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_Os_Master_START_SEC_VAR_INIT_UNSPECIFIED)
   #undef RTE_Os_Master_START_SEC_VAR_INIT_UNSPECIFIED
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_Os_Master_START_SEC_VAR_NO_INIT_16)
   #undef RTE_Os_Master_START_SEC_VAR_NO_INIT_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_Os_Master_START_SEC_VAR_NO_INIT_32)
   #undef RTE_Os_Master_START_SEC_VAR_NO_INIT_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_Os_Master_START_SEC_VAR_NO_INIT_8)
   #undef RTE_Os_Master_START_SEC_VAR_NO_INIT_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_Os_Master_START_SEC_VAR_NO_INIT_BOOLEAN)
   #undef RTE_Os_Master_START_SEC_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_Os_Master_START_SEC_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_Os_Master_START_SEC_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_Os_Master_START_SEC_VAR_POWER_ON_CLEARED_16)
   #undef RTE_Os_Master_START_SEC_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_POWER_ON_CLEARED_32)
   #undef RTE_Os_Master_START_SEC_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_POWER_ON_CLEARED_8)
   #undef RTE_Os_Master_START_SEC_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Os_Master_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Os_Master_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_POWER_ON_INIT_16)
   #undef RTE_Os_Master_START_SEC_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_POWER_ON_INIT_32)
   #undef RTE_Os_Master_START_SEC_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_POWER_ON_INIT_8)
   #undef RTE_Os_Master_START_SEC_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Os_Master_START_SEC_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Os_Master_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SAVED_ZONE_16)
   #undef RTE_Os_Master_START_SEC_VAR_SAVED_ZONE_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SAVED_ZONE_32)
   #undef RTE_Os_Master_START_SEC_VAR_SAVED_ZONE_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SAVED_ZONE_8)
   #undef RTE_Os_Master_START_SEC_VAR_SAVED_ZONE_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SAVED_ZONE_BOOLEAN)
   #undef RTE_Os_Master_START_SEC_VAR_SAVED_ZONE_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED)
   #undef RTE_Os_Master_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SLOW_CLEARED_16)
   #undef RTE_Os_Master_START_SEC_VAR_SLOW_CLEARED_16
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_SLOW_CLEARED_16 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SLOW_CLEARED_32)
   #undef RTE_Os_Master_START_SEC_VAR_SLOW_CLEARED_32
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_SLOW_CLEARED_32 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SLOW_CLEARED_8)
   #undef RTE_Os_Master_START_SEC_VAR_SLOW_CLEARED_8
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_SLOW_CLEARED_8 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SLOW_CLEARED_BOOLEAN)
   #undef RTE_Os_Master_START_SEC_VAR_SLOW_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_SLOW_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
   #undef RTE_Os_Master_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SLOW_INIT_16)
   #undef RTE_Os_Master_START_SEC_VAR_SLOW_INIT_16
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_SLOW_INIT_16 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SLOW_INIT_32)
   #undef RTE_Os_Master_START_SEC_VAR_SLOW_INIT_32
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_SLOW_INIT_32 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SLOW_INIT_8)
   #undef RTE_Os_Master_START_SEC_VAR_SLOW_INIT_8
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_SLOW_INIT_8 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SLOW_INIT_BOOLEAN)
   #undef RTE_Os_Master_START_SEC_VAR_SLOW_INIT_BOOLEAN
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_SLOW_INIT_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SLOW_INIT_UNSPECIFIED)
   #undef RTE_Os_Master_START_SEC_VAR_SLOW_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_SLOW_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SLOW_NO_INIT_16)
   #undef RTE_Os_Master_START_SEC_VAR_SLOW_NO_INIT_16
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_SLOW_NO_INIT_16 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SLOW_NO_INIT_32)
   #undef RTE_Os_Master_START_SEC_VAR_SLOW_NO_INIT_32
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_SLOW_NO_INIT_32 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SLOW_NO_INIT_8)
   #undef RTE_Os_Master_START_SEC_VAR_SLOW_NO_INIT_8
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_SLOW_NO_INIT_8 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN)
   #undef RTE_Os_Master_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED)
   #undef RTE_Os_Master_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16)
   #undef RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32)
   #undef RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8)
   #undef RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_INIT_16)
   #undef RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_INIT_16
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_INIT_32)
   #undef RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_INIT_32
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_INIT_8)
   #undef RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_INIT_8
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_CALIB_16)
   #undef RTE_Os_Master_STOP_SEC_CALIB_16
   #pragma ghs section rodata=default

 #elif defined (RTE_Os_Master_STOP_SEC_CALIB_32)
   #undef RTE_Os_Master_STOP_SEC_CALIB_32
   #pragma ghs section rodata=default

 #elif defined (RTE_Os_Master_STOP_SEC_CALIB_8)
   #undef RTE_Os_Master_STOP_SEC_CALIB_8
   #pragma ghs section rodata=default

 #elif defined (RTE_Os_Master_STOP_SEC_CALIB_BOOLEAN)
   #undef RTE_Os_Master_STOP_SEC_CALIB_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_Os_Master_STOP_SEC_CALIB_UNSPECIFIED)
   #undef RTE_Os_Master_STOP_SEC_CALIB_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_Os_Master_STOP_SEC_CALLOUT_CODE)
   #undef RTE_Os_Master_STOP_SEC_CALLOUT_CODE
   #error "RTE does not support RTE_Os_Master_STOP_SEC_CALLOUT_CODE memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_CARTO_16)
   #undef RTE_Os_Master_STOP_SEC_CARTO_16
   #error "RTE does not support RTE_Os_Master_STOP_SEC_CARTO_16 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_CARTO_32)
   #undef RTE_Os_Master_STOP_SEC_CARTO_32
   #error "RTE does not support RTE_Os_Master_STOP_SEC_CARTO_32 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_CARTO_8)
   #undef RTE_Os_Master_STOP_SEC_CARTO_8
   #error "RTE does not support RTE_Os_Master_STOP_SEC_CARTO_8 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_CARTO_BOOLEAN)
   #undef RTE_Os_Master_STOP_SEC_CARTO_BOOLEAN
   #error "RTE does not support RTE_Os_Master_STOP_SEC_CARTO_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_CARTO_UNSPECIFIED)
   #undef RTE_Os_Master_STOP_SEC_CARTO_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_STOP_SEC_CARTO_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_CODE)
   #undef RTE_Os_Master_STOP_SEC_CODE
   #pragma ghs section data=default
   #pragma ghs section bss=default
   #pragma ghs section rodata=default
   #pragma ghs section text=default

 #elif defined (RTE_Os_Master_STOP_SEC_CODE_FAST)
   #undef RTE_Os_Master_STOP_SEC_CODE_FAST
   #error "RTE does not support RTE_Os_Master_STOP_SEC_CODE_FAST memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_CODE_SLOW)
   #undef RTE_Os_Master_STOP_SEC_CODE_SLOW
   #error "RTE does not support RTE_Os_Master_STOP_SEC_CODE_SLOW memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_CONFIG_DATA_16)
   #undef RTE_Os_Master_STOP_SEC_CONFIG_DATA_16
   #pragma ghs section rodata=default

 #elif defined (RTE_Os_Master_STOP_SEC_CONFIG_DATA_32)
   #undef RTE_Os_Master_STOP_SEC_CONFIG_DATA_32
   #pragma ghs section rodata=default

 #elif defined (RTE_Os_Master_STOP_SEC_CONFIG_DATA_8)
   #undef RTE_Os_Master_STOP_SEC_CONFIG_DATA_8
   #pragma ghs section rodata=default

 #elif defined (RTE_Os_Master_STOP_SEC_CONFIG_DATA_BOOLEAN)
   #undef RTE_Os_Master_STOP_SEC_CONFIG_DATA_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_Os_Master_STOP_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef RTE_Os_Master_STOP_SEC_CONFIG_DATA_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_Os_Master_STOP_SEC_CONST_16)
   #undef RTE_Os_Master_STOP_SEC_CONST_16
   #pragma ghs section rodata=default

 #elif defined (RTE_Os_Master_STOP_SEC_CONST_32)
   #undef RTE_Os_Master_STOP_SEC_CONST_32
   #pragma ghs section rodata=default

 #elif defined (RTE_Os_Master_STOP_SEC_CONST_8)
   #undef RTE_Os_Master_STOP_SEC_CONST_8
   #pragma ghs section rodata=default

 #elif defined (RTE_Os_Master_STOP_SEC_CONST_ASIL_D_UNSPECIFIED)
   #undef RTE_Os_Master_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_Os_Master_STOP_SEC_CONST_BOOLEAN)
   #undef RTE_Os_Master_STOP_SEC_CONST_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_Os_Master_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16)
   #undef RTE_Os_Master_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16
   #pragma ghs section rodata=default

 #elif defined (RTE_Os_Master_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32)
   #undef RTE_Os_Master_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32
   #pragma ghs section rodata=default

 #elif defined (RTE_Os_Master_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8)
   #undef RTE_Os_Master_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8
   #pragma ghs section rodata=default

 #elif defined (RTE_Os_Master_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN)
   #undef RTE_Os_Master_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_Os_Master_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED)
   #undef RTE_Os_Master_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_Os_Master_STOP_SEC_CONST_UNSPECIFIED)
   #undef RTE_Os_Master_STOP_SEC_CONST_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_Os_Master_STOP_SEC_INTERNAL_VAR_CLEARED_16)
   #undef RTE_Os_Master_STOP_SEC_INTERNAL_VAR_CLEARED_16
   #pragma ghs section bss=default

 #elif defined (RTE_Os_Master_STOP_SEC_INTERNAL_VAR_CLEARED_32)
   #undef RTE_Os_Master_STOP_SEC_INTERNAL_VAR_CLEARED_32
   #pragma ghs section bss=default

 #elif defined (RTE_Os_Master_STOP_SEC_INTERNAL_VAR_CLEARED_8)
   #undef RTE_Os_Master_STOP_SEC_INTERNAL_VAR_CLEARED_8
   #pragma ghs section bss=default

 #elif defined (RTE_Os_Master_STOP_SEC_INTERNAL_VAR_CLEARED_BOOLEAN)
   #undef RTE_Os_Master_STOP_SEC_INTERNAL_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_Os_Master_STOP_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_Os_Master_STOP_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_Os_Master_STOP_SEC_INTERNAL_VAR_INIT_16)
   #undef RTE_Os_Master_STOP_SEC_INTERNAL_VAR_INIT_16
   #error "RTE does not support RTE_Os_Master_STOP_SEC_INTERNAL_VAR_INIT_16 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_INTERNAL_VAR_INIT_32)
   #undef RTE_Os_Master_STOP_SEC_INTERNAL_VAR_INIT_32
   #error "RTE does not support RTE_Os_Master_STOP_SEC_INTERNAL_VAR_INIT_32 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_INTERNAL_VAR_INIT_8)
   #undef RTE_Os_Master_STOP_SEC_INTERNAL_VAR_INIT_8
   #error "RTE does not support RTE_Os_Master_STOP_SEC_INTERNAL_VAR_INIT_8 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN)
   #undef RTE_Os_Master_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN
   #error "RTE does not support RTE_Os_Master_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
   #undef RTE_Os_Master_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_INTERNAL_VAR_NO_INIT_16)
   #undef RTE_Os_Master_STOP_SEC_INTERNAL_VAR_NO_INIT_16
   #pragma ghs section bss=default

 #elif defined (RTE_Os_Master_STOP_SEC_INTERNAL_VAR_NO_INIT_32)
   #undef RTE_Os_Master_STOP_SEC_INTERNAL_VAR_NO_INIT_32
   #pragma ghs section bss=default

 #elif defined (RTE_Os_Master_STOP_SEC_INTERNAL_VAR_NO_INIT_8)
   #undef RTE_Os_Master_STOP_SEC_INTERNAL_VAR_NO_INIT_8
   #pragma ghs section bss=default

 #elif defined (RTE_Os_Master_STOP_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN)
   #undef RTE_Os_Master_STOP_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_Os_Master_STOP_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_Os_Master_STOP_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16)
   #undef RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32)
   #undef RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8)
   #undef RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16)
   #undef RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32)
   #undef RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8)
   #undef RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_CLEARED_16)
   #undef RTE_Os_Master_STOP_SEC_VAR_CLEARED_16
   #pragma ghs section bss=default

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_CLEARED_32)
   #undef RTE_Os_Master_STOP_SEC_VAR_CLEARED_32
   #pragma ghs section bss=default

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_CLEARED_8)
   #undef RTE_Os_Master_STOP_SEC_VAR_CLEARED_8
   #pragma ghs section bss=default

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_CLEARED_BOOLEAN)
   #undef RTE_Os_Master_STOP_SEC_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_Os_Master_STOP_SEC_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_FAST_CLEARED_16)
   #undef RTE_Os_Master_STOP_SEC_VAR_FAST_CLEARED_16
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_FAST_CLEARED_16 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_FAST_CLEARED_32)
   #undef RTE_Os_Master_STOP_SEC_VAR_FAST_CLEARED_32
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_FAST_CLEARED_32 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_FAST_CLEARED_8)
   #undef RTE_Os_Master_STOP_SEC_VAR_FAST_CLEARED_8
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_FAST_CLEARED_8 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN)
   #undef RTE_Os_Master_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
   #undef RTE_Os_Master_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_FAST_INIT_16)
   #undef RTE_Os_Master_STOP_SEC_VAR_FAST_INIT_16
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_FAST_INIT_16 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_FAST_INIT_32)
   #undef RTE_Os_Master_STOP_SEC_VAR_FAST_INIT_32
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_FAST_INIT_32 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_FAST_INIT_8)
   #undef RTE_Os_Master_STOP_SEC_VAR_FAST_INIT_8
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_FAST_INIT_8 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_FAST_INIT_BOOLEAN)
   #undef RTE_Os_Master_STOP_SEC_VAR_FAST_INIT_BOOLEAN
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_FAST_INIT_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED)
   #undef RTE_Os_Master_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_FAST_NO_INIT_16)
   #undef RTE_Os_Master_STOP_SEC_VAR_FAST_NO_INIT_16
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_FAST_NO_INIT_16 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_FAST_NO_INIT_32)
   #undef RTE_Os_Master_STOP_SEC_VAR_FAST_NO_INIT_32
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_FAST_NO_INIT_32 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_FAST_NO_INIT_8)
   #undef RTE_Os_Master_STOP_SEC_VAR_FAST_NO_INIT_8
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_FAST_NO_INIT_8 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN)
   #undef RTE_Os_Master_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED)
   #undef RTE_Os_Master_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16)
   #undef RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32)
   #undef RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8)
   #undef RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_INIT_16)
   #undef RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_INIT_16
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_INIT_32)
   #undef RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_INIT_32
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_INIT_8)
   #undef RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_INIT_8
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_INIT_16)
   #undef RTE_Os_Master_STOP_SEC_VAR_INIT_16
   #pragma ghs section data=default

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_INIT_32)
   #undef RTE_Os_Master_STOP_SEC_VAR_INIT_32
   #pragma ghs section data=default

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_INIT_8)
   #undef RTE_Os_Master_STOP_SEC_VAR_INIT_8
   #pragma ghs section data=default

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_INIT_BOOLEAN)
   #undef RTE_Os_Master_STOP_SEC_VAR_INIT_BOOLEAN
   #pragma ghs section data=default

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_INIT_UNSPECIFIED)
   #undef RTE_Os_Master_STOP_SEC_VAR_INIT_UNSPECIFIED
   #pragma ghs section data=default

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_NO_INIT_16)
   #undef RTE_Os_Master_STOP_SEC_VAR_NO_INIT_16
   #pragma ghs section bss=default

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_NO_INIT_32)
   #undef RTE_Os_Master_STOP_SEC_VAR_NO_INIT_32
   #pragma ghs section bss=default

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_NO_INIT_8)
   #undef RTE_Os_Master_STOP_SEC_VAR_NO_INIT_8
   #pragma ghs section bss=default

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_NO_INIT_BOOLEAN)
   #undef RTE_Os_Master_STOP_SEC_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_Os_Master_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_POWER_ON_CLEARED_16)
   #undef RTE_Os_Master_STOP_SEC_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_POWER_ON_CLEARED_32)
   #undef RTE_Os_Master_STOP_SEC_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_POWER_ON_CLEARED_8)
   #undef RTE_Os_Master_STOP_SEC_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Os_Master_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Os_Master_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_POWER_ON_INIT_16)
   #undef RTE_Os_Master_STOP_SEC_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_POWER_ON_INIT_32)
   #undef RTE_Os_Master_STOP_SEC_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_POWER_ON_INIT_8)
   #undef RTE_Os_Master_STOP_SEC_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Os_Master_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Os_Master_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SAVED_ZONE_16)
   #undef RTE_Os_Master_STOP_SEC_VAR_SAVED_ZONE_16
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SAVED_ZONE_32)
   #undef RTE_Os_Master_STOP_SEC_VAR_SAVED_ZONE_32
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SAVED_ZONE_8)
   #undef RTE_Os_Master_STOP_SEC_VAR_SAVED_ZONE_8
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SAVED_ZONE_BOOLEAN)
   #undef RTE_Os_Master_STOP_SEC_VAR_SAVED_ZONE_BOOLEAN
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED)
   #undef RTE_Os_Master_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SLOW_CLEARED_16)
   #undef RTE_Os_Master_STOP_SEC_VAR_SLOW_CLEARED_16
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_SLOW_CLEARED_16 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SLOW_CLEARED_32)
   #undef RTE_Os_Master_STOP_SEC_VAR_SLOW_CLEARED_32
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_SLOW_CLEARED_32 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SLOW_CLEARED_8)
   #undef RTE_Os_Master_STOP_SEC_VAR_SLOW_CLEARED_8
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_SLOW_CLEARED_8 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN)
   #undef RTE_Os_Master_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
   #undef RTE_Os_Master_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SLOW_INIT_16)
   #undef RTE_Os_Master_STOP_SEC_VAR_SLOW_INIT_16
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_SLOW_INIT_16 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SLOW_INIT_32)
   #undef RTE_Os_Master_STOP_SEC_VAR_SLOW_INIT_32
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_SLOW_INIT_32 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SLOW_INIT_8)
   #undef RTE_Os_Master_STOP_SEC_VAR_SLOW_INIT_8
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_SLOW_INIT_8 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SLOW_INIT_BOOLEAN)
   #undef RTE_Os_Master_STOP_SEC_VAR_SLOW_INIT_BOOLEAN
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_SLOW_INIT_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED)
   #undef RTE_Os_Master_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SLOW_NO_INIT_16)
   #undef RTE_Os_Master_STOP_SEC_VAR_SLOW_NO_INIT_16
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_SLOW_NO_INIT_16 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SLOW_NO_INIT_32)
   #undef RTE_Os_Master_STOP_SEC_VAR_SLOW_NO_INIT_32
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_SLOW_NO_INIT_32 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SLOW_NO_INIT_8)
   #undef RTE_Os_Master_STOP_SEC_VAR_SLOW_NO_INIT_8
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_SLOW_NO_INIT_8 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN)
   #undef RTE_Os_Master_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED)
   #undef RTE_Os_Master_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16)
   #undef RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32)
   #undef RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8)
   #undef RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16)
   #undef RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32)
   #undef RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8)
   #undef RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN)
   #undef RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_Os_Master_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_START_SEC_CALIB_16)
   #undef RTE_START_SEC_CALIB_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_START_SEC_CALIB_32)
   #undef RTE_START_SEC_CALIB_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_START_SEC_CALIB_8)
   #undef RTE_START_SEC_CALIB_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_START_SEC_CALIB_BOOLEAN)
   #undef RTE_START_SEC_CALIB_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_START_SEC_CALIB_UNSPECIFIED)
   #undef RTE_START_SEC_CALIB_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_START_SEC_CALLOUT_CODE)
   #undef RTE_START_SEC_CALLOUT_CODE
   #error "RTE does not support RTE_START_SEC_CALLOUT_CODE memory section"

 #elif defined (RTE_START_SEC_CARTO_16)
   #undef RTE_START_SEC_CARTO_16
   #error "RTE does not support RTE_START_SEC_CARTO_16 memory section"

 #elif defined (RTE_START_SEC_CARTO_32)
   #undef RTE_START_SEC_CARTO_32
   #error "RTE does not support RTE_START_SEC_CARTO_32 memory section"

 #elif defined (RTE_START_SEC_CARTO_8)
   #undef RTE_START_SEC_CARTO_8
   #error "RTE does not support RTE_START_SEC_CARTO_8 memory section"

 #elif defined (RTE_START_SEC_CARTO_BOOLEAN)
   #undef RTE_START_SEC_CARTO_BOOLEAN
   #error "RTE does not support RTE_START_SEC_CARTO_BOOLEAN memory section"

 #elif defined (RTE_START_SEC_CARTO_UNSPECIFIED)
   #undef RTE_START_SEC_CARTO_UNSPECIFIED
   #error "RTE does not support RTE_START_SEC_CARTO_UNSPECIFIED memory section"

 #elif defined (RTE_START_SEC_CODE)
   #undef RTE_START_SEC_CODE
   #pragma ghs section text=".text.DEFAULT_CODE"
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_START_SEC_CODE_FAST)
   #undef RTE_START_SEC_CODE_FAST
   #error "RTE does not support RTE_START_SEC_CODE_FAST memory section"

 #elif defined (RTE_START_SEC_CODE_SLOW)
   #undef RTE_START_SEC_CODE_SLOW
   #error "RTE does not support RTE_START_SEC_CODE_SLOW memory section"

 #elif defined (RTE_START_SEC_CONFIG_DATA_16)
   #undef RTE_START_SEC_CONFIG_DATA_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_START_SEC_CONFIG_DATA_32)
   #undef RTE_START_SEC_CONFIG_DATA_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_START_SEC_CONFIG_DATA_8)
   #undef RTE_START_SEC_CONFIG_DATA_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_START_SEC_CONFIG_DATA_BOOLEAN)
   #undef RTE_START_SEC_CONFIG_DATA_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_START_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef RTE_START_SEC_CONFIG_DATA_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_START_SEC_CONST_16)
   #undef RTE_START_SEC_CONST_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_START_SEC_CONST_32)
   #undef RTE_START_SEC_CONST_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_START_SEC_CONST_8)
   #undef RTE_START_SEC_CONST_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_START_SEC_CONST_BOOLEAN)
   #undef RTE_START_SEC_CONST_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_START_SEC_CONST_SAVED_RECOVERY_ZONE_16)
   #undef RTE_START_SEC_CONST_SAVED_RECOVERY_ZONE_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_START_SEC_CONST_SAVED_RECOVERY_ZONE_32)
   #undef RTE_START_SEC_CONST_SAVED_RECOVERY_ZONE_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_START_SEC_CONST_SAVED_RECOVERY_ZONE_8)
   #undef RTE_START_SEC_CONST_SAVED_RECOVERY_ZONE_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_START_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN)
   #undef RTE_START_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED)
   #undef RTE_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_START_SEC_CONST_UNSPECIFIED)
   #undef RTE_START_SEC_CONST_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_START_SEC_INTERNAL_VAR_CLEARED_16)
   #undef RTE_START_SEC_INTERNAL_VAR_CLEARED_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_START_SEC_INTERNAL_VAR_CLEARED_32)
   #undef RTE_START_SEC_INTERNAL_VAR_CLEARED_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_START_SEC_INTERNAL_VAR_CLEARED_8)
   #undef RTE_START_SEC_INTERNAL_VAR_CLEARED_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_START_SEC_INTERNAL_VAR_CLEARED_BOOLEAN)
   #undef RTE_START_SEC_INTERNAL_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_START_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_START_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_START_SEC_INTERNAL_VAR_INIT_16)
   #undef RTE_START_SEC_INTERNAL_VAR_INIT_16
   #error "RTE does not support RTE_START_SEC_INTERNAL_VAR_INIT_16 memory section"

 #elif defined (RTE_START_SEC_INTERNAL_VAR_INIT_32)
   #undef RTE_START_SEC_INTERNAL_VAR_INIT_32
   #error "RTE does not support RTE_START_SEC_INTERNAL_VAR_INIT_32 memory section"

 #elif defined (RTE_START_SEC_INTERNAL_VAR_INIT_8)
   #undef RTE_START_SEC_INTERNAL_VAR_INIT_8
   #error "RTE does not support RTE_START_SEC_INTERNAL_VAR_INIT_8 memory section"

 #elif defined (RTE_START_SEC_INTERNAL_VAR_INIT_BOOLEAN)
   #undef RTE_START_SEC_INTERNAL_VAR_INIT_BOOLEAN
   #error "RTE does not support RTE_START_SEC_INTERNAL_VAR_INIT_BOOLEAN memory section"

 #elif defined (RTE_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
   #undef RTE_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
   #error "RTE does not support RTE_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_START_SEC_INTERNAL_VAR_NO_INIT_16)
   #undef RTE_START_SEC_INTERNAL_VAR_NO_INIT_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_START_SEC_INTERNAL_VAR_NO_INIT_32)
   #undef RTE_START_SEC_INTERNAL_VAR_NO_INIT_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_START_SEC_INTERNAL_VAR_NO_INIT_8)
   #undef RTE_START_SEC_INTERNAL_VAR_NO_INIT_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_START_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN)
   #undef RTE_START_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_START_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_START_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16)
   #undef RTE_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32)
   #undef RTE_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8)
   #undef RTE_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16)
   #undef RTE_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32)
   #undef RTE_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8)
   #undef RTE_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_START_SEC_VAR_CLEARED_16)
   #undef RTE_START_SEC_VAR_CLEARED_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_START_SEC_VAR_CLEARED_32)
   #undef RTE_START_SEC_VAR_CLEARED_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_START_SEC_VAR_CLEARED_8)
   #undef RTE_START_SEC_VAR_CLEARED_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_START_SEC_VAR_CLEARED_BOOLEAN)
   #undef RTE_START_SEC_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_START_SEC_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_START_SEC_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_START_SEC_VAR_FAST_CLEARED_16)
   #undef RTE_START_SEC_VAR_FAST_CLEARED_16
   #error "RTE does not support RTE_START_SEC_VAR_FAST_CLEARED_16 memory section"

 #elif defined (RTE_START_SEC_VAR_FAST_CLEARED_32)
   #undef RTE_START_SEC_VAR_FAST_CLEARED_32
   #error "RTE does not support RTE_START_SEC_VAR_FAST_CLEARED_32 memory section"

 #elif defined (RTE_START_SEC_VAR_FAST_CLEARED_8)
   #undef RTE_START_SEC_VAR_FAST_CLEARED_8
   #error "RTE does not support RTE_START_SEC_VAR_FAST_CLEARED_8 memory section"

 #elif defined (RTE_START_SEC_VAR_FAST_CLEARED_BOOLEAN)
   #undef RTE_START_SEC_VAR_FAST_CLEARED_BOOLEAN
   #error "RTE does not support RTE_START_SEC_VAR_FAST_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
   #undef RTE_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_START_SEC_VAR_FAST_INIT_16)
   #undef RTE_START_SEC_VAR_FAST_INIT_16
   #error "RTE does not support RTE_START_SEC_VAR_FAST_INIT_16 memory section"

 #elif defined (RTE_START_SEC_VAR_FAST_INIT_32)
   #undef RTE_START_SEC_VAR_FAST_INIT_32
   #error "RTE does not support RTE_START_SEC_VAR_FAST_INIT_32 memory section"

 #elif defined (RTE_START_SEC_VAR_FAST_INIT_8)
   #undef RTE_START_SEC_VAR_FAST_INIT_8
   #error "RTE does not support RTE_START_SEC_VAR_FAST_INIT_8 memory section"

 #elif defined (RTE_START_SEC_VAR_FAST_INIT_BOOLEAN)
   #undef RTE_START_SEC_VAR_FAST_INIT_BOOLEAN
   #error "RTE does not support RTE_START_SEC_VAR_FAST_INIT_BOOLEAN memory section"

 #elif defined (RTE_START_SEC_VAR_FAST_INIT_UNSPECIFIED)
   #undef RTE_START_SEC_VAR_FAST_INIT_UNSPECIFIED
   #error "RTE does not support RTE_START_SEC_VAR_FAST_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_START_SEC_VAR_FAST_NO_INIT_16)
   #undef RTE_START_SEC_VAR_FAST_NO_INIT_16
   #error "RTE does not support RTE_START_SEC_VAR_FAST_NO_INIT_16 memory section"

 #elif defined (RTE_START_SEC_VAR_FAST_NO_INIT_32)
   #undef RTE_START_SEC_VAR_FAST_NO_INIT_32
   #error "RTE does not support RTE_START_SEC_VAR_FAST_NO_INIT_32 memory section"

 #elif defined (RTE_START_SEC_VAR_FAST_NO_INIT_8)
   #undef RTE_START_SEC_VAR_FAST_NO_INIT_8
   #error "RTE does not support RTE_START_SEC_VAR_FAST_NO_INIT_8 memory section"

 #elif defined (RTE_START_SEC_VAR_FAST_NO_INIT_BOOLEAN)
   #undef RTE_START_SEC_VAR_FAST_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_START_SEC_VAR_FAST_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED)
   #undef RTE_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_START_SEC_VAR_FAST_POWER_ON_CLEARED_16)
   #undef RTE_START_SEC_VAR_FAST_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_START_SEC_VAR_FAST_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_START_SEC_VAR_FAST_POWER_ON_CLEARED_32)
   #undef RTE_START_SEC_VAR_FAST_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_START_SEC_VAR_FAST_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_START_SEC_VAR_FAST_POWER_ON_CLEARED_8)
   #undef RTE_START_SEC_VAR_FAST_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_START_SEC_VAR_FAST_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_START_SEC_VAR_FAST_POWER_ON_INIT_16)
   #undef RTE_START_SEC_VAR_FAST_POWER_ON_INIT_16
   #error "RTE does not support RTE_START_SEC_VAR_FAST_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_START_SEC_VAR_FAST_POWER_ON_INIT_32)
   #undef RTE_START_SEC_VAR_FAST_POWER_ON_INIT_32
   #error "RTE does not support RTE_START_SEC_VAR_FAST_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_START_SEC_VAR_FAST_POWER_ON_INIT_8)
   #undef RTE_START_SEC_VAR_FAST_POWER_ON_INIT_8
   #error "RTE does not support RTE_START_SEC_VAR_FAST_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN)
   #undef RTE_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_START_SEC_VAR_INIT_16)
   #undef RTE_START_SEC_VAR_INIT_16
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_START_SEC_VAR_INIT_32)
   #undef RTE_START_SEC_VAR_INIT_32
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_START_SEC_VAR_INIT_8)
   #undef RTE_START_SEC_VAR_INIT_8
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_START_SEC_VAR_INIT_BOOLEAN)
   #undef RTE_START_SEC_VAR_INIT_BOOLEAN
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_START_SEC_VAR_INIT_UNSPECIFIED)
   #undef RTE_START_SEC_VAR_INIT_UNSPECIFIED
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_START_SEC_VAR_NO_INIT_16)
   #undef RTE_START_SEC_VAR_NO_INIT_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_START_SEC_VAR_NO_INIT_32)
   #undef RTE_START_SEC_VAR_NO_INIT_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_START_SEC_VAR_NO_INIT_8)
   #undef RTE_START_SEC_VAR_NO_INIT_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_START_SEC_VAR_NO_INIT_BOOLEAN)
   #undef RTE_START_SEC_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_START_SEC_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_START_SEC_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_START_SEC_VAR_POWER_ON_CLEARED_16)
   #undef RTE_START_SEC_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_START_SEC_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_START_SEC_VAR_POWER_ON_CLEARED_32)
   #undef RTE_START_SEC_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_START_SEC_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_START_SEC_VAR_POWER_ON_CLEARED_8)
   #undef RTE_START_SEC_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_START_SEC_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_START_SEC_VAR_POWER_ON_INIT_16)
   #undef RTE_START_SEC_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_START_SEC_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_START_SEC_VAR_POWER_ON_INIT_32)
   #undef RTE_START_SEC_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_START_SEC_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_START_SEC_VAR_POWER_ON_INIT_8)
   #undef RTE_START_SEC_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_START_SEC_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_START_SEC_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_START_SEC_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_START_SEC_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_START_SEC_VAR_SAVED_ZONE_16)
   #undef RTE_START_SEC_VAR_SAVED_ZONE_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_START_SEC_VAR_SAVED_ZONE_32)
   #undef RTE_START_SEC_VAR_SAVED_ZONE_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_START_SEC_VAR_SAVED_ZONE_8)
   #undef RTE_START_SEC_VAR_SAVED_ZONE_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_START_SEC_VAR_SAVED_ZONE_BOOLEAN)
   #undef RTE_START_SEC_VAR_SAVED_ZONE_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED)
   #undef RTE_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_START_SEC_VAR_SLOW_CLEARED_16)
   #undef RTE_START_SEC_VAR_SLOW_CLEARED_16
   #error "RTE does not support RTE_START_SEC_VAR_SLOW_CLEARED_16 memory section"

 #elif defined (RTE_START_SEC_VAR_SLOW_CLEARED_32)
   #undef RTE_START_SEC_VAR_SLOW_CLEARED_32
   #error "RTE does not support RTE_START_SEC_VAR_SLOW_CLEARED_32 memory section"

 #elif defined (RTE_START_SEC_VAR_SLOW_CLEARED_8)
   #undef RTE_START_SEC_VAR_SLOW_CLEARED_8
   #error "RTE does not support RTE_START_SEC_VAR_SLOW_CLEARED_8 memory section"

 #elif defined (RTE_START_SEC_VAR_SLOW_CLEARED_BOOLEAN)
   #undef RTE_START_SEC_VAR_SLOW_CLEARED_BOOLEAN
   #error "RTE does not support RTE_START_SEC_VAR_SLOW_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
   #undef RTE_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_START_SEC_VAR_SLOW_INIT_16)
   #undef RTE_START_SEC_VAR_SLOW_INIT_16
   #error "RTE does not support RTE_START_SEC_VAR_SLOW_INIT_16 memory section"

 #elif defined (RTE_START_SEC_VAR_SLOW_INIT_32)
   #undef RTE_START_SEC_VAR_SLOW_INIT_32
   #error "RTE does not support RTE_START_SEC_VAR_SLOW_INIT_32 memory section"

 #elif defined (RTE_START_SEC_VAR_SLOW_INIT_8)
   #undef RTE_START_SEC_VAR_SLOW_INIT_8
   #error "RTE does not support RTE_START_SEC_VAR_SLOW_INIT_8 memory section"

 #elif defined (RTE_START_SEC_VAR_SLOW_INIT_BOOLEAN)
   #undef RTE_START_SEC_VAR_SLOW_INIT_BOOLEAN
   #error "RTE does not support RTE_START_SEC_VAR_SLOW_INIT_BOOLEAN memory section"

 #elif defined (RTE_START_SEC_VAR_SLOW_INIT_UNSPECIFIED)
   #undef RTE_START_SEC_VAR_SLOW_INIT_UNSPECIFIED
   #error "RTE does not support RTE_START_SEC_VAR_SLOW_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_START_SEC_VAR_SLOW_NO_INIT_16)
   #undef RTE_START_SEC_VAR_SLOW_NO_INIT_16
   #error "RTE does not support RTE_START_SEC_VAR_SLOW_NO_INIT_16 memory section"

 #elif defined (RTE_START_SEC_VAR_SLOW_NO_INIT_32)
   #undef RTE_START_SEC_VAR_SLOW_NO_INIT_32
   #error "RTE does not support RTE_START_SEC_VAR_SLOW_NO_INIT_32 memory section"

 #elif defined (RTE_START_SEC_VAR_SLOW_NO_INIT_8)
   #undef RTE_START_SEC_VAR_SLOW_NO_INIT_8
   #error "RTE does not support RTE_START_SEC_VAR_SLOW_NO_INIT_8 memory section"

 #elif defined (RTE_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN)
   #undef RTE_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED)
   #undef RTE_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16)
   #undef RTE_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32)
   #undef RTE_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8)
   #undef RTE_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_START_SEC_VAR_SLOW_POWER_ON_INIT_16)
   #undef RTE_START_SEC_VAR_SLOW_POWER_ON_INIT_16
   #error "RTE does not support RTE_START_SEC_VAR_SLOW_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_START_SEC_VAR_SLOW_POWER_ON_INIT_32)
   #undef RTE_START_SEC_VAR_SLOW_POWER_ON_INIT_32
   #error "RTE does not support RTE_START_SEC_VAR_SLOW_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_START_SEC_VAR_SLOW_POWER_ON_INIT_8)
   #undef RTE_START_SEC_VAR_SLOW_POWER_ON_INIT_8
   #error "RTE does not support RTE_START_SEC_VAR_SLOW_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN)
   #undef RTE_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_STOP_SEC_CALIB_16)
   #undef RTE_STOP_SEC_CALIB_16
   #pragma ghs section rodata=default

 #elif defined (RTE_STOP_SEC_CALIB_32)
   #undef RTE_STOP_SEC_CALIB_32
   #pragma ghs section rodata=default

 #elif defined (RTE_STOP_SEC_CALIB_8)
   #undef RTE_STOP_SEC_CALIB_8
   #pragma ghs section rodata=default

 #elif defined (RTE_STOP_SEC_CALIB_BOOLEAN)
   #undef RTE_STOP_SEC_CALIB_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_STOP_SEC_CALIB_UNSPECIFIED)
   #undef RTE_STOP_SEC_CALIB_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_STOP_SEC_CALLOUT_CODE)
   #undef RTE_STOP_SEC_CALLOUT_CODE
   #error "RTE does not support RTE_STOP_SEC_CALLOUT_CODE memory section"

 #elif defined (RTE_STOP_SEC_CARTO_16)
   #undef RTE_STOP_SEC_CARTO_16
   #error "RTE does not support RTE_STOP_SEC_CARTO_16 memory section"

 #elif defined (RTE_STOP_SEC_CARTO_32)
   #undef RTE_STOP_SEC_CARTO_32
   #error "RTE does not support RTE_STOP_SEC_CARTO_32 memory section"

 #elif defined (RTE_STOP_SEC_CARTO_8)
   #undef RTE_STOP_SEC_CARTO_8
   #error "RTE does not support RTE_STOP_SEC_CARTO_8 memory section"

 #elif defined (RTE_STOP_SEC_CARTO_BOOLEAN)
   #undef RTE_STOP_SEC_CARTO_BOOLEAN
   #error "RTE does not support RTE_STOP_SEC_CARTO_BOOLEAN memory section"

 #elif defined (RTE_STOP_SEC_CARTO_UNSPECIFIED)
   #undef RTE_STOP_SEC_CARTO_UNSPECIFIED
   #error "RTE does not support RTE_STOP_SEC_CARTO_UNSPECIFIED memory section"

 #elif defined (RTE_STOP_SEC_CODE)
   #undef RTE_STOP_SEC_CODE
   #pragma ghs section data=default
   #pragma ghs section bss=default
   #pragma ghs section rodata=default
   #pragma ghs section text=default

 #elif defined (RTE_STOP_SEC_CODE_FAST)
   #undef RTE_STOP_SEC_CODE_FAST
   #error "RTE does not support RTE_STOP_SEC_CODE_FAST memory section"

 #elif defined (RTE_STOP_SEC_CODE_SLOW)
   #undef RTE_STOP_SEC_CODE_SLOW
   #error "RTE does not support RTE_STOP_SEC_CODE_SLOW memory section"

 #elif defined (RTE_STOP_SEC_CONFIG_DATA_16)
   #undef RTE_STOP_SEC_CONFIG_DATA_16
   #pragma ghs section rodata=default

 #elif defined (RTE_STOP_SEC_CONFIG_DATA_32)
   #undef RTE_STOP_SEC_CONFIG_DATA_32
   #pragma ghs section rodata=default

 #elif defined (RTE_STOP_SEC_CONFIG_DATA_8)
   #undef RTE_STOP_SEC_CONFIG_DATA_8
   #pragma ghs section rodata=default

 #elif defined (RTE_STOP_SEC_CONFIG_DATA_BOOLEAN)
   #undef RTE_STOP_SEC_CONFIG_DATA_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_STOP_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef RTE_STOP_SEC_CONFIG_DATA_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_STOP_SEC_CONST_16)
   #undef RTE_STOP_SEC_CONST_16
   #pragma ghs section rodata=default

 #elif defined (RTE_STOP_SEC_CONST_32)
   #undef RTE_STOP_SEC_CONST_32
   #pragma ghs section rodata=default

 #elif defined (RTE_STOP_SEC_CONST_8)
   #undef RTE_STOP_SEC_CONST_8
   #pragma ghs section rodata=default

 #elif defined (RTE_STOP_SEC_CONST_BOOLEAN)
   #undef RTE_STOP_SEC_CONST_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16)
   #undef RTE_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16
   #pragma ghs section rodata=default

 #elif defined (RTE_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32)
   #undef RTE_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32
   #pragma ghs section rodata=default

 #elif defined (RTE_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8)
   #undef RTE_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8
   #pragma ghs section rodata=default

 #elif defined (RTE_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN)
   #undef RTE_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED)
   #undef RTE_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_STOP_SEC_CONST_UNSPECIFIED)
   #undef RTE_STOP_SEC_CONST_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_STOP_SEC_INTERNAL_VAR_CLEARED_16)
   #undef RTE_STOP_SEC_INTERNAL_VAR_CLEARED_16
   #pragma ghs section bss=default

 #elif defined (RTE_STOP_SEC_INTERNAL_VAR_CLEARED_32)
   #undef RTE_STOP_SEC_INTERNAL_VAR_CLEARED_32
   #pragma ghs section bss=default

 #elif defined (RTE_STOP_SEC_INTERNAL_VAR_CLEARED_8)
   #undef RTE_STOP_SEC_INTERNAL_VAR_CLEARED_8
   #pragma ghs section bss=default

 #elif defined (RTE_STOP_SEC_INTERNAL_VAR_CLEARED_BOOLEAN)
   #undef RTE_STOP_SEC_INTERNAL_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_STOP_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_STOP_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_STOP_SEC_INTERNAL_VAR_INIT_16)
   #undef RTE_STOP_SEC_INTERNAL_VAR_INIT_16
   #error "RTE does not support RTE_STOP_SEC_INTERNAL_VAR_INIT_16 memory section"

 #elif defined (RTE_STOP_SEC_INTERNAL_VAR_INIT_32)
   #undef RTE_STOP_SEC_INTERNAL_VAR_INIT_32
   #error "RTE does not support RTE_STOP_SEC_INTERNAL_VAR_INIT_32 memory section"

 #elif defined (RTE_STOP_SEC_INTERNAL_VAR_INIT_8)
   #undef RTE_STOP_SEC_INTERNAL_VAR_INIT_8
   #error "RTE does not support RTE_STOP_SEC_INTERNAL_VAR_INIT_8 memory section"

 #elif defined (RTE_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN)
   #undef RTE_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN
   #error "RTE does not support RTE_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN memory section"

 #elif defined (RTE_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
   #undef RTE_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
   #error "RTE does not support RTE_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_STOP_SEC_INTERNAL_VAR_NO_INIT_16)
   #undef RTE_STOP_SEC_INTERNAL_VAR_NO_INIT_16
   #pragma ghs section bss=default

 #elif defined (RTE_STOP_SEC_INTERNAL_VAR_NO_INIT_32)
   #undef RTE_STOP_SEC_INTERNAL_VAR_NO_INIT_32
   #pragma ghs section bss=default

 #elif defined (RTE_STOP_SEC_INTERNAL_VAR_NO_INIT_8)
   #undef RTE_STOP_SEC_INTERNAL_VAR_NO_INIT_8
   #pragma ghs section bss=default

 #elif defined (RTE_STOP_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN)
   #undef RTE_STOP_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_STOP_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_STOP_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16)
   #undef RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32)
   #undef RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8)
   #undef RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16)
   #undef RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32)
   #undef RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8)
   #undef RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_STOP_SEC_VAR_CLEARED_16)
   #undef RTE_STOP_SEC_VAR_CLEARED_16
   #pragma ghs section bss=default

 #elif defined (RTE_STOP_SEC_VAR_CLEARED_32)
   #undef RTE_STOP_SEC_VAR_CLEARED_32
   #pragma ghs section bss=default

 #elif defined (RTE_STOP_SEC_VAR_CLEARED_8)
   #undef RTE_STOP_SEC_VAR_CLEARED_8
   #pragma ghs section bss=default

 #elif defined (RTE_STOP_SEC_VAR_CLEARED_BOOLEAN)
   #undef RTE_STOP_SEC_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_STOP_SEC_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_STOP_SEC_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_STOP_SEC_VAR_FAST_CLEARED_16)
   #undef RTE_STOP_SEC_VAR_FAST_CLEARED_16
   #error "RTE does not support RTE_STOP_SEC_VAR_FAST_CLEARED_16 memory section"

 #elif defined (RTE_STOP_SEC_VAR_FAST_CLEARED_32)
   #undef RTE_STOP_SEC_VAR_FAST_CLEARED_32
   #error "RTE does not support RTE_STOP_SEC_VAR_FAST_CLEARED_32 memory section"

 #elif defined (RTE_STOP_SEC_VAR_FAST_CLEARED_8)
   #undef RTE_STOP_SEC_VAR_FAST_CLEARED_8
   #error "RTE does not support RTE_STOP_SEC_VAR_FAST_CLEARED_8 memory section"

 #elif defined (RTE_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN)
   #undef RTE_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN
   #error "RTE does not support RTE_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
   #undef RTE_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_STOP_SEC_VAR_FAST_INIT_16)
   #undef RTE_STOP_SEC_VAR_FAST_INIT_16
   #error "RTE does not support RTE_STOP_SEC_VAR_FAST_INIT_16 memory section"

 #elif defined (RTE_STOP_SEC_VAR_FAST_INIT_32)
   #undef RTE_STOP_SEC_VAR_FAST_INIT_32
   #error "RTE does not support RTE_STOP_SEC_VAR_FAST_INIT_32 memory section"

 #elif defined (RTE_STOP_SEC_VAR_FAST_INIT_8)
   #undef RTE_STOP_SEC_VAR_FAST_INIT_8
   #error "RTE does not support RTE_STOP_SEC_VAR_FAST_INIT_8 memory section"

 #elif defined (RTE_STOP_SEC_VAR_FAST_INIT_BOOLEAN)
   #undef RTE_STOP_SEC_VAR_FAST_INIT_BOOLEAN
   #error "RTE does not support RTE_STOP_SEC_VAR_FAST_INIT_BOOLEAN memory section"

 #elif defined (RTE_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED)
   #undef RTE_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED
   #error "RTE does not support RTE_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_STOP_SEC_VAR_FAST_NO_INIT_16)
   #undef RTE_STOP_SEC_VAR_FAST_NO_INIT_16
   #error "RTE does not support RTE_STOP_SEC_VAR_FAST_NO_INIT_16 memory section"

 #elif defined (RTE_STOP_SEC_VAR_FAST_NO_INIT_32)
   #undef RTE_STOP_SEC_VAR_FAST_NO_INIT_32
   #error "RTE does not support RTE_STOP_SEC_VAR_FAST_NO_INIT_32 memory section"

 #elif defined (RTE_STOP_SEC_VAR_FAST_NO_INIT_8)
   #undef RTE_STOP_SEC_VAR_FAST_NO_INIT_8
   #error "RTE does not support RTE_STOP_SEC_VAR_FAST_NO_INIT_8 memory section"

 #elif defined (RTE_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN)
   #undef RTE_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED)
   #undef RTE_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16)
   #undef RTE_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32)
   #undef RTE_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8)
   #undef RTE_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_STOP_SEC_VAR_FAST_POWER_ON_INIT_16)
   #undef RTE_STOP_SEC_VAR_FAST_POWER_ON_INIT_16
   #error "RTE does not support RTE_STOP_SEC_VAR_FAST_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_STOP_SEC_VAR_FAST_POWER_ON_INIT_32)
   #undef RTE_STOP_SEC_VAR_FAST_POWER_ON_INIT_32
   #error "RTE does not support RTE_STOP_SEC_VAR_FAST_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_STOP_SEC_VAR_FAST_POWER_ON_INIT_8)
   #undef RTE_STOP_SEC_VAR_FAST_POWER_ON_INIT_8
   #error "RTE does not support RTE_STOP_SEC_VAR_FAST_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN)
   #undef RTE_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_STOP_SEC_VAR_INIT_16)
   #undef RTE_STOP_SEC_VAR_INIT_16
   #pragma ghs section data=default

 #elif defined (RTE_STOP_SEC_VAR_INIT_32)
   #undef RTE_STOP_SEC_VAR_INIT_32
   #pragma ghs section data=default

 #elif defined (RTE_STOP_SEC_VAR_INIT_8)
   #undef RTE_STOP_SEC_VAR_INIT_8
   #pragma ghs section data=default

 #elif defined (RTE_STOP_SEC_VAR_INIT_BOOLEAN)
   #undef RTE_STOP_SEC_VAR_INIT_BOOLEAN
   #pragma ghs section data=default

 #elif defined (RTE_STOP_SEC_VAR_INIT_UNSPECIFIED)
   #undef RTE_STOP_SEC_VAR_INIT_UNSPECIFIED
   #pragma ghs section data=default

 #elif defined (RTE_STOP_SEC_VAR_NO_INIT_16)
   #undef RTE_STOP_SEC_VAR_NO_INIT_16
   #pragma ghs section bss=default

 #elif defined (RTE_STOP_SEC_VAR_NO_INIT_32)
   #undef RTE_STOP_SEC_VAR_NO_INIT_32
   #pragma ghs section bss=default

 #elif defined (RTE_STOP_SEC_VAR_NO_INIT_8)
   #undef RTE_STOP_SEC_VAR_NO_INIT_8
   #pragma ghs section bss=default

 #elif defined (RTE_STOP_SEC_VAR_NO_INIT_BOOLEAN)
   #undef RTE_STOP_SEC_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_STOP_SEC_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_STOP_SEC_VAR_POWER_ON_CLEARED_16)
   #undef RTE_STOP_SEC_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_STOP_SEC_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_STOP_SEC_VAR_POWER_ON_CLEARED_32)
   #undef RTE_STOP_SEC_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_STOP_SEC_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_STOP_SEC_VAR_POWER_ON_CLEARED_8)
   #undef RTE_STOP_SEC_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_STOP_SEC_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_STOP_SEC_VAR_POWER_ON_INIT_16)
   #undef RTE_STOP_SEC_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_STOP_SEC_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_STOP_SEC_VAR_POWER_ON_INIT_32)
   #undef RTE_STOP_SEC_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_STOP_SEC_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_STOP_SEC_VAR_POWER_ON_INIT_8)
   #undef RTE_STOP_SEC_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_STOP_SEC_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_STOP_SEC_VAR_SAVED_ZONE_16)
   #undef RTE_STOP_SEC_VAR_SAVED_ZONE_16
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_STOP_SEC_VAR_SAVED_ZONE_32)
   #undef RTE_STOP_SEC_VAR_SAVED_ZONE_32
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_STOP_SEC_VAR_SAVED_ZONE_8)
   #undef RTE_STOP_SEC_VAR_SAVED_ZONE_8
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_STOP_SEC_VAR_SAVED_ZONE_BOOLEAN)
   #undef RTE_STOP_SEC_VAR_SAVED_ZONE_BOOLEAN
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED)
   #undef RTE_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_STOP_SEC_VAR_SLOW_CLEARED_16)
   #undef RTE_STOP_SEC_VAR_SLOW_CLEARED_16
   #error "RTE does not support RTE_STOP_SEC_VAR_SLOW_CLEARED_16 memory section"

 #elif defined (RTE_STOP_SEC_VAR_SLOW_CLEARED_32)
   #undef RTE_STOP_SEC_VAR_SLOW_CLEARED_32
   #error "RTE does not support RTE_STOP_SEC_VAR_SLOW_CLEARED_32 memory section"

 #elif defined (RTE_STOP_SEC_VAR_SLOW_CLEARED_8)
   #undef RTE_STOP_SEC_VAR_SLOW_CLEARED_8
   #error "RTE does not support RTE_STOP_SEC_VAR_SLOW_CLEARED_8 memory section"

 #elif defined (RTE_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN)
   #undef RTE_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN
   #error "RTE does not support RTE_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
   #undef RTE_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_STOP_SEC_VAR_SLOW_INIT_16)
   #undef RTE_STOP_SEC_VAR_SLOW_INIT_16
   #error "RTE does not support RTE_STOP_SEC_VAR_SLOW_INIT_16 memory section"

 #elif defined (RTE_STOP_SEC_VAR_SLOW_INIT_32)
   #undef RTE_STOP_SEC_VAR_SLOW_INIT_32
   #error "RTE does not support RTE_STOP_SEC_VAR_SLOW_INIT_32 memory section"

 #elif defined (RTE_STOP_SEC_VAR_SLOW_INIT_8)
   #undef RTE_STOP_SEC_VAR_SLOW_INIT_8
   #error "RTE does not support RTE_STOP_SEC_VAR_SLOW_INIT_8 memory section"

 #elif defined (RTE_STOP_SEC_VAR_SLOW_INIT_BOOLEAN)
   #undef RTE_STOP_SEC_VAR_SLOW_INIT_BOOLEAN
   #error "RTE does not support RTE_STOP_SEC_VAR_SLOW_INIT_BOOLEAN memory section"

 #elif defined (RTE_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED)
   #undef RTE_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED
   #error "RTE does not support RTE_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_STOP_SEC_VAR_SLOW_NO_INIT_16)
   #undef RTE_STOP_SEC_VAR_SLOW_NO_INIT_16
   #error "RTE does not support RTE_STOP_SEC_VAR_SLOW_NO_INIT_16 memory section"

 #elif defined (RTE_STOP_SEC_VAR_SLOW_NO_INIT_32)
   #undef RTE_STOP_SEC_VAR_SLOW_NO_INIT_32
   #error "RTE does not support RTE_STOP_SEC_VAR_SLOW_NO_INIT_32 memory section"

 #elif defined (RTE_STOP_SEC_VAR_SLOW_NO_INIT_8)
   #undef RTE_STOP_SEC_VAR_SLOW_NO_INIT_8
   #error "RTE does not support RTE_STOP_SEC_VAR_SLOW_NO_INIT_8 memory section"

 #elif defined (RTE_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN)
   #undef RTE_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED)
   #undef RTE_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16)
   #undef RTE_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32)
   #undef RTE_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8)
   #undef RTE_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16)
   #undef RTE_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16
   #error "RTE does not support RTE_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32)
   #undef RTE_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32
   #error "RTE does not support RTE_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8)
   #undef RTE_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8
   #error "RTE does not support RTE_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN)
   #undef RTE_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_CALIB_16)
   #undef RTE_SWC_AppMode_START_SEC_CALIB_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_SWC_AppMode_START_SEC_CALIB_32)
   #undef RTE_SWC_AppMode_START_SEC_CALIB_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_SWC_AppMode_START_SEC_CALIB_8)
   #undef RTE_SWC_AppMode_START_SEC_CALIB_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_SWC_AppMode_START_SEC_CALIB_BOOLEAN)
   #undef RTE_SWC_AppMode_START_SEC_CALIB_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_SWC_AppMode_START_SEC_CALIB_UNSPECIFIED)
   #undef RTE_SWC_AppMode_START_SEC_CALIB_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_SWC_AppMode_START_SEC_CALLOUT_CODE)
   #undef RTE_SWC_AppMode_START_SEC_CALLOUT_CODE
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_CALLOUT_CODE memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_CARTO_16)
   #undef RTE_SWC_AppMode_START_SEC_CARTO_16
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_CARTO_16 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_CARTO_32)
   #undef RTE_SWC_AppMode_START_SEC_CARTO_32
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_CARTO_32 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_CARTO_8)
   #undef RTE_SWC_AppMode_START_SEC_CARTO_8
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_CARTO_8 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_CARTO_BOOLEAN)
   #undef RTE_SWC_AppMode_START_SEC_CARTO_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_CARTO_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_CARTO_UNSPECIFIED)
   #undef RTE_SWC_AppMode_START_SEC_CARTO_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_CARTO_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_CODE)
   #undef RTE_SWC_AppMode_START_SEC_CODE
   #pragma ghs section text=".text.DEFAULT_CODE"
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_SWC_AppMode_START_SEC_CODE_ASIL_D)
   #undef RTE_SWC_AppMode_START_SEC_CODE_ASIL_D
   #pragma ghs section text=".text.DEFAULT_CODE"
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_SWC_AppMode_START_SEC_CODE_FAST)
   #undef RTE_SWC_AppMode_START_SEC_CODE_FAST
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_CODE_FAST memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_CODE_SLOW)
   #undef RTE_SWC_AppMode_START_SEC_CODE_SLOW
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_CODE_SLOW memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_CONFIG_DATA_16)
   #undef RTE_SWC_AppMode_START_SEC_CONFIG_DATA_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_SWC_AppMode_START_SEC_CONFIG_DATA_32)
   #undef RTE_SWC_AppMode_START_SEC_CONFIG_DATA_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_SWC_AppMode_START_SEC_CONFIG_DATA_8)
   #undef RTE_SWC_AppMode_START_SEC_CONFIG_DATA_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_SWC_AppMode_START_SEC_CONFIG_DATA_BOOLEAN)
   #undef RTE_SWC_AppMode_START_SEC_CONFIG_DATA_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_SWC_AppMode_START_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef RTE_SWC_AppMode_START_SEC_CONFIG_DATA_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_SWC_AppMode_START_SEC_CONST_16)
   #undef RTE_SWC_AppMode_START_SEC_CONST_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_SWC_AppMode_START_SEC_CONST_32)
   #undef RTE_SWC_AppMode_START_SEC_CONST_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_SWC_AppMode_START_SEC_CONST_8)
   #undef RTE_SWC_AppMode_START_SEC_CONST_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_SWC_AppMode_START_SEC_CONST_ASIL_D_UNSPECIFIED)
   #undef RTE_SWC_AppMode_START_SEC_CONST_ASIL_D_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_SWC_AppMode_START_SEC_CONST_BOOLEAN)
   #undef RTE_SWC_AppMode_START_SEC_CONST_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_SWC_AppMode_START_SEC_CONST_SAVED_RECOVERY_ZONE_16)
   #undef RTE_SWC_AppMode_START_SEC_CONST_SAVED_RECOVERY_ZONE_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_SWC_AppMode_START_SEC_CONST_SAVED_RECOVERY_ZONE_32)
   #undef RTE_SWC_AppMode_START_SEC_CONST_SAVED_RECOVERY_ZONE_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_SWC_AppMode_START_SEC_CONST_SAVED_RECOVERY_ZONE_8)
   #undef RTE_SWC_AppMode_START_SEC_CONST_SAVED_RECOVERY_ZONE_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_SWC_AppMode_START_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN)
   #undef RTE_SWC_AppMode_START_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_SWC_AppMode_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED)
   #undef RTE_SWC_AppMode_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_SWC_AppMode_START_SEC_CONST_UNSPECIFIED)
   #undef RTE_SWC_AppMode_START_SEC_CONST_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_CLEARED_16)
   #undef RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_CLEARED_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_CLEARED_32)
   #undef RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_CLEARED_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_CLEARED_8)
   #undef RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_CLEARED_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_CLEARED_BOOLEAN)
   #undef RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_INIT_16)
   #undef RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_INIT_16
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_INIT_16 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_INIT_32)
   #undef RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_INIT_32
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_INIT_32 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_INIT_8)
   #undef RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_INIT_8
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_INIT_8 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_INIT_BOOLEAN)
   #undef RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
   #undef RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_NO_INIT_16)
   #undef RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_NO_INIT_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_NO_INIT_32)
   #undef RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_NO_INIT_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_NO_INIT_8)
   #undef RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_NO_INIT_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN)
   #undef RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16)
   #undef RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32)
   #undef RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8)
   #undef RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16)
   #undef RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32)
   #undef RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8)
   #undef RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_CLEARED_16)
   #undef RTE_SWC_AppMode_START_SEC_VAR_CLEARED_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_CLEARED_32)
   #undef RTE_SWC_AppMode_START_SEC_VAR_CLEARED_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_CLEARED_8)
   #undef RTE_SWC_AppMode_START_SEC_VAR_CLEARED_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED)
   #undef RTE_SWC_AppMode_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_CLEARED_BOOLEAN)
   #undef RTE_SWC_AppMode_START_SEC_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_AppMode_START_SEC_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_FAST_CLEARED_16)
   #undef RTE_SWC_AppMode_START_SEC_VAR_FAST_CLEARED_16
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_FAST_CLEARED_16 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_FAST_CLEARED_32)
   #undef RTE_SWC_AppMode_START_SEC_VAR_FAST_CLEARED_32
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_FAST_CLEARED_32 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_FAST_CLEARED_8)
   #undef RTE_SWC_AppMode_START_SEC_VAR_FAST_CLEARED_8
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_FAST_CLEARED_8 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_FAST_CLEARED_BOOLEAN)
   #undef RTE_SWC_AppMode_START_SEC_VAR_FAST_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_FAST_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_AppMode_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_FAST_INIT_16)
   #undef RTE_SWC_AppMode_START_SEC_VAR_FAST_INIT_16
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_FAST_INIT_16 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_FAST_INIT_32)
   #undef RTE_SWC_AppMode_START_SEC_VAR_FAST_INIT_32
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_FAST_INIT_32 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_FAST_INIT_8)
   #undef RTE_SWC_AppMode_START_SEC_VAR_FAST_INIT_8
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_FAST_INIT_8 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_FAST_INIT_BOOLEAN)
   #undef RTE_SWC_AppMode_START_SEC_VAR_FAST_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_FAST_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_FAST_INIT_UNSPECIFIED)
   #undef RTE_SWC_AppMode_START_SEC_VAR_FAST_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_FAST_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_FAST_NO_INIT_16)
   #undef RTE_SWC_AppMode_START_SEC_VAR_FAST_NO_INIT_16
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_FAST_NO_INIT_16 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_FAST_NO_INIT_32)
   #undef RTE_SWC_AppMode_START_SEC_VAR_FAST_NO_INIT_32
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_FAST_NO_INIT_32 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_FAST_NO_INIT_8)
   #undef RTE_SWC_AppMode_START_SEC_VAR_FAST_NO_INIT_8
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_FAST_NO_INIT_8 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_FAST_NO_INIT_BOOLEAN)
   #undef RTE_SWC_AppMode_START_SEC_VAR_FAST_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_FAST_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED)
   #undef RTE_SWC_AppMode_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_CLEARED_16)
   #undef RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_CLEARED_32)
   #undef RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_CLEARED_8)
   #undef RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_INIT_16)
   #undef RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_INIT_16
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_INIT_32)
   #undef RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_INIT_32
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_INIT_8)
   #undef RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_INIT_8
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN)
   #undef RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_INIT_16)
   #undef RTE_SWC_AppMode_START_SEC_VAR_INIT_16
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_INIT_32)
   #undef RTE_SWC_AppMode_START_SEC_VAR_INIT_32
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_INIT_8)
   #undef RTE_SWC_AppMode_START_SEC_VAR_INIT_8
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_INIT_ASIL_D_8)
   #undef RTE_SWC_AppMode_START_SEC_VAR_INIT_ASIL_D_8
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_INIT_BOOLEAN)
   #undef RTE_SWC_AppMode_START_SEC_VAR_INIT_BOOLEAN
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_INIT_UNSPECIFIED)
   #undef RTE_SWC_AppMode_START_SEC_VAR_INIT_UNSPECIFIED
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_NO_INIT_16)
   #undef RTE_SWC_AppMode_START_SEC_VAR_NO_INIT_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_NO_INIT_32)
   #undef RTE_SWC_AppMode_START_SEC_VAR_NO_INIT_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_NO_INIT_8)
   #undef RTE_SWC_AppMode_START_SEC_VAR_NO_INIT_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_NO_INIT_BOOLEAN)
   #undef RTE_SWC_AppMode_START_SEC_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_SWC_AppMode_START_SEC_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_CLEARED_16)
   #undef RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_CLEARED_32)
   #undef RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_CLEARED_8)
   #undef RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_INIT_16)
   #undef RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_INIT_32)
   #undef RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_INIT_8)
   #undef RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SAVED_ZONE_16)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SAVED_ZONE_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SAVED_ZONE_32)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SAVED_ZONE_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SAVED_ZONE_8)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SAVED_ZONE_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SAVED_ZONE_BOOLEAN)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SAVED_ZONE_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SLOW_CLEARED_16)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SLOW_CLEARED_16
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_SLOW_CLEARED_16 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SLOW_CLEARED_32)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SLOW_CLEARED_32
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_SLOW_CLEARED_32 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SLOW_CLEARED_8)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SLOW_CLEARED_8
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_SLOW_CLEARED_8 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SLOW_CLEARED_BOOLEAN)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SLOW_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_SLOW_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SLOW_INIT_16)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SLOW_INIT_16
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_SLOW_INIT_16 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SLOW_INIT_32)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SLOW_INIT_32
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_SLOW_INIT_32 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SLOW_INIT_8)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SLOW_INIT_8
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_SLOW_INIT_8 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SLOW_INIT_BOOLEAN)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SLOW_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_SLOW_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SLOW_INIT_UNSPECIFIED)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SLOW_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_SLOW_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SLOW_NO_INIT_16)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SLOW_NO_INIT_16
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_SLOW_NO_INIT_16 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SLOW_NO_INIT_32)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SLOW_NO_INIT_32
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_SLOW_NO_INIT_32 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SLOW_NO_INIT_8)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SLOW_NO_INIT_8
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_SLOW_NO_INIT_8 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_INIT_16)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_INIT_16
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_INIT_32)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_INIT_32
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_INIT_8)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_INIT_8
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CALIB_16)
   #undef RTE_SWC_AppMode_STOP_SEC_CALIB_16
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CALIB_32)
   #undef RTE_SWC_AppMode_STOP_SEC_CALIB_32
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CALIB_8)
   #undef RTE_SWC_AppMode_STOP_SEC_CALIB_8
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CALIB_BOOLEAN)
   #undef RTE_SWC_AppMode_STOP_SEC_CALIB_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CALIB_UNSPECIFIED)
   #undef RTE_SWC_AppMode_STOP_SEC_CALIB_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CALLOUT_CODE)
   #undef RTE_SWC_AppMode_STOP_SEC_CALLOUT_CODE
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_CALLOUT_CODE memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CARTO_16)
   #undef RTE_SWC_AppMode_STOP_SEC_CARTO_16
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_CARTO_16 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CARTO_32)
   #undef RTE_SWC_AppMode_STOP_SEC_CARTO_32
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_CARTO_32 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CARTO_8)
   #undef RTE_SWC_AppMode_STOP_SEC_CARTO_8
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_CARTO_8 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CARTO_BOOLEAN)
   #undef RTE_SWC_AppMode_STOP_SEC_CARTO_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_CARTO_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CARTO_UNSPECIFIED)
   #undef RTE_SWC_AppMode_STOP_SEC_CARTO_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_CARTO_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CODE)
   #undef RTE_SWC_AppMode_STOP_SEC_CODE
   #pragma ghs section data=default
   #pragma ghs section bss=default
   #pragma ghs section rodata=default
   #pragma ghs section text=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CODE_ASIL_D)
   #undef RTE_SWC_AppMode_STOP_SEC_CODE_ASIL_D
   #pragma ghs section data=default
   #pragma ghs section bss=default
   #pragma ghs section rodata=default
   #pragma ghs section text=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CODE_FAST)
   #undef RTE_SWC_AppMode_STOP_SEC_CODE_FAST
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_CODE_FAST memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CODE_SLOW)
   #undef RTE_SWC_AppMode_STOP_SEC_CODE_SLOW
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_CODE_SLOW memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CONFIG_DATA_16)
   #undef RTE_SWC_AppMode_STOP_SEC_CONFIG_DATA_16
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CONFIG_DATA_32)
   #undef RTE_SWC_AppMode_STOP_SEC_CONFIG_DATA_32
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CONFIG_DATA_8)
   #undef RTE_SWC_AppMode_STOP_SEC_CONFIG_DATA_8
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CONFIG_DATA_BOOLEAN)
   #undef RTE_SWC_AppMode_STOP_SEC_CONFIG_DATA_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef RTE_SWC_AppMode_STOP_SEC_CONFIG_DATA_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CONST_16)
   #undef RTE_SWC_AppMode_STOP_SEC_CONST_16
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CONST_32)
   #undef RTE_SWC_AppMode_STOP_SEC_CONST_32
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CONST_8)
   #undef RTE_SWC_AppMode_STOP_SEC_CONST_8
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CONST_ASIL_D_UNSPECIFIED)
   #undef RTE_SWC_AppMode_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CONST_BOOLEAN)
   #undef RTE_SWC_AppMode_STOP_SEC_CONST_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16)
   #undef RTE_SWC_AppMode_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32)
   #undef RTE_SWC_AppMode_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8)
   #undef RTE_SWC_AppMode_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN)
   #undef RTE_SWC_AppMode_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED)
   #undef RTE_SWC_AppMode_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_CONST_UNSPECIFIED)
   #undef RTE_SWC_AppMode_STOP_SEC_CONST_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_CLEARED_16)
   #undef RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_CLEARED_16
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_CLEARED_32)
   #undef RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_CLEARED_32
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_CLEARED_8)
   #undef RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_CLEARED_8
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_CLEARED_BOOLEAN)
   #undef RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_INIT_16)
   #undef RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_INIT_16
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_INIT_16 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_INIT_32)
   #undef RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_INIT_32
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_INIT_32 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_INIT_8)
   #undef RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_INIT_8
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_INIT_8 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN)
   #undef RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
   #undef RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_NO_INIT_16)
   #undef RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_NO_INIT_16
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_NO_INIT_32)
   #undef RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_NO_INIT_32
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_NO_INIT_8)
   #undef RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_NO_INIT_8
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN)
   #undef RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16)
   #undef RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32)
   #undef RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8)
   #undef RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16)
   #undef RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32)
   #undef RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8)
   #undef RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_CLEARED_16)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_CLEARED_16
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_CLEARED_32)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_CLEARED_32
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_CLEARED_8)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_CLEARED_8
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_CLEARED_BOOLEAN)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_FAST_CLEARED_16)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_FAST_CLEARED_16
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_FAST_CLEARED_16 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_FAST_CLEARED_32)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_FAST_CLEARED_32
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_FAST_CLEARED_32 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_FAST_CLEARED_8)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_FAST_CLEARED_8
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_FAST_CLEARED_8 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_FAST_INIT_16)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_FAST_INIT_16
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_FAST_INIT_16 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_FAST_INIT_32)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_FAST_INIT_32
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_FAST_INIT_32 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_FAST_INIT_8)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_FAST_INIT_8
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_FAST_INIT_8 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_FAST_INIT_BOOLEAN)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_FAST_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_FAST_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_FAST_NO_INIT_16)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_FAST_NO_INIT_16
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_FAST_NO_INIT_16 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_FAST_NO_INIT_32)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_FAST_NO_INIT_32
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_FAST_NO_INIT_32 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_FAST_NO_INIT_8)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_FAST_NO_INIT_8
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_FAST_NO_INIT_8 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_INIT_16)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_INIT_16
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_INIT_32)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_INIT_32
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_INIT_8)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_INIT_8
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_INIT_16)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_INIT_16
   #pragma ghs section data=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_INIT_32)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_INIT_32
   #pragma ghs section data=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_INIT_8)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_INIT_8
   #pragma ghs section data=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_INIT_ASIL_D_8)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_INIT_ASIL_D_8
   #pragma ghs section data=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_INIT_BOOLEAN)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_INIT_BOOLEAN
   #pragma ghs section data=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_INIT_UNSPECIFIED)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_INIT_UNSPECIFIED
   #pragma ghs section data=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_NO_INIT_16)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_NO_INIT_16
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_NO_INIT_32)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_NO_INIT_32
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_NO_INIT_8)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_NO_INIT_8
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_NO_INIT_BOOLEAN)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_CLEARED_16)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_CLEARED_32)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_CLEARED_8)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_INIT_16)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_INIT_32)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_INIT_8)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SAVED_ZONE_16)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SAVED_ZONE_16
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SAVED_ZONE_32)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SAVED_ZONE_32
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SAVED_ZONE_8)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SAVED_ZONE_8
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SAVED_ZONE_BOOLEAN)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SAVED_ZONE_BOOLEAN
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_CLEARED_16)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_CLEARED_16
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_CLEARED_16 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_CLEARED_32)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_CLEARED_32
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_CLEARED_32 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_CLEARED_8)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_CLEARED_8
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_CLEARED_8 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_INIT_16)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_INIT_16
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_INIT_16 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_INIT_32)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_INIT_32
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_INIT_32 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_INIT_8)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_INIT_8
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_INIT_8 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_INIT_BOOLEAN)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_NO_INIT_16)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_NO_INIT_16
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_NO_INIT_16 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_NO_INIT_32)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_NO_INIT_32
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_NO_INIT_32 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_NO_INIT_8)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_NO_INIT_8
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_NO_INIT_8 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_AppMode_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CALIB_16)
   #undef RTE_SWC_DiagnosticService_START_SEC_CALIB_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CALIB_32)
   #undef RTE_SWC_DiagnosticService_START_SEC_CALIB_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CALIB_8)
   #undef RTE_SWC_DiagnosticService_START_SEC_CALIB_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CALIB_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_START_SEC_CALIB_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CALIB_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_START_SEC_CALIB_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CALLOUT_CODE)
   #undef RTE_SWC_DiagnosticService_START_SEC_CALLOUT_CODE
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_CALLOUT_CODE memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CARTO_16)
   #undef RTE_SWC_DiagnosticService_START_SEC_CARTO_16
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_CARTO_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CARTO_32)
   #undef RTE_SWC_DiagnosticService_START_SEC_CARTO_32
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_CARTO_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CARTO_8)
   #undef RTE_SWC_DiagnosticService_START_SEC_CARTO_8
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_CARTO_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CARTO_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_START_SEC_CARTO_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_CARTO_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CARTO_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_START_SEC_CARTO_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_CARTO_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CODE)
   #undef RTE_SWC_DiagnosticService_START_SEC_CODE
   #pragma ghs section text=".text.DEFAULT_CODE"
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CODE_ASIL_D)
   #undef RTE_SWC_DiagnosticService_START_SEC_CODE_ASIL_D
   #pragma ghs section text=".text.DEFAULT_CODE"
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CODE_FAST)
   #undef RTE_SWC_DiagnosticService_START_SEC_CODE_FAST
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_CODE_FAST memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CODE_SLOW)
   #undef RTE_SWC_DiagnosticService_START_SEC_CODE_SLOW
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_CODE_SLOW memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CONFIG_DATA_16)
   #undef RTE_SWC_DiagnosticService_START_SEC_CONFIG_DATA_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CONFIG_DATA_32)
   #undef RTE_SWC_DiagnosticService_START_SEC_CONFIG_DATA_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CONFIG_DATA_8)
   #undef RTE_SWC_DiagnosticService_START_SEC_CONFIG_DATA_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CONFIG_DATA_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_START_SEC_CONFIG_DATA_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_START_SEC_CONFIG_DATA_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CONST_16)
   #undef RTE_SWC_DiagnosticService_START_SEC_CONST_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CONST_32)
   #undef RTE_SWC_DiagnosticService_START_SEC_CONST_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CONST_8)
   #undef RTE_SWC_DiagnosticService_START_SEC_CONST_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CONST_ASIL_D_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_START_SEC_CONST_ASIL_D_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CONST_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_START_SEC_CONST_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CONST_SAVED_RECOVERY_ZONE_16)
   #undef RTE_SWC_DiagnosticService_START_SEC_CONST_SAVED_RECOVERY_ZONE_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CONST_SAVED_RECOVERY_ZONE_32)
   #undef RTE_SWC_DiagnosticService_START_SEC_CONST_SAVED_RECOVERY_ZONE_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CONST_SAVED_RECOVERY_ZONE_8)
   #undef RTE_SWC_DiagnosticService_START_SEC_CONST_SAVED_RECOVERY_ZONE_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_START_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_CONST_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_START_SEC_CONST_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_CLEARED_16)
   #undef RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_CLEARED_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_CLEARED_32)
   #undef RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_CLEARED_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_CLEARED_8)
   #undef RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_CLEARED_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_CLEARED_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_INIT_16)
   #undef RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_INIT_16
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_INIT_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_INIT_32)
   #undef RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_INIT_32
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_INIT_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_INIT_8)
   #undef RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_INIT_8
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_INIT_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_INIT_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_NO_INIT_16)
   #undef RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_NO_INIT_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_NO_INIT_32)
   #undef RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_NO_INIT_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_NO_INIT_8)
   #undef RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_NO_INIT_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16)
   #undef RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32)
   #undef RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8)
   #undef RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16)
   #undef RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32)
   #undef RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8)
   #undef RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_CLEARED_16)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_CLEARED_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_CLEARED_32)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_CLEARED_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_CLEARED_8)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_CLEARED_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_CLEARED_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_CLEARED_16)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_CLEARED_16
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_CLEARED_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_CLEARED_32)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_CLEARED_32
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_CLEARED_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_CLEARED_8)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_CLEARED_8
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_CLEARED_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_CLEARED_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_INIT_16)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_INIT_16
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_INIT_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_INIT_32)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_INIT_32
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_INIT_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_INIT_8)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_INIT_8
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_INIT_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_INIT_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_INIT_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_NO_INIT_16)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_NO_INIT_16
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_NO_INIT_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_NO_INIT_32)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_NO_INIT_32
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_NO_INIT_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_NO_INIT_8)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_NO_INIT_8
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_NO_INIT_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_NO_INIT_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_CLEARED_16)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_CLEARED_32)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_CLEARED_8)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_INIT_16)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_INIT_16
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_INIT_32)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_INIT_32
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_INIT_8)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_INIT_8
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_INIT_16)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_INIT_16
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_INIT_32)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_INIT_32
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_INIT_8)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_INIT_8
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_INIT_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_INIT_BOOLEAN
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_INIT_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_INIT_UNSPECIFIED
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_NO_INIT_16)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_NO_INIT_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_NO_INIT_32)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_NO_INIT_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_NO_INIT_8)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_NO_INIT_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_NO_INIT_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_CLEARED_16)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_CLEARED_32)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_CLEARED_8)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_INIT_16)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_INIT_32)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_INIT_8)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SAVED_ZONE_16)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SAVED_ZONE_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SAVED_ZONE_32)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SAVED_ZONE_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SAVED_ZONE_8)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SAVED_ZONE_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SAVED_ZONE_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SAVED_ZONE_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_CLEARED_16)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_CLEARED_16
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_CLEARED_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_CLEARED_32)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_CLEARED_32
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_CLEARED_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_CLEARED_8)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_CLEARED_8
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_CLEARED_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_CLEARED_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_INIT_16)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_INIT_16
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_INIT_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_INIT_32)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_INIT_32
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_INIT_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_INIT_8)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_INIT_8
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_INIT_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_INIT_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_INIT_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_NO_INIT_16)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_NO_INIT_16
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_NO_INIT_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_NO_INIT_32)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_NO_INIT_32
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_NO_INIT_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_NO_INIT_8)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_NO_INIT_8
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_NO_INIT_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_INIT_16)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_INIT_16
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_INIT_32)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_INIT_32
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_INIT_8)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_INIT_8
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CALIB_16)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CALIB_16
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CALIB_32)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CALIB_32
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CALIB_8)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CALIB_8
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CALIB_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CALIB_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CALIB_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CALIB_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CALLOUT_CODE)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CALLOUT_CODE
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_CALLOUT_CODE memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CARTO_16)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CARTO_16
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_CARTO_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CARTO_32)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CARTO_32
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_CARTO_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CARTO_8)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CARTO_8
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_CARTO_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CARTO_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CARTO_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_CARTO_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CARTO_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CARTO_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_CARTO_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CODE)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CODE
   #pragma ghs section data=default
   #pragma ghs section bss=default
   #pragma ghs section rodata=default
   #pragma ghs section text=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CODE_ASIL_D)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CODE_ASIL_D
   #pragma ghs section data=default
   #pragma ghs section bss=default
   #pragma ghs section rodata=default
   #pragma ghs section text=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CODE_FAST)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CODE_FAST
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_CODE_FAST memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CODE_SLOW)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CODE_SLOW
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_CODE_SLOW memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CONFIG_DATA_16)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CONFIG_DATA_16
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CONFIG_DATA_32)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CONFIG_DATA_32
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CONFIG_DATA_8)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CONFIG_DATA_8
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CONFIG_DATA_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CONFIG_DATA_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CONFIG_DATA_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CONST_16)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CONST_16
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CONST_32)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CONST_32
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CONST_8)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CONST_8
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CONST_ASIL_D_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CONST_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CONST_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_CONST_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_CONST_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_CLEARED_16)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_CLEARED_16
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_CLEARED_32)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_CLEARED_32
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_CLEARED_8)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_CLEARED_8
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_CLEARED_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_INIT_16)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_INIT_16
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_INIT_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_INIT_32)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_INIT_32
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_INIT_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_INIT_8)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_INIT_8
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_INIT_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_NO_INIT_16)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_NO_INIT_16
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_NO_INIT_32)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_NO_INIT_32
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_NO_INIT_8)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_NO_INIT_8
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_CLEARED_16)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_CLEARED_16
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_CLEARED_32)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_CLEARED_32
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_CLEARED_8)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_CLEARED_8
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_CLEARED_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_CLEARED_16)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_CLEARED_16
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_CLEARED_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_CLEARED_32)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_CLEARED_32
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_CLEARED_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_CLEARED_8)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_CLEARED_8
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_CLEARED_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_INIT_16)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_INIT_16
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_INIT_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_INIT_32)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_INIT_32
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_INIT_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_INIT_8)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_INIT_8
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_INIT_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_INIT_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_NO_INIT_16)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_NO_INIT_16
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_NO_INIT_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_NO_INIT_32)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_NO_INIT_32
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_NO_INIT_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_NO_INIT_8)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_NO_INIT_8
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_NO_INIT_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_INIT_16)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_INIT_16
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_INIT_32)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_INIT_32
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_INIT_8)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_INIT_8
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_INIT_16)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_INIT_16
   #pragma ghs section data=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_INIT_32)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_INIT_32
   #pragma ghs section data=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_INIT_8)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_INIT_8
   #pragma ghs section data=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_INIT_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_INIT_BOOLEAN
   #pragma ghs section data=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_INIT_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_INIT_UNSPECIFIED
   #pragma ghs section data=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_NO_INIT_16)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_NO_INIT_16
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_NO_INIT_32)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_NO_INIT_32
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_NO_INIT_8)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_NO_INIT_8
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_NO_INIT_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_CLEARED_16)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_CLEARED_32)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_CLEARED_8)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_INIT_16)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_INIT_32)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_INIT_8)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SAVED_ZONE_16)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SAVED_ZONE_16
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SAVED_ZONE_32)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SAVED_ZONE_32
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SAVED_ZONE_8)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SAVED_ZONE_8
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SAVED_ZONE_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SAVED_ZONE_BOOLEAN
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_CLEARED_16)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_CLEARED_16
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_CLEARED_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_CLEARED_32)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_CLEARED_32
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_CLEARED_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_CLEARED_8)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_CLEARED_8
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_CLEARED_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_INIT_16)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_INIT_16
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_INIT_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_INIT_32)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_INIT_32
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_INIT_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_INIT_8)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_INIT_8
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_INIT_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_INIT_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_NO_INIT_16)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_NO_INIT_16
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_NO_INIT_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_NO_INIT_32)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_NO_INIT_32
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_NO_INIT_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_NO_INIT_8)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_NO_INIT_8
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_NO_INIT_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_DiagnosticService_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CALIB_16)
   #undef RTE_SWC_WdgMTest_START_SEC_CALIB_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CALIB_32)
   #undef RTE_SWC_WdgMTest_START_SEC_CALIB_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CALIB_8)
   #undef RTE_SWC_WdgMTest_START_SEC_CALIB_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CALIB_BOOLEAN)
   #undef RTE_SWC_WdgMTest_START_SEC_CALIB_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CALIB_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_START_SEC_CALIB_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CALLOUT_CODE)
   #undef RTE_SWC_WdgMTest_START_SEC_CALLOUT_CODE
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_CALLOUT_CODE memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CARTO_16)
   #undef RTE_SWC_WdgMTest_START_SEC_CARTO_16
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_CARTO_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CARTO_32)
   #undef RTE_SWC_WdgMTest_START_SEC_CARTO_32
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_CARTO_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CARTO_8)
   #undef RTE_SWC_WdgMTest_START_SEC_CARTO_8
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_CARTO_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CARTO_BOOLEAN)
   #undef RTE_SWC_WdgMTest_START_SEC_CARTO_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_CARTO_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CARTO_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_START_SEC_CARTO_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_CARTO_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CODE)
   #undef RTE_SWC_WdgMTest_START_SEC_CODE
   #pragma ghs section text=".text.DEFAULT_CODE"
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CODE_ASIL_D)
   #undef RTE_SWC_WdgMTest_START_SEC_CODE_ASIL_D
   #pragma ghs section text=".text.DEFAULT_CODE"
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CODE_FAST)
   #undef RTE_SWC_WdgMTest_START_SEC_CODE_FAST
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_CODE_FAST memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CODE_SLOW)
   #undef RTE_SWC_WdgMTest_START_SEC_CODE_SLOW
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_CODE_SLOW memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CONFIG_DATA_16)
   #undef RTE_SWC_WdgMTest_START_SEC_CONFIG_DATA_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CONFIG_DATA_32)
   #undef RTE_SWC_WdgMTest_START_SEC_CONFIG_DATA_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CONFIG_DATA_8)
   #undef RTE_SWC_WdgMTest_START_SEC_CONFIG_DATA_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CONFIG_DATA_BOOLEAN)
   #undef RTE_SWC_WdgMTest_START_SEC_CONFIG_DATA_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_START_SEC_CONFIG_DATA_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CONST_16)
   #undef RTE_SWC_WdgMTest_START_SEC_CONST_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CONST_32)
   #undef RTE_SWC_WdgMTest_START_SEC_CONST_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CONST_8)
   #undef RTE_SWC_WdgMTest_START_SEC_CONST_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CONST_ASIL_D_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_START_SEC_CONST_ASIL_D_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CONST_BOOLEAN)
   #undef RTE_SWC_WdgMTest_START_SEC_CONST_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CONST_SAVED_RECOVERY_ZONE_16)
   #undef RTE_SWC_WdgMTest_START_SEC_CONST_SAVED_RECOVERY_ZONE_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CONST_SAVED_RECOVERY_ZONE_32)
   #undef RTE_SWC_WdgMTest_START_SEC_CONST_SAVED_RECOVERY_ZONE_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CONST_SAVED_RECOVERY_ZONE_8)
   #undef RTE_SWC_WdgMTest_START_SEC_CONST_SAVED_RECOVERY_ZONE_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN)
   #undef RTE_SWC_WdgMTest_START_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_CONST_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_START_SEC_CONST_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_CLEARED_16)
   #undef RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_CLEARED_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_CLEARED_32)
   #undef RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_CLEARED_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_CLEARED_8)
   #undef RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_CLEARED_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_CLEARED_BOOLEAN)
   #undef RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_INIT_16)
   #undef RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_INIT_16
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_INIT_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_INIT_32)
   #undef RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_INIT_32
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_INIT_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_INIT_8)
   #undef RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_INIT_8
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_INIT_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_INIT_BOOLEAN)
   #undef RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_NO_INIT_16)
   #undef RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_NO_INIT_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_NO_INIT_32)
   #undef RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_NO_INIT_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_NO_INIT_8)
   #undef RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_NO_INIT_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN)
   #undef RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16)
   #undef RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32)
   #undef RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8)
   #undef RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16)
   #undef RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32)
   #undef RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8)
   #undef RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_CLEARED_16)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_CLEARED_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_CLEARED_32)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_CLEARED_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_CLEARED_8)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_CLEARED_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_CLEARED_ASIL_D_32)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_CLEARED_ASIL_D_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_CLEARED_BOOLEAN)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_FAST_CLEARED_16)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_FAST_CLEARED_16
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_FAST_CLEARED_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_FAST_CLEARED_32)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_FAST_CLEARED_32
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_FAST_CLEARED_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_FAST_CLEARED_8)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_FAST_CLEARED_8
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_FAST_CLEARED_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_FAST_CLEARED_BOOLEAN)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_FAST_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_FAST_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_FAST_INIT_16)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_FAST_INIT_16
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_FAST_INIT_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_FAST_INIT_32)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_FAST_INIT_32
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_FAST_INIT_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_FAST_INIT_8)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_FAST_INIT_8
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_FAST_INIT_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_FAST_INIT_BOOLEAN)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_FAST_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_FAST_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_FAST_INIT_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_FAST_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_FAST_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_FAST_NO_INIT_16)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_FAST_NO_INIT_16
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_FAST_NO_INIT_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_FAST_NO_INIT_32)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_FAST_NO_INIT_32
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_FAST_NO_INIT_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_FAST_NO_INIT_8)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_FAST_NO_INIT_8
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_FAST_NO_INIT_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_FAST_NO_INIT_BOOLEAN)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_FAST_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_FAST_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_CLEARED_16)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_CLEARED_32)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_CLEARED_8)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_INIT_16)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_INIT_16
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_INIT_32)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_INIT_32
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_INIT_8)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_INIT_8
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_INIT_16)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_INIT_16
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_INIT_32)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_INIT_32
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_INIT_8)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_INIT_8
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_INIT_BOOLEAN)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_INIT_BOOLEAN
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_INIT_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_INIT_UNSPECIFIED
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_NO_INIT_16)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_NO_INIT_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_NO_INIT_32)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_NO_INIT_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_NO_INIT_8)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_NO_INIT_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_NO_INIT_BOOLEAN)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_CLEARED_16)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_CLEARED_32)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_CLEARED_8)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_INIT_16)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_INIT_32)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_INIT_8)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SAVED_ZONE_16)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SAVED_ZONE_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SAVED_ZONE_32)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SAVED_ZONE_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SAVED_ZONE_8)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SAVED_ZONE_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SAVED_ZONE_BOOLEAN)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SAVED_ZONE_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_CLEARED_16)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_CLEARED_16
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_CLEARED_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_CLEARED_32)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_CLEARED_32
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_CLEARED_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_CLEARED_8)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_CLEARED_8
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_CLEARED_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_CLEARED_BOOLEAN)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_INIT_16)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_INIT_16
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_INIT_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_INIT_32)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_INIT_32
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_INIT_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_INIT_8)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_INIT_8
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_INIT_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_INIT_BOOLEAN)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_INIT_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_NO_INIT_16)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_NO_INIT_16
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_NO_INIT_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_NO_INIT_32)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_NO_INIT_32
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_NO_INIT_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_NO_INIT_8)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_NO_INIT_8
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_NO_INIT_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_INIT_16)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_INIT_16
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_INIT_32)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_INIT_32
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_INIT_8)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_INIT_8
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CALIB_16)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CALIB_16
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CALIB_32)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CALIB_32
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CALIB_8)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CALIB_8
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CALIB_BOOLEAN)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CALIB_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CALIB_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CALIB_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CALLOUT_CODE)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CALLOUT_CODE
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_CALLOUT_CODE memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CARTO_16)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CARTO_16
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_CARTO_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CARTO_32)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CARTO_32
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_CARTO_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CARTO_8)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CARTO_8
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_CARTO_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CARTO_BOOLEAN)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CARTO_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_CARTO_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CARTO_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CARTO_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_CARTO_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CODE)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CODE
   #pragma ghs section data=default
   #pragma ghs section bss=default
   #pragma ghs section rodata=default
   #pragma ghs section text=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CODE_ASIL_D)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CODE_ASIL_D
   #pragma ghs section data=default
   #pragma ghs section bss=default
   #pragma ghs section rodata=default
   #pragma ghs section text=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CODE_FAST)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CODE_FAST
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_CODE_FAST memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CODE_SLOW)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CODE_SLOW
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_CODE_SLOW memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CONFIG_DATA_16)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CONFIG_DATA_16
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CONFIG_DATA_32)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CONFIG_DATA_32
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CONFIG_DATA_8)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CONFIG_DATA_8
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CONFIG_DATA_BOOLEAN)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CONFIG_DATA_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CONFIG_DATA_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CONST_16)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CONST_16
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CONST_32)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CONST_32
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CONST_8)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CONST_8
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CONST_ASIL_D_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CONST_BOOLEAN)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CONST_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_CONST_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_STOP_SEC_CONST_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_CLEARED_16)
   #undef RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_CLEARED_16
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_CLEARED_32)
   #undef RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_CLEARED_32
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_CLEARED_8)
   #undef RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_CLEARED_8
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_CLEARED_BOOLEAN)
   #undef RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_INIT_16)
   #undef RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_INIT_16
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_INIT_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_INIT_32)
   #undef RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_INIT_32
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_INIT_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_INIT_8)
   #undef RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_INIT_8
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_INIT_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN)
   #undef RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_NO_INIT_16)
   #undef RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_NO_INIT_16
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_NO_INIT_32)
   #undef RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_NO_INIT_32
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_NO_INIT_8)
   #undef RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_NO_INIT_8
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN)
   #undef RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16)
   #undef RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32)
   #undef RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8)
   #undef RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16)
   #undef RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32)
   #undef RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8)
   #undef RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_CLEARED_16)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_CLEARED_16
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_CLEARED_32)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_CLEARED_32
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_CLEARED_8)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_CLEARED_8
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_CLEARED_ASIL_D_32)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_CLEARED_ASIL_D_32
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_CLEARED_BOOLEAN)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_CLEARED_16)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_CLEARED_16
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_CLEARED_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_CLEARED_32)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_CLEARED_32
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_CLEARED_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_CLEARED_8)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_CLEARED_8
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_CLEARED_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_INIT_16)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_INIT_16
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_INIT_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_INIT_32)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_INIT_32
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_INIT_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_INIT_8)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_INIT_8
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_INIT_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_INIT_BOOLEAN)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_NO_INIT_16)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_NO_INIT_16
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_NO_INIT_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_NO_INIT_32)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_NO_INIT_32
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_NO_INIT_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_NO_INIT_8)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_NO_INIT_8
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_NO_INIT_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_INIT_16)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_INIT_16
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_INIT_32)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_INIT_32
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_INIT_8)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_INIT_8
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_INIT_16)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_INIT_16
   #pragma ghs section data=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_INIT_32)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_INIT_32
   #pragma ghs section data=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_INIT_8)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_INIT_8
   #pragma ghs section data=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
   #pragma ghs section data=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_INIT_BOOLEAN)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_INIT_BOOLEAN
   #pragma ghs section data=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_INIT_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_INIT_UNSPECIFIED
   #pragma ghs section data=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_NO_INIT_16)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_NO_INIT_16
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_NO_INIT_32)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_NO_INIT_32
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_NO_INIT_8)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_NO_INIT_8
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_NO_INIT_BOOLEAN)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_CLEARED_16)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_CLEARED_32)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_CLEARED_8)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_INIT_16)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_INIT_32)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_INIT_8)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SAVED_ZONE_16)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SAVED_ZONE_16
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SAVED_ZONE_32)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SAVED_ZONE_32
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SAVED_ZONE_8)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SAVED_ZONE_8
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SAVED_ZONE_BOOLEAN)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SAVED_ZONE_BOOLEAN
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_CLEARED_16)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_CLEARED_16
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_CLEARED_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_CLEARED_32)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_CLEARED_32
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_CLEARED_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_CLEARED_8)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_CLEARED_8
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_CLEARED_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_INIT_16)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_INIT_16
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_INIT_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_INIT_32)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_INIT_32
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_INIT_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_INIT_8)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_INIT_8
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_INIT_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_INIT_BOOLEAN)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_NO_INIT_16)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_NO_INIT_16
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_NO_INIT_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_NO_INIT_32)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_NO_INIT_32
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_NO_INIT_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_NO_INIT_8)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_NO_INIT_8
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_NO_INIT_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_SWC_WdgMTest_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_START_SEC_CALIB_16)
   #undef RTE_WdgM_START_SEC_CALIB_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_WdgM_START_SEC_CALIB_32)
   #undef RTE_WdgM_START_SEC_CALIB_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_WdgM_START_SEC_CALIB_8)
   #undef RTE_WdgM_START_SEC_CALIB_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_WdgM_START_SEC_CALIB_BOOLEAN)
   #undef RTE_WdgM_START_SEC_CALIB_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_WdgM_START_SEC_CALIB_UNSPECIFIED)
   #undef RTE_WdgM_START_SEC_CALIB_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CALIB"

 #elif defined (RTE_WdgM_START_SEC_CALLOUT_CODE)
   #undef RTE_WdgM_START_SEC_CALLOUT_CODE
   #error "RTE does not support RTE_WdgM_START_SEC_CALLOUT_CODE memory section"

 #elif defined (RTE_WdgM_START_SEC_CARTO_16)
   #undef RTE_WdgM_START_SEC_CARTO_16
   #error "RTE does not support RTE_WdgM_START_SEC_CARTO_16 memory section"

 #elif defined (RTE_WdgM_START_SEC_CARTO_32)
   #undef RTE_WdgM_START_SEC_CARTO_32
   #error "RTE does not support RTE_WdgM_START_SEC_CARTO_32 memory section"

 #elif defined (RTE_WdgM_START_SEC_CARTO_8)
   #undef RTE_WdgM_START_SEC_CARTO_8
   #error "RTE does not support RTE_WdgM_START_SEC_CARTO_8 memory section"

 #elif defined (RTE_WdgM_START_SEC_CARTO_BOOLEAN)
   #undef RTE_WdgM_START_SEC_CARTO_BOOLEAN
   #error "RTE does not support RTE_WdgM_START_SEC_CARTO_BOOLEAN memory section"

 #elif defined (RTE_WdgM_START_SEC_CARTO_UNSPECIFIED)
   #undef RTE_WdgM_START_SEC_CARTO_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_START_SEC_CARTO_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_START_SEC_CODE)
   #undef RTE_WdgM_START_SEC_CODE
   #pragma ghs section text=".text.DEFAULT_CODE"
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_WdgM_START_SEC_CODE_ASIL_D)
   #undef RTE_WdgM_START_SEC_CODE_ASIL_D
   #pragma ghs section text=".text.DEFAULT_CODE"
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_WdgM_START_SEC_CODE_FAST)
   #undef RTE_WdgM_START_SEC_CODE_FAST
   #error "RTE does not support RTE_WdgM_START_SEC_CODE_FAST memory section"

 #elif defined (RTE_WdgM_START_SEC_CODE_SLOW)
   #undef RTE_WdgM_START_SEC_CODE_SLOW
   #error "RTE does not support RTE_WdgM_START_SEC_CODE_SLOW memory section"

 #elif defined (RTE_WdgM_START_SEC_CONFIG_DATA_16)
   #undef RTE_WdgM_START_SEC_CONFIG_DATA_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_WdgM_START_SEC_CONFIG_DATA_32)
   #undef RTE_WdgM_START_SEC_CONFIG_DATA_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_WdgM_START_SEC_CONFIG_DATA_8)
   #undef RTE_WdgM_START_SEC_CONFIG_DATA_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_WdgM_START_SEC_CONFIG_DATA_BOOLEAN)
   #undef RTE_WdgM_START_SEC_CONFIG_DATA_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_WdgM_START_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef RTE_WdgM_START_SEC_CONFIG_DATA_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONFIG_DATA"

 #elif defined (RTE_WdgM_START_SEC_CONST_16)
   #undef RTE_WdgM_START_SEC_CONST_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_WdgM_START_SEC_CONST_32)
   #undef RTE_WdgM_START_SEC_CONST_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_WdgM_START_SEC_CONST_8)
   #undef RTE_WdgM_START_SEC_CONST_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_WdgM_START_SEC_CONST_ASIL_D_UNSPECIFIED)
   #undef RTE_WdgM_START_SEC_CONST_ASIL_D_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_WdgM_START_SEC_CONST_BOOLEAN)
   #undef RTE_WdgM_START_SEC_CONST_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_WdgM_START_SEC_CONST_SAVED_RECOVERY_ZONE_16)
   #undef RTE_WdgM_START_SEC_CONST_SAVED_RECOVERY_ZONE_16
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_WdgM_START_SEC_CONST_SAVED_RECOVERY_ZONE_32)
   #undef RTE_WdgM_START_SEC_CONST_SAVED_RECOVERY_ZONE_32
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_WdgM_START_SEC_CONST_SAVED_RECOVERY_ZONE_8)
   #undef RTE_WdgM_START_SEC_CONST_SAVED_RECOVERY_ZONE_8
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_WdgM_START_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN)
   #undef RTE_WdgM_START_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_WdgM_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED)
   #undef RTE_WdgM_START_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST_SAVED_RECOVERY_ZONE"

 #elif defined (RTE_WdgM_START_SEC_CONST_UNSPECIFIED)
   #undef RTE_WdgM_START_SEC_CONST_UNSPECIFIED
   #pragma ghs section rodata=".rodata.DEFAULT_ROM_CONST"

 #elif defined (RTE_WdgM_START_SEC_INTERNAL_VAR_CLEARED_16)
   #undef RTE_WdgM_START_SEC_INTERNAL_VAR_CLEARED_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_WdgM_START_SEC_INTERNAL_VAR_CLEARED_32)
   #undef RTE_WdgM_START_SEC_INTERNAL_VAR_CLEARED_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_WdgM_START_SEC_INTERNAL_VAR_CLEARED_8)
   #undef RTE_WdgM_START_SEC_INTERNAL_VAR_CLEARED_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_WdgM_START_SEC_INTERNAL_VAR_CLEARED_BOOLEAN)
   #undef RTE_WdgM_START_SEC_INTERNAL_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_WdgM_START_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_WdgM_START_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_CLEARED"
   #pragma ghs section data=".data.DEFAULT_RAM_INTERNAL_VAR_INIT"

 #elif defined (RTE_WdgM_START_SEC_INTERNAL_VAR_INIT_16)
   #undef RTE_WdgM_START_SEC_INTERNAL_VAR_INIT_16
   #error "RTE does not support RTE_WdgM_START_SEC_INTERNAL_VAR_INIT_16 memory section"

 #elif defined (RTE_WdgM_START_SEC_INTERNAL_VAR_INIT_32)
   #undef RTE_WdgM_START_SEC_INTERNAL_VAR_INIT_32
   #error "RTE does not support RTE_WdgM_START_SEC_INTERNAL_VAR_INIT_32 memory section"

 #elif defined (RTE_WdgM_START_SEC_INTERNAL_VAR_INIT_8)
   #undef RTE_WdgM_START_SEC_INTERNAL_VAR_INIT_8
   #error "RTE does not support RTE_WdgM_START_SEC_INTERNAL_VAR_INIT_8 memory section"

 #elif defined (RTE_WdgM_START_SEC_INTERNAL_VAR_INIT_BOOLEAN)
   #undef RTE_WdgM_START_SEC_INTERNAL_VAR_INIT_BOOLEAN
   #error "RTE does not support RTE_WdgM_START_SEC_INTERNAL_VAR_INIT_BOOLEAN memory section"

 #elif defined (RTE_WdgM_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
   #undef RTE_WdgM_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_START_SEC_INTERNAL_VAR_NO_INIT_16)
   #undef RTE_WdgM_START_SEC_INTERNAL_VAR_NO_INIT_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_WdgM_START_SEC_INTERNAL_VAR_NO_INIT_32)
   #undef RTE_WdgM_START_SEC_INTERNAL_VAR_NO_INIT_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_WdgM_START_SEC_INTERNAL_VAR_NO_INIT_8)
   #undef RTE_WdgM_START_SEC_INTERNAL_VAR_NO_INIT_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_WdgM_START_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN)
   #undef RTE_WdgM_START_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_WdgM_START_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_WdgM_START_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_INTERNAL_VAR_NO_INIT"

 #elif defined (RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16)
   #undef RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32)
   #undef RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8)
   #undef RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16)
   #undef RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32)
   #undef RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8)
   #undef RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_START_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_CLEARED_16)
   #undef RTE_WdgM_START_SEC_VAR_CLEARED_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_WdgM_START_SEC_VAR_CLEARED_32)
   #undef RTE_WdgM_START_SEC_VAR_CLEARED_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_WdgM_START_SEC_VAR_CLEARED_8)
   #undef RTE_WdgM_START_SEC_VAR_CLEARED_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_WdgM_START_SEC_VAR_CLEARED_ASIL_D_32)
   #undef RTE_WdgM_START_SEC_VAR_CLEARED_ASIL_D_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_WdgM_START_SEC_VAR_CLEARED_ASIL_D_8)
   #undef RTE_WdgM_START_SEC_VAR_CLEARED_ASIL_D_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_WdgM_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED)
   #undef RTE_WdgM_START_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_WdgM_START_SEC_VAR_CLEARED_BOOLEAN)
   #undef RTE_WdgM_START_SEC_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_WdgM_START_SEC_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_WdgM_START_SEC_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_CLEARED"

 #elif defined (RTE_WdgM_START_SEC_VAR_FAST_CLEARED_16)
   #undef RTE_WdgM_START_SEC_VAR_FAST_CLEARED_16
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_FAST_CLEARED_16 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_FAST_CLEARED_32)
   #undef RTE_WdgM_START_SEC_VAR_FAST_CLEARED_32
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_FAST_CLEARED_32 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_FAST_CLEARED_8)
   #undef RTE_WdgM_START_SEC_VAR_FAST_CLEARED_8
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_FAST_CLEARED_8 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_FAST_CLEARED_BOOLEAN)
   #undef RTE_WdgM_START_SEC_VAR_FAST_CLEARED_BOOLEAN
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_FAST_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
   #undef RTE_WdgM_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_FAST_INIT_16)
   #undef RTE_WdgM_START_SEC_VAR_FAST_INIT_16
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_FAST_INIT_16 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_FAST_INIT_32)
   #undef RTE_WdgM_START_SEC_VAR_FAST_INIT_32
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_FAST_INIT_32 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_FAST_INIT_8)
   #undef RTE_WdgM_START_SEC_VAR_FAST_INIT_8
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_FAST_INIT_8 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_FAST_INIT_BOOLEAN)
   #undef RTE_WdgM_START_SEC_VAR_FAST_INIT_BOOLEAN
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_FAST_INIT_BOOLEAN memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_FAST_INIT_UNSPECIFIED)
   #undef RTE_WdgM_START_SEC_VAR_FAST_INIT_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_FAST_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_FAST_NO_INIT_16)
   #undef RTE_WdgM_START_SEC_VAR_FAST_NO_INIT_16
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_FAST_NO_INIT_16 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_FAST_NO_INIT_32)
   #undef RTE_WdgM_START_SEC_VAR_FAST_NO_INIT_32
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_FAST_NO_INIT_32 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_FAST_NO_INIT_8)
   #undef RTE_WdgM_START_SEC_VAR_FAST_NO_INIT_8
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_FAST_NO_INIT_8 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_FAST_NO_INIT_BOOLEAN)
   #undef RTE_WdgM_START_SEC_VAR_FAST_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_FAST_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED)
   #undef RTE_WdgM_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_FAST_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_CLEARED_16)
   #undef RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_CLEARED_32)
   #undef RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_CLEARED_8)
   #undef RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_INIT_16)
   #undef RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_INIT_16
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_INIT_32)
   #undef RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_INIT_32
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_INIT_8)
   #undef RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_INIT_8
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN)
   #undef RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_INIT_16)
   #undef RTE_WdgM_START_SEC_VAR_INIT_16
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_WdgM_START_SEC_VAR_INIT_32)
   #undef RTE_WdgM_START_SEC_VAR_INIT_32
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_WdgM_START_SEC_VAR_INIT_8)
   #undef RTE_WdgM_START_SEC_VAR_INIT_8
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_WdgM_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED)
   #undef RTE_WdgM_START_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_WdgM_START_SEC_VAR_INIT_BOOLEAN)
   #undef RTE_WdgM_START_SEC_VAR_INIT_BOOLEAN
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_WdgM_START_SEC_VAR_INIT_UNSPECIFIED)
   #undef RTE_WdgM_START_SEC_VAR_INIT_UNSPECIFIED
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_INIT"

 #elif defined (RTE_WdgM_START_SEC_VAR_NO_INIT_16)
   #undef RTE_WdgM_START_SEC_VAR_NO_INIT_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_WdgM_START_SEC_VAR_NO_INIT_32)
   #undef RTE_WdgM_START_SEC_VAR_NO_INIT_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_WdgM_START_SEC_VAR_NO_INIT_8)
   #undef RTE_WdgM_START_SEC_VAR_NO_INIT_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_WdgM_START_SEC_VAR_NO_INIT_BOOLEAN)
   #undef RTE_WdgM_START_SEC_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_WdgM_START_SEC_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_WdgM_START_SEC_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_NO_INIT"

 #elif defined (RTE_WdgM_START_SEC_VAR_POWER_ON_CLEARED_16)
   #undef RTE_WdgM_START_SEC_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_POWER_ON_CLEARED_32)
   #undef RTE_WdgM_START_SEC_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_POWER_ON_CLEARED_8)
   #undef RTE_WdgM_START_SEC_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_WdgM_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_WdgM_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_POWER_ON_INIT_16)
   #undef RTE_WdgM_START_SEC_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_POWER_ON_INIT_32)
   #undef RTE_WdgM_START_SEC_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_POWER_ON_INIT_8)
   #undef RTE_WdgM_START_SEC_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_WdgM_START_SEC_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_WdgM_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_SAVED_ZONE_16)
   #undef RTE_WdgM_START_SEC_VAR_SAVED_ZONE_16
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_WdgM_START_SEC_VAR_SAVED_ZONE_32)
   #undef RTE_WdgM_START_SEC_VAR_SAVED_ZONE_32
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_WdgM_START_SEC_VAR_SAVED_ZONE_8)
   #undef RTE_WdgM_START_SEC_VAR_SAVED_ZONE_8
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_WdgM_START_SEC_VAR_SAVED_ZONE_BOOLEAN)
   #undef RTE_WdgM_START_SEC_VAR_SAVED_ZONE_BOOLEAN
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_WdgM_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED)
   #undef RTE_WdgM_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED
   #pragma ghs section bss=".bss.DEFAULT_RAM_VAR_SAVED_ZONE"
   #pragma ghs section data=".data.DEFAULT_RAM_VAR_SAVED_ZONE"

 #elif defined (RTE_WdgM_START_SEC_VAR_SLOW_CLEARED_16)
   #undef RTE_WdgM_START_SEC_VAR_SLOW_CLEARED_16
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_SLOW_CLEARED_16 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_SLOW_CLEARED_32)
   #undef RTE_WdgM_START_SEC_VAR_SLOW_CLEARED_32
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_SLOW_CLEARED_32 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_SLOW_CLEARED_8)
   #undef RTE_WdgM_START_SEC_VAR_SLOW_CLEARED_8
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_SLOW_CLEARED_8 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_SLOW_CLEARED_BOOLEAN)
   #undef RTE_WdgM_START_SEC_VAR_SLOW_CLEARED_BOOLEAN
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_SLOW_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
   #undef RTE_WdgM_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_SLOW_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_SLOW_INIT_16)
   #undef RTE_WdgM_START_SEC_VAR_SLOW_INIT_16
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_SLOW_INIT_16 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_SLOW_INIT_32)
   #undef RTE_WdgM_START_SEC_VAR_SLOW_INIT_32
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_SLOW_INIT_32 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_SLOW_INIT_8)
   #undef RTE_WdgM_START_SEC_VAR_SLOW_INIT_8
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_SLOW_INIT_8 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_SLOW_INIT_BOOLEAN)
   #undef RTE_WdgM_START_SEC_VAR_SLOW_INIT_BOOLEAN
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_SLOW_INIT_BOOLEAN memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_SLOW_INIT_UNSPECIFIED)
   #undef RTE_WdgM_START_SEC_VAR_SLOW_INIT_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_SLOW_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_SLOW_NO_INIT_16)
   #undef RTE_WdgM_START_SEC_VAR_SLOW_NO_INIT_16
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_SLOW_NO_INIT_16 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_SLOW_NO_INIT_32)
   #undef RTE_WdgM_START_SEC_VAR_SLOW_NO_INIT_32
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_SLOW_NO_INIT_32 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_SLOW_NO_INIT_8)
   #undef RTE_WdgM_START_SEC_VAR_SLOW_NO_INIT_8
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_SLOW_NO_INIT_8 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN)
   #undef RTE_WdgM_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_SLOW_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED)
   #undef RTE_WdgM_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16)
   #undef RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32)
   #undef RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8)
   #undef RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_INIT_16)
   #undef RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_INIT_16
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_INIT_32)
   #undef RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_INIT_32
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_INIT_8)
   #undef RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_INIT_8
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN)
   #undef RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_START_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_STOP_SEC_CALIB_16)
   #undef RTE_WdgM_STOP_SEC_CALIB_16
   #pragma ghs section rodata=default

 #elif defined (RTE_WdgM_STOP_SEC_CALIB_32)
   #undef RTE_WdgM_STOP_SEC_CALIB_32
   #pragma ghs section rodata=default

 #elif defined (RTE_WdgM_STOP_SEC_CALIB_8)
   #undef RTE_WdgM_STOP_SEC_CALIB_8
   #pragma ghs section rodata=default

 #elif defined (RTE_WdgM_STOP_SEC_CALIB_BOOLEAN)
   #undef RTE_WdgM_STOP_SEC_CALIB_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_WdgM_STOP_SEC_CALIB_UNSPECIFIED)
   #undef RTE_WdgM_STOP_SEC_CALIB_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_WdgM_STOP_SEC_CALLOUT_CODE)
   #undef RTE_WdgM_STOP_SEC_CALLOUT_CODE
   #error "RTE does not support RTE_WdgM_STOP_SEC_CALLOUT_CODE memory section"

 #elif defined (RTE_WdgM_STOP_SEC_CARTO_16)
   #undef RTE_WdgM_STOP_SEC_CARTO_16
   #error "RTE does not support RTE_WdgM_STOP_SEC_CARTO_16 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_CARTO_32)
   #undef RTE_WdgM_STOP_SEC_CARTO_32
   #error "RTE does not support RTE_WdgM_STOP_SEC_CARTO_32 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_CARTO_8)
   #undef RTE_WdgM_STOP_SEC_CARTO_8
   #error "RTE does not support RTE_WdgM_STOP_SEC_CARTO_8 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_CARTO_BOOLEAN)
   #undef RTE_WdgM_STOP_SEC_CARTO_BOOLEAN
   #error "RTE does not support RTE_WdgM_STOP_SEC_CARTO_BOOLEAN memory section"

 #elif defined (RTE_WdgM_STOP_SEC_CARTO_UNSPECIFIED)
   #undef RTE_WdgM_STOP_SEC_CARTO_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_STOP_SEC_CARTO_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_STOP_SEC_CODE)
   #undef RTE_WdgM_STOP_SEC_CODE
   #pragma ghs section data=default
   #pragma ghs section bss=default
   #pragma ghs section rodata=default
   #pragma ghs section text=default

 #elif defined (RTE_WdgM_STOP_SEC_CODE_ASIL_D)
   #undef RTE_WdgM_STOP_SEC_CODE_ASIL_D
   #pragma ghs section data=default
   #pragma ghs section bss=default
   #pragma ghs section rodata=default
   #pragma ghs section text=default

 #elif defined (RTE_WdgM_STOP_SEC_CODE_FAST)
   #undef RTE_WdgM_STOP_SEC_CODE_FAST
   #error "RTE does not support RTE_WdgM_STOP_SEC_CODE_FAST memory section"

 #elif defined (RTE_WdgM_STOP_SEC_CODE_SLOW)
   #undef RTE_WdgM_STOP_SEC_CODE_SLOW
   #error "RTE does not support RTE_WdgM_STOP_SEC_CODE_SLOW memory section"

 #elif defined (RTE_WdgM_STOP_SEC_CONFIG_DATA_16)
   #undef RTE_WdgM_STOP_SEC_CONFIG_DATA_16
   #pragma ghs section rodata=default

 #elif defined (RTE_WdgM_STOP_SEC_CONFIG_DATA_32)
   #undef RTE_WdgM_STOP_SEC_CONFIG_DATA_32
   #pragma ghs section rodata=default

 #elif defined (RTE_WdgM_STOP_SEC_CONFIG_DATA_8)
   #undef RTE_WdgM_STOP_SEC_CONFIG_DATA_8
   #pragma ghs section rodata=default

 #elif defined (RTE_WdgM_STOP_SEC_CONFIG_DATA_BOOLEAN)
   #undef RTE_WdgM_STOP_SEC_CONFIG_DATA_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_WdgM_STOP_SEC_CONFIG_DATA_UNSPECIFIED)
   #undef RTE_WdgM_STOP_SEC_CONFIG_DATA_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_WdgM_STOP_SEC_CONST_16)
   #undef RTE_WdgM_STOP_SEC_CONST_16
   #pragma ghs section rodata=default

 #elif defined (RTE_WdgM_STOP_SEC_CONST_32)
   #undef RTE_WdgM_STOP_SEC_CONST_32
   #pragma ghs section rodata=default

 #elif defined (RTE_WdgM_STOP_SEC_CONST_8)
   #undef RTE_WdgM_STOP_SEC_CONST_8
   #pragma ghs section rodata=default

 #elif defined (RTE_WdgM_STOP_SEC_CONST_ASIL_D_UNSPECIFIED)
   #undef RTE_WdgM_STOP_SEC_CONST_ASIL_D_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_WdgM_STOP_SEC_CONST_BOOLEAN)
   #undef RTE_WdgM_STOP_SEC_CONST_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_WdgM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16)
   #undef RTE_WdgM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_16
   #pragma ghs section rodata=default

 #elif defined (RTE_WdgM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32)
   #undef RTE_WdgM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_32
   #pragma ghs section rodata=default

 #elif defined (RTE_WdgM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8)
   #undef RTE_WdgM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_8
   #pragma ghs section rodata=default

 #elif defined (RTE_WdgM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN)
   #undef RTE_WdgM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_BOOLEAN
   #pragma ghs section rodata=default

 #elif defined (RTE_WdgM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED)
   #undef RTE_WdgM_STOP_SEC_CONST_SAVED_RECOVERY_ZONE_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_WdgM_STOP_SEC_CONST_UNSPECIFIED)
   #undef RTE_WdgM_STOP_SEC_CONST_UNSPECIFIED
   #pragma ghs section rodata=default

 #elif defined (RTE_WdgM_STOP_SEC_INTERNAL_VAR_CLEARED_16)
   #undef RTE_WdgM_STOP_SEC_INTERNAL_VAR_CLEARED_16
   #pragma ghs section bss=default

 #elif defined (RTE_WdgM_STOP_SEC_INTERNAL_VAR_CLEARED_32)
   #undef RTE_WdgM_STOP_SEC_INTERNAL_VAR_CLEARED_32
   #pragma ghs section bss=default

 #elif defined (RTE_WdgM_STOP_SEC_INTERNAL_VAR_CLEARED_8)
   #undef RTE_WdgM_STOP_SEC_INTERNAL_VAR_CLEARED_8
   #pragma ghs section bss=default

 #elif defined (RTE_WdgM_STOP_SEC_INTERNAL_VAR_CLEARED_BOOLEAN)
   #undef RTE_WdgM_STOP_SEC_INTERNAL_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_WdgM_STOP_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_WdgM_STOP_SEC_INTERNAL_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_WdgM_STOP_SEC_INTERNAL_VAR_INIT_16)
   #undef RTE_WdgM_STOP_SEC_INTERNAL_VAR_INIT_16
   #error "RTE does not support RTE_WdgM_STOP_SEC_INTERNAL_VAR_INIT_16 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_INTERNAL_VAR_INIT_32)
   #undef RTE_WdgM_STOP_SEC_INTERNAL_VAR_INIT_32
   #error "RTE does not support RTE_WdgM_STOP_SEC_INTERNAL_VAR_INIT_32 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_INTERNAL_VAR_INIT_8)
   #undef RTE_WdgM_STOP_SEC_INTERNAL_VAR_INIT_8
   #error "RTE does not support RTE_WdgM_STOP_SEC_INTERNAL_VAR_INIT_8 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN)
   #undef RTE_WdgM_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN
   #error "RTE does not support RTE_WdgM_STOP_SEC_INTERNAL_VAR_INIT_BOOLEAN memory section"

 #elif defined (RTE_WdgM_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED)
   #undef RTE_WdgM_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_STOP_SEC_INTERNAL_VAR_NO_INIT_16)
   #undef RTE_WdgM_STOP_SEC_INTERNAL_VAR_NO_INIT_16
   #pragma ghs section bss=default

 #elif defined (RTE_WdgM_STOP_SEC_INTERNAL_VAR_NO_INIT_32)
   #undef RTE_WdgM_STOP_SEC_INTERNAL_VAR_NO_INIT_32
   #pragma ghs section bss=default

 #elif defined (RTE_WdgM_STOP_SEC_INTERNAL_VAR_NO_INIT_8)
   #undef RTE_WdgM_STOP_SEC_INTERNAL_VAR_NO_INIT_8
   #pragma ghs section bss=default

 #elif defined (RTE_WdgM_STOP_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN)
   #undef RTE_WdgM_STOP_SEC_INTERNAL_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_WdgM_STOP_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_WdgM_STOP_SEC_INTERNAL_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16)
   #undef RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32)
   #undef RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8)
   #undef RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16)
   #undef RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32)
   #undef RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8)
   #undef RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_STOP_SEC_INTERNAL_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_CLEARED_16)
   #undef RTE_WdgM_STOP_SEC_VAR_CLEARED_16
   #pragma ghs section bss=default

 #elif defined (RTE_WdgM_STOP_SEC_VAR_CLEARED_32)
   #undef RTE_WdgM_STOP_SEC_VAR_CLEARED_32
   #pragma ghs section bss=default

 #elif defined (RTE_WdgM_STOP_SEC_VAR_CLEARED_8)
   #undef RTE_WdgM_STOP_SEC_VAR_CLEARED_8
   #pragma ghs section bss=default

 #elif defined (RTE_WdgM_STOP_SEC_VAR_CLEARED_ASIL_D_32)
   #undef RTE_WdgM_STOP_SEC_VAR_CLEARED_ASIL_D_32
   #pragma ghs section bss=default

 #elif defined (RTE_WdgM_STOP_SEC_VAR_CLEARED_ASIL_D_8)
   #undef RTE_WdgM_STOP_SEC_VAR_CLEARED_ASIL_D_8
   #pragma ghs section bss=default

 #elif defined (RTE_WdgM_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED)
   #undef RTE_WdgM_STOP_SEC_VAR_CLEARED_ASIL_D_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_WdgM_STOP_SEC_VAR_CLEARED_BOOLEAN)
   #undef RTE_WdgM_STOP_SEC_VAR_CLEARED_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_WdgM_STOP_SEC_VAR_CLEARED_UNSPECIFIED)
   #undef RTE_WdgM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_WdgM_STOP_SEC_VAR_FAST_CLEARED_16)
   #undef RTE_WdgM_STOP_SEC_VAR_FAST_CLEARED_16
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_FAST_CLEARED_16 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_FAST_CLEARED_32)
   #undef RTE_WdgM_STOP_SEC_VAR_FAST_CLEARED_32
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_FAST_CLEARED_32 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_FAST_CLEARED_8)
   #undef RTE_WdgM_STOP_SEC_VAR_FAST_CLEARED_8
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_FAST_CLEARED_8 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN)
   #undef RTE_WdgM_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED)
   #undef RTE_WdgM_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_FAST_INIT_16)
   #undef RTE_WdgM_STOP_SEC_VAR_FAST_INIT_16
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_FAST_INIT_16 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_FAST_INIT_32)
   #undef RTE_WdgM_STOP_SEC_VAR_FAST_INIT_32
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_FAST_INIT_32 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_FAST_INIT_8)
   #undef RTE_WdgM_STOP_SEC_VAR_FAST_INIT_8
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_FAST_INIT_8 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_FAST_INIT_BOOLEAN)
   #undef RTE_WdgM_STOP_SEC_VAR_FAST_INIT_BOOLEAN
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_FAST_INIT_BOOLEAN memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED)
   #undef RTE_WdgM_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_FAST_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_FAST_NO_INIT_16)
   #undef RTE_WdgM_STOP_SEC_VAR_FAST_NO_INIT_16
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_FAST_NO_INIT_16 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_FAST_NO_INIT_32)
   #undef RTE_WdgM_STOP_SEC_VAR_FAST_NO_INIT_32
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_FAST_NO_INIT_32 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_FAST_NO_INIT_8)
   #undef RTE_WdgM_STOP_SEC_VAR_FAST_NO_INIT_8
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_FAST_NO_INIT_8 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN)
   #undef RTE_WdgM_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_FAST_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED)
   #undef RTE_WdgM_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_FAST_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16)
   #undef RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32)
   #undef RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8)
   #undef RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_INIT_16)
   #undef RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_INIT_16
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_INIT_32)
   #undef RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_INIT_32
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_INIT_8)
   #undef RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_INIT_8
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN)
   #undef RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_FAST_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_INIT_16)
   #undef RTE_WdgM_STOP_SEC_VAR_INIT_16
   #pragma ghs section data=default

 #elif defined (RTE_WdgM_STOP_SEC_VAR_INIT_32)
   #undef RTE_WdgM_STOP_SEC_VAR_INIT_32
   #pragma ghs section data=default

 #elif defined (RTE_WdgM_STOP_SEC_VAR_INIT_8)
   #undef RTE_WdgM_STOP_SEC_VAR_INIT_8
   #pragma ghs section data=default

 #elif defined (RTE_WdgM_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED)
   #undef RTE_WdgM_STOP_SEC_VAR_INIT_ASIL_D_UNSPECIFIED
   #pragma ghs section data=default

 #elif defined (RTE_WdgM_STOP_SEC_VAR_INIT_BOOLEAN)
   #undef RTE_WdgM_STOP_SEC_VAR_INIT_BOOLEAN
   #pragma ghs section data=default

 #elif defined (RTE_WdgM_STOP_SEC_VAR_INIT_UNSPECIFIED)
   #undef RTE_WdgM_STOP_SEC_VAR_INIT_UNSPECIFIED
   #pragma ghs section data=default

 #elif defined (RTE_WdgM_STOP_SEC_VAR_NO_INIT_16)
   #undef RTE_WdgM_STOP_SEC_VAR_NO_INIT_16
   #pragma ghs section bss=default

 #elif defined (RTE_WdgM_STOP_SEC_VAR_NO_INIT_32)
   #undef RTE_WdgM_STOP_SEC_VAR_NO_INIT_32
   #pragma ghs section bss=default

 #elif defined (RTE_WdgM_STOP_SEC_VAR_NO_INIT_8)
   #undef RTE_WdgM_STOP_SEC_VAR_NO_INIT_8
   #pragma ghs section bss=default

 #elif defined (RTE_WdgM_STOP_SEC_VAR_NO_INIT_BOOLEAN)
   #undef RTE_WdgM_STOP_SEC_VAR_NO_INIT_BOOLEAN
   #pragma ghs section bss=default

 #elif defined (RTE_WdgM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED)
   #undef RTE_WdgM_STOP_SEC_VAR_NO_INIT_UNSPECIFIED
   #pragma ghs section bss=default

 #elif defined (RTE_WdgM_STOP_SEC_VAR_POWER_ON_CLEARED_16)
   #undef RTE_WdgM_STOP_SEC_VAR_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_POWER_ON_CLEARED_32)
   #undef RTE_WdgM_STOP_SEC_VAR_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_POWER_ON_CLEARED_8)
   #undef RTE_WdgM_STOP_SEC_VAR_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_WdgM_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_WdgM_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_POWER_ON_INIT_16)
   #undef RTE_WdgM_STOP_SEC_VAR_POWER_ON_INIT_16
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_POWER_ON_INIT_32)
   #undef RTE_WdgM_STOP_SEC_VAR_POWER_ON_INIT_32
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_POWER_ON_INIT_8)
   #undef RTE_WdgM_STOP_SEC_VAR_POWER_ON_INIT_8
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN)
   #undef RTE_WdgM_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_WdgM_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_POWER_ON_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SAVED_ZONE_16)
   #undef RTE_WdgM_STOP_SEC_VAR_SAVED_ZONE_16
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SAVED_ZONE_32)
   #undef RTE_WdgM_STOP_SEC_VAR_SAVED_ZONE_32
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SAVED_ZONE_8)
   #undef RTE_WdgM_STOP_SEC_VAR_SAVED_ZONE_8
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SAVED_ZONE_BOOLEAN)
   #undef RTE_WdgM_STOP_SEC_VAR_SAVED_ZONE_BOOLEAN
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED)
   #undef RTE_WdgM_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED
   #pragma ghs section data=default
   #pragma ghs section bss=default

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SLOW_CLEARED_16)
   #undef RTE_WdgM_STOP_SEC_VAR_SLOW_CLEARED_16
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_SLOW_CLEARED_16 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SLOW_CLEARED_32)
   #undef RTE_WdgM_STOP_SEC_VAR_SLOW_CLEARED_32
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_SLOW_CLEARED_32 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SLOW_CLEARED_8)
   #undef RTE_WdgM_STOP_SEC_VAR_SLOW_CLEARED_8
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_SLOW_CLEARED_8 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN)
   #undef RTE_WdgM_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_SLOW_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED)
   #undef RTE_WdgM_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_SLOW_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SLOW_INIT_16)
   #undef RTE_WdgM_STOP_SEC_VAR_SLOW_INIT_16
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_SLOW_INIT_16 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SLOW_INIT_32)
   #undef RTE_WdgM_STOP_SEC_VAR_SLOW_INIT_32
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_SLOW_INIT_32 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SLOW_INIT_8)
   #undef RTE_WdgM_STOP_SEC_VAR_SLOW_INIT_8
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_SLOW_INIT_8 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SLOW_INIT_BOOLEAN)
   #undef RTE_WdgM_STOP_SEC_VAR_SLOW_INIT_BOOLEAN
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_SLOW_INIT_BOOLEAN memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED)
   #undef RTE_WdgM_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_SLOW_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SLOW_NO_INIT_16)
   #undef RTE_WdgM_STOP_SEC_VAR_SLOW_NO_INIT_16
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_SLOW_NO_INIT_16 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SLOW_NO_INIT_32)
   #undef RTE_WdgM_STOP_SEC_VAR_SLOW_NO_INIT_32
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_SLOW_NO_INIT_32 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SLOW_NO_INIT_8)
   #undef RTE_WdgM_STOP_SEC_VAR_SLOW_NO_INIT_8
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_SLOW_NO_INIT_8 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN)
   #undef RTE_WdgM_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_SLOW_NO_INIT_BOOLEAN memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED)
   #undef RTE_WdgM_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_SLOW_NO_INIT_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16)
   #undef RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_16 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32)
   #undef RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_32 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8)
   #undef RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_8 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN)
   #undef RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_BOOLEAN memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED)
   #undef RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_CLEARED_UNSPECIFIED memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16)
   #undef RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_16 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32)
   #undef RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_32 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8)
   #undef RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_8 memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN)
   #undef RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_BOOLEAN memory section"

 #elif defined (RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED)
   #undef RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED
   #error "RTE does not support RTE_WdgM_STOP_SEC_VAR_SLOW_POWER_ON_INIT_UNSPECIFIED memory section"

 #else

 /*To be used if no memory section is found */
 //#error "Rte_MemMap.h: No valid section define found"
 #define SECTION_NOT_FOUND

 #endif

/******************************************************************************/
/*                 Compatibility between C/C++ Languages End                  */
/******************************************************************************/
#ifdef __cplusplus
}
#endif

/******************************************************************************/
/*                              End of the file                               */
/******************************************************************************/
