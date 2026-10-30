#include "types.h"

extern void fn_8001D1FC();
extern void fn_8001EEC0();
extern void fn_80020FD4();
extern void fn_80091E9C();
extern void fn_800B44B4();
extern void fn_800EB088();
extern u8 lbl_15_rodata_C0[];
extern u8 lbl_15_rodata_EC[];
extern u8 lbl_802A2B60[];

asm void fn_15_521C(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r6, lbl_802A2B60@ha
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mr r29, r3
    addi r3, r6, lbl_802A2B60@l
    mr r27, r4
    mr r28, r5
    lbz r0, 0x142(r3)
    lwz r31, 0x10(r29)
    cmplwi r0, 0x5
    lwz r30, 0x10(r31)
    bne L_00005344
    lbz r0, 0x177(r3)
    clrlwi. r0, r0, 31
    bne L_00005344
    lbz r0, 0x12b(r30)
    cmplwi r0, 0x0
    bne L_00005344
    lbz r0, 0x12c(r30)
    cmplwi r0, 0x0
    beq L_00005344
    mr r3, r27
    bl fn_8001EEC0
    lbz r4, 0x2a(r27)
    mr r26, r3
    addi r3, r28, 0x8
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
    lhz r0, 0xe2(r29)
    add r0, r0, r26
    sth r0, 0xe2(r29)
    lha r0, 0xde(r29)
    subf r0, r26, r0
    sth r0, 0xde(r29)
    lwz r0, 0x100(r29)
    add r0, r0, r26
    stw r0, 0x100(r29)
    lha r0, 0xde(r29)
    cmpwi r0, 0x0
    bgt L_0000532C
    li r0, 0x0
    mr r3, r29
    sth r0, 0xde(r29)
    mr r5, r27
    mr r6, r28
    li r4, 0x6
    bl fn_80020FD4
    lhz r3, 0x6(r29)
    li r0, 0x1
    rlwinm r3, r3, 0, 31, 29
    sth r3, 0x6(r29)
    stb r0, 0x12b(r30)
    bl fn_800B44B4
    bl fn_8001D1FC
    b L_00005344
    L_0000532C:
    li r3, 0x1
    stb r3, 0x16c(r31)
    lbz r0, 0x14e(r30)
    cmplwi r0, 0x0
    bne L_00005344
    stb r3, 0x14e(r30)
    L_00005344:
    lmw r26, 0x8(r1)
    li r3, 0x0
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
