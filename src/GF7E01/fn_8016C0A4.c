#include "types.h"

extern void PSMTXTrans(void);
extern void PSMTXScale(void);

extern u8 lbl_802FA0B0;
extern u8 lbl_802FA330;
extern u8 lbl_802FA358;
extern u8 lbl_8038593C;
extern u8 lbl_80386974;
extern u8 lbl_8038ACC8;
extern u8 lbl_8038ACCC;
extern u8 lbl_8038ACD0;
extern u8 lbl_8038ACDC;
extern u8 lbl_8038ACE0;
extern u8 lbl_8038ACE4;
extern u8 lbl_8038ACE8;
extern void fn_8012F134(void);
extern void fn_8013AD04(void);
extern void fn_8013B38C(void);
extern void fn_8015CDF8(void);
extern void fn_8015D214(void);
extern void fn_8015D25C(void);
extern void fn_8015EA1C(void);
extern void fn_8015EAE8(void);
extern void fn_8016B1E8(void);
extern void fn_8016B5B0(void);
extern void fn_8016BC80(void);
extern void fn_80187990(void);
extern void fn_80189934(void);
extern void fn_801EFB1C(void);

/* Transcription of the retail listing: one asm block per .fn, verbatim.
   mwcc inline asm cannot spell @sda21, so an SDA load is written
   sym@l(r0), which assembles to the identical word and relocation.
   Post: adopt_symtab -> adopt_sections -> reloc_table_adopt. */

asm void fn_8016C0A4(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x160
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stmw r25, -0x2c(r12)
    mr r29, r3
    addi r3, r1, 0xe0
    lwz r4, 0x88(r29)
    lwz r31, 0x8c(r29)
    lbz r0, 0x19(r4)
    lwz r4, 0x1c(r31)
    slwi r0, r0, 3
    add r30, r4, r0
    lwz r27, 0x0(r30)
    bl fn_8015D25C
    lis r3, lbl_802FA0B0@ha
    lfsu f2, lbl_802FA0B0@l(r3)
    lfs f0, lbl_8038ACE8@l(r0)
    lfs f1, 0x14(r3)
    lfs f3, 0x28(r3)
    fmuls f1, f2, f1
    fmuls f1, f3, f1
    fcmpo cr0, f1, f0
    bge _L8016C124
    lfs f0, lbl_8038ACE4@l(r0)
    stfs f0, 0x28(r3)
    stfs f0, 0x14(r3)
    stfs f0, 0x0(r3)
    _L8016C124:
    lwz r3, 0x24(r31)
    cmplwi r3, 0x0
    beq _L8016C1E8
    lbz r0, 0xa(r3)
    extsb. r0, r0
    beq _L8016C1E8
    lis r3, 0xa07
    addi r0, r3, 0xa07
    mtspr GQR5, r0
    lwz r26, 0x60(r31)
    bl fn_8015CDF8
    li r28, 0x0
    b _L8016C1CC
    _L8016C158:
    psq_l f0, 0x0(r26), 1, 5
    stfs f0, 0x1c(r1)
    psq_l f0, 0x2(r26), 1, 5
    stfs f0, 0x20(r1)
    psq_l f0, 0x4(r26), 1, 5
    stfs f0, 0x24(r1)
    psq_l f0, 0x6(r26), 1, 5
    stfs f0, 0x10(r1)
    psq_l f0, 0x8(r26), 1, 5
    stfs f0, 0x14(r1)
    psq_l f0, 0xa(r26), 1, 5
    addi r3, r1, 0x40
    addi r4, r1, 0x1c
    stfs f0, 0x18(r1)
    bl fn_8015EA1C
    addi r3, r1, 0x34
    addi r4, r1, 0x10
    bl fn_8015EAE8
    addi r3, r1, 0x40
    addi r4, r1, 0x34
    addi r5, r1, 0x28
    bl fn_8013B38C
    lfs f0, 0x2c(r1)
    addi r28, r28, 0x1
    addi r26, r26, 0xc
    stfs f0, 0x4(r27)
    lfs f0, 0x28(r1)
    stfs f0, 0x0(r27)
    addi r27, r27, 0x8
    _L8016C1CC:
    lhz r0, 0x64(r31)
    cmpw r28, r0
    blt _L8016C158
    lis r3, 0x7
    addi r0, r3, 0x7
    mtspr GQR5, r0
    b _L8016C250
    _L8016C1E8:
    lwz r26, 0x60(r31)
    lwz r25, 0x68(r31)
    bl fn_8015CDF8
    li r28, 0x0
    b _L8016C244
    _L8016C1FC:
    mr r4, r26
    addi r3, r1, 0x40
    bl fn_8015EA1C
    mr r4, r25
    addi r3, r1, 0x34
    bl fn_8015EAE8
    addi r3, r1, 0x40
    addi r4, r1, 0x34
    addi r5, r1, 0x28
    bl fn_8013B38C
    lfs f0, 0x2c(r1)
    addi r28, r28, 0x1
    addi r26, r26, 0xc
    addi r25, r25, 0xc
    stfs f0, 0x4(r27)
    lfs f0, 0x28(r1)
    stfs f0, 0x0(r27)
    addi r27, r27, 0x8
    _L8016C244:
    lhz r0, 0x64(r31)
    cmpw r28, r0
    blt _L8016C1FC
    _L8016C250:
    addi r3, r1, 0xe0
    bl fn_8015D214
    lhz r0, 0x4(r30)
    lwz r3, 0x0(r30)
    slwi r4, r0, 3
    bl fn_8012F134
    bl fn_80189934
    lfs f1, lbl_8038ACDC@l(r0)
    addi r3, r1, 0x7c
    lfs f2, lbl_8038ACE0@l(r0)
    lfs f3, lbl_8038ACC8@l(r0)
    bl PSMTXScale
    lfs f1, lbl_8038ACDC@l(r0)
    addi r3, r1, 0xac
    lfs f3, lbl_8038ACCC@l(r0)
    fmr f2, f1
    bl PSMTXTrans
    addi r3, r1, 0xac
    addi r4, r1, 0x7c
    addi r5, r1, 0x4c
    bl fn_8013AD04
    lwz r3, 0x88(r29)
    lwz r5, 0x14(r3)
    cmplwi r5, 0x0
    bne _L8016C2BC
    li r0, 0x0
    b _L8016C4F4
    _L8016C2BC:
    lwz r4, 0x10(r3)
    clrlwi. r0, r4, 31
    bne _L8016C318
    li r5, 0x0
    b _L8016C324
    b _L8016C318
    _L8016C2D4:
    cmpwi r0, 0x2
    beq _L8016C30C
    bge _L8016C2F0
    cmpwi r0, 0x0
    beq _L8016C2FC
    bge _L8016C304
    b _L8016C318
    _L8016C2F0:
    cmpwi r0, 0x4
    bge _L8016C318
    b _L8016C314
    _L8016C2FC:
    addi r5, r5, 0x18
    b _L8016C318
    _L8016C304:
    addi r5, r5, 0x18
    b _L8016C318
    _L8016C30C:
    addi r5, r5, 0x8
    b _L8016C318
    _L8016C314:
    addi r5, r5, 0x8
    _L8016C318:
    lwz r0, 0x0(r5)
    cmplwi r0, 0x0
    bne _L8016C2D4
    _L8016C324:
    cmplwi r5, 0x0
    beq _L8016C384
    lwz r0, 0x14(r5)
    lis r4, lbl_802FA330@ha
    lis r3, lbl_802FA358@ha
    lfs f1, 0x4(r5)
    slwi r0, r0, 2
    addi r4, r4, lbl_802FA330@l
    lfsx f0, r4, r0
    addi r4, r3, lbl_802FA358@l
    lfs f3, lbl_8038ACC8@l(r0)
    addi r3, r29, 0x2c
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
    b _L8016C4F0
    _L8016C384:
    rlwinm. r0, r4, 0, 30, 30
    bne _L8016C394
    li r30, 0x0
    b _L8016C3EC
    _L8016C394:
    lwz r30, 0x14(r3)
    b _L8016C3E0
    _L8016C39C:
    cmpwi r0, 0x2
    beq _L8016C3D4
    bge _L8016C3B8
    cmpwi r0, 0x0
    beq _L8016C3C4
    bge _L8016C3CC
    b _L8016C3E0
    _L8016C3B8:
    cmpwi r0, 0x4
    bge _L8016C3E0
    b _L8016C3DC
    _L8016C3C4:
    addi r30, r30, 0x18
    b _L8016C3E0
    _L8016C3CC:
    addi r30, r30, 0x18
    b _L8016C3E0
    _L8016C3D4:
    addi r30, r30, 0x8
    b _L8016C3E0
    _L8016C3DC:
    addi r30, r30, 0x8
    _L8016C3E0:
    lwz r0, 0x0(r30)
    cmplwi r0, 0x1
    bne _L8016C39C
    _L8016C3EC:
    cmplwi r30, 0x0
    beq _L8016C4E8
    lwz r0, lbl_8038593C@l(r0)
    cmplwi r0, 0x0
    beq _L8016C4D0
    lwz r0, 0x14(r30)
    lwz r3, lbl_80386974@l(r0)
    cmplw r0, r3
    beq _L8016C4D0
    stw r3, 0x14(r30)
    lfs f31, 0x4(r30)
    fmr f1, f31
    bl fn_801EFB1C
    lwz r4, lbl_80386974@l(r0)
    lis r0, 0x4330
    stw r0, 0x120(r1)
    divwu r0, r4, r3
    lfd f2, lbl_8038ACD0@l(r0)
    lfs f0, lbl_8038ACC8@l(r0)
    mullw r0, r0, r3
    subf r0, r0, r4
    stw r0, 0x124(r1)
    lfd f1, 0x120(r1)
    fsubs f1, f1, f2
    fdivs f1, f1, f31
    stfs f1, 0xc(r30)
    lfs f1, 0x4(r30)
    fcmpo cr0, f1, f0
    bge _L8016C470
    lfs f1, lbl_8038ACCC@l(r0)
    lfs f0, 0xc(r30)
    fadds f0, f1, f0
    stfs f0, 0xc(r30)
    _L8016C470:
    lfs f0, 0x8(r30)
    fabs f1, f0
    bl fn_801EFB1C
    lwz r4, lbl_80386974@l(r0)
    lis r0, 0x4330
    stw r0, 0x120(r1)
    divwu r0, r4, r3
    lfd f3, lbl_8038ACD0@l(r0)
    lfs f1, 0x8(r30)
    lfs f0, lbl_8038ACC8@l(r0)
    mullw r0, r0, r3
    subf r0, r0, r4
    stw r0, 0x124(r1)
    lfd f2, 0x120(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    stfs f1, 0x10(r30)
    lfs f1, 0x8(r30)
    fcmpo cr0, f1, f0
    bge _L8016C4D0
    lfs f1, lbl_8038ACCC@l(r0)
    lfs f0, 0x10(r30)
    fadds f0, f1, f0
    stfs f0, 0x10(r30)
    _L8016C4D0:
    lfs f1, 0xc(r30)
    addi r3, r29, 0x2c
    lfs f2, 0x10(r30)
    lfs f3, lbl_8038ACC8@l(r0)
    bl PSMTXTrans
    b _L8016C4F0
    _L8016C4E8:
    li r0, 0x0
    b _L8016C4F4
    _L8016C4F0:
    li r0, 0x1
    _L8016C4F4:
    cmplwi r0, 0x0
    beq _L8016C50C
    addi r3, r1, 0x4c
    addi r4, r29, 0x2c
    mr r5, r3
    bl fn_8013AD04
    _L8016C50C:
    lwz r4, 0x24(r29)
    addi r3, r1, 0x4c
    li r5, 0x0
    addi r4, r4, 0x40
    bl fn_80187990
    lwz r0, 0x0(r29)
    lwz r3, 0x80(r29)
    slwi r0, r0, 2
    lwzx r0, r3, r0
    cmpwi r0, 0xd
    beq _L8016C53C
    b _L8016C550
    _L8016C53C:
    lis r4, fn_8016BC80@ha
    mr r3, r29
    addi r4, r4, fn_8016BC80@l
    bl fn_8016B5B0
    b _L8016C560
    _L8016C550:
    lis r4, fn_8016BC80@ha
    mr r3, r29
    addi r4, r4, fn_8016BC80@l
    bl fn_8016B1E8
    _L8016C560:
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lfd f31, -0x10(r10)
    lmw r25, -0x2c(r10)
    lwz r0, 0x4(r10)
    mtlr r0
    mr r1, r10
    blr
}
