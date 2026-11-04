#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 fn_5_10E0[];
extern u8 jumptable_5_data_0[];
extern u8 lbl_5_rodata_104[];
extern u8 lbl_5_rodata_120[];
extern u8 lbl_5_rodata_130[];
extern u8 lbl_5_rodata_164[];
extern u8 lbl_5_rodata_178[];
extern u8 lbl_5_rodata_188[];
extern u8 lbl_5_rodata_190[];
extern u8 lbl_5_rodata_1AC[];
extern u8 lbl_5_rodata_1D0[];
extern u8 lbl_5_rodata_1EC[];
extern u8 lbl_5_rodata_204[];
extern u8 lbl_5_rodata_214[];
extern u8 lbl_5_rodata_230[];
extern u8 lbl_5_rodata_268[];
extern u8 lbl_5_rodata_280[];
extern u8 lbl_5_rodata_294[];
extern u8 lbl_5_rodata_2AC[];
extern u8 lbl_5_rodata_2D4[];
extern u8 lbl_5_rodata_2E4[];
extern u8 lbl_5_rodata_2FC[];
extern u8 lbl_5_rodata_32C[];
extern u8 lbl_5_rodata_344[];
extern u8 lbl_5_rodata_70[];
extern u8 lbl_5_rodata_84[];
extern u8 lbl_5_rodata_98[];
extern u8 lbl_5_rodata_AC[];
extern u8 lbl_5_rodata_C0[];
extern u8 lbl_5_rodata_CC[];
extern u8 lbl_5_rodata_D4[];
extern u8 lbl_5_rodata_E0[];
extern u8 lbl_5_rodata_EC[];
extern u8 lbl_5_rodata_F4[];
extern u8 lbl_8029A8B0[];
extern u8 lbl_802B2900[];
extern void fn_5_1130(void);
extern void fn_8003CFD0(void);
extern void fn_80127DF4(void);
extern void fn_80127E34(void);
extern void fn_80128378(void);
extern void fn_801292EC(void);
extern void fn_80129BE4(void);
extern void fn_8012A2DC(void);
extern void fn_8012BAC4(void);
extern void fn_8015F49C(void);
extern void fn_8015F4C0(void);
extern void fn_8015F4EC(void);
extern void memset(void);

asm void fn_5_230(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    li r4, 0xff
    li r5, 0xff
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r30, r3
    li r3, 0xff
    bl fn_8015F4C0
    li r3, 0xa
    li r4, 0x4
    bl fn_8015F49C
    lis r3, lbl_5_rodata_70@ha
    addi r3, r3, lbl_5_rodata_70@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    li r3, 0xa
    li r4, 0x5
    bl fn_8015F49C
    li r3, 0xa
    li r4, 0x6
    bl fn_8015F49C
    lis r3, lbl_5_rodata_84@ha
    lwz r4, 0x98(r30)
    addi r3, r3, lbl_5_rodata_84@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    li r3, 0xa
    li r4, 0x7
    bl fn_8015F49C
    lwz r5, 0x98(r30)
    li r3, 0xa
    li r4, 0x8
    addi r0, r5, 0x1
    stw r0, 0x98(r30)
    bl fn_8015F49C
    li r3, 0x0
    bl fn_80127DF4
    bl fn_5_1130
    li r3, 0xa
    li r4, 0x9
    li r31, 0xa
    bl fn_8015F49C
    lwz r4, 0x34(r30)
    cmplwi r4, 0x2b
    bgt L_000010C4
    lis r3, jumptable_5_data_0@ha
    slwi r0, r4, 2
    addi r3, r3, jumptable_5_data_0@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    addi r0, r4, 0x1
    stw r0, 0x34(r30)
    b L_000010CC
    li r3, 0xa
    li r4, 0xa
    li r31, 0xb
    bl fn_8015F49C
    lis r3, lbl_5_rodata_98@ha
    addi r3, r3, lbl_5_rodata_98@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    li r29, 0x0
    L_00000330:
    lwz r0, 0x40(r30)
    cmpw r29, r0
    bne L_00000350
    li r3, 0xff
    li r4, 0x0
    li r5, 0x0
    bl fn_8015F4C0
    b L_00000360
    L_00000350:
    li r3, 0xff
    li r4, 0xff
    li r5, 0xff
    bl fn_8015F4C0
    L_00000360:
    mr r4, r31
    li r3, 0xa
    addi r31, r31, 0x1
    bl fn_8015F49C
    cmpwi r29, 0x3
    beq L_000003E0
    bge L_00000394
    cmpwi r29, 0x1
    beq L_000003B8
    bge L_000003CC
    cmpwi r29, 0x0
    bge L_000003A4
    b L_00000418
    L_00000394:
    cmpwi r29, 0x5
    beq L_00000408
    bge L_00000418
    b L_000003F4
    L_000003A4:
    lis r3, lbl_5_rodata_AC@ha
    addi r3, r3, lbl_5_rodata_AC@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    b L_00000418
    L_000003B8:
    lis r3, lbl_5_rodata_C0@ha
    addi r3, r3, lbl_5_rodata_C0@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    b L_00000418
    L_000003CC:
    lis r3, lbl_5_rodata_CC@ha
    addi r3, r3, lbl_5_rodata_CC@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    b L_00000418
    L_000003E0:
    lis r3, lbl_5_rodata_D4@ha
    addi r3, r3, lbl_5_rodata_D4@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    b L_00000418
    L_000003F4:
    lis r3, lbl_5_rodata_E0@ha
    addi r3, r3, lbl_5_rodata_E0@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    b L_00000418
    L_00000408:
    lis r3, lbl_5_rodata_EC@ha
    addi r3, r3, lbl_5_rodata_EC@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    L_00000418:
    addi r29, r29, 0x1
    cmpwi r29, 0x6
    blt L_00000330
    li r3, 0xff
    li r4, 0xff
    li r5, 0xff
    bl fn_8015F4C0
    lis r3, lbl_8029A8B0@ha
    addi r4, r3, lbl_8029A8B0@l
    lwz r0, 0x10(r4)
    rlwinm. r0, r0, 0, 28, 28
    beq L_00000454
    lwz r3, 0x40(r30)
    subi r0, r3, 0x1
    stw r0, 0x40(r30)
    L_00000454:
    lwz r0, 0x40(r30)
    cmpwi r0, 0x0
    bge L_00000468
    li r0, 0x5
    stw r0, 0x40(r30)
    L_00000468:
    lwz r0, 0x10(r4)
    rlwinm. r0, r0, 0, 29, 29
    beq L_00000480
    lwz r3, 0x40(r30)
    addi r0, r3, 0x1
    stw r0, 0x40(r30)
    L_00000480:
    lwz r0, 0x40(r30)
    cmpwi r0, 0x5
    ble L_00000494
    li r0, 0x0
    stw r0, 0x40(r30)
    L_00000494:
    lwz r0, 0x10(r4)
    rlwinm. r0, r0, 0, 23, 23
    beq L_000010CC
    lwz r0, 0x40(r30)
    cmpwi r0, 0x3
    beq L_000004FC
    bge L_000004C8
    cmpwi r0, 0x1
    beq L_000004E4
    bge L_000004F0
    cmpwi r0, 0x0
    bge L_000004D8
    b L_000010CC
    L_000004C8:
    cmpwi r0, 0x5
    beq L_00000514
    bge L_000010CC
    b L_00000508
    L_000004D8:
    li r0, 0x2
    stw r0, 0x34(r30)
    b L_000010CC
    L_000004E4:
    li r0, 0xb
    stw r0, 0x34(r30)
    b L_000010CC
    L_000004F0:
    li r0, 0x15
    stw r0, 0x34(r30)
    b L_000010CC
    L_000004FC:
    li r0, 0x1f
    stw r0, 0x34(r30)
    b L_000010CC
    L_00000508:
    li r0, 0x29
    stw r0, 0x34(r30)
    b L_000010CC
    L_00000514:
    lis r3, lbl_802B2900@ha
    mr r4, r30
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    b L_000010CC
    lwz r3, 0x38(r30)
    li r4, 0x0
    lwz r5, 0x3c(r30)
    bl memset
    lis r4, lbl_5_rodata_F4@ha
    lis r3, fn_5_10E0@ha
    addi r7, r3, fn_5_10E0@l
    lwz r5, 0x38(r30)
    lwz r6, 0x3c(r30)
    addi r4, r4, lbl_5_rodata_F4@l
    mr r3, r30
    bl fn_8012BAC4
    stw r3, 0x78(r30)
    lwz r3, 0x34(r30)
    addi r0, r3, 0x1
    stw r0, 0x34(r30)
    b L_000010CC
    lwz r0, 0x78(r30)
    cmplwi r0, 0x0
    beq L_000005A0
    li r3, 0xa
    li r4, 0xb
    li r31, 0xc
    bl fn_8015F49C
    lwz r4, 0x78(r30)
    lis r3, lbl_5_rodata_104@ha
    addi r3, r3, lbl_5_rodata_104@l
    lwz r4, 0x34(r4)
    crxor 6, 6, 6
    bl fn_8015F4EC
    L_000005A0:
    lwz r0, 0x84(r30)
    cmpwi r0, 0xf
    bne L_000005FC
    mr r4, r31
    li r3, 0xa
    addi r31, r31, 0x1
    bl fn_8015F49C
    lis r3, lbl_5_rodata_120@ha
    addi r3, r3, lbl_5_rodata_120@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    mr r4, r31
    li r3, 0xa
    addi r31, r31, 0x1
    bl fn_8015F49C
    lis r3, lbl_5_rodata_130@ha
    addi r3, r3, lbl_5_rodata_130@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    mr r4, r31
    li r3, 0xa
    addi r31, r31, 0x1
    bl fn_8015F49C
    L_000005FC:
    lwz r0, 0x78(r30)
    cmplwi r0, 0x0
    bne L_000010CC
    mr r4, r31
    li r3, 0xa
    addi r31, r31, 0x1
    bl fn_8015F49C
    lwz r3, 0x84(r30)
    bl fn_5_1130
    lwz r0, 0x84(r30)
    cmpwi r0, 0x11
    bne L_00000650
    mr r4, r31
    li r3, 0xa
    addi r31, r31, 0x1
    bl fn_8015F49C
    lis r3, lbl_5_rodata_164@ha
    addi r3, r3, lbl_5_rodata_164@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    b L_000006E4
    L_00000650:
    cmpwi r0, 0x0
    bne L_000006E4
    lis r3, lbl_5_rodata_178@ha
    addi r3, r3, lbl_5_rodata_178@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    lwz r27, 0x38(r30)
    mr r4, r31
    li r3, 0xa
    addi r31, r31, 0x1
    bl fn_8015F49C
    lis r3, lbl_5_rodata_188@ha
    li r28, 0x0
    addi r29, r3, lbl_5_rodata_188@l
    b L_000006D8
    L_0000068C:
    lbz r4, 0x0(r27)
    mr r3, r29
    crxor 6, 6, 6
    bl fn_8015F4EC
    slwi r0, r28, 28
    srwi r3, r28, 31
    subf r0, r3, r0
    rotlwi r0, r0, 4
    add r0, r0, r3
    cmpwi r0, 0xf
    bne L_000006C8
    mr r4, r31
    li r3, 0xa
    addi r31, r31, 0x1
    bl fn_8015F49C
    L_000006C8:
    cmpwi r28, 0xff
    addi r27, r27, 0x1
    bge L_000006E4
    addi r28, r28, 0x1
    L_000006D8:
    lwz r0, 0x3c(r30)
    cmpw r28, r0
    blt L_0000068C
    L_000006E4:
    lwz r0, 0x84(r30)
    cmpwi r0, 0x7
    bne L_00000744
    addi r31, r31, 0x1
    li r3, 0xa
    mr r4, r31
    bl fn_8015F49C
    lis r3, lbl_5_rodata_190@ha
    addi r3, r3, lbl_5_rodata_190@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    lis r3, lbl_8029A8B0@ha
    addi r3, r3, lbl_8029A8B0@l
    lwz r3, 0x10(r3)
    rlwinm. r0, r3, 0, 23, 23
    beq L_00000730
    li r0, 0xb
    stw r0, 0x34(r30)
    b L_000010CC
    L_00000730:
    rlwinm. r0, r3, 0, 22, 22
    beq L_000010CC
    li r0, 0x0
    stw r0, 0x34(r30)
    b L_000010CC
    L_00000744:
    cmpwi r0, 0x5
    bne L_000007C0
    addi r31, r31, 0x1
    li r3, 0xa
    mr r4, r31
    addi r31, r31, 0x1
    bl fn_8015F49C
    lis r3, lbl_5_rodata_1AC@ha
    addi r3, r3, lbl_5_rodata_1AC@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    mr r4, r31
    li r3, 0xa
    bl fn_8015F49C
    lis r3, lbl_5_rodata_190@ha
    addi r3, r3, lbl_5_rodata_190@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    lis r3, lbl_8029A8B0@ha
    addi r3, r3, lbl_8029A8B0@l
    lwz r3, 0x10(r3)
    rlwinm. r0, r3, 0, 23, 23
    beq L_000007AC
    li r0, 0x29
    stw r0, 0x34(r30)
    b L_000010CC
    L_000007AC:
    rlwinm. r0, r3, 0, 22, 22
    beq L_000010CC
    li r0, 0x0
    stw r0, 0x34(r30)
    b L_000010CC
    L_000007C0:
    cmpwi r0, 0x12
    bne L_0000085C
    addi r31, r31, 0x1
    li r3, 0xa
    mr r4, r31
    addi r31, r31, 0x1
    bl fn_8015F49C
    lis r3, lbl_5_rodata_1D0@ha
    addi r3, r3, lbl_5_rodata_1D0@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    mr r4, r31
    li r3, 0xa
    addi r31, r31, 0x1
    bl fn_8015F49C
    lis r3, lbl_5_rodata_1EC@ha
    addi r3, r3, lbl_5_rodata_1EC@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    mr r4, r31
    li r3, 0xa
    bl fn_8015F49C
    lis r3, lbl_5_rodata_190@ha
    addi r3, r3, lbl_5_rodata_190@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    lis r3, lbl_8029A8B0@ha
    addi r3, r3, lbl_8029A8B0@l
    lwz r3, 0x10(r3)
    rlwinm. r0, r3, 0, 23, 23
    beq L_00000848
    li r0, 0x20
    stw r0, 0x34(r30)
    b L_000010CC
    L_00000848:
    rlwinm. r0, r3, 0, 22, 22
    beq L_000010CC
    li r0, 0x0
    stw r0, 0x34(r30)
    b L_000010CC
    L_0000085C:
    lis r3, lbl_8029A8B0@ha
    addi r3, r3, lbl_8029A8B0@l
    lwz r0, 0x10(r3)
    rlwinm. r0, r0, 0, 23, 23
    beq L_000010CC
    li r0, 0x0
    stw r0, 0x34(r30)
    b L_000010CC
    lwz r4, 0x38(r30)
    li r3, 0x0
    b L_00000894
    L_00000888:
    stb r3, 0x0(r4)
    addi r4, r4, 0x1
    addi r3, r3, 0x1
    L_00000894:
    lwz r6, 0x3c(r30)
    cmpw r3, r6
    blt L_00000888
    lis r4, lbl_5_rodata_F4@ha
    lis r3, fn_5_10E0@ha
    addi r7, r3, fn_5_10E0@l
    lwz r5, 0x38(r30)
    addi r4, r4, lbl_5_rodata_F4@l
    mr r3, r30
    bl fn_8012A2DC
    stw r3, 0x78(r30)
    lwz r3, 0x34(r30)
    addi r0, r3, 0x1
    stw r0, 0x34(r30)
    b L_000010CC
    lwz r0, 0x78(r30)
    cmplwi r0, 0x0
    beq L_00000904
    li r3, 0xa
    li r4, 0xb
    li r31, 0xc
    bl fn_8015F49C
    lwz r4, 0x78(r30)
    lis r3, lbl_5_rodata_104@ha
    addi r3, r3, lbl_5_rodata_104@l
    lwz r4, 0x34(r4)
    crxor 6, 6, 6
    bl fn_8015F4EC
    L_00000904:
    lwz r0, 0x84(r30)
    cmpwi r0, 0x9
    bne L_00000948
    mr r4, r31
    li r3, 0xa
    addi r31, r31, 0x1
    bl fn_8015F49C
    lwz r3, 0x84(r30)
    bl fn_5_1130
    mr r4, r31
    li r3, 0xa
    addi r31, r31, 0x1
    bl fn_8015F49C
    lis r3, lbl_5_rodata_130@ha
    addi r3, r3, lbl_5_rodata_130@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    L_00000948:
    lwz r0, 0x78(r30)
    cmplwi r0, 0x0
    bne L_000010CC
    mr r4, r31
    li r3, 0xa
    bl fn_8015F49C
    lwz r3, 0x84(r30)
    bl fn_5_1130
    lwz r0, 0x84(r30)
    cmpwi r0, 0x0
    bne L_00000984
    lis r3, lbl_5_rodata_204@ha
    addi r3, r3, lbl_5_rodata_204@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    L_00000984:
    lis r3, lbl_8029A8B0@ha
    addi r3, r3, lbl_8029A8B0@l
    lwz r0, 0x10(r3)
    rlwinm. r0, r0, 0, 23, 23
    beq L_000010CC
    li r0, 0x0
    stw r0, 0x34(r30)
    b L_000010CC
    lis r4, lbl_5_rodata_F4@ha
    lis r3, fn_5_10E0@ha
    addi r7, r3, fn_5_10E0@l
    lwz r5, 0x38(r30)
    lwz r6, 0x3c(r30)
    addi r4, r4, lbl_5_rodata_F4@l
    mr r3, r30
    bl fn_801292EC
    stw r3, 0x78(r30)
    lwz r3, 0x34(r30)
    addi r0, r3, 0x1
    stw r0, 0x34(r30)
    b L_000010CC
    lwz r0, 0x78(r30)
    cmplwi r0, 0x0
    beq L_00000A44
    li r3, 0xa
    li r4, 0xa
    bl fn_8015F49C
    lis r3, lbl_5_rodata_214@ha
    addi r3, r3, lbl_5_rodata_214@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    li r3, 0xa
    li r4, 0xb
    bl fn_8015F49C
    lis r3, lbl_5_rodata_130@ha
    addi r3, r3, lbl_5_rodata_130@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    li r3, 0xa
    li r4, 0xd
    li r31, 0xe
    bl fn_8015F49C
    lwz r4, 0x78(r30)
    lis r3, lbl_5_rodata_104@ha
    addi r3, r3, lbl_5_rodata_104@l
    lwz r4, 0x34(r4)
    crxor 6, 6, 6
    bl fn_8015F4EC
    L_00000A44:
    lwz r0, 0x84(r30)
    cmpwi r0, 0x5
    bne L_00000AD8
    mr r4, r31
    li r3, 0xa
    bl fn_8015F49C
    lwz r3, 0x84(r30)
    bl fn_5_1130
    addi r31, r31, 0x2
    li r3, 0xa
    mr r4, r31
    addi r31, r31, 0x1
    bl fn_8015F49C
    lis r3, lbl_5_rodata_1AC@ha
    addi r3, r3, lbl_5_rodata_1AC@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    mr r4, r31
    li r3, 0xa
    bl fn_8015F49C
    lis r3, lbl_5_rodata_190@ha
    addi r3, r3, lbl_5_rodata_190@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    lis r3, lbl_8029A8B0@ha
    addi r3, r3, lbl_8029A8B0@l
    lwz r3, 0x10(r3)
    rlwinm. r0, r3, 0, 23, 23
    beq L_00000AC4
    li r0, 0x29
    stw r0, 0x34(r30)
    b L_000010CC
    L_00000AC4:
    rlwinm. r0, r3, 0, 22, 22
    beq L_000010CC
    li r0, 0x0
    stw r0, 0x34(r30)
    b L_000010CC
    L_00000AD8:
    lwz r0, 0x78(r30)
    cmplwi r0, 0x0
    bne L_000010CC
    mr r4, r31
    li r3, 0xa
    bl fn_8015F49C
    lwz r3, 0x84(r30)
    bl fn_5_1130
    lwz r0, 0x84(r30)
    cmpwi r0, 0x0
    bne L_00000B0C
    li r0, 0x17
    stw r0, 0x34(r30)
    L_00000B0C:
    lwz r0, 0x84(r30)
    cmpwi r0, 0x6
    bne L_00000B24
    li r0, 0x1a
    stw r0, 0x34(r30)
    b L_000010CC
    L_00000B24:
    lis r3, lbl_8029A8B0@ha
    addi r3, r3, lbl_8029A8B0@l
    lwz r0, 0x10(r3)
    rlwinm. r0, r0, 0, 23, 23
    beq L_000010CC
    li r0, 0x0
    stw r0, 0x34(r30)
    b L_000010CC
    li r3, 0xa
    li r4, 0xa
    bl fn_8015F49C
    lis r3, lbl_5_rodata_230@ha
    addi r3, r3, lbl_5_rodata_230@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    li r3, 0xa
    li r4, 0xb
    bl fn_8015F49C
    lis r3, lbl_5_rodata_268@ha
    addi r3, r3, lbl_5_rodata_268@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    li r3, 0xa
    li r4, 0xc
    bl fn_8015F49C
    lis r3, lbl_5_rodata_280@ha
    addi r3, r3, lbl_5_rodata_280@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    li r3, 0xa
    li r4, 0xd
    bl fn_8015F49C
    lis r3, lbl_5_rodata_190@ha
    addi r3, r3, lbl_5_rodata_190@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    lis r3, lbl_8029A8B0@ha
    addi r3, r3, lbl_8029A8B0@l
    lwz r3, 0x10(r3)
    rlwinm. r0, r3, 0, 23, 23
    beq L_00000BD4
    li r0, 0x18
    stw r0, 0x34(r30)
    b L_000010CC
    L_00000BD4:
    rlwinm. r0, r3, 0, 22, 22
    beq L_000010CC
    li r0, 0x0
    stw r0, 0x34(r30)
    b L_000010CC
    lwz r3, 0x9c(r30)
    addi r0, r3, 0x1
    stw r0, 0x9c(r30)
    lwz r4, 0x38(r30)
    lwz r3, 0x9c(r30)
    b L_00000C0C
    L_00000C00:
    stb r3, 0x0(r4)
    addi r4, r4, 0x1
    addi r3, r3, 0x1
    L_00000C0C:
    lwz r6, 0x3c(r30)
    cmpw r3, r6
    blt L_00000C00
    lis r4, lbl_5_rodata_F4@ha
    lis r3, fn_5_10E0@ha
    addi r7, r3, fn_5_10E0@l
    lwz r5, 0x38(r30)
    addi r4, r4, lbl_5_rodata_F4@l
    mr r3, r30
    bl fn_80128378
    stw r3, 0x78(r30)
    lwz r3, 0x34(r30)
    addi r0, r3, 0x1
    stw r0, 0x34(r30)
    b L_000010CC
    lwz r0, 0x78(r30)
    cmplwi r0, 0x0
    beq L_00000C7C
    li r3, 0xa
    li r4, 0xb
    li r31, 0xc
    bl fn_8015F49C
    lwz r4, 0x78(r30)
    lis r3, lbl_5_rodata_104@ha
    addi r3, r3, lbl_5_rodata_104@l
    lwz r4, 0x34(r4)
    crxor 6, 6, 6
    bl fn_8015F4EC
    L_00000C7C:
    lwz r0, 0x84(r30)
    cmpwi r0, 0x9
    bne L_00000CC0
    mr r4, r31
    li r3, 0xa
    addi r31, r31, 0x1
    bl fn_8015F49C
    lwz r3, 0x84(r30)
    bl fn_5_1130
    mr r4, r31
    li r3, 0xa
    bl fn_8015F49C
    lis r3, lbl_5_rodata_130@ha
    addi r3, r3, lbl_5_rodata_130@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    b L_000010CC
    L_00000CC0:
    lwz r0, 0x78(r30)
    cmplwi r0, 0x0
    bne L_000010CC
    mr r4, r31
    li r3, 0xa
    bl fn_8015F49C
    lwz r3, 0x84(r30)
    bl fn_5_1130
    lwz r0, 0x84(r30)
    cmpwi r0, 0x0
    bne L_00000CFC
    lis r3, lbl_5_rodata_204@ha
    addi r3, r3, lbl_5_rodata_204@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    L_00000CFC:
    lis r3, lbl_8029A8B0@ha
    addi r3, r3, lbl_8029A8B0@l
    lwz r0, 0x10(r3)
    rlwinm. r0, r0, 0, 23, 23
    beq L_000010CC
    li r0, 0x0
    stw r0, 0x34(r30)
    b L_000010CC
    li r3, 0xa
    li r4, 0xa
    bl fn_8015F49C
    lwz r3, 0x84(r30)
    bl fn_5_1130
    li r3, 0xa
    li r4, 0xb
    bl fn_8015F49C
    lis r3, lbl_5_rodata_294@ha
    addi r3, r3, lbl_5_rodata_294@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    li r3, 0xa
    li r4, 0xc
    bl fn_8015F49C
    lis r3, lbl_5_rodata_190@ha
    addi r3, r3, lbl_5_rodata_190@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    lis r3, lbl_8029A8B0@ha
    addi r3, r3, lbl_8029A8B0@l
    lwz r3, 0x10(r3)
    rlwinm. r0, r3, 0, 23, 23
    beq L_00000D88
    li r0, 0x0
    stw r0, 0x34(r30)
    b L_000010CC
    L_00000D88:
    rlwinm. r0, r3, 0, 22, 22
    beq L_000010CC
    li r0, 0x15
    stw r0, 0x34(r30)
    b L_000010CC
    li r3, 0xa
    li r4, 0xa
    bl fn_8015F49C
    lis r3, lbl_5_rodata_2AC@ha
    addi r3, r3, lbl_5_rodata_2AC@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    li r3, 0xa
    li r4, 0xb
    bl fn_8015F49C
    lis r3, lbl_5_rodata_2D4@ha
    addi r3, r3, lbl_5_rodata_2D4@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    li r3, 0xa
    li r4, 0xc
    bl fn_8015F49C
    lis r3, lbl_5_rodata_280@ha
    addi r3, r3, lbl_5_rodata_280@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    li r3, 0xa
    li r4, 0xd
    bl fn_8015F49C
    lis r3, lbl_5_rodata_190@ha
    addi r3, r3, lbl_5_rodata_190@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    lis r3, lbl_8029A8B0@ha
    addi r3, r3, lbl_8029A8B0@l
    lwz r3, 0x10(r3)
    rlwinm. r0, r3, 0, 23, 23
    beq L_00000E2C
    li r0, 0x20
    stw r0, 0x34(r30)
    b L_000010CC
    L_00000E2C:
    rlwinm. r0, r3, 0, 22, 22
    beq L_000010CC
    li r0, 0x0
    stw r0, 0x34(r30)
    b L_000010CC
    lis r3, lbl_5_rodata_F4@ha
    lis r5, fn_5_10E0@ha
    addi r4, r3, lbl_5_rodata_F4@l
    mr r3, r30
    addi r5, r5, fn_5_10E0@l
    bl fn_80127E34
    stw r3, 0x78(r30)
    lwz r3, 0x34(r30)
    addi r0, r3, 0x1
    stw r0, 0x34(r30)
    b L_000010CC
    lwz r0, 0x78(r30)
    cmplwi r0, 0x0
    beq L_00000EA0
    li r3, 0xa
    li r4, 0xa
    li r31, 0xb
    bl fn_8015F49C
    lwz r4, 0x78(r30)
    lis r3, lbl_5_rodata_104@ha
    addi r3, r3, lbl_5_rodata_104@l
    lwz r4, 0x34(r4)
    crxor 6, 6, 6
    bl fn_8015F4EC
    L_00000EA0:
    lwz r0, 0x84(r30)
    cmpwi r0, 0x13
    bne L_00000EE4
    mr r4, r31
    li r3, 0xa
    addi r31, r31, 0x1
    bl fn_8015F49C
    lwz r3, 0x84(r30)
    bl fn_5_1130
    mr r4, r31
    li r3, 0xa
    addi r31, r31, 0x1
    bl fn_8015F49C
    lis r3, lbl_5_rodata_130@ha
    addi r3, r3, lbl_5_rodata_130@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    L_00000EE4:
    lwz r0, 0x78(r30)
    cmplwi r0, 0x0
    bne L_000010CC
    mr r4, r31
    li r3, 0xa
    bl fn_8015F49C
    lwz r3, 0x84(r30)
    bl fn_5_1130
    lis r3, lbl_5_rodata_2E4@ha
    addi r3, r3, lbl_5_rodata_2E4@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    lis r3, lbl_8029A8B0@ha
    addi r3, r3, lbl_8029A8B0@l
    lwz r0, 0x10(r3)
    rlwinm. r0, r0, 0, 23, 23
    beq L_000010CC
    li r0, 0x0
    stw r0, 0x34(r30)
    b L_000010CC
    li r3, 0xa
    li r4, 0xa
    bl fn_8015F49C
    lis r3, lbl_5_rodata_2FC@ha
    addi r3, r3, lbl_5_rodata_2FC@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    li r3, 0xa
    li r4, 0xb
    bl fn_8015F49C
    lis r3, lbl_5_rodata_32C@ha
    addi r3, r3, lbl_5_rodata_32C@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    li r3, 0xa
    li r4, 0xc
    bl fn_8015F49C
    lis r3, lbl_5_rodata_280@ha
    addi r3, r3, lbl_5_rodata_280@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    li r3, 0xa
    li r4, 0xd
    bl fn_8015F49C
    lis r3, lbl_5_rodata_190@ha
    addi r3, r3, lbl_5_rodata_190@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    lis r3, lbl_8029A8B0@ha
    addi r3, r3, lbl_8029A8B0@l
    lwz r3, 0x10(r3)
    rlwinm. r0, r3, 0, 23, 23
    beq L_00000FC4
    li r0, 0x2a
    stw r0, 0x34(r30)
    b L_000010CC
    L_00000FC4:
    rlwinm. r0, r3, 0, 22, 22
    beq L_000010CC
    li r0, 0x0
    stw r0, 0x34(r30)
    b L_000010CC
    lis r4, fn_5_10E0@ha
    mr r3, r30
    addi r4, r4, fn_5_10E0@l
    bl fn_80129BE4
    stw r3, 0x78(r30)
    lwz r3, 0x34(r30)
    addi r0, r3, 0x1
    stw r0, 0x34(r30)
    b L_000010CC
    lwz r0, 0x78(r30)
    cmplwi r0, 0x0
    beq L_00001030
    li r3, 0xa
    li r4, 0xb
    li r31, 0xc
    bl fn_8015F49C
    lwz r4, 0x78(r30)
    lis r3, lbl_5_rodata_104@ha
    addi r3, r3, lbl_5_rodata_104@l
    lwz r4, 0x34(r4)
    crxor 6, 6, 6
    bl fn_8015F4EC
    L_00001030:
    lwz r0, 0x84(r30)
    cmpwi r0, 0xc
    bne L_00001074
    mr r4, r31
    li r3, 0xa
    addi r31, r31, 0x1
    bl fn_8015F49C
    lwz r3, 0x84(r30)
    bl fn_5_1130
    mr r4, r31
    li r3, 0xa
    addi r31, r31, 0x1
    bl fn_8015F49C
    lis r3, lbl_5_rodata_130@ha
    addi r3, r3, lbl_5_rodata_130@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    L_00001074:
    lwz r0, 0x78(r30)
    cmplwi r0, 0x0
    bne L_000010CC
    mr r4, r31
    li r3, 0xa
    bl fn_8015F49C
    lwz r3, 0x84(r30)
    bl fn_5_1130
    lis r3, lbl_5_rodata_344@ha
    addi r3, r3, lbl_5_rodata_344@l
    crxor 6, 6, 6
    bl fn_8015F4EC
    lis r3, lbl_8029A8B0@ha
    addi r3, r3, lbl_8029A8B0@l
    lwz r0, 0x10(r3)
    rlwinm. r0, r0, 0, 23, 23
    beq L_000010CC
    li r0, 0x0
    stw r0, 0x34(r30)
    b L_000010CC
    L_000010C4:
    li r0, 0x0
    stw r0, 0x34(r30)
    L_000010CC:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
