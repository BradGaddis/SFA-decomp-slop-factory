#include "types.h"

extern void fn_8001FDE0();
extern void fn_8003CE84();
extern void fn_8003CFD0();
extern u8 lbl_15_data_40[];
extern u8 lbl_15_rodata_108[];
extern u8 lbl_15_rodata_C0[];
extern u8 lbl_15_rodata_EC[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385B00[];
extern u8 lbl_80385B08[];
extern u8 lbl_80385C90[];

asm void fn_15_4A50(void) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r4, 0x10(r3)
    lwz r31, 0x10(r4)
    bl fn_8001FDE0
    lha r3, 0xde(r30)
    extsh. r0, r3
    bgt L_00004B70
    lbz r0, 0x105(r30)
    cmplwi r0, 0x0
    bne L_00004AF4
    li r5, 0x1
    lis r3, lbl_80385C90@ha
    stb r5, 0x109(r30)
    addi r4, r3, lbl_80385C90@l
    lis r3, lbl_15_data_40@ha
    lbz r4, 0x0(r4)
    addi r3, r3, lbl_15_data_40@l
    lbz r0, 0x131(r31)
    lbzx r3, r3, r4
    slw r0, r5, r0
    and. r0, r3, r0
    beq L_00004AC0
    stb r5, 0x10a(r30)
    L_00004AC0:
    lbz r4, 0x131(r31)
    li r3, 0x1
    addi r0, r4, 0x1
    stb r0, 0x131(r31)
    lbz r0, 0x104(r30)
    lbz r4, 0x12f(r31)
    slw r0, r3, r0
    or r0, r4, r0
    stb r0, 0x12f(r31)
    stb r3, 0x148(r31)
    lbz r3, 0x105(r30)
    addi r0, r3, 0x1
    stb r0, 0x105(r30)
    L_00004AF4:
    lis r3, lbl_15_rodata_108@ha
    lis r4, lbl_80385B00@ha
    addi r5, r3, lbl_15_rodata_108@l
    lfs f1, lbl_80385B00@l(r4)
    lfs f2, 0x0(r5)
    lis r3, lbl_15_rodata_C0@ha
    lfs f0, 0x100(r30)
    lfs f3, lbl_15_rodata_C0@l(r3)
    fnmsubs f0, f2, f1, f0
    stfs f0, 0x100(r30)
    lfs f0, 0x100(r30)
    fcmpo cr0, f3, f0
    ble L_00004B2C
    b L_00004B30
    L_00004B2C:
    fmr f3, f0
    L_00004B30:
    stfs f3, 0x100(r30)
    lis r3, lbl_15_rodata_C0@ha
    lfs f0, lbl_15_rodata_C0@l(r3)
    lfs f1, 0x100(r30)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00004C24
    lis r3, lbl_802B2900@ha
    mr r4, r30
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CE84
    lis r3, lbl_802B2900@ha
    mr r4, r30
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    b L_00004C24
    L_00004B70:
    lwz r0, 0x13c(r31)
    add r0, r0, r3
    stw r0, 0x13c(r31)
    lbz r0, 0x106(r30)
    cmpwi r0, 0x1
    beq L_00004BD0
    bge L_00004C24
    cmpwi r0, 0x0
    bge L_00004B98
    b L_00004C24
    L_00004B98:
    lbz r0, 0x104(r30)
    li r4, 0x1
    lbz r3, 0x126(r31)
    slw r0, r4, r0
    and. r0, r3, r0
    beq L_00004C24
    lis r3, lbl_15_rodata_EC@ha
    stb r4, 0x108(r30)
    lfs f0, lbl_15_rodata_EC@l(r3)
    stfs f0, 0x10c(r30)
    lbz r3, 0x106(r30)
    addi r0, r3, 0x1
    stb r0, 0x106(r30)
    b L_00004C24
    L_00004BD0:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_15_rodata_C0@ha
    lfs f2, 0x10c(r30)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_15_rodata_C0@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x10c(r30)
    lfs f1, 0x10c(r30)
    fcmpo cr0, f1, f0
    bge L_00004C24
    li r5, 0x1
    li r3, 0x2
    stb r5, 0x107(r30)
    li r0, 0x0
    stb r3, 0x108(r30)
    lbz r3, 0x104(r30)
    lbz r4, 0x126(r31)
    slw r3, r5, r3
    andc r3, r4, r3
    stb r3, 0x126(r31)
    stb r0, 0x106(r30)
    L_00004C24:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
