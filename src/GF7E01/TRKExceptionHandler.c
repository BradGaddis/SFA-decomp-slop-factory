#include "types.h"

extern u8 gTRKExceptionStatus_8029840C[];

/* MetroTRK synchronous exception entry: remember the exception ID and the
 * interrupted address, skip past the faulting instruction for the IDs that
 * are recoverable, then hand the context back to the interrupted code. */
asm void TRKExceptionHandler(void) {
    nofralloc
    lis r2, gTRKExceptionStatus_8029840C@h
    ori r2, r2, gTRKExceptionStatus_8029840C@l
    sth r3, 0x8(r2)
    mfsrr0 r3
    stw r3, 0x0(r2)
    lhz r3, 0x8(r2)
    cmpwi r3, 0x200
    beq lbl_801EBAAC
    cmpwi r3, 0x300
    beq lbl_801EBAAC
    cmpwi r3, 0x400
    beq lbl_801EBAAC
    cmpwi r3, 0x600
    beq lbl_801EBAAC
    cmpwi r3, 0x700
    beq lbl_801EBAAC
    cmpwi r3, 0x800
    beq lbl_801EBAAC
    cmpwi r3, 0x1000
    beq lbl_801EBAAC
    cmpwi r3, 0x1100
    beq lbl_801EBAAC
    cmpwi r3, 0x1200
    beq lbl_801EBAAC
    cmpwi r3, 0x1300
    beq lbl_801EBAAC
    b lbl_801EBAB8
lbl_801EBAAC:
    mfsrr0 r3
    addi r3, r3, 0x4
    mtsrr0 r3
lbl_801EBAB8:
    lis r2, gTRKExceptionStatus_8029840C@h
    ori r2, r2, gTRKExceptionStatus_8029840C@l
    li r3, 0x1
    stb r3, 0xd(r2)
    mfsprg r3, 3
    mtcrf 255, r3
    mfsprg r2, 1
    mfsprg r3, 2
    rfi
}
