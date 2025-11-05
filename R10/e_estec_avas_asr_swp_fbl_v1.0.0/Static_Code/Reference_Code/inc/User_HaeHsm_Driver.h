#include "Std_Types.h"
#include "Os_Definition.h"

// #define HSM_MODE_ISR

#ifdef HSM_MODE_ISR
  extern ISR(Hsm_Isr_Vector_3_Cat2);
#endif /* #ifdef HSM_MODE_ISR */

extern void User_HaeHsm_DriverInitialize(void);
