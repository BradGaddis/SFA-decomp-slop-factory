#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 lbl_11_rodata_E90[];
extern u8 lbl_11_rodata_E94[];
extern u8 lbl_11_rodata_E98[];
extern u8 lbl_11_rodata_E9C[];
extern u8 lbl_11_rodata_EA0[];
extern u8 lbl_11_rodata_EA4[];
extern u8 lbl_11_rodata_EA8[];
extern u8 lbl_11_rodata_EAC[];
extern u8 lbl_11_rodata_EB0[];
extern u8 lbl_11_rodata_EB4[];
extern u8 lbl_11_rodata_EB8[];
extern u8 lbl_80385AF8[];
extern u8 lbl_80385B00[];
extern u8 lbl_80385B08[];
extern void fn_11_185F4(void);
extern void fn_11_38D38(void);
extern void fn_11_3C948(void);
extern void fn_11_416B8(void);
extern void fn_11_41E04(void);
extern void fn_11_41F98(void);
extern void fn_80015AB8(void);
extern void fn_8001DB04(void);
extern void fn_8015D214(void);
extern void fn_8015E8A8(void);
extern void fn_8015EAE8(void);
extern void fn_8015ECE4(void);
extern void fn_8015F1BC(void);

asm void fn_11_17758(void) {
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
    stw r31, -0x24(r12)
    stw r30, -0x28(r12)
    stw r29, -0x2c(r12)
    mr r30, r3
    lwz r31, 0x10(r3)
    lwz r3, 0x0(r31)
    addis r0, r3, 0x1
    cmplwi r0, 0xffff
    bne L_000177AC
    li r3, 0x0
    b L_000185C4
    L_000177AC:
    lha r0, 0xde(r31)
    cmpwi r0, 0x0
    bgt L_000177C0
    li r3, 0x0
    b L_000185C4
    L_000177C0:
    cmplwi r4, 0x0
    bne L_000177E8
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_000185C0
    li r0, 0x1
    li r3, 0x1
    stw r0, 0x8(r30)
    stb r0, 0xc(r30)
    b L_000185C4
    L_000177E8:
    cmplwi r4, 0x1
    bne L_00017898
    lwz r0, 0x0(r5)
    cmpwi r0, 0x2
    bne L_00017838
    lhz r0, 0x6(r31)
    li r3, 0x1
    ori r0, r0, 0x2
    sth r0, 0x6(r31)
    lwz r4, 0x1a0(r31)
    lhz r0, 0x6(r4)
    ori r0, r0, 0x2
    sth r0, 0x6(r4)
    lfs f0, 0x80(r31)
    stfs f0, 0x150(r31)
    lfs f0, 0x84(r31)
    stfs f0, 0x154(r31)
    lfs f0, 0x88(r31)
    stfs f0, 0x158(r31)
    b L_000185C4
    L_00017838:
    cmpwi r0, 0x3
    bne L_000185C0
    lis r3, lbl_11_rodata_E90@ha
    lfs f3, 0x124(r31)
    lfs f2, lbl_11_rodata_E90@l(r3)
    fcmpo cr0, f3, f2
    bge L_00017890
    lis r4, lbl_80385B00@ha
    lis r3, lbl_11_rodata_E94@ha
    lfs f1, lbl_80385B00@l(r4)
    lfs f0, lbl_11_rodata_E94@l(r3)
    fmadds f0, f1, f0, f3
    stfs f0, 0x124(r31)
    lfs f0, 0x124(r31)
    fcmpo cr0, f0, f2
    cror eq, gt, eq
    bne L_00017890
    stfs f2, 0x124(r31)
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r30)
    stb r0, 0xc(r30)
    L_00017890:
    li r3, 0x1
    b L_000185C4
    L_00017898:
    cmplwi r4, 0x2
    bne L_00017BC8
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_000178C4
    lis r4, lbl_11_rodata_E98@ha
    li r3, 0x1
    lfs f0, lbl_11_rodata_E98@l(r4)
    stfs f0, 0x13c(r31)
    stfs f0, 0x134(r31)
    b L_000185C4
    L_000178C4:
    cmpwi r0, 0x3
    bne L_000185C0
    li r3, 0x0
    bl fn_8001DB04
    mr. r29, r3
    beq L_0001793C
    lbz r0, 0x4(r29)
    cmplwi r0, 0x5
    beq L_000178F8
    cmplwi r0, 0x7
    beq L_000178F8
    li r29, 0x0
    b L_0001793C
    L_000178F8:
    lwz r3, 0x11c(r31)
    addi r4, r1, 0xa0
    addi r5, r1, 0x30
    addi r6, r1, 0x34
    bl fn_11_3C948
    cmpwi r3, 0x0
    blt L_0001793C
    addi r3, r1, 0xac
    addi r4, r1, 0xa0
    addi r5, r29, 0x80
    bl fn_8015E8A8
    addi r3, r1, 0xac
    bl fn_8015ECE4
    lfs f0, 0x30(r1)
    fcmpo cr0, f1, f0
    ble L_0001793C
    li r29, 0x0
    L_0001793C:
    cmplwi r29, 0x0
    bne L_00017958
    li r3, 0x6
    li r0, 0x1
    stw r3, 0x8(r30)
    stb r0, 0xc(r30)
    b L_00017968
    L_00017958:
    addi r3, r1, 0x150
    addi r4, r29, 0x80
    addi r5, r31, 0x80
    bl fn_8015E8A8
    L_00017968:
    lfs f1, 0x150(r1)
    lfs f2, 0x158(r1)
    bl fn_8015F1BC
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r3, 0x164(r1)
    lis r4, lbl_11_rodata_EB8@ha
    lfd f2, lbl_11_rodata_EB8@l(r4)
    stw r0, 0x160(r1)
    lfd f0, 0x160(r1)
    stw r0, 0x168(r1)
    fsubs f0, f0, f2
    stfs f0, 0x128(r31)
    lwz r0, 0x94(r31)
    lfs f1, 0x128(r31)
    xoris r0, r0, 0x8000
    stw r0, 0x16c(r1)
    lfd f0, 0x168(r1)
    fsubs f0, f0, f2
    fsubs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x170(r1)
    lwz r0, 0x174(r1)
    clrlwi r4, r0, 16
    cmpwi r4, 0x2000
    ble L_00017A38
    lis r3, 0x1
    subi r0, r3, 0x2000
    cmpw r4, r0
    bge L_00017A38
    lis r4, lbl_80385AF8@ha
    lwz r3, 0x11c(r31)
    addi r5, r4, lbl_80385AF8@l
    li r4, 0xe
    lfs f31, 0x0(r5)
    bl fn_11_38D38
    fdivs f2, f1, f31
    lis r3, lbl_11_rodata_E98@ha
    lfs f1, 0x140(r31)
    lfs f0, lbl_11_rodata_E98@l(r3)
    fdivs f2, f2, f31
    fsubs f1, f1, f2
    stfs f1, 0x140(r31)
    lfs f1, 0x140(r31)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00017A64
    li r3, 0x4
    li r0, 0x1
    stw r3, 0x8(r30)
    stb r0, 0xc(r30)
    b L_00017A64
    L_00017A38:
    lis r4, lbl_80385AF8@ha
    lwz r3, 0x11c(r31)
    addi r5, r4, lbl_80385AF8@l
    li r4, 0xe
    lfs f31, 0x0(r5)
    bl fn_11_38D38
    fdivs f1, f1, f31
    lfs f0, 0x140(r31)
    fdivs f1, f1, f31
    fadds f0, f0, f1
    stfs f0, 0x140(r31)
    L_00017A64:
    lwz r3, 0x11c(r31)
    li r4, 0x5
    bl fn_11_38D38
    lis r4, lbl_80385AF8@ha
    lwz r3, 0x11c(r31)
    addi r5, r4, lbl_80385AF8@l
    li r4, 0x9
    lfs f0, 0x0(r5)
    fdivs f31, f1, f0
    bl fn_11_38D38
    lis r3, lbl_11_rodata_E9C@ha
    lis r0, 0x4330
    addi r5, r3, lbl_11_rodata_E9C@l
    lis r4, lbl_11_rodata_EA0@ha
    lfs f0, 0x0(r5)
    addi r5, r4, lbl_11_rodata_EA0@l
    lis r3, lbl_80385AF8@ha
    lfs f2, 0x0(r5)
    fmuls f3, f0, f1
    addi r4, r3, lbl_80385AF8@l
    lfs f0, 0x128(r31)
    lis r3, lbl_11_rodata_EB8@ha
    lfs f1, 0x140(r31)
    fdivs f4, f3, f2
    lfs f3, 0x0(r4)
    lfd f2, lbl_11_rodata_EB8@l(r3)
    stw r0, 0x168(r1)
    lwz r3, 0x94(r31)
    fdivs f3, f4, f3
    fctiwz f3, f3
    fctiwz f0, f0
    fsubs f1, f31, f1
    stfd f3, 0x170(r1)
    lwz r0, 0x174(r1)
    stfd f0, 0x178(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x16c(r1)
    lwz r4, 0x17c(r1)
    lfd f0, 0x168(r1)
    fsubs f0, f0, f2
    fmuls f0, f0, f1
    fdivs f0, f0, f31
    fctiwz f0, f0
    stfd f0, 0x160(r1)
    lwz r5, 0x164(r1)
    bl fn_11_416B8
    stw r3, 0x94(r31)
    lfs f0, 0x140(r31)
    fcmpo cr0, f0, f31
    ble L_00017B30
    stfs f31, 0x140(r31)
    L_00017B30:
    lis r4, lbl_11_rodata_E98@ha
    addi r3, r31, 0x40
    lfs f0, lbl_11_rodata_E98@l(r4)
    stfs f0, 0x144(r1)
    stfs f0, 0x140(r1)
    lfs f0, 0x140(r31)
    stfs f0, 0x148(r1)
    bl fn_8015D214
    addi r3, r1, 0x140
    mr r4, r3
    bl fn_8015EAE8
    lfs f0, 0x140(r1)
    stfs f0, 0x320(r31)
    lfs f0, 0x148(r1)
    stfs f0, 0x328(r31)
    lhz r0, 0x122(r31)
    clrlwi. r0, r0, 31
    beq L_00017BB4
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_E90@ha
    lfs f2, 0x13c(r31)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_11_rodata_E90@l(r3)
    fadds f1, f2, f1
    stfs f1, 0x13c(r31)
    lfs f1, 0x13c(r31)
    fcmpo cr0, f1, f0
    ble L_00017BC0
    li r3, 0x5
    li r0, 0x1
    stw r3, 0x8(r30)
    stb r0, 0xc(r30)
    b L_00017BC0
    L_00017BB4:
    lis r3, lbl_11_rodata_E98@ha
    lfs f0, lbl_11_rodata_E98@l(r3)
    stfs f0, 0x13c(r31)
    L_00017BC0:
    li r3, 0x1
    b L_000185C4
    L_00017BC8:
    cmplwi r4, 0x3
    bne L_00017C94
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_00017BF0
    lis r4, lbl_11_rodata_EA4@ha
    li r3, 0x1
    lfs f0, lbl_11_rodata_EA4@l(r4)
    stfs f0, 0x134(r31)
    b L_000185C4
    L_00017BF0:
    cmpwi r0, 0x3
    bne L_000185C0
    lis r3, lbl_11_rodata_E98@ha
    li r4, 0x5
    lfs f0, lbl_11_rodata_E98@l(r3)
    stfs f0, 0x134(r1)
    stfs f0, 0x130(r1)
    lwz r3, 0x11c(r31)
    bl fn_11_38D38
    lis r3, lbl_80385AF8@ha
    fneg f1, f1
    addi r4, r3, lbl_80385AF8@l
    addi r3, r31, 0x40
    lfs f0, 0x0(r4)
    fdivs f0, f1, f0
    stfs f0, 0x138(r1)
    bl fn_8015D214
    addi r3, r1, 0x130
    mr r4, r3
    bl fn_8015EAE8
    lfs f0, 0x130(r1)
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_E98@ha
    stfs f0, 0x320(r31)
    lfs f0, lbl_11_rodata_E98@l(r3)
    lfs f1, 0x138(r1)
    stfs f1, 0x328(r31)
    lfs f2, 0x134(r31)
    lfs f1, lbl_80385B08@l(r4)
    fsubs f1, f2, f1
    stfs f1, 0x134(r31)
    lfs f1, 0x134(r31)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00017C8C
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r30)
    stb r0, 0xc(r30)
    L_00017C8C:
    li r3, 0x1
    b L_000185C4
    L_00017C94:
    cmplwi r4, 0x4
    bne L_00017E48
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_00017CBC
    lis r4, lbl_11_rodata_E98@ha
    li r3, 0x1
    lfs f0, lbl_11_rodata_E98@l(r4)
    stfs f0, 0x140(r31)
    b L_000185C4
    L_00017CBC:
    cmpwi r0, 0x3
    bne L_000185C0
    li r3, 0x0
    bl fn_8001DB04
    mr. r29, r3
    beq L_00017D34
    lbz r0, 0x4(r29)
    cmplwi r0, 0x5
    beq L_00017CF0
    cmplwi r0, 0x7
    beq L_00017CF0
    li r29, 0x0
    b L_00017D34
    L_00017CF0:
    lwz r3, 0x11c(r31)
    addi r4, r1, 0x88
    addi r5, r1, 0x28
    addi r6, r1, 0x2c
    bl fn_11_3C948
    cmpwi r3, 0x0
    blt L_00017D34
    addi r3, r1, 0x94
    addi r4, r1, 0x88
    addi r5, r29, 0x80
    bl fn_8015E8A8
    addi r3, r1, 0x94
    bl fn_8015ECE4
    lfs f0, 0x28(r1)
    fcmpo cr0, f1, f0
    ble L_00017D34
    li r29, 0x0
    L_00017D34:
    lis r3, lbl_11_rodata_E98@ha
    cmplwi r29, 0x0
    lfs f0, lbl_11_rodata_E98@l(r3)
    stfs f0, 0x328(r31)
    stfs f0, 0x320(r31)
    bne L_00017D60
    li r3, 0x6
    li r0, 0x1
    stw r3, 0x8(r30)
    stb r0, 0xc(r30)
    b L_00017D70
    L_00017D60:
    addi r3, r1, 0x120
    addi r4, r29, 0x80
    addi r5, r31, 0x80
    bl fn_8015E8A8
    L_00017D70:
    lfs f1, 0x120(r1)
    lfs f2, 0x128(r1)
    bl fn_8015F1BC
    clrlwi r3, r3, 16
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    lis r4, lbl_11_rodata_EB8@ha
    stw r3, 0x17c(r1)
    lfd f1, lbl_11_rodata_EB8@l(r4)
    li r4, 0x9
    stw r0, 0x178(r1)
    lfd f0, 0x178(r1)
    fsubs f0, f0, f1
    stfs f0, 0x128(r31)
    lwz r3, 0x11c(r31)
    bl fn_11_38D38
    lis r3, lbl_11_rodata_E9C@ha
    lfs f0, 0x128(r31)
    addi r5, r3, lbl_11_rodata_E9C@l
    lis r4, lbl_11_rodata_EA0@ha
    lfs f2, 0x0(r5)
    fctiwz f0, f0
    lis r3, lbl_80385AF8@ha
    fmuls f3, f2, f1
    lfs f2, lbl_11_rodata_EA0@l(r4)
    lfs f1, lbl_80385AF8@l(r3)
    stfd f0, 0x168(r1)
    fdivs f2, f3, f2
    lwz r3, 0x94(r31)
    lwz r4, 0x16c(r1)
    fdivs f0, f2, f1
    fctiwz f0, f0
    stfd f0, 0x170(r1)
    lwz r5, 0x174(r1)
    bl fn_11_416B8
    stw r3, 0x94(r31)
    lis r0, 0x4330
    lis r3, lbl_11_rodata_EB8@ha
    lwz r4, 0x94(r31)
    stw r0, 0x160(r1)
    xoris r0, r4, 0x8000
    lfd f2, lbl_11_rodata_EB8@l(r3)
    stw r0, 0x164(r1)
    lfs f0, 0x128(r31)
    lfd f1, 0x160(r1)
    fsubs f1, f1, f2
    fcmpu cr0, f1, f0
    bne L_00017E40
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r30)
    stb r0, 0xc(r30)
    L_00017E40:
    li r3, 0x1
    b L_000185C4
    L_00017E48:
    cmplwi r4, 0x5
    bne L_00018088
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_00017F4C
    li r3, 0x0
    bl fn_8001DB04
    mr. r29, r3
    beq L_00017ECC
    lbz r0, 0x4(r29)
    cmplwi r0, 0x5
    beq L_00017E88
    cmplwi r0, 0x7
    beq L_00017E88
    li r29, 0x0
    b L_00017ECC
    L_00017E88:
    lwz r3, 0x11c(r31)
    addi r4, r1, 0x70
    addi r5, r1, 0x20
    addi r6, r1, 0x24
    bl fn_11_3C948
    cmpwi r3, 0x0
    blt L_00017ECC
    addi r3, r1, 0x7c
    addi r4, r1, 0x70
    addi r5, r29, 0x80
    bl fn_8015E8A8
    addi r3, r1, 0x7c
    bl fn_8015ECE4
    lfs f0, 0x20(r1)
    fcmpo cr0, f1, f0
    ble L_00017ECC
    li r29, 0x0
    L_00017ECC:
    cmplwi r29, 0x0
    bne L_00017EE8
    li r3, 0x6
    li r0, 0x1
    stw r3, 0x8(r30)
    stb r0, 0xc(r30)
    b L_00017EF8
    L_00017EE8:
    addi r3, r1, 0x110
    addi r4, r29, 0x80
    addi r5, r31, 0x80
    bl fn_8015E8A8
    L_00017EF8:
    li r3, 0x3
    bl fn_80015AB8
    lfs f1, 0x110(r1)
    mr r30, r3
    lfs f2, 0x118(r1)
    bl fn_8015F1BC
    addi r4, r30, -0x8000
    lis r0, 0x4330
    add r4, r3, r4
    lis r3, lbl_11_rodata_EB8@ha
    clrlwi r4, r4, 16
    stw r0, 0x178(r1)
    xoris r0, r4, 0x8000
    addi r4, r3, lbl_11_rodata_EB8@l
    stw r0, 0x17c(r1)
    li r3, 0x1
    lfd f1, 0x0(r4)
    lfd f0, 0x178(r1)
    fsubs f0, f0, f1
    stfs f0, 0x128(r31)
    b L_000185C4
    L_00017F4C:
    cmpwi r0, 0x3
    bne L_000185C0
    lis r4, lbl_80385AF8@ha
    lwz r3, 0x11c(r31)
    addi r5, r4, lbl_80385AF8@l
    li r4, 0xe
    lfs f31, 0x0(r5)
    bl fn_11_38D38
    fdivs f1, f1, f31
    lfs f0, 0x140(r31)
    li r4, 0x5
    fdivs f1, f1, f31
    fadds f0, f0, f1
    stfs f0, 0x140(r31)
    lwz r3, 0x11c(r31)
    bl fn_11_38D38
    lis r3, lbl_80385AF8@ha
    lfs f0, 0x140(r31)
    lfs f2, lbl_80385AF8@l(r3)
    fdivs f1, f1, f2
    fcmpo cr0, f0, f1
    ble L_00017FA8
    stfs f1, 0x140(r31)
    L_00017FA8:
    lis r4, lbl_11_rodata_E98@ha
    addi r3, r31, 0x40
    lfs f0, lbl_11_rodata_E98@l(r4)
    stfs f0, 0x104(r1)
    stfs f0, 0x100(r1)
    lfs f0, 0x140(r31)
    stfs f0, 0x108(r1)
    bl fn_8015D214
    addi r3, r1, 0x100
    mr r4, r3
    bl fn_8015EAE8
    lfs f0, 0x100(r1)
    li r4, 0x9
    stfs f0, 0x320(r31)
    lfs f0, 0x108(r1)
    stfs f0, 0x328(r31)
    lwz r3, 0x11c(r31)
    bl fn_11_38D38
    lis r3, lbl_11_rodata_E9C@ha
    lfs f0, 0x128(r31)
    addi r5, r3, lbl_11_rodata_E9C@l
    lis r4, lbl_11_rodata_EA0@ha
    lfs f2, 0x0(r5)
    fctiwz f0, f0
    lis r3, lbl_80385AF8@ha
    fmuls f3, f2, f1
    lfs f2, lbl_11_rodata_EA0@l(r4)
    lfs f1, lbl_80385AF8@l(r3)
    stfd f0, 0x170(r1)
    fdivs f2, f3, f2
    lwz r3, 0x94(r31)
    lwz r4, 0x174(r1)
    fdivs f0, f2, f1
    fctiwz f0, f0
    stfd f0, 0x178(r1)
    lwz r5, 0x17c(r1)
    bl fn_11_416B8
    stw r3, 0x94(r31)
    lis r0, 0x4330
    lis r3, lbl_11_rodata_EB8@ha
    lwz r4, 0x94(r31)
    stw r0, 0x168(r1)
    xoris r0, r4, 0x8000
    lfd f2, lbl_11_rodata_EB8@l(r3)
    stw r0, 0x16c(r1)
    lfs f0, 0x128(r31)
    lfd f1, 0x168(r1)
    fsubs f1, f1, f2
    fcmpu cr0, f1, f0
    bne L_00018080
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r30)
    stb r0, 0xc(r30)
    L_00018080:
    li r3, 0x1
    b L_000185C4
    L_00018088:
    cmplwi r4, 0x6
    bne L_000184B0
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_000180B4
    lis r4, lbl_11_rodata_E98@ha
    li r3, 0x1
    lfs f0, lbl_11_rodata_E98@l(r4)
    stfs f0, 0x134(r31)
    stfs f0, 0x138(r31)
    b L_000185C4
    L_000180B4:
    cmpwi r0, 0x3
    bne L_000185C0
    lwz r3, 0x11c(r31)
    addi r4, r1, 0xe0
    addi r5, r1, 0x3c
    addi r6, r1, 0x38
    bl fn_11_3C948
    cmpwi r3, 0x0
    blt L_000180E8
    addi r3, r1, 0xf0
    addi r4, r1, 0xe0
    addi r5, r31, 0x80
    bl fn_8015E8A8
    L_000180E8:
    lfs f1, 0xf0(r1)
    lfs f2, 0xf8(r1)
    bl fn_8015F1BC
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    lis r4, lbl_11_rodata_EB8@ha
    stw r3, 0x17c(r1)
    addi r5, r4, lbl_11_rodata_EB8@l
    lis r3, lbl_11_rodata_E98@ha
    stw r0, 0x178(r1)
    addi r4, r3, lbl_11_rodata_E98@l
    lfd f2, 0x0(r5)
    addi r3, r1, 0xf0
    lfd f1, 0x178(r1)
    lfs f0, 0x0(r4)
    fsubs f1, f1, f2
    stfs f1, 0x128(r31)
    stfs f0, 0xf4(r1)
    bl fn_8015ECE4
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_EA8@ha
    lfs f3, 0x138(r31)
    fmr f31, f1
    lfs f2, lbl_80385B08@l(r4)
    lfs f0, lbl_11_rodata_EA8@l(r3)
    fadds f1, f3, f2
    fcmpo cr0, f31, f0
    stfs f1, 0x138(r31)
    blt L_00018174
    lis r3, lbl_11_rodata_EAC@ha
    lfs f1, 0x138(r31)
    lfs f0, lbl_11_rodata_EAC@l(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_000182CC
    L_00018174:
    lis r4, lbl_11_rodata_EAC@ha
    lis r3, lbl_80385AF8@ha
    addi r5, r4, lbl_11_rodata_EAC@l
    lfs f0, 0x0(r5)
    li r4, 0xe
    stfs f0, 0x138(r31)
    lfs f30, lbl_80385AF8@l(r3)
    lwz r3, 0x11c(r31)
    bl fn_11_38D38
    fdivs f2, f1, f30
    lis r3, lbl_11_rodata_E98@ha
    lfs f1, 0x140(r31)
    lfs f0, lbl_11_rodata_E98@l(r3)
    fdivs f2, f2, f30
    fsubs f1, f1, f2
    stfs f1, 0x140(r31)
    lfs f1, 0x140(r31)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_000182F8
    li r3, 0x0
    bl fn_8001DB04
    lis r3, lbl_11_rodata_E98@ha
    lis r0, 0x4330
    addi r4, r3, lbl_11_rodata_E98@l
    stw r0, 0x178(r1)
    lfs f3, 0x0(r4)
    lis r3, lbl_11_rodata_EB8@ha
    addi r5, r3, lbl_11_rodata_EB8@l
    lis r4, lbl_80385B08@ha
    stfs f3, 0x140(r31)
    lis r3, lbl_11_rodata_EA8@ha
    lfd f2, 0x0(r5)
    lhz r5, 0x122(r31)
    lfs f0, lbl_11_rodata_EA8@l(r3)
    ori r0, r5, 0x1000
    sth r0, 0x122(r31)
    lhz r0, 0x6(r31)
    rlwinm r0, r0, 0, 31, 29
    sth r0, 0x6(r31)
    lwz r0, 0x94(r31)
    xoris r0, r0, 0x8000
    stw r0, 0x17c(r1)
    lfd f1, 0x178(r1)
    fsubs f1, f1, f2
    stfs f1, 0x128(r31)
    lfs f2, 0x134(r31)
    lfs f1, lbl_80385B08@l(r4)
    fadds f1, f2, f1
    stfs f1, 0x134(r31)
    lfs f1, 0x134(r31)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_000182F8
    lfs f0, 0x140(r31)
    fcmpu cr0, f3, f0
    bne L_000182F8
    lwz r3, 0x11c(r31)
    li r4, 0x3
    bl fn_11_38D38
    lfs f2, 0x148(r31)
    fcmpo cr0, f2, f1
    bge L_000182F8
    lis r3, lbl_11_rodata_E98@ha
    lfs f0, lbl_11_rodata_E98@l(r3)
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne L_000182F8
    addi r3, r31, 0x80
    bl fn_11_41F98
    cmpwi r3, 0x1
    bne L_000182F8
    lis r4, lbl_11_rodata_E98@ha
    addi r3, r1, 0xc0
    lfs f0, lbl_11_rodata_E98@l(r4)
    addi r5, r31, 0x40
    stfs f0, 0x134(r31)
    lwz r4, 0x1a0(r31)
    lwz r4, 0xc0(r4)
    bl fn_11_41E04
    mr r3, r31
    addi r4, r1, 0xc0
    addi r5, r31, 0x40
    li r6, 0x54
    bl fn_11_185F4
    b L_000182F8
    L_000182CC:
    lis r4, lbl_80385AF8@ha
    lwz r3, 0x11c(r31)
    addi r5, r4, lbl_80385AF8@l
    li r4, 0xe
    lfs f30, 0x0(r5)
    bl fn_11_38D38
    fdivs f1, f1, f30
    lfs f0, 0x140(r31)
    fdivs f1, f1, f30
    fadds f0, f0, f1
    stfs f0, 0x140(r31)
    L_000182F8:
    lwz r3, 0x11c(r31)
    li r4, 0x5
    bl fn_11_38D38
    lis r3, lbl_80385AF8@ha
    lis r4, lbl_11_rodata_EA8@ha
    addi r5, r3, lbl_80385AF8@l
    lfs f2, lbl_11_rodata_EA8@l(r4)
    lfs f0, 0x0(r5)
    lis r3, lbl_11_rodata_EAC@ha
    fdivs f1, f1, f0
    lfs f0, lbl_11_rodata_EAC@l(r3)
    fdivs f1, f1, f2
    fcmpo cr0, f31, f0
    bge L_0001833C
    lis r3, lbl_11_rodata_EB0@ha
    lfs f0, lbl_11_rodata_EB0@l(r3)
    fmuls f1, f1, f0
    L_0001833C:
    lfs f0, 0x140(r31)
    fcmpo cr0, f0, f1
    ble L_0001834C
    stfs f1, 0x140(r31)
    L_0001834C:
    lwz r3, 0x11c(r31)
    li r4, 0x9
    bl fn_11_38D38
    lis r3, lbl_11_rodata_E9C@ha
    lis r0, 0x4330
    addi r5, r3, lbl_11_rodata_E9C@l
    lis r4, lbl_11_rodata_EA0@ha
    lfs f0, 0x0(r5)
    lis r3, lbl_80385AF8@ha
    addi r5, r3, lbl_80385AF8@l
    stw r0, 0x170(r1)
    fmuls f2, f0, f1
    lfs f1, lbl_11_rodata_EA0@l(r4)
    lfs f0, 0x128(r31)
    lis r4, lbl_11_rodata_EB8@ha
    lfs f3, 0x0(r5)
    lis r3, lbl_11_rodata_EB4@ha
    fdivs f4, f2, f1
    lfs f1, lbl_11_rodata_EB4@l(r3)
    lfd f2, lbl_11_rodata_EB8@l(r4)
    lwz r3, 0x94(r31)
    fdivs f3, f4, f3
    fctiwz f3, f3
    fctiwz f0, f0
    stfd f3, 0x178(r1)
    lwz r5, 0x17c(r1)
    stfd f0, 0x160(r1)
    xoris r0, r5, 0x8000
    stw r0, 0x174(r1)
    lwz r4, 0x164(r1)
    lfd f0, 0x170(r1)
    fsubs f0, f0, f2
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x168(r1)
    lwz r5, 0x16c(r1)
    bl fn_11_416B8
    lis r4, lbl_11_rodata_E98@ha
    stw r3, 0x94(r31)
    lfs f0, lbl_11_rodata_E98@l(r4)
    addi r3, r31, 0x40
    stfs f0, 0xd4(r1)
    stfs f0, 0xd0(r1)
    lfs f0, 0x140(r31)
    stfs f0, 0xd8(r1)
    bl fn_8015D214
    addi r3, r1, 0xd0
    mr r4, r3
    bl fn_8015EAE8
    lfs f0, 0xd0(r1)
    li r3, 0x0
    stfs f0, 0x320(r31)
    lfs f0, 0xd8(r1)
    stfs f0, 0x328(r31)
    bl fn_8001DB04
    mr. r29, r3
    beq L_00018490
    lbz r0, 0x4(r29)
    cmplwi r0, 0x5
    beq L_0001844C
    cmplwi r0, 0x7
    beq L_0001844C
    li r29, 0x0
    b L_00018490
    L_0001844C:
    lwz r3, 0x11c(r31)
    addi r4, r1, 0x58
    addi r5, r1, 0x18
    addi r6, r1, 0x1c
    bl fn_11_3C948
    cmpwi r3, 0x0
    blt L_00018490
    addi r3, r1, 0x64
    addi r4, r1, 0x58
    addi r5, r29, 0x80
    bl fn_8015E8A8
    addi r3, r1, 0x64
    bl fn_8015ECE4
    lfs f0, 0x18(r1)
    fcmpo cr0, f1, f0
    ble L_00018490
    li r29, 0x0
    L_00018490:
    cmplwi r29, 0x0
    beq L_000184A8
    li r3, 0x7
    li r0, 0x1
    stw r3, 0x8(r30)
    stb r0, 0xc(r30)
    L_000184A8:
    li r3, 0x1
    b L_000185C4
    L_000184B0:
    cmplwi r4, 0x7
    bne L_000185B8
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_000184D8
    lhz r0, 0x122(r31)
    li r3, 0x1
    rlwinm r0, r0, 0, 20, 18
    sth r0, 0x122(r31)
    b L_000185C4
    L_000184D8:
    cmpwi r0, 0x2
    bne L_000184F4
    lhz r0, 0x6(r31)
    li r3, 0x1
    ori r0, r0, 0x2
    sth r0, 0x6(r31)
    b L_000185C4
    L_000184F4:
    cmpwi r0, 0x3
    bne L_000185C0
    li r3, 0x0
    bl fn_8001DB04
    mr. r29, r3
    beq L_0001856C
    lbz r0, 0x4(r29)
    cmplwi r0, 0x5
    beq L_00018528
    cmplwi r0, 0x7
    beq L_00018528
    li r29, 0x0
    b L_0001856C
    L_00018528:
    lwz r3, 0x11c(r31)
    addi r4, r1, 0x40
    addi r5, r1, 0x10
    addi r6, r1, 0x14
    bl fn_11_3C948
    cmpwi r3, 0x0
    blt L_0001856C
    addi r3, r1, 0x4c
    addi r4, r1, 0x40
    addi r5, r29, 0x80
    bl fn_8015E8A8
    addi r3, r1, 0x4c
    bl fn_8015ECE4
    lfs f0, 0x10(r1)
    fcmpo cr0, f1, f0
    ble L_0001856C
    li r29, 0x0
    L_0001856C:
    cmplwi r29, 0x0
    bne L_00018588
    li r3, 0x6
    li r0, 0x1
    stw r3, 0x8(r30)
    stb r0, 0xc(r30)
    b L_000185B0
    L_00018588:
    lis r3, lbl_11_rodata_E98@ha
    lfs f1, 0x1a8(r31)
    lfs f0, lbl_11_rodata_E98@l(r3)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_000185B0
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r30)
    stb r0, 0xc(r30)
    L_000185B0:
    li r3, 0x1
    b L_000185C4
    L_000185B8:
    li r3, 0x0
    b L_000185C4
    L_000185C0:
    li r3, 0x0
    L_000185C4:
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lfd f31, -0x10(r10)
    psq_l f30, -0x18(r10), 0, 0
    lfd f30, -0x20(r10)
    lwz r31, -0x24(r10)
    lwz r30, -0x28(r10)
    lwz r0, 0x4(r10)
    lwz r29, -0x2c(r10)
    mtlr r0
    mr r1, r10
    blr
}
