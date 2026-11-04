#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 lbl_8029A8B0[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802A2D0C[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385AF4[];
extern u8 lbl_80385B00[];
extern u8 lbl_80386148[];
extern u8 lbl_9_bss_274[];
extern u8 lbl_9_bss_2E8[];
extern u8 lbl_9_rodata_128[];
extern u8 lbl_9_rodata_160[];
extern u8 lbl_9_rodata_170[];
extern u8 lbl_9_rodata_CC[];
extern u8 lbl_9_rodata_D0[];
extern u8 lbl_9_rodata_D8[];
extern void fn_8001AF34(void);
extern void fn_8003CE84(void);
extern void fn_8003CFD0(void);
extern void fn_800A0E08(void);
extern void fn_800A0E4C(void);
extern void fn_800AC958(void);
extern void fn_800C3A04(void);
extern void fn_800C3AF8(void);
extern void fn_800C3B24(void);
extern void fn_801EFB1C(void);
extern void fn_8_40D0(void);
extern void fn_8_4144(void);
extern void fn_8_4174(void);
extern void fn_8_4DDC(void);
extern void fn_8_4E04(void);
extern void fn_8_7CC0(void);
extern void fn_9_170(void);

asm void fn_9_19B0(void) {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    stw r29, 0x34(r1)
    mr r29, r3
    lwz r0, 0x34(r3)
    cmpwi r0, 0x1
    beq L_00001A20
    bge L_000019E8
    cmpwi r0, 0x0
    bge L_000019F4
    b L_00001AFC
    L_000019E8:
    cmpwi r0, 0x3
    bge L_00001AFC
    b L_00001AE4
    L_000019F4:
    bl fn_8001AF34
    cmpwi r3, 0x0
    bne L_000026AC
    mr r3, r29
    bl fn_9_170
    stw r3, 0x38(r29)
    lwz r3, 0x34(r29)
    addi r0, r3, 0x1
    stw r0, 0x34(r29)
    b L_00001A20
    b L_000026AC
    L_00001A20:
    lwz r3, 0x38(r29)
    lwz r3, 0x0(r3)
    addis r0, r3, 0x1
    cmplwi r0, 0xffff
    bne L_000026AC
    lis r4, lbl_80386148@ha
    li r5, 0x0
    lis r3, lbl_80385AF4@ha
    li r0, 0x1e
    stb r5, lbl_80386148@l(r4)
    stw r0, lbl_80385AF4@l(r3)
    lwz r3, 0xbc(r29)
    cmplwi r3, 0x0
    beq L_00001A5C
    bl fn_8_4E04
    L_00001A5C:
    lis r3, lbl_802A2D0C@ha
    addi r3, r3, lbl_802A2D0C@l
    lbz r0, 0x4(r3)
    cmplwi r0, 0x0
    beq L_00001AD0
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lbz r0, 0x140(r3)
    cmpwi r0, 0x5
    bge L_00001A9C
    cmpwi r0, 0x0
    beq L_00001AB4
    blt L_00001AC4
    cmpwi r0, 0x3
    bge L_00001AB4
    b L_00001AC4
    L_00001A9C:
    cmpwi r0, 0x8
    beq L_00001AC4
    bge L_00001AC4
    cmpwi r0, 0x7
    bge L_00001AB4
    b L_00001AC4
    L_00001AB4:
    li r3, 0x8
    li r4, 0x1
    bl fn_800A0E4C
    b L_00001AD0
    L_00001AC4:
    li r3, 0x7
    li r4, 0x1
    bl fn_800A0E4C
    L_00001AD0:
    lwz r3, 0x34(r29)
    addi r0, r3, 0x1
    stw r0, 0x34(r29)
    b L_00001AE4
    b L_000026AC
    L_00001AE4:
    mr r3, r29
    bl fn_800C3A04
    bl fn_800AC958
    lwz r3, 0x34(r29)
    addi r0, r3, 0x1
    stw r0, 0x34(r29)
    L_00001AFC:
    lwz r0, 0x160(r29)
    cmpwi r0, 0x0
    beq L_00001B20
    lis r3, lbl_80385B00@ha
    lfs f1, 0x114(r29)
    lfs f0, lbl_80385B00@l(r3)
    fadds f0, f1, f0
    stfs f0, 0x114(r29)
    b L_00001B40
    L_00001B20:
    lis r3, lbl_9_rodata_170@ha
    lfs f1, 0x110(r29)
    lfs f0, lbl_9_rodata_170@l(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00001B40
    li r0, 0x1
    stw r0, 0x160(r29)
    L_00001B40:
    lis r3, lbl_80385B00@ha
    lfs f1, 0x110(r29)
    lfs f0, lbl_80385B00@l(r3)
    fadds f0, f1, f0
    stfs f0, 0x110(r29)
    lwz r0, 0xbc(r29)
    cmplwi r0, 0x0
    beq L_00001CCC
    bl fn_8_7CC0
    lis r4, lbl_9_bss_2E8@ha
    lwzu r0, lbl_9_bss_2E8@l(r4)
    cmpw r3, r0
    ble L_00001B78
    stw r3, 0x0(r4)
    L_00001B78:
    lwz r3, 0xbc(r29)
    li r4, 0x0
    bl fn_8_40D0
    stw r3, 0xe8(r29)
    lis r3, lbl_9_bss_274@ha
    lwz r0, lbl_9_bss_274@l(r3)
    lwz r3, 0x190(r29)
    slwi r0, r0, 4
    lwz r4, 0xe8(r29)
    add r3, r3, r0
    lha r3, 0x2(r3)
    subi r5, r3, 0x1
    cmpw r4, r5
    blt L_00001BD8
    lwz r3, 0xbc(r29)
    li r4, 0x0
    li r6, 0x0
    bl fn_8_4144
    lwz r3, 0xbc(r29)
    li r4, 0x0
    li r5, 0x0
    bl fn_8_4174
    li r0, 0x1
    stw r0, 0xfc(r29)
    L_00001BD8:
    lwz r0, 0x148(r29)
    cmpwi r0, 0x0
    bne L_00001CCC
    li r30, 0x0
    li r31, 0x0
    L_00001BEC:
    lwz r0, 0x190(r29)
    add r3, r0, r31
    lbz r0, 0x6(r3)
    extsb. r0, r0
    bne L_00001CBC
    lha r4, 0x4(r3)
    lis r0, 0x4330
    stw r0, 0x8(r1)
    lis r3, lbl_9_rodata_D8@ha
    xoris r0, r4, 0x8000
    lfd f1, lbl_9_rodata_D8@l(r3)
    stw r0, 0xc(r1)
    lfs f2, 0x110(r29)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f1
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne L_00001CBC
    lis r3, lbl_9_bss_274@ha
    li r4, 0x0
    stw r30, lbl_9_bss_274@l(r3)
    li r6, 0x0
    lwz r5, 0x190(r29)
    lwz r3, 0xbc(r29)
    lhax r5, r5, r31
    subi r5, r5, 0x1
    bl fn_8_4144
    lwz r3, 0xbc(r29)
    li r4, 0x0
    li r5, 0x0
    bl fn_8_4174
    lis r3, lbl_9_bss_274@ha
    lwz r6, 0x190(r29)
    addi r4, r3, lbl_9_bss_274@l
    li r5, 0x1
    lwz r3, 0x0(r4)
    cmpwi r30, 0x0
    li r0, 0x0
    slwi r3, r3, 4
    lhax r3, r6, r3
    subi r3, r3, 0x1
    stw r3, 0xe8(r29)
    lwz r3, 0x0(r4)
    lwz r4, 0x190(r29)
    slwi r3, r3, 4
    addi r3, r3, 0x6
    stbx r5, r4, r3
    stw r0, 0xfc(r29)
    bne L_00001CBC
    lis r3, lbl_9_rodata_CC@ha
    lfs f0, lbl_9_rodata_CC@l(r3)
    stfs f0, 0xf8(r29)
    L_00001CBC:
    addi r30, r30, 0x1
    addi r31, r31, 0x10
    cmpwi r30, 0x8
    blt L_00001BEC
    L_00001CCC:
    lwz r4, 0x148(r29)
    cmpwi r4, 0x0
    beq L_00001D10
    li r3, 0x5a
    bl fn_800A0E08
    lwz r0, 0xfc(r29)
    cmpwi r0, 0x0
    beq L_00002684
    lis r3, lbl_802B2900@ha
    mr r4, r29
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CE84
    lis r3, lbl_802B2900@ha
    mr r4, r29
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    b L_000026AC
    L_00001D10:
    lis r3, lbl_8029A8B0@ha
    addi r3, r3, lbl_8029A8B0@l
    lwz r3, 0x10(r3)
    rlwinm. r0, r3, 0, 19, 19
    beq L_00001DB0
    lwz r3, 0x40(r29)
    bl fn_800C3AF8
    li r0, 0x1
    lis r3, lbl_9_bss_274@ha
    stw r0, 0x148(r29)
    li r0, 0x7
    li r4, 0x0
    li r6, 0x0
    stw r0, lbl_9_bss_274@l(r3)
    lwz r5, 0x190(r29)
    lwz r3, 0xbc(r29)
    lha r5, 0x70(r5)
    subi r5, r5, 0x1
    bl fn_8_4144
    lwz r3, 0xbc(r29)
    li r4, 0x0
    li r5, 0x0
    bl fn_8_4174
    lis r3, lbl_9_bss_274@ha
    lwz r6, 0x190(r29)
    addi r4, r3, lbl_9_bss_274@l
    li r5, 0x1
    lwz r3, 0x0(r4)
    li r0, 0x0
    slwi r3, r3, 4
    lhax r3, r6, r3
    subi r3, r3, 0x1
    stw r3, 0xe8(r29)
    lwz r3, 0x0(r4)
    lwz r4, 0x190(r29)
    slwi r3, r3, 4
    add r3, r4, r3
    stb r5, 0x6(r3)
    stw r0, 0xfc(r29)
    b L_00002244
    L_00001DB0:
    rlwinm. r0, r3, 0, 23, 23
    beq L_00002044
    lis r3, lbl_9_bss_274@ha
    lwz r0, lbl_9_bss_274@l(r3)
    cmpwi r0, 0x0
    bne L_00001DD4
    lwz r0, 0xfc(r29)
    cmpwi r0, 0x0
    beq L_00002044
    L_00001DD4:
    lwz r3, 0x40(r29)
    bl fn_800C3AF8
    lwz r3, 0x118(r29)
    addi r0, r3, 0x1
    stw r0, 0x118(r29)
    b L_00001E00
    L_00001DEC:
    cmplwi r0, 0x2
    beq L_00001E1C
    lwz r3, 0x118(r29)
    addi r0, r3, 0x1
    stw r0, 0x118(r29)
    L_00001E00:
    lwz r5, 0x118(r29)
    lwz r4, 0x1c0(r29)
    mulli r3, r5, 0x4c
    addi r0, r3, 0x20
    lwzx r0, r4, r0
    clrlwi. r0, r0, 16
    bne L_00001DEC
    L_00001E1C:
    lwz r0, 0x148(r29)
    cmpwi r0, 0x0
    bne L_00002244
    stw r5, 0x11c(r29)
    lwz r0, 0x118(r29)
    lwz r3, 0x1c0(r29)
    mulli r0, r0, 0x4c
    add r3, r3, r0
    lwz r0, 0x20(r3)
    clrlwi r0, r0, 16
    cmplwi r0, 0x2
    bne L_00001EAC
    lwz r4, 0x24(r3)
    lis r0, 0x4330
    stw r0, 0x8(r1)
    lis r3, lbl_9_rodata_128@ha
    lfd f1, lbl_9_rodata_128@l(r3)
    li r5, -0x1
    stw r4, 0x150(r29)
    li r4, 0x0
    li r3, 0x1
    li r0, 0x2
    lwz r6, 0x150(r29)
    stw r6, 0xc(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f1
    stfs f0, 0x110(r29)
    stw r5, 0x128(r29)
    stw r5, 0x12c(r29)
    stw r4, 0x14c(r29)
    stw r3, 0x140(r29)
    stw r0, 0x130(r29)
    lwz r3, 0x118(r29)
    subi r0, r3, 0x1
    stw r0, 0x118(r29)
    b L_00002244
    L_00001EAC:
    lwz r3, 0x30(r3)
    li r0, 0x1
    stw r3, 0x128(r29)
    lwz r3, 0x118(r29)
    lwz r4, 0x1c0(r29)
    mulli r3, r3, 0x4c
    add r3, r4, r3
    lwz r3, 0x34(r3)
    stw r3, 0x12c(r29)
    lwz r3, 0x118(r29)
    lwz r4, 0x1c0(r29)
    mulli r3, r3, 0x4c
    add r3, r4, r3
    lwz r4, 0x24(r3)
    lwz r3, 0x70(r3)
    subf r3, r4, r3
    stw r3, 0x14c(r29)
    lwz r3, 0x11c(r29)
    addi r3, r3, 0x1
    stw r3, 0x11c(r29)
    stw r0, 0x140(r29)
    lwz r6, 0x128(r29)
    cmpwi r6, -0x1
    bne L_00001F18
    lwz r0, 0x12c(r29)
    cmpwi r0, -0x1
    beq L_00002244
    L_00001F18:
    lwz r0, 0x120(r29)
    cmpw r6, r0
    bne L_00001F8C
    lwz r3, 0x12c(r29)
    lwz r0, 0x124(r29)
    cmpw r3, r0
    bne L_00001F8C
    lwz r4, 0x118(r29)
    lis r3, lbl_9_rodata_128@ha
    lis r0, 0x4330
    lwz r5, 0x1c0(r29)
    mulli r4, r4, 0x4c
    lfd f1, lbl_9_rodata_128@l(r3)
    stw r0, 0x8(r1)
    add r3, r5, r4
    lwz r0, 0x24(r3)
    stw r0, 0xc(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f1
    stfs f0, 0x110(r29)
    lwz r3, 0x118(r29)
    subi r0, r3, 0x1
    stw r0, 0x118(r29)
    lfs f1, 0x110(r29)
    bl fn_801EFB1C
    stw r3, 0x150(r29)
    li r0, 0x0
    stw r0, 0x130(r29)
    b L_00002244
    L_00001F8C:
    lwz r5, 0x154(r29)
    lis r4, 0x4330
    lis r3, lbl_9_rodata_128@ha
    stw r4, 0x8(r1)
    lfd f2, lbl_9_rodata_128@l(r3)
    stw r6, 0x120(r29)
    lwz r0, 0x12c(r29)
    stw r5, 0xc(r1)
    stw r0, 0x124(r29)
    lfd f0, 0x8(r1)
    lwz r0, 0x118(r29)
    lwz r3, 0x1c0(r29)
    fsubs f1, f0, f2
    mulli r0, r0, 0x4c
    stw r4, 0x10(r1)
    stw r4, 0x18(r1)
    add r3, r3, r0
    lwz r0, 0x24(r3)
    stw r4, 0x20(r1)
    stw r0, 0x14(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f2
    fadds f0, f0, f1
    stfs f0, 0x110(r29)
    lwz r0, 0x154(r29)
    stw r0, 0x1c(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f2
    stfs f0, 0x114(r29)
    lwz r0, 0x154(r29)
    lfs f1, 0x110(r29)
    stw r0, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f2
    fsubs f1, f1, f0
    bl fn_801EFB1C
    stw r3, 0x150(r29)
    li r0, 0x4
    lwz r3, 0x118(r29)
    lwz r4, 0x1c0(r29)
    mulli r3, r3, 0x4c
    add r3, r4, r3
    lwz r3, 0x48(r3)
    stw r3, 0x138(r29)
    stw r0, 0x130(r29)
    b L_00002244
    L_00002044:
    cmpwi r4, 0x0
    bne L_00002244
    lwz r0, 0x11c(r29)
    lis r3, lbl_9_rodata_128@ha
    lis r4, 0x4330
    lwz r5, 0x1c0(r29)
    mulli r0, r0, 0x4c
    lfd f2, lbl_9_rodata_128@l(r3)
    stw r4, 0x20(r1)
    lfs f1, 0x110(r29)
    add r3, r5, r0
    lwz r5, 0x24(r3)
    stw r5, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f2
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00002190
    lwz r0, 0x20(r3)
    clrlwi r0, r0, 16
    cmplwi r0, 0x2
    beq L_00002244
    li r0, 0x1
    stw r0, 0x140(r29)
    lwz r0, 0x11c(r29)
    lwz r3, 0x1c0(r29)
    mulli r0, r0, 0x4c
    add r3, r3, r0
    lwz r0, 0x30(r3)
    stw r0, 0x128(r29)
    lwz r0, 0x11c(r29)
    lwz r3, 0x1c0(r29)
    mulli r0, r0, 0x4c
    add r3, r3, r0
    lwz r0, 0x34(r3)
    stw r0, 0x12c(r29)
    lwz r0, 0x11c(r29)
    cmpwi r0, 0x0
    bne L_0000216C
    stw r0, 0x118(r29)
    lwz r0, 0x118(r29)
    lwz r3, 0x1c0(r29)
    mulli r0, r0, 0x4c
    stw r4, 0x20(r1)
    add r4, r3, r0
    lwz r3, 0x24(r4)
    lwz r0, 0x70(r4)
    subf r0, r3, r0
    stw r0, 0x14c(r29)
    lwz r0, 0x128(r29)
    stw r0, 0x120(r29)
    lwz r0, 0x12c(r29)
    stw r0, 0x124(r29)
    lwz r0, 0x154(r29)
    lfs f1, 0x110(r29)
    slwi r0, r0, 1
    stw r0, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f2
    fsubs f1, f1, f0
    bl fn_801EFB1C
    stw r3, 0x150(r29)
    lis r4, lbl_9_rodata_CC@ha
    li r0, 0x4
    lfs f0, lbl_9_rodata_CC@l(r4)
    stw r0, 0x130(r29)
    stfs f0, 0x114(r29)
    lwz r0, 0x118(r29)
    lwz r3, 0x1c0(r29)
    mulli r0, r0, 0x4c
    add r3, r3, r0
    lwz r0, 0x48(r3)
    stw r0, 0x138(r29)
    b L_00002180
    L_0000216C:
    lfs f1, 0x110(r29)
    bl fn_801EFB1C
    stw r3, 0x150(r29)
    li r0, 0x0
    stw r0, 0x130(r29)
    L_00002180:
    lwz r3, 0x11c(r29)
    addi r0, r3, 0x1
    stw r0, 0x11c(r29)
    b L_00002244
    L_00002190:
    subi r0, r5, 0x14
    stw r4, 0x20(r1)
    stw r0, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f2
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00002244
    lwz r0, 0x30(r3)
    stw r0, 0x128(r29)
    lwz r0, 0x11c(r29)
    lwz r3, 0x1c0(r29)
    mulli r0, r0, 0x4c
    add r3, r3, r0
    lwz r0, 0x34(r3)
    stw r0, 0x12c(r29)
    lwz r3, 0x128(r29)
    lwz r0, 0x120(r29)
    cmpw r3, r0
    bne L_000021F0
    lwz r3, 0x12c(r29)
    lwz r0, 0x124(r29)
    cmpw r3, r0
    beq L_00002244
    L_000021F0:
    li r0, 0x1
    stw r0, 0x140(r29)
    lfs f1, 0x110(r29)
    bl fn_801EFB1C
    stw r3, 0x150(r29)
    li r3, 0x0
    stw r3, 0x130(r29)
    lwz r0, 0x128(r29)
    cmpwi r0, -0x1
    bne L_00002228
    lwz r0, 0x12c(r29)
    cmpwi r0, -0x1
    bne L_00002228
    stw r3, 0x138(r29)
    L_00002228:
    li r3, 0xe
    li r0, 0x1c
    stw r3, 0x158(r29)
    stw r0, 0x15c(r29)
    lwz r3, 0x11c(r29)
    addi r0, r3, 0x1
    stw r0, 0x11c(r29)
    L_00002244:
    lwz r0, 0x148(r29)
    cmpwi r0, 0x0
    bne L_00002684
    lwz r0, 0x140(r29)
    cmpwi r0, 0x0
    beq L_00002684
    lwz r4, 0x150(r29)
    lis r0, 0x4330
    lis r3, lbl_9_rodata_128@ha
    stw r0, 0x20(r1)
    lfd f1, lbl_9_rodata_128@l(r3)
    stw r4, 0x24(r1)
    lfs f2, 0x110(r29)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f1
    fsubs f1, f2, f0
    bl fn_801EFB1C
    lwz r0, 0x130(r29)
    mr r31, r3
    cmpwi r0, 0x3
    beq L_0000255C
    bge L_000022B4
    cmpwi r0, 0x1
    beq L_000023B8
    bge L_00002428
    cmpwi r0, 0x0
    bge L_000022C4
    b L_00002684
    L_000022B4:
    cmpwi r0, 0x5
    beq L_00002600
    bge L_00002684
    b L_000025C4
    L_000022C4:
    lwz r3, 0x128(r29)
    lwz r0, 0x120(r29)
    cmpw r3, r0
    bne L_0000236C
    lwz r3, 0x12c(r29)
    lwz r0, 0x124(r29)
    cmpw r3, r0
    bne L_0000236C
    lwz r5, 0x118(r29)
    lis r3, lbl_9_rodata_CC@ha
    addi r4, r3, lbl_9_rodata_CC@l
    lis r3, lbl_802A2D0C@ha
    addi r0, r5, 0x1
    lfs f0, 0x0(r4)
    stw r0, 0x118(r29)
    addi r3, r3, lbl_802A2D0C@l
    lwz r0, 0x118(r29)
    lwz r4, 0x1c0(r29)
    mulli r0, r0, 0x4c
    add r5, r4, r0
    lwz r4, 0x24(r5)
    lwz r0, 0x70(r5)
    subf r0, r4, r0
    stw r0, 0x14c(r29)
    stfs f0, 0x114(r29)
    lwz r0, 0x118(r29)
    lwz r4, 0x1c0(r29)
    mulli r0, r0, 0x4c
    add r4, r4, r0
    lwz r0, 0x48(r4)
    stw r0, 0x138(r29)
    lbz r0, 0x5(r3)
    cmplwi r0, 0x0
    beq L_00002360
    lwz r4, 0x138(r29)
    li r5, 0x0
    lwz r3, 0x40(r29)
    subi r4, r4, 0x1
    bl fn_800C3B24
    L_00002360:
    li r0, 0x0
    stw r0, 0x140(r29)
    b L_00002684
    L_0000236C:
    lis r3, lbl_802A2D0C@ha
    addi r3, r3, lbl_802A2D0C@l
    lbz r0, 0x5(r3)
    cmplwi r0, 0x0
    beq L_000023AC
    lwz r0, 0x118(r29)
    lwz r3, 0x1c0(r29)
    mulli r0, r0, 0x4c
    add r3, r3, r0
    lwz r0, 0x6c(r3)
    rlwinm. r0, r0, 0, 13, 13
    beq L_000023AC
    lwz r3, 0x40(r29)
    li r5, 0x0
    lwz r4, 0x138(r29)
    bl fn_800C3B24
    L_000023AC:
    lwz r3, 0x130(r29)
    addi r0, r3, 0x1
    stw r0, 0x130(r29)
    L_000023B8:
    lwz r5, 0x154(r29)
    cmplw r31, r5
    blt L_000023E0
    lis r3, lbl_9_rodata_D0@ha
    lfs f0, lbl_9_rodata_D0@l(r3)
    stfs f0, 0x18c(r29)
    lwz r3, 0x130(r29)
    addi r0, r3, 0x1
    stw r0, 0x130(r29)
    b L_00002428
    L_000023E0:
    lis r0, 0x4330
    subf r4, r31, r5
    stw r4, 0x24(r1)
    lis r3, lbl_9_rodata_128@ha
    lis r4, lbl_9_rodata_D0@ha
    lfd f2, lbl_9_rodata_128@l(r3)
    stw r0, 0x20(r1)
    lfs f3, lbl_9_rodata_D0@l(r4)
    lfd f0, 0x20(r1)
    stw r5, 0x1c(r1)
    fsubs f1, f0, f2
    stw r0, 0x18(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    fsubs f0, f3, f0
    stfs f0, 0x18c(r29)
    b L_00002684
    L_00002428:
    lwz r3, 0x118(r29)
    lwz r4, 0x1c0(r29)
    addi r3, r3, 0x1
    mulli r0, r3, 0x4c
    stw r3, 0x118(r29)
    add r3, r4, r0
    lwz r0, 0x20(r3)
    clrlwi r0, r0, 16
    cmplwi r0, 0x2
    bne L_000024DC
    lwz r0, 0x148(r29)
    cmpwi r0, 0x0
    bne L_0000255C
    lis r3, lbl_9_bss_274@ha
    li r0, 0x7
    stw r0, lbl_9_bss_274@l(r3)
    li r4, 0x0
    li r6, 0x0
    lwz r5, 0x190(r29)
    lwz r3, 0xbc(r29)
    lha r5, 0x70(r5)
    subi r5, r5, 0x1
    bl fn_8_4144
    lwz r3, 0xbc(r29)
    li r4, 0x0
    li r5, 0x0
    bl fn_8_4174
    lis r3, lbl_9_bss_274@ha
    lwz r6, 0x190(r29)
    addi r4, r3, lbl_9_bss_274@l
    li r5, 0x1
    lwz r3, 0x0(r4)
    li r0, 0x0
    slwi r3, r3, 4
    lhax r3, r6, r3
    subi r3, r3, 0x1
    stw r3, 0xe8(r29)
    lwz r3, 0x0(r4)
    lwz r4, 0x190(r29)
    slwi r3, r3, 4
    add r3, r4, r3
    stb r5, 0x6(r3)
    stw r0, 0xfc(r29)
    stw r5, 0x148(r29)
    b L_0000255C
    L_000024DC:
    lwz r3, 0x128(r29)
    lwz r0, 0x120(r29)
    cmpw r3, r0
    beq L_000024FC
    stw r3, 0x120(r29)
    li r0, -0x1
    stw r0, 0x128(r29)
    b L_00002500
    L_000024FC:
    stw r3, 0x120(r29)
    L_00002500:
    lwz r3, 0x12c(r29)
    lwz r0, 0x124(r29)
    cmpw r3, r0
    beq L_00002520
    stw r3, 0x124(r29)
    li r0, -0x1
    stw r0, 0x12c(r29)
    b L_00002524
    L_00002520:
    stw r3, 0x124(r29)
    L_00002524:
    lwz r0, 0x118(r29)
    lis r3, lbl_9_rodata_CC@ha
    lwz r4, 0x1c0(r29)
    mulli r0, r0, 0x4c
    lfs f0, lbl_9_rodata_CC@l(r3)
    add r4, r4, r0
    lwz r3, 0x24(r4)
    lwz r0, 0x70(r4)
    subf r0, r3, r0
    stw r0, 0x14c(r29)
    stfs f0, 0x114(r29)
    lwz r3, 0x130(r29)
    addi r0, r3, 0x1
    stw r0, 0x130(r29)
    L_0000255C:
    lwz r5, 0x154(r29)
    slwi r3, r5, 1
    cmplw r31, r3
    blt L_00002588
    lis r3, lbl_9_rodata_CC@ha
    lfs f0, lbl_9_rodata_CC@l(r3)
    stfs f0, 0x18c(r29)
    lwz r3, 0x130(r29)
    addi r0, r3, 0x1
    stw r0, 0x130(r29)
    b L_00002684
    L_00002588:
    lis r0, 0x4330
    subf r4, r31, r3
    stw r4, 0x24(r1)
    lis r3, lbl_9_rodata_128@ha
    lfd f2, lbl_9_rodata_128@l(r3)
    stw r0, 0x20(r1)
    lfd f0, 0x20(r1)
    stw r5, 0x1c(r1)
    fsubs f1, f0, f2
    stw r0, 0x18(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    stfs f0, 0x18c(r29)
    b L_00002684
    L_000025C4:
    lwz r0, 0x154(r29)
    lwz r3, 0x158(r29)
    slwi r0, r0, 1
    add r0, r3, r0
    cmplw r31, r0
    blt L_00002684
    lwz r0, 0x118(r29)
    lwz r3, 0x1c0(r29)
    mulli r0, r0, 0x4c
    add r3, r3, r0
    lwz r0, 0x48(r3)
    stw r0, 0x138(r29)
    lwz r3, 0x130(r29)
    addi r0, r3, 0x1
    stw r0, 0x130(r29)
    L_00002600:
    lwz r0, 0x154(r29)
    lwz r3, 0x15c(r29)
    slwi r0, r0, 1
    add r0, r3, r0
    cmplw r31, r0
    blt L_00002684
    lis r3, lbl_802A2D0C@ha
    addi r3, r3, lbl_802A2D0C@l
    lbz r0, 0x5(r3)
    cmplwi r0, 0x0
    beq L_0000265C
    lwz r0, 0x118(r29)
    lwz r3, 0x1c0(r29)
    mulli r0, r0, 0x4c
    add r3, r3, r0
    lwz r0, 0x20(r3)
    rlwinm. r0, r0, 0, 13, 13
    bne L_0000265C
    lwz r4, 0x138(r29)
    li r5, 0x0
    lwz r3, 0x40(r29)
    subi r4, r4, 0x1
    bl fn_800C3B24
    L_0000265C:
    lwz r0, 0x118(r29)
    cmpwi r0, 0x0
    bne L_0000267C
    lis r3, lbl_9_rodata_160@ha
    lfs f1, 0x110(r29)
    lfs f0, lbl_9_rodata_160@l(r3)
    fsubs f0, f1, f0
    stfs f0, 0x110(r29)
    L_0000267C:
    li r0, 0x0
    stw r0, 0x140(r29)
    L_00002684:
    lwz r3, 0xbc(r29)
    cmplwi r3, 0x0
    beq L_000026AC
    bl fn_8_4DDC
    lis r3, lbl_80385AF4@ha
    lwz r0, lbl_80385AF4@l(r3)
    cmpwi r0, 0x32
    bge L_000026AC
    lwz r3, 0xbc(r29)
    bl fn_8_4DDC
    L_000026AC:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    lwz r29, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}
