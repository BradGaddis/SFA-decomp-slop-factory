#include "types.h"

extern u8 gTRKExceptionStatus_8029840C[];
extern u8 lbl_8021C510[];
extern u8 lbl_8021C538[];
extern u8 lbl_80383F4C[];
extern void TRKAppendBuffer1_ui64(void);
extern void TRK_flush_cache(void);
extern void fn_801E93CC(void);

asm void fn_801EC408(void) {
    nofralloc
    stwu r1, -0x130(r1)
    mflr r0
    stw r0, 0x134(r1)
    stmw r19, 0xfc(r1)
    mr r23, r4
    cmplwi r23, 0x1f
    mr r27, r3
    mr r24, r5
    mr r25, r6
    mr r26, r7
    ble L_801EC43C
    li r3, 0x701
    b L_801EC82C
    L_801EC43C:
    lis r3, lbl_8021C510@ha
    lis r5, gTRKExceptionStatus_8029840C@ha
    addi r29, r3, lbl_8021C510@l
    lis r4, 0x7c99
    lwz r0, 0x0(r29)
    addi r31, r5, gTRKExceptionStatus_8029840C@l
    lwz r8, 0x4(r29)
    lis r3, 0x4e80
    lwz r7, 0x24(r29)
    subi r6, r4, 0x1d5a
    stw r0, 0xc4(r1)
    addi r0, r3, 0x20
    lwz r19, 0x0(r31)
    li r30, 0x0
    lwz r22, 0xc(r31)
    lis r5, 0x9083
    stw r8, 0xc8(r1)
    addi r3, r1, 0xc4
    lwz r20, 0x4(r31)
    li r4, 0x28
    stw r7, 0xe8(r1)
    lwz r21, 0x8(r31)
    lwz r28, 0x8(r29)
    lwz r12, 0xc(r29)
    lwz r11, 0x10(r29)
    lwz r10, 0x14(r29)
    lwz r9, 0x18(r29)
    lwz r8, 0x1c(r29)
    lwz r7, 0x20(r29)
    stw r19, 0x14(r1)
    stw r20, 0x18(r1)
    stw r21, 0x1c(r1)
    stw r22, 0x20(r1)
    stb r30, 0xd(r31)
    stw r28, 0xcc(r1)
    stw r12, 0xd0(r1)
    stw r11, 0xd4(r1)
    stw r10, 0xd8(r1)
    stw r9, 0xdc(r1)
    stw r8, 0xe0(r1)
    stw r7, 0xe4(r1)
    stw r6, 0xc4(r1)
    stw r5, 0xc8(r1)
    stw r0, 0xe8(r1)
    bl TRK_flush_cache
    lis r3, lbl_80383F4C@ha
    addi r12, r1, 0xc4
    addi r4, r3, lbl_80383F4C@l
    addi r3, r1, 0x8
    mtctr r12
    bctrl
    lis r3, lbl_8021C510@ha
    lwz r5, 0x8(r1)
    addi r29, r3, lbl_8021C510@l
    lis r4, 0x7c99
    lwz r8, 0x0(r29)
    lis r3, 0x4e80
    lwz r0, 0x4(r29)
    oris r30, r5, 0xa000
    lwz r7, 0x24(r29)
    subi r5, r4, 0x1c5a
    stw r0, 0xa0(r1)
    addi r0, r3, 0x20
    lwz r28, 0x8(r29)
    lis r6, 0x8083
    stw r8, 0x9c(r1)
    addi r3, r1, 0x9c
    lwz r12, 0xc(r29)
    li r4, 0x28
    stw r7, 0xc0(r1)
    lwz r11, 0x10(r29)
    lwz r10, 0x14(r29)
    lwz r9, 0x18(r29)
    lwz r8, 0x1c(r29)
    lwz r7, 0x20(r29)
    stw r30, 0x8(r1)
    stw r28, 0xa4(r1)
    stw r12, 0xa8(r1)
    stw r11, 0xac(r1)
    stw r10, 0xb0(r1)
    stw r9, 0xb4(r1)
    stw r8, 0xb8(r1)
    stw r7, 0xbc(r1)
    stw r6, 0x9c(r1)
    stw r5, 0xa0(r1)
    stw r0, 0xc0(r1)
    bl TRK_flush_cache
    lis r3, lbl_80383F4C@ha
    addi r12, r1, 0x9c
    addi r4, r3, lbl_80383F4C@l
    addi r3, r1, 0x8
    mtctr r12
    bctrl
    lis r3, lbl_8021C510@ha
    lis r4, 0x7c91
    addi r29, r3, lbl_8021C510@l
    lis r3, 0x4e80
    lwz r8, 0x0(r29)
    li r30, 0x0
    lwz r6, 0x4(r29)
    subi r5, r4, 0x1c5a
    lwz r7, 0x24(r29)
    addi r0, r3, 0x20
    stw r6, 0x78(r1)
    lis r6, 0x8083
    lwz r28, 0x8(r29)
    addi r3, r1, 0x74
    stw r8, 0x74(r1)
    li r4, 0x28
    lwz r12, 0xc(r29)
    stw r7, 0x98(r1)
    lwz r11, 0x10(r29)
    lwz r10, 0x14(r29)
    lwz r9, 0x18(r29)
    lwz r8, 0x1c(r29)
    lwz r7, 0x20(r29)
    stw r30, 0x8(r1)
    stw r28, 0x7c(r1)
    stw r12, 0x80(r1)
    stw r11, 0x84(r1)
    stw r10, 0x88(r1)
    stw r9, 0x8c(r1)
    stw r8, 0x90(r1)
    stw r7, 0x94(r1)
    stw r6, 0x74(r1)
    stw r5, 0x78(r1)
    stw r0, 0x98(r1)
    bl TRK_flush_cache
    lis r3, lbl_80383F4C@ha
    addi r12, r1, 0x74
    addi r4, r3, lbl_80383F4C@l
    addi r3, r1, 0x8
    mtctr r12
    bctrl
    li r0, 0x0
    slwi r30, r27, 21
    stw r0, 0x0(r25)
    addi r29, r1, 0x4c
    addi r28, r1, 0x24
    li r3, 0x0
    b L_801EC7DC
    L_801EC670:
    cmpwi r26, 0x0
    beq L_801EC720
    lis r3, lbl_8021C538@ha
    lwzu r12, lbl_8021C538@l(r3)
    oris r0, r30, 0xe003
    lwz r11, 0x4(r3)
    lwz r10, 0x8(r3)
    lwz r9, 0xc(r3)
    lwz r8, 0x10(r3)
    lwz r7, 0x14(r3)
    lwz r6, 0x18(r3)
    lwz r5, 0x1c(r3)
    lwz r4, 0x20(r3)
    lwz r3, 0x24(r3)
    stw r12, 0x4c(r1)
    stw r11, 0x50(r1)
    stw r10, 0x54(r1)
    stw r9, 0x58(r1)
    stw r8, 0x5c(r1)
    stw r7, 0x60(r1)
    stw r6, 0x64(r1)
    stw r5, 0x68(r1)
    stw r4, 0x6c(r1)
    stw r3, 0x70(r1)
    beq L_801EC6D8
    oris r0, r30, 0xf003
    L_801EC6D8:
    lis r3, 0x4e80
    stw r0, 0x4c(r1)
    addi r0, r3, 0x20
    mr r3, r29
    stw r0, 0x70(r1)
    li r4, 0x28
    bl TRK_flush_cache
    lis r3, lbl_80383F4C@ha
    addi r12, r1, 0x4c
    addi r4, r3, lbl_80383F4C@l
    addi r3, r1, 0xc
    mtctr r12
    bctrl
    lwz r5, 0xc(r1)
    mr r3, r24
    lwz r6, 0x10(r1)
    bl TRKAppendBuffer1_ui64
    b L_801EC7C8
    L_801EC720:
    mr r3, r24
    addi r4, r1, 0xc
    bl fn_801E93CC
    lis r3, lbl_8021C538@ha
    lwzu r12, lbl_8021C538@l(r3)
    cmpwi r26, 0x0
    oris r0, r30, 0xe003
    lwz r11, 0x4(r3)
    lwz r10, 0x8(r3)
    lwz r9, 0xc(r3)
    lwz r8, 0x10(r3)
    lwz r7, 0x14(r3)
    lwz r6, 0x18(r3)
    lwz r5, 0x1c(r3)
    lwz r4, 0x20(r3)
    lwz r3, 0x24(r3)
    stw r12, 0x24(r1)
    stw r11, 0x28(r1)
    stw r10, 0x2c(r1)
    stw r9, 0x30(r1)
    stw r8, 0x34(r1)
    stw r7, 0x38(r1)
    stw r6, 0x3c(r1)
    stw r5, 0x40(r1)
    stw r4, 0x44(r1)
    stw r3, 0x48(r1)
    beq L_801EC790
    oris r0, r30, 0xf003
    L_801EC790:
    lis r3, 0x4e80
    stw r0, 0x24(r1)
    addi r0, r3, 0x20
    mr r3, r28
    stw r0, 0x48(r1)
    li r4, 0x28
    bl TRK_flush_cache
    lis r3, lbl_80383F4C@ha
    addi r12, r1, 0x24
    addi r4, r3, lbl_80383F4C@l
    addi r3, r1, 0xc
    mtctr r12
    bctrl
    li r3, 0x0
    L_801EC7C8:
    lwz r4, 0x0(r25)
    addis r30, r30, 0x20
    addi r27, r27, 0x1
    addi r0, r4, 0x8
    stw r0, 0x0(r25)
    L_801EC7DC:
    cmplw r27, r23
    bgt L_801EC7EC
    cmpwi r3, 0x0
    beq L_801EC670
    L_801EC7EC:
    lbz r0, 0xd(r31)
    cmplwi r0, 0x0
    beq L_801EC804
    li r0, 0x0
    li r3, 0x702
    stw r0, 0x0(r25)
    L_801EC804:
    lis r4, gTRKExceptionStatus_8029840C@ha
    lwz r6, 0x14(r1)
    addi r7, r4, gTRKExceptionStatus_8029840C@l
    lwz r5, 0x18(r1)
    lwz r4, 0x1c(r1)
    lwz r0, 0x20(r1)
    stw r6, 0x0(r7)
    stw r5, 0x4(r7)
    stw r4, 0x8(r7)
    stw r0, 0xc(r7)
    L_801EC82C:
    lmw r19, 0xfc(r1)
    lwz r0, 0x134(r1)
    mtlr r0
    addi r1, r1, 0x130
    blr
}
