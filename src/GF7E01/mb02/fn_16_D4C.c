#include "types.h"

extern void fn_16_6EC();
extern void fn_8002010C();
extern void fn_800203E4();
extern void fn_8003D1D4();
extern void fn_8015EFD0();
extern void fn_8015F068();
extern u8 lbl_16_bss_2C0[];
extern u8 lbl_16_bss_2C4[];
extern u8 lbl_16_rodata_23C[];
extern u8 lbl_16_rodata_244[];
extern u8 lbl_16_rodata_250[];
extern u8 lbl_16_rodata_260[];
extern u8 lbl_16_rodata_26C[];
extern u8 lbl_16_rodata_27C[];
extern u8 lbl_16_rodata_294[];
extern u8 lbl_16_rodata_298[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385B08[];

asm void fn_16_D4C(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    lwz r4, 0xc8(r3)
    cmplwi r4, 0x0
    beq L_00000D88
    lwz r3, 0x0(r4)
    lwz r0, 0xcc(r29)
    cmplw r3, r0
    bne L_00000D88
    b L_00000D8C
    L_00000D88:
    li r4, 0x0
    L_00000D8C:
    li r0, 0x1
    cmplwi r4, 0x0
    sth r0, 0xea(r29)
    beq L_00001024
    lha r0, 0xde(r4)
    cmpwi r0, 0x0
    ble L_00001024
    lfs f0, 0x80(r4)
    stfs f0, 0x80(r29)
    lfs f0, 0x84(r4)
    stfs f0, 0x84(r29)
    lfs f0, 0x88(r4)
    stfs f0, 0x88(r29)
    lwz r0, 0x34(r4)
    cmpwi r0, 0x2
    bne L_00000DEC
    lis r3, lbl_16_rodata_23C@ha
    lfs f1, 0x364(r4)
    lfs f0, lbl_16_rodata_23C@l(r3)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00000DEC
    li r0, 0x0
    sth r0, 0xea(r29)
    L_00000DEC:
    lwz r0, 0x34(r29)
    cmpwi r0, 0x1
    beq L_00000E68
    bge L_00000E08
    cmpwi r0, 0x0
    bge L_00000E14
    b L_00001024
    L_00000E08:
    cmpwi r0, 0x3
    bge L_00001024
    b L_00000E9C
    L_00000E14:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_16_rodata_23C@ha
    lfs f2, 0xc0(r29)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_16_rodata_23C@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0xc0(r29)
    lfs f1, 0xc0(r29)
    fcmpo cr0, f1, f0
    bgt L_00001024
    lha r0, 0xea(r29)
    cmpwi r0, 0x0
    beq L_00000E58
    lis r3, lbl_16_rodata_294@ha
    lfs f0, lbl_16_rodata_294@l(r3)
    stfs f0, 0xc0(r29)
    b L_00001024
    L_00000E58:
    lwz r3, 0x34(r29)
    addi r0, r3, 0x1
    stw r0, 0x34(r29)
    b L_00001024
    L_00000E68:
    li r3, 0x2
    bl fn_800203E4
    lis r5, lbl_16_rodata_298@ha
    lis r4, lbl_16_rodata_23C@ha
    sth r3, 0xe8(r29)
    lfs f1, lbl_16_rodata_298@l(r5)
    lfs f0, lbl_16_rodata_23C@l(r4)
    stfs f1, 0xc0(r29)
    stfs f0, 0xc4(r29)
    lwz r3, 0x34(r29)
    addi r0, r3, 0x1
    stw r0, 0x34(r29)
    b L_00001024
    L_00000E9C:
    lha r0, 0xe8(r29)
    slwi r3, r0, 3
    addi r4, r3, 0xd0
    add r4, r29, r4
    lwz r30, 0x0(r4)
    cmplwi r30, 0x0
    beq L_00000ECC
    lwz r3, 0x0(r30)
    lwz r0, 0x4(r4)
    cmplw r3, r0
    bne L_00000ECC
    b L_00000ED0
    L_00000ECC:
    li r30, 0x0
    L_00000ED0:
    cmplwi r30, 0x0
    beq L_00000FE4
    lis r3, lbl_802B2900@ha
    mr r4, r29
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x400
    bl fn_8003D1D4
    mr. r31, r3
    beq L_00000FE4
    lis r3, lbl_16_bss_2C4@ha
    addi r5, r3, lbl_16_bss_2C4@l
    lbz r0, 0x0(r5)
    extsb. r0, r0
    bne L_00000F20
    li r0, 0x1
    lis r3, lbl_16_bss_2C0@ha
    li r4, 0x0
    stb r0, 0x0(r5)
    stw r4, lbl_16_bss_2C0@l(r3)
    L_00000F20:
    mr r3, r31
    li r4, 0x1
    li r5, -0x1
    bl fn_8002010C
    lis r3, fn_16_6EC@ha
    li r0, 0x0
    addi r3, r3, fn_16_6EC@l
    li r4, 0x1
    stw r3, 0x20(r31)
    li r3, 0xe00
    stw r0, 0x2c(r31)
    lbz r0, 0xb0(r31)
    rlwimi r0, r4, 7, 24, 24
    stb r0, 0xb0(r31)
    bl fn_800203E4
    lis r4, lbl_16_bss_2C0@ha
    addi r3, r3, 0x100
    lwzu r0, lbl_16_bss_2C0@l(r4)
    slwi r3, r3, 4
    add r0, r0, r3
    clrlwi r3, r0, 16
    stw r3, 0x0(r4)
    bl fn_8015EFD0
    lis r4, lbl_16_rodata_27C@ha
    lis r3, lbl_16_bss_2C0@ha
    lfs f0, lbl_16_rodata_27C@l(r4)
    addi r3, r3, lbl_16_bss_2C0@l
    fmuls f0, f0, f1
    stfs f0, 0x80(r31)
    lwz r3, 0x0(r3)
    bl fn_8015F068
    lis r4, lbl_16_rodata_27C@ha
    lis r3, lbl_16_rodata_244@ha
    lfs f2, lbl_16_rodata_27C@l(r4)
    cmplwi r30, 0x0
    lfs f0, lbl_16_rodata_244@l(r3)
    fmuls f1, f2, f1
    stfs f1, 0x88(r31)
    stfs f0, 0xc0(r31)
    stw r30, 0xc8(r31)
    beq L_00000FCC
    lwz r0, 0x0(r30)
    stw r0, 0xcc(r31)
    L_00000FCC:
    lis r4, lbl_16_rodata_260@ha
    lis r3, lbl_80385B08@ha
    lfs f1, lbl_16_rodata_260@l(r4)
    lfs f0, lbl_80385B08@l(r3)
    fmuls f0, f1, f0
    stfs f0, 0xc4(r31)
    L_00000FE4:
    li r3, 0xa
    bl fn_800203E4
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    lis r4, lbl_16_rodata_250@ha
    lis r3, lbl_16_rodata_26C@ha
    lfd f2, lbl_16_rodata_250@l(r4)
    stw r0, 0x8(r1)
    li r0, 0x0
    lfs f0, lbl_16_rodata_26C@l(r3)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmadds f0, f0, f1, f0
    stfs f0, 0xc0(r29)
    stw r0, 0x34(r29)
    L_00001024:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
