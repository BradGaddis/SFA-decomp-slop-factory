#include "types.h"

extern void fn_80025494();
extern void fn_8003CFD0();
extern void fn_800D20C8();
extern void fn_800D21CC();
extern void fn_800D2A50();
extern void fn_800D32DC();
extern void fn_800D335C();
extern void fn_8015E874();
extern u8 lbl_15_bss_0[];
extern u8 lbl_15_rodata_12C[];
extern u8 lbl_15_rodata_130[];
extern u8 lbl_15_rodata_1C8[];
extern u8 lbl_15_rodata_1D8[];
extern u8 lbl_15_rodata_C0[];
extern u8 lbl_15_rodata_EC[];
extern u8 lbl_15_rodata_F4[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385B08[];
extern void memset();

asm void fn_15_43A4(void) {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    mr r30, r3
    lwz r0, 0x34(r3)
    cmpwi r0, 0x1
    beq L_00004550
    bge L_000043D8
    cmpwi r0, 0x0
    bge L_000043E4
    b L_000046BC
    L_000043D8:
    cmpwi r0, 0x3
    bge L_000046BC
    b L_00004600
    L_000043E4:
    addi r3, r30, 0x80
    addi r5, r30, 0x100
    mr r4, r3
    bl fn_8015E874
    lis r3, lbl_15_rodata_C0@ha
    lfs f1, 0x88(r30)
    lfs f0, lbl_15_rodata_C0@l(r3)
    fcmpo cr0, f1, f0
    bge L_000046BC
    lis r3, lbl_15_rodata_130@ha
    stfs f0, 0x88(r30)
    lfs f0, lbl_15_rodata_130@l(r3)
    li r4, 0x0
    stfs f0, 0x10c(r30)
    lwz r31, 0x110(r30)
    lwz r3, 0xc(r31)
    cmplwi r3, 0x0
    beq L_00004440
    lwz r3, 0x0(r3)
    lwz r0, 0x10(r31)
    cmplw r3, r0
    bne L_00004440
    li r4, 0x1
    L_00004440:
    clrlwi. r0, r4, 24
    beq L_00004460
    lfs f2, 0x88(r30)
    lfs f1, 0x84(r30)
    lfs f0, 0x80(r30)
    stfs f0, 0x80(r31)
    stfs f1, 0x84(r31)
    stfs f2, 0x88(r31)
    L_00004460:
    lwz r3, 0x4(r31)
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_00004484
    lwz r3, 0x0(r3)
    lwz r0, 0x8(r31)
    cmplw r3, r0
    bne L_00004484
    li r4, 0x1
    L_00004484:
    clrlwi. r0, r4, 24
    bne L_000044F4
    lis r4, lbl_15_rodata_EC@ha
    addi r3, r1, 0x8
    addi r5, r4, lbl_15_rodata_EC@l
    addi r4, r31, 0x4
    lfs f1, 0x0(r5)
    li r5, 0x0
    li r6, 0x254
    li r7, 0x0
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lwz r5, 0x4(r31)
    addi r3, r1, 0x10
    lwz r0, 0x8(r31)
    li r4, 0x0
    stw r5, 0x10(r1)
    stw r0, 0x14(r1)
    bl fn_800D21CC
    lwz r5, 0x4(r31)
    addi r3, r1, 0x18
    lwz r0, 0x8(r31)
    li r4, 0x1
    stw r5, 0x18(r1)
    stw r0, 0x1c(r1)
    bl fn_800D20C8
    L_000044F4:
    lwz r5, 0x4(r31)
    addi r3, r1, 0x20
    lwz r0, 0x8(r31)
    addi r4, r30, 0x80
    stw r5, 0x20(r1)
    stw r0, 0x24(r1)
    bl fn_800D2A50
    lis r3, lbl_15_rodata_1C8@ha
    lwz r6, 0x4(r31)
    lwz r0, 0x8(r31)
    addi r5, r3, lbl_15_rodata_1C8@l
    lis r4, lbl_15_rodata_12C@ha
    lfs f2, 0x0(r5)
    lfs f1, lbl_15_rodata_12C@l(r4)
    addi r3, r1, 0x28
    stw r6, 0x28(r1)
    li r4, 0x0
    stw r0, 0x2c(r1)
    bl fn_800D32DC
    lwz r3, 0x34(r30)
    addi r0, r3, 0x1
    stw r0, 0x34(r30)
    b L_000046BC
    L_00004550:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_15_rodata_C0@ha
    lfs f2, 0x10c(r30)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_15_rodata_C0@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x10c(r30)
    lfs f1, 0x10c(r30)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00004594
    lis r3, lbl_15_rodata_1D8@ha
    lfs f0, lbl_15_rodata_1D8@l(r3)
    stfs f0, 0x10c(r30)
    lwz r3, 0x34(r30)
    addi r0, r3, 0x1
    stw r0, 0x34(r30)
    L_00004594:
    lis r3, lbl_15_bss_0@ha
    li r4, 0x0
    addi r3, r3, lbl_15_bss_0@l
    li r5, 0x2c
    bl memset
    lis r3, lbl_15_bss_0@ha
    stwu r30, lbl_15_bss_0@l(r3)
    li r0, 0x2f0
    li r6, 0x1
    stw r0, 0x24(r3)
    lis r4, lbl_15_rodata_F4@ha
    addi r5, r4, lbl_15_rodata_F4@l
    li r0, 0x5
    stb r6, 0x20(r3)
    li r4, 0x3f
    lfs f0, 0x0(r5)
    lfs f1, 0x80(r30)
    stfs f1, 0x4(r3)
    lfs f1, 0x84(r30)
    stfs f1, 0x8(r3)
    lfs f1, 0x88(r30)
    stfs f1, 0xc(r3)
    stfs f0, 0x10(r3)
    sth r4, 0x28(r3)
    stb r0, 0x2a(r3)
    bl fn_80025494
    b L_000046BC
    L_00004600:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_15_rodata_C0@ha
    lfs f2, 0x10c(r30)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_15_rodata_C0@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x10c(r30)
    lfs f1, 0x10c(r30)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00004640
    lis r3, lbl_802B2900@ha
    mr r4, r30
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    b L_000046BC
    L_00004640:
    lis r3, lbl_15_rodata_12C@ha
    lfs f0, lbl_15_rodata_12C@l(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_000046BC
    lis r3, lbl_15_bss_0@ha
    li r4, 0x0
    addi r3, r3, lbl_15_bss_0@l
    li r5, 0x2c
    bl memset
    lis r3, lbl_15_bss_0@ha
    stwu r30, lbl_15_bss_0@l(r3)
    li r0, 0x2f0
    li r6, 0x1
    stw r0, 0x24(r3)
    lis r4, lbl_15_rodata_F4@ha
    addi r5, r4, lbl_15_rodata_F4@l
    li r0, 0x5
    stb r6, 0x20(r3)
    li r4, 0x3f
    lfs f0, 0x0(r5)
    lfs f1, 0x80(r30)
    stfs f1, 0x4(r3)
    lfs f1, 0x84(r30)
    stfs f1, 0x8(r3)
    lfs f1, 0x88(r30)
    stfs f1, 0xc(r3)
    stfs f0, 0x10(r3)
    sth r4, 0x28(r3)
    stb r0, 0x2a(r3)
    bl fn_80025494
    L_000046BC:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}
