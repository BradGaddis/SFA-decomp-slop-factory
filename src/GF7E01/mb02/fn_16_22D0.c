#include "types.h"

extern void fn_16_217C();
extern void fn_16_21BC();
extern void fn_8002010C();
extern void fn_80025FD0();
extern void fn_8003D1D4();
extern u8 lbl_16_bss_260[];
extern u8 lbl_16_data_37C[];
extern u8 lbl_16_rodata_140[];
extern u8 lbl_802B2900[];

asm void fn_16_22D0(void) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r5, lbl_16_data_37C@ha
    stw r0, 0x34(r1)
    stmw r24, 0x10(r1)
    mr r24, r3
    mr r25, r4
    lis r4, lbl_16_bss_260@ha
    addi r30, r5, lbl_16_data_37C@l
    lis r3, lbl_802B2900@ha
    slwi r5, r25, 4
    addi r0, r4, lbl_16_bss_260@l
    mr r27, r24
    addi r29, r1, 0x8
    add r28, r0, r5
    addi r31, r3, lbl_802B2900@l
    li r26, 0x0
    L_00002314:
    mr r3, r31
    mr r4, r27
    li r5, -0x1
    li r6, 0x400
    bl fn_8003D1D4
    mr. r27, r3
    beq L_00002430
    lha r5, 0x14(r30)
    li r4, 0x2
    bl fn_8002010C
    lha r0, 0x14(r30)
    cmpwi r0, 0x0
    ble L_00002380
    lha r0, 0x16(r30)
    cmpwi r0, 0x0
    blt L_00002380
    lhz r0, 0xc8(r27)
    mr r3, r27
    mr r5, r24
    li r6, 0x1ff
    ori r0, r0, 0x100
    sth r0, 0xc8(r27)
    lha r4, 0x16(r30)
    bl fn_80025FD0
    lhz r0, 0xc8(r27)
    ori r0, r0, 0x100
    sth r0, 0xc8(r27)
    L_00002380:
    lis r3, fn_16_21BC@ha
    lis r4, fn_16_217C@ha
    addi r0, r3, fn_16_21BC@l
    lis r3, lbl_16_rodata_140@ha
    stw r0, 0x20(r27)
    addi r4, r4, fn_16_217C@l
    li r5, 0x1
    li r0, 0x2
    stw r4, 0x2c(r27)
    addi r4, r3, lbl_16_rodata_140@l
    cmpwi r26, 0x5
    lfs f0, 0x0(r30)
    stfs f0, 0x80(r27)
    lfs f0, 0x4(r30)
    stfs f0, 0x84(r27)
    lfs f0, 0x8(r30)
    stfs f0, 0x88(r27)
    lha r3, 0xc(r30)
    stw r3, 0x90(r27)
    lha r3, 0xe(r30)
    stw r3, 0x94(r27)
    lha r3, 0x10(r30)
    stw r3, 0x98(r27)
    stw r24, 0xe0(r27)
    lha r3, 0x12(r30)
    stw r3, 0xa8(r27)
    lbz r3, 0xb0(r27)
    rlwimi r3, r5, 7, 24, 24
    stb r3, 0xb0(r27)
    stb r0, 0xac(r27)
    stw r25, 0xe4(r27)
    stw r26, 0xe8(r27)
    lwz r3, 0x0(r4)
    lbz r0, 0x4(r4)
    stw r3, 0x8(r1)
    stb r0, 0xc(r1)
    bge L_00002430
    lbz r0, 0x0(r29)
    extsb r0, r0
    cmpwi r0, -0x1
    beq L_00002430
    addi r3, r27, 0x70
    slwi r0, r0, 2
    stwx r3, r28, r0
    L_00002430:
    addi r26, r26, 0x1
    addi r29, r29, 0x1
    cmpwi r26, 0x5
    addi r30, r30, 0x18
    blt L_00002314
    lmw r24, 0x10(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}
