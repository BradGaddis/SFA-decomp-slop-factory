#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 fn_16_14B4[];
extern u8 fn_16_18A4[];
extern u8 fn_16_1B9C[];
extern u8 fn_16_1E70[];
extern u8 fn_16_1E78[];
extern u8 fn_16_1F1C[];
extern u8 fn_16_20D8[];
extern u8 fn_16_24C8[];
extern u8 fn_16_260C[];
extern u8 lbl_16_bss_260[];
extern u8 lbl_16_data_0[];
extern u8 lbl_16_rodata_148[];
extern u8 lbl_16_rodata_150[];
extern u8 lbl_16_rodata_23C[];
extern u8 lbl_16_rodata_244[];
extern u8 lbl_16_rodata_27C[];
extern u8 lbl_16_rodata_2DC[];
extern u8 lbl_16_rodata_338[];
extern u8 lbl_16_rodata_70[];
extern u8 lbl_80223470[];
extern u8 lbl_80223480[];
extern u8 lbl_802A2B50[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385C90[];
extern u8 lbl_80386450[];
extern void fn_16_1040(void);
extern void fn_16_22D0(void);
extern void fn_16_53A0(void);
extern void fn_8001F4C0(void);
extern void fn_8002010C(void);
extern void fn_80032044(void);
extern void fn_8003D1D4(void);
extern void fn_80067D2C(void);
extern void fn_8015D1C4(void);
extern void fn_8015D484(void);
extern void fn_8015EAE8(void);

asm void fn_16_433C(void) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r5, lbl_16_rodata_70@ha
    lis r6, lbl_80385C90@ha
    stw r0, 0x34(r1)
    addi r5, r5, lbl_16_rodata_70@l
    lis r7, lbl_16_data_0@ha
    stmw r26, 0x18(r1)
    mr r28, r4
    addi r30, r7, lbl_16_data_0@l
    mr r31, r3
    lbz r0, lbl_80385C90@l(r6)
    slwi r0, r0, 4
    add r4, r5, r0
    lfsx f2, r5, r0
    lfs f1, 0x4(r4)
    li r5, -0x1
    lfs f0, 0x8(r4)
    li r4, 0x4
    stfs f2, 0x234(r30)
    stfs f1, 0x220(r30)
    stfs f0, 0x224(r30)
    bl fn_8002010C
    li r0, 0xb
    lis r4, fn_16_260C@ha
    sth r0, 0xe4(r31)
    li r0, 0x2
    lis r3, fn_16_24C8@ha
    addi r5, r4, fn_16_260C@l
    stb r0, 0xac(r31)
    addi r7, r3, fn_16_24C8@l
    li r0, 0x0
    mr r4, r31
    stw r5, 0x20(r31)
    addi r6, r31, 0x40
    li r3, 0x1f4
    li r5, 0x0
    stw r7, 0x2c(r31)
    li r7, 0x100d
    stw r0, 0x24(r31)
    bl fn_80067D2C
    sth r3, 0x3cc(r31)
    lis r4, fn_16_1E70@ha
    addi r0, r4, fn_16_1E70@l
    mr r3, r31
    lhz r5, 0xc8(r31)
    ori r4, r5, 0x2100
    sth r4, 0xc8(r31)
    stw r0, 0xc4(r31)
    lha r0, 0x240(r30)
    clrlwi r4, r0, 16
    bl fn_8001F4C0
    lfs f0, 0x0(r28)
    lis r3, lbl_16_rodata_27C@ha
    addi r5, r3, lbl_16_rodata_27C@l
    lfs f1, 0x4(r28)
    stfs f0, 0x80(r31)
    lis r3, lbl_16_rodata_2DC@ha
    addi r4, r3, lbl_16_rodata_2DC@l
    lfs f0, 0x8(r28)
    stfs f1, 0x84(r31)
    lis r3, lbl_80223470@ha
    lfs f1, 0x0(r5)
    stfs f0, 0x88(r31)
    lfs f0, 0x0(r4)
    stfs f1, 0x314(r31)
    lfsu f2, lbl_80223470@l(r3)
    stfs f0, 0x84(r31)
    lfs f1, 0x4(r3)
    stfs f2, 0x300(r31)
    lfs f0, 0x8(r3)
    stfs f1, 0x304(r31)
    stfs f0, 0x308(r31)
    stfs f2, 0x3c0(r31)
    stfs f1, 0x3c4(r31)
    stfs f0, 0x3c8(r31)
    bl fn_8015D1C4
    lwz r3, 0x94(r31)
    bl fn_8015D484
    lis r3, lbl_80223480@ha
    lis r4, lbl_16_rodata_244@ha
    addi r5, r3, lbl_80223480@l
    lis r3, lbl_16_rodata_338@ha
    lfs f0, 0x0(r5)
    addi r7, r4, lbl_16_rodata_244@l
    addi r6, r3, lbl_16_rodata_338@l
    lfs f1, 0x4(r5)
    stfs f0, 0x2f0(r31)
    addi r3, r31, 0x40
    lfs f0, 0x8(r5)
    addi r4, r31, 0x300
    stfs f1, 0x2f4(r31)
    addi r5, r31, 0x2f0
    lfs f1, 0x0(r7)
    stfs f0, 0x2f8(r31)
    lfs f0, 0x0(r6)
    stfs f1, 0x3b0(r31)
    stfs f1, 0x3ac(r31)
    stfs f0, 0x3d4(r31)
    bl fn_80032044
    lis r4, lbl_16_rodata_23C@ha
    lis r3, lbl_16_rodata_244@ha
    lfs f1, lbl_16_rodata_23C@l(r4)
    mr r6, r31
    lfs f0, lbl_16_rodata_244@l(r3)
    addi r3, r31, 0x100
    stfs f1, 0x4c(r31)
    addi r4, r30, 0x250
    addi r5, r31, 0x40
    stfs f1, 0x5c(r31)
    stfs f1, 0x6c(r31)
    stfs f0, 0x7c(r31)
    lfs f0, 0x80(r31)
    stfs f0, 0x70(r31)
    lfs f0, 0x84(r31)
    stfs f0, 0x74(r31)
    lfs f0, 0x88(r31)
    stfs f0, 0x78(r31)
    bl fn_16_53A0
    mr r3, r31
    li r4, 0x0
    bl fn_16_22D0
    mr r3, r31
    li r4, 0x1
    bl fn_16_22D0
    mr r3, r31
    li r4, 0x2
    bl fn_16_22D0
    mr r3, r31
    li r4, 0x3
    bl fn_16_22D0
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x400
    bl fn_8003D1D4
    mr. r29, r3
    beq L_00004614
    li r4, 0x2
    li r5, 0x5a
    bl fn_8002010C
    li r0, 0x1616
    lis r3, fn_16_1F1C@ha
    stw r0, 0xa8(r29)
    addi r0, r3, fn_16_1F1C@l
    cmplwi r31, 0x0
    stw r0, 0xc4(r29)
    lhz r0, 0xc8(r29)
    ori r0, r0, 0x4100
    sth r0, 0xc8(r29)
    stw r31, 0xec(r29)
    beq L_000045A8
    lwz r0, 0x0(r31)
    stw r0, 0xf0(r29)
    L_000045A8:
    lis r3, lbl_802A2B50@ha
    lis r4, lbl_16_rodata_148@ha
    addi r7, r3, lbl_802A2B50@l
    li r6, 0x0
    lfs f0, 0x0(r7)
    addi r4, r4, lbl_16_rodata_148@l
    li r5, 0x1
    addi r0, r29, 0x70
    stfs f0, 0xe0(r29)
    lis r3, lbl_16_bss_260@ha
    lfs f0, 0x4(r7)
    stfs f0, 0xe4(r29)
    lfs f0, 0x8(r7)
    stfs f0, 0xe8(r29)
    stw r6, 0x100(r29)
    lwz r6, 0x100(r29)
    slwi r6, r6, 2
    lfsx f0, r4, r6
    stfs f0, 0x84(r29)
    stfs f0, 0xe4(r29)
    lbz r4, 0xb0(r29)
    rlwimi r4, r5, 7, 24, 24
    stb r4, 0xb0(r29)
    stwu r0, lbl_16_bss_260@l(r3)
    stw r0, 0x10(r3)
    stw r0, 0x20(r3)
    stw r0, 0x30(r3)
    L_00004614:
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x400
    bl fn_8003D1D4
    mr. r29, r3
    beq L_000046E8
    li r4, 0x2
    li r5, 0x5a
    bl fn_8002010C
    lis r4, fn_16_20D8@ha
    lis r3, fn_16_1F1C@ha
    addi r4, r4, fn_16_20D8@l
    li r0, 0x1619
    stw r4, 0x20(r29)
    addi r3, r3, fn_16_1F1C@l
    cmplwi r31, 0x0
    stw r3, 0xc4(r29)
    stw r0, 0xa8(r29)
    lhz r0, 0xc8(r29)
    ori r0, r0, 0x4100
    sth r0, 0xc8(r29)
    stw r31, 0xec(r29)
    beq L_00004680
    lwz r0, 0x0(r31)
    stw r0, 0xf0(r29)
    L_00004680:
    lis r3, lbl_802A2B50@ha
    lis r4, lbl_16_rodata_148@ha
    addi r5, r3, lbl_802A2B50@l
    li r6, 0x1
    lfs f0, 0x0(r5)
    addi r4, r4, lbl_16_rodata_148@l
    addi r0, r29, 0x70
    lis r3, lbl_16_bss_260@ha
    stfs f0, 0xe0(r29)
    lfs f0, 0x4(r5)
    stfs f0, 0xe4(r29)
    lfs f0, 0x8(r5)
    stfs f0, 0xe8(r29)
    stw r6, 0x100(r29)
    lwz r5, 0x100(r29)
    slwi r5, r5, 2
    lfsx f0, r4, r5
    stfs f0, 0x84(r29)
    stfs f0, 0xe4(r29)
    lbz r4, 0xb0(r29)
    rlwimi r4, r6, 7, 24, 24
    stb r4, 0xb0(r29)
    stwu r0, lbl_16_bss_260@l(r3)
    stw r0, 0x10(r3)
    stw r0, 0x20(r3)
    stw r0, 0x30(r3)
    L_000046E8:
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x400
    bl fn_8003D1D4
    mr. r29, r3
    beq L_0000479C
    lis r5, lbl_16_rodata_150@ha
    li r4, 0x2
    addi r5, r5, lbl_16_rodata_150@l
    lhz r5, 0xe(r5)
    bl fn_8002010C
    lis r3, lbl_16_rodata_150@ha
    lfsu f0, lbl_16_rodata_150@l(r3)
    mr r4, r29
    addi r6, r29, 0x40
    stfs f0, 0x80(r29)
    li r5, 0x0
    lfs f1, 0x4(r3)
    lhz r0, 0x12(r3)
    lfs f0, 0x8(r3)
    stfs f1, 0x84(r29)
    ori r7, r0, 0x1000
    lhz r0, 0xc(r3)
    stfs f0, 0x88(r29)
    lhz r3, 0x10(r3)
    stw r0, 0xa8(r29)
    bl fn_80067D2C
    sth r3, 0xdc(r29)
    lis r3, fn_16_1E70@ha
    addi r0, r3, fn_16_1E70@l
    cmplwi r31, 0x0
    lhz r3, 0xc8(r29)
    ori r3, r3, 0x2000
    sth r3, 0xc8(r29)
    stw r0, 0xc4(r29)
    stw r31, 0xe0(r29)
    beq L_0000478C
    lwz r0, 0x0(r31)
    stw r0, 0xe4(r29)
    L_0000478C:
    lbz r0, 0xb0(r29)
    li r3, 0x1
    rlwimi r0, r3, 7, 24, 24
    stb r0, 0xb0(r29)
    L_0000479C:
    lis r3, lbl_802B2900@ha
    mr r4, r29
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x400
    bl fn_8003D1D4
    mr. r29, r3
    beq L_00004854
    lis r5, lbl_16_rodata_150@ha
    li r4, 0x2
    addi r5, r5, lbl_16_rodata_150@l
    lhz r5, 0x22(r5)
    bl fn_8002010C
    lis r3, lbl_16_rodata_150@ha
    mr r4, r29
    addi r3, r3, lbl_16_rodata_150@l
    addi r6, r29, 0x40
    lfs f0, 0x14(r3)
    li r5, 0x0
    lhz r0, 0x26(r3)
    stfs f0, 0x80(r29)
    lfs f1, 0x18(r3)
    ori r7, r0, 0x1000
    lfs f0, 0x1c(r3)
    stfs f1, 0x84(r29)
    lhz r0, 0x20(r3)
    stfs f0, 0x88(r29)
    lhz r3, 0x24(r3)
    stw r0, 0xa8(r29)
    bl fn_80067D2C
    sth r3, 0xdc(r29)
    lis r3, fn_16_1E70@ha
    addi r0, r3, fn_16_1E70@l
    cmplwi r31, 0x0
    lhz r3, 0xc8(r29)
    ori r3, r3, 0x2000
    sth r3, 0xc8(r29)
    stw r0, 0xc4(r29)
    stw r31, 0xe0(r29)
    beq L_00004844
    lwz r0, 0x0(r31)
    stw r0, 0xe4(r29)
    L_00004844:
    lbz r0, 0xb0(r29)
    li r3, 0x1
    rlwimi r0, r3, 7, 24, 24
    stb r0, 0xb0(r29)
    L_00004854:
    lis r3, lbl_802B2900@ha
    mr r4, r29
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x400
    bl fn_8003D1D4
    mr. r28, r3
    beq L_00004918
    lis r5, lbl_16_rodata_150@ha
    li r4, 0x2
    addi r5, r5, lbl_16_rodata_150@l
    lhz r5, 0x36(r5)
    bl fn_8002010C
    lis r3, lbl_16_rodata_150@ha
    mr r4, r28
    addi r3, r3, lbl_16_rodata_150@l
    addi r6, r28, 0x40
    lfs f0, 0x28(r3)
    li r5, 0x0
    lhz r0, 0x3a(r3)
    stfs f0, 0x80(r28)
    lfs f1, 0x2c(r3)
    ori r7, r0, 0x1000
    lfs f0, 0x30(r3)
    stfs f1, 0x84(r28)
    lhz r0, 0x34(r3)
    stfs f0, 0x88(r28)
    lhz r3, 0x38(r3)
    stw r0, 0xa8(r28)
    bl fn_80067D2C
    sth r3, 0xdc(r28)
    lis r3, fn_16_1E70@ha
    addi r0, r3, fn_16_1E70@l
    cmplwi r31, 0x0
    lhz r3, 0xc8(r28)
    ori r3, r3, 0x2000
    sth r3, 0xc8(r28)
    stw r0, 0xc4(r28)
    stw r31, 0xe0(r28)
    beq L_000048FC
    lwz r0, 0x0(r31)
    stw r0, 0xe4(r28)
    L_000048FC:
    lbz r0, 0xb0(r28)
    li r3, 0x1
    rlwimi r0, r3, 7, 24, 24
    lis r3, fn_16_1E78@ha
    stb r0, 0xb0(r28)
    addi r0, r3, fn_16_1E78@l
    stw r0, 0x20(r28)
    L_00004918:
    lis r3, lbl_802B2900@ha
    mr r4, r29
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x400
    bl fn_8003D1D4
    mr. r28, r3
    beq L_000049D0
    lis r5, lbl_16_rodata_150@ha
    li r4, 0x2
    addi r5, r5, lbl_16_rodata_150@l
    lhz r5, 0x4a(r5)
    bl fn_8002010C
    lis r3, lbl_16_rodata_150@ha
    mr r4, r28
    addi r3, r3, lbl_16_rodata_150@l
    addi r6, r28, 0x40
    lfs f0, 0x3c(r3)
    li r5, 0x0
    lhz r0, 0x4e(r3)
    stfs f0, 0x80(r28)
    lfs f1, 0x40(r3)
    ori r7, r0, 0x1000
    lfs f0, 0x44(r3)
    stfs f1, 0x84(r28)
    lhz r0, 0x48(r3)
    stfs f0, 0x88(r28)
    lhz r3, 0x4c(r3)
    stw r0, 0xa8(r28)
    bl fn_80067D2C
    sth r3, 0xdc(r28)
    lis r3, fn_16_1E70@ha
    addi r0, r3, fn_16_1E70@l
    cmplwi r31, 0x0
    lhz r3, 0xc8(r28)
    ori r3, r3, 0x2000
    sth r3, 0xc8(r28)
    stw r0, 0xc4(r28)
    stw r31, 0xe0(r28)
    beq L_000049C0
    lwz r0, 0x0(r31)
    stw r0, 0xe4(r28)
    L_000049C0:
    lbz r0, 0xb0(r28)
    li r3, 0x1
    rlwimi r0, r3, 7, 24, 24
    stb r0, 0xb0(r28)
    L_000049D0:
    lis r3, lbl_802B2900@ha
    mr r4, r29
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x400
    bl fn_8003D1D4
    mr. r28, r3
    beq L_00004A88
    lis r5, lbl_16_rodata_150@ha
    li r4, 0x2
    addi r5, r5, lbl_16_rodata_150@l
    lhz r5, 0x5e(r5)
    bl fn_8002010C
    lis r3, lbl_16_rodata_150@ha
    mr r4, r28
    addi r3, r3, lbl_16_rodata_150@l
    addi r6, r28, 0x40
    lfs f0, 0x50(r3)
    li r5, 0x0
    lhz r0, 0x62(r3)
    stfs f0, 0x80(r28)
    lfs f1, 0x54(r3)
    ori r7, r0, 0x1000
    lfs f0, 0x58(r3)
    stfs f1, 0x84(r28)
    lhz r0, 0x5c(r3)
    stfs f0, 0x88(r28)
    lhz r3, 0x60(r3)
    stw r0, 0xa8(r28)
    bl fn_80067D2C
    sth r3, 0xdc(r28)
    lis r3, fn_16_1E70@ha
    addi r0, r3, fn_16_1E70@l
    cmplwi r31, 0x0
    lhz r3, 0xc8(r28)
    ori r3, r3, 0x2000
    sth r3, 0xc8(r28)
    stw r0, 0xc4(r28)
    stw r31, 0xe0(r28)
    beq L_00004A78
    lwz r0, 0x0(r31)
    stw r0, 0xe4(r28)
    L_00004A78:
    lbz r0, 0xb0(r28)
    li r3, 0x1
    rlwimi r0, r3, 7, 24, 24
    stb r0, 0xb0(r28)
    L_00004A88:
    lis r3, lbl_802B2900@ha
    mr r4, r29
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x400
    bl fn_8003D1D4
    mr. r28, r3
    beq L_00004B40
    lis r5, lbl_16_rodata_150@ha
    li r4, 0x2
    addi r5, r5, lbl_16_rodata_150@l
    lhz r5, 0x72(r5)
    bl fn_8002010C
    lis r3, lbl_16_rodata_150@ha
    mr r4, r28
    addi r3, r3, lbl_16_rodata_150@l
    addi r6, r28, 0x40
    lfs f0, 0x64(r3)
    li r5, 0x0
    lhz r0, 0x76(r3)
    stfs f0, 0x80(r28)
    lfs f1, 0x68(r3)
    ori r7, r0, 0x1000
    lfs f0, 0x6c(r3)
    stfs f1, 0x84(r28)
    lhz r0, 0x70(r3)
    stfs f0, 0x88(r28)
    lhz r3, 0x74(r3)
    stw r0, 0xa8(r28)
    bl fn_80067D2C
    sth r3, 0xdc(r28)
    lis r3, fn_16_1E70@ha
    addi r0, r3, fn_16_1E70@l
    cmplwi r31, 0x0
    lhz r3, 0xc8(r28)
    ori r3, r3, 0x2000
    sth r3, 0xc8(r28)
    stw r0, 0xc4(r28)
    stw r31, 0xe0(r28)
    beq L_00004B30
    lwz r0, 0x0(r31)
    stw r0, 0xe4(r28)
    L_00004B30:
    lbz r0, 0xb0(r28)
    li r3, 0x1
    rlwimi r0, r3, 7, 24, 24
    stb r0, 0xb0(r28)
    L_00004B40:
    lis r3, lbl_802B2900@ha
    mr r4, r29
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x400
    bl fn_8003D1D4
    mr. r28, r3
    beq L_00004BF8
    lis r5, lbl_16_rodata_150@ha
    li r4, 0x2
    addi r5, r5, lbl_16_rodata_150@l
    lhz r5, 0x86(r5)
    bl fn_8002010C
    lis r3, lbl_16_rodata_150@ha
    mr r4, r28
    addi r3, r3, lbl_16_rodata_150@l
    addi r6, r28, 0x40
    lfs f0, 0x78(r3)
    li r5, 0x0
    lhz r0, 0x8a(r3)
    stfs f0, 0x80(r28)
    lfs f1, 0x7c(r3)
    ori r7, r0, 0x1000
    lfs f0, 0x80(r3)
    stfs f1, 0x84(r28)
    lhz r0, 0x84(r3)
    stfs f0, 0x88(r28)
    lhz r3, 0x88(r3)
    stw r0, 0xa8(r28)
    bl fn_80067D2C
    sth r3, 0xdc(r28)
    lis r3, fn_16_1E70@ha
    addi r0, r3, fn_16_1E70@l
    cmplwi r31, 0x0
    lhz r3, 0xc8(r28)
    ori r3, r3, 0x2000
    sth r3, 0xc8(r28)
    stw r0, 0xc4(r28)
    stw r31, 0xe0(r28)
    beq L_00004BE8
    lwz r0, 0x0(r31)
    stw r0, 0xe4(r28)
    L_00004BE8:
    lbz r0, 0xb0(r28)
    li r3, 0x1
    rlwimi r0, r3, 7, 24, 24
    stb r0, 0xb0(r28)
    L_00004BF8:
    lis r3, lbl_802B2900@ha
    mr r4, r29
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x400
    bl fn_8003D1D4
    mr. r28, r3
    beq L_00004CB0
    lis r5, lbl_16_rodata_150@ha
    li r4, 0x2
    addi r5, r5, lbl_16_rodata_150@l
    lhz r5, 0x9a(r5)
    bl fn_8002010C
    lis r3, lbl_16_rodata_150@ha
    mr r4, r28
    addi r3, r3, lbl_16_rodata_150@l
    addi r6, r28, 0x40
    lfs f0, 0x8c(r3)
    li r5, 0x0
    lhz r0, 0x9e(r3)
    stfs f0, 0x80(r28)
    lfs f1, 0x90(r3)
    ori r7, r0, 0x1000
    lfs f0, 0x94(r3)
    stfs f1, 0x84(r28)
    lhz r0, 0x98(r3)
    stfs f0, 0x88(r28)
    lhz r3, 0x9c(r3)
    stw r0, 0xa8(r28)
    bl fn_80067D2C
    sth r3, 0xdc(r28)
    lis r3, fn_16_1E70@ha
    addi r0, r3, fn_16_1E70@l
    cmplwi r31, 0x0
    lhz r3, 0xc8(r28)
    ori r3, r3, 0x2000
    sth r3, 0xc8(r28)
    stw r0, 0xc4(r28)
    stw r31, 0xe0(r28)
    beq L_00004CA0
    lwz r0, 0x0(r31)
    stw r0, 0xe4(r28)
    L_00004CA0:
    lbz r0, 0xb0(r28)
    li r3, 0x1
    rlwimi r0, r3, 7, 24, 24
    stb r0, 0xb0(r28)
    L_00004CB0:
    lis r3, lbl_802B2900@ha
    mr r4, r29
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x400
    bl fn_8003D1D4
    mr. r28, r3
    beq L_00004D68
    lis r5, lbl_16_rodata_150@ha
    li r4, 0x2
    addi r5, r5, lbl_16_rodata_150@l
    lhz r5, 0xae(r5)
    bl fn_8002010C
    lis r3, lbl_16_rodata_150@ha
    mr r4, r28
    addi r3, r3, lbl_16_rodata_150@l
    addi r6, r28, 0x40
    lfs f0, 0xa0(r3)
    li r5, 0x0
    lhz r0, 0xb2(r3)
    stfs f0, 0x80(r28)
    lfs f1, 0xa4(r3)
    ori r7, r0, 0x1000
    lfs f0, 0xa8(r3)
    stfs f1, 0x84(r28)
    lhz r0, 0xac(r3)
    stfs f0, 0x88(r28)
    lhz r3, 0xb0(r3)
    stw r0, 0xa8(r28)
    bl fn_80067D2C
    sth r3, 0xdc(r28)
    lis r3, fn_16_1E70@ha
    addi r0, r3, fn_16_1E70@l
    cmplwi r31, 0x0
    lhz r3, 0xc8(r28)
    ori r3, r3, 0x2000
    sth r3, 0xc8(r28)
    stw r0, 0xc4(r28)
    stw r31, 0xe0(r28)
    beq L_00004D58
    lwz r0, 0x0(r31)
    stw r0, 0xe4(r28)
    L_00004D58:
    lbz r0, 0xb0(r28)
    li r3, 0x1
    rlwimi r0, r3, 7, 24, 24
    stb r0, 0xb0(r28)
    L_00004D68:
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x400
    bl fn_8003D1D4
    mr. r28, r3
    beq L_00004DE0
    lis r4, lbl_16_rodata_23C@ha
    li r0, 0x0
    lfs f0, lbl_16_rodata_23C@l(r4)
    li r4, 0x1
    stw r0, 0xc8(r28)
    li r5, 0x0
    stfs f0, 0xc0(r28)
    bl fn_8002010C
    lbz r0, 0xb0(r28)
    li r3, 0x1
    rlwimi r0, r3, 7, 24, 24
    lis r3, fn_16_18A4@ha
    stb r0, 0xb0(r28)
    addi r3, r3, fn_16_18A4@l
    li r0, 0x0
    cmplwi r31, 0x0
    stw r3, 0x20(r28)
    stw r0, 0x2c(r28)
    stw r31, 0xcc(r28)
    beq L_00004DE0
    lwz r0, 0x0(r31)
    stw r0, 0xd0(r28)
    L_00004DE0:
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x400
    bl fn_8003D1D4
    cmplwi r3, 0x0
    beq L_00004E80
    lis r4, fn_16_14B4@ha
    cmplwi r31, 0x0
    addi r0, r4, fn_16_14B4@l
    addi r29, r3, 0x38
    stw r0, 0x20(r3)
    stw r31, 0x21c(r3)
    beq L_00004E24
    lwz r0, 0x0(r31)
    stw r0, 0x220(r3)
    L_00004E24:
    bl fn_8015D1C4
    li r27, 0x0
    L_00004E2C:
    li r28, 0x0
    addi r26, r30, 0x1d8
    L_00004E34:
    lfs f2, 0x0(r26)
    mr r3, r29
    lfs f1, 0x4(r26)
    addi r4, r1, 0x8
    lfs f0, 0x8(r26)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    bl fn_8015EAE8
    addi r28, r28, 0x1
    addi r26, r26, 0xc
    cmpwi r28, 0x5
    addi r29, r29, 0xc
    blt L_00004E34
    li r3, 0x2000
    bl fn_8015D484
    addi r27, r27, 0x1
    cmpwi r27, 0x8
    blt L_00004E2C
    L_00004E80:
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x400
    bl fn_8003D1D4
    cmplwi r3, 0x0
    beq L_00004EC0
    lis r4, fn_16_1B9C@ha
    cmplwi r31, 0x0
    addi r0, r4, fn_16_1B9C@l
    stw r0, 0x20(r3)
    stw r31, 0x38(r3)
    beq L_00004EC0
    lwz r0, 0x0(r31)
    stw r0, 0x3c(r3)
    L_00004EC0:
    mr r3, r31
    bl fn_16_1040
    lis r3, lbl_80386450@ha
    addi r3, r3, lbl_80386450@l
    lwz r3, 0x0(r3)
    cmplwi r3, 0x0
    beq L_00004EE0
    stw r31, 0x6fc(r3)
    L_00004EE0:
    lmw r26, 0x18(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}
