#include "types.h"

extern u8 lbl_80387DA4;
extern u8 lbl_80387DB8;

/* Transcription of the retail listing: one asm block per .fn, verbatim.
   mwcc inline asm cannot spell @sda21, so an SDA load is written
   sym@l(r0), which assembles to the identical word and relocation.
   Post: adopt_symtab -> adopt_sections -> reloc_table_adopt. */

asm void fn_80063654(void) {
    nofralloc
    stwu r1, -0xe0(r1)
    stfd f31, 0xd0(r1)
    psq_st f31, 0xd8(r1), 0, 0
    stfd f30, 0xc0(r1)
    psq_st f30, 0xc8(r1), 0, 0
    stfd f29, 0xb0(r1)
    psq_st f29, 0xb8(r1), 0, 0
    stfd f28, 0xa0(r1)
    psq_st f28, 0xa8(r1), 0, 0
    stfd f27, 0x90(r1)
    psq_st f27, 0x98(r1), 0, 0
    stfd f26, 0x80(r1)
    psq_st f26, 0x88(r1), 0, 0
    stfd f25, 0x70(r1)
    psq_st f25, 0x78(r1), 0, 0
    stfd f24, 0x60(r1)
    psq_st f24, 0x68(r1), 0, 0
    stfd f23, 0x50(r1)
    psq_st f23, 0x58(r1), 0, 0
    stfd f22, 0x40(r1)
    psq_st f22, 0x48(r1), 0, 0
    stfd f21, 0x30(r1)
    psq_st f21, 0x38(r1), 0, 0
    lha r8, 0x0(r7)
    fmr f11, f1
    fmr f10, f2
    cmpwi r8, 0x0
    ble _L800636E4
    subi r0, r8, 0x1
    mulli r0, r0, 0x6
    add r8, r6, r0
    psq_l f0, 0x0(r8), 0, 6
    psq_l f2, 0x4(r8), 0, 6
    psq_st f0, 0x14(r1), 0, 0
    stfs f2, 0x1c(r1)
    b _L80063708
    _L800636E4:
    addi r0, r8, 0x1
    mulli r0, r0, 0x6
    subf r8, r0, r6
    psq_l f0, 0x0(r8), 0, 6
    psq_l f2, 0x4(r8), 0, 6
    ps_neg f0, f0
    fneg f2, f2
    psq_st f0, 0x14(r1), 0, 0
    stfs f2, 0x1c(r1)
    _L80063708:
    lfs f23, 0x18(r1)
    lfs f26, 0x4(r4)
    lfs f22, 0x14(r1)
    fmuls f6, f23, f26
    lfs f25, 0x0(r4)
    lfs f21, 0x1c(r1)
    lfs f24, 0x8(r4)
    fmadds f7, f22, f25, f6
    lfs f6, lbl_80387DB8@l(r0)
    fmadds f7, f21, f24, f7
    fcmpo cr0, f7, f6
    bge _L80063BC4
    lha r0, 0xa(r7)
    fres f7, f7
    lfs f12, 0x4(r3)
    mulli r0, r0, 0xc
    lfs f31, 0x0(r3)
    lfs f28, 0x8(r3)
    lfs f6, lbl_80387DA4@l(r0)
    add r4, r5, r0
    lfs f13, 0x4(r4)
    lfs f30, 0x0(r4)
    fsubs f8, f13, f12
    lfs f27, 0x8(r4)
    fsubs f9, f30, f31
    fsubs f29, f27, f28
    fmuls f8, f8, f23
    fmadds f8, f9, f22, f8
    fmadds f8, f29, f21, f8
    fmuls f9, f8, f7
    fcmpo cr0, f9, f6
    cror eq, gt, eq
    bne _L80063BC4
    fcmpo cr0, f9, f10
    bge _L80063BC4
    fmadds f6, f25, f9, f31
    lha r3, 0x2(r7)
    fmadds f7, f26, f9, f12
    fmadds f8, f24, f9, f28
    cmpwi r3, 0x0
    fsubs f31, f6, f30
    fsubs f13, f7, f13
    fsubs f12, f8, f27
    stfs f31, 0x20(r1)
    stfs f13, 0x24(r1)
    stfs f12, 0x28(r1)
    ble _L800637E4
    subi r0, r3, 0x1
    mulli r0, r0, 0x6
    add r3, r6, r0
    psq_l f0, 0x0(r3), 0, 6
    psq_l f2, 0x4(r3), 0, 6
    psq_st f0, 0x8(r1), 0, 0
    stfs f2, 0x10(r1)
    b _L80063808
    _L800637E4:
    addi r0, r3, 0x1
    mulli r0, r0, 0x6
    subf r3, r0, r6
    psq_l f0, 0x0(r3), 0, 6
    psq_l f2, 0x4(r3), 0, 6
    ps_neg f0, f0
    fneg f2, f2
    psq_st f0, 0x8(r1), 0, 0
    stfs f2, 0x10(r1)
    _L80063808:
    psq_l f2, 0xc(r1), 0, 0
    psq_l f3, 0x20(r1), 0, 0
    psq_l f0, 0x8(r1), 0, 0
    ps_mul f4, f2, f3
    psq_l f1, 0x24(r1), 0, 0
    ps_merge10 f2, f2, f2
    lfs f12, lbl_80387DA4@l(r0)
    ps_msub f4, f0, f1, f4
    ps_merge10 f1, f1, f1
    fmuls f5, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x14(r1)
    fmsubs f5, f2, f3, f5
    lfs f2, 0x1c(r1)
    fmul f1, f1, f5
    fmadd f1, f2, f4, f1
    ps_merge10 f4, f4, f4
    fmadd f13, f0, f4, f1
    fcmpo cr0, f13, f12
    cror eq, gt, eq
    bne _L80063B34
    lha r0, 0xc(r7)
    lha r3, 0x4(r7)
    mulli r0, r0, 0xc
    cmpwi r3, 0x0
    add r4, r5, r0
    lfs f31, 0x0(r4)
    lfs f13, 0x4(r4)
    lfs f12, 0x8(r4)
    fsubs f31, f6, f31
    fsubs f13, f7, f13
    fsubs f12, f8, f12
    stfs f31, 0x20(r1)
    stfs f13, 0x24(r1)
    stfs f12, 0x28(r1)
    ble _L800638B8
    subi r0, r3, 0x1
    mulli r0, r0, 0x6
    add r3, r6, r0
    psq_l f0, 0x0(r3), 0, 6
    psq_l f2, 0x4(r3), 0, 6
    psq_st f0, 0x8(r1), 0, 0
    stfs f2, 0x10(r1)
    b _L800638DC
    _L800638B8:
    addi r0, r3, 0x1
    mulli r0, r0, 0x6
    subf r3, r0, r6
    psq_l f0, 0x0(r3), 0, 6
    psq_l f2, 0x4(r3), 0, 6
    ps_neg f0, f0
    fneg f2, f2
    psq_st f0, 0x8(r1), 0, 0
    stfs f2, 0x10(r1)
    _L800638DC:
    psq_l f2, 0xc(r1), 0, 0
    psq_l f3, 0x20(r1), 0, 0
    psq_l f0, 0x8(r1), 0, 0
    ps_mul f4, f2, f3
    psq_l f1, 0x24(r1), 0, 0
    ps_merge10 f2, f2, f2
    lfs f12, lbl_80387DA4@l(r0)
    ps_msub f4, f0, f1, f4
    ps_merge10 f1, f1, f1
    fmuls f5, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x14(r1)
    fmsubs f5, f2, f3, f5
    lfs f2, 0x1c(r1)
    fmul f1, f1, f5
    fmadd f1, f2, f4, f1
    ps_merge10 f4, f4, f4
    fmadd f13, f0, f4, f1
    fcmpo cr0, f13, f12
    cror eq, gt, eq
    bne _L80063AA0
    lha r0, 0xe(r7)
    lha r3, 0x6(r7)
    mulli r0, r0, 0xc
    cmpwi r3, 0x0
    add r4, r5, r0
    lfs f31, 0x0(r4)
    lfs f13, 0x4(r4)
    lfs f12, 0x8(r4)
    fsubs f31, f6, f31
    fsubs f7, f7, f13
    fsubs f6, f8, f12
    stfs f31, 0x20(r1)
    stfs f7, 0x24(r1)
    stfs f6, 0x28(r1)
    ble _L8006398C
    subi r0, r3, 0x1
    mulli r0, r0, 0x6
    add r3, r6, r0
    psq_l f0, 0x0(r3), 0, 6
    psq_l f2, 0x4(r3), 0, 6
    psq_st f0, 0x8(r1), 0, 0
    stfs f2, 0x10(r1)
    b _L800639B0
    _L8006398C:
    addi r0, r3, 0x1
    mulli r0, r0, 0x6
    subf r3, r0, r6
    psq_l f0, 0x0(r3), 0, 6
    psq_l f2, 0x4(r3), 0, 6
    ps_neg f0, f0
    fneg f2, f2
    psq_st f0, 0x8(r1), 0, 0
    stfs f2, 0x10(r1)
    _L800639B0:
    psq_l f2, 0xc(r1), 0, 0
    psq_l f3, 0x20(r1), 0, 0
    psq_l f0, 0x8(r1), 0, 0
    ps_mul f4, f2, f3
    psq_l f1, 0x24(r1), 0, 0
    ps_merge10 f2, f2, f2
    lfs f6, lbl_80387DA4@l(r0)
    ps_msub f4, f0, f1, f4
    ps_merge10 f1, f1, f1
    fmuls f5, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x14(r1)
    fmsubs f5, f2, f3, f5
    lfs f2, 0x1c(r1)
    fmul f1, f1, f5
    fmadd f1, f2, f4, f1
    ps_merge10 f4, f4, f4
    fmadd f7, f0, f4, f1
    fcmpo cr0, f7, f6
    cror eq, gt, eq
    bne _L80063A0C
    fmr f10, f9
    b _L80063BC4
    _L80063A0C:
    fneg f25, f11
    fcmpo cr0, f7, f25
    cror eq, gt, eq
    bne _L80063BC4
    lha r0, 0xa(r7)
    lfs f21, 0xc(r1)
    mulli r0, r0, 0xc
    lfs f7, 0x24(r1)
    lfs f6, 0x4(r4)
    fmuls f12, f21, f7
    lfs f22, 0x8(r1)
    add r3, r5, r0
    lfs f7, 0x4(r3)
    lfs f13, 0x20(r1)
    fsubs f6, f7, f6
    lfsx f8, r5, r0
    lfs f7, 0x0(r4)
    fmadds f12, f22, f13, f12
    lfs f23, 0x10(r1)
    lfs f13, 0x28(r1)
    fsubs f24, f8, f7
    lfs f8, 0x8(r3)
    fmuls f6, f21, f6
    lfs f7, 0x8(r4)
    fmadds f12, f23, f13, f12
    fsubs f7, f8, f7
    fmadds f6, f22, f24, f6
    fcmpo cr0, f12, f25
    fmadds f6, f23, f7, f6
    cror eq, gt, eq
    bne _L80063BC4
    fadds f6, f6, f11
    fcmpo cr0, f12, f6
    cror eq, lt, eq
    bne _L80063BC4
    fmr f10, f9
    b _L80063BC4
    _L80063AA0:
    fneg f24, f11
    fcmpo cr0, f13, f24
    cror eq, gt, eq
    bne _L80063BC4
    lha r0, 0xe(r7)
    lfs f21, 0xc(r1)
    mulli r0, r0, 0xc
    lfs f7, 0x24(r1)
    lfs f6, 0x4(r4)
    fmuls f12, f21, f7
    lfs f22, 0x8(r1)
    add r3, r5, r0
    lfs f7, 0x4(r3)
    lfs f13, 0x20(r1)
    fsubs f6, f7, f6
    lfsx f8, r5, r0
    lfs f7, 0x0(r4)
    fmadds f12, f22, f13, f12
    lfs f23, 0x10(r1)
    lfs f13, 0x28(r1)
    fsubs f25, f8, f7
    lfs f8, 0x8(r3)
    fmuls f6, f21, f6
    lfs f7, 0x8(r4)
    fmadds f12, f23, f13, f12
    fsubs f7, f8, f7
    fmadds f6, f22, f25, f6
    fcmpo cr0, f12, f24
    fmadds f6, f23, f7, f6
    cror eq, gt, eq
    bne _L80063BC4
    fadds f6, f6, f11
    fcmpo cr0, f12, f6
    cror eq, lt, eq
    bne _L80063BC4
    fmr f10, f9
    b _L80063BC4
    _L80063B34:
    fneg f24, f11
    fcmpo cr0, f13, f24
    cror eq, gt, eq
    bne _L80063BC4
    lha r0, 0xc(r7)
    lfs f21, 0xc(r1)
    mulli r0, r0, 0xc
    lfs f7, 0x24(r1)
    lfs f6, 0x4(r4)
    fmuls f12, f21, f7
    lfs f22, 0x8(r1)
    add r3, r5, r0
    lfs f7, 0x4(r3)
    lfs f13, 0x20(r1)
    fsubs f6, f7, f6
    lfsx f8, r5, r0
    lfs f7, 0x0(r4)
    fmadds f12, f22, f13, f12
    lfs f23, 0x10(r1)
    lfs f13, 0x28(r1)
    fsubs f25, f8, f7
    lfs f8, 0x8(r3)
    fmuls f6, f21, f6
    lfs f7, 0x8(r4)
    fmadds f12, f23, f13, f12
    fsubs f7, f8, f7
    fmadds f6, f22, f25, f6
    fcmpo cr0, f12, f24
    fmadds f6, f23, f7, f6
    cror eq, gt, eq
    bne _L80063BC4
    fadds f6, f6, f11
    fcmpo cr0, f12, f6
    cror eq, lt, eq
    bne _L80063BC4
    fmr f10, f9
    _L80063BC4:
    fmr f1, f10
    psq_l f31, 0xd8(r1), 0, 0
    lfd f31, 0xd0(r1)
    psq_l f30, 0xc8(r1), 0, 0
    lfd f30, 0xc0(r1)
    psq_l f29, 0xb8(r1), 0, 0
    lfd f29, 0xb0(r1)
    psq_l f28, 0xa8(r1), 0, 0
    lfd f28, 0xa0(r1)
    psq_l f27, 0x98(r1), 0, 0
    lfd f27, 0x90(r1)
    psq_l f26, 0x88(r1), 0, 0
    lfd f26, 0x80(r1)
    psq_l f25, 0x78(r1), 0, 0
    lfd f25, 0x70(r1)
    psq_l f24, 0x68(r1), 0, 0
    lfd f24, 0x60(r1)
    psq_l f23, 0x58(r1), 0, 0
    lfd f23, 0x50(r1)
    psq_l f22, 0x48(r1), 0, 0
    lfd f22, 0x40(r1)
    psq_l f21, 0x38(r1), 0, 0
    lfd f21, 0x30(r1)
    addi r1, r1, 0xe0
    blr
}
