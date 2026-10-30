#include "types.h"

extern void fn_16_384();
extern void fn_80020510();
extern void fn_80040C8C();
extern void fn_80061F84();
extern void fn_8015E8A8();
extern void fn_8015EFD0();
extern void fn_8015F068();
extern u8 lbl_16_data_0[];
extern u8 lbl_16_rodata_234[];
extern u8 lbl_16_rodata_23C[];
extern u8 lbl_16_rodata_264[];
extern u8 lbl_16_rodata_268[];
extern u8 lbl_16_rodata_26C[];

asm void fn_16_3D4(void) {
    nofralloc
    stwu r1, -0x140(r1)
    mflr r0
    stw r0, 0x144(r1)
    stfd f31, 0x130(r1)
    psq_st f31, 0x138(r1), 0, 0
    stfd f30, 0x120(r1)
    psq_st f30, 0x128(r1), 0, 0
    stfd f29, 0x110(r1)
    psq_st f29, 0x118(r1), 0, 0
    stfd f28, 0x100(r1)
    psq_st f28, 0x108(r1), 0, 0
    stfd f27, 0xf0(r1)
    psq_st f27, 0xf8(r1), 0, 0
    stfd f26, 0xe0(r1)
    psq_st f26, 0xe8(r1), 0, 0
    stmw r20, 0xb0(r1)
    lis r4, lbl_16_rodata_23C@ha
    lis r5, lbl_16_data_0@ha
    mr r20, r3
    lfs f1, lbl_16_rodata_23C@l(r4)
    addi r30, r5, lbl_16_data_0@l
    li r5, 0x1
    addi r3, r20, 0x110
    addi r4, r30, 0x4a0
    bl fn_80040C8C
    lis r3, fn_16_384@ha
    lis r4, lbl_16_rodata_268@ha
    addi r0, r3, fn_16_384@l
    li r28, 0x0
    stw r0, 0x20(r20)
    addi r5, r4, lbl_16_rodata_268@l
    lis r3, lbl_16_rodata_264@ha
    lis r4, lbl_16_rodata_234@ha
    stw r28, 0x24(r20)
    addi r6, r3, lbl_16_rodata_264@l
    lis r3, lbl_16_rodata_23C@ha
    addi r21, r4, lbl_16_rodata_234@l
    lwz r26, 0x84(r20)
    lis r4, lbl_16_rodata_26C@ha
    lwz r25, 0x88(r20)
    addi r31, r4, lbl_16_rodata_26C@l
    lwz r27, 0x80(r20)
    lfs f3, 0x0(r26)
    lfs f0, 0x0(r6)
    stfs f3, 0x20(r1)
    lfs f26, 0x0(r5)
    lfs f2, 0x4(r26)
    lfs f28, lbl_16_rodata_23C@l(r3)
    stfs f2, 0x24(r1)
    lfs f1, 0x8(r26)
    stfs f2, 0x30(r1)
    stfs f1, 0x28(r1)
    stfs f0, 0x24(r1)
    stfs f3, 0x2c(r1)
    stfs f1, 0x34(r1)
    stfs f26, 0x30(r1)
    L_000004B4:
    lbz r0, 0x0(r21)
    lwz r4, 0x4(r25)
    lwz r3, 0x4c4(r30)
    slwi r0, r0, 13
    subf r3, r4, r3
    add r29, r3, r0
    mr r3, r29
    bl fn_8015F068
    lfs f0, 0x0(r26)
    mr r3, r29
    lfs f2, 0x4c0(r30)
    stfs f26, 0x3c(r1)
    fnmsubs f0, f2, f1, f0
    stfs f0, 0x38(r1)
    bl fn_8015EFD0
    lfs f2, 0x4c0(r30)
    addi r3, r1, 0x8
    lfs f0, 0x8(r26)
    addi r4, r1, 0x38
    addi r5, r1, 0x2c
    fmadds f0, f2, f1, f0
    stfs f0, 0x40(r1)
    bl fn_8015E8A8
    addi r3, r1, 0x8
    mr r4, r3
    bl fn_80020510
    fmr f2, f1
    lfs f1, 0x0(r31)
    mr r6, r27
    addi r3, r1, 0x2c
    addi r4, r1, 0x8
    addi r5, r1, 0x44
    li r7, 0x10
    bl fn_80061F84
    fmr f27, f1
    addi r3, r1, 0x14
    addi r4, r1, 0x38
    addi r5, r1, 0x20
    bl fn_8015E8A8
    addi r3, r1, 0x14
    mr r4, r3
    bl fn_80020510
    fmr f2, f1
    lfs f1, 0x0(r31)
    mr r6, r27
    addi r3, r1, 0x20
    addi r4, r1, 0x14
    addi r5, r1, 0x78
    li r7, 0x10
    bl fn_80061F84
    fcmpo cr0, f1, f28
    mfcr r0
    fcmpo cr0, f27, f28
    extrwi r3, r0, 1, 1
    mfcr r0
    extrwi r0, r0, 1, 1
    add. r0, r3, r0
    beq L_000005A4
    cmpwi r28, 0x7
    bne L_000005C4
    L_000005A4:
    lwz r0, 0x4cc(r30)
    lfs f31, 0x38(r1)
    lfs f30, 0x3c(r1)
    subf r23, r29, r0
    lfs f29, 0x40(r1)
    lwz r24, 0x4c8(r30)
    lwz r22, 0x4d0(r30)
    b L_000005D4
    L_000005C4:
    addi r28, r28, 0x1
    addi r21, r21, 0x1
    cmpwi r28, 0x8
    blt L_000004B4
    L_000005D4:
    stfs f31, 0x40(r20)
    stfs f30, 0x44(r20)
    stfs f29, 0x48(r20)
    stw r24, 0x50(r20)
    stw r23, 0x54(r20)
    stw r22, 0x58(r20)
    lfs f0, 0x128(r20)
    stfs f0, 0x5c(r20)
    lfs f0, 0x12c(r20)
    stfs f0, 0x60(r20)
    psq_l f31, 0x138(r1), 0, 0
    lfd f31, 0x130(r1)
    psq_l f30, 0x128(r1), 0, 0
    lfd f30, 0x120(r1)
    psq_l f29, 0x118(r1), 0, 0
    lfd f29, 0x110(r1)
    psq_l f28, 0x108(r1), 0, 0
    lfd f28, 0x100(r1)
    psq_l f27, 0xf8(r1), 0, 0
    lfd f27, 0xf0(r1)
    psq_l f26, 0xe8(r1), 0, 0
    lfd f26, 0xe0(r1)
    lmw r20, 0xb0(r1)
    lwz r0, 0x144(r1)
    mtlr r0
    addi r1, r1, 0x140
    blr
}
