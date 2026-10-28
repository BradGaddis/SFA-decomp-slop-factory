#include "types.h"

/* Packed-single vector add of three floats per element; the caller sets GQR7 to
 * a plain float pair, so the loop runs over 8-byte chunks. */
asm void fn_8016EE34(register f32 *dst, register f32 *src0, register f32 *src1,
                     register s32 n) {
    nofralloc
    stwu r1, -0x20(r1)
    subi dst, dst, 8
    subi src1, src1, 8
    subi src0, src0, 8
    slwi r10, n, 1
    add r10, r10, n
    addi r10, r10, 1
    srwi r10, r10, 1
    mtctr r10
loop:
    psq_lu f4, 8(dst), 0, 7
    psq_lu f5, 8(src0), 0, 7
    ps_add f6, f4, f5
    psq_stu f6, 8(src1), 0, 7
    bdnz loop
    addi r1, r1, 0x20
    blr
}
