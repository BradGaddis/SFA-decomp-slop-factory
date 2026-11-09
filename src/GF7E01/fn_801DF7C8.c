#include "types.h"

/* The unit owns only .text.  This is the shipped hand-written time-base helper:
 * the immediately following unit fn_801DF824 is the same routine without the
 * final flag test, and is installed from the same asm idiom. */
__declspec(section ".data") extern s32 lbl_8037EF20;

asm u32 fn_801DF7C8(void) {
    nofralloc
    lis     r3, lbl_8037EF20@ha
    addi    r4, r3, lbl_8037EF20@l
    lwz     r0, 4(r4)
    cmpwi   r0, 0
    ble     lbl_ret
    lwz     r0, 0(r4)
    cmpwi   r0, -1
    beq     lbl_ret
lbl_time:
    mftb    r3, 269
    mftb    r0, 268
    mftb    r0, 269
    cmpw    r0, r3
    bne     lbl_time
lbl_ret:
    lwz     r3, 8(r4)
    li      r0, 0
    lwz     r5, 0xc(r4)
    li      r4, 1
    xor     r3, r3, r0
    xor     r0, r5, r4
    or      r3, r0, r3
    cntlzw  r3, r3
    srwi    r3, r3, 5
    blr
}
