#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 lbl_11_bss_10[];
extern u8 lbl_11_bss_3C[];
extern u8 lbl_11_rodata_D64[];
extern u8 lbl_11_rodata_D70[];
extern u8 lbl_11_rodata_D7C[];
extern u8 lbl_11_rodata_D88[];
extern u8 lbl_11_rodata_E90[];
extern u8 lbl_11_rodata_E98[];
extern u8 lbl_11_rodata_EA4[];
extern u8 lbl_11_rodata_EA8[];
extern u8 lbl_11_rodata_EB8[];
extern u8 lbl_11_rodata_ED8[];
extern u8 lbl_11_rodata_EE4[];
extern u8 lbl_11_rodata_EE8[];
extern u8 lbl_11_rodata_F00[];
extern u8 lbl_11_rodata_F04[];
extern u8 lbl_11_rodata_F08[];
extern u8 lbl_11_rodata_F0C[];
extern u8 lbl_11_rodata_F10[];
extern u8 lbl_11_rodata_F14[];
extern u8 lbl_11_rodata_F18[];
extern u8 lbl_11_rodata_F1C[];
extern u8 lbl_11_rodata_F20[];
extern u8 lbl_11_rodata_F24[];
extern u8 lbl_11_rodata_F28[];
extern u8 lbl_11_rodata_F2C[];
extern u8 lbl_11_rodata_F30[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385AF8[];
extern u8 lbl_80385AFC[];
extern u8 lbl_80385B08[];
extern void fn_11_1A580(void);
extern void fn_11_1A958(void);
extern void fn_11_3B74C(void);
extern void fn_11_3BD3C(void);
extern void fn_11_3C948(void);
extern void fn_11_3D610(void);
extern void fn_11_415E8(void);
extern void fn_11_416B8(void);
extern void fn_8001DB04(void);
extern void fn_8001FDE0(void);
extern void fn_80020510(void);
extern void fn_80024194(void);
extern void fn_8003CE84(void);
extern void fn_8003CFD0(void);
extern void fn_80065284(void);
extern void fn_80066520(void);
extern void fn_80067728(void);
extern void fn_80067828(void);
extern void fn_80091020(void);
extern void fn_800911D4(void);
extern void fn_8009145C(void);
extern void fn_80093B80(void);
extern void fn_80094654(void);
extern void fn_800CC4C0(void);
extern void fn_800D335C(void);
extern void fn_800FE83C(void);
extern void fn_8015D214(void);
extern void fn_8015D25C(void);
extern void fn_8015D840(void);
extern void fn_8015E8A8(void);
extern void fn_8015E8DC(void);
extern void fn_8015EA1C(void);
extern void fn_8015ECE4(void);

asm void fn_11_19988(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x1b0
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
    stw r31, -0x44(r12)
    stw r30, -0x48(r12)
    stw r29, -0x4c(r12)
    stw r28, -0x50(r12)
    lha r0, 0xde(r3)
    mr r31, r3
    cmpwi r0, 0x0
    ble L_00019A00
    lwz r3, 0x11c(r31)
    bl fn_11_3D610
    lfs f1, 0x80(r31)
    mr r4, r3
    lfs f2, 0x84(r31)
    li r3, 0x0
    lfs f3, 0x88(r31)
    bl fn_800FE83C
    L_00019A00:
    mr r3, r31
    bl fn_8001FDE0
    lwz r0, 0x1ac(r31)
    cmplwi r0, 0x0
    beq L_00019A50
    addi r3, r31, 0x2b4
    addi r4, r31, 0x1dc
    addi r5, r31, 0x1b0
    bl fn_80093B80
    lis r4, lbl_11_rodata_F00@ha
    lis r3, lbl_11_rodata_E90@ha
    lfs f1, 0x140(r31)
    lfs f2, lbl_11_rodata_F00@l(r4)
    lfs f0, lbl_11_rodata_E90@l(r3)
    fmuls f1, f2, f1
    fcmpo cr0, f1, f0
    bge L_00019A48
    fmr f1, f0
    L_00019A48:
    addi r3, r31, 0x1b0
    bl fn_80094654
    L_00019A50:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_F04@ha
    lfs f0, lbl_11_rodata_F04@l(r3)
    li r3, 0x0
    lfs f2, lbl_80385B08@l(r4)
    lfs f1, 0x324(r31)
    fmuls f0, f0, f2
    fmuls f0, f0, f2
    fsubs f0, f1, f0
    stfs f0, 0x324(r31)
    lfs f1, 0x84(r31)
    lfs f0, 0x324(r31)
    fadds f0, f1, f0
    stfs f0, 0x84(r31)
    lfs f1, 0x80(r31)
    lfs f0, 0x320(r31)
    fadds f0, f1, f0
    stfs f0, 0x80(r31)
    lfs f1, 0x88(r31)
    lfs f0, 0x328(r31)
    fadds f0, f1, f0
    stfs f0, 0x88(r31)
    bl fn_8001DB04
    mr. r4, r3
    bne L_00019AC4
    lis r3, lbl_11_rodata_F08@ha
    lfs f0, lbl_11_rodata_F08@l(r3)
    stfs f0, 0x148(r31)
    b L_00019AE0
    L_00019AC4:
    addi r3, r1, 0xd0
    addi r4, r4, 0x80
    addi r5, r31, 0x80
    bl fn_8015E8A8
    addi r3, r1, 0xd0
    bl fn_8015ECE4
    stfs f1, 0x148(r31)
    L_00019AE0:
    lis r4, lbl_11_rodata_E98@ha
    mr r3, r31
    addi r5, r4, lbl_11_rodata_E98@l
    addi r4, r1, 0xc0
    lfs f0, 0x0(r5)
    stfs f0, 0xd0(r31)
    stfs f0, 0xd4(r31)
    stfs f0, 0xd8(r31)
    bl fn_80024194
    lwz r4, 0x1a0(r31)
    lis r3, lbl_11_rodata_E98@ha
    lfs f2, 0x80(r31)
    lfs f1, 0xd0(r4)
    addi r4, r1, 0xc0
    lfs f0, lbl_11_rodata_E98@l(r3)
    fadds f1, f2, f1
    stfs f1, 0x80(r31)
    lwz r3, 0x1a0(r31)
    lfs f2, 0x84(r31)
    lfs f1, 0xd4(r3)
    fadds f1, f2, f1
    stfs f1, 0x84(r31)
    lwz r3, 0x1a0(r31)
    lfs f2, 0x88(r31)
    lfs f1, 0xd8(r3)
    fadds f1, f2, f1
    stfs f1, 0x88(r31)
    lwz r3, 0x1a0(r31)
    stfs f0, 0xd0(r3)
    lwz r3, 0x1a0(r31)
    stfs f0, 0xd4(r3)
    lwz r3, 0x1a0(r31)
    stfs f0, 0xd8(r3)
    lwz r3, 0x1a0(r31)
    bl fn_80024194
    lfs f1, 0x80(r31)
    addi r4, r1, 0x28
    lfs f0, 0xc0(r1)
    addi r5, r1, 0x10
    addi r6, r1, 0x14
    fadds f0, f1, f0
    stfs f0, 0x80(r31)
    lfs f1, 0x84(r31)
    lfs f0, 0xc4(r1)
    fadds f0, f1, f0
    stfs f0, 0x84(r31)
    lfs f1, 0x88(r31)
    lfs f0, 0xc8(r1)
    fadds f0, f1, f0
    stfs f0, 0x88(r31)
    lwz r3, 0x11c(r31)
    bl fn_11_3C948
    cmpwi r3, 0x0
    bge L_00019BC0
    li r0, 0x1
    b L_00019C6C
    L_00019BC0:
    lfs f1, 0x88(r31)
    lis r3, lbl_11_rodata_E98@ha
    lfs f0, 0x30(r1)
    addi r4, r3, lbl_11_rodata_E98@l
    lfs f3, 0x80(r31)
    addi r3, r1, 0x34
    lfs f2, 0x28(r1)
    fsubs f1, f1, f0
    lfs f0, 0x0(r4)
    mr r4, r3
    fsubs f2, f3, f2
    stfs f1, 0x3c(r1)
    stfs f2, 0x34(r1)
    stfs f0, 0x38(r1)
    bl fn_80020510
    lfs f3, 0x10(r1)
    fcmpo cr0, f1, f3
    cror eq, lt, eq
    bne L_00019C14
    li r0, 0x1
    b L_00019C6C
    L_00019C14:
    lfs f2, 0x34(r1)
    li r0, 0x0
    lfs f1, 0x38(r1)
    lfs f0, 0x3c(r1)
    fmuls f5, f2, f3
    fmuls f4, f1, f3
    lfs f2, 0x28(r1)
    fmuls f3, f0, f3
    lfs f1, 0x2c(r1)
    lfs f0, 0x30(r1)
    fadds f2, f2, f5
    fadds f1, f1, f4
    stfs f5, 0x34(r1)
    fadds f0, f0, f3
    stfs f4, 0x38(r1)
    stfs f3, 0x3c(r1)
    stfs f2, 0x28(r1)
    stfs f1, 0x2c(r1)
    stfs f0, 0x30(r1)
    stfs f2, 0x80(r31)
    lfs f0, 0x30(r1)
    stfs f0, 0x88(r31)
    L_00019C6C:
    cmpwi r0, 0x0
    bne L_00019C88
    lis r3, lbl_11_rodata_E98@ha
    lfs f0, lbl_11_rodata_E98@l(r3)
    stfs f0, 0x140(r31)
    stfs f0, 0x328(r31)
    stfs f0, 0x320(r31)
    L_00019C88:
    lis r3, lbl_11_rodata_F0C@ha
    lfs f1, 0x80(r31)
    lfs f2, 0x88(r31)
    lfs f3, lbl_11_rodata_F0C@l(r3)
    bl fn_80067828
    lhz r0, 0x122(r31)
    lis r6, lbl_11_rodata_E98@ha
    lis r5, lbl_11_rodata_F10@ha
    lis r4, lbl_11_rodata_EA8@ha
    addi r7, r6, lbl_11_rodata_E98@l
    lis r3, lbl_11_rodata_F18@ha
    addi r6, r5, lbl_11_rodata_F10@l
    addi r5, r4, lbl_11_rodata_EA8@l
    rlwinm r0, r0, 0, 16, 30
    lis r4, lbl_11_rodata_F14@ha
    sth r0, 0x122(r31)
    addi r29, r1, 0x11c
    lfs f28, 0x0(r7)
    addi r30, r4, lbl_11_rodata_F14@l
    lfs f29, 0x0(r6)
    li r28, 0x0
    lfs f30, 0x0(r5)
    lfs f31, lbl_11_rodata_F18@l(r3)
    L_00019CE4:
    stfs f28, 0xb0(r1)
    addi r3, r31, 0x40
    stfs f29, 0xb4(r1)
    stfs f30, 0xb8(r1)
    bl fn_8015D214
    addi r3, r1, 0xb0
    mr r4, r3
    bl fn_8015EA1C
    lfs f1, 0x0(r30)
    mr r5, r31
    addi r3, r1, 0xb0
    addi r4, r1, 0x114
    li r6, 0x20
    bl fn_80065284
    fcmpo cr0, f1, f28
    ble L_00019DA8
    lfs f0, 0x120(r1)
    fcmpo cr0, f0, f31
    bge L_00019DA8
    stfs f28, 0x140(r31)
    mr r4, r29
    addi r3, r1, 0xb0
    stfs f28, 0x328(r31)
    stfs f28, 0x320(r31)
    bl fn_8015E8DC
    lfs f0, 0xb4(r1)
    fcmpo cr0, f0, f28
    bge L_00019D60
    lis r3, lbl_11_rodata_E98@ha
    lfs f0, lbl_11_rodata_E98@l(r3)
    stfs f0, 0xb4(r1)
    L_00019D60:
    lfs f1, 0x80(r31)
    addi r28, r28, 0x1
    lfs f0, 0xb0(r1)
    cmpwi r28, 0x2
    fadds f0, f1, f0
    stfs f0, 0x80(r31)
    lfs f1, 0x84(r31)
    lfs f0, 0xb4(r1)
    fadds f0, f1, f0
    stfs f0, 0x84(r31)
    lfs f1, 0x88(r31)
    lfs f0, 0xb8(r1)
    fadds f0, f1, f0
    stfs f0, 0x88(r31)
    lhz r0, 0x122(r31)
    ori r0, r0, 0x1
    sth r0, 0x122(r31)
    blt L_00019CE4
    L_00019DA8:
    lis r3, lbl_11_rodata_E98@ha
    lfs f0, 0x140(r31)
    lfs f2, lbl_11_rodata_E98@l(r3)
    fcmpo cr0, f0, f2
    ble L_00019DEC
    lwz r0, 0x344(r31)
    cmpwi r0, -0x1
    bne L_00019DEC
    lis r3, lbl_11_rodata_E90@ha
    mr r6, r31
    lfs f1, lbl_11_rodata_E90@l(r3)
    addi r4, r31, 0x80
    li r3, 0x1e
    li r5, 0x0
    bl fn_800911D4
    stw r3, 0x344(r31)
    b L_00019E10
    L_00019DEC:
    lis r3, lbl_11_rodata_E98@ha
    lfs f1, lbl_11_rodata_E98@l(r3)
    fcmpu cr0, f1, f0
    bne L_00019E10
    lwz r3, 0x344(r31)
    cmpwi r3, -0x1
    beq L_00019E10
    bl fn_80091020
    stw r3, 0x344(r31)
    L_00019E10:
    lis r3, lbl_11_rodata_E98@ha
    lfs f2, 0x34c(r31)
    lfs f1, lbl_11_rodata_E98@l(r3)
    fcmpo cr0, f2, f1
    ble L_00019E5C
    lis r3, lbl_80385B08@ha
    lfs f0, lbl_80385B08@l(r3)
    fsubs f0, f2, f0
    stfs f0, 0x34c(r31)
    lfs f0, 0x34c(r31)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne L_00019E5C
    stfs f1, 0x34c(r31)
    lwz r3, 0x348(r31)
    cmpwi r3, -0x1
    beq L_00019E5C
    bl fn_80091020
    stw r3, 0x348(r31)
    L_00019E5C:
    lis r3, lbl_11_rodata_E98@ha
    lfs f1, 0x140(r31)
    lfs f0, lbl_11_rodata_E98@l(r3)
    fcmpo cr0, f1, f0
    ble L_00019FD0
    addi r3, r31, 0x320
    bl fn_8015ECE4
    lis r3, lbl_11_rodata_F1C@ha
    fmr f31, f1
    lfs f0, lbl_11_rodata_F1C@l(r3)
    lis r4, lbl_11_bss_10@ha
    addi r6, r4, lbl_11_bss_10@l
    li r3, 0x45
    fdivs f1, f0, f31
    li r4, 0x3
    li r5, 0x4
    li r0, 0x770
    stb r4, 0x20(r6)
    addi r29, r6, 0x4
    sth r3, 0x28(r6)
    mr r3, r29
    addi r4, r31, 0x320
    stb r5, 0x2a(r6)
    stw r0, 0x24(r6)
    stw r31, 0x0(r6)
    bl fn_8015E8DC
    lfs f2, 0x0(r29)
    lis r3, lbl_11_rodata_F20@ha
    lfs f1, 0x80(r31)
    addi r4, r31, 0x320
    lfs f0, lbl_11_rodata_F20@l(r3)
    lis r3, lbl_11_bss_10@ha
    fadds f2, f2, f1
    addi r30, r3, lbl_11_bss_10@l
    fdivs f1, f0, f31
    addi r28, r30, 0x10
    lfs f3, 0x8(r30)
    mr r3, r28
    stfs f2, 0x0(r29)
    lfs f2, 0xc(r30)
    lfs f0, 0x84(r31)
    fadds f0, f3, f0
    stfs f0, 0x8(r30)
    lfs f0, 0x88(r31)
    fadds f0, f2, f0
    stfs f0, 0xc(r30)
    bl fn_8015E8DC
    lis r3, lbl_11_bss_10@ha
    lfs f1, 0x0(r28)
    lfs f0, 0x0(r29)
    addi r3, r3, lbl_11_bss_10@l
    lfs f3, 0x14(r3)
    lis r4, lbl_11_rodata_E98@ha
    fadds f4, f1, f0
    lfs f2, 0x8(r30)
    lfs f1, 0x18(r3)
    lfs f0, 0xc(r30)
    fadds f2, f3, f2
    stfs f4, 0x0(r28)
    fadds f0, f1, f0
    lfs f1, lbl_11_rodata_E98@l(r4)
    stfs f2, 0x14(r3)
    stfs f0, 0x18(r3)
    lfs f2, 0x144(r31)
    fcmpo cr0, f2, f1
    ble L_00019F88
    lis r3, lbl_80385B08@ha
    lfs f0, lbl_80385B08@l(r3)
    fsubs f0, f2, f0
    stfs f0, 0x144(r31)
    lfs f0, 0x144(r31)
    fcmpo cr0, f0, f1
    bge L_00019FD0
    stfs f1, 0x144(r31)
    b L_00019FD0
    L_00019F88:
    lis r4, lbl_11_bss_3C@ha
    addi r6, r1, 0xa0
    addi r4, r4, lbl_11_bss_3C@l
    li r5, 0x4000
    bl fn_11_1A580
    cmpwi r3, 0x0
    ble L_00019FD0
    lis r4, lbl_11_rodata_E90@ha
    lis r3, lbl_11_rodata_E98@ha
    addi r5, r4, lbl_11_rodata_E90@l
    lfs f2, lbl_11_rodata_E98@l(r3)
    lfs f1, 0x0(r5)
    addi r4, r31, 0x80
    li r3, 0x37
    li r5, 0x0
    stfs f1, 0x144(r31)
    li r6, 0x0
    bl fn_8009145C
    L_00019FD0:
    lfs f0, 0x80(r31)
    lis r3, lbl_11_rodata_EA4@ha
    addi r5, r3, lbl_11_rodata_EA4@l
    addi r3, r1, 0x90
    stfs f0, 0x90(r1)
    addi r4, r1, 0xe0
    lfs f0, 0x0(r5)
    li r5, 0x0
    lfs f1, 0x84(r31)
    li r6, 0x20
    stfs f1, 0x94(r1)
    fadds f0, f1, f0
    lfs f1, 0x88(r31)
    stfs f1, 0x98(r1)
    stfs f0, 0x94(r1)
    bl fn_80066520
    fmr f31, f1
    bl fn_80067728
    addi r3, r1, 0x80
    addi r4, r31, 0x90
    addi r5, r1, 0xe8
    bl fn_11_415E8
    lis r4, lbl_80385AFC@ha
    lwz r3, 0x98(r31)
    addi r5, r4, lbl_80385AFC@l
    lwz r4, 0x88(r1)
    lwz r0, 0x0(r5)
    slwi r0, r0, 6
    srawi r0, r0, 8
    addze r5, r0
    bl fn_11_416B8
    stw r3, 0x98(r31)
    lis r3, lbl_80385AFC@ha
    lwz r0, lbl_80385AFC@l(r3)
    lwz r3, 0x90(r31)
    slwi r0, r0, 6
    lwz r4, 0x80(r1)
    srawi r0, r0, 8
    addze r5, r0
    bl fn_11_416B8
    stw r3, 0x90(r31)
    lis r3, lbl_11_rodata_E98@ha
    lfs f1, lbl_11_rodata_E98@l(r3)
    lfs f0, 0x84(r31)
    lhz r0, 0x122(r31)
    fsubs f2, f0, f31
    rlwinm r0, r0, 0, 21, 19
    sth r0, 0x122(r31)
    fcmpo cr0, f2, f1
    bge L_0001A0B4
    lfs f0, 0x84(r31)
    fsubs f0, f0, f2
    stfs f0, 0x84(r31)
    stfs f1, 0x324(r31)
    lhz r0, 0x122(r31)
    ori r0, r0, 0x800
    sth r0, 0x122(r31)
    L_0001A0B4:
    lis r3, lbl_11_rodata_D64@ha
    lis r4, lbl_11_rodata_D70@ha
    addi r5, r3, lbl_11_rodata_D64@l
    addi r6, r4, lbl_11_rodata_D70@l
    lwz r9, 0x0(r5)
    lwz r8, 0x4(r5)
    addi r3, r31, 0x40
    lwz r7, 0x8(r5)
    lwz r5, 0x0(r6)
    lwz r4, 0x4(r6)
    lwz r0, 0x8(r6)
    stw r9, 0x70(r1)
    stw r8, 0x74(r1)
    stw r7, 0x78(r1)
    stw r5, 0x60(r1)
    stw r4, 0x64(r1)
    stw r0, 0x68(r1)
    lhz r0, 0x122(r31)
    extrwi r0, r0, 1, 20
    xori r28, r0, 0x1
    bl fn_8015D214
    addi r3, r1, 0x70
    mr r4, r3
    bl fn_8015EA1C
    addi r3, r1, 0x60
    mr r4, r3
    bl fn_8015EA1C
    lis r4, lbl_80385AF8@ha
    lis r3, lbl_11_rodata_F00@ha
    lfs f2, 0x140(r31)
    lfs f1, lbl_80385AF8@l(r4)
    lfs f0, lbl_11_rodata_F00@l(r3)
    fmuls f28, f2, f1
    fcmpo cr0, f28, f0
    cror eq, lt, eq
    bne L_0001A148
    fmr f28, f0
    L_0001A148:
    lhz r0, 0x122(r31)
    rlwinm. r0, r0, 0, 19, 19
    beq L_0001A15C
    lis r3, lbl_11_rodata_E98@ha
    lfs f28, lbl_11_rodata_E98@l(r3)
    L_0001A15C:
    lis r3, lbl_11_rodata_E90@ha
    fmr f1, f28
    lfs f2, lbl_11_rodata_E90@l(r3)
    mr r4, r31
    lha r6, 0xe6(r1)
    mr r7, r28
    addi r3, r31, 0x32c
    addi r5, r1, 0x70
    li r8, 0x0
    li r9, 0x1
    bl fn_800CC4C0
    lis r3, lbl_11_rodata_E90@ha
    fmr f1, f28
    lfs f2, lbl_11_rodata_E90@l(r3)
    mr r4, r31
    lha r6, 0xe6(r1)
    mr r7, r28
    addi r3, r31, 0x338
    addi r5, r1, 0x60
    li r8, 0x0
    li r9, 0x1
    bl fn_800CC4C0
    lhz r0, 0x122(r31)
    rlwinm. r0, r0, 0, 19, 19
    beq L_0001A2A8
    lis r3, lbl_11_rodata_E90@ha
    lfs f1, 0x1a8(r31)
    lfs f0, lbl_11_rodata_E90@l(r3)
    fcmpo cr0, f1, f0
    bge L_0001A394
    lis r3, lbl_11_rodata_ED8@ha
    lfs f0, lbl_11_rodata_ED8@l(r3)
    fcmpo cr0, f1, f0
    bge L_0001A200
    lis r4, lbl_11_rodata_F24@ha
    lis r3, lbl_80385B08@ha
    lfs f0, 0x84(r31)
    lfs f2, lbl_11_rodata_F24@l(r4)
    lfs f1, lbl_80385B08@l(r3)
    fmadds f0, f2, f1, f0
    stfs f0, 0x84(r31)
    L_0001A200:
    lis r3, lbl_11_rodata_E98@ha
    lfs f0, 0x1a8(r31)
    lfs f1, lbl_11_rodata_E98@l(r3)
    fcmpu cr0, f1, f0
    bne L_0001A274
    lis r4, lbl_11_rodata_D7C@ha
    addi r3, r31, 0x40
    addi r6, r4, lbl_11_rodata_D7C@l
    lwz r5, 0x0(r6)
    lwz r4, 0x4(r6)
    lwz r0, 0x8(r6)
    stw r5, 0x4c(r1)
    stw r4, 0x50(r1)
    stw r0, 0x54(r1)
    bl fn_8015D214
    addi r3, r1, 0x4c
    mr r4, r3
    bl fn_8015EA1C
    lis r4, lbl_11_rodata_EA8@ha
    addi r3, r1, 0x20
    lfs f1, lbl_11_rodata_EA8@l(r4)
    addi r7, r1, 0x4c
    li r4, 0x0
    li r5, 0x0
    li r6, 0xc1
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    L_0001A274:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_E90@ha
    lfs f2, 0x1a8(r31)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_11_rodata_E90@l(r3)
    fadds f1, f2, f1
    stfs f1, 0x1a8(r31)
    lfs f1, 0x1a8(r31)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_0001A394
    stfs f0, 0x1a8(r31)
    b L_0001A394
    L_0001A2A8:
    lis r3, lbl_11_rodata_E98@ha
    lfs f1, 0x1a8(r31)
    lfs f0, lbl_11_rodata_E98@l(r3)
    fcmpo cr0, f1, f0
    ble L_0001A394
    lis r3, lbl_11_rodata_ED8@ha
    lfs f0, lbl_11_rodata_ED8@l(r3)
    fcmpo cr0, f1, f0
    bge L_0001A2E8
    lis r4, lbl_11_rodata_F24@ha
    lis r3, lbl_80385B08@ha
    lfs f0, 0x84(r31)
    lfs f2, lbl_11_rodata_F24@l(r4)
    lfs f1, lbl_80385B08@l(r3)
    fmadds f0, f2, f1, f0
    stfs f0, 0x84(r31)
    L_0001A2E8:
    lis r3, lbl_11_rodata_E90@ha
    lfs f1, 0x1a8(r31)
    lfs f0, lbl_11_rodata_E90@l(r3)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_0001A394
    fcmpu cr0, f0, f1
    bne L_0001A368
    lis r4, lbl_11_rodata_D88@ha
    addi r3, r31, 0x40
    addi r6, r4, lbl_11_rodata_D88@l
    lwz r5, 0x0(r6)
    lwz r4, 0x4(r6)
    lwz r0, 0x8(r6)
    stw r5, 0x40(r1)
    stw r4, 0x44(r1)
    stw r0, 0x48(r1)
    bl fn_8015D214
    addi r3, r1, 0x40
    mr r4, r3
    bl fn_8015EA1C
    lis r4, lbl_11_rodata_EA8@ha
    addi r3, r1, 0x18
    lfs f1, lbl_11_rodata_EA8@l(r4)
    addi r7, r1, 0x40
    li r4, 0x0
    li r5, 0x0
    li r6, 0xc1
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    L_0001A368:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_E98@ha
    lfs f2, 0x1a8(r31)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_11_rodata_E98@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x1a8(r31)
    lfs f1, 0x1a8(r31)
    fcmpo cr0, f1, f0
    bge L_0001A394
    stfs f0, 0x1a8(r31)
    L_0001A394:
    lis r3, lbl_80385AFC@ha
    lis r5, 0x4330
    addi r3, r3, lbl_80385AFC@l
    lwz r0, 0x1a4(r31)
    lwz r3, 0x0(r3)
    lis r6, lbl_11_rodata_F28@ha
    lis r4, lbl_11_rodata_EB8@ha
    xoris r0, r0, 0x8000
    xoris r3, r3, 0x8000
    addi r7, r6, lbl_11_rodata_F28@l
    stw r3, 0x14c(r1)
    addi r6, r4, lbl_11_rodata_EB8@l
    lis r3, lbl_11_rodata_F2C@ha
    lfs f2, 0x0(r7)
    stw r5, 0x148(r1)
    addi r4, r3, lbl_11_rodata_F2C@l
    lfs f1, 0x140(r31)
    addi r3, r31, 0x40
    lfd f3, 0x0(r6)
    lfd f0, 0x148(r1)
    fmuls f4, f2, f1
    stw r0, 0x154(r1)
    fsubs f2, f0, f3
    lfs f1, 0x0(r4)
    stw r5, 0x150(r1)
    lfd f0, 0x150(r1)
    fmuls f2, f4, f2
    fsubs f0, f0, f3
    fmadds f0, f2, f1, f0
    fctiwz f0, f0
    stfd f0, 0x158(r1)
    lwz r0, 0x15c(r1)
    stw r0, 0x1a4(r31)
    bl fn_8015D214
    lis r5, lbl_11_rodata_E98@ha
    lis r4, lbl_11_rodata_EE4@ha
    lis r3, lbl_11_rodata_EE8@ha
    lfs f1, lbl_11_rodata_E98@l(r5)
    lfs f2, lbl_11_rodata_EE4@l(r4)
    lfs f3, lbl_11_rodata_EE8@l(r3)
    bl fn_8015D840
    addi r3, r31, 0x160
    bl fn_8015D25C
    lha r0, 0xde(r31)
    cmpwi r0, 0x0
    bgt L_0001A4B8
    lhz r0, 0x122(r31)
    rlwinm. r0, r0, 0, 30, 30
    bne L_0001A53C
    lhz r0, 0x6(r31)
    lis r3, lbl_11_rodata_E98@ha
    addi r4, r3, lbl_11_rodata_E98@l
    rlwinm r0, r0, 0, 16, 30
    lfs f0, 0x0(r4)
    sth r0, 0x6(r31)
    mr r3, r31
    lhz r0, 0x122(r31)
    ori r0, r0, 0x2
    sth r0, 0x122(r31)
    stfs f0, 0x134(r31)
    bl fn_11_1A958
    lwz r4, 0x11c(r31)
    mr r3, r31
    bl fn_11_3B74C
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CE84
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    b L_0001A53C
    L_0001A4B8:
    lwz r4, 0x11c(r31)
    mr r3, r31
    bl fn_11_3BD3C
    cmpwi r3, 0x0
    bge L_0001A4FC
    lwz r4, 0x11c(r31)
    mr r3, r31
    bl fn_11_3B74C
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CE84
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    b L_0001A53C
    L_0001A4FC:
    lis r3, lbl_11_rodata_F30@ha
    lfs f1, 0x84(r31)
    lfs f0, lbl_11_rodata_F30@l(r3)
    fcmpo cr0, f1, f0
    bge L_0001A53C
    lwz r4, 0x11c(r31)
    mr r3, r31
    bl fn_11_3B74C
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CE84
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    L_0001A53C:
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lfd f31, -0x10(r10)
    psq_l f30, -0x18(r10), 0, 0
    lfd f30, -0x20(r10)
    psq_l f29, -0x28(r10), 0, 0
    lfd f29, -0x30(r10)
    psq_l f28, -0x38(r10), 0, 0
    lfd f28, -0x40(r10)
    lwz r31, -0x44(r10)
    lwz r30, -0x48(r10)
    lwz r29, -0x4c(r10)
    lwz r0, 0x4(r10)
    lwz r28, -0x50(r10)
    mtlr r0
    mr r1, r10
    blr
}
