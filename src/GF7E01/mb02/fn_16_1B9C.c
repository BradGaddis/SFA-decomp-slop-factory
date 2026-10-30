#include "types.h"

extern void fn_8001DB04();
extern void fn_80026DFC();
extern void fn_800CF3D0();
extern void fn_8015D214();
extern void fn_8015D484();
extern void fn_8015EA1C();
extern void fn_8015EAE8();
extern void fn_8015EFD0();
extern void fn_8015F068();
extern u8 lbl_16_bss_2B8[];
extern u8 lbl_16_bss_2BC[];
extern u8 lbl_16_data_0[];
extern u8 lbl_16_rodata_210[];
extern u8 lbl_16_rodata_21C[];
extern u8 lbl_16_rodata_23C[];
extern u8 lbl_16_rodata_244[];
extern u8 lbl_16_rodata_250[];
extern u8 lbl_16_rodata_2A0[];
extern u8 lbl_16_rodata_2A4[];
extern u8 lbl_80385B08[];

asm void fn_16_1B9C(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x60
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stw r31, -0x4(r12)
    stw r30, -0x8(r12)
    stw r29, -0xc(r12)
    stw r28, -0x10(r12)
    mr r28, r3
    lis r3, lbl_16_data_0@ha
    lwz r4, 0x38(r28)
    addi r31, r3, lbl_16_data_0@l
    cmplwi r4, 0x0
    beq L_00001BF0
    lwz r3, 0x0(r4)
    lwz r0, 0x3c(r28)
    cmplw r3, r0
    bne L_00001BF0
    b L_00001BF4
    L_00001BF0:
    li r4, 0x0
    L_00001BF4:
    cmplwi r4, 0x0
    mr r30, r4
    beq L_00001E4C
    lwz r0, 0x34(r4)
    cmpwi r0, 0x2
    bne L_00001E4C
    lbz r0, 0x33c(r4)
    extsb. r0, r0
    bne L_00001E4C
    lfs f1, 0x39c(r4)
    lfs f0, 0x234(r31)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    beq L_00001E4C
    lbz r0, 0x33e(r4)
    extsb. r0, r0
    beq L_00001E4C
    lha r0, 0xde(r4)
    cmpwi r0, 0x0
    ble L_00001E4C
    lis r4, lbl_80385B08@ha
    lis r3, lbl_16_rodata_23C@ha
    lfs f2, 0x40(r28)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_16_rodata_23C@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x40(r28)
    lfs f1, 0x40(r28)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00001E4C
    li r3, 0x0
    bl fn_8001DB04
    mr. r29, r3
    beq L_00001DC8
    lis r3, lbl_16_bss_2BC@ha
    addi r5, r3, lbl_16_bss_2BC@l
    lbz r0, 0x0(r5)
    extsb. r0, r0
    bne L_00001CA8
    li r0, 0x1
    lis r3, lbl_16_bss_2B8@ha
    li r4, 0x0
    stb r0, 0x0(r5)
    stw r4, lbl_16_bss_2B8@l(r3)
    L_00001CA8:
    lis r4, lbl_16_rodata_21C@ha
    lis r7, lbl_16_rodata_23C@ha
    addi r6, r4, lbl_16_rodata_21C@l
    lis r5, lbl_16_rodata_2A0@ha
    lfs f1, lbl_16_rodata_23C@l(r7)
    lis r3, lbl_16_bss_2B8@ha
    lfs f0, lbl_16_rodata_2A0@l(r5)
    addi r3, r3, lbl_16_bss_2B8@l
    lwz r5, 0x0(r6)
    lwz r4, 0x4(r6)
    lwz r0, 0x8(r6)
    stfs f1, 0x30(r1)
    lwz r3, 0x0(r3)
    stfs f0, 0x34(r1)
    stfs f1, 0x38(r1)
    stw r5, 0x10(r1)
    stw r4, 0x14(r1)
    stw r0, 0x18(r1)
    bl fn_8015EFD0
    lis r4, lbl_16_rodata_210@ha
    lfsu f2, lbl_16_rodata_210@l(r4)
    lis r3, lbl_16_bss_2B8@ha
    fmuls f1, f2, f1
    lfs f0, 0x4(r4)
    addi r3, r3, lbl_16_bss_2B8@l
    lwz r3, 0x0(r3)
    stfs f0, 0x14(r1)
    stfs f1, 0x10(r1)
    bl fn_8015F068
    lis r4, lbl_16_rodata_210@ha
    fneg f2, f1
    lfs f0, lbl_16_rodata_210@l(r4)
    lis r3, lbl_16_rodata_244@ha
    lfs f1, lbl_16_rodata_244@l(r3)
    mr r3, r30
    fmuls f0, f0, f2
    addi r5, r30, 0x40
    addi r6, r1, 0x10
    li r4, 0x65
    li r7, 0x1
    stfs f0, 0x18(r1)
    bl fn_800CF3D0
    addi r3, r30, 0x40
    bl fn_8015D214
    lis r3, lbl_16_bss_2B8@ha
    addi r3, r3, lbl_16_bss_2B8@l
    lwz r3, 0x0(r3)
    bl fn_8015D484
    lis r3, lbl_16_bss_2B8@ha
    lis r4, lbl_16_rodata_210@ha
    addi r6, r3, lbl_16_bss_2B8@l
    lwz r5, 0x0(r6)
    addi r3, r1, 0x20
    addi r4, r4, lbl_16_rodata_210@l
    addis r5, r5, 0x1
    subi r0, r5, 0x6000
    clrlwi r0, r0, 16
    stw r0, 0x0(r6)
    bl fn_8015EA1C
    addi r3, r1, 0x30
    mr r4, r3
    bl fn_8015EAE8
    mr r3, r28
    mr r7, r29
    addi r4, r1, 0x20
    addi r5, r1, 0x30
    li r6, 0x65
    bl fn_80026DFC
    lwz r3, 0x48(r28)
    subi r0, r3, 0x1
    stw r0, 0x48(r28)
    b L_00001DD0
    L_00001DC8:
    li r0, 0x0
    stw r0, 0x48(r28)
    L_00001DD0:
    lwz r0, 0x48(r28)
    cmpwi r0, 0x0
    ble L_00001DE8
    lfs f0, 0x230(r31)
    stfs f0, 0x40(r28)
    b L_00001E4C
    L_00001DE8:
    lis r3, lbl_16_rodata_2A4@ha
    lis r4, lbl_16_rodata_244@ha
    lfs f0, lbl_16_rodata_2A4@l(r3)
    lis r0, 0x4330
    lfs f1, 0x39c(r30)
    lis r3, lbl_16_rodata_250@ha
    lfs f3, lbl_16_rodata_244@l(r4)
    fdivs f0, f1, f0
    stw r0, 0x40(r1)
    lfd f2, lbl_16_rodata_250@l(r3)
    fadds f0, f3, f0
    stfs f0, 0x40(r28)
    lfs f1, 0x39c(r30)
    lfs f0, 0x22c(r31)
    lha r0, 0x228(r31)
    fdivs f0, f1, f0
    xoris r0, r0, 0x8000
    stw r0, 0x44(r1)
    lfd f1, 0x40(r1)
    fsubs f1, f1, f2
    fsubs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x48(r1)
    lwz r0, 0x4c(r1)
    stw r0, 0x48(r28)
    L_00001E4C:
    lwz r10, 0x0(r1)
    lwz r0, 0x4(r10)
    lwz r31, -0x4(r10)
    lwz r30, -0x8(r10)
    lwz r29, -0xc(r10)
    lwz r28, -0x10(r10)
    mtlr r0
    mr r1, r10
    blr
}
