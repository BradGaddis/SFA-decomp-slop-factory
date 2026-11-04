#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 lbl_8_bss_4B8[];
extern u8 lbl_8_data_2638[];
extern void __ptmf_scall(void);
extern void fn_8_261C(void);

asm void fn_8_4F650(void) {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stfd f31, 0xa0(r1)
    psq_st f31, 0xa8(r1), 0, 0
    stfd f30, 0x90(r1)
    psq_st f30, 0x98(r1), 0, 0
    stmw r14, 0x48(r1)
    mr r27, r3
    lis r6, lbl_8_bss_4B8@ha
    lbz r0, 0x99(r3)
    lis r3, lbl_8_data_2638@ha
    mr r16, r4
    mr r15, r5
    cmplwi r0, 0x0
    addi r30, r6, lbl_8_bss_4B8@l
    addi r31, r3, lbl_8_data_2638@l
    beq L_0004F6B0
    lbz r0, 0x9a(r27)
    cmplwi r0, 0x0
    bne L_0004F6B0
    lwz r3, 0x9c(r27)
    addi r0, r3, 0x1
    stw r0, 0x9c(r27)
    L_0004F6B0:
    lwz r14, 0x4(r27)
    cmplwi r14, 0x0
    bne L_0004F6C0
    lwz r14, 0x0(r27)
    L_0004F6C0:
    cmplwi r14, 0x0
    beq L_0004F984
    lbz r0, 0x2(r30)
    extsb. r0, r0
    bne L_0004F770
    lwz r25, 0x1a4(r31)
    li r0, 0x1
    lwz r24, 0x1a8(r31)
    addi r22, r31, 0x1ec
    lwz r23, 0x1ac(r31)
    lwz r21, 0x1b0(r31)
    lwz r20, 0x1b4(r31)
    lwz r19, 0x1b8(r31)
    lwz r18, 0x1bc(r31)
    lwz r17, 0x1c0(r31)
    lwz r12, 0x1c4(r31)
    lwz r11, 0x1c8(r31)
    lwz r10, 0x1cc(r31)
    lwz r9, 0x1d0(r31)
    lwz r8, 0x1d4(r31)
    lwz r7, 0x1d8(r31)
    lwz r6, 0x1dc(r31)
    lwz r5, 0x1e0(r31)
    lwz r4, 0x1e4(r31)
    lwz r3, 0x1e8(r31)
    stw r25, 0x1ec(r31)
    stw r24, 0x1f0(r31)
    stw r23, 0x1f4(r31)
    stw r21, 0xc(r22)
    stw r20, 0x10(r22)
    stw r19, 0x14(r22)
    stw r18, 0x18(r22)
    stw r17, 0x1c(r22)
    stw r12, 0x20(r22)
    stw r11, 0x24(r22)
    stw r10, 0x28(r22)
    stw r9, 0x2c(r22)
    stw r8, 0x30(r22)
    stw r7, 0x34(r22)
    stw r6, 0x38(r22)
    stw r5, 0x3c(r22)
    stw r4, 0x40(r22)
    stw r3, 0x44(r22)
    stb r0, 0x2(r30)
    L_0004F770:
    lwz r0, 0x0(r14)
    addi r12, r31, 0x1ec
    mr r3, r27
    mr r4, r14
    mulli r0, r0, 0xc
    add r12, r12, r0
    bl __ptmf_scall
    nop
    lfs f6, 0x4(r16)
    lfs f0, 0x8(r3)
    lfs f7, 0x0(r16)
    fmuls f0, f6, f0
    lfs f1, 0x0(r3)
    lfs f5, 0x10(r16)
    lfs f3, 0xc(r16)
    fmadds f0, f7, f1, f0
    lfs f4, 0x8(r16)
    lfs f2, 0x14(r16)
    stfs f0, 0xbc(r27)
    lfs f0, 0xc(r3)
    lfs f1, 0x4(r3)
    fmuls f0, f6, f0
    fmadds f0, f7, f1, f0
    stfs f0, 0xc0(r27)
    lfs f0, 0x14(r3)
    lfs f1, 0x10(r3)
    fmuls f0, f6, f0
    fmadds f0, f7, f1, f0
    fadds f0, f5, f0
    stfs f0, 0xcc(r27)
    lfs f0, 0x8(r3)
    lfs f1, 0x0(r3)
    fmuls f0, f3, f0
    fmadds f0, f4, f1, f0
    stfs f0, 0xc4(r27)
    lfs f0, 0xc(r3)
    lfs f1, 0x4(r3)
    fmuls f0, f3, f0
    fmadds f0, f4, f1, f0
    stfs f0, 0xc8(r27)
    lfs f0, 0x14(r3)
    lfs f1, 0x10(r3)
    fmuls f0, f3, f0
    fmadds f0, f4, f1, f0
    fadds f0, f2, f0
    stfs f0, 0xd0(r27)
    lbz r0, 0x3(r30)
    extsb. r0, r0
    bne L_0004F8D0
    lwz r24, 0x264(r31)
    li r0, 0x1
    lwz r23, 0x268(r31)
    addi r21, r31, 0x2ac
    lwz r22, 0x26c(r31)
    lwz r20, 0x270(r31)
    lwz r19, 0x274(r31)
    lwz r18, 0x278(r31)
    lwz r17, 0x27c(r31)
    lwz r16, 0x280(r31)
    lwz r12, 0x284(r31)
    lwz r11, 0x288(r31)
    lwz r10, 0x28c(r31)
    lwz r9, 0x290(r31)
    lwz r8, 0x294(r31)
    lwz r7, 0x298(r31)
    lwz r6, 0x29c(r31)
    lwz r5, 0x2a0(r31)
    lwz r4, 0x2a4(r31)
    lwz r3, 0x2a8(r31)
    stw r24, 0x2ac(r31)
    stw r23, 0x2b0(r31)
    stw r22, 0x2b4(r31)
    stw r20, 0xc(r21)
    stw r19, 0x10(r21)
    stw r18, 0x14(r21)
    stw r17, 0x18(r21)
    stw r16, 0x1c(r21)
    stw r12, 0x20(r21)
    stw r11, 0x24(r21)
    stw r10, 0x28(r21)
    stw r9, 0x2c(r21)
    stw r8, 0x30(r21)
    stw r7, 0x34(r21)
    stw r6, 0x38(r21)
    stw r5, 0x3c(r21)
    stw r4, 0x40(r21)
    stw r3, 0x44(r21)
    stb r0, 0x3(r30)
    L_0004F8D0:
    lwz r0, 0x0(r14)
    addi r12, r31, 0x2ac
    mr r3, r27
    mr r4, r14
    mulli r0, r0, 0xc
    add r12, r12, r0
    bl __ptmf_scall
    nop
    lfs f1, 0x0(r15)
    lfs f0, 0x0(r3)
    lfs f7, 0x10(r15)
    fmuls f0, f1, f0
    lfs f5, 0x4(r15)
    lfs f6, 0x14(r15)
    lfs f3, 0x8(r15)
    stfs f0, 0xd4(r27)
    lfs f4, 0x18(r15)
    lfs f2, 0x0(r3)
    lfs f0, 0x10(r3)
    lfs f1, 0xc(r15)
    fmadds f0, f7, f2, f0
    lfs f2, 0x1c(r15)
    stfs f0, 0xe4(r27)
    lfs f0, 0x4(r3)
    fmuls f0, f5, f0
    stfs f0, 0xd8(r27)
    lfs f5, 0x4(r3)
    lfs f0, 0x14(r3)
    fmadds f0, f6, f5, f0
    stfs f0, 0xe8(r27)
    lfs f0, 0x8(r3)
    fmuls f0, f3, f0
    stfs f0, 0xdc(r27)
    lfs f3, 0x8(r3)
    lfs f0, 0x18(r3)
    fmadds f0, f4, f3, f0
    stfs f0, 0xec(r27)
    lfs f0, 0xc(r3)
    fmuls f0, f1, f0
    stfs f0, 0xe0(r27)
    lfs f1, 0xc(r3)
    lfs f0, 0x1c(r3)
    fmadds f0, f2, f1, f0
    stfs f0, 0xf0(r27)
    b L_0004F9F4
    L_0004F984:
    lfs f1, 0x0(r16)
    lfs f0, 0x4(r16)
    stfs f1, 0xbc(r27)
    lfs f1, 0x8(r16)
    stfs f0, 0xc0(r27)
    lfs f0, 0xc(r16)
    stfs f1, 0xc4(r27)
    lfs f1, 0x10(r16)
    stfs f0, 0xc8(r27)
    lfs f0, 0x14(r16)
    stfs f1, 0xcc(r27)
    lwz r3, 0x0(r15)
    stfs f0, 0xd0(r27)
    lwz r0, 0x4(r15)
    stw r3, 0xd4(r27)
    lwz r3, 0x8(r15)
    stw r0, 0xd8(r27)
    lwz r0, 0xc(r15)
    stw r3, 0xdc(r27)
    lwz r3, 0x10(r15)
    stw r0, 0xe0(r27)
    lwz r0, 0x14(r15)
    stw r3, 0xe4(r27)
    lwz r3, 0x18(r15)
    stw r0, 0xe8(r27)
    lwz r0, 0x1c(r15)
    stw r3, 0xec(r27)
    stw r0, 0xf0(r27)
    L_0004F9F4:
    addi r29, r31, 0xb0
    L_0004F9F8:
    lwz r4, 0x9c(r27)
    cmpwi r4, 0x0
    blt L_0004FA20
    lwz r3, 0x28(r27)
    lwz r0, 0x2c(r27)
    subf r0, r3, r0
    srawi r0, r0, 3
    addze r0, r0
    cmpw r4, r0
    blt L_0004FA28
    L_0004FA20:
    li r0, 0x0
    stw r0, 0x9c(r27)
    L_0004FA28:
    lwz r3, 0x10(r27)
    lwz r12, 0x0(r3)
    lwz r12, 0xc(r12)
    mtctr r12
    bctrl
    li r3, 0x0
    stw r3, 0xa8(r27)
    stw r3, 0xb0(r27)
    stw r3, 0xac(r27)
    stw r3, 0xb4(r27)
    lbz r0, 0x98(r27)
    cmplwi r0, 0x0
    beq L_0004FA68
    lwz r0, 0x9c(r27)
    stw r0, 0xa0(r27)
    b L_0004FA6C
    L_0004FA68:
    stw r3, 0xa0(r27)
    L_0004FA6C:
    lwz r0, 0xa0(r27)
    li r28, 0x0
    lwz r4, 0x28(r27)
    slwi r0, r0, 3
    lwz r3, 0x20(r27)
    add r5, r4, r0
    lwz r4, 0x0(r3)
    lwz r0, 0x4(r5)
    lwz r3, 0x0(r5)
    stw r0, 0x28(r1)
    add r0, r4, r3
    stw r0, 0xb8(r27)
    b L_0004FC00
    L_0004FAA0:
    lbz r0, 0x0(r30)
    extsb. r0, r0
    bne L_0004FBDC
    lwz r15, 0x94(r31)
    lwz r0, 0x8c(r31)
    stw r15, 0x44(r1)
    lwz r15, 0x98(r31)
    stw r0, 0x54(r29)
    lwz r0, 0x44(r1)
    stw r15, 0x2c(r1)
    lwz r15, 0x9c(r31)
    stw r0, 0x5c(r29)
    lwz r0, 0x2c(r1)
    stw r15, 0x30(r1)
    lwz r15, 0xa0(r31)
    stw r0, 0x60(r29)
    lwz r0, 0x30(r1)
    stw r15, 0x34(r1)
    lwz r15, 0xa4(r31)
    stw r0, 0x64(r29)
    lwz r0, 0x34(r1)
    stw r15, 0x38(r1)
    lwz r15, 0xa8(r31)
    stw r0, 0x68(r29)
    lwz r0, 0x38(r1)
    stw r15, 0x3c(r1)
    lwz r15, 0xac(r31)
    stw r0, 0x6c(r29)
    lwz r0, 0x3c(r1)
    lwz r16, 0x38(r31)
    lwz r17, 0x3c(r31)
    lwz r18, 0x40(r31)
    lwz r19, 0x44(r31)
    lwz r20, 0x48(r31)
    lwz r21, 0x4c(r31)
    lwz r22, 0x50(r31)
    lwz r23, 0x54(r31)
    lwz r24, 0x58(r31)
    lwz r25, 0x5c(r31)
    lwz r26, 0x60(r31)
    lwz r12, 0x64(r31)
    lwz r11, 0x68(r31)
    lwz r10, 0x6c(r31)
    lwz r9, 0x70(r31)
    lwz r8, 0x74(r31)
    lwz r7, 0x78(r31)
    lwz r6, 0x7c(r31)
    lwz r5, 0x80(r31)
    lwz r4, 0x84(r31)
    lwz r3, 0x88(r31)
    lwz r14, 0x90(r31)
    stw r0, 0x70(r29)
    mr r0, r15
    stw r0, 0x74(r29)
    li r0, 0x1
    stw r15, 0x40(r1)
    stw r16, 0xb0(r31)
    stw r17, 0xb4(r31)
    stw r18, 0xb8(r31)
    stw r19, 0xc(r29)
    stw r20, 0x10(r29)
    stw r21, 0x14(r29)
    stw r22, 0x18(r29)
    stw r23, 0x1c(r29)
    stw r24, 0x20(r29)
    stw r25, 0x24(r29)
    stw r26, 0x28(r29)
    stw r12, 0x2c(r29)
    stw r11, 0x30(r29)
    stw r10, 0x34(r29)
    stw r9, 0x38(r29)
    stw r8, 0x3c(r29)
    stw r7, 0x40(r29)
    stw r6, 0x44(r29)
    stw r5, 0x48(r29)
    stw r4, 0x4c(r29)
    stw r3, 0x50(r29)
    stw r14, 0x58(r29)
    stb r0, 0x0(r30)
    L_0004FBDC:
    lwz r4, 0xb8(r27)
    addi r12, r31, 0xb0
    mr r3, r27
    lwz r0, 0x0(r4)
    mulli r0, r0, 0xc
    add r12, r12, r0
    bl __ptmf_scall
    nop
    addi r28, r28, 0x1
    L_0004FC00:
    lwz r0, 0x28(r1)
    cmpw r28, r0
    blt L_0004FAA0
    lwz r3, 0x10(r27)
    lwz r12, 0x0(r3)
    lwz r12, 0x18(r12)
    mtctr r12
    bctrl
    lbz r0, 0x98(r27)
    cmplwi r0, 0x0
    bne L_0004FC60
    lwz r14, 0xfc(r27)
    cmpwi r14, -0x1
    beq L_0004FC58
    lwz r3, 0x10(r27)
    lwz r12, 0x0(r3)
    lwz r12, 0x28(r12)
    mtctr r12
    bctrl
    mr r4, r14
    mr r5, r27
    bl fn_8_261C
    L_0004FC58:
    li r0, 0x1
    stb r0, 0x98(r27)
    L_0004FC60:
    lwz r3, 0x10(r27)
    lwz r12, 0x0(r3)
    lwz r12, 0x30(r12)
    mtctr r12
    bctrl
    mr. r15, r3
    ble L_0004FD08
    lwz r3, 0xa4(r27)
    lwz r0, 0xa0(r27)
    cmpw r3, r0
    bne L_0004FC98
    lbz r0, 0x9a(r27)
    cmplwi r0, 0x0
    beq L_0004FCF0
    L_0004FC98:
    li r16, 0x0
    b L_0004FCE0
    L_0004FCA0:
    lwz r3, 0x10(r27)
    mr r4, r16
    lwz r12, 0x0(r3)
    lwz r12, 0x34(r12)
    mtctr r12
    bctrl
    mr r14, r3
    lwz r3, 0x10(r27)
    lwz r12, 0x0(r3)
    lwz r12, 0x28(r12)
    mtctr r12
    bctrl
    mr r4, r14
    mr r5, r27
    bl fn_8_261C
    addi r16, r16, 0x1
    L_0004FCE0:
    cmpw r16, r15
    blt L_0004FCA0
    lwz r0, 0xa0(r27)
    stw r0, 0xa4(r27)
    L_0004FCF0:
    lwz r3, 0x10(r27)
    lwz r12, 0x0(r3)
    lwz r12, 0x38(r12)
    mtctr r12
    bctrl
    b L_0004FD10
    L_0004FD08:
    li r0, -0x1
    stw r0, 0xa4(r27)
    L_0004FD10:
    lwz r3, 0xa0(r27)
    lwz r0, 0x9c(r27)
    cmpw r3, r0
    bne L_0004F9F8
    lfs f3, 0xc0(r27)
    lfs f2, 0x4c(r27)
    lfs f4, 0x48(r27)
    fmuls f0, f3, f2
    lfs f9, 0xbc(r27)
    lfs f12, 0x44(r27)
    fmuls f1, f3, f4
    lfs f11, 0xc8(r27)
    lfs f10, 0x40(r27)
    fmadds f8, f9, f12, f0
    lfs f0, 0x60(r27)
    fmadds f7, f9, f10, f1
    lfs f31, 0x54(r27)
    lfs f1, 0x58(r27)
    fmuls f2, f11, f2
    fmuls f0, f8, f0
    lfs f13, 0xc4(r27)
    lfs f6, 0xcc(r27)
    fmuls f4, f11, f4
    lfs f30, 0x50(r27)
    fmuls f5, f3, f31
    fmadds f0, f7, f1, f0
    lfs f3, 0xd0(r27)
    fmadds f5, f9, f30, f5
    fmuls f1, f11, f31
    stfs f0, 0xbc(r27)
    fmadds f9, f13, f12, f2
    fadds f5, f6, f5
    lfs f0, 0x64(r27)
    fmadds f2, f13, f30, f1
    lfs f1, 0x5c(r27)
    fmadds f4, f13, f10, f4
    fmuls f0, f8, f0
    fadds f2, f3, f2
    fmadds f0, f7, f1, f0
    stfs f0, 0xc0(r27)
    lfs f0, 0x6c(r27)
    lfs f1, 0x68(r27)
    fmuls f0, f8, f0
    fmadds f0, f7, f1, f0
    fadds f0, f5, f0
    stfs f0, 0xcc(r27)
    lfs f0, 0x60(r27)
    lfs f1, 0x58(r27)
    fmuls f0, f9, f0
    fmadds f0, f4, f1, f0
    stfs f0, 0xc4(r27)
    lfs f0, 0x64(r27)
    lfs f1, 0x5c(r27)
    fmuls f0, f9, f0
    fmadds f0, f4, f1, f0
    stfs f0, 0xc8(r27)
    lfs f0, 0x6c(r27)
    lfs f1, 0x68(r27)
    fmuls f0, f9, f0
    fmadds f0, f4, f1, f0
    fadds f0, f2, f0
    stfs f0, 0xd0(r27)
    lfs f0, 0xd4(r27)
    lfs f4, 0x70(r27)
    lfs f1, 0xd8(r27)
    fmuls f3, f0, f4
    lfs f6, 0x74(r27)
    lfs f0, 0xdc(r27)
    fmuls f2, f1, f6
    lfs f7, 0x78(r27)
    stfs f3, 0x8(r1)
    fmuls f1, f0, f7
    lfs f0, 0xe0(r27)
    lfs f8, 0x7c(r27)
    stfs f2, 0xc(r1)
    fmuls f0, f0, f8
    lfs f3, 0xe4(r27)
    lfs f2, 0x80(r27)
    stfs f1, 0x10(r1)
    fmadds f5, f3, f4, f2
    lfs f2, 0xe8(r27)
    lfs f1, 0x84(r27)
    stfs f0, 0x14(r1)
    fmadds f4, f2, f6, f1
    lfs f3, 0xec(r27)
    lfs f2, 0x88(r27)
    lfs f1, 0xf0(r27)
    lfs f0, 0x8c(r27)
    fmadds f2, f3, f7, f2
    lwz r3, 0x8(r1)
    fmadds f0, f1, f8, f0
    lwz r0, 0xc(r1)
    stw r3, 0xd4(r27)
    lwz r3, 0x10(r1)
    stw r0, 0xd8(r27)
    lwz r0, 0x14(r1)
    stw r3, 0xdc(r27)
    stfs f5, 0x18(r1)
    stfs f4, 0x1c(r1)
    stfs f2, 0x20(r1)
    stfs f0, 0x24(r1)
    stw r0, 0xe0(r27)
    lwz r3, 0x18(r1)
    lwz r0, 0x1c(r1)
    stw r3, 0xe4(r27)
    lwz r3, 0x20(r1)
    stw r0, 0xe8(r27)
    lwz r0, 0x24(r1)
    stw r3, 0xec(r27)
    stw r0, 0xf0(r27)
    lwz r14, 0xa8(r27)
    b L_0004FEE4
    L_0004FED0:
    mr r3, r14
    addi r4, r27, 0xbc
    addi r5, r27, 0xd4
    bl fn_8_4F650
    lwz r14, 0x18(r14)
    L_0004FEE4:
    cmplwi r14, 0x0
    bne L_0004FED0
    lwz r3, 0x110(r27)
    cmplwi r3, 0x0
    beq L_0004FF08
    lwz r12, 0x0(r3)
    lwz r12, 0xc(r12)
    mtctr r12
    bctrl
    L_0004FF08:
    lwz r14, 0x104(r27)
    cmpwi r14, -0x1
    beq L_0004FF34
    lwz r3, 0x10(r27)
    lwz r12, 0x0(r3)
    lwz r12, 0x28(r12)
    mtctr r12
    bctrl
    mr r4, r14
    mr r5, r27
    bl fn_8_261C
    L_0004FF34:
    lwz r3, 0xa0(r27)
    lwz r0, 0x9c(r27)
    cmpw r3, r0
    bne L_0004FF4C
    li r0, 0x0
    stb r0, 0x9a(r27)
    L_0004FF4C:
    psq_l f31, 0xa8(r1), 0, 0
    lfd f31, 0xa0(r1)
    psq_l f30, 0x98(r1), 0, 0
    lfd f30, 0x90(r1)
    lmw r14, 0x48(r1)
    lwz r0, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}
