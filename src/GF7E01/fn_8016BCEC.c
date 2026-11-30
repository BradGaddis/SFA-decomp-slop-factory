#include "types.h"

extern void PSMTXTrans(void);
extern void PSMTXScale(void);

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
extern void fn_8013AD04(void);
extern void fn_8015CE60(void);
extern void fn_8015D214(void);
extern void fn_8015D25C(void);
extern void fn_8015DCC8(void);
extern void fn_8015DD34(void);
extern void fn_8016ADFC(void);
extern void fn_8016B1E8(void);
extern void fn_8016B5B0(void);
extern void fn_80187990(void);
extern void fn_8018964C(void);
extern void fn_801EFB1C(void);

asm void fn_8016BCEC(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x190
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stw r31, -0x14(r12)
    stw r30, -0x18(r12)
    lis r4, lbl_802FA0B0@ha
    lis r5, lbl_802FA2B0@ha
    mr r31, r3
    addi r3, r5, lbl_802FA2B0@l
    addi r4, r4, lbl_802FA0B0@l
    addi r5, r1, 0xe0
    bl fn_8015CE60
    addi r3, r1, 0xa0
    bl fn_8015D25C
    addi r3, r1, 0xe0
    bl fn_8015D214
    bl fn_8015DD34
    bl fn_8015DCC8
    addi r3, r1, 0x120
    bl fn_8015D25C
    addi r3, r1, 0xa0
    bl fn_8015D214
    lfs f1, lbl_8038ACDC
    addi r3, r1, 0x40
    lfs f2, lbl_8038ACE0
    lfs f3, lbl_8038ACC8
    bl PSMTXScale
    lfs f1, lbl_8038ACDC
    addi r3, r1, 0x70
    lfs f3, lbl_8038ACCC
    fmr f2, f1
    bl PSMTXTrans
    addi r3, r1, 0x70
    addi r4, r1, 0x40
    addi r5, r1, 0x10
    bl fn_8013AD04
    lwz r3, 0x88(r31)
    lwz r5, 0x14(r3)
    cmplwi r5, 0x0
    bne L_8016BDA8
    li r0, 0x0
    b L_8016BFE0
    L_8016BDA8:
    lwz r4, 0x10(r3)
    clrlwi. r0, r4, 31
    bne L_8016BE04
    li r5, 0x0
    b L_8016BE10
    b L_8016BE04
    L_8016BDC0:
    cmpwi r0, 0x2
    beq L_8016BDF8
    bge L_8016BDDC
    cmpwi r0, 0x0
    beq L_8016BDE8
    bge L_8016BDF0
    b L_8016BE04
    L_8016BDDC:
    cmpwi r0, 0x4
    bge L_8016BE04
    b L_8016BE00
    L_8016BDE8:
    addi r5, r5, 0x18
    b L_8016BE04
    L_8016BDF0:
    addi r5, r5, 0x18
    b L_8016BE04
    L_8016BDF8:
    addi r5, r5, 0x8
    b L_8016BE04
    L_8016BE00:
    addi r5, r5, 0x8
    L_8016BE04:
    lwz r0, 0x0(r5)
    cmplwi r0, 0x0
    bne L_8016BDC0
    L_8016BE10:
    cmplwi r5, 0x0
    beq L_8016BE70
    lwz r0, 0x14(r5)
    lis r4, lbl_802FA330@ha
    lis r3, lbl_802FA358@ha
    lfs f1, 0x4(r5)
    slwi r0, r0, 2
    addi r4, r4, lbl_802FA330@l
    lfsx f0, r4, r0
    addi r4, r3, lbl_802FA358@l
    lfs f3, lbl_8038ACC8
    addi r3, r31, 0x2c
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
    b L_8016BFDC
    L_8016BE70:
    rlwinm. r0, r4, 0, 30, 30
    bne L_8016BE80
    li r30, 0x0
    b L_8016BED8
    L_8016BE80:
    lwz r30, 0x14(r3)
    b L_8016BECC
    L_8016BE88:
    cmpwi r0, 0x2
    beq L_8016BEC0
    bge L_8016BEA4
    cmpwi r0, 0x0
    beq L_8016BEB0
    bge L_8016BEB8
    b L_8016BECC
    L_8016BEA4:
    cmpwi r0, 0x4
    bge L_8016BECC
    b L_8016BEC8
    L_8016BEB0:
    addi r30, r30, 0x18
    b L_8016BECC
    L_8016BEB8:
    addi r30, r30, 0x18
    b L_8016BECC
    L_8016BEC0:
    addi r30, r30, 0x8
    b L_8016BECC
    L_8016BEC8:
    addi r30, r30, 0x8
    L_8016BECC:
    lwz r0, 0x0(r30)
    cmplwi r0, 0x1
    bne L_8016BE88
    L_8016BED8:
    cmplwi r30, 0x0
    beq L_8016BFD4
    lwz r0, lbl_8038593C
    cmplwi r0, 0x0
    beq L_8016BFBC
    lwz r0, 0x14(r30)
    lwz r3, lbl_80386974
    cmplw r0, r3
    beq L_8016BFBC
    stw r3, 0x14(r30)
    lfs f31, 0x4(r30)
    fmr f1, f31
    bl fn_801EFB1C
    lwz r4, lbl_80386974
    lis r0, 0x4330
    stw r0, 0x160(r1)
    divwu r0, r4, r3
    lfd f2, lbl_8038ACD0
    lfs f0, lbl_8038ACC8
    mullw r0, r0, r3
    subf r0, r0, r4
    stw r0, 0x164(r1)
    lfd f1, 0x160(r1)
    fsubs f1, f1, f2
    fdivs f1, f1, f31
    stfs f1, 0xc(r30)
    lfs f1, 0x4(r30)
    fcmpo cr0, f1, f0
    bge L_8016BF5C
    lfs f1, lbl_8038ACCC
    lfs f0, 0xc(r30)
    fadds f0, f1, f0
    stfs f0, 0xc(r30)
    L_8016BF5C:
    lfs f0, 0x8(r30)
    fabs f1, f0
    bl fn_801EFB1C
    lwz r4, lbl_80386974
    lis r0, 0x4330
    stw r0, 0x160(r1)
    divwu r0, r4, r3
    lfd f3, lbl_8038ACD0
    lfs f1, 0x8(r30)
    lfs f0, lbl_8038ACC8
    mullw r0, r0, r3
    subf r0, r0, r4
    stw r0, 0x164(r1)
    lfd f2, 0x160(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    stfs f1, 0x10(r30)
    lfs f1, 0x8(r30)
    fcmpo cr0, f1, f0
    bge L_8016BFBC
    lfs f1, lbl_8038ACCC
    lfs f0, 0x10(r30)
    fadds f0, f1, f0
    stfs f0, 0x10(r30)
    L_8016BFBC:
    lfs f1, 0xc(r30)
    addi r3, r31, 0x2c
    lfs f2, 0x10(r30)
    lfs f3, lbl_8038ACC8
    bl PSMTXTrans
    b L_8016BFDC
    L_8016BFD4:
    li r0, 0x0
    b L_8016BFE0
    L_8016BFDC:
    li r0, 0x1
    L_8016BFE0:
    cmplwi r0, 0x0
    beq L_8016BFF8
    addi r3, r1, 0x10
    addi r4, r31, 0x2c
    mr r5, r3
    bl fn_8013AD04
    L_8016BFF8:
    lwz r4, 0x24(r31)
    addi r3, r1, 0x10
    li r5, 0x0
    addi r4, r4, 0x40
    bl fn_80187990
    lwz r0, 0x0(r31)
    addi r3, r1, 0x120
    lwz r4, 0x20(r31)
    li r5, 0x0
    slwi r0, r0, 2
    addi r6, r4, 0x1e
    add r4, r31, r0
    stw r6, 0x94(r4)
    lwz r0, 0x0(r31)
    slwi r0, r0, 2
    add r4, r31, r0
    lwz r4, 0x94(r4)
    bl fn_8018964C
    lwz r0, 0x0(r31)
    lwz r3, 0x80(r31)
    slwi r0, r0, 2
    lwzx r0, r3, r0
    cmpwi r0, 0xd
    beq L_8016C05C
    b L_8016C070
    L_8016C05C:
    lis r4, fn_8016ADFC@ha
    mr r3, r31
    addi r4, r4, fn_8016ADFC@l
    bl fn_8016B5B0
    b L_8016C080
    L_8016C070:
    lis r4, fn_8016ADFC@ha
    mr r3, r31
    addi r4, r4, fn_8016ADFC@l
    bl fn_8016B1E8
    L_8016C080:
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lwz r0, 0x4(r10)
    lfd f31, -0x10(r10)
    lwz r31, -0x14(r10)
    lwz r30, -0x18(r10)
    mtlr r0
    mr r1, r10
    blr
}