#include "types.h"

extern void PSMTXTrans(void);
extern void PSMTXScale(void);
extern void PSVECSubtract(void);

extern M2C_UNK lbl_802FA0B0;
extern M2C_UNK lbl_802FA2B0;
extern M2C_UNK lbl_802FA330;
extern M2C_UNK lbl_802FA358;
extern M2C_UNK lbl_8038593C;
extern M2C_UNK lbl_80386974;
extern M2C_UNK lbl_8038ACC8;
extern M2C_UNK lbl_8038ACCC;
extern M2C_UNK lbl_8038ACD0;
extern M2C_UNK lbl_8038ACDC;
extern M2C_UNK lbl_8038ACE0;
extern M2C_UNK lbl_8038ACE4;
extern M2C_UNK lbl_8038ACE8;
extern M2C_UNK lbl_8038ACEC;
extern M2C_UNK lbl_8038ACF0;
extern M2C_UNK lbl_8038ACF4;
extern void fn_8012F134(void);
extern void fn_8013AD04(void);
extern void fn_8013B38C(void);
extern void fn_8015CDF8(void);
extern void fn_8015D214(void);
extern void fn_8015D25C(void);
extern void fn_8015DE64(void);
extern void fn_8015EA1C(void);
extern void fn_8015EAE8(void);
extern void fn_8016B1E8(void);
extern void fn_8016B5B0(void);
extern void fn_8016BC80(void);
extern void fn_80187990(void);
extern void fn_80189934(void);
extern void fn_801EFB1C(void);
extern void fn_801FFCC0(void);

asm void fn_8016CB8C(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x1d0
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stfd f30, -0x20(r12)
    psq_st f30, -0x18(r12), 0, 0
    stfd f29, -0x30(r12)
    psq_st f29, -0x28(r12), 0, 0
    stmw r24, -0x50(r12)
    mr r27, r3
    addi r3, r1, 0x130
    lwz r4, 0x88(r27)
    lwz r29, 0x8c(r27)
    lbz r0, 0x19(r4)
    lwz r4, 0x1c(r29)
    slwi r0, r0, 3
    add r28, r4, r0
    bl fn_8015D25C
    lis r3, lbl_802FA0B0@ha
    lfsu f2, lbl_802FA0B0@l(r3)
    lfs f0, lbl_8038ACE8
    lfs f1, 0x14(r3)
    lfs f3, 0x28(r3)
    fmuls f1, f2, f1
    fmuls f1, f3, f1
    fcmpo cr0, f1, f0
    bge L_8016CC18
    lfs f0, lbl_8038ACE4
    stfs f0, 0x28(r3)
    stfs f0, 0x14(r3)
    stfs f0, 0x0(r3)
    L_8016CC18:
    lis r3, lbl_802FA2B0@ha
    addi r3, r3, lbl_802FA2B0@l
    bl fn_8015D214
    bl fn_8015DE64
    addi r3, r1, 0xf0
    bl fn_8015D25C
    addi r3, r1, 0x130
    bl fn_8015D214
    lwz r3, 0x88(r27)
    addi r31, r1, 0x120
    lwz r30, 0x0(r28)
    lwz r0, 0x10(r3)
    rlwinm. r0, r0, 0, 29, 29
    bne L_8016CC58
    li r3, 0x0
    b L_8016CCB0
    L_8016CC58:
    lwz r3, 0x14(r3)
    b L_8016CCA4
    L_8016CC60:
    cmpwi r0, 0x2
    beq L_8016CC98
    bge L_8016CC7C
    cmpwi r0, 0x0
    beq L_8016CC88
    bge L_8016CC90
    b L_8016CCA4
    L_8016CC7C:
    cmpwi r0, 0x4
    bge L_8016CCA4
    b L_8016CCA0
    L_8016CC88:
    addi r3, r3, 0x18
    b L_8016CCA4
    L_8016CC90:
    addi r3, r3, 0x18
    b L_8016CCA4
    L_8016CC98:
    addi r3, r3, 0x8
    b L_8016CCA4
    L_8016CCA0:
    addi r3, r3, 0x8
    L_8016CCA4:
    lwz r0, 0x0(r3)
    cmplwi r0, 0x2
    bne L_8016CC60
    L_8016CCB0:
    cmplwi r3, 0x0
    beq L_8016CCC0
    lfs f31, 0x4(r3)
    b L_8016CCC4
    L_8016CCC0:
    lfs f31, lbl_8038ACC8
    L_8016CCC4:
    lwz r3, 0x24(r29)
    cmplwi r3, 0x0
    beq L_8016CDEC
    lbz r0, 0xa(r3)
    extsb. r0, r0
    beq L_8016CDEC
    lis r3, 0xa07
    addi r0, r3, 0xa07
    mtspr GQR5, r0
    lwz r25, 0x60(r29)
    bl fn_8015CDF8
    lfs f30, lbl_8038ACEC
    li r26, 0x0
    lfs f29, lbl_8038ACCC
    b L_8016CDD0
    L_8016CD00:
    psq_l f0, 0x0(r25), 1, 5
    stfs f0, 0x1c(r1)
    psq_l f0, 0x2(r25), 1, 5
    stfs f0, 0x20(r1)
    psq_l f0, 0x4(r25), 1, 5
    stfs f0, 0x24(r1)
    psq_l f0, 0x6(r25), 1, 5
    stfs f0, 0x10(r1)
    psq_l f0, 0x8(r25), 1, 5
    stfs f0, 0x14(r1)
    psq_l f0, 0xa(r25), 1, 5
    addi r3, r1, 0x4c
    addi r4, r1, 0x1c
    stfs f0, 0x18(r1)
    bl fn_8015EA1C
    addi r3, r1, 0x40
    addi r4, r1, 0x10
    bl fn_8015EAE8
    mr r4, r31
    addi r3, r1, 0x4c
    addi r5, r1, 0x34
    bl PSVECSubtract
    addi r3, r1, 0x34
    addi r4, r1, 0x40
    addi r5, r1, 0x28
    bl fn_8013B38C
    lfs f0, 0x2c(r1)
    stfs f0, 0x4(r30)
    lfs f1, 0x28(r1)
    lfs f2, 0x30(r1)
    bl fn_801FFCC0
    frsp f0, f1
    fadds f0, f31, f0
    fmuls f0, f30, f0
    fcmpo cr0, f0, f29
    stfs f0, 0x0(r30)
    ble L_8016CDA8
    lfs f1, 0x0(r30)
    lfs f0, lbl_8038ACF0
    fsubs f0, f1, f0
    stfs f0, 0x0(r30)
    b L_8016CDC4
    L_8016CDA8:
    lfs f1, 0x0(r30)
    lfs f0, lbl_8038ACF4
    fcmpo cr0, f1, f0
    bge L_8016CDC4
    lfs f0, lbl_8038ACF0
    fadds f0, f1, f0
    stfs f0, 0x0(r30)
    L_8016CDC4:
    addi r26, r26, 0x1
    addi r25, r25, 0xc
    addi r30, r30, 0x8
    L_8016CDD0:
    lhz r0, 0x64(r29)
    cmpw r26, r0
    blt L_8016CD00
    lis r3, 0x7
    addi r0, r3, 0x7
    mtspr GQR5, r0
    b L_8016CEB4
    L_8016CDEC:
    lwz r25, 0x60(r29)
    li r26, 0x0
    lwz r24, 0x68(r29)
    lfs f29, lbl_8038ACEC
    lfs f30, lbl_8038ACCC
    b L_8016CEA8
    L_8016CE04:
    mr r4, r25
    addi r3, r1, 0x4c
    bl fn_8015EA1C
    mr r4, r24
    addi r3, r1, 0x40
    bl fn_8015EAE8
    mr r4, r31
    addi r3, r1, 0x4c
    addi r5, r1, 0x34
    bl PSVECSubtract
    addi r3, r1, 0x34
    addi r4, r1, 0x40
    addi r5, r1, 0x28
    bl fn_8013B38C
    lfs f0, 0x2c(r1)
    stfs f0, 0x4(r30)
    lfs f1, 0x28(r1)
    lfs f2, 0x30(r1)
    bl fn_801FFCC0
    frsp f0, f1
    fadds f0, f31, f0
    fmuls f0, f29, f0
    fcmpo cr0, f0, f30
    stfs f0, 0x0(r30)
    ble L_8016CE7C
    lfs f1, 0x0(r30)
    lfs f0, lbl_8038ACF0
    fsubs f0, f1, f0
    stfs f0, 0x0(r30)
    b L_8016CE98
    L_8016CE7C:
    lfs f1, 0x0(r30)
    lfs f0, lbl_8038ACF4
    fcmpo cr0, f1, f0
    bge L_8016CE98
    lfs f0, lbl_8038ACF0
    fadds f0, f1, f0
    stfs f0, 0x0(r30)
    L_8016CE98:
    addi r26, r26, 0x1
    addi r25, r25, 0xc
    addi r24, r24, 0xc
    addi r30, r30, 0x8
    L_8016CEA8:
    lhz r0, 0x64(r29)
    cmpw r26, r0
    blt L_8016CE04
    L_8016CEB4:
    lhz r0, 0x4(r28)
    lwz r3, 0x0(r28)
    slwi r4, r0, 3
    bl fn_8012F134
    bl fn_80189934
    lfs f1, lbl_8038ACDC
    addi r3, r1, 0x88
    lfs f2, lbl_8038ACE0
    lfs f3, lbl_8038ACC8
    bl PSMTXScale
    lfs f1, lbl_8038ACDC
    addi r3, r1, 0xb8
    lfs f3, lbl_8038ACCC
    fmr f2, f1
    bl PSMTXTrans
    addi r3, r1, 0xb8
    addi r4, r1, 0x88
    addi r5, r1, 0x58
    bl fn_8013AD04
    lwz r3, 0x88(r27)
    lwz r5, 0x14(r3)
    cmplwi r5, 0x0
    bne L_8016CF18
    li r0, 0x0
    b L_8016D150
    L_8016CF18:
    lwz r4, 0x10(r3)
    clrlwi. r0, r4, 31
    bne L_8016CF74
    li r5, 0x0
    b L_8016CF80
    b L_8016CF74
    L_8016CF30:
    cmpwi r0, 0x2
    beq L_8016CF68
    bge L_8016CF4C
    cmpwi r0, 0x0
    beq L_8016CF58
    bge L_8016CF60
    b L_8016CF74
    L_8016CF4C:
    cmpwi r0, 0x4
    bge L_8016CF74
    b L_8016CF70
    L_8016CF58:
    addi r5, r5, 0x18
    b L_8016CF74
    L_8016CF60:
    addi r5, r5, 0x18
    b L_8016CF74
    L_8016CF68:
    addi r5, r5, 0x8
    b L_8016CF74
    L_8016CF70:
    addi r5, r5, 0x8
    L_8016CF74:
    lwz r0, 0x0(r5)
    cmplwi r0, 0x0
    bne L_8016CF30
    L_8016CF80:
    cmplwi r5, 0x0
    beq L_8016CFE0
    lwz r0, 0x14(r5)
    lis r4, lbl_802FA330@ha
    lis r3, lbl_802FA358@ha
    lfs f1, 0x4(r5)
    slwi r0, r0, 2
    addi r4, r4, lbl_802FA330@l
    lfsx f0, r4, r0
    addi r4, r3, lbl_802FA358@l
    lfs f3, lbl_8038ACC8
    addi r3, r27, 0x2c
    fmuls f0, f1, f0
    stfs f0, 0xc(r5)
    lwz r0, 0x14(r5)
    lfs f1, 0x8(r5)
    slwi r0, r0, 2
    lfsx f0, r4, r0
    fmuls f0, f1, f0
    stfs f0, 0x10(r5)
    lfs f1, 0xc(r5)
    lfs f2, 0x10(r5)
    bl PSMTXTrans
    b L_8016D14C
    L_8016CFE0:
    rlwinm. r0, r4, 0, 30, 30
    bne L_8016CFF0
    li r28, 0x0
    b L_8016D048
    L_8016CFF0:
    lwz r28, 0x14(r3)
    b L_8016D03C
    L_8016CFF8:
    cmpwi r0, 0x2
    beq L_8016D030
    bge L_8016D014
    cmpwi r0, 0x0
    beq L_8016D020
    bge L_8016D028
    b L_8016D03C
    L_8016D014:
    cmpwi r0, 0x4
    bge L_8016D03C
    b L_8016D038
    L_8016D020:
    addi r28, r28, 0x18
    b L_8016D03C
    L_8016D028:
    addi r28, r28, 0x18
    b L_8016D03C
    L_8016D030:
    addi r28, r28, 0x8
    b L_8016D03C
    L_8016D038:
    addi r28, r28, 0x8
    L_8016D03C:
    lwz r0, 0x0(r28)
    cmplwi r0, 0x1
    bne L_8016CFF8
    L_8016D048:
    cmplwi r28, 0x0
    beq L_8016D144
    lwz r0, lbl_8038593C
    cmplwi r0, 0x0
    beq L_8016D12C
    lwz r0, 0x14(r28)
    lwz r3, lbl_80386974
    cmplw r0, r3
    beq L_8016D12C
    stw r3, 0x14(r28)
    lfs f29, 0x4(r28)
    fmr f1, f29
    bl fn_801EFB1C
    lwz r4, lbl_80386974
    lis r0, 0x4330
    stw r0, 0x170(r1)
    divwu r0, r4, r3
    lfd f2, lbl_8038ACD0
    lfs f0, lbl_8038ACC8
    mullw r0, r0, r3
    subf r0, r0, r4
    stw r0, 0x174(r1)
    lfd f1, 0x170(r1)
    fsubs f1, f1, f2
    fdivs f1, f1, f29
    stfs f1, 0xc(r28)
    lfs f1, 0x4(r28)
    fcmpo cr0, f1, f0
    bge L_8016D0CC
    lfs f1, lbl_8038ACCC
    lfs f0, 0xc(r28)
    fadds f0, f1, f0
    stfs f0, 0xc(r28)
    L_8016D0CC:
    lfs f0, 0x8(r28)
    fabs f1, f0
    bl fn_801EFB1C
    lwz r4, lbl_80386974
    lis r0, 0x4330
    stw r0, 0x170(r1)
    divwu r0, r4, r3
    lfd f3, lbl_8038ACD0
    lfs f1, 0x8(r28)
    lfs f0, lbl_8038ACC8
    mullw r0, r0, r3
    subf r0, r0, r4
    stw r0, 0x174(r1)
    lfd f2, 0x170(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    stfs f1, 0x10(r28)
    lfs f1, 0x8(r28)
    fcmpo cr0, f1, f0
    bge L_8016D12C
    lfs f1, lbl_8038ACCC
    lfs f0, 0x10(r28)
    fadds f0, f1, f0
    stfs f0, 0x10(r28)
    L_8016D12C:
    lfs f1, 0xc(r28)
    addi r3, r27, 0x2c
    lfs f2, 0x10(r28)
    lfs f3, lbl_8038ACC8
    bl PSMTXTrans
    b L_8016D14C
    L_8016D144:
    li r0, 0x0
    b L_8016D150
    L_8016D14C:
    li r0, 0x1
    L_8016D150:
    cmplwi r0, 0x0
    beq L_8016D168
    addi r3, r1, 0x58
    addi r4, r27, 0x2c
    mr r5, r3
    bl fn_8013AD04
    L_8016D168:
    lwz r4, 0x24(r27)
    addi r3, r1, 0x58
    li r5, 0x0
    addi r4, r4, 0x40
    bl fn_80187990
    lwz r0, 0x0(r27)
    lwz r3, 0x80(r27)
    slwi r0, r0, 2
    lwzx r0, r3, r0
    cmpwi r0, 0xd
    beq L_8016D198
    b L_8016D1AC
    L_8016D198:
    lis r4, fn_8016BC80@ha
    mr r3, r27
    addi r4, r4, fn_8016BC80@l
    bl fn_8016B5B0
    b L_8016D1BC
    L_8016D1AC:
    lis r4, fn_8016BC80@ha
    mr r3, r27
    addi r4, r4, fn_8016BC80@l
    bl fn_8016B1E8
    L_8016D1BC:
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lfd f31, -0x10(r10)
    psq_l f30, -0x18(r10), 0, 0
    lfd f30, -0x20(r10)
    psq_l f29, -0x28(r10), 0, 0
    lfd f29, -0x30(r10)
    lmw r24, -0x50(r10)
    lwz r0, 0x4(r10)
    mtlr r0
    mr r1, r10
    blr
}