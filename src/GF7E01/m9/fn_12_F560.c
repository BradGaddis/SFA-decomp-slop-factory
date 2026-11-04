#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 jumptable_12_data_4E0[];
extern u8 lbl_12_data_420[];
extern u8 lbl_12_rodata_73C[];
extern u8 lbl_12_rodata_74C[];
extern u8 lbl_12_rodata_758[];
extern u8 lbl_12_rodata_75C[];
extern u8 lbl_12_rodata_760[];
extern u8 lbl_12_rodata_764[];
extern u8 lbl_12_rodata_768[];
extern u8 lbl_12_rodata_76C[];
extern u8 lbl_12_rodata_770[];
extern u8 lbl_12_rodata_774[];
extern u8 lbl_12_rodata_778[];
extern u8 lbl_12_rodata_77C[];
extern u8 lbl_12_rodata_780[];
extern u8 lbl_12_rodata_784[];
extern u8 lbl_12_rodata_788[];
extern u8 lbl_12_rodata_78C[];
extern u8 lbl_12_rodata_790[];
extern u8 lbl_80223CE8[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385B08[];
extern void fn_8001295C(void);
extern void fn_800131C4(void);
extern void fn_80015AB8(void);
extern void fn_8001DA20(void);
extern void fn_8001DB04(void);
extern void fn_800315D8(void);
extern void fn_80031934(void);
extern void fn_8003CFD0(void);
extern void fn_8008C92C(void);
extern void fn_80091020(void);
extern void fn_800911D4(void);
extern void fn_8009145C(void);
extern void fn_800D1834(void);
extern void fn_800D2250(void);
extern void fn_800D2D78(void);
extern void fn_800D31D8(void);
extern void fn_800D335C(void);
extern void fn_80106FBC(void);
extern void fn_801148EC(void);
extern void fn_80114918(void);
extern void fn_8011497C(void);
extern void fn_80123AE4(void);
extern void fn_80123F20(void);
extern void fn_80124060(void);
extern void fn_801243BC(void);
extern void fn_8015D214(void);
extern void fn_8015E8A8(void);
extern void fn_8015E8DC(void);
extern void fn_8015E904(void);
extern void fn_8015EAE8(void);
extern void fn_8015ECE4(void);
extern void fn_8015EF74(void);
extern void fn_8015EFD0(void);

asm void fn_12_F560(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x200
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
    stmw r22, -0x68(r12)
    mr r30, r3
    lis r3, lbl_12_data_420@ha
    lwz r0, 0x2e8(r30)
    addi r31, r3, lbl_12_data_420@l
    lwz r4, 0x10(r30)
    cmplw r0, r4
    bne L_0000F5C8
    lwz r3, 0x2ec(r30)
    lwz r0, 0x0(r4)
    cmplw r3, r0
    beq L_0000F5DC
    L_0000F5C8:
    lis r3, lbl_802B2900@ha
    mr r4, r30
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    b L_000103B8
    L_0000F5DC:
    lhz r3, 0x100(r30)
    rlwinm. r0, r3, 0, 17, 17
    beq L_0000F5F8
    lhz r0, 0x6(r30)
    rlwinm r0, r0, 0, 31, 29
    sth r0, 0x6(r30)
    b L_0000F624
    L_0000F5F8:
    rlwinm. r0, r3, 0, 23, 23
    beq L_0000F618
    rlwinm. r0, r3, 0, 19, 19
    beq L_0000F618
    lhz r0, 0x6(r30)
    ori r0, r0, 0x2
    sth r0, 0x6(r30)
    b L_0000F624
    L_0000F618:
    lhz r0, 0x6(r30)
    rlwinm r0, r0, 0, 31, 29
    sth r0, 0x6(r30)
    L_0000F624:
    addi r3, r1, 0xe0
    bl fn_80106FBC
    lhz r0, 0x100(r30)
    rlwinm. r0, r0, 0, 23, 23
    bne L_0000F674
    lwz r3, 0x2e4(r30)
    lwz r0, 0x14c(r1)
    cmpw r3, r0
    bge L_0000F674
    lbz r0, 0x200(r30)
    cmplwi r0, 0x2
    blt L_0000F65C
    cmplwi r0, 0x4
    ble L_0000F674
    L_0000F65C:
    lhz r3, 0x100(r30)
    li r0, 0x6
    ori r3, r3, 0x4000
    sth r3, 0x100(r30)
    stb r0, 0x200(r30)
    b L_000102A8
    L_0000F674:
    addi r3, r30, 0xe8
    bl fn_801243BC
    lbz r0, 0x201(r30)
    cmplwi r0, 0x0
    bne L_0000F748
    li r3, 0x3
    bl fn_80015AB8
    clrlwi r3, r3, 16
    lis r4, 0x4330
    lwz r0, 0x2dc(r30)
    xoris r3, r3, 0x8000
    stw r3, 0x164(r1)
    lis r5, lbl_12_rodata_790@ha
    xoris r0, r0, 0x8000
    lis r3, lbl_80385B08@ha
    stw r4, 0x160(r1)
    lfd f3, lbl_12_rodata_790@l(r5)
    lfd f0, 0x160(r1)
    stw r0, 0x16c(r1)
    fsubs f2, f0, f3
    lfs f1, lbl_80385B08@l(r3)
    stw r4, 0x168(r1)
    li r3, 0x3
    lfd f0, 0x168(r1)
    fsubs f0, f0, f3
    fmadds f0, f1, f2, f0
    fctiwz f0, f0
    stfd f0, 0x170(r1)
    lwz r0, 0x174(r1)
    stw r0, 0x2dc(r30)
    bl fn_80015AB8
    clrlwi r3, r3, 16
    lis r4, 0x4330
    lwz r0, 0x2e0(r30)
    xoris r3, r3, 0x8000
    stw r3, 0x17c(r1)
    lis r5, lbl_12_rodata_790@ha
    xoris r0, r0, 0x8000
    lis r3, lbl_80385B08@ha
    stw r4, 0x178(r1)
    lfd f3, lbl_12_rodata_790@l(r5)
    lfd f0, 0x178(r1)
    stw r0, 0x184(r1)
    fsubs f2, f0, f3
    lfs f1, lbl_80385B08@l(r3)
    stw r4, 0x180(r1)
    lfd f0, 0x180(r1)
    fsubs f0, f0, f3
    fmadds f0, f1, f2, f0
    fctiwz f0, f0
    stfd f0, 0x188(r1)
    lwz r0, 0x18c(r1)
    stw r0, 0x2e0(r30)
    L_0000F748:
    lwz r3, 0x2dc(r30)
    bl fn_8015EFD0
    lis r4, lbl_12_rodata_74C@ha
    lis r3, lbl_12_rodata_760@ha
    lfs f2, lbl_12_rodata_74C@l(r4)
    lfs f0, lbl_12_rodata_760@l(r3)
    fadds f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x2d4(r30)
    lwz r3, 0x2e0(r30)
    bl fn_8015EFD0
    lis r3, lbl_12_rodata_74C@ha
    lis r4, lbl_12_rodata_760@ha
    addi r5, r3, lbl_12_rodata_74C@l
    mr r24, r30
    lfs f0, 0x0(r5)
    addi r6, r4, lbl_12_rodata_760@l
    lis r3, lbl_12_rodata_758@ha
    lis r5, lbl_12_rodata_75C@ha
    fadds f1, f0, f1
    lfs f0, 0x0(r6)
    lis r4, lbl_12_rodata_764@ha
    lfs f31, lbl_12_rodata_758@l(r3)
    lfs f29, lbl_12_rodata_75C@l(r5)
    mr r23, r30
    fmuls f0, f0, f1
    lfs f30, lbl_12_rodata_764@l(r4)
    addi r22, r31, 0x10
    li r28, 0x0
    stfs f0, 0x2d8(r30)
    L_0000F7C0:
    lfs f0, 0x2d4(r24)
    mr r27, r23
    addi r26, r22, 0x4
    addi r25, r22, 0x8
    fdivs f0, f0, f30
    li r29, 0x0
    fmuls f28, f29, f0
    L_0000F7DC:
    subfic r0, r29, 0x4
    li r3, -0x4000
    divw r5, r3, r0
    addi r4, r1, 0x1c
    li r0, 0x0
    sth r0, 0x1e(r1)
    addi r3, r1, 0xb0
    sth r0, 0x20(r1)
    sth r5, 0x1c(r1)
    li r5, 0x2
    bl fn_8001295C
    lfs f0, 0x0(r22)
    addi r3, r1, 0x78
    stfs f28, 0x7c(r1)
    mr r4, r3
    addi r5, r1, 0xb0
    stfs f0, 0x78(r1)
    stfs f31, 0x80(r1)
    bl fn_800131C4
    cmpwi r29, 0x0
    beq L_0000F864
    lfs f1, 0x208(r27)
    lfs f0, 0x78(r1)
    fadds f0, f1, f0
    stfs f0, 0x214(r27)
    lfs f1, 0x20c(r27)
    lfs f0, 0x7c(r1)
    fadds f0, f1, f0
    stfs f0, 0x218(r27)
    lfs f1, 0x210(r27)
    lfs f0, 0x80(r1)
    fadds f0, f1, f0
    stfs f0, 0x21c(r27)
    b L_0000F87C
    L_0000F864:
    lfs f0, 0x0(r22)
    stfs f0, 0x214(r27)
    lfs f0, 0x0(r26)
    stfs f0, 0x218(r27)
    lfs f0, 0x0(r25)
    stfs f0, 0x21c(r27)
    L_0000F87C:
    addi r29, r29, 0x1
    addi r27, r27, 0xc
    cmpwi r29, 0x4
    blt L_0000F7DC
    addi r28, r28, 0x1
    addi r23, r23, 0x60
    cmpwi r28, 0x2
    addi r22, r22, 0xc
    addi r24, r24, 0x4
    blt L_0000F7C0
    lbz r0, 0xfe(r30)
    cmpwi r0, 0x1
    bne L_0001029C
    lhz r0, 0x100(r30)
    rlwinm. r0, r0, 0, 17, 17
    beq L_0000F8C4
    li r0, 0x6
    stb r0, 0x200(r30)
    L_0000F8C4:
    lbz r0, 0x200(r30)
    cmplwi r0, 0x6
    bgt L_00010164
    lis r3, jumptable_12_data_4E0@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_12_data_4E0@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    addi r4, r1, 0x6c
    li r3, 0x0
    bl fn_8001DA20
    addi r3, r1, 0x6c
    addi r5, r30, 0x80
    mr r4, r3
    bl fn_8015E8A8
    addi r3, r1, 0x6c
    bl fn_8015ECE4
    fmr f31, f1
    addi r3, r30, 0x1f0
    addi r4, r1, 0x6c
    bl fn_8015E904
    lfs f1, 0x114(r30)
    lis r3, lbl_12_rodata_768@ha
    lfs f0, 0x1f4(r30)
    lfs f2, 0x110(r30)
    fmuls f0, f1, f0
    lfs f1, 0x1f0(r30)
    lfs f4, 0x118(r30)
    lfs f3, 0x1f8(r30)
    fmadds f1, f2, f1, f0
    lfs f0, lbl_12_rodata_768@l(r3)
    fmadds f1, f4, f3, f1
    fcmpo cr0, f1, f0
    bge L_0000F9A0
    lis r3, lbl_12_rodata_76C@ha
    lis r4, lbl_80385B08@ha
    addi r5, r3, lbl_12_rodata_76C@l
    lfs f0, 0x1fc(r30)
    lfs f1, 0x0(r5)
    lis r3, lbl_12_rodata_758@ha
    lfsu f2, lbl_80385B08@l(r4)
    fmuls f3, f1, f0
    lfs f1, 0x180(r30)
    lfs f0, lbl_12_rodata_758@l(r3)
    fnmsubs f1, f3, f2, f1
    stfs f1, 0x180(r30)
    lfs f1, 0x180(r30)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_0000F9A0
    lfs f1, 0x1fc(r30)
    lfs f0, 0x0(r4)
    fmuls f0, f1, f0
    stfs f0, 0x180(r30)
    L_0000F9A0:
    lis r4, lbl_12_rodata_770@ha
    addi r3, r30, 0x110
    addi r5, r4, lbl_12_rodata_770@l
    addi r4, r30, 0x1f0
    lfs f1, 0x0(r5)
    li r5, 0x1ae
    bl fn_800315D8
    addi r3, r30, 0x110
    mr r4, r3
    bl fn_8015E904
    lis r4, lbl_80385B08@ha
    lis r3, lbl_12_rodata_74C@ha
    lfs f2, 0x11c(r30)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_12_rodata_74C@l(r3)
    fadds f1, f2, f1
    stfs f1, 0x11c(r30)
    lfs f1, 0x11c(r30)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_0000FA24
    lis r3, lbl_12_rodata_758@ha
    li r0, 0x1
    lfs f0, lbl_12_rodata_758@l(r3)
    stfs f0, 0x11c(r30)
    lfs f0, 0xe0(r1)
    stfs f0, 0x15c(r30)
    lfs f0, 0xe4(r1)
    stfs f0, 0x160(r30)
    lfs f0, 0xe8(r1)
    stfs f0, 0x164(r30)
    stb r0, 0x200(r30)
    b L_00010164
    L_0000FA24:
    lis r3, lbl_12_rodata_774@ha
    lfs f0, lbl_12_rodata_774@l(r3)
    fcmpo cr0, f31, f0
    bge L_00010164
    lis r3, lbl_12_rodata_758@ha
    li r0, 0x2
    lfs f0, lbl_12_rodata_758@l(r3)
    stfs f0, 0x11c(r30)
    lbz r3, 0x201(r30)
    addi r3, r3, 0x1
    stb r3, 0x201(r30)
    stb r0, 0x200(r30)
    b L_00010164
    lis r4, lbl_80385B08@ha
    lis r3, lbl_12_rodata_74C@ha
    lfs f2, 0x11c(r30)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_12_rodata_74C@l(r3)
    fadds f1, f2, f1
    stfs f1, 0x11c(r30)
    lfs f1, 0x11c(r30)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00010164
    lis r3, lbl_12_rodata_758@ha
    li r0, 0x0
    lfs f0, lbl_12_rodata_758@l(r3)
    stfs f0, 0x11c(r30)
    lfs f0, 0xe0(r1)
    stfs f0, 0x15c(r30)
    lfs f0, 0xe4(r1)
    stfs f0, 0x160(r30)
    lfs f0, 0xe8(r1)
    stfs f0, 0x164(r30)
    stb r0, 0x200(r30)
    b L_00010164
    addi r4, r1, 0x60
    li r3, 0x0
    bl fn_8001DA20
    addi r3, r1, 0x60
    addi r5, r30, 0x80
    mr r4, r3
    bl fn_8015E8A8
    addi r3, r1, 0x60
    bl fn_8015ECE4
    addi r3, r30, 0x1f0
    addi r4, r1, 0x60
    bl fn_8015E904
    lfs f1, 0x114(r30)
    lis r3, lbl_12_rodata_768@ha
    lfs f0, 0x1f4(r30)
    lfs f2, 0x110(r30)
    fmuls f0, f1, f0
    lfs f1, 0x1f0(r30)
    lfs f4, 0x118(r30)
    lfs f3, 0x1f8(r30)
    fmadds f1, f2, f1, f0
    lfs f0, lbl_12_rodata_768@l(r3)
    fmadds f1, f4, f3, f1
    fcmpo cr0, f1, f0
    bge L_0000FB68
    lis r3, lbl_12_rodata_76C@ha
    lis r4, lbl_80385B08@ha
    addi r5, r3, lbl_12_rodata_76C@l
    lfs f0, 0x1fc(r30)
    lfs f1, 0x0(r5)
    lis r3, lbl_12_rodata_758@ha
    lfsu f2, lbl_80385B08@l(r4)
    fmuls f3, f1, f0
    lfs f1, 0x180(r30)
    lfs f0, lbl_12_rodata_758@l(r3)
    fnmsubs f1, f3, f2, f1
    stfs f1, 0x180(r30)
    lfs f1, 0x180(r30)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_0000FB68
    lfs f1, 0x1fc(r30)
    lfs f0, 0x0(r4)
    fmuls f0, f1, f0
    stfs f0, 0x180(r30)
    L_0000FB68:
    lis r4, lbl_12_rodata_770@ha
    addi r3, r30, 0x110
    addi r5, r4, lbl_12_rodata_770@l
    addi r4, r30, 0x1f0
    lfs f1, 0x0(r5)
    li r5, 0x1ae
    bl fn_800315D8
    addi r3, r30, 0x110
    mr r4, r3
    bl fn_8015E904
    lis r4, lbl_80385B08@ha
    lfs f1, 0x11c(r30)
    lfs f0, lbl_80385B08@l(r4)
    lis r3, 0x1
    addi r4, r3, -0x8000
    li r5, 0x1ae
    fadds f0, f1, f0
    li r6, 0x100
    stfs f0, 0x11c(r30)
    lwz r3, 0x2dc(r30)
    bl fn_80031934
    stw r3, 0x2dc(r30)
    lis r3, 0x1
    addi r4, r3, -0x8000
    li r5, 0x1ae
    lwz r3, 0x2e0(r30)
    li r6, 0x100
    bl fn_80031934
    stw r3, 0x2e0(r30)
    lis r3, lbl_12_rodata_74C@ha
    lfs f0, lbl_12_rodata_74C@l(r3)
    lfs f1, 0x11c(r30)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00010164
    lis r3, lbl_12_rodata_758@ha
    li r0, 0x3
    lfs f0, lbl_12_rodata_758@l(r3)
    stfs f0, 0x11c(r30)
    stb r0, 0x200(r30)
    b L_00010164
    addi r4, r1, 0x54
    li r3, 0x0
    bl fn_8001DA20
    addi r3, r1, 0x54
    addi r5, r30, 0x80
    mr r4, r3
    bl fn_8015E8A8
    addi r3, r1, 0x54
    bl fn_8015ECE4
    addi r3, r30, 0x1f0
    addi r4, r1, 0x54
    bl fn_8015E904
    lfs f1, 0x114(r30)
    lis r3, lbl_12_rodata_768@ha
    lfs f0, 0x1f4(r30)
    lfs f2, 0x110(r30)
    fmuls f0, f1, f0
    lfs f1, 0x1f0(r30)
    lfs f4, 0x118(r30)
    lfs f3, 0x1f8(r30)
    fmadds f1, f2, f1, f0
    lfs f0, lbl_12_rodata_768@l(r3)
    fmadds f1, f4, f3, f1
    fcmpo cr0, f1, f0
    bge L_0000FCC0
    lis r3, lbl_12_rodata_76C@ha
    lis r4, lbl_80385B08@ha
    addi r5, r3, lbl_12_rodata_76C@l
    lfs f0, 0x1fc(r30)
    lfs f1, 0x0(r5)
    lis r3, lbl_12_rodata_758@ha
    lfsu f2, lbl_80385B08@l(r4)
    fmuls f3, f1, f0
    lfs f1, 0x180(r30)
    lfs f0, lbl_12_rodata_758@l(r3)
    fnmsubs f1, f3, f2, f1
    stfs f1, 0x180(r30)
    lfs f1, 0x180(r30)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_0000FCC0
    lfs f1, 0x1fc(r30)
    lfs f0, 0x0(r4)
    fmuls f0, f1, f0
    stfs f0, 0x180(r30)
    L_0000FCC0:
    lis r4, lbl_12_rodata_770@ha
    addi r3, r30, 0x110
    addi r5, r4, lbl_12_rodata_770@l
    addi r4, r30, 0x1f0
    lfs f1, 0x0(r5)
    li r5, 0x1ae
    bl fn_800315D8
    addi r3, r30, 0x110
    mr r4, r3
    bl fn_8015E904
    lis r4, lbl_80385B08@ha
    lis r3, lbl_12_rodata_764@ha
    lfs f2, 0x11c(r30)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_12_rodata_764@l(r3)
    fadds f1, f2, f1
    stfs f1, 0x11c(r30)
    lfs f1, 0x11c(r30)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_0000FD2C
    lis r3, lbl_12_rodata_758@ha
    li r0, 0x5
    lfs f0, lbl_12_rodata_758@l(r3)
    stfs f0, 0x11c(r30)
    stb r0, 0x200(r30)
    b L_00010164
    L_0000FD2C:
    lis r4, lbl_80223CE8@ha
    mr r3, r30
    addi r5, r4, lbl_80223CE8@l
    addi r4, r30, 0x80
    lfs f1, 0x1098(r5)
    li r5, 0x3f
    bl fn_80124060
    cmpwi r3, 0x0
    beq L_00010164
    bl fn_80114918
    extsb r3, r3
    slwi r0, r3, 30
    srwi r3, r3, 31
    subf r0, r3, r0
    rotlwi r0, r0, 2
    add r0, r0, r3
    stb r0, 0x203(r30)
    lbz r3, 0x203(r30)
    extsb. r0, r3
    bge L_0000FD94
    lis r3, lbl_12_rodata_758@ha
    li r0, 0x5
    lfs f0, lbl_12_rodata_758@l(r3)
    stfs f0, 0x11c(r30)
    stb r0, 0x200(r30)
    b L_00010164
    L_0000FD94:
    extsb r3, r3
    li r4, 0x1
    bl fn_801148EC
    lis r3, lbl_12_rodata_758@ha
    li r0, 0x4
    addi r4, r3, lbl_12_rodata_758@l
    stb r0, 0x200(r30)
    lfs f2, 0x0(r4)
    lis r3, lbl_12_rodata_778@ha
    addi r4, r3, lbl_12_rodata_778@l
    li r5, 0x0
    lfs f0, 0x0(r4)
    lis r3, lbl_12_rodata_74C@ha
    stfs f2, 0x180(r30)
    addi r4, r30, 0x80
    lfs f1, lbl_12_rodata_74C@l(r3)
    li r3, 0xb5
    stfs f0, 0x11c(r30)
    li r6, 0x0
    bl fn_800911D4
    stw r3, 0x204(r30)
    li r4, 0x0
    lwz r3, 0x20c(r30)
    cmplwi r3, 0x0
    beq L_0000FE0C
    lwz r3, 0x0(r3)
    lwz r0, 0x210(r30)
    cmplw r3, r0
    bne L_0000FE0C
    li r4, 0x1
    L_0000FE0C:
    clrlwi. r0, r4, 24
    bne L_00010164
    lis r3, lbl_12_rodata_74C@ha
    mr r5, r30
    addi r4, r3, lbl_12_rodata_74C@l
    addi r3, r1, 0x4c
    lfs f1, 0x0(r4)
    addi r4, r30, 0x20c
    li r6, 0xba
    li r7, 0x0
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lwz r5, 0x20c(r30)
    addi r3, r1, 0x44
    lwz r0, 0x210(r30)
    addi r4, r30, 0x80
    stw r5, 0x44(r1)
    stw r0, 0x48(r1)
    bl fn_800D2D78
    lwz r4, 0x20c(r30)
    lis r3, lbl_12_rodata_764@ha
    lwz r0, 0x210(r30)
    lfs f1, lbl_12_rodata_764@l(r3)
    addi r3, r1, 0x3c
    stw r4, 0x3c(r1)
    stw r0, 0x40(r1)
    bl fn_800D2250
    lis r4, lbl_12_rodata_73C@ha
    addi r3, r1, 0x34
    addi r5, r4, lbl_12_rodata_73C@l
    addi r4, r1, 0x14
    lwz r0, 0x0(r5)
    li r5, 0xff
    stw r0, 0x14(r1)
    lwz r6, 0x20c(r30)
    lwz r0, 0x210(r30)
    stw r6, 0x34(r1)
    stw r0, 0x38(r1)
    bl fn_800D1834
    b L_00010164
    addi r4, r1, 0xa0
    li r3, 0x0
    bl fn_8001DA20
    li r3, 0x0
    bl fn_8001DB04
    mr. r29, r3
    beq L_0000FF4C
    lbz r0, 0x4(r29)
    cmplwi r0, 0x6
    bne L_0000FF4C
    addi r3, r29, 0x40
    bl fn_8015D214
    lbz r0, 0x203(r30)
    addi r3, r1, 0xa0
    addi r6, r31, 0x28
    extsb r0, r0
    mr r4, r3
    mulli r0, r0, 0xc
    add r5, r6, r0
    lfsx f2, r6, r0
    lfs f1, 0x4(r5)
    lfs f0, 0x8(r5)
    stfs f2, 0xa0(r1)
    stfs f1, 0xa4(r1)
    stfs f0, 0xa8(r1)
    bl fn_8015EAE8
    lfs f1, 0xa0(r1)
    lfs f0, 0x70(r29)
    lfs f2, 0xa4(r1)
    fadds f0, f1, f0
    lfs f1, 0xa8(r1)
    stfs f0, 0xa0(r1)
    lfs f0, 0x74(r29)
    fadds f0, f2, f0
    stfs f0, 0xa4(r1)
    lfs f0, 0x78(r29)
    fadds f0, f1, f0
    stfs f0, 0xa8(r1)
    L_0000FF4C:
    lis r4, lbl_12_rodata_77C@ha
    addi r3, r30, 0x80
    addi r5, r4, lbl_12_rodata_77C@l
    addi r4, r1, 0xa0
    lfs f1, 0x0(r5)
    li r5, 0x898
    bl fn_800315D8
    li r3, 0x0
    bl fn_80123AE4
    clrlwi. r0, r3, 31
    beq L_0000FF84
    lis r3, lbl_12_rodata_758@ha
    lfs f0, lbl_12_rodata_758@l(r3)
    stfs f0, 0x11c(r30)
    L_0000FF84:
    lis r3, lbl_12_rodata_758@ha
    lfs f2, 0x11c(r30)
    lfs f1, lbl_12_rodata_758@l(r3)
    fcmpo cr0, f2, f1
    ble L_00010080
    lis r4, lbl_80385B08@ha
    addi r3, r31, 0x90
    addi r5, r4, lbl_80385B08@l
    lfs f0, 0x0(r5)
    lis r4, lbl_12_rodata_778@ha
    addi r7, r4, lbl_12_rodata_778@l
    lis r5, lbl_12_rodata_780@ha
    fsubs f1, f2, f0
    addi r6, r5, lbl_12_rodata_780@l
    mr r4, r3
    mr r5, r3
    lfs f2, 0x0(r7)
    addi r4, r4, 0x10
    stfs f1, 0x11c(r30)
    addi r5, r5, 0x20
    lfs f0, 0x0(r6)
    lfs f1, 0x11c(r30)
    fsubs f1, f2, f1
    fmuls f1, f1, f0
    bl fn_8015EF74
    lis r3, lbl_12_rodata_784@ha
    addi r5, r31, 0x90
    lfs f4, lbl_12_rodata_784@l(r3)
    addi r3, r1, 0x2c
    lfs f0, 0x90(r31)
    addi r4, r1, 0x10
    lfs f2, 0x4(r5)
    fmuls f3, f4, f0
    lfs f1, 0x8(r5)
    lfs f0, 0xc(r5)
    fmuls f2, f4, f2
    fmuls f1, f4, f1
    li r5, 0xff
    fmuls f0, f4, f0
    fctiwz f3, f3
    fctiwz f2, f2
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f3, 0x188(r1)
    stfd f2, 0x180(r1)
    lwz r8, 0x18c(r1)
    stfd f1, 0x178(r1)
    lwz r7, 0x184(r1)
    stfd f0, 0x170(r1)
    lwz r6, 0x17c(r1)
    lwz r0, 0x174(r1)
    stb r8, 0x18(r1)
    stb r7, 0x19(r1)
    stb r6, 0x1a(r1)
    stb r0, 0x1b(r1)
    lwz r0, 0x18(r1)
    stw r0, 0x10(r1)
    lwz r6, 0x20c(r30)
    lwz r0, 0x210(r30)
    stw r6, 0x2c(r1)
    stw r0, 0x30(r1)
    bl fn_800D1834
    b L_000102A8
    L_00010080:
    stfs f1, 0x11c(r30)
    li r0, 0x5
    stb r0, 0x200(r30)
    lwz r3, 0x204(r30)
    bl fn_80091020
    li r0, -0x1
    li r4, 0x0
    stw r0, 0x204(r30)
    lbz r0, 0x203(r30)
    extsb r3, r0
    bl fn_801148EC
    b L_000102A8
    lis r4, lbl_80385B08@ha
    lis r3, lbl_12_rodata_758@ha
    lfs f3, 0x1fc(r30)
    lfs f2, lbl_80385B08@l(r4)
    lfs f1, 0x180(r30)
    lfs f0, lbl_12_rodata_758@l(r3)
    fnmsubs f1, f3, f2, f1
    stfs f1, 0x180(r30)
    lfs f1, 0x180(r30)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_000100E4
    stfs f0, 0x180(r30)
    L_000100E4:
    lha r3, 0x1dc(r30)
    lis r0, 0x4330
    lis r4, lbl_12_rodata_790@ha
    lis r6, lbl_12_rodata_788@ha
    xoris r3, r3, 0x8000
    lis r5, lbl_80385B08@ha
    stw r3, 0x18c(r1)
    lis r3, lbl_12_rodata_78C@ha
    lfd f3, lbl_12_rodata_790@l(r4)
    stw r0, 0x188(r1)
    lfs f4, lbl_12_rodata_788@l(r6)
    lfd f0, 0x188(r1)
    lfsu f1, lbl_80385B08@l(r5)
    fsubs f0, f0, f3
    stw r0, 0x178(r1)
    lfs f2, lbl_12_rodata_78C@l(r3)
    fnmsubs f0, f4, f1, f0
    fctiwz f0, f0
    stfd f0, 0x180(r1)
    lwz r0, 0x184(r1)
    sth r0, 0x1dc(r30)
    lha r0, 0x1e0(r30)
    lfs f1, 0x0(r5)
    xoris r0, r0, 0x8000
    stw r0, 0x17c(r1)
    lfd f0, 0x178(r1)
    fsubs f0, f0, f3
    fmadds f0, f2, f1, f0
    fctiwz f0, f0
    stfd f0, 0x170(r1)
    lwz r0, 0x174(r1)
    sth r0, 0x1e0(r30)
    L_00010164:
    lhz r0, 0x100(r30)
    rlwinm. r0, r0, 0, 17, 17
    bne L_0001029C
    lbz r0, 0x200(r30)
    cmplwi r0, 0x1
    beq L_000101AC
    lis r3, lbl_80385B08@ha
    lfs f2, 0x1fc(r30)
    lfs f0, 0x180(r30)
    lfs f1, lbl_80385B08@l(r3)
    fmadds f0, f2, f1, f0
    stfs f0, 0x180(r30)
    lfs f0, 0x180(r30)
    lfs f1, 0x1fc(r30)
    fcmpo cr0, f0, f1
    ble L_000101E0
    stfs f1, 0x180(r30)
    b L_000101E0
    L_000101AC:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_12_rodata_758@ha
    lfs f3, 0x1fc(r30)
    lfs f2, lbl_80385B08@l(r4)
    lfs f1, 0x180(r30)
    lfs f0, lbl_12_rodata_758@l(r3)
    fnmsubs f1, f3, f2, f1
    stfs f1, 0x180(r30)
    lfs f1, 0x180(r30)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_000101E0
    stfs f0, 0x180(r30)
    L_000101E0:
    lis r3, lbl_12_rodata_758@ha
    lfs f1, 0x180(r30)
    lfs f0, lbl_12_rodata_758@l(r3)
    fcmpo cr0, f1, f0
    ble L_00010240
    lis r4, lbl_80385B08@ha
    addi r3, r1, 0x90
    addi r5, r4, lbl_80385B08@l
    addi r4, r30, 0x110
    lfs f0, 0x0(r5)
    fmuls f1, f1, f0
    bl fn_8015E8DC
    lfs f1, 0x80(r30)
    lfs f0, 0x90(r1)
    fadds f0, f1, f0
    stfs f0, 0x80(r30)
    lfs f1, 0x84(r30)
    lfs f0, 0x94(r1)
    fadds f0, f1, f0
    stfs f0, 0x84(r30)
    lfs f1, 0x88(r30)
    lfs f0, 0x98(r1)
    fadds f0, f1, f0
    stfs f0, 0x88(r30)
    L_00010240:
    lbz r0, 0x200(r30)
    cmplwi r0, 0x5
    bge L_0001029C
    bl fn_8011497C
    cmplwi r3, 0x0
    beq L_0001029C
    lis r5, lbl_80385B08@ha
    mr r4, r3
    lfs f1, lbl_80385B08@l(r5)
    addi r3, r1, 0x90
    bl fn_8015E8DC
    lfs f1, 0x80(r30)
    lfs f0, 0x90(r1)
    fadds f0, f1, f0
    stfs f0, 0x80(r30)
    lfs f1, 0x84(r30)
    lfs f0, 0x94(r1)
    fadds f0, f1, f0
    stfs f0, 0x84(r30)
    lfs f1, 0x88(r30)
    lfs f0, 0x98(r1)
    fadds f0, f1, f0
    stfs f0, 0x88(r30)
    L_0001029C:
    addi r3, r30, 0x90
    addi r4, r30, 0x110
    bl fn_80123F20
    L_000102A8:
    mr r7, r30
    addi r3, r30, 0x80
    addi r4, r30, 0x1a0
    addi r5, r30, 0x1b8
    addi r6, r30, 0x190
    li r8, 0x6
    li r9, 0x0
    bl fn_8008C92C
    lhz r0, 0x100(r30)
    rlwinm. r0, r0, 0, 17, 17
    beq L_000103B8
    lwz r3, 0x204(r30)
    cmpwi r3, 0x0
    blt L_000102F4
    lis r4, lbl_12_rodata_758@ha
    lfs f1, lbl_12_rodata_758@l(r4)
    bl fn_80091020
    li r0, -0x1
    stw r0, 0x204(r30)
    L_000102F4:
    lwz r3, 0x20c(r30)
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_00010318
    lwz r3, 0x0(r3)
    lwz r0, 0x210(r30)
    cmplw r3, r0
    bne L_00010318
    li r4, 0x1
    L_00010318:
    clrlwi. r0, r4, 24
    beq L_00010338
    lis r4, lbl_12_rodata_75C@ha
    addi r3, r30, 0x20c
    addi r5, r4, lbl_12_rodata_75C@l
    li r4, 0x1
    lfs f1, 0x0(r5)
    bl fn_800D31D8
    L_00010338:
    lhz r0, 0x100(r30)
    rlwinm. r0, r0, 0, 18, 18
    beq L_000103A8
    lis r4, lbl_12_rodata_74C@ha
    lis r3, lbl_12_rodata_758@ha
    addi r5, r4, lbl_12_rodata_74C@l
    lfs f2, lbl_12_rodata_758@l(r3)
    lfs f1, 0x0(r5)
    addi r4, r30, 0x80
    li r3, 0x38
    li r5, 0x0
    li r6, 0x0
    bl fn_8009145C
    lis r4, lbl_12_rodata_74C@ha
    addi r3, r1, 0x24
    lfs f1, lbl_12_rodata_74C@l(r4)
    addi r7, r30, 0x80
    li r4, 0x0
    li r5, 0x0
    li r6, 0x22f
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lhz r0, 0x100(r30)
    rlwinm r0, r0, 0, 19, 17
    sth r0, 0x100(r30)
    b L_000103B8
    L_000103A8:
    lis r3, lbl_802B2900@ha
    mr r4, r30
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    L_000103B8:
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lfd f31, -0x10(r10)
    psq_l f30, -0x18(r10), 0, 0
    lfd f30, -0x20(r10)
    psq_l f29, -0x28(r10), 0, 0
    lfd f29, -0x30(r10)
    psq_l f28, -0x38(r10), 0, 0
    lfd f28, -0x40(r10)
    lmw r22, -0x68(r10)
    lwz r0, 0x4(r10)
    mtlr r0
    mr r1, r10
    blr
}
