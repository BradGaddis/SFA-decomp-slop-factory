#include "types.h"

extern M2C_UNK jumptable_12_data_50C;
extern M2C_UNK lbl_12_data_500;
extern M2C_UNK lbl_12_rodata_7C0;
extern M2C_UNK lbl_12_rodata_7D0;
extern M2C_UNK lbl_12_rodata_7D4;
extern M2C_UNK lbl_12_rodata_7D8;
extern M2C_UNK lbl_12_rodata_7DC;
extern M2C_UNK lbl_12_rodata_7E0;
extern M2C_UNK lbl_12_rodata_7E4;
extern M2C_UNK lbl_12_rodata_7E8;
extern M2C_UNK lbl_12_rodata_7EC;
extern M2C_UNK lbl_12_rodata_7F0;
extern M2C_UNK lbl_12_rodata_7F4;
extern M2C_UNK lbl_12_rodata_7F8;
extern M2C_UNK lbl_12_rodata_7FC;
extern M2C_UNK lbl_12_rodata_800;
extern M2C_UNK lbl_12_rodata_804;
extern M2C_UNK lbl_12_rodata_808;
extern M2C_UNK lbl_12_rodata_80C;
extern M2C_UNK lbl_12_rodata_810;
extern M2C_UNK lbl_80223CE8;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_80385B08;
extern void fn_12_11F50(void);
extern void fn_12_121B4(void);
extern void fn_12_122CC(void);
extern void fn_12_E7D4(void);
extern void fn_8001295C(void);
extern void fn_800131C4(void);
extern void fn_80015AFC(void);
extern void fn_8001DA20(void);
extern void fn_8001F4C0(void);
extern void fn_8002010C(void);
extern void fn_800315D8(void);
extern void fn_8003CFD0(void);
extern void fn_8003D1D4(void);
extern void fn_80068B94(void);
extern void fn_8008C92C(void);
extern void fn_80091020(void);
extern void fn_800911D4(void);
extern void fn_8009145C(void);
extern void fn_800D2EF8(void);
extern void fn_800D335C(void);
extern void fn_80106FBC(void);
extern void fn_801149B4(void);
extern void fn_80121C0C(void);
extern void fn_8012270C(void);
extern void fn_80123974(void);
extern void fn_801239BC(void);
extern void fn_80123D10(void);
extern void fn_80124060(void);
extern void fn_801243BC(void);
extern void fn_80125C0C(void);
extern void fn_8015E8A8(void);
extern void fn_8015E904(void);
extern void fn_8015ECE4(void);
extern void fn_8015EFD0(void);
extern void fn_8015F068(void);

asm void fn_12_10AB8(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x210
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
    mr r28, r3
    addi r3, r1, 0x140
    bl fn_80106FBC
    lis r3, lbl_12_rodata_7D0@ha
    lbz r0, 0x1f0(r28)
    lfs f0, lbl_12_rodata_7D0@l(r3)
    cmplwi r0, 0x8
    stfs f0, 0x14(r1)
    beq L_00010C1C
    lwz r4, 0x218(r28)
    li r3, 0x0
    li r0, -0x1
    cmplwi r4, 0x0
    beq L_00010B40
    lwz r5, 0x0(r4)
    lwz r4, 0x228(r28)
    cmplw r5, r4
    beq L_00010B40
    stw r3, 0x218(r28)
    stw r0, 0x228(r28)
    L_00010B40:
    lwz r4, 0x21c(r28)
    cmplwi r4, 0x0
    beq L_00010B64
    lwz r5, 0x0(r4)
    lwz r4, 0x22c(r28)
    cmplw r5, r4
    beq L_00010B64
    stw r3, 0x21c(r28)
    stw r0, 0x22c(r28)
    L_00010B64:
    lwz r4, 0x220(r28)
    cmplwi r4, 0x0
    beq L_00010B88
    lwz r5, 0x0(r4)
    lwz r4, 0x230(r28)
    cmplw r5, r4
    beq L_00010B88
    stw r3, 0x220(r28)
    stw r0, 0x230(r28)
    L_00010B88:
    lwz r4, 0x224(r28)
    cmplwi r4, 0x0
    beq L_00010BAC
    lwz r5, 0x0(r4)
    lwz r4, 0x234(r28)
    cmplw r5, r4
    beq L_00010BAC
    stw r3, 0x224(r28)
    stw r0, 0x234(r28)
    L_00010BAC:
    lhz r0, 0x8(r28)
    cmplwi r0, 0x0
    bne L_00010BD4
    lbz r0, 0x1f0(r28)
    cmplwi r0, 0x2
    ble L_00010BD4
    li r3, 0x0
    li r0, 0x4
    stw r3, 0x1f4(r28)
    stb r0, 0x1f0(r28)
    L_00010BD4:
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lbz r0, 0x13c(r3)
    cmplwi r0, 0x1d
    bne L_00010C3C
    lwz r0, 0x1ac(r1)
    cmpwi r0, 0x16
    bgt L_00010C10
    bne L_00010C3C
    lis r3, lbl_12_rodata_7D4@ha
    lfs f1, 0x1b0(r1)
    lfs f0, lbl_12_rodata_7D4@l(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00010C3C
    L_00010C10:
    li r0, 0x8
    stb r0, 0x1f0(r28)
    b L_00010C3C
    L_00010C1C:
    lhz r0, 0x100(r28)
    rlwinm. r0, r0, 0, 23, 23
    bne L_00010C3C
    lis r3, lbl_802B2900@ha
    mr r4, r28
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    b L_00011C94
    L_00010C3C:
    lbz r0, 0x23b(r28)
    extsb r0, r0
    cmpwi r0, 0x4
    blt L_00010C54
    li r0, -0x1
    stb r0, 0x23b(r28)
    L_00010C54:
    addi r3, r28, 0xe8
    bl fn_801243BC
    lbz r0, 0xfe(r28)
    cmpwi r0, 0x1
    bne L_000118E0
    addi r4, r1, 0xb0
    li r3, 0x0
    bl fn_8001DA20
    addi r3, r1, 0xb0
    addi r5, r28, 0x80
    mr r4, r3
    bl fn_8015E8A8
    addi r3, r1, 0xb0
    bl fn_8015ECE4
    lbz r0, 0x1f0(r28)
    cmplwi r0, 0xa
    bgt L_0001182C
    lis r3, jumptable_12_data_50C@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_12_data_50C@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lhz r0, 0x6(r28)
    addi r3, r1, 0x110
    addi r4, r1, 0x58
    li r5, 0x4
    ori r0, r0, 0x2
    sth r0, 0x6(r28)
    lhz r0, 0x100(r28)
    ori r0, r0, 0x1000
    sth r0, 0x100(r28)
    lwz r0, 0x90(r28)
    sth r0, 0x58(r1)
    lwz r0, 0x94(r28)
    sth r0, 0x5a(r1)
    lwz r0, 0x98(r28)
    sth r0, 0x5c(r1)
    bl fn_8001295C
    lis r4, lbl_12_rodata_7D8@ha
    li r3, 0x0
    lfs f0, lbl_12_rodata_7D8@l(r4)
    stfs f0, 0xc0(r1)
    stfs f0, 0xc4(r1)
    bl fn_80068B94
    addi r3, r1, 0xc0
    stfs f1, 0xc8(r1)
    mr r4, r3
    addi r5, r1, 0x110
    bl fn_800131C4
    lfs f1, 0xc0(r1)
    mr r3, r28
    lfs f0, 0x140(r1)
    fadds f0, f1, f0
    stfs f0, 0x80(r28)
    lfs f1, 0xc4(r1)
    lfs f0, 0x144(r1)
    fadds f0, f1, f0
    stfs f0, 0x84(r28)
    lfs f1, 0xc8(r1)
    lfs f0, 0x148(r1)
    fadds f0, f1, f0
    stfs f0, 0x88(r28)
    bl fn_80123D10
    li r0, 0x1
    stb r0, 0x1f0(r28)
    b L_0001182C
    lis r3, lbl_12_rodata_7D0@ha
    lfs f0, lbl_12_rodata_7D0@l(r3)
    fcmpo cr0, f1, f0
    ble L_00010E0C
    lis r4, lbl_12_rodata_7DC@ha
    lis r3, lbl_80385B08@ha
    lfs f0, 0x20c(r28)
    lfs f2, lbl_12_rodata_7DC@l(r4)
    lfs f1, lbl_80385B08@l(r3)
    fmuls f2, f2, f0
    lfs f0, 0x180(r28)
    fmadds f0, f2, f1, f0
    stfs f0, 0x180(r28)
    lfs f0, 0x180(r28)
    lfs f1, 0x20c(r28)
    fcmpo cr0, f0, f1
    ble L_00010DA8
    stfs f1, 0x180(r28)
    L_00010DA8:
    lis r3, lbl_80385B08@ha
    lfs f0, 0x180(r28)
    lfs f2, lbl_80385B08@l(r3)
    lfs f1, 0x110(r28)
    fmuls f2, f0, f2
    fmuls f1, f1, f2
    stfs f1, 0xc0(r1)
    lfs f0, 0x114(r28)
    fmuls f0, f0, f2
    stfs f0, 0xc4(r1)
    lfs f0, 0x118(r28)
    fmuls f0, f0, f2
    stfs f0, 0xc8(r1)
    lfs f0, 0x80(r28)
    fadds f0, f0, f1
    stfs f0, 0x80(r28)
    lfs f1, 0x84(r28)
    lfs f0, 0xc4(r1)
    fadds f0, f1, f0
    stfs f0, 0x84(r28)
    lfs f1, 0x88(r28)
    lfs f0, 0xc8(r1)
    fadds f0, f1, f0
    stfs f0, 0x88(r28)
    b L_0001182C
    L_00010E0C:
    li r0, 0x2
    stb r0, 0x1f0(r28)
    b L_0001182C
    lis r3, lbl_12_rodata_7D8@ha
    lfs f1, 0x180(r28)
    lfs f4, lbl_12_rodata_7D8@l(r3)
    fcmpo cr0, f1, f4
    ble L_00010EC0
    lis r4, lbl_80385B08@ha
    lfsu f3, lbl_80385B08@l(r4)
    lis r3, lbl_12_rodata_7E0@ha
    lfs f0, 0x110(r28)
    fmuls f3, f1, f3
    lfs f2, lbl_12_rodata_7E0@l(r3)
    fmuls f1, f0, f3
    stfs f1, 0xc0(r1)
    lfs f0, 0x114(r28)
    fmuls f0, f0, f3
    stfs f0, 0xc4(r1)
    lfs f0, 0x118(r28)
    fmuls f0, f0, f3
    stfs f0, 0xc8(r1)
    lfs f0, 0x80(r28)
    fadds f0, f0, f1
    stfs f0, 0x80(r28)
    lfs f1, 0x84(r28)
    lfs f0, 0xc4(r1)
    fadds f0, f1, f0
    stfs f0, 0x84(r28)
    lfs f1, 0x88(r28)
    lfs f0, 0xc8(r1)
    fadds f0, f1, f0
    stfs f0, 0x88(r28)
    lfs f0, 0x20c(r28)
    lfs f1, 0x0(r4)
    fmuls f2, f2, f0
    lfs f0, 0x180(r28)
    fnmsubs f0, f2, f1, f0
    stfs f0, 0x180(r28)
    lfs f0, 0x180(r28)
    fcmpo cr0, f0, f4
    cror eq, lt, eq
    bne L_0001182C
    stfs f4, 0x180(r28)
    b L_0001182C
    L_00010EC0:
    lhz r0, 0x100(r28)
    rlwinm. r0, r0, 0, 17, 17
    bne L_0001104C
    li r31, 0x0
    mr r29, r28
    L_00010ED4:
    lwz r0, 0x218(r29)
    cmplwi r0, 0x0
    bne L_0001103C
    lis r3, lbl_802B2900@ha
    mr r4, r28
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x190
    bl fn_8003D1D4
    mr. r30, r3
    beq L_00011024
    li r4, 0x4
    li r5, 0x7e
    bl fn_8002010C
    li r0, 0x100
    lis r4, fn_12_121B4@ha
    lis r3, fn_801239BC@ha
    sth r0, 0xc8(r30)
    addi r0, r3, fn_801239BC@l
    addi r6, r4, fn_12_121B4@l
    lis r3, fn_12_11F50@ha
    stw r0, 0xc4(r30)
    addi r0, r3, fn_12_11F50@l
    li r7, 0x0
    stw r0, 0x20(r30)
    lis r3, 0x1
    subi r5, r3, 0x6f80
    li r0, 0x2
    stw r7, 0x24(r30)
    addi r3, r30, 0x120
    addi r4, r28, 0x260
    stw r6, 0x2c(r30)
    sth r5, 0x100(r30)
    lha r5, 0x24c(r28)
    stb r5, 0x102(r30)
    lha r5, 0x24e(r28)
    stb r5, 0x103(r30)
    lfs f0, 0x250(r28)
    stfs f0, 0x80(r30)
    lfs f0, 0x254(r28)
    stfs f0, 0x84(r30)
    lfs f0, 0x258(r28)
    stfs f0, 0x88(r30)
    lwz r5, 0x260(r28)
    stw r5, 0x90(r30)
    lwz r5, 0x264(r28)
    stw r5, 0x94(r30)
    lwz r5, 0x268(r28)
    stw r5, 0x98(r30)
    stb r0, 0xac(r30)
    lbz r5, 0xac(r30)
    bl fn_80123974
    li r0, 0x8b2
    mr r3, r30
    stw r0, 0xa8(r30)
    li r4, 0x64
    bl fn_8001F4C0
    lis r4, lbl_12_rodata_7D8@ha
    lis r3, lbl_12_rodata_7E4@ha
    addi r5, r4, lbl_12_rodata_7D8@l
    li r0, 0x1
    addi r4, r3, lbl_12_rodata_7E4@l
    sth r0, 0xe4(r30)
    lfs f1, 0x0(r5)
    addi r3, r1, 0x6c
    lfs f0, 0x0(r4)
    mr r4, r3
    stfs f1, 0x6c(r1)
    addi r5, r30, 0x120
    stfs f1, 0x70(r1)
    stfs f0, 0x74(r1)
    bl fn_800131C4
    lfs f0, 0x6c(r1)
    mr r3, r30
    stfs f0, 0x110(r30)
    lfs f0, 0x70(r1)
    stfs f0, 0x114(r30)
    lfs f0, 0x74(r1)
    stfs f0, 0x118(r30)
    stw r28, 0x184(r30)
    lwz r0, 0x0(r28)
    stw r0, 0x188(r30)
    stb r31, 0x150(r30)
    bl fn_12_122CC
    L_00011024:
    stw r30, 0x218(r29)
    lwz r3, 0x218(r29)
    cmplwi r3, 0x0
    beq L_0001103C
    lwz r0, 0x0(r3)
    stw r0, 0x228(r29)
    L_0001103C:
    addi r31, r31, 0x1
    addi r29, r29, 0x4
    cmpwi r31, 0x4
    blt L_00010ED4
    L_0001104C:
    li r0, 0x4
    stb r0, 0x1f0(r28)
    lwz r0, 0x208(r28)
    cmpwi r0, 0x0
    bge L_0001182C
    lis r4, lbl_12_rodata_7E4@ha
    lis r3, lbl_12_rodata_7D8@ha
    lfs f1, lbl_12_rodata_7E4@l(r4)
    mr r6, r28
    lfs f2, lbl_12_rodata_7D8@l(r3)
    addi r4, r28, 0x80
    li r3, 0x26
    li r5, 0x0
    bl fn_800911D4
    stw r3, 0x208(r28)
    b L_0001182C
    lis r4, lbl_80385B08@ha
    lis r3, lbl_12_rodata_7D8@ha
    lfs f2, 0x11c(r28)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_12_rodata_7D8@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x11c(r28)
    lfs f1, 0x11c(r28)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_0001182C
    li r0, 0x4
    stb r0, 0x1f0(r28)
    b L_0001182C
    lwz r3, 0x1f4(r28)
    lis r0, 0x4330
    lis r4, lbl_12_rodata_810@ha
    lis r6, lbl_12_rodata_7E8@ha
    xoris r3, r3, 0x8000
    stw r0, 0x1c0(r1)
    lfd f1, lbl_12_rodata_810@l(r4)
    lis r5, lbl_80385B08@ha
    stw r3, 0x1c4(r1)
    lfs f2, lbl_12_rodata_7E8@l(r6)
    lfd f0, 0x1c0(r1)
    fsubs f0, f0, f1
    lfs f1, lbl_80385B08@l(r5)
    fnmsubs f0, f2, f1, f0
    fctiwz f0, f0
    stfd f0, 0x1c8(r1)
    lwz r0, 0x1cc(r1)
    stw r0, 0x1f4(r28)
    lwz r0, 0x1f4(r28)
    cmpwi r0, 0x0
    bgt L_0001139C
    lhz r0, 0x8(r28)
    cmplwi r0, 0x4
    blt L_00011130
    lhz r0, 0x100(r28)
    rlwinm. r0, r0, 0, 17, 17
    beq L_000112C8
    L_00011130:
    li r0, 0x7
    stb r0, 0x1f0(r28)
    lhz r0, 0x100(r28)
    rlwinm. r0, r0, 0, 17, 17
    bne L_0001139C
    li r31, 0x0
    mr r29, r28
    L_0001114C:
    lwz r0, 0x218(r29)
    cmplwi r0, 0x0
    bne L_000112B4
    lis r3, lbl_802B2900@ha
    mr r4, r28
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x190
    bl fn_8003D1D4
    mr. r30, r3
    beq L_0001129C
    li r4, 0x4
    li r5, 0x7e
    bl fn_8002010C
    li r0, 0x100
    lis r4, fn_12_121B4@ha
    lis r3, fn_801239BC@ha
    sth r0, 0xc8(r30)
    addi r0, r3, fn_801239BC@l
    addi r6, r4, fn_12_121B4@l
    lis r3, fn_12_11F50@ha
    stw r0, 0xc4(r30)
    addi r0, r3, fn_12_11F50@l
    li r7, 0x0
    stw r0, 0x20(r30)
    lis r3, 0x1
    subi r5, r3, 0x6f80
    li r0, 0x2
    stw r7, 0x24(r30)
    addi r3, r30, 0x120
    addi r4, r28, 0x260
    stw r6, 0x2c(r30)
    sth r5, 0x100(r30)
    lha r5, 0x24c(r28)
    stb r5, 0x102(r30)
    lha r5, 0x24e(r28)
    stb r5, 0x103(r30)
    lfs f0, 0x250(r28)
    stfs f0, 0x80(r30)
    lfs f0, 0x254(r28)
    stfs f0, 0x84(r30)
    lfs f0, 0x258(r28)
    stfs f0, 0x88(r30)
    lwz r5, 0x260(r28)
    stw r5, 0x90(r30)
    lwz r5, 0x264(r28)
    stw r5, 0x94(r30)
    lwz r5, 0x268(r28)
    stw r5, 0x98(r30)
    stb r0, 0xac(r30)
    lbz r5, 0xac(r30)
    bl fn_80123974
    li r0, 0x8b2
    mr r3, r30
    stw r0, 0xa8(r30)
    li r4, 0x64
    bl fn_8001F4C0
    lis r4, lbl_12_rodata_7D8@ha
    lis r3, lbl_12_rodata_7E4@ha
    addi r5, r4, lbl_12_rodata_7D8@l
    li r0, 0x1
    addi r4, r3, lbl_12_rodata_7E4@l
    sth r0, 0xe4(r30)
    lfs f1, 0x0(r5)
    addi r3, r1, 0x60
    lfs f0, 0x0(r4)
    mr r4, r3
    stfs f1, 0x60(r1)
    addi r5, r30, 0x120
    stfs f1, 0x64(r1)
    stfs f0, 0x68(r1)
    bl fn_800131C4
    lfs f0, 0x60(r1)
    mr r3, r30
    stfs f0, 0x110(r30)
    lfs f0, 0x64(r1)
    stfs f0, 0x114(r30)
    lfs f0, 0x68(r1)
    stfs f0, 0x118(r30)
    stw r28, 0x184(r30)
    lwz r0, 0x0(r28)
    stw r0, 0x188(r30)
    stb r31, 0x150(r30)
    bl fn_12_122CC
    L_0001129C:
    stw r30, 0x218(r29)
    lwz r3, 0x218(r29)
    cmplwi r3, 0x0
    beq L_000112B4
    lwz r0, 0x0(r3)
    stw r0, 0x228(r29)
    L_000112B4:
    addi r31, r31, 0x1
    addi r29, r29, 0x4
    cmpwi r31, 0x4
    blt L_0001114C
    b L_0001139C
    L_000112C8:
    lwz r3, 0x208(r28)
    cmpwi r3, 0x0
    blt L_000112E8
    lis r4, lbl_12_rodata_7D8@ha
    lfs f1, lbl_12_rodata_7D8@l(r4)
    bl fn_80091020
    li r0, -0x1
    stw r0, 0x208(r28)
    L_000112E8:
    li r3, 0x0
    stw r3, 0x50(r1)
    b L_000112F8
    b L_000112FC
    L_000112F8:
    li r0, -0x1
    L_000112FC:
    lis r3, lbl_12_rodata_7E0@ha
    stw r0, 0x54(r1)
    lfs f1, lbl_12_rodata_7E0@l(r3)
    mr r5, r28
    addi r3, r1, 0x40
    addi r4, r1, 0x50
    li r6, 0xb9
    li r7, 0x0
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lwz r5, 0x50(r1)
    addi r3, r1, 0x38
    lwz r0, 0x54(r1)
    addi r4, r28, 0x40
    stw r5, 0x38(r1)
    stw r0, 0x3c(r1)
    bl fn_800D2EF8
    li r0, 0x5
    lis r3, lbl_12_rodata_7DC@ha
    stb r0, 0x1f0(r28)
    addi r5, r3, lbl_12_rodata_7DC@l
    li r0, 0x0
    lis r4, lbl_12_rodata_7E4@ha
    stb r0, 0x1f1(r28)
    lis r3, lbl_12_rodata_7D8@ha
    lfs f0, 0x0(r5)
    addi r5, r4, lbl_12_rodata_7E4@l
    addi r6, r3, lbl_12_rodata_7D8@l
    li r0, 0x8b3
    stfs f0, 0x11c(r28)
    addi r4, r28, 0x80
    lfs f1, 0x0(r5)
    li r3, 0x80
    stw r0, 0xa8(r28)
    li r5, 0x0
    lfs f2, 0x0(r6)
    li r6, 0x0
    bl fn_8009145C
    L_0001139C:
    lwz r3, 0x1f4(r28)
    lis r0, 0x4330
    lis r6, lbl_12_rodata_810@ha
    lis r7, lbl_12_rodata_7EC@ha
    xoris r5, r3, 0x8000
    stw r0, 0x1c8(r1)
    lfd f1, lbl_12_rodata_810@l(r6)
    lis r4, lbl_12_rodata_7F0@ha
    stw r5, 0x1cc(r1)
    addi r5, r4, lbl_12_rodata_7F0@l
    lfs f3, lbl_12_rodata_7EC@l(r7)
    lis r4, lbl_12_rodata_7F4@ha
    lfd f0, 0x1c8(r1)
    fsubs f2, f0, f1
    lfs f1, 0x0(r5)
    lfs f0, lbl_12_rodata_7F4@l(r4)
    fmuls f2, f3, f2
    fdivs f31, f2, f1
    fmuls f31, f31, f0
    bl fn_8015EFD0
    fmuls f30, f31, f1
    lwz r3, 0x1f4(r28)
    bl fn_8015F068
    fmuls f0, f31, f1
    stfs f30, 0x1fc(r28)
    stfs f0, 0x200(r28)
    stfs f31, 0x204(r28)
    lhz r0, 0x100(r28)
    rlwinm. r0, r0, 0, 17, 17
    bne L_0001182C
    lis r4, lbl_12_data_500@ha
    mr r3, r28
    addi r4, r4, lbl_12_data_500@l
    bl fn_8012270C
    b L_0001182C
    lis r4, lbl_80385B08@ha
    lis r3, lbl_12_rodata_7D8@ha
    lfs f2, 0x11c(r28)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_12_rodata_7D8@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x11c(r28)
    lfs f1, 0x11c(r28)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_0001182C
    li r0, 0x6
    lis r3, lbl_12_rodata_7F8@ha
    stb r0, 0x1f0(r28)
    li r0, 0x0
    lfs f0, lbl_12_rodata_7F8@l(r3)
    stb r0, 0x23c(r28)
    stw r0, 0x1f8(r28)
    stfs f0, 0x11c(r28)
    b L_0001182C
    lhz r0, 0x100(r28)
    lis r3, lbl_12_rodata_7C0@ha
    lfs f0, lbl_12_rodata_7C0@l(r3)
    rlwinm. r0, r0, 0, 17, 17
    stfs f0, 0x14(r1)
    beq L_00011498
    li r0, 0xa
    stb r0, 0x1f0(r28)
    L_00011498:
    lis r3, lbl_12_rodata_7D8@ha
    lfs f1, 0x11c(r28)
    lfs f31, lbl_12_rodata_7D8@l(r3)
    fcmpo cr0, f1, f31
    cror eq, lt, eq
    bne L_00011684
    lbz r0, 0x23c(r28)
    extsb r0, r0
    cmpwi r0, 0x4
    bge L_000115A0
    lwz r3, 0x1f8(r28)
    lis r0, 0x4330
    lis r4, lbl_12_rodata_810@ha
    lis r6, lbl_12_rodata_7F0@ha
    xoris r3, r3, 0x8000
    stw r0, 0x1c8(r1)
    lfd f1, lbl_12_rodata_810@l(r4)
    lis r5, lbl_80385B08@ha
    stw r3, 0x1cc(r1)
    lfs f2, lbl_12_rodata_7F0@l(r6)
    lfd f0, 0x1c8(r1)
    fsubs f0, f0, f1
    lfs f1, lbl_80385B08@l(r5)
    fmadds f0, f2, f1, f0
    fctiwz f0, f0
    stfd f0, 0x1c0(r1)
    lwz r0, 0x1c4(r1)
    stw r0, 0x1f8(r28)
    lbz r0, 0x23c(r28)
    lwz r4, 0x1f8(r28)
    extsb r3, r0
    addi r0, r3, 0x1
    slwi r0, r0, 14
    cmpw r4, r0
    blt L_0001182C
    lwz r0, 0x98(r28)
    li r29, 0x0
    stw r0, 0x10(r1)
    L_00011530:
    lwz r3, 0x10(r1)
    bl fn_8015EFD0
    stfs f1, 0xa0(r1)
    lwz r3, 0x10(r1)
    bl fn_8015F068
    addi r3, r1, 0xa0
    stfs f1, 0xa4(r1)
    mr r4, r3
    stfs f31, 0xa8(r1)
    bl fn_8015E904
    mr r3, r28
    addi r4, r28, 0x80
    addi r5, r1, 0xa0
    li r6, 0x35
    bl fn_80125C0C
    lwz r3, 0x10(r1)
    addi r29, r29, 0x1
    cmpwi r29, 0x8
    addi r0, r3, 0x2000
    stw r0, 0x10(r1)
    blt L_00011530
    lbz r4, 0x23c(r28)
    lis r3, lbl_12_rodata_7F8@ha
    lfs f0, lbl_12_rodata_7F8@l(r3)
    addi r0, r4, 0x1
    stb r0, 0x23c(r28)
    stfs f0, 0x11c(r28)
    b L_0001182C
    L_000115A0:
    li r3, 0x0
    stw r3, 0x48(r1)
    b L_000115B0
    b L_000115B4
    L_000115B0:
    li r0, -0x1
    L_000115B4:
    lis r3, lbl_12_rodata_7E0@ha
    stw r0, 0x4c(r1)
    lfs f1, lbl_12_rodata_7E0@l(r3)
    mr r5, r28
    addi r3, r1, 0x30
    addi r4, r1, 0x48
    li r6, 0xb9
    li r7, 0x0
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lwz r5, 0x48(r1)
    addi r3, r1, 0x28
    lwz r0, 0x4c(r1)
    addi r4, r28, 0x40
    stw r5, 0x28(r1)
    stw r0, 0x2c(r1)
    bl fn_800D2EF8
    li r0, 0x7
    lis r3, lbl_12_rodata_7D8@ha
    stb r0, 0x1f0(r28)
    li r0, 0x1
    lfs f2, lbl_12_rodata_7D8@l(r3)
    li r3, 0x8b1
    stb r0, 0x1f1(r28)
    li r0, 0x4000
    stfs f2, 0x11c(r28)
    stw r3, 0xa8(r28)
    stw r0, 0x1f4(r28)
    lwz r0, 0x208(r28)
    cmpwi r0, 0x0
    bge L_00011658
    lis r3, lbl_12_rodata_7E4@ha
    mr r6, r28
    lfs f1, lbl_12_rodata_7E4@l(r3)
    addi r4, r28, 0x80
    li r3, 0x26
    li r5, 0x0
    bl fn_800911D4
    stw r3, 0x208(r28)
    L_00011658:
    lis r4, lbl_12_rodata_7E4@ha
    lis r3, lbl_12_rodata_7D8@ha
    addi r5, r4, lbl_12_rodata_7E4@l
    lfs f2, lbl_12_rodata_7D8@l(r3)
    lfs f1, 0x0(r5)
    addi r4, r28, 0x80
    li r3, 0x2f
    li r5, 0x0
    li r6, 0x0
    bl fn_8009145C
    b L_0001182C
    L_00011684:
    lis r3, lbl_80385B08@ha
    lfs f0, lbl_80385B08@l(r3)
    fsubs f0, f1, f0
    stfs f0, 0x11c(r28)
    b L_0001182C
    lwz r3, 0x1f4(r28)
    lis r0, 0x4330
    lis r4, lbl_12_rodata_810@ha
    lis r6, lbl_12_rodata_7E8@ha
    xoris r3, r3, 0x8000
    stw r0, 0x1c8(r1)
    lfd f1, lbl_12_rodata_810@l(r4)
    lis r5, lbl_80385B08@ha
    stw r3, 0x1cc(r1)
    lis r3, 0x2
    lfs f2, lbl_12_rodata_7E8@l(r6)
    addi r0, r3, 0x4000
    lfd f0, 0x1c8(r1)
    fsubs f0, f0, f1
    lfs f1, lbl_80385B08@l(r5)
    fmadds f0, f2, f1, f0
    fctiwz f0, f0
    stfd f0, 0x1c0(r1)
    lwz r3, 0x1c4(r1)
    stw r3, 0x1f4(r28)
    lwz r3, 0x1f4(r28)
    cmpw r3, r0
    blt L_00011708
    lis r3, lbl_12_rodata_7FC@ha
    li r0, 0x3
    lfs f0, lbl_12_rodata_7FC@l(r3)
    stfs f0, 0x11c(r28)
    stb r0, 0x1f0(r28)
    L_00011708:
    lwz r3, 0x1f4(r28)
    lis r0, 0x4330
    lis r6, lbl_12_rodata_810@ha
    lis r7, lbl_12_rodata_7EC@ha
    xoris r5, r3, 0x8000
    stw r0, 0x1c8(r1)
    lfd f1, lbl_12_rodata_810@l(r6)
    lis r4, lbl_12_rodata_7F0@ha
    stw r5, 0x1cc(r1)
    addi r5, r4, lbl_12_rodata_7F0@l
    lfs f3, lbl_12_rodata_7EC@l(r7)
    lis r4, lbl_12_rodata_7F4@ha
    lfd f0, 0x1c8(r1)
    fsubs f2, f0, f1
    lfs f1, 0x0(r5)
    lfs f0, lbl_12_rodata_7F4@l(r4)
    fmuls f2, f3, f2
    fdivs f30, f2, f1
    fmuls f30, f30, f0
    bl fn_8015EFD0
    fmuls f31, f30, f1
    lwz r3, 0x1f4(r28)
    bl fn_8015F068
    fmuls f0, f30, f1
    stfs f31, 0x1fc(r28)
    stfs f0, 0x200(r28)
    stfs f30, 0x204(r28)
    lhz r0, 0x100(r28)
    rlwinm. r0, r0, 0, 17, 17
    bne L_0001182C
    lis r4, lbl_12_data_500@ha
    mr r3, r28
    addi r4, r4, lbl_12_data_500@l
    bl fn_8012270C
    b L_0001182C
    lis r4, lbl_12_rodata_7DC@ha
    lis r3, lbl_80385B08@ha
    lfs f0, 0x20c(r28)
    lfs f2, lbl_12_rodata_7DC@l(r4)
    lfs f1, lbl_80385B08@l(r3)
    fmuls f2, f2, f0
    lfs f0, 0x180(r28)
    fmadds f0, f2, f1, f0
    stfs f0, 0x180(r28)
    lfs f0, 0x180(r28)
    lfs f1, 0x20c(r28)
    fcmpo cr0, f0, f1
    ble L_000117CC
    stfs f1, 0x180(r28)
    L_000117CC:
    lis r3, lbl_80385B08@ha
    lfs f0, 0x180(r28)
    lfs f2, lbl_80385B08@l(r3)
    lfs f1, 0x110(r28)
    fmuls f2, f0, f2
    fmuls f1, f1, f2
    stfs f1, 0xc0(r1)
    lfs f0, 0x114(r28)
    fmuls f0, f0, f2
    stfs f0, 0xc4(r1)
    lfs f0, 0x118(r28)
    fmuls f0, f0, f2
    stfs f0, 0xc8(r1)
    lfs f0, 0x80(r28)
    fadds f0, f0, f1
    stfs f0, 0x80(r28)
    lfs f1, 0x84(r28)
    lfs f0, 0xc4(r1)
    fadds f0, f1, f0
    stfs f0, 0x84(r28)
    lfs f1, 0x88(r28)
    lfs f0, 0xc8(r1)
    fadds f0, f1, f0
    stfs f0, 0x88(r28)
    L_0001182C:
    lbz r0, 0x1f0(r28)
    cmplwi r0, 0x3
    ble L_000118E0
    cmplwi r0, 0x8
    bge L_000118E0
    lwz r0, 0x90(r28)
    addi r3, r1, 0x110
    addi r4, r1, 0x58
    li r5, 0x4
    sth r0, 0x58(r1)
    lwz r0, 0x94(r28)
    sth r0, 0x5a(r1)
    lwz r0, 0x98(r28)
    sth r0, 0x5c(r1)
    bl fn_8001295C
    lis r3, lbl_12_rodata_7D8@ha
    lfs f0, 0x14(r1)
    addi r4, r3, lbl_12_rodata_7D8@l
    addi r3, r1, 0xc0
    lfs f1, 0x0(r4)
    mr r4, r3
    stfs f0, 0xc8(r1)
    addi r5, r1, 0x110
    stfs f1, 0xc0(r1)
    stfs f1, 0xc4(r1)
    bl fn_800131C4
    lfs f1, 0xc0(r1)
    lis r3, lbl_12_rodata_800@ha
    lfs f0, 0x140(r1)
    addi r5, r3, lbl_12_rodata_800@l
    lfs f3, 0xc4(r1)
    addi r3, r28, 0x80
    lfs f2, 0x144(r1)
    fadds f4, f1, f0
    lfs f1, 0xc8(r1)
    addi r4, r1, 0x90
    lfs f0, 0x148(r1)
    fadds f2, f3, f2
    stfs f4, 0x90(r1)
    fadds f0, f1, f0
    lfs f1, 0x0(r5)
    stfs f2, 0x94(r1)
    li r5, 0x96
    stfs f0, 0x98(r1)
    bl fn_800315D8
    L_000118E0:
    lbz r0, 0x1f0(r28)
    cmplwi r0, 0x8
    beq L_000118FC
    lwz r0, 0x168(r1)
    neg r0, r0
    stw r0, 0x98(r28)
    b L_00011944
    L_000118FC:
    lwz r3, 0x98(r28)
    lis r0, 0x4330
    lis r4, lbl_12_rodata_810@ha
    lis r6, lbl_12_rodata_7F0@ha
    xoris r3, r3, 0x8000
    stw r0, 0x1c8(r1)
    lfd f1, lbl_12_rodata_810@l(r4)
    lis r5, lbl_80385B08@ha
    stw r3, 0x1cc(r1)
    lfs f2, lbl_12_rodata_7F0@l(r6)
    lfd f0, 0x1c8(r1)
    fsubs f0, f0, f1
    lfs f1, lbl_80385B08@l(r5)
    fnmsubs f0, f2, f1, f0
    fctiwz f0, f0
    stfd f0, 0x1c0(r1)
    lwz r0, 0x1c4(r1)
    stw r0, 0x98(r28)
    L_00011944:
    lis r4, lbl_80223CE8@ha
    mr r3, r28
    addi r5, r4, lbl_80223CE8@l
    addi r4, r28, 0x80
    lfs f1, 0xfb8(r5)
    li r5, 0x40
    bl fn_80124060
    mr r7, r28
    addi r3, r28, 0x80
    addi r4, r28, 0x1a0
    addi r5, r28, 0x1b8
    addi r6, r28, 0x190
    li r8, 0x6
    li r9, 0x0
    bl fn_8008C92C
    lhz r3, 0x100(r28)
    rlwinm. r0, r3, 0, 17, 17
    beq L_00011C8C
    rlwinm. r0, r3, 0, 18, 18
    beq L_00011C78
    lhz r0, 0x8(r28)
    cmplwi r0, 0x0
    beq L_00011BA0
    lis r3, lbl_12_rodata_7DC@ha
    lfs f1, 0x210(r28)
    lfs f0, lbl_12_rodata_7DC@l(r3)
    fcmpo cr0, f1, f0
    bge L_000119C8
    lis r3, lbl_80385B08@ha
    lfs f0, lbl_80385B08@l(r3)
    fadds f0, f1, f0
    stfs f0, 0x210(r28)
    b L_00011A24
    L_000119C8:
    lha r0, 0x238(r28)
    slwi r0, r0, 2
    add r4, r28, r0
    lwz r5, 0x218(r4)
    cmplwi r5, 0x0
    beq L_00011A18
    lwz r3, 0x0(r5)
    lwz r0, 0x228(r4)
    cmplw r3, r0
    bne L_00011A18
    lhz r3, 0x100(r5)
    rlwinm. r0, r3, 0, 17, 17
    bne L_00011A0C
    ori r3, r3, 0x6000
    li r0, 0x0
    sth r3, 0x100(r5)
    stb r0, 0x23b(r28)
    L_00011A0C:
    lis r3, lbl_12_rodata_7D8@ha
    lfs f0, lbl_12_rodata_7D8@l(r3)
    stfs f0, 0x210(r28)
    L_00011A18:
    lha r3, 0x238(r28)
    addi r0, r3, 0x1
    sth r0, 0x238(r28)
    L_00011A24:
    lis r3, lbl_12_rodata_804@ha
    lfs f1, 0x214(r28)
    lfs f0, lbl_12_rodata_804@l(r3)
    fcmpo cr0, f1, f0
    ble L_00011B8C
    lfs f0, 0x80(r28)
    li r3, 0x1
    stfs f0, 0x78(r1)
    lfs f0, 0x84(r28)
    stfs f0, 0x7c(r1)
    lfs f0, 0x88(r28)
    stfs f0, 0x80(r1)
    bl fn_80015AFC
    subi r3, r3, 0x7f
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    lis r4, lbl_12_rodata_810@ha
    stw r3, 0x1cc(r1)
    lis r3, lbl_12_rodata_808@ha
    lfs f1, lbl_12_rodata_808@l(r3)
    li r3, 0x1
    stw r0, 0x1c8(r1)
    lfd f3, lbl_12_rodata_810@l(r4)
    lfd f2, 0x1c8(r1)
    lfs f0, 0x78(r1)
    fsubs f2, f2, f3
    fmadds f0, f1, f2, f0
    stfs f0, 0x78(r1)
    bl fn_80015AFC
    subi r3, r3, 0x7f
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    lis r4, lbl_12_rodata_810@ha
    stw r3, 0x1c4(r1)
    lis r3, lbl_12_rodata_7F4@ha
    lfs f1, lbl_12_rodata_7F4@l(r3)
    li r3, 0x1
    stw r0, 0x1c0(r1)
    lfd f3, lbl_12_rodata_810@l(r4)
    lfd f2, 0x1c0(r1)
    lfs f0, 0x7c(r1)
    fsubs f2, f2, f3
    fmadds f0, f1, f2, f0
    stfs f0, 0x7c(r1)
    bl fn_80015AFC
    subi r3, r3, 0x7f
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    lis r4, lbl_12_rodata_810@ha
    stw r3, 0x1d4(r1)
    addi r6, r4, lbl_12_rodata_810@l
    lfd f1, 0x0(r6)
    lis r3, lbl_12_rodata_80C@ha
    stw r0, 0x1d0(r1)
    addi r5, r3, lbl_12_rodata_80C@l
    lfs f3, 0x0(r5)
    lis r3, lbl_12_rodata_7D8@ha
    lfd f0, 0x1d0(r1)
    lis r4, lbl_12_rodata_7E4@ha
    lfs f2, lbl_12_rodata_7D8@l(r3)
    li r3, 0x38
    fsubs f4, f0, f1
    lfs f0, 0x80(r1)
    lfs f1, lbl_12_rodata_7E4@l(r4)
    addi r4, r1, 0x78
    li r5, 0x0
    li r6, 0x0
    fmadds f0, f3, f4, f0
    stfs f0, 0x80(r1)
    bl fn_8009145C
    lis r4, lbl_12_rodata_7FC@ha
    addi r3, r1, 0x20
    lfs f1, lbl_12_rodata_7FC@l(r4)
    addi r7, r1, 0x78
    li r4, 0x0
    li r5, 0x0
    li r6, 0x234
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lis r4, lbl_12_rodata_7D8@ha
    addi r3, r1, 0x78
    addi r5, r4, lbl_12_rodata_7D8@l
    addi r4, r28, 0x110
    lfs f0, 0x0(r5)
    li r5, 0x2
    stfs f0, 0x214(r28)
    bl fn_80121C0C
    b L_00011C94
    L_00011B8C:
    lis r3, lbl_12_rodata_7E4@ha
    lfs f0, lbl_12_rodata_7E4@l(r3)
    fadds f0, f1, f0
    stfs f0, 0x214(r28)
    b L_00011C94
    L_00011BA0:
    lis r4, lbl_12_rodata_7E4@ha
    lis r3, lbl_12_rodata_7D8@ha
    addi r5, r4, lbl_12_rodata_7E4@l
    lfs f2, lbl_12_rodata_7D8@l(r3)
    lfs f1, 0x0(r5)
    addi r4, r28, 0x80
    li r3, 0x3a
    li r5, 0x0
    li r6, 0x0
    bl fn_8009145C
    lis r4, lbl_12_rodata_7E0@ha
    addi r3, r1, 0x18
    lfs f1, lbl_12_rodata_7E0@l(r4)
    addi r7, r28, 0x80
    li r4, 0x0
    li r5, 0x0
    li r6, 0x231
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lhz r0, 0x100(r28)
    addi r3, r28, 0x80
    addi r4, r28, 0x110
    li r5, 0x2
    rlwinm r0, r0, 0, 19, 17
    sth r0, 0x100(r28)
    bl fn_80121C0C
    lbz r0, 0x23b(r28)
    extsb. r0, r0
    bge L_00011C6C
    lis r3, lbl_12_rodata_7D8@ha
    li r5, 0x0
    addi r4, r3, lbl_12_rodata_7D8@l
    lwz r3, 0x1ac(r1)
    lfs f0, 0x0(r4)
    li r0, 0x5
    stw r5, 0xf0(r1)
    addi r4, r1, 0xd0
    stfs f0, 0xe0(r1)
    stfs f0, 0xe4(r1)
    stfs f0, 0xe8(r1)
    stw r5, 0xf4(r1)
    stw r5, 0xf8(r1)
    sth r3, 0xfc(r1)
    sth r0, 0xdc(r1)
    lwz r3, 0x10(r28)
    bl fn_12_E7D4
    li r3, 0xb
    bl fn_801149B4
    b L_00011C94
    L_00011C6C:
    li r3, 0xc
    bl fn_801149B4
    b L_00011C94
    L_00011C78:
    lis r3, lbl_802B2900@ha
    mr r4, r28
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    b L_00011C94
    L_00011C8C:
    li r0, 0x0
    stb r0, 0x23b(r28)
    L_00011C94:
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