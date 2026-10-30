#include "types.h"

extern void fn_14_724();
extern void fn_8001D1FC();
extern void fn_8003BF68();
extern void fn_8003C4D4();
extern void fn_800FCC9C();
extern u8 lbl_14_rodata_A8[];
extern u8 lbl_14_rodata_B4[];
extern u8 lbl_14_rodata_B8[];
extern u8 lbl_14_rodata_BC[];
extern u8 lbl_14_rodata_C0[];
extern u8 lbl_802A2B60[];
extern u8 lbl_80385B00[];
extern u8 lbl_80385B08[];

asm void fn_14_3E4(void) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr r31, r3
    lbz r0, 0x110(r3)
    cmplwi r0, 0x3
    beq L_0000041C
    lis r3, lbl_80385B08@ha
    lfs f1, 0x11c(r31)
    lfs f0, lbl_80385B08@l(r3)
    fadds f0, f1, f0
    stfs f0, 0x11c(r31)
    b L_00000468
    L_0000041C:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_14_rodata_A8@ha
    lfs f2, 0x120(r31)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_14_rodata_A8@l(r3)
    fadds f1, f2, f1
    stfs f1, 0x120(r31)
    lfs f1, 0x120(r31)
    fcmpo cr0, f1, f0
    ble L_00000468
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lbz r0, 0x142(r3)
    cmplwi r0, 0x5
    bne L_00000468
    lbz r0, 0x177(r3)
    clrlwi. r0, r0, 31
    bne L_00000468
    bl fn_8001D1FC
    L_00000468:
    mr r3, r31
    bl fn_14_724
    lbz r0, 0x111(r31)
    cmplwi r0, 0x0
    beq L_00000494
    lbz r0, 0x112(r31)
    cmplwi r0, 0x0
    beq L_00000494
    lwz r3, 0x114(r31)
    addi r0, r3, 0x1
    stw r0, 0x114(r31)
    L_00000494:
    li r0, 0x0
    stb r0, 0x112(r31)
    lbz r0, 0x124(r31)
    cmplwi r0, 0x0
    beq L_00000500
    lwz r8, 0x128(r31)
    lis r4, 0x4330
    lwz r7, 0x12c(r31)
    lis r5, lbl_14_rodata_C0@ha
    lwz r3, 0x130(r31)
    addi r6, r5, lbl_14_rodata_C0@l
    lwz r0, 0x134(r31)
    add r5, r8, r7
    xoris r5, r5, 0x8000
    stw r4, 0x18(r1)
    add r0, r3, r0
    lfd f2, 0x0(r6)
    xoris r0, r0, 0x8000
    stw r5, 0x1c(r1)
    lfd f0, 0x18(r1)
    stw r0, 0x24(r1)
    fsubs f1, f0, f2
    stw r4, 0x20(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f2
    fdivs f1, f1, f0
    bl fn_800FCC9C
    L_00000500:
    lwz r4, 0xc4(r31)
    lwz r0, 0xc8(r31)
    lwz r3, 0x0(r4)
    cmplw r3, r0
    bne L_000005A0
    lfs f0, 0x2b4(r4)
    lis r3, lbl_80385B00@ha
    addi r4, r3, lbl_80385B00@l
    stfs f0, 0xcc(r31)
    lwz r3, 0xc4(r31)
    lfs f0, 0x2b8(r3)
    stfs f0, 0xd0(r31)
    lwz r3, 0xc4(r31)
    lfs f0, 0x2bc(r3)
    stfs f0, 0xd4(r31)
    lwz r3, 0xc4(r31)
    lfs f0, 0x80(r3)
    stfs f0, 0xd8(r31)
    lwz r3, 0xc4(r31)
    lfs f0, 0x84(r3)
    stfs f0, 0xdc(r31)
    lwz r3, 0xc4(r31)
    lfs f0, 0x88(r3)
    stfs f0, 0xe0(r31)
    lfs f1, 0xe8(r31)
    lfs f0, 0xf0(r31)
    lwz r3, 0xc4(r31)
    fmuls f1, f1, f0
    lfs f2, 0x0(r4)
    lfs f0, 0x2b4(r3)
    fmadds f0, f2, f1, f0
    stfs f0, 0x2b4(r3)
    lwz r3, 0xc4(r31)
    lfs f1, 0xec(r31)
    lfs f0, 0xf0(r31)
    lfs f2, 0x0(r4)
    fmuls f1, f1, f0
    lfs f0, 0x2b8(r3)
    fmadds f0, f2, f1, f0
    stfs f0, 0x2b8(r3)
    L_000005A0:
    lis r3, lbl_14_rodata_A8@ha
    lfs f3, 0xf0(r31)
    lfs f2, lbl_14_rodata_A8@l(r3)
    fcmpo cr0, f3, f2
    ble L_000005DC
    lis r4, lbl_14_rodata_B4@ha
    lis r3, lbl_80385B00@ha
    lfs f1, lbl_14_rodata_B4@l(r4)
    lfs f0, lbl_80385B00@l(r3)
    fnmsubs f0, f1, f0, f3
    stfs f0, 0xf0(r31)
    lfs f0, 0xf0(r31)
    fcmpo cr0, f0, f2
    bge L_000005DC
    stfs f2, 0xf0(r31)
    L_000005DC:
    lis r3, lbl_14_rodata_A8@ha
    lfs f0, 0x100(r31)
    lfs f2, lbl_14_rodata_A8@l(r3)
    fcmpo cr0, f0, f2
    ble L_000006B4
    lis r4, lbl_80385B08@ha
    lis r3, lbl_14_rodata_B8@ha
    lfs f2, 0x104(r31)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_14_rodata_B8@l(r3)
    fadds f1, f2, f1
    stfs f1, 0x104(r31)
    lfs f1, 0x104(r31)
    fcmpo cr0, f1, f0
    ble L_0000061C
    stfs f0, 0x104(r31)
    L_0000061C:
    lis r3, lbl_14_rodata_BC@ha
    lfs f1, 0x100(r31)
    lfs f0, lbl_14_rodata_BC@l(r3)
    fcmpo cr0, f1, f0
    ble L_0000066C
    lfs f1, 0x80(r31)
    addi r3, r31, 0x108
    lfs f0, 0xd8(r31)
    addi r4, r1, 0x8
    fsubs f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x84(r31)
    lfs f0, 0xdc(r31)
    fsubs f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x88(r31)
    lfs f0, 0xe0(r31)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    bl fn_8003C4D4
    L_0000066C:
    lha r4, 0x108(r31)
    li r3, 0x0
    lfs f1, 0x104(r31)
    li r5, 0x1
    bl fn_8003BF68
    stw r3, 0x90(r31)
    li r3, 0x0
    li r5, 0x1
    lha r4, 0x10a(r31)
    lfs f1, 0x104(r31)
    bl fn_8003BF68
    stw r3, 0x94(r31)
    lis r3, lbl_80385B00@ha
    lfs f1, 0x100(r31)
    lfs f0, lbl_80385B00@l(r3)
    fsubs f0, f1, f0
    stfs f0, 0x100(r31)
    b L_00000710
    L_000006B4:
    lfs f1, 0x104(r31)
    fcmpo cr0, f1, f2
    ble L_00000710
    lis r3, lbl_80385B08@ha
    lfs f0, lbl_80385B08@l(r3)
    fsubs f0, f1, f0
    stfs f0, 0x104(r31)
    lfs f0, 0x104(r31)
    fcmpo cr0, f0, f2
    bge L_000006E0
    stfs f2, 0x104(r31)
    L_000006E0:
    lha r4, 0x108(r31)
    li r3, 0x0
    lfs f1, 0x104(r31)
    li r5, 0x1
    bl fn_8003BF68
    stw r3, 0x90(r31)
    li r3, 0x0
    li r5, 0x1
    lha r4, 0x10a(r31)
    lfs f1, 0x104(r31)
    bl fn_8003BF68
    stw r3, 0x94(r31)
    L_00000710:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}
