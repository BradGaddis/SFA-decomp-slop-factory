#include "types.h"

extern M2C_UNK lbl_8020A190;
extern M2C_UNK lbl_803871EC;
extern M2C_UNK lbl_80387228;
extern M2C_UNK lbl_80387240;
extern M2C_UNK lbl_80387248;
extern void fn_80020318(void);
extern void fn_80020510(void);
extern void fn_80061F84(void);
extern void fn_8015D1C4(void);
extern void fn_8015D484(void);
extern void fn_8015E8DC(void);
extern void fn_8015EA1C(void);
extern void fn_8015EAE8(void);
extern void fn_8015ECBC(void);
extern void fn_8015F1BC(void);

asm void fn_8002CC40(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x140
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stmw r22, -0x38(r12)
    mr r29, r3
    li r30, 0x0
    bl fn_8015D1C4
    addi r3, r29, 0x80
    bl fn_80020318
    lfs f1, 0x200(r29)
    lfs f2, 0x208(r29)
    bl fn_8015F1BC
    bl fn_8015D484
    lfs f1, lbl_803871EC
    addi r3, r1, 0x50
    lfs f0, lbl_80387240
    mr r4, r3
    stfs f1, 0x50(r1)
    stfs f0, 0x54(r1)
    stfs f1, 0x58(r1)
    bl fn_8015EA1C
    lis r3, lbl_8020A190@ha
    addi r31, r1, 0x40
    lfs f31, lbl_803871EC
    addi r28, r3, lbl_8020A190@l
    mr r23, r31
    addi r27, r1, 0xa0
    addi r26, r1, 0xd0
    addi r25, r1, 0x30
    addi r24, r1, 0x20
    li r22, 0x0
    L_8002CCD0:
    lfs f1, 0x0(r28)
    mr r3, r27
    lfs f0, 0x8(r28)
    mr r4, r27
    stfs f1, 0x0(r27)
    stfs f31, 0x4(r27)
    stfs f0, 0x8(r27)
    bl fn_8015EAE8
    mr r3, r26
    mr r4, r27
    bl fn_80020510
    stfs f1, 0x0(r25)
    mr r3, r26
    addi r4, r29, 0x224
    bl fn_8015ECBC
    stw r22, 0x0(r23)
    addi r22, r22, 0x1
    cmpwi r22, 0x4
    addi r27, r27, 0xc
    stfs f1, 0x0(r24)
    addi r26, r26, 0xc
    addi r25, r25, 0x4
    addi r24, r24, 0x4
    addi r23, r23, 0x4
    addi r28, r28, 0xc
    blt L_8002CCD0
    mr r6, r31
    addi r3, r1, 0x20
    li r9, 0x0
    L_8002CD44:
    addi r10, r9, 0x1
    addi r5, r1, 0x40
    slwi r4, r10, 2
    subfic r0, r10, 0x4
    add r5, r5, r4
    mtctr r0
    cmpwi r10, 0x4
    bge L_8002CD98
    L_8002CD64:
    lwz r7, 0x0(r6)
    lwz r8, 0x0(r5)
    slwi r4, r7, 2
    slwi r0, r8, 2
    lfsx f1, r3, r4
    lfsx f0, r3, r0
    fcmpo cr0, f1, f0
    bge L_8002CD8C
    stw r8, 0x0(r6)
    stw r7, 0x0(r5)
    L_8002CD8C:
    addi r5, r5, 0x4
    addi r10, r10, 0x1
    bdnz L_8002CD64
    L_8002CD98:
    addi r9, r9, 0x1
    addi r6, r6, 0x4
    cmpwi r9, 0x3
    blt L_8002CD44
    lfs f31, lbl_803871EC
    addi r23, r1, 0x68
    addi r28, r1, 0x30
    li r24, 0x0
    L_8002CDB8:
    lwz r0, 0x0(r31)
    addi r4, r1, 0xd0
    lfs f1, lbl_80387248
    mr r6, r29
    mulli r7, r0, 0xc
    slwi r0, r0, 2
    lfsx f2, r28, r0
    addi r3, r1, 0x50
    addi r5, r1, 0x60
    add r4, r4, r7
    li r7, 0x40c
    bl fn_80061F84
    fcmpo cr0, f1, f31
    ble L_8002CECC
    lwz r0, 0x0(r31)
    fneg f1, f1
    addi r4, r1, 0xd0
    addi r3, r1, 0x10
    mulli r0, r0, 0xc
    addi r30, r30, 0x1
    add r4, r4, r0
    bl fn_8015E8DC
    lfs f1, 0x80(r29)
    addi r4, r1, 0xa0
    lfs f0, 0x10(r1)
    mr r3, r23
    lwz r0, 0x0(r31)
    fadds f0, f1, f0
    mulli r0, r0, 0xc
    stfs f0, 0x80(r29)
    add r4, r4, r0
    lfs f1, 0x84(r29)
    lfs f0, 0x14(r1)
    fadds f0, f1, f0
    stfs f0, 0x84(r29)
    lfs f1, 0x88(r29)
    lfs f0, 0x18(r1)
    fadds f0, f1, f0
    stfs f0, 0x88(r29)
    lfs f1, 0x50(r1)
    lfs f0, 0x10(r1)
    lfs f3, 0x54(r1)
    lfs f2, 0x14(r1)
    fadds f4, f1, f0
    lfs f1, 0x58(r1)
    lfs f0, 0x18(r1)
    fadds f2, f3, f2
    stfs f4, 0x50(r1)
    fadds f0, f1, f0
    stfs f2, 0x54(r1)
    stfs f0, 0x58(r1)
    bl fn_8015ECBC
    lfs f0, lbl_80387228
    mr r4, r23
    addi r3, r1, 0x10
    fmuls f1, f0, f1
    bl fn_8015E8DC
    lfs f1, 0x20c(r29)
    lfs f0, 0x10(r1)
    fadds f0, f1, f0
    stfs f0, 0x20c(r29)
    lfs f1, 0x210(r29)
    lfs f0, 0x14(r1)
    fadds f0, f1, f0
    stfs f0, 0x210(r29)
    lfs f1, 0x214(r29)
    lfs f0, 0x18(r1)
    fadds f0, f1, f0
    stfs f0, 0x214(r29)
    L_8002CECC:
    addi r24, r24, 0x1
    addi r31, r31, 0x4
    cmpwi r24, 0x4
    blt L_8002CDB8
    mr r3, r30
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lfd f31, -0x10(r10)
    lmw r22, -0x38(r10)
    lwz r0, 0x4(r10)
    mtlr r0
    mr r1, r10
    blr
}