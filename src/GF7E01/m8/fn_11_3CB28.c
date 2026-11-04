#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 lbl_11_rodata_1638[];
extern u8 lbl_11_rodata_163C[];
extern u8 lbl_802A65C0[];
extern u8 lbl_80386450[];
extern void fn_11_35DFC(void);
extern void fn_80015AB8(void);
extern void fn_801269FC(void);
extern void fn_8015ECE4(void);

asm void fn_11_3CB28(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0xb0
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
    stmw r25, -0x6c(r12)
    mr r31, r3
    mr r30, r4
    addi r4, r1, 0x30
    li r3, 0x0
    bl fn_801269FC
    cmplwi r31, 0x0
    bne L_0003CBA4
    lfs f0, 0x30(r1)
    stfs f0, 0x0(r30)
    lfs f0, 0x34(r1)
    stfs f0, 0x4(r30)
    lfs f0, 0x38(r1)
    stfs f0, 0x8(r30)
    b L_0003D438
    L_0003CBA4:
    bne L_0003CBB0
    li r4, 0x0
    b L_0003CBE8
    L_0003CBB0:
    lha r0, 0x2(r31)
    addi r4, r31, 0x20
    mtctr r0
    cmpwi r0, 0x0
    ble L_0003CBE4
    L_0003CBC4:
    cmplwi r4, 0x0
    beq L_0003CBDC
    lha r0, 0x0(r4)
    cmpwi r0, 0xa
    bne L_0003CBDC
    b L_0003CBE8
    L_0003CBDC:
    addi r4, r4, 0x20
    bdnz L_0003CBC4
    L_0003CBE4:
    li r4, 0x0
    L_0003CBE8:
    lis r3, lbl_80386450@ha
    lha r5, 0x2(r4)
    addi r3, r3, lbl_80386450@l
    mr r29, r4
    lwz r3, 0x0(r3)
    cmplwi r3, 0x0
    beq L_0003CC14
    lbz r0, 0xc4(r3)
    rlwinm r0, r0, 0, 24, 27
    cmpwi r0, 0x40
    beq L_0003CC20
    L_0003CC14:
    cmpwi r5, 0x4
    bne L_0003CC20
    li r5, 0x0
    L_0003CC20:
    cmpwi r5, 0x2
    beq L_0003D068
    bge L_0003CC3C
    cmpwi r5, 0x0
    beq L_0003CDC8
    bge L_0003CF18
    b L_0003D438
    L_0003CC3C:
    cmpwi r5, 0x4
    beq L_0003CC4C
    bge L_0003D438
    b L_0003D268
    L_0003CC4C:
    lis r3, lbl_802A65C0@ha
    lis r4, lbl_11_rodata_1638@ha
    addi r5, r3, lbl_802A65C0@l
    lfs f28, lbl_11_rodata_1638@l(r4)
    lis r3, lbl_11_rodata_163C@ha
    lfs f31, 0x0(r5)
    lfs f30, 0x4(r5)
    mr r25, r29
    lfs f29, 0x8(r5)
    li r4, 0x0
    lfs f27, lbl_11_rodata_163C@l(r3)
    li r27, -0x1
    L_0003CC7C:
    slwi r0, r4, 1
    mr r26, r4
    add r28, r29, r0
    b L_0003CD28
    L_0003CC8C:
    lha r4, 0x4(r28)
    extsh. r0, r4
    beq L_0003CD30
    addi r3, r1, 0x20
    bl fn_11_35DFC
    lfs f2, 0x20(r1)
    addi r3, r1, 0x10
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fsubs f2, f2, f31
    fsubs f1, f1, f30
    fsubs f0, f0, f29
    stfs f2, 0x10(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    bl fn_8015ECE4
    fcmpo cr0, f1, f27
    blt L_0003CD20
    lfs f1, 0x20(r1)
    addi r3, r1, 0x10
    lfs f0, 0x30(r1)
    lfs f3, 0x24(r1)
    lfs f2, 0x34(r1)
    fsubs f4, f1, f0
    lfs f1, 0x28(r1)
    lfs f0, 0x38(r1)
    fsubs f2, f3, f2
    stfs f4, 0x10(r1)
    fsubs f0, f1, f0
    stfs f2, 0x14(r1)
    stfs f0, 0x18(r1)
    bl fn_8015ECE4
    fcmpo cr0, f1, f28
    bge L_0003CD20
    fmr f28, f1
    mr r27, r26
    mr r25, r29
    L_0003CD20:
    addi r28, r28, 0x2
    addi r26, r26, 0x1
    L_0003CD28:
    cmpwi r26, 0xa
    blt L_0003CC8C
    L_0003CD30:
    lwz r0, 0x1c(r29)
    cmpwi r0, 0x0
    beq L_0003CD98
    cmplwi r31, 0x0
    bne L_0003CD4C
    li r3, 0x0
    b L_0003CD84
    L_0003CD4C:
    lha r0, 0x2(r31)
    addi r3, r31, 0x20
    mtctr r0
    cmpwi r0, 0x0
    ble L_0003CD80
    L_0003CD60:
    cmplw r3, r29
    beq L_0003CD78
    lha r0, 0x0(r3)
    cmpwi r0, 0xa
    bne L_0003CD78
    b L_0003CD84
    L_0003CD78:
    addi r3, r3, 0x20
    bdnz L_0003CD60
    L_0003CD80:
    li r3, 0x0
    L_0003CD84:
    cmplwi r3, 0x0
    beq L_0003CD98
    mr r29, r3
    li r4, 0x0
    b L_0003CC7C
    L_0003CD98:
    cmpwi r27, 0x0
    blt L_0003CDB8
    slwi r0, r27, 1
    mr r3, r30
    add r4, r25, r0
    lha r4, 0x4(r4)
    bl fn_11_35DFC
    b L_0003D438
    L_0003CDB8:
    lha r4, 0x4(r29)
    mr r3, r30
    bl fn_11_35DFC
    b L_0003D438
    L_0003CDC8:
    lha r4, 0x4(r29)
    addi r3, r1, 0x20
    bl fn_11_35DFC
    lfs f1, 0x20(r1)
    addi r3, r1, 0x10
    lfs f0, 0x30(r1)
    lfs f3, 0x24(r1)
    lfs f2, 0x34(r1)
    fsubs f4, f1, f0
    lfs f1, 0x28(r1)
    lfs f0, 0x38(r1)
    fsubs f2, f3, f2
    stfs f4, 0x10(r1)
    fsubs f0, f1, f0
    stfs f2, 0x14(r1)
    stfs f0, 0x18(r1)
    bl fn_8015ECE4
    fmr f27, f1
    mr r26, r29
    li r27, 0x0
    li r25, 0x1
    L_0003CE1C:
    slwi r0, r25, 1
    add r28, r29, r0
    b L_0003CE90
    L_0003CE28:
    lha r4, 0x4(r28)
    extsh. r0, r4
    beq L_0003CE98
    addi r3, r1, 0x20
    bl fn_11_35DFC
    lfs f1, 0x20(r1)
    addi r3, r1, 0x10
    lfs f0, 0x30(r1)
    lfs f3, 0x24(r1)
    lfs f2, 0x34(r1)
    fsubs f4, f1, f0
    lfs f1, 0x28(r1)
    lfs f0, 0x38(r1)
    fsubs f2, f3, f2
    stfs f4, 0x10(r1)
    fsubs f0, f1, f0
    stfs f2, 0x14(r1)
    stfs f0, 0x18(r1)
    bl fn_8015ECE4
    fcmpo cr0, f1, f27
    bge L_0003CE88
    fmr f27, f1
    mr r27, r25
    mr r26, r29
    L_0003CE88:
    addi r28, r28, 0x2
    addi r25, r25, 0x1
    L_0003CE90:
    cmpwi r25, 0xa
    blt L_0003CE28
    L_0003CE98:
    lwz r0, 0x1c(r29)
    cmpwi r0, 0x0
    beq L_0003CF00
    cmplwi r31, 0x0
    bne L_0003CEB4
    li r3, 0x0
    b L_0003CEEC
    L_0003CEB4:
    lha r0, 0x2(r31)
    addi r3, r31, 0x20
    mtctr r0
    cmpwi r0, 0x0
    ble L_0003CEE8
    L_0003CEC8:
    cmplw r3, r29
    beq L_0003CEE0
    lha r0, 0x0(r3)
    cmpwi r0, 0xa
    bne L_0003CEE0
    b L_0003CEEC
    L_0003CEE0:
    addi r3, r3, 0x20
    bdnz L_0003CEC8
    L_0003CEE8:
    li r3, 0x0
    L_0003CEEC:
    cmplwi r3, 0x0
    beq L_0003CF00
    mr r29, r3
    li r25, 0x0
    b L_0003CE1C
    L_0003CF00:
    slwi r0, r27, 1
    mr r3, r30
    add r4, r26, r0
    lha r4, 0x4(r4)
    bl fn_11_35DFC
    b L_0003D438
    L_0003CF18:
    lha r4, 0x4(r29)
    addi r3, r1, 0x20
    bl fn_11_35DFC
    lfs f1, 0x20(r1)
    addi r3, r1, 0x10
    lfs f0, 0x30(r1)
    lfs f3, 0x24(r1)
    lfs f2, 0x34(r1)
    fsubs f4, f1, f0
    lfs f1, 0x28(r1)
    lfs f0, 0x38(r1)
    fsubs f2, f3, f2
    stfs f4, 0x10(r1)
    fsubs f0, f1, f0
    stfs f2, 0x14(r1)
    stfs f0, 0x18(r1)
    bl fn_8015ECE4
    fmr f27, f1
    mr r26, r29
    li r27, 0x0
    li r25, 0x1
    L_0003CF6C:
    slwi r0, r25, 1
    add r28, r29, r0
    b L_0003CFE0
    L_0003CF78:
    lha r4, 0x4(r28)
    extsh. r0, r4
    beq L_0003CFE8
    addi r3, r1, 0x20
    bl fn_11_35DFC
    lfs f1, 0x20(r1)
    addi r3, r1, 0x10
    lfs f0, 0x30(r1)
    lfs f3, 0x24(r1)
    lfs f2, 0x34(r1)
    fsubs f4, f1, f0
    lfs f1, 0x28(r1)
    lfs f0, 0x38(r1)
    fsubs f2, f3, f2
    stfs f4, 0x10(r1)
    fsubs f0, f1, f0
    stfs f2, 0x14(r1)
    stfs f0, 0x18(r1)
    bl fn_8015ECE4
    fcmpo cr0, f1, f27
    ble L_0003CFD8
    fmr f27, f1
    mr r27, r25
    mr r26, r29
    L_0003CFD8:
    addi r28, r28, 0x2
    addi r25, r25, 0x1
    L_0003CFE0:
    cmpwi r25, 0xa
    blt L_0003CF78
    L_0003CFE8:
    lwz r0, 0x1c(r29)
    cmpwi r0, 0x0
    beq L_0003D050
    cmplwi r31, 0x0
    bne L_0003D004
    li r3, 0x0
    b L_0003D03C
    L_0003D004:
    lha r0, 0x2(r31)
    addi r3, r31, 0x20
    mtctr r0
    cmpwi r0, 0x0
    ble L_0003D038
    L_0003D018:
    cmplw r3, r29
    beq L_0003D030
    lha r0, 0x0(r3)
    cmpwi r0, 0xa
    bne L_0003D030
    b L_0003D03C
    L_0003D030:
    addi r3, r3, 0x20
    bdnz L_0003D018
    L_0003D038:
    li r3, 0x0
    L_0003D03C:
    cmplwi r3, 0x0
    beq L_0003D050
    mr r29, r3
    li r25, 0x0
    b L_0003CF6C
    L_0003D050:
    slwi r0, r27, 1
    mr r3, r30
    add r4, r26, r0
    lha r4, 0x4(r4)
    bl fn_11_35DFC
    b L_0003D438
    L_0003D068:
    li r5, 0x0
    mr r4, r29
    L_0003D070:
    lha r0, 0x18(r4)
    cmpwi r0, 0x3ff
    beq L_0003D080
    li r5, 0x1
    L_0003D080:
    lwz r0, 0x1c(r4)
    cmpwi r0, 0x0
    beq L_0003D0E0
    cmplwi r31, 0x0
    bne L_0003D09C
    li r3, 0x0
    b L_0003D0D4
    L_0003D09C:
    lha r0, 0x2(r31)
    addi r3, r31, 0x20
    mtctr r0
    cmpwi r0, 0x0
    ble L_0003D0D0
    L_0003D0B0:
    cmplw r3, r4
    beq L_0003D0C8
    lha r0, 0x0(r3)
    cmpwi r0, 0xa
    bne L_0003D0C8
    b L_0003D0D4
    L_0003D0C8:
    addi r3, r3, 0x20
    bdnz L_0003D0B0
    L_0003D0D0:
    li r3, 0x0
    L_0003D0D4:
    cmplwi r3, 0x0
    mr r4, r3
    bne L_0003D070
    L_0003D0E0:
    cmpwi r5, 0x0
    bne L_0003D148
    li r3, 0x0
    sth r3, 0x18(r29)
    lwz r0, 0x1c(r29)
    cmpwi r0, 0x0
    beq L_0003D438
    cmplwi r31, 0x0
    bne L_0003D108
    b L_0003D140
    L_0003D108:
    lha r0, 0x2(r31)
    addi r3, r31, 0x20
    mtctr r0
    cmpwi r0, 0x0
    ble L_0003D13C
    L_0003D11C:
    cmplw r3, r29
    beq L_0003D134
    lha r0, 0x0(r3)
    cmpwi r0, 0xa
    bne L_0003D134
    b L_0003D140
    L_0003D134:
    addi r3, r3, 0x20
    bdnz L_0003D11C
    L_0003D13C:
    li r3, 0x0
    L_0003D140:
    cmplwi r3, 0x0
    beq L_0003D438
    L_0003D148:
    lha r0, 0x18(r29)
    cmpwi r0, 0x3ff
    beq L_0003D1C4
    li r3, 0x0
    bl fn_80015AB8
    lis r4, 0x6666
    lha r6, 0x18(r29)
    addi r0, r4, 0x6667
    li r4, 0x1
    mulhw r0, r0, r3
    srawi r0, r0, 2
    srwi r5, r0, 31
    add r0, r0, r5
    mulli r0, r0, 0xa
    subf r3, r0, r3
    L_0003D184:
    slw r28, r4, r3
    and. r0, r6, r28
    bne L_0003D1B4
    slwi r0, r3, 1
    mr r3, r30
    add r4, r29, r0
    lha r4, 0x4(r4)
    bl fn_11_35DFC
    lha r0, 0x18(r29)
    or r0, r0, r28
    sth r0, 0x18(r29)
    b L_0003D438
    L_0003D1B4:
    subic. r3, r3, 0x1
    bge L_0003D184
    li r3, 0x9
    b L_0003D184
    L_0003D1C4:
    lwz r0, 0x1c(r29)
    cmpwi r0, 0x0
    beq L_0003D228
    cmplwi r31, 0x0
    bne L_0003D1E0
    li r3, 0x0
    b L_0003D218
    L_0003D1E0:
    lha r0, 0x2(r31)
    addi r3, r31, 0x20
    mtctr r0
    cmpwi r0, 0x0
    ble L_0003D214
    L_0003D1F4:
    cmplw r3, r29
    beq L_0003D20C
    lha r0, 0x0(r3)
    cmpwi r0, 0xa
    bne L_0003D20C
    b L_0003D218
    L_0003D20C:
    addi r3, r3, 0x20
    bdnz L_0003D1F4
    L_0003D214:
    li r3, 0x0
    L_0003D218:
    cmplwi r3, 0x0
    beq L_0003D228
    mr r29, r3
    b L_0003D148
    L_0003D228:
    li r3, 0x0
    bl fn_80015AB8
    lis r4, 0x6666
    addi r0, r4, 0x6667
    mulhw r0, r0, r3
    srawi r0, r0, 2
    srwi r4, r0, 31
    add r0, r0, r4
    mulli r0, r0, 0xa
    subf r0, r0, r3
    mr r3, r30
    slwi r0, r0, 1
    add r4, r29, r0
    lha r4, 0x4(r4)
    bl fn_11_35DFC
    b L_0003D438
    L_0003D268:
    li r5, 0x0
    mr r4, r29
    L_0003D270:
    lha r0, 0x18(r4)
    cmpwi r0, 0x3ff
    beq L_0003D280
    li r5, 0x1
    L_0003D280:
    lwz r0, 0x1c(r4)
    cmpwi r0, 0x0
    beq L_0003D2E0
    cmplwi r31, 0x0
    bne L_0003D29C
    li r3, 0x0
    b L_0003D2D4
    L_0003D29C:
    lha r0, 0x2(r31)
    addi r3, r31, 0x20
    mtctr r0
    cmpwi r0, 0x0
    ble L_0003D2D0
    L_0003D2B0:
    cmplw r3, r4
    beq L_0003D2C8
    lha r0, 0x0(r3)
    cmpwi r0, 0xa
    bne L_0003D2C8
    b L_0003D2D4
    L_0003D2C8:
    addi r3, r3, 0x20
    bdnz L_0003D2B0
    L_0003D2D0:
    li r3, 0x0
    L_0003D2D4:
    cmplwi r3, 0x0
    mr r4, r3
    bne L_0003D270
    L_0003D2E0:
    cmpwi r5, 0x0
    bne L_0003D348
    li r3, 0x0
    sth r3, 0x18(r29)
    lwz r0, 0x1c(r29)
    cmpwi r0, 0x0
    beq L_0003D438
    cmplwi r31, 0x0
    bne L_0003D308
    b L_0003D340
    L_0003D308:
    lha r0, 0x2(r31)
    addi r3, r31, 0x20
    mtctr r0
    cmpwi r0, 0x0
    ble L_0003D33C
    L_0003D31C:
    cmplw r3, r29
    beq L_0003D334
    lha r0, 0x0(r3)
    cmpwi r0, 0xa
    bne L_0003D334
    b L_0003D340
    L_0003D334:
    addi r3, r3, 0x20
    bdnz L_0003D31C
    L_0003D33C:
    li r3, 0x0
    L_0003D340:
    cmplwi r3, 0x0
    beq L_0003D438
    L_0003D348:
    lha r0, 0x18(r29)
    cmpwi r0, 0x3ff
    beq L_0003D398
    li r28, 0x0
    b L_0003D364
    L_0003D35C:
    srawi r0, r0, 1
    addi r28, r28, 0x1
    L_0003D364:
    cmpwi r0, 0x0
    bne L_0003D35C
    slwi r0, r28, 1
    mr r3, r30
    add r4, r29, r0
    lha r4, 0x4(r4)
    bl fn_11_35DFC
    li r0, 0x1
    lha r3, 0x18(r29)
    slw r0, r0, r28
    or r0, r3, r0
    sth r0, 0x18(r29)
    b L_0003D438
    L_0003D398:
    lwz r0, 0x1c(r29)
    cmpwi r0, 0x0
    beq L_0003D3FC
    cmplwi r31, 0x0
    bne L_0003D3B4
    li r3, 0x0
    b L_0003D3EC
    L_0003D3B4:
    lha r0, 0x2(r31)
    addi r3, r31, 0x20
    mtctr r0
    cmpwi r0, 0x0
    ble L_0003D3E8
    L_0003D3C8:
    cmplw r3, r29
    beq L_0003D3E0
    lha r0, 0x0(r3)
    cmpwi r0, 0xa
    bne L_0003D3E0
    b L_0003D3EC
    L_0003D3E0:
    addi r3, r3, 0x20
    bdnz L_0003D3C8
    L_0003D3E8:
    li r3, 0x0
    L_0003D3EC:
    cmplwi r3, 0x0
    beq L_0003D3FC
    mr r29, r3
    b L_0003D348
    L_0003D3FC:
    li r3, 0x0
    bl fn_80015AB8
    lis r4, 0x6666
    addi r0, r4, 0x6667
    mulhw r0, r0, r3
    srawi r0, r0, 2
    srwi r4, r0, 31
    add r0, r0, r4
    mulli r0, r0, 0xa
    subf r0, r0, r3
    mr r3, r30
    slwi r0, r0, 1
    add r4, r29, r0
    lha r4, 0x4(r4)
    bl fn_11_35DFC
    L_0003D438:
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
    lmw r25, -0x6c(r10)
    lwz r0, 0x4(r10)
    mtlr r0
    mr r1, r10
    blr
}
