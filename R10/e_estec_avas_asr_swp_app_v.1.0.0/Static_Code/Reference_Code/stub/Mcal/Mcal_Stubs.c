#include "Rte_Type.h"
#include "Mcal_Stubs.h"
#include "Os_Cfg.h"

/* Callouts for Port/PortGeneral/PortCalloutPortEnter */
void CalloutPortEnter(Port_PortType PortId)
{
  /* No operation */
}

/* Callouts for Port/PortGeneral/PortCalloutPortExit */
void CalloutPortExit(Port_PortType PortId)
{
  /* No operation */
}

/* Stub macro for xxxGetCoreIdFunction */
CoreIdType Mcal_GetCoreID(void)
{
  CoreIdType coreId = OS_CORE_ID_MASTER;

#if (OS_MULTICORE == STD_ON)
  coreId = GetCoreID();
#endif

  return coreId;
}
