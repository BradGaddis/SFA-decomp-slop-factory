#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 fn_12_23460[];
extern u8 fn_12_23464[];
extern u8 fn_12_23468[];
extern u8 jumptable_12_data_1118[];
extern u8 lbl_12_bss_2D4[];
extern u8 lbl_12_data_D68[];
extern u8 lbl_12_rodata_CF8[];
extern u8 lbl_12_rodata_D4C[];
extern u8 lbl_12_rodata_D54[];
extern u8 lbl_12_rodata_D58[];
extern u8 lbl_12_rodata_D60[];
extern u8 lbl_12_rodata_D68[];
extern u8 lbl_12_rodata_D74[];
extern u8 lbl_12_rodata_D80[];
extern u8 lbl_12_rodata_D9C[];
extern u8 lbl_12_rodata_DA0[];
extern u8 lbl_12_rodata_DA4[];
extern u8 lbl_12_rodata_DC0[];
extern u8 lbl_12_rodata_E44[];
extern u8 lbl_12_rodata_E4C[];
extern u8 lbl_12_rodata_E6C[];
extern u8 lbl_12_rodata_E8C[];
extern u8 lbl_12_rodata_E94[];
extern u8 lbl_12_rodata_EBC[];
extern u8 lbl_12_rodata_EC0[];
extern u8 lbl_12_rodata_EC4[];
extern u8 lbl_12_rodata_EC8[];
extern u8 lbl_12_rodata_ECC[];
extern u8 lbl_80230734[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385AFC[];
extern u8 lbl_80386170[];
extern void fn_80011CCC(void);
extern void fn_800131C4(void);
extern void fn_80013454(void);
extern void fn_800134B4(void);
extern void fn_800135E8(void);
extern void fn_800139B8(void);
extern void fn_8001475C(void);
extern void fn_80014E84(void);
extern void fn_80015AFC(void);
extern void fn_8001F670(void);
extern void fn_8001FDE0(void);
extern void fn_8003CFD0(void);
extern void fn_8003D1D4(void);
extern void fn_8008A6F4(void);
extern void fn_80091020(void);
extern void fn_80091E9C(void);
extern void fn_800940CC(void);
extern void fn_80094654(void);
extern void fn_800969D0(void);
extern void fn_800D21CC(void);
extern void fn_800D245C(void);
extern void fn_800D24DC(void);
extern void fn_800D2E78(void);
extern void fn_800D2EF8(void);
extern void fn_800D32DC(void);
extern void fn_800D335C(void);
extern void fn_800E8808(void);
extern void fn_8015F1BC(void);

asm void fn_12_25C74(void) {
    nofralloc
    stwu r1, -0xf0(r1)
    mflr r0
    lis r4, lbl_802A2B60@ha
    stw r0, 0xf4(r1)
    stmw r27, 0xdc(r1)
    mr r29, r3
    addi r3, r4, lbl_802A2B60@l
    lis r4, lbl_12_data_D68@ha
    addi r31, r4, lbl_12_data_D68@l
    lhz r0, 0x14a(r3)
    lwz r28, 0x10(r29)
    rlwinm. r0, r0, 0, 23, 23
    bne L_00026898
    lwz r3, 0x194(r29)
    lwz r0, 0x190(r29)
    stw r0, 0x194(r29)
    lwz r0, 0x18c(r29)
    stw r0, 0x190(r29)
    lwz r0, 0x188(r29)
    stw r0, 0x18c(r29)
    lwz r0, 0x184(r29)
    stw r0, 0x188(r29)
    lwz r0, 0x180(r29)
    stw r0, 0x184(r29)
    lwz r0, 0x17c(r29)
    stw r0, 0x180(r29)
    lwz r0, 0x178(r29)
    stw r0, 0x17c(r29)
    lwz r0, 0x174(r29)
    stw r0, 0x178(r29)
    lwz r0, 0x16c(r29)
    stw r0, 0x174(r29)
    stw r3, 0x16c(r29)
    lwz r3, 0x16c(r29)
    cmplwi r3, 0x0
    beq L_00025D0C
    addi r0, r29, 0x16c
    stw r0, 0x2d8(r3)
    L_00025D0C:
    lwz r3, 0x174(r29)
    cmplwi r3, 0x0
    beq L_00025D20
    addi r0, r29, 0x174
    stw r0, 0x2d8(r3)
    L_00025D20:
    lwz r3, 0x178(r29)
    cmplwi r3, 0x0
    beq L_00025D34
    addi r0, r29, 0x178
    stw r0, 0x2d8(r3)
    L_00025D34:
    lwz r3, 0x17c(r29)
    cmplwi r3, 0x0
    beq L_00025D48
    addi r0, r29, 0x17c
    stw r0, 0x2d8(r3)
    L_00025D48:
    lwz r3, 0x180(r29)
    cmplwi r3, 0x0
    beq L_00025D5C
    addi r0, r29, 0x180
    stw r0, 0x2d8(r3)
    L_00025D5C:
    lwz r3, 0x184(r29)
    cmplwi r3, 0x0
    beq L_00025D70
    addi r0, r29, 0x184
    stw r0, 0x2d8(r3)
    L_00025D70:
    lwz r3, 0x188(r29)
    cmplwi r3, 0x0
    beq L_00025D84
    addi r0, r29, 0x188
    stw r0, 0x2d8(r3)
    L_00025D84:
    lwz r3, 0x18c(r29)
    cmplwi r3, 0x0
    beq L_00025D98
    addi r0, r29, 0x18c
    stw r0, 0x2d8(r3)
    L_00025D98:
    lwz r3, 0x190(r29)
    cmplwi r3, 0x0
    beq L_00025DAC
    addi r0, r29, 0x190
    stw r0, 0x2d8(r3)
    L_00025DAC:
    lwz r3, 0x194(r29)
    cmplwi r3, 0x0
    beq L_00025DC0
    addi r0, r29, 0x194
    stw r0, 0x2d8(r3)
    L_00025DC0:
    lha r3, 0x198(r29)
    cmpwi r3, 0x9
    bge L_00025DD4
    addi r0, r3, 0x1
    sth r0, 0x198(r29)
    L_00025DD4:
    lwz r3, 0x16c(r29)
    cmplwi r3, 0x0
    beq L_00025E04
    lis r4, lbl_80230734+0x174@ha
    addi r3, r3, 0x38
    addi r5, r4, lbl_80230734+0x174@l
    addi r4, r29, 0x144
    bl fn_800940CC
    lis r4, lbl_12_rodata_D54@ha
    addi r3, r29, 0x144
    lfs f1, lbl_12_rodata_D54@l(r4)
    bl fn_80094654
    L_00025E04:
    lfs f0, 0x118(r28)
    addi r3, r29, 0x114
    addi r4, r28, 0x144
    stfs f0, 0x100(r29)
    lfs f0, 0x11c(r28)
    stfs f0, 0x104(r29)
    lfs f0, 0x120(r28)
    stfs f0, 0x108(r29)
    lha r0, 0x130(r28)
    sth r0, 0x10c(r29)
    lha r0, 0x132(r28)
    sth r0, 0x10e(r29)
    lha r0, 0x134(r28)
    sth r0, 0x110(r29)
    bl fn_8001475C
    li r27, 0x0
    mr r30, r27
    L_00025E48:
    addi r3, r30, 0x38
    lwz r5, 0x170(r29)
    mr r4, r3
    lwz r0, 0x16c(r29)
    add r3, r5, r3
    addi r5, r29, 0x114
    add r4, r0, r4
    bl fn_800134B4
    addi r27, r27, 0x1
    addi r30, r30, 0x30
    cmpwi r27, 0xe
    blt L_00025E48
    li r0, 0x0
    addi r4, r1, 0xb0
    sth r0, 0xb0(r1)
    li r5, 0x0
    li r6, 0x0
    sth r0, 0xb2(r1)
    sth r0, 0xb4(r1)
    lwz r3, 0x170(r29)
    addi r3, r3, 0x278
    bl fn_800135E8
    lwz r5, 0x170(r29)
    addi r3, r1, 0xc4
    addi r4, r31, 0xb0
    addi r5, r5, 0x278
    bl fn_80013454
    lfs f0, 0xc4(r1)
    addi r3, r29, 0x40
    addi r4, r1, 0xb0
    addi r6, r1, 0xc4
    stfs f0, 0x80(r29)
    li r5, 0x0
    lfs f0, 0xc8(r1)
    stfs f0, 0x84(r29)
    lfs f0, 0xcc(r1)
    stfs f0, 0x88(r29)
    lha r0, 0xb0(r1)
    stw r0, 0x90(r29)
    lha r0, 0xb2(r1)
    stw r0, 0x94(r29)
    lha r0, 0xb4(r1)
    stw r0, 0x98(r29)
    bl fn_80014E84
    lha r0, 0x19a(r29)
    cmplwi r0, 0x9
    bgt L_00026510
    lis r3, jumptable_12_data_1118@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_12_data_1118@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r0, 0x1
    sth r0, 0x1d2(r29)
    b L_00026510
    li r0, 0x1
    sth r0, 0x1d2(r29)
    lha r0, 0x19c(r29)
    cmpwi r0, 0x0
    beq L_00025FF0
    lis r3, lbl_12_rodata_D58@ha
    lis r4, lbl_80386170@ha
    lfs f1, lbl_12_rodata_D58@l(r3)
    mr r5, r28
    addi r4, r4, lbl_80386170@l
    addi r3, r1, 0xa0
    li r6, 0x26e
    li r7, 0x0
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lis r4, lbl_80386170@ha
    addi r3, r1, 0x98
    addi r6, r4, lbl_80386170@l
    addi r4, r28, 0x40
    lwz r5, 0x0(r6)
    lwz r0, 0x4(r6)
    stw r5, 0x98(r1)
    stw r0, 0x9c(r1)
    bl fn_800D2EF8
    lis r3, lbl_80386170@ha
    lis r4, lbl_12_rodata_D54@ha
    addi r5, r3, lbl_80386170@l
    lfs f1, lbl_12_rodata_D54@l(r4)
    lwz r6, 0x0(r5)
    lis r3, lbl_12_rodata_D4C@ha
    lwz r0, 0x4(r5)
    addi r5, r3, lbl_12_rodata_D4C@l
    stw r6, 0x90(r1)
    addi r3, r1, 0x90
    lfs f2, 0x0(r5)
    li r4, 0x0
    stw r0, 0x94(r1)
    bl fn_800D32DC
    lis r3, lbl_80386170@ha
    lis r4, lbl_12_rodata_D80@ha
    addi r6, r3, lbl_80386170@l
    lfs f1, lbl_12_rodata_D80@l(r4)
    lwz r5, 0x0(r6)
    addi r3, r1, 0x88
    lwz r0, 0x4(r6)
    stw r5, 0x88(r1)
    stw r0, 0x8c(r1)
    bl fn_800D24DC
    L_00025FF0:
    lbz r0, 0x165(r29)
    extsb. r0, r0
    beq L_00026510
    li r3, 0x2
    li r0, 0x1
    sth r3, 0x19a(r29)
    sth r0, 0x19c(r29)
    b L_00026510
    li r0, 0x0
    sth r0, 0x1d2(r29)
    b L_00026510
    li r0, 0x1
    sth r0, 0x1d2(r29)
    lha r0, 0x19c(r29)
    cmpwi r0, 0x0
    beq L_000260E0
    lis r3, lbl_12_rodata_DA0@ha
    lis r4, lbl_80386170@ha
    lfs f1, lbl_12_rodata_DA0@l(r3)
    mr r5, r28
    addi r4, r4, lbl_80386170@l
    addi r3, r1, 0x80
    li r6, 0x26f
    li r7, 0x0
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lis r4, lbl_80386170@ha
    addi r3, r1, 0x78
    addi r6, r4, lbl_80386170@l
    addi r4, r28, 0x40
    lwz r5, 0x0(r6)
    lwz r0, 0x4(r6)
    stw r5, 0x78(r1)
    stw r0, 0x7c(r1)
    bl fn_800D2EF8
    lis r3, lbl_12_rodata_D4C@ha
    lis r5, lbl_80386170@ha
    addi r4, r3, lbl_12_rodata_D4C@l
    addi r3, r1, 0x70
    addi r6, r5, lbl_80386170@l
    lfs f1, 0x0(r4)
    lwz r5, 0x0(r6)
    li r4, 0x0
    lwz r0, 0x4(r6)
    fmr f2, f1
    stw r5, 0x70(r1)
    stw r0, 0x74(r1)
    bl fn_800D32DC
    lis r3, lbl_80386170@ha
    lis r4, lbl_12_rodata_EBC@ha
    addi r6, r3, lbl_80386170@l
    lfs f1, lbl_12_rodata_EBC@l(r4)
    lwz r5, 0x0(r6)
    addi r3, r1, 0x68
    lwz r0, 0x4(r6)
    stw r5, 0x68(r1)
    stw r0, 0x6c(r1)
    bl fn_800D24DC
    L_000260E0:
    lbz r0, 0x165(r29)
    extsb. r0, r0
    beq L_00026510
    li r3, 0x0
    li r0, 0x1
    sth r3, 0x19a(r29)
    sth r0, 0x19c(r29)
    b L_00026510
    li r3, 0x1
    sth r3, 0x1d2(r29)
    lha r0, 0x14a(r29)
    cmpwi r0, 0x4
    bne L_00026510
    li r0, 0x2
    sth r0, 0x19a(r29)
    sth r3, 0x19c(r29)
    b L_00026510
    li r0, 0x0
    sth r0, 0x1d2(r29)
    lha r0, 0x14a(r29)
    cmpwi r0, 0x7
    bne L_00026418
    lwz r4, 0x1a0(r29)
    cmpwi r4, 0x0
    bgt L_00026408
    lwz r5, 0x170(r29)
    addi r3, r1, 0xc4
    addi r4, r31, 0x200
    addi r5, r5, 0x248
    bl fn_80013454
    lwz r5, 0x170(r29)
    addi r3, r1, 0xb8
    addi r4, r31, 0x20c
    addi r5, r5, 0x248
    bl fn_800131C4
    lis r3, lbl_802B2900@ha
    mr r4, r29
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x400
    bl fn_8003D1D4
    mr. r30, r3
    beq L_00026330
    li r0, 0x110
    lis r3, lbl_12_rodata_EC0@ha
    sth r0, 0xe(r30)
    addi r0, r3, lbl_12_rodata_EC0@l
    lis r3, fn_12_23468@ha
    lis r8, fn_12_23464@ha
    stw r0, 0x1c(r30)
    addi r0, r3, fn_12_23468@l
    lis r3, lbl_12_rodata_D54@ha
    lis r7, fn_12_23460@ha
    stw r0, 0x20(r30)
    addi r5, r3, lbl_12_rodata_D54@l
    lis r3, lbl_12_rodata_E4C@ha
    lfs f0, 0x0(r5)
    lhz r0, 0x6(r30)
    addi r4, r3, lbl_12_rodata_E4C@l
    addi r3, r8, fn_12_23464@l
    lfs f1, 0x0(r4)
    ori r0, r0, 0x1
    addi r8, r7, fn_12_23460@l
    sth r0, 0x6(r30)
    lis r6, 0x1
    subi r7, r6, 0x4c00
    li r0, 0x0
    stw r3, 0x2c(r30)
    addi r3, r30, 0xd8
    addi r4, r1, 0x8
    addi r6, r30, 0xc0
    stw r8, 0x28(r30)
    li r5, 0x0
    stw r7, 0x108(r30)
    stfs f0, 0x10c(r30)
    lfs f0, 0xc4(r1)
    stfs f0, 0xc0(r30)
    lfs f0, 0xc8(r1)
    stfs f0, 0xc4(r30)
    lfs f0, 0xcc(r1)
    stfs f0, 0xc8(r30)
    lfs f0, 0xb8(r1)
    fmuls f0, f0, f1
    stfs f0, 0xcc(r30)
    lfs f0, 0xbc(r1)
    fmuls f0, f0, f1
    stfs f0, 0xd0(r30)
    lfs f0, 0xc0(r1)
    fmuls f0, f0, f1
    stfs f0, 0xd4(r30)
    sth r0, 0x8(r1)
    sth r0, 0xa(r1)
    sth r0, 0xc(r1)
    bl fn_800139B8
    lfs f0, 0xc0(r30)
    addi r3, r30, 0x40
    addi r4, r30, 0xd8
    stfs f0, 0x80(r30)
    lfs f0, 0xc4(r30)
    stfs f0, 0x84(r30)
    lfs f0, 0xc8(r30)
    stfs f0, 0x88(r30)
    lha r0, 0x8(r1)
    stw r0, 0x90(r30)
    lha r0, 0xa(r1)
    stw r0, 0x94(r30)
    lha r0, 0xc(r1)
    stw r0, 0x98(r30)
    bl fn_80011CCC
    lis r3, lbl_12_rodata_EC4@ha
    lis r4, lbl_80386170@ha
    lfs f1, lbl_12_rodata_EC4@l(r3)
    mr r5, r30
    addi r4, r4, lbl_80386170@l
    addi r3, r1, 0x10
    li r6, 0x272
    li r7, 0x0
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lis r4, lbl_80386170@ha
    addi r3, r1, 0x18
    addi r6, r4, lbl_80386170@l
    addi r4, r30, 0x40
    lwz r5, 0x0(r6)
    lwz r0, 0x4(r6)
    stw r5, 0x18(r1)
    stw r0, 0x1c(r1)
    bl fn_800D2EF8
    lis r3, lbl_80386170@ha
    lis r4, lbl_12_rodata_E6C@ha
    addi r6, r3, lbl_80386170@l
    lfs f1, lbl_12_rodata_E6C@l(r4)
    lwz r5, 0x0(r6)
    addi r3, r1, 0x20
    lwz r0, 0x4(r6)
    stw r5, 0x20(r1)
    stw r0, 0x24(r1)
    bl fn_800D245C
    lis r4, lbl_80386170@ha
    addi r3, r1, 0x28
    addi r5, r4, lbl_80386170@l
    lwz r4, 0x0(r5)
    lwz r0, 0x4(r5)
    stw r4, 0x28(r1)
    stw r0, 0x2c(r1)
    bl fn_800E8808
    L_00026330:
    lwz r3, 0x1d8(r29)
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_00026354
    lwz r3, 0x0(r3)
    lwz r0, 0x1dc(r29)
    cmplw r3, r0
    bne L_00026354
    li r4, 0x1
    L_00026354:
    clrlwi. r0, r4, 24
    bne L_000263CC
    lis r3, lbl_12_rodata_D9C@ha
    mr r5, r29
    addi r4, r3, lbl_12_rodata_D9C@l
    addi r3, r1, 0x60
    lfs f1, 0x0(r4)
    addi r4, r29, 0x1d8
    addi r7, r31, 0x200
    li r6, 0xf3
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lwz r4, 0x1d8(r29)
    addi r3, r1, 0x58
    lwz r0, 0x1dc(r29)
    stw r4, 0x58(r1)
    stw r0, 0x5c(r1)
    lwz r4, 0x170(r29)
    addi r4, r4, 0x248
    bl fn_800D2E78
    lwz r4, 0x1d8(r29)
    lis r3, lbl_12_rodata_EC8@ha
    lwz r0, 0x1dc(r29)
    lfs f1, lbl_12_rodata_EC8@l(r3)
    addi r3, r1, 0x50
    stw r4, 0x50(r1)
    stw r0, 0x54(r1)
    bl fn_800D245C
    L_000263CC:
    lis r3, lbl_12_rodata_ECC@ha
    lwz r6, 0x1d8(r29)
    lwz r0, 0x1dc(r29)
    addi r5, r3, lbl_12_rodata_ECC@l
    lis r4, lbl_12_rodata_D74@ha
    lfs f2, 0x0(r5)
    lfs f1, lbl_12_rodata_D74@l(r4)
    addi r3, r1, 0x48
    stw r6, 0x48(r1)
    li r4, 0x0
    stw r0, 0x4c(r1)
    bl fn_800D32DC
    li r0, 0x400
    stw r0, 0x1a0(r29)
    b L_00026418
    L_00026408:
    lis r3, lbl_80385AFC@ha
    lwz r0, lbl_80385AFC@l(r3)
    subf r0, r0, r4
    stw r0, 0x1a0(r29)
    L_00026418:
    lha r0, 0x14a(r29)
    cmpwi r0, 0x4
    bne L_00026510
    li r3, 0x2
    li r0, 0x1
    sth r3, 0x19a(r29)
    sth r0, 0x19c(r29)
    b L_00026510
    li r0, 0x0
    sth r0, 0x1d2(r29)
    b L_00026510
    li r0, 0x0
    sth r0, 0x1d2(r29)
    lbz r0, 0x165(r29)
    extsb. r0, r0
    beq L_00026510
    li r3, 0x2
    li r0, 0x1
    sth r3, 0x19a(r29)
    sth r0, 0x19c(r29)
    b L_00026510
    li r0, 0x1
    sth r0, 0x1d2(r29)
    b L_00026510
    li r0, 0x1
    li r3, 0x0
    sth r0, 0x1d2(r29)
    bl fn_80015AFC
    cmpwi r3, 0x14
    bge L_00026510
    li r3, 0x0
    bl fn_80015AFC
    mulli r0, r3, 0xe
    li r3, 0x0
    srawi r30, r0, 8
    bl fn_80015AFC
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    lis r4, lbl_12_rodata_D60@ha
    stw r3, 0xd4(r1)
    addi r5, r4, lbl_12_rodata_D60@l
    lis r3, lbl_12_rodata_D80@ha
    stw r0, 0xd0(r1)
    lis r4, lbl_12_rodata_DC0@ha
    lfd f2, 0x0(r5)
    li r5, 0x0
    lfd f0, 0xd0(r1)
    li r6, 0x234
    lfs f1, lbl_12_rodata_DC0@l(r4)
    mulli r4, r30, 0x30
    fsubs f2, f0, f2
    lfs f0, lbl_12_rodata_D80@l(r3)
    lwz r0, 0x170(r29)
    addi r3, r1, 0x40
    addi r7, r4, 0x5c
    fmadds f1, f1, f2, f0
    add r7, r0, r7
    li r4, 0x0
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    L_00026510:
    lwz r0, 0x1ac(r29)
    cmplwi r0, 0x0
    beq L_00026524
    li r0, 0x1
    sth r0, 0x1d2(r29)
    L_00026524:
    lha r0, 0x1d2(r29)
    cmpwi r0, 0x0
    bne L_00026548
    li r0, 0x4820
    sth r0, 0xc8(r29)
    lhz r0, 0x6(r29)
    ori r0, r0, 0x2
    sth r0, 0x6(r29)
    b L_0002655C
    L_00026548:
    li r0, 0x0
    sth r0, 0xc8(r29)
    lhz r0, 0x6(r29)
    rlwinm r0, r0, 0, 31, 29
    sth r0, 0x6(r29)
    L_0002655C:
    lha r0, 0xde(r29)
    cmpwi r0, 0x0
    ble L_0002658C
    lwz r5, 0x170(r29)
    addi r3, r1, 0xc4
    addi r4, r31, 0x200
    addi r5, r5, 0x248
    bl fn_80013454
    lis r4, lbl_12_rodata_E44@ha
    addi r3, r1, 0xc4
    lfs f1, lbl_12_rodata_E44@l(r4)
    bl fn_8008A6F4
    L_0002658C:
    lha r0, 0x19a(r29)
    cmpwi r0, 0x3
    bne L_00026784
    lha r4, 0x19e(r29)
    lis r3, lbl_12_rodata_D60@ha
    lis r0, 0x4330
    addi r5, r31, 0x224
    slwi r6, r4, 3
    lfd f1, lbl_12_rodata_D60@l(r3)
    lhax r4, r5, r6
    stw r0, 0xd0(r1)
    xoris r3, r4, 0x8000
    lfs f2, 0x15c(r29)
    stw r3, 0xd4(r1)
    lfd f0, 0xd0(r1)
    fsubs f0, f0, f1
    fcmpo cr0, f2, f0
    ble L_000265F8
    add r3, r5, r6
    stw r0, 0xd0(r1)
    lha r0, 0x2(r3)
    xoris r0, r0, 0x8000
    stw r0, 0xd4(r1)
    lfd f0, 0xd0(r1)
    fsubs f0, f0, f1
    fcmpo cr0, f2, f0
    blt L_0002664C
    L_000265F8:
    addi r0, r31, 0x224
    lis r3, 0x4330
    add r5, r0, r6
    lis r4, lbl_12_rodata_D60@ha
    lha r0, 0x4(r5)
    stw r3, 0xd0(r1)
    xoris r0, r0, 0x8000
    lfd f1, lbl_12_rodata_D60@l(r4)
    stw r0, 0xd4(r1)
    lfd f0, 0xd0(r1)
    fsubs f0, f0, f1
    fcmpo cr0, f2, f0
    ble L_00026784
    lha r0, 0x6(r5)
    stw r3, 0xd0(r1)
    xoris r0, r0, 0x8000
    stw r0, 0xd4(r1)
    lfd f0, 0xd0(r1)
    fsubs f0, f0, f1
    fcmpo cr0, f2, f0
    bge L_00026784
    L_0002664C:
    lis r4, lbl_12_bss_2D4@ha
    lfsu f1, lbl_12_bss_2D4@l(r4)
    lfs f0, 0x80(r29)
    lis r3, lbl_12_rodata_E8C@ha
    lfs f3, 0x4(r4)
    fsubs f1, f1, f0
    lfs f4, 0x8(r4)
    lfs f0, lbl_12_rodata_E8C@l(r3)
    stfs f1, 0xc4(r1)
    fmuls f2, f1, f1
    lfs f1, 0x84(r29)
    fsubs f1, f3, f1
    stfs f1, 0xc8(r1)
    fmuls f1, f1, f1
    lfs f3, 0x88(r29)
    fadds f1, f2, f1
    fsubs f2, f4, f3
    fcmpo cr0, f1, f0
    stfs f2, 0xcc(r1)
    bge L_00026784
    lwz r3, 0x10(r29)
    li r4, 0xa0
    bl fn_8001F670
    lfs f1, 0xc4(r1)
    lis r4, lbl_12_rodata_CF8@ha
    lfs f0, 0xcc(r1)
    addi r5, r4, lbl_12_rodata_CF8@l
    fmuls f1, f1, f1
    lwz r4, 0x0(r5)
    fmuls f0, f0, f0
    lhz r0, 0x4(r5)
    lis r3, lbl_12_rodata_D58@ha
    stw r4, 0xa8(r1)
    fadds f1, f1, f0
    lfs f0, lbl_12_rodata_D58@l(r3)
    sth r0, 0xac(r1)
    fcmpu cr0, f0, f1
    bne L_000266F0
    lis r3, lbl_12_rodata_D68@ha
    lfd f1, lbl_12_rodata_D68@l(r3)
    b L_000266F8
    L_000266F0:
    frsqrte f0, f1
    fmul f1, f1, f0
    L_000266F8:
    lfs f0, 0xc8(r1)
    frsp f2, f1
    fneg f1, f0
    bl fn_8015F1BC
    lfs f1, 0xc4(r1)
    neg r0, r3
    lfs f0, 0xcc(r1)
    fneg f1, f1
    sth r0, 0xa8(r1)
    fneg f2, f0
    bl fn_8015F1BC
    lis r4, lbl_12_rodata_E94@ha
    sth r3, 0xaa(r1)
    addi r5, r4, lbl_12_rodata_E94@l
    lis r7, lbl_80386170@ha
    lfs f1, 0x0(r5)
    lis r6, lbl_12_bss_2D4@ha
    addi r4, r7, lbl_80386170@l
    addi r3, r1, 0x38
    addi r7, r6, lbl_12_bss_2D4@l
    addi r8, r1, 0xa8
    li r5, 0x0
    li r6, 0x140
    li r9, 0x4
    li r10, 0x1
    bl fn_800D335C
    lis r4, lbl_80386170@ha
    addi r3, r1, 0x30
    addi r6, r4, lbl_80386170@l
    li r4, 0x0
    lwz r5, 0x0(r6)
    lwz r0, 0x4(r6)
    stw r5, 0x30(r1)
    stw r0, 0x34(r1)
    bl fn_800D21CC
    L_00026784:
    lha r0, 0x19a(r29)
    cmpwi r0, 0x4
    bne L_000267D8
    lha r0, 0x14a(r29)
    cmpwi r0, 0x7
    bne L_000267D8
    lha r0, 0x1d4(r29)
    cmpwi r0, 0x0
    bge L_000267EC
    lis r3, lbl_12_rodata_D54@ha
    lis r4, lbl_12_rodata_D58@ha
    addi r5, r3, lbl_12_rodata_D54@l
    lfs f2, lbl_12_rodata_D58@l(r4)
    lfs f1, 0x0(r5)
    li r3, 0x1d
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    bl fn_80091E9C
    sth r3, 0x1d4(r29)
    b L_000267EC
    L_000267D8:
    lis r4, lbl_12_rodata_DA4@ha
    lha r3, 0x1d4(r29)
    lfs f1, lbl_12_rodata_DA4@l(r4)
    bl fn_80091020
    sth r3, 0x1d4(r29)
    L_000267EC:
    li r5, 0x0
    sth r5, 0x19c(r29)
    lwz r4, 0x1a8(r29)
    cmpwi r4, 0x0
    ble L_00026820
    lis r3, lbl_80385AFC@ha
    lwz r0, lbl_80385AFC@l(r3)
    subf r0, r0, r4
    stw r0, 0x1a8(r29)
    lwz r0, 0x1a8(r29)
    cmpwi r0, 0x0
    bgt L_00026820
    stw r5, 0x1a8(r29)
    L_00026820:
    lis r3, lbl_80385AFC@ha
    lwz r5, 0x1a4(r29)
    addi r4, r3, lbl_80385AFC@l
    mr r3, r29
    lwz r0, 0x0(r4)
    add r0, r5, r0
    stw r0, 0x1a4(r29)
    bl fn_8001FDE0
    lha r0, 0x174(r28)
    cmpwi r0, 0xd
    bne L_00026898
    li r30, 0x0
    mr r28, r30
    L_00026854:
    li r3, 0x0
    bl fn_80015AFC
    cmpwi r3, 0x40
    bge L_00026878
    lwz r0, 0x170(r29)
    addi r4, r28, 0x5c
    li r3, 0x18
    add r4, r0, r4
    bl fn_800969D0
    L_00026878:
    addi r30, r30, 0x1
    addi r28, r28, 0x30
    cmpwi r30, 0xe
    blt L_00026854
    lis r3, lbl_802B2900@ha
    mr r4, r29
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    L_00026898:
    lmw r27, 0xdc(r1)
    lwz r0, 0xf4(r1)
    mtlr r0
    addi r1, r1, 0xf0
    blr
}
