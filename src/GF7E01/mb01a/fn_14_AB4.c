#include "types.h"

extern void fn_800D1680();
extern void fn_800D21CC();
extern void fn_800D2698();
extern void fn_800D335C();
extern void fn_8015E904();
extern void fn_8015F1BC();
extern u8 lbl_14_rodata_100[];
extern u8 lbl_14_rodata_94[];
extern u8 lbl_14_rodata_A0[];
extern u8 lbl_14_rodata_A8[];
extern u8 lbl_14_rodata_B4[];
extern u8 lbl_14_rodata_C0[];
extern u8 lbl_14_rodata_C8[];
extern u8 lbl_14_rodata_CC[];
extern u8 lbl_14_rodata_D4[];
extern u8 lbl_14_rodata_D8[];
extern u8 lbl_14_rodata_DC[];
extern u8 lbl_14_rodata_E0[];
extern u8 lbl_14_rodata_E4[];
extern u8 lbl_14_rodata_E8[];
extern u8 lbl_14_rodata_F0[];
extern u8 lbl_14_rodata_F8[];
extern u8 lbl_80385AA8[];
extern u8 lbl_80385AF4[];
extern u8 lbl_80386170[];

asm void fn_14_AB4(void) {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stw r31, 0x6c(r1)
    mr r31, r3
    lbz r0, 0x10e(r3)
    cmplwi r0, 0x0
    bne L_00000FF0
    lbz r0, 0xe5(r31)
    cmplwi r0, 0x0
    bne L_00000F3C
    lwz r4, 0xc4(r31)
    lwz r0, 0xc8(r31)
    lwz r3, 0x0(r4)
    cmplw r3, r0
    bne L_00000F3C
    lbz r0, 0x10d(r4)
    extrwi. r0, r0, 1, 25
    beq L_00000F3C
    li r0, 0x1
    stb r0, 0xe5(r31)
    lbz r0, 0xf8(r31)
    cmpwi r0, 0x8
    beq L_00000B94
    bge L_00000B28
    cmpwi r0, 0x6
    beq L_00000B3C
    bge L_00000B68
    b L_00000CCC
    L_00000B28:
    cmpwi r0, 0xd
    bge L_00000CCC
    cmpwi r0, 0xb
    bge L_00000BE0
    b L_00000BB4
    L_00000B3C:
    lis r3, lbl_14_rodata_A8@ha
    lis r4, lbl_14_rodata_D4@ha
    addi r5, r3, lbl_14_rodata_A8@l
    lfs f1, lbl_14_rodata_D4@l(r4)
    lfs f0, 0x0(r5)
    lis r3, lbl_14_rodata_D8@ha
    stfs f0, 0xe8(r31)
    lfs f0, lbl_14_rodata_D8@l(r3)
    stfs f1, 0xec(r31)
    stfs f0, 0xf0(r31)
    b L_00000CCC
    L_00000B68:
    lis r3, lbl_14_rodata_DC@ha
    lis r4, lbl_14_rodata_A8@ha
    addi r5, r3, lbl_14_rodata_DC@l
    lfs f1, lbl_14_rodata_A8@l(r4)
    lfs f0, 0x0(r5)
    lis r3, lbl_14_rodata_C8@ha
    stfs f0, 0xe8(r31)
    lfs f0, lbl_14_rodata_C8@l(r3)
    stfs f1, 0xec(r31)
    stfs f0, 0xf0(r31)
    b L_00000CCC
    L_00000B94:
    lis r4, lbl_14_rodata_C8@ha
    lis r3, lbl_14_rodata_A8@ha
    lfs f1, lbl_14_rodata_C8@l(r4)
    lfs f0, lbl_14_rodata_A8@l(r3)
    stfs f1, 0xe8(r31)
    stfs f0, 0xec(r31)
    stfs f1, 0xf0(r31)
    b L_00000CCC
    L_00000BB4:
    lis r3, lbl_14_rodata_A8@ha
    lis r4, lbl_14_rodata_E0@ha
    addi r5, r3, lbl_14_rodata_A8@l
    lfs f1, lbl_14_rodata_E0@l(r4)
    lfs f0, 0x0(r5)
    lis r3, lbl_14_rodata_C8@ha
    stfs f0, 0xe8(r31)
    lfs f0, lbl_14_rodata_C8@l(r3)
    stfs f1, 0xec(r31)
    stfs f0, 0xf0(r31)
    b L_00000CCC
    L_00000BE0:
    lfs f0, 0xcc(r31)
    lis r3, lbl_14_rodata_A8@ha
    fneg f1, f0
    lfs f0, lbl_14_rodata_A8@l(r3)
    stfs f1, 0x40(r1)
    frsp f2, f1
    lfs f1, 0xd0(r31)
    fcmpo cr0, f2, f0
    fneg f1, f1
    stfs f0, 0x48(r1)
    stfs f1, 0x44(r1)
    bge L_00000C18
    fneg f0, f2
    b L_00000C1C
    L_00000C18:
    fmr f0, f2
    L_00000C1C:
    lis r3, lbl_14_rodata_B4@ha
    lfs f1, lbl_14_rodata_B4@l(r3)
    fcmpo cr0, f0, f1
    bge L_00000C50
    lis r3, lbl_14_rodata_A8@ha
    lfs f0, lbl_14_rodata_A8@l(r3)
    fcmpo cr0, f2, f0
    bge L_00000C4C
    lis r3, lbl_14_rodata_E4@ha
    lfs f0, lbl_14_rodata_E4@l(r3)
    stfs f0, 0x40(r1)
    b L_00000C50
    L_00000C4C:
    stfs f1, 0x40(r1)
    L_00000C50:
    lis r3, lbl_14_rodata_A8@ha
    lfs f2, 0x44(r1)
    lfs f0, lbl_14_rodata_A8@l(r3)
    fcmpo cr0, f2, f0
    bge L_00000C6C
    fneg f0, f2
    b L_00000C70
    L_00000C6C:
    fmr f0, f2
    L_00000C70:
    lis r3, lbl_14_rodata_B4@ha
    lfs f1, lbl_14_rodata_B4@l(r3)
    fcmpo cr0, f0, f1
    bge L_00000CA4
    lis r3, lbl_14_rodata_A8@ha
    lfs f0, lbl_14_rodata_A8@l(r3)
    fcmpo cr0, f2, f0
    bge L_00000CA0
    lis r3, lbl_14_rodata_E4@ha
    lfs f0, lbl_14_rodata_E4@l(r3)
    stfs f0, 0x44(r1)
    b L_00000CA4
    L_00000CA0:
    stfs f1, 0x44(r1)
    L_00000CA4:
    addi r3, r1, 0x40
    mr r4, r3
    bl fn_8015E904
    lfs f0, 0x40(r1)
    lis r3, lbl_14_rodata_C8@ha
    stfs f0, 0xe8(r31)
    lfs f0, lbl_14_rodata_C8@l(r3)
    lfs f1, 0x44(r1)
    stfs f1, 0xec(r31)
    stfs f0, 0xf0(r31)
    L_00000CCC:
    lis r3, lbl_14_rodata_94@ha
    lis r0, 0x4330
    addi r4, r3, lbl_14_rodata_94@l
    stw r0, 0x50(r1)
    lis r3, lbl_80385AF4@ha
    lwz r8, 0x0(r4)
    addi r5, r3, lbl_80385AF4@l
    lwz r7, 0x4(r4)
    lwz r6, 0x8(r4)
    lis r3, lbl_14_rodata_C0@ha
    lwz r5, 0x0(r5)
    addi r4, r3, lbl_14_rodata_C0@l
    stw r6, 0x3c(r1)
    lis r3, lbl_14_rodata_E8@ha
    xoris r5, r5, 0x8000
    lfd f4, 0x0(r4)
    stw r5, 0x54(r1)
    addi r6, r3, lbl_14_rodata_E8@l
    lfs f1, 0x3c(r1)
    lis r3, lbl_14_rodata_A8@ha
    lfd f3, 0x50(r1)
    lis r4, lbl_14_rodata_A0@ha
    stw r8, 0x34(r1)
    fmuls f1, f1, f1
    fsubs f3, f3, f4
    lfs f6, 0x0(r6)
    stw r7, 0x38(r1)
    lfs f0, 0xe8(r31)
    lfs f5, 0xf0(r31)
    fneg f0, f0
    stw r5, 0x5c(r1)
    stw r0, 0x58(r1)
    fmuls f2, f0, f5
    lfs f0, lbl_14_rodata_A8@l(r3)
    lwzu r3, lbl_14_rodata_A0@l(r4)
    fmuls f3, f3, f2
    lfd f2, 0x58(r1)
    lhz r0, 0x4(r4)
    fsubs f4, f2, f4
    fmuls f2, f6, f3
    stfs f2, 0x34(r1)
    fmuls f2, f2, f2
    lfs f3, 0xec(r31)
    fadds f2, f2, f1
    fmuls f1, f3, f5
    stw r3, 0x2c(r1)
    fcmpo cr0, f2, f0
    sth r0, 0x30(r1)
    fmuls f0, f4, f1
    fmuls f0, f6, f0
    stfs f0, 0x38(r1)
    ble L_00000DEC
    frsqrte f1, f2
    lis r4, lbl_14_rodata_F0@ha
    lis r3, lbl_14_rodata_F8@ha
    lfd f4, lbl_14_rodata_F0@l(r4)
    lfd f3, lbl_14_rodata_F8@l(r3)
    fmul f0, f1, f1
    fmul f1, f4, f1
    fnmsub f0, f2, f0, f3
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f4, f1
    fnmsub f0, f2, f0, f3
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f4, f1
    fnmsub f0, f2, f0, f3
    fmul f0, f1, f0
    fmul f2, f2, f0
    frsp f2, f2
    b L_00000E68
    L_00000DEC:
    bge L_00000DFC
    lis r3, lbl_80385AA8@ha
    lfs f2, lbl_80385AA8@l(r3)
    b L_00000E68
    L_00000DFC:
    stfs f2, 0x8(r1)
    lis r0, 0x7f80
    lwz r4, 0x8(r1)
    rlwinm r3, r4, 0, 1, 8
    cmpw r3, r0
    beq L_00000E24
    bge L_00000E54
    cmpwi r3, 0x0
    beq L_00000E3C
    b L_00000E54
    L_00000E24:
    clrlwi. r0, r4, 9
    beq L_00000E34
    li r0, 0x1
    b L_00000E58
    L_00000E34:
    li r0, 0x2
    b L_00000E58
    L_00000E3C:
    clrlwi. r0, r4, 9
    beq L_00000E4C
    li r0, 0x5
    b L_00000E58
    L_00000E4C:
    li r0, 0x3
    b L_00000E58
    L_00000E54:
    li r0, 0x4
    L_00000E58:
    cmpwi r0, 0x1
    bne L_00000E68
    lis r3, lbl_80385AA8@ha
    lfs f2, lbl_80385AA8@l(r3)
    L_00000E68:
    lfs f1, 0x38(r1)
    bl fn_8015F1BC
    neg r0, r3
    lfs f1, 0x34(r1)
    sth r0, 0x2c(r1)
    lfs f2, 0x3c(r1)
    bl fn_8015F1BC
    lis r4, lbl_14_rodata_100@ha
    sth r3, 0x2e(r1)
    addi r5, r4, lbl_14_rodata_100@l
    lis r6, lbl_80386170@ha
    lfs f1, 0x0(r5)
    addi r4, r6, lbl_80386170@l
    addi r3, r1, 0x24
    addi r7, r31, 0xd8
    addi r8, r1, 0x2c
    li r5, 0x0
    li r6, 0x140
    li r9, 0x4
    li r10, 0x1
    bl fn_800D335C
    lis r4, lbl_80386170@ha
    addi r3, r1, 0x1c
    addi r6, r4, lbl_80386170@l
    addi r4, r1, 0x34
    lwz r7, 0x0(r6)
    li r5, 0x1
    lwz r0, 0x4(r6)
    li r6, 0x0
    stw r7, 0x1c(r1)
    stw r0, 0x20(r1)
    bl fn_800D2698
    lis r4, lbl_80386170@ha
    addi r3, r1, 0x14
    addi r6, r4, lbl_80386170@l
    li r4, 0x0
    lwz r5, 0x0(r6)
    lwz r0, 0x4(r6)
    stw r5, 0x14(r1)
    stw r0, 0x18(r1)
    bl fn_800D21CC
    lis r3, lbl_80386170@ha
    lis r4, lbl_14_rodata_CC@ha
    addi r7, r3, lbl_80386170@l
    addi r3, r1, 0xc
    lwz r6, 0x0(r7)
    addi r5, r4, lbl_14_rodata_CC@l
    lwz r0, 0x4(r7)
    li r4, -0x1
    stw r6, 0xc(r1)
    lfs f1, 0x0(r5)
    stw r0, 0x10(r1)
    bl fn_800D1680
    L_00000F3C:
    lbz r0, 0xfa(r31)
    cmplwi r0, 0x0
    bne L_00001048
    lbz r0, 0xe5(r31)
    cmplwi r0, 0x0
    beq L_00000FA0
    li r0, 0x0
    stb r0, 0xe5(r31)
    lbz r0, 0x10f(r31)
    cmplwi r0, 0x0
    bne L_00000F74
    li r0, 0x2
    stb r0, 0xf8(r31)
    b L_00000F90
    L_00000F74:
    clrlwi. r0, r0, 31
    bne L_00000F88
    li r0, 0xd
    stb r0, 0xf8(r31)
    b L_00000F90
    L_00000F88:
    li r0, 0xe
    stb r0, 0xf8(r31)
    L_00000F90:
    li r0, 0x1
    stb r0, 0xfa(r31)
    stb r0, 0xf9(r31)
    b L_00001048
    L_00000FA0:
    lwz r0, 0x114(r31)
    cmpwi r0, 0xf
    blt L_00000FB8
    lbz r0, 0x10f(r31)
    cmplwi r0, 0x0
    beq L_00000FC8
    L_00000FB8:
    li r0, 0x1
    li r3, 0x1
    stb r0, 0x111(r31)
    b L_0000104C
    L_00000FC8:
    li r4, 0x0
    li r3, 0x3
    stb r4, 0x111(r31)
    li r0, 0x1
    stb r4, 0x112(r31)
    stw r4, 0x114(r31)
    stb r3, 0xf8(r31)
    stb r0, 0xfa(r31)
    stb r0, 0xf9(r31)
    b L_00001048
    L_00000FF0:
    clrlwi. r0, r0, 31
    beq L_0000100C
    li r3, 0x1
    li r0, 0x4
    stb r3, 0x10f(r31)
    stb r0, 0xf8(r31)
    b L_0000101C
    L_0000100C:
    li r3, 0x2
    li r0, 0x5
    stb r3, 0x10f(r31)
    stb r0, 0xf8(r31)
    L_0000101C:
    li r4, 0x1
    li r3, 0x0
    stb r4, 0xfa(r31)
    li r0, 0x8
    stb r4, 0xf9(r31)
    stb r3, 0x10e(r31)
    stb r3, 0x111(r31)
    stb r3, 0x112(r31)
    stw r3, 0x114(r31)
    stb r3, 0xe5(r31)
    stw r0, 0xf4(r31)
    L_00001048:
    li r3, 0x0
    L_0000104C:
    lwz r0, 0x74(r1)
    lwz r31, 0x6c(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}
