#include "types.h"

extern void fn_14_13E8();
extern void fn_14_1434();
extern void fn_14_19D8();
extern void fn_14_35A4();
extern void fn_14_35BC();
extern void fn_14_360C();
extern void fn_14_3670();
extern void fn_8002010C();
extern void fn_8003CE84();
extern void fn_8003CFD0();
extern void fn_8003D1D4();
extern void fn_80067D2C();
extern void fn_80094D18();
extern void fn_800950A4();
extern void fn_800D2EF8();
extern void fn_800D335C();
extern u8 lbl_14_data_19C[];
extern u8 lbl_14_data_C8[];
extern u8 lbl_14_rodata_104[];
extern u8 lbl_14_rodata_108[];
extern u8 lbl_14_rodata_70[];
extern u8 lbl_14_rodata_A8[];
extern u8 lbl_14_rodata_BC[];
extern u8 lbl_80232E38[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385418[];

asm void fn_14_1060(void) {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    lis r4, lbl_802B2900@ha
    li r5, -0x1
    stw r0, 0x44(r1)
    li r6, 0x270
    stmw r26, 0x28(r1)
    mr r26, r3
    addi r3, r4, lbl_802B2900@l
    mr r4, r26
    bl fn_8003D1D4
    mr. r26, r3
    beq L_000013D4
    lis r3, lbl_802B2900@ha
    mr r4, r26
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x188
    bl fn_8003D1D4
    mr. r27, r3
    beq L_000013B4
    mr r3, r26
    li r4, 0x1
    li r5, 0x0
    bl fn_8002010C
    li r0, 0x0
    lis r4, lbl_80385418+0x10@ha
    stw r0, 0xa8(r26)
    addi r5, r4, lbl_80385418+0x10@l
    lis r3, lbl_80232E38+0xFD8@ha
    li r4, 0x1
    stb r0, 0xac(r26)
    addi r6, r3, lbl_80232E38+0xFD8@l
    addi r3, r26, 0xd0
    lbz r0, 0xb0(r26)
    rlwimi r0, r4, 7, 24, 24
    stb r0, 0xb0(r26)
    stw r27, 0xc0(r26)
    lwz r4, 0xc0(r26)
    addi r4, r4, 0x38
    bl fn_800950A4
    li r4, 0x0
    lis r3, lbl_14_rodata_A8@ha
    stb r4, 0xc7(r26)
    addi r5, r3, lbl_14_rodata_A8@l
    lis r3, lbl_14_data_C8@ha
    li r0, 0x1
    sth r4, 0xc4(r26)
    addi r4, r3, lbl_14_data_C8@l
    lfs f0, 0x0(r5)
    addi r3, r26, 0xd0
    stb r0, 0xc6(r26)
    stfs f0, 0xcc(r26)
    lbz r0, 0xc7(r26)
    slwi r0, r0, 2
    lwzx r0, r4, r0
    stw r0, 0xc8(r26)
    lwz r4, 0xc8(r26)
    lha r4, 0x0(r4)
    bl fn_80094D18
    li r7, 0x1
    lis r3, lbl_802B2900@ha
    stb r7, 0x246(r26)
    li r0, 0x0
    addi r3, r3, lbl_802B2900@l
    mr r4, r26
    stb r7, 0x245(r26)
    li r5, -0x1
    li r6, 0x110
    stb r7, 0x244(r26)
    stw r0, 0x248(r26)
    stw r0, 0x24c(r26)
    stw r0, 0x250(r26)
    stw r0, 0x254(r26)
    stw r0, 0x258(r26)
    stw r0, 0x25c(r26)
    stw r0, 0x260(r26)
    stw r0, 0x264(r26)
    bl fn_8003D1D4
    mr. r28, r3
    beq L_00001380
    li r4, 0x4
    li r5, 0x0
    bl fn_8002010C
    li r0, 0x0
    mr r4, r28
    sth r0, 0xe4(r28)
    addi r6, r28, 0x40
    li r3, 0x1e6
    li r5, 0x0
    li r7, 0x1801
    bl fn_80067D2C
    sth r3, 0xdc(r28)
    lis r5, fn_14_35A4@ha
    lis r4, lbl_14_rodata_70@ha
    lis r3, lbl_14_rodata_BC@ha
    lhz r0, 0xc8(r28)
    addi r6, r5, fn_14_35A4@l
    addi r27, r4, lbl_14_rodata_70@l
    lfs f1, lbl_14_rodata_BC@l(r3)
    ori r5, r0, 0x2000
    li r0, 0x7
    sth r5, 0xc8(r28)
    mr r5, r28
    addi r3, r1, 0x8
    addi r4, r28, 0x100
    stw r6, 0xc4(r28)
    addi r7, r1, 0x18
    li r6, 0x111
    li r8, 0x0
    stb r0, 0xcc(r28)
    li r9, 0x0
    li r10, 0x1
    lwz r12, 0x0(r27)
    lwz r11, 0x4(r27)
    lwz r0, 0x8(r27)
    stw r12, 0x18(r1)
    stw r11, 0x1c(r1)
    stw r0, 0x20(r1)
    bl fn_800D335C
    lwz r5, 0x100(r28)
    addi r3, r1, 0x10
    lwz r0, 0x104(r28)
    addi r4, r28, 0x40
    stw r5, 0x10(r1)
    stw r0, 0x14(r1)
    bl fn_800D2EF8
    lis r3, fn_14_360C@ha
    li r29, 0x0
    addi r0, r3, fn_14_360C@l
    lis r4, fn_14_35BC@ha
    stw r0, 0x24(r28)
    lis r3, lbl_14_data_19C@ha
    addi r27, r3, lbl_14_data_19C@l
    addi r0, r4, fn_14_35BC@l
    stw r29, 0x2c(r28)
    lis r3, lbl_802B2900@ha
    addi r30, r3, lbl_802B2900@l
    stw r0, 0x28(r28)
    lhz r0, 0x6(r28)
    rlwinm r0, r0, 0, 16, 30
    sth r0, 0x6(r28)
    L_00001298:
    mr r3, r30
    mr r4, r28
    li r5, -0x1
    li r6, 0xd0
    bl fn_8003D1D4
    mr. r31, r3
    beq L_00001370
    li r4, 0x1
    li r5, 0x0
    bl fn_8002010C
    lwz r0, 0x0(r27)
    lis r3, lbl_14_rodata_104@ha
    addi r4, r3, lbl_14_rodata_104@l
    stw r0, 0xa8(r31)
    lis r3, lbl_14_rodata_108@ha
    lfs f1, 0x0(r4)
    li r4, 0x1
    lfs f2, 0x4(r27)
    li r0, 0x0
    lfs f0, lbl_14_rodata_108@l(r3)
    stfs f2, 0x80(r31)
    lfs f2, 0x8(r27)
    stfs f2, 0x84(r31)
    lfs f2, 0xc(r27)
    stfs f2, 0x88(r31)
    lfs f2, 0x84(r31)
    fsubs f1, f2, f1
    stfs f1, 0x84(r31)
    lfs f1, 0x88(r31)
    fsubs f0, f1, f0
    stfs f0, 0x88(r31)
    lha r3, 0x10(r27)
    stw r3, 0x90(r31)
    lha r3, 0x12(r27)
    stw r3, 0x94(r31)
    lha r3, 0x14(r27)
    stw r3, 0x98(r31)
    lbz r3, 0x16(r27)
    stb r3, 0xac(r31)
    lbz r3, 0xb0(r31)
    rlwimi r3, r4, 7, 24, 24
    stb r3, 0xb0(r31)
    stw r29, 0xc0(r31)
    stw r0, 0x20(r31)
    stw r0, 0x28(r31)
    lwz r0, 0xa8(r31)
    cmpwi r0, 0x15f2
    bne L_00001370
    lis r4, fn_14_3670@ha
    lis r3, lbl_14_rodata_A8@ha
    addi r0, r4, fn_14_3670@l
    lfs f0, lbl_14_rodata_A8@l(r3)
    stw r0, 0x20(r31)
    stfs f0, 0xc4(r31)
    L_00001370:
    addi r29, r29, 0x1
    addi r27, r27, 0x18
    cmpwi r29, 0xc
    blt L_00001298
    L_00001380:
    mr r3, r26
    li r4, 0x0
    bl fn_14_19D8
    mr r3, r26
    li r4, 0x1
    bl fn_14_19D8
    lis r4, fn_14_1434@ha
    lis r3, fn_14_13E8@ha
    addi r0, r4, fn_14_1434@l
    stw r0, 0x20(r26)
    addi r0, r3, fn_14_13E8@l
    stw r0, 0x2c(r26)
    b L_000013D4
    L_000013B4:
    lis r3, lbl_802B2900@ha
    mr r4, r26
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CE84
    lis r3, lbl_802B2900@ha
    mr r4, r26
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    L_000013D4:
    lmw r26, 0x28(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}
