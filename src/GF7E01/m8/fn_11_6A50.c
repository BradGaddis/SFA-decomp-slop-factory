#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 lbl_11_data_C0[];
extern u8 lbl_11_rodata_7A8[];
extern u8 lbl_11_rodata_7AC[];
extern u8 lbl_11_rodata_7B0[];
extern u8 lbl_11_rodata_7B4[];
extern u8 lbl_11_rodata_7B8[];
extern u8 lbl_11_rodata_7BC[];
extern u8 lbl_11_rodata_7C0[];
extern u8 lbl_11_rodata_7C4[];
extern u8 lbl_11_rodata_7C8[];
extern u8 lbl_11_rodata_7CC[];
extern u8 lbl_11_rodata_7D0[];
extern u8 lbl_11_rodata_7D4[];
extern u8 lbl_11_rodata_7D8[];
extern u8 lbl_11_rodata_7DC[];
extern u8 lbl_11_rodata_7E0[];
extern u8 lbl_80385AFC[];
extern u8 lbl_80385B08[];
extern u8 lbl_80385C90[];
extern void fn_11_38D38(void);
extern void fn_11_3A300(void);
extern void fn_11_415E8(void);
extern void fn_11_416B8(void);
extern void fn_11_41E04(void);
extern void fn_11_42154(void);
extern void fn_11_42174(void);
extern void fn_11_42A0C(void);
extern void fn_11_78E0(void);
extern void fn_8001DBB8(void);
extern void fn_8001F548(void);
extern void fn_80020510(void);
extern void fn_800319F0(void);
extern void fn_80061EE4(void);
extern void fn_80065284(void);
extern void fn_800CF3D0(void);
extern void fn_800D24DC(void);
extern void fn_800D2EF8(void);
extern void fn_800D32DC(void);
extern void fn_800D335C(void);
extern void fn_801264EC(void);
extern void fn_801269FC(void);
extern void fn_80126A4C(void);
extern void fn_8015D1C4(void);
extern void fn_8015D2A4(void);
extern void fn_8015D484(void);
extern void fn_8015D660(void);
extern void fn_8015E874(void);
extern void fn_8015E8A8(void);
extern void fn_8015E904(void);
extern void fn_8015EAE8(void);
extern void fn_8015ECBC(void);
extern void fn_8015ECE4(void);

asm void fn_11_6A50(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x1f0
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stw r31, -0x14(r12)
    stw r30, -0x18(r12)
    mr r30, r3
    lis r3, lbl_11_data_C0@ha
    lwz r5, 0x114(r30)
    addi r0, r3, lbl_11_data_C0@l
    addi r4, r1, 0x140
    li r3, 0x0
    mulli r5, r5, 0x50
    add r31, r0, r5
    bl fn_801269FC
    lwz r0, 0x90(r30)
    li r6, 0x0
    addi r3, r1, 0x140
    addi r4, r30, 0x80
    stw r0, 0xe0(r1)
    mulli r7, r0, -0x1
    addi r5, r1, 0xe0
    lwz r0, 0x94(r30)
    stw r0, 0xe4(r1)
    lwz r8, 0x98(r30)
    mulli r0, r8, -0x1
    stw r8, 0xe8(r1)
    stw r7, 0xe0(r1)
    stw r6, 0xe4(r1)
    stw r0, 0xe8(r1)
    bl fn_11_3A300
    lfs f1, 0x14(r31)
    lfs f0, 0x24(r31)
    lfs f2, 0x80(r30)
    fadds f0, f1, f0
    lfs f1, 0x34(r31)
    stfs f2, 0x130(r1)
    lfs f2, 0x84(r30)
    fadds f0, f1, f0
    stfs f2, 0x134(r1)
    fadds f0, f2, f0
    lfs f1, 0x88(r30)
    stfs f1, 0x138(r1)
    stfs f0, 0x134(r1)
    lwz r0, 0x34(r30)
    cmpwi r0, 0x3
    beq L_00006FD4
    bge L_00006B38
    cmpwi r0, 0x1
    beq L_00006CDC
    bge L_00006F9C
    cmpwi r0, 0x0
    bge L_00006B48
    b L_00007824
    L_00006B38:
    cmpwi r0, 0x5
    beq L_000077F4
    bge L_00007824
    b L_0000720C
    L_00006B48:
    lfs f0, 0x80(r30)
    lis r3, lbl_11_rodata_7B0@ha
    addi r5, r3, lbl_11_rodata_7B0@l
    addi r3, r1, 0xd0
    stfs f0, 0xd0(r1)
    addi r4, r1, 0x184
    lfs f1, 0x0(r5)
    li r5, 0x0
    lfs f0, 0x84(r30)
    li r6, 0x20
    stfs f0, 0xd4(r1)
    lfs f0, 0x88(r30)
    stfs f0, 0xd8(r1)
    bl fn_80065284
    lis r3, lbl_11_rodata_7AC@ha
    li r0, 0x0
    lfs f0, lbl_11_rodata_7AC@l(r3)
    stw r0, 0x94(r30)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00006BDC
    lfs f2, 0x18c(r1)
    addi r3, r30, 0x90
    lfs f1, 0x190(r1)
    mr r4, r3
    lfs f0, 0x194(r1)
    addi r5, r1, 0xc0
    stfs f2, 0xc0(r1)
    stfs f1, 0xc4(r1)
    stfs f0, 0xc8(r1)
    bl fn_11_415E8
    lfs f0, 0x198(r1)
    stfs f0, 0x80(r30)
    lfs f0, 0x19c(r1)
    stfs f0, 0x84(r30)
    lfs f0, 0x1a0(r1)
    stfs f0, 0x88(r30)
    L_00006BDC:
    lis r3, 0x1
    subi r0, r3, 0x4000
    stw r0, 0x150(r30)
    lwz r3, 0x1ac(r30)
    cmplwi r3, 0x0
    bne L_00006BFC
    li r0, 0x0
    b L_00006C04
    L_00006BFC:
    lbz r0, 0x12(r3)
    extsb r0, r0
    L_00006C04:
    slwi r3, r0, 13
    li r0, 0x0
    stw r3, 0x154(r30)
    li r4, 0x1
    stw r0, 0x158(r30)
    lfs f0, 0x80(r30)
    stfs f0, 0x140(r30)
    lfs f0, 0x84(r30)
    stfs f0, 0x144(r30)
    lfs f0, 0x88(r30)
    stfs f0, 0x148(r30)
    lwz r3, 0x1ac(r30)
    bl fn_11_38D38
    stfs f1, 0x130(r30)
    lis r3, lbl_11_rodata_7AC@ha
    lfs f1, lbl_11_rodata_7AC@l(r3)
    lfs f0, 0x130(r30)
    fcmpu cr0, f1, f0
    bne L_00006C5C
    lis r3, lbl_11_rodata_7B4@ha
    lfs f0, lbl_11_rodata_7B4@l(r3)
    stfs f0, 0x130(r30)
    L_00006C5C:
    lwz r3, 0x1ac(r30)
    li r4, 0x6
    bl fn_11_38D38
    stfs f1, 0x134(r30)
    lis r3, lbl_11_rodata_7AC@ha
    lfs f1, lbl_11_rodata_7AC@l(r3)
    lfs f0, 0x134(r30)
    fcmpu cr0, f1, f0
    bne L_00006C8C
    lis r3, lbl_11_rodata_7B8@ha
    lfs f0, lbl_11_rodata_7B8@l(r3)
    stfs f0, 0x134(r30)
    L_00006C8C:
    lwz r3, 0x1ac(r30)
    li r4, 0x7
    bl fn_11_38D38
    stfs f1, 0x138(r30)
    lis r3, lbl_11_rodata_7AC@ha
    lfs f1, lbl_11_rodata_7AC@l(r3)
    lfs f0, 0x138(r30)
    fcmpu cr0, f1, f0
    bne L_00006CBC
    lis r3, lbl_11_rodata_7B0@ha
    lfs f0, lbl_11_rodata_7B0@l(r3)
    stfs f0, 0x138(r30)
    L_00006CBC:
    lwz r3, 0x1ac(r30)
    li r4, 0x8
    bl fn_11_38D38
    stfs f1, 0x13c(r30)
    lwz r3, 0x34(r30)
    addi r0, r3, 0x1
    stw r0, 0x34(r30)
    b L_00007824
    L_00006CDC:
    addi r4, r1, 0x140
    li r3, 0x0
    bl fn_801269FC
    lfs f0, 0x80(r30)
    li r4, 0x3
    stfs f0, 0x110(r1)
    lfs f0, 0x84(r30)
    stfs f0, 0x114(r1)
    lfs f0, 0x88(r30)
    stfs f0, 0x118(r1)
    lwz r3, 0x1ac(r30)
    bl fn_11_38D38
    lis r3, lbl_11_rodata_7AC@ha
    lfs f0, lbl_11_rodata_7AC@l(r3)
    fcmpu cr0, f0, f1
    bne L_00006D24
    lis r3, lbl_11_rodata_7A8@ha
    lfs f1, lbl_11_rodata_7A8@l(r3)
    L_00006D24:
    lis r3, lbl_11_rodata_7AC@ha
    lfs f2, 0x1dc(r30)
    lfs f0, lbl_11_rodata_7AC@l(r3)
    li r31, 0x0
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne L_00006E20
    fmr f2, f1
    addi r3, r1, 0x140
    addi r4, r1, 0x110
    bl fn_80126A4C
    cmpwi r3, 0x0
    bge L_00006E30
    lis r4, lbl_11_rodata_7AC@ha
    lis r3, lbl_11_rodata_7BC@ha
    lfs f1, lbl_11_rodata_7AC@l(r4)
    lfs f0, lbl_11_rodata_7BC@l(r3)
    stfs f1, 0x100(r1)
    stfs f0, 0x104(r1)
    stfs f1, 0x108(r1)
    bl fn_8015D1C4
    lwz r3, 0x94(r30)
    bl fn_8015D484
    lwz r3, 0x90(r30)
    bl fn_8015D2A4
    lwz r3, 0x98(r30)
    bl fn_8015D660
    addi r3, r1, 0x100
    mr r4, r3
    bl fn_8015EAE8
    addi r3, r1, 0x100
    addi r4, r30, 0x80
    mr r5, r3
    bl fn_8015E874
    lis r4, lbl_11_rodata_7C0@ha
    addi r3, r1, 0x100
    addi r5, r4, lbl_11_rodata_7C0@l
    addi r4, r1, 0x140
    lfs f1, 0x0(r5)
    addi r5, r1, 0x150
    li r6, 0x0
    li r7, 0x20
    bl fn_80061EE4
    lis r3, lbl_11_rodata_7AC@ha
    lfs f0, lbl_11_rodata_7AC@l(r3)
    fcmpo cr0, f1, f0
    bge L_00006E10
    lis r3, lbl_80385C90@ha
    lbz r0, lbl_80385C90@l(r3)
    cmplwi r0, 0x0
    bne L_00006E0C
    fmr f1, f0
    addi r3, r30, 0x80
    bl fn_801264EC
    cmpwi r3, 0x0
    bge L_00006E10
    li r31, 0x1
    b L_00006E10
    L_00006E0C:
    li r31, 0x1
    L_00006E10:
    lis r3, lbl_11_rodata_7B4@ha
    lfs f0, lbl_11_rodata_7B4@l(r3)
    stfs f0, 0x1dc(r30)
    b L_00006E30
    L_00006E20:
    lis r3, lbl_80385B08@ha
    lfs f0, lbl_80385B08@l(r3)
    fsubs f0, f2, f0
    stfs f0, 0x1dc(r30)
    L_00006E30:
    lha r3, 0xde(r30)
    lwz r0, 0x100(r30)
    cmpw r3, r0
    beq L_00006E44
    li r31, 0x1
    L_00006E44:
    cmpwi r31, 0x0
    beq L_00007824
    lis r3, lbl_11_rodata_7AC@ha
    lfs f0, lbl_11_rodata_7AC@l(r3)
    stfs f0, 0x1dc(r30)
    lwz r3, 0x34(r30)
    addi r0, r3, 0x1
    stw r0, 0x34(r30)
    lwz r0, 0x10c(r30)
    cmpwi r0, 0x0
    beq L_00006F8C
    lwz r6, 0x118(r30)
    mr r3, r30
    addi r4, r30, 0x150
    addi r5, r30, 0x90
    bl fn_11_78E0
    li r3, 0x0
    stw r3, 0x48(r1)
    b L_00006E94
    b L_00006E98
    L_00006E94:
    li r0, -0x1
    L_00006E98:
    lis r3, lbl_11_rodata_7C4@ha
    stw r0, 0x4c(r1)
    lfs f1, lbl_11_rodata_7C4@l(r3)
    mr r5, r30
    addi r3, r1, 0x50
    addi r4, r1, 0x48
    li r6, 0x8a
    li r7, 0x0
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lwz r5, 0x48(r1)
    addi r3, r1, 0x58
    lwz r0, 0x4c(r1)
    addi r4, r30, 0x160
    stw r5, 0x58(r1)
    stw r0, 0x5c(r1)
    bl fn_800D2EF8
    lis r3, lbl_11_rodata_7AC@ha
    mr r5, r30
    addi r4, r3, lbl_11_rodata_7AC@l
    addi r3, r1, 0x60
    lfs f1, 0x0(r4)
    addi r4, r1, 0x48
    li r6, 0x89
    li r7, 0x0
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lwz r5, 0x48(r1)
    addi r3, r1, 0x68
    lwz r0, 0x4c(r1)
    addi r4, r30, 0x160
    stw r5, 0x68(r1)
    stw r0, 0x6c(r1)
    bl fn_800D2EF8
    lwz r5, 0x48(r1)
    lis r3, lbl_11_rodata_7C8@ha
    lwz r0, 0x4c(r1)
    addi r4, r3, lbl_11_rodata_7C8@l
    stw r5, 0x70(r1)
    addi r3, r1, 0x70
    lfs f1, 0x0(r4)
    stw r0, 0x74(r1)
    bl fn_800D24DC
    lis r3, lbl_11_rodata_7CC@ha
    lwz r4, 0x48(r1)
    lfs f1, lbl_11_rodata_7CC@l(r3)
    addi r3, r1, 0x78
    lwz r0, 0x4c(r1)
    fmr f2, f1
    stw r4, 0x78(r1)
    li r4, 0x0
    stw r0, 0x7c(r1)
    bl fn_800D32DC
    lis r3, lbl_11_rodata_7C4@ha
    lfs f0, lbl_11_rodata_7C4@l(r3)
    stfs f0, 0x124(r30)
    b L_00007824
    L_00006F8C:
    lwz r3, 0x34(r30)
    addi r0, r3, 0x1
    stw r0, 0x34(r30)
    b L_00007824
    L_00006F9C:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_7AC@ha
    lfs f2, 0x124(r30)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_11_rodata_7AC@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x124(r30)
    lfs f1, 0x124(r30)
    fcmpo cr0, f1, f0
    bge L_00007824
    lwz r3, 0x34(r30)
    addi r0, r3, 0x1
    stw r0, 0x34(r30)
    b L_00007824
    L_00006FD4:
    lwz r3, 0x1ac(r30)
    li r4, 0x1
    bl fn_11_38D38
    stfs f1, 0x120(r30)
    lis r3, lbl_11_rodata_7AC@ha
    addi r5, r3, lbl_11_rodata_7AC@l
    mr r3, r30
    lfs f1, 0x134(r30)
    addi r4, r30, 0x150
    lfs f0, 0x0(r5)
    addi r5, r30, 0x90
    stfs f1, 0x124(r30)
    lfs f1, 0x138(r30)
    stfs f1, 0x128(r30)
    stfs f0, 0x12c(r30)
    lwz r6, 0x118(r30)
    bl fn_11_78E0
    lha r0, 0xf4(r30)
    cmpwi r0, 0x36
    beq L_00007058
    bge L_00007044
    cmpwi r0, 0x28
    beq L_00007090
    bge L_00007038
    b L_00007058
    L_00007038:
    cmpwi r0, 0x2a
    bge L_00007058
    b L_00007158
    L_00007044:
    cmpwi r0, 0x46
    beq L_000071C8
    bge L_00007058
    cmpwi r0, 0x45
    bge L_00007190
    L_00007058:
    lis r4, lbl_11_rodata_7C4@ha
    mr r3, r30
    lfs f1, lbl_11_rodata_7C4@l(r4)
    addi r5, r30, 0x160
    li r4, 0x5b
    li r6, 0x0
    li r7, 0x1
    bl fn_800CF3D0
    mr r3, r30
    addi r4, r30, 0x1d0
    addi r5, r30, 0x1c0
    li r6, 0x5b
    bl fn_11_42154
    b L_000071FC
    L_00007090:
    lis r4, lbl_11_rodata_7C4@ha
    mr r3, r30
    lfs f1, lbl_11_rodata_7C4@l(r4)
    addi r5, r30, 0x160
    li r4, 0x5c
    li r6, 0x0
    li r7, 0x1
    bl fn_800CF3D0
    lfs f0, 0x1c0(r30)
    lis r3, lbl_11_rodata_7AC@ha
    addi r5, r3, lbl_11_rodata_7AC@l
    addi r3, r1, 0x98
    stfs f0, 0x98(r1)
    mr r4, r3
    lfs f0, 0x0(r5)
    lfs f1, 0x1c4(r30)
    stfs f1, 0x9c(r1)
    lfs f1, 0x1c8(r30)
    stfs f1, 0xa0(r1)
    lfs f1, 0x1b0(r30)
    stfs f1, 0xa4(r1)
    lfs f1, 0x1b4(r30)
    stfs f1, 0xa8(r1)
    lfs f1, 0x1b8(r30)
    stfs f1, 0xac(r1)
    stfs f0, 0x9c(r1)
    stfs f0, 0xa8(r1)
    bl fn_8015E904
    addi r3, r1, 0xa4
    mr r4, r3
    bl fn_8015E904
    addi r3, r1, 0x98
    addi r4, r1, 0xa4
    bl fn_8015ECBC
    lis r3, lbl_11_rodata_7D0@ha
    lfs f0, lbl_11_rodata_7D0@l(r3)
    fcmpo cr0, f1, f0
    ble L_00007140
    mr r3, r30
    addi r4, r30, 0x1d0
    addi r5, r30, 0x1b0
    li r6, 0x5c
    bl fn_11_42174
    b L_000071FC
    L_00007140:
    mr r3, r30
    addi r4, r30, 0x1d0
    addi r5, r30, 0x1c0
    li r6, 0x5c
    bl fn_11_42174
    b L_000071FC
    L_00007158:
    lis r4, lbl_11_rodata_7C4@ha
    mr r3, r30
    lfs f1, lbl_11_rodata_7C4@l(r4)
    addi r5, r30, 0x160
    li r4, 0x5d
    li r6, 0x0
    li r7, 0x1
    bl fn_800CF3D0
    mr r3, r30
    addi r4, r30, 0x1d0
    addi r5, r30, 0x1c0
    li r6, 0x5d
    bl fn_11_42A0C
    b L_000071FC
    L_00007190:
    lis r4, lbl_11_rodata_7C4@ha
    mr r3, r30
    lfs f1, lbl_11_rodata_7C4@l(r4)
    addi r5, r30, 0x160
    li r4, 0x82
    li r6, 0x0
    li r7, 0x1
    bl fn_800CF3D0
    mr r3, r30
    addi r4, r30, 0x1d0
    addi r5, r30, 0x1c0
    li r6, 0x82
    bl fn_11_42154
    b L_000071FC
    L_000071C8:
    lis r4, lbl_11_rodata_7C4@ha
    mr r3, r30
    lfs f1, lbl_11_rodata_7C4@l(r4)
    addi r5, r30, 0x160
    li r4, 0x83
    li r6, 0x0
    li r7, 0x1
    bl fn_800CF3D0
    mr r3, r30
    addi r4, r30, 0x1d0
    addi r5, r30, 0x1c0
    li r6, 0x83
    bl fn_11_42154
    L_000071FC:
    lwz r3, 0x34(r30)
    addi r0, r3, 0x1
    stw r0, 0x34(r30)
    b L_00007824
    L_0000720C:
    addi r3, r1, 0xf0
    addi r4, r1, 0x140
    addi r5, r1, 0x130
    bl fn_8015E8A8
    addi r3, r1, 0xf0
    mr r4, r3
    bl fn_80020510
    addi r3, r30, 0x104
    addi r4, r30, 0x108
    addi r5, r1, 0xf0
    bl fn_800319F0
    lwz r0, 0x114(r30)
    cmpwi r0, 0x0
    beq L_000072E0
    lis r3, 0x1
    lwz r5, 0x104(r30)
    addi r0, r3, -0x8000
    cmpw r5, r0
    bge L_00007298
    xoris r3, r5, 0x8000
    lis r0, 0x4330
    stw r3, 0x1bc(r1)
    lis r4, lbl_11_rodata_7E0@ha
    lfd f1, lbl_11_rodata_7E0@l(r4)
    stw r0, 0x1b8(r1)
    lfs f2, 0x40(r31)
    lfd f0, 0x1b8(r1)
    fsubs f0, f0, f1
    fcmpo cr0, f0, f2
    ble L_00007298
    fctiwz f0, f2
    stfd f0, 0x1b8(r1)
    lwz r0, 0x1bc(r1)
    stw r0, 0x104(r30)
    b L_0000734C
    L_00007298:
    cmpwi r5, -0x8000
    ble L_0000734C
    xoris r3, r5, 0x8000
    lis r0, 0x4330
    stw r3, 0x1bc(r1)
    lis r4, lbl_11_rodata_7E0@ha
    lfd f1, lbl_11_rodata_7E0@l(r4)
    stw r0, 0x1b8(r1)
    lfs f2, 0x44(r31)
    lfd f0, 0x1b8(r1)
    fsubs f0, f0, f1
    fcmpo cr0, f0, f2
    bge L_0000734C
    fctiwz f0, f2
    stfd f0, 0x1b8(r1)
    lwz r0, 0x1bc(r1)
    stw r0, 0x104(r30)
    b L_0000734C
    L_000072E0:
    lha r0, 0xf4(r30)
    cmpwi r0, 0x2a
    bge L_000072FC
    cmpwi r0, 0x27
    beq L_00007300
    bge L_00007328
    b L_00007300
    L_000072FC:
    cmpwi r0, 0x36
    L_00007300:
    lis r3, 0x1
    lwz r4, 0x104(r30)
    addi r0, r3, -0x8000
    cmpw r4, r0
    bge L_0000734C
    cmpwi r4, 0x800
    ble L_0000734C
    li r0, 0x800
    stw r0, 0x104(r30)
    b L_0000734C
    L_00007328:
    lis r3, 0x1
    lwz r4, 0x104(r30)
    addi r0, r3, -0x8000
    cmpw r4, r0
    bge L_0000734C
    cmpwi r4, 0x0
    ble L_0000734C
    li r0, 0x0
    stw r0, 0x104(r30)
    L_0000734C:
    lwz r3, 0x1ac(r30)
    li r4, 0xa
    bl fn_11_38D38
    lis r3, lbl_80385B08@ha
    lis r4, lbl_11_rodata_7D4@ha
    addi r5, r3, lbl_80385B08@l
    lfs f2, lbl_11_rodata_7D4@l(r4)
    lfs f0, 0x0(r5)
    lis r3, lbl_11_rodata_7D8@ha
    fmuls f1, f0, f1
    lfs f0, lbl_11_rodata_7D8@l(r3)
    fmuls f1, f2, f1
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x1b8(r1)
    lwz r5, 0x1bc(r1)
    cmpwi r5, 0x0
    bne L_000073AC
    lis r3, lbl_80385AFC@ha
    addi r3, r3, lbl_80385AFC@l
    lwz r3, 0x0(r3)
    srwi r0, r3, 31
    add r0, r0, r3
    srawi r5, r0, 1
    L_000073AC:
    lwz r3, 0x150(r30)
    lwz r4, 0x104(r30)
    bl fn_11_416B8
    stw r3, 0x150(r30)
    li r4, 0x9
    lwz r3, 0x1ac(r30)
    bl fn_11_38D38
    lis r3, lbl_80385B08@ha
    lis r4, lbl_11_rodata_7D4@ha
    addi r5, r3, lbl_80385B08@l
    lfs f2, lbl_11_rodata_7D4@l(r4)
    lfs f0, 0x0(r5)
    lis r3, lbl_11_rodata_7D8@ha
    fmuls f1, f0, f1
    lfs f0, lbl_11_rodata_7D8@l(r3)
    fmuls f1, f2, f1
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x1c0(r1)
    lwz r5, 0x1c4(r1)
    cmpwi r5, 0x0
    bne L_0000741C
    lis r3, lbl_80385AFC@ha
    addi r3, r3, lbl_80385AFC@l
    lwz r3, 0x0(r3)
    srwi r0, r3, 31
    add r0, r0, r3
    srawi r5, r0, 1
    L_0000741C:
    lwz r3, 0x154(r30)
    lwz r4, 0x108(r30)
    bl fn_11_416B8
    stw r3, 0x154(r30)
    mr r3, r30
    addi r4, r30, 0x150
    addi r5, r30, 0x90
    lwz r6, 0x118(r30)
    bl fn_11_78E0
    lis r3, lbl_80385B08@ha
    lfs f1, 0x12c(r30)
    lfs f0, lbl_80385B08@l(r3)
    fadds f0, f1, f0
    stfs f0, 0x12c(r30)
    lfs f1, 0x12c(r30)
    lfs f0, 0x130(r30)
    fcmpo cr0, f1, f0
    ble L_00007668
    lwz r3, 0x118(r30)
    addi r0, r3, 0x1
    stw r0, 0x118(r30)
    lha r0, 0xf4(r30)
    cmpwi r0, 0x36
    beq L_000074B0
    bge L_0000749C
    cmpwi r0, 0x28
    beq L_000074E8
    bge L_00007490
    b L_000074B0
    L_00007490:
    cmpwi r0, 0x2a
    bge L_000074B0
    b L_000075B0
    L_0000749C:
    cmpwi r0, 0x46
    beq L_00007620
    bge L_000074B0
    cmpwi r0, 0x45
    bge L_000075E8
    L_000074B0:
    lis r4, lbl_11_rodata_7C4@ha
    mr r3, r30
    lfs f1, lbl_11_rodata_7C4@l(r4)
    addi r5, r30, 0x160
    li r4, 0x5b
    li r6, 0x0
    li r7, 0x1
    bl fn_800CF3D0
    mr r3, r30
    addi r4, r30, 0x1d0
    addi r5, r30, 0x1c0
    li r6, 0x5b
    bl fn_11_42154
    b L_00007654
    L_000074E8:
    lis r4, lbl_11_rodata_7C4@ha
    mr r3, r30
    lfs f1, lbl_11_rodata_7C4@l(r4)
    addi r5, r30, 0x160
    li r4, 0x5c
    li r6, 0x0
    li r7, 0x1
    bl fn_800CF3D0
    lfs f0, 0x1c0(r30)
    lis r3, lbl_11_rodata_7AC@ha
    addi r5, r3, lbl_11_rodata_7AC@l
    addi r3, r1, 0x80
    stfs f0, 0x80(r1)
    mr r4, r3
    lfs f0, 0x0(r5)
    lfs f1, 0x1c4(r30)
    stfs f1, 0x84(r1)
    lfs f1, 0x1c8(r30)
    stfs f1, 0x88(r1)
    lfs f1, 0x1b0(r30)
    stfs f1, 0x8c(r1)
    lfs f1, 0x1b4(r30)
    stfs f1, 0x90(r1)
    lfs f1, 0x1b8(r30)
    stfs f1, 0x94(r1)
    stfs f0, 0x84(r1)
    stfs f0, 0x90(r1)
    bl fn_8015E904
    addi r3, r1, 0x8c
    mr r4, r3
    bl fn_8015E904
    addi r3, r1, 0x80
    addi r4, r1, 0x8c
    bl fn_8015ECBC
    lis r3, lbl_11_rodata_7D0@ha
    lfs f0, lbl_11_rodata_7D0@l(r3)
    fcmpo cr0, f1, f0
    ble L_00007598
    mr r3, r30
    addi r4, r30, 0x1d0
    addi r5, r30, 0x1b0
    li r6, 0x5c
    bl fn_11_42174
    b L_00007654
    L_00007598:
    mr r3, r30
    addi r4, r30, 0x1d0
    addi r5, r30, 0x1c0
    li r6, 0x5c
    bl fn_11_42174
    b L_00007654
    L_000075B0:
    lis r4, lbl_11_rodata_7C4@ha
    mr r3, r30
    lfs f1, lbl_11_rodata_7C4@l(r4)
    addi r5, r30, 0x160
    li r4, 0x5d
    li r6, 0x0
    li r7, 0x1
    bl fn_800CF3D0
    mr r3, r30
    addi r4, r30, 0x1d0
    addi r5, r30, 0x1c0
    li r6, 0x5d
    bl fn_11_42A0C
    b L_00007654
    L_000075E8:
    lis r4, lbl_11_rodata_7C4@ha
    mr r3, r30
    lfs f1, lbl_11_rodata_7C4@l(r4)
    addi r5, r30, 0x160
    li r4, 0x82
    li r6, 0x0
    li r7, 0x1
    bl fn_800CF3D0
    mr r3, r30
    addi r4, r30, 0x1d0
    addi r5, r30, 0x1c0
    li r6, 0x82
    bl fn_11_42154
    b L_00007654
    L_00007620:
    lis r4, lbl_11_rodata_7C4@ha
    mr r3, r30
    lfs f1, lbl_11_rodata_7C4@l(r4)
    addi r5, r30, 0x160
    li r4, 0x83
    li r6, 0x0
    li r7, 0x1
    bl fn_800CF3D0
    mr r3, r30
    addi r4, r30, 0x1d0
    addi r5, r30, 0x1c0
    li r6, 0x83
    bl fn_11_42154
    L_00007654:
    lis r3, lbl_11_rodata_7AC@ha
    li r0, 0x0
    stw r0, 0x110(r30)
    lfs f0, lbl_11_rodata_7AC@l(r3)
    stfs f0, 0x12c(r30)
    L_00007668:
    lwz r0, 0x10c(r30)
    cmpwi r0, 0x0
    beq L_000077B0
    lwz r0, 0x110(r30)
    cmpwi r0, 0x0
    bne L_000077B0
    lis r3, lbl_11_rodata_7C4@ha
    lfs f2, 0x130(r30)
    lfs f1, lbl_11_rodata_7C4@l(r3)
    fcmpo cr0, f2, f1
    ble L_000077B0
    lfs f0, 0x124(r30)
    fcmpo cr0, f0, f1
    ble L_000077B0
    fsubs f0, f2, f1
    lfs f1, 0x12c(r30)
    fcmpo cr0, f1, f0
    ble L_000077B0
    li r3, 0x0
    stw r3, 0x10(r1)
    b L_000076C0
    b L_000076C4
    L_000076C0:
    li r0, -0x1
    L_000076C4:
    lis r3, lbl_11_rodata_7C4@ha
    stw r0, 0x14(r1)
    lfs f1, lbl_11_rodata_7C4@l(r3)
    mr r5, r30
    addi r3, r1, 0x18
    addi r4, r1, 0x10
    li r6, 0x8a
    li r7, 0x0
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lwz r5, 0x10(r1)
    addi r3, r1, 0x20
    lwz r0, 0x14(r1)
    addi r4, r30, 0x160
    stw r5, 0x20(r1)
    stw r0, 0x24(r1)
    bl fn_800D2EF8
    lis r3, lbl_11_rodata_7AC@ha
    mr r5, r30
    addi r4, r3, lbl_11_rodata_7AC@l
    addi r3, r1, 0x28
    lfs f1, 0x0(r4)
    addi r4, r1, 0x10
    li r6, 0x89
    li r7, 0x0
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lwz r5, 0x10(r1)
    addi r3, r1, 0x30
    lwz r0, 0x14(r1)
    addi r4, r30, 0x160
    stw r5, 0x30(r1)
    stw r0, 0x34(r1)
    bl fn_800D2EF8
    lwz r5, 0x10(r1)
    lis r3, lbl_11_rodata_7C8@ha
    lwz r0, 0x14(r1)
    addi r4, r3, lbl_11_rodata_7C8@l
    stw r5, 0x38(r1)
    addi r3, r1, 0x38
    lfs f1, 0x0(r4)
    stw r0, 0x3c(r1)
    bl fn_800D24DC
    lis r3, lbl_11_rodata_7CC@ha
    lwz r4, 0x10(r1)
    lfs f1, lbl_11_rodata_7CC@l(r3)
    addi r3, r1, 0x40
    lwz r0, 0x14(r1)
    fmr f2, f1
    stw r4, 0x40(r1)
    li r4, 0x0
    stw r0, 0x44(r1)
    bl fn_800D32DC
    li r0, 0x1
    stw r0, 0x110(r30)
    L_000077B0:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_7AC@ha
    lfs f2, 0x124(r30)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_11_rodata_7AC@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x124(r30)
    lfs f1, 0x124(r30)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_00007824
    li r0, 0x1
    stw r0, 0x11c(r30)
    lwz r3, 0x34(r30)
    addi r0, r3, 0x1
    stw r0, 0x34(r30)
    b L_00007824
    L_000077F4:
    lis r4, lbl_80385B08@ha
    lis r3, lbl_11_rodata_7AC@ha
    lfs f2, 0x128(r30)
    lfs f1, lbl_80385B08@l(r4)
    lfs f0, lbl_11_rodata_7AC@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x128(r30)
    lfs f1, 0x128(r30)
    fcmpo cr0, f1, f0
    bge L_00007824
    li r0, 0x1
    stw r0, 0x34(r30)
    L_00007824:
    lha r0, 0xde(r30)
    li r3, 0x0
    stw r0, 0x100(r30)
    lfs f0, 0x140(r30)
    stfs f0, 0x80(r30)
    lfs f0, 0x144(r30)
    stfs f0, 0x84(r30)
    lfs f0, 0x148(r30)
    stfs f0, 0x88(r30)
    bl fn_8001DBB8
    cmplwi r3, 0x0
    beq L_000078BC
    lwz r3, 0x100(r3)
    cmplwi r3, 0x0
    beq L_00007878
    lbz r0, 0x4(r3)
    cmplwi r0, 0x6
    bne L_00007878
    lis r3, lbl_11_rodata_7DC@ha
    lfs f31, lbl_11_rodata_7DC@l(r3)
    b L_00007880
    L_00007878:
    lis r3, lbl_11_rodata_7BC@ha
    lfs f31, lbl_11_rodata_7BC@l(r3)
    L_00007880:
    lwz r4, 0xc0(r30)
    addi r3, r1, 0xb0
    addi r5, r30, 0x40
    bl fn_11_41E04
    addi r3, r1, 0x120
    addi r4, r1, 0x140
    addi r5, r1, 0xb0
    bl fn_8015E8A8
    addi r3, r1, 0x120
    bl fn_8015ECE4
    fcmpo cr0, f1, f31
    bge L_000078BC
    mr r3, r30
    li r4, 0x0
    bl fn_8001F548
    L_000078BC:
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lwz r0, 0x4(r10)
    lfd f31, -0x10(r10)
    lwz r31, -0x14(r10)
    lwz r30, -0x18(r10)
    mtlr r0
    mr r1, r10
    blr
}
