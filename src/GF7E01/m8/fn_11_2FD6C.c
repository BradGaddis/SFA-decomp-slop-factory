#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 fn_11_2BF18[];
extern u8 fn_11_2BF4C[];
extern u8 fn_11_2BFF4[];
extern u8 fn_11_2D52C[];
extern u8 fn_11_2D680[];
extern u8 fn_11_2D798[];
extern u8 fn_11_2DAC8[];
extern u8 fn_11_2DB08[];
extern u8 lbl_11_data_1108[];
extern u8 lbl_11_rodata_1360[];
extern u8 lbl_11_rodata_1368[];
extern u8 lbl_11_rodata_1390[];
extern u8 lbl_11_rodata_13A0[];
extern u8 lbl_11_rodata_13A4[];
extern u8 lbl_11_rodata_13A8[];
extern u8 lbl_11_rodata_13AC[];
extern u8 lbl_11_rodata_13B0[];
extern u8 lbl_11_rodata_13B4[];
extern u8 lbl_11_rodata_146C[];
extern u8 lbl_11_rodata_1474[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385AF8[];
extern u8 lbl_80385C90[];
extern u8 lbl_80385CD8[];
extern u8 lbl_80385F88[];
extern void fn_80011CCC(void);
extern void fn_80013454(void);
extern void fn_800134B4(void);
extern void fn_800139B8(void);
extern void fn_800159AC(void);
extern void fn_8001F4C0(void);
extern void fn_8002010C(void);
extern void fn_8003CE84(void);
extern void fn_8003CFD0(void);
extern void fn_8003D1D4(void);
extern void fn_80066520(void);
extern void fn_80067D2C(void);
extern void fn_800FCD0C(void);

asm void fn_11_2FD6C(void) {
    nofralloc
    stwu r1, -0x160(r1)
    mflr r0
    stw r0, 0x164(r1)
    stfd f31, 0x150(r1)
    psq_st f31, 0x158(r1), 0, 0
    stfd f30, 0x140(r1)
    psq_st f30, 0x148(r1), 0, 0
    stfd f29, 0x130(r1)
    psq_st f29, 0x138(r1), 0, 0
    stfd f28, 0x120(r1)
    psq_st f28, 0x128(r1), 0, 0
    stfd f27, 0x110(r1)
    psq_st f27, 0x118(r1), 0, 0
    stfd f26, 0x100(r1)
    psq_st f26, 0x108(r1), 0, 0
    stfd f25, 0xf0(r1)
    psq_st f25, 0xf8(r1), 0, 0
    stfd f24, 0xe0(r1)
    psq_st f24, 0xe8(r1), 0, 0
    stmw r22, 0xb8(r1)
    lis r7, lbl_80385F88@ha
    lis r8, lbl_11_data_1108@ha
    lwz r0, lbl_80385F88@l(r7)
    mr r22, r3
    mr r26, r4
    mr r25, r5
    cmplwi r0, 0x0
    mr r24, r6
    addi r29, r8, lbl_11_data_1108@l
    beq L_0002FE0C
    lis r3, lbl_802B2900@ha
    mr r4, r0
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CE84
    lis r3, lbl_80385F88@ha
    lis r5, lbl_802B2900@ha
    addi r4, r3, lbl_80385F88@l
    lwz r4, 0x0(r4)
    addi r3, r5, lbl_802B2900@l
    bl fn_8003CFD0
    L_0002FE0C:
    lis r3, lbl_802B2900@ha
    mr r4, r22
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x400
    bl fn_8003D1D4
    mr. r23, r3
    beq L_000305C8
    li r0, 0x3c0
    li r4, 0x4
    sth r0, 0xe(r23)
    li r5, 0xcc
    bl fn_8002010C
    mr r3, r23
    li r4, 0xe10
    bl fn_8001F4C0
    lha r4, 0xde(r23)
    lis r6, fn_11_2D798@ha
    lis r8, fn_11_2DB08@ha
    lis r7, fn_11_2DAC8@ha
    subi r0, r4, 0x4b0
    lis r3, lbl_11_rodata_146C@ha
    sth r0, 0x232(r23)
    li r0, 0xb
    addi r10, r7, fn_11_2DAC8@l
    addi r9, r6, fn_11_2D798@l
    sth r0, 0xe4(r23)
    addi r0, r3, lbl_11_rodata_146C@l
    lis r3, lbl_11_rodata_1368@ha
    lis r4, fn_11_2D52C@ha
    stw r0, 0x1c(r23)
    addi r0, r4, fn_11_2D52C@l
    lfs f0, lbl_11_rodata_1368@l(r3)
    lis r5, fn_11_2D680@ha
    lhz r6, 0xc8(r23)
    addi r11, r8, fn_11_2DB08@l
    addi r8, r5, fn_11_2D680@l
    li r7, 0x0
    ori r4, r6, 0x4000
    addi r3, r23, 0x130
    sth r4, 0xc8(r23)
    addi r4, r23, 0x11c
    addi r6, r23, 0x104
    lhz r5, 0xc8(r23)
    rlwinm r12, r5, 0, 21, 19
    li r5, 0x4
    sth r12, 0xc8(r23)
    stw r11, 0x20(r23)
    stw r10, 0x24(r23)
    lhz r10, 0x6(r23)
    ori r10, r10, 0x1
    sth r10, 0x6(r23)
    stw r9, 0x2c(r23)
    stw r8, 0x28(r23)
    stw r0, 0xc4(r23)
    sth r26, 0x170(r23)
    sth r7, 0x22c(r23)
    sth r7, 0x22e(r23)
    sth r7, 0x230(r23)
    lfs f1, 0x0(r25)
    stfs f1, 0x104(r23)
    lfs f1, 0x4(r25)
    stfs f1, 0x108(r23)
    lfs f1, 0x8(r25)
    stfs f1, 0x10c(r23)
    lha r0, 0x0(r24)
    sth r0, 0x11c(r23)
    lha r0, 0x2(r24)
    sth r0, 0x11e(r23)
    lha r0, 0x4(r24)
    sth r0, 0x120(r23)
    lha r0, 0x0(r24)
    sth r0, 0x128(r23)
    lha r0, 0x2(r24)
    sth r0, 0x12a(r23)
    lha r0, 0x4(r24)
    sth r0, 0x12c(r23)
    stfs f0, 0x110(r23)
    stfs f0, 0x114(r23)
    stfs f0, 0x118(r23)
    sth r7, 0x122(r23)
    sth r7, 0x124(r23)
    sth r7, 0x126(r23)
    bl fn_800139B8
    lfs f0, 0x104(r23)
    addi r3, r23, 0x40
    addi r4, r23, 0x130
    stfs f0, 0x80(r23)
    lfs f0, 0x108(r23)
    stfs f0, 0x84(r23)
    lfs f0, 0x10c(r23)
    stfs f0, 0x88(r23)
    lha r0, 0x11c(r23)
    stw r0, 0x90(r23)
    lha r0, 0x11e(r23)
    stw r0, 0x94(r23)
    lha r0, 0x120(r23)
    stw r0, 0x98(r23)
    bl fn_80011CCC
    li r24, 0x0
    mr r26, r23
    sth r24, 0x190(r23)
    addi r22, r29, 0x7c
    addi r25, r29, 0x58
    li r27, 0x0
    sth r24, 0x192(r23)
    L_0002FFB4:
    lha r4, 0x190(r23)
    mr r6, r25
    lha r0, 0x0(r22)
    addi r3, r1, 0x6c
    neg r5, r4
    sth r24, 0x12(r1)
    addi r4, r1, 0x10
    sth r5, 0x10(r1)
    li r5, 0x0
    sth r0, 0x14(r1)
    bl fn_800139B8
    addi r3, r26, 0x19c
    addi r4, r1, 0x6c
    addi r5, r23, 0x130
    bl fn_800134B4
    addi r27, r27, 0x1
    addi r25, r25, 0xc
    cmpwi r27, 0x3
    addi r26, r26, 0x30
    addi r22, r22, 0x2
    blt L_0002FFB4
    lis r3, lbl_80385CD8@ha
    lis r10, lbl_11_rodata_13A4@ha
    lwz r0, lbl_80385CD8@l(r3)
    li r24, 0x0
    lis r5, lbl_11_rodata_13B4@ha
    lis r4, lbl_11_rodata_1368@ha
    stw r0, 0x238(r23)
    lis r9, lbl_11_rodata_1390@ha
    addi r11, r10, lbl_11_rodata_13A4@l
    lis r3, lbl_11_rodata_13A0@ha
    addi r10, r9, lbl_11_rodata_1390@l
    lis r8, lbl_11_rodata_13A8@ha
    addi r9, r8, lbl_11_rodata_13A8@l
    lis r7, lbl_11_rodata_13AC@ha
    addi r8, r7, lbl_11_rodata_13AC@l
    lis r6, lbl_11_rodata_13B0@ha
    addi r7, r6, lbl_11_rodata_13B0@l
    stw r24, 0x23c(r23)
    lis r6, lbl_80385AF8@ha
    lfs f25, 0x0(r11)
    lfd f26, 0x0(r10)
    mr r28, r23
    lfs f27, 0x0(r9)
    mr r26, r24
    lfs f28, 0x0(r8)
    addi r27, r29, 0x10
    lfs f29, 0x0(r7)
    addi r25, r29, 0x28
    lfs f30, lbl_11_rodata_13B4@l(r5)
    addi r31, r6, lbl_80385AF8@l
    lfs f31, lbl_11_rodata_1368@l(r4)
    lis r30, 0x4330
    lfs f24, lbl_11_rodata_13A0@l(r3)
    L_0003008C:
    li r6, 0x0
    subfic r22, r24, 0x1
    sth r6, 0x24c(r28)
    subfic r0, r26, 0x1
    xoris r0, r0, 0x8000
    addi r3, r1, 0x24
    sth r6, 0x24e(r28)
    mr r4, r3
    addi r5, r23, 0x130
    sth r6, 0x250(r28)
    sth r6, 0x252(r28)
    sth r6, 0x254(r28)
    sth r6, 0x256(r28)
    sth r6, 0x258(r28)
    sth r6, 0x25e(r28)
    lfs f2, 0x0(r27)
    lfs f1, 0x4(r27)
    lfs f0, 0x8(r27)
    stfs f2, 0x24(r1)
    stfs f1, 0x28(r1)
    stfs f0, 0x2c(r1)
    lha r6, 0x124(r23)
    stw r30, 0xa0(r1)
    xoris r6, r6, 0x8000
    stw r6, 0xa4(r1)
    lfd f0, 0xa0(r1)
    stw r0, 0xac(r1)
    fsubs f0, f0, f26
    stw r30, 0xa8(r1)
    fmuls f1, f25, f0
    lfd f0, 0xa8(r1)
    fsubs f0, f0, f26
    fdivs f1, f1, f27
    fmuls f0, f1, f0
    fabs f0, f0
    fadd f0, f2, f0
    frsp f0, f0
    stfs f0, 0x24(r1)
    bl fn_80013454
    mulli r0, r22, 0x18
    addi r4, r29, 0x28
    addi r3, r1, 0x30
    addi r5, r23, 0x130
    add r4, r4, r0
    bl fn_80013454
    mulli r0, r22, 0x84
    lfs f0, 0x0(r31)
    lfs f3, 0x30(r1)
    addi r3, r1, 0x24
    fmuls f0, f29, f0
    lfs f5, 0x34(r1)
    add r5, r23, r0
    lfs f4, 0x38(r1)
    lfs f6, 0x240(r5)
    fdivs f7, f0, f30
    lfs f2, 0x24(r1)
    li r4, 0x0
    lfs f1, 0x28(r1)
    li r6, 0x20
    lfs f0, 0x2c(r1)
    fsubs f3, f6, f3
    stfs f3, 0x30(r1)
    fmadds f3, f28, f3, f2
    lfs f2, 0x244(r5)
    fsubs f2, f2, f5
    stfs f2, 0x34(r1)
    fmadds f2, f28, f2, f1
    lfs f1, 0x248(r5)
    fsubs f4, f1, f4
    stfs f3, 0x24(r1)
    stfs f2, 0x28(r1)
    fmadds f1, f28, f4, f0
    stfs f4, 0x38(r1)
    stfs f1, 0x2c(r1)
    lfs f0, 0x110(r23)
    fmadds f0, f0, f7, f3
    stfs f0, 0x24(r1)
    lfs f0, 0x114(r23)
    fmadds f0, f0, f7, f2
    stfs f0, 0x28(r1)
    lfs f0, 0x118(r23)
    fmadds f0, f0, f7, f1
    stfs f0, 0x2c(r1)
    lwz r5, 0x100(r23)
    bl fn_80066520
    stfs f1, 0x28(r1)
    li r7, 0x0
    lfs f0, 0x24(r1)
    li r0, 0xa00
    mr r6, r25
    addi r3, r1, 0x3c
    stfs f0, 0x240(r28)
    addi r4, r1, 0x8
    li r5, 0x4
    lfs f0, 0x28(r1)
    stfs f0, 0x244(r28)
    lfs f0, 0x2c(r1)
    stfs f0, 0x248(r28)
    sth r7, 0x258(r28)
    sth r0, 0x25e(r28)
    lha r0, 0x24c(r28)
    sth r0, 0x8(r1)
    lha r0, 0x24e(r28)
    sth r0, 0xa(r1)
    sth r7, 0xc(r1)
    bl fn_800139B8
    addi r3, r28, 0x260
    addi r4, r1, 0x3c
    addi r5, r23, 0x130
    bl fn_800134B4
    lha r5, 0x250(r28)
    li r0, 0x0
    addi r3, r1, 0x3c
    addi r4, r1, 0x8
    sth r5, 0x8(r1)
    addi r6, r25, 0xc
    li r5, 0x4
    sth r0, 0xa(r1)
    sth r0, 0xc(r1)
    bl fn_800139B8
    addi r3, r28, 0x290
    addi r4, r1, 0x3c
    addi r5, r28, 0x260
    bl fn_800134B4
    lfs f1, 0x284(r28)
    lfs f0, 0x240(r28)
    fsubs f0, f1, f0
    stfs f0, 0x18(r1)
    fmuls f1, f0, f0
    lfs f2, 0x288(r28)
    lfs f0, 0x244(r28)
    fsubs f0, f2, f0
    stfs f0, 0x1c(r1)
    fmuls f0, f0, f0
    lfs f3, 0x28c(r28)
    lfs f2, 0x248(r28)
    fadds f0, f1, f0
    fsubs f2, f3, f2
    fmuls f1, f2, f2
    stfs f2, 0x20(r1)
    fadds f1, f1, f0
    fcmpu cr0, f31, f1
    bne L_000302D4
    lis r3, lbl_11_rodata_1360@ha
    lfd f0, lbl_11_rodata_1360@l(r3)
    b L_000302DC
    L_000302D4:
    frsqrte f0, f1
    fmul f0, f1, f0
    L_000302DC:
    frsp f0, f0
    addi r3, r1, 0x18
    addi r4, r29, 0x174
    addi r5, r28, 0x290
    stfs f0, 0x2c0(r28)
    bl fn_80013454
    lfs f1, 0x18(r1)
    lfs f0, 0x240(r28)
    lfs f2, 0x1c(r1)
    fsubs f0, f1, f0
    lfs f3, 0x20(r1)
    stfs f0, 0x18(r1)
    fmuls f1, f0, f0
    lfs f0, 0x244(r28)
    fsubs f0, f2, f0
    stfs f0, 0x1c(r1)
    fmuls f0, f0, f0
    lfs f2, 0x248(r28)
    fadds f0, f1, f0
    fsubs f2, f3, f2
    fmuls f1, f2, f2
    stfs f2, 0x20(r1)
    fadds f0, f1, f0
    fcmpo cr0, f0, f24
    bge L_00030348
    li r0, 0x1
    sth r0, 0x258(r28)
    L_00030348:
    addi r24, r24, 0x1
    addi r27, r27, 0xc
    cmpwi r24, 0x2
    addi r26, r26, 0x2
    addi r25, r25, 0x18
    addi r28, r28, 0x84
    blt L_0003008C
    lis r3, lbl_802B2900@ha
    mr r4, r23
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x400
    bl fn_8003D1D4
    mr. r31, r3
    beq L_0003041C
    li r0, 0x2e0
    lis r4, lbl_11_rodata_1474@ha
    sth r0, 0xe(r31)
    addi r0, r4, lbl_11_rodata_1474@l
    li r4, 0x2
    li r5, 0x2
    stw r0, 0x1c(r31)
    bl fn_8002010C
    lis r4, fn_11_2BF18@ha
    addi r3, r31, 0x40
    addi r0, r4, fn_11_2BF18@l
    addi r4, r23, 0x40
    stw r0, 0xc4(r31)
    bl fn_800159AC
    lfs f0, 0x80(r23)
    lis r3, fn_11_2BF4C@ha
    lis r4, fn_11_2BFF4@ha
    stfs f0, 0x80(r31)
    addi r0, r3, fn_11_2BF4C@l
    addi r4, r4, fn_11_2BFF4@l
    lfs f0, 0x84(r23)
    stfs f0, 0x84(r31)
    lfs f0, 0x88(r23)
    stfs f0, 0x88(r31)
    lwz r3, 0x90(r23)
    stw r3, 0x90(r31)
    lwz r3, 0x94(r23)
    stw r3, 0x94(r31)
    lwz r3, 0x98(r23)
    stw r3, 0x98(r31)
    stw r4, 0x20(r31)
    stw r0, 0x2c(r31)
    lhz r0, 0x6(r31)
    ori r0, r0, 0x1
    sth r0, 0x6(r31)
    lhz r0, 0xc8(r31)
    ori r0, r0, 0x800
    sth r0, 0xc8(r31)
    L_0003041C:
    stw r31, 0x100(r23)
    lwz r4, 0x100(r23)
    cmplwi r4, 0x0
    beq L_000304EC
    addi r6, r23, 0x40
    li r3, 0x221
    li r5, 0x0
    li r7, 0x11ff
    bl fn_80067D2C
    sth r3, 0x188(r23)
    addi r6, r23, 0x40
    li r3, 0x223
    li r5, 0x0
    lwz r4, 0x100(r23)
    li r7, 0x100f
    bl fn_80067D2C
    sth r3, 0x18a(r23)
    mr r22, r23
    mr r24, r23
    li r25, 0x0
    L_0003046C:
    lwz r4, 0x100(r23)
    addi r5, r22, 0x19c
    li r3, 0x222
    li r6, 0x0
    li r7, 0x11ff
    bl fn_80067D2C
    addi r25, r25, 0x1
    sth r3, 0x194(r24)
    cmpwi r25, 0x3
    addi r22, r22, 0x30
    addi r24, r24, 0x2
    blt L_0003046C
    li r24, 0x0
    mr r22, r23
    L_000304A4:
    lwz r4, 0x100(r23)
    addi r5, r22, 0x260
    li r3, 0x21f
    li r6, 0x0
    li r7, 0x11ff
    bl fn_80067D2C
    sth r3, 0x25a(r22)
    addi r5, r22, 0x290
    li r3, 0x220
    li r6, 0x0
    lwz r4, 0x100(r23)
    li r7, 0x11ff
    bl fn_80067D2C
    addi r24, r24, 0x1
    sth r3, 0x25c(r22)
    cmpwi r24, 0x2
    addi r22, r22, 0x84
    blt L_000304A4
    L_000304EC:
    li r9, 0x0
    lis r7, lbl_80385C90@ha
    sth r9, 0x18c(r23)
    lis r3, lbl_11_rodata_1390@ha
    addi r6, r3, lbl_11_rodata_1390@l
    addi r8, r7, lbl_80385C90@l
    sth r9, 0x172(r23)
    lis r3, lbl_11_rodata_1368@ha
    lis r5, 0x4330
    lis r4, lbl_802A2B60@ha
    stb r9, 0x174(r23)
    addi r7, r29, 0x8
    lfs f0, lbl_11_rodata_1368@l(r3)
    addi r4, r4, lbl_802A2B60@l
    stb r9, 0x175(r23)
    li r0, -0x1
    lfd f2, 0x0(r6)
    stb r9, 0x176(r23)
    stw r9, 0x178(r23)
    stw r9, 0x17c(r23)
    stw r9, 0x180(r23)
    lbz r3, 0x0(r8)
    stw r5, 0xa8(r1)
    slwi r3, r3, 1
    lhax r3, r7, r3
    mulli r3, r3, 0x3c00
    stw r3, 0x184(r23)
    lbz r3, 0x0(r8)
    slwi r3, r3, 1
    lhax r3, r7, r3
    xoris r3, r3, 0x8000
    stw r3, 0xac(r1)
    lfd f1, 0xa8(r1)
    fsubs f1, f1, f2
    stfs f1, 0x164(r4)
    sth r9, 0x236(r23)
    sth r9, 0x234(r23)
    sth r9, 0x18e(r23)
    stfs f0, 0x16c(r23)
    sth r0, 0x358(r23)
    sth r0, 0x35a(r23)
    sth r0, 0x35c(r23)
    lha r0, 0xde(r23)
    sth r0, 0x3a4(r23)
    lwz r0, 0x184(r23)
    stw r0, 0x3a8(r23)
    sth r9, 0x3a0(r23)
    sth r9, 0x3a2(r23)
    stb r9, 0x3ac(r23)
    stb r9, 0x3ad(r23)
    stb r9, 0x3ae(r23)
    stb r9, 0x3af(r23)
    stb r9, 0x3b0(r23)
    stb r9, 0x3b1(r23)
    stb r9, 0x3b2(r23)
    L_000305C8:
    lis r4, lbl_80385F88@ha
    li r3, 0x0
    stw r23, lbl_80385F88@l(r4)
    bl fn_800FCD0C
    mr r3, r23
    psq_l f31, 0x158(r1), 0, 0
    lfd f31, 0x150(r1)
    psq_l f30, 0x148(r1), 0, 0
    lfd f30, 0x140(r1)
    psq_l f29, 0x138(r1), 0, 0
    lfd f29, 0x130(r1)
    psq_l f28, 0x128(r1), 0, 0
    lfd f28, 0x120(r1)
    psq_l f27, 0x118(r1), 0, 0
    lfd f27, 0x110(r1)
    psq_l f26, 0x108(r1), 0, 0
    lfd f26, 0x100(r1)
    psq_l f25, 0xf8(r1), 0, 0
    lfd f25, 0xf0(r1)
    psq_l f24, 0xe8(r1), 0, 0
    lfd f24, 0xe0(r1)
    lmw r22, 0xb8(r1)
    lwz r0, 0x164(r1)
    mtlr r0
    addi r1, r1, 0x160
    blr
}
