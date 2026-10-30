#include "types.h"

extern void fn_18_2BDC();
extern void fn_18_2C28();
extern void fn_18_5DA8();
extern void fn_18_5DF4();
extern void fn_18_5E3C();
extern void fn_8002010C();
extern void fn_8003D1D4();
extern void fn_8003D75C();
extern void fn_80067D2C();
extern u8 lbl_18_data_14[];
extern u8 lbl_18_rodata_74[];
extern u8 lbl_802B2900[];

asm void fn_18_28C0(void) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_802B2900@ha
    mr r4, r3
    stw r0, 0x14(r1)
    addi r3, r5, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x170
    stw r31, 0xc(r1)
    bl fn_8003D1D4
    mr. r31, r3
    beq L_00002A00
    li r4, 0x4
    li r5, 0x0
    bl fn_8002010C
    lis r3, fn_8003D75C@ha
    lis r4, fn_18_5DA8@ha
    addi r0, r3, fn_8003D75C@l
    lis r3, lbl_18_data_14@ha
    stw r0, 0x24(r31)
    addi r0, r4, fn_18_5DA8@l
    addi r4, r3, lbl_18_data_14@l
    stw r0, 0x2c(r31)
    lwz r0, 0x0(r4)
    cmpwi r0, 0x0
    blt L_00002930
    stw r0, 0xa8(r31)
    b L_00002948
    L_00002930:
    li r0, 0x0
    stw r0, 0xa8(r31)
    stw r0, 0x2c(r31)
    lhz r0, 0x6(r31)
    rlwinm r0, r0, 0, 16, 30
    sth r0, 0x6(r31)
    L_00002948:
    lfs f0, 0x8(r4)
    li r0, 0x0
    li r3, 0x1
    stfs f0, 0x80(r31)
    lfs f0, 0xc(r4)
    stfs f0, 0x84(r31)
    lfs f0, 0x10(r4)
    stfs f0, 0x88(r31)
    stw r0, 0x98(r31)
    stw r0, 0x94(r31)
    stw r0, 0x90(r31)
    lbz r0, 0xb0(r31)
    rlwimi r0, r3, 7, 24, 24
    stb r0, 0xb0(r31)
    lwz r3, 0x4(r4)
    cmpwi r3, 0x0
    blt L_000029E4
    cmpwi r3, 0x20d
    bne L_000029B0
    mr r4, r31
    addi r6, r31, 0x40
    li r5, 0x0
    li r7, 0x1002
    bl fn_80067D2C
    sth r3, 0xdc(r31)
    b L_000029D4
    L_000029B0:
    mr r4, r31
    addi r6, r31, 0x40
    li r5, 0x0
    li r7, 0x19ff
    bl fn_80067D2C
    sth r3, 0xdc(r31)
    lhz r0, 0xc8(r31)
    ori r0, r0, 0x2000
    sth r0, 0xc8(r31)
    L_000029D4:
    lis r3, fn_18_5E3C@ha
    addi r0, r3, fn_18_5E3C@l
    stw r0, 0x28(r31)
    b L_000029EC
    L_000029E4:
    li r0, -0x1
    sth r0, 0xdc(r31)
    L_000029EC:
    lis r3, fn_18_5DF4@ha
    li r0, 0x11
    addi r3, r3, fn_18_5DF4@l
    stw r3, 0xc4(r31)
    stb r0, 0xcc(r31)
    L_00002A00:
    cmplwi r31, 0x0
    beq L_00002BC8
    lis r3, lbl_18_rodata_74@ha
    lis r5, fn_18_2C28@ha
    lfs f0, lbl_18_rodata_74@l(r3)
    addi r7, r5, fn_18_2C28@l
    lis r4, fn_18_2BDC@ha
    lis r3, lbl_802B2900@ha
    stfs f0, 0x100(r31)
    li r6, 0x0
    addi r0, r4, fn_18_2BDC@l
    addi r3, r3, lbl_802B2900@l
    stb r6, 0x108(r31)
    mr r4, r31
    li r5, -0x1
    li r6, 0x100
    stfs f0, 0x10c(r31)
    stfs f0, 0x110(r31)
    stfs f0, 0x114(r31)
    stfs f0, 0x118(r31)
    stfs f0, 0x11c(r31)
    stfs f0, 0x120(r31)
    stfs f0, 0x124(r31)
    stfs f0, 0x128(r31)
    stfs f0, 0x12c(r31)
    stfs f0, 0x130(r31)
    stfs f0, 0x134(r31)
    stfs f0, 0x138(r31)
    stfs f0, 0x13c(r31)
    stfs f0, 0x140(r31)
    stfs f0, 0x144(r31)
    stfs f0, 0x148(r31)
    stfs f0, 0x14c(r31)
    stfs f0, 0x150(r31)
    stfs f0, 0x154(r31)
    stfs f0, 0x158(r31)
    stfs f0, 0x15c(r31)
    stfs f0, 0x160(r31)
    stfs f0, 0x164(r31)
    stfs f0, 0x168(r31)
    stfs f0, 0x16c(r31)
    stw r7, 0x20(r31)
    stw r0, 0x24(r31)
    bl fn_8003D1D4
    mr. r31, r3
    beq L_00002BC8
    li r4, 0x4
    li r5, 0x0
    bl fn_8002010C
    lis r3, fn_8003D75C@ha
    lis r4, fn_18_5DA8@ha
    addi r0, r3, fn_8003D75C@l
    lis r3, lbl_18_data_14@ha
    stw r0, 0x24(r31)
    addi r0, r4, fn_18_5DA8@l
    addi r4, r3, lbl_18_data_14@l
    stw r0, 0x2c(r31)
    lwz r0, 0xa0(r4)
    cmpwi r0, 0x0
    blt L_00002AF8
    stw r0, 0xa8(r31)
    b L_00002B10
    L_00002AF8:
    li r0, 0x0
    stw r0, 0xa8(r31)
    stw r0, 0x2c(r31)
    lhz r0, 0x6(r31)
    rlwinm r0, r0, 0, 16, 30
    sth r0, 0x6(r31)
    L_00002B10:
    lfs f0, 0xa8(r4)
    li r0, 0x0
    li r3, 0x1
    stfs f0, 0x80(r31)
    lfs f0, 0xac(r4)
    stfs f0, 0x84(r31)
    lfs f0, 0xb0(r4)
    stfs f0, 0x88(r31)
    stw r0, 0x98(r31)
    stw r0, 0x94(r31)
    stw r0, 0x90(r31)
    lbz r0, 0xb0(r31)
    rlwimi r0, r3, 7, 24, 24
    stb r0, 0xb0(r31)
    lwz r3, 0xa4(r4)
    cmpwi r3, 0x0
    blt L_00002BAC
    cmpwi r3, 0x20d
    bne L_00002B78
    mr r4, r31
    addi r6, r31, 0x40
    li r5, 0x0
    li r7, 0x1002
    bl fn_80067D2C
    sth r3, 0xdc(r31)
    b L_00002B9C
    L_00002B78:
    mr r4, r31
    addi r6, r31, 0x40
    li r5, 0x0
    li r7, 0x19ff
    bl fn_80067D2C
    sth r3, 0xdc(r31)
    lhz r0, 0xc8(r31)
    ori r0, r0, 0x2000
    sth r0, 0xc8(r31)
    L_00002B9C:
    lis r3, fn_18_5E3C@ha
    addi r0, r3, fn_18_5E3C@l
    stw r0, 0x28(r31)
    b L_00002BB4
    L_00002BAC:
    li r0, -0x1
    sth r0, 0xdc(r31)
    L_00002BB4:
    lis r3, fn_18_5DF4@ha
    li r0, 0x11
    addi r3, r3, fn_18_5DF4@l
    stw r3, 0xc4(r31)
    stb r0, 0xcc(r31)
    L_00002BC8:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
