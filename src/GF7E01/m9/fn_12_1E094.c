#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 s10y_d_lbl_12_data_CE8[];
extern u8 s10y_d_lbl_12_data_CF8[];
extern u8 s10y_d_lbl_12_rodata_C18[];
extern u8 s10y_d_lbl_12_rodata_C1C[];
extern u8 s10y_d_lbl_12_rodata_C20[];
extern u8 s10y_d_lbl_12_rodata_C30[];
extern u8 s10y_d_lbl_12_rodata_C3C[];
extern u8 s10y_d_lbl_12_rodata_C40[];
extern u8 s10y_d_lbl_12_rodata_C44[];
extern u8 s10y_d_lbl_12_rodata_C48[];
extern u8 s10y_d_lbl_12_rodata_C4C[];
extern u8 s10y_d_lbl_12_rodata_C50[];
extern u8 s10y_d_lbl_8021D1E0[];
extern u8 s10y_d_lbl_802CD9C0[];
extern u8 s10y_d_lbl_80385190[];
extern void fn_12_1DC2C(void);
extern void fn_800131C4(void);
extern void fn_80013454(void);
extern void fn_8001475C(void);
extern void fn_8015D214(void);
extern void fn_8015F068(void);
extern void fn_801723C0(void);

asm void fn_12_1E094(void) {
    nofralloc
    stwu r1, -0x170(r1)
    mflr r0
    stw r0, 0x174(r1)
    stfd f31, 0x160(r1)
    psq_st f31, 0x168(r1), 0, 0
    stfd f30, 0x150(r1)
    psq_st f30, 0x158(r1), 0, 0
    stfd f29, 0x140(r1)
    psq_st f29, 0x148(r1), 0, 0
    stfd f28, 0x130(r1)
    psq_st f28, 0x138(r1), 0, 0
    stfd f27, 0x120(r1)
    psq_st f27, 0x128(r1), 0, 0
    stfd f26, 0x110(r1)
    psq_st f26, 0x118(r1), 0, 0
    stfd f25, 0x100(r1)
    psq_st f25, 0x108(r1), 0, 0
    stfd f24, 0xf0(r1)
    psq_st f24, 0xf8(r1), 0, 0
    stfd f23, 0xe0(r1)
    psq_st f23, 0xe8(r1), 0, 0
    stmw r23, 0xbc(r1)
    lis r5, s10y_d_lbl_12_rodata_C18@ha
    lis r4, s10y_d_lbl_12_rodata_C1C@ha
    lfs f1, s10y_d_lbl_12_rodata_C18@l(r5)
    mr r31, r3
    lfs f0, s10y_d_lbl_12_rodata_C1C@l(r4)
    addi r3, r1, 0x48
    stfs f1, 0x48(r1)
    mr r4, r3
    addi r5, r31, 0xc0
    stfs f0, 0x4c(r1)
    stfs f1, 0x50(r1)
    bl fn_800131C4
    lwz r0, 0x128(r31)
    slwi r3, r0, 5
    bl fn_8015F068
    lis r4, s10y_d_lbl_12_rodata_C44@ha
    lis r3, s10y_d_lbl_12_rodata_C40@ha
    lfs f3, s10y_d_lbl_12_rodata_C44@l(r4)
    lis r7, s10y_d_lbl_12_rodata_C48@ha
    lfs f2, s10y_d_lbl_12_rodata_C40@l(r3)
    lis r4, s10y_d_lbl_12_rodata_C3C@ha
    lfs f4, 0xe4(r31)
    lis r3, s10y_d_lbl_12_rodata_C20@ha
    fmadds f24, f3, f1, f2
    lfs f0, 0xcc(r31)
    addi r8, r7, s10y_d_lbl_12_rodata_C48@l
    lis r6, s10y_d_lbl_12_rodata_C30@ha
    fadds f27, f4, f0
    addi r7, r6, s10y_d_lbl_12_rodata_C30@l
    lis r5, s10y_d_lbl_12_rodata_C4C@ha
    lis r9, s10y_d_lbl_802CD9C0@ha
    addi r6, r5, s10y_d_lbl_12_rodata_C4C@l
    lfs f3, 0xe8(r31)
    lfs f2, 0xd0(r31)
    lis r5, s10y_d_lbl_12_data_CE8@ha
    addi r30, r5, s10y_d_lbl_12_data_CE8@l
    lfs f1, 0xec(r31)
    lfs f0, 0xd4(r31)
    lis r5, s10y_d_lbl_80385190@ha
    fadds f26, f3, f2
    lfs f31, 0x0(r8)
    fadds f25, f1, f0
    lfd f30, 0x0(r7)
    lfs f29, 0x0(r6)
    addi r27, r9, s10y_d_lbl_802CD9C0@l
    lfs f28, s10y_d_lbl_12_rodata_C3C@l(r4)
    mr r26, r30
    lfs f23, s10y_d_lbl_12_rodata_C20@l(r3)
    addi r23, r5, s10y_d_lbl_80385190@l
    li r29, 0x0
    lis r28, 0x4330
    L_0001E1B8:
    lha r5, 0x0(r26)
    addi r3, r1, 0x3c
    lha r0, 0x2(r26)
    mr r4, r3
    xoris r6, r5, 0x8000
    lwz r5, 0x0(r23)
    xoris r0, r0, 0x8000
    stw r6, 0x8c(r1)
    addi r5, r5, 0x2c
    stw r28, 0x88(r1)
    lfd f0, 0x88(r1)
    stw r0, 0x94(r1)
    fsubs f1, f0, f30
    stw r28, 0x90(r1)
    lfd f0, 0x90(r1)
    fmuls f1, f31, f1
    stfs f29, 0x44(r1)
    fsubs f0, f0, f30
    stfs f1, 0x3c(r1)
    fmuls f0, f31, f0
    stfs f0, 0x40(r1)
    bl fn_800131C4
    lfs f2, 0x3c(r1)
    addi r3, r1, 0x3c
    lfs f1, 0x40(r1)
    mr r4, r3
    lfs f0, 0x44(r1)
    fadds f3, f2, f27
    fadds f2, f1, f26
    lwz r6, 0x0(r23)
    fadds f1, f0, f25
    stfs f3, 0x3c(r1)
    addi r5, r6, 0x5c
    stfs f2, 0x40(r1)
    stfs f1, 0x44(r1)
    lfs f0, 0x0(r6)
    fsubs f0, f3, f0
    stfs f0, 0x3c(r1)
    lfs f0, 0x4(r6)
    fsubs f0, f2, f0
    stfs f0, 0x40(r1)
    lfs f0, 0x8(r6)
    fsubs f0, f1, f0
    stfs f0, 0x44(r1)
    bl fn_800131C4
    lfs f2, 0x3c(r1)
    addi r3, r1, 0x3c
    lfs f1, 0x40(r1)
    mr r4, r3
    lfs f0, 0x44(r1)
    fmuls f2, f2, f28
    fmuls f1, f1, f28
    lwz r5, 0x0(r23)
    fmuls f0, f0, f28
    stfs f2, 0x3c(r1)
    addi r5, r5, 0x2c
    stfs f1, 0x40(r1)
    stfs f0, 0x44(r1)
    bl fn_80013454
    lfs f0, 0x3c(r1)
    addi r29, r29, 0x1
    lha r0, 0x0(r26)
    cmpwi r29, 0x4
    stfs f0, 0x0(r27)
    lfs f0, 0x40(r1)
    mulli r4, r0, 0xc
    lha r0, 0x2(r26)
    addi r26, r26, 0x4
    stfs f0, 0x4(r27)
    lfs f0, 0x44(r1)
    mulli r3, r0, 0xc
    addi r0, r4, 0x10
    stw r28, 0x98(r1)
    xoris r4, r0, 0x8000
    stfs f0, 0x8(r27)
    addi r0, r3, 0x10
    stfs f23, 0x10(r27)
    xoris r0, r0, 0x8000
    stw r4, 0x9c(r1)
    stfs f23, 0x14(r27)
    lfd f0, 0x98(r1)
    stfs f23, 0x18(r27)
    fsubs f1, f0, f30
    stfs f24, 0x1c(r27)
    stw r0, 0xa4(r1)
    stw r28, 0xa0(r1)
    lfd f0, 0xa0(r1)
    stfs f1, 0x20(r27)
    fsubs f0, f0, f30
    stfs f0, 0x24(r27)
    addi r27, r27, 0x30
    blt L_0001E1B8
    lis r3, s10y_d_lbl_8021D1E0@ha
    addi r3, r3, s10y_d_lbl_8021D1E0@l
    bl fn_8015D214
    lis r3, s10y_d_lbl_802CD9C0@ha
    lis r5, 0x1000
    lis r4, 0x200
    addi r6, r4, 0x114
    addi r3, r3, s10y_d_lbl_802CD9C0@l
    addi r5, r5, 0x3793
    li r4, 0x4
    bl fn_801723C0
    lis r3, s10y_d_lbl_12_rodata_C18@ha
    addi r24, r31, 0x130
    lfs f31, s10y_d_lbl_12_rodata_C18@l(r3)
    li r25, 0x0
    L_0001E364:
    lfs f0, 0x44(r24)
    fcmpo cr0, f0, f31
    ble L_0001E530
    mr r4, r24
    addi r3, r1, 0x54
    bl fn_8001475C
    lis r3, s10y_d_lbl_12_rodata_C44@ha
    lis r6, s10y_d_lbl_12_rodata_C48@ha
    lfs f3, s10y_d_lbl_12_rodata_C44@l(r3)
    lis r5, s10y_d_lbl_12_rodata_C30@ha
    lfs f1, 0xcc(r31)
    lis r4, s10y_d_lbl_12_rodata_C18@ha
    lfs f0, 0x78(r1)
    lis r3, s10y_d_lbl_12_rodata_C20@ha
    lis r8, s10y_d_lbl_802CD9C0@ha
    lis r7, s10y_d_lbl_12_data_CF8@ha
    fmadds f0, f3, f1, f0
    lfs f1, 0x7c(r1)
    lfs f30, s10y_d_lbl_12_rodata_C48@l(r6)
    addi r29, r8, s10y_d_lbl_802CD9C0@l
    lfd f29, s10y_d_lbl_12_rodata_C30@l(r5)
    addi r26, r7, s10y_d_lbl_12_data_CF8@l
    stfs f0, 0x78(r1)
    addi r23, r1, 0x10
    lfs f0, 0x80(r1)
    li r27, 0x0
    lfs f2, 0xd0(r31)
    lis r28, 0x4330
    lfs f28, s10y_d_lbl_12_rodata_C18@l(r4)
    fmadds f1, f3, f2, f1
    lfs f23, s10y_d_lbl_12_rodata_C20@l(r3)
    stfs f1, 0x7c(r1)
    lfs f1, 0xd4(r31)
    fmadds f0, f3, f1, f0
    stfs f0, 0x80(r1)
    lfs f1, 0x30(r24)
    lfs f0, 0x34(r24)
    stfs f1, 0x10(r1)
    lfs f27, 0x40(r24)
    stfs f0, 0x14(r1)
    L_0001E404:
    lha r3, 0x2(r26)
    srawi r0, r27, 2
    lha r5, 0x0(r26)
    xoris r0, r0, 0x8000
    xoris r4, r3, 0x8000
    addi r3, r1, 0x30
    stw r4, 0x9c(r1)
    xoris r6, r5, 0x8000
    mr r4, r3
    addi r5, r1, 0x54
    stw r28, 0x98(r1)
    lfd f0, 0x98(r1)
    stw r6, 0xa4(r1)
    fsubs f0, f0, f29
    stw r28, 0xa0(r1)
    lfd f2, 0xa0(r1)
    fmuls f1, f30, f0
    stw r0, 0x94(r1)
    fsubs f2, f2, f29
    stw r28, 0x90(r1)
    lfd f0, 0x90(r1)
    fmuls f2, f30, f2
    stfs f1, 0x38(r1)
    fsubs f0, f0, f29
    stfs f2, 0x30(r1)
    fnmsubs f0, f27, f0, f1
    stfs f28, 0x34(r1)
    stfs f0, 0x38(r1)
    bl fn_80013454
    lfs f0, 0x30(r1)
    clrrwi r5, r27, 2
    lha r0, 0x0(r26)
    addi r27, r27, 0x1
    stfs f0, 0x0(r29)
    cmpwi r27, 0x8
    lfs f0, 0x34(r1)
    mulli r4, r0, 0xc
    lha r0, 0x2(r26)
    addi r26, r26, 0x4
    stfs f0, 0x4(r29)
    lfs f0, 0x38(r1)
    mulli r3, r0, 0xc
    addi r0, r4, 0x10
    stw r28, 0x88(r1)
    lfsx f2, r23, r5
    xoris r4, r0, 0x8000
    stfs f0, 0x8(r29)
    addi r0, r3, 0x10
    stfs f23, 0x10(r29)
    xoris r0, r0, 0x8000
    stw r4, 0x8c(r1)
    stfs f23, 0x14(r29)
    lfd f0, 0x88(r1)
    stfs f23, 0x18(r29)
    fsubs f1, f0, f29
    stfs f2, 0x1c(r29)
    stw r0, 0xac(r1)
    stw r28, 0xa8(r1)
    lfd f0, 0xa8(r1)
    stfs f1, 0x20(r29)
    fsubs f0, f0, f29
    stfs f0, 0x24(r29)
    addi r29, r29, 0x30
    blt L_0001E404
    lis r3, s10y_d_lbl_8021D1E0@ha
    addi r3, r3, s10y_d_lbl_8021D1E0@l
    bl fn_8015D214
    lis r3, s10y_d_lbl_802CD9C0@ha
    lis r5, 0x1000
    lis r4, 0x200
    addi r6, r4, 0x114
    addi r3, r3, s10y_d_lbl_802CD9C0@l
    addi r5, r5, 0x3793
    li r4, 0x8
    bl fn_801723C0
    L_0001E530:
    addi r25, r25, 0x1
    addi r24, r24, 0x4c
    cmpwi r25, 0x9
    blt L_0001E364
    lfs f3, 0x48(r1)
    lfs f2, 0xe4(r31)
    lfs f1, 0x4c(r1)
    lfs f0, 0xe8(r31)
    fadds f5, f3, f2
    lfs f2, 0xcc(r31)
    lwz r0, 0x128(r31)
    fadds f4, f1, f0
    lfs f3, 0xd0(r31)
    fsubs f25, f5, f2
    lfs f2, 0x50(r1)
    slwi r3, r0, 5
    lfs f1, 0xec(r31)
    lfs f0, 0xd4(r31)
    fsubs f26, f4, f3
    fadds f1, f2, f1
    fsubs f24, f1, f0
    bl fn_8015F068
    lis r4, s10y_d_lbl_12_rodata_C44@ha
    lis r3, s10y_d_lbl_12_rodata_C40@ha
    lfs f2, s10y_d_lbl_12_rodata_C44@l(r4)
    lis r7, s10y_d_lbl_12_rodata_C48@ha
    lfs f0, s10y_d_lbl_12_rodata_C40@l(r3)
    lis r6, s10y_d_lbl_12_rodata_C30@ha
    addi r8, r7, s10y_d_lbl_12_rodata_C48@l
    lis r4, s10y_d_lbl_12_rodata_C3C@ha
    lis r3, s10y_d_lbl_12_rodata_C20@ha
    addi r7, r6, s10y_d_lbl_12_rodata_C30@l
    lis r5, s10y_d_lbl_12_rodata_C4C@ha
    lis r9, s10y_d_lbl_802CD9C0@ha
    addi r6, r5, s10y_d_lbl_12_rodata_C4C@l
    fmadds f27, f2, f1, f0
    lis r5, s10y_d_lbl_80385190@ha
    lfs f31, 0x0(r8)
    lfd f30, 0x0(r7)
    addi r26, r9, s10y_d_lbl_802CD9C0@l
    lfs f29, 0x0(r6)
    lfs f28, s10y_d_lbl_12_rodata_C3C@l(r4)
    addi r29, r5, s10y_d_lbl_80385190@l
    lfs f23, s10y_d_lbl_12_rodata_C20@l(r3)
    li r27, 0x0
    lis r28, 0x4330
    L_0001E5E8:
    lha r5, 0x0(r30)
    addi r3, r1, 0x24
    lha r0, 0x2(r30)
    mr r4, r3
    xoris r6, r5, 0x8000
    lwz r5, 0x0(r29)
    xoris r0, r0, 0x8000
    stw r6, 0xac(r1)
    addi r5, r5, 0x2c
    stw r28, 0xa8(r1)
    lfd f0, 0xa8(r1)
    stw r0, 0xa4(r1)
    fsubs f1, f0, f30
    stw r28, 0xa0(r1)
    lfd f0, 0xa0(r1)
    fmuls f1, f31, f1
    stfs f29, 0x2c(r1)
    fsubs f0, f0, f30
    stfs f1, 0x24(r1)
    fmuls f0, f31, f0
    stfs f0, 0x28(r1)
    bl fn_800131C4
    lfs f2, 0x24(r1)
    addi r3, r1, 0x24
    lfs f1, 0x28(r1)
    mr r4, r3
    lfs f0, 0x2c(r1)
    fadds f3, f2, f25
    fadds f2, f1, f26
    lwz r6, 0x0(r29)
    fadds f1, f0, f24
    stfs f3, 0x24(r1)
    addi r5, r6, 0x5c
    stfs f2, 0x28(r1)
    stfs f1, 0x2c(r1)
    lfs f0, 0x0(r6)
    fsubs f0, f3, f0
    stfs f0, 0x24(r1)
    lfs f0, 0x4(r6)
    fsubs f0, f2, f0
    stfs f0, 0x28(r1)
    lfs f0, 0x8(r6)
    fsubs f0, f1, f0
    stfs f0, 0x2c(r1)
    bl fn_800131C4
    lfs f2, 0x24(r1)
    addi r3, r1, 0x24
    lfs f1, 0x28(r1)
    mr r4, r3
    lfs f0, 0x2c(r1)
    fmuls f2, f2, f28
    fmuls f1, f1, f28
    lwz r5, 0x0(r29)
    fmuls f0, f0, f28
    stfs f2, 0x24(r1)
    addi r5, r5, 0x2c
    stfs f1, 0x28(r1)
    stfs f0, 0x2c(r1)
    bl fn_80013454
    lfs f0, 0x24(r1)
    addi r27, r27, 0x1
    lha r0, 0x0(r30)
    cmpwi r27, 0x4
    stfs f0, 0x0(r26)
    lfs f0, 0x28(r1)
    mulli r4, r0, 0xc
    lha r0, 0x2(r30)
    addi r30, r30, 0x4
    stfs f0, 0x4(r26)
    lfs f0, 0x2c(r1)
    mulli r3, r0, 0xc
    addi r0, r4, 0x10
    stw r28, 0x98(r1)
    xoris r4, r0, 0x8000
    stfs f0, 0x8(r26)
    addi r0, r3, 0x10
    stfs f23, 0x10(r26)
    xoris r0, r0, 0x8000
    stw r4, 0x9c(r1)
    stfs f23, 0x14(r26)
    lfd f0, 0x98(r1)
    stfs f23, 0x18(r26)
    fsubs f1, f0, f30
    stfs f27, 0x1c(r26)
    stw r0, 0x94(r1)
    stw r28, 0x90(r1)
    lfd f0, 0x90(r1)
    stfs f1, 0x20(r26)
    fsubs f0, f0, f30
    stfs f0, 0x24(r26)
    addi r26, r26, 0x30
    blt L_0001E5E8
    lis r3, s10y_d_lbl_8021D1E0@ha
    addi r3, r3, s10y_d_lbl_8021D1E0@l
    bl fn_8015D214
    lis r3, s10y_d_lbl_802CD9C0@ha
    lis r5, 0x1000
    lis r4, 0x200
    addi r6, r4, 0x114
    addi r3, r3, s10y_d_lbl_802CD9C0@l
    addi r5, r5, 0x3793
    li r4, 0x4
    bl fn_801723C0
    lis r3, s10y_d_lbl_12_rodata_C18@ha
    addi r29, r31, 0x130
    lfs f28, s10y_d_lbl_12_rodata_C18@l(r3)
    li r25, 0x0
    L_0001E794:
    lfs f0, 0x44(r29)
    fcmpo cr0, f0, f28
    ble L_0001E978
    mr r4, r29
    addi r3, r1, 0x54
    bl fn_8001475C
    lis r3, s10y_d_lbl_12_rodata_C44@ha
    lis r6, s10y_d_lbl_12_rodata_C48@ha
    lfs f5, s10y_d_lbl_12_rodata_C44@l(r3)
    lis r5, s10y_d_lbl_12_rodata_C30@ha
    lfs f1, 0xcc(r31)
    lis r4, s10y_d_lbl_12_rodata_C18@ha
    lfs f0, 0x48(r1)
    lis r3, s10y_d_lbl_12_rodata_C20@ha
    lfs f2, 0x78(r1)
    lis r8, s10y_d_lbl_802CD9C0@ha
    fnmsubs f0, f5, f1, f0
    lis r7, s10y_d_lbl_12_data_CF8@ha
    lfs f1, 0x4c(r1)
    addi r27, r8, s10y_d_lbl_802CD9C0@l
    lfs f4, 0x7c(r1)
    addi r28, r7, s10y_d_lbl_12_data_CF8@l
    fadds f2, f2, f0
    lfs f0, 0x50(r1)
    lfs f29, s10y_d_lbl_12_rodata_C48@l(r6)
    addi r24, r1, 0x8
    lfd f30, s10y_d_lbl_12_rodata_C30@l(r5)
    li r26, 0x0
    stfs f2, 0x78(r1)
    lis r30, 0x4330
    lfs f2, 0x80(r1)
    lfs f3, 0xd0(r31)
    lfs f31, s10y_d_lbl_12_rodata_C18@l(r4)
    fnmsubs f1, f5, f3, f1
    lfs f24, s10y_d_lbl_12_rodata_C20@l(r3)
    fadds f1, f4, f1
    stfs f1, 0x7c(r1)
    lfs f1, 0xd4(r31)
    fnmsubs f0, f5, f1, f0
    fadds f0, f2, f0
    stfs f0, 0x80(r1)
    lfs f1, 0x30(r29)
    lfs f0, 0x34(r29)
    stfs f1, 0x8(r1)
    lfs f27, 0x40(r29)
    stfs f0, 0xc(r1)
    L_0001E84C:
    lha r3, 0x2(r28)
    srawi r0, r26, 2
    lha r5, 0x0(r28)
    xoris r0, r0, 0x8000
    xoris r4, r3, 0x8000
    addi r3, r1, 0x18
    stw r4, 0xa4(r1)
    xoris r6, r5, 0x8000
    mr r4, r3
    addi r5, r1, 0x54
    stw r30, 0xa0(r1)
    lfd f0, 0xa0(r1)
    stw r6, 0xac(r1)
    fsubs f0, f0, f30
    stw r30, 0xa8(r1)
    lfd f2, 0xa8(r1)
    fmuls f1, f29, f0
    stw r0, 0x9c(r1)
    fsubs f2, f2, f30
    stw r30, 0x98(r1)
    lfd f0, 0x98(r1)
    fmuls f2, f29, f2
    stfs f1, 0x20(r1)
    fsubs f0, f0, f30
    stfs f2, 0x18(r1)
    fnmsubs f0, f27, f0, f1
    stfs f31, 0x1c(r1)
    stfs f0, 0x20(r1)
    bl fn_80013454
    lfs f0, 0x18(r1)
    clrrwi r5, r26, 2
    lha r0, 0x0(r28)
    addi r26, r26, 0x1
    stfs f0, 0x0(r27)
    cmpwi r26, 0x8
    lfs f0, 0x1c(r1)
    mulli r4, r0, 0xc
    lha r0, 0x2(r28)
    addi r28, r28, 0x4
    stfs f0, 0x4(r27)
    lfs f0, 0x20(r1)
    mulli r3, r0, 0xc
    addi r0, r4, 0x10
    stw r30, 0x90(r1)
    lfsx f2, r24, r5
    xoris r4, r0, 0x8000
    stfs f0, 0x8(r27)
    addi r0, r3, 0x10
    stfs f24, 0x10(r27)
    xoris r0, r0, 0x8000
    stw r4, 0x94(r1)
    stfs f24, 0x14(r27)
    lfd f0, 0x90(r1)
    stfs f24, 0x18(r27)
    fsubs f1, f0, f30
    stfs f2, 0x1c(r27)
    stw r0, 0x8c(r1)
    stw r30, 0x88(r1)
    lfd f0, 0x88(r1)
    stfs f1, 0x20(r27)
    fsubs f0, f0, f30
    stfs f0, 0x24(r27)
    addi r27, r27, 0x30
    blt L_0001E84C
    lis r3, s10y_d_lbl_8021D1E0@ha
    addi r3, r3, s10y_d_lbl_8021D1E0@l
    bl fn_8015D214
    lis r3, s10y_d_lbl_802CD9C0@ha
    lis r5, 0x1000
    lis r4, 0x200
    addi r6, r4, 0x114
    addi r3, r3, s10y_d_lbl_802CD9C0@l
    addi r5, r5, 0x3793
    li r4, 0x8
    bl fn_801723C0
    L_0001E978:
    addi r25, r25, 0x1
    addi r29, r29, 0x4c
    cmpwi r25, 0x9
    blt L_0001E794
    lis r4, s10y_d_lbl_12_rodata_C18@ha
    lis r3, s10y_d_lbl_12_rodata_C50@ha
    lfs f25, s10y_d_lbl_12_rodata_C18@l(r4)
    addi r23, r31, 0x130
    lfs f24, s10y_d_lbl_12_rodata_C50@l(r3)
    li r24, 0x0
    L_0001E9A0:
    lfs f0, 0x44(r23)
    fcmpo cr0, f0, f25
    ble L_0001E9E0
    lfs f2, 0x38(r23)
    fcmpo cr0, f2, f24
    ble L_0001E9E0
    lfs f1, 0x30(r23)
    mr r3, r23
    lfs f3, 0x34(r23)
    mr r5, r24
    lfs f0, 0x3c(r23)
    fmuls f2, f1, f2
    lfs f1, 0x40(r23)
    fmuls f3, f3, f0
    lwz r4, 0x128(r31)
    bl fn_12_1DC2C
    L_0001E9E0:
    addi r24, r24, 0x1
    addi r23, r23, 0x4c
    cmpwi r24, 0x9
    blt L_0001E9A0
    psq_l f31, 0x168(r1), 0, 0
    lfd f31, 0x160(r1)
    psq_l f30, 0x158(r1), 0, 0
    lfd f30, 0x150(r1)
    psq_l f29, 0x148(r1), 0, 0
    lfd f29, 0x140(r1)
    psq_l f28, 0x138(r1), 0, 0
    lfd f28, 0x130(r1)
    psq_l f27, 0x128(r1), 0, 0
    lfd f27, 0x120(r1)
    psq_l f26, 0x118(r1), 0, 0
    lfd f26, 0x110(r1)
    psq_l f25, 0x108(r1), 0, 0
    lfd f25, 0x100(r1)
    psq_l f24, 0xf8(r1), 0, 0
    lfd f24, 0xf0(r1)
    psq_l f23, 0xe8(r1), 0, 0
    lfd f23, 0xe0(r1)
    lmw r23, 0xbc(r1)
    lwz r0, 0x174(r1)
    mtlr r0
    addi r1, r1, 0x170
    blr
}