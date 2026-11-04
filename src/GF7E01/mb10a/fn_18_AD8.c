#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 jumptable_18_data_4F8[];
extern u8 jumptable_18_data_51C[];
extern u8 lbl_18_rodata_70[];
extern u8 lbl_18_rodata_74[];
extern u8 lbl_18_rodata_90[];
extern u8 lbl_18_rodata_94[];
extern u8 lbl_18_rodata_98[];
extern u8 lbl_18_rodata_9C[];
extern u8 lbl_18_rodata_A0[];
extern u8 lbl_18_rodata_A4[];
extern u8 lbl_18_rodata_A8[];
extern u8 lbl_18_rodata_AC[];
extern u8 lbl_18_rodata_B0[];
extern u8 lbl_18_rodata_B8[];
extern u8 lbl_802A2B60[];
extern u8 lbl_80385B00[];
extern u8 lbl_80385B08[];
extern u8 lbl_803861F0[];
extern void fn_18_1308(void);
extern void fn_8001D1FC(void);
extern void fn_800C25B8(void);
extern void fn_800C29C4(void);
extern void fn_800D1780(void);
extern void fn_800D235C(void);
extern void fn_800D27A8(void);
extern void fn_800FCC9C(void);
extern void fn_800FCD0C(void);
extern void fn_800FE83C(void);

asm void fn_18_AD8(void) {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r3
    stw r30, 0x38(r1)
    lbz r0, 0x108(r3)
    cmplwi r0, 0x0
    bne L_00000B14
    lis r3, lbl_80385B08@ha
    lfs f1, 0x118(r31)
    lfs f0, lbl_80385B08@l(r3)
    fadds f0, f1, f0
    stfs f0, 0x118(r31)
    b L_00000B28
    L_00000B14:
    lis r3, lbl_80385B08@ha
    lfs f1, 0x11c(r31)
    lfs f0, lbl_80385B08@l(r3)
    fadds f0, f1, f0
    stfs f0, 0x11c(r31)
    L_00000B28:
    lwz r4, 0xc0(r31)
    lwz r0, 0xc4(r31)
    lwz r3, 0x0(r4)
    cmplw r3, r0
    bne L_00000B68
    lfs f0, 0x80(r4)
    li r0, 0x1
    stfs f0, 0xc8(r31)
    lwz r3, 0xc0(r31)
    lfs f0, 0x84(r3)
    stfs f0, 0xcc(r31)
    lwz r3, 0xc0(r31)
    lfs f0, 0x88(r3)
    stfs f0, 0xd0(r31)
    stb r0, 0xd5(r31)
    b L_00000B70
    L_00000B68:
    li r0, 0x0
    stb r0, 0xd5(r31)
    L_00000B70:
    mr r3, r31
    bl fn_18_1308
    lis r4, lbl_80385B00@ha
    lis r3, lbl_18_rodata_90@ha
    lfs f3, 0x104(r31)
    lfs f2, lbl_80385B00@l(r4)
    lfs f0, 0x100(r31)
    lfs f1, lbl_18_rodata_90@l(r3)
    fmadds f0, f3, f2, f0
    stfs f0, 0x100(r31)
    lfs f0, 0x100(r31)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r0, 0x24(r1)
    stw r0, 0x94(r31)
    lbz r0, 0x120(r31)
    cmplwi r0, 0x0
    beq L_00000C08
    li r3, 0x1
    bl fn_800FCD0C
    lwz r4, 0x124(r31)
    lis r3, 0x4330
    lwz r0, 0x128(r31)
    lis r5, lbl_18_rodata_B8@ha
    xoris r4, r4, 0x8000
    stw r3, 0x20(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_18_rodata_B8@l(r5)
    stw r4, 0x24(r1)
    lfd f0, 0x20(r1)
    stw r0, 0x2c(r1)
    fsubs f1, f0, f2
    stw r3, 0x28(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f2
    fdivs f1, f1, f0
    bl fn_800FCC9C
    L_00000C08:
    lfs f1, 0x80(r31)
    li r4, 0x18
    lfs f2, 0x84(r31)
    lfs f3, 0x88(r31)
    lwz r3, 0x94(r31)
    bl fn_800FE83C
    lis r4, lbl_803861F0@ha
    addi r3, r1, 0x18
    addi r5, r4, lbl_803861F0@l
    lwz r4, 0x0(r5)
    lwz r0, 0x4(r5)
    stw r4, 0x18(r1)
    stw r0, 0x1c(r1)
    lfs f1, 0xf4(r31)
    bl fn_800D27A8
    lis r3, lbl_803861F0@ha
    lis r4, lbl_18_rodata_94@ha
    addi r7, r3, lbl_803861F0@l
    addi r3, r1, 0x10
    lwz r5, 0x0(r7)
    addi r6, r4, lbl_18_rodata_94@l
    lwz r0, 0x4(r7)
    li r4, 0xff
    stw r5, 0x10(r1)
    li r5, 0xff
    lfs f1, 0x0(r6)
    li r6, 0xff
    stw r0, 0x14(r1)
    li r8, -0x1
    lfs f0, 0xf8(r31)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x28(r1)
    lwz r7, 0x2c(r1)
    bl fn_800D1780
    lis r4, lbl_803861F0@ha
    addi r3, r1, 0x8
    addi r5, r4, lbl_803861F0@l
    lwz r4, 0x0(r5)
    lwz r0, 0x4(r5)
    stw r4, 0x8(r1)
    stw r0, 0xc(r1)
    lfs f1, 0xfc(r31)
    bl fn_800D235C
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lbz r0, 0x142(r3)
    cmplwi r0, 0x5
    bne L_000012F0
    lbz r0, 0xd5(r31)
    cmplwi r0, 0x0
    beq L_000012F0
    lbz r4, 0x132(r31)
    cmplwi r4, 0x0
    bne L_000012F0
    lwz r3, 0xc0(r31)
    lha r0, 0x268(r3)
    cmpwi r0, 0x0
    ble L_000012F0
    lbz r0, 0x108(r31)
    cmplwi r0, 0x0
    beq L_00000D24
    cmplwi r4, 0x0
    bne L_000012F0
    bl fn_8001D1FC
    bl fn_800C29C4
    li r3, 0x5ba
    bl fn_800C25B8
    li r0, 0x1
    stb r0, 0x132(r31)
    b L_000012F0
    L_00000D24:
    lbz r0, 0x12c(r31)
    cmplwi r0, 0x0
    beq L_00000D60
    li r3, 0x592
    bl fn_800C25B8
    li r3, 0x593
    bl fn_800C25B8
    li r3, 0x594
    bl fn_800C25B8
    li r3, 0x596
    bl fn_800C25B8
    li r3, 0x597
    bl fn_800C25B8
    li r0, 0x0
    stb r0, 0x12c(r31)
    L_00000D60:
    lbz r0, 0x12d(r31)
    cmplwi r0, 0x0
    beq L_00000E3C
    lwz r4, 0x140(r31)
    cmplwi r4, 0x0
    beq L_00000E28
    lis r3, 0xcccd
    subi r0, r3, 0x3333
    mulhwu r0, r0, r4
    srwi r0, r0, 3
    mulli r0, r0, 0xa
    subf r0, r0, r4
    cmplwi r0, 0x8
    bgt L_00000E28
    lis r3, jumptable_18_data_51C@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_18_data_51C@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r3, 0x5bf
    bl fn_800C25B8
    li r3, 0x5c0
    bl fn_800C25B8
    li r3, 0x5c1
    bl fn_800C25B8
    b L_00000E28
    li r3, 0x5c2
    bl fn_800C25B8
    li r3, 0x5c3
    bl fn_800C25B8
    b L_00000E28
    li r3, 0x5c4
    bl fn_800C25B8
    li r3, 0x5c5
    bl fn_800C25B8
    b L_00000E28
    li r3, 0x5c6
    bl fn_800C25B8
    li r3, 0x5c7
    bl fn_800C25B8
    b L_00000E28
    li r3, 0x5c8
    bl fn_800C25B8
    li r3, 0x5c9
    bl fn_800C25B8
    li r3, 0x5ca
    bl fn_800C25B8
    li r3, 0x5cc
    bl fn_800C25B8
    L_00000E28:
    lwz r3, 0x140(r31)
    li r0, 0x0
    addi r3, r3, 0x1
    stw r3, 0x140(r31)
    stb r0, 0x12d(r31)
    L_00000E3C:
    lbz r0, 0x12e(r31)
    cmplwi r0, 0x0
    beq L_00000ED0
    lwz r4, 0x144(r31)
    cmplwi r4, 0x0
    bne L_00000E60
    li r3, 0x5a7
    bl fn_800C25B8
    b L_00000EBC
    L_00000E60:
    lis r3, 0xaaab
    subi r0, r3, 0x5555
    mulhwu r0, r0, r4
    srwi r0, r0, 1
    mulli r0, r0, 0x3
    subf r0, r0, r4
    cmpwi r0, 0x1
    beq L_00000EA8
    bge L_00000E90
    cmpwi r0, 0x0
    bge L_00000E9C
    b L_00000EBC
    L_00000E90:
    cmpwi r0, 0x3
    bge L_00000EBC
    b L_00000EB4
    L_00000E9C:
    li r3, 0x5a8
    bl fn_800C25B8
    b L_00000EBC
    L_00000EA8:
    li r3, 0xa6
    bl fn_800C25B8
    b L_00000EBC
    L_00000EB4:
    li r3, 0x5a9
    bl fn_800C25B8
    L_00000EBC:
    lwz r3, 0x144(r31)
    li r0, 0x0
    addi r3, r3, 0x1
    stw r3, 0x144(r31)
    stb r0, 0x12e(r31)
    L_00000ED0:
    lbz r0, 0x12f(r31)
    cmplwi r0, 0x0
    beq L_00000F6C
    lis r3, 0xcccd
    lwz r4, 0x148(r31)
    subi r0, r3, 0x3333
    mulhwu r0, r0, r4
    srwi r0, r0, 3
    mulli r0, r0, 0xa
    subf r0, r0, r4
    cmplwi r0, 0x8
    bgt L_00000F58
    lis r3, jumptable_18_data_4F8@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_18_data_4F8@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r3, 0x5bb
    bl fn_800C25B8
    b L_00000F58
    li r3, 0x5bc
    bl fn_800C25B8
    b L_00000F58
    li r3, 0x5bd
    bl fn_800C25B8
    b L_00000F58
    li r3, 0x5be
    bl fn_800C25B8
    b L_00000F58
    li r3, 0x598
    bl fn_800C25B8
    li r3, 0x599
    bl fn_800C25B8
    L_00000F58:
    lwz r3, 0x148(r31)
    li r0, 0x0
    addi r3, r3, 0x1
    stw r3, 0x148(r31)
    stb r0, 0x12f(r31)
    L_00000F6C:
    lwz r6, 0x14c(r31)
    cmplwi r6, 0x4
    bge L_0000109C
    lwz r4, 0x124(r31)
    lis r3, 0x4330
    lwz r0, 0x128(r31)
    lis r5, lbl_18_rodata_B8@ha
    xoris r4, r4, 0x8000
    stw r3, 0x28(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_18_rodata_B8@l(r5)
    stw r4, 0x2c(r1)
    cmpwi r6, 0x2
    lfd f0, 0x28(r1)
    stw r0, 0x24(r1)
    fsubs f1, f0, f2
    stw r3, 0x20(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f2
    fdivs f1, f1, f0
    beq L_00001040
    bge L_00000FD4
    cmpwi r6, 0x0
    beq L_00000FE0
    bge L_00001010
    b L_0000109C
    L_00000FD4:
    cmpwi r6, 0x4
    bge L_0000109C
    b L_00001070
    L_00000FE0:
    lis r3, lbl_18_rodata_98@ha
    lfs f0, lbl_18_rodata_98@l(r3)
    fcmpo cr0, f1, f0
    bge L_0000109C
    li r3, 0x59f
    bl fn_800C25B8
    li r3, 0x5a0
    bl fn_800C25B8
    lwz r3, 0x14c(r31)
    addi r0, r3, 0x1
    stw r0, 0x14c(r31)
    b L_0000109C
    L_00001010:
    lis r3, lbl_18_rodata_9C@ha
    lfs f0, lbl_18_rodata_9C@l(r3)
    fcmpo cr0, f1, f0
    bge L_0000109C
    li r3, 0x5a1
    bl fn_800C25B8
    li r3, 0x5a2
    bl fn_800C25B8
    lwz r3, 0x14c(r31)
    addi r0, r3, 0x1
    stw r0, 0x14c(r31)
    b L_0000109C
    L_00001040:
    lis r3, lbl_18_rodata_A0@ha
    lfs f0, lbl_18_rodata_A0@l(r3)
    fcmpo cr0, f1, f0
    bge L_0000109C
    li r3, 0x5a3
    bl fn_800C25B8
    li r3, 0x5a4
    bl fn_800C25B8
    lwz r3, 0x14c(r31)
    addi r0, r3, 0x1
    stw r0, 0x14c(r31)
    b L_0000109C
    L_00001070:
    lis r3, lbl_18_rodata_A4@ha
    lfs f0, lbl_18_rodata_A4@l(r3)
    fcmpo cr0, f1, f0
    bge L_0000109C
    li r3, 0x5a5
    bl fn_800C25B8
    li r3, 0x5a6
    bl fn_800C25B8
    lwz r3, 0x14c(r31)
    addi r0, r3, 0x1
    stw r0, 0x14c(r31)
    L_0000109C:
    lwz r8, 0x150(r31)
    cmplwi r8, 0x3
    bge L_00001188
    lwz r7, 0xc0(r31)
    lis r3, 0x4330
    lis r4, lbl_18_rodata_B8@ha
    stw r3, 0x28(r1)
    lha r6, 0x268(r7)
    addi r5, r4, lbl_18_rodata_B8@l
    lha r0, 0x26e(r7)
    cmpwi r8, 0x1
    xoris r4, r6, 0x8000
    stw r3, 0x20(r1)
    xoris r0, r0, 0x8000
    lfd f2, 0x0(r5)
    stw r4, 0x2c(r1)
    stw r0, 0x24(r1)
    lfd f1, 0x28(r1)
    lfd f0, 0x20(r1)
    fsubs f1, f1, f2
    fsubs f0, f0, f2
    fdivs f1, f1, f0
    beq L_0000113C
    bge L_00001108
    cmpwi r8, 0x0
    bge L_00001114
    b L_00001188
    L_00001108:
    cmpwi r8, 0x3
    bge L_00001188
    b L_00001164
    L_00001114:
    lis r3, lbl_18_rodata_A8@ha
    lfs f0, lbl_18_rodata_A8@l(r3)
    fcmpo cr0, f1, f0
    bge L_00001188
    li r3, 0x5b6
    bl fn_800C25B8
    lwz r3, 0x150(r31)
    addi r0, r3, 0x1
    stw r0, 0x150(r31)
    b L_00001188
    L_0000113C:
    lis r3, lbl_18_rodata_AC@ha
    lfs f0, lbl_18_rodata_AC@l(r3)
    fcmpo cr0, f1, f0
    bge L_00001188
    li r3, 0x5b7
    bl fn_800C25B8
    lwz r3, 0x150(r31)
    addi r0, r3, 0x1
    stw r0, 0x150(r31)
    b L_00001188
    L_00001164:
    lis r3, lbl_18_rodata_70@ha
    lfs f0, lbl_18_rodata_70@l(r3)
    fcmpo cr0, f1, f0
    bge L_00001188
    li r3, 0x5b8
    bl fn_800C25B8
    lwz r3, 0x150(r31)
    addi r0, r3, 0x1
    stw r0, 0x150(r31)
    L_00001188:
    lbz r0, 0x130(r31)
    cmplwi r0, 0x0
    bne L_000011B8
    lwz r0, 0x10c(r31)
    rlwinm. r0, r0, 0, 17, 17
    beq L_000011B8
    li r3, 0x59a
    bl fn_800C25B8
    li r3, 0x59c
    bl fn_800C25B8
    li r0, 0x1
    stb r0, 0x130(r31)
    L_000011B8:
    lbz r0, 0x130(r31)
    cmplwi r0, 0x0
    bne L_00001208
    lbz r0, 0x131(r31)
    cmplwi r0, 0x0
    bne L_00001208
    lis r3, lbl_18_rodata_B0@ha
    lfs f1, 0x118(r31)
    lfs f0, lbl_18_rodata_B0@l(r3)
    fcmpo cr0, f1, f0
    ble L_00001208
    lwz r0, 0x10c(r31)
    rlwinm. r0, r0, 0, 18, 16
    beq L_00001208
    li r3, 0x59d
    bl fn_800C25B8
    li r3, 0x59e
    bl fn_800C25B8
    li r0, 0x1
    stb r0, 0x131(r31)
    L_00001208:
    lis r4, lbl_18_rodata_74@ha
    lis r3, lbl_80385B08@ha
    lfs f2, 0x134(r31)
    addi r3, r3, lbl_80385B08@l
    lfs f1, lbl_18_rodata_74@l(r4)
    fcmpo cr0, f2, f1
    ble L_00001230
    lfs f0, 0x0(r3)
    fsubs f0, f2, f0
    stfs f0, 0x134(r31)
    L_00001230:
    lfs f2, 0x138(r31)
    fcmpo cr0, f2, f1
    ble L_00001248
    lfs f0, 0x0(r3)
    fsubs f0, f2, f0
    stfs f0, 0x138(r31)
    L_00001248:
    lfs f2, 0x13c(r31)
    fcmpo cr0, f2, f1
    ble L_00001260
    lfs f0, 0x0(r3)
    fsubs f0, f2, f0
    stfs f0, 0x13c(r31)
    L_00001260:
    lbz r0, 0x133(r31)
    cmplwi r0, 0x0
    beq L_000012F0
    cmpwi r0, 0x2
    li r3, -0x1
    beq L_000012A0
    bge L_00001288
    cmpwi r0, 0x1
    bge L_00001294
    b L_000012B4
    L_00001288:
    cmpwi r0, 0x4
    bge L_000012B4
    b L_000012AC
    L_00001294:
    li r3, 0x0
    li r30, 0x5b1
    b L_000012B4
    L_000012A0:
    li r3, 0x1
    li r30, 0x5b5
    b L_000012B4
    L_000012AC:
    li r3, 0x2
    li r30, 0x5b3
    L_000012B4:
    slwi r0, r3, 2
    lis r3, lbl_18_rodata_74@ha
    add r5, r31, r0
    lfs f0, lbl_18_rodata_74@l(r3)
    lfs f1, 0x134(r5)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_000012E8
    lis r4, lbl_18_rodata_B0@ha
    mr r3, r30
    lfs f0, lbl_18_rodata_B0@l(r4)
    stfs f0, 0x134(r5)
    bl fn_800C25B8
    L_000012E8:
    li r0, 0x0
    stb r0, 0x133(r31)
    L_000012F0:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}
