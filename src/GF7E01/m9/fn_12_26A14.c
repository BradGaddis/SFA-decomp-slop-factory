#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 fn_12_20BCC[];
extern u8 fn_12_20BD0[];
extern u8 fn_12_20C00[];
extern u8 jumptable_12_data_1140[];
extern u8 jumptable_12_data_1178[];
extern u8 lbl_12_bss_70[];
extern u8 lbl_12_data_D68[];
extern u8 lbl_12_rodata_D34[];
extern u8 lbl_12_rodata_D4C[];
extern u8 lbl_12_rodata_D50[];
extern u8 lbl_12_rodata_D54[];
extern u8 lbl_12_rodata_D58[];
extern u8 lbl_12_rodata_D60[];
extern u8 lbl_12_rodata_D7C[];
extern u8 lbl_12_rodata_D80[];
extern u8 lbl_12_rodata_D98[];
extern u8 lbl_12_rodata_D9C[];
extern u8 lbl_12_rodata_DA0[];
extern u8 lbl_12_rodata_DA8[];
extern u8 lbl_12_rodata_DB0[];
extern u8 lbl_12_rodata_DBC[];
extern u8 lbl_12_rodata_DC0[];
extern u8 lbl_12_rodata_DDC[];
extern u8 lbl_12_rodata_DE0[];
extern u8 lbl_12_rodata_DF0[];
extern u8 lbl_12_rodata_DFC[];
extern u8 lbl_12_rodata_E20[];
extern u8 lbl_12_rodata_E44[];
extern u8 lbl_12_rodata_E48[];
extern u8 lbl_12_rodata_E64[];
extern u8 lbl_12_rodata_E74[];
extern u8 lbl_12_rodata_EB0[];
extern u8 lbl_12_rodata_ED0[];
extern u8 lbl_12_rodata_ED4[];
extern u8 lbl_12_rodata_ED8[];
extern u8 lbl_12_rodata_EDC[];
extern u8 lbl_12_rodata_EE0[];
extern u8 lbl_12_rodata_EE4[];
extern u8 lbl_12_rodata_EE8[];
extern u8 lbl_12_rodata_EEC[];
extern u8 lbl_12_rodata_EF0[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385AF8[];
extern u8 lbl_80385AFC[];
extern u8 lbl_80385B00[];
extern u8 lbl_80385C90[];
extern void fn_12_1F604(void);
extern void fn_12_29474(void);
extern void fn_12_29758(void);
extern void fn_12_2A6B0(void);
extern void fn_80011CCC(void);
extern void fn_8001295C(void);
extern void fn_80013160(void);
extern void fn_800131C4(void);
extern void fn_80013454(void);
extern void fn_800134B4(void);
extern void fn_800139B8(void);
extern void fn_8001475C(void);
extern void fn_80015AFC(void);
extern void fn_8001DBB8(void);
extern void fn_8001FDE0(void);
extern void fn_8003CE84(void);
extern void fn_8003CFD0(void);
extern void fn_8003D1D4(void);
extern void fn_8008A6F4(void);
extern void fn_8009145C(void);
extern void fn_80091E9C(void);
extern void fn_80094B80(void);
extern void fn_80094D18(void);
extern void fn_800969D0(void);
extern void fn_800C25B8(void);
extern void fn_800D2EF8(void);
extern void fn_800D335C(void);
extern void fn_800FCC9C(void);
extern void fn_800FCD0C(void);
extern void fn_8015EFD0(void);
extern void fn_8015F068(void);

asm void fn_12_26A14(void) {
    nofralloc
    stwu r1, -0x360(r1)
    mflr r0
    stw r0, 0x364(r1)
    stfd f31, 0x350(r1)
    psq_st f31, 0x358(r1), 0, 0
    stfd f30, 0x340(r1)
    psq_st f30, 0x348(r1), 0, 0
    stfd f29, 0x330(r1)
    psq_st f29, 0x338(r1), 0, 0
    stmw r26, 0x318(r1)
    mr r27, r3
    lis r4, lbl_80385B00@ha
    lfs f0, lbl_80385B00@l(r4)
    lis r3, lbl_802A2B60@ha
    lha r0, 0x174(r27)
    lis r5, lbl_12_bss_70@ha
    lis r4, lbl_12_data_D68@ha
    addi r3, r3, lbl_802A2B60@l
    sth r0, 0x176(r27)
    fmuls f31, f0, f0
    addi r30, r5, lbl_12_bss_70@l
    addi r31, r4, lbl_12_data_D68@l
    lhz r0, 0x14a(r3)
    rlwinm. r0, r0, 0, 23, 23
    bne L_00029448
    li r3, 0x0
    bl fn_8001DBB8
    cmplwi r3, 0x0
    beq L_00026AA4
    lfs f0, 0x13c(r3)
    addi r4, r30, 0x264
    stfs f0, 0x264(r30)
    lfs f0, 0x140(r3)
    stfs f0, 0x4(r4)
    lfs f0, 0x144(r3)
    stfs f0, 0x8(r4)
    L_00026AA4:
    lha r0, 0x174(r27)
    cmplwi r0, 0xc
    bgt L_00027898
    lis r3, jumptable_12_data_1178@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_12_data_1178@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lha r6, 0x270(r30)
    lis r5, 0x4330
    lis r7, lbl_12_rodata_DA0@ha
    lis r4, lbl_12_rodata_D60@ha
    addi r0, r6, 0x1
    stw r5, 0x280(r1)
    xoris r0, r0, 0x8000
    addi r6, r4, lbl_12_rodata_D60@l
    stw r0, 0x284(r1)
    lis r3, lbl_12_rodata_EB0@ha
    addi r4, r3, lbl_12_rodata_EB0@l
    lwz r0, 0x188(r27)
    lfd f2, 0x0(r6)
    lfd f1, 0x280(r1)
    srawi r3, r0, 1
    lfs f0, 0x0(r4)
    fsubs f1, f1, f2
    lfs f29, lbl_12_rodata_DA0@l(r7)
    fmuls f0, f1, f0
    fmuls f29, f29, f0
    bl fn_8015F068
    lfs f0, 0x100(r27)
    fmadds f0, f29, f1, f0
    stfs f0, 0x10c(r27)
    lwz r0, 0x188(r27)
    srawi r3, r0, 1
    bl fn_8015EFD0
    lwz r0, 0x188(r27)
    fmr f30, f1
    srawi r3, r0, 2
    bl fn_8015EFD0
    fmuls f1, f29, f1
    lfs f0, 0x104(r27)
    fmadds f0, f1, f30, f0
    stfs f0, 0x110(r27)
    lwz r0, 0x188(r27)
    srawi r3, r0, 3
    bl fn_8015F068
    lis r3, lbl_12_rodata_D58@ha
    lis r4, lbl_12_rodata_D80@ha
    lfs f0, lbl_12_rodata_D58@l(r3)
    li r6, 0x0
    lfs f2, 0x108(r27)
    li r0, -0x8000
    lfs f3, lbl_12_rodata_D80@l(r4)
    addi r3, r1, 0x204
    fadds f0, f2, f0
    addi r4, r1, 0x40
    li r5, 0x0
    fmadds f0, f3, f1, f0
    stfs f0, 0x114(r27)
    sth r6, 0x40(r1)
    sth r0, 0x42(r1)
    lha r0, 0x134(r27)
    sth r0, 0x44(r1)
    bl fn_8001295C
    addi r3, r1, 0xcc
    addi r4, r27, 0x124
    addi r5, r1, 0x204
    bl fn_80013160
    lis r3, lbl_12_rodata_ED0@ha
    lis r4, lbl_80385AF8@ha
    addi r5, r3, lbl_12_rodata_ED0@l
    lis r0, 0x4330
    addi r7, r4, lbl_80385AF8@l
    lfs f5, 0x0(r5)
    lfs f0, 0x0(r7)
    lis r3, lbl_12_rodata_ED4@ha
    addi r6, r3, lbl_12_rodata_ED4@l
    stw r0, 0x298(r1)
    fmuls f2, f5, f0
    lfs f1, 0xd0(r1)
    lis r5, lbl_12_rodata_DE0@ha
    lis r3, lbl_12_rodata_D60@ha
    lfs f0, 0x0(r6)
    lis r4, lbl_80385B00@ha
    fmuls f2, f2, f1
    lfd f1, lbl_12_rodata_D60@l(r3)
    lfs f3, lbl_12_rodata_DE0@l(r5)
    li r0, 0x0
    fctiwz f2, f2
    stfd f2, 0x288(r1)
    lwz r3, 0x28c(r1)
    sth r3, 0x13c(r27)
    lfs f4, 0x0(r7)
    lfs f2, 0xcc(r1)
    fmuls f4, f5, f4
    fnmsubs f0, f4, f2, f0
    fctiwz f0, f0
    stfd f0, 0x290(r1)
    lwz r3, 0x294(r1)
    sth r3, 0x13e(r27)
    lha r3, 0x140(r27)
    lfs f2, lbl_80385B00@l(r4)
    xoris r3, r3, 0x8000
    stw r3, 0x29c(r1)
    lfd f0, 0x298(r1)
    fsubs f0, f0, f1
    fmadds f0, f3, f2, f0
    fctiwz f0, f0
    stfd f0, 0x2a0(r1)
    lwz r3, 0x2a4(r1)
    sth r3, 0x140(r27)
    sth r0, 0x13c(r27)
    sth r0, 0x13e(r27)
    b L_00027918
    lha r6, 0x270(r30)
    lis r5, 0x4330
    lis r7, lbl_12_rodata_DA0@ha
    lis r4, lbl_12_rodata_D60@ha
    addi r0, r6, 0x1
    stw r5, 0x2a0(r1)
    xoris r0, r0, 0x8000
    addi r6, r4, lbl_12_rodata_D60@l
    stw r0, 0x2a4(r1)
    lis r3, lbl_12_rodata_EB0@ha
    addi r4, r3, lbl_12_rodata_EB0@l
    lwz r0, 0x188(r27)
    lfd f2, 0x0(r6)
    lfd f1, 0x2a0(r1)
    srawi r3, r0, 1
    lfs f0, 0x0(r4)
    fsubs f1, f1, f2
    lfs f29, lbl_12_rodata_DA0@l(r7)
    fmuls f0, f1, f0
    fmuls f29, f29, f0
    bl fn_8015F068
    lfs f0, 0x100(r27)
    fmadds f0, f29, f1, f0
    stfs f0, 0x10c(r27)
    lwz r0, 0x188(r27)
    srawi r3, r0, 1
    bl fn_8015EFD0
    lwz r0, 0x188(r27)
    fmr f30, f1
    srawi r3, r0, 2
    bl fn_8015EFD0
    fmuls f1, f29, f1
    lfs f0, 0x104(r27)
    fmadds f0, f1, f30, f0
    stfs f0, 0x110(r27)
    lwz r0, 0x188(r27)
    srawi r3, r0, 3
    bl fn_8015F068
    lis r3, lbl_12_rodata_D58@ha
    lis r4, lbl_12_rodata_D80@ha
    lfs f0, lbl_12_rodata_D58@l(r3)
    li r6, 0x0
    lfs f2, 0x108(r27)
    li r0, -0x8000
    lfs f3, lbl_12_rodata_D80@l(r4)
    addi r3, r1, 0x1e0
    fadds f0, f2, f0
    addi r4, r1, 0x38
    li r5, 0x0
    fmadds f0, f3, f1, f0
    stfs f0, 0x114(r27)
    sth r6, 0x38(r1)
    sth r0, 0x3a(r1)
    lha r0, 0x134(r27)
    sth r0, 0x3c(r1)
    bl fn_8001295C
    addi r3, r1, 0xc0
    addi r4, r27, 0x124
    addi r5, r1, 0x1e0
    bl fn_80013160
    lis r3, lbl_80385AF8@ha
    lis r5, 0x4330
    addi r10, r3, lbl_80385AF8@l
    lis r4, lbl_12_rodata_ED0@ha
    lfs f3, lbl_12_rodata_ED0@l(r4)
    lis r4, lbl_12_rodata_DE0@ha
    lfs f0, 0x0(r10)
    addi r8, r4, lbl_12_rodata_DE0@l
    lis r4, 0x2
    lis r3, lbl_12_rodata_ED4@ha
    fmuls f1, f3, f0
    lfs f0, 0xc4(r1)
    addi r9, r3, lbl_12_rodata_ED4@l
    lis r3, lbl_12_rodata_D60@ha
    addi r6, r3, lbl_12_rodata_D60@l
    subi r0, r4, 0x5c00
    fmuls f1, f1, f0
    lis r3, lbl_12_rodata_ED8@ha
    lfs f0, lbl_12_rodata_ED8@l(r3)
    lis r7, lbl_80385B00@ha
    lfs f5, 0x0(r9)
    li r3, 0x0
    fctiwz f1, f1
    stw r5, 0x288(r1)
    lfd f2, 0x0(r6)
    fres f0, f0
    lfs f4, 0x0(r8)
    stfd f1, 0x298(r1)
    lwz r4, 0x29c(r1)
    stw r5, 0x2a8(r1)
    sth r4, 0x13c(r27)
    lfs f1, 0x0(r10)
    fmuls f3, f3, f1
    lfs f1, 0xc0(r1)
    fnmsubs f1, f3, f1, f5
    fctiwz f1, f1
    stfd f1, 0x290(r1)
    lwz r4, 0x294(r1)
    sth r4, 0x13e(r27)
    lha r4, 0x140(r27)
    lfs f3, lbl_80385B00@l(r7)
    xoris r4, r4, 0x8000
    stw r4, 0x28c(r1)
    lfd f1, 0x288(r1)
    fsubs f1, f1, f2
    fmadds f1, f4, f3, f1
    fctiwz f1, f1
    stfd f1, 0x280(r1)
    lwz r4, 0x284(r1)
    sth r4, 0x140(r27)
    sth r3, 0x13c(r27)
    lwz r3, 0x180(r27)
    subf r0, r3, r0
    xoris r0, r0, 0x8000
    stw r0, 0x2ac(r1)
    lfd f1, 0x2a8(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fmuls f0, f5, f0
    fctiwz f0, f0
    stfd f0, 0x2b0(r1)
    lwz r0, 0x2b4(r1)
    sth r0, 0x13e(r27)
    b L_00027918
    lha r6, 0x270(r30)
    lis r5, 0x4330
    lis r7, lbl_12_rodata_DA8@ha
    lis r4, lbl_12_rodata_D60@ha
    addi r0, r6, 0x1
    stw r5, 0x2b0(r1)
    xoris r0, r0, 0x8000
    addi r6, r4, lbl_12_rodata_D60@l
    stw r0, 0x2b4(r1)
    lis r3, lbl_12_rodata_EB0@ha
    addi r4, r3, lbl_12_rodata_EB0@l
    lwz r0, 0x188(r27)
    lfd f2, 0x0(r6)
    lfd f1, 0x2b0(r1)
    srawi r3, r0, 1
    lfs f0, 0x0(r4)
    fsubs f1, f1, f2
    lfs f29, lbl_12_rodata_DA8@l(r7)
    fmuls f0, f1, f0
    fmuls f29, f29, f0
    bl fn_8015F068
    lfs f0, 0x100(r27)
    fmadds f0, f29, f1, f0
    stfs f0, 0x10c(r27)
    lwz r0, 0x188(r27)
    srawi r3, r0, 1
    bl fn_8015EFD0
    lwz r0, 0x188(r27)
    fmr f30, f1
    srawi r3, r0, 2
    bl fn_8015EFD0
    fmuls f1, f29, f1
    lfs f0, 0x104(r27)
    fmadds f0, f1, f30, f0
    stfs f0, 0x110(r27)
    lwz r0, 0x188(r27)
    srawi r3, r0, 3
    bl fn_8015F068
    lis r3, lbl_12_rodata_D58@ha
    lis r4, lbl_12_rodata_D9C@ha
    lfs f0, lbl_12_rodata_D58@l(r3)
    li r6, 0x0
    lfs f2, 0x108(r27)
    li r0, -0x8000
    lfs f3, lbl_12_rodata_D9C@l(r4)
    addi r3, r1, 0x1bc
    fadds f0, f2, f0
    addi r4, r1, 0x30
    li r5, 0x0
    fmadds f0, f3, f1, f0
    stfs f0, 0x114(r27)
    sth r6, 0x30(r1)
    sth r0, 0x32(r1)
    lha r0, 0x134(r27)
    sth r0, 0x34(r1)
    bl fn_8001295C
    addi r3, r1, 0xb4
    addi r4, r27, 0x124
    addi r5, r1, 0x1bc
    bl fn_80013160
    lis r3, lbl_12_rodata_ED0@ha
    lis r4, lbl_80385AF8@ha
    addi r5, r3, lbl_12_rodata_ED0@l
    lis r0, 0x4330
    addi r7, r4, lbl_80385AF8@l
    lfs f5, 0x0(r5)
    lfs f0, 0x0(r7)
    lis r3, lbl_12_rodata_ED4@ha
    addi r6, r3, lbl_12_rodata_ED4@l
    lis r5, lbl_12_rodata_DE0@ha
    fmuls f2, f5, f0
    lfs f1, 0xb8(r1)
    stw r0, 0x298(r1)
    lis r3, lbl_12_rodata_D60@ha
    lfs f0, 0x0(r6)
    lis r4, lbl_80385B00@ha
    fmuls f2, f2, f1
    lfd f1, lbl_12_rodata_D60@l(r3)
    lfs f3, lbl_12_rodata_DE0@l(r5)
    fctiwz f2, f2
    stfd f2, 0x2a8(r1)
    lwz r0, 0x2ac(r1)
    sth r0, 0x13c(r27)
    lfs f4, 0x0(r7)
    lfs f2, 0xb4(r1)
    fmuls f4, f5, f4
    fnmsubs f0, f4, f2, f0
    fctiwz f0, f0
    stfd f0, 0x2a0(r1)
    lwz r0, 0x2a4(r1)
    sth r0, 0x13e(r27)
    lha r0, 0x140(r27)
    lfs f2, lbl_80385B00@l(r4)
    xoris r0, r0, 0x8000
    stw r0, 0x29c(r1)
    lfd f0, 0x298(r1)
    fsubs f0, f0, f1
    fmadds f0, f3, f2, f0
    fctiwz f0, f0
    stfd f0, 0x290(r1)
    lwz r0, 0x294(r1)
    sth r0, 0x140(r27)
    b L_00027918
    lha r6, 0x270(r30)
    lis r5, 0x4330
    lis r7, lbl_12_rodata_DA8@ha
    lis r4, lbl_12_rodata_D60@ha
    addi r0, r6, 0x1
    stw r5, 0x2b0(r1)
    xoris r0, r0, 0x8000
    addi r6, r4, lbl_12_rodata_D60@l
    stw r0, 0x2b4(r1)
    lis r3, lbl_12_rodata_EB0@ha
    addi r4, r3, lbl_12_rodata_EB0@l
    lwz r0, 0x188(r27)
    lfd f2, 0x0(r6)
    lfd f1, 0x2b0(r1)
    srawi r3, r0, 1
    lfs f0, 0x0(r4)
    fsubs f1, f1, f2
    lfs f29, lbl_12_rodata_DA8@l(r7)
    fmuls f0, f1, f0
    fmuls f29, f29, f0
    bl fn_8015F068
    lfs f0, 0x100(r27)
    fmadds f0, f29, f1, f0
    stfs f0, 0x10c(r27)
    lwz r0, 0x188(r27)
    srawi r3, r0, 1
    bl fn_8015EFD0
    lwz r0, 0x188(r27)
    fmr f30, f1
    srawi r3, r0, 2
    bl fn_8015EFD0
    fmuls f1, f29, f1
    lfs f0, 0x104(r27)
    fmadds f0, f1, f30, f0
    stfs f0, 0x110(r27)
    lwz r0, 0x188(r27)
    srawi r3, r0, 3
    bl fn_8015F068
    lis r3, lbl_12_rodata_DA8@ha
    lis r4, lbl_12_rodata_D9C@ha
    lfs f0, lbl_12_rodata_DA8@l(r3)
    li r6, 0x0
    lfs f2, 0x108(r27)
    li r0, -0x8000
    lfs f3, lbl_12_rodata_D9C@l(r4)
    addi r3, r1, 0x198
    fadds f0, f2, f0
    addi r4, r1, 0x28
    li r5, 0x0
    fmadds f0, f3, f1, f0
    stfs f0, 0x114(r27)
    sth r6, 0x28(r1)
    sth r0, 0x2a(r1)
    lha r0, 0x134(r27)
    sth r0, 0x2c(r1)
    bl fn_8001295C
    addi r3, r1, 0xa8
    addi r4, r27, 0x124
    addi r5, r1, 0x198
    bl fn_80013160
    lis r3, lbl_12_rodata_ED0@ha
    lis r4, lbl_80385AF8@ha
    addi r5, r3, lbl_12_rodata_ED0@l
    lis r0, 0x4330
    addi r7, r4, lbl_80385AF8@l
    lfs f5, 0x0(r5)
    lfs f0, 0x0(r7)
    lis r3, lbl_12_rodata_ED4@ha
    addi r6, r3, lbl_12_rodata_ED4@l
    lis r5, lbl_12_rodata_DE0@ha
    fmuls f2, f5, f0
    lfs f1, 0xac(r1)
    stw r0, 0x298(r1)
    lis r3, lbl_12_rodata_D60@ha
    lfs f0, 0x0(r6)
    lis r4, lbl_80385B00@ha
    fmuls f2, f2, f1
    lfd f1, lbl_12_rodata_D60@l(r3)
    lfs f3, lbl_12_rodata_DE0@l(r5)
    fctiwz f2, f2
    stfd f2, 0x2a8(r1)
    lwz r0, 0x2ac(r1)
    sth r0, 0x13c(r27)
    lfs f4, 0x0(r7)
    lfs f2, 0xa8(r1)
    fmuls f4, f5, f4
    fnmsubs f0, f4, f2, f0
    fctiwz f0, f0
    stfd f0, 0x2a0(r1)
    lwz r0, 0x2a4(r1)
    sth r0, 0x13e(r27)
    lha r0, 0x140(r27)
    lfs f2, lbl_80385B00@l(r4)
    xoris r0, r0, 0x8000
    stw r0, 0x29c(r1)
    lfd f0, 0x298(r1)
    fsubs f0, f0, f1
    fmadds f0, f3, f2, f0
    fctiwz f0, f0
    stfd f0, 0x290(r1)
    lwz r0, 0x294(r1)
    sth r0, 0x140(r27)
    b L_00027918
    lha r6, 0x270(r30)
    lis r5, 0x4330
    lis r7, lbl_12_rodata_DA8@ha
    lis r4, lbl_12_rodata_D60@ha
    addi r0, r6, 0x1
    stw r5, 0x2b0(r1)
    xoris r0, r0, 0x8000
    addi r6, r4, lbl_12_rodata_D60@l
    stw r0, 0x2b4(r1)
    lis r3, lbl_12_rodata_EB0@ha
    addi r4, r3, lbl_12_rodata_EB0@l
    lwz r0, 0x188(r27)
    lfd f2, 0x0(r6)
    lfd f1, 0x2b0(r1)
    srawi r3, r0, 1
    lfs f0, 0x0(r4)
    fsubs f1, f1, f2
    lfs f29, lbl_12_rodata_DA8@l(r7)
    fmuls f0, f1, f0
    fmuls f29, f29, f0
    bl fn_8015F068
    lfs f0, 0x100(r27)
    fmadds f0, f29, f1, f0
    stfs f0, 0x10c(r27)
    lwz r0, 0x188(r27)
    srawi r3, r0, 1
    bl fn_8015EFD0
    lwz r0, 0x188(r27)
    fmr f30, f1
    srawi r3, r0, 2
    bl fn_8015EFD0
    fmuls f1, f29, f1
    lfs f0, 0x104(r27)
    fmadds f0, f1, f30, f0
    stfs f0, 0x110(r27)
    lwz r0, 0x188(r27)
    srawi r3, r0, 3
    bl fn_8015F068
    lis r3, lbl_12_rodata_DF0@ha
    lis r4, lbl_12_rodata_D9C@ha
    lfs f0, lbl_12_rodata_DF0@l(r3)
    li r6, 0x0
    lfs f2, 0x108(r27)
    li r0, -0x8000
    lfs f3, lbl_12_rodata_D9C@l(r4)
    addi r3, r1, 0x174
    fadds f0, f2, f0
    addi r4, r1, 0x20
    li r5, 0x0
    fmadds f0, f3, f1, f0
    stfs f0, 0x114(r27)
    sth r6, 0x20(r1)
    sth r0, 0x22(r1)
    lha r0, 0x134(r27)
    sth r0, 0x24(r1)
    bl fn_8001295C
    addi r3, r1, 0x9c
    addi r4, r27, 0x124
    addi r5, r1, 0x174
    bl fn_80013160
    lis r3, lbl_12_rodata_ED0@ha
    lis r4, lbl_80385AF8@ha
    addi r5, r3, lbl_12_rodata_ED0@l
    lis r0, 0x4330
    addi r7, r4, lbl_80385AF8@l
    lfs f5, 0x0(r5)
    lfs f0, 0x0(r7)
    lis r3, lbl_12_rodata_ED4@ha
    addi r6, r3, lbl_12_rodata_ED4@l
    lis r5, lbl_12_rodata_DE0@ha
    fmuls f2, f5, f0
    lfs f1, 0xa0(r1)
    stw r0, 0x298(r1)
    lis r3, lbl_12_rodata_D60@ha
    lfs f0, 0x0(r6)
    lis r4, lbl_80385B00@ha
    fmuls f2, f2, f1
    lfd f1, lbl_12_rodata_D60@l(r3)
    lfs f3, lbl_12_rodata_DE0@l(r5)
    fctiwz f2, f2
    stfd f2, 0x2a8(r1)
    lwz r0, 0x2ac(r1)
    sth r0, 0x13c(r27)
    lfs f4, 0x0(r7)
    lfs f2, 0x9c(r1)
    fmuls f4, f5, f4
    fnmsubs f0, f4, f2, f0
    fctiwz f0, f0
    stfd f0, 0x2a0(r1)
    lwz r0, 0x2a4(r1)
    sth r0, 0x13e(r27)
    lha r0, 0x140(r27)
    lfs f2, lbl_80385B00@l(r4)
    xoris r0, r0, 0x8000
    stw r0, 0x29c(r1)
    lfd f0, 0x298(r1)
    fsubs f0, f0, f1
    fmadds f0, f3, f2, f0
    fctiwz f0, f0
    stfd f0, 0x290(r1)
    lwz r0, 0x294(r1)
    sth r0, 0x140(r27)
    b L_00027918
    lha r6, 0x270(r30)
    lis r5, 0x4330
    lis r7, lbl_12_rodata_DA8@ha
    lis r4, lbl_12_rodata_D60@ha
    addi r0, r6, 0x1
    stw r5, 0x2b0(r1)
    xoris r0, r0, 0x8000
    addi r6, r4, lbl_12_rodata_D60@l
    stw r0, 0x2b4(r1)
    lis r3, lbl_12_rodata_EB0@ha
    addi r4, r3, lbl_12_rodata_EB0@l
    lwz r0, 0x188(r27)
    lfd f2, 0x0(r6)
    lfd f1, 0x2b0(r1)
    srawi r3, r0, 1
    lfs f0, 0x0(r4)
    fsubs f1, f1, f2
    lfs f29, lbl_12_rodata_DA8@l(r7)
    fmuls f0, f1, f0
    fmuls f29, f29, f0
    bl fn_8015F068
    lfs f0, 0x100(r27)
    fmadds f0, f29, f1, f0
    stfs f0, 0x10c(r27)
    lwz r0, 0x188(r27)
    srawi r3, r0, 1
    bl fn_8015EFD0
    lwz r0, 0x188(r27)
    fmr f30, f1
    srawi r3, r0, 2
    bl fn_8015EFD0
    fmuls f1, f29, f1
    lfs f0, 0x104(r27)
    fmadds f0, f1, f30, f0
    stfs f0, 0x110(r27)
    lwz r0, 0x188(r27)
    srawi r3, r0, 3
    bl fn_8015F068
    lis r3, lbl_12_rodata_E44@ha
    lis r4, lbl_12_rodata_D80@ha
    lfs f0, lbl_12_rodata_E44@l(r3)
    li r6, 0x0
    lfs f2, 0x108(r27)
    li r0, -0x8000
    lfs f3, lbl_12_rodata_D80@l(r4)
    addi r3, r1, 0x150
    fadds f0, f2, f0
    addi r4, r1, 0x18
    li r5, 0x0
    fmadds f0, f3, f1, f0
    stfs f0, 0x114(r27)
    sth r6, 0x18(r1)
    sth r0, 0x1a(r1)
    lha r0, 0x134(r27)
    sth r0, 0x1c(r1)
    bl fn_8001295C
    addi r3, r1, 0x90
    addi r4, r27, 0x124
    addi r5, r1, 0x150
    bl fn_80013160
    lis r3, lbl_12_rodata_ED0@ha
    lis r4, lbl_80385AF8@ha
    addi r5, r3, lbl_12_rodata_ED0@l
    lis r0, 0x4330
    addi r7, r4, lbl_80385AF8@l
    lfs f5, 0x0(r5)
    lfs f0, 0x0(r7)
    lis r3, lbl_12_rodata_ED4@ha
    addi r6, r3, lbl_12_rodata_ED4@l
    lis r5, lbl_12_rodata_DE0@ha
    fmuls f2, f5, f0
    lfs f1, 0x94(r1)
    stw r0, 0x298(r1)
    lis r3, lbl_12_rodata_D60@ha
    lfs f0, 0x0(r6)
    lis r4, lbl_80385B00@ha
    fmuls f2, f2, f1
    lfd f1, lbl_12_rodata_D60@l(r3)
    lfs f3, lbl_12_rodata_DE0@l(r5)
    fctiwz f2, f2
    stfd f2, 0x2a8(r1)
    lwz r0, 0x2ac(r1)
    sth r0, 0x13c(r27)
    lfs f4, 0x0(r7)
    lfs f2, 0x90(r1)
    fmuls f4, f5, f4
    fnmsubs f0, f4, f2, f0
    fctiwz f0, f0
    stfd f0, 0x2a0(r1)
    lwz r0, 0x2a4(r1)
    sth r0, 0x13e(r27)
    lha r0, 0x140(r27)
    lfs f2, lbl_80385B00@l(r4)
    xoris r0, r0, 0x8000
    stw r0, 0x29c(r1)
    lfd f0, 0x298(r1)
    fsubs f0, f0, f1
    fmadds f0, f3, f2, f0
    fctiwz f0, f0
    stfd f0, 0x290(r1)
    lwz r0, 0x294(r1)
    sth r0, 0x140(r27)
    b L_00027918
    lha r6, 0x270(r30)
    lis r5, 0x4330
    lis r7, lbl_12_rodata_DA8@ha
    lis r4, lbl_12_rodata_D60@ha
    addi r0, r6, 0x1
    stw r5, 0x2b0(r1)
    xoris r0, r0, 0x8000
    addi r6, r4, lbl_12_rodata_D60@l
    stw r0, 0x2b4(r1)
    lis r3, lbl_12_rodata_EB0@ha
    addi r4, r3, lbl_12_rodata_EB0@l
    lwz r0, 0x188(r27)
    lfd f2, 0x0(r6)
    lfd f1, 0x2b0(r1)
    srawi r3, r0, 1
    lfs f0, 0x0(r4)
    fsubs f1, f1, f2
    lfs f29, lbl_12_rodata_DA8@l(r7)
    fmuls f0, f1, f0
    fmuls f29, f29, f0
    bl fn_8015F068
    lfs f0, 0x100(r27)
    fmadds f0, f29, f1, f0
    stfs f0, 0x10c(r27)
    lwz r0, 0x188(r27)
    srawi r3, r0, 1
    bl fn_8015EFD0
    lwz r0, 0x188(r27)
    fmr f30, f1
    srawi r3, r0, 2
    bl fn_8015EFD0
    fmuls f1, f29, f1
    lfs f0, 0x104(r27)
    fmadds f0, f1, f30, f0
    stfs f0, 0x110(r27)
    lwz r0, 0x188(r27)
    srawi r3, r0, 3
    bl fn_8015F068
    lis r3, lbl_12_rodata_DA8@ha
    lis r4, lbl_12_rodata_D80@ha
    lfs f0, lbl_12_rodata_DA8@l(r3)
    li r6, 0x0
    lfs f2, 0x108(r27)
    li r0, -0x8000
    lfs f3, lbl_12_rodata_D80@l(r4)
    addi r3, r1, 0x12c
    fadds f0, f2, f0
    addi r4, r1, 0x10
    li r5, 0x0
    fmadds f0, f3, f1, f0
    stfs f0, 0x114(r27)
    sth r6, 0x10(r1)
    sth r0, 0x12(r1)
    lha r0, 0x134(r27)
    sth r0, 0x14(r1)
    bl fn_8001295C
    addi r3, r1, 0x84
    addi r4, r27, 0x124
    addi r5, r1, 0x12c
    bl fn_80013160
    lis r3, lbl_12_rodata_ED0@ha
    lis r4, lbl_80385AF8@ha
    addi r5, r3, lbl_12_rodata_ED0@l
    lis r0, 0x4330
    addi r7, r4, lbl_80385AF8@l
    lfs f5, 0x0(r5)
    lfs f0, 0x0(r7)
    lis r3, lbl_12_rodata_ED4@ha
    addi r6, r3, lbl_12_rodata_ED4@l
    lis r5, lbl_12_rodata_DE0@ha
    fmuls f2, f5, f0
    lfs f1, 0x88(r1)
    stw r0, 0x298(r1)
    lis r3, lbl_12_rodata_D60@ha
    lfs f0, 0x0(r6)
    lis r4, lbl_80385B00@ha
    fmuls f2, f2, f1
    lfd f1, lbl_12_rodata_D60@l(r3)
    lfs f3, lbl_12_rodata_DE0@l(r5)
    fctiwz f2, f2
    stfd f2, 0x2a8(r1)
    lwz r0, 0x2ac(r1)
    sth r0, 0x13c(r27)
    lfs f4, 0x0(r7)
    lfs f2, 0x84(r1)
    fmuls f4, f5, f4
    fnmsubs f0, f4, f2, f0
    fctiwz f0, f0
    stfd f0, 0x2a0(r1)
    lwz r0, 0x2a4(r1)
    sth r0, 0x13e(r27)
    lha r0, 0x140(r27)
    lfs f2, lbl_80385B00@l(r4)
    xoris r0, r0, 0x8000
    stw r0, 0x29c(r1)
    lfd f0, 0x298(r1)
    fsubs f0, f0, f1
    fmadds f0, f3, f2, f0
    fctiwz f0, f0
    stfd f0, 0x290(r1)
    lwz r0, 0x294(r1)
    sth r0, 0x140(r27)
    b L_00027918
    li r3, 0x0
    li r0, -0x8000
    sth r3, 0x70(r1)
    addi r3, r1, 0x258
    addi r4, r1, 0x70
    li r5, 0x0
    sth r0, 0x72(r1)
    lha r0, 0x134(r27)
    sth r0, 0x74(r1)
    bl fn_8001295C
    lwz r6, 0x1c4(r27)
    addi r4, r31, 0x1d4
    addi r3, r1, 0xe4
    addi r5, r1, 0x258
    lha r0, 0x19e(r6)
    mulli r0, r0, 0xc
    add r4, r4, r0
    bl fn_800131C4
    lfs f1, 0x264(r30)
    addi r4, r30, 0x264
    lfs f0, 0xe4(r1)
    li r3, 0x0
    li r0, -0x8000
    fsubs f0, f1, f0
    stfs f0, 0x10c(r27)
    lfs f1, 0x4(r4)
    lfs f0, 0xe8(r1)
    fsubs f0, f1, f0
    stfs f0, 0x110(r27)
    lfs f1, 0x8(r4)
    lfs f0, 0xec(r1)
    fsubs f0, f1, f0
    stfs f0, 0x114(r27)
    sth r3, 0x13c(r27)
    sth r0, 0x13e(r27)
    b L_00027918
    lha r6, 0x270(r30)
    lis r5, 0x4330
    lis r7, lbl_12_rodata_E44@ha
    lis r4, lbl_12_rodata_D60@ha
    addi r0, r6, 0x1
    stw r5, 0x2b0(r1)
    xoris r0, r0, 0x8000
    addi r6, r4, lbl_12_rodata_D60@l
    stw r0, 0x2b4(r1)
    lis r3, lbl_12_rodata_EB0@ha
    addi r4, r3, lbl_12_rodata_EB0@l
    lwz r0, 0x188(r27)
    lfd f2, 0x0(r6)
    lfd f1, 0x2b0(r1)
    srawi r3, r0, 1
    lfs f0, 0x0(r4)
    fsubs f1, f1, f2
    lfs f29, lbl_12_rodata_E44@l(r7)
    fmuls f0, f1, f0
    fmuls f29, f29, f0
    bl fn_8015F068
    lfs f0, 0x100(r27)
    fmadds f0, f29, f1, f0
    stfs f0, 0x10c(r27)
    lwz r0, 0x188(r27)
    srawi r3, r0, 1
    bl fn_8015EFD0
    lwz r0, 0x188(r27)
    fmr f30, f1
    srawi r3, r0, 2
    bl fn_8015EFD0
    fmuls f1, f29, f1
    lfs f0, 0x104(r27)
    fmadds f0, f1, f30, f0
    stfs f0, 0x110(r27)
    lwz r0, 0x188(r27)
    srawi r3, r0, 3
    bl fn_8015F068
    lis r3, lbl_12_rodata_DA8@ha
    lis r4, lbl_12_rodata_D80@ha
    lfs f0, lbl_12_rodata_DA8@l(r3)
    li r6, 0x0
    lfs f2, 0x108(r27)
    li r0, -0x8000
    lfs f3, lbl_12_rodata_D80@l(r4)
    addi r3, r1, 0x108
    fadds f0, f2, f0
    addi r4, r1, 0x8
    li r5, 0x0
    fmadds f0, f3, f1, f0
    stfs f0, 0x114(r27)
    sth r6, 0x8(r1)
    sth r0, 0xa(r1)
    lha r0, 0x134(r27)
    sth r0, 0xc(r1)
    bl fn_8001295C
    addi r3, r1, 0x78
    addi r4, r27, 0x124
    addi r5, r1, 0x108
    bl fn_80013160
    lis r3, lbl_12_rodata_ED0@ha
    lis r4, lbl_80385AF8@ha
    addi r5, r3, lbl_12_rodata_ED0@l
    lis r0, 0x4330
    addi r7, r4, lbl_80385AF8@l
    lfs f5, 0x0(r5)
    lfs f0, 0x0(r7)
    lis r3, lbl_12_rodata_ED4@ha
    addi r6, r3, lbl_12_rodata_ED4@l
    lis r5, lbl_12_rodata_DE0@ha
    fmuls f2, f5, f0
    lfs f1, 0x7c(r1)
    stw r0, 0x298(r1)
    lis r3, lbl_12_rodata_D60@ha
    lfs f0, 0x0(r6)
    lis r4, lbl_80385B00@ha
    fmuls f2, f2, f1
    lfd f1, lbl_12_rodata_D60@l(r3)
    lfs f3, lbl_12_rodata_DE0@l(r5)
    fctiwz f2, f2
    stfd f2, 0x2a8(r1)
    lwz r0, 0x2ac(r1)
    sth r0, 0x13c(r27)
    lfs f4, 0x0(r7)
    lfs f2, 0x78(r1)
    fmuls f4, f5, f4
    fnmsubs f0, f4, f2, f0
    fctiwz f0, f0
    stfd f0, 0x2a0(r1)
    lwz r0, 0x2a4(r1)
    sth r0, 0x13e(r27)
    lha r0, 0x140(r27)
    lfs f2, lbl_80385B00@l(r4)
    xoris r0, r0, 0x8000
    stw r0, 0x29c(r1)
    lfd f0, 0x298(r1)
    fsubs f0, f0, f1
    fmadds f0, f3, f2, f0
    fctiwz f0, f0
    stfd f0, 0x290(r1)
    lwz r0, 0x294(r1)
    sth r0, 0x140(r27)
    b L_00027918
    L_00027898:
    lfs f0, 0x100(r27)
    lis r3, lbl_12_rodata_DDC@ha
    addi r6, r3, lbl_12_rodata_DDC@l
    lis r0, 0x4330
    stfs f0, 0x10c(r27)
    lis r3, lbl_12_rodata_D60@ha
    lfs f2, 0x0(r6)
    lis r5, lbl_12_rodata_DFC@ha
    lfs f0, 0x104(r27)
    li r7, 0x0
    li r6, -0x8000
    stw r0, 0x2b0(r1)
    lfd f1, lbl_12_rodata_D60@l(r3)
    lis r4, lbl_80385B00@ha
    stfs f0, 0x110(r27)
    lfs f3, lbl_12_rodata_DFC@l(r5)
    lfs f0, 0x108(r27)
    fadds f0, f2, f0
    stfs f0, 0x114(r27)
    sth r7, 0x13c(r27)
    sth r6, 0x13e(r27)
    lha r0, 0x140(r27)
    lfs f2, lbl_80385B00@l(r4)
    xoris r0, r0, 0x8000
    stw r0, 0x2b4(r1)
    lfd f0, 0x2b0(r1)
    fsubs f0, f0, f1
    fmadds f0, f3, f2, f0
    fctiwz f0, f0
    stfd f0, 0x2a8(r1)
    lwz r0, 0x2ac(r1)
    sth r0, 0x140(r27)
    L_00027918:
    lfs f2, 0x10c(r27)
    lis r3, lbl_12_rodata_DB0@ha
    lfs f1, 0x118(r27)
    lfs f0, lbl_12_rodata_DB0@l(r3)
    fsubs f2, f2, f1
    fmuls f1, f0, f31
    stfs f2, 0xe4(r1)
    fmr f5, f1
    lfs f2, 0x110(r27)
    lfs f0, 0x11c(r27)
    fsubs f0, f2, f0
    stfs f0, 0xe8(r1)
    lfs f2, 0x114(r27)
    lfs f0, 0x120(r27)
    fsubs f0, f2, f0
    stfs f0, 0xec(r1)
    lha r3, 0x174(r27)
    extsh. r0, r3
    beq L_0002796C
    cmpwi r3, 0x1
    bne L_00027978
    L_0002796C:
    lis r3, lbl_12_rodata_E64@ha
    lfs f0, lbl_12_rodata_E64@l(r3)
    fmuls f5, f5, f0
    L_00027978:
    lfs f2, 0xe4(r1)
    lis r7, 0x4330
    lfs f0, 0x124(r27)
    lis r3, lbl_12_rodata_DBC@ha
    addi r4, r3, lbl_12_rodata_DBC@l
    stw r7, 0x2b0(r1)
    fmadds f3, f2, f5, f0
    lfs f0, 0x0(r4)
    lis r3, lbl_12_rodata_D60@ha
    stw r7, 0x2a8(r1)
    fmuls f2, f0, f31
    lfd f0, lbl_12_rodata_D60@l(r3)
    stfs f3, 0x124(r27)
    lfs f4, 0xe8(r1)
    lfs f3, 0x128(r27)
    stw r7, 0x298(r1)
    fmadds f3, f4, f5, f3
    stw r7, 0x290(r1)
    stfs f3, 0x128(r27)
    lfs f4, 0xec(r1)
    lfs f3, 0x12c(r27)
    fmadds f3, f4, f5, f3
    stfs f3, 0x12c(r27)
    lfs f3, 0x124(r27)
    fmadds f3, f3, f2, f3
    stfs f3, 0x124(r27)
    lfs f3, 0x128(r27)
    fmadds f3, f3, f2, f3
    stfs f3, 0x128(r27)
    lfs f3, 0x12c(r27)
    fmadds f3, f3, f2, f3
    stfs f3, 0x12c(r27)
    lfs f4, 0x118(r27)
    lfs f3, 0x124(r27)
    fadds f3, f4, f3
    stfs f3, 0x118(r27)
    lfs f4, 0x11c(r27)
    lfs f3, 0x128(r27)
    fadds f3, f4, f3
    stfs f3, 0x11c(r27)
    lfs f4, 0x120(r27)
    lfs f3, 0x12c(r27)
    fadds f3, f4, f3
    stfs f3, 0x120(r27)
    lha r3, 0x130(r27)
    lha r0, 0x13c(r27)
    subf r0, r3, r0
    sth r0, 0x70(r1)
    extsh r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x2b4(r1)
    lha r4, 0x132(r27)
    lha r3, 0x13e(r27)
    lfd f3, 0x2b0(r1)
    subf r0, r4, r3
    sth r0, 0x72(r1)
    fsubs f4, f3, f0
    lha r3, 0x134(r27)
    lha r0, 0x140(r27)
    subf r0, r3, r0
    sth r0, 0x74(r1)
    lha r0, 0x136(r27)
    xoris r0, r0, 0x8000
    stw r0, 0x2ac(r1)
    lfd f3, 0x2a8(r1)
    fsubs f3, f3, f0
    fmadds f3, f4, f1, f3
    fctiwz f3, f3
    stfd f3, 0x2a0(r1)
    lwz r0, 0x2a4(r1)
    sth r0, 0x136(r27)
    lha r3, 0x72(r1)
    lha r0, 0x138(r27)
    xoris r3, r3, 0x8000
    xoris r0, r0, 0x8000
    stw r3, 0x29c(r1)
    stw r0, 0x294(r1)
    lfd f4, 0x298(r1)
    lfd f3, 0x290(r1)
    fsubs f4, f4, f0
    fsubs f3, f3, f0
    fmadds f3, f4, f1, f3
    fctiwz f3, f3
    stfd f3, 0x288(r1)
    lwz r0, 0x28c(r1)
    sth r0, 0x138(r27)
    lha r5, 0x74(r1)
    addi r3, r27, 0x144
    lha r0, 0x13a(r27)
    addi r4, r27, 0x130
    xoris r5, r5, 0x8000
    stw r7, 0x280(r1)
    xoris r0, r0, 0x8000
    addi r6, r27, 0x118
    stw r5, 0x284(r1)
    li r5, 0x0
    lfd f3, 0x280(r1)
    stw r0, 0x2bc(r1)
    fsubs f4, f3, f0
    stw r7, 0x2b8(r1)
    lfd f3, 0x2b8(r1)
    stw r7, 0x2c8(r1)
    fsubs f3, f3, f0
    stw r7, 0x2d0(r1)
    fmadds f1, f4, f1, f3
    stw r7, 0x2e0(r1)
    stw r7, 0x2e8(r1)
    fctiwz f1, f1
    stw r7, 0x2f8(r1)
    stfd f1, 0x2c0(r1)
    lwz r0, 0x2c4(r1)
    stw r7, 0x300(r1)
    sth r0, 0x13a(r27)
    lha r0, 0x136(r27)
    xoris r0, r0, 0x8000
    stw r0, 0x2cc(r1)
    stw r0, 0x2d4(r1)
    lfd f3, 0x2c8(r1)
    lfd f1, 0x2d0(r1)
    fsubs f3, f3, f0
    fsubs f1, f1, f0
    fmadds f1, f3, f2, f1
    fctiwz f1, f1
    stfd f1, 0x2d8(r1)
    lwz r0, 0x2dc(r1)
    sth r0, 0x136(r27)
    lha r0, 0x138(r27)
    xoris r0, r0, 0x8000
    stw r0, 0x2e4(r1)
    stw r0, 0x2ec(r1)
    lfd f3, 0x2e0(r1)
    lfd f1, 0x2e8(r1)
    fsubs f3, f3, f0
    fsubs f1, f1, f0
    fmadds f1, f3, f2, f1
    fctiwz f1, f1
    stfd f1, 0x2f0(r1)
    lwz r0, 0x2f4(r1)
    sth r0, 0x138(r27)
    lha r0, 0x13a(r27)
    xoris r0, r0, 0x8000
    stw r0, 0x2fc(r1)
    stw r0, 0x304(r1)
    lfd f3, 0x2f8(r1)
    lfd f1, 0x300(r1)
    fsubs f3, f3, f0
    fsubs f0, f1, f0
    fmadds f0, f3, f2, f0
    fctiwz f0, f0
    stfd f0, 0x308(r1)
    lwz r0, 0x30c(r1)
    sth r0, 0x13a(r27)
    lha r7, 0x130(r27)
    lha r0, 0x136(r27)
    add r0, r7, r0
    sth r0, 0x130(r27)
    lha r7, 0x132(r27)
    lha r0, 0x138(r27)
    add r0, r7, r0
    sth r0, 0x132(r27)
    lha r7, 0x134(r27)
    lha r0, 0x13a(r27)
    add r0, r7, r0
    sth r0, 0x134(r27)
    bl fn_800139B8
    lfs f0, 0x118(r27)
    addi r3, r27, 0x40
    addi r4, r27, 0x144
    stfs f0, 0x80(r27)
    lfs f0, 0x11c(r27)
    stfs f0, 0x84(r27)
    lfs f0, 0x120(r27)
    stfs f0, 0x88(r27)
    lha r0, 0x130(r27)
    stw r0, 0x90(r27)
    lha r0, 0x132(r27)
    stw r0, 0x94(r27)
    lha r0, 0x134(r27)
    stw r0, 0x98(r27)
    bl fn_80011CCC
    lha r0, 0x174(r27)
    cmplwi r0, 0xd
    bgt L_00028C30
    lis r3, jumptable_12_data_1140@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_12_data_1140@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r0, 0x0
    li r3, 0x1
    stw r0, 0x194(r27)
    bl fn_800FCD0C
    lis r3, lbl_12_rodata_DF0@ha
    lfs f0, 0x108(r27)
    lfs f1, lbl_12_rodata_DF0@l(r3)
    lfs f2, 0x120(r27)
    fadds f0, f1, f0
    fcmpo cr0, f2, f0
    bge L_00028C30
    li r0, 0x1
    lis r3, 0x2
    sth r0, 0x174(r27)
    subi r0, r3, 0x5c00
    stw r0, 0x180(r27)
    b L_00028C30
    li r0, 0x0
    stw r0, 0x194(r27)
    lwz r0, 0x180(r27)
    cmpwi r0, 0x0
    bgt L_00028C30
    lwz r4, 0x1a4(r27)
    li r6, 0x1
    lis r3, 0x1
    li r0, 0x2
    sth r6, 0x322(r4)
    addi r4, r3, 0x2c00
    li r3, 0x1
    lwz r5, 0x1a8(r27)
    sth r6, 0x322(r5)
    lwz r5, 0x1ac(r27)
    sth r6, 0x322(r5)
    lwz r5, 0x1b0(r27)
    sth r6, 0x322(r5)
    stw r4, 0x180(r27)
    sth r0, 0x174(r27)
    bl fn_800FCD0C
    b L_00028C30
    lwz r0, 0x180(r27)
    cmpwi r0, 0x0
    bgt L_00028C30
    lis r3, 0x5
    li r0, 0x3
    subi r4, r3, 0x5000
    li r3, 0x4
    stw r4, 0x180(r27)
    sth r0, 0x174(r27)
    bl fn_80015AFC
    slwi r26, r3, 8
    mr r3, r26
    bl fn_8015EFD0
    lis r4, lbl_12_rodata_E44@ha
    mr r3, r26
    lfs f0, lbl_12_rodata_E44@l(r4)
    fmuls f0, f0, f1
    stfs f0, 0xe4(r1)
    bl fn_8015F068
    lis r3, lbl_12_rodata_E44@ha
    li r0, 0x0
    addi r4, r3, lbl_12_rodata_E44@l
    sth r0, 0x70(r1)
    lfs f2, 0x0(r4)
    lis r3, lbl_12_rodata_EDC@ha
    lfs f0, lbl_12_rodata_EDC@l(r3)
    fmuls f1, f2, f1
    sth r0, 0x72(r1)
    stfs f0, 0xec(r1)
    stfs f1, 0xe8(r1)
    sth r0, 0x74(r1)
    b L_00028C30
    lis r3, lbl_80385C90@ha
    lha r0, 0x1a2(r27)
    addi r6, r3, lbl_80385C90@l
    addi r5, r31, 0xbc
    lbz r3, 0x0(r6)
    li r4, 0x0
    li r7, 0x1
    slwi r3, r3, 3
    add r0, r3, r0
    slw r4, r7, r4
    lbzx r0, r5, r0
    extsb r0, r0
    and. r0, r4, r0
    beq L_00027DD0
    lwz r4, 0x1a4(r27)
    lha r3, 0x324(r4)
    addi r0, r3, 0x1
    sth r0, 0x324(r4)
    L_00027DD0:
    lbz r3, 0x0(r6)
    li r4, 0x1
    lha r0, 0x1a2(r27)
    slw r4, r7, r4
    slwi r3, r3, 3
    add r0, r3, r0
    lbzx r0, r5, r0
    extsb r0, r0
    and. r0, r4, r0
    beq L_00027E08
    lwz r4, 0x1a8(r27)
    lha r3, 0x324(r4)
    addi r0, r3, 0x1
    sth r0, 0x324(r4)
    L_00027E08:
    lbz r3, 0x0(r6)
    li r4, 0x2
    lha r0, 0x1a2(r27)
    slw r4, r7, r4
    slwi r3, r3, 3
    add r0, r3, r0
    lbzx r0, r5, r0
    extsb r0, r0
    and. r0, r4, r0
    beq L_00027E40
    lwz r4, 0x1ac(r27)
    lha r3, 0x324(r4)
    addi r0, r3, 0x1
    sth r0, 0x324(r4)
    L_00027E40:
    lbz r3, 0x0(r6)
    li r4, 0x3
    lha r0, 0x1a2(r27)
    slw r4, r7, r4
    slwi r3, r3, 3
    add r0, r3, r0
    lbzx r0, r5, r0
    extsb r0, r0
    and. r0, r4, r0
    beq L_00027E78
    lwz r4, 0x1b0(r27)
    lha r3, 0x324(r4)
    addi r0, r3, 0x1
    sth r0, 0x324(r4)
    L_00027E78:
    lha r4, 0x1a2(r27)
    lis r3, 0x1
    subi r3, r3, 0x4c00
    li r0, 0x4
    addi r4, r4, 0x1
    sth r4, 0x1a2(r27)
    lha r4, 0x1a2(r27)
    clrlwi r4, r4, 29
    sth r4, 0x1a2(r27)
    stw r3, 0x184(r27)
    sth r0, 0x174(r27)
    b L_00028C30
    lwz r3, 0x1b4(r27)
    li r4, 0x0
    lha r0, 0x1c0(r3)
    cmpwi r0, 0x1
    beq L_00027EC0
    li r4, 0x1
    L_00027EC0:
    lwz r3, 0x1b8(r27)
    lha r0, 0x1c0(r3)
    cmpwi r0, 0x1
    beq L_00027ED4
    li r4, 0x1
    L_00027ED4:
    lwz r3, 0x1bc(r27)
    lha r0, 0x1c0(r3)
    cmpwi r0, 0x1
    beq L_00027EE8
    li r4, 0x1
    L_00027EE8:
    lwz r3, 0x1c0(r27)
    lha r0, 0x1c0(r3)
    cmpwi r0, 0x1
    beq L_00027EFC
    li r4, 0x1
    L_00027EFC:
    cmpwi r4, 0x0
    bne L_00028004
    lwz r3, 0x260(r30)
    cmplwi r3, 0x0
    beq L_00027F7C
    lha r0, 0xb2(r3)
    cmpwi r0, 0x1
    bne L_00027F74
    lha r3, 0xb4(r3)
    subic. r0, r3, 0x1
    bge L_00027F2C
    li r0, 0x0
    L_00027F2C:
    cmpwi r0, 0x2
    ble L_00027F38
    li r0, 0x2
    L_00027F38:
    addi r3, r31, 0xdc
    slwi r0, r0, 1
    add r3, r3, r0
    lha r3, 0x18(r3)
    bl fn_800C25B8
    lwz r3, 0x260(r30)
    li r5, 0x2
    li r4, 0x7800
    li r0, 0x1
    sth r5, 0xb2(r3)
    lwz r3, 0x260(r30)
    stw r4, 0xa4(r3)
    lwz r3, 0x260(r30)
    stb r0, 0xb9(r3)
    b L_00027F7C
    L_00027F74:
    li r0, 0x3
    sth r0, 0xb2(r3)
    L_00027F7C:
    lwz r3, 0x1b4(r27)
    li r6, 0x2
    li r5, 0x4
    li r0, 0x1
    sth r6, 0x1c0(r3)
    li r4, 0x2
    lwz r3, 0x1b8(r27)
    sth r6, 0x1c0(r3)
    lwz r3, 0x1bc(r27)
    sth r6, 0x1c0(r3)
    lwz r3, 0x1c0(r27)
    sth r6, 0x1c0(r3)
    lwz r3, 0x1a4(r27)
    sth r5, 0x322(r3)
    lwz r3, 0x1a8(r27)
    sth r5, 0x322(r3)
    lwz r3, 0x1ac(r27)
    sth r5, 0x322(r3)
    lwz r3, 0x1b0(r27)
    sth r5, 0x322(r3)
    lwz r28, 0x1c4(r27)
    sth r0, 0x19a(r28)
    addi r3, r28, 0x144
    bl fn_80094D18
    li r0, 0x1
    li r4, 0x7800
    sth r0, 0x19c(r28)
    li r3, 0x6
    li r0, 0x0
    stw r4, 0x180(r27)
    sth r3, 0x174(r27)
    sth r0, 0x178(r27)
    stw r0, 0x194(r27)
    b L_00028C30
    L_00028004:
    lwz r0, 0x184(r27)
    cmpwi r0, 0x0
    bgt L_00028C30
    lwz r0, 0x180(r27)
    cmpwi r0, 0x0
    bgt L_000280B4
    lwz r3, 0x260(r30)
    cmplwi r3, 0x0
    beq L_00028094
    lha r0, 0xb2(r3)
    cmpwi r0, 0x1
    bne L_0002808C
    lha r3, 0xb4(r3)
    subic. r0, r3, 0x1
    bge L_00028044
    li r0, 0x0
    L_00028044:
    cmpwi r0, 0x2
    ble L_00028050
    li r0, 0x2
    L_00028050:
    addi r3, r31, 0xdc
    slwi r0, r0, 1
    add r3, r3, r0
    lha r3, 0x18(r3)
    bl fn_800C25B8
    lwz r3, 0x260(r30)
    li r5, 0x2
    li r4, 0x7800
    li r0, 0x1
    sth r5, 0xb2(r3)
    lwz r3, 0x260(r30)
    stw r4, 0xa4(r3)
    lwz r3, 0x260(r30)
    stb r0, 0xb9(r3)
    b L_00028094
    L_0002808C:
    li r0, 0x3
    sth r0, 0xb2(r3)
    L_00028094:
    lis r4, 0x2
    li r3, 0x0
    addi r4, r4, 0x5800
    li r0, 0x5
    stw r4, 0x180(r27)
    stw r3, 0x184(r27)
    sth r0, 0x174(r27)
    b L_00028C30
    L_000280B4:
    li r0, 0x3
    sth r0, 0x174(r27)
    b L_00028C30
    li r6, 0x0
    stw r6, 0x194(r27)
    lwz r0, 0x184(r27)
    cmpwi r0, 0x0
    bgt L_00028228
    lis r3, lbl_12_rodata_D58@ha
    lis r4, lbl_12_rodata_D9C@ha
    addi r5, r3, lbl_12_rodata_D58@l
    lfs f0, lbl_12_rodata_D9C@l(r4)
    lfs f1, 0x0(r5)
    li r3, 0x4
    stfs f1, 0xe4(r1)
    stfs f1, 0xe8(r1)
    lfs f1, 0x120(r27)
    fsubs f0, f1, f0
    sth r6, 0x70(r1)
    sth r6, 0x72(r1)
    stfs f0, 0xec(r1)
    bl fn_80015AFC
    subi r0, r3, 0x80
    li r3, 0x4
    slwi r0, r0, 8
    sth r0, 0x74(r1)
    bl fn_80015AFC
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    lis r4, lbl_12_rodata_D60@ha
    stw r3, 0x30c(r1)
    addi r5, r4, lbl_12_rodata_D60@l
    lis r3, lbl_12_rodata_EE0@ha
    stw r0, 0x308(r1)
    addi r4, r3, lbl_12_rodata_EE0@l
    lfd f2, 0x0(r5)
    lis r3, lbl_12_rodata_EE4@ha
    lfd f0, 0x308(r1)
    lfs f1, 0x0(r4)
    fsubs f2, f0, f2
    lfs f0, lbl_12_rodata_EE4@l(r3)
    lha r3, 0x74(r1)
    fmuls f1, f1, f2
    fmuls f29, f1, f0
    bl fn_8015EFD0
    lfs f0, 0xe4(r1)
    lha r3, 0x74(r1)
    fmadds f0, f29, f1, f0
    stfs f0, 0xe4(r1)
    bl fn_8015F068
    lfs f0, 0xe8(r1)
    li r0, 0x0
    lis r3, lbl_12_rodata_D58@ha
    sth r0, 0x68(r1)
    fmadds f1, f29, f1, f0
    lfs f0, lbl_12_rodata_D58@l(r3)
    sth r0, 0x6a(r1)
    lha r3, 0x74(r1)
    stfs f1, 0xe8(r1)
    stfs f0, 0xd8(r1)
    stfs f0, 0xdc(r1)
    stfs f0, 0xe0(r1)
    sth r0, 0x6c(r1)
    bl fn_8015EFD0
    lis r4, lbl_12_rodata_D58@ha
    lha r3, 0x74(r1)
    lfs f0, lbl_12_rodata_D58@l(r4)
    fmuls f0, f0, f1
    stfs f0, 0xd8(r1)
    bl fn_8015F068
    lis r3, lbl_12_rodata_D58@ha
    li r0, 0x0
    lfs f2, lbl_12_rodata_D58@l(r3)
    mr r3, r27
    sth r0, 0x68(r1)
    addi r4, r1, 0xe4
    fmuls f0, f2, f1
    addi r5, r1, 0x70
    sth r0, 0x6a(r1)
    addi r6, r1, 0xd8
    addi r7, r1, 0x68
    stfs f2, 0xe0(r1)
    stfs f0, 0xdc(r1)
    sth r0, 0x6c(r1)
    bl fn_12_29758
    lis r3, lbl_80385C90@ha
    lha r4, 0x270(r30)
    lbz r0, lbl_80385C90@l(r3)
    add r0, r4, r0
    slwi r0, r0, 1
    subfic r0, r0, 0x1e
    slwi r0, r0, 8
    stw r0, 0x184(r27)
    L_00028228:
    lwz r0, 0x180(r27)
    cmpwi r0, 0x0
    bgt L_00028C30
    li r3, 0x7800
    li r0, 0x2
    stw r3, 0x180(r27)
    sth r0, 0x174(r27)
    b L_00028C30
    lwz r0, 0x180(r27)
    cmpwi r0, 0x0
    bgt L_00028C30
    lha r0, 0x178(r27)
    cmpwi r0, 0x2
    beq L_00028340
    bge L_00028270
    cmpwi r0, 0x0
    bge L_0002827C
    b L_0002841C
    L_00028270:
    cmpwi r0, 0x5
    beq L_00028340
    bge L_0002841C
    L_0002827C:
    li r3, 0x4
    bl fn_80015AFC
    cmpwi r3, 0xc0
    bge L_00028308
    li r0, 0x9
    li r3, 0x4
    sth r0, 0x174(r27)
    bl fn_80015AFC
    lis r4, lbl_12_rodata_DA0@ha
    lwz r5, 0x1c4(r27)
    lfs f0, lbl_12_rodata_DA0@l(r4)
    mulli r3, r3, 0x3
    li r0, 0x3
    fres f1, f0
    li r4, 0x5
    srawi r3, r3, 8
    sth r3, 0x19e(r5)
    lwz r28, 0x1c4(r27)
    sth r0, 0x19a(r28)
    addi r3, r28, 0x144
    bl fn_80094B80
    li r0, 0x1
    lis r3, lbl_12_rodata_D54@ha
    sth r0, 0x19c(r28)
    addi r5, r3, lbl_12_rodata_D54@l
    lis r4, lbl_12_rodata_D58@ha
    lfs f1, 0x0(r5)
    lwz r6, 0x1c4(r27)
    li r3, 0x56
    lfs f2, lbl_12_rodata_D58@l(r4)
    li r5, 0x0
    addi r4, r6, 0x70
    li r6, 0x0
    bl fn_8009145C
    b L_0002849C
    L_00028308:
    lis r3, lbl_12_rodata_DA0@ha
    li r0, 0xa
    lfs f0, lbl_12_rodata_DA0@l(r3)
    li r4, 0x7
    sth r0, 0x174(r27)
    li r0, 0x4
    fres f1, f0
    lwz r28, 0x1c4(r27)
    sth r0, 0x19a(r28)
    addi r3, r28, 0x144
    bl fn_80094B80
    li r0, 0x1
    sth r0, 0x19c(r28)
    b L_0002849C
    L_00028340:
    lis r3, lbl_12_rodata_DA0@ha
    lis r5, 0x7
    lfs f0, lbl_12_rodata_DA0@l(r3)
    addi r0, r5, 0x800
    stw r0, 0x180(r27)
    li r4, 0x2d00
    fres f1, f0
    li r3, 0x7
    stw r4, 0x184(r27)
    li r0, 0x5
    li r4, 0x8
    sth r3, 0x174(r27)
    lwz r28, 0x1c4(r27)
    sth r0, 0x19a(r28)
    addi r3, r28, 0x144
    bl fn_80094B80
    li r0, 0x1
    li r3, 0x4
    sth r0, 0x19c(r28)
    bl fn_80015AFC
    slwi r26, r3, 8
    mr r3, r26
    bl fn_8015EFD0
    lis r4, lbl_12_rodata_E44@ha
    mr r3, r26
    lfs f0, lbl_12_rodata_E44@l(r4)
    fmuls f0, f0, f1
    stfs f0, 0xe4(r1)
    bl fn_8015F068
    lis r3, lbl_12_rodata_E44@ha
    li r0, 0x0
    addi r4, r3, lbl_12_rodata_E44@l
    sth r0, 0x70(r1)
    lfs f2, 0x0(r4)
    lis r3, lbl_12_rodata_EDC@ha
    lfs f0, lbl_12_rodata_EDC@l(r3)
    fmuls f1, f2, f1
    sth r0, 0x72(r1)
    stfs f0, 0xec(r1)
    stfs f1, 0xe8(r1)
    sth r0, 0x74(r1)
    lha r0, 0x1a0(r27)
    cmpwi r0, 0x3
    bge L_0002849C
    addi r4, r31, 0xfc
    mr r3, r27
    lbzx r6, r4, r0
    addi r4, r1, 0xe4
    addi r5, r1, 0x70
    extsb r6, r6
    bl fn_12_29474
    lha r3, 0x1a0(r27)
    addi r0, r3, 0x1
    sth r0, 0x1a0(r27)
    b L_0002849C
    L_0002841C:
    lis r3, lbl_12_rodata_DA0@ha
    li r0, 0x7800
    lfs f0, lbl_12_rodata_DA0@l(r3)
    li r4, 0x3
    stw r0, 0x180(r27)
    li r0, 0x2
    fres f1, f0
    sth r0, 0x174(r27)
    li r0, 0x7
    lwz r28, 0x1c4(r27)
    sth r0, 0x19a(r28)
    addi r3, r28, 0x144
    bl fn_80094B80
    li r4, 0x1
    li r0, 0x5
    sth r4, 0x19c(r28)
    lwz r3, 0x1b4(r27)
    sth r0, 0x1c0(r3)
    lwz r3, 0x1b8(r27)
    sth r0, 0x1c0(r3)
    lwz r3, 0x1bc(r27)
    sth r0, 0x1c0(r3)
    lwz r3, 0x1c0(r27)
    sth r0, 0x1c0(r3)
    lwz r3, 0x1a4(r27)
    sth r4, 0x322(r3)
    lwz r3, 0x1a8(r27)
    sth r4, 0x322(r3)
    lwz r3, 0x1ac(r27)
    sth r4, 0x322(r3)
    lwz r3, 0x1b0(r27)
    sth r4, 0x322(r3)
    L_0002849C:
    lha r3, 0x178(r27)
    addi r0, r3, 0x1
    sth r0, 0x178(r27)
    b L_00028C30
    lwz r3, 0x1c4(r27)
    lha r0, 0x19a(r3)
    cmpwi r0, 0x2
    bne L_00028C30
    li r3, 0x7800
    li r0, 0x6
    stw r3, 0x180(r27)
    sth r0, 0x174(r27)
    b L_00028C30
    lwz r3, 0x1c4(r27)
    lha r0, 0x19a(r3)
    cmpwi r0, 0x2
    bne L_00028C30
    li r3, 0x7800
    li r0, 0x6
    stw r3, 0x180(r27)
    sth r0, 0x174(r27)
    b L_00028C30
    lis r3, lbl_80385C90@ha
    lha r0, 0x1a2(r27)
    addi r6, r3, lbl_80385C90@l
    addi r5, r31, 0xbc
    lbz r3, 0x0(r6)
    li r4, 0x0
    li r7, 0x1
    slwi r3, r3, 3
    add r0, r3, r0
    slw r4, r7, r4
    lbzx r0, r5, r0
    extsb r0, r0
    and. r0, r4, r0
    beq L_0002853C
    lwz r4, 0x1b4(r27)
    lha r3, 0x1c4(r4)
    addi r0, r3, 0x1
    sth r0, 0x1c4(r4)
    L_0002853C:
    lbz r3, 0x0(r6)
    li r4, 0x1
    lha r0, 0x1a2(r27)
    slw r4, r7, r4
    slwi r3, r3, 3
    add r0, r3, r0
    lbzx r0, r5, r0
    extsb r0, r0
    and. r0, r4, r0
    beq L_00028574
    lwz r4, 0x1b8(r27)
    lha r3, 0x1c4(r4)
    addi r0, r3, 0x1
    sth r0, 0x1c4(r4)
    L_00028574:
    lbz r3, 0x0(r6)
    li r4, 0x2
    lha r0, 0x1a2(r27)
    slw r4, r7, r4
    slwi r3, r3, 3
    add r0, r3, r0
    lbzx r0, r5, r0
    extsb r0, r0
    and. r0, r4, r0
    beq L_000285AC
    lwz r4, 0x1bc(r27)
    lha r3, 0x1c4(r4)
    addi r0, r3, 0x1
    sth r0, 0x1c4(r4)
    L_000285AC:
    lbz r3, 0x0(r6)
    li r4, 0x3
    lha r0, 0x1a2(r27)
    slw r4, r7, r4
    slwi r3, r3, 3
    add r0, r3, r0
    lbzx r0, r5, r0
    extsb r0, r0
    and. r0, r4, r0
    beq L_000285E4
    lwz r4, 0x1c0(r27)
    lha r3, 0x1c4(r4)
    addi r0, r3, 0x1
    sth r0, 0x1c4(r4)
    L_000285E4:
    lha r4, 0x1a2(r27)
    li r3, 0x2d00
    li r0, 0x8
    addi r4, r4, 0x1
    sth r4, 0x1a2(r27)
    lha r4, 0x1a2(r27)
    clrlwi r4, r4, 29
    sth r4, 0x1a2(r27)
    stw r3, 0x184(r27)
    sth r0, 0x174(r27)
    b L_00028C30
    lwz r0, 0x184(r27)
    cmpwi r0, 0x0
    bgt L_00028C30
    lwz r0, 0x180(r27)
    cmpwi r0, 0x0
    bgt L_000286E0
    li r3, 0x7800
    li r0, 0x6
    stw r3, 0x180(r27)
    sth r0, 0x174(r27)
    lwz r3, 0x260(r30)
    cmplwi r3, 0x0
    beq L_000286B0
    lha r0, 0xb2(r3)
    cmpwi r0, 0x1
    bne L_000286A8
    lha r3, 0xb4(r3)
    subic. r0, r3, 0x1
    bge L_00028660
    li r0, 0x0
    L_00028660:
    cmpwi r0, 0x2
    ble L_0002866C
    li r0, 0x2
    L_0002866C:
    addi r3, r31, 0xdc
    slwi r0, r0, 1
    add r3, r3, r0
    lha r3, 0x18(r3)
    bl fn_800C25B8
    lwz r3, 0x260(r30)
    li r5, 0x2
    li r4, 0x7800
    li r0, 0x1
    sth r5, 0xb2(r3)
    lwz r3, 0x260(r30)
    stw r4, 0xa4(r3)
    lwz r3, 0x260(r30)
    stb r0, 0xb9(r3)
    b L_000286B0
    L_000286A8:
    li r0, 0x3
    sth r0, 0xb2(r3)
    L_000286B0:
    lis r3, lbl_12_rodata_DA0@ha
    lwz r28, 0x1c4(r27)
    lfs f0, lbl_12_rodata_DA0@l(r3)
    li r0, 0x6
    sth r0, 0x19a(r28)
    addi r3, r28, 0x144
    fres f1, f0
    li r4, 0xa
    bl fn_80094B80
    li r0, 0x1
    sth r0, 0x19c(r28)
    b L_00028C30
    L_000286E0:
    li r0, 0x7
    sth r0, 0x174(r27)
    b L_00028C30
    lwz r0, 0x180(r27)
    cmpwi r0, 0x0
    bgt L_00028C30
    lha r3, 0x17c(r27)
    subi r0, r3, 0x2328
    sth r0, 0x17c(r27)
    lha r0, 0x17c(r27)
    cmpwi r0, 0x0
    bge L_00028718
    li r0, 0x0
    sth r0, 0x17c(r27)
    L_00028718:
    li r3, 0x7800
    li r0, 0x2
    stw r3, 0x180(r27)
    sth r0, 0x174(r27)
    lwz r3, 0x260(r30)
    cmplwi r3, 0x0
    beq L_000287A0
    lha r0, 0xb2(r3)
    cmpwi r0, 0x1
    bne L_00028798
    lha r3, 0xb4(r3)
    subic. r0, r3, 0x1
    bge L_00028750
    li r0, 0x0
    L_00028750:
    cmpwi r0, 0x2
    ble L_0002875C
    li r0, 0x2
    L_0002875C:
    addi r3, r31, 0xdc
    slwi r0, r0, 1
    add r3, r3, r0
    lha r3, 0x18(r3)
    bl fn_800C25B8
    lwz r3, 0x260(r30)
    li r5, 0x2
    li r4, 0x7800
    li r0, 0x1
    sth r5, 0xb2(r3)
    lwz r3, 0x260(r30)
    stw r4, 0xa4(r3)
    lwz r3, 0x260(r30)
    stb r0, 0xb9(r3)
    b L_000287A0
    L_00028798:
    li r0, 0x3
    sth r0, 0xb2(r3)
    L_000287A0:
    lis r3, lbl_12_rodata_DA0@ha
    lwz r28, 0x1c4(r27)
    lfs f0, lbl_12_rodata_DA0@l(r3)
    li r0, 0x7
    sth r0, 0x19a(r28)
    addi r3, r28, 0x144
    fres f1, f0
    li r4, 0x3
    bl fn_80094B80
    li r5, 0x1
    li r4, 0x5
    sth r5, 0x19c(r28)
    li r0, 0x0
    lwz r3, 0x1b4(r27)
    sth r4, 0x1c0(r3)
    lwz r3, 0x1b8(r27)
    sth r4, 0x1c0(r3)
    lwz r3, 0x1bc(r27)
    sth r4, 0x1c0(r3)
    lwz r3, 0x1c0(r27)
    sth r4, 0x1c0(r3)
    lwz r3, 0x1a4(r27)
    sth r5, 0x322(r3)
    lwz r3, 0x1a8(r27)
    sth r5, 0x322(r3)
    lwz r3, 0x1ac(r27)
    sth r5, 0x322(r3)
    lwz r3, 0x1b0(r27)
    sth r5, 0x322(r3)
    sth r0, 0x17e(r27)
    lha r3, 0x270(r30)
    cmpwi r3, 0x3
    bge L_00028C30
    addi r0, r3, 0x1
    sth r0, 0x270(r30)
    b L_00028C30
    lwz r3, 0x260(r30)
    cmplwi r3, 0x0
    beq L_000288A8
    lha r0, 0xb2(r3)
    cmpwi r0, 0x1
    bne L_000288A0
    lha r3, 0xb4(r3)
    subic. r0, r3, 0x1
    bge L_00028858
    li r0, 0x0
    L_00028858:
    cmpwi r0, 0x2
    ble L_00028864
    li r0, 0x2
    L_00028864:
    addi r3, r31, 0xdc
    slwi r0, r0, 1
    add r3, r3, r0
    lha r3, 0x18(r3)
    bl fn_800C25B8
    lwz r3, 0x260(r30)
    li r5, 0x2
    li r4, 0x7800
    li r0, 0x1
    sth r5, 0xb2(r3)
    lwz r3, 0x260(r30)
    stw r4, 0xa4(r3)
    lwz r3, 0x260(r30)
    stb r0, 0xb9(r3)
    b L_000288A8
    L_000288A0:
    li r0, 0x3
    sth r0, 0xb2(r3)
    L_000288A8:
    lha r0, 0x19e(r27)
    cmpwi r0, 0x0
    bne L_00028AF8
    li r3, 0x0
    bl fn_80015AFC
    cmpwi r3, 0x10
    bge L_00028A78
    li r3, 0x0
    bl fn_80015AFC
    subi r3, r3, 0x80
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    lis r4, lbl_12_rodata_D60@ha
    stw r3, 0x30c(r1)
    addi r6, r4, lbl_12_rodata_D60@l
    lis r4, lbl_12_rodata_E48@ha
    lis r3, lbl_12_rodata_D98@ha
    stw r0, 0x308(r1)
    addi r5, r4, lbl_12_rodata_E48@l
    lfd f2, 0x0(r6)
    addi r4, r3, lbl_12_rodata_D98@l
    lfd f0, 0x308(r1)
    li r3, 0x0
    lfs f1, 0x0(r5)
    fsubs f2, f0, f2
    lfs f0, 0x0(r4)
    fmuls f1, f1, f2
    fmuls f0, f1, f0
    stfs f0, 0xe4(r1)
    bl fn_80015AFC
    subi r3, r3, 0x80
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    lis r4, lbl_12_rodata_D60@ha
    stw r3, 0x304(r1)
    addi r6, r4, lbl_12_rodata_D60@l
    lis r4, lbl_12_rodata_E48@ha
    lis r3, lbl_12_rodata_D98@ha
    stw r0, 0x300(r1)
    addi r5, r4, lbl_12_rodata_E48@l
    lfd f2, 0x0(r6)
    addi r4, r3, lbl_12_rodata_D98@l
    lfd f0, 0x300(r1)
    li r3, 0x0
    lfs f1, 0x0(r5)
    fsubs f2, f0, f2
    lfs f0, 0x0(r4)
    fmuls f1, f1, f2
    fmuls f0, f1, f0
    stfs f0, 0xe8(r1)
    bl fn_80015AFC
    subi r3, r3, 0x80
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    lis r4, lbl_12_rodata_D60@ha
    stw r3, 0x2fc(r1)
    addi r6, r4, lbl_12_rodata_D60@l
    lis r3, lbl_12_rodata_E48@ha
    lfd f1, 0x0(r6)
    stw r0, 0x2f8(r1)
    addi r5, r3, lbl_12_rodata_E48@l
    lfs f2, 0x0(r5)
    lis r3, lbl_12_rodata_EDC@ha
    lfd f0, 0x2f8(r1)
    addi r5, r3, lbl_12_rodata_EDC@l
    lis r4, lbl_12_rodata_D98@ha
    addi r3, r1, 0xe4
    fsubs f3, f0, f1
    lfs f1, lbl_12_rodata_D98@l(r4)
    lfs f0, 0x0(r5)
    mr r4, r3
    addi r5, r27, 0x144
    fmuls f2, f2, f3
    fmadds f0, f2, f1, f0
    stfs f0, 0xec(r1)
    bl fn_80013454
    li r3, 0x0
    bl fn_80015AFC
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    lis r4, lbl_12_rodata_D60@ha
    stw r3, 0x2f4(r1)
    addi r5, r4, lbl_12_rodata_D60@l
    lis r3, lbl_12_rodata_D80@ha
    stw r0, 0x2f0(r1)
    lis r4, lbl_12_rodata_DC0@ha
    lfd f2, 0x0(r5)
    addi r5, r4, lbl_12_rodata_DC0@l
    lfd f0, 0x2f0(r1)
    addi r4, r3, lbl_12_rodata_D80@l
    lfs f1, 0x0(r5)
    addi r3, r1, 0x60
    fsubs f2, f0, f2
    lfs f0, 0x0(r4)
    addi r7, r1, 0xe4
    li r4, 0x0
    li r5, 0x0
    li r6, 0x235
    fmadds f1, f1, f2, f0
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lis r4, lbl_12_rodata_D54@ha
    lis r3, lbl_12_rodata_D58@ha
    addi r5, r4, lbl_12_rodata_D54@l
    lfs f2, lbl_12_rodata_D58@l(r3)
    lfs f1, 0x0(r5)
    addi r4, r1, 0xe4
    li r3, 0x81
    li r5, 0x0
    li r6, 0x0
    bl fn_8009145C
    addi r4, r1, 0xe4
    li r3, 0x18
    bl fn_800969D0
    L_00028A78:
    lwz r4, 0x180(r27)
    lis r0, 0x4330
    lis r5, lbl_12_rodata_D60@ha
    lis r3, lbl_12_rodata_EE8@ha
    xoris r4, r4, 0x8000
    stw r0, 0x308(r1)
    lfd f2, lbl_12_rodata_D60@l(r5)
    stw r4, 0x30c(r1)
    lfs f0, lbl_12_rodata_EE8@l(r3)
    lfd f1, 0x308(r1)
    fsubs f1, f1, f2
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00028AF8
    lis r4, lbl_12_rodata_D58@ha
    lis r3, lbl_12_rodata_E44@ha
    lfs f0, lbl_12_rodata_D58@l(r4)
    mr r5, r27
    lfs f1, lbl_12_rodata_E44@l(r3)
    addi r3, r1, 0x58
    stfs f0, 0xe4(r1)
    addi r4, r27, 0x1c8
    addi r7, r1, 0xe4
    li r6, 0x232
    stfs f0, 0xe8(r1)
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    stfs f0, 0xec(r1)
    bl fn_800D335C
    li r0, 0x1
    sth r0, 0x19e(r27)
    L_00028AF8:
    lwz r3, 0x1c8(r27)
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_00028B1C
    lwz r3, 0x0(r3)
    lwz r0, 0x1cc(r27)
    cmplw r3, r0
    bne L_00028B1C
    li r4, 0x1
    L_00028B1C:
    clrlwi. r0, r4, 24
    beq L_00028B40
    lwz r5, 0x1c8(r27)
    addi r3, r1, 0x50
    lwz r0, 0x1cc(r27)
    addi r4, r27, 0x40
    stw r5, 0x50(r1)
    stw r0, 0x54(r1)
    bl fn_800D2EF8
    L_00028B40:
    lwz r0, 0x180(r27)
    cmpwi r0, 0x0
    bgt L_00028C30
    lwz r3, 0x1c4(r27)
    addi r4, r1, 0xe4
    addi r5, r27, 0x100
    addi r6, r1, 0x70
    lfs f0, 0x80(r3)
    stfs f0, 0xe4(r1)
    lfs f0, 0x84(r3)
    stfs f0, 0xe8(r1)
    lfs f0, 0x88(r3)
    stfs f0, 0xec(r1)
    lwz r0, 0x90(r3)
    sth r0, 0x70(r1)
    lwz r0, 0x94(r3)
    sth r0, 0x72(r1)
    lwz r0, 0x98(r3)
    sth r0, 0x74(r1)
    lwz r3, 0x10(r27)
    bl fn_12_2A6B0
    lis r4, lbl_12_rodata_D54@ha
    lis r3, lbl_12_rodata_D58@ha
    addi r5, r4, lbl_12_rodata_D54@l
    lfs f2, lbl_12_rodata_D58@l(r3)
    lfs f1, 0x0(r5)
    addi r4, r27, 0x118
    li r3, 0x85
    li r5, 0x0
    li r6, 0x0
    bl fn_8009145C
    lis r4, lbl_12_rodata_E44@ha
    addi r3, r1, 0x48
    lfs f1, lbl_12_rodata_E44@l(r4)
    addi r7, r27, 0x118
    li r4, 0x0
    li r5, 0x0
    li r6, 0x233
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lis r3, 0x1
    li r0, 0xd
    subi r3, r3, 0x4c00
    stw r3, 0x180(r27)
    sth r0, 0x174(r27)
    b L_00028C30
    lwz r0, 0x180(r27)
    cmpwi r0, 0x0
    bgt L_00028C30
    lis r3, lbl_802B2900@ha
    mr r4, r27
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CE84
    lis r3, lbl_802B2900@ha
    mr r4, r27
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    b L_00029448
    L_00028C30:
    lha r3, 0xde(r27)
    extsh. r0, r3
    bgt L_00029024
    lha r0, 0x174(r27)
    cmpwi r0, 0xc
    bge L_00029080
    li r0, 0x1
    lis r4, lbl_12_rodata_D54@ha
    lis r3, lbl_12_rodata_D58@ha
    sth r0, 0x17e(r27)
    addi r5, r4, lbl_12_rodata_D54@l
    li r0, 0xc
    addi r4, r3, lbl_12_rodata_D58@l
    sth r0, 0x174(r27)
    lfs f1, 0x0(r5)
    li r3, 0x7c
    lfs f2, 0x0(r4)
    li r4, 0x80
    li r5, 0x0
    li r6, 0x0
    bl fn_80091E9C
    lis r3, lbl_12_rodata_DA0@ha
    lwz r28, 0x1c4(r27)
    lfs f0, lbl_12_rodata_DA0@l(r3)
    li r0, 0x9
    sth r0, 0x19a(r28)
    addi r3, r28, 0x144
    fres f1, f0
    li r4, 0xc
    bl fn_80094B80
    li r29, 0x1
    lis r3, 0x1
    sth r29, 0x19c(r28)
    addi r0, r3, 0x2c00
    mr r30, r27
    li r26, 0x0
    lwz r3, 0x1c4(r27)
    li r28, 0x6
    sth r29, 0x1d0(r3)
    stw r0, 0x180(r27)
    L_00028CD0:
    li r3, 0x4
    bl fn_80015AFC
    cmpwi r3, 0x80
    bge L_00028D04
    lwz r3, 0x1a4(r30)
    lha r0, 0x326(r3)
    cmpwi r0, 0x0
    bne L_00028CF4
    sth r29, 0x326(r3)
    L_00028CF4:
    lwz r3, 0x1a4(r30)
    sth r28, 0x322(r3)
    lwz r3, 0x1a4(r30)
    sth r29, 0x328(r3)
    L_00028D04:
    addi r26, r26, 0x1
    addi r30, r30, 0x4
    cmpwi r26, 0x4
    blt L_00028CD0
    mr r30, r27
    li r26, 0x0
    li r29, 0x7
    li r28, 0x1
    L_00028D24:
    li r3, 0x4
    bl fn_80015AFC
    cmpwi r3, 0x80
    bge L_00028D44
    lwz r3, 0x1b4(r30)
    sth r29, 0x1c0(r3)
    lwz r3, 0x1b4(r30)
    sth r28, 0x1c8(r3)
    L_00028D44:
    addi r26, r26, 0x1
    addi r30, r30, 0x4
    cmpwi r26, 0x4
    blt L_00028D24
    addi r29, r31, 0x98
    mr r30, r27
    li r28, 0x0
    addi r29, r29, 0xc
    L_00028D64:
    li r3, 0x4
    bl fn_80015AFC
    cmpwi r3, 0x80
    bge L_00029010
    addi r0, r28, 0x202
    li r3, 0x0
    stbx r3, r27, r0
    mr r6, r29
    addi r3, r1, 0x228
    addi r4, r30, 0x1d0
    li r5, 0x0
    bl fn_800139B8
    addi r3, r1, 0x228
    addi r5, r27, 0x144
    mr r4, r3
    bl fn_800134B4
    lis r3, lbl_802B2900@ha
    mr r4, r27
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x400
    bl fn_8003D1D4
    mr. r31, r3
    beq L_00028F88
    li r0, 0x110
    lis r4, fn_12_20BCC@ha
    lis r3, lbl_12_rodata_E74@ha
    sth r0, 0xe(r31)
    addi r0, r3, lbl_12_rodata_E74@l
    lis r5, fn_12_20BD0@ha
    lis r3, fn_12_20C00@ha
    stw r0, 0x1c(r31)
    addi r0, r3, fn_12_20C00@l
    addi r7, r5, fn_12_20BD0@l
    stw r0, 0x20(r31)
    addi r6, r4, fn_12_20BCC@l
    lis r3, lbl_12_rodata_D54@ha
    li r5, 0x7800
    lhz r4, 0x6(r31)
    li r0, 0x165f
    lfs f0, lbl_12_rodata_D54@l(r3)
    addi r3, r31, 0xcc
    ori r4, r4, 0x1
    sth r4, 0x6(r31)
    addi r4, r1, 0x228
    stw r7, 0x2c(r31)
    stw r6, 0x28(r31)
    stw r5, 0x104(r31)
    stfs f0, 0x108(r31)
    sth r0, 0x102(r31)
    bl fn_8001475C
    lfs f1, 0x250(r1)
    lis r3, lbl_12_rodata_D58@ha
    lfs f0, 0x24c(r1)
    fsubs f30, f1, f1
    lfs f1, 0x254(r1)
    fsubs f29, f0, f0
    lfs f0, lbl_12_rodata_D58@l(r3)
    fsubs f31, f1, f1
    fmuls f1, f30, f30
    fmadds f1, f29, f29, f1
    fmadds f1, f31, f31, f1
    fcmpo cr0, f1, f0
    ble L_00028F40
    frsqrte f1, f1
    lis r3, lbl_12_rodata_D4C@ha
    addi r4, r3, lbl_12_rodata_D4C@l
    li r3, 0x0
    lfs f0, 0x0(r4)
    frsp f1, f1
    fmuls f1, f1, f0
    fmuls f29, f29, f1
    fmuls f30, f30, f1
    fmuls f31, f31, f1
    bl fn_80015AFC
    subi r3, r3, 0x80
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    lis r4, lbl_12_rodata_D60@ha
    stw r3, 0x30c(r1)
    lis r3, lbl_12_rodata_D98@ha
    lfs f0, lbl_12_rodata_D98@l(r3)
    li r3, 0x0
    stw r0, 0x308(r1)
    lfd f2, lbl_12_rodata_D60@l(r4)
    lfd f1, 0x308(r1)
    fsubs f1, f1, f2
    fmadds f0, f1, f0, f29
    stfs f0, 0xc0(r31)
    bl fn_80015AFC
    subi r3, r3, 0x80
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    lis r4, lbl_12_rodata_D60@ha
    stw r3, 0x304(r1)
    lis r3, lbl_12_rodata_D98@ha
    lfs f0, lbl_12_rodata_D98@l(r3)
    li r3, 0x0
    stw r0, 0x300(r1)
    lfd f2, lbl_12_rodata_D60@l(r4)
    lfd f1, 0x300(r1)
    fsubs f1, f1, f2
    fmadds f0, f1, f0, f30
    stfs f0, 0xc4(r31)
    bl fn_80015AFC
    subi r3, r3, 0x80
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    lis r4, lbl_12_rodata_D60@ha
    stw r3, 0x2fc(r1)
    lis r3, lbl_12_rodata_D98@ha
    lfd f2, lbl_12_rodata_D60@l(r4)
    stw r0, 0x2f8(r1)
    lfs f0, lbl_12_rodata_D98@l(r3)
    lfd f1, 0x2f8(r1)
    fsubs f1, f1, f2
    fmadds f0, f1, f0, f31
    stfs f0, 0xc8(r31)
    b L_00028F4C
    L_00028F40:
    stfs f0, 0xc0(r31)
    stfs f0, 0xc4(r31)
    stfs f0, 0xc8(r31)
    L_00028F4C:
    li r3, 0x0
    bl fn_80015AFC
    subi r0, r3, 0x80
    li r3, 0x0
    slwi r0, r0, 1
    sth r0, 0xfc(r31)
    bl fn_80015AFC
    subi r0, r3, 0x80
    li r3, 0x0
    slwi r0, r0, 1
    sth r0, 0xfe(r31)
    bl fn_80015AFC
    subi r0, r3, 0x80
    slwi r0, r0, 1
    sth r0, 0x100(r31)
    L_00028F88:
    cmplwi r31, 0x0
    beq L_00029010
    lwz r0, 0x188(r27)
    srawi r3, r0, 3
    bl fn_8015EFD0
    lis r4, lbl_12_rodata_EEC@ha
    lfs f3, 0x228(r1)
    lfs f2, lbl_12_rodata_EEC@l(r4)
    lis r3, lbl_12_rodata_D4C@ha
    lfs f0, 0xc0(r31)
    fmuls f4, f2, f1
    lfs f2, lbl_12_rodata_D4C@l(r3)
    fmadds f0, f3, f4, f0
    stfs f0, 0xc0(r31)
    lfs f1, 0x22c(r1)
    lfs f0, 0xc4(r31)
    fmadds f0, f1, f4, f0
    stfs f0, 0xc4(r31)
    lfs f1, 0x230(r1)
    lfs f0, 0xc8(r31)
    fmadds f0, f1, f4, f0
    stfs f0, 0xc8(r31)
    lfs f1, 0x234(r1)
    lfs f0, 0xc0(r31)
    fmadds f0, f1, f2, f0
    stfs f0, 0xc0(r31)
    lfs f1, 0x238(r1)
    lfs f0, 0xc4(r31)
    fmadds f0, f1, f2, f0
    stfs f0, 0xc4(r31)
    lfs f1, 0x23c(r1)
    lfs f0, 0xc8(r31)
    fmadds f0, f1, f2, f0
    stfs f0, 0xc8(r31)
    L_00029010:
    addi r28, r28, 0x1
    addi r30, r30, 0x6
    cmpwi r28, 0x8
    blt L_00028D64
    b L_00029080
    L_00029024:
    lha r0, 0x17c(r27)
    cmpw r3, r0
    bgt L_00029080
    lha r0, 0x174(r27)
    cmpwi r0, 0xb
    beq L_00029080
    lis r3, lbl_12_rodata_DA0@ha
    li r0, 0x1
    lfs f0, lbl_12_rodata_DA0@l(r3)
    li r4, 0xb
    sth r0, 0x17e(r27)
    li r0, 0xb
    fres f1, f0
    sth r0, 0x174(r27)
    li r0, 0x8
    lwz r28, 0x1c4(r27)
    sth r0, 0x19a(r28)
    addi r3, r28, 0x144
    bl fn_80094B80
    li r3, 0x1
    li r0, 0x7800
    sth r3, 0x19c(r28)
    stw r0, 0x180(r27)
    L_00029080:
    lha r0, 0xde(r27)
    cmpwi r0, 0x0
    ble L_0002909C
    lis r4, lbl_12_rodata_EE0@ha
    addi r3, r27, 0x118
    lfs f1, lbl_12_rodata_EE0@l(r4)
    bl fn_8008A6F4
    L_0002909C:
    lwz r4, 0x180(r27)
    cmpwi r4, 0x0
    ble L_000290CC
    lis r3, lbl_80385AFC@ha
    lwz r0, lbl_80385AFC@l(r3)
    subf r0, r0, r4
    stw r0, 0x180(r27)
    lwz r0, 0x180(r27)
    cmpwi r0, 0x0
    bgt L_000290CC
    li r0, 0x0
    stw r0, 0x180(r27)
    L_000290CC:
    lwz r4, 0x184(r27)
    cmpwi r4, 0x0
    ble L_000290FC
    lis r3, lbl_80385AFC@ha
    lwz r0, lbl_80385AFC@l(r3)
    subf r0, r0, r4
    stw r0, 0x184(r27)
    lwz r0, 0x184(r27)
    cmpwi r0, 0x0
    bgt L_000290FC
    li r0, 0x0
    stw r0, 0x184(r27)
    L_000290FC:
    lis r3, lbl_80385AFC@ha
    lwz r5, 0x188(r27)
    addi r4, r3, lbl_80385AFC@l
    mr r3, r27
    lwz r0, 0x0(r4)
    add r0, r5, r0
    stw r0, 0x188(r27)
    bl fn_8001FDE0
    lis r3, 0xe
    lwz r4, 0x194(r27)
    addi r0, r3, 0x1000
    cmpw r4, r0
    bge L_00029140
    lis r3, lbl_80385AFC@ha
    lwz r0, lbl_80385AFC@l(r3)
    add r0, r4, r0
    stw r0, 0x194(r27)
    L_00029140:
    lha r0, 0xde(r27)
    cmpwi r0, 0x0
    ble L_000291D8
    lwz r0, 0x188(r27)
    srawi r3, r0, 3
    bl fn_8015EFD0
    lis r3, lbl_12_rodata_E20@ha
    lis r4, lbl_12_rodata_D54@ha
    addi r5, r3, lbl_12_rodata_E20@l
    li r30, 0x0
    lfs f0, 0x0(r5)
    lis r3, lbl_12_rodata_EF0@ha
    lfs f30, lbl_12_rodata_D54@l(r4)
    mr r28, r30
    fmuls f0, f0, f1
    lfs f31, lbl_12_rodata_EF0@l(r3)
    mr r29, r27
    fctiwz f0, f0
    stfd f0, 0x308(r1)
    lwz r0, 0x30c(r1)
    sth r0, 0x200(r27)
    L_00029194:
    lwz r0, 0x188(r27)
    slwi r0, r0, 2
    add r3, r0, r28
    bl fn_8015EFD0
    fsubs f0, f30, f1
    addi r30, r30, 0x1
    addis r28, r28, 0x1
    cmpwi r30, 0x8
    fmuls f0, f31, f0
    addi r28, r28, -0x8000
    fctiwz f0, f0
    stfd f0, 0x308(r1)
    lwz r0, 0x30c(r1)
    sth r0, 0x1d0(r29)
    addi r29, r29, 0x6
    blt L_00029194
    b L_00029234
    L_000291D8:
    lha r3, 0x200(r27)
    lis r0, 0x4330
    lis r5, lbl_12_rodata_D60@ha
    lis r6, lbl_12_rodata_D7C@ha
    xoris r4, r3, 0x8000
    lis r3, lbl_80385B00@ha
    stw r4, 0x30c(r1)
    lfd f3, lbl_12_rodata_D60@l(r5)
    stw r0, 0x308(r1)
    lfs f4, lbl_12_rodata_D7C@l(r6)
    lfd f0, 0x308(r1)
    stw r4, 0x304(r1)
    fsubs f2, f0, f3
    lfs f1, lbl_80385B00@l(r3)
    stw r0, 0x300(r1)
    lfd f0, 0x300(r1)
    fmuls f2, f4, f2
    fsubs f0, f0, f3
    fnmsubs f0, f2, f1, f0
    fctiwz f0, f0
    stfd f0, 0x2f8(r1)
    lwz r0, 0x2fc(r1)
    sth r0, 0x200(r27)
    L_00029234:
    lha r4, 0x1d4(r27)
    mr r3, r27
    lha r0, 0x200(r27)
    add r0, r4, r0
    sth r0, 0x1d4(r27)
    lha r4, 0x1da(r27)
    lha r0, 0x200(r27)
    add r0, r4, r0
    sth r0, 0x1da(r27)
    lha r4, 0x1e0(r27)
    lha r0, 0x200(r27)
    add r0, r4, r0
    sth r0, 0x1e0(r27)
    lha r4, 0x1e6(r27)
    lha r0, 0x200(r27)
    add r0, r4, r0
    sth r0, 0x1e6(r27)
    lha r4, 0x1ec(r27)
    lha r0, 0x200(r27)
    add r0, r4, r0
    sth r0, 0x1ec(r27)
    lha r4, 0x1f2(r27)
    lha r0, 0x200(r27)
    add r0, r4, r0
    sth r0, 0x1f2(r27)
    lha r4, 0x1f8(r27)
    lha r0, 0x200(r27)
    add r0, r4, r0
    sth r0, 0x1f8(r27)
    lha r4, 0x1fe(r27)
    lha r0, 0x200(r27)
    add r0, r4, r0
    sth r0, 0x1fe(r27)
    bl fn_12_1F604
    lis r3, lbl_12_rodata_D34@ha
    lha r9, 0x174(r27)
    addi r8, r3, lbl_12_rodata_D34@l
    lwz r7, 0x0(r8)
    cmpwi r9, 0x6
    lwz r6, 0x4(r8)
    lwz r5, 0x8(r8)
    lwz r4, 0xc(r8)
    lwz r3, 0x10(r8)
    lwz r0, 0x14(r8)
    stw r7, 0xf0(r1)
    stw r6, 0xf4(r1)
    stw r5, 0xf8(r1)
    stw r4, 0xfc(r1)
    stw r3, 0x100(r1)
    stw r0, 0x104(r1)
    blt L_000293FC
    cmpwi r9, 0xa
    bgt L_000293FC
    lwz r4, 0x190(r27)
    cmpwi r4, 0x0
    bgt L_000293EC
    lha r0, 0x17a(r27)
    lis r4, 0x4330
    lis r3, lbl_12_rodata_D60@ha
    lis r7, lbl_12_rodata_D50@ha
    xoris r0, r0, 0x8000
    stw r4, 0x300(r1)
    addi r5, r3, lbl_12_rodata_D60@l
    lha r6, 0xde(r27)
    stw r0, 0x304(r1)
    lis r3, lbl_12_rodata_D4C@ha
    lfd f3, 0x0(r5)
    xoris r0, r6, 0x8000
    lfd f0, 0x300(r1)
    stw r0, 0x30c(r1)
    fsubs f1, f0, f3
    lfs f4, lbl_12_rodata_D50@l(r7)
    stw r4, 0x308(r1)
    lfs f0, lbl_12_rodata_D4C@l(r3)
    fres f1, f1
    lfd f2, 0x308(r1)
    fsubs f2, f2, f3
    fmuls f2, f4, f2
    fnmsubs f0, f2, f1, f0
    fctiwz f0, f0
    stfd f0, 0x2f8(r1)
    lwz r28, 0x2fc(r1)
    cmpwi r28, 0x2
    ble L_00029388
    li r28, 0x2
    L_00029388:
    cmpwi r28, 0x0
    bge L_00029394
    li r28, 0x0
    L_00029394:
    li r3, 0x0
    bl fn_80015AFC
    clrlslwi r5, r3, 30, 1
    slwi r0, r28, 3
    lis r4, lbl_12_rodata_D54@ha
    lis r3, lbl_12_rodata_D58@ha
    add r0, r0, r5
    lfs f1, lbl_12_rodata_D54@l(r4)
    addi r5, r3, lbl_12_rodata_D58@l
    addi r6, r1, 0xf0
    lhax r3, r6, r0
    li r4, 0x80
    lfs f2, 0x0(r5)
    li r5, 0x0
    li r6, 0x0
    bl fn_80091E9C
    li r3, 0x4
    bl fn_80015AFC
    addi r0, r3, 0x384
    slwi r0, r0, 8
    stw r0, 0x190(r27)
    b L_000293FC
    L_000293EC:
    lis r3, lbl_80385AFC@ha
    lwz r0, lbl_80385AFC@l(r3)
    subf r0, r0, r4
    stw r0, 0x190(r27)
    L_000293FC:
    lha r0, 0x17a(r27)
    lis r3, 0x4330
    lis r4, lbl_12_rodata_D60@ha
    lha r6, 0xde(r27)
    xoris r0, r0, 0x8000
    stw r3, 0x300(r1)
    addi r5, r4, lbl_12_rodata_D60@l
    xoris r4, r6, 0x8000
    stw r0, 0x304(r1)
    lfd f2, 0x0(r5)
    lfd f0, 0x300(r1)
    stw r4, 0x30c(r1)
    fsubs f0, f0, f2
    stw r3, 0x308(r1)
    fres f0, f0
    lfd f1, 0x308(r1)
    fsubs f1, f1, f2
    fmuls f1, f1, f0
    bl fn_800FCC9C
    L_00029448:
    psq_l f31, 0x358(r1), 0, 0
    lfd f31, 0x350(r1)
    psq_l f30, 0x348(r1), 0, 0
    lfd f30, 0x340(r1)
    psq_l f29, 0x338(r1), 0, 0
    lfd f29, 0x330(r1)
    lmw r26, 0x318(r1)
    lwz r0, 0x364(r1)
    mtlr r0
    addi r1, r1, 0x360
    blr
}
