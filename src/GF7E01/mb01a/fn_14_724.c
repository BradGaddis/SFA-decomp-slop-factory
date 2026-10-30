#include "types.h"

extern void fn_14_AB4();
extern u8 jumptable_14_data_3AC[];
extern u8 lbl_14_rodata_A8[];
extern u8 lbl_14_rodata_B8[];
extern u8 lbl_14_rodata_C8[];
extern u8 lbl_14_rodata_CC[];
extern u8 lbl_14_rodata_D0[];
extern u8 lbl_802A2D20[];
extern u8 lbl_80385B08[];

asm void fn_14_724(void) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r0, 0xf4(r3)
    cmplwi r0, 0x8
    bgt L_00000AA0
    lis r4, jumptable_14_data_3AC@ha
    slwi r0, r0, 2
    addi r4, r4, jumptable_14_data_3AC@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    li r0, 0x1
    lis r3, lbl_14_rodata_B8@ha
    stw r0, 0xf4(r31)
    li r0, 0x0
    addi r4, r3, lbl_14_rodata_B8@l
    lis r3, lbl_802A2D20@ha
    stb r0, 0xf9(r31)
    addi r3, r3, lbl_802A2D20@l
    lfs f0, 0x0(r4)
    stb r0, 0xfa(r31)
    stfs f0, 0xfc(r31)
    lbz r0, 0x45(r3)
    cmplwi r0, 0x0
    bne L_000007A8
    lis r3, lbl_14_rodata_C8@ha
    lfs f1, 0xfc(r31)
    lfs f0, lbl_14_rodata_C8@l(r3)
    fadds f0, f1, f0
    stfs f0, 0xfc(r31)
    L_000007A8:
    li r0, 0x0
    stb r0, 0x111(r31)
    stb r0, 0x112(r31)
    stw r0, 0x114(r31)
    stw r0, 0x118(r31)
    b L_00000AA0
    lis r4, lbl_80385B08@ha
    lis r3, lbl_14_rodata_B8@ha
    lfs f2, 0xfc(r31)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_14_rodata_B8@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0xfc(r31)
    lfs f1, 0xfc(r31)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_000007F4
    li r0, 0x1
    stb r0, 0x124(r31)
    L_000007F4:
    lis r3, lbl_14_rodata_A8@ha
    lfs f1, 0xfc(r31)
    lfs f0, lbl_14_rodata_A8@l(r3)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00000AA0
    li r3, 0x1
    li r0, 0x2
    stb r3, 0xf8(r31)
    stb r3, 0xfa(r31)
    stb r3, 0xf9(r31)
    stw r0, 0xf4(r31)
    b L_00000AA0
    lbz r0, 0xfa(r31)
    cmplwi r0, 0x0
    bne L_00000AA0
    li r0, 0x0
    lis r3, lbl_14_rodata_A8@ha
    stb r0, 0xf8(r31)
    li r5, 0x1
    addi r4, r3, lbl_14_rodata_A8@l
    lis r3, lbl_802A2D20@ha
    stb r5, 0xfa(r31)
    li r0, 0x3
    lfs f0, 0x0(r4)
    addi r3, r3, lbl_802A2D20@l
    stb r5, 0xf9(r31)
    stw r0, 0xf4(r31)
    stfs f0, 0xfc(r31)
    lbz r0, 0x35(r3)
    cmplwi r0, 0x0
    bne L_00000AA0
    lis r3, lbl_14_rodata_CC@ha
    lfs f1, 0xfc(r31)
    lfs f0, lbl_14_rodata_CC@l(r3)
    fadds f0, f1, f0
    stfs f0, 0xfc(r31)
    b L_00000AA0
    lis r4, lbl_80385B08@ha
    lis r3, lbl_14_rodata_A8@ha
    lfs f2, 0xfc(r31)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_14_rodata_A8@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0xfc(r31)
    lfs f1, 0xfc(r31)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00000AA0
    stfs f0, 0x11c(r31)
    li r3, 0x0
    li r0, 0x4
    stb r3, 0xfa(r31)
    stw r0, 0xf4(r31)
    b L_00000AA0
    bl fn_14_AB4
    cmplwi r3, 0x0
    beq L_00000AA0
    lbz r0, 0x10f(r31)
    cmplwi r0, 0x0
    bne L_00000900
    li r3, 0x8
    li r0, 0x1
    stb r3, 0xf8(r31)
    stb r0, 0xfa(r31)
    stb r0, 0xf9(r31)
    b L_00000928
    L_00000900:
    rlwinm. r0, r0, 0, 30, 30
    bne L_00000928
    li r0, 0xc
    lis r3, lbl_14_rodata_D0@ha
    stb r0, 0xf8(r31)
    li r0, 0x1
    lfs f0, lbl_14_rodata_D0@l(r3)
    stb r0, 0xfa(r31)
    stb r0, 0xf9(r31)
    stfs f0, 0x100(r31)
    L_00000928:
    li r3, 0x5
    li r0, 0x0
    stw r3, 0xf4(r31)
    stb r0, 0xe5(r31)
    b L_00000AA0
    bl fn_14_AB4
    cmplwi r3, 0x0
    beq L_00000AA0
    lbz r0, 0x10f(r31)
    cmplwi r0, 0x0
    bne L_0000096C
    li r3, 0x7
    li r0, 0x1
    stb r3, 0xf8(r31)
    stb r0, 0xfa(r31)
    stb r0, 0xf9(r31)
    b L_00000994
    L_0000096C:
    clrlwi. r0, r0, 31
    bne L_00000994
    li r0, 0xb
    lis r3, lbl_14_rodata_D0@ha
    stb r0, 0xf8(r31)
    li r0, 0x1
    lfs f0, lbl_14_rodata_D0@l(r3)
    stb r0, 0xfa(r31)
    stb r0, 0xf9(r31)
    stfs f0, 0x100(r31)
    L_00000994:
    li r3, 0x6
    li r0, 0x0
    stw r3, 0xf4(r31)
    stb r0, 0xe5(r31)
    b L_00000AA0
    bl fn_14_AB4
    cmplwi r3, 0x0
    beq L_00000AA0
    lbz r0, 0x10f(r31)
    cmplwi r0, 0x0
    bne L_000009D8
    li r3, 0x6
    li r0, 0x1
    stb r3, 0xf8(r31)
    stb r0, 0xfa(r31)
    stb r0, 0xf9(r31)
    b L_00000A14
    L_000009D8:
    clrlwi. r0, r0, 31
    bne L_000009F4
    li r3, 0x9
    li r0, 0x1
    stb r3, 0xf8(r31)
    stb r0, 0xfa(r31)
    stb r0, 0xf9(r31)
    L_000009F4:
    lbz r0, 0x10f(r31)
    rlwinm. r0, r0, 0, 30, 30
    bne L_00000A14
    li r3, 0xa
    li r0, 0x1
    stb r3, 0xf8(r31)
    stb r0, 0xfa(r31)
    stb r0, 0xf9(r31)
    L_00000A14:
    li r4, 0x0
    stb r4, 0xe5(r31)
    lwz r3, 0x118(r31)
    addi r0, r3, 0x1
    stw r0, 0x118(r31)
    lwz r0, 0x118(r31)
    cmpwi r0, 0x2
    blt L_00000A50
    lbz r0, 0x10f(r31)
    cmplwi r0, 0x0
    bne L_00000A50
    stw r4, 0x118(r31)
    li r0, 0x7
    stw r0, 0xf4(r31)
    b L_00000AA0
    L_00000A50:
    li r0, 0x4
    stw r0, 0xf4(r31)
    b L_00000AA0
    bl fn_14_AB4
    cmplwi r3, 0x0
    beq L_00000AA0
    li r4, 0x1
    li r3, 0x4
    stb r4, 0xf8(r31)
    li r0, 0x0
    stb r4, 0xfa(r31)
    stb r4, 0xf9(r31)
    stw r3, 0xf4(r31)
    stb r0, 0xe5(r31)
    b L_00000AA0
    lbz r0, 0xfa(r31)
    cmplwi r0, 0x0
    bne L_00000AA0
    li r0, 0x4
    stw r0, 0xf4(r31)
    L_00000AA0:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
