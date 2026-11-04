#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 lbl_11_rodata_12A0[];
extern u8 lbl_11_rodata_12A4[];
extern u8 lbl_11_rodata_12A8[];
extern u8 lbl_11_rodata_12AC[];
extern u8 lbl_11_rodata_12B0[];
extern u8 lbl_11_rodata_12B4[];
extern u8 lbl_11_rodata_12B8[];
extern u8 lbl_11_rodata_12BC[];
extern u8 lbl_11_rodata_12C0[];
extern u8 lbl_11_rodata_12C4[];
extern u8 lbl_11_rodata_12C8[];
extern u8 lbl_80385AFC[];
extern u8 lbl_80385B00[];
extern u8 lbl_80385B08[];
extern u8 lbl_80386170[];
extern void fn_11_38D38(void);
extern void fn_80015AB8(void);
extern void fn_8001DB04(void);
extern void fn_8001F194(void);
extern void fn_80020510(void);
extern void fn_80025494(void);
extern void fn_80091020(void);
extern void fn_800911D4(void);
extern void fn_800D1680(void);
extern void fn_800D2EF8(void);
extern void fn_800D335C(void);
extern void fn_8015D1C4(void);
extern void fn_8015D214(void);
extern void fn_8015D2A4(void);
extern void fn_8015D484(void);
extern void fn_8015DE64(void);
extern void fn_8015E8A8(void);
extern void fn_8015E904(void);
extern void fn_8015EA1C(void);
extern void fn_8015ECE4(void);
extern void memset(void);

asm void fn_11_29D40(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x140
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stfd f30, -0x20(r12)
    psq_st f30, -0x18(r12), 0, 0
    stfd f29, -0x30(r12)
    psq_st f29, -0x28(r12), 0, 0
    stfd f28, -0x40(r12)
    psq_st f28, -0x38(r12), 0, 0
    stmw r24, -0x60(r12)
    mr r26, r3
    lwz r28, 0x10(r3)
    lwz r3, 0x0(r28)
    addis r0, r3, 0x1
    cmplwi r0, 0xffff
    bne L_00029D9C
    li r3, 0x0
    b L_0002A558
    L_00029D9C:
    lha r0, 0xde(r28)
    cmpwi r0, 0x0
    bgt L_00029DB0
    li r3, 0x0
    b L_0002A558
    L_00029DB0:
    cmplwi r4, 0x0
    bne L_00029DD8
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_0002A554
    li r0, 0x1
    li r3, 0x1
    stw r0, 0x8(r26)
    stb r0, 0xc(r26)
    b L_0002A558
    L_00029DD8:
    cmplwi r4, 0x1
    bne L_00029FA0
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_00029E40
    li r3, 0x3
    bl fn_80015AB8
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xd4(r1)
    lis r4, lbl_11_rodata_12C8@ha
    lis r3, lbl_11_rodata_12A0@ha
    lfd f2, lbl_11_rodata_12C8@l(r4)
    stw r0, 0xd0(r1)
    addi r5, r3, lbl_11_rodata_12A0@l
    lis r3, lbl_11_rodata_12A4@ha
    lfs f1, 0x0(r5)
    lfd f0, 0xd0(r1)
    addi r4, r3, lbl_11_rodata_12A4@l
    li r3, 0x1
    fsubs f2, f0, f2
    lfs f0, 0x0(r4)
    fdivs f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x11c(r28)
    b L_0002A558
    L_00029E40:
    cmpwi r0, 0x2
    bne L_00029F14
    lis r4, lbl_11_rodata_12A8@ha
    lis r3, lbl_11_rodata_12AC@ha
    addi r5, r4, lbl_11_rodata_12A8@l
    lfs f1, lbl_11_rodata_12AC@l(r3)
    lfs f0, 0x0(r5)
    lis r4, lbl_80386170@ha
    addi r4, r4, lbl_80386170@l
    mr r5, r28
    stfs f0, 0x11c(r28)
    addi r3, r1, 0x20
    li r6, 0xb8
    li r7, 0x0
    lhz r0, 0x6(r28)
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    ori r0, r0, 0x2
    sth r0, 0x6(r28)
    bl fn_800D335C
    lis r4, lbl_80386170@ha
    addi r3, r1, 0x18
    addi r6, r4, lbl_80386170@l
    addi r4, r28, 0x40
    lwz r5, 0x0(r6)
    lwz r0, 0x4(r6)
    stw r5, 0x18(r1)
    stw r0, 0x1c(r1)
    bl fn_800D2EF8
    lis r3, lbl_80386170@ha
    lis r4, lbl_11_rodata_12B0@ha
    addi r7, r3, lbl_80386170@l
    addi r3, r1, 0x10
    lwz r6, 0x0(r7)
    addi r5, r4, lbl_11_rodata_12B0@l
    lwz r0, 0x4(r7)
    li r4, -0x1
    stw r6, 0x10(r1)
    lfs f1, 0x0(r5)
    stw r0, 0x14(r1)
    bl fn_800D1680
    lis r4, lbl_11_rodata_12B4@ha
    lis r3, lbl_11_rodata_12A8@ha
    lfs f1, lbl_11_rodata_12B4@l(r4)
    mr r6, r28
    lfs f2, lbl_11_rodata_12A8@l(r3)
    addi r4, r28, 0x80
    li r3, 0x26
    li r5, 0x0
    bl fn_800911D4
    li r3, 0x1
    b L_0002A558
    L_00029F14:
    cmpwi r0, 0x3
    bne L_0002A554
    lis r3, lbl_11_rodata_12B4@ha
    lfs f3, 0x1b8(r28)
    lfs f2, lbl_11_rodata_12B4@l(r3)
    fcmpo cr0, f3, f2
    bge L_00029F5C
    lis r4, lbl_80385B00@ha
    lis r3, lbl_11_rodata_12B8@ha
    lfs f1, lbl_80385B00@l(r4)
    lfs f0, lbl_11_rodata_12B8@l(r3)
    fmadds f0, f1, f0, f3
    stfs f0, 0x1b8(r28)
    lfs f0, 0x1b8(r28)
    fcmpo cr0, f0, f2
    ble L_00029F98
    stfs f2, 0x1b8(r28)
    b L_00029F98
    L_00029F5C:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_12A8@ha
    lfs f2, 0x11c(r28)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_11_rodata_12A8@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x11c(r28)
    lfs f1, 0x11c(r28)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00029F98
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r26)
    stb r0, 0xc(r26)
    L_00029F98:
    li r3, 0x1
    b L_0002A558
    L_00029FA0:
    cmplwi r4, 0x2
    bne L_0002A1A4
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_00029FC8
    lis r4, lbl_11_rodata_12A8@ha
    li r3, 0x1
    lfs f0, lbl_11_rodata_12A8@l(r4)
    stfs f0, 0x1c4(r28)
    b L_0002A558
    L_00029FC8:
    cmpwi r0, 0x3
    bne L_0002A554
    lis r6, lbl_11_rodata_12A8@ha
    lis r5, lbl_11_rodata_12AC@ha
    addi r7, r6, lbl_11_rodata_12A8@l
    lis r4, lbl_11_rodata_12BC@ha
    addi r6, r5, lbl_11_rodata_12AC@l
    lis r3, lbl_11_rodata_12B4@ha
    li r0, 0x0
    lis r8, lbl_80385AFC@ha
    lis r5, lbl_80385B08@ha
    stw r0, 0x274(r28)
    lfs f30, 0x0(r7)
    mr r30, r28
    lfs f31, 0x0(r6)
    mr r29, r28
    lfs f28, lbl_11_rodata_12BC@l(r4)
    addi r31, r8, lbl_80385AFC@l
    lfs f29, lbl_11_rodata_12B4@l(r3)
    addi r25, r5, lbl_80385B08@l
    li r27, 0x0
    L_0002A01C:
    bl fn_8015D1C4
    lwz r3, 0x244(r30)
    bl fn_8015D484
    lwz r3, 0x234(r30)
    bl fn_8015D2A4
    lwz r0, 0x0(r31)
    addi r3, r29, 0x1d4
    lwz r5, 0x234(r30)
    addi r4, r1, 0x70
    slwi r0, r0, 8
    srawi r0, r0, 8
    addze r0, r0
    add r0, r5, r0
    stw r0, 0x234(r30)
    lwz r0, 0x0(r31)
    lwz r5, 0x244(r30)
    mulli r0, r0, 0x55
    srawi r0, r0, 8
    addze r0, r0
    add r0, r5, r0
    stw r0, 0x244(r30)
    stfs f30, 0x70(r1)
    stfs f30, 0x74(r1)
    stfs f31, 0x78(r1)
    bl fn_8015EA1C
    stfs f30, 0x70(r1)
    addi r3, r1, 0x60
    addi r4, r1, 0x70
    stfs f30, 0x74(r1)
    lfs f0, 0x254(r30)
    stfs f0, 0x78(r1)
    bl fn_8015EA1C
    addi r3, r1, 0x70
    addi r4, r1, 0x60
    addi r5, r29, 0x1e0
    bl fn_8015E8A8
    lfs f2, 0x70(r1)
    lfs f3, 0x1c4(r28)
    lfs f1, 0x74(r1)
    lfs f0, 0x78(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x70(r1)
    stfs f1, 0x74(r1)
    stfs f0, 0x78(r1)
    lfs f0, 0x1e0(r29)
    fadds f0, f0, f2
    stfs f0, 0x1e0(r29)
    lfs f1, 0x1e4(r29)
    lfs f0, 0x74(r1)
    fadds f0, f1, f0
    stfs f0, 0x1e4(r29)
    lfs f1, 0x1e8(r29)
    lfs f0, 0x78(r1)
    fadds f0, f1, f0
    stfs f0, 0x1e8(r29)
    lfs f1, 0x0(r25)
    lfs f0, 0x1c4(r28)
    fmadds f0, f1, f28, f0
    stfs f0, 0x1c4(r28)
    lfs f0, 0x1c4(r28)
    fcmpo cr0, f0, f29
    cror eq, gt, eq
    bne L_0002A12C
    lis r3, lbl_11_rodata_12B4@ha
    lfs f0, lbl_11_rodata_12B4@l(r3)
    stfs f0, 0x1c4(r28)
    L_0002A12C:
    addi r27, r27, 0x1
    addi r29, r29, 0x18
    cmpwi r27, 0x4
    addi r30, r30, 0x4
    blt L_0002A01C
    li r3, 0x0
    bl fn_8001DB04
    mr. r4, r3
    beq L_0002A19C
    addi r3, r1, 0x50
    addi r4, r4, 0x80
    addi r5, r28, 0x80
    bl fn_8015E8A8
    addi r3, r1, 0x50
    bl fn_8015ECE4
    fmr f30, f1
    lwz r3, 0x128(r28)
    li r4, 0x3
    bl fn_11_38D38
    fcmpo cr0, f30, f1
    bge L_0002A19C
    li r0, 0x3
    lis r3, lbl_11_rodata_12A8@ha
    stw r0, 0x8(r26)
    li r0, 0x1
    lfs f0, lbl_11_rodata_12A8@l(r3)
    stb r0, 0xc(r26)
    stfs f0, 0x264(r28)
    L_0002A19C:
    li r3, 0x1
    b L_0002A558
    L_0002A1A4:
    cmplwi r4, 0x3
    bne L_0002A54C
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_0002A204
    lis r3, lbl_11_rodata_12C0@ha
    lis r4, lbl_11_rodata_12A8@ha
    addi r5, r3, lbl_11_rodata_12C0@l
    lfs f2, lbl_11_rodata_12A8@l(r4)
    lfs f0, 0x0(r5)
    lis r3, lbl_11_rodata_12B4@ha
    lfs f1, lbl_11_rodata_12B4@l(r3)
    li r0, -0x1
    stfs f0, 0x1bc(r28)
    mr r6, r28
    addi r4, r28, 0x80
    li r3, 0x27
    stfs f2, 0x1c4(r28)
    li r5, 0x0
    stw r0, 0x1cc(r28)
    bl fn_800911D4
    stw r3, 0x1cc(r28)
    li r3, 0x1
    b L_0002A558
    L_0002A204:
    cmpwi r0, 0x2
    bne L_0002A228
    lis r4, lbl_11_rodata_12A8@ha
    lwz r3, 0x1cc(r28)
    lfs f1, lbl_11_rodata_12A8@l(r4)
    bl fn_80091020
    stw r3, 0x1cc(r28)
    li r3, 0x1
    b L_0002A558
    L_0002A228:
    cmpwi r0, 0x3
    bne L_0002A554
    li r3, 0x0
    bl fn_8001DB04
    mr. r31, r3
    beq L_0002A544
    addi r3, r1, 0x40
    addi r4, r31, 0x80
    addi r5, r28, 0x80
    bl fn_8015E8A8
    addi r3, r1, 0x40
    mr r4, r3
    bl fn_80020510
    lis r4, lbl_11_rodata_12AC@ha
    fmr f31, f1
    lfs f3, 0x40(r1)
    lis r3, lbl_11_rodata_12A8@ha
    lfs f2, lbl_11_rodata_12AC@l(r4)
    lfs f0, 0x44(r1)
    fmuls f4, f3, f2
    lfs f1, 0x48(r1)
    fmuls f3, f0, f2
    lfs f0, lbl_11_rodata_12A8@l(r3)
    fmuls f2, f1, f2
    stfs f4, 0x40(r1)
    stfs f3, 0x44(r1)
    stfs f2, 0x48(r1)
    lfs f1, 0x80(r28)
    fadds f1, f4, f1
    stfs f1, 0x40(r1)
    lfs f1, 0x84(r28)
    fadds f1, f3, f1
    stfs f1, 0x44(r1)
    lfs f1, 0x88(r28)
    fadds f1, f2, f1
    stfs f1, 0x48(r1)
    lfs f1, 0x1bc(r28)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_0002A378
    lfs f0, 0x254(r28)
    fcmpo cr0, f31, f0
    cror eq, lt, eq
    bne L_0002A378
    addi r3, r1, 0xa0
    li r4, 0x0
    li r5, 0x2c
    bl memset
    li r0, 0x56
    li r3, 0x56
    sth r0, 0xc8(r1)
    bl fn_8001F194
    li r7, 0x670
    li r0, 0x1
    stb r0, 0xc0(r1)
    lis r4, lbl_11_rodata_12C4@ha
    lis r5, 0x4330
    lis r6, lbl_11_rodata_12C8@ha
    stw r28, 0xa0(r1)
    li r0, 0x4
    lfs f0, lbl_11_rodata_12C4@l(r4)
    stw r7, 0xc4(r1)
    lfd f2, lbl_11_rodata_12C8@l(r6)
    lfs f1, 0x80(r31)
    stw r5, 0xd0(r1)
    stfs f1, 0xa4(r1)
    lfs f1, 0x84(r31)
    stfs f1, 0xa8(r1)
    lfs f1, 0x88(r31)
    stfs f1, 0xac(r1)
    lha r4, 0x6(r3)
    addi r3, r1, 0xa0
    xoris r4, r4, 0x8000
    stb r0, 0xca(r1)
    stw r4, 0xd4(r1)
    lfd f1, 0xd0(r1)
    fsubs f1, f1, f2
    fdivs f0, f1, f0
    stfs f0, 0xb0(r1)
    bl fn_80025494
    lis r3, lbl_11_rodata_12B4@ha
    lfs f0, lbl_11_rodata_12B4@l(r3)
    stfs f0, 0x1bc(r28)
    b L_0002A3A8
    L_0002A378:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_12A8@ha
    lfs f2, 0x1bc(r28)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_11_rodata_12A8@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x1bc(r28)
    lfs f1, 0x1bc(r28)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_0002A3A8
    stfs f0, 0x1bc(r28)
    L_0002A3A8:
    lis r3, lbl_11_rodata_12B4@ha
    li r0, 0x1
    lis r4, lbl_80385B08@ha
    stw r0, 0x274(r28)
    lfs f30, lbl_11_rodata_12B4@l(r3)
    mr r25, r28
    mr r29, r28
    addi r30, r1, 0x8c
    addi r27, r4, lbl_80385B08@l
    li r24, 0x0
    L_0002A3D0:
    addi r3, r28, 0x40
    bl fn_8015D214
    bl fn_8015DE64
    addi r3, r1, 0x80
    addi r4, r1, 0x40
    bl fn_8015EA1C
    addi r3, r28, 0x40
    bl fn_8015D214
    bl fn_8015DE64
    mr r3, r30
    addi r4, r31, 0x80
    bl fn_8015EA1C
    li r0, 0x1
    lhz r3, 0x12e(r28)
    slw r0, r0, r24
    and. r0, r3, r0
    beq L_0002A464
    mr r4, r30
    addi r3, r1, 0x30
    addi r5, r1, 0x80
    bl fn_8015E8A8
    addi r3, r1, 0x30
    mr r4, r3
    bl fn_8015E904
    lfs f0, 0x30(r1)
    lfs f3, 0x254(r25)
    lfs f1, 0x34(r1)
    fmuls f2, f0, f3
    lfs f0, 0x38(r1)
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x30(r1)
    stfs f1, 0x34(r1)
    stfs f0, 0x38(r1)
    stfs f2, 0x8c(r1)
    stfs f1, 0x90(r1)
    stfs f0, 0x94(r1)
    L_0002A464:
    mr r4, r30
    addi r3, r1, 0x30
    addi r5, r29, 0x1e0
    bl fn_8015E8A8
    lfs f2, 0x30(r1)
    lfs f3, 0x1c4(r28)
    lfs f1, 0x34(r1)
    lfs f0, 0x38(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x30(r1)
    stfs f1, 0x34(r1)
    stfs f0, 0x38(r1)
    lfs f0, 0x1e0(r29)
    fadds f0, f0, f2
    stfs f0, 0x1e0(r29)
    lfs f1, 0x1e4(r29)
    lfs f0, 0x34(r1)
    fadds f0, f1, f0
    stfs f0, 0x1e4(r29)
    lfs f1, 0x1e8(r29)
    lfs f0, 0x38(r1)
    fadds f0, f1, f0
    stfs f0, 0x1e8(r29)
    lfs f1, 0x1c4(r28)
    lfs f0, 0x0(r27)
    fadds f0, f1, f0
    stfs f0, 0x1c4(r28)
    lfs f0, 0x1c4(r28)
    fcmpo cr0, f0, f30
    cror eq, gt, eq
    bne L_0002A4F4
    lis r3, lbl_11_rodata_12B4@ha
    lfs f0, lbl_11_rodata_12B4@l(r3)
    stfs f0, 0x1c4(r28)
    L_0002A4F4:
    lfs f0, 0x80(r1)
    addi r24, r24, 0x1
    cmpwi r24, 0x4
    addi r25, r25, 0x4
    stfs f0, 0x1d4(r29)
    lfs f0, 0x84(r1)
    stfs f0, 0x1d8(r29)
    lfs f0, 0x88(r1)
    stfs f0, 0x1dc(r29)
    addi r29, r29, 0x18
    blt L_0002A3D0
    lwz r3, 0x128(r28)
    li r4, 0x3
    bl fn_11_38D38
    fcmpo cr0, f31, f1
    ble L_0002A544
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r26)
    stb r0, 0xc(r26)
    L_0002A544:
    li r3, 0x1
    b L_0002A558
    L_0002A54C:
    li r3, 0x0
    b L_0002A558
    L_0002A554:
    li r3, 0x0
    L_0002A558:
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lfd f31, -0x10(r10)
    psq_l f30, -0x18(r10), 0, 0
    lfd f30, -0x20(r10)
    psq_l f29, -0x28(r10), 0, 0
    lfd f29, -0x30(r10)
    psq_l f28, -0x38(r10), 0, 0
    lfd f28, -0x40(r10)
    lmw r24, -0x60(r10)
    lwz r0, 0x4(r10)
    mtlr r0
    mr r1, r10
    blr
}
