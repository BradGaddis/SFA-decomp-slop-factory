#include "types.h"

__declspec(section ".data") extern s32 lbl_8037EF20;
__declspec(section ".data") extern s32 lbl_8037EF24;

asm void fn_801DF824(void) {
    nofralloc
    lis     r3, lbl_8037EF24@ha
    lwz     r0, lbl_8037EF24@l(r3)
    cmpwi   r0, 0
    ble     lbl_ret
    lis     r3, lbl_8037EF20@ha
    lwz     r0, lbl_8037EF20@l(r3)
    cmpwi   r0, -1
    bne     lbl_time
lbl_ret:
    li      r4, 0
    li      r3, 0
    blr
lbl_time:
    mftb    r3, 269
    mftb    r4, 268
    mftb    r0, 269
    cmpw    r0, r3
    bne     lbl_time
    blr
}
