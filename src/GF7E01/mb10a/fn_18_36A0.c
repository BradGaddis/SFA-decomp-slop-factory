#include "types.h"

extern void fn_8001EEC0();
extern void fn_80020FD4();
extern void fn_8009145C();
extern void fn_800EB088();
extern u8 lbl_18_rodata_74[];
extern u8 lbl_18_rodata_7C[];

asm void fn_18_36A0(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    lbz r0, 0x2a(r4)
    stmw r26, 0x8(r1)
    mr r28, r4
    cmplwi r0, 0x3
    mr r27, r3
    mr r29, r5
    bgt L_000037D4
    lwz r31, 0x100(r27)
    lwz r3, 0x114(r31)
    lwz r0, 0x110(r31)
    or r0, r3, r0
    rlwinm. r0, r0, 0, 17, 17
    beq L_000037D4
    lbz r0, 0xd5(r31)
    cmplwi r0, 0x0
    beq L_000037D4
    lwz r3, 0xc0(r31)
    lha r0, 0x268(r3)
    cmpwi r0, 0x0
    ble L_000037D4
    lwz r30, 0x10(r27)
    lha r0, 0xde(r30)
    cmpwi r0, 0x0
    ble L_000037D4
    mr r3, r28
    bl fn_8001EEC0
    lbz r4, 0x2a(r28)
    mr r26, r3
    addi r3, r29, 0x8
    li r5, 0x5
    li r6, 0x0
    bl fn_800EB088
    lis r4, lbl_18_rodata_7C@ha
    lis r3, lbl_18_rodata_74@ha
    addi r5, r4, lbl_18_rodata_7C@l
    lfs f2, lbl_18_rodata_74@l(r3)
    lfs f1, 0x0(r5)
    addi r4, r29, 0x8
    li r3, 0x36
    li r5, 0x0
    li r6, 0x0
    bl fn_8009145C
    lhz r0, 0xe2(r30)
    add r0, r0, r26
    sth r0, 0xe2(r30)
    lha r0, 0xde(r30)
    subf r0, r26, r0
    sth r0, 0xde(r30)
    lha r0, 0xde(r30)
    cmpwi r0, 0x0
    bgt L_000037C8
    li r0, 0x0
    mr r3, r30
    sth r0, 0xde(r30)
    mr r5, r28
    mr r6, r29
    li r4, 0x6
    bl fn_80020FD4
    lhz r4, 0x6(r27)
    lis r3, lbl_18_rodata_74@ha
    li r0, 0x1
    lfs f0, lbl_18_rodata_74@l(r3)
    rlwinm r4, r4, 0, 31, 29
    sth r4, 0x6(r27)
    stb r0, 0x108(r31)
    lwz r3, 0xc0(r31)
    stb r0, 0x261(r3)
    stfs f0, 0xfc(r31)
    stfs f0, 0xf8(r31)
    stfs f0, 0xf4(r31)
    b L_000037D4
    L_000037C8:
    lis r3, lbl_18_rodata_7C@ha
    lfs f0, lbl_18_rodata_7C@l(r3)
    stfs f0, 0xe8(r30)
    L_000037D4:
    lmw r26, 0x8(r1)
    li r3, 0x0
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
