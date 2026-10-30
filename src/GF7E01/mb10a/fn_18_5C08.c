#include "types.h"

extern void fn_800159AC();
extern void fn_8003C754();
extern void fn_8003C92C();
extern void fn_8003CFD0();
extern u8 lbl_18_data_460[];
extern u8 lbl_18_rodata_108[];
extern u8 lbl_18_rodata_168[];
extern u8 lbl_18_rodata_74[];
extern u8 lbl_18_rodata_90[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385AFC[];
extern u8 lbl_80385B08[];

asm void fn_18_5C08(void) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr r31, r3
    lwz r0, 0x34(r3)
    cmpwi r0, 0x1
    beq L_00005CE4
    bge L_00005D94
    cmpwi r0, 0x0
    bge L_00005C38
    b L_00005D94
    L_00005C38:
    lwz r4, 0xc0(r31)
    addi r3, r31, 0xd0
    addi r4, r4, 0x40
    bl fn_800159AC
    lwz r7, 0xc0(r31)
    lis r3, lbl_18_data_460@ha
    addi r4, r3, lbl_18_data_460@l
    lis r6, lbl_18_rodata_90@ha
    lwz r3, 0x104(r7)
    lis r5, lbl_18_rodata_108@ha
    lfs f3, 0x150(r31)
    li r0, 0x0
    lfs f2, 0x0(r4)
    lfs f1, 0x100(r3)
    lfs f0, 0x10c(r7)
    fmuls f2, f3, f2
    lfs f3, lbl_18_rodata_108@l(r5)
    fadds f0, f1, f0
    lfs f4, lbl_18_rodata_90@l(r6)
    stw r0, 0xc(r1)
    lfs f1, 0x4(r4)
    fmadds f0, f3, f2, f0
    lfs f2, 0x8(r4)
    fmuls f0, f4, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r0, 0x1c(r1)
    stw r0, 0x8(r1)
    bl fn_8003C92C
    stfs f1, 0x10(r1)
    addi r3, r31, 0x15c
    addi r4, r1, 0x8
    bl fn_8003C754
    lis r3, lbl_18_data_460@ha
    addi r3, r3, lbl_18_data_460@l
    lfs f1, 0xc(r3)
    lfs f2, 0x10(r3)
    bl fn_8003C92C
    stfs f1, 0x160(r31)
    lwz r3, 0x34(r31)
    addi r0, r3, 0x1
    stw r0, 0x34(r31)
    b L_00005D94
    L_00005CE4:
    lis r3, lbl_18_rodata_74@ha
    lfs f1, 0x84(r31)
    lfs f0, lbl_18_rodata_74@l(r3)
    fcmpo cr0, f1, f0
    ble L_00005D84
    lis r4, lbl_18_rodata_168@ha
    lis r3, lbl_80385B08@ha
    addi r6, r4, lbl_18_rodata_168@l
    lfs f0, 0x160(r31)
    addi r5, r3, lbl_80385B08@l
    lfs f2, 0x0(r6)
    lfs f1, 0x0(r5)
    lis r4, lbl_18_data_460@ha
    lis r3, lbl_80385AFC@ha
    fnmsubs f0, f2, f1, f0
    addi r4, r4, lbl_18_data_460@l
    stfs f0, 0x160(r31)
    lfs f2, 0x15c(r31)
    lfs f1, 0x0(r5)
    lfs f0, 0x168(r31)
    fmadds f0, f2, f1, f0
    stfs f0, 0x168(r31)
    lfs f2, 0x160(r31)
    lfs f1, 0x0(r5)
    lfs f0, 0x16c(r31)
    fmadds f0, f2, f1, f0
    stfs f0, 0x16c(r31)
    lfs f2, 0x164(r31)
    lfs f1, 0x0(r5)
    lfs f0, 0x170(r31)
    fmadds f0, f2, f1, f0
    stfs f0, 0x170(r31)
    lwz r0, lbl_80385AFC@l(r3)
    lha r4, 0x14(r4)
    lwz r3, 0x90(r31)
    mullw r0, r4, r0
    srawi r0, r0, 8
    add r0, r3, r0
    stw r0, 0x90(r31)
    b L_00005D94
    L_00005D84:
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    L_00005D94:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}
