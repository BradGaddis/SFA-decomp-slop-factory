#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 lbl_11_rodata_1538[];
extern u8 lbl_11_rodata_153C[];
extern u8 lbl_11_rodata_1540[];
extern u8 lbl_11_rodata_1544[];
extern u8 lbl_11_rodata_1548[];
extern u8 lbl_11_rodata_154C[];
extern u8 lbl_11_rodata_1550[];
extern u8 lbl_11_rodata_1554[];
extern u8 lbl_11_rodata_1558[];
extern u8 lbl_11_rodata_155C[];
extern u8 lbl_11_rodata_1560[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802A2D20[];
extern u8 lbl_80385B08[];
extern u8 lbl_80386450[];
extern void fn_11_33D20(void);
extern void fn_11_33E64(void);
extern void fn_11_34440(void);
extern void fn_11_34C88(void);
extern void fn_80015AB8(void);
extern void fn_8001D1FC(void);
extern void fn_800FCC60(void);
extern void fn_80126DCC(void);

asm void fn_11_39544(void) {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    stmw r16, 0x40(r1)
    mr r21, r3
    lis r3, lbl_80385B08@ha
    lfs f1, 0x13c(r21)
    lfs f0, lbl_80385B08@l(r3)
    fadds f0, f1, f0
    stfs f0, 0x13c(r21)
    lfs f0, 0x13c(r21)
    lfs f1, 0x140(r21)
    fcmpo cr0, f0, f1
    ble L_00039584
    fsubs f0, f0, f1
    stfs f0, 0x13c(r21)
    L_00039584:
    lis r3, lbl_802A2D20@ha
    li r25, 0x0
    addi r30, r3, lbl_802A2D20@l
    lis r4, lbl_802A2B60@ha
    lha r0, 0xac(r30)
    lis r3, lbl_80386450@ha
    mr r24, r25
    mr r23, r21
    sth r0, 0x44(r21)
    mr r22, r21
    addi r29, r1, 0x18
    addi r28, r1, 0x20
    lha r0, 0xaa(r30)
    addi r27, r1, 0x10
    addi r26, r1, 0x8
    addi r31, r4, lbl_802A2B60@l
    sth r0, 0x46(r21)
    addi r17, r3, lbl_80386450@l
    li r20, 0x0
    L_000395D0:
    lwz r3, 0x0(r17)
    li r18, 0x0
    addi r0, r25, 0x128
    stw r18, 0x0(r29)
    lhax r0, r3, r0
    stw r18, 0x0(r28)
    cmpwi r0, 0x0
    stw r18, 0x0(r27)
    stw r18, 0x0(r26)
    beq L_00039814
    lis r3, lbl_80386450@ha
    li r19, 0x0
    addi r16, r3, lbl_80386450@l
    b L_000396A0
    L_00039608:
    add r3, r3, r18
    addi r0, r3, 0x12c
    lwzx r4, r24, r0
    lbz r3, 0xe(r4)
    lha r4, 0xa(r4)
    bl fn_11_34440
    lbz r0, 0x9(r3)
    li r5, 0x0
    lha r4, 0x2(r3)
    addi r18, r18, 0x4
    extsb r0, r0
    lbz r6, 0xb(r3)
    add r0, r4, r0
    lwz r4, 0x0(r29)
    sth r0, 0x2(r3)
    extsb r0, r6
    add r0, r4, r0
    lwz r8, 0x0(r28)
    lbz r6, 0x9(r3)
    addi r19, r19, 0x1
    lha r4, 0x0(r3)
    extsb r7, r6
    lwz r6, 0x0(r26)
    subf r7, r7, r4
    lwz r4, 0x0(r27)
    sth r7, 0x0(r3)
    stb r5, 0x9(r3)
    lbz r5, 0xb(r3)
    lha r7, 0x2(r3)
    extsb r3, r5
    stw r0, 0x0(r29)
    subf r0, r7, r3
    add r5, r8, r7
    add r3, r6, r3
    stw r5, 0x0(r28)
    add r0, r4, r0
    stw r3, 0x0(r26)
    stw r0, 0x0(r27)
    L_000396A0:
    lwz r3, 0x0(r16)
    addi r0, r3, 0x128
    lhax r0, r25, r0
    cmpw r19, r0
    blt L_00039608
    cmpwi r20, 0x1
    bne L_000397AC
    lbz r0, 0x141(r31)
    li r19, 0x0
    li r18, 0x0
    li r4, 0x0
    slwi r0, r0, 4
    ori r3, r0, 0x1
    bl fn_11_34440
    li r0, 0x80
    li r4, 0x0
    mtctr r0
    L_000396E4:
    lbz r5, 0x4(r3)
    rlwinm. r0, r5, 0, 27, 27
    beq L_00039724
    rlwinm. r0, r5, 0, 28, 28
    beq L_00039710
    lbz r5, 0x8(r3)
    lha r0, 0x0(r3)
    extsb r5, r5
    subf r0, r5, r0
    add r19, r19, r0
    b L_00039724
    L_00039710:
    lbz r5, 0x8(r3)
    lha r0, 0x0(r3)
    extsb r5, r5
    subf r0, r5, r0
    add r18, r18, r0
    L_00039724:
    lbz r5, 0x10(r3)
    rlwinm. r0, r5, 0, 27, 27
    beq L_00039764
    rlwinm. r0, r5, 0, 28, 28
    beq L_00039750
    lbz r5, 0x14(r3)
    lha r0, 0xc(r3)
    extsb r5, r5
    subf r0, r5, r0
    add r19, r19, r0
    b L_00039764
    L_00039750:
    lbz r5, 0x14(r3)
    lha r0, 0xc(r3)
    extsb r5, r5
    subf r0, r5, r0
    add r18, r18, r0
    L_00039764:
    addi r4, r4, 0x1
    addi r3, r3, 0x18
    bdnz L_000396E4
    cmpwi r19, 0x0
    bge L_0003977C
    li r19, 0x0
    L_0003977C:
    cmpwi r18, 0x0
    bge L_00039788
    li r18, 0x0
    L_00039788:
    lwz r3, 0x168(r21)
    add r4, r18, r19
    lwz r0, 0x16c(r21)
    mullw r3, r18, r3
    stw r4, 0x0(r27)
    mullw r0, r19, r0
    add r0, r3, r0
    sth r0, 0x44(r23)
    b L_000397BC
    L_000397AC:
    lwz r3, 0x168(r22)
    lwz r0, 0x0(r27)
    mullw r0, r3, r0
    sth r0, 0x44(r23)
    L_000397BC:
    lhz r0, 0x44(r23)
    cmplwi r0, 0x2710
    ble L_000397D0
    li r0, 0x2710
    sth r0, 0x44(r23)
    L_000397D0:
    lwz r3, 0x3c(r22)
    lwz r0, 0x0(r28)
    cmpw r3, r0
    beq L_000397FC
    lis r4, lbl_11_rodata_153C@ha
    lis r3, lbl_80385B08@ha
    lfs f1, lbl_11_rodata_153C@l(r4)
    lfs f0, lbl_80385B08@l(r3)
    fmuls f0, f1, f0
    stfs f0, 0x128(r22)
    stw r0, 0x3c(r22)
    L_000397FC:
    lwz r0, 0x0(r28)
    lwz r3, 0x0(r27)
    stw r0, 0xf0(r22)
    lwz r0, 0x0(r29)
    stw r3, 0x100(r22)
    stw r0, 0xf8(r22)
    L_00039814:
    addi r20, r20, 0x1
    addi r28, r28, 0x4
    cmpwi r20, 0x2
    addi r27, r27, 0x4
    addi r26, r26, 0x4
    addi r25, r25, 0x2
    addi r24, r24, 0x50
    addi r23, r23, 0x2
    addi r22, r22, 0x4
    addi r29, r29, 0x4
    blt L_000395D0
    lis r3, lbl_80386450@ha
    li r23, 0x0
    addi r6, r3, lbl_80386450@l
    lwz r7, 0x8(r1)
    lwz r5, 0x0(r6)
    lis r3, 0x68dc
    lwz r0, 0xc(r1)
    subi r4, r3, 0x7453
    sth r7, 0x124(r5)
    mr r19, r21
    mr r20, r23
    mr r22, r23
    lwz r3, 0x0(r6)
    sth r0, 0x126(r3)
    lwz r5, 0x0(r6)
    lha r0, 0xac(r30)
    lha r3, 0x124(r5)
    mullw r0, r3, r0
    mulhw r0, r4, r0
    srawi r0, r0, 12
    srwi r3, r0, 31
    add r0, r0, r3
    sth r0, 0x120(r5)
    lwz r5, 0x0(r6)
    lha r0, 0xaa(r30)
    lha r3, 0x126(r5)
    mullw r0, r3, r0
    mulhw r0, r4, r0
    srawi r0, r0, 12
    srwi r3, r0, 31
    add r0, r0, r3
    sth r0, 0x122(r5)
    L_000398C0:
    lfs f1, 0x148(r19)
    lfs f0, 0x158(r19)
    fcmpo cr0, f1, f0
    ble L_000399B0
    lis r3, lbl_80386450@ha
    addi r0, r20, 0x128
    addi r18, r3, lbl_80386450@l
    lwz r3, 0x0(r18)
    lhax r0, r3, r0
    cmpwi r0, 0x0
    beq L_0003999C
    li r24, 0x0
    lis r3, 0x51ec
    mr r16, r24
    subi r17, r3, 0x7ae1
    b L_00039988
    L_00039900:
    li r3, 0x0
    bl fn_80015AB8
    mulhw r4, r17, r3
    lwz r0, 0x130(r19)
    srawi r4, r4, 5
    srwi r5, r4, 31
    add r4, r4, r5
    mulli r4, r4, 0x64
    subf r3, r4, r3
    addi r3, r3, 0x1
    cmpw r3, r0
    bgt L_00039980
    lis r3, lbl_80386450@ha
    lwz r0, lbl_80386450@l(r3)
    add r3, r0, r16
    addi r0, r3, 0x12c
    lwzx r4, r22, r0
    lbz r3, 0xe(r4)
    lha r4, 0xa(r4)
    bl fn_11_34440
    lbz r0, 0x4(r3)
    rlwinm. r0, r0, 0, 29, 29
    bne L_00039980
    lbz r6, 0xb(r3)
    lis r5, lbl_11_rodata_153C@ha
    lis r4, lbl_80385B08@ha
    lfs f1, lbl_11_rodata_153C@l(r5)
    addi r0, r6, 0x1
    stb r0, 0xb(r3)
    lfs f0, lbl_80385B08@l(r4)
    fmuls f0, f1, f0
    stfs f0, 0x128(r19)
    L_00039980:
    addi r16, r16, 0x4
    addi r24, r24, 0x1
    L_00039988:
    lwz r3, 0x0(r18)
    addi r0, r3, 0x128
    lhax r0, r20, r0
    cmpw r24, r0
    blt L_00039900
    L_0003999C:
    lfs f1, 0x158(r19)
    lfs f0, 0x150(r19)
    fsubs f0, f1, f0
    stfs f0, 0x148(r19)
    b L_000399C0
    L_000399B0:
    lis r3, lbl_80385B08@ha
    lfs f0, lbl_80385B08@l(r3)
    fadds f0, f1, f0
    stfs f0, 0x148(r19)
    L_000399C0:
    addi r23, r23, 0x1
    addi r20, r20, 0x2
    cmpwi r23, 0x2
    addi r22, r22, 0x50
    addi r19, r19, 0x4
    blt L_000398C0
    lhz r3, 0x46(r21)
    extsh r0, r3
    sth r3, 0xaa(r30)
    cmpwi r0, 0x2710
    ble L_000399F8
    li r0, 0x2710
    sth r0, 0xaa(r30)
    b L_00039A08
    L_000399F8:
    extsh. r0, r0
    bge L_00039A08
    li r0, 0x0
    sth r0, 0xaa(r30)
    L_00039A08:
    lhz r3, 0x44(r21)
    extsh r0, r3
    sth r3, 0xac(r30)
    cmpwi r0, 0x2710
    ble L_00039A28
    li r0, 0x2710
    sth r0, 0xac(r30)
    b L_00039A38
    L_00039A28:
    extsh. r0, r0
    bge L_00039A38
    li r0, 0x0
    sth r0, 0xac(r30)
    L_00039A38:
    lha r0, 0xaa(r30)
    lis r6, 0x4330
    lis r5, lbl_11_rodata_1560@ha
    lis r4, lbl_11_rodata_1540@ha
    xoris r0, r0, 0x8000
    lis r3, lbl_11_rodata_1544@ha
    stw r0, 0x2c(r1)
    addi r7, r5, lbl_11_rodata_1560@l
    addi r5, r4, lbl_11_rodata_1540@l
    addi r4, r3, lbl_11_rodata_1544@l
    stw r6, 0x28(r1)
    li r0, 0x2
    lfd f3, 0x0(r7)
    mr r3, r21
    lfd f0, 0x28(r1)
    lfs f1, 0x0(r5)
    fsubs f0, f0, f3
    stw r6, 0x30(r1)
    lfs f2, 0x0(r4)
    fdivs f0, f0, f1
    stfs f0, 0x10c(r21)
    lha r4, 0xac(r30)
    xoris r4, r4, 0x8000
    stw r4, 0x34(r1)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f3
    fdivs f0, f0, f1
    stfs f0, 0x108(r21)
    mtctr r0
    L_00039AAC:
    lfs f1, 0x128(r3)
    fcmpu cr0, f2, f1
    beq L_00039B14
    lfs f0, 0x120(r3)
    lis r4, lbl_11_rodata_1548@ha
    fadds f1, f0, f1
    lfs f0, lbl_11_rodata_1548@l(r4)
    stfs f1, 0x120(r3)
    lfs f1, 0x120(r3)
    fcmpo cr0, f1, f0
    ble L_00039AF4
    stfs f0, 0x120(r3)
    lis r4, lbl_11_rodata_1538@ha
    lfs f0, lbl_11_rodata_1538@l(r4)
    lfs f1, 0x128(r3)
    fmuls f0, f1, f0
    stfs f0, 0x128(r3)
    b L_00039B14
    L_00039AF4:
    lis r4, lbl_11_rodata_154C@ha
    lfs f0, lbl_11_rodata_154C@l(r4)
    fcmpo cr0, f1, f0
    bge L_00039B14
    lis r4, lbl_11_rodata_1544@ha
    stfs f0, 0x120(r3)
    lfs f0, lbl_11_rodata_1544@l(r4)
    stfs f0, 0x128(r3)
    L_00039B14:
    lfs f1, 0x118(r3)
    fcmpu cr0, f2, f1
    beq L_00039B80
    lfs f0, 0x110(r3)
    lis r4, lbl_11_rodata_1548@ha
    fadds f1, f0, f1
    lfs f0, lbl_11_rodata_1548@l(r4)
    stfs f1, 0x110(r3)
    lfs f1, 0x110(r3)
    fcmpo cr0, f1, f0
    ble L_00039B5C
    stfs f0, 0x110(r3)
    lis r4, lbl_11_rodata_1538@ha
    lfs f0, lbl_11_rodata_1538@l(r4)
    lfs f1, 0x118(r3)
    fmuls f0, f1, f0
    stfs f0, 0x118(r3)
    b L_00039BC8
    L_00039B5C:
    lis r4, lbl_11_rodata_154C@ha
    lfs f0, lbl_11_rodata_154C@l(r4)
    fcmpo cr0, f1, f0
    bge L_00039BC8
    lis r4, lbl_11_rodata_1544@ha
    stfs f0, 0x110(r3)
    lfs f0, lbl_11_rodata_1544@l(r4)
    stfs f0, 0x118(r3)
    b L_00039BC8
    L_00039B80:
    lis r4, lbl_11_rodata_1550@ha
    lfs f1, 0x108(r3)
    lfs f0, lbl_11_rodata_1550@l(r4)
    fcmpo cr0, f1, f0
    ble L_00039BB0
    lis r5, lbl_11_rodata_153C@ha
    lis r4, lbl_80385B08@ha
    lfs f1, lbl_11_rodata_153C@l(r5)
    lfs f0, lbl_80385B08@l(r4)
    fmuls f0, f1, f0
    stfs f0, 0x118(r3)
    b L_00039BC8
    L_00039BB0:
    lis r5, lbl_11_rodata_154C@ha
    lis r4, lbl_11_rodata_1544@ha
    lfs f1, lbl_11_rodata_154C@l(r5)
    lfs f0, lbl_11_rodata_1544@l(r4)
    stfs f1, 0x110(r3)
    stfs f0, 0x118(r3)
    L_00039BC8:
    addi r3, r3, 0x4
    bdnz L_00039AAC
    lis r4, lbl_80385B08@ha
    lis r3, lbl_80386450@ha
    lfs f1, 0x138(r21)
    addi r3, r3, lbl_80386450@l
    lfs f0, lbl_80385B08@l(r4)
    fadds f0, f1, f0
    stfs f0, 0x138(r21)
    lfs f0, 0x10c(r21)
    lwz r3, 0x0(r3)
    stfs f0, 0x1d4(r3)
    lfs f1, 0x10c(r21)
    bl fn_800FCC60
    lwz r3, 0x100(r21)
    bl fn_80126DCC
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lha r0, 0x18(r3)
    cmpwi r0, 0x0
    ble L_00039D48
    lwz r0, 0x10(r1)
    cmpwi r0, 0x0
    bne L_00039CCC
    lwz r6, 0x38(r21)
    lis r3, lbl_11_rodata_154C@ha
    addi r5, r3, lbl_11_rodata_154C@l
    lis r4, lbl_11_rodata_1544@ha
    addi r0, r6, 0x1
    lis r3, lbl_80386450@ha
    stw r0, 0x38(r21)
    addi r3, r3, lbl_80386450@l
    lfs f1, 0x0(r5)
    lwz r5, 0x38(r21)
    lfs f0, lbl_11_rodata_1544@l(r4)
    addi r0, r5, 0x1
    stw r0, 0x38(r21)
    stfs f1, 0x124(r21)
    stfs f1, 0x120(r21)
    stfs f0, 0x12c(r21)
    stfs f0, 0x128(r21)
    stfs f1, 0x114(r21)
    stfs f1, 0x110(r21)
    stfs f0, 0x11c(r21)
    stfs f0, 0x118(r21)
    lwz r3, 0x0(r3)
    lbz r3, 0xc4(r3)
    bl fn_11_33E64
    cmpwi r3, 0x0
    bne L_00039C98
    bl fn_8001D1FC
    b L_00039D48
    L_00039C98:
    lis r3, lbl_80386450@ha
    lwz r4, lbl_80386450@l(r3)
    lbz r3, 0xd5(r4)
    lbz r4, 0xdc(r4)
    extsb r3, r3
    extsb r4, r4
    bl fn_11_33D20
    lis r3, lbl_80386450@ha
    li r0, 0x0
    addi r3, r3, lbl_80386450@l
    lwz r3, 0x0(r3)
    stw r0, 0x11c(r3)
    b L_00039D48
    L_00039CCC:
    lha r0, 0xaa(r30)
    cmpwi r0, 0x2710
    blt L_00039D3C
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_1554@ha
    lfs f2, 0x160(r21)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_11_rodata_1554@l(r3)
    fadds f1, f2, f1
    stfs f1, 0x160(r21)
    lfs f1, 0x160(r21)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00039D48
    lwz r5, 0x38(r21)
    lis r3, lbl_80386450@ha
    lis r4, lbl_11_rodata_1558@ha
    addi r0, r5, 0x1
    addi r3, r3, lbl_80386450@l
    stw r0, 0x38(r21)
    lfs f0, lbl_11_rodata_1558@l(r4)
    lwz r3, 0x0(r3)
    stfs f0, 0x1d4(r3)
    bl fn_11_34C88
    lis r3, lbl_11_rodata_155C@ha
    lfs f0, lbl_11_rodata_155C@l(r3)
    stfs f0, 0x160(r21)
    b L_00039D48
    L_00039D3C:
    lis r3, lbl_11_rodata_1544@ha
    lfs f0, lbl_11_rodata_1544@l(r3)
    stfs f0, 0x160(r21)
    L_00039D48:
    lmw r16, 0x40(r1)
    lwz r0, 0x84(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}
