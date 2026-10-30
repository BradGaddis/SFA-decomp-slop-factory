#include "types.h"

extern void fn_80015884();
extern void fn_800D2D78();
extern void fn_800D2EF8();
extern void fn_800D335C();
extern u8 lbl_14_rodata_160[];
extern u8 lbl_14_rodata_17C[];
extern u8 lbl_14_rodata_198[];
extern u8 lbl_14_rodata_19C[];
extern u8 lbl_14_rodata_1A0[];
extern u8 lbl_14_rodata_1A4[];
extern u8 lbl_14_rodata_1A8[];
extern u8 lbl_14_rodata_1AC[];
extern u8 lbl_14_rodata_1B0[];
extern u8 lbl_14_rodata_A8[];

asm void fn_14_318C(void) {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stw r31, 0x5c(r1)
    stw r30, 0x58(r1)
    mr r30, r3
    lis r3, lbl_14_rodata_A8@ha
    lwz r4, 0x10(r30)
    lfs f0, lbl_14_rodata_A8@l(r3)
    lfs f1, 0x104(r4)
    fcmpo cr0, f1, f0
    ble L_000031D4
    lha r0, 0xde(r4)
    cmpwi r0, 0x0
    ble L_000031D4
    li r0, 0x1e
    stb r0, 0xcc(r30)
    b L_000031DC
    L_000031D4:
    li r0, 0x7
    stb r0, 0xcc(r30)
    L_000031DC:
    lwz r0, 0x34(r30)
    cmpwi r0, 0x0
    beq L_000031EC
    b L_000033B0
    L_000031EC:
    lwz r31, 0x10(r30)
    lha r0, 0xde(r31)
    cmpwi r0, 0x0
    bgt L_000033A8
    lis r3, lbl_14_rodata_A8@ha
    lis r4, lbl_14_rodata_198@ha
    addi r5, r3, lbl_14_rodata_A8@l
    lfs f0, lbl_14_rodata_198@l(r4)
    lfs f1, 0x0(r5)
    addi r3, r1, 0x40
    stfs f0, 0x54(r1)
    addi r4, r1, 0x4c
    addi r5, r30, 0x40
    stfs f1, 0x4c(r1)
    stfs f1, 0x50(r1)
    bl fn_80015884
    lis r3, lbl_14_rodata_160@ha
    mr r5, r30
    addi r4, r3, lbl_14_rodata_160@l
    addi r3, r1, 0x38
    lfs f1, 0x0(r4)
    addi r7, r1, 0x40
    li r4, 0x0
    li r6, 0x17
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lis r3, lbl_14_rodata_19C@ha
    mr r5, r30
    addi r4, r3, lbl_14_rodata_19C@l
    addi r3, r1, 0x30
    lfs f1, 0x0(r4)
    addi r4, r31, 0x14c
    addi r7, r1, 0x4c
    li r6, 0x7
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lwz r5, 0x14c(r31)
    addi r3, r1, 0x28
    lwz r0, 0x150(r31)
    addi r4, r30, 0x40
    stw r5, 0x28(r1)
    stw r0, 0x2c(r1)
    bl fn_800D2EF8
    lis r3, lbl_14_rodata_1A0@ha
    lis r4, lbl_14_rodata_17C@ha
    addi r5, r3, lbl_14_rodata_1A0@l
    lfs f0, lbl_14_rodata_17C@l(r4)
    lfs f1, 0x0(r5)
    lis r3, lbl_14_rodata_1A4@ha
    stfs f0, 0x50(r1)
    mr r5, r30
    addi r4, r31, 0x154
    addi r7, r1, 0x4c
    stfs f1, 0x4c(r1)
    li r6, 0x3a
    lfs f1, lbl_14_rodata_1A4@l(r3)
    addi r3, r1, 0x20
    stfs f0, 0x54(r1)
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lwz r5, 0x154(r31)
    addi r3, r1, 0x18
    lwz r0, 0x158(r31)
    addi r4, r30, 0x70
    stw r5, 0x18(r1)
    stw r0, 0x1c(r1)
    bl fn_800D2D78
    lis r6, lbl_14_rodata_1A8@ha
    lis r5, lbl_14_rodata_1AC@ha
    lis r4, lbl_14_rodata_1B0@ha
    lis r3, lbl_14_rodata_1A4@ha
    addi r7, r6, lbl_14_rodata_1A8@l
    addi r6, r5, lbl_14_rodata_1AC@l
    addi r5, r4, lbl_14_rodata_1B0@l
    lfs f1, 0x0(r7)
    lfs f2, 0x0(r6)
    addi r4, r3, lbl_14_rodata_1A4@l
    lfs f0, 0x0(r5)
    mr r5, r30
    stfs f1, 0x4c(r1)
    addi r3, r1, 0x10
    lfs f1, 0x0(r4)
    addi r4, r31, 0x15c
    stfs f2, 0x50(r1)
    addi r7, r1, 0x4c
    li r6, 0x3a
    li r8, 0x0
    stfs f0, 0x54(r1)
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lwz r5, 0x15c(r31)
    addi r3, r1, 0x8
    lwz r0, 0x160(r31)
    addi r4, r30, 0x70
    stw r5, 0x8(r1)
    stw r0, 0xc(r1)
    bl fn_800D2D78
    lhz r0, 0x6(r30)
    rlwinm r0, r0, 0, 16, 29
    sth r0, 0x6(r30)
    lwz r3, 0x34(r30)
    addi r0, r3, 0x1
    stw r0, 0x34(r30)
    b L_000033B0
    L_000033A8:
    lfs f0, 0xe8(r31)
    stfs f0, 0xe8(r30)
    L_000033B0:
    lwz r0, 0x64(r1)
    lwz r31, 0x5c(r1)
    lwz r30, 0x58(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}
