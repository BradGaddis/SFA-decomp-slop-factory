#include "types.h"

extern M2C_UNK lbl_802D3FE0;
extern M2C_UNK lbl_80386228;
extern M2C_UNK lbl_803862B4;
extern M2C_UNK lbl_803862C0;
extern M2C_UNK lbl_803897A4;
extern M2C_UNK lbl_803897A8;
extern M2C_UNK lbl_803897AC;
extern M2C_UNK lbl_803897B0;
extern M2C_UNK lbl_803897B4;
extern M2C_UNK lbl_803897B8;
extern M2C_UNK lbl_803897BC;
extern M2C_UNK lbl_803897C0;
extern void fn_800D4BA4(void);
extern void fn_800D8DF0(void);
extern void fn_8015EFD0(void);
extern void fn_8015F068(void);
extern void fn_801F9500(void);

asm void fn_800EA180(void) {
    nofralloc
    stwu r1, -0x100(r1)
    mflr r0
    stw r0, 0x104(r1)
    stfd f31, 0xf0(r1)
    psq_st f31, 0xf8(r1), 0, 0
    stfd f30, 0xe0(r1)
    psq_st f30, 0xe8(r1), 0, 0
    stfd f29, 0xd0(r1)
    psq_st f29, 0xd8(r1), 0, 0
    stfd f28, 0xc0(r1)
    psq_st f28, 0xc8(r1), 0, 0
    stfd f27, 0xb0(r1)
    psq_st f27, 0xb8(r1), 0, 0
    stfd f26, 0xa0(r1)
    psq_st f26, 0xa8(r1), 0, 0
    stfd f25, 0x90(r1)
    psq_st f25, 0x98(r1), 0, 0
    stfd f24, 0x80(r1)
    psq_st f24, 0x88(r1), 0, 0
    stfd f23, 0x70(r1)
    psq_st f23, 0x78(r1), 0, 0
    stfd f22, 0x60(r1)
    psq_st f22, 0x68(r1), 0, 0
    stw r31, 0x5c(r1)
    stw r30, 0x58(r1)
    stw r29, 0x54(r1)
    stw r28, 0x50(r1)
    mr r31, r3
    bl fn_800D4BA4
    lwz r3, 0x0(r31)
    addis r0, r3, 0x1
    cmplwi r0, 0xffff
    beq L_800EA384
    lis r3, lbl_802D3FE0@ha
    lwz r4, lbl_803862B4
    addi r3, r3, lbl_802D3FE0@l
    lwz r5, lbl_803862C0
    lhz r0, 0x380(r3)
    lis r30, 0x4330
    lfs f26, lbl_803897A4
    slwi r0, r0, 2
    lfd f27, lbl_803897C0
    lwzx r3, r4, r0
    lfs f28, lbl_803897A8
    lha r0, 0x4(r3)
    lfs f29, lbl_803897AC
    mulli r0, r0, 0xf0
    lfs f30, lbl_803897B0
    lfs f31, lbl_803897B4
    lfs f23, lbl_803897B8
    add r3, r5, r0
    lfs f24, lbl_803897BC
    lfs f1, 0x24(r3)
    lfs f0, 0x0(r3)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r0, 0x1c(r1)
    stw r0, lbl_80386228
    lwz r28, 0x1d8(r31)
    b L_800EA374
    L_800EA274:
    lwz r0, lbl_80386228
    stw r30, 0x18(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x1c(r1)
    lfd f0, 0x18(r1)
    stw r0, 0x24(r1)
    fsubs f1, f0, f27
    stw r30, 0x20(r1)
    lfd f0, 0x20(r1)
    fdivs f1, f26, f1
    fsubs f0, f0, f27
    fdivs f22, f1, f28
    fdivs f0, f29, f0
    fdivs f25, f0, f28
    bl fn_801F9500
    xoris r3, r3, 0x8000
    lwz r0, lbl_80386228
    stw r3, 0x2c(r1)
    fsubs f2, f22, f25
    xoris r3, r0, 0x8000
    lwz r0, 0x3f8(r31)
    stw r30, 0x28(r1)
    xoris r0, r0, 0x8000
    lfs f0, 0x3fc(r31)
    lfd f1, 0x28(r1)
    stw r3, 0x34(r1)
    fsubs f3, f1, f27
    stw r30, 0x30(r1)
    lfd f1, 0x30(r1)
    fmuls f3, f2, f3
    stw r0, 0x3c(r1)
    fsubs f2, f1, f27
    fdivs f3, f3, f30
    stw r30, 0x38(r1)
    lfd f1, 0x38(r1)
    fdivs f2, f26, f2
    fsubs f1, f1, f27
    fadds f3, f25, f3
    fmadds f0, f2, f1, f0
    fadds f0, f0, f3
    fmuls f0, f31, f0
    fdivs f0, f0, f26
    fctiwz f0, f0
    stfd f0, 0x40(r1)
    lwz r29, 0x44(r1)
    mr r3, r29
    bl fn_8015F068
    fmr f25, f1
    mr r3, r29
    bl fn_8015EFD0
    frsp f1, f1
    stfs f23, 0x10(r1)
    frsp f0, f25
    mr r3, r28
    addi r5, r1, 0x8
    stfs f1, 0x8(r1)
    stfs f0, 0xc(r1)
    lfs f0, 0xe8(r31)
    lwz r4, 0x3f8(r31)
    fmuls f1, f24, f0
    bl fn_800D8DF0
    lwz r3, 0x3f8(r31)
    addi r0, r3, 0x1
    stw r0, 0x3f8(r31)
    L_800EA374:
    lha r3, 0x20(r28)
    lwz r0, 0x3f8(r31)
    cmpw r3, r0
    bgt L_800EA274
    L_800EA384:
    psq_l f31, 0xf8(r1), 0, 0
    lfd f31, 0xf0(r1)
    psq_l f30, 0xe8(r1), 0, 0
    lfd f30, 0xe0(r1)
    psq_l f29, 0xd8(r1), 0, 0
    lfd f29, 0xd0(r1)
    psq_l f28, 0xc8(r1), 0, 0
    lfd f28, 0xc0(r1)
    psq_l f27, 0xb8(r1), 0, 0
    lfd f27, 0xb0(r1)
    psq_l f26, 0xa8(r1), 0, 0
    lfd f26, 0xa0(r1)
    psq_l f25, 0x98(r1), 0, 0
    lfd f25, 0x90(r1)
    psq_l f24, 0x88(r1), 0, 0
    lfd f24, 0x80(r1)
    psq_l f23, 0x78(r1), 0, 0
    lfd f23, 0x70(r1)
    psq_l f22, 0x68(r1), 0, 0
    lfd f22, 0x60(r1)
    lwz r31, 0x5c(r1)
    lwz r30, 0x58(r1)
    lwz r29, 0x54(r1)
    lwz r0, 0x104(r1)
    lwz r28, 0x50(r1)
    mtlr r0
    addi r1, r1, 0x100
    blr
}