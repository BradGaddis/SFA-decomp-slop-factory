#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 jumptable_12_data_3B8[];
extern u8 lbl_12_rodata_658[];
extern u8 lbl_12_rodata_664[];
extern u8 lbl_12_rodata_66C[];
extern u8 lbl_12_rodata_678[];
extern u8 lbl_12_rodata_67C[];
extern u8 lbl_12_rodata_680[];
extern u8 lbl_12_rodata_684[];
extern u8 lbl_12_rodata_688[];
extern u8 lbl_12_rodata_68C[];
extern u8 lbl_12_rodata_690[];
extern u8 lbl_12_rodata_694[];
extern u8 lbl_12_rodata_698[];
extern u8 lbl_12_rodata_69C[];
extern u8 lbl_12_rodata_6A0[];
extern u8 lbl_12_rodata_6A4[];
extern u8 lbl_12_rodata_6A8[];
extern u8 lbl_80223CE8[];
extern u8 lbl_802A2D20[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385B08[];
extern void fn_8001DA20(void);
extern void fn_80024194(void);
extern void fn_800315D8(void);
extern void fn_8003CFD0(void);
extern void fn_8008C92C(void);
extern void fn_80091020(void);
extern void fn_800911D4(void);
extern void fn_800D27A8(void);
extern void fn_800D2EF8(void);
extern void fn_800D31D8(void);
extern void fn_800D335C(void);
extern void fn_80106FBC(void);
extern void fn_80110358(void);
extern void fn_80121A08(void);
extern void fn_80121C0C(void);
extern void fn_8012270C(void);
extern void fn_80122B14(void);
extern void fn_80123D9C(void);
extern void fn_80123F20(void);
extern void fn_80124060(void);
extern void fn_801243BC(void);
extern void fn_8015E874(void);
extern void fn_8015E904(void);
extern void fn_8015ECBC(void);
extern void fn_8015ECE4(void);

asm void fn_12_C5E0(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x180
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stfd f30, -0x20(r12)
    psq_st f30, -0x18(r12), 0, 0
    stfd f29, -0x30(r12)
    psq_st f29, -0x28(r12), 0, 0
    stw r31, -0x34(r12)
    mr r31, r3
    lhz r3, 0x100(r3)
    rlwinm. r0, r3, 0, 17, 17
    beq L_0000C634
    lhz r0, 0x6(r31)
    rlwinm r0, r0, 0, 31, 29
    sth r0, 0x6(r31)
    b L_0000C660
    L_0000C634:
    rlwinm. r0, r3, 0, 23, 23
    beq L_0000C654
    rlwinm. r0, r3, 0, 19, 19
    beq L_0000C654
    lhz r0, 0x6(r31)
    ori r0, r0, 0x2
    sth r0, 0x6(r31)
    b L_0000C660
    L_0000C654:
    lhz r0, 0x6(r31)
    rlwinm r0, r0, 0, 31, 29
    sth r0, 0x6(r31)
    L_0000C660:
    addi r3, r1, 0xa0
    bl fn_80106FBC
    lhz r0, 0x100(r31)
    rlwinm. r0, r0, 0, 23, 23
    bne L_0000C694
    lbz r0, 0x1f8(r31)
    cmplwi r0, 0x7
    bne L_0000C694
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    b L_0000D428
    L_0000C694:
    lbz r0, 0x204(r31)
    extsb. r0, r0
    beq L_0000C6AC
    lwz r0, 0x200(r31)
    mulli r0, r0, -0x1
    stw r0, 0x200(r31)
    L_0000C6AC:
    lwz r3, 0x200(r31)
    lis r0, 0x4330
    lis r4, lbl_12_rodata_6A8@ha
    lis r6, lbl_12_rodata_680@ha
    xoris r3, r3, 0x8000
    stw r0, 0x120(r1)
    lfd f1, lbl_12_rodata_6A8@l(r4)
    lis r5, lbl_80385B08@ha
    stw r3, 0x124(r1)
    lfs f2, lbl_12_rodata_680@l(r6)
    lfd f0, 0x120(r1)
    fsubs f0, f0, f1
    lfs f1, lbl_80385B08@l(r5)
    fmadds f0, f2, f1, f0
    fctiwz f0, f0
    stfd f0, 0x128(r1)
    lwz r0, 0x12c(r1)
    stw r0, 0x200(r31)
    lbz r3, 0x206(r31)
    bl fn_80110358
    cmplwi r3, 0x0
    beq L_0000C73C
    lbz r0, 0x207(r31)
    extsb. r0, r0
    bne L_0000C72C
    lbz r5, 0x206(r31)
    lis r4, lbl_12_rodata_664@ha
    lfs f0, lbl_12_rodata_664@l(r4)
    li r0, 0x6
    stb r5, 0x207(r31)
    stfs f0, 0x11c(r31)
    stb r0, 0x1f8(r31)
    L_0000C72C:
    lfs f31, 0x80(r3)
    lfs f30, 0x84(r3)
    lfs f29, 0x88(r3)
    b L_0000C7A8
    L_0000C73C:
    lbz r0, 0x207(r31)
    extsb. r0, r0
    beq L_0000C75C
    li r3, 0x7
    li r0, -0x1
    stb r3, 0x1f8(r31)
    stb r0, 0x207(r31)
    b L_0000C7A8
    L_0000C75C:
    lbz r4, 0x206(r31)
    lis r3, lbl_802A2D20@ha
    addi r0, r3, lbl_802A2D20@l
    slwi r3, r4, 4
    add r3, r0, r3
    addi r4, r3, 0x2c
    lwz r5, 0x2c(r3)
    cmplwi r5, 0x0
    beq L_0000C794
    lwz r3, 0x0(r5)
    lwz r0, 0x4(r4)
    cmplw r3, r0
    bne L_0000C794
    b L_0000C798
    L_0000C794:
    li r5, 0x0
    L_0000C798:
    cmplwi r5, 0x0
    beq L_0000C7A8
    li r0, 0x7
    stb r0, 0x1f8(r31)
    L_0000C7A8:
    lis r3, lbl_12_rodata_658@ha
    addi r5, r3, lbl_12_rodata_658@l
    lwz r4, 0x0(r5)
    lwz r3, 0x4(r5)
    lwz r0, 0x8(r5)
    stw r4, 0x90(r1)
    stw r3, 0x94(r1)
    stw r0, 0x98(r1)
    lbz r0, 0x1f8(r31)
    cmplwi r0, 0x7
    bgt L_0000C7EC
    lis r3, jumptable_12_data_3B8@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_12_data_3B8@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    L_0000C7EC:
    lis r3, lbl_80385B08@ha
    lfs f2, 0x1f4(r31)
    lfs f0, 0x180(r31)
    lfs f1, lbl_80385B08@l(r3)
    fmadds f0, f2, f1, f0
    stfs f0, 0x180(r31)
    lfs f0, 0x180(r31)
    lfs f1, 0x1f4(r31)
    fcmpo cr0, f0, f1
    ble L_0000C818
    stfs f1, 0x180(r31)
    L_0000C818:
    mr r3, r31
    bl fn_80122B14
    lhz r0, 0x100(r31)
    rlwinm. r0, r0, 0, 20, 20
    beq L_0000D294
    lis r4, lbl_12_rodata_678@ha
    lis r3, lbl_12_rodata_684@ha
    lfs f1, lbl_12_rodata_678@l(r4)
    li r0, 0x1
    lfs f0, lbl_12_rodata_684@l(r3)
    stfs f1, 0x180(r31)
    stfs f0, 0x1f0(r31)
    stb r0, 0x1f8(r31)
    lfs f0, 0xa0(r1)
    stfs f0, 0x15c(r31)
    lfs f0, 0xa4(r1)
    stfs f0, 0x160(r31)
    lfs f0, 0xa8(r1)
    stfs f0, 0x164(r31)
    b L_0000D294
    addi r3, r31, 0xe8
    bl fn_801243BC
    lfs f1, 0xa0(r1)
    lis r3, lbl_12_rodata_688@ha
    lfs f0, 0x15c(r31)
    addi r4, r3, lbl_12_rodata_688@l
    lfs f4, 0xa4(r1)
    lis r5, lbl_80385B08@ha
    fsubs f0, f1, f0
    lfs f1, 0x80(r31)
    lfs f3, 0x160(r31)
    lis r3, lbl_12_rodata_678@ha
    lfs f2, 0xa8(r1)
    fadds f0, f1, f0
    lfs f1, 0x164(r31)
    fsubs f4, f4, f3
    lfs f3, 0x0(r4)
    stfs f0, 0x80(r31)
    fsubs f2, f2, f1
    lfs f0, lbl_12_rodata_678@l(r3)
    lfs f1, 0x84(r31)
    fadds f1, f1, f4
    stfs f1, 0x84(r31)
    lfs f1, 0x88(r31)
    fadds f1, f1, f2
    stfs f1, 0x88(r31)
    lfs f4, 0x180(r31)
    lfsu f2, lbl_80385B08@l(r5)
    lfs f1, 0x110(r31)
    fmuls f6, f4, f2
    lfs f5, 0x114(r31)
    lfs f4, 0x118(r31)
    lfs f2, 0x80(r31)
    fmuls f1, f1, f6
    fmuls f5, f5, f6
    fmuls f4, f4, f6
    fadds f1, f2, f1
    stfs f1, 0x80(r31)
    lfs f1, 0x84(r31)
    fadds f1, f1, f5
    stfs f1, 0x84(r31)
    lfs f1, 0x88(r31)
    fadds f1, f1, f4
    stfs f1, 0x88(r31)
    lfs f1, 0xa0(r1)
    stfs f1, 0x15c(r31)
    lfs f1, 0xa4(r1)
    stfs f1, 0x160(r31)
    lfs f1, 0xa8(r1)
    stfs f1, 0x164(r31)
    lfs f1, 0x1f4(r31)
    lfs f2, 0x0(r5)
    fmuls f3, f3, f1
    lfs f1, 0x180(r31)
    fnmsubs f1, f3, f2, f1
    stfs f1, 0x180(r31)
    lfs f1, 0x180(r31)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_0000D294
    lis r3, lbl_12_rodata_684@ha
    stfs f0, 0x180(r31)
    lfs f0, lbl_12_rodata_684@l(r3)
    li r0, 0x2
    stfs f0, 0x1f0(r31)
    stb r0, 0x1f8(r31)
    b L_0000D294
    lis r4, lbl_12_rodata_68C@ha
    lis r3, lbl_12_rodata_678@ha
    addi r5, r4, lbl_12_rodata_68C@l
    lfs f2, lbl_12_rodata_678@l(r3)
    lfs f1, 0x0(r5)
    addi r4, r31, 0x80
    li r3, 0xb5
    li r5, 0x0
    li r6, 0x0
    bl fn_800911D4
    stw r3, 0x214(r31)
    li r4, 0x0
    lwz r3, 0x208(r31)
    cmplwi r3, 0x0
    beq L_0000C9C4
    lwz r3, 0x0(r3)
    lwz r0, 0x20c(r31)
    cmplw r3, r0
    bne L_0000C9C4
    li r4, 0x1
    L_0000C9C4:
    clrlwi. r0, r4, 24
    bne L_0000CA78
    li r3, 0x0
    stw r3, 0x40(r1)
    b L_0000C9DC
    b L_0000C9E0
    L_0000C9DC:
    li r0, -0x1
    L_0000C9E0:
    lis r3, lbl_12_rodata_684@ha
    stw r0, 0x44(r1)
    lfs f1, lbl_12_rodata_684@l(r3)
    mr r5, r31
    addi r3, r1, 0x38
    addi r4, r1, 0x40
    addi r7, r1, 0x90
    li r6, 0x8a
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lwz r5, 0x40(r1)
    addi r3, r1, 0x30
    lwz r0, 0x44(r1)
    addi r4, r31, 0x40
    stw r5, 0x30(r1)
    stw r0, 0x34(r1)
    bl fn_800D2EF8
    lis r3, lbl_12_rodata_678@ha
    mr r5, r31
    addi r4, r3, lbl_12_rodata_678@l
    addi r3, r1, 0x28
    lfs f1, 0x0(r4)
    addi r4, r31, 0x208
    addi r7, r1, 0x90
    li r6, 0x89
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lwz r5, 0x208(r31)
    addi r3, r1, 0x20
    lwz r0, 0x20c(r31)
    addi r4, r31, 0x40
    stw r5, 0x20(r1)
    stw r0, 0x24(r1)
    bl fn_800D2EF8
    L_0000CA78:
    li r0, 0x3
    stb r0, 0x1f8(r31)
    lwz r3, 0x200(r31)
    lis r0, 0x4330
    lis r4, lbl_12_rodata_6A8@ha
    lis r6, lbl_12_rodata_680@ha
    xoris r3, r3, 0x8000
    lis r5, lbl_80385B08@ha
    stw r3, 0x12c(r1)
    lis r3, lbl_12_rodata_690@ha
    lfd f3, lbl_12_rodata_6A8@l(r4)
    stw r0, 0x128(r1)
    lfs f4, lbl_12_rodata_680@l(r6)
    lfd f0, 0x128(r1)
    lfsu f1, lbl_80385B08@l(r5)
    fsubs f0, f0, f3
    stw r0, 0x130(r1)
    lfs f2, lbl_12_rodata_690@l(r3)
    fmadds f0, f4, f1, f0
    fctiwz f0, f0
    stfd f0, 0x120(r1)
    lwz r0, 0x124(r1)
    stw r0, 0x200(r31)
    lwz r0, 0x1fc(r31)
    lfs f1, 0x0(r5)
    xoris r0, r0, 0x8000
    stw r0, 0x134(r1)
    lfd f0, 0x130(r1)
    fsubs f0, f0, f3
    fnmsubs f0, f2, f1, f0
    fctiwz f0, f0
    stfd f0, 0x138(r1)
    lwz r0, 0x13c(r1)
    stw r0, 0x1fc(r31)
    lwz r0, 0x1fc(r31)
    cmpwi r0, -0x2000
    bge L_0000CB14
    li r0, -0x2000
    stw r0, 0x1fc(r31)
    L_0000CB14:
    addi r3, r31, 0xe8
    bl fn_801243BC
    lfs f1, 0xa0(r1)
    lis r3, lbl_12_rodata_678@ha
    lfs f0, 0x15c(r31)
    lfs f2, 0x80(r31)
    fsubs f0, f1, f0
    lfs f6, 0xa4(r1)
    lfs f5, 0x160(r31)
    lfs f4, 0xa8(r1)
    fadds f1, f2, f0
    lfs f3, 0x164(r31)
    fsubs f2, f6, f5
    lfs f0, lbl_12_rodata_678@l(r3)
    fsubs f3, f4, f3
    stfs f1, 0x80(r31)
    lfs f1, 0x84(r31)
    fadds f1, f1, f2
    stfs f1, 0x84(r31)
    lfs f1, 0x88(r31)
    fadds f1, f1, f3
    stfs f1, 0x88(r31)
    lfs f1, 0xa0(r1)
    stfs f1, 0x15c(r31)
    lfs f1, 0xa4(r1)
    stfs f1, 0x160(r31)
    lfs f1, 0xa8(r1)
    stfs f1, 0x164(r31)
    lfs f1, 0x1f0(r31)
    fcmpo cr0, f1, f0
    ble L_0000CC88
    addi r4, r1, 0x80
    li r3, 0x0
    bl fn_8001DA20
    lfs f1, 0x80(r1)
    addi r3, r1, 0x80
    lfs f0, 0x80(r31)
    mr r4, r3
    lfs f2, 0x84(r1)
    fsubs f0, f1, f0
    lfs f1, 0x88(r1)
    stfs f0, 0x80(r1)
    lfs f0, 0x84(r31)
    fsubs f0, f2, f0
    stfs f0, 0x84(r1)
    lfs f0, 0x88(r31)
    fsubs f0, f1, f0
    stfs f0, 0x88(r1)
    bl fn_8015E904
    lis r4, lbl_12_rodata_694@ha
    addi r3, r31, 0x110
    addi r5, r4, lbl_12_rodata_694@l
    addi r4, r1, 0x80
    lfs f1, 0x0(r5)
    li r5, 0x44c
    bl fn_800315D8
    addi r3, r31, 0x110
    mr r4, r3
    bl fn_8015E904
    addi r3, r31, 0x90
    addi r4, r31, 0x110
    bl fn_80123F20
    lwz r3, 0x208(r31)
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_0000CC30
    lwz r3, 0x0(r3)
    lwz r0, 0x20c(r31)
    cmplw r3, r0
    bne L_0000CC30
    li r4, 0x1
    L_0000CC30:
    clrlwi. r0, r4, 24
    beq L_0000CC70
    lis r4, lbl_12_rodata_698@ha
    lis r3, lbl_80385B08@ha
    lfs f1, lbl_80385B08@l(r3)
    addi r3, r1, 0x18
    lfs f0, 0x210(r31)
    lfs f2, lbl_12_rodata_698@l(r4)
    fmadds f0, f2, f1, f0
    stfs f0, 0x210(r31)
    lwz r4, 0x208(r31)
    lwz r0, 0x20c(r31)
    stw r4, 0x18(r1)
    stw r0, 0x1c(r1)
    lfs f1, 0x210(r31)
    bl fn_800D27A8
    L_0000CC70:
    lis r3, lbl_80385B08@ha
    lfs f1, 0x1f0(r31)
    lfs f0, lbl_80385B08@l(r3)
    fsubs f0, f1, f0
    stfs f0, 0x1f0(r31)
    b L_0000D294
    L_0000CC88:
    lis r3, lbl_12_rodata_67C@ha
    li r0, 0x4
    lfs f0, lbl_12_rodata_67C@l(r3)
    stfs f0, 0x1f0(r31)
    stb r0, 0x1f8(r31)
    b L_0000D294
    addi r3, r31, 0xe8
    bl fn_801243BC
    lfs f1, 0xa0(r1)
    addi r3, r31, 0x90
    lfs f0, 0x15c(r31)
    addi r4, r31, 0x110
    lfs f2, 0x80(r31)
    fsubs f0, f1, f0
    lfs f5, 0xa4(r1)
    lfs f4, 0x160(r31)
    lfs f3, 0xa8(r1)
    lfs f1, 0x164(r31)
    fadds f0, f2, f0
    fsubs f2, f5, f4
    fsubs f1, f3, f1
    stfs f0, 0x80(r31)
    lfs f0, 0x84(r31)
    fadds f0, f0, f2
    stfs f0, 0x84(r31)
    lfs f0, 0x88(r31)
    fadds f0, f0, f1
    stfs f0, 0x88(r31)
    lfs f0, 0xa0(r1)
    stfs f0, 0x15c(r31)
    lfs f0, 0xa4(r1)
    stfs f0, 0x160(r31)
    lfs f0, 0xa8(r1)
    stfs f0, 0x164(r31)
    bl fn_80123F20
    lis r3, lbl_12_rodata_678@ha
    lfs f2, 0x1f0(r31)
    lfs f1, lbl_12_rodata_678@l(r3)
    fcmpo cr0, f2, f1
    bge L_0000CDB4
    lwz r3, 0x214(r31)
    bl fn_80091020
    li r0, -0x1
    li r4, 0x0
    stw r0, 0x214(r31)
    lwz r3, 0x208(r31)
    cmplwi r3, 0x0
    beq L_0000CD5C
    lwz r3, 0x0(r3)
    lwz r0, 0x20c(r31)
    cmplw r3, r0
    bne L_0000CD5C
    li r4, 0x1
    L_0000CD5C:
    clrlwi. r0, r4, 24
    beq L_0000CD7C
    lis r4, lbl_12_rodata_67C@ha
    addi r3, r31, 0x208
    addi r5, r4, lbl_12_rodata_67C@l
    li r4, 0x1
    lfs f1, 0x0(r5)
    bl fn_800D31D8
    L_0000CD7C:
    lfs f2, 0x90(r1)
    mr r3, r31
    lfs f1, 0x94(r1)
    addi r4, r1, 0x70
    lfs f0, 0x98(r1)
    stfs f2, 0x70(r1)
    stfs f1, 0x74(r1)
    stfs f0, 0x78(r1)
    bl fn_8012270C
    lis r3, lbl_12_rodata_678@ha
    lfs f0, lbl_12_rodata_678@l(r3)
    stfs f0, 0x11c(r31)
    stfs f0, 0x1f0(r31)
    b L_0000D294
    L_0000CDB4:
    lis r3, lbl_12_rodata_688@ha
    lfs f0, lbl_12_rodata_688@l(r3)
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne L_0000CDE0
    lis r3, lbl_12_rodata_684@ha
    li r0, 0x2
    lfs f0, lbl_12_rodata_684@l(r3)
    stfs f0, 0x1f0(r31)
    stb r0, 0x1f8(r31)
    b L_0000D294
    L_0000CDE0:
    lis r3, lbl_80385B08@ha
    lis r0, 0x4330
    addi r5, r3, lbl_80385B08@l
    lis r4, lbl_12_rodata_69C@ha
    lfs f0, 0x0(r5)
    lis r3, lbl_12_rodata_6A8@ha
    stw r0, 0x138(r1)
    fadds f0, f2, f0
    lfd f1, lbl_12_rodata_6A8@l(r3)
    lfs f3, lbl_12_rodata_69C@l(r4)
    stfs f0, 0x1f0(r31)
    lwz r0, 0x1fc(r31)
    lfs f2, 0x0(r5)
    xoris r0, r0, 0x8000
    stw r0, 0x13c(r1)
    lfd f0, 0x138(r1)
    fsubs f0, f0, f1
    fmadds f0, f3, f2, f0
    fctiwz f0, f0
    stfd f0, 0x130(r1)
    lwz r0, 0x134(r1)
    stw r0, 0x1fc(r31)
    lwz r0, 0x1fc(r31)
    cmpwi r0, 0x0
    ble L_0000D294
    li r0, 0x0
    stw r0, 0x1fc(r31)
    b L_0000D294
    addi r3, r31, 0xe8
    bl fn_801243BC
    lfs f1, 0x180(r31)
    lfs f2, 0x1f4(r31)
    fcmpo cr0, f1, f2
    bge L_0000CE78
    lis r3, lbl_80385B08@ha
    lfs f0, lbl_80385B08@l(r3)
    fmadds f0, f2, f0, f1
    stfs f0, 0x180(r31)
    L_0000CE78:
    lis r3, lbl_80385B08@ha
    lfs f0, 0x180(r31)
    lfs f2, lbl_80385B08@l(r3)
    addi r3, r31, 0x90
    lfs f1, 0x110(r31)
    addi r4, r31, 0x110
    fmuls f2, f0, f2
    fmuls f1, f1, f2
    stfs f1, 0x80(r1)
    lfs f0, 0x114(r31)
    fmuls f0, f0, f2
    stfs f0, 0x84(r1)
    lfs f0, 0x118(r31)
    fmuls f0, f0, f2
    stfs f0, 0x88(r1)
    lfs f0, 0x80(r31)
    fadds f0, f0, f1
    stfs f0, 0x80(r31)
    lfs f1, 0x84(r31)
    lfs f0, 0x84(r1)
    fadds f0, f1, f0
    stfs f0, 0x84(r31)
    lfs f1, 0x88(r31)
    lfs f0, 0x88(r1)
    fadds f0, f1, f0
    stfs f0, 0x88(r31)
    bl fn_80123F20
    lha r3, 0x1e0(r31)
    lis r5, lbl_12_rodata_6A4@ha
    addi r6, r5, lbl_12_rodata_6A4@l
    lis r4, lbl_80385B08@ha
    addi r5, r4, lbl_80385B08@l
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    lfs f0, 0x0(r5)
    lfs f1, 0x0(r6)
    lis r4, lbl_12_rodata_6A8@ha
    stw r3, 0x13c(r1)
    lis r5, lbl_12_rodata_6A0@ha
    fmuls f3, f1, f0
    lfs f2, 0x180(r31)
    stw r0, 0x138(r1)
    lfd f1, lbl_12_rodata_6A8@l(r4)
    lfd f0, 0x138(r1)
    fmuls f2, f3, f2
    lfs f3, lbl_12_rodata_6A0@l(r5)
    fsubs f0, f0, f1
    fmadds f0, f3, f2, f0
    fctiwz f0, f0
    stfd f0, 0x130(r1)
    lwz r0, 0x134(r1)
    sth r0, 0x1e0(r31)
    b L_0000D294
    addi r3, r31, 0xe8
    bl fn_801243BC
    lhz r0, 0x100(r31)
    rlwinm. r0, r0, 0, 17, 17
    bne L_0000D294
    lwz r3, 0x1fc(r31)
    lis r0, 0x4330
    lis r4, lbl_12_rodata_6A8@ha
    lis r6, lbl_12_rodata_69C@ha
    xoris r3, r3, 0x8000
    stw r0, 0x138(r1)
    lfd f1, lbl_12_rodata_6A8@l(r4)
    lis r5, lbl_80385B08@ha
    stw r3, 0x13c(r1)
    lfs f2, lbl_12_rodata_69C@l(r6)
    lfd f0, 0x138(r1)
    fsubs f0, f0, f1
    lfs f1, lbl_80385B08@l(r5)
    fmadds f0, f2, f1, f0
    fctiwz f0, f0
    stfd f0, 0x130(r1)
    lwz r0, 0x134(r1)
    stw r0, 0x1fc(r31)
    lwz r0, 0x1fc(r31)
    cmpwi r0, 0x0
    ble L_0000CFBC
    li r0, 0x0
    stw r0, 0x1fc(r31)
    L_0000CFBC:
    stfs f31, 0x60(r1)
    lis r3, lbl_12_rodata_678@ha
    lfs f0, lbl_12_rodata_678@l(r3)
    stfs f30, 0x64(r1)
    stfs f29, 0x68(r1)
    lfs f1, 0x11c(r31)
    fcmpo cr0, f1, f0
    ble L_0000D288
    lis r4, lbl_80385B08@ha
    addi r3, r1, 0x60
    lfs f0, lbl_80385B08@l(r4)
    fsubs f0, f1, f0
    stfs f0, 0x11c(r31)
    lfs f1, 0x60(r1)
    lfs f0, 0x80(r31)
    lfs f2, 0x64(r1)
    fsubs f0, f1, f0
    lfs f1, 0x68(r1)
    stfs f0, 0x60(r1)
    lfs f0, 0x84(r31)
    fsubs f0, f2, f0
    stfs f0, 0x64(r1)
    lfs f0, 0x88(r31)
    fsubs f0, f1, f0
    stfs f0, 0x68(r1)
    bl fn_8015ECE4
    fmr f31, f1
    addi r3, r1, 0x60
    mr r4, r3
    bl fn_8015E904
    lis r3, lbl_80223CE8@ha
    addi r3, r3, lbl_80223CE8@l
    lfs f0, 0xcf8(r3)
    fcmpo cr0, f31, f0
    ble L_0000D0F4
    addi r3, r31, 0x110
    addi r4, r1, 0x60
    bl fn_8015ECBC
    lis r3, lbl_12_rodata_66C@ha
    lfs f0, lbl_12_rodata_66C@l(r3)
    fcmpo cr0, f1, f0
    bge L_0000D0D0
    lis r4, lbl_12_rodata_694@ha
    addi r3, r31, 0x110
    addi r5, r4, lbl_12_rodata_694@l
    addi r4, r1, 0x60
    lfs f1, 0x0(r5)
    li r5, 0x44c
    bl fn_800315D8
    addi r3, r31, 0x110
    mr r4, r3
    bl fn_8015E904
    lis r4, lbl_12_rodata_688@ha
    lis r3, lbl_80385B08@ha
    lfs f0, 0x1f4(r31)
    lfs f2, lbl_12_rodata_688@l(r4)
    lfsu f1, lbl_80385B08@l(r3)
    fmuls f2, f2, f0
    lfs f0, 0x180(r31)
    fnmsubs f0, f2, f1, f0
    stfs f0, 0x180(r31)
    lfs f1, 0x1f4(r31)
    lfs f0, 0x0(r3)
    lfs f2, 0x180(r31)
    fmuls f0, f1, f0
    fcmpo cr0, f2, f0
    bge L_0000D134
    stfs f0, 0x180(r31)
    b L_0000D134
    L_0000D0D0:
    lfs f1, 0x180(r31)
    lfs f2, 0x1f4(r31)
    fcmpo cr0, f1, f2
    bge L_0000D134
    lis r3, lbl_80385B08@ha
    lfs f0, lbl_80385B08@l(r3)
    fmadds f0, f2, f0, f1
    stfs f0, 0x180(r31)
    b L_0000D134
    L_0000D0F4:
    lis r4, lbl_12_rodata_688@ha
    lis r3, lbl_80385B08@ha
    lfs f0, 0x1f4(r31)
    lfs f2, lbl_12_rodata_688@l(r4)
    lfsu f1, lbl_80385B08@l(r3)
    fmuls f2, f2, f0
    lfs f0, 0x180(r31)
    fnmsubs f0, f2, f1, f0
    stfs f0, 0x180(r31)
    lfs f1, 0x1f4(r31)
    lfs f0, 0x0(r3)
    lfs f2, 0x180(r31)
    fmuls f0, f1, f0
    fcmpo cr0, f2, f0
    bge L_0000D134
    stfs f0, 0x180(r31)
    L_0000D134:
    lis r3, lbl_80385B08@ha
    lfs f0, 0x180(r31)
    lfs f2, lbl_80385B08@l(r3)
    mr r3, r31
    lfs f1, 0x110(r31)
    addi r4, r1, 0x50
    fmuls f2, f0, f2
    fmuls f1, f1, f2
    stfs f1, 0x60(r1)
    lfs f0, 0x114(r31)
    fmuls f0, f0, f2
    stfs f0, 0x64(r1)
    lfs f0, 0x118(r31)
    fmuls f0, f0, f2
    stfs f0, 0x68(r1)
    lfs f0, 0x80(r31)
    fadds f0, f0, f1
    stfs f0, 0x80(r31)
    lfs f1, 0x84(r31)
    lfs f0, 0x64(r1)
    fadds f0, f1, f0
    stfs f0, 0x84(r31)
    lfs f1, 0x88(r31)
    lfs f0, 0x68(r1)
    fadds f0, f1, f0
    stfs f0, 0x88(r31)
    bl fn_80024194
    addi r3, r1, 0x50
    bl fn_8015ECE4
    lis r3, lbl_12_rodata_678@ha
    lfs f0, lbl_12_rodata_678@l(r3)
    fcmpu cr0, f0, f1
    beq L_0000D1F4
    lis r4, lbl_12_rodata_698@ha
    lfs f2, 0x50(r1)
    lfs f3, lbl_12_rodata_698@l(r4)
    addi r3, r31, 0x80
    lfs f1, 0x54(r1)
    mr r4, r3
    lfs f0, 0x58(r1)
    fmuls f2, f3, f2
    fmuls f1, f3, f1
    addi r5, r1, 0x50
    fmuls f0, f3, f0
    stfs f2, 0x50(r1)
    stfs f1, 0x54(r1)
    stfs f0, 0x58(r1)
    bl fn_8015E874
    L_0000D1F4:
    addi r3, r31, 0x90
    addi r4, r31, 0x110
    bl fn_80123F20
    lha r3, 0x1e0(r31)
    lis r5, lbl_12_rodata_6A4@ha
    addi r6, r5, lbl_12_rodata_6A4@l
    lis r4, lbl_80385B08@ha
    addi r5, r4, lbl_80385B08@l
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    lfs f1, 0x0(r6)
    lfs f0, 0x0(r5)
    lis r4, lbl_12_rodata_6A8@ha
    stw r3, 0x13c(r1)
    lis r5, lbl_12_rodata_6A0@ha
    fmuls f3, f1, f0
    lfs f2, 0x180(r31)
    stw r0, 0x138(r1)
    mr r7, r31
    lfd f1, lbl_12_rodata_6A8@l(r4)
    addi r3, r31, 0x80
    lfd f0, 0x138(r1)
    fmuls f2, f3, f2
    lfs f3, lbl_12_rodata_6A0@l(r5)
    addi r4, r31, 0x1a0
    fsubs f0, f0, f1
    addi r5, r31, 0x1b8
    addi r6, r31, 0x190
    li r8, 0x6
    li r9, 0x0
    fmadds f0, f3, f2, f0
    fctiwz f0, f0
    stfd f0, 0x130(r1)
    lwz r0, 0x134(r1)
    sth r0, 0x1e0(r31)
    bl fn_8008C92C
    b L_0000D294
    L_0000D288:
    lhz r0, 0x100(r31)
    ori r0, r0, 0x6000
    sth r0, 0x100(r31)
    L_0000D294:
    lbz r0, 0x204(r31)
    extsb. r0, r0
    beq L_0000D2AC
    lwz r0, 0x200(r31)
    mulli r0, r0, -0x1
    stw r0, 0x200(r31)
    L_0000D2AC:
    lbz r0, 0xfe(r31)
    cmpwi r0, 0x1
    bne L_0000D2E0
    lhz r0, 0x100(r31)
    rlwinm. r0, r0, 0, 17, 17
    bne L_0000D2E0
    lis r4, lbl_80223CE8@ha
    mr r3, r31
    addi r5, r4, lbl_80223CE8@l
    addi r4, r31, 0x80
    lfs f1, 0xcf8(r5)
    li r5, 0x3f
    bl fn_80124060
    L_0000D2E0:
    lbz r0, 0x1f8(r31)
    cmplwi r0, 0x3
    beq L_0000D374
    lis r3, lbl_12_rodata_678@ha
    lfs f1, 0x210(r31)
    lfs f0, lbl_12_rodata_678@l(r3)
    fcmpo cr0, f1, f0
    ble L_0000D374
    lwz r3, 0x208(r31)
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_0000D324
    lwz r3, 0x0(r3)
    lwz r0, 0x20c(r31)
    cmplw r3, r0
    bne L_0000D324
    li r4, 0x1
    L_0000D324:
    clrlwi. r0, r4, 24
    bne L_0000D374
    lis r4, lbl_12_rodata_684@ha
    lis r3, lbl_12_rodata_678@ha
    lfs f2, 0x210(r31)
    lfs f1, lbl_12_rodata_684@l(r4)
    lfs f0, lbl_12_rodata_678@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x210(r31)
    lfs f1, 0x210(r31)
    fcmpo cr0, f1, f0
    bge L_0000D358
    stfs f0, 0x210(r31)
    L_0000D358:
    lwz r4, 0x208(r31)
    addi r3, r1, 0x10
    lwz r0, 0x20c(r31)
    stw r4, 0x10(r1)
    stw r0, 0x14(r1)
    lfs f1, 0x210(r31)
    bl fn_800D27A8
    L_0000D374:
    lhz r3, 0x100(r31)
    rlwinm. r0, r3, 0, 17, 17
    beq L_0000D428
    rlwinm. r0, r3, 0, 18, 18
    beq L_0000D418
    lwz r3, 0x208(r31)
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_0000D3AC
    lwz r3, 0x0(r3)
    lwz r0, 0x20c(r31)
    cmplw r3, r0
    bne L_0000D3AC
    li r4, 0x1
    L_0000D3AC:
    clrlwi. r0, r4, 24
    beq L_0000D3CC
    lis r4, lbl_12_rodata_67C@ha
    addi r3, r31, 0x208
    addi r5, r4, lbl_12_rodata_67C@l
    li r4, 0x1
    lfs f1, 0x0(r5)
    bl fn_800D31D8
    L_0000D3CC:
    lwz r4, 0xa8(r31)
    addi r3, r31, 0x80
    li r5, 0x39
    li r6, 0x230
    bl fn_80123D9C
    addi r3, r31, 0x80
    addi r4, r31, 0x110
    li r5, 0xb
    bl fn_80121C0C
    lhz r0, 0x100(r31)
    rlwinm r0, r0, 0, 19, 17
    sth r0, 0x100(r31)
    lbz r0, 0x204(r31)
    extsb. r0, r0
    beq L_0000D428
    addi r3, r31, 0x80
    li r4, 0x18
    bl fn_80121A08
    b L_0000D428
    L_0000D418:
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    L_0000D428:
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lfd f31, -0x10(r10)
    psq_l f30, -0x18(r10), 0, 0
    lfd f30, -0x20(r10)
    psq_l f29, -0x28(r10), 0, 0
    lfd f29, -0x30(r10)
    lwz r0, 0x4(r10)
    lwz r31, -0x34(r10)
    mtlr r0
    mr r1, r10
    blr
}
