#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 lbl_802A2B60[];
extern u8 lbl_802A2D0C[];
extern u8 lbl_80385B00[];
extern u8 lbl_9_bss_0[];
extern u8 lbl_9_data_10[];
extern u8 lbl_9_rodata_104[];
extern u8 lbl_9_rodata_108[];
extern u8 lbl_9_rodata_10C[];
extern u8 lbl_9_rodata_110[];
extern u8 lbl_9_rodata_114[];
extern u8 lbl_9_rodata_118[];
extern u8 lbl_9_rodata_11C[];
extern u8 lbl_9_rodata_120[];
extern u8 lbl_9_rodata_128[];
extern u8 lbl_9_rodata_130[];
extern u8 lbl_9_rodata_134[];
extern u8 lbl_9_rodata_138[];
extern u8 lbl_9_rodata_13C[];
extern u8 lbl_9_rodata_140[];
extern u8 lbl_9_rodata_144[];
extern u8 lbl_9_rodata_148[];
extern u8 lbl_9_rodata_14C[];
extern u8 lbl_9_rodata_150[];
extern u8 lbl_9_rodata_154[];
extern u8 lbl_9_rodata_158[];
extern u8 lbl_9_rodata_15C[];
extern u8 lbl_9_rodata_160[];
extern u8 lbl_9_rodata_164[];
extern u8 lbl_9_rodata_CC[];
extern u8 lbl_9_rodata_D0[];
extern u8 lbl_9_rodata_E0[];
extern u8 lbl_9_rodata_E4[];
extern u8 lbl_9_rodata_E8[];
extern u8 lbl_9_rodata_F0[];
extern u8 lbl_9_rodata_F4[];
extern u8 lbl_9_rodata_F8[];
extern void fn_800A6ECC(void);
extern void fn_800A8278(void);
extern void fn_800A8D5C(void);
extern void fn_800A8D94(void);
extern void fn_800A8DF0(void);
extern void fn_800A8E04(void);
extern void fn_800A8E6C(void);
extern void fn_800A8F88(void);
extern void fn_800A9010(void);
extern void fn_800A90E0(void);
extern void fn_800AC9D0(void);
extern void fn_800ACBC0(void);
extern void fn_800ACDE8(void);
extern void fn_800B0F90(void);
extern void fn_8015CD34(void);
extern void fn_8015CD98(void);
extern void fn_8015D1C4(void);
extern void fn_8015D2A4(void);
extern void fn_8015D484(void);
extern void fn_8015D840(void);
extern void fn_8015E974(void);
extern void fn_8015F068(void);
extern void fn_8016F89C(void);
extern void fn_80176218(void);
extern void fn_8017703C(void);
extern void fn_801775E4(void);
extern void fn_80177604(void);
extern void fn_80177900(void);
extern void fn_80177E7C(void);
extern void fn_801800C4(void);
extern void fn_80180218(void);
extern void fn_801966B8(void);
extern void fn_801966C4(void);
extern void fn_801966FC(void);
extern void fn_801EFB1C(void);
extern void fn_801F7320(void);
extern void fn_9_17EC(void);

asm void fn_9_F18(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x80
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stw r31, -0x4(r12)
    stw r30, -0x8(r12)
    mr r30, r3
    lis r3, lbl_9_bss_0@ha
    stw r29, -0xc(r12)
    addi r31, r3, lbl_9_bss_0@l
    lwz r0, 0x148(r30)
    cmpwi r0, 0x0
    bne L_000017CC
    lwz r0, 0x118(r30)
    cmpwi r0, 0x0
    bge L_00000F64
    b L_000017CC
    L_00000F64:
    li r3, 0x10
    li r4, 0x36
    bl fn_801966B8
    lis r3, 0x1002
    bl fn_801966C4
    bl fn_801966FC
    lis r6, lbl_9_rodata_108@ha
    lis r5, lbl_9_rodata_104@ha
    lis r4, lbl_9_rodata_F0@ha
    lfs f1, lbl_9_rodata_108@l(r6)
    lfs f2, lbl_9_rodata_104@l(r5)
    li r3, 0x18e3
    lfs f3, lbl_9_rodata_F0@l(r4)
    bl fn_80180218
    lis r8, lbl_9_rodata_10C@ha
    lis r7, lbl_9_rodata_110@ha
    lis r6, lbl_9_rodata_114@ha
    lis r5, lbl_9_rodata_118@ha
    lis r4, lbl_9_rodata_CC@ha
    lis r3, lbl_9_rodata_D0@ha
    lfs f1, lbl_9_rodata_10C@l(r8)
    lfs f2, lbl_9_rodata_110@l(r7)
    lfs f3, lbl_9_rodata_114@l(r6)
    lfs f4, lbl_9_rodata_118@l(r5)
    lfs f5, lbl_9_rodata_CC@l(r4)
    lfs f6, lbl_9_rodata_D0@l(r3)
    bl fn_8017703C
    bl fn_8015CD34
    bl fn_8015D1C4
    addi r3, r31, 0x280
    lfs f1, 0x280(r31)
    lfs f2, 0x4(r3)
    lfs f3, 0x8(r3)
    bl fn_8015D840
    addi r29, r31, 0x2b0
    lwz r3, 0x4(r29)
    bl fn_8015D484
    lwz r3, 0x2b0(r31)
    bl fn_8015D2A4
    addi r3, r31, 0x290
    addi r4, r30, 0x170
    bl fn_8015E974
    bl fn_8015D1C4
    lwz r3, 0x4(r29)
    bl fn_8015D484
    lwz r3, 0x2b0(r31)
    bl fn_8015D2A4
    addi r3, r31, 0x2a0
    addi r4, r30, 0x180
    bl fn_8015E974
    bl fn_8015CD98
    bl fn_8015D1C4
    addi r3, r31, 0x280
    addi r4, r31, 0x290
    addi r5, r31, 0x2a0
    bl fn_801800C4
    lwz r0, 0xfc(r30)
    cmpwi r0, 0x0
    beq L_00001170
    lwz r0, 0x274(r31)
    cmpwi r0, 0x2
    beq L_00001064
    cmpwi r0, 0x5
    bne L_00001170
    L_00001064:
    bl fn_801775E4
    lwz r0, 0x274(r31)
    cmpwi r0, 0x1
    bne L_0000109C
    lis r5, lbl_9_rodata_130@ha
    lis r4, lbl_9_rodata_134@ha
    lis r3, lbl_9_rodata_138@ha
    lfs f2, lbl_9_rodata_130@l(r5)
    lfs f1, lbl_9_rodata_134@l(r4)
    lfs f0, lbl_9_rodata_138@l(r3)
    stfs f2, 0x10(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    b L_000010C0
    L_0000109C:
    lis r5, lbl_9_rodata_13C@ha
    lis r4, lbl_9_rodata_140@ha
    lis r3, lbl_9_rodata_138@ha
    lfs f2, lbl_9_rodata_13C@l(r5)
    lfs f1, lbl_9_rodata_140@l(r4)
    lfs f0, lbl_9_rodata_138@l(r3)
    stfs f2, 0x10(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    L_000010C0:
    lis r5, lbl_9_rodata_CC@ha
    lis r4, lbl_9_rodata_144@ha
    lfs f2, lbl_9_rodata_CC@l(r5)
    lis r3, lbl_9_rodata_D0@ha
    lfs f0, lbl_9_rodata_D0@l(r3)
    li r0, 0x0
    lfs f1, lbl_9_rodata_144@l(r4)
    stfs f2, 0x24(r1)
    stfs f2, 0x20(r1)
    stfs f1, 0x28(r1)
    stfs f1, 0x2c(r1)
    stw r0, 0x38(r1)
    stw r0, 0x3c(r1)
    stfs f0, 0x34(r1)
    stfs f0, 0x30(r1)
    stfs f0, 0x40(r1)
    stfs f0, 0x44(r1)
    stfs f0, 0x48(r1)
    lfs f1, 0x110(r30)
    bl fn_801EFB1C
    lis r4, 0x8889
    subi r4, r4, 0x7777
    mulhwu r0, r4, r3
    srwi r0, r0, 4
    mulli r0, r0, 0x1e
    subf r0, r0, r3
    slwi r0, r0, 16
    mulhwu r0, r4, r0
    srwi r3, r0, 4
    bl fn_8015F068
    lis r3, lbl_9_rodata_E4@ha
    lis r4, 0x100
    addi r5, r3, lbl_9_rodata_E4@l
    lis r3, 0x1002
    lfs f0, 0x0(r5)
    addi r4, r4, 0x404
    addi r0, r3, 0x1
    stw r4, 0x50(r1)
    fmadds f0, f0, f1, f0
    addi r3, r1, 0x10
    stw r0, 0x54(r1)
    stfs f0, 0x4c(r1)
    bl fn_8016F89C
    bl fn_80177604
    L_00001170:
    bl fn_801775E4
    li r3, 0x1
    li r4, 0x0
    bl fn_80177900
    bl fn_8015D1C4
    lis r3, lbl_9_rodata_CC@ha
    lis r4, lbl_9_rodata_11C@ha
    lfs f2, lbl_9_rodata_CC@l(r3)
    lfs f1, lbl_9_rodata_11C@l(r4)
    fmr f3, f2
    bl fn_8015D840
    lwz r0, 0x118(r30)
    lwz r3, 0x1c0(r30)
    mulli r0, r0, 0x4c
    add r3, r3, r0
    lwz r3, 0x28(r3)
    cmplwi r3, 0x0
    beq L_000011BC
    bl fn_800B0F90
    L_000011BC:
    lwz r0, 0x120(r30)
    cmpwi r0, 0x0
    beq L_000012D8
    lwz r0, 0x118(r30)
    li r3, 0x1
    lwz r4, 0x1c0(r30)
    mulli r0, r0, 0x4c
    add r4, r4, r0
    lwz r0, 0x20(r4)
    rlwinm. r0, r0, 0, 15, 15
    beq L_000011EC
    li r3, 0x4
    L_000011EC:
    bl fn_800AC9D0
    lwz r0, 0x118(r30)
    lwz r3, 0x1c0(r30)
    mulli r0, r0, 0x4c
    add r3, r3, r0
    lfs f1, 0x4c(r3)
    lfs f2, 0x50(r3)
    lfs f3, 0x54(r3)
    bl fn_8015D840
    lwz r0, 0x118(r30)
    lwz r3, 0x1c0(r30)
    mulli r0, r0, 0x4c
    add r3, r3, r0
    lhz r3, 0x5a(r3)
    bl fn_8015D484
    lwz r0, 0x118(r30)
    lwz r3, 0x1c0(r30)
    mulli r0, r0, 0x4c
    add r3, r3, r0
    lhz r3, 0x58(r3)
    bl fn_8015D2A4
    lis r6, lbl_9_rodata_CC@ha
    lis r4, lbl_9_rodata_148@ha
    lfs f1, lbl_9_rodata_CC@l(r6)
    lis r3, lbl_9_rodata_E0@ha
    lis r5, lbl_9_data_10@ha
    lfs f3, lbl_9_rodata_E0@l(r3)
    stfsu f1, lbl_9_data_10@l(r5)
    li r3, 0x0
    lfs f2, lbl_9_rodata_148@l(r4)
    stfs f3, 0x8(r5)
    stfs f2, 0x4(r5)
    stfs f1, 0xc(r5)
    bl fn_80177E7C
    lwz r4, 0x14c(r30)
    lis r0, 0x4330
    lis r3, lbl_9_rodata_128@ha
    stw r0, 0x60(r1)
    lfd f2, lbl_9_rodata_128@l(r3)
    stw r4, 0x64(r1)
    lfs f1, 0x114(r30)
    lfd f0, 0x60(r1)
    fsubs f0, f0, f2
    fcmpo cr0, f1, f0
    bge L_000012A8
    fmr f2, f1
    b L_000012B8
    L_000012A8:
    stw r4, 0x6c(r1)
    stw r0, 0x68(r1)
    lfd f0, 0x68(r1)
    fsubs f2, f0, f2
    L_000012B8:
    lwz r0, 0x120(r30)
    slwi r0, r0, 2
    add r3, r30, r0
    lwz r3, 0x190(r3)
    bl fn_800ACDE8
    cmpwi r3, 0x0
    bne L_000012D8
    bl fn_800ACBC0
    L_000012D8:
    bl fn_8015D1C4
    lis r3, lbl_9_rodata_CC@ha
    lis r4, lbl_9_rodata_120@ha
    lfs f2, lbl_9_rodata_CC@l(r3)
    lfs f1, lbl_9_rodata_120@l(r4)
    fmr f3, f2
    bl fn_8015D840
    lwz r0, 0x118(r30)
    lwz r3, 0x1c0(r30)
    mulli r0, r0, 0x4c
    add r3, r3, r0
    lwz r3, 0x2c(r3)
    cmplwi r3, 0x0
    beq L_00001314
    bl fn_800B0F90
    L_00001314:
    lwz r0, 0x124(r30)
    cmpwi r0, 0x0
    beq L_0000143C
    lwz r0, 0x118(r30)
    li r3, 0x4
    lwz r4, 0x1c0(r30)
    mulli r0, r0, 0x4c
    add r4, r4, r0
    lwz r0, 0x20(r4)
    rlwinm. r0, r0, 0, 15, 15
    beq L_00001344
    li r3, 0x1
    L_00001344:
    bl fn_800AC9D0
    lwz r0, 0x118(r30)
    lwz r3, 0x1c0(r30)
    mulli r0, r0, 0x4c
    add r3, r3, r0
    lfs f1, 0x5c(r3)
    lfs f2, 0x60(r3)
    lfs f3, 0x64(r3)
    bl fn_8015D840
    lwz r0, 0x118(r30)
    lwz r3, 0x1c0(r30)
    mulli r0, r0, 0x4c
    add r3, r3, r0
    lhz r3, 0x6a(r3)
    bl fn_8015D484
    lwz r0, 0x118(r30)
    lwz r3, 0x1c0(r30)
    mulli r0, r0, 0x4c
    add r3, r3, r0
    lhz r3, 0x68(r3)
    bl fn_8015D2A4
    lis r6, lbl_9_rodata_E4@ha
    lis r5, lbl_9_rodata_148@ha
    lis r4, lbl_9_rodata_E0@ha
    lis r3, lbl_9_rodata_CC@ha
    lfs f1, lbl_9_rodata_E4@l(r6)
    lis r6, lbl_9_data_10@ha
    lfs f2, lbl_9_rodata_148@l(r5)
    addi r5, r6, lbl_9_data_10@l
    lfs f0, lbl_9_rodata_CC@l(r3)
    li r3, 0x0
    lfs f3, lbl_9_rodata_E0@l(r4)
    stfs f1, 0x0(r5)
    stfs f2, 0x4(r5)
    stfs f3, 0x8(r5)
    stfs f0, 0xc(r5)
    bl fn_80177E7C
    lwz r4, 0x14c(r30)
    lis r0, 0x4330
    lis r3, lbl_9_rodata_128@ha
    stw r0, 0x68(r1)
    lfd f2, lbl_9_rodata_128@l(r3)
    stw r4, 0x6c(r1)
    lfs f1, 0x114(r30)
    lfd f0, 0x68(r1)
    fsubs f0, f0, f2
    fcmpo cr0, f1, f0
    bge L_0000140C
    fmr f2, f1
    b L_0000141C
    L_0000140C:
    stw r4, 0x64(r1)
    stw r0, 0x60(r1)
    lfd f0, 0x60(r1)
    fsubs f2, f0, f2
    L_0000141C:
    lwz r0, 0x124(r30)
    slwi r0, r0, 2
    add r3, r30, r0
    lwz r3, 0x190(r3)
    bl fn_800ACDE8
    cmpwi r3, 0x0
    bne L_0000143C
    bl fn_800ACBC0
    L_0000143C:
    li r3, 0x1
    li r4, 0x0
    bl fn_80177900
    bl fn_80177604
    bl fn_801775E4
    lis r6, lbl_9_rodata_108@ha
    lis r5, lbl_9_rodata_104@ha
    lis r4, lbl_9_rodata_F0@ha
    lfs f1, lbl_9_rodata_108@l(r6)
    lfs f2, lbl_9_rodata_104@l(r5)
    li r3, 0x18e3
    lfs f3, lbl_9_rodata_F0@l(r4)
    bl fn_80180218
    lis r8, lbl_9_rodata_10C@ha
    lis r7, lbl_9_rodata_110@ha
    lis r6, lbl_9_rodata_114@ha
    lis r5, lbl_9_rodata_118@ha
    lis r4, lbl_9_rodata_CC@ha
    lis r3, lbl_9_rodata_D0@ha
    lfs f1, lbl_9_rodata_10C@l(r8)
    lfs f2, lbl_9_rodata_110@l(r7)
    lfs f3, lbl_9_rodata_114@l(r6)
    lfs f4, lbl_9_rodata_118@l(r5)
    lfs f5, lbl_9_rodata_CC@l(r4)
    lfs f6, lbl_9_rodata_D0@l(r3)
    bl fn_8017703C
    li r3, 0x2
    bl fn_80176218
    lwz r0, 0x140(r30)
    cmpwi r0, 0x0
    beq L_00001650
    lwz r3, 0x128(r30)
    lwz r0, 0x120(r30)
    cmpw r3, r0
    bne L_000014E4
    lwz r0, 0x118(r30)
    lwz r3, 0x1c0(r30)
    mulli r0, r0, 0x4c
    add r3, r3, r0
    lwz r0, 0x20(r3)
    rlwinm. r0, r0, 0, 14, 14
    beq L_00001584
    L_000014E4:
    lis r7, lbl_9_rodata_CC@ha
    lis r6, lbl_9_rodata_154@ha
    lfs f3, lbl_9_rodata_CC@l(r7)
    lis r10, lbl_9_rodata_10C@ha
    lis r9, lbl_9_rodata_14C@ha
    lis r8, lbl_9_rodata_150@ha
    li r5, 0x0
    lis r3, lbl_9_rodata_D0@ha
    lfs f0, lbl_9_rodata_D0@l(r3)
    addi r7, r6, lbl_9_rodata_154@l
    lis r4, lbl_9_rodata_158@ha
    lfs f6, lbl_9_rodata_10C@l(r10)
    addi r6, r4, lbl_9_rodata_158@l
    lfs f5, lbl_9_rodata_14C@l(r9)
    lfs f4, lbl_9_rodata_150@l(r8)
    lis r3, 0x100
    lfs f2, 0x0(r7)
    addi r4, r3, 0x404
    lfs f1, 0x0(r6)
    lis r0, 0x1002
    stfs f6, 0x10(r1)
    addi r3, r1, 0x10
    stfs f5, 0x14(r1)
    stfs f4, 0x18(r1)
    stfs f3, 0x24(r1)
    stfs f3, 0x20(r1)
    stfs f2, 0x28(r1)
    stfs f1, 0x2c(r1)
    stw r5, 0x38(r1)
    stw r5, 0x3c(r1)
    stfs f0, 0x30(r1)
    stfs f0, 0x34(r1)
    stfs f0, 0x40(r1)
    stfs f0, 0x44(r1)
    stfs f0, 0x48(r1)
    lfs f0, 0x18c(r30)
    stfs f0, 0x4c(r1)
    stw r4, 0x50(r1)
    stw r0, 0x54(r1)
    bl fn_8016F89C
    L_00001584:
    lwz r3, 0x12c(r30)
    lwz r0, 0x124(r30)
    cmpw r3, r0
    bne L_000015B0
    lwz r0, 0x118(r30)
    lwz r3, 0x1c0(r30)
    mulli r0, r0, 0x4c
    add r3, r3, r0
    lwz r0, 0x20(r3)
    rlwinm. r0, r0, 0, 14, 14
    beq L_00001650
    L_000015B0:
    lis r7, lbl_9_rodata_154@ha
    lis r6, lbl_9_rodata_CC@ha
    lfs f3, lbl_9_rodata_154@l(r7)
    lis r10, lbl_9_rodata_15C@ha
    lis r9, lbl_9_rodata_14C@ha
    lis r8, lbl_9_rodata_150@ha
    li r5, 0x0
    lis r3, lbl_9_rodata_D0@ha
    lfs f0, lbl_9_rodata_D0@l(r3)
    addi r7, r6, lbl_9_rodata_CC@l
    lis r4, lbl_9_rodata_158@ha
    lfs f6, lbl_9_rodata_15C@l(r10)
    addi r6, r4, lbl_9_rodata_158@l
    lfs f5, lbl_9_rodata_14C@l(r9)
    lfs f4, lbl_9_rodata_150@l(r8)
    lis r3, 0x100
    lfs f2, 0x0(r7)
    addi r4, r3, 0x404
    lfs f1, 0x0(r6)
    lis r0, 0x1002
    stfs f6, 0x10(r1)
    addi r3, r1, 0x10
    stfs f5, 0x14(r1)
    stfs f4, 0x18(r1)
    stfs f3, 0x20(r1)
    stfs f2, 0x24(r1)
    stfs f3, 0x28(r1)
    stfs f1, 0x2c(r1)
    stw r5, 0x38(r1)
    stw r5, 0x3c(r1)
    stfs f0, 0x30(r1)
    stfs f0, 0x34(r1)
    stfs f0, 0x40(r1)
    stfs f0, 0x44(r1)
    stfs f0, 0x48(r1)
    lfs f0, 0x18c(r30)
    stfs f0, 0x4c(r1)
    stw r4, 0x50(r1)
    stw r0, 0x54(r1)
    bl fn_8016F89C
    L_00001650:
    bl fn_80177604
    bl fn_801775E4
    li r3, 0x1
    bl fn_800A8D5C
    li r3, 0x1
    bl fn_800A6ECC
    lis r6, lbl_9_rodata_E8@ha
    lis r5, lbl_9_rodata_104@ha
    lis r4, lbl_9_rodata_F0@ha
    lfs f1, lbl_9_rodata_E8@l(r6)
    lfs f2, lbl_9_rodata_104@l(r5)
    li r3, 0x18e3
    lfs f3, lbl_9_rodata_F0@l(r4)
    bl fn_80180218
    lis r3, lbl_9_rodata_CC@ha
    lis r5, lbl_9_rodata_F4@ha
    lfs f1, lbl_9_rodata_CC@l(r3)
    lis r4, lbl_9_rodata_F8@ha
    lis r3, lbl_9_rodata_D0@ha
    lfs f3, lbl_9_rodata_F4@l(r5)
    fmr f2, f1
    lfs f4, lbl_9_rodata_F8@l(r4)
    fmr f5, f1
    lfs f6, lbl_9_rodata_D0@l(r3)
    bl fn_8017703C
    mr r3, r30
    bl fn_9_17EC
    lis r3, lbl_80385B00@ha
    lis r4, lbl_9_rodata_160@ha
    addi r5, r3, lbl_80385B00@l
    lfs f0, lbl_9_rodata_160@l(r4)
    lfs f1, 0x0(r5)
    lis r3, lbl_9_rodata_D0@ha
    lfs f2, 0xf8(r30)
    fdivs f1, f1, f0
    lfs f0, lbl_9_rodata_D0@l(r3)
    fadds f1, f2, f1
    fcmpo cr0, f1, f0
    stfs f1, 0xf8(r30)
    ble L_000016F4
    stfs f0, 0xf8(r30)
    L_000016F4:
    lis r3, lbl_9_rodata_D0@ha
    lfs f4, 0xf8(r30)
    lfs f1, lbl_9_rodata_D0@l(r3)
    fmr f2, f1
    fmr f3, f1
    bl fn_800A8E04
    lis r3, lbl_9_rodata_D0@ha
    lfs f1, lbl_9_rodata_D0@l(r3)
    fmr f2, f1
    bl fn_800A8DF0
    li r3, 0x0
    li r4, 0xa
    bl fn_800A8E6C
    lis r3, lbl_802A2D0C@ha
    addi r29, r3, lbl_802A2D0C@l
    lbz r0, 0x6(r29)
    cmplwi r0, 0x1
    bne L_0000174C
    li r3, 0x0
    li r4, 0x0
    bl fn_800A8D94
    b L_00001758
    L_0000174C:
    li r3, -0x1
    li r4, 0x0
    bl fn_800A8D94
    L_00001758:
    lis r3, lbl_802A2B60@ha
    lis r6, lbl_9_rodata_164@ha
    addi r4, r3, lbl_802A2B60@l
    lbz r5, 0x140(r4)
    addi r3, r31, 0x2ec
    addi r4, r6, lbl_9_rodata_164@l
    addi r5, r5, 0x1
    crxor 6, 6, 6
    bl fn_801F7320
    lwz r3, 0x260(r31)
    lwz r3, 0xc8(r3)
    bl fn_800A90E0
    lbz r6, 0x6(r29)
    addi r4, r31, 0x2ec
    lwz r3, 0xcc(r30)
    subfic r5, r6, 0x1
    subi r0, r6, 0x1
    or r0, r5, r0
    srwi r29, r0, 31
    bl fn_800A8F88
    mr r4, r3
    lwz r3, 0xcc(r30)
    mr r5, r29
    bl fn_800A9010
    mr r4, r3
    li r3, 0x280
    li r5, 0x3
    bl fn_800A8278
    bl fn_80177604
    L_000017CC:
    lwz r10, 0x0(r1)
    lwz r0, 0x4(r10)
    lwz r31, -0x4(r10)
    lwz r30, -0x8(r10)
    lwz r29, -0xc(r10)
    mtlr r0
    mr r1, r10
    blr
}
