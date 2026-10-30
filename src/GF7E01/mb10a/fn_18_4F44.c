#include "types.h"

extern void fn_18_5DA8();
extern void fn_18_5DF4();
extern void fn_18_5E3C();
extern void fn_8002010C();
extern void fn_8003D1D4();
extern void fn_8003D75C();
extern void fn_80067D2C();
extern u8 lbl_18_data_14[];
extern u8 lbl_802B2900[];

asm void fn_18_4F44(void) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_802B2900@ha
    mr r4, r3
    stw r0, 0x14(r1)
    addi r3, r5, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x100
    stw r31, 0xc(r1)
    bl fn_8003D1D4
    mr. r31, r3
    beq L_00005084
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
    blt L_00004FB4
    stw r0, 0xa8(r31)
    b L_00004FCC
    L_00004FB4:
    li r0, 0x0
    stw r0, 0xa8(r31)
    stw r0, 0x2c(r31)
    lhz r0, 0x6(r31)
    rlwinm r0, r0, 0, 16, 30
    sth r0, 0x6(r31)
    L_00004FCC:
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
    blt L_00005068
    cmpwi r3, 0x20d
    bne L_00005034
    mr r4, r31
    addi r6, r31, 0x40
    li r5, 0x0
    li r7, 0x1002
    bl fn_80067D2C
    sth r3, 0xdc(r31)
    b L_00005058
    L_00005034:
    mr r4, r31
    addi r6, r31, 0x40
    li r5, 0x0
    li r7, 0x19ff
    bl fn_80067D2C
    sth r3, 0xdc(r31)
    lhz r0, 0xc8(r31)
    ori r0, r0, 0x2000
    sth r0, 0xc8(r31)
    L_00005058:
    lis r3, fn_18_5E3C@ha
    addi r0, r3, fn_18_5E3C@l
    stw r0, 0x28(r31)
    b L_00005070
    L_00005068:
    li r0, -0x1
    sth r0, 0xdc(r31)
    L_00005070:
    lis r3, fn_18_5DF4@ha
    li r0, 0x11
    addi r3, r3, fn_18_5DF4@l
    stw r3, 0xc4(r31)
    stb r0, 0xcc(r31)
    L_00005084:
    cmplwi r31, 0x0
    beq L_000051BC
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x100
    bl fn_8003D1D4
    mr. r31, r3
    beq L_000051BC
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
    lwz r0, 0x28(r4)
    cmpwi r0, 0x0
    blt L_000050EC
    stw r0, 0xa8(r31)
    b L_00005104
    L_000050EC:
    li r0, 0x0
    stw r0, 0xa8(r31)
    stw r0, 0x2c(r31)
    lhz r0, 0x6(r31)
    rlwinm r0, r0, 0, 16, 30
    sth r0, 0x6(r31)
    L_00005104:
    lfs f0, 0x30(r4)
    li r0, 0x0
    li r3, 0x1
    stfs f0, 0x80(r31)
    lfs f0, 0x34(r4)
    stfs f0, 0x84(r31)
    lfs f0, 0x38(r4)
    stfs f0, 0x88(r31)
    stw r0, 0x98(r31)
    stw r0, 0x94(r31)
    stw r0, 0x90(r31)
    lbz r0, 0xb0(r31)
    rlwimi r0, r3, 7, 24, 24
    stb r0, 0xb0(r31)
    lwz r3, 0x2c(r4)
    cmpwi r3, 0x0
    blt L_000051A0
    cmpwi r3, 0x20d
    bne L_0000516C
    mr r4, r31
    addi r6, r31, 0x40
    li r5, 0x0
    li r7, 0x1002
    bl fn_80067D2C
    sth r3, 0xdc(r31)
    b L_00005190
    L_0000516C:
    mr r4, r31
    addi r6, r31, 0x40
    li r5, 0x0
    li r7, 0x19ff
    bl fn_80067D2C
    sth r3, 0xdc(r31)
    lhz r0, 0xc8(r31)
    ori r0, r0, 0x2000
    sth r0, 0xc8(r31)
    L_00005190:
    lis r3, fn_18_5E3C@ha
    addi r0, r3, fn_18_5E3C@l
    stw r0, 0x28(r31)
    b L_000051A8
    L_000051A0:
    li r0, -0x1
    sth r0, 0xdc(r31)
    L_000051A8:
    lis r3, fn_18_5DF4@ha
    li r0, 0x11
    addi r3, r3, fn_18_5DF4@l
    stw r3, 0xc4(r31)
    stb r0, 0xcc(r31)
    L_000051BC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
