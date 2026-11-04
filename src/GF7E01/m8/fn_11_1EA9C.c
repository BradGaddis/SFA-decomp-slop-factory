#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 lbl_11_rodata_1028[];
extern u8 lbl_11_rodata_102C[];
extern u8 lbl_11_rodata_1030[];
extern u8 lbl_11_rodata_1034[];
extern u8 lbl_11_rodata_1038[];
extern u8 lbl_11_rodata_103C[];
extern u8 lbl_11_rodata_1040[];
extern u8 lbl_11_rodata_1044[];
extern u8 lbl_11_rodata_1048[];
extern u8 lbl_11_rodata_104C[];
extern u8 lbl_11_rodata_1050[];
extern u8 lbl_11_rodata_1054[];
extern u8 lbl_11_rodata_1058[];
extern u8 lbl_802A2B50[];
extern u8 lbl_80385AF8[];
extern u8 lbl_80385AFC[];
extern u8 lbl_80385B00[];
extern u8 lbl_80385B08[];
extern void fn_11_38D38(void);
extern void fn_11_416B8(void);
extern void fn_80015AB8(void);
extern void fn_8001DB04(void);
extern void fn_80020510(void);
extern void fn_80094B80(void);
extern void fn_800D2EF8(void);
extern void fn_800D335C(void);
extern void fn_8015D214(void);
extern void fn_8015E8A8(void);
extern void fn_8015E8DC(void);
extern void fn_8015E904(void);
extern void fn_8015EAE8(void);
extern void fn_8015ECE4(void);
extern void fn_8015EFD0(void);
extern void fn_8015F068(void);
extern void fn_8015F1BC(void);

asm void fn_11_1EA9C(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0xc0
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stfd f30, -0x20(r12)
    psq_st f30, -0x18(r12), 0, 0
    stfd f29, -0x30(r12)
    psq_st f29, -0x28(r12), 0, 0
    stw r31, -0x34(r12)
    stw r30, -0x38(r12)
    stw r29, -0x3c(r12)
    mr r29, r3
    lwz r30, 0x10(r3)
    lwz r3, 0x0(r30)
    addis r0, r3, 0x1
    cmplwi r0, 0xffff
    bne L_0001EAF8
    li r3, 0x0
    b L_0001F358
    L_0001EAF8:
    lha r0, 0xde(r30)
    cmpwi r0, 0x0
    bgt L_0001EB0C
    li r3, 0x0
    b L_0001F358
    L_0001EB0C:
    cmplwi r4, 0x0
    bne L_0001EB34
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_0001F354
    li r0, 0x1
    li r3, 0x1
    stw r0, 0x8(r29)
    stb r0, 0xc(r29)
    b L_0001F358
    L_0001EB34:
    cmplwi r4, 0x1
    bne L_0001EBBC
    lwz r0, 0x0(r5)
    cmpwi r0, 0x2
    bne L_0001EB5C
    lhz r0, 0x6(r30)
    li r3, 0x1
    ori r0, r0, 0x2
    sth r0, 0x6(r30)
    b L_0001F358
    L_0001EB5C:
    cmpwi r0, 0x3
    bne L_0001F354
    lis r3, lbl_11_rodata_1028@ha
    lfs f3, 0x128(r30)
    lfs f2, lbl_11_rodata_1028@l(r3)
    fcmpo cr0, f3, f2
    bge L_0001EBB4
    lis r4, lbl_80385B00@ha
    lis r3, lbl_11_rodata_102C@ha
    lfs f1, lbl_80385B00@l(r4)
    lfs f0, lbl_11_rodata_102C@l(r3)
    fmadds f0, f1, f0, f3
    stfs f0, 0x128(r30)
    lfs f0, 0x128(r30)
    fcmpo cr0, f0, f2
    cror eq, gt, eq
    bne L_0001EBB4
    stfs f2, 0x128(r30)
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    L_0001EBB4:
    li r3, 0x1
    b L_0001F358
    L_0001EBBC:
    cmplwi r4, 0x2
    bne L_0001ED10
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_0001EC6C
    lis r3, lbl_802A2B50@ha
    lfsu f0, lbl_802A2B50@l(r3)
    stfs f0, 0x140(r30)
    lfs f0, 0x4(r3)
    stfs f0, 0x144(r30)
    lfs f0, 0x8(r3)
    stfs f0, 0x148(r30)
    lwz r0, 0x16c(r30)
    cmplwi r0, 0x0
    beq L_0001EC10
    lis r4, lbl_11_rodata_1030@ha
    addi r3, r30, 0x170
    addi r5, r4, lbl_11_rodata_1030@l
    li r4, 0x1
    lfs f1, 0x0(r5)
    bl fn_80094B80
    L_0001EC10:
    lis r4, lbl_11_rodata_1034@ha
    lis r3, lbl_11_rodata_1028@ha
    lfs f0, lbl_11_rodata_1034@l(r4)
    mr r5, r30
    lfs f1, lbl_11_rodata_1028@l(r3)
    addi r3, r1, 0x18
    stfs f0, 0x134(r30)
    addi r4, r30, 0x250
    li r6, 0xa9
    li r7, 0x0
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lwz r5, 0x250(r30)
    addi r3, r1, 0x10
    lwz r0, 0x254(r30)
    addi r4, r30, 0x210
    stw r5, 0x10(r1)
    stw r0, 0x14(r1)
    bl fn_800D2EF8
    li r3, 0x1
    b L_0001F358
    L_0001EC6C:
    cmpwi r0, 0x3
    bne L_0001F354
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_1038@ha
    lfs f2, 0x134(r30)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_11_rodata_1038@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x134(r30)
    lfs f1, 0x134(r30)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_0001ECB0
    li r3, 0x3
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    L_0001ECB0:
    lwz r3, 0x11c(r30)
    li r4, 0x4
    bl fn_11_38D38
    lfs f2, 0x14c(r30)
    fcmpo cr0, f2, f1
    bge L_0001ED08
    lis r3, lbl_11_rodata_1038@ha
    lfs f0, lbl_11_rodata_1038@l(r3)
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne L_0001ED08
    li r3, 0x0
    bl fn_8001DB04
    cmplwi r3, 0x0
    beq L_0001ED08
    lbz r0, 0x4(r3)
    cmplwi r0, 0x6
    beq L_0001ED08
    li r3, 0x6
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    L_0001ED08:
    li r3, 0x1
    b L_0001F358
    L_0001ED10:
    cmplwi r4, 0x3
    bne L_0001EF24
    lwz r0, 0x0(r5)
    cmpwi r0, 0x2
    bne L_0001ED48
    lis r4, lbl_802A2B50@ha
    lfsu f0, lbl_802A2B50@l(r4)
    li r3, 0x1
    stfs f0, 0x140(r30)
    lfs f0, 0x4(r4)
    stfs f0, 0x144(r30)
    lfs f0, 0x8(r4)
    stfs f0, 0x148(r30)
    b L_0001F358
    L_0001ED48:
    cmpwi r0, 0x1
    bne L_0001EE54
    lfs f30, 0x160(r30)
    li r3, 0x3
    lfs f31, 0x168(r30)
    bl fn_80015AB8
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x74(r1)
    lis r4, lbl_11_rodata_1058@ha
    lfd f1, lbl_11_rodata_1058@l(r4)
    lis r3, lbl_11_rodata_1040@ha
    stw r0, 0x70(r1)
    addi r5, r3, lbl_11_rodata_1040@l
    lfs f2, 0x0(r5)
    lis r4, lbl_11_rodata_103C@ha
    lfd f0, 0x70(r1)
    lis r3, lbl_11_rodata_1028@ha
    addi r5, r4, lbl_11_rodata_103C@l
    fsubs f3, f0, f1
    addi r4, r3, lbl_11_rodata_1028@l
    lfs f1, 0x0(r5)
    li r3, 0x3
    lfs f0, 0x0(r4)
    fdivs f2, f3, f2
    fmadds f29, f1, f2, f0
    bl fn_80015AB8
    mr r29, r3
    bl fn_8015F068
    fmadds f0, f29, f1, f30
    mr r3, r29
    stfs f0, 0x60(r1)
    bl fn_8015EFD0
    fmadds f0, f29, f1, f31
    addi r3, r1, 0x50
    addi r4, r1, 0x60
    addi r5, r30, 0x80
    stfs f0, 0x68(r1)
    bl fn_8015E8A8
    lis r4, lbl_11_rodata_1038@ha
    addi r3, r1, 0x50
    lfs f0, lbl_11_rodata_1038@l(r4)
    stfs f0, 0x54(r1)
    bl fn_8015ECE4
    fmr f30, f1
    addi r3, r1, 0x50
    mr r4, r3
    bl fn_8015E904
    lfs f1, 0x50(r1)
    lfs f2, 0x58(r1)
    bl fn_8015F1BC
    stw r3, 0x130(r30)
    lis r4, lbl_11_rodata_103C@ha
    addi r6, r4, lbl_11_rodata_103C@l
    lis r5, lbl_80385AF8@ha
    lfs f1, 0x0(r6)
    addi r3, r30, 0x140
    lfs f0, lbl_80385AF8@l(r5)
    addi r4, r1, 0x50
    fdivs f1, f1, f0
    bl fn_8015E8DC
    lis r4, lbl_11_rodata_1044@ha
    li r3, 0x1
    lfs f0, lbl_11_rodata_1044@l(r4)
    fmuls f0, f30, f0
    stfs f0, 0x134(r30)
    b L_0001F358
    L_0001EE54:
    cmpwi r0, 0x3
    bne L_0001F354
    lis r4, lbl_80385AFC@ha
    lwz r3, 0x94(r30)
    addi r5, r4, lbl_80385AFC@l
    lwz r4, 0x130(r30)
    lwz r0, 0x0(r5)
    slwi r0, r0, 8
    srawi r0, r0, 8
    addze r5, r0
    bl fn_11_416B8
    stw r3, 0x94(r30)
    lis r3, lbl_80385B08@ha
    addi r4, r3, lbl_80385B08@l
    lfs f2, 0x134(r30)
    lis r3, lbl_11_rodata_1038@ha
    lfs f1, 0x0(r4)
    lfs f0, lbl_11_rodata_1038@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x134(r30)
    lfs f1, 0x134(r30)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_0001EEC4
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    L_0001EEC4:
    lwz r3, 0x11c(r30)
    li r4, 0x4
    bl fn_11_38D38
    lfs f2, 0x14c(r30)
    fcmpo cr0, f2, f1
    bge L_0001EF1C
    lis r3, lbl_11_rodata_1038@ha
    lfs f0, lbl_11_rodata_1038@l(r3)
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne L_0001EF1C
    li r3, 0x0
    bl fn_8001DB04
    cmplwi r3, 0x0
    beq L_0001EF1C
    lbz r0, 0x4(r3)
    cmplwi r0, 0x6
    beq L_0001EF1C
    li r3, 0x6
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    L_0001EF1C:
    li r3, 0x1
    b L_0001F358
    L_0001EF24:
    cmplwi r4, 0x6
    bne L_0001F018
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_0001EF64
    lwz r0, 0x16c(r30)
    cmplwi r0, 0x0
    beq L_0001EF5C
    lis r4, lbl_11_rodata_1030@ha
    addi r3, r30, 0x170
    addi r5, r4, lbl_11_rodata_1030@l
    li r4, 0x2
    lfs f1, 0x0(r5)
    bl fn_80094B80
    L_0001EF5C:
    li r3, 0x1
    b L_0001F358
    L_0001EF64:
    cmpwi r0, 0x3
    bne L_0001F354
    li r3, 0x0
    bl fn_8001DB04
    mr. r4, r3
    bne L_0001EF90
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_0001F010
    L_0001EF90:
    lbz r0, 0x4(r4)
    cmplwi r0, 0x6
    bne L_0001EFB0
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_0001F010
    L_0001EFB0:
    addi r3, r1, 0x40
    addi r4, r4, 0x80
    addi r5, r30, 0x80
    bl fn_8015E8A8
    lfs f1, 0x40(r1)
    lfs f2, 0x48(r1)
    bl fn_8015F1BC
    stw r3, 0x130(r30)
    lis r3, lbl_80385AFC@ha
    lwz r0, lbl_80385AFC@l(r3)
    lwz r3, 0x94(r30)
    slwi r0, r0, 10
    lwz r4, 0x130(r30)
    srawi r0, r0, 8
    addze r5, r0
    bl fn_11_416B8
    stw r3, 0x94(r30)
    lbz r0, 0x190(r30)
    cmpwi r0, 0x1
    bne L_0001F010
    li r3, 0x4
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    L_0001F010:
    li r3, 0x1
    b L_0001F358
    L_0001F018:
    cmplwi r4, 0x4
    bne L_0001F324
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_0001F068
    lwz r3, 0x11c(r30)
    li r4, 0x1
    bl fn_11_38D38
    stfs f1, 0x134(r30)
    lwz r0, 0x16c(r30)
    cmplwi r0, 0x0
    beq L_0001F060
    lis r4, lbl_11_rodata_1030@ha
    addi r3, r30, 0x170
    addi r5, r4, lbl_11_rodata_1030@l
    li r4, 0x3
    lfs f1, 0x0(r5)
    bl fn_80094B80
    L_0001F060:
    li r3, 0x1
    b L_0001F358
    L_0001F068:
    cmpwi r0, 0x2
    bne L_0001F084
    lis r4, lbl_11_rodata_103C@ha
    li r3, 0x1
    lfs f0, lbl_11_rodata_103C@l(r4)
    stfs f0, 0x15c(r30)
    b L_0001F358
    L_0001F084:
    cmpwi r0, 0x3
    bne L_0001F354
    li r3, 0x0
    bl fn_8001DB04
    mr. r31, r3
    bne L_0001F0B0
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_0001F31C
    L_0001F0B0:
    lbz r0, 0x4(r31)
    cmplwi r0, 0x6
    bne L_0001F0D0
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_0001F31C
    L_0001F0D0:
    addi r3, r1, 0x30
    addi r4, r31, 0x80
    addi r5, r30, 0x80
    bl fn_8015E8A8
    lfs f1, 0x30(r1)
    lfs f2, 0x38(r1)
    bl fn_8015F1BC
    stw r3, 0x130(r30)
    li r4, 0x9
    lwz r3, 0x11c(r30)
    bl fn_11_38D38
    lis r3, lbl_11_rodata_1048@ha
    lis r4, lbl_11_rodata_104C@ha
    addi r5, r3, lbl_11_rodata_1048@l
    lfs f2, lbl_11_rodata_104C@l(r4)
    lfs f0, 0x0(r5)
    lis r3, lbl_80385AF8@ha
    lwz r4, 0x130(r30)
    fmuls f1, f0, f1
    lfs f0, lbl_80385AF8@l(r3)
    lwz r3, 0x94(r30)
    fdivs f1, f1, f2
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x70(r1)
    lwz r5, 0x74(r1)
    bl fn_11_416B8
    stw r3, 0x94(r30)
    addi r3, r1, 0x30
    bl fn_8015ECE4
    fmr f31, f1
    lwz r3, 0x11c(r30)
    li r4, 0x3
    bl fn_11_38D38
    lis r3, lbl_11_rodata_1050@ha
    lfs f0, lbl_11_rodata_1050@l(r3)
    fadds f0, f0, f1
    fcmpo cr0, f0, f31
    bge L_0001F178
    lis r3, lbl_11_rodata_1038@ha
    lfs f0, lbl_11_rodata_1038@l(r3)
    stfs f0, 0x15c(r30)
    L_0001F178:
    lis r4, lbl_11_rodata_1038@ha
    lis r3, lbl_80385AF8@ha
    addi r5, r4, lbl_11_rodata_1038@l
    lfs f30, lbl_80385AF8@l(r3)
    lfs f0, 0x0(r5)
    li r4, 0xe
    stfs f0, 0x24(r1)
    stfs f0, 0x20(r1)
    lwz r3, 0x11c(r30)
    bl fn_11_38D38
    fdivs f0, f1, f30
    addi r3, r30, 0x40
    fdivs f0, f0, f30
    stfs f0, 0x28(r1)
    bl fn_8015D214
    addi r3, r1, 0x20
    mr r4, r3
    bl fn_8015EAE8
    lis r4, lbl_11_rodata_1038@ha
    lfs f0, 0x20(r1)
    lfs f1, lbl_11_rodata_1038@l(r4)
    addi r3, r1, 0x20
    mr r4, r3
    stfs f1, 0x24(r1)
    lfs f1, 0x140(r30)
    fadds f0, f1, f0
    stfs f0, 0x140(r30)
    lfs f1, 0x148(r30)
    lfs f0, 0x28(r1)
    fadds f0, f1, f0
    stfs f0, 0x148(r30)
    lfs f0, 0x140(r30)
    stfs f0, 0x20(r1)
    lfs f0, 0x148(r30)
    stfs f0, 0x28(r1)
    bl fn_80020510
    fmr f30, f1
    lwz r3, 0x11c(r30)
    li r4, 0x5
    bl fn_11_38D38
    lis r3, lbl_80385AF8@ha
    lfs f0, lbl_80385AF8@l(r3)
    fdivs f1, f1, f0
    fcmpo cr0, f30, f1
    ble L_0001F248
    addi r3, r1, 0x20
    mr r4, r3
    bl fn_8015E8DC
    lfs f0, 0x20(r1)
    stfs f0, 0x140(r30)
    lfs f0, 0x28(r1)
    stfs f0, 0x148(r30)
    L_0001F248:
    lfs f1, 0x84(r31)
    lfs f0, 0x84(r30)
    fcmpo cr0, f1, f0
    ble L_0001F280
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_1054@ha
    lfs f2, lbl_80385B08@l(r4)
    lfs f0, lbl_11_rodata_1054@l(r3)
    lfs f1, 0x144(r30)
    fmuls f0, f0, f2
    fmuls f0, f0, f2
    fadds f0, f1, f0
    stfs f0, 0x144(r30)
    b L_0001F2A4
    L_0001F280:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_1054@ha
    lfs f2, lbl_80385B08@l(r4)
    lfs f0, lbl_11_rodata_1054@l(r3)
    lfs f1, 0x144(r30)
    fmuls f0, f0, f2
    fmuls f0, f0, f2
    fsubs f0, f1, f0
    stfs f0, 0x144(r30)
    L_0001F2A4:
    lbz r0, 0x4(r31)
    cmplwi r0, 0x7
    bne L_0001F2BC
    lis r3, lbl_11_rodata_1034@ha
    lfs f30, lbl_11_rodata_1034@l(r3)
    b L_0001F2C4
    L_0001F2BC:
    lis r3, lbl_11_rodata_1038@ha
    lfs f30, lbl_11_rodata_1038@l(r3)
    L_0001F2C4:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_1038@ha
    lfs f2, 0x134(r30)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_11_rodata_1038@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x134(r30)
    lfs f1, 0x134(r30)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    beq L_0001F30C
    lwz r3, 0x11c(r30)
    li r4, 0x3
    bl fn_11_38D38
    fadds f0, f30, f1
    fcmpo cr0, f31, f0
    cror eq, lt, eq
    bne L_0001F31C
    L_0001F30C:
    li r3, 0x7
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    L_0001F31C:
    li r3, 0x1
    b L_0001F358
    L_0001F324:
    cmplwi r4, 0x7
    bne L_0001F34C
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_0001F354
    lhz r0, 0x122(r30)
    li r3, 0x1
    ori r0, r0, 0x40
    sth r0, 0x122(r30)
    b L_0001F358
    L_0001F34C:
    li r3, 0x0
    b L_0001F358
    L_0001F354:
    li r3, 0x0
    L_0001F358:
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lfd f31, -0x10(r10)
    psq_l f30, -0x18(r10), 0, 0
    lfd f30, -0x20(r10)
    psq_l f29, -0x28(r10), 0, 0
    lfd f29, -0x30(r10)
    lwz r31, -0x34(r10)
    lwz r30, -0x38(r10)
    lwz r0, 0x4(r10)
    lwz r29, -0x3c(r10)
    mtlr r0
    mr r1, r10
    blr
}
