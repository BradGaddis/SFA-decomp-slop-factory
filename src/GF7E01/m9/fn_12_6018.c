#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 fn_12_6C18[];
extern u8 fn_12_6C1C[];
extern u8 fn_12_6E34[];
extern u8 fn_12_6EB4[];
extern u8 fn_800CA318[];
extern u8 fn_80123034[];
extern u8 fn_801239BC[];
extern u8 lbl_12_bss_20[];
extern u8 lbl_12_bss_8[];
extern u8 lbl_12_data_20[];
extern u8 lbl_12_data_80[];
extern u8 lbl_12_rodata_1C8[];
extern u8 lbl_12_rodata_1EC[];
extern u8 lbl_12_rodata_234[];
extern u8 lbl_12_rodata_240[];
extern u8 lbl_12_rodata_244[];
extern u8 lbl_12_rodata_254[];
extern u8 lbl_12_rodata_258[];
extern u8 lbl_12_rodata_25C[];
extern u8 lbl_12_rodata_298[];
extern u8 lbl_12_rodata_2C0[];
extern u8 lbl_12_rodata_2EC[];
extern u8 lbl_12_rodata_308[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385B08[];
extern void fn_80015AFC(void);
extern void fn_8001F4C0(void);
extern void fn_8002010C(void);
extern void fn_8003CFD0(void);
extern void fn_8003D1D4(void);
extern void fn_800C9B60(void);
extern void fn_800D13CC(void);
extern void fn_800D14F0(void);
extern void fn_800D335C(void);
extern void fn_80123238(void);
extern void fn_801EF254(void);

asm void fn_12_6018(void) {
    nofralloc
    stwu r1, -0x180(r1)
    mflr r0
    stw r0, 0x184(r1)
    stfd f31, 0x170(r1)
    psq_st f31, 0x178(r1), 0, 0
    stfd f30, 0x160(r1)
    psq_st f30, 0x168(r1), 0, 0
    stfd f29, 0x150(r1)
    psq_st f29, 0x158(r1), 0, 0
    stfd f28, 0x140(r1)
    psq_st f28, 0x148(r1), 0, 0
    stfd f27, 0x130(r1)
    psq_st f27, 0x138(r1), 0, 0
    stfd f26, 0x120(r1)
    psq_st f26, 0x128(r1), 0, 0
    stfd f25, 0x110(r1)
    psq_st f25, 0x118(r1), 0, 0
    stmw r19, 0xdc(r1)
    lis r5, lbl_802B2900@ha
    mr r0, r3
    addi r3, r5, lbl_802B2900@l
    mr r29, r4
    mr r4, r0
    li r5, -0x1
    li r6, 0x200
    bl fn_8003D1D4
    mr. r31, r3
    beq L_00006BC8
    li r4, 0x4
    li r5, 0x79
    bl fn_8002010C
    li r0, 0x100
    lis r3, fn_801239BC@ha
    sth r0, 0xc8(r31)
    addi r0, r3, fn_801239BC@l
    lis r3, lbl_802B2900@ha
    mr r4, r31
    stw r0, 0xc4(r31)
    addi r3, r3, lbl_802B2900@l
    li r5, -0x1
    li r6, 0x29c
    lhz r0, 0x6(r31)
    rlwinm r0, r0, 0, 31, 29
    sth r0, 0x6(r31)
    bl fn_8003D1D4
    cmplwi r3, 0x0
    stw r3, 0x1f0(r31)
    beq L_00006110
    lwz r3, 0x1f0(r31)
    li r4, 0x0
    li r5, 0x0
    bl fn_8002010C
    lis r4, fn_12_6EB4@ha
    lwz r3, 0x1f0(r31)
    addi r0, r4, fn_12_6EB4@l
    stw r0, 0x24(r3)
    lwz r3, 0x1f0(r31)
    stw r31, 0x294(r3)
    lwz r0, 0x0(r31)
    lwz r3, 0x1f0(r31)
    stw r0, 0x298(r3)
    b L_00006128
    L_00006110:
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    li r3, 0x0
    b L_00006BCC
    L_00006128:
    lwz r3, 0x1f0(r31)
    lwz r0, 0x0(r3)
    stw r0, 0x1f4(r31)
    lbz r0, 0x31(r29)
    clrlwi r0, r0, 28
    cmpwi r0, 0x1
    beq L_0000651C
    bge L_0000614C
    b L_00006158
    L_0000614C:
    cmpwi r0, 0x3
    bge L_00006158
    b L_000068D0
    L_00006158:
    lis r3, fn_12_6E34@ha
    lis r9, lbl_12_rodata_234@ha
    addi r0, r3, fn_12_6E34@l
    lis r8, lbl_12_rodata_25C@ha
    stw r0, 0x1d8(r31)
    lis r3, lbl_12_rodata_240@ha
    li r0, 0x6
    lis r7, lbl_12_rodata_308@ha
    lwz r10, 0x1f0(r31)
    lis r6, lbl_12_rodata_298@ha
    lis r5, lbl_12_rodata_258@ha
    lis r4, lbl_12_rodata_244@ha
    stb r0, 0x290(r10)
    addi r10, r9, lbl_12_rodata_234@l
    addi r9, r8, lbl_12_rodata_25C@l
    addi r8, r7, lbl_12_rodata_308@l
    addi r7, r6, lbl_12_rodata_298@l
    addi r6, r5, lbl_12_rodata_258@l
    addi r5, r4, lbl_12_rodata_244@l
    lwz r11, 0x1f0(r31)
    lis r4, lbl_12_data_80@ha
    lfs f31, 0x0(r10)
    addi r23, r4, lbl_12_data_80@l
    lfs f30, 0x0(r9)
    lis r4, lbl_80385B08@ha
    lfs f29, 0x0(r8)
    lfd f28, 0x0(r7)
    addi r27, r11, 0x38
    lfs f27, 0x0(r6)
    addi r24, r31, 0x40
    lfs f26, 0x0(r5)
    addi r19, r4, lbl_80385B08@l
    lfs f25, lbl_12_rodata_240@l(r3)
    li r30, 0x16af
    li r28, 0x0
    lis r20, 0x4330
    L_000061E8:
    lfs f0, 0x0(r23)
    stfs f0, 0x0(r27)
    lfs f0, 0x4(r23)
    stfs f0, 0x4(r27)
    lfs f0, 0x8(r23)
    stfs f0, 0x8(r27)
    lfs f0, 0x4(r23)
    fcmpo cr0, f0, f31
    bge L_00006218
    lis r3, lbl_12_rodata_2EC@ha
    lfs f1, lbl_12_rodata_2EC@l(r3)
    b L_00006220
    L_00006218:
    lis r3, lbl_12_rodata_25C@ha
    lfs f1, lbl_12_rodata_25C@l(r3)
    L_00006220:
    lfs f0, 0x0(r27)
    li r3, 0x3
    fadds f0, f0, f31
    stfs f0, 0xc(r27)
    lfs f0, 0x4(r27)
    fadds f0, f0, f1
    stfs f0, 0x10(r27)
    lfs f0, 0x8(r27)
    fadds f0, f0, f30
    stfs f0, 0x14(r27)
    lfs f0, 0xc(r27)
    stfs f0, 0x18(r27)
    lfs f0, 0x10(r27)
    stfs f0, 0x1c(r27)
    lfs f0, 0x20(r27)
    fadds f0, f0, f29
    stfs f0, 0x20(r27)
    stw r24, 0x24(r27)
    bl fn_80015AFC
    xoris r0, r3, 0x8000
    addi r28, r28, 0x1
    stw r0, 0xcc(r1)
    li r6, 0xc8
    li r5, 0x7f
    li r3, 0x2f
    stw r20, 0xc8(r1)
    li r0, 0xff
    cmpwi r28, 0x6
    li r4, 0x1
    lfd f0, 0xc8(r1)
    addi r23, r23, 0xc
    fsubs f0, f0, f28
    fdivs f0, f0, f27
    fmuls f0, f26, f0
    stfs f0, 0x30(r27)
    lfs f0, 0x0(r19)
    stfs f0, 0x34(r27)
    stfs f25, 0x38(r27)
    stb r6, 0x40(r27)
    stb r5, 0x41(r27)
    stb r3, 0x42(r27)
    stb r0, 0x43(r27)
    stb r4, 0x44(r27)
    addi r27, r27, 0x48
    blt L_000061E8
    lwz r3, 0x1f0(r31)
    li r0, 0x2
    stb r4, 0x292(r3)
    lwz r3, 0x1f0(r31)
    stb r0, 0x291(r3)
    lwz r23, 0x1f0(r31)
    lbz r0, 0x291(r23)
    extsb. r0, r0
    ble L_00006B1C
    li r7, 0x0
    mr r8, r23
    mr r5, r7
    li r4, -0x8000
    mr r3, r7
    b L_00006348
    L_00006310:
    lbz r0, 0x292(r23)
    extsb. r0, r0
    bne L_00006334
    clrlwi. r0, r7, 31
    li r6, -0x1000
    beq L_0000632C
    li r6, 0x1000
    L_0000632C:
    sth r6, 0x278(r8)
    b L_00006338
    L_00006334:
    sth r5, 0x278(r8)
    L_00006338:
    sth r4, 0x27a(r8)
    addi r7, r7, 0x1
    sth r3, 0x27c(r8)
    addi r8, r8, 0x6
    L_00006348:
    lbz r0, 0x291(r23)
    extsb r0, r0
    cmpw r7, r0
    blt L_00006310
    lis r3, lbl_12_bss_20@ha
    lbz r0, lbl_12_bss_20@l(r3)
    extsb. r0, r0
    bne L_00006394
    lis r3, lbl_12_bss_8@ha
    lis r4, fn_800CA318@ha
    addi r3, r3, lbl_12_bss_8@l
    li r5, 0x0
    addi r4, r4, fn_800CA318@l
    li r6, 0x8
    li r7, 0x3
    bl fn_801EF254
    lis r3, lbl_12_bss_20@ha
    li r0, 0x1
    stb r0, lbl_12_bss_20@l(r3)
    L_00006394:
    lbz r0, 0x292(r23)
    lis r3, lbl_12_rodata_1C8@ha
    addi r6, r3, lbl_12_rodata_1C8@l
    lis r3, lbl_12_rodata_298@ha
    extsb r0, r0
    lwz r20, 0x0(r6)
    lwz r19, 0x4(r6)
    mulli r0, r0, 0xc
    lwz r12, 0x8(r6)
    addi r5, r3, lbl_12_rodata_298@l
    lwz r11, 0xc(r6)
    addi r24, r1, 0xa4
    lwz r10, 0x10(r6)
    lwz r9, 0x14(r6)
    li r25, 0x0
    lwz r8, 0x18(r6)
    lis r4, lbl_12_rodata_1EC@ha
    lwz r7, 0x1c(r6)
    lis r3, lbl_12_rodata_240@ha
    lwz r6, 0x20(r6)
    mr r21, r23
    stw r20, 0xa4(r1)
    mr r20, r25
    lfd f25, 0x0(r5)
    add r24, r24, r0
    stw r19, 0xa8(r1)
    addi r27, r4, lbl_12_rodata_1EC@l
    addi r19, r3, lbl_12_rodata_240@l
    lis r28, 0x4330
    stw r12, 0xac(r1)
    stw r11, 0xb0(r1)
    stw r10, 0xb4(r1)
    stw r9, 0xb8(r1)
    stw r8, 0xbc(r1)
    stw r7, 0xc0(r1)
    stw r6, 0xc4(r1)
    b L_00006508
    L_00006428:
    addi r22, r21, 0x278
    li r26, 0x1
    b L_000064A8
    L_00006434:
    lbz r0, 0xa(r24)
    addi r3, r1, 0x44
    stw r28, 0xc8(r1)
    li r5, 0x0
    extsb r0, r0
    lwz r4, 0x0(r24)
    xoris r0, r0, 0x8000
    lhz r6, 0x8(r24)
    stw r0, 0xcc(r1)
    li r7, 0x0
    li r8, 0x0
    li r9, 0x0
    lfd f0, 0xc8(r1)
    li r10, 0x1
    fsubs f1, f0, f25
    bl fn_800D335C
    lwz r6, 0x0(r24)
    addi r3, r1, 0x4c
    li r4, 0x2b00
    lwz r5, 0x0(r6)
    lwz r0, 0x4(r6)
    stw r5, 0x4c(r1)
    stw r0, 0x50(r1)
    bl fn_800D14F0
    cmpwi r3, 0x0
    bne L_000064A4
    lwz r3, 0x0(r24)
    bl fn_800C9B60
    L_000064A4:
    li r26, 0x0
    L_000064A8:
    lwz r3, 0x0(r27)
    mr r5, r22
    lwz r0, 0x4(r24)
    mr r8, r23
    stw r3, 0x10(r1)
    addi r3, r1, 0x54
    lwz r9, 0x0(r24)
    add r4, r0, r20
    lfs f1, 0x0(r19)
    addi r7, r1, 0x10
    lwz r6, 0x0(r9)
    lwz r0, 0x4(r9)
    stw r6, 0x54(r1)
    stw r0, 0x58(r1)
    lwz r6, 0x10(r23)
    addi r6, r6, 0x40
    bl fn_800D13CC
    cmpwi r3, -0x1
    bne L_000064FC
    cmplwi r26, 0x0
    bne L_00006434
    L_000064FC:
    addi r21, r21, 0x6
    addi r20, r20, 0xc
    addi r25, r25, 0x1
    L_00006508:
    lbz r0, 0x291(r23)
    extsb r0, r0
    cmpw r25, r0
    blt L_00006428
    b L_00006B1C
    L_0000651C:
    lis r3, fn_12_6E34@ha
    lis r9, lbl_12_rodata_234@ha
    addi r0, r3, fn_12_6E34@l
    lis r8, lbl_12_rodata_25C@ha
    stw r0, 0x1d8(r31)
    lis r3, lbl_12_rodata_240@ha
    li r0, 0x8
    lis r7, lbl_12_rodata_308@ha
    lwz r10, 0x1f0(r31)
    lis r6, lbl_12_rodata_298@ha
    lis r5, lbl_12_rodata_258@ha
    lis r4, lbl_12_rodata_244@ha
    stb r0, 0x290(r10)
    addi r10, r9, lbl_12_rodata_234@l
    addi r9, r8, lbl_12_rodata_25C@l
    addi r8, r7, lbl_12_rodata_308@l
    addi r7, r6, lbl_12_rodata_298@l
    addi r6, r5, lbl_12_rodata_258@l
    addi r5, r4, lbl_12_rodata_244@l
    lwz r11, 0x1f0(r31)
    lis r4, lbl_12_data_20@ha
    lfs f31, 0x0(r10)
    addi r20, r4, lbl_12_data_20@l
    lfs f25, 0x0(r9)
    lis r4, lbl_80385B08@ha
    lfs f26, 0x0(r8)
    lfd f27, 0x0(r7)
    addi r23, r11, 0x38
    lfs f28, 0x0(r6)
    addi r21, r31, 0x40
    lfs f29, 0x0(r5)
    addi r19, r4, lbl_80385B08@l
    lfs f30, lbl_12_rodata_240@l(r3)
    li r30, 0x5b1
    li r24, 0x0
    lis r22, 0x4330
    L_000065AC:
    lfs f0, 0x0(r20)
    stfs f0, 0x0(r23)
    lfs f0, 0x4(r20)
    stfs f0, 0x4(r23)
    lfs f0, 0x8(r20)
    stfs f0, 0x8(r23)
    lfs f0, 0x4(r20)
    fcmpo cr0, f0, f31
    bge L_000065DC
    lis r3, lbl_12_rodata_2EC@ha
    lfs f1, lbl_12_rodata_2EC@l(r3)
    b L_000065E4
    L_000065DC:
    lis r3, lbl_12_rodata_25C@ha
    lfs f1, lbl_12_rodata_25C@l(r3)
    L_000065E4:
    lfs f0, 0x0(r23)
    li r3, 0x3
    fadds f0, f0, f31
    stfs f0, 0xc(r23)
    lfs f0, 0x4(r23)
    fadds f0, f0, f1
    stfs f0, 0x10(r23)
    lfs f0, 0x8(r23)
    fadds f0, f0, f25
    stfs f0, 0x14(r23)
    lfs f0, 0xc(r23)
    stfs f0, 0x18(r23)
    lfs f0, 0x10(r23)
    stfs f0, 0x1c(r23)
    lfs f0, 0x20(r23)
    fadds f0, f0, f26
    stfs f0, 0x20(r23)
    stw r21, 0x24(r23)
    bl fn_80015AFC
    xoris r0, r3, 0x8000
    addi r24, r24, 0x1
    stw r0, 0xcc(r1)
    li r3, 0x5f
    li r0, 0xff
    cmpwi r24, 0x8
    stw r22, 0xc8(r1)
    li r5, 0x0
    addi r20, r20, 0xc
    lfd f0, 0xc8(r1)
    fsubs f0, f0, f27
    fdivs f0, f0, f28
    fmuls f0, f29, f0
    stfs f0, 0x30(r23)
    lfs f0, 0x0(r19)
    stfs f0, 0x34(r23)
    stfs f30, 0x38(r23)
    stb r3, 0x40(r23)
    stb r0, 0x41(r23)
    stb r0, 0x42(r23)
    stb r0, 0x43(r23)
    stb r5, 0x44(r23)
    addi r23, r23, 0x48
    blt L_000065AC
    lwz r3, 0x1f0(r31)
    li r0, 0x4
    stb r5, 0x292(r3)
    lwz r3, 0x1f0(r31)
    stb r0, 0x291(r3)
    lwz r26, 0x1f0(r31)
    lbz r0, 0x291(r26)
    extsb. r0, r0
    ble L_00006B1C
    mr r6, r5
    mr r7, r26
    li r3, -0x8000
    b L_000066FC
    L_000066C4:
    lbz r0, 0x292(r26)
    extsb. r0, r0
    bne L_000066E8
    clrlwi. r0, r6, 31
    li r4, -0x1000
    beq L_000066E0
    li r4, 0x1000
    L_000066E0:
    sth r4, 0x278(r7)
    b L_000066EC
    L_000066E8:
    sth r5, 0x278(r7)
    L_000066EC:
    sth r3, 0x27a(r7)
    addi r6, r6, 0x1
    sth r5, 0x27c(r7)
    addi r7, r7, 0x6
    L_000066FC:
    lbz r0, 0x291(r26)
    extsb r0, r0
    cmpw r6, r0
    blt L_000066C4
    lis r3, lbl_12_bss_20@ha
    lbz r0, lbl_12_bss_20@l(r3)
    extsb. r0, r0
    bne L_00006748
    lis r3, lbl_12_bss_8@ha
    lis r4, fn_800CA318@ha
    addi r3, r3, lbl_12_bss_8@l
    li r5, 0x0
    addi r4, r4, fn_800CA318@l
    li r6, 0x8
    li r7, 0x3
    bl fn_801EF254
    lis r3, lbl_12_bss_20@ha
    li r0, 0x1
    stb r0, lbl_12_bss_20@l(r3)
    L_00006748:
    lbz r0, 0x292(r26)
    lis r3, lbl_12_rodata_1C8@ha
    addi r6, r3, lbl_12_rodata_1C8@l
    lis r3, lbl_12_rodata_298@ha
    extsb r0, r0
    lwz r20, 0x0(r6)
    lwz r19, 0x4(r6)
    mulli r0, r0, 0xc
    lwz r12, 0x8(r6)
    addi r5, r3, lbl_12_rodata_298@l
    lwz r11, 0xc(r6)
    addi r25, r1, 0x80
    lwz r10, 0x10(r6)
    lwz r9, 0x14(r6)
    li r24, 0x0
    lwz r8, 0x18(r6)
    lis r4, lbl_12_rodata_1EC@ha
    lwz r7, 0x1c(r6)
    lis r3, lbl_12_rodata_240@ha
    lwz r6, 0x20(r6)
    mr r21, r26
    stw r20, 0x80(r1)
    mr r22, r24
    lfd f31, 0x0(r5)
    add r25, r25, r0
    stw r19, 0x84(r1)
    addi r27, r4, lbl_12_rodata_1EC@l
    addi r19, r3, lbl_12_rodata_240@l
    lis r28, 0x4330
    stw r12, 0x88(r1)
    stw r11, 0x8c(r1)
    stw r10, 0x90(r1)
    stw r9, 0x94(r1)
    stw r8, 0x98(r1)
    stw r7, 0x9c(r1)
    stw r6, 0xa0(r1)
    b L_000068BC
    L_000067DC:
    addi r20, r21, 0x278
    li r23, 0x1
    b L_0000685C
    L_000067E8:
    lbz r0, 0xa(r25)
    addi r3, r1, 0x2c
    stw r28, 0xc8(r1)
    li r5, 0x0
    extsb r0, r0
    lwz r4, 0x0(r25)
    xoris r0, r0, 0x8000
    lhz r6, 0x8(r25)
    stw r0, 0xcc(r1)
    li r7, 0x0
    li r8, 0x0
    li r9, 0x0
    lfd f0, 0xc8(r1)
    li r10, 0x1
    fsubs f1, f0, f31
    bl fn_800D335C
    lwz r6, 0x0(r25)
    addi r3, r1, 0x34
    li r4, 0x2b00
    lwz r5, 0x0(r6)
    lwz r0, 0x4(r6)
    stw r5, 0x34(r1)
    stw r0, 0x38(r1)
    bl fn_800D14F0
    cmpwi r3, 0x0
    bne L_00006858
    lwz r3, 0x0(r25)
    bl fn_800C9B60
    L_00006858:
    li r23, 0x0
    L_0000685C:
    lwz r3, 0x0(r27)
    mr r5, r20
    lwz r0, 0x4(r25)
    mr r8, r26
    stw r3, 0xc(r1)
    addi r3, r1, 0x3c
    lwz r9, 0x0(r25)
    add r4, r0, r22
    lfs f1, 0x0(r19)
    addi r7, r1, 0xc
    lwz r6, 0x0(r9)
    lwz r0, 0x4(r9)
    stw r6, 0x3c(r1)
    stw r0, 0x40(r1)
    lwz r6, 0x10(r26)
    addi r6, r6, 0x40
    bl fn_800D13CC
    cmpwi r3, -0x1
    bne L_000068B0
    cmplwi r23, 0x0
    bne L_000067E8
    L_000068B0:
    addi r21, r21, 0x6
    addi r22, r22, 0xc
    addi r24, r24, 0x1
    L_000068BC:
    lbz r0, 0x291(r26)
    extsb r0, r0
    cmpw r24, r0
    blt L_000067DC
    b L_00006B1C
    L_000068D0:
    lwz r3, 0x1f0(r31)
    li r4, 0x2
    li r0, 0x4
    li r30, 0x169f
    stb r4, 0x292(r3)
    lwz r3, 0x1f0(r31)
    stb r0, 0x291(r3)
    lwz r26, 0x1f0(r31)
    lbz r0, 0x291(r26)
    extsb. r0, r0
    ble L_00006B1C
    li r7, 0x0
    mr r8, r26
    mr r5, r7
    li r4, -0x8000
    mr r3, r7
    b L_0000694C
    L_00006914:
    lbz r0, 0x292(r26)
    extsb. r0, r0
    bne L_00006938
    clrlwi. r0, r7, 31
    li r6, -0x1000
    beq L_00006930
    li r6, 0x1000
    L_00006930:
    sth r6, 0x278(r8)
    b L_0000693C
    L_00006938:
    sth r5, 0x278(r8)
    L_0000693C:
    sth r4, 0x27a(r8)
    addi r7, r7, 0x1
    sth r3, 0x27c(r8)
    addi r8, r8, 0x6
    L_0000694C:
    lbz r0, 0x291(r26)
    extsb r0, r0
    cmpw r7, r0
    blt L_00006914
    lis r3, lbl_12_bss_20@ha
    lbz r0, lbl_12_bss_20@l(r3)
    extsb. r0, r0
    bne L_00006998
    lis r3, lbl_12_bss_8@ha
    lis r4, fn_800CA318@ha
    addi r3, r3, lbl_12_bss_8@l
    li r5, 0x0
    addi r4, r4, fn_800CA318@l
    li r6, 0x8
    li r7, 0x3
    bl fn_801EF254
    lis r3, lbl_12_bss_20@ha
    li r0, 0x1
    stb r0, lbl_12_bss_20@l(r3)
    L_00006998:
    lbz r0, 0x292(r26)
    lis r3, lbl_12_rodata_1C8@ha
    addi r6, r3, lbl_12_rodata_1C8@l
    lis r3, lbl_12_rodata_298@ha
    extsb r0, r0
    lwz r20, 0x0(r6)
    lwz r19, 0x4(r6)
    mulli r0, r0, 0xc
    lwz r12, 0x8(r6)
    addi r5, r3, lbl_12_rodata_298@l
    lwz r11, 0xc(r6)
    addi r25, r1, 0x5c
    lwz r10, 0x10(r6)
    lwz r9, 0x14(r6)
    li r24, 0x0
    lwz r8, 0x18(r6)
    lis r4, lbl_12_rodata_1EC@ha
    lwz r7, 0x1c(r6)
    lis r3, lbl_12_rodata_240@ha
    lwz r6, 0x20(r6)
    mr r21, r26
    stw r20, 0x5c(r1)
    mr r22, r24
    lfd f31, 0x0(r5)
    add r25, r25, r0
    stw r19, 0x60(r1)
    addi r28, r4, lbl_12_rodata_1EC@l
    addi r19, r3, lbl_12_rodata_240@l
    lis r27, 0x4330
    stw r12, 0x64(r1)
    stw r11, 0x68(r1)
    stw r10, 0x6c(r1)
    stw r9, 0x70(r1)
    stw r8, 0x74(r1)
    stw r7, 0x78(r1)
    stw r6, 0x7c(r1)
    b L_00006B0C
    L_00006A2C:
    addi r20, r21, 0x278
    li r23, 0x1
    b L_00006AAC
    L_00006A38:
    lbz r0, 0xa(r25)
    addi r3, r1, 0x14
    stw r27, 0xc8(r1)
    li r5, 0x0
    extsb r0, r0
    lwz r4, 0x0(r25)
    xoris r0, r0, 0x8000
    lhz r6, 0x8(r25)
    stw r0, 0xcc(r1)
    li r7, 0x0
    li r8, 0x0
    li r9, 0x0
    lfd f0, 0xc8(r1)
    li r10, 0x1
    fsubs f1, f0, f31
    bl fn_800D335C
    lwz r6, 0x0(r25)
    addi r3, r1, 0x1c
    li r4, 0x2b00
    lwz r5, 0x0(r6)
    lwz r0, 0x4(r6)
    stw r5, 0x1c(r1)
    stw r0, 0x20(r1)
    bl fn_800D14F0
    cmpwi r3, 0x0
    bne L_00006AA8
    lwz r3, 0x0(r25)
    bl fn_800C9B60
    L_00006AA8:
    li r23, 0x0
    L_00006AAC:
    lwz r3, 0x0(r28)
    mr r5, r20
    lwz r0, 0x4(r25)
    mr r8, r26
    stw r3, 0x8(r1)
    addi r3, r1, 0x24
    lwz r9, 0x0(r25)
    add r4, r0, r22
    lfs f1, 0x0(r19)
    addi r7, r1, 0x8
    lwz r6, 0x0(r9)
    lwz r0, 0x4(r9)
    stw r6, 0x24(r1)
    stw r0, 0x28(r1)
    lwz r6, 0x10(r26)
    addi r6, r6, 0x40
    bl fn_800D13CC
    cmpwi r3, -0x1
    bne L_00006B00
    cmplwi r23, 0x0
    bne L_00006A38
    L_00006B00:
    addi r21, r21, 0x6
    addi r22, r22, 0xc
    addi r24, r24, 0x1
    L_00006B0C:
    lbz r0, 0x291(r26)
    extsb r0, r0
    cmpw r24, r0
    blt L_00006A2C
    L_00006B1C:
    lis r3, fn_12_6C1C@ha
    lis r4, fn_80123034@ha
    addi r0, r3, fn_12_6C1C@l
    lis r3, fn_12_6C18@ha
    stw r0, 0x20(r31)
    addi r4, r4, fn_80123034@l
    addi r0, r3, fn_12_6C18@l
    mr r3, r31
    stw r4, 0x2c(r31)
    mr r4, r29
    stw r0, 0x28(r31)
    bl fn_80123238
    cmplwi r3, 0x0
    beq L_00006BB8
    lis r4, 0x1
    stw r30, 0xa8(r31)
    mr r3, r31
    subi r4, r4, 0x1
    bl fn_8001F4C0
    li r3, 0x0
    lis r0, 0x4330
    sth r3, 0xe4(r31)
    lis r3, lbl_12_rodata_2C0@ha
    addi r4, r3, lbl_12_rodata_2C0@l
    lbz r5, 0x33(r29)
    lis r3, lbl_12_rodata_25C@ha
    addi r6, r3, lbl_12_rodata_25C@l
    stw r0, 0xc8(r1)
    lis r3, lbl_12_rodata_254@ha
    lfd f2, 0x0(r4)
    stw r5, 0xcc(r1)
    lfs f3, 0x0(r6)
    lfd f1, 0xc8(r1)
    lfs f0, lbl_12_rodata_254@l(r3)
    fsubs f1, f1, f2
    fmuls f1, f3, f1
    stfs f1, 0x180(r31)
    stfs f0, 0xf0(r31)
    b L_00006BC8
    L_00006BB8:
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    L_00006BC8:
    mr r3, r31
    L_00006BCC:
    psq_l f31, 0x178(r1), 0, 0
    lfd f31, 0x170(r1)
    psq_l f30, 0x168(r1), 0, 0
    lfd f30, 0x160(r1)
    psq_l f29, 0x158(r1), 0, 0
    lfd f29, 0x150(r1)
    psq_l f28, 0x148(r1), 0, 0
    lfd f28, 0x140(r1)
    psq_l f27, 0x138(r1), 0, 0
    lfd f27, 0x130(r1)
    psq_l f26, 0x128(r1), 0, 0
    lfd f26, 0x120(r1)
    psq_l f25, 0x118(r1), 0, 0
    lfd f25, 0x110(r1)
    lmw r19, 0xdc(r1)
    lwz r0, 0x184(r1)
    mtlr r0
    addi r1, r1, 0x180
    blr
}
