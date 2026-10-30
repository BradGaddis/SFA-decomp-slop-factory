#include "types.h"

extern void fn_8001EEC0();
extern void fn_80020FD4();
extern void fn_8005E564();
extern void fn_80091020();
extern void fn_80091E9C();
extern void fn_800EB088();
extern u8 lbl_14_rodata_A8[];
extern u8 lbl_14_rodata_B8[];
extern u8 lbl_80385C90[];

asm void fn_14_2EA8(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mr r27, r3
    lis r3, lbl_14_rodata_A8@ha
    mr r28, r4
    lfs f0, lbl_14_rodata_A8@l(r3)
    mr r29, r5
    lwz r6, 0x10(r27)
    lfs f1, 0x104(r6)
    mr r30, r6
    lwz r3, 0x10(r6)
    fcmpo cr0, f1, f0
    lwz r31, 0x10(r3)
    ble L_0000304C
    lha r0, 0xde(r6)
    cmpwi r0, 0x0
    ble L_00003054
    mr r3, r28
    bl fn_8001EEC0
    lbz r4, 0x2a(r28)
    mr r26, r3
    addi r3, r29, 0x8
    li r5, 0x5
    li r6, 0x0
    bl fn_800EB088
    lhz r0, 0xe2(r30)
    add r0, r0, r26
    sth r0, 0xe2(r30)
    lha r0, 0xde(r30)
    subf r0, r26, r0
    sth r0, 0xde(r30)
    lha r0, 0xde(r30)
    cmpwi r0, 0x0
    bgt L_00002F5C
    lbz r0, 0x10e(r31)
    cmplwi r0, 0x0
    bne L_00002F54
    lbz r3, 0x100(r30)
    addi r0, r3, 0x1
    stb r0, 0x10e(r31)
    b L_00002F5C
    L_00002F54:
    li r0, 0x1
    sth r0, 0xde(r30)
    L_00002F5C:
    lha r0, 0xde(r30)
    cmpwi r0, 0x0
    bgt L_00003014
    li r0, 0x0
    mr r3, r30
    sth r0, 0xde(r30)
    mr r5, r28
    mr r6, r29
    li r4, 0x6
    bl fn_80020FD4
    lis r4, lbl_14_rodata_A8@ha
    lwz r3, 0x138(r31)
    lfs f1, lbl_14_rodata_A8@l(r4)
    bl fn_80091020
    lis r3, lbl_14_rodata_B8@ha
    lis r4, lbl_14_rodata_A8@ha
    addi r5, r3, lbl_14_rodata_B8@l
    lfs f2, lbl_14_rodata_A8@l(r4)
    lfs f1, 0x0(r5)
    li r3, 0x46
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    bl fn_80091E9C
    lbz r0, 0x10f(r31)
    cmplwi r0, 0x0
    bne L_00003054
    lis r3, lbl_14_rodata_B8@ha
    lis r4, lbl_14_rodata_A8@ha
    addi r5, r3, lbl_14_rodata_B8@l
    lfs f2, lbl_14_rodata_A8@l(r4)
    lfs f1, 0x0(r5)
    li r3, 0x4f
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    bl fn_80091E9C
    lis r3, lbl_80385C90@ha
    lbz r0, lbl_80385C90@l(r3)
    cmplwi r0, 0x0
    bne L_00003054
    mr r3, r31
    addi r4, r27, 0x70
    li r5, 0x14
    bl fn_8005E564
    b L_00003054
    L_00003014:
    lis r4, lbl_14_rodata_B8@ha
    lis r3, lbl_14_rodata_A8@ha
    addi r5, r4, lbl_14_rodata_B8@l
    li r0, 0x1
    addi r4, r3, lbl_14_rodata_A8@l
    stb r0, 0x102(r30)
    lfs f1, 0x0(r5)
    li r3, 0x45
    lfs f2, 0x0(r4)
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    bl fn_80091E9C
    b L_00003054
    L_0000304C:
    li r0, 0x1
    stb r0, 0x112(r31)
    L_00003054:
    lmw r26, 0x8(r1)
    li r3, 0x0
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
