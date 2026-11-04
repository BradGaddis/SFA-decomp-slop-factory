#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 fn_11_1312C[];
extern u8 fn_11_3BF48[];
extern u8 lbl_11_rodata_BB0[];
extern u8 lbl_11_rodata_BB4[];
extern u8 lbl_11_rodata_BB8[];
extern u8 lbl_11_rodata_BC4[];
extern u8 lbl_11_rodata_BC8[];
extern u8 lbl_11_rodata_BCC[];
extern u8 lbl_11_rodata_BD0[];
extern u8 lbl_11_rodata_BD4[];
extern u8 lbl_11_rodata_BD8[];
extern u8 lbl_11_rodata_BDC[];
extern u8 lbl_11_rodata_BE0[];
extern u8 lbl_11_rodata_BE4[];
extern u8 lbl_11_rodata_BE8[];
extern u8 lbl_11_rodata_BEC[];
extern u8 lbl_11_rodata_BF0[];
extern u8 lbl_11_rodata_BF4[];
extern u8 lbl_11_rodata_BF8[];
extern u8 lbl_11_rodata_BFC[];
extern u8 lbl_11_rodata_C00[];
extern u8 lbl_11_rodata_C08[];
extern u8 lbl_802A2B50[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385AFC[];
extern u8 lbl_80385B08[];
extern u8 lbl_80386450[];
extern void fn_11_33FCC(void);
extern void fn_11_340BC(void);
extern void fn_11_35DFC(void);
extern void fn_11_38D38(void);
extern void fn_11_3A150(void);
extern void fn_11_3A2A8(void);
extern void fn_11_3C238(void);
extern void fn_11_3C948(void);
extern void fn_11_3D8E0(void);
extern void fn_11_416B8(void);
extern void fn_8001F194(void);
extern void fn_8002010C(void);
extern void fn_8003D1D4(void);
extern void fn_80061EE4(void);
extern void fn_800CF3D0(void);
extern void fn_800D12C0(void);
extern void fn_800D23DC(void);
extern void fn_800D2EF8(void);
extern void fn_800D335C(void);
extern void fn_801269FC(void);
extern void fn_80126A4C(void);
extern void fn_8015D1C4(void);
extern void fn_8015D25C(void);
extern void fn_8015D2A4(void);
extern void fn_8015D484(void);
extern void fn_8015D660(void);
extern void fn_8015D840(void);
extern void fn_8015E8A8(void);
extern void fn_8015E8DC(void);
extern void fn_8015E904(void);
extern void fn_8015ECE4(void);
extern void memset(void);

asm void fn_11_11AF0(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0xe0
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stw r31, -0x14(r12)
    stw r30, -0x18(r12)
    stw r29, -0x1c(r12)
    mr r30, r3
    lwz r0, 0x34(r3)
    lwz r31, 0x100(r3)
    cmpwi r0, 0x2
    beq L_00011E58
    bge L_00011B44
    cmpwi r0, 0x0
    beq L_00011B54
    bge L_00011D2C
    b L_000122F4
    L_00011B44:
    cmpwi r0, 0x4
    beq L_00012088
    bge L_000122F4
    b L_00011FCC
    L_00011B54:
    mr r3, r31
    addi r4, r30, 0x150
    addi r5, r30, 0x15c
    addi r6, r30, 0x160
    bl fn_11_3C948
    lis r3, lbl_11_rodata_BC4@ha
    lfs f0, 0x15c(r30)
    lfs f1, lbl_11_rodata_BC4@l(r3)
    fcmpu cr0, f1, f0
    bne L_00011B88
    lis r3, lbl_11_rodata_BC8@ha
    lfs f0, lbl_11_rodata_BC8@l(r3)
    stfs f0, 0x15c(r30)
    L_00011B88:
    lis r3, lbl_11_rodata_BC4@ha
    lfs f0, 0x160(r30)
    lfs f1, lbl_11_rodata_BC4@l(r3)
    fcmpu cr0, f1, f0
    bne L_00011BA8
    lis r3, lbl_11_rodata_BC8@ha
    lfs f0, lbl_11_rodata_BC8@l(r3)
    stfs f0, 0x160(r30)
    L_00011BA8:
    lwz r3, 0x100(r30)
    li r4, 0x4
    bl fn_11_38D38
    stfs f1, 0x168(r30)
    lis r3, lbl_11_rodata_BC4@ha
    lfs f1, lbl_11_rodata_BC4@l(r3)
    lfs f0, 0x168(r30)
    fcmpu cr0, f1, f0
    bne L_00011BD8
    lis r3, lbl_11_rodata_BC8@ha
    lfs f0, lbl_11_rodata_BC8@l(r3)
    stfs f0, 0x168(r30)
    L_00011BD8:
    lwz r3, 0x100(r30)
    li r4, 0x3
    bl fn_11_38D38
    stfs f1, 0x164(r30)
    lis r3, lbl_11_rodata_BC4@ha
    lfs f1, lbl_11_rodata_BC4@l(r3)
    lfs f0, 0x164(r30)
    fcmpu cr0, f1, f0
    bne L_00011C08
    lis r3, lbl_11_rodata_BC8@ha
    lfs f0, lbl_11_rodata_BC8@l(r3)
    stfs f0, 0x164(r30)
    L_00011C08:
    lwz r3, 0x100(r30)
    li r4, 0x9
    bl fn_11_38D38
    lis r3, lbl_80385B08@ha
    lis r0, 0x4330
    addi r5, r3, lbl_80385B08@l
    lis r4, lbl_11_rodata_BCC@ha
    lfs f0, 0x0(r5)
    lis r3, lbl_11_rodata_BD0@ha
    addi r5, r3, lbl_11_rodata_BD0@l
    stw r0, 0xb0(r1)
    fmuls f2, f0, f1
    lfs f1, lbl_11_rodata_BCC@l(r4)
    lfs f0, 0x0(r5)
    lis r3, lbl_11_rodata_C08@ha
    lis r4, lbl_11_rodata_BC4@ha
    fmuls f2, f1, f2
    lfd f1, lbl_11_rodata_C08@l(r3)
    fdivs f0, f2, f0
    lfs f2, lbl_11_rodata_BC4@l(r4)
    fctiwz f0, f0
    stfd f0, 0xa8(r1)
    lwz r0, 0xac(r1)
    stw r0, 0x198(r30)
    lwz r0, 0x198(r30)
    xoris r0, r0, 0x8000
    stw r0, 0xb4(r1)
    lfd f0, 0xb0(r1)
    fsubs f0, f0, f1
    fcmpu cr0, f2, f0
    bne L_00011C8C
    li r0, 0x800
    stw r0, 0x198(r30)
    L_00011C8C:
    lwz r3, 0x100(r30)
    li r4, 0x1
    bl fn_11_38D38
    stfs f1, 0x128(r30)
    lis r3, lbl_11_rodata_BC4@ha
    lfs f1, lbl_11_rodata_BC4@l(r3)
    lfs f0, 0x128(r30)
    fcmpu cr0, f1, f0
    bne L_00011CBC
    lis r3, lbl_11_rodata_BB4@ha
    lfs f0, lbl_11_rodata_BB4@l(r3)
    stfs f0, 0x128(r30)
    L_00011CBC:
    lwz r3, 0x100(r30)
    li r4, 0x6
    bl fn_11_38D38
    stfs f1, 0x1a0(r30)
    lis r3, lbl_11_rodata_BC4@ha
    lfs f1, lbl_11_rodata_BC4@l(r3)
    lfs f0, 0x1a0(r30)
    fcmpu cr0, f1, f0
    bne L_00011CEC
    lis r3, lbl_11_rodata_BD4@ha
    lfs f0, lbl_11_rodata_BD4@l(r3)
    stfs f0, 0x1a0(r30)
    L_00011CEC:
    lwz r3, 0x100(r30)
    li r4, 0x7
    bl fn_11_38D38
    stfs f1, 0x19c(r30)
    lis r3, lbl_11_rodata_BC4@ha
    lfs f1, lbl_11_rodata_BC4@l(r3)
    lfs f0, 0x19c(r30)
    fcmpu cr0, f1, f0
    bne L_00011D1C
    lis r3, lbl_11_rodata_BB0@ha
    lfs f0, lbl_11_rodata_BB0@l(r3)
    stfs f0, 0x19c(r30)
    L_00011D1C:
    lwz r3, 0x34(r30)
    addi r0, r3, 0x1
    stw r0, 0x34(r30)
    b L_000122F4
    L_00011D2C:
    lbz r3, 0xe(r31)
    li r5, 0x14
    lha r4, 0xa(r31)
    lwz r6, 0x13c(r30)
    bl fn_11_340BC
    mr. r29, r3
    beq L_00011E00
    lwz r4, 0x10(r29)
    addi r3, r30, 0x110
    bl fn_11_35DFC
    addi r3, r1, 0x60
    addi r4, r30, 0x110
    addi r5, r30, 0x80
    bl fn_8015E8A8
    addi r3, r1, 0x60
    mr r4, r3
    bl fn_8015E904
    addi r3, r30, 0x90
    addi r4, r1, 0x60
    bl fn_11_3A150
    lfs f0, 0x4(r29)
    lis r3, lbl_80385B08@ha
    addi r5, r3, lbl_80385B08@l
    addi r3, r30, 0x170
    stfs f0, 0x18c(r30)
    addi r4, r1, 0x60
    lfs f1, 0x18c(r30)
    lfs f0, 0x0(r5)
    fmuls f1, f1, f0
    bl fn_8015E8DC
    lwz r0, 0x1c(r29)
    lis r3, lbl_802A2B50@ha
    addi r6, r3, lbl_802A2B50@l
    addi r3, r1, 0x60
    stw r0, 0x140(r30)
    addi r4, r30, 0x110
    addi r5, r30, 0x80
    lfs f0, 0x0(r6)
    stfs f0, 0x180(r30)
    lfs f0, 0x4(r6)
    stfs f0, 0x184(r30)
    lfs f0, 0x8(r6)
    stfs f0, 0x188(r30)
    bl fn_8015E8A8
    addi r3, r1, 0x60
    bl fn_8015ECE4
    stfs f1, 0x130(r30)
    li r0, 0x1
    stw r0, 0x138(r30)
    lwz r3, 0x34(r30)
    addi r0, r3, 0x1
    stw r0, 0x34(r30)
    b L_000122F4
    L_00011E00:
    addi r4, r30, 0x110
    li r3, 0x0
    bl fn_801269FC
    li r0, -0x1
    addi r3, r1, 0x60
    stw r0, 0x11c(r30)
    addi r4, r30, 0x110
    addi r5, r30, 0x80
    bl fn_8015E8A8
    addi r3, r1, 0x60
    mr r4, r3
    bl fn_8015E904
    addi r3, r30, 0x90
    addi r4, r1, 0x60
    bl fn_11_3A150
    lwz r3, 0x34(r30)
    addi r0, r3, 0x1
    stw r0, 0x34(r30)
    lwz r3, 0x34(r30)
    addi r0, r3, 0x1
    stw r0, 0x34(r30)
    b L_000122F4
    L_00011E58:
    addi r3, r1, 0x60
    addi r4, r30, 0x110
    addi r5, r30, 0x80
    bl fn_8015E8A8
    addi r3, r1, 0x60
    bl fn_8015ECE4
    lfs f0, 0x130(r30)
    fcmpo cr0, f1, f0
    ble L_00011FC4
    lis r3, lbl_802A2B50@ha
    addi r29, r3, lbl_802A2B50@l
    lfs f0, 0x0(r29)
    stfs f0, 0x170(r30)
    lfs f0, 0x4(r29)
    stfs f0, 0x174(r30)
    lfs f0, 0x8(r29)
    stfs f0, 0x178(r30)
    lwz r3, 0x13c(r30)
    addi r0, r3, 0x1
    stw r0, 0x13c(r30)
    lbz r3, 0xe(r31)
    lha r4, 0xa(r31)
    lwz r5, 0x140(r30)
    bl fn_11_33FCC
    mr r31, r3
    lha r0, 0x0(r3)
    cmpwi r0, 0x14
    bne L_00011F70
    lwz r4, 0x10(r31)
    addi r3, r30, 0x110
    bl fn_11_35DFC
    addi r3, r1, 0x60
    addi r4, r30, 0x110
    addi r5, r30, 0x80
    bl fn_8015E8A8
    addi r3, r1, 0x60
    mr r4, r3
    bl fn_8015E904
    addi r3, r30, 0x90
    addi r4, r1, 0x60
    bl fn_11_3A150
    lfs f0, 0x4(r31)
    lis r3, lbl_80385B08@ha
    addi r5, r3, lbl_80385B08@l
    addi r3, r30, 0x170
    stfs f0, 0x18c(r30)
    addi r4, r1, 0x60
    lfs f1, 0x18c(r30)
    lfs f0, 0x0(r5)
    fmuls f1, f1, f0
    bl fn_8015E8DC
    lwz r0, 0x1c(r31)
    addi r3, r1, 0x60
    addi r4, r30, 0x110
    addi r5, r30, 0x80
    stw r0, 0x140(r30)
    bl fn_8015E8A8
    addi r3, r1, 0x60
    bl fn_8015ECE4
    stfs f1, 0x130(r30)
    lis r3, lbl_802A2B50@ha
    li r0, 0x1
    lfs f0, lbl_802A2B50@l(r3)
    stfs f0, 0x180(r30)
    lfs f0, 0x4(r29)
    stfs f0, 0x184(r30)
    lfs f0, 0x8(r29)
    stfs f0, 0x188(r30)
    stw r0, 0x138(r30)
    b L_000122F4
    L_00011F70:
    addi r4, r30, 0x110
    li r3, 0x0
    bl fn_801269FC
    li r0, -0x1
    addi r3, r1, 0x60
    stw r0, 0x11c(r30)
    addi r4, r30, 0x110
    addi r5, r30, 0x80
    bl fn_8015E8A8
    addi r3, r1, 0x60
    mr r4, r3
    bl fn_8015E904
    addi r3, r30, 0x90
    addi r4, r1, 0x60
    bl fn_11_3A150
    lwz r3, 0x34(r30)
    li r0, 0x0
    addi r3, r3, 0x1
    stw r3, 0x34(r30)
    stw r0, 0x138(r30)
    b L_000122F4
    L_00011FC4:
    stfs f1, 0x130(r30)
    b L_000122F4
    L_00011FCC:
    lis r3, lbl_802A2B50@ha
    addi r4, r30, 0x110
    addi r5, r3, lbl_802A2B50@l
    li r3, 0x0
    lfs f0, 0x0(r5)
    stfs f0, 0x170(r30)
    lfs f0, 0x4(r5)
    stfs f0, 0x174(r30)
    lfs f0, 0x8(r5)
    stfs f0, 0x178(r30)
    lfs f0, 0x0(r5)
    stfs f0, 0x180(r30)
    lfs f0, 0x4(r5)
    stfs f0, 0x184(r30)
    lfs f0, 0x8(r5)
    stfs f0, 0x188(r30)
    bl fn_801269FC
    lis r3, lbl_11_rodata_BC4@ha
    lfs f1, 0x164(r30)
    lfs f0, lbl_11_rodata_BC4@l(r3)
    fcmpu cr0, f0, f1
    bne L_0001202C
    lis r3, lbl_11_rodata_BD8@ha
    lfs f1, lbl_11_rodata_BD8@l(r3)
    L_0001202C:
    fmr f2, f1
    addi r3, r30, 0x110
    addi r4, r30, 0x80
    bl fn_80126A4C
    cmpwi r3, 0x0
    bge L_000122F4
    lis r4, lbl_11_rodata_BDC@ha
    addi r3, r30, 0x80
    addi r5, r4, lbl_11_rodata_BDC@l
    addi r4, r30, 0x110
    lfs f1, 0x0(r5)
    addi r5, r1, 0x70
    li r6, 0x0
    li r7, 0x20
    bl fn_80061EE4
    lis r3, lbl_11_rodata_BE0@ha
    lfs f0, lbl_11_rodata_BE0@l(r3)
    fcmpu cr0, f0, f1
    bne L_000122F4
    lwz r3, 0x34(r30)
    addi r0, r3, 0x1
    stw r0, 0x34(r30)
    b L_00012600
    L_00012088:
    lis r3, lbl_11_rodata_BC4@ha
    lfs f1, 0x124(r30)
    lfs f2, lbl_11_rodata_BC4@l(r3)
    fcmpu cr0, f2, f1
    bne L_00012118
    addi r4, r30, 0x110
    li r3, 0x0
    bl fn_801269FC
    lis r4, lbl_11_rodata_BD4@ha
    lis r3, lbl_11_rodata_BC4@ha
    lfs f2, 0x114(r30)
    lfs f1, lbl_11_rodata_BD4@l(r4)
    lfs f0, lbl_11_rodata_BC4@l(r3)
    fadds f1, f2, f1
    stfs f1, 0x114(r30)
    lfs f1, 0x15c(r30)
    fcmpu cr0, f0, f1
    bne L_000120D8
    lis r3, lbl_11_rodata_BC8@ha
    lfs f1, lbl_11_rodata_BC8@l(r3)
    L_000120D8:
    fmr f2, f1
    addi r3, r30, 0x80
    addi r4, r30, 0x150
    bl fn_80126A4C
    cmpwi r3, 0x0
    ble L_00012138
    lis r3, lbl_11_rodata_BE4@ha
    lfs f0, lbl_11_rodata_BE4@l(r3)
    stfs f0, 0x124(r30)
    lfs f0, 0x150(r30)
    stfs f0, 0x110(r30)
    lfs f0, 0x154(r30)
    stfs f0, 0x114(r30)
    lfs f0, 0x158(r30)
    stfs f0, 0x118(r30)
    b L_00012138
    L_00012118:
    lis r3, lbl_80385B08@ha
    lfs f0, lbl_80385B08@l(r3)
    fsubs f0, f1, f0
    stfs f0, 0x124(r30)
    lfs f0, 0x124(r30)
    fcmpo cr0, f0, f2
    bge L_00012138
    stfs f2, 0x124(r30)
    L_00012138:
    addi r3, r1, 0x50
    addi r4, r30, 0x110
    addi r5, r30, 0x80
    bl fn_8015E8A8
    addi r3, r1, 0x50
    bl fn_8015ECE4
    fmr f31, f1
    addi r3, r1, 0x30
    addi r4, r1, 0x50
    bl fn_11_3A150
    lis r4, lbl_80385AFC@ha
    lwz r3, 0x90(r30)
    addi r5, r4, lbl_80385AFC@l
    lwz r4, 0x30(r1)
    lwz r0, 0x0(r5)
    srawi r0, r0, 2
    addze r29, r0
    mr r5, r29
    bl fn_11_416B8
    stw r3, 0x90(r30)
    mr r5, r29
    lwz r3, 0x94(r30)
    lwz r4, 0x34(r1)
    bl fn_11_416B8
    stw r3, 0x94(r30)
    mr r5, r29
    lwz r3, 0x98(r30)
    lwz r4, 0x38(r1)
    bl fn_11_416B8
    stw r3, 0x98(r30)
    addi r3, r30, 0x90
    addi r4, r1, 0x60
    bl fn_11_3A2A8
    addi r3, r1, 0x50
    mr r4, r3
    bl fn_8015E904
    lis r3, lbl_11_rodata_BE8@ha
    lfs f0, lbl_11_rodata_BE8@l(r3)
    fcmpo cr0, f31, f0
    ble L_000121F4
    lfs f0, 0x50(r1)
    stfs f0, 0x170(r30)
    lfs f0, 0x54(r1)
    stfs f0, 0x174(r30)
    lfs f0, 0x58(r1)
    stfs f0, 0x178(r30)
    b L_00012210
    L_000121F4:
    lis r3, lbl_11_rodata_BEC@ha
    fsubs f0, f31, f0
    lfs f1, lbl_11_rodata_BEC@l(r3)
    fmuls f0, f1, f0
    fabs f0, f0
    frsp f0, f0
    stfs f0, 0x18c(r30)
    L_00012210:
    lis r3, lbl_80385B08@ha
    lfs f1, 0x18c(r30)
    addi r4, r3, lbl_80385B08@l
    addi r3, r30, 0x180
    lfs f0, 0x0(r4)
    addi r4, r1, 0x60
    fmuls f1, f1, f0
    bl fn_8015E8DC
    lis r3, lbl_11_rodata_BF0@ha
    lfs f0, lbl_11_rodata_BF0@l(r3)
    fcmpo cr0, f31, f0
    ble L_0001229C
    lis r3, lbl_11_rodata_BF4@ha
    lfs f0, 0x114(r30)
    lfs f1, lbl_11_rodata_BF4@l(r3)
    lfs f2, 0x84(r30)
    fadds f0, f1, f0
    fcmpo cr0, f2, f0
    bge L_0001227C
    lis r4, lbl_11_rodata_BF8@ha
    lis r3, lbl_80385B08@ha
    lfs f0, 0x184(r30)
    lfs f2, lbl_11_rodata_BF8@l(r4)
    lfs f1, lbl_80385B08@l(r3)
    fmadds f0, f2, f1, f0
    stfs f0, 0x184(r30)
    b L_000122F4
    L_0001227C:
    lis r4, lbl_11_rodata_BF8@ha
    lis r3, lbl_80385B08@ha
    lfs f0, 0x184(r30)
    lfs f2, lbl_11_rodata_BF8@l(r4)
    lfs f1, lbl_80385B08@l(r3)
    fnmsubs f0, f2, f1, f0
    stfs f0, 0x184(r30)
    b L_000122F4
    L_0001229C:
    lis r3, lbl_11_rodata_BD4@ha
    lfs f0, 0x114(r30)
    lfs f1, lbl_11_rodata_BD4@l(r3)
    lfs f2, 0x84(r30)
    fadds f0, f1, f0
    fcmpo cr0, f2, f0
    bge L_000122D8
    lis r4, lbl_11_rodata_BDC@ha
    lis r3, lbl_80385B08@ha
    lfs f0, 0x184(r30)
    lfs f2, lbl_11_rodata_BDC@l(r4)
    lfs f1, lbl_80385B08@l(r3)
    fmadds f0, f2, f1, f0
    stfs f0, 0x184(r30)
    b L_000122F4
    L_000122D8:
    lis r4, lbl_11_rodata_BDC@ha
    lis r3, lbl_80385B08@ha
    lfs f0, 0x184(r30)
    lfs f2, lbl_11_rodata_BDC@l(r4)
    lfs f1, lbl_80385B08@l(r3)
    fnmsubs f0, f2, f1, f0
    stfs f0, 0x184(r30)
    L_000122F4:
    lha r0, 0xf4(r30)
    lfs f2, 0x80(r30)
    lfs f1, 0x84(r30)
    cmpwi r0, 0x104
    lfs f0, 0x88(r30)
    stfs f2, 0x40(r1)
    stfs f1, 0x44(r1)
    stfs f0, 0x48(r1)
    bne L_0001232C
    lis r3, lbl_11_rodata_BFC@ha
    lfs f0, lbl_11_rodata_BFC@l(r3)
    fsubs f0, f1, f0
    stfs f0, 0x44(r1)
    b L_0001233C
    L_0001232C:
    lis r3, lbl_11_rodata_C00@ha
    lfs f0, lbl_11_rodata_C00@l(r3)
    fsubs f0, f1, f0
    stfs f0, 0x44(r1)
    L_0001233C:
    bl fn_8015D1C4
    lfs f1, 0x40(r1)
    lfs f2, 0x44(r1)
    lfs f3, 0x48(r1)
    bl fn_8015D840
    lwz r3, 0x94(r30)
    bl fn_8015D484
    lwz r3, 0x90(r30)
    bl fn_8015D2A4
    lwz r3, 0x98(r30)
    bl fn_8015D660
    addi r3, r30, 0x1b0
    bl fn_8015D25C
    lis r3, lbl_11_rodata_BC4@ha
    lfs f3, 0x120(r30)
    lfs f2, lbl_11_rodata_BC4@l(r3)
    fcmpo cr0, f3, f2
    ble L_000125D0
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_C00@ha
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_11_rodata_C00@l(r3)
    fsubs f1, f3, f1
    stfs f1, 0x120(r30)
    lfs f1, 0x120(r30)
    fcmpo cr0, f1, f0
    bge L_0001244C
    lfs f0, 0x12c(r30)
    fcmpu cr0, f2, f0
    bne L_0001244C
    li r3, 0x0
    stw r3, 0x28(r1)
    b L_000123C4
    b L_000123C8
    L_000123C4:
    li r0, -0x1
    L_000123C8:
    lis r3, lbl_11_rodata_BB8@ha
    stw r0, 0x2c(r1)
    lfs f1, lbl_11_rodata_BB8@l(r3)
    mr r5, r30
    addi r3, r1, 0x20
    li r4, 0x0
    li r6, 0x8d
    li r7, 0x0
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lwz r5, 0x20(r1)
    lis r3, lbl_11_rodata_BB4@ha
    lwz r0, 0x24(r1)
    addi r4, r3, lbl_11_rodata_BB4@l
    stw r5, 0x28(r1)
    addi r3, r1, 0x18
    lfs f1, 0x0(r4)
    stw r0, 0x2c(r1)
    stw r5, 0x18(r1)
    stw r0, 0x1c(r1)
    bl fn_800D23DC
    lwz r5, 0x28(r1)
    addi r3, r1, 0x10
    lwz r0, 0x2c(r1)
    addi r4, r30, 0x1b0
    stw r5, 0x10(r1)
    stw r0, 0x14(r1)
    bl fn_800D2EF8
    lis r3, lbl_11_rodata_BB8@ha
    lfs f0, lbl_11_rodata_BB8@l(r3)
    stfs f0, 0x12c(r30)
    L_0001244C:
    lis r3, lbl_11_rodata_BC4@ha
    lfs f1, 0x120(r30)
    lfs f0, lbl_11_rodata_BC4@l(r3)
    fcmpo cr0, f1, f0
    bge L_00012600
    lis r3, lbl_80386450@ha
    lwz r29, 0x100(r30)
    addi r3, r3, lbl_80386450@l
    mr r4, r30
    lwz r3, 0x0(r3)
    cmplwi r3, 0x0
    beq L_0001248C
    lwz r0, 0x10c(r3)
    cmplwi r0, 0x0
    beq L_0001248C
    mr r4, r0
    L_0001248C:
    lis r3, lbl_802B2900@ha
    li r5, -0x1
    addi r3, r3, lbl_802B2900@l
    li r6, 0x170
    bl fn_8003D1D4
    mr. r31, r3
    beq L_000125AC
    stw r29, 0x100(r31)
    li r4, 0x4
    li r5, 0x1
    bl fn_8002010C
    li r0, 0x2
    stb r0, 0xac(r31)
    lwz r3, 0x100(r31)
    bl fn_11_3D8E0
    lis r4, fn_11_1312C@ha
    sth r3, 0xf4(r31)
    addi r0, r4, fn_11_1312C@l
    lis r3, fn_11_3BF48@ha
    stw r0, 0x20(r31)
    addi r0, r3, fn_11_3BF48@l
    lfs f2, 0x40(r1)
    mr r3, r31
    lhz r4, 0x6(r31)
    lfs f1, 0x44(r1)
    rlwinm r4, r4, 0, 16, 30
    lfs f0, 0x48(r1)
    sth r4, 0x6(r31)
    stw r0, 0xc4(r31)
    stfs f2, 0x80(r31)
    stfs f1, 0x84(r31)
    stfs f0, 0x88(r31)
    lwz r4, 0x100(r31)
    bl fn_11_3C238
    li r0, 0x0
    addi r3, r31, 0x104
    sth r0, 0xe4(r31)
    li r4, 0x0
    li r5, 0x2c
    bl memset
    li r0, 0x68
    sth r0, 0x12c(r31)
    lhz r3, 0x12c(r31)
    bl fn_8001F194
    li r4, 0x1
    lis r0, 0x4330
    stb r4, 0x124(r31)
    lis r4, lbl_11_rodata_C08@ha
    addi r5, r4, lbl_11_rodata_C08@l
    lis r4, lbl_11_rodata_BD8@ha
    lha r6, 0xc(r3)
    addi r3, r4, lbl_11_rodata_BD8@l
    stw r0, 0xb0(r1)
    li r4, 0x4
    xoris r0, r6, 0x8000
    lfd f2, 0x0(r5)
    stw r0, 0xb4(r1)
    li r0, 0x670
    lfs f0, 0x0(r3)
    mr r3, r31
    lfd f1, 0xb0(r1)
    addi r5, r31, 0x40
    addi r6, r31, 0x80
    li r7, 0x1
    fsubs f1, f1, f2
    fdivs f0, f1, f0
    stfs f0, 0x114(r31)
    stb r4, 0x12e(r31)
    stw r31, 0x104(r31)
    stw r0, 0x128(r31)
    lhz r4, 0x12c(r31)
    bl fn_800D12C0
    L_000125AC:
    lis r4, lbl_11_rodata_BB8@ha
    mr r3, r30
    lfs f1, lbl_11_rodata_BB8@l(r4)
    addi r5, r30, 0x1b0
    li r4, 0x68
    li r6, 0x0
    li r7, 0x1
    bl fn_800CF3D0
    b L_00012600
    L_000125D0:
    lfs f1, 0x164(r30)
    addi r3, r30, 0x110
    addi r4, r30, 0x80
    fmr f2, f1
    bl fn_80126A4C
    cmpwi r3, 0x0
    bge L_00012600
    lfs f0, 0x128(r30)
    lis r3, lbl_11_rodata_BC4@ha
    stfs f0, 0x120(r30)
    lfs f0, lbl_11_rodata_BC4@l(r3)
    stfs f0, 0x12c(r30)
    L_00012600:
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lwz r0, 0x4(r10)
    lfd f31, -0x10(r10)
    lwz r31, -0x14(r10)
    lwz r30, -0x18(r10)
    lwz r29, -0x1c(r10)
    mtlr r0
    mr r1, r10
    blr
}
