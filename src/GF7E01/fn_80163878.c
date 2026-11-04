#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 s10y_d_lbl_80215D18[];
extern u8 s10y_d_lbl_802FA0B0[];
extern u8 s10y_d_lbl_802FA0F0[];
extern u8 s10y_d_lbl_802FA1F0[];
extern u8 s10y_d_lbl_802FA2B0[];
extern u8 s10y_d_lbl_802FA380[];
extern u8 s10y_d_lbl_802FA3C0[];
extern u8 s10y_d_lbl_802FA400[];
extern u8 s10y_d_lbl_80385938[];
extern u8 s10y_d_lbl_80385940[];
extern u8 s10y_d_lbl_80385944[];
extern u8 s10y_d_lbl_80385948[];
extern u8 s10y_d_lbl_8038594C[];
extern u8 s10y_d_lbl_803868F0[];
extern u8 s10y_d_lbl_803868F4[];
extern u8 s10y_d_lbl_80386944[];
extern u8 s10y_d_lbl_80386A68[];
extern u8 s10y_d_lbl_80386A6C[];
extern u8 s10y_d_lbl_8038AC60[];
extern u8 s10y_d_lbl_8038AC64[];
extern u8 s10y_d_lbl_8038AC68[];
extern u8 s10y_d_lbl_8038AC6C[];
extern u8 s10y_d_lbl_8038AC70[];
extern u8 s10y_d_lbl_8038AC78[];
extern void DCFlushRange(void);
extern void fn_8015CD34(void);
extern void fn_8015CD98(void);
extern void fn_8015CE60(void);
extern void fn_8015D214(void);
extern void fn_8015D25C(void);
extern void fn_8015DCC8(void);
extern void fn_8015DD34(void);
extern void fn_801624D4(void);
extern void fn_8016265C(void);
extern void fn_801651D0(void);
extern void fn_801656FC(void);
extern void fn_80165798(void);
extern void fn_801695A4(void);
extern void fn_80169BE8(void);
extern void fn_80169C44(void);
extern void fn_8017528C(void);
extern void fn_80175298(void);
extern void fn_80176834(void);
extern void fn_80176990(void);
extern void fn_80176A14(void);
extern void fn_80176B70(void);
extern void fn_80176BF0(void);
extern void fn_80181810(void);
extern void fn_80181854(void);
extern void fn_801818A4(void);
extern void fn_80182178(void);
extern void fn_8018507C(void);
extern void fn_801884DC(void);
extern void fn_8018898C(void);
extern void fn_80188B60(void);
extern void fn_80189934(void);
extern void fn_80189950(void);
extern void fn_801EFB1C(void);
extern void fn_801F75F0(void);
extern void memcpy(void);

asm void fn_80163878(void) {
    nofralloc
    stwu r1, -0x100(r1)
    mflr r0
    stw r0, 0x104(r1)
    stfd f31, 0xf0(r1)
    psq_st f31, 0xf8(r1), 0, 0
    stfd f30, 0xe0(r1)
    psq_st f30, 0xe8(r1), 0, 0
    stfd f29, 0xd0(r1)
    psq_st f29, 0xd8(r1), 0, 0
    stmw r20, 0xa0(r1)
    lbz r0, 0x8(r3)
    fmr f29, f1
    fmr f30, f2
    mr r20, r3
    cmplwi r0, 0x4
    mr r21, r4
    mr r26, r5
    bge L_801638D0
    lwz r0, 0xc(r20)
    cmplwi r0, 0x0
    beq L_801638D0
    mr r20, r0
    L_801638D0:
    lis r3, s10y_d_lbl_802FA0B0@ha
    lfs f1, s10y_d_lbl_8038AC60@l(r0)
    lfsu f0, s10y_d_lbl_802FA0B0@l(r3)
    fcmpu cr0, f0, f1
    bne L_80163970
    lfs f0, 0x4(r3)
    fcmpu cr0, f0, f1
    bne L_80163970
    lfs f0, 0x8(r3)
    fcmpu cr0, f0, f1
    bne L_80163970
    lfs f0, 0xc(r3)
    fcmpu cr0, f0, f1
    bne L_80163970
    lfs f0, 0x10(r3)
    fcmpu cr0, f0, f1
    bne L_80163970
    lfs f0, 0x14(r3)
    fcmpu cr0, f0, f1
    bne L_80163970
    lfs f0, 0x18(r3)
    fcmpu cr0, f0, f1
    bne L_80163970
    lfs f0, 0x1c(r3)
    fcmpu cr0, f0, f1
    bne L_80163970
    lfs f0, 0x20(r3)
    fcmpu cr0, f0, f1
    bne L_80163970
    lfs f0, 0x24(r3)
    fcmpu cr0, f0, f1
    bne L_80163970
    lfs f0, 0x28(r3)
    fcmpu cr0, f0, f1
    bne L_80163970
    lfs f0, 0x2c(r3)
    fcmpu cr0, f0, f1
    bne L_80163970
    li r0, -0x1
    b L_801639D4
    L_80163970:
    lis r3, s10y_d_lbl_802FA2B0@ha
    lis r4, s10y_d_lbl_802FA0B0@ha
    lis r5, s10y_d_lbl_802FA3C0@ha
    addi r3, r3, s10y_d_lbl_802FA2B0@l
    addi r4, r4, s10y_d_lbl_802FA0B0@l
    addi r5, r5, s10y_d_lbl_802FA3C0@l
    bl fn_8015CE60
    bl fn_8015CD34
    lis r3, s10y_d_lbl_802FA3C0@ha
    addi r3, r3, s10y_d_lbl_802FA3C0@l
    bl fn_8015D214
    bl fn_8015DD34
    bl fn_8015DCC8
    lis r3, s10y_d_lbl_802FA400@ha
    addi r3, r3, s10y_d_lbl_802FA400@l
    bl fn_8015D25C
    bl fn_8015CD98
    lis r3, s10y_d_lbl_802FA0F0@ha
    lis r4, s10y_d_lbl_802FA3C0@ha
    lis r5, s10y_d_lbl_802FA380@ha
    addi r3, r3, s10y_d_lbl_802FA0F0@l
    addi r4, r4, s10y_d_lbl_802FA3C0@l
    addi r5, r5, s10y_d_lbl_802FA380@l
    bl fn_8015CE60
    li r0, 0x0
    L_801639D4:
    cmpwi r0, 0x0
    bne L_80164158
    lis r5, s10y_d_lbl_802FA3C0@ha
    lis r4, s10y_d_lbl_802FA380@ha
    lis r3, s10y_d_lbl_802FA1F0@ha
    lhz r25, 0xa(r20)
    addi r30, r20, 0x20
    addi r28, r21, 0x20
    addi r29, r5, s10y_d_lbl_802FA3C0@l
    addi r31, r4, s10y_d_lbl_802FA380@l
    addi r24, r3, s10y_d_lbl_802FA1F0@l
    addi r23, r1, 0x50
    li r27, 0x0
    b L_80164130
    L_80163A0C:
    lfs f0, 0x18(r29)
    lfs f1, 0x4(r30)
    lwz r0, s10y_d_lbl_80385938@l(r0)
    fmuls f0, f0, f1
    lfs f3, 0x8(r29)
    lfs f2, 0x0(r30)
    cmplwi r0, 0x1
    lfs f4, 0x28(r29)
    fmadds f0, f3, f2, f0
    lfs f3, 0x8(r30)
    lfs f5, 0x38(r29)
    fmadds f0, f4, f3, f0
    fadds f31, f5, f0
    bne L_80163A64
    lfs f1, 0xc(r30)
    lfs f0, s10y_d_lbl_8038AC60@l(r0)
    fsubs f1, f31, f1
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_80163B7C
    li r0, 0x1
    b L_80163B80
    L_80163A64:
    cmplwi r0, 0x2
    bne L_80163B7C
    lfs f0, 0xc(r30)
    lfs f4, s10y_d_lbl_803868F4@l(r0)
    fsubs f5, f31, f0
    fcmpo cr0, f5, f4
    cror eq, gt, eq
    bne L_80163A8C
    li r0, 0x1
    b L_80163B80
    L_80163A8C:
    fadds f5, f31, f0
    lfs f4, s10y_d_lbl_803868F0@l(r0)
    fcmpo cr0, f5, f4
    cror eq, lt, eq
    bne L_80163AA8
    li r0, 0x1
    b L_80163B80
    L_80163AA8:
    lfs f4, 0x10(r31)
    lis r3, s10y_d_lbl_802FA380@ha
    lfs f5, s10y_d_lbl_802FA380@l(r3)
    fmuls f4, f4, f1
    lfs f6, 0x20(r31)
    lfs f7, 0x30(r31)
    fmadds f4, f5, f2, f4
    fmadds f4, f6, f3, f4
    fadds f4, f7, f4
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne L_80163AE0
    li r0, 0x1
    b L_80163B80
    L_80163AE0:
    lfs f4, 0x18(r31)
    lfs f5, 0x8(r31)
    fmuls f4, f4, f1
    lfs f6, 0x28(r31)
    lfs f7, 0x38(r31)
    fmadds f4, f5, f2, f4
    fmadds f4, f6, f3, f4
    fadds f4, f7, f4
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne L_80163B14
    li r0, 0x1
    b L_80163B80
    L_80163B14:
    lfs f4, 0x14(r31)
    lfs f5, 0x4(r31)
    fmuls f4, f4, f1
    lfs f6, 0x24(r31)
    lfs f7, 0x34(r31)
    fmadds f4, f5, f2, f4
    fmadds f4, f6, f3, f4
    fadds f4, f7, f4
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne L_80163B48
    li r0, 0x1
    b L_80163B80
    L_80163B48:
    lfs f4, 0x1c(r31)
    lfs f5, 0xc(r31)
    fmuls f1, f4, f1
    lfs f4, 0x2c(r31)
    lfs f6, 0x3c(r31)
    fmadds f1, f5, f2, f1
    fmadds f1, f4, f3, f1
    fadds f1, f6, f1
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_80163B7C
    li r0, 0x1
    b L_80163B80
    L_80163B7C:
    li r0, 0x0
    L_80163B80:
    cmplwi r0, 0x0
    bne L_80164124
    fmr f1, f29
    mr r3, r30
    mr r4, r28
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl fn_80165798
    lbz r20, 0x1b(r30)
    lwz r21, 0x20(r30)
    b L_80163C30
    L_80163BAC:
    lwz r0, 0x0(r21)
    rlwinm r0, r0, 0, 4, 23
    cmpwi r0, 0x300
    beq L_80163BD8
    bge L_80163BCC
    cmpwi r0, 0x200
    beq L_80163BD8
    b L_80163C28
    L_80163BCC:
    cmpwi r0, 0x500
    beq L_80163BD8
    b L_80163C28
    L_80163BD8:
    lbz r0, 0x19(r21)
    lwz r4, 0x1c(r30)
    slwi r3, r0, 3
    lhz r0, 0x64(r30)
    add r22, r4, r3
    sth r0, 0x4(r22)
    bl fn_8017528C
    stw r3, 0x0(r22)
    lbz r0, 0x6(r22)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lhz r0, 0x4(r22)
    clrlwi r4, r3, 16
    lbz r3, 0x7(r22)
    mullw r4, r0, r4
    lwz r0, 0x0(r22)
    mullw r3, r3, r4
    add r3, r0, r3
    bl fn_80175298
    bl fn_801818A4
    L_80163C28:
    subi r20, r20, 0x1
    addi r21, r21, 0x20
    L_80163C30:
    cmpwi r20, 0x0
    bne L_80163BAC
    bl fn_8017528C
    stw r3, 0x40(r1)
    bl fn_80189934
    lfs f1, 0x3c(r24)
    lfs f0, s10y_d_lbl_8038AC60@l(r0)
    fcmpu cr0, f1, f0
    beq L_80163C68
    lis r3, s10y_d_lbl_802FA1F0@ha
    li r4, 0x1
    addi r3, r3, s10y_d_lbl_802FA1F0@l
    bl fn_801884DC
    b L_80163D28
    L_80163C68:
    lwz r0, 0x10(r30)
    clrrwi. r0, r0, 28
    beq L_80163CD0
    lis r4, s10y_d_lbl_802FA1F0@ha
    addi r3, r1, 0x58
    addi r4, r4, s10y_d_lbl_802FA1F0@l
    li r5, 0x40
    bl memcpy
    lwz r4, 0x10(r30)
    lis r0, 0x4330
    lfs f3, 0x84(r1)
    addi r3, r1, 0x58
    srwi r4, r4, 28
    stw r0, 0x98(r1)
    fneg f2, f3
    lfs f4, s10y_d_lbl_8038AC64@l(r0)
    stw r4, 0x9c(r1)
    li r4, 0x0
    lfd f1, s10y_d_lbl_8038AC78@l(r0)
    lfd f0, 0x98(r1)
    fmuls f2, f4, f2
    fsubs f0, f0, f1
    fnmsubs f0, f2, f0, f3
    stfs f0, 0x84(r1)
    bl fn_801884DC
    b L_80163D28
    L_80163CD0:
    cmplwi r26, 0x2
    bne L_80163D18
    lis r4, s10y_d_lbl_802FA1F0@ha
    addi r3, r1, 0x58
    addi r4, r4, s10y_d_lbl_802FA1F0@l
    li r5, 0x40
    bl memcpy
    lfs f1, 0x84(r1)
    addi r3, r1, 0x58
    lfs f2, s10y_d_lbl_8038AC64@l(r0)
    li r4, 0x0
    fneg f0, f1
    lfs f3, s10y_d_lbl_8038AC68@l(r0)
    fmuls f0, f2, f0
    fnmsubs f0, f3, f0, f1
    stfs f0, 0x84(r1)
    bl fn_801884DC
    b L_80163D28
    L_80163D18:
    lis r3, s10y_d_lbl_802FA1F0@ha
    li r4, 0x0
    addi r3, r3, s10y_d_lbl_802FA1F0@l
    bl fn_801884DC
    L_80163D28:
    mr r3, r30
    bl fn_801695A4
    bl fn_8016265C
    lis r3, s10y_d_lbl_802FA3C0@ha
    li r4, 0x0
    addi r3, r3, s10y_d_lbl_802FA3C0@l
    bl fn_8018898C
    lis r3, s10y_d_lbl_802FA400@ha
    li r4, 0x0
    addi r3, r3, s10y_d_lbl_802FA400@l
    bl fn_80188B60
    lwz r0, s10y_d_lbl_80386A6C@l(r0)
    cmplwi r0, 0x0
    beq L_80163D74
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl fn_8018507C
    b L_80163D88
    L_80163D74:
    lwz r0, s10y_d_lbl_8038594C@l(r0)
    li r3, 0x1
    li r4, 0x3
    clrlwi r5, r0, 24
    bl fn_8018507C
    L_80163D88:
    lwz r3, s10y_d_lbl_80385940@l(r0)
    lwz r4, s10y_d_lbl_80385944@l(r0)
    lwz r0, s10y_d_lbl_80385948@l(r0)
    clrlwi r3, r3, 24
    clrlwi r4, r4, 24
    clrlwi r5, r0, 24
    bl fn_80189950
    cmplwi r26, 0x0
    bne L_80163F20
    lbz r0, 0x19(r30)
    cmplwi r0, 0x0
    beq L_80163F20
    lfs f0, s10y_d_lbl_8038AC6C@l(r0)
    fcmpo cr0, f30, f0
    cror eq, gt, eq
    bne L_80163F20
    mr r3, r30
    bl fn_801624D4
    cmplwi r3, 0x0
    beq L_80163F20
    lbz r0, 0x66(r30)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lbz r0, 0x67(r30)
    lwz r4, 0xc(r1)
    mullw r0, r0, r3
    li r3, 0x9
    clrlwi r5, r0, 24
    bl fn_80182178
    lhz r0, 0x6c(r30)
    cmplwi r0, 0x0
    beq L_80163E2C
    lbz r0, 0x6e(r30)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lbz r0, 0x6f(r30)
    lwz r4, 0x8(r1)
    mullw r0, r0, r3
    li r3, 0xa
    clrlwi r5, r0, 24
    bl fn_80182178
    L_80163E2C:
    bl fn_801818A4
    bl fn_8017528C
    lwz r0, 0x40(r1)
    subf r0, r0, r3
    stw r0, 0x44(r1)
    lbz r0, 0x7f(r30)
    cmplwi r0, 0x0
    beq L_80163E58
    lbz r0, 0x18(r30)
    cmplwi r0, 0x2
    beq L_80163EF0
    L_80163E58:
    lbz r4, 0x1b(r30)
    cmplwi r4, 0x8
    ble L_80163E78
    lis r3, s10y_d_lbl_80215D18@ha
    addi r3, r3, s10y_d_lbl_80215D18@l
    crxor 6, 6, 6
    bl fn_801F75F0
    L_80163E74:
    b L_80163E74
    L_80163E78:
    li r0, 0x2
    li r4, 0x1000
    stb r0, 0x18(r30)
    lwz r3, 0x78(r30)
    bl fn_80181810
    mr r3, r30
    addi r4, r1, 0x20
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fn_801651D0
    lfs f0, 0x4c(r30)
    lfs f1, s10y_d_lbl_8038AC70@l(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    mr r4, r3
    mr r3, r30
    addi r5, r1, 0x20
    li r6, 0x0
    li r7, 0x0
    bl fn_80169C44
    bl fn_80181854
    sth r3, 0x7c(r30)
    li r0, 0x1
    stb r0, 0x7f(r30)
    lwz r3, 0x78(r30)
    lhz r4, 0x7c(r30)
    bl DCFlushRange
    L_80163EF0:
    lwz r0, 0x78(r30)
    li r20, 0x3
    li r21, 0x0
    li r22, 0x1
    stw r0, 0x48(r1)
    lhz r0, 0x7c(r30)
    stw r0, 0x4c(r1)
    lwz r0, 0x58(r30)
    stw r0, 0x50(r1)
    lwz r0, 0x5c(r30)
    stw r0, 0x54(r1)
    b L_80163FC8
    L_80163F20:
    li r0, 0x0
    mr r3, r30
    stb r0, 0x7f(r30)
    mr r5, r26
    addi r4, r1, 0x20
    addi r6, r1, 0x10
    lwz r7, 0xc(r1)
    lwz r8, 0x8(r1)
    bl fn_801651D0
    mr r21, r3
    cmplwi r21, 0x4
    beq L_80163F7C
    lfs f0, 0x4c(r30)
    lfs f1, s10y_d_lbl_8038AC70@l(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    mr r4, r3
    mr r3, r30
    mr r6, r21
    addi r5, r1, 0x20
    addi r7, r1, 0x10
    bl fn_80169C44
    L_80163F7C:
    bl fn_801818A4
    bl fn_8017528C
    lwz r0, 0x40(r1)
    subf r0, r0, r3
    mr r3, r23
    stw r0, 0x44(r1)
    lwz r0, 0x58(r30)
    stw r0, 0x48(r1)
    lwz r0, 0x5c(r30)
    stw r0, 0x4c(r1)
    bl fn_80169BE8
    cmplwi r3, 0x0
    stw r3, 0x54(r1)
    beq L_80163FC0
    li r20, 0x3
    li r22, 0x5
    b L_80163FC8
    L_80163FC0:
    li r20, 0x2
    li r22, 0x1
    L_80163FC8:
    cmpwi r21, 0x4
    beq L_80164124
    bge L_80163FF8
    cmpwi r21, 0x2
    bge L_80163FE0
    b L_80163FF8
    L_80163FE0:
    fneg f1, f31
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x40
    bl fn_80176A14
    b L_80164124
    L_80163FF8:
    lwz r0, s10y_d_lbl_80386A6C@l(r0)
    cmplwi r0, 0x0
    beq L_80164018
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x40
    bl fn_80176990
    b L_80164124
    L_80164018:
    lwz r0, s10y_d_lbl_80386A68@l(r0)
    cmpwi r0, 0x1
    beq L_801640BC
    bge L_80164034
    cmpwi r0, 0x0
    bge L_80164040
    b L_80164124
    L_80164034:
    cmpwi r0, 0x3
    bge L_80164124
    b L_801640D0
    L_80164040:
    lwz r0, 0x10(r30)
    rlwinm. r0, r0, 0, 28, 28
    beq L_80164060
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x40
    bl fn_80176990
    b L_80164124
    L_80164060:
    lfs f0, 0x4c(r30)
    lfs f1, s10y_d_lbl_8038AC70@l(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    cmplwi r3, 0xff
    blt L_8016408C
    lwz r3, 0x20(r30)
    lbz r0, 0x1e(r3)
    cmplwi r0, 0xf
    bgt L_801640A4
    L_8016408C:
    fneg f1, f31
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x40
    bl fn_80176A14
    b L_80164124
    L_801640A4:
    fneg f1, f31
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x40
    bl fn_80176834
    b L_80164124
    L_801640BC:
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x40
    bl fn_80176990
    b L_80164124
    L_801640D0:
    lfs f0, 0x4c(r30)
    lfs f1, s10y_d_lbl_8038AC70@l(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    cmplwi r3, 0xff
    blt L_801640FC
    lwz r3, 0x20(r30)
    lbz r0, 0x1e(r3)
    cmplwi r0, 0xf
    bgt L_80164110
    L_801640FC:
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x40
    bl fn_80176B70
    b L_80164124
    L_80164110:
    lfs f1, s10y_d_lbl_80386944@l(r0)
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x40
    bl fn_80176834
    L_80164124:
    addi r27, r27, 0x1
    addi r30, r30, 0x80
    addi r28, r28, 0x80
    L_80164130:
    cmpw r27, r25
    blt L_80163A0C
    lwz r0, s10y_d_lbl_80386A6C@l(r0)
    cmplwi r0, 0x0
    bne L_80164158
    lwz r0, s10y_d_lbl_80386A68@l(r0)
    cmplwi r0, 0x2
    bne L_80164158
    lfs f1, s10y_d_lbl_80386944@l(r0)
    bl fn_80176BF0
    L_80164158:
    psq_l f31, 0xf8(r1), 0, 0
    lfd f31, 0xf0(r1)
    psq_l f30, 0xe8(r1), 0, 0
    lfd f30, 0xe0(r1)
    psq_l f29, 0xd8(r1), 0, 0
    lfd f29, 0xd0(r1)
    lmw r20, 0xa0(r1)
    lwz r0, 0x104(r1)
    mtlr r0
    addi r1, r1, 0x100
    blr
}
