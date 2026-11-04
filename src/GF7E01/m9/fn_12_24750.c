#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 fn_12_20BCC[];
extern u8 fn_12_20BD0[];
extern u8 fn_12_20C00[];
extern u8 lbl_12_data_D68[];
extern u8 lbl_12_rodata_D00[];
extern u8 lbl_12_rodata_D4C[];
extern u8 lbl_12_rodata_D54[];
extern u8 lbl_12_rodata_D58[];
extern u8 lbl_12_rodata_D60[];
extern u8 lbl_12_rodata_D80[];
extern u8 lbl_12_rodata_D98[];
extern u8 lbl_12_rodata_D9C[];
extern u8 lbl_12_rodata_DCC[];
extern u8 lbl_12_rodata_DD4[];
extern u8 lbl_12_rodata_E20[];
extern u8 lbl_12_rodata_E5C[];
extern u8 lbl_12_rodata_E74[];
extern u8 lbl_12_rodata_EAC[];
extern u8 lbl_12_rodata_EB4[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385AFC[];
extern u8 lbl_80385B00[];
extern void fn_80013454(void);
extern void fn_800134B4(void);
extern void fn_800135E8(void);
extern void fn_800139B8(void);
extern void fn_8001475C(void);
extern void fn_80014E84(void);
extern void fn_80015AFC(void);
extern void fn_8001FDE0(void);
extern void fn_8003CFD0(void);
extern void fn_8003D1D4(void);
extern void fn_80067B58(void);
extern void fn_8008A6F4(void);
extern void fn_8009145C(void);
extern void fn_80099F6C(void);
extern void fn_800D335C(void);
extern void fn_8015EFD0(void);
extern void fn_8015F068(void);

asm void fn_12_24750(void) {
    nofralloc
    stwu r1, -0x160(r1)
    mflr r0
    stw r0, 0x164(r1)
    stfd f31, 0x150(r1)
    psq_st f31, 0x158(r1), 0, 0
    stfd f30, 0x140(r1)
    psq_st f30, 0x148(r1), 0, 0
    stfd f29, 0x130(r1)
    psq_st f29, 0x138(r1), 0, 0
    stmw r22, 0x108(r1)
    lis r4, lbl_802A2B60@ha
    mr r31, r3
    addi r3, r4, lbl_802A2B60@l
    lwz r30, 0x10(r31)
    lhz r0, 0x14a(r3)
    lis r4, lbl_12_data_D68@ha
    addi r27, r4, lbl_12_data_D68@l
    rlwinm. r0, r0, 0, 23, 23
    bne L_000255C0
    lis r4, lbl_12_rodata_D60@ha
    lis r3, lbl_12_rodata_EB4@ha
    lis r5, lbl_80385B00@ha
    lfd f30, lbl_12_rodata_D60@l(r4)
    lfs f31, lbl_12_rodata_EB4@l(r3)
    mr r26, r31
    addi r24, r27, 0x290
    addi r29, r5, lbl_80385B00@l
    li r22, 0x0
    li r25, 0x0
    lis r28, 0x4330
    L_000247C8:
    lha r0, 0x198(r26)
    cmpwi r22, 0x0
    sth r0, 0x28(r1)
    lha r0, 0x19a(r26)
    sth r0, 0x2a(r1)
    lha r0, 0x19c(r26)
    sth r0, 0x2c(r1)
    ble L_00024858
    cmpwi r22, 0x5
    bge L_00024858
    lha r0, 0x322(r31)
    cmpwi r0, 0x0
    beq L_00024858
    lwz r0, 0x330(r31)
    slwi r0, r0, 1
    subf r3, r25, r0
    bl fn_8015F068
    lha r3, 0x28(r1)
    lis r0, 0x4330
    lis r6, lbl_12_rodata_EAC@ha
    lis r4, lbl_12_rodata_D60@ha
    xoris r3, r3, 0x8000
    lfs f0, lbl_12_rodata_EAC@l(r6)
    stw r3, 0x74(r1)
    lis r5, lbl_12_rodata_E20@ha
    fadds f3, f0, f1
    lfd f2, lbl_12_rodata_D60@l(r4)
    stw r0, 0x70(r1)
    lfs f1, lbl_12_rodata_E20@l(r5)
    lfd f0, 0x70(r1)
    fsubs f0, f0, f2
    fmadds f0, f1, f3, f0
    fctiwz f0, f0
    stfd f0, 0x78(r1)
    lwz r0, 0x7c(r1)
    sth r0, 0x28(r1)
    L_00024858:
    cmpwi r22, 0x0
    bne L_000248C4
    lha r0, 0x322(r31)
    cmpwi r0, 0x4
    bne L_000248C4
    lwz r0, 0x330(r31)
    slwi r3, r0, 1
    bl fn_8015F068
    lha r3, 0x28(r1)
    lis r0, 0x4330
    lis r6, lbl_12_rodata_EAC@ha
    lis r4, lbl_12_rodata_D60@ha
    xoris r3, r3, 0x8000
    lfs f0, lbl_12_rodata_EAC@l(r6)
    stw r3, 0x7c(r1)
    lis r5, lbl_12_rodata_DD4@ha
    fadds f3, f0, f1
    lfd f2, lbl_12_rodata_D60@l(r4)
    stw r0, 0x78(r1)
    lfs f1, lbl_12_rodata_DD4@l(r5)
    lfd f0, 0x78(r1)
    fsubs f0, f0, f2
    fmadds f0, f1, f3, f0
    fctiwz f0, f0
    stfd f0, 0x70(r1)
    lwz r0, 0x74(r1)
    sth r0, 0x28(r1)
    L_000248C4:
    lha r3, 0x144(r26)
    lha r0, 0x28(r1)
    lha r4, 0x2a(r1)
    subf r0, r3, r0
    lha r3, 0x2c(r1)
    sth r0, 0x28(r1)
    extsh r0, r0
    xoris r0, r0, 0x8000
    lfs f1, 0x0(r29)
    lha r5, 0x146(r26)
    lfs f0, 0x0(r24)
    subf r4, r5, r4
    stw r0, 0x7c(r1)
    fmuls f2, f1, f0
    sth r4, 0x2a(r1)
    lha r0, 0x148(r26)
    stw r28, 0x78(r1)
    subf r0, r0, r3
    sth r0, 0x2c(r1)
    lfd f0, 0x78(r1)
    lha r0, 0x16e(r26)
    stw r28, 0x70(r1)
    fsubs f1, f0, f30
    xoris r0, r0, 0x8000
    stw r0, 0x74(r1)
    lfd f0, 0x70(r1)
    stw r28, 0x88(r1)
    fsubs f0, f0, f30
    stw r28, 0x90(r1)
    fmadds f0, f1, f2, f0
    stw r28, 0xa0(r1)
    stw r28, 0xa8(r1)
    fctiwz f0, f0
    stfd f0, 0x80(r1)
    lwz r0, 0x84(r1)
    sth r0, 0x16e(r26)
    lha r3, 0x2a(r1)
    lha r0, 0x170(r26)
    xoris r3, r3, 0x8000
    xoris r0, r0, 0x8000
    stw r3, 0x8c(r1)
    stw r0, 0x94(r1)
    lfd f1, 0x88(r1)
    lfd f0, 0x90(r1)
    fsubs f1, f1, f30
    fsubs f0, f0, f30
    fmadds f0, f1, f2, f0
    fctiwz f0, f0
    stfd f0, 0x98(r1)
    lwz r0, 0x9c(r1)
    sth r0, 0x170(r26)
    lha r3, 0x2c(r1)
    lha r0, 0x172(r26)
    xoris r3, r3, 0x8000
    xoris r0, r0, 0x8000
    stw r3, 0xa4(r1)
    stw r0, 0xac(r1)
    lfd f1, 0xa0(r1)
    lfd f0, 0xa8(r1)
    fsubs f1, f1, f30
    fsubs f0, f0, f30
    fmadds f0, f1, f2, f0
    fctiwz f0, f0
    stfd f0, 0xb0(r1)
    lwz r0, 0xb4(r1)
    sth r0, 0x172(r26)
    lfs f0, 0x0(r29)
    fmuls f2, f31, f0
    lha r0, 0x16e(r26)
    addi r22, r22, 0x1
    stw r28, 0xb8(r1)
    cmpwi r22, 0x7
    xoris r0, r0, 0x8000
    addi r25, r25, 0x1000
    stw r0, 0xbc(r1)
    addi r24, r24, 0x4
    lfd f0, 0xb8(r1)
    stw r0, 0xc4(r1)
    fsubs f1, f0, f30
    stw r28, 0xc0(r1)
    lfd f0, 0xc0(r1)
    stw r28, 0xd0(r1)
    fsubs f0, f0, f30
    stw r28, 0xd8(r1)
    fmadds f0, f1, f2, f0
    stw r28, 0xe8(r1)
    stw r28, 0xf0(r1)
    fctiwz f0, f0
    stfd f0, 0xc8(r1)
    lwz r0, 0xcc(r1)
    sth r0, 0x16e(r26)
    lha r0, 0x170(r26)
    xoris r0, r0, 0x8000
    stw r0, 0xd4(r1)
    stw r0, 0xdc(r1)
    lfd f1, 0xd0(r1)
    lfd f0, 0xd8(r1)
    fsubs f1, f1, f30
    fsubs f0, f0, f30
    fmadds f0, f1, f2, f0
    fctiwz f0, f0
    stfd f0, 0xe0(r1)
    lwz r0, 0xe4(r1)
    sth r0, 0x170(r26)
    lha r0, 0x172(r26)
    xoris r0, r0, 0x8000
    stw r0, 0xec(r1)
    stw r0, 0xf4(r1)
    lfd f1, 0xe8(r1)
    lfd f0, 0xf0(r1)
    fsubs f1, f1, f30
    fsubs f0, f0, f30
    fmadds f0, f1, f2, f0
    fctiwz f0, f0
    stfd f0, 0xf8(r1)
    lwz r0, 0xfc(r1)
    sth r0, 0x172(r26)
    lha r3, 0x144(r26)
    lha r0, 0x16e(r26)
    add r0, r3, r0
    sth r0, 0x144(r26)
    lha r3, 0x146(r26)
    lha r0, 0x170(r26)
    add r0, r3, r0
    sth r0, 0x146(r26)
    lha r3, 0x148(r26)
    lha r0, 0x172(r26)
    add r0, r3, r0
    sth r0, 0x148(r26)
    addi r26, r26, 0x6
    blt L_000247C8
    addi r3, r1, 0x3c
    addi r4, r31, 0x10c
    addi r6, r31, 0x100
    li r5, 0x0
    bl fn_800139B8
    addi r3, r31, 0x114
    addi r4, r1, 0x3c
    addi r5, r30, 0x144
    bl fn_800134B4
    mr r23, r31
    mr r24, r31
    addi r22, r27, 0x8
    li r25, 0x0
    L_00024B04:
    mr r6, r22
    addi r3, r24, 0x1c4
    addi r4, r23, 0x144
    li r5, 0x0
    bl fn_800139B8
    lha r0, 0xc(r22)
    cmpwi r0, 0x0
    blt L_00024B40
    mulli r5, r0, 0x30
    addi r3, r24, 0x1c4
    mr r4, r3
    addi r5, r5, 0x1c4
    add r5, r31, r5
    bl fn_800134B4
    b L_00024B50
    L_00024B40:
    addi r3, r24, 0x1c4
    addi r5, r31, 0x114
    mr r4, r3
    bl fn_800134B4
    L_00024B50:
    addi r25, r25, 0x1
    addi r23, r23, 0x6
    cmpwi r25, 0x7
    addi r24, r24, 0x30
    addi r22, r22, 0x10
    blt L_00024B04
    li r0, 0x0
    addi r3, r31, 0x284
    sth r0, 0x28(r1)
    addi r4, r1, 0x28
    addi r6, r1, 0x30
    li r5, 0x0
    sth r0, 0x2a(r1)
    sth r0, 0x2c(r1)
    bl fn_800135E8
    addi r3, r1, 0x30
    addi r4, r27, 0x2ac
    addi r5, r31, 0x284
    bl fn_80013454
    lha r0, 0x28(r1)
    addi r3, r31, 0x40
    addi r4, r1, 0x28
    addi r6, r1, 0x30
    stw r0, 0x90(r31)
    li r5, 0x0
    lha r0, 0x2a(r1)
    stw r0, 0x94(r31)
    lha r0, 0x2c(r1)
    stw r0, 0x98(r31)
    bl fn_80014E84
    lha r0, 0x322(r31)
    cmpwi r0, 0x3
    beq L_00024EA4
    bge L_00024BF0
    cmpwi r0, 0x1
    beq L_00024C7C
    bge L_00024D30
    cmpwi r0, 0x0
    bge L_00024C00
    b L_00025060
    L_00024BF0:
    cmpwi r0, 0x5
    beq L_00024F68
    bge L_00025060
    b L_00024EEC
    L_00024C00:
    addi r4, r27, 0x248
    li r3, 0x0
    lha r0, 0x38(r4)
    sth r0, 0x198(r31)
    sth r3, 0x19a(r31)
    sth r3, 0x19c(r31)
    lha r0, 0x3a(r4)
    sth r0, 0x19e(r31)
    sth r3, 0x1a0(r31)
    sth r3, 0x1a2(r31)
    lha r0, 0x3c(r4)
    sth r0, 0x1a4(r31)
    sth r3, 0x1a6(r31)
    sth r3, 0x1a8(r31)
    lha r0, 0x3e(r4)
    sth r0, 0x1aa(r31)
    sth r3, 0x1ac(r31)
    sth r3, 0x1ae(r31)
    lha r0, 0x40(r4)
    sth r0, 0x1b0(r31)
    sth r3, 0x1b2(r31)
    sth r3, 0x1b4(r31)
    lha r0, 0x42(r4)
    sth r0, 0x1b6(r31)
    sth r3, 0x1b8(r31)
    sth r3, 0x1ba(r31)
    lha r0, 0x44(r4)
    sth r0, 0x1bc(r31)
    sth r3, 0x1be(r31)
    sth r3, 0x1c0(r31)
    b L_00025060
    L_00024C7C:
    lha r0, 0x248(r27)
    li r4, 0x0
    addi r3, r27, 0x248
    sth r0, 0x198(r31)
    sth r4, 0x19a(r31)
    sth r4, 0x19c(r31)
    lha r0, 0x2(r3)
    sth r0, 0x19e(r31)
    sth r4, 0x1a0(r31)
    sth r4, 0x1a2(r31)
    lha r0, 0x4(r3)
    sth r0, 0x1a4(r31)
    sth r4, 0x1a6(r31)
    sth r4, 0x1a8(r31)
    lha r0, 0x6(r3)
    sth r0, 0x1aa(r31)
    sth r4, 0x1ac(r31)
    sth r4, 0x1ae(r31)
    lha r0, 0x8(r3)
    sth r0, 0x1b0(r31)
    sth r4, 0x1b2(r31)
    sth r4, 0x1b4(r31)
    lha r0, 0xa(r3)
    sth r0, 0x1b6(r31)
    sth r4, 0x1b8(r31)
    sth r4, 0x1ba(r31)
    lha r0, 0xc(r3)
    sth r0, 0x1bc(r31)
    sth r4, 0x1be(r31)
    sth r4, 0x1c0(r31)
    lha r0, 0x324(r31)
    cmpwi r0, 0x0
    ble L_00025060
    lis r4, lbl_12_rodata_D54@ha
    lis r3, lbl_12_rodata_D58@ha
    li r0, 0x2
    lfs f1, lbl_12_rodata_D54@l(r4)
    lfs f2, lbl_12_rodata_D58@l(r3)
    addi r4, r31, 0x100
    sth r0, 0x322(r31)
    li r3, 0x50
    li r5, 0x0
    li r6, 0x0
    bl fn_8009145C
    b L_00025060
    L_00024D30:
    lha r0, 0x326(r31)
    cmpwi r0, 0x0
    beq L_00024D50
    li r3, 0x1
    li r0, 0x0
    sth r3, 0x322(r31)
    sth r0, 0x324(r31)
    b L_00025060
    L_00024D50:
    addi r4, r27, 0x248
    li r3, 0x0
    lha r0, 0xe(r4)
    sth r0, 0x198(r31)
    sth r3, 0x19a(r31)
    sth r3, 0x19c(r31)
    lha r0, 0x10(r4)
    sth r0, 0x19e(r31)
    sth r3, 0x1a0(r31)
    sth r3, 0x1a2(r31)
    lha r0, 0x12(r4)
    sth r0, 0x1a4(r31)
    sth r3, 0x1a6(r31)
    sth r3, 0x1a8(r31)
    lha r0, 0x14(r4)
    sth r0, 0x1aa(r31)
    sth r3, 0x1ac(r31)
    sth r3, 0x1ae(r31)
    lha r0, 0x16(r4)
    sth r0, 0x1b0(r31)
    sth r3, 0x1b2(r31)
    sth r3, 0x1b4(r31)
    lha r0, 0x18(r4)
    sth r0, 0x1b6(r31)
    sth r3, 0x1b8(r31)
    sth r3, 0x1ba(r31)
    lha r0, 0x1a(r4)
    sth r0, 0x1bc(r31)
    sth r3, 0x1be(r31)
    sth r3, 0x1c0(r31)
    lha r0, 0x14a(r31)
    cmpwi r0, -0x1c00
    bge L_00024DE4
    li r3, -0x1000
    li r0, 0x3000
    sth r3, 0x1b6(r31)
    sth r0, 0x1bc(r31)
    L_00024DE4:
    lha r0, 0x168(r31)
    cmpwi r0, 0x1f00
    ble L_00025060
    lha r3, 0x324(r31)
    li r8, 0x3
    li r7, 0x1e00
    li r0, 0x0
    subi r4, r3, 0x1
    addi r3, r31, 0x284
    sth r4, 0x324(r31)
    addi r4, r1, 0x28
    li r5, 0x0
    li r6, 0x0
    sth r8, 0x322(r31)
    stw r7, 0x32c(r31)
    sth r0, 0x28(r1)
    sth r0, 0x2a(r1)
    sth r0, 0x2c(r1)
    bl fn_800135E8
    addi r3, r1, 0x30
    addi r4, r27, 0x2b8
    addi r5, r31, 0x284
    bl fn_80013454
    lwz r6, 0x10(r31)
    mr r3, r31
    addi r4, r1, 0x30
    addi r5, r1, 0x28
    addi r6, r6, 0x124
    li r7, 0x1
    bl fn_80099F6C
    lis r3, lbl_12_rodata_D00@ha
    lis r4, lbl_12_rodata_E5C@ha
    addi r6, r3, lbl_12_rodata_D00@l
    lfs f1, lbl_12_rodata_E5C@l(r4)
    lwz r5, 0x0(r6)
    addi r3, r1, 0x18
    lhz r0, 0x4(r6)
    addi r7, r1, 0x30
    stw r5, 0x20(r1)
    addi r8, r1, 0x20
    li r4, 0x0
    li r5, 0x0
    sth r0, 0x24(r1)
    li r6, 0x270
    li r9, 0x4
    li r10, 0x1
    bl fn_800D335C
    b L_00025060
    L_00024EA4:
    lha r0, 0x326(r31)
    cmpwi r0, 0x0
    beq L_00024EBC
    li r0, 0x1
    sth r0, 0x322(r31)
    b L_00025060
    L_00024EBC:
    lwz r0, 0x32c(r31)
    cmpwi r0, 0x0
    bgt L_00025060
    lha r0, 0x324(r31)
    cmpwi r0, 0x0
    ble L_00024EE0
    li r0, 0x2
    sth r0, 0x322(r31)
    b L_00025060
    L_00024EE0:
    li r0, 0x1
    sth r0, 0x322(r31)
    b L_00025060
    L_00024EEC:
    addi r4, r27, 0x248
    li r3, 0x0
    lha r0, 0x1c(r4)
    sth r0, 0x198(r31)
    sth r3, 0x19a(r31)
    sth r3, 0x19c(r31)
    lha r0, 0x1e(r4)
    sth r0, 0x19e(r31)
    sth r3, 0x1a0(r31)
    sth r3, 0x1a2(r31)
    lha r0, 0x20(r4)
    sth r0, 0x1a4(r31)
    sth r3, 0x1a6(r31)
    sth r3, 0x1a8(r31)
    lha r0, 0x22(r4)
    sth r0, 0x1aa(r31)
    sth r3, 0x1ac(r31)
    sth r3, 0x1ae(r31)
    lha r0, 0x24(r4)
    sth r0, 0x1b0(r31)
    sth r3, 0x1b2(r31)
    sth r3, 0x1b4(r31)
    lha r0, 0x26(r4)
    sth r0, 0x1b6(r31)
    sth r3, 0x1b8(r31)
    sth r3, 0x1ba(r31)
    lha r0, 0x28(r4)
    sth r0, 0x1bc(r31)
    sth r3, 0x1be(r31)
    sth r3, 0x1c0(r31)
    b L_00025060
    L_00024F68:
    addi r5, r27, 0x248
    lis r3, lbl_12_rodata_DCC@ha
    lha r0, 0x2a(r5)
    li r4, 0x0
    lfs f30, lbl_12_rodata_DCC@l(r3)
    addi r25, r31, 0x6
    sth r0, 0x198(r31)
    li r22, 0x1
    li r24, 0x4000
    sth r4, 0x19a(r31)
    sth r4, 0x19c(r31)
    lha r0, 0x2c(r5)
    sth r0, 0x19e(r31)
    sth r4, 0x1a0(r31)
    sth r4, 0x1a2(r31)
    lha r0, 0x2e(r5)
    sth r0, 0x1a4(r31)
    sth r4, 0x1a6(r31)
    sth r4, 0x1a8(r31)
    lha r0, 0x30(r5)
    sth r0, 0x1aa(r31)
    sth r4, 0x1ac(r31)
    sth r4, 0x1ae(r31)
    lha r0, 0x32(r5)
    sth r0, 0x1b0(r31)
    sth r4, 0x1b2(r31)
    sth r4, 0x1b4(r31)
    lha r0, 0x34(r5)
    sth r0, 0x1b6(r31)
    sth r4, 0x1b8(r31)
    sth r4, 0x1ba(r31)
    lha r0, 0x36(r5)
    sth r0, 0x1bc(r31)
    sth r4, 0x1be(r31)
    sth r4, 0x1c0(r31)
    L_00024FF4:
    lwz r0, 0x330(r31)
    slwi r0, r0, 3
    subf r3, r24, r0
    bl fn_8015EFD0
    fmuls f0, f30, f1
    addi r22, r22, 0x1
    cmpwi r22, 0x5
    addi r24, r24, 0x4000
    fctiwz f0, f0
    stfd f0, 0xf8(r1)
    lwz r0, 0xfc(r1)
    sth r0, 0x19a(r25)
    addi r25, r25, 0x6
    blt L_00024FF4
    lwz r0, 0x32c(r31)
    cmpwi r0, 0x0
    bgt L_00025058
    lha r0, 0x174(r30)
    cmpwi r0, 0x6
    bge L_00025050
    li r0, 0x1
    sth r0, 0x322(r31)
    b L_00025058
    L_00025050:
    li r0, 0x4
    sth r0, 0x322(r31)
    L_00025058:
    li r0, 0x0
    sth r0, 0x324(r31)
    L_00025060:
    li r0, 0x0
    sth r0, 0xc8(r31)
    lhz r0, 0x6(r31)
    rlwinm r0, r0, 0, 31, 29
    sth r0, 0x6(r31)
    lha r0, 0x326(r31)
    cmpwi r0, 0x1
    bne L_000252E8
    addi r25, r27, 0x8
    lis r3, lbl_802B2900@ha
    addi r24, r31, 0x2
    addi r23, r31, 0x30
    addi r28, r3, lbl_802B2900@l
    li r22, 0x1
    addi r25, r25, 0x10
    L_0002509C:
    lha r3, 0x314(r24)
    bl fn_80067B58
    li r0, -0x1
    mr r3, r28
    sth r0, 0x314(r24)
    li r5, -0x1
    li r6, 0x400
    lha r26, 0xe(r25)
    lwz r4, 0x10(r31)
    bl fn_8003D1D4
    mr. r29, r3
    beq L_00025298
    li r0, 0x110
    lis r5, fn_12_20BD0@ha
    lis r3, lbl_12_rodata_E74@ha
    sth r0, 0xe(r29)
    addi r0, r3, lbl_12_rodata_E74@l
    lis r4, fn_12_20BCC@ha
    lis r3, fn_12_20C00@ha
    stw r0, 0x1c(r29)
    addi r0, r3, fn_12_20C00@l
    addi r6, r5, fn_12_20BD0@l
    stw r0, 0x20(r29)
    addi r5, r4, fn_12_20BCC@l
    lis r3, lbl_12_rodata_D54@ha
    li r0, 0x7800
    lhz r4, 0x6(r29)
    lfs f0, lbl_12_rodata_D54@l(r3)
    addi r3, r29, 0xcc
    ori r7, r4, 0x1
    addi r4, r23, 0x1c4
    sth r7, 0x6(r29)
    stw r6, 0x2c(r29)
    stw r5, 0x28(r29)
    stw r0, 0x104(r29)
    stfs f0, 0x108(r29)
    sth r26, 0x102(r29)
    bl fn_8001475C
    lfs f1, 0x1ec(r23)
    lis r3, lbl_12_rodata_D58@ha
    lfs f0, 0x104(r31)
    lfs f3, 0x1e8(r23)
    fsubs f30, f1, f0
    lfs f0, 0x100(r31)
    lfs f2, 0x1f0(r23)
    fsubs f29, f3, f0
    lfs f0, 0x108(r31)
    fmuls f1, f30, f30
    fsubs f31, f2, f0
    lfs f0, lbl_12_rodata_D58@l(r3)
    fmadds f1, f29, f29, f1
    fmadds f1, f31, f31, f1
    fcmpo cr0, f1, f0
    ble L_00025250
    frsqrte f1, f1
    lis r3, lbl_12_rodata_D4C@ha
    addi r4, r3, lbl_12_rodata_D4C@l
    li r3, 0x0
    lfs f0, 0x0(r4)
    frsp f1, f1
    fmuls f1, f1, f0
    fmuls f29, f29, f1
    fmuls f30, f30, f1
    fmuls f31, f31, f1
    bl fn_80015AFC
    subi r3, r3, 0x80
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    lis r4, lbl_12_rodata_D60@ha
    stw r3, 0xfc(r1)
    lis r3, lbl_12_rodata_D98@ha
    lfs f0, lbl_12_rodata_D98@l(r3)
    li r3, 0x0
    stw r0, 0xf8(r1)
    lfd f2, lbl_12_rodata_D60@l(r4)
    lfd f1, 0xf8(r1)
    fsubs f1, f1, f2
    fmadds f0, f1, f0, f29
    stfs f0, 0xc0(r29)
    bl fn_80015AFC
    subi r3, r3, 0x80
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    lis r4, lbl_12_rodata_D60@ha
    stw r3, 0xf4(r1)
    lis r3, lbl_12_rodata_D98@ha
    lfs f0, lbl_12_rodata_D98@l(r3)
    li r3, 0x0
    stw r0, 0xf0(r1)
    lfd f2, lbl_12_rodata_D60@l(r4)
    lfd f1, 0xf0(r1)
    fsubs f1, f1, f2
    fmadds f0, f1, f0, f30
    stfs f0, 0xc4(r29)
    bl fn_80015AFC
    subi r3, r3, 0x80
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    lis r4, lbl_12_rodata_D60@ha
    stw r3, 0xec(r1)
    lis r3, lbl_12_rodata_D98@ha
    lfd f2, lbl_12_rodata_D60@l(r4)
    stw r0, 0xe8(r1)
    lfs f0, lbl_12_rodata_D98@l(r3)
    lfd f1, 0xe8(r1)
    fsubs f1, f1, f2
    fmadds f0, f1, f0, f31
    stfs f0, 0xc8(r29)
    b L_0002525C
    L_00025250:
    stfs f0, 0xc0(r29)
    stfs f0, 0xc4(r29)
    stfs f0, 0xc8(r29)
    L_0002525C:
    li r3, 0x0
    bl fn_80015AFC
    subi r0, r3, 0x80
    li r3, 0x0
    slwi r0, r0, 1
    sth r0, 0xfc(r29)
    bl fn_80015AFC
    subi r0, r3, 0x80
    li r3, 0x0
    slwi r0, r0, 1
    sth r0, 0xfe(r29)
    bl fn_80015AFC
    subi r0, r3, 0x80
    slwi r0, r0, 1
    sth r0, 0x100(r29)
    L_00025298:
    addi r22, r22, 0x1
    addi r25, r25, 0x10
    cmpwi r22, 0x7
    addi r23, r23, 0x30
    addi r24, r24, 0x2
    blt L_0002509C
    lis r4, lbl_12_rodata_D80@ha
    addi r3, r1, 0x10
    lfs f1, lbl_12_rodata_D80@l(r4)
    addi r7, r31, 0x80
    li r4, 0x0
    li r5, 0x0
    li r6, 0x231
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lha r3, 0x326(r31)
    addi r0, r3, 0x1
    sth r0, 0x326(r31)
    L_000252E8:
    lha r0, 0x328(r31)
    cmpwi r0, 0x1
    bne L_00025528
    lha r3, 0x314(r31)
    bl fn_80067B58
    addi r4, r27, 0x8
    lis r3, lbl_802B2900@ha
    lha r26, 0xe(r4)
    addi r3, r3, lbl_802B2900@l
    lwz r4, 0x10(r31)
    li r5, -0x1
    li r6, 0x400
    bl fn_8003D1D4
    mr. r29, r3
    beq L_000254F0
    li r0, 0x110
    lis r5, fn_12_20BD0@ha
    lis r3, lbl_12_rodata_E74@ha
    sth r0, 0xe(r29)
    addi r0, r3, lbl_12_rodata_E74@l
    lis r4, fn_12_20BCC@ha
    lis r3, fn_12_20C00@ha
    stw r0, 0x1c(r29)
    addi r0, r3, fn_12_20C00@l
    addi r6, r5, fn_12_20BD0@l
    stw r0, 0x20(r29)
    addi r5, r4, fn_12_20BCC@l
    lis r3, lbl_12_rodata_D54@ha
    li r0, 0x7800
    lhz r4, 0x6(r29)
    lfs f0, lbl_12_rodata_D54@l(r3)
    addi r3, r29, 0xcc
    ori r7, r4, 0x1
    addi r4, r31, 0x1c4
    sth r7, 0x6(r29)
    stw r6, 0x2c(r29)
    stw r5, 0x28(r29)
    stw r0, 0x104(r29)
    stfs f0, 0x108(r29)
    sth r26, 0x102(r29)
    bl fn_8001475C
    lfs f1, 0x1ec(r31)
    lis r3, lbl_12_rodata_D58@ha
    lfs f0, 0x11c(r30)
    lfs f3, 0x1e8(r31)
    fsubs f30, f1, f0
    lfs f0, 0x118(r30)
    lfs f2, 0x1f0(r31)
    fsubs f29, f3, f0
    lfs f0, 0x120(r30)
    fmuls f1, f30, f30
    fsubs f31, f2, f0
    lfs f0, lbl_12_rodata_D58@l(r3)
    fmadds f1, f29, f29, f1
    fmadds f1, f31, f31, f1
    fcmpo cr0, f1, f0
    ble L_000254A8
    frsqrte f1, f1
    lis r3, lbl_12_rodata_D4C@ha
    addi r4, r3, lbl_12_rodata_D4C@l
    li r3, 0x0
    lfs f0, 0x0(r4)
    frsp f1, f1
    fmuls f1, f1, f0
    fmuls f29, f29, f1
    fmuls f30, f30, f1
    fmuls f31, f31, f1
    bl fn_80015AFC
    subi r3, r3, 0x80
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    lis r4, lbl_12_rodata_D60@ha
    stw r3, 0xfc(r1)
    lis r3, lbl_12_rodata_D98@ha
    lfs f0, lbl_12_rodata_D98@l(r3)
    li r3, 0x0
    stw r0, 0xf8(r1)
    lfd f2, lbl_12_rodata_D60@l(r4)
    lfd f1, 0xf8(r1)
    fsubs f1, f1, f2
    fmadds f0, f1, f0, f29
    stfs f0, 0xc0(r29)
    bl fn_80015AFC
    subi r3, r3, 0x80
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    lis r4, lbl_12_rodata_D60@ha
    stw r3, 0xf4(r1)
    lis r3, lbl_12_rodata_D98@ha
    lfs f0, lbl_12_rodata_D98@l(r3)
    li r3, 0x0
    stw r0, 0xf0(r1)
    lfd f2, lbl_12_rodata_D60@l(r4)
    lfd f1, 0xf0(r1)
    fsubs f1, f1, f2
    fmadds f0, f1, f0, f30
    stfs f0, 0xc4(r29)
    bl fn_80015AFC
    subi r3, r3, 0x80
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    lis r4, lbl_12_rodata_D60@ha
    stw r3, 0xec(r1)
    lis r3, lbl_12_rodata_D98@ha
    lfd f2, lbl_12_rodata_D60@l(r4)
    stw r0, 0xe8(r1)
    lfs f0, lbl_12_rodata_D98@l(r3)
    lfd f1, 0xe8(r1)
    fsubs f1, f1, f2
    fmadds f0, f1, f0, f31
    stfs f0, 0xc8(r29)
    b L_000254B4
    L_000254A8:
    stfs f0, 0xc0(r29)
    stfs f0, 0xc4(r29)
    stfs f0, 0xc8(r29)
    L_000254B4:
    li r3, 0x0
    bl fn_80015AFC
    subi r0, r3, 0x80
    li r3, 0x0
    slwi r0, r0, 1
    sth r0, 0xfc(r29)
    bl fn_80015AFC
    subi r0, r3, 0x80
    li r3, 0x0
    slwi r0, r0, 1
    sth r0, 0xfe(r29)
    bl fn_80015AFC
    subi r0, r3, 0x80
    slwi r0, r0, 1
    sth r0, 0x100(r29)
    L_000254F0:
    lis r4, lbl_12_rodata_D80@ha
    addi r3, r1, 0x8
    lfs f1, lbl_12_rodata_D80@l(r4)
    addi r7, r31, 0x1e8
    li r4, 0x0
    li r5, 0x0
    li r6, 0x235
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lha r3, 0x328(r31)
    addi r0, r3, 0x1
    sth r0, 0x328(r31)
    L_00025528:
    lha r0, 0x326(r31)
    cmpwi r0, 0x0
    bne L_00025554
    addi r3, r1, 0x30
    addi r4, r27, 0x2ac
    addi r5, r31, 0x284
    bl fn_80013454
    lis r4, lbl_12_rodata_D9C@ha
    addi r3, r1, 0x30
    lfs f1, lbl_12_rodata_D9C@l(r4)
    bl fn_8008A6F4
    L_00025554:
    lwz r4, 0x32c(r31)
    cmpwi r4, 0x0
    ble L_00025584
    lis r3, lbl_80385AFC@ha
    lwz r0, lbl_80385AFC@l(r3)
    subf r0, r0, r4
    stw r0, 0x32c(r31)
    lwz r0, 0x32c(r31)
    cmpwi r0, 0x0
    bgt L_00025584
    li r0, 0x0
    stw r0, 0x32c(r31)
    L_00025584:
    lis r3, lbl_80385AFC@ha
    lwz r5, 0x330(r31)
    addi r4, r3, lbl_80385AFC@l
    mr r3, r31
    lwz r0, 0x0(r4)
    add r0, r5, r0
    stw r0, 0x330(r31)
    bl fn_8001FDE0
    lha r0, 0x174(r30)
    cmpwi r0, 0xd
    bne L_000255C0
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    L_000255C0:
    psq_l f31, 0x158(r1), 0, 0
    lfd f31, 0x150(r1)
    psq_l f30, 0x148(r1), 0, 0
    lfd f30, 0x140(r1)
    psq_l f29, 0x138(r1), 0, 0
    lfd f29, 0x130(r1)
    lmw r22, 0x108(r1)
    lwz r0, 0x164(r1)
    mtlr r0
    addi r1, r1, 0x160
    blr
}
