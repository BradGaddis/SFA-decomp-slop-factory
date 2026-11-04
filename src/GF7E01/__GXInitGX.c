#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 s10y_d_268_8038AA50[];
extern u8 s10y_d_GXData[];
extern u8 s10y_d_fn_801552A0[];
extern u8 s10y_d_fn_8015539C[];
extern u8 s10y_d_lbl_80269FC0[];
extern u8 s10y_d_lbl_8026A360[];
extern u8 s10y_d_lbl_8026A450[];
extern u8 s10y_d_lbl_8026A48C[];
extern u8 s10y_d_lbl_8026A504[];
extern u8 s10y_d_lbl_8038AA54[];
extern u8 s10y_d_lbl_8038AA58[];
extern u8 s10y_d_lbl_8038AA5C[];
extern u8 s10y_d_lbl_8038AA60[];
extern u8 s10y_d_lbl_8038AA64[];
extern u8 s10y_d_lbl_8038AA68[];
extern void GXClearGPMetric(void);
extern void GXLoadNrmMtxImm(void);
extern void GXLoadPosMtxImm(void);
extern void GXSetClipMode(void);
extern void GXSetCurrentMtx(void);
extern void GXSetDstAlpha(void);
extern void GXSetFieldMask(void);
extern void GXSetFogRangeAdj(void);
extern void GXSetNumTevStages(void);
extern void GXSetScissor(void);
extern void GXSetTevSwapMode(void);
extern void GXSetViewport(void);
extern void GXSetZCompLoc(void);
extern void VIGetTvFormat(void);
extern void fn_801571C0(void);
extern void fn_80157454(void);
extern void fn_8015775C(void);
extern void fn_801577A0(void);
extern void fn_801577B0(void);
extern void fn_80157A30(void);
extern void fn_80157FE8(void);
extern void fn_80157FFC(void);
extern void fn_8015801C(void);
extern void fn_80158034(void);
extern void fn_80158098(void);
extern void fn_801580B0(void);
extern void fn_801580D4(void);
extern void fn_801580EC(void);
extern void fn_80158530(void);
extern void fn_80158570(void);
extern void fn_801585B0(void);
extern void fn_801585F8(void);
extern void fn_80158620(void);
extern void fn_801587BC(void);
extern void fn_801588B4(void);
extern void fn_80158A18(void);
extern void fn_80158A3C(void);
extern void fn_80158CCC(void);
extern void fn_80158D98(void);
extern void fn_80158E10(void);
extern void fn_80159018(void);
extern void fn_80159320(void);
extern void fn_8015966C(void);
extern void fn_80159754(void);
extern void fn_8015983C(void);
extern void fn_80159878(void);
extern void fn_80159B4C(void);
extern void fn_8015A098(void);
extern void fn_8015A218(void);
extern void fn_8015A260(void);
extern void fn_8015A274(void);
extern void fn_8015AABC(void);
extern void fn_8015ACEC(void);
extern void fn_8015AD10(void);
extern void fn_8015ADB0(void);
extern void fn_8015AFF4(void);
extern void fn_8015B050(void);
extern void fn_8015B0F4(void);
extern void fn_8015B174(void);
extern void fn_8015B1B8(void);
extern void fn_8015B244(void);
extern void fn_8015B408(void);
extern void fn_8015B8F0(void);
extern void fn_8015B944(void);
extern void fn_8015B970(void);
extern void fn_8015B99C(void);
extern void fn_8015BA04(void);
extern void fn_8015BAD8(void);
extern void fn_8015BB78(void);
extern void fn_8015BD04(void);
extern void fn_8015BE64(void);
extern void fn_8015C0C0(void);
extern void fn_8015C1AC(void);

asm void __GXInitGX(void) {
    nofralloc
    mflr r0
    stw r0, 0x4(r1)
    stwu r1, -0xa0(r1)
    stw r31, 0x9c(r1)
    stw r30, 0x98(r1)
    stw r29, 0x94(r1)
    lwz r4, s10y_d_lbl_8038AA54@l(r0)
    lis r5, s10y_d_lbl_80269FC0@ha
    lwz r3, s10y_d_lbl_8038AA58@l(r0)
    addi r31, r5, s10y_d_lbl_80269FC0@l
    lwz r0, s10y_d_lbl_8038AA5C@l(r0)
    stw r4, 0x28(r1)
    stw r3, 0x24(r1)
    stw r0, 0x20(r1)
    bl VIGetTvFormat
    cmpwi r3, 0x2
    beq L_80155D88
    bge L_80155D4C
    cmpwi r3, 0x0
    beq L_80155D58
    bge L_80155D68
    b L_80155D98
    L_80155D4C:
    cmpwi r3, 0x5
    beq L_80155D78
    b L_80155D98
    L_80155D58:
    lis r3, s10y_d_lbl_8026A360@ha
    addi r0, r3, s10y_d_lbl_8026A360@l
    mr r30, r0
    b L_80155DA4
    L_80155D68:
    lis r3, s10y_d_lbl_8026A48C@ha
    addi r0, r3, s10y_d_lbl_8026A48C@l
    mr r30, r0
    b L_80155DA4
    L_80155D78:
    lis r3, s10y_d_lbl_8026A504@ha
    addi r0, r3, s10y_d_lbl_8026A504@l
    mr r30, r0
    b L_80155DA4
    L_80155D88:
    lis r3, s10y_d_lbl_8026A450@ha
    addi r0, r3, s10y_d_lbl_8026A450@l
    mr r30, r0
    b L_80155DA4
    L_80155D98:
    lis r3, s10y_d_lbl_8026A360@ha
    addi r0, r3, s10y_d_lbl_8026A360@l
    mr r30, r0
    L_80155DA4:
    lwz r0, 0x28(r1)
    lis r4, 0x100
    addi r3, r1, 0x1c
    stw r0, 0x1c(r1)
    subi r4, r4, 0x1
    bl fn_80158D98
    li r3, 0x0
    li r4, 0x1
    li r5, 0x4
    li r6, 0x3c
    li r7, 0x0
    li r8, 0x7d
    bl fn_801577B0
    li r3, 0x1
    li r4, 0x1
    li r5, 0x5
    li r6, 0x3c
    li r7, 0x0
    li r8, 0x7d
    bl fn_801577B0
    li r3, 0x2
    li r4, 0x1
    li r5, 0x6
    li r6, 0x3c
    li r7, 0x0
    li r8, 0x7d
    bl fn_801577B0
    li r3, 0x3
    li r4, 0x1
    li r5, 0x7
    li r6, 0x3c
    li r7, 0x0
    li r8, 0x7d
    bl fn_801577B0
    li r3, 0x4
    li r4, 0x1
    li r5, 0x8
    li r6, 0x3c
    li r7, 0x0
    li r8, 0x7d
    bl fn_801577B0
    li r3, 0x5
    li r4, 0x1
    li r5, 0x9
    li r6, 0x3c
    li r7, 0x0
    li r8, 0x7d
    bl fn_801577B0
    li r3, 0x6
    li r4, 0x1
    li r5, 0xa
    li r6, 0x3c
    li r7, 0x0
    li r8, 0x7d
    bl fn_801577B0
    li r3, 0x7
    li r4, 0x1
    li r5, 0xb
    li r6, 0x3c
    li r7, 0x0
    li r8, 0x7d
    bl fn_801577B0
    li r3, 0x1
    bl fn_80157A30
    bl fn_801571C0
    bl fn_801577A0
    li r29, 0x9
    b L_80155EB4
    L_80155EB4:
    b L_80155EB8
    L_80155EB8:
    b L_80155EBC
    L_80155EBC:
    lwz r4, s10y_d_GXData@l(r0)
    mr r3, r29
    li r5, 0x0
    bl fn_8015775C
    addi r29, r29, 0x1
    cmplwi r29, 0x18
    ble L_80155EBC
    li r29, 0x0
    b L_80155EE0
    L_80155EE0:
    b L_80155EE4
    L_80155EE4:
    b L_80155EE8
    L_80155EE8:
    mr r3, r29
    addi r4, r31, 0x80
    bl fn_80157454
    addi r29, r29, 0x1
    cmplwi r29, 0x8
    blt L_80155EE8
    li r3, 0x6
    li r4, 0x0
    bl fn_80158530
    li r3, 0x6
    li r4, 0x0
    bl fn_80158570
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl fn_801585B0
    li r3, 0x1
    li r4, 0x0
    li r5, 0x0
    bl fn_801585B0
    li r3, 0x2
    li r4, 0x0
    li r5, 0x0
    bl fn_801585B0
    li r3, 0x3
    li r4, 0x0
    li r5, 0x0
    bl fn_801585B0
    li r3, 0x4
    li r4, 0x0
    li r5, 0x0
    bl fn_801585B0
    li r3, 0x5
    li r4, 0x0
    li r5, 0x0
    bl fn_801585B0
    li r3, 0x6
    li r4, 0x0
    li r5, 0x0
    bl fn_801585B0
    li r3, 0x7
    li r4, 0x0
    li r5, 0x0
    bl fn_801585B0
    lfs f1, s10y_d_lbl_8038AA60@l(r0)
    addi r3, r1, 0x2c
    lfs f0, s10y_d_268_8038AA50@l(r0)
    li r4, 0x0
    stfs f1, 0x2c(r1)
    stfs f0, 0x30(r1)
    stfs f0, 0x34(r1)
    stfs f0, 0x38(r1)
    stfs f0, 0x3c(r1)
    stfs f1, 0x40(r1)
    stfs f0, 0x44(r1)
    stfs f0, 0x48(r1)
    stfs f0, 0x4c(r1)
    stfs f0, 0x50(r1)
    stfs f1, 0x54(r1)
    stfs f0, 0x58(r1)
    bl GXLoadPosMtxImm
    addi r3, r1, 0x2c
    li r4, 0x0
    bl GXLoadNrmMtxImm
    li r3, 0x0
    bl GXSetCurrentMtx
    addi r3, r1, 0x2c
    li r4, 0x3c
    li r5, 0x0
    bl fn_8015BE64
    addi r3, r1, 0x2c
    li r4, 0x7d
    li r5, 0x0
    bl fn_8015BE64
    lhz r4, 0x4(r30)
    lis r3, 0x4330
    lhz r0, 0x8(r30)
    stw r4, 0x8c(r1)
    lfs f1, s10y_d_268_8038AA50@l(r0)
    stw r0, 0x84(r1)
    lfd f4, s10y_d_lbl_8038AA68@l(r0)
    fmr f2, f1
    stw r3, 0x88(r1)
    fmr f5, f1
    lfs f6, s10y_d_lbl_8038AA60@l(r0)
    stw r3, 0x80(r1)
    lfd f3, 0x88(r1)
    lfd f0, 0x80(r1)
    fsubs f3, f3, f4
    fsubs f4, f0, f4
    bl GXSetViewport
    addi r3, r31, 0x150
    bl fn_8015BD04
    li r3, 0x0
    bl fn_80158620
    li r3, 0x2
    bl fn_801585F8
    li r3, 0x0
    bl GXSetClipMode
    lhz r5, 0x4(r30)
    li r3, 0x0
    lhz r6, 0x6(r30)
    li r4, 0x0
    bl GXSetScissor
    li r3, 0x0
    li r4, 0x0
    bl fn_8015C0C0
    li r3, 0x0
    bl fn_8015983C
    li r3, 0x4
    li r4, 0x0
    li r5, 0x0
    li r6, 0x1
    li r7, 0x0
    li r8, 0x0
    li r9, 0x2
    bl fn_80159878
    lwz r0, 0x24(r1)
    addi r4, r1, 0x18
    li r3, 0x4
    stw r0, 0x18(r1)
    bl fn_8015966C
    lwz r0, 0x20(r1)
    addi r4, r1, 0x14
    li r3, 0x4
    stw r0, 0x14(r1)
    bl fn_80159754
    li r3, 0x5
    li r4, 0x0
    li r5, 0x0
    li r6, 0x1
    li r7, 0x0
    li r8, 0x0
    li r9, 0x2
    bl fn_80159878
    lwz r0, 0x24(r1)
    addi r4, r1, 0x10
    li r3, 0x5
    stw r0, 0x10(r1)
    bl fn_8015966C
    lwz r0, 0x20(r1)
    addi r4, r1, 0xc
    li r3, 0x5
    stw r0, 0xc(r1)
    bl fn_80159754
    bl fn_8015A218
    lis r3, s10y_d_fn_801552A0@ha
    addi r3, r3, s10y_d_fn_801552A0@l
    bl fn_8015A260
    lis r3, s10y_d_fn_8015539C@ha
    addi r3, r3, s10y_d_fn_8015539C@l
    bl fn_8015A274
    addi r3, r1, 0x5c
    addi r4, r31, 0x60
    li r5, 0x4
    li r6, 0x4
    li r7, 0x3
    li r8, 0x0
    li r9, 0x0
    li r10, 0x0
    bl fn_80159B4C
    addi r3, r1, 0x5c
    li r4, 0x0
    bl fn_8015A098
    addi r3, r1, 0x5c
    li r4, 0x1
    bl fn_8015A098
    addi r3, r1, 0x5c
    li r4, 0x2
    bl fn_8015A098
    addi r3, r1, 0x5c
    li r4, 0x3
    bl fn_8015A098
    addi r3, r1, 0x5c
    li r4, 0x4
    bl fn_8015A098
    addi r3, r1, 0x5c
    li r4, 0x5
    bl fn_8015A098
    addi r3, r1, 0x5c
    li r4, 0x6
    bl fn_8015A098
    addi r3, r1, 0x5c
    li r4, 0x7
    bl fn_8015A098
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x4
    bl fn_8015B244
    li r3, 0x1
    li r4, 0x1
    li r5, 0x1
    li r6, 0x4
    bl fn_8015B244
    li r3, 0x2
    li r4, 0x2
    li r5, 0x2
    li r6, 0x4
    bl fn_8015B244
    li r3, 0x3
    li r4, 0x3
    li r5, 0x3
    li r6, 0x4
    bl fn_8015B244
    li r3, 0x4
    li r4, 0x4
    li r5, 0x4
    li r6, 0x4
    bl fn_8015B244
    li r3, 0x5
    li r4, 0x5
    li r5, 0x5
    li r6, 0x4
    bl fn_8015B244
    li r3, 0x6
    li r4, 0x6
    li r5, 0x6
    li r6, 0x4
    bl fn_8015B244
    li r3, 0x7
    li r4, 0x7
    li r5, 0x7
    li r6, 0x4
    bl fn_8015B244
    li r3, 0x8
    li r4, 0xff
    li r5, 0xff
    li r6, 0xff
    bl fn_8015B244
    li r3, 0x9
    li r4, 0xff
    li r5, 0xff
    li r6, 0xff
    bl fn_8015B244
    li r3, 0xa
    li r4, 0xff
    li r5, 0xff
    li r6, 0xff
    bl fn_8015B244
    li r3, 0xb
    li r4, 0xff
    li r5, 0xff
    li r6, 0xff
    bl fn_8015B244
    li r3, 0xc
    li r4, 0xff
    li r5, 0xff
    li r6, 0xff
    bl fn_8015B244
    li r3, 0xd
    li r4, 0xff
    li r5, 0xff
    li r6, 0xff
    bl fn_8015B244
    li r3, 0xe
    li r4, 0xff
    li r5, 0xff
    li r6, 0xff
    bl fn_8015B244
    li r3, 0xf
    li r4, 0xff
    li r5, 0xff
    li r6, 0xff
    bl fn_8015B244
    li r3, 0x1
    bl GXSetNumTevStages
    li r3, 0x0
    li r4, 0x3
    bl fn_8015ADB0
    li r3, 0x7
    li r4, 0x0
    li r5, 0x0
    li r6, 0x7
    li r7, 0x0
    bl fn_8015B174
    li r3, 0x0
    li r4, 0x11
    li r5, 0x0
    bl fn_8015B1B8
    li r31, 0x0
    b L_80156350
    L_80156350:
    b L_80156354
    L_80156354:
    b L_80156358
    L_80156358:
    mr r3, r31
    li r4, 0x6
    bl fn_8015AFF4
    mr r3, r31
    li r4, 0x0
    bl fn_8015B050
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    bl GXSetTevSwapMode
    addi r31, r31, 0x1
    cmplwi r31, 0x10
    blt L_80156358
    li r3, 0x0
    li r4, 0x0
    li r5, 0x1
    li r6, 0x2
    li r7, 0x3
    bl fn_8015B0F4
    li r3, 0x1
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x3
    bl fn_8015B0F4
    li r3, 0x2
    li r4, 0x1
    li r5, 0x1
    li r6, 0x1
    li r7, 0x3
    bl fn_8015B0F4
    li r3, 0x3
    li r4, 0x2
    li r5, 0x2
    li r6, 0x2
    li r7, 0x3
    bl fn_8015B0F4
    li r31, 0x0
    b L_801563F4
    L_801563F4:
    b L_801563F8
    L_801563F8:
    b L_801563FC
    L_801563FC:
    mr r3, r31
    bl fn_8015AD10
    addi r31, r31, 0x1
    cmplwi r31, 0x10
    blt L_801563FC
    li r3, 0x0
    bl fn_8015ACEC
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl fn_8015AABC
    li r3, 0x1
    li r4, 0x0
    li r5, 0x0
    bl fn_8015AABC
    li r3, 0x2
    li r4, 0x0
    li r5, 0x0
    bl fn_8015AABC
    li r3, 0x3
    li r4, 0x0
    li r5, 0x0
    bl fn_8015AABC
    lfs f2, s10y_d_lbl_8038AA60@l(r0)
    addi r4, r1, 0x8
    lwz r0, 0x24(r1)
    li r3, 0x0
    fmr f4, f2
    stw r0, 0x8(r1)
    lfs f1, s10y_d_268_8038AA50@l(r0)
    lfs f3, s10y_d_lbl_8038AA64@l(r0)
    bl fn_8015B408
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl GXSetFogRangeAdj
    li r3, 0x0
    li r4, 0x4
    li r5, 0x5
    li r6, 0x0
    bl fn_8015B8F0
    li r3, 0x1
    bl fn_8015B944
    li r3, 0x1
    bl fn_8015B970
    li r3, 0x1
    li r4, 0x3
    li r5, 0x1
    bl fn_8015B99C
    li r3, 0x1
    bl GXSetZCompLoc
    li r3, 0x1
    bl fn_8015BAD8
    li r3, 0x0
    li r4, 0x0
    bl GXSetDstAlpha
    li r3, 0x0
    li r4, 0x0
    bl fn_8015BA04
    li r3, 0x1
    li r4, 0x1
    bl GXSetFieldMask
    lhz r0, 0x8(r30)
    lhz r3, 0x10(r30)
    slwi r0, r0, 1
    cmpw r3, r0
    bne L_80156510
    li r4, 0x1
    b L_80156514
    L_80156510:
    li r4, 0x0
    L_80156514:
    lbz r3, 0x18(r30)
    bl fn_8015BB78
    lhz r5, 0x4(r30)
    li r3, 0x0
    lhz r6, 0x6(r30)
    li r4, 0x0
    bl fn_801587BC
    lhz r3, 0x4(r30)
    lhz r4, 0x6(r30)
    bl fn_801588B4
    lhz r4, 0x8(r30)
    lis r3, 0x4330
    lhz r0, 0x6(r30)
    stw r4, 0x84(r1)
    lfd f2, s10y_d_lbl_8038AA68@l(r0)
    stw r0, 0x8c(r1)
    stw r3, 0x80(r1)
    stw r3, 0x88(r1)
    lfd f1, 0x80(r1)
    lfd f0, 0x88(r1)
    fsubs f1, f1, f2
    fsubs f0, f0, f2
    fdivs f1, f1, f0
    bl fn_80158CCC
    li r3, 0x3
    bl fn_80158A3C
    lbz r3, 0x19(r30)
    addi r4, r30, 0x1a
    addi r6, r30, 0x32
    li r5, 0x1
    bl fn_80158E10
    li r3, 0x0
    bl fn_80159018
    li r3, 0x0
    bl fn_80158A18
    bl fn_80159320
    li r3, 0x1
    bl fn_80158098
    li r3, 0x1
    bl fn_8015801C
    li r3, 0x0
    bl fn_801580D4
    li r3, 0x0
    li r4, 0x0
    li r5, 0x1
    li r6, 0xf
    bl fn_80158034
    li r3, 0x7
    li r4, 0x0
    bl fn_80157FE8
    li r3, 0x1
    bl fn_80157FFC
    li r3, 0x0
    li r4, 0x0
    bl fn_801580B0
    li r3, 0x1
    li r4, 0x7
    li r5, 0x1
    bl fn_801580EC
    li r3, 0x23
    li r4, 0x16
    bl fn_8015C1AC
    bl GXClearGPMetric
    lwz r0, 0xa4(r1)
    lwz r31, 0x9c(r1)
    lwz r30, 0x98(r1)
    lwz r29, 0x94(r1)
    addi r1, r1, 0xa0
    mtlr r0
    blr
}
