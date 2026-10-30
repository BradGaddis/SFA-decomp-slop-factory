#include "types.h"

extern void fn_8003C92C();
extern void fn_800D335C();
extern u8 lbl_15_rodata_108[];
extern u8 lbl_15_rodata_128[];
extern u8 lbl_15_rodata_12C[];
extern u8 lbl_15_rodata_16C[];
extern u8 lbl_15_rodata_1B8[];
extern u8 lbl_15_rodata_1BC[];
extern u8 lbl_15_rodata_C0[];
extern u8 lbl_80385B08[];

asm void fn_15_39F4(void) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr r31, r3
    stw r30, 0x28(r1)
    lwz r3, 0x10(r3)
    lwz r3, 0x10(r3)
    lbz r0, 0x12b(r3)
    cmplwi r0, 0x0
    beq L_00003B3C
    lis r4, lbl_80385B08@ha
    lis r3, lbl_15_rodata_C0@ha
    lfs f2, 0x100(r31)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_15_rodata_C0@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x100(r31)
    lfs f1, 0x100(r31)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00003B3C
    li r0, 0xa
    mr r5, r31
    li r30, 0x0
    mtctr r0
    L_00003A5C:
    lwz r3, 0x104(r5)
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_00003A80
    lwz r3, 0x0(r3)
    lwz r0, 0x108(r5)
    cmplw r3, r0
    bne L_00003A80
    li r4, 0x1
    L_00003A80:
    clrlwi. r0, r4, 24
    bne L_00003B30
    lis r4, lbl_15_rodata_1B8@ha
    lis r3, lbl_15_rodata_1BC@ha
    lfs f1, lbl_15_rodata_1B8@l(r4)
    lfs f2, lbl_15_rodata_1BC@l(r3)
    bl fn_8003C92C
    lfs f0, 0x70(r31)
    lis r3, lbl_15_rodata_1BC@ha
    lis r4, lbl_15_rodata_16C@ha
    lfs f2, lbl_15_rodata_1BC@l(r3)
    fadds f0, f0, f1
    lfs f1, lbl_15_rodata_16C@l(r4)
    stfs f0, 0x10(r1)
    bl fn_8003C92C
    lfs f0, 0x74(r31)
    lis r3, lbl_15_rodata_1BC@ha
    addi r5, r3, lbl_15_rodata_1BC@l
    slwi r4, r30, 3
    fadds f2, f0, f1
    lfs f0, 0x0(r5)
    lis r3, lbl_15_rodata_128@ha
    addi r4, r4, 0x104
    lfs f1, lbl_15_rodata_128@l(r3)
    mr r5, r31
    stfs f2, 0x14(r1)
    addi r3, r1, 0x8
    add r4, r31, r4
    addi r7, r1, 0x10
    lfs f2, 0x78(r31)
    li r6, 0xbf
    li r8, 0x0
    li r9, 0x0
    fsubs f0, f2, f0
    li r10, 0x1
    stfs f0, 0x18(r1)
    bl fn_800D335C
    lis r4, lbl_15_rodata_108@ha
    lis r3, lbl_15_rodata_12C@ha
    lfs f1, lbl_15_rodata_108@l(r4)
    lfs f2, lbl_15_rodata_12C@l(r3)
    bl fn_8003C92C
    stfs f1, 0x100(r31)
    b L_00003B3C
    L_00003B30:
    addi r5, r5, 0x8
    addi r30, r30, 0x1
    bdnz L_00003A5C
    L_00003B3C:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}
