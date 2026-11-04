#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 lbl_11_rodata_1000[];
extern u8 lbl_11_rodata_1008[];
extern u8 lbl_11_rodata_FD0[];
extern u8 lbl_11_rodata_FD4[];
extern u8 lbl_11_rodata_FD8[];
extern u8 lbl_11_rodata_FDC[];
extern u8 lbl_11_rodata_FE0[];
extern u8 lbl_11_rodata_FE4[];
extern u8 lbl_11_rodata_FE8[];
extern u8 lbl_11_rodata_FEC[];
extern u8 lbl_11_rodata_FF0[];
extern u8 lbl_11_rodata_FF4[];
extern u8 lbl_11_rodata_FF8[];
extern u8 lbl_11_rodata_FFC[];
extern u8 lbl_802A2B50[];
extern u8 lbl_80385AF8[];
extern u8 lbl_80385AFC[];
extern u8 lbl_80385B00[];
extern u8 lbl_80385B08[];
extern void fn_11_38D38(void);
extern void fn_11_416B8(void);
extern void fn_8001DB04(void);
extern void fn_80020510(void);
extern void fn_80026310(void);
extern void fn_80094B80(void);
extern void fn_8015E8A8(void);
extern void fn_8015E8DC(void);
extern void fn_8015E904(void);
extern void fn_8015ECE4(void);
extern void fn_8015EFD0(void);
extern void fn_8015F068(void);
extern void fn_8015F1BC(void);

asm void fn_11_1D6D0(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0xb0
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stfd f30, -0x20(r12)
    psq_st f30, -0x18(r12), 0, 0
    stw r31, -0x24(r12)
    stw r30, -0x28(r12)
    mr r30, r3
    lwz r31, 0x10(r3)
    lwz r3, 0x0(r31)
    addis r0, r3, 0x1
    cmplwi r0, 0xffff
    bne L_0001D720
    li r3, 0x0
    b L_0001DFF0
    L_0001D720:
    lha r0, 0xde(r31)
    cmpwi r0, 0x0
    bgt L_0001D734
    li r3, 0x0
    b L_0001DFF0
    L_0001D734:
    cmplwi r4, 0x0
    bne L_0001D75C
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_0001DFEC
    li r0, 0x1
    li r3, 0x1
    stw r0, 0x8(r30)
    stb r0, 0xc(r30)
    b L_0001DFF0
    L_0001D75C:
    cmplwi r4, 0x1
    bne L_0001D824
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_0001D79C
    lwz r0, 0x188(r31)
    cmplwi r0, 0x0
    beq L_0001D794
    lis r4, lbl_11_rodata_FD0@ha
    addi r3, r31, 0x18c
    addi r5, r4, lbl_11_rodata_FD0@l
    li r4, 0x1
    lfs f1, 0x0(r5)
    bl fn_80094B80
    L_0001D794:
    li r3, 0x1
    b L_0001DFF0
    L_0001D79C:
    cmpwi r0, 0x2
    bne L_0001D7C4
    lis r4, lbl_11_rodata_FD4@ha
    li r3, 0x1
    lfs f0, lbl_11_rodata_FD4@l(r4)
    stfs f0, 0x130(r31)
    lhz r0, 0x6(r31)
    ori r0, r0, 0x2
    sth r0, 0x6(r31)
    b L_0001DFF0
    L_0001D7C4:
    cmpwi r0, 0x3
    bne L_0001DFEC
    lis r3, lbl_11_rodata_FD8@ha
    lfs f3, 0x124(r31)
    lfs f2, lbl_11_rodata_FD8@l(r3)
    fcmpo cr0, f3, f2
    bge L_0001D81C
    lis r4, lbl_80385B00@ha
    lis r3, lbl_11_rodata_FDC@ha
    lfs f1, lbl_80385B00@l(r4)
    lfs f0, lbl_11_rodata_FDC@l(r3)
    fmadds f0, f1, f0, f3
    stfs f0, 0x124(r31)
    lfs f0, 0x124(r31)
    fcmpo cr0, f0, f2
    cror eq, gt, eq
    bne L_0001D81C
    stfs f2, 0x124(r31)
    li r3, 0x4
    li r0, 0x1
    stw r3, 0x8(r30)
    stb r0, 0xc(r30)
    L_0001D81C:
    li r3, 0x1
    b L_0001DFF0
    L_0001D824:
    cmplwi r4, 0x4
    bne L_0001D8CC
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_0001D86C
    lis r3, lbl_11_rodata_FD4@ha
    lis r4, lbl_802A2B50@ha
    addi r5, r3, lbl_11_rodata_FD4@l
    lfs f0, 0x0(r5)
    li r3, 0x1
    stfs f0, 0x184(r31)
    lfsu f0, lbl_802A2B50@l(r4)
    stfs f0, 0x140(r31)
    lfs f0, 0x4(r4)
    stfs f0, 0x144(r31)
    lfs f0, 0x8(r4)
    stfs f0, 0x148(r31)
    b L_0001DFF0
    L_0001D86C:
    cmpwi r0, 0x3
    bne L_0001DFEC
    li r3, 0x0
    bl fn_8001DB04
    mr. r4, r3
    beq L_0001D8C4
    addi r3, r1, 0x50
    addi r4, r4, 0x80
    addi r5, r31, 0x80
    bl fn_8015E8A8
    addi r3, r1, 0x50
    bl fn_8015ECE4
    fmr f30, f1
    lwz r3, 0x11c(r31)
    li r4, 0x4
    bl fn_11_38D38
    fcmpo cr0, f30, f1
    bge L_0001D8C4
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r30)
    stb r0, 0xc(r30)
    L_0001D8C4:
    li r3, 0x1
    b L_0001DFF0
    L_0001D8CC:
    cmplwi r4, 0x2
    bne L_0001DB38
    lwz r0, 0x0(r5)
    cmpwi r0, 0x3
    bne L_0001DFEC
    li r3, 0x0
    bl fn_8001DB04
    mr. r4, r3
    beq L_0001DABC
    addi r3, r1, 0x40
    addi r4, r4, 0x80
    addi r5, r31, 0x80
    bl fn_8015E8A8
    addi r3, r1, 0x40
    mr r4, r3
    bl fn_80020510
    lis r3, lbl_80385AF8@ha
    fmr f31, f1
    addi r4, r3, lbl_80385AF8@l
    lwz r3, 0x11c(r31)
    lfs f30, 0x0(r4)
    li r4, 0xe
    bl fn_11_38D38
    fdivs f0, f1, f30
    addi r3, r1, 0x40
    mr r4, r3
    fdivs f1, f0, f30
    bl fn_8015E8DC
    lfs f1, 0x140(r31)
    addi r3, r31, 0x140
    lfs f0, 0x40(r1)
    fadds f0, f1, f0
    stfs f0, 0x140(r31)
    lfs f1, 0x144(r31)
    lfs f0, 0x44(r1)
    fadds f0, f1, f0
    stfs f0, 0x144(r31)
    lfs f1, 0x148(r31)
    lfs f0, 0x48(r1)
    fadds f0, f1, f0
    stfs f0, 0x148(r31)
    bl fn_8015ECE4
    fmr f30, f1
    addi r3, r1, 0x40
    addi r4, r31, 0x140
    bl fn_8015E904
    lfs f1, 0x40(r1)
    lfs f2, 0x48(r1)
    bl fn_8015F1BC
    stw r3, 0x17c(r31)
    li r4, 0x6
    lwz r3, 0x11c(r31)
    bl fn_11_38D38
    lis r3, lbl_80385AF8@ha
    lfs f0, lbl_80385AF8@l(r3)
    fdivs f1, f1, f0
    fcmpo cr0, f30, f1
    ble L_0001D9C4
    fmr f30, f1
    addi r3, r31, 0x140
    addi r4, r1, 0x40
    bl fn_8015E8DC
    L_0001D9C4:
    stfs f30, 0x184(r31)
    lis r3, lbl_80385AFC@ha
    addi r3, r3, lbl_80385AFC@l
    lis r4, 0x4330
    lwz r3, 0x0(r3)
    lis r5, lbl_11_rodata_FE0@ha
    lfs f1, lbl_11_rodata_FE0@l(r5)
    lis r5, lbl_11_rodata_1008@ha
    xoris r3, r3, 0x8000
    lfs f0, 0x184(r31)
    lwz r0, 0x180(r31)
    lis r6, lbl_11_rodata_FE4@ha
    stw r3, 0x64(r1)
    fmuls f2, f1, f0
    xoris r0, r0, 0x8000
    lfs f1, lbl_11_rodata_FE4@l(r6)
    stw r4, 0x60(r1)
    lis r3, lbl_11_rodata_FE8@ha
    fmuls f3, f2, f1
    stw r4, 0x68(r1)
    lis r4, lbl_80385B08@ha
    lfd f4, lbl_11_rodata_1008@l(r5)
    lfd f0, 0x60(r1)
    lfs f2, lbl_11_rodata_FE8@l(r3)
    lis r3, lbl_11_rodata_FD4@ha
    fsubs f1, f0, f4
    stw r0, 0x6c(r1)
    lfd f0, 0x68(r1)
    fmuls f3, f3, f1
    fsubs f1, f0, f4
    lfs f0, lbl_11_rodata_FD4@l(r3)
    fmadds f1, f3, f2, f1
    fctiwz f1, f1
    stfd f1, 0x70(r1)
    lwz r0, 0x74(r1)
    stw r0, 0x180(r31)
    lfs f2, 0x130(r31)
    lfs f1, lbl_80385B08@l(r4)
    fsubs f1, f2, f1
    stfs f1, 0x130(r31)
    lfs f1, 0x130(r31)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_0001DA78
    stfs f0, 0x130(r31)
    L_0001DA78:
    lis r3, lbl_11_rodata_FEC@ha
    lfs f0, lbl_11_rodata_FEC@l(r3)
    fcmpo cr0, f31, f0
    bge L_0001DACC
    lhz r0, 0x122(r31)
    rlwinm. r0, r0, 0, 24, 24
    beq L_0001DACC
    lis r3, lbl_11_rodata_FD4@ha
    lfs f0, 0x130(r31)
    lfs f1, lbl_11_rodata_FD4@l(r3)
    fcmpu cr0, f1, f0
    bne L_0001DACC
    li r3, 0x5
    li r0, 0x1
    stw r3, 0x8(r30)
    stb r0, 0xc(r30)
    b L_0001DACC
    L_0001DABC:
    li r3, 0x4
    li r0, 0x1
    stw r3, 0x8(r30)
    stb r0, 0xc(r30)
    L_0001DACC:
    addi r3, r1, 0x30
    addi r4, r31, 0x170
    addi r5, r31, 0x80
    bl fn_8015E8A8
    lis r4, lbl_11_rodata_FD4@ha
    addi r3, r1, 0x30
    lfs f0, lbl_11_rodata_FD4@l(r4)
    stfs f0, 0x34(r1)
    bl fn_8015ECE4
    fmr f31, f1
    lwz r3, 0x11c(r31)
    li r4, 0x5
    bl fn_11_38D38
    fmr f30, f1
    lwz r3, 0x11c(r31)
    li r4, 0x4
    bl fn_11_38D38
    fadds f0, f1, f30
    fcmpo cr0, f31, f0
    cror eq, gt, eq
    bne L_0001DB30
    li r3, 0x3
    li r0, 0x1
    stw r3, 0x8(r30)
    stb r0, 0xc(r30)
    L_0001DB30:
    li r3, 0x1
    b L_0001DFF0
    L_0001DB38:
    cmplwi r4, 0x5
    bne L_0001DC54
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_0001DB9C
    lwz r0, 0x188(r31)
    cmplwi r0, 0x0
    beq L_0001DB70
    lis r4, lbl_11_rodata_FD0@ha
    addi r3, r31, 0x18c
    addi r5, r4, lbl_11_rodata_FD0@l
    li r4, 0x1
    lfs f1, 0x0(r5)
    bl fn_80094B80
    L_0001DB70:
    lis r3, lbl_11_rodata_FD4@ha
    lis r4, lbl_11_rodata_FF0@ha
    addi r5, r3, lbl_11_rodata_FD4@l
    lfs f0, lbl_11_rodata_FF0@l(r4)
    lfs f1, 0x0(r5)
    li r3, 0x1
    stfs f1, 0x148(r31)
    stfs f1, 0x140(r31)
    stfs f1, 0x184(r31)
    stfs f0, 0x130(r31)
    b L_0001DFF0
    L_0001DB9C:
    cmpwi r0, 0x3
    bne L_0001DFEC
    li r3, 0x0
    bl fn_8001DB04
    mr. r4, r3
    beq L_0001DC3C
    addi r3, r1, 0x20
    addi r4, r4, 0x80
    addi r5, r31, 0x80
    bl fn_8015E8A8
    lfs f1, 0x20(r1)
    lfs f2, 0x28(r1)
    bl fn_8015F1BC
    stw r3, 0x12c(r31)
    lis r3, lbl_80385AFC@ha
    lwz r0, lbl_80385AFC@l(r3)
    lwz r3, 0x94(r31)
    slwi r0, r0, 11
    lwz r4, 0x12c(r31)
    srawi r0, r0, 8
    addze r5, r0
    bl fn_11_416B8
    stw r3, 0x94(r31)
    lis r3, lbl_80385B08@ha
    addi r4, r3, lbl_80385B08@l
    lfs f2, 0x130(r31)
    lis r3, lbl_11_rodata_FD4@ha
    lfs f1, 0x0(r4)
    lfs f0, lbl_11_rodata_FD4@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x130(r31)
    lfs f1, 0x130(r31)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_0001DC4C
    li r3, 0x6
    li r0, 0x1
    stw r3, 0x8(r30)
    stb r0, 0xc(r30)
    b L_0001DC4C
    L_0001DC3C:
    li r3, 0x3
    li r0, 0x1
    stw r3, 0x8(r30)
    stb r0, 0xc(r30)
    L_0001DC4C:
    li r3, 0x1
    b L_0001DFF0
    L_0001DC54:
    cmplwi r4, 0x6
    bne L_0001DD78
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_0001DCF4
    lis r4, lbl_11_rodata_FF4@ha
    lis r3, lbl_80385B08@ha
    lfs f1, lbl_11_rodata_FF4@l(r4)
    lfs f0, lbl_80385B08@l(r3)
    fmuls f0, f1, f0
    stfs f0, 0x144(r31)
    lwz r3, 0x94(r31)
    bl fn_8015F068
    lis r4, lbl_11_rodata_FF8@ha
    lis r3, lbl_80385B08@ha
    lfs f2, lbl_11_rodata_FF8@l(r4)
    lfs f0, lbl_80385B08@l(r3)
    fmuls f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x140(r31)
    lwz r3, 0x94(r31)
    bl fn_8015EFD0
    lis r3, lbl_11_rodata_FF8@ha
    lis r4, lbl_80385B08@ha
    addi r5, r3, lbl_11_rodata_FF8@l
    lfs f0, lbl_80385B08@l(r4)
    lfs f2, 0x0(r5)
    mr r3, r31
    addi r5, r31, 0x80
    li r4, 0x5
    fmuls f1, f2, f1
    li r6, 0x4c
    fmuls f0, f0, f1
    stfs f0, 0x148(r31)
    bl fn_80026310
    lis r4, lbl_11_rodata_FFC@ha
    li r3, 0x1
    lfs f0, lbl_11_rodata_FFC@l(r4)
    stfs f0, 0x130(r31)
    b L_0001DFF0
    L_0001DCF4:
    cmpwi r0, 0x2
    bne L_0001DD14
    lis r4, lbl_11_rodata_FD4@ha
    li r3, 0x1
    lfs f0, lbl_11_rodata_FD4@l(r4)
    stfs f0, 0x148(r31)
    stfs f0, 0x140(r31)
    b L_0001DFF0
    L_0001DD14:
    cmpwi r0, 0x3
    bne L_0001DFEC
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_FD4@ha
    lfs f2, 0x130(r31)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_11_rodata_FD4@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x130(r31)
    lfs f1, 0x130(r31)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_0001DD70
    lhz r0, 0x122(r31)
    rlwinm. r0, r0, 0, 24, 24
    beq L_0001DD70
    li r0, 0x2
    lis r3, lbl_11_rodata_FD8@ha
    stw r0, 0x8(r30)
    li r0, 0x1
    lfs f0, lbl_11_rodata_FD8@l(r3)
    stb r0, 0xc(r30)
    stfs f0, 0x130(r31)
    L_0001DD70:
    li r3, 0x1
    b L_0001DFF0
    L_0001DD78:
    cmplwi r4, 0x3
    bne L_0001DFE4
    lwz r0, 0x0(r5)
    cmpwi r0, 0x3
    bne L_0001DFEC
    addi r3, r1, 0x10
    addi r4, r31, 0x170
    addi r5, r31, 0x80
    bl fn_8015E8A8
    lis r4, lbl_11_rodata_FD4@ha
    addi r3, r1, 0x10
    lfs f0, lbl_11_rodata_FD4@l(r4)
    stfs f0, 0x14(r1)
    bl fn_8015ECE4
    lis r3, lbl_11_rodata_FD8@ha
    lfs f0, lbl_11_rodata_FD8@l(r3)
    fcmpo cr0, f1, f0
    bge L_0001DDD0
    li r3, 0x4
    li r0, 0x1
    stw r3, 0x8(r30)
    stb r0, 0xc(r30)
    L_0001DDD0:
    addi r3, r1, 0x10
    mr r4, r3
    bl fn_8015E904
    lis r3, lbl_11_rodata_1000@ha
    lis r4, lbl_80385B08@ha
    addi r5, r3, lbl_11_rodata_1000@l
    lfs f1, lbl_80385B08@l(r4)
    lfs f2, 0x0(r5)
    lis r3, lbl_80385AF8@ha
    addi r4, r3, lbl_80385AF8@l
    fmuls f1, f2, f1
    lfs f0, 0x0(r4)
    addi r3, r1, 0x10
    mr r4, r3
    fdivs f1, f1, f0
    bl fn_8015E8DC
    lfs f1, 0x140(r31)
    addi r3, r31, 0x140
    lfs f0, 0x10(r1)
    fadds f0, f1, f0
    stfs f0, 0x140(r31)
    lfs f1, 0x144(r31)
    lfs f0, 0x14(r1)
    fadds f0, f1, f0
    stfs f0, 0x144(r31)
    lfs f1, 0x148(r31)
    lfs f0, 0x18(r1)
    fadds f0, f1, f0
    stfs f0, 0x148(r31)
    bl fn_8015ECE4
    fmr f31, f1
    addi r3, r1, 0x10
    addi r4, r31, 0x140
    bl fn_8015E904
    lfs f1, 0x10(r1)
    lfs f2, 0x18(r1)
    bl fn_8015F1BC
    stw r3, 0x17c(r31)
    lis r5, lbl_11_rodata_FF8@ha
    lis r4, lbl_80385B08@ha
    lfs f1, lbl_11_rodata_FF8@l(r5)
    lfs f0, lbl_80385B08@l(r4)
    fmuls f1, f1, f0
    fcmpo cr0, f31, f1
    ble L_0001DE94
    fmr f31, f1
    addi r3, r31, 0x140
    addi r4, r1, 0x10
    bl fn_8015E8DC
    L_0001DE94:
    stfs f31, 0x184(r31)
    lis r3, lbl_80385AFC@ha
    addi r3, r3, lbl_80385AFC@l
    lis r4, 0x4330
    lwz r3, 0x0(r3)
    lis r5, lbl_11_rodata_FE0@ha
    lfs f1, lbl_11_rodata_FE0@l(r5)
    lis r5, lbl_11_rodata_1008@ha
    xoris r3, r3, 0x8000
    lfs f0, 0x184(r31)
    lwz r0, 0x180(r31)
    lis r6, lbl_11_rodata_FE4@ha
    stw r3, 0x74(r1)
    fmuls f2, f1, f0
    xoris r0, r0, 0x8000
    lfs f1, lbl_11_rodata_FE4@l(r6)
    stw r4, 0x70(r1)
    lis r3, lbl_11_rodata_FE8@ha
    fmuls f3, f2, f1
    stw r4, 0x68(r1)
    lis r4, lbl_80385B08@ha
    lfd f4, lbl_11_rodata_1008@l(r5)
    lfd f0, 0x70(r1)
    lfs f2, lbl_11_rodata_FE8@l(r3)
    lis r3, lbl_11_rodata_FD4@ha
    fsubs f1, f0, f4
    stw r0, 0x6c(r1)
    lfd f0, 0x68(r1)
    fmuls f3, f3, f1
    fsubs f1, f0, f4
    lfs f0, lbl_11_rodata_FD4@l(r3)
    fmadds f1, f3, f2, f1
    fctiwz f1, f1
    stfd f1, 0x60(r1)
    lwz r0, 0x64(r1)
    stw r0, 0x180(r31)
    lfs f2, 0x130(r31)
    lfs f1, lbl_80385B08@l(r4)
    fsubs f1, f2, f1
    stfs f1, 0x130(r31)
    lfs f1, 0x130(r31)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_0001DF48
    stfs f0, 0x130(r31)
    L_0001DF48:
    lwz r3, 0x11c(r31)
    li r4, 0x5
    bl fn_11_38D38
    fmr f30, f1
    lwz r3, 0x11c(r31)
    li r4, 0x4
    bl fn_11_38D38
    fadds f0, f1, f30
    fcmpo cr0, f31, f0
    bge L_0001DFDC
    li r3, 0x0
    bl fn_8001DB04
    mr. r4, r3
    beq L_0001DFDC
    addi r3, r1, 0x10
    addi r4, r4, 0x80
    addi r5, r31, 0x80
    bl fn_8015E8A8
    addi r3, r1, 0x10
    mr r4, r3
    bl fn_80020510
    lis r3, lbl_11_rodata_FEC@ha
    lfs f0, lbl_11_rodata_FEC@l(r3)
    fcmpo cr0, f1, f0
    bge L_0001DFDC
    lhz r0, 0x122(r31)
    rlwinm. r0, r0, 0, 24, 24
    beq L_0001DFDC
    lis r3, lbl_11_rodata_FD4@ha
    lfs f0, 0x130(r31)
    lfs f1, lbl_11_rodata_FD4@l(r3)
    fcmpu cr0, f1, f0
    bne L_0001DFDC
    li r3, 0x5
    li r0, 0x1
    stw r3, 0x8(r30)
    stb r0, 0xc(r30)
    L_0001DFDC:
    li r3, 0x1
    b L_0001DFF0
    L_0001DFE4:
    li r3, 0x0
    b L_0001DFF0
    L_0001DFEC:
    li r3, 0x0
    L_0001DFF0:
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lfd f31, -0x10(r10)
    psq_l f30, -0x18(r10), 0, 0
    lfd f30, -0x20(r10)
    lwz r31, -0x24(r10)
    lwz r0, 0x4(r10)
    lwz r30, -0x28(r10)
    mtlr r0
    mr r1, r10
    blr
}
