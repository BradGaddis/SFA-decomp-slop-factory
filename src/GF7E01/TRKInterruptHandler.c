#include "types.h"

extern void TRKUARTInterruptHandler(void);
extern void TRKExceptionHandler(void);
extern void TRKSaveExtended1Block(void);
extern void TRKPostInterruptEvent(void);
extern u8 gTRKState[];
extern u8 gTRKCPUState[];
extern u8 gTRKSaveState[];
extern u8 gTRKExceptionStatus_8029840C[];
extern u16 TRK_saved_exceptionID_803839E0;

asm void TRKInterruptHandler(void) {
    nofralloc
    mtsrr0 r2
    mtsrr1 r4
    mfsprg r4, 3
    mfcr r2
    mtsprg 3, r2
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r2, 0x8c(r2)
    ori r2, r2, 0x8002
    xori r2, r2, 0x8002
    sync
    mtmsr r2
    sync
    lis r2, TRK_saved_exceptionID_803839E0@h
    ori r2, r2, TRK_saved_exceptionID_803839E0@l
    sth r3, 0x0(r2)
    cmpwi r3, 0x500
    bne loc_801EB974
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    mflr r3
    stw r3, 0x42c(r2)
    bl TRKUARTInterruptHandler
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    lwz r3, 0x42c(r2)
    mtlr r3
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r2, 0xa0(r2)
    lbz r2, 0x0(r2)
    cmpwi r2, 0x0
    beq loc_801EB958
    lis r2, gTRKExceptionStatus_8029840C@h
    ori r2, r2, gTRKExceptionStatus_8029840C@l
    lbz r2, 0xc(r2)
    cmpwi r2, 0x1
    beq loc_801EB958
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    li r3, 0x1
    stb r3, 0x9c(r2)
    b loc_801EB974
loc_801EB958:
    lis r2, gTRKSaveState@h
    ori r2, r2, gTRKSaveState@l
    lwz r3, 0x88(r2)
    mtcrf 255, r3
    lwz r3, 0xc(r2)
    lwz r2, 0x8(r2)
    rfi
loc_801EB974:
    lis r2, TRK_saved_exceptionID_803839E0@h
    ori r2, r2, TRK_saved_exceptionID_803839E0@l
    lhz r3, 0x0(r2)
    lis r2, gTRKExceptionStatus_8029840C@h
    ori r2, r2, gTRKExceptionStatus_8029840C@l
    lbz r2, 0xc(r2)
    cmpwi r2, 0x0
    bne TRKExceptionHandler
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    stw r0, 0x0(r2)
    stw r1, 0x4(r2)
    mfsprg r0, 1
    stw r0, 0x8(r2)
    sth r3, 0x2f8(r2)
    sth r3, 0x2fa(r2)
    mfsprg r0, 2
    stw r0, 0xc(r2)
    stmw r4, 0x10(r2)
    mfsrr0 r27
    mflr r28
    mfsprg r29, 3
    mfctr r30
    mfxer r31
    stmw r27, 0x80(r2)
    bl TRKSaveExtended1Block
    lis r2, gTRKExceptionStatus_8029840C@h
    ori r2, r2, gTRKExceptionStatus_8029840C@l
    li r3, 0x1
    stb r3, 0xc(r2)
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r0, 0x8c(r2)
    sync
    mtmsr r0
    sync
    lwz r0, 0x80(r2)
    mtlr r0
    lwz r0, 0x84(r2)
    mtctr r0
    lwz r0, 0x88(r2)
    mtxer r0
    lwz r0, 0x94(r2)
    mtdsisr r0
    lwz r0, 0x90(r2)
    mtdar r0
    lmw r3, 0xc(r2)
    lwz r0, 0x0(r2)
    lwz r1, 0x4(r2)
    lwz r2, 0x8(r2)
    b TRKPostInterruptEvent
}
