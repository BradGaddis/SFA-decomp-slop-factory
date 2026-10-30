#include "types.h"

extern void fn_80031490();
extern void fn_800319F0();
extern void fn_80066520();
extern void fn_8015D214();
extern void fn_8015E8A8();
extern void fn_8015EA1C();
extern void fn_8015ECE4();
extern u8 lbl_16_rodata_340[];
extern u8 lbl_16_rodata_350[];

asm void fn_16_53A0(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0xe0
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stfd f30, -0x20(r12)
    psq_st f30, -0x18(r12), 0, 0
    stfd f29, -0x30(r12)
    psq_st f29, -0x28(r12), 0, 0
    stmw r27, -0x44(r12)
    mr r27, r3
    mr r28, r6
    stw r5, 0x0(r3)
    stw r4, 0x4(r3)
    lwz r3, 0x0(r3)
    bl fn_8015D214
    lis r4, lbl_16_rodata_340@ha
    lis r3, lbl_16_rodata_350@ha
    lfs f31, lbl_16_rodata_340@l(r4)
    mr r30, r27
    lfs f30, lbl_16_rodata_350@l(r3)
    li r29, 0x0
    li r31, 0x0
    L_00005408:
    lwz r5, 0x4(r27)
    addi r4, r31, 0x1c
    addi r0, r31, 0x20
    addi r3, r1, 0x40
    lfsx f0, r5, r4
    stfs f0, 0x3c(r30)
    lwz r4, 0x4(r27)
    lfsx f0, r4, r0
    stfs f0, 0x40(r30)
    lwz r0, 0x4(r27)
    add r4, r0, r31
    bl fn_8015EA1C
    lwz r0, 0x4(r27)
    addi r4, r31, 0x10
    addi r3, r1, 0x30
    add r4, r0, r4
    bl fn_8015EA1C
    stw r28, 0x10(r30)
    addi r3, r1, 0x20
    addi r4, r1, 0x50
    li r6, 0x20
    stfs f31, 0x44(r30)
    lfs f0, 0x40(r1)
    stfs f0, 0x20(r30)
    lfs f0, 0x44(r1)
    stfs f0, 0x24(r30)
    lfs f0, 0x48(r1)
    stfs f0, 0x28(r30)
    lfs f0, 0x30(r1)
    stfs f0, 0x30(r30)
    lfs f0, 0x34(r1)
    stfs f0, 0x34(r30)
    lfs f0, 0x38(r1)
    stfs f0, 0x38(r30)
    lfs f2, 0x30(r1)
    lfs f1, 0x34(r1)
    lfs f0, 0x38(r1)
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    lwz r5, 0x10(r30)
    bl fn_80066520
    fadds f1, f30, f1
    lfs f0, 0x20(r1)
    addi r3, r1, 0x14
    addi r4, r30, 0x30
    addi r5, r30, 0x20
    stfs f1, 0x24(r1)
    stfs f0, 0x60(r30)
    lfs f0, 0x24(r1)
    stfs f0, 0x64(r30)
    lfs f0, 0x28(r1)
    stfs f0, 0x68(r30)
    lfs f0, 0x20(r1)
    stfs f0, 0x50(r30)
    lfs f0, 0x24(r1)
    stfs f0, 0x54(r30)
    lfs f0, 0x28(r1)
    stfs f0, 0x58(r30)
    lfs f0, 0x20(r1)
    stfs f0, 0x30(r30)
    lfs f0, 0x24(r1)
    stfs f0, 0x34(r30)
    lfs f0, 0x28(r1)
    stfs f0, 0x38(r30)
    lha r0, 0x56(r1)
    stw r0, 0x7c(r30)
    bl fn_8015E8A8
    addi r3, r1, 0x14
    bl fn_8015ECE4
    fmr f29, f1
    addi r3, r1, 0x10
    addi r4, r30, 0x74
    addi r5, r1, 0x14
    bl fn_800319F0
    fmr f3, f29
    lfs f1, 0x3c(r30)
    lfs f2, 0x40(r30)
    addi r3, r30, 0x6c
    addi r4, r30, 0x70
    bl fn_80031490
    lwz r5, 0x6c(r30)
    addi r0, r29, 0x1e0
    lwz r4, 0x10(r1)
    addi r29, r29, 0x1
    cmpwi r29, 0x4
    li r3, 0x1
    subf r4, r5, r4
    addi r31, r31, 0x30
    clrlwi r4, r4, 16
    stw r4, 0x6c(r30)
    lwz r4, 0x70(r30)
    neg r4, r4
    stwu r4, 0x70(r30)
    stbx r3, r27, r0
    blt L_00005408
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lfd f31, -0x10(r10)
    psq_l f30, -0x18(r10), 0, 0
    lfd f30, -0x20(r10)
    psq_l f29, -0x28(r10), 0, 0
    lfd f29, -0x30(r10)
    lmw r27, -0x44(r10)
    lwz r0, 0x4(r10)
    mtlr r0
    mr r1, r10
    blr
}
