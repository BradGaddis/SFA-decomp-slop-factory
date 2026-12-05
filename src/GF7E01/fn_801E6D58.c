#include "types.h"

extern u8 GQR4[];
extern u8 lbl_80380860[];

asm void fn_801E6D58(void) {
    nofralloc
    stwu r1, -0x150(r1)
    stfd f31, 0x140(r1)
    psq_st f31, 0x148(r1), 0, 0
    stfd f30, 0x130(r1)
    psq_st f30, 0x138(r1), 0, 0
    stfd f29, 0x120(r1)
    psq_st f29, 0x128(r1), 0, 0
    stfd f28, 0x110(r1)
    psq_st f28, 0x118(r1), 0, 0
    stfd f27, 0x100(r1)
    psq_st f27, 0x108(r1), 0, 0
    stfd f26, 0xf0(r1)
    psq_st f26, 0xf8(r1), 0, 0
    stfd f25, 0xe0(r1)
    psq_st f25, 0xe8(r1), 0, 0
    stfd f24, 0xd0(r1)
    psq_st f24, 0xd8(r1), 0, 0
    stfd f23, 0xc0(r1)
    psq_st f23, 0xc8(r1), 0, 0
    stfd f22, 0xb0(r1)
    psq_st f22, 0xb8(r1), 0, 0
    stfd f21, 0xa0(r1)
    psq_st f21, 0xa8(r1), 0, 0
    stfd f20, 0x90(r1)
    psq_st f20, 0x98(r1), 0, 0
    stfd f19, 0x80(r1)
    psq_st f19, 0x88(r1), 0, 0
    stfd f18, 0x70(r1)
    psq_st f18, 0x78(r1), 0, 0
    stmw r15, 0x2c(r1)
    addi r12, r5, 0x1000
    addi r31, r5, 0x2000
    mfspr r0, GQR4
    li r7, 0x4
    lis r6, lbl_80380860@ha
    oris r7, r7, 0x4
    stw r0, lbl_80380860@l(r6)
    mtspr GQR4, r7
    lwz r16, 0xc(r3)
    lwz r7, 0x8(r4)
    li r0, 0x0
    srawi r8, r16, 2
    lwz r6, 0xc(r4)
    lwz r17, 0x0(r4)
    addze r4, r8
    stw r4, 0xc(r1)
    srawi r4, r7, 2
    addze r4, r4
    lwz r15, 0x10(r3)
    stw r4, 0x8(r1)
    subf r4, r16, r6
    srawi r4, r4, 2
    li r7, 0x0
    addze r9, r4
    lwz r10, 0x4(r3)
    lwz r11, 0x8(r3)
    srwi r8, r16, 2
    lwz r6, 0x0(r3)
    mr r3, r17
    stw r7, 0x10(r1)
    srwi r15, r15, 1
    addi r4, r17, 0x20
    slwi r9, r9, 4
    mulli r7, r8, 0xc
    slwi r26, r8, 2
    slwi r27, r8, 3
    stw r7, 0x18(r1)
    slwi r7, r15, 1
    stw r7, 0x14(r1)
    slwi r7, r15, 2
    stw r7, 0x1c(r1)
    slwi r7, r9, 2
    stw r7, 0x20(r1)
    b L_801E7288
    L_801E6E80:
    lwz r9, 0x14(r1)
    mr r7, r10
    mr r8, r11
    add r29, r9, r11
    add r30, r9, r10
    lwz r9, 0xc(r1)
    mtctr r9
    cmpwi r9, 0x0
    ble L_801E725C
    L_801E6EA4:
    lwz r16, 0x0(r6)
    lhz r9, 0x0(r7)
    lhz r22, 0x0(r8)
    dcbz r3, r0
    dcbz r4, r0
    rlwinm r19, r16, 20, 20, 27
    clrlslwi r25, r16, 24, 4
    rlwinm r17, r22, 28, 20, 27
    add r17, r31, r17
    rlwinm r15, r16, 12, 20, 27
    rlwinm r21, r16, 28, 20, 27
    add r16, r5, r15
    add r20, r5, r19
    clrlslwi r22, r22, 24, 4
    add r23, r31, r22
    rlwinm r18, r9, 28, 20, 27
    add r18, r12, r18
    clrlslwi r22, r9, 24, 4
    add r24, r12, r22
    add r28, r5, r25
    add r22, r5, r21
    lfs f6, 0x4(r16)
    lfs f7, 0x4(r20)
    lfs f12, 0x4(r17)
    ps_merge11 f1, f6, f7
    lfs f10, 0xc(r18)
    lfs f31, 0x8(r17)
    lfs f30, 0x8(r18)
    lfs f8, 0x4(r22)
    ps_add f27, f1, f12
    lfs f9, 0x4(r28)
    ps_add f31, f31, f30
    lfsx f0, r5, r15
    ps_add f23, f1, f10
    lfs f29, 0x8(r23)
    lfs f28, 0x8(r24)
    ps_add f25, f1, f31
    ps_merge11 f2, f8, f9
    lfs f13, 0x4(r23)
    ps_add f29, f29, f28
    lfs f11, 0xc(r24)
    ps_merge00 f19, f25, f23
    lfsx f3, r5, r19
    ps_merge10 f21, f0, f27
    lfsx f4, r5, r21
    ps_add f26, f2, f13
    lfsx f5, r5, r25
    ps_add f22, f2, f11
    ps_add f24, f2, f29
    ps_merge10 f20, f4, f26
    ps_merge11 f27, f3, f27
    ps_merge00 f18, f24, f22
    ps_merge11 f26, f5, f26
    ps_merge11 f23, f25, f23
    ps_merge11 f22, f24, f22
    psq_st f21, 0x0(r3), 0, 4
    psq_st f27, 0x2(r3), 0, 4
    psq_st f20, 0x4(r3), 0, 4
    psq_st f26, 0x6(r3), 0, 4
    psq_st f19, 0x0(r4), 0, 4
    psq_st f23, 0x2(r4), 0, 4
    psq_st f18, 0x4(r4), 0, 4
    psq_st f22, 0x6(r4), 0, 4
    extrwi r15, r9, 8, 16
    lfs f31, 0x8(r17)
    lwzx r16, r6, r26
    rlwinm r17, r16, 12, 20, 27
    add r9, r5, r17
    lfsx f0, r5, r17
    lfs f6, 0x4(r9)
    extrwi r9, r16, 8, 8
    slwi r18, r9, 4
    slwi r19, r15, 4
    add r9, r5, r18
    rlwinm r17, r16, 28, 20, 27
    lfs f7, 0x4(r9)
    clrlslwi r15, r16, 24, 4
    add r19, r12, r19
    add r16, r5, r17
    ps_merge11 f1, f6, f7
    add r9, r5, r15
    lfs f30, 0x8(r19)
    lfs f29, 0x8(r23)
    ps_add f31, f31, f30
    lfs f8, 0x4(r16)
    lfs f9, 0x4(r9)
    ps_add f27, f1, f12
    ps_add f29, f29, f28
    lfsx f3, r5, r18
    ps_merge11 f2, f8, f9
    lfsx f4, r5, r17
    ps_merge10 f21, f0, f27
    lfsx f5, r5, r15
    ps_add f25, f1, f31
    ps_add f26, f2, f13
    ps_add f23, f1, f10
    ps_add f24, f2, f29
    ps_add f22, f2, f11
    ps_merge10 f20, f4, f26
    ps_merge00 f19, f25, f23
    ps_merge00 f18, f24, f22
    ps_merge11 f27, f3, f27
    ps_merge11 f26, f5, f26
    ps_merge11 f23, f25, f23
    ps_merge11 f22, f24, f22
    psq_st f21, 0x8(r3), 0, 4
    psq_st f27, 0xa(r3), 0, 4
    psq_st f20, 0xc(r3), 0, 4
    psq_st f26, 0xe(r3), 0, 4
    psq_st f19, 0x8(r4), 0, 4
    psq_st f23, 0xa(r4), 0, 4
    psq_st f18, 0xc(r4), 0, 4
    psq_st f22, 0xe(r4), 0, 4
    add r6, r6, r27
    lwz r16, 0x0(r6)
    lhz r9, 0x0(r30)
    rlwinm r24, r16, 12, 20, 27
    rlwinm r20, r16, 20, 20, 27
    lhz r22, 0x0(r29)
    rlwinm r18, r16, 28, 20, 27
    rlwinm r15, r9, 28, 20, 27
    add r23, r5, r24
    add r21, r12, r15
    rlwinm r17, r22, 28, 20, 27
    add r28, r31, r17
    add r19, r5, r20
    add r17, r5, r18
    lfs f6, 0x4(r23)
    lfsx f0, r5, r24
    clrlwi r15, r9, 24
    lfs f12, 0x4(r28)
    clrlwi r23, r22, 24
    lfs f10, 0xc(r21)
    lfs f31, 0x8(r28)
    lfs f30, 0x8(r21)
    lfs f7, 0x4(r19)
    lfsx f3, r5, r20
    lfs f8, 0x4(r17)
    lfsx f4, r5, r18
    slwi r17, r23, 4
    ps_merge11 f1, f6, f7
    add r18, r31, r17
    clrlslwi r16, r16, 24, 4
    slwi r17, r15, 4
    ps_add f31, f31, f30
    add r17, r12, r17
    add r15, r5, r16
    lfs f29, 0x8(r18)
    lfs f9, 0x4(r15)
    ps_add f27, f1, f12
    lfs f28, 0x8(r17)
    ps_add f25, f1, f31
    ps_merge11 f2, f8, f9
    lfs f13, 0x4(r18)
    ps_add f29, f29, f28
    lfs f11, 0xc(r17)
    ps_merge10 f21, f0, f27
    ps_add f26, f2, f13
    ps_add f23, f1, f10
    lfsx f5, r5, r16
    ps_add f24, f2, f29
    ps_add f22, f2, f11
    ps_merge10 f20, f4, f26
    ps_merge00 f19, f25, f23
    ps_merge00 f18, f24, f22
    ps_merge11 f27, f3, f27
    ps_merge11 f26, f5, f26
    ps_merge11 f23, f25, f23
    ps_merge11 f22, f24, f22
    psq_st f21, 0x10(r3), 0, 4
    psq_st f27, 0x12(r3), 0, 4
    psq_st f20, 0x14(r3), 0, 4
    psq_st f26, 0x16(r3), 0, 4
    psq_st f19, 0x10(r4), 0, 4
    psq_st f23, 0x12(r4), 0, 4
    psq_st f18, 0x14(r4), 0, 4
    psq_st f22, 0x16(r4), 0, 4
    clrlslwi r15, r22, 24, 4
    add r18, r31, r15
    clrlslwi r9, r9, 24, 4
    lwzx r16, r6, r26
    add r17, r12, r9
    lfs f31, 0x8(r28)
    rlwinm r23, r16, 12, 20, 27
    rlwinm r21, r16, 20, 20, 27
    clrlslwi r15, r16, 24, 4
    rlwinm r19, r16, 28, 20, 27
    add r22, r5, r23
    add r20, r5, r21
    add r16, r5, r19
    add r9, r5, r15
    lfs f6, 0x4(r22)
    ps_add f31, f31, f30
    lfs f7, 0x4(r20)
    lfs f8, 0x4(r16)
    ps_merge11 f1, f6, f7
    lfs f9, 0x4(r9)
    lfs f29, 0x8(r18)
    lfs f28, 0x8(r17)
    ps_merge11 f2, f8, f9
    lfs f13, 0x4(r18)
    ps_add f29, f29, f28
    lfs f11, 0xc(r17)
    ps_add f27, f1, f12
    lfsx f0, r5, r23
    lfsx f3, r5, r21
    ps_add f26, f2, f13
    ps_merge10 f21, f0, f27
    lfsx f4, r5, r19
    ps_add f25, f1, f31
    lfsx f5, r5, r15
    ps_add f23, f1, f10
    ps_merge10 f20, f4, f26
    ps_add f24, f2, f29
    ps_add f22, f2, f11
    ps_merge00 f19, f25, f23
    ps_merge11 f27, f3, f27
    ps_merge00 f18, f24, f22
    ps_merge11 f26, f5, f26
    ps_merge11 f23, f25, f23
    ps_merge11 f22, f24, f22
    psq_st f21, 0x18(r3), 0, 4
    psq_st f27, 0x1a(r3), 0, 4
    psq_st f20, 0x1c(r3), 0, 4
    psq_st f26, 0x1e(r3), 0, 4
    psq_st f19, 0x18(r4), 0, 4
    psq_st f23, 0x1a(r4), 0, 4
    psq_st f18, 0x1c(r4), 0, 4
    psq_st f22, 0x1e(r4), 0, 4
    addi r6, r6, 0x4
    addi r4, r4, 0x40
    subf r6, r27, r6
    addi r7, r7, 0x2
    addi r30, r30, 0x2
    addi r8, r8, 0x2
    addi r29, r29, 0x2
    addi r3, r3, 0x40
    bdnz L_801E6EA4
    L_801E725C:
    lwz r7, 0x18(r1)
    add r6, r6, r7
    lwz r7, 0x1c(r1)
    add r10, r10, r7
    add r11, r11, r7
    lwz r7, 0x20(r1)
    add r3, r3, r7
    add r4, r4, r7
    lwz r7, 0x10(r1)
    addi r7, r7, 0x1
    stw r7, 0x10(r1)
    L_801E7288:
    lwz r8, 0x10(r1)
    lwz r7, 0x8(r1)
    cmpw r8, r7
    blt L_801E6E80
    lis r3, lbl_80380860@ha
    lwz r0, lbl_80380860@l(r3)
    mtspr GQR4, r0
    psq_l f31, 0x148(r1), 0, 0
    lfd f31, 0x140(r1)
    psq_l f30, 0x138(r1), 0, 0
    lfd f30, 0x130(r1)
    psq_l f29, 0x128(r1), 0, 0
    lfd f29, 0x120(r1)
    psq_l f28, 0x118(r1), 0, 0
    lfd f28, 0x110(r1)
    psq_l f27, 0x108(r1), 0, 0
    lfd f27, 0x100(r1)
    psq_l f26, 0xf8(r1), 0, 0
    lfd f26, 0xf0(r1)
    psq_l f25, 0xe8(r1), 0, 0
    lfd f25, 0xe0(r1)
    psq_l f24, 0xd8(r1), 0, 0
    lfd f24, 0xd0(r1)
    psq_l f23, 0xc8(r1), 0, 0
    lfd f23, 0xc0(r1)
    psq_l f22, 0xb8(r1), 0, 0
    lfd f22, 0xb0(r1)
    psq_l f21, 0xa8(r1), 0, 0
    lfd f21, 0xa0(r1)
    psq_l f20, 0x98(r1), 0, 0
    lfd f20, 0x90(r1)
    psq_l f19, 0x88(r1), 0, 0
    lfd f19, 0x80(r1)
    psq_l f18, 0x78(r1), 0, 0
    lfd f18, 0x70(r1)
    lmw r15, 0x2c(r1)
    addi r1, r1, 0x150
    blr
}
