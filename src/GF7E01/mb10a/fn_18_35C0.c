#include "types.h"

extern void fn_8001FDE0();
extern void fn_8003C754();
extern void fn_800D335C();
extern u8 lbl_18_rodata_128[];
extern u8 lbl_18_rodata_12C[];
extern u8 lbl_18_rodata_7C[];
extern u8 lbl_18_rodata_90[];

asm void fn_18_35C0(void) {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r3
    bl fn_8001FDE0
    lha r0, 0xde(r31)
    lwz r3, 0x100(r31)
    stw r0, 0x124(r3)
    lha r0, 0xde(r31)
    cmpwi r0, 0x0
    bgt L_0000368C
    lwz r4, 0x104(r31)
    lis r3, lbl_18_rodata_90@ha
    addi r5, r3, lbl_18_rodata_90@l
    li r0, 0x0
    lfs f1, 0x100(r4)
    lis r3, lbl_18_rodata_128@ha
    lfs f2, 0x0(r5)
    addi r4, r1, 0x24
    lfs f0, lbl_18_rodata_128@l(r3)
    addi r3, r1, 0x18
    fmuls f1, f2, f1
    stw r0, 0x28(r1)
    stfs f0, 0x2c(r1)
    fctiwz f0, f1
    stfd f0, 0x30(r1)
    lwz r0, 0x34(r1)
    stw r0, 0x24(r1)
    bl fn_8003C754
    lis r3, lbl_18_rodata_12C@ha
    li r9, 0x0
    lfs f0, lbl_18_rodata_12C@l(r3)
    lis r3, lbl_18_rodata_7C@ha
    lwz r0, 0x24(r1)
    addi r7, r1, 0x18
    lfs f1, lbl_18_rodata_7C@l(r3)
    addi r3, r1, 0x8
    sth r9, 0x10(r1)
    addi r8, r1, 0x10
    li r4, 0x0
    li r5, 0x0
    sth r9, 0x14(r1)
    li r6, 0x26b
    li r9, 0x0
    li r10, 0x1
    stfs f0, 0x1c(r1)
    sth r0, 0x12(r1)
    bl fn_800D335C
    li r0, 0x0
    stw r0, 0x20(r31)
    L_0000368C:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}
