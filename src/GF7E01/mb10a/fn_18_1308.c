#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 jumptable_18_data_540[];
extern u8 lbl_18_bss_264[];
extern u8 lbl_18_bss_268[];
extern u8 lbl_18_rodata_74[];
extern u8 lbl_18_rodata_78[];
extern u8 lbl_18_rodata_7C[];
extern u8 lbl_18_rodata_90[];
extern u8 lbl_18_rodata_B0[];
extern u8 lbl_18_rodata_B8[];
extern u8 lbl_18_rodata_C0[];
extern u8 lbl_18_rodata_C4[];
extern u8 lbl_18_rodata_C8[];
extern u8 lbl_18_rodata_CC[];
extern u8 lbl_18_rodata_D0[];
extern u8 lbl_18_rodata_D4[];
extern u8 lbl_80385B00[];
extern u8 lbl_80385B08[];
extern void fn_8003C180(void);
extern void fn_8003C7E8(void);
extern void fn_8003C844(void);
extern void fn_8009145C(void);
extern void fn_8015F1BC(void);

asm void fn_18_1308(void) {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stfd f30, 0x30(r1)
    psq_st f30, 0x38(r1), 0, 0
    stw r31, 0x2c(r1)
    mr r31, r3
    lbz r0, 0xe5(r3)
    cmplwi r0, 0x0
    bne L_00001648
    lbz r0, 0xe4(r31)
    cmplwi r0, 0xa
    bgt L_00001648
    lis r3, jumptable_18_data_540@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_18_data_540@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r5, 0x1
    lis r3, lbl_18_rodata_74@ha
    stb r5, 0x12c(r31)
    addi r4, r3, lbl_18_rodata_74@l
    lis r3, lbl_18_rodata_C0@ha
    li r0, 0x0
    stb r5, 0x120(r31)
    lfs f1, 0x0(r4)
    sth r0, 0xd6(r31)
    lfs f0, lbl_18_rodata_C0@l(r3)
    sth r0, 0xd8(r31)
    stfs f1, 0xdc(r31)
    stfs f0, 0xe0(r31)
    lbz r3, 0xe4(r31)
    addi r0, r3, 0x1
    stb r0, 0xe4(r31)
    stb r5, 0xe5(r31)
    b L_00001648
    lis r4, lbl_18_bss_264@ha
    lis r3, lbl_18_rodata_74@ha
    lwz r6, lbl_18_bss_264@l(r4)
    li r5, 0x5
    li r4, 0x0
    lfs f0, lbl_18_rodata_74@l(r3)
    lfs f1, 0x0(r6)
    li r0, 0x1
    sth r5, 0xd6(r31)
    sth r4, 0xd8(r31)
    stfs f0, 0xdc(r31)
    stfs f1, 0xe0(r31)
    lbz r3, 0xe4(r31)
    addi r3, r3, 0x1
    stb r3, 0xe4(r31)
    stb r0, 0xe5(r31)
    b L_00001648
    li r6, 0x1
    lis r3, lbl_18_bss_264@ha
    stb r6, 0x12d(r31)
    addi r5, r3, lbl_18_bss_264@l
    lis r3, lbl_18_rodata_74@ha
    li r4, 0x2
    lwz r5, 0x0(r5)
    li r0, 0x0
    lfs f0, lbl_18_rodata_74@l(r3)
    lfs f1, 0x4(r5)
    sth r4, 0xd6(r31)
    sth r0, 0xd8(r31)
    stfs f0, 0xdc(r31)
    stfs f1, 0xe0(r31)
    lbz r3, 0xe4(r31)
    addi r0, r3, 0x1
    stb r0, 0xe4(r31)
    stb r6, 0xe5(r31)
    b L_00001648
    li r5, 0x1
    lis r3, lbl_18_rodata_74@ha
    stb r5, 0x12e(r31)
    li r4, 0x3
    li r0, 0x0
    lfs f0, lbl_18_rodata_74@l(r3)
    sth r4, 0xd6(r31)
    sth r0, 0xd8(r31)
    stfs f0, 0xdc(r31)
    stfs f0, 0xe0(r31)
    lbz r3, 0xe4(r31)
    addi r0, r3, 0x1
    stb r0, 0xe4(r31)
    stb r5, 0xe5(r31)
    b L_00001648
    lis r4, lbl_18_bss_264@ha
    lis r3, lbl_18_rodata_74@ha
    addi r5, r4, lbl_18_bss_264@l
    lfs f0, lbl_18_rodata_74@l(r3)
    lwz r5, 0x0(r5)
    li r4, 0x0
    li r0, 0x1
    lfs f1, 0x1c(r5)
    sth r4, 0xd6(r31)
    sth r4, 0xd8(r31)
    stfs f0, 0xdc(r31)
    stfs f1, 0xe0(r31)
    lbz r3, 0xe4(r31)
    addi r3, r3, 0x1
    stb r3, 0xe4(r31)
    stb r0, 0xe5(r31)
    b L_00001648
    lis r4, lbl_18_bss_264@ha
    lis r3, lbl_18_rodata_74@ha
    lwz r6, lbl_18_bss_264@l(r4)
    li r5, 0x4
    li r4, 0x0
    lfs f0, lbl_18_rodata_74@l(r3)
    lfs f1, 0x20(r6)
    li r0, 0x1
    sth r5, 0xd6(r31)
    sth r4, 0xd8(r31)
    stfs f0, 0xdc(r31)
    stfs f1, 0xe0(r31)
    lbz r3, 0xe4(r31)
    addi r3, r3, 0x1
    stb r3, 0xe4(r31)
    stb r0, 0xe5(r31)
    b L_00001648
    lis r4, lbl_18_bss_264@ha
    lis r3, lbl_18_rodata_74@ha
    lwz r6, lbl_18_bss_264@l(r4)
    li r5, 0x5
    li r4, 0x0
    lfs f0, lbl_18_rodata_74@l(r3)
    lfs f1, 0x0(r6)
    li r0, 0x1
    sth r5, 0xd6(r31)
    sth r4, 0xd8(r31)
    stfs f0, 0xdc(r31)
    stfs f1, 0xe0(r31)
    lbz r3, 0xe4(r31)
    addi r3, r3, 0x1
    stb r3, 0xe4(r31)
    stb r0, 0xe5(r31)
    b L_00001648
    li r5, 0x1
    lis r3, lbl_18_bss_264@ha
    stb r5, 0x12d(r31)
    addi r4, r3, lbl_18_bss_264@l
    lis r3, lbl_18_rodata_74@ha
    li r0, 0x0
    lwz r4, 0x0(r4)
    lfs f0, lbl_18_rodata_74@l(r3)
    lfs f1, 0x4(r4)
    sth r5, 0xd6(r31)
    sth r0, 0xd8(r31)
    stfs f0, 0xdc(r31)
    stfs f1, 0xe0(r31)
    lbz r3, 0xe4(r31)
    addi r0, r3, 0x1
    stb r0, 0xe4(r31)
    stb r5, 0xe5(r31)
    b L_00001648
    li r5, 0x1
    lis r3, lbl_18_rodata_74@ha
    stb r5, 0x12e(r31)
    li r4, 0x3
    li r0, 0x0
    lfs f0, lbl_18_rodata_74@l(r3)
    sth r4, 0xd6(r31)
    sth r0, 0xd8(r31)
    stfs f0, 0xdc(r31)
    stfs f0, 0xe0(r31)
    lbz r3, 0xe4(r31)
    addi r0, r3, 0x1
    stb r0, 0xe4(r31)
    stb r5, 0xe5(r31)
    b L_00001648
    lis r4, lbl_18_bss_264@ha
    lis r3, lbl_18_rodata_74@ha
    addi r5, r4, lbl_18_bss_264@l
    lfs f0, lbl_18_rodata_74@l(r3)
    lwz r5, 0x0(r5)
    li r4, 0x0
    li r0, 0x1
    lfs f1, 0x1c(r5)
    sth r4, 0xd6(r31)
    sth r4, 0xd8(r31)
    stfs f0, 0xdc(r31)
    stfs f1, 0xe0(r31)
    lbz r3, 0xe4(r31)
    addi r3, r3, 0x1
    stb r3, 0xe4(r31)
    stb r0, 0xe5(r31)
    b L_00001648
    lis r4, lbl_18_bss_264@ha
    lis r3, lbl_18_rodata_74@ha
    lwz r6, lbl_18_bss_264@l(r4)
    li r5, 0x4
    li r4, 0x0
    lfs f0, lbl_18_rodata_74@l(r3)
    lfs f1, 0x20(r6)
    li r0, 0x1
    sth r5, 0xd6(r31)
    sth r4, 0xd8(r31)
    stfs f0, 0xdc(r31)
    stfs f1, 0xe0(r31)
    lbz r3, 0xe4(r31)
    addi r3, r3, 0x1
    stb r3, 0xe4(r31)
    stb r0, 0xe5(r31)
    stb r0, 0xe4(r31)
    L_00001648:
    lha r3, 0xd6(r31)
    cmpwi r3, 0x3
    beq L_000019E0
    bge L_00001668
    cmpwi r3, 0x0
    beq L_00001678
    bge L_000016A8
    b L_00001D64
    L_00001668:
    cmpwi r3, 0x5
    beq L_00001D04
    bge L_00001D64
    b L_00001C6C
    L_00001678:
    lis r3, lbl_80385B08@ha
    lfs f1, 0xdc(r31)
    lfs f0, lbl_80385B08@l(r3)
    fadds f0, f1, f0
    stfs f0, 0xdc(r31)
    lfs f1, 0xdc(r31)
    lfs f0, 0xe0(r31)
    fcmpo cr0, f1, f0
    ble L_00001D64
    li r0, 0x0
    stb r0, 0xe5(r31)
    b L_00001D64
    L_000016A8:
    lha r0, 0xd8(r31)
    cmpwi r0, 0x1
    beq L_000017C0
    bge L_000016C4
    cmpwi r0, 0x0
    bge L_000016D0
    b L_00001D64
    L_000016C4:
    cmpwi r0, 0x3
    bge L_00001D64
    b L_00001934
    L_000016D0:
    cmpwi r3, 0x1
    bne L_00001730
    lis r4, lbl_18_rodata_C4@ha
    lis r3, lbl_80385B00@ha
    addi r5, r4, lbl_18_rodata_C4@l
    lfs f2, lbl_80385B00@l(r3)
    lfs f3, 0x0(r5)
    lis r3, lbl_18_rodata_B0@ha
    lfs f1, 0x104(r31)
    lis r4, lbl_18_bss_268@ha
    lfs f0, lbl_18_rodata_B0@l(r3)
    fnmsubs f1, f3, f2, f1
    stfs f1, 0x104(r31)
    lwz r3, lbl_18_bss_268@l(r4)
    lfs f2, 0x104(r31)
    lfs f1, 0x0(r3)
    fdivs f0, f1, f0
    fneg f0, f0
    fcmpo cr0, f0, f2
    ble L_00001724
    b L_00001728
    L_00001724:
    fmr f0, f2
    L_00001728:
    stfs f0, 0x104(r31)
    b L_00001780
    L_00001730:
    lis r4, lbl_18_rodata_C4@ha
    lis r3, lbl_80385B00@ha
    addi r5, r4, lbl_18_rodata_C4@l
    lfs f2, lbl_80385B00@l(r3)
    lfs f3, 0x0(r5)
    lis r3, lbl_18_rodata_B0@ha
    lfs f1, 0x104(r31)
    lis r4, lbl_18_bss_268@ha
    lfs f0, lbl_18_rodata_B0@l(r3)
    fmadds f1, f3, f2, f1
    stfs f1, 0x104(r31)
    lwz r3, lbl_18_bss_268@l(r4)
    lfs f2, 0x104(r31)
    lfs f1, 0x0(r3)
    fdivs f0, f1, f0
    fcmpo cr0, f2, f0
    ble L_00001778
    b L_0000177C
    L_00001778:
    fmr f0, f2
    L_0000177C:
    stfs f0, 0x104(r31)
    L_00001780:
    lis r3, lbl_80385B08@ha
    lfs f1, 0xdc(r31)
    lfs f0, lbl_80385B08@l(r3)
    fadds f0, f1, f0
    stfs f0, 0xdc(r31)
    lfs f1, 0xdc(r31)
    lfs f0, 0xe0(r31)
    fcmpo cr0, f1, f0
    ble L_00001D64
    lis r3, lbl_18_rodata_74@ha
    lfs f0, lbl_18_rodata_74@l(r3)
    stfs f0, 0xec(r31)
    lha r3, 0xd8(r31)
    addi r0, r3, 0x1
    sth r0, 0xd8(r31)
    b L_00001D64
    L_000017C0:
    lis r3, lbl_80385B00@ha
    lfs f2, 0x104(r31)
    lfs f0, 0xec(r31)
    lfs f1, lbl_80385B00@l(r3)
    fmadds f0, f2, f1, f0
    stfs f0, 0xec(r31)
    lha r0, 0xd6(r31)
    cmpwi r0, 0x1
    bne L_000017F0
    lis r3, lbl_18_rodata_C8@ha
    lfs f31, lbl_18_rodata_C8@l(r3)
    b L_000017F8
    L_000017F0:
    lis r3, lbl_18_rodata_CC@ha
    lfs f31, lbl_18_rodata_CC@l(r3)
    L_000017F8:
    lfs f1, 0x100(r31)
    bl fn_8003C844
    fmr f30, f1
    lfs f1, 0xc8(r31)
    lfs f2, 0xd0(r31)
    bl fn_8015F1BC
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    lis r4, lbl_18_rodata_B8@ha
    lis r3, lbl_18_rodata_90@ha
    lfd f2, lbl_18_rodata_B8@l(r4)
    stw r0, 0x8(r1)
    lfs f0, lbl_18_rodata_90@l(r3)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fdivs f0, f1, f0
    fsubs f0, f0, f30
    fadds f1, f31, f0
    bl fn_8003C7E8
    lis r3, lbl_18_rodata_74@ha
    lfs f0, lbl_18_rodata_74@l(r3)
    fcmpo cr0, f1, f0
    bge L_000018B0
    lfs f1, 0x100(r31)
    bl fn_8003C844
    fmr f30, f1
    lfs f1, 0xc8(r31)
    lfs f2, 0xd0(r31)
    bl fn_8015F1BC
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x14(r1)
    lis r4, lbl_18_rodata_B8@ha
    lis r3, lbl_18_rodata_90@ha
    lfd f2, lbl_18_rodata_B8@l(r4)
    stw r0, 0x10(r1)
    lfs f0, lbl_18_rodata_90@l(r3)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    fdivs f0, f1, f0
    fsubs f0, f0, f30
    fadds f1, f31, f0
    bl fn_8003C7E8
    fneg f1, f1
    b L_00001900
    L_000018B0:
    lfs f1, 0x100(r31)
    bl fn_8003C844
    fmr f30, f1
    lfs f1, 0xc8(r31)
    lfs f2, 0xd0(r31)
    bl fn_8015F1BC
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x1c(r1)
    lis r4, lbl_18_rodata_B8@ha
    lis r3, lbl_18_rodata_90@ha
    lfd f2, lbl_18_rodata_B8@l(r4)
    stw r0, 0x18(r1)
    lfs f0, lbl_18_rodata_90@l(r3)
    lfd f1, 0x18(r1)
    fsubs f1, f1, f2
    fdivs f0, f1, f0
    fsubs f0, f0, f30
    fadds f1, f31, f0
    bl fn_8003C7E8
    L_00001900:
    lis r3, lbl_18_rodata_D0@ha
    lfs f0, lbl_18_rodata_D0@l(r3)
    fcmpo cr0, f1, f0
    blt L_00001924
    lis r3, lbl_18_rodata_7C@ha
    lfs f1, 0xec(r31)
    lfs f0, lbl_18_rodata_7C@l(r3)
    fcmpo cr0, f1, f0
    ble L_00001D64
    L_00001924:
    lha r3, 0xd8(r31)
    addi r0, r3, 0x1
    sth r0, 0xd8(r31)
    b L_00001D64
    L_00001934:
    cmpwi r3, 0x1
    bne L_00001980
    lis r3, lbl_18_rodata_D4@ha
    lis r4, lbl_80385B00@ha
    addi r5, r3, lbl_18_rodata_D4@l
    lfs f1, lbl_80385B00@l(r4)
    lfs f2, 0x0(r5)
    lis r3, lbl_18_rodata_74@ha
    lfs f0, 0x104(r31)
    lfs f3, lbl_18_rodata_74@l(r3)
    fmadds f0, f2, f1, f0
    stfs f0, 0x104(r31)
    lfs f0, 0x104(r31)
    fcmpo cr0, f0, f3
    ble L_00001974
    b L_00001978
    L_00001974:
    fmr f3, f0
    L_00001978:
    stfs f3, 0x104(r31)
    b L_000019C0
    L_00001980:
    lis r3, lbl_18_rodata_D4@ha
    lis r4, lbl_80385B00@ha
    addi r5, r3, lbl_18_rodata_D4@l
    lfs f1, lbl_80385B00@l(r4)
    lfs f2, 0x0(r5)
    lis r3, lbl_18_rodata_74@ha
    lfs f0, 0x104(r31)
    lfs f3, lbl_18_rodata_74@l(r3)
    fnmsubs f0, f2, f1, f0
    stfs f0, 0x104(r31)
    lfs f0, 0x104(r31)
    fcmpo cr0, f3, f0
    ble L_000019B8
    b L_000019BC
    L_000019B8:
    fmr f3, f0
    L_000019BC:
    stfs f3, 0x104(r31)
    L_000019C0:
    lis r3, lbl_18_rodata_74@ha
    lfs f0, 0x104(r31)
    lfs f1, lbl_18_rodata_74@l(r3)
    fcmpu cr0, f1, f0
    bne L_00001D64
    li r0, 0x0
    stb r0, 0xe5(r31)
    b L_00001D64
    L_000019E0:
    lha r0, 0xd8(r31)
    cmpwi r0, 0x2
    beq L_00001B38
    bge L_00001A00
    cmpwi r0, 0x0
    beq L_00001A10
    bge L_00001A7C
    b L_00001D64
    L_00001A00:
    cmpwi r0, 0x4
    beq L_00001BFC
    bge L_00001D64
    b L_00001B98
    L_00001A10:
    li r0, 0x1
    lis r3, lbl_18_bss_264@ha
    stb r0, 0xe6(r31)
    addi r4, r3, lbl_18_bss_264@l
    lis r5, lbl_80385B08@ha
    lis r3, lbl_18_rodata_7C@ha
    lwz r4, 0x0(r4)
    lfs f1, lbl_80385B08@l(r5)
    lfs f0, 0x8(r4)
    lfs f2, 0xf0(r31)
    fdivs f1, f1, f0
    lfs f0, lbl_18_rodata_7C@l(r3)
    fadds f1, f2, f1
    stfs f1, 0xf0(r31)
    lfs f1, 0xf0(r31)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00001D64
    stfs f0, 0xf0(r31)
    lis r3, lbl_18_rodata_74@ha
    lfs f0, lbl_18_rodata_74@l(r3)
    stb r0, 0xe7(r31)
    stfs f0, 0xdc(r31)
    lha r3, 0xd8(r31)
    addi r0, r3, 0x1
    sth r0, 0xd8(r31)
    b L_00001D64
    L_00001A7C:
    lbz r0, 0x108(r31)
    cmplwi r0, 0x0
    bne L_00001ABC
    lis r3, lbl_18_bss_264@ha
    lis r5, lbl_18_rodata_78@ha
    addi r3, r3, lbl_18_bss_264@l
    lfs f2, 0xdc(r31)
    lwz r3, 0x0(r3)
    lis r4, lbl_18_rodata_74@ha
    lfs f1, lbl_18_rodata_78@l(r5)
    lfs f0, 0xc(r3)
    li r3, 0x0
    fdivs f3, f2, f0
    lfs f2, lbl_18_rodata_74@l(r4)
    bl fn_8003C180
    stfs f1, 0xf4(r31)
    L_00001ABC:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_18_bss_264@ha
    lfs f1, 0xdc(r31)
    addi r3, r3, lbl_18_bss_264@l
    lfs f0, lbl_80385B08@l(r4)
    fadds f0, f1, f0
    stfs f0, 0xdc(r31)
    lwz r3, 0x0(r3)
    lfs f1, 0xdc(r31)
    lfs f0, 0xc(r3)
    fcmpo cr0, f1, f0
    ble L_00001D64
    lbz r0, 0x108(r31)
    cmplwi r0, 0x0
    bne L_00001B0C
    lis r3, lbl_18_rodata_74@ha
    lfs f0, lbl_18_rodata_74@l(r3)
    stfs f0, 0xf4(r31)
    stfs f0, 0xf8(r31)
    stfs f0, 0xfc(r31)
    L_00001B0C:
    li r0, 0x0
    lis r3, lbl_18_rodata_74@ha
    stb r0, 0xe7(r31)
    li r0, 0x1
    lfs f0, lbl_18_rodata_74@l(r3)
    stb r0, 0xe8(r31)
    stfs f0, 0xdc(r31)
    lha r3, 0xd8(r31)
    addi r0, r3, 0x1
    sth r0, 0xd8(r31)
    b L_00001D64
    L_00001B38:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_18_bss_264@ha
    lfs f1, 0xdc(r31)
    addi r3, r3, lbl_18_bss_264@l
    lfs f0, lbl_80385B08@l(r4)
    fadds f0, f1, f0
    stfs f0, 0xdc(r31)
    lwz r3, 0x0(r3)
    lfs f1, 0xdc(r31)
    lfs f0, 0x10(r3)
    fcmpo cr0, f1, f0
    ble L_00001D64
    li r4, 0x0
    lis r3, lbl_18_rodata_74@ha
    stb r4, 0xe6(r31)
    li r0, 0x1
    lfs f0, lbl_18_rodata_74@l(r3)
    stb r4, 0xe8(r31)
    stb r0, 0x12f(r31)
    stfs f0, 0xdc(r31)
    lha r3, 0xd8(r31)
    addi r0, r3, 0x1
    sth r0, 0xd8(r31)
    b L_00001D64
    L_00001B98:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_18_bss_264@ha
    lfs f1, 0xdc(r31)
    addi r3, r3, lbl_18_bss_264@l
    lfs f0, lbl_80385B08@l(r4)
    fadds f0, f1, f0
    stfs f0, 0xdc(r31)
    lwz r3, 0x0(r3)
    lfs f1, 0xdc(r31)
    lfs f0, 0x14(r3)
    fcmpo cr0, f1, f0
    ble L_00001D64
    lbz r0, 0x108(r31)
    cmplwi r0, 0x0
    bne L_00001BEC
    lis r4, lbl_18_rodata_78@ha
    lis r3, lbl_18_rodata_7C@ha
    lfs f1, lbl_18_rodata_78@l(r4)
    lfs f0, lbl_18_rodata_7C@l(r3)
    stfs f1, 0xf4(r31)
    stfs f0, 0xfc(r31)
    L_00001BEC:
    lha r3, 0xd8(r31)
    addi r0, r3, 0x1
    sth r0, 0xd8(r31)
    b L_00001D64
    L_00001BFC:
    lis r3, lbl_18_bss_264@ha
    lis r5, lbl_80385B08@ha
    addi r4, r3, lbl_18_bss_264@l
    lfs f1, lbl_80385B08@l(r5)
    lwz r4, 0x0(r4)
    lis r3, lbl_18_rodata_74@ha
    lfs f2, 0xf0(r31)
    lfs f0, 0x18(r4)
    fdivs f1, f1, f0
    lfs f0, lbl_18_rodata_74@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0xf0(r31)
    lfs f1, 0xf0(r31)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00001C48
    stfs f0, 0xf0(r31)
    li r0, 0x0
    stb r0, 0xe5(r31)
    L_00001C48:
    lbz r0, 0x108(r31)
    cmplwi r0, 0x0
    bne L_00001D64
    lis r3, lbl_18_rodata_7C@ha
    lfs f0, 0xf0(r31)
    lfs f1, lbl_18_rodata_7C@l(r3)
    fsubs f0, f1, f0
    stfs f0, 0xf8(r31)
    b L_00001D64
    L_00001C6C:
    lha r0, 0xd8(r31)
    cmpwi r0, 0x1
    beq L_00001CD0
    bge L_00001D64
    cmpwi r0, 0x0
    bge L_00001C88
    b L_00001D64
    L_00001C88:
    lbz r0, 0x108(r31)
    cmplwi r0, 0x0
    bne L_00001CC0
    lis r4, lbl_18_rodata_7C@ha
    lis r3, lbl_18_rodata_74@ha
    li r0, 0x1
    lfs f1, lbl_18_rodata_7C@l(r4)
    lfs f2, lbl_18_rodata_74@l(r3)
    addi r4, r31, 0x70
    stb r0, 0x109(r31)
    li r3, 0x59
    li r5, 0x0
    li r6, 0x0
    bl fn_8009145C
    L_00001CC0:
    lha r3, 0xd8(r31)
    addi r0, r3, 0x1
    sth r0, 0xd8(r31)
    b L_00001D64
    L_00001CD0:
    li r0, 0x0
    lis r3, lbl_80385B08@ha
    stb r0, 0x109(r31)
    lfs f1, 0xdc(r31)
    lfs f0, lbl_80385B08@l(r3)
    fadds f0, f1, f0
    stfs f0, 0xdc(r31)
    lfs f1, 0xdc(r31)
    lfs f0, 0xe0(r31)
    fcmpo cr0, f1, f0
    ble L_00001D64
    stb r0, 0xe5(r31)
    b L_00001D64
    L_00001D04:
    lha r0, 0xd8(r31)
    cmpwi r0, 0x1
    beq L_00001D38
    bge L_00001D64
    cmpwi r0, 0x0
    bge L_00001D20
    b L_00001D64
    L_00001D20:
    li r0, 0x1
    stb r0, 0xe9(r31)
    lha r3, 0xd8(r31)
    addi r0, r3, 0x1
    sth r0, 0xd8(r31)
    b L_00001D64
    L_00001D38:
    lis r3, lbl_80385B08@ha
    lfs f1, 0xdc(r31)
    lfs f0, lbl_80385B08@l(r3)
    fadds f0, f1, f0
    stfs f0, 0xdc(r31)
    lfs f1, 0xdc(r31)
    lfs f0, 0xe0(r31)
    fcmpo cr0, f1, f0
    ble L_00001D64
    li r0, 0x0
    stb r0, 0xe5(r31)
    L_00001D64:
    psq_l f31, 0x48(r1), 0, 0
    lfd f31, 0x40(r1)
    psq_l f30, 0x38(r1), 0, 0
    lfd f30, 0x30(r1)
    lwz r0, 0x54(r1)
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}
