#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 lbl_11_rodata_C4C[];
extern u8 lbl_11_rodata_C58[];
extern u8 lbl_11_rodata_C64[];
extern u8 lbl_11_rodata_C70[];
extern u8 lbl_11_rodata_C7C[];
extern u8 lbl_11_rodata_C88[];
extern u8 lbl_11_rodata_C94[];
extern u8 lbl_11_rodata_C9C[];
extern u8 lbl_11_rodata_CA8[];
extern u8 lbl_11_rodata_CB4[];
extern u8 lbl_11_rodata_CB8[];
extern u8 lbl_11_rodata_CBC[];
extern u8 lbl_11_rodata_CC0[];
extern u8 lbl_11_rodata_CC4[];
extern u8 lbl_11_rodata_CC8[];
extern u8 lbl_11_rodata_CCC[];
extern u8 lbl_11_rodata_CD0[];
extern u8 lbl_11_rodata_CD4[];
extern u8 lbl_11_rodata_CD8[];
extern u8 lbl_11_rodata_CDC[];
extern u8 lbl_11_rodata_CE0[];
extern u8 lbl_11_rodata_CE4[];
extern u8 lbl_11_rodata_CE8[];
extern u8 lbl_11_rodata_CEC[];
extern u8 lbl_11_rodata_CF0[];
extern u8 lbl_11_rodata_CF4[];
extern u8 lbl_11_rodata_CF8[];
extern u8 lbl_11_rodata_CFC[];
extern u8 lbl_11_rodata_D00[];
extern u8 lbl_11_rodata_D04[];
extern u8 lbl_11_rodata_D08[];
extern u8 lbl_11_rodata_D0C[];
extern u8 lbl_11_rodata_D10[];
extern u8 lbl_11_rodata_D14[];
extern u8 lbl_11_rodata_D18[];
extern u8 lbl_11_rodata_D1C[];
extern u8 lbl_11_rodata_D20[];
extern u8 lbl_11_rodata_D24[];
extern u8 lbl_11_rodata_D28[];
extern u8 lbl_11_rodata_D2C[];
extern u8 lbl_11_rodata_D30[];
extern u8 lbl_11_rodata_D34[];
extern u8 lbl_11_rodata_D38[];
extern u8 lbl_80385AF8[];
extern u8 lbl_80385B00[];
extern u8 lbl_80385B08[];
extern void fn_11_16180(void);
extern void fn_11_161AC(void);
extern void fn_11_161C8(void);
extern void fn_11_1761C(void);
extern void fn_11_17720(void);
extern void fn_11_38D38(void);
extern void fn_11_416B8(void);
extern void fn_11_41D64(void);
extern void fn_11_41EFC(void);
extern void fn_11_41F98(void);
extern void fn_11_42154(void);
extern void fn_11_42174(void);
extern void fn_11_42710(void);
extern void fn_80015AB8(void);
extern void fn_8001DB04(void);
extern void fn_80026310(void);
extern void fn_80091020(void);
extern void fn_800911D4(void);
extern void fn_80094B80(void);
extern void fn_800CF3D0(void);
extern void fn_800D23DC(void);
extern void fn_800D245C(void);
extern void fn_800D24DC(void);
extern void fn_800D2EF8(void);
extern void fn_800D3124(void);
extern void fn_800D32DC(void);
extern void fn_800D335C(void);
extern void fn_8015D1C4(void);
extern void fn_8015D214(void);
extern void fn_8015D25C(void);
extern void fn_8015D2A4(void);
extern void fn_8015D484(void);
extern void fn_8015D660(void);
extern void fn_8015D840(void);
extern void fn_8015E8A8(void);
extern void fn_8015EA1C(void);
extern void fn_8015EAE8(void);
extern void fn_8015ECE4(void);
extern void fn_8015EFD0(void);
extern void fn_8015F068(void);
extern void fn_8015F1BC(void);

asm void fn_11_13240(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x2f0
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stw r31, -0x14(r12)
    stw r30, -0x18(r12)
    stw r29, -0x1c(r12)
    stw r28, -0x20(r12)
    mr r29, r3
    lwz r30, 0x10(r3)
    lwz r3, 0x0(r30)
    addis r0, r3, 0x1
    cmplwi r0, 0xffff
    bne L_00013290
    li r3, 0x0
    b L_00016154
    L_00013290:
    lha r0, 0xde(r30)
    cmpwi r0, 0x0
    bgt L_000132A4
    li r3, 0x0
    b L_00016154
    L_000132A4:
    cmplwi r4, 0x0
    bne L_000132CC
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_00016150
    li r0, 0x1
    li r3, 0x1
    stw r0, 0x8(r29)
    stb r0, 0xc(r29)
    b L_00016154
    L_000132CC:
    cmplwi r4, 0x1
    bne L_000134C0
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_0001338C
    li r3, 0x3
    bl fn_80015AB8
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    lis r4, lbl_11_rodata_D38@ha
    stw r3, 0x2b4(r1)
    addi r5, r4, lbl_11_rodata_D38@l
    lis r3, lbl_11_rodata_CB4@ha
    stw r0, 0x2b0(r1)
    addi r4, r3, lbl_11_rodata_CB4@l
    lfd f2, 0x0(r5)
    lis r3, lbl_11_rodata_CB8@ha
    lfd f0, 0x2b0(r1)
    lfs f1, 0x0(r4)
    fsubs f2, f0, f2
    lfs f0, lbl_11_rodata_CB8@l(r3)
    fdivs f1, f2, f1
    fmuls f0, f1, f0
    stfs f0, 0x11c(r30)
    lha r0, 0xf4(r30)
    cmpwi r0, 0x42
    bne L_00013348
    mr r3, r30
    li r4, 0x2
    bl fn_11_17720
    b L_00013384
    L_00013348:
    cmpwi r0, 0x2c
    beq L_00013358
    cmpwi r0, 0x2d
    bne L_00013368
    L_00013358:
    mr r3, r30
    li r4, 0x11
    bl fn_11_17720
    b L_00013384
    L_00013368:
    cmpwi r0, 0x2a
    beq L_00013378
    cmpwi r0, 0x2b
    bne L_00013384
    L_00013378:
    mr r3, r30
    li r4, 0x10
    bl fn_11_17720
    L_00013384:
    li r3, 0x1
    b L_00016154
    L_0001338C:
    cmpwi r0, 0x2
    bne L_000133B4
    lis r4, lbl_11_rodata_CBC@ha
    li r3, 0x1
    lfs f0, lbl_11_rodata_CBC@l(r4)
    stfs f0, 0x11c(r30)
    lhz r0, 0x6(r30)
    ori r0, r0, 0x2
    sth r0, 0x6(r30)
    b L_00016154
    L_000133B4:
    cmpwi r0, 0x3
    bne L_00016150
    lha r0, 0xf4(r30)
    cmpwi r0, 0x42
    beq L_000133E0
    bge L_0001343C
    cmpwi r0, 0x2e
    bge L_0001343C
    cmpwi r0, 0x2a
    bge L_000133E0
    b L_0001343C
    L_000133E0:
    lis r3, lbl_11_rodata_CC0@ha
    lfs f3, 0x1c8(r30)
    lfs f2, lbl_11_rodata_CC0@l(r3)
    fcmpo cr0, f3, f2
    bge L_0001341C
    lis r4, lbl_80385B00@ha
    lis r3, lbl_11_rodata_CC4@ha
    lfs f1, lbl_80385B00@l(r4)
    lfs f0, lbl_11_rodata_CC4@l(r3)
    fmadds f0, f1, f0, f3
    stfs f0, 0x1c8(r30)
    lfs f0, 0x1c8(r30)
    fcmpo cr0, f0, f2
    ble L_0001341C
    stfs f2, 0x1c8(r30)
    L_0001341C:
    lhz r0, 0x12e(r30)
    rlwinm. r0, r0, 0, 20, 20
    beq L_000134B8
    li r3, 0x12
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_000134B8
    L_0001343C:
    lis r3, lbl_11_rodata_CC0@ha
    lfs f3, 0x1c8(r30)
    lfs f2, lbl_11_rodata_CC0@l(r3)
    fcmpo cr0, f3, f2
    bge L_0001347C
    lis r4, lbl_80385B00@ha
    lis r3, lbl_11_rodata_CC4@ha
    lfs f1, lbl_80385B00@l(r4)
    lfs f0, lbl_11_rodata_CC4@l(r3)
    fmadds f0, f1, f0, f3
    stfs f0, 0x1c8(r30)
    lfs f0, 0x1c8(r30)
    fcmpo cr0, f0, f2
    ble L_000134B8
    stfs f2, 0x1c8(r30)
    b L_000134B8
    L_0001347C:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_CBC@ha
    lfs f2, 0x11c(r30)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_11_rodata_CBC@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x11c(r30)
    lfs f1, 0x11c(r30)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_000134B8
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    L_000134B8:
    li r3, 0x1
    b L_00016154
    L_000134C0:
    cmplwi r4, 0x12
    bne L_000135A8
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_00013534
    lha r0, 0xf4(r30)
    cmpwi r0, 0x2e
    bge L_000134F4
    cmpwi r0, 0x2c
    bge L_00013510
    cmpwi r0, 0x2a
    bge L_00013500
    b L_0001352C
    L_000134F4:
    cmpwi r0, 0x42
    beq L_00013520
    b L_0001352C
    L_00013500:
    mr r3, r30
    li r4, 0xf
    bl fn_11_17720
    b L_0001352C
    L_00013510:
    mr r3, r30
    li r4, 0x10
    bl fn_11_17720
    b L_0001352C
    L_00013520:
    mr r3, r30
    li r4, 0x3
    bl fn_11_17720
    L_0001352C:
    li r3, 0x1
    b L_00016154
    L_00013534:
    cmpwi r0, 0x3
    bne L_00016150
    lis r3, lbl_11_rodata_CC0@ha
    lfs f3, 0x1c8(r30)
    lfs f2, lbl_11_rodata_CC0@l(r3)
    fcmpo cr0, f3, f2
    bge L_00013578
    lis r4, lbl_80385B00@ha
    lis r3, lbl_11_rodata_CC4@ha
    lfs f1, lbl_80385B00@l(r4)
    lfs f0, lbl_11_rodata_CC4@l(r3)
    fmadds f0, f1, f0, f3
    stfs f0, 0x1c8(r30)
    lfs f0, 0x1c8(r30)
    fcmpo cr0, f0, f2
    ble L_00013578
    stfs f2, 0x1c8(r30)
    L_00013578:
    lbz r0, 0x204(r30)
    cmpwi r0, 0x1
    bne L_000135A0
    lis r4, lbl_11_rodata_CC0@ha
    li r3, 0x2
    lfs f0, lbl_11_rodata_CC0@l(r4)
    li r0, 0x1
    stfs f0, 0x1c8(r30)
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    L_000135A0:
    li r3, 0x1
    b L_00016154
    L_000135A8:
    cmplwi r4, 0x2
    bne L_000136BC
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_000135D4
    lis r4, lbl_11_rodata_CBC@ha
    li r3, 0x1
    lfs f0, lbl_11_rodata_CBC@l(r4)
    stfs f0, 0x1a8(r30)
    stfs f0, 0x1a0(r30)
    b L_00016154
    L_000135D4:
    cmpwi r0, 0x3
    bne L_000136A0
    lhz r0, 0x12e(r30)
    li r3, 0x3
    ori r0, r0, 0x1
    sth r0, 0x12e(r30)
    bl fn_80015AB8
    stw r3, 0x124(r30)
    li r4, 0x5
    lwz r3, 0x128(r30)
    bl fn_11_38D38
    lis r3, lbl_11_rodata_CBC@ha
    fmr f31, f1
    lfs f0, lbl_11_rodata_CBC@l(r3)
    fcmpu cr0, f0, f31
    bne L_0001361C
    lis r3, lbl_11_rodata_CC0@ha
    lfs f31, lbl_11_rodata_CC0@l(r3)
    L_0001361C:
    lis r4, lbl_11_rodata_CBC@ha
    li r3, 0x3
    lfs f0, lbl_11_rodata_CBC@l(r4)
    stfs f0, 0x1a8(r30)
    stfs f0, 0x1a0(r30)
    bl fn_80015AB8
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    lis r4, lbl_11_rodata_D38@ha
    stw r3, 0x2b4(r1)
    addi r5, r4, lbl_11_rodata_D38@l
    lis r3, lbl_11_rodata_CB4@ha
    stw r0, 0x2b0(r1)
    addi r4, r3, lbl_11_rodata_CB4@l
    lfd f2, 0x0(r5)
    lis r3, lbl_11_rodata_CC8@ha
    lfd f0, 0x2b0(r1)
    li r0, 0x1
    lfs f1, 0x0(r4)
    li r4, 0x3
    fsubs f2, f0, f2
    lfs f0, lbl_11_rodata_CC8@l(r3)
    li r3, 0x1
    fdivs f1, f2, f1
    fmadds f0, f0, f1, f0
    fdivs f0, f0, f31
    stfs f0, 0x11c(r30)
    lhz r5, 0x12e(r30)
    rlwinm r5, r5, 0, 16, 30
    sth r5, 0x12e(r30)
    stw r4, 0x8(r29)
    stb r0, 0xc(r29)
    b L_00016154
    L_000136A0:
    cmpwi r0, 0x2
    bne L_00016150
    lis r4, lbl_11_rodata_CBC@ha
    li r3, 0x1
    lfs f0, lbl_11_rodata_CBC@l(r4)
    stfs f0, 0x120(r30)
    b L_00016154
    L_000136BC:
    cmplwi r4, 0x3
    bne L_00013970
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_000137B0
    lha r0, 0xf4(r30)
    cmpwi r0, 0x42
    bne L_00013734
    lwz r5, 0x94(r30)
    lis r3, 0x1
    lwz r4, 0x124(r30)
    addi r0, r3, -0x8000
    subf r3, r5, r4
    clrlwi r3, r3, 16
    cmpw r3, r0
    bge L_00013718
    lis r4, lbl_11_rodata_CCC@ha
    addi r3, r30, 0x1e4
    addi r5, r4, lbl_11_rodata_CCC@l
    li r4, 0x6
    lfs f1, 0x0(r5)
    bl fn_80094B80
    b L_000137A8
    L_00013718:
    lis r4, lbl_11_rodata_CCC@ha
    addi r3, r30, 0x1e4
    addi r5, r4, lbl_11_rodata_CCC@l
    li r4, 0x7
    lfs f1, 0x0(r5)
    bl fn_80094B80
    b L_000137A8
    L_00013734:
    cmpwi r0, 0x2c
    beq L_00013744
    cmpwi r0, 0x2d
    bne L_0001379C
    L_00013744:
    lwz r5, 0x94(r30)
    lis r3, 0x1
    lwz r4, 0x124(r30)
    addi r0, r3, -0x8000
    subf r3, r5, r4
    clrlwi r3, r3, 16
    cmpw r3, r0
    bge L_00013780
    lis r4, lbl_11_rodata_CCC@ha
    addi r3, r30, 0x1e4
    addi r5, r4, lbl_11_rodata_CCC@l
    li r4, 0xb
    lfs f1, 0x0(r5)
    bl fn_80094B80
    b L_000137A8
    L_00013780:
    lis r4, lbl_11_rodata_CCC@ha
    addi r3, r30, 0x1e4
    addi r5, r4, lbl_11_rodata_CCC@l
    li r4, 0xc
    lfs f1, 0x0(r5)
    bl fn_80094B80
    b L_000137A8
    L_0001379C:
    mr r3, r30
    li r4, 0x7
    bl fn_11_17720
    L_000137A8:
    li r3, 0x1
    b L_00016154
    L_000137B0:
    cmpwi r0, 0x3
    bne L_00016150
    lwz r3, 0x128(r30)
    li r4, 0x9
    bl fn_11_38D38
    lis r3, lbl_11_rodata_CD0@ha
    lis r4, lbl_11_rodata_CD4@ha
    addi r5, r3, lbl_11_rodata_CD0@l
    lfs f2, lbl_11_rodata_CD4@l(r4)
    lfs f0, 0x0(r5)
    lis r3, lbl_80385AF8@ha
    lwz r4, 0x124(r30)
    fmuls f1, f0, f1
    lfs f0, lbl_80385AF8@l(r3)
    lwz r3, 0x94(r30)
    fdivs f1, f1, f2
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x2b0(r1)
    lwz r5, 0x2b4(r1)
    bl fn_11_416B8
    stw r3, 0x94(r30)
    lis r3, lbl_11_rodata_CBC@ha
    lfs f0, lbl_11_rodata_CBC@l(r3)
    lhz r0, 0x12e(r30)
    ori r0, r0, 0x8
    sth r0, 0x12e(r30)
    lfs f1, 0x120(r30)
    fcmpo cr0, f1, f0
    ble L_0001383C
    lis r3, lbl_80385B08@ha
    lfs f0, lbl_80385B08@l(r3)
    fsubs f0, f1, f0
    stfs f0, 0x120(r30)
    b L_00013948
    L_0001383C:
    lwz r3, 0x128(r30)
    li r4, 0x4
    bl fn_11_38D38
    lfs f2, 0x1bc(r30)
    fcmpo cr0, f2, f1
    bge L_0001387C
    lis r3, lbl_11_rodata_CBC@ha
    lfs f0, lbl_11_rodata_CBC@l(r3)
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne L_0001387C
    li r3, 0x6
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_00013948
    L_0001387C:
    lhz r0, 0x12e(r30)
    rlwinm. r0, r0, 0, 22, 22
    beq L_0001389C
    li r3, 0xa
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_00013948
    L_0001389C:
    lwz r3, 0x128(r30)
    li r4, 0x3
    bl fn_11_38D38
    lfs f2, 0x1bc(r30)
    fcmpo cr0, f2, f1
    bge L_00013940
    lis r3, lbl_11_rodata_CBC@ha
    lfs f0, lbl_11_rodata_CBC@l(r3)
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne L_00013940
    li r3, 0x3
    bl fn_80015AB8
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x2b4(r1)
    lis r4, lbl_11_rodata_D38@ha
    lfd f2, lbl_11_rodata_D38@l(r4)
    lis r3, lbl_11_rodata_CB4@ha
    stw r0, 0x2b0(r1)
    li r4, 0x1
    lfs f0, lbl_11_rodata_CB4@l(r3)
    lfd f1, 0x2b0(r1)
    lwz r3, 0x128(r30)
    fsubs f1, f1, f2
    fdivs f31, f1, f0
    bl fn_11_38D38
    lis r3, lbl_11_rodata_CD8@ha
    lfs f0, lbl_11_rodata_CD8@l(r3)
    fdivs f0, f1, f0
    fcmpo cr0, f31, f0
    bge L_00013948
    addi r3, r30, 0x80
    bl fn_11_41F98
    cmpwi r3, 0x1
    bne L_00013948
    li r3, 0xa
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_00013948
    L_00013940:
    mr r3, r30
    bl fn_11_1761C
    L_00013948:
    lwz r3, 0x94(r30)
    lwz r0, 0x124(r30)
    cmpw r3, r0
    bne L_00013968
    li r3, 0x4
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    L_00013968:
    li r3, 0x1
    b L_00016154
    L_00013970:
    cmplwi r4, 0x4
    bne L_00013C74
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_000139EC
    lha r0, 0xf4(r30)
    cmpwi r0, 0x42
    bne L_000139AC
    lis r4, lbl_11_rodata_CCC@ha
    addi r3, r30, 0x1e4
    addi r5, r4, lbl_11_rodata_CCC@l
    li r4, 0xb
    lfs f1, 0x0(r5)
    bl fn_80094B80
    b L_000139E4
    L_000139AC:
    cmpwi r0, 0x2c
    beq L_000139BC
    cmpwi r0, 0x2d
    bne L_000139D8
    L_000139BC:
    lis r4, lbl_11_rodata_CCC@ha
    addi r3, r30, 0x1e4
    addi r5, r4, lbl_11_rodata_CCC@l
    li r4, 0x2
    lfs f1, 0x0(r5)
    bl fn_80094B80
    b L_000139E4
    L_000139D8:
    mr r3, r30
    li r4, 0x2
    bl fn_11_17720
    L_000139E4:
    li r3, 0x1
    b L_00016154
    L_000139EC:
    cmpwi r0, 0x3
    bne L_00016150
    lis r3, lbl_11_rodata_CBC@ha
    li r4, 0x5
    lfs f0, lbl_11_rodata_CBC@l(r3)
    stfs f0, 0x224(r1)
    stfs f0, 0x220(r1)
    lwz r3, 0x128(r30)
    bl fn_11_38D38
    lis r4, lbl_80385AF8@ha
    addi r3, r30, 0x40
    lfs f0, lbl_80385AF8@l(r4)
    fdivs f0, f1, f0
    stfs f0, 0x228(r1)
    bl fn_8015D214
    addi r3, r1, 0x220
    mr r4, r3
    bl fn_8015EAE8
    lfs f0, 0x220(r1)
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_CBC@ha
    stfs f0, 0x1a0(r30)
    lfs f0, lbl_11_rodata_CBC@l(r3)
    lfs f1, 0x228(r1)
    stfs f1, 0x1a8(r30)
    lfs f2, 0x11c(r30)
    lfs f1, lbl_80385B08@l(r4)
    fsubs f1, f2, f1
    stfs f1, 0x11c(r30)
    lfs f1, 0x11c(r30)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00013A90
    lhz r4, 0x12e(r30)
    li r3, 0x2
    li r0, 0x1
    ori r4, r4, 0x1
    sth r4, 0x12e(r30)
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    stfs f0, 0x11c(r30)
    L_00013A90:
    mr r3, r30
    bl fn_11_1761C
    cmpwi r3, 0x0
    bne L_00013AE0
    lfs f0, 0x1a0(r30)
    lis r3, lbl_11_rodata_CBC@ha
    li r4, 0x2
    li r0, 0x1
    fneg f1, f0
    lfs f0, lbl_11_rodata_CBC@l(r3)
    stfs f1, 0x1a0(r30)
    lfs f1, 0x1a8(r30)
    fneg f1, f1
    stfs f1, 0x1a8(r30)
    lhz r3, 0x12e(r30)
    ori r3, r3, 0x1
    sth r3, 0x12e(r30)
    stw r4, 0x8(r29)
    stb r0, 0xc(r29)
    stfs f0, 0x11c(r30)
    L_00013AE0:
    lhz r0, 0x12e(r30)
    lis r3, lbl_11_rodata_CBC@ha
    lfs f0, lbl_11_rodata_CBC@l(r3)
    rlwinm r0, r0, 0, 29, 27
    sth r0, 0x12e(r30)
    lfs f1, 0x120(r30)
    fcmpo cr0, f1, f0
    ble L_00013B14
    lis r3, lbl_80385B08@ha
    lfs f0, lbl_80385B08@l(r3)
    fsubs f0, f1, f0
    stfs f0, 0x120(r30)
    b L_00013C6C
    L_00013B14:
    lwz r3, 0x128(r30)
    li r4, 0x4
    bl fn_11_38D38
    lfs f2, 0x1bc(r30)
    fcmpo cr0, f2, f1
    bge L_00013B54
    lis r3, lbl_11_rodata_CBC@ha
    lfs f0, lbl_11_rodata_CBC@l(r3)
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne L_00013B54
    li r3, 0x6
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_00013C6C
    L_00013B54:
    lhz r0, 0x12e(r30)
    rlwinm. r0, r0, 0, 22, 22
    beq L_00013B74
    li r3, 0xa
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_00013C6C
    L_00013B74:
    lwz r3, 0x128(r30)
    li r4, 0x3
    bl fn_11_38D38
    lfs f2, 0x1bc(r30)
    fcmpo cr0, f2, f1
    bge L_00013C18
    lis r3, lbl_11_rodata_CBC@ha
    lfs f0, lbl_11_rodata_CBC@l(r3)
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne L_00013C18
    li r3, 0x3
    bl fn_80015AB8
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x2b4(r1)
    lis r4, lbl_11_rodata_D38@ha
    lfd f2, lbl_11_rodata_D38@l(r4)
    lis r3, lbl_11_rodata_CB4@ha
    stw r0, 0x2b0(r1)
    li r4, 0x1
    lfs f0, lbl_11_rodata_CB4@l(r3)
    lfd f1, 0x2b0(r1)
    lwz r3, 0x128(r30)
    fsubs f1, f1, f2
    fdivs f31, f1, f0
    bl fn_11_38D38
    lis r3, lbl_11_rodata_CD8@ha
    lfs f0, lbl_11_rodata_CD8@l(r3)
    fdivs f0, f1, f0
    fcmpo cr0, f31, f0
    bge L_00013C6C
    addi r3, r30, 0x80
    bl fn_11_41F98
    cmpwi r3, 0x1
    bne L_00013C6C
    li r3, 0xa
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_00013C6C
    L_00013C18:
    lhz r3, 0x12e(r30)
    rlwinm. r0, r3, 0, 21, 21
    bne L_00013C2C
    rlwinm. r0, r3, 0, 24, 24
    beq L_00013C6C
    L_00013C2C:
    lfs f0, 0x1a0(r30)
    lis r3, lbl_11_rodata_CBC@ha
    li r4, 0x2
    li r0, 0x1
    fneg f1, f0
    lfs f0, lbl_11_rodata_CBC@l(r3)
    stfs f1, 0x1a0(r30)
    lfs f1, 0x1a8(r30)
    fneg f1, f1
    stfs f1, 0x1a8(r30)
    lhz r3, 0x12e(r30)
    ori r3, r3, 0x1
    sth r3, 0x12e(r30)
    stw r4, 0x8(r29)
    stb r0, 0xc(r29)
    stfs f0, 0x11c(r30)
    L_00013C6C:
    li r3, 0x1
    b L_00016154
    L_00013C74:
    cmplwi r4, 0x6
    bne L_00013DE4
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_00013CA0
    lis r4, lbl_11_rodata_CBC@ha
    li r3, 0x1
    lfs f0, lbl_11_rodata_CBC@l(r4)
    stfs f0, 0x1a8(r30)
    stfs f0, 0x1a0(r30)
    b L_00016154
    L_00013CA0:
    cmpwi r0, 0x3
    bne L_00016150
    lhz r0, 0x12e(r30)
    li r3, 0x0
    ori r0, r0, 0x1
    sth r0, 0x12e(r30)
    bl fn_8001DB04
    mr. r4, r3
    bne L_00013CD8
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_00013DC0
    L_00013CD8:
    lbz r0, 0x4(r4)
    cmplwi r0, 0x5
    beq L_00013D00
    cmplwi r0, 0x7
    beq L_00013D00
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_00013DC0
    L_00013D00:
    addi r3, r1, 0x210
    addi r4, r4, 0x80
    addi r5, r30, 0x80
    bl fn_8015E8A8
    li r3, 0x3
    bl fn_80015AB8
    lfs f1, 0x210(r1)
    clrlwi r31, r3, 19
    lfs f2, 0x218(r1)
    bl fn_8015F1BC
    add r3, r31, r3
    li r4, 0x5
    subi r0, r3, 0x1000
    clrlwi r0, r0, 16
    stw r0, 0x124(r30)
    lwz r3, 0x128(r30)
    bl fn_11_38D38
    lis r3, lbl_11_rodata_CBC@ha
    fmr f31, f1
    lfs f0, lbl_11_rodata_CBC@l(r3)
    fcmpu cr0, f0, f31
    bne L_00013D60
    lis r3, lbl_11_rodata_CC0@ha
    lfs f31, lbl_11_rodata_CC0@l(r3)
    L_00013D60:
    li r3, 0x3
    bl fn_80015AB8
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x2b4(r1)
    lis r4, lbl_11_rodata_D38@ha
    lis r3, lbl_11_rodata_CB4@ha
    lfd f1, lbl_11_rodata_D38@l(r4)
    stw r0, 0x2b0(r1)
    addi r5, r3, lbl_11_rodata_CB4@l
    lis r3, lbl_11_rodata_CC8@ha
    lfs f2, 0x0(r5)
    lfd f0, 0x2b0(r1)
    addi r4, r3, lbl_11_rodata_CC8@l
    lis r3, lbl_11_rodata_CBC@ha
    fsubs f3, f0, f1
    lfs f1, 0x0(r4)
    lfs f0, lbl_11_rodata_CBC@l(r3)
    fdivs f2, f3, f2
    fmadds f1, f1, f2, f1
    fdivs f1, f1, f31
    stfs f1, 0x11c(r30)
    stfs f0, 0x1a8(r30)
    stfs f0, 0x1a0(r30)
    L_00013DC0:
    lhz r5, 0x12e(r30)
    li r4, 0x7
    li r0, 0x1
    li r3, 0x1
    rlwinm r5, r5, 0, 16, 30
    sth r5, 0x12e(r30)
    stw r4, 0x8(r29)
    stb r0, 0xc(r29)
    b L_00016154
    L_00013DE4:
    cmplwi r4, 0x7
    bne L_0001402C
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_00013ED8
    lha r0, 0xf4(r30)
    cmpwi r0, 0x42
    bne L_00013E5C
    lwz r5, 0x94(r30)
    lis r3, 0x1
    lwz r4, 0x124(r30)
    addi r0, r3, -0x8000
    subf r3, r5, r4
    clrlwi r3, r3, 16
    cmpw r3, r0
    bge L_00013E40
    lis r4, lbl_11_rodata_CCC@ha
    addi r3, r30, 0x1e4
    addi r5, r4, lbl_11_rodata_CCC@l
    li r4, 0x6
    lfs f1, 0x0(r5)
    bl fn_80094B80
    b L_00013ED0
    L_00013E40:
    lis r4, lbl_11_rodata_CCC@ha
    addi r3, r30, 0x1e4
    addi r5, r4, lbl_11_rodata_CCC@l
    li r4, 0x7
    lfs f1, 0x0(r5)
    bl fn_80094B80
    b L_00013ED0
    L_00013E5C:
    cmpwi r0, 0x2c
    beq L_00013E6C
    cmpwi r0, 0x2d
    bne L_00013EC4
    L_00013E6C:
    lwz r5, 0x94(r30)
    lis r3, 0x1
    lwz r4, 0x124(r30)
    addi r0, r3, -0x8000
    subf r3, r5, r4
    clrlwi r3, r3, 16
    cmpw r3, r0
    bge L_00013EA8
    lis r4, lbl_11_rodata_CCC@ha
    addi r3, r30, 0x1e4
    addi r5, r4, lbl_11_rodata_CCC@l
    li r4, 0xb
    lfs f1, 0x0(r5)
    bl fn_80094B80
    b L_00013ED0
    L_00013EA8:
    lis r4, lbl_11_rodata_CCC@ha
    addi r3, r30, 0x1e4
    addi r5, r4, lbl_11_rodata_CCC@l
    li r4, 0xc
    lfs f1, 0x0(r5)
    bl fn_80094B80
    b L_00013ED0
    L_00013EC4:
    mr r3, r30
    li r4, 0x7
    bl fn_11_17720
    L_00013ED0:
    li r3, 0x1
    b L_00016154
    L_00013ED8:
    cmpwi r0, 0x3
    bne L_00016150
    lwz r3, 0x128(r30)
    li r4, 0x9
    bl fn_11_38D38
    lis r3, lbl_11_rodata_CD0@ha
    lis r4, lbl_11_rodata_CD4@ha
    addi r5, r3, lbl_11_rodata_CD0@l
    lfs f2, lbl_11_rodata_CD4@l(r4)
    lfs f0, 0x0(r5)
    lis r3, lbl_80385AF8@ha
    lwz r4, 0x124(r30)
    fmuls f1, f0, f1
    lfs f0, lbl_80385AF8@l(r3)
    lwz r3, 0x94(r30)
    fdivs f1, f1, f2
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x2b0(r1)
    lwz r5, 0x2b4(r1)
    bl fn_11_416B8
    stw r3, 0x94(r30)
    lhz r0, 0x12e(r30)
    ori r0, r0, 0x8
    sth r0, 0x12e(r30)
    lhz r0, 0x12e(r30)
    rlwinm. r0, r0, 0, 22, 22
    beq L_00013F5C
    li r3, 0xa
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_00013FFC
    L_00013F5C:
    lwz r3, 0x128(r30)
    li r4, 0x3
    bl fn_11_38D38
    lfs f2, 0x1bc(r30)
    fcmpo cr0, f2, f1
    bge L_00013FFC
    lis r3, lbl_11_rodata_CBC@ha
    lfs f0, lbl_11_rodata_CBC@l(r3)
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne L_00013FFC
    li r3, 0x3
    bl fn_80015AB8
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x2b4(r1)
    lis r4, lbl_11_rodata_D38@ha
    lfd f2, lbl_11_rodata_D38@l(r4)
    lis r3, lbl_11_rodata_CB4@ha
    stw r0, 0x2b0(r1)
    li r4, 0x1
    lfs f0, lbl_11_rodata_CB4@l(r3)
    lfd f1, 0x2b0(r1)
    lwz r3, 0x128(r30)
    fsubs f1, f1, f2
    fdivs f31, f1, f0
    bl fn_11_38D38
    lis r3, lbl_11_rodata_CD8@ha
    lfs f0, lbl_11_rodata_CD8@l(r3)
    fdivs f0, f1, f0
    fcmpo cr0, f31, f0
    bge L_00013FFC
    addi r3, r30, 0x80
    bl fn_11_41F98
    cmpwi r3, 0x1
    bne L_00013FFC
    li r3, 0xa
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    L_00013FFC:
    mr r3, r30
    bl fn_11_1761C
    lwz r3, 0x94(r30)
    lwz r0, 0x124(r30)
    cmpw r3, r0
    bne L_00014024
    li r3, 0x8
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    L_00014024:
    li r3, 0x1
    b L_00016154
    L_0001402C:
    cmplwi r4, 0x8
    bne L_00014334
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_000140C8
    lha r0, 0xf4(r30)
    cmpwi r0, 0x42
    bne L_00014068
    lis r4, lbl_11_rodata_CCC@ha
    addi r3, r30, 0x1e4
    addi r5, r4, lbl_11_rodata_CCC@l
    li r4, 0xb
    lfs f1, 0x0(r5)
    bl fn_80094B80
    b L_000140C0
    L_00014068:
    cmpwi r0, 0x2c
    beq L_00014078
    cmpwi r0, 0x2d
    bne L_00014094
    L_00014078:
    lis r4, lbl_11_rodata_CCC@ha
    addi r3, r30, 0x1e4
    addi r5, r4, lbl_11_rodata_CCC@l
    li r4, 0x2
    lfs f1, 0x0(r5)
    bl fn_80094B80
    b L_000140C0
    L_00014094:
    cmpwi r0, 0x2a
    beq L_000140A4
    cmpwi r0, 0x2b
    bne L_000140B4
    L_000140A4:
    mr r3, r30
    li r4, 0x6
    bl fn_11_17720
    b L_000140C0
    L_000140B4:
    mr r3, r30
    li r4, 0x2
    bl fn_11_17720
    L_000140C0:
    li r3, 0x1
    b L_00016154
    L_000140C8:
    cmpwi r0, 0x3
    bne L_00016150
    lis r3, lbl_11_rodata_CBC@ha
    li r4, 0x5
    lfs f0, lbl_11_rodata_CBC@l(r3)
    stfs f0, 0x204(r1)
    stfs f0, 0x200(r1)
    lwz r3, 0x128(r30)
    bl fn_11_38D38
    lis r4, lbl_80385AF8@ha
    addi r3, r30, 0x40
    lfs f0, lbl_80385AF8@l(r4)
    fdivs f0, f1, f0
    stfs f0, 0x208(r1)
    bl fn_8015D214
    addi r3, r1, 0x200
    mr r4, r3
    bl fn_8015EAE8
    lfs f0, 0x200(r1)
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_CBC@ha
    stfs f0, 0x1a0(r30)
    lfs f0, lbl_11_rodata_CBC@l(r3)
    lfs f1, 0x208(r1)
    stfs f1, 0x1a8(r30)
    lfs f2, 0x11c(r30)
    lfs f1, lbl_80385B08@l(r4)
    fsubs f1, f2, f1
    stfs f1, 0x11c(r30)
    lfs f1, 0x11c(r30)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_0001415C
    lhz r0, 0x12e(r30)
    ori r0, r0, 0x1
    sth r0, 0x12e(r30)
    stfs f0, 0x11c(r30)
    L_0001415C:
    lfs f1, 0x80(r30)
    mr r3, r30
    lfs f0, 0x200(r1)
    fadds f0, f1, f0
    stfs f0, 0x80(r30)
    lfs f1, 0x88(r30)
    lfs f0, 0x208(r1)
    fadds f0, f1, f0
    stfs f0, 0x88(r30)
    bl fn_11_1761C
    cmpwi r3, 0x0
    bne L_000141DC
    lfs f0, 0x1a0(r30)
    lis r3, lbl_11_rodata_CBC@ha
    addi r4, r3, lbl_11_rodata_CBC@l
    li r0, 0x1
    fneg f2, f0
    lis r3, lbl_11_rodata_CDC@ha
    lfs f1, 0x0(r4)
    li r4, 0x2
    lfs f0, lbl_11_rodata_CDC@l(r3)
    stfs f2, 0x1a0(r30)
    lfs f2, 0x1a8(r30)
    fneg f2, f2
    stfs f2, 0x1a8(r30)
    lhz r3, 0x12e(r30)
    ori r3, r3, 0x1
    sth r3, 0x12e(r30)
    stfs f1, 0x11c(r30)
    stw r4, 0x8(r29)
    stb r0, 0xc(r29)
    stfs f0, 0x120(r30)
    L_000141DC:
    lfs f1, 0x80(r30)
    lfs f0, 0x200(r1)
    fsubs f0, f1, f0
    stfs f0, 0x80(r30)
    lfs f1, 0x88(r30)
    lfs f0, 0x208(r1)
    fsubs f0, f1, f0
    stfs f0, 0x88(r30)
    lhz r3, 0x12e(r30)
    rlwinm. r0, r3, 0, 21, 21
    bne L_00014210
    rlwinm. r0, r3, 0, 24, 24
    beq L_00014260
    L_00014210:
    lfs f0, 0x1a0(r30)
    lis r3, lbl_11_rodata_CBC@ha
    addi r4, r3, lbl_11_rodata_CBC@l
    li r0, 0x1
    fneg f2, f0
    lis r3, lbl_11_rodata_CDC@ha
    lfs f1, 0x0(r4)
    li r4, 0x2
    lfs f0, lbl_11_rodata_CDC@l(r3)
    stfs f2, 0x1a0(r30)
    lfs f2, 0x1a8(r30)
    fneg f2, f2
    stfs f2, 0x1a8(r30)
    lhz r3, 0x12e(r30)
    ori r3, r3, 0x1
    sth r3, 0x12e(r30)
    stfs f1, 0x11c(r30)
    stw r4, 0x8(r29)
    stb r0, 0xc(r29)
    stfs f0, 0x120(r30)
    L_00014260:
    lhz r0, 0x12e(r30)
    rlwinm r0, r0, 0, 29, 27
    sth r0, 0x12e(r30)
    lhz r0, 0x12e(r30)
    rlwinm. r0, r0, 0, 22, 22
    beq L_0001428C
    li r3, 0xa
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_0001432C
    L_0001428C:
    lwz r3, 0x128(r30)
    li r4, 0x3
    bl fn_11_38D38
    lfs f2, 0x1bc(r30)
    fcmpo cr0, f2, f1
    bge L_0001432C
    lis r3, lbl_11_rodata_CBC@ha
    lfs f0, lbl_11_rodata_CBC@l(r3)
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne L_0001432C
    li r3, 0x3
    bl fn_80015AB8
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x2b4(r1)
    lis r4, lbl_11_rodata_D38@ha
    lfd f2, lbl_11_rodata_D38@l(r4)
    lis r3, lbl_11_rodata_CB4@ha
    stw r0, 0x2b0(r1)
    li r4, 0x1
    lfs f0, lbl_11_rodata_CB4@l(r3)
    lfd f1, 0x2b0(r1)
    lwz r3, 0x128(r30)
    fsubs f1, f1, f2
    fdivs f31, f1, f0
    bl fn_11_38D38
    lis r3, lbl_11_rodata_CD8@ha
    lfs f0, lbl_11_rodata_CD8@l(r3)
    fdivs f0, f1, f0
    fcmpo cr0, f31, f0
    bge L_0001432C
    addi r3, r30, 0x80
    bl fn_11_41F98
    cmpwi r3, 0x1
    bne L_0001432C
    li r3, 0xa
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    L_0001432C:
    li r3, 0x1
    b L_00016154
    L_00014334:
    cmplwi r4, 0xa
    bne L_00014418
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_00016150
    lhz r0, 0x12e(r30)
    lis r3, lbl_11_rodata_CDC@ha
    addi r4, r3, lbl_11_rodata_CDC@l
    ori r0, r0, 0x1
    lis r3, lbl_11_rodata_CBC@ha
    lfs f1, 0x0(r4)
    sth r0, 0x12e(r30)
    lfs f0, lbl_11_rodata_CBC@l(r3)
    stfs f1, 0x120(r30)
    lhz r0, 0x12e(r30)
    rlwinm r0, r0, 0, 31, 29
    sth r0, 0x12e(r30)
    stfs f0, 0x11c(r30)
    stfs f0, 0x1a8(r30)
    stfs f0, 0x1a0(r30)
    lha r3, 0xf4(r30)
    cmpwi r3, 0x2a
    beq L_00014398
    cmpwi r3, 0x2b
    bne L_000143AC
    L_00014398:
    li r3, 0x10
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_00014410
    L_000143AC:
    cmpwi r3, 0x21
    beq L_000143BC
    cmpwi r3, 0x22
    bne L_000143D0
    L_000143BC:
    li r3, 0xe
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_00014410
    L_000143D0:
    subi r0, r3, 0x2c
    clrlwi r0, r0, 16
    cmplwi r0, 0x1
    ble L_000143E8
    cmpwi r3, 0x42
    bne L_00014400
    L_000143E8:
    li r3, 0x1
    li r0, 0xb
    stb r3, 0x204(r30)
    stw r0, 0x8(r29)
    stb r3, 0xc(r29)
    b L_00014410
    L_00014400:
    li r3, 0xb
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    L_00014410:
    li r3, 0x1
    b L_00016154
    L_00014418:
    cmplwi r4, 0xb
    bne L_00014564
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_000144DC
    li r3, 0x0
    bl fn_8001DB04
    mr. r31, r3
    bne L_00014450
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_000144D4
    L_00014450:
    lwz r5, 0x94(r30)
    lis r3, 0x1
    lwz r4, 0x124(r30)
    addi r0, r3, -0x8000
    subf r3, r5, r4
    clrlwi r3, r3, 16
    cmpw r3, r0
    bge L_0001448C
    lis r4, lbl_11_rodata_CCC@ha
    addi r3, r30, 0x1e4
    addi r5, r4, lbl_11_rodata_CCC@l
    li r4, 0xb
    lfs f1, 0x0(r5)
    bl fn_80094B80
    b L_000144A4
    L_0001448C:
    lis r4, lbl_11_rodata_CCC@ha
    addi r3, r30, 0x1e4
    addi r5, r4, lbl_11_rodata_CCC@l
    li r4, 0xc
    lfs f1, 0x0(r5)
    bl fn_80094B80
    L_000144A4:
    lhz r0, 0x12e(r30)
    addi r3, r1, 0x1f0
    addi r4, r31, 0x80
    addi r5, r30, 0x80
    ori r0, r0, 0x8
    sth r0, 0x12e(r30)
    bl fn_8015E8A8
    lfs f1, 0x1f0(r1)
    lfs f2, 0x1f8(r1)
    bl fn_8015F1BC
    clrlwi r0, r3, 16
    stw r0, 0x124(r30)
    L_000144D4:
    li r3, 0x1
    b L_00016154
    L_000144DC:
    cmpwi r0, 0x3
    bne L_00016150
    lwz r3, 0x128(r30)
    li r4, 0x9
    bl fn_11_38D38
    lis r3, lbl_11_rodata_CD0@ha
    lis r4, lbl_11_rodata_CD4@ha
    addi r5, r3, lbl_11_rodata_CD0@l
    lfs f2, lbl_11_rodata_CD4@l(r4)
    lfs f0, 0x0(r5)
    lis r3, lbl_80385AF8@ha
    lwz r4, 0x124(r30)
    fmuls f1, f0, f1
    lfs f0, lbl_80385AF8@l(r3)
    lwz r3, 0x94(r30)
    fdivs f1, f1, f2
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x2b0(r1)
    lwz r5, 0x2b4(r1)
    bl fn_11_416B8
    stw r3, 0x94(r30)
    mr r3, r30
    bl fn_11_1761C
    lwz r3, 0x94(r30)
    lwz r0, 0x124(r30)
    cmpw r3, r0
    bne L_0001455C
    li r3, 0xc
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    L_0001455C:
    li r3, 0x1
    b L_00016154
    L_00014564:
    cmplwi r4, 0xc
    bne L_00014AD4
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_00014820
    li r3, 0x0
    bl fn_8001DB04
    cmplwi r3, 0x0
    bne L_0001459C
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_00014818
    L_0001459C:
    lis r4, lbl_11_rodata_C4C@ha
    addi r3, r1, 0x90
    addi r7, r4, lbl_11_rodata_C4C@l
    li r4, 0x0
    lwz r6, 0x0(r7)
    lwz r5, 0x4(r7)
    lwz r0, 0x8(r7)
    stw r6, 0x1e0(r1)
    stw r5, 0x1e4(r1)
    stw r0, 0x1e8(r1)
    bl fn_11_161C8
    lhz r0, 0x12e(r30)
    lis r3, lbl_11_rodata_CC0@ha
    lfs f1, lbl_11_rodata_CC0@l(r3)
    ori r0, r0, 0x1
    sth r0, 0x12e(r30)
    stfs f1, 0x11c(r30)
    lhz r0, 0x12e(r30)
    ori r0, r0, 0x2
    sth r0, 0x12e(r30)
    lha r0, 0xf4(r30)
    cmpwi r0, 0x2c
    bne L_00014758
    lis r3, lbl_11_rodata_CBC@ha
    mr r6, r30
    lfs f2, lbl_11_rodata_CBC@l(r3)
    addi r4, r30, 0x80
    li r3, 0x2d
    li r5, 0x0
    bl fn_800911D4
    lis r4, lbl_11_rodata_CCC@ha
    stw r3, 0x39c(r30)
    lfs f1, lbl_11_rodata_CCC@l(r4)
    addi r3, r30, 0x1e4
    li r4, 0x9
    bl fn_80094B80
    lis r4, lbl_11_rodata_CE0@ha
    lis r3, lbl_11_rodata_CBC@ha
    lfs f0, lbl_11_rodata_CE0@l(r4)
    mr r5, r30
    lfs f1, lbl_11_rodata_CBC@l(r3)
    addi r3, r1, 0x80
    stfs f0, 0x11c(r30)
    addi r4, r1, 0x90
    addi r7, r1, 0x1e0
    li r6, 0x89
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lwz r5, 0x90(r1)
    addi r3, r1, 0x78
    lwz r0, 0x94(r1)
    addi r4, r30, 0x40
    stw r5, 0x78(r1)
    stw r0, 0x7c(r1)
    bl fn_800D2EF8
    lwz r5, 0x90(r1)
    lis r3, lbl_11_rodata_CC0@ha
    lwz r0, 0x94(r1)
    addi r4, r3, lbl_11_rodata_CC0@l
    stw r5, 0x70(r1)
    addi r3, r1, 0x70
    lfs f1, 0x0(r4)
    stw r0, 0x74(r1)
    lfs f0, 0x11c(r30)
    fdivs f1, f1, f0
    bl fn_800D24DC
    lwz r5, 0x90(r1)
    lis r3, lbl_11_rodata_CB8@ha
    lwz r0, 0x94(r1)
    addi r4, r3, lbl_11_rodata_CB8@l
    stw r5, 0x68(r1)
    addi r3, r1, 0x68
    lfs f0, 0x0(r4)
    li r4, 0x0
    stw r0, 0x6c(r1)
    lfs f1, 0x11c(r30)
    fadds f2, f0, f1
    bl fn_800D32DC
    lis r3, lbl_11_rodata_CC0@ha
    mr r5, r30
    addi r4, r3, lbl_11_rodata_CC0@l
    addi r3, r1, 0x60
    lfs f1, 0x0(r4)
    addi r4, r1, 0x90
    addi r7, r1, 0x1e0
    li r6, 0x8a
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lwz r5, 0x90(r1)
    addi r3, r1, 0x58
    lwz r0, 0x94(r1)
    addi r4, r30, 0x40
    stw r5, 0x58(r1)
    stw r0, 0x5c(r1)
    bl fn_800D2EF8
    lwz r5, 0x90(r1)
    lis r3, lbl_11_rodata_CC0@ha
    lwz r0, 0x94(r1)
    addi r4, r3, lbl_11_rodata_CC0@l
    stw r5, 0x50(r1)
    addi r3, r1, 0x50
    lfs f1, 0x0(r4)
    stw r0, 0x54(r1)
    lfs f0, 0x11c(r30)
    fdivs f1, f1, f0
    bl fn_800D23DC
    b L_00014818
    L_00014758:
    cmpwi r0, 0x2d
    bne L_00014818
    lis r3, lbl_11_rodata_CBC@ha
    mr r6, r30
    lfs f2, lbl_11_rodata_CBC@l(r3)
    addi r4, r30, 0x80
    li r3, 0x31
    li r5, 0x0
    bl fn_800911D4
    lis r4, lbl_11_rodata_CCC@ha
    stw r3, 0x39c(r30)
    lfs f1, lbl_11_rodata_CCC@l(r4)
    addi r3, r30, 0x1e4
    li r4, 0x8
    bl fn_80094B80
    lis r4, lbl_11_rodata_CE4@ha
    lis r3, lbl_11_rodata_CC0@ha
    lfs f0, lbl_11_rodata_CE4@l(r4)
    mr r5, r30
    lfs f1, lbl_11_rodata_CC0@l(r3)
    addi r3, r1, 0x48
    stfs f0, 0x11c(r30)
    addi r4, r1, 0x90
    addi r7, r1, 0x1e0
    li r6, 0x91
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lwz r5, 0x90(r1)
    addi r3, r1, 0x40
    lwz r0, 0x94(r1)
    addi r4, r30, 0x40
    stw r5, 0x40(r1)
    stw r0, 0x44(r1)
    bl fn_800D2EF8
    lwz r5, 0x90(r1)
    lis r3, lbl_11_rodata_CC0@ha
    lwz r0, 0x94(r1)
    addi r4, r3, lbl_11_rodata_CC0@l
    stw r5, 0x38(r1)
    addi r3, r1, 0x38
    lfs f0, 0x0(r4)
    li r4, 0x0
    stw r0, 0x3c(r1)
    lfs f1, 0x11c(r30)
    fadds f2, f0, f1
    bl fn_800D32DC
    L_00014818:
    li r3, 0x1
    b L_00016154
    L_00014820:
    cmpwi r0, 0x3
    bne L_00016150
    li r3, 0x0
    bl fn_8001DB04
    lis r4, lbl_80385B08@ha
    lfs f1, 0x11c(r30)
    lfs f0, lbl_80385B08@l(r4)
    mr. r31, r3
    fsubs f0, f1, f0
    stfs f0, 0x11c(r30)
    bne L_00014860
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_00014AC4
    L_00014860:
    lis r3, lbl_11_rodata_CBC@ha
    lfs f1, 0x11c(r30)
    lfs f0, lbl_11_rodata_CBC@l(r3)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00014AC4
    lwz r3, 0x94(r30)
    bl fn_8015F068
    stfs f1, 0x1b0(r1)
    lwz r3, 0x94(r30)
    bl fn_8015EFD0
    stfs f1, 0x1b8(r1)
    addi r3, r1, 0x1c0
    addi r4, r31, 0x80
    addi r5, r30, 0x80
    bl fn_8015E8A8
    addi r3, r1, 0x1c0
    bl fn_8015ECE4
    lis r3, lbl_11_rodata_CBC@ha
    lfs f0, lbl_11_rodata_CBC@l(r3)
    fcmpu cr0, f0, f1
    beq L_000148C8
    lfs f0, 0x1c4(r1)
    fdivs f0, f0, f1
    stfs f0, 0x1b4(r1)
    b L_000148CC
    L_000148C8:
    stfs f0, 0x1b4(r1)
    L_000148CC:
    addi r3, r1, 0x1d0
    addi r4, r30, 0x80
    bl fn_11_161AC
    lha r0, 0xf4(r30)
    cmpwi r0, 0x2e
    bge L_000148FC
    cmpwi r0, 0x23
    beq L_00014908
    blt L_00014A68
    cmpwi r0, 0x2c
    bge L_00014908
    b L_00014A68
    L_000148FC:
    cmpwi r0, 0x42
    beq L_00014908
    b L_00014A68
    L_00014908:
    lis r4, lbl_11_rodata_CBC@ha
    lwz r3, 0x39c(r30)
    lfs f1, lbl_11_rodata_CBC@l(r4)
    bl fn_80091020
    stw r3, 0x39c(r30)
    lis r3, lbl_11_rodata_CC0@ha
    lfs f1, lbl_11_rodata_CC0@l(r3)
    lfs f0, 0x1d4(r1)
    fadds f0, f0, f1
    stfs f0, 0x1d4(r1)
    lha r0, 0xf4(r30)
    cmpwi r0, 0x2c
    bne L_00014A04
    addi r3, r1, 0x1b0
    addi r4, r31, 0x80
    addi r5, r1, 0x1d0
    bl fn_8015E8A8
    lfs f1, 0x1c0(r1)
    lfs f2, 0x1c8(r1)
    bl fn_8015F1BC
    lwz r0, 0x94(r30)
    subf r0, r0, r3
    clrlwi r4, r0, 16
    cmpwi r4, 0x2000
    blt L_000149A8
    lis r3, 0x1
    subi r0, r3, 0x2000
    cmpw r4, r0
    bgt L_000149A8
    addi r3, r1, 0x1b0
    bl fn_8015ECE4
    fmr f31, f1
    lwz r3, 0x94(r30)
    bl fn_8015F068
    fmuls f0, f31, f1
    stfs f0, 0x1b0(r1)
    lwz r3, 0x94(r30)
    bl fn_8015EFD0
    fmuls f0, f31, f1
    stfs f0, 0x1b8(r1)
    L_000149A8:
    mr r3, r30
    addi r4, r1, 0x1d0
    addi r5, r1, 0x1b0
    li r6, 0x50
    bl fn_11_42174
    lis r3, lbl_11_rodata_C58@ha
    lis r4, lbl_11_rodata_CC0@ha
    addi r6, r3, lbl_11_rodata_C58@l
    mr r3, r30
    lwz r9, 0x0(r6)
    addi r7, r4, lbl_11_rodata_CC0@l
    lwz r8, 0x4(r6)
    addi r5, r30, 0x40
    lwz r0, 0x8(r6)
    addi r6, r1, 0x19c
    stw r9, 0x19c(r1)
    li r4, 0x50
    lfs f1, 0x0(r7)
    li r7, 0x1
    stw r8, 0x1a0(r1)
    stw r0, 0x1a4(r1)
    bl fn_800CF3D0
    b L_00014A68
    L_00014A04:
    fadds f0, f0, f1
    mr r3, r30
    addi r4, r1, 0x1d0
    addi r5, r30, 0x40
    li r6, 0x51
    stfs f0, 0x1d4(r1)
    stfs f1, 0x120(r30)
    bl fn_11_42710
    lis r3, lbl_11_rodata_C64@ha
    lis r4, lbl_11_rodata_CC0@ha
    addi r6, r3, lbl_11_rodata_C64@l
    mr r3, r30
    lwz r9, 0x0(r6)
    addi r7, r4, lbl_11_rodata_CC0@l
    lwz r8, 0x4(r6)
    addi r5, r30, 0x40
    lwz r0, 0x8(r6)
    addi r6, r1, 0x190
    stw r9, 0x190(r1)
    li r4, 0x51
    lfs f1, 0x0(r7)
    li r7, 0x1
    stw r8, 0x194(r1)
    stw r0, 0x198(r1)
    bl fn_800CF3D0
    L_00014A68:
    lis r3, lbl_11_rodata_CBC@ha
    lfs f0, lbl_11_rodata_CBC@l(r3)
    stfs f0, 0x11c(r30)
    lha r0, 0xf4(r30)
    cmpwi r0, 0x2d
    bne L_00014A90
    lwz r3, 0x128(r30)
    li r4, 0x1
    bl fn_11_38D38
    stfs f1, 0x11c(r30)
    L_00014A90:
    lis r3, lbl_11_rodata_CC0@ha
    lfs f1, 0x120(r30)
    addi r4, r3, lbl_11_rodata_CC0@l
    li r0, 0x1
    lfs f0, 0x0(r4)
    li r3, 0xd
    fsubs f0, f1, f0
    stfs f0, 0x120(r30)
    lhz r4, 0x12e(r30)
    rlwinm r4, r4, 0, 31, 29
    sth r4, 0x12e(r30)
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    L_00014AC4:
    mr r3, r30
    bl fn_11_1761C
    li r3, 0x1
    b L_00016154
    L_00014AD4:
    cmplwi r4, 0xd
    bne L_00014D38
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_00014AF0
    li r3, 0x1
    b L_00016154
    L_00014AF0:
    cmpwi r0, 0x3
    bne L_00016150
    li r3, 0x0
    bl fn_8001DB04
    mr. r31, r3
    li r28, 0x0
    bne L_00014B20
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_00014D28
    L_00014B20:
    lis r3, lbl_80385B08@ha
    lfs f1, 0x11c(r30)
    lfs f0, lbl_80385B08@l(r3)
    fsubs f0, f1, f0
    stfs f0, 0x11c(r30)
    lha r0, 0xf4(r30)
    cmpwi r0, 0x2c
    bne L_00014B54
    lbz r0, 0x204(r30)
    cmpwi r0, 0x1
    bne L_00014B54
    li r28, 0x1
    b L_00014B84
    L_00014B54:
    lbz r0, 0x204(r30)
    cmpwi r0, 0x1
    bne L_00014B84
    lha r0, 0x1ea(r30)
    cmpwi r0, 0x1
    beq L_00014B84
    lis r4, lbl_11_rodata_CCC@ha
    addi r3, r30, 0x1e4
    addi r5, r4, lbl_11_rodata_CCC@l
    li r4, 0x1
    lfs f1, 0x0(r5)
    bl fn_80094B80
    L_00014B84:
    lha r0, 0xf4(r30)
    cmpwi r0, 0x2d
    bne L_00014BAC
    lis r3, lbl_11_rodata_CBC@ha
    lfs f1, 0x11c(r30)
    lfs f0, lbl_11_rodata_CBC@l(r3)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00014BAC
    li r28, 0x1
    L_00014BAC:
    cmpwi r28, 0x0
    beq L_00014D28
    lis r3, lbl_11_rodata_CBC@ha
    lfs f1, 0x120(r30)
    lfs f0, lbl_11_rodata_CBC@l(r3)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00014D18
    addi r3, r1, 0x180
    addi r4, r31, 0x80
    addi r5, r30, 0x80
    bl fn_8015E8A8
    addi r3, r1, 0x180
    bl fn_8015ECE4
    lis r3, lbl_11_rodata_CE8@ha
    lfs f0, lbl_11_rodata_CE8@l(r3)
    fcmpo cr0, f1, f0
    ble L_00014C68
    li r3, 0x3
    bl fn_80015AB8
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    lis r4, lbl_11_rodata_D38@ha
    stw r3, 0x2b4(r1)
    addi r5, r4, lbl_11_rodata_D38@l
    lis r3, lbl_11_rodata_CB4@ha
    stw r0, 0x2b0(r1)
    addi r4, r3, lbl_11_rodata_CB4@l
    lfd f2, 0x0(r5)
    lis r3, lbl_11_rodata_CEC@ha
    lfd f0, 0x2b0(r1)
    lfs f1, 0x0(r4)
    fsubs f2, f0, f2
    lfs f0, lbl_11_rodata_CEC@l(r3)
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    bge L_00014C54
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_00014D28
    L_00014C54:
    li r3, 0x9
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_00014D28
    L_00014C68:
    lis r3, lbl_11_rodata_CF0@ha
    lfs f1, 0x1bc(r30)
    lfs f0, lbl_11_rodata_CF0@l(r3)
    fcmpo cr0, f1, f0
    bge L_00014CA4
    lis r3, lbl_11_rodata_CBC@ha
    lfs f0, lbl_11_rodata_CBC@l(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00014CA4
    li r3, 0x11
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_00014D28
    L_00014CA4:
    li r3, 0x3
    bl fn_80015AB8
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    lis r4, lbl_11_rodata_D38@ha
    stw r3, 0x2b4(r1)
    addi r5, r4, lbl_11_rodata_D38@l
    lis r3, lbl_11_rodata_CB4@ha
    stw r0, 0x2b0(r1)
    addi r4, r3, lbl_11_rodata_CB4@l
    lfd f2, 0x0(r5)
    lis r3, lbl_11_rodata_CEC@ha
    lfd f0, 0x2b0(r1)
    lfs f1, 0x0(r4)
    fsubs f2, f0, f2
    lfs f0, lbl_11_rodata_CEC@l(r3)
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    bge L_00014D04
    li r3, 0x9
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_00014D28
    L_00014D04:
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_00014D28
    L_00014D18:
    li r3, 0xb
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    L_00014D28:
    mr r3, r30
    bl fn_11_1761C
    li r3, 0x1
    b L_00016154
    L_00014D38:
    cmplwi r4, 0xe
    bne L_000154C4
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_00014D98
    lhz r0, 0x12e(r30)
    lis r3, lbl_11_rodata_CBC@ha
    addi r4, r3, lbl_11_rodata_CBC@l
    rlwinm r0, r0, 0, 31, 29
    lis r3, lbl_11_rodata_CC0@ha
    sth r0, 0x12e(r30)
    lfs f0, lbl_11_rodata_CC0@l(r3)
    li r3, 0x1
    lhz r0, 0x12e(r30)
    lfs f1, 0x0(r4)
    rlwinm r0, r0, 0, 28, 26
    sth r0, 0x12e(r30)
    lhz r0, 0x12e(r30)
    rlwinm r0, r0, 0, 27, 25
    sth r0, 0x12e(r30)
    stfs f1, 0x1a8(r30)
    stfs f1, 0x1a0(r30)
    stfs f0, 0x11c(r30)
    b L_00016154
    L_00014D98:
    cmpwi r0, 0x2
    bne L_00014DCC
    lhz r0, 0x12e(r30)
    li r3, 0x1
    rlwinm r0, r0, 0, 31, 29
    sth r0, 0x12e(r30)
    lhz r0, 0x12e(r30)
    rlwinm r0, r0, 0, 28, 26
    sth r0, 0x12e(r30)
    lhz r0, 0x12e(r30)
    rlwinm r0, r0, 0, 27, 25
    sth r0, 0x12e(r30)
    b L_00016154
    L_00014DCC:
    cmpwi r0, 0x3
    bne L_00016150
    li r3, 0x0
    bl fn_8001DB04
    mr. r31, r3
    bne L_00014DF8
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_000154B4
    L_00014DF8:
    lhz r0, 0x12e(r30)
    rlwinm. r0, r0, 0, 30, 30
    beq L_000153CC
    lwz r3, 0x94(r30)
    lwz r0, 0x124(r30)
    cmpw r3, r0
    beq L_00014E88
    lis r3, lbl_11_rodata_CF4@ha
    lfs f0, 0x120(r30)
    lfs f1, lbl_11_rodata_CF4@l(r3)
    fcmpu cr0, f1, f0
    bne L_00014E88
    lwz r3, 0x128(r30)
    li r4, 0x9
    bl fn_11_38D38
    lis r3, lbl_11_rodata_CD0@ha
    lis r4, lbl_11_rodata_CD4@ha
    addi r5, r3, lbl_11_rodata_CD0@l
    lfs f2, lbl_11_rodata_CD4@l(r4)
    lfs f0, 0x0(r5)
    lis r3, lbl_80385AF8@ha
    lwz r4, 0x124(r30)
    fmuls f1, f0, f1
    lfs f0, lbl_80385AF8@l(r3)
    lwz r3, 0x94(r30)
    fdivs f1, f1, f2
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x2b0(r1)
    lwz r5, 0x2b4(r1)
    bl fn_11_416B8
    stw r3, 0x94(r30)
    lhz r0, 0x12e(r30)
    ori r0, r0, 0x8
    sth r0, 0x12e(r30)
    b L_000154B4
    L_00014E88:
    lwz r3, 0x128(r30)
    li r4, 0x9
    bl fn_11_38D38
    lis r3, lbl_11_rodata_CD0@ha
    lis r4, lbl_11_rodata_CD4@ha
    addi r5, r3, lbl_11_rodata_CD0@l
    lfs f2, lbl_11_rodata_CD4@l(r4)
    lfs f0, 0x0(r5)
    lis r3, lbl_80385AF8@ha
    addi r4, r31, 0x80
    addi r5, r30, 0x80
    fmuls f1, f0, f1
    lfs f0, lbl_80385AF8@l(r3)
    addi r3, r1, 0x170
    fdivs f1, f1, f2
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x2b0(r1)
    lwz r28, 0x2b4(r1)
    bl fn_8015E8A8
    lfs f1, 0x170(r1)
    lfs f2, 0x178(r1)
    bl fn_8015F1BC
    clrlwi r3, r3, 16
    srawi r0, r28, 2
    stw r3, 0x124(r30)
    addze r5, r0
    lwz r3, 0x94(r30)
    lwz r4, 0x124(r30)
    bl fn_11_416B8
    stw r3, 0x94(r30)
    lis r3, lbl_80385B08@ha
    addi r4, r3, lbl_80385B08@l
    lfs f2, 0x11c(r30)
    lis r3, lbl_11_rodata_CBC@ha
    lfs f1, 0x0(r4)
    lfs f0, lbl_11_rodata_CBC@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x11c(r30)
    lfs f1, 0x11c(r30)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_000152AC
    lwz r3, 0x94(r30)
    bl fn_8015F068
    stfs f1, 0x140(r1)
    lwz r3, 0x94(r30)
    bl fn_8015EFD0
    stfs f1, 0x148(r1)
    addi r3, r1, 0x160
    addi r4, r31, 0x80
    bl fn_11_161AC
    lis r3, lbl_11_rodata_CF8@ha
    lfs f1, 0x164(r1)
    addi r4, r3, lbl_11_rodata_CF8@l
    addi r3, r1, 0x150
    lfs f0, 0x0(r4)
    addi r4, r1, 0x160
    addi r5, r30, 0x80
    fsubs f0, f1, f0
    stfs f0, 0x164(r1)
    bl fn_8015E8A8
    addi r3, r1, 0x150
    bl fn_8015ECE4
    lis r3, lbl_11_rodata_CBC@ha
    lfs f0, lbl_11_rodata_CBC@l(r3)
    fcmpu cr0, f0, f1
    beq L_00014FA8
    lfs f0, 0x154(r1)
    fdivs f0, f0, f1
    stfs f0, 0x144(r1)
    b L_00014FAC
    L_00014FA8:
    stfs f0, 0x144(r1)
    L_00014FAC:
    li r3, 0x3
    bl fn_80015AB8
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    lis r4, lbl_11_rodata_D38@ha
    stw r3, 0x2b4(r1)
    addi r5, r4, lbl_11_rodata_D38@l
    lis r3, lbl_11_rodata_CB4@ha
    stw r0, 0x2b0(r1)
    addi r4, r3, lbl_11_rodata_CB4@l
    lfd f2, 0x0(r5)
    lis r3, lbl_11_rodata_CB8@ha
    lfd f1, 0x2b0(r1)
    addi r5, r3, lbl_11_rodata_CB8@l
    lfs f0, 0x0(r4)
    lis r3, lbl_11_rodata_CFC@ha
    fsubs f3, f1, f2
    addi r4, r3, lbl_11_rodata_CFC@l
    lfs f2, 0x0(r5)
    li r3, 0x3
    lfs f1, 0x0(r4)
    fdivs f3, f3, f0
    lfs f0, 0x140(r1)
    fsubs f2, f3, f2
    fmadds f0, f1, f2, f0
    stfs f0, 0x140(r1)
    bl fn_80015AB8
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    lis r4, lbl_11_rodata_D38@ha
    stw r3, 0x2bc(r1)
    addi r5, r4, lbl_11_rodata_D38@l
    lis r3, lbl_11_rodata_CB4@ha
    stw r0, 0x2b8(r1)
    addi r4, r3, lbl_11_rodata_CB4@l
    lfd f2, 0x0(r5)
    lis r3, lbl_11_rodata_CB8@ha
    lfd f1, 0x2b8(r1)
    addi r5, r3, lbl_11_rodata_CB8@l
    lfs f0, 0x0(r4)
    lis r3, lbl_11_rodata_CFC@ha
    fsubs f3, f1, f2
    addi r4, r3, lbl_11_rodata_CFC@l
    lfs f2, 0x0(r5)
    li r3, 0x3
    lfs f1, 0x0(r4)
    fdivs f3, f3, f0
    lfs f0, 0x144(r1)
    fsubs f2, f3, f2
    fmadds f0, f1, f2, f0
    stfs f0, 0x144(r1)
    bl fn_80015AB8
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    lis r4, lbl_11_rodata_D38@ha
    stw r3, 0x2c4(r1)
    addi r5, r4, lbl_11_rodata_D38@l
    lis r3, lbl_11_rodata_CB4@ha
    stw r0, 0x2c0(r1)
    addi r4, r3, lbl_11_rodata_CB4@l
    lfd f2, 0x0(r5)
    lis r3, lbl_11_rodata_CB8@ha
    lfd f1, 0x2c0(r1)
    addi r5, r3, lbl_11_rodata_CB8@l
    lfs f0, 0x0(r4)
    lis r3, lbl_11_rodata_CFC@ha
    fsubs f3, f1, f2
    addi r4, r3, lbl_11_rodata_CFC@l
    lfs f2, 0x0(r5)
    addi r3, r1, 0x160
    lfs f1, 0x0(r4)
    addi r4, r30, 0x80
    fdivs f3, f3, f0
    lfs f0, 0x148(r1)
    fsubs f2, f3, f2
    fmadds f0, f1, f2, f0
    stfs f0, 0x148(r1)
    bl fn_11_161AC
    lha r3, 0xf4(r30)
    cmpwi r3, 0x23
    bge L_0001524C
    cmpwi r3, 0x21
    bge L_000150FC
    b L_0001524C
    L_000150FC:
    lhz r0, 0x12e(r30)
    subi r4, r3, 0x21
    subfic r3, r3, 0x21
    nor r3, r4, r3
    rlwinm. r0, r0, 0, 27, 27
    srawi r3, r3, 31
    addi r31, r3, 0x58
    beq L_000151B0
    lis r6, lbl_11_rodata_D00@ha
    lis r5, lbl_11_rodata_D04@ha
    lis r4, lbl_11_rodata_D08@ha
    lfs f2, lbl_11_rodata_D00@l(r6)
    lfs f1, lbl_11_rodata_D04@l(r5)
    addi r3, r30, 0x40
    lfs f0, lbl_11_rodata_D08@l(r4)
    stfs f2, 0x160(r1)
    stfs f1, 0x164(r1)
    stfs f0, 0x168(r1)
    bl fn_8015D214
    addi r3, r1, 0x160
    mr r4, r3
    bl fn_8015EA1C
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x160
    addi r5, r1, 0x140
    bl fn_11_42154
    lis r3, lbl_11_rodata_C70@ha
    lis r4, lbl_11_rodata_CC0@ha
    addi r5, r3, lbl_11_rodata_C70@l
    mr r3, r30
    lwz r6, 0x0(r5)
    addi r7, r4, lbl_11_rodata_CC0@l
    lwz r8, 0x4(r5)
    mr r4, r31
    lwz r0, 0x8(r5)
    addi r5, r30, 0x40
    stw r6, 0x12c(r1)
    addi r6, r1, 0x12c
    lfs f1, 0x0(r7)
    li r7, 0x1
    stw r8, 0x130(r1)
    stw r0, 0x134(r1)
    bl fn_800CF3D0
    b L_00015240
    L_000151B0:
    lis r6, lbl_11_rodata_D0C@ha
    lis r5, lbl_11_rodata_D04@ha
    lis r4, lbl_11_rodata_D08@ha
    lfs f2, lbl_11_rodata_D0C@l(r6)
    lfs f1, lbl_11_rodata_D04@l(r5)
    addi r3, r30, 0x40
    lfs f0, lbl_11_rodata_D08@l(r4)
    stfs f2, 0x160(r1)
    stfs f1, 0x164(r1)
    stfs f0, 0x168(r1)
    bl fn_8015D214
    addi r3, r1, 0x160
    mr r4, r3
    bl fn_8015EA1C
    mr r3, r30
    mr r6, r31
    addi r4, r1, 0x160
    addi r5, r1, 0x140
    bl fn_11_42154
    lis r3, lbl_11_rodata_C7C@ha
    lis r4, lbl_11_rodata_CC0@ha
    addi r5, r3, lbl_11_rodata_C7C@l
    mr r3, r30
    lwz r6, 0x0(r5)
    addi r7, r4, lbl_11_rodata_CC0@l
    lwz r8, 0x4(r5)
    mr r4, r31
    lwz r0, 0x8(r5)
    addi r5, r30, 0x40
    stw r6, 0x120(r1)
    addi r6, r1, 0x120
    lfs f1, 0x0(r7)
    li r7, 0x1
    stw r8, 0x124(r1)
    stw r0, 0x128(r1)
    bl fn_800CF3D0
    L_00015240:
    lhz r0, 0x12e(r30)
    xori r0, r0, 0x10
    sth r0, 0x12e(r30)
    L_0001524C:
    lhz r0, 0x12e(r30)
    lis r3, lbl_11_rodata_CC0@ha
    addi r5, r3, lbl_11_rodata_CC0@l
    lis r4, lbl_11_rodata_D10@ha
    ori r0, r0, 0x20
    lfs f0, 0x0(r5)
    sth r0, 0x12e(r30)
    lis r3, lbl_11_rodata_CBC@ha
    lfs f1, lbl_11_rodata_D10@l(r4)
    lfs f2, 0x120(r30)
    fsubs f2, f2, f0
    lfs f0, lbl_11_rodata_CBC@l(r3)
    stfs f2, 0x120(r30)
    stfs f1, 0x11c(r30)
    lfs f1, 0x120(r30)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_000152AC
    lhz r0, 0x12e(r30)
    rlwinm r0, r0, 0, 31, 29
    sth r0, 0x12e(r30)
    lhz r0, 0x12e(r30)
    rlwinm r0, r0, 0, 27, 25
    sth r0, 0x12e(r30)
    L_000152AC:
    lhz r0, 0x12e(r30)
    rlwinm. r0, r0, 0, 26, 26
    beq L_000154B4
    li r3, 0x3
    bl fn_80015AB8
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    lis r4, lbl_11_rodata_D38@ha
    stw r3, 0x2c4(r1)
    addi r5, r4, lbl_11_rodata_D38@l
    lis r3, lbl_11_rodata_CB4@ha
    stw r0, 0x2c0(r1)
    addi r4, r3, lbl_11_rodata_CB4@l
    lfd f2, 0x0(r5)
    lis r3, lbl_11_rodata_CB8@ha
    lfd f1, 0x2c0(r1)
    addi r5, r3, lbl_11_rodata_CB8@l
    lfs f0, 0x0(r4)
    lis r3, lbl_11_rodata_CCC@ha
    fsubs f3, f1, f2
    addi r4, r3, lbl_11_rodata_CCC@l
    lfs f2, 0x0(r5)
    li r3, 0x3
    lfs f1, 0x0(r4)
    fdivs f3, f3, f0
    lfs f0, 0x80(r30)
    fsubs f2, f3, f2
    fmadds f0, f1, f2, f0
    stfs f0, 0x80(r30)
    bl fn_80015AB8
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x2bc(r1)
    lis r4, lbl_11_rodata_D38@ha
    lis r3, lbl_11_rodata_CB4@ha
    lfd f1, lbl_11_rodata_D38@l(r4)
    stw r0, 0x2b8(r1)
    addi r5, r3, lbl_11_rodata_CB4@l
    lis r3, lbl_11_rodata_CCC@ha
    lfs f2, 0x0(r5)
    lfd f0, 0x2b8(r1)
    addi r4, r3, lbl_11_rodata_CCC@l
    li r3, 0x3
    fsubs f3, f0, f1
    lfs f1, 0x0(r4)
    lfs f0, 0x84(r30)
    fdivs f2, f3, f2
    fmadds f0, f1, f2, f0
    stfs f0, 0x84(r30)
    bl fn_80015AB8
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x2b4(r1)
    lis r4, lbl_11_rodata_D38@ha
    lis r3, lbl_11_rodata_CB4@ha
    lfd f2, lbl_11_rodata_D38@l(r4)
    stw r0, 0x2b0(r1)
    addi r5, r3, lbl_11_rodata_CB4@l
    lis r3, lbl_11_rodata_CB8@ha
    lfs f0, 0x0(r5)
    lfd f1, 0x2b0(r1)
    addi r4, r3, lbl_11_rodata_CB8@l
    lis r3, lbl_11_rodata_CCC@ha
    fsubs f3, f1, f2
    lfs f2, 0x0(r4)
    lfs f1, lbl_11_rodata_CCC@l(r3)
    fdivs f3, f3, f0
    lfs f0, 0x88(r30)
    fsubs f2, f3, f2
    fmadds f0, f1, f2, f0
    stfs f0, 0x88(r30)
    b L_000154B4
    L_000153CC:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_CBC@ha
    lfs f2, 0x11c(r30)
    lfs f0, lbl_80385B08@l(r4)
    lfs f1, lbl_11_rodata_CBC@l(r3)
    fsubs f0, f2, f0
    stfs f0, 0x11c(r30)
    lfs f0, 0x11c(r30)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne L_000154B4
    lfs f0, 0x120(r30)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne L_0001545C
    lwz r3, 0x128(r30)
    li r4, 0x4
    bl fn_11_38D38
    lfs f2, 0x1bc(r30)
    fcmpo cr0, f2, f1
    cror eq, gt, eq
    beq L_00015434
    lis r3, lbl_11_rodata_CBC@ha
    lfs f0, lbl_11_rodata_CBC@l(r3)
    fcmpo cr0, f2, f0
    bge L_00015448
    L_00015434:
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_000154B4
    L_00015448:
    li r3, 0x6
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_000154B4
    L_0001545C:
    lhz r0, 0x12e(r30)
    lis r3, lbl_11_rodata_D14@ha
    addi r4, r3, lbl_11_rodata_D14@l
    addi r5, r30, 0x80
    ori r0, r0, 0x1
    lfs f1, 0x0(r4)
    sth r0, 0x12e(r30)
    lis r3, lbl_11_rodata_CF4@ha
    lfs f0, lbl_11_rodata_CF4@l(r3)
    addi r3, r1, 0x110
    stfs f1, 0x11c(r30)
    addi r4, r31, 0x80
    stfs f0, 0x120(r30)
    lhz r0, 0x12e(r30)
    ori r0, r0, 0x2
    sth r0, 0x12e(r30)
    bl fn_8015E8A8
    lfs f1, 0x110(r1)
    lfs f2, 0x118(r1)
    bl fn_8015F1BC
    clrlwi r0, r3, 16
    stw r0, 0x124(r30)
    L_000154B4:
    mr r3, r30
    bl fn_11_1761C
    li r3, 0x1
    b L_00016154
    L_000154C4:
    cmplwi r4, 0x10
    bne L_00015A38
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_000154EC
    lhz r0, 0x12e(r30)
    li r3, 0x1
    ori r0, r0, 0x1
    sth r0, 0x12e(r30)
    b L_00016154
    L_000154EC:
    cmpwi r0, 0x2
    bne L_0001552C
    lha r0, 0xf4(r30)
    cmpwi r0, 0x2a
    bne L_00015510
    addi r3, r30, 0x130
    li r4, 0x46
    bl fn_11_41EFC
    b L_0001551C
    L_00015510:
    addi r3, r30, 0x130
    li r4, 0x47
    bl fn_11_41EFC
    L_0001551C:
    addi r3, r30, 0x394
    bl fn_800D3124
    li r3, 0x1
    b L_00016154
    L_0001552C:
    cmpwi r0, 0x3
    bne L_00016150
    lhz r0, 0x12e(r30)
    clrlwi. r0, r0, 31
    bne L_000158B8
    lwz r3, 0x94(r30)
    lwz r0, 0x124(r30)
    cmpw r3, r0
    beq L_000155B0
    lwz r3, 0x128(r30)
    li r4, 0x9
    bl fn_11_38D38
    lis r3, lbl_11_rodata_CD0@ha
    lis r4, lbl_11_rodata_CD4@ha
    addi r5, r3, lbl_11_rodata_CD0@l
    lfs f2, lbl_11_rodata_CD4@l(r4)
    lfs f0, 0x0(r5)
    lis r3, lbl_80385AF8@ha
    lwz r4, 0x124(r30)
    fmuls f1, f0, f1
    lfs f0, lbl_80385AF8@l(r3)
    lwz r3, 0x94(r30)
    fdivs f1, f1, f2
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x2c0(r1)
    lwz r5, 0x2c4(r1)
    bl fn_11_416B8
    stw r3, 0x94(r30)
    lhz r0, 0x12e(r30)
    ori r0, r0, 0x8
    sth r0, 0x12e(r30)
    b L_00015A30
    L_000155B0:
    lis r3, lbl_11_rodata_CBC@ha
    lfs f2, 0x120(r30)
    lfs f1, lbl_11_rodata_CBC@l(r3)
    fcmpo cr0, f2, f1
    ble L_0001573C
    lis r3, lbl_80385B08@ha
    lfs f0, lbl_80385B08@l(r3)
    fsubs f0, f2, f0
    stfs f0, 0x120(r30)
    lbz r0, 0x204(r30)
    cmpwi r0, 0x1
    bne L_00015A30
    stfs f1, 0x120(r30)
    mr r3, r30
    li r4, 0x2
    bl fn_11_17720
    lha r5, 0xf4(r30)
    addi r3, r30, 0x130
    subi r4, r5, 0x2a
    subfic r0, r5, 0x2a
    nor r0, r4, r0
    srawi r4, r0, 31
    addi r29, r4, 0x4f
    mr r4, r29
    bl fn_11_41EFC
    mr r3, r30
    mr r6, r29
    addi r5, r30, 0x80
    li r4, 0x5
    bl fn_80026310
    addi r3, r30, 0x394
    bl fn_11_16180
    cmplwi r3, 0x0
    bne L_00015A30
    lis r3, lbl_11_rodata_C88@ha
    lis r4, lbl_11_rodata_C94@ha
    addi r5, r3, lbl_11_rodata_C88@l
    lwzu r11, lbl_11_rodata_C94@l(r4)
    lis r3, lbl_11_rodata_CC0@ha
    lwz r7, 0x0(r5)
    lhz r0, 0x4(r4)
    addi r6, r3, lbl_11_rodata_CC0@l
    lwz r9, 0x4(r5)
    addi r3, r1, 0x30
    lwz r12, 0x8(r5)
    mr r5, r30
    stw r7, 0x100(r1)
    addi r4, r30, 0x394
    lfs f1, 0x0(r6)
    addi r7, r1, 0x100
    stw r9, 0x104(r1)
    addi r8, r1, 0x88
    li r6, 0x98
    li r9, 0x4
    stw r12, 0x108(r1)
    li r10, 0x1
    stw r11, 0x88(r1)
    sth r0, 0x8c(r1)
    bl fn_800D335C
    lwz r5, 0x394(r30)
    addi r3, r1, 0x28
    lwz r0, 0x398(r30)
    addi r4, r30, 0x40
    stw r5, 0x28(r1)
    stw r0, 0x2c(r1)
    bl fn_800D2EF8
    lis r3, lbl_11_rodata_D1C@ha
    lwz r6, 0x394(r30)
    lwz r0, 0x398(r30)
    addi r5, r3, lbl_11_rodata_D1C@l
    lis r4, lbl_11_rodata_D18@ha
    lfs f2, 0x0(r5)
    lfs f1, lbl_11_rodata_D18@l(r4)
    addi r3, r1, 0x20
    stw r6, 0x20(r1)
    li r4, 0x0
    stw r0, 0x24(r1)
    bl fn_800D32DC
    lis r3, lbl_11_rodata_D1C@ha
    lwz r6, 0x394(r30)
    lwz r0, 0x398(r30)
    addi r5, r3, lbl_11_rodata_D1C@l
    lis r4, lbl_11_rodata_D20@ha
    lfs f2, 0x0(r5)
    lfs f1, lbl_11_rodata_D20@l(r4)
    addi r3, r1, 0x18
    stw r6, 0x18(r1)
    li r4, 0x1
    stw r0, 0x1c(r1)
    bl fn_800D32DC
    lwz r4, 0x394(r30)
    lis r3, lbl_11_rodata_D18@ha
    lwz r0, 0x398(r30)
    lfs f1, lbl_11_rodata_D18@l(r3)
    addi r3, r1, 0x10
    stw r4, 0x10(r1)
    stw r0, 0x14(r1)
    bl fn_800D245C
    b L_00015A30
    L_0001573C:
    stfs f1, 0xf4(r1)
    li r4, 0x5
    stfs f1, 0xf0(r1)
    lwz r3, 0x128(r30)
    bl fn_11_38D38
    lis r3, lbl_11_rodata_D24@ha
    lis r4, lbl_80385AF8@ha
    addi r5, r3, lbl_11_rodata_D24@l
    lfs f0, lbl_80385AF8@l(r4)
    lfs f2, 0x0(r5)
    addi r3, r30, 0x40
    fmuls f1, f2, f1
    fdivs f0, f1, f0
    stfs f0, 0xf8(r1)
    bl fn_8015D214
    addi r3, r1, 0xf0
    mr r4, r3
    bl fn_8015EAE8
    lfs f0, 0xf0(r1)
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_CBC@ha
    stfs f0, 0x1a0(r30)
    lfs f0, lbl_11_rodata_CBC@l(r3)
    lfs f1, 0xf8(r1)
    stfs f1, 0x1a8(r30)
    lfs f2, 0x11c(r30)
    lfs f1, lbl_80385B08@l(r4)
    fsubs f1, f2, f1
    stfs f1, 0x11c(r30)
    lfs f1, 0x11c(r30)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_000157E0
    lhz r4, 0x12e(r30)
    li r3, 0x2
    li r0, 0x1
    ori r4, r4, 0x1
    sth r4, 0x12e(r30)
    stfs f0, 0x11c(r30)
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    L_000157E0:
    lhz r0, 0x12e(r30)
    mr r3, r30
    rlwinm r0, r0, 0, 29, 27
    sth r0, 0x12e(r30)
    bl fn_11_1761C
    cmpwi r3, 0x0
    bne L_00015850
    lfs f0, 0x1a0(r30)
    lis r3, lbl_11_rodata_CBC@ha
    addi r5, r3, lbl_11_rodata_CBC@l
    li r0, 0x1
    fneg f2, f0
    lis r3, lbl_11_rodata_CDC@ha
    addi r4, r3, lbl_11_rodata_CDC@l
    lfs f1, 0x0(r5)
    lfs f0, 0x0(r4)
    li r3, 0x2
    stfs f2, 0x1a0(r30)
    lfs f2, 0x1a8(r30)
    fneg f2, f2
    stfs f2, 0x1a8(r30)
    lhz r4, 0x12e(r30)
    ori r4, r4, 0x1
    sth r4, 0x12e(r30)
    stfs f1, 0x11c(r30)
    stfs f0, 0x120(r30)
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    L_00015850:
    lhz r3, 0x12e(r30)
    rlwinm. r0, r3, 0, 21, 21
    bne L_00015864
    rlwinm. r0, r3, 0, 24, 24
    beq L_00015A30
    L_00015864:
    lfs f0, 0x1a0(r30)
    lis r3, lbl_11_rodata_CBC@ha
    addi r4, r3, lbl_11_rodata_CBC@l
    li r0, 0x1
    fneg f2, f0
    lis r3, lbl_11_rodata_CDC@ha
    lfs f1, 0x0(r4)
    li r4, 0x2
    lfs f0, lbl_11_rodata_CDC@l(r3)
    stfs f2, 0x1a0(r30)
    lfs f2, 0x1a8(r30)
    fneg f2, f2
    stfs f2, 0x1a8(r30)
    lhz r3, 0x12e(r30)
    ori r3, r3, 0x1
    sth r3, 0x12e(r30)
    stfs f1, 0x11c(r30)
    stw r4, 0x8(r29)
    stb r0, 0xc(r29)
    stfs f0, 0x120(r30)
    b L_00015A30
    L_000158B8:
    li r3, 0x0
    bl fn_8001DB04
    mr. r4, r3
    bne L_000158DC
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_00015A30
    L_000158DC:
    lbz r0, 0x4(r4)
    cmplwi r0, 0x5
    beq L_00015904
    cmplwi r0, 0x7
    beq L_00015904
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_00015A30
    L_00015904:
    addi r3, r1, 0xe0
    addi r4, r4, 0x80
    addi r5, r30, 0x80
    bl fn_8015E8A8
    li r3, 0x3
    bl fn_80015AB8
    lfs f1, 0xe0(r1)
    clrlwi r31, r3, 23
    lfs f2, 0xe8(r1)
    bl fn_8015F1BC
    add r3, r31, r3
    li r4, 0x5
    subi r0, r3, 0x100
    clrlwi r0, r0, 16
    stw r0, 0x124(r30)
    lwz r3, 0x128(r30)
    bl fn_11_38D38
    lis r4, lbl_11_rodata_D24@ha
    lis r3, lbl_11_rodata_CBC@ha
    lfs f2, lbl_11_rodata_D24@l(r4)
    lfs f0, lbl_11_rodata_CBC@l(r3)
    fmuls f31, f2, f1
    fcmpu cr0, f0, f31
    bne L_0001596C
    lis r3, lbl_11_rodata_CC0@ha
    lfs f31, lbl_11_rodata_CC0@l(r3)
    L_0001596C:
    li r3, 0x3
    bl fn_80015AB8
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x2c4(r1)
    lis r4, lbl_11_rodata_D38@ha
    lfd f1, lbl_11_rodata_D38@l(r4)
    lis r3, lbl_11_rodata_D2C@ha
    stw r0, 0x2c0(r1)
    addi r5, r3, lbl_11_rodata_D2C@l
    lfs f2, 0x0(r5)
    lis r4, lbl_11_rodata_CC8@ha
    lfd f0, 0x2c0(r1)
    lis r3, lbl_11_rodata_D28@ha
    addi r5, r4, lbl_11_rodata_CC8@l
    fsubs f3, f0, f1
    addi r4, r3, lbl_11_rodata_D28@l
    lfs f0, 0x0(r4)
    mr r3, r30
    lfs f1, 0x0(r5)
    li r4, 0xe
    fdivs f2, f3, f2
    fmadds f0, f1, f2, f0
    fdivs f0, f0, f31
    stfs f0, 0x11c(r30)
    stfs f1, 0x120(r30)
    bl fn_11_17720
    lis r3, lbl_11_rodata_CBC@ha
    li r4, 0x4
    lfs f0, lbl_11_rodata_CBC@l(r3)
    stfs f0, 0x1a8(r30)
    stfs f0, 0x1a0(r30)
    lwz r3, 0x128(r30)
    bl fn_11_38D38
    lfs f2, 0x1bc(r30)
    fcmpo cr0, f2, f1
    cror eq, gt, eq
    beq L_00015A14
    lis r3, lbl_11_rodata_CBC@ha
    lfs f0, lbl_11_rodata_CBC@l(r3)
    fcmpo cr0, f2, f0
    bge L_00015A24
    L_00015A14:
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    L_00015A24:
    lhz r0, 0x12e(r30)
    rlwinm r0, r0, 0, 16, 30
    sth r0, 0x12e(r30)
    L_00015A30:
    li r3, 0x1
    b L_00016154
    L_00015A38:
    cmplwi r4, 0x9
    bne L_00015E34
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_00015A6C
    lhz r0, 0x12e(r30)
    li r3, 0x1
    ori r0, r0, 0x1
    sth r0, 0x12e(r30)
    lhz r0, 0x12e(r30)
    ori r0, r0, 0x8
    sth r0, 0x12e(r30)
    b L_00016154
    L_00015A6C:
    cmpwi r0, 0x2
    bne L_00015A84
    lwz r0, 0x94(r30)
    li r3, 0x1
    stw r0, 0x124(r30)
    b L_00016154
    L_00015A84:
    cmpwi r0, 0x3
    bne L_00016150
    lhz r0, 0x12e(r30)
    clrlwi. r0, r0, 31
    bne L_00015D08
    lis r3, lbl_11_rodata_CBC@ha
    li r4, 0x5
    lfs f0, lbl_11_rodata_CBC@l(r3)
    stfs f0, 0xd4(r1)
    stfs f0, 0xd0(r1)
    lwz r3, 0x128(r30)
    bl fn_11_38D38
    lis r3, lbl_80385AF8@ha
    lfs f0, lbl_80385AF8@l(r3)
    fdivs f0, f1, f0
    stfs f0, 0xd8(r1)
    bl fn_8015D1C4
    lfs f1, 0x80(r30)
    lfs f2, 0x84(r30)
    lfs f3, 0x88(r30)
    bl fn_8015D840
    lwz r3, 0x124(r30)
    bl fn_8015D484
    lwz r3, 0x90(r30)
    bl fn_8015D2A4
    lwz r3, 0x98(r30)
    bl fn_8015D660
    addi r3, r1, 0x270
    bl fn_8015D25C
    addi r3, r1, 0xd0
    mr r4, r3
    bl fn_8015EAE8
    lfs f0, 0xd0(r1)
    mr r3, r30
    stfs f0, 0x1a0(r30)
    lfs f0, 0xd8(r1)
    stfs f0, 0x1a8(r30)
    bl fn_11_1761C
    cmpwi r3, 0x0
    bne L_00015B74
    lfs f0, 0x1a0(r30)
    lis r3, lbl_11_rodata_CBC@ha
    addi r4, r3, lbl_11_rodata_CBC@l
    li r0, 0x1
    fneg f2, f0
    lis r3, lbl_11_rodata_CDC@ha
    lfs f1, 0x0(r4)
    li r4, 0x2
    lfs f0, lbl_11_rodata_CDC@l(r3)
    stfs f2, 0x1a0(r30)
    lfs f2, 0x1a8(r30)
    fneg f2, f2
    stfs f2, 0x1a8(r30)
    lhz r3, 0x12e(r30)
    ori r3, r3, 0x1
    sth r3, 0x12e(r30)
    stfs f1, 0x11c(r30)
    stw r4, 0x8(r29)
    stb r0, 0xc(r29)
    stfs f0, 0x120(r30)
    L_00015B74:
    lis r4, lbl_11_rodata_C9C@ha
    addi r3, r30, 0x80
    addi r8, r4, lbl_11_rodata_C9C@l
    addi r4, r1, 0xa4
    lwz r7, 0x0(r8)
    addi r5, r1, 0x270
    lwz r6, 0x4(r8)
    lwz r0, 0x8(r8)
    stw r7, 0xa4(r1)
    stw r6, 0xa8(r1)
    stw r0, 0xac(r1)
    bl fn_11_41D64
    clrlwi. r0, r3, 24
    beq L_00015BB8
    lhz r0, 0x12e(r30)
    rlwinm. r0, r0, 0, 24, 24
    beq L_00015C08
    L_00015BB8:
    lfs f0, 0x1a0(r30)
    lis r3, lbl_11_rodata_CBC@ha
    addi r4, r3, lbl_11_rodata_CBC@l
    li r0, 0x1
    fneg f2, f0
    lis r3, lbl_11_rodata_CDC@ha
    lfs f1, 0x0(r4)
    li r4, 0x2
    lfs f0, lbl_11_rodata_CDC@l(r3)
    stfs f2, 0x1a0(r30)
    lfs f2, 0x1a8(r30)
    fneg f2, f2
    stfs f2, 0x1a8(r30)
    lhz r3, 0x12e(r30)
    ori r3, r3, 0x1
    sth r3, 0x12e(r30)
    stfs f1, 0x11c(r30)
    stw r4, 0x8(r29)
    stb r0, 0xc(r29)
    stfs f0, 0x120(r30)
    L_00015C08:
    lhz r0, 0x12e(r30)
    rlwinm. r0, r0, 0, 22, 22
    beq L_00015C24
    li r3, 0xa
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    L_00015C24:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_CBC@ha
    lfs f2, 0x11c(r30)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_11_rodata_CBC@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x11c(r30)
    lfs f1, 0x11c(r30)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00015E2C
    lhz r0, 0x12e(r30)
    li r3, 0x3
    ori r0, r0, 0x1
    sth r0, 0x12e(r30)
    stfs f0, 0x11c(r30)
    bl fn_80015AB8
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    lis r4, lbl_11_rodata_D38@ha
    stw r3, 0x2c4(r1)
    addi r5, r4, lbl_11_rodata_D38@l
    lis r3, lbl_11_rodata_CB4@ha
    stw r0, 0x2c0(r1)
    addi r4, r3, lbl_11_rodata_CB4@l
    lfd f2, 0x0(r5)
    lis r3, lbl_11_rodata_D30@ha
    lfd f0, 0x2c0(r1)
    lfs f1, 0x0(r4)
    fsubs f2, f0, f2
    lfs f0, lbl_11_rodata_D30@l(r3)
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    mfcr r0
    srwi. r0, r0, 31
    bne L_00015E2C
    lwz r3, 0x128(r30)
    li r4, 0x4
    bl fn_11_38D38
    lfs f2, 0x1bc(r30)
    fcmpo cr0, f2, f1
    cror eq, gt, eq
    beq L_00015CE0
    lis r3, lbl_11_rodata_CBC@ha
    lfs f0, lbl_11_rodata_CBC@l(r3)
    fcmpo cr0, f2, f0
    bge L_00015CF4
    L_00015CE0:
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_00015E2C
    L_00015CF4:
    li r3, 0x6
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_00015E2C
    L_00015D08:
    li r3, 0x3
    bl fn_80015AB8
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x2c4(r1)
    lis r4, lbl_11_rodata_D38@ha
    lfd f1, lbl_11_rodata_D38@l(r4)
    lis r3, lbl_11_rodata_CB4@ha
    stw r0, 0x2c0(r1)
    addi r5, r3, lbl_11_rodata_CB4@l
    lfs f2, 0x0(r5)
    lis r4, lbl_11_rodata_D34@ha
    lfd f0, 0x2c0(r1)
    lis r3, lbl_11_rodata_CC0@ha
    addi r5, r4, lbl_11_rodata_D34@l
    fsubs f3, f0, f1
    addi r4, r3, lbl_11_rodata_CC0@l
    lfs f1, 0x0(r5)
    li r3, 0x3
    lfs f0, 0x0(r4)
    fdivs f2, f3, f2
    fmadds f0, f1, f2, f0
    stfs f0, 0x11c(r30)
    lwz r4, 0x94(r30)
    addis r4, r4, 0x1
    subi r0, r4, 0x4000
    clrlwi r0, r0, 16
    stw r0, 0x124(r30)
    bl fn_80015AB8
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    lis r4, lbl_11_rodata_D38@ha
    stw r3, 0x2bc(r1)
    addi r5, r4, lbl_11_rodata_D38@l
    lis r3, lbl_11_rodata_CB4@ha
    stw r0, 0x2b8(r1)
    addi r4, r3, lbl_11_rodata_CB4@l
    lfd f2, 0x0(r5)
    lis r3, lbl_11_rodata_CB8@ha
    lfd f0, 0x2b8(r1)
    lfs f1, 0x0(r4)
    fsubs f2, f0, f2
    lfs f0, lbl_11_rodata_CB8@l(r3)
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    bge L_00015DDC
    lis r4, lbl_11_rodata_CCC@ha
    addi r3, r30, 0x1e4
    addi r5, r4, lbl_11_rodata_CCC@l
    li r4, 0x5
    lfs f1, 0x0(r5)
    bl fn_80094B80
    b L_00015E20
    L_00015DDC:
    lfs f0, 0x1a0(r30)
    lis r3, lbl_11_rodata_CCC@ha
    addi r4, r3, lbl_11_rodata_CCC@l
    addi r3, r30, 0x1e4
    fneg f0, f0
    lfs f1, 0x0(r4)
    li r4, 0x4
    stfs f0, 0x1a0(r30)
    lfs f0, 0x1a8(r30)
    fneg f0, f0
    stfs f0, 0x1a8(r30)
    lwz r5, 0x124(r30)
    addis r5, r5, 0x1
    addi r0, r5, -0x8000
    clrlwi r0, r0, 16
    stw r0, 0x124(r30)
    bl fn_80094B80
    L_00015E20:
    lhz r0, 0x12e(r30)
    rlwinm r0, r0, 0, 16, 30
    sth r0, 0x12e(r30)
    L_00015E2C:
    li r3, 0x1
    b L_00016154
    L_00015E34:
    cmplwi r4, 0x11
    bne L_00016148
    lwz r0, 0x0(r5)
    cmpwi r0, 0x1
    bne L_00015E68
    lhz r0, 0x12e(r30)
    li r3, 0x1
    ori r0, r0, 0x1
    sth r0, 0x12e(r30)
    lhz r0, 0x12e(r30)
    ori r0, r0, 0x8
    sth r0, 0x12e(r30)
    b L_00016154
    L_00015E68:
    cmpwi r0, 0x3
    bne L_00016150
    lhz r0, 0x12e(r30)
    clrlwi. r0, r0, 31
    bne L_00016110
    li r3, 0x0
    bl fn_8001DB04
    mr. r4, r3
    beq L_00015EEC
    addi r3, r1, 0xc0
    addi r4, r4, 0x80
    addi r5, r30, 0x80
    bl fn_8015E8A8
    lfs f1, 0xc0(r1)
    lfs f2, 0xc8(r1)
    bl fn_8015F1BC
    lwz r0, 0x94(r30)
    subf r0, r0, r3
    clrlwi r4, r0, 16
    cmpwi r4, 0x4000
    ble L_00015EEC
    lis r3, 0x1
    subi r0, r3, 0x4000
    cmpw r4, r0
    bge L_00015EEC
    addi r3, r30, 0x80
    bl fn_11_41F98
    cmpwi r3, 0x1
    bne L_00015EEC
    li r3, 0xa
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    L_00015EEC:
    lis r3, lbl_11_rodata_CBC@ha
    li r4, 0x5
    lfs f0, lbl_11_rodata_CBC@l(r3)
    stfs f0, 0xb4(r1)
    stfs f0, 0xb0(r1)
    lwz r3, 0x128(r30)
    bl fn_11_38D38
    lis r3, lbl_80385AF8@ha
    lfs f0, lbl_80385AF8@l(r3)
    fdivs f0, f1, f0
    stfs f0, 0xb8(r1)
    bl fn_8015D1C4
    lfs f1, 0x80(r30)
    lfs f2, 0x84(r30)
    lfs f3, 0x88(r30)
    bl fn_8015D840
    lwz r3, 0x94(r30)
    addis r3, r3, 0x1
    addi r3, r3, -0x8000
    bl fn_8015D484
    lwz r3, 0x90(r30)
    bl fn_8015D2A4
    lwz r3, 0x98(r30)
    bl fn_8015D660
    addi r3, r1, 0x230
    bl fn_8015D25C
    addi r3, r1, 0xb0
    mr r4, r3
    bl fn_8015EAE8
    lfs f0, 0xb0(r1)
    mr r3, r30
    stfs f0, 0x1a0(r30)
    lfs f0, 0xb8(r1)
    stfs f0, 0x1a8(r30)
    bl fn_11_1761C
    cmpwi r3, 0x0
    bne L_00015FD0
    lfs f0, 0x1a0(r30)
    lis r3, lbl_11_rodata_CBC@ha
    addi r4, r3, lbl_11_rodata_CBC@l
    li r0, 0x1
    fneg f2, f0
    lis r3, lbl_11_rodata_CDC@ha
    lfs f1, 0x0(r4)
    li r4, 0x2
    lfs f0, lbl_11_rodata_CDC@l(r3)
    stfs f2, 0x1a0(r30)
    lfs f2, 0x1a8(r30)
    fneg f2, f2
    stfs f2, 0x1a8(r30)
    lhz r3, 0x12e(r30)
    ori r3, r3, 0x1
    sth r3, 0x12e(r30)
    stfs f1, 0x11c(r30)
    stw r4, 0x8(r29)
    stb r0, 0xc(r29)
    stfs f0, 0x120(r30)
    L_00015FD0:
    lis r4, lbl_11_rodata_CA8@ha
    addi r3, r30, 0x80
    addi r8, r4, lbl_11_rodata_CA8@l
    addi r4, r1, 0x98
    lwz r7, 0x0(r8)
    addi r5, r1, 0x230
    lwz r6, 0x4(r8)
    lwz r0, 0x8(r8)
    stw r7, 0x98(r1)
    stw r6, 0x9c(r1)
    stw r0, 0xa0(r1)
    bl fn_11_41D64
    clrlwi. r0, r3, 24
    beq L_00016014
    lhz r0, 0x12e(r30)
    rlwinm. r0, r0, 0, 24, 24
    beq L_00016064
    L_00016014:
    lfs f0, 0x1a0(r30)
    lis r3, lbl_11_rodata_CBC@ha
    addi r4, r3, lbl_11_rodata_CBC@l
    li r0, 0x1
    fneg f2, f0
    lis r3, lbl_11_rodata_CDC@ha
    lfs f1, 0x0(r4)
    li r4, 0x2
    lfs f0, lbl_11_rodata_CDC@l(r3)
    stfs f2, 0x1a0(r30)
    lfs f2, 0x1a8(r30)
    fneg f2, f2
    stfs f2, 0x1a8(r30)
    lhz r3, 0x12e(r30)
    ori r3, r3, 0x1
    sth r3, 0x12e(r30)
    stfs f1, 0x11c(r30)
    stw r4, 0x8(r29)
    stb r0, 0xc(r29)
    stfs f0, 0x120(r30)
    L_00016064:
    lis r3, lbl_80385B08@ha
    lfs f1, 0x11c(r30)
    lfs f0, lbl_80385B08@l(r3)
    fsubs f0, f1, f0
    stfs f0, 0x11c(r30)
    lhz r0, 0x12e(r30)
    rlwinm. r0, r0, 0, 22, 22
    beq L_00016094
    li r3, 0xa
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    L_00016094:
    lis r3, lbl_11_rodata_CBC@ha
    lfs f1, 0x11c(r30)
    lfs f0, lbl_11_rodata_CBC@l(r3)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00016140
    lhz r0, 0x12e(r30)
    li r4, 0x4
    ori r0, r0, 0x1
    sth r0, 0x12e(r30)
    stfs f0, 0x11c(r30)
    lwz r3, 0x128(r30)
    bl fn_11_38D38
    lfs f2, 0x1bc(r30)
    fcmpo cr0, f2, f1
    cror eq, gt, eq
    beq L_000160E8
    lis r3, lbl_11_rodata_CBC@ha
    lfs f0, lbl_11_rodata_CBC@l(r3)
    fcmpo cr0, f2, f0
    bge L_000160FC
    L_000160E8:
    li r3, 0x2
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_00016140
    L_000160FC:
    li r3, 0x6
    li r0, 0x1
    stw r3, 0x8(r29)
    stb r0, 0xc(r29)
    b L_00016140
    L_00016110:
    lis r3, lbl_11_rodata_CDC@ha
    lis r4, lbl_11_rodata_CCC@ha
    addi r5, r3, lbl_11_rodata_CDC@l
    lfs f1, lbl_11_rodata_CCC@l(r4)
    lfs f0, 0x0(r5)
    addi r3, r30, 0x1e4
    li r4, 0x3
    stfs f0, 0x11c(r30)
    bl fn_80094B80
    lhz r0, 0x12e(r30)
    rlwinm r0, r0, 0, 16, 30
    sth r0, 0x12e(r30)
    L_00016140:
    li r3, 0x1
    b L_00016154
    L_00016148:
    li r3, 0x0
    b L_00016154
    L_00016150:
    li r3, 0x0
    L_00016154:
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lwz r0, 0x4(r10)
    lfd f31, -0x10(r10)
    lwz r31, -0x14(r10)
    lwz r30, -0x18(r10)
    lwz r29, -0x1c(r10)
    lwz r28, -0x20(r10)
    mtlr r0
    mr r1, r10
    blr
}
