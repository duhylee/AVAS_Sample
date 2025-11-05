;*******************************************************************************
;                                                                              ;
;  (C) 2021 HYUNDAI AUTOEVER Corp.                                             ;
;  Confidential Proprietary Information. Distribution Limited.                 ;
;  This source code is permitted to be used only in projects contracted        ;
;  with Hyundai Autoever, and any other use is prohibited.                     ;
;  If you use it for other purposes or change the source code,                 ;
;  you may take legal responsibility.                                          ;
;  In this case, There is no warranty and technical support.                   ;
;                                                                              ;
;  SRC-MODULE: OsImp_Arch_InitSram.s                                           ;
;                                                                              ;
;  TARGET    : CYTxxx                                                          ;
;                                                                              ;
;  PRODUCT   : AUTOSAR OS Improvement Code                                     ;
;                                                                              ;
;  PURPOSE   : SRAM ECC Initialization                                         ;
;                                                                              ;
;  PLATFORM DEPENDANT [yes/no]: Yes                                            ;
;                                                                              ;
;  TO BE CHANGED BY USER [yes/no]: No                                          ;
;                                                                              ;
;*******************************************************************************

;*******************************************************************************
;                      Revision History
;*******************************************************************************
; Revision  Date           By            Description
;*******************************************************************************
; 1.0.0     11-Jul-2024    YE.Lee        #CP44-8032, CP44-15275               **
;*******************************************************************************

;*******************************************************************************
;                      Include Section
;*******************************************************************************
  .thumb2

  .globl OsImp_InitRamSector32
  .globl OsImp_ResetMCU
  .globl OsImp_Ram_Sector_Por_Count
  .globl OsImp_GaaRamSectorInitPowerOnReset


  ; Reset Cause Observation Register
  .set OSIMP_RES_CAUSE                    0x40261800
  ; Reset Cause Mask which SRAM Retention not supported
  ; - PORVDDD[30], STRUCT_XRES[29], PXRES[28], OCD[23:24], OVD[20:22], BOD[17:19], XRES[16], WDT[0]
  .set OSIMP_RES_CAUSE_NO_RETENTION_MASK  0x71FF0001
  ; Reset Cause Observation Register 2
  .set OSIMP_RES_CAUSE2                   0x40261804
  ; Reset Cause 2 Mask which SRAM Retention not supported
  ; - CSV_REF[16]
  .set OSIMP_RES_CAUSE2_NO_RETENTION_MASK 0x00010000
  ; All Reset Reason of RES_CAUSE
  .set OSIMP_SRSS_RES_CAUSE_ALL_MASK      0x77FF01FF
  ; All Reset Reason of RES_CAUSE2
  .set OSIMP_SRSS_RES_CAUSE2_ALL_MASK     0x0001FFFF

  ; RAM0 Power Control register
  .set OSIMP_CPUSS_RAM0_PWR_MACRO_CTL     0x40201340
  ; RAM1 Power Control register
  .set OSIMP_CPUSS_RAM1_PWR_CTL           0x40201388
  ; ECC_EN mask of the RAM Control register
  .set OSIMP_CPUSS_RAM_CTL_ECC_EN_MASK    0x00010000
  ; Power Control value (VECTKEY|RETAINED) for RETAINED
  .set OSIMP_CPUSS_PWR_CTL_RETAINED       0x05FA0002
  ; Count of RAM0_PWR_MACRO_CTL
  .set OSIMP_RAM0_PWR_MACRO_CTL_COUNT     16

  ; Application Interrupt and Reset Control Register, AIRCR
  .set OSIMP_CMx_AIRCR                    0xE000ED0C
  ; AIRCR value(VECTKEY|SYSRESETREQ) for SW Reset
  .set OSIMP_CMx_AIRCR_SYSRESETREQ        0x05FA0004

  ; WDT_CTL
  .set OSIMP_SRSS_WDT_CTL                          0x4026C000
  ; WDT LOCK
  .set OSIMP_SRSS_WDT_LOCK                         0x4026C040
  ; WDT UPPER LIMIT
  .set OSIMP_SRSS_WDT_UPPER_LIMIT                  0x4026C008
  ; WDT CONFIG
  .set OSIMP_SRSS_WDT_CONFIG                       0x4026C010
  ; PWR HIBERNATE REASON
  .set OSIMP_PWR_HIBERNATE                         0x40261008

  ; WDT LOCK step#1
  .set OSIMP_SRSS_WDT_LOCK_ONE                     0x1
  ; WDT LOCK step#2
  .set OSIMP_SRSS_WDT_LOCK_TWO                     0x2
  ; WDT LOCK step#3
  .set OSIMP_SRSS_WDT_LOCK_THREE                   0x3
  ; WDT DISABLE
  .set OSIMP_SRSS_WDT_CTL_DISABLE                  0x0
  ; WDT ENABLE
  .set OSIMP_SRSS_WDT_CTL_ENABLE                   0x80000001
  ; WDT UPPER LIMIT 0
  .set OSIMP_SRSS_WDT_UPPER_LIMIT_ZERO             0x0
  ; WDT UPPER ACTION RESET
  .set OSIMP_SRSS_WDT_CONFIR_UPPER_ACTION_RESET    0x10
  ; PWR HIBERNATE REASON mask
  .set OSIMP_PWR_HIBERNATE_MASK                    0x000000FF

;***************************************************************************//**
;* Function Name        : OsImp_InitRamSector32
;*
;* Service ID           : NA
;*
;* Description          : This function initialize RAM in 32byte units.
;*                        r0 ~ r11 are used
;*
;* Sync/Async           : Synchronous
;*
;* Re-entrancy          : Non Re-entrant
;*
;* @param [in]            ramSectorCount : Length of OsImp_RamSectorType array
;* @param [in]            ramSector      : Pointer of OsImp_RamSectorType array
;*
;* @return              : void
;*
;* @pre                 : None
;*
;* @remarks             : Global Variable(s)     :
;*                        None
;*
;*                        Function(s) invoked    :
;*                        None
;*******************************************************************************
  .align 1
  .thumb2
  .type OsImp_InitRamSector32, $function
OsImp_InitRamSector32:
L1: 	; while (OsImp_Ram_Sector_Por_Count > 0)
  cmp   r0, #0
  beq   L3

  ; read values for RAM init.
  ldr   r4, [r1]        ; ulDefaultValue
  mov   r5, r4
  mov   r6, r4
  mov   r7, r4
  mov   r8, r4
  mov   r9, r4
  mov   r10, r4
  mov   r11, r4
  ldr   r2, [r1, #0x4] 	; ulBaseAddress
  ldr   r3, [r1, #0x8] 	; ulSize
  add   r3, r2, r3      ; End address of RAM area
L2:
  ; clear RAM area
  stmdb r3!, {r4-r11}
  cmp   r2, r3
  bne   L2

  ; continue loop
  sub   r0, r0, #0x1
  add   r1, r1, #0xc    ; Sizeof_OsImp_RamSectorType == 12
  b     L1
L3:
  bx    lr

.endf OsImp_InitRamSector32

; Label Address
.align 4
_PtrGusOsImpRamSectorPorCount             .word    OsImp_Ram_Sector_Por_Count
_PtrOsImpGaaRamSectorInitPowerOnReset     .word    OsImp_GaaRamSectorInitPowerOnReset

;***************************************************************************//**
;* Function Name        : __ghs_board_memory_init
;*
;* Service ID           : NA
;*
;* Description          : Code to initialize all internal RAM
;*                        and set ECC detection
;*
;* Sync/Async           : Synchronous
;*
;* Re-entrancy          : Non Re-entrant
;*
;* Parameters           : None
;*
;* @return              : void
;*
;* @pre                 : This must be executed before using RAM to avoid
;*                        ECC errors.
;*
;* @remarks             : Global Variable(s)     :
;*                        OsImp_Ram_Sector_Por_Count,
;*                        OsImp_GaaRamSectorInitPowerOnReset
;*
;*                        Function(s) invoked    :
;*                        OsImp_InitRamSector32(),
;*******************************************************************************
  .globl __ghs_board_memory_init
__ghs_board_memory_init:
  mov   r12, lr 	; save pc register because stack area will be deleted

  ;------------------------------------------------
  ; Initialize RAM
  ;------------------------------------------------
  ; Check whether PowerOnReset(Reset which SRAM not retained) was occured
  ldr   r0, =OSIMP_RES_CAUSE
  ldr   r0, [r0]
  ldr   r1, =OSIMP_RES_CAUSE_NO_RETENTION_MASK
  ands  r2, r0, r1
  bne   PowerOnReset 	; PowerOnReset was occured
  ldr   r0, =OSIMP_RES_CAUSE2
  ldr   r0, [r0]
  ldr   r1, =OSIMP_RES_CAUSE2_NO_RETENTION_MASK
  ands  r2, r0, r1
  bne   PowerOnReset 	; PowerOnReset was occured
  ;Check hibernate reset
  ;(OS_RES_CAUSE == 0 && OS_RES_CAUSE2 == 0 && OS_PWR_HIBERNATE != 0) -> POR
  ldr   r0, =OSIMP_RES_CAUSE
  ldr   r0, [r0]
  ldr   r1, =OSIMP_SRSS_RES_CAUSE_ALL_MASK
  ands  r2, r0, r1

  ldr   r0, =OSIMP_RES_CAUSE2
  ldr   r0, [r0]
  ldr   r1, =OSIMP_SRSS_RES_CAUSE2_ALL_MASK
  ands  r3, r0, r1
  orr   r2, r2, r3
  cmp   r2, #0
  bne   PassRamInit
  
  ldr   r0, =OSIMP_PWR_HIBERNATE
  ldr   r0, [r0]
  ldr   r1, =OSIMP_PWR_HIBERNATE_MASK
  ands  r2, r0, r1
  bne   PowerOnReset 	; PowerOnReset was occured

  ; Go to EndClearRam
  b     PassRamInit

PowerOnReset:
  ; Call OsImp_InitRamSector32()
  ldr   r0, _PtrGusOsImpRamSectorPorCount
  ldr   r0, [r0]
  ldr   r1, _PtrOsImpGaaRamSectorInitPowerOnReset
  bl 	  OsImp_InitRamSector32

PassRamInit:

  mov   lr, r12 	; restore lr register
  bx    lr

;***************************************************************************//**
;* Function Name        : OsImp_ResetMCU
;*
;* Service ID           : NA
;*
;* Description          : This function performs SW reset
;*                        1. Check the RAMx_STATUS.WBEMPTY register and wait
;*                           until the WB_EMPTY bit becomes 1
;*                        2. When WB_EMPTY bit becomes 1, set the retained mode
;*                           to the RAM0_PWR_MACRO_CTLy or RAMx_PWR_CTL register
;*                        3. Issue the software reset.
;*
;* Sync/Async           : Synchronous
;*
;* Re-entrancy          : Non Re-entrant
;*
;* Parameters           : None
;*
;* @return              : void
;*
;* @pre                 : None
;*
;* @remarks             : Global Variable(s)     :
;*                        None
;*
;*                        Function(s) invoked    :
;*                        None
;*******************************************************************************
  .align 1
  .thumb2
  .type OsImp_ResetMCU, $function

OsImp_ResetMCU:
  ldr   r1, =OSIMP_CPUSS_RAM_CTL_ECC_EN_MASK

  ; Set all RAM power status to RETAINED
  ldr 	r0, =OSIMP_CPUSS_RAM0_PWR_MACRO_CTL
  ldr 	r1, =OSIMP_CPUSS_PWR_CTL_RETAINED

  ldr   r2, =OSIMP_RAM0_PWR_MACRO_CTL_COUNT
Ram0PwrMacroCtlLoop:
  str 	r1, [r0]
  add   r0, r0, #0x4 ; OSIMP_CPUSS_RAM0_PWR_MACRO_CTL++
  sub   r2, r2, #0x1
  cmp   r2, #0
  bne   Ram0PwrMacroCtlLoop

  ldr 	r0, =OSIMP_CPUSS_RAM1_PWR_CTL
  str 	r1, [r0]

  ; 1. unlock 
  ldr   r0, =OSIMP_SRSS_WDT_LOCK
  ldr   r1, =OSIMP_SRSS_WDT_LOCK_ONE
  str   r1, [r0]
  ldr   r1, =OSIMP_SRSS_WDT_LOCK_TWO
  str   r1, [r0]

  ; 2. disable wdt
  ldr   r0, =OSIMP_SRSS_WDT_CTL
  ldr   r1, =OSIMP_SRSS_WDT_CTL_DISABLE
  str   r1, [r0]

  ; 3. set upper limit 0
  ldr   r0, =OSIMP_SRSS_WDT_UPPER_LIMIT
  ldr   r1, =OSIMP_SRSS_WDT_UPPER_LIMIT_ZERO
  str   r1, [r0]

  ; 4. set action (reset)
  ldr   r0, =OSIMP_SRSS_WDT_CONFIG
  ldr   r1, =OSIMP_SRSS_WDT_CONFIR_UPPER_ACTION_RESET
  str   r1, [r0]

  ; 5. enble wdt
  ldr   r0, =OSIMP_SRSS_WDT_CTL
  ldr   r1, =OSIMP_SRSS_WDT_CTL_ENABLE
  str   r1, [r0]

  ; 6. lock 
  ldr   r0, =OSIMP_SRSS_WDT_LOCK
  ldr   r1, =OSIMP_SRSS_WDT_LOCK_THREE
  str   r1, [r0]

WaitWDT:
  ; wait WDT
  b     WaitWDT

  ; never reached
  bx 	lr
.endf OsImp_ResetMCU

.end
