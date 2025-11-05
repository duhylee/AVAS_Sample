/*******************************************************************************
NOTE : This file is a template code to use CDD_ROUTER. 
Please, make a CDD_Router_Globals.c in other folder for integration code and
refer this file.
*******************************************************************************/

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
**  SRC-MODULE: CDD_Router_Globals.c                                          **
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
** 2.0.0     09-Aug-2024   JH Kim      CP44-3937 [Safety]CDD_Router           **
** 1.0.2     31-Oct-2022   HieuTM8     CP44-894                               **
** 1.0.0.1   20-Jun-2022   SMKwon      CP44-125                               **
** 1.0.0.0   05-Jul-2021   Autoever    Initial Version                        **
*******************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "CDD_Router_Globals.h"

/*******************************************************************************
**                      Global variable initialization Section                **
*******************************************************************************/
#define CDD_ROUTER_START_SEC_VAR_INIT_8
#include "MemMap.h"
/* Variable to indicate CDD Router is initialization status*/
VAR(boolean, CDD_ROUTER_VAR_INIT) CDD_Router_InitStatus = CDD_ROUTER_UNINITIALIZED;

#define CDD_ROUTER_STOP_SEC_VAR_INIT_8
#include "MemMap.h"

#define CDD_ROUTER_START_SEC_CONST_UNSPECIFIED
#include "MemMap.h"
/* Pointer to module configuration, it will be updated at initialization API */
P2CONST(CDD_Router_ConfigType, CDD_ROUTER_VAR_NOINIT, CDD_ROUTER_CONST) CDD_Router_ConfigPtr;

#define CDD_ROUTER_STOP_SEC_CONST_UNSPECIFIED
#include "MemMap.h"

/*******************************************************************************
**                       End of File                                          **
*******************************************************************************/

