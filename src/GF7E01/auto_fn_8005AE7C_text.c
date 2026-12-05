#include "types.h"

extern u8 lbl_802A2B60[];
extern u8 lbl_802A2E54[];
extern void fn_8001295C(void);
extern void fn_800131C4(void);
extern void fn_80060A38(void);
extern void fn_8015D1C4(void);
extern void fn_8015E874(void);
extern void fn_8015E8A8(void);
extern void fn_8015EB54(void);
extern void fn_8015EFD0(void);
extern void fn_8015F068(void);
extern void fn_8017FB70(void);

asm void fn_8005AE7C(void) {
    nofralloc
    stwu r1, -0x520(r1)
    mflr r0
    stw r0, 0x524(r1)
    stfd f31, 0x510(r1)
    psq_st f31, 0x518(r1), 0, 0
    stfd f30, 0x500(r1)
    psq_st f30, 0x508(r1), 0, 0
    stfd f29, 0x4f0(r1)
    psq_st f29, 0x4f8(r1), 0, 0
    stfd f28, 0x4e0(r1)
    psq_st f28, 0x4e8(r1), 0, 0
    stfd f27, 0x4d0(r1)
    psq_st f27, 0x4d8(r1), 0, 0
    stfd f26, 0x4c0(r1)
    psq_st f26, 0x4c8(r1), 0, 0
    stfd f25, 0x4b0(r1)
    psq_st f25, 0x4b8(r1), 0, 0
    stfd f24, 0x4a0(r1)
    psq_st f24, 0x4a8(r1), 0, 0
    stfd f23, 0x490(r1)
    psq_st f23, 0x498(r1), 0, 0
    stfd f22, 0x480(r1)
    psq_st f22, 0x488(r1), 0, 0
    stfd f21, 0x470(r1)
    psq_st f21, 0x478(r1), 0, 0
    stfd f20, 0x460(r1)
    psq_st f20, 0x468(r1), 0, 0
    stfd f19, 0x450(r1)
    psq_st f19, 0x458(r1), 0, 0
    stfd f18, 0x440(r1)
    psq_st f18, 0x448(r1), 0, 0
    stfd f17, 0x430(r1)
    psq_st f17, 0x438(r1), 0, 0
    stfd f16, 0x420(r1)
    psq_st f16, 0x428(r1), 0, 0
    stfd f15, 0x410(r1)
    psq_st f15, 0x418(r1), 0, 0
    stfd f14, 0x400(r1)
    psq_st f14, 0x408(r1), 0, 0
    stmw r23, 0x3dc(r1)
    lfs f0, 0(r0)
    mr r23, r3
    mr r24, r4
    mr r25, r5
    stfs f0, 0x64(r1)
    mr r26, r6
    mr r27, r7
    mr r28, r8
    mr r29, r9
    mr r30, r10
    bl fn_8015D1C4
    mr r4, r24
    addi r3, r1, 0x34
    bl fn_8015EB54
    lfs f1, 0x3c(r1)
    lfs f0, 0(r0)
    fcmpo cr0, f1, f0
    bge L_8005DE84
    lwz r0, 0(r0)
    lfs f0, 0(r0)
    slwi r0, r0, 2
    add r3, r25, r0
    lfs f1, 0x34(r3)
    fcmpo cr0, f1, f0
    bge L_8005AF88
    lfs f0, 0(r0)
    stfs f0, 0x34(r3)
    L_8005AF88:
    lis r3, lbl_802A2B60@ha
    addi r31, r3, lbl_802A2B60@l
    lhz r0, 0x148(r31)
    cntlzw r0, r0
    extrwi. r0, r0, 1, 26
    beq L_8005AFBC
    lwz r0, 0(r0)
    lfs f0, 0(r0)
    slwi r0, r0, 2
    add r3, r25, r0
    lfs f1, 0x34(r3)
    fsubs f0, f1, f0
    stfs f0, 0x34(r3)
    L_8005AFBC:
    lwz r0, 0(r0)
    lfs f0, 0(r0)
    slwi r0, r0, 2
    add r3, r25, r0
    lfs f1, 0x34(r3)
    fcmpo cr0, f1, f0
    bge L_8005AFDC
    stfs f0, 0x34(r3)
    L_8005AFDC:
    lis r3, lbl_802A2B60@ha
    lfs f0, 0(r0)
    addi r3, r3, lbl_802A2B60@l
    lwz r6, 0(r0)
    lfs f1, 0x198(r3)
    addi r3, r1, 0x40
    stfs f0, 0x2c(r1)
    addi r4, r1, 0x8
    li r5, 0x4
    stfs f1, 0x28(r1)
    stfs f0, 0x30(r1)
    lwz r0, 0x50(r6)
    sth r0, 0x8(r1)
    lwz r0, 0x54(r6)
    sth r0, 0xa(r1)
    lwz r0, 0x58(r6)
    sth r0, 0xc(r1)
    bl fn_8001295C
    addi r3, r1, 0x1c
    addi r4, r1, 0x28
    addi r5, r1, 0x40
    bl fn_800131C4
    addi r3, r1, 0x1c
    mr r4, r24
    mr r5, r3
    bl fn_8015E874
    addi r3, r1, 0x10
    addi r4, r1, 0x1c
    bl fn_8015EB54
    addi r3, r1, 0x10
    addi r4, r1, 0x34
    mr r5, r3
    bl fn_8015E8A8
    lfs f1, 0x10(r1)
    lis r3, lbl_802A2B60@ha
    lfs f0, 0x14(r1)
    addi r3, r3, lbl_802A2B60@l
    fmuls f2, f1, f1
    lfs f3, 0x1a0(r3)
    fmuls f1, f0, f0
    fmuls f0, f3, f3
    fadds f1, f2, f1
    fcmpo cr0, f1, f0
    stfs f1, 0x64(r1)
    bge L_8005DE84
    lfs f0, 0(r0)
    fcmpu cr0, f0, f1
    bne L_8005B0A4
    lfd f0, 0(r0)
    b L_8005B0AC
    L_8005B0A4:
    frsqrte f0, f1
    fmul f0, f1, f0
    L_8005B0AC:
    lis r3, lbl_802A2B60@ha
    frsp f0, f0
    addi r3, r3, lbl_802A2B60@l
    lfs f14, 0x19c(r3)
    fcmpo cr0, f14, f0
    ble L_8005B0C8
    b L_8005B0CC
    L_8005B0C8:
    fmr f14, f0
    L_8005B0CC:
    lfs f2, 0x34(r1)
    lwz r6, 0(r0)
    fadds f0, f2, f14
    lfs f3, 0x6c(r6)
    fcmpo cr0, f3, f0
    bge L_8005DE84
    lfs f4, 0x38(r1)
    lfs f5, 0x70(r6)
    fadds f0, f4, f14
    fcmpo cr0, f5, f0
    bge L_8005DE84
    lfs f1, 0x74(r6)
    fsubs f0, f2, f14
    fadds f1, f3, f1
    fcmpo cr0, f1, f0
    ble L_8005DE84
    lfs f1, 0x78(r6)
    fsubs f0, f4, f14
    fadds f1, f5, f1
    fcmpo cr0, f1, f0
    ble L_8005DE84
    lis r3, lbl_802A2B60@ha
    lwz r0, 0(r0)
    addi r3, r3, lbl_802A2B60@l
    lwz r4, 0x15c(r3)
    clrlwi r3, r4, 30
    cmplw r3, r0
    bne L_8005B1A0
    extrwi r0, r4, 2, 28
    cmplw r0, r23
    bne L_8005B1A0
    lfs f1, 0(r0)
    mr r4, r24
    mr r5, r25
    addi r3, r6, 0x40
    li r6, 0x0
    li r7, 0x40
    bl fn_80060A38
    cmpwi r3, 0x0
    beq L_8005B188
    lwz r0, 0(r0)
    li r3, 0x1
    lhz r4, 0x48(r25)
    slw r0, r3, r0
    andc r0, r4, r0
    sth r0, 0x48(r25)
    b L_8005B1A0
    L_8005B188:
    lwz r0, 0(r0)
    li r3, 0x1
    lhz r4, 0x48(r25)
    slw r0, r3, r0
    or r0, r4, r0
    sth r0, 0x48(r25)
    L_8005B1A0:
    lwz r5, 0(r0)
    li r0, 0x1
    lhz r3, 0x48(r25)
    slw r0, r0, r5
    and. r0, r3, r0
    bne L_8005B1C0
    cmplwi r23, 0x4
    ble L_8005DE84
    L_8005B1C0:
    slwi r0, r5, 2
    lis r3, lbl_802A2B60@ha
    add r4, r25, r0
    cmplwi r23, 0x4
    addi r3, r3, lbl_802A2B60@l
    lfs f1, 0x34(r4)
    lfs f0, 0x1a4(r3)
    fmadds f31, f1, f0, f14
    bge L_8005B7AC
    lis r3, lbl_802A2E54@ha
    addi r4, r3, lbl_802A2E54@l
    addi r6, r4, 0x14
    lbzx r3, r6, r23
    lbzx r0, r6, r5
    cmplw r3, r0
    bne L_8005B3C4
    lfs f5, 0(r0)
    lfs f3, 0(r0)
    fmuls f0, f5, f31
    lfs f4, 0x34(r1)
    lfs f2, 0(r0)
    fmuls f1, f3, f31
    fadds f4, f4, f0
    fadds f6, f2, f31
    stfs f4, 0x0(r27)
    fmuls f2, f5, f6
    lfs f4, 0x38(r1)
    fmuls f3, f3, f6
    fadds f4, f4, f0
    stfs f4, 0x4(r27)
    lfs f4, 0x34(r1)
    fadds f4, f4, f0
    stfs f4, 0x20(r27)
    lfs f4, 0x38(r1)
    fadds f4, f4, f1
    stfs f4, 0x24(r27)
    lfs f4, 0x34(r1)
    fadds f4, f4, f1
    stfs f4, 0x40(r27)
    lfs f4, 0x38(r1)
    fadds f4, f4, f1
    stfs f4, 0x44(r27)
    lfs f4, 0x34(r1)
    fadds f4, f4, f1
    stfs f4, 0x60(r27)
    lfs f4, 0x38(r1)
    fadds f4, f4, f0
    stfs f4, 0x64(r27)
    lfs f4, 0x0(r27)
    stfs f4, 0x80(r27)
    lfs f4, 0x4(r27)
    stfs f4, 0x84(r27)
    lfs f4, 0x34(r1)
    fadds f4, f4, f0
    stfs f4, 0xa0(r27)
    lfs f4, 0x38(r1)
    fadds f4, f4, f0
    stfs f4, 0xa4(r27)
    lfs f4, 0x34(r1)
    fadds f4, f4, f1
    stfs f4, 0xc0(r27)
    lfs f4, 0x38(r1)
    fadds f4, f4, f1
    stfs f4, 0xc4(r27)
    lfs f4, 0x34(r1)
    fadds f4, f4, f0
    stfs f4, 0xe0(r27)
    lfs f4, 0x38(r1)
    fadds f4, f4, f1
    stfs f4, 0xe4(r27)
    lfs f4, 0x34(r1)
    fadds f1, f4, f1
    stfs f1, 0x100(r27)
    lfs f1, 0x38(r1)
    fadds f0, f1, f0
    stfs f0, 0x104(r27)
    lfs f0, 0x34(r1)
    fadds f0, f0, f2
    stfs f0, 0x120(r27)
    lfs f0, 0x38(r1)
    fadds f0, f0, f2
    stfs f0, 0x124(r27)
    lfs f0, 0x34(r1)
    fadds f0, f0, f2
    stfs f0, 0x140(r27)
    lfs f0, 0x38(r1)
    fadds f0, f0, f3
    stfs f0, 0x144(r27)
    lfs f0, 0x34(r1)
    fadds f0, f0, f3
    stfs f0, 0x160(r27)
    lfs f0, 0x38(r1)
    fadds f0, f0, f3
    stfs f0, 0x164(r27)
    lfs f0, 0x34(r1)
    fadds f0, f0, f3
    stfs f0, 0x180(r27)
    lfs f0, 0x38(r1)
    fadds f0, f0, f2
    stfs f0, 0x184(r27)
    lfs f0, 0x120(r27)
    stfs f0, 0x1a0(r27)
    lfs f0, 0x124(r27)
    stfs f0, 0x1a4(r27)
    lfs f0, 0x34(r1)
    fadds f0, f0, f2
    stfs f0, 0x1c0(r27)
    lfs f0, 0x38(r1)
    fadds f0, f0, f2
    stfs f0, 0x1c4(r27)
    lfs f0, 0x34(r1)
    fadds f0, f0, f3
    stfs f0, 0x1e0(r27)
    lfs f0, 0x38(r1)
    fadds f0, f0, f3
    stfs f0, 0x1e4(r27)
    lfs f0, 0x34(r1)
    fadds f0, f0, f2
    stfs f0, 0x200(r27)
    lfs f0, 0x38(r1)
    fadds f0, f0, f3
    stfs f0, 0x204(r27)
    lfs f0, 0x34(r1)
    fadds f0, f0, f3
    stfs f0, 0x220(r27)
    lfs f0, 0x38(r1)
    fadds f0, f0, f2
    stfs f0, 0x224(r27)
    b L_8005D5A4
    L_8005B3C4:
    lbz r0, 0x5(r4)
    cmplwi r0, 0x7
    bne L_8005B690
    lbz r0, 0x8(r4)
    cmplw r0, r23
    bne L_8005B690
    lfs f0, 0x34(r1)
    lfs f7, 0(r0)
    stfs f0, 0x0(r27)
    lfs f6, 0(r0)
    fmuls f14, f7, f31
    lfs f9, 0(r0)
    lfs f0, 0x38(r1)
    fmuls f10, f6, f31
    lfs f5, 0(r0)
    fmadds f0, f9, f31, f0
    lfs f4, 0(r0)
    lfs f3, 0(r0)
    fmuls f13, f5, f31
    lfs f1, 0(r0)
    fmuls f11, f4, f31
    stfs f0, 0x4(r27)
    fmuls f12, f3, f31
    lfs f8, 0(r0)
    fmuls f16, f1, f31
    lfs f2, 0x34(r1)
    lfs f0, 0(r0)
    fmadds f18, f8, f31, f2
    lfs f17, 0(r0)
    lfs f2, 0(r0)
    fmuls f15, f0, f31
    fadds f17, f17, f31
    stfs f18, 0x20(r27)
    lfs f18, 0x38(r1)
    fadds f18, f18, f14
    stfs f18, 0x24(r27)
    lfs f18, 0x34(r1)
    fadds f18, f18, f10
    stfs f18, 0x40(r27)
    lfs f18, 0x38(r1)
    fadds f18, f18, f13
    stfs f18, 0x44(r27)
    lfs f18, 0x34(r1)
    fadds f18, f18, f10
    stfs f18, 0x60(r27)
    lfs f18, 0x38(r1)
    fadds f18, f18, f11
    stfs f18, 0x64(r27)
    lfs f18, 0x34(r1)
    fadds f18, f18, f12
    stfs f18, 0x80(r27)
    lfs f18, 0x38(r1)
    fadds f11, f18, f11
    stfs f11, 0x84(r27)
    lfs f11, 0x34(r1)
    fadds f11, f11, f12
    stfs f11, 0xa0(r27)
    lfs f11, 0x38(r1)
    fadds f11, f11, f13
    stfs f11, 0xa4(r27)
    lfs f11, 0x34(r1)
    fmadds f11, f2, f31, f11
    stfs f11, 0xc0(r27)
    lfs f11, 0x38(r1)
    fadds f11, f11, f14
    stfs f11, 0xc4(r27)
    lfs f11, 0x0(r27)
    stfs f11, 0xe0(r27)
    lfs f11, 0x4(r27)
    stfs f11, 0xe4(r27)
    lfs f11, 0x34(r1)
    fadds f11, f11, f10
    stfs f11, 0x100(r27)
    lfs f11, 0x38(r1)
    fadds f11, f11, f16
    stfs f11, 0x104(r27)
    lfs f11, 0x34(r1)
    fadds f10, f11, f10
    stfs f10, 0x120(r27)
    lfs f10, 0x38(r1)
    fadds f10, f10, f15
    stfs f10, 0x124(r27)
    lfs f10, 0x34(r1)
    fadds f10, f10, f12
    stfs f10, 0x140(r27)
    lfs f10, 0x38(r1)
    fadds f10, f10, f15
    stfs f10, 0x144(r27)
    lfs f10, 0x34(r1)
    fadds f10, f10, f12
    stfs f10, 0x160(r27)
    lfs f10, 0x38(r1)
    fadds f10, f10, f16
    stfs f10, 0x164(r27)
    lfs f10, 0x100(r27)
    stfs f10, 0x180(r27)
    lfs f10, 0x104(r27)
    stfs f10, 0x184(r27)
    lfs f10, 0x34(r1)
    stfs f10, 0x1a0(r27)
    lfs f10, 0x38(r1)
    fmadds f9, f9, f17, f10
    stfs f9, 0x1a4(r27)
    lfs f9, 0x34(r1)
    fmadds f8, f8, f17, f9
    stfs f8, 0x1c0(r27)
    fmuls f7, f7, f17
    lfs f8, 0x38(r1)
    fmuls f6, f6, f17
    fmuls f9, f5, f17
    fadds f5, f8, f7
    fmuls f8, f4, f17
    fmuls f3, f3, f17
    stfs f5, 0x1c4(r27)
    fmuls f1, f1, f17
    fmuls f0, f0, f17
    lfs f4, 0x34(r1)
    fadds f4, f4, f6
    stfs f4, 0x1e0(r27)
    lfs f4, 0x38(r1)
    fadds f4, f4, f9
    stfs f4, 0x1e4(r27)
    lfs f4, 0x34(r1)
    fadds f4, f4, f6
    stfs f4, 0x200(r27)
    lfs f4, 0x38(r1)
    fadds f4, f4, f8
    stfs f4, 0x204(r27)
    lfs f4, 0x34(r1)
    fadds f4, f4, f3
    stfs f4, 0x220(r27)
    lfs f4, 0x38(r1)
    fadds f4, f4, f8
    stfs f4, 0x224(r27)
    lfs f4, 0x34(r1)
    fadds f4, f4, f3
    stfs f4, 0x240(r27)
    lfs f4, 0x38(r1)
    fadds f4, f4, f9
    stfs f4, 0x244(r27)
    lfs f4, 0x34(r1)
    fmadds f2, f2, f17, f4
    stfs f2, 0x260(r27)
    lfs f2, 0x38(r1)
    fadds f2, f2, f7
    stfs f2, 0x264(r27)
    lfs f2, 0x1a0(r27)
    stfs f2, 0x280(r27)
    lfs f2, 0x1a4(r27)
    stfs f2, 0x284(r27)
    lfs f2, 0x34(r1)
    fadds f2, f2, f6
    stfs f2, 0x2a0(r27)
    lfs f2, 0x38(r1)
    fadds f2, f2, f1
    stfs f2, 0x2a4(r27)
    lfs f2, 0x34(r1)
    fadds f2, f2, f6
    stfs f2, 0x2c0(r27)
    lfs f2, 0x38(r1)
    fadds f2, f2, f0
    stfs f2, 0x2c4(r27)
    lfs f2, 0x34(r1)
    fadds f2, f2, f3
    stfs f2, 0x2e0(r27)
    lfs f2, 0x38(r1)
    fadds f0, f2, f0
    stfs f0, 0x2e4(r27)
    lfs f0, 0x34(r1)
    fadds f0, f0, f3
    stfs f0, 0x300(r27)
    lfs f0, 0x38(r1)
    fadds f0, f0, f1
    stfs f0, 0x304(r27)
    lfs f0, 0x2a0(r27)
    stfs f0, 0x320(r27)
    lfs f0, 0x2a4(r27)
    stfs f0, 0x324(r27)
    b L_8005D5A4
    L_8005B690:
    li r3, 0x0
    bl fn_8015F068
    fmuls f14, f31, f1
    li r3, 0x0
    bl fn_8015EFD0
    lfs f0, 0x34(r1)
    fmuls f1, f31, f1
    li r3, 0x0
    fadds f0, f0, f14
    stfs f0, 0x0(r27)
    lfs f0, 0x38(r1)
    fadds f0, f0, f1
    stfs f0, 0x4(r27)
    lfs f0, 0x34(r1)
    fadds f0, f0, f1
    stfs f0, 0x20(r27)
    lfs f0, 0x38(r1)
    fsubs f0, f0, f14
    stfs f0, 0x24(r27)
    lfs f0, 0x34(r1)
    fsubs f0, f0, f14
    stfs f0, 0x40(r27)
    lfs f0, 0x38(r1)
    fsubs f0, f0, f1
    stfs f0, 0x44(r27)
    lfs f0, 0x34(r1)
    fsubs f0, f0, f1
    stfs f0, 0x60(r27)
    lfs f0, 0x38(r1)
    fadds f0, f0, f14
    stfs f0, 0x64(r27)
    lfs f0, 0x0(r27)
    stfs f0, 0x80(r27)
    lfs f0, 0x4(r27)
    stfs f0, 0x84(r27)
    bl fn_8015F068
    lfs f0, 0(r0)
    li r3, 0x0
    fadds f14, f0, f31
    fmuls f15, f14, f1
    bl fn_8015EFD0
    lfs f0, 0x34(r1)
    fmuls f1, f14, f1
    fadds f0, f0, f15
    stfs f0, 0xa0(r27)
    lfs f0, 0x38(r1)
    fadds f0, f0, f1
    stfs f0, 0xa4(r27)
    lfs f0, 0x34(r1)
    fadds f0, f0, f1
    stfs f0, 0xc0(r27)
    lfs f0, 0x38(r1)
    fsubs f0, f0, f15
    stfs f0, 0xc4(r27)
    lfs f0, 0x34(r1)
    fsubs f0, f0, f15
    stfs f0, 0xe0(r27)
    lfs f0, 0x38(r1)
    fsubs f0, f0, f1
    stfs f0, 0xe4(r27)
    lfs f0, 0x34(r1)
    fsubs f0, f0, f1
    stfs f0, 0x100(r27)
    lfs f0, 0x38(r1)
    fadds f0, f0, f15
    stfs f0, 0x104(r27)
    lfs f0, 0xa0(r27)
    stfs f0, 0x120(r27)
    lfs f0, 0xa4(r27)
    stfs f0, 0x124(r27)
    b L_8005D5A4
    L_8005B7AC:
    cmplwi r23, 0x6
    bne L_8005BA70
    cmplwi r30, 0xa
    bne L_8005BA70
    lfs f0, 0x34(r1)
    lfs f7, 0(r0)
    stfs f0, 0x0(r27)
    lfs f6, 0(r0)
    fmuls f14, f7, f31
    lfs f9, 0(r0)
    lfs f0, 0x38(r1)
    fmuls f10, f6, f31
    lfs f5, 0(r0)
    fmadds f0, f9, f31, f0
    lfs f4, 0(r0)
    lfs f3, 0(r0)
    fmuls f13, f5, f31
    lfs f1, 0(r0)
    fmuls f11, f4, f31
    stfs f0, 0x4(r27)
    fmuls f12, f3, f31
    lfs f8, 0(r0)
    fmuls f16, f1, f31
    lfs f2, 0x34(r1)
    lfs f0, 0(r0)
    fmadds f18, f8, f31, f2
    lfs f17, 0(r0)
    lfs f2, 0(r0)
    fmuls f15, f0, f31
    fadds f17, f17, f31
    stfs f18, 0x20(r27)
    lfs f18, 0x38(r1)
    fadds f18, f18, f14
    stfs f18, 0x24(r27)
    lfs f18, 0x34(r1)
    fadds f18, f18, f10
    stfs f18, 0x40(r27)
    lfs f18, 0x38(r1)
    fadds f18, f18, f13
    stfs f18, 0x44(r27)
    lfs f18, 0x34(r1)
    fadds f18, f18, f10
    stfs f18, 0x60(r27)
    lfs f18, 0x38(r1)
    fadds f18, f18, f11
    stfs f18, 0x64(r27)
    lfs f18, 0x34(r1)
    fadds f18, f18, f12
    stfs f18, 0x80(r27)
    lfs f18, 0x38(r1)
    fadds f11, f18, f11
    stfs f11, 0x84(r27)
    lfs f11, 0x34(r1)
    fadds f11, f11, f12
    stfs f11, 0xa0(r27)
    lfs f11, 0x38(r1)
    fadds f11, f11, f13
    stfs f11, 0xa4(r27)
    lfs f11, 0x34(r1)
    fmadds f11, f2, f31, f11
    stfs f11, 0xc0(r27)
    lfs f11, 0x38(r1)
    fadds f11, f11, f14
    stfs f11, 0xc4(r27)
    lfs f11, 0x0(r27)
    stfs f11, 0xe0(r27)
    lfs f11, 0x4(r27)
    stfs f11, 0xe4(r27)
    lfs f11, 0x34(r1)
    fadds f11, f11, f10
    stfs f11, 0x100(r27)
    lfs f11, 0x38(r1)
    fadds f11, f11, f16
    stfs f11, 0x104(r27)
    lfs f11, 0x34(r1)
    fadds f10, f11, f10
    stfs f10, 0x120(r27)
    lfs f10, 0x38(r1)
    fadds f10, f10, f15
    stfs f10, 0x124(r27)
    lfs f10, 0x34(r1)
    fadds f10, f10, f12
    stfs f10, 0x140(r27)
    lfs f10, 0x38(r1)
    fadds f10, f10, f15
    stfs f10, 0x144(r27)
    lfs f10, 0x34(r1)
    fadds f10, f10, f12
    stfs f10, 0x160(r27)
    lfs f10, 0x38(r1)
    fadds f10, f10, f16
    stfs f10, 0x164(r27)
    lfs f10, 0x100(r27)
    stfs f10, 0x180(r27)
    lfs f10, 0x104(r27)
    stfs f10, 0x184(r27)
    lfs f10, 0x34(r1)
    stfs f10, 0x1a0(r27)
    lfs f10, 0x38(r1)
    fmadds f9, f9, f17, f10
    stfs f9, 0x1a4(r27)
    lfs f9, 0x34(r1)
    fmadds f8, f8, f17, f9
    stfs f8, 0x1c0(r27)
    fmuls f7, f7, f17
    lfs f8, 0x38(r1)
    fmuls f6, f6, f17
    fmuls f9, f5, f17
    fadds f5, f8, f7
    fmuls f8, f4, f17
    fmuls f3, f3, f17
    stfs f5, 0x1c4(r27)
    fmuls f1, f1, f17
    fmuls f0, f0, f17
    lfs f4, 0x34(r1)
    fadds f4, f4, f6
    stfs f4, 0x1e0(r27)
    lfs f4, 0x38(r1)
    fadds f4, f4, f9
    stfs f4, 0x1e4(r27)
    lfs f4, 0x34(r1)
    fadds f4, f4, f6
    stfs f4, 0x200(r27)
    lfs f4, 0x38(r1)
    fadds f4, f4, f8
    stfs f4, 0x204(r27)
    lfs f4, 0x34(r1)
    fadds f4, f4, f3
    stfs f4, 0x220(r27)
    lfs f4, 0x38(r1)
    fadds f4, f4, f8
    stfs f4, 0x224(r27)
    lfs f4, 0x34(r1)
    fadds f4, f4, f3
    stfs f4, 0x240(r27)
    lfs f4, 0x38(r1)
    fadds f4, f4, f9
    stfs f4, 0x244(r27)
    lfs f4, 0x34(r1)
    fmadds f2, f2, f17, f4
    stfs f2, 0x260(r27)
    lfs f2, 0x38(r1)
    fadds f2, f2, f7
    stfs f2, 0x264(r27)
    lfs f2, 0x1a0(r27)
    stfs f2, 0x280(r27)
    lfs f2, 0x1a4(r27)
    stfs f2, 0x284(r27)
    lfs f2, 0x34(r1)
    fadds f2, f2, f6
    stfs f2, 0x2a0(r27)
    lfs f2, 0x38(r1)
    fadds f2, f2, f1
    stfs f2, 0x2a4(r27)
    lfs f2, 0x34(r1)
    fadds f2, f2, f6
    stfs f2, 0x2c0(r27)
    lfs f2, 0x38(r1)
    fadds f2, f2, f0
    stfs f2, 0x2c4(r27)
    lfs f2, 0x34(r1)
    fadds f2, f2, f3
    stfs f2, 0x2e0(r27)
    lfs f2, 0x38(r1)
    fadds f0, f2, f0
    stfs f0, 0x2e4(r27)
    lfs f0, 0x34(r1)
    fadds f0, f0, f3
    stfs f0, 0x300(r27)
    lfs f0, 0x38(r1)
    fadds f0, f0, f1
    stfs f0, 0x304(r27)
    lfs f0, 0x2a0(r27)
    stfs f0, 0x320(r27)
    lfs f0, 0x2a4(r27)
    stfs f0, 0x324(r27)
    b L_8005D5A4
    L_8005BA70:
    lbz r0, 0x4(r26)
    cmplwi r0, 0x6
    bne L_8005CA7C
    cmplwi r30, 0x2
    beq L_8005C1F4
    lfs f0, 0x34(r1)
    lfs f16, 0(r0)
    stfs f0, 0x0(r28)
    lfs f18, 0(r0)
    fmuls f2, f16, f31
    lfs f20, 0(r0)
    lfs f1, 0x38(r1)
    fmuls f0, f18, f31
    lfs f13, 0(r0)
    fmadds f1, f20, f31, f1
    lfs f11, 0(r0)
    lfs f9, 0(r0)
    fmuls f29, f13, f31
    lfs f7, 0(r0)
    fmuls f28, f11, f31
    stfs f1, 0x4(r28)
    fmuls f27, f9, f31
    lfs f19, 0(r0)
    fmuls f26, f7, f31
    lfs f1, 0x34(r1)
    lfs f5, 0(r0)
    fmadds f4, f19, f31, f1
    lfs f1, 0(r0)
    lfs f3, 0(r0)
    fmuls f25, f5, f31
    stfd f1, 0x68(r1)
    lfs f1, 0(r0)
    stfs f4, 0x20(r28)
    fmuls f24, f3, f31
    lfs f17, 0(r0)
    stfd f1, 0x78(r1)
    lfd f1, 0x68(r1)
    lfs f15, 0(r0)
    fmuls f23, f1, f31
    lfd f1, 0x78(r1)
    lfs f14, 0(r0)
    fmuls f21, f1, f31
    lfs f1, 0x38(r1)
    lfs f12, 0(r0)
    fadds f1, f1, f0
    lfs f10, 0(r0)
    lfs f8, 0(r0)
    lfs f6, 0(r0)
    stfs f1, 0x24(r28)
    lfs f4, 0(r0)
    lfs f1, 0x34(r1)
    fmadds f22, f17, f31, f1
    lfs f1, 0(r0)
    stfd f1, 0x3b0(r1)
    lfs f1, 0(r0)
    stfs f22, 0x40(r28)
    stfd f1, 0x70(r1)
    lfs f1, 0x38(r1)
    fadds f1, f1, f2
    stfs f1, 0x44(r28)
    lfs f1, 0x34(r1)
    fmadds f1, f15, f31, f1
    stfs f1, 0x60(r28)
    lfs f1, 0x38(r1)
    fadds f1, f1, f2
    stfs f1, 0x64(r28)
    lfs f1, 0x34(r1)
    fmadds f1, f14, f31, f1
    stfs f1, 0x80(r28)
    lfs f1, 0x38(r1)
    fadds f1, f1, f29
    stfs f1, 0x84(r28)
    lfs f1, 0x34(r1)
    fmadds f1, f12, f31, f1
    stfs f1, 0xa0(r28)
    lfs f1, 0x38(r1)
    fadds f1, f1, f28
    stfs f1, 0xa4(r28)
    lfs f1, 0x34(r1)
    fmadds f1, f10, f31, f1
    stfs f1, 0xc0(r28)
    lfs f1, 0x38(r1)
    fadds f1, f1, f27
    stfs f1, 0xc4(r28)
    lfs f1, 0x34(r1)
    fmadds f1, f8, f31, f1
    stfs f1, 0xe0(r28)
    lfs f1, 0x38(r1)
    fadds f1, f1, f26
    stfs f1, 0xe4(r28)
    lfs f1, 0x34(r1)
    fmadds f1, f6, f31, f1
    stfs f1, 0x100(r28)
    lfs f1, 0x38(r1)
    fadds f1, f1, f25
    stfs f1, 0x104(r28)
    lfs f1, 0x34(r1)
    fmadds f1, f4, f31, f1
    stfs f1, 0x120(r28)
    lfs f1, 0x38(r1)
    fadds f1, f1, f24
    stfs f1, 0x124(r28)
    lfd f1, 0x3b0(r1)
    lfs f22, 0x34(r1)
    fmadds f1, f1, f31, f22
    stfs f1, 0x140(r28)
    lfs f1, 0x38(r1)
    fadds f1, f1, f23
    stfs f1, 0x144(r28)
    lfd f1, 0x70(r1)
    lfs f22, 0x34(r1)
    fmadds f1, f1, f31, f22
    stfs f1, 0x160(r28)
    lfs f1, 0x38(r1)
    fadds f1, f1, f21
    stfs f1, 0x164(r28)
    lfs f1, 0(r0)
    lfs f30, 0(r0)
    stfd f1, 0x80(r1)
    lfs f1, 0(r0)
    lfs f22, 0x34(r1)
    stfd f1, 0xa8(r1)
    lfd f1, 0x80(r1)
    stfd f30, 0xc0(r1)
    fmadds f1, f1, f31, f22
    lfs f30, 0(r0)
    lfs f22, 0(r0)
    stfd f30, 0xd8(r1)
    stfs f1, 0x180(r28)
    lfs f1, 0(r0)
    lfs f30, 0x38(r1)
    stfd f1, 0x100(r1)
    lfs f1, 0(r0)
    stfd f22, 0x88(r1)
    lfd f22, 0xa8(r1)
    stfd f1, 0x128(r1)
    fadds f1, f30, f21
    lfs f30, 0(r0)
    fmuls f22, f22, f31
    stfs f1, 0x184(r28)
    lfs f1, 0(r0)
    stfd f30, 0x148(r1)
    lfs f30, 0(r0)
    stfd f1, 0x3b8(r1)
    lfs f1, 0x34(r1)
    stfd f30, 0x150(r1)
    lfs f30, 0(r0)
    stfd f1, 0x90(r1)
    lfs f1, 0(r0)
    stfd f30, 0x158(r1)
    lfd f30, 0x88(r1)
    stfd f1, 0x160(r1)
    lfd f1, 0x90(r1)
    fmadds f1, f30, f31, f1
    lfd f30, 0xc0(r1)
    stfd f1, 0x98(r1)
    lfs f1, 0(r0)
    stfd f1, 0x168(r1)
    lfs f1, 0(r0)
    stfd f1, 0x170(r1)
    lfd f1, 0x98(r1)
    stfs f1, 0x1a0(r28)
    lfs f1, 0x38(r1)
    stfd f1, 0xa0(r1)
    fadds f1, f1, f22
    stfs f1, 0x1a4(r28)
    stfd f1, 0xb0(r1)
    lfs f1, 0x34(r1)
    stfs f1, 0x1c0(r28)
    stfd f1, 0xb8(r1)
    lfs f1, 0x38(r1)
    stfd f1, 0xc8(r1)
    fmadds f1, f30, f31, f1
    lfd f30, 0xd8(r1)
    stfs f1, 0x1c4(r28)
    stfd f1, 0xd0(r1)
    lfs f1, 0x34(r1)
    stfd f1, 0xe0(r1)
    fmadds f1, f30, f31, f1
    lfd f30, 0x100(r1)
    stfs f1, 0x1e0(r28)
    stfd f1, 0xe8(r1)
    lfs f1, 0x38(r1)
    stfd f1, 0xf0(r1)
    fadds f1, f1, f22
    stfs f1, 0x1e4(r28)
    stfd f1, 0xf8(r1)
    lfs f1, 0x34(r1)
    stfd f1, 0x108(r1)
    fmadds f1, f30, f31, f1
    lfd f30, 0x128(r1)
    stfs f1, 0x200(r28)
    stfd f1, 0x110(r1)
    lfs f1, 0x38(r1)
    stfd f1, 0x118(r1)
    fadds f1, f1, f21
    stfs f1, 0x204(r28)
    stfd f1, 0x120(r1)
    lfs f1, 0x34(r1)
    stfd f1, 0x130(r1)
    fmadds f1, f30, f31, f1
    stfs f1, 0x220(r28)
    stfd f1, 0x138(r1)
    lfs f1, 0x38(r1)
    stfd f1, 0x140(r1)
    fadds f1, f1, f21
    stfs f1, 0x224(r28)
    lfs f1, 0x34(r1)
    fadds f1, f1, f22
    stfs f1, 0x240(r28)
    lfs f1, 0x38(r1)
    fadds f1, f1, f23
    stfs f1, 0x244(r28)
    lfd f1, 0x148(r1)
    lfs f21, 0x34(r1)
    fmadds f1, f1, f31, f21
    stfs f1, 0x260(r28)
    lfs f1, 0x38(r1)
    fadds f1, f1, f24
    stfs f1, 0x264(r28)
    lfd f1, 0x150(r1)
    lfs f21, 0x34(r1)
    fmadds f1, f1, f31, f21
    stfs f1, 0x280(r28)
    lfs f1, 0x38(r1)
    fadds f1, f1, f25
    stfs f1, 0x284(r28)
    lfs f1, 0x34(r1)
    fadds f1, f1, f26
    stfs f1, 0x2a0(r28)
    lfs f1, 0x38(r1)
    fadds f1, f1, f26
    stfs f1, 0x2a4(r28)
    lfd f1, 0x158(r1)
    lfs f21, 0x34(r1)
    fmadds f1, f1, f31, f21
    stfs f1, 0x2c0(r28)
    lfs f1, 0x38(r1)
    fadds f1, f1, f27
    stfs f1, 0x2c4(r28)
    lfd f1, 0x3b8(r1)
    lfs f21, 0x34(r1)
    fmadds f1, f1, f31, f21
    stfs f1, 0x2e0(r28)
    lfs f1, 0x38(r1)
    fadds f1, f1, f28
    stfs f1, 0x2e4(r28)
    lfd f1, 0x160(r1)
    lfs f21, 0x34(r1)
    fmadds f1, f1, f31, f21
    stfs f1, 0x300(r28)
    lfs f1, 0x38(r1)
    fadds f1, f1, f29
    stfs f1, 0x304(r28)
    lfd f1, 0x168(r1)
    lfs f21, 0x34(r1)
    fmadds f1, f1, f31, f21
    stfs f1, 0x320(r28)
    lfs f1, 0x38(r1)
    fadds f1, f1, f2
    stfs f1, 0x324(r28)
    lfd f1, 0x170(r1)
    lfs f21, 0x34(r1)
    fmadds f1, f1, f31, f21
    stfs f1, 0x340(r28)
    lfs f21, 0x38(r1)
    lfs f1, 0(r0)
    fadds f21, f21, f2
    lfs f2, 0(r0)
    fadds f1, f1, f31
    stfs f21, 0x344(r28)
    fmuls f21, f18, f1
    lfs f22, 0x34(r1)
    fmuls f16, f16, f1
    fmuls f18, f13, f1
    fmadds f22, f2, f31, f22
    fmuls f13, f11, f1
    fmuls f11, f9, f1
    stfs f22, 0x360(r28)
    fmuls f9, f7, f1
    fmuls f7, f5, f1
    lfs f22, 0x38(r1)
    fmuls f5, f3, f1
    fadds f0, f22, f0
    stfs f0, 0x364(r28)
    lfs f0, 0x0(r28)
    stfs f0, 0x380(r28)
    lfs f0, 0x4(r28)
    stfs f0, 0x384(r28)
    lfs f0, 0x34(r1)
    stfs f0, 0x3a0(r28)
    lfs f0, 0x38(r1)
    fmadds f0, f20, f1, f0
    stfs f0, 0x3a4(r28)
    lfs f0, 0x34(r1)
    fmadds f0, f19, f1, f0
    stfs f0, 0x3c0(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f21
    stfs f0, 0x3c4(r28)
    lfs f0, 0x34(r1)
    fmadds f0, f17, f1, f0
    stfs f0, 0x3e0(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f16
    stfs f0, 0x3e4(r28)
    lfs f0, 0x34(r1)
    fmadds f0, f15, f1, f0
    stfs f0, 0x400(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f16
    stfs f0, 0x404(r28)
    lfs f0, 0x34(r1)
    fmadds f0, f14, f1, f0
    stfs f0, 0x420(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f18
    stfs f0, 0x424(r28)
    lfs f0, 0x34(r1)
    fmadds f0, f12, f1, f0
    stfs f0, 0x440(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f13
    stfs f0, 0x444(r28)
    lfs f0, 0x34(r1)
    fmadds f0, f10, f1, f0
    stfs f0, 0x460(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f11
    stfs f0, 0x464(r28)
    lfs f0, 0x34(r1)
    fmadds f0, f8, f1, f0
    stfs f0, 0x480(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f9
    stfs f0, 0x484(r28)
    lfs f0, 0x34(r1)
    fmadds f0, f6, f1, f0
    stfs f0, 0x4a0(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f7
    stfs f0, 0x4a4(r28)
    lfs f0, 0x34(r1)
    fmadds f0, f4, f1, f0
    stfs f0, 0x4c0(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f5
    stfs f0, 0x4c4(r28)
    lfs f6, 0x34(r1)
    lfd f3, 0x3b0(r1)
    lfd f0, 0x68(r1)
    fmadds f6, f3, f1, f6
    lfd f3, 0xa8(r1)
    fmuls f4, f0, f1
    lfd f0, 0x78(r1)
    fmuls f3, f3, f1
    stfs f6, 0x4e0(r28)
    fmuls f0, f0, f1
    lfs f6, 0x38(r1)
    fadds f6, f6, f4
    stfs f6, 0x4e4(r28)
    lfd f6, 0x70(r1)
    lfs f8, 0x34(r1)
    fmadds f6, f6, f1, f8
    stfs f6, 0x500(r28)
    lfs f6, 0x38(r1)
    fadds f6, f6, f0
    stfs f6, 0x504(r28)
    lfd f6, 0x80(r1)
    lfs f8, 0x34(r1)
    fmadds f6, f6, f1, f8
    stfs f6, 0x520(r28)
    lfs f6, 0x38(r1)
    fadds f6, f6, f0
    stfs f6, 0x524(r28)
    lfd f6, 0x88(r1)
    lfs f8, 0x34(r1)
    fmadds f6, f6, f1, f8
    stfs f6, 0x540(r28)
    lfs f6, 0x38(r1)
    fadds f6, f6, f3
    stfs f6, 0x544(r28)
    lfs f6, 0x34(r1)
    stfs f6, 0x560(r28)
    lfd f6, 0xc0(r1)
    lfs f8, 0x38(r1)
    fmadds f6, f6, f1, f8
    stfs f6, 0x564(r28)
    lfd f6, 0xd8(r1)
    lfs f8, 0x34(r1)
    fmadds f6, f6, f1, f8
    stfs f6, 0x580(r28)
    lfs f6, 0x38(r1)
    fadds f6, f6, f3
    stfs f6, 0x584(r28)
    lfd f6, 0x100(r1)
    lfs f8, 0x34(r1)
    fmadds f6, f6, f1, f8
    stfs f6, 0x5a0(r28)
    lfs f6, 0x38(r1)
    fadds f6, f6, f0
    stfs f6, 0x5a4(r28)
    fmr f6, f30
    lfs f8, 0x34(r1)
    fmadds f6, f6, f1, f8
    stfs f6, 0x5c0(r28)
    lfs f6, 0x38(r1)
    fadds f0, f6, f0
    stfs f0, 0x5c4(r28)
    lfs f0, 0x34(r1)
    fadds f0, f0, f3
    stfs f0, 0x5e0(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f4
    stfs f0, 0x5e4(r28)
    lfd f0, 0x148(r1)
    lfs f3, 0x34(r1)
    fmadds f0, f0, f1, f3
    stfs f0, 0x600(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f5
    stfs f0, 0x604(r28)
    lfd f0, 0x150(r1)
    lfs f3, 0x34(r1)
    fmadds f0, f0, f1, f3
    stfs f0, 0x620(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f7
    stfs f0, 0x624(r28)
    lfs f0, 0x34(r1)
    fadds f0, f0, f9
    stfs f0, 0x640(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f9
    stfs f0, 0x644(r28)
    lfd f0, 0x158(r1)
    lfs f3, 0x34(r1)
    fmadds f0, f0, f1, f3
    stfs f0, 0x660(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f11
    stfs f0, 0x664(r28)
    lfd f0, 0x3b8(r1)
    lfs f3, 0x34(r1)
    fmadds f0, f0, f1, f3
    stfs f0, 0x680(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f13
    stfs f0, 0x684(r28)
    lfs f3, 0x34(r1)
    lfd f0, 0x160(r1)
    fmadds f0, f0, f1, f3
    stfs f0, 0x6a0(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f18
    stfs f0, 0x6a4(r28)
    lfd f0, 0x168(r1)
    lfs f3, 0x34(r1)
    fmadds f0, f0, f1, f3
    stfs f0, 0x6c0(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f16
    stfs f0, 0x6c4(r28)
    lfd f0, 0x170(r1)
    lfs f3, 0x34(r1)
    fmadds f0, f0, f1, f3
    stfs f0, 0x6e0(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f16
    stfs f0, 0x6e4(r28)
    lfs f0, 0x34(r1)
    fmadds f0, f2, f1, f0
    stfs f0, 0x700(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f21
    stfs f0, 0x704(r28)
    lfs f0, 0x3a0(r28)
    stfs f0, 0x720(r28)
    lfs f0, 0x3a4(r28)
    stfs f0, 0x724(r28)
    b L_8005D5A4
    L_8005C1F4:
    lfs f0, 0x34(r1)
    lfs f21, 0(r0)
    stfs f0, 0x0(r28)
    lfs f7, 0(r0)
    fmuls f5, f21, f31
    lfs f19, 0(r0)
    lfs f0, 0x38(r1)
    fmuls f4, f7, f31
    lfs f24, 0(r0)
    fmadds f0, f19, f31, f0
    lfs f26, 0(r0)
    lfs f28, 0(r0)
    fmuls f3, f24, f31
    lfs f13, 0(r0)
    fmuls f2, f26, f31
    stfs f0, 0x4(r28)
    fmuls f1, f28, f31
    lfs f20, 0(r0)
    fmuls f16, f13, f31
    lfs f6, 0x34(r1)
    lfs f30, 0(r0)
    fmadds f8, f20, f31, f6
    lfs f12, 0(r0)
    lfs f6, 0(r0)
    fmuls f0, f30, f31
    lfs f22, 0(r0)
    fmuls f17, f12, f31
    stfs f8, 0x20(r28)
    lfs f23, 0(r0)
    lfs f8, 0x38(r1)
    stfd f6, 0x3c0(r1)
    fmuls f6, f6, f31
    fadds f9, f8, f5
    lfs f8, 0(r0)
    lfs f25, 0(r0)
    stfd f8, 0x178(r1)
    lfs f8, 0(r0)
    stfs f9, 0x24(r28)
    lfs f27, 0(r0)
    lfs f9, 0x34(r1)
    stfd f8, 0x180(r1)
    lfs f8, 0(r0)
    fmadds f9, f22, f31, f9
    lfs f29, 0(r0)
    stfd f8, 0x188(r1)
    lfs f8, 0(r0)
    stfs f9, 0x40(r28)
    stfd f8, 0x190(r1)
    lfs f8, 0(r0)
    stfd f8, 0x198(r1)
    lfs f8, 0x38(r1)
    fadds f8, f8, f4
    stfs f8, 0x44(r28)
    lfs f8, 0x34(r1)
    fmadds f8, f23, f31, f8
    stfs f8, 0x60(r28)
    lfs f8, 0x38(r1)
    fadds f8, f8, f3
    stfs f8, 0x64(r28)
    lfs f8, 0x34(r1)
    fmadds f8, f25, f31, f8
    stfs f8, 0x80(r28)
    lfs f8, 0x38(r1)
    fadds f8, f8, f2
    stfs f8, 0x84(r28)
    lfs f8, 0x34(r1)
    fmadds f8, f27, f31, f8
    stfs f8, 0xa0(r28)
    lfs f8, 0x38(r1)
    fadds f8, f8, f1
    stfs f8, 0xa4(r28)
    lfs f8, 0x34(r1)
    fmadds f8, f29, f31, f8
    stfs f8, 0xc0(r28)
    lfs f8, 0x38(r1)
    fadds f8, f8, f0
    stfs f8, 0xc4(r28)
    lfd f8, 0x178(r1)
    lfs f9, 0x34(r1)
    fmadds f8, f8, f31, f9
    stfs f8, 0xe0(r28)
    lfs f8, 0x38(r1)
    fadds f8, f8, f16
    stfs f8, 0xe4(r28)
    lfd f8, 0x180(r1)
    lfs f9, 0x34(r1)
    fmadds f8, f8, f31, f9
    stfs f8, 0x100(r28)
    lfs f8, 0x38(r1)
    fadds f8, f8, f17
    stfs f8, 0x104(r28)
    lfd f8, 0x188(r1)
    lfs f9, 0x34(r1)
    fmadds f8, f8, f31, f9
    stfs f8, 0x120(r28)
    lfs f8, 0x38(r1)
    fadds f8, f8, f31
    stfs f8, 0x124(r28)
    lfd f8, 0x190(r1)
    lfs f9, 0x34(r1)
    fmadds f8, f8, f31, f9
    stfs f8, 0x140(r28)
    lfs f8, 0x38(r1)
    fadds f8, f8, f6
    stfs f8, 0x144(r28)
    lfd f8, 0x198(r1)
    lfs f9, 0x34(r1)
    fmadds f8, f8, f31, f9
    stfs f8, 0x160(r28)
    lfs f8, 0x38(r1)
    fadds f8, f8, f6
    stfs f8, 0x164(r28)
    lfs f8, 0(r0)
    lfs f15, 0(r0)
    stfd f8, 0x1a0(r1)
    lfs f8, 0(r0)
    lfs f9, 0x34(r1)
    stfd f8, 0x1a8(r1)
    lfd f8, 0x1a0(r1)
    stfd f15, 0x1d0(r1)
    fmadds f8, f8, f31, f9
    lfs f9, 0(r0)
    lfs f15, 0(r0)
    stfd f9, 0x1c0(r1)
    lfs f9, 0(r0)
    stfs f8, 0x180(r28)
    stfd f9, 0x1f0(r1)
    lfd f9, 0x1a8(r1)
    stfd f15, 0x238(r1)
    fmuls f18, f9, f31
    lfs f9, 0(r0)
    lfs f14, 0x38(r1)
    stfd f9, 0x208(r1)
    lfd f9, 0x1c0(r1)
    fadds f14, f14, f18
    lfs f15, 0(r0)
    fmuls f11, f9, f31
    lfs f9, 0(r0)
    stfd f15, 0x258(r1)
    lfs f15, 0(r0)
    stfs f14, 0x184(r28)
    lfs f14, 0(r0)
    stfd f9, 0x1b0(r1)
    lfd f8, 0x1f0(r1)
    stfd f14, 0x260(r1)
    lfs f14, 0x34(r1)
    fmuls f10, f8, f31
    stfd f15, 0x268(r1)
    lfd f15, 0x1b0(r1)
    lfs f8, 0(r0)
    fmadds f14, f15, f31, f14
    lfs f15, 0(r0)
    stfd f8, 0x220(r1)
    lfd f8, 0x208(r1)
    stfs f14, 0x1a0(r28)
    lfs f14, 0(r0)
    fmuls f8, f8, f31
    stfd f15, 0x270(r1)
    lfs f15, 0(r0)
    stfd f14, 0x3c8(r1)
    lfs f14, 0x38(r1)
    stfd f15, 0x278(r1)
    lfs f15, 0(r0)
    stfd f14, 0x1b8(r1)
    lfs f14, 0(r0)
    stfd f15, 0x280(r1)
    lfd f15, 0x1d0(r1)
    stfd f14, 0x288(r1)
    lfd f14, 0x1b8(r1)
    lfd f9, 0x220(r1)
    fadds f14, f14, f11
    fmuls f9, f9, f31
    stfs f14, 0x1a4(r28)
    stfd f14, 0x1c8(r1)
    lfs f14, 0x34(r1)
    stfd f14, 0x1d8(r1)
    fmadds f14, f15, f31, f14
    lfd f15, 0x238(r1)
    stfs f14, 0x1c0(r28)
    stfd f14, 0x1e0(r1)
    lfs f14, 0x38(r1)
    stfd f14, 0x1e8(r1)
    fadds f14, f14, f10
    stfs f14, 0x1c4(r28)
    stfd f14, 0x1f8(r1)
    lfs f14, 0x34(r1)
    stfd f14, 0x200(r1)
    fadds f14, f14, f8
    stfs f14, 0x1e0(r28)
    stfd f14, 0x210(r1)
    lfs f14, 0x38(r1)
    stfd f14, 0x218(r1)
    fadds f14, f14, f9
    stfs f14, 0x1e4(r28)
    stfd f14, 0x228(r1)
    lfs f14, 0x34(r1)
    stfs f14, 0x200(r28)
    stfd f14, 0x230(r1)
    lfs f14, 0x38(r1)
    stfd f14, 0x240(r1)
    fmadds f14, f15, f31, f14
    stfs f14, 0x204(r28)
    stfd f14, 0x248(r1)
    lfs f14, 0x34(r1)
    fadds f8, f14, f8
    stfd f14, 0x250(r1)
    stfs f8, 0x220(r28)
    lfs f8, 0x38(r1)
    fadds f8, f8, f9
    stfs f8, 0x224(r28)
    lfd f8, 0x258(r1)
    lfs f9, 0x34(r1)
    fmadds f8, f8, f31, f9
    stfs f8, 0x240(r28)
    lfs f8, 0x38(r1)
    fadds f8, f8, f10
    stfs f8, 0x244(r28)
    lfd f8, 0x260(r1)
    lfs f9, 0x34(r1)
    fmadds f8, f8, f31, f9
    stfs f8, 0x260(r28)
    lfs f8, 0x38(r1)
    fadds f8, f8, f11
    stfs f8, 0x264(r28)
    lfd f8, 0x268(r1)
    lfs f9, 0x34(r1)
    fmadds f8, f8, f31, f9
    stfs f8, 0x280(r28)
    lfs f8, 0x38(r1)
    fadds f8, f8, f18
    stfs f8, 0x284(r28)
    lfd f8, 0x270(r1)
    lfs f9, 0x34(r1)
    fmadds f8, f8, f31, f9
    stfs f8, 0x2a0(r28)
    lfs f8, 0x38(r1)
    fadds f8, f8, f6
    stfs f8, 0x2a4(r28)
    lfd f8, 0x278(r1)
    lfs f9, 0x34(r1)
    fmadds f8, f8, f31, f9
    stfs f8, 0x2c0(r28)
    lfs f8, 0x38(r1)
    fadds f6, f8, f6
    stfs f6, 0x2c4(r28)
    lfd f6, 0x280(r1)
    lfs f8, 0x34(r1)
    fmadds f6, f6, f31, f8
    stfs f6, 0x2e0(r28)
    lfs f6, 0x38(r1)
    fadds f6, f6, f31
    stfs f6, 0x2e4(r28)
    lfd f6, 0x3c8(r1)
    lfs f8, 0x34(r1)
    fmadds f6, f6, f31, f8
    stfs f6, 0x300(r28)
    lfs f6, 0x38(r1)
    fadds f6, f6, f17
    stfs f6, 0x304(r28)
    lfd f6, 0x288(r1)
    lfs f8, 0x34(r1)
    fmadds f6, f6, f31, f8
    stfs f6, 0x320(r28)
    lfs f8, 0x38(r1)
    lfs f6, 0(r0)
    fadds f8, f8, f16
    lfs f11, 0(r0)
    fadds f6, f6, f31
    lfs f10, 0(r0)
    lfs f9, 0(r0)
    stfs f8, 0x324(r28)
    lfs f8, 0(r0)
    fmuls f15, f21, f6
    lfs f14, 0x34(r1)
    fmuls f21, f7, f6
    lfs f7, 0(r0)
    fmuls f18, f24, f6
    fmadds f24, f11, f31, f14
    lfs f14, 0(r0)
    fmuls f17, f26, f6
    fmuls f16, f28, f6
    stfs f24, 0x340(r28)
    lfs f24, 0x38(r1)
    fadds f0, f24, f0
    stfs f0, 0x344(r28)
    lfs f0, 0x34(r1)
    fmadds f0, f10, f31, f0
    stfs f0, 0x360(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f1
    stfs f0, 0x364(r28)
    lfs f0, 0x34(r1)
    fmadds f0, f9, f31, f0
    stfs f0, 0x380(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f2
    stfs f0, 0x384(r28)
    lfs f0, 0x34(r1)
    fmadds f0, f8, f31, f0
    stfs f0, 0x3a0(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f3
    stfs f0, 0x3a4(r28)
    lfs f0, 0x34(r1)
    fmadds f0, f7, f31, f0
    stfs f0, 0x3c0(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f4
    stfs f0, 0x3c4(r28)
    lfs f0, 0x34(r1)
    fmadds f0, f14, f31, f0
    stfs f0, 0x3e0(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f5
    stfs f0, 0x3e4(r28)
    lfs f0, 0x0(r28)
    stfs f0, 0x400(r28)
    lfs f0, 0x4(r28)
    stfs f0, 0x404(r28)
    lfs f0, 0x34(r1)
    stfs f0, 0x420(r28)
    lfs f0, 0x38(r1)
    fmadds f0, f19, f6, f0
    stfs f0, 0x424(r28)
    lfs f0, 0x34(r1)
    fmadds f0, f20, f6, f0
    stfs f0, 0x440(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f15
    stfs f0, 0x444(r28)
    lfs f0, 0x34(r1)
    fmadds f0, f22, f6, f0
    stfs f0, 0x460(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f21
    stfs f0, 0x464(r28)
    lfs f0, 0x34(r1)
    fmadds f0, f23, f6, f0
    stfs f0, 0x480(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f18
    stfs f0, 0x484(r28)
    lfs f0, 0x34(r1)
    fmadds f0, f25, f6, f0
    stfs f0, 0x4a0(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f17
    stfs f0, 0x4a4(r28)
    lfs f0, 0x34(r1)
    fmadds f0, f27, f6, f0
    stfs f0, 0x4c0(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f16
    stfs f0, 0x4c4(r28)
    lfs f1, 0x34(r1)
    fmuls f19, f30, f6
    fmuls f13, f13, f6
    lfs f0, 0(r0)
    fmadds f2, f29, f6, f1
    lfd f1, 0x3c0(r1)
    fmuls f12, f12, f6
    fmuls f1, f1, f6
    stfs f2, 0x4e0(r28)
    lfd f2, 0x1a8(r1)
    lfs f20, 0x38(r1)
    fmuls f5, f2, f6
    lfd f2, 0x1c0(r1)
    fadds f20, f20, f19
    fmuls f4, f2, f6
    lfd f2, 0x1f0(r1)
    stfs f20, 0x4e4(r28)
    fmuls f3, f2, f6
    lfd f2, 0x220(r1)
    lfs f22, 0x34(r1)
    lfd f20, 0x178(r1)
    fmuls f2, f2, f6
    fmadds f20, f20, f6, f22
    stfs f20, 0x500(r28)
    lfs f20, 0x38(r1)
    fadds f20, f20, f13
    stfs f20, 0x504(r28)
    lfd f20, 0x180(r1)
    lfs f22, 0x34(r1)
    fmadds f20, f20, f6, f22
    stfs f20, 0x520(r28)
    lfs f20, 0x38(r1)
    fadds f20, f20, f12
    stfs f20, 0x524(r28)
    lfd f20, 0x188(r1)
    lfs f22, 0x34(r1)
    fmadds f20, f20, f6, f22
    stfs f20, 0x540(r28)
    lfs f20, 0x38(r1)
    fadds f20, f20, f6
    stfs f20, 0x544(r28)
    lfd f20, 0x190(r1)
    lfs f22, 0x34(r1)
    fmadds f20, f20, f6, f22
    stfs f20, 0x560(r28)
    lfs f20, 0x38(r1)
    fadds f20, f20, f1
    stfs f20, 0x564(r28)
    lfd f20, 0x198(r1)
    lfs f22, 0x34(r1)
    fmadds f20, f20, f6, f22
    stfs f20, 0x580(r28)
    lfs f20, 0x38(r1)
    fadds f20, f20, f1
    stfs f20, 0x584(r28)
    lfd f20, 0x1a0(r1)
    lfs f22, 0x34(r1)
    fmadds f20, f20, f6, f22
    stfs f20, 0x5a0(r28)
    lfs f20, 0x38(r1)
    fadds f20, f20, f5
    stfs f20, 0x5a4(r28)
    lfd f20, 0x1b0(r1)
    lfs f22, 0x34(r1)
    fmadds f20, f20, f6, f22
    stfs f20, 0x5c0(r28)
    lfs f20, 0x38(r1)
    fadds f20, f20, f4
    stfs f20, 0x5c4(r28)
    lfd f20, 0x1d0(r1)
    lfs f22, 0x34(r1)
    fmadds f20, f20, f6, f22
    stfs f20, 0x5e0(r28)
    lfs f20, 0x38(r1)
    fadds f20, f20, f3
    stfs f20, 0x5e4(r28)
    lfd f20, 0x208(r1)
    lfs f22, 0x34(r1)
    fmadds f20, f20, f6, f22
    stfs f20, 0x600(r28)
    lfs f20, 0x38(r1)
    fadds f20, f20, f2
    stfs f20, 0x604(r28)
    lfs f20, 0x34(r1)
    stfs f20, 0x620(r28)
    lfd f20, 0x238(r1)
    lfs f22, 0x38(r1)
    fmadds f20, f20, f6, f22
    stfs f20, 0x624(r28)
    lfs f20, 0x34(r1)
    fmadds f0, f0, f6, f20
    stfs f0, 0x640(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f2
    stfs f0, 0x644(r28)
    lfd f0, 0x258(r1)
    lfs f2, 0x34(r1)
    fmadds f0, f0, f6, f2
    stfs f0, 0x660(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f3
    stfs f0, 0x664(r28)
    lfd f0, 0x260(r1)
    lfs f2, 0x34(r1)
    fmadds f0, f0, f6, f2
    stfs f0, 0x680(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f4
    stfs f0, 0x684(r28)
    lfd f0, 0x268(r1)
    lfs f2, 0x34(r1)
    fmadds f0, f0, f6, f2
    stfs f0, 0x6a0(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f5
    stfs f0, 0x6a4(r28)
    lfd f0, 0x270(r1)
    lfs f2, 0x34(r1)
    fmadds f0, f0, f6, f2
    stfs f0, 0x6c0(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f1
    stfs f0, 0x6c4(r28)
    lfd f0, 0x278(r1)
    lfs f2, 0x34(r1)
    fmadds f0, f0, f6, f2
    stfs f0, 0x6e0(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f1
    stfs f0, 0x6e4(r28)
    lfd f0, 0x280(r1)
    lfs f1, 0x34(r1)
    fmadds f0, f0, f6, f1
    stfs f0, 0x700(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f6
    stfs f0, 0x704(r28)
    lfd f0, 0x3c8(r1)
    lfs f1, 0x34(r1)
    fmadds f0, f0, f6, f1
    stfs f0, 0x720(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f12
    stfs f0, 0x724(r28)
    lfd f0, 0x288(r1)
    lfs f1, 0x34(r1)
    fmadds f0, f0, f6, f1
    stfs f0, 0x740(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f13
    stfs f0, 0x744(r28)
    lfs f0, 0x34(r1)
    fmadds f0, f11, f6, f0
    stfs f0, 0x760(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f19
    stfs f0, 0x764(r28)
    lfs f0, 0x34(r1)
    fmadds f0, f10, f6, f0
    stfs f0, 0x780(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f16
    stfs f0, 0x784(r28)
    lfs f0, 0x34(r1)
    fmadds f0, f9, f6, f0
    stfs f0, 0x7a0(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f17
    stfs f0, 0x7a4(r28)
    lfs f0, 0x34(r1)
    fmadds f0, f8, f6, f0
    stfs f0, 0x7c0(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f18
    stfs f0, 0x7c4(r28)
    lfs f0, 0x34(r1)
    fmadds f0, f7, f6, f0
    stfs f0, 0x7e0(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f21
    stfs f0, 0x7e4(r28)
    lfs f0, 0x34(r1)
    fmadds f0, f14, f6, f0
    stfs f0, 0x800(r28)
    lfs f0, 0x38(r1)
    fadds f0, f0, f15
    stfs f0, 0x804(r28)
    lfs f0, 0x420(r28)
    stfs f0, 0x820(r28)
    lfs f0, 0x424(r28)
    stfs f0, 0x824(r28)
    b L_8005D5A4
    L_8005CA7C:
    cmplwi r0, 0x7
    bne L_8005D5A4
    lfs f10, 0(r0)
    lfs f8, 0(r0)
    fmuls f0, f10, f31
    lfs f9, 0(r0)
    fmuls f12, f8, f31
    lfs f7, 0(r0)
    lfs f4, 0(r0)
    fdivs f14, f0, f9
    lfs f0, 0x34(r1)
    lfs f3, 0(r0)
    lfs f2, 0(r0)
    lfs f1, 0(r0)
    lfs f6, 0(r0)
    fadds f13, f0, f14
    lfs f0, 0(r0)
    fdivs f27, f12, f9
    lfs f5, 0(r0)
    stfd f0, 0x290(r1)
    lfs f0, 0(r0)
    stfs f13, 0x0(r29)
    stfd f0, 0x298(r1)
    fmuls f11, f7, f31
    lfs f0, 0(r0)
    lfs f12, 0x38(r1)
    fmuls f19, f4, f31
    stfd f0, 0x2a0(r1)
    fmuls f18, f3, f31
    fadds f13, f12, f27
    lfs f0, 0(r0)
    fmuls f12, f5, f31
    stfd f0, 0x2a8(r1)
    fdivs f26, f11, f9
    lfs f0, 0(r0)
    stfs f13, 0x4(r29)
    stfd f0, 0x2b0(r1)
    lfs f11, 0x34(r1)
    fmuls f0, f6, f31
    fadds f11, f11, f14
    fmuls f17, f2, f31
    fdivs f0, f0, f9
    stfs f11, 0x20(r29)
    lfs f11, 0x38(r1)
    fadds f13, f11, f26
    lfd f11, 0x290(r1)
    fdivs f25, f12, f9
    stfs f13, 0x24(r29)
    fmuls f15, f11, f31
    lfd f11, 0x298(r1)
    fdivs f24, f19, f9
    fmuls f14, f11, f31
    lfs f11, 0x34(r1)
    fdivs f18, f18, f9
    fadds f20, f11, f0
    lfd f11, 0x2a0(r1)
    fdivs f23, f17, f9
    stfs f20, 0x40(r29)
    lfs f19, 0x38(r1)
    fmuls f13, f11, f31
    lfd f11, 0x2a8(r1)
    fadds f19, f19, f25
    fmuls f12, f11, f31
    lfd f11, 0x2b0(r1)
    fmuls f16, f1, f31
    stfs f19, 0x44(r29)
    fmuls f11, f11, f31
    fdivs f22, f15, f9
    lfs f19, 0x34(r1)
    fadds f0, f19, f0
    fdivs f14, f14, f9
    stfs f0, 0x60(r29)
    lfs f0, 0x38(r1)
    fadds f17, f0, f24
    fdivs f0, f16, f9
    stfs f17, 0x64(r29)
    lfs f16, 0x34(r1)
    fadds f16, f16, f18
    fdivs f21, f13, f9
    stfs f16, 0x80(r29)
    lfs f15, 0x38(r1)
    fadds f15, f15, f23
    fdivs f20, f11, f9
    stfs f15, 0x84(r29)
    lfs f15, 0x34(r1)
    fadds f0, f15, f0
    stfs f0, 0xa0(r29)
    lfs f0, 0x38(r1)
    fadds f13, f0, f22
    fdivs f0, f12, f9
    stfs f13, 0xa4(r29)
    lfs f12, 0x34(r1)
    fadds f12, f12, f14
    stfs f12, 0xc0(r29)
    lfs f11, 0x38(r1)
    fadds f11, f11, f21
    stfs f11, 0xc4(r29)
    lfs f11, 0x34(r1)
    fadds f0, f11, f0
    stfs f0, 0xe0(r29)
    lfs f0, 0x38(r1)
    fadds f0, f0, f20
    stfs f0, 0xe4(r29)
    lfs f0, 0(r0)
    lfs f14, 0x34(r1)
    stfd f0, 0x2b8(r1)
    lfs f0, 0(r0)
    stfd f0, 0x2c0(r1)
    lfd f0, 0x2b8(r1)
    fmuls f12, f0, f31
    lfs f0, 0(r0)
    stfd f0, 0x2c8(r1)
    lfd f0, 0x2c0(r1)
    fdivs f12, f12, f9
    fmuls f11, f0, f31
    lfs f0, 0(r0)
    fadds f14, f14, f12
    stfd f0, 0x2d0(r1)
    lfd f0, 0x2c8(r1)
    fdivs f19, f11, f9
    stfs f14, 0x100(r29)
    lfs f11, 0x38(r1)
    fmuls f13, f0, f31
    lfs f0, 0(r0)
    fadds f14, f11, f19
    stfd f0, 0x2d8(r1)
    lfs f0, 0(r0)
    fdivs f13, f13, f9
    stfs f14, 0x104(r29)
    stfd f0, 0x2e0(r1)
    lfs f0, 0(r0)
    lfs f14, 0x34(r1)
    stfd f0, 0x2e8(r1)
    fadds f15, f14, f13
    lfs f0, 0(r0)
    lfd f13, 0x2e8(r1)
    stfd f0, 0x2f0(r1)
    fmuls f16, f13, f31
    lfs f0, 0(r0)
    lfd f13, 0x2f0(r1)
    stfd f0, 0x2f8(r1)
    lfs f0, 0(r0)
    fmuls f14, f13, f31
    stfs f15, 0x120(r29)
    fdivs f16, f16, f9
    lfd f13, 0x2f8(r1)
    stfd f0, 0x300(r1)
    lfd f0, 0x2d0(r1)
    fmuls f12, f0, f31
    lfs f0, 0(r0)
    fmuls f15, f13, f31
    stfd f0, 0x308(r1)
    lfs f0, 0(r0)
    fdivs f18, f12, f9
    lfs f12, 0x38(r1)
    stfd f0, 0x310(r1)
    lfs f0, 0(r0)
    stfd f0, 0x318(r1)
    lfs f0, 0(r0)
    fadds f17, f12, f18
    stfd f0, 0x320(r1)
    lfd f0, 0x2d8(r1)
    fdivs f15, f15, f9
    lfd f12, 0x300(r1)
    stfs f17, 0x124(r29)
    lfd f28, 0x318(r1)
    fmuls f11, f0, f31
    lfd f0, 0x2e0(r1)
    fmuls f13, f12, f31
    lfd f12, 0x308(r1)
    fmuls f29, f28, f31
    lfd f28, 0x320(r1)
    fmuls f30, f12, f31
    lfs f12, 0x34(r1)
    fdivs f11, f11, f9
    fadds f17, f12, f11
    lfd f12, 0x310(r1)
    fmuls f0, f0, f31
    fmuls f12, f12, f31
    stfs f17, 0x140(r29)
    fdivs f13, f13, f9
    fdivs f17, f0, f9
    lfs f0, 0x38(r1)
    fadds f0, f0, f17
    fdivs f12, f12, f9
    stfs f0, 0x144(r29)
    lfs f0, 0x34(r1)
    fadds f11, f0, f11
    fdivs f0, f14, f9
    stfs f11, 0x160(r29)
    lfs f11, 0x38(r1)
    fadds f11, f11, f16
    fdivs f14, f30, f9
    stfs f11, 0x164(r29)
    lfs f11, 0x34(r1)
    fadds f11, f11, f0
    fmuls f28, f28, f31
    stfs f11, 0x180(r29)
    lfs f11, 0x38(r1)
    fadds f11, f11, f15
    stfs f11, 0x184(r29)
    lfs f11, 0x34(r1)
    fadds f0, f11, f0
    fdivs f11, f29, f9
    stfs f0, 0x1a0(r29)
    lfs f0, 0x38(r1)
    fadds f0, f0, f13
    stfs f0, 0x1a4(r29)
    lfs f0, 0x34(r1)
    fadds f29, f0, f14
    fdivs f0, f28, f9
    stfs f29, 0x1c0(r29)
    lfs f28, 0x38(r1)
    fadds f28, f28, f12
    stfs f28, 0x1c4(r29)
    lfs f28, 0x34(r1)
    fadds f14, f28, f14
    stfs f14, 0x1e0(r29)
    lfs f14, 0x38(r1)
    fadds f14, f14, f11
    stfs f14, 0x1e4(r29)
    lfs f14, 0x34(r1)
    fadds f0, f14, f0
    stfs f0, 0x200(r29)
    lfs f14, 0(r0)
    lfs f0, 0(r0)
    stfd f14, 0x3d0(r1)
    lfs f14, 0(r0)
    fmuls f29, f0, f31
    lfs f30, 0(r0)
    stfd f14, 0x328(r1)
    lfd f14, 0x3d0(r1)
    stfd f30, 0x370(r1)
    fmuls f28, f14, f31
    lfs f14, 0(r0)
    lfs f30, 0(r0)
    stfd f14, 0x358(r1)
    lfd f14, 0x328(r1)
    fdivs f28, f28, f9
    stfd f30, 0x388(r1)
    lfs f30, 0(r0)
    stfd f30, 0x3a0(r1)
    fmuls f14, f14, f31
    stfd f14, 0x330(r1)
    lfs f14, 0(r0)
    stfd f14, 0x360(r1)
    fdivs f14, f29, f9
    lfs f29, 0x38(r1)
    fadds f29, f29, f14
    stfs f29, 0x204(r29)
    lfs f29, 0x34(r1)
    fadds f29, f29, f28
    lfd f28, 0x330(r1)
    fdivs f30, f28, f9
    stfs f29, 0x220(r29)
    lfs f28, 0x38(r1)
    fadds f29, f28, f14
    lfd f14, 0x358(r1)
    fmuls f28, f14, f31
    lfd f14, 0x360(r1)
    stfs f29, 0x224(r29)
    fmuls f14, f14, f31
    stfd f14, 0x368(r1)
    lfd f14, 0x370(r1)
    fmuls f14, f14, f31
    stfd f14, 0x378(r1)
    fdivs f14, f28, f9
    lfs f28, 0x34(r1)
    fadds f28, f28, f30
    stfd f28, 0x338(r1)
    lfd f28, 0x388(r1)
    fmuls f28, f28, f31
    stfd f28, 0x390(r1)
    lfd f28, 0x368(r1)
    fdivs f29, f28, f9
    lfd f28, 0x338(r1)
    stfs f28, 0x240(r29)
    lfs f28, 0x38(r1)
    stfd f28, 0x340(r1)
    fadds f28, f28, f11
    stfd f28, 0x348(r1)
    lfd f28, 0x3a0(r1)
    fmuls f28, f28, f31
    stfd f28, 0x3a8(r1)
    lfd f28, 0x378(r1)
    fdivs f28, f28, f9
    stfd f28, 0x380(r1)
    lfd f28, 0x348(r1)
    stfs f28, 0x244(r29)
    lfs f28, 0x34(r1)
    stfd f28, 0x350(r1)
    fadds f28, f28, f30
    lfd f30, 0x390(r1)
    fdivs f30, f30, f9
    stfs f28, 0x260(r29)
    lfs f28, 0x38(r1)
    stfd f30, 0x398(r1)
    fadds f30, f28, f12
    lfd f12, 0x3a8(r1)
    stfs f30, 0x264(r29)
    fdivs f28, f12, f9
    lfs f12, 0x34(r1)
    fadds f12, f12, f14
    stfs f12, 0x280(r29)
    lfs f12, 0x38(r1)
    fadds f12, f12, f13
    stfs f12, 0x284(r29)
    lfs f12, 0x34(r1)
    fadds f12, f12, f14
    stfs f12, 0x2a0(r29)
    lfs f12, 0x38(r1)
    fadds f12, f12, f15
    stfs f12, 0x2a4(r29)
    lfs f12, 0x34(r1)
    fadds f12, f12, f29
    stfs f12, 0x2c0(r29)
    lfs f12, 0x38(r1)
    fadds f12, f12, f16
    stfs f12, 0x2c4(r29)
    lfs f12, 0x34(r1)
    fadds f12, f12, f29
    stfs f12, 0x2e0(r29)
    lfs f12, 0x38(r1)
    fadds f12, f12, f17
    stfs f12, 0x2e4(r29)
    lfs f12, 0x34(r1)
    fadds f12, f12, f17
    stfs f12, 0x300(r29)
    lfs f12, 0x38(r1)
    fadds f12, f12, f18
    stfs f12, 0x304(r29)
    lfd f12, 0x380(r1)
    lfs f13, 0x34(r1)
    fadds f12, f13, f12
    stfs f12, 0x320(r29)
    lfs f12, 0x38(r1)
    fadds f12, f12, f19
    stfs f12, 0x324(r29)
    lfs f12, 0x34(r1)
    fadds f11, f12, f11
    stfs f11, 0x340(r29)
    lfs f11, 0x38(r1)
    fadds f11, f11, f20
    stfs f11, 0x344(r29)
    lfd f11, 0x398(r1)
    lfs f12, 0x34(r1)
    fadds f11, f12, f11
    stfs f11, 0x360(r29)
    lfs f11, 0x38(r1)
    fadds f11, f11, f21
    stfs f11, 0x364(r29)
    lfs f11, 0x34(r1)
    fadds f11, f11, f28
    stfs f11, 0x380(r29)
    lfs f15, 0(r0)
    lfs f11, 0x38(r1)
    fmuls f16, f15, f31
    lfs f13, 0(r0)
    fadds f17, f11, f22
    lfs f12, 0(r0)
    fmuls f14, f13, f31
    lfs f11, 0(r0)
    fdivs f16, f16, f9
    stfs f17, 0x384(r29)
    lfs f17, 0x34(r1)
    fadds f16, f17, f16
    fdivs f14, f14, f9
    stfs f16, 0x3a0(r29)
    lfs f16, 0x38(r1)
    fadds f17, f16, f23
    fadds f11, f11, f31
    fmuls f16, f12, f31
    stfs f17, 0x3a4(r29)
    fmuls f21, f10, f11
    lfs f10, 0x34(r1)
    fmuls f20, f8, f11
    fdivs f8, f16, f9
    fadds f16, f10, f14
    fmuls f19, f7, f11
    fmuls f10, f6, f11
    stfs f16, 0x3c0(r29)
    fmuls f18, f5, f11
    fmuls f17, f4, f11
    lfs f4, 0x38(r1)
    fmuls f16, f3, f11
    fdivs f7, f21, f9
    fadds f3, f4, f24
    fdivs f6, f20, f9
    stfs f3, 0x3c4(r29)
    lfs f3, 0x34(r1)
    fadds f3, f3, f14
    fdivs f5, f19, f9
    stfs f3, 0x3e0(r29)
    lfs f3, 0x38(r1)
    fadds f3, f3, f25
    fdivs f10, f10, f9
    stfs f3, 0x3e4(r29)
    lfs f3, 0x34(r1)
    fadds f3, f3, f8
    fdivs f4, f18, f9
    stfs f3, 0x400(r29)
    lfs f3, 0x38(r1)
    fadds f14, f3, f26
    fdivs f3, f17, f9
    stfs f14, 0x404(r29)
    lfs f14, 0x34(r1)
    fadds f14, f14, f8
    fdivs f8, f16, f9
    stfs f14, 0x420(r29)
    lfs f14, 0x38(r1)
    fadds f14, f14, f27
    stfs f14, 0x424(r29)
    lfs f14, 0x0(r29)
    stfs f14, 0x440(r29)
    lfs f14, 0x4(r29)
    stfs f14, 0x444(r29)
    lfs f14, 0x34(r1)
    fadds f14, f14, f7
    stfs f14, 0x460(r29)
    lfs f14, 0x38(r1)
    fadds f14, f14, f6
    stfs f14, 0x464(r29)
    lfs f14, 0x34(r1)
    fadds f7, f14, f7
    stfs f7, 0x480(r29)
    lfs f7, 0x38(r1)
    fadds f7, f7, f5
    stfs f7, 0x484(r29)
    lfs f7, 0x34(r1)
    fadds f7, f7, f10
    stfs f7, 0x4a0(r29)
    lfs f7, 0x38(r1)
    fadds f7, f7, f4
    stfs f7, 0x4a4(r29)
    lfs f7, 0x34(r1)
    fadds f7, f7, f10
    stfs f7, 0x4c0(r29)
    lfs f7, 0x38(r1)
    fadds f7, f7, f3
    stfs f7, 0x4c4(r29)
    lfs f7, 0x34(r1)
    fadds f7, f7, f8
    stfs f7, 0x4e0(r29)
    fmuls f2, f2, f11
    lfs f10, 0x38(r1)
    fmuls f8, f1, f11
    lfd f1, 0x290(r1)
    fdivs f23, f2, f9
    fmuls f7, f1, f11
    lfd f1, 0x298(r1)
    fadds f10, f10, f23
    fmuls f2, f1, f11
    fdivs f1, f8, f9
    stfs f10, 0x4e4(r29)
    lfs f8, 0x34(r1)
    fadds f8, f8, f1
    lfd f1, 0x2a0(r1)
    fdivs f22, f7, f9
    stfs f8, 0x500(r29)
    fmuls f19, f1, f11
    lfd f1, 0x2a8(r1)
    fmuls f18, f1, f11
    lfd f1, 0x2b0(r1)
    fdivs f21, f19, f9
    fmuls f17, f1, f11
    lfs f1, 0x38(r1)
    fdivs f18, f18, f9
    fadds f7, f1, f22
    lfd f1, 0x2b8(r1)
    fdivs f20, f17, f9
    stfs f7, 0x504(r29)
    fmuls f16, f1, f11
    lfd f1, 0x2c0(r1)
    fmuls f14, f1, f11
    lfd f1, 0x2c8(r1)
    fdivs f16, f16, f9
    fmuls f10, f1, f11
    fdivs f1, f2, f9
    lfs f2, 0x34(r1)
    fadds f2, f2, f1
    lfd f1, 0x2d0(r1)
    fdivs f10, f10, f9
    stfs f2, 0x520(r29)
    fmuls f8, f1, f11
    lfd f1, 0x2d8(r1)
    fmuls f7, f1, f11
    lfd f1, 0x2e0(r1)
    fmuls f2, f1, f11
    lfs f1, 0x38(r1)
    fadds f19, f1, f21
    lfd f1, 0x2e8(r1)
    fmuls f1, f1, f11
    stfs f19, 0x524(r29)
    lfs f19, 0x34(r1)
    fadds f18, f19, f18
    fdivs f19, f14, f9
    stfs f18, 0x540(r29)
    lfs f17, 0x38(r1)
    fadds f17, f17, f20
    fdivs f18, f8, f9
    stfs f17, 0x544(r29)
    lfs f17, 0x34(r1)
    fadds f16, f17, f16
    fdivs f17, f2, f9
    stfs f16, 0x560(r29)
    lfs f14, 0x38(r1)
    fadds f14, f14, f19
    fdivs f16, f1, f9
    stfs f14, 0x564(r29)
    lfs f14, 0x34(r1)
    fadds f10, f14, f10
    stfs f10, 0x580(r29)
    fdivs f10, f7, f9
    lfs f8, 0x38(r1)
    fadds f8, f8, f18
    stfs f8, 0x584(r29)
    lfs f7, 0x34(r1)
    fadds f7, f7, f10
    stfs f7, 0x5a0(r29)
    lfs f2, 0x38(r1)
    fadds f2, f2, f17
    stfs f2, 0x5a4(r29)
    lfs f1, 0x34(r1)
    fadds f1, f1, f10
    stfs f1, 0x5c0(r29)
    lfs f1, 0x38(r1)
    fadds f1, f1, f16
    stfs f1, 0x5c4(r29)
    lfd f1, 0x2f0(r1)
    fmuls f26, f0, f11
    lfd f0, 0x3d0(r1)
    fmuls f8, f1, f11
    lfd f1, 0x2f8(r1)
    fmuls f25, f0, f11
    lfs f10, 0x34(r1)
    fmuls f7, f1, f11
    lfd f1, 0x300(r1)
    fdivs f24, f8, f9
    fmuls f2, f1, f11
    fadds f1, f10, f24
    fdivs f14, f7, f9
    stfs f1, 0x5e0(r29)
    lfs f1, 0x38(r1)
    fadds f8, f1, f14
    lfd f1, 0x308(r1)
    fdivs f25, f25, f9
    stfs f8, 0x5e4(r29)
    fmuls f10, f1, f11
    lfd f1, 0x310(r1)
    fdivs f8, f2, f9
    fmuls f7, f1, f11
    lfs f1, 0x34(r1)
    fadds f24, f1, f24
    lfd f1, 0x318(r1)
    fdivs f7, f7, f9
    stfs f24, 0x600(r29)
    fmuls f2, f1, f11
    lfd f1, 0x320(r1)
    fmuls f27, f1, f11
    fdivs f1, f10, f9
    lfs f10, 0x38(r1)
    fadds f10, f10, f8
    fdivs f2, f2, f9
    stfs f10, 0x604(r29)
    lfs f0, 0x34(r1)
    fadds f10, f0, f1
    lfd f0, 0x328(r1)
    fdivs f27, f27, f9
    stfs f10, 0x620(r29)
    fmuls f24, f0, f11
    lfs f0, 0x38(r1)
    fadds f28, f0, f7
    lfd f0, 0x358(r1)
    fmuls f10, f0, f11
    stfs f28, 0x624(r29)
    lfs f0, 0x34(r1)
    fdivs f10, f10, f9
    fadds f1, f0, f1
    fdivs f0, f26, f9
    stfs f1, 0x640(r29)
    lfs f1, 0x38(r1)
    fadds f1, f1, f2
    stfs f1, 0x644(r29)
    lfs f1, 0x34(r1)
    fadds f26, f1, f27
    fdivs f1, f24, f9
    stfs f26, 0x660(r29)
    lfs f24, 0x38(r1)
    fadds f24, f24, f0
    stfs f24, 0x664(r29)
    lfs f24, 0x34(r1)
    fadds f24, f24, f25
    stfs f24, 0x680(r29)
    lfs f24, 0x38(r1)
    fadds f0, f24, f0
    stfs f0, 0x684(r29)
    lfs f0, 0x34(r1)
    fadds f0, f0, f1
    stfs f0, 0x6a0(r29)
    lfs f0, 0x38(r1)
    fadds f0, f0, f2
    stfs f0, 0x6a4(r29)
    lfs f0, 0x34(r1)
    fadds f0, f0, f1
    stfs f0, 0x6c0(r29)
    lfs f0, 0x38(r1)
    fadds f0, f0, f7
    stfs f0, 0x6c4(r29)
    lfs f0, 0x34(r1)
    fadds f0, f0, f10
    stfs f0, 0x6e0(r29)
    lfs f0, 0x38(r1)
    fadds f0, f0, f8
    stfs f0, 0x6e4(r29)
    lfs f0, 0x34(r1)
    fadds f0, f0, f10
    stfs f0, 0x700(r29)
    lfd f0, 0x360(r1)
    fmuls f8, f15, f11
    lfs f7, 0x38(r1)
    fmuls f1, f0, f11
    lfd f0, 0x370(r1)
    fadds f7, f7, f14
    fmuls f24, f0, f11
    fdivs f0, f1, f9
    stfs f7, 0x704(r29)
    lfs f1, 0x34(r1)
    fadds f7, f1, f0
    lfd f1, 0x388(r1)
    fdivs f8, f8, f9
    stfs f7, 0x720(r29)
    fmuls f7, f13, f11
    lfs f13, 0x38(r1)
    fmuls f14, f1, f11
    lfd f1, 0x3a0(r1)
    fadds f13, f13, f16
    fmuls f10, f1, f11
    fmuls f1, f12, f11
    stfs f13, 0x724(r29)
    fdivs f12, f24, f9
    lfs f13, 0x34(r1)
    fadds f0, f13, f0
    fdivs f11, f14, f9
    stfs f0, 0x740(r29)
    lfs f0, 0x38(r1)
    fadds f0, f0, f17
    fdivs f10, f10, f9
    stfs f0, 0x744(r29)
    lfs f0, 0x34(r1)
    fadds f13, f0, f17
    fdivs f0, f7, f9
    stfs f13, 0x760(r29)
    lfs f7, 0x38(r1)
    fadds f7, f7, f18
    fdivs f1, f1, f9
    stfs f7, 0x764(r29)
    lfs f7, 0x34(r1)
    fadds f7, f7, f12
    stfs f7, 0x780(r29)
    lfs f7, 0x38(r1)
    fadds f7, f7, f19
    stfs f7, 0x784(r29)
    lfs f7, 0x34(r1)
    fadds f2, f7, f2
    stfs f2, 0x7a0(r29)
    lfs f2, 0x38(r1)
    fadds f2, f2, f20
    stfs f2, 0x7a4(r29)
    lfs f2, 0x34(r1)
    fadds f2, f2, f11
    stfs f2, 0x7c0(r29)
    lfs f2, 0x38(r1)
    fadds f2, f2, f21
    stfs f2, 0x7c4(r29)
    lfs f2, 0x34(r1)
    fadds f2, f2, f10
    stfs f2, 0x7e0(r29)
    lfs f2, 0x38(r1)
    fadds f2, f2, f22
    stfs f2, 0x7e4(r29)
    lfs f2, 0x34(r1)
    fadds f2, f2, f8
    stfs f2, 0x800(r29)
    lfs f2, 0x38(r1)
    fadds f2, f2, f23
    stfs f2, 0x804(r29)
    lfs f2, 0x34(r1)
    fadds f2, f2, f0
    stfs f2, 0x820(r29)
    lfs f2, 0x38(r1)
    fadds f2, f2, f3
    stfs f2, 0x824(r29)
    lfs f2, 0x34(r1)
    fadds f0, f2, f0
    stfs f0, 0x840(r29)
    lfs f0, 0x38(r1)
    fadds f0, f0, f4
    stfs f0, 0x844(r29)
    lfs f0, 0x34(r1)
    fadds f0, f0, f1
    stfs f0, 0x860(r29)
    lfs f0, 0x38(r1)
    fadds f0, f0, f5
    stfs f0, 0x864(r29)
    lfs f0, 0x34(r1)
    fadds f0, f0, f1
    stfs f0, 0x880(r29)
    lfs f0, 0x38(r1)
    fadds f0, f0, f6
    stfs f0, 0x884(r29)
    lfs f0, 0x460(r29)
    stfs f0, 0x8a0(r29)
    lfs f0, 0x464(r29)
    stfs f0, 0x8a4(r29)
    L_8005D5A4:
    cmpwi r23, 0x2
    beq L_8005D5EC
    bge L_8005D5C0
    cmpwi r23, 0x0
    beq L_8005D5CC
    bge L_8005D5DC
    b L_8005D60C
    L_8005D5C0:
    cmpwi r23, 0x4
    bge L_8005D60C
    b L_8005D5FC
    L_8005D5CC:
    lfs f2, 0(r0)
    lfs f1, 0(r0)
    fmr f3, f2
    b L_8005D618
    L_8005D5DC:
    lfs f1, 0(r0)
    lfs f3, 0(r0)
    fmr f2, f1
    b L_8005D618
    L_8005D5EC:
    lfs f1, 0(r0)
    lfs f2, 0(r0)
    lfs f3, 0(r0)
    b L_8005D618
    L_8005D5FC:
    lfs f1, 0(r0)
    lfs f2, 0(r0)
    fmr f3, f1
    b L_8005D618
    L_8005D60C:
    lfs f3, 0(r0)
    fmr f2, f3
    fmr f1, f3
    L_8005D618:
    lhz r0, 0x148(r31)
    cntlzw r0, r0
    extrwi. r0, r0, 1, 26
    beq L_8005D63C
    lwz r0, 0(r0)
    add r4, r25, r0
    lbz r3, 0x44(r4)
    addi r0, r3, 0x1
    stb r0, 0x44(r4)
    L_8005D63C:
    lwz r5, 0(r0)
    add r3, r25, r5
    lbz r0, 0x44(r3)
    extrwi r0, r0, 2, 29
    cmpwi r0, 0x1
    beq L_8005D68C
    bge L_8005D664
    cmpwi r0, 0x0
    bge L_8005D670
    b L_8005D68C
    L_8005D664:
    cmpwi r0, 0x3
    bge L_8005D68C
    b L_8005D680
    L_8005D670:
    lfs f3, 0(r0)
    fmr f2, f3
    fmr f1, f3
    b L_8005D68C
    L_8005D680:
    lfs f3, 0(r0)
    fmr f2, f3
    fmr f1, f3
    L_8005D68C:
    cmplwi r23, 0x4
    bge L_8005D984
    lis r3, lbl_802A2E54@ha
    addi r4, r3, lbl_802A2E54@l
    addi r6, r4, 0x14
    lbzx r3, r6, r23
    lbzx r0, r6, r5
    cmplw r3, r0
    bne L_8005D78C
    li r0, 0x3
    mr r3, r27
    lfs f0, 0(r0)
    mtctr r0
    L_8005D6C0:
    stfs f1, 0x10(r3)
    stfs f2, 0x14(r3)
    stfs f3, 0x18(r3)
    stfs f0, 0x1c(r3)
    stfs f1, 0x30(r3)
    stfs f2, 0x34(r3)
    stfs f3, 0x38(r3)
    stfs f0, 0x3c(r3)
    stfs f1, 0x50(r3)
    stfs f2, 0x54(r3)
    stfs f3, 0x58(r3)
    stfs f0, 0x5c(r3)
    stfs f1, 0x70(r3)
    stfs f2, 0x74(r3)
    stfs f3, 0x78(r3)
    stfs f0, 0x7c(r3)
    stfs f1, 0x90(r3)
    stfs f2, 0x94(r3)
    stfs f3, 0x98(r3)
    stfs f0, 0x9c(r3)
    stfs f1, 0xb0(r3)
    stfs f2, 0xb4(r3)
    stfs f3, 0xb8(r3)
    stfs f0, 0xbc(r3)
    addi r3, r3, 0xc0
    bdnz L_8005D6C0
    mr r3, r27
    li r4, 0x5
    li r5, 0x0
    bl fn_8017FB70
    addi r3, r27, 0xa0
    li r4, 0x2
    li r5, 0x0
    bl fn_8017FB70
    addi r3, r27, 0xe0
    li r4, 0x2
    li r5, 0x0
    bl fn_8017FB70
    addi r3, r27, 0x120
    li r4, 0x5
    li r5, 0x0
    bl fn_8017FB70
    addi r3, r27, 0x1c0
    li r4, 0x2
    li r5, 0x0
    bl fn_8017FB70
    addi r3, r27, 0x200
    li r4, 0x2
    li r5, 0x0
    bl fn_8017FB70
    b L_8005DE7C
    L_8005D78C:
    lbz r0, 0x5(r4)
    cmplwi r0, 0x7
    bne L_8005D8BC
    lbz r0, 0x8(r4)
    cmplw r0, r23
    bne L_8005D8BC
    li r0, 0x3
    mr r3, r27
    lfs f0, 0(r0)
    li r4, 0x0
    mtctr r0
    L_8005D7B8:
    stfs f1, 0x10(r3)
    addi r4, r4, 0x8
    stfs f2, 0x14(r3)
    stfs f3, 0x18(r3)
    stfs f0, 0x1c(r3)
    stfs f1, 0x30(r3)
    stfs f2, 0x34(r3)
    stfs f3, 0x38(r3)
    stfs f0, 0x3c(r3)
    stfs f1, 0x50(r3)
    stfs f2, 0x54(r3)
    stfs f3, 0x58(r3)
    stfs f0, 0x5c(r3)
    stfs f1, 0x70(r3)
    stfs f2, 0x74(r3)
    stfs f3, 0x78(r3)
    stfs f0, 0x7c(r3)
    stfs f1, 0x90(r3)
    stfs f2, 0x94(r3)
    stfs f3, 0x98(r3)
    stfs f0, 0x9c(r3)
    stfs f1, 0xb0(r3)
    stfs f2, 0xb4(r3)
    stfs f3, 0xb8(r3)
    stfs f0, 0xbc(r3)
    stfs f1, 0xd0(r3)
    stfs f2, 0xd4(r3)
    stfs f3, 0xd8(r3)
    stfs f0, 0xdc(r3)
    stfs f1, 0xf0(r3)
    stfs f2, 0xf4(r3)
    stfs f3, 0xf8(r3)
    stfs f0, 0xfc(r3)
    addi r3, r3, 0x100
    bdnz L_8005D7B8
    slwi r3, r4, 5
    subfic r0, r4, 0x1a
    add r3, r27, r3
    lfs f0, 0(r0)
    mtctr r0
    cmpwi r4, 0x1a
    bge L_8005D878
    L_8005D860:
    stfs f1, 0x10(r3)
    stfs f2, 0x14(r3)
    stfs f3, 0x18(r3)
    stfs f0, 0x1c(r3)
    addi r3, r3, 0x20
    bdnz L_8005D860
    L_8005D878:
    mr r3, r27
    li r4, 0x8
    li r5, 0x0
    bl fn_8017FB70
    addi r3, r27, 0x100
    li r4, 0x5
    li r5, 0x0
    bl fn_8017FB70
    addi r3, r27, 0x1a0
    li r4, 0x8
    li r5, 0x0
    bl fn_8017FB70
    addi r3, r27, 0x2a0
    li r4, 0x5
    li r5, 0x0
    bl fn_8017FB70
    b L_8005DE7C
    L_8005D8BC:
    stfs f1, 0x10(r27)
    mr r3, r27
    lfs f0, 0(r0)
    li r4, 0x5
    stfs f2, 0x14(r27)
    li r5, 0x0
    stfs f3, 0x18(r27)
    stfs f0, 0x1c(r27)
    stfs f1, 0x30(r27)
    stfs f2, 0x34(r27)
    stfs f3, 0x38(r27)
    stfs f0, 0x3c(r27)
    stfs f1, 0x50(r27)
    stfs f2, 0x54(r27)
    stfs f3, 0x58(r27)
    stfs f0, 0x5c(r27)
    stfs f1, 0x70(r27)
    stfs f2, 0x74(r27)
    stfs f3, 0x78(r27)
    stfs f0, 0x7c(r27)
    stfs f1, 0x90(r27)
    stfs f2, 0x94(r27)
    stfs f3, 0x98(r27)
    stfs f0, 0x9c(r27)
    stfs f1, 0xb0(r27)
    stfs f2, 0xb4(r27)
    stfs f3, 0xb8(r27)
    stfs f0, 0xbc(r27)
    stfs f1, 0xd0(r27)
    stfs f2, 0xd4(r27)
    stfs f3, 0xd8(r27)
    stfs f0, 0xdc(r27)
    stfs f1, 0xf0(r27)
    stfs f2, 0xf4(r27)
    stfs f3, 0xf8(r27)
    stfs f0, 0xfc(r27)
    stfs f1, 0x110(r27)
    stfs f2, 0x114(r27)
    stfs f3, 0x118(r27)
    stfs f0, 0x11c(r27)
    stfs f1, 0x130(r27)
    stfs f2, 0x134(r27)
    stfs f3, 0x138(r27)
    stfs f0, 0x13c(r27)
    bl fn_8017FB70
    addi r3, r27, 0xa0
    li r4, 0x5
    li r5, 0x0
    bl fn_8017FB70
    b L_8005DE7C
    L_8005D984:
    cmplwi r23, 0x6
    bne L_8005DAAC
    cmplwi r30, 0xa
    bne L_8005DAAC
    li r0, 0x3
    mr r3, r27
    lfs f0, 0(r0)
    li r4, 0x0
    mtctr r0
    L_8005D9A8:
    stfs f1, 0x10(r3)
    addi r4, r4, 0x8
    stfs f2, 0x14(r3)
    stfs f3, 0x18(r3)
    stfs f0, 0x1c(r3)
    stfs f1, 0x30(r3)
    stfs f2, 0x34(r3)
    stfs f3, 0x38(r3)
    stfs f0, 0x3c(r3)
    stfs f1, 0x50(r3)
    stfs f2, 0x54(r3)
    stfs f3, 0x58(r3)
    stfs f0, 0x5c(r3)
    stfs f1, 0x70(r3)
    stfs f2, 0x74(r3)
    stfs f3, 0x78(r3)
    stfs f0, 0x7c(r3)
    stfs f1, 0x90(r3)
    stfs f2, 0x94(r3)
    stfs f3, 0x98(r3)
    stfs f0, 0x9c(r3)
    stfs f1, 0xb0(r3)
    stfs f2, 0xb4(r3)
    stfs f3, 0xb8(r3)
    stfs f0, 0xbc(r3)
    stfs f1, 0xd0(r3)
    stfs f2, 0xd4(r3)
    stfs f3, 0xd8(r3)
    stfs f0, 0xdc(r3)
    stfs f1, 0xf0(r3)
    stfs f2, 0xf4(r3)
    stfs f3, 0xf8(r3)
    stfs f0, 0xfc(r3)
    addi r3, r3, 0x100
    bdnz L_8005D9A8
    slwi r3, r4, 5
    subfic r0, r4, 0x1a
    add r3, r27, r3
    lfs f0, 0(r0)
    mtctr r0
    cmpwi r4, 0x1a
    bge L_8005DA68
    L_8005DA50:
    stfs f1, 0x10(r3)
    stfs f2, 0x14(r3)
    stfs f3, 0x18(r3)
    stfs f0, 0x1c(r3)
    addi r3, r3, 0x20
    bdnz L_8005DA50
    L_8005DA68:
    mr r3, r27
    li r4, 0x8
    li r5, 0x0
    bl fn_8017FB70
    addi r3, r27, 0x100
    li r4, 0x5
    li r5, 0x0
    bl fn_8017FB70
    addi r3, r27, 0x1a0
    li r4, 0x8
    li r5, 0x0
    bl fn_8017FB70
    addi r3, r27, 0x2a0
    li r4, 0x5
    li r5, 0x0
    bl fn_8017FB70
    b L_8005DE7C
    L_8005DAAC:
    lbz r0, 0x4(r26)
    cmplwi r0, 0x6
    bne L_8005DD10
    cmplwi r30, 0x2
    beq L_8005DBA8
    li r0, 0x7
    mr r3, r28
    lfs f0, 0(r0)
    li r4, 0x0
    mtctr r0
    L_8005DAD4:
    stfs f1, 0x10(r3)
    addi r4, r4, 0x8
    stfs f2, 0x14(r3)
    stfs f3, 0x18(r3)
    stfs f0, 0x1c(r3)
    stfs f1, 0x30(r3)
    stfs f2, 0x34(r3)
    stfs f3, 0x38(r3)
    stfs f0, 0x3c(r3)
    stfs f1, 0x50(r3)
    stfs f2, 0x54(r3)
    stfs f3, 0x58(r3)
    stfs f0, 0x5c(r3)
    stfs f1, 0x70(r3)
    stfs f2, 0x74(r3)
    stfs f3, 0x78(r3)
    stfs f0, 0x7c(r3)
    stfs f1, 0x90(r3)
    stfs f2, 0x94(r3)
    stfs f3, 0x98(r3)
    stfs f0, 0x9c(r3)
    stfs f1, 0xb0(r3)
    stfs f2, 0xb4(r3)
    stfs f3, 0xb8(r3)
    stfs f0, 0xbc(r3)
    stfs f1, 0xd0(r3)
    stfs f2, 0xd4(r3)
    stfs f3, 0xd8(r3)
    stfs f0, 0xdc(r3)
    stfs f1, 0xf0(r3)
    stfs f2, 0xf4(r3)
    stfs f3, 0xf8(r3)
    stfs f0, 0xfc(r3)
    addi r3, r3, 0x100
    bdnz L_8005DAD4
    slwi r3, r4, 5
    subfic r0, r4, 0x3a
    add r3, r28, r3
    lfs f0, 0(r0)
    mtctr r0
    cmpwi r4, 0x3a
    bge L_8005DB94
    L_8005DB7C:
    stfs f1, 0x10(r3)
    stfs f2, 0x14(r3)
    stfs f3, 0x18(r3)
    stfs f0, 0x1c(r3)
    addi r3, r3, 0x20
    bdnz L_8005DB7C
    L_8005DB94:
    mr r3, r28
    li r4, 0x3a
    li r5, 0x0
    bl fn_8017FB70
    b L_8005DE7C
    L_8005DBA8:
    li r0, 0x4
    mr r3, r28
    lfs f0, 0(r0)
    li r4, 0x0
    mtctr r0
    L_8005DBBC:
    stfs f1, 0x10(r3)
    addi r4, r4, 0x10
    stfs f2, 0x14(r3)
    stfs f3, 0x18(r3)
    stfs f0, 0x1c(r3)
    stfs f1, 0x30(r3)
    stfs f2, 0x34(r3)
    stfs f3, 0x38(r3)
    stfs f0, 0x3c(r3)
    stfs f1, 0x50(r3)
    stfs f2, 0x54(r3)
    stfs f3, 0x58(r3)
    stfs f0, 0x5c(r3)
    stfs f1, 0x70(r3)
    stfs f2, 0x74(r3)
    stfs f3, 0x78(r3)
    stfs f0, 0x7c(r3)
    stfs f1, 0x90(r3)
    stfs f2, 0x94(r3)
    stfs f3, 0x98(r3)
    stfs f0, 0x9c(r3)
    stfs f1, 0xb0(r3)
    stfs f2, 0xb4(r3)
    stfs f3, 0xb8(r3)
    stfs f0, 0xbc(r3)
    stfs f1, 0xd0(r3)
    stfs f2, 0xd4(r3)
    stfs f3, 0xd8(r3)
    stfs f0, 0xdc(r3)
    stfs f1, 0xf0(r3)
    stfs f2, 0xf4(r3)
    stfs f3, 0xf8(r3)
    stfs f0, 0xfc(r3)
    stfs f1, 0x110(r3)
    stfs f2, 0x114(r3)
    stfs f3, 0x118(r3)
    stfs f0, 0x11c(r3)
    stfs f1, 0x130(r3)
    stfs f2, 0x134(r3)
    stfs f3, 0x138(r3)
    stfs f0, 0x13c(r3)
    stfs f1, 0x150(r3)
    stfs f2, 0x154(r3)
    stfs f3, 0x158(r3)
    stfs f0, 0x15c(r3)
    stfs f1, 0x170(r3)
    stfs f2, 0x174(r3)
    stfs f3, 0x178(r3)
    stfs f0, 0x17c(r3)
    stfs f1, 0x190(r3)
    stfs f2, 0x194(r3)
    stfs f3, 0x198(r3)
    stfs f0, 0x19c(r3)
    stfs f1, 0x1b0(r3)
    stfs f2, 0x1b4(r3)
    stfs f3, 0x1b8(r3)
    stfs f0, 0x1bc(r3)
    stfs f1, 0x1d0(r3)
    stfs f2, 0x1d4(r3)
    stfs f3, 0x1d8(r3)
    stfs f0, 0x1dc(r3)
    stfs f1, 0x1f0(r3)
    stfs f2, 0x1f4(r3)
    stfs f3, 0x1f8(r3)
    stfs f0, 0x1fc(r3)
    addi r3, r3, 0x200
    bdnz L_8005DBBC
    slwi r3, r4, 5
    subfic r0, r4, 0x42
    add r3, r28, r3
    lfs f0, 0(r0)
    mtctr r0
    cmpwi r4, 0x42
    bge L_8005DCFC
    L_8005DCE4:
    stfs f1, 0x10(r3)
    stfs f2, 0x14(r3)
    stfs f3, 0x18(r3)
    stfs f0, 0x1c(r3)
    addi r3, r3, 0x20
    bdnz L_8005DCE4
    L_8005DCFC:
    mr r3, r28
    li r4, 0x42
    li r5, 0x0
    bl fn_8017FB70
    b L_8005DE7C
    L_8005DD10:
    cmplwi r0, 0x7
    bne L_8005DE7C
    li r0, 0x4
    mr r3, r29
    lfs f0, 0(r0)
    li r4, 0x0
    mtctr r0
    L_8005DD2C:
    stfs f1, 0x10(r3)
    addi r4, r4, 0x10
    stfs f2, 0x14(r3)
    stfs f3, 0x18(r3)
    stfs f0, 0x1c(r3)
    stfs f1, 0x30(r3)
    stfs f2, 0x34(r3)
    stfs f3, 0x38(r3)
    stfs f0, 0x3c(r3)
    stfs f1, 0x50(r3)
    stfs f2, 0x54(r3)
    stfs f3, 0x58(r3)
    stfs f0, 0x5c(r3)
    stfs f1, 0x70(r3)
    stfs f2, 0x74(r3)
    stfs f3, 0x78(r3)
    stfs f0, 0x7c(r3)
    stfs f1, 0x90(r3)
    stfs f2, 0x94(r3)
    stfs f3, 0x98(r3)
    stfs f0, 0x9c(r3)
    stfs f1, 0xb0(r3)
    stfs f2, 0xb4(r3)
    stfs f3, 0xb8(r3)
    stfs f0, 0xbc(r3)
    stfs f1, 0xd0(r3)
    stfs f2, 0xd4(r3)
    stfs f3, 0xd8(r3)
    stfs f0, 0xdc(r3)
    stfs f1, 0xf0(r3)
    stfs f2, 0xf4(r3)
    stfs f3, 0xf8(r3)
    stfs f0, 0xfc(r3)
    stfs f1, 0x110(r3)
    stfs f2, 0x114(r3)
    stfs f3, 0x118(r3)
    stfs f0, 0x11c(r3)
    stfs f1, 0x130(r3)
    stfs f2, 0x134(r3)
    stfs f3, 0x138(r3)
    stfs f0, 0x13c(r3)
    stfs f1, 0x150(r3)
    stfs f2, 0x154(r3)
    stfs f3, 0x158(r3)
    stfs f0, 0x15c(r3)
    stfs f1, 0x170(r3)
    stfs f2, 0x174(r3)
    stfs f3, 0x178(r3)
    stfs f0, 0x17c(r3)
    stfs f1, 0x190(r3)
    stfs f2, 0x194(r3)
    stfs f3, 0x198(r3)
    stfs f0, 0x19c(r3)
    stfs f1, 0x1b0(r3)
    stfs f2, 0x1b4(r3)
    stfs f3, 0x1b8(r3)
    stfs f0, 0x1bc(r3)
    stfs f1, 0x1d0(r3)
    stfs f2, 0x1d4(r3)
    stfs f3, 0x1d8(r3)
    stfs f0, 0x1dc(r3)
    stfs f1, 0x1f0(r3)
    stfs f2, 0x1f4(r3)
    stfs f3, 0x1f8(r3)
    stfs f0, 0x1fc(r3)
    addi r3, r3, 0x200
    bdnz L_8005DD2C
    slwi r3, r4, 5
    subfic r0, r4, 0x46
    add r3, r29, r3
    lfs f0, 0(r0)
    mtctr r0
    cmpwi r4, 0x46
    bge L_8005DE6C
    L_8005DE54:
    stfs f1, 0x10(r3)
    stfs f2, 0x14(r3)
    stfs f3, 0x18(r3)
    stfs f0, 0x1c(r3)
    addi r3, r3, 0x20
    bdnz L_8005DE54
    L_8005DE6C:
    mr r3, r29
    li r4, 0x46
    li r5, 0x0
    bl fn_8017FB70
    L_8005DE7C:
    lfs f1, 0x64(r1)
    b L_8005DEC4
    L_8005DE84:
    lwz r0, 0(r0)
    li r3, 0x1
    lhz r5, 0x48(r25)
    li r4, 0x0
    slw r0, r3, r0
    lfs f0, 0(r0)
    andc r0, r5, r0
    lfs f1, 0x64(r1)
    sth r0, 0x48(r25)
    lwz r0, 0(r0)
    add r3, r25, r0
    stb r4, 0x44(r3)
    lwz r0, 0(r0)
    slwi r0, r0, 2
    add r3, r25, r0
    stfs f0, 0x34(r3)
    L_8005DEC4:
    psq_l f31, 0x518(r1), 0, 0
    lfd f31, 0x510(r1)
    psq_l f30, 0x508(r1), 0, 0
    lfd f30, 0x500(r1)
    psq_l f29, 0x4f8(r1), 0, 0
    lfd f29, 0x4f0(r1)
    psq_l f28, 0x4e8(r1), 0, 0
    lfd f28, 0x4e0(r1)
    psq_l f27, 0x4d8(r1), 0, 0
    lfd f27, 0x4d0(r1)
    psq_l f26, 0x4c8(r1), 0, 0
    lfd f26, 0x4c0(r1)
    psq_l f25, 0x4b8(r1), 0, 0
    lfd f25, 0x4b0(r1)
    psq_l f24, 0x4a8(r1), 0, 0
    lfd f24, 0x4a0(r1)
    psq_l f23, 0x498(r1), 0, 0
    lfd f23, 0x490(r1)
    psq_l f22, 0x488(r1), 0, 0
    lfd f22, 0x480(r1)
    psq_l f21, 0x478(r1), 0, 0
    lfd f21, 0x470(r1)
    psq_l f20, 0x468(r1), 0, 0
    lfd f20, 0x460(r1)
    psq_l f19, 0x458(r1), 0, 0
    lfd f19, 0x450(r1)
    psq_l f18, 0x448(r1), 0, 0
    lfd f18, 0x440(r1)
    psq_l f17, 0x438(r1), 0, 0
    lfd f17, 0x430(r1)
    psq_l f16, 0x428(r1), 0, 0
    lfd f16, 0x420(r1)
    psq_l f15, 0x418(r1), 0, 0
    lfd f15, 0x410(r1)
    psq_l f14, 0x408(r1), 0, 0
    lfd f14, 0x400(r1)
    lmw r23, 0x3dc(r1)
    lwz r0, 0x524(r1)
    mtlr r0
    addi r1, r1, 0x520
    blr
}
