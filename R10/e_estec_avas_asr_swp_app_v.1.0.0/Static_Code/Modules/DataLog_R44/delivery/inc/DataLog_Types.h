/*******************************************************************************
**                                                                            **
**  (C) 2021 HYUNDAI AUTOEVER Corp.                                           **
**  Confidential Proprietary Information. Distribution Limited.               **
**  This source code is permitted to be used only in projects contracted      **
**  with Hyundai Autoever, and any other use is prohibited.                   **
**  If you use it for other purposes or change the source code,               **
**  you may take legal responsibility.                                        **
**  In this case, There is no warranty and technical support.                 **
**                                                                            **
**  SRC-MODULE: DataLog_Types.h                                               **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : DataLog                                                       **
**                                                                            **
**  PURPOSE   : Type definition of DataLog                                    **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: no                                           **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date           By            Description                         **
********************************************************************************
** 2.0.2     31-Mar-2025    Hongsuk Kim   CP44-14187 CP44STD-802              **
*******************************************************************************/

#ifndef DATALOG_TYPES_H
#define DATALOG_TYPES_H

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Std_Types.h"
#include "Rte_DataLog_Type.h"
#include "Rte_Dcm_Type.h"
#include "ComM.h"
#include "EcuM.h"
#include "HwResource.h"

/*******************************************************************************
**                                  Macros                                    **
*******************************************************************************/
/* Number for DataLog */
#define DATALOG_ZERO                        0x00u
#define DATALOG_ONE                         0x01u

/* Boolean for DataLog */
#define DATALOG_FALSE                       ((boolean)0x0u)
#define DATALOG_TRUE                        ((boolean)0x1u)

/* Bit Mask for DataLog_NvLog */
#define DATALOG_TOP_BIT                     0x80000000u

/* Det ErrorId */
#define DATALOG_E_SLEEP_DELAY               0x01u
#define DATALOG_E_WAKEUP_DELAY              0x02u
#define DATALOG_E_COMM_MODE                 0x03u
#define DATALOG_E_NVM_MODE                  0x04u
#define DATALOG_E_RAMTST_MODE               0x05u
#define DATALOG_E_ROMTST_MODE               0x06u
#define DATALOG_E_IOHWAB_MODE               0x07u
#define DATALOG_E_ECUM_MODE                 0x08u
#define DATALOG_E_GENERIC_MODE              0x09u
#define DATALOG_E_COMM_CHANNEL_OUT_OF_RANGE 0x0au
#define DATALOG_E_PARAM_POINTER             0x0bu
#define DATALOG_E_GENERIC_MODE_OUT_OF_RANGE 0x0cu

/*
 * Bits for Log Data
 *
 * |------------------------------------------------------ |
 * | 31                                                  8 |
 * | ----------------------------------------------------- |
 * | Generic Mode                                          |
 * | Error                                                 |
 * | 24bit                                                 |
 * |------------------------------------------------------ |
 * |      7      |      6      |      5      |      4      |
 * | ----------- | ----------- | ----------- | ----------- |
 * | EcuM Mode   | IoHwAb Mode | RomTst Mode | RamTst Mode |
 * | Error       | Error       | Error       | Error       |
 * | 1bit        | 1bit        | 1bit        | 1bit        |
 * |------------------------------------------------------ |
 * |      3      |      2      |      1      |      0      |
 * | ----------- | ----------- | ----------- | ----------- |
 * | NvM Mode    | ComM Mode   | Wakeup      | Sleep       |
 * | Error       | Error       | Delayed     | Delayed     |
 * | 1bit        | 1bit        | 1bit        | 1bit        |
 * |------------------------------------------------------ |
 */
/* SLEEP state transition is blocked */
#define DATALOG_ERROR_SLEEP_DELAY           0x00000001u
/* RUN state transition after wakeup is blocked */
#define DATALOG_ERROR_WAKEUP_DELAY          0x00000002u
/* Requesting SLEEP while not in COMM_NO_COMMUNICATION */
#define DATALOG_ERROR_COMM_MODE             0x00000004u
/* Requesting SLEEP in the NvM Low Power Prevent state */
#define DATALOG_ERROR_NVM_MODE              0x00000008u
/* Requesting SLEEP in the RamTst Low Power Prevent state */
#define DATALOG_ERROR_RAMTST_MODE           0x00000010u
/* Requesting SLEEP in the RomTst Low Power Prevent state */
#define DATALOG_ERROR_ROMTST_MODE           0x00000020u
/* Requesting SLEEP in the IoHwAb Low Power Prevent state */
#define DATALOG_ERROR_IOHWAB_MODE           0x00000040u
/* Requesting SLEEP in the EcuM Low Power Prevent state */
#define DATALOG_ERROR_ECUM_MODE             0x00000080u
/* Requesting SLEEP in the user-configured state */
#define DATALOG_ERROR_GENERIC_MODE          0xFFFFFF00u

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/
/* This type indicates DataLog is initialized or not */
typedef enum
{
  DATALOG_INIT_NONE,      /* DataLog is not initialized */
  DATALOG_INIT_COMPLETED, /* DataLog is initialized */
} DataLog_InitStatusType;

/* This type indicates Sleep and Wakeup sequence */
typedef enum
{
  DATALOG_SEQ_INIT,          /* From Power On Reset to before ECU RUN */
  DATALOG_SEQ_SLEEP_REQ,     /* SLEEP was requested */
  DATALOG_SEQ_SLEEP_DELAYED, /* SLEEP was requested but not performed */
  DATALOG_SEQ_H2L,           /* SLEEP condition of BswM has been passed */
  DATALOG_SEQ_L2H,           /* Wakeup and getting out of SLEEP */
  DATALOG_SEQ_RUN_DELAYED,   /* Wakeup but state transition to RUN fail */
  DATALOG_SEQ_RUN,           /* Normal ECU RUN state */
} DataLog_SleepSeqType;

/* This type indicates EcuM Mode */
typedef enum
{
  DATALOG_ECUM_STARTUP,
  DATALOG_ECUM_STARTUP_ONE,
  DATALOG_ECUM_STARTUP_TWO,
  DATALOG_ECUM_STARTUP_THREE,
  DATALOG_ECUM_RUN,
  DATALOG_ECUM_POST_RUN,
  DATALOG_ECUM_SHUTDOWN,
  DATALOG_ECUM_PREP_SHUTDOWN,
  DATALOG_ECUM_SLEEP,
  DATALOG_ECUM_OFF,
  DATALOG_ECUM_RESET,
} DataLog_EcuMModeType;

typedef struct
{
  uint32 GenericMode;            /*
                                  * Sleep condition of generic status
                                  * - Bit position: Sleep Condition ID
                                  * - Value: 1 - PREVENT, 0 - ALLOW
                                  */
  uint32 ComMMode;               /*
                                  * ComM Mode status
                                  * - Bit position: Channel ID
                                  * - Value: 1 - FULL_COM or SILENT_COM, 0 - NO_COM
                                  */
  boolean LpAllowNvM;            /*
                                  * LowPowerAllow status of NvM
                                  * - Value: TRUE - ALLOW, FALSE - PREVENT
                                  */
  boolean LpAllowRamTst;         /*
                                  * LpAllowRamTst status of RamTst
                                  * - Value: TRUE - ALLOW, FALSE - PREVENT
                                  */
  boolean LpAllowRomTst;         /*
                                  * LpAllowRomTst status of RomTsts
                                  * - Value: TRUE - ALLOW, FALSE - PREVENT
                                  */
  boolean LpAllowIoHwAb;         /*
                                  * LpAllowIoHwAb status of IoHwAb
                                  * - Value: TRUE - ALLOW, FALSE - PREVENT
                                  */
  DataLog_EcuMModeType EcuMMode; /*
                                  * ECU state
                                  * - Value: DATALOG_ECUM_RUN - ALLOW,
                                  *          The others - PREVENT
                                  */
} DataLog_SleepConditionDataType;

typedef struct
{
  DataLog_SleepSeqType SleepSequence; /* Current Sleep and Wakeup sequence */
  EcuM_WakeupSourceType WakeupEvent;  /* Source of Wakeup Event */
  Mcu_ResetType ResetReason;          /* Reset Reason */
  boolean SleepOK;                    /* BswM SLEEP condition passed */
  boolean RunOK;                      /* ECU RUN mode status */
  uint32 ViolationGenericMode;        /* Generic condition violation */
  boolean ViolationComMMode;          /* ComM Mode condition violation */
  boolean ViolationNvMMode;           /* NvM condition violation */
  boolean ViolationRamTstMode;        /* RamTst condition violation */
  boolean ViolationRomTstMode;        /* RomTst condition violation */
  boolean ViolationIoHwAbMode;        /* IoHwAb condition violation */
  boolean ViolationEcuMMode;          /* EcuM condition violation */
} DataLog_DataType;

#endif /* DATALOG_TYPES_H */

/*******************************************************************************
**                PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                **
*******************************************************************************/

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
