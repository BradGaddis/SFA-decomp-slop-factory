#include "types.h"

extern void fn_15_338();
extern void fn_8002010C();
extern void fn_8003CE84();
extern void fn_8003D1D4();
extern u8 lbl_15_rodata_C0[];
extern u8 lbl_15_rodata_C4[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802B2900[];

asm void fn_15_1D8(void) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_802A2B60@ha
    stw r0, 0x14(r1)
    addi r4, r4, lbl_802A2B60@l
    stw r31, 0xc(r1)
    lhz r0, 0x14a(r4)
    rlwinm. r0, r0, 0, 23, 23
    beq L_0000021C
    lhz r0, 0x8(r3)
    cmplwi r0, 0x0
    beq L_00000324
    lis r5, lbl_802B2900@ha
    mr r4, r3
    addi r3, r5, lbl_802B2900@l
    bl fn_8003CE84
    b L_00000324
    L_0000021C:
    lbz r0, 0x177(r4)
    extrwi. r0, r0, 1, 30
    beq L_00000248
    lhz r0, 0x8(r3)
    cmplwi r0, 0x0
    beq L_00000324
    lis r5, lbl_802B2900@ha
    mr r4, r3
    addi r3, r5, lbl_802B2900@l
    bl fn_8003CE84
    b L_00000324
    L_00000248:
    lhz r0, 0x8(r3)
    cmplwi r0, 0x0
    bne L_00000324
    lis r5, lbl_802B2900@ha
    mr r4, r3
    addi r3, r5, lbl_802B2900@l
    li r6, 0x180
    li r5, -0x1
    bl fn_8003D1D4
    mr. r31, r3
    beq L_00000324
    li r4, 0x1
    li r5, 0x0
    bl fn_8002010C
    lis r3, lbl_15_rodata_C0@ha
    li r7, 0x0
    addi r4, r3, lbl_15_rodata_C0@l
    lis r5, 0x1
    stw r7, 0xa8(r31)
    addi r6, r5, -0x8000
    lfs f1, 0x0(r4)
    lis r3, lbl_15_rodata_C4@ha
    addi r4, r3, lbl_15_rodata_C4@l
    li r5, 0x2
    stfs f1, 0x88(r31)
    lis r3, fn_15_338@ha
    lfs f0, 0x0(r4)
    addi r0, r3, fn_15_338@l
    stfs f1, 0x84(r31)
    stfs f1, 0x80(r31)
    stw r7, 0x90(r31)
    stw r6, 0x94(r31)
    stw r7, 0x98(r31)
    stb r5, 0xac(r31)
    stw r7, 0xc0(r31)
    stb r7, 0xf4(r31)
    stfs f1, 0xd8(r31)
    stfs f1, 0xd4(r31)
    stfs f1, 0xd0(r31)
    stfs f1, 0xe4(r31)
    stfs f1, 0xe0(r31)
    stfs f1, 0xdc(r31)
    stfs f1, 0x10c(r31)
    stfs f1, 0x110(r31)
    stfs f0, 0x114(r31)
    stfs f1, 0x120(r31)
    stfs f1, 0x11c(r31)
    stfs f1, 0x118(r31)
    stw r0, 0x20(r31)
    stw r7, 0x24(r31)
    stw r7, 0x2c(r31)
    stw r7, 0x28(r31)
    lhz r0, 0x6(r31)
    rlwinm r0, r0, 0, 16, 30
    sth r0, 0x6(r31)
    L_00000324:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
