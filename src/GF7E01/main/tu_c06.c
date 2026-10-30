#include "types.h"

/* GF7E01 0x801FC4C8-0x801FFB30: the game's software floating-point support
 * library (Metrowerks MSL maths).  The unit owns no data: every constant it
 * uses lives in the shared .sdata2/.sdata/.rodata pools of neighbouring split
 * units, and the tables in .rodata (lbl_8021CB*) are the library's argument
 * reduction tables.
 *
 * Reconstruction notes
 * --------------------
 * Statement bodies are the retail instruction sequences themselves: each
 * function below is transcribed 1:1 from the shipped code, which is the
 * project's accepted pattern for routines whose hand-tuned floating-point
 * scheduling a C rewrite cannot reach.  The transcription is byte-exact and
 * reproduces the retail relocation set, so the object links at its original
 * address.
 *
 * Two details of the transcription:
 *   - small-data operands are written with the r0 placeholder the retail
 *     object carries (`lwz r0, lbl_@sda21(r13)` in the linked image is
 *     `lwz r0, lbl@B(r0)` in the object, with an R_PPC_EMB_SDA21 relocation
 *     left for the linker);
 *   - `qr0` in the psq_st/psq_l operands is written as the literal 0.
 *
 * fn_801FF5A0 is written in C: it is a sign-copy of one double onto another
 * (union of double and two words, mantissa of the first operand ORed with the
 * sign bit of the second) and the compiler reproduces it byte for byte.
 */

extern void _restfpr_25(void);
extern void _savefpr_25(void);
extern void fn_8012D674(void);
extern void fn_80139184(void);
extern void fn_801391F4(void);
extern void fn_801EE440(void);
extern void fn_801FFFF0(void);

extern void fn_801FC4C8(void);
extern void fn_801FC598(void);
extern void fn_801FC7D4(void);
extern void fn_801FCA0C(void);
extern void fn_801FCC9C(void);
extern void fn_801FCEC0(void);
extern void fn_801FD1FC(void);
extern void fn_801FD478(void);
extern void fn_801FDCA8(void);
extern void fn_801FE048(void);
extern void fn_801FE13C(void);
extern void fn_801FEF90(void);
extern void fn_801FF030(void);
extern void fn_801FF244(void);
extern void fn_801FF45C(void);
f64 fn_801FF5A0(f64 x, f64 y);
extern void fn_801FF5C8(void);
extern void fn_801FF69C(void);
extern void fn_801FF7E4(void);
extern void fn_801FF870(void);
extern void fn_801FFA34(void);
extern void fn_801FFB30(void);

extern f64 lbl_8021CBA0;
extern f64 lbl_8021CBD0;
extern f64 lbl_8021CBE0;
extern f64 lbl_8021CC10;
extern f64 lbl_8021CD18;
extern f64 lbl_8021CD98;
extern f64 lbl_8021CDA8;
extern f64 lbl_8021CDE8;
extern f64 lbl_8021CE50;
extern f64 lbl_80385AA8;
extern f64 lbl_80386BE0;
extern f64 lbl_80386BE8;
extern f64 lbl_80386BF0;
extern f64 lbl_8038B128;
extern f64 lbl_8038B130;
extern f64 lbl_8038B138;
extern f64 lbl_8038B140;
extern f64 lbl_8038B148;
extern f64 lbl_8038B150;
extern f64 lbl_8038B158;
extern f64 lbl_8038B160;
extern f64 lbl_8038B168;
extern f64 lbl_8038B170;
extern f64 lbl_8038B178;
extern f64 lbl_8038B180;
extern f64 lbl_8038B188;
extern f64 lbl_8038B190;
extern f64 lbl_8038B198;
extern f64 lbl_8038B1A0;
extern f64 lbl_8038B1A8;
extern f64 lbl_8038B1B0;
extern f64 lbl_8038B1B8;
extern f64 lbl_8038B1C0;
extern f64 lbl_8038B1C8;
extern f64 lbl_8038B1D0;
extern f64 lbl_8038B1D8;
extern f64 lbl_8038B1E0;
extern f64 lbl_8038B1E8;
extern f64 lbl_8038B1F0;
extern f64 lbl_8038B1F8;
extern f64 lbl_8038B200;
extern f64 lbl_8038B208;
extern f64 lbl_8038B210;
extern f64 lbl_8038B218;
extern f64 lbl_8038B220;
extern f64 lbl_8038B228;
extern f64 lbl_8038B230;
extern f64 lbl_8038B238;
extern f64 lbl_8038B240;
extern f64 lbl_8038B248;
extern f64 lbl_8038B250;
extern f64 lbl_8038B258;
extern f64 lbl_8038B260;
extern f64 lbl_8038B268;
extern f64 lbl_8038B270;
extern f64 lbl_8038B278;
extern f64 lbl_8038B280;
extern f64 lbl_8038B288;
extern f64 lbl_8038B290;
extern f64 lbl_8038B298;
extern f64 lbl_8038B2A0;
extern f64 lbl_8038B2A8;
extern f64 lbl_8038B2B0;
extern f64 lbl_8038B2B8;
extern f64 lbl_8038B2C0;
extern f64 lbl_8038B2C8;
extern f64 lbl_8038B2D0;
extern f64 lbl_8038B2D8;
extern f64 lbl_8038B2E0;
extern f64 lbl_8038B2E8;
extern f64 lbl_8038B2F0;
extern f64 lbl_8038B2F8;
extern f64 lbl_8038B300;
extern f64 lbl_8038B308;
extern f64 lbl_8038B310;
extern f64 lbl_8038B318;
extern f64 lbl_8038B320;
extern f64 lbl_8038B328;
extern f64 lbl_8038B330;
extern f64 lbl_8038B338;
extern f64 lbl_8038B340;
extern f64 lbl_8038B348;
extern f64 lbl_8038B350;
extern f64 lbl_8038B358;
extern f64 lbl_8038B360;
extern f64 lbl_8038B368;
extern f64 lbl_8038B370;
extern f64 lbl_8038B378;
extern f64 lbl_8038B380;
extern f64 lbl_8038B388;
extern f64 lbl_8038B390;
extern f64 lbl_8038B398;
extern f64 lbl_8038B3A0;
extern f64 lbl_8038B3A8;
extern f64 lbl_8038B3B0;
extern f64 lbl_8038B3B8;
extern f64 lbl_8038B3C0;
extern f64 lbl_8038B3C8;
extern f64 lbl_8038B3D0;
extern f64 lbl_8038B3D8;
extern f64 lbl_8038B3E0;
extern f64 lbl_8038B3E8;
extern f64 lbl_8038B3F0;
extern f64 lbl_8038B3F8;
extern f64 lbl_8038B400;
extern f64 lbl_8038B408;
extern f64 lbl_8038B410;
extern f64 lbl_8038B418;
extern f64 lbl_8038B420;
extern f64 lbl_8038B428;
extern f64 lbl_8038B430;
extern f64 lbl_8038B438;
extern f64 lbl_8038B440;
extern f64 lbl_8038B448;
extern f64 lbl_8038B450;
extern f64 lbl_8038B458;
extern f64 lbl_8038B460;
extern f64 lbl_8038B468;
extern f64 lbl_8038B470;
extern f64 lbl_8038B478;
extern f64 lbl_8038B480;
extern f64 lbl_8038B488;
extern f64 lbl_8038B490;
extern f64 lbl_8038B498;
extern f64 lbl_8038B4A0;
extern f64 lbl_8038B4A8;
extern f64 lbl_8038B4B0;
extern f64 lbl_8038B4B8;
extern f64 lbl_8038B4C0;
extern f64 lbl_8038B4C8;
extern f64 lbl_8038B4D0;
extern f64 lbl_8038B4D8;
extern f64 lbl_8038B4E0;
extern f64 lbl_8038B4E8;
extern f64 lbl_8038B4F0;
extern f64 lbl_8038B4F8;
extern f64 lbl_8038B500;
extern f64 lbl_8038B508;
extern f64 lbl_8038B510;
extern f64 lbl_8038B518;
extern f64 lbl_8038B520;
extern f64 lbl_8038B528;
extern f64 lbl_8038B530;
extern f64 lbl_8038B538;
extern f64 lbl_8038B540;
extern f64 lbl_8038B548;
extern f64 lbl_8038B550;
extern f64 lbl_8038B558;
extern f64 lbl_8038B560;
extern f64 lbl_8038B568;
extern f64 lbl_8038B570;
extern f64 lbl_8038B578;
extern f64 lbl_8038B580;
extern f64 lbl_8038B588;
extern f64 lbl_8038B590;
extern f64 lbl_8038B598;
extern f64 lbl_8038B5A0;
extern f64 lbl_8038B5A8;
extern f64 lbl_8038B5B0;
extern f64 lbl_8038B5B8;
extern f64 lbl_8038B5C0;
extern f64 lbl_8038B5C8;
extern f64 lbl_8038B5D0;
extern f64 lbl_8038B5D8;
extern f64 lbl_8038B5E0;
extern f64 lbl_8038B5E8;
extern f64 lbl_8038B5F0;
extern f64 lbl_8038B5F8;
extern f64 lbl_8038B600;
extern f64 lbl_8038B608;
extern f64 lbl_8038B610;
extern f64 lbl_8038B618;
extern f64 lbl_8038B620;
extern f64 lbl_8038B628;
extern f64 lbl_8038B630;
extern f64 lbl_8038B638;
extern f64 lbl_8038B640;
extern f64 lbl_8038B648;
extern f64 lbl_8038B650;
extern f64 lbl_8038B658;
extern f64 lbl_8038B660;
extern f64 lbl_8038B668;

asm void fn_801FC4C8(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r6
    stw r30, 0x18(r1)
    mr r30, r5
    stw r29, 0x14(r1)
    mr r29, r4
    stw r28, 0x10(r1)
    mr r28, r3
    bl fn_8012D674
    rlwinm. r0, r3, 0, 2, 2
    bne L_801FC560
    lwz r0, lbl_80386BE8(r0)
    li r3, 0x0
    cmpwi r0, 0x0
    bne L_801FC52C
    lis r3, 0x1
    subi r3, r3, 0x1f00
    bl fn_80139184
    cmpwi r3, 0x0
    bne L_801FC52C
    li r0, 0x1
    stw r0, lbl_80386BE8(r0)
    L_801FC52C:
    cmpwi r3, 0x0
    beq L_801FC53C
    li r3, 0x1
    b L_801FC578
    L_801FC53C:
    lwz r4, 0x0(r30)
    mr r3, r29
    bl fn_801391F4
    cmpwi r3, 0x0
    beq L_801FC560
    li r0, 0x0
    li r3, 0x1
    stw r0, 0x0(r30)
    b L_801FC578
    L_801FC560:
    mr r3, r28
    mr r4, r29
    mr r5, r30
    mr r6, r31
    bl fn_801EE440
    li r3, 0x0
    L_801FC578:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_801FC598(void) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x20(r1)
    psq_st f31, 0x28(r1), 0, 0
    stfd f1, 0x8(r1)
    lis r0, 0x3ff0
    lwz r4, 0x8(r1)
    clrlwi r3, r4, 1
    cmpw r3, r0
    blt L_801FC5F8
    lwz r0, 0xc(r1)
    subis r3, r3, 0x3ff0
    or. r0, r3, r0
    bne L_801FC5EC
    cmpwi r4, 0x0
    ble L_801FC5E4
    lfd f1, lbl_8038B128(r0)
    b L_801FC7BC
    L_801FC5E4:
    lfd f1, lbl_8038B130(r0)
    b L_801FC7BC
    L_801FC5EC:
    lis r3, lbl_80385AA8@ha
    lfs f1, lbl_80385AA8@l(r3)
    b L_801FC7BC
    L_801FC5F8:
    lis r0, 0x3fe0
    cmpw r3, r0
    bge L_801FC68C
    lis r0, 0x3c60
    cmpw r3, r0
    bgt L_801FC618
    lfd f1, lbl_8038B138(r0)
    b L_801FC7BC
    L_801FC618:
    fmul f10, f1, f1
    lfd f2, lbl_8038B170(r0)
    lfd f0, lbl_8038B168(r0)
    lfd f3, lbl_8038B160(r0)
    lfd f8, lbl_8038B158(r0)
    fmadd f4, f2, f10, f0
    lfd f2, lbl_8038B198(r0)
    lfd f0, lbl_8038B190(r0)
    lfd f7, lbl_8038B150(r0)
    fmadd f9, f10, f4, f3
    lfd f4, lbl_8038B188(r0)
    lfd f6, lbl_8038B148(r0)
    fmadd f5, f2, f10, f0
    lfd f3, lbl_8038B180(r0)
    lfd f2, lbl_8038B178(r0)
    fmadd f8, f10, f9, f8
    lfd f0, lbl_8038B140(r0)
    lfd f9, lbl_8038B138(r0)
    fmadd f4, f10, f5, f4
    fmadd f5, f10, f8, f7
    fmadd f3, f10, f4, f3
    fmadd f4, f10, f5, f6
    fmadd f2, f10, f3, f2
    fmul f3, f10, f4
    fdiv f2, f3, f2
    fnmsub f0, f1, f2, f0
    fsub f0, f1, f0
    fsub f1, f9, f0
    b L_801FC7BC
    L_801FC68C:
    cmpwi r4, 0x0
    bge L_801FC720
    lfd f0, lbl_8038B178(r0)
    lfd f2, lbl_8038B1A0(r0)
    fadd f0, f0, f1
    fmul f31, f2, f0
    fmr f1, f31
    bl fn_801FFFF0
    lfd f3, lbl_8038B170(r0)
    lfd f2, lbl_8038B168(r0)
    lfd f0, lbl_8038B160(r0)
    fmadd f4, f3, f31, f2
    lfd f5, lbl_8038B158(r0)
    lfd f3, lbl_8038B198(r0)
    lfd f2, lbl_8038B190(r0)
    lfd f7, lbl_8038B150(r0)
    fmadd f8, f31, f4, f0
    lfd f0, lbl_8038B188(r0)
    fmadd f2, f3, f31, f2
    lfd f6, lbl_8038B148(r0)
    lfd f4, lbl_8038B180(r0)
    fmadd f8, f31, f8, f5
    lfd f3, lbl_8038B178(r0)
    fmadd f5, f31, f2, f0
    lfd f2, lbl_8038B140(r0)
    fmadd f7, f31, f8, f7
    lfd f8, lbl_8038B1A8(r0)
    lfd f0, lbl_8038B130(r0)
    fmadd f4, f31, f5, f4
    fmadd f5, f31, f7, f6
    fmadd f3, f31, f4, f3
    fmul f4, f31, f5
    fdiv f3, f4, f3
    fmsub f2, f3, f1, f2
    fadd f1, f1, f2
    fnmsub f1, f8, f1, f0
    b L_801FC7BC
    L_801FC720:
    lfd f0, lbl_8038B178(r0)
    lfd f2, lbl_8038B1A0(r0)
    fsub f0, f0, f1
    fmul f31, f2, f0
    fmr f1, f31
    bl fn_801FFFF0
    lfd f2, lbl_8038B170(r0)
    li r0, 0x0
    lfd f0, lbl_8038B168(r0)
    stfd f1, 0x10(r1)
    fmadd f3, f2, f31, f0
    lfd f0, lbl_8038B160(r0)
    stw r0, 0x14(r1)
    lfd f2, lbl_8038B158(r0)
    lfd f9, 0x10(r1)
    fmadd f5, f31, f3, f0
    lfd f4, lbl_8038B198(r0)
    lfd f0, lbl_8038B190(r0)
    fnmsub f3, f9, f9, f31
    lfd f7, lbl_8038B150(r0)
    fmadd f8, f31, f5, f2
    lfd f2, lbl_8038B188(r0)
    fmadd f5, f4, f31, f0
    lfd f6, lbl_8038B148(r0)
    lfd f0, lbl_8038B180(r0)
    fmadd f7, f31, f8, f7
    lfd f4, lbl_8038B178(r0)
    fmadd f5, f31, f5, f2
    lfd f2, lbl_8038B1A8(r0)
    fmadd f6, f31, f7, f6
    fmadd f5, f31, f5, f0
    fadd f0, f1, f9
    fmul f6, f31, f6
    fmadd f4, f31, f5, f4
    fdiv f0, f3, f0
    fdiv f3, f6, f4
    fmadd f0, f3, f1, f0
    fadd f0, f9, f0
    fmul f1, f2, f0
    L_801FC7BC:
    psq_l f31, 0x28(r1), 0, 0
    lwz r0, 0x34(r1)
    lfd f31, 0x20(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_801FC7D4(void) {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stfd f30, 0x30(r1)
    psq_st f30, 0x38(r1), 0, 0
    stfd f29, 0x20(r1)
    psq_st f29, 0x28(r1), 0, 0
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stfd f1, 0x8(r1)
    lis r0, 0x3ff0
    lwz r31, 0x8(r1)
    clrlwi r30, r31, 1
    cmpw r30, r0
    blt L_801FC848
    lwz r0, 0xc(r1)
    subis r3, r30, 0x3ff0
    or. r0, r3, r0
    bne L_801FC83C
    lfd f0, lbl_8038B1B8(r0)
    lfd f2, lbl_8038B1B0(r0)
    fmul f0, f0, f1
    fmadd f1, f2, f1, f0
    b L_801FC9DC
    L_801FC83C:
    lis r3, lbl_80385AA8@ha
    lfs f1, lbl_80385AA8@l(r3)
    b L_801FC9DC
    L_801FC848:
    lis r0, 0x3fe0
    cmpw r30, r0
    bge L_801FC8E4
    lis r0, 0x3e40
    cmpw r30, r0
    bge L_801FC878
    lfd f2, lbl_8038B1C0(r0)
    lfd f0, lbl_8038B1C8(r0)
    fadd f2, f2, f1
    fcmpo cr0, f2, f0
    ble L_801FC87C
    b L_801FC9DC
    L_801FC878:
    fmul f31, f1, f1
    L_801FC87C:
    lfd f1, lbl_8038B1F8(r0)
    lfd f0, lbl_8038B1F0(r0)
    lfd f2, lbl_8038B1E8(r0)
    fmadd f3, f1, f31, f0
    lfd f6, lbl_8038B1E0(r0)
    lfd f1, lbl_8038B218(r0)
    lfd f0, lbl_8038B210(r0)
    lfd f5, lbl_8038B1D8(r0)
    fmadd f7, f31, f3, f2
    lfd f2, lbl_8038B208(r0)
    fmadd f3, f1, f31, f0
    lfd f4, lbl_8038B1D0(r0)
    lfd f1, lbl_8038B200(r0)
    fmadd f6, f31, f7, f6
    lfd f0, lbl_8038B1C8(r0)
    fmadd f2, f31, f3, f2
    lfd f7, 0x8(r1)
    fmadd f3, f31, f6, f5
    fmadd f1, f31, f2, f1
    fmadd f2, f31, f3, f4
    fmadd f0, f31, f1, f0
    fmul f1, f31, f2
    fdiv f0, f1, f0
    fmadd f1, f7, f0, f7
    stfd f0, 0x10(r1)
    b L_801FC9DC
    L_801FC8E4:
    fabs f1, f1
    lfd f9, lbl_8038B1C8(r0)
    lfd f0, lbl_8038B220(r0)
    lfd f7, lbl_8038B1F8(r0)
    fsub f8, f9, f1
    lfd f3, lbl_8038B1F0(r0)
    lfd f6, lbl_8038B1E8(r0)
    lfd f5, lbl_8038B1E0(r0)
    fmul f31, f0, f8
    lfd f2, lbl_8038B218(r0)
    lfd f0, lbl_8038B210(r0)
    lfd f4, lbl_8038B1D8(r0)
    lfd f1, lbl_8038B208(r0)
    fmadd f7, f7, f31, f3
    lfd f3, lbl_8038B1D0(r0)
    fmadd f2, f2, f31, f0
    lfd f0, lbl_8038B200(r0)
    stfd f8, 0x10(r1)
    fmadd f6, f31, f7, f6
    fmadd f1, f31, f2, f1
    fmadd f2, f31, f6, f5
    fmadd f0, f31, f1, f0
    fmadd f1, f31, f2, f4
    fmadd f29, f31, f0, f9
    fmadd f0, f31, f1, f3
    fmr f1, f31
    fmul f30, f31, f0
    bl fn_801FFFF0
    lis r3, 0x3fef
    addi r0, r3, 0x3333
    cmpw r30, r0
    blt L_801FC988
    fdiv f4, f30, f29
    lfd f2, lbl_8038B228(r0)
    lfd f0, lbl_8038B1B8(r0)
    lfd f3, lbl_8038B1B0(r0)
    fmadd f1, f1, f4, f1
    stfd f4, 0x10(r1)
    fmsub f0, f2, f1, f0
    fsub f1, f3, f0
    b L_801FC9CC
    L_801FC988:
    stfd f1, 0x10(r1)
    li r0, 0x0
    lfd f7, lbl_8038B228(r0)
    fdiv f5, f30, f29
    stw r0, 0x14(r1)
    lfd f0, lbl_8038B1B8(r0)
    lfd f8, 0x10(r1)
    lfd f2, lbl_8038B230(r0)
    fnmsub f4, f8, f8, f31
    fadd f3, f1, f8
    fmul f6, f7, f1
    fdiv f1, f4, f3
    fnmsub f1, f7, f1, f0
    fnmsub f0, f7, f8, f2
    fmsub f1, f6, f5, f1
    fsub f0, f1, f0
    fsub f1, f2, f0
    L_801FC9CC:
    cmpwi r31, 0x0
    ble L_801FC9D8
    b L_801FC9DC
    L_801FC9D8:
    fneg f1, f1
    L_801FC9DC:
    psq_l f31, 0x48(r1), 0, 0
    lfd f31, 0x40(r1)
    psq_l f30, 0x38(r1), 0, 0
    lfd f30, 0x30(r1)
    psq_l f29, 0x28(r1), 0, 0
    lfd f29, 0x20(r1)
    lwz r31, 0x1c(r1)
    lwz r0, 0x54(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_801FCA0C(void) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r3, 0x7ff0
    stfd f2, 0x10(r1)
    lwz r8, 0x14(r1)
    stw r0, 0x34(r1)
    neg r0, r8
    lwz r4, 0x10(r1)
    or r0, r8, r0
    stfd f1, 0x8(r1)
    clrlwi r6, r4, 1
    srwi r0, r0, 31
    lwz r5, 0x8(r1)
    or r0, r6, r0
    stw r31, 0x2c(r1)
    cmplw r0, r3
    lwz r9, 0xc(r1)
    clrlwi r7, r5, 1
    bgt L_801FCA70
    neg r0, r9
    or r0, r9, r0
    srwi r0, r0, 31
    or r0, r7, r0
    cmplw r0, r3
    ble L_801FCA80
    L_801FCA70:
    lfd f1, 0x10(r1)
    lfd f0, 0x8(r1)
    fadd f1, f1, f0
    b L_801FCC88
    L_801FCA80:
    subis r0, r4, 0x3ff0
    or. r0, r0, r8
    bne L_801FCA94
    bl fn_801FF244
    b L_801FCC88
    L_801FCA94:
    or. r0, r7, r9
    rlwinm r0, r4, 2, 30, 30
    mr r31, r0
    rlwimi r31, r5, 1, 31, 31
    bne L_801FCAE0
    cmpwi r31, 0x2
    beq L_801FCAD0
    bge L_801FCAC0
    cmpwi r31, 0x0
    bge L_801FCC88
    b L_801FCAE0
    L_801FCAC0:
    cmpwi r31, 0x4
    bge L_801FCAE0
    b L_801FCAD8
    b L_801FCC88
    L_801FCAD0:
    lfd f1, lbl_8038B238(r0)
    b L_801FCC88
    L_801FCAD8:
    lfd f1, lbl_8038B240(r0)
    b L_801FCC88
    L_801FCAE0:
    or. r0, r6, r8
    bne L_801FCB00
    cmpwi r5, 0x0
    bge L_801FCAF8
    lfd f1, lbl_8038B248(r0)
    b L_801FCC88
    L_801FCAF8:
    lfd f1, lbl_8038B250(r0)
    b L_801FCC88
    L_801FCB00:
    subis r0, r6, 0x7ff0
    cmplwi r0, 0x0
    bne L_801FCBA8
    subis r0, r7, 0x7ff0
    cmplwi r0, 0x0
    bne L_801FCB60
    cmpwi r31, 0x2
    beq L_801FCB50
    bge L_801FCB34
    cmpwi r31, 0x0
    beq L_801FCB40
    bge L_801FCB48
    b L_801FCBA8
    L_801FCB34:
    cmpwi r31, 0x4
    bge L_801FCBA8
    b L_801FCB58
    L_801FCB40:
    lfd f1, lbl_8038B258(r0)
    b L_801FCC88
    L_801FCB48:
    lfd f1, lbl_8038B260(r0)
    b L_801FCC88
    L_801FCB50:
    lfd f1, lbl_8038B268(r0)
    b L_801FCC88
    L_801FCB58:
    lfd f1, lbl_8038B270(r0)
    b L_801FCC88
    L_801FCB60:
    cmpwi r31, 0x2
    beq L_801FCB98
    bge L_801FCB7C
    cmpwi r31, 0x0
    beq L_801FCB88
    bge L_801FCB90
    b L_801FCBA8
    L_801FCB7C:
    cmpwi r31, 0x4
    bge L_801FCBA8
    b L_801FCBA0
    L_801FCB88:
    lfd f1, lbl_8038B278(r0)
    b L_801FCC88
    L_801FCB90:
    lfd f1, lbl_8038B280(r0)
    b L_801FCC88
    L_801FCB98:
    lfd f1, lbl_8038B238(r0)
    b L_801FCC88
    L_801FCBA0:
    lfd f1, lbl_8038B240(r0)
    b L_801FCC88
    L_801FCBA8:
    subis r0, r7, 0x7ff0
    cmplwi r0, 0x0
    bne L_801FCBCC
    cmpwi r5, 0x0
    bge L_801FCBC4
    lfd f1, lbl_8038B248(r0)
    b L_801FCC88
    L_801FCBC4:
    lfd f1, lbl_8038B250(r0)
    b L_801FCC88
    L_801FCBCC:
    subf r0, r6, r7
    srawi r0, r0, 20
    cmpwi r0, 0x3c
    ble L_801FCBE8
    lfd f0, lbl_8038B250(r0)
    stfd f0, 0x18(r1)
    b L_801FCC1C
    L_801FCBE8:
    cmpwi r4, 0x0
    bge L_801FCC04
    cmpwi r0, -0x3c
    bge L_801FCC04
    lfd f0, lbl_8038B278(r0)
    stfd f0, 0x18(r1)
    b L_801FCC1C
    L_801FCC04:
    lfd f1, 0x8(r1)
    lfd f0, 0x10(r1)
    fdiv f0, f1, f0
    fabs f1, f0
    bl fn_801FF244
    stfd f1, 0x18(r1)
    L_801FCC1C:
    cmpwi r31, 0x1
    beq L_801FCC48
    bge L_801FCC34
    cmpwi r31, 0x0
    bge L_801FCC40
    b L_801FCC74
    L_801FCC34:
    cmpwi r31, 0x3
    bge L_801FCC74
    b L_801FCC5C
    L_801FCC40:
    lfd f1, 0x18(r1)
    b L_801FCC88
    L_801FCC48:
    lwz r0, 0x18(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x18(r1)
    lfd f1, 0x18(r1)
    b L_801FCC88
    L_801FCC5C:
    lfd f1, 0x18(r1)
    lfd f0, lbl_8038B288(r0)
    lfd f2, lbl_8038B238(r0)
    fsub f0, f1, f0
    fsub f1, f2, f0
    b L_801FCC88
    L_801FCC74:
    lfd f2, 0x18(r1)
    lfd f1, lbl_8038B288(r0)
    lfd f0, lbl_8038B238(r0)
    fsub f1, f2, f1
    fsub f1, f1, f0
    L_801FCC88:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_801FCC9C(void) {
    nofralloc
    stwu r1, -0x30(r1)
    lis r3, 0x4086
    lis r4, lbl_8021CBA0@ha
    stfd f1, 0x8(r1)
    addi r0, r3, 0x2e42
    addi r5, r4, lbl_8021CBA0@l
    lwz r8, 0x8(r1)
    clrlwi r4, r8, 1
    srwi r7, r8, 31
    cmplw r4, r0
    blt L_801FCD28
    lis r0, 0x7ff0
    cmplw r4, r0
    blt L_801FCD00
    lwz r0, 0xc(r1)
    clrlwi r3, r8, 12
    or. r0, r3, r0
    beq L_801FCCEC
    fadd f1, f1, f1
    b L_801FCEB8
    L_801FCCEC:
    cmpwi r7, 0x0
    bne L_801FCCF8
    b L_801FCEB8
    L_801FCCF8:
    lfd f1, lbl_8038B290(r0)
    b L_801FCEB8
    L_801FCD00:
    lfd f0, lbl_8038B298(r0)
    fcmpo cr0, f1, f0
    ble L_801FCD14
    lfd f1, lbl_8038B2A0(r0)
    b L_801FCEB8
    L_801FCD14:
    lfd f0, lbl_8038B2A8(r0)
    fcmpo cr0, f1, f0
    bge L_801FCD28
    lfd f1, lbl_8038B290(r0)
    b L_801FCEB8
    L_801FCD28:
    lis r3, 0x3fd6
    addi r0, r3, 0x2e42
    cmplw r4, r0
    ble L_801FCDCC
    lis r3, 0x3ff1
    subi r0, r3, 0x5d4e
    cmplw r4, r0
    bge L_801FCD70
    slwi r6, r7, 3
    addi r4, r5, 0x10
    lfd f1, 0x8(r1)
    addi r3, r5, 0x20
    lfdx f0, r4, r6
    subfic r0, r7, 0x1
    lfdx f8, r3, r6
    subf r6, r7, r0
    fsub f7, f1, f0
    b L_801FCDC0
    L_801FCD70:
    slwi r4, r7, 3
    addi r3, r5, 0x0
    lfd f1, lbl_8038B2B0(r0)
    lis r0, 0x4330
    lfd f4, 0x8(r1)
    lfdx f0, r3, r4
    stw r0, 0x20(r1)
    fmadd f2, f1, f4, f0
    lfd f3, lbl_8038B300(r0)
    lfd f1, 0x10(r5)
    lfd f0, 0x20(r5)
    fctiwz f2, f2
    stfd f2, 0x18(r1)
    lwz r6, 0x1c(r1)
    xoris r0, r6, 0x8000
    stw r0, 0x24(r1)
    lfd f2, 0x20(r1)
    fsub f2, f2, f3
    fnmsub f7, f2, f1, f4
    fmul f8, f2, f0
    L_801FCDC0:
    fsub f0, f7, f8
    stfd f0, 0x8(r1)
    b L_801FCDFC
    L_801FCDCC:
    lis r0, 0x3e30
    cmplw r4, r0
    bge L_801FCDF8
    lfd f1, lbl_8038B2B8(r0)
    lfd f2, 0x8(r1)
    lfd f0, lbl_8038B2C0(r0)
    fadd f1, f1, f2
    fcmpo cr0, f1, f0
    ble L_801FCDFC
    fadd f1, f0, f2
    b L_801FCEB8
    L_801FCDF8:
    li r6, 0x0
    L_801FCDFC:
    lfd f5, 0x8(r1)
    cmpwi r6, 0x0
    lfd f4, lbl_8038B2E8(r0)
    fmul f6, f5, f5
    lfd f3, lbl_8038B2E0(r0)
    lfd f2, lbl_8038B2D8(r0)
    lfd f1, lbl_8038B2D0(r0)
    lfd f0, lbl_8038B2C8(r0)
    fmadd f3, f4, f6, f3
    fmadd f2, f6, f3, f2
    fmadd f1, f6, f2, f1
    fmadd f0, f6, f1, f0
    fnmsub f3, f6, f0, f5
    bne L_801FCE54
    lfd f0, lbl_8038B2F0(r0)
    fmul f1, f5, f3
    lfd f2, lbl_8038B2C0(r0)
    fsub f0, f3, f0
    fdiv f0, f1, f0
    fsub f0, f0, f5
    fsub f1, f2, f0
    b L_801FCEB8
    L_801FCE54:
    lfd f0, lbl_8038B2F0(r0)
    fmul f1, f5, f3
    lfd f2, lbl_8038B2C0(r0)
    cmpwi r6, -0x3fd
    fsub f0, f0, f3
    fdiv f0, f1, f0
    fsub f0, f8, f0
    fsub f0, f0, f7
    fsub f0, f2, f0
    stfd f0, 0x10(r1)
    blt L_801FCE98
    lwz r3, 0x10(r1)
    slwi r0, r6, 20
    add r0, r3, r0
    stw r0, 0x10(r1)
    lfd f1, 0x10(r1)
    b L_801FCEB8
    L_801FCE98:
    addi r0, r6, 0x3e8
    lwz r3, 0x10(r1)
    slwi r0, r0, 20
    lfd f1, lbl_8038B2F8(r0)
    add r0, r3, r0
    stw r0, 0x10(r1)
    lfd f0, 0x10(r1)
    fmul f1, f1, f0
    L_801FCEB8:
    addi r1, r1, 0x30
    blr
}

asm void fn_801FCEC0(void) {
    nofralloc
    stwu r1, -0x20(r1)
    stfd f2, 0x10(r1)
    stfd f1, 0x8(r1)
    lwz r10, 0x10(r1)
    lwz r6, 0x8(r1)
    lwz r5, 0x14(r1)
    clrlwi r8, r10, 1
    clrrwi r0, r6, 31
    lwz r4, 0xc(r1)
    or. r3, r8, r5
    xor r7, r6, r0
    beq L_801FCF14
    lis r6, 0x7ff0
    cmpw r7, r6
    bge L_801FCF14
    neg r3, r5
    or r3, r5, r3
    srwi r3, r3, 31
    or r3, r8, r3
    cmplw r3, r6
    ble L_801FCF28
    L_801FCF14:
    lfd f1, 0x8(r1)
    lfd f0, 0x10(r1)
    fmul f0, f1, f0
    fdiv f1, f0, f0
    b L_801FD1F4
    L_801FCF28:
    cmpw r7, r8
    bgt L_801FCF5C
    blt L_801FCF3C
    cmplw r4, r5
    bge L_801FCF44
    L_801FCF3C:
    lfd f1, 0x8(r1)
    b L_801FD1F4
    L_801FCF44:
    bne L_801FCF5C
    lis r3, lbl_8021CBD0@ha
    rlwinm r0, r0, 4, 28, 28
    addi r3, r3, lbl_8021CBD0@l
    lfdx f1, r3, r0
    b L_801FD1F4
    L_801FCF5C:
    lis r3, 0x10
    cmpw r7, r3
    bge L_801FCFB0
    cmpwi r7, 0x0
    bne L_801FCF90
    mr r3, r4
    li r11, -0x413
    b L_801FCF84
    L_801FCF7C:
    slwi r3, r3, 1
    subi r11, r11, 0x1
    L_801FCF84:
    cmpwi r3, 0x0
    bgt L_801FCF7C
    b L_801FCFB8
    L_801FCF90:
    slwi r3, r7, 11
    li r11, -0x3fe
    b L_801FCFA4
    L_801FCF9C:
    slwi r3, r3, 1
    subi r11, r11, 0x1
    L_801FCFA4:
    cmpwi r3, 0x0
    bgt L_801FCF9C
    b L_801FCFB8
    L_801FCFB0:
    srawi r3, r7, 20
    subi r11, r3, 0x3ff
    L_801FCFB8:
    lis r3, 0x10
    cmpw r8, r3
    bge L_801FD00C
    cmpwi r8, 0x0
    bne L_801FCFEC
    mr r6, r5
    li r3, -0x413
    b L_801FCFE0
    L_801FCFD8:
    slwi r6, r6, 1
    subi r3, r3, 0x1
    L_801FCFE0:
    cmpwi r6, 0x0
    bgt L_801FCFD8
    b L_801FD014
    L_801FCFEC:
    slwi r6, r8, 11
    li r3, -0x3fe
    b L_801FD000
    L_801FCFF8:
    slwi r6, r6, 1
    subi r3, r3, 0x1
    L_801FD000:
    cmpwi r6, 0x0
    bgt L_801FCFF8
    b L_801FD014
    L_801FD00C:
    srawi r3, r8, 20
    subi r3, r3, 0x3ff
    L_801FD014:
    cmpwi r11, -0x3fe
    blt L_801FD028
    clrlwi r6, r7, 12
    oris r9, r6, 0x10
    b L_801FD058
    L_801FD028:
    subfic r9, r11, -0x3fe
    cmpwi r9, 0x1f
    bgt L_801FD04C
    subfic r6, r9, 0x20
    slw r7, r7, r9
    srw r6, r4, r6
    slw r4, r4, r9
    or r9, r7, r6
    b L_801FD058
    L_801FD04C:
    subi r6, r9, 0x20
    slw r9, r4, r6
    li r4, 0x0
    L_801FD058:
    cmpwi r3, -0x3fe
    blt L_801FD06C
    clrlwi r6, r10, 12
    oris r7, r6, 0x10
    b L_801FD09C
    L_801FD06C:
    subfic r10, r3, -0x3fe
    cmpwi r10, 0x1f
    bgt L_801FD090
    subfic r6, r10, 0x20
    slw r7, r8, r10
    srw r6, r5, r6
    slw r5, r5, r10
    or r7, r7, r6
    b L_801FD09C
    L_801FD090:
    subi r6, r10, 0x20
    slw r7, r5, r6
    li r5, 0x0
    L_801FD09C:
    subf. r6, r3, r11
    mtctr r6
    beq L_801FD108
    L_801FD0A8:
    cmplw r4, r5
    subf r8, r7, r9
    subf r10, r5, r4
    bge L_801FD0BC
    subi r8, r8, 0x1
    L_801FD0BC:
    cmpwi r8, 0x0
    bge L_801FD0D8
    srwi r6, r4, 31
    add r4, r4, r4
    add r6, r9, r6
    add r9, r9, r6
    b L_801FD104
    L_801FD0D8:
    or. r4, r8, r10
    bne L_801FD0F4
    lis r3, lbl_8021CBD0@ha
    rlwinm r0, r0, 4, 28, 28
    addi r3, r3, lbl_8021CBD0@l
    lfdx f1, r3, r0
    b L_801FD1F4
    L_801FD0F4:
    srwi r6, r10, 31
    add r4, r10, r10
    add r9, r8, r6
    add r9, r8, r9
    L_801FD104:
    bdnz L_801FD0A8
    L_801FD108:
    cmplw r4, r5
    subf r6, r7, r9
    subf r5, r5, r4
    bge L_801FD11C
    subi r6, r6, 0x1
    L_801FD11C:
    cmpwi r6, 0x0
    blt L_801FD12C
    mr r9, r6
    mr r4, r5
    L_801FD12C:
    or. r5, r9, r4
    bne L_801FD148
    lis r3, lbl_8021CBD0@ha
    rlwinm r0, r0, 4, 28, 28
    addi r3, r3, lbl_8021CBD0@l
    lfdx f1, r3, r0
    b L_801FD1F4
    L_801FD148:
    lis r5, 0x10
    b L_801FD164
    L_801FD150:
    srwi r6, r4, 31
    add r4, r4, r4
    add r6, r9, r6
    subi r3, r3, 0x1
    add r9, r9, r6
    L_801FD164:
    cmpw r9, r5
    blt L_801FD150
    cmpwi r3, -0x3fe
    blt L_801FD194
    addi r3, r3, 0x3ff
    subis r5, r9, 0x10
    slwi r3, r3, 20
    stw r4, 0xc(r1)
    or r3, r5, r3
    or r0, r3, r0
    stw r0, 0x8(r1)
    b L_801FD1F0
    L_801FD194:
    subfic r6, r3, -0x3fe
    cmpwi r6, 0x14
    bgt L_801FD1B8
    subfic r3, r6, 0x20
    srw r4, r4, r6
    slw r3, r9, r3
    sraw r9, r9, r6
    or r3, r4, r3
    b L_801FD1E4
    L_801FD1B8:
    cmpwi r6, 0x1f
    bgt L_801FD1D8
    subfic r5, r6, 0x20
    srw r3, r4, r6
    slw r4, r9, r5
    mr r9, r0
    or r3, r4, r3
    b L_801FD1E4
    L_801FD1D8:
    subi r3, r6, 0x20
    sraw r3, r9, r3
    mr r9, r0
    L_801FD1E4:
    or r0, r9, r0
    stw r3, 0xc(r1)
    stw r0, 0x8(r1)
    L_801FD1F0:
    lfd f1, 0x8(r1)
    L_801FD1F4:
    addi r1, r1, 0x20
    blr
}

asm void fn_801FD1FC(void) {
    nofralloc
    stwu r1, -0x20(r1)
    lis r0, 0x10
    li r8, 0x0
    stfd f1, 0x8(r1)
    lwz r3, 0x8(r1)
    lwz r4, 0xc(r1)
    cmpw r3, r0
    bge L_801FD26C
    clrlwi r0, r3, 1
    or. r0, r0, r4
    bne L_801FD238
    lfd f1, lbl_8038B308(r0)
    lfd f0, lbl_80386BF0(r0)
    fdiv f1, f1, f0
    b L_801FD470
    L_801FD238:
    cmpwi r3, 0x0
    bge L_801FD258
    fsub f1, f1, f1
    lfd f0, lbl_80386BF0(r0)
    li r0, 0x21
    stw r0, lbl_80386BE0(r0)
    fdiv f1, f1, f0
    b L_801FD470
    L_801FD258:
    lfd f0, lbl_8038B310(r0)
    li r8, -0x36
    fmul f0, f1, f0
    stfd f0, 0x8(r1)
    lwz r3, 0x8(r1)
    L_801FD26C:
    lis r0, 0x7ff0
    cmpw r3, r0
    blt L_801FD284
    lfd f0, 0x8(r1)
    fadd f1, f0, f0
    b L_801FD470
    L_801FD284:
    clrlwi r6, r3, 12
    srawi r4, r3, 20
    addis r3, r6, 0x9
    lfd f0, lbl_8038B318(r0)
    addi r5, r3, 0x5f64
    add r8, r4, r8
    rlwinm r3, r5, 0, 11, 11
    addi r0, r6, 0x2
    xoris r3, r3, 0x3ff0
    subi r8, r8, 0x3ff
    or r4, r6, r3
    clrlwi r0, r0, 12
    stw r4, 0x8(r1)
    extrwi r3, r5, 1, 11
    cmpwi r0, 0x3
    lfd f1, 0x8(r1)
    add r8, r8, r3
    fsub f0, f1, f0
    bge L_801FD370
    lfd f1, lbl_80386BF0(r0)
    fcmpu cr0, f0, f1
    bne L_801FD318
    cmpwi r8, 0x0
    bne L_801FD2E8
    b L_801FD470
    L_801FD2E8:
    xoris r3, r8, 0x8000
    lis r0, 0x4330
    stw r3, 0x14(r1)
    lfd f3, lbl_8038B380(r0)
    stw r0, 0x10(r1)
    lfd f0, lbl_8038B328(r0)
    lfd f2, 0x10(r1)
    lfd f1, lbl_8038B320(r0)
    fsub f2, f2, f3
    fmul f0, f0, f2
    fmadd f1, f1, f2, f0
    b L_801FD470
    L_801FD318:
    lfd f3, lbl_8038B338(r0)
    fmul f1, f0, f0
    lfd f2, lbl_8038B330(r0)
    cmpwi r8, 0x0
    fnmsub f2, f3, f0, f2
    fmul f5, f2, f1
    bne L_801FD33C
    fsub f1, f0, f5
    b L_801FD470
    L_801FD33C:
    xoris r3, r8, 0x8000
    lis r0, 0x4330
    stw r3, 0x14(r1)
    lfd f4, lbl_8038B380(r0)
    stw r0, 0x10(r1)
    lfd f1, lbl_8038B328(r0)
    lfd f3, 0x10(r1)
    lfd f2, lbl_8038B320(r0)
    fsub f3, f3, f4
    fnmsub f1, f1, f3, f5
    fsub f0, f1, f0
    fmsub f1, f2, f3, f0
    b L_801FD470
    L_801FD370:
    lfd f1, lbl_8038B340(r0)
    xoris r5, r8, 0x8000
    lis r4, 0x4330
    lis r3, 0x7
    fadd f1, f1, f0
    subis r7, r6, 0x6
    subi r0, r3, 0x47af
    lfd f8, lbl_8038B360(r0)
    lfd f7, lbl_8038B358(r0)
    subf r0, r6, r0
    fdiv f1, f0, f1
    subi r7, r7, 0x147a
    lfd f6, lbl_8038B350(r0)
    or. r7, r7, r0
    lfd f4, lbl_8038B378(r0)
    lfd f3, lbl_8038B370(r0)
    fmul f11, f1, f1
    lfd f5, lbl_8038B348(r0)
    lfd f2, lbl_8038B368(r0)
    stw r5, 0x14(r1)
    lfd f10, lbl_8038B380(r0)
    fmul f12, f11, f11
    stw r4, 0x10(r1)
    lfd f9, 0x10(r1)
    fmadd f7, f8, f12, f7
    fmadd f3, f4, f12, f3
    fmadd f4, f12, f7, f6
    fmadd f2, f12, f3, f2
    fmadd f3, f12, f4, f5
    fmul f2, f12, f2
    fmul f3, f11, f3
    fsub f5, f9, f10
    fadd f3, f3, f2
    ble L_801FD440
    lfd f2, lbl_8038B330(r0)
    cmpwi r8, 0x0
    fmul f2, f2, f0
    fmul f6, f2, f0
    bne L_801FD41C
    fadd f2, f6, f3
    fnmsub f1, f1, f2, f6
    fsub f1, f0, f1
    b L_801FD470
    L_801FD41C:
    lfd f2, lbl_8038B328(r0)
    fadd f3, f6, f3
    lfd f4, lbl_8038B320(r0)
    fmul f2, f2, f5
    fmadd f1, f1, f3, f2
    fsub f1, f6, f1
    fsub f0, f1, f0
    fmsub f1, f4, f5, f0
    b L_801FD470
    L_801FD440:
    cmpwi r8, 0x0
    bne L_801FD454
    fsub f2, f0, f3
    fnmsub f1, f1, f2, f0
    b L_801FD470
    L_801FD454:
    lfd f2, lbl_8038B328(r0)
    fsub f3, f0, f3
    lfd f4, lbl_8038B320(r0)
    fmul f2, f2, f5
    fmsub f1, f1, f3, f2
    fsub f0, f1, f0
    fmsub f1, f4, f5, f0
    L_801FD470:
    addi r1, r1, 0x20
    blr
}

asm void fn_801FD478(void) {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stfd f31, 0xa0(r1)
    psq_st f31, 0xa8(r1), 0, 0
    stfd f30, 0x90(r1)
    psq_st f30, 0x98(r1), 0, 0
    stfd f29, 0x80(r1)
    psq_st f29, 0x88(r1), 0, 0
    stfd f28, 0x70(r1)
    psq_st f28, 0x78(r1), 0, 0
    stfd f27, 0x60(r1)
    psq_st f27, 0x68(r1), 0, 0
    stfd f2, 0x10(r1)
    lis r3, lbl_8021CBE0@ha
    addi r3, r3, lbl_8021CBE0@l
    lwz r5, 0x10(r1)
    stfd f1, 0x8(r1)
    lwz r11, 0x14(r1)
    clrlwi r7, r5, 1
    lwz r0, 0x8(r1)
    or. r4, r7, r11
    lwz r10, 0xc(r1)
    clrlwi r6, r0, 1
    bne L_801FD4E4
    lfd f1, lbl_8038B388(r0)
    b L_801FDC70
    L_801FD4E4:
    lis r4, 0x7ff0
    cmpw r6, r4
    bgt L_801FD524
    subis r4, r6, 0x7ff0
    cmplwi r4, 0x0
    bne L_801FD504
    cmplwi r10, 0x0
    bne L_801FD524
    L_801FD504:
    lis r4, 0x7ff0
    cmpw r7, r4
    bgt L_801FD524
    subis r4, r7, 0x7ff0
    cmplwi r4, 0x0
    bne L_801FD534
    cmplwi r11, 0x0
    beq L_801FD534
    L_801FD524:
    lfd f1, 0x8(r1)
    lfd f0, 0x10(r1)
    fadd f1, f1, f0
    b L_801FDC70
    L_801FD534:
    cmpwi r0, 0x0
    li r4, 0x0
    bge L_801FD5B4
    lis r8, 0x4340
    cmpw r7, r8
    blt L_801FD554
    li r4, 0x2
    b L_801FD5B4
    L_801FD554:
    lis r8, 0x3ff0
    cmpw r7, r8
    blt L_801FD5B4
    srawi r8, r7, 20
    subi r8, r8, 0x3ff
    cmpwi r8, 0x14
    ble L_801FD590
    subfic r8, r8, 0x34
    srw r9, r11, r8
    slw r8, r9, r8
    cmplw r11, r8
    bne L_801FD5B4
    clrlwi r4, r9, 31
    subfic r4, r4, 0x2
    b L_801FD5B4
    L_801FD590:
    cmplwi r11, 0x0
    bne L_801FD5B4
    subfic r8, r8, 0x14
    sraw r9, r7, r8
    slw r8, r9, r8
    cmpw r7, r8
    bne L_801FD5B4
    clrlwi r4, r9, 31
    subfic r4, r4, 0x2
    L_801FD5B4:
    cmplwi r11, 0x0
    bne L_801FD684
    subis r8, r7, 0x7ff0
    cmplwi r8, 0x0
    bne L_801FD620
    subis r0, r6, 0x3ff0
    or. r0, r0, r10
    bne L_801FD5E0
    lfd f0, 0x10(r1)
    fsub f1, f0, f0
    b L_801FDC70
    L_801FD5E0:
    lis r0, 0x3ff0
    cmpw r6, r0
    blt L_801FD604
    cmpwi r5, 0x0
    blt L_801FD5FC
    lfd f1, 0x10(r1)
    b L_801FDC70
    L_801FD5FC:
    lfd f1, lbl_8038B390(r0)
    b L_801FDC70
    L_801FD604:
    cmpwi r5, 0x0
    bge L_801FD618
    lfd f0, 0x10(r1)
    fneg f1, f0
    b L_801FDC70
    L_801FD618:
    lfd f1, lbl_8038B390(r0)
    b L_801FDC70
    L_801FD620:
    subis r8, r7, 0x3ff0
    cmplwi r8, 0x0
    bne L_801FD64C
    cmpwi r5, 0x0
    bge L_801FD644
    lfd f1, lbl_8038B388(r0)
    lfd f0, 0x8(r1)
    fdiv f1, f1, f0
    b L_801FDC70
    L_801FD644:
    lfd f1, 0x8(r1)
    b L_801FDC70
    L_801FD64C:
    subis r8, r5, 0x4000
    cmplwi r8, 0x0
    bne L_801FD664
    lfd f0, 0x8(r1)
    fmul f1, f0, f0
    b L_801FDC70
    L_801FD664:
    subis r8, r5, 0x3fe0
    cmplwi r8, 0x0
    bne L_801FD684
    cmpwi r0, 0x0
    blt L_801FD684
    lfd f1, 0x8(r1)
    bl fn_801FFFF0
    b L_801FDC70
    L_801FD684:
    lfd f0, 0x8(r1)
    cmplwi r10, 0x0
    fabs f1, f0
    stfd f1, 0x48(r1)
    bne L_801FD714
    subis r8, r6, 0x7ff0
    cmplwi r8, 0x0
    beq L_801FD6B8
    cmpwi r6, 0x0
    beq L_801FD6B8
    subis r8, r6, 0x3ff0
    cmplwi r8, 0x0
    bne L_801FD714
    L_801FD6B8:
    cmpwi r5, 0x0
    stfd f1, 0x50(r1)
    bge L_801FD6D0
    lfd f0, lbl_8038B388(r0)
    fdiv f0, f0, f1
    stfd f0, 0x50(r1)
    L_801FD6D0:
    cmpwi r0, 0x0
    bge L_801FD70C
    subis r0, r6, 0x3ff0
    or. r0, r0, r4
    bne L_801FD6F8
    lfd f0, 0x50(r1)
    fsub f0, f0, f0
    fdiv f0, f0, f0
    stfd f0, 0x50(r1)
    b L_801FD70C
    L_801FD6F8:
    cmpwi r4, 0x1
    bne L_801FD70C
    lfd f0, 0x50(r1)
    fneg f0, f0
    stfd f0, 0x50(r1)
    L_801FD70C:
    lfd f1, 0x50(r1)
    b L_801FDC70
    L_801FD714:
    srawi r8, r0, 31
    addi r0, r8, 0x1
    or. r8, r0, r4
    bne L_801FD738
    lis r3, lbl_80385AA8@ha
    li r0, 0x21
    stw r0, lbl_80386BE0(r0)
    lfs f1, lbl_80385AA8@l(r3)
    b L_801FDC70
    L_801FD738:
    lis r8, 0x41e0
    cmpw r7, r8
    ble L_801FD844
    lis r3, 0x43f0
    cmpw r7, r3
    ble L_801FD798
    lis r3, 0x3ff0
    subi r7, r3, 0x1
    cmpw r6, r7
    bgt L_801FD778
    cmpwi r5, 0x0
    bge L_801FD770
    lfd f1, lbl_8038B398(r0)
    b L_801FDC70
    L_801FD770:
    lfd f1, lbl_8038B390(r0)
    b L_801FDC70
    L_801FD778:
    cmpw r6, r3
    blt L_801FD798
    cmpwi r5, 0x0
    ble L_801FD790
    lfd f1, lbl_8038B398(r0)
    b L_801FDC70
    L_801FD790:
    lfd f1, lbl_8038B390(r0)
    b L_801FDC70
    L_801FD798:
    lis r3, 0x3ff0
    subi r7, r3, 0x1
    cmpw r6, r7
    bge L_801FD7C0
    cmpwi r5, 0x0
    bge L_801FD7B8
    lfd f1, lbl_8038B398(r0)
    b L_801FDC70
    L_801FD7B8:
    lfd f1, lbl_8038B390(r0)
    b L_801FDC70
    L_801FD7C0:
    cmpw r6, r3
    ble L_801FD7E0
    cmpwi r5, 0x0
    ble L_801FD7D8
    lfd f1, lbl_8038B398(r0)
    b L_801FDC70
    L_801FD7D8:
    lfd f1, lbl_8038B390(r0)
    b L_801FDC70
    L_801FD7E0:
    lfd f2, 0x8(r1)
    li r3, 0x0
    lfd f0, lbl_8038B388(r0)
    lfd f1, lbl_8038B3B0(r0)
    fsub f6, f2, f0
    lfd f0, lbl_8038B3A8(r0)
    lfd f2, lbl_8038B3B8(r0)
    lfd f3, lbl_8038B3A0(r0)
    fnmsub f4, f1, f6, f0
    lfd f0, lbl_8038B3C8(r0)
    lfd f1, lbl_8038B3C0(r0)
    fmul f5, f6, f6
    stfd f6, 0x28(r1)
    fnmsub f3, f6, f4, f3
    fmul f2, f2, f6
    fmul f3, f5, f3
    fmul f0, f0, f3
    fmsub f1, f1, f6, f0
    fadd f0, f2, f1
    stfd f0, 0x30(r1)
    stw r3, 0x34(r1)
    lfd f0, 0x30(r1)
    fsub f0, f0, f2
    fsub f0, f1, f0
    b L_801FDA2C
    L_801FD844:
    lis r5, 0x10
    li r10, 0x0
    cmpw r6, r5
    bge L_801FD86C
    lfd f1, 0x48(r1)
    li r10, -0x35
    lfd f0, lbl_8038B3D0(r0)
    fmul f0, f1, f0
    stfd f0, 0x48(r1)
    lwz r6, 0x48(r1)
    L_801FD86C:
    lis r5, 0x4
    clrlwi r8, r6, 12
    subi r5, r5, 0x6772
    srawi r6, r6, 20
    cmpw r8, r5
    oris r7, r8, 0x3ff0
    add r10, r6, r10
    subi r10, r10, 0x3ff
    bgt L_801FD898
    li r11, 0x0
    b L_801FD8BC
    L_801FD898:
    lis r5, 0xc
    subi r5, r5, 0x4986
    cmpw r8, r5
    bge L_801FD8B0
    li r11, 0x1
    b L_801FD8BC
    L_801FD8B0:
    subis r7, r7, 0x10
    li r11, 0x0
    addi r10, r10, 0x1
    L_801FD8BC:
    stw r7, 0x48(r1)
    srawi r5, r7, 1
    slwi r9, r11, 3
    addi r6, r3, 0x0
    lfd f30, 0x48(r1)
    oris r8, r5, 0x2000
    lfdx f5, r6, r9
    addi r7, r3, 0x20
    lfd f1, lbl_8038B390(r0)
    xoris r6, r10, 0x8000
    fadd f0, f30, f5
    lfd f2, lbl_8038B388(r0)
    lis r5, 0x4330
    addi r10, r3, 0x10
    fsub f31, f30, f5
    lfd f4, lbl_8038B400(r0)
    fdiv f28, f2, f0
    lfd f0, lbl_8038B3F8(r0)
    lfd f3, lbl_8038B3F0(r0)
    addis r8, r8, 0x8
    slwi r3, r11, 18
    stfd f1, 0x18(r1)
    fmul f1, f31, f28
    add r3, r8, r3
    stw r3, 0x18(r1)
    li r3, 0x0
    lfd f2, lbl_8038B3E8(r0)
    lfd f12, 0x18(r1)
    fmul f27, f1, f1
    stfd f1, 0x20(r1)
    lfd f11, lbl_8038B3E0(r0)
    stw r3, 0x24(r1)
    fsub f13, f12, f5
    lfd f9, lbl_8038B3D8(r0)
    fmadd f4, f4, f27, f0
    lfd f29, 0x20(r1)
    lfd f10, lbl_8038B408(r0)
    fmul f0, f29, f29
    lfd f5, lbl_8038B420(r0)
    lfd f6, lbl_8038B418(r0)
    fmadd f3, f27, f4, f3
    lfd f8, lbl_8038B410(r0)
    lfdx f7, r7, r9
    fnmsub f31, f29, f12, f31
    stw r6, 0x5c(r1)
    lfd f4, lbl_8038B490(r0)
    fmadd f12, f27, f3, f2
    stw r5, 0x58(r1)
    lfdx f2, r10, r9
    fsub f30, f30, f13
    lfd f3, 0x58(r1)
    fmul f13, f27, f27
    fmadd f11, f27, f12, f11
    fnmsub f12, f29, f30, f31
    fmadd f9, f27, f11, f9
    fmul f27, f28, f12
    fmul f12, f13, f9
    fadd f11, f29, f1
    fadd f9, f10, f0
    fsub f3, f3, f4
    fmadd f12, f27, f11, f12
    stfd f3, 0x28(r1)
    fadd f4, f9, f12
    stfd f4, 0x18(r1)
    stw r3, 0x1c(r1)
    lfd f9, 0x18(r1)
    fsub f4, f9, f10
    fmul f10, f29, f9
    fsub f0, f4, f0
    fsub f0, f12, f0
    fmul f0, f0, f1
    fmadd f4, f27, f9, f0
    fadd f0, f10, f4
    stfd f0, 0x40(r1)
    stw r3, 0x44(r1)
    lfd f1, 0x40(r1)
    fsub f0, f1, f10
    fmul f8, f8, f1
    fsub f0, f4, f0
    fmul f0, f5, f0
    fmadd f0, f6, f1, f0
    fadd f1, f7, f0
    fadd f0, f8, f1
    fadd f0, f0, f2
    fadd f0, f3, f0
    stfd f0, 0x30(r1)
    stw r3, 0x34(r1)
    lfd f0, 0x30(r1)
    fsub f0, f0, f3
    fsub f0, f0, f2
    fsub f0, f0, f8
    fsub f0, f1, f0
    L_801FDA2C:
    subi r3, r4, 0x1
    lfd f31, lbl_8038B388(r0)
    or. r0, r0, r3
    bne L_801FDA40
    lfd f31, lbl_8038B428(r0)
    L_801FDA40:
    lfd f1, 0x10(r1)
    li r3, 0x0
    lfd f3, 0x30(r1)
    lis r0, 0x4090
    stfd f1, 0x38(r1)
    fmul f0, f1, f0
    stw r3, 0x3c(r1)
    lfd f2, 0x38(r1)
    fsub f1, f1, f2
    fmul f2, f2, f3
    fmadd f12, f3, f1, f0
    stfd f2, 0x40(r1)
    fadd f0, f12, f2
    stfd f0, 0x50(r1)
    lwz r6, 0x50(r1)
    lwz r5, 0x54(r1)
    cmpw r6, r0
    blt L_801FDAC8
    subis r0, r6, 0x4090
    or. r0, r0, r5
    beq L_801FDAA4
    lfd f1, lbl_8038B430(r0)
    fmul f0, f1, f31
    fmul f1, f1, f0
    b L_801FDC70
    L_801FDAA4:
    lfd f1, lbl_8038B438(r0)
    fsub f0, f0, f2
    fadd f1, f1, f12
    fcmpo cr0, f1, f0
    ble L_801FDB1C
    lfd f1, lbl_8038B430(r0)
    fmul f0, f1, f31
    fmul f1, f1, f0
    b L_801FDC70
    L_801FDAC8:
    lis r3, 0x4091
    clrlwi r4, r6, 1
    subi r0, r3, 0x3400
    cmpw r4, r0
    blt L_801FDB1C
    addis r3, r6, 0x3f6f
    addi r0, r3, 0x3400
    or. r0, r0, r5
    beq L_801FDAFC
    lfd f1, lbl_8038B440(r0)
    fmul f0, f1, f31
    fmul f1, f1, f0
    b L_801FDC70
    L_801FDAFC:
    fsub f0, f0, f2
    fcmpo cr0, f12, f0
    cror eq, lt, eq
    bne L_801FDB1C
    lfd f1, lbl_8038B440(r0)
    fmul f0, f1, f31
    fmul f1, f1, f0
    b L_801FDC70
    L_801FDB1C:
    clrlwi r3, r6, 1
    lis r0, 0x3fe0
    cmpw r3, r0
    extrwi r4, r6, 11, 1
    li r3, 0x0
    ble L_801FDB94
    lis r3, 0x10
    subi r0, r4, 0x3fe
    sraw r0, r3, r0
    lfd f0, lbl_8038B390(r0)
    add r7, r6, r0
    subi r3, r3, 0x1
    clrlwi r0, r7, 1
    stfd f0, 0x28(r1)
    srawi r4, r0, 20
    clrlwi r0, r7, 12
    subi r5, r4, 0x3ff
    cmpwi r6, 0x0
    sraw r4, r3, r5
    oris r3, r0, 0x10
    andc r4, r7, r4
    subfic r0, r5, 0x14
    stw r4, 0x28(r1)
    sraw r3, r3, r0
    bge L_801FDB84
    neg r3, r3
    L_801FDB84:
    lfd f1, 0x40(r1)
    lfd f0, 0x28(r1)
    fsub f0, f1, f0
    stfd f0, 0x40(r1)
    L_801FDB94:
    lfd f2, 0x40(r1)
    li r0, 0x0
    lfd f1, lbl_8038B458(r0)
    slwi r4, r3, 20
    fadd f0, f12, f2
    lfd f10, lbl_8038B448(r0)
    lfd f9, lbl_8038B450(r0)
    lfd f6, lbl_8038B480(r0)
    stfd f0, 0x28(r1)
    lfd f5, lbl_8038B478(r0)
    stw r0, 0x2c(r1)
    lfd f0, lbl_8038B470(r0)
    lfd f11, 0x28(r1)
    lfd f4, lbl_8038B468(r0)
    fsub f8, f11, f2
    lfd f3, lbl_8038B460(r0)
    fmul f7, f1, f11
    lfd f2, lbl_8038B488(r0)
    lfd f1, lbl_8038B388(r0)
    fsub f8, f12, f8
    fmul f10, f10, f11
    fmadd f11, f9, f8, f7
    fadd f9, f10, f11
    fmul f7, f9, f9
    stfd f9, 0x50(r1)
    fsub f8, f9, f10
    fmadd f5, f6, f7, f5
    stfd f7, 0x28(r1)
    fsub f6, f11, f8
    fmadd f5, f7, f5, f0
    fmadd f0, f9, f6, f6
    fmadd f4, f7, f5, f4
    fmadd f3, f7, f4, f3
    fmul f3, f7, f3
    fsub f4, f9, f3
    fmul f3, f9, f4
    stfd f4, 0x30(r1)
    fsub f2, f4, f2
    fdiv f2, f3, f2
    fsub f0, f2, f0
    fsub f0, f0, f9
    fsub f1, f1, f0
    stfd f1, 0x50(r1)
    lwz r0, 0x50(r1)
    add r0, r0, r4
    srawi. r0, r0, 20
    bgt L_801FDC5C
    bl fn_801FF870
    stfd f1, 0x50(r1)
    b L_801FDC68
    L_801FDC5C:
    lwz r0, 0x50(r1)
    add r0, r0, r4
    stw r0, 0x50(r1)
    L_801FDC68:
    lfd f0, 0x50(r1)
    fmul f1, f31, f0
    L_801FDC70:
    psq_l f31, 0xa8(r1), 0, 0
    lfd f31, 0xa0(r1)
    psq_l f30, 0x98(r1), 0, 0
    lfd f30, 0x90(r1)
    psq_l f29, 0x88(r1), 0, 0
    lfd f29, 0x80(r1)
    psq_l f28, 0x78(r1), 0, 0
    lfd f28, 0x70(r1)
    psq_l f27, 0x68(r1), 0, 0
    lwz r0, 0xb4(r1)
    lfd f27, 0x60(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void fn_801FDCA8(void) {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    lis r4, 0x3fe9
    stw r0, 0x64(r1)
    addi r0, r4, 0x21fb
    stw r31, 0x5c(r1)
    stfd f1, 0x8(r1)
    lwz r31, 0x8(r1)
    stw r30, 0x58(r1)
    mr r30, r3
    clrlwi r6, r31, 1
    cmpw r6, r0
    bgt L_801FDCF0
    stfd f1, 0x0(r30)
    li r3, 0x0
    lfd f0, lbl_8038B498(r0)
    stfd f0, 0x8(r30)
    b L_801FE030
    L_801FDCF0:
    lis r3, 0x4003
    subi r0, r3, 0x2684
    cmpw r6, r0
    bge L_801FDDD8
    cmpwi r31, 0x0
    ble L_801FDD70
    lfd f0, lbl_8038B4A0(r0)
    subis r0, r6, 0x3ff9
    cmplwi r0, 0x21fb
    fsub f2, f1, f0
    stfd f2, 0x10(r1)
    beq L_801FDD40
    lfd f1, lbl_8038B4A8(r0)
    fsub f0, f2, f1
    stfd f0, 0x0(r30)
    lfd f0, 0x0(r30)
    fsub f0, f2, f0
    fsub f0, f0, f1
    stfd f0, 0x8(r30)
    b L_801FDD68
    L_801FDD40:
    lfd f0, lbl_8038B4B0(r0)
    lfd f1, lbl_8038B4B8(r0)
    fsub f2, f2, f0
    fsub f0, f2, f1
    stfd f2, 0x10(r1)
    stfd f0, 0x0(r30)
    lfd f0, 0x0(r30)
    fsub f0, f2, f0
    fsub f0, f0, f1
    stfd f0, 0x8(r30)
    L_801FDD68:
    li r3, 0x1
    b L_801FE030
    L_801FDD70:
    lfd f0, lbl_8038B4A0(r0)
    subis r0, r6, 0x3ff9
    cmplwi r0, 0x21fb
    fadd f2, f0, f1
    stfd f2, 0x10(r1)
    beq L_801FDDA8
    lfd f1, lbl_8038B4A8(r0)
    fadd f0, f1, f2
    stfd f0, 0x0(r30)
    lfd f0, 0x0(r30)
    fsub f0, f2, f0
    fadd f0, f1, f0
    stfd f0, 0x8(r30)
    b L_801FDDD0
    L_801FDDA8:
    lfd f0, lbl_8038B4B0(r0)
    lfd f1, lbl_8038B4B8(r0)
    fadd f2, f2, f0
    fadd f0, f1, f2
    stfd f2, 0x10(r1)
    stfd f0, 0x0(r30)
    lfd f0, 0x0(r30)
    fsub f0, f2, f0
    fadd f0, f1, f0
    stfd f0, 0x8(r30)
    L_801FDDD0:
    li r3, -0x1
    b L_801FE030
    L_801FDDD8:
    lis r3, 0x4139
    addi r0, r3, 0x21fb
    cmpw r6, r0
    bgt L_801FDF20
    fabs f4, f1
    lis r0, 0x4330
    lfd f1, lbl_8038B4C8(r0)
    lfd f0, lbl_8038B4C0(r0)
    stw r0, 0x38(r1)
    fmadd f2, f1, f4, f0
    lfd f3, lbl_8038B4E8(r0)
    lfd f1, lbl_8038B4A0(r0)
    lfd f0, lbl_8038B4A8(r0)
    fctiwz f2, f2
    stfd f2, 0x30(r1)
    lwz r3, 0x34(r1)
    xoris r0, r3, 0x8000
    cmpwi r3, 0x20
    stw r0, 0x3c(r1)
    lfd f2, 0x38(r1)
    fsub f5, f2, f3
    fnmsub f4, f1, f5, f4
    fmul f1, f0, f5
    bge L_801FDE60
    lis r4, lbl_8021CD18@ha
    slwi r0, r3, 2
    addi r4, r4, lbl_8021CD18@l
    add r4, r4, r0
    lwz r0, -0x4(r4)
    cmpw r6, r0
    beq L_801FDE60
    fsub f0, f4, f1
    stfd f0, 0x0(r30)
    b L_801FDEE4
    L_801FDE60:
    fsub f0, f4, f1
    srawi r4, r6, 20
    stfd f0, 0x0(r30)
    lwz r0, 0x0(r30)
    extrwi r0, r0, 11, 1
    subf r0, r0, r4
    cmpwi r0, 0x10
    ble L_801FDEE4
    lfd f0, lbl_8038B4B0(r0)
    fmr f3, f4
    lfd f1, lbl_8038B4B8(r0)
    fmul f2, f0, f5
    fsub f4, f4, f2
    fsub f0, f3, f4
    fsub f0, f0, f2
    fmsub f1, f1, f5, f0
    fsub f0, f4, f1
    stfd f0, 0x0(r30)
    lwz r0, 0x0(r30)
    extrwi r0, r0, 11, 1
    subf r0, r0, r4
    cmpwi r0, 0x31
    ble L_801FDEE4
    lfd f0, lbl_8038B4D0(r0)
    fmr f2, f4
    lfd f1, lbl_8038B4D8(r0)
    fmul f3, f0, f5
    fsub f4, f4, f3
    fsub f0, f2, f4
    fsub f0, f0, f3
    fmsub f1, f1, f5, f0
    fsub f0, f4, f1
    stfd f0, 0x0(r30)
    L_801FDEE4:
    lfd f0, 0x0(r30)
    cmpwi r31, 0x0
    fsub f0, f4, f0
    fsub f0, f0, f1
    stfd f0, 0x8(r30)
    bge L_801FE030
    lfd f0, 0x0(r30)
    neg r3, r3
    fneg f0, f0
    stfd f0, 0x0(r30)
    lfd f0, 0x8(r30)
    fneg f0, f0
    stfd f0, 0x8(r30)
    b L_801FE030
    b L_801FE030
    L_801FDF20:
    lis r0, 0x7ff0
    cmpw r6, r0
    blt L_801FDF40
    fsub f0, f1, f1
    li r3, 0x0
    stfd f0, 0x8(r30)
    stfd f0, 0x0(r30)
    b L_801FE030
    L_801FDF40:
    srawi r3, r6, 20
    lis r0, 0x4330
    subi r5, r3, 0x416
    lwz r4, 0xc(r1)
    slwi r3, r5, 20
    stw r0, 0x30(r1)
    subf r3, r3, r6
    lfd f5, lbl_8038B4E8(r0)
    stw r4, 0x14(r1)
    addi r4, r1, 0x30
    lfd f4, lbl_8038B4E0(r0)
    li r6, 0x3
    stw r3, 0x10(r1)
    lfd f1, lbl_8038B498(r0)
    lfd f3, 0x10(r1)
    stw r0, 0x48(r1)
    fctiwz f0, f3
    stfd f0, 0x38(r1)
    lwz r0, 0x3c(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x34(r1)
    lfd f0, 0x30(r1)
    fsub f2, f0, f5
    fsub f0, f3, f2
    stfd f2, 0x18(r1)
    fmul f3, f4, f0
    fctiwz f0, f3
    stfd f3, 0x10(r1)
    stfd f0, 0x40(r1)
    lwz r0, 0x44(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x4c(r1)
    lfd f0, 0x48(r1)
    fsub f2, f0, f5
    fsub f0, f3, f2
    stfd f2, 0x20(r1)
    fmul f0, f4, f0
    stfd f0, 0x10(r1)
    stfd f0, 0x28(r1)
    b L_801FDFE8
    L_801FDFE0:
    subi r4, r4, 0x8
    subi r6, r6, 0x1
    L_801FDFE8:
    lfd f0, -0x8(r4)
    fcmpu cr0, f1, f0
    beq L_801FDFE0
    lis r3, lbl_8021CC10@ha
    mr r4, r30
    addi r8, r3, lbl_8021CC10@l
    li r7, 0x2
    addi r3, r1, 0x18
    bl fn_801FE13C
    cmpwi r31, 0x0
    bge L_801FE030
    lfd f0, 0x0(r30)
    neg r3, r3
    fneg f0, f0
    stfd f0, 0x0(r30)
    lfd f0, 0x8(r30)
    fneg f0, f0
    stfd f0, 0x8(r30)
    L_801FE030:
    lwz r0, 0x64(r1)
    lwz r31, 0x5c(r1)
    lwz r30, 0x58(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_801FE048(void) {
    nofralloc
    stwu r1, -0x20(r1)
    lis r0, 0x3e40
    stfd f1, 0x8(r1)
    lwz r3, 0x8(r1)
    clrlwi r4, r3, 1
    cmpw r4, r0
    bge L_801FE080
    fctiwz f0, f1
    stfd f0, 0x18(r1)
    lwz r0, 0x1c(r1)
    cmpwi r0, 0x0
    bne L_801FE080
    lfd f1, lbl_8038B4F0(r0)
    b L_801FE134
    L_801FE080:
    lfd f6, 0x8(r1)
    lis r3, 0x3fd3
    addi r0, r3, 0x3333
    lfd f5, lbl_8038B520(r0)
    fmul f7, f6, f6
    lfd f0, lbl_8038B518(r0)
    lfd f4, lbl_8038B510(r0)
    cmpw r4, r0
    lfd f3, lbl_8038B508(r0)
    lfd f1, lbl_8038B500(r0)
    fmadd f5, f5, f7, f0
    lfd f0, lbl_8038B4F8(r0)
    fmadd f4, f7, f5, f4
    fmadd f3, f7, f4, f3
    fmadd f1, f7, f3, f1
    fmadd f0, f7, f1, f0
    fmul f4, f7, f0
    bge L_801FE0E4
    fmul f0, f6, f2
    lfd f1, lbl_8038B528(r0)
    lfd f2, lbl_8038B4F0(r0)
    fmsub f0, f7, f4, f0
    fmsub f0, f1, f7, f0
    fsub f1, f2, f0
    b L_801FE134
    L_801FE0E4:
    lis r0, 0x3fe9
    cmpw r4, r0
    ble L_801FE0FC
    lfd f0, lbl_8038B530(r0)
    stfd f0, 0x10(r1)
    b L_801FE10C
    L_801FE0FC:
    subis r3, r4, 0x20
    li r0, 0x0
    stw r3, 0x10(r1)
    stw r0, 0x14(r1)
    L_801FE10C:
    lfd f0, 0x8(r1)
    lfd f3, 0x10(r1)
    fmul f0, f0, f2
    lfd f1, lbl_8038B528(r0)
    lfd f2, lbl_8038B4F0(r0)
    fmsub f1, f1, f7, f3
    fmsub f0, f7, f4, f0
    fsub f2, f2, f3
    fsub f0, f1, f0
    fsub f1, f2, f0
    L_801FE134:
    addi r1, r1, 0x20
    blr
}

asm void fn_801FE13C(void) {
    nofralloc
    stwu r1, -0x2d0(r1)
    mflr r0
    stw r0, 0x2d4(r1)
    addi r11, r1, 0x2d0
    bl _savefpr_25
    stmw r16, 0x258(r1)
    lis r9, 0x2aab
    mr r23, r7
    subi r0, r5, 0x3
    lis r10, lbl_8021CD98@ha
    subi r7, r9, 0x5555
    slwi r9, r23, 2
    mulhw r0, r7, r0
    addi r7, r10, lbl_8021CD98@l
    lwzx r28, r7, r9
    mr r21, r3
    mr r22, r4
    mr r24, r8
    srawi r0, r0, 2
    subi r30, r6, 0x1
    srwi r3, r0, 31
    add. r29, r0, r3
    bge L_801FE19C
    li r29, 0x0
    L_801FE19C:
    addi r0, r29, 0x1
    add. r7, r30, r28
    mulli r4, r0, 0x18
    subf r6, r30, r29
    lfd f1, lbl_8038B570(r0)
    slwi r3, r6, 2
    subf r26, r4, r5
    addi r0, r7, 0x1
    add r4, r24, r3
    addi r5, r1, 0x198
    lis r3, 0x4330
    mtctr r0
    blt L_801FE20C
    L_801FE1D0:
    cmpwi r6, 0x0
    bge L_801FE1E0
    lfd f0, lbl_8038B538(r0)
    b L_801FE1F8
    L_801FE1E0:
    lwz r0, 0x0(r4)
    stw r3, 0x238(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x23c(r1)
    lfd f0, 0x238(r1)
    fsub f0, f0, f1
    L_801FE1F8:
    stfd f0, 0x0(r5)
    addi r5, r5, 0x8
    addi r4, r4, 0x4
    addi r6, r6, 0x1
    bdnz L_801FE1D0
    L_801FE20C:
    addi r5, r1, 0x58
    li r7, 0x0
    b L_801FE370
    L_801FE218:
    cmpwi r30, 0x0
    lfd f4, lbl_8038B538(r0)
    li r6, 0x0
    blt L_801FE364
    addi r0, r30, 0x1
    subi r9, r30, 0x8
    cmpwi r0, 0x8
    ble L_801FE320
    addi r8, r9, 0x8
    mr r4, r21
    srwi r8, r8, 3
    add r0, r30, r7
    addi r3, r1, 0x198
    mtctr r8
    cmpwi r9, 0x0
    blt L_801FE320
    L_801FE258:
    subf r8, r6, r0
    addi r9, r6, 0x1
    slwi r10, r8, 3
    lfd f1, 0x0(r4)
    lfdx f0, r3, r10
    subf r9, r9, r0
    slwi r10, r9, 3
    addi r8, r6, 0x2
    fmadd f4, f1, f0, f4
    subf r9, r8, r0
    addi r8, r6, 0x3
    lfd f1, 0x8(r4)
    lfdx f0, r3, r10
    subf r8, r8, r0
    fmadd f4, f1, f0, f4
    slwi r9, r9, 3
    lfd f1, 0x10(r4)
    slwi r10, r8, 3
    lfdx f0, r3, r9
    addi r8, r6, 0x4
    fmadd f4, f1, f0, f4
    lfd f1, 0x18(r4)
    lfdx f0, r3, r10
    subf r9, r8, r0
    slwi r10, r9, 3
    addi r8, r6, 0x5
    fmadd f4, f1, f0, f4
    lfd f2, 0x20(r4)
    lfdx f0, r3, r10
    subf r8, r8, r0
    slwi r10, r8, 3
    addi r9, r6, 0x6
    fmadd f4, f2, f0, f4
    subf r9, r9, r0
    slwi r9, r9, 3
    lfd f1, 0x28(r4)
    lfdx f0, r3, r10
    addi r8, r6, 0x7
    fmadd f4, f1, f0, f4
    subf r8, r8, r0
    slwi r8, r8, 3
    lfd f3, 0x30(r4)
    lfdx f2, r3, r9
    addi r6, r6, 0x8
    lfd f1, 0x38(r4)
    fmadd f4, f3, f2, f4
    lfdx f0, r3, r8
    addi r4, r4, 0x40
    fmadd f4, f1, f0, f4
    bdnz L_801FE258
    L_801FE320:
    addi r0, r30, 0x1
    slwi r3, r6, 3
    subf r0, r6, r0
    add r8, r30, r7
    add r4, r21, r3
    addi r3, r1, 0x198
    mtctr r0
    cmpw r6, r30
    bgt L_801FE364
    L_801FE344:
    subf r0, r6, r8
    lfd f1, 0x0(r4)
    slwi r0, r0, 3
    addi r4, r4, 0x8
    lfdx f0, r3, r0
    addi r6, r6, 0x1
    fmadd f4, f1, f0, f4
    bdnz L_801FE344
    L_801FE364:
    stfd f4, 0x0(r5)
    addi r5, r5, 0x8
    addi r7, r7, 0x1
    L_801FE370:
    cmpw r7, r28
    ble L_801FE218
    subfic r18, r26, 0x18
    lfd f26, lbl_8038B540(r0)
    lfd f27, lbl_8038B570(r0)
    addi r16, r1, 0x8
    lfd f28, lbl_8038B548(r0)
    mr r31, r28
    lfd f29, lbl_8038B558(r0)
    subfic r17, r26, 0x17
    lfd f30, lbl_8038B550(r0)
    addi r20, r1, 0x198
    lfd f31, lbl_8038B538(r0)
    lis r19, 0x4330
    L_801FE3A8:
    slwi r0, r31, 3
    addi r5, r1, 0x58
    add r5, r5, r0
    cmpwi r31, 0x0
    lfd f1, 0x0(r5)
    mr r4, r16
    mr r3, r31
    ble L_801FE4B0
    srwi. r0, r31, 1
    mtctr r0
    beq L_801FE464
    L_801FE3D4:
    fmul f3, f26, f1
    stw r19, 0x240(r1)
    lfd f0, -0x8(r5)
    fctiwz f2, f3
    stfd f2, 0x238(r1)
    lwz r0, 0x23c(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x244(r1)
    lfd f2, 0x240(r1)
    fsub f3, f2, f27
    stw r19, 0x240(r1)
    fnmsub f2, f28, f3, f1
    fadd f1, f3, f0
    lfdu f0, -0x10(r5)
    fctiwz f2, f2
    fmul f3, f26, f1
    stfd f2, 0x248(r1)
    fctiwz f2, f3
    lwz r0, 0x24c(r1)
    stw r0, 0x0(r4)
    stfd f2, 0x238(r1)
    lwz r0, 0x23c(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x244(r1)
    lfd f2, 0x240(r1)
    fsub f3, f2, f27
    fnmsub f2, f28, f3, f1
    fadd f1, f3, f0
    fctiwz f2, f2
    stfd f2, 0x248(r1)
    lwz r0, 0x24c(r1)
    stw r0, 0x4(r4)
    addi r4, r4, 0x8
    bdnz L_801FE3D4
    andi. r3, r3, 0x1
    beq L_801FE4B0
    L_801FE464:
    mtctr r3
    L_801FE468:
    fmul f3, f26, f1
    stw r19, 0x240(r1)
    lfdu f0, -0x8(r5)
    fctiwz f2, f3
    stfd f2, 0x238(r1)
    lwz r0, 0x23c(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x244(r1)
    lfd f2, 0x240(r1)
    fsub f3, f2, f27
    fnmsub f2, f28, f3, f1
    fadd f1, f3, f0
    fctiwz f2, f2
    stfd f2, 0x248(r1)
    lwz r0, 0x24c(r1)
    stw r0, 0x0(r4)
    addi r4, r4, 0x4
    bdnz L_801FE468
    L_801FE4B0:
    mr r3, r26
    bl fn_801FF870
    fmr f25, f1
    fmul f1, f29, f25
    bl fn_801FF69C
    fnmsub f25, f30, f1, f25
    stw r19, 0x240(r1)
    cmpwi r26, 0x0
    li r25, 0x0
    fctiwz f0, f25
    stfd f0, 0x248(r1)
    lwz r27, 0x24c(r1)
    xoris r0, r27, 0x8000
    stw r0, 0x244(r1)
    lfd f0, 0x240(r1)
    fsub f0, f0, f27
    fsub f25, f25, f0
    ble L_801FE528
    slwi r3, r31, 2
    addi r4, r1, 0x8
    subi r5, r3, 0x4
    lwzx r3, r4, r5
    sraw r6, r3, r18
    slw r0, r6, r18
    subf r0, r0, r3
    add r27, r27, r6
    stwx r0, r4, r5
    lwzx r0, r4, r5
    sraw r25, r0, r17
    b L_801FE558
    L_801FE528:
    bne L_801FE544
    slwi r4, r31, 2
    addi r3, r1, 0x8
    subi r0, r4, 0x4
    lwzx r0, r3, r0
    srawi r25, r0, 23
    b L_801FE558
    L_801FE544:
    lfd f0, lbl_8038B560(r0)
    fcmpo cr0, f25, f0
    cror eq, gt, eq
    bne L_801FE558
    li r25, 0x2
    L_801FE558:
    cmpwi r25, 0x0
    ble L_801FE62C
    lis r5, 0x100
    mr r6, r16
    li r0, 0x0
    subi r4, r5, 0x1
    mtctr r31
    cmpwi r31, 0x0
    addi r27, r27, 0x1
    ble L_801FE5B4
    L_801FE580:
    cmpwi r0, 0x0
    lwz r3, 0x0(r6)
    bne L_801FE5A4
    cmpwi r3, 0x0
    beq L_801FE5AC
    subf r3, r3, r5
    li r0, 0x1
    stw r3, 0x0(r6)
    b L_801FE5AC
    L_801FE5A4:
    subf r3, r3, r4
    stw r3, 0x0(r6)
    L_801FE5AC:
    addi r6, r6, 0x4
    bdnz L_801FE580
    L_801FE5B4:
    cmpwi r26, 0x0
    ble L_801FE608
    cmpwi r26, 0x2
    beq L_801FE5F0
    bge L_801FE608
    cmpwi r26, 0x1
    bge L_801FE5D4
    b L_801FE608
    L_801FE5D4:
    slwi r3, r31, 2
    addi r5, r1, 0x8
    subi r4, r3, 0x4
    lwzx r3, r5, r4
    clrlwi r3, r3, 9
    stwx r3, r5, r4
    b L_801FE608
    L_801FE5F0:
    slwi r3, r31, 2
    addi r5, r1, 0x8
    subi r4, r3, 0x4
    lwzx r3, r5, r4
    clrlwi r3, r3, 10
    stwx r3, r5, r4
    L_801FE608:
    cmpwi r25, 0x2
    bne L_801FE62C
    lfd f1, lbl_8038B568(r0)
    cmpwi r0, 0x0
    fsub f25, f1, f25
    beq L_801FE62C
    mr r3, r26
    bl fn_801FF870
    fsub f25, f25, f1
    L_801FE62C:
    fcmpu cr0, f31, f25
    bne L_801FE894
    subi r3, r31, 0x1
    addi r4, r1, 0x8
    cmpw r3, r28
    li r5, 0x0
    slwi r0, r3, 2
    addi r3, r3, 0x1
    add r4, r4, r0
    subf r3, r28, r3
    blt L_801FE6C8
    srwi. r0, r3, 3
    mtctr r0
    beq L_801FE6B4
    L_801FE664:
    lwz r0, 0x0(r4)
    or r5, r5, r0
    lwz r0, -0x4(r4)
    or r5, r5, r0
    lwz r0, -0x8(r4)
    or r5, r5, r0
    lwz r0, -0xc(r4)
    or r5, r5, r0
    lwz r0, -0x10(r4)
    or r5, r5, r0
    lwz r0, -0x14(r4)
    or r5, r5, r0
    lwz r0, -0x18(r4)
    or r5, r5, r0
    lwz r0, -0x1c(r4)
    subi r4, r4, 0x20
    or r5, r5, r0
    bdnz L_801FE664
    andi. r3, r3, 0x7
    beq L_801FE6C8
    L_801FE6B4:
    mtctr r3
    L_801FE6B8:
    lwz r0, 0x0(r4)
    subi r4, r4, 0x4
    or r5, r5, r0
    bdnz L_801FE6B8
    L_801FE6C8:
    cmpwi r5, 0x0
    bne L_801FE894
    li r10, 0x1
    b L_801FE6DC
    L_801FE6D8:
    addi r10, r10, 0x1
    L_801FE6DC:
    subf r0, r10, r28
    slwi r0, r0, 2
    lwzx r0, r16, r0
    cmpwi r0, 0x0
    beq L_801FE6D8
    addi r9, r31, 0x1
    addi r5, r1, 0x58
    slwi r0, r9, 3
    add r6, r31, r10
    add r5, r5, r0
    b L_801FE884
    L_801FE708:
    add r0, r29, r9
    add r7, r30, r9
    slwi r0, r0, 2
    stw r19, 0x248(r1)
    lwzx r3, r24, r0
    cmpwi r30, 0x0
    slwi r0, r7, 3
    lfd f4, lbl_8038B538(r0)
    xoris r3, r3, 0x8000
    li r8, 0x0
    stw r3, 0x24c(r1)
    lfd f0, 0x248(r1)
    fsub f0, f0, f27
    stfdx f0, r20, r0
    blt L_801FE878
    addi r0, r30, 0x1
    subi r11, r30, 0x8
    cmpwi r0, 0x8
    ble L_801FE838
    addi r0, r11, 0x8
    mr r4, r21
    srwi r0, r0, 3
    addi r3, r1, 0x198
    mtctr r0
    cmpwi r11, 0x0
    blt L_801FE838
    L_801FE770:
    subf r11, r8, r7
    addi r0, r8, 0x1
    slwi r12, r11, 3
    lfd f1, 0x0(r4)
    lfdx f0, r3, r12
    subf r0, r0, r7
    addi r11, r8, 0x2
    lfd f2, 0x20(r4)
    fmadd f4, f1, f0, f4
    subf r12, r11, r7
    slwi r0, r0, 3
    addi r11, r8, 0x3
    lfdx f0, r3, r0
    slwi r25, r12, 3
    lfd f1, 0x8(r4)
    subf r11, r11, r7
    slwi r12, r11, 3
    addi r0, r8, 0x4
    fmadd f4, f1, f0, f4
    lfd f1, 0x10(r4)
    lfdx f0, r3, r25
    subf r11, r0, r7
    addi r0, r8, 0x5
    lfd f3, 0x30(r4)
    fmadd f4, f1, f0, f4
    lfdx f0, r3, r12
    lfd f1, 0x18(r4)
    slwi r12, r11, 3
    addi r11, r8, 0x6
    subf r0, r0, r7
    fmadd f4, f1, f0, f4
    lfdx f0, r3, r12
    slwi r12, r0, 3
    lfd f1, 0x28(r4)
    addi r0, r8, 0x7
    subf r11, r11, r7
    fmadd f4, f2, f0, f4
    lfdx f0, r3, r12
    slwi r11, r11, 3
    subf r0, r0, r7
    lfdx f2, r3, r11
    slwi r0, r0, 3
    fmadd f4, f1, f0, f4
    lfd f1, 0x38(r4)
    lfdx f0, r3, r0
    addi r4, r4, 0x40
    addi r8, r8, 0x8
    fmadd f4, f3, f2, f4
    fmadd f4, f1, f0, f4
    bdnz L_801FE770
    L_801FE838:
    addi r0, r30, 0x1
    slwi r4, r8, 3
    subf r0, r8, r0
    addi r3, r1, 0x198
    add r4, r21, r4
    mtctr r0
    cmpw r8, r30
    bgt L_801FE878
    L_801FE858:
    subf r0, r8, r7
    lfd f1, 0x0(r4)
    slwi r0, r0, 3
    addi r4, r4, 0x8
    lfdx f0, r3, r0
    addi r8, r8, 0x1
    fmadd f4, f1, f0, f4
    bdnz L_801FE858
    L_801FE878:
    stfd f4, 0x0(r5)
    addi r5, r5, 0x8
    addi r9, r9, 0x1
    L_801FE884:
    cmpw r9, r6
    ble L_801FE708
    add r31, r31, r10
    b L_801FE3A8
    L_801FE894:
    lfd f0, lbl_8038B538(r0)
    fcmpu cr0, f0, f25
    bne L_801FE8D4
    subi r31, r31, 0x1
    addi r3, r1, 0x8
    slwi r0, r31, 2
    subi r26, r26, 0x18
    add r3, r3, r0
    b L_801FE8C4
    L_801FE8B8:
    subi r3, r3, 0x4
    subi r31, r31, 0x1
    subi r26, r26, 0x18
    L_801FE8C4:
    lwz r0, 0x0(r3)
    cmpwi r0, 0x0
    beq L_801FE8B8
    b L_801FE974
    L_801FE8D4:
    fmr f1, f25
    neg r3, r26
    bl fn_801FF870
    lfd f3, lbl_8038B548(r0)
    fcmpo cr0, f1, f3
    cror eq, gt, eq
    bne L_801FE95C
    lfd f0, lbl_8038B540(r0)
    lis r0, 0x4330
    slwi r5, r31, 2
    stw r0, 0x240(r1)
    fmul f0, f0, f1
    addi r31, r31, 0x1
    lfd f2, lbl_8038B570(r0)
    addi r4, r1, 0x8
    slwi r0, r31, 2
    addi r26, r26, 0x18
    fctiwz f0, f0
    stfd f0, 0x248(r1)
    lwz r3, 0x24c(r1)
    xoris r3, r3, 0x8000
    stw r3, 0x244(r1)
    lfd f0, 0x240(r1)
    fsub f0, f0, f2
    fnmsub f1, f3, f0, f1
    fctiwz f0, f0
    fctiwz f1, f1
    stfd f0, 0x250(r1)
    stfd f1, 0x238(r1)
    lwz r3, 0x254(r1)
    lwz r6, 0x23c(r1)
    stwx r6, r4, r5
    stwx r3, r4, r0
    b L_801FE974
    L_801FE95C:
    fctiwz f0, f1
    slwi r0, r31, 2
    addi r3, r1, 0x8
    stfd f0, 0x250(r1)
    lwz r4, 0x254(r1)
    stwx r4, r3, r0
    L_801FE974:
    lfd f1, lbl_8038B568(r0)
    mr r3, r26
    bl fn_801FF870
    cmpwi r31, 0x0
    slwi r0, r31, 2
    addi r6, r1, 0x8
    slwi r8, r31, 3
    addi r7, r1, 0x58
    lfd f5, lbl_8038B570(r0)
    lfd f0, lbl_8038B540(r0)
    add r6, r6, r0
    add r7, r7, r8
    addi r3, r31, 0x1
    lis r4, 0x4330
    blt L_801FEA94
    srwi. r0, r3, 2
    mtctr r0
    beq L_801FEA60
    L_801FE9BC:
    lwz r5, 0x0(r6)
    stw r4, 0x250(r1)
    xoris r0, r5, 0x8000
    lwz r5, -0x4(r6)
    stw r0, 0x254(r1)
    xoris r0, r5, 0x8000
    lwz r5, -0x8(r6)
    lfd f4, 0x250(r1)
    stw r0, 0x254(r1)
    fsub f3, f4, f5
    xoris r0, r5, 0x8000
    lwz r5, -0xc(r6)
    stw r4, 0x250(r1)
    subi r6, r6, 0x10
    fmul f2, f1, f3
    lfd f4, 0x250(r1)
    fmul f1, f1, f0
    stw r0, 0x254(r1)
    xoris r0, r5, 0x8000
    fsub f3, f4, f5
    stw r4, 0x250(r1)
    lfd f4, 0x250(r1)
    stfd f2, 0x0(r7)
    fmul f2, f1, f3
    fmul f1, f1, f0
    stw r0, 0x254(r1)
    stw r4, 0x250(r1)
    fsub f3, f4, f5
    stfd f2, -0x8(r7)
    fmul f2, f1, f3
    lfd f4, 0x250(r1)
    fmul f1, f1, f0
    fsub f3, f4, f5
    stfd f2, -0x10(r7)
    fmul f2, f1, f3
    fmul f1, f1, f0
    stfd f2, -0x18(r7)
    subi r7, r7, 0x20
    bdnz L_801FE9BC
    andi. r3, r3, 0x3
    beq L_801FEA94
    L_801FEA60:
    mtctr r3
    L_801FEA64:
    lwz r5, 0x0(r6)
    subi r6, r6, 0x4
    stw r4, 0x250(r1)
    xoris r0, r5, 0x8000
    stw r0, 0x254(r1)
    lfd f4, 0x250(r1)
    fsub f3, f4, f5
    fmul f2, f1, f3
    fmul f1, f1, f0
    stfd f2, 0x0(r7)
    subi r7, r7, 0x8
    bdnz L_801FEA64
    L_801FEA94:
    lis r3, lbl_8021CDA8@ha
    addi r0, r31, 0x1
    mr r9, r31
    addi r4, r1, 0x58
    addi r5, r3, lbl_8021CDA8@l
    addi r3, r1, 0xf8
    mtctr r0
    cmpwi r31, 0x0
    blt L_801FEB08
    L_801FEAB8:
    lfd f2, lbl_8038B538(r0)
    mr r6, r5
    subf r7, r9, r31
    li r10, 0x0
    b L_801FEAE8
    L_801FEACC:
    add r0, r9, r10
    lfd f1, 0x0(r6)
    slwi r0, r0, 3
    addi r6, r6, 0x8
    lfdx f0, r4, r0
    addi r10, r10, 0x1
    fmadd f2, f1, f0, f2
    L_801FEAE8:
    cmpw r10, r28
    bgt L_801FEAF8
    cmpw r10, r7
    ble L_801FEACC
    L_801FEAF8:
    slwi r0, r7, 3
    subi r9, r9, 0x1
    stfdx f2, r3, r0
    bdnz L_801FEAB8
    L_801FEB08:
    cmpwi r23, 0x3
    beq L_801FED30
    bge L_801FEF70
    cmpwi r23, 0x0
    beq L_801FEB24
    bge L_801FEBC4
    b L_801FEF70
    L_801FEB24:
    cmpwi r31, 0x0
    addi r4, r1, 0xf8
    lfd f1, lbl_8038B538(r0)
    add r4, r4, r8
    addi r3, r31, 0x1
    blt L_801FEBAC
    srwi. r0, r3, 3
    mtctr r0
    beq L_801FEB98
    L_801FEB48:
    lfd f0, 0x0(r4)
    fadd f1, f1, f0
    lfd f0, -0x8(r4)
    fadd f1, f1, f0
    lfd f0, -0x10(r4)
    fadd f1, f1, f0
    lfd f0, -0x18(r4)
    fadd f1, f1, f0
    lfd f0, -0x20(r4)
    fadd f1, f1, f0
    lfd f0, -0x28(r4)
    fadd f1, f1, f0
    lfd f0, -0x30(r4)
    fadd f1, f1, f0
    lfd f0, -0x38(r4)
    subi r4, r4, 0x40
    fadd f1, f1, f0
    bdnz L_801FEB48
    andi. r3, r3, 0x7
    beq L_801FEBAC
    L_801FEB98:
    mtctr r3
    L_801FEB9C:
    lfd f0, 0x0(r4)
    subi r4, r4, 0x8
    fadd f1, f1, f0
    bdnz L_801FEB9C
    L_801FEBAC:
    cmpwi r25, 0x0
    bne L_801FEBB8
    b L_801FEBBC
    L_801FEBB8:
    fneg f1, f1
    L_801FEBBC:
    stfd f1, 0x0(r22)
    b L_801FEF70
    L_801FEBC4:
    cmpwi r31, 0x0
    addi r4, r1, 0xf8
    lfd f2, lbl_8038B538(r0)
    add r4, r4, r8
    addi r3, r31, 0x1
    blt L_801FEC4C
    srwi. r0, r3, 3
    mtctr r0
    beq L_801FEC38
    L_801FEBE8:
    lfd f0, 0x0(r4)
    fadd f2, f2, f0
    lfd f0, -0x8(r4)
    fadd f2, f2, f0
    lfd f0, -0x10(r4)
    fadd f2, f2, f0
    lfd f0, -0x18(r4)
    fadd f2, f2, f0
    lfd f0, -0x20(r4)
    fadd f2, f2, f0
    lfd f0, -0x28(r4)
    fadd f2, f2, f0
    lfd f0, -0x30(r4)
    fadd f2, f2, f0
    lfd f0, -0x38(r4)
    subi r4, r4, 0x40
    fadd f2, f2, f0
    bdnz L_801FEBE8
    andi. r3, r3, 0x7
    beq L_801FEC4C
    L_801FEC38:
    mtctr r3
    L_801FEC3C:
    lfd f0, 0x0(r4)
    subi r4, r4, 0x8
    fadd f2, f2, f0
    bdnz L_801FEC3C
    L_801FEC4C:
    cmpwi r25, 0x0
    bne L_801FEC5C
    fmr f1, f2
    b L_801FEC60
    L_801FEC5C:
    fneg f1, f2
    L_801FEC60:
    lfd f0, 0xf8(r1)
    cmpwi r31, 0x1
    stfd f1, 0x0(r22)
    li r5, 0x1
    fsub f6, f0, f2
    blt L_801FED18
    cmpwi r31, 0x8
    subi r3, r31, 0x8
    ble L_801FECE8
    addi r0, r3, 0x7
    addi r4, r1, 0x100
    srwi r0, r0, 3
    mtctr r0
    cmpwi r3, 0x1
    blt L_801FECE8
    L_801FEC9C:
    lfd f1, 0x0(r4)
    addi r5, r5, 0x8
    lfd f0, 0x8(r4)
    fadd f6, f6, f1
    lfd f5, 0x10(r4)
    lfd f4, 0x18(r4)
    lfd f3, 0x20(r4)
    fadd f6, f6, f0
    lfd f2, 0x28(r4)
    lfd f1, 0x30(r4)
    lfd f0, 0x38(r4)
    addi r4, r4, 0x40
    fadd f6, f6, f5
    fadd f6, f6, f4
    fadd f6, f6, f3
    fadd f6, f6, f2
    fadd f6, f6, f1
    fadd f6, f6, f0
    bdnz L_801FEC9C
    L_801FECE8:
    addi r0, r31, 0x1
    slwi r3, r5, 3
    addi r4, r1, 0xf8
    subf r0, r5, r0
    add r4, r4, r3
    mtctr r0
    cmpw r5, r31
    bgt L_801FED18
    L_801FED08:
    lfd f0, 0x0(r4)
    addi r4, r4, 0x8
    fadd f6, f6, f0
    bdnz L_801FED08
    L_801FED18:
    cmpwi r25, 0x0
    bne L_801FED24
    b L_801FED28
    L_801FED24:
    fneg f6, f6
    L_801FED28:
    stfd f6, 0x8(r22)
    b L_801FEF70
    L_801FED30:
    addi r5, r1, 0xf8
    cmpwi r31, 0x0
    add r5, r5, r8
    mr r3, r31
    mr r4, r5
    ble L_801FEDF4
    srwi. r0, r31, 2
    mtctr r0
    beq L_801FEDD0
    L_801FED54:
    lfd f0, -0x8(r4)
    lfd f1, 0x0(r4)
    fadd f2, f0, f1
    fsub f0, f0, f2
    fadd f0, f1, f0
    stfd f0, 0x0(r4)
    stfd f2, -0x8(r4)
    lfd f0, -0x10(r4)
    lfd f1, -0x8(r4)
    fadd f2, f0, f1
    fsub f0, f0, f2
    fadd f0, f1, f0
    stfd f0, -0x8(r4)
    stfd f2, -0x10(r4)
    lfd f0, -0x18(r4)
    lfd f1, -0x10(r4)
    fadd f2, f0, f1
    fsub f0, f0, f2
    fadd f0, f1, f0
    stfd f0, -0x10(r4)
    stfd f2, -0x18(r4)
    lfd f0, -0x20(r4)
    lfd f1, -0x18(r4)
    fadd f2, f0, f1
    fsub f0, f0, f2
    fadd f0, f1, f0
    stfd f0, -0x18(r4)
    stfdu f2, -0x20(r4)
    bdnz L_801FED54
    andi. r3, r3, 0x3
    beq L_801FEDF4
    L_801FEDD0:
    mtctr r3
    L_801FEDD4:
    lfd f0, -0x8(r4)
    lfd f1, 0x0(r4)
    fadd f2, f0, f1
    fsub f0, f0, f2
    fadd f0, f1, f0
    stfd f0, 0x0(r4)
    stfdu f2, -0x8(r4)
    bdnz L_801FEDD4
    L_801FEDF4:
    cmpwi r31, 0x1
    mr r4, r5
    subi r3, r31, 0x1
    ble L_801FEEB0
    srwi. r0, r3, 2
    mtctr r0
    beq L_801FEE8C
    L_801FEE10:
    lfd f0, -0x8(r4)
    lfd f1, 0x0(r4)
    fadd f2, f0, f1
    fsub f0, f0, f2
    fadd f0, f1, f0
    stfd f0, 0x0(r4)
    stfd f2, -0x8(r4)
    lfd f0, -0x10(r4)
    lfd f1, -0x8(r4)
    fadd f2, f0, f1
    fsub f0, f0, f2
    fadd f0, f1, f0
    stfd f0, -0x8(r4)
    stfd f2, -0x10(r4)
    lfd f0, -0x18(r4)
    lfd f1, -0x10(r4)
    fadd f2, f0, f1
    fsub f0, f0, f2
    fadd f0, f1, f0
    stfd f0, -0x10(r4)
    stfd f2, -0x18(r4)
    lfd f0, -0x20(r4)
    lfd f1, -0x18(r4)
    fadd f2, f0, f1
    fsub f0, f0, f2
    fadd f0, f1, f0
    stfd f0, -0x18(r4)
    stfdu f2, -0x20(r4)
    bdnz L_801FEE10
    andi. r3, r3, 0x3
    beq L_801FEEB0
    L_801FEE8C:
    mtctr r3
    L_801FEE90:
    lfd f0, -0x8(r4)
    lfd f1, 0x0(r4)
    fadd f2, f0, f1
    fsub f0, f0, f2
    fadd f0, f1, f0
    stfd f0, 0x0(r4)
    stfdu f2, -0x8(r4)
    bdnz L_801FEE90
    L_801FEEB0:
    cmpwi r31, 0x2
    lfd f3, lbl_8038B538(r0)
    subi r3, r31, 0x1
    blt L_801FEF30
    srwi. r0, r3, 3
    mtctr r0
    beq L_801FEF1C
    L_801FEECC:
    lfd f0, 0x0(r5)
    fadd f3, f3, f0
    lfd f0, -0x8(r5)
    fadd f3, f3, f0
    lfd f0, -0x10(r5)
    fadd f3, f3, f0
    lfd f0, -0x18(r5)
    fadd f3, f3, f0
    lfd f0, -0x20(r5)
    fadd f3, f3, f0
    lfd f0, -0x28(r5)
    fadd f3, f3, f0
    lfd f0, -0x30(r5)
    fadd f3, f3, f0
    lfd f0, -0x38(r5)
    subi r5, r5, 0x40
    fadd f3, f3, f0
    bdnz L_801FEECC
    andi. r3, r3, 0x7
    beq L_801FEF30
    L_801FEF1C:
    mtctr r3
    L_801FEF20:
    lfd f0, 0x0(r5)
    subi r5, r5, 0x8
    fadd f3, f3, f0
    bdnz L_801FEF20
    L_801FEF30:
    cmpwi r25, 0x0
    bne L_801FEF50
    lfd f1, 0xf8(r1)
    lfd f0, 0x100(r1)
    stfd f1, 0x0(r22)
    stfd f0, 0x8(r22)
    stfd f3, 0x10(r22)
    b L_801FEF70
    L_801FEF50:
    lfd f2, 0xf8(r1)
    fneg f0, f3
    lfd f1, 0x100(r1)
    fneg f2, f2
    fneg f1, f1
    stfd f2, 0x0(r22)
    stfd f1, 0x8(r22)
    stfd f0, 0x10(r22)
    L_801FEF70:
    clrlwi r3, r27, 29
    addi r11, r1, 0x2d0
    bl _restfpr_25
    lmw r16, 0x258(r1)
    lwz r0, 0x2d4(r1)
    mtlr r0
    addi r1, r1, 0x2d0
    blr
}

asm void fn_801FEF90(void) {
    nofralloc
    stwu r1, -0x20(r1)
    lis r0, 0x3e40
    stfd f1, 0x8(r1)
    lwz r4, 0x8(r1)
    clrlwi r4, r4, 1
    cmpw r4, r0
    bge L_801FEFC4
    fctiwz f0, f1
    stfd f0, 0x10(r1)
    lwz r0, 0x14(r1)
    cmpwi r0, 0x0
    bne L_801FEFC4
    b L_801FF028
    L_801FEFC4:
    lfd f6, 0x8(r1)
    cmpwi r3, 0x0
    lfd f5, lbl_8038B598(r0)
    fmul f7, f6, f6
    lfd f4, lbl_8038B590(r0)
    lfd f3, lbl_8038B588(r0)
    lfd f1, lbl_8038B580(r0)
    lfd f0, lbl_8038B578(r0)
    fmadd f4, f5, f7, f4
    fmul f5, f7, f6
    fmadd f3, f7, f4, f3
    fmadd f1, f7, f3, f1
    fmadd f1, f7, f1, f0
    bne L_801FF00C
    lfd f0, lbl_8038B5A0(r0)
    fmadd f0, f7, f1, f0
    fmadd f1, f5, f0, f6
    b L_801FF028
    L_801FF00C:
    fmul f0, f5, f1
    lfd f1, lbl_8038B5A8(r0)
    lfd f3, lbl_8038B5A0(r0)
    fmsub f0, f1, f2, f0
    fmsub f0, f7, f0, f2
    fnmsub f0, f3, f5, f0
    fsub f1, f6, f0
    L_801FF028:
    addi r1, r1, 0x20
    blr
}

asm void fn_801FF030(void) {
    nofralloc
    stwu r1, -0x40(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    stfd f1, 0x8(r1)
    lis r0, 0x3e30
    lwz r7, 0x8(r1)
    clrlwi r6, r7, 1
    cmpw r6, r0
    bge L_801FF0A4
    fctiwz f0, f1
    stfd f0, 0x20(r1)
    lwz r0, 0x24(r1)
    cmpwi r0, 0x0
    bne L_801FF0A4
    lwz r0, 0xc(r1)
    addi r4, r3, 0x1
    or r0, r6, r0
    or. r0, r4, r0
    bne L_801FF08C
    fabs f1, f1
    lfd f0, lbl_8038B5B0(r0)
    fdiv f1, f0, f1
    b L_801FF234
    L_801FF08C:
    cmpwi r3, 0x1
    bne L_801FF098
    b L_801FF234
    L_801FF098:
    lfd f0, lbl_8038B5B8(r0)
    fdiv f1, f0, f1
    b L_801FF234
    L_801FF0A4:
    lis r4, 0x3fe6
    subi r0, r4, 0x6bd8
    cmpw r6, r0
    blt L_801FF0F0
    cmpwi r7, 0x0
    bge L_801FF0CC
    lfd f0, 0x8(r1)
    fneg f2, f2
    fneg f0, f0
    stfd f0, 0x8(r1)
    L_801FF0CC:
    lfd f0, lbl_8038B5C8(r0)
    lfd f3, lbl_8038B5C0(r0)
    lfd f1, 0x8(r1)
    fsub f0, f0, f2
    lfd f2, lbl_8038B5D0(r0)
    fsub f1, f3, f1
    fadd f0, f1, f0
    stfd f1, 0x18(r1)
    stfd f0, 0x8(r1)
    L_801FF0F0:
    lfd f0, 0x8(r1)
    lis r4, lbl_8021CDE8@ha
    addi r5, r4, lbl_8021CDE8@l
    lis r4, 0x3fe6
    fmul f13, f0, f0
    subi r0, r4, 0x6bd8
    lfd f5, 0x60(r5)
    cmpw r6, r0
    lfd f4, 0x50(r5)
    lfd f9, 0x58(r5)
    fmul f31, f13, f13
    lfd f8, 0x48(r5)
    lfd f3, 0x40(r5)
    lfd f11, 0x38(r5)
    fmul f1, f13, f0
    lfd f6, 0x30(r5)
    fmadd f7, f31, f5, f4
    lfd f10, 0x28(r5)
    lfd f5, 0x20(r5)
    fmadd f12, f31, f9, f8
    lfd f9, 0x18(r5)
    lfd f4, 0x10(r5)
    fmadd f7, f31, f7, f3
    lfd f8, 0x8(r5)
    lfd f3, 0x0(r5)
    fmadd f11, f31, f12, f11
    stfd f13, 0x18(r1)
    fmadd f6, f31, f7, f6
    fmadd f7, f31, f11, f10
    fmadd f5, f31, f6, f5
    fmadd f6, f31, f7, f9
    fmadd f4, f31, f5, f4
    fmadd f5, f31, f6, f8
    fmul f4, f13, f4
    fadd f4, f5, f4
    fmadd f4, f1, f4, f2
    fmadd f6, f13, f4, f2
    fmadd f6, f3, f1, f6
    fadd f1, f0, f6
    blt L_801FF1EC
    lis r4, 0x4330
    xoris r0, r3, 0x8000
    stw r0, 0x24(r1)
    rlwinm r0, r7, 2, 30, 30
    subfic r0, r0, 0x1
    lfd f5, lbl_8038B5E0(r0)
    stw r4, 0x20(r1)
    xoris r0, r0, 0x8000
    fmul f2, f1, f1
    lfd f3, lbl_8038B5D8(r0)
    lfd f4, 0x20(r1)
    stw r0, 0x2c(r1)
    fsub f7, f4, f5
    stw r4, 0x28(r1)
    fadd f1, f1, f7
    lfd f4, 0x28(r1)
    fsub f4, f4, f5
    fdiv f1, f2, f1
    fsub f1, f1, f6
    fsub f0, f0, f1
    fnmsub f0, f3, f0, f7
    fmul f1, f4, f0
    b L_801FF234
    L_801FF1EC:
    cmpwi r3, 0x1
    bne L_801FF1F8
    b L_801FF234
    L_801FF1F8:
    lfd f2, lbl_8038B5B8(r0)
    li r0, 0x0
    stfd f1, 0x18(r1)
    fdiv f4, f2, f1
    lfd f1, lbl_8038B5B0(r0)
    stw r0, 0x1c(r1)
    lfd f2, 0x18(r1)
    stfd f4, 0x10(r1)
    fsub f0, f2, f0
    stw r0, 0x14(r1)
    fsub f0, f6, f0
    lfd f3, 0x10(r1)
    fmadd f1, f3, f2, f1
    fmadd f0, f3, f0, f1
    fmadd f1, f4, f0, f3
    L_801FF234:
    psq_l f31, 0x38(r1), 0, 0
    lfd f31, 0x30(r1)
    addi r1, r1, 0x40
    blr
}

asm void fn_801FF244(void) {
    nofralloc
    stwu r1, -0x10(r1)
    lis r3, lbl_8021CE50@ha
    lis r0, 0x4410
    stfd f1, 0x8(r1)
    addi r5, r3, lbl_8021CE50@l
    lwz r6, 0x8(r1)
    clrlwi r4, r6, 1
    cmpw r4, r0
    blt L_801FF2D4
    lis r0, 0x7ff0
    cmpw r4, r0
    bgt L_801FF28C
    subis r0, r4, 0x7ff0
    cmplwi r0, 0x0
    bne L_801FF298
    lwz r0, 0xc(r1)
    cmpwi r0, 0x0
    beq L_801FF298
    L_801FF28C:
    lfd f0, 0x8(r1)
    fadd f1, f0, f0
    b L_801FF454
    L_801FF298:
    cmpwi r6, 0x0
    ble L_801FF2B8
    addi r4, r5, 0x0
    addi r3, r5, 0x20
    lfd f1, 0x18(r4)
    lfd f0, 0x18(r3)
    fadd f1, f1, f0
    b L_801FF454
    L_801FF2B8:
    addi r4, r5, 0x0
    addi r3, r5, 0x20
    lfd f1, 0x18(r4)
    lfd f0, 0x18(r3)
    fneg f1, f1
    fsub f1, f1, f0
    b L_801FF454
    L_801FF2D4:
    lis r0, 0x3fdc
    cmpw r4, r0
    bge L_801FF30C
    lis r0, 0x3e20
    cmpw r4, r0
    bge L_801FF304
    lfd f2, lbl_8038B5E8(r0)
    lfd f0, lbl_8038B5F0(r0)
    fadd f2, f2, f1
    fcmpo cr0, f2, f0
    ble L_801FF304
    b L_801FF454
    L_801FF304:
    li r0, -0x1
    b L_801FF3A8
    L_801FF30C:
    fabs f3, f1
    lis r0, 0x3ff3
    cmpw r4, r0
    stfd f3, 0x8(r1)
    bge L_801FF368
    lis r0, 0x3fe6
    cmpw r4, r0
    bge L_801FF34C
    lfd f2, lbl_8038B5F8(r0)
    li r0, 0x0
    lfd f1, lbl_8038B5F0(r0)
    fadd f0, f2, f3
    fmsub f1, f2, f3, f1
    fdiv f0, f1, f0
    stfd f0, 0x8(r1)
    b L_801FF3A8
    L_801FF34C:
    lfd f0, lbl_8038B5F0(r0)
    li r0, 0x1
    fsub f1, f3, f0
    fadd f0, f0, f3
    fdiv f0, f1, f0
    stfd f0, 0x8(r1)
    b L_801FF3A8
    L_801FF368:
    lis r3, 0x4004
    addi r0, r3, -0x8000
    cmpw r4, r0
    bge L_801FF398
    lfd f2, lbl_8038B600(r0)
    li r0, 0x2
    lfd f0, lbl_8038B5F0(r0)
    fsub f1, f3, f2
    fmadd f0, f2, f3, f0
    fdiv f0, f1, f0
    stfd f0, 0x8(r1)
    b L_801FF3A8
    L_801FF398:
    lfd f0, lbl_8038B608(r0)
    li r0, 0x3
    fdiv f0, f0, f3
    stfd f0, 0x8(r1)
    L_801FF3A8:
    lfd f9, 0x8(r1)
    addi r3, r5, 0x40
    lfd f4, 0x50(r3)
    cmpwi r0, 0x0
    fmul f11, f9, f9
    lfd f1, 0x40(r3)
    lfd f7, 0x30(r3)
    lfd f3, 0x48(r3)
    lfd f0, 0x38(r3)
    fmul f10, f11, f11
    lfd f6, 0x20(r3)
    lfd f2, 0x28(r3)
    lfd f5, 0x10(r3)
    fmadd f8, f10, f4, f1
    lfd f1, 0x18(r3)
    lfd f4, 0x40(r5)
    fmadd f3, f10, f3, f0
    lfd f0, 0x8(r3)
    fmadd f7, f10, f8, f7
    fmadd f2, f10, f3, f2
    fmadd f3, f10, f7, f6
    fmadd f1, f10, f2, f1
    fmadd f2, f10, f3, f5
    fmadd f0, f10, f1, f0
    fmadd f1, f10, f2, f4
    fmul f2, f10, f0
    fmul f0, f11, f1
    bge L_801FF424
    fadd f0, f0, f2
    fnmsub f1, f9, f0, f9
    b L_801FF454
    L_801FF424:
    slwi r0, r0, 3
    addi r3, r5, 0x20
    fadd f1, f0, f2
    lfdx f0, r3, r0
    addi r3, r5, 0x0
    cmpwi r6, 0x0
    lfdx f2, r3, r0
    fmsub f0, f9, f1, f0
    fsub f0, f0, f9
    fsub f1, f2, f0
    bge L_801FF454
    fneg f1, f1
    L_801FF454:
    addi r1, r1, 0x10
    blr
}

asm void fn_801FF45C(void) {
    nofralloc
    stwu r1, -0x10(r1)
    stfd f1, 0x8(r1)
    lwz r5, 0x8(r1)
    lwz r6, 0xc(r1)
    extrwi r3, r5, 11, 1
    subi r7, r3, 0x3ff
    cmpwi r7, 0x14
    bge L_801FF50C
    cmpwi r7, 0x0
    bge L_801FF4C0
    lfd f2, lbl_8038B610(r0)
    lfd f0, lbl_8038B618(r0)
    fadd f1, f2, f1
    fcmpo cr0, f1, f0
    ble L_801FF58C
    cmpwi r5, 0x0
    bge L_801FF4AC
    lis r5, 0x8000
    li r6, 0x0
    b L_801FF58C
    L_801FF4AC:
    or. r0, r5, r6
    beq L_801FF58C
    lis r5, 0x3ff0
    li r6, 0x0
    b L_801FF58C
    L_801FF4C0:
    lis r3, 0x10
    subi r0, r3, 0x1
    sraw r4, r0, r7
    and r0, r5, r4
    or. r0, r6, r0
    bne L_801FF4DC
    b L_801FF598
    L_801FF4DC:
    lfd f2, lbl_8038B610(r0)
    lfd f0, lbl_8038B618(r0)
    fadd f1, f2, f1
    fcmpo cr0, f1, f0
    ble L_801FF58C
    cmpwi r5, 0x0
    ble L_801FF500
    sraw r0, r3, r7
    add r5, r5, r0
    L_801FF500:
    andc r5, r5, r4
    li r6, 0x0
    b L_801FF58C
    L_801FF50C:
    cmpwi r7, 0x33
    ble L_801FF524
    cmpwi r7, 0x400
    bne L_801FF598
    fadd f1, f1, f1
    b L_801FF598
    L_801FF524:
    subi r0, r7, 0x14
    li r3, -0x1
    srw r4, r3, r0
    and. r0, r6, r4
    bne L_801FF53C
    b L_801FF598
    L_801FF53C:
    lfd f2, lbl_8038B610(r0)
    lfd f0, lbl_8038B618(r0)
    fadd f1, f2, f1
    fcmpo cr0, f1, f0
    ble L_801FF58C
    cmpwi r5, 0x0
    ble L_801FF588
    cmpwi r7, 0x14
    bne L_801FF568
    addi r5, r5, 0x1
    b L_801FF588
    L_801FF568:
    subfic r0, r7, 0x34
    li r3, 0x1
    slw r0, r3, r0
    add r0, r6, r0
    cmplw r0, r6
    bge L_801FF584
    addi r5, r5, 0x1
    L_801FF584:
    mr r6, r0
    L_801FF588:
    andc r6, r6, r4
    L_801FF58C:
    stw r5, 0x8(r1)
    stw r6, 0xc(r1)
    lfd f1, 0x8(r1)
    L_801FF598:
    addi r1, r1, 0x10
    blr
}

typedef union {
    f64 d;
    u32 w[2];
} DblBits;

f64 fn_801FF5A0(f64 x, f64 y) {
    DblBits b, a;
    a.d = x;
    b.d = y;
    a.w[0] = (a.w[0] & 0x7FFFFFFF) | (b.w[0] & 0x80000000);
    return a.d;
}

asm void fn_801FF5C8(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, 0x3fe9
    stfd f1, 0x8(r1)
    stw r0, 0x24(r1)
    addi r0, r3, 0x21fb
    lwz r3, 0x8(r1)
    clrlwi r3, r3, 1
    cmpw r3, r0
    bgt L_801FF5FC
    lfd f2, lbl_8038B620(r0)
    bl fn_801FE048
    b L_801FF68C
    L_801FF5FC:
    lis r0, 0x7ff0
    cmpw r3, r0
    blt L_801FF610
    fsub f1, f1, f1
    b L_801FF68C
    L_801FF610:
    addi r3, r1, 0x10
    bl fn_801FDCA8
    clrlwi r0, r3, 30
    cmpwi r0, 0x1
    beq L_801FF650
    bge L_801FF634
    cmpwi r0, 0x0
    bge L_801FF640
    b L_801FF67C
    L_801FF634:
    cmpwi r0, 0x3
    bge L_801FF67C
    b L_801FF668
    L_801FF640:
    lfd f1, 0x10(r1)
    lfd f2, 0x18(r1)
    bl fn_801FE048
    b L_801FF68C
    L_801FF650:
    lfd f1, 0x10(r1)
    li r3, 0x1
    lfd f2, 0x18(r1)
    bl fn_801FEF90
    fneg f1, f1
    b L_801FF68C
    L_801FF668:
    lfd f1, 0x10(r1)
    lfd f2, 0x18(r1)
    bl fn_801FE048
    fneg f1, f1
    b L_801FF68C
    L_801FF67C:
    lfd f1, 0x10(r1)
    li r3, 0x1
    lfd f2, 0x18(r1)
    bl fn_801FEF90
    L_801FF68C:
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_801FF69C(void) {
    nofralloc
    stwu r1, -0x10(r1)
    stfd f1, 0x8(r1)
    lwz r5, 0x8(r1)
    lwz r6, 0xc(r1)
    extrwi r3, r5, 11, 1
    subi r7, r3, 0x3ff
    cmpwi r7, 0x14
    bge L_801FF750
    cmpwi r7, 0x0
    bge L_801FF704
    lfd f2, lbl_8038B628(r0)
    lfd f0, lbl_8038B630(r0)
    fadd f1, f2, f1
    fcmpo cr0, f1, f0
    ble L_801FF7D0
    cmpwi r5, 0x0
    blt L_801FF6EC
    li r6, 0x0
    li r5, 0x0
    b L_801FF7D0
    L_801FF6EC:
    clrlwi r0, r5, 1
    or. r0, r0, r6
    beq L_801FF7D0
    lis r5, 0xbff0
    li r6, 0x0
    b L_801FF7D0
    L_801FF704:
    lis r3, 0x10
    subi r0, r3, 0x1
    sraw r4, r0, r7
    and r0, r5, r4
    or. r0, r6, r0
    bne L_801FF720
    b L_801FF7DC
    L_801FF720:
    lfd f2, lbl_8038B628(r0)
    lfd f0, lbl_8038B630(r0)
    fadd f1, f2, f1
    fcmpo cr0, f1, f0
    ble L_801FF7D0
    cmpwi r5, 0x0
    bge L_801FF744
    sraw r0, r3, r7
    add r5, r5, r0
    L_801FF744:
    andc r5, r5, r4
    li r6, 0x0
    b L_801FF7D0
    L_801FF750:
    cmpwi r7, 0x33
    ble L_801FF768
    cmpwi r7, 0x400
    bne L_801FF7DC
    fadd f1, f1, f1
    b L_801FF7DC
    L_801FF768:
    subi r0, r7, 0x14
    li r3, -0x1
    srw r4, r3, r0
    and. r0, r6, r4
    bne L_801FF780
    b L_801FF7DC
    L_801FF780:
    lfd f2, lbl_8038B628(r0)
    lfd f0, lbl_8038B630(r0)
    fadd f1, f2, f1
    fcmpo cr0, f1, f0
    ble L_801FF7D0
    cmpwi r5, 0x0
    bge L_801FF7CC
    cmpwi r7, 0x14
    bne L_801FF7AC
    addi r5, r5, 0x1
    b L_801FF7CC
    L_801FF7AC:
    subfic r0, r7, 0x34
    li r3, 0x1
    slw r0, r3, r0
    add r0, r6, r0
    cmplw r0, r6
    bge L_801FF7C8
    addi r5, r5, 0x1
    L_801FF7C8:
    mr r6, r0
    L_801FF7CC:
    andc r6, r6, r4
    L_801FF7D0:
    stw r5, 0x8(r1)
    stw r6, 0xc(r1)
    lfd f1, 0x8(r1)
    L_801FF7DC:
    addi r1, r1, 0x10
    blr
}

asm void fn_801FF7E4(void) {
    nofralloc
    stwu r1, -0x10(r1)
    li r4, 0x0
    lis r0, 0x7ff0
    stfd f1, 0x8(r1)
    lwz r5, 0x8(r1)
    stw r4, 0x0(r3)
    clrlwi r4, r5, 1
    lwz r6, 0xc(r1)
    cmpw r4, r0
    bge L_801FF814
    or. r0, r4, r6
    bne L_801FF81C
    L_801FF814:
    lfd f1, 0x8(r1)
    b L_801FF868
    L_801FF81C:
    lis r0, 0x10
    cmpw r4, r0
    bge L_801FF844
    lfd f0, lbl_8038B638(r0)
    li r0, -0x36
    stw r0, 0x0(r3)
    fmul f0, f1, f0
    stfd f0, 0x8(r1)
    lwz r5, 0x8(r1)
    clrlwi r4, r5, 1
    L_801FF844:
    rlwinm r0, r5, 0, 12, 0
    lwz r5, 0x0(r3)
    srawi r4, r4, 20
    oris r0, r0, 0x3fe0
    stw r0, 0x8(r1)
    add r4, r4, r5
    subi r0, r4, 0x3fe
    stw r0, 0x0(r3)
    lfd f1, 0x8(r1)
    L_801FF868:
    addi r1, r1, 0x10
    blr
}

asm void fn_801FF870(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stfd f1, 0x10(r1)
    lwz r5, 0x10(r1)
    stw r0, 0x24(r1)
    lis r0, 0x7ff0
    rlwinm r4, r5, 0, 1, 11
    cmpw r4, r0
    stfd f1, 0x8(r1)
    beq L_801FF8A8
    bge L_801FF8F0
    cmpwi r4, 0x0
    beq L_801FF8CC
    b L_801FF8F0
    L_801FF8A8:
    clrlwi. r0, r5, 12
    bne L_801FF8BC
    lwz r0, 0x14(r1)
    cmpwi r0, 0x0
    beq L_801FF8C4
    L_801FF8BC:
    li r0, 0x1
    b L_801FF8F4
    L_801FF8C4:
    li r0, 0x2
    b L_801FF8F4
    L_801FF8CC:
    clrlwi. r0, r5, 12
    bne L_801FF8E0
    lwz r0, 0x14(r1)
    cmpwi r0, 0x0
    beq L_801FF8E8
    L_801FF8E0:
    li r0, 0x5
    b L_801FF8F4
    L_801FF8E8:
    li r0, 0x3
    b L_801FF8F4
    L_801FF8F0:
    li r0, 0x4
    L_801FF8F4:
    cmpwi r0, 0x2
    ble L_801FFA24
    lfd f0, lbl_8038B640(r0)
    fcmpu cr0, f0, f1
    bne L_801FF90C
    b L_801FFA24
    L_801FF90C:
    lwz r5, 0x8(r1)
    lwz r6, 0xc(r1)
    extrwi. r4, r5, 11, 1
    bne L_801FF964
    clrlwi r0, r5, 1
    or. r0, r6, r0
    bne L_801FF92C
    b L_801FFA24
    L_801FF92C:
    lfd f1, 0x8(r1)
    lis r4, 0xffff
    lfd f0, lbl_8038B648(r0)
    addi r0, r4, 0x3cb0
    cmpw r3, r0
    fmul f1, f1, f0
    stfd f1, 0x8(r1)
    lwz r5, 0x8(r1)
    extrwi r4, r5, 11, 1
    subi r4, r4, 0x36
    bge L_801FF964
    lfd f0, lbl_8038B650(r0)
    fmul f1, f0, f1
    b L_801FFA24
    L_801FF964:
    cmpwi r4, 0x7ff
    bne L_801FF978
    lfd f0, 0x8(r1)
    fadd f1, f0, f0
    b L_801FFA24
    L_801FF978:
    add r4, r4, r3
    cmpwi r4, 0x7fe
    ble L_801FF99C
    lfd f1, lbl_8038B658(r0)
    lfd f2, 0x8(r1)
    bl fn_801FF5A0
    lfd f0, lbl_8038B658(r0)
    fmul f1, f0, f1
    b L_801FFA24
    L_801FF99C:
    cmpwi r4, 0x0
    ble L_801FF9BC
    rlwinm r3, r5, 0, 12, 0
    slwi r0, r4, 20
    or r0, r3, r0
    stw r0, 0x8(r1)
    lfd f1, 0x8(r1)
    b L_801FFA24
    L_801FF9BC:
    cmpwi r4, -0x36
    bgt L_801FFA04
    lis r4, 0x1
    subi r0, r4, 0x3cb0
    cmpw r3, r0
    ble L_801FF9EC
    lfd f1, lbl_8038B658(r0)
    lfd f2, 0x8(r1)
    bl fn_801FF5A0
    lfd f0, lbl_8038B658(r0)
    fmul f1, f0, f1
    b L_801FFA24
    L_801FF9EC:
    lfd f1, lbl_8038B650(r0)
    lfd f2, 0x8(r1)
    bl fn_801FF5A0
    lfd f0, lbl_8038B650(r0)
    fmul f1, f0, f1
    b L_801FFA24
    L_801FFA04:
    addi r0, r4, 0x36
    rlwinm r3, r5, 0, 12, 0
    slwi r0, r0, 20
    lfd f1, lbl_8038B660(r0)
    or r0, r3, r0
    stw r0, 0x8(r1)
    lfd f0, 0x8(r1)
    fmul f1, f1, f0
    L_801FFA24:
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_801FFA34(void) {
    nofralloc
    stwu r1, -0x10(r1)
    stfd f1, 0x8(r1)
    lwz r5, 0x8(r1)
    lwz r6, 0xc(r1)
    extrwi r4, r5, 11, 1
    subi r7, r4, 0x3ff
    cmpwi r7, 0x14
    bge L_801FFAC0
    cmpwi r7, 0x0
    bge L_801FFA70
    clrrwi r4, r5, 31
    li r0, 0x0
    stw r4, 0x0(r3)
    stw r0, 0x4(r3)
    b L_801FFB28
    L_801FFA70:
    lis r4, 0x10
    subi r0, r4, 0x1
    sraw r4, r0, r7
    and r0, r5, r4
    or. r0, r6, r0
    bne L_801FFAA4
    clrrwi r4, r5, 31
    li r0, 0x0
    stw r4, 0x8(r1)
    stw r0, 0xc(r1)
    stfd f1, 0x0(r3)
    lfd f1, 0x8(r1)
    b L_801FFB28
    L_801FFAA4:
    andc r4, r5, r4
    li r0, 0x0
    stw r4, 0x0(r3)
    stw r0, 0x4(r3)
    lfd f0, 0x0(r3)
    fsub f1, f1, f0
    b L_801FFB28
    L_801FFAC0:
    cmpwi r7, 0x33
    ble L_801FFAE4
    clrrwi r4, r5, 31
    li r0, 0x0
    stw r4, 0x8(r1)
    stw r0, 0xc(r1)
    stfd f1, 0x0(r3)
    lfd f1, 0x8(r1)
    b L_801FFB28
    L_801FFAE4:
    subi r0, r7, 0x14
    li r4, -0x1
    srw r4, r4, r0
    and. r0, r6, r4
    bne L_801FFB14
    clrrwi r4, r5, 31
    li r0, 0x0
    stw r4, 0x8(r1)
    stw r0, 0xc(r1)
    stfd f1, 0x0(r3)
    lfd f1, 0x8(r1)
    b L_801FFB28
    L_801FFB14:
    stw r5, 0x0(r3)
    andc r0, r6, r4
    stw r0, 0x4(r3)
    lfd f0, 0x0(r3)
    fsub f1, f1, f0
    L_801FFB28:
    addi r1, r1, 0x10
    blr
}

asm void fn_801FFB30(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, 0x3fe9
    stfd f1, 0x8(r1)
    stw r0, 0x24(r1)
    addi r0, r3, 0x21fb
    lwz r3, 0x8(r1)
    clrlwi r3, r3, 1
    cmpw r3, r0
    bgt L_801FFB68
    lfd f2, lbl_8038B668(r0)
    li r3, 0x0
    bl fn_801FEF90
    b L_801FFBF8
    L_801FFB68:
    lis r0, 0x7ff0
    cmpw r3, r0
    blt L_801FFB7C
    fsub f1, f1, f1
    b L_801FFBF8
    L_801FFB7C:
    addi r3, r1, 0x10
    bl fn_801FDCA8
    clrlwi r0, r3, 30
    cmpwi r0, 0x1
    beq L_801FFBC0
    bge L_801FFBA0
    cmpwi r0, 0x0
    bge L_801FFBAC
    b L_801FFBE8
    L_801FFBA0:
    cmpwi r0, 0x3
    bge L_801FFBE8
    b L_801FFBD0
    L_801FFBAC:
    lfd f1, 0x10(r1)
    li r3, 0x1
    lfd f2, 0x18(r1)
    bl fn_801FEF90
    b L_801FFBF8
    L_801FFBC0:
    lfd f1, 0x10(r1)
    lfd f2, 0x18(r1)
    bl fn_801FE048
    b L_801FFBF8
    L_801FFBD0:
    lfd f1, 0x10(r1)
    li r3, 0x1
    lfd f2, 0x18(r1)
    bl fn_801FEF90
    fneg f1, f1
    b L_801FFBF8
    L_801FFBE8:
    lfd f1, 0x10(r1)
    lfd f2, 0x18(r1)
    bl fn_801FE048
    fneg f1, f1
    L_801FFBF8:
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
