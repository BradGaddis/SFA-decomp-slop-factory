#include "types.h"

extern void fn_8003C370();
extern u8 lbl_18_rodata_108[];
extern u8 lbl_18_rodata_10C[];
extern u8 lbl_18_rodata_110[];
extern u8 lbl_18_rodata_74[];
extern u8 lbl_18_rodata_AC[];
extern u8 lbl_80385E14[];
extern u8 lbl_80385E15[];

asm void fn_18_2C28(void) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_18_rodata_108@ha
    stw r0, 0x14(r1)
    lfs f1, lbl_18_rodata_108@l(r4)
    lis r4, lbl_18_rodata_AC@ha
    stw r31, 0xc(r1)
    mr r31, r3
    fmr f3, f1
    lwz r3, 0x10(r3)
    lfs f0, 0x100(r31)
    lfs f2, 0x100(r3)
    lis r3, lbl_18_rodata_10C@ha
    lfs f4, lbl_18_rodata_10C@l(r3)
    fsubs f5, f2, f0
    lfs f2, lbl_18_rodata_AC@l(r4)
    bl fn_8003C370
    stfs f1, 0x104(r31)
    lis r3, lbl_18_rodata_74@ha
    lfs f0, lbl_18_rodata_74@l(r3)
    lfs f2, 0x100(r31)
    lfs f1, 0x104(r31)
    fadds f1, f2, f1
    stfs f1, 0x100(r31)
    lfs f2, 0x104(r31)
    fcmpo cr0, f2, f0
    bge L_00002C9C
    fneg f1, f2
    b L_00002CA0
    L_00002C9C:
    fmr f1, f2
    L_00002CA0:
    lis r3, lbl_18_rodata_110@ha
    lfs f0, lbl_18_rodata_110@l(r3)
    fcmpo cr0, f1, f0
    bge L_00002CC8
    lis r4, lbl_80385E14@ha
    li r0, 0x0
    lis r3, lbl_80385E15@ha
    stb r0, lbl_80385E14@l(r4)
    stb r0, lbl_80385E15@l(r3)
    b L_00002CF8
    L_00002CC8:
    lis r3, lbl_18_rodata_74@ha
    lfs f0, lbl_18_rodata_74@l(r3)
    fcmpo cr0, f2, f0
    ble L_00002CE0
    li r5, 0x1
    b L_00002CE4
    L_00002CE0:
    li r5, -0x1
    L_00002CE4:
    lis r4, lbl_80385E14@ha
    lis r3, lbl_80385E15@ha
    li r0, 0x1
    stb r5, lbl_80385E14@l(r4)
    stb r0, lbl_80385E15@l(r3)
    L_00002CF8:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
