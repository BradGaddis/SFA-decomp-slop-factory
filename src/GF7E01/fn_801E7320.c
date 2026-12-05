#include "types.h"

extern u8 GQR4[];
extern u8 lbl_8021BFC8[];
extern u8 lbl_80380860[];

asm void fn_801E7320(void) {
    nofralloc
    stwu r1, -0x120(r1)
    stfd f31, 0x110(r1)
    psq_st f31, 0x118(r1), 0, 0
    stfd f30, 0x100(r1)
    psq_st f30, 0x108(r1), 0, 0
    stfd f29, 0xf0(r1)
    psq_st f29, 0xf8(r1), 0, 0
    stfd f28, 0xe0(r1)
    psq_st f28, 0xe8(r1), 0, 0
    stfd f27, 0xd0(r1)
    psq_st f27, 0xd8(r1), 0, 0
    stfd f26, 0xc0(r1)
    psq_st f26, 0xc8(r1), 0, 0
    stfd f25, 0xb0(r1)
    psq_st f25, 0xb8(r1), 0, 0
    stfd f24, 0xa0(r1)
    psq_st f24, 0xa8(r1), 0, 0
    stfd f23, 0x90(r1)
    psq_st f23, 0x98(r1), 0, 0
    stfd f22, 0x80(r1)
    psq_st f22, 0x88(r1), 0, 0
    stfd f21, 0x70(r1)
    psq_st f21, 0x78(r1), 0, 0
    stmw r15, 0x2c(r1)
    lis r6, lbl_80380860@ha
    lis r5, lbl_8021BFC8@ha
    addi r0, r6, lbl_80380860@l
    lfs f21, lbl_8021BFC8@l(r5)
    stw r0, 0x10(r1)
    mfspr r0, GQR4
    li r6, 0x4
    lwz r5, 0x10(r1)
    oris r6, r6, 0x4
    stw r0, 0x0(r5)
    mtspr GQR4, r6
    lwz r7, 0xc(r3)
    li r29, 0x0
    lwz r6, 0x8(r4)
    li r22, 0x0
    srawi r0, r7, 2
    lwz r5, 0xc(r4)
    addze r0, r0
    lwz r9, 0x0(r4)
    stw r0, 0xc(r1)
    srawi r0, r6, 2
    addze r0, r0
    subf r4, r7, r5
    stw r0, 0x8(r1)
    srawi r0, r4, 2
    lwz r4, 0x10(r3)
    addze r0, r0
    lwz r21, 0x4(r3)
    mr r31, r9
    lwz r20, 0x8(r3)
    srwi r8, r7, 2
    lwz r28, 0x0(r3)
    srwi r10, r4, 1
    addi r30, r9, 0x20
    slwi r12, r0, 4
    lwz r3, 0x10(r1)
    mulli r0, r8, 0xc
    slwi r4, r8, 2
    addi r11, r3, 0x1020
    addi r9, r3, 0x4
    addi r7, r3, 0x804
    stw r0, 0x14(r1)
    addi r6, r3, 0x404
    addi r5, r3, 0xc04
    slwi r3, r8, 3
    slwi r8, r10, 2
    slwi r0, r10, 1
    stw r8, 0x18(r1)
    slwi r8, r12, 2
    stw r8, 0x1c(r1)
    b L_801E77AC
    L_801E744C:
    lwz r8, 0xc(r1)
    mr r27, r21
    mr r26, r20
    add r18, r0, r20
    add r19, r0, r21
    mtctr r8
    cmpwi r8, 0x0
    ble L_801E7788
    L_801E746C:
    lwz r25, 0x0(r28)
    lhz r24, 0x0(r27)
    lhz r23, 0x0(r26)
    dcbz r31, r29
    dcbz r30, r29
    rlwinm r12, r25, 10, 22, 29
    rlwinm r10, r23, 26, 22, 29
    rlwinm r8, r24, 26, 22, 29
    clrlslwi r23, r23, 24, 2
    clrlslwi r17, r24, 24, 2
    rlwinm r15, r25, 18, 22, 29
    rlwinm r16, r25, 26, 22, 29
    clrlslwi r25, r25, 24, 2
    lfsx f0, r11, r12
    lfsx f3, r11, r15
    lfsx f8, r9, r10
    ps_merge11 f1, f0, f3
    lfsx f6, r7, r8
    lfsx f10, r6, r10
    lfsx f11, r5, r8
    ps_add f31, f1, f8
    lfsx f4, r11, r16
    lfsx f5, r11, r25
    ps_add f10, f10, f11
    lfsx f12, r6, r23
    ps_add f27, f1, f6
    lfsx f13, r5, r17
    ps_add f29, f1, f10
    ps_merge10 f25, f21, f31
    lfsx f9, r9, r23
    ps_merge11 f2, f4, f5
    lfsx f7, r7, r17
    ps_add f12, f12, f13
    ps_merge00 f23, f29, f27
    ps_add f30, f2, f9
    ps_add f28, f2, f12
    ps_add f26, f2, f7
    ps_merge10 f24, f21, f30
    ps_merge11 f31, f21, f31
    ps_merge00 f22, f28, f26
    ps_merge11 f30, f21, f30
    ps_merge11 f27, f29, f27
    ps_merge11 f26, f28, f26
    psq_st f25, 0x0(r31), 0, 4
    psq_st f31, 0x2(r31), 0, 4
    psq_st f24, 0x4(r31), 0, 4
    psq_st f30, 0x6(r31), 0, 4
    psq_st f23, 0x0(r30), 0, 4
    psq_st f27, 0x2(r30), 0, 4
    psq_st f22, 0x4(r30), 0, 4
    psq_st f26, 0x6(r30), 0, 4
    clrlwi r16, r24, 24
    lwzx r25, r28, r4
    lfsx f8, r9, r10
    rlwinm r15, r25, 10, 22, 29
    rlwinm r12, r25, 18, 22, 29
    lfsx f10, r6, r10
    extrwi r10, r25, 8, 16
    lfsx f0, r11, r15
    lfsx f6, r7, r8
    lfsx f11, r5, r8
    lfsx f3, r11, r12
    ps_merge11 f1, f0, f3
    slwi r12, r10, 2
    slwi r10, r16, 2
    clrlslwi r8, r25, 24, 2
    lfsx f4, r11, r12
    ps_add f10, f10, f11
    lfsx f5, r11, r8
    ps_add f31, f1, f8
    lfsx f12, r6, r23
    ps_add f29, f1, f10
    lfsx f13, r5, r10
    ps_add f27, f1, f6
    ps_merge10 f25, f21, f31
    ps_merge11 f2, f4, f5
    lfsx f9, r9, r23
    ps_add f12, f12, f13
    lfsx f7, r7, r10
    ps_merge00 f23, f29, f27
    ps_add f30, f2, f9
    ps_add f28, f2, f12
    ps_add f26, f2, f7
    ps_merge10 f24, f21, f30
    ps_merge11 f31, f21, f31
    ps_merge00 f22, f28, f26
    ps_merge11 f30, f21, f30
    ps_merge11 f27, f29, f27
    ps_merge11 f26, f28, f26
    psq_st f25, 0x8(r31), 0, 4
    psq_st f31, 0xa(r31), 0, 4
    psq_st f24, 0xc(r31), 0, 4
    psq_st f30, 0xe(r31), 0, 4
    psq_st f23, 0x8(r30), 0, 4
    psq_st f27, 0xa(r30), 0, 4
    psq_st f22, 0xc(r30), 0, 4
    psq_st f26, 0xe(r30), 0, 4
    add r28, r28, r3
    lwz r25, 0x0(r28)
    lhz r24, 0x0(r19)
    lhz r23, 0x0(r18)
    rlwinm r17, r25, 10, 22, 29
    rlwinm r12, r24, 26, 22, 29
    clrlslwi r8, r24, 24, 2
    rlwinm r24, r23, 26, 22, 29
    clrlslwi r10, r23, 24, 2
    rlwinm r23, r25, 18, 22, 29
    rlwinm r16, r25, 26, 22, 29
    clrlslwi r15, r25, 24, 2
    lfsx f0, r11, r17
    lfsx f3, r11, r23
    lfsx f8, r9, r24
    ps_merge11 f1, f0, f3
    lfsx f6, r7, r12
    lfsx f10, r6, r24
    lfsx f11, r5, r12
    ps_add f31, f1, f8
    lfsx f4, r11, r16
    lfsx f5, r11, r15
    ps_add f10, f10, f11
    lfsx f12, r6, r10
    ps_add f27, f1, f6
    lfsx f13, r5, r8
    ps_add f29, f1, f10
    ps_merge10 f25, f21, f31
    lfsx f9, r9, r10
    ps_merge11 f2, f4, f5
    lfsx f7, r7, r8
    ps_add f12, f12, f13
    ps_merge00 f23, f29, f27
    ps_add f30, f2, f9
    ps_add f28, f2, f12
    ps_add f26, f2, f7
    ps_merge10 f24, f21, f30
    ps_merge11 f31, f21, f31
    ps_merge00 f22, f28, f26
    ps_merge11 f30, f21, f30
    ps_merge11 f27, f29, f27
    ps_merge11 f26, f28, f26
    psq_st f25, 0x10(r31), 0, 4
    psq_st f31, 0x12(r31), 0, 4
    psq_st f24, 0x14(r31), 0, 4
    psq_st f30, 0x16(r31), 0, 4
    psq_st f23, 0x10(r30), 0, 4
    psq_st f27, 0x12(r30), 0, 4
    psq_st f22, 0x14(r30), 0, 4
    psq_st f26, 0x16(r30), 0, 4
    lwzx r25, r28, r4
    lfsx f8, r9, r24
    rlwinm r16, r25, 10, 22, 29
    rlwinm r15, r25, 18, 22, 29
    lfsx f0, r11, r16
    rlwinm r16, r25, 26, 22, 29
    lfsx f3, r11, r15
    clrlslwi r15, r25, 24, 2
    lfsx f10, r6, r24
    ps_merge11 f1, f0, f3
    lfsx f11, r5, r12
    lfsx f4, r11, r16
    lfsx f5, r11, r15
    ps_add f10, f10, f11
    ps_add f31, f1, f8
    lfsx f6, r7, r12
    ps_merge11 f2, f4, f5
    lfsx f9, r9, r10
    ps_add f29, f1, f10
    lfsx f7, r7, r8
    ps_add f27, f1, f6
    lfsx f12, r6, r10
    lfsx f13, r5, r8
    ps_add f30, f2, f9
    ps_merge10 f25, f21, f31
    ps_add f12, f12, f13
    ps_merge10 f24, f21, f30
    ps_merge00 f23, f29, f27
    ps_add f28, f2, f12
    ps_add f26, f2, f7
    ps_merge11 f31, f21, f31
    ps_merge11 f30, f21, f30
    ps_merge00 f22, f28, f26
    ps_merge11 f27, f29, f27
    ps_merge11 f26, f28, f26
    psq_st f25, 0x18(r31), 0, 4
    psq_st f31, 0x1a(r31), 0, 4
    psq_st f24, 0x1c(r31), 0, 4
    psq_st f30, 0x1e(r31), 0, 4
    psq_st f23, 0x18(r30), 0, 4
    psq_st f27, 0x1a(r30), 0, 4
    psq_st f22, 0x1c(r30), 0, 4
    psq_st f26, 0x1e(r30), 0, 4
    addi r28, r28, 0x4
    subf r28, r3, r28
    addi r31, r31, 0x40
    addi r30, r30, 0x40
    addi r27, r27, 0x2
    addi r19, r19, 0x2
    addi r26, r26, 0x2
    addi r18, r18, 0x2
    bdnz L_801E746C
    L_801E7788:
    lwz r8, 0x14(r1)
    addi r22, r22, 0x1
    add r28, r28, r8
    lwz r8, 0x18(r1)
    add r21, r21, r8
    add r20, r20, r8
    lwz r8, 0x1c(r1)
    add r31, r31, r8
    add r30, r30, r8
    L_801E77AC:
    lwz r8, 0x8(r1)
    cmpw r22, r8
    blt L_801E744C
    lwz r3, 0x10(r1)
    lwz r0, 0x0(r3)
    mtspr GQR4, r0
    psq_l f31, 0x118(r1), 0, 0
    lfd f31, 0x110(r1)
    psq_l f30, 0x108(r1), 0, 0
    lfd f30, 0x100(r1)
    psq_l f29, 0xf8(r1), 0, 0
    lfd f29, 0xf0(r1)
    psq_l f28, 0xe8(r1), 0, 0
    lfd f28, 0xe0(r1)
    psq_l f27, 0xd8(r1), 0, 0
    lfd f27, 0xd0(r1)
    psq_l f26, 0xc8(r1), 0, 0
    lfd f26, 0xc0(r1)
    psq_l f25, 0xb8(r1), 0, 0
    lfd f25, 0xb0(r1)
    psq_l f24, 0xa8(r1), 0, 0
    lfd f24, 0xa0(r1)
    psq_l f23, 0x98(r1), 0, 0
    lfd f23, 0x90(r1)
    psq_l f22, 0x88(r1), 0, 0
    lfd f22, 0x80(r1)
    psq_l f21, 0x78(r1), 0, 0
    lfd f21, 0x70(r1)
    lmw r15, 0x2c(r1)
    addi r1, r1, 0x120
    blr
}
