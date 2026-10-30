#include "types.h"

extern void fn_800203E4();
extern void fn_8009145C();
extern void fn_800D2D78();
extern void fn_800D335C();
extern void fn_8015D214();
extern void fn_8015EA1C();
extern u8 lbl_16_rodata_23C[];
extern u8 lbl_16_rodata_240[];
extern u8 lbl_16_rodata_244[];
extern u8 lbl_16_rodata_248[];
extern u8 lbl_16_rodata_24C[];
extern u8 lbl_16_rodata_250[];
extern u8 lbl_80385B08[];

asm void fn_16_1DC(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x60
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stw r31, -0x4(r12)
    mr r31, r3
    lwz r0, 0xc8(r3)
    cmpwi r0, 0x4
    bge L_0000036C
    lwz r5, 0x100(r31)
    cmplwi r5, 0x0
    beq L_00000228
    lwz r3, 0x0(r5)
    lwz r0, 0x104(r31)
    cmplw r3, r0
    bne L_00000228
    b L_0000022C
    L_00000228:
    li r5, 0x0
    L_0000022C:
    cmplwi r5, 0x0
    beq L_0000036C
    lis r4, lbl_80385B08@ha
    lis r3, lbl_16_rodata_23C@ha
    lfs f2, 0xc0(r31)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_16_rodata_23C@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0xc0(r31)
    lfs f1, 0xc0(r31)
    fcmpo cr0, f1, f0
    bgt L_0000036C
    addi r3, r5, 0x40
    bl fn_8015D214
    lwz r0, 0xc8(r31)
    addi r3, r1, 0x30
    mulli r4, r0, 0xc
    addi r4, r4, 0xd0
    add r4, r31, r4
    bl fn_8015EA1C
    li r3, 0x0
    stw r3, 0x20(r1)
    b L_0000028C
    b L_00000290
    L_0000028C:
    li r0, -0x1
    L_00000290:
    stw r0, 0x24(r1)
    lis r3, lbl_16_rodata_240@ha
    addi r4, r3, lbl_16_rodata_240@l
    mr r5, r31
    lwz r0, 0xc8(r31)
    addi r3, r1, 0x18
    lfs f1, 0x0(r4)
    addi r4, r1, 0x20
    mulli r7, r0, 0xc
    li r6, 0x230
    li r8, 0x0
    li r9, 0x0
    addi r7, r7, 0xd0
    li r10, 0x1
    add r7, r31, r7
    bl fn_800D335C
    lwz r0, 0xc8(r31)
    lis r5, lbl_16_rodata_244@ha
    lis r4, lbl_16_rodata_23C@ha
    lfs f1, lbl_16_rodata_244@l(r5)
    mulli r6, r0, 0xc
    lfs f2, lbl_16_rodata_23C@l(r4)
    li r3, 0x3a
    li r5, 0x0
    addi r4, r6, 0xd0
    li r6, 0x0
    add r4, r31, r4
    bl fn_8009145C
    lwz r5, 0x20(r1)
    addi r3, r1, 0x10
    lwz r0, 0x24(r1)
    addi r4, r31, 0x70
    stw r5, 0x10(r1)
    stw r0, 0x14(r1)
    bl fn_800D2D78
    li r3, 0x64
    bl fn_800203E4
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    lis r4, lbl_16_rodata_250@ha
    stw r3, 0x44(r1)
    addi r5, r4, lbl_16_rodata_250@l
    lis r3, lbl_16_rodata_248@ha
    stw r0, 0x40(r1)
    lis r4, lbl_16_rodata_24C@ha
    lfd f2, 0x0(r5)
    lfd f0, 0x40(r1)
    lfs f1, lbl_16_rodata_24C@l(r4)
    fsubs f2, f0, f2
    lfs f0, lbl_16_rodata_248@l(r3)
    fmadds f0, f1, f2, f0
    stfs f0, 0xc0(r31)
    lwz r3, 0xc8(r31)
    addi r0, r3, 0x1
    stw r0, 0xc8(r31)
    L_0000036C:
    lwz r10, 0x0(r1)
    lwz r0, 0x4(r10)
    lwz r31, -0x4(r10)
    mtlr r0
    mr r1, r10
    blr
}
