#include "types.h"

extern M2C_UNK lbl_11_rodata_1070;
extern M2C_UNK lbl_11_rodata_1080;
extern M2C_UNK lbl_11_rodata_108C;
extern M2C_UNK lbl_11_rodata_109C;
extern M2C_UNK lbl_11_rodata_10B0;
extern M2C_UNK lbl_11_rodata_10C8;
extern M2C_UNK lbl_11_rodata_10D4;
extern M2C_UNK lbl_11_rodata_10E4;
extern M2C_UNK lbl_11_rodata_10F8;
extern M2C_UNK lbl_11_rodata_10FC;
extern M2C_UNK lbl_11_rodata_1100;
extern M2C_UNK lbl_11_rodata_1104;
extern M2C_UNK lbl_11_rodata_1108;
extern M2C_UNK lbl_11_rodata_110C;
extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_80385B08;
extern void fn_11_3607C(void);
extern void fn_11_3B74C(void);
extern void fn_11_3BD3C(void);
extern void fn_11_3C3DC(void);
extern void fn_11_3D610(void);
extern void fn_11_420F8(void);
extern void fn_80011CCC(void);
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
extern void fn_800940CC(void);
extern void fn_80094654(void);
extern void fn_800FE83C(void);
extern void fn_8015D214(void);
extern void fn_8015D25C(void);
extern void fn_8015D2A4(void);
extern void fn_8015D484(void);
extern void fn_8015D660(void);
extern void fn_8015D840(void);
extern void fn_8015D974(void);
extern void fn_8015E874(void);
extern void fn_8015E8DC(void);
extern void fn_8015EA1C(void);

asm void fn_11_217F4(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x140
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stw r31, -0x14(r12)
    mr r31, r3
    lha r0, 0xde(r3)
    cmpwi r0, 0x0
    ble L_00021848
    lwz r3, 0x11c(r31)
    bl fn_11_3D610
    lfs f1, 0x80(r31)
    mr r4, r3
    lfs f2, 0x84(r31)
    li r3, 0x0
    lfs f3, 0x88(r31)
    bl fn_800FE83C
    L_00021848:
    mr r3, r31
    bl fn_8001FDE0
    lhz r0, 0x122(r31)
    rlwinm. r0, r0, 0, 21, 21
    beq L_0002189C
    lis r3, lbl_11_rodata_108C@ha
    lis r4, lbl_80385B08@ha
    addi r5, r3, lbl_11_rodata_108C@l
    lfs f2, lbl_80385B08@l(r4)
    lfs f3, 0x0(r5)
    lis r3, lbl_11_rodata_1080@ha
    lfs f1, 0x220(r31)
    lfs f0, lbl_11_rodata_1080@l(r3)
    fmadds f1, f3, f2, f1
    stfs f1, 0x220(r31)
    lfs f1, 0x220(r31)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_000218D8
    stfs f0, 0x220(r31)
    b L_000218D8
    L_0002189C:
    lis r3, lbl_11_rodata_10F8@ha
    lis r4, lbl_80385B08@ha
    addi r5, r3, lbl_11_rodata_10F8@l
    lfs f2, lbl_80385B08@l(r4)
    lfs f3, 0x0(r5)
    lis r3, lbl_11_rodata_109C@ha
    lfs f1, 0x220(r31)
    lfs f0, lbl_11_rodata_109C@l(r3)
    fnmsubs f1, f3, f2, f1
    stfs f1, 0x220(r31)
    lfs f1, 0x220(r31)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_000218D8
    stfs f0, 0x220(r31)
    L_000218D8:
    mr r3, r31
    addi r4, r31, 0x1e0
    bl fn_11_3C3DC
    lis r4, lbl_80385B08@ha
    lfs f0, 0x174(r31)
    lfs f3, lbl_80385B08@l(r4)
    lis r3, lbl_11_rodata_10C8@ha
    addi r4, r3, lbl_11_rodata_10C8@l
    lfs f2, 0x144(r31)
    fmuls f0, f0, f3
    lfs f1, 0x0(r4)
    addi r3, r31, 0xd0
    fmuls f0, f3, f0
    fsubs f0, f2, f0
    stfs f0, 0x144(r31)
    lfs f2, 0x84(r31)
    lfs f0, 0x144(r31)
    fadds f0, f2, f0
    stfs f0, 0x84(r31)
    lfs f2, 0x80(r31)
    lfs f0, 0x140(r31)
    fadds f0, f2, f0
    stfs f0, 0x80(r31)
    lfs f2, 0x88(r31)
    lfs f0, 0x148(r31)
    fadds f0, f2, f0
    stfs f0, 0x88(r31)
    bl fn_11_420F8
    lfs f2, 0x80(r31)
    lis r3, lbl_11_rodata_109C@ha
    lfs f1, 0xd0(r31)
    addi r4, r1, 0x60
    lfs f0, lbl_11_rodata_109C@l(r3)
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
    lis r4, lbl_11_rodata_10C8@ha
    addi r3, r1, 0x60
    lfs f1, lbl_11_rodata_10C8@l(r4)
    bl fn_11_420F8
    lfs f1, 0x80(r31)
    lis r3, lbl_11_rodata_10B0@ha
    lfs f0, 0x60(r1)
    lfs f3, lbl_11_rodata_10B0@l(r3)
    fadds f0, f1, f0
    stfs f0, 0x80(r31)
    lfs f1, 0x84(r31)
    lfs f0, 0x64(r1)
    fadds f0, f1, f0
    stfs f0, 0x84(r31)
    lfs f1, 0x88(r31)
    lfs f0, 0x68(r1)
    fadds f0, f1, f0
    stfs f0, 0x88(r31)
    lfs f1, 0x80(r31)
    lfs f2, 0x88(r31)
    bl fn_80067828
    lfs f0, 0x80(r31)
    lis r3, lbl_11_rodata_10D4@ha
    addi r5, r3, lbl_11_rodata_10D4@l
    addi r3, r1, 0x50
    stfs f0, 0x50(r1)
    addi r4, r1, 0xe4
    lfs f0, 0x0(r5)
    li r5, 0x0
    lfs f1, 0x84(r31)
    li r6, 0x20
    stfs f1, 0x54(r1)
    fadds f0, f1, f0
    lfs f1, 0x88(r31)
    stfs f1, 0x58(r1)
    stfs f0, 0x54(r1)
    lfs f1, 0x12c(r31)
    bl fn_80065284
    lis r3, lbl_11_rodata_109C@ha
    lhz r0, 0x122(r31)
    lfs f0, lbl_11_rodata_109C@l(r3)
    rlwinm r0, r0, 0, 25, 23
    fcmpo cr0, f1, f0
    sth r0, 0x122(r31)
    cror eq, gt, eq
    bne L_00021A98
    addi r3, r1, 0x50
    addi r4, r1, 0xec
    bl fn_8015E8DC
    lfs f1, 0x80(r31)
    lfs f0, 0x50(r1)
    fadds f0, f1, f0
    stfs f0, 0x80(r31)
    lfs f1, 0x84(r31)
    lfs f0, 0x54(r1)
    fadds f0, f1, f0
    stfs f0, 0x84(r31)
    lfs f1, 0x88(r31)
    lfs f0, 0x58(r1)
    fadds f0, f1, f0
    stfs f0, 0x88(r31)
    lhz r0, 0x122(r31)
    ori r0, r0, 0x80
    sth r0, 0x122(r31)
    L_00021A98:
    lfs f0, 0x80(r31)
    lis r3, lbl_11_rodata_1080@ha
    addi r5, r3, lbl_11_rodata_1080@l
    addi r3, r1, 0x40
    stfs f0, 0x40(r1)
    addi r4, r1, 0xb0
    lfs f0, 0x0(r5)
    li r5, 0x0
    lfs f1, 0x84(r31)
    li r6, 0x20
    stfs f1, 0x44(r1)
    fadds f0, f1, f0
    lfs f1, 0x88(r31)
    stfs f1, 0x48(r1)
    stfs f0, 0x44(r1)
    bl fn_80066520
    lwz r0, 0x90(r31)
    fmr f31, f1
    addi r4, r1, 0xc4
    addi r5, r1, 0xb8
    sth r0, 0x10(r1)
    addi r6, r1, 0x10
    li r7, 0x0
    lwz r0, 0x94(r31)
    sth r0, 0x12(r1)
    lwz r0, 0x98(r31)
    sth r0, 0x14(r1)
    lha r3, 0x120(r31)
    lfs f1, 0x84(r31)
    bl fn_8008DFAC
    lfs f0, 0x84(r31)
    lis r3, lbl_11_rodata_10C8@ha
    lhz r0, 0x122(r31)
    fsubs f1, f0, f31
    lfs f0, lbl_11_rodata_10C8@l(r3)
    rlwinm r0, r0, 0, 21, 19
    sth r0, 0x122(r31)
    fcmpo cr0, f1, f0
    bge L_00021B5C
    lhz r0, 0x122(r31)
    fsubs f1, f1, f0
    lis r3, lbl_11_rodata_109C@ha
    ori r0, r0, 0x800
    lfs f0, lbl_11_rodata_109C@l(r3)
    sth r0, 0x122(r31)
    lfs f2, 0x84(r31)
    fsubs f1, f2, f1
    stfs f1, 0x84(r31)
    stfs f0, 0x144(r31)
    L_00021B5C:
    bl fn_80067728
    lhz r0, 0x1dc(r31)
    cmplwi r0, 0x0
    beq L_00021C0C
    lis r3, lbl_11_rodata_109C@ha
    lfs f2, 0x158(r31)
    lfs f1, lbl_11_rodata_109C@l(r3)
    fcmpo cr0, f2, f1
    ble L_00021BA4
    lis r3, lbl_80385B08@ha
    lfs f0, lbl_80385B08@l(r3)
    fsubs f0, f2, f0
    stfs f0, 0x158(r31)
    lfs f0, 0x158(r31)
    fcmpo cr0, f0, f1
    bge L_00021C0C
    stfs f1, 0x158(r31)
    b L_00021C0C
    L_00021BA4:
    lwz r0, 0x104(r31)
    cmplwi r0, 0x7
    bne L_00021C0C
    lfs f0, 0x140(r31)
    lis r3, lbl_11_rodata_108C@ha
    addi r5, r3, lbl_11_rodata_108C@l
    addi r3, r1, 0x30
    stfs f0, 0x30(r1)
    mr r4, r3
    lfs f1, 0x0(r5)
    lfs f0, 0x144(r31)
    stfs f0, 0x34(r1)
    lfs f0, 0x148(r31)
    stfs f0, 0x38(r1)
    bl fn_8015E8DC
    addi r3, r31, 0x1b8
    addi r4, r31, 0x80
    addi r5, r1, 0x30
    bl fn_8015E874
    addi r3, r31, 0x1b4
    bl fn_80025494
    cmpwi r3, 0x0
    ble L_00021C0C
    lis r3, lbl_11_rodata_1080@ha
    lfs f0, lbl_11_rodata_1080@l(r3)
    stfs f0, 0x158(r31)
    L_00021C0C:
    lwz r5, 0x180(r31)
    cmplwi r5, 0x0
    beq L_00021C38
    lwz r3, 0x1ac(r31)
    addi r4, r31, 0x184
    addi r3, r3, 0x38
    bl fn_800940CC
    lis r4, lbl_11_rodata_1080@ha
    addi r3, r31, 0x184
    lfs f1, lbl_11_rodata_1080@l(r4)
    bl fn_80094654
    L_00021C38:
    lis r4, lbl_11_rodata_1070@ha
    addi r3, r1, 0x70
    addi r6, r4, lbl_11_rodata_1070@l
    lwz r5, 0x0(r6)
    lwz r4, 0x4(r6)
    lwz r0, 0x8(r6)
    stw r5, 0x20(r1)
    stw r4, 0x24(r1)
    stw r0, 0x28(r1)
    lwz r4, 0x1ac(r31)
    addi r4, r4, 0x1e8
    bl fn_80011CCC
    addi r3, r31, 0x40
    bl fn_8015D214
    addi r3, r1, 0x70
    bl fn_8015D974
    addi r3, r31, 0x230
    addi r4, r1, 0x20
    bl fn_8015EA1C
    lwz r4, 0x1ac(r31)
    addi r3, r1, 0x70
    addi r4, r4, 0x2a8
    bl fn_80011CCC
    addi r3, r31, 0x40
    bl fn_8015D214
    addi r3, r1, 0x70
    bl fn_8015D974
    addi r3, r31, 0x23c
    addi r4, r1, 0x20
    bl fn_8015EA1C
    lwz r4, 0x1ac(r31)
    addi r3, r1, 0x70
    addi r4, r4, 0xf8
    bl fn_80011CCC
    addi r3, r31, 0x40
    bl fn_8015D214
    addi r3, r1, 0x70
    bl fn_8015D974
    li r3, 0x4000
    bl fn_8015D484
    li r3, -0x4000
    bl fn_8015D2A4
    lis r5, lbl_11_rodata_109C@ha
    lis r4, lbl_11_rodata_10FC@ha
    lis r3, lbl_11_rodata_1100@ha
    lfs f1, lbl_11_rodata_109C@l(r5)
    lfs f2, lbl_11_rodata_10FC@l(r4)
    lfs f3, lbl_11_rodata_1100@l(r3)
    bl fn_8015D840
    addi r3, r31, 0x260
    bl fn_8015D25C
    addi r3, r31, 0x40
    bl fn_8015D214
    addi r3, r1, 0x70
    bl fn_8015D974
    li r3, 0x4000
    bl fn_8015D484
    li r3, -0x4600
    bl fn_8015D2A4
    li r3, 0x900
    bl fn_8015D660
    lis r5, lbl_11_rodata_10E4@ha
    lis r4, lbl_11_rodata_10FC@ha
    lis r3, lbl_11_rodata_1104@ha
    lfs f1, lbl_11_rodata_10E4@l(r5)
    lfs f2, lbl_11_rodata_10FC@l(r4)
    lfs f3, lbl_11_rodata_1104@l(r3)
    bl fn_8015D840
    addi r3, r31, 0x2a0
    bl fn_8015D25C
    addi r3, r31, 0x40
    bl fn_8015D214
    addi r3, r1, 0x70
    bl fn_8015D974
    li r3, 0x4000
    bl fn_8015D484
    li r3, -0x4600
    bl fn_8015D2A4
    li r3, -0x900
    bl fn_8015D660
    lis r5, lbl_11_rodata_1108@ha
    lis r4, lbl_11_rodata_10FC@ha
    lis r3, lbl_11_rodata_1104@ha
    lfs f1, lbl_11_rodata_1108@l(r5)
    lfs f2, lbl_11_rodata_10FC@l(r4)
    lfs f3, lbl_11_rodata_1104@l(r3)
    bl fn_8015D840
    addi r3, r31, 0x2e0
    bl fn_8015D25C
    lha r0, 0xde(r31)
    cmpwi r0, 0x0
    bgt L_00021DFC
    lwz r3, 0x10(r31)
    addi r5, r31, 0x80
    lha r4, 0xf4(r31)
    addi r6, r31, 0x90
    li r7, 0x0
    bl fn_11_3607C
    lhz r0, 0x6(r31)
    mr r3, r31
    rlwinm r0, r0, 0, 16, 30
    sth r0, 0x6(r31)
    lwz r4, 0x11c(r31)
    bl fn_11_3B74C
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CE84
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    b L_00021E80
    L_00021DFC:
    lwz r4, 0x11c(r31)
    mr r3, r31
    bl fn_11_3BD3C
    cmpwi r3, 0x0
    bge L_00021E40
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
    b L_00021E80
    L_00021E40:
    lis r3, lbl_11_rodata_110C@ha
    lfs f1, 0x84(r31)
    lfs f0, lbl_11_rodata_110C@l(r3)
    fcmpo cr0, f1, f0
    bge L_00021E80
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
    L_00021E80:
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lwz r0, 0x4(r10)
    lfd f31, -0x10(r10)
    lwz r31, -0x14(r10)
    mtlr r0
    mr r1, r10
    blr
}