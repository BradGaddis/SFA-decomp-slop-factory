#include "types.h"

extern void fn_80011CCC();
extern void fn_80025C58();
extern void fn_8003D8A8();
extern void fn_8015D214();
extern void fn_8015D974();
extern u8 lbl_14_data_2BC[];

asm void fn_14_33E4(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x60
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stw r31, -0x4(r12)
    stw r30, -0x8(r12)
    mr r30, r3
    lwz r31, 0x10(r3)
    addi r3, r31, 0x40
    bl fn_8015D214
    lwz r3, 0x100(r30)
    lis r4, lbl_14_data_2BC@ha
    lwz r0, 0x104(r30)
    addi r5, r4, lbl_14_data_2BC@l
    mulli r4, r3, 0x78
    lwz r6, 0x140(r31)
    addi r3, r1, 0x10
    mulli r0, r0, 0xa
    add r4, r5, r4
    add r4, r4, r0
    lha r0, 0x2(r4)
    mulli r0, r0, 0x30
    add r4, r6, r0
    bl fn_80011CCC
    addi r3, r1, 0x10
    bl fn_8015D974
    addi r3, r30, 0x40
    bl fn_8003D8A8
    lhz r0, 0x6(r30)
    rlwinm. r0, r0, 0, 30, 30
    beq L_00003470
    mr r3, r30
    bl fn_80025C58
    L_00003470:
    lwz r10, 0x0(r1)
    lwz r0, 0x4(r10)
    lwz r31, -0x4(r10)
    lwz r30, -0x8(r10)
    mtlr r0
    mr r1, r10
    blr
}
