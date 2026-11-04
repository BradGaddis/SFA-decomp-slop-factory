#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 jumptable_11_data_1068[];
extern u8 lbl_11_rodata_AD8[];
extern u8 lbl_11_rodata_ADC[];
extern u8 lbl_11_rodata_AE0[];
extern u8 lbl_11_rodata_AE4[];
extern u8 lbl_11_rodata_AE8[];
extern u8 lbl_11_rodata_AEC[];
extern u8 lbl_11_rodata_AF0[];
extern u8 lbl_11_rodata_AF4[];
extern u8 lbl_11_rodata_AF8[];
extern u8 lbl_11_rodata_AFC[];
extern u8 lbl_11_rodata_B00[];
extern u8 lbl_11_rodata_B04[];
extern u8 lbl_11_rodata_B08[];
extern u8 lbl_11_rodata_B10[];
extern u8 lbl_80385AF4[];
extern u8 lbl_80385B00[];
extern u8 lbl_80386450[];
extern void fn_800284DC(void);
extern void fn_80061F84(void);
extern void fn_800CF3D0(void);
extern void fn_801269FC(void);
extern void fn_8015CD34(void);
extern void fn_8015CD98(void);
extern void fn_8015D1C4(void);
extern void fn_8015D2A4(void);
extern void fn_8015D484(void);
extern void fn_8015E8A8(void);
extern void fn_8015E904(void);
extern void fn_8015EAE8(void);
extern void fn_8015ECE4(void);
extern void fn_8015F068(void);
extern void fn_8015F1BC(void);
extern void fn_8015F430(void);
extern void fn_801F6038(void);

asm void fn_11_FB70(void) {
    nofralloc
    stwu r1, -0x190(r1)
    mflr r0
    stw r0, 0x194(r1)
    stfd f31, 0x180(r1)
    psq_st f31, 0x188(r1), 0, 0
    stfd f30, 0x170(r1)
    psq_st f30, 0x178(r1), 0, 0
    stw r31, 0x16c(r1)
    stw r30, 0x168(r1)
    stw r29, 0x164(r1)
    stw r28, 0x160(r1)
    mr r31, r3
    lwz r0, 0x34(r3)
    cmplwi r0, 0x14
    bgt L_000105D4
    lis r3, jumptable_11_data_1068@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_11_data_1068@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    addi r4, r1, 0x98
    li r3, 0x0
    bl fn_801269FC
    addi r3, r1, 0x8c
    addi r4, r1, 0x98
    addi r5, r31, 0x80
    bl fn_8015E8A8
    addi r3, r1, 0x8c
    bl fn_8015ECE4
    lis r3, lbl_11_rodata_AE4@ha
    fmr f31, f1
    lfs f0, lbl_11_rodata_AE4@l(r3)
    fcmpo cr0, f31, f0
    ble L_0000FC04
    li r0, 0x0
    b L_0000FCD4
    L_0000FC04:
    lfs f1, 0x8c(r1)
    lfs f2, 0x94(r1)
    bl fn_8015F1BC
    lis r3, lbl_11_rodata_AE4@ha
    lfs f30, lbl_11_rodata_AE4@l(r3)
    fcmpo cr0, f31, f30
    ble L_0000FC24
    b L_0000FC28
    L_0000FC24:
    fmr f30, f31
    L_0000FC28:
    addi r4, r1, 0x68
    li r3, 0x0
    bl fn_801269FC
    addi r3, r1, 0x50
    addi r4, r1, 0x68
    addi r5, r31, 0x80
    bl fn_8015E8A8
    lis r3, lbl_11_rodata_ADC@ha
    lfs f0, lbl_11_rodata_ADC@l(r3)
    fcmpo cr0, f30, f0
    cror eq, lt, eq
    bne L_0000FC64
    addi r3, r1, 0x50
    bl fn_8015ECE4
    fmr f30, f1
    L_0000FC64:
    addi r3, r1, 0x50
    mr r4, r3
    bl fn_8015E904
    lfs f0, 0x80(r31)
    lis r3, lbl_11_rodata_AE0@ha
    addi r4, r3, lbl_11_rodata_AE0@l
    fmr f2, f30
    stfs f0, 0x5c(r1)
    addi r3, r1, 0x5c
    lfs f1, 0x0(r4)
    addi r4, r1, 0x50
    lfs f0, 0x84(r31)
    addi r5, r1, 0x10c
    li r6, 0x0
    stfs f0, 0x60(r1)
    fadds f0, f0, f1
    li r7, 0x20
    lfs f3, 0x88(r31)
    stfs f3, 0x64(r1)
    stfs f0, 0x60(r1)
    bl fn_80061F84
    lis r3, lbl_11_rodata_ADC@ha
    lfs f0, lbl_11_rodata_ADC@l(r3)
    fcmpo cr0, f1, f0
    ble L_0000FCD0
    li r0, 0x1
    b L_0000FCD4
    L_0000FCD0:
    li r0, 0x0
    L_0000FCD4:
    lis r3, lbl_11_rodata_AE8@ha
    clrlwi r0, r0, 24
    stw r0, 0x14c(r31)
    lfs f0, lbl_11_rodata_AE8@l(r3)
    stfs f0, 0x11c(r31)
    lwz r3, 0x17c(r31)
    lwz r0, 0x158(r31)
    cmpw r3, r0
    ble L_0000FD0C
    li r3, 0xa
    li r0, 0x1
    stw r3, 0x34(r31)
    stw r0, 0x154(r31)
    b L_000105D4
    L_0000FD0C:
    lis r4, lbl_80385B00@ha
    lis r3, lbl_11_rodata_ADC@ha
    lfs f2, 0x128(r31)
    lfs f1, lbl_80385B00@l(r4)
    lfs f0, lbl_11_rodata_ADC@l(r3)
    fsubs f1, f2, f1
    fcmpo cr0, f1, f0
    stfs f1, 0x128(r31)
    cror eq, lt, eq
    bne L_000105D4
    stfs f0, 0x128(r31)
    lwz r0, 0x14c(r31)
    cmplwi r0, 0x0
    beq L_0000FD58
    li r3, 0xa
    li r0, 0x0
    stw r3, 0x34(r31)
    stw r0, 0x154(r31)
    b L_000105D4
    L_0000FD58:
    lwz r0, 0x150(r31)
    cmplwi r0, 0x0
    beq L_0000FD78
    li r3, 0xa
    li r0, 0x1
    stw r3, 0x34(r31)
    stw r0, 0x154(r31)
    b L_000105D4
    L_0000FD78:
    lwz r0, 0x94(r31)
    clrlwi r0, r0, 16
    stw r0, 0x15c(r31)
    bl fn_8015F430
    lis r4, lbl_11_rodata_ADC@ha
    stw r3, 0x160(r31)
    lfs f0, lbl_11_rodata_ADC@l(r4)
    stfs f0, 0x134(r31)
    lwz r3, 0x160(r31)
    bl fn_801F6038
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x144(r1)
    lis r4, lbl_11_rodata_B10@ha
    lis r3, lbl_11_rodata_AEC@ha
    lfd f2, lbl_11_rodata_B10@l(r4)
    stw r0, 0x140(r1)
    addi r5, r3, lbl_11_rodata_AEC@l
    lis r3, lbl_11_rodata_AF0@ha
    lfs f1, 0x0(r5)
    lfd f0, 0x140(r1)
    addi r4, r3, lbl_11_rodata_AF0@l
    li r3, 0x14
    li r0, 0x0
    fsubs f2, f0, f2
    lfs f0, 0x0(r4)
    fmuls f1, f1, f2
    fdivs f0, f1, f0
    stfs f0, 0x130(r31)
    stw r3, 0x34(r31)
    stw r0, 0x154(r31)
    b L_000105D4
    lis r4, lbl_80385B00@ha
    lis r3, lbl_11_rodata_AF4@ha
    lfs f1, 0x128(r31)
    lfs f0, lbl_80385B00@l(r4)
    lfs f2, lbl_11_rodata_AF4@l(r3)
    fadds f0, f1, f0
    fcmpo cr0, f0, f2
    stfs f0, 0x128(r31)
    cror eq, gt, eq
    bne L_0000FE44
    lfs f0, 0x120(r31)
    lis r3, lbl_11_rodata_ADC@ha
    stfs f0, 0x11c(r31)
    lfs f0, lbl_11_rodata_ADC@l(r3)
    stfs f0, 0x128(r31)
    lwz r3, 0x34(r31)
    addi r0, r3, 0x1
    stw r0, 0x34(r31)
    b L_000105D4
    L_0000FE44:
    lfs f1, 0x128(r31)
    lfs f0, 0x120(r31)
    fdivs f1, f1, f2
    fmuls f0, f1, f0
    stfs f0, 0x11c(r31)
    b L_000105D4
    lis r4, lbl_80385B00@ha
    lis r3, lbl_11_rodata_AEC@ha
    lfs f2, 0x128(r31)
    lfs f1, lbl_80385B00@l(r4)
    lfs f0, lbl_11_rodata_AEC@l(r3)
    fadds f1, f2, f1
    fcmpo cr0, f1, f0
    stfs f1, 0x128(r31)
    cror eq, gt, eq
    bne L_000105D4
    lis r4, lbl_11_rodata_ADC@ha
    lis r3, lbl_11_rodata_AE0@ha
    lfs f1, lbl_11_rodata_ADC@l(r4)
    lfs f0, lbl_11_rodata_AE0@l(r3)
    stfs f1, 0x128(r31)
    lfs f1, 0x120(r31)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_0000FEB0
    li r28, 0x5a
    b L_0000FEB4
    L_0000FEB0:
    li r28, 0x5a
    L_0000FEB4:
    addi r29, r31, 0x80
    addi r4, r1, 0x44
    li r3, 0x0
    bl fn_801269FC
    mr r5, r29
    addi r3, r1, 0x2c
    addi r4, r1, 0x44
    bl fn_8015E8A8
    addi r3, r1, 0x2c
    bl fn_8015ECE4
    fmr f30, f1
    addi r3, r1, 0x2c
    mr r4, r3
    bl fn_8015E904
    lfs f0, 0x0(r29)
    lis r3, lbl_11_rodata_AE0@ha
    addi r4, r3, lbl_11_rodata_AE0@l
    fmr f2, f30
    stfs f0, 0x38(r1)
    addi r3, r1, 0x38
    lfs f1, 0x0(r4)
    addi r4, r1, 0x2c
    lfs f0, 0x4(r29)
    addi r5, r1, 0xd8
    li r6, 0x0
    stfs f0, 0x3c(r1)
    fadds f0, f0, f1
    li r7, 0x20
    lfs f3, 0x8(r29)
    stfs f3, 0x40(r1)
    stfs f0, 0x3c(r1)
    bl fn_80061F84
    lis r3, lbl_11_rodata_ADC@ha
    lfs f0, lbl_11_rodata_ADC@l(r3)
    fcmpo cr0, f1, f0
    bgt L_0000FFDC
    addi r4, r31, 0x170
    li r3, 0x0
    bl fn_801269FC
    addi r3, r1, 0x80
    addi r4, r31, 0x170
    mr r5, r29
    bl fn_8015E8A8
    bl fn_8015CD34
    bl fn_8015D1C4
    li r3, 0x0
    bl fn_8015D484
    li r3, 0x0
    bl fn_8015D2A4
    addi r3, r1, 0x80
    mr r4, r3
    bl fn_8015EAE8
    bl fn_8015CD98
    mr r3, r31
    mr r6, r28
    mr r4, r29
    addi r5, r1, 0x80
    bl fn_800284DC
    lis r4, lbl_11_rodata_AE0@ha
    mr r3, r31
    addi r5, r4, lbl_11_rodata_AE0@l
    mr r4, r28
    lfs f1, 0x0(r5)
    addi r5, r31, 0x40
    li r6, 0x0
    li r7, 0x1
    bl fn_800CF3D0
    lis r3, lbl_80386450@ha
    addi r3, r3, lbl_80386450@l
    lwz r3, 0x0(r3)
    cmplwi r3, 0x0
    beq L_0000FFDC
    li r0, 0x1
    stb r0, 0x710(r3)
    L_0000FFDC:
    lwz r3, 0x34(r31)
    addi r0, r3, 0x1
    stw r0, 0x34(r31)
    b L_000105D4
    lwz r0, 0x17c(r31)
    cmpwi r0, 0x0
    beq L_000101E0
    lis r3, lbl_80385B00@ha
    lis r0, 0x4330
    lfs f0, lbl_80385B00@l(r3)
    lis r4, 0x6666
    lfs f1, 0x12c(r31)
    lis r5, lbl_80385AF4@ha
    stw r0, 0x140(r1)
    addi r4, r4, 0x6667
    fadds f2, f1, f0
    lis r3, lbl_11_rodata_B10@ha
    lfd f1, lbl_11_rodata_B10@l(r3)
    stfs f2, 0x12c(r31)
    lwz r0, lbl_80385AF4@l(r5)
    mulhw r0, r4, r0
    srawi r0, r0, 1
    srwi r3, r0, 31
    add r0, r0, r3
    xoris r0, r0, 0x8000
    stw r0, 0x144(r1)
    lfd f0, 0x140(r1)
    fsubs f0, f0, f1
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne L_000105D4
    bl fn_8015F430
    lis r4, 0x1062
    addi r0, r4, 0x4dd3
    mulhw r0, r0, r3
    srawi r0, r0, 5
    srwi r4, r0, 31
    add r0, r0, r4
    mulli r0, r0, 0x1f4
    subf r29, r0, r3
    bl fn_8015F430
    lis r4, 0x1062
    addi r28, r31, 0x80
    addi r0, r4, 0x4dd3
    addi r4, r1, 0x20
    mulhw r0, r0, r3
    srawi r0, r0, 5
    srwi r5, r0, 31
    add r0, r0, r5
    mulli r0, r0, 0x1f4
    subf r30, r0, r3
    li r3, 0x0
    bl fn_801269FC
    mr r5, r28
    addi r3, r1, 0x8
    addi r4, r1, 0x20
    bl fn_8015E8A8
    addi r3, r1, 0x8
    bl fn_8015ECE4
    fmr f30, f1
    addi r3, r1, 0x8
    mr r4, r3
    bl fn_8015E904
    lfs f0, 0x0(r28)
    lis r3, lbl_11_rodata_AE0@ha
    addi r4, r3, lbl_11_rodata_AE0@l
    fmr f2, f30
    stfs f0, 0x14(r1)
    addi r3, r1, 0x14
    lfs f1, 0x0(r4)
    addi r4, r1, 0x8
    lfs f0, 0x4(r28)
    addi r5, r1, 0xa4
    li r6, 0x0
    stfs f0, 0x18(r1)
    fadds f0, f0, f1
    li r7, 0x20
    lfs f3, 0x8(r28)
    stfs f3, 0x1c(r1)
    stfs f0, 0x18(r1)
    bl fn_80061F84
    lis r3, lbl_11_rodata_ADC@ha
    lfs f0, lbl_11_rodata_ADC@l(r3)
    fcmpo cr0, f1, f0
    bgt L_000101C4
    addi r4, r31, 0x170
    li r3, 0x0
    bl fn_801269FC
    addi r3, r1, 0x74
    addi r4, r31, 0x170
    mr r5, r28
    bl fn_8015E8A8
    bl fn_8015CD34
    bl fn_8015D1C4
    mr r3, r29
    bl fn_8015D484
    mr r3, r30
    bl fn_8015D2A4
    addi r3, r1, 0x74
    mr r4, r3
    bl fn_8015EAE8
    bl fn_8015CD98
    mr r3, r31
    mr r4, r28
    addi r5, r1, 0x74
    li r6, 0x27
    bl fn_800284DC
    lis r4, lbl_11_rodata_AE0@ha
    mr r3, r31
    lfs f1, lbl_11_rodata_AE0@l(r4)
    addi r5, r31, 0x40
    li r4, 0x27
    li r6, 0x0
    li r7, 0x1
    bl fn_800CF3D0
    lis r3, lbl_80386450@ha
    addi r3, r3, lbl_80386450@l
    lwz r3, 0x0(r3)
    cmplwi r3, 0x0
    beq L_000101C4
    li r0, 0x1
    stb r0, 0x710(r3)
    L_000101C4:
    lwz r4, 0x17c(r31)
    lis r3, lbl_11_rodata_ADC@ha
    lfs f0, lbl_11_rodata_ADC@l(r3)
    subi r0, r4, 0x1
    stw r0, 0x17c(r31)
    stfs f0, 0x12c(r31)
    b L_000105D4
    L_000101E0:
    lis r4, lbl_80385B00@ha
    lis r3, lbl_11_rodata_AF8@ha
    lfs f2, 0x128(r31)
    lfs f1, lbl_80385B00@l(r4)
    lfs f0, lbl_11_rodata_AF8@l(r3)
    fadds f1, f2, f1
    fcmpo cr0, f1, f0
    stfs f1, 0x128(r31)
    cror eq, gt, eq
    bne L_000105D4
    bl fn_8015F430
    lis r5, 0x6666
    lis r4, lbl_11_rodata_ADC@ha
    addi r0, r5, 0x6667
    lfs f0, lbl_11_rodata_ADC@l(r4)
    mulhw r0, r0, r3
    srawi r0, r0, 2
    srwi r4, r0, 31
    add r0, r0, r4
    mulli r0, r0, 0xa
    subf r3, r0, r3
    addi r0, r3, 0x3
    stw r0, 0x158(r31)
    lwz r3, 0x34(r31)
    addi r0, r3, 0x1
    stw r0, 0x34(r31)
    stfs f0, 0x128(r31)
    b L_000105D4
    lis r4, lbl_80385B00@ha
    lis r3, lbl_11_rodata_AF4@ha
    lfs f1, 0x128(r31)
    lfs f0, lbl_80385B00@l(r4)
    lfs f2, lbl_11_rodata_AF4@l(r3)
    fadds f0, f1, f0
    fcmpo cr0, f0, f2
    stfs f0, 0x128(r31)
    cror eq, gt, eq
    bne L_000102E4
    lis r3, lbl_11_rodata_ADC@ha
    lfs f0, lbl_11_rodata_ADC@l(r3)
    stfs f0, 0x11c(r31)
    bl fn_8015F430
    lis r4, 0xb60b
    lis r0, 0x4330
    addi r5, r4, 0x60b7
    stw r0, 0x140(r1)
    mulhw r5, r5, r3
    lis r4, lbl_11_rodata_B10@ha
    lfd f1, lbl_11_rodata_B10@l(r4)
    add r0, r5, r3
    srawi r0, r0, 7
    srwi r4, r0, 31
    add r0, r0, r4
    mulli r0, r0, 0xb4
    subf r3, r0, r3
    addi r0, r3, 0x3c
    xoris r0, r0, 0x8000
    stw r0, 0x144(r1)
    lfd f0, 0x140(r1)
    fsubs f0, f0, f1
    stfs f0, 0x12c(r31)
    lwz r3, 0x34(r31)
    addi r0, r3, 0x1
    stw r0, 0x34(r31)
    b L_000105D4
    L_000102E4:
    lfs f1, 0x128(r31)
    lis r3, lbl_11_rodata_AE0@ha
    lfs f0, 0x120(r31)
    fdivs f1, f1, f2
    lfs f2, lbl_11_rodata_AE0@l(r3)
    fsubs f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x11c(r31)
    b L_000105D4
    lis r3, lbl_80385B00@ha
    lfs f1, 0x128(r31)
    lfs f0, lbl_80385B00@l(r3)
    fadds f1, f1, f0
    stfs f1, 0x128(r31)
    lfs f0, 0x12c(r31)
    fcmpo cr0, f1, f0
    ble L_000105D4
    lis r3, lbl_11_rodata_ADC@ha
    li r0, 0x0
    lfs f0, lbl_11_rodata_ADC@l(r3)
    stfs f0, 0x128(r31)
    stw r0, 0x34(r31)
    b L_000105D4
    addi r4, r31, 0x170
    li r3, 0x0
    bl fn_801269FC
    lwz r0, 0x94(r31)
    clrlwi r0, r0, 16
    stw r0, 0x15c(r31)
    lfs f3, 0x80(r31)
    lfs f1, 0x170(r31)
    lfs f2, 0x88(r31)
    lfs f0, 0x178(r31)
    fsubs f1, f3, f1
    fsubs f2, f2, f0
    bl fn_8015F1BC
    addis r3, r3, 0x1
    lwz r4, 0x15c(r31)
    addi r0, r3, -0x8000
    clrlwi r3, r0, 16
    mr r0, r4
    cmpw r4, r3
    bge L_00010394
    addis r0, r4, 0x1
    L_00010394:
    cmpw r4, r3
    subf r28, r0, r3
    ble L_000103A4
    subis r4, r4, 0x1
    L_000103A4:
    subf r29, r4, r3
    mr r3, r29
    bl fn_801F6038
    mr r30, r3
    mr r3, r28
    bl fn_801F6038
    cmpw r3, r30
    mr r0, r29
    bge L_000103CC
    mr r0, r28
    L_000103CC:
    lis r3, lbl_11_rodata_ADC@ha
    stw r0, 0x160(r31)
    lfs f0, lbl_11_rodata_ADC@l(r3)
    stfs f0, 0x134(r31)
    lwz r3, 0x160(r31)
    bl fn_801F6038
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    lis r4, lbl_11_rodata_B10@ha
    stw r3, 0x144(r1)
    addi r5, r4, lbl_11_rodata_B10@l
    lis r3, lbl_11_rodata_AEC@ha
    stw r0, 0x140(r1)
    addi r4, r3, lbl_11_rodata_AEC@l
    lfd f2, 0x0(r5)
    lis r3, lbl_11_rodata_AF0@ha
    lfd f0, 0x140(r1)
    li r0, 0x14
    lfs f1, 0x0(r4)
    fsubs f2, f0, f2
    lfs f0, lbl_11_rodata_AF0@l(r3)
    fmuls f1, f1, f2
    fdivs f0, f1, f0
    stfs f0, 0x130(r31)
    stw r0, 0x34(r31)
    b L_000105D4
    lwz r0, 0x154(r31)
    cmplwi r0, 0x0
    bne L_00010474
    lwz r0, 0x150(r31)
    cmplwi r0, 0x0
    bne L_0001045C
    lwz r3, 0x17c(r31)
    lwz r0, 0x158(r31)
    cmpw r3, r0
    ble L_00010474
    L_0001045C:
    lis r3, lbl_11_rodata_ADC@ha
    li r0, 0x0
    lfs f0, lbl_11_rodata_ADC@l(r3)
    stfs f0, 0x128(r31)
    stw r0, 0x34(r31)
    b L_000105D4
    L_00010474:
    lis r3, lbl_80385B00@ha
    lfs f1, 0x134(r31)
    lfs f0, lbl_80385B00@l(r3)
    fadds f0, f1, f0
    stfs f0, 0x134(r31)
    lfs f1, 0x130(r31)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne L_00010534
    stfs f1, 0x134(r31)
    lwz r0, 0x154(r31)
    cmplwi r0, 0x0
    beq L_000104DC
    lwz r0, 0x150(r31)
    cmplwi r0, 0x0
    beq L_000104C4
    lis r3, lbl_11_rodata_AE0@ha
    lfs f0, lbl_11_rodata_AE0@l(r3)
    stfs f0, 0x120(r31)
    b L_000104D0
    L_000104C4:
    lis r3, lbl_11_rodata_AFC@ha
    lfs f0, lbl_11_rodata_AFC@l(r3)
    stfs f0, 0x120(r31)
    L_000104D0:
    li r0, 0x1
    stw r0, 0x34(r31)
    b L_00010534
    L_000104DC:
    bl fn_8015F430
    lis r4, 0xb60b
    lis r0, 0x4330
    addi r5, r4, 0x60b7
    stw r0, 0x140(r1)
    mulhw r5, r5, r3
    lis r4, lbl_11_rodata_B10@ha
    lfd f1, lbl_11_rodata_B10@l(r4)
    li r0, 0x0
    add r4, r5, r3
    srawi r4, r4, 7
    srwi r5, r4, 31
    add r4, r4, r5
    mulli r4, r4, 0xb4
    subf r3, r4, r3
    addi r3, r3, 0x3c
    xoris r3, r3, 0x8000
    stw r3, 0x144(r1)
    lfd f0, 0x140(r1)
    fsubs f0, f0, f1
    stfs f0, 0x128(r31)
    stw r0, 0x34(r31)
    L_00010534:
    lis r3, lbl_11_rodata_ADC@ha
    lfs f1, 0x130(r31)
    lfs f0, lbl_11_rodata_ADC@l(r3)
    fcmpu cr0, f1, f0
    beq L_000105D4
    lfs f0, 0x134(r31)
    lis r4, lbl_11_rodata_B04@ha
    lis r3, lbl_11_rodata_B00@ha
    lfs f2, lbl_11_rodata_B04@l(r4)
    fdivs f1, f0, f1
    lfs f0, lbl_11_rodata_B00@l(r3)
    fmadds f0, f2, f1, f0
    fctiwz f0, f0
    stfd f0, 0x140(r1)
    lwz r3, 0x144(r1)
    bl fn_8015F068
    lwz r4, 0x160(r31)
    lis r3, 0x4330
    lwz r0, 0x15c(r31)
    lis r6, lbl_11_rodata_AD8@ha
    xoris r4, r4, 0x8000
    fneg f1, f1
    xoris r0, r0, 0x8000
    lfs f0, lbl_11_rodata_AD8@l(r6)
    lis r5, lbl_11_rodata_B10@ha
    stw r4, 0x14c(r1)
    lfd f2, lbl_11_rodata_B10@l(r5)
    stw r3, 0x148(r1)
    fmadds f3, f0, f1, f0
    lfd f1, 0x148(r1)
    stw r0, 0x154(r1)
    fsubs f1, f1, f2
    stw r3, 0x150(r1)
    lfd f0, 0x150(r1)
    fsubs f0, f0, f2
    fmadds f0, f1, f3, f0
    fctiwz f0, f0
    stfd f0, 0x158(r1)
    lwz r0, 0x15c(r1)
    stw r0, 0x94(r31)
    L_000105D4:
    lis r3, lbl_80385AF4@ha
    lis r4, 0x1
    lwz r0, lbl_80385AF4@l(r3)
    lwz r5, 0x124(r31)
    divw r0, r4, r0
    srawi r0, r0, 2
    addze r0, r0
    add r0, r5, r0
    stw r0, 0x124(r31)
    lwz r3, 0x124(r31)
    bl fn_8015F068
    lis r3, lbl_11_rodata_B08@ha
    lfs f0, 0x144(r31)
    lfs f2, lbl_11_rodata_B08@l(r3)
    fmadds f0, f2, f1, f0
    stfs f0, 0x84(r31)
    psq_l f31, 0x188(r1), 0, 0
    lfd f31, 0x180(r1)
    psq_l f30, 0x178(r1), 0, 0
    lfd f30, 0x170(r1)
    lwz r31, 0x16c(r1)
    lwz r30, 0x168(r1)
    lwz r29, 0x164(r1)
    lwz r0, 0x194(r1)
    lwz r28, 0x160(r1)
    mtlr r0
    addi r1, r1, 0x190
    blr
}
