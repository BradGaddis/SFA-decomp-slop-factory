#include "types.h"

extern void fn_15_4950();
extern void fn_15_4958();
extern void fn_15_4984();
extern void fn_15_49CC();
extern void fn_15_4A50();
extern void fn_15_4C3C();
extern void fn_15_4D3C();
extern void fn_15_4D94();
extern void fn_15_4DDC();
extern void fn_8001F4C0();
extern void fn_8002010C();
extern void fn_8003D1D4();
extern void fn_80067D2C();
extern u8 lbl_15_data_0[];
extern u8 lbl_15_rodata_C0[];
extern u8 lbl_15_rodata_EC[];
extern u8 lbl_802B2900[];

asm void fn_15_46D4(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_802B2900@ha
    lis r6, lbl_15_data_0@ha
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r27, r3
    mr r28, r4
    addi r3, r5, lbl_802B2900@l
    addi r30, r6, lbl_15_data_0@l
    mr r4, r27
    li r5, -0x1
    li r6, 0x110
    bl fn_8003D1D4
    mr. r27, r3
    beq L_0000493C
    mr r31, r27
    li r4, 0x4
    li r5, 0x0
    bl fn_8002010C
    mr r3, r31
    li r4, 0x3e8
    bl fn_8001F4C0
    li r0, 0x0
    clrlslwi r29, r28, 30, 2
    sth r0, 0xe4(r31)
    addi r3, r30, 0x114
    mr r4, r27
    addi r6, r31, 0x40
    lwzx r3, r3, r29
    li r5, 0x0
    li r7, 0x1801
    bl fn_80067D2C
    sth r3, 0xdc(r31)
    lis r4, fn_15_4950@ha
    addi r5, r4, fn_15_4950@l
    lis r3, lbl_15_rodata_C0@ha
    lhz r6, 0xc8(r31)
    li r0, 0x10
    addi r4, r30, 0x104
    lfs f0, lbl_15_rodata_C0@l(r3)
    ori r6, r6, 0x2000
    cmpwi r28, 0x3
    sth r6, 0xc8(r31)
    stw r5, 0xc4(r31)
    stb r0, 0xcc(r31)
    lwzx r0, r4, r29
    stw r0, 0xa8(r31)
    stfs f0, 0x80(r31)
    stfs f0, 0x84(r31)
    stfs f0, 0x88(r31)
    ble L_000047B0
    lis r3, 0x1
    addi r0, r3, -0x8000
    stw r0, 0x98(r31)
    L_000047B0:
    lwz r5, 0x10(r27)
    lis r3, lbl_15_rodata_EC@ha
    addi r4, r3, lbl_15_rodata_EC@l
    li r0, 0x0
    lwz r7, 0x10(r5)
    lis r3, lbl_802B2900@ha
    lfs f0, 0x0(r4)
    addi r3, r3, lbl_802B2900@l
    lha r5, 0xde(r31)
    mr r4, r27
    lwz r6, 0x13c(r7)
    add r5, r6, r5
    li r6, 0x110
    stw r5, 0x13c(r7)
    li r5, -0x1
    lwz r8, 0x10(r27)
    lha r7, 0xe0(r31)
    lwz r9, 0x10(r8)
    lwz r8, 0x140(r9)
    add r7, r8, r7
    stw r7, 0x140(r9)
    stfs f0, 0x100(r31)
    stb r28, 0x104(r31)
    stb r0, 0x105(r31)
    stb r0, 0x106(r31)
    stb r0, 0x107(r31)
    stb r0, 0x108(r31)
    stb r0, 0x109(r31)
    stb r0, 0x10a(r31)
    bl fn_8003D1D4
    mr. r31, r3
    beq L_0000490C
    addi r5, r30, 0xd4
    li r4, 0x4
    lwzx r5, r5, r29
    bl fn_8002010C
    li r5, 0x0
    lis r3, fn_15_4C3C@ha
    sth r5, 0xe4(r31)
    addi r0, r3, fn_15_4C3C@l
    lis r3, lbl_15_rodata_C0@ha
    addi r4, r30, 0xc4
    stw r0, 0xc4(r31)
    lfs f0, lbl_15_rodata_C0@l(r3)
    li r3, 0x1
    stw r5, 0xa8(r31)
    lfsx f1, r4, r29
    stfs f1, 0x80(r31)
    stfs f0, 0x84(r31)
    stfs f0, 0x88(r31)
    stw r5, 0x98(r31)
    stw r5, 0x94(r31)
    stw r5, 0x90(r31)
    lbz r0, 0xb0(r31)
    rlwimi r0, r3, 7, 24, 24
    stb r0, 0xb0(r31)
    stw r5, 0x100(r31)
    lwz r3, 0x100(r31)
    cmplwi r3, 0x0
    beq L_000048A8
    lwz r0, 0x0(r3)
    b L_000048AC
    L_000048A8:
    li r0, -0x1
    L_000048AC:
    stw r0, 0x104(r31)
    li r0, 0x0
    stw r0, 0x108(r31)
    lwz r3, 0x108(r31)
    cmplwi r3, 0x0
    beq L_000048CC
    lwz r0, 0x0(r3)
    b L_000048D0
    L_000048CC:
    li r0, -0x1
    L_000048D0:
    lis r3, fn_15_4DDC@ha
    stw r0, 0x10c(r31)
    addi r0, r3, fn_15_4DDC@l
    li r4, 0x0
    lis r3, fn_15_4D94@ha
    stw r0, 0x20(r31)
    addi r0, r3, fn_15_4D94@l
    stw r0, 0x24(r31)
    lis r3, fn_15_4D3C@ha
    addi r0, r3, fn_15_4D3C@l
    stw r4, 0x2c(r31)
    stw r0, 0x28(r31)
    lhz r0, 0x6(r31)
    rlwinm r0, r0, 0, 16, 30
    sth r0, 0x6(r31)
    L_0000490C:
    lis r4, fn_15_4A50@ha
    lis r3, fn_15_49CC@ha
    addi r0, r4, fn_15_4A50@l
    lis r4, fn_15_4984@ha
    stw r0, 0x20(r27)
    addi r0, r3, fn_15_49CC@l
    lis r3, fn_15_4958@ha
    addi r4, r4, fn_15_4984@l
    stw r0, 0x24(r27)
    addi r0, r3, fn_15_4958@l
    stw r4, 0x2c(r27)
    stw r0, 0x28(r27)
    L_0000493C:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
