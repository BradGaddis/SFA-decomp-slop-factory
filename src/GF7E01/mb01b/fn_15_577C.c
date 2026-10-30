#include "types.h"

extern void fn_8015F068();
extern void fn_801FFD40();
extern u8 lbl_15_rodata_140[];
extern u8 lbl_15_rodata_1E8[];
extern u8 lbl_15_rodata_1EC[];
extern u8 lbl_15_rodata_1F0[];
extern u8 lbl_15_rodata_1F4[];
extern u8 lbl_15_rodata_1F8[];
extern u8 lbl_15_rodata_1FC[];
extern u8 lbl_15_rodata_200[];
extern u8 lbl_15_rodata_204[];
extern u8 lbl_15_rodata_208[];
extern u8 lbl_15_rodata_70[];
extern u8 lbl_15_rodata_8C[];
extern u8 lbl_15_rodata_C8[];
extern u8 lbl_15_rodata_E0[];
extern u8 lbl_80385B08[];

asm void fn_15_577C(void) {
    nofralloc
    stwu r1, -0x130(r1)
    mflr r0
    stw r0, 0x134(r1)
    stfd f31, 0x120(r1)
    psq_st f31, 0x128(r1), 0, 0
    stfd f30, 0x110(r1)
    psq_st f30, 0x118(r1), 0, 0
    stfd f29, 0x100(r1)
    psq_st f29, 0x108(r1), 0, 0
    stfd f28, 0xf0(r1)
    psq_st f28, 0xf8(r1), 0, 0
    stfd f27, 0xe0(r1)
    psq_st f27, 0xe8(r1), 0, 0
    stmw r24, 0xc0(r1)
    mr r26, r3
    li r4, 0x0
    lwz r3, 0xc(r3)
    cmplwi r3, 0x0
    beq L_000057DC
    lwz r3, 0x0(r3)
    lwz r0, 0x10(r26)
    cmplw r3, r0
    bne L_000057DC
    li r4, 0x1
    L_000057DC:
    clrlwi. r0, r4, 24
    beq L_00005C90
    lis r4, lbl_80385B08@ha
    lfs f1, 0x0(r26)
    addi r6, r4, lbl_80385B08@l
    lis r3, lbl_15_rodata_1E8@ha
    lfs f0, 0x0(r6)
    addi r4, r3, lbl_15_rodata_1E8@l
    lis r3, lbl_15_rodata_E0@ha
    lis r5, lbl_15_rodata_70@ha
    fadds f0, f1, f0
    lfs f3, 0x0(r4)
    lfd f13, lbl_15_rodata_E0@l(r3)
    addi r4, r5, lbl_15_rodata_70@l
    li r0, 0x7
    mr r12, r26
    stfs f0, 0x0(r26)
    addi r11, r1, 0x60
    li r24, 0x0
    lis r3, 0x4330
    lfs f1, 0x80(r26)
    lfs f0, 0x20(r26)
    lfs f4, 0x84(r26)
    fsubs f5, f1, f0
    lfs f2, 0x24(r26)
    lfs f1, 0x88(r26)
    lfs f0, 0x28(r26)
    fsubs f2, f4, f2
    stfs f5, 0x2c(r1)
    fsubs f0, f1, f0
    lwz r10, 0x0(r4)
    stfs f2, 0x30(r1)
    lwz r7, 0x2c(r1)
    stfs f0, 0x34(r1)
    lwz r6, 0x30(r1)
    stw r7, 0x38(r1)
    lwz r5, 0x34(r1)
    stw r6, 0x3c(r1)
    lfs f0, 0x38(r1)
    stw r5, 0x40(r1)
    lfs f1, 0x3c(r1)
    fmuls f0, f0, f3
    lfs f2, 0x40(r1)
    fmuls f1, f1, f3
    lwz r9, 0x4(r4)
    fmuls f2, f2, f3
    lwz r8, 0x8(r4)
    lwz r7, 0xc(r4)
    frsp f29, f0
    lwz r6, 0x10(r4)
    frsp f11, f1
    lwz r5, 0x14(r4)
    frsp f9, f2
    lwz r4, 0x18(r4)
    stw r10, 0x60(r1)
    stw r9, 0x64(r1)
    stw r8, 0x68(r1)
    stw r7, 0x6c(r1)
    stw r6, 0x70(r1)
    stw r5, 0x74(r1)
    stw r4, 0x78(r1)
    mtctr r0
    L_000058D4:
    addi r0, r24, 0x1
    lfs f5, 0x0(r11)
    xoris r0, r0, 0x8000
    lfs f3, 0x9c(r26)
    stw r0, 0x84(r1)
    addi r11, r11, 0x4
    lfs f4, 0x98(r26)
    fmuls f28, f3, f5
    stw r3, 0x80(r1)
    addi r24, r24, 0x1
    fmuls f31, f4, f5
    lfs f4, 0xa0(r26)
    lfd f3, 0x80(r1)
    stw r0, 0x8c(r1)
    fmuls f27, f4, f5
    fsubs f3, f3, f13
    stw r3, 0x88(r1)
    lfs f4, 0x20(r26)
    fmuls f12, f29, f3
    lfd f3, 0x88(r1)
    stw r0, 0x94(r1)
    fsubs f5, f3, f13
    lfs f6, 0x24(r26)
    stw r3, 0x90(r1)
    frsp f3, f12
    lfs f7, 0x28(r26)
    fmuls f10, f11, f5
    lfd f8, 0x90(r1)
    fadds f5, f4, f3
    stfs f0, 0x8(r1)
    fsubs f8, f8, f13
    frsp f4, f10
    stfs f1, 0xc(r1)
    frsp f3, f5
    fmuls f8, f9, f8
    stfs f2, 0x10(r1)
    fadds f30, f6, f4
    fadds f3, f3, f31
    stfs f12, 0x14(r1)
    frsp f6, f8
    frsp f4, f30
    stfs f10, 0x18(r1)
    fadds f6, f7, f6
    stfs f3, 0x2c(r12)
    fadds f4, f4, f28
    stfs f8, 0x1c(r1)
    frsp f3, f6
    stfs f4, 0x30(r12)
    fadds f3, f3, f27
    stfs f5, 0x20(r1)
    stfs f30, 0x24(r1)
    stfs f3, 0x34(r12)
    addi r12, r12, 0xc
    stfs f6, 0x28(r1)
    bdnz L_000058D4
    lis r3, lbl_15_rodata_1EC@ha
    lis r4, lbl_15_rodata_8C@ha
    lfs f0, 0x0(r26)
    addi r9, r4, lbl_15_rodata_8C@l
    lfs f1, lbl_15_rodata_1EC@l(r3)
    lwz r3, 0x0(r9)
    fmuls f0, f1, f0
    lwz r8, 0x4(r9)
    lwz r7, 0x8(r9)
    lwz r6, 0xc(r9)
    fctiwz f0, f0
    lwz r5, 0x10(r9)
    lwz r4, 0x14(r9)
    lwz r0, 0x18(r9)
    stfd f0, 0x90(r1)
    stw r3, 0x44(r1)
    lwz r3, 0x94(r1)
    stw r8, 0x48(r1)
    stw r7, 0x4c(r1)
    stw r6, 0x50(r1)
    stw r5, 0x54(r1)
    stw r4, 0x58(r1)
    stw r0, 0x5c(r1)
    bl fn_8015F068
    lis r3, lbl_15_rodata_1F0@ha
    stfs f1, 0x44(r1)
    lfs f0, 0x0(r26)
    lfs f1, lbl_15_rodata_1F0@l(r3)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x88(r1)
    lwz r3, 0x8c(r1)
    bl fn_8015F068
    lis r3, lbl_15_rodata_1F4@ha
    stfs f1, 0x48(r1)
    lfs f0, 0x0(r26)
    lfs f1, lbl_15_rodata_1F4@l(r3)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x80(r1)
    lwz r3, 0x84(r1)
    bl fn_8015F068
    lis r3, lbl_15_rodata_1F8@ha
    stfs f1, 0x4c(r1)
    lfs f0, 0x0(r26)
    lfs f1, lbl_15_rodata_1F8@l(r3)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x98(r1)
    lwz r3, 0x9c(r1)
    bl fn_8015F068
    lis r3, lbl_15_rodata_1FC@ha
    stfs f1, 0x50(r1)
    lfs f0, 0x0(r26)
    lfs f1, lbl_15_rodata_1FC@l(r3)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0xa0(r1)
    lwz r3, 0xa4(r1)
    bl fn_8015F068
    lis r3, lbl_15_rodata_200@ha
    stfs f1, 0x54(r1)
    lfs f0, 0x0(r26)
    lfs f1, lbl_15_rodata_200@l(r3)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0xa8(r1)
    lwz r3, 0xac(r1)
    bl fn_8015F068
    lis r3, lbl_15_rodata_204@ha
    stfs f1, 0x58(r1)
    lfs f0, 0x0(r26)
    lfs f1, lbl_15_rodata_204@l(r3)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0xb0(r1)
    lwz r3, 0xb4(r1)
    bl fn_8015F068
    lis r5, lbl_15_rodata_140@ha
    lis r4, lbl_15_rodata_E0@ha
    addi r8, r5, lbl_15_rodata_140@l
    lis r3, lbl_15_rodata_C8@ha
    addi r5, r4, lbl_15_rodata_E0@l
    lis r7, 0x2492
    lis r6, 0x9249
    lis r4, lbl_15_rodata_208@ha
    stfs f1, 0x5c(r1)
    mr r28, r26
    lfs f29, 0x0(r8)
    addi r29, r7, 0x4925
    lfd f30, 0x0(r5)
    addi r30, r1, 0x44
    lfs f31, lbl_15_rodata_C8@l(r3)
    addi r31, r6, 0x2493
    addi r25, r4, lbl_15_rodata_208@l
    li r27, 0x0
    lis r24, 0x4330
    L_00005B34:
    mulhwu r4, r29, r27
    addi r6, r27, 0x1
    subfic r0, r27, 0x7
    lfs f0, 0x2c(r28)
    stw r24, 0xb0(r1)
    lfd f2, 0x0(r25)
    subf r3, r4, r27
    srwi r3, r3, 1
    mulhwu r5, r29, r6
    add r3, r3, r4
    srwi r3, r3, 2
    mulli r7, r3, 0x7
    subf r4, r5, r6
    mulhw r3, r31, r0
    srwi r4, r4, 1
    subf r7, r7, r27
    add r4, r4, r5
    slwi r5, r7, 2
    lfsx f1, r30, r5
    srwi r4, r4, 2
    fmadds f0, f29, f1, f0
    mulli r4, r4, 0x7
    add r0, r3, r0
    srawi r0, r0, 2
    stfs f0, 0x2c(r28)
    srwi r3, r0, 31
    subf r4, r4, r6
    lfs f0, 0x30(r28)
    add r0, r0, r3
    slwi r3, r4, 2
    xoris r0, r0, 0x8000
    lfsx f1, r30, r3
    stw r0, 0xb4(r1)
    fmadds f3, f29, f1, f0
    lfd f0, 0xb0(r1)
    fsub f1, f0, f30
    stfs f3, 0x30(r28)
    bl fn_801FFD40
    addi r4, r27, 0x2
    addi r27, r27, 0x1
    mulhwu r3, r29, r4
    lfs f0, 0x34(r28)
    cmpwi r27, 0x7
    subf r0, r3, r4
    srwi r0, r0, 1
    add r0, r0, r3
    srwi r0, r0, 2
    mulli r0, r0, 0x7
    subf r0, r0, r4
    slwi r0, r0, 2
    lfsx f2, r30, r0
    fmuls f2, f31, f2
    fmadd f0, f2, f1, f0
    frsp f0, f0
    stfs f0, 0x34(r28)
    addi r28, r28, 0xc
    blt L_00005B34
    lfs f5, 0x20(r26)
    lfs f0, 0x2c(r26)
    lfs f3, 0x24(r26)
    fsubs f0, f5, f0
    lfs f1, 0x30(r26)
    lfs f4, 0x28(r26)
    fsubs f2, f3, f1
    lfs f1, 0x34(r26)
    fadds f0, f5, f0
    fsubs f1, f4, f1
    fadds f2, f3, f2
    stfs f0, 0x14(r26)
    fadds f0, f4, f1
    stfs f2, 0x18(r26)
    stfs f0, 0x1c(r26)
    lfs f5, 0x80(r26)
    lfs f0, 0x74(r26)
    lfs f3, 0x84(r26)
    fsubs f0, f5, f0
    lfs f1, 0x78(r26)
    lfs f4, 0x88(r26)
    fsubs f2, f3, f1
    lfs f1, 0x7c(r26)
    fadds f0, f5, f0
    fsubs f1, f4, f1
    fadds f2, f3, f2
    stfs f0, 0x8c(r26)
    fadds f0, f4, f1
    stfs f2, 0x90(r26)
    stfs f0, 0x94(r26)
    L_00005C90:
    psq_l f31, 0x128(r1), 0, 0
    lfd f31, 0x120(r1)
    psq_l f30, 0x118(r1), 0, 0
    lfd f30, 0x110(r1)
    psq_l f29, 0x108(r1), 0, 0
    lfd f29, 0x100(r1)
    psq_l f28, 0xf8(r1), 0, 0
    lfd f28, 0xf0(r1)
    psq_l f27, 0xe8(r1), 0, 0
    lfd f27, 0xe0(r1)
    lmw r24, 0xc0(r1)
    lwz r0, 0x134(r1)
    mtlr r0
    addi r1, r1, 0x130
    blr
}
