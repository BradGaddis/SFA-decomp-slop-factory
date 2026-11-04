#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 s10y_d_lbl_8021CBE0[];
extern u8 s10y_d_lbl_80385AA8[];
extern u8 s10y_d_lbl_80386BE0[];
extern u8 s10y_d_lbl_8038B388[];
extern u8 s10y_d_lbl_8038B390[];
extern u8 s10y_d_lbl_8038B398[];
extern u8 s10y_d_lbl_8038B3A0[];
extern u8 s10y_d_lbl_8038B3A8[];
extern u8 s10y_d_lbl_8038B3B0[];
extern u8 s10y_d_lbl_8038B3B8[];
extern u8 s10y_d_lbl_8038B3C0[];
extern u8 s10y_d_lbl_8038B3C8[];
extern u8 s10y_d_lbl_8038B3D0[];
extern u8 s10y_d_lbl_8038B3D8[];
extern u8 s10y_d_lbl_8038B3E0[];
extern u8 s10y_d_lbl_8038B3E8[];
extern u8 s10y_d_lbl_8038B3F0[];
extern u8 s10y_d_lbl_8038B3F8[];
extern u8 s10y_d_lbl_8038B400[];
extern u8 s10y_d_lbl_8038B408[];
extern u8 s10y_d_lbl_8038B410[];
extern u8 s10y_d_lbl_8038B418[];
extern u8 s10y_d_lbl_8038B420[];
extern u8 s10y_d_lbl_8038B428[];
extern u8 s10y_d_lbl_8038B430[];
extern u8 s10y_d_lbl_8038B438[];
extern u8 s10y_d_lbl_8038B440[];
extern u8 s10y_d_lbl_8038B448[];
extern u8 s10y_d_lbl_8038B450[];
extern u8 s10y_d_lbl_8038B458[];
extern u8 s10y_d_lbl_8038B460[];
extern u8 s10y_d_lbl_8038B468[];
extern u8 s10y_d_lbl_8038B470[];
extern u8 s10y_d_lbl_8038B478[];
extern u8 s10y_d_lbl_8038B480[];
extern u8 s10y_d_lbl_8038B488[];
extern u8 s10y_d_lbl_8038B490[];
extern void fn_801FF870(void);
extern void fn_801FFFF0(void);

asm void fn_801FD478(void) {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stfd f31, 0xa0(r1)
    psq_st f31, 0xa8(r1), 0, 0
    stfd f30, 0x90(r1)
    psq_st f30, 0x98(r1), 0, 0
    stfd f29, 0x80(r1)
    psq_st f29, 0x88(r1), 0, 0
    stfd f28, 0x70(r1)
    psq_st f28, 0x78(r1), 0, 0
    stfd f27, 0x60(r1)
    psq_st f27, 0x68(r1), 0, 0
    stfd f2, 0x10(r1)
    lis r3, s10y_d_lbl_8021CBE0@ha
    addi r3, r3, s10y_d_lbl_8021CBE0@l
    lwz r5, 0x10(r1)
    stfd f1, 0x8(r1)
    lwz r11, 0x14(r1)
    clrlwi r7, r5, 1
    lwz r0, 0x8(r1)
    or. r4, r7, r11
    lwz r10, 0xc(r1)
    clrlwi r6, r0, 1
    bne L_801FD4E4
    lfd f1, s10y_d_lbl_8038B388@l(r0)
    b L_801FDC70
    L_801FD4E4:
    lis r4, 0x7ff0
    cmpw r6, r4
    bgt L_801FD524
    subis r4, r6, 0x7ff0
    cmplwi r4, 0x0
    bne L_801FD504
    cmplwi r10, 0x0
    bne L_801FD524
    L_801FD504:
    lis r4, 0x7ff0
    cmpw r7, r4
    bgt L_801FD524
    subis r4, r7, 0x7ff0
    cmplwi r4, 0x0
    bne L_801FD534
    cmplwi r11, 0x0
    beq L_801FD534
    L_801FD524:
    lfd f1, 0x8(r1)
    lfd f0, 0x10(r1)
    fadd f1, f1, f0
    b L_801FDC70
    L_801FD534:
    cmpwi r0, 0x0
    li r4, 0x0
    bge L_801FD5B4
    lis r8, 0x4340
    cmpw r7, r8
    blt L_801FD554
    li r4, 0x2
    b L_801FD5B4
    L_801FD554:
    lis r8, 0x3ff0
    cmpw r7, r8
    blt L_801FD5B4
    srawi r8, r7, 20
    subi r8, r8, 0x3ff
    cmpwi r8, 0x14
    ble L_801FD590
    subfic r8, r8, 0x34
    srw r9, r11, r8
    slw r8, r9, r8
    cmplw r11, r8
    bne L_801FD5B4
    clrlwi r4, r9, 31
    subfic r4, r4, 0x2
    b L_801FD5B4
    L_801FD590:
    cmplwi r11, 0x0
    bne L_801FD5B4
    subfic r8, r8, 0x14
    sraw r9, r7, r8
    slw r8, r9, r8
    cmpw r7, r8
    bne L_801FD5B4
    clrlwi r4, r9, 31
    subfic r4, r4, 0x2
    L_801FD5B4:
    cmplwi r11, 0x0
    bne L_801FD684
    subis r8, r7, 0x7ff0
    cmplwi r8, 0x0
    bne L_801FD620
    subis r0, r6, 0x3ff0
    or. r0, r0, r10
    bne L_801FD5E0
    lfd f0, 0x10(r1)
    fsub f1, f0, f0
    b L_801FDC70
    L_801FD5E0:
    lis r0, 0x3ff0
    cmpw r6, r0
    blt L_801FD604
    cmpwi r5, 0x0
    blt L_801FD5FC
    lfd f1, 0x10(r1)
    b L_801FDC70
    L_801FD5FC:
    lfd f1, s10y_d_lbl_8038B390@l(r0)
    b L_801FDC70
    L_801FD604:
    cmpwi r5, 0x0
    bge L_801FD618
    lfd f0, 0x10(r1)
    fneg f1, f0
    b L_801FDC70
    L_801FD618:
    lfd f1, s10y_d_lbl_8038B390@l(r0)
    b L_801FDC70
    L_801FD620:
    subis r8, r7, 0x3ff0
    cmplwi r8, 0x0
    bne L_801FD64C
    cmpwi r5, 0x0
    bge L_801FD644
    lfd f1, s10y_d_lbl_8038B388@l(r0)
    lfd f0, 0x8(r1)
    fdiv f1, f1, f0
    b L_801FDC70
    L_801FD644:
    lfd f1, 0x8(r1)
    b L_801FDC70
    L_801FD64C:
    subis r8, r5, 0x4000
    cmplwi r8, 0x0
    bne L_801FD664
    lfd f0, 0x8(r1)
    fmul f1, f0, f0
    b L_801FDC70
    L_801FD664:
    subis r8, r5, 0x3fe0
    cmplwi r8, 0x0
    bne L_801FD684
    cmpwi r0, 0x0
    blt L_801FD684
    lfd f1, 0x8(r1)
    bl fn_801FFFF0
    b L_801FDC70
    L_801FD684:
    lfd f0, 0x8(r1)
    cmplwi r10, 0x0
    fabs f1, f0
    stfd f1, 0x48(r1)
    bne L_801FD714
    subis r8, r6, 0x7ff0
    cmplwi r8, 0x0
    beq L_801FD6B8
    cmpwi r6, 0x0
    beq L_801FD6B8
    subis r8, r6, 0x3ff0
    cmplwi r8, 0x0
    bne L_801FD714
    L_801FD6B8:
    cmpwi r5, 0x0
    stfd f1, 0x50(r1)
    bge L_801FD6D0
    lfd f0, s10y_d_lbl_8038B388@l(r0)
    fdiv f0, f0, f1
    stfd f0, 0x50(r1)
    L_801FD6D0:
    cmpwi r0, 0x0
    bge L_801FD70C
    subis r0, r6, 0x3ff0
    or. r0, r0, r4
    bne L_801FD6F8
    lfd f0, 0x50(r1)
    fsub f0, f0, f0
    fdiv f0, f0, f0
    stfd f0, 0x50(r1)
    b L_801FD70C
    L_801FD6F8:
    cmpwi r4, 0x1
    bne L_801FD70C
    lfd f0, 0x50(r1)
    fneg f0, f0
    stfd f0, 0x50(r1)
    L_801FD70C:
    lfd f1, 0x50(r1)
    b L_801FDC70
    L_801FD714:
    srawi r8, r0, 31
    addi r0, r8, 0x1
    or. r8, r0, r4
    bne L_801FD738
    lis r3, s10y_d_lbl_80385AA8@ha
    li r0, 0x21
    stw r0, s10y_d_lbl_80386BE0@l(r0)
    lfs f1, s10y_d_lbl_80385AA8@l(r3)
    b L_801FDC70
    L_801FD738:
    lis r8, 0x41e0
    cmpw r7, r8
    ble L_801FD844
    lis r3, 0x43f0
    cmpw r7, r3
    ble L_801FD798
    lis r3, 0x3ff0
    subi r7, r3, 0x1
    cmpw r6, r7
    bgt L_801FD778
    cmpwi r5, 0x0
    bge L_801FD770
    lfd f1, s10y_d_lbl_8038B398@l(r0)
    b L_801FDC70
    L_801FD770:
    lfd f1, s10y_d_lbl_8038B390@l(r0)
    b L_801FDC70
    L_801FD778:
    cmpw r6, r3
    blt L_801FD798
    cmpwi r5, 0x0
    ble L_801FD790
    lfd f1, s10y_d_lbl_8038B398@l(r0)
    b L_801FDC70
    L_801FD790:
    lfd f1, s10y_d_lbl_8038B390@l(r0)
    b L_801FDC70
    L_801FD798:
    lis r3, 0x3ff0
    subi r7, r3, 0x1
    cmpw r6, r7
    bge L_801FD7C0
    cmpwi r5, 0x0
    bge L_801FD7B8
    lfd f1, s10y_d_lbl_8038B398@l(r0)
    b L_801FDC70
    L_801FD7B8:
    lfd f1, s10y_d_lbl_8038B390@l(r0)
    b L_801FDC70
    L_801FD7C0:
    cmpw r6, r3
    ble L_801FD7E0
    cmpwi r5, 0x0
    ble L_801FD7D8
    lfd f1, s10y_d_lbl_8038B398@l(r0)
    b L_801FDC70
    L_801FD7D8:
    lfd f1, s10y_d_lbl_8038B390@l(r0)
    b L_801FDC70
    L_801FD7E0:
    lfd f2, 0x8(r1)
    li r3, 0x0
    lfd f0, s10y_d_lbl_8038B388@l(r0)
    lfd f1, s10y_d_lbl_8038B3B0@l(r0)
    fsub f6, f2, f0
    lfd f0, s10y_d_lbl_8038B3A8@l(r0)
    lfd f2, s10y_d_lbl_8038B3B8@l(r0)
    lfd f3, s10y_d_lbl_8038B3A0@l(r0)
    fnmsub f4, f1, f6, f0
    lfd f0, s10y_d_lbl_8038B3C8@l(r0)
    lfd f1, s10y_d_lbl_8038B3C0@l(r0)
    fmul f5, f6, f6
    stfd f6, 0x28(r1)
    fnmsub f3, f6, f4, f3
    fmul f2, f2, f6
    fmul f3, f5, f3
    fmul f0, f0, f3
    fmsub f1, f1, f6, f0
    fadd f0, f2, f1
    stfd f0, 0x30(r1)
    stw r3, 0x34(r1)
    lfd f0, 0x30(r1)
    fsub f0, f0, f2
    fsub f0, f1, f0
    b L_801FDA2C
    L_801FD844:
    lis r5, 0x10
    li r10, 0x0
    cmpw r6, r5
    bge L_801FD86C
    lfd f1, 0x48(r1)
    li r10, -0x35
    lfd f0, s10y_d_lbl_8038B3D0@l(r0)
    fmul f0, f1, f0
    stfd f0, 0x48(r1)
    lwz r6, 0x48(r1)
    L_801FD86C:
    lis r5, 0x4
    clrlwi r8, r6, 12
    subi r5, r5, 0x6772
    srawi r6, r6, 20
    cmpw r8, r5
    oris r7, r8, 0x3ff0
    add r10, r6, r10
    subi r10, r10, 0x3ff
    bgt L_801FD898
    li r11, 0x0
    b L_801FD8BC
    L_801FD898:
    lis r5, 0xc
    subi r5, r5, 0x4986
    cmpw r8, r5
    bge L_801FD8B0
    li r11, 0x1
    b L_801FD8BC
    L_801FD8B0:
    subis r7, r7, 0x10
    li r11, 0x0
    addi r10, r10, 0x1
    L_801FD8BC:
    stw r7, 0x48(r1)
    srawi r5, r7, 1
    slwi r9, r11, 3
    addi r6, r3, 0x0
    lfd f30, 0x48(r1)
    oris r8, r5, 0x2000
    lfdx f5, r6, r9
    addi r7, r3, 0x20
    lfd f1, s10y_d_lbl_8038B390@l(r0)
    xoris r6, r10, 0x8000
    fadd f0, f30, f5
    lfd f2, s10y_d_lbl_8038B388@l(r0)
    lis r5, 0x4330
    addi r10, r3, 0x10
    fsub f31, f30, f5
    lfd f4, s10y_d_lbl_8038B400@l(r0)
    fdiv f28, f2, f0
    lfd f0, s10y_d_lbl_8038B3F8@l(r0)
    lfd f3, s10y_d_lbl_8038B3F0@l(r0)
    addis r8, r8, 0x8
    slwi r3, r11, 18
    stfd f1, 0x18(r1)
    fmul f1, f31, f28
    add r3, r8, r3
    stw r3, 0x18(r1)
    li r3, 0x0
    lfd f2, s10y_d_lbl_8038B3E8@l(r0)
    lfd f12, 0x18(r1)
    fmul f27, f1, f1
    stfd f1, 0x20(r1)
    lfd f11, s10y_d_lbl_8038B3E0@l(r0)
    stw r3, 0x24(r1)
    fsub f13, f12, f5
    lfd f9, s10y_d_lbl_8038B3D8@l(r0)
    fmadd f4, f4, f27, f0
    lfd f29, 0x20(r1)
    lfd f10, s10y_d_lbl_8038B408@l(r0)
    fmul f0, f29, f29
    lfd f5, s10y_d_lbl_8038B420@l(r0)
    lfd f6, s10y_d_lbl_8038B418@l(r0)
    fmadd f3, f27, f4, f3
    lfd f8, s10y_d_lbl_8038B410@l(r0)
    lfdx f7, r7, r9
    fnmsub f31, f29, f12, f31
    stw r6, 0x5c(r1)
    lfd f4, s10y_d_lbl_8038B490@l(r0)
    fmadd f12, f27, f3, f2
    stw r5, 0x58(r1)
    lfdx f2, r10, r9
    fsub f30, f30, f13
    lfd f3, 0x58(r1)
    fmul f13, f27, f27
    fmadd f11, f27, f12, f11
    fnmsub f12, f29, f30, f31
    fmadd f9, f27, f11, f9
    fmul f27, f28, f12
    fmul f12, f13, f9
    fadd f11, f29, f1
    fadd f9, f10, f0
    fsub f3, f3, f4
    fmadd f12, f27, f11, f12
    stfd f3, 0x28(r1)
    fadd f4, f9, f12
    stfd f4, 0x18(r1)
    stw r3, 0x1c(r1)
    lfd f9, 0x18(r1)
    fsub f4, f9, f10
    fmul f10, f29, f9
    fsub f0, f4, f0
    fsub f0, f12, f0
    fmul f0, f0, f1
    fmadd f4, f27, f9, f0
    fadd f0, f10, f4
    stfd f0, 0x40(r1)
    stw r3, 0x44(r1)
    lfd f1, 0x40(r1)
    fsub f0, f1, f10
    fmul f8, f8, f1
    fsub f0, f4, f0
    fmul f0, f5, f0
    fmadd f0, f6, f1, f0
    fadd f1, f7, f0
    fadd f0, f8, f1
    fadd f0, f0, f2
    fadd f0, f3, f0
    stfd f0, 0x30(r1)
    stw r3, 0x34(r1)
    lfd f0, 0x30(r1)
    fsub f0, f0, f3
    fsub f0, f0, f2
    fsub f0, f0, f8
    fsub f0, f1, f0
    L_801FDA2C:
    subi r3, r4, 0x1
    lfd f31, s10y_d_lbl_8038B388@l(r0)
    or. r0, r0, r3
    bne L_801FDA40
    lfd f31, s10y_d_lbl_8038B428@l(r0)
    L_801FDA40:
    lfd f1, 0x10(r1)
    li r3, 0x0
    lfd f3, 0x30(r1)
    lis r0, 0x4090
    stfd f1, 0x38(r1)
    fmul f0, f1, f0
    stw r3, 0x3c(r1)
    lfd f2, 0x38(r1)
    fsub f1, f1, f2
    fmul f2, f2, f3
    fmadd f12, f3, f1, f0
    stfd f2, 0x40(r1)
    fadd f0, f12, f2
    stfd f0, 0x50(r1)
    lwz r6, 0x50(r1)
    lwz r5, 0x54(r1)
    cmpw r6, r0
    blt L_801FDAC8
    subis r0, r6, 0x4090
    or. r0, r0, r5
    beq L_801FDAA4
    lfd f1, s10y_d_lbl_8038B430@l(r0)
    fmul f0, f1, f31
    fmul f1, f1, f0
    b L_801FDC70
    L_801FDAA4:
    lfd f1, s10y_d_lbl_8038B438@l(r0)
    fsub f0, f0, f2
    fadd f1, f1, f12
    fcmpo cr0, f1, f0
    ble L_801FDB1C
    lfd f1, s10y_d_lbl_8038B430@l(r0)
    fmul f0, f1, f31
    fmul f1, f1, f0
    b L_801FDC70
    L_801FDAC8:
    lis r3, 0x4091
    clrlwi r4, r6, 1
    subi r0, r3, 0x3400
    cmpw r4, r0
    blt L_801FDB1C
    addis r3, r6, 0x3f6f
    addi r0, r3, 0x3400
    or. r0, r0, r5
    beq L_801FDAFC
    lfd f1, s10y_d_lbl_8038B440@l(r0)
    fmul f0, f1, f31
    fmul f1, f1, f0
    b L_801FDC70
    L_801FDAFC:
    fsub f0, f0, f2
    fcmpo cr0, f12, f0
    cror eq, lt, eq
    bne L_801FDB1C
    lfd f1, s10y_d_lbl_8038B440@l(r0)
    fmul f0, f1, f31
    fmul f1, f1, f0
    b L_801FDC70
    L_801FDB1C:
    clrlwi r3, r6, 1
    lis r0, 0x3fe0
    cmpw r3, r0
    extrwi r4, r6, 11, 1
    li r3, 0x0
    ble L_801FDB94
    lis r3, 0x10
    subi r0, r4, 0x3fe
    sraw r0, r3, r0
    lfd f0, s10y_d_lbl_8038B390@l(r0)
    add r7, r6, r0
    subi r3, r3, 0x1
    clrlwi r0, r7, 1
    stfd f0, 0x28(r1)
    srawi r4, r0, 20
    clrlwi r0, r7, 12
    subi r5, r4, 0x3ff
    cmpwi r6, 0x0
    sraw r4, r3, r5
    oris r3, r0, 0x10
    andc r4, r7, r4
    subfic r0, r5, 0x14
    stw r4, 0x28(r1)
    sraw r3, r3, r0
    bge L_801FDB84
    neg r3, r3
    L_801FDB84:
    lfd f1, 0x40(r1)
    lfd f0, 0x28(r1)
    fsub f0, f1, f0
    stfd f0, 0x40(r1)
    L_801FDB94:
    lfd f2, 0x40(r1)
    li r0, 0x0
    lfd f1, s10y_d_lbl_8038B458@l(r0)
    slwi r4, r3, 20
    fadd f0, f12, f2
    lfd f10, s10y_d_lbl_8038B448@l(r0)
    lfd f9, s10y_d_lbl_8038B450@l(r0)
    lfd f6, s10y_d_lbl_8038B480@l(r0)
    stfd f0, 0x28(r1)
    lfd f5, s10y_d_lbl_8038B478@l(r0)
    stw r0, 0x2c(r1)
    lfd f0, s10y_d_lbl_8038B470@l(r0)
    lfd f11, 0x28(r1)
    lfd f4, s10y_d_lbl_8038B468@l(r0)
    fsub f8, f11, f2
    lfd f3, s10y_d_lbl_8038B460@l(r0)
    fmul f7, f1, f11
    lfd f2, s10y_d_lbl_8038B488@l(r0)
    lfd f1, s10y_d_lbl_8038B388@l(r0)
    fsub f8, f12, f8
    fmul f10, f10, f11
    fmadd f11, f9, f8, f7
    fadd f9, f10, f11
    fmul f7, f9, f9
    stfd f9, 0x50(r1)
    fsub f8, f9, f10
    fmadd f5, f6, f7, f5
    stfd f7, 0x28(r1)
    fsub f6, f11, f8
    fmadd f5, f7, f5, f0
    fmadd f0, f9, f6, f6
    fmadd f4, f7, f5, f4
    fmadd f3, f7, f4, f3
    fmul f3, f7, f3
    fsub f4, f9, f3
    fmul f3, f9, f4
    stfd f4, 0x30(r1)
    fsub f2, f4, f2
    fdiv f2, f3, f2
    fsub f0, f2, f0
    fsub f0, f0, f9
    fsub f1, f1, f0
    stfd f1, 0x50(r1)
    lwz r0, 0x50(r1)
    add r0, r0, r4
    srawi. r0, r0, 20
    bgt L_801FDC5C
    bl fn_801FF870
    stfd f1, 0x50(r1)
    b L_801FDC68
    L_801FDC5C:
    lwz r0, 0x50(r1)
    add r0, r0, r4
    stw r0, 0x50(r1)
    L_801FDC68:
    lfd f0, 0x50(r1)
    fmul f1, f31, f0
    L_801FDC70:
    psq_l f31, 0xa8(r1), 0, 0
    lfd f31, 0xa0(r1)
    psq_l f30, 0x98(r1), 0, 0
    lfd f30, 0x90(r1)
    psq_l f29, 0x88(r1), 0, 0
    lfd f29, 0x80(r1)
    psq_l f28, 0x78(r1), 0, 0
    lfd f28, 0x70(r1)
    psq_l f27, 0x68(r1), 0, 0
    lwz r0, 0xb4(r1)
    lfd f27, 0x60(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}
