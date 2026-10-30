#include "types.h"

extern void fn_800284DC();
extern void fn_8003D75C();
extern void fn_8005E564();
extern void fn_800D22B4();
extern void fn_800D2698();
extern void fn_800D2D78();
extern void fn_800D31D8();
extern void fn_800D335C();
extern u8 lbl_15_rodata_130[];
extern u8 lbl_15_rodata_148[];
extern u8 lbl_15_rodata_1B4[];
extern u8 lbl_15_rodata_1B8[];
extern u8 lbl_15_rodata_1C0[];
extern u8 lbl_15_rodata_1DC[];
extern u8 lbl_15_rodata_A8[];
extern u8 lbl_15_rodata_C0[];
extern u8 lbl_15_rodata_D8[];
extern u8 lbl_15_rodata_EC[];
extern u8 lbl_15_rodata_F4[];
extern u8 lbl_15_rodata_F8[];
extern u8 lbl_80386170[];

asm void fn_15_4DDC(void) {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stw r31, 0x9c(r1)
    stw r30, 0x98(r1)
    stw r29, 0x94(r1)
    mr r29, r3
    lwz r31, 0x10(r3)
    lwz r3, 0x10(r31)
    lwz r30, 0x10(r3)
    lbz r0, 0x12d(r30)
    cmplwi r0, 0x0
    beq L_00004E28
    lha r0, 0xde(r31)
    cmpwi r0, 0x0
    ble L_00004E28
    li r0, 0x1e
    stb r0, 0xcc(r29)
    b L_00004E30
    L_00004E28:
    li r0, 0x10
    stb r0, 0xcc(r29)
    L_00004E30:
    mr r3, r29
    bl fn_8003D75C
    lbz r0, 0x109(r31)
    cmplwi r0, 0x1
    bne L_00004FE4
    lis r4, lbl_15_rodata_1B4@ha
    lis r3, lbl_15_rodata_1C0@ha
    addi r5, r4, lbl_15_rodata_1B4@l
    lwz r6, 0x100(r29)
    lwz r0, 0x104(r29)
    addi r4, r3, lbl_15_rodata_1C0@l
    lfs f1, 0x0(r5)
    addi r3, r1, 0x58
    stw r6, 0x58(r1)
    lfs f2, 0x0(r4)
    stw r0, 0x5c(r1)
    bl fn_800D22B4
    lis r4, lbl_15_rodata_130@ha
    addi r3, r29, 0x100
    addi r5, r4, lbl_15_rodata_130@l
    li r4, 0x0
    lfs f1, 0x0(r5)
    bl fn_800D31D8
    lis r4, lbl_15_rodata_1B4@ha
    lis r3, lbl_15_rodata_1C0@ha
    addi r5, r4, lbl_15_rodata_1B4@l
    lwz r6, 0x108(r29)
    lwz r0, 0x10c(r29)
    addi r4, r3, lbl_15_rodata_1C0@l
    lfs f1, 0x0(r5)
    addi r3, r1, 0x50
    stw r6, 0x50(r1)
    lfs f2, 0x0(r4)
    stw r0, 0x54(r1)
    bl fn_800D22B4
    lis r4, lbl_15_rodata_130@ha
    addi r3, r29, 0x108
    addi r5, r4, lbl_15_rodata_130@l
    li r4, 0x0
    lfs f1, 0x0(r5)
    bl fn_800D31D8
    lfs f0, 0x70(r29)
    lis r3, lbl_15_rodata_148@ha
    addi r5, r3, lbl_15_rodata_148@l
    lis r3, lbl_15_rodata_F8@ha
    stfs f0, 0x84(r1)
    addi r4, r3, lbl_15_rodata_F8@l
    lfs f0, 0x0(r5)
    addi r3, r1, 0x48
    lfs f2, 0x74(r29)
    addi r7, r1, 0x84
    lfs f1, 0x0(r4)
    li r4, 0x0
    stfs f2, 0x88(r1)
    li r5, 0x0
    li r6, 0xc0
    li r8, 0x0
    lfs f2, 0x78(r29)
    li r9, 0x0
    li r10, 0x1
    fsubs f0, f2, f0
    stfs f0, 0x8c(r1)
    bl fn_800D335C
    lis r3, lbl_15_rodata_A8@ha
    lis r4, lbl_15_rodata_D8@ha
    addi r9, r3, lbl_15_rodata_A8@l
    li r10, 0x1
    lwz r8, 0x0(r9)
    addi r6, r4, lbl_15_rodata_D8@l
    lwz r7, 0x4(r9)
    lis r3, lbl_15_rodata_EC@ha
    lwz r0, 0x8(r9)
    addi r5, r3, lbl_15_rodata_EC@l
    stw r8, 0x78(r1)
    lis r3, lbl_80386170@ha
    lfs f2, 0x0(r6)
    addi r4, r3, lbl_80386170@l
    stw r7, 0x7c(r1)
    addi r3, r1, 0x40
    lfs f1, 0x0(r5)
    addi r7, r31, 0x70
    stw r0, 0x80(r1)
    li r5, 0x0
    li r6, 0xd2
    li r8, 0x0
    lfs f0, 0x40(r31)
    li r9, 0x0
    fmuls f0, f0, f2
    stfs f0, 0x78(r1)
    lfs f0, 0x44(r31)
    fmuls f0, f0, f2
    stfs f0, 0x7c(r1)
    lfs f0, 0x48(r31)
    fmuls f0, f0, f2
    stfs f0, 0x80(r1)
    bl fn_800D335C
    lis r4, lbl_80386170@ha
    addi r3, r1, 0x38
    addi r6, r4, lbl_80386170@l
    addi r4, r1, 0x78
    lwz r7, 0x0(r6)
    li r5, 0x0
    lwz r0, 0x4(r6)
    li r6, 0x0
    stw r7, 0x38(r1)
    stw r0, 0x3c(r1)
    bl fn_800D2698
    li r0, 0x0
    stb r0, 0x109(r31)
    L_00004FE4:
    lbz r0, 0x10a(r31)
    cmplwi r0, 0x1
    bne L_00005010
    lwz r3, 0x10(r29)
    addi r4, r29, 0x70
    li r5, 0x14
    lwz r3, 0x10(r3)
    lwz r3, 0x10(r3)
    bl fn_8005E564
    li r0, 0x0
    stb r0, 0x10a(r31)
    L_00005010:
    lbz r0, 0x107(r31)
    cmplwi r0, 0x1
    bne L_00005094
    lbz r0, 0x104(r31)
    cmplwi r0, 0x4
    bge L_0000503C
    lis r3, lbl_15_rodata_F4@ha
    lfs f1, 0xdc(r30)
    lfs f0, lbl_15_rodata_F4@l(r3)
    fsubs f1, f1, f0
    b L_0000504C
    L_0000503C:
    lis r3, lbl_15_rodata_F4@ha
    lfs f0, 0xdc(r30)
    lfs f1, lbl_15_rodata_F4@l(r3)
    fadds f1, f1, f0
    L_0000504C:
    lfs f0, 0x70(r29)
    mr r3, r29
    lfs f2, 0xe0(r30)
    addi r4, r29, 0x70
    fsubs f0, f1, f0
    lfs f1, 0xe4(r30)
    addi r5, r1, 0x6c
    li r6, 0x79
    stfs f0, 0x6c(r1)
    lfs f0, 0x74(r29)
    fsubs f0, f2, f0
    stfs f0, 0x70(r1)
    lfs f0, 0x78(r29)
    fsubs f0, f1, f0
    stfs f0, 0x74(r1)
    bl fn_800284DC
    li r0, 0x0
    stb r0, 0x107(r31)
    L_00005094:
    lbz r0, 0x108(r31)
    cmplwi r0, 0x1
    bne L_0000515C
    lis r3, lbl_15_rodata_C0@ha
    lis r4, lbl_15_rodata_1B8@ha
    addi r5, r3, lbl_15_rodata_C0@l
    lfs f0, lbl_15_rodata_1B8@l(r4)
    lfs f2, 0x0(r5)
    lis r3, lbl_15_rodata_EC@ha
    lfs f1, lbl_15_rodata_EC@l(r3)
    mr r5, r29
    stfs f2, 0x60(r1)
    addi r3, r1, 0x30
    addi r4, r29, 0x100
    addi r7, r1, 0x60
    stfs f2, 0x64(r1)
    li r6, 0xcf
    li r8, 0x0
    li r9, 0x0
    stfs f0, 0x68(r1)
    li r10, 0x1
    bl fn_800D335C
    lwz r5, 0x100(r29)
    addi r3, r1, 0x28
    lwz r0, 0x104(r29)
    addi r4, r29, 0x70
    stw r5, 0x28(r1)
    stw r0, 0x2c(r1)
    bl fn_800D2D78
    lis r3, lbl_15_rodata_1DC@ha
    mr r5, r29
    addi r4, r3, lbl_15_rodata_1DC@l
    addi r3, r1, 0x20
    lfs f1, 0x0(r4)
    addi r4, r29, 0x108
    addi r7, r1, 0x60
    li r6, 0x91
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lwz r5, 0x108(r29)
    addi r3, r1, 0x18
    lwz r0, 0x10c(r29)
    addi r4, r29, 0x70
    stw r5, 0x18(r1)
    stw r0, 0x1c(r1)
    bl fn_800D2D78
    li r0, 0x0
    stb r0, 0x108(r31)
    L_0000515C:
    lbz r0, 0x108(r31)
    cmplwi r0, 0x2
    bne L_00005200
    lis r4, lbl_15_rodata_1B4@ha
    lis r3, lbl_15_rodata_1C0@ha
    addi r5, r4, lbl_15_rodata_1B4@l
    lwz r6, 0x100(r29)
    lwz r0, 0x104(r29)
    addi r4, r3, lbl_15_rodata_1C0@l
    lfs f1, 0x0(r5)
    addi r3, r1, 0x10
    stw r6, 0x10(r1)
    lfs f2, 0x0(r4)
    stw r0, 0x14(r1)
    bl fn_800D22B4
    lis r4, lbl_15_rodata_130@ha
    addi r3, r29, 0x100
    addi r5, r4, lbl_15_rodata_130@l
    li r4, 0x0
    lfs f1, 0x0(r5)
    bl fn_800D31D8
    lis r4, lbl_15_rodata_1B4@ha
    lis r3, lbl_15_rodata_1C0@ha
    addi r5, r4, lbl_15_rodata_1B4@l
    lwz r6, 0x108(r29)
    lwz r0, 0x10c(r29)
    addi r4, r3, lbl_15_rodata_1C0@l
    lfs f1, 0x0(r5)
    addi r3, r1, 0x8
    stw r6, 0x8(r1)
    lfs f2, 0x0(r4)
    stw r0, 0xc(r1)
    bl fn_800D22B4
    lis r4, lbl_15_rodata_130@ha
    addi r3, r29, 0x108
    addi r5, r4, lbl_15_rodata_130@l
    li r4, 0x0
    lfs f1, 0x0(r5)
    bl fn_800D31D8
    li r0, 0x0
    stb r0, 0x108(r31)
    L_00005200:
    lwz r0, 0xa4(r1)
    lwz r31, 0x9c(r1)
    lwz r30, 0x98(r1)
    lwz r29, 0x94(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}
