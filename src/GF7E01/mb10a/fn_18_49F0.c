#include "types.h"

extern void fn_18_4C38();
extern void fn_18_52D8();
extern void fn_18_541C();
extern void fn_18_55C4();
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
extern u8 lbl_802B2900[];

asm void fn_18_49F0(void) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x20(r1)
    psq_st f31, 0x28(r1), 0, 0
    stmw r26, 0x8(r1)
    lwz r9, 0x10(r3)
    lis r8, fn_18_4C38@ha
    addi r0, r8, fn_18_4C38@l
    li r27, 0x0
    lwz r8, 0x10(r9)
    stw r8, 0x100(r3)
    stb r4, 0x104(r3)
    stb r5, 0x105(r3)
    stb r6, 0x106(r3)
    sth r7, 0x108(r3)
    stfs f1, 0x10c(r3)
    stw r0, 0x20(r3)
    lbz r26, 0x104(r3)
    lfs f31, 0x10c(r3)
    cmpwi r26, 0x13
    lha r28, 0x108(r3)
    lbz r29, 0x106(r3)
    lbz r30, 0x105(r3)
    lwz r31, 0x10(r3)
    bge L_00004B98
    lis r5, lbl_802B2900@ha
    mr r4, r3
    addi r3, r5, lbl_802B2900@l
    li r6, 0x120
    li r5, -0x1
    bl fn_8003D1D4
    mr. r27, r3
    beq L_00004B98
    li r4, 0x4
    li r5, 0x0
    bl fn_8002010C
    lis r4, fn_8003D75C@ha
    lis r3, fn_18_5DA8@ha
    addi r0, r4, fn_8003D75C@l
    cmpwi r26, 0x13
    stw r0, 0x24(r27)
    addi r0, r3, fn_18_5DA8@l
    stw r0, 0x2c(r27)
    bge L_00004B98
    mulli r4, r26, 0x14
    lis r3, lbl_18_data_14@ha
    addi r0, r3, lbl_18_data_14@l
    add r4, r0, r4
    lwz r0, 0x0(r4)
    cmpwi r0, 0x0
    blt L_00004AC8
    stw r0, 0xa8(r27)
    b L_00004AE0
    L_00004AC8:
    li r0, 0x0
    stw r0, 0xa8(r27)
    stw r0, 0x2c(r27)
    lhz r0, 0x6(r27)
    rlwinm r0, r0, 0, 16, 30
    sth r0, 0x6(r27)
    L_00004AE0:
    lfs f0, 0x8(r4)
    li r0, 0x0
    li r3, 0x1
    stfs f0, 0x80(r27)
    lfs f0, 0xc(r4)
    stfs f0, 0x84(r27)
    lfs f0, 0x10(r4)
    stfs f0, 0x88(r27)
    stw r0, 0x98(r27)
    stw r0, 0x94(r27)
    stw r0, 0x90(r27)
    lbz r0, 0xb0(r27)
    rlwimi r0, r3, 7, 24, 24
    stb r0, 0xb0(r27)
    lwz r3, 0x4(r4)
    cmpwi r3, 0x0
    blt L_00004B7C
    cmpwi r3, 0x20d
    bne L_00004B48
    mr r4, r27
    addi r6, r27, 0x40
    li r5, 0x0
    li r7, 0x1002
    bl fn_80067D2C
    sth r3, 0xdc(r27)
    b L_00004B6C
    L_00004B48:
    mr r4, r27
    addi r6, r27, 0x40
    li r5, 0x0
    li r7, 0x19ff
    bl fn_80067D2C
    sth r3, 0xdc(r27)
    lhz r0, 0xc8(r27)
    ori r0, r0, 0x2000
    sth r0, 0xc8(r27)
    L_00004B6C:
    lis r3, fn_18_5E3C@ha
    addi r0, r3, fn_18_5E3C@l
    stw r0, 0x28(r27)
    b L_00004B84
    L_00004B7C:
    li r0, -0x1
    sth r0, 0xdc(r27)
    L_00004B84:
    lis r3, fn_18_5DF4@ha
    li r0, 0x11
    addi r3, r3, fn_18_5DF4@l
    stw r3, 0xc4(r27)
    stb r0, 0xcc(r27)
    L_00004B98:
    cmplwi r27, 0x0
    beq L_00004C1C
    li r0, 0x2
    lis r3, lbl_18_bss_268@ha
    stb r0, 0xac(r27)
    addi r4, r3, lbl_18_bss_268@l
    mr r3, r27
    lwz r4, 0x0(r4)
    lwz r0, 0x4(r4)
    clrlwi r4, r0, 16
    bl fn_8001F4C0
    lis r3, lbl_18_bss_268@ha
    lis r5, fn_18_52D8@ha
    lwz r7, lbl_18_bss_268@l(r3)
    addi r6, r5, fn_18_52D8@l
    lis r3, fn_18_541C@ha
    lis r4, fn_18_55C4@ha
    lwz r7, 0x8(r7)
    addi r0, r3, fn_18_541C@l
    li r5, 0x1
    addi r4, r4, fn_18_55C4@l
    sth r7, 0xe4(r27)
    stw r6, 0xc4(r27)
    lwz r3, 0x10(r31)
    stw r3, 0x100(r27)
    stw r31, 0x104(r27)
    stb r30, 0x108(r27)
    stb r29, 0x109(r27)
    sth r28, 0x10a(r27)
    stfs f31, 0x10c(r27)
    stb r5, 0x118(r27)
    stw r4, 0x20(r27)
    stw r0, 0x2c(r27)
    L_00004C1C:
    psq_l f31, 0x28(r1), 0, 0
    lfd f31, 0x20(r1)
    lmw r26, 0x8(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}
