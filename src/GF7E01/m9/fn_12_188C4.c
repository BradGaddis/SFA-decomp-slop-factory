#include "types.h"

extern M2C_UNK lbl_12_data_8D0;
extern M2C_UNK lbl_12_rodata_A58;
extern M2C_UNK lbl_12_rodata_A74;
extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_80385B08;
extern void fn_8001DA20(void);
extern void fn_800284DC(void);
extern void fn_8003CFD0(void);
extern void fn_8008C92C(void);
extern void fn_800FB880(void);
extern void fn_80106CA8(void);
extern void fn_80123F20(void);
extern void fn_801243BC(void);
extern void fn_8015D1C4(void);
extern void fn_8015D214(void);
extern void fn_8015D25C(void);
extern void fn_8015D840(void);
extern void fn_8015D974(void);
extern void fn_8015E050(void);
extern void fn_8015E8A8(void);
extern void fn_8015E904(void);
extern void fn_8015EA1C(void);
extern void fn_8015EAE8(void);
extern void fn_8015ECBC(void);
extern void fn_8015ECE4(void);

asm void fn_12_188C4(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0xb0
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stw r31, -0x14(r12)
    stw r30, -0x18(r12)
    mr r30, r3
    lis r4, lbl_12_data_8D0@ha
    lwz r3, 0x10(r3)
    addi r31, r4, lbl_12_data_8D0@l
    lwz r0, 0x160(r30)
    lwz r3, 0x0(r3)
    cmplw r3, r0
    beq L_00018920
    lis r3, lbl_802B2900@ha
    mr r4, r30
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    b L_00018BF8
    L_00018920:
    addi r3, r30, 0x1f8
    bl fn_801243BC
    lwz r3, 0x150(r30)
    bl fn_8015D214
    addi r3, r1, 0x70
    addi r4, r31, 0x30
    bl fn_8015EA1C
    addi r4, r1, 0x80
    li r3, 0x0
    bl fn_8001DA20
    addi r3, r1, 0x50
    bl fn_80106CA8
    lfs f1, 0x80(r1)
    addi r3, r1, 0x50
    lfs f0, 0x50(r1)
    mr r4, r3
    lfs f3, 0x84(r1)
    lfs f2, 0x54(r1)
    fadds f4, f1, f0
    lfs f1, 0x88(r1)
    lfs f0, 0x58(r1)
    fadds f2, f3, f2
    stfs f4, 0x80(r1)
    fadds f0, f1, f0
    stfs f2, 0x84(r1)
    stfs f0, 0x88(r1)
    bl fn_8015E904
    addi r3, r1, 0x60
    addi r4, r1, 0x80
    addi r5, r1, 0x70
    bl fn_8015E8A8
    addi r3, r1, 0x60
    bl fn_8015ECE4
    fmr f31, f1
    addi r3, r1, 0x60
    mr r4, r3
    bl fn_8015E904
    lwz r3, 0x150(r30)
    bl fn_8015D214
    bl fn_8015E050
    addi r3, r1, 0x60
    mr r4, r3
    bl fn_8015EAE8
    addi r3, r1, 0x30
    addi r4, r1, 0x60
    bl fn_80123F20
    li r3, 0x0
    lwz r4, 0x30(r1)
    stw r3, 0x34(r1)
    li r0, -0x50
    stw r3, 0x38(r1)
    lwz r5, 0x1a0(r30)
    lwz r3, 0x90(r30)
    subf r4, r5, r4
    cmpwi r4, -0x50
    blt L_00018A04
    mr r0, r4
    L_00018A04:
    cmpwi r0, 0x50
    ble L_00018A14
    li r0, 0x50
    b L_00018A24
    L_00018A14:
    cmpwi r4, -0x50
    li r0, -0x50
    blt L_00018A24
    mr r0, r4
    L_00018A24:
    add r3, r3, r0
    li r0, -0x7fff
    stw r3, 0x90(r30)
    lwz r3, 0x90(r30)
    cmpwi r3, -0x7fff
    blt L_00018A40
    mr r0, r3
    L_00018A40:
    cmpwi r0, 0x0
    ble L_00018A50
    li r0, 0x0
    b L_00018A60
    L_00018A50:
    cmpwi r3, -0x7fff
    li r0, -0x7fff
    blt L_00018A60
    mr r0, r3
    L_00018A60:
    stw r0, 0x90(r30)
    lfs f0, 0x70(r1)
    stfs f0, 0x80(r30)
    lfs f0, 0x74(r1)
    stfs f0, 0x84(r30)
    lfs f0, 0x78(r1)
    stfs f0, 0x88(r30)
    lwz r0, 0x90(r30)
    stw r0, 0x1a0(r30)
    lwz r0, 0x94(r30)
    stw r0, 0x1a4(r30)
    lwz r0, 0x98(r30)
    stw r0, 0x1a8(r30)
    bl fn_8015D1C4
    addi r3, r31, 0x30
    lfs f1, 0x30(r31)
    lfs f2, 0x4(r3)
    lfs f3, 0x8(r3)
    bl fn_8015D840
    lwz r4, 0x90(r30)
    addi r3, r1, 0x10
    lwz r0, 0x94(r30)
    stw r4, 0x10(r1)
    stw r0, 0x14(r1)
    lwz r0, 0x98(r30)
    stw r0, 0x18(r1)
    bl fn_800FB880
    addi r3, r30, 0x40
    bl fn_8015D25C
    lwz r3, 0x150(r30)
    bl fn_8015D214
    addi r3, r30, 0x40
    bl fn_8015D974
    addi r3, r30, 0x40
    bl fn_8015D25C
    lis r3, lbl_12_rodata_A58@ha
    lfs f1, 0x11c(r30)
    lfs f0, lbl_12_rodata_A58@l(r3)
    fcmpo cr0, f1, f0
    ble L_00018B10
    lis r3, lbl_80385B08@ha
    lfs f0, lbl_80385B08@l(r3)
    fsubs f0, f1, f0
    stfs f0, 0x11c(r30)
    L_00018B10:
    addi r3, r30, 0x40
    bl fn_8015D214
    addi r3, r1, 0x40
    addi r4, r31, 0x20
    bl fn_8015EAE8
    addi r3, r1, 0x40
    mr r4, r3
    bl fn_8015E904
    addi r3, r1, 0x40
    addi r4, r1, 0x50
    bl fn_8015ECBC
    lis r3, lbl_12_rodata_A58@ha
    lfs f2, lbl_12_rodata_A58@l(r3)
    fcmpo cr0, f1, f2
    bge L_00018BCC
    lis r3, lbl_12_rodata_A74@ha
    lfs f0, lbl_12_rodata_A74@l(r3)
    fcmpo cr0, f31, f0
    cror eq, lt, eq
    bne L_00018BCC
    lfs f0, 0x11c(r30)
    fcmpo cr0, f0, f2
    cror eq, lt, eq
    bne L_00018BCC
    addi r3, r30, 0x40
    bl fn_8015D214
    addi r3, r1, 0x20
    addi r4, r31, 0x8
    bl fn_8015EAE8
    lfs f1, 0x20(r1)
    mr r3, r30
    lfs f0, 0x70(r1)
    addi r4, r1, 0x20
    lfs f3, 0x24(r1)
    addi r5, r1, 0x40
    lfs f2, 0x74(r1)
    fadds f4, f1, f0
    lfs f1, 0x28(r1)
    li r6, 0x3e
    lfs f0, 0x78(r1)
    fadds f2, f3, f2
    stfs f4, 0x20(r1)
    fadds f0, f1, f0
    stfs f2, 0x24(r1)
    stfs f0, 0x28(r1)
    bl fn_800284DC
    stfs f1, 0x11c(r30)
    L_00018BCC:
    addi r3, r30, 0x80
    addi r4, r30, 0x1d0
    addi r5, r30, 0x1e8
    addi r6, r30, 0x1c0
    li r7, 0x0
    li r8, 0x6
    li r9, 0x0
    bl fn_8008C92C
    addi r4, r30, 0x1b0
    li r3, 0x0
    bl fn_8001DA20
    L_00018BF8:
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