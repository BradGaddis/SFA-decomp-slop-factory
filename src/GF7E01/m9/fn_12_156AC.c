#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 jumptable_12_data_848[];
extern u8 lbl_12_rodata_8E8[];
extern u8 lbl_12_rodata_8F0[];
extern u8 lbl_12_rodata_8F8[];
extern u8 lbl_12_rodata_93C[];
extern u8 lbl_12_rodata_944[];
extern u8 lbl_12_rodata_950[];
extern u8 lbl_12_rodata_968[];
extern u8 lbl_12_rodata_96C[];
extern u8 lbl_12_rodata_970[];
extern u8 lbl_12_rodata_974[];
extern u8 lbl_12_rodata_978[];
extern u8 lbl_12_rodata_97C[];
extern u8 lbl_12_rodata_980[];
extern u8 lbl_80223CE8[];
extern u8 lbl_802A2B50[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802B2900[];
extern void fn_12_1B894(void);
extern void fn_12_E7D4(void);
extern void fn_800131C4(void);
extern void fn_8001DA20(void);
extern void fn_8001DB04(void);
extern void fn_80026E48(void);
extern void fn_80028700(void);
extern void fn_800315D8(void);
extern void fn_8003CFD0(void);
extern void fn_8008C92C(void);
extern void fn_8009145C(void);
extern void fn_80094624(void);
extern void fn_80094A80(void);
extern void fn_80094AB0(void);
extern void fn_800CF3D0(void);
extern void fn_800D335C(void);
extern void fn_800F9780(void);
extern void fn_800F9B10(void);
extern void fn_800FA944(void);
extern void fn_800FB8C0(void);
extern void fn_80106FBC(void);
extern void fn_80112F24(void);
extern void fn_80121C0C(void);
extern void fn_80123F20(void);
extern void fn_80124060(void);
extern void fn_801243BC(void);
extern void fn_8015CD34(void);
extern void fn_8015CD98(void);
extern void fn_8015D1C4(void);
extern void fn_8015D840(void);
extern void fn_8015E874(void);
extern void fn_8015E8A8(void);
extern void fn_8015E904(void);
extern void fn_8015EAE8(void);
extern void fn_8015ECE4(void);

asm void fn_12_156AC(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x1e0
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stmw r24, -0x20(r12)
    mr r29, r3
    addi r3, r29, 0xe8
    bl fn_801243BC
    addi r3, r1, 0x130
    bl fn_80106FBC
    lbz r0, 0xfe(r29)
    cmpwi r0, 0x1
    beq L_00015704
    lfs f0, 0x130(r1)
    stfs f0, 0x1d0(r29)
    lfs f0, 0x134(r1)
    stfs f0, 0x1d4(r29)
    lfs f0, 0x138(r1)
    stfs f0, 0x1d8(r29)
    b L_000163F8
    L_00015704:
    addi r4, r1, 0x80
    li r3, 0x0
    bl fn_8001DA20
    addi r3, r29, 0x1f0
    addi r4, r1, 0x80
    addi r5, r29, 0x200
    bl fn_8015E8A8
    lfs f0, 0x80(r1)
    stfs f0, 0x200(r29)
    lfs f0, 0x84(r1)
    stfs f0, 0x204(r29)
    lfs f0, 0x88(r1)
    stfs f0, 0x208(r29)
    lwz r4, 0x2f0(r29)
    lwz r3, 0x154(r29)
    mulli r0, r4, 0x14
    cmpwi r4, 0x10d
    add r31, r3, r0
    beq L_00015784
    bge L_00015764
    cmpwi r4, 0x10b
    beq L_00015774
    bge L_0001577C
    b L_0001579C
    L_00015764:
    cmpwi r4, 0x10f
    beq L_00015794
    bge L_0001579C
    b L_0001578C
    L_00015774:
    li r30, 0x105
    b L_000157A0
    L_0001577C:
    li r30, 0x106
    b L_000157A0
    L_00015784:
    li r30, 0x107
    b L_000157A0
    L_0001578C:
    li r30, 0x108
    b L_000157A0
    L_00015794:
    li r30, 0x109
    b L_000157A0
    L_0001579C:
    lwz r30, 0x0(r31)
    L_000157A0:
    subi r0, r30, 0x100
    cmplwi r0, 0x8
    bgt L_00015DF4
    lis r3, jumptable_12_data_848@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_12_data_848@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r0, 0x304(r29)
    cmpwi r0, 0x0
    bne L_000157F4
    lis r3, lbl_12_rodata_93C@ha
    lfs f0, lbl_12_rodata_93C@l(r3)
    stfs f0, 0x2e4(r29)
    lha r0, 0x8(r31)
    cmpwi r0, 0x0
    bne L_000157F4
    lwz r3, 0x150(r29)
    lwz r4, 0xc(r31)
    bl fn_80094AB0
    L_000157F4:
    lwz r3, 0x304(r29)
    addi r0, r3, 0x1
    stw r0, 0x304(r29)
    lha r7, 0x6(r31)
    extsh. r0, r7
    beq L_00015880
    lwz r8, 0x304(r29)
    cmpw r8, r7
    blt L_00015870
    lha r0, 0x4(r31)
    lis r3, 0x4330
    lis r5, lbl_12_rodata_980@ha
    lis r6, lbl_12_rodata_944@ha
    subf r4, r7, r0
    subf r0, r7, r8
    xoris r4, r4, 0x8000
    stw r3, 0x1b0(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_12_rodata_980@l(r5)
    stw r4, 0x1b4(r1)
    lfs f1, lbl_12_rodata_944@l(r6)
    lfd f0, 0x1b0(r1)
    stw r0, 0x1bc(r1)
    fsubs f0, f0, f2
    stw r3, 0x1b8(r1)
    fdivs f1, f1, f0
    lfd f0, 0x1b8(r1)
    fsubs f0, f0, f2
    fmuls f0, f1, f0
    stfs f0, 0x2e4(r29)
    b L_000158D0
    L_00015870:
    lis r3, lbl_12_rodata_93C@ha
    lfs f0, lbl_12_rodata_93C@l(r3)
    stfs f0, 0x2e4(r29)
    b L_000158D0
    L_00015880:
    lha r0, 0x4(r31)
    lis r3, 0x4330
    lis r5, lbl_12_rodata_980@ha
    lis r6, lbl_12_rodata_944@ha
    xoris r4, r0, 0x8000
    lwz r0, 0x304(r29)
    stw r4, 0x1bc(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_12_rodata_980@l(r5)
    stw r3, 0x1b8(r1)
    lfs f1, lbl_12_rodata_944@l(r6)
    lfd f0, 0x1b8(r1)
    stw r0, 0x1b4(r1)
    fsubs f0, f0, f2
    stw r3, 0x1b0(r1)
    fdivs f1, f1, f0
    lfd f0, 0x1b0(r1)
    fsubs f0, f0, f2
    fmuls f0, f1, f0
    stfs f0, 0x2e4(r29)
    L_000158D0:
    lha r3, 0x8(r31)
    extsh. r0, r3
    beq L_00015928
    lwz r0, 0x304(r29)
    cmpw r0, r3
    bgt L_00015928
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    lis r4, lbl_12_rodata_980@ha
    stw r3, 0x1bc(r1)
    addi r3, r4, lbl_12_rodata_980@l
    stw r0, 0x1b8(r1)
    lis r4, lbl_12_rodata_944@ha
    lfd f1, 0x0(r3)
    lfd f0, 0x1b8(r1)
    lfs f2, lbl_12_rodata_944@l(r4)
    fsubs f0, f0, f1
    lwz r3, 0x150(r29)
    lwz r4, 0xc(r31)
    fdivs f1, f2, f0
    bl fn_80094A80
    b L_0001594C
    L_00015928:
    lha r3, 0xa(r31)
    extsh. r0, r3
    beq L_0001594C
    lwz r0, 0x304(r29)
    cmpw r0, r3
    bne L_0001594C
    lwz r3, 0x150(r29)
    lwz r4, 0x10(r31)
    bl fn_80094AB0
    L_0001594C:
    lwz r3, 0x304(r29)
    lha r0, 0x4(r31)
    cmpw r3, r0
    blt L_00015DF4
    li r0, 0x0
    lis r3, lbl_12_rodata_93C@ha
    stw r0, 0x304(r29)
    addi r4, r3, lbl_12_rodata_93C@l
    lis r3, lbl_12_rodata_980@ha
    lis r0, 0x4330
    lbz r5, 0x2e0(r29)
    lfs f0, 0x0(r4)
    addi r4, r5, 0x1
    lfd f2, lbl_12_rodata_980@l(r3)
    stb r4, 0x2e0(r29)
    stfs f0, 0x2e4(r29)
    lwz r3, 0x2f0(r29)
    stw r0, 0x1b8(r1)
    addi r0, r3, 0x1
    stw r0, 0x2f0(r29)
    lwz r0, 0x19c(r1)
    lfs f0, 0x1a0(r1)
    xoris r0, r0, 0x8000
    lwz r3, 0x2f0(r29)
    stw r0, 0x1bc(r1)
    lwz r0, 0x2f4(r29)
    lfd f1, 0x1b8(r1)
    cmplw r3, r0
    fsubs f1, f1, f2
    fadds f1, f1, f0
    blt L_000159D4
    li r0, 0x10b
    stw r0, 0x2f0(r29)
    b L_000159FC
    L_000159D4:
    lha r0, 0xde(r29)
    cmpwi r0, 0x12c
    bgt L_000159EC
    li r0, 0x10b
    stw r0, 0x2f0(r29)
    b L_000159FC
    L_000159EC:
    cmpwi r0, 0x258
    bgt L_000159FC
    li r0, 0x10d
    stw r0, 0x2f0(r29)
    L_000159FC:
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lbz r0, 0x13c(r3)
    cmplwi r0, 0x0
    bne L_00015A30
    lis r3, lbl_12_rodata_968@ha
    lfs f0, lbl_12_rodata_968@l(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00015DF4
    li r0, 0x10d
    stw r0, 0x2f0(r29)
    b L_00015DF4
    L_00015A30:
    cmplwi r0, 0xf
    bne L_00015DF4
    lis r3, lbl_12_rodata_96C@ha
    lfs f0, lbl_12_rodata_96C@l(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00015DF4
    li r0, 0x10d
    stw r0, 0x2f0(r29)
    b L_00015DF4
    lwz r0, 0x304(r29)
    cmpwi r0, 0x0
    bne L_00015A7C
    lha r0, 0x8(r31)
    cmpwi r0, 0x0
    bne L_00015A7C
    lwz r3, 0x150(r29)
    lwz r4, 0xc(r31)
    bl fn_80094AB0
    L_00015A7C:
    lwz r3, 0x304(r29)
    addi r0, r3, 0x1
    stw r0, 0x304(r29)
    lha r3, 0xa(r31)
    extsh. r0, r3
    beq L_00015AAC
    lwz r0, 0x304(r29)
    cmpw r0, r3
    bne L_00015AAC
    lwz r3, 0x150(r29)
    lwz r4, 0x10(r31)
    bl fn_80094AB0
    L_00015AAC:
    lwz r3, 0x304(r29)
    lha r0, 0x4(r31)
    cmpw r3, r0
    blt L_00015DF4
    li r3, 0x0
    lis r0, 0x4330
    stw r3, 0x304(r29)
    lis r3, lbl_12_rodata_980@ha
    lfd f2, lbl_12_rodata_980@l(r3)
    lwz r4, 0x2f0(r29)
    stw r0, 0x1b8(r1)
    addi r0, r4, 0x1
    stw r0, 0x2f0(r29)
    lwz r0, 0x19c(r1)
    lfs f0, 0x1a0(r1)
    xoris r0, r0, 0x8000
    lwz r3, 0x2f0(r29)
    stw r0, 0x1bc(r1)
    lwz r0, 0x2f4(r29)
    lfd f1, 0x1b8(r1)
    cmplw r3, r0
    fsubs f1, f1, f2
    fadds f1, f1, f0
    blt L_00015B18
    li r0, 0x10b
    stw r0, 0x2f0(r29)
    b L_00015B40
    L_00015B18:
    lha r0, 0xde(r29)
    cmpwi r0, 0x12c
    bgt L_00015B30
    li r0, 0x10b
    stw r0, 0x2f0(r29)
    b L_00015B40
    L_00015B30:
    cmpwi r0, 0x258
    bgt L_00015B40
    li r0, 0x10d
    stw r0, 0x2f0(r29)
    L_00015B40:
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lbz r0, 0x13c(r3)
    cmplwi r0, 0x0
    bne L_00015B74
    lis r3, lbl_12_rodata_968@ha
    lfs f0, lbl_12_rodata_968@l(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00015DF4
    li r0, 0x10d
    stw r0, 0x2f0(r29)
    b L_00015DF4
    L_00015B74:
    cmplwi r0, 0xf
    bne L_00015DF4
    lis r3, lbl_12_rodata_96C@ha
    lfs f0, lbl_12_rodata_96C@l(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00015DF4
    li r0, 0x10d
    stw r0, 0x2f0(r29)
    b L_00015DF4
    lwz r0, 0x304(r29)
    cmpwi r0, 0x0
    bne L_00015BCC
    lha r0, 0x8(r31)
    cmpwi r0, 0x0
    bne L_00015BCC
    lha r0, 0xa(r31)
    cmpwi r0, 0x0
    bne L_00015BCC
    lwz r3, 0x150(r29)
    lwz r4, 0xc(r31)
    bl fn_80094AB0
    L_00015BCC:
    lwz r3, 0x304(r29)
    addi r0, r3, 0x1
    stw r0, 0x304(r29)
    lwz r3, 0x304(r29)
    lha r0, 0x4(r31)
    cmpw r3, r0
    blt L_00015DF4
    li r3, 0x0
    lis r0, 0x4330
    stw r3, 0x304(r29)
    lis r3, lbl_12_rodata_980@ha
    lfd f2, lbl_12_rodata_980@l(r3)
    lwz r4, 0x2f0(r29)
    stw r0, 0x1b8(r1)
    addi r0, r4, 0x1
    stw r0, 0x2f0(r29)
    lwz r0, 0x19c(r1)
    lfs f0, 0x1a0(r1)
    xoris r0, r0, 0x8000
    lwz r3, 0x2f0(r29)
    stw r0, 0x1bc(r1)
    lwz r0, 0x2f4(r29)
    lfd f1, 0x1b8(r1)
    cmplw r3, r0
    fsubs f1, f1, f2
    fadds f1, f1, f0
    blt L_00015C44
    li r0, 0x10b
    stw r0, 0x2f0(r29)
    b L_00015C6C
    L_00015C44:
    lha r0, 0xde(r29)
    cmpwi r0, 0x12c
    bgt L_00015C5C
    li r0, 0x10b
    stw r0, 0x2f0(r29)
    b L_00015C6C
    L_00015C5C:
    cmpwi r0, 0x258
    bgt L_00015C6C
    li r0, 0x10d
    stw r0, 0x2f0(r29)
    L_00015C6C:
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    lbz r0, 0x13c(r3)
    cmplwi r0, 0x0
    bne L_00015CA0
    lis r3, lbl_12_rodata_968@ha
    lfs f0, lbl_12_rodata_968@l(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00015DF4
    li r0, 0x10d
    stw r0, 0x2f0(r29)
    b L_00015DF4
    L_00015CA0:
    cmplwi r0, 0xf
    bne L_00015DF4
    lis r3, lbl_12_rodata_96C@ha
    lfs f0, lbl_12_rodata_96C@l(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00015DF4
    li r0, 0x10d
    stw r0, 0x2f0(r29)
    b L_00015DF4
    lwz r0, 0x304(r29)
    cmpwi r0, 0x0
    bne L_00015CEC
    lwz r0, 0x308(r29)
    li r4, 0x5
    ori r0, r0, 0x1
    stw r0, 0x308(r29)
    lwz r3, 0x150(r29)
    bl fn_80094AB0
    L_00015CEC:
    lwz r3, 0x304(r29)
    addi r0, r3, 0x1
    stw r0, 0x304(r29)
    lwz r0, 0x304(r29)
    cmpwi r0, 0x30
    blt L_00015DF4
    lis r4, lbl_12_rodata_970@ha
    addi r3, r29, 0x1b0
    addi r5, r4, lbl_12_rodata_970@l
    addi r4, r29, 0x80
    lfs f1, 0x0(r5)
    addi r5, r1, 0x80
    addi r6, r29, 0x1f0
    fmr f2, f1
    bl fn_800F9780
    lwz r3, 0x150(r29)
    li r4, 0x6
    bl fn_80094AB0
    li r3, 0x10c
    li r0, 0x0
    stw r3, 0x2f0(r29)
    stw r0, 0x304(r29)
    b L_00015DF4
    lwz r0, 0x304(r29)
    cmpwi r0, 0x0
    bne L_00015D6C
    lwz r0, 0x308(r29)
    li r4, 0x3
    ori r0, r0, 0x1
    stw r0, 0x308(r29)
    lwz r3, 0x150(r29)
    bl fn_80094AB0
    L_00015D6C:
    lwz r3, 0x304(r29)
    addi r0, r3, 0x1
    stw r0, 0x304(r29)
    lwz r0, 0x304(r29)
    cmpwi r0, 0x54
    blt L_00015DF4
    lis r4, lbl_12_rodata_970@ha
    addi r3, r29, 0x1b0
    addi r5, r4, lbl_12_rodata_970@l
    addi r4, r29, 0x80
    lfs f1, 0x0(r5)
    addi r5, r1, 0x80
    addi r6, r29, 0x1f0
    fmr f2, f1
    bl fn_800F9780
    lwz r3, 0x150(r29)
    li r4, 0x4
    bl fn_80094AB0
    li r3, 0x10e
    li r0, 0x0
    stw r3, 0x2f0(r29)
    stw r0, 0x304(r29)
    b L_00015DF4
    lwz r3, 0x304(r29)
    addi r0, r3, 0x1
    stw r0, 0x304(r29)
    lwz r0, 0x304(r29)
    cmpwi r0, 0xf0
    blt L_00015DF4
    lis r3, lbl_802B2900@ha
    mr r4, r29
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    b L_0001653C
    L_00015DF4:
    lis r3, lbl_80223CE8@ha
    lwz r5, 0x30c(r29)
    addi r4, r3, lbl_80223CE8@l
    mr r3, r29
    lfs f1, 0xe18(r4)
    addi r4, r29, 0x80
    bl fn_80124060
    cmpwi r30, 0x108
    beq L_00015F78
    bge L_00015E28
    cmpwi r30, 0x106
    beq L_00015F78
    b L_00015EDC
    L_00015E28:
    cmpwi r30, 0x10a
    bge L_00015EDC
    lis r3, lbl_12_rodata_944@ha
    lis r4, lbl_802A2B50@ha
    addi r5, r3, lbl_12_rodata_944@l
    lfs f1, 0x0(r5)
    addi r3, r29, 0x190
    addi r4, r4, lbl_802A2B50@l
    li r5, 0x44c
    bl fn_800315D8
    lis r3, lbl_12_rodata_93C@ha
    lfs f0, 0x194(r29)
    lfs f1, lbl_12_rodata_93C@l(r3)
    fcmpu cr0, f1, f0
    bne L_00015E88
    lfs f0, 0x130(r1)
    li r0, 0x1
    stfs f0, 0x1d0(r29)
    lfs f0, 0x134(r1)
    stfs f0, 0x1d4(r29)
    lfs f0, 0x138(r1)
    stfs f0, 0x1d8(r29)
    stw r0, 0x2f0(r29)
    stb r0, 0x2e0(r29)
    L_00015E88:
    lfs f0, 0x190(r29)
    addi r3, r1, 0x70
    mr r4, r3
    addi r5, r29, 0x120
    stfs f0, 0x70(r1)
    lfs f0, 0x194(r29)
    stfs f0, 0x74(r1)
    lfs f0, 0x198(r29)
    stfs f0, 0x78(r1)
    bl fn_800131C4
    lfs f0, 0x70(r1)
    addi r3, r29, 0x80
    addi r4, r29, 0x1a0
    addi r5, r29, 0x190
    stfs f0, 0x190(r29)
    lfs f0, 0x74(r1)
    stfs f0, 0x194(r29)
    lfs f0, 0x78(r1)
    stfs f0, 0x198(r29)
    bl fn_8015E874
    b L_00015F88
    L_00015EDC:
    lbz r0, 0x2e0(r29)
    addi r3, r1, 0xa0
    lwz r4, 0x2e8(r29)
    mulli r0, r0, 0x44
    lfs f1, 0x2e4(r29)
    add r4, r4, r0
    addi r5, r4, 0xc
    addi r6, r4, 0x18
    addi r7, r4, 0x24
    bl fn_800FA944
    lfs f2, 0xa0(r1)
    addi r3, r1, 0x70
    lfs f1, 0xa4(r1)
    mr r4, r3
    lfs f0, 0xa8(r1)
    addi r5, r29, 0x120
    stfs f2, 0x70(r1)
    stfs f1, 0x74(r1)
    stfs f0, 0x78(r1)
    bl fn_800131C4
    lfs f2, 0x70(r1)
    addi r3, r29, 0x80
    lfs f1, 0x74(r1)
    addi r4, r29, 0x1a0
    lfs f0, 0x78(r1)
    addi r5, r1, 0xa0
    stfs f2, 0xa0(r1)
    stfs f1, 0xa4(r1)
    stfs f0, 0xa8(r1)
    bl fn_8015E874
    addi r3, r29, 0x1e0
    addi r4, r1, 0x130
    addi r5, r29, 0x1d0
    bl fn_8015E8A8
    addi r3, r29, 0x80
    addi r5, r29, 0x1e0
    mr r4, r3
    bl fn_8015E874
    b L_00015F88
    L_00015F78:
    addi r3, r29, 0x80
    addi r5, r29, 0x1b0
    mr r4, r3
    bl fn_8015E874
    L_00015F88:
    addi r4, r1, 0x80
    li r3, 0x0
    bl fn_8001DA20
    cmpwi r30, 0x107
    beq L_00015FB8
    bge L_00015FAC
    cmpwi r30, 0x106
    bge L_00015FF4
    b L_00015FB8
    L_00015FAC:
    cmpwi r30, 0x109
    bge L_00015FB8
    b L_00015FF4
    L_00015FB8:
    addi r3, r1, 0x90
    addi r4, r1, 0x80
    addi r5, r29, 0x80
    bl fn_8015E8A8
    addi r3, r1, 0x90
    bl fn_8015ECE4
    addi r3, r1, 0x90
    mr r4, r3
    bl fn_8015E904
    addi r3, r29, 0x90
    addi r4, r1, 0x90
    bl fn_80123F20
    lwz r0, 0x90(r29)
    mulli r0, r0, -0x1
    stw r0, 0x90(r29)
    L_00015FF4:
    cmpwi r30, 0x103
    beq L_000163CC
    bge L_0001600C
    cmpwi r30, 0x102
    bge L_00016018
    b L_000163CC
    L_0001600C:
    cmpwi r30, 0x105
    bge L_000163CC
    b L_0001625C
    L_00016018:
    lis r4, lbl_12_rodata_8E8@ha
    lis r3, lbl_12_rodata_8F0@ha
    addi r5, r4, lbl_12_rodata_8E8@l
    lwz r7, 0x304(r29)
    addi r4, r3, lbl_12_rodata_8F0@l
    lwz r6, 0x0(r5)
    lwz r5, 0x4(r5)
    lwz r3, 0x0(r4)
    cmpw r6, r7
    lwz r0, 0x4(r4)
    stw r6, 0x28(r1)
    stw r5, 0x2c(r1)
    stw r3, 0x20(r1)
    stw r0, 0x24(r1)
    bne L_000160A0
    lwz r4, 0x150(r29)
    addi r3, r29, 0x2d0
    addi r5, r29, 0x40
    li r6, 0xd
    bl fn_800F9B10
    lis r3, lbl_12_rodata_974@ha
    lwz r6, 0x284(r29)
    lfs f1, lbl_12_rodata_974@l(r3)
    mr r5, r29
    addi r3, r1, 0x18
    addi r4, r29, 0x29c
    addi r7, r29, 0x2d0
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    li r0, 0x1
    stb r0, 0x2dc(r29)
    b L_000160F0
    L_000160A0:
    cmpw r5, r7
    bne L_000160F0
    lwz r4, 0x150(r29)
    addi r3, r29, 0x2d0
    addi r5, r29, 0x40
    li r6, 0xc
    bl fn_800F9B10
    lis r3, lbl_12_rodata_974@ha
    lwz r6, 0x284(r29)
    lfs f1, lbl_12_rodata_974@l(r3)
    mr r5, r29
    addi r3, r1, 0x10
    addi r4, r29, 0x29c
    addi r7, r29, 0x2d0
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    li r0, 0x2
    stb r0, 0x2dc(r29)
    L_000160F0:
    lwz r0, 0x20(r1)
    lwz r3, 0x304(r29)
    cmpw r0, r3
    bne L_000161A8
    lis r4, lbl_12_rodata_944@ha
    lis r3, lbl_12_rodata_93C@ha
    addi r5, r4, lbl_12_rodata_944@l
    lfs f2, lbl_12_rodata_93C@l(r3)
    lfs f1, 0x0(r5)
    addi r4, r29, 0x80
    li r3, 0x42
    li r5, 0x0
    li r6, 0x0
    bl fn_8009145C
    lwz r4, 0x150(r29)
    addi r3, r1, 0x60
    addi r5, r29, 0x40
    li r6, 0xd
    bl fn_800F9B10
    li r3, 0x0
    bl fn_8001DB04
    mr. r7, r3
    beq L_00016168
    lwz r6, 0x20c(r29)
    mr r3, r29
    addi r4, r1, 0x60
    addi r5, r1, 0x90
    bl fn_80026E48
    stfs f1, 0x11c(r29)
    b L_00016180
    L_00016168:
    lwz r6, 0x20c(r29)
    mr r3, r29
    addi r4, r1, 0x60
    addi r5, r1, 0x90
    bl fn_80028700
    stfs f1, 0x11c(r29)
    L_00016180:
    lis r3, lbl_12_rodata_944@ha
    lwz r4, 0x20c(r29)
    addi r5, r3, lbl_12_rodata_944@l
    mr r3, r29
    lfs f1, 0x0(r5)
    addi r6, r1, 0x60
    li r5, 0x0
    li r7, 0x1
    bl fn_800CF3D0
    b L_000163CC
    L_000161A8:
    lwz r0, 0x24(r1)
    cmpw r0, r3
    bne L_000163CC
    lis r4, lbl_12_rodata_944@ha
    lis r3, lbl_12_rodata_93C@ha
    addi r5, r4, lbl_12_rodata_944@l
    lfs f2, lbl_12_rodata_93C@l(r3)
    lfs f1, 0x0(r5)
    addi r4, r29, 0x80
    li r3, 0x42
    li r5, 0x0
    li r6, 0x0
    bl fn_8009145C
    lwz r4, 0x150(r29)
    addi r3, r1, 0x60
    addi r5, r29, 0x40
    li r6, 0xc
    bl fn_800F9B10
    li r3, 0x0
    bl fn_8001DB04
    mr. r7, r3
    beq L_0001621C
    lwz r6, 0x20c(r29)
    mr r3, r29
    addi r4, r1, 0x60
    addi r5, r1, 0x90
    bl fn_80026E48
    stfs f1, 0x11c(r29)
    b L_00016234
    L_0001621C:
    lwz r6, 0x20c(r29)
    mr r3, r29
    addi r4, r1, 0x60
    addi r5, r1, 0x90
    bl fn_80028700
    stfs f1, 0x11c(r29)
    L_00016234:
    lis r3, lbl_12_rodata_944@ha
    lwz r4, 0x20c(r29)
    addi r5, r3, lbl_12_rodata_944@l
    mr r3, r29
    lfs f1, 0x0(r5)
    addi r6, r1, 0x60
    li r5, 0x0
    li r7, 0x1
    bl fn_800CF3D0
    b L_000163CC
    L_0001625C:
    lis r3, lbl_12_rodata_8F8@ha
    addi r24, r3, lbl_12_rodata_8F8@l
    lwz r25, 0x0(r24)
    lwz r26, 0x4(r24)
    lwz r28, 0x8(r24)
    lwz r27, 0xc(r24)
    lwz r12, 0x10(r24)
    lwz r11, 0x14(r24)
    lwz r10, 0x18(r24)
    lwz r9, 0x1c(r24)
    lwz r8, 0x20(r24)
    lwz r7, 0x24(r24)
    lwz r6, 0x28(r24)
    lwz r5, 0x2c(r24)
    lwz r4, 0x30(r24)
    lwz r3, 0x34(r24)
    lwz r0, 0x38(r24)
    stw r25, 0xf0(r1)
    stw r26, 0xf4(r1)
    stw r28, 0xf8(r1)
    stw r27, 0xfc(r1)
    stw r12, 0x100(r1)
    stw r11, 0x104(r1)
    stw r10, 0x108(r1)
    stw r9, 0x10c(r1)
    stw r8, 0x110(r1)
    stw r7, 0x114(r1)
    stw r6, 0x118(r1)
    stw r5, 0x11c(r1)
    stw r4, 0x120(r1)
    stw r3, 0x124(r1)
    stw r0, 0x128(r1)
    lha r3, 0xa(r31)
    lwz r4, 0x304(r29)
    addi r0, r3, 0x1e
    cmpw r4, r0
    bne L_000163CC
    bl fn_8015D1C4
    lfs f1, 0x80(r29)
    lfs f2, 0x84(r29)
    lfs f3, 0x88(r29)
    bl fn_8015D840
    lwz r4, 0x90(r29)
    addi r3, r1, 0x30
    lwz r0, 0x94(r29)
    stw r4, 0x30(r1)
    stw r0, 0x34(r1)
    lwz r0, 0x98(r29)
    stw r0, 0x38(r1)
    bl fn_800FB8C0
    lis r4, lbl_12_rodata_944@ha
    lis r3, lbl_12_rodata_93C@ha
    addi r5, r4, lbl_12_rodata_944@l
    lfs f2, lbl_12_rodata_93C@l(r3)
    lfs f1, 0x0(r5)
    addi r4, r29, 0x80
    li r3, 0x43
    li r5, 0x0
    li r6, 0x0
    bl fn_8009145C
    lis r3, lbl_802A2B60@ha
    li r27, 0x5
    addi r3, r3, lbl_802A2B60@l
    lbz r0, 0x13c(r3)
    cmplwi r0, 0x0
    bne L_00016368
    li r27, 0x3
    L_00016368:
    lis r4, lbl_12_rodata_978@ha
    lis r3, lbl_12_rodata_944@ha
    addi r24, r1, 0xf0
    li r25, 0x0
    addi r28, r4, lbl_12_rodata_978@l
    addi r31, r3, lbl_12_rodata_944@l
    b L_000163C4
    L_00016384:
    bl fn_8015CD34
    mr r4, r24
    addi r3, r1, 0x50
    bl fn_8015EAE8
    lfs f1, 0x0(r28)
    mr r3, r29
    lfs f2, 0x0(r31)
    addi r4, r29, 0x308
    addi r5, r29, 0x80
    addi r6, r29, 0x90
    addi r7, r1, 0x50
    addi r8, r1, 0x90
    bl fn_12_1B894
    bl fn_8015CD98
    addi r24, r24, 0xc
    addi r25, r25, 0x1
    L_000163C4:
    cmpw r25, r27
    blt L_00016384
    L_000163CC:
    cmpwi r30, 0x102
    bne L_000163E8
    lis r4, lbl_12_rodata_97C@ha
    lwz r3, 0x150(r29)
    lfs f1, lbl_12_rodata_97C@l(r4)
    bl fn_80094624
    b L_000163F8
    L_000163E8:
    lis r4, lbl_12_rodata_944@ha
    lwz r3, 0x150(r29)
    lfs f1, lbl_12_rodata_944@l(r4)
    bl fn_80094624
    L_000163F8:
    addi r3, r29, 0x80
    addi r4, r29, 0x260
    addi r5, r29, 0x278
    addi r6, r29, 0x250
    li r7, 0x0
    li r8, 0x6
    li r9, 0x0
    bl fn_8008C92C
    lhz r3, 0x100(r29)
    rlwinm. r0, r3, 0, 17, 17
    beq L_00016524
    rlwinm. r0, r3, 0, 18, 18
    beq L_00016510
    lwz r7, 0x80(r29)
    lis r3, lbl_12_rodata_950@ha
    lwz r0, 0x84(r29)
    addi r4, r1, 0x40
    lfs f0, lbl_12_rodata_950@l(r3)
    addi r6, r29, 0x1f0
    stw r0, 0x44(r1)
    li r5, 0x1e
    lfs f1, 0x44(r1)
    stw r7, 0x40(r1)
    fadds f0, f1, f0
    lwz r0, 0x88(r29)
    stw r0, 0x48(r1)
    stfs f0, 0x44(r1)
    lwz r3, 0x10(r29)
    bl fn_80112F24
    lis r4, lbl_12_rodata_944@ha
    lis r3, lbl_12_rodata_93C@ha
    addi r5, r4, lbl_12_rodata_944@l
    lfs f2, lbl_12_rodata_93C@l(r3)
    lfs f1, 0x0(r5)
    addi r4, r29, 0x80
    li r3, 0x39
    li r5, 0x0
    li r6, 0x0
    bl fn_8009145C
    addi r3, r29, 0x80
    addi r4, r29, 0x1f0
    li r5, 0x0
    bl fn_80121C0C
    lhz r0, 0x100(r29)
    rlwinm r0, r0, 0, 19, 17
    sth r0, 0x100(r29)
    lhz r0, 0x8(r29)
    cmplwi r0, 0x0
    bne L_00016524
    lis r3, lbl_12_rodata_93C@ha
    li r4, 0x0
    lfs f0, lbl_12_rodata_93C@l(r3)
    li r3, 0x3
    lwz r0, 0x19c(r1)
    stw r4, 0xd0(r1)
    stfs f0, 0xc0(r1)
    stfs f0, 0xc4(r1)
    stfs f0, 0xc8(r1)
    stw r4, 0xd4(r1)
    stw r4, 0xd8(r1)
    sth r0, 0xdc(r1)
    lwz r0, 0xa8(r29)
    cmpwi r0, 0x5e8
    bne L_000164FC
    li r3, 0x1
    L_000164FC:
    sth r3, 0xbc(r1)
    addi r4, r1, 0xb0
    lwz r3, 0x10(r29)
    bl fn_12_E7D4
    b L_00016524
    L_00016510:
    lis r3, lbl_802B2900@ha
    mr r4, r29
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    b L_0001653C
    L_00016524:
    lfs f0, 0x80(r29)
    stfs f0, 0x160(r29)
    lfs f0, 0x84(r29)
    stfs f0, 0x164(r29)
    lfs f0, 0x88(r29)
    stfs f0, 0x168(r29)
    L_0001653C:
    lwz r10, 0x0(r1)
    lmw r24, -0x20(r10)
    lwz r0, 0x4(r10)
    mtlr r0
    mr r1, r10
    blr
}
