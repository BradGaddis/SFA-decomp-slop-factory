#include "types.h"

extern void fn_16_994();
extern void fn_16_99C();
extern void fn_16_D4C();
extern void fn_8002010C();
extern void fn_80020BC4();
extern void fn_8003D1D4();
extern void fn_800554C8();
extern void fn_80110754();
extern u8 lbl_16_rodata_228[];
extern u8 lbl_16_rodata_288[];
extern u8 lbl_16_rodata_28C[];
extern u8 lbl_16_rodata_290[];
extern u8 lbl_802B2900[];

asm void fn_16_1040(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x30
    stwux r1, r1, r11
    mflr r0
    lis r4, lbl_802B2900@ha
    li r5, -0x1
    stw r0, 0x4(r12)
    li r6, 0x400
    stw r31, -0x4(r12)
    stw r30, -0x8(r12)
    stw r29, -0xc(r12)
    stw r28, -0x10(r12)
    mr r28, r3
    addi r3, r4, lbl_802B2900@l
    mr r4, r28
    bl fn_8003D1D4
    mr. r29, r3
    beq L_00001294
    li r4, 0x1
    li r5, -0x1
    bl fn_8002010C
    lis r3, fn_16_D4C@ha
    li r0, 0x0
    addi r3, r3, fn_16_D4C@l
    cmplwi r28, 0x0
    stw r3, 0x20(r29)
    stw r0, 0x2c(r29)
    stw r28, 0xc8(r29)
    beq L_000010C0
    lwz r0, 0x0(r28)
    stw r0, 0xcc(r29)
    L_000010C0:
    li r28, 0x0
    mr r30, r29
    L_000010C8:
    addi r0, r28, 0x1
    clrlwi r3, r0, 24
    bl fn_80110754
    cmpwi r3, 0x0
    bne L_00001284
    lis r4, lbl_16_rodata_228@ha
    lis r3, lbl_802B2900@ha
    addi r5, r4, lbl_16_rodata_228@l
    lwz r6, 0x0(r5)
    mr r4, r29
    lwz r7, 0x4(r5)
    addi r3, r3, lbl_802B2900@l
    lwz r0, 0x8(r5)
    li r5, -0x1
    stw r6, 0x10(r1)
    li r6, 0x400
    stw r7, 0x14(r1)
    stw r0, 0x18(r1)
    bl fn_8003D1D4
    mr. r31, r3
    beq L_00001270
    li r4, 0x4
    li r5, 0x1b
    bl fn_8002010C
    li r0, 0x2
    lis r3, fn_16_99C@ha
    stb r0, 0xac(r31)
    addi r0, r3, fn_16_99C@l
    lis r3, lbl_16_rodata_288@ha
    li r5, 0x0
    stw r0, 0x20(r31)
    lis r4, fn_16_994@ha
    addi r0, r4, fn_16_994@l
    lfs f3, 0x10(r1)
    stw r5, 0x2c(r31)
    lfs f2, 0x14(r1)
    stw r0, 0xc4(r31)
    lfs f1, 0x18(r1)
    stfs f3, 0x80(r31)
    lfs f0, lbl_16_rodata_288@l(r3)
    stfs f2, 0x84(r31)
    stfs f1, 0x88(r31)
    stfs f3, 0x160(r31)
    stfs f2, 0x164(r31)
    stfs f1, 0x168(r31)
    stfs f0, 0x164(r31)
    stw r5, 0x150(r31)
    b L_0000118C
    stw r0, 0x154(r31)
    L_0000118C:
    addi r3, r31, 0x100
    bl fn_80020BC4
    lis r4, lbl_16_rodata_28C@ha
    lis r3, lbl_16_rodata_290@ha
    lfs f1, lbl_16_rodata_28C@l(r4)
    li r5, 0x3000
    lfs f0, lbl_16_rodata_290@l(r3)
    li r10, 0x400
    stfs f1, 0x114(r31)
    li r9, 0x10
    li r8, 0x2000
    li r7, -0x2000
    stfs f0, 0x118(r31)
    li r0, 0x96
    mr r3, r31
    li r4, 0x0
    stw r5, 0x12c(r31)
    li r5, 0x0
    li r6, 0x0
    stw r10, 0x130(r31)
    stw r9, 0x134(r31)
    stw r8, 0x138(r31)
    stw r7, 0x13c(r31)
    sth r0, 0xde(r31)
    bl fn_800554C8
    cmplwi r3, 0x0
    stw r3, 0x174(r31)
    beq L_00001204
    lwz r0, 0x0(r3)
    stw r0, 0x178(r31)
    L_00001204:
    lwz r3, 0x10(r31)
    cmplwi r3, 0x0
    stw r3, 0x17c(r31)
    beq L_0000121C
    lwz r0, 0x0(r3)
    stw r0, 0x180(r31)
    L_0000121C:
    addi r0, r28, 0x1
    cmpwi r0, 0x3
    beq L_00001238
    bge L_00001260
    cmpwi r0, 0x2
    bge L_0000124C
    b L_00001260
    L_00001238:
    li r3, 0x1
    li r0, 0xd
    sth r3, 0x184(r31)
    sth r0, 0x186(r31)
    b L_00001270
    L_0000124C:
    li r3, 0x2
    li r0, 0xe
    sth r3, 0x184(r31)
    sth r0, 0x186(r31)
    b L_00001270
    L_00001260:
    li r3, 0x0
    li r0, 0xc
    sth r3, 0x184(r31)
    sth r0, 0x186(r31)
    L_00001270:
    cmplwi r31, 0x0
    stw r31, 0xd0(r30)
    beq L_00001284
    lwz r0, 0x0(r31)
    stw r0, 0xd4(r30)
    L_00001284:
    addi r28, r28, 0x1
    addi r30, r30, 0x8
    cmpwi r28, 0x3
    blt L_000010C8
    L_00001294:
    lwz r10, 0x0(r1)
    lwz r0, 0x4(r10)
    lwz r31, -0x4(r10)
    lwz r30, -0x8(r10)
    lwz r29, -0xc(r10)
    lwz r28, -0x10(r10)
    mtlr r0
    mr r1, r10
    blr
}
