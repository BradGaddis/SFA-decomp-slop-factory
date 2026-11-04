#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 jumptable_15_data_1EC[];
extern u8 lbl_15_data_44[];
extern u8 lbl_15_data_80[];
extern u8 lbl_15_rodata_108[];
extern u8 lbl_15_rodata_120[];
extern u8 lbl_15_rodata_128[];
extern u8 lbl_15_rodata_12C[];
extern u8 lbl_15_rodata_130[];
extern u8 lbl_15_rodata_174[];
extern u8 lbl_15_rodata_18C[];
extern u8 lbl_15_rodata_190[];
extern u8 lbl_15_rodata_198[];
extern u8 lbl_15_rodata_1A0[];
extern u8 lbl_15_rodata_1A4[];
extern u8 lbl_15_rodata_1A8[];
extern u8 lbl_15_rodata_1AC[];
extern u8 lbl_15_rodata_1B0[];
extern u8 lbl_15_rodata_C0[];
extern u8 lbl_15_rodata_E0[];
extern u8 lbl_15_rodata_EC[];
extern u8 lbl_15_rodata_F8[];
extern u8 lbl_80230734[];
extern u8 lbl_80385AA8[];
extern u8 lbl_80385AFC[];
extern u8 lbl_80385B00[];
extern u8 lbl_80385B08[];
extern void fn_8001FDE0(void);
extern void fn_8003BF68(void);
extern void fn_8003C180(void);
extern void fn_8003C9A4(void);
extern void fn_8005E0F0(void);
extern void fn_8005E394(void);
extern void fn_8005E430(void);
extern void fn_80091020(void);
extern void fn_800911D4(void);
extern void fn_800940CC(void);
extern void fn_80094654(void);
extern void fn_80094B80(void);
extern void fn_80094D18(void);
extern void fn_800D32DC(void);
extern void fn_8015EFD0(void);
extern void fn_8015F068(void);
extern void fn_8015F1BC(void);
extern void fn_801F6038(void);

asm void fn_15_2D18(void) {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stfd f31, 0x60(r1)
    psq_st f31, 0x68(r1), 0, 0
    stfd f30, 0x50(r1)
    psq_st f30, 0x58(r1), 0, 0
    stfd f29, 0x40(r1)
    psq_st f29, 0x48(r1), 0, 0
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    stw r29, 0x34(r1)
    lbz r0, 0x16c(r3)
    mr r30, r3
    lwz r31, 0x10(r3)
    cmplwi r0, 0x0
    beq L_00002D70
    lis r3, lbl_15_rodata_EC@ha
    li r0, 0x0
    lfs f0, lbl_15_rodata_EC@l(r3)
    stfs f0, 0xe8(r30)
    stb r0, 0x16c(r30)
    L_00002D70:
    mr r3, r30
    bl fn_8001FDE0
    lwz r0, 0xc4(r31)
    lwz r3, 0x104(r30)
    cmpw r3, r0
    beq L_00002E28
    clrlwi r0, r0, 17
    lis r5, lbl_15_data_44@ha
    stw r0, 0x104(r30)
    lis r3, lbl_15_rodata_18C@ha
    addi r4, r3, lbl_15_rodata_18C@l
    addi r5, r5, lbl_15_data_44@l
    lwz r0, 0x104(r30)
    addi r3, r30, 0x138
    lfs f1, 0x0(r4)
    mulli r0, r0, 0x6
    add r4, r5, r0
    lha r4, 0x2(r4)
    bl fn_8005E394
    lwz r0, 0x104(r30)
    lis r5, lbl_15_data_44@ha
    lis r4, lbl_15_rodata_108@ha
    addi r3, r30, 0x108
    mulli r0, r0, 0x6
    addi r5, r5, lbl_15_data_44@l
    lfs f1, lbl_15_rodata_108@l(r4)
    lhax r4, r5, r0
    bl fn_80094B80
    lwz r0, 0x104(r30)
    lis r3, lbl_15_data_80@ha
    addi r3, r3, lbl_15_data_80@l
    stw r0, 0xc4(r31)
    lwz r0, 0x104(r30)
    slwi r0, r0, 1
    lhax r3, r3, r0
    extsh. r0, r3
    blt L_00002EC4
    lis r5, lbl_15_rodata_EC@ha
    lis r4, lbl_15_rodata_C0@ha
    lfs f1, lbl_15_rodata_EC@l(r5)
    li r5, 0x0
    lfs f2, lbl_15_rodata_C0@l(r4)
    addi r4, r30, 0x80
    li r6, 0x0
    bl fn_800911D4
    b L_00002EC4
    L_00002E28:
    lbz r0, 0x128(r30)
    extsb. r0, r0
    beq L_00002EC4
    mulli r0, r3, 0x6
    lis r4, lbl_15_data_44@ha
    addi r3, r30, 0x138
    addi r5, r4, lbl_15_data_44@l
    add r4, r5, r0
    lha r0, 0x4(r4)
    stw r0, 0x104(r30)
    lwz r0, 0x104(r30)
    mulli r0, r0, 0x6
    add r4, r5, r0
    lha r4, 0x2(r4)
    bl fn_8005E430
    lwz r0, 0x104(r30)
    lis r3, lbl_15_data_44@ha
    addi r4, r3, lbl_15_data_44@l
    addi r3, r30, 0x108
    mulli r0, r0, 0x6
    lhax r4, r4, r0
    bl fn_80094D18
    lwz r0, 0x104(r30)
    lis r3, lbl_15_data_80@ha
    addi r3, r3, lbl_15_data_80@l
    stw r0, 0xc4(r31)
    lwz r0, 0x104(r30)
    slwi r0, r0, 1
    lhax r3, r3, r0
    extsh. r0, r3
    blt L_00002EC4
    lis r5, lbl_15_rodata_EC@ha
    lis r4, lbl_15_rodata_C0@ha
    lfs f1, lbl_15_rodata_EC@l(r5)
    li r5, 0x0
    lfs f2, lbl_15_rodata_C0@l(r4)
    addi r4, r30, 0x80
    li r6, 0x0
    bl fn_800911D4
    L_00002EC4:
    lis r4, lbl_80385B00@ha
    addi r3, r30, 0x138
    lfs f1, lbl_80385B00@l(r4)
    bl fn_8005E0F0
    lfs f0, 0x148(r30)
    lis r3, lbl_80230734+0x128@ha
    addi r5, r3, lbl_80230734+0x128@l
    addi r4, r30, 0x108
    stfs f0, 0x80(r30)
    lfs f0, 0x14c(r30)
    stfs f0, 0x84(r30)
    lfs f0, 0x150(r30)
    stfs f0, 0x88(r30)
    lwz r3, 0x134(r30)
    bl fn_800940CC
    lfs f1, 0x12c(r30)
    addi r3, r30, 0x108
    bl fn_80094654
    lbz r0, 0x127(r31)
    cmplwi r0, 0x0
    bne L_0000314C
    lis r3, lbl_80385AFC@ha
    lbz r0, 0x12a(r31)
    addi r3, r3, lbl_80385AFC@l
    lwz r3, 0x0(r3)
    cmplwi r0, 0x0
    slwi r0, r3, 7
    srawi r29, r0, 8
    beq L_000030F4
    lfs f3, 0x70(r30)
    lfs f2, 0xd0(r31)
    lfs f1, 0x78(r30)
    lfs f0, 0xd8(r31)
    fsubs f31, f3, f2
    lfs f2, 0x74(r30)
    fsubs f29, f1, f0
    lfs f0, 0xd4(r31)
    fneg f1, f31
    fsubs f30, f2, f0
    fmr f2, f29
    bl fn_8015F1BC
    extsh r4, r3
    lwz r0, 0x94(r30)
    srwi r3, r4, 31
    add r3, r3, r4
    extsh r0, r0
    srawi r3, r3, 1
    subf r0, r0, r3
    extsh r31, r0
    mr r3, r31
    bl fn_801F6038
    cmpw r3, r29
    ble L_00002FBC
    extsh. r0, r31
    ble L_00002FB0
    lwz r0, 0x94(r30)
    add r0, r0, r29
    stw r0, 0x94(r30)
    b L_00002FBC
    L_00002FB0:
    lwz r0, 0x94(r30)
    subf r0, r29, r0
    stw r0, 0x94(r30)
    L_00002FBC:
    fmuls f1, f29, f29
    lis r3, lbl_15_rodata_C0@ha
    lfs f0, lbl_15_rodata_C0@l(r3)
    fmadds f2, f31, f31, f1
    fcmpo cr0, f2, f0
    ble L_00003024
    frsqrte f1, f2
    lis r4, lbl_15_rodata_190@ha
    lis r3, lbl_15_rodata_198@ha
    lfd f4, lbl_15_rodata_190@l(r4)
    lfd f3, lbl_15_rodata_198@l(r3)
    fmul f0, f1, f1
    fmul f1, f4, f1
    fnmsub f0, f2, f0, f3
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f4, f1
    fnmsub f0, f2, f0, f3
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f4, f1
    fnmsub f0, f2, f0, f3
    fmul f0, f1, f0
    fmul f2, f2, f0
    frsp f2, f2
    b L_000030A0
    L_00003024:
    bge L_00003034
    lis r3, lbl_80385AA8@ha
    lfs f2, lbl_80385AA8@l(r3)
    b L_000030A0
    L_00003034:
    stfs f2, 0x8(r1)
    lis r0, 0x7f80
    lwz r4, 0x8(r1)
    rlwinm r3, r4, 0, 1, 8
    cmpw r3, r0
    beq L_0000305C
    bge L_0000308C
    cmpwi r3, 0x0
    beq L_00003074
    b L_0000308C
    L_0000305C:
    clrlwi. r0, r4, 9
    beq L_0000306C
    li r0, 0x1
    b L_00003090
    L_0000306C:
    li r0, 0x2
    b L_00003090
    L_00003074:
    clrlwi. r0, r4, 9
    beq L_00003084
    li r0, 0x5
    b L_00003090
    L_00003084:
    li r0, 0x3
    b L_00003090
    L_0000308C:
    li r0, 0x4
    L_00003090:
    cmpwi r0, 0x1
    bne L_000030A0
    lis r3, lbl_80385AA8@ha
    lfs f2, lbl_80385AA8@l(r3)
    L_000030A0:
    fmr f1, f30
    bl fn_8015F1BC
    lwz r0, 0x90(r30)
    extsh r3, r3
    extsh r0, r0
    subf r0, r0, r3
    extsh r31, r0
    mr r3, r31
    bl fn_801F6038
    cmpw r3, r29
    ble L_00003850
    extsh. r0, r31
    ble L_000030E4
    lwz r0, 0x90(r30)
    add r0, r0, r29
    stw r0, 0x90(r30)
    b L_00003850
    L_000030E4:
    lwz r0, 0x90(r30)
    subf r0, r29, r0
    stw r0, 0x90(r30)
    b L_00003850
    L_000030F4:
    lwz r0, 0x90(r30)
    cmpw r0, r29
    blt L_00003108
    subf r0, r29, r0
    stw r0, 0x90(r30)
    L_00003108:
    lwz r0, 0x90(r30)
    neg r3, r29
    cmpw r0, r3
    bgt L_00003120
    add r0, r0, r29
    stw r0, 0x90(r30)
    L_00003120:
    lwz r0, 0x94(r30)
    cmpw r0, r29
    blt L_00003134
    subf r0, r29, r0
    stw r0, 0x94(r30)
    L_00003134:
    lwz r0, 0x94(r30)
    cmpw r0, r3
    bgt L_00003850
    add r0, r0, r29
    stw r0, 0x94(r30)
    b L_00003850
    L_0000314C:
    li r5, 0x0
    stb r5, 0x12a(r31)
    lbz r0, 0x16d(r30)
    cmplwi r0, 0x7
    bgt L_00003850
    lis r3, jumptable_15_data_1EC@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_15_data_1EC@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r0, 0x90(r30)
    lis r3, lbl_15_rodata_C0@ha
    lfs f0, lbl_15_rodata_C0@l(r3)
    stw r0, 0x18c(r30)
    lwz r0, 0x94(r30)
    stw r0, 0x190(r30)
    stfs f0, 0x168(r30)
    lbz r3, 0x16d(r30)
    addi r0, r3, 0x1
    stb r0, 0x16d(r30)
    b L_00003850
    lis r4, lbl_80385B08@ha
    lis r3, lbl_15_rodata_128@ha
    lfs f1, lbl_80385B08@l(r4)
    li r4, 0x0
    lfs f0, lbl_15_rodata_128@l(r3)
    li r5, 0x1
    lfs f2, 0x168(r30)
    fdivs f0, f1, f0
    fadds f0, f2, f0
    stfs f0, 0x168(r30)
    lwz r3, 0x18c(r30)
    lfs f1, 0x168(r30)
    bl fn_8003BF68
    stw r3, 0x90(r30)
    lis r0, 0x4330
    lis r4, lbl_15_rodata_E0@ha
    lis r3, lbl_15_rodata_C0@ha
    lwz r6, 0x190(r30)
    addi r5, r4, lbl_15_rodata_E0@l
    addi r4, r3, lbl_15_rodata_C0@l
    stw r0, 0x20(r1)
    xoris r0, r6, 0x8000
    lfd f1, 0x0(r5)
    stw r0, 0x24(r1)
    li r3, 0x1
    lfs f2, 0x0(r4)
    lfd f0, 0x20(r1)
    lfs f3, 0x168(r30)
    fsubs f1, f0, f1
    bl fn_8003C180
    fctiwz f1, f1
    lis r3, lbl_15_rodata_EC@ha
    lfs f0, lbl_15_rodata_EC@l(r3)
    stfd f1, 0x28(r1)
    lwz r0, 0x2c(r1)
    stw r0, 0x94(r30)
    lfs f1, 0x168(r30)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00003850
    lis r3, lbl_15_rodata_C0@ha
    li r0, 0x1
    lfs f0, lbl_15_rodata_C0@l(r3)
    stfs f0, 0x168(r30)
    stb r0, 0x16f(r30)
    lbz r3, 0x16d(r30)
    addi r0, r3, 0x1
    stb r0, 0x16d(r30)
    b L_00003850
    lis r4, lbl_80385B08@ha
    lis r3, lbl_15_rodata_F8@ha
    lfs f2, 0x168(r30)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_15_rodata_F8@l(r3)
    fadds f1, f2, f1
    stfs f1, 0x168(r30)
    lfs f1, 0x168(r30)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00003850
    stb r5, 0x16e(r30)
    lis r3, lbl_15_rodata_C0@ha
    li r0, 0x1
    lfs f0, lbl_15_rodata_C0@l(r3)
    stb r0, 0x170(r30)
    stfs f0, 0x168(r30)
    lbz r3, 0x16d(r30)
    addi r0, r3, 0x1
    stb r0, 0x16d(r30)
    b L_00003850
    lis r4, lbl_80385B08@ha
    lis r3, lbl_15_rodata_174@ha
    lfs f2, 0x168(r30)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_15_rodata_174@l(r3)
    fadds f1, f2, f1
    stfs f1, 0x168(r30)
    lfs f1, 0x168(r30)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00003850
    lfs f3, 0xd4(r31)
    lis r3, lbl_15_rodata_120@ha
    lfs f2, 0xd0(r31)
    fmuls f1, f3, f3
    lfs f0, lbl_15_rodata_120@l(r3)
    fmadds f1, f2, f2, f1
    fcmpo cr0, f1, f0
    bge L_00003320
    lis r4, 0x1
    li r3, 0x0
    subi r4, r4, 0x1
    bl fn_8003C9A4
    sth r3, 0x174(r30)
    b L_0000332C
    L_00003320:
    fneg f1, f3
    bl fn_8015F1BC
    sth r3, 0x174(r30)
    L_0000332C:
    lis r3, lbl_15_rodata_C0@ha
    lfs f0, lbl_15_rodata_C0@l(r3)
    stfs f0, 0x178(r30)
    lbz r3, 0x16d(r30)
    addi r0, r3, 0x1
    stb r0, 0x16d(r30)
    b L_00003850
    lis r3, lbl_80385B08@ha
    lis r4, lbl_15_rodata_1A0@ha
    addi r5, r3, lbl_80385B08@l
    lfs f0, lbl_15_rodata_1A0@l(r4)
    lfs f1, 0x0(r5)
    lis r3, lbl_15_rodata_EC@ha
    lfs f2, 0x178(r30)
    fdivs f0, f1, f0
    lfs f1, lbl_15_rodata_EC@l(r3)
    fadds f0, f2, f0
    stfs f0, 0x178(r30)
    lfs f0, 0x178(r30)
    fcmpo cr0, f0, f1
    ble L_00003384
    b L_00003388
    L_00003384:
    fmr f1, f0
    L_00003388:
    stfs f1, 0x178(r30)
    lha r3, 0x174(r30)
    bl fn_8015F068
    fmr f2, f1
    lis r3, lbl_15_rodata_C0@ha
    lfs f1, lbl_15_rodata_C0@l(r3)
    li r3, 0x1
    lfs f3, 0x178(r30)
    bl fn_8003C180
    lis r3, lbl_15_rodata_1A4@ha
    lfs f0, lbl_15_rodata_1A4@l(r3)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x28(r1)
    lwz r0, 0x2c(r1)
    stw r0, 0x90(r30)
    lha r3, 0x174(r30)
    bl fn_8015EFD0
    fmr f2, f1
    lis r3, lbl_15_rodata_C0@ha
    lfs f1, lbl_15_rodata_C0@l(r3)
    li r3, 0x1
    lfs f3, 0x178(r30)
    bl fn_8003C180
    lis r4, lbl_15_rodata_1A4@ha
    lis r3, lbl_15_rodata_EC@ha
    lfs f2, lbl_15_rodata_1A4@l(r4)
    lfs f0, lbl_15_rodata_EC@l(r3)
    fmuls f1, f2, f1
    fctiwz f1, f1
    stfd f1, 0x20(r1)
    lwz r0, 0x24(r1)
    stw r0, 0x94(r30)
    lfs f1, 0x178(r30)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00003850
    lha r6, 0x174(r30)
    lis r3, lbl_15_rodata_C0@ha
    addi r5, r3, lbl_15_rodata_C0@l
    lis r4, lbl_15_rodata_12C@ha
    addi r0, r6, 0x2000
    lis r3, lbl_15_rodata_1A8@ha
    sth r0, 0x172(r30)
    li r0, 0x0
    lfs f0, 0x0(r5)
    lfs f1, lbl_15_rodata_12C@l(r4)
    li r4, 0x0
    stfs f0, 0x178(r30)
    lfs f2, lbl_15_rodata_1A8@l(r3)
    addi r3, r1, 0x14
    stb r0, 0x170(r30)
    lbz r5, 0x16d(r30)
    addi r0, r5, 0x1
    stb r0, 0x16d(r30)
    lwz r0, 0x194(r30)
    mulli r5, r0, 0xb0
    addi r0, r5, 0x1a4
    add r6, r30, r0
    lwz r5, 0x0(r6)
    lwz r0, 0x4(r6)
    stw r5, 0x14(r1)
    stw r0, 0x18(r1)
    bl fn_800D32DC
    lwz r3, 0x194(r30)
    li r0, 0x1
    addi r3, r3, 0x1
    srwi r4, r3, 31
    clrlwi r3, r3, 31
    xor r3, r3, r4
    subf r3, r4, r3
    stw r3, 0x194(r30)
    stb r0, 0x147(r31)
    b L_00003850
    lis r3, lbl_80385B08@ha
    lis r4, lbl_15_rodata_130@ha
    addi r5, r3, lbl_80385B08@l
    lfs f0, lbl_15_rodata_130@l(r4)
    lfs f1, 0x0(r5)
    lis r3, lbl_15_rodata_EC@ha
    lfs f2, 0x178(r30)
    fdivs f0, f1, f0
    lfs f1, lbl_15_rodata_EC@l(r3)
    fadds f0, f2, f0
    stfs f0, 0x178(r30)
    lfs f0, 0x178(r30)
    fcmpo cr0, f0, f1
    ble L_000034EC
    b L_000034F0
    L_000034EC:
    fmr f1, f0
    L_000034F0:
    stfs f1, 0x178(r30)
    lha r3, 0x172(r30)
    bl fn_8015F068
    fmr f31, f1
    lha r3, 0x174(r30)
    bl fn_8015F068
    fmr f2, f31
    lfs f3, 0x178(r30)
    li r3, 0x1
    bl fn_8003C180
    lis r3, lbl_15_rodata_1A4@ha
    lfs f0, lbl_15_rodata_1A4@l(r3)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x28(r1)
    lwz r0, 0x2c(r1)
    stw r0, 0x90(r30)
    lha r3, 0x172(r30)
    bl fn_8015EFD0
    fmr f31, f1
    lha r3, 0x174(r30)
    bl fn_8015EFD0
    fmr f2, f31
    lfs f3, 0x178(r30)
    li r3, 0x1
    bl fn_8003C180
    lis r4, lbl_15_rodata_1A4@ha
    lis r3, lbl_15_rodata_EC@ha
    lfs f2, lbl_15_rodata_1A4@l(r4)
    lfs f0, lbl_15_rodata_EC@l(r3)
    fmuls f1, f2, f1
    fctiwz f1, f1
    stfd f1, 0x20(r1)
    lwz r0, 0x24(r1)
    stw r0, 0x94(r30)
    lfs f1, 0x178(r30)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00003850
    li r3, 0x0
    li r4, 0x2000
    bl fn_8003C9A4
    lha r5, 0x172(r30)
    lis r4, lbl_15_rodata_C0@ha
    lfs f0, lbl_15_rodata_C0@l(r4)
    li r0, 0x1
    add r3, r5, r3
    addi r3, r3, 0x7000
    sth r3, 0x174(r30)
    stfs f0, 0x178(r30)
    stb r0, 0x170(r30)
    lbz r3, 0x16d(r30)
    addi r0, r3, 0x1
    stb r0, 0x16d(r30)
    b L_00003850
    lis r3, lbl_80385B08@ha
    lis r4, lbl_15_rodata_1AC@ha
    addi r5, r3, lbl_80385B08@l
    lfs f0, lbl_15_rodata_1AC@l(r4)
    lfs f1, 0x0(r5)
    lis r3, lbl_15_rodata_EC@ha
    lfs f2, 0x178(r30)
    fdivs f0, f1, f0
    lfs f1, lbl_15_rodata_EC@l(r3)
    fadds f0, f2, f0
    stfs f0, 0x178(r30)
    lfs f0, 0x178(r30)
    fcmpo cr0, f0, f1
    ble L_00003608
    b L_0000360C
    L_00003608:
    fmr f1, f0
    L_0000360C:
    stfs f1, 0x178(r30)
    lha r3, 0x174(r30)
    bl fn_8015F068
    fmr f31, f1
    lha r3, 0x172(r30)
    bl fn_8015F068
    fmr f2, f31
    lfs f3, 0x178(r30)
    li r3, 0x0
    bl fn_8003C180
    lis r3, lbl_15_rodata_1A4@ha
    lfs f0, lbl_15_rodata_1A4@l(r3)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x28(r1)
    lwz r0, 0x2c(r1)
    stw r0, 0x90(r30)
    lha r3, 0x174(r30)
    bl fn_8015EFD0
    fmr f31, f1
    lha r3, 0x172(r30)
    bl fn_8015EFD0
    fmr f2, f31
    lfs f3, 0x178(r30)
    li r3, 0x0
    bl fn_8003C180
    lis r4, lbl_15_rodata_1A4@ha
    lis r3, lbl_15_rodata_EC@ha
    lfs f2, lbl_15_rodata_1A4@l(r4)
    lfs f0, lbl_15_rodata_EC@l(r3)
    fmuls f1, f2, f1
    fctiwz f1, f1
    stfd f1, 0x20(r1)
    lwz r0, 0x24(r1)
    stw r0, 0x94(r30)
    lfs f1, 0x178(r30)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00003850
    lha r6, 0x174(r30)
    lis r3, lbl_15_rodata_C0@ha
    addi r5, r3, lbl_15_rodata_C0@l
    lis r4, lbl_15_rodata_12C@ha
    addi r0, r6, 0x2000
    lis r3, lbl_15_rodata_1A8@ha
    sth r0, 0x172(r30)
    li r0, 0x0
    lfs f0, 0x0(r5)
    lfs f1, lbl_15_rodata_12C@l(r4)
    li r4, 0x0
    stfs f0, 0x178(r30)
    lfs f2, lbl_15_rodata_1A8@l(r3)
    addi r3, r1, 0xc
    stb r0, 0x170(r30)
    lbz r5, 0x16e(r30)
    addi r0, r5, 0x1
    stb r0, 0x16e(r30)
    lwz r0, 0x194(r30)
    mulli r5, r0, 0xb0
    addi r0, r5, 0x1a4
    add r6, r30, r0
    lwz r5, 0x0(r6)
    lwz r0, 0x4(r6)
    stw r5, 0xc(r1)
    stw r0, 0x10(r1)
    bl fn_800D32DC
    lwz r3, 0x194(r30)
    addi r0, r3, 0x1
    srwi r3, r0, 31
    clrlwi r0, r0, 31
    xor r0, r0, r3
    subf r0, r3, r0
    stw r0, 0x194(r30)
    lbz r0, 0x16e(r30)
    cmplwi r0, 0x4
    bge L_00003748
    lbz r0, 0x12b(r31)
    cmplwi r0, 0x0
    beq L_00003760
    L_00003748:
    li r0, 0x2
    stb r0, 0x16f(r30)
    lbz r3, 0x16d(r30)
    addi r0, r3, 0x1
    stb r0, 0x16d(r30)
    b L_00003850
    L_00003760:
    lbz r3, 0x16d(r30)
    subi r0, r3, 0x1
    stb r0, 0x16d(r30)
    b L_00003850
    lis r3, lbl_80385B08@ha
    lis r4, lbl_15_rodata_130@ha
    addi r5, r3, lbl_80385B08@l
    lfs f0, lbl_15_rodata_130@l(r4)
    lfs f1, 0x0(r5)
    lis r3, lbl_15_rodata_EC@ha
    lfs f2, 0x178(r30)
    fdivs f0, f1, f0
    lfs f1, lbl_15_rodata_EC@l(r3)
    fadds f0, f2, f0
    stfs f0, 0x178(r30)
    lfs f0, 0x178(r30)
    fcmpo cr0, f0, f1
    ble L_000037AC
    b L_000037B0
    L_000037AC:
    fmr f1, f0
    L_000037B0:
    stfs f1, 0x178(r30)
    lha r3, 0x174(r30)
    bl fn_8015F068
    lis r3, lbl_15_rodata_C0@ha
    lfs f3, 0x178(r30)
    addi r4, r3, lbl_15_rodata_C0@l
    li r3, 0x1
    lfs f2, 0x0(r4)
    bl fn_8003C180
    lis r3, lbl_15_rodata_1A4@ha
    lfs f0, lbl_15_rodata_1A4@l(r3)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x28(r1)
    lwz r0, 0x2c(r1)
    stw r0, 0x90(r30)
    lha r3, 0x174(r30)
    bl fn_8015EFD0
    lis r3, lbl_15_rodata_C0@ha
    lfs f3, 0x178(r30)
    addi r4, r3, lbl_15_rodata_C0@l
    li r3, 0x1
    lfs f2, 0x0(r4)
    bl fn_8003C180
    lis r4, lbl_15_rodata_1A4@ha
    lis r3, lbl_15_rodata_EC@ha
    lfs f2, lbl_15_rodata_1A4@l(r4)
    lfs f0, lbl_15_rodata_EC@l(r3)
    fmuls f1, f2, f1
    fctiwz f1, f1
    stfd f1, 0x20(r1)
    lwz r0, 0x24(r1)
    stw r0, 0x94(r30)
    lfs f1, 0x178(r30)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00003850
    li r0, 0x0
    stb r0, 0x16d(r30)
    stb r0, 0x127(r31)
    L_00003850:
    lbz r0, 0x170(r30)
    cmplwi r0, 0x0
    beq L_00003890
    lha r0, 0x17c(r30)
    cmpwi r0, 0x0
    bge L_000038AC
    lis r3, lbl_15_rodata_EC@ha
    mr r6, r30
    lfs f1, lbl_15_rodata_EC@l(r3)
    addi r4, r30, 0x180
    li r3, 0x54
    li r5, 0x0
    fmr f2, f1
    bl fn_800911D4
    sth r3, 0x17c(r30)
    b L_000038AC
    L_00003890:
    lha r3, 0x17c(r30)
    extsh. r0, r3
    blt L_000038AC
    lis r4, lbl_15_rodata_1B0@ha
    lfs f1, lbl_15_rodata_1B0@l(r4)
    bl fn_80091020
    sth r3, 0x17c(r30)
    L_000038AC:
    psq_l f31, 0x68(r1), 0, 0
    lfd f31, 0x60(r1)
    psq_l f30, 0x58(r1), 0, 0
    lfd f30, 0x50(r1)
    psq_l f29, 0x48(r1), 0, 0
    lfd f29, 0x40(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    lwz r0, 0x74(r1)
    lwz r29, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}
