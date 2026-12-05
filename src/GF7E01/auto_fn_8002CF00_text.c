#include "types.h"

extern u8 lbl_8020A190[];
extern u8 lbl_802A2B50[];
extern void fn_80020510(void);
extern void fn_80061F84(void);
extern void fn_8015D214(void);
extern void fn_8015E874(void);
extern void fn_8015E8A8(void);
extern void fn_8015E8DC(void);
extern void fn_8015EA1C(void);
extern void fn_8015EAE8(void);
extern void fn_8015ECBC(void);
extern void fn_8015ECE4(void);

asm void fn_8002CF00(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x160
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stmw r27, -0x24(r12)
    lis r4, lbl_802A2B50@ha
    lfsu f3, lbl_802A2B50@l(r4)
    lfs f4, 0(r0)
    mr r27, r3
    lfs f0, 0(r0)
    addi r3, r27, 0x40
    lfs f2, 0x4(r4)
    li r28, 0x0
    lfs f1, 0x8(r4)
    stfs f4, 0x88(r1)
    stfs f4, 0x84(r1)
    stfs f4, 0x80(r1)
    stfs f3, 0x70(r1)
    stfs f2, 0x74(r1)
    stfs f1, 0x78(r1)
    stfs f4, 0x60(r1)
    stfs f0, 0x64(r1)
    stfs f4, 0x68(r1)
    bl fn_8015D214
    addi r3, r1, 0x60
    mr r4, r3
    bl fn_8015EA1C
    lis r3, lbl_8020A190@ha
    lfs f31, 0(r0)
    addi r31, r3, lbl_8020A190@l
    addi r30, r1, 0x100
    li r29, 0x0
    L_8002CF90:
    mr r3, r30
    mr r4, r31
    bl fn_8015EAE8
    mr r4, r30
    addi r3, r1, 0x50
    bl fn_80020510
    fmr f0, f1
    lfs f1, 0(r0)
    mr r6, r27
    addi r3, r1, 0x60
    addi r4, r1, 0x50
    addi r5, r1, 0xc4
    fmr f2, f0
    li r7, 0x40c
    bl fn_80061F84
    fcmpo cr0, f1, f31
    ble L_8002D048
    fneg f1, f1
    addi r3, r1, 0x40
    addi r4, r1, 0x50
    addi r28, r28, 0x1
    bl fn_8015E8DC
    lfs f3, 0x80(r1)
    lfs f2, 0x40(r1)
    lfs f1, 0x84(r1)
    lfs f0, 0x44(r1)
    fadds f7, f3, f2
    lfs f3, 0x88(r1)
    lfs f2, 0x48(r1)
    fadds f6, f1, f0
    lfs f1, 0x70(r1)
    lfs f0, 0xcc(r1)
    fadds f5, f3, f2
    lfs f3, 0x74(r1)
    lfs f2, 0xd0(r1)
    fadds f4, f1, f0
    lfs f1, 0x78(r1)
    lfs f0, 0xd4(r1)
    fadds f2, f3, f2
    stfs f7, 0x80(r1)
    fadds f0, f1, f0
    stfs f6, 0x84(r1)
    stfs f5, 0x88(r1)
    stfs f4, 0x70(r1)
    stfs f2, 0x74(r1)
    stfs f0, 0x78(r1)
    L_8002D048:
    addi r29, r29, 0x1
    addi r30, r30, 0xc
    cmpwi r29, 0x4
    addi r31, r31, 0xc
    blt L_8002CF90
    cmpwi r28, 0x0
    bgt L_8002D164
    addi r30, r1, 0x118
    addi r3, r1, 0x20
    mr r5, r30
    addi r4, r1, 0x124
    bl fn_8015E8A8
    addi r3, r1, 0x20
    mr r4, r3
    bl fn_80020510
    fmr f31, f1
    mr r5, r30
    addi r3, r1, 0x30
    addi r4, r1, 0x60
    bl fn_8015E874
    fmr f2, f31
    lfs f1, 0(r0)
    mr r6, r27
    addi r3, r1, 0x30
    addi r4, r1, 0x20
    addi r5, r1, 0x90
    li r7, 0x40c
    bl fn_80061F84
    lfs f0, 0(r0)
    fcmpo cr0, f1, f0
    ble L_8002D164
    addi r3, r27, 0x20c
    addi r4, r27, 0x200
    bl fn_8015ECBC
    lfs f0, 0(r0)
    fcmpo cr0, f1, f0
    ble L_8002D118
    addi r3, r1, 0x10
    addi r4, r27, 0x200
    bl fn_8015E8DC
    lfs f1, 0x20c(r27)
    lfs f0, 0x10(r1)
    fsubs f0, f1, f0
    stfs f0, 0x20c(r27)
    lfs f1, 0x210(r27)
    lfs f0, 0x14(r1)
    fsubs f0, f1, f0
    stfs f0, 0x210(r27)
    lfs f1, 0x214(r27)
    lfs f0, 0x18(r1)
    fsubs f0, f1, f0
    stfs f0, 0x214(r27)
    L_8002D118:
    lfs f1, 0(r0)
    addi r3, r1, 0x20
    lfs f0, 0(r0)
    addi r4, r27, 0x200
    fmuls f1, f1, f0
    bl fn_8015E8DC
    lfs f1, 0x80(r1)
    addi r28, r28, 0x1
    lfs f0, 0x20(r1)
    lfs f3, 0x84(r1)
    fadds f4, f1, f0
    lfs f2, 0x24(r1)
    lfs f1, 0x88(r1)
    lfs f0, 0x28(r1)
    fadds f2, f3, f2
    stfs f4, 0x80(r1)
    fadds f0, f1, f0
    stfs f2, 0x84(r1)
    stfs f0, 0x88(r1)
    L_8002D164:
    cmpwi r28, 0x0
    beq L_8002D1E4
    addi r3, r1, 0x80
    bl fn_8015ECE4
    lfs f2, 0(r0)
    lfs f0, 0(r0)
    fmuls f1, f2, f1
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_8002D1B4
    fdivs f3, f0, f1
    lfs f2, 0x80(r1)
    lfs f1, 0x84(r1)
    lfs f0, 0x88(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x80(r1)
    stfs f1, 0x84(r1)
    stfs f0, 0x88(r1)
    L_8002D1B4:
    lfs f1, 0x80(r27)
    lfs f0, 0x80(r1)
    fadds f0, f1, f0
    stfs f0, 0x80(r27)
    lfs f1, 0x84(r27)
    lfs f0, 0x84(r1)
    fadds f0, f1, f0
    stfs f0, 0x84(r27)
    lfs f1, 0x88(r27)
    lfs f0, 0x88(r1)
    fadds f0, f1, f0
    stfs f0, 0x88(r27)
    L_8002D1E4:
    cmpwi r28, 0x0
    beq L_8002D2AC
    addi r3, r1, 0x70
    bl fn_8015ECE4
    lfs f0, 0(r0)
    fcmpo cr0, f1, f0
    ble L_8002D2AC
    lfs f0, 0(r0)
    addi r3, r1, 0x70
    lfs f2, 0x70(r1)
    addi r4, r27, 0x20c
    fdivs f3, f0, f1
    lfs f1, 0x74(r1)
    lfs f0, 0x78(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x70(r1)
    stfs f1, 0x74(r1)
    stfs f0, 0x78(r1)
    bl fn_8015ECBC
    lfs f0, 0(r0)
    fcmpo cr0, f1, f0
    bge L_8002D2AC
    lfs f0, 0(r0)
    addi r3, r1, 0x70
    mr r4, r3
    fmuls f1, f0, f1
    bl fn_8015E8DC
    lfs f1, 0(r0)
    lfs f0, 0x70(r1)
    stfs f1, 0x74(r1)
    lfs f1, 0(r0)
    lfs f2, 0x20c(r27)
    fadds f0, f2, f0
    stfs f0, 0x20c(r27)
    lfs f2, 0x210(r27)
    lfs f0, 0x74(r1)
    fadds f0, f2, f0
    stfs f0, 0x210(r27)
    lfs f2, 0x214(r27)
    lfs f0, 0x78(r1)
    fadds f0, f2, f0
    stfs f0, 0x214(r27)
    lfs f0, 0x20c(r27)
    fmuls f0, f0, f1
    stfs f0, 0x20c(r27)
    lfs f0, 0x214(r27)
    fmuls f0, f0, f1
    stfs f0, 0x214(r27)
    L_8002D2AC:
    mr r3, r28
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lfd f31, -0x10(r10)
    lmw r27, -0x24(r10)
    lwz r0, 0x4(r10)
    mtlr r0
    mr r1, r10
    blr
}
