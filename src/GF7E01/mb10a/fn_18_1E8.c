#include "types.h"

extern void fn_11_3B74C();
extern void fn_11_3BD3C();
extern void fn_18_3E8();
extern void fn_8002010C();
extern void fn_8003CE84();
extern void fn_8003CFD0();
extern void fn_8003D1D4();
extern u8 lbl_18_bss_0[];
extern u8 lbl_18_rodata_70[];
extern u8 lbl_18_rodata_74[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385C90[];

asm void fn_18_1E8(void) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_802A2B60@ha
    lis r5, lbl_18_bss_0@ha
    stw r0, 0x14(r1)
    addi r4, r4, lbl_802A2B60@l
    addi r6, r5, lbl_18_bss_0@l
    stw r31, 0xc(r1)
    mr r31, r3
    stw r30, 0x8(r1)
    lhz r0, 0x14a(r4)
    rlwinm. r0, r0, 0, 23, 23
    beq L_0000023C
    lhz r0, 0x8(r31)
    cmplwi r0, 0x0
    beq L_00000390
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CE84
    b L_00000390
    L_0000023C:
    lhz r0, 0x8(r31)
    cmplwi r0, 0x0
    bne L_00000390
    lis r3, lbl_80385C90@ha
    li r5, 0x3
    lbz r0, lbl_80385C90@l(r3)
    cmpwi r0, 0x3
    bgt L_00000260
    mr r5, r0
    L_00000260:
    lwz r7, 0x260(r6)
    lis r3, lbl_18_rodata_70@ha
    mulli r0, r5, 0x24
    lfs f0, lbl_18_rodata_70@l(r3)
    lwz r4, 0x4(r7)
    add r0, r4, r0
    add r4, r7, r0
    stw r4, 0x264(r6)
    mulli r0, r5, 0x14
    lwz r3, 0x8(r7)
    add r0, r3, r0
    add r0, r7, r0
    stw r0, 0x268(r6)
    lfs f1, 0x8(r4)
    fcmpo cr0, f0, f1
    ble L_000002A4
    b L_000002A8
    L_000002A4:
    fmr f0, f1
    L_000002A8:
    stfs f0, 0x8(r4)
    lis r3, lbl_18_rodata_70@ha
    addi r4, r3, lbl_18_rodata_70@l
    lwz r3, 0x264(r6)
    lfs f0, 0x0(r4)
    lfs f1, 0xc(r3)
    fcmpo cr0, f0, f1
    ble L_000002CC
    b L_000002D0
    L_000002CC:
    fmr f0, f1
    L_000002D0:
    stfs f0, 0xc(r3)
    lis r3, lbl_18_rodata_70@ha
    lfs f0, lbl_18_rodata_70@l(r3)
    lwz r4, 0x264(r6)
    lfs f1, 0x18(r4)
    fcmpo cr0, f0, f1
    ble L_000002F0
    b L_000002F4
    L_000002F0:
    fmr f0, f1
    L_000002F4:
    lis r3, lbl_802B2900@ha
    stfs f0, 0x18(r4)
    addi r3, r3, lbl_802B2900@l
    mr r4, r31
    li r5, -0x1
    li r6, 0x160
    bl fn_8003D1D4
    mr. r30, r3
    beq L_00000390
    li r4, 0x1
    li r5, 0x0
    bl fn_8002010C
    lis r3, lbl_18_rodata_74@ha
    li r6, 0x0
    addi r5, r3, lbl_18_rodata_74@l
    stw r6, 0xa8(r30)
    lfs f0, 0x0(r5)
    lis r3, fn_18_3E8@ha
    li r4, 0x2
    stfs f0, 0x88(r30)
    addi r0, r3, fn_18_3E8@l
    stfs f0, 0x84(r30)
    stfs f0, 0x80(r30)
    stw r6, 0x98(r30)
    stw r6, 0x94(r30)
    stw r6, 0x90(r30)
    stb r4, 0xac(r30)
    stb r6, 0xd4(r30)
    stfs f0, 0xd0(r30)
    stfs f0, 0xcc(r30)
    stfs f0, 0xc8(r30)
    stb r6, 0xd5(r30)
    stw r0, 0x20(r30)
    stw r6, 0x24(r30)
    stw r6, 0x2c(r30)
    stw r6, 0x28(r30)
    lhz r0, 0x6(r30)
    rlwinm r0, r0, 0, 16, 30
    sth r0, 0x6(r30)
    L_00000390:
    lwz r4, 0x38(r31)
    mr r3, r31
    bl fn_11_3BD3C
    cmpwi r3, 0x0
    bge L_000003D0
    lwz r4, 0x38(r31)
    mr r3, r31
    bl fn_11_3B74C
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CE84
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    L_000003D0:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
