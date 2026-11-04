#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 fn_12_20BCC[];
extern u8 fn_12_20BD0[];
extern u8 fn_12_20C00[];
extern u8 lbl_12_data_D68[];
extern u8 lbl_12_rodata_D08[];
extern u8 lbl_12_rodata_D4C[];
extern u8 lbl_12_rodata_D54[];
extern u8 lbl_12_rodata_D58[];
extern u8 lbl_12_rodata_D60[];
extern u8 lbl_12_rodata_D68[];
extern u8 lbl_12_rodata_D98[];
extern u8 lbl_12_rodata_D9C[];
extern u8 lbl_12_rodata_DC0[];
extern u8 lbl_12_rodata_DD4[];
extern u8 lbl_12_rodata_E6C[];
extern u8 lbl_12_rodata_E74[];
extern u8 lbl_12_rodata_EAC[];
extern u8 lbl_12_rodata_EB0[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385AFC[];
extern u8 lbl_80385B00[];
extern u8 lbl_80386170[];
extern void fn_12_29ACC(void);
extern void fn_800131C4(void);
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
extern void fn_8009145C(void);
extern void fn_800D21CC(void);
extern void fn_800D2E78(void);
extern void fn_800D335C(void);
extern void fn_8015F068(void);
extern void fn_8015F1BC(void);

asm void fn_12_23C64(void) {
    nofralloc
    stwu r1, -0xe0(r1)
    mflr r0
    stw r0, 0xe4(r1)
    stfd f31, 0xd0(r1)
    psq_st f31, 0xd8(r1), 0, 0
    stfd f30, 0xc0(r1)
    psq_st f30, 0xc8(r1), 0, 0
    stfd f29, 0xb0(r1)
    psq_st f29, 0xb8(r1), 0, 0
    stmw r25, 0x94(r1)
    lis r4, lbl_802A2B60@ha
    mr r26, r3
    addi r3, r4, lbl_802A2B60@l
    lwz r25, 0x10(r26)
    lhz r0, 0x14a(r3)
    lis r4, lbl_12_data_D68@ha
    addi r29, r4, lbl_12_data_D68@l
    rlwinm. r0, r0, 0, 23, 23
    bne L_0002461C
    lis r4, lbl_12_rodata_DC0@ha
    lis r3, lbl_12_rodata_D60@ha
    addi r5, r4, lbl_12_rodata_DC0@l
    lfd f31, lbl_12_rodata_D60@l(r3)
    lis r4, lbl_80385B00@ha
    lfs f30, 0x0(r5)
    mr r28, r26
    li r27, 0x0
    addi r30, r4, lbl_80385B00@l
    lis r31, 0x4330
    L_00023CD8:
    lha r0, 0x150(r28)
    cmpwi r27, 0x0
    sth r0, 0x28(r1)
    lha r0, 0x152(r28)
    sth r0, 0x2a(r1)
    lha r0, 0x154(r28)
    sth r0, 0x2c(r1)
    bne L_00023D5C
    lha r0, 0x1c0(r26)
    cmpwi r0, 0x2
    bne L_00023D5C
    lwz r0, 0x1d0(r26)
    slwi r3, r0, 1
    bl fn_8015F068
    lha r3, 0x28(r1)
    lis r0, 0x4330
    lis r6, lbl_12_rodata_EAC@ha
    lis r4, lbl_12_rodata_D60@ha
    xoris r3, r3, 0x8000
    lfs f0, lbl_12_rodata_EAC@l(r6)
    stw r3, 0x4c(r1)
    lis r5, lbl_12_rodata_DD4@ha
    fadds f3, f0, f1
    lfd f2, lbl_12_rodata_D60@l(r4)
    stw r0, 0x48(r1)
    lfs f1, lbl_12_rodata_DD4@l(r5)
    lfd f0, 0x48(r1)
    fsubs f0, f0, f2
    fmadds f0, f1, f3, f0
    fctiwz f0, f0
    stfd f0, 0x50(r1)
    lwz r0, 0x54(r1)
    sth r0, 0x28(r1)
    L_00023D5C:
    lha r4, 0x144(r28)
    addi r27, r27, 0x1
    lha r3, 0x28(r1)
    cmpwi r27, 0x2
    xoris r0, r4, 0x8000
    lfs f0, 0x0(r30)
    subf r5, r4, r3
    stw r0, 0x4c(r1)
    extsh r3, r5
    fmuls f2, f30, f0
    xoris r3, r3, 0x8000
    stw r31, 0x48(r1)
    lha r4, 0x2a(r1)
    lfd f0, 0x48(r1)
    stw r31, 0x50(r1)
    fsubs f0, f0, f31
    lha r0, 0x2c(r1)
    stw r3, 0x54(r1)
    lfd f1, 0x50(r1)
    sth r5, 0x28(r1)
    fsubs f1, f1, f31
    lha r3, 0x146(r28)
    stw r31, 0x60(r1)
    fmadds f0, f1, f2, f0
    subf r3, r3, r4
    sth r3, 0x2a(r1)
    fctiwz f0, f0
    lha r3, 0x148(r28)
    stw r31, 0x68(r1)
    subf r0, r3, r0
    stfd f0, 0x58(r1)
    sth r0, 0x2c(r1)
    lwz r0, 0x5c(r1)
    stw r31, 0x78(r1)
    sth r0, 0x144(r28)
    lha r3, 0x2a(r1)
    lha r0, 0x146(r28)
    xoris r3, r3, 0x8000
    stw r31, 0x80(r1)
    xoris r0, r0, 0x8000
    stw r3, 0x64(r1)
    stw r0, 0x6c(r1)
    lfd f1, 0x60(r1)
    lfd f0, 0x68(r1)
    fsubs f1, f1, f31
    fsubs f0, f0, f31
    fmadds f0, f1, f2, f0
    fctiwz f0, f0
    stfd f0, 0x70(r1)
    lwz r0, 0x74(r1)
    sth r0, 0x146(r28)
    lha r3, 0x2c(r1)
    lha r0, 0x148(r28)
    xoris r3, r3, 0x8000
    xoris r0, r0, 0x8000
    stw r3, 0x7c(r1)
    stw r0, 0x84(r1)
    lfd f1, 0x78(r1)
    lfd f0, 0x80(r1)
    fsubs f1, f1, f31
    fsubs f0, f0, f31
    fmadds f0, f1, f2, f0
    fctiwz f0, f0
    stfd f0, 0x88(r1)
    lwz r0, 0x8c(r1)
    sth r0, 0x148(r28)
    addi r28, r28, 0x6
    blt L_00023CD8
    addi r3, r26, 0x114
    addi r4, r26, 0x10c
    addi r6, r26, 0x100
    li r5, 0x0
    bl fn_800139B8
    mr r28, r26
    mr r30, r26
    addi r27, r29, 0x78
    li r31, 0x0
    L_00023E90:
    mr r6, r27
    addi r3, r30, 0x15c
    addi r4, r28, 0x144
    li r5, 0x0
    bl fn_800139B8
    lha r0, 0xc(r27)
    cmpwi r0, 0x0
    blt L_00023ECC
    mulli r5, r0, 0x30
    addi r3, r30, 0x15c
    mr r4, r3
    addi r5, r5, 0x15c
    add r5, r26, r5
    bl fn_800134B4
    b L_00023EEC
    L_00023ECC:
    addi r3, r30, 0x15c
    addi r5, r26, 0x114
    mr r4, r3
    bl fn_800134B4
    addi r3, r30, 0x15c
    addi r5, r25, 0x144
    mr r4, r3
    bl fn_800134B4
    L_00023EEC:
    addi r31, r31, 0x1
    addi r28, r28, 0x6
    cmpwi r31, 0x2
    addi r30, r30, 0x30
    addi r27, r27, 0x10
    blt L_00023E90
    li r0, 0x0
    addi r3, r26, 0x18c
    sth r0, 0x28(r1)
    addi r4, r1, 0x28
    li r5, 0x0
    li r6, 0x0
    sth r0, 0x2a(r1)
    sth r0, 0x2c(r1)
    bl fn_800135E8
    addi r3, r1, 0x3c
    addi r4, r29, 0x2c4
    addi r5, r26, 0x15c
    bl fn_800131C4
    lfs f1, 0x3c(r1)
    addi r3, r26, 0x40
    lfs f0, 0x1b0(r26)
    addi r4, r1, 0x28
    lfs f2, 0x40(r1)
    addi r6, r1, 0x3c
    fadds f3, f1, f0
    lfs f1, 0x44(r1)
    li r5, 0x0
    stfs f3, 0x3c(r1)
    lfs f0, 0x1b4(r26)
    fadds f0, f2, f0
    stfs f0, 0x40(r1)
    lfs f0, 0x1b8(r26)
    fadds f0, f1, f0
    stfs f0, 0x44(r1)
    stfs f3, 0x80(r26)
    lfs f0, 0x40(r1)
    stfs f0, 0x84(r26)
    lfs f0, 0x44(r1)
    stfs f0, 0x88(r26)
    lha r0, 0x28(r1)
    stw r0, 0x90(r26)
    lha r0, 0x2a(r1)
    stw r0, 0x94(r26)
    lha r0, 0x2c(r1)
    stw r0, 0x98(r26)
    bl fn_80014E84
    lha r0, 0x1c0(r26)
    cmpwi r0, 0x3
    beq L_00024128
    bge L_00023FD0
    cmpwi r0, 0x1
    beq L_000240F0
    bge L_00024100
    cmpwi r0, 0x0
    bge L_00023FE0
    b L_00024300
    L_00023FD0:
    cmpwi r0, 0x5
    beq L_000242F0
    bge L_00024300
    b L_000242C0
    L_00023FE0:
    li r0, 0x0
    lis r5, 0x4330
    sth r0, 0x150(r26)
    lis r4, 0x1
    lis r3, lbl_12_rodata_D60@ha
    lha r6, 0xde(r26)
    subi r4, r4, 0x6000
    lha r0, 0x1c2(r26)
    mullw r4, r6, r4
    stw r5, 0x88(r1)
    xoris r0, r0, 0x8000
    lfd f3, lbl_12_rodata_D60@l(r3)
    stw r0, 0x84(r1)
    stw r5, 0x80(r1)
    xoris r0, r4, 0x8000
    lfd f0, 0x80(r1)
    stw r0, 0x8c(r1)
    fsubs f0, f0, f3
    lfd f1, 0x88(r1)
    fsubs f1, f1, f3
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x78(r1)
    lwz r0, 0x7c(r1)
    sth r0, 0x156(r26)
    lha r0, 0xde(r26)
    cmpwi r0, 0x0
    bgt L_00024080
    lis r4, lbl_12_rodata_D54@ha
    lis r3, lbl_12_rodata_D58@ha
    li r0, 0x1
    lfs f1, lbl_12_rodata_D54@l(r4)
    lfs f2, lbl_12_rodata_D58@l(r3)
    addi r4, r26, 0x100
    sth r0, 0x1c0(r26)
    li r3, 0x52
    li r5, 0x0
    li r6, 0x0
    bl fn_8009145C
    b L_00024300
    L_00024080:
    lis r4, lbl_12_rodata_E6C@ha
    lis r3, lbl_80385B00@ha
    lfs f0, 0x1cc(r26)
    lfs f2, lbl_12_rodata_E6C@l(r4)
    lfs f1, lbl_80385B00@l(r3)
    stw r5, 0x80(r1)
    fmadds f0, f2, f1, f0
    stfs f0, 0x1cc(r26)
    lfs f0, 0x1cc(r26)
    lha r3, 0xde(r26)
    fctiwz f0, f0
    stfd f0, 0x88(r1)
    lwz r4, 0x8c(r1)
    xoris r0, r4, 0x8000
    add r3, r3, r4
    stw r0, 0x84(r1)
    lfd f0, 0x80(r1)
    sth r3, 0xde(r26)
    fsubs f0, f0, f3
    lfs f1, 0x1cc(r26)
    fsubs f0, f1, f0
    stfs f0, 0x1cc(r26)
    lha r0, 0xde(r26)
    lha r3, 0x1c2(r26)
    cmpw r0, r3
    ble L_00024300
    sth r3, 0xde(r26)
    b L_00024300
    L_000240F0:
    li r0, 0x0
    sth r0, 0x150(r26)
    sth r0, 0x156(r26)
    b L_00024300
    L_00024100:
    li r3, -0x4000
    li r0, 0x0
    sth r3, 0x150(r26)
    sth r0, 0x156(r26)
    lha r0, 0x1c4(r26)
    cmpwi r0, 0x0
    ble L_00024300
    li r0, 0x3
    sth r0, 0x1c0(r26)
    b L_00024300
    L_00024128:
    li r3, 0x4
    bl fn_80015AFC
    clrlwi r0, r3, 30
    addi r27, r29, 0x2d0
    mulli r28, r0, 0xc
    addi r3, r1, 0x3c
    addi r5, r26, 0x15c
    add r27, r27, r28
    mr r4, r27
    bl fn_80013454
    addi r30, r29, 0x300
    addi r3, r1, 0x30
    add r30, r30, r28
    addi r5, r26, 0x15c
    mr r4, r30
    bl fn_800131C4
    mr r3, r26
    addi r4, r1, 0x3c
    addi r5, r1, 0x30
    bl fn_12_29ACC
    lis r4, lbl_12_rodata_E6C@ha
    lis r3, lbl_12_rodata_D58@ha
    addi r5, r4, lbl_12_rodata_E6C@l
    lfs f2, lbl_12_rodata_D58@l(r3)
    lfs f1, 0x0(r5)
    addi r4, r26, 0x100
    li r3, 0x2b
    li r5, 0x0
    li r6, 0x0
    bl fn_8009145C
    addi r0, r29, 0x300
    lfs f1, 0x0(r30)
    add r31, r0, r28
    lfsu f0, 0x8(r31)
    lis r4, lbl_12_rodata_D08@ha
    fmuls f1, f1, f1
    fmuls f0, f0, f0
    addi r5, r4, lbl_12_rodata_D08@l
    lwz r4, 0x0(r5)
    lis r3, lbl_12_rodata_D58@ha
    lhz r0, 0x4(r5)
    fadds f1, f1, f0
    lfs f0, lbl_12_rodata_D58@l(r3)
    stw r4, 0x20(r1)
    fcmpu cr0, f0, f1
    sth r0, 0x24(r1)
    bne L_000241F0
    lis r3, lbl_12_rodata_D68@ha
    lfd f0, lbl_12_rodata_D68@l(r3)
    b L_000241F8
    L_000241F0:
    frsqrte f0, f1
    fmul f0, f0, f1
    L_000241F8:
    addi r0, r29, 0x300
    frsp f2, f0
    add r3, r0, r28
    lfs f0, 0x4(r3)
    fneg f1, f0
    bl fn_8015F1BC
    sth r3, 0x20(r1)
    lfs f1, 0x0(r30)
    lfs f2, 0x0(r31)
    bl fn_8015F1BC
    lis r4, lbl_12_rodata_D9C@ha
    sth r3, 0x22(r1)
    addi r5, r4, lbl_12_rodata_D9C@l
    lis r6, lbl_80386170@ha
    lfs f1, 0x0(r5)
    addi r4, r6, lbl_80386170@l
    mr r5, r26
    mr r7, r27
    addi r3, r1, 0x18
    addi r8, r1, 0x20
    li r6, 0xf9
    li r9, 0x4
    li r10, 0x1
    bl fn_800D335C
    lis r4, lbl_80386170@ha
    addi r3, r1, 0x10
    addi r6, r4, lbl_80386170@l
    addi r4, r26, 0x15c
    lwz r5, 0x0(r6)
    lwz r0, 0x4(r6)
    stw r5, 0x10(r1)
    stw r0, 0x14(r1)
    bl fn_800D2E78
    lis r4, lbl_80386170@ha
    addi r3, r1, 0x8
    addi r6, r4, lbl_80386170@l
    li r4, 0x0
    lwz r5, 0x0(r6)
    lwz r0, 0x4(r6)
    stw r5, 0x8(r1)
    stw r0, 0xc(r1)
    bl fn_800D21CC
    lha r4, 0x1c4(r26)
    li r3, 0x4
    li r0, 0x1e00
    subi r4, r4, 0x1
    sth r4, 0x1c4(r26)
    sth r3, 0x1c0(r26)
    stw r0, 0x1d4(r26)
    b L_00024300
    L_000242C0:
    lwz r0, 0x1d4(r26)
    cmpwi r0, 0x0
    bgt L_00024300
    lha r0, 0x1c4(r26)
    cmpwi r0, 0x0
    ble L_000242E4
    li r0, 0x3
    sth r0, 0x1c0(r26)
    b L_00024300
    L_000242E4:
    li r0, 0x2
    sth r0, 0x1c0(r26)
    b L_00024300
    L_000242F0:
    li r3, 0x7d0
    li r0, 0x0
    sth r3, 0xde(r26)
    sth r0, 0x1c0(r26)
    L_00024300:
    lha r0, 0x1c2(r26)
    lis r4, 0x4330
    lis r5, lbl_12_rodata_D60@ha
    lis r3, lbl_12_rodata_EB0@ha
    xoris r0, r0, 0x8000
    lha r6, 0xde(r26)
    stw r0, 0x84(r1)
    xoris r0, r6, 0x8000
    lfd f3, lbl_12_rodata_D60@l(r5)
    stw r4, 0x80(r1)
    lfs f1, lbl_12_rodata_EB0@l(r3)
    lfd f0, 0x80(r1)
    stw r0, 0x8c(r1)
    fsubs f0, f0, f3
    stw r4, 0x88(r1)
    lfd f2, 0x88(r1)
    fmuls f0, f1, f0
    fsubs f1, f2, f3
    fcmpo cr0, f1, f0
    bge L_00024358
    li r0, 0x0
    sth r0, 0xde(r26)
    L_00024358:
    lha r0, 0xde(r26)
    cmpwi r0, 0x0
    ble L_00024388
    lha r0, 0x1c0(r26)
    cmpwi r0, 0x0
    bne L_00024388
    li r0, 0x4820
    sth r0, 0xc8(r26)
    lhz r0, 0x6(r26)
    ori r0, r0, 0x2
    sth r0, 0x6(r26)
    b L_0002439C
    L_00024388:
    li r0, 0x0
    sth r0, 0xc8(r26)
    lhz r0, 0x6(r26)
    rlwinm r0, r0, 0, 31, 29
    sth r0, 0x6(r26)
    L_0002439C:
    lha r0, 0x1c8(r26)
    cmpwi r0, 0x1
    bne L_000245B0
    addi r4, r29, 0x78
    lis r3, lbl_802B2900@ha
    lha r29, 0xe(r4)
    addi r3, r3, lbl_802B2900@l
    lwz r4, 0x10(r26)
    li r5, -0x1
    li r6, 0x400
    bl fn_8003D1D4
    mr. r31, r3
    beq L_0002459C
    li r0, 0x110
    lis r5, fn_12_20BD0@ha
    lis r3, lbl_12_rodata_E74@ha
    sth r0, 0xe(r31)
    addi r0, r3, lbl_12_rodata_E74@l
    lis r4, fn_12_20BCC@ha
    lis r3, fn_12_20C00@ha
    stw r0, 0x1c(r31)
    addi r0, r3, fn_12_20C00@l
    addi r6, r5, fn_12_20BD0@l
    stw r0, 0x20(r31)
    addi r5, r4, fn_12_20BCC@l
    lis r3, lbl_12_rodata_D54@ha
    li r0, 0x7800
    lhz r4, 0x6(r31)
    lfs f0, lbl_12_rodata_D54@l(r3)
    addi r3, r31, 0xcc
    ori r7, r4, 0x1
    addi r4, r26, 0x15c
    sth r7, 0x6(r31)
    stw r6, 0x2c(r31)
    stw r5, 0x28(r31)
    stw r0, 0x104(r31)
    stfs f0, 0x108(r31)
    sth r29, 0x102(r31)
    bl fn_8001475C
    lfs f1, 0x184(r26)
    lis r3, lbl_12_rodata_D58@ha
    lfs f0, 0x11c(r25)
    lfs f3, 0x180(r26)
    fsubs f30, f1, f0
    lfs f0, 0x118(r25)
    lfs f2, 0x188(r26)
    fsubs f29, f3, f0
    lfs f0, 0x120(r25)
    fmuls f1, f30, f30
    fsubs f31, f2, f0
    lfs f0, lbl_12_rodata_D58@l(r3)
    fmadds f1, f29, f29, f1
    fmadds f1, f31, f31, f1
    fcmpo cr0, f1, f0
    ble L_00024554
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
    stw r3, 0x8c(r1)
    lis r3, lbl_12_rodata_D98@ha
    lfs f0, lbl_12_rodata_D98@l(r3)
    li r3, 0x0
    stw r0, 0x88(r1)
    lfd f2, lbl_12_rodata_D60@l(r4)
    lfd f1, 0x88(r1)
    fsubs f1, f1, f2
    fmadds f0, f1, f0, f29
    stfs f0, 0xc0(r31)
    bl fn_80015AFC
    subi r3, r3, 0x80
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    lis r4, lbl_12_rodata_D60@ha
    stw r3, 0x84(r1)
    lis r3, lbl_12_rodata_D98@ha
    lfs f0, lbl_12_rodata_D98@l(r3)
    li r3, 0x0
    stw r0, 0x80(r1)
    lfd f2, lbl_12_rodata_D60@l(r4)
    lfd f1, 0x80(r1)
    fsubs f1, f1, f2
    fmadds f0, f1, f0, f30
    stfs f0, 0xc4(r31)
    bl fn_80015AFC
    subi r3, r3, 0x80
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    lis r4, lbl_12_rodata_D60@ha
    stw r3, 0x7c(r1)
    lis r3, lbl_12_rodata_D98@ha
    lfd f2, lbl_12_rodata_D60@l(r4)
    stw r0, 0x78(r1)
    lfs f0, lbl_12_rodata_D98@l(r3)
    lfd f1, 0x78(r1)
    fsubs f1, f1, f2
    fmadds f0, f1, f0, f31
    stfs f0, 0xc8(r31)
    b L_00024560
    L_00024554:
    stfs f0, 0xc0(r31)
    stfs f0, 0xc4(r31)
    stfs f0, 0xc8(r31)
    L_00024560:
    li r3, 0x0
    bl fn_80015AFC
    subi r0, r3, 0x80
    li r3, 0x0
    slwi r0, r0, 1
    sth r0, 0xfc(r31)
    bl fn_80015AFC
    subi r0, r3, 0x80
    li r3, 0x0
    slwi r0, r0, 1
    sth r0, 0xfe(r31)
    bl fn_80015AFC
    subi r0, r3, 0x80
    slwi r0, r0, 1
    sth r0, 0x100(r31)
    L_0002459C:
    lha r3, 0x1bc(r26)
    bl fn_80067B58
    lha r3, 0x1c8(r26)
    addi r0, r3, 0x1
    sth r0, 0x1c8(r26)
    L_000245B0:
    lwz r4, 0x1d4(r26)
    cmpwi r4, 0x0
    ble L_000245E0
    lis r3, lbl_80385AFC@ha
    lwz r0, lbl_80385AFC@l(r3)
    subf r0, r0, r4
    stw r0, 0x1d4(r26)
    lwz r0, 0x1d4(r26)
    cmpwi r0, 0x0
    bgt L_000245E0
    li r0, 0x0
    stw r0, 0x1d4(r26)
    L_000245E0:
    lis r3, lbl_80385AFC@ha
    lwz r5, 0x1d0(r26)
    addi r4, r3, lbl_80385AFC@l
    mr r3, r26
    lwz r0, 0x0(r4)
    add r0, r5, r0
    stw r0, 0x1d0(r26)
    bl fn_8001FDE0
    lha r0, 0x174(r25)
    cmpwi r0, 0xd
    bne L_0002461C
    lis r3, lbl_802B2900@ha
    mr r4, r26
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    L_0002461C:
    psq_l f31, 0xd8(r1), 0, 0
    lfd f31, 0xd0(r1)
    psq_l f30, 0xc8(r1), 0, 0
    lfd f30, 0xc0(r1)
    psq_l f29, 0xb8(r1), 0, 0
    lfd f29, 0xb0(r1)
    lmw r25, 0x94(r1)
    lwz r0, 0xe4(r1)
    mtlr r0
    addi r1, r1, 0xe0
    blr
}
