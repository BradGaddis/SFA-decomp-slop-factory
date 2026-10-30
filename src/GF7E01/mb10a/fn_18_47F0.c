#include "types.h"

extern void fn_8003C370();
extern u8 lbl_18_rodata_148[];
extern u8 lbl_18_rodata_14C[];
extern u8 lbl_18_rodata_150[];
extern u8 lbl_18_rodata_70[];
extern u8 lbl_18_rodata_74[];
extern u8 lbl_18_rodata_B8[];
extern u8 lbl_80385AF4[];

asm void fn_18_47F0(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r6, lbl_18_rodata_148@ha
    lis r5, lbl_18_rodata_14C@ha
    stw r0, 0x24(r1)
    lis r4, lbl_18_rodata_70@ha
    lis r7, lbl_18_rodata_74@ha
    lfs f2, lbl_18_rodata_148@l(r6)
    stw r31, 0x1c(r1)
    mr r31, r3
    lfs f3, lbl_18_rodata_14C@l(r5)
    lwz r3, 0x10(r3)
    lfs f0, 0x100(r31)
    lfs f1, 0x100(r3)
    lfs f4, lbl_18_rodata_70@l(r4)
    fsubs f5, f1, f0
    lfs f1, lbl_18_rodata_74@l(r7)
    bl fn_8003C370
    stfs f1, 0x104(r31)
    lis r3, 0x6666
    lis r5, lbl_18_rodata_74@ha
    lis r4, lbl_80385AF4@ha
    lfs f1, 0x100(r31)
    addi r3, r3, 0x6667
    lfs f0, 0x104(r31)
    lfs f6, lbl_18_rodata_74@l(r5)
    li r5, 0x18
    fadds f0, f1, f0
    stfs f0, 0x100(r31)
    lwz r0, lbl_80385AF4@l(r4)
    slwi r0, r0, 2
    mulhw r0, r3, r0
    srawi r0, r0, 1
    srwi r3, r0, 31
    add r0, r0, r3
    cmpwi r0, 0x18
    bgt L_00004888
    mr r5, r0
    L_00004888:
    lbz r0, 0x108(r31)
    mr r6, r31
    lfs f0, 0x104(r31)
    slwi r0, r0, 2
    add r3, r31, r0
    stfs f0, 0x10c(r3)
    lbz r3, 0x108(r31)
    addi r0, r3, 0x1
    stb r0, 0x108(r31)
    lbz r0, 0x108(r31)
    cmpw r0, r5
    blt L_000048C0
    li r0, 0x0
    stb r0, 0x108(r31)
    L_000048C0:
    cmpwi r5, 0x0
    li r4, 0x0
    ble L_00004964
    cmpwi r5, 0x8
    subi r3, r5, 0x8
    ble L_0000493C
    addi r0, r3, 0x7
    mr r7, r6
    srwi r0, r0, 3
    mtctr r0
    cmpwi r3, 0x0
    ble L_0000493C
    L_000048F0:
    lfs f1, 0x10c(r7)
    addi r4, r4, 0x8
    lfs f0, 0x110(r7)
    fadds f6, f6, f1
    lfs f5, 0x114(r7)
    lfs f4, 0x118(r7)
    lfs f3, 0x11c(r7)
    fadds f6, f6, f0
    lfs f2, 0x120(r7)
    lfs f1, 0x124(r7)
    lfs f0, 0x128(r7)
    addi r7, r7, 0x20
    fadds f6, f6, f5
    fadds f6, f6, f4
    fadds f6, f6, f3
    fadds f6, f6, f2
    fadds f6, f6, f1
    fadds f6, f6, f0
    bdnz L_000048F0
    L_0000493C:
    slwi r3, r4, 2
    subf r0, r4, r5
    add r3, r6, r3
    mtctr r0
    cmpw r4, r5
    bge L_00004964
    L_00004954:
    lfs f0, 0x10c(r3)
    addi r3, r3, 0x4
    fadds f6, f6, f0
    bdnz L_00004954
    L_00004964:
    xoris r3, r5, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    lis r4, lbl_18_rodata_B8@ha
    lis r3, lbl_18_rodata_150@ha
    lfd f2, lbl_18_rodata_B8@l(r4)
    stw r0, 0x8(r1)
    lfs f0, lbl_18_rodata_150@l(r3)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fdivs f1, f6, f1
    stfs f1, 0x16c(r6)
    lfs f1, 0x16c(r31)
    fmuls f0, f1, f0
    stfs f0, 0x16c(r31)
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
