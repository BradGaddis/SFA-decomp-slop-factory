#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 lbl_11_rodata_C28[];
extern u8 lbl_11_rodata_C34[];
extern u8 lbl_11_rodata_C40[];
extern u8 lbl_11_rodata_CB8[];
extern u8 lbl_11_rodata_CBC[];
extern u8 lbl_11_rodata_CC0[];
extern u8 lbl_11_rodata_CC8[];
extern u8 lbl_11_rodata_CCC[];
extern u8 lbl_11_rodata_CD0[];
extern u8 lbl_11_rodata_CD4[];
extern u8 lbl_11_rodata_CDC[];
extern u8 lbl_11_rodata_CF4[];
extern u8 lbl_11_rodata_D04[];
extern u8 lbl_11_rodata_D30[];
extern u8 lbl_11_rodata_D38[];
extern u8 lbl_11_rodata_D48[];
extern u8 lbl_11_rodata_D4C[];
extern u8 lbl_11_rodata_D50[];
extern u8 lbl_11_rodata_D54[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385AF8[];
extern u8 lbl_80385AFC[];
extern u8 lbl_80385B08[];
extern void fn_11_3607C(void);
extern void fn_11_38D38(void);
extern void fn_11_3B74C(void);
extern void fn_11_3BD3C(void);
extern void fn_11_3C3DC(void);
extern void fn_11_3D478(void);
extern void fn_11_3D610(void);
extern void fn_11_415E8(void);
extern void fn_11_416B8(void);
extern void fn_11_418AC(void);
extern void fn_11_41D64(void);
extern void fn_11_41E04(void);
extern void fn_11_420F8(void);
extern void fn_8001FDE0(void);
extern void fn_80024194(void);
extern void fn_80025494(void);
extern void fn_8003CE84(void);
extern void fn_8003CFD0(void);
extern void fn_80065284(void);
extern void fn_80066520(void);
extern void fn_80067728(void);
extern void fn_80067828(void);
extern void fn_8008DFAC(void);
extern void fn_8009145C(void);
extern void fn_800940CC(void);
extern void fn_80094654(void);
extern void fn_800CC4C0(void);
extern void fn_800D3124(void);
extern void fn_800D335C(void);
extern void fn_800FE83C(void);
extern void fn_8010A61C(void);
extern void fn_801272A4(void);
extern void fn_8015D214(void);
extern void fn_8015E874(void);
extern void fn_8015E8DC(void);
extern void fn_8015EA1C(void);
extern void fn_8015EFD0(void);
extern void fn_8015F068(void);

asm void fn_11_168E8(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x150
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stfd f30, -0x20(r12)
    psq_st f30, -0x18(r12), 0, 0
    stw r31, -0x24(r12)
    stw r30, -0x28(r12)
    stw r29, -0x2c(r12)
    stw r28, -0x30(r12)
    mr r31, r3
    lwz r3, 0x128(r3)
    bl fn_11_3D610
    lha r0, 0xde(r31)
    mr r29, r3
    cmpwi r0, 0x0
    ble L_00016954
    lfs f1, 0x80(r31)
    mr r4, r29
    lfs f2, 0x84(r31)
    li r3, 0x0
    lfs f3, 0x88(r31)
    bl fn_800FE83C
    L_00016954:
    cmpwi r29, 0x1
    beq L_00016964
    cmpwi r29, 0x3
    bne L_00016980
    L_00016964:
    lwz r4, 0xc0(r31)
    addi r3, r1, 0xa0
    addi r5, r31, 0x40
    bl fn_11_41E04
    mr r4, r31
    addi r3, r1, 0xa0
    bl fn_8010A61C
    L_00016980:
    mr r3, r31
    bl fn_8001FDE0
    lwz r0, 0x210(r31)
    lis r3, lbl_11_rodata_CBC@ha
    lfs f31, lbl_11_rodata_CBC@l(r3)
    li r30, 0x0
    cmplwi r0, 0x0
    beq L_00016B1C
    lwz r0, 0x104(r31)
    cmplwi r0, 0xe
    bne L_00016A78
    lwz r3, 0x94(r31)
    lwz r0, 0x124(r31)
    cmpw r3, r0
    beq L_00016B04
    lhz r0, 0x12e(r31)
    rlwinm. r0, r0, 0, 30, 30
    beq L_00016B04
    lis r3, lbl_11_rodata_CF4@ha
    lfs f0, 0x120(r31)
    lfs f1, lbl_11_rodata_CF4@l(r3)
    fcmpu cr0, f1, f0
    bne L_00016A20
    lwz r3, 0x128(r31)
    li r4, 0x9
    bl fn_11_38D38
    lis r3, lbl_11_rodata_CD0@ha
    lis r4, lbl_11_rodata_CD4@ha
    addi r5, r3, lbl_11_rodata_CD0@l
    lfs f2, lbl_11_rodata_CD4@l(r4)
    lfs f0, 0x0(r5)
    lis r3, lbl_80385AF8@ha
    fmuls f1, f0, f1
    lfs f0, lbl_80385AF8@l(r3)
    fdivs f1, f1, f2
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x118(r1)
    lwz r30, 0x11c(r1)
    b L_00016B04
    L_00016A20:
    lwz r3, 0x128(r31)
    li r4, 0x9
    bl fn_11_38D38
    lis r3, lbl_11_rodata_CD0@ha
    lis r4, lbl_11_rodata_CD4@ha
    addi r5, r3, lbl_11_rodata_CD0@l
    lfs f0, 0x0(r5)
    addi r5, r4, lbl_11_rodata_CD4@l
    lis r3, lbl_11_rodata_D48@ha
    lfs f2, 0x0(r5)
    fmuls f3, f0, f1
    addi r4, r3, lbl_11_rodata_D48@l
    lis r3, lbl_80385AF8@ha
    lfs f1, 0x0(r4)
    lfs f0, lbl_80385AF8@l(r3)
    fdivs f2, f3, f2
    fmuls f1, f2, f1
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x118(r1)
    lwz r30, 0x11c(r1)
    b L_00016B04
    L_00016A78:
    lwz r3, 0x94(r31)
    lwz r0, 0x124(r31)
    cmpw r3, r0
    beq L_00016AC8
    lwz r3, 0x128(r31)
    li r4, 0x9
    bl fn_11_38D38
    lis r3, lbl_11_rodata_CD0@ha
    lis r4, lbl_11_rodata_CD4@ha
    addi r5, r3, lbl_11_rodata_CD0@l
    lfs f2, lbl_11_rodata_CD4@l(r4)
    lfs f0, 0x0(r5)
    lis r3, lbl_80385AF8@ha
    fmuls f1, f0, f1
    lfs f0, lbl_80385AF8@l(r3)
    fdivs f1, f1, f2
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x118(r1)
    lwz r30, 0x11c(r1)
    L_00016AC8:
    lis r3, lbl_11_rodata_CBC@ha
    lfs f0, 0x1a0(r31)
    lfs f1, lbl_11_rodata_CBC@l(r3)
    fcmpu cr0, f1, f0
    bne L_00016AE8
    lfs f0, 0x1a8(r31)
    fcmpu cr0, f1, f0
    beq L_00016B04
    L_00016AE8:
    lhz r0, 0x12e(r31)
    rlwinm. r0, r0, 0, 28, 28
    bne L_00016B04
    lwz r3, 0x128(r31)
    li r4, 0x5
    bl fn_11_38D38
    fmr f31, f1
    L_00016B04:
    fmr f1, f31
    lha r3, 0xf4(r31)
    lwz r4, 0x210(r31)
    mr r5, r30
    li r6, 0x0
    bl fn_11_3D478
    L_00016B1C:
    lhz r0, 0x158(r31)
    cmplwi r0, 0x0
    beq L_00016BFC
    lwz r0, 0x104(r31)
    cmplwi r0, 0x10
    beq L_00016B5C
    lfs f0, 0x80(r31)
    lis r3, lbl_11_rodata_D04@ha
    lfs f1, lbl_11_rodata_D04@l(r3)
    stfs f0, 0x134(r31)
    lfs f0, 0x84(r31)
    fadds f0, f1, f0
    stfs f0, 0x138(r31)
    lfs f0, 0x88(r31)
    stfs f0, 0x13c(r31)
    b L_00016BA8
    L_00016B5C:
    lwz r3, 0x94(r31)
    bl fn_8015F068
    stfs f1, 0x90(r1)
    lwz r3, 0x94(r31)
    bl fn_8015EFD0
    lis r4, lbl_11_rodata_CDC@ha
    stfs f1, 0x98(r1)
    addi r3, r1, 0x90
    lfs f1, lbl_11_rodata_CDC@l(r4)
    mr r4, r3
    bl fn_8015E8DC
    lis r4, lbl_11_rodata_CC0@ha
    addi r3, r31, 0x134
    addi r5, r4, lbl_11_rodata_CC0@l
    addi r4, r31, 0x80
    lfs f0, 0x0(r5)
    addi r5, r1, 0x90
    stfs f0, 0x94(r1)
    bl fn_8015E874
    L_00016BA8:
    lis r3, lbl_11_rodata_CBC@ha
    lfs f2, 0x1dc(r31)
    lfs f1, lbl_11_rodata_CBC@l(r3)
    fcmpo cr0, f2, f1
    ble L_00016BE0
    lis r3, lbl_80385B08@ha
    lfs f0, lbl_80385B08@l(r3)
    fsubs f0, f2, f0
    stfs f0, 0x1dc(r31)
    lfs f0, 0x1dc(r31)
    fcmpo cr0, f0, f1
    bge L_00016BFC
    stfs f1, 0x1dc(r31)
    b L_00016BFC
    L_00016BE0:
    addi r3, r31, 0x130
    bl fn_80025494
    cmpwi r3, 0x0
    ble L_00016BFC
    lis r3, lbl_11_rodata_CC0@ha
    lfs f0, lbl_11_rodata_CC0@l(r3)
    stfs f0, 0x1dc(r31)
    L_00016BFC:
    mr r3, r31
    addi r4, r31, 0x160
    bl fn_11_3C3DC
    lhz r0, 0x12e(r31)
    rlwinm. r0, r0, 0, 25, 25
    beq L_00016C98
    lha r0, 0xf4(r31)
    cmpwi r0, 0x2a
    beq L_00016C28
    cmpwi r0, 0x2b
    bne L_00016C30
    L_00016C28:
    addi r3, r31, 0x394
    bl fn_800D3124
    L_00016C30:
    lhz r0, 0x12e(r31)
    rlwinm. r0, r0, 0, 19, 19
    beq L_00016C98
    lis r4, lbl_11_rodata_D30@ha
    addi r3, r1, 0x10
    lfs f1, lbl_11_rodata_D30@l(r4)
    addi r7, r31, 0x1cc
    li r4, 0x0
    li r5, 0x0
    li r6, 0x33
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lhz r0, 0x12e(r31)
    lis r5, lbl_11_rodata_CC0@ha
    lis r3, lbl_11_rodata_CBC@ha
    lfs f1, lbl_11_rodata_CC0@l(r5)
    rlwinm r0, r0, 0, 20, 18
    lfs f2, lbl_11_rodata_CBC@l(r3)
    sth r0, 0x12e(r31)
    addi r4, r31, 0x80
    li r3, 0x37
    li r5, 0x0
    li r6, 0x0
    bl fn_8009145C
    L_00016C98:
    lhz r0, 0x12e(r31)
    rlwinm. r0, r0, 0, 29, 29
    bne L_00016CF8
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_D4C@ha
    lfs f2, lbl_80385B08@l(r4)
    lfs f0, lbl_11_rodata_D4C@l(r3)
    lfs f1, 0x1a4(r31)
    fmuls f0, f0, f2
    fmuls f0, f0, f2
    fsubs f0, f1, f0
    stfs f0, 0x1a4(r31)
    lfs f1, 0x84(r31)
    lfs f0, 0x1a4(r31)
    fadds f0, f1, f0
    stfs f0, 0x84(r31)
    lfs f1, 0x80(r31)
    lfs f0, 0x1a0(r31)
    fadds f0, f1, f0
    stfs f0, 0x80(r31)
    lfs f1, 0x88(r31)
    lfs f0, 0x1a8(r31)
    fadds f0, f1, f0
    stfs f0, 0x88(r31)
    L_00016CF8:
    lis r4, lbl_11_rodata_CB8@ha
    addi r3, r31, 0xd0
    lfs f1, lbl_11_rodata_CB8@l(r4)
    bl fn_11_420F8
    lfs f2, 0x80(r31)
    lis r3, lbl_11_rodata_CBC@ha
    lfs f1, 0xd0(r31)
    addi r4, r1, 0x80
    lfs f0, lbl_11_rodata_CBC@l(r3)
    mr r3, r31
    fadds f1, f2, f1
    stfs f1, 0x80(r31)
    lfs f2, 0x84(r31)
    lfs f1, 0xd4(r31)
    fadds f1, f2, f1
    stfs f1, 0x84(r31)
    lfs f2, 0x88(r31)
    lfs f1, 0xd8(r31)
    fadds f1, f2, f1
    stfs f1, 0x88(r31)
    stfs f0, 0xd0(r31)
    stfs f0, 0xd4(r31)
    stfs f0, 0xd8(r31)
    bl fn_80024194
    lis r4, lbl_11_rodata_CB8@ha
    addi r3, r1, 0x80
    lfs f1, lbl_11_rodata_CB8@l(r4)
    bl fn_11_420F8
    lfs f1, 0x80(r31)
    lis r3, lbl_11_rodata_CB8@ha
    lfs f0, 0x80(r1)
    addi r4, r3, lbl_11_rodata_CB8@l
    lis r3, lbl_11_rodata_CC8@ha
    lfs f4, 0x0(r4)
    fadds f0, f1, f0
    lfs f3, lbl_11_rodata_CC8@l(r3)
    stfs f0, 0x80(r31)
    lfs f1, 0x84(r31)
    lfs f0, 0x84(r1)
    fadds f0, f1, f0
    stfs f0, 0x84(r31)
    lfs f1, 0x88(r31)
    lfs f0, 0x88(r1)
    fadds f0, f1, f0
    stfs f0, 0x88(r31)
    lfs f1, 0x80(r31)
    stfs f1, 0x70(r1)
    lfs f5, 0x84(r31)
    stfs f5, 0x74(r1)
    lfs f2, 0x88(r31)
    stfs f2, 0x78(r1)
    lfs f0, 0x1d8(r31)
    fadds f0, f4, f0
    fadds f0, f5, f0
    stfs f0, 0x74(r1)
    bl fn_80067828
    lfs f1, 0x1d8(r31)
    addi r3, r1, 0x70
    addi r4, r1, 0xe4
    li r5, 0x0
    li r6, 0x20
    bl fn_80065284
    lis r3, lbl_11_rodata_CBC@ha
    lhz r0, 0x12e(r31)
    lfs f0, lbl_11_rodata_CBC@l(r3)
    rlwinm r0, r0, 0, 25, 23
    fcmpo cr0, f1, f0
    sth r0, 0x12e(r31)
    cror eq, gt, eq
    bne L_00016E68
    lis r4, lbl_11_rodata_CCC@ha
    addi r3, r1, 0x70
    addi r5, r4, lbl_11_rodata_CCC@l
    addi r4, r1, 0xec
    lfs f0, 0x0(r5)
    fadds f1, f0, f1
    bl fn_8015E8DC
    lfs f1, 0x80(r31)
    lfs f0, 0x70(r1)
    fadds f0, f1, f0
    stfs f0, 0x80(r31)
    lfs f1, 0x84(r31)
    lfs f0, 0x74(r1)
    fadds f0, f1, f0
    stfs f0, 0x84(r31)
    lfs f1, 0x88(r31)
    lfs f0, 0x78(r1)
    fadds f0, f1, f0
    stfs f0, 0x88(r31)
    lhz r0, 0x12e(r31)
    ori r0, r0, 0x80
    sth r0, 0x12e(r31)
    L_00016E68:
    lhz r0, 0x12e(r31)
    lis r3, lbl_11_rodata_C28@ha
    addi r8, r3, lbl_11_rodata_C28@l
    addi r4, r1, 0x20
    rlwinm r0, r0, 0, 22, 20
    addi r3, r31, 0x80
    sth r0, 0x12e(r31)
    addi r5, r31, 0x40
    lwz r7, 0x0(r8)
    lwz r6, 0x4(r8)
    lwz r0, 0x8(r8)
    stw r7, 0x20(r1)
    stw r6, 0x24(r1)
    stw r0, 0x28(r1)
    bl fn_11_41D64
    clrlwi. r0, r3, 24
    bne L_00016EB8
    lhz r0, 0x12e(r31)
    ori r0, r0, 0x400
    sth r0, 0x12e(r31)
    L_00016EB8:
    lwz r5, 0x1e0(r31)
    cmplwi r5, 0x0
    beq L_00016EFC
    lwz r3, 0x20c(r31)
    cmplwi r3, 0x0
    beq L_00016EE0
    addi r3, r3, 0x38
    addi r4, r31, 0x1e4
    bl fn_800940CC
    b L_00016EEC
    L_00016EE0:
    addi r3, r31, 0x214
    addi r4, r31, 0x1e4
    bl fn_800940CC
    L_00016EEC:
    lis r4, lbl_11_rodata_CC0@ha
    addi r3, r31, 0x1e4
    lfs f1, lbl_11_rodata_CC0@l(r4)
    bl fn_80094654
    L_00016EFC:
    lfs f0, 0x80(r31)
    lis r3, lbl_11_rodata_CC0@ha
    addi r5, r3, lbl_11_rodata_CC0@l
    addi r3, r1, 0x60
    stfs f0, 0x60(r1)
    addi r4, r1, 0xb0
    lfs f0, 0x0(r5)
    li r5, 0x0
    lfs f1, 0x84(r31)
    li r6, 0x20
    stfs f1, 0x64(r1)
    fadds f0, f1, f0
    lfs f1, 0x88(r31)
    stfs f1, 0x68(r1)
    stfs f0, 0x64(r1)
    bl fn_80066520
    fmr f30, f1
    bl fn_80067728
    addi r29, r1, 0xb8
    addi r3, r1, 0x50
    mr r5, r29
    addi r4, r31, 0x90
    bl fn_11_415E8
    lis r4, lbl_80385AFC@ha
    lwz r3, 0x98(r31)
    addi r5, r4, lbl_80385AFC@l
    lwz r4, 0x58(r1)
    lwz r0, 0x0(r5)
    slwi r0, r0, 8
    srawi r0, r0, 8
    addze r5, r0
    bl fn_11_416B8
    stw r3, 0x98(r31)
    lis r3, lbl_80385AFC@ha
    lwz r0, lbl_80385AFC@l(r3)
    lwz r3, 0x90(r31)
    slwi r0, r0, 8
    lwz r4, 0x50(r1)
    srawi r0, r0, 8
    addze r5, r0
    bl fn_11_416B8
    stw r3, 0x90(r31)
    mr r5, r29
    addi r4, r1, 0xc4
    addi r6, r1, 0x18
    lwz r0, 0x90(r31)
    li r7, 0x0
    sth r0, 0x18(r1)
    lwz r0, 0x94(r31)
    sth r0, 0x1a(r1)
    lwz r0, 0x98(r31)
    sth r0, 0x1c(r1)
    lha r3, 0x12c(r31)
    lfs f1, 0x84(r31)
    bl fn_8008DFAC
    lfs f0, 0x84(r31)
    lis r3, lbl_11_rodata_CBC@ha
    lhz r0, 0x12e(r31)
    fsubs f30, f0, f30
    lfs f1, lbl_11_rodata_CBC@l(r3)
    rlwinm r0, r0, 0, 21, 19
    sth r0, 0x12e(r31)
    fcmpo cr0, f30, f1
    bge L_00017124
    lhz r0, 0x12e(r31)
    ori r0, r0, 0x800
    sth r0, 0x12e(r31)
    lfs f0, 0x84(r31)
    fsubs f0, f0, f30
    stfs f0, 0x84(r31)
    stfs f1, 0x1a4(r31)
    lha r0, 0xf4(r31)
    cmpwi r0, 0x21
    beq L_0001702C
    cmpwi r0, 0x22
    bne L_00017124
    L_0001702C:
    lis r4, lbl_11_rodata_C34@ha
    lwzu r9, lbl_11_rodata_C34@l(r4)
    lis r3, lbl_11_rodata_C40@ha
    addi r29, r31, 0x228
    addi r6, r3, lbl_11_rodata_C40@l
    lwz r8, 0x4(r4)
    lwz r7, 0x8(r4)
    addi r3, r31, 0x40
    lwz r5, 0x0(r6)
    lwz r4, 0x4(r6)
    lwz r0, 0x8(r6)
    stw r9, 0x40(r1)
    stw r8, 0x44(r1)
    stw r7, 0x48(r1)
    stw r5, 0x30(r1)
    stw r4, 0x34(r1)
    stw r0, 0x38(r1)
    lhz r0, 0x12e(r31)
    extrwi r0, r0, 1, 20
    xori r28, r0, 0x1
    bl fn_8015D214
    addi r3, r1, 0x40
    mr r4, r3
    bl fn_8015EA1C
    addi r3, r1, 0x30
    mr r4, r3
    bl fn_8015EA1C
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x11c(r1)
    lis r4, lbl_11_rodata_D38@ha
    lis r3, lbl_11_rodata_D50@ha
    lfd f2, lbl_11_rodata_D38@l(r4)
    stw r0, 0x118(r1)
    addi r5, r3, lbl_11_rodata_D50@l
    lfs f0, 0x0(r5)
    lis r3, lbl_11_rodata_CC0@ha
    lfd f1, 0x118(r1)
    addi r4, r3, lbl_11_rodata_CC0@l
    lha r6, 0xb6(r1)
    mr r3, r29
    fsubs f1, f1, f2
    lfs f2, 0x0(r4)
    mr r4, r31
    mr r7, r28
    addi r5, r1, 0x40
    li r8, 0x0
    fmadds f31, f1, f0, f31
    li r9, 0x1
    fmr f1, f31
    bl fn_800CC4C0
    lis r3, lbl_11_rodata_CC0@ha
    fmr f1, f31
    lfs f2, lbl_11_rodata_CC0@l(r3)
    mr r4, r31
    lha r6, 0xb6(r1)
    mr r7, r28
    addi r3, r29, 0xc
    addi r5, r1, 0x30
    li r8, 0x0
    li r9, 0x1
    bl fn_800CC4C0
    L_00017124:
    bl fn_801272A4
    lwz r0, 0x100(r31)
    clrlwi r3, r3, 29
    clrlwi r0, r0, 29
    cmplw r0, r3
    bne L_00017160
    lwz r3, 0x128(r31)
    li r4, 0x3
    bl fn_11_38D38
    lwz r5, 0x1c0(r31)
    addi r3, r31, 0x80
    lwz r6, 0x1c4(r31)
    addi r4, r31, 0x90
    bl fn_11_418AC
    stfs f1, 0x1bc(r31)
    L_00017160:
    lhz r0, 0x12e(r31)
    rlwinm r0, r0, 0, 23, 21
    sth r0, 0x12e(r31)
    lha r0, 0xde(r31)
    cmpwi r0, 0x0
    bgt L_00017294
    lwz r4, 0x90(r31)
    lis r3, lbl_11_rodata_CBC@ha
    lwz r0, 0x1b0(r31)
    lfs f0, lbl_11_rodata_CBC@l(r3)
    add r0, r4, r0
    stw r0, 0x90(r31)
    fcmpo cr0, f30, f0
    lwz r3, 0x94(r31)
    lwz r0, 0x1b4(r31)
    add r0, r3, r0
    stw r0, 0x94(r31)
    lwz r3, 0x98(r31)
    lwz r0, 0x1b8(r31)
    add r0, r3, r0
    stw r0, 0x98(r31)
    cror eq, lt, eq
    beq L_000171C8
    lhz r0, 0x12e(r31)
    rlwinm. r0, r0, 0, 24, 24
    beq L_00017234
    L_000171C8:
    lhz r3, 0x12e(r31)
    rlwinm. r0, r3, 0, 29, 29
    bne L_00017234
    ori r0, r3, 0x4
    sth r0, 0x12e(r31)
    lha r4, 0xf4(r31)
    cmpwi r4, 0x2c
    beq L_000171F0
    cmpwi r4, 0x2d
    bne L_00017214
    L_000171F0:
    lhz r0, 0x12e(r31)
    rlwinm. r0, r0, 0, 25, 25
    beq L_00017214
    lwz r3, 0x10(r31)
    addi r5, r31, 0x80
    addi r6, r31, 0x90
    li r7, 0x1
    bl fn_11_3607C
    b L_00017228
    L_00017214:
    lwz r3, 0x10(r31)
    addi r5, r31, 0x80
    addi r6, r31, 0x90
    li r7, 0x0
    bl fn_11_3607C
    L_00017228:
    lhz r0, 0x6(r31)
    rlwinm r0, r0, 0, 16, 30
    sth r0, 0x6(r31)
    L_00017234:
    lhz r0, 0x12e(r31)
    rlwinm. r0, r0, 0, 29, 29
    beq L_00017318
    lis r3, lbl_11_rodata_CBC@ha
    li r0, 0x0
    addi r4, r3, lbl_11_rodata_CBC@l
    mr r3, r31
    lfs f0, 0x0(r4)
    stfs f0, 0x1a8(r31)
    stfs f0, 0x1a0(r31)
    stw r0, 0x1b8(r31)
    stw r0, 0x1b4(r31)
    stw r0, 0x1b0(r31)
    lwz r4, 0x128(r31)
    bl fn_11_3B74C
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CE84
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    b L_00017318
    L_00017294:
    lwz r4, 0x128(r31)
    mr r3, r31
    bl fn_11_3BD3C
    cmpwi r3, 0x0
    bge L_000172D8
    lwz r4, 0x128(r31)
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
    b L_00017318
    L_000172D8:
    lis r3, lbl_11_rodata_D54@ha
    lfs f1, 0x84(r31)
    lfs f0, lbl_11_rodata_D54@l(r3)
    fcmpo cr0, f1, f0
    bge L_00017318
    lwz r4, 0x128(r31)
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
    L_00017318:
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lfd f31, -0x10(r10)
    psq_l f30, -0x18(r10), 0, 0
    lfd f30, -0x20(r10)
    lwz r31, -0x24(r10)
    lwz r30, -0x28(r10)
    lwz r29, -0x2c(r10)
    lwz r0, 0x4(r10)
    lwz r28, -0x30(r10)
    mtlr r0
    mr r1, r10
    blr
}
