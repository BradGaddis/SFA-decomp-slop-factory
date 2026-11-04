#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 s10y_d_lbl_80295490[];
extern u8 s10y_d_lbl_802FA0B0[];
extern u8 s10y_d_lbl_802FA1B0[];
extern u8 s10y_d_lbl_802FA640[];
extern u8 s10y_d_lbl_802FA700[];
extern u8 s10y_d_lbl_80386978[];
extern u8 s10y_d_lbl_8038697C[];
extern u8 s10y_d_lbl_80386AF0[];
extern u8 s10y_d_lbl_8038AD20[];
extern u8 s10y_d_lbl_8038AD24[];
extern u8 s10y_d_lbl_8038AD34[];
extern u8 s10y_d_lbl_8038AD38[];
extern void fn_8015D1C4(void);
extern void fn_8015D660(void);
extern void fn_8015D840(void);
extern void fn_8015D8DC(void);
extern void fn_8015EA1C(void);
extern void fn_8016F2BC(void);
extern void fn_80172EF8(void);
extern void fn_80175064(void);
extern void fn_8017528C(void);
extern void fn_80176734(void);
extern void fn_80176834(void);
extern void fn_80176990(void);
extern void fn_80176A14(void);
extern void fn_8017A97C(void);
extern void fn_8017AD2C(void);
extern void fn_8017B5CC(void);
extern void fn_8017B684(void);
extern void fn_8017F550(void);
extern void fn_801818A4(void);
extern void fn_80182774(void);
extern void fn_801884DC(void);
extern void fn_8018898C(void);

asm void fn_80170198(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x180
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stfd f30, -0x20(r12)
    psq_st f30, -0x18(r12), 0, 0
    stfd f29, -0x30(r12)
    psq_st f29, -0x28(r12), 0, 0
    stfd f28, -0x40(r12)
    psq_st f28, -0x38(r12), 0, 0
    stfd f27, -0x50(r12)
    psq_st f27, -0x48(r12), 0, 0
    stfd f26, -0x60(r12)
    psq_st f26, -0x58(r12), 0, 0
    stmw r24, -0x80(r12)
    mr r24, r3
    mr r25, r4
    lwz r3, 0x28(r3)
    mr r26, r5
    bl fn_8015D660
    lfs f1, 0x20(r24)
    lfs f2, 0x24(r24)
    lfs f3, s10y_d_lbl_8038AD24@l(r0)
    bl fn_8015D8DC
    lwz r0, 0x2c(r24)
    cmplwi r0, 0x8
    ble L_8017021C
    li r0, -0x1
    b L_80170250
    L_8017021C:
    lis r3, s10y_d_lbl_80295490@ha
    slwi r4, r0, 3
    addi r0, r3, s10y_d_lbl_80295490@l
    lfs f1, 0x18(r24)
    add r3, r0, r4
    lfs f0, 0x1c(r24)
    lfs f3, 0x0(r3)
    lfs f2, 0x4(r3)
    fmuls f1, f3, f1
    lfs f3, s10y_d_lbl_8038AD20@l(r0)
    fmuls f2, f2, f0
    bl fn_8015D840
    li r0, 0x0
    L_80170250:
    cmpwi r0, 0x0
    bge L_80170260
    li r3, 0x0
    b L_8017098C
    L_80170260:
    bl fn_8017528C
    lis r4, s10y_d_lbl_802FA1B0@ha
    stw r3, 0x98(r1)
    addi r3, r4, s10y_d_lbl_802FA1B0@l
    li r4, 0x1
    bl fn_801884DC
    lwz r3, 0x44(r24)
    addis r0, r3, 0x1
    cmplwi r0, 0xfff1
    bne L_80170358
    bl fn_8017A97C
    lfs f1, 0x10(r24)
    addi r3, r1, 0x8c
    lfs f2, 0x14(r24)
    addi r4, r1, 0x88
    lfs f3, 0x18(r24)
    addi r5, r1, 0x84
    lfs f4, 0x1c(r24)
    addi r6, r1, 0x80
    bl fn_8017AD2C
    lwz r6, 0x84(r1)
    lis r4, 0x4330
    lwz r7, 0x80(r1)
    li r0, 0x0
    lwz r5, 0x8c(r1)
    lwz r3, 0x88(r1)
    stw r5, 0xd4(r1)
    lfd f6, s10y_d_lbl_8038AD38@l(r0)
    stw r4, 0xd0(r1)
    lfs f3, 0x18(r24)
    lfs f1, 0x1c(r24)
    lfd f0, 0xd0(r1)
    stw r6, 0xdc(r1)
    fsubs f2, f0, f6
    stw r4, 0xd8(r1)
    lfd f0, 0xd8(r1)
    stw r3, 0xe4(r1)
    fsubs f0, f0, f6
    stw r4, 0xe0(r1)
    lfd f4, 0xe0(r1)
    fdivs f29, f2, f0
    stw r7, 0xec(r1)
    stw r4, 0xe8(r1)
    lfd f2, 0xe8(r1)
    stw r6, 0xf4(r1)
    stw r4, 0xf0(r1)
    lfd f0, 0xf0(r1)
    fsubs f5, f4, f6
    fsubs f4, f2, f6
    stw r7, 0xfc(r1)
    fsubs f2, f0, f6
    stw r4, 0xf8(r1)
    fdivs f28, f5, f4
    lfd f0, 0xf8(r1)
    stw r0, 0x78(r1)
    stw r0, 0x7c(r1)
    fsubs f0, f0, f6
    fdivs f2, f3, f2
    fdivs f0, f1, f0
    fadds f27, f29, f2
    fadds f26, f28, f0
    b L_801703E0
    L_80170358:
    cmplwi r0, 0xfff0
    bne L_80170364
    bl fn_8017A97C
    L_80170364:
    lwz r3, 0x44(r24)
    addi r4, r1, 0x84
    addi r5, r1, 0x80
    addi r6, r1, 0x7c
    addi r7, r1, 0x78
    bl fn_8017B5CC
    lwz r4, 0x84(r1)
    lis r3, 0x4330
    lwz r0, 0x80(r1)
    stw r4, 0xfc(r1)
    lfd f3, s10y_d_lbl_8038AD38@l(r0)
    stw r3, 0xf8(r1)
    lfs f4, s10y_d_lbl_8038AD24@l(r0)
    lfd f0, 0xf8(r1)
    stw r0, 0xf4(r1)
    fsubs f0, f0, f3
    lfs f5, 0x10(r24)
    stw r3, 0xf0(r1)
    lfs f1, 0x18(r24)
    lfd f2, 0xf0(r1)
    fdivs f7, f4, f0
    lfs f6, 0x14(r24)
    lfs f0, 0x1c(r24)
    fsubs f2, f2, f3
    fadds f1, f5, f1
    fadds f0, f6, f0
    fdivs f2, f4, f2
    fmuls f29, f5, f7
    fmuls f28, f6, f2
    fmuls f27, f7, f1
    fmuls f26, f2, f0
    L_801703E0:
    lwz r3, 0x40(r24)
    addi r4, r1, 0x7c
    bl fn_8016F2BC
    lwz r4, 0x44(r24)
    li r3, 0x0
    lwz r5, 0x7c(r1)
    lwz r6, 0x78(r1)
    bl fn_8017F550
    mr r31, r3
    lwz r3, 0x44(r24)
    addi r6, r1, 0x74
    li r4, 0x0
    li r5, 0x0
    bl fn_8017B684
    cmpwi r31, 0xd
    beq L_80170424
    b L_80170440
    L_80170424:
    lwz r4, 0x40(r24)
    addi r5, r24, 0x30
    lwz r6, 0x74(r1)
    li r3, 0x2
    li r7, 0x1
    bl fn_80172EF8
    b L_80170458
    L_80170440:
    lwz r4, 0x40(r24)
    addi r5, r24, 0x30
    lwz r6, 0x74(r1)
    li r3, 0x0
    li r7, 0x1
    bl fn_80172EF8
    L_80170458:
    lfs f31, s10y_d_lbl_8038AD20@l(r0)
    addi r30, r1, 0xac
    addi r29, r1, 0xb8
    addi r28, r1, 0xc4
    li r27, 0x0
    b L_801708B0
    L_80170470:
    lfs f30, 0x8(r25)
    fcmpo cr0, f30, f31
    blt L_801708A8
    lwz r0, 0x40(r24)
    rlwinm. r0, r0, 0, 18, 18
    beq L_80170578
    lfs f1, 0x18(r24)
    li r3, 0x0
    lfs f0, s10y_d_lbl_8038AD34@l(r0)
    li r5, 0x5
    li r6, 0x5
    li r7, 0x0
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0xf8(r1)
    lwz r4, 0xfc(r1)
    bl fn_80182774
    lwz r4, s10y_d_lbl_80386AF0@l(r0)
    li r6, 0xb8
    lfs f0, s10y_d_lbl_8038AD20@l(r0)
    li r5, 0x1
    lwz r3, 0x8(r4)
    stfs f0, 0x70(r1)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    lwz r9, 0x70(r1)
    stb r6, 0x0(r3)
    lwz r4, s10y_d_lbl_80386AF0@l(r0)
    stfs f0, 0x6c(r1)
    lwz r3, 0x8(r4)
    stfs f0, 0x68(r1)
    addi r0, r3, 0x2
    lwz r8, 0x6c(r1)
    stw r0, 0x8(r4)
    lwz r7, 0x68(r1)
    sth r5, 0x0(r3)
    lwz r4, s10y_d_lbl_80386AF0@l(r0)
    stfs f0, 0x64(r1)
    lwz r3, 0x8(r4)
    stfs f0, 0x60(r1)
    addi r0, r3, 0x4
    lwz r6, 0x64(r1)
    stw r0, 0x8(r4)
    lwz r5, 0x60(r1)
    stw r9, 0x0(r3)
    lwz r4, s10y_d_lbl_80386AF0@l(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r8, 0x0(r3)
    lwz r4, s10y_d_lbl_80386AF0@l(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r7, 0x0(r3)
    lwz r4, s10y_d_lbl_80386AF0@l(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r6, 0x0(r3)
    lwz r4, s10y_d_lbl_80386AF0@l(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r5, 0x0(r3)
    b L_801708A8
    L_80170578:
    stfs f31, 0xa0(r1)
    addi r3, r1, 0xa0
    mr r4, r3
    stfs f31, 0xa4(r1)
    stfs f31, 0xa8(r1)
    lfs f1, 0x18(r24)
    stfs f1, 0xac(r1)
    stfs f31, 0xb0(r1)
    stfs f31, 0xb4(r1)
    stfs f31, 0xb8(r1)
    lfs f0, 0x1c(r24)
    stfs f0, 0xbc(r1)
    stfs f31, 0xc0(r1)
    stfs f1, 0xc4(r1)
    stfs f0, 0xc8(r1)
    stfs f31, 0xcc(r1)
    bl fn_8015EA1C
    mr r3, r30
    mr r4, r30
    bl fn_8015EA1C
    mr r3, r29
    mr r4, r29
    bl fn_8015EA1C
    mr r3, r28
    mr r4, r28
    bl fn_8015EA1C
    lfs f1, 0x8(r25)
    bl fn_80175064
    lwz r4, s10y_d_lbl_80386AF0@l(r0)
    li r6, 0x98
    stfs f1, 0x54(r1)
    li r5, 0x4
    lwz r3, 0x8(r4)
    stfs f29, 0x50(r1)
    addi r0, r3, 0x1
    lwz r9, 0x54(r1)
    stw r0, 0x8(r4)
    lwz r8, 0x50(r1)
    stb r6, 0x0(r3)
    lwz r4, s10y_d_lbl_80386AF0@l(r0)
    stfs f28, 0x4c(r1)
    lwz r3, 0x8(r4)
    stfs f1, 0x40(r1)
    addi r0, r3, 0x2
    lwz r7, 0x4c(r1)
    stw r0, 0x8(r4)
    lwz r6, 0x40(r1)
    sth r5, 0x0(r3)
    lfs f2, 0x0(r25)
    lfs f0, 0xa0(r1)
    lwz r4, s10y_d_lbl_80386AF0@l(r0)
    fadds f0, f2, f0
    stfs f27, 0x3c(r1)
    lwz r3, 0x8(r4)
    lfs f2, 0x4(r25)
    stfs f0, 0x5c(r1)
    addi r0, r3, 0x4
    lfs f0, 0xa4(r1)
    lwz r10, 0x5c(r1)
    stw r0, 0x8(r4)
    fadds f0, f2, f0
    lwz r5, 0x3c(r1)
    stw r10, 0x0(r3)
    lwz r4, s10y_d_lbl_80386AF0@l(r0)
    stfs f0, 0x58(r1)
    lwz r3, 0x8(r4)
    lwz r10, 0x58(r1)
    addi r0, r3, 0x4
    stfs f28, 0x38(r1)
    stw r0, 0x8(r4)
    stw r10, 0x0(r3)
    lwz r4, s10y_d_lbl_80386AF0@l(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r9, 0x0(r3)
    lwz r4, s10y_d_lbl_80386AF0@l(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r8, 0x0(r3)
    lwz r4, s10y_d_lbl_80386AF0@l(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r7, 0x0(r3)
    lwz r4, s10y_d_lbl_80386AF0@l(r0)
    lfs f2, 0x0(r25)
    lfs f0, 0xac(r1)
    lwz r3, 0x8(r4)
    fadds f0, f2, f0
    lfs f3, 0x4(r25)
    lfs f2, 0xb0(r1)
    addi r0, r3, 0x4
    stfs f0, 0x48(r1)
    fadds f0, f3, f2
    stw r0, 0x8(r4)
    lwz r0, 0x48(r1)
    stfs f0, 0x44(r1)
    stw r0, 0x0(r3)
    lwz r7, 0x44(r1)
    lwz r4, s10y_d_lbl_80386AF0@l(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r7, 0x0(r3)
    lwz r4, s10y_d_lbl_80386AF0@l(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r6, 0x0(r3)
    lwz r4, s10y_d_lbl_80386AF0@l(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r5, 0x0(r3)
    lwz r4, s10y_d_lbl_80386AF0@l(r0)
    stfs f1, 0x2c(r1)
    lwz r3, 0x8(r4)
    stfs f29, 0x28(r1)
    addi r0, r3, 0x4
    lwz r5, 0x38(r1)
    stw r0, 0x8(r4)
    lwz r10, 0x2c(r1)
    stw r5, 0x0(r3)
    lwz r9, 0x28(r1)
    lfs f2, 0x0(r25)
    lfs f0, 0xb8(r1)
    lwz r4, s10y_d_lbl_80386AF0@l(r0)
    fadds f0, f2, f0
    stfs f26, 0x24(r1)
    lwz r3, 0x8(r4)
    lfs f2, 0x4(r25)
    stfs f0, 0x34(r1)
    addi r0, r3, 0x4
    lfs f0, 0xbc(r1)
    lwz r5, 0x34(r1)
    stw r0, 0x8(r4)
    fadds f0, f2, f0
    lwz r8, 0x24(r1)
    stw r5, 0x0(r3)
    lwz r4, s10y_d_lbl_80386AF0@l(r0)
    stfs f0, 0x30(r1)
    lwz r3, 0x8(r4)
    lwz r5, 0x30(r1)
    addi r0, r3, 0x4
    stfs f1, 0x18(r1)
    stw r0, 0x8(r4)
    lwz r7, 0x18(r1)
    stw r5, 0x0(r3)
    lwz r4, s10y_d_lbl_80386AF0@l(r0)
    stfs f27, 0x14(r1)
    lwz r3, 0x8(r4)
    stfs f26, 0x10(r1)
    addi r0, r3, 0x4
    lwz r6, 0x14(r1)
    stw r0, 0x8(r4)
    lwz r5, 0x10(r1)
    stw r10, 0x0(r3)
    lwz r4, s10y_d_lbl_80386AF0@l(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r9, 0x0(r3)
    lwz r4, s10y_d_lbl_80386AF0@l(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r8, 0x0(r3)
    lwz r4, s10y_d_lbl_80386AF0@l(r0)
    lfs f1, 0x0(r25)
    lfs f0, 0xc4(r1)
    lwz r3, 0x8(r4)
    fadds f0, f1, f0
    lfs f2, 0x4(r25)
    lfs f1, 0xc8(r1)
    addi r0, r3, 0x4
    stfs f0, 0x20(r1)
    fadds f0, f2, f1
    stw r0, 0x8(r4)
    lwz r0, 0x20(r1)
    stfs f0, 0x1c(r1)
    stw r0, 0x0(r3)
    lwz r8, 0x1c(r1)
    lwz r4, s10y_d_lbl_80386AF0@l(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r8, 0x0(r3)
    lwz r4, s10y_d_lbl_80386AF0@l(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r7, 0x0(r3)
    lwz r4, s10y_d_lbl_80386AF0@l(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r6, 0x0(r3)
    lwz r4, s10y_d_lbl_80386AF0@l(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r5, 0x0(r3)
    L_801708A8:
    addi r27, r27, 0x1
    addi r25, r25, 0x20
    L_801708B0:
    cmplw r27, r26
    blt L_80170470
    bl fn_8015D1C4
    lis r3, s10y_d_lbl_802FA0B0@ha
    li r4, 0x0
    addi r3, r3, s10y_d_lbl_802FA0B0@l
    bl fn_8018898C
    bl fn_801818A4
    bl fn_8017528C
    lwz r0, 0x98(r1)
    cmpwi r31, 0xd
    subf r0, r0, r3
    stw r0, 0x9c(r1)
    beq L_801708EC
    b L_80170904
    L_801708EC:
    lwz r0, s10y_d_lbl_80386978@l(r0)
    lis r3, s10y_d_lbl_802FA700@ha
    addi r3, r3, s10y_d_lbl_802FA700@l
    stw r3, 0x90(r1)
    stw r0, 0x94(r1)
    b L_80170918
    L_80170904:
    lwz r0, s10y_d_lbl_8038697C@l(r0)
    lis r3, s10y_d_lbl_802FA640@ha
    addi r3, r3, s10y_d_lbl_802FA640@l
    stw r3, 0x90(r1)
    stw r0, 0x94(r1)
    L_80170918:
    lwz r3, 0x40(r24)
    rlwinm. r0, r3, 0, 14, 14
    beq L_80170938
    addi r3, r1, 0x90
    li r4, 0x2
    li r5, 0x2
    bl fn_80176734
    b L_80170988
    L_80170938:
    rlwinm. r0, r3, 0, 21, 21
    beq L_80170954
    addi r3, r1, 0x90
    li r4, 0x2
    li r5, 0x2
    bl fn_80176990
    b L_80170988
    L_80170954:
    rlwinm. r0, r3, 0, 4, 7
    beq L_80170974
    fmr f1, f30
    addi r3, r1, 0x90
    li r4, 0x2
    li r5, 0x2
    bl fn_80176A14
    b L_80170988
    L_80170974:
    fmr f1, f30
    addi r3, r1, 0x90
    li r4, 0x2
    li r5, 0x2
    bl fn_80176834
    L_80170988:
    li r3, 0x0
    L_8017098C:
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lfd f31, -0x10(r10)
    psq_l f30, -0x18(r10), 0, 0
    lfd f30, -0x20(r10)
    psq_l f29, -0x28(r10), 0, 0
    lfd f29, -0x30(r10)
    psq_l f28, -0x38(r10), 0, 0
    lfd f28, -0x40(r10)
    psq_l f27, -0x48(r10), 0, 0
    lfd f27, -0x50(r10)
    psq_l f26, -0x58(r10), 0, 0
    lfd f26, -0x60(r10)
    lmw r24, -0x80(r10)
    lwz r0, 0x4(r10)
    mtlr r0
    mr r1, r10
    blr
}
