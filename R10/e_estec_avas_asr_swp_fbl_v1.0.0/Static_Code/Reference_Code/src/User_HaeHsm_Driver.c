#include "User_HaeHsm_Driver.h"
#include "Hsm_HostAPI.h"
#include "Hsm_HostAPI.h"
#include "Csm.h"
#include "Crypto_76_HaeModule.h"


extern boolean gCrypto_Init_Done;

extern void HSM_Crypto_Init( const Crypto_76_HaeModule_ConfigType* configPtr );
extern Std_ReturnType HSM_Crypto_KeyInit(void);
extern void HSM_Crypto_JobInit(void);

#ifdef HSM_MODE_ISR
  boolean debug_HSM_Irq = FALSE;

  ISR(Hsm_Isr_Vector_3_Cat2)
  {
    debug_HSM_Irq = TRUE;
    HSM_IrqHandler();
  }
#endif /* #ifdef HSM_MODE_ISR */

void User_HaeHsm_DriverInitialize(void)
{
	  Std_ReturnType LddRT;

	  if (LddRT == E_OK)
	  {
		LddRT = HSM_DriverInitialize();
	  }

	  if (LddRT != E_OK)
	  {
	    /*HSM initialize Fail*/
	  }
}
