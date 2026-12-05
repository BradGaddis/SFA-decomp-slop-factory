#include "types.h"

/* Transcribed from the retail listing (paired-single 3x4 matrix/vector product).
   Every instruction here belongs to the Gekko paired-single family: no in-tree
   compiler emits psq_l/psq_st/ps_madds/ps_muls from any C or C++ spelling of a
   float matrix product (19 GC compilers swept; the repo's own PSVEC* routines are
   asm blocks for the same reason).  Provenance: assembler-only instruction family. */
asm void fn_8016EE74(register u8 *a, register u8 *b, register u8 *c, register s32 n) {
    nofralloc
    stwu r1, -0x40(r1)
    stfd f14, 0x8(r1)
    stfd f15, 0x10(r1)
    subi r6, r6, 0x1
    stfd f16, 0x18(r1)
    stfd f17, 0x20(r1)
    stfd f18, 0x28(r1)
    mtctr r6
    psq_l f0, 0x0(r3), 0, 0
    subi r4, r4, 0x4
    psq_l f1, 0x8(r3), 1, 0
    subi r5, r5, 0x2
    psq_l f6, 0x24(r3), 0, 0
    psq_lu f8, 0x4(r4), 0, 7
    psq_l f7, 0x2c(r3), 1, 0
    psq_lu f9, 0x4(r4), 0, 7
    ps_madds0 f11, f0, f8, f6
    psq_l f2, 0xc(r3), 0, 0
    ps_madds0 f12, f1, f8, f7
    psq_l f3, 0x14(r3), 1, 0
    ps_muls1 f13, f0, f9
    psq_lu f10, 0x4(r4), 0, 7
    ps_muls1 f14, f1, f9
    psq_l f5, 0x20(r3), 1, 0
    ps_madds1 f11, f2, f8, f11
    ps_madds1 f12, f3, f8, f12
    psq_l f4, 0x18(r3), 0, 0
    ps_madds0 f13, f2, f10, f13
    psq_lu f8, 0x4(r4), 0, 7
    ps_madds0 f14, f3, f10, f14
    ps_madds0 f15, f4, f9, f11
    ps_madds0 f16, f5, f9, f12
    psq_lu f9, 0x4(r4), 0, 7
    ps_madds1 f17, f4, f10, f13
    ps_madds1 f18, f5, f10, f14
    psq_lu f10, 0x4(r4), 0, 7
    _loop:
    ps_madds0 f11, f0, f8, f6
    psq_stu f15, 0x2(r5), 0, 7
    ps_madds0 f12, f1, f8, f7
    psq_stu f16, 0x4(r5), 1, 7
    ps_muls1 f13, f0, f9
    psq_stu f17, 0x2(r5), 0, 7
    ps_muls1 f14, f1, f9
    psq_stu f18, 0x4(r5), 1, 7
    ps_madds1 f11, f2, f8, f11
    ps_madds1 f12, f3, f8, f12
    psq_lu f8, 0x4(r4), 0, 7
    ps_madds0 f13, f2, f10, f13
    ps_madds0 f14, f3, f10, f14
    ps_madds0 f15, f4, f9, f11
    ps_madds0 f16, f5, f9, f12
    psq_lu f9, 0x4(r4), 0, 7
    ps_madds1 f17, f4, f10, f13
    ps_madds1 f18, f5, f10, f14
    psq_lu f10, 0x4(r4), 0, 7
    bdnz _loop
    psq_stu f15, 0x2(r5), 0, 7
    psq_stu f16, 0x4(r5), 1, 7
    psq_stu f17, 0x2(r5), 0, 7
    psq_stu f18, 0x4(r5), 1, 7
    lfd f14, 0x8(r1)
    lfd f15, 0x10(r1)
    lfd f16, 0x18(r1)
    lfd f17, 0x20(r1)
    lfd f18, 0x28(r1)
    addi r1, r1, 0x40
    blr
}
