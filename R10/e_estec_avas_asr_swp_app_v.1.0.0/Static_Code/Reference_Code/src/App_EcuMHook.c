/*******************************************************************************
**                            HYUNDAI MOTORS GROUP                            **
**                                                                            **
**                            All rights reserved                             **
**                                                                            **
**            You can NOT use this sample code for Product Release            **
*******************************************************************************/
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/

#include "EcuM.h"

/**** User can remove/edit this definition for other purpose **/
Std_ReturnType EcuM_UserHook_DeterminePbConfiguration(uint8* VariantIdx)
{
  *VariantIdx = 0x00;
  return E_OK;
}

void EcuM_UserHook_EnableWakeupSources(EcuM_WakeupSourceType wakeupSource)
{
  /* Set to Sleep Mode
   * 1. Disable notification
   * 2. Set to sleep
   * 3. Enable notification
   * */

  /*
   * CAN module
   */
}

void EcuM_UserHook_DisableWakeupSources(EcuM_WakeupSourceType wakeupSource)
{
  /* Set to Sleep Mode
   * 1. Disable notification
   * 2. Set to sleep
   * 3. Enable notification
   * */
}

void EcuM_UserHook_SetProgrammableInterrupts()
{
  /*
   * Do nothing
   */
}

void EcuM_UserHook_CheckValidation(EcuM_WakeupSourceType wakeupSource)
{
}

Std_ReturnType EcuM_UserHook_CheckRamHash()
{
  return E_OK;
}

void EcuM_UserHook_StartWakeupSources(EcuM_WakeupSourceType wakeupSource)
{

}

void EcuM_UserHook_StopWakeupSources(EcuM_WakeupSourceType wakeupSource)
{

}

void EcuM_UserHook_SleepActivity()
{

}

void EcuM_UserHook_GenerateRamHash()
{

}

void EcuM_UserHook_ErrorHook(uint16 reasion)
{
}

void EcuM_UserHook_LoopDetection()
{

}

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/

