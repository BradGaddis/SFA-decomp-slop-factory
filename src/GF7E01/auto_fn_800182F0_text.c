#include "types.h"

extern M2C_UNK lbl_8029B2F0;
extern M2C_UNK lbl_80385190;
extern M2C_UNK lbl_80385194;
extern M2C_UNK lbl_80385B14;
extern M2C_UNK lbl_80385C00;
extern M2C_UNK lbl_80386D50;
extern M2C_UNK lbl_80386D58;
extern M2C_UNK lbl_80386D5C;
extern M2C_UNK lbl_80386D60;
extern M2C_UNK lbl_80386D64;
extern M2C_UNK lbl_80386D6C;
extern M2C_UNK lbl_80386D70;
extern M2C_UNK lbl_80386D78;
extern M2C_UNK lbl_80386D80;
extern M2C_UNK lbl_80386D88;
extern void fn_80011C68(void);
extern void fn_800135E8(void);
extern void fn_800147C0(void);
extern void fn_80018068(void);
extern void fn_8003FC38(void);
extern void fn_8013B160(void);
extern void fn_8015B61C(void);
extern void fn_8015EFD0(void);
extern void fn_8015F068(void);
extern void fn_8015F1BC(void);
extern void fn_80162620(void);

asm void fn_800182F0(void) {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    stfd f31, 0x70(r1)
    psq_st f31, 0x78(r1), 0, 0
    stw r31, 0x6c(r1)
    stw r30, 0x68(r1)
    stw r29, 0x64(r1)
    mr. r31, r4
    mr r30, r3
    blt L_80018338
    cmpwi r31, 0x8
    bge L_80018338
    mulli r4, r31, 0xbc
    lis r3, lbl_8029B2F0@ha
    addi r0, r3, lbl_8029B2F0@l
    add r0, r0, r4
    stw r0, lbl_80385190
    L_80018338:
    lwz r5, lbl_80385190
    li r3, 0x4
    li r0, 0x0
    addi r4, r30, 0x50
    sth r3, 0x12(r5)
    mr r29, r5
    addi r3, r5, 0x5c
    sth r0, 0xc(r5)
    sth r0, 0xe(r5)
    sth r0, 0x10(r5)
    bl fn_80011C68
    addi r3, r29, 0x2c
    addi r4, r29, 0x5c
    bl fn_800147C0
    lha r5, 0x12(r29)
    mr r6, r29
    addi r3, r29, 0x2c
    addi r4, r29, 0xc
    bl fn_800135E8
    lfs f1, lbl_80386D80
    lfs f0, 0x3c(r30)
    lfs f3, lbl_80386D58
    fmuls f1, f1, f0
    lfs f0, lbl_80386D64
    fctiwz f1, f1
    stfd f1, 0x48(r1)
    lwz r0, 0x4c(r1)
    sth r0, 0x14(r29)
    lfs f1, 0x34(r30)
    stfs f1, 0x18(r29)
    lfs f1, 0x38(r30)
    stfs f1, 0x1c(r29)
    lfs f2, 0x34(r30)
    lfs f1, 0x2c(r30)
    fmadds f1, f3, f2, f1
    stfs f1, 0x24(r29)
    lfs f2, 0x38(r30)
    lfs f1, 0x30(r30)
    fmadds f1, f3, f2, f1
    stfs f1, 0x28(r29)
    lfs f1, 0x34(r30)
    fcmpo cr0, f1, f0
    ble L_800183F4
    lfs f0, 0x38(r30)
    fdivs f0, f0, f1
    stfs f0, 0x20(r29)
    b L_800183FC
    L_800183F4:
    lfs f0, lbl_80386D5C
    stfs f0, 0x20(r29)
    L_800183FC:
    lha r0, 0x14(r29)
    srawi r3, r0, 1
    bl fn_8015F068
    lha r0, 0x14(r29)
    fmr f31, f1
    srawi r3, r0, 1
    bl fn_8015EFD0
    fabs f2, f31
    lfd f0, lbl_80386D88
    fcmpo cr0, f2, f0
    ble L_8001843C
    lfs f0, lbl_80386D60
    fmuls f0, f0, f1
    fdivs f3, f0, f31
    stfs f3, 0x8c(r29)
    b L_80018444
    L_8001843C:
    lfs f3, lbl_80386D5C
    stfs f3, 0x8c(r29)
    L_80018444:
    fabs f2, f3
    lfd f0, lbl_80386D88
    fcmpo cr0, f2, f0
    ble L_80018460
    fres f0, f3
    stfs f0, 0x90(r29)
    b L_80018468
    L_80018460:
    lfs f0, lbl_80386D5C
    stfs f0, 0x90(r29)
    L_80018468:
    fabs f2, f31
    lfd f0, lbl_80386D88
    stfs f31, 0x94(r29)
    fcmpo cr0, f2, f0
    stfs f1, 0x98(r29)
    ble L_8001848C
    fres f0, f31
    stfs f0, 0x9c(r29)
    b L_80018494
    L_8001848C:
    lfs f0, lbl_80386D5C
    stfs f0, 0x9c(r29)
    L_80018494:
    fabs f2, f1
    lfd f0, lbl_80386D88
    fcmpo cr0, f2, f0
    ble L_800184B0
    fres f0, f1
    stfs f0, 0xa0(r29)
    b L_800184B8
    L_800184B0:
    lfs f0, lbl_80386D5C
    stfs f0, 0xa0(r29)
    L_800184B8:
    lwz r30, lbl_80385190
    lha r0, 0x14(r30)
    srawi r3, r0, 1
    bl fn_8015F068
    lha r0, 0x14(r30)
    fmr f31, f1
    srawi r3, r0, 1
    bl fn_8015EFD0
    lfs f0, 0x20(r30)
    fmr f2, f1
    fmuls f1, f31, f0
    bl fn_8015F1BC
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x4c(r1)
    lfd f3, lbl_80386D78
    stw r0, 0x48(r1)
    lfs f2, lbl_80386D6C
    lfd f0, 0x48(r1)
    lfs f1, lbl_80386D50
    fsubs f3, f0, f3
    lfs f0, lbl_80386D64
    fmuls f2, f2, f3
    fmuls f1, f1, f2
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    beq L_80018574
    lfs f3, lbl_80386D5C
    addi r3, r1, 0x8
    lfs f0, 0x20(r30)
    lfs f4, lbl_80386D70
    fdivs f2, f3, f0
    bl fn_8013B160
    lfs f0, 0x18(r30)
    addi r3, r30, 0xa4
    addi r5, r1, 0x8
    fctiwz f0, f0
    stfd f0, 0x48(r1)
    lwz r4, 0x4c(r1)
    bl fn_8015B61C
    lfs f0, 0x24(r30)
    addi r5, r30, 0xa4
    li r3, 0x1
    fctiwz f0, f0
    stfd f0, 0x50(r1)
    lwz r4, 0x54(r1)
    bl fn_80162620
    L_80018574:
    lwz r3, lbl_80385190
    cmpwi r31, 0x0
    sth r31, 0xb8(r3)
    lwz r3, lbl_80385190
    sth r31, 0xba(r3)
    blt L_800185B0
    cmpwi r31, 0x4
    bge L_800185B0
    lha r0, 0x14(r29)
    cmpwi r0, 0x1
    ble L_800185B0
    cmpwi r0, 0x7fff
    bge L_800185B0
    mr r3, r31
    bl fn_80018068
    L_800185B0:
    lwz r0, lbl_80385B14
    stw r0, lbl_80385C00
    bl fn_8003FC38
    stw r3, lbl_80385194
    psq_l f31, 0x78(r1), 0, 0
    lwz r0, 0x84(r1)
    lfd f31, 0x70(r1)
    lwz r31, 0x6c(r1)
    lwz r30, 0x68(r1)
    lwz r29, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}