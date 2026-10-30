#include "types.h"

extern void fn_14_348C();
extern void fn_14_34B0();
extern void fn_14_3510();
extern void fn_80011CCC();
extern void fn_800148BC();
extern void fn_80015884();
extern void fn_800159AC();
extern void fn_8002010C();
extern void fn_80025494();
extern void fn_8003CFD0();
extern void fn_8003D1D4();
extern void fn_8003D8A8();
extern void fn_800D335C();
extern void fn_8015CD34();
extern void fn_8015CD98();
extern void fn_8015D1C4();
extern void fn_8015D214();
extern void fn_8015D25C();
extern void fn_8015D974();
extern void fn_8015FFD4();
extern u8 lbl_14_bss_0[];
extern u8 lbl_14_rodata_114[];
extern u8 lbl_14_rodata_118[];
extern u8 lbl_14_rodata_11C[];
extern u8 lbl_14_rodata_134[];
extern u8 lbl_14_rodata_138[];
extern u8 lbl_14_rodata_13C[];
extern u8 lbl_14_rodata_140[];
extern u8 lbl_14_rodata_144[];
extern u8 lbl_14_rodata_148[];
extern u8 lbl_14_rodata_14C[];
extern u8 lbl_14_rodata_150[];
extern u8 lbl_14_rodata_154[];
extern u8 lbl_14_rodata_158[];
extern u8 lbl_14_rodata_15C[];
extern u8 lbl_14_rodata_160[];
extern u8 lbl_14_rodata_164[];
extern u8 lbl_14_rodata_168[];
extern u8 lbl_14_rodata_16C[];
extern u8 lbl_14_rodata_170[];
extern u8 lbl_14_rodata_174[];
extern u8 lbl_14_rodata_178[];
extern u8 lbl_14_rodata_17C[];
extern u8 lbl_14_rodata_180[];
extern u8 lbl_14_rodata_7C[];
extern u8 lbl_14_rodata_A8[];
extern u8 lbl_14_rodata_AC[];
extern u8 lbl_14_rodata_C0[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802B2900[];
extern void memcpy();
extern void memset();

asm void fn_14_1F38(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x150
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
    stmw r27, -0x64(r12)
    lis r4, lbl_802A2B60@ha
    mr r31, r3
    addi r3, r4, lbl_802A2B60@l
    lhz r0, 0x148(r3)
    clrlwi. r0, r0, 31
    bne L_00002ADC
    lbz r0, 0x101(r31)
    cmpwi r0, 0x1
    beq L_00001FCC
    bge L_00001FB0
    cmpwi r0, 0x0
    bge L_00001FBC
    b L_00002084
    L_00001FB0:
    cmpwi r0, 0x3
    bge L_00002084
    b L_00002018
    L_00001FBC:
    bl fn_8015D1C4
    addi r3, r31, 0x40
    bl fn_8003D8A8
    b L_00002084
    L_00001FCC:
    lwz r3, 0x10(r31)
    addi r3, r3, 0x40
    bl fn_8015D214
    lbz r4, 0x100(r31)
    addi r3, r1, 0x90
    lwz r5, 0x10(r31)
    neg r0, r4
    or r0, r0, r4
    srawi r4, r0, 31
    addi r0, r4, 0x5
    mulli r4, r0, 0x30
    addi r4, r4, 0xf4
    add r4, r5, r4
    bl fn_80011CCC
    addi r3, r1, 0x90
    bl fn_8015D974
    addi r3, r31, 0x40
    bl fn_8003D8A8
    b L_00002084
    L_00002018:
    lwz r3, 0x10(r31)
    addi r3, r3, 0x40
    bl fn_8015D214
    lbz r4, 0x100(r31)
    addi r3, r1, 0x90
    lwz r5, 0x10(r31)
    neg r0, r4
    or r0, r0, r4
    srawi r4, r0, 31
    addi r0, r4, 0x5
    mulli r4, r0, 0x30
    addi r4, r4, 0xf4
    add r4, r5, r4
    bl fn_80011CCC
    addi r3, r1, 0x90
    bl fn_8015D974
    addi r3, r1, 0x90
    bl fn_8015D25C
    lfs f0, 0xc0(r1)
    stfs f0, 0x80(r31)
    lfs f0, 0xc4(r1)
    stfs f0, 0x84(r31)
    lfs f0, 0xc8(r1)
    stfs f0, 0x88(r31)
    bl fn_8015D1C4
    addi r3, r31, 0x40
    bl fn_8003D8A8
    L_00002084:
    lbz r0, 0x109(r31)
    cmplwi r0, 0x0
    beq L_00002108
    li r0, 0x0
    stb r0, 0x109(r31)
    bl fn_8015CD34
    lwz r4, 0x140(r31)
    addi r3, r1, 0x90
    addi r4, r4, 0x450
    bl fn_80011CCC
    addi r3, r1, 0x90
    bl fn_8015D974
    addi r3, r1, 0x90
    bl fn_8015D25C
    bl fn_8015CD98
    lfs f1, 0xc0(r1)
    lis r3, lbl_14_rodata_134@ha
    lfs f2, 0xc4(r1)
    addi r4, r3, lbl_14_rodata_134@l
    lfs f0, 0xc8(r1)
    addi r3, r1, 0x18
    stfs f1, 0x2c(r1)
    addi r7, r1, 0x2c
    lfs f1, 0x0(r4)
    li r4, 0x0
    stfs f2, 0x30(r1)
    li r5, 0x0
    li r6, 0x1e4
    li r8, 0x0
    stfs f0, 0x34(r1)
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    L_00002108:
    lha r4, 0x10c(r31)
    cmpwi r4, 0x9
    bge L_00002124
    cmpwi r4, 0x6
    beq L_00002138
    bge L_000023CC
    b L_00002ADC
    L_00002124:
    cmpwi r4, 0xd
    bge L_00002ADC
    cmpwi r4, 0xb
    bge L_000028C4
    b L_00002648
    L_00002138:
    lbz r0, 0x103(r31)
    cmplwi r0, 0x0
    beq L_0000216C
    lis r3, lbl_14_rodata_138@ha
    lfs f1, 0x114(r31)
    lfs f0, lbl_14_rodata_138@l(r3)
    fcmpo cr0, f1, f0
    ble L_0000216C
    lis r3, lbl_14_rodata_13C@ha
    li r0, 0x0
    stb r0, 0x103(r31)
    lfs f0, lbl_14_rodata_13C@l(r3)
    stfs f0, 0x104(r31)
    L_0000216C:
    lis r3, lbl_14_rodata_140@ha
    lfs f1, 0x114(r31)
    lfs f0, lbl_14_rodata_140@l(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_0000234C
    lis r3, lbl_14_rodata_144@ha
    lfs f0, lbl_14_rodata_144@l(r3)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_0000234C
    lwz r4, 0x140(r31)
    addi r3, r1, 0x90
    addi r4, r4, 0xc0
    bl fn_80011CCC
    addi r3, r1, 0x50
    addi r4, r1, 0x90
    addi r5, r31, 0x40
    bl fn_800148BC
    lis r6, lbl_14_rodata_A8@ha
    lis r5, lbl_14_rodata_114@ha
    lis r4, lbl_14_rodata_118@ha
    addi r3, r1, 0x38
    addi r7, r6, lbl_14_rodata_A8@l
    addi r6, r5, lbl_14_rodata_114@l
    addi r5, r4, lbl_14_rodata_118@l
    lfs f2, 0x0(r7)
    lfs f1, 0x0(r6)
    addi r4, r1, 0x44
    lfs f0, 0x0(r5)
    addi r5, r1, 0x50
    stfs f2, 0x44(r1)
    stfs f1, 0x48(r1)
    stfs f0, 0x4c(r1)
    bl fn_80015884
    lis r3, lbl_14_bss_0@ha
    li r4, 0x0
    addi r3, r3, lbl_14_bss_0@l
    li r5, 0x2c
    bl memset
    lis r3, lbl_14_rodata_11C@ha
    lis r5, lbl_14_bss_0@ha
    addi r4, r3, lbl_14_rodata_11C@l
    lfs f3, 0x38(r1)
    lfs f0, 0x0(r4)
    addi r3, r5, lbl_14_bss_0@l
    lfs f2, 0x3c(r1)
    li r6, 0x2f0
    lfs f1, 0x40(r1)
    li r5, 0x1
    li r4, 0x40
    li r0, 0x5
    stw r31, 0x0(r3)
    stw r6, 0x24(r3)
    stb r5, 0x20(r3)
    stfs f3, 0x4(r3)
    stfs f2, 0x8(r3)
    stfs f1, 0xc(r3)
    stfs f0, 0x10(r3)
    sth r4, 0x28(r3)
    stb r0, 0x2a(r3)
    bl fn_80025494
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x100
    bl fn_8003D1D4
    mr. r29, r3
    beq L_00002340
    li r3, 0x640
    bl fn_8015FFD4
    stw r3, 0xe8(r29)
    lwz r0, 0xe8(r29)
    cmplwi r0, 0x0
    beq L_00002330
    lwz r28, 0x10(r29)
    mr r3, r29
    li r4, 0x1
    li r5, 0x0
    bl fn_8002010C
    lwz r0, 0xa8(r28)
    addi r3, r29, 0x40
    addi r4, r28, 0x40
    stw r0, 0xa8(r29)
    bl fn_800159AC
    addi r3, r29, 0xc0
    addi r4, r28, 0x118
    li r5, 0x24
    bl memcpy
    lwz r0, 0x13c(r28)
    li r5, 0x640
    stw r0, 0xe4(r29)
    lwz r3, 0xe8(r29)
    lwz r4, 0x140(r28)
    bl memcpy
    lis r3, lbl_14_rodata_A8@ha
    li r0, 0x2
    lfs f0, lbl_14_rodata_A8@l(r3)
    lis r5, fn_14_3510@ha
    stw r0, 0xf0(r29)
    addi r6, r5, fn_14_3510@l
    lis r4, fn_14_34B0@ha
    lis r3, fn_14_348C@ha
    stfs f0, 0xec(r29)
    li r5, 0x0
    addi r4, r4, fn_14_34B0@l
    addi r0, r3, fn_14_348C@l
    stw r6, 0x20(r29)
    stw r5, 0x24(r29)
    stw r4, 0x2c(r29)
    stw r0, 0x28(r29)
    b L_00002340
    L_00002330:
    lis r3, lbl_802B2900@ha
    mr r4, r29
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    L_00002340:
    li r0, 0x0
    stb r0, 0x10b(r31)
    b L_00002ADC
    L_0000234C:
    lbz r0, 0x100(r31)
    cmplwi r0, 0x0
    beq L_00002ADC
    lbz r0, 0x10b(r31)
    cmplwi r0, 0x0
    bne L_00002ADC
    lis r3, lbl_14_rodata_144@ha
    lfs f0, lbl_14_rodata_144@l(r3)
    fcmpo cr0, f1, f0
    ble L_00002ADC
    lis r4, lbl_14_rodata_7C@ha
    lwzu r7, lbl_14_rodata_7C@l(r4)
    lis r3, lbl_14_rodata_148@ha
    mr r5, r31
    lwz r8, 0x4(r4)
    addi r6, r3, lbl_14_rodata_148@l
    lwz r0, 0x8(r4)
    addi r3, r1, 0x10
    stw r7, 0x20(r1)
    addi r4, r31, 0x164
    lfs f1, 0x0(r6)
    addi r7, r1, 0x20
    stw r8, 0x24(r1)
    li r6, 0x13f
    li r8, 0x0
    li r9, 0x0
    stw r0, 0x28(r1)
    li r10, 0x1
    bl fn_800D335C
    li r0, 0x1
    stb r0, 0x10b(r31)
    b L_00002ADC
    L_000023CC:
    lbz r0, 0x103(r31)
    cmplwi r0, 0x0
    beq L_00002428
    lis r3, lbl_14_rodata_14C@ha
    lfs f1, 0x114(r31)
    lfs f0, lbl_14_rodata_14C@l(r3)
    fcmpo cr0, f1, f0
    ble L_00002428
    cmpwi r4, 0x7
    bne L_00002400
    lbz r0, 0x100(r31)
    cmplwi r0, 0x0
    beq L_00002414
    L_00002400:
    cmpwi r4, 0x8
    bne L_00002428
    lbz r0, 0x100(r31)
    cmplwi r0, 0x1
    bne L_00002428
    L_00002414:
    lis r3, lbl_14_rodata_150@ha
    li r0, 0x0
    lfs f0, lbl_14_rodata_150@l(r3)
    stfs f0, 0x104(r31)
    stb r0, 0x103(r31)
    L_00002428:
    lis r3, lbl_14_rodata_154@ha
    lfs f1, 0x114(r31)
    lfs f0, lbl_14_rodata_154@l(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00002ADC
    lis r3, lbl_14_rodata_158@ha
    lfs f0, lbl_14_rodata_158@l(r3)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00002ADC
    lwz r4, 0x140(r31)
    addi r3, r1, 0x90
    lbz r28, 0x100(r31)
    addi r4, r4, 0xc0
    bl fn_80011CCC
    addi r3, r1, 0x50
    addi r4, r1, 0x90
    addi r5, r31, 0x40
    bl fn_800148BC
    lha r0, 0x10c(r31)
    cmpwi r0, 0x7
    bne L_00002488
    subfic r28, r28, 0x1
    L_00002488:
    cmpwi r28, 0x0
    beq L_00002ADC
    lis r7, lbl_14_rodata_11C@ha
    lis r6, lbl_14_rodata_C0@ha
    lis r5, lbl_14_rodata_114@ha
    lis r4, lbl_14_rodata_15C@ha
    lis r3, lbl_14_rodata_160@ha
    lis r8, lbl_14_bss_0@ha
    addi r30, r8, lbl_14_bss_0@l
    lfs f31, lbl_14_rodata_11C@l(r7)
    lfd f30, lbl_14_rodata_C0@l(r6)
    mr r28, r30
    lfs f29, lbl_14_rodata_114@l(r5)
    li r27, 0x0
    lfs f28, lbl_14_rodata_15C@l(r4)
    lis r29, 0x4330
    lfs f27, lbl_14_rodata_160@l(r3)
    L_000024CC:
    subi r0, r27, 0x2
    stw r29, 0xd0(r1)
    xoris r0, r0, 0x8000
    addi r3, r1, 0x38
    stw r0, 0xd4(r1)
    addi r4, r1, 0x44
    addi r5, r1, 0x50
    lfd f0, 0xd0(r1)
    stfs f29, 0x48(r1)
    fsubs f0, f0, f30
    stfs f28, 0x4c(r1)
    fmuls f0, f31, f0
    stfs f0, 0x44(r1)
    bl fn_80015884
    mr r3, r30
    li r4, 0x0
    li r5, 0x2c
    bl memset
    lfs f2, 0x38(r1)
    li r6, 0x2f0
    lfs f1, 0x3c(r1)
    li r5, 0x1
    lfs f0, 0x40(r1)
    li r4, 0x40
    li r0, 0x5
    stw r31, 0x0(r30)
    mr r3, r28
    stw r6, 0x24(r30)
    stb r5, 0x20(r30)
    stfs f2, 0x4(r30)
    stfs f1, 0x8(r30)
    stfs f0, 0xc(r30)
    stfs f27, 0x10(r30)
    sth r4, 0x28(r30)
    stb r0, 0x2a(r30)
    bl fn_80025494
    addi r27, r27, 0x1
    cmpwi r27, 0x5
    blt L_000024CC
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x100
    bl fn_8003D1D4
    mr. r29, r3
    beq L_00002ADC
    li r3, 0x640
    bl fn_8015FFD4
    stw r3, 0xe8(r29)
    lwz r0, 0xe8(r29)
    cmplwi r0, 0x0
    beq L_00002634
    lwz r28, 0x10(r29)
    mr r3, r29
    li r4, 0x1
    li r5, 0x0
    bl fn_8002010C
    lwz r0, 0xa8(r28)
    addi r3, r29, 0x40
    addi r4, r28, 0x40
    stw r0, 0xa8(r29)
    bl fn_800159AC
    addi r3, r29, 0xc0
    addi r4, r28, 0x118
    li r5, 0x24
    bl memcpy
    lwz r0, 0x13c(r28)
    li r5, 0x640
    stw r0, 0xe4(r29)
    lwz r3, 0xe8(r29)
    lwz r4, 0x140(r28)
    bl memcpy
    lis r3, lbl_14_rodata_A8@ha
    li r0, 0x2
    lfs f0, lbl_14_rodata_A8@l(r3)
    lis r5, fn_14_3510@ha
    stw r0, 0xf0(r29)
    addi r6, r5, fn_14_3510@l
    lis r4, fn_14_34B0@ha
    lis r3, fn_14_348C@ha
    stfs f0, 0xec(r29)
    li r5, 0x0
    addi r4, r4, fn_14_34B0@l
    addi r0, r3, fn_14_348C@l
    stw r6, 0x20(r29)
    stw r5, 0x24(r29)
    stw r4, 0x2c(r29)
    stw r0, 0x28(r29)
    b L_00002ADC
    L_00002634:
    lis r3, lbl_802B2900@ha
    mr r4, r29
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    b L_00002ADC
    L_00002648:
    lbz r0, 0x103(r31)
    cmplwi r0, 0x0
    beq L_000026A4
    lis r3, lbl_14_rodata_164@ha
    lfs f1, 0x114(r31)
    lfs f0, lbl_14_rodata_164@l(r3)
    fcmpo cr0, f1, f0
    ble L_000026A4
    cmpwi r4, 0x9
    bne L_0000267C
    lbz r0, 0x100(r31)
    cmplwi r0, 0x0
    beq L_00002690
    L_0000267C:
    cmpwi r4, 0xa
    bne L_000026A4
    lbz r0, 0x100(r31)
    cmplwi r0, 0x1
    bne L_000026A4
    L_00002690:
    lis r3, lbl_14_rodata_168@ha
    li r0, 0x0
    lfs f0, lbl_14_rodata_168@l(r3)
    stfs f0, 0x104(r31)
    stb r0, 0x103(r31)
    L_000026A4:
    lis r3, lbl_14_rodata_140@ha
    lfs f1, 0x114(r31)
    lfs f0, lbl_14_rodata_140@l(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00002ADC
    lis r3, lbl_14_rodata_16C@ha
    lfs f0, lbl_14_rodata_16C@l(r3)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00002ADC
    lwz r4, 0x140(r31)
    addi r3, r1, 0x90
    lbz r27, 0x100(r31)
    addi r4, r4, 0xc0
    bl fn_80011CCC
    addi r3, r1, 0x50
    addi r4, r1, 0x90
    addi r5, r31, 0x40
    bl fn_800148BC
    lha r0, 0x10c(r31)
    cmpwi r0, 0x9
    bne L_00002704
    subfic r27, r27, 0x1
    L_00002704:
    cmpwi r27, 0x0
    beq L_00002ADC
    lis r7, lbl_14_rodata_11C@ha
    lis r6, lbl_14_rodata_C0@ha
    lis r5, lbl_14_rodata_114@ha
    lis r4, lbl_14_rodata_AC@ha
    lis r3, lbl_14_rodata_170@ha
    lis r8, lbl_14_bss_0@ha
    addi r28, r8, lbl_14_bss_0@l
    lfs f27, lbl_14_rodata_11C@l(r7)
    lfd f28, lbl_14_rodata_C0@l(r6)
    mr r30, r28
    lfs f29, lbl_14_rodata_114@l(r5)
    li r27, 0x0
    lfs f30, lbl_14_rodata_AC@l(r4)
    lis r29, 0x4330
    lfs f31, lbl_14_rodata_170@l(r3)
    L_00002748:
    subi r0, r27, 0x1
    stw r29, 0xd0(r1)
    xoris r0, r0, 0x8000
    addi r3, r1, 0x38
    stw r0, 0xd4(r1)
    addi r4, r1, 0x44
    addi r5, r1, 0x50
    lfd f0, 0xd0(r1)
    stfs f29, 0x48(r1)
    fsubs f0, f0, f28
    stfs f30, 0x4c(r1)
    fmuls f0, f27, f0
    stfs f0, 0x44(r1)
    bl fn_80015884
    mr r3, r28
    li r4, 0x0
    li r5, 0x2c
    bl memset
    lfs f2, 0x38(r1)
    li r6, 0x2f0
    lfs f1, 0x3c(r1)
    li r5, 0x1
    lfs f0, 0x40(r1)
    li r4, 0x40
    li r0, 0x5
    stw r31, 0x0(r28)
    mr r3, r30
    stw r6, 0x24(r28)
    stb r5, 0x20(r28)
    stfs f2, 0x4(r28)
    stfs f1, 0x8(r28)
    stfs f0, 0xc(r28)
    stfs f31, 0x10(r28)
    sth r4, 0x28(r28)
    stb r0, 0x2a(r28)
    bl fn_80025494
    addi r27, r27, 0x1
    cmpwi r27, 0x3
    blt L_00002748
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x100
    bl fn_8003D1D4
    mr. r29, r3
    beq L_00002ADC
    li r3, 0x640
    bl fn_8015FFD4
    stw r3, 0xe8(r29)
    lwz r0, 0xe8(r29)
    cmplwi r0, 0x0
    beq L_000028B0
    lwz r28, 0x10(r29)
    mr r3, r29
    li r4, 0x1
    li r5, 0x0
    bl fn_8002010C
    lwz r0, 0xa8(r28)
    addi r3, r29, 0x40
    addi r4, r28, 0x40
    stw r0, 0xa8(r29)
    bl fn_800159AC
    addi r3, r29, 0xc0
    addi r4, r28, 0x118
    li r5, 0x24
    bl memcpy
    lwz r0, 0x13c(r28)
    li r5, 0x640
    stw r0, 0xe4(r29)
    lwz r3, 0xe8(r29)
    lwz r4, 0x140(r28)
    bl memcpy
    lis r3, lbl_14_rodata_A8@ha
    li r0, 0x2
    lfs f0, lbl_14_rodata_A8@l(r3)
    lis r5, fn_14_3510@ha
    stw r0, 0xf0(r29)
    addi r6, r5, fn_14_3510@l
    lis r4, fn_14_34B0@ha
    lis r3, fn_14_348C@ha
    stfs f0, 0xec(r29)
    li r5, 0x0
    addi r4, r4, fn_14_34B0@l
    addi r0, r3, fn_14_348C@l
    stw r6, 0x20(r29)
    stw r5, 0x24(r29)
    stw r4, 0x2c(r29)
    stw r0, 0x28(r29)
    b L_00002ADC
    L_000028B0:
    lis r3, lbl_802B2900@ha
    mr r4, r29
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    b L_00002ADC
    L_000028C4:
    lis r3, lbl_14_rodata_134@ha
    lfs f1, 0x114(r31)
    lfs f0, lbl_14_rodata_134@l(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00002ADC
    lis r3, lbl_14_rodata_174@ha
    lfs f0, lbl_14_rodata_174@l(r3)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00002ADC
    lwz r4, 0x140(r31)
    addi r3, r1, 0x90
    lbz r27, 0x100(r31)
    addi r4, r4, 0xc0
    bl fn_80011CCC
    addi r3, r1, 0x50
    addi r4, r1, 0x90
    addi r5, r31, 0x40
    bl fn_800148BC
    lha r0, 0x10c(r31)
    cmpwi r0, 0xb
    bne L_00002924
    subfic r27, r27, 0x1
    L_00002924:
    cmpwi r27, 0x0
    beq L_00002ADC
    lbz r0, 0x100(r31)
    cmplwi r0, 0x0
    beq L_00002960
    lis r5, lbl_14_rodata_178@ha
    lis r4, lbl_14_rodata_114@ha
    lis r3, lbl_14_rodata_17C@ha
    lfs f2, lbl_14_rodata_178@l(r5)
    lfs f1, lbl_14_rodata_114@l(r4)
    lfs f0, lbl_14_rodata_17C@l(r3)
    stfs f2, 0x44(r1)
    stfs f1, 0x48(r1)
    stfs f0, 0x4c(r1)
    b L_00002984
    L_00002960:
    lis r5, lbl_14_rodata_180@ha
    lis r4, lbl_14_rodata_114@ha
    lis r3, lbl_14_rodata_17C@ha
    lfs f2, lbl_14_rodata_180@l(r5)
    lfs f1, lbl_14_rodata_114@l(r4)
    lfs f0, lbl_14_rodata_17C@l(r3)
    stfs f2, 0x44(r1)
    stfs f1, 0x48(r1)
    stfs f0, 0x4c(r1)
    L_00002984:
    addi r3, r1, 0x38
    addi r4, r1, 0x44
    addi r5, r1, 0x50
    bl fn_80015884
    lis r3, lbl_14_bss_0@ha
    li r4, 0x0
    addi r3, r3, lbl_14_bss_0@l
    li r5, 0x2c
    bl memset
    lis r3, lbl_14_rodata_160@ha
    lis r5, lbl_14_bss_0@ha
    addi r4, r3, lbl_14_rodata_160@l
    lfs f3, 0x38(r1)
    lfs f0, 0x0(r4)
    addi r3, r5, lbl_14_bss_0@l
    lfs f2, 0x3c(r1)
    li r6, 0x2f0
    lfs f1, 0x40(r1)
    li r5, 0x1
    li r4, 0x40
    li r0, 0x5
    stw r31, 0x0(r3)
    stw r6, 0x24(r3)
    stb r5, 0x20(r3)
    stfs f3, 0x4(r3)
    stfs f2, 0x8(r3)
    stfs f1, 0xc(r3)
    stfs f0, 0x10(r3)
    sth r4, 0x28(r3)
    stb r0, 0x2a(r3)
    bl fn_80025494
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x100
    bl fn_8003D1D4
    mr. r29, r3
    beq L_00002ADC
    li r3, 0x640
    bl fn_8015FFD4
    stw r3, 0xe8(r29)
    lwz r0, 0xe8(r29)
    cmplwi r0, 0x0
    beq L_00002ACC
    lwz r28, 0x10(r29)
    mr r3, r29
    li r4, 0x1
    li r5, 0x0
    bl fn_8002010C
    lwz r0, 0xa8(r28)
    addi r3, r29, 0x40
    addi r4, r28, 0x40
    stw r0, 0xa8(r29)
    bl fn_800159AC
    addi r3, r29, 0xc0
    addi r4, r28, 0x118
    li r5, 0x24
    bl memcpy
    lwz r0, 0x13c(r28)
    li r5, 0x640
    stw r0, 0xe4(r29)
    lwz r3, 0xe8(r29)
    lwz r4, 0x140(r28)
    bl memcpy
    lis r3, lbl_14_rodata_A8@ha
    li r0, 0x2
    lfs f0, lbl_14_rodata_A8@l(r3)
    lis r5, fn_14_3510@ha
    stw r0, 0xf0(r29)
    addi r6, r5, fn_14_3510@l
    lis r4, fn_14_34B0@ha
    lis r3, fn_14_348C@ha
    stfs f0, 0xec(r29)
    li r5, 0x0
    addi r4, r4, fn_14_34B0@l
    addi r0, r3, fn_14_348C@l
    stw r6, 0x20(r29)
    stw r5, 0x24(r29)
    stw r4, 0x2c(r29)
    stw r0, 0x28(r29)
    b L_00002ADC
    L_00002ACC:
    lis r3, lbl_802B2900@ha
    mr r4, r29
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    L_00002ADC:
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
    lmw r27, -0x64(r10)
    lwz r0, 0x4(r10)
    mtlr r0
    mr r1, r10
    blr
}
