#include "types.h"

extern void fn_15_22B4();
extern void fn_15_22BC();
extern void fn_15_22E8();
extern void fn_15_232C();
extern void fn_8002010C();
extern void fn_8003C8FC();
extern void fn_8003C92C();
extern void fn_8003C9A4();
extern void fn_8003D1D4();
extern void fn_8003D75C();
extern void fn_80067D2C();
extern void fn_800D1680();
extern void fn_800D214C();
extern void fn_800D2EF8();
extern void fn_800D335C();
extern void fn_800E88D4();
extern u8 jumptable_15_data_188[];
extern u8 lbl_15_rodata_100[];
extern u8 lbl_15_rodata_12C[];
extern u8 lbl_15_rodata_130[];
extern u8 lbl_15_rodata_140[];
extern u8 lbl_15_rodata_148[];
extern u8 lbl_15_rodata_14C[];
extern u8 lbl_15_rodata_150[];
extern u8 lbl_15_rodata_154[];
extern u8 lbl_15_rodata_158[];
extern u8 lbl_15_rodata_15C[];
extern u8 lbl_15_rodata_160[];
extern u8 lbl_15_rodata_164[];
extern u8 lbl_15_rodata_168[];
extern u8 lbl_15_rodata_16C[];
extern u8 lbl_15_rodata_170[];
extern u8 lbl_15_rodata_174[];
extern u8 lbl_15_rodata_178[];
extern u8 lbl_15_rodata_E0[];
extern u8 lbl_15_rodata_F8[];
extern u8 lbl_15_rodata_FC[];
extern u8 lbl_802B2900[];
extern u8 lbl_80386170[];

asm void fn_15_1ECC(void) {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    lis r5, lbl_802B2900@ha
    li r6, 0x140
    stw r0, 0x64(r1)
    stw r31, 0x5c(r1)
    stw r30, 0x58(r1)
    mr r30, r3
    addi r3, r5, lbl_802B2900@l
    li r5, -0x1
    stw r29, 0x54(r1)
    mr r29, r4
    mr r4, r30
    bl fn_8003D1D4
    mr. r30, r3
    beq L_00002298
    li r4, 0x4
    li r5, 0x0
    bl fn_8002010C
    subi r0, r29, 0x5
    li r3, 0x0
    cmplwi r0, 0x18
    sth r3, 0xe4(r30)
    bgt L_00001F44
    lis r3, jumptable_15_data_188@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_15_data_188@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    L_00001F44:
    lis r3, lbl_15_rodata_148@ha
    li r31, 0x1842
    addi r4, r3, lbl_15_rodata_148@l
    li r3, 0x247
    lfs f0, 0x0(r4)
    stfs f0, 0x124(r30)
    b L_00001F94
    lis r3, lbl_15_rodata_14C@ha
    li r31, 0x1843
    addi r4, r3, lbl_15_rodata_14C@l
    li r3, 0x248
    lfs f0, 0x0(r4)
    stfs f0, 0x124(r30)
    b L_00001F94
    lis r3, lbl_15_rodata_150@ha
    li r31, 0x1844
    addi r4, r3, lbl_15_rodata_150@l
    li r3, 0x249
    lfs f0, 0x0(r4)
    stfs f0, 0x124(r30)
    L_00001F94:
    mr r4, r30
    addi r6, r30, 0x40
    li r5, 0x0
    li r7, 0x1810
    bl fn_80067D2C
    sth r3, 0xdc(r30)
    lis r5, fn_15_22B4@ha
    addi r6, r5, fn_15_22B4@l
    lis r4, lbl_15_rodata_154@ha
    lhz r0, 0xc8(r30)
    lis r3, lbl_15_rodata_100@ha
    li r5, 0xc
    lfs f1, lbl_15_rodata_154@l(r4)
    ori r0, r0, 0x2000
    lfs f2, lbl_15_rodata_100@l(r3)
    sth r0, 0xc8(r30)
    li r0, 0x2
    stw r6, 0xc4(r30)
    stb r5, 0xcc(r30)
    stw r31, 0xa8(r30)
    stb r0, 0xac(r30)
    bl fn_8003C92C
    lis r3, lbl_15_rodata_130@ha
    xoris r8, r29, 0x8000
    lfs f0, lbl_15_rodata_130@l(r3)
    lis r0, 0x4330
    lis r3, lbl_15_rodata_E0@ha
    lis r5, lbl_15_rodata_158@ha
    fmuls f2, f0, f1
    lis r4, lbl_15_rodata_140@ha
    addi r9, r3, lbl_15_rodata_E0@l
    stw r8, 0x34(r1)
    addi r3, r4, lbl_15_rodata_140@l
    addi r12, r5, lbl_15_rodata_158@l
    lfs f0, 0x0(r3)
    lis r4, lbl_15_rodata_15C@ha
    addi r11, r4, lbl_15_rodata_15C@l
    lis r3, lbl_15_rodata_148@ha
    lis r5, lbl_15_rodata_160@ha
    lis r4, lbl_15_rodata_FC@ha
    addi r10, r3, lbl_15_rodata_148@l
    stw r0, 0x30(r1)
    addi r6, r4, lbl_15_rodata_FC@l
    lfs f3, 0x0(r12)
    stfs f2, 0x100(r30)
    fmuls f5, f0, f1
    lfd f4, 0x0(r9)
    addi r7, r5, lbl_15_rodata_160@l
    lis r3, lbl_15_rodata_164@ha
    stw r8, 0x3c(r1)
    addi r5, r3, lbl_15_rodata_164@l
    stw r0, 0x38(r1)
    lis r4, lbl_15_rodata_168@ha
    lfd f2, 0x30(r1)
    lis r3, lbl_15_rodata_100@ha
    stfs f3, 0x104(r30)
    lfs f6, 0x0(r11)
    fsubs f3, f2, f4
    lfd f0, 0x38(r1)
    stfs f6, 0x108(r30)
    fsubs f2, f0, f4
    lfs f4, 0x0(r10)
    lfs f0, 0x0(r7)
    stfs f5, 0x10c(r30)
    fmadds f4, f4, f3, f0
    lfs f3, 0x0(r6)
    lfs f0, 0x0(r5)
    fmadds f0, f3, f2, f0
    stfs f4, 0x110(r30)
    lfs f2, lbl_15_rodata_100@l(r3)
    stfs f0, 0x114(r30)
    stfs f1, 0x118(r30)
    lfs f1, lbl_15_rodata_168@l(r4)
    bl fn_8003C92C
    lis r3, lbl_15_rodata_16C@ha
    stfs f1, 0x11c(r30)
    lfs f0, lbl_15_rodata_16C@l(r3)
    stfs f0, 0x120(r30)
    bl fn_8003C8FC
    mr r31, r3
    li r3, 0x40
    li r4, 0x100
    bl fn_8003C9A4
    xoris r5, r29, 0x8000
    lis r0, 0x4330
    stw r5, 0x44(r1)
    mullw r9, r3, r31
    lis r4, lbl_15_rodata_E0@ha
    stw r0, 0x40(r1)
    lis r6, lbl_15_rodata_170@ha
    lfd f1, lbl_15_rodata_E0@l(r4)
    lis r3, lbl_15_rodata_12C@ha
    addi r7, r3, lbl_15_rodata_12C@l
    lfd f0, 0x40(r1)
    stw r0, 0x48(r1)
    addi r8, r6, lbl_15_rodata_170@l
    lis r4, lbl_15_rodata_174@ha
    fsubs f4, f0, f1
    stw r5, 0x4c(r1)
    lis r3, lbl_15_rodata_F8@ha
    addi r6, r4, lbl_15_rodata_174@l
    lfs f5, 0x0(r8)
    lfd f0, 0x48(r1)
    lfs f3, 0x0(r7)
    addi r5, r3, lbl_15_rodata_F8@l
    fsubs f1, f0, f1
    lfs f2, 0x0(r6)
    lfs f0, 0x0(r5)
    fmadds f3, f5, f4, f3
    stw r9, 0x134(r30)
    li r0, 0x0
    fmadds f0, f2, f1, f0
    stfs f3, 0x12c(r30)
    lis r3, 0x1
    subi r4, r3, 0x1
    stfs f0, 0x130(r30)
    li r3, 0x0
    stb r0, 0x138(r30)
    lfs f0, 0x100(r30)
    stfs f0, 0x80(r30)
    lfs f0, 0x104(r30)
    stfs f0, 0x84(r30)
    lfs f0, 0x108(r30)
    stfs f0, 0x88(r30)
    stw r0, 0x90(r30)
    bl fn_8003C9A4
    stw r3, 0x94(r30)
    li r0, 0x0
    lis r4, fn_15_232C@ha
    lis r3, fn_8003D75C@ha
    stw r0, 0x98(r30)
    addi r0, r4, fn_15_232C@l
    lis r4, fn_15_22E8@ha
    lis r5, fn_15_22BC@ha
    stw r0, 0x20(r30)
    addi r0, r3, fn_8003D75C@l
    addi r6, r4, fn_15_22E8@l
    lis r3, lbl_80386170@ha
    stw r0, 0x24(r30)
    addi r0, r5, fn_15_22BC@l
    addi r4, r3, lbl_80386170@l
    mr r5, r30
    stw r6, 0x2c(r30)
    addi r3, r1, 0x28
    li r6, 0xca
    li r7, 0x0
    stw r0, 0x28(r30)
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    lhz r0, 0x6(r30)
    ori r0, r0, 0x1
    sth r0, 0x6(r30)
    lfs f1, 0x124(r30)
    bl fn_800D335C
    lis r4, lbl_80386170@ha
    addi r3, r1, 0x20
    addi r6, r4, lbl_80386170@l
    addi r4, r30, 0x40
    lwz r5, 0x0(r6)
    lwz r0, 0x4(r6)
    stw r5, 0x20(r1)
    stw r0, 0x24(r1)
    bl fn_800D2EF8
    lis r4, lbl_80386170@ha
    addi r3, r1, 0x18
    addi r6, r4, lbl_80386170@l
    li r4, 0x0
    lwz r5, 0x0(r6)
    lwz r0, 0x4(r6)
    stw r5, 0x18(r1)
    stw r0, 0x1c(r1)
    bl fn_800D214C
    lis r3, lbl_80386170@ha
    lis r4, lbl_15_rodata_178@ha
    addi r7, r3, lbl_80386170@l
    addi r3, r1, 0x10
    lwz r6, 0x0(r7)
    addi r5, r4, lbl_15_rodata_178@l
    lwz r0, 0x4(r7)
    li r4, -0x1
    stw r6, 0x10(r1)
    lfs f1, 0x0(r5)
    stw r0, 0x14(r1)
    bl fn_800D1680
    lis r4, lbl_80386170@ha
    addi r3, r1, 0x8
    addi r5, r4, lbl_80386170@l
    lwz r4, 0x0(r5)
    lwz r0, 0x4(r5)
    stw r4, 0x8(r1)
    stw r0, 0xc(r1)
    bl fn_800E88D4
    L_00002298:
    lwz r0, 0x64(r1)
    lwz r31, 0x5c(r1)
    lwz r30, 0x58(r1)
    lwz r29, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}
