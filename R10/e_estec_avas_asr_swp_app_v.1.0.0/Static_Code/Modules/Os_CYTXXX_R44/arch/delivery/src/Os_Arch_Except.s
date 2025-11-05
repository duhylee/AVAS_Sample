;*****************************************************************************
;                                                                            ; 
;  (C) 2021 HYUNDAI AUTOEVER Corp.                                           ;
;  Confidential Proprietary Information. Distribution Limited.               ;
;  This source code is permitted to be used only in projects contracted      ;
;  with Hyundai Autoever, and any other use is prohibited.                   ;
;  If you use it for other purposes or change the source code,               ;
;  you may take legal responsibility.                                        ;
;  In this case, There is no warranty and technical support.                 ;
;                                                                            ;
;  SRC-MODULE: Os_Arch_Interrupt.c                                           ;
;                                                                            ;
;  TARGET    : CYTXXX                                                        ;
;                                                                            ;
;  PRODUCT   : AUTOSAR OS                                                    ;
;                                                                            ;
;  PURPOSE   : Provision of interrupt specific functionality                 ;
;                                                                            ;
;  PLATFORM DEPENDANT [yes/no]: Yes                                          ;
;                                                                            ;
;  TO BE CHANGED BY USER [yes/no]: No                                        ;
;                                                                            ;
;*****************************************************************************

;*****************************************************************************
;                      Revision History                                      
;***************************************************************************** 
; Revision  Date           By            Description                         
;*****************************************************************************
; 2.0.0     07-Mar-2025    HJKim         Jira    CP44-12057                   
; 1.0.0     25-Aug-2023    JHLim         JIRA #CP44-2010                   
;*****************************************************************************

;*****************************************************************************
;                      Include Section                                      
;*****************************************************************************
#define VAR_CHECK
#include "Os_PCfg.h"
#include "Os_Cfg.h"
#undef VAR_CHECK

#define STD_OFF     0
#define STD_ON      1

  ; exported symbols from this file
  .globl Os_GetFpscr
  .globl Os_SetFpscr
  .globl Os_ISRHandler
  .globl Os_SVCallHandler
  .globl Os_UnusedExceptionHandler
  .globl Os_FaultHandler
  .globl Os_RamExceptionHandler
  .globl Os_RomExceptionHandler
  .globl Os_NMIHandler
  .globl Os_DoContextSwitch
  .globl Os_GetSP
  .globl Os_GetMSP
  .globl Os_SetMSP
  .globl Os_GetPSP
  .globl Os_SetPSP
  .globl Os_IrqGetVectNumber
  .globl Os_GetCONTROL
  .globl Os_SetCONTROL
  .globl Os_GetPRIMASK
  .globl Os_GetFAULTMASK
  .globl Os_CallFuncKernelStack

  .globl Os_DoContextSwitch_ToCAT2 
  .globl Os_ReturnKernelStack
  .globl Os_SwitchCurrentContext
  .globl Os_LoadCurrentContext_NTISR
  .globl Os_ReturnNTISRKernelStack

  ; imported symbols into this file
  .globl Os_GucInKernel
  .globl Os_GulKernelSP
  .globl Os_CAT1_Least_Priority
  .globl Os_GaaISRTable
  .globl Os_GaaCat1ISRTable
  .globl Os_GpStaticTask
  .globl Os_GucSchedReq
  .globl Os_CAT1_ISR_Count
  .globl Os_CAT2_ISR_Count
  .globl Os_GaaSyscallTable
  .globl Os_GucNestingCAT1ISR
  .globl Os_GucNestingCAT2ISR    
  .globl Os_GulPeripheralSize    
  .globl Os_GddPeripheralSupport    
  .globl OS_COUNTER_ISRID
  .globl Os_CAT2ISRHandler
  .globl Os_ExitCAT2ISRHandler
  .globl Os_TrapHandler
  .globl Os_UnusedHandler
  .globl Os_CallBackNMInterrupt
  .globl Os_Dispatch
  .globl Os_CheckISR
  .globl Os_Trusted_Start_Indx

    .set CPUSS_CMx_INTn_STATUS         0x40200100   ; (x: 4, 7_0)
    .set MASK_SYSTEM_INT_VALID         0x80000000
    .set MASK_SYSTEM_INT_IDX           0x000003FF
    .set OS_IPR_LSB                    0x00000005
    
    .set EXCEPTION_NUM_SYSTICK         0xF
    .set CORE_ID_MASK                  0x0F00

;*****************************************************************************
;                      Functions                                      
;*****************************************************************************


;*******************************************************************************
;* Function Name        : Os_ISRHandler                                       **
;*                                                                            **
;* Service ID           : NA                                                  **
;*                                                                            **
;* Description          : This function is a wrapper function for CAT1/CAT2   **
;*                        interrupt handler                                   **
;*                                                                            **
;* Sync/Async           : NA                                                  **
;*                                                                            **
;* Re-entrancy          : Non Re-entrant                                      **
;*                                                                            **
;* Input Parameters     : None                                                **
;*                                                                            **
;* InOut parameter      : None                                                **
;*                                                                            **
;* Output Parameters    : None                                                **
;*                                                                            **
;* Return parameter     : void                                                **
;*                                                                            **
;* Preconditions        : None                                                **
;*                                                                            **
;* Remarks              : Global Variable(s)     :                            **
;*                        Os_GaaCat1ISRTable, Os_GaaISRTable,                 **
;*                        Os_CAT1_Least_Priority, Os_GucInKernel,             **
;*                        Os_GpStaticTask, OS_COUNTER_ISRID                   **
;*                                                                            **
;*                        Function(s) invoked    :                            **
;*                        None                                                **
;*******************************************************************************
    .section ".OS_TEXT_CODE"
    .text
    .align 4
    .thumb2
    .type Os_ISRHandler, $function

Os_ISRHandler:
    ; Disable Interrupt
    cpsid   f
    ;--------------------------------------------------------
    ; already a stack frame has been made (basic frame size: 0x20)
    ; {r0, r1, r2, r3, r12, lr(r14), ReturnAddress, xPSR} where msp/psp points to r0
    ;
    ; |         | <- old stack frame (msp/psp)
    ; |  xPSR   |
    ; |  return |
    ; |  lr     |
    ; |  r12    |
    ; |  r3     |
    ; |  r2     |
    ; |  r1     |
    ; |  r0     | <- new stack frame (msp/psp)
    ;--------------------------------------------------------
    tst        lr, #4                   ; context on PSP? (lr & 4)
    beq     _OSISR_SAVE_MSP_CTXT

_OSISR_SAVE_PSP_CTXT:
    ;--------------------------------------------------------
    ; save preempted task's context into psp stack frame
    ; save other registers
    ; {r4-r11, r12, EXEC_RETURN} where psp points to r4
    ;
    ; |         |
    ; |  xPSR   |
    ; |  return |
    ; |  lr     |
    ; |  r12    |
    ; |  r3     |
    ; |  r2     |
    ; |  r1     |
    ; |  r0     | <- old stack frame (psp), 'current' lr is 0xFFFFFFFD(EXEC_RETURN)
    ; |  lr     |
    ; |  r12    |
    ; |  r11    |
    ; |  r10    |
    ; |  r9     |
    ; |  r8     |
    ; |  r7     |
    ; |  r6     |
    ; |  r5     |
    ; |  r4     | <- new stack frame (psp)
    ; #if (OS_FPU_SUPPORT == STD_ON)
    ; |  dummy  |
    ; |  FPSCR  |
    ; |  d15    |
    ; |  d14    |
    ; |  d13    |
    ; |  d12    |
    ; |  d11    |
    ; |  d10    |
    ; |  d9     |
    ; |  d8     |
    ; |  d7     |
    ; |  d6     |
    ; |  d5     |
    ; |  d4     |
    ; |  d3     |
    ; |  d2     |
    ; |  d1     |
    ; |  d0     | <- new stack frame (psp)
    ; #endif /* if (OS_FPU_SUPPORT == STD_ON) */
    ;--------------------------------------------------------
    mrs     r0,  psp
    mov     r12, r0
    add     r12, r12, #32               ; for making stack frame on dispatching
    stmfd   r0!, {r4-r11, r12, lr}      ; save {EXEC_RETURN, psp, r11-r4} psp->r4
    .if (OS_FPU_SUPPORT == STD_ON)
    sub     r0, r0, #4                  ; skip dummy
    sub     r0, r0, #4
    vmrs    r1, fpscr                   ; Get FPSCR
    str     r1, [r0]                    ; Push FPSCR to stack
    vstmfd  r0!, {d0-d15}               ; Store VFP double-precision registers
    .endif
    msr     psp, r0

    ;--------------------------------------------------------
    ; save preempted task's context into structure
    ;--------------------------------------------------------
    ldr     r2, _PtrGucNestingCAT1ISR   ; check Nesting CAT1
    .if (OS_MULTICORE == STD_ON)
    push    {lr, r10}
    bl      Os_GetCoreId                 ; store index to r10
    add     r2, r2, r10
    pop     {lr, r10}
    .endif
    ldrb    r2, [r2]
    cmp     r2, #0
    bne     _OSISR_VALIDATE_AND_DECIDE_CATEGORY
  
    ldr     r2, _PtrGpOsStaticTask      ; address of GpOsStaticTask
    .if (OS_MULTICORE == STD_ON)
    push    {lr, r9, r10}
    bl      Os_GetCoreId                 ; store index to r10
    mov     r9, #0x4
    mul     r9, r10, r9
    add     r2, r2, r9
    pop     {lr, r9, r10}
    .endif
    ldr     r2, [r2]                    ; GpOsStaticTask
    ldr     r2, [r2]                    ; GpOsStaticTask->pContext
    .if (OS_FPU_SUPPORT == STD_ON)
    vstmea  r2!, {d0-d15}               ; save {d0-d15} to GpOsStaticTask->pContext
    str     r1, [r2]                    ; save FPSCR
    add     r2, r2, #4
    add     r2, r2, #4                  ; skip dummy
    .endif    
    stmea   r2!, {r4-r11, r12, lr}      ; save {r4-r11, psp, EXEC_RETURN} psp points to GpOsStaticTask->pContext
    .if (OS_FPU_SUPPORT == STD_ON)
    add     r0, r0, #176
    .else
    add     r0, r0, #40
    .endif
    ldmfd   r0, {r4-r11}                ; load stackframe into registers
    stmea   r2, {r4-r11}                ; save {r0, r1, r2, r3, r12, lr(r14), pc, xpsr} to GpOsStaticTask->pContext

    mov     r4, #0                      ; check if interrupt is occurs on interrupt entry
    b       _OSISR_CHECK_SWITCH_KSTACK

_OSISR_SAVE_MSP_CTXT:
    ;--------------------------------------------------------
    ; save other registers of handler mode
    ; {EXEC_RETURN, msp, r11-r4} msp->r4
    ;
    ; |         |
    ; |  xPSR   |
    ; |  return |
    ; |  lr     |
    ; |  r12    |
    ; |  r3     |
    ; |  r2     |
    ; |  r1     |
    ; |  r0     | <- old stack frame (msp), 'current' lr is 0xFFFFFFF1(EXEC_RETURN)
    ; |  lr     |
    ; |  sp     |
    ; |  r11    |
    ; |  r10    |
    ; |  r9     |
    ; |  r8     |
    ; |  r7     |
    ; |  r6     |
    ; |  r5     |
    ; |  r4     | <- new stack frame (msp)
    ; #if (OS_FPU_SUPPORT == STD_ON)
    ; |  dummy  |
    ; |  FPSCR  |
    ; |  d15    |
    ; |  d14    |
    ; |  d13    |
    ; |  d12    |
    ; |  d11    |
    ; |  d10    |
    ; |  d9     |
    ; |  d8     |
    ; |  d7     |
    ; |  d6     |
    ; |  d5     |
    ; |  d4     |
    ; |  d3     |
    ; |  d2     |
    ; |  d1     |
    ; |  d0     | <- new stack frame (psp)
    ; #endif /* if (OS_FPU_SUPPORT == STD_ON) */
    ;--------------------------------------------------------
    add     r0, sp, #24                      ; lr of old stack frame(return address)
    mov     r12, sp
    add     r12, r12, #32               ; for making stack frame on dispatching
    stmfd   sp!, {r4-r11, r12, lr}      ; decending store lr(r14),sp,r11,...,r4
    .if (OS_FPU_SUPPORT == STD_ON)
    sub     sp, sp, #4                  ; skip dummy
    sub     sp, sp, #4
    vmrs    r1, fpscr                   ; Get FPSCR
    str     r1, [sp]                    ; Push FPSCR to stack
    vstmfd  sp!, {d0-d15}               ; Store VFP double-precision registers
    .endif
    ;--------------------------------------------------------
    ; check if cat1 is nested
    ;--------------------------------------------------------
    ldr     r2, _PtrGucNestingCAT1ISR   ; check Nesting CAT1
    .if (OS_MULTICORE == STD_ON)
    push    {lr, r10}
    bl      Os_GetCoreId ; store index to r10
    add     r2, r2, r10
    pop     {lr, r10}
    .endif
    ldrb    r2, [r2]
    cmp     r2, #0
    bne     _OSISR_VALIDATE_AND_DECIDE_CATEGORY

    ;--------------------------------------------------------
    ; check if interrupt is occurs on interrupt entry
    ;--------------------------------------------------------
    mov     r4, #0
    ldr     r0, [r0]
    mov     r1, #Os_ISRHandler
    cmp     r1, r0
    beq     _OSISR_INTERRUPT_ON_ENTRY

    ;--------------------------------------------------------
    ; save preempted task's context into structure
    ;--------------------------------------------------------
    mov     r1, r4                      ; save r4
    mov     r0, sp    
    ldr     r2, _PtrGpOsStaticTask

    .if (OS_MULTICORE == STD_ON)
    push    {lr, r9, r10}
    bl      Os_GetCoreId ; store index to r10
    mov     r9, #0x4
    mul     r9, r10, r9
    add     r2, r2, r9
    pop     {lr, r9, r10}
    .endif
    ldr     r2, [r2]
    ldr     r2, [r2]
    .if (OS_FPU_SUPPORT == STD_ON)
    push    {r3}
    vstmea  r2!, {d0-d15}               ; save {d0-d15}
    vmrs    r3, fpscr                   ; Get FPSCR
    str     r3, [r2]                    ; save FPSCR
    add     r2, r2, #4
    add     r2, r2, #4                  ; skip dummy
    pop     {r3}
    .endif
    stmea   r2!, {r4-r11, r12, lr}      ; save {r4-r11, psp, EXEC_RETURN} psp points to r4
    .if (OS_FPU_SUPPORT == STD_ON)
    add     r0, r0, #176
    .else
    add     r0, r0, #40
    .endif
    ldmfd   r0, {r4-r11}                ; load stackframe into registers
    stmea   r2, {r4-r11}                ; save {r0, r1, r2, r3, r12, lr(r14), pc, xpsr}

    mov     r4, r1                      ; restore r4
    b       _OSISR_CHECK_SWITCH_KSTACK

_OSISR_INTERRUPT_ON_ENTRY:
    ;--------------------------------------------------------
    ; interrupt occurs on entry
    ;--------------------------------------------------------
    mov     r4, #1

    ldr     r0, _PtrOsGulPSP
     .if (OS_MULTICORE == STD_ON)
    push    {lr, r9, r10}
    bl      Os_GetCoreId ; store index to r10
    mov     r9, #0x4
    mul     r9, r10, r9
    add     r0, r0, r9
    pop     {lr, r9, r10}
    .endif   
    mrs     r1, psp
    str     r1, [r0]

    ldr     r0, _PtrOsGulMSP
    .if (OS_MULTICORE == STD_ON)
    push    {lr, r9, r10}
    bl      Os_GetCoreId ; store index to r10
    mov     r9, #0x4
    mul     r9, r10, r9
    add     r0, r0, r9
    pop     {lr, r9, r10}
    .endif   
    mrs     r1, msp
    str     r1, [r0]

_OSISR_CHECK_SWITCH_KSTACK:
    ; Switch to Kernel Stack or not
    ; 1) Task, <occurs ISR> => Switch
    ;    - Os_GucOsInKernel == 0, Os_GucOsInIsrStack == 0
    ; 2) CAT2 ISR, <occurs higher priority ISR> => Switch
    ;    - Os_GucOsInKernel == 0, Os_GucOsInIsrStack > 0
    ; 3) CAT1 ISR, <occurs higher priority CAT1 ISR> => no Switch
    ; 4) CAT2ISR preempted by higher interrupt between Os_ISRHandler and "cpsid f"
    ;   4-1)if Os_GucNestingCAT2ISR == 1 => MSP points user stack(CAT2ISR User Handler) Switch
    ;   4-2)if Os_GucNestingCAT2ISR == 0 => MSP points Kernel stack(Task) No Switch

    ; Os_GucNestingCAT2ISR[0] == 0, skip to change to kernel stack
    ldr     r0, _PtrGucNestingCAT2ISR   ; CAT2 ISR

    .if (OS_MULTICORE == STD_ON)
    push    {lr, r10}
    bl      Os_GetCoreId ; store index to r10
    add     r0, r0, r10
    pop     {lr, r10}
    .endif

    ldrb    r0, [r0]
    cmp     r0, #0
    beq     _OSISR_VALIDATE_AND_DECIDE_CATEGORY

    ; Change to kernel stack from CAT2 ISR stack
    ldr     r0, _PtrGulInKernelSP

    .if (OS_MULTICORE == STD_ON)
    push    {lr, r9, r10}
    bl      Os_GetCoreId ; store index to r10
    mov     r9, #4
    mul     r9, r9, r10
    add     r0, r0, r9
    pop     {lr, r9, r10}
    .endif

    ldr     r0, [r0]
    str     sp, [r0, #-4]               ; store the CAT2 ISR's current sp
    sub     r0, r0, #4
    mov     sp, r0


    ;------------------------------------------------
    ; thread mode stack frame & context save are completed
    ; handler mode stack frame are completed
    ;------------------------------------------------
_OSISR_VALIDATE_AND_DECIDE_CATEGORY:
    mrs     r0, ipsr                    ; get isr vector number

    cmp     r0, EXCEPTION_NUM_SYSTICK   ; if (r0 == EXCEPTION_NUM_SYSTICK)
    beq     _OSISR_RUN_COUNTER          ;   goto _OSISR_RUN_COUNTER

    ldr     r1, _PtrGulIntPrioReg
    add     r1, r1, r0
    ldrb    r1, [r1]                    ; nvic_ipr = 0xE000E400 each with 8-bit(1-byte)
    lsr     r1, r1, OS_IPR_LSB          ; logical shift right by 5-bit (See TV-II TRM 12.Interrupt 12. IPR Bits)

    ; r1 = priority
    ; if (CPUSS_CMx_INTn_STATUS[priority].SYSTEM_INT_VALID == TRUE) 
    ;   IsrId = Os_GaaISRTable[CPUSS_CMx_INTn_STATUS[priority].SYSTEM_INT_IDX]
    ; else
    ;   goto _OSISR_RESTORE_CTXT
    ;
    ;CPUSS_CM7_0_SYSTEM_INT_CTL0 : 0x4020A000
    ;CPUSS_CM7_1_SYSTEM_INT_CTL0 : 0x4020C000
    ;CPUSS_CM7_2_SYSTEM_INT_CTL0 : 0x4020D000
    ;CPUSS_CM7_3_SYSTEM_INT_CTL0 : 0x4020E000
    ;CPUSS_CM7_0_INTn_STATUS : 0x40200100, 4, 8, ..1C
    ;CPUSS_CM7_1_INTn_STATUS : 0x40200500, 4, 8, ..1C
    ;CPUSS_CM7_2_INTn_STATUS : 0x40200900, 4, 8, ..1C
    ;CPUSS_CM7_3_INTn_STATUS : 0x40200D00, 4, 8, ..1C

    lsl     r3, r1, #2                  ; r3 = priority * 4 (4byte address offset)
    ldr     r2, =CPUSS_CMx_INTn_STATUS  ; r2 = CPUSS_CMx_INTn_STATUS

    .if (OS_MULTICORE == STD_ON)
    push    {lr, r9, r10}
    bl      Os_GetCoreId ; store index to r10
    mov     r9, #0x400 ; CPUSS_CM7_n_INTn_STATUS (n = 0x400. ex : 0x40200100, 0x40200500.... )
    mul     r9, r10, r9
    add     r2, r2, r9 ; Select CPUSS_CM7_0/1/2/3_INT_STATUS0 based on current core ID
    pop     {lr, r9, r10}
    .endif

    ldr     r0, [r2, r3]                ; r0 = *(CPUSS_CMx_INTn_STATUS + (priority * 4))
    tst     r0, MASK_SYSTEM_INT_VALID   ; if ((r0 & MASK_SYSTEM_INT_VALID) == 0)
    beq     _OSISR_HANDLE_INVALID_ISR
    mov     r2, MASK_SYSTEM_INT_IDX     ; r2 = MASK_SYSTEM_INT_IDX
    ands    r3, r0, r2                  ; SYSTEM_INT_IDX(r3) = r0 & MASK_OF_SYSTEM_INT_IDX
    ldr     r2, _PtrGaaOsIsrTable       ; get value in the _PtrOsIsrTable -> address
    lsl     r3, r3, #1                  ; r3 = SYSTEM_INT_IDX * 2 (2byte address offset)
    ldrh    r0, [r2, r3]                ; get 2-byte value(IsrId) from Os_GaaISRTable

    ldr     r2, _PtrGusOsCat1Priority   ; get value in the _PtrOsCat1Priority -> address
    ldrh    r2, [r2]                    ; load with 16-bit, currently the value is 0
    cmp     r1, r2
    bgt     _OSISR_RUN_CAT2             ; if r1 > r2, then this interrupt is CAT2 interrupt

_OSISR_RUN_CAT1:
    ; Get CAT1 ISR's function pointer
    ldr     r1, _PtrFuncOsCat1IsrTable
    lsl     r0, r0, #2                  ; IsrId x 4 (r0 already setup above)
    ldr     r2, [r1, r0]                ; get handler pointer from Os_GaaCat1ISRTable

    ;------------------------------------------------
    ;Increment in CAT1 Isr
    ldr     r1, _PtrGucInCat1Isr          ; get value in the _PtrGucInCat1Isr -> address
    ldrb    r0, [r1]
    add     r0, r0, #1
    strb    r0, [r1]
    ;------------------------------------------------
    ; Os_GucInKernel[0]++
    ldr     r1, _PtrGucOsInKernel       ; _PtrGucOsInKernel[0]=C0, _PtrGucOsInKernel[1]=C1

    .if (OS_MULTICORE == STD_ON)
    push    {lr, r10}
    bl      Os_GetCoreId ; store index to r10
    add     r1, r1, r10
    pop     {lr, r10}
    .endif

    ldrb    r0, [r1]
    add     r0, r0, #1
    strb    r0, [r1]

    ; Os_GucNestingCAT1ISR[0]++
    ldr     r1, _PtrGucNestingCAT1ISR
    .if (OS_MULTICORE == STD_ON)
    push    {lr, r10}
    bl      Os_GetCoreId ; store index to r10
    add     r1, r1, r10
    pop     {lr, r10}
    .endif
    ldrb    r0, [r1]
    add     r0, r0, #1
    strb    r0, [r1]

    ; call Cat1 Handler,  ("returns" to exit func)
    push    {lr, r10}                   ; r10 is just for preventing compile warning
    mov     lr, r2
    ; Enable Interrupt
    cpsie   f
    blx     lr
    ; Disable Interrupt
    cpsid   f
    pop     {lr, r10}

    ; Os_GucNestingCAT1ISR[0]--
    ldr     r1, _PtrGucNestingCAT1ISR
    .if (OS_MULTICORE == STD_ON)
    push    {lr, r10}
    bl      Os_GetCoreId ; store index to r10
    add     r1, r1, r10
    pop     {lr, r10}
    .endif
    ldrb    r0, [r1]
    add     r0, r0, #-1
    strb    r0, [r1]

    ; Os_GucInKernel[0]--
    ldr     r1, _PtrGucOsInKernel       ; _PtrGucOsInKernel[0]=C0, _PtrGucOsInKernel[1]=C1
    .if (OS_MULTICORE == STD_ON)
    push    {lr, r10}
    bl      Os_GetCoreId ; store index to r10
    add     r1, r1, r10
    pop     {lr, r10}
    .endif
    ldrb    r0, [r1]
    add     r0, r0, #-1
    strb    r0, [r1]

    ;Decrement in CAT1 Isr
    ldr     r1, _PtrGucInCat1Isr          ; get value in the _PtrGucInCat1Isr -> address
    ldrb    r0, [r1]
    add     r0, r0, #-1
    strb    r0, [r1]

    ;Clear CAT1 Isr
    ldr     r1, _PtrGusLastCat1IsrNumber  ; get value in the _PtrGusLastCat1IsrNumber -> address
    mov     r0, #0                        ; get isr vector number
    strh    r0, [r1]                      ; Store to Os_GusLastCat1IsrNumber

    push    {lr}                          ; r10 is just for preventing compile warning
    ldr     lr,_PtrFunOs_EnableBudgetTimer
    ;store SP to _PtrOsGulSaveSp
    ldr     r1, _PtrOsGulSaveSp

    .if (OS_MULTICORE == STD_ON)
    push    {lr, r9, r10}
    bl      Os_GetCoreId ; store index to r10
    mov     r9, #0x4
    mul     r9, r9, r10
    add     r1, r1, r9
    pop     {lr, r9, r10}
    .endif   
     
    str     sp,[r1]
    blx     lr                                ; with CAT2's ID r0
    pop     {lr}
    
    b      _OSISR_RESTORE_CTXT

_OSISR_RUN_COUNTER:
    ldr     r1, _PtrOsGulCounterIsrId      ; r1 = &OS_COUNTER_ISRID

    .if (OS_MULTICORE == STD_ON)
    push    {lr, r9, r10}
    bl      Os_GetCoreId ; store index to r10
    mov     r9, #0x4
    mul     r9, r9, r10
    add     r1, r1, r9
    ldr     r0, [r1]                    ; r0 = *r1
    pop     {lr, r9, r10}

    .else
    ldr     r0, [r1]                    ; r0 = *r1
    .endif


_OSISR_RUN_CAT2:
    cmp     r4, #0                      ; Nested?
    beq    _OSISR_RUN_CAT2_HANDLER 

_OSISR_RUN_CAT2_NESTED:
    ; Update Os_GpStaticTask -> SP when interrupt occurs on entry
    ldr     r2, _PtrGpOsStaticTask ; GpOsStaticTask 
    .if (OS_MULTICORE == STD_ON)
    push    {lr, r9, r10}
    bl      Os_GetCoreId ; store index to r10
    mov     r9, #0x4
    mul     r9, r10, r9
    add     r2, r2, r9
    pop     {lr, r9, r10}
    .endif
    ldr     r2, [r2] ;GpOsStaticTask[CoreId]
    ldr     r2, [r2] ;GpOsStaticTask[CoreId]->pContext  

    ldr     r11, _PtrGucNestingCAT2ISR   ; CAT2 ISR
    .if (OS_MULTICORE == STD_ON)
    push    {lr, r10}
    bl      Os_GetCoreId
    add     r11, r11, r10
    pop     {lr, r10}
    .endif
    ldrb    r11, [r11]
    cmp     r11, #0
    bne     _OSISR_SAVE_MSP_ON_GPSTATICTASK
  
_OSISR_SAVE_PSP_ON_GPSTATICTASK:      ; Os_GucNestingCAT2ISR == 0
    mrs     r12, psp
    b       _OSISR_SAVE_STACK_UPDATE
_OSISR_SAVE_MSP_ON_GPSTATICTASK:      ; Os_GucNestingCAT2ISR != 0
    ldr     r11, _PtrOsGulMSP
    .if (OS_MULTICORE == STD_ON)
    push    {lr, r9, r10}
    bl      Os_GetCoreId
    mov     r9, #4
    mul     r9, r10, r9
    add     r11, r11, r9
    pop     {lr, r9, r10}
    .endif
    ldr     r11, [r11]
    mov     r12, r11
    b       _OSISR_SAVE_STACK_UPDATE

_OSISR_SAVE_STACK_UPDATE:
    .if (OS_FPU_SUPPORT == STD_ON)
    add     r12, r12, #208
    add     r2, r2,  #168 ; sp(dst)
    str     r12, [r2] 
    .else
    add     r12, r12, #72
    add     r2, r2,  #32 ; sp(dst)
    str     r12, [r2] 
    .endif

_OSISR_RUN_CAT2_HANDLER:
    mov     r1, r4                      ; interrupt occurs on entry (before 'cpsid f')?
    push    {lr, r10}                   ; r10 is just for preventing compile warning
    bl      Os_CAT2ISRHandler           ; with CAT2's ID r0
    pop     {lr, r10}
    ;------------------------------------------------
    
    ;clear  _PtrOsSchedReq
    ;Os_CAT2ISRHandler return value (r0) is used instead of OsSchedReq 
    ldr     r1, _PtrOsSchedReq

    .if (OS_MULTICORE == STD_ON)
    push    {lr, r10}
    bl      Os_GetCoreId ; store index to r10
    add     r1, r1, r10
    pop     {lr, r10}
    .endif
    mov     r2, #0
    strb    r2, [r1]

_OSISR_CLEAR_NVIC_PENDING:
    ldr     r5, =#0x000000ff
    ldr     r6, _PtrGulIntClearPendReg
    str     r5, [r6]
;------------------------------------------------
    ; if context-switch in CAT2 ISR is necessary, do dispatch
    ; else goto _OS_RESTORE_RETURN
    cmp     r0, #0                      ; r0 - 0
    beq     _OSISR_RESTORE_CTXT
    ldr     lr, _PtrFuncOsDispatch
    bx      lr                          ; no return

_OSISR_HANDLE_INVALID_ISR:
    cmp     r4, #0                      ; Nested on entry?
    bne     _OSISR_RESTORE_CTXT

    ldr     r1, _PtrGucNestingCAT1ISR   ; CAT1 ISR
    ldr     r2, _PtrGucNestingCAT2ISR   ; CAT2 ISR
    .if (OS_MULTICORE == STD_ON)
    push    {lr, r10}
    bl      Os_GetCoreId ; store index to r10
    add     r1, r1, r10
    add     r2, r2, r10
    pop     {lr, r10}
    .endif
    ldrb    r1, [r1]
    cmp     r1, #0                      ; CAT1 Nested?
    bne     _OSISR_RESTORE_CTXT
    ldrb    r2, [r2]
    cmp     r2, #0                      ; CAT2 Nested?
    bne     _OSISR_RESTORE_CTXT

    ldr     r1, _PtrGpOsLinkTask        ; address of GpOsLinkTask
    ldr     r2, _PtrGpOsStaticTask      ; address of GpOsStaticTask
    .if (OS_MULTICORE == STD_ON)
    push    {lr, r9, r10}
    bl      Os_GetCoreId                 ; store index to r10
    mov     r9, #0x4
    mul     r9, r10, r9
    add     r1, r1, r9
    add     r2, r2, r9
    pop     {lr, r9, r10}
    .endif
    ldr     r1, [r1]                    ; GpOsLinkTask
    ldr     r2, [r2]                    ; GpOsStaticTask
    ldr     r2, [r2, #8]                ; GpOsStaticTask -> pLinkTask
    cmp     r1, r2                      ; GpOsStaticTask == GpOsLinkTask ?
    beq     _OSISR_RESTORE_CTXT
    ldr     lr, _PtrFuncOsDispatch      ; GpOsStaticTask != GpOsLinkTask, Os_Dispatch()
    bx      lr                          ; no return

_OSISR_RESTORE_CTXT:
    ; further optimization issues - late-arriving, tail-chaining
    tst     lr, #4                   ; context on PSP? (lr & 4)
    beq     _OSISR_RESTORE_MSP_CTXT

    ; pop-up manually saved thread mode stack frame
    mrs     r0,  psp
    .if (OS_FPU_SUPPORT == STD_ON)
    vldmfd  r0!, {d0-d15}               ; reload VFP double-precision registers
    ldr     r1, [r0]                    ; reload FPSCR
    vmsr    fpscr, r1
    add     r0, r0, #4
    add     r0, r0, #4                  ; skip dummy
    .endif
    ldmfd   r0!, {r4-r11, r12, lr}      ; reload SP->r12, discard it

    msr     psp, r0
    dsb
    isb
    bx      lr

_OSISR_RESTORE_MSP_CTXT:
    ; Os_GucNestingCAT1ISR[0] != 0, restore from kernel stack
    ldr     r0, _PtrGucNestingCAT1ISR   ; CAT1 ISR

    .if (OS_MULTICORE == STD_ON)
    push    {lr, r10}
    bl      Os_GetCoreId ; store index to r10
    add     r0, r0, r10
    pop     {lr, r10}
    .endif

    ldrb    r0, [r0]
    cmp     r0, #0
    bne     _OSISR_RESTORE_FROM_CURRENT_STACK

    ; Os_GucNestingCAT2ISR[0] == 0, restore from kernel stack
    ldr     r0, _PtrGucNestingCAT2ISR   ; CAT2 ISR

    .if (OS_MULTICORE == STD_ON)
    push    {lr, r10}
    bl      Os_GetCoreId ; store index to r10
    add     r0, r0, r10
    pop     {lr, r10}
    .endif

    ldrb    r0, [r0]
    cmp     r0, #0
    beq     _OSISR_RESTORE_FROM_CURRENT_STACK

    ; Change Stack to the original ISR'S
    ldr     r0, [sp]
    mov     sp, r0

_OSISR_RESTORE_FROM_CURRENT_STACK:
    ; pop-up manually saveed handler mode stack frame
    .if (OS_FPU_SUPPORT == STD_ON)
    vldmfd  sp!, {d0-d15}               ; reload VFP double-precision registers
    ldr     r1, [sp]                    ; reload FPSCR
    vmsr    fpscr, r1                   ; reload FPSCR
    add     sp, sp, #4
    add     sp, sp, #4                  ; skip dummy
    .endif
    ldmfd   sp!, {r4-r11, r12, lr}      ; reload SP->r12, and it will be discarded when exception returns

    dsb
    isb
    bx      lr                          ; return to pre-interrupt context

    .endf Os_ISRHandler                 ; end of Os_ISRHandler

;*******************************************************************************
;* Function Name        : Os_DoContextSwitch_ToCAT2                           **
;*                                                                            **
;* Service ID           : NA                                                  **
;*                                                                            **
;* Description          : This function is called to handle EXC_Return in     **
;*                        _PtrFun_Os_CAT2ISRHandler                           **
;*                                                                            **
;* Sync/Async           : NA                                                  **
;*                                                                            **
;* Re-entrancy          : Non Re-entrant                                      **
;*                                                                            **
;* Input Parameters     : None                                                **
;*                                                                            **
;* InOut parameter      : None                                                **
;*                                                                            **
;* Output Parameters    : None                                                **
;*                                                                            **
;* Return parameter     : void                                                **
;*                                                                            **
;* Preconditions        : None                                                **
;*                                                                            **
;* Remarks              : Global Variable(s)     :                            **
;*                        _PtrOsGulSaveSp                                     **
;*                                                                            **
;*                        Function(s) invoked    :                            **
;*                        Os_KernXXX (OS System Call API)                     **
;*******************************************************************************

.section ".OS_TEXT_CODE"
    .text
    .align 4
    .thumb2
    .type Os_DoContextSwitch_ToCAT2, $function
Os_DoContextSwitch_ToCAT2:

    ldr     r1, _PtrOsGulSaveSp

    .if (OS_MULTICORE == STD_ON)
    push    {lr, r9, r10}
    bl      Os_GetCoreId ; store index to r10
    mov     r9, #0x4
    mul     r9, r9, r10
    add     r1, r1, r9
    pop     {lr, r9, r10}
    .endif

    ldr     sp, [r1]
    pop     {lr}
    ldr     r0, [sp]
    mov     sp, r0

    ; pop-up manually saved handler mode stack frame
    ldmfd   sp!, {r4-r11, r12, lr}   ; reload SP->r12, and it will be discarded when exception returns
    mov     r0, sp
    add     r9, r0, #24              ; point to the PC
    ldr     r1, _PtrFun_Os_ExitCAT2ISRHandler ; Take Os_CAT2ISRHandler funtion address
    str     r1, [r9]                 ; Change PC to enter Os_CAT2ISRHandler
    bx      lr                          ; return to Os_CAT2ISRHandler
.endf Os_DoContextSwitch_ToCAT2
; Label Address

.align 4

_PtrGaaOsIsrTable:         .word   Os_GaaISRTable ; 16-bit array
_PtrGucOsInKernel:         .word   Os_GucInKernel
_PtrFuncOsDispatch:        .word   Os_Dispatch
_PtrGulIntPrioReg:         .word   (0xE000E400 - 0x10) ; Interrupt Priority Registers
_PtrGulIntClearPendReg:    .word   (0xE000E280) ; Interrupt Clear-Pending Registers
_PtrGulInKernelSP:         .word   Os_GulKernelSP
_PtrGulInKernelSPBase:     .word   Os_GulKernelSPBase
_PtrGusLastCat1IsrNumber:  .word   Os_GusLastCat1IsrNumber
_PtrGucInCat1Isr:          .word   Os_GucInCat1Isr
_PtrGucKillCAT2ISR:        .word   Os_GucKillCAT2ISR
_PtrGusOsCat1Priority:     .word   Os_CAT1_Least_Priority
_PtrFuncOsCat1IsrTable:    .word   Os_GaaCat1ISRTable
_PtrGucNestingCAT1ISR:     .word   Os_GucNestingCAT1ISR
_PtrFun_Os_CAT2ISRHandler: .word   Os_CAT2ISRHandler
_PtrFun_Os_ExitCAT2ISRHandler: .word   Os_ExitCAT2ISRHandler

_PtrOsGulSaveSp:             .word   Os_GulSaveSp
_PtrOsGulSaveSp_NTISR:       .word   Os_GulSaveSp_NTISR
_PtrOsGulSaveLR:             .word   Os_GulSaveLR
_PtrOsGulSaveLR_NTISR:       .word   Os_GulSaveLR_NTISR
_ptrOsGulSavesvcSp:          .word   Os_GulSavesvcSp
_PtrFunOs_EnableBudgetTimer: .word   Os_EnableBudgetTimer
_PtrGucNestingCAT2ISR:       .word   Os_GucNestingCAT2ISR
_PtrOsGulCounterIsrId:       .word   OS_COUNTER_ISRID
_PtrOsGulPSP:                .word   Os_GulPSP
_PtrOsGulMSP:                .word   Os_GulMSP

;*******************************************************************************
;* Function Name        : Os_SVCallHandler                                    **
;*                                                                            **
;* Service ID           : NA                                                  **
;*                                                                            **
;* Description          : This function is called to handle system call       **
;*                                                                            **
;* Sync/Async           : NA                                                  **
;*                                                                            **
;* Re-entrancy          : Non Re-entrant                                      **
;*                                                                            **
;* Input Parameters     : r0 - parameter1                                     **
;*                        r1 - parameter2                                     **
;*                        r2 - parameter3                                     **
;*                                                                            **
;* InOut parameter      : None                                                **
;*                                                                            **
;* Output Parameters    : None                                                **
;*                                                                            **
;* Return parameter     : void                                                **
;*                                                                            **
;* Preconditions        : None                                                **
;*                                                                            **
;* Remarks              : Global Variable(s)     :                            **
;*                        Os_GulKernelSP, Os_GpStaticTask                     **
;*                        Os_GucInKernel, Os_GucSchedReq, Os_GaaSyscallTable  **
;*                                                                            **
;*                        Function(s) invoked    :                            **
;*                        Os_KernXXX (OS System Call API)                     **
;*******************************************************************************
    .section ".OS_TEXT_CODE"
    .text
    .align 4
    .thumb2
    .type Os_SVCallHandler, $function

Os_SVCallHandler:

    ; Disable Interrupt
    cpsid   f

    ;--------------------------------------------------------
    ; already a stack frame has been made
    ; {r0, r1, r2, r3, r12, lr(r14), pc, xpsr} where psp -> r0
    ;--------------------------------------------------------

    ; context on PSP? (lr & 4)
    tst     lr, #4
    beq     _OSSVC_SAVE_MSP_CTXT

    ; save psp to r3
    mrs     r3,  psp
    mov     r2,  r3                     ; save r2 to EXEC_RETURN's address
    ;--------------------------------------------------------
    ; save preempted task's context into stack frame
    ; save other registers
    ; {EXEC_RETURN, sp, r11-r4} psp->r4
    ;--------------------------------------------------------
    .if (OS_FPU_SUPPORT == STD_ON)
    push    {r2, r3}
    .else
    push    {r3}
    .endif
    mov     r12, r3
    stmfd   r3!, {r4-r11, r12, lr}      ; save {EXEC_RETURN, psp, r11-r4} psp->r4
    .if (OS_FPU_SUPPORT == STD_ON)
    sub     r3, r3, #4                  ; skip dummy
    sub     r3, r3, #4
    vmrs    r2, fpscr                   ; Get FPSCR
    str     r2, [r3]                    ; Push FPSCR to stack
    vstmfd  r3!, {d0-d15}               ; Store VFP double-precision registers
    .endif
    msr     psp, r3
    .if (OS_FPU_SUPPORT == STD_ON)
    pop     {r2, r3}
    .else
    pop     {r3}
    .endif

    b    _OSSVC_CHECK_SYSCALL

_OSSVC_SAVE_MSP_CTXT:
    ; save msp to r3
    mrs     r3,  msp
    mov     r2,  r3                     ; save r2 to EXEC_RETURN's address
    ;--------------------------------------------------------
    ; save context of handler mode (ISR's)
    ; save other registers
    ; {EXEC_RETURN, sp, r11-r4} msp->r4
    ;--------------------------------------------------------
    mov     r12, sp
    stmfd   sp!, {r4-r11, r12, lr}
    .if (OS_FPU_SUPPORT == STD_ON)
    push    {r1}
    sub     sp, sp, #4                  ; skip dummy
    sub     sp, sp, #4
    vmrs    r1, fpscr                   ; Get FPSCR
    str     r1, [sp]                    ; Push FPSCR to stack    
    vstmfd  sp!, {d0-d15}               ; Store VFP double-precision registers
    pop     {r1}
    .endif

    ;------------------------------------------------
    ; thread mode stack frame & context save are completed
    ; handler mode stack frame are completed
    ;------------------------------------------------

_OSSVC_CHECK_SYSCALL:
    ; get svc number to r3
    add     r3, r3, #0x18
    ldr     r3, [r3]
    mvn     r12, #0x01
    add     r3, r3, r12
    ldrb    r3, [r3]

    ; Check whether the Service ID is invalid
    cmp     r3, #92                     ;  OS_N_SYSCALL = 92
    bge     _OSSVC_RESTORE_RETURN

    ; Os_GucInKernel[OS_CORE_ID]++
    push    {r3}
    ldr     r3, _PtrGucOsInKernel

    ; get coreId to r8
    .if (OS_MULTICORE == STD_ON)
    push {lr, r10}
    bl      Os_GetCoreId ; store index to r10
    mov     r8, r10
    add     r3, r3, r8
    pop     {lr, r10}
    .endif

    ldrb    r12, [r3]
    add     r12, r12, #1
    strb    r12, [r3]
    pop     {r3}

    ; Call System call API
    ; Parameters           : r0 - parameter1
    ;                        r1 - parameter2
    ;                        r2 - parameter3
    ;                        r3 - parameter4 
    ldr     r12, _PtrOsSyscallTable
    lsl     r3, r3, #2                  ; Service ID x 4
    add     r12, r12, r3

    push    {lr, r10}                   ; save called mode, r10 is just for preventing compile warning
    ldr     lr, [r12]
    ldmfd   r2, {r0-r3}                ; load r0 to r4 from SVC EXEC_RETURN's address
    blx     lr                          ; (lr address)(r0,r1,r2,r3) => r0 return
    pop     {lr, r10}                   ; restore called mode

    ; Os_GucInKernel[OS_CORE_ID]--
    ldr     r1, _PtrGucOsInKernel
    
    .if (OS_MULTICORE == STD_ON)
    add     r1, r1, r8 ; coreId is saved at r8
    .endif

    ldrb    r2, [r1]
    add     r2, r2, #-1
    strb    r2, [r1]
    ;------------------------------------------------
    ; System call is finished at this time.
    ; If it is necessary to dispatch new Task, do it !!!
    ldr     r1, _PtrOsSchedReq

    .if (OS_MULTICORE == STD_ON) ; coreId is saved at r8
    add     r1, r1, r8
    .endif

    ldrb    r2, [r1]
    cmp     r2, #0
    beq     _OSSVC_RESTORE_RETURN      ; Os_GucSchedReq[OS_CORE_ID] is zero, do not dispatch
    cmp     r2, #4
    bne     _OSSVC_DISPATCH_SYSCALL

    ; Assume Only Task Can Reach This Code !!!
    ; Save preempted task's context (for the case of ActivateTask,...)
    ; Stack information -> Task Context block
    push    {r0}                        ; save return value
    ldr     r2, _PtrGpOsStaticTask
    .if (OS_MULTICORE == STD_ON)
    mov     r3, #0x4
    mul     r3, r3, r8 ; coreId is saved at r8
    add     r2, r2, r3
    .endif
    ldr     r2, [r2]
    ldr     r2, [r2]
    mrs     r0, psp                     ; task's context
    .if (OS_FPU_SUPPORT == STD_ON)
    push    {r1}
    vldmfd  r0!, {d0-d15}
    ldr     r1, [r0]                    ; load FPSCR
    vmsr    fpscr, r1
    add     r0, r0, #4
    add     r0, r0, #4                  ; skip dummy
    vstmea  r2!, {d0-d15}               ; save {d0-d15}
    str     r1, [r2]                    ; save FPSCR
    add     r2, r2, #4
    add     r2, r2, #4                  ; skip dummy
    pop     {r1}
    .endif
    ldmfd   r0!, {r4-r11, r12, lr}
    add     r12, r12, #32               ; for making stack frame on dispatching
    stmea   r2!, {r4-r11, r12, lr}      ; save r4-r11, psp, lr
    ldmfd   r0!, {r4-r11}                ; load stacframe into registers
    pop     {r4}                        ; restore return value r0 -> r4
    stmea   r2!, {r4-r11}                ; save {r0, r1, r2, r3, r12, lr(r14), pc, xpsr}

_OSSVC_DISPATCH_SYSCALL:
    mov     r2, #0                      ; initialize Os_GucScheReq
    strb    r2, [r1]
    ldr     lr, _PtrFuncOsDispatch
    ldr     r1, _ptrOsGulSavesvcSp

    .if (OS_MULTICORE == STD_ON)
    push    {lr, r9, r10}
    bl      Os_GetCoreId ; store index to r10
    mov     r9, #0x4
    mul     r9, r9, r10
    add     r1, r1, r9
    pop     {lr, r9, r10}
    .endif

    str     sp, [r1]
    bx      lr                          ; no return

_OSSVC_RESTORE_RETURN:
    ; further optimization issues - late-arriving, tail-chaining
    tst     lr, #4                      ; context on PSP? (lr & 4)
    beq     _OSSVC_RESTORE_FROM_CURRENT_STACK

    ; pop-up manually saved thread mode stack frame
    mrs     r1,  psp
    .if (OS_FPU_SUPPORT == STD_ON)
    push    {r2}
    vldmfd  r1!, {d0-d15}               ; reload VFP double-precision registers
    ldr     r2, [r1]                    ; reload FPSCR
    vmsr    fpscr, r2                   ; reload FPSCR
    add     r1, r1, #4
    add     r1, r1, #4                  ; skip dummy
    pop     {r2}
    .endif
    ldmfd   r1!, {r4-r11, r12, lr}      ; reload SP->r12, discard it
    msr     psp, r1
    str     r0,  [r1]                   ; SVC return value r0
    dsb
    isb
    bx      lr

_OSSVC_RESTORE_FROM_CURRENT_STACK:
    ; pop-up manually saved handler mode stack frame
    .if (OS_FPU_SUPPORT == STD_ON)
    push    {r1}
    vldmfd  sp!, {d0-d15}               ; reload VFP double-precision registers
    ldr     r1, [sp]                    ; reload FPSCR
    vmsr    fpscr, r1                   ; reload FPSCR
    add     sp, sp, #4
    add     sp, sp, #4                  ; skip dummy
    pop     {r1}
    .endif
    ldmfd   sp!, {r4-r11, r12, lr}      ; reload SP->r12, discard it
    str     r0, [sp]                    ; SVC return value r0
    dsb
    isb
    bx      lr                          ; return to pre-interrupt context

    .endf Os_SVCallHandler


; Label Address

.align 4

_PtrGpOsStaticTask:  .word  Os_GpStaticTask
_PtrGpOsLinkTask:    .word  Os_GpLinkTask
_PtrOsSchedReq:      .word  Os_GucSchedReq
_PtrOsSyscallTable:  .word  Os_GaaSyscallTable
_PtrCoreid:          .word  (0x40200000)

;*******************************************************************************
;* Function Name        : Os_DoContextSwitch                                  **
;*                                                                            **
;* Service ID           : NA                                                  **
;*                                                                            **
;* Description          : This OS HAL shall provide an API that is called     **
;*                        to dispatch a new task                              **
;*                        1) Restore saved context                            **
;*                        2) Return from exception                            **
;*                                                                            **
;* Sync/Async           : NA                                                  **
;*                                                                            **
;* Re-entrancy          : Non Re-entrant                                      **
;*                                                                            **
;* Input Parameters     : LpContext - Pointer of saved                        **
;*                                    context(Tdd_Os_ContextSwitch)           **
;*                                                                            **
;* InOut parameter      : None                                                **
;*                                                                            **
;* Output Parameters    : None                                                **
;*                                                                            **
;* Return parameter     : void                                                **
;*                                                                            **
;* Preconditions        : None                                                **
;*                                                                            **
;* Remarks              : Global Variable(s)     :                            **
;*                        None                                                **
;*                                                                            **
;*                        Function(s) invoked    :                            **
;*                        None                                                **
;*******************************************************************************
    .section ".OS_TEXT_CODE"
    .text
    .align 4
    .thumb2
    .type Os_DoContextSwitch, $function

Os_DoContextSwitch:
    ; restore kernel stack pointer
    ldr     r1, _PtrGulInKernelSPBase

    .if (OS_MULTICORE == STD_ON)
    push    {lr, r9, r10}
    bl      Os_GetCoreId ; store index to r10
    mov     r9, #0x4
    mul     r9, r10, r9
    add     r1, r1, r9
    pop     {lr, r9, r10}
    .endif

    ldr     r1, [r1]
    msr     msp, r1

    ;--------------------------------------------------------
    ; make a stack frame
    ; {r0, r1, r2, r3, r12, lr(r14), pc, xpsr} where sp -> r0
    ;--------------------------------------------------------
    .if (OS_FPU_SUPPORT == STD_ON)
    add     r9, r0, #176               ; ulR0 address (16*8 + 4*1 + 4*1 + 4*10 = 176)
    .else
    add     r9, r0, #40                 ; ulR0 address
    .endif
    ldmfd   r9, {r1-r8}                 ; r0-r3, r12, lr, pc, psr
    .if (OS_FPU_SUPPORT == STD_ON)
    ldr     r9, [r0, #168]               ; sp(dst)
    ldr     lr, [r0, #172]               ; EXC_RETURN
    .else
    ldr     r9, [r0, #32]               ; sp(dst)
    ldr     lr, [r0, #36]               ; EXC_RETURN
    .endif
    stmfd   r9!, {r1-r8}                ; r0-r3, r12, lr, pc, psr -> exception return stack frame
    mov     r1, r9

    ; reload the others register
    .if (OS_FPU_SUPPORT == STD_ON)
    add     r2, r0, #136
    .else
    mov     r2, r0
    .endif
    ldmfd   r2, {r4-r11}                ; r4-r11
    .if (OS_FPU_SUPPORT == STD_ON)
    add     r2, r0, #128
    ldr     r3, [r2]                    ; reload FPSCR
    vmsr    fpscr, r3                   ; reload FPSCR
    vldmfd  r0, {d0-d15}                ; Load VFP double-precision registers
    .endif
    ; further optimization issues - late-arriving, tail-chaining
    tst     lr, #4                      ; context on PSP? (lr & 4)
    beq     _OS_CONTEXT_USE_MSP
    msr     psp, r1  ; Use PSP
    b       _OS_CONTEXT_JUMPTO_LR
  _OS_CONTEXT_USE_MSP:
    msr     msp, r1 ; Use MSP
  _OS_CONTEXT_JUMPTO_LR:    
    dsb
    isb
    bx      lr                          ; return to pre-interrupt context

    .endf Os_DoContextSwitch

;*******************************************************************************
;* Function Name        : Os_FaultHandler                                     **
;*                                                                            **
;* Service ID           : NA                                                  **
;*                                                                            **
;* Description          : This function is for handling Configurable Fault    **
;*                                                                            **
;* Sync/Async           : NA                                                  **
;*                                                                            **
;* Re-entrancy          : Non Re-entrant                                      **
;*                                                                            **
;* Input Parameters     : None                                                **
;*                                                                            **
;* InOut parameter      : None                                                **
;*                                                                            **
;* Output Parameters    : None                                                **
;*                                                                            **
;* Return parameter     : void                                                **
;*                                                                            **
;* Preconditions        : None                                                **
;*                                                                            **
;* Remarks              : Global Variable(s)     :                            **
;*                        None                                                **
;*                                                                            **
;*                        Function(s) invoked    :                            **
;*                        Os_TrapHandler()                                    **
;*******************************************************************************
    .section ".OS_TEXT_CODE"
    .text
    .align 4
    .thumb2
    .type Os_FaultHandler, $function

Os_FaultHandler:
    ;--------------------------------------------------------
    ; already a stack frame has been made
    ; {r0, r1, r2, r3, r12, lr(r14), pc, xpsr} where msp/psp -> r0
    ;--------------------------------------------------------
    tst     lr, #4                      ; context on PSP? (lr & 4)
    beq     _OSFAULT_SAVE_MSP_CTXT

    ; save preempted task's context into stack frame
    ;--------------------------------------------------------
    ; save other registers
    ; {EXEC_RETURN, sp, r11-r4} psp->r4
    ;--------------------------------------------------------
    mrs     r0,  psp
    mov     r12, r0
    add     r12, r12, #32               ; for making stack frame on dispatching
    stmfd   r0!, {r4-r11, r12, lr}      ; save {EXEC_RETURN, psp, r11-r4} psp->r4
    .if (OS_FPU_SUPPORT == STD_ON)
    sub     r0, r0, #4                  ; skip dummy
    sub     r0, r0, #4
    vmrs    r1, fpscr                   ; Get FPSCR
    str     r1, [r0]                    ; Push FPSCR to stack
    vstmfd  r0!, {d0-d15}               ; Store VFP double-precision registers
    .endif
    msr     psp, r0
    b       _OSFAULT_TYPE_HANDLE

_OSFAULT_SAVE_MSP_CTXT:
    ;--------------------------------------------------------
    ; save other registers of handler mode
    ; {EXEC_RETURN, msp, r11-r4} msp->r4
    ;--------------------------------------------------------
    mov     r12, sp
    stmfd   sp!, {r4-r11, r12, lr}
    .if (OS_FPU_SUPPORT == STD_ON)
    sub     sp, sp, #4                  ; skip dummy
    sub     sp, sp, #4
    vmrs    r1, fpscr                   ; Get FPSCR
    str     r1, [sp]                    ; Push FPSCR to stack    
    vstmfd  sp!, {d0-d15}               ; Store VFP double-precision registers
    .endif
    mov     r0, sp
_OSFAULT_TYPE_HANDLE:
    push    {lr, r10}                   ; r10 is just for preventing compile warning
    mrs     r1, ipsr                    ; get isr vector number
    ldr     lr, _PtrFuncOsTrapHandler
    blx     lr
    pop     {lr, r10}

_OSFAULT_RETURN_PROCESSOR:
    ; further optimization issues - late-arriving, tail-chaining
    tst     lr, #4                      ; context on PSP? (lr & 4)
    beq     _OSFAULT_RESTORE_CTXT

    ; pop-up manually saved thread mode stack frame
    mrs     r0, psp
    .if (OS_FPU_SUPPORT == STD_ON)
    vldmfd  r0!, {d0-d15}               ; reload VFP double-precision registers
    ldr     r1, [r0]                    ; reload FPSCR
    vmsr    fpscr, r1
    add     r0, r0, #4
    add     r0, r0, #4                  ; skip dummy
    .endif
    ldmfd   r0!, {r4-r11, r12, lr}      ; reload SP->r12, discard it
    msr     psp, r0
    dsb
    isb
    bx      lr

_OSFAULT_RESTORE_CTXT:
    ; pop-up manually saved handler mode stack frame
    .if (OS_FPU_SUPPORT == STD_ON)
    vldmfd  sp!, {d0-d15}               ; reload VFP double-precision registers
    ldr     r1, [sp]                    ; reload FPSCR
    vmsr    fpscr, r1
    add     sp, sp, #4
    add     sp, sp, #4                  ; skip dummy
    .endif
    ldmfd   sp!, {r4-r11, r12, lr}      ; reload SP->r12, discard it
    dsb
    isb
    bx      lr                          ; return to pre-interrupt context

    .endf Os_FaultHandler

; Label Address

.align 4

_PtrFuncOsTrapHandler:    .word   Os_TrapHandler

;*******************************************************************************
;* Function Name        : Os_UnusedExceptionHandler                           **
;*                                                                            **
;* Service ID           : NA                                                  **
;*                                                                            **
;* Description          : This function is for handling Unused Exception      **
;*                                                                            **
;* Sync/Async           : NA                                                  **
;*                                                                            **
;* Re-entrancy          : Non Re-entrant                                      **
;*                                                                            **
;* Input Parameters     : None                                                **
;*                                                                            **
;* InOut parameter      : None                                                **
;*                                                                            **
;* Output Parameters    : None                                                **
;*                                                                            **
;* Return parameter     : void                                                **
;*                                                                            **
;* Preconditions        : None                                                **
;*                                                                            **
;* Remarks              : Global Variable(s)     :                            **
;*                        None                                                **
;*                                                                            **
;*                        Function(s) invoked    :                            **
;*                        Os_UnusedHandler()                                  **
;*******************************************************************************
    .section ".OS_TEXT_CODE"
    .text
    .align 4
    .thumb2
    .type Os_UnusedExceptionHandler, $function

Os_UnusedExceptionHandler:
    ;--------------------------------------------------------
    ; already a stack frame has been made
    ; {r0, r1, r2, r3, r12, lr(r14), pc, xpsr} where msp/psp -> r0
    ;--------------------------------------------------------
    tst     lr, #4                      ; context on PSP? (lr & 4)
    beq     _OSUNUSED_SAVE_CTXT

    ;--------------------------------------------------------
    ; save preempted task's context into stack frame
    ; save other registers
    ; {EXEC_RETURN, sp, r11-r4} psp->r4
    ;--------------------------------------------------------
    mrs     r0,  psp
    mov     r12, r0
    add     r12, r12, #32               ; for making stack frame on dispatching
    stmfd   r0!, {r4-r11, r12, lr}      ; save {EXEC_RETURN, psp, r11-r4} psp->r4
    .if (OS_FPU_SUPPORT == STD_ON)
    sub     r0, r0, #4                  ; skip dummy
    sub     r0, r0, #4
    vmrs    r1, fpscr                   ; Get FPSCR
    str     r1, [r0]                    ; Push FPSCR to stack
    vstmfd  r0!, {d0-d15}               ; Store VFP double-precision registers
    .endif
    msr     psp, r0
    b       _OSUNUSED_HANDLE

_OSUNUSED_SAVE_CTXT:
    ;--------------------------------------------------------
    ; save other registers of handler mode
    ; {EXEC_RETURN, msp, r11-r4} msp->r4
    ;--------------------------------------------------------
    mov     r12, sp
    stmfd   sp!, {r4-r11, r12, lr}
    .if (OS_FPU_SUPPORT == STD_ON)
    sub     sp, sp, #4                  ; skip dummy
    sub     sp, sp, #4
    vmrs    r1, fpscr                   ; Get FPSCR
    str     r1, [sp]                    ; Push FPSCR to stack
    vstmfd  sp!, {d0-d15}               ; Store VFP double-precision registers
    .endif

_OSUNUSED_HANDLE:
    push    {lr, r10}                   ; r10 is just for preventing compile warning
    ldr     lr, _PtrFuncOsUnusedHandler
    blx     lr
    pop     {lr, r10}

_OSUNUSED_RETURN:
    ; further optimization issues - late-arriving, tail-chaining
    tst     lr, #4                   ; context on PSP? (lr & 4)
    beq     _OSUNUSED_RETURN_HANDLER

    ; pop-up manually saved thread mode stack frame
    mrs     r0, psp
    .if (OS_FPU_SUPPORT == STD_ON)
    vldmfd  r0!, {d0-d15}               ; reload VFP double-precision registers
    ldr     r1, [r0]                    ; reload FPSCR
    vmsr    fpscr, r1
    add     r0, r0, #4
    add     r0, r0, #4                  ; skip dummy
    .endif
    ldmfd   r0!, {r4-r11, r12, lr}      ; reload SP->r12, discard it
    msr     psp, r0
    bx      lr

_OSUNUSED_RETURN_HANDLER:
    ; pop-up manually saveed handler mode stack frame
    .if (OS_FPU_SUPPORT == STD_ON)
    vldmfd  sp!, {d0-d15}               ; reload VFP double-precision registers
    ldr     r1, [sp]                    ; reload FPSCR
    vmsr    fpscr, r1                   ; reload FPSCR
    add     sp, sp, #4
    add     sp, sp, #4                  ; skip dummy
    .endif
    ldmfd   sp!, {r4-r11, r12, lr}      ; reload SP->r12, discard it
    dsb
    isb
    bx      lr                          ; return to pre-interrupt context

    .endf Os_UnusedExceptionHandler

; Label Address

.align 4

_PtrFuncOsUnusedHandler:  .word   Os_UnusedHandler

;*******************************************************************************
;* Function Name        : Os_NMIHandler                                       **
;*                                                                            **
;* Service ID           : NA                                                  **
;*                                                                            **
;* Description          : This function is for handling NMI Exception         **
;*                                                                            **
;* Sync/Async           : NA                                                  **
;*                                                                            **
;* Re-entrancy          : Non Re-entrant                                      **
;*                                                                            **
;* Input Parameters     : None                                                **
;*                                                                            **
;* InOut parameter      : None                                                **
;*                                                                            **
;* Output Parameters    : None                                                **
;*                                                                            **
;* Return parameter     : void                                                **
;*                                                                            **
;* Preconditions        : None                                                **
;*                                                                            **
;* Remarks              : Global Variable(s)     :                            **
;*                        None                                                **
;*                                                                            **
;*                        Function(s) invoked    :                            **
;*                        Os_CallBackNMInterrupt()                            **
;*******************************************************************************
    .section ".OS_TEXT_CODE"
    .text
    .align 4
    .thumb2
    .type Os_NMIHandler, $function

Os_NMIHandler:
    ;--------------------------------------------------------
    ; already a stack frame has been made
    ; {r0, r1, r2, r3, r12, lr(r14), pc, xpsr} where msp/psp -> r0
    ;--------------------------------------------------------
    tst     lr, #4                      ; context on PSP? (lr & 4)
    beq     _OSNMI_SAVE_CTXT            ; save stack frame > Return Use lr register

    ;--------------------------------------------------------
    ; save preempted task's context into stack frame
    ; save other registers
    ; {EXEC_RETURN, sp, r11-r4} psp->r4
    ;--------------------------------------------------------
    mrs     r0,  psp
    mov     r12, r0
    add     r12, r12, #32               ; for making stack frame on dispatching
    stmfd   r0!, {r4-r11, r12, lr}      ; save {EXEC_RETURN, psp, r11-r4} psp->r4
    .if (OS_FPU_SUPPORT == STD_ON)
    sub     r0, r0, #4                  ; skip dummy
    sub     r0, r0, #4
    vmrs    r1, fpscr                   ; Get FPSCR
    str     r1, [r0]                    ; Push FPSCR to stack
    vstmfd  r0!, {d0-d15}               ; Store VFP double-precision registers
    .endif
    msr     psp, r0
    b       _OSNMI_HANDLE

_OSNMI_SAVE_CTXT:
    ;--------------------------------------------------------
    ; save other registers of handler mode
    ; {EXEC_RETURN, msp, r11-r4} msp->r4
    ;--------------------------------------------------------
    mov     r12, sp
    stmfd   sp!, {r4-r11, r12, lr}
    .if (OS_FPU_SUPPORT == STD_ON)
    sub     sp, sp, #4                  ; skip dummy
    sub     sp, sp, #4
    vmrs    r1, fpscr                   ; Get FPSCR
    str     r1, [sp]                    ; Push FPSCR to stack
    vstmfd  sp!, {d0-d15}               ; Store VFP double-precision registers
    .endif

_OSNMI_HANDLE:
    push    {lr, r10}                   ; r10 is just for preventing compile warning
    ldr     lr, _PtrFuncOsCallBackNMInterrupt
    blx     lr
    pop     {lr, r10}

_OSNMI_RETURN:
    ; further optimization issues - late-arriving, tail-chaining
    tst        lr, #4                   ; context on PSP? (lr & 4)
    beq     _OSNMI_RETURN_HANDLER

    ; pop-up manually saved thread mode stack frame
    mrs     r0, psp
    .if (OS_FPU_SUPPORT == STD_ON)
    vldmfd  r0!, {d0-d15}               ; reload VFP double-precision registers
    ldr     r1, [r0]                    ; reload FPSCR
    vmsr    fpscr, r1
    add     r0, r0, #4
    add     r0, r0, #4                  ; skip dummy
    .endif
    ldmfd   r0!, {r4-r11, r12, lr}      ; reload SP->r12, discard it
    msr     psp, r0
    bx      lr

_OSNMI_RETURN_HANDLER:
    ; pop-up manually saveed handler mode stack frame
    .if (OS_FPU_SUPPORT == STD_ON)
    vldmfd  sp!, {d0-d15}               ; reload VFP double-precision registers
    ldr     r1, [sp]                    ; reload FPSCR
    vmsr    fpscr, r1                   ; reload FPSCR
    add     sp, sp, #4
    add     sp, sp, #4                  ; skip dummy
    .endif
    ldmfd   sp!, {r4-r11, r12, lr}      ; reload SP->r12, discard it
    dsb
    isb
    bx      lr                          ; return to pre-interrupt context

    .endf Os_NMIHandler

; Label Address

.align 4

_PtrFuncOsCallBackNMInterrupt:  .word   Os_CallBackNMInterrupt

;*******************************************************************************
;* Function Name        : Os_GetMSP                                           **
;*                                                                            **
;* Service ID           : NA                                                  **
;*                                                                            **
;* Description          : This function is to get MSP (main stack pointer)    **
;*                                                                            **
;* Sync/Async           : NA                                                  **
;*                                                                            **
;* Re-entrancy          : Non Re-entrant                                      **
;*                                                                            **
;* Input Parameters     : None                                                **
;*                                                                            **
;* InOut parameter      : None                                                **
;*                                                                            **
;* Output Parameters    : None                                                **
;*                                                                            **
;* Return parameter     : void                                                **
;*                                                                            **
;* Preconditions        : None                                                **
;*                                                                            **
;* Remarks              : Global Variable(s)     :                            **
;*                        None                                                **
;*                                                                            **
;*                        Function(s) invoked    :                            **
;*                        None                                                **
;*******************************************************************************
    .section ".OS_TEXT_CODE"
    .text
    .align 4
    .thumb2
    .type Os_GetMSP, $function

Os_GetMSP:
    mrs     r0, msp
    bx      lr

    .endf Os_GetMSP

;*******************************************************************************
;* Function Name        : Os_SetMSP                                           **
;*                                                                            **
;* Service ID           : NA                                                  **
;*                                                                            **
;* Description          : This function is to set MSP register                **
;*                                                                            **
;* Sync/Async           : NA                                                  **
;*                                                                            **
;* Re-entrancy          : Non Re-entrant                                      **
;*                                                                            **
;* Input Parameters     : stack pointer to be set in MSP                      **
;*                                                                            **
;* InOut parameter      : None                                                **
;*                                                                            **
;* Output Parameters    : None                                                **
;*                                                                            **
;* Return parameter     : None                                                **
;*                                                                            **
;* Preconditions        : None                                                **
;*                                                                            **
;* Remarks              : Global Variable(s)     :                            **
;*                        None                                                **
;*                                                                            **
;*                        Function(s) invoked    :                            **
;*                        None                                                **
;*******************************************************************************
    .section ".OS_TEXT_CODE"
    .text
    .align 4
    .thumb2
    .type Os_SetMSP, $function

Os_SetMSP:
    msr     msp, r0
    isb
    bx      lr

    .endf Os_SetMSP

;*******************************************************************************
;* Function Name        : Os_GetPSP                                           **
;*                                                                            **
;* Service ID           : NA                                                  **
;*                                                                            **
;* Description          : This function is to get PSP (processor              **
;*                        stack pointer)                                      **
;*                                                                            **
;* Sync/Async           : NA                                                  **
;*                                                                            **
;* Re-entrancy          : Non Re-entrant                                      **
;*                                                                            **
;* Input Parameters     : None                                                **
;*                                                                            **
;* InOut parameter      : None                                                **
;*                                                                            **
;* Output Parameters    : None                                                **
;*                                                                            **
;* Return parameter     : void                                                **
;*                                                                            **
;* Preconditions        : None                                                **
;*                                                                            **
;* Remarks              : Global Variable(s)     :                            **
;*                        None                                                **
;*                                                                            **
;*                        Function(s) invoked    :                            **
;*                        None                                                **
;*******************************************************************************
    .section ".OS_TEXT_CODE"
    .text
    .align 4
    .thumb2
    .type Os_GetPSP, $function

Os_GetPSP:
    mrs     r0, psp
    bx      lr

    .endf Os_GetPSP
;*******************************************************************************
;* Function Name        : Os_GetSP                                            **
;*                                                                            **
;* Service ID           : NA                                                  **
;*                                                                            **
;* Description          : This function is to get SP (stack pointer)          **
;*                                                                            **
;* Sync/Async           : NA                                                  **
;*                                                                            **
;* Re-entrancy          : Non Re-entrant                                      **
;*                                                                            **
;* Input Parameters     : None                                                **
;*                                                                            **
;* InOut parameter      : None                                                **
;*                                                                            **
;* Output Parameters    : None                                                **
;*                                                                            **
;* Return parameter     : void                                                **
;*                                                                            **
;* Preconditions        : None                                                **
;*                                                                            **
;* Remarks              : Global Variable(s)     :                            **
;*                        None                                                **
;*                                                                            **
;*                        Function(s) invoked    :                            **
;*                        None                                                **
;*******************************************************************************
.section ".OS_TEXT_CODE"
    .text
    .align 4
    .thumb2
    .type Os_GetSP, $function

Os_GetSP:
    mov     r0, r13
    bx      lr

    .endf Os_GetSP

;*******************************************************************************
;* Function Name        : Os_SetPSP                                           **
;*                                                                            **
;* Service ID           : NA                                                  **
;*                                                                            **
;* Description          : This function is to set PSP register                **
;*                                                                            **
;* Sync/Async           : NA                                                  **
;*                                                                            **
;* Re-entrancy          : Non Re-entrant                                      **
;*                                                                            **
;* Input Parameters     : stack pointer to be set in PSP                      **
;*                                                                            **
;* InOut parameter      : None                                                **
;*                                                                            **
;* Output Parameters    : None                                                **
;*                                                                            **
;* Return parameter     : None                                                **
;*                                                                            **
;* Preconditions        : None                                                **
;*                                                                            **
;* Remarks              : Global Variable(s)     :                            **
;*                        None                                                **
;*                                                                            **
;*                        Function(s) invoked    :                            **
;*                        None                                                **
;*******************************************************************************
    .section ".OS_TEXT_CODE"
    .text
    .align 4
    .thumb2
    .type Os_SetPSP, $function

Os_SetPSP:
    msr     psp, r0
    isb
    bx      lr

    .endf Os_SetPSP

;*******************************************************************************
;* Function Name        : Os_GetCONTROL                                       **
;*                                                                            **
;* Service ID           : NA                                                  **
;*                                                                            **
;* Description          : This function is to get CONTROL register            **
;*                                                                            **
;* Sync/Async           : NA                                                  **
;*                                                                            **
;* Re-entrancy          : Non Re-entrant                                      **
;*                                                                            **
;* Input Parameters     : None                                                **
;*                                                                            **
;* InOut parameter      : None                                                **
;*                                                                            **
;* Output Parameters    : None                                                **
;*                                                                            **
;* Return parameter     : CONTROL register                                    **
;*                                                                            **
;* Preconditions        : None                                                **
;*                                                                            **
;* Remarks              : Global Variable(s)     :                            **
;*                        None                                                **
;*                                                                            **
;*                        Function(s) invoked    :                            **
;*                        None                                                **
;*******************************************************************************
    .section ".OS_TEXT_CODE"
    .text
    .align 4
    .thumb2
    .type Os_GetCONTROL, $function

Os_GetCONTROL:

    mrs     r0, control
    bx      lr

    .endf Os_GetCONTROL

;*******************************************************************************
;* Function Name        : Os_SetCONTROL                                       **
;*                                                                            **
;* Service ID           : NA                                                  **
;*                                                                            **
;* Description          : This function is to set CONTROL register            **
;*                                                                            **
;* Sync/Async           : NA                                                  **
;*                                                                            **
;* Re-entrancy          : Non Re-entrant                                      **
;*                                                                            **
;* Input Parameters     : value to be set in CONTROL register                 **
;*                                                                            **
;* InOut parameter      : None                                                **
;*                                                                            **
;* Output Parameters    : None                                                **
;*                                                                            **
;* Return parameter     : None                                                **
;*                                                                            **
;* Preconditions        : None                                                **
;*                                                                            **
;* Remarks              : Global Variable(s)     :                            **
;*                        None                                                **
;*                                                                            **
;*                        Function(s) invoked    :                            **
;*                        None                                                **
;*******************************************************************************
    .section ".OS_TEXT_CODE"
    .text
    .align 4
    .thumb2
    .type Os_SetCONTROL, $function

Os_SetCONTROL:
    msr     control, r0
    bx      lr

    .endf Os_SetCONTROL

;*******************************************************************************
;* Function Name        : Os_GetPRIMASK                                       **
;*                                                                            **
;* Service ID           : NA                                                  **
;*                                                                            **
;* Description          : This function is to get PRIMASK register            **
;*                                                                            **
;* Sync/Async           : NA                                                  **
;*                                                                            **
;* Re-entrancy          : Non Re-entrant                                      **
;*                                                                            **
;* Input Parameters     : None                                                **
;*                                                                            **
;* InOut parameter      : None                                                **
;*                                                                            **
;* Output Parameters    : None                                                **
;*                                                                            **
;* Return parameter     : PRIMASK register                                    **
;*                                                                            **
;* Preconditions        : None                                                **
;*                                                                            **
;* Remarks              : Global Variable(s)     :                            **
;*                        None                                                **
;*                                                                            **
;*                        Function(s) invoked    :                            **
;*                        None                                                **
;*******************************************************************************
    .section ".OS_TEXT_CODE"
    .text
    .align 4
    .thumb2
    .type Os_GetPRIMASK, $function

Os_GetPRIMASK:
    mrs     r0, primask
    bx      lr

    .endf Os_GetPRIMASK

;*******************************************************************************
;* Function Name        : Os_GetFAULTMASK                                     **
;*                                                                            **
;* Service ID           : NA                                                  **
;*                                                                            **
;* Description          : This function is to get FAULTMASK register          **
;*                                                                            **
;* Sync/Async           : NA                                                  **
;*                                                                            **
;* Re-entrancy          : Non Re-entrant                                      **
;*                                                                            **
;* Input Parameters     : None                                                **
;*                                                                            **
;* InOut parameter      : None                                                **
;*                                                                            **
;* Output Parameters    : None                                                **
;*                                                                            **
;* Return parameter     : FAULTMASK register                                  **
;*                                                                            **
;* Preconditions        : None                                                **
;*                                                                            **
;* Remarks              : Global Variable(s)     :                            **
;*                        None                                                **
;*                                                                            **
;*                        Function(s) invoked    :                            **
;*                        None                                                **
;*******************************************************************************
    .section ".OS_TEXT_CODE"
    .text
    .align 4
    .thumb2
    .type Os_GetFAULTMASK, $function

Os_GetFAULTMASK:
    mrs     r0, faultmask
    bx      lr

    .endf Os_GetFAULTMASK

;*******************************************************************************
;* Function Name        : Os_IrqGetVectNumber                                 **
;*                                                                            **
;* Service ID           : NA                                                  **
;*                                                                            **
;* Description          : This function is to get vector number of exception  **
;*                                                                            **
;* Sync/Async           : NA                                                  **
;*                                                                            **
;* Re-entrancy          : Non Re-entrant                                      **
;*                                                                            **
;* Input Parameters     : None                                                **
;*                                                                            **
;* InOut parameter      : None                                                **
;*                                                                            **
;* Output Parameters    : None                                                **
;*                                                                            **
;* Return parameter     : vector number of exception                          **
;*                                                                            **
;* Preconditions        : None                                                **
;*                                                                            **
;* Remarks              : Global Variable(s)     :                            **
;*                        None                                                **
;*                                                                            **
;*                        Function(s) invoked    :                            **
;*                        None                                                **
;*******************************************************************************
    .section ".OS_TEXT_CODE"
    .text
    .align 4
    .thumb2
    .type Os_IrqGetVectNumber, $function

Os_IrqGetVectNumber:
    mrs     r0, ipsr    ; get isr vector number
    bx      lr

    .endf Os_IrqGetVectNumber

;*******************************************************************************
;* Function Name        : Os_CallFuncKernelStack                              **
;*                                                                            **
;* Service ID           : NA                                                  **
;*                                                                            **
;* Description          : This function is to call function with chainging    **
;*                        to kernel stack                                     **
;*                                                                            **
;* Sync/Async           : NA                                                  **
;*                                                                            **
;* Re-entrancy          : Non Re-entrant                                      **
;*                                                                            **
;* Input Parameters     : param0 (r0)                                         **
;*                        param1 (r1)                                         **
;*                        param2 (r2)                                         **
;*                        param3 (r3)                                         **
;*                        param4 [sp, #24]                                    **
;*                        function pointer [sp, #28]                          **
;*                                                                            **
;* InOut parameter      : None                                                **
;*                                                                            **
;* Output Parameters    : None                                                **
;*                                                                            **
;* Return parameter     : vector number of exception                          **
;*                                                                            **
;* Preconditions        : None                                                **
;*                                                                            **
;* Remarks              : Global Variable(s)     :                            **
;*                        None                                                **
;*                                                                            **
;*                        Function(s) invoked    :                            **
;*                        None                                                **
;*******************************************************************************
    .section ".OS_TEXT_CODE"
    .text
    .align 4
    .thumb2
    .type Os_CallFuncKernelStack, $function
    
Os_CallFuncKernelStack:
    push    {r4-r7, lr}            ; r6 for 8-bytes align
    ldr     lr, [sp, #24]               ; get function to be called

    ; Os_GucInKernel[0]++
    ldr     r6, _PtrGucOsInKernel       ; _PtrGucOsInKernel[0]=C0, _PtrGucOsInKernel[1]=C1
    .if (OS_MULTICORE == STD_ON)
    push    {lr, r10}
    bl      Os_GetCoreId                 ; store index to r10
    add     r6, r6, r10
    pop     {lr, r10}
    .endif

    ldrb    r7, [r6]
    add     r7, r7, #1
    strb    r7, [r6]
    ldr     r4, _PtrGulInKernelSP

    .if (OS_MULTICORE == STD_ON)
    push    {lr, r9, r10}
    bl      Os_GetCoreId ; store index to r10
    mov     r9, #0x4
    mul     r9, r9, r10
    add     r4, r4, r9
    pop     {lr, r9, r10}
    .endif

    ldr     r4, [r4]
    mov     r5, r13                     ; save current stack pointer
    mov     r13, r4                     ; change stack pointer to kernel stack pointer
    blx     lr                          ; call function

    ; Os_GucInKernel[0]--
    ldr     r6, _PtrGucOsInKernel       ; _PtrGucOsInKernel[0]=C0, _PtrGucOsInKernel[1]=C1
    .if (OS_MULTICORE == STD_ON)
    push    {lr, r10}
    bl      Os_GetCoreId                 ; store index to r10
    add     r6, r6, r10
    pop     {lr, r10}
    .endif
    ldrb    r7, [r6]
    sub     r7, r7, #1
    strb    r7, [r6]

    mov     r13, r5                     ; restore stack pointer
    pop     {r4-r7, lr}
    bx      lr
    
    .endf Os_CallFuncKernelStack



;*******************************************************************************
;* Function Name        : Os_GetFpscr                                         **
;*                                                                            **
;* Service ID           : NA                                                  **
;*                                                                            **
;* Description          : Read FPSCR register                                 **
;*                                                                            **
;* Sync/Async           : NA                                                  **
;*                                                                            **
;* Re-entrancy          : NA                                                  **
;*                                                                            **
;* Input Parameters     : None                                                **
;*                                                                            **
;* InOut parameter      : None                                                **
;*                                                                            **
;* Output Parameters    : None                                                **
;*                                                                            **
;* Return parameter     : FPSCR register in R0                                **
;*                                                                            **
;* Preconditions        : None                                                **
;*                                                                            **
;* Remarks              : Global Variable(s)     :                            **
;*                        None                                                **
;*                                                                            **
;*                        Function(s) invoked    :                            **
;*                        None                                                **
;*******************************************************************************
    .section ".OS_API_CODE"
    .text
    .align 4
    .thumb2
    .type Os_GetFpscr, $function
Os_GetFpscr:
    .if (OS_FPU_SUPPORT == STD_ON)
    vmrs    r0, fpscr
    .endif
    bx      lr

    .endf Os_GetFpscr

;*******************************************************************************
;* Function Name        : Os_SetFpscr                                         **
;*                                                                            **
;* Service ID           : NA                                                  **
;*                                                                            **
;* Description          : Write FPSCR register                                **
;*                                                                            **
;* Sync/Async           : NA                                                  **
;*                                                                            **
;* Re-entrancy          : NA                                                  **
;*                                                                            **
;* Input Parameters     : R0 - parameter to be written FPSCR                  **
;*                                                                            **
;* InOut parameter      : None                                                **
;*                                                                            **
;* Output Parameters    : None                                                **
;*                                                                            **
;* Return parameter     : None                                                **
;*                                                                            **
;* Preconditions        : None                                                **
;*                                                                            **
;* Remarks              : Global Variable(s)     :                            **
;*                        None                                                **
;*                                                                            **
;*                        Function(s) invoked    :                            **
;*                        None                                                **
;*******************************************************************************
    .section ".OS_API_CODE"
    .text
    .align 4
    .thumb2
    .type Os_SetFpscr, $function
Os_SetFpscr:
    .if (OS_FPU_SUPPORT == STD_ON)
    vmsr    fpscr, r0
    .endif
    bx      lr

    .endf Os_SetFpscr
    
;*******************************************************************************
;* Function Name        : Os_SwitchCurrentContext                             **
;*                                                                            **
;* Service ID           : NA                                                  **
;*                                                                            **
;* Description          : This service is used to load and change             **
;*                        SP (PSP) then switch currrent context               **
;*                                                                            **
;* Sync/Async           : NA                                                  **
;*                                                                            **
;* Re-entrancy          : Non Re-entrant                                      **
;*                                                                            **
;* Input Parameters     : pCurrentContext (r0)                                **
;*                                                                            **
;* InOut parameter      : None                                                **
;*                                                                            **
;* Output Parameters    : None                                                **
;*                                                                            **
;* Return parameter     : vector number of exception                          **
;*                                                                            **
;* Preconditions        : None                                                **
;*                                                                            **
;* Remarks              : Global Variable(s)     :                            **
;*                        None                                                **
;*                                                                            **
;*                        Function(s) invoked    :                            **
;*                        None                                                **
;*******************************************************************************
    .section ".OS_TEXT_CODE"
    .text
    .align 4
    .thumb2
    .type Os_SwitchCurrentContext, $function
    
Os_SwitchCurrentContext:
    push    {r4-r9}
    ldr     r9, _PtrOsGulSaveLR

    .if (OS_MULTICORE == STD_ON)
    push    {lr, r8, r10}
    bl      Os_GetCoreId ; store index to r10
    mov     r8, #0x4
    mul     r8, r8, r10
    add     r9, r9, r8
    pop     {lr, r8, r10}
    .endif

    str     lr, [r9]                    ; save return address in _PtrOsGulSaveLR
    .if (OS_FPU_SUPPORT == STD_ON)
    add     r9, r0, #176               ; ulR0 address (16*8 + 4*1 + 4*1 + 4*10 = 176)
    .else
    add     r9, r0, #40                 ; ulR0 address
    .endif
    ldmfd   r9, {r1-r8}                 ; r0-r3, r12, lr, pc, psr
    .if (OS_FPU_SUPPORT == STD_ON)
    ldr     r9, [r0, #168]               ; sp(dst)
    ldr     lr, [r0, #172]               ; EXC_RETURN
    .else
    ldr     r9, [r0, #32]               ; sp(dst)
    ldr     lr, [r0, #36]               ; EXC_RETURN
    .endif
    stmfd   r9!, {r1-r8}                ; r0-r3, r12, lr, pc, psr -> exception return stack frame
    mov     r1, r9
    pop     {r4-r9}
    ;load r1 in psp
    msr     psp, r1
    dsb
    isb
    bx     lr                           ; return user mode
    .endf Os_SwitchCurrentContext


;*******************************************************************************
;* Function Name        : Os_ReturnKernelStack                                **
;*                                                                            **
;* Service ID           : NA                                                  **
;*                                                                            **
;* Description          : This service is used to restore SP (MSP) and        **
;*                        change kernel mode                                  **
;*                                                                            **
;* Sync/Async           : NA                                                  **
;*                                                                            **
;* Re-entrancy          : Non Re-entrant                                      **
;*                                                                            **
;* Input Parameters     : NA                                                  **
;*                                                                            **
;* InOut parameter      : None                                                **
;*                                                                            **
;* Output Parameters    : None                                                **
;*                                                                            **
;* Return parameter     : vector number of exception                          **
;*                                                                            **
;* Preconditions        : None                                                **
;*                                                                            **
;* Remarks              : Global Variable(s)     :                            **
;*                        None                                                **
;*                                                                            **
;*                        Function(s) invoked    :                            **
;*                        None                                                **
;*******************************************************************************
    .section ".OS_TEXT_CODE"
    .text
    .align 4
    .thumb2
    .type Os_ReturnKernelStack, $function
    
Os_ReturnKernelStack:
    push    {r4, r9}
    ldr     r4, _PtrOsGulSaveSp
    ldr     r9, _PtrOsGulSaveLR

    .if (OS_MULTICORE == STD_ON)
    push    {lr, r8, r10}
    bl      Os_GetCoreId ; store index to r10
    mov     r8, #0x4
    mul     r8, r8, r10
    add     r4, r4, r8
    add     r9, r9, r8
    pop     {lr, r8, r10}
    .endif

    ldr     r4, [r4]                ; load SP is MSP
    ldr     r9, [r9]
    mov     lr, r9                 ; restore return address in lr
    mov     r3, r4
    pop     {r4, r9}
    msr     msp, r3                 ; restore SP is MSP
    dsb
    isb
    bx      lr                      ; return to pre-context kernel 
    .endf Os_ReturnKernelStack

;*******************************************************************************
;* Function Name        : Os_LoadCurrentContext_NTISR                         **
;*                                                                            **
;* Service ID           : NA                                                  **
;*                                                                            **
;* Description          : This service is used to load and change SP (PSP)    **
;*                        then switch currrent context of ISR CAT2 belong     **
;*                        to non-trusted application                          **
;*                                                                            **
;* Sync/Async           : NA                                                  **
;*                                                                            **
;* Re-entrancy          : Non Re-entrant                                      **
;*                                                                            **
;* Input Parameters     : pCurrentContext (r0)                                **
;*                                                                            **
;* InOut parameter      : None                                                **
;*                                                                            **
;* Output Parameters    : None                                                **
;*                                                                            **
;* Return parameter     : vector number of exception                          **
;*                                                                            **
;* Preconditions        : None                                                **
;*                                                                            **
;* Remarks              : Global Variable(s)     :                            **
;*                        None                                                **
;*                                                                            **
;*                        Function(s) invoked    :                            **
;*                        None                                                **
;*******************************************************************************  
    .section ".OS_TEXT_CODE"
    .text
    .align 4
    .thumb2
    .type Os_LoadCurrentContext_NTISR, $function
    
Os_LoadCurrentContext_NTISR:
    push    {r4-r9}
    ldr     r9, _PtrOsGulSaveLR_NTISR       ; _PtrGucOsInKernel[0]=C0, _PtrGucOsInKernel[1]=C1

    .if (OS_MULTICORE == STD_ON)
    push    {lr, r8, r10}
    bl      Os_GetCoreId ; store index to r10
    mov     r8, #0x4 ; uint32 index
    mul     r8, r8, r10
    add     r9, r9, r8
    pop     {lr, r8, r10}
    .endif

    str     lr, [r9]                    ; save return address in _PtrOsGulSaveLR_NTISR
    add     r9, r0, #40                 ; context address(src)
    ldmfd   r9, {r1-r8}                 ; r0-r3, r12, lr, pc, psr
    ldr     r9, [r0, #32]               ; sp(dst)
    stmfd   r9!, {r1-r8}                ; r0-r3, r12, lr, pc, psr -> exception return stack frame
    ldr     lr, [r0, #36]               ; EXC_RETURN
    mov     r1, r9
    pop     {r4-r9}
    ;load r1 in psp
    msr     psp, r1
    dsb
    isb
    bx      lr                           ; return user mode
    .endf Os_LoadCurrentContext_NTISR

;*******************************************************************************
;* Function Name        : Os_ReturnNTISRKernelStack                           **
;*                                                                            **
;* Service ID           : NA                                                  **
;*                                                                            **
;* Description          : This service is used to restore SP (MSP) and        **
;*                        change kernel mode for ISR CAT2 belong to           **
;*                        non-trusted application                             **
;*                                                                            **
;* Sync/Async           : NA                                                  **
;*                                                                            **
;* Re-entrancy          : Non Re-entrant                                      **
;*                                                                            **
;* Input Parameters     : NA                                                  **
;*                                                                            **
;* InOut parameter      : None                                                **
;*                                                                            **
;* Output Parameters    : None                                                **
;*                                                                            **
;* Return parameter     : vector number of exception                          **
;*                                                                            **
;* Preconditions        : None                                                **
;*                                                                            **
;* Remarks              : Global Variable(s)     :                            **
;*                        None                                                **
;*                                                                            **
;*                        Function(s) invoked    :                            **
;*                        None                                                **
;*******************************************************************************  
    .section ".OS_TEXT_CODE"
    .text
    .align 4
    .thumb2
    .type Os_ReturnNTISRKernelStack, $function
    
Os_ReturnNTISRKernelStack:
    push    {r4, r9}
    ldr     r4, _PtrOsGulSaveSp_NTISR
    ldr     r9, _PtrOsGulSaveLR_NTISR

    .if (OS_MULTICORE == STD_ON)
    push    {lr, r8, r10}
    bl      Os_GetCoreId ; store index to r10
    mov     r8, #0x4 ; uint32 index
    mul     r8, r8, r10
    add     r4, r4, r8
    add     r9, r9, r8
    pop     {lr, r8, r10}
    .endif    

    ldr     r4, [r4]                ; load SP is MSP
    ldr     r9, [r9]
    mov     lr, r9                 ; restore return address in lr
    mov     r3, r4
    pop     {r4, r9}
    msr     msp, r3                 ; restore SP is MSP
    dsb
    isb
    bx      lr                      ; return to pre-context kernel 
    .endf Os_ReturnNTISRKernelStack

.if (OS_MULTICORE == STD_ON)
;*******************************************************************************
;* Function Name        : Os_GetCoreId                                        **
;*                                                                            **
;* Service ID           : NA                                                  **
;*                                                                            **
;* Description          : Read CoreId register                                **
;*                                                                            **
;* Sync/Async           : NA                                                  **
;*                                                                            **
;* Re-entrancy          : NA                                                  **
;*                                                                            **
;* Input Parameters     : None                                                **
;*                                                                            **
;* InOut parameter      : None                                                **
;*                                                                            **
;* Output Parameters    : None                                                **
;*                                                                            **
;* Return parameter     : Store CoreId register in                            **
;*                        R10 (internally use r9 temp)                        **
;*                                                                            **
;* Preconditions        : None                                                **
;*                                                                            **
;* Remarks              : Global Variable(s)     :                            **
;*                        None                                                **
;*                                                                            **
;*                        Function(s) invoked    :                            **
;*                        None                                                **
;*******************************************************************************
    .section ".OS_API_CODE"
    .text
    .align 4
    .thumb2
    .type Os_GetCoreId, $function
Os_GetCoreId:
    push    {r9} ; CPUSS identify
    mov     r10, #0x0    
    ldr     r9, _PtrCoreid ; CPUSS identify : 0x0000_XXXX_0000_0000 {E,D,7,8}
    ldr     r9, [r9]
    ands    r9, r9, CORE_ID_MASK  ; Mask is 0x0F00
    lsr     r9, r9, 8             ; logical shift right by 8-bit
    cmp     r9, #0xE              ; 0xE : CM7_0, 0xD : CM7_1, 0x7 : CM7_2, 0x8 : CM7_3
    bne     _OS_CHECK_CORE_CM7_1
    b       _OS_CHECK_CORE_END

_OS_CHECK_CORE_CM7_1:
    cmp     r9, #0xD
    bne     _OS_CHECK_CORE_CM7_2
    mov     r10, #0x1
    b       _OS_CHECK_CORE_END

_OS_CHECK_CORE_CM7_2:
    cmp     r9, #0x7
    bne     _OS_CHECK_CORE_CM7_3
    mov     r10, #0x2
    b       _OS_CHECK_CORE_END

_OS_CHECK_CORE_CM7_3:
    cmp     r9, #0x8
    bne     _OS_CHECK_CORE_END ; default value in R0 is 0
    mov     r10, #0x3
    b       _OS_CHECK_CORE_END

_OS_CHECK_CORE_END:
    pop     {r9}
    bx      lr

    .endf Os_GetCoreId
.endif ;(OS_MULTICORE == STD_ON)

.end ;End of file Os_Arch_Except.s
