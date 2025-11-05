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
**  File Name : Rte_User.c                                                    **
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
/*                              Header Inclusion                              */
/******************************************************************************/
#include "Rte_User.h"
#include "Rte_Static.h"
#include "Os.h"

/******************************************************************************/
/*                       Internal Variable Definitions                        */
/******************************************************************************/
#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_32
#include "Rte_MemMap.h"
VAR(uint32, RTE_DATA) Rte_Gau32_ActiveRunnable_OsApplication_Main[15];
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_32
#include "Rte_MemMap.h"

#define RTE_EcucPartition_Main_START_SEC_VAR_CLEARED_ASIL_D_16
#include "Rte_MemMap.h"
VAR(uint16, RTE_DATA) Rte_Gu16_TaskNestingCount_OsApplication_Main;
#define RTE_EcucPartition_Main_STOP_SEC_VAR_CLEARED_ASIL_D_16
#include "Rte_MemMap.h"

/* polyspace-begin MISRA-C3:5.8 [Justified:Low] "Rte is using 'Data' as common name for input parameter in almost functions." */

/******************************************************************************/
/*                               RTE User APIs                                */
/******************************************************************************/
/* Rte_MemCpy API is used to copy the data */
#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

typedef unsigned long long RTE_WRITETYPE;

/* polyspace-begin MISRA-C3:D4.9 [Justified:Low] "Function like macro is used to improve performance." */

/* little-endian */

#if (!defined(CPU_BYTE_ORDER) || !defined(LOW_BYTE_FIRST) || (CPU_BYTE_ORDER == LOW_BYTE_FIRST))

#define RTE_WORD_LEFTSIDE(WORD, SHIFTSIZE) ((WORD) >> (SHIFTSIZE))
#define RTE_WORD_RIGHTSIDE(WORD, SHIFTSIZE) ((WORD) << (SHIFTSIZE))

/* big-endian */

#else

#define RTE_WORD_LEFTSIDE(WORD, SHIFTSIZE) ((WORD) << (SHIFTSIZE))
#define RTE_WORD_RIGHTSIDE(WORD, SHIFTSIZE) ((WORD) >> (SHIFTSIZE))

#endif

/* polyspace-end MISRA-C3:D4.9 [Justified:Low] "Function like macro is used to improve performance." */

#define RTE_WRITESIZE sizeof(RTE_WRITETYPE)
#define RTE_THREE 3U
#define RTE_FOUR  4U
#define RTE_EIGHT 8U

/* polyspace-begin CODE-METRIC:CALLING [Not a defect:Low] "Rte_MemCpy API is called based on user configuration." */
/* polyspace-begin CODE-METRIC:VG [Justified:Low] "Rte_MemCpy API is generated according to user configuration." */
FUNC(void, RTE_CODE) Rte_MemCpy(P2VAR(void, AUTOMATIC, RTE_DATA) Lpt_dst, P2CONST(void, AUTOMATIC, RTE_DATA) Lpt_src, CONST(uint32, RTE_DATA) Lu32_Size)
{
  /* Copy destination pointer */
  P2VAR(uint8, AUTOMATIC, RTE_DATA) Lpt_dest = NULL_PTR;

  /* Copy source pointer */
  P2CONST(uint8, AUTOMATIC, RTE_CONST) Lpt_srce = NULL_PTR;

  /* Copy size */
  VAR(uint32, RTE_DATA) Lu32_cnt = 0U;

  /* Copy length for local */
  VAR(uint32, RTE_DATA) Lu32_len = 0U;

  /* Destination align diff */ 
  VAR(uint8, RTE_DATA) Lu8_dst = 0U;

  /* Source align diff */ 
  VAR(uint8, RTE_DATA) Lu8_src = 0U;

  /* Copy Data */
  VAR(uint32, RTE_DATA) Lu32_data = 0U;

  /* Copy left side Data */
  VAR(uint32, RTE_DATA) Lu32_Ldata = 0U;

  /* Copy right side Data */
  VAR(uint32, RTE_DATA) Lu32_Rdata = 0U;

  Lu32_cnt = Lu32_Size;

  /* Null Pointer is checked before Rte_MemCpy is called */
  if((Lpt_dst == Lpt_src) || (Lu32_cnt == RTE_ZERO))
  {
    /* Do nothing */
    RTE_MISRA_NOOP();
  }
  else
  {
    /* polyspace-begin MISRA-C3:11.5 [Justified:Low] "Void pointer is followed by AUTOSAR Specification(SWS_RTE_03914) so that casting to another type is necessary." */
    /* polyspace-begin CERT-C:EXP36-C [Justified:Low] "Cast pointers into more strictly aligned pointer for memory copy." */
    Lpt_dest = (uint8 *)Lpt_dst;
    /* polyspace-end CERT-C:EXP36-C [Justified:Low] "Cast pointers into more strictly aligned pointer for memory copy." */
    Lpt_srce = (const uint8 *)Lpt_src;
    /* polyspace-end MISRA-C3:11.5 [Justified:Low] "Void pointer is followed by AUTOSAR Specification(SWS_RTE_03914) so that casting to another type is necessary." */

    /* polyspace-begin MISRA-C3:11.4 [Justified:Low] "The integer value represents the misalignment. The value is used for 4bytes-alignment." */
    Lu8_dst = (uint8)((uint32)Lpt_dest & RTE_THREE); 
  	/* polyspace-end MISRA-C3:11.4 [Justified:Low] "The integer value represents the misalignment. The value is used for 4bytes-alignment." */

    /* Copy data by 1 byte until destination address is 4bytes-aligned */
    if((Lu32_cnt >= RTE_FOUR) && (Lu8_dst != RTE_ZERO))
    {
      Lu32_len = (uint32)RTE_FOUR - Lu8_dst;
      Lu32_cnt = Lu32_cnt - Lu32_len;
      while(Lu32_len != RTE_ZERO)
      {
        /* polyspace-begin CERT-C:ARR30-C [Justified:Low] "Pointer operations have been calculated to not go out of range." */
        /* polyspace-begin CERT-C:MEM35-C [Justified:Low] "Pointer operations have been calculated to not go out of range." */
        /* polyspace-begin MISRA-C3:18.1 [Justified:Low] "Pointer arithmetic is required to handle performance issues. Boundaries are ensured to be within limits." */
        /* polyspace-begin DEFECT:OUT_BOUND_PTR [Justified:Low] "Pointer operations have been calculated to not go out of range." */
        /* polyspace-begin CWE:125 [Justified:Low] "Pointer arithmetic within validated bounds" */
        /* polyspace-begin CWE:131 [Justified:Low] "Pointer arithmetic within validated bounds" */
        /* polyspace-begin CWE:119 [Justified:Low] "Pointer arithmetic within validated bounds" */
        *Lpt_dest = *Lpt_srce;
        /* polyspace-end CWE:119 [Justified:Low] "Pointer arithmetic within validated bounds" */
        /* polyspace-end CWE:131 [Justified:Low] "Pointer arithmetic within validated bounds" */
        /* polyspace-end CWE:125 [Justified:Low] "Pointer arithmetic within validated bounds" */
        /* polyspace-end DEFECT:OUT_BOUND_PTR [Justified:Low] "Pointer operations have been calculated to not go out of range." */
        /* polyspace-end MISRA-C3:18.1 [Justified:Low] "Pointer arithmetic is required to handle performance issues. Boundaries are ensured to be within limits." */
        /* polyspace-end CERT-C:MEM35-C [Justified:Low] "Pointer operations have been calculated to not go out of range." */
        /* polyspace-end CERT-C:ARR30-C [Justified:Low] "Pointer operations have been calculated to not go out of range." */
        Lpt_dest++;
        Lpt_srce++;
        Lu32_len--;
      }
    }

    /* polyspace-begin MISRA-C3:11.4 [Justified:Low] "The integer value represents the misalignment. The value is used for 4bytes-alignment." */
    Lu8_src = (uint8)((uint32)Lpt_srce & RTE_THREE); 
    /* polyspace-end MISRA-C3:11.4 [Justified:Low] "The integer value represents the misalignment. The value is used for 4bytes-alignment." */

    /* Make data from source address and Copy the data if source address is not 4bytes-aligned */
    if((Lu32_cnt >= RTE_FOUR) && (Lu8_src != RTE_ZERO))
    {
      /* Byte copy for first 4 bytes - To avoid accessing the address out of range */
      for (Lu32_len = RTE_FOUR; Lu32_len != RTE_ZERO; Lu32_len--)
      {
        /* polyspace-begin CERT-C:ARR30-C [Justified:Low] "Pointer operations have been calculated to not go out of range." */
        /* polyspace-begin CERT-C:MEM35-C [Justified:Low] "Pointer operations have been calculated to not go out of range." */
        /* polyspace-begin MISRA-C3:18.1 [Justified:Low] "Pointer arithmetic is required to handle performance issues. Boundaries are ensured to be within limits." */
        /* polyspace-begin DEFECT:OUT_BOUND_PTR [Justified:Low] "Pointer operations have been calculated to not go out of range." */
        /* polyspace-begin CWE:119 [Justified:Low] "Pointer arithmetic within validated bounds" */
        /* polyspace-begin CWE:125 [Justified:Low] "Pointer arithmetic within validated bounds" */
        /* polyspace-begin CWE:131 [Justified:Low] "Pointer arithmetic within validated bounds" */
        *Lpt_dest = *Lpt_srce;
        /* polyspace-end CWE:131 [Justified:Low] "Pointer arithmetic within validated bounds" */
        /* polyspace-end CWE:125 [Justified:Low] "Pointer arithmetic within validated bounds" */
        /* polyspace-end CWE:119 [Justified:Low] "Pointer arithmetic within validated bounds" */
        /* polyspace-end DEFECT:OUT_BOUND_PTR [Justified:Low] "Pointer operations have been calculated to not go out of range." */
        /* polyspace-end MISRA-C3:18.1 [Justified:Low] "Pointer arithmetic is required to handle performance issues. Boundaries are ensured to be within limits." */
        /* polyspace-end CERT-C:MEM35-C [Justified:Low] "Pointer operations have been calculated to not go out of range." */
        /* polyspace-end CERT-C:ARR30-C [Justified:Low] "Pointer operations have been calculated to not go out of range." */
        Lpt_dest++;
        Lpt_srce++;
        Lu32_cnt--;
      }

      if (Lu32_cnt >= RTE_EIGHT)
      {
        /* polyspace-begin CERT-C:MEM35-C [Justified:Low] "The buffer offset have been trusted before." */
        /* polyspace-begin MISRA-C3:18.4 [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
        /* polyspace-begin CERT-C:EXP39-C [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
        /* polyspace-begin MISRA-C3:11.3 [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
        /* polyspace-begin CWE:119 [Justified:Low] "Pointer arithmetic within validated bounds" */
        /* polyspace-begin CWE:704 [Justified:Low] "Intentional type conversion" */
        /* polyspace-begin CWE:843 [Justified:Low] "Type reinterpretation for memcpy optimization" */
        Lu32_Ldata = RTE_WORD_LEFTSIDE((*(const uint32 *)(Lpt_srce - Lu8_src)), (RTE_EIGHT * Lu8_src));
        /* polyspace-end CWE:843 [Justified:Low] "Type reinterpretation for memcpy optimization" */
        /* polyspace-end CWE:704 [Justified:Low] "Intentional type conversion" */
        /* polyspace-end CWE:119 [Justified:Low] "Pointer arithmetic within validated bounds" */
        /* polyspace-end MISRA-C3:11.3 [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
        /* polyspace-end CERT-C:EXP39-C [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
        /* polyspace-end MISRA-C3:18.4 [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
        /* polyspace-end CERT-C:MEM35-C [Justified:Low] "The buffer offset have been trusted before." */
        for(Lu32_len = (Lu32_cnt / RTE_FOUR) - RTE_ONE; Lu32_len != RTE_ZERO; Lu32_len--)
        {
          /* polyspace-begin RTE:IDP [Justified:Low] "Dereferenced pointer is used to achieve better throughput." */
          /* polyspace-begin CERT-C:EXP39-C [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
          /* polyspace-begin CERT-C:MEM35-C [Justified:Low] "The buffer offset have been trusted before." */
          /* polyspace-begin MISRA-C3:18.4 [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
          /* polyspace-begin MISRA-C3:11.3 [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
          /* polyspace-begin MISRA-C3:18.1 [Justified:Low] "Pointer arithmetic is required to handle performance issues. Boundaries are ensured to be within limits." */
          /* polyspace-begin CERT-C:ARR30-C [Justified:Low] "Pointer operations have been calculated to not go out of range." */
          /* polyspace-begin DEFECT:OUT_BOUND_PTR [Justified:Low] "Pointer operations have been calculated to not go out of range." */
          /* polyspace-begin CWE:119 [Justified:Low] "Pointer arithmetic within validated bounds" */
          /* polyspace-begin CWE:125 [Justified:Low] "Pointer arithmetic within validated bounds" */
          /* polyspace-begin CWE:131 [Justified:Low] "Pointer arithmetic within validated bounds" */
          /* polyspace-begin CWE:704 [Justified:Low] "Intentional type conversion" */
          /* polyspace-begin CWE:843 [Justified:Low] "Type reinterpretation for memcpy optimization" */
          Lu32_data = *(const uint32 *)((Lpt_srce + RTE_FOUR) - Lu8_src);
          /* polyspace-end CWE:843 [Justified:Low] "Type reinterpretation for memcpy optimization" */
          /* polyspace-end CWE:704 [Justified:Low] "Intentional type conversion" */
          /* polyspace-end CWE:131 [Justified:Low] "Pointer arithmetic within validated bounds" */
          /* polyspace-end CWE:125 [Justified:Low] "Pointer arithmetic within validated bounds" */
          /* polyspace-end CWE:119 [Justified:Low] "Pointer arithmetic within validated bounds" */
          /* polyspace-end DEFECT:OUT_BOUND_PTR [Justified:Low] "Pointer operations have been calculated to not go out of range." */
          /* polyspace-end CERT-C:ARR30-C [Justified:Low] "Pointer operations have been calculated to not go out of range." */
          /* polyspace-end MISRA-C3:18.1 [Justified:Low] "Pointer arithmetic is required to handle performance issues. Boundaries are ensured to be within limits." */
          /* polyspace-end MISRA-C3:11.3 [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
          /* polyspace-end MISRA-C3:18.4 [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
          /* polyspace-end CERT-C:MEM35-C [Justified:Low] "The buffer offset have been trusted before." */
          /* polyspace-end CERT-C:EXP39-C [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
          /* polyspace-end RTE:IDP [Justified:Low] "Dereferenced pointer is used to achieve better throughput." */

          Lu32_Rdata = RTE_WORD_RIGHTSIDE(Lu32_data, (RTE_EIGHT * (RTE_FOUR - Lu8_src)));

          /* polyspace-begin MISRA-C3:18.1 [Justified:Low] "Pointer arithmetic is required to handle performance issues. Boundaries are ensured to be within limits." */
          /* polyspace-begin MISRA-C3:11.3 [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
          /* polyspace-begin CERT-C:EXP39-C [Justified:Low] "Pointer arithmatic used to achieve better throughput." */	      
          /* polyspace-begin CERT-C:MEM35-C [Justified:Low] "The buffer offset have been trusted before." */
          /* polyspace-begin CERT-C:ARR30-C [Justified:Low] "Pointer operations have been calculated to not go out of range." */
          /* polyspace-begin DEFECT:OUT_BOUND_PTR [Justified:Low] "Pointer operations have been calculated to not go out of range." */
          /* polyspace-begin CWE:119 [Justified:Low] "Pointer arithmetic within validated bounds" */
          /* polyspace-begin CWE:704 [Justified:Low] "Intentional type conversion" */
          /* polyspace-begin CWE:843 [Justified:Low] "Type reinterpretation for memcpy optimization" */
          /* polyspace-begin CWE:125 [Justified:Low] "Pointer arithmetic within validated bounds" */
          /* polyspace-begin CWE:131 [Justified:Low] "Pointer arithmetic within validated bounds" */
          *(uint32 *)Lpt_dest = Lu32_Ldata | Lu32_Rdata;
          /* polyspace-end CWE:131 [Justified:Low] "Pointer arithmetic within validated bounds" */
          /* polyspace-end CWE:125 [Justified:Low] "Pointer arithmetic within validated bounds" */
          /* polyspace-end CWE:843 [Justified:Low] "Type reinterpretation for memcpy optimization" */
          /* polyspace-end CWE:704 [Justified:Low] "Intentional type conversion" */
          /* polyspace-end CWE:119 [Justified:Low] "Pointer arithmetic within validated bounds" */
          /* polyspace-end DEFECT:OUT_BOUND_PTR [Justified:Low] "Pointer operations have been calculated to not go out of range." */
          /* polyspace-end CERT-C:ARR30-C [Justified:Low] "Pointer operations have been calculated to not go out of range." */
          /* polyspace-end CERT-C:MEM35-C [Justified:Low] "The buffer offset have been trusted before." */
          /* polyspace-end CERT-C:EXP39-C [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
          /* polyspace-end MISRA-C3:11.3 [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
          /* polyspace-end MISRA-C3:18.1 [Justified:Low] "Pointer arithmetic is required to handle performance issues. Boundaries are ensured to be within limits." */
          Lu32_Ldata = RTE_WORD_LEFTSIDE(Lu32_data, (RTE_EIGHT * Lu8_src));

          /* polyspace-begin MISRA-C3:18.4 [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
          /* polyspace-begin MISRA-C3:18.1 [Justified:Low] "Pointer arithmetic is required to handle performance issues. Boundaries are ensured to be within limits." */
          Lpt_dest += RTE_FOUR;
          Lpt_srce += RTE_FOUR;
          Lu32_cnt -= RTE_FOUR;
          /* polyspace-end MISRA-C3:18.1 [Justified:Low] "Pointer arithmetic is required to handle performance issues. Boundaries are ensured to be within limits." */
          /* polyspace-end MISRA-C3:18.4 [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
        }
      }

      for (Lu32_len = Lu32_cnt; Lu32_len != RTE_ZERO; Lu32_len--)
      {
        /* polyspace-begin CERT-C:MEM35-C [Justified:Low] "Pointer operations have been calculated to not go out of range." */
        /* polyspace-begin CERT-C:ARR30-C [Justified:Low] "Pointer operations have been calculated to not go out of range." */
        /* polyspace-begin RTE:IDP [Justified:Low] "Dereferenced pointer is used to achieve better throughput." */
        *Lpt_dest = *Lpt_srce;
        /* polyspace-end RTE:IDP [Justified:Low] "Dereferenced pointer is used to achieve better throughput." */
        /* polyspace-end CERT-C:ARR30-C [Justified:Low] "Pointer operations have been calculated to not go out of range." */
        /* polyspace-end CERT-C:MEM35-C [Justified:Low] "Pointer operations have been calculated to not go out of range." */
        Lpt_dest++;
        Lpt_srce++;
      }
    }

    /* destination & source address is 4-byte aligned */
    else
    {
      /* Copy in RTE_WRITESIZE units  */
      for(Lu32_len = Lu32_cnt / RTE_WRITESIZE; Lu32_len != RTE_ZERO; Lu32_len--)
      {
        /* polyspace-begin MISRA-C3:11.3 [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
        /* polyspace-begin CERT-C:EXP39-C [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
        /* polyspace-begin CERT-C:MEM35-C [Justified:Low] "The buffer offset have been trusted before." */
        /* polyspace-begin CERT-C:ARR30-C [Justified:Low] "Pointer operations have been calculated to not go out of range." */
        /* polyspace-begin RTE:IDP [Justified:Low] "Dereferenced pointer is used to achieve better throughput." */
        /* polyspace-begin DEFECT:OUT_BOUND_PTR [Justified:Low] "Pointer operations have been calculated to not go out of range." */
        /* polyspace-begin MISRA-C3:18.1 [Justified:Low] "Pointer arithmetic is required to handle performance issues. Boundaries are ensured to be within limits." */
        /* polyspace-begin CWE:119 [Justified:Low] "Pointer arithmetic within validated bounds" */
        /* polyspace-begin CWE:125 [Justified:Low] "Pointer arithmetic within validated bounds" */
        /* polyspace-begin CWE:131 [Justified:Low] "Pointer arithmetic within validated bounds" */
        /* polyspace-begin CWE:704 [Justified:Low] "Intentional type conversion" */
        /* polyspace-begin CWE:843 [Justified:Low] "Type reinterpretation for memcpy optimization" */
        *(RTE_WRITETYPE *)Lpt_dest = *(const RTE_WRITETYPE *)Lpt_srce;
        /* polyspace-end CWE:843 [Justified:Low] "Type reinterpretation for memcpy optimization" */
        /* polyspace-end CWE:704 [Justified:Low] "Intentional type conversion" */
        /* polyspace-end CWE:131 [Justified:Low] "Pointer arithmetic within validated bounds" */
        /* polyspace-end CWE:125 [Justified:Low] "Pointer arithmetic within validated bounds" */
        /* polyspace-end CWE:119 [Justified:Low] "Pointer arithmetic within validated bounds" */
        /* polyspace-end MISRA-C3:18.1 [Justified:Low] "Pointer arithmetic is required to handle performance issues. Boundaries are ensured to be within limits." */
        /* polyspace-end DEFECT:OUT_BOUND_PTR [Justified:Low] "Pointer operations have been calculated to not go out of range." */
        /* polyspace-end RTE:IDP [Justified:Low] "Dereferenced pointer is used to achieve better throughput." */
        /* polyspace-end CERT-C:ARR30-C [Justified:Low] "Pointer operations have been calculated to not go out of range." */        
        /* polyspace-end CERT-C:MEM35-C [Justified:Low] "The buffer offset have been trusted before." */
        /* polyspace-end CERT-C:EXP39-C [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
        /* polyspace-end MISRA-C3:11.3 [Justified:Low] "Pointer arithmatic used to achieve better throughput." */

        /* polyspace-begin MISRA-C3:18.4 [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
        /* polyspace-begin MISRA-C3:18.1 [Justified:Low] "Pointer arithmetic is required to handle performance issues. Boundaries are ensured to be within limits." */
        Lpt_dest += RTE_WRITESIZE;
        Lpt_srce += RTE_WRITESIZE;
        /* polyspace-end MISRA-C3:18.1 [Justified:Low] "Pointer arithmetic is required to handle performance issues. Boundaries are ensured to be within limits." */
        /* polyspace-end MISRA-C3:18.4 [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
      }

      /* Copy remainder after copying RTE_WRITESIZE units */
      for(Lu32_len = Lu32_cnt % RTE_WRITESIZE; Lu32_len != RTE_ZERO; Lu32_len--)
      {
        /* polyspace-begin MISRA-C3:18.1 [Justified:Low] "Pointer arithmetic is required to handle performance issues. Boundaries are ensured to be within limits." */
        /* polyspace-begin CERT-C:MEM35-C [Justified:Low] "Pointer operations have been calculated to not go out of range." */
        /* polyspace-begin CERT-C:ARR30-C [Justified:Low] "Pointer operations have been calculated to not go out of range." */
        /* polyspace-begin RTE:IDP [Justified:Low] "Dereferenced pointer is used to achieve better throughput." */
        /* polyspace-begin DEFECT:OUT_BOUND_PTR [Justified:Low] "Pointer operations have been calculated to not go out of range." */
        /* polyspace-begin CWE:125 [Justified:Low] "Pointer arithmetic within validated bounds" */
        /* polyspace-begin CWE:131 [Justified:Low] "Pointer arithmetic within validated bounds" */
        /* polyspace-begin CWE:119 [Justified:Low] "Pointer arithmetic within validated bounds" */
        *Lpt_dest = *Lpt_srce;
        /* polyspace-end CWE:119 [Justified:Low] "Pointer arithmetic within validated bounds" */
        /* polyspace-end CWE:131 [Justified:Low] "Pointer arithmetic within validated bounds" */
        /* polyspace-end CWE:125 [Justified:Low] "Pointer arithmetic within validated bounds" */
        /* polyspace-end DEFECT:OUT_BOUND_PTR [Justified:Low] "Pointer operations have been calculated to not go out of range." */
        /* polyspace-end RTE:IDP [Justified:Low] "Dereferenced pointer is used to achieve better throughput." */
        /* polyspace-end CERT-C:ARR30-C [Justified:Low] "Pointer operations have been calculated to not go out of range." */
        /* polyspace-end CERT-C:MEM35-C [Justified:Low] "Pointer operations have been calculated to not go out of range." */
        /* polyspace-end MISRA-C3:18.1 [Justified:Low] "Pointer arithmetic is required to handle performance issues. Boundaries are ensured to be within limits." */

        Lpt_dest++;
        Lpt_srce++;
      }
    }
  }
}

/* polyspace-end CODE-METRIC:VG [Justified:Low] "Rte_MemCpy API is generated according to user configuration." */
/* polyspace-end CODE-METRIC:CALLING [Not a defect:Low] "Rte_MemCpy API is called based on user configuration." */
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/* Rte_MemSet API is used to set the data into destination address */
#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/* polyspace-begin CODE-METRIC:CALLING [Not a defect:Low] "Rte_MemSet API is an internal function used by all functions which needs to set memory value." */
FUNC(void, RTE_CODE) Rte_MemSet(P2VAR(void, AUTOMATIC, RTE_DATA) Lpt_dst, VAR(uint8, RTE_VAR) Data, CONST(uint32, RTE_DATA) Lu32_Size)
{
  /* Copy destination pointer */
  P2VAR(uint8, AUTOMATIC, RTE_DATA) Lpt_dest = NULL_PTR;
  VAR(uint32, RTE_DATA) Lu32_len = 0;

  /* Copy size */
  VAR(uint32, RTE_DATA) Lu32_cnt = 0;

  /* Destination align diff */ 
  VAR(uint8, RTE_DATA) Lu8_dst = 0;

  VAR(RTE_WRITETYPE, RTE_DATA) Ldt_Data = 0;
  VAR(RTE_WRITETYPE, RTE_DATA) Ldt_tmp = 0;

  Lu32_cnt = Lu32_Size;

  if((Lpt_dst == NULL_PTR) || (Lu32_cnt == RTE_ZERO))
  {
    /* Do nothing */
    RTE_MISRA_NOOP();
  }
  else
  {
    /* polyspace-begin CERT-C:EXP36-C [Justified:Low] "Cast pointers into more strictly aligned pointer for memory copy." */
    /* polyspace-begin MISRA-C3:11.5 [Justified:Low] "Void pointer is followed by AUTOSAR Specification(SWS_RTE_03914) so that casting to another type is necessary." */
    Lpt_dest = (uint8 *)Lpt_dst;
    /* polyspace-end MISRA-C3:11.5 [Justified:Low] "Void pointer is followed by AUTOSAR Specification(SWS_RTE_03914) so that casting to another type is necessary." */
    /* polyspace-end CERT-C:EXP36-C [Justified:Low] "Cast pointers into more strictly aligned pointer for memory copy." */

    /* polyspace-begin MISRA-C3:11.4 [Justified:Low] "The integer value represents the misalignment. The value is used for 4bytes-alignment." */
    Lu8_dst = (uint8)((uint32)Lpt_dest & RTE_THREE); 
    /* polyspace-end MISRA-C3:11.4 [Justified:Low] "The integer value represents the misalignment. The value is used for 4bytes-alignment." */

    /* Copy Data until it makes 4bytes-align */
    if ((Lu32_cnt >= RTE_FOUR) && (Lu8_dst != RTE_ZERO))
    {
      Lu32_len = (uint32)RTE_FOUR - Lu8_dst;
      Lu32_cnt = Lu32_cnt - Lu32_len;
      while(Lu32_len != RTE_ZERO)
      {
        *Lpt_dest = Data;
        Lpt_dest++;
        Lu32_len--;
      }
    }

    /* Copy Data  */
    if(Lu32_cnt >= RTE_WRITESIZE)
    {
      Ldt_tmp = (RTE_WRITETYPE)Data;
      Ldt_Data = Ldt_tmp;

      for(Lu32_len = RTE_ONE; Lu32_len < RTE_WRITESIZE; Lu32_len++)
      {
        Ldt_tmp = (Ldt_tmp << RTE_EIGHT); 
        Ldt_Data |= Ldt_tmp;
      }

      /* Copy in RTE_WRITESIZE units 
       * : RTE_WRITETYPE and RTE_WRITESIZE has MCU core dependency */
      for(Lu32_len = Lu32_cnt / RTE_WRITESIZE; Lu32_len != RTE_ZERO; Lu32_len--)
      {
        /* polyspace-begin RTE:IDP [Justified:Low] "Dereferenced pointer is used to achieve better throughput." */
        /* polyspace-begin CERT-C:EXP39-C [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
        /* polyspace-begin MISRA-C3:11.3 [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
        /* polyspace-begin CWE:119 [Justified:Low] "Pointer arithmetic within validated bounds" */
        /* polyspace-begin CWE:704 [Justified:Low] "Intentional type conversion" */
        /* polyspace-begin CWE:843 [Justified:Low] "Type reinterpretation for memcpy optimization" */
        *(RTE_WRITETYPE *)Lpt_dest = Ldt_Data;
        /* polyspace-end CWE:843 [Justified:Low] "Type reinterpretation for memcpy optimization" */
        /* polyspace-end CWE:704 [Justified:Low] "Intentional type conversion" */
        /* polyspace-end CWE:119 [Justified:Low] "Pointer arithmetic within validated bounds" */
        /* polyspace-end MISRA-C3:11.3 [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
        /* polyspace-end CERT-C:EXP39-C [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
        /* polyspace-end RTE:IDP [Justified:Low] "Dereferenced pointer is used to achieve better throughput." */
        /* polyspace-begin MISRA-C3:18.4 [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
        Lpt_dest += RTE_WRITESIZE;
        /* polyspace-end MISRA-C3:18.4 [Justified:Low] "Pointer arithmatic used to achieve better throughput." */
      }
    }
      /* Copy remainder by one byte size */
    for(Lu32_len = Lu32_cnt % RTE_WRITESIZE; Lu32_len != RTE_ZERO; Lu32_len--)
    {
      /* polyspace-begin RTE:IDP [Justified:Low] "Dereferenced pointer is used to achieve better throughput." */
      *Lpt_dest = Data;
      /* polyspace-end RTE:IDP [Justified:Low] "Dereferenced pointer is used to achieve better throughput." */
      Lpt_dest++;
    }
  }
}

/* polyspace-end CODE-METRIC:CALLING [Not a defect:Low] "Rte_MemSet API is an internal function used by all functions which needs to set memory value." */
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/******************************************************************************/
/*                       RTE API to update running Task                       */
/******************************************************************************/
#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLING [Not a defect:Low] "Rte_UpdateActiveTask API is called according to user configuration to update the nesting counter." */
FUNC(void, RTE_CODE) Rte_UpdateActiveTask(P2VAR(uint16, AUTOMATIC, RTE_APPL_DATA) Rte_TaskCounter,
  P2VAR(uint16, AUTOMATIC, RTE_APPL_DATA) TaskNestingCount)
{
  SuspendOSInterrupts();
  /* Increment the global for the Nesting Counter */
  (*TaskNestingCount)++;

  /* Update the Task Counter with global counter */
  *Rte_TaskCounter = *TaskNestingCount;
  ResumeOSInterrupts();
}
/* polyspace-end CODE-METRIC:CALLING [Not a defect:Low] "Rte_UpdateActiveTask API is called according to user configuration to update the nesting counter." */
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/******************************************************************************/
/*                       RTE API to clear running Task                        */
/******************************************************************************/
#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLING [Not a defect:Low] "Rte_ClearActiveTask API is called according to user configuration to clear the nesting counter." */
FUNC(void, RTE_CODE) Rte_ClearActiveTask(P2VAR(uint16, AUTOMATIC, RTE_APPL_DATA) Rte_TaskCounter,P2VAR(uint16, AUTOMATIC, RTE_APPL_DATA) NestingCount)
{
  if(RTE_ZERO != *NestingCount)
  {
    SuspendOSInterrupts();
    /* Decrement the global for the Nesting Counter */
    (*NestingCount)--;

    /* Update the Task Counter to Zero */
    *Rte_TaskCounter = 0U;
    ResumeOSInterrupts();
  }
}
/* polyspace-end CODE-METRIC:CALLING [Not a defect:Low] "Rte_ClearActiveTask API is called according to user configuration to clear the nesting counter." */
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/******************************************************************************/
/*                        RTE API Get the running Task                        */
/******************************************************************************/
#define RTE_COMMON_START_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"
/* polyspace-begin CODE-METRIC:CALLING [Not a defect:Low] "Rte_CheckActiveRunnableAndTask API is called according to user configuration to check the illegal invocation." */
FUNC(Std_ReturnType, RTE_CODE) Rte_CheckActiveRunnableAndTask(P2CONST(uint16, AUTOMATIC, RTE_APPL_DATA) Rte_TaskCounter, 
    P2CONST(uint32, AUTOMATIC, RTE_APPL_DATA) ActiveRunnable,VAR(uint16, RTE_VAR) NestingCount,VAR(uint16, RTE_VAR) Rte_TaskID,VAR(uint32, RTE_VAR) RunnableID)
{
  uint16 Lu16_ReturnStatus;

  Lu16_ReturnStatus = RTE_E_NOT_OK;

  if(*Rte_TaskCounter == NestingCount)
  {
    if(ActiveRunnable[Rte_TaskID] == RunnableID)
    {
      Lu16_ReturnStatus = RTE_E_OK;
    }
  }

  /* Return Lu16_ReturnStatus */
  return (Std_ReturnType) Lu16_ReturnStatus;

}
/* polyspace-end CODE-METRIC:CALLING [Not a defect:Low] "Rte_CheckActiveRunnableAndTask API is called according to user configuration to check the illegal invocation." */
#define RTE_COMMON_STOP_SEC_CODE_ASIL_D
#include "Rte_MemMap.h"

/******************************************************************************/
/*              RTE API Get the running Task and BswModuleEntity              */
/******************************************************************************/

/* polyspace-end MISRA-C3:5.8 [Justified:Low] "Rte is using 'Data' as common name for input parameter in almost functions." */

/******************************************************************************/
/*                              End of the file                               */
/******************************************************************************/
