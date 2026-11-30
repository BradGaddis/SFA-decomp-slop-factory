#include "types.h"

extern M2C_UNK lbl_80212980;
extern M2C_UNK lbl_802129C0;
extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_802D270C;
extern M2C_UNK lbl_802D3FE0;
extern M2C_UNK lbl_803854F0;
extern M2C_UNK lbl_80386170;
extern M2C_UNK lbl_80386174;
extern M2C_UNK lbl_80386178;
extern M2C_UNK lbl_8038617C;
extern M2C_UNK lbl_80386180;
extern M2C_UNK lbl_803862B4;
extern M2C_UNK lbl_8038938C;
extern M2C_UNK lbl_80389390;
extern M2C_UNK lbl_80389394;
extern M2C_UNK lbl_80389398;
extern M2C_UNK lbl_803893A0;
extern M2C_UNK lbl_803893A4;
extern M2C_UNK lbl_803893B8;
extern M2C_UNK lbl_803893BC;
extern M2C_UNK lbl_803893C0;
extern M2C_UNK lbl_803893C8;
extern M2C_UNK lbl_803893D0;
extern M2C_UNK lbl_803893D4;
extern M2C_UNK lbl_803893DC;
extern M2C_UNK lbl_803893E0;
extern M2C_UNK lbl_803893E8;
extern M2C_UNK lbl_803893EC;
extern M2C_UNK lbl_803893F0;
extern M2C_UNK lbl_803893F4;
extern M2C_UNK lbl_803893F8;
extern M2C_UNK lbl_803893FC;
extern M2C_UNK lbl_80389400;
extern M2C_UNK lbl_80389404;
extern M2C_UNK lbl_80389408;
extern M2C_UNK lbl_8038940C;
extern M2C_UNK lbl_80389410;
extern M2C_UNK lbl_80389414;
extern M2C_UNK lbl_80389418;
extern M2C_UNK lbl_80389420;
extern M2C_UNK lbl_80389428;
extern M2C_UNK lbl_80389430;
extern M2C_UNK lbl_8038B69C;
extern void fn_8003D1D4(void);
extern void fn_80089D18(void);
extern void fn_800B0F14(void);
extern void fn_800CAA44(void);
extern void fn_800CDEF4(void);
extern void fn_800CF3D0(void);
extern void fn_800CFAD4(void);
extern void fn_800D56C4(void);
extern void fn_800D5810(void);
extern void fn_800D5908(void);
extern void fn_800D59A0(void);
extern void fn_800D5B34(void);
extern void fn_800D5B5C(void);
extern void fn_800D5B64(void);
extern void fn_800D5B6C(void);
extern void fn_800D5B80(void);
extern void fn_800D5BC8(void);
extern void fn_800D5D08(void);
extern void fn_800D624C(void);
extern void fn_800D631C(void);
extern void fn_800D637C(void);
extern void fn_800D63C8(void);
extern void fn_800D6470(void);
extern void fn_800D6560(void);
extern void fn_800D65BC(void);
extern void fn_800D664C(void);
extern void fn_800D8FC8(void);
extern void fn_800EF1A0(void);
extern void fn_800EF830(void);
extern void fn_800EFBD0(void);
extern void fn_801F9500(void);

asm void fn_800CC59C(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x790
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stfd f30, -0x20(r12)
    psq_st f30, -0x18(r12), 0, 0
    stfd f29, -0x30(r12)
    psq_st f29, -0x28(r12), 0, 0
    stmw r23, -0x54(r12)
    cntlzw r0, r8
    lis r8, lbl_802129C0@ha
    addi r28, r8, lbl_802129C0@l
    li r9, 0x1
    extrwi r8, r0, 8, 19
    mr r24, r4
    mr r25, r5
    fmr f30, f1
    fmr f31, f2
    li r0, 0x9d
    mr r31, r3
    mr r30, r7
    stw r9, lbl_8038617C
    addi r5, r1, 0x220
    addi r4, r28, 0xbdc
    stw r8, lbl_80386180
    mtctr r0
    L_800CC614:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r5)
    stwu r0, 0x8(r5)
    bdnz L_800CC614
    cmplwi r30, 0x0
    slwi r0, r6, 3
    addi r29, r1, 0x224
    add r29, r29, r0
    bne L_800CC648
    lis r3, lbl_80212980@ha
    addi r0, r3, lbl_80212980@l
    mr r30, r0
    L_800CC648:
    lwz r5, 0x10c8(r28)
    li r3, 0x0
    lwz r4, 0x10cc(r28)
    lwz r0, 0x10d0(r28)
    stw r5, 0x1a0(r1)
    lwz r5, 0x10d4(r28)
    stw r4, 0x1a4(r1)
    lwz r4, 0x10d8(r28)
    stw r0, 0x1a8(r1)
    lwz r0, 0x10dc(r28)
    lfs f0, 0x30(r30)
    stw r3, 0x108(r1)
    stfs f0, 0x1a0(r1)
    lfs f0, 0x34(r30)
    stfs f0, 0x1a4(r1)
    lfs f0, 0x38(r30)
    stfs f0, 0x1a8(r1)
    stw r5, 0x190(r1)
    stw r4, 0x194(r1)
    stw r0, 0x198(r1)
    lfs f0, 0x20(r30)
    stfs f0, 0x190(r1)
    lfs f0, 0x24(r30)
    stfs f0, 0x194(r1)
    lfs f0, 0x28(r30)
    stfs f0, 0x198(r1)
    b L_800CC6B8
    b L_800CC6BC
    L_800CC6B8:
    li r3, -0x1
    L_800CC6BC:
    lbz r0, 0x2(r29)
    stw r3, 0x10c(r1)
    cmpwi r0, 0x2
    beq L_800CCDC8
    bge L_800CC6E0
    cmpwi r0, 0x0
    beq L_800CC6F0
    bge L_800CCDA8
    b L_800CCE18
    L_800CC6E0:
    cmpwi r0, 0x4
    beq L_800CCE0C
    bge L_800CCE18
    b L_800CCDE8
    L_800CC6F0:
    lhz r3, 0x4(r29)
    lis r0, 0x4330
    stw r0, 0x710(r1)
    cmplwi r24, 0x0
    lfd f2, lbl_80389398
    stw r3, 0x714(r1)
    lfs f0, lbl_80389394
    lfd f1, 0x710(r1)
    lha r4, 0x0(r29)
    fsubs f1, f1, f2
    fdivs f29, f1, f0
    beq L_800CC744
    li r0, 0x0
    stw r0, 0x0(r24)
    lwz r3, 0x0(r24)
    cmplwi r3, 0x0
    beq L_800CC73C
    lwz r0, 0x0(r3)
    b L_800CC740
    L_800CC73C:
    li r0, -0x1
    L_800CC740:
    stw r0, 0x4(r24)
    L_800CC744:
    lwz r26, lbl_80386178
    cmplwi r26, 0x0
    bne L_800CC75C
    li r27, 0x0
    li r4, -0x1
    b L_800CC8D4
    L_800CC75C:
    lis r5, lbl_802D3FE0@ha
    slwi r0, r4, 1
    addi r5, r5, lbl_802D3FE0@l
    lis r3, lbl_802B2900@ha
    lhzx r23, r5, r0
    mr r4, r26
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x400
    bl fn_8003D1D4
    mr. r27, r3
    bne L_800CC794
    li r27, 0x0
    b L_800CC7D0
    L_800CC794:
    lwz r4, lbl_803862B4
    slwi r0, r23, 2
    addi r5, r26, 0x58
    addi r6, r26, 0x38
    add r4, r4, r0
    li r7, 0x1
    bl fn_800D664C
    lbz r0, 0x1d6(r27)
    cmplwi r0, 0x0
    bne L_800CC7D0
    cmplwi r27, 0x0
    beq L_800CC7CC
    mr r3, r27
    bl fn_800D65BC
    L_800CC7CC:
    li r27, 0x0
    L_800CC7D0:
    cmplwi r27, 0x0
    bne L_800CC7E4
    li r27, 0x0
    li r4, -0x1
    b L_800CC8D4
    L_800CC7E4:
    cmplwi r24, 0x0
    beq L_800CC80C
    stw r27, 0x0(r24)
    lwz r3, 0x0(r24)
    cmplwi r3, 0x0
    beq L_800CC804
    lwz r0, 0x0(r3)
    b L_800CC808
    L_800CC804:
    li r0, -0x1
    L_800CC808:
    stw r0, 0x4(r24)
    L_800CC80C:
    mr r3, r27
    bl fn_800D56C4
    cmplwi r25, 0x0
    beq L_800CC824
    mr r0, r25
    b L_800CC828
    L_800CC824:
    lwz r0, lbl_80386178
    L_800CC828:
    stw r0, 0x1ac(r27)
    lwz r3, 0x1ac(r27)
    cmplwi r3, 0x0
    beq L_800CC840
    lwz r0, 0x0(r3)
    b L_800CC844
    L_800CC840:
    li r0, -0x1
    L_800CC844:
    stw r0, 0x1b0(r27)
    mr r3, r27
    li r4, 0x0
    bl fn_800D637C
    mr r3, r27
    li r4, 0x0
    li r5, 0x0
    bl fn_800D631C
    fmr f1, f29
    mr r3, r27
    bl fn_800D624C
    lwz r0, lbl_8038617C
    cmplwi r0, 0x0
    beq L_800CC888
    lbz r0, 0x46(r27)
    ori r0, r0, 0x1
    stb r0, 0x46(r27)
    L_800CC888:
    lwz r0, lbl_80386180
    cmplwi r0, 0x0
    beq L_800CC8A0
    mr r3, r27
    li r4, 0x0
    bl fn_800D5B34
    L_800CC8A0:
    lfs f1, lbl_8038938C
    mr r3, r27
    lfs f2, lbl_80389390
    li r4, 0x1
    bl fn_800D59A0
    lhz r0, 0x44(r27)
    cmplwi r27, 0x0
    ori r0, r0, 0x100
    sth r0, 0x44(r27)
    beq L_800CC8D0
    lwz r4, 0x0(r27)
    b L_800CC8D4
    L_800CC8D0:
    li r4, -0x1
    L_800CC8D4:
    cmplwi r27, 0x0
    stw r27, 0x108(r1)
    li r3, 0x0
    stw r4, 0x10c(r1)
    beq L_800CC8F8
    lwz r0, 0x0(r27)
    cmplw r0, r4
    bne L_800CC8F8
    li r3, 0x1
    L_800CC8F8:
    clrlwi. r0, r3, 24
    beq L_800CCE18
    lbz r4, 0x3(r29)
    lis r0, 0x4330
    lwz r5, 0x108(r1)
    li r3, 0x0
    stw r4, 0x714(r1)
    lwz r4, 0x10c(r1)
    cmplwi r5, 0x0
    stw r0, 0x710(r1)
    lfd f2, lbl_80389398
    lfd f1, 0x710(r1)
    lfs f0, lbl_803893BC
    fsubs f1, f1, f2
    stw r5, 0x100(r1)
    stw r4, 0x104(r1)
    fdivs f0, f1, f0
    fadds f2, f30, f0
    beq L_800CC954
    lwz r0, 0x0(r5)
    cmplw r0, r4
    bne L_800CC954
    li r3, 0x1
    L_800CC954:
    clrlwi. r0, r3, 24
    beq L_800CC9A0
    lwz r3, 0x100(r1)
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_800CC980
    lwz r3, 0x0(r3)
    lwz r0, 0x104(r1)
    cmplw r3, r0
    bne L_800CC980
    li r4, 0x1
    L_800CC980:
    clrlwi. r0, r4, 24
    beq L_800CC990
    lwz r3, 0x100(r1)
    b L_800CC994
    L_800CC990:
    li r3, 0x0
    L_800CC994:
    fmr f1, f30
    li r4, 0x0
    bl fn_800D59A0
    L_800CC9A0:
    cmplwi r25, 0x0
    bne L_800CCAF8
    lwz r5, 0x108(r1)
    li r3, 0x0
    lwz r4, 0x10c(r1)
    cmplwi r5, 0x0
    stw r5, 0xf8(r1)
    stw r4, 0xfc(r1)
    beq L_800CC9D4
    lwz r0, 0x0(r5)
    cmplw r0, r4
    bne L_800CC9D4
    li r3, 0x1
    L_800CC9D4:
    clrlwi. r0, r3, 24
    beq L_800CCB6C
    cmplwi r30, 0x0
    beq L_800CCA4C
    lfs f11, 0x38(r30)
    addi r6, r1, 0x1f4
    lfs f10, 0x34(r30)
    lfs f9, 0x30(r30)
    lfs f8, 0x28(r30)
    lfs f7, 0x24(r30)
    lfs f6, 0x20(r30)
    lfs f5, 0x18(r30)
    lfs f4, 0x14(r30)
    lfs f3, 0x10(r30)
    lfs f2, 0x8(r30)
    lfs f1, 0x4(r30)
    lfs f0, 0x0(r30)
    stfs f0, 0x1f4(r1)
    stfs f1, 0x1f8(r1)
    stfs f2, 0x1fc(r1)
    stfs f3, 0x200(r1)
    stfs f4, 0x204(r1)
    stfs f5, 0x208(r1)
    stfs f6, 0x20c(r1)
    stfs f7, 0x210(r1)
    stfs f8, 0x214(r1)
    stfs f9, 0x218(r1)
    stfs f10, 0x21c(r1)
    stfs f11, 0x220(r1)
    b L_800CCA54
    L_800CCA4C:
    lis r3, lbl_802D270C@ha
    addi r6, r3, lbl_802D270C@l
    L_800CCA54:
    lwz r5, 0x0(r6)
    li r4, 0x0
    lwz r0, 0x4(r6)
    lwz r3, 0xf8(r1)
    stw r5, 0x1c4(r1)
    cmplwi r3, 0x0
    stw r0, 0x1c8(r1)
    lwz r5, 0x8(r6)
    lwz r0, 0xc(r6)
    stw r5, 0x1cc(r1)
    stw r0, 0x1d0(r1)
    lwz r5, 0x10(r6)
    lwz r0, 0x14(r6)
    stw r5, 0x1d4(r1)
    stw r0, 0x1d8(r1)
    lwz r5, 0x18(r6)
    lwz r0, 0x1c(r6)
    stw r5, 0x1dc(r1)
    stw r0, 0x1e0(r1)
    lwz r5, 0x20(r6)
    lwz r0, 0x24(r6)
    stw r5, 0x1e4(r1)
    stw r0, 0x1e8(r1)
    lwz r5, 0x28(r6)
    lwz r0, 0x2c(r6)
    stw r5, 0x1ec(r1)
    stw r0, 0x1f0(r1)
    beq L_800CCAD8
    lwz r3, 0x0(r3)
    lwz r0, 0xfc(r1)
    cmplw r3, r0
    bne L_800CCAD8
    li r4, 0x1
    L_800CCAD8:
    clrlwi. r0, r4, 24
    beq L_800CCAE8
    lwz r3, 0xf8(r1)
    b L_800CCAEC
    L_800CCAE8:
    li r3, 0x0
    L_800CCAEC:
    addi r4, r1, 0x1c4
    bl fn_800D63C8
    b L_800CCB6C
    L_800CCAF8:
    lwz r5, 0x108(r1)
    li r3, 0x0
    lwz r4, 0x10c(r1)
    cmplwi r5, 0x0
    stw r5, 0xf0(r1)
    stw r4, 0xf4(r1)
    beq L_800CCB24
    lwz r0, 0x0(r5)
    cmplw r0, r4
    bne L_800CCB24
    li r3, 0x1
    L_800CCB24:
    clrlwi. r0, r3, 24
    beq L_800CCB6C
    lwz r3, 0xf0(r1)
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_800CCB50
    lwz r3, 0x0(r3)
    lwz r0, 0xf4(r1)
    cmplw r3, r0
    bne L_800CCB50
    li r4, 0x1
    L_800CCB50:
    clrlwi. r0, r4, 24
    beq L_800CCB60
    lwz r3, 0xf0(r1)
    b L_800CCB64
    L_800CCB60:
    li r3, 0x0
    L_800CCB64:
    mr r4, r30
    bl fn_800D6560
    L_800CCB6C:
    lfs f0, lbl_8038938C
    fcmpo cr0, f31, f0
    ble L_800CCBF0
    lwz r5, 0x108(r1)
    li r3, 0x0
    lwz r4, 0x10c(r1)
    cmplwi r5, 0x0
    stw r5, 0xe8(r1)
    stw r4, 0xec(r1)
    beq L_800CCBA4
    lwz r0, 0x0(r5)
    cmplw r0, r4
    bne L_800CCBA4
    li r3, 0x1
    L_800CCBA4:
    clrlwi. r0, r3, 24
    beq L_800CCC8C
    lwz r3, 0xe8(r1)
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_800CCBD0
    lwz r3, 0x0(r3)
    lwz r0, 0xec(r1)
    cmplw r3, r0
    bne L_800CCBD0
    li r4, 0x1
    L_800CCBD0:
    clrlwi. r0, r4, 24
    beq L_800CCBE0
    lwz r3, 0xe8(r1)
    b L_800CCBE4
    L_800CCBE0:
    li r3, 0x0
    L_800CCBE4:
    fmr f1, f31
    bl fn_800D5B6C
    b L_800CCC8C
    L_800CCBF0:
    lbz r3, 0x6(r29)
    cmplwi r3, 0x0
    beq L_800CCC8C
    lis r0, 0x4330
    lwz r5, 0x108(r1)
    stw r3, 0x714(r1)
    li r3, 0x0
    lwz r4, 0x10c(r1)
    cmplwi r5, 0x0
    stw r0, 0x710(r1)
    lfd f1, lbl_80389398
    lfd f0, 0x710(r1)
    lfs f2, lbl_803893DC
    fsubs f0, f0, f1
    stw r5, 0xe0(r1)
    stw r4, 0xe4(r1)
    fmuls f1, f2, f0
    beq L_800CCC48
    lwz r0, 0x0(r5)
    cmplw r0, r4
    bne L_800CCC48
    li r3, 0x1
    L_800CCC48:
    clrlwi. r0, r3, 24
    beq L_800CCC8C
    lwz r3, 0xe0(r1)
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_800CCC74
    lwz r3, 0x0(r3)
    lwz r0, 0xe4(r1)
    cmplw r3, r0
    bne L_800CCC74
    li r4, 0x1
    L_800CCC74:
    clrlwi. r0, r4, 24
    beq L_800CCC84
    lwz r3, 0xe0(r1)
    b L_800CCC88
    L_800CCC84:
    li r3, 0x0
    L_800CCC88:
    bl fn_800D5B6C
    L_800CCC8C:
    lbz r3, 0x7(r29)
    cmplwi r3, 0x0
    beq L_800CCD2C
    lis r0, 0x4330
    lwz r5, 0x108(r1)
    stw r3, 0x714(r1)
    li r3, 0x0
    lwz r4, 0x10c(r1)
    cmplwi r5, 0x0
    stw r0, 0x710(r1)
    lfd f1, lbl_80389398
    lfd f0, 0x710(r1)
    lfs f2, lbl_803893DC
    fsubs f0, f0, f1
    stw r5, 0xd8(r1)
    stw r4, 0xdc(r1)
    fmuls f1, f2, f0
    beq L_800CCCE4
    lwz r0, 0x0(r5)
    cmplw r0, r4
    bne L_800CCCE4
    li r3, 0x1
    L_800CCCE4:
    clrlwi. r0, r3, 24
    beq L_800CCD2C
    lwz r3, 0xd8(r1)
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_800CCD10
    lwz r3, 0x0(r3)
    lwz r0, 0xdc(r1)
    cmplw r3, r0
    bne L_800CCD10
    li r4, 0x1
    L_800CCD10:
    clrlwi. r0, r4, 24
    beq L_800CCD20
    lwz r3, 0xd8(r1)
    b L_800CCD24
    L_800CCD20:
    li r3, 0x0
    L_800CCD24:
    li r4, -0x1
    bl fn_800D5810
    L_800CCD2C:
    lwz r5, 0x108(r1)
    li r3, 0x0
    lwz r4, 0x10c(r1)
    cmplwi r5, 0x0
    stw r5, 0xd0(r1)
    stw r4, 0xd4(r1)
    beq L_800CCD58
    lwz r0, 0x0(r5)
    cmplw r0, r4
    bne L_800CCD58
    li r3, 0x1
    L_800CCD58:
    clrlwi. r0, r3, 24
    beq L_800CCE18
    lwz r3, 0xd0(r1)
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_800CCD84
    lwz r3, 0x0(r3)
    lwz r0, 0xd4(r1)
    cmplw r3, r0
    bne L_800CCD84
    li r4, 0x1
    L_800CCD84:
    clrlwi. r0, r4, 24
    beq L_800CCD94
    lwz r3, 0xd0(r1)
    b L_800CCD98
    L_800CCD94:
    li r3, 0x0
    L_800CCD98:
    lhz r0, 0x44(r3)
    ori r0, r0, 0x8
    sth r0, 0x44(r3)
    b L_800CCE18
    L_800CCDA8:
    lha r4, 0x0(r29)
    mr r3, r25
    mr r5, r30
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fn_800CFAD4
    b L_800CCE18
    L_800CCDC8:
    lha r4, 0x0(r29)
    mr r3, r25
    lfs f1, lbl_803893D4
    mr r5, r30
    li r6, 0x0
    li r7, 0x0
    bl fn_800CF3D0
    b L_800CCE18
    L_800CCDE8:
    lha r4, 0x0(r29)
    mr r3, r25
    lbz r5, 0x3(r29)
    addi r6, r1, 0x1a0
    lfs f1, lbl_803893D4
    addi r7, r1, 0x190
    li r8, 0x0
    bl fn_800CDEF4
    b L_800CCE18
    L_800CCE0C:
    lfs f1, lbl_803893D4
    addi r3, r1, 0x1a0
    bl fn_800CAA44
    L_800CCE18:
    lwz r3, 0x108(r1)
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_800CCE3C
    lwz r3, 0x0(r3)
    lwz r0, 0x10c(r1)
    cmplw r3, r0
    bne L_800CCE3C
    li r4, 0x1
    L_800CCE3C:
    clrlwi. r0, r4, 24
    beq L_800CDE74
    lha r0, 0x0(r29)
    cmpwi r0, 0x19a
    beq L_800CD328
    bge L_800CCE98
    cmpwi r0, 0xc7
    beq L_800CD958
    bge L_800CCE80
    cmpwi r0, 0x49
    beq L_800CD8B0
    bge L_800CDE74
    cmpwi r0, 0x1b
    bge L_800CDE74
    cmpwi r0, 0x17
    bge L_800CDDD4
    b L_800CDE74
    L_800CCE80:
    cmpwi r0, 0x14f
    beq L_800CDD30
    bge L_800CDE74
    cmpwi r0, 0x11b
    beq L_800CD3D0
    b L_800CDE74
    L_800CCE98:
    cmpwi r0, 0x226
    bge L_800CCEC4
    cmpwi r0, 0x1b1
    beq L_800CDAC8
    bge L_800CCEB8
    cmpwi r0, 0x19c
    beq L_800CCEE4
    b L_800CDE74
    L_800CCEB8:
    cmpwi r0, 0x221
    bge L_800CDDD4
    b L_800CDE74
    L_800CCEC4:
    cmpwi r0, 0x28a
    beq L_800CDBD8
    bge L_800CDE74
    cmpwi r0, 0x234
    bge L_800CDE74
    cmpwi r0, 0x22f
    bge L_800CDDD4
    b L_800CDE74
    L_800CCEE4:
    addi r3, r1, 0x180
    addi r4, r1, 0x170
    li r5, 0x0
    bl fn_800B0F14
    lfs f2, 0x184(r1)
    lfs f0, 0x34(r30)
    lfs f1, 0x180(r1)
    fsubs f3, f2, f0
    lfs f0, 0x30(r30)
    lfs f2, 0x188(r1)
    fsubs f1, f1, f0
    lfs f0, 0x38(r30)
    frsp f6, f3
    fsubs f4, f2, f0
    lfs f5, lbl_8038938C
    frsp f7, f1
    fmuls f0, f6, f6
    stfs f1, 0x134(r1)
    frsp f2, f4
    fmuls f1, f7, f7
    stfs f3, 0x138(r1)
    fmuls f2, f2, f2
    stfs f4, 0x13c(r1)
    fadds f0, f1, f0
    fadds f1, f2, f0
    fcmpu cr0, f1, f5
    beq L_800CCF6C
    fcmpu cr0, f5, f1
    bne L_800CCF60
    lfd f0, lbl_803893E0
    b L_800CCF68
    L_800CCF60:
    frsqrte f0, f1
    fmul f0, f1, f0
    L_800CCF68:
    frsp f5, f0
    L_800CCF6C:
    lhz r3, 0x4(r29)
    lis r0, 0x4330
    stw r0, 0x710(r1)
    lfd f2, lbl_80389398
    stw r3, 0x714(r1)
    lfs f1, lbl_80389394
    lfd f0, 0x710(r1)
    lfs f3, lbl_803893E8
    fsubs f2, f0, f2
    lfs f0, lbl_803893EC
    fdivs f1, f2, f1
    fmuls f3, f3, f1
    fmuls f0, f0, f1
    fcmpo cr0, f5, f3
    bge L_800CCFB0
    lfs f0, lbl_803893F0
    b L_800CCFD4
    L_800CCFB0:
    fcmpo cr0, f5, f0
    bge L_800CCFD0
    fsubs f1, f0, f5
    lfs f2, lbl_803893F0
    fsubs f0, f0, f3
    fmuls f1, f2, f1
    fdivs f0, f1, f0
    b L_800CCFD4
    L_800CCFD0:
    lfs f0, lbl_8038938C
    L_800CCFD4:
    fctiwz f0, f0
    lwz r5, 0x108(r1)
    lwz r4, 0x10c(r1)
    li r3, 0x0
    cmplwi r5, 0x0
    stw r5, 0xc8(r1)
    stfd f0, 0x718(r1)
    stw r4, 0xcc(r1)
    lwz r26, 0x71c(r1)
    beq L_800CD00C
    lwz r0, 0x0(r5)
    cmplw r0, r4
    bne L_800CD00C
    li r3, 0x1
    L_800CD00C:
    clrlwi. r0, r3, 24
    beq L_800CD05C
    lwz r3, 0xc8(r1)
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_800CD038
    lwz r3, 0x0(r3)
    lwz r0, 0xcc(r1)
    cmplw r3, r0
    bne L_800CD038
    li r4, 0x1
    L_800CD038:
    clrlwi. r0, r4, 24
    beq L_800CD048
    lwz r3, 0xc8(r1)
    b L_800CD04C
    L_800CD048:
    li r3, 0x0
    L_800CD04C:
    lfs f1, lbl_803893B8
    li r4, 0x0
    lfs f2, lbl_803893D4
    bl fn_800D59A0
    L_800CD05C:
    lis r3, 0x6666
    lhz r4, 0x4(r29)
    addi r0, r3, 0x6667
    mulhw r0, r0, r4
    srawi r0, r0, 2
    srwi r3, r0, 31
    add r0, r0, r3
    mulli r0, r0, 0xa
    subf r0, r0, r4
    cmpwi r0, 0x1
    bne L_800CD1DC
    lwz r4, lbl_8038B69C
    extrwi r3, r26, 7, 24
    lwz r5, 0x108(r1)
    addi r0, r3, 0x80
    stw r4, 0x44(r1)
    li r3, 0xff
    lwz r4, 0x10c(r1)
    li r7, 0x73
    li r6, 0x5a
    stb r3, 0x44(r1)
    cmplwi r5, 0x0
    li r3, 0x0
    stb r7, 0x45(r1)
    stb r6, 0x46(r1)
    stb r0, 0x47(r1)
    stw r5, 0x78(r1)
    stw r4, 0x7c(r1)
    beq L_800CD0E0
    lwz r0, 0x0(r5)
    cmplw r0, r4
    bne L_800CD0E0
    li r3, 0x1
    L_800CD0E0:
    clrlwi. r0, r3, 24
    beq L_800CD134
    lwz r3, 0x78(r1)
    addi r4, r1, 0x28
    lwz r0, 0x44(r1)
    li r5, 0x0
    cmplwi r3, 0x0
    stw r0, 0x28(r1)
    beq L_800CD118
    lwz r3, 0x0(r3)
    lwz r0, 0x7c(r1)
    cmplw r3, r0
    bne L_800CD118
    li r5, 0x1
    L_800CD118:
    clrlwi. r0, r5, 24
    beq L_800CD128
    lwz r3, 0x78(r1)
    b L_800CD12C
    L_800CD128:
    li r3, 0x0
    L_800CD12C:
    li r5, -0x1
    bl fn_800D5908
    L_800CD134:
    lwz r0, lbl_8038B69C
    li r3, 0xff
    lwz r5, 0x108(r1)
    li r6, 0x73
    stw r0, 0x40(r1)
    li r0, 0x5a
    lwz r4, 0x10c(r1)
    cmplwi r5, 0x0
    stb r3, 0x40(r1)
    li r3, 0x0
    stb r6, 0x41(r1)
    stb r0, 0x42(r1)
    stb r26, 0x43(r1)
    stw r5, 0x70(r1)
    stw r4, 0x74(r1)
    beq L_800CD184
    lwz r0, 0x0(r5)
    cmplw r0, r4
    bne L_800CD184
    li r3, 0x1
    L_800CD184:
    clrlwi. r0, r3, 24
    beq L_800CDE74
    lwz r3, 0x70(r1)
    addi r4, r1, 0x24
    lwz r0, 0x40(r1)
    li r5, 0x0
    cmplwi r3, 0x0
    stw r0, 0x24(r1)
    beq L_800CD1BC
    lwz r3, 0x0(r3)
    lwz r0, 0x74(r1)
    cmplw r3, r0
    bne L_800CD1BC
    li r5, 0x1
    L_800CD1BC:
    clrlwi. r0, r5, 24
    beq L_800CD1CC
    lwz r3, 0x70(r1)
    b L_800CD1D0
    L_800CD1CC:
    li r3, 0x0
    L_800CD1D0:
    li r5, 0x2
    bl fn_800D5908
    b L_800CDE74
    L_800CD1DC:
    lwz r4, lbl_8038B69C
    extrwi r3, r26, 7, 24
    lwz r5, 0x108(r1)
    addi r0, r3, 0x80
    stw r4, 0x3c(r1)
    li r3, 0x78
    lwz r4, 0x10c(r1)
    li r6, 0xff
    cmplwi r5, 0x0
    stb r3, 0x3c(r1)
    stb r3, 0x3d(r1)
    li r3, 0x0
    stb r6, 0x3e(r1)
    stb r0, 0x3f(r1)
    stw r5, 0x68(r1)
    stw r4, 0x6c(r1)
    beq L_800CD230
    lwz r0, 0x0(r5)
    cmplw r0, r4
    bne L_800CD230
    li r3, 0x1
    L_800CD230:
    clrlwi. r0, r3, 24
    beq L_800CD284
    lwz r3, 0x68(r1)
    addi r4, r1, 0x20
    lwz r0, 0x3c(r1)
    li r5, 0x0
    cmplwi r3, 0x0
    stw r0, 0x20(r1)
    beq L_800CD268
    lwz r3, 0x0(r3)
    lwz r0, 0x6c(r1)
    cmplw r3, r0
    bne L_800CD268
    li r5, 0x1
    L_800CD268:
    clrlwi. r0, r5, 24
    beq L_800CD278
    lwz r3, 0x68(r1)
    b L_800CD27C
    L_800CD278:
    li r3, 0x0
    L_800CD27C:
    li r5, -0x1
    bl fn_800D5908
    L_800CD284:
    lwz r3, lbl_8038B69C
    li r6, 0x78
    lwz r5, 0x108(r1)
    li r0, 0xff
    stw r3, 0x38(r1)
    li r3, 0x0
    lwz r4, 0x10c(r1)
    cmplwi r5, 0x0
    stb r6, 0x38(r1)
    stb r6, 0x39(r1)
    stb r0, 0x3a(r1)
    stb r26, 0x3b(r1)
    stw r5, 0x60(r1)
    stw r4, 0x64(r1)
    beq L_800CD2D0
    lwz r0, 0x0(r5)
    cmplw r0, r4
    bne L_800CD2D0
    li r3, 0x1
    L_800CD2D0:
    clrlwi. r0, r3, 24
    beq L_800CDE74
    lwz r3, 0x60(r1)
    addi r4, r1, 0x1c
    lwz r0, 0x38(r1)
    li r5, 0x0
    cmplwi r3, 0x0
    stw r0, 0x1c(r1)
    beq L_800CD308
    lwz r3, 0x0(r3)
    lwz r0, 0x64(r1)
    cmplw r3, r0
    bne L_800CD308
    li r5, 0x1
    L_800CD308:
    clrlwi. r0, r5, 24
    beq L_800CD318
    lwz r3, 0x60(r1)
    b L_800CD31C
    L_800CD318:
    li r3, 0x0
    L_800CD31C:
    li r5, 0x2
    bl fn_800D5908
    b L_800CDE74
    L_800CD328:
    lwz r0, lbl_8038B69C
    li r7, 0xff
    lwz r5, 0x108(r1)
    li r6, 0x6e
    stw r0, 0x34(r1)
    li r0, 0x32
    lwz r4, 0x10c(r1)
    cmplwi r5, 0x0
    stb r7, 0x34(r1)
    li r3, 0x0
    stb r6, 0x35(r1)
    stb r0, 0x36(r1)
    stb r7, 0x37(r1)
    stw r5, 0x58(r1)
    stw r4, 0x5c(r1)
    beq L_800CD378
    lwz r0, 0x0(r5)
    cmplw r0, r4
    bne L_800CD378
    li r3, 0x1
    L_800CD378:
    clrlwi. r0, r3, 24
    beq L_800CDE74
    lwz r3, 0x58(r1)
    addi r4, r1, 0x18
    lwz r0, 0x34(r1)
    li r5, 0x0
    cmplwi r3, 0x0
    stw r0, 0x18(r1)
    beq L_800CD3B0
    lwz r3, 0x0(r3)
    lwz r0, 0x5c(r1)
    cmplw r3, r0
    bne L_800CD3B0
    li r5, 0x1
    L_800CD3B0:
    clrlwi. r0, r5, 24
    beq L_800CD3C0
    lwz r3, 0x58(r1)
    b L_800CD3C4
    L_800CD3C0:
    li r3, 0x0
    L_800CD3C4:
    li r5, -0x1
    bl fn_800D5908
    b L_800CDE74
    L_800CD3D0:
    lwz r5, 0x108(r1)
    li r3, 0x0
    lwz r4, 0x10c(r1)
    cmplwi r5, 0x0
    stw r5, 0xc0(r1)
    stw r4, 0xc4(r1)
    beq L_800CD3FC
    lwz r0, 0x0(r5)
    cmplw r0, r4
    bne L_800CD3FC
    li r3, 0x1
    L_800CD3FC:
    clrlwi. r0, r3, 24
    beq L_800CD444
    lwz r3, 0xc0(r1)
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_800CD428
    lwz r3, 0x0(r3)
    lwz r0, 0xc4(r1)
    cmplw r3, r0
    bne L_800CD428
    li r4, 0x1
    L_800CD428:
    clrlwi. r0, r4, 24
    beq L_800CD438
    lwz r3, 0xc0(r1)
    b L_800CD43C
    L_800CD438:
    li r3, 0x0
    L_800CD43C:
    lfs f1, lbl_803893F4
    bl fn_800D5B64
    L_800CD444:
    lis r3, lbl_802D3FE0@ha
    li r25, 0x0
    addi r29, r3, lbl_802D3FE0@l
    li r26, lbl_80386170@l
    L_800CD454:
    li r0, lbl_80386170@l
    cmplwi r0, 0x0
    beq L_800CD478
    li r3, 0x0
    stw r3, lbl_80386170
    b L_800CD470
    b L_800CD474
    L_800CD470:
    li r0, -0x1
    L_800CD474:
    stw r0, 0x4(r26)
    L_800CD478:
    lwz r23, lbl_80386178
    cmplwi r23, 0x0
    beq L_800CD5C0
    lis r3, lbl_802B2900@ha
    lhz r24, 0x540(r29)
    addi r3, r3, lbl_802B2900@l
    mr r4, r23
    li r5, -0x1
    li r6, 0x400
    bl fn_8003D1D4
    mr. r27, r3
    bne L_800CD4B0
    li r27, 0x0
    b L_800CD4EC
    L_800CD4B0:
    lwz r4, lbl_803862B4
    slwi r0, r24, 2
    addi r5, r23, 0x58
    addi r6, r23, 0x38
    add r4, r4, r0
    li r7, 0x1
    bl fn_800D664C
    lbz r0, 0x1d6(r27)
    cmplwi r0, 0x0
    bne L_800CD4EC
    cmplwi r27, 0x0
    beq L_800CD4E8
    mr r3, r27
    bl fn_800D65BC
    L_800CD4E8:
    li r27, 0x0
    L_800CD4EC:
    cmplwi r27, 0x0
    beq L_800CD5C0
    li r0, lbl_80386170@l
    cmplwi r0, 0x0
    beq L_800CD51C
    cmplwi r27, 0x0
    stw r27, lbl_80386170
    beq L_800CD514
    lwz r0, 0x0(r27)
    b L_800CD518
    L_800CD514:
    li r0, -0x1
    L_800CD518:
    stw r0, 0x4(r26)
    L_800CD51C:
    mr r3, r27
    bl fn_800D56C4
    lwz r0, lbl_80386178
    stw r0, 0x1ac(r27)
    lwz r3, 0x1ac(r27)
    cmplwi r3, 0x0
    beq L_800CD540
    lwz r0, 0x0(r3)
    b L_800CD544
    L_800CD540:
    li r0, -0x1
    L_800CD544:
    stw r0, 0x1b0(r27)
    mr r3, r27
    li r4, 0x0
    bl fn_800D637C
    mr r3, r27
    li r4, 0x0
    li r5, 0x0
    bl fn_800D631C
    lfs f1, lbl_803893D4
    mr r3, r27
    bl fn_800D624C
    lwz r0, lbl_8038617C
    cmplwi r0, 0x0
    beq L_800CD588
    lbz r0, 0x46(r27)
    ori r0, r0, 0x1
    stb r0, 0x46(r27)
    L_800CD588:
    lwz r0, lbl_80386180
    cmplwi r0, 0x0
    beq L_800CD5A0
    mr r3, r27
    li r4, 0x0
    bl fn_800D5B34
    L_800CD5A0:
    lfs f1, lbl_8038938C
    mr r3, r27
    lfs f2, lbl_80389390
    li r4, 0x1
    bl fn_800D59A0
    lhz r0, 0x44(r27)
    ori r0, r0, 0x100
    sth r0, 0x44(r27)
    L_800CD5C0:
    lwz r3, lbl_80386170
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_800CD5E4
    lwz r3, 0x0(r3)
    lwz r0, 0x4(r26)
    cmplw r3, r0
    bne L_800CD5E4
    li r4, 0x1
    L_800CD5E4:
    clrlwi. r0, r4, 24
    beq L_800CD8A0
    lwz r3, lbl_80386170
    li r4, 0x0
    lwz r5, lbl_80386174
    cmplwi r3, 0x0
    stw r3, 0xb8(r1)
    stw r5, 0xbc(r1)
    beq L_800CD618
    lwz r0, 0x0(r3)
    cmplw r0, r5
    bne L_800CD618
    li r4, 0x1
    L_800CD618:
    clrlwi. r0, r4, 24
    beq L_800CD658
    cmplwi r3, 0x0
    li r5, 0x0
    beq L_800CD640
    lwz r4, 0x0(r3)
    lwz r0, 0xbc(r1)
    cmplw r4, r0
    bne L_800CD640
    li r5, 0x1
    L_800CD640:
    clrlwi. r0, r5, 24
    beq L_800CD64C
    b L_800CD650
    L_800CD64C:
    li r3, 0x0
    L_800CD650:
    addi r4, r30, 0x30
    bl fn_800D6470
    L_800CD658:
    bl fn_801F9500
    lis r6, 0x4330
    xoris r0, r3, 0x8000
    stw r0, 0x71c(r1)
    xoris r0, r25, 0x8000
    lwz r3, lbl_80386170
    li r4, 0x0
    stw r6, 0x718(r1)
    lfd f5, lbl_80389430
    cmplwi r3, 0x0
    lfd f0, 0x718(r1)
    lfs f4, lbl_803893A0
    fsubs f0, f0, f5
    lwz r5, lbl_80386174
    lfs f1, lbl_803893F8
    stw r0, 0x714(r1)
    fmuls f3, f4, f0
    lfs f2, lbl_8038938C
    stw r6, 0x710(r1)
    lfs f0, lbl_803893FC
    fdivs f3, f3, f1
    lfd f1, 0x710(r1)
    stw r3, 0xb0(r1)
    stw r5, 0xb4(r1)
    fsubs f1, f1, f5
    fadds f2, f2, f3
    fmadds f0, f4, f1, f0
    fadds f1, f0, f2
    beq L_800CD6DC
    lwz r0, 0x0(r3)
    cmplw r0, r5
    bne L_800CD6DC
    li r4, 0x1
    L_800CD6DC:
    clrlwi. r0, r4, 24
    beq L_800CD728
    lfs f0, lbl_8038938C
    fcmpo cr0, f1, f0
    bge L_800CD6F4
    fmr f1, f0
    L_800CD6F4:
    cmplwi r3, 0x0
    li r5, 0x0
    beq L_800CD714
    lwz r4, 0x0(r3)
    lwz r0, 0xb4(r1)
    cmplw r4, r0
    bne L_800CD714
    li r5, 0x1
    L_800CD714:
    clrlwi. r0, r5, 24
    beq L_800CD720
    b L_800CD724
    L_800CD720:
    li r3, 0x0
    L_800CD724:
    bl fn_800D5B80
    L_800CD728:
    lwz r7, 0x10e0(r28)
    lwz r6, 0x10e4(r28)
    lwz r5, 0x10e8(r28)
    lwz r4, 0x10ec(r28)
    lwz r3, 0x10f0(r28)
    lwz r0, 0x10f4(r28)
    stw r7, 0x1ac(r1)
    stw r6, 0x1b0(r1)
    stw r5, 0x1b4(r1)
    stw r4, 0x1b8(r1)
    stw r3, 0x1bc(r1)
    stw r0, 0x1c0(r1)
    bl fn_801F9500
    lis r4, 0x4330
    xoris r0, r3, 0x8000
    stw r0, 0x71c(r1)
    mullw r0, r25, r25
    lfd f5, lbl_80389430
    stw r4, 0x718(r1)
    lfs f1, lbl_803893BC
    lfd f0, 0x718(r1)
    xoris r0, r0, 0x8000
    fsubs f2, f0, f5
    lfs f0, lbl_803893F8
    stw r0, 0x714(r1)
    lfs f3, lbl_8038938C
    fmuls f4, f1, f2
    stw r4, 0x710(r1)
    lfs f2, lbl_803893C8
    lfd f1, 0x710(r1)
    fdivs f4, f4, f0
    lfs f0, lbl_80389400
    fsubs f1, f1, f5
    fadds f3, f3, f4
    fmadds f29, f2, f1, f0
    fadds f0, f29, f3
    fneg f0, f0
    stfs f0, 0x1ac(r1)
    bl fn_801F9500
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x724(r1)
    li r4, 0x0
    lwz r5, lbl_80386170
    stw r0, 0x720(r1)
    lfd f1, lbl_80389430
    cmplwi r5, 0x0
    lfd f0, 0x720(r1)
    lfs f2, lbl_803893BC
    fsubs f3, f0, f1
    lfs f1, lbl_803893F8
    lfs f0, lbl_8038938C
    fmuls f2, f2, f3
    fdivs f1, f2, f1
    fadds f0, f0, f1
    fadds f0, f29, f0
    stfs f0, 0x1b8(r1)
    beq L_800CD824
    lwz r3, 0x0(r5)
    lwz r0, 0x4(r26)
    cmplw r3, r0
    bne L_800CD824
    li r4, 0x1
    L_800CD824:
    clrlwi. r0, r4, 24
    beq L_800CD830
    b L_800CD834
    L_800CD830:
    li r5, 0x0
    L_800CD834:
    lwz r23, 0x1d8(r5)
    li r4, 0x3
    lfs f1, lbl_803893A4
    lfs f2, lbl_80389404
    mr r3, r23
    bl fn_800EFBD0
    lfs f1, lbl_80389400
    mr r3, r23
    addi r5, r1, 0x1ac
    li r4, 0x2
    li r6, 0x7
    li r7, 0x1
    bl fn_800EF1A0
    lfs f1, lbl_803893D0
    mr r3, r23
    lfs f2, lbl_80389408
    li r4, 0x3
    bl fn_800EF830
    mr r3, r23
    li r4, 0xff
    lwz r12, 0x0(r23)
    li r5, 0xff
    li r6, 0x6e
    li r7, 0xff
    lwz r12, 0x1c(r12)
    mtctr r12
    bctrl
    L_800CD8A0:
    addi r25, r25, 0x1
    cmpwi r25, 0x3
    blt L_800CD454
    b L_800CDE74
    L_800CD8B0:
    lwz r0, lbl_8038B69C
    li r3, 0xff
    lwz r5, 0x108(r1)
    li r6, 0x4c
    stw r0, 0x30(r1)
    li r0, 0x7f
    lwz r4, 0x10c(r1)
    cmplwi r5, 0x0
    stb r3, 0x30(r1)
    li r3, 0x0
    stb r6, 0x31(r1)
    stb r0, 0x32(r1)
    stb r0, 0x33(r1)
    stw r5, 0x50(r1)
    stw r4, 0x54(r1)
    beq L_800CD900
    lwz r0, 0x0(r5)
    cmplw r0, r4
    bne L_800CD900
    li r3, 0x1
    L_800CD900:
    clrlwi. r0, r3, 24
    beq L_800CDE74
    lwz r3, 0x50(r1)
    addi r4, r1, 0x14
    lwz r0, 0x30(r1)
    li r5, 0x0
    cmplwi r3, 0x0
    stw r0, 0x14(r1)
    beq L_800CD938
    lwz r3, 0x0(r3)
    lwz r0, 0x54(r1)
    cmplw r3, r0
    bne L_800CD938
    li r5, 0x1
    L_800CD938:
    clrlwi. r0, r5, 24
    beq L_800CD948
    lwz r3, 0x50(r1)
    b L_800CD94C
    L_800CD948:
    li r3, 0x0
    L_800CD94C:
    li r5, -0x1
    bl fn_800D5908
    b L_800CDE74
    L_800CD958:
    lfs f0, lbl_8038940C
    fcmpo cr0, f30, f0
    ble L_800CDA50
    lwz r5, 0x108(r1)
    li r3, 0x0
    lwz r4, 0x10c(r1)
    cmplwi r5, 0x0
    stw r5, 0xa8(r1)
    stw r4, 0xac(r1)
    beq L_800CD990
    lwz r0, 0x0(r5)
    cmplw r0, r4
    bne L_800CD990
    li r3, 0x1
    L_800CD990:
    clrlwi. r0, r3, 24
    beq L_800CD9D8
    lwz r3, 0xa8(r1)
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_800CD9BC
    lwz r3, 0x0(r3)
    lwz r0, 0xac(r1)
    cmplw r3, r0
    bne L_800CD9BC
    li r4, 0x1
    L_800CD9BC:
    clrlwi. r0, r4, 24
    beq L_800CD9CC
    lwz r3, 0xa8(r1)
    b L_800CD9D0
    L_800CD9CC:
    li r3, 0x0
    L_800CD9D0:
    lfs f1, lbl_80389410
    bl fn_800D624C
    L_800CD9D8:
    lwz r5, 0x108(r1)
    li r3, 0x0
    lwz r4, 0x10c(r1)
    cmplwi r5, 0x0
    stw r5, 0xa0(r1)
    stw r4, 0xa4(r1)
    beq L_800CDA04
    lwz r0, 0x0(r5)
    cmplw r0, r4
    bne L_800CDA04
    li r3, 0x1
    L_800CDA04:
    clrlwi. r0, r3, 24
    beq L_800CDA50
    lwz r3, 0xa0(r1)
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_800CDA30
    lwz r3, 0x0(r3)
    lwz r0, 0xa4(r1)
    cmplw r3, r0
    bne L_800CDA30
    li r4, 0x1
    L_800CDA30:
    clrlwi. r0, r4, 24
    beq L_800CDA40
    lwz r3, 0xa0(r1)
    b L_800CDA44
    L_800CDA40:
    li r3, 0x0
    L_800CDA44:
    lhz r0, 0x44(r3)
    rlwinm r0, r0, 0, 29, 27
    sth r0, 0x44(r3)
    L_800CDA50:
    lwz r5, 0x108(r1)
    li r3, 0x0
    lwz r4, 0x10c(r1)
    cmplwi r5, 0x0
    stw r5, 0x98(r1)
    stw r4, 0x9c(r1)
    beq L_800CDA7C
    lwz r0, 0x0(r5)
    cmplw r0, r4
    bne L_800CDA7C
    li r3, 0x1
    L_800CDA7C:
    clrlwi. r0, r3, 24
    beq L_800CDE74
    lwz r3, 0x98(r1)
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_800CDAA8
    lwz r3, 0x0(r3)
    lwz r0, 0x9c(r1)
    cmplw r3, r0
    bne L_800CDAA8
    li r4, 0x1
    L_800CDAA8:
    clrlwi. r0, r4, 24
    beq L_800CDAB8
    lwz r3, 0x98(r1)
    b L_800CDABC
    L_800CDAB8:
    li r3, 0x0
    L_800CDABC:
    lfs f1, lbl_80389414
    bl fn_800D5B5C
    b L_800CDE74
    L_800CDAC8:
    lwz r5, 0x108(r1)
    li r3, 0x0
    lwz r4, 0x10c(r1)
    cmplwi r5, 0x0
    stw r5, 0x90(r1)
    stw r4, 0x94(r1)
    beq L_800CDAF4
    lwz r0, 0x0(r5)
    cmplw r0, r4
    bne L_800CDAF4
    li r3, 0x1
    L_800CDAF4:
    clrlwi. r0, r3, 24
    beq L_800CDE74
    lwz r3, 0x90(r1)
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_800CDB20
    lwz r3, 0x0(r3)
    lwz r0, 0x94(r1)
    cmplw r3, r0
    bne L_800CDB20
    li r4, 0x1
    L_800CDB20:
    clrlwi. r0, r4, 24
    beq L_800CDB30
    lwz r3, 0x90(r1)
    b L_800CDB34
    L_800CDB30:
    li r3, 0x0
    L_800CDB34:
    lwz r3, 0x38(r3)
    lwz r3, 0x0(r3)
    lhz r0, 0x0(r3)
    cmplwi r0, 0x2a5
    bne L_800CDE74
    lwz r3, 0x90(r1)
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_800CDB6C
    lwz r3, 0x0(r3)
    lwz r0, 0x94(r1)
    cmplw r3, r0
    bne L_800CDB6C
    li r4, 0x1
    L_800CDB6C:
    clrlwi. r0, r4, 24
    beq L_800CDB7C
    lwz r3, 0x90(r1)
    b L_800CDB80
    L_800CDB7C:
    li r3, 0x0
    L_800CDB80:
    lbz r0, 0x1d6(r3)
    cmpwi r0, 0x0
    ble L_800CDE74
    lwz r3, 0x90(r1)
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_800CDBB0
    lwz r3, 0x0(r3)
    lwz r0, 0x94(r1)
    cmplw r3, r0
    bne L_800CDBB0
    li r4, 0x1
    L_800CDBB0:
    clrlwi. r0, r4, 24
    beq L_800CDBC0
    lwz r3, 0x90(r1)
    b L_800CDBC4
    L_800CDBC0:
    li r3, 0x0
    L_800CDBC4:
    lwz r3, 0x1d8(r3)
    li r4, 0x15ab
    lfs f1, lbl_803893A0
    bl fn_800D8FC8
    b L_800CDE74
    L_800CDBD8:
    lfs f1, lbl_8038938C
    addi r3, r1, 0x158
    lfs f0, lbl_80389418
    addi r4, r1, 0x164
    stfs f1, 0x164(r1)
    stfs f0, 0x168(r1)
    stfs f1, 0x16c(r1)
    bl fn_80089D18
    lfs f2, 0x158(r1)
    li r3, 0x0
    lfd f7, lbl_80389420
    lfs f0, 0x15c(r1)
    lfs f1, 0x160(r1)
    fmul f2, f2, f7
    lwz r5, 0x108(r1)
    fmul f0, f0, f7
    lwz r4, 0x10c(r1)
    lfs f4, lbl_803893C0
    cmplwi r5, 0x0
    frsp f5, f2
    lfs f6, lbl_803893A4
    frsp f2, f0
    lfs f3, lbl_80389428
    fmuls f0, f5, f4
    stfs f5, 0x158(r1)
    fmul f5, f1, f7
    stfs f2, 0x15c(r1)
    fmuls f2, f2, f4
    frsp f1, f0
    stfs f0, 0x110(r1)
    frsp f5, f5
    frsp f0, f2
    stfs f2, 0x114(r1)
    fmuls f2, f1, f6
    fmuls f7, f5, f4
    stfs f5, 0x160(r1)
    fmuls f5, f0, f6
    frsp f1, f2
    stfs f2, 0x11c(r1)
    frsp f4, f7
    frsp f0, f5
    stfs f7, 0x118(r1)
    fmuls f2, f1, f3
    fmuls f4, f4, f6
    stfs f5, 0x120(r1)
    fmuls f1, f0, f3
    stfs f2, 0x128(r1)
    frsp f0, f4
    stfs f1, 0x12c(r1)
    lwz r7, 0x128(r1)
    fmuls f0, f0, f3
    lwz r6, 0x12c(r1)
    stfs f4, 0x124(r1)
    stfs f0, 0x130(r1)
    lwz r0, 0x130(r1)
    stw r7, 0x14c(r1)
    stw r6, 0x150(r1)
    stw r0, 0x154(r1)
    stw r5, 0x88(r1)
    stw r4, 0x8c(r1)
    beq L_800CDCDC
    lwz r0, 0x0(r5)
    cmplw r0, r4
    bne L_800CDCDC
    li r3, 0x1
    L_800CDCDC:
    clrlwi. r0, r3, 24
    beq L_800CDE74
    lwz r3, 0x88(r1)
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_800CDD08
    lwz r3, 0x0(r3)
    lwz r0, 0x8c(r1)
    cmplw r3, r0
    bne L_800CDD08
    li r4, 0x1
    L_800CDD08:
    clrlwi. r0, r4, 24
    beq L_800CDD18
    lwz r3, 0x88(r1)
    b L_800CDD1C
    L_800CDD18:
    li r3, 0x0
    L_800CDD1C:
    addi r4, r1, 0x14c
    li r5, 0x1
    li r6, 0x0
    bl fn_800D5BC8
    b L_800CDE74
    L_800CDD30:
    lhz r0, 0x4(r29)
    cmplwi r0, 0x2711
    bne L_800CDE74
    lwz r5, 0x108(r1)
    li r3, 0x0
    lwz r7, 0x10f8(r28)
    lwz r6, 0x10fc(r28)
    cmplwi r5, 0x0
    lwz r0, 0x1100(r28)
    lwz r4, 0x10c(r1)
    stw r7, 0x140(r1)
    stw r6, 0x144(r1)
    stw r0, 0x148(r1)
    stw r5, 0x80(r1)
    stw r4, 0x84(r1)
    beq L_800CDD80
    lwz r0, 0x0(r5)
    cmplw r0, r4
    bne L_800CDD80
    li r3, 0x1
    L_800CDD80:
    clrlwi. r0, r3, 24
    beq L_800CDE74
    lwz r3, 0x80(r1)
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_800CDDAC
    lwz r3, 0x0(r3)
    lwz r0, 0x84(r1)
    cmplw r3, r0
    bne L_800CDDAC
    li r4, 0x1
    L_800CDDAC:
    clrlwi. r0, r4, 24
    beq L_800CDDBC
    lwz r3, 0x80(r1)
    b L_800CDDC0
    L_800CDDBC:
    li r3, 0x0
    L_800CDDC0:
    addi r4, r1, 0x140
    li r5, 0x1
    li r6, 0x1
    bl fn_800D5D08
    b L_800CDE74
    L_800CDDD4:
    lwz r0, lbl_8038B69C
    li r6, 0xff
    lwz r5, 0x108(r1)
    li r3, 0x0
    stw r0, 0x2c(r1)
    lbz r0, lbl_803854F0
    cmplwi r5, 0x0
    lwz r4, 0x10c(r1)
    stb r6, 0x2c(r1)
    stb r6, 0x2d(r1)
    stb r6, 0x2e(r1)
    stb r0, 0x2f(r1)
    stw r5, 0x48(r1)
    stw r4, 0x4c(r1)
    beq L_800CDE20
    lwz r0, 0x0(r5)
    cmplw r0, r4
    bne L_800CDE20
    li r3, 0x1
    L_800CDE20:
    clrlwi. r0, r3, 24
    beq L_800CDE74
    lwz r3, 0x48(r1)
    addi r4, r1, 0x10
    lwz r0, 0x2c(r1)
    li r5, 0x0
    cmplwi r3, 0x0
    stw r0, 0x10(r1)
    beq L_800CDE58
    lwz r3, 0x0(r3)
    lwz r0, 0x4c(r1)
    cmplw r3, r0
    bne L_800CDE58
    li r5, 0x1
    L_800CDE58:
    clrlwi. r0, r5, 24
    beq L_800CDE68
    lwz r3, 0x48(r1)
    b L_800CDE6C
    L_800CDE68:
    li r3, 0x0
    L_800CDE6C:
    li r5, -0x1
    bl fn_800D5908
    L_800CDE74:
    li r4, 0x0
    lwz r3, 0x108(r1)
    stw r4, lbl_80386180
    lwz r0, 0x10c(r1)
    stw r4, lbl_8038617C
    stw r3, 0x0(r31)
    stw r0, 0x4(r31)
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lfd f31, -0x10(r10)
    psq_l f30, -0x18(r10), 0, 0
    lfd f30, -0x20(r10)
    psq_l f29, -0x28(r10), 0, 0
    lfd f29, -0x30(r10)
    lmw r23, -0x54(r10)
    lwz r0, 0x4(r10)
    mtlr r0
    mr r1, r10
    blr
}