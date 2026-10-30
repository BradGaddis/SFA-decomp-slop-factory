#include "types.h"

extern void fn_14_1E3C();
extern void fn_14_1EEC();
extern void fn_14_1F38();
extern void fn_14_2B1C();
extern void fn_14_2EA8();
extern void fn_14_306C();
extern void fn_14_310C();
extern void fn_14_318C();
extern void fn_14_33C8();
extern void fn_14_33E4();
extern void fn_8001F4C0();
extern void fn_8002010C();
extern void fn_8003CFD0();
extern void fn_8003D1D4();
extern void fn_80094D18();
extern void fn_800950A4();
extern void fn_800D2EF8();
extern void fn_800D335C();
extern void fn_8015FFD4();
extern u8 lbl_14_data_2BC[];
extern u8 lbl_14_data_C8[];
extern u8 lbl_14_rodata_114[];
extern u8 lbl_14_rodata_118[];
extern u8 lbl_14_rodata_11C[];
extern u8 lbl_14_rodata_120[];
extern u8 lbl_14_rodata_124[];
extern u8 lbl_14_rodata_128[];
extern u8 lbl_14_rodata_12C[];
extern u8 lbl_14_rodata_88[];
extern u8 lbl_14_rodata_A8[];
extern u8 lbl_14_rodata_BC[];
extern u8 lbl_80230734[];
extern u8 lbl_80232E38[];
extern u8 lbl_802B2900[];

asm void fn_14_19D8(void) {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    lis r5, lbl_802B2900@ha
    li r6, 0x180
    stw r0, 0x44(r1)
    stmw r26, 0x28(r1)
    mr r29, r3
    addi r3, r5, lbl_802B2900@l
    mr r30, r4
    mr r4, r29
    li r5, -0x1
    bl fn_8003D1D4
    mr. r29, r3
    beq L_00001E28
    mr r31, r29
    li r3, 0x640
    bl fn_8015FFD4
    stw r3, 0x13c(r31)
    li r3, 0x640
    bl fn_8015FFD4
    stw r3, 0x140(r31)
    lwz r0, 0x13c(r31)
    cmplwi r0, 0x0
    beq L_00001E18
    lwz r0, 0x140(r31)
    cmplwi r0, 0x0
    beq L_00001E18
    mr r3, r29
    li r4, 0x4
    li r5, 0x0
    bl fn_8002010C
    mr r3, r31
    li r4, 0xdac
    bl fn_8001F4C0
    li r0, 0xb
    lis r3, lbl_14_rodata_A8@ha
    sth r0, 0xe4(r31)
    li r4, 0x0
    li r0, 0x1
    lfs f0, lbl_14_rodata_A8@l(r3)
    stb r4, 0xac(r31)
    stb r30, 0x100(r31)
    stb r0, 0x101(r31)
    stb r4, 0x102(r31)
    stb r4, 0x103(r31)
    stfs f0, 0x104(r31)
    stb r4, 0x109(r31)
    stb r4, 0x10a(r31)
    stb r4, 0x10b(r31)
    stw r4, 0x164(r31)
    lwz r3, 0x164(r31)
    cmplwi r3, 0x0
    beq L_00001AB4
    lwz r0, 0x0(r3)
    b L_00001AB8
    L_00001AB4:
    li r0, -0x1
    L_00001AB8:
    cmpwi r30, 0x0
    stw r0, 0x168(r31)
    bne L_00001B44
    li r0, 0x5e4
    lis r4, lbl_80232E38+0x1098@ha
    stw r0, 0xa8(r31)
    lis r3, lbl_80230734+0xE0@ha
    addi r6, r4, lbl_80232E38+0x1098@l
    lwz r4, 0x13c(r31)
    addi r5, r3, lbl_80230734+0xE0@l
    addi r3, r31, 0x118
    bl fn_800950A4
    lwz r5, 0x10(r29)
    lis r3, lbl_14_rodata_A8@ha
    addi r4, r3, lbl_14_rodata_A8@l
    lis r3, lbl_14_data_C8@ha
    lha r6, 0xc4(r5)
    li r5, 0x1
    lfs f0, 0x0(r4)
    addi r0, r3, lbl_14_data_C8@l
    stb r5, 0x10f(r31)
    mulli r4, r6, 0xc
    addi r3, r31, 0x118
    sth r6, 0x10c(r31)
    add r4, r0, r4
    stb r5, 0x10e(r31)
    stfs f0, 0x114(r31)
    lbz r0, 0x10f(r31)
    slwi r0, r0, 2
    lwzx r0, r4, r0
    stw r0, 0x110(r31)
    lwz r4, 0x110(r31)
    lha r4, 0x0(r4)
    bl fn_80094D18
    b L_00001BC4
    L_00001B44:
    li r0, 0x5e6
    lis r4, lbl_80232E38+0x1194@ha
    stw r0, 0xa8(r31)
    lis r3, lbl_80230734+0x104@ha
    addi r6, r4, lbl_80232E38+0x1194@l
    lwz r4, 0x13c(r31)
    addi r5, r3, lbl_80230734+0x104@l
    addi r3, r31, 0x118
    bl fn_800950A4
    lwz r5, 0x10(r29)
    lis r3, lbl_14_rodata_A8@ha
    addi r4, r3, lbl_14_rodata_A8@l
    lis r3, lbl_14_data_C8@ha
    lha r6, 0xc4(r5)
    li r0, 0x2
    li r5, 0x1
    lfs f0, 0x0(r4)
    stb r0, 0x10f(r31)
    mulli r4, r6, 0xc
    addi r0, r3, lbl_14_data_C8@l
    sth r6, 0x10c(r31)
    addi r3, r31, 0x118
    add r4, r0, r4
    stb r5, 0x10e(r31)
    stfs f0, 0x114(r31)
    lbz r0, 0x10f(r31)
    slwi r0, r0, 2
    lwzx r0, r4, r0
    stw r0, 0x110(r31)
    lwz r4, 0x110(r31)
    lha r4, 0x0(r4)
    bl fn_80094D18
    L_00001BC4:
    lis r4, lbl_14_rodata_88@ha
    lwzu r7, lbl_14_rodata_88@l(r4)
    lis r3, lbl_14_rodata_BC@ha
    mr r5, r29
    lwz r8, 0x4(r4)
    addi r6, r3, lbl_14_rodata_BC@l
    lwz r0, 0x8(r4)
    addi r3, r1, 0x10
    stw r7, 0x18(r1)
    addi r4, r31, 0x144
    lfs f1, 0x0(r6)
    addi r7, r1, 0x18
    stw r8, 0x1c(r1)
    li r6, 0x111
    li r8, 0x0
    li r9, 0x0
    stw r0, 0x20(r1)
    li r10, 0x1
    bl fn_800D335C
    lwz r5, 0x144(r31)
    addi r3, r1, 0x8
    lwz r0, 0x148(r31)
    addi r4, r31, 0x40
    stw r5, 0x8(r1)
    stw r0, 0xc(r1)
    bl fn_800D2EF8
    lis r3, lbl_14_rodata_A8@ha
    lis r7, fn_14_2B1C@ha
    addi r5, r3, lbl_14_rodata_A8@l
    lis r6, fn_14_1F38@ha
    lfs f0, 0x0(r5)
    lis r4, lbl_14_rodata_114@ha
    addi r5, r4, lbl_14_rodata_114@l
    lis r3, lbl_14_rodata_118@ha
    stfs f0, 0x16c(r31)
    addi r4, r3, lbl_14_rodata_118@l
    lfs f0, 0x0(r5)
    lis r3, lbl_14_rodata_11C@ha
    lfs f1, 0x0(r4)
    lis r4, fn_14_1E3C@ha
    stfs f0, 0x170(r31)
    addi r0, r4, fn_14_1E3C@l
    lfs f0, lbl_14_rodata_11C@l(r3)
    lis r3, lbl_802B2900@ha
    stfs f1, 0x174(r31)
    addi r8, r7, fn_14_2B1C@l
    lis r5, fn_14_1EEC@ha
    addi r6, r6, fn_14_1F38@l
    stfs f0, 0x178(r31)
    addi r7, r5, fn_14_1EEC@l
    addi r3, r3, lbl_802B2900@l
    mr r4, r29
    stw r8, 0x20(r29)
    li r5, -0x1
    stw r6, 0x24(r29)
    li r6, 0x120
    stw r7, 0x2c(r29)
    stw r0, 0x28(r29)
    bl fn_8003D1D4
    mr. r31, r3
    beq L_00001D60
    li r4, 0x4
    li r5, 0xa0
    bl fn_8002010C
    li r0, 0x0
    sth r0, 0xe4(r31)
    lwz r3, 0x10(r31)
    lbz r0, 0x100(r3)
    cmplwi r0, 0x0
    beq L_00001D08
    lis r3, lbl_14_rodata_120@ha
    lis r4, lbl_14_rodata_124@ha
    addi r5, r3, lbl_14_rodata_120@l
    lfs f1, lbl_14_rodata_124@l(r4)
    lfs f0, 0x0(r5)
    lis r3, lbl_14_rodata_128@ha
    stfs f0, 0x80(r31)
    lfs f0, lbl_14_rodata_128@l(r3)
    stfs f1, 0x84(r31)
    stfs f0, 0x88(r31)
    b L_00001D30
    L_00001D08:
    lis r3, lbl_14_rodata_12C@ha
    lis r4, lbl_14_rodata_124@ha
    addi r5, r3, lbl_14_rodata_12C@l
    lfs f1, lbl_14_rodata_124@l(r4)
    lfs f0, 0x0(r5)
    lis r3, lbl_14_rodata_128@ha
    stfs f0, 0x80(r31)
    lfs f0, lbl_14_rodata_128@l(r3)
    stfs f1, 0x84(r31)
    stfs f0, 0x88(r31)
    L_00001D30:
    lis r4, fn_14_2EA8@ha
    lis r3, fn_14_318C@ha
    addi r0, r4, fn_14_2EA8@l
    lis r4, fn_14_310C@ha
    stw r0, 0xc4(r31)
    addi r0, r3, fn_14_318C@l
    lis r3, fn_14_306C@ha
    addi r4, r4, fn_14_310C@l
    stw r0, 0x20(r31)
    addi r0, r3, fn_14_306C@l
    stw r4, 0x24(r31)
    stw r0, 0x2c(r31)
    L_00001D60:
    mulli r5, r30, 0x78
    lis r4, lbl_14_data_2BC@ha
    lis r3, lbl_802B2900@ha
    addi r0, r4, lbl_14_data_2BC@l
    add r27, r0, r5
    addi r28, r3, lbl_802B2900@l
    li r26, 0x0
    L_00001D7C:
    mr r3, r28
    mr r4, r29
    li r5, -0x1
    li r6, 0x110
    bl fn_8003D1D4
    mr. r31, r3
    beq L_00001E04
    lha r5, 0x0(r27)
    li r4, 0x4
    bl fn_8002010C
    li r6, 0x0
    lis r3, fn_14_33E4@ha
    sth r6, 0xe4(r31)
    lis r4, fn_14_33C8@ha
    addi r5, r4, fn_14_33C8@l
    addi r0, r3, fn_14_33E4@l
    stw r6, 0xa8(r31)
    li r4, 0x7
    lha r3, 0x4(r27)
    stw r3, 0x90(r31)
    lha r3, 0x6(r27)
    stw r3, 0x94(r31)
    lha r3, 0x8(r27)
    stw r3, 0x98(r31)
    stw r5, 0xc4(r31)
    stb r4, 0xcc(r31)
    stw r30, 0x100(r31)
    stw r26, 0x104(r31)
    stw r6, 0x20(r31)
    stw r0, 0x24(r31)
    stw r6, 0x2c(r31)
    lhz r0, 0x6(r31)
    rlwinm r0, r0, 0, 16, 30
    sth r0, 0x6(r31)
    L_00001E04:
    addi r26, r26, 0x1
    addi r27, r27, 0xa
    cmpwi r26, 0xc
    blt L_00001D7C
    b L_00001E28
    L_00001E18:
    lis r3, lbl_802B2900@ha
    mr r4, r29
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    L_00001E28:
    lmw r26, 0x28(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}
