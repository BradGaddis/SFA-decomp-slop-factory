#include "types.h"

extern void fn_8001FCF0();
extern void fn_8001FD28();
extern void fn_8003C180();
extern void fn_8008ABB4();
extern void fn_8015D214();
extern void fn_8015ECE4();
extern void fn_801621B0();
extern void fn_8016255C();
extern void fn_801625C0();
extern void fn_80162610();
extern u8 lbl_18_rodata_74[];
extern u8 lbl_18_rodata_7C[];
extern u8 lbl_18_rodata_E0[];
extern u8 lbl_18_rodata_E8[];
extern u8 lbl_80385B10[];

asm void fn_18_541C(void) {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    stfd f30, 0x20(r1)
    psq_st f30, 0x28(r1), 0, 0
    stw r31, 0x1c(r1)
    lis r4, lbl_18_rodata_74@ha
    lfs f1, 0x114(r3)
    lfs f0, lbl_18_rodata_74@l(r4)
    mr r31, r3
    fcmpo cr0, f1, f0
    ble L_00005580
    lis r3, lbl_80385B10@ha
    lfs f0, 0x70(r31)
    addi r4, r3, lbl_80385B10@l
    addi r3, r1, 0x8
    lwz r4, 0x0(r4)
    lfs f1, 0x100(r4)
    fsubs f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x104(r4)
    lfs f0, 0x74(r31)
    fsubs f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x108(r4)
    lfs f0, 0x78(r31)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    bl fn_8015ECE4
    lis r3, lbl_18_rodata_7C@ha
    lfs f2, 0x114(r31)
    lfs f0, lbl_18_rodata_7C@l(r3)
    fcmpo cr0, f2, f0
    ble L_000054B0
    b L_000054B4
    L_000054B0:
    fmr f0, f2
    L_000054B4:
    lis r3, lbl_18_rodata_E8@ha
    stfs f0, 0x114(r31)
    lfs f2, lbl_18_rodata_E8@l(r3)
    lis r4, lbl_18_rodata_E0@ha
    lis r3, lbl_18_rodata_7C@ha
    lfs f0, 0x114(r31)
    fsubs f5, f1, f2
    lfs f3, lbl_18_rodata_7C@l(r3)
    lfs f4, lbl_18_rodata_E0@l(r4)
    fadds f2, f2, f1
    fsubs f3, f3, f0
    li r3, 0x0
    fsubs f1, f5, f4
    bl fn_8003C180
    lis r4, lbl_18_rodata_E0@ha
    lis r3, lbl_18_rodata_74@ha
    lfs f0, lbl_18_rodata_E0@l(r4)
    lfs f31, lbl_18_rodata_74@l(r3)
    fadds f0, f0, f1
    fcmpo cr0, f31, f1
    ble L_0000550C
    b L_00005510
    L_0000550C:
    fmr f31, f1
    L_00005510:
    lis r3, lbl_80385B10@ha
    addi r3, r3, lbl_80385B10@l
    lwz r3, 0x0(r3)
    lfs f30, 0x80(r3)
    fcmpo cr0, f30, f0
    ble L_0000552C
    b L_00005530
    L_0000552C:
    fmr f30, f0
    L_00005530:
    li r3, 0x1
    bl fn_80162610
    fmr f1, f31
    li r3, 0x0
    fmr f2, f30
    bl fn_8016255C
    lis r3, lbl_18_rodata_7C@ha
    lfs f1, lbl_18_rodata_7C@l(r3)
    fmr f2, f1
    fmr f3, f1
    bl fn_801625C0
    addi r3, r31, 0x40
    bl fn_8015D214
    lwz r3, 0xa8(r31)
    lfs f1, 0x110(r31)
    bl fn_801621B0
    bl fn_8008ABB4
    li r3, 0x0
    bl fn_80162610
    b L_000055A0
    L_00005580:
    bl fn_8001FD28
    addi r3, r31, 0x40
    bl fn_8015D214
    lwz r3, 0xa8(r31)
    lfs f1, 0x110(r31)
    bl fn_801621B0
    mr r3, r31
    bl fn_8001FCF0
    L_000055A0:
    psq_l f31, 0x38(r1), 0, 0
    lfd f31, 0x30(r1)
    psq_l f30, 0x28(r1), 0, 0
    lfd f30, 0x20(r1)
    lwz r0, 0x44(r1)
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}
