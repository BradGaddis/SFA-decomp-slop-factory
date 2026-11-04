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
extern void fn_8018507C(void);
extern void fn_801884DC(void);
extern void fn_8018898C(void);
extern void fn_80188B60(void);
extern void fn_80189934(void);
extern void fn_80189950(void);
extern void fn_801EFB1C(void);
extern void fn_801F75F0(void);
extern void memcpy(void);

asm void fn_801626CC(void) {
    nofralloc
    stwu r1, -0xf0(r1)
    mflr r0
    stw r0, 0xf4(r1)
    stfd f31, 0xe0(r1)
    psq_st f31, 0xe8(r1), 0, 0
    stfd f30, 0xd0(r1)
    psq_st f30, 0xd8(r1), 0, 0
    stmw r21, 0xa4(r1)
    lbz r0, 0x8(r3)
    fmr f30, f1
    mr r21, r3
    mr r31, r4
    cmplwi r0, 0x4
    bge L_80162714
    lwz r0, 0xc(r21)
    cmplwi r0, 0x0
    beq L_80162714
    mr r21, r0
    L_80162714:
    lis r3, s10y_d_lbl_802FA0B0@ha
    lfs f1, s10y_d_lbl_8038AC60@l(r0)
    lfsu f0, s10y_d_lbl_802FA0B0@l(r3)
    fcmpu cr0, f0, f1
    bne L_801627B4
    lfs f0, 0x4(r3)
    fcmpu cr0, f0, f1
    bne L_801627B4
    lfs f0, 0x8(r3)
    fcmpu cr0, f0, f1
    bne L_801627B4
    lfs f0, 0xc(r3)
    fcmpu cr0, f0, f1
    bne L_801627B4
    lfs f0, 0x10(r3)
    fcmpu cr0, f0, f1
    bne L_801627B4
    lfs f0, 0x14(r3)
    fcmpu cr0, f0, f1
    bne L_801627B4
    lfs f0, 0x18(r3)
    fcmpu cr0, f0, f1
    bne L_801627B4
    lfs f0, 0x1c(r3)
    fcmpu cr0, f0, f1
    bne L_801627B4
    lfs f0, 0x20(r3)
    fcmpu cr0, f0, f1
    bne L_801627B4
    lfs f0, 0x24(r3)
    fcmpu cr0, f0, f1
    bne L_801627B4
    lfs f0, 0x28(r3)
    fcmpu cr0, f0, f1
    bne L_801627B4
    lfs f0, 0x2c(r3)
    fcmpu cr0, f0, f1
    bne L_801627B4
    li r0, -0x1
    b L_80162818
    L_801627B4:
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
    L_80162818:
    cmpwi r0, 0x0
    bne L_80162F28
    lis r5, s10y_d_lbl_802FA3C0@ha
    lis r4, s10y_d_lbl_802FA380@ha
    lis r3, s10y_d_lbl_802FA1F0@ha
    lhz r27, 0xa(r21)
    addi r26, r21, 0x20
    addi r29, r5, s10y_d_lbl_802FA3C0@l
    addi r30, r4, s10y_d_lbl_802FA380@l
    addi r25, r3, s10y_d_lbl_802FA1F0@l
    addi r24, r1, 0x48
    li r28, 0x0
    b L_80162F00
    L_8016284C:
    lfs f0, 0x18(r29)
    lfs f1, 0x4(r26)
    lwz r0, s10y_d_lbl_80385938@l(r0)
    fmuls f0, f0, f1
    lfs f3, 0x8(r29)
    lfs f2, 0x0(r26)
    cmplwi r0, 0x1
    lfs f4, 0x28(r29)
    fmadds f0, f3, f2, f0
    lfs f3, 0x8(r26)
    lfs f5, 0x38(r29)
    fmadds f0, f4, f3, f0
    fadds f31, f5, f0
    bne L_801628A4
    lfs f1, 0xc(r26)
    lfs f0, s10y_d_lbl_8038AC60@l(r0)
    fsubs f1, f31, f1
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_801629BC
    li r0, 0x1
    b L_801629C0
    L_801628A4:
    cmplwi r0, 0x2
    bne L_801629BC
    lfs f0, 0xc(r26)
    lfs f4, s10y_d_lbl_803868F4@l(r0)
    fsubs f5, f31, f0
    fcmpo cr0, f5, f4
    cror eq, gt, eq
    bne L_801628CC
    li r0, 0x1
    b L_801629C0
    L_801628CC:
    fadds f5, f31, f0
    lfs f4, s10y_d_lbl_803868F0@l(r0)
    fcmpo cr0, f5, f4
    cror eq, lt, eq
    bne L_801628E8
    li r0, 0x1
    b L_801629C0
    L_801628E8:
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
    bne L_80162920
    li r0, 0x1
    b L_801629C0
    L_80162920:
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
    bne L_80162954
    li r0, 0x1
    b L_801629C0
    L_80162954:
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
    bne L_80162988
    li r0, 0x1
    b L_801629C0
    L_80162988:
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
    bne L_801629BC
    li r0, 0x1
    b L_801629C0
    L_801629BC:
    li r0, 0x0
    L_801629C0:
    cmplwi r0, 0x0
    bne L_80162EF8
    lbz r21, 0x1b(r26)
    lwz r22, 0x20(r26)
    b L_80162A58
    L_801629D4:
    lwz r0, 0x0(r22)
    rlwinm r0, r0, 0, 4, 23
    cmpwi r0, 0x300
    beq L_80162A00
    bge L_801629F4
    cmpwi r0, 0x200
    beq L_80162A00
    b L_80162A50
    L_801629F4:
    cmpwi r0, 0x500
    beq L_80162A00
    b L_80162A50
    L_80162A00:
    lbz r0, 0x19(r22)
    lwz r4, 0x1c(r26)
    slwi r3, r0, 3
    lhz r0, 0x64(r26)
    add r23, r4, r3
    sth r0, 0x4(r23)
    bl fn_8017528C
    stw r3, 0x0(r23)
    lbz r0, 0x6(r23)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lhz r0, 0x4(r23)
    clrlwi r4, r3, 16
    lbz r3, 0x7(r23)
    mullw r4, r0, r4
    lwz r0, 0x0(r23)
    mullw r3, r3, r4
    add r3, r0, r3
    bl fn_80175298
    bl fn_801818A4
    L_80162A50:
    subi r21, r21, 0x1
    addi r22, r22, 0x20
    L_80162A58:
    cmpwi r21, 0x0
    bne L_801629D4
    bl fn_8017528C
    lfs f1, 0x3c(r25)
    lfs f0, s10y_d_lbl_8038AC60@l(r0)
    stw r3, 0x38(r1)
    fcmpu cr0, f1, f0
    beq L_80162A8C
    lis r3, s10y_d_lbl_802FA1F0@ha
    li r4, 0x1
    addi r3, r3, s10y_d_lbl_802FA1F0@l
    bl fn_801884DC
    b L_80162B4C
    L_80162A8C:
    lwz r0, 0x10(r26)
    clrrwi. r0, r0, 28
    beq L_80162AF4
    lis r4, s10y_d_lbl_802FA1F0@ha
    addi r3, r1, 0x50
    addi r4, r4, s10y_d_lbl_802FA1F0@l
    li r5, 0x40
    bl memcpy
    lwz r4, 0x10(r26)
    lis r0, 0x4330
    lfs f3, 0x7c(r1)
    addi r3, r1, 0x50
    srwi r4, r4, 28
    stw r0, 0x90(r1)
    fneg f2, f3
    lfs f4, s10y_d_lbl_8038AC64@l(r0)
    stw r4, 0x94(r1)
    li r4, 0x0
    lfd f1, s10y_d_lbl_8038AC78@l(r0)
    lfd f0, 0x90(r1)
    fmuls f2, f4, f2
    fsubs f0, f0, f1
    fnmsubs f0, f2, f0, f3
    stfs f0, 0x7c(r1)
    bl fn_801884DC
    b L_80162B4C
    L_80162AF4:
    cmplwi r31, 0x2
    bne L_80162B3C
    lis r4, s10y_d_lbl_802FA1F0@ha
    addi r3, r1, 0x50
    addi r4, r4, s10y_d_lbl_802FA1F0@l
    li r5, 0x40
    bl memcpy
    lfs f1, 0x7c(r1)
    addi r3, r1, 0x50
    lfs f2, s10y_d_lbl_8038AC64@l(r0)
    li r4, 0x0
    fneg f0, f1
    lfs f3, s10y_d_lbl_8038AC68@l(r0)
    fmuls f0, f2, f0
    fnmsubs f0, f3, f0, f1
    stfs f0, 0x7c(r1)
    bl fn_801884DC
    b L_80162B4C
    L_80162B3C:
    lis r3, s10y_d_lbl_802FA1F0@ha
    li r4, 0x0
    addi r3, r3, s10y_d_lbl_802FA1F0@l
    bl fn_801884DC
    L_80162B4C:
    mr r3, r26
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
    beq L_80162B98
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl fn_8018507C
    b L_80162BAC
    L_80162B98:
    lwz r0, s10y_d_lbl_8038594C@l(r0)
    li r3, 0x1
    li r4, 0x3
    clrlwi r5, r0, 24
    bl fn_8018507C
    L_80162BAC:
    lwz r3, s10y_d_lbl_80385940@l(r0)
    lwz r4, s10y_d_lbl_80385944@l(r0)
    lwz r0, s10y_d_lbl_80385948@l(r0)
    clrlwi r3, r3, 24
    clrlwi r4, r4, 24
    clrlwi r5, r0, 24
    bl fn_80189950
    bl fn_80189934
    cmplwi r31, 0x0
    bne L_80162CF4
    lbz r0, 0x19(r26)
    cmplwi r0, 0x0
    beq L_80162CF4
    lfs f0, s10y_d_lbl_8038AC6C@l(r0)
    fcmpo cr0, f30, f0
    cror eq, gt, eq
    bne L_80162CF4
    mr r3, r26
    bl fn_801624D4
    cmplwi r3, 0x0
    beq L_80162CF4
    bl fn_801818A4
    bl fn_8017528C
    lwz r0, 0x38(r1)
    subf r0, r0, r3
    stw r0, 0x3c(r1)
    lbz r0, 0x7f(r26)
    cmplwi r0, 0x0
    beq L_80162C2C
    lbz r0, 0x18(r26)
    cmplwi r0, 0x1
    beq L_80162CC4
    L_80162C2C:
    lbz r4, 0x1b(r26)
    cmplwi r4, 0x8
    ble L_80162C4C
    lis r3, s10y_d_lbl_80215D18@ha
    addi r3, r3, s10y_d_lbl_80215D18@l
    crxor 6, 6, 6
    bl fn_801F75F0
    L_80162C48:
    b L_80162C48
    L_80162C4C:
    li r0, 0x1
    li r4, 0x1000
    stb r0, 0x18(r26)
    lwz r3, 0x78(r26)
    bl fn_80181810
    lwz r7, 0x60(r26)
    mr r3, r26
    lwz r8, 0x68(r26)
    addi r4, r1, 0x18
    li r5, 0x0
    li r6, 0x0
    bl fn_801651D0
    lfs f0, 0x4c(r26)
    lfs f1, s10y_d_lbl_8038AC70@l(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    mr r4, r3
    mr r3, r26
    addi r5, r1, 0x18
    li r6, 0x0
    li r7, 0x0
    bl fn_80169C44
    bl fn_80181854
    sth r3, 0x7c(r26)
    li r0, 0x1
    stb r0, 0x7f(r26)
    lwz r3, 0x78(r26)
    lhz r4, 0x7c(r26)
    bl DCFlushRange
    L_80162CC4:
    lwz r0, 0x78(r26)
    li r21, 0x3
    li r23, 0x1
    li r22, 0x0
    stw r0, 0x40(r1)
    lhz r0, 0x7c(r26)
    stw r0, 0x44(r1)
    lwz r0, 0x58(r26)
    stw r0, 0x48(r1)
    lwz r0, 0x5c(r26)
    stw r0, 0x4c(r1)
    b L_80162D9C
    L_80162CF4:
    li r0, 0x0
    mr r3, r26
    stb r0, 0x7f(r26)
    mr r5, r31
    addi r4, r1, 0x18
    addi r6, r1, 0x8
    lwz r7, 0x60(r26)
    lwz r8, 0x68(r26)
    bl fn_801651D0
    mr r22, r3
    cmplwi r22, 0x4
    beq L_80162D50
    lfs f0, 0x4c(r26)
    lfs f1, s10y_d_lbl_8038AC70@l(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    mr r4, r3
    mr r3, r26
    mr r6, r22
    addi r5, r1, 0x18
    addi r7, r1, 0x8
    bl fn_80169C44
    L_80162D50:
    bl fn_801818A4
    bl fn_8017528C
    lwz r0, 0x38(r1)
    subf r0, r0, r3
    mr r3, r24
    stw r0, 0x3c(r1)
    lwz r0, 0x58(r26)
    stw r0, 0x40(r1)
    lwz r0, 0x5c(r26)
    stw r0, 0x44(r1)
    bl fn_80169BE8
    cmplwi r3, 0x0
    stw r3, 0x4c(r1)
    beq L_80162D94
    li r21, 0x3
    li r23, 0x5
    b L_80162D9C
    L_80162D94:
    li r21, 0x2
    li r23, 0x1
    L_80162D9C:
    cmpwi r22, 0x4
    beq L_80162EF8
    bge L_80162DCC
    cmpwi r22, 0x2
    bge L_80162DB4
    b L_80162DCC
    L_80162DB4:
    fneg f1, f31
    mr r4, r21
    mr r5, r23
    addi r3, r1, 0x38
    bl fn_80176A14
    b L_80162EF8
    L_80162DCC:
    lwz r0, s10y_d_lbl_80386A6C@l(r0)
    cmplwi r0, 0x0
    beq L_80162DEC
    mr r4, r21
    mr r5, r23
    addi r3, r1, 0x38
    bl fn_80176990
    b L_80162EF8
    L_80162DEC:
    lwz r0, s10y_d_lbl_80386A68@l(r0)
    cmpwi r0, 0x1
    beq L_80162E90
    bge L_80162E08
    cmpwi r0, 0x0
    bge L_80162E14
    b L_80162EF8
    L_80162E08:
    cmpwi r0, 0x3
    bge L_80162EF8
    b L_80162EA4
    L_80162E14:
    lwz r0, 0x10(r26)
    rlwinm. r0, r0, 0, 28, 28
    beq L_80162E34
    mr r4, r21
    mr r5, r23
    addi r3, r1, 0x38
    bl fn_80176990
    b L_80162EF8
    L_80162E34:
    lfs f0, 0x4c(r26)
    lfs f1, s10y_d_lbl_8038AC70@l(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    cmplwi r3, 0xff
    blt L_80162E60
    lwz r3, 0x20(r26)
    lbz r0, 0x1e(r3)
    cmplwi r0, 0xf
    bgt L_80162E78
    L_80162E60:
    fneg f1, f31
    mr r4, r21
    mr r5, r23
    addi r3, r1, 0x38
    bl fn_80176A14
    b L_80162EF8
    L_80162E78:
    fneg f1, f31
    mr r4, r21
    mr r5, r23
    addi r3, r1, 0x38
    bl fn_80176834
    b L_80162EF8
    L_80162E90:
    mr r4, r21
    mr r5, r23
    addi r3, r1, 0x38
    bl fn_80176990
    b L_80162EF8
    L_80162EA4:
    lfs f0, 0x4c(r26)
    lfs f1, s10y_d_lbl_8038AC70@l(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    cmplwi r3, 0xff
    blt L_80162ED0
    lwz r3, 0x20(r26)
    lbz r0, 0x1e(r3)
    cmplwi r0, 0xf
    bgt L_80162EE4
    L_80162ED0:
    mr r4, r21
    mr r5, r23
    addi r3, r1, 0x38
    bl fn_80176B70
    b L_80162EF8
    L_80162EE4:
    lfs f1, s10y_d_lbl_80386944@l(r0)
    mr r4, r21
    mr r5, r23
    addi r3, r1, 0x38
    bl fn_80176834
    L_80162EF8:
    addi r28, r28, 0x1
    addi r26, r26, 0x80
    L_80162F00:
    cmpw r28, r27
    blt L_8016284C
    lwz r0, s10y_d_lbl_80386A6C@l(r0)
    cmplwi r0, 0x0
    bne L_80162F28
    lwz r0, s10y_d_lbl_80386A68@l(r0)
    cmplwi r0, 0x2
    bne L_80162F28
    lfs f1, s10y_d_lbl_80386944@l(r0)
    bl fn_80176BF0
    L_80162F28:
    psq_l f31, 0xe8(r1), 0, 0
    lfd f31, 0xe0(r1)
    psq_l f30, 0xd8(r1), 0, 0
    lfd f30, 0xd0(r1)
    lmw r21, 0xa4(r1)
    lwz r0, 0xf4(r1)
    mtlr r0
    addi r1, r1, 0xf0
    blr
}
