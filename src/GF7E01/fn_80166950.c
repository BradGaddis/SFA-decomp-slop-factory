#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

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
extern u8 s10y_d_lbl_8038AC80[];
extern u8 s10y_d_lbl_8038AC84[];
extern u8 s10y_d_lbl_8038AC88[];
extern u8 s10y_d_lbl_8038AC8C[];
extern u8 s10y_d_lbl_8038AC90[];
extern u8 s10y_d_lbl_8038AC98[];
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
extern void fn_8016779C(void);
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
extern void fn_80189950(void);
extern void fn_801EFB1C(void);
extern void memcpy(void);

asm void fn_80166950(void) {
    nofralloc
    stwu r1, -0xf0(r1)
    mflr r0
    stw r0, 0xf4(r1)
    stfd f31, 0xe0(r1)
    psq_st f31, 0xe8(r1), 0, 0
    stfd f30, 0xd0(r1)
    psq_st f30, 0xd8(r1), 0, 0
    stmw r20, 0xa0(r1)
    lwz r0, 0xc(r3)
    fmr f30, f1
    mr r20, r3
    mr r24, r4
    cmplwi r0, 0x0
    mr r27, r5
    beq L_80166990
    mr r20, r0
    L_80166990:
    lis r3, s10y_d_lbl_802FA0B0@ha
    lfs f1, s10y_d_lbl_8038AC80@l(r0)
    lfsu f0, s10y_d_lbl_802FA0B0@l(r3)
    fcmpu cr0, f0, f1
    bne L_80166A30
    lfs f0, 0x4(r3)
    fcmpu cr0, f0, f1
    bne L_80166A30
    lfs f0, 0x8(r3)
    fcmpu cr0, f0, f1
    bne L_80166A30
    lfs f0, 0xc(r3)
    fcmpu cr0, f0, f1
    bne L_80166A30
    lfs f0, 0x10(r3)
    fcmpu cr0, f0, f1
    bne L_80166A30
    lfs f0, 0x14(r3)
    fcmpu cr0, f0, f1
    bne L_80166A30
    lfs f0, 0x18(r3)
    fcmpu cr0, f0, f1
    bne L_80166A30
    lfs f0, 0x1c(r3)
    fcmpu cr0, f0, f1
    bne L_80166A30
    lfs f0, 0x20(r3)
    fcmpu cr0, f0, f1
    bne L_80166A30
    lfs f0, 0x24(r3)
    fcmpu cr0, f0, f1
    bne L_80166A30
    lfs f0, 0x28(r3)
    fcmpu cr0, f0, f1
    bne L_80166A30
    lfs f0, 0x2c(r3)
    fcmpu cr0, f0, f1
    bne L_80166A30
    li r0, -0x1
    b L_80166A94
    L_80166A30:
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
    L_80166A94:
    cmpwi r0, 0x0
    bne L_801672B4
    lis r5, s10y_d_lbl_802FA3C0@ha
    lis r4, s10y_d_lbl_802FA380@ha
    lis r3, s10y_d_lbl_802FA1F0@ha
    lhz r26, 0xa(r20)
    addi r31, r20, 0x20
    addi r29, r5, s10y_d_lbl_802FA3C0@l
    addi r30, r4, s10y_d_lbl_802FA380@l
    addi r25, r3, s10y_d_lbl_802FA1F0@l
    addi r23, r1, 0x28
    li r28, 0x0
    b L_8016728C
    L_80166AC8:
    lwz r4, 0x24(r31)
    cmplwi r4, 0x0
    beq L_80167284
    lfs f0, 0x18(r29)
    lfs f1, 0x4(r31)
    lwz r0, s10y_d_lbl_80385938@l(r0)
    fmuls f0, f0, f1
    lfs f3, 0x8(r29)
    lfs f2, 0x0(r31)
    cmplwi r0, 0x1
    lfs f4, 0x28(r29)
    fmadds f0, f3, f2, f0
    lfs f3, 0x8(r31)
    lfs f5, 0x38(r29)
    fmadds f0, f4, f3, f0
    fadds f31, f5, f0
    bne L_80166B2C
    lfs f1, 0xc(r31)
    lfs f0, s10y_d_lbl_8038AC80@l(r0)
    fsubs f1, f31, f1
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_80166C44
    li r0, 0x1
    b L_80166C48
    L_80166B2C:
    cmplwi r0, 0x2
    bne L_80166C44
    lfs f0, 0xc(r31)
    lfs f4, s10y_d_lbl_803868F4@l(r0)
    fsubs f5, f31, f0
    fcmpo cr0, f5, f4
    cror eq, gt, eq
    bne L_80166B54
    li r0, 0x1
    b L_80166C48
    L_80166B54:
    fadds f5, f31, f0
    lfs f4, s10y_d_lbl_803868F0@l(r0)
    fcmpo cr0, f5, f4
    cror eq, lt, eq
    bne L_80166B70
    li r0, 0x1
    b L_80166C48
    L_80166B70:
    lfs f4, 0x10(r30)
    lis r3, s10y_d_lbl_802FA380@ha
    lfs f5, s10y_d_lbl_802FA380@l(r3)
    fmuls f4, f4, f1
    lfs f6, 0x20(r30)
    lfs f7, 0x30(r30)
    fmadds f4, f5, f2, f4
    fmadds f4, f6, f3, f4
    fadds f4, f7, f4
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne L_80166BA8
    li r0, 0x1
    b L_80166C48
    L_80166BA8:
    lfs f4, 0x18(r30)
    lfs f5, 0x8(r30)
    fmuls f4, f4, f1
    lfs f6, 0x28(r30)
    lfs f7, 0x38(r30)
    fmadds f4, f5, f2, f4
    fmadds f4, f6, f3, f4
    fadds f4, f7, f4
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne L_80166BDC
    li r0, 0x1
    b L_80166C48
    L_80166BDC:
    lfs f4, 0x14(r30)
    lfs f5, 0x4(r30)
    fmuls f4, f4, f1
    lfs f6, 0x24(r30)
    lfs f7, 0x34(r30)
    fmadds f4, f5, f2, f4
    fmadds f4, f6, f3, f4
    fadds f4, f7, f4
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne L_80166C10
    li r0, 0x1
    b L_80166C48
    L_80166C10:
    lfs f4, 0x1c(r30)
    lfs f5, 0xc(r30)
    fmuls f1, f4, f1
    lfs f4, 0x2c(r30)
    lfs f6, 0x3c(r30)
    fmadds f1, f5, f2, f1
    fmadds f1, f4, f3, f1
    fadds f1, f6, f1
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_80166C44
    li r0, 0x1
    b L_80166C48
    L_80166C44:
    li r0, 0x0
    L_80166C48:
    cmplwi r0, 0x0
    bne L_80167284
    lbz r0, 0x8(r4)
    extsb. r0, r0
    bne L_80166C68
    mr r3, r24
    mr r4, r31
    bl fn_8016779C
    L_80166C68:
    lbz r20, 0x1b(r31)
    lwz r21, 0x20(r31)
    b L_80166CF8
    L_80166C74:
    lwz r0, 0x0(r21)
    rlwinm r0, r0, 0, 4, 23
    cmpwi r0, 0x300
    beq L_80166CA0
    bge L_80166C94
    cmpwi r0, 0x200
    beq L_80166CA0
    b L_80166CF0
    L_80166C94:
    cmpwi r0, 0x500
    beq L_80166CA0
    b L_80166CF0
    L_80166CA0:
    lbz r0, 0x19(r21)
    lwz r4, 0x1c(r31)
    slwi r3, r0, 3
    lhz r0, 0x64(r31)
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
    L_80166CF0:
    subi r20, r20, 0x1
    addi r21, r21, 0x20
    L_80166CF8:
    cmpwi r20, 0x0
    bne L_80166C74
    bl fn_8017528C
    lfs f1, 0x3c(r25)
    lfs f0, s10y_d_lbl_8038AC80@l(r0)
    stw r3, 0x18(r1)
    fcmpu cr0, f1, f0
    beq L_80166D2C
    lis r3, s10y_d_lbl_802FA1F0@ha
    li r4, 0x1
    addi r3, r3, s10y_d_lbl_802FA1F0@l
    bl fn_801884DC
    b L_80166DEC
    L_80166D2C:
    lwz r0, 0x10(r31)
    clrrwi. r0, r0, 28
    beq L_80166D94
    lis r4, s10y_d_lbl_802FA1F0@ha
    addi r3, r1, 0x50
    addi r4, r4, s10y_d_lbl_802FA1F0@l
    li r5, 0x40
    bl memcpy
    lwz r4, 0x10(r31)
    lis r0, 0x4330
    lfs f3, 0x7c(r1)
    addi r3, r1, 0x50
    srwi r4, r4, 28
    stw r0, 0x90(r1)
    fneg f2, f3
    lfs f4, s10y_d_lbl_8038AC84@l(r0)
    stw r4, 0x94(r1)
    li r4, 0x0
    lfd f1, s10y_d_lbl_8038AC98@l(r0)
    lfd f0, 0x90(r1)
    fmuls f2, f4, f2
    fsubs f0, f0, f1
    fnmsubs f0, f2, f0, f3
    stfs f0, 0x7c(r1)
    bl fn_801884DC
    b L_80166DEC
    L_80166D94:
    cmplwi r27, 0x2
    bne L_80166DDC
    lis r4, s10y_d_lbl_802FA1F0@ha
    addi r3, r1, 0x50
    addi r4, r4, s10y_d_lbl_802FA1F0@l
    li r5, 0x40
    bl memcpy
    lfs f1, 0x7c(r1)
    addi r3, r1, 0x50
    lfs f2, s10y_d_lbl_8038AC84@l(r0)
    li r4, 0x0
    fneg f0, f1
    lfs f3, s10y_d_lbl_8038AC88@l(r0)
    fmuls f0, f2, f0
    fnmsubs f0, f3, f0, f1
    stfs f0, 0x7c(r1)
    bl fn_801884DC
    b L_80166DEC
    L_80166DDC:
    lis r3, s10y_d_lbl_802FA1F0@ha
    li r4, 0x0
    addi r3, r3, s10y_d_lbl_802FA1F0@l
    bl fn_801884DC
    L_80166DEC:
    mr r3, r31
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
    beq L_80166E38
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl fn_8018507C
    b L_80166E4C
    L_80166E38:
    lwz r0, s10y_d_lbl_8038594C@l(r0)
    li r3, 0x1
    li r4, 0x3
    clrlwi r5, r0, 24
    bl fn_8018507C
    L_80166E4C:
    lwz r3, s10y_d_lbl_80385940@l(r0)
    lwz r4, s10y_d_lbl_80385944@l(r0)
    lwz r0, s10y_d_lbl_80385948@l(r0)
    clrlwi r3, r3, 24
    clrlwi r4, r4, 24
    clrlwi r5, r0, 24
    bl fn_80189950
    cmplwi r27, 0x0
    bne L_8016707C
    lbz r0, 0x19(r31)
    cmplwi r0, 0x0
    beq L_8016707C
    lfs f0, s10y_d_lbl_8038AC8C@l(r0)
    fcmpo cr0, f30, f0
    cror eq, gt, eq
    bne L_8016707C
    mr r3, r31
    bl fn_801624D4
    cmplwi r3, 0x0
    beq L_8016707C
    lwz r3, 0x24(r31)
    lbz r0, 0xa(r3)
    extsb. r0, r0
    beq L_80166F40
    lhz r0, 0x64(r31)
    cmplwi r0, 0x0
    beq L_80166EE4
    lbz r0, 0x66(r31)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lbz r0, 0x67(r31)
    clrlwi r5, r3, 16
    lwz r4, 0x24(r31)
    li r3, 0x9
    mullw r0, r0, r5
    lwz r4, 0x220(r4)
    clrlslwi r5, r0, 25, 1
    bl fn_80182178
    L_80166EE4:
    lhz r0, 0x6c(r31)
    cmplwi r0, 0x0
    beq L_80166FA8
    lbz r0, 0x66(r31)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lbz r4, 0x67(r31)
    clrlwi r3, r3, 16
    lbz r0, 0x66(r31)
    mullw r4, r4, r3
    clrlwi r3, r0, 28
    clrlslwi r20, r4, 25, 1
    bl fn_801656FC
    lbz r0, 0x67(r31)
    clrlwi r3, r3, 16
    lwz r4, 0x24(r31)
    mr r5, r20
    mullw r6, r0, r3
    li r3, 0xa
    lwz r0, 0x220(r4)
    add r4, r0, r6
    bl fn_80182178
    b L_80166FA8
    L_80166F40:
    lhz r0, 0x64(r31)
    cmplwi r0, 0x0
    beq L_80166F74
    lbz r0, 0x66(r31)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lbz r0, 0x67(r31)
    lwz r4, 0x24(r31)
    mullw r0, r0, r3
    li r3, 0x9
    lwz r4, 0x220(r4)
    clrlwi r5, r0, 24
    bl fn_80182178
    L_80166F74:
    lhz r0, 0x6c(r31)
    cmplwi r0, 0x0
    beq L_80166FA8
    lbz r0, 0x6e(r31)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lbz r0, 0x6f(r31)
    lwz r4, 0x24(r31)
    mullw r0, r0, r3
    li r3, 0xa
    lwz r4, 0x228(r4)
    clrlwi r5, r0, 24
    bl fn_80182178
    L_80166FA8:
    bl fn_801818A4
    bl fn_8017528C
    lwz r0, 0x18(r1)
    subf r0, r0, r3
    stw r0, 0x1c(r1)
    lbz r0, 0x7f(r31)
    cmplwi r0, 0x0
    beq L_80166FD4
    lbz r0, 0x18(r31)
    cmplwi r0, 0x4
    beq L_8016704C
    L_80166FD4:
    li r0, 0x4
    li r4, 0x1000
    stb r0, 0x18(r31)
    lwz r3, 0x78(r31)
    bl fn_80181810
    mr r3, r31
    addi r4, r1, 0x30
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fn_801651D0
    lfs f0, 0x4c(r31)
    lfs f1, s10y_d_lbl_8038AC90@l(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    mr r4, r3
    mr r3, r31
    addi r5, r1, 0x30
    li r6, 0x0
    li r7, 0x0
    bl fn_80169C44
    bl fn_80181854
    sth r3, 0x7c(r31)
    li r0, 0x1
    stb r0, 0x7f(r31)
    lwz r3, 0x78(r31)
    lhz r4, 0x7c(r31)
    bl DCFlushRange
    L_8016704C:
    lwz r0, 0x78(r31)
    li r20, 0x3
    li r21, 0x0
    li r22, 0x1
    stw r0, 0x20(r1)
    lhz r0, 0x7c(r31)
    stw r0, 0x24(r1)
    lwz r0, 0x58(r31)
    stw r0, 0x28(r1)
    lwz r0, 0x5c(r31)
    stw r0, 0x2c(r1)
    b L_80167128
    L_8016707C:
    li r0, 0x0
    mr r3, r31
    stb r0, 0x7f(r31)
    mr r5, r27
    addi r4, r1, 0x30
    addi r6, r1, 0x8
    lwz r8, 0x24(r31)
    lwz r7, 0x220(r8)
    lwz r8, 0x228(r8)
    bl fn_801651D0
    mr r21, r3
    cmplwi r21, 0x4
    beq L_801670DC
    lfs f0, 0x4c(r31)
    lfs f1, s10y_d_lbl_8038AC90@l(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    mr r4, r3
    mr r3, r31
    mr r6, r21
    addi r5, r1, 0x30
    addi r7, r1, 0x8
    bl fn_80169C44
    L_801670DC:
    bl fn_801818A4
    bl fn_8017528C
    lwz r0, 0x18(r1)
    subf r0, r0, r3
    mr r3, r23
    stw r0, 0x1c(r1)
    lwz r0, 0x58(r31)
    stw r0, 0x20(r1)
    lwz r0, 0x5c(r31)
    stw r0, 0x24(r1)
    bl fn_80169BE8
    cmplwi r3, 0x0
    stw r3, 0x2c(r1)
    beq L_80167120
    li r20, 0x3
    li r22, 0x5
    b L_80167128
    L_80167120:
    li r20, 0x2
    li r22, 0x1
    L_80167128:
    cmpwi r21, 0x4
    beq L_80167284
    bge L_80167158
    cmpwi r21, 0x2
    bge L_80167140
    b L_80167158
    L_80167140:
    fneg f1, f31
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x18
    bl fn_80176A14
    b L_80167284
    L_80167158:
    lwz r0, s10y_d_lbl_80386A6C@l(r0)
    cmplwi r0, 0x0
    beq L_80167178
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x18
    bl fn_80176990
    b L_80167284
    L_80167178:
    lwz r0, s10y_d_lbl_80386A68@l(r0)
    cmpwi r0, 0x1
    beq L_8016721C
    bge L_80167194
    cmpwi r0, 0x0
    bge L_801671A0
    b L_80167284
    L_80167194:
    cmpwi r0, 0x3
    bge L_80167284
    b L_80167230
    L_801671A0:
    lwz r0, 0x10(r31)
    rlwinm. r0, r0, 0, 28, 28
    beq L_801671C0
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x18
    bl fn_80176990
    b L_80167284
    L_801671C0:
    lfs f0, 0x4c(r31)
    lfs f1, s10y_d_lbl_8038AC90@l(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    cmplwi r3, 0xff
    blt L_801671EC
    lwz r3, 0x20(r31)
    lbz r0, 0x1e(r3)
    cmplwi r0, 0xf
    bgt L_80167204
    L_801671EC:
    fneg f1, f31
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x18
    bl fn_80176A14
    b L_80167284
    L_80167204:
    fneg f1, f31
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x18
    bl fn_80176834
    b L_80167284
    L_8016721C:
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x18
    bl fn_80176990
    b L_80167284
    L_80167230:
    lfs f0, 0x4c(r31)
    lfs f1, s10y_d_lbl_8038AC90@l(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    cmplwi r3, 0xff
    blt L_8016725C
    lwz r3, 0x20(r31)
    lbz r0, 0x1e(r3)
    cmplwi r0, 0xf
    bgt L_80167270
    L_8016725C:
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x18
    bl fn_80176B70
    b L_80167284
    L_80167270:
    lfs f1, s10y_d_lbl_80386944@l(r0)
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x18
    bl fn_80176834
    L_80167284:
    addi r28, r28, 0x1
    addi r31, r31, 0x80
    L_8016728C:
    cmpw r28, r26
    blt L_80166AC8
    lwz r0, s10y_d_lbl_80386A6C@l(r0)
    cmplwi r0, 0x0
    bne L_801672B4
    lwz r0, s10y_d_lbl_80386A68@l(r0)
    cmplwi r0, 0x2
    bne L_801672B4
    lfs f1, s10y_d_lbl_80386944@l(r0)
    bl fn_80176BF0
    L_801672B4:
    psq_l f31, 0xe8(r1), 0, 0
    lfd f31, 0xe0(r1)
    psq_l f30, 0xd8(r1), 0, 0
    lfd f30, 0xd0(r1)
    lmw r20, 0xa0(r1)
    lwz r0, 0xf4(r1)
    mtlr r0
    addi r1, r1, 0xf0
    blr
}
