#include "types.h"

extern void fn_8003BF68();
extern u8 lbl_14_rodata_1B4[];
extern u8 lbl_14_rodata_A8[];
extern u8 lbl_14_rodata_B8[];
extern u8 lbl_14_rodata_E8[];
extern u8 lbl_80385B08[];

asm void fn_14_3670(void) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r3, 0x10(r3)
    lwz r4, 0x10(r3)
    lha r0, 0xc4(r4)
    cmpwi r0, 0x4
    beq L_000036A0
    cmpwi r0, 0x5
    bne L_000036D8
    L_000036A0:
    lis r3, lbl_14_rodata_1B4@ha
    lfs f1, 0xcc(r4)
    lfs f0, lbl_14_rodata_1B4@l(r3)
    fcmpo cr0, f1, f0
    bge L_000036D8
    lis r4, lbl_80385B08@ha
    lis r3, lbl_14_rodata_E8@ha
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_14_rodata_E8@l(r3)
    lfs f2, 0xc4(r31)
    fdivs f0, f1, f0
    fadds f0, f2, f0
    stfs f0, 0xc4(r31)
    b L_000036F8
    L_000036D8:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_14_rodata_E8@ha
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_14_rodata_E8@l(r3)
    lfs f2, 0xc4(r31)
    fdivs f0, f1, f0
    fsubs f0, f2, f0
    stfs f0, 0xc4(r31)
    L_000036F8:
    lis r3, lbl_14_rodata_A8@ha
    lfs f2, 0xc4(r31)
    lfs f1, lbl_14_rodata_A8@l(r3)
    fcmpo cr0, f1, f2
    ble L_00003710
    b L_00003714
    L_00003710:
    fmr f1, f2
    L_00003714:
    lis r3, lbl_14_rodata_B8@ha
    lfs f0, lbl_14_rodata_B8@l(r3)
    fcmpo cr0, f1, f0
    ble L_00003728
    b L_00003740
    L_00003728:
    lis r3, lbl_14_rodata_A8@ha
    lfs f0, lbl_14_rodata_A8@l(r3)
    fcmpo cr0, f0, f2
    ble L_0000373C
    b L_00003740
    L_0000373C:
    fmr f0, f2
    L_00003740:
    stfs f0, 0xc4(r31)
    li r3, 0x31c7
    li r4, 0xe38
    li r5, 0x0
    lfs f1, 0xc4(r31)
    bl fn_8003BF68
    stw r3, 0x90(r31)
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
