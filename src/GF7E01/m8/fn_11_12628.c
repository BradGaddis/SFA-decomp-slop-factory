#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 lbl_11_rodata_BAC[];
extern u8 lbl_11_rodata_BB4[];
extern u8 lbl_11_rodata_BB8[];
extern u8 lbl_11_rodata_BC0[];
extern u8 lbl_11_rodata_BC4[];
extern u8 lbl_11_rodata_BC8[];
extern u8 lbl_11_rodata_BCC[];
extern u8 lbl_11_rodata_BD0[];
extern u8 lbl_11_rodata_BD4[];
extern u8 lbl_11_rodata_BD8[];
extern u8 lbl_11_rodata_BDC[];
extern u8 lbl_11_rodata_BE0[];
extern u8 lbl_11_rodata_BE4[];
extern u8 lbl_11_rodata_BEC[];
extern u8 lbl_11_rodata_BF0[];
extern u8 lbl_11_rodata_BF4[];
extern u8 lbl_11_rodata_BF8[];
extern u8 lbl_11_rodata_C00[];
extern u8 lbl_11_rodata_C08[];
extern u8 lbl_11_rodata_C10[];
extern u8 lbl_11_rodata_C14[];
extern u8 lbl_11_rodata_C18[];
extern u8 lbl_11_rodata_C1C[];
extern u8 lbl_11_rodata_C20[];
extern u8 lbl_802A2B50[];
extern u8 lbl_80385AFC[];
extern u8 lbl_80385B08[];
extern void fn_11_38D38(void);
extern void fn_11_3A150(void);
extern void fn_11_3A2A8(void);
extern void fn_11_3A300(void);
extern void fn_11_3C948(void);
extern void fn_11_416B8(void);
extern void fn_11_42154(void);
extern void fn_80015AB8(void);
extern void fn_80061EE4(void);
extern void fn_80091020(void);
extern void fn_800911D4(void);
extern void fn_800CF3D0(void);
extern void fn_800D1780(void);
extern void fn_800D23DC(void);
extern void fn_801264EC(void);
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
extern void fn_8015EFD0(void);
extern void fn_8015F068(void);

asm void fn_11_12628(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x130
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stw r31, -0x14(r12)
    stw r30, -0x18(r12)
    mr r30, r3
    lwz r0, 0x34(r3)
    cmpwi r0, 0x2
    beq L_0001304C
    bge L_00012674
    cmpwi r0, 0x0
    beq L_00012680
    bge L_00012830
    b L_0001304C
    L_00012674:
    cmpwi r0, 0x4
    bge L_0001304C
    b L_000128F8
    L_00012680:
    lwz r3, 0x100(r30)
    addi r4, r30, 0x150
    addi r5, r30, 0x15c
    addi r6, r30, 0x160
    bl fn_11_3C948
    lis r3, lbl_11_rodata_BC4@ha
    lfs f0, 0x150(r30)
    lfs f1, lbl_11_rodata_BC4@l(r3)
    fcmpu cr0, f1, f0
    bne L_000126D8
    lfs f0, 0x154(r30)
    fcmpu cr0, f1, f0
    bne L_000126D8
    lfs f0, 0x158(r30)
    fcmpu cr0, f1, f0
    bne L_000126D8
    lfs f0, 0x80(r30)
    stfs f0, 0x150(r30)
    lfs f0, 0x84(r30)
    stfs f0, 0x154(r30)
    lfs f0, 0x88(r30)
    stfs f0, 0x158(r30)
    L_000126D8:
    lis r3, lbl_11_rodata_BF0@ha
    lfs f1, 0x84(r30)
    lfs f0, lbl_11_rodata_BF0@l(r3)
    li r4, 0x4
    fadds f0, f1, f0
    stfs f0, 0x84(r30)
    lwz r3, 0x100(r30)
    bl fn_11_38D38
    stfs f1, 0x168(r30)
    li r4, 0x3
    lwz r3, 0x100(r30)
    bl fn_11_38D38
    stfs f1, 0x164(r30)
    li r4, 0x9
    lwz r3, 0x100(r30)
    bl fn_11_38D38
    lis r3, lbl_80385B08@ha
    lis r0, 0x4330
    addi r5, r3, lbl_80385B08@l
    lis r4, lbl_11_rodata_BCC@ha
    lfs f0, 0x0(r5)
    lis r3, lbl_11_rodata_BD0@ha
    addi r5, r3, lbl_11_rodata_BD0@l
    stw r0, 0x100(r1)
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
    stfd f0, 0xf8(r1)
    lwz r0, 0xfc(r1)
    stw r0, 0x198(r30)
    lwz r0, 0x198(r30)
    xoris r0, r0, 0x8000
    stw r0, 0x104(r1)
    lfd f0, 0x100(r1)
    fsubs f0, f0, f1
    fcmpu cr0, f2, f0
    bne L_00012790
    li r0, 0x800
    stw r0, 0x198(r30)
    L_00012790:
    lwz r3, 0x100(r30)
    li r4, 0x1
    bl fn_11_38D38
    stfs f1, 0x128(r30)
    lis r3, lbl_11_rodata_BC4@ha
    lfs f1, lbl_11_rodata_BC4@l(r3)
    lfs f0, 0x128(r30)
    fcmpu cr0, f1, f0
    bne L_000127C0
    lis r3, lbl_11_rodata_BB4@ha
    lfs f0, lbl_11_rodata_BB4@l(r3)
    stfs f0, 0x128(r30)
    L_000127C0:
    lis r4, lbl_11_rodata_BD4@ha
    lis r3, lbl_11_rodata_BB8@ha
    addi r5, r4, lbl_11_rodata_BD4@l
    lfs f0, lbl_11_rodata_BB8@l(r3)
    lfs f1, 0x0(r5)
    addi r4, r30, 0x110
    li r3, 0x0
    stfs f1, 0x1a0(r30)
    stfs f0, 0x19c(r30)
    bl fn_801269FC
    li r0, -0x1
    addi r3, r1, 0xb0
    stw r0, 0x11c(r30)
    addi r4, r30, 0x110
    addi r5, r30, 0x80
    bl fn_8015E8A8
    addi r3, r1, 0xb0
    mr r4, r3
    bl fn_8015E904
    addi r3, r30, 0x90
    addi r4, r1, 0xb0
    bl fn_11_3A150
    li r0, -0x1
    stw r0, 0x1fc(r30)
    lwz r3, 0x34(r30)
    addi r0, r3, 0x1
    stw r0, 0x34(r30)
    b L_0001304C
    L_00012830:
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
    bne L_00012890
    lis r3, lbl_11_rodata_BD8@ha
    lfs f1, lbl_11_rodata_BD8@l(r3)
    L_00012890:
    fmr f2, f1
    addi r3, r30, 0x110
    addi r4, r30, 0x80
    bl fn_80126A4C
    cmpwi r3, 0x0
    bge L_0001304C
    lis r4, lbl_11_rodata_BDC@ha
    addi r3, r30, 0x80
    addi r5, r4, lbl_11_rodata_BDC@l
    addi r4, r30, 0x110
    lfs f1, 0x0(r5)
    addi r5, r1, 0xc0
    li r6, 0x0
    li r7, 0x20
    bl fn_80061EE4
    lis r3, lbl_11_rodata_BE0@ha
    lfs f0, lbl_11_rodata_BE0@l(r3)
    fcmpu cr0, f0, f1
    bne L_0001304C
    lwz r3, 0x34(r30)
    addi r0, r3, 0x1
    stw r0, 0x34(r30)
    lwz r3, 0x34(r30)
    addi r0, r3, 0x1
    stw r0, 0x34(r30)
    b L_0001304C
    L_000128F8:
    lis r3, lbl_11_rodata_BC4@ha
    lfs f1, 0x124(r30)
    lfs f2, lbl_11_rodata_BC4@l(r3)
    fcmpu cr0, f2, f1
    bne L_00012988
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
    bne L_00012948
    lis r3, lbl_11_rodata_BC8@ha
    lfs f1, lbl_11_rodata_BC8@l(r3)
    L_00012948:
    fmr f2, f1
    addi r3, r30, 0x80
    addi r4, r30, 0x150
    bl fn_80126A4C
    cmpwi r3, 0x0
    ble L_000129A8
    lis r3, lbl_11_rodata_BE4@ha
    lfs f0, lbl_11_rodata_BE4@l(r3)
    stfs f0, 0x124(r30)
    lfs f0, 0x150(r30)
    stfs f0, 0x110(r30)
    lfs f0, 0x154(r30)
    stfs f0, 0x114(r30)
    lfs f0, 0x158(r30)
    stfs f0, 0x118(r30)
    b L_000129A8
    L_00012988:
    lis r3, lbl_80385B08@ha
    lfs f0, lbl_80385B08@l(r3)
    fsubs f0, f1, f0
    stfs f0, 0x124(r30)
    lfs f0, 0x124(r30)
    fcmpo cr0, f0, f2
    bge L_000129A8
    stfs f2, 0x124(r30)
    L_000129A8:
    addi r3, r1, 0xb0
    addi r4, r30, 0x110
    addi r5, r30, 0x80
    bl fn_8015E8A8
    lfs f0, 0xb4(r1)
    lis r3, lbl_11_rodata_BC4@ha
    addi r4, r3, lbl_11_rodata_BC4@l
    lfs f2, 0xb0(r1)
    lfs f1, 0xb8(r1)
    addi r3, r1, 0xa0
    stfs f0, 0xa4(r1)
    lfs f0, 0x0(r4)
    stfs f2, 0xa0(r1)
    stfs f1, 0xa8(r1)
    stfs f0, 0xa4(r1)
    bl fn_8015ECE4
    fmr f31, f1
    addi r3, r1, 0x90
    addi r4, r1, 0xb0
    bl fn_11_3A150
    lis r4, lbl_80385AFC@ha
    lwz r3, 0x90(r30)
    addi r5, r4, lbl_80385AFC@l
    lwz r4, 0x90(r1)
    lwz r0, 0x0(r5)
    srawi r0, r0, 2
    addze r31, r0
    mr r5, r31
    bl fn_11_416B8
    stw r3, 0x90(r30)
    mr r5, r31
    lwz r3, 0x94(r30)
    lwz r4, 0x94(r1)
    bl fn_11_416B8
    stw r3, 0x94(r30)
    mr r5, r31
    lwz r3, 0x98(r30)
    lwz r4, 0x98(r1)
    bl fn_11_416B8
    stw r3, 0x98(r30)
    addi r3, r30, 0x90
    addi r4, r1, 0xb0
    bl fn_11_3A2A8
    lis r3, lbl_11_rodata_C14@ha
    lis r5, lbl_11_rodata_C10@ha
    addi r4, r3, lbl_11_rodata_C14@l
    lfs f1, lbl_11_rodata_C10@l(r5)
    lfs f0, 0x0(r4)
    lis r3, lbl_80385B08@ha
    addi r5, r3, lbl_80385B08@l
    addi r4, r1, 0xb0
    fsubs f0, f31, f0
    addi r3, r30, 0x180
    fmuls f0, f1, f0
    stfs f0, 0x18c(r30)
    lfs f1, 0x18c(r30)
    lfs f0, 0x0(r5)
    fmuls f1, f1, f0
    bl fn_8015E8DC
    lis r3, lbl_11_rodata_C14@ha
    li r0, 0x0
    lfs f0, lbl_11_rodata_C14@l(r3)
    fcmpo cr0, f31, f0
    ble L_00012AC8
    lis r3, lbl_11_rodata_BF4@ha
    lfs f0, 0x114(r30)
    lfs f1, lbl_11_rodata_BF4@l(r3)
    lfs f2, 0x84(r30)
    fadds f0, f1, f0
    fcmpo cr0, f2, f0
    bge L_00012AC8
    li r0, 0x1
    L_00012AC8:
    cmpwi r0, 0x1
    bne L_00012BB0
    lis r3, lbl_11_rodata_BC4@ha
    lfs f0, 0x1f8(r30)
    lfs f2, lbl_11_rodata_BC4@l(r3)
    fcmpu cr0, f2, f0
    bne L_00012B04
    lis r3, lbl_11_rodata_BB8@ha
    mr r6, r30
    lfs f1, lbl_11_rodata_BB8@l(r3)
    addi r4, r30, 0x80
    li r3, 0x1a
    li r5, 0x0
    bl fn_800911D4
    stw r3, 0x1fc(r30)
    L_00012B04:
    lis r3, lbl_11_rodata_BF8@ha
    lis r4, lbl_80385B08@ha
    addi r5, r3, lbl_11_rodata_BF8@l
    lfsu f2, lbl_80385B08@l(r4)
    lfs f3, 0x0(r5)
    lis r3, lbl_11_rodata_BB8@ha
    lfs f1, 0x184(r30)
    lfs f0, lbl_11_rodata_BB8@l(r3)
    fmadds f1, f3, f2, f1
    stfs f1, 0x184(r30)
    lfs f2, 0x1f8(r30)
    lfs f1, 0x0(r4)
    fadds f1, f2, f1
    stfs f1, 0x1f8(r30)
    lfs f1, 0x1f8(r30)
    fcmpo cr0, f1, f0
    ble L_00012B4C
    stfs f0, 0x1f8(r30)
    L_00012B4C:
    lwz r4, 0x1f0(r30)
    addi r3, r1, 0x28
    lwz r0, 0x1f4(r30)
    stw r4, 0x28(r1)
    stw r0, 0x2c(r1)
    lfs f1, 0x1f8(r30)
    bl fn_800D23DC
    lwz r4, 0x1f0(r30)
    lis r3, lbl_11_rodata_BC0@ha
    lwz r0, 0x1f4(r30)
    li r5, 0xff
    lfs f1, lbl_11_rodata_BC0@l(r3)
    addi r3, r1, 0x20
    stw r4, 0x20(r1)
    li r4, 0xff
    li r6, 0xff
    li r8, -0x1
    stw r0, 0x24(r1)
    lfs f0, 0x1f8(r30)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x100(r1)
    lwz r7, 0x104(r1)
    bl fn_800D1780
    b L_00012C78
    L_00012BB0:
    lis r3, lbl_11_rodata_BF8@ha
    lis r4, lbl_80385B08@ha
    addi r5, r3, lbl_11_rodata_BF8@l
    lfsu f2, lbl_80385B08@l(r4)
    lfs f3, 0x0(r5)
    lis r3, lbl_11_rodata_BC4@ha
    lfs f1, 0x184(r30)
    lfs f0, lbl_11_rodata_BC4@l(r3)
    fnmsubs f1, f3, f2, f1
    stfs f1, 0x184(r30)
    lfs f2, 0x1f8(r30)
    lfs f1, 0x0(r4)
    fsubs f1, f2, f1
    stfs f1, 0x1f8(r30)
    lfs f1, 0x1f8(r30)
    fcmpo cr0, f1, f0
    bge L_00012BF8
    stfs f0, 0x1f8(r30)
    L_00012BF8:
    lwz r4, 0x1f0(r30)
    addi r3, r1, 0x18
    lwz r0, 0x1f4(r30)
    stw r4, 0x18(r1)
    stw r0, 0x1c(r1)
    lfs f1, 0x1f8(r30)
    bl fn_800D23DC
    lwz r4, 0x1f0(r30)
    lis r3, lbl_11_rodata_BC0@ha
    lwz r0, 0x1f4(r30)
    li r5, 0xff
    lfs f1, lbl_11_rodata_BC0@l(r3)
    addi r3, r1, 0x10
    stw r4, 0x10(r1)
    li r4, 0xff
    li r6, 0xff
    li r8, -0x1
    stw r0, 0x14(r1)
    lfs f0, 0x1f8(r30)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x100(r1)
    lwz r7, 0x104(r1)
    bl fn_800D1780
    lis r3, lbl_11_rodata_BC4@ha
    lfs f0, 0x1f8(r30)
    lfs f1, lbl_11_rodata_BC4@l(r3)
    fcmpu cr0, f1, f0
    bne L_00012C78
    lwz r3, 0x1fc(r30)
    bl fn_80091020
    stw r3, 0x1fc(r30)
    L_00012C78:
    lis r3, lbl_11_rodata_BC4@ha
    lfs f1, 0x164(r30)
    lfs f0, lbl_11_rodata_BC4@l(r3)
    fcmpu cr0, f0, f1
    bne L_00012C94
    lis r3, lbl_11_rodata_BC8@ha
    lfs f1, lbl_11_rodata_BC8@l(r3)
    L_00012C94:
    fmr f2, f1
    addi r3, r30, 0x110
    addi r4, r30, 0x80
    bl fn_80126A4C
    cmpwi r3, 0x0
    bge L_0001304C
    lis r3, lbl_11_rodata_BC4@ha
    lfs f2, 0x120(r30)
    lfs f1, lbl_11_rodata_BC4@l(r3)
    fcmpu cr0, f1, f2
    bne L_0001302C
    addi r3, r30, 0x80
    bl fn_801264EC
    cmpwi r3, 0x0
    bge L_00012E78
    lfs f0, 0x80(r30)
    lis r5, lbl_11_rodata_C18@ha
    lis r3, lbl_11_rodata_C1C@ha
    lfs f1, lbl_11_rodata_C18@l(r5)
    stfs f0, 0x6c(r1)
    addi r6, r3, lbl_11_rodata_C1C@l
    lfs f0, 0x0(r6)
    addi r4, r30, 0x80
    lfs f2, 0x84(r30)
    addi r3, r1, 0x6c
    addi r5, r30, 0x90
    stfs f2, 0x70(r1)
    fsubs f1, f2, f1
    lfs f2, 0x88(r30)
    fadds f0, f2, f0
    stfs f2, 0x74(r1)
    stfs f1, 0x70(r1)
    stfs f0, 0x74(r1)
    bl fn_11_3A300
    addi r4, r1, 0x78
    li r3, 0x0
    bl fn_801269FC
    addi r3, r1, 0x84
    addi r4, r1, 0x78
    addi r5, r1, 0x6c
    bl fn_8015E8A8
    addi r3, r1, 0x84
    bl fn_8015ECE4
    fmr f31, f1
    li r3, 0x0
    bl fn_80015AB8
    lwz r0, 0x94(r30)
    clrlwi r4, r3, 22
    li r3, 0x0
    add r31, r4, r0
    subi r31, r31, 0x200
    bl fn_80015AB8
    lis r4, 0x6666
    lis r0, 0x4330
    addi r5, r4, 0x6667
    stw r0, 0x100(r1)
    mulhw r7, r5, r3
    lis r4, lbl_11_rodata_C08@ha
    lis r5, lbl_11_rodata_BEC@ha
    lfs f0, 0x88(r1)
    addi r6, r4, lbl_11_rodata_C08@l
    lfs f2, lbl_11_rodata_BEC@l(r5)
    srawi r0, r7, 2
    lfd f4, 0x0(r6)
    srwi r6, r0, 31
    lis r4, lbl_11_rodata_BDC@ha
    add r0, r0, r6
    lfs f1, lbl_11_rodata_BDC@l(r4)
    mulli r0, r0, 0xa
    subf r0, r0, r3
    mr r3, r31
    xoris r0, r0, 0x8000
    stw r0, 0x104(r1)
    lfd f3, 0x100(r1)
    fsubs f3, f3, f4
    fmsubs f1, f2, f3, f1
    fadds f0, f0, f1
    stfs f0, 0x88(r1)
    bl fn_8015F068
    stfs f1, 0x60(r1)
    mr r3, r31
    bl fn_8015EFD0
    lis r3, lbl_11_rodata_BC4@ha
    stfs f1, 0x68(r1)
    lfs f0, lbl_11_rodata_BC4@l(r3)
    fcmpu cr0, f0, f31
    beq L_00012E00
    lfs f0, 0x88(r1)
    fdivs f0, f0, f31
    stfs f0, 0x64(r1)
    b L_00012E04
    L_00012E00:
    stfs f0, 0x64(r1)
    L_00012E04:
    mr r3, r30
    addi r4, r1, 0x6c
    addi r5, r1, 0x60
    li r6, 0x78
    bl fn_11_42154
    bl fn_8015D1C4
    lfs f1, 0x6c(r1)
    lfs f2, 0x70(r1)
    lfs f3, 0x74(r1)
    bl fn_8015D840
    lwz r3, 0x94(r30)
    bl fn_8015D484
    lwz r3, 0x90(r30)
    bl fn_8015D2A4
    lwz r3, 0x98(r30)
    bl fn_8015D660
    addi r3, r30, 0x1b0
    bl fn_8015D25C
    lis r4, lbl_11_rodata_BB8@ha
    mr r3, r30
    lfs f1, lbl_11_rodata_BB8@l(r4)
    addi r5, r30, 0x1b0
    li r4, 0x78
    li r6, 0x0
    li r7, 0x1
    bl fn_800CF3D0
    lfs f0, 0x128(r30)
    stfs f0, 0x120(r30)
    b L_0001304C
    L_00012E78:
    lfs f0, 0x80(r30)
    lis r5, lbl_11_rodata_C18@ha
    lis r3, lbl_11_rodata_C1C@ha
    lfs f1, lbl_11_rodata_C18@l(r5)
    stfs f0, 0x3c(r1)
    addi r6, r3, lbl_11_rodata_C1C@l
    lfs f0, 0x0(r6)
    addi r4, r30, 0x80
    lfs f2, 0x84(r30)
    addi r3, r1, 0x3c
    addi r5, r30, 0x90
    stfs f2, 0x40(r1)
    fsubs f1, f2, f1
    lfs f2, 0x88(r30)
    fadds f0, f2, f0
    stfs f2, 0x44(r1)
    stfs f1, 0x40(r1)
    stfs f0, 0x44(r1)
    bl fn_11_3A300
    addi r4, r1, 0x48
    li r3, 0x0
    bl fn_801269FC
    addi r3, r1, 0x54
    addi r4, r1, 0x48
    addi r5, r1, 0x3c
    bl fn_8015E8A8
    addi r3, r1, 0x54
    bl fn_8015ECE4
    fmr f31, f1
    li r3, 0x0
    bl fn_80015AB8
    lwz r0, 0x94(r30)
    clrlwi r4, r3, 20
    li r3, 0x0
    add r31, r4, r0
    subi r31, r31, 0x800
    bl fn_80015AB8
    lis r4, 0x51ec
    lis r0, 0x4330
    subi r5, r4, 0x7ae1
    stw r0, 0x100(r1)
    mulhw r7, r5, r3
    lis r4, lbl_11_rodata_C08@ha
    lis r5, lbl_11_rodata_C20@ha
    lfs f0, 0x58(r1)
    addi r6, r4, lbl_11_rodata_C08@l
    lfs f2, lbl_11_rodata_C20@l(r5)
    srawi r0, r7, 5
    lfd f4, 0x0(r6)
    srwi r6, r0, 31
    lis r4, lbl_11_rodata_BAC@ha
    add r0, r0, r6
    lfs f1, lbl_11_rodata_BAC@l(r4)
    mulli r0, r0, 0x64
    subf r0, r0, r3
    mr r3, r31
    xoris r0, r0, 0x8000
    stw r0, 0x104(r1)
    lfd f3, 0x100(r1)
    fsubs f3, f3, f4
    fmsubs f1, f2, f3, f1
    fadds f0, f0, f1
    stfs f0, 0x58(r1)
    bl fn_8015F068
    stfs f1, 0x30(r1)
    mr r3, r31
    bl fn_8015EFD0
    lis r3, lbl_11_rodata_BC4@ha
    stfs f1, 0x38(r1)
    lfs f0, lbl_11_rodata_BC4@l(r3)
    fcmpu cr0, f0, f31
    beq L_00012FA8
    lfs f0, 0x58(r1)
    fdivs f0, f0, f31
    stfs f0, 0x34(r1)
    b L_00012FAC
    L_00012FA8:
    stfs f0, 0x34(r1)
    L_00012FAC:
    mr r3, r30
    addi r4, r1, 0x3c
    addi r5, r1, 0x30
    li r6, 0x78
    bl fn_11_42154
    bl fn_8015D1C4
    lfs f1, 0x3c(r1)
    lfs f2, 0x40(r1)
    lfs f3, 0x44(r1)
    bl fn_8015D840
    lwz r3, 0x94(r30)
    bl fn_8015D484
    lwz r3, 0x90(r30)
    bl fn_8015D2A4
    lwz r3, 0x98(r30)
    bl fn_8015D660
    addi r3, r30, 0x1b0
    bl fn_8015D25C
    lis r4, lbl_11_rodata_BB8@ha
    mr r3, r30
    lfs f1, lbl_11_rodata_BB8@l(r4)
    addi r5, r30, 0x1b0
    li r4, 0x78
    li r6, 0x0
    li r7, 0x1
    bl fn_800CF3D0
    lis r3, lbl_11_rodata_C00@ha
    lfs f0, 0x128(r30)
    lfs f1, lbl_11_rodata_C00@l(r3)
    fmuls f0, f1, f0
    stfs f0, 0x120(r30)
    b L_0001304C
    L_0001302C:
    lis r3, lbl_80385B08@ha
    lfs f0, lbl_80385B08@l(r3)
    fsubs f0, f2, f0
    stfs f0, 0x120(r30)
    lfs f0, 0x120(r30)
    fcmpo cr0, f0, f1
    bge L_0001304C
    stfs f1, 0x120(r30)
    L_0001304C:
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lwz r0, 0x4(r10)
    lfd f31, -0x10(r10)
    lwz r31, -0x14(r10)
    lwz r30, -0x18(r10)
    mtlr r0
    mr r1, r10
    blr
}
