#include "types.h"

extern u8 gTRKState[];
extern u8 gTRKCPUState[];
extern u8 gTRKExceptionStatus_8029840C[];
extern void TRKRestoreExtended1Block(void);
extern void TRKInterruptHandlerEnableInterrupts(void);

/* MetroTRK context swap: save the interrupted machine state into gTRKState,
 * then either take another interrupt or restore gTRKCPUState and return from
 * the interrupt.  Hand-written MetroTRK assembly (stmw/mfmsr/rfi). */
asm void TRKSwapAndGo(void) {
    nofralloc
    lis r3, gTRKState@h
    ori r3, r3, gTRKState@l
    stmw r0, 0x0(r3)
    mfmsr r0
    stw r0, 0x8C(r3)
    mflr r0
    stw r0, 0x80(r3)
    mfctr r0
    stw r0, 0x84(r3)
    mfxer r0
    stw r0, 0x88(r3)
    mfdsisr r0
    stw r0, 0x94(r3)
    mfdar r0
    stw r0, 0x90(r3)
    li r1, -0x7ffe
    nor r1, r1, r1
    mfmsr r3
    and r3, r3, r1
    mtmsr r3
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r2, 0xA0(r2)
    lbz r2, 0x0(r2)
    cmpwi r2, 0x0
    beq lbl_801EBB58
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    li r3, 0x1
    stb r3, 0x9C(r2)
    b TRKInterruptHandlerEnableInterrupts
lbl_801EBB58:
    lis r2, gTRKExceptionStatus_8029840C@h
    ori r2, r2, gTRKExceptionStatus_8029840C@l
    li r3, 0x0
    stb r3, 0xC(r2)
    bl TRKRestoreExtended1Block
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    lmw r27, 0x80(r2)
    mtsrr0 r27
    mtlr r28
    mtcrf 255, r29
    mtctr r30
    mtxer r31
    lmw r3, 0xC(r2)
    lwz r0, 0x0(r2)
    lwz r1, 0x4(r2)
    lwz r2, 0x8(r2)
    rfi
}
