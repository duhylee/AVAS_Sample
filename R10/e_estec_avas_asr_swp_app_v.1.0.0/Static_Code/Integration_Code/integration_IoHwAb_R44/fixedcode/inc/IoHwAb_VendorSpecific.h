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
**  SRC-MODULE: IoHwAb_VendorSpecific.h                                       **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR INTEGRATION IOHWAB                                    **
**                                                                            **
**  PURPOSE   : Macros and header files for Integration IoHwAb                **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: no                                           **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date          By               Description                       **
********************************************************************************
** 1.0.0     31-May-2024  YongEun.Lee       #CP44-8848, CP44-11821            **
*******************************************************************************/
#ifndef IOHWAB_VENDORSPECIFIC_H
#define IOHWAB_VENDORSPECIFIC_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "HwResource.h"
#if (HWRESOURCE_FAMILY(HWRESOURCE_TC33X) || HWRESOURCE_FAMILY(HWRESOURCE_TC36X) \
  || HWRESOURCE_FAMILY(HWRESOURCE_TC37X) || HWRESOURCE_FAMILY(HWRESOURCE_TC38X) \
  || HWRESOURCE_FAMILY(HWRESOURCE_TC39X))
#include "Icu_17_TimerIp.h"
#include "Pwm_17_GtmCcu6.h"
#endif

/*******************************************************************************
**                              Icu integration                               **
*******************************************************************************/

#if (HWRESOURCE_FAMILY(HWRESOURCE_TC33X) || HWRESOURCE_FAMILY(HWRESOURCE_TC36X) \
  || HWRESOURCE_FAMILY(HWRESOURCE_TC37X) || HWRESOURCE_FAMILY(HWRESOURCE_TC38X) \
  || HWRESOURCE_FAMILY(HWRESOURCE_TC39X))

#ifndef ICU_RISING_EDGE
#define ICU_RISING_EDGE ICU_17_TIMERIP_RISING_EDGE
#endif

#ifndef ICU_FALLING_EDGE
#define ICU_FALLING_EDGE ICU_17_TIMERIP_FALLING_EDGE
#endif

#ifndef ICU_BOTH_EDGES
#define ICU_BOTH_EDGES ICU_17_TIMERIP_BOTH_EDGES
#endif

#ifndef ICU_IDLE
#define ICU_IDLE ICU_17_TIMERIP_IDLE
#endif

#define ICU_AR_RELEASE_MAJOR_VERSION   (ICU_17_TIMERIP_AR_RELEASE_MAJOR_VERSION)

#define ICU_AR_RELEASE_MINOR_VERSION   (ICU_17_TIMERIP_AR_RELEASE_MINOR_VERSION)

#define ICU_AR_RELEASE_REVISION_VERSION   (ICU_17_TIMERIP_AR_RELEASE_REVISION_VERSION)

#ifndef Icu_DutyCycleType
#define Icu_DutyCycleType   Icu_17_TimerIp_DutyCycleType
#endif

#ifndef Icu_ValueType
#define Icu_ValueType   Icu_17_TimerIp_ValueType
#endif

#ifndef Icu_ActivationType
#define Icu_ActivationType   Icu_17_TimerIp_ActivationType
#endif

#ifndef Icu_EdgeNumberType
#define Icu_EdgeNumberType   Icu_17_TimerIp_EdgeNumberType
#endif

#ifndef Icu_InputStateType
#define Icu_InputStateType   Icu_17_TimerIp_InputStateType
#endif

#ifndef Icu_ChannelType
#define Icu_ChannelType   Icu_17_TimerIp_ChannelType
#endif

#ifndef Icu_IndexType
#define Icu_IndexType   Icu_17_TimerIp_IndexType
#endif

#endif

/*******************************************************************************
**                              Pwm integration                               **
*******************************************************************************/

#if (HWRESOURCE_FAMILY(HWRESOURCE_TC33X) || HWRESOURCE_FAMILY(HWRESOURCE_TC36X) \
  || HWRESOURCE_FAMILY(HWRESOURCE_TC37X) || HWRESOURCE_FAMILY(HWRESOURCE_TC38X) \
  || HWRESOURCE_FAMILY(HWRESOURCE_TC39X))

#ifndef PWM_LOW
#define PWM_LOW PWM_17_GTMCCU6_LOW
#endif

#define PWM_AR_RELEASE_MAJOR_VERSION   (PWM_17_GTMCCU6_AR_RELEASE_MAJOR_VERSION)

#define PWM_AR_RELEASE_MINOR_VERSION   (PWM_17_GTMCCU6_AR_RELEASE_MINOR_VERSION)

#define PWM_AR_RELEASE_REVISION_VERSION   (PWM_17_GTMCCU6_AR_RELEASE_REVISION_VERSION)

#ifndef PWM_FALLING_EDGE
#define PWM_FALLING_EDGE   2
#endif

#ifndef Pwm_ChannelType
#define Pwm_ChannelType   Pwm_17_GtmCcu6_ChannelType
#endif

#ifndef Pwm_PeriodType
#define Pwm_PeriodType   Pwm_17_GtmCcu6_PeriodType
#endif

#ifndef Pwm_OutputStateType
#define Pwm_OutputStateType   Pwm_17_GtmCcu6_OutputStateType
#endif

#ifndef PWM_RISING_EDGE
#define PWM_RISING_EDGE   1
#endif

#ifndef PWM_BOTH_EDGES
#define PWM_BOTH_EDGES   3
#endif

#ifndef Pwm_EdgeNotificationType
#define Pwm_EdgeNotificationType   uint8
#endif

#endif

#endif /* IOHWAB_VENDORSPECIFIC_H */
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
