#include "types.h"

extern u8 jumptable_8022682C;
extern u8 lbl_80225DF0;
extern u8 lbl_802A2B60;
extern u8 lbl_80385B14;
extern u8 lbl_80385CE8;
extern u8 lbl_80385CEC;
extern u8 lbl_80387370;
extern u8 lbl_80387378;
extern u8 lbl_80387380;
extern u8 lbl_803873A8;
extern u8 lbl_803873C8;
extern u8 lbl_8038741C;
extern void fn_8016F89C(void);

/* Transcription of the retail listing: one asm block per .fn, verbatim.
   mwcc inline asm cannot spell @sda21, so an SDA load is written
   sym@l(r0), which assembles to the identical word and relocation.
   Post: adopt_symtab -> adopt_sections -> reloc_table_adopt. */

asm void fn_80039C1C(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0xf0
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stmw r25, -0x2c(r12)
    lwz r0, lbl_80385B14@l(r0)
    mr r25, r6
    cmplwi r0, 0x4
    bge _L8003A184
    subi r0, r5, 0x4
    cmplwi r0, 0xb
    bgt _L8003A184
    lis r5, jumptable_8022682C@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8022682C@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    li r0, 0x0
    stw r0, 0x10(r1)
    b _L80039CB8
    li r0, 0x1
    stw r0, 0x10(r1)
    b _L80039CB8
    mulli r0, r3, 0x48
    lis r3, lbl_802A2B60@ha
    addi r3, r3, lbl_802A2B60@l
    add r3, r3, r0
    lbz r0, 0x11(r3)
    extsb. r0, r0
    bne _L8003A184
    li r0, 0x1
    stw r0, 0x10(r1)
    b _L80039CB8
    b _L8003A184
    _L80039CB8:
    lwz r3, 0x10(r1)
    lis r8, 0x4330
    lwz r0, 0x10(r1)
    lis r5, lbl_80225DF0@ha
    addi r7, r5, lbl_80225DF0@l
    lha r28, 0x1c(r4)
    slwi r0, r0, 5
    slwi r6, r3, 5
    addi r5, r7, 0x4
    lha r27, 0x1e(r4)
    add r3, r7, r0
    lhax r4, r5, r6
    lha r0, 0x6(r3)
    xoris r9, r28, 0x8000
    xoris r6, r27, 0x8000
    xoris r3, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r9, 0x74(r1)
    lfd f6, lbl_80387378@l(r0)
    cmpwi r25, 0x0
    stw r8, 0x70(r1)
    lfs f2, lbl_80387370@l(r0)
    lfd f0, 0x70(r1)
    lfs f3, lbl_803873A8@l(r0)
    fsubs f5, f0, f6
    stw r6, 0x7c(r1)
    stw r8, 0x78(r1)
    lfd f0, 0x78(r1)
    stw r3, 0x84(r1)
    fsubs f4, f0, f6
    stw r8, 0x80(r1)
    lfd f0, 0x80(r1)
    stw r0, 0x8c(r1)
    fsubs f1, f0, f6
    stw r8, 0x88(r1)
    lfd f0, 0x88(r1)
    stfs f5, 0x20(r1)
    fsubs f0, f0, f6
    stfs f4, 0x24(r1)
    stfs f3, 0x28(r1)
    stfs f2, 0x30(r1)
    stfs f2, 0x34(r1)
    stfs f1, 0x38(r1)
    stfs f0, 0x3c(r1)
    bne _L80039DA4
    lwz r3, 0x10(r1)
    addi r4, r7, 0x8
    lwz r0, 0x10(r1)
    slwi r3, r3, 5
    lfs f2, lbl_80385CE8@l(r0)
    slwi r0, r0, 5
    lfsx f3, r4, r3
    lfsx f1, r4, r0
    lfs f0, lbl_80385CEC@l(r0)
    fmuls f2, f3, f2
    fmuls f0, f1, f0
    stfs f2, 0x40(r1)
    stfs f0, 0x44(r1)
    b _L80039DC8
    _L80039DA4:
    lwz r3, 0x10(r1)
    addi r4, r7, 0x8
    lwz r0, 0x10(r1)
    slwi r3, r3, 5
    slwi r0, r0, 5
    lfsx f1, r4, r3
    lfsx f0, r4, r0
    stfs f1, 0x40(r1)
    stfs f0, 0x44(r1)
    _L80039DC8:
    lwz r0, 0x10(r1)
    li r11, 0x0
    lwz r6, 0x10(r1)
    lis r3, lbl_80225DF0@ha
    lwz r4, 0x10(r1)
    addi r10, r3, lbl_80225DF0@l
    lwz r3, 0x10(r1)
    slwi r7, r0, 5
    lwz r0, 0x10(r1)
    slwi r6, r6, 5
    slwi r4, r4, 5
    slwi r3, r3, 5
    add r9, r10, r7
    add r6, r10, r6
    add r8, r10, r4
    add r7, r10, r3
    slwi r4, r0, 5
    lwz r0, 0x10(r1)
    lfs f5, 0x10(r9)
    lis r3, 0x102
    lfs f4, 0x14(r6)
    addi r6, r3, 0x4
    lfs f3, 0x18(r8)
    slwi r0, r0, 5
    lfs f2, 0x1c(r7)
    addi r3, r1, 0x20
    lwzx r4, r10, r4
    lfs f1, 0x28(r1)
    lfs f0, lbl_8038741C@l(r0)
    stw r11, 0x48(r1)
    fsubs f0, f1, f0
    lhax r31, r5, r0
    stw r11, 0x4c(r1)
    stfs f5, 0x50(r1)
    stfs f4, 0x54(r1)
    stfs f3, 0x58(r1)
    stfs f2, 0x5c(r1)
    stw r6, 0x60(r1)
    stw r4, 0x64(r1)
    stfs f0, 0x28(r1)
    bl fn_8016F89C
    lwz r3, lbl_80385B14@l(r0)
    lis r5, lbl_802A2B60@ha
    li r0, 0x64
    cmpwi r25, 0x0
    mulli r4, r3, 0x48
    addi r5, r5, lbl_802A2B60@l
    srwi r3, r0, 31
    add r4, r5, r4
    lha r26, 0x8(r4)
    srawi r4, r26, 31
    subfc r0, r0, r26
    adde r3, r4, r3
    addi r29, r3, 0x2
    beq _L80039EAC
    lfs f3, lbl_80387380@l(r0)
    b _L80039EB0
    _L80039EAC:
    lfs f3, lbl_80385CE8@l(r0)
    _L80039EB0:
    lis r3, lbl_80225DF0@ha
    lis r4, 0x4330
    addi r30, r3, lbl_80225DF0@l
    xoris r3, r28, 0x8000
    lha r0, 0x44(r30)
    cmpwi r25, 0x0
    stw r4, 0x88(r1)
    subf r5, r0, r31
    lfd f2, lbl_80387378@l(r0)
    xoris r5, r5, 0x8000
    stw r3, 0x84(r1)
    lfs f4, lbl_803873C8@l(r0)
    stw r5, 0x8c(r1)
    stw r4, 0x80(r1)
    lfd f1, 0x88(r1)
    lfd f0, 0x80(r1)
    fsubs f1, f1, f2
    fsubs f0, f0, f2
    fmadds f0, f1, f3, f0
    fctiwz f0, f0
    stfd f0, 0x78(r1)
    lwz r5, 0x7c(r1)
    beq _L80039F14
    lfs f1, lbl_80387380@l(r0)
    b _L80039F18
    _L80039F14:
    lfs f1, lbl_80385CEC@l(r0)
    _L80039F18:
    lis r7, 0x4330
    xoris r3, r27, 0x8000
    stw r3, 0x74(r1)
    lis r3, lbl_80225DF0@ha
    lfs f2, lbl_80387370@l(r0)
    addi r4, r3, lbl_80225DF0@l
    stw r7, 0x70(r1)
    extsh r3, r5
    lfd f6, lbl_80387378@l(r0)
    xoris r6, r3, 0x8000
    lfd f0, 0x70(r1)
    xoris r5, r0, 0x8000
    lha r3, 0x46(r4)
    cmpwi r25, 0x0
    fsubs f0, f0, f6
    lfs f3, lbl_803873A8@l(r0)
    xoris r3, r3, 0x8000
    stw r6, 0x9c(r1)
    fnmsubs f1, f4, f1, f0
    stw r7, 0x98(r1)
    lfd f0, 0x98(r1)
    fctiwz f1, f1
    stw r7, 0xa0(r1)
    fsubs f5, f0, f6
    stw r5, 0xac(r1)
    stfd f1, 0x90(r1)
    lwz r27, 0x94(r1)
    stw r7, 0xa8(r1)
    extsh r5, r27
    xoris r5, r5, 0x8000
    lfd f0, 0xa8(r1)
    stw r5, 0xa4(r1)
    fsubs f1, f0, f6
    lfd f0, 0xa0(r1)
    stw r3, 0xb4(r1)
    fsubs f4, f0, f6
    stw r7, 0xb0(r1)
    lfd f0, 0xb0(r1)
    stfs f5, 0x20(r1)
    fsubs f0, f0, f6
    stfs f4, 0x24(r1)
    stfs f3, 0x28(r1)
    stfs f2, 0x30(r1)
    stfs f2, 0x34(r1)
    stfs f1, 0x38(r1)
    stfs f0, 0x3c(r1)
    bne _L80039FF4
    lfs f2, 0x48(r4)
    lfs f1, lbl_80385CE8@l(r0)
    lfs f0, lbl_80385CEC@l(r0)
    fmuls f1, f2, f1
    fmuls f0, f2, f0
    stfs f1, 0x40(r1)
    stfs f0, 0x44(r1)
    b _L8003A000
    _L80039FF4:
    lfs f0, 0x48(r4)
    stfs f0, 0x40(r1)
    stfs f0, 0x44(r1)
    _L8003A000:
    lfs f1, 0x28(r1)
    li r6, 0x0
    lfs f0, lbl_8038741C@l(r0)
    lis r3, lbl_80225DF0@ha
    addi r5, r3, lbl_80225DF0@l
    lis r3, 0x102
    fsubs f0, f1, f0
    lfs f4, 0x50(r5)
    lfs f3, 0x54(r5)
    addi r4, r3, 0x4
    lfs f2, 0x58(r5)
    extsh. r3, r26
    lfs f1, 0x5c(r5)
    lwz r3, 0x40(r5)
    stw r6, 0x48(r1)
    stw r6, 0x4c(r1)
    stfs f4, 0x50(r1)
    stfs f3, 0x54(r1)
    stfs f2, 0x58(r1)
    stfs f1, 0x5c(r1)
    stw r4, 0x60(r1)
    stw r3, 0x64(r1)
    stfs f0, 0x28(r1)
    blt _L8003A11C
    lis r3, 0x6666
    lfd f31, lbl_80387378@l(r0)
    addi r31, r3, 0x6667
    li r27, 0x0
    lis r28, 0x4330
    b _L8003A110
    _L8003A078:
    extsh r5, r26
    lha r6, 0x44(r30)
    mulhw r0, r31, r5
    stw r28, 0xb0(r1)
    addi r3, r1, 0x20
    srawi r0, r0, 2
    srwi r4, r0, 31
    add r0, r0, r4
    mulli r0, r0, 0xa
    subf r0, r0, r5
    mullw r0, r6, r0
    xoris r0, r0, 0x8000
    stw r0, 0xb4(r1)
    lfd f0, 0xb0(r1)
    fsubs f0, f0, f31
    stfs f0, 0x30(r1)
    bl fn_8016F89C
    lha r0, 0x44(r30)
    cmpwi r25, 0x0
    stw r28, 0xa8(r1)
    xoris r0, r0, 0x8000
    stw r0, 0xac(r1)
    lfd f0, 0xa8(r1)
    fsubs f2, f0, f31
    beq _L8003A0E4
    lfs f1, lbl_80387380@l(r0)
    b _L8003A0E8
    _L8003A0E4:
    lfs f1, lbl_80385CE8@l(r0)
    _L8003A0E8:
    extsh r0, r26
    lfs f0, 0x20(r1)
    mulhw r0, r31, r0
    addi r27, r27, 0x1
    fnmsubs f0, f2, f1, f0
    stfs f0, 0x20(r1)
    srawi r0, r0, 2
    srwi r3, r0, 31
    add r0, r0, r3
    extsh r26, r0
    _L8003A110:
    cmpw r27, r29
    blt _L8003A078
    b _L8003A184
    _L8003A11C:
    lis r5, 0x4330
    xoris r3, r0, 0x8000
    mulli r4, r0, 0xa
    stw r3, 0xb4(r1)
    slwi r0, r0, 1
    lfd f3, lbl_80387378@l(r0)
    stw r5, 0xb0(r1)
    addi r3, r1, 0x20
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    lfd f0, 0xb0(r1)
    stw r4, 0xac(r1)
    fsubs f1, f0, f3
    lfs f2, 0x20(r1)
    stw r5, 0xa8(r1)
    lfd f0, 0xa8(r1)
    fsubs f2, f2, f1
    stw r0, 0xa4(r1)
    fsubs f1, f0, f3
    stw r5, 0xa0(r1)
    lfd f0, 0xa0(r1)
    stfs f2, 0x20(r1)
    fsubs f0, f0, f3
    stfs f1, 0x30(r1)
    stfs f0, 0x38(r1)
    bl fn_8016F89C
    _L8003A184:
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lfd f31, -0x10(r10)
    lmw r25, -0x2c(r10)
    lwz r0, 0x4(r10)
    mtlr r0
    mr r1, r10
    blr
}
