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
extern void fn_801658B0(void);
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
extern void memcpy(void);

asm void fn_80164184(void) {
    nofralloc
    stwu r1, -0x100(r1)
    mflr r0
    stw r0, 0x104(r1)
    stfd f31, 0xf0(r1)
    psq_st f31, 0xf8(r1), 0, 0
    stfd f30, 0xe0(r1)
    psq_st f30, 0xe8(r1), 0, 0
    stmw r16, 0xa0(r1)
    mr r19, r3
    fmr f30, f1
    lbz r0, 0x8(r3)
    mr r31, r4
    mr r18, r5
    mr r20, r6
    cmplwi r0, 0x4
    mr r23, r7
    mr r17, r8
    mr r16, r9
    blt L_80164B4C
    lis r3, s10y_d_lbl_802FA0B0@ha
    lfs f1, s10y_d_lbl_8038AC60@l(r0)
    lfsu f0, s10y_d_lbl_802FA0B0@l(r3)
    fcmpu cr0, f0, f1
    bne L_80164270
    lfs f0, 0x4(r3)
    fcmpu cr0, f0, f1
    bne L_80164270
    lfs f0, 0x8(r3)
    fcmpu cr0, f0, f1
    bne L_80164270
    lfs f0, 0xc(r3)
    fcmpu cr0, f0, f1
    bne L_80164270
    lfs f0, 0x10(r3)
    fcmpu cr0, f0, f1
    bne L_80164270
    lfs f0, 0x14(r3)
    fcmpu cr0, f0, f1
    bne L_80164270
    lfs f0, 0x18(r3)
    fcmpu cr0, f0, f1
    bne L_80164270
    lfs f0, 0x1c(r3)
    fcmpu cr0, f0, f1
    bne L_80164270
    lfs f0, 0x20(r3)
    fcmpu cr0, f0, f1
    bne L_80164270
    lfs f0, 0x24(r3)
    fcmpu cr0, f0, f1
    bne L_80164270
    lfs f0, 0x28(r3)
    fcmpu cr0, f0, f1
    bne L_80164270
    lfs f0, 0x2c(r3)
    fcmpu cr0, f0, f1
    bne L_80164270
    li r0, -0x1
    b L_801642D4
    L_80164270:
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
    L_801642D4:
    cmpwi r0, 0x0
    bne L_80164B4C
    lis r5, s10y_d_lbl_802FA3C0@ha
    lis r4, s10y_d_lbl_802FA380@ha
    lis r3, s10y_d_lbl_802FA1F0@ha
    lhz r22, 0xa(r19)
    mr r26, r18
    mr r27, r17
    mr r25, r16
    addi r29, r19, 0x20
    addi r28, r5, s10y_d_lbl_802FA3C0@l
    addi r30, r4, s10y_d_lbl_802FA380@l
    addi r21, r3, s10y_d_lbl_802FA1F0@l
    addi r19, r1, 0x50
    li r24, 0x0
    b L_80164B24
    L_80164314:
    lfs f0, 0x18(r28)
    lfs f1, 0x4(r29)
    lwz r0, s10y_d_lbl_80385938@l(r0)
    fmuls f0, f0, f1
    lfs f3, 0x8(r28)
    lfs f2, 0x0(r29)
    cmplwi r0, 0x1
    lfs f4, 0x28(r28)
    fmadds f0, f3, f2, f0
    lfs f3, 0x8(r29)
    lfs f5, 0x38(r28)
    fmadds f0, f4, f3, f0
    fadds f31, f5, f0
    bne L_8016436C
    lfs f1, 0xc(r29)
    lfs f0, s10y_d_lbl_8038AC60@l(r0)
    fsubs f1, f31, f1
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_80164484
    li r0, 0x1
    b L_80164488
    L_8016436C:
    cmplwi r0, 0x2
    bne L_80164484
    lfs f0, 0xc(r29)
    lfs f4, s10y_d_lbl_803868F4@l(r0)
    fsubs f5, f31, f0
    fcmpo cr0, f5, f4
    cror eq, gt, eq
    bne L_80164394
    li r0, 0x1
    b L_80164488
    L_80164394:
    fadds f5, f31, f0
    lfs f4, s10y_d_lbl_803868F0@l(r0)
    fcmpo cr0, f5, f4
    cror eq, lt, eq
    bne L_801643B0
    li r0, 0x1
    b L_80164488
    L_801643B0:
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
    bne L_801643E8
    li r0, 0x1
    b L_80164488
    L_801643E8:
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
    bne L_8016441C
    li r0, 0x1
    b L_80164488
    L_8016441C:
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
    bne L_80164450
    li r0, 0x1
    b L_80164488
    L_80164450:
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
    bne L_80164484
    li r0, 0x1
    b L_80164488
    L_80164484:
    li r0, 0x0
    L_80164488:
    cmplwi r0, 0x0
    bne L_80164B1C
    mr r3, r29
    mr r4, r31
    mr r5, r26
    mr r6, r20
    mr r9, r27
    mr r10, r25
    addi r7, r1, 0xc
    addi r8, r1, 0x8
    bl fn_801658B0
    cmplwi r31, 0x0
    li r4, 0x0
    ble L_80164580
    cmplwi r31, 0x8
    subi r5, r31, 0x8
    ble L_80164550
    addi r0, r5, 0x7
    mr r3, r26
    srwi r0, r0, 3
    mtctr r0
    cmplwi r5, 0x0
    ble L_80164550
    L_801644E4:
    lwz r5, 0x0(r3)
    addi r4, r4, 0x8
    addi r0, r5, 0x80
    stw r0, 0x0(r3)
    lwz r5, 0x4(r3)
    addi r0, r5, 0x80
    stw r0, 0x4(r3)
    lwz r5, 0x8(r3)
    addi r0, r5, 0x80
    stw r0, 0x8(r3)
    lwz r5, 0xc(r3)
    addi r0, r5, 0x80
    stw r0, 0xc(r3)
    lwz r5, 0x10(r3)
    addi r0, r5, 0x80
    stw r0, 0x10(r3)
    lwz r5, 0x14(r3)
    addi r0, r5, 0x80
    stw r0, 0x14(r3)
    lwz r5, 0x18(r3)
    addi r0, r5, 0x80
    stw r0, 0x18(r3)
    lwz r5, 0x1c(r3)
    addi r0, r5, 0x80
    stw r0, 0x1c(r3)
    addi r3, r3, 0x20
    bdnz L_801644E4
    L_80164550:
    slwi r3, r4, 2
    subf r0, r4, r31
    add r5, r26, r3
    mtctr r0
    cmplw r4, r31
    bge L_80164580
    L_80164568:
    lwz r3, 0x0(r5)
    addi r4, r4, 0x1
    addi r0, r3, 0x80
    stw r0, 0x0(r5)
    addi r5, r5, 0x4
    bdnz L_80164568
    L_80164580:
    cmplwi r27, 0x0
    beq L_801645B8
    lhz r3, 0x64(r29)
    lbz r0, 0x67(r29)
    lhz r4, 0x6c(r29)
    mullw r0, r3, r0
    cmplwi r4, 0x0
    slwi r0, r0, 2
    add r27, r27, r0
    beq L_801645B8
    lbz r0, 0x6f(r29)
    mullw r0, r4, r0
    slwi r0, r0, 2
    add r25, r25, r0
    L_801645B8:
    lbz r16, 0x1b(r29)
    lwz r17, 0x20(r29)
    b L_80164648
    L_801645C4:
    lwz r0, 0x0(r17)
    rlwinm r0, r0, 0, 4, 23
    cmpwi r0, 0x300
    beq L_801645F0
    bge L_801645E4
    cmpwi r0, 0x200
    beq L_801645F0
    b L_80164640
    L_801645E4:
    cmpwi r0, 0x500
    beq L_801645F0
    b L_80164640
    L_801645F0:
    lbz r0, 0x19(r17)
    lwz r4, 0x1c(r29)
    slwi r3, r0, 3
    lhz r0, 0x64(r29)
    add r18, r4, r3
    sth r0, 0x4(r18)
    bl fn_8017528C
    stw r3, 0x0(r18)
    lbz r0, 0x6(r18)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lhz r0, 0x4(r18)
    clrlwi r4, r3, 16
    lbz r3, 0x7(r18)
    mullw r4, r0, r4
    lwz r0, 0x0(r18)
    mullw r3, r3, r4
    add r3, r0, r3
    bl fn_80175298
    bl fn_801818A4
    L_80164640:
    subi r16, r16, 0x1
    addi r17, r17, 0x20
    L_80164648:
    cmpwi r16, 0x0
    bne L_801645C4
    bl fn_8017528C
    stw r3, 0x40(r1)
    bl fn_80189934
    lfs f1, 0x3c(r21)
    lfs f0, s10y_d_lbl_8038AC60@l(r0)
    fcmpu cr0, f1, f0
    beq L_80164680
    lis r3, s10y_d_lbl_802FA1F0@ha
    li r4, 0x1
    addi r3, r3, s10y_d_lbl_802FA1F0@l
    bl fn_801884DC
    b L_80164740
    L_80164680:
    lwz r0, 0x10(r29)
    clrrwi. r0, r0, 28
    beq L_801646E8
    lis r4, s10y_d_lbl_802FA1F0@ha
    addi r3, r1, 0x58
    addi r4, r4, s10y_d_lbl_802FA1F0@l
    li r5, 0x40
    bl memcpy
    lwz r4, 0x10(r29)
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
    b L_80164740
    L_801646E8:
    cmplwi r23, 0x2
    bne L_80164730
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
    b L_80164740
    L_80164730:
    lis r3, s10y_d_lbl_802FA1F0@ha
    li r4, 0x0
    addi r3, r3, s10y_d_lbl_802FA1F0@l
    bl fn_801884DC
    L_80164740:
    mr r3, r29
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
    beq L_8016478C
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl fn_8018507C
    b L_801647A0
    L_8016478C:
    lwz r0, s10y_d_lbl_8038594C@l(r0)
    li r3, 0x1
    li r4, 0x3
    clrlwi r5, r0, 24
    bl fn_8018507C
    L_801647A0:
    lwz r3, s10y_d_lbl_80385940@l(r0)
    lwz r4, s10y_d_lbl_80385944@l(r0)
    lwz r0, s10y_d_lbl_80385948@l(r0)
    clrlwi r3, r3, 24
    clrlwi r4, r4, 24
    clrlwi r5, r0, 24
    bl fn_80189950
    cmplwi r23, 0x0
    bne L_80164918
    lbz r0, 0x19(r29)
    cmplwi r0, 0x0
    beq L_80164918
    lfs f0, s10y_d_lbl_8038AC6C@l(r0)
    fcmpo cr0, f30, f0
    cror eq, gt, eq
    bne L_80164918
    mr r3, r29
    bl fn_801624D4
    cmplwi r3, 0x0
    beq L_80164918
    lbz r0, 0x66(r29)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lbz r0, 0x67(r29)
    lwz r4, 0xc(r1)
    mullw r0, r0, r3
    li r3, 0x9
    clrlwi r5, r0, 24
    bl fn_80182178
    lhz r0, 0x6c(r29)
    cmplwi r0, 0x0
    beq L_80164844
    lbz r0, 0x6e(r29)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lbz r0, 0x6f(r29)
    lwz r4, 0x8(r1)
    mullw r0, r0, r3
    li r3, 0xa
    clrlwi r5, r0, 24
    bl fn_80182178
    L_80164844:
    bl fn_801818A4
    bl fn_8017528C
    lwz r0, 0x40(r1)
    subf r0, r0, r3
    stw r0, 0x44(r1)
    lbz r0, 0x7f(r29)
    cmplwi r0, 0x0
    beq L_80164870
    lbz r0, 0x18(r29)
    cmplwi r0, 0x1
    beq L_801648E8
    L_80164870:
    li r0, 0x3
    li r4, 0x1000
    stb r0, 0x18(r29)
    lwz r3, 0x78(r29)
    bl fn_80181810
    mr r3, r29
    addi r4, r1, 0x20
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fn_801651D0
    lfs f0, 0x4c(r29)
    lfs f1, s10y_d_lbl_8038AC70@l(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    mr r4, r3
    mr r3, r29
    addi r5, r1, 0x20
    li r6, 0x0
    li r7, 0x0
    bl fn_80169C44
    bl fn_80181854
    sth r3, 0x7c(r29)
    li r0, 0x1
    stb r0, 0x7f(r29)
    lwz r3, 0x78(r29)
    lhz r4, 0x7c(r29)
    bl DCFlushRange
    L_801648E8:
    lwz r0, 0x78(r29)
    li r16, 0x3
    li r17, 0x0
    li r18, 0x1
    stw r0, 0x48(r1)
    lhz r0, 0x7c(r29)
    stw r0, 0x4c(r1)
    lwz r0, 0x58(r29)
    stw r0, 0x50(r1)
    lwz r0, 0x5c(r29)
    stw r0, 0x54(r1)
    b L_801649C0
    L_80164918:
    li r0, 0x0
    mr r3, r29
    stb r0, 0x7f(r29)
    mr r5, r23
    addi r4, r1, 0x20
    addi r6, r1, 0x10
    lwz r7, 0xc(r1)
    lwz r8, 0x8(r1)
    bl fn_801651D0
    mr r17, r3
    cmplwi r17, 0x4
    beq L_80164974
    lfs f0, 0x4c(r29)
    lfs f1, s10y_d_lbl_8038AC70@l(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    mr r4, r3
    mr r3, r29
    mr r6, r17
    addi r5, r1, 0x20
    addi r7, r1, 0x10
    bl fn_80169C44
    L_80164974:
    bl fn_801818A4
    bl fn_8017528C
    lwz r0, 0x40(r1)
    subf r0, r0, r3
    mr r3, r19
    stw r0, 0x44(r1)
    lwz r0, 0x58(r29)
    stw r0, 0x48(r1)
    lwz r0, 0x5c(r29)
    stw r0, 0x4c(r1)
    bl fn_80169BE8
    cmplwi r3, 0x0
    stw r3, 0x54(r1)
    beq L_801649B8
    li r16, 0x3
    li r18, 0x5
    b L_801649C0
    L_801649B8:
    li r16, 0x2
    li r18, 0x1
    L_801649C0:
    cmpwi r17, 0x4
    beq L_80164B1C
    bge L_801649F0
    cmpwi r17, 0x2
    bge L_801649D8
    b L_801649F0
    L_801649D8:
    fneg f1, f31
    mr r4, r16
    mr r5, r18
    addi r3, r1, 0x40
    bl fn_80176A14
    b L_80164B1C
    L_801649F0:
    lwz r0, s10y_d_lbl_80386A6C@l(r0)
    cmplwi r0, 0x0
    beq L_80164A10
    mr r4, r16
    mr r5, r18
    addi r3, r1, 0x40
    bl fn_80176990
    b L_80164B1C
    L_80164A10:
    lwz r0, s10y_d_lbl_80386A68@l(r0)
    cmpwi r0, 0x1
    beq L_80164AB4
    bge L_80164A2C
    cmpwi r0, 0x0
    bge L_80164A38
    b L_80164B1C
    L_80164A2C:
    cmpwi r0, 0x3
    bge L_80164B1C
    b L_80164AC8
    L_80164A38:
    lwz r0, 0x10(r29)
    rlwinm. r0, r0, 0, 28, 28
    beq L_80164A58
    mr r4, r16
    mr r5, r18
    addi r3, r1, 0x40
    bl fn_80176990
    b L_80164B1C
    L_80164A58:
    lfs f0, 0x4c(r29)
    lfs f1, s10y_d_lbl_8038AC70@l(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    cmplwi r3, 0xff
    blt L_80164A84
    lwz r3, 0x20(r29)
    lbz r0, 0x1e(r3)
    cmplwi r0, 0xf
    bgt L_80164A9C
    L_80164A84:
    fneg f1, f31
    mr r4, r16
    mr r5, r18
    addi r3, r1, 0x40
    bl fn_80176A14
    b L_80164B1C
    L_80164A9C:
    fneg f1, f31
    mr r4, r16
    mr r5, r18
    addi r3, r1, 0x40
    bl fn_80176834
    b L_80164B1C
    L_80164AB4:
    mr r4, r16
    mr r5, r18
    addi r3, r1, 0x40
    bl fn_80176990
    b L_80164B1C
    L_80164AC8:
    lfs f0, 0x4c(r29)
    lfs f1, s10y_d_lbl_8038AC70@l(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    cmplwi r3, 0xff
    blt L_80164AF4
    lwz r3, 0x20(r29)
    lbz r0, 0x1e(r3)
    cmplwi r0, 0xf
    bgt L_80164B08
    L_80164AF4:
    mr r4, r16
    mr r5, r18
    addi r3, r1, 0x40
    bl fn_80176B70
    b L_80164B1C
    L_80164B08:
    lfs f1, s10y_d_lbl_80386944@l(r0)
    mr r4, r16
    mr r5, r18
    addi r3, r1, 0x40
    bl fn_80176834
    L_80164B1C:
    addi r24, r24, 0x1
    addi r29, r29, 0x80
    L_80164B24:
    cmpw r24, r22
    blt L_80164314
    lwz r0, s10y_d_lbl_80386A6C@l(r0)
    cmplwi r0, 0x0
    bne L_80164B4C
    lwz r0, s10y_d_lbl_80386A68@l(r0)
    cmplwi r0, 0x2
    bne L_80164B4C
    lfs f1, s10y_d_lbl_80386944@l(r0)
    bl fn_80176BF0
    L_80164B4C:
    psq_l f31, 0xf8(r1), 0, 0
    lfd f31, 0xf0(r1)
    psq_l f30, 0xe8(r1), 0, 0
    lfd f30, 0xe0(r1)
    lmw r16, 0xa0(r1)
    lwz r0, 0x104(r1)
    mtlr r0
    addi r1, r1, 0x100
    blr
}
