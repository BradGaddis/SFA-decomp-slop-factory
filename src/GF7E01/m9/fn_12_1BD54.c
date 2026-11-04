#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 jumptable_12_data_9B0[];
extern u8 lbl_12_data_980[];
extern u8 lbl_12_rodata_B10[];
extern u8 lbl_12_rodata_B1C[];
extern u8 lbl_12_rodata_B20[];
extern u8 lbl_12_rodata_B24[];
extern u8 lbl_12_rodata_B28[];
extern u8 lbl_12_rodata_B2C[];
extern u8 lbl_12_rodata_B30[];
extern u8 lbl_12_rodata_B34[];
extern u8 lbl_12_rodata_B38[];
extern u8 lbl_12_rodata_B3C[];
extern u8 lbl_12_rodata_B40[];
extern u8 lbl_12_rodata_B44[];
extern u8 lbl_12_rodata_B48[];
extern u8 lbl_12_rodata_B4C[];
extern u8 lbl_12_rodata_B50[];
extern u8 lbl_80223CE8[];
extern u8 lbl_802A3050[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385B08[];
extern void fn_8001DA20(void);
extern void fn_8001DB04(void);
extern void fn_80026E48(void);
extern void fn_80028700(void);
extern void fn_80030E34(void);
extern void fn_8003CFD0(void);
extern void fn_8008C92C(void);
extern void fn_80091020(void);
extern void fn_800911D4(void);
extern void fn_8009145C(void);
extern void fn_800CF3D0(void);
extern void fn_800D1834(void);
extern void fn_800D2250(void);
extern void fn_800D2D78(void);
extern void fn_800D31D8(void);
extern void fn_800D335C(void);
extern void fn_800FAC34(void);
extern void fn_80106FBC(void);
extern void fn_8011497C(void);
extern void fn_80115770(void);
extern void fn_8011591C(void);
extern void fn_80124060(void);
extern void fn_801243BC(void);
extern void fn_8015E874(void);
extern void fn_8015E8A8(void);
extern void fn_8015E8DC(void);
extern void fn_8015E904(void);
extern void fn_8015ECBC(void);
extern void fn_8015EF74(void);

asm void fn_12_1BD54(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x150
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stw r31, -0x4(r12)
    mr r31, r3
    addi r3, r31, 0xe8
    bl fn_801243BC
    addi r3, r1, 0xa0
    bl fn_80106FBC
    lhz r0, 0x100(r31)
    rlwinm. r0, r0, 0, 17, 17
    bne L_0001C52C
    addi r4, r1, 0x90
    li r3, 0x0
    bl fn_8001DA20
    lbz r0, 0x241(r31)
    lwz r3, 0x158(r31)
    cmplwi r0, 0x6
    lwz r0, 0x0(r3)
    beq L_0001BDDC
    clrlwi. r0, r0, 31
    beq L_0001BDDC
    lis r3, lbl_12_rodata_B28@ha
    li r0, 0x6
    addi r4, r3, lbl_12_rodata_B28@l
    stb r0, 0x241(r31)
    lfs f1, 0x0(r4)
    lis r3, lbl_12_rodata_B1C@ha
    lfs f0, lbl_12_rodata_B1C@l(r3)
    stfs f1, 0x11c(r31)
    stfs f0, 0x1dc(r31)
    L_0001BDDC:
    lbz r0, 0x241(r31)
    cmplwi r0, 0x6
    bgt L_0001C4BC
    lis r3, jumptable_12_data_9B0@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_12_data_9B0@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lis r4, lbl_80385B08@ha
    lis r3, lbl_12_rodata_B20@ha
    lfs f2, 0x1e4(r31)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_12_rodata_B20@l(r3)
    fadds f1, f2, f1
    stfs f1, 0x1e4(r31)
    lfs f1, 0x1e4(r31)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_0001BE30
    stfs f0, 0x1e4(r31)
    L_0001BE30:
    lfs f1, 0x1e4(r31)
    addi r3, r31, 0x160
    addi r4, r31, 0x1b0
    addi r5, r31, 0x1c0
    addi r6, r31, 0x1d0
    bl fn_800FAC34
    lis r3, lbl_12_rodata_B20@ha
    lfs f0, 0x1e4(r31)
    lfs f1, lbl_12_rodata_B20@l(r3)
    fcmpu cr0, f1, f0
    bne L_0001C4BC
    lis r3, lbl_12_rodata_B2C@ha
    li r0, 0x1
    lfs f0, lbl_12_rodata_B2C@l(r3)
    addi r3, r31, 0x230
    li r4, 0x1
    stfs f0, 0x1dc(r31)
    stb r0, 0x241(r31)
    bl fn_800D31D8
    b L_0001C4BC
    li r0, 0x3
    stb r0, 0x241(r31)
    addi r3, r1, 0x90
    addi r5, r31, 0x80
    mr r4, r3
    bl fn_8015E8A8
    addi r3, r1, 0x90
    mr r4, r3
    bl fn_8015E904
    addi r3, r31, 0x180
    addi r4, r1, 0x90
    bl fn_8015ECBC
    lis r3, lbl_12_rodata_B30@ha
    lfs f0, lbl_12_rodata_B30@l(r3)
    fcmpo cr0, f1, f0
    bge L_0001BF54
    lis r3, lbl_12_rodata_B28@ha
    lis r4, lbl_80385B08@ha
    addi r6, r3, lbl_12_rodata_B28@l
    addi r3, r31, 0x180
    addi r5, r4, lbl_80385B08@l
    lfs f3, 0x180(r31)
    lfs f0, 0x90(r1)
    mr r4, r3
    lfs f2, 0x0(r6)
    lfs f1, 0x0(r5)
    fsubs f0, f0, f3
    fmuls f1, f2, f1
    fmadds f0, f1, f0, f3
    stfs f0, 0x180(r31)
    lfs f1, 0x0(r5)
    lfs f3, 0x184(r31)
    lfs f0, 0x94(r1)
    fmuls f1, f2, f1
    fsubs f0, f0, f3
    fmadds f0, f1, f0, f3
    stfs f0, 0x184(r31)
    lfs f1, 0x0(r5)
    lfs f3, 0x188(r31)
    lfs f0, 0x98(r1)
    fmuls f1, f2, f1
    fsubs f0, f0, f3
    fmadds f0, f1, f0, f3
    stfs f0, 0x188(r31)
    bl fn_8015E904
    addi r3, r31, 0x180
    addi r4, r31, 0x90
    bl fn_8011591C
    lwz r3, 0x94(r31)
    addis r3, r3, 0x1
    addi r0, r3, -0x8000
    stw r0, 0x94(r31)
    b L_0001C4BC
    L_0001BF54:
    lis r3, lbl_12_rodata_B34@ha
    li r0, 0x2
    addi r5, r3, lbl_12_rodata_B34@l
    lis r4, lbl_12_rodata_B20@ha
    lfs f0, 0x0(r5)
    lis r3, lbl_12_rodata_B1C@ha
    stb r0, 0x241(r31)
    li r5, 0x0
    lfs f1, lbl_12_rodata_B20@l(r4)
    addi r4, r31, 0x80
    lfs f2, lbl_12_rodata_B1C@l(r3)
    li r3, 0xb5
    stfs f0, 0x11c(r31)
    li r6, 0x0
    bl fn_800911D4
    stw r3, 0x224(r31)
    li r4, 0x0
    lwz r3, 0x228(r31)
    cmplwi r3, 0x0
    beq L_0001BFB8
    lwz r3, 0x0(r3)
    lwz r0, 0x22c(r31)
    cmplw r3, r0
    bne L_0001BFB8
    li r4, 0x1
    L_0001BFB8:
    clrlwi. r0, r4, 24
    bne L_0001C4BC
    lis r3, lbl_12_rodata_B20@ha
    mr r5, r31
    addi r4, r3, lbl_12_rodata_B20@l
    addi r3, r1, 0x44
    lfs f1, 0x0(r4)
    addi r4, r31, 0x228
    li r6, 0x49
    li r7, 0x0
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lwz r5, 0x228(r31)
    addi r3, r1, 0x3c
    lwz r0, 0x22c(r31)
    addi r4, r31, 0x80
    stw r5, 0x3c(r1)
    stw r0, 0x40(r1)
    bl fn_800D2D78
    lwz r4, 0x228(r31)
    lis r3, lbl_12_rodata_B28@ha
    lwz r0, 0x22c(r31)
    lfs f1, lbl_12_rodata_B28@l(r3)
    addi r3, r1, 0x34
    stw r4, 0x34(r1)
    stw r0, 0x38(r1)
    bl fn_800D2250
    lis r4, lbl_12_rodata_B10@ha
    addi r3, r1, 0x2c
    addi r5, r4, lbl_12_rodata_B10@l
    addi r4, r1, 0x14
    lwz r0, 0x0(r5)
    li r5, 0xff
    stw r0, 0x14(r1)
    lwz r6, 0x228(r31)
    lwz r0, 0x22c(r31)
    stw r6, 0x2c(r1)
    stw r0, 0x30(r1)
    bl fn_800D1834
    b L_0001C4BC
    lis r3, lbl_12_rodata_B1C@ha
    lfs f2, 0x11c(r31)
    lfs f1, lbl_12_rodata_B1C@l(r3)
    fcmpo cr0, f2, f1
    ble L_0001C14C
    lis r3, lbl_80385B08@ha
    lis r4, lbl_12_rodata_B34@ha
    addi r5, r3, lbl_80385B08@l
    lfs f1, lbl_12_rodata_B34@l(r4)
    lfs f0, 0x0(r5)
    lis r3, lbl_12_data_980@ha
    addi r3, r3, lbl_12_data_980@l
    fsubs f0, f2, f0
    addi r4, r3, 0x10
    addi r5, r3, 0x20
    stfs f0, 0x11c(r31)
    lfs f0, 0x11c(r31)
    fsubs f0, f1, f0
    fdivs f1, f0, f1
    bl fn_8015EF74
    lis r3, lbl_12_data_980@ha
    lis r4, lbl_12_rodata_B38@ha
    addi r6, r3, lbl_12_data_980@l
    lfs f4, lbl_12_rodata_B38@l(r4)
    lfs f0, 0x0(r6)
    addi r3, r1, 0x24
    lfs f2, 0x4(r6)
    addi r4, r1, 0x10
    fmuls f3, f4, f0
    lfs f1, 0x8(r6)
    lfs f0, 0xc(r6)
    fmuls f2, f4, f2
    fmuls f1, f4, f1
    li r5, 0xff
    fmuls f0, f4, f0
    fctiwz f3, f3
    fctiwz f2, f2
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f3, 0x120(r1)
    stfd f2, 0x128(r1)
    lwz r8, 0x124(r1)
    stfd f1, 0x130(r1)
    lwz r7, 0x12c(r1)
    stfd f0, 0x138(r1)
    lwz r6, 0x134(r1)
    lwz r0, 0x13c(r1)
    stb r8, 0x18(r1)
    stb r7, 0x19(r1)
    stb r6, 0x1a(r1)
    stb r0, 0x1b(r1)
    lwz r0, 0x18(r1)
    stw r0, 0x10(r1)
    lwz r6, 0x228(r31)
    lwz r0, 0x22c(r31)
    stw r6, 0x24(r1)
    stw r0, 0x28(r1)
    bl fn_800D1834
    b L_0001C4BC
    L_0001C14C:
    stfs f1, 0x11c(r31)
    li r0, 0x4
    stb r0, 0x241(r31)
    lwz r3, 0x224(r31)
    bl fn_80091020
    li r0, -0x1
    stw r0, 0x224(r31)
    b L_0001C4BC
    lwz r3, 0x228(r31)
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_0001C190
    lwz r3, 0x0(r3)
    lwz r0, 0x22c(r31)
    cmplw r3, r0
    bne L_0001C190
    li r4, 0x1
    L_0001C190:
    clrlwi. r0, r4, 24
    beq L_0001C1B0
    lis r4, lbl_12_rodata_B24@ha
    addi r3, r31, 0x228
    addi r5, r4, lbl_12_rodata_B24@l
    li r4, 0x1
    lfs f1, 0x0(r5)
    bl fn_800D31D8
    L_0001C1B0:
    addi r3, r1, 0x90
    addi r5, r31, 0x80
    mr r4, r3
    bl fn_8015E8A8
    addi r3, r1, 0x90
    mr r4, r3
    bl fn_8015E904
    lis r3, lbl_12_rodata_B28@ha
    lis r4, lbl_80385B08@ha
    addi r6, r3, lbl_12_rodata_B28@l
    addi r3, r31, 0x180
    addi r5, r4, lbl_80385B08@l
    lfs f3, 0x180(r31)
    lfs f0, 0x90(r1)
    mr r4, r3
    lfs f2, 0x0(r6)
    lfs f1, 0x0(r5)
    fsubs f0, f0, f3
    fmuls f1, f2, f1
    fmadds f0, f1, f0, f3
    stfs f0, 0x180(r31)
    lfs f1, 0x0(r5)
    lfs f3, 0x184(r31)
    lfs f0, 0x94(r1)
    fmuls f1, f2, f1
    fsubs f0, f0, f3
    fmadds f0, f1, f0, f3
    stfs f0, 0x184(r31)
    lfs f1, 0x0(r5)
    lfs f3, 0x188(r31)
    lfs f0, 0x98(r1)
    fmuls f1, f2, f1
    fsubs f0, f0, f3
    fmadds f0, f1, f0, f3
    stfs f0, 0x188(r31)
    bl fn_8015E904
    addi r3, r31, 0x180
    addi r4, r31, 0x90
    bl fn_8011591C
    lwz r5, 0x94(r31)
    addi r4, r1, 0x90
    li r3, 0x0
    addis r5, r5, 0x1
    addi r0, r5, -0x8000
    stw r0, 0x94(r31)
    lwz r5, 0x80(r31)
    lwz r0, 0x84(r31)
    stw r5, 0x70(r1)
    stw r0, 0x74(r1)
    lwz r0, 0x88(r31)
    stw r0, 0x78(r1)
    bl fn_8001DA20
    bl fn_8011497C
    cmplwi r3, 0x0
    beq L_0001C2DC
    lis r4, lbl_802A3050@ha
    lis r0, 0x4330
    addi r5, r4, lbl_802A3050@l
    stw r0, 0x138(r1)
    lha r6, 0x8e8(r5)
    lis r4, lbl_12_rodata_B50@ha
    addi r5, r4, lbl_12_rodata_B50@l
    xoris r0, r6, 0x8000
    lfd f2, 0x0(r5)
    stw r0, 0x13c(r1)
    lis r4, lbl_12_rodata_B3C@ha
    lfs f0, lbl_12_rodata_B3C@l(r4)
    mr r5, r3
    lfd f1, 0x138(r1)
    addi r3, r1, 0x80
    addi r4, r1, 0x70
    addi r6, r1, 0x90
    fsubs f1, f1, f2
    fdivs f1, f1, f0
    bl fn_80030E34
    L_0001C2DC:
    lis r4, lbl_12_rodata_B34@ha
    addi r3, r1, 0x80
    lfs f1, lbl_12_rodata_B34@l(r4)
    mr r4, r3
    bl fn_80115770
    li r3, 0x0
    bl fn_8001DB04
    mr. r7, r3
    beq L_0001C31C
    mr r3, r31
    addi r4, r31, 0x80
    addi r5, r1, 0x80
    li r6, 0x39
    bl fn_80026E48
    stfs f1, 0x11c(r31)
    b L_0001C334
    L_0001C31C:
    mr r3, r31
    addi r4, r31, 0x80
    addi r5, r1, 0x80
    li r6, 0x39
    bl fn_80028700
    stfs f1, 0x11c(r31)
    L_0001C334:
    lis r4, lbl_12_rodata_B20@ha
    mr r3, r31
    lfs f1, lbl_12_rodata_B20@l(r4)
    addi r6, r31, 0x80
    li r4, 0x39
    li r5, 0x0
    li r7, 0x1
    bl fn_800CF3D0
    lbz r4, 0x240(r31)
    lis r3, lbl_12_rodata_B40@ha
    lfs f0, lbl_12_rodata_B40@l(r3)
    li r0, 0x5
    subi r4, r4, 0x1
    stb r4, 0x240(r31)
    stfs f0, 0x11c(r31)
    stb r0, 0x241(r31)
    b L_0001C4BC
    lis r3, lbl_12_rodata_B1C@ha
    lfs f1, 0x11c(r31)
    lfs f0, lbl_12_rodata_B1C@l(r3)
    fcmpo cr0, f1, f0
    ble L_0001C3A0
    lis r3, lbl_80385B08@ha
    lfs f0, lbl_80385B08@l(r3)
    fsubs f0, f1, f0
    stfs f0, 0x11c(r31)
    b L_0001C4BC
    L_0001C3A0:
    li r0, 0x3
    stb r0, 0x241(r31)
    b L_0001C4BC
    lis r3, lbl_12_rodata_B1C@ha
    lfs f1, 0x11c(r31)
    lfs f0, lbl_12_rodata_B1C@l(r3)
    fcmpo cr0, f1, f0
    ble L_0001C4B0
    lis r4, lbl_80385B08@ha
    addi r3, r1, 0x90
    lfs f0, lbl_80385B08@l(r4)
    addi r5, r31, 0x80
    mr r4, r3
    fsubs f0, f1, f0
    stfs f0, 0x11c(r31)
    bl fn_8015E8A8
    addi r3, r1, 0x60
    addi r4, r1, 0x90
    bl fn_8015E904
    addi r3, r31, 0x180
    addi r4, r1, 0x60
    bl fn_8015ECBC
    lis r3, lbl_12_rodata_B44@ha
    lfs f0, lbl_12_rodata_B44@l(r3)
    fcmpo cr0, f1, f0
    bge L_0001C468
    lis r4, lbl_12_rodata_B48@ha
    lis r3, lbl_80385B08@ha
    lfs f3, 0x180(r31)
    lfs f0, 0x60(r1)
    lfs f2, lbl_12_rodata_B48@l(r4)
    lfsu f1, lbl_80385B08@l(r3)
    fsubs f0, f0, f3
    fmuls f1, f2, f1
    fmadds f0, f1, f0, f3
    stfs f0, 0x180(r31)
    lfs f1, 0x0(r3)
    lfs f3, 0x184(r31)
    lfs f0, 0x64(r1)
    fmuls f1, f2, f1
    fsubs f0, f0, f3
    fmadds f0, f1, f0, f3
    stfs f0, 0x184(r31)
    lfs f1, 0x0(r3)
    lfs f3, 0x188(r31)
    lfs f0, 0x68(r1)
    fmuls f1, f2, f1
    fsubs f0, f0, f3
    fmadds f0, f1, f0, f3
    stfs f0, 0x188(r31)
    L_0001C468:
    lis r3, lbl_12_rodata_B4C@ha
    lfs f1, 0x1dc(r31)
    lfs f0, lbl_12_rodata_B4C@l(r3)
    fcmpo cr0, f1, f0
    bge L_0001C48C
    lis r3, lbl_80385B08@ha
    lfs f0, lbl_80385B08@l(r3)
    fadds f0, f1, f0
    stfs f0, 0x1dc(r31)
    L_0001C48C:
    lfs f1, 0x1dc(r31)
    addi r3, r1, 0x60
    addi r4, r31, 0x180
    bl fn_8015E8DC
    addi r3, r31, 0x160
    addi r5, r1, 0x60
    mr r4, r3
    bl fn_8015E874
    b L_0001C4BC
    L_0001C4B0:
    lhz r0, 0x100(r31)
    ori r0, r0, 0x4000
    sth r0, 0x100(r31)
    L_0001C4BC:
    addi r3, r1, 0x50
    addi r4, r1, 0xa0
    addi r5, r31, 0x170
    bl fn_8015E8A8
    addi r3, r31, 0x80
    addi r4, r31, 0x160
    addi r5, r1, 0x50
    bl fn_8015E874
    lis r4, lbl_80223CE8@ha
    mr r3, r31
    addi r5, r4, lbl_80223CE8@l
    addi r4, r31, 0x80
    lfs f1, 0x358(r5)
    li r5, 0x3f
    bl fn_80124060
    cmpwi r3, 0x0
    beq L_0001C50C
    lhz r0, 0x100(r31)
    ori r0, r0, 0x6000
    sth r0, 0x100(r31)
    L_0001C50C:
    lwz r3, 0x150(r31)
    lwz r0, 0x154(r31)
    lwz r3, 0x0(r3)
    cmplw r3, r0
    beq L_0001C52C
    lhz r0, 0x100(r31)
    ori r0, r0, 0x6000
    sth r0, 0x100(r31)
    L_0001C52C:
    addi r3, r31, 0x80
    addi r4, r31, 0x200
    addi r5, r31, 0x218
    addi r6, r31, 0x1f0
    li r7, 0x0
    li r8, 0x6
    li r9, 0x0
    bl fn_8008C92C
    lhz r0, 0x100(r31)
    rlwinm. r0, r0, 0, 17, 17
    beq L_0001C5F8
    lwz r3, 0x224(r31)
    cmpwi r3, 0x0
    blt L_0001C578
    lis r4, lbl_12_rodata_B1C@ha
    lfs f1, lbl_12_rodata_B1C@l(r4)
    bl fn_80091020
    li r0, -0x1
    stw r0, 0x224(r31)
    L_0001C578:
    lhz r0, 0x100(r31)
    rlwinm. r0, r0, 0, 18, 18
    beq L_0001C5E8
    lis r4, lbl_12_rodata_B20@ha
    lis r3, lbl_12_rodata_B1C@ha
    addi r5, r4, lbl_12_rodata_B20@l
    lfs f2, lbl_12_rodata_B1C@l(r3)
    lfs f1, 0x0(r5)
    addi r4, r31, 0x80
    li r3, 0x38
    li r5, 0x0
    li r6, 0x0
    bl fn_8009145C
    lis r4, lbl_12_rodata_B28@ha
    addi r3, r1, 0x1c
    lfs f1, lbl_12_rodata_B28@l(r4)
    addi r7, r31, 0x80
    li r4, 0x0
    li r5, 0x0
    li r6, 0x221
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lhz r0, 0x100(r31)
    rlwinm r0, r0, 0, 19, 17
    sth r0, 0x100(r31)
    b L_0001C5F8
    L_0001C5E8:
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    L_0001C5F8:
    lwz r10, 0x0(r1)
    lwz r0, 0x4(r10)
    lwz r31, -0x4(r10)
    mtlr r0
    mr r1, r10
    blr
}
