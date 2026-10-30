#include "types.h"

extern void fn_800317AC();
extern u8 lbl_16_rodata_23C[];
extern u8 lbl_16_rodata_26C[];
extern u8 lbl_16_rodata_2AC[];
extern u8 lbl_16_rodata_2B0[];

asm void fn_16_1E78(void) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r4, 0xe0(r3)
    cmplwi r4, 0x0
    beq L_00001EAC
    lwz r3, 0x0(r4)
    lwz r0, 0xe4(r31)
    cmplw r3, r0
    bne L_00001EAC
    b L_00001EB0
    L_00001EAC:
    li r4, 0x0
    L_00001EB0:
    cmplwi r4, 0x0
    beq L_00001F08
    lha r0, 0xde(r4)
    cmpwi r0, 0x0
    ble L_00001F08
    lis r3, lbl_16_rodata_23C@ha
    lfs f2, 0x328(r4)
    lfs f0, lbl_16_rodata_23C@l(r3)
    lfs f1, 0x84(r31)
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne L_00001EEC
    lis r3, lbl_16_rodata_2AC@ha
    lfs f2, lbl_16_rodata_2AC@l(r3)
    b L_00001EF4
    L_00001EEC:
    lis r3, lbl_16_rodata_2B0@ha
    lfs f2, lbl_16_rodata_2B0@l(r3)
    L_00001EF4:
    lis r4, lbl_16_rodata_26C@ha
    li r3, 0x44c
    lfs f3, lbl_16_rodata_26C@l(r4)
    bl fn_800317AC
    stfs f1, 0x84(r31)
    L_00001F08:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
