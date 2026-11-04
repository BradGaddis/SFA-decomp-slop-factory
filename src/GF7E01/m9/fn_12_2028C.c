#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 lbl_12_bss_2D4[];
extern u8 lbl_12_data_D68[];
extern u8 lbl_12_rodata_D60[];
extern u8 lbl_12_rodata_D7C[];
extern u8 lbl_12_rodata_D9C[];
extern u8 lbl_12_rodata_DA0[];
extern u8 lbl_12_rodata_DA4[];
extern u8 lbl_12_rodata_DA8[];
extern u8 lbl_12_rodata_DAC[];
extern u8 lbl_12_rodata_DB0[];
extern u8 lbl_12_rodata_DB4[];
extern u8 lbl_12_rodata_DB8[];
extern u8 lbl_12_rodata_DBC[];
extern u8 lbl_12_rodata_DC0[];
extern u8 lbl_12_rodata_DC4[];
extern u8 lbl_12_rodata_DC8[];
extern u8 lbl_12_rodata_DCC[];
extern u8 lbl_12_rodata_DD0[];
extern u8 lbl_12_rodata_DD4[];
extern u8 lbl_802A2D20[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385AF8[];
extern u8 lbl_80385AFC[];
extern u8 lbl_80385B00[];
extern void fn_800139B8(void);
extern void fn_80014E84(void);
extern void fn_80015AFC(void);
extern void fn_80028700(void);
extern void fn_8003CE84(void);
extern void fn_8003CFD0(void);
extern void fn_8005E564(void);
extern void fn_800C25B8(void);
extern void fn_8010B150(void);
extern void fn_8015EFD0(void);
extern void fn_8015F068(void);

asm void fn_12_2028C(void) {
    nofralloc
    stwu r1, -0x100(r1)
    mflr r0
    stw r0, 0x104(r1)
    stfd f31, 0xf0(r1)
    psq_st f31, 0xf8(r1), 0, 0
    stfd f30, 0xe0(r1)
    psq_st f30, 0xe8(r1), 0, 0
    stmw r27, 0xcc(r1)
    mr r28, r3
    lis r3, lbl_12_data_D68@ha
    lwz r0, 0xbc(r28)
    addi r31, r3, lbl_12_data_D68@l
    cmplwi r0, 0x0
    beq L_00020BA8
    lis r3, lbl_80385B00@ha
    lha r0, 0xb2(r28)
    lfs f1, lbl_80385B00@l(r3)
    cmpwi r0, 0x2
    fmuls f31, f1, f1
    beq L_00020384
    bge L_000202EC
    cmpwi r0, 0x0
    bge L_000202F8
    b L_00020408
    L_000202EC:
    cmpwi r0, 0x4
    bge L_00020408
    b L_000203D8
    L_000202F8:
    lwz r3, 0xac(r28)
    bl fn_8015EFD0
    lis r3, lbl_12_rodata_D9C@ha
    lfs f0, lbl_12_rodata_D9C@l(r3)
    fmuls f0, f0, f1
    stfs f0, 0x44(r28)
    lwz r0, 0xac(r28)
    srawi r3, r0, 2
    bl fn_8015F068
    lis r3, lbl_12_rodata_DA0@ha
    lfs f0, lbl_12_rodata_DA0@l(r3)
    fmuls f0, f0, f1
    stfs f0, 0x48(r28)
    lwz r0, 0xac(r28)
    srawi r3, r0, 1
    bl fn_8015EFD0
    lis r4, lbl_12_rodata_DA0@ha
    lis r3, lbl_12_rodata_DA4@ha
    lfs f2, lbl_12_rodata_DA0@l(r4)
    lfs f0, lbl_12_rodata_DA4@l(r3)
    fmadds f0, f2, f1, f0
    stfs f0, 0x4c(r28)
    lfs f1, 0x48(r28)
    lfs f0, 0x54(r28)
    lfs f4, 0x44(r28)
    fsubs f0, f1, f0
    lfs f1, 0x50(r28)
    lfs f3, 0x4c(r28)
    fsubs f4, f4, f1
    lfs f2, 0x58(r28)
    fmuls f1, f0, f0
    fsubs f5, f3, f2
    fmadds f1, f4, f4, f1
    fmadds f30, f5, f5, f1
    b L_00020408
    L_00020384:
    lis r4, lbl_12_bss_2D4@ha
    lfsu f1, lbl_12_bss_2D4@l(r4)
    lis r3, lbl_12_rodata_DA8@ha
    stfs f1, 0x44(r28)
    lfs f0, lbl_12_rodata_DA8@l(r3)
    lfs f1, 0x4(r4)
    stfs f1, 0x48(r28)
    stfs f0, 0x4c(r28)
    lfs f1, 0x48(r28)
    lfs f0, 0x54(r28)
    lfs f2, 0x44(r28)
    fsubs f0, f1, f0
    lfs f1, 0x50(r28)
    lfs f3, 0x4c(r28)
    fsubs f4, f2, f1
    lfs f2, 0x58(r28)
    fmuls f1, f0, f0
    fsubs f5, f3, f2
    fmadds f1, f4, f4, f1
    fmadds f30, f5, f5, f1
    b L_00020408
    L_000203D8:
    lfs f1, 0x3c(r28)
    lfs f0, 0x54(r28)
    lfs f2, 0x38(r28)
    fsubs f0, f1, f0
    lfs f1, 0x50(r28)
    lfs f3, 0x40(r28)
    fsubs f4, f2, f1
    lfs f2, 0x58(r28)
    fmuls f1, f0, f0
    fsubs f5, f3, f2
    fmadds f1, f4, f4, f1
    fmadds f30, f5, f5, f1
    L_00020408:
    lis r3, lbl_12_rodata_DAC@ha
    lis r4, lbl_12_rodata_DB0@ha
    addi r5, r3, lbl_12_rodata_DAC@l
    lfs f2, lbl_12_rodata_DB0@l(r4)
    lfs f3, 0x0(r5)
    lis r3, lbl_12_rodata_DB4@ha
    lfs f1, lbl_12_rodata_DB4@l(r3)
    fmuls f5, f5, f2
    fmuls f4, f4, f3
    fmuls f0, f0, f3
    fcmpo cr0, f4, f1
    bge L_0002043C
    fmr f4, f1
    L_0002043C:
    lis r3, lbl_12_rodata_DB8@ha
    lfs f1, lbl_12_rodata_DB8@l(r3)
    fcmpo cr0, f4, f1
    ble L_00020450
    fmr f4, f1
    L_00020450:
    lis r3, lbl_12_rodata_DB4@ha
    lfs f1, lbl_12_rodata_DB4@l(r3)
    fcmpo cr0, f0, f1
    bge L_00020464
    fmr f0, f1
    L_00020464:
    lis r3, lbl_12_rodata_DB8@ha
    lfs f1, lbl_12_rodata_DB8@l(r3)
    fcmpo cr0, f0, f1
    ble L_00020478
    fmr f0, f1
    L_00020478:
    lis r3, lbl_12_rodata_DBC@ha
    lfs f1, lbl_12_rodata_DBC@l(r3)
    fcmpo cr0, f5, f1
    bge L_0002048C
    fmr f5, f1
    L_0002048C:
    lis r3, lbl_12_rodata_DC0@ha
    lfs f1, lbl_12_rodata_DC0@l(r3)
    fcmpo cr0, f5, f1
    ble L_000204A0
    fmr f5, f1
    L_000204A0:
    fmuls f4, f4, f31
    lfs f1, 0x5c(r28)
    fmuls f0, f0, f31
    fmuls f5, f5, f31
    fadds f1, f1, f4
    stfs f1, 0x5c(r28)
    lfs f1, 0x60(r28)
    fadds f0, f1, f0
    stfs f0, 0x60(r28)
    lfs f0, 0x64(r28)
    fadds f0, f0, f5
    stfs f0, 0x64(r28)
    lbz r0, 0xba(r28)
    extsb. r0, r0
    beq L_00020518
    li r3, 0x0
    bl fn_80015AFC
    lis r4, lbl_80385B00@ha
    slwi r27, r3, 8
    lfs f31, lbl_80385B00@l(r4)
    mr r3, r27
    bl fn_8015EFD0
    lfs f0, 0x5c(r28)
    mr r3, r27
    fmadds f0, f31, f1, f0
    stfs f0, 0x5c(r28)
    bl fn_8015F068
    lfs f0, 0x60(r28)
    fmadds f0, f31, f1, f0
    stfs f0, 0x60(r28)
    L_00020518:
    lis r7, lbl_12_rodata_DC4@ha
    lis r6, lbl_80385AF8@ha
    lis r5, lbl_12_rodata_DC8@ha
    lfs f3, lbl_12_rodata_DC4@l(r7)
    lfs f1, lbl_80385AF8@l(r6)
    lis r4, lbl_12_rodata_DCC@ha
    lfs f2, lbl_12_rodata_DC8@l(r5)
    lis r3, lbl_12_rodata_DD0@ha
    fmuls f4, f3, f1
    lfs f0, 0x60(r28)
    lfs f1, lbl_12_rodata_DCC@l(r4)
    fmuls f2, f2, f0
    lfs f3, 0x5c(r28)
    lfs f0, lbl_12_rodata_DD0@l(r3)
    fmuls f1, f1, f3
    lha r0, 0xb0(r28)
    fmuls f0, f0, f3
    fmuls f2, f2, f4
    cmpwi r0, 0xc8
    fmuls f1, f1, f4
    fmuls f0, f0, f4
    fctiwz f2, f2
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f2, 0x8(r1)
    stfd f1, 0x10(r1)
    lwz r27, 0xc(r1)
    stfd f0, 0x18(r1)
    lwz r30, 0x14(r1)
    lwz r29, 0x1c(r1)
    bge L_000205E0
    lwz r0, 0xa8(r28)
    slwi r3, r0, 2
    bl fn_8015F068
    extsh r3, r29
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    lis r4, lbl_12_rodata_D60@ha
    stw r3, 0x24(r1)
    addi r3, r4, lbl_12_rodata_D60@l
    lis r4, lbl_12_rodata_DD4@ha
    lfd f2, 0x0(r3)
    stw r0, 0x20(r1)
    lfs f3, lbl_12_rodata_DD4@l(r4)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f2
    fmadds f0, f3, f1, f0
    fctiwz f0, f0
    stfd f0, 0x28(r1)
    lwz r29, 0x2c(r1)
    L_000205E0:
    lha r3, 0x68(r28)
    lis r7, 0x4330
    lha r0, 0x6e(r28)
    lis r5, lbl_80385B00@ha
    subf r3, r3, r27
    lis r6, lbl_12_rodata_D7C@ha
    extsh r3, r3
    xoris r0, r0, 0x8000
    xoris r3, r3, 0x8000
    addi r8, r5, lbl_80385B00@l
    stw r3, 0x34(r1)
    lis r4, lbl_12_rodata_D60@ha
    lfs f2, lbl_12_rodata_D7C@l(r6)
    lis r3, lbl_12_rodata_DBC@ha
    lfs f1, 0x0(r8)
    stw r0, 0x3c(r1)
    lfd f0, lbl_12_rodata_D60@l(r4)
    fmuls f6, f2, f1
    stw r7, 0x30(r1)
    lha r0, 0x6a(r28)
    stw r7, 0x38(r1)
    lfd f2, 0x30(r1)
    subf r0, r0, r30
    lfd f1, 0x38(r1)
    extsh r0, r0
    fsubs f2, f2, f0
    lha r4, 0x6c(r28)
    fsubs f1, f1, f0
    xoris r0, r0, 0x8000
    subf r4, r4, r29
    stw r0, 0x4c(r1)
    fmadds f1, f2, f6, f1
    extsh r0, r4
    lfs f2, lbl_12_rodata_DBC@l(r3)
    xoris r0, r0, 0x8000
    stw r0, 0x64(r1)
    fctiwz f3, f1
    stw r7, 0x48(r1)
    stfd f3, 0x40(r1)
    lfd f1, 0x48(r1)
    lwz r3, 0x44(r1)
    stw r7, 0x50(r1)
    fsubs f5, f1, f0
    sth r3, 0x6e(r28)
    lha r0, 0x70(r28)
    stw r7, 0x60(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x54(r1)
    lfd f1, 0x60(r1)
    lfd f4, 0x50(r1)
    fsubs f3, f1, f0
    stw r7, 0x68(r1)
    fsubs f1, f4, f0
    fmadds f1, f5, f6, f1
    fctiwz f1, f1
    stfd f1, 0x58(r1)
    lwz r0, 0x5c(r1)
    sth r0, 0x70(r28)
    lha r0, 0x72(r28)
    xoris r0, r0, 0x8000
    stw r0, 0x6c(r1)
    lfd f1, 0x68(r1)
    fsubs f1, f1, f0
    fmadds f1, f3, f6, f1
    fctiwz f1, f1
    stfd f1, 0x70(r1)
    lwz r0, 0x74(r1)
    sth r0, 0x72(r28)
    lfs f1, 0x0(r8)
    lfs f3, 0x5c(r28)
    fmuls f4, f2, f1
    fmadds f1, f3, f4, f3
    stfs f1, 0x5c(r28)
    lfs f1, 0x60(r28)
    addi r3, r28, 0x74
    stw r7, 0x78(r1)
    addi r4, r28, 0x68
    fmadds f1, f1, f4, f1
    addi r6, r28, 0x50
    stw r7, 0x80(r1)
    li r5, 0x4
    stfs f1, 0x60(r28)
    lfs f1, 0x64(r28)
    stw r7, 0x90(r1)
    fmadds f1, f1, f4, f1
    stw r7, 0x98(r1)
    stfs f1, 0x64(r28)
    lha r0, 0x6e(r28)
    lfs f1, 0x0(r8)
    xoris r0, r0, 0x8000
    stw r7, 0xa8(r1)
    fmuls f3, f2, f1
    stw r0, 0x7c(r1)
    stw r0, 0x84(r1)
    lfd f2, 0x78(r1)
    lfd f1, 0x80(r1)
    fsubs f2, f2, f0
    stw r7, 0xb0(r1)
    fsubs f1, f1, f0
    fmadds f1, f2, f3, f1
    fctiwz f1, f1
    stfd f1, 0x88(r1)
    lwz r0, 0x8c(r1)
    sth r0, 0x6e(r28)
    lha r0, 0x70(r28)
    xoris r0, r0, 0x8000
    stw r0, 0x94(r1)
    stw r0, 0x9c(r1)
    lfd f2, 0x90(r1)
    lfd f1, 0x98(r1)
    fsubs f2, f2, f0
    fsubs f1, f1, f0
    fmadds f1, f2, f3, f1
    fctiwz f1, f1
    stfd f1, 0xa0(r1)
    lwz r0, 0xa4(r1)
    sth r0, 0x70(r28)
    lha r0, 0x72(r28)
    xoris r0, r0, 0x8000
    stw r0, 0xac(r1)
    stw r0, 0xb4(r1)
    lfd f2, 0xa8(r1)
    lfd f1, 0xb0(r1)
    fsubs f2, f2, f0
    fsubs f0, f1, f0
    fmadds f0, f2, f3, f0
    fctiwz f0, f0
    stfd f0, 0xb8(r1)
    lwz r0, 0xbc(r1)
    sth r0, 0x72(r28)
    lfs f1, 0x50(r28)
    lfs f0, 0x5c(r28)
    fadds f0, f1, f0
    stfs f0, 0x50(r28)
    lfs f1, 0x54(r28)
    lfs f0, 0x60(r28)
    fadds f0, f1, f0
    stfs f0, 0x54(r28)
    lfs f1, 0x58(r28)
    lfs f0, 0x64(r28)
    fadds f0, f1, f0
    stfs f0, 0x58(r28)
    lha r7, 0x68(r28)
    lha r0, 0x6e(r28)
    add r0, r7, r0
    sth r0, 0x68(r28)
    lha r7, 0x6a(r28)
    lha r0, 0x70(r28)
    add r0, r7, r0
    sth r0, 0x6a(r28)
    lha r7, 0x6c(r28)
    lha r0, 0x72(r28)
    add r0, r7, r0
    sth r0, 0x6c(r28)
    bl fn_800139B8
    lha r0, 0xb2(r28)
    cmpwi r0, 0x2
    beq L_000209FC
    bge L_0002086C
    cmpwi r0, 0x0
    beq L_00020878
    bge L_000208D4
    b L_00020A68
    L_0002086C:
    cmpwi r0, 0x4
    bge L_00020A68
    b L_00020A34
    L_00020878:
    lis r3, lbl_12_rodata_DA8@ha
    lfs f0, lbl_12_rodata_DA8@l(r3)
    fcmpo cr0, f30, f0
    bge L_00020A68
    li r0, 0x1
    lis r3, 0x5
    sth r0, 0xb2(r28)
    subi r3, r3, 0x5000
    li r0, 0x0
    stw r3, 0xa4(r28)
    stb r0, 0xb9(r28)
    lha r3, 0xb4(r28)
    subic. r3, r3, 0x1
    bge L_000208B4
    mr r3, r0
    L_000208B4:
    cmpwi r3, 0x2
    ble L_000208C0
    li r3, 0x2
    L_000208C0:
    slwi r0, r3, 1
    addi r3, r31, 0xdc
    lhax r3, r3, r0
    bl fn_800C25B8
    b L_00020A68
    L_000208D4:
    lha r0, 0xb0(r28)
    cmpwi r0, 0x1
    bgt L_0002091C
    lha r3, 0xb4(r28)
    subic. r0, r3, 0x1
    bge L_000208F0
    li r0, 0x0
    L_000208F0:
    cmpwi r0, 0x2
    ble L_000208FC
    li r0, 0x2
    L_000208FC:
    addi r3, r31, 0xdc
    slwi r0, r0, 1
    add r3, r3, r0
    lha r3, 0x12(r3)
    bl fn_800C25B8
    li r0, 0x3
    sth r0, 0xb2(r28)
    b L_000209C4
    L_0002091C:
    lwz r0, 0xa4(r28)
    cmpwi r0, 0x0
    bgt L_00020974
    lha r3, 0xb4(r28)
    subic. r0, r3, 0x1
    bge L_00020938
    li r0, 0x0
    L_00020938:
    cmpwi r0, 0x2
    ble L_00020944
    li r0, 0x2
    L_00020944:
    addi r3, r31, 0xdc
    slwi r0, r0, 1
    add r3, r3, r0
    lha r3, 0x18(r3)
    bl fn_800C25B8
    li r0, 0x2
    li r3, 0x7800
    sth r0, 0xb2(r28)
    li r0, 0x1
    stw r3, 0xa4(r28)
    stb r0, 0xb9(r28)
    b L_000209C4
    L_00020974:
    lbz r0, 0xb8(r28)
    extsb. r0, r0
    beq L_000209C4
    li r3, 0x0
    bl fn_80015AFC
    lha r4, 0xb4(r28)
    clrlwi r3, r3, 31
    addi r3, r3, 0x1
    subic. r0, r4, 0x1
    bge L_000209A0
    li r0, 0x0
    L_000209A0:
    cmpwi r0, 0x2
    ble L_000209AC
    li r0, 0x2
    L_000209AC:
    mulli r4, r3, 0x6
    slwi r0, r0, 1
    addi r3, r31, 0xdc
    add r0, r4, r0
    lhax r3, r3, r0
    bl fn_800C25B8
    L_000209C4:
    lha r0, 0xb6(r28)
    cmpwi r0, 0x0
    bgt L_000209FC
    lwz r5, 0xbc(r28)
    mr r3, r28
    li r6, 0x10
    addi r4, r5, 0x70
    addi r5, r5, 0x60
    bl fn_80028700
    li r3, 0x0
    bl fn_80015AFC
    slwi r3, r3, 4
    addi r0, r3, 0x900
    sth r0, 0xb6(r28)
    L_000209FC:
    lwz r0, 0xa4(r28)
    cmpwi r0, 0x0
    bgt L_00020A68
    li r0, 0x3
    addi r5, r31, 0x354
    sth r0, 0xb2(r28)
    mr r3, r28
    addi r4, r28, 0x50
    lha r0, 0xb4(r28)
    clrlwi r0, r0, 30
    lbzx r5, r5, r0
    extsb r5, r5
    bl fn_8005E564
    b L_00020A68
    L_00020A34:
    lis r3, lbl_12_rodata_DA8@ha
    lfs f0, lbl_12_rodata_DA8@l(r3)
    fcmpo cr0, f30, f0
    bge L_00020A68
    lis r3, lbl_802B2900@ha
    mr r4, r28
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CE84
    lis r3, lbl_802B2900@ha
    mr r4, r28
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    b L_00020BA8
    L_00020A68:
    lfs f0, 0x50(r28)
    addi r4, r28, 0x68
    lwz r3, 0xbc(r28)
    addi r6, r28, 0x50
    li r5, 0x4
    stfs f0, 0x80(r3)
    lfs f0, 0x54(r28)
    lwz r3, 0xbc(r28)
    stfs f0, 0x84(r3)
    lfs f0, 0x58(r28)
    lwz r3, 0xbc(r28)
    stfs f0, 0x88(r3)
    lha r0, 0x68(r28)
    lwz r3, 0xbc(r28)
    stw r0, 0x90(r3)
    lha r0, 0x6a(r28)
    lwz r3, 0xbc(r28)
    stw r0, 0x94(r3)
    lha r0, 0x6c(r28)
    lwz r3, 0xbc(r28)
    stw r0, 0x98(r3)
    lwz r3, 0xbc(r28)
    addi r3, r3, 0x40
    bl fn_80014E84
    lha r0, 0xb4(r28)
    addi r4, r31, 0x34c
    addi r3, r28, 0x50
    lbzx r4, r4, r0
    extsb r4, r4
    bl fn_8010B150
    lha r4, 0xb4(r28)
    lis r3, lbl_802A2D20@ha
    lha r5, 0xb0(r28)
    addi r0, r3, lbl_802A2D20@l
    slwi r3, r4, 4
    add r3, r0, r3
    cmpwi r5, 0x1
    addi r4, r3, 0x24
    bgt L_00020B18
    li r3, 0x0
    li r0, 0x1
    sth r3, 0x4(r4)
    stb r0, 0x1(r4)
    b L_00020B1C
    L_00020B18:
    sth r5, 0x4(r4)
    L_00020B1C:
    lis r3, lbl_80385AFC@ha
    lwz r0, 0xa4(r28)
    addi r3, r3, lbl_80385AFC@l
    lwz r3, 0x0(r3)
    subf r0, r3, r0
    stw r0, 0xa4(r28)
    lwz r0, 0xa4(r28)
    cmpwi r0, 0x0
    bgt L_00020B48
    li r0, 0x0
    stw r0, 0xa4(r28)
    L_00020B48:
    lis r3, lbl_80385AFC@ha
    lha r0, 0xb6(r28)
    addi r3, r3, lbl_80385AFC@l
    lwz r3, 0x0(r3)
    subf r0, r3, r0
    sth r0, 0xb6(r28)
    lha r0, 0xb6(r28)
    cmpwi r0, 0x0
    bgt L_00020B74
    li r0, 0x0
    sth r0, 0xb6(r28)
    L_00020B74:
    lis r3, lbl_80385AFC@ha
    lwz r4, 0xa8(r28)
    addi r5, r3, lbl_80385AFC@l
    li r0, 0x0
    lwz r3, 0x0(r5)
    add r3, r4, r3
    stw r3, 0xa8(r28)
    lwz r4, 0xac(r28)
    lwz r3, 0x0(r5)
    add r3, r4, r3
    stw r3, 0xac(r28)
    stb r0, 0xb8(r28)
    stb r0, 0xba(r28)
    L_00020BA8:
    psq_l f31, 0xf8(r1), 0, 0
    lfd f31, 0xf0(r1)
    psq_l f30, 0xe8(r1), 0, 0
    lfd f30, 0xe0(r1)
    lmw r27, 0xcc(r1)
    lwz r0, 0x104(r1)
    mtlr r0
    addi r1, r1, 0x100
    blr
}
