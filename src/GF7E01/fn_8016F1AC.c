#include "types.h"



asm void fn_8016F1AC(void) {
    nofralloc
    stwu r1, -0xa0(r1)
    stfd f14, 0x8(r1)
    stfd f15, 0x10(r1)
    stfd f16, 0x18(r1)
    stfd f17, 0x20(r1)
    stfd f18, 0x28(r1)
    stfd f19, 0x30(r1)
    stfd f20, 0x38(r1)
    stfd f21, 0x40(r1)
    subi r7, r7, 0x1
    stfd f22, 0x48(r1)
    stfd f23, 0x50(r1)
    mtctr r4
    psq_l f0, 0x0(r3), 0, 0
    subi r5, r5, 0x4
    psq_l f1, 0x8(r3), 1, 0
    psq_l f6, 0x24(r3), 0, 0
    psq_l f7, 0x2c(r3), 1, 0
    psq_lu f8, 0x4(r5), 0, 7
    psq_lu f9, 0x4(r5), 0, 7
    psq_l f2, 0xc(r3), 0, 0
    psq_l f3, 0x14(r3), 1, 0
    psq_lu f10, 0x4(r5), 0, 7
    psq_l f5, 0x20(r3), 1, 0
    psq_l f4, 0x18(r3), 0, 0
    L_8016F210:
    ps_madds0 f11, f0, f8, f6
    psq_lu f23, 0x1(r7), 1, 6
    ps_madds0 f12, f1, f8, f7
    ps_muls1 f13, f0, f9
    psq_l f19, 0x0(r6), 0, 7
    ps_muls1 f14, f1, f9
    ps_madds1 f11, f2, f8, f11
    ps_madds1 f12, f3, f8, f12
    psq_l f20, 0x4(r6), 1, 7
    ps_madds0 f13, f2, f10, f13
    ps_madds0 f14, f3, f10, f14
    psq_l f21, 0x6(r6), 0, 7
    ps_madds0 f15, f4, f9, f11
    ps_madds0 f16, f5, f9, f12
    ps_madds1 f17, f4, f10, f13
    ps_madds1 f18, f5, f10, f14
    psq_l f22, 0xa(r6), 1, 7
    ps_madds0 f19, f15, f23, f19
    psq_lu f8, 0x4(r5), 0, 7
    ps_madds0 f20, f16, f23, f20
    psq_lu f9, 0x4(r5), 0, 7
    ps_madds0 f21, f17, f23, f21
    psq_lu f10, 0x4(r5), 0, 7
    ps_madds0 f22, f18, f23, f22
    psq_st f19, 0x0(r6), 0, 7
    psq_st f20, 0x4(r6), 1, 7
    psq_st f21, 0x6(r6), 0, 7
    psq_st f22, 0xa(r6), 1, 7
    dcbst r0, r6
    addi r6, r6, 0xc
    bdnz L_8016F210
    lfd f14, 0x8(r1)
    lfd f15, 0x10(r1)
    lfd f16, 0x18(r1)
    lfd f17, 0x20(r1)
    lfd f18, 0x28(r1)
    lfd f19, 0x30(r1)
    lfd f20, 0x38(r1)
    lfd f21, 0x40(r1)
    lfd f22, 0x48(r1)
    lfd f23, 0x50(r1)
    addi r1, r1, 0xa0
    blr
}
