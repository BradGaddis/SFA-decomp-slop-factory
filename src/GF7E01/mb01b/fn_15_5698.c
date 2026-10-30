#include "types.h"

extern void fn_8003BF68();
extern u8 lbl_15_rodata_130[];
extern u8 lbl_15_rodata_C0[];
extern u8 lbl_15_rodata_EC[];
extern u8 lbl_80385B08[];

asm void fn_15_5698(void) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r3, 0x10(r3)
    lwz r4, 0x10(r3)
    lfs f0, 0xe8(r3)
    stfs f0, 0xe8(r31)
    lbz r0, 0x12c(r4)
    cmplwi r0, 0x0
    bne L_000056D4
    lbz r0, 0x12b(r4)
    cmplwi r0, 0x0
    beq L_00005714
    L_000056D4:
    lis r3, lbl_80385B08@ha
    lis r4, lbl_15_rodata_130@ha
    addi r5, r3, lbl_80385B08@l
    lfs f0, lbl_15_rodata_130@l(r4)
    lfs f1, 0x0(r5)
    lis r3, lbl_15_rodata_EC@ha
    lfs f2, 0x100(r31)
    fdivs f1, f1, f0
    lfs f0, lbl_15_rodata_EC@l(r3)
    fadds f1, f2, f1
    stfs f1, 0x100(r31)
    lfs f1, 0x100(r31)
    fcmpo cr0, f1, f0
    ble L_00005750
    stfs f0, 0x100(r31)
    b L_00005750
    L_00005714:
    lis r3, lbl_80385B08@ha
    lis r4, lbl_15_rodata_130@ha
    addi r5, r3, lbl_80385B08@l
    lfs f0, lbl_15_rodata_130@l(r4)
    lfs f1, 0x0(r5)
    lis r3, lbl_15_rodata_C0@ha
    lfs f2, 0x100(r31)
    fdivs f1, f1, f0
    lfs f0, lbl_15_rodata_C0@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x100(r31)
    lfs f1, 0x100(r31)
    fcmpo cr0, f1, f0
    bge L_00005750
    stfs f0, 0x100(r31)
    L_00005750:
    lfs f1, 0x100(r31)
    li r3, 0x0
    li r4, 0x2000
    li r5, 0x1
    bl fn_8003BF68
    stw r3, 0x94(r31)
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
