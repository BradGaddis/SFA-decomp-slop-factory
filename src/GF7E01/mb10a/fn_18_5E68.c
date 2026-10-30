#include "types.h"

extern void fn_8003C754();
extern void fn_80099F6C();
extern void fn_8015F1BC();
extern u8 lbl_18_data_8[];
extern u8 lbl_18_rodata_160[];
extern u8 lbl_18_rodata_16C[];
extern u8 lbl_18_rodata_74[];

asm void fn_18_5E68(void) {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    li r0, 0x0
    stmw r27, 0x3c(r1)
    mr r29, r3
    lwz r3, 0x3c(r3)
    cmplwi r3, 0x0
    beq L_00005EA0
    lwz r4, 0x0(r3)
    lwz r3, 0x50(r29)
    cmplw r4, r3
    beq L_00005EA0
    stw r0, 0x3c(r29)
    L_00005EA0:
    lwz r3, 0x40(r29)
    cmplwi r3, 0x0
    beq L_00005EC0
    lwz r4, 0x0(r3)
    lwz r3, 0x54(r29)
    cmplw r4, r3
    beq L_00005EC0
    stw r0, 0x40(r29)
    L_00005EC0:
    addi r5, r29, 0x8
    lwz r3, 0x44(r29)
    cmplwi r3, 0x0
    beq L_00005EE4
    lwz r4, 0x0(r3)
    lwz r3, 0x50(r5)
    cmplw r4, r3
    beq L_00005EE4
    stw r0, 0x3c(r5)
    L_00005EE4:
    lwz r3, 0x40(r5)
    cmplwi r3, 0x0
    beq L_00005F04
    lwz r4, 0x0(r3)
    lwz r3, 0x54(r5)
    cmplw r4, r3
    beq L_00005F04
    stw r0, 0x40(r5)
    L_00005F04:
    lwz r3, 0x44(r5)
    cmplwi r3, 0x0
    beq L_00005F24
    lwz r4, 0x0(r3)
    lwz r3, 0x58(r5)
    cmplw r4, r3
    beq L_00005F24
    stw r0, 0x44(r5)
    L_00005F24:
    lwz r3, 0x38(r29)
    lbz r0, 0xe9(r3)
    cmplwi r0, 0x0
    beq L_00006030
    lis r3, lbl_18_data_8@ha
    mr r31, r29
    addi r30, r3, lbl_18_data_8@l
    li r27, 0x0
    li r28, 0x0
    L_00005F48:
    lwz r0, 0x3c(r31)
    cmplwi r0, 0x0
    bne L_00006014
    lwz r3, 0x38(r29)
    lfs f1, 0xc8(r3)
    lfs f2, 0xd0(r3)
    bl fn_8015F1BC
    lis r4, lbl_18_rodata_16C@ha
    lha r5, 0x0(r30)
    addis r6, r3, 0x1
    li r0, 0x0
    addi r3, r4, lbl_18_rodata_16C@l
    stw r0, 0x2c(r1)
    add r4, r6, r5
    lfs f0, 0x0(r3)
    addi r0, r4, -0x8000
    addi r3, r1, 0x1c
    stw r0, 0x28(r1)
    addi r4, r1, 0x28
    stfs f0, 0x30(r1)
    bl fn_8003C754
    lis r3, lbl_18_rodata_160@ha
    li r8, 0x0
    addi r4, r3, lbl_18_rodata_160@l
    lwz r0, 0x28(r1)
    lfs f1, 0x0(r4)
    lis r3, lbl_18_rodata_74@ha
    lfs f2, 0x20(r1)
    addi r4, r1, 0x1c
    lfs f0, lbl_18_rodata_74@l(r3)
    mr r3, r29
    fsubs f1, f2, f1
    sth r8, 0x8(r1)
    addi r5, r1, 0x8
    addi r6, r1, 0x10
    sth r0, 0xa(r1)
    li r7, 0x0
    stfs f1, 0x20(r1)
    sth r8, 0xc(r1)
    stfs f0, 0x18(r1)
    stfs f0, 0x14(r1)
    stfs f0, 0x10(r1)
    bl fn_80099F6C
    stw r3, 0x3c(r31)
    addi r27, r27, 0x1
    cmpwi r27, 0x5
    addi r30, r30, 0x2
    lwz r3, 0x3c(r31)
    lwz r0, 0x0(r3)
    stw r0, 0x50(r31)
    bge L_00006024
    L_00006014:
    addi r28, r28, 0x1
    addi r31, r31, 0x4
    cmpwi r28, 0x5
    blt L_00005F48
    L_00006024:
    lwz r3, 0x38(r29)
    li r0, 0x0
    stb r0, 0xe9(r3)
    L_00006030:
    lmw r27, 0x3c(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}
