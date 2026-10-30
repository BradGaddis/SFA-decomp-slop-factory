#include "types.h"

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
extern u8 lbl_18_data_4C0[];
extern u8 lbl_18_rodata_158[];
extern u8 lbl_18_rodata_74[];
extern u8 lbl_18_rodata_AC[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385B08[];

asm void fn_18_4C38(void) {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    stmw r25, 0x14(r1)
    mr r26, r3
    lwz r3, 0x100(r3)
    lbz r0, 0x108(r3)
    cmplwi r0, 0x0
    bne L_00004F28
    lwz r0, 0x34(r26)
    cmpwi r0, 0x1
    beq L_00004CD8
    bge L_00004F28
    cmpwi r0, 0x0
    bge L_00004C80
    b L_00004F28
    L_00004C80:
    lbz r0, 0x109(r3)
    cmplwi r0, 0x0
    beq L_00004F28
    lis r3, lbl_18_data_4C0@ha
    lbz r4, 0x105(r26)
    addi r3, r3, lbl_18_data_4C0@l
    lis r0, 0x4330
    lbzx r4, r3, r4
    lis r3, lbl_18_rodata_158@ha
    lis r5, lbl_18_rodata_AC@ha
    stw r0, 0x8(r1)
    lfd f1, lbl_18_rodata_158@l(r3)
    stw r4, 0xc(r1)
    lfs f2, lbl_18_rodata_AC@l(r5)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    stfs f0, 0x110(r26)
    lwz r3, 0x34(r26)
    addi r0, r3, 0x1
    stw r0, 0x34(r26)
    b L_00004F28
    L_00004CD8:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_18_rodata_74@ha
    lfs f2, 0x110(r26)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_18_rodata_74@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x110(r26)
    lfs f1, 0x110(r26)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00004F28
    lwz r3, 0x100(r26)
    li r0, 0x1
    lbz r27, 0x105(r26)
    lwz r3, 0x114(r3)
    slw r0, r0, r27
    and. r0, r3, r0
    beq L_00004F20
    lbz r25, 0x104(r26)
    li r28, 0x0
    lfs f31, 0x10c(r26)
    cmpwi r25, 0x13
    lha r29, 0x108(r26)
    lbz r30, 0x106(r26)
    lwz r31, 0x10(r26)
    bge L_00004E80
    lis r3, lbl_802B2900@ha
    mr r4, r26
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x120
    bl fn_8003D1D4
    mr. r28, r3
    beq L_00004E80
    li r4, 0x4
    li r5, 0x0
    bl fn_8002010C
    lis r4, fn_8003D75C@ha
    lis r3, fn_18_5DA8@ha
    addi r0, r4, fn_8003D75C@l
    cmpwi r25, 0x13
    stw r0, 0x24(r28)
    addi r0, r3, fn_18_5DA8@l
    stw r0, 0x2c(r28)
    bge L_00004E80
    mulli r4, r25, 0x14
    lis r3, lbl_18_data_14@ha
    addi r0, r3, lbl_18_data_14@l
    add r4, r0, r4
    lwz r0, 0x0(r4)
    cmpwi r0, 0x0
    blt L_00004DB0
    stw r0, 0xa8(r28)
    b L_00004DC8
    L_00004DB0:
    li r0, 0x0
    stw r0, 0xa8(r28)
    stw r0, 0x2c(r28)
    lhz r0, 0x6(r28)
    rlwinm r0, r0, 0, 16, 30
    sth r0, 0x6(r28)
    L_00004DC8:
    lfs f0, 0x8(r4)
    li r0, 0x0
    li r3, 0x1
    stfs f0, 0x80(r28)
    lfs f0, 0xc(r4)
    stfs f0, 0x84(r28)
    lfs f0, 0x10(r4)
    stfs f0, 0x88(r28)
    stw r0, 0x98(r28)
    stw r0, 0x94(r28)
    stw r0, 0x90(r28)
    lbz r0, 0xb0(r28)
    rlwimi r0, r3, 7, 24, 24
    stb r0, 0xb0(r28)
    lwz r3, 0x4(r4)
    cmpwi r3, 0x0
    blt L_00004E64
    cmpwi r3, 0x20d
    bne L_00004E30
    mr r4, r28
    addi r6, r28, 0x40
    li r5, 0x0
    li r7, 0x1002
    bl fn_80067D2C
    sth r3, 0xdc(r28)
    b L_00004E54
    L_00004E30:
    mr r4, r28
    addi r6, r28, 0x40
    li r5, 0x0
    li r7, 0x19ff
    bl fn_80067D2C
    sth r3, 0xdc(r28)
    lhz r0, 0xc8(r28)
    ori r0, r0, 0x2000
    sth r0, 0xc8(r28)
    L_00004E54:
    lis r3, fn_18_5E3C@ha
    addi r0, r3, fn_18_5E3C@l
    stw r0, 0x28(r28)
    b L_00004E6C
    L_00004E64:
    li r0, -0x1
    sth r0, 0xdc(r28)
    L_00004E6C:
    lis r3, fn_18_5DF4@ha
    li r0, 0x11
    addi r3, r3, fn_18_5DF4@l
    stw r3, 0xc4(r28)
    stb r0, 0xcc(r28)
    L_00004E80:
    cmplwi r28, 0x0
    beq L_00004F04
    li r0, 0x2
    lis r3, lbl_18_bss_268@ha
    stb r0, 0xac(r28)
    addi r4, r3, lbl_18_bss_268@l
    mr r3, r28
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
    li r5, 0x0
    addi r4, r4, fn_18_55C4@l
    sth r7, 0xe4(r28)
    stw r6, 0xc4(r28)
    lwz r3, 0x10(r31)
    stw r3, 0x100(r28)
    stw r31, 0x104(r28)
    stb r27, 0x108(r28)
    stb r30, 0x109(r28)
    sth r29, 0x10a(r28)
    stfs f31, 0x10c(r28)
    stb r5, 0x118(r28)
    stw r4, 0x20(r28)
    stw r0, 0x2c(r28)
    L_00004F04:
    lwz r5, 0x100(r26)
    li r3, 0x1
    lbz r0, 0x105(r26)
    lwz r4, 0x114(r5)
    slw r0, r3, r0
    andc r0, r4, r0
    stw r0, 0x114(r5)
    L_00004F20:
    li r0, 0x0
    stw r0, 0x34(r26)
    L_00004F28:
    psq_l f31, 0x38(r1), 0, 0
    lfd f31, 0x30(r1)
    lmw r25, 0x14(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}
