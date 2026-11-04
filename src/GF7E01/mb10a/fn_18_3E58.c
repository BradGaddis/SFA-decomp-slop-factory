#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 fn_18_47A4[];
extern u8 fn_18_47F0[];
extern u8 fn_18_49B4[];
extern u8 fn_18_51D0[];
extern u8 fn_18_5DA8[];
extern u8 fn_18_5DF4[];
extern u8 fn_18_5E3C[];
extern u8 fn_8003D75C[];
extern u8 lbl_18_data_14[];
extern u8 lbl_18_rodata_118[];
extern u8 lbl_18_rodata_140[];
extern u8 lbl_18_rodata_144[];
extern u8 lbl_18_rodata_74[];
extern u8 lbl_18_rodata_90[];
extern u8 lbl_18_rodata_B8[];
extern u8 lbl_802B2900[];
extern void fn_18_49F0(void);
extern void fn_8002010C(void);
extern void fn_8003D1D4(void);
extern void fn_80067D2C(void);

asm void fn_18_3E58(void) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r4, lbl_802B2900@ha
    li r5, -0x1
    stw r0, 0x34(r1)
    li r6, 0x170
    stw r31, 0x2c(r1)
    mr r31, r3
    addi r3, r4, lbl_802B2900@l
    stw r30, 0x28(r1)
    mr r4, r31
    stw r29, 0x24(r1)
    stw r28, 0x20(r1)
    bl fn_8003D1D4
    mr. r31, r3
    beq L_00003FA8
    li r4, 0x4
    li r5, 0x0
    bl fn_8002010C
    lis r3, fn_8003D75C@ha
    lis r4, fn_18_5DA8@ha
    addi r0, r3, fn_8003D75C@l
    lis r3, lbl_18_data_14@ha
    stw r0, 0x24(r31)
    addi r0, r4, fn_18_5DA8@l
    addi r4, r3, lbl_18_data_14@l
    stw r0, 0x2c(r31)
    lwz r0, 0x0(r4)
    cmpwi r0, 0x0
    blt L_00003ED8
    stw r0, 0xa8(r31)
    b L_00003EF0
    L_00003ED8:
    li r0, 0x0
    stw r0, 0xa8(r31)
    stw r0, 0x2c(r31)
    lhz r0, 0x6(r31)
    rlwinm r0, r0, 0, 16, 30
    sth r0, 0x6(r31)
    L_00003EF0:
    lfs f0, 0x8(r4)
    li r0, 0x0
    li r3, 0x1
    stfs f0, 0x80(r31)
    lfs f0, 0xc(r4)
    stfs f0, 0x84(r31)
    lfs f0, 0x10(r4)
    stfs f0, 0x88(r31)
    stw r0, 0x98(r31)
    stw r0, 0x94(r31)
    stw r0, 0x90(r31)
    lbz r0, 0xb0(r31)
    rlwimi r0, r3, 7, 24, 24
    stb r0, 0xb0(r31)
    lwz r3, 0x4(r4)
    cmpwi r3, 0x0
    blt L_00003F8C
    cmpwi r3, 0x20d
    bne L_00003F58
    mr r4, r31
    addi r6, r31, 0x40
    li r5, 0x0
    li r7, 0x1002
    bl fn_80067D2C
    sth r3, 0xdc(r31)
    b L_00003F7C
    L_00003F58:
    mr r4, r31
    addi r6, r31, 0x40
    li r5, 0x0
    li r7, 0x19ff
    bl fn_80067D2C
    sth r3, 0xdc(r31)
    lhz r0, 0xc8(r31)
    ori r0, r0, 0x2000
    sth r0, 0xc8(r31)
    L_00003F7C:
    lis r3, fn_18_5E3C@ha
    addi r0, r3, fn_18_5E3C@l
    stw r0, 0x28(r31)
    b L_00003F94
    L_00003F8C:
    li r0, -0x1
    sth r0, 0xdc(r31)
    L_00003F94:
    lis r3, fn_18_5DF4@ha
    li r0, 0x11
    addi r3, r3, fn_18_5DF4@l
    stw r3, 0xc4(r31)
    stb r0, 0xcc(r31)
    L_00003FA8:
    cmplwi r31, 0x0
    beq L_00004784
    lis r3, lbl_18_rodata_74@ha
    lis r5, fn_18_47F0@ha
    lfs f0, lbl_18_rodata_74@l(r3)
    addi r7, r5, fn_18_47F0@l
    lis r4, fn_18_47A4@ha
    lis r3, lbl_802B2900@ha
    stfs f0, 0x100(r31)
    li r6, 0x0
    addi r0, r4, fn_18_47A4@l
    addi r3, r3, lbl_802B2900@l
    stb r6, 0x108(r31)
    mr r4, r31
    li r5, -0x1
    li r6, 0x100
    stfs f0, 0x10c(r31)
    stfs f0, 0x110(r31)
    stfs f0, 0x114(r31)
    stfs f0, 0x118(r31)
    stfs f0, 0x11c(r31)
    stfs f0, 0x120(r31)
    stfs f0, 0x124(r31)
    stfs f0, 0x128(r31)
    stfs f0, 0x12c(r31)
    stfs f0, 0x130(r31)
    stfs f0, 0x134(r31)
    stfs f0, 0x138(r31)
    stfs f0, 0x13c(r31)
    stfs f0, 0x140(r31)
    stfs f0, 0x144(r31)
    stfs f0, 0x148(r31)
    stfs f0, 0x14c(r31)
    stfs f0, 0x150(r31)
    stfs f0, 0x154(r31)
    stfs f0, 0x158(r31)
    stfs f0, 0x15c(r31)
    stfs f0, 0x160(r31)
    stfs f0, 0x164(r31)
    stfs f0, 0x168(r31)
    stfs f0, 0x16c(r31)
    stw r7, 0x20(r31)
    stw r0, 0x24(r31)
    bl fn_8003D1D4
    mr. r30, r3
    beq L_00004170
    li r4, 0x4
    li r5, 0x0
    bl fn_8002010C
    lis r3, fn_8003D75C@ha
    lis r4, fn_18_5DA8@ha
    addi r0, r3, fn_8003D75C@l
    lis r3, lbl_18_data_14@ha
    stw r0, 0x24(r30)
    addi r0, r4, fn_18_5DA8@l
    addi r4, r3, lbl_18_data_14@l
    stw r0, 0x2c(r30)
    lwz r0, 0x3c(r4)
    cmpwi r0, 0x0
    blt L_000040A0
    stw r0, 0xa8(r30)
    b L_000040B8
    L_000040A0:
    li r0, 0x0
    stw r0, 0xa8(r30)
    stw r0, 0x2c(r30)
    lhz r0, 0x6(r30)
    rlwinm r0, r0, 0, 16, 30
    sth r0, 0x6(r30)
    L_000040B8:
    lfs f0, 0x44(r4)
    li r0, 0x0
    li r3, 0x1
    stfs f0, 0x80(r30)
    lfs f0, 0x48(r4)
    stfs f0, 0x84(r30)
    lfs f0, 0x4c(r4)
    stfs f0, 0x88(r30)
    stw r0, 0x98(r30)
    stw r0, 0x94(r30)
    stw r0, 0x90(r30)
    lbz r0, 0xb0(r30)
    rlwimi r0, r3, 7, 24, 24
    stb r0, 0xb0(r30)
    lwz r3, 0x40(r4)
    cmpwi r3, 0x0
    blt L_00004154
    cmpwi r3, 0x20d
    bne L_00004120
    mr r4, r30
    addi r6, r30, 0x40
    li r5, 0x0
    li r7, 0x1002
    bl fn_80067D2C
    sth r3, 0xdc(r30)
    b L_00004144
    L_00004120:
    mr r4, r30
    addi r6, r30, 0x40
    li r5, 0x0
    li r7, 0x19ff
    bl fn_80067D2C
    sth r3, 0xdc(r30)
    lhz r0, 0xc8(r30)
    ori r0, r0, 0x2000
    sth r0, 0xc8(r30)
    L_00004144:
    lis r3, fn_18_5E3C@ha
    addi r0, r3, fn_18_5E3C@l
    stw r0, 0x28(r30)
    b L_0000415C
    L_00004154:
    li r0, -0x1
    sth r0, 0xdc(r30)
    L_0000415C:
    lis r3, fn_18_5DF4@ha
    li r0, 0x11
    addi r3, r3, fn_18_5DF4@l
    stw r3, 0xc4(r30)
    stb r0, 0xcc(r30)
    L_00004170:
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x100
    bl fn_8003D1D4
    mr. r30, r3
    beq L_000042A0
    li r4, 0x4
    li r5, 0x0
    bl fn_8002010C
    lis r3, fn_8003D75C@ha
    lis r4, fn_18_5DA8@ha
    addi r0, r3, fn_8003D75C@l
    lis r3, lbl_18_data_14@ha
    stw r0, 0x24(r30)
    addi r0, r4, fn_18_5DA8@l
    addi r4, r3, lbl_18_data_14@l
    stw r0, 0x2c(r30)
    lwz r0, 0x64(r4)
    cmpwi r0, 0x0
    blt L_000041D0
    stw r0, 0xa8(r30)
    b L_000041E8
    L_000041D0:
    li r0, 0x0
    stw r0, 0xa8(r30)
    stw r0, 0x2c(r30)
    lhz r0, 0x6(r30)
    rlwinm r0, r0, 0, 16, 30
    sth r0, 0x6(r30)
    L_000041E8:
    lfs f0, 0x6c(r4)
    li r0, 0x0
    li r3, 0x1
    stfs f0, 0x80(r30)
    lfs f0, 0x70(r4)
    stfs f0, 0x84(r30)
    lfs f0, 0x74(r4)
    stfs f0, 0x88(r30)
    stw r0, 0x98(r30)
    stw r0, 0x94(r30)
    stw r0, 0x90(r30)
    lbz r0, 0xb0(r30)
    rlwimi r0, r3, 7, 24, 24
    stb r0, 0xb0(r30)
    lwz r3, 0x68(r4)
    cmpwi r3, 0x0
    blt L_00004284
    cmpwi r3, 0x20d
    bne L_00004250
    mr r4, r30
    addi r6, r30, 0x40
    li r5, 0x0
    li r7, 0x1002
    bl fn_80067D2C
    sth r3, 0xdc(r30)
    b L_00004274
    L_00004250:
    mr r4, r30
    addi r6, r30, 0x40
    li r5, 0x0
    li r7, 0x19ff
    bl fn_80067D2C
    sth r3, 0xdc(r30)
    lhz r0, 0xc8(r30)
    ori r0, r0, 0x2000
    sth r0, 0xc8(r30)
    L_00004274:
    lis r3, fn_18_5E3C@ha
    addi r0, r3, fn_18_5E3C@l
    stw r0, 0x28(r30)
    b L_0000428C
    L_00004284:
    li r0, -0x1
    sth r0, 0xdc(r30)
    L_0000428C:
    lis r3, fn_18_5DF4@ha
    li r0, 0x11
    addi r3, r3, fn_18_5DF4@l
    stw r3, 0xc4(r30)
    stb r0, 0xcc(r30)
    L_000042A0:
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x100
    bl fn_8003D1D4
    mr. r30, r3
    beq L_000043D0
    li r4, 0x4
    li r5, 0x0
    bl fn_8002010C
    lis r3, fn_8003D75C@ha
    lis r4, fn_18_5DA8@ha
    addi r0, r3, fn_8003D75C@l
    lis r3, lbl_18_data_14@ha
    stw r0, 0x24(r30)
    addi r0, r4, fn_18_5DA8@l
    addi r4, r3, lbl_18_data_14@l
    stw r0, 0x2c(r30)
    lwz r0, 0x50(r4)
    cmpwi r0, 0x0
    blt L_00004300
    stw r0, 0xa8(r30)
    b L_00004318
    L_00004300:
    li r0, 0x0
    stw r0, 0xa8(r30)
    stw r0, 0x2c(r30)
    lhz r0, 0x6(r30)
    rlwinm r0, r0, 0, 16, 30
    sth r0, 0x6(r30)
    L_00004318:
    lfs f0, 0x58(r4)
    li r0, 0x0
    li r3, 0x1
    stfs f0, 0x80(r30)
    lfs f0, 0x5c(r4)
    stfs f0, 0x84(r30)
    lfs f0, 0x60(r4)
    stfs f0, 0x88(r30)
    stw r0, 0x98(r30)
    stw r0, 0x94(r30)
    stw r0, 0x90(r30)
    lbz r0, 0xb0(r30)
    rlwimi r0, r3, 7, 24, 24
    stb r0, 0xb0(r30)
    lwz r3, 0x54(r4)
    cmpwi r3, 0x0
    blt L_000043B4
    cmpwi r3, 0x20d
    bne L_00004380
    mr r4, r30
    addi r6, r30, 0x40
    li r5, 0x0
    li r7, 0x1002
    bl fn_80067D2C
    sth r3, 0xdc(r30)
    b L_000043A4
    L_00004380:
    mr r4, r30
    addi r6, r30, 0x40
    li r5, 0x0
    li r7, 0x19ff
    bl fn_80067D2C
    sth r3, 0xdc(r30)
    lhz r0, 0xc8(r30)
    ori r0, r0, 0x2000
    sth r0, 0xc8(r30)
    L_000043A4:
    lis r3, fn_18_5E3C@ha
    addi r0, r3, fn_18_5E3C@l
    stw r0, 0x28(r30)
    b L_000043BC
    L_000043B4:
    li r0, -0x1
    sth r0, 0xdc(r30)
    L_000043BC:
    lis r3, fn_18_5DF4@ha
    li r0, 0x11
    addi r3, r3, fn_18_5DF4@l
    stw r3, 0xc4(r30)
    stb r0, 0xcc(r30)
    L_000043D0:
    cmplwi r30, 0x0
    beq L_000043E4
    lis r3, fn_18_49B4@ha
    addi r0, r3, fn_18_49B4@l
    stw r0, 0x20(r30)
    L_000043E4:
    li r28, 0x0
    L_000043E8:
    addi r0, r28, 0xd
    li r30, 0x0
    cmpwi r0, 0x13
    bge L_0000453C
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x110
    bl fn_8003D1D4
    mr. r30, r3
    beq L_0000453C
    li r4, 0x4
    li r5, 0x0
    bl fn_8002010C
    lis r3, fn_8003D75C@ha
    addi r0, r28, 0xd
    addi r4, r3, fn_8003D75C@l
    lis r3, fn_18_5DA8@ha
    stw r4, 0x24(r30)
    addi r3, r3, fn_18_5DA8@l
    cmpwi r0, 0x13
    stw r3, 0x2c(r30)
    bge L_0000453C
    mulli r4, r0, 0x14
    lis r3, lbl_18_data_14@ha
    addi r0, r3, lbl_18_data_14@l
    add r4, r0, r4
    lwz r0, 0x0(r4)
    cmpwi r0, 0x0
    blt L_0000446C
    stw r0, 0xa8(r30)
    b L_00004484
    L_0000446C:
    li r0, 0x0
    stw r0, 0xa8(r30)
    stw r0, 0x2c(r30)
    lhz r0, 0x6(r30)
    rlwinm r0, r0, 0, 16, 30
    sth r0, 0x6(r30)
    L_00004484:
    lfs f0, 0x8(r4)
    li r0, 0x0
    li r3, 0x1
    stfs f0, 0x80(r30)
    lfs f0, 0xc(r4)
    stfs f0, 0x84(r30)
    lfs f0, 0x10(r4)
    stfs f0, 0x88(r30)
    stw r0, 0x98(r30)
    stw r0, 0x94(r30)
    stw r0, 0x90(r30)
    lbz r0, 0xb0(r30)
    rlwimi r0, r3, 7, 24, 24
    stb r0, 0xb0(r30)
    lwz r3, 0x4(r4)
    cmpwi r3, 0x0
    blt L_00004520
    cmpwi r3, 0x20d
    bne L_000044EC
    mr r4, r30
    addi r6, r30, 0x40
    li r5, 0x0
    li r7, 0x1002
    bl fn_80067D2C
    sth r3, 0xdc(r30)
    b L_00004510
    L_000044EC:
    mr r4, r30
    addi r6, r30, 0x40
    li r5, 0x0
    li r7, 0x19ff
    bl fn_80067D2C
    sth r3, 0xdc(r30)
    lhz r0, 0xc8(r30)
    ori r0, r0, 0x2000
    sth r0, 0xc8(r30)
    L_00004510:
    lis r3, fn_18_5E3C@ha
    addi r0, r3, fn_18_5E3C@l
    stw r0, 0x28(r30)
    b L_00004528
    L_00004520:
    li r0, -0x1
    sth r0, 0xdc(r30)
    L_00004528:
    lis r3, fn_18_5DF4@ha
    li r0, 0x11
    addi r3, r3, fn_18_5DF4@l
    stw r3, 0xc4(r30)
    stb r0, 0xcc(r30)
    L_0000453C:
    cmplwi r30, 0x0
    beq L_00004568
    li r0, 0xe38
    lis r3, fn_18_51D0@ha
    stw r0, 0x90(r30)
    addi r0, r3, fn_18_51D0@l
    lwz r3, 0x10(r30)
    lwz r3, 0x10(r3)
    stw r3, 0x100(r30)
    stb r28, 0x104(r30)
    stw r0, 0x20(r30)
    L_00004568:
    addi r28, r28, 0x1
    cmpwi r28, 0x6
    blt L_000043E8
    lis r3, lbl_802B2900@ha
    mr r28, r31
    addi r31, r3, lbl_802B2900@l
    li r29, 0x0
    L_00004584:
    mr r3, r31
    mr r4, r28
    li r5, -0x1
    li r6, 0x120
    bl fn_8003D1D4
    mr. r30, r3
    beq L_000046B0
    li r4, 0x4
    li r5, 0x0
    bl fn_8002010C
    lis r3, fn_8003D75C@ha
    lis r4, fn_18_5DA8@ha
    addi r0, r3, fn_8003D75C@l
    lis r3, lbl_18_data_14@ha
    stw r0, 0x24(r30)
    addi r0, r4, fn_18_5DA8@l
    addi r4, r3, lbl_18_data_14@l
    stw r0, 0x2c(r30)
    lwz r0, 0x0(r4)
    cmpwi r0, 0x0
    blt L_000045E0
    stw r0, 0xa8(r30)
    b L_000045F8
    L_000045E0:
    li r0, 0x0
    stw r0, 0xa8(r30)
    stw r0, 0x2c(r30)
    lhz r0, 0x6(r30)
    rlwinm r0, r0, 0, 16, 30
    sth r0, 0x6(r30)
    L_000045F8:
    lfs f0, 0x8(r4)
    li r0, 0x0
    li r3, 0x1
    stfs f0, 0x80(r30)
    lfs f0, 0xc(r4)
    stfs f0, 0x84(r30)
    lfs f0, 0x10(r4)
    stfs f0, 0x88(r30)
    stw r0, 0x98(r30)
    stw r0, 0x94(r30)
    stw r0, 0x90(r30)
    lbz r0, 0xb0(r30)
    rlwimi r0, r3, 7, 24, 24
    stb r0, 0xb0(r30)
    lwz r3, 0x4(r4)
    cmpwi r3, 0x0
    blt L_00004694
    cmpwi r3, 0x20d
    bne L_00004660
    mr r4, r30
    addi r6, r30, 0x40
    li r5, 0x0
    li r7, 0x1002
    bl fn_80067D2C
    sth r3, 0xdc(r30)
    b L_00004684
    L_00004660:
    mr r4, r30
    addi r6, r30, 0x40
    li r5, 0x0
    li r7, 0x19ff
    bl fn_80067D2C
    sth r3, 0xdc(r30)
    lhz r0, 0xc8(r30)
    ori r0, r0, 0x2000
    sth r0, 0xc8(r30)
    L_00004684:
    lis r3, fn_18_5E3C@ha
    addi r0, r3, fn_18_5E3C@l
    stw r0, 0x28(r30)
    b L_0000469C
    L_00004694:
    li r0, -0x1
    sth r0, 0xdc(r30)
    L_0000469C:
    lis r3, fn_18_5DF4@ha
    li r0, 0x11
    addi r3, r3, fn_18_5DF4@l
    stw r3, 0xc4(r30)
    stb r0, 0xcc(r30)
    L_000046B0:
    cmplwi r30, 0x0
    beq L_00004778
    cmpwi r29, 0x0
    bne L_000046E4
    lis r4, lbl_18_rodata_74@ha
    mr r3, r30
    lfs f1, lbl_18_rodata_74@l(r4)
    clrlwi r5, r29, 24
    li r4, 0x9
    li r6, 0x0
    li r7, 0x0
    bl fn_18_49F0
    b L_00004778
    L_000046E4:
    subi r0, r29, 0x1
    lis r5, 0x4330
    xoris r0, r0, 0x8000
    lis r3, lbl_18_rodata_B8@ha
    stw r0, 0xc(r1)
    lis r4, lbl_18_rodata_140@ha
    lfd f4, lbl_18_rodata_B8@l(r3)
    lis r6, lbl_18_rodata_90@ha
    stw r5, 0x8(r1)
    xoris r0, r29, 0x8000
    lfs f3, lbl_18_rodata_90@l(r6)
    lis r3, lbl_18_rodata_118@ha
    lfd f0, 0x8(r1)
    li r6, 0x0
    lfs f1, lbl_18_rodata_140@l(r4)
    addi r4, r3, lbl_18_rodata_118@l
    fsubs f0, f0, f4
    lfs f2, 0x0(r4)
    stw r5, 0x18(r1)
    lis r3, lbl_18_rodata_144@ha
    clrlwi r5, r29, 24
    li r4, 0xa
    fmuls f0, f1, f0
    lfs f1, lbl_18_rodata_144@l(r3)
    stw r0, 0x1c(r1)
    mr r3, r30
    li r7, 0x2000
    fmuls f3, f3, f0
    lfd f0, 0x18(r1)
    fdivs f2, f3, f2
    fctiwz f2, f2
    fsubs f0, f0, f4
    stfd f2, 0x10(r1)
    fmuls f1, f1, f0
    lwz r0, 0x14(r1)
    stw r0, 0x94(r30)
    bl fn_18_49F0
    L_00004778:
    addi r29, r29, 0x1
    cmpwi r29, 0x8
    blt L_00004584
    L_00004784:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    lwz r28, 0x20(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}
