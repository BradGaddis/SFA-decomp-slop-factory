#include "types.h"

extern M2C_UNK lbl_13_bss_190;
extern M2C_UNK lbl_13_data_40;
extern M2C_UNK lbl_13_data_50;
extern M2C_UNK lbl_13_rodata_188;
extern M2C_UNK lbl_13_rodata_18C;
extern M2C_UNK lbl_13_rodata_190;
extern M2C_UNK lbl_13_rodata_198;
extern M2C_UNK lbl_13_rodata_1A0;
extern M2C_UNK lbl_13_rodata_1A4;
extern M2C_UNK lbl_13_rodata_1A8;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_80385AF4;
extern M2C_UNK lbl_80385B08;
extern void fn_80020318(void);
extern void fn_800203E4(void);
extern void fn_80031848(void);
extern void fn_800319F0(void);
extern void fn_8015D1C4(void);
extern void fn_8015D484(void);
extern void fn_8015E8A8(void);
extern void fn_8015EA1C(void);
extern void fn_8015EFD0(void);
extern void fn_8015F068(void);

asm void fn_13_1A60(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0xa0
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stfd f30, -0x20(r12)
    psq_st f30, -0x18(r12), 0, 0
    stw r31, -0x24(r12)
    stw r30, -0x28(r12)
    stw r29, -0x2c(r12)
    lis r4, lbl_13_bss_190@ha
    mr r29, r3
    addi r31, r4, lbl_13_bss_190@l
    lbz r0, 0x2e4(r31)
    extsb. r0, r0
    bne L_00001AC0
    lis r3, lbl_13_rodata_1A0@ha
    li r0, 0x1
    lfs f0, lbl_13_rodata_1A0@l(r3)
    stb r0, 0x2e4(r31)
    stfs f0, 0x2e0(r31)
    L_00001AC0:
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lbz r0, 0x142(r3)
    cmplwi r0, 0x5
    blt L_00002178
    lwz r30, 0x2c0(r31)
    cmplwi r30, 0x0
    beq L_00001AFC
    addi r3, r31, 0x2c0
    lwz r4, 0x0(r30)
    lwz r0, 0x4(r3)
    cmplw r4, r0
    bne L_00001AFC
    mr r0, r30
    b L_00001B00
    L_00001AFC:
    li r0, 0x0
    L_00001B00:
    cmplwi r0, 0x0
    beq L_00002178
    cmplwi r30, 0x0
    beq L_00001B28
    addi r3, r31, 0x2c0
    lwz r4, 0x0(r30)
    lwz r0, 0x4(r3)
    cmplw r4, r0
    bne L_00001B28
    b L_00001B2C
    L_00001B28:
    li r30, 0x0
    L_00001B2C:
    cmplwi r30, 0x0
    beq L_00001C80
    lis r3, lbl_80385B08@ha
    lis r4, lbl_13_rodata_18C@ha
    addi r5, r3, lbl_80385B08@l
    lfs f2, lbl_13_rodata_18C@l(r4)
    lfs f3, 0x0(r5)
    lis r3, lbl_13_rodata_1A4@ha
    lfs f1, 0x2b4(r31)
    lfs f0, lbl_13_rodata_1A4@l(r3)
    fmadds f1, f3, f2, f1
    fcmpo cr0, f1, f0
    stfs f1, 0x2b4(r31)
    ble L_00001B68
    stfs f0, 0x2b4(r31)
    L_00001B68:
    lis r4, lbl_13_data_40@ha
    lfsu f3, lbl_13_data_40@l(r4)
    lis r3, lbl_13_data_50@ha
    lfsu f0, lbl_13_data_50@l(r3)
    lfs f5, 0x4(r4)
    lfs f1, 0x4(r3)
    fsubs f2, f0, f3
    lfs f6, 0x8(r4)
    lfs f0, 0x8(r3)
    fsubs f1, f1, f5
    lfs f4, 0x2b4(r31)
    fsubs f0, f0, f6
    fmadds f2, f4, f2, f3
    fmadds f1, f4, f1, f5
    fmadds f0, f4, f0, f6
    stfs f2, 0x10(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    bl fn_8015D1C4
    addi r3, r30, 0x80
    bl fn_80020318
    lwz r3, 0x94(r30)
    bl fn_8015D484
    addi r3, r1, 0x50
    addi r4, r1, 0x10
    bl fn_8015EA1C
    lwz r5, 0x2b8(r31)
    cmplwi r5, 0x0
    beq L_00001BF4
    addi r3, r31, 0x2b8
    lwz r4, 0x0(r5)
    lwz r0, 0x4(r3)
    cmplw r4, r0
    bne L_00001BF4
    b L_00001BF8
    L_00001BF4:
    li r5, 0x0
    L_00001BF8:
    cmplwi r5, 0x0
    beq L_00001C48
    lfs f1, 0x80(r5)
    lis r3, lbl_13_rodata_18C@ha
    lfs f0, 0x80(r30)
    lfs f2, lbl_13_rodata_18C@l(r3)
    fadds f0, f1, f0
    fmuls f0, f2, f0
    stfs f0, 0x40(r1)
    lfs f1, 0x84(r5)
    lfs f0, 0x84(r30)
    fadds f0, f1, f0
    fmuls f0, f2, f0
    stfs f0, 0x44(r1)
    lfs f1, 0x88(r5)
    lfs f0, 0x88(r30)
    fadds f0, f1, f0
    fmuls f0, f2, f0
    stfs f0, 0x48(r1)
    b L_00001C60
    L_00001C48:
    lfs f0, 0x80(r30)
    stfs f0, 0x40(r1)
    lfs f0, 0x84(r30)
    stfs f0, 0x44(r1)
    lfs f0, 0x88(r30)
    stfs f0, 0x48(r1)
    L_00001C60:
    addi r3, r1, 0x1c
    addi r4, r1, 0x50
    addi r5, r1, 0x40
    bl fn_8015E8A8
    addi r3, r29, 0x50
    addi r4, r29, 0x54
    addi r5, r1, 0x1c
    bl fn_800319F0
    L_00001C80:
    lfs f0, 0x50(r1)
    lis r3, lbl_13_rodata_1A4@ha
    addi r5, r3, lbl_13_rodata_1A4@l
    lis r4, lbl_80385B08@ha
    stfs f0, 0x1c0(r29)
    lis r3, lbl_13_rodata_188@ha
    lfs f1, 0x0(r5)
    lfs f2, 0x54(r1)
    lfs f0, lbl_13_rodata_188@l(r3)
    stfs f2, 0x1c4(r29)
    lfs f2, 0x58(r1)
    stfs f2, 0x1c8(r29)
    lwz r0, 0x50(r29)
    stw r0, 0x1d0(r29)
    lwz r0, 0x54(r29)
    stw r0, 0x1d4(r29)
    lwz r0, 0x58(r29)
    stw r0, 0x1d8(r29)
    stfs f1, 0x12c(r29)
    stfs f1, 0x60(r29)
    lfs f2, 0x20c(r29)
    lfs f1, lbl_80385B08@l(r4)
    fsubs f1, f2, f1
    stfs f1, 0x20c(r29)
    lfs f1, 0x20c(r29)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00001D60
    li r3, 0x7d0
    bl fn_800203E4
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    lis r4, lbl_13_rodata_198@ha
    stw r3, 0x64(r1)
    addi r5, r4, lbl_13_rodata_198@l
    lis r4, lbl_13_rodata_190@ha
    stw r0, 0x60(r1)
    lis r3, lbl_13_rodata_18C@ha
    lfd f2, 0x0(r5)
    addi r5, r4, lbl_13_rodata_190@l
    lfd f0, 0x60(r1)
    addi r4, r3, lbl_13_rodata_18C@l
    lfs f1, 0x0(r5)
    li r3, 0x1fff
    fsubs f2, f0, f2
    lfs f0, 0x0(r4)
    fmadds f0, f1, f2, f0
    stfs f0, 0x20c(r29)
    bl fn_800203E4
    addi r0, r3, 0x2000
    sth r0, 0x208(r29)
    lha r3, 0x208(r29)
    clrlwi. r0, r3, 31
    beq L_00001D60
    neg r0, r3
    sth r0, 0x208(r29)
    L_00001D60:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_13_rodata_188@ha
    lfs f2, 0x210(r29)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_13_rodata_188@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x210(r29)
    lfs f1, 0x210(r29)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00001DFC
    li r3, 0x7d0
    bl fn_800203E4
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    lis r4, lbl_13_rodata_198@ha
    stw r3, 0x64(r1)
    addi r5, r4, lbl_13_rodata_198@l
    lis r4, lbl_13_rodata_190@ha
    stw r0, 0x60(r1)
    lis r3, lbl_13_rodata_18C@ha
    lfd f2, 0x0(r5)
    addi r5, r4, lbl_13_rodata_190@l
    lfd f0, 0x60(r1)
    addi r4, r3, lbl_13_rodata_18C@l
    lfs f1, 0x0(r5)
    li r3, 0x1fff
    fsubs f2, f0, f2
    lfs f0, 0x0(r4)
    fmadds f0, f1, f2, f0
    stfs f0, 0x210(r29)
    bl fn_800203E4
    addi r0, r3, 0x800
    sth r0, 0x20a(r29)
    lha r3, 0x20a(r29)
    clrlwi. r0, r3, 31
    beq L_00001DFC
    neg r0, r3
    sth r0, 0x20a(r29)
    L_00001DFC:
    lha r3, 0x204(r29)
    li r5, 0x96
    lha r4, 0x208(r29)
    li r6, 0x0
    bl fn_80031848
    sth r3, 0x204(r29)
    li r5, 0x96
    li r6, 0x0
    lha r3, 0x206(r29)
    lha r4, 0x20a(r29)
    bl fn_80031848
    sth r3, 0x206(r29)
    lis r3, lbl_80385AF4@ha
    addi r5, r3, lbl_80385AF4@l
    lis r4, lbl_80385B08@ha
    lha r6, 0x204(r29)
    lis r3, lbl_13_rodata_188@ha
    lwz r0, 0x0(r5)
    lha r7, 0x200(r29)
    divw r0, r6, r0
    lfs f0, lbl_13_rodata_188@l(r3)
    add r0, r7, r0
    sth r0, 0x200(r29)
    lwz r0, 0x0(r5)
    lha r3, 0x206(r29)
    lha r5, 0x202(r29)
    divw r0, r3, r0
    add r0, r5, r0
    sth r0, 0x202(r29)
    lfs f2, 0x220(r29)
    lfs f1, lbl_80385B08@l(r4)
    fsubs f1, f2, f1
    stfs f1, 0x220(r29)
    lfs f1, 0x220(r29)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00001F00
    li r3, 0x7d0
    bl fn_800203E4
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    lis r4, lbl_13_rodata_198@ha
    stw r3, 0x64(r1)
    addi r5, r4, lbl_13_rodata_198@l
    lis r4, lbl_13_rodata_190@ha
    stw r0, 0x60(r1)
    lis r3, lbl_13_rodata_18C@ha
    lfd f2, 0x0(r5)
    addi r5, r4, lbl_13_rodata_190@l
    lfd f0, 0x60(r1)
    addi r4, r3, lbl_13_rodata_18C@l
    lfs f1, 0x0(r5)
    li r3, 0x1fff
    fsubs f2, f0, f2
    lfs f0, 0x0(r4)
    fmadds f0, f1, f2, f0
    stfs f0, 0x220(r29)
    bl fn_800203E4
    addi r0, r3, 0x2000
    sth r0, 0x21c(r29)
    lha r3, 0x21c(r29)
    clrlwi. r0, r3, 31
    beq L_00001F00
    neg r0, r3
    sth r0, 0x21c(r29)
    L_00001F00:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_13_rodata_188@ha
    lfs f2, 0x224(r29)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_13_rodata_188@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x224(r29)
    lfs f1, 0x224(r29)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00001F9C
    li r3, 0x7d0
    bl fn_800203E4
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    lis r4, lbl_13_rodata_198@ha
    stw r3, 0x64(r1)
    addi r5, r4, lbl_13_rodata_198@l
    lis r4, lbl_13_rodata_190@ha
    stw r0, 0x60(r1)
    lis r3, lbl_13_rodata_18C@ha
    lfd f2, 0x0(r5)
    addi r5, r4, lbl_13_rodata_190@l
    lfd f0, 0x60(r1)
    addi r4, r3, lbl_13_rodata_18C@l
    lfs f1, 0x0(r5)
    li r3, 0x1fff
    fsubs f2, f0, f2
    lfs f0, 0x0(r4)
    fmadds f0, f1, f2, f0
    stfs f0, 0x224(r29)
    bl fn_800203E4
    addi r0, r3, 0x800
    sth r0, 0x21e(r29)
    lha r3, 0x21e(r29)
    clrlwi. r0, r3, 31
    beq L_00001F9C
    neg r0, r3
    sth r0, 0x21e(r29)
    L_00001F9C:
    lha r3, 0x218(r29)
    li r5, 0x1ae
    lha r4, 0x21c(r29)
    li r6, 0x0
    bl fn_80031848
    sth r3, 0x218(r29)
    li r5, 0x1ae
    li r6, 0x0
    lha r3, 0x21a(r29)
    lha r4, 0x21e(r29)
    bl fn_80031848
    sth r3, 0x21a(r29)
    lis r3, lbl_80385AF4@ha
    addi r4, r3, lbl_80385AF4@l
    lha r3, 0x218(r29)
    lwz r0, 0x0(r4)
    lha r5, 0x214(r29)
    divw r0, r3, r0
    add r0, r5, r0
    sth r0, 0x214(r29)
    lwz r0, 0x0(r4)
    lha r3, 0x21a(r29)
    lha r4, 0x216(r29)
    divw r0, r3, r0
    add r0, r4, r0
    sth r0, 0x216(r29)
    lha r3, 0x200(r29)
    bl fn_8015EFD0
    fmr f31, f1
    lha r3, 0x202(r29)
    bl fn_8015EFD0
    lis r4, lbl_13_rodata_1A8@ha
    lha r3, 0x200(r29)
    lfs f0, lbl_13_rodata_1A8@l(r4)
    fmuls f0, f0, f1
    fmuls f30, f0, f31
    bl fn_8015EFD0
    fmr f31, f1
    lha r3, 0x202(r29)
    bl fn_8015F068
    lis r4, lbl_13_rodata_1A8@ha
    lha r3, 0x200(r29)
    lfs f0, lbl_13_rodata_1A8@l(r4)
    fmuls f0, f0, f1
    fmuls f31, f0, f31
    bl fn_8015F068
    lfs f0, 0x1c0(r29)
    lis r3, lbl_13_rodata_1A8@ha
    lfs f2, lbl_13_rodata_1A8@l(r3)
    fadds f0, f0, f30
    fmuls f1, f2, f1
    stfs f0, 0x1c0(r29)
    lfs f0, 0x1c4(r29)
    fadds f0, f0, f1
    stfs f0, 0x1c4(r29)
    lfs f0, 0x1c8(r29)
    fadds f0, f0, f31
    stfs f0, 0x1c8(r29)
    lha r3, 0x214(r29)
    bl fn_8015EFD0
    fmr f31, f1
    lha r3, 0x216(r29)
    bl fn_8015EFD0
    lis r3, lbl_13_rodata_1A4@ha
    lfs f0, lbl_13_rodata_1A4@l(r3)
    fmuls f0, f0, f1
    fmuls f0, f0, f31
    stfs f0, 0x30(r1)
    lha r3, 0x214(r29)
    bl fn_8015EFD0
    fmr f31, f1
    lha r3, 0x216(r29)
    bl fn_8015F068
    lis r3, lbl_13_rodata_1A4@ha
    lfs f0, lbl_13_rodata_1A4@l(r3)
    fmuls f0, f0, f1
    fmuls f0, f0, f31
    stfs f0, 0x38(r1)
    lha r3, 0x214(r29)
    bl fn_8015F068
    lis r4, lbl_13_rodata_1A4@ha
    addi r3, r1, 0x30
    lfs f2, lbl_13_rodata_1A4@l(r4)
    mr r5, r3
    lfs f3, 0x30(r1)
    addi r4, r29, 0x1c0
    fmuls f4, f2, f1
    lfs f0, 0x40(r1)
    lfs f2, 0x44(r1)
    fadds f3, f3, f0
    lfs f1, 0x38(r1)
    lfs f0, 0x48(r1)
    fadds f2, f4, f2
    stfs f4, 0x34(r1)
    fadds f0, f1, f0
    stfs f3, 0x30(r1)
    stfs f2, 0x34(r1)
    stfs f0, 0x38(r1)
    bl fn_8015E8A8
    addi r3, r29, 0x1d0
    addi r4, r29, 0x1d4
    addi r5, r1, 0x30
    bl fn_800319F0
    lfs f0, 0x1c0(r29)
    stfs f0, 0x40(r29)
    lfs f0, 0x1c4(r29)
    stfs f0, 0x44(r29)
    lfs f0, 0x1c8(r29)
    stfs f0, 0x48(r29)
    lwz r0, 0x1d0(r29)
    stw r0, 0x50(r29)
    lwz r0, 0x1d4(r29)
    stw r0, 0x54(r29)
    lwz r0, 0x1d8(r29)
    stw r0, 0x58(r29)
    lfs f0, 0x128(r29)
    stfs f0, 0x5c(r29)
    lfs f0, 0x12c(r29)
    stfs f0, 0x60(r29)
    L_00002178:
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lfd f31, -0x10(r10)
    psq_l f30, -0x18(r10), 0, 0
    lfd f30, -0x20(r10)
    lwz r31, -0x24(r10)
    lwz r30, -0x28(r10)
    lwz r0, 0x4(r10)
    lwz r29, -0x2c(r10)
    mtlr r0
    mr r1, r10
    blr
}