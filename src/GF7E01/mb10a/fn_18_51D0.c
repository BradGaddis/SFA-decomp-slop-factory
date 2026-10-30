#include "types.h"

extern void fn_8003BF68();
extern u8 lbl_18_rodata_114[];
extern u8 lbl_18_rodata_118[];
extern u8 lbl_18_rodata_158[];
extern u8 lbl_18_rodata_160[];
extern u8 lbl_18_rodata_90[];
extern u8 lbl_18_rodata_B8[];

asm void fn_18_51D0(void) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr r31, r3
    lbz r4, 0x104(r3)
    cmplwi r4, 0x3
    bge L_0000524C
    lis r0, 0x4330
    lis r5, lbl_18_rodata_160@ha
    lis r3, lbl_18_rodata_158@ha
    stw r4, 0xc(r1)
    addi r4, r3, lbl_18_rodata_158@l
    lfs f2, lbl_18_rodata_160@l(r5)
    stw r0, 0x8(r1)
    lis r3, lbl_18_rodata_114@ha
    lfd f1, 0x0(r4)
    lis r4, lbl_18_rodata_90@ha
    lfd f0, 0x8(r1)
    lfs f3, lbl_18_rodata_90@l(r4)
    fsubs f1, f0, f1
    lfs f0, lbl_18_rodata_114@l(r3)
    lis r3, lbl_18_rodata_118@ha
    fmadds f1, f2, f1, f0
    lfs f0, lbl_18_rodata_118@l(r3)
    fmuls f1, f3, f1
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r4, 0x14(r1)
    b L_000052AC
    L_0000524C:
    subi r3, r4, 0x3
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    lis r4, lbl_18_rodata_B8@ha
    stw r3, 0x1c(r1)
    lis r5, lbl_18_rodata_160@ha
    lfd f1, lbl_18_rodata_B8@l(r4)
    lis r4, lbl_18_rodata_90@ha
    stw r0, 0x18(r1)
    lis r3, lbl_18_rodata_114@ha
    lfs f2, lbl_18_rodata_160@l(r5)
    lfd f0, 0x18(r1)
    lfs f3, lbl_18_rodata_90@l(r4)
    fsubs f1, f0, f1
    lfs f0, lbl_18_rodata_114@l(r3)
    lis r3, lbl_18_rodata_118@ha
    fmadds f1, f2, f1, f0
    lfs f0, lbl_18_rodata_118@l(r3)
    fmuls f1, f3, f1
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r0, 0x24(r1)
    neg r4, r0
    L_000052AC:
    lwz r6, 0x100(r31)
    li r3, 0x0
    li r5, 0x1
    lfs f1, 0xf0(r6)
    bl fn_8003BF68
    stw r3, 0x98(r31)
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}
