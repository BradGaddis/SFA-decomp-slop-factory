#include "types.h"

extern void fn_800293D0();
extern void fn_80091020();
extern void fn_80091E9C();
extern u8 lbl_15_data_94[];
extern u8 lbl_15_rodata_1E0[];
extern u8 lbl_15_rodata_1E4[];
extern u8 lbl_15_rodata_C0[];
extern u8 lbl_15_rodata_EC[];

asm void fn_15_5440(void) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    mr r30, r3
    stw r29, 0x24(r1)
    stw r28, 0x20(r1)
    lwz r3, 0x10(r3)
    lwz r31, 0x10(r3)
    lfs f0, 0xe8(r3)
    stfs f0, 0xe8(r30)
    lwz r3, 0x13c(r31)
    lha r0, 0xde(r30)
    add r0, r3, r0
    stw r0, 0x13c(r31)
    lbz r0, 0x12c(r31)
    cmplwi r0, 0x0
    beq L_000054C4
    lbz r0, 0x12b(r31)
    cmplwi r0, 0x0
    bne L_000054C4
    li r0, 0x1e
    stb r0, 0xcc(r30)
    lwz r0, 0x100(r30)
    cmpwi r0, 0x73a
    blt L_000054D8
    li r3, 0x0
    li r0, 0x1
    stb r3, 0x12c(r31)
    stb r0, 0x14d(r31)
    stw r3, 0x100(r30)
    b L_000054D8
    L_000054C4:
    li r3, 0x10
    li r0, 0x0
    stb r3, 0xcc(r30)
    stw r0, 0x100(r30)
    stb r0, 0x14e(r31)
    L_000054D8:
    lbz r0, 0x12b(r31)
    cmplwi r0, 0x0
    bne L_00005594
    lbz r0, 0x129(r31)
    cmplwi r0, 0x0
    beq L_00005594
    li r0, 0x0
    stb r0, 0x129(r31)
    lbz r0, 0xf5(r31)
    cmplwi r0, 0x0
    beq L_00005594
    lfs f0, 0x70(r30)
    lis r3, lbl_15_rodata_1E0@ha
    addi r4, r3, lbl_15_rodata_1E0@l
    li r28, 0x0
    stfs f0, 0x8(r1)
    lis r3, lbl_15_data_94@ha
    lfs f1, 0x0(r4)
    addi r29, r3, lbl_15_data_94@l
    lfs f0, 0x74(r30)
    fadds f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f0, 0x78(r30)
    stfs f0, 0x10(r1)
    L_00005538:
    lwz r6, 0xc8(r31)
    mr r3, r30
    mr r5, r29
    addi r4, r1, 0x8
    li r7, 0x7b
    bl fn_800293D0
    addi r28, r28, 0x1
    addi r29, r29, 0xc
    cmpwi r28, 0x4
    blt L_00005538
    lis r3, lbl_15_rodata_EC@ha
    lis r4, lbl_15_rodata_C0@ha
    addi r5, r3, lbl_15_rodata_EC@l
    lfs f2, lbl_15_rodata_C0@l(r4)
    lfs f1, 0x0(r5)
    li r3, 0x16
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    bl fn_80091E9C
    lis r4, lbl_15_rodata_1E4@ha
    lfs f1, lbl_15_rodata_1E4@l(r4)
    bl fn_80091020
    L_00005594:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    lwz r28, 0x20(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}
