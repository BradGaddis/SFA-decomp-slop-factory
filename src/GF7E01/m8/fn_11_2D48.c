#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 jumptable_11_data_90[];
extern u8 lbl_11_rodata_4B8[];
extern u8 lbl_11_rodata_4BC[];
extern u8 lbl_11_rodata_4C0[];
extern u8 lbl_11_rodata_4C4[];
extern u8 lbl_11_rodata_4C8[];
extern u8 lbl_11_rodata_4CC[];
extern u8 lbl_11_rodata_4D0[];
extern u8 lbl_11_rodata_4D4[];
extern u8 lbl_11_rodata_4D8[];
extern u8 lbl_11_rodata_4DC[];
extern u8 lbl_11_rodata_4E0[];
extern u8 lbl_11_rodata_4E4[];
extern u8 lbl_11_rodata_4E8[];
extern u8 lbl_11_rodata_4EC[];
extern u8 lbl_11_rodata_4F0[];
extern u8 lbl_11_rodata_4F4[];
extern u8 lbl_11_rodata_4F8[];
extern u8 lbl_11_rodata_4FC[];
extern u8 lbl_11_rodata_500[];
extern u8 lbl_11_rodata_504[];
extern u8 lbl_11_rodata_508[];
extern u8 lbl_11_rodata_50C[];
extern u8 lbl_11_rodata_510[];
extern u8 lbl_802A2B50[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385AE4[];
extern u8 lbl_80385B08[];
extern void fn_11_14B8(void);
extern void fn_11_3607C(void);
extern void fn_11_3B74C(void);
extern void fn_11_3BD3C(void);
extern void fn_11_3C120(void);
extern void fn_8001F500(void);
extern void fn_8001F520(void);
extern void fn_8001F548(void);
extern void fn_8001F770(void);
extern void fn_8001FDE0(void);
extern void fn_8001FF80(void);
extern void fn_800203E4(void);
extern void fn_80020510(void);
extern void fn_80020650(void);
extern void fn_800208A0(void);
extern void fn_800208FC(void);
extern void fn_8002516C(void);
extern void fn_800261E4(void);
extern void fn_80026DFC(void);
extern void fn_800317AC(void);
extern void fn_8003B208(void);
extern void fn_8003B25C(void);
extern void fn_8003B274(void);
extern void fn_8003CE84(void);
extern void fn_8003CFD0(void);
extern void fn_80045AA8(void);
extern void fn_80061F84(void);
extern void fn_8009145C(void);
extern void fn_800CF3D0(void);
extern void fn_8010B150(void);
extern void fn_8015D1C4(void);
extern void fn_8015D484(void);
extern void fn_8015E8A8(void);
extern void fn_8015E8DC(void);
extern void fn_8015EAE8(void);
extern void fn_8015ECBC(void);
extern void fn_8015EFD0(void);
extern void fn_8015F068(void);
extern void memset(void);

asm void fn_11_2D48(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x100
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
    mr r30, r3
    bl fn_8001FF80
    mr r31, r3
    lwz r4, 0xc(r3)
    cmplwi r4, 0x0
    beq L_00002DAC
    lwz r3, 0x0(r4)
    lwz r0, 0x10(r31)
    cmplw r3, r0
    bne L_00002DAC
    b L_00002DB0
    L_00002DAC:
    li r4, 0x0
    L_00002DB0:
    cmplwi r4, 0x0
    mr r28, r4
    beq L_00002DCC
    lbz r0, 0x4(r4)
    cmplwi r0, 0x6
    beq L_00002DCC
    li r28, 0x0
    L_00002DCC:
    cmplwi r28, 0x0
    bne L_00002E0C
    lis r4, lbl_11_rodata_4B8@ha
    lis r3, lbl_11_rodata_4BC@ha
    addi r5, r4, lbl_11_rodata_4B8@l
    li r0, 0x0
    addi r4, r3, lbl_11_rodata_4BC@l
    sth r0, 0x190(r30)
    lfs f31, 0x0(r5)
    addi r3, r1, 0x50
    lfs f30, 0x0(r4)
    li r4, 0x0
    li r5, 0xc
    bl memset
    li r29, 0x1
    b L_00002ED0
    L_00002E0C:
    addi r3, r1, 0x50
    addi r4, r31, 0x14
    addi r5, r30, 0x80
    bl fn_8015E8A8
    addi r3, r1, 0x50
    mr r4, r3
    bl fn_80020510
    lis r3, lbl_11_rodata_4C4@ha
    fmr f31, f1
    lfs f0, lbl_11_rodata_4C4@l(r3)
    fcmpo cr0, f31, f0
    ble L_00002E4C
    addi r3, r1, 0x50
    addi r4, r30, 0x140
    bl fn_8015ECBC
    b L_00002E54
    L_00002E4C:
    lis r3, lbl_11_rodata_4C0@ha
    lfs f1, lbl_11_rodata_4C0@l(r3)
    L_00002E54:
    lha r0, 0x190(r30)
    fmr f30, f1
    cmpwi r0, 0x2
    beq L_00002ED0
    lis r4, lbl_11_rodata_4C8@ha
    addi r3, r1, 0x40
    addi r5, r4, lbl_11_rodata_4C8@l
    addi r4, r31, 0x20
    lfs f1, 0x0(r5)
    bl fn_8015E8DC
    lfs f1, 0x40(r1)
    addi r3, r1, 0x40
    lfs f0, 0x14(r31)
    addi r4, r30, 0x80
    lfs f2, 0x44(r1)
    fadds f0, f1, f0
    lfs f1, 0x48(r1)
    stfs f0, 0x40(r1)
    lfs f0, 0x18(r31)
    fadds f0, f2, f0
    stfs f0, 0x44(r1)
    lfs f0, 0x1c(r31)
    fadds f0, f1, f0
    stfs f0, 0x48(r1)
    bl fn_80020650
    lis r3, lbl_11_rodata_4CC@ha
    lfs f0, lbl_11_rodata_4CC@l(r3)
    fcmpo cr0, f1, f0
    bge L_00002ED0
    li r0, 0x1
    sth r0, 0x190(r30)
    L_00002ED0:
    cmplwi r28, 0x0
    beq L_00002F08
    lis r3, lbl_11_rodata_4D0@ha
    lfs f1, 0x24(r31)
    lfs f0, lbl_11_rodata_4D0@l(r3)
    fcmpo cr0, f1, f0
    bgt L_00002EFC
    lis r3, lbl_11_rodata_4D4@ha
    lfs f0, lbl_11_rodata_4D4@l(r3)
    fcmpo cr0, f1, f0
    bge L_00002F04
    L_00002EFC:
    li r29, 0x1
    b L_00002F08
    L_00002F04:
    li r29, 0x0
    L_00002F08:
    lfs f0, 0x184(r30)
    li r5, 0x3000
    li r4, 0x200
    li r0, 0x10
    stfs f0, 0x134(r30)
    lis r3, lbl_80385B08@ha
    lfs f0, 0x188(r30)
    stfs f0, 0x138(r30)
    lwz r6, 0x18c(r30)
    sth r6, 0x160(r30)
    stw r5, 0x14c(r30)
    stw r4, 0x150(r30)
    stw r0, 0x154(r30)
    lfs f1, 0x180(r30)
    lfs f0, lbl_80385B08@l(r3)
    fsubs f0, f1, f0
    stfs f0, 0x180(r30)
    lha r0, 0x190(r30)
    cmplwi r0, 0x8
    bgt L_00002F70
    lis r3, jumptable_11_data_90@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_11_data_90@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    L_00002F70:
    lis r3, lbl_11_rodata_4D8@ha
    lfs f1, 0x180(r30)
    lfs f0, lbl_11_rodata_4D8@l(r3)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00003078
    li r3, 0xbb8
    bl fn_800203E4
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xc4(r1)
    lis r4, lbl_11_rodata_510@ha
    lis r3, lbl_11_rodata_4E0@ha
    lfd f2, lbl_11_rodata_510@l(r4)
    stw r0, 0xc0(r1)
    addi r5, r3, lbl_11_rodata_4E0@l
    lis r3, lbl_11_rodata_4DC@ha
    lfs f1, 0x0(r5)
    lfd f0, 0xc0(r1)
    addi r4, r3, lbl_11_rodata_4DC@l
    li r3, 0x1000
    fsubs f2, f0, f2
    lfs f0, 0x0(r4)
    fdivs f1, f2, f1
    fadds f0, f0, f1
    stfs f0, 0x180(r30)
    bl fn_800203E4
    slwi r29, r3, 4
    mr r3, r29
    bl fn_8015EFD0
    lfs f0, 0x20c(r30)
    mr r3, r29
    fmuls f0, f0, f1
    stfs f0, 0x120(r30)
    bl fn_8015F068
    lfs f0, 0x20c(r30)
    li r3, 0x2710
    fmuls f0, f0, f1
    stfs f0, 0x128(r30)
    bl fn_800203E4
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xcc(r1)
    lis r4, lbl_11_rodata_510@ha
    lis r3, lbl_11_rodata_4E4@ha
    lfd f2, lbl_11_rodata_510@l(r4)
    stw r0, 0xc8(r1)
    lfs f1, lbl_11_rodata_4E4@l(r3)
    lfd f0, 0xc8(r1)
    fsubs f2, f0, f2
    lfs f0, 0x210(r30)
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x124(r30)
    lfs f1, 0x120(r30)
    lfs f0, 0x200(r30)
    fadds f0, f1, f0
    stfs f0, 0x120(r30)
    lfs f1, 0x124(r30)
    lfs f0, 0x204(r30)
    fadds f0, f1, f0
    stfs f0, 0x124(r30)
    lfs f1, 0x128(r30)
    lfs f0, 0x208(r30)
    fadds f0, f1, f0
    stfs f0, 0x128(r30)
    L_00003078:
    cmplwi r28, 0x0
    beq L_00003508
    addi r3, r1, 0x30
    addi r4, r31, 0x14
    addi r5, r30, 0x80
    bl fn_8015E8A8
    addi r3, r1, 0x30
    mr r4, r3
    bl fn_80020510
    lfs f0, 0x194(r30)
    fcmpo cr0, f1, f0
    bge L_00003508
    addi r3, r1, 0x30
    addi r4, r30, 0x140
    bl fn_8015ECBC
    lfs f0, 0x198(r30)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00003508
    li r0, 0x3
    sth r0, 0x190(r30)
    b L_00003508
    lis r4, lbl_11_rodata_4C0@ha
    lis r3, lbl_11_rodata_4E8@ha
    lfs f0, lbl_11_rodata_4C0@l(r4)
    li r0, 0x6
    lfs f2, lbl_11_rodata_4E8@l(r3)
    stfs f0, 0x180(r30)
    lfs f1, 0x140(r30)
    lfs f0, 0x80(r30)
    fmadds f0, f2, f1, f0
    stfs f0, 0x120(r30)
    lfs f0, 0x84(r30)
    stfs f0, 0x124(r30)
    lfs f1, 0x140(r30)
    lfs f0, 0x88(r30)
    fmadds f0, f2, f1, f0
    stfs f0, 0x128(r30)
    sth r0, 0x190(r30)
    lis r3, lbl_11_rodata_4D8@ha
    lfs f1, 0x180(r30)
    lfs f0, lbl_11_rodata_4D8@l(r3)
    fcmpo cr0, f1, f0
    ble L_00003508
    li r0, 0x0
    sth r0, 0x190(r30)
    b L_00003508
    lis r3, lbl_11_rodata_4DC@ha
    lfs f0, lbl_11_rodata_4DC@l(r3)
    stfs f0, 0x180(r30)
    lbz r0, 0x215(r30)
    extsb. r0, r0
    beq L_0000318C
    lwz r29, 0x220(r30)
    cmplwi r29, 0x0
    beq L_0000316C
    lwz r3, 0x0(r29)
    lwz r0, 0x224(r30)
    cmplw r3, r0
    bne L_0000316C
    b L_00003170
    L_0000316C:
    li r29, 0x0
    L_00003170:
    cmplwi r29, 0x0
    beq L_0000318C
    li r3, 0x1
    bl fn_800203E4
    mr r4, r3
    mr r3, r29
    bl fn_80045AA8
    L_0000318C:
    li r3, 0x1
    bl fn_800203E4
    cmpwi r3, 0x0
    beq L_000031A8
    lis r3, lbl_11_rodata_4EC@ha
    lfs f0, lbl_11_rodata_4EC@l(r3)
    b L_000031B0
    L_000031A8:
    lis r3, lbl_11_rodata_4F0@ha
    lfs f0, lbl_11_rodata_4F0@l(r3)
    L_000031B0:
    lis r4, lbl_11_rodata_4F4@ha
    stfs f0, 0x1e0(r30)
    lfs f1, lbl_11_rodata_4F4@l(r4)
    lis r3, lbl_11_rodata_4D8@ha
    lfs f0, lbl_11_rodata_4D8@l(r3)
    li r0, 0x2
    stfs f1, 0x1e4(r30)
    stfs f0, 0x1e8(r30)
    sth r0, 0x190(r30)
    li r0, 0x4000
    lis r3, lbl_11_rodata_4D8@ha
    stw r0, 0x14c(r30)
    li r4, 0x400
    li r0, 0x1ae
    lfs f0, lbl_11_rodata_4D8@l(r3)
    stw r4, 0x150(r30)
    sth r0, 0x160(r30)
    lfs f1, 0x180(r30)
    fcmpo cr0, f1, f0
    ble L_0000324C
    bl fn_8015D1C4
    lwz r3, 0x94(r30)
    bl fn_8015D484
    addi r3, r30, 0x120
    addi r4, r30, 0x1e0
    bl fn_8015EAE8
    lfs f1, 0x120(r30)
    lfs f0, 0x80(r30)
    fadds f0, f1, f0
    stfs f0, 0x120(r30)
    lfs f1, 0x124(r30)
    lfs f0, 0x84(r30)
    fadds f0, f1, f0
    stfs f0, 0x124(r30)
    lfs f1, 0x128(r30)
    lfs f0, 0x88(r30)
    fadds f0, f1, f0
    stfs f0, 0x128(r30)
    b L_00003508
    L_0000324C:
    li r0, 0x0
    sth r0, 0x190(r30)
    b L_00003508
    li r0, 0x8
    sth r0, 0x190(r30)
    b L_00003508
    lis r3, lbl_11_rodata_4E8@ha
    lis r4, lbl_11_rodata_4F8@ha
    addi r5, r3, lbl_11_rodata_4E8@l
    lfs f0, lbl_11_rodata_4F8@l(r4)
    lfs f1, 0x0(r5)
    lis r3, lbl_802A2B60@ha
    li r5, 0x4
    li r0, 0x1
    stfs f1, 0x1f0(r30)
    addi r4, r3, lbl_802A2B60@l
    lfs f1, 0x1ec(r30)
    stfs f1, 0x180(r30)
    stfs f0, 0x17c(r30)
    sth r5, 0x190(r30)
    sth r0, 0x23e(r30)
    lbz r3, 0x44(r4)
    addi r0, r3, 0x1
    stb r0, 0x44(r4)
    lis r3, lbl_11_rodata_4F4@ha
    lfs f2, 0x1f0(r30)
    lfs f0, lbl_11_rodata_4F4@l(r3)
    fcmpo cr0, f2, f0
    ble L_000032D8
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_4FC@ha
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_11_rodata_4FC@l(r3)
    fnmsubs f0, f1, f0, f2
    stfs f0, 0x1f0(r30)
    L_000032D8:
    li r0, 0x4000
    lis r3, lbl_11_rodata_4D8@ha
    stw r0, 0x14c(r30)
    li r0, 0x400
    lfs f0, lbl_11_rodata_4D8@l(r3)
    stw r0, 0x150(r30)
    li r0, 0x1ae
    fcmpo cr0, f30, f0
    sth r0, 0x160(r30)
    ble L_00003364
    lfs f0, 0x1f0(r30)
    lis r3, lbl_11_rodata_4F8@ha
    lfs f2, 0x2c(r31)
    fsubs f0, f31, f0
    lfs f1, lbl_11_rodata_4F8@l(r3)
    lfs f3, 0x184(r30)
    fmadds f2, f1, f0, f2
    fcmpo cr0, f2, f3
    ble L_0000332C
    fmr f2, f3
    b L_0000333C
    L_0000332C:
    lfs f0, 0x188(r30)
    fcmpo cr0, f2, f0
    bge L_0000333C
    fmr f2, f0
    L_0000333C:
    lis r3, lbl_11_rodata_4C4@ha
    lfs f1, 0x130(r30)
    lfs f3, lbl_11_rodata_4C4@l(r3)
    li r3, 0x1ae
    bl fn_800317AC
    stfs f1, 0x130(r30)
    lfs f0, 0x130(r30)
    stfs f0, 0x138(r30)
    stfs f0, 0x134(r30)
    b L_00003374
    L_00003364:
    lfs f0, 0x184(r30)
    stfs f0, 0x134(r30)
    lfs f0, 0x188(r30)
    stfs f0, 0x138(r30)
    L_00003374:
    lfs f0, 0x14(r31)
    cmpwi r29, 0x0
    stfs f0, 0x120(r30)
    lfs f0, 0x18(r31)
    stfs f0, 0x124(r30)
    lfs f0, 0x1c(r31)
    stfs f0, 0x128(r30)
    beq L_000033C4
    lwz r3, 0x94(r30)
    lis r0, 0x4330
    stw r0, 0xc8(r1)
    lis r4, lbl_11_rodata_510@ha
    xoris r3, r3, 0x8000
    lfd f1, lbl_11_rodata_510@l(r4)
    stw r3, 0xcc(r1)
    li r0, 0x5
    lfd f0, 0xc8(r1)
    fsubs f0, f0, f1
    stfs f0, 0x124(r30)
    sth r0, 0x190(r30)
    L_000033C4:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_4D8@ha
    lfs f2, 0x218(r30)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_11_rodata_4D8@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x218(r30)
    lfs f1, 0x218(r30)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_000034B4
    addi r3, r1, 0x94
    li r4, 0x0
    li r5, 0x2c
    bl memset
    lis r3, lbl_11_rodata_4C8@ha
    li r0, 0x1
    lfs f0, lbl_11_rodata_4C8@l(r3)
    li r5, 0x100
    stb r0, 0xb4(r1)
    li r4, 0x0
    li r0, 0x5
    addi r3, r1, 0x94
    stw r30, 0x94(r1)
    stfs f0, 0xa4(r1)
    lfs f0, 0x80(r30)
    stfs f0, 0x98(r1)
    lfs f0, 0x84(r30)
    stfs f0, 0x9c(r1)
    lfs f0, 0x88(r30)
    stfs f0, 0xa0(r1)
    stw r5, 0xb8(r1)
    sth r4, 0xbc(r1)
    stb r0, 0xbe(r1)
    bl fn_8002516C
    cmplwi r3, 0x0
    beq L_00003468
    li r3, 0x5
    li r0, 0x1
    sth r3, 0x190(r30)
    sth r0, 0x190(r30)
    L_00003468:
    li r3, 0x1f4
    bl fn_800203E4
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    lis r4, lbl_11_rodata_510@ha
    stw r3, 0xcc(r1)
    addi r5, r4, lbl_11_rodata_510@l
    lis r3, lbl_11_rodata_500@ha
    stw r0, 0xc8(r1)
    addi r4, r3, lbl_11_rodata_500@l
    lfd f2, 0x0(r5)
    lis r3, lbl_11_rodata_4DC@ha
    lfd f0, 0xc8(r1)
    lfs f1, 0x0(r4)
    fsubs f2, f0, f2
    lfs f0, lbl_11_rodata_4DC@l(r3)
    fdivs f1, f2, f1
    fadds f0, f0, f1
    stfs f0, 0x218(r30)
    L_000034B4:
    lis r3, lbl_11_rodata_4FC@ha
    lfs f0, lbl_11_rodata_4FC@l(r3)
    fcmpo cr0, f30, f0
    bge L_000034FC
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_4D8@ha
    lfs f2, 0x17c(r30)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_11_rodata_4D8@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x17c(r30)
    lfs f1, 0x17c(r30)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00003508
    li r0, 0x5
    sth r0, 0x190(r30)
    b L_00003508
    L_000034FC:
    lis r3, lbl_11_rodata_4F8@ha
    lfs f0, lbl_11_rodata_4F8@l(r3)
    stfs f0, 0x17c(r30)
    L_00003508:
    lha r0, 0x190(r30)
    cmpwi r0, 0x4
    beq L_0000353C
    lha r0, 0x23e(r30)
    cmpwi r0, 0x0
    beq L_0000353C
    li r0, 0x0
    lis r3, lbl_802A2B60@ha
    sth r0, 0x23e(r30)
    addi r4, r3, lbl_802A2B60@l
    lbz r3, 0x44(r4)
    subi r0, r3, 0x1
    stb r0, 0x44(r4)
    L_0000353C:
    cmplwi r28, 0x0
    beq L_0000385C
    lbz r3, 0x215(r30)
    extsb. r0, r3
    beq L_00003724
    lha r0, 0x192(r30)
    cmpwi r0, 0x2
    beq L_0000366C
    bge L_00003570
    cmpwi r0, 0x0
    beq L_00003580
    bge L_000035B4
    b L_0000385C
    L_00003570:
    cmpwi r0, 0x4
    beq L_000036FC
    bge L_0000385C
    b L_00003690
    L_00003580:
    extsb. r0, r3
    beq L_000035A0
    lfs f0, 0x1a4(r30)
    fcmpo cr0, f30, f0
    ble L_000035A0
    li r0, 0x2
    sth r0, 0x192(r30)
    b L_0000385C
    L_000035A0:
    li r3, 0x1
    li r0, 0x3
    sth r3, 0x192(r30)
    sth r0, 0x1c0(r30)
    b L_0000385C
    L_000035B4:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_4D8@ha
    lfs f2, 0x19c(r30)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_11_rodata_4D8@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x19c(r30)
    lfs f1, 0x19c(r30)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_0000385C
    lfs f0, 0x1a8(r30)
    fcmpo cr0, f30, f0
    ble L_00003648
    lfs f0, 0x1ac(r30)
    fcmpo cr0, f31, f0
    bge L_00003648
    lha r6, 0xf6(r30)
    mr r3, r30
    mr r5, r28
    addi r4, r30, 0x80
    bl fn_800261E4
    lha r5, 0xf6(r30)
    mr r3, r30
    addi r4, r1, 0x20
    bl fn_800208A0
    lis r3, lbl_11_rodata_4C0@ha
    lha r4, 0xf6(r30)
    addi r5, r3, lbl_11_rodata_4C0@l
    mr r3, r30
    lfs f1, 0x0(r5)
    addi r5, r30, 0x40
    addi r6, r1, 0x20
    li r7, 0x1
    bl fn_800CF3D0
    lfs f0, 0x1a0(r30)
    stfs f0, 0x19c(r30)
    L_00003648:
    lha r3, 0x1c0(r30)
    subi r0, r3, 0x1
    sth r0, 0x1c0(r30)
    lha r0, 0x1c0(r30)
    cmpwi r0, 0x0
    bgt L_0000385C
    li r0, 0x0
    sth r0, 0x192(r30)
    b L_0000385C
    L_0000366C:
    li r0, 0x3
    mr r3, r30
    sth r0, 0x192(r30)
    li r4, 0x0
    bl fn_8001F520
    lis r4, lbl_11_rodata_4D8@ha
    sth r3, 0x23c(r30)
    lfs f0, lbl_11_rodata_4D8@l(r4)
    stfs f0, 0x1bc(r30)
    L_00003690:
    li r0, 0x4
    sth r0, 0x192(r30)
    lfs f0, 0x1b0(r30)
    fcmpo cr0, f30, f0
    ble L_0000385C
    lfs f0, 0x1b4(r30)
    fcmpo cr0, f31, f0
    bge L_0000385C
    lis r3, lbl_80385B08@ha
    lfs f1, 0x1bc(r30)
    lfs f0, lbl_80385B08@l(r3)
    fadds f0, f1, f0
    stfs f0, 0x1bc(r30)
    lfs f1, 0x1bc(r30)
    lfs f0, 0x1b8(r30)
    fcmpo cr0, f1, f0
    ble L_000036F0
    lha r6, 0xfa(r30)
    mr r3, r30
    mr r7, r28
    addi r4, r30, 0x80
    addi r5, r30, 0x140
    bl fn_80026DFC
    b L_0000385C
    L_000036F0:
    li r0, 0x3
    sth r0, 0x192(r30)
    b L_0000385C
    L_000036FC:
    lha r4, 0x23c(r30)
    extsh. r0, r4
    blt L_00003718
    mr r3, r30
    bl fn_8001F500
    li r0, -0x1
    sth r0, 0x23c(r30)
    L_00003718:
    li r0, 0x0
    sth r0, 0x192(r30)
    b L_0000385C
    L_00003724:
    li r3, 0x1
    bl fn_8003B274
    li r3, 0xff
    li r4, 0xff
    li r5, 0xff
    bl fn_8003B208
    li r3, 0x14
    li r4, 0xa
    bl fn_8003B25C
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_4D8@ha
    lfs f2, 0x19c(r30)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_11_rodata_4D8@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x19c(r30)
    lfs f1, 0x19c(r30)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_0000385C
    lis r3, lbl_11_rodata_504@ha
    lfs f0, lbl_11_rodata_504@l(r3)
    fcmpo cr0, f30, f0
    ble L_0000385C
    lis r3, lbl_11_rodata_508@ha
    lfs f0, lbl_11_rodata_508@l(r3)
    fcmpo cr0, f31, f0
    bge L_0000385C
    addi r3, r30, 0x140
    addi r4, r1, 0x50
    bl fn_8015ECBC
    lis r4, lbl_11_rodata_4C0@ha
    lis r3, lbl_11_rodata_4FC@ha
    lfs f0, lbl_11_rodata_4C0@l(r4)
    addi r6, r3, lbl_11_rodata_4FC@l
    lis r5, lbl_11_rodata_500@ha
    lis r4, lbl_11_rodata_4EC@ha
    fsubs f1, f0, f1
    lfs f0, 0x0(r6)
    lis r3, lbl_11_rodata_4D8@ha
    lfs f3, lbl_11_rodata_500@l(r5)
    lfs f2, lbl_11_rodata_4EC@l(r4)
    fmuls f4, f1, f0
    lfs f1, 0x1d0(r30)
    lfs f0, lbl_11_rodata_4D8@l(r3)
    fmadds f2, f3, f4, f2
    fcmpo cr0, f1, f0
    ble L_0000381C
    lis r3, lbl_11_rodata_4F4@ha
    lfs f0, lbl_11_rodata_4F4@l(r3)
    fsubs f0, f2, f0
    fcmpo cr0, f31, f0
    ble L_0000381C
    lha r7, 0xf8(r30)
    mr r3, r30
    mr r6, r28
    addi r4, r30, 0x80
    addi r5, r30, 0x140
    bl fn_11_14B8
    lfs f0, 0x1d0(r30)
    stfs f0, 0x19c(r30)
    b L_0000385C
    L_0000381C:
    lha r6, 0xf6(r30)
    mr r3, r30
    mr r5, r28
    addi r4, r30, 0x80
    bl fn_800261E4
    lis r3, lbl_11_rodata_4C0@ha
    lis r5, lbl_802A2B50@ha
    lfs f1, lbl_11_rodata_4C0@l(r3)
    addi r6, r5, lbl_802A2B50@l
    lha r4, 0xf6(r30)
    mr r3, r30
    addi r5, r30, 0x40
    li r7, 0x1
    bl fn_800CF3D0
    lfs f0, 0x1a0(r30)
    stfs f0, 0x19c(r30)
    L_0000385C:
    addi r4, r30, 0x120
    mr r3, r30
    mr r5, r4
    addi r6, r1, 0x10
    bl fn_800208FC
    mr r3, r30
    bl fn_8001F770
    lbz r0, 0x215(r30)
    extsb. r0, r0
    beq L_000038E0
    lwz r4, 0x220(r30)
    cmplwi r4, 0x0
    beq L_000038A4
    lwz r3, 0x0(r4)
    lwz r0, 0x224(r30)
    cmplw r3, r0
    bne L_000038A4
    b L_000038A8
    L_000038A4:
    li r4, 0x0
    L_000038A8:
    cmplwi r4, 0x0
    beq L_000038E0
    lfs f0, 0x80(r30)
    stfs f0, 0x80(r4)
    lfs f0, 0x84(r30)
    stfs f0, 0x84(r4)
    lfs f0, 0x88(r30)
    stfs f0, 0x88(r4)
    lwz r0, 0x90(r30)
    stw r0, 0x90(r4)
    lwz r0, 0x94(r30)
    stw r0, 0x94(r4)
    lwz r0, 0x98(r30)
    stw r0, 0x98(r4)
    L_000038E0:
    lha r0, 0x190(r30)
    cmpwi r0, 0x2
    beq L_00003950
    lis r3, lbl_80385AE4@ha
    lwz r0, 0x0(r30)
    addi r3, r3, lbl_80385AE4@l
    lwz r3, 0x0(r3)
    clrlwi r0, r0, 30
    clrlwi r3, r3, 30
    cmplw r3, r0
    bne L_00003950
    lis r4, lbl_11_rodata_50C@ha
    lis r3, lbl_11_rodata_4EC@ha
    lfs f1, lbl_11_rodata_50C@l(r4)
    mr r6, r28
    lfs f2, lbl_11_rodata_4EC@l(r3)
    addi r3, r30, 0x80
    addi r4, r30, 0x140
    addi r5, r1, 0x60
    li r7, 0x10
    bl fn_80061F84
    lis r3, lbl_11_rodata_4D8@ha
    lfs f0, lbl_11_rodata_4D8@l(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00003950
    li r0, 0x1
    sth r0, 0x190(r30)
    L_00003950:
    cmplwi r28, 0x0
    beq L_00003974
    lis r3, lbl_11_rodata_50C@ha
    lfs f0, lbl_11_rodata_50C@l(r3)
    fcmpo cr0, f31, f0
    bge L_00003974
    mr r3, r30
    li r4, 0x0
    bl fn_8001F548
    L_00003974:
    lhz r0, 0xe2(r30)
    cmplwi r0, 0x0
    beq L_00003A44
    lis r3, lbl_11_rodata_4FC@ha
    li r0, 0x0
    lfs f0, lbl_11_rodata_4FC@l(r3)
    stfs f0, 0x178(r30)
    sth r0, 0xe2(r30)
    lha r0, 0xde(r30)
    cmpwi r0, 0x0
    bgt L_00003A08
    lha r0, 0x23e(r30)
    cmpwi r0, 0x0
    beq L_000039C0
    lis r3, lbl_802A2B60@ha
    addi r4, r3, lbl_802A2B60@l
    lbz r3, 0x44(r4)
    subi r0, r3, 0x1
    stb r0, 0x44(r4)
    L_000039C0:
    lwz r3, 0x10(r30)
    addi r5, r30, 0x80
    lha r4, 0xf4(r30)
    addi r6, r30, 0x90
    li r7, 0x0
    bl fn_11_3607C
    lwz r4, 0x108(r30)
    mr r3, r30
    bl fn_11_3B74C
    lis r3, lbl_802B2900@ha
    mr r4, r30
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CE84
    lis r3, lbl_802B2900@ha
    mr r4, r30
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    b L_00003AD0
    L_00003A08:
    lis r4, lbl_11_rodata_4C0@ha
    lis r3, lbl_11_rodata_4D8@ha
    addi r5, r4, lbl_11_rodata_4C0@l
    lfs f2, lbl_11_rodata_4D8@l(r3)
    lfs f1, 0x0(r5)
    addi r4, r30, 0x80
    li r3, 0x36
    li r5, 0x0
    li r6, 0x0
    bl fn_8009145C
    lha r0, 0x190(r30)
    cmpwi r0, 0x2
    beq L_00003A44
    li r0, 0x1
    sth r0, 0x190(r30)
    L_00003A44:
    lwz r4, 0x108(r30)
    mr r3, r30
    bl fn_11_3BD3C
    cmpwi r3, 0x0
    bge L_00003AA8
    lha r0, 0x23e(r30)
    cmpwi r0, 0x0
    beq L_00003A78
    lis r3, lbl_802A2B60@ha
    addi r4, r3, lbl_802A2B60@l
    lbz r3, 0x44(r4)
    subi r0, r3, 0x1
    stb r0, 0x44(r4)
    L_00003A78:
    lwz r4, 0x108(r30)
    mr r3, r30
    bl fn_11_3B74C
    lis r3, lbl_802B2900@ha
    mr r4, r30
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CE84
    lis r3, lbl_802B2900@ha
    mr r4, r30
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    b L_00003AD0
    L_00003AA8:
    mr r3, r30
    bl fn_8001FDE0
    lwz r4, 0x108(r30)
    mr r3, r30
    bl fn_11_3C120
    lha r4, 0x21c(r30)
    extsh. r0, r4
    blt L_00003AD0
    addi r3, r30, 0x80
    bl fn_8010B150
    L_00003AD0:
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
