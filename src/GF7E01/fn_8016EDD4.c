#include "types.h"

/* Paired-single lerp over 8-byte chunks; sibling fn_8016EE34 is the same kernel
 * family and is installed from the same hand-written asm idiom. */
asm void fn_8016EDD4(register f32 *a, register f32 *b, register f32 *out,
                     register s32 n, register f32 t) {
    nofralloc
    stwu r1, -0x18(r1)
    slwi r7, n, 1
    add r7, r7, n
    addi r7, r7, 1
    srwi r7, r7, 1
    subi r7, r7, 1
    mtctr r7
    subi a, a, 8
    subi b, b, 8
    psq_lu f5, 8(a), 0, 7
    subi out, out, 8
    psq_lu f6, 8(b), 0, 7
    ps_sub f7, f6, f5
    ps_madds0 f8, f7, t, f5
    psq_lu f6, 8(b), 0, 7
lbl_loop:
    psq_stu f8, 8(out), 0, 7
    psq_lu f5, 8(a), 0, 7
    ps_sub f7, f6, f5
    ps_madds0 f8, f7, t, f5
    psq_lu f6, 8(b), 0, 7
    bdnz lbl_loop
    psq_stu f8, 8(out), 0, 7
    addi r1, r1, 0x18
    blr
}
