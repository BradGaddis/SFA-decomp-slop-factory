#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 lbl_11_rodata_E90[];
extern u8 lbl_11_rodata_E98[];
extern u8 lbl_11_rodata_EA4[];
extern u8 lbl_11_rodata_EB0[];
extern u8 lbl_11_rodata_EE4[];
extern u8 lbl_11_rodata_EE8[];
extern u8 lbl_11_rodata_EEC[];
extern u8 lbl_11_rodata_EF0[];
extern u8 lbl_11_rodata_EF4[];
extern u8 lbl_11_rodata_EF8[];
extern u8 lbl_11_rodata_EFC[];
extern void fn_11_3E04C(void);
extern void fn_11_3E3D4(void);
extern void fn_11_3E51C(void);
extern void fn_11_3E554(void);
extern void fn_80011C68(void);
extern void fn_8001FCF0(void);
extern void fn_8001FD28(void);
extern void fn_8009338C(void);
extern void fn_80093448(void);
extern void fn_80093594(void);
extern void fn_8015D214(void);
extern void fn_8015D25C(void);
extern void fn_8015D2A4(void);
extern void fn_8015D840(void);
extern void fn_8015D8DC(void);
extern void fn_8015F068(void);
extern void fn_80162108(void);
extern void fn_801621B0(void);

asm void fn_11_190BC(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x440
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stfd f30, -0x20(r12)
    psq_st f30, -0x18(r12), 0, 0
    stfd f29, -0x30(r12)
    psq_st f29, -0x28(r12), 0, 0
    stw r31, -0x34(r12)
    mr r31, r3
    lis r3, lbl_11_rodata_E90@ha
    lfs f1, 0x124(r31)
    lfs f0, lbl_11_rodata_E90@l(r3)
    fcmpu cr0, f0, f1
    beq L_0001910C
    bl fn_11_3E3D4
    L_0001910C:
    lis r3, lbl_11_rodata_E90@ha
    lfs f1, 0x1a8(r31)
    lfs f0, lbl_11_rodata_E90@l(r3)
    fcmpo cr0, f1, f0
    bge L_00019300
    addi r3, r31, 0x40
    bl fn_8015D214
    lis r3, lbl_11_rodata_E98@ha
    lfs f1, 0x1a8(r31)
    lfs f0, lbl_11_rodata_E98@l(r3)
    fcmpo cr0, f1, f0
    ble L_000191EC
    lis r3, lbl_11_rodata_E90@ha
    lfs f0, lbl_11_rodata_E90@l(r3)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_000191EC
    lis r3, lbl_11_rodata_EEC@ha
    lfs f0, lbl_11_rodata_EEC@l(r3)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x3e0(r1)
    lwz r3, 0x3e4(r1)
    bl fn_8015F068
    lis r3, lbl_11_rodata_E90@ha
    lis r4, lbl_11_rodata_E98@ha
    addi r5, r3, lbl_11_rodata_E90@l
    lfs f0, 0x0(r5)
    lis r3, lbl_11_rodata_EE8@ha
    lfs f3, lbl_11_rodata_EE8@l(r3)
    fsubs f29, f0, f1
    lfs f1, lbl_11_rodata_E98@l(r4)
    lfs f0, 0x1a8(r31)
    fmr f2, f1
    fmuls f3, f3, f0
    bl fn_8015D840
    lis r3, lbl_11_rodata_EF4@ha
    lfs f0, 0x1a8(r31)
    lfs f1, lbl_11_rodata_EF4@l(r3)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x3e8(r1)
    lwz r3, 0x3ec(r1)
    bl fn_8015F068
    lis r3, lbl_11_rodata_EF0@ha
    fneg f1, f1
    lfs f0, lbl_11_rodata_EF0@l(r3)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x3f0(r1)
    lwz r3, 0x3f4(r1)
    bl fn_8015D2A4
    fmr f1, f29
    fmr f2, f29
    fmr f3, f29
    bl fn_8015D8DC
    L_000191EC:
    addi r3, r1, 0x10
    bl fn_8015D25C
    addi r3, r1, 0x50
    addi r4, r1, 0x10
    bl fn_80011C68
    lis r3, lbl_11_rodata_E98@ha
    lfs f1, 0x1a8(r31)
    lfs f0, lbl_11_rodata_E98@l(r3)
    fcmpo cr0, f1, f0
    ble L_00019278
    lis r3, lbl_11_rodata_E90@ha
    lfs f0, lbl_11_rodata_E90@l(r3)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00019278
    lfs f31, 0x124(r31)
    mr r3, r31
    bl fn_11_3E554
    mr r3, r31
    bl fn_8001FD28
    lis r3, lbl_11_rodata_E90@ha
    lfs f0, lbl_11_rodata_E90@l(r3)
    fcmpu cr0, f0, f31
    bne L_00019258
    li r3, 0x635
    bl fn_80162108
    b L_00019264
    L_00019258:
    fmr f1, f31
    li r3, 0x635
    bl fn_801621B0
    L_00019264:
    mr r3, r31
    bl fn_8001FCF0
    mr r3, r31
    bl fn_11_3E51C
    b L_00019294
    L_00019278:
    lha r4, 0xf4(r31)
    mr r3, r31
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fn_11_3E04C
    L_00019294:
    lwz r6, 0x1ac(r31)
    addi r3, r1, 0x80
    addi r4, r31, 0x2b4
    addi r5, r31, 0x1dc
    bl fn_80093594
    mr r3, r31
    bl fn_11_3E554
    lis r3, lbl_11_rodata_E90@ha
    lfs f1, 0x124(r31)
    lfs f0, lbl_11_rodata_E90@l(r3)
    fcmpu cr0, f0, f1
    bne L_000192E0
    lha r5, 0x1b4(r31)
    addi r4, r1, 0x50
    lwz r7, 0x1d4(r31)
    addi r6, r1, 0x80
    li r3, 0x633
    bl fn_80093448
    b L_000192F8
    L_000192E0:
    lha r5, 0x1b4(r31)
    addi r4, r1, 0x50
    lwz r7, 0x1d4(r31)
    addi r6, r1, 0x80
    li r3, 0x633
    bl fn_8009338C
    L_000192F8:
    mr r3, r31
    bl fn_11_3E51C
    L_00019300:
    lis r3, lbl_11_rodata_E98@ha
    lfs f2, 0x1a8(r31)
    lfs f0, lbl_11_rodata_E98@l(r3)
    fcmpo cr0, f2, f0
    ble L_000193C4
    lis r3, lbl_11_rodata_EB0@ha
    lfs f0, lbl_11_rodata_EB0@l(r3)
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne L_00019358
    lis r3, lbl_11_rodata_EA4@ha
    lis r4, lbl_11_rodata_EEC@ha
    lfs f0, lbl_11_rodata_EA4@l(r3)
    lfs f1, lbl_11_rodata_EEC@l(r4)
    fmuls f0, f0, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x3f0(r1)
    lwz r3, 0x3f4(r1)
    bl fn_8015F068
    fmr f31, f1
    b L_00019360
    L_00019358:
    lis r3, lbl_11_rodata_E90@ha
    lfs f31, lbl_11_rodata_E90@l(r3)
    L_00019360:
    addi r3, r31, 0x40
    bl fn_8015D214
    fmr f1, f31
    fmr f2, f31
    fmr f3, f31
    bl fn_8015D8DC
    lfs f31, 0x124(r31)
    mr r3, r31
    bl fn_11_3E554
    mr r3, r31
    bl fn_8001FD28
    lis r3, lbl_11_rodata_E90@ha
    lfs f0, lbl_11_rodata_E90@l(r3)
    fcmpu cr0, f0, f31
    bne L_000193A8
    li r3, 0x63a
    bl fn_80162108
    b L_000193B4
    L_000193A8:
    fmr f1, f31
    li r3, 0x63a
    bl fn_801621B0
    L_000193B4:
    mr r3, r31
    bl fn_8001FCF0
    mr r3, r31
    bl fn_11_3E51C
    L_000193C4:
    addi r3, r31, 0x40
    bl fn_8015D214
    lis r5, lbl_11_rodata_E98@ha
    lis r4, lbl_11_rodata_EE4@ha
    lis r3, lbl_11_rodata_EE8@ha
    lfs f1, lbl_11_rodata_E98@l(r5)
    lfs f2, lbl_11_rodata_EE4@l(r4)
    lfs f3, lbl_11_rodata_EE8@l(r3)
    bl fn_8015D840
    lwz r3, 0x1a4(r31)
    bl fn_8015D2A4
    lis r3, lbl_11_rodata_E98@ha
    lfs f0, 0x140(r31)
    lfs f31, lbl_11_rodata_E98@l(r3)
    fcmpu cr0, f31, f0
    bne L_0001962C
    lwz r0, 0x104(r31)
    cmplwi r0, 0x6
    bne L_0001962C
    lis r3, lbl_11_rodata_EB0@ha
    lfs f1, 0x1a8(r31)
    lfs f0, lbl_11_rodata_EB0@l(r3)
    fcmpo cr0, f1, f0
    bge L_00019428
    b L_00019458
    L_00019428:
    lis r3, lbl_11_rodata_EA4@ha
    fsubs f0, f1, f0
    lfs f1, lbl_11_rodata_EA4@l(r3)
    lis r4, lbl_11_rodata_EEC@ha
    lfs f2, lbl_11_rodata_EEC@l(r4)
    fmuls f0, f1, f0
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x3f0(r1)
    lwz r3, 0x3f4(r1)
    bl fn_8015F068
    fmr f31, f1
    L_00019458:
    addi r3, r31, 0x40
    bl fn_8015D214
    lis r3, lbl_11_rodata_EF8@ha
    lis r4, lbl_11_rodata_EE4@ha
    addi r5, r3, lbl_11_rodata_EF8@l
    lfs f2, lbl_11_rodata_EE4@l(r4)
    lfs f0, 0x0(r5)
    lis r3, lbl_11_rodata_EE8@ha
    lfs f3, lbl_11_rodata_EE8@l(r3)
    fmuls f1, f0, f31
    bl fn_8015D840
    lwz r3, 0x1a4(r31)
    bl fn_8015D2A4
    lis r4, lbl_11_rodata_EFC@ha
    lis r3, lbl_11_rodata_E90@ha
    lfs f2, lbl_11_rodata_E90@l(r3)
    lfs f0, lbl_11_rodata_EFC@l(r4)
    fmr f3, f2
    fmadds f29, f0, f31, f2
    fmr f1, f29
    bl fn_8015D8DC
    lfs f30, 0x124(r31)
    mr r3, r31
    bl fn_11_3E554
    mr r3, r31
    bl fn_8001FD28
    lis r3, lbl_11_rodata_E90@ha
    lfs f0, lbl_11_rodata_E90@l(r3)
    fcmpu cr0, f0, f30
    bne L_000194DC
    li r3, 0x636
    bl fn_80162108
    b L_000194E8
    L_000194DC:
    fmr f1, f30
    li r3, 0x636
    bl fn_801621B0
    L_000194E8:
    mr r3, r31
    bl fn_8001FCF0
    mr r3, r31
    bl fn_11_3E51C
    addi r3, r31, 0x40
    bl fn_8015D214
    lis r3, lbl_11_rodata_EF8@ha
    fneg f0, f31
    lfs f1, lbl_11_rodata_EF8@l(r3)
    lis r4, lbl_11_rodata_EE4@ha
    lis r3, lbl_11_rodata_EE8@ha
    lfs f2, lbl_11_rodata_EE4@l(r4)
    fmuls f1, f1, f0
    lfs f3, lbl_11_rodata_EE8@l(r3)
    bl fn_8015D840
    lwz r3, 0x1a4(r31)
    bl fn_8015D2A4
    lis r3, lbl_11_rodata_E90@ha
    fmr f1, f29
    lfs f2, lbl_11_rodata_E90@l(r3)
    fmr f3, f2
    bl fn_8015D8DC
    lfs f30, 0x124(r31)
    mr r3, r31
    bl fn_11_3E554
    mr r3, r31
    bl fn_8001FD28
    lis r3, lbl_11_rodata_E90@ha
    lfs f0, lbl_11_rodata_E90@l(r3)
    fcmpu cr0, f0, f30
    bne L_00019570
    li r3, 0x637
    bl fn_80162108
    b L_0001957C
    L_00019570:
    fmr f1, f30
    li r3, 0x637
    bl fn_801621B0
    L_0001957C:
    mr r3, r31
    bl fn_8001FCF0
    mr r3, r31
    bl fn_11_3E51C
    lis r3, lbl_11_rodata_E90@ha
    lfs f0, lbl_11_rodata_E90@l(r3)
    fcmpo cr0, f31, f0
    bge L_000198A4
    addi r3, r31, 0x40
    bl fn_8015D214
    lis r5, lbl_11_rodata_E98@ha
    lis r4, lbl_11_rodata_EE4@ha
    lis r3, lbl_11_rodata_EE8@ha
    lfs f1, lbl_11_rodata_E98@l(r5)
    lfs f2, lbl_11_rodata_EE4@l(r4)
    lfs f3, lbl_11_rodata_EE8@l(r3)
    bl fn_8015D840
    lwz r3, 0x1a4(r31)
    bl fn_8015D2A4
    lis r3, lbl_11_rodata_E90@ha
    lfs f2, lbl_11_rodata_E90@l(r3)
    fmr f3, f2
    fsubs f1, f2, f31
    bl fn_8015D8DC
    lfs f30, 0x124(r31)
    mr r3, r31
    bl fn_11_3E554
    mr r3, r31
    bl fn_8001FD28
    lis r3, lbl_11_rodata_E90@ha
    lfs f0, lbl_11_rodata_E90@l(r3)
    fcmpu cr0, f0, f30
    bne L_0001960C
    li r3, 0x638
    bl fn_80162108
    b L_00019618
    L_0001960C:
    fmr f1, f30
    li r3, 0x638
    bl fn_801621B0
    L_00019618:
    mr r3, r31
    bl fn_8001FCF0
    mr r3, r31
    bl fn_11_3E51C
    b L_000198A4
    L_0001962C:
    lis r3, lbl_11_rodata_E98@ha
    lfs f1, 0x1a8(r31)
    lfs f31, lbl_11_rodata_E98@l(r3)
    fcmpo cr0, f1, f31
    ble L_00019858
    lis r3, lbl_11_rodata_EB0@ha
    lfs f0, lbl_11_rodata_EB0@l(r3)
    fcmpo cr0, f1, f0
    bge L_00019654
    b L_00019684
    L_00019654:
    lis r3, lbl_11_rodata_EA4@ha
    fsubs f0, f1, f0
    lfs f1, lbl_11_rodata_EA4@l(r3)
    lis r4, lbl_11_rodata_EEC@ha
    lfs f2, lbl_11_rodata_EEC@l(r4)
    fmuls f0, f1, f0
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x3f0(r1)
    lwz r3, 0x3f4(r1)
    bl fn_8015F068
    fmr f31, f1
    L_00019684:
    addi r3, r31, 0x40
    bl fn_8015D214
    lis r3, lbl_11_rodata_EF8@ha
    lis r4, lbl_11_rodata_EE4@ha
    addi r5, r3, lbl_11_rodata_EF8@l
    lfs f2, lbl_11_rodata_EE4@l(r4)
    lfs f0, 0x0(r5)
    lis r3, lbl_11_rodata_EE8@ha
    lfs f3, lbl_11_rodata_EE8@l(r3)
    fmuls f1, f0, f31
    bl fn_8015D840
    lwz r3, 0x1a4(r31)
    bl fn_8015D2A4
    lis r4, lbl_11_rodata_EFC@ha
    lis r3, lbl_11_rodata_E90@ha
    lfs f2, lbl_11_rodata_E90@l(r3)
    lfs f0, lbl_11_rodata_EFC@l(r4)
    fmr f3, f2
    fmadds f29, f0, f31, f2
    fmr f1, f29
    bl fn_8015D8DC
    lfs f30, 0x124(r31)
    mr r3, r31
    bl fn_11_3E554
    mr r3, r31
    bl fn_8001FD28
    lis r3, lbl_11_rodata_E90@ha
    lfs f0, lbl_11_rodata_E90@l(r3)
    fcmpu cr0, f0, f30
    bne L_00019708
    li r3, 0x636
    bl fn_80162108
    b L_00019714
    L_00019708:
    fmr f1, f30
    li r3, 0x636
    bl fn_801621B0
    L_00019714:
    mr r3, r31
    bl fn_8001FCF0
    mr r3, r31
    bl fn_11_3E51C
    addi r3, r31, 0x40
    bl fn_8015D214
    lis r3, lbl_11_rodata_EF8@ha
    fneg f0, f31
    lfs f1, lbl_11_rodata_EF8@l(r3)
    lis r4, lbl_11_rodata_EE4@ha
    lis r3, lbl_11_rodata_EE8@ha
    lfs f2, lbl_11_rodata_EE4@l(r4)
    fmuls f1, f1, f0
    lfs f3, lbl_11_rodata_EE8@l(r3)
    bl fn_8015D840
    lwz r3, 0x1a4(r31)
    bl fn_8015D2A4
    lis r3, lbl_11_rodata_E90@ha
    fmr f1, f29
    lfs f2, lbl_11_rodata_E90@l(r3)
    fmr f3, f2
    bl fn_8015D8DC
    lfs f30, 0x124(r31)
    mr r3, r31
    bl fn_11_3E554
    mr r3, r31
    bl fn_8001FD28
    lis r3, lbl_11_rodata_E90@ha
    lfs f0, lbl_11_rodata_E90@l(r3)
    fcmpu cr0, f0, f30
    bne L_0001979C
    li r3, 0x637
    bl fn_80162108
    b L_000197A8
    L_0001979C:
    fmr f1, f30
    li r3, 0x637
    bl fn_801621B0
    L_000197A8:
    mr r3, r31
    bl fn_8001FCF0
    mr r3, r31
    bl fn_11_3E51C
    lis r3, lbl_11_rodata_E90@ha
    lfs f0, lbl_11_rodata_E90@l(r3)
    fcmpo cr0, f31, f0
    bge L_000198A4
    addi r3, r31, 0x40
    bl fn_8015D214
    lis r5, lbl_11_rodata_E98@ha
    lis r4, lbl_11_rodata_EE4@ha
    lis r3, lbl_11_rodata_EE8@ha
    lfs f1, lbl_11_rodata_E98@l(r5)
    lfs f2, lbl_11_rodata_EE4@l(r4)
    lfs f3, lbl_11_rodata_EE8@l(r3)
    bl fn_8015D840
    lwz r3, 0x1a4(r31)
    bl fn_8015D2A4
    lis r3, lbl_11_rodata_E90@ha
    lfs f2, lbl_11_rodata_E90@l(r3)
    fmr f3, f2
    fsubs f1, f2, f31
    bl fn_8015D8DC
    lfs f30, 0x124(r31)
    mr r3, r31
    bl fn_11_3E554
    mr r3, r31
    bl fn_8001FD28
    lis r3, lbl_11_rodata_E90@ha
    lfs f0, lbl_11_rodata_E90@l(r3)
    fcmpu cr0, f0, f30
    bne L_00019838
    li r3, 0x638
    bl fn_80162108
    b L_00019844
    L_00019838:
    fmr f1, f30
    li r3, 0x638
    bl fn_801621B0
    L_00019844:
    mr r3, r31
    bl fn_8001FCF0
    mr r3, r31
    bl fn_11_3E51C
    b L_000198A4
    L_00019858:
    lfs f31, 0x124(r31)
    mr r3, r31
    bl fn_11_3E554
    mr r3, r31
    bl fn_8001FD28
    lis r3, lbl_11_rodata_E90@ha
    lfs f0, lbl_11_rodata_E90@l(r3)
    fcmpu cr0, f0, f31
    bne L_00019888
    li r3, 0x634
    bl fn_80162108
    b L_00019894
    L_00019888:
    fmr f1, f31
    li r3, 0x634
    bl fn_801621B0
    L_00019894:
    mr r3, r31
    bl fn_8001FCF0
    mr r3, r31
    bl fn_11_3E51C
    L_000198A4:
    lwz r3, 0x1a0(r31)
    lfs f0, 0x80(r31)
    stfs f0, 0x80(r3)
    lfs f0, 0x84(r31)
    stfs f0, 0x84(r3)
    lfs f0, 0x88(r31)
    stfs f0, 0x88(r3)
    lwz r3, 0x1a0(r31)
    lwz r0, 0x90(r31)
    stw r0, 0x90(r3)
    lwz r0, 0x94(r31)
    stw r0, 0x94(r3)
    lwz r0, 0x98(r31)
    stw r0, 0x98(r3)
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lfd f31, -0x10(r10)
    psq_l f30, -0x18(r10), 0, 0
    lfd f30, -0x20(r10)
    psq_l f29, -0x28(r10), 0, 0
    lfd f29, -0x30(r10)
    lwz r0, 0x4(r10)
    lwz r31, -0x34(r10)
    mtlr r0
    mr r1, r10
    blr
}
