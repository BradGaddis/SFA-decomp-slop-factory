#include "types.h"

extern void fn_80025494();
extern void fn_8003B898();
extern void fn_8003CFD0();
extern void fn_800911D4();
extern u8 lbl_15_bss_0[];
extern u8 lbl_15_rodata_120[];
extern u8 lbl_15_rodata_130[];
extern u8 lbl_15_rodata_C0[];
extern u8 lbl_15_rodata_EC[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385B04[];
extern u8 lbl_80385B08[];
extern void memset();

asm void fn_15_232C(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stfd f31, 0x10(r1)
    psq_st f31, 0x18(r1), 0, 0
    stw r31, 0xc(r1)
    lwz r0, 0x34(r3)
    mr r31, r3
    cmpwi r0, 0x1
    beq L_000023B0
    bge L_00002364
    cmpwi r0, 0x0
    bge L_00002370
    b L_00002534
    L_00002364:
    cmpwi r0, 0x3
    bge L_00002534
    b L_00002430
    L_00002370:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_15_rodata_C0@ha
    lfs f2, 0x12c(r31)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_15_rodata_C0@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x12c(r31)
    lfs f1, 0x12c(r31)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00002534
    stfs f0, 0x128(r31)
    lwz r3, 0x34(r31)
    addi r0, r3, 0x1
    stw r0, 0x34(r31)
    b L_00002534
    L_000023B0:
    lis r4, lbl_80385B08@ha
    lfs f0, 0x130(r31)
    lfs f1, lbl_80385B08@l(r4)
    lis r3, lbl_15_rodata_EC@ha
    lfs f2, 0x128(r31)
    fdivs f1, f1, f0
    lfs f0, lbl_15_rodata_EC@l(r3)
    fadds f1, f2, f1
    stfs f1, 0x128(r31)
    lfs f1, 0x128(r31)
    fcmpo cr0, f1, f0
    ble L_000023E4
    stfs f0, 0x128(r31)
    L_000023E4:
    lfs f1, 0x128(r31)
    addi r3, r31, 0x80
    addi r4, r31, 0x100
    addi r5, r31, 0x10c
    li r6, 0x6
    bl fn_8003B898
    lis r3, lbl_15_rodata_EC@ha
    lfs f1, 0x128(r31)
    lfs f0, lbl_15_rodata_EC@l(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00002534
    lis r3, lbl_15_rodata_C0@ha
    lfs f0, lbl_15_rodata_C0@l(r3)
    stfs f0, 0x128(r31)
    lwz r3, 0x34(r31)
    addi r0, r3, 0x1
    stw r0, 0x34(r31)
    b L_00002534
    L_00002430:
    lis r3, lbl_80385B08@ha
    lis r4, lbl_15_rodata_130@ha
    addi r5, r3, lbl_80385B08@l
    lfs f2, lbl_15_rodata_130@l(r4)
    lfs f3, 0x0(r5)
    lis r3, lbl_15_rodata_EC@ha
    lfs f1, 0x128(r31)
    lfs f0, lbl_15_rodata_EC@l(r3)
    fmadds f1, f3, f2, f1
    stfs f1, 0x128(r31)
    lfs f1, 0x128(r31)
    fcmpo cr0, f1, f0
    ble L_00002478
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    b L_00002554
    L_00002478:
    addi r3, r31, 0x80
    addi r4, r31, 0x10c
    addi r5, r31, 0x118
    li r6, 0x0
    bl fn_8003B898
    lis r3, lbl_15_bss_0@ha
    lfs f31, 0x124(r31)
    addi r3, r3, lbl_15_bss_0@l
    li r4, 0x0
    li r5, 0x2c
    bl memset
    lis r3, lbl_15_bss_0@ha
    stwu r31, lbl_15_bss_0@l(r3)
    li r6, 0x2f0
    li r5, 0x1
    stw r6, 0x24(r3)
    li r4, 0x3f
    li r0, 0x5
    stb r5, 0x20(r3)
    lfs f0, 0x80(r31)
    stfs f0, 0x4(r3)
    lfs f0, 0x84(r31)
    stfs f0, 0x8(r3)
    lfs f0, 0x88(r31)
    stfs f0, 0xc(r3)
    stfs f31, 0x10(r3)
    sth r4, 0x28(r3)
    stb r0, 0x2a(r3)
    bl fn_80025494
    lbz r0, 0x138(r31)
    extsb. r0, r0
    bne L_00002534
    lis r3, lbl_15_rodata_120@ha
    lfs f1, 0x88(r31)
    lfs f0, lbl_15_rodata_120@l(r3)
    fcmpo cr0, f1, f0
    bge L_00002534
    lis r3, lbl_15_rodata_EC@ha
    li r0, 0x1
    lfs f1, lbl_15_rodata_EC@l(r3)
    mr r6, r31
    stb r0, 0x138(r31)
    addi r4, r31, 0x80
    fmr f2, f1
    li r3, 0x59
    li r5, 0x0
    bl fn_800911D4
    L_00002534:
    lis r3, lbl_80385B04@ha
    lwz r4, 0x134(r31)
    lwz r0, lbl_80385B04@l(r3)
    lwz r5, 0x90(r31)
    mullw r0, r4, r0
    srawi r0, r0, 8
    add r0, r5, r0
    stw r0, 0x90(r31)
    L_00002554:
    psq_l f31, 0x18(r1), 0, 0
    lwz r0, 0x24(r1)
    lfd f31, 0x10(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
