#include "types.h"

extern void fn_80026CA0();
extern void fn_8003CFD0();
extern void fn_8015E8A8();
extern void fn_8015E904();
extern u8 lbl_16_rodata_23C[];
extern u8 lbl_16_rodata_240[];
extern u8 lbl_16_rodata_250[];
extern u8 lbl_16_rodata_298[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385B08[];

asm void fn_16_12B8(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x40
    stwux r1, r1, r11
    mflr r0
    lis r4, lbl_80385B08@ha
    stw r0, 0x4(r12)
    stw r31, -0x4(r12)
    mr r31, r3
    lis r3, lbl_16_rodata_23C@ha
    lfs f1, 0xc0(r31)
    lfs f0, lbl_80385B08@l(r4)
    lwz r5, 0x10(r31)
    fsubs f1, f1, f0
    lfs f0, lbl_16_rodata_23C@l(r3)
    stfs f1, 0xc0(r31)
    lfs f3, 0xc0(r31)
    fcmpo cr0, f3, f0
    ble L_00001368
    fctiwz f0, f3
    lis r0, 0x4330
    lis r4, lbl_16_rodata_250@ha
    stw r0, 0x28(r1)
    lfd f2, lbl_16_rodata_250@l(r4)
    lis r3, lbl_16_rodata_298@ha
    stfd f0, 0x20(r1)
    lfs f0, lbl_16_rodata_298@l(r3)
    lwz r0, 0x24(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x2c(r1)
    lfd f1, 0x28(r1)
    fsubs f1, f1, f2
    fsubs f1, f3, f1
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00001358
    lhz r0, 0x6(r31)
    ori r0, r0, 0x1
    sth r0, 0x6(r31)
    b L_000013D8
    L_00001358:
    lhz r0, 0x6(r31)
    rlwinm r0, r0, 0, 16, 30
    sth r0, 0x6(r31)
    b L_000013D8
    L_00001368:
    addi r3, r1, 0x10
    addi r4, r31, 0x70
    addi r5, r5, 0x70
    bl fn_8015E8A8
    lis r4, lbl_16_rodata_240@ha
    lfs f1, 0x14(r1)
    lfs f0, lbl_16_rodata_240@l(r4)
    addi r3, r1, 0x10
    mr r4, r3
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl fn_8015E904
    lwz r3, 0x10(r31)
    addi r4, r31, 0x70
    addi r5, r1, 0x10
    li r6, 0x64
    li r7, 0x0
    bl fn_80026CA0
    lwz r3, 0x10(r31)
    addi r4, r31, 0x70
    addi r5, r1, 0x10
    li r6, 0x64
    li r7, 0x0
    bl fn_80026CA0
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    L_000013D8:
    lwz r10, 0x0(r1)
    lwz r0, 0x4(r10)
    lwz r31, -0x4(r10)
    mtlr r0
    mr r1, r10
    blr
}
