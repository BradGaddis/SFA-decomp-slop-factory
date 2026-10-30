#include "types.h"

extern void fn_800317AC();
extern u8 lbl_16_rodata_26C[];
extern u8 lbl_16_rodata_2B8[];
extern u8 lbl_16_rodata_2BC[];

asm void fn_16_20D8(void) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r4, 0xec(r3)
    cmplwi r4, 0x0
    beq L_0000210C
    lwz r3, 0x0(r4)
    lwz r0, 0xf0(r31)
    cmplw r3, r0
    bne L_0000210C
    b L_00002110
    L_0000210C:
    li r4, 0x0
    L_00002110:
    cmplwi r4, 0x0
    beq L_00002168
    lwz r0, 0x34(r4)
    cmpwi r0, 0x2
    bne L_0000213C
    lhz r0, 0x6(r31)
    lis r3, lbl_16_rodata_2B8@ha
    lfs f2, lbl_16_rodata_2B8@l(r3)
    ori r0, r0, 0x2
    sth r0, 0x6(r31)
    b L_00002150
    L_0000213C:
    lhz r0, 0x6(r31)
    lis r3, lbl_16_rodata_2BC@ha
    lfs f2, lbl_16_rodata_2BC@l(r3)
    rlwinm r0, r0, 0, 31, 29
    sth r0, 0x6(r31)
    L_00002150:
    lis r3, lbl_16_rodata_26C@ha
    lfs f1, 0x84(r31)
    lfs f3, lbl_16_rodata_26C@l(r3)
    li r3, 0x96
    bl fn_800317AC
    stfs f1, 0x84(r31)
    L_00002168:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
