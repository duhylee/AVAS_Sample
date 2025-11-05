/*******************************************************************************
**  (C) 2021 HYUNDAI AUTOEVER Co., Ltd.                                       **
**                                                                            **
**  Confidential Proprietary Information. Distribution Limited.               **
**  This source code is permitted to be used only in projects contracted      **
**  with Hyundai Autoever, and any other use is prohibited.                   **
**  If you use it for other purposes or change the source code,               **
**  you may take legal responsibility.                                        **
**  In this case, There is no warranty and technical support.                 **
**                                                                            **
**  SRC-MODULE: CDD_Router_Globals.h                                          **
**                                                                            **
**  PRODUCT   : CDD_Router Module                                             **
**                                                                            **
**  NOTE      : The provided static and generated codes of CDD_Router Module  **
**              are just for the understanding of the relationship between    **
**              communication Modules. The user must make sure that there are **
**              no problems with the operation through the full verification. **
**                                                                            **
*******************************************************************************/


/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date          By          Description                            **
********************************************************************************
** 1.1.2     30-Sep-2024   JH Kim      CP44-11607                             **
** 2.0.0     09-Aug-2024   JH Kim      CP44-3937 [Safety]CDD_Router           **
** 1.1.0     12-Apr-2024   JH Kim      CP44-2229 Commonization of R40,R44     **
** 1.0.3     29-Nov-2022   HieuTM8     CP44-1075                              **
** 1.0.2     31-Oct-2022   HieuTM8     CP44-1039, CP44-894                    **
** 1.0.1.0   08-Sep-2022   HieuTM8     CP44-815                               **
** 1.0.0.1   20-Jun-2022   SMKwon      CP44-125                               **
** 1.0.0.0   05-Jul-2021   Autoever    Initial Version                        **
*******************************************************************************/
#ifndef CDD_ROUTER_GLOBALS_H
#define CDD_ROUTER_GLOBALS_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "CDD_Router_Cfg.h"
#include "CDD_Router_PCTypes.h"

/*******************************************************************************
**                      Macro Section                                         **
*******************************************************************************/
#define CDD_ROUTER_UNUSED(arg)                   (void)(arg)

/* Initialization status */
#define CDD_ROUTER_INITIALIZED                            ((uint8)0x00)
#define CDD_ROUTER_UNINITIALIZED                          ((uint8)0x01)

/*******************************************************************************
**                      DET Error Code Section                                **
*******************************************************************************/
/* Det Error Codes */
/* DET Code to report Uninitialized state */
#define CDD_ROUTER_E_UNINIT                               ((uint8)0x01)
#define CDD_ROUTER_E_NULL_PTR                             ((uint8)0x02)

/*******************************************************************************
**                      Global Declaration Section                            **
*******************************************************************************/
#define CDD_ROUTER_START_SEC_CONST_UNSPECIFIED
#include "MemMap.h"
/* Pointer to module configuration, it will be updated at initialization API */
extern P2CONST(CDD_Router_ConfigType, CDD_ROUTER_VAR_NOINIT, CDD_ROUTER_CONST) CDD_Router_ConfigPtr;

#define CDD_ROUTER_STOP_SEC_CONST_UNSPECIFIED
#include "MemMap.h"

#if (STD_OFF == CDD_ROUTER_VARIANT_POSTBUILD_SUPPORT) 
#define CDD_ROUTER_START_SEC_CONFIG_DATA_PREBUILD_UNSPECIFIED
#include "MemMap.h"
/* This array defines all variants configuration for module CDD Router */
extern CONST(CDD_Router_ConfigType, CDD_ROUTER_CONST) CDD_Router_Config;

#define CDD_ROUTER_STOP_SEC_CONFIG_DATA_PREBUILD_UNSPECIFIED
#include "MemMap.h"
#endif /* (STD_OFF == CDD_ROUTER_VARIANT_POSTBUILD_SUPPORT) */

#define CDD_ROUTER_START_SEC_VAR_INIT_8
#include "MemMap.h"
/* Variable to indicate CDD Router is initialization status*/
extern VAR(boolean, CDD_ROUTER_VAR_INIT) CDD_Router_InitStatus;

#define CDD_ROUTER_STOP_SEC_VAR_INIT_8
#include "MemMap.h"

#endif /* CDD_ROUTER_GLOBALS_H */

/*******************************************************************************
**                       End of File                                          **
*******************************************************************************/
