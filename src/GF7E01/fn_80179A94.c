#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 s10y_d_lbl_8038AE28[];
extern u8 s10y_d_lbl_8038AE2C[];
extern u8 s10y_d_lbl_8038AE30[];
extern u8 s10y_d_lbl_8038AE38[];
extern void fn_801781FC(void);
extern void fn_8017886C(void);
extern void fn_80178E98(void);
extern void fn_801EFB1C(void);

asm void fn_80179A94(void) {
    nofralloc
    stwu r1, -0x3ff0(r1)
    mflr r0
    stw r0, 0x3ff4(r1)
    li r0, 0x3fe8
    stfd f31, 0x3fe0(r1)
    psq_stx f31, r1, r0, 0, 0
    stmw r23, 0x3fbc(r1)
    mr r31, r4
    lwz r4, 0x0(r4)
    mr r30, r3
    mr r27, r5
    lhz r0, 0x0(r4)
    rlwinm. r0, r0, 0, 23, 23
    beq L_80179C5C
    lwz r3, 0x0(r27)
    mr r29, r30
    lhz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 23, 23
    bne L_8017A34C
    li r30, 0x0
    mr r28, r30
    b L_80179C48
    L_80179AEC:
    mr r3, r31
    mr r4, r29
    mr r5, r30
    bl fn_80178E98
    cmplwi r27, 0x0
    beq L_80179C3C
    lwz r3, 0x8(r31)
    addi r0, r28, 0x4
    lbzx r0, r3, r0
    cmplwi r0, 0x7
    bne L_80179C3C
    lwz r5, 0x0(r27)
    lwz r6, 0x18(r27)
    lhz r4, 0x0(r5)
    rlwinm. r0, r4, 0, 30, 30
    beq L_80179B48
    lwz r3, 0x8(r27)
    addi r0, r28, 0x7
    lbzx r0, r3, r0
    rlwinm. r0, r0, 0, 30, 30
    beq L_80179B48
    li r3, 0x0
    b L_80179BC4
    L_80179B48:
    rlwinm. r0, r4, 0, 29, 29
    beq L_80179BA0
    cmpwi r6, 0x0
    beq L_80179BA0
    lwz r0, 0x8(r27)
    add r7, r0, r28
    lbz r0, 0x7(r7)
    rlwinm. r0, r0, 0, 29, 29
    beq L_80179B74
    li r6, 0x0
    b L_80179BA0
    L_80179B74:
    lhz r0, 0x6(r5)
    subi r3, r6, 0x1
    lwz r4, 0x4(r27)
    mullw r0, r3, r0
    lwz r5, 0x8(r7)
    lwz r3, 0x10(r27)
    lwz r4, 0xc(r4)
    add r0, r0, r5
    add r3, r0, r3
    add r3, r4, r3
    b L_80179BC4
    L_80179BA0:
    lwz r3, 0x4(r27)
    addi r4, r28, 0xc
    lwz r5, 0x8(r27)
    lwz r0, 0xc(r3)
    lwz r3, 0x10(r27)
    mullw r0, r6, r0
    lwzx r4, r5, r4
    add r3, r0, r3
    add r3, r4, r3
    L_80179BC4:
    lbz r6, 0x0(r3)
    lbz r5, 0x1(r3)
    lbz r4, 0x2(r3)
    lbz r0, 0x3(r3)
    stb r6, 0x13(r1)
    stb r5, 0x12(r1)
    stb r4, 0x11(r1)
    stb r0, 0x10(r1)
    lfs f0, 0x10(r1)
    stfs f0, 0x0(r29)
    lbz r6, 0x4(r3)
    lbz r5, 0x5(r3)
    lbz r4, 0x6(r3)
    lbz r0, 0x7(r3)
    stb r6, 0xf(r1)
    stb r5, 0xe(r1)
    stb r4, 0xd(r1)
    stb r0, 0xc(r1)
    lfs f0, 0xc(r1)
    stfs f0, 0x4(r29)
    lbz r6, 0x8(r3)
    lbz r5, 0x9(r3)
    lbz r4, 0xa(r3)
    lbz r0, 0xb(r3)
    stb r6, 0xb(r1)
    stb r5, 0xa(r1)
    stb r4, 0x9(r1)
    stb r0, 0x8(r1)
    lfs f0, 0x8(r1)
    stfs f0, 0x8(r29)
    L_80179C3C:
    addi r29, r29, 0x20
    addi r28, r28, 0x10
    addi r30, r30, 0x1
    L_80179C48:
    lwz r3, 0x0(r31)
    lhz r0, 0x2(r3)
    cmpw r30, r0
    blt L_80179AEC
    b L_8017A34C
    L_80179C5C:
    lbz r0, 0xf(r4)
    clrlwi r7, r0, 28
    cmpwi r7, 0x2
    bge L_80179D54
    cmpwi r7, 0x0
    bge L_80179C78
    b L_80179D54
    L_80179C78:
    lfs f1, 0x1c(r31)
    lhz r0, 0x4(r4)
    fctiwz f0, f1
    stfd f0, 0x3ee8(r1)
    lwz r6, 0x3eec(r1)
    addi r29, r6, 0x1
    cmpw r29, r0
    bge L_8017A334
    xoris r3, r6, 0x8000
    lis r0, 0x4330
    stw r3, 0x3eec(r1)
    lfd f3, s10y_d_lbl_8038AE38@l(r0)
    stw r0, 0x3ee8(r1)
    lfs f0, s10y_d_lbl_8038AE2C@l(r0)
    lfd f2, 0x3ee8(r1)
    fsubs f2, f2, f3
    fsubs f31, f1, f2
    fcmpu cr0, f0, f31
    bne L_80179D08
    bl fn_801EFB1C
    stw r3, 0x18(r31)
    mr r24, r30
    li r23, 0x0
    b L_80179CF4
    L_80179CD8:
    mr r3, r24
    mr r4, r31
    mr r5, r27
    mr r6, r23
    bl fn_8017886C
    addi r24, r24, 0x20
    addi r23, r23, 0x1
    L_80179CF4:
    lwz r3, 0x0(r31)
    lhz r0, 0x2(r3)
    cmpw r23, r0
    blt L_80179CD8
    b L_8017A34C
    L_80179D08:
    lfs f0, s10y_d_lbl_8038AE28@l(r0)
    fcmpu cr0, f0, f31
    bne L_80179E98
    stw r29, 0x18(r31)
    mr r24, r30
    li r23, 0x0
    b L_80179D40
    L_80179D24:
    mr r3, r24
    mr r4, r31
    mr r5, r27
    mr r6, r23
    bl fn_8017886C
    addi r24, r24, 0x20
    addi r23, r23, 0x1
    L_80179D40:
    lwz r3, 0x0(r31)
    lhz r0, 0x2(r3)
    cmpw r23, r0
    blt L_80179D24
    b L_8017A34C
    L_80179D54:
    xoris r0, r7, 0x8000
    lis r3, 0x4330
    stw r0, 0x3eec(r1)
    lhz r5, 0x4(r4)
    stw r3, 0x3ee8(r1)
    lfd f2, s10y_d_lbl_8038AE38@l(r0)
    divw r0, r5, r7
    lfd f0, 0x3ee8(r1)
    lfs f3, 0x1c(r31)
    fsubs f0, f0, f2
    fdivs f1, f3, f0
    fctiwz f0, f1
    stfd f0, 0x3ef0(r1)
    lwz r6, 0x3ef4(r1)
    addi r29, r6, 0x1
    cmpw r29, r0
    ble L_80179DE8
    fctiwz f0, f3
    mullw r0, r0, r7
    stw r3, 0x3f00(r1)
    stfd f0, 0x3ef8(r1)
    lwz r4, 0x3efc(r1)
    subf r0, r0, r5
    xoris r0, r0, 0x8000
    stw r3, 0x3f08(r1)
    divw r3, r4, r7
    stw r0, 0x3f0c(r1)
    lfd f0, 0x3f08(r1)
    fsubs f0, f0, f2
    mullw r0, r3, r7
    subf r0, r0, r4
    xoris r0, r0, 0x8000
    stw r0, 0x3f04(r1)
    lfd f1, 0x3f00(r1)
    fsubs f1, f1, f2
    fdivs f31, f1, f0
    b L_80179E00
    L_80179DE8:
    xoris r0, r6, 0x8000
    stw r3, 0x3f10(r1)
    stw r0, 0x3f14(r1)
    lfd f0, 0x3f10(r1)
    fsubs f0, f0, f2
    fsubs f31, f1, f0
    L_80179E00:
    lfs f0, s10y_d_lbl_8038AE2C@l(r0)
    fcmpu cr0, f0, f31
    bne L_80179E4C
    stw r6, 0x18(r31)
    mr r24, r30
    li r23, 0x0
    b L_80179E38
    L_80179E1C:
    mr r3, r24
    mr r4, r31
    mr r5, r27
    mr r6, r23
    bl fn_8017886C
    addi r24, r24, 0x20
    addi r23, r23, 0x1
    L_80179E38:
    lwz r3, 0x0(r31)
    lhz r0, 0x2(r3)
    cmpw r23, r0
    blt L_80179E1C
    b L_8017A34C
    L_80179E4C:
    lfs f0, s10y_d_lbl_8038AE28@l(r0)
    fcmpu cr0, f0, f31
    bne L_80179E98
    stw r29, 0x18(r31)
    mr r24, r30
    li r23, 0x0
    b L_80179E84
    L_80179E68:
    mr r3, r24
    mr r4, r31
    mr r5, r27
    mr r6, r23
    bl fn_8017886C
    addi r24, r24, 0x20
    addi r23, r23, 0x1
    L_80179E84:
    lwz r3, 0x0(r31)
    lhz r0, 0x2(r3)
    cmpw r23, r0
    blt L_80179E68
    b L_8017A34C
    L_80179E98:
    stw r6, 0x18(r31)
    mr r24, r30
    li r23, 0x0
    b L_80179EC4
    L_80179EA8:
    mr r3, r24
    mr r4, r31
    mr r5, r27
    mr r6, r23
    bl fn_8017886C
    addi r24, r24, 0x20
    addi r23, r23, 0x1
    L_80179EC4:
    lwz r3, 0x0(r31)
    lhz r0, 0x2(r3)
    cmpw r23, r0
    blt L_80179EA8
    addi r28, r1, 0x68
    stw r29, 0x18(r31)
    mr r24, r28
    li r23, 0x0
    b L_80179F04
    L_80179EE8:
    mr r3, r24
    mr r4, r31
    mr r5, r27
    mr r6, r23
    bl fn_8017886C
    addi r24, r24, 0x20
    addi r23, r23, 0x1
    L_80179F04:
    lwz r3, 0x0(r31)
    lhz r0, 0x2(r3)
    cmpw r23, r0
    blt L_80179EE8
    lis r3, 0x1
    lfd f0, s10y_d_lbl_8038AE38@l(r0)
    lfd f4, s10y_d_lbl_8038AE30@l(r0)
    mr r11, r30
    addi r3, r3, -0x8000
    li r12, 0x0
    lis r5, 0x4330
    b L_8017A320
    L_80179F34:
    lfs f2, 0x0(r11)
    lfs f1, 0x0(r28)
    lwz r0, 0x58(r1)
    fsubs f1, f1, f2
    lwz r7, 0x5c(r1)
    lwz r4, 0x60(r1)
    lwz r6, 0x64(r1)
    fmadds f1, f31, f1, f2
    stw r0, 0x20(r1)
    stw r0, 0x3c(r1)
    stfs f1, 0x0(r11)
    lfs f2, 0x4(r11)
    lfs f1, 0x4(r28)
    stw r5, 0x3f00(r1)
    fsubs f1, f1, f2
    stw r5, 0x3ef8(r1)
    fmadds f1, f31, f1, f2
    stw r5, 0x3ef0(r1)
    stw r5, 0x3ee8(r1)
    stfs f1, 0x4(r11)
    lfs f2, 0x8(r11)
    lfs f1, 0x8(r28)
    stw r5, 0x3f10(r1)
    fsubs f1, f1, f2
    stw r5, 0x3f08(r1)
    fmadds f1, f31, f1, f2
    stw r7, 0x24(r1)
    stw r4, 0x28(r1)
    stfs f1, 0x8(r11)
    lha r24, 0x18(r11)
    lha r10, 0x1a(r11)
    lha r23, 0x1c(r11)
    lha r9, 0x18(r28)
    lha r8, 0x1a(r28)
    lha r0, 0x1c(r28)
    sth r24, 0x4c(r1)
    sth r10, 0x4e(r1)
    lwz r10, 0x4c(r1)
    sth r23, 0x50(r1)
    stw r10, 0x14(r1)
    sth r9, 0x52(r1)
    lhz r23, 0x14(r1)
    lwz r9, 0x50(r1)
    sth r8, 0x54(r1)
    lhz r27, 0x16(r1)
    sth r0, 0x56(r1)
    stw r9, 0x18(r1)
    lwz r8, 0x54(r1)
    lhz r0, 0x1a(r1)
    stw r8, 0x1c(r1)
    subf r0, r23, r0
    lhz r25, 0x18(r1)
    lhz r26, 0x1c(r1)
    clrlwi r23, r0, 16
    lhz r24, 0x1e(r1)
    extsh r23, r23
    xoris r23, r23, 0x8000
    subf r26, r27, r26
    subf r25, r25, r24
    stw r23, 0x3f04(r1)
    clrlwi r24, r26, 16
    stw r23, 0x3efc(r1)
    extsh r23, r24
    xoris r23, r23, 0x8000
    clrlwi r24, r25, 16
    lfd f2, 0x3f00(r1)
    extsh r24, r24
    xoris r24, r24, 0x8000
    lfd f1, 0x3ef8(r1)
    stw r24, 0x3f14(r1)
    fsubs f5, f2, f0
    fsubs f3, f1, f0
    stw r23, 0x3ef4(r1)
    lfd f6, 0x3f10(r1)
    stw r23, 0x3eec(r1)
    fmuls f3, f5, f3
    lfd f2, 0x3ef0(r1)
    fsubs f6, f6, f0
    lfd f1, 0x3ee8(r1)
    stw r24, 0x3f0c(r1)
    fsubs f2, f2, f0
    fsubs f1, f1, f0
    lfd f5, 0x3f08(r1)
    stw r10, 0x30(r1)
    fmuls f1, f2, f1
    fsubs f2, f5, f0
    stw r9, 0x34(r1)
    fadds f1, f3, f1
    stw r8, 0x38(r1)
    fmuls f2, f6, f2
    stw r7, 0x40(r1)
    fadds f6, f2, f1
    stw r4, 0x44(r1)
    stw r6, 0x48(r1)
    stw r6, 0x2c(r1)
    sth r0, 0x20(r1)
    sth r26, 0x22(r1)
    sth r25, 0x24(r1)
    stfs f6, 0x28(r1)
    lhz r4, 0x36(r1)
    lhz r0, 0x38(r1)
    addis r4, r4, 0x1
    lhz r7, 0x3a(r1)
    addi r4, r4, -0x8000
    subf r0, r0, r3
    lhz r25, 0x30(r1)
    clrlwi r24, r4, 16
    addis r23, r7, 0x1
    lhz r7, 0x32(r1)
    subf r24, r25, r24
    clrlwi r25, r0, 16
    subf r26, r7, r25
    addi r23, r23, -0x8000
    clrlwi r25, r24, 16
    lhz r27, 0x34(r1)
    clrlwi r29, r26, 16
    clrlwi r7, r23, 16
    subf r30, r27, r7
    extsh r7, r25
    xoris r27, r7, 0x8000
    extsh r7, r29
    xoris r7, r7, 0x8000
    clrlwi r29, r30, 16
    extsh r29, r29
    stw r27, 0x3f2c(r1)
    xoris r29, r29, 0x8000
    stw r5, 0x3f28(r1)
    lfd f1, 0x3f28(r1)
    stw r27, 0x3f34(r1)
    fsubs f3, f1, f0
    stw r5, 0x3f30(r1)
    lfd f1, 0x3f30(r1)
    stw r7, 0x3f3c(r1)
    fsubs f2, f1, f0
    stw r5, 0x3f38(r1)
    lfd f1, 0x3f38(r1)
    fmuls f3, f3, f2
    stw r7, 0x3f44(r1)
    fsubs f2, f1, f0
    stw r5, 0x3f40(r1)
    lfd f1, 0x3f40(r1)
    stw r29, 0x3f1c(r1)
    fsubs f1, f1, f0
    stw r5, 0x3f18(r1)
    lfd f5, 0x3f18(r1)
    fmuls f1, f2, f1
    stw r29, 0x3f24(r1)
    fsubs f5, f5, f0
    stw r5, 0x3f20(r1)
    fadds f1, f3, f1
    lfd f2, 0x3f20(r1)
    sth r4, 0x36(r1)
    fsubs f2, f2, f0
    sth r0, 0x38(r1)
    fmuls f2, f5, f2
    sth r23, 0x3a(r1)
    sth r24, 0x3c(r1)
    fadds f1, f2, f1
    sth r26, 0x3e(r1)
    fcmpo cr0, f6, f1
    sth r30, 0x40(r1)
    stfs f1, 0x44(r1)
    bge L_8017A1EC
    lwz r7, 0x20(r1)
    lwz r4, 0x24(r1)
    lwz r0, 0x28(r1)
    stw r10, 0x3f48(r1)
    stw r9, 0x3f4c(r1)
    stw r8, 0x3f50(r1)
    stw r7, 0x3f54(r1)
    stw r4, 0x3f58(r1)
    stw r0, 0x3f5c(r1)
    stw r6, 0x3f60(r1)
    b L_8017A21C
    L_8017A1EC:
    lwz r9, 0x34(r1)
    lwz r8, 0x38(r1)
    lwz r7, 0x3c(r1)
    lwz r4, 0x40(r1)
    lwz r0, 0x44(r1)
    stw r10, 0x3f48(r1)
    stw r9, 0x3f4c(r1)
    stw r8, 0x3f50(r1)
    stw r7, 0x3f54(r1)
    stw r4, 0x3f58(r1)
    stw r0, 0x3f5c(r1)
    stw r6, 0x3f60(r1)
    L_8017A21C:
    lwz r0, 0x3f54(r1)
    addi r28, r28, 0x20
    lwz r6, 0x3f48(r1)
    addi r12, r12, 0x1
    stw r0, 0x58(r1)
    lwz r4, 0x3f58(r1)
    lha r0, 0x58(r1)
    stw r6, 0x4c(r1)
    xoris r9, r0, 0x8000
    lha r0, 0x5a(r1)
    lhz r8, 0x4c(r1)
    stw r9, 0x3f6c(r1)
    xoris r7, r0, 0x8000
    lwz r6, 0x3f4c(r1)
    stw r5, 0x3f68(r1)
    lwz r10, 0x3f50(r1)
    stw r6, 0x50(r1)
    lfd f1, 0x3f68(r1)
    stw r8, 0x3f74(r1)
    lhz r6, 0x4e(r1)
    fsubs f3, f1, f0
    stw r5, 0x3f70(r1)
    lhz r0, 0x50(r1)
    lfd f1, 0x3f70(r1)
    stw r4, 0x5c(r1)
    fsubs f2, f1, f4
    lwz r9, 0x3f5c(r1)
    lha r4, 0x5c(r1)
    stw r7, 0x3f84(r1)
    fmadds f3, f31, f3, f2
    xoris r4, r4, 0x8000
    stw r5, 0x3f80(r1)
    lwz r8, 0x3f60(r1)
    lfd f1, 0x3f80(r1)
    fctiwz f3, f3
    stw r6, 0x3f8c(r1)
    fsubs f2, f1, f0
    stw r5, 0x3f88(r1)
    lfd f1, 0x3f88(r1)
    stfd f3, 0x3f78(r1)
    fsubs f1, f1, f4
    lwz r6, 0x3f7c(r1)
    stw r4, 0x3f9c(r1)
    fmadds f2, f31, f2, f1
    stw r5, 0x3f98(r1)
    fctiwz f3, f2
    lfd f1, 0x3f98(r1)
    stw r0, 0x3fa4(r1)
    fsubs f2, f1, f0
    stw r5, 0x3fa0(r1)
    lfd f1, 0x3fa0(r1)
    stfd f3, 0x3f90(r1)
    fsubs f1, f1, f4
    sth r6, 0x18(r11)
    lwz r0, 0x3f94(r1)
    fmadds f1, f31, f2, f1
    stw r10, 0x54(r1)
    sth r0, 0x1a(r11)
    fctiwz f1, f1
    stw r9, 0x60(r1)
    stfd f1, 0x3fa8(r1)
    lwz r0, 0x3fac(r1)
    stw r8, 0x64(r1)
    sth r0, 0x1c(r11)
    addi r11, r11, 0x20
    L_8017A320:
    lwz r4, 0x0(r31)
    lhz r0, 0x2(r4)
    cmpw r12, r0
    blt L_80179F34
    b L_8017A34C
    L_8017A334:
    bl fn_801EFB1C
    stw r3, 0x18(r31)
    mr r3, r30
    mr r4, r31
    mr r5, r27
    bl fn_801781FC
    L_8017A34C:
    li r0, 0x3fe8
    psq_lx f31, r1, r0, 0, 0
    lfd f31, 0x3fe0(r1)
    lmw r23, 0x3fbc(r1)
    lwz r0, 0x3ff4(r1)
    mtlr r0
    addi r1, r1, 0x3ff0
    blr
}
