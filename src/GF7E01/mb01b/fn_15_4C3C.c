#include "types.h"

extern void fn_8001EEC0();
extern void fn_80020FD4();
extern void fn_80091E9C();
extern void fn_800EB088();
extern u8 lbl_15_rodata_C0[];
extern u8 lbl_15_rodata_EC[];

asm void fn_15_4C3C(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r29, r4
    mr r28, r3
    mr r30, r5
    lwz r4, 0x10(r3)
    lwz r3, 0x10(r4)
    mr r31, r4
    lwz r3, 0x10(r3)
    lbz r0, 0x12d(r3)
    cmplwi r0, 0x0
    beq L_00004D24
    lha r0, 0xde(r4)
    cmpwi r0, 0x0
    ble L_00004D24
    mr r3, r29
    bl fn_8001EEC0
    lbz r4, 0x2a(r29)
    mr r27, r3
    addi r3, r30, 0x8
    li r5, 0x5
    li r6, 0x0
    bl fn_800EB088
    lis r3, lbl_15_rodata_EC@ha
    lis r4, lbl_15_rodata_C0@ha
    addi r5, r3, lbl_15_rodata_EC@l
    lfs f2, lbl_15_rodata_C0@l(r4)
    lfs f1, 0x0(r5)
    li r3, 0x36
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    bl fn_80091E9C
    lhz r0, 0xe2(r31)
    add r0, r0, r27
    sth r0, 0xe2(r31)
    lha r0, 0xde(r31)
    subf r0, r27, r0
    sth r0, 0xde(r31)
    lha r0, 0xde(r31)
    cmpwi r0, 0x0
    bgt L_00004D18
    li r0, 0x0
    mr r3, r31
    sth r0, 0xde(r31)
    mr r5, r29
    mr r6, r30
    li r4, 0x6
    bl fn_80020FD4
    lhz r0, 0x6(r28)
    rlwinm r0, r0, 0, 31, 29
    sth r0, 0x6(r28)
    b L_00004D24
    L_00004D18:
    lis r3, lbl_15_rodata_EC@ha
    lfs f0, lbl_15_rodata_EC@l(r3)
    stfs f0, 0xe8(r31)
    L_00004D24:
    lmw r27, 0xc(r1)
    li r3, 0x0
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
