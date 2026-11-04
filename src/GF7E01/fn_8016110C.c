#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 s10y_d_lbl_8038AC48[];
extern u8 s10y_d_lbl_8038AC4C[];
extern void DCFlushRange(void);
extern void fn_8015FFD4(void);
extern void fn_80160030(void);
extern void memcpy(void);

asm void fn_8016110C(void) {
    nofralloc
    stwu r1, -0x1f0(r1)
    mflr r0
    stw r0, 0x1f4(r1)
    stfd f31, 0x1e0(r1)
    psq_st f31, 0x1e8(r1), 0, 0
    stfd f30, 0x1d0(r1)
    psq_st f30, 0x1d8(r1), 0, 0
    stfd f29, 0x1c0(r1)
    psq_st f29, 0x1c8(r1), 0, 0
    stfd f28, 0x1b0(r1)
    psq_st f28, 0x1b8(r1), 0, 0
    stfd f27, 0x1a0(r1)
    psq_st f27, 0x1a8(r1), 0, 0
    stfd f26, 0x190(r1)
    psq_st f26, 0x198(r1), 0, 0
    stfd f25, 0x180(r1)
    psq_st f25, 0x188(r1), 0, 0
    stfd f24, 0x170(r1)
    psq_st f24, 0x178(r1), 0, 0
    stfd f23, 0x160(r1)
    psq_st f23, 0x168(r1), 0, 0
    stfd f22, 0x150(r1)
    psq_st f22, 0x158(r1), 0, 0
    stfd f21, 0x140(r1)
    psq_st f21, 0x148(r1), 0, 0
    stfd f20, 0x130(r1)
    psq_st f20, 0x138(r1), 0, 0
    stfd f19, 0x120(r1)
    psq_st f19, 0x128(r1), 0, 0
    stfd f18, 0x110(r1)
    psq_st f18, 0x118(r1), 0, 0
    stfd f17, 0x100(r1)
    psq_st f17, 0x108(r1), 0, 0
    stfd f16, 0xf0(r1)
    psq_st f16, 0xf8(r1), 0, 0
    stfd f15, 0xe0(r1)
    psq_st f15, 0xe8(r1), 0, 0
    stfd f14, 0xd0(r1)
    psq_st f14, 0xd8(r1), 0, 0
    stmw r23, 0xac(r1)
    mr r31, r3
    lwz r3, 0x24(r3)
    cmplwi r3, 0x0
    beq L_80161FD4
    lhz r0, 0x64(r31)
    lwz r4, 0x210(r3)
    mulli r0, r0, 0x3
    lwz r5, 0x218(r3)
    lwz r3, 0x60(r31)
    lfs f1, s10y_d_lbl_8038AC48@l(r0)
    mtctr r0
    cmpwi r0, 0x0
    beq L_801611FC
    L_801611E0:
    lfs f0, 0x0(r3)
    fabs f0, f0
    fcmpo cr0, f1, f0
    bge L_801611F4
    frsp f1, f0
    L_801611F4:
    addi r3, r3, 0x4
    bdnz L_801611E0
    L_801611FC:
    lfs f0, s10y_d_lbl_8038AC4C@l(r0)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    beq L_80161FD4
    lwz r3, 0x24(r31)
    li r6, 0x1
    li r0, 0x0
    lfs f0, s10y_d_lbl_8038AC48@l(r0)
    stb r6, 0xa(r3)
    li r30, 0x0
    stb r0, 0x18(r31)
    lhz r7, 0x64(r31)
    b L_801614A8
    L_80161230:
    lfs f1, 0x4(r4)
    fcmpu cr0, f0, f1
    bne L_80161298
    subic. r6, r7, 0x1
    addi r9, r5, 0x8
    addi r10, r4, 0x10
    lhz r8, 0x0(r5)
    lfs f2, s10y_d_lbl_8038AC48@l(r0)
    li r3, 0x1
    mtctr r6
    beq L_80161290
    L_8016125C:
    cmpwi r3, 0xff
    bge L_80161290
    lfs f1, 0x4(r10)
    fcmpu cr0, f2, f1
    bne L_80161290
    lhz r0, 0x0(r9)
    cmpw r0, r8
    bne L_80161290
    addi r3, r3, 0x1
    subi r6, r6, 0x1
    addi r9, r9, 0x8
    addi r10, r10, 0x10
    bdnz L_8016125C
    L_80161290:
    addi r30, r30, 0x3
    b L_80161494
    L_80161298:
    lfs f1, 0x8(r4)
    fcmpu cr0, f0, f1
    bne L_80161324
    subic. r8, r7, 0x1
    addi r9, r5, 0x8
    addi r10, r4, 0x10
    lhz r6, 0x0(r5)
    lhz r11, 0x2(r5)
    li r3, 0x1
    lfs f2, s10y_d_lbl_8038AC48@l(r0)
    mtctr r8
    beq L_80161314
    L_801612C8:
    cmpwi r3, 0xff
    bge L_80161314
    lfs f1, 0x4(r10)
    fcmpu cr0, f2, f1
    beq L_80161314
    lfs f1, 0x8(r10)
    fcmpu cr0, f2, f1
    bne L_80161314
    lhz r0, 0x0(r9)
    cmpw r0, r6
    bne L_80161314
    lhz r0, 0x2(r9)
    cmpw r0, r11
    bne L_80161314
    addi r3, r3, 0x1
    subi r8, r8, 0x1
    addi r9, r9, 0x8
    addi r10, r10, 0x10
    bdnz L_801612C8
    L_80161314:
    slwi r0, r3, 1
    add r30, r0, r30
    addi r30, r30, 0x4
    b L_80161494
    L_80161324:
    lfs f1, 0xc(r4)
    fcmpu cr0, f0, f1
    bne L_801613DC
    subic. r9, r7, 0x1
    addi r10, r5, 0x8
    addi r11, r4, 0x10
    lhz r8, 0x0(r5)
    lhz r6, 0x2(r5)
    li r3, 0x1
    lhz r12, 0x4(r5)
    lfs f2, s10y_d_lbl_8038AC48@l(r0)
    mtctr r9
    beq L_801613BC
    L_80161358:
    cmpwi r3, 0xff
    bge L_801613BC
    lfs f1, 0x4(r11)
    fcmpu cr0, f2, f1
    beq L_801613BC
    lfs f1, 0x8(r11)
    fcmpu cr0, f2, f1
    beq L_801613BC
    lfs f1, 0xc(r11)
    fcmpu cr0, f2, f1
    bne L_801613BC
    lhz r0, 0x0(r10)
    cmpw r0, r8
    bne L_801613BC
    lhz r0, 0x2(r10)
    cmpw r0, r6
    bne L_801613BC
    lhz r0, 0x4(r10)
    cmpw r0, r12
    bne L_801613BC
    addi r3, r3, 0x1
    subi r9, r9, 0x1
    addi r10, r10, 0x8
    addi r11, r11, 0x10
    bdnz L_80161358
    L_801613BC:
    cmpwi r3, 0x1
    li r0, 0x2
    beq L_801613CC
    mr r0, r3
    L_801613CC:
    mulli r0, r0, 0x3
    add r30, r0, r30
    addi r30, r30, 0x5
    b L_80161494
    L_801613DC:
    subic. r10, r7, 0x1
    addi r11, r5, 0x8
    addi r12, r4, 0x10
    lhz r9, 0x0(r5)
    lhz r8, 0x2(r5)
    li r3, 0x1
    lhz r6, 0x4(r5)
    lhz r23, 0x6(r5)
    lfs f2, s10y_d_lbl_8038AC48@l(r0)
    mtctr r10
    beq L_80161478
    L_80161408:
    cmpwi r3, 0xff
    bge L_80161478
    lfs f1, 0x4(r12)
    fcmpu cr0, f2, f1
    beq L_80161478
    lfs f1, 0x8(r12)
    fcmpu cr0, f2, f1
    beq L_80161478
    lfs f1, 0xc(r12)
    fcmpu cr0, f2, f1
    beq L_80161478
    lhz r0, 0x0(r11)
    cmpw r0, r9
    bne L_80161478
    lhz r0, 0x2(r11)
    cmpw r0, r8
    bne L_80161478
    lhz r0, 0x4(r11)
    cmpw r0, r6
    bne L_80161478
    lhz r0, 0x6(r11)
    cmpw r0, r23
    bne L_80161478
    addi r3, r3, 0x1
    subi r10, r10, 0x1
    addi r11, r11, 0x8
    addi r12, r12, 0x10
    bdnz L_80161408
    L_80161478:
    cmpwi r3, 0x1
    li r0, 0x2
    beq L_80161488
    mr r0, r3
    L_80161488:
    slwi r0, r0, 2
    add r30, r0, r30
    addi r30, r30, 0x6
    L_80161494:
    slwi r6, r3, 3
    slwi r0, r3, 4
    subf r7, r3, r7
    add r5, r5, r6
    add r4, r4, r0
    L_801614A8:
    cmpwi r7, 0x0
    bne L_80161230
    lis r3, 0x804
    addi r0, r3, 0x804
    mtspr 914, r0
    lis r3, 0xa07
    addi r0, r3, 0xa07
    mtspr 917, r0
    lhz r0, 0x64(r31)
    addi r3, r30, 0x1
    mulli r0, r0, 0x6
    slwi r29, r0, 1
    bl fn_8015FFD4
    lhz r0, 0x6c(r31)
    mr r28, r3
    lwz r5, 0x60(r31)
    mr r9, r28
    cmplwi r0, 0x0
    mr r10, r5
    beq L_80161500
    lwz r8, 0x68(r31)
    b L_80161504
    L_80161500:
    mr r8, r5
    L_80161504:
    lwz r4, 0x24(r31)
    lhz r6, 0x64(r31)
    lwz r3, 0x210(r4)
    lwz r4, 0x218(r4)
    lfs f0, s10y_d_lbl_8038AC48@l(r0)
    b L_80161F64
    L_8016151C:
    lfs f1, 0x4(r3)
    fcmpu cr0, f0, f1
    bne L_80161758
    subic. r7, r6, 0x1
    addi r24, r4, 0x8
    addi r23, r3, 0x10
    lhz r11, 0x0(r4)
    lfs f2, s10y_d_lbl_8038AC48@l(r0)
    li r12, 0x1
    mtctr r7
    beq L_8016157C
    L_80161548:
    cmpwi r12, 0xff
    bge L_8016157C
    lfs f1, 0x4(r23)
    fcmpu cr0, f2, f1
    bne L_8016157C
    lhz r0, 0x0(r24)
    cmpw r0, r11
    bne L_8016157C
    addi r12, r12, 0x1
    subi r7, r7, 0x1
    addi r24, r24, 0x8
    addi r23, r23, 0x10
    bdnz L_80161548
    L_8016157C:
    li r0, 0x1
    cmpwi r12, 0x0
    stb r0, 0x0(r9)
    mr r7, r12
    stb r12, 0x1(r9)
    stb r11, 0x2(r9)
    addi r9, r9, 0x3
    ble L_80161744
    srwi. r0, r12, 1
    mtctr r0
    beq L_801616B4
    L_801615A8:
    lfs f1, 0x9c(r1)
    lfs f1, 0x0(r5)
    stfs f1, 0x9c(r1)
    frsp f1, f1
    psq_st f1, 0x74(r1), 1, 5
    lfs f1, 0x98(r1)
    lha r0, 0x74(r1)
    sth r0, 0x0(r10)
    lfs f1, 0x4(r5)
    stfs f1, 0x98(r1)
    frsp f1, f1
    psq_st f1, 0x70(r1), 1, 5
    lha r0, 0x70(r1)
    sth r0, 0x2(r10)
    lfs f31, 0x8(r5)
    psq_st f31, 0x6c(r1), 1, 5
    lha r0, 0x6c(r1)
    sth r0, 0x4(r10)
    lfs f30, 0x0(r8)
    psq_st f30, 0x68(r1), 1, 5
    lha r0, 0x68(r1)
    sth r0, 0x6(r10)
    lfs f29, 0x4(r8)
    psq_st f29, 0x64(r1), 1, 5
    lha r0, 0x64(r1)
    sth r0, 0x8(r10)
    lfs f28, 0x8(r8)
    psq_st f28, 0x60(r1), 1, 5
    lfs f1, 0x9c(r1)
    lha r0, 0x60(r1)
    sth r0, 0xa(r10)
    lfs f1, 0xc(r5)
    stfs f1, 0x9c(r1)
    frsp f1, f1
    psq_st f1, 0x74(r1), 1, 5
    lfs f1, 0x98(r1)
    lha r0, 0x74(r1)
    sth r0, 0xc(r10)
    lfs f1, 0x10(r5)
    stfs f1, 0x98(r1)
    frsp f1, f1
    psq_st f1, 0x70(r1), 1, 5
    lha r0, 0x70(r1)
    sth r0, 0xe(r10)
    lfs f31, 0x14(r5)
    psq_st f31, 0x6c(r1), 1, 5
    lha r0, 0x6c(r1)
    sth r0, 0x10(r10)
    lfs f30, 0xc(r8)
    psq_st f30, 0x68(r1), 1, 5
    lha r0, 0x68(r1)
    sth r0, 0x12(r10)
    lfs f29, 0x10(r8)
    psq_st f29, 0x64(r1), 1, 5
    lha r0, 0x64(r1)
    sth r0, 0x14(r10)
    lfs f28, 0x14(r8)
    psq_st f28, 0x60(r1), 1, 5
    subi r6, r6, 0x2
    addi r5, r5, 0x18
    addi r8, r8, 0x18
    lha r0, 0x60(r1)
    sth r0, 0x16(r10)
    addi r10, r10, 0x18
    bdnz L_801615A8
    andi. r7, r7, 0x1
    beq L_80161744
    L_801616B4:
    mtctr r7
    L_801616B8:
    lfs f1, 0x9c(r1)
    lfs f1, 0x0(r5)
    stfs f1, 0x9c(r1)
    frsp f1, f1
    psq_st f1, 0x74(r1), 1, 5
    lfs f1, 0x98(r1)
    lha r0, 0x74(r1)
    sth r0, 0x0(r10)
    lfs f1, 0x4(r5)
    stfs f1, 0x98(r1)
    frsp f1, f1
    psq_st f1, 0x70(r1), 1, 5
    lha r0, 0x70(r1)
    sth r0, 0x2(r10)
    lfs f31, 0x8(r5)
    psq_st f31, 0x6c(r1), 1, 5
    lha r0, 0x6c(r1)
    sth r0, 0x4(r10)
    lfs f30, 0x0(r8)
    psq_st f30, 0x68(r1), 1, 5
    lha r0, 0x68(r1)
    sth r0, 0x6(r10)
    lfs f29, 0x4(r8)
    psq_st f29, 0x64(r1), 1, 5
    lha r0, 0x64(r1)
    sth r0, 0x8(r10)
    lfs f28, 0x8(r8)
    psq_st f28, 0x60(r1), 1, 5
    subi r6, r6, 0x1
    addi r5, r5, 0xc
    addi r8, r8, 0xc
    lha r0, 0x60(r1)
    sth r0, 0xa(r10)
    addi r10, r10, 0xc
    bdnz L_801616B8
    L_80161744:
    slwi r7, r12, 3
    slwi r0, r12, 4
    add r4, r4, r7
    add r3, r3, r0
    b L_80161F64
    L_80161758:
    lfs f1, 0x8(r3)
    fcmpu cr0, f0, f1
    bne L_80161900
    subic. r25, r6, 0x1
    addi r24, r4, 0x8
    addi r23, r3, 0x10
    lhz r11, 0x0(r4)
    lhz r7, 0x2(r4)
    li r12, 0x1
    lfs f2, s10y_d_lbl_8038AC48@l(r0)
    mtctr r25
    beq L_801617D4
    L_80161788:
    cmpwi r12, 0xff
    bge L_801617D4
    lfs f1, 0x4(r23)
    fcmpu cr0, f2, f1
    beq L_801617D4
    lfs f1, 0x8(r23)
    fcmpu cr0, f2, f1
    bne L_801617D4
    lhz r0, 0x0(r24)
    cmpw r0, r11
    bne L_801617D4
    lhz r0, 0x2(r24)
    cmpw r0, r7
    bne L_801617D4
    addi r12, r12, 0x1
    subi r25, r25, 0x1
    addi r24, r24, 0x8
    addi r23, r23, 0x10
    bdnz L_80161788
    L_801617D4:
    li r0, 0x2
    stb r0, 0x0(r9)
    stb r12, 0x1(r9)
    stb r11, 0x2(r9)
    stb r7, 0x3(r9)
    mtctr r12
    cmpwi r12, 0x0
    addi r9, r9, 0x4
    ble L_801618F4
    L_801617F8:
    lfs f1, 0x94(r1)
    lfs f1, 0x0(r5)
    stfs f1, 0x94(r1)
    frsp f1, f1
    psq_st f1, 0x5c(r1), 1, 5
    lfs f1, 0x90(r1)
    lha r0, 0x5c(r1)
    sth r0, 0x0(r10)
    lfs f1, 0x4(r5)
    stfs f1, 0x90(r1)
    frsp f1, f1
    psq_st f1, 0x58(r1), 1, 5
    lfs f1, 0x8c(r1)
    lha r0, 0x58(r1)
    sth r0, 0x2(r10)
    lfs f1, 0x8(r5)
    stfs f1, 0x8c(r1)
    frsp f1, f1
    psq_st f1, 0x54(r1), 1, 5
    lfs f1, 0x88(r1)
    lha r0, 0x54(r1)
    sth r0, 0x4(r10)
    lfs f1, 0x0(r8)
    stfs f1, 0x88(r1)
    frsp f1, f1
    psq_st f1, 0x50(r1), 1, 5
    lfs f1, 0x84(r1)
    lha r0, 0x50(r1)
    sth r0, 0x6(r10)
    lfs f1, 0x4(r8)
    stfs f1, 0x84(r1)
    frsp f1, f1
    psq_st f1, 0x4c(r1), 1, 5
    lfs f1, 0x80(r1)
    lha r0, 0x4c(r1)
    sth r0, 0x8(r10)
    lfs f1, 0x8(r8)
    stfs f1, 0x80(r1)
    frsp f1, f1
    psq_st f1, 0x48(r1), 1, 5
    lfs f1, 0x7c(r1)
    lha r0, 0x48(r1)
    sth r0, 0xa(r10)
    lfs f1, 0x0(r3)
    stfs f1, 0x7c(r1)
    frsp f1, f1
    psq_st f1, 0x44(r1), 1, 2
    lfs f1, 0x78(r1)
    lbz r0, 0x44(r1)
    stb r0, 0x0(r9)
    lfs f1, 0x4(r3)
    stfs f1, 0x78(r1)
    frsp f1, f1
    psq_st f1, 0x40(r1), 1, 2
    subi r6, r6, 0x1
    addi r3, r3, 0x10
    addi r5, r5, 0xc
    lbz r0, 0x40(r1)
    addi r10, r10, 0xc
    addi r8, r8, 0xc
    stb r0, 0x1(r9)
    addi r9, r9, 0x2
    bdnz L_801617F8
    L_801618F4:
    slwi r0, r12, 3
    add r4, r4, r0
    b L_80161F64
    L_80161900:
    lfs f1, 0xc(r3)
    fcmpu cr0, f0, f1
    bne L_80161C30
    subic. r11, r6, 0x1
    addi r24, r4, 0x8
    addi r23, r3, 0x10
    lhz r25, 0x0(r4)
    lhz r26, 0x2(r4)
    li r7, 0x1
    lhz r12, 0x4(r4)
    lfs f2, s10y_d_lbl_8038AC48@l(r0)
    mtctr r11
    beq L_80161998
    L_80161934:
    cmpwi r7, 0xff
    bge L_80161998
    lfs f1, 0x4(r23)
    fcmpu cr0, f2, f1
    beq L_80161998
    lfs f1, 0x8(r23)
    fcmpu cr0, f2, f1
    beq L_80161998
    lfs f1, 0xc(r23)
    fcmpu cr0, f2, f1
    bne L_80161998
    lhz r0, 0x0(r24)
    cmpw r0, r25
    bne L_80161998
    lhz r0, 0x2(r24)
    cmpw r0, r26
    bne L_80161998
    lhz r0, 0x4(r24)
    cmpw r0, r12
    bne L_80161998
    addi r7, r7, 0x1
    subi r11, r11, 0x1
    addi r24, r24, 0x8
    addi r23, r23, 0x10
    bdnz L_80161934
    L_80161998:
    li r0, 0x3
    cmpwi r7, 0x0
    stb r0, 0x0(r9)
    mr r11, r7
    stb r7, 0x1(r9)
    stb r25, 0x2(r9)
    stb r26, 0x3(r9)
    stb r12, 0x4(r9)
    addi r9, r9, 0x5
    ble L_80161B20
    srwi. r0, r7, 1
    mtctr r0
    beq L_80161AA8
    L_801619CC:
    lfs f27, 0x0(r5)
    psq_st f27, 0x3c(r1), 1, 5
    lha r0, 0x3c(r1)
    sth r0, 0x0(r10)
    lfs f26, 0x4(r5)
    psq_st f26, 0x38(r1), 1, 5
    lha r0, 0x38(r1)
    sth r0, 0x2(r10)
    lfs f25, 0x8(r5)
    psq_st f25, 0x34(r1), 1, 5
    lha r0, 0x34(r1)
    sth r0, 0x4(r10)
    lfs f24, 0x0(r8)
    psq_st f24, 0x30(r1), 1, 5
    lha r0, 0x30(r1)
    sth r0, 0x6(r10)
    lfs f23, 0x4(r8)
    psq_st f23, 0x2c(r1), 1, 5
    lha r0, 0x2c(r1)
    sth r0, 0x8(r10)
    lfs f22, 0x8(r8)
    psq_st f22, 0x28(r1), 1, 5
    lha r0, 0x28(r1)
    sth r0, 0xa(r10)
    lfs f27, 0xc(r5)
    psq_st f27, 0x3c(r1), 1, 5
    lha r0, 0x3c(r1)
    sth r0, 0xc(r10)
    lfs f26, 0x10(r5)
    psq_st f26, 0x38(r1), 1, 5
    lha r0, 0x38(r1)
    sth r0, 0xe(r10)
    lfs f25, 0x14(r5)
    psq_st f25, 0x34(r1), 1, 5
    lha r0, 0x34(r1)
    sth r0, 0x10(r10)
    lfs f24, 0xc(r8)
    psq_st f24, 0x30(r1), 1, 5
    lha r0, 0x30(r1)
    sth r0, 0x12(r10)
    lfs f23, 0x10(r8)
    psq_st f23, 0x2c(r1), 1, 5
    lha r0, 0x2c(r1)
    sth r0, 0x14(r10)
    lfs f22, 0x14(r8)
    psq_st f22, 0x28(r1), 1, 5
    subi r6, r6, 0x2
    addi r5, r5, 0x18
    addi r8, r8, 0x18
    lha r0, 0x28(r1)
    sth r0, 0x16(r10)
    addi r10, r10, 0x18
    bdnz L_801619CC
    andi. r11, r11, 0x1
    beq L_80161B20
    L_80161AA8:
    mtctr r11
    L_80161AAC:
    lfs f27, 0x0(r5)
    psq_st f27, 0x3c(r1), 1, 5
    lha r0, 0x3c(r1)
    sth r0, 0x0(r10)
    lfs f26, 0x4(r5)
    psq_st f26, 0x38(r1), 1, 5
    lha r0, 0x38(r1)
    sth r0, 0x2(r10)
    lfs f25, 0x8(r5)
    psq_st f25, 0x34(r1), 1, 5
    lha r0, 0x34(r1)
    sth r0, 0x4(r10)
    lfs f24, 0x0(r8)
    psq_st f24, 0x30(r1), 1, 5
    lha r0, 0x30(r1)
    sth r0, 0x6(r10)
    lfs f23, 0x4(r8)
    psq_st f23, 0x2c(r1), 1, 5
    lha r0, 0x2c(r1)
    sth r0, 0x8(r10)
    lfs f22, 0x8(r8)
    psq_st f22, 0x28(r1), 1, 5
    subi r6, r6, 0x1
    addi r5, r5, 0xc
    addi r8, r8, 0xc
    lha r0, 0x28(r1)
    sth r0, 0xa(r10)
    addi r10, r10, 0xc
    bdnz L_80161AAC
    L_80161B20:
    mr r27, r3
    li r23, 0x0
    li r12, 0x0
    L_80161B2C:
    cmpwi r7, 0x0
    mr r24, r27
    mr r11, r7
    ble L_80161BFC
    srwi. r0, r7, 3
    mtctr r0
    beq L_80161BDC
    L_80161B48:
    lfs f21, 0x0(r24)
    psq_st f21, 0x24(r1), 1, 2
    lbz r0, 0x24(r1)
    stb r0, 0x0(r9)
    lfs f21, 0x10(r24)
    psq_st f21, 0x24(r1), 1, 2
    lbz r0, 0x24(r1)
    stb r0, 0x1(r9)
    lfs f21, 0x20(r24)
    psq_st f21, 0x24(r1), 1, 2
    lbz r0, 0x24(r1)
    stb r0, 0x2(r9)
    lfs f21, 0x30(r24)
    psq_st f21, 0x24(r1), 1, 2
    lbz r0, 0x24(r1)
    stb r0, 0x3(r9)
    lfs f21, 0x40(r24)
    psq_st f21, 0x24(r1), 1, 2
    lbz r0, 0x24(r1)
    stb r0, 0x4(r9)
    lfs f21, 0x50(r24)
    psq_st f21, 0x24(r1), 1, 2
    lbz r0, 0x24(r1)
    stb r0, 0x5(r9)
    lfs f21, 0x60(r24)
    psq_st f21, 0x24(r1), 1, 2
    lbz r0, 0x24(r1)
    stb r0, 0x6(r9)
    lfs f21, 0x70(r24)
    psq_st f21, 0x24(r1), 1, 2
    addi r24, r24, 0x80
    lbz r0, 0x24(r1)
    stb r0, 0x7(r9)
    addi r9, r9, 0x8
    bdnz L_80161B48
    andi. r11, r11, 0x7
    beq L_80161BFC
    L_80161BDC:
    mtctr r11
    L_80161BE0:
    lfs f21, 0x0(r24)
    psq_st f21, 0x24(r1), 1, 2
    addi r24, r24, 0x10
    lbz r0, 0x24(r1)
    stb r0, 0x0(r9)
    addi r9, r9, 0x1
    bdnz L_80161BE0
    L_80161BFC:
    cmpwi r7, 0x1
    bne L_80161C0C
    stb r12, 0x0(r9)
    addi r9, r9, 0x1
    L_80161C0C:
    addi r23, r23, 0x1
    addi r27, r27, 0x4
    cmpwi r23, 0x3
    blt L_80161B2C
    slwi r11, r7, 3
    slwi r0, r7, 4
    add r4, r4, r11
    add r3, r3, r0
    b L_80161F64
    L_80161C30:
    subic. r11, r6, 0x1
    addi r24, r4, 0x8
    addi r23, r3, 0x10
    lhz r25, 0x0(r4)
    lhz r26, 0x2(r4)
    li r7, 0x1
    lhz r27, 0x4(r4)
    lhz r12, 0x6(r4)
    lfs f2, s10y_d_lbl_8038AC48@l(r0)
    mtctr r11
    beq L_80161CCC
    L_80161C5C:
    cmpwi r7, 0xff
    bge L_80161CCC
    lfs f1, 0x4(r23)
    fcmpu cr0, f2, f1
    beq L_80161CCC
    lfs f1, 0x8(r23)
    fcmpu cr0, f2, f1
    beq L_80161CCC
    lfs f1, 0xc(r23)
    fcmpu cr0, f2, f1
    beq L_80161CCC
    lhz r0, 0x0(r24)
    cmpw r0, r25
    bne L_80161CCC
    lhz r0, 0x2(r24)
    cmpw r0, r26
    bne L_80161CCC
    lhz r0, 0x4(r24)
    cmpw r0, r27
    bne L_80161CCC
    lhz r0, 0x6(r24)
    cmpw r0, r12
    bne L_80161CCC
    addi r7, r7, 0x1
    subi r11, r11, 0x1
    addi r24, r24, 0x8
    addi r23, r23, 0x10
    bdnz L_80161C5C
    L_80161CCC:
    li r0, 0x4
    cmpwi r7, 0x0
    stb r0, 0x0(r9)
    mr r11, r7
    stb r7, 0x1(r9)
    stb r25, 0x2(r9)
    stb r26, 0x3(r9)
    stb r27, 0x4(r9)
    stb r12, 0x5(r9)
    addi r9, r9, 0x6
    ble L_80161E58
    srwi. r0, r7, 1
    mtctr r0
    beq L_80161DE0
    L_80161D04:
    lfs f20, 0x0(r5)
    psq_st f20, 0x20(r1), 1, 5
    lha r0, 0x20(r1)
    sth r0, 0x0(r10)
    lfs f19, 0x4(r5)
    psq_st f19, 0x1c(r1), 1, 5
    lha r0, 0x1c(r1)
    sth r0, 0x2(r10)
    lfs f18, 0x8(r5)
    psq_st f18, 0x18(r1), 1, 5
    lha r0, 0x18(r1)
    sth r0, 0x4(r10)
    lfs f17, 0x0(r8)
    psq_st f17, 0x14(r1), 1, 5
    lha r0, 0x14(r1)
    sth r0, 0x6(r10)
    lfs f16, 0x4(r8)
    psq_st f16, 0x10(r1), 1, 5
    lha r0, 0x10(r1)
    sth r0, 0x8(r10)
    lfs f15, 0x8(r8)
    psq_st f15, 0xc(r1), 1, 5
    lha r0, 0xc(r1)
    sth r0, 0xa(r10)
    lfs f20, 0xc(r5)
    psq_st f20, 0x20(r1), 1, 5
    lha r0, 0x20(r1)
    sth r0, 0xc(r10)
    lfs f19, 0x10(r5)
    psq_st f19, 0x1c(r1), 1, 5
    lha r0, 0x1c(r1)
    sth r0, 0xe(r10)
    lfs f18, 0x14(r5)
    psq_st f18, 0x18(r1), 1, 5
    lha r0, 0x18(r1)
    sth r0, 0x10(r10)
    lfs f17, 0xc(r8)
    psq_st f17, 0x14(r1), 1, 5
    lha r0, 0x14(r1)
    sth r0, 0x12(r10)
    lfs f16, 0x10(r8)
    psq_st f16, 0x10(r1), 1, 5
    lha r0, 0x10(r1)
    sth r0, 0x14(r10)
    lfs f15, 0x14(r8)
    psq_st f15, 0xc(r1), 1, 5
    subi r6, r6, 0x2
    addi r5, r5, 0x18
    addi r8, r8, 0x18
    lha r0, 0xc(r1)
    sth r0, 0x16(r10)
    addi r10, r10, 0x18
    bdnz L_80161D04
    andi. r11, r11, 0x1
    beq L_80161E58
    L_80161DE0:
    mtctr r11
    L_80161DE4:
    lfs f20, 0x0(r5)
    psq_st f20, 0x20(r1), 1, 5
    lha r0, 0x20(r1)
    sth r0, 0x0(r10)
    lfs f19, 0x4(r5)
    psq_st f19, 0x1c(r1), 1, 5
    lha r0, 0x1c(r1)
    sth r0, 0x2(r10)
    lfs f18, 0x8(r5)
    psq_st f18, 0x18(r1), 1, 5
    lha r0, 0x18(r1)
    sth r0, 0x4(r10)
    lfs f17, 0x0(r8)
    psq_st f17, 0x14(r1), 1, 5
    lha r0, 0x14(r1)
    sth r0, 0x6(r10)
    lfs f16, 0x4(r8)
    psq_st f16, 0x10(r1), 1, 5
    lha r0, 0x10(r1)
    sth r0, 0x8(r10)
    lfs f15, 0x8(r8)
    psq_st f15, 0xc(r1), 1, 5
    subi r6, r6, 0x1
    addi r5, r5, 0xc
    addi r8, r8, 0xc
    lha r0, 0xc(r1)
    sth r0, 0xa(r10)
    addi r10, r10, 0xc
    bdnz L_80161DE4
    L_80161E58:
    li r23, 0x0
    mr r27, r3
    mr r12, r23
    L_80161E64:
    cmpwi r7, 0x0
    mr r24, r27
    mr r11, r7
    ble L_80161F34
    srwi. r0, r7, 3
    mtctr r0
    beq L_80161F14
    L_80161E80:
    lfs f14, 0x0(r24)
    psq_st f14, 0x8(r1), 1, 2
    lbz r0, 0x8(r1)
    stb r0, 0x0(r9)
    lfs f14, 0x10(r24)
    psq_st f14, 0x8(r1), 1, 2
    lbz r0, 0x8(r1)
    stb r0, 0x1(r9)
    lfs f14, 0x20(r24)
    psq_st f14, 0x8(r1), 1, 2
    lbz r0, 0x8(r1)
    stb r0, 0x2(r9)
    lfs f14, 0x30(r24)
    psq_st f14, 0x8(r1), 1, 2
    lbz r0, 0x8(r1)
    stb r0, 0x3(r9)
    lfs f14, 0x40(r24)
    psq_st f14, 0x8(r1), 1, 2
    lbz r0, 0x8(r1)
    stb r0, 0x4(r9)
    lfs f14, 0x50(r24)
    psq_st f14, 0x8(r1), 1, 2
    lbz r0, 0x8(r1)
    stb r0, 0x5(r9)
    lfs f14, 0x60(r24)
    psq_st f14, 0x8(r1), 1, 2
    lbz r0, 0x8(r1)
    stb r0, 0x6(r9)
    lfs f14, 0x70(r24)
    psq_st f14, 0x8(r1), 1, 2
    addi r24, r24, 0x80
    lbz r0, 0x8(r1)
    stb r0, 0x7(r9)
    addi r9, r9, 0x8
    bdnz L_80161E80
    andi. r11, r11, 0x7
    beq L_80161F34
    L_80161F14:
    mtctr r11
    L_80161F18:
    lfs f14, 0x0(r24)
    psq_st f14, 0x8(r1), 1, 2
    addi r24, r24, 0x10
    lbz r0, 0x8(r1)
    stb r0, 0x0(r9)
    addi r9, r9, 0x1
    bdnz L_80161F18
    L_80161F34:
    cmpwi r7, 0x1
    bne L_80161F44
    stb r12, 0x0(r9)
    addi r9, r9, 0x1
    L_80161F44:
    addi r23, r23, 0x1
    addi r27, r27, 0x4
    cmpwi r23, 0x4
    blt L_80161E64
    slwi r11, r7, 3
    slwi r0, r7, 4
    add r4, r4, r11
    add r3, r3, r0
    L_80161F64:
    cmpwi r6, 0x0
    bne L_8016151C
    lis r3, 0x4
    li r0, 0x0
    addi r3, r3, 0x4
    stb r0, 0x0(r9)
    mtspr 914, r3
    lis r3, 0x7
    addi r0, r3, 0x7
    mtspr 917, r0
    lwz r3, 0x60(r31)
    mr r4, r29
    bl DCFlushRange
    lwz r3, 0x24(r31)
    addi r27, r30, 0x1
    mr r4, r28
    lwz r3, 0x210(r3)
    mr r5, r27
    bl memcpy
    mr r3, r28
    bl fn_80160030
    lwz r3, 0x24(r31)
    mr r4, r27
    lwz r3, 0x210(r3)
    bl DCFlushRange
    li r0, 0xa3
    stb r0, 0x66(r31)
    stb r0, 0x6e(r31)
    L_80161FD4:
    psq_l f31, 0x1e8(r1), 0, 0
    lfd f31, 0x1e0(r1)
    psq_l f30, 0x1d8(r1), 0, 0
    lfd f30, 0x1d0(r1)
    psq_l f29, 0x1c8(r1), 0, 0
    lfd f29, 0x1c0(r1)
    psq_l f28, 0x1b8(r1), 0, 0
    lfd f28, 0x1b0(r1)
    psq_l f27, 0x1a8(r1), 0, 0
    lfd f27, 0x1a0(r1)
    psq_l f26, 0x198(r1), 0, 0
    lfd f26, 0x190(r1)
    psq_l f25, 0x188(r1), 0, 0
    lfd f25, 0x180(r1)
    psq_l f24, 0x178(r1), 0, 0
    lfd f24, 0x170(r1)
    psq_l f23, 0x168(r1), 0, 0
    lfd f23, 0x160(r1)
    psq_l f22, 0x158(r1), 0, 0
    lfd f22, 0x150(r1)
    psq_l f21, 0x148(r1), 0, 0
    lfd f21, 0x140(r1)
    psq_l f20, 0x138(r1), 0, 0
    lfd f20, 0x130(r1)
    psq_l f19, 0x128(r1), 0, 0
    lfd f19, 0x120(r1)
    psq_l f18, 0x118(r1), 0, 0
    lfd f18, 0x110(r1)
    psq_l f17, 0x108(r1), 0, 0
    lfd f17, 0x100(r1)
    psq_l f16, 0xf8(r1), 0, 0
    lfd f16, 0xf0(r1)
    psq_l f15, 0xe8(r1), 0, 0
    lfd f15, 0xe0(r1)
    psq_l f14, 0xd8(r1), 0, 0
    lfd f14, 0xd0(r1)
    lmw r23, 0xac(r1)
    lwz r0, 0x1f4(r1)
    mtlr r0
    addi r1, r1, 0x1f0
    blr
}
