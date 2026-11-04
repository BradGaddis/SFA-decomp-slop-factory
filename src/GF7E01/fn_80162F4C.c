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
extern void fn_80166168(void);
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

asm void fn_80162F4C(void) {
    nofralloc
    stwu r1, -0x100(r1)
    mflr r0
    stw r0, 0x104(r1)
    stfd f31, 0xf0(r1)
    psq_st f31, 0xf8(r1), 0, 0
    stfd f30, 0xe0(r1)
    psq_st f30, 0xe8(r1), 0, 0
    stmw r19, 0xac(r1)
    lbz r0, 0x8(r3)
    fmr f30, f1
    mr r19, r3
    mr r25, r4
    cmplwi r0, 0x4
    mr r21, r5
    mr r20, r6
    bge L_80162F9C
    lwz r0, 0xc(r19)
    cmplwi r0, 0x0
    beq L_80162F9C
    mr r19, r0
    L_80162F9C:
    lis r3, s10y_d_lbl_802FA0B0@ha
    lfs f1, s10y_d_lbl_8038AC60@l(r0)
    lfsu f0, s10y_d_lbl_802FA0B0@l(r3)
    fcmpu cr0, f0, f1
    bne L_8016303C
    lfs f0, 0x4(r3)
    fcmpu cr0, f0, f1
    bne L_8016303C
    lfs f0, 0x8(r3)
    fcmpu cr0, f0, f1
    bne L_8016303C
    lfs f0, 0xc(r3)
    fcmpu cr0, f0, f1
    bne L_8016303C
    lfs f0, 0x10(r3)
    fcmpu cr0, f0, f1
    bne L_8016303C
    lfs f0, 0x14(r3)
    fcmpu cr0, f0, f1
    bne L_8016303C
    lfs f0, 0x18(r3)
    fcmpu cr0, f0, f1
    bne L_8016303C
    lfs f0, 0x1c(r3)
    fcmpu cr0, f0, f1
    bne L_8016303C
    lfs f0, 0x20(r3)
    fcmpu cr0, f0, f1
    bne L_8016303C
    lfs f0, 0x24(r3)
    fcmpu cr0, f0, f1
    bne L_8016303C
    lfs f0, 0x28(r3)
    fcmpu cr0, f0, f1
    bne L_8016303C
    lfs f0, 0x2c(r3)
    fcmpu cr0, f0, f1
    bne L_8016303C
    li r0, -0x1
    b L_801630A0
    L_8016303C:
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
    L_801630A0:
    cmpwi r0, 0x0
    bne L_80163854
    lis r5, s10y_d_lbl_802FA3C0@ha
    lis r4, s10y_d_lbl_802FA380@ha
    lis r3, s10y_d_lbl_802FA1F0@ha
    lhz r24, 0xa(r19)
    mr r27, r21
    mr r28, r20
    addi r30, r19, 0x20
    addi r29, r5, s10y_d_lbl_802FA3C0@l
    addi r31, r4, s10y_d_lbl_802FA380@l
    addi r23, r3, s10y_d_lbl_802FA1F0@l
    addi r22, r1, 0x50
    li r26, 0x0
    b L_8016382C
    L_801630DC:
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
    bne L_80163134
    lfs f1, 0xc(r30)
    lfs f0, s10y_d_lbl_8038AC60@l(r0)
    fsubs f1, f31, f1
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_8016324C
    li r0, 0x1
    b L_80163250
    L_80163134:
    cmplwi r0, 0x2
    bne L_8016324C
    lfs f0, 0xc(r30)
    lfs f4, s10y_d_lbl_803868F4@l(r0)
    fsubs f5, f31, f0
    fcmpo cr0, f5, f4
    cror eq, gt, eq
    bne L_8016315C
    li r0, 0x1
    b L_80163250
    L_8016315C:
    fadds f5, f31, f0
    lfs f4, s10y_d_lbl_803868F0@l(r0)
    fcmpo cr0, f5, f4
    cror eq, lt, eq
    bne L_80163178
    li r0, 0x1
    b L_80163250
    L_80163178:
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
    bne L_801631B0
    li r0, 0x1
    b L_80163250
    L_801631B0:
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
    bne L_801631E4
    li r0, 0x1
    b L_80163250
    L_801631E4:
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
    bne L_80163218
    li r0, 0x1
    b L_80163250
    L_80163218:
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
    bne L_8016324C
    li r0, 0x1
    b L_80163250
    L_8016324C:
    li r0, 0x0
    L_80163250:
    cmplwi r0, 0x0
    bne L_80163824
    mr r3, r30
    mr r4, r27
    mr r5, r28
    addi r6, r1, 0xc
    addi r7, r1, 0x8
    bl fn_80166168
    lhz r3, 0x64(r30)
    lbz r0, 0x67(r30)
    lhz r4, 0x6c(r30)
    mullw r0, r3, r0
    cmplwi r4, 0x0
    slwi r0, r0, 2
    add r27, r27, r0
    beq L_801632A0
    lbz r0, 0x6f(r30)
    mullw r0, r4, r0
    slwi r0, r0, 2
    add r28, r28, r0
    L_801632A0:
    lbz r19, 0x1b(r30)
    lwz r20, 0x20(r30)
    b L_80163330
    L_801632AC:
    lwz r0, 0x0(r20)
    rlwinm r0, r0, 0, 4, 23
    cmpwi r0, 0x300
    beq L_801632D8
    bge L_801632CC
    cmpwi r0, 0x200
    beq L_801632D8
    b L_80163328
    L_801632CC:
    cmpwi r0, 0x500
    beq L_801632D8
    b L_80163328
    L_801632D8:
    lbz r0, 0x19(r20)
    lwz r4, 0x1c(r30)
    slwi r3, r0, 3
    lhz r0, 0x64(r30)
    add r21, r4, r3
    sth r0, 0x4(r21)
    bl fn_8017528C
    stw r3, 0x0(r21)
    lbz r0, 0x6(r21)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lhz r0, 0x4(r21)
    clrlwi r4, r3, 16
    lbz r3, 0x7(r21)
    mullw r4, r0, r4
    lwz r0, 0x0(r21)
    mullw r3, r3, r4
    add r3, r0, r3
    bl fn_80175298
    bl fn_801818A4
    L_80163328:
    subi r19, r19, 0x1
    addi r20, r20, 0x20
    L_80163330:
    cmpwi r19, 0x0
    bne L_801632AC
    bl fn_8017528C
    stw r3, 0x40(r1)
    bl fn_80189934
    lfs f1, 0x3c(r23)
    lfs f0, s10y_d_lbl_8038AC60@l(r0)
    fcmpu cr0, f1, f0
    beq L_80163368
    lis r3, s10y_d_lbl_802FA1F0@ha
    li r4, 0x1
    addi r3, r3, s10y_d_lbl_802FA1F0@l
    bl fn_801884DC
    b L_80163428
    L_80163368:
    lwz r0, 0x10(r30)
    clrrwi. r0, r0, 28
    beq L_801633D0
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
    b L_80163428
    L_801633D0:
    cmplwi r25, 0x2
    bne L_80163418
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
    b L_80163428
    L_80163418:
    lis r3, s10y_d_lbl_802FA1F0@ha
    li r4, 0x0
    addi r3, r3, s10y_d_lbl_802FA1F0@l
    bl fn_801884DC
    L_80163428:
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
    beq L_80163474
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl fn_8018507C
    b L_80163488
    L_80163474:
    lwz r0, s10y_d_lbl_8038594C@l(r0)
    li r3, 0x1
    li r4, 0x3
    clrlwi r5, r0, 24
    bl fn_8018507C
    L_80163488:
    lwz r3, s10y_d_lbl_80385940@l(r0)
    lwz r4, s10y_d_lbl_80385944@l(r0)
    lwz r0, s10y_d_lbl_80385948@l(r0)
    clrlwi r3, r3, 24
    clrlwi r4, r4, 24
    clrlwi r5, r0, 24
    bl fn_80189950
    cmplwi r25, 0x0
    bne L_80163620
    lbz r0, 0x19(r30)
    cmplwi r0, 0x0
    beq L_80163620
    lfs f0, s10y_d_lbl_8038AC6C@l(r0)
    fcmpo cr0, f30, f0
    cror eq, gt, eq
    bne L_80163620
    mr r3, r30
    bl fn_801624D4
    cmplwi r3, 0x0
    beq L_80163620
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
    beq L_8016352C
    lbz r0, 0x6e(r30)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lbz r0, 0x6f(r30)
    lwz r4, 0x8(r1)
    mullw r0, r0, r3
    li r3, 0xa
    clrlwi r5, r0, 24
    bl fn_80182178
    L_8016352C:
    bl fn_801818A4
    bl fn_8017528C
    lwz r0, 0x40(r1)
    subf r0, r0, r3
    stw r0, 0x44(r1)
    lbz r0, 0x7f(r30)
    cmplwi r0, 0x0
    beq L_80163558
    lbz r0, 0x18(r30)
    cmplwi r0, 0x2
    beq L_801635F0
    L_80163558:
    lbz r4, 0x1b(r30)
    cmplwi r4, 0x8
    ble L_80163578
    lis r3, s10y_d_lbl_80215D18@ha
    addi r3, r3, s10y_d_lbl_80215D18@l
    crxor 6, 6, 6
    bl fn_801F75F0
    L_80163574:
    b L_80163574
    L_80163578:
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
    L_801635F0:
    lwz r0, 0x78(r30)
    li r19, 0x3
    li r20, 0x0
    li r21, 0x1
    stw r0, 0x48(r1)
    lhz r0, 0x7c(r30)
    stw r0, 0x4c(r1)
    lwz r0, 0x58(r30)
    stw r0, 0x50(r1)
    lwz r0, 0x5c(r30)
    stw r0, 0x54(r1)
    b L_801636C8
    L_80163620:
    li r0, 0x0
    mr r3, r30
    stb r0, 0x7f(r30)
    mr r5, r25
    addi r4, r1, 0x20
    addi r6, r1, 0x10
    lwz r7, 0xc(r1)
    lwz r8, 0x8(r1)
    bl fn_801651D0
    mr r20, r3
    cmplwi r20, 0x4
    beq L_8016367C
    lfs f0, 0x4c(r30)
    lfs f1, s10y_d_lbl_8038AC70@l(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    mr r4, r3
    mr r3, r30
    mr r6, r20
    addi r5, r1, 0x20
    addi r7, r1, 0x10
    bl fn_80169C44
    L_8016367C:
    bl fn_801818A4
    bl fn_8017528C
    lwz r0, 0x40(r1)
    subf r0, r0, r3
    mr r3, r22
    stw r0, 0x44(r1)
    lwz r0, 0x58(r30)
    stw r0, 0x48(r1)
    lwz r0, 0x5c(r30)
    stw r0, 0x4c(r1)
    bl fn_80169BE8
    cmplwi r3, 0x0
    stw r3, 0x54(r1)
    beq L_801636C0
    li r19, 0x3
    li r21, 0x5
    b L_801636C8
    L_801636C0:
    li r19, 0x2
    li r21, 0x1
    L_801636C8:
    cmpwi r20, 0x4
    beq L_80163824
    bge L_801636F8
    cmpwi r20, 0x2
    bge L_801636E0
    b L_801636F8
    L_801636E0:
    fneg f1, f31
    mr r4, r19
    mr r5, r21
    addi r3, r1, 0x40
    bl fn_80176A14
    b L_80163824
    L_801636F8:
    lwz r0, s10y_d_lbl_80386A6C@l(r0)
    cmplwi r0, 0x0
    beq L_80163718
    mr r4, r19
    mr r5, r21
    addi r3, r1, 0x40
    bl fn_80176990
    b L_80163824
    L_80163718:
    lwz r0, s10y_d_lbl_80386A68@l(r0)
    cmpwi r0, 0x1
    beq L_801637BC
    bge L_80163734
    cmpwi r0, 0x0
    bge L_80163740
    b L_80163824
    L_80163734:
    cmpwi r0, 0x3
    bge L_80163824
    b L_801637D0
    L_80163740:
    lwz r0, 0x10(r30)
    rlwinm. r0, r0, 0, 28, 28
    beq L_80163760
    mr r4, r19
    mr r5, r21
    addi r3, r1, 0x40
    bl fn_80176990
    b L_80163824
    L_80163760:
    lfs f0, 0x4c(r30)
    lfs f1, s10y_d_lbl_8038AC70@l(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    cmplwi r3, 0xff
    blt L_8016378C
    lwz r3, 0x20(r30)
    lbz r0, 0x1e(r3)
    cmplwi r0, 0xf
    bgt L_801637A4
    L_8016378C:
    fneg f1, f31
    mr r4, r19
    mr r5, r21
    addi r3, r1, 0x40
    bl fn_80176A14
    b L_80163824
    L_801637A4:
    fneg f1, f31
    mr r4, r19
    mr r5, r21
    addi r3, r1, 0x40
    bl fn_80176834
    b L_80163824
    L_801637BC:
    mr r4, r19
    mr r5, r21
    addi r3, r1, 0x40
    bl fn_80176990
    b L_80163824
    L_801637D0:
    lfs f0, 0x4c(r30)
    lfs f1, s10y_d_lbl_8038AC70@l(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    cmplwi r3, 0xff
    blt L_801637FC
    lwz r3, 0x20(r30)
    lbz r0, 0x1e(r3)
    cmplwi r0, 0xf
    bgt L_80163810
    L_801637FC:
    mr r4, r19
    mr r5, r21
    addi r3, r1, 0x40
    bl fn_80176B70
    b L_80163824
    L_80163810:
    lfs f1, s10y_d_lbl_80386944@l(r0)
    mr r4, r19
    mr r5, r21
    addi r3, r1, 0x40
    bl fn_80176834
    L_80163824:
    addi r26, r26, 0x1
    addi r30, r30, 0x80
    L_8016382C:
    cmpw r26, r24
    blt L_801630DC
    lwz r0, s10y_d_lbl_80386A6C@l(r0)
    cmplwi r0, 0x0
    bne L_80163854
    lwz r0, s10y_d_lbl_80386A68@l(r0)
    cmplwi r0, 0x2
    bne L_80163854
    lfs f1, s10y_d_lbl_80386944@l(r0)
    bl fn_80176BF0
    L_80163854:
    psq_l f31, 0xf8(r1), 0, 0
    lfd f31, 0xf0(r1)
    psq_l f30, 0xe8(r1), 0, 0
    lfd f30, 0xe0(r1)
    lmw r19, 0xac(r1)
    lwz r0, 0x104(r1)
    mtlr r0
    addi r1, r1, 0x100
    blr
}
