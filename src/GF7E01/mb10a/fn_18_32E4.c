#include "types.h"

extern void fn_18_3570();
extern void fn_18_35C0();
extern void fn_18_36A0();
extern void fn_18_37EC();
extern void fn_18_382C();
extern void fn_18_5DA8();
extern void fn_18_5DF4();
extern void fn_18_5E3C();
extern void fn_8001F4C0();
extern void fn_8002010C();
extern void fn_8003D1D4();
extern void fn_8003D75C();
extern void fn_80067D2C();
extern u8 lbl_18_bss_268[];
extern u8 lbl_18_data_14[];
extern u8 lbl_18_rodata_74[];
extern u8 lbl_802B2900[];

asm void fn_18_32E4(void) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_802B2900@ha
    mr r4, r3
    stw r0, 0x14(r1)
    addi r3, r5, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x110
    stw r31, 0xc(r1)
    bl fn_8003D1D4
    mr. r31, r3
    beq L_00003424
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
    lwz r0, 0x8c(r4)
    cmpwi r0, 0x0
    blt L_00003354
    stw r0, 0xa8(r31)
    b L_0000336C
    L_00003354:
    li r0, 0x0
    stw r0, 0xa8(r31)
    stw r0, 0x2c(r31)
    lhz r0, 0x6(r31)
    rlwinm r0, r0, 0, 16, 30
    sth r0, 0x6(r31)
    L_0000336C:
    lfs f0, 0x94(r4)
    li r0, 0x0
    li r3, 0x1
    stfs f0, 0x80(r31)
    lfs f0, 0x98(r4)
    stfs f0, 0x84(r31)
    lfs f0, 0x9c(r4)
    stfs f0, 0x88(r31)
    stw r0, 0x98(r31)
    stw r0, 0x94(r31)
    stw r0, 0x90(r31)
    lbz r0, 0xb0(r31)
    rlwimi r0, r3, 7, 24, 24
    stb r0, 0xb0(r31)
    lwz r3, 0x90(r4)
    cmpwi r3, 0x0
    blt L_00003408
    cmpwi r3, 0x20d
    bne L_000033D4
    mr r4, r31
    addi r6, r31, 0x40
    li r5, 0x0
    li r7, 0x1002
    bl fn_80067D2C
    sth r3, 0xdc(r31)
    b L_000033F8
    L_000033D4:
    mr r4, r31
    addi r6, r31, 0x40
    li r5, 0x0
    li r7, 0x19ff
    bl fn_80067D2C
    sth r3, 0xdc(r31)
    lhz r0, 0xc8(r31)
    ori r0, r0, 0x2000
    sth r0, 0xc8(r31)
    L_000033F8:
    lis r3, fn_18_5E3C@ha
    addi r0, r3, fn_18_5E3C@l
    stw r0, 0x28(r31)
    b L_00003410
    L_00003408:
    li r0, -0x1
    sth r0, 0xdc(r31)
    L_00003410:
    lis r3, fn_18_5DF4@ha
    li r0, 0x11
    addi r3, r3, fn_18_5DF4@l
    stw r3, 0xc4(r31)
    stb r0, 0xcc(r31)
    L_00003424:
    cmplwi r31, 0x0
    beq L_0000355C
    lwz r5, 0x10(r31)
    lis r3, lbl_18_bss_268@ha
    addi r4, r3, lbl_18_bss_268@l
    mr r3, r31
    lwz r0, 0x10(r5)
    stw r0, 0x100(r31)
    lwz r0, 0x10(r31)
    stw r0, 0x104(r31)
    lwz r4, 0x0(r4)
    lwz r0, 0xc(r4)
    clrlwi r4, r0, 16
    bl fn_8001F4C0
    lis r3, lbl_18_bss_268@ha
    lis r5, fn_18_35C0@ha
    lwz r6, lbl_18_bss_268@l(r3)
    addi r7, r5, fn_18_35C0@l
    lis r4, fn_18_3570@ha
    lis r3, lbl_802B2900@ha
    lwz r5, 0x10(r6)
    addi r0, r4, fn_18_3570@l
    addi r3, r3, lbl_802B2900@l
    mr r4, r31
    sth r5, 0xe4(r31)
    li r5, -0x1
    li r6, 0x110
    lha r9, 0xde(r31)
    lwz r8, 0x100(r31)
    stw r9, 0x124(r8)
    lha r9, 0xe0(r31)
    lwz r8, 0x100(r31)
    stw r9, 0x128(r8)
    stw r7, 0x20(r31)
    stw r0, 0x2c(r31)
    bl fn_8003D1D4
    mr. r31, r3
    beq L_0000355C
    li r4, 0x4
    li r5, 0xd6
    bl fn_8002010C
    lis r3, lbl_18_rodata_74@ha
    li r9, 0x0
    lfs f0, lbl_18_rodata_74@l(r3)
    lis r3, fn_18_37EC@ha
    stw r9, 0xa8(r31)
    lis r5, fn_18_36A0@ha
    lis r4, fn_18_382C@ha
    li r8, -0xe00
    stfs f0, 0x88(r31)
    li r7, 0x1
    addi r0, r3, fn_18_37EC@l
    li r6, -0x1
    stfs f0, 0x84(r31)
    addi r5, r5, fn_18_36A0@l
    addi r4, r4, fn_18_382C@l
    stfs f0, 0x80(r31)
    stw r8, 0x90(r31)
    stw r9, 0x94(r31)
    stw r9, 0x98(r31)
    lbz r3, 0xb0(r31)
    rlwimi r3, r7, 7, 24, 24
    stb r3, 0xb0(r31)
    sth r6, 0xdc(r31)
    stw r5, 0xc4(r31)
    lwz r3, 0x10(r31)
    lwz r3, 0x10(r3)
    lwz r3, 0x10(r3)
    stw r3, 0x100(r31)
    lwz r3, 0x10(r31)
    lwz r3, 0x10(r3)
    stw r3, 0x104(r31)
    stw r4, 0x20(r31)
    stw r0, 0x24(r31)
    stw r9, 0x2c(r31)
    lhz r0, 0x6(r31)
    rlwinm r0, r0, 0, 16, 30
    sth r0, 0x6(r31)
    L_0000355C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
