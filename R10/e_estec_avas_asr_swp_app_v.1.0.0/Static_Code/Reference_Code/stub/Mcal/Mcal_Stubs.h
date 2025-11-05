#ifndef MCAL_STUBS_H
#define MCAL_STUBS_H

#include "Port_Cfg.h"
#include "Os_Definition.h"
#include "Os_Types.h"

/* Stub macro for xxxGetCoreIdFunction */
extern CoreIdType Mcal_GetCoreID(void);

/* Declaration of Callouts for Port/PortGeneral/PortCalloutPortEnter */
extern void CalloutPortEnter(Port_PortType PortId);
/* Declaration of Callouts for Port/PortGeneral/PortCalloutPortExit */
extern void CalloutPortExit(Port_PortType PortId);

#endif /* MCAL_STUBS_H */
