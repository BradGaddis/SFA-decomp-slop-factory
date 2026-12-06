#include "types.h"

extern u8 lbl_802B2CD0;
extern u8 lbl_80385D80;
extern u8 lbl_80385D98;
extern u8 lbl_80385DA4;
extern u8 lbl_80387DA4;
extern void fn_80011C68(void);
extern void fn_800131C4(void);
extern void fn_80013454(void);
extern void fn_8001475C(void);
extern void fn_800147C0(void);
extern void fn_80014854(void);
extern void fn_80061F84(void);
extern void fn_80063654(void);
extern void fn_80066F38(void);
extern void fn_80067098(void);

/* Transcription of the retail listing: one asm block per .fn, verbatim.
   mwcc inline asm cannot spell @sda21, so an SDA load is written
   sym@l(r0), which assembles to the identical word and relocation.
   Post: adopt_symtab -> adopt_sections -> reloc_table_adopt. */

asm void fn_80063274(void) {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stfd f30, 0x40(r1)
    psq_st f30, 0x48(r1), 0, 0
    stmw r24, 0x20(r1)
    mr. r27, r5
    fmr f31, f1
    lis r5, lbl_802B2CD0@ha
    fmr f30, f2
    mr r25, r3
    mr r26, r4
    mr r28, r6
    mr r29, r7
    addi r31, r5, lbl_802B2CD0@l
    beq _L80063610
    lha r0, 0x0(r27)
    extsh. r3, r0
    blt _L80063610
    lha r3, lbl_80385D80@l(r0)
    cmpw r0, r3
    bge _L80063610
    mfspr r4, GQR5
    lis r3, 0x605
    addi r30, r31, 0x59a0
    addi r3, r3, 0x605
    stw r4, 0x14(r30)
    mtspr GQR5, r3
    lis r3, 0xe07
    addi r3, r3, 0xe07
    mtspr GQR6, r3
    lis r3, 0x606
    addi r3, r3, 0x606
    mtspr GQR7, r3
    slwi r4, r0, 1
    addi r3, r31, 0x55a0
    addi r5, r31, 0xda0
    lhax r3, r3, r4
    cmplwi r28, 0x0
    mulli r3, r3, 0x24
    add r3, r5, r3
    lha r3, 0x1a(r3)
    and r4, r29, r3
    beq _L80063340
    mulli r3, r0, 0x24
    add r3, r5, r3
    lwz r3, 0xc(r3)
    cmplw r3, r28
    beq _L800635EC
    _L80063340:
    rlwinm. r3, r4, 0, 18, 19
    bne _L800635EC
    clrlwi. r3, r4, 20
    beq _L800635EC
    mulli r3, r0, 0x24
    addi r0, r31, 0xda0
    lfs f5, 0x0(r25)
    lfs f4, 0x4(r25)
    add r3, r0, r3
    lfs f3, 0x8(r25)
    lwz r24, 0x4(r3)
    lfs f2, 0x0(r26)
    lfs f1, 0x4(r26)
    cmplwi r24, 0x0
    lfs f0, 0x8(r26)
    stfs f5, 0x14(r1)
    stfs f4, 0x18(r1)
    stfs f3, 0x1c(r1)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    beq _L800633DC
    mr r4, r24
    addi r3, r31, 0x59d8
    bl fn_8001475C
    mr r4, r24
    addi r3, r31, 0x5a08
    bl fn_800147C0
    li r0, 0x1
    addi r3, r1, 0x14
    sth r0, lbl_80385DA4@l(r0)
    mr r4, r3
    addi r5, r31, 0x5a08
    bl fn_80013454
    mr r4, r26
    addi r3, r1, 0x8
    addi r5, r31, 0x5a08
    bl fn_800131C4
    b _L80063440
    _L800633DC:
    lwz r4, 0x8(r3)
    cmplwi r4, 0x0
    beq _L80063428
    addi r3, r31, 0x59d8
    bl fn_80011C68
    addi r3, r31, 0x5a08
    addi r4, r31, 0x59d8
    bl fn_800147C0
    li r0, 0x1
    addi r3, r1, 0x14
    sth r0, lbl_80385DA4@l(r0)
    mr r4, r3
    addi r5, r31, 0x5a08
    bl fn_80013454
    mr r4, r26
    addi r3, r1, 0x8
    addi r5, r31, 0x5a08
    bl fn_800131C4
    b _L80063440
    _L80063428:
    addi r3, r31, 0x59d8
    bl fn_80014854
    addi r3, r31, 0x5a08
    bl fn_80014854
    li r0, 0x0
    sth r0, lbl_80385DA4@l(r0)
    _L80063440:
    lha r3, 0x0(r27)
    addi r4, r31, 0xda0
    lha r0, 0x4(r27)
    fmr f1, f31
    mulli r5, r3, 0x24
    fmr f2, f30
    slwi r0, r0, 4
    addi r3, r1, 0x14
    lwzx r6, r4, r5
    addi r4, r1, 0x8
    lwz r7, 0x50(r6)
    lwz r5, 0x4c(r6)
    lwz r6, 0x58(r6)
    add r7, r7, r0
    bl fn_80063654
    fcmpo cr0, f1, f30
    bge _L800635C8
    lha r29, 0x0(r27)
    fsubs f31, f30, f1
    lha r4, 0x4(r27)
    cmpwi r29, 0x0
    blt _L800634A0
    cmpwi r29, 0x200
    blt _L800634A8
    _L800634A0:
    lha r0, lbl_80385D98@l(r0)
    b _L8006351C
    _L800634A8:
    mulli r0, r29, 0x24
    addi r3, r31, 0xda0
    add r3, r3, r0
    lha r0, 0x18(r3)
    cmpwi r0, 0x0
    blt _L800634C8
    cmpwi r0, 0x2d0
    blt _L800634D0
    _L800634C8:
    lha r0, lbl_80385D98@l(r0)
    b _L8006351C
    _L800634D0:
    slwi r0, r0, 2
    addi r3, r31, 0x260
    lwzx r5, r3, r0
    cmplwi r5, 0x0
    bne _L800634EC
    lha r0, lbl_80385D98@l(r0)
    b _L8006351C
    _L800634EC:
    cmpwi r4, 0x0
    blt _L80063500
    lha r0, 0x20(r5)
    cmpw r4, r0
    blt _L80063508
    _L80063500:
    lha r0, lbl_80385D98@l(r0)
    b _L8006351C
    _L80063508:
    slwi r3, r4, 4
    lwz r5, 0x50(r5)
    addi r0, r3, 0x8
    lbzx r0, r5, r0
    extsb r0, r0
    _L8006351C:
    sth r0, 0x6(r27)
    mr r3, r29
    addi r5, r27, 0x8
    bl fn_80067098
    lfs f0, lbl_80387DA4@l(r0)
    fcmpo cr0, f31, f0
    cror eq, gt, eq
    bne _L80063570
    fsubs f5, f30, f31
    lfs f1, 0x0(r26)
    lfs f0, 0x0(r25)
    lfs f3, 0x4(r26)
    fmadds f4, f5, f1, f0
    lfs f2, 0x4(r25)
    lfs f1, 0x8(r26)
    lfs f0, 0x8(r25)
    fmadds f2, f5, f3, f2
    stfs f4, 0x14(r27)
    fmadds f0, f5, f1, f0
    stfs f2, 0x18(r27)
    stfs f0, 0x1c(r27)
    _L80063570:
    stfs f31, 0x2c(r27)
    addi r3, r27, 0x20
    lha r4, 0x0(r27)
    bl fn_80066F38
    cmpwi r29, 0x0
    blt _L800635A4
    cmpwi r29, 0x200
    bge _L800635A4
    mulli r4, r29, 0x24
    addi r3, r31, 0xda0
    lwzx r0, r3, r4
    cmplwi r0, 0x0
    bne _L800635AC
    _L800635A4:
    li r0, 0x0
    b _L800635B4
    _L800635AC:
    add r3, r3, r4
    lwz r0, 0xc(r3)
    _L800635B4:
    stw r0, 0x30(r27)
    lwz r0, 0x14(r30)
    mtspr GQR5, r0
    fmr f1, f31
    b _L80063630
    _L800635C8:
    fmr f1, f31
    mr r3, r25
    fmr f2, f30
    mr r4, r26
    mr r5, r27
    mr r6, r28
    mr r7, r29
    bl fn_80061F84
    b _L80063630
    _L800635EC:
    fmr f1, f31
    mr r3, r25
    fmr f2, f30
    mr r4, r26
    mr r5, r27
    mr r6, r28
    mr r7, r29
    bl fn_80061F84
    b _L80063630
    _L80063610:
    fmr f1, f31
    mr r3, r25
    fmr f2, f30
    mr r4, r26
    mr r5, r27
    mr r6, r28
    mr r7, r29
    bl fn_80061F84
    _L80063630:
    psq_l f31, 0x58(r1), 0, 0
    lfd f31, 0x50(r1)
    psq_l f30, 0x48(r1), 0, 0
    lfd f30, 0x40(r1)
    lmw r24, 0x20(r1)
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}
