#include "types.h"

extern M2C_UNK lbl_11_rodata_DA0;
extern M2C_UNK lbl_11_rodata_DAC;
extern M2C_UNK lbl_11_rodata_DB8;
extern M2C_UNK lbl_11_rodata_DC8;
extern M2C_UNK lbl_11_rodata_E88;
extern M2C_UNK lbl_11_rodata_E90;
extern M2C_UNK lbl_11_rodata_E98;
extern M2C_UNK lbl_11_rodata_EA4;
extern M2C_UNK lbl_11_rodata_EA8;
extern M2C_UNK lbl_11_rodata_EB0;
extern M2C_UNK lbl_11_rodata_EB4;
extern M2C_UNK lbl_11_rodata_EB8;
extern M2C_UNK lbl_11_rodata_EC0;
extern M2C_UNK lbl_11_rodata_EC4;
extern M2C_UNK lbl_11_rodata_EC8;
extern M2C_UNK lbl_11_rodata_ECC;
extern M2C_UNK lbl_11_rodata_ED0;
extern M2C_UNK lbl_11_rodata_ED4;
extern M2C_UNK lbl_11_rodata_ED8;
extern M2C_UNK lbl_11_rodata_EDC;
extern M2C_UNK lbl_11_rodata_EE0;
extern void fn_11_42A34(void);
extern void fn_800911D4(void);
extern void fn_800D1834(void);
extern void fn_800D2718(void);
extern void fn_800D2828(void);
extern void fn_800D2A50(void);
extern void fn_800D32DC(void);
extern void fn_800D335C(void);
extern void fn_800EF830(void);
extern void fn_800EFAA0(void);
extern void fn_800EFBD0(void);
extern void fn_8015D214(void);
extern void fn_8015D25C(void);
extern void fn_8015D2A4(void);
extern void fn_8015E8DC(void);
extern void fn_8015EAE8(void);
extern void fn_801F9500(void);

asm void fn_11_185F4(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x2b0
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stfd f30, -0x20(r12)
    psq_st f30, -0x18(r12), 0, 0
    stfd f29, -0x30(r12)
    psq_st f29, -0x28(r12), 0, 0
    stfd f28, -0x40(r12)
    psq_st f28, -0x38(r12), 0, 0
    stfd f27, -0x50(r12)
    psq_st f27, -0x48(r12), 0, 0
    stfd f26, -0x60(r12)
    psq_st f26, -0x58(r12), 0, 0
    stfd f25, -0x70(r12)
    psq_st f25, -0x68(r12), 0, 0
    stfd f24, -0x80(r12)
    psq_st f24, -0x78(r12), 0, 0
    stfd f23, -0x90(r12)
    psq_st f23, -0x88(r12), 0, 0
    stfd f22, -0xa0(r12)
    psq_st f22, -0x98(r12), 0, 0
    stfd f21, -0xb0(r12)
    psq_st f21, -0xa8(r12), 0, 0
    stmw r24, -0xd0(r12)
    mr r27, r3
    mr r24, r4
    mr r28, r27
    mr r26, r5
    lwz r0, 0x348(r27)
    mr r25, r6
    cmpwi r0, -0x1
    bne L_000186B0
    lis r4, lbl_11_rodata_E90@ha
    lis r3, lbl_11_rodata_E98@ha
    lfs f1, lbl_11_rodata_E90@l(r4)
    mr r6, r28
    lfs f2, lbl_11_rodata_E98@l(r3)
    addi r4, r28, 0x80
    li r3, 0x28
    li r5, 0x0
    bl fn_800911D4
    stw r3, 0x348(r28)
    L_000186B0:
    lis r4, lbl_11_rodata_EB4@ha
    mr r3, r26
    lfs f0, lbl_11_rodata_EB4@l(r4)
    stfs f0, 0x34c(r28)
    bl fn_8015D214
    lis r4, lbl_11_rodata_DA0@ha
    addi r3, r1, 0xb0
    addi r7, r4, lbl_11_rodata_DA0@l
    addi r4, r1, 0x80
    lwz r6, 0x0(r7)
    lwz r5, 0x4(r7)
    lwz r0, 0x8(r7)
    stw r6, 0x80(r1)
    stw r5, 0x84(r1)
    stw r0, 0x88(r1)
    bl fn_8015EAE8
    lis r4, lbl_11_rodata_EC0@ha
    addi r3, r1, 0xa0
    addi r5, r4, lbl_11_rodata_EC0@l
    addi r4, r1, 0xb0
    lfs f1, 0x0(r5)
    bl fn_8015E8DC
    lfs f1, 0xa0(r1)
    lis r3, lbl_11_rodata_E90@ha
    lfs f0, 0x0(r24)
    addi r4, r3, lbl_11_rodata_E90@l
    lfs f3, 0xa4(r1)
    mr r3, r27
    fadds f0, f1, f0
    lfs f2, 0xa8(r1)
    lfs f1, 0x0(r4)
    mr r6, r25
    addi r4, r1, 0xa0
    addi r5, r1, 0xb0
    stfs f0, 0xa0(r1)
    lfs f0, 0x4(r24)
    fadds f0, f3, f0
    stfs f0, 0xa4(r1)
    lfs f0, 0x8(r24)
    fadds f0, f2, f0
    stfs f0, 0xa8(r1)
    bl fn_11_42A34
    lwz r0, 0x50(r26)
    lis r3, lbl_11_rodata_EA4@ha
    addi r4, r3, lbl_11_rodata_EA4@l
    addi r7, r1, 0xa0
    sth r0, 0x6c(r1)
    addi r3, r1, 0x54
    lfs f1, 0x0(r4)
    addi r4, r28, 0x350
    lwz r0, 0x54(r26)
    addi r8, r1, 0x6c
    li r5, 0x0
    li r9, 0x2
    sth r0, 0x6e(r1)
    extsh r6, r0
    addi r0, r6, 0x4000
    li r10, 0x1
    lwz r11, 0x58(r26)
    li r6, 0x91
    sth r11, 0x70(r1)
    sth r0, 0x6e(r1)
    bl fn_800D335C
    lis r3, lbl_11_rodata_EA4@ha
    lwz r6, 0x350(r28)
    lwz r0, 0x354(r28)
    addi r5, r3, lbl_11_rodata_EA4@l
    lis r4, lbl_11_rodata_E90@ha
    lfs f2, 0x0(r5)
    lfs f1, lbl_11_rodata_E90@l(r4)
    addi r3, r1, 0x4c
    stw r6, 0x4c(r1)
    li r4, 0x0
    stw r0, 0x50(r1)
    bl fn_800D32DC
    lis r4, lbl_11_rodata_DAC@ha
    addi r3, r1, 0xb0
    addi r7, r4, lbl_11_rodata_DAC@l
    addi r4, r1, 0x74
    lwz r6, 0x0(r7)
    lwz r5, 0x4(r7)
    lwz r0, 0x8(r7)
    stw r6, 0x74(r1)
    stw r5, 0x78(r1)
    stw r0, 0x7c(r1)
    bl fn_8015EAE8
    lis r4, lbl_11_rodata_EC0@ha
    addi r3, r1, 0xa0
    addi r5, r4, lbl_11_rodata_EC0@l
    addi r4, r1, 0xb0
    lfs f1, 0x0(r5)
    bl fn_8015E8DC
    lfs f1, 0xa0(r1)
    lis r3, lbl_11_rodata_E90@ha
    lfs f0, 0x0(r24)
    addi r4, r3, lbl_11_rodata_E90@l
    lfs f3, 0xa4(r1)
    mr r3, r27
    fadds f0, f1, f0
    lfs f2, 0xa8(r1)
    lfs f1, 0x0(r4)
    mr r6, r25
    addi r4, r1, 0xa0
    addi r5, r1, 0xb0
    stfs f0, 0xa0(r1)
    lfs f0, 0x4(r24)
    fadds f0, f3, f0
    stfs f0, 0xa4(r1)
    lfs f0, 0x8(r24)
    fadds f0, f2, f0
    stfs f0, 0xa8(r1)
    bl fn_11_42A34
    lha r5, 0x6e(r1)
    lis r3, lbl_11_rodata_EA4@ha
    addi r4, r3, lbl_11_rodata_EA4@l
    addi r3, r1, 0x44
    addis r5, r5, 0x1
    lfs f1, 0x0(r4)
    addi r0, r5, -0x8000
    addi r4, r28, 0x358
    sth r0, 0x6e(r1)
    addi r7, r1, 0xa0
    addi r8, r1, 0x6c
    li r5, 0x0
    li r6, 0x91
    li r9, 0x2
    li r10, 0x1
    bl fn_800D335C
    lis r3, lbl_11_rodata_EA4@ha
    lwz r6, 0x358(r28)
    lwz r0, 0x35c(r28)
    addi r5, r3, lbl_11_rodata_EA4@l
    lis r4, lbl_11_rodata_E90@ha
    lfs f2, 0x0(r5)
    lfs f1, lbl_11_rodata_E90@l(r4)
    addi r3, r1, 0x3c
    stw r6, 0x3c(r1)
    li r4, 0x0
    stw r0, 0x40(r1)
    bl fn_800D32DC
    lis r4, lbl_11_rodata_DB8@ha
    lis r3, lbl_11_rodata_DC8@ha
    addi r9, r4, lbl_11_rodata_DB8@l
    li r0, 0x18
    lwz r8, 0x0(r9)
    addi r3, r3, lbl_11_rodata_DC8@l
    lwz r7, 0x4(r9)
    addi r5, r1, 0xfc
    lwz r6, 0x8(r9)
    subi r4, r3, 0x4
    lwz r3, 0xc(r9)
    stw r8, 0x8c(r1)
    stw r7, 0x90(r1)
    stw r6, 0x94(r1)
    stw r3, 0x98(r1)
    mtctr r0
    L_00018920:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r5)
    stwu r0, 0x8(r5)
    bdnz L_00018920
    li r3, 0x0
    stw r3, 0x64(r1)
    b L_00018944
    b L_00018948
    L_00018944:
    li r0, -0x1
    L_00018948:
    stw r0, 0x68(r1)
    mr r3, r26
    bl fn_8015D214
    lis r10, lbl_11_rodata_EB8@ha
    lis r9, lbl_11_rodata_EC8@ha
    lis r8, lbl_11_rodata_ECC@ha
    lis r7, lbl_11_rodata_EC4@ha
    lis r6, lbl_11_rodata_ED0@ha
    lis r5, lbl_11_rodata_ED8@ha
    lis r4, lbl_11_rodata_ED4@ha
    lis r3, lbl_11_rodata_EDC@ha
    addi r12, r10, lbl_11_rodata_EB8@l
    addi r11, r9, lbl_11_rodata_EC8@l
    addi r10, r8, lbl_11_rodata_ECC@l
    addi r9, r7, lbl_11_rodata_EC4@l
    addi r8, r6, lbl_11_rodata_ED0@l
    addi r7, r5, lbl_11_rodata_ED8@l
    addi r6, r4, lbl_11_rodata_ED4@l
    addi r5, r3, lbl_11_rodata_EDC@l
    lis r3, lbl_11_rodata_E90@ha
    lis r4, lbl_11_rodata_E88@ha
    lfd f24, 0x0(r12)
    addi r31, r3, lbl_11_rodata_E90@l
    lfs f25, 0x0(r11)
    addi r30, r4, lbl_11_rodata_E88@l
    lfs f26, 0x0(r10)
    li r27, 0x0
    lfs f27, 0x0(r9)
    lis r29, 0x4330
    lfs f28, 0x0(r8)
    lfs f29, 0x0(r7)
    lfs f30, 0x0(r6)
    lfs f31, 0x0(r5)
    L_000189CC:
    bl fn_801F9500
    xoris r0, r3, 0x8000
    stw r29, 0x1c0(r1)
    stw r0, 0x1c4(r1)
    lfd f0, 0x1c0(r1)
    fsubs f0, f0, f24
    fmuls f0, f25, f0
    fdivs f0, f0, f26
    fadds f0, f27, f0
    fmuls f0, f28, f0
    fctiwz f0, f0
    stfd f0, 0x1c8(r1)
    lwz r3, 0x1cc(r1)
    bl fn_8015D2A4
    addi r3, r1, 0xc0
    bl fn_8015D25C
    bl fn_801F9500
    xoris r0, r3, 0x8000
    stw r29, 0x1d0(r1)
    stw r0, 0x1d4(r1)
    lfd f0, 0x1d0(r1)
    fsubs f0, f0, f24
    fmuls f0, f29, f0
    fdivs f0, f0, f26
    fadds f23, f30, f0
    bl fn_801F9500
    xoris r0, r3, 0x8000
    lwz r3, 0x0(r30)
    stw r0, 0x1dc(r1)
    addi r28, r1, 0x5c
    lwz r0, 0x4(r30)
    li r26, 0x0
    stw r29, 0x1d8(r1)
    lfd f0, 0x1d8(r1)
    stw r3, 0x5c(r1)
    fsubs f0, f0, f24
    stw r0, 0x60(r1)
    fmuls f0, f31, f0
    fdivs f0, f0, f26
    fadds f22, f27, f0
    L_00018A6C:
    lfs f1, 0x0(r31)
    addi r3, r1, 0x34
    addi r4, r1, 0x64
    li r5, 0x0
    li r6, 0x2a0
    li r7, 0x0
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    lwz r3, 0x64(r1)
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_00018AB8
    lwz r3, 0x0(r3)
    lwz r0, 0x68(r1)
    cmplw r3, r0
    bne L_00018AB8
    li r4, 0x1
    L_00018AB8:
    clrlwi. r0, r4, 24
    beq L_00018CAC
    lwz r5, 0x64(r1)
    mr r4, r24
    lwz r0, 0x68(r1)
    addi r3, r1, 0x2c
    stw r5, 0x2c(r1)
    stw r0, 0x30(r1)
    bl fn_800D2A50
    lwz r5, 0x64(r1)
    addi r3, r1, 0x24
    lwz r0, 0x68(r1)
    addi r4, r1, 0xc0
    stw r5, 0x24(r1)
    stw r0, 0x28(r1)
    bl fn_800D2828
    lwz r7, 0x0(r28)
    addi r3, r1, 0x1c
    lwz r6, 0x64(r1)
    addi r4, r1, 0x10
    lwz r0, 0x68(r1)
    li r5, -0x1
    stw r7, 0x10(r1)
    stw r6, 0x1c(r1)
    stw r0, 0x20(r1)
    bl fn_800D1834
    lwz r4, 0x64(r1)
    fmr f1, f23
    lwz r0, 0x68(r1)
    addi r3, r1, 0x14
    stw r4, 0x14(r1)
    stw r0, 0x18(r1)
    bl fn_800D2718
    lwz r5, 0x64(r1)
    li r4, 0x0
    cmplwi r5, 0x0
    beq L_00018B60
    lwz r3, 0x0(r5)
    lwz r0, 0x68(r1)
    cmplw r3, r0
    bne L_00018B60
    li r4, 0x1
    L_00018B60:
    clrlwi. r0, r4, 24
    beq L_00018B6C
    b L_00018B70
    L_00018B6C:
    li r5, 0x0
    L_00018B70:
    cmpwi r26, 0x0
    lwz r25, 0x1d8(r5)
    beq L_00018BD0
    bl fn_801F9500
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x1dc(r1)
    lis r4, lbl_11_rodata_EB8@ha
    lis r3, lbl_11_rodata_EB0@ha
    lfd f1, lbl_11_rodata_EB8@l(r4)
    stw r0, 0x1d8(r1)
    addi r5, r3, lbl_11_rodata_EB0@l
    lis r3, lbl_11_rodata_ECC@ha
    lfs f2, 0x0(r5)
    lfd f0, 0x1d8(r1)
    addi r4, r3, lbl_11_rodata_ECC@l
    lis r3, lbl_11_rodata_EE0@ha
    fsubs f3, f0, f1
    lfs f1, 0x0(r4)
    lfs f0, lbl_11_rodata_EE0@l(r3)
    fmuls f2, f2, f3
    fdivs f1, f2, f1
    fadds f2, f0, f1
    b L_00018BD8
    L_00018BD0:
    lis r3, lbl_11_rodata_ED8@ha
    lfs f2, lbl_11_rodata_ED8@l(r3)
    L_00018BD8:
    fmr f1, f22
    mr r3, r25
    addi r4, r26, 0x2
    bl fn_800EFBD0
    mr r3, r25
    addi r5, r1, 0x8c
    addi r6, r1, 0x100
    li r4, 0x4
    bl fn_800EFAA0
    bl fn_801F9500
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x1dc(r1)
    lis r4, lbl_11_rodata_EB8@ha
    lis r3, lbl_11_rodata_E90@ha
    lfd f1, lbl_11_rodata_EB8@l(r4)
    stw r0, 0x1d8(r1)
    addi r5, r3, lbl_11_rodata_E90@l
    lis r3, lbl_11_rodata_ECC@ha
    lfs f2, 0x0(r5)
    lfd f0, 0x1d8(r1)
    addi r4, r3, lbl_11_rodata_ECC@l
    lis r3, lbl_11_rodata_EA8@ha
    fsubs f3, f0, f1
    lfs f1, 0x0(r4)
    lfs f0, lbl_11_rodata_EA8@l(r3)
    fmuls f2, f2, f3
    fdivs f1, f2, f1
    fadds f21, f0, f1
    bl fn_801F9500
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x1d4(r1)
    lis r4, lbl_11_rodata_EB8@ha
    lis r3, lbl_11_rodata_ED8@ha
    lfd f1, lbl_11_rodata_EB8@l(r4)
    stw r0, 0x1d0(r1)
    addi r5, r3, lbl_11_rodata_ED8@l
    lis r3, lbl_11_rodata_ECC@ha
    lfs f3, 0x0(r5)
    lfd f0, 0x1d0(r1)
    addi r4, r3, lbl_11_rodata_ECC@l
    lis r3, lbl_11_rodata_EB0@ha
    fmr f2, f21
    fsubs f4, f0, f1
    lfs f1, 0x0(r4)
    lfs f0, lbl_11_rodata_EB0@l(r3)
    mr r3, r25
    li r4, 0x3
    fmuls f3, f3, f4
    fdivs f1, f3, f1
    fadds f1, f0, f1
    bl fn_800EF830
    L_00018CAC:
    addi r26, r26, 0x1
    addi r28, r28, 0x4
    cmpwi r26, 0x2
    blt L_00018A6C
    addi r27, r27, 0x1
    cmplwi r27, 0x4
    blt L_000189CC
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lfd f31, -0x10(r10)
    psq_l f30, -0x18(r10), 0, 0
    lfd f30, -0x20(r10)
    psq_l f29, -0x28(r10), 0, 0
    lfd f29, -0x30(r10)
    psq_l f28, -0x38(r10), 0, 0
    lfd f28, -0x40(r10)
    psq_l f27, -0x48(r10), 0, 0
    lfd f27, -0x50(r10)
    psq_l f26, -0x58(r10), 0, 0
    lfd f26, -0x60(r10)
    psq_l f25, -0x68(r10), 0, 0
    lfd f25, -0x70(r10)
    psq_l f24, -0x78(r10), 0, 0
    lfd f24, -0x80(r10)
    psq_l f23, -0x88(r10), 0, 0
    lfd f23, -0x90(r10)
    psq_l f22, -0x98(r10), 0, 0
    lfd f22, -0xa0(r10)
    psq_l f21, -0xa8(r10), 0, 0
    lfd f21, -0xb0(r10)
    lmw r24, -0xd0(r10)
    lwz r0, 0x4(r10)
    mtlr r0
    mr r1, r10
    blr
}