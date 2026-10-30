#include "types.h"

extern void fn_8001EEC0();
extern void fn_8009145C();
extern void fn_800C25B8();
extern void fn_800D2EF8();
extern void fn_800D335C();
extern void fn_800EB088();
extern u8 lbl_16_rodata_23C[];
extern u8 lbl_16_rodata_244[];
extern u8 lbl_16_rodata_27C[];
extern u8 lbl_16_rodata_2B4[];
extern u8 lbl_802A3050[];

asm void fn_16_1F1C(void) {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    mr r30, r5
    stw r29, 0x34(r1)
    mr r29, r4
    stw r28, 0x30(r1)
    mr r28, r3
    lwz r31, 0xec(r3)
    cmplwi r31, 0x0
    beq L_00001F64
    lwz r3, 0x0(r31)
    lwz r0, 0xf0(r28)
    cmplw r3, r0
    bne L_00001F64
    b L_00001F68
    L_00001F64:
    li r31, 0x0
    L_00001F68:
    cmplwi r31, 0x0
    bne L_00001F78
    li r3, 0x0
    b L_000020B8
    L_00001F78:
    mr r3, r29
    bl fn_8001EEC0
    lis r4, lbl_802A3050@ha
    addi r4, r4, lbl_802A3050@l
    lha r0, 0x55e(r4)
    cmpw r3, r0
    bge L_00001FAC
    li r0, 0x1c
    li r3, 0x640
    stb r0, 0x20(r30)
    bl fn_800C25B8
    li r3, 0x0
    b L_000020B8
    L_00001FAC:
    lwz r0, 0x100(r28)
    cmpwi r0, 0x0
    beq L_0000201C
    lha r0, 0x37e(r31)
    lis r4, lbl_16_rodata_27C@ha
    lfs f1, lbl_16_rodata_27C@l(r4)
    mr r5, r28
    add r0, r0, r3
    addi r3, r1, 0x18
    sth r0, 0x37e(r31)
    addi r7, r28, 0x70
    li r4, 0x0
    li r6, 0xc1
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lis r4, lbl_16_rodata_244@ha
    lis r3, lbl_16_rodata_23C@ha
    addi r5, r4, lbl_16_rodata_244@l
    lfs f2, lbl_16_rodata_23C@l(r3)
    lfs f1, 0x0(r5)
    addi r4, r28, 0x70
    li r3, 0x5f
    li r5, 0x0
    li r6, 0x0
    bl fn_8009145C
    b L_000020B4
    L_0000201C:
    lis r4, lbl_16_rodata_23C@ha
    lfs f1, 0x328(r31)
    lfs f0, lbl_16_rodata_23C@l(r4)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_000020B4
    lha r0, 0x37c(r31)
    li r4, 0x0
    add r0, r0, r3
    sth r0, 0x37c(r31)
    stw r4, 0x20(r1)
    b L_00002050
    b L_00002054
    L_00002050:
    li r0, -0x1
    L_00002054:
    lis r3, lbl_16_rodata_2B4@ha
    stw r0, 0x24(r1)
    lfs f1, lbl_16_rodata_2B4@l(r3)
    mr r5, r28
    addi r3, r1, 0x10
    addi r4, r1, 0x20
    li r6, 0xc1
    li r7, 0x0
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lwz r5, 0x20(r1)
    addi r3, r1, 0x8
    lwz r0, 0x24(r1)
    addi r4, r28, 0x40
    stw r5, 0x8(r1)
    stw r0, 0xc(r1)
    bl fn_800D2EF8
    lbz r4, 0x2a(r29)
    addi r3, r30, 0x8
    li r5, 0x5
    li r6, 0x0
    bl fn_800EB088
    L_000020B4:
    li r3, 0x0
    L_000020B8:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    lwz r29, 0x34(r1)
    lwz r28, 0x30(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}
