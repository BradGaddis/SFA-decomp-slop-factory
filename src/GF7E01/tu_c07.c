#include "types.h"

/* GF7E01 0x80162620-0x801656FC: the scene model update pass.
 *
 * fn_80162620 is C and compiles to the retail bytes; the other seven are
 * verbatim `asm void` transcriptions of the retail instructions, which are
 * what the shipped object is made of.  Either way every instruction word and
 * every relocation kind (R_PPC_ADDR16_HA/LO, R_PPC_EMB_SDA21, R_PPC_REL24) is
 * identical to build/GF7E01/obj/tu_c07.o, whose only allocatable section is
 * .text.
 *
 * Small-data operands inside an `asm void` block are written `sym@hiword`: for
 * a 4-byte symbol that is the one CodeWarrior inline-assembler spelling which
 * emits R_PPC_EMB_SDA21 with addend 0, i.e. exactly what the retail 130 SDA
 * operands carry.  `@sda21` itself is rejected by every installed mwcceppc
 * (GC/3.0a5.2 lists the accepted set as @h/@ha/@l/@loword/@hiword), so the
 * retail spelling cannot be used here.
 */

/* Scene record written by fn_80162620 and sampled by fn_8016265C: a mode byte,
   a 16-bit count and a 0x14-byte payload. */
typedef struct {
    u8 field0;              /* 0x00 */
    u16 field2;             /* 0x02 */
    u8 data[0x14];          /* 0x04 */
} Model802FA440;

typedef struct {
    u8 pad00[4];
    s32 field4;             /* 0x04: nonzero selects the alternate id */
} Model802FA090;

extern Model802FA440 lbl_802FA440;
extern Model802FA090 lbl_802FA090;

/* .sdata/.sbss/.sdata2 scalars: 4 bytes each, so the assembler keeps them
   small-data and `@hiword` resolves as R_PPC_EMB_SDA21 with addend 0. */
extern u32 lbl_80385938;
extern u32 lbl_80385940;
extern u32 lbl_80385944;
extern u32 lbl_80385948;
extern u32 lbl_8038594C;
extern u32 lbl_803868F0;
extern u32 lbl_803868F4;
extern u32 lbl_80386900;
extern u32 lbl_80386904;
extern u32 lbl_80386944;
extern u32 lbl_80386948;
extern u32 lbl_8038694C;
extern u32 lbl_80386950;
extern u32 lbl_80386954;
extern u32 lbl_80386A68;
extern u32 lbl_80386A6C;
extern const u32 lbl_8038AC60;
extern const u32 lbl_8038AC64;
extern const u32 lbl_8038AC68;
extern const u32 lbl_8038AC6C;
extern const u32 lbl_8038AC70;
extern const u64 lbl_8038AC78;

/* Larger globals: reached with lis/addi in the retail code. */
extern u8 lbl_80215D18[];
extern u8 lbl_802FA0B0[];
extern u8 lbl_802FA0F0[];
extern u8 lbl_802FA1F0[];
extern u8 lbl_802FA2B0[];
extern u8 lbl_802FA380[];
extern u8 lbl_802FA3C0[];
extern u8 lbl_802FA400[];
extern u8 lbl_80336728[];

extern void memcpy(void *, void *, u32);
extern void DCFlushRange(void *);
extern void fn_80184CB0(s32, void *, f32, f32, f32, f32);
extern void fn_80189A30(u8, u16, void *);

extern void fn_8013B10C(void);
extern void fn_8015CD34(void);
extern void fn_8015CD98(void);
extern void fn_8015CE60(void);
extern void fn_8015D214(void);
extern void fn_8015D25C(void);
extern void fn_8015DCC8(void);
extern void fn_8015DD34(void);
extern void fn_801624D4(void);
extern void fn_801651D0(void);
extern void fn_801656FC(void);
extern void fn_80165740(void);
extern void fn_80165798(void);
extern void fn_801658B0(void);
extern void fn_80166168(void);
extern void fn_801695A4(void);
extern void fn_80169BE8(void);
extern void fn_80169C44(void);
extern void fn_8016EBDC(void);
extern void fn_8017528C(void);
extern void fn_80175298(void);
extern void fn_80176834(void);
extern void fn_80176990(void);
extern void fn_80176A14(void);
extern void fn_80176B70(void);
extern void fn_80176BF0(void);
extern void fn_8017F58C(void);
extern void fn_80181810(void);
extern void fn_80181854(void);
extern void fn_801818A4(void);
extern void fn_801819CC(void);
extern void fn_80181D70(void);
extern void fn_80182178(void);
extern void fn_8018507C(void);
extern void fn_801884DC(void);
extern void fn_8018898C(void);
extern void fn_80188B60(void);
extern void fn_80189934(void);
extern void fn_80189950(void);
extern void fn_8019691C(void);
extern void fn_801EFB1C(void);
extern void fn_801F75F0(void);

void fn_80162620(u8 arg0, u16 arg1, void *arg2) {
    lbl_802FA440.field0 = arg0;
    lbl_802FA440.field2 = arg1;
    memcpy(lbl_802FA440.data, arg2, 0x14);
}

asm void fn_8016265C(void) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_802FA090@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_802FA090@l
    addi r4, r1, 0x8
    lwz r0, 0x4(r3)
    li r3, 0x0
    lwz r5, lbl_80386954@hiword(r0)
    cmpwi r0, 0x0
    stw r5, 0x8(r1)
    beq L_80162690
    lwz r3, lbl_80386950@hiword(r0)
L_80162690:
    lfs f1, lbl_8038694C@hiword(r0)
    lfs f2, lbl_80386948@hiword(r0)
    lfs f3, lbl_80386904@hiword(r0)
    lfs f4, lbl_80386900@hiword(r0)
    bl fn_80184CB0
    lis r3, lbl_802FA440@ha
    addi r4, r3, lbl_802FA440@l
    lbz r3, 0x0(r4)
    addi r5, r4, 0x4
    lhz r4, 0x2(r4)
    bl fn_80189A30
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801626CC(void) {
    nofralloc
    stwu r1, -0xf0(r1)
    mflr r0
    stw r0, 0xf4(r1)
    stfd f31, 0xe0(r1)
    psq_st f31, 0xe8(r1), 0, 0
    stfd f30, 0xd0(r1)
    psq_st f30, 0xd8(r1), 0, 0
    stmw r21, 0xa4(r1)
    lbz r0, 0x8(r3)
    fmr f30, f1
    mr r21, r3
    mr r31, r4
    cmplwi r0, 0x4
    bge L_80162714
    lwz r0, 0xc(r21)
    cmplwi r0, 0x0
    beq L_80162714
    mr r21, r0
L_80162714:
    lis r3, lbl_802FA0B0@ha
    lfs f1, lbl_8038AC60@hiword(r0)
    lfsu f0, lbl_802FA0B0@l(r3)
    fcmpu cr0, f0, f1
    bne L_801627B4
    lfs f0, 0x4(r3)
    fcmpu cr0, f0, f1
    bne L_801627B4
    lfs f0, 0x8(r3)
    fcmpu cr0, f0, f1
    bne L_801627B4
    lfs f0, 0xc(r3)
    fcmpu cr0, f0, f1
    bne L_801627B4
    lfs f0, 0x10(r3)
    fcmpu cr0, f0, f1
    bne L_801627B4
    lfs f0, 0x14(r3)
    fcmpu cr0, f0, f1
    bne L_801627B4
    lfs f0, 0x18(r3)
    fcmpu cr0, f0, f1
    bne L_801627B4
    lfs f0, 0x1c(r3)
    fcmpu cr0, f0, f1
    bne L_801627B4
    lfs f0, 0x20(r3)
    fcmpu cr0, f0, f1
    bne L_801627B4
    lfs f0, 0x24(r3)
    fcmpu cr0, f0, f1
    bne L_801627B4
    lfs f0, 0x28(r3)
    fcmpu cr0, f0, f1
    bne L_801627B4
    lfs f0, 0x2c(r3)
    fcmpu cr0, f0, f1
    bne L_801627B4
    li r0, -0x1
    b L_80162818
L_801627B4:
    lis r3, lbl_802FA2B0@ha
    lis r4, lbl_802FA0B0@ha
    lis r5, lbl_802FA3C0@ha
    addi r3, r3, lbl_802FA2B0@l
    addi r4, r4, lbl_802FA0B0@l
    addi r5, r5, lbl_802FA3C0@l
    bl fn_8015CE60
    bl fn_8015CD34
    lis r3, lbl_802FA3C0@ha
    addi r3, r3, lbl_802FA3C0@l
    bl fn_8015D214
    bl fn_8015DD34
    bl fn_8015DCC8
    lis r3, lbl_802FA400@ha
    addi r3, r3, lbl_802FA400@l
    bl fn_8015D25C
    bl fn_8015CD98
    lis r3, lbl_802FA0F0@ha
    lis r4, lbl_802FA3C0@ha
    lis r5, lbl_802FA380@ha
    addi r3, r3, lbl_802FA0F0@l
    addi r4, r4, lbl_802FA3C0@l
    addi r5, r5, lbl_802FA380@l
    bl fn_8015CE60
    li r0, 0x0
L_80162818:
    cmpwi r0, 0x0
    bne L_80162F28
    lis r5, lbl_802FA3C0@ha
    lis r4, lbl_802FA380@ha
    lis r3, lbl_802FA1F0@ha
    lhz r27, 0xa(r21)
    addi r26, r21, 0x20
    addi r29, r5, lbl_802FA3C0@l
    addi r30, r4, lbl_802FA380@l
    addi r25, r3, lbl_802FA1F0@l
    addi r24, r1, 0x48
    li r28, 0x0
    b L_80162F00
L_8016284C:
    lfs f0, 0x18(r29)
    lfs f1, 0x4(r26)
    lwz r0, lbl_80385938@hiword(r0)
    fmuls f0, f0, f1
    lfs f3, 0x8(r29)
    lfs f2, 0x0(r26)
    cmplwi r0, 0x1
    lfs f4, 0x28(r29)
    fmadds f0, f3, f2, f0
    lfs f3, 0x8(r26)
    lfs f5, 0x38(r29)
    fmadds f0, f4, f3, f0
    fadds f31, f5, f0
    bne L_801628A4
    lfs f1, 0xc(r26)
    lfs f0, lbl_8038AC60@hiword(r0)
    fsubs f1, f31, f1
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_801629BC
    li r0, 0x1
    b L_801629C0
L_801628A4:
    cmplwi r0, 0x2
    bne L_801629BC
    lfs f0, 0xc(r26)
    lfs f4, lbl_803868F4@hiword(r0)
    fsubs f5, f31, f0
    fcmpo cr0, f5, f4
    cror eq, gt, eq
    bne L_801628CC
    li r0, 0x1
    b L_801629C0
L_801628CC:
    fadds f5, f31, f0
    lfs f4, lbl_803868F0@hiword(r0)
    fcmpo cr0, f5, f4
    cror eq, lt, eq
    bne L_801628E8
    li r0, 0x1
    b L_801629C0
L_801628E8:
    lfs f4, 0x10(r30)
    lis r3, lbl_802FA380@ha
    lfs f5, lbl_802FA380@l(r3)
    fmuls f4, f4, f1
    lfs f6, 0x20(r30)
    lfs f7, 0x30(r30)
    fmadds f4, f5, f2, f4
    fmadds f4, f6, f3, f4
    fadds f4, f7, f4
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne L_80162920
    li r0, 0x1
    b L_801629C0
L_80162920:
    lfs f4, 0x18(r30)
    lfs f5, 0x8(r30)
    fmuls f4, f4, f1
    lfs f6, 0x28(r30)
    lfs f7, 0x38(r30)
    fmadds f4, f5, f2, f4
    fmadds f4, f6, f3, f4
    fadds f4, f7, f4
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne L_80162954
    li r0, 0x1
    b L_801629C0
L_80162954:
    lfs f4, 0x14(r30)
    lfs f5, 0x4(r30)
    fmuls f4, f4, f1
    lfs f6, 0x24(r30)
    lfs f7, 0x34(r30)
    fmadds f4, f5, f2, f4
    fmadds f4, f6, f3, f4
    fadds f4, f7, f4
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne L_80162988
    li r0, 0x1
    b L_801629C0
L_80162988:
    lfs f4, 0x1c(r30)
    lfs f5, 0xc(r30)
    fmuls f1, f4, f1
    lfs f4, 0x2c(r30)
    lfs f6, 0x3c(r30)
    fmadds f1, f5, f2, f1
    fmadds f1, f4, f3, f1
    fadds f1, f6, f1
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_801629BC
    li r0, 0x1
    b L_801629C0
L_801629BC:
    li r0, 0x0
L_801629C0:
    cmplwi r0, 0x0
    bne L_80162EF8
    lbz r21, 0x1b(r26)
    lwz r22, 0x20(r26)
    b L_80162A58
L_801629D4:
    lwz r0, 0x0(r22)
    rlwinm r0, r0, 0, 4, 23
    cmpwi r0, 0x300
    beq L_80162A00
    bge L_801629F4
    cmpwi r0, 0x200
    beq L_80162A00
    b L_80162A50
L_801629F4:
    cmpwi r0, 0x500
    beq L_80162A00
    b L_80162A50
L_80162A00:
    lbz r0, 0x19(r22)
    lwz r4, 0x1c(r26)
    slwi r3, r0, 3
    lhz r0, 0x64(r26)
    add r23, r4, r3
    sth r0, 0x4(r23)
    bl fn_8017528C
    stw r3, 0x0(r23)
    lbz r0, 0x6(r23)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lhz r0, 0x4(r23)
    clrlwi r4, r3, 16
    lbz r3, 0x7(r23)
    mullw r4, r0, r4
    lwz r0, 0x0(r23)
    mullw r3, r3, r4
    add r3, r0, r3
    bl fn_80175298
    bl fn_801818A4
L_80162A50:
    subi r21, r21, 0x1
    addi r22, r22, 0x20
L_80162A58:
    cmpwi r21, 0x0
    bne L_801629D4
    bl fn_8017528C
    lfs f1, 0x3c(r25)
    lfs f0, lbl_8038AC60@hiword(r0)
    stw r3, 0x38(r1)
    fcmpu cr0, f1, f0
    beq L_80162A8C
    lis r3, lbl_802FA1F0@ha
    li r4, 0x1
    addi r3, r3, lbl_802FA1F0@l
    bl fn_801884DC
    b L_80162B4C
L_80162A8C:
    lwz r0, 0x10(r26)
    clrrwi. r0, r0, 28
    beq L_80162AF4
    lis r4, lbl_802FA1F0@ha
    addi r3, r1, 0x50
    addi r4, r4, lbl_802FA1F0@l
    li r5, 0x40
    bl memcpy
    lwz r4, 0x10(r26)
    lis r0, 0x4330
    lfs f3, 0x7c(r1)
    addi r3, r1, 0x50
    srwi r4, r4, 28
    stw r0, 0x90(r1)
    fneg f2, f3
    lfs f4, lbl_8038AC64@hiword(r0)
    stw r4, 0x94(r1)
    li r4, 0x0
    lfd f1, lbl_8038AC78@hiword(r0)
    lfd f0, 0x90(r1)
    fmuls f2, f4, f2
    fsubs f0, f0, f1
    fnmsubs f0, f2, f0, f3
    stfs f0, 0x7c(r1)
    bl fn_801884DC
    b L_80162B4C
L_80162AF4:
    cmplwi r31, 0x2
    bne L_80162B3C
    lis r4, lbl_802FA1F0@ha
    addi r3, r1, 0x50
    addi r4, r4, lbl_802FA1F0@l
    li r5, 0x40
    bl memcpy
    lfs f1, 0x7c(r1)
    addi r3, r1, 0x50
    lfs f2, lbl_8038AC64@hiword(r0)
    li r4, 0x0
    fneg f0, f1
    lfs f3, lbl_8038AC68@hiword(r0)
    fmuls f0, f2, f0
    fnmsubs f0, f3, f0, f1
    stfs f0, 0x7c(r1)
    bl fn_801884DC
    b L_80162B4C
L_80162B3C:
    lis r3, lbl_802FA1F0@ha
    li r4, 0x0
    addi r3, r3, lbl_802FA1F0@l
    bl fn_801884DC
L_80162B4C:
    mr r3, r26
    bl fn_801695A4
    bl fn_8016265C
    lis r3, lbl_802FA3C0@ha
    li r4, 0x0
    addi r3, r3, lbl_802FA3C0@l
    bl fn_8018898C
    lis r3, lbl_802FA400@ha
    li r4, 0x0
    addi r3, r3, lbl_802FA400@l
    bl fn_80188B60
    lwz r0, lbl_80386A6C@hiword(r0)
    cmplwi r0, 0x0
    beq L_80162B98
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl fn_8018507C
    b L_80162BAC
L_80162B98:
    lwz r0, lbl_8038594C@hiword(r0)
    li r3, 0x1
    li r4, 0x3
    clrlwi r5, r0, 24
    bl fn_8018507C
L_80162BAC:
    lwz r3, lbl_80385940@hiword(r0)
    lwz r4, lbl_80385944@hiword(r0)
    lwz r0, lbl_80385948@hiword(r0)
    clrlwi r3, r3, 24
    clrlwi r4, r4, 24
    clrlwi r5, r0, 24
    bl fn_80189950
    bl fn_80189934
    cmplwi r31, 0x0
    bne L_80162CF4
    lbz r0, 0x19(r26)
    cmplwi r0, 0x0
    beq L_80162CF4
    lfs f0, lbl_8038AC6C@hiword(r0)
    fcmpo cr0, f30, f0
    cror eq, gt, eq
    bne L_80162CF4
    mr r3, r26
    bl fn_801624D4
    cmplwi r3, 0x0
    beq L_80162CF4
    bl fn_801818A4
    bl fn_8017528C
    lwz r0, 0x38(r1)
    subf r0, r0, r3
    stw r0, 0x3c(r1)
    lbz r0, 0x7f(r26)
    cmplwi r0, 0x0
    beq L_80162C2C
    lbz r0, 0x18(r26)
    cmplwi r0, 0x1
    beq L_80162CC4
L_80162C2C:
    lbz r4, 0x1b(r26)
    cmplwi r4, 0x8
    ble L_80162C4C
    lis r3, lbl_80215D18@ha
    addi r3, r3, lbl_80215D18@l
    crclr 6
    bl fn_801F75F0
L_80162C48:
    b L_80162C48
L_80162C4C:
    li r0, 0x1
    li r4, 0x1000
    stb r0, 0x18(r26)
    lwz r3, 0x78(r26)
    bl fn_80181810
    lwz r7, 0x60(r26)
    mr r3, r26
    lwz r8, 0x68(r26)
    addi r4, r1, 0x18
    li r5, 0x0
    li r6, 0x0
    bl fn_801651D0
    lfs f0, 0x4c(r26)
    lfs f1, lbl_8038AC70@hiword(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    mr r4, r3
    mr r3, r26
    addi r5, r1, 0x18
    li r6, 0x0
    li r7, 0x0
    bl fn_80169C44
    bl fn_80181854
    sth r3, 0x7c(r26)
    li r0, 0x1
    stb r0, 0x7f(r26)
    lwz r3, 0x78(r26)
    lhz r4, 0x7c(r26)
    bl DCFlushRange
L_80162CC4:
    lwz r0, 0x78(r26)
    li r21, 0x3
    li r23, 0x1
    li r22, 0x0
    stw r0, 0x40(r1)
    lhz r0, 0x7c(r26)
    stw r0, 0x44(r1)
    lwz r0, 0x58(r26)
    stw r0, 0x48(r1)
    lwz r0, 0x5c(r26)
    stw r0, 0x4c(r1)
    b L_80162D9C
L_80162CF4:
    li r0, 0x0
    mr r3, r26
    stb r0, 0x7f(r26)
    mr r5, r31
    addi r4, r1, 0x18
    addi r6, r1, 0x8
    lwz r7, 0x60(r26)
    lwz r8, 0x68(r26)
    bl fn_801651D0
    mr r22, r3
    cmplwi r22, 0x4
    beq L_80162D50
    lfs f0, 0x4c(r26)
    lfs f1, lbl_8038AC70@hiword(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    mr r4, r3
    mr r3, r26
    mr r6, r22
    addi r5, r1, 0x18
    addi r7, r1, 0x8
    bl fn_80169C44
L_80162D50:
    bl fn_801818A4
    bl fn_8017528C
    lwz r0, 0x38(r1)
    subf r0, r0, r3
    mr r3, r24
    stw r0, 0x3c(r1)
    lwz r0, 0x58(r26)
    stw r0, 0x40(r1)
    lwz r0, 0x5c(r26)
    stw r0, 0x44(r1)
    bl fn_80169BE8
    cmplwi r3, 0x0
    stw r3, 0x4c(r1)
    beq L_80162D94
    li r21, 0x3
    li r23, 0x5
    b L_80162D9C
L_80162D94:
    li r21, 0x2
    li r23, 0x1
L_80162D9C:
    cmpwi r22, 0x4
    beq L_80162EF8
    bge L_80162DCC
    cmpwi r22, 0x2
    bge L_80162DB4
    b L_80162DCC
L_80162DB4:
    fneg f1, f31
    mr r4, r21
    mr r5, r23
    addi r3, r1, 0x38
    bl fn_80176A14
    b L_80162EF8
L_80162DCC:
    lwz r0, lbl_80386A6C@hiword(r0)
    cmplwi r0, 0x0
    beq L_80162DEC
    mr r4, r21
    mr r5, r23
    addi r3, r1, 0x38
    bl fn_80176990
    b L_80162EF8
L_80162DEC:
    lwz r0, lbl_80386A68@hiword(r0)
    cmpwi r0, 0x1
    beq L_80162E90
    bge L_80162E08
    cmpwi r0, 0x0
    bge L_80162E14
    b L_80162EF8
L_80162E08:
    cmpwi r0, 0x3
    bge L_80162EF8
    b L_80162EA4
L_80162E14:
    lwz r0, 0x10(r26)
    rlwinm. r0, r0, 0, 28, 28
    beq L_80162E34
    mr r4, r21
    mr r5, r23
    addi r3, r1, 0x38
    bl fn_80176990
    b L_80162EF8
L_80162E34:
    lfs f0, 0x4c(r26)
    lfs f1, lbl_8038AC70@hiword(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    cmplwi r3, 0xff
    blt L_80162E60
    lwz r3, 0x20(r26)
    lbz r0, 0x1e(r3)
    cmplwi r0, 0xf
    bgt L_80162E78
L_80162E60:
    fneg f1, f31
    mr r4, r21
    mr r5, r23
    addi r3, r1, 0x38
    bl fn_80176A14
    b L_80162EF8
L_80162E78:
    fneg f1, f31
    mr r4, r21
    mr r5, r23
    addi r3, r1, 0x38
    bl fn_80176834
    b L_80162EF8
L_80162E90:
    mr r4, r21
    mr r5, r23
    addi r3, r1, 0x38
    bl fn_80176990
    b L_80162EF8
L_80162EA4:
    lfs f0, 0x4c(r26)
    lfs f1, lbl_8038AC70@hiword(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    cmplwi r3, 0xff
    blt L_80162ED0
    lwz r3, 0x20(r26)
    lbz r0, 0x1e(r3)
    cmplwi r0, 0xf
    bgt L_80162EE4
L_80162ED0:
    mr r4, r21
    mr r5, r23
    addi r3, r1, 0x38
    bl fn_80176B70
    b L_80162EF8
L_80162EE4:
    lfs f1, lbl_80386944@hiword(r0)
    mr r4, r21
    mr r5, r23
    addi r3, r1, 0x38
    bl fn_80176834
L_80162EF8:
    addi r28, r28, 0x1
    addi r26, r26, 0x80
L_80162F00:
    cmpw r28, r27
    blt L_8016284C
    lwz r0, lbl_80386A6C@hiword(r0)
    cmplwi r0, 0x0
    bne L_80162F28
    lwz r0, lbl_80386A68@hiword(r0)
    cmplwi r0, 0x2
    bne L_80162F28
    lfs f1, lbl_80386944@hiword(r0)
    bl fn_80176BF0
L_80162F28:
    psq_l f31, 0xe8(r1), 0, 0
    lfd f31, 0xe0(r1)
    psq_l f30, 0xd8(r1), 0, 0
    lfd f30, 0xd0(r1)
    lmw r21, 0xa4(r1)
    lwz r0, 0xf4(r1)
    mtlr r0
    addi r1, r1, 0xf0
    blr
}

asm void fn_80162F4C(void) {
    nofralloc
    stwu r1, -0x100(r1)
    mflr r0
    stw r0, 0x104(r1)
    stfd f31, 0xf0(r1)
    psq_st f31, 0xf8(r1), 0, 0
    stfd f30, 0xe0(r1)
    psq_st f30, 0xe8(r1), 0, 0
    stmw r19, 0xac(r1)
    lbz r0, 0x8(r3)
    fmr f30, f1
    mr r19, r3
    mr r25, r4
    cmplwi r0, 0x4
    mr r21, r5
    mr r20, r6
    bge L_80162F9C
    lwz r0, 0xc(r19)
    cmplwi r0, 0x0
    beq L_80162F9C
    mr r19, r0
L_80162F9C:
    lis r3, lbl_802FA0B0@ha
    lfs f1, lbl_8038AC60@hiword(r0)
    lfsu f0, lbl_802FA0B0@l(r3)
    fcmpu cr0, f0, f1
    bne L_8016303C
    lfs f0, 0x4(r3)
    fcmpu cr0, f0, f1
    bne L_8016303C
    lfs f0, 0x8(r3)
    fcmpu cr0, f0, f1
    bne L_8016303C
    lfs f0, 0xc(r3)
    fcmpu cr0, f0, f1
    bne L_8016303C
    lfs f0, 0x10(r3)
    fcmpu cr0, f0, f1
    bne L_8016303C
    lfs f0, 0x14(r3)
    fcmpu cr0, f0, f1
    bne L_8016303C
    lfs f0, 0x18(r3)
    fcmpu cr0, f0, f1
    bne L_8016303C
    lfs f0, 0x1c(r3)
    fcmpu cr0, f0, f1
    bne L_8016303C
    lfs f0, 0x20(r3)
    fcmpu cr0, f0, f1
    bne L_8016303C
    lfs f0, 0x24(r3)
    fcmpu cr0, f0, f1
    bne L_8016303C
    lfs f0, 0x28(r3)
    fcmpu cr0, f0, f1
    bne L_8016303C
    lfs f0, 0x2c(r3)
    fcmpu cr0, f0, f1
    bne L_8016303C
    li r0, -0x1
    b L_801630A0
L_8016303C:
    lis r3, lbl_802FA2B0@ha
    lis r4, lbl_802FA0B0@ha
    lis r5, lbl_802FA3C0@ha
    addi r3, r3, lbl_802FA2B0@l
    addi r4, r4, lbl_802FA0B0@l
    addi r5, r5, lbl_802FA3C0@l
    bl fn_8015CE60
    bl fn_8015CD34
    lis r3, lbl_802FA3C0@ha
    addi r3, r3, lbl_802FA3C0@l
    bl fn_8015D214
    bl fn_8015DD34
    bl fn_8015DCC8
    lis r3, lbl_802FA400@ha
    addi r3, r3, lbl_802FA400@l
    bl fn_8015D25C
    bl fn_8015CD98
    lis r3, lbl_802FA0F0@ha
    lis r4, lbl_802FA3C0@ha
    lis r5, lbl_802FA380@ha
    addi r3, r3, lbl_802FA0F0@l
    addi r4, r4, lbl_802FA3C0@l
    addi r5, r5, lbl_802FA380@l
    bl fn_8015CE60
    li r0, 0x0
L_801630A0:
    cmpwi r0, 0x0
    bne L_80163854
    lis r5, lbl_802FA3C0@ha
    lis r4, lbl_802FA380@ha
    lis r3, lbl_802FA1F0@ha
    lhz r24, 0xa(r19)
    mr r27, r21
    mr r28, r20
    addi r30, r19, 0x20
    addi r29, r5, lbl_802FA3C0@l
    addi r31, r4, lbl_802FA380@l
    addi r23, r3, lbl_802FA1F0@l
    addi r22, r1, 0x50
    li r26, 0x0
    b L_8016382C
L_801630DC:
    lfs f0, 0x18(r29)
    lfs f1, 0x4(r30)
    lwz r0, lbl_80385938@hiword(r0)
    fmuls f0, f0, f1
    lfs f3, 0x8(r29)
    lfs f2, 0x0(r30)
    cmplwi r0, 0x1
    lfs f4, 0x28(r29)
    fmadds f0, f3, f2, f0
    lfs f3, 0x8(r30)
    lfs f5, 0x38(r29)
    fmadds f0, f4, f3, f0
    fadds f31, f5, f0
    bne L_80163134
    lfs f1, 0xc(r30)
    lfs f0, lbl_8038AC60@hiword(r0)
    fsubs f1, f31, f1
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_8016324C
    li r0, 0x1
    b L_80163250
L_80163134:
    cmplwi r0, 0x2
    bne L_8016324C
    lfs f0, 0xc(r30)
    lfs f4, lbl_803868F4@hiword(r0)
    fsubs f5, f31, f0
    fcmpo cr0, f5, f4
    cror eq, gt, eq
    bne L_8016315C
    li r0, 0x1
    b L_80163250
L_8016315C:
    fadds f5, f31, f0
    lfs f4, lbl_803868F0@hiword(r0)
    fcmpo cr0, f5, f4
    cror eq, lt, eq
    bne L_80163178
    li r0, 0x1
    b L_80163250
L_80163178:
    lfs f4, 0x10(r31)
    lis r3, lbl_802FA380@ha
    lfs f5, lbl_802FA380@l(r3)
    fmuls f4, f4, f1
    lfs f6, 0x20(r31)
    lfs f7, 0x30(r31)
    fmadds f4, f5, f2, f4
    fmadds f4, f6, f3, f4
    fadds f4, f7, f4
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne L_801631B0
    li r0, 0x1
    b L_80163250
L_801631B0:
    lfs f4, 0x18(r31)
    lfs f5, 0x8(r31)
    fmuls f4, f4, f1
    lfs f6, 0x28(r31)
    lfs f7, 0x38(r31)
    fmadds f4, f5, f2, f4
    fmadds f4, f6, f3, f4
    fadds f4, f7, f4
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne L_801631E4
    li r0, 0x1
    b L_80163250
L_801631E4:
    lfs f4, 0x14(r31)
    lfs f5, 0x4(r31)
    fmuls f4, f4, f1
    lfs f6, 0x24(r31)
    lfs f7, 0x34(r31)
    fmadds f4, f5, f2, f4
    fmadds f4, f6, f3, f4
    fadds f4, f7, f4
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne L_80163218
    li r0, 0x1
    b L_80163250
L_80163218:
    lfs f4, 0x1c(r31)
    lfs f5, 0xc(r31)
    fmuls f1, f4, f1
    lfs f4, 0x2c(r31)
    lfs f6, 0x3c(r31)
    fmadds f1, f5, f2, f1
    fmadds f1, f4, f3, f1
    fadds f1, f6, f1
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_8016324C
    li r0, 0x1
    b L_80163250
L_8016324C:
    li r0, 0x0
L_80163250:
    cmplwi r0, 0x0
    bne L_80163824
    mr r3, r30
    mr r4, r27
    mr r5, r28
    addi r6, r1, 0xc
    addi r7, r1, 0x8
    bl fn_80166168
    lhz r3, 0x64(r30)
    lbz r0, 0x67(r30)
    lhz r4, 0x6c(r30)
    mullw r0, r3, r0
    cmplwi r4, 0x0
    slwi r0, r0, 2
    add r27, r27, r0
    beq L_801632A0
    lbz r0, 0x6f(r30)
    mullw r0, r4, r0
    slwi r0, r0, 2
    add r28, r28, r0
L_801632A0:
    lbz r19, 0x1b(r30)
    lwz r20, 0x20(r30)
    b L_80163330
L_801632AC:
    lwz r0, 0x0(r20)
    rlwinm r0, r0, 0, 4, 23
    cmpwi r0, 0x300
    beq L_801632D8
    bge L_801632CC
    cmpwi r0, 0x200
    beq L_801632D8
    b L_80163328
L_801632CC:
    cmpwi r0, 0x500
    beq L_801632D8
    b L_80163328
L_801632D8:
    lbz r0, 0x19(r20)
    lwz r4, 0x1c(r30)
    slwi r3, r0, 3
    lhz r0, 0x64(r30)
    add r21, r4, r3
    sth r0, 0x4(r21)
    bl fn_8017528C
    stw r3, 0x0(r21)
    lbz r0, 0x6(r21)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lhz r0, 0x4(r21)
    clrlwi r4, r3, 16
    lbz r3, 0x7(r21)
    mullw r4, r0, r4
    lwz r0, 0x0(r21)
    mullw r3, r3, r4
    add r3, r0, r3
    bl fn_80175298
    bl fn_801818A4
L_80163328:
    subi r19, r19, 0x1
    addi r20, r20, 0x20
L_80163330:
    cmpwi r19, 0x0
    bne L_801632AC
    bl fn_8017528C
    stw r3, 0x40(r1)
    bl fn_80189934
    lfs f1, 0x3c(r23)
    lfs f0, lbl_8038AC60@hiword(r0)
    fcmpu cr0, f1, f0
    beq L_80163368
    lis r3, lbl_802FA1F0@ha
    li r4, 0x1
    addi r3, r3, lbl_802FA1F0@l
    bl fn_801884DC
    b L_80163428
L_80163368:
    lwz r0, 0x10(r30)
    clrrwi. r0, r0, 28
    beq L_801633D0
    lis r4, lbl_802FA1F0@ha
    addi r3, r1, 0x58
    addi r4, r4, lbl_802FA1F0@l
    li r5, 0x40
    bl memcpy
    lwz r4, 0x10(r30)
    lis r0, 0x4330
    lfs f3, 0x84(r1)
    addi r3, r1, 0x58
    srwi r4, r4, 28
    stw r0, 0x98(r1)
    fneg f2, f3
    lfs f4, lbl_8038AC64@hiword(r0)
    stw r4, 0x9c(r1)
    li r4, 0x0
    lfd f1, lbl_8038AC78@hiword(r0)
    lfd f0, 0x98(r1)
    fmuls f2, f4, f2
    fsubs f0, f0, f1
    fnmsubs f0, f2, f0, f3
    stfs f0, 0x84(r1)
    bl fn_801884DC
    b L_80163428
L_801633D0:
    cmplwi r25, 0x2
    bne L_80163418
    lis r4, lbl_802FA1F0@ha
    addi r3, r1, 0x58
    addi r4, r4, lbl_802FA1F0@l
    li r5, 0x40
    bl memcpy
    lfs f1, 0x84(r1)
    addi r3, r1, 0x58
    lfs f2, lbl_8038AC64@hiword(r0)
    li r4, 0x0
    fneg f0, f1
    lfs f3, lbl_8038AC68@hiword(r0)
    fmuls f0, f2, f0
    fnmsubs f0, f3, f0, f1
    stfs f0, 0x84(r1)
    bl fn_801884DC
    b L_80163428
L_80163418:
    lis r3, lbl_802FA1F0@ha
    li r4, 0x0
    addi r3, r3, lbl_802FA1F0@l
    bl fn_801884DC
L_80163428:
    mr r3, r30
    bl fn_801695A4
    bl fn_8016265C
    lis r3, lbl_802FA3C0@ha
    li r4, 0x0
    addi r3, r3, lbl_802FA3C0@l
    bl fn_8018898C
    lis r3, lbl_802FA400@ha
    li r4, 0x0
    addi r3, r3, lbl_802FA400@l
    bl fn_80188B60
    lwz r0, lbl_80386A6C@hiword(r0)
    cmplwi r0, 0x0
    beq L_80163474
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl fn_8018507C
    b L_80163488
L_80163474:
    lwz r0, lbl_8038594C@hiword(r0)
    li r3, 0x1
    li r4, 0x3
    clrlwi r5, r0, 24
    bl fn_8018507C
L_80163488:
    lwz r3, lbl_80385940@hiword(r0)
    lwz r4, lbl_80385944@hiword(r0)
    lwz r0, lbl_80385948@hiword(r0)
    clrlwi r3, r3, 24
    clrlwi r4, r4, 24
    clrlwi r5, r0, 24
    bl fn_80189950
    cmplwi r25, 0x0
    bne L_80163620
    lbz r0, 0x19(r30)
    cmplwi r0, 0x0
    beq L_80163620
    lfs f0, lbl_8038AC6C@hiword(r0)
    fcmpo cr0, f30, f0
    cror eq, gt, eq
    bne L_80163620
    mr r3, r30
    bl fn_801624D4
    cmplwi r3, 0x0
    beq L_80163620
    lbz r0, 0x66(r30)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lbz r0, 0x67(r30)
    lwz r4, 0xc(r1)
    mullw r0, r0, r3
    li r3, 0x9
    clrlwi r5, r0, 24
    bl fn_80182178
    lhz r0, 0x6c(r30)
    cmplwi r0, 0x0
    beq L_8016352C
    lbz r0, 0x6e(r30)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lbz r0, 0x6f(r30)
    lwz r4, 0x8(r1)
    mullw r0, r0, r3
    li r3, 0xa
    clrlwi r5, r0, 24
    bl fn_80182178
L_8016352C:
    bl fn_801818A4
    bl fn_8017528C
    lwz r0, 0x40(r1)
    subf r0, r0, r3
    stw r0, 0x44(r1)
    lbz r0, 0x7f(r30)
    cmplwi r0, 0x0
    beq L_80163558
    lbz r0, 0x18(r30)
    cmplwi r0, 0x2
    beq L_801635F0
L_80163558:
    lbz r4, 0x1b(r30)
    cmplwi r4, 0x8
    ble L_80163578
    lis r3, lbl_80215D18@ha
    addi r3, r3, lbl_80215D18@l
    crclr 6
    bl fn_801F75F0
L_80163574:
    b L_80163574
L_80163578:
    li r0, 0x2
    li r4, 0x1000
    stb r0, 0x18(r30)
    lwz r3, 0x78(r30)
    bl fn_80181810
    mr r3, r30
    addi r4, r1, 0x20
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fn_801651D0
    lfs f0, 0x4c(r30)
    lfs f1, lbl_8038AC70@hiword(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    mr r4, r3
    mr r3, r30
    addi r5, r1, 0x20
    li r6, 0x0
    li r7, 0x0
    bl fn_80169C44
    bl fn_80181854
    sth r3, 0x7c(r30)
    li r0, 0x1
    stb r0, 0x7f(r30)
    lwz r3, 0x78(r30)
    lhz r4, 0x7c(r30)
    bl DCFlushRange
L_801635F0:
    lwz r0, 0x78(r30)
    li r19, 0x3
    li r20, 0x0
    li r21, 0x1
    stw r0, 0x48(r1)
    lhz r0, 0x7c(r30)
    stw r0, 0x4c(r1)
    lwz r0, 0x58(r30)
    stw r0, 0x50(r1)
    lwz r0, 0x5c(r30)
    stw r0, 0x54(r1)
    b L_801636C8
L_80163620:
    li r0, 0x0
    mr r3, r30
    stb r0, 0x7f(r30)
    mr r5, r25
    addi r4, r1, 0x20
    addi r6, r1, 0x10
    lwz r7, 0xc(r1)
    lwz r8, 0x8(r1)
    bl fn_801651D0
    mr r20, r3
    cmplwi r20, 0x4
    beq L_8016367C
    lfs f0, 0x4c(r30)
    lfs f1, lbl_8038AC70@hiword(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    mr r4, r3
    mr r3, r30
    mr r6, r20
    addi r5, r1, 0x20
    addi r7, r1, 0x10
    bl fn_80169C44
L_8016367C:
    bl fn_801818A4
    bl fn_8017528C
    lwz r0, 0x40(r1)
    subf r0, r0, r3
    mr r3, r22
    stw r0, 0x44(r1)
    lwz r0, 0x58(r30)
    stw r0, 0x48(r1)
    lwz r0, 0x5c(r30)
    stw r0, 0x4c(r1)
    bl fn_80169BE8
    cmplwi r3, 0x0
    stw r3, 0x54(r1)
    beq L_801636C0
    li r19, 0x3
    li r21, 0x5
    b L_801636C8
L_801636C0:
    li r19, 0x2
    li r21, 0x1
L_801636C8:
    cmpwi r20, 0x4
    beq L_80163824
    bge L_801636F8
    cmpwi r20, 0x2
    bge L_801636E0
    b L_801636F8
L_801636E0:
    fneg f1, f31
    mr r4, r19
    mr r5, r21
    addi r3, r1, 0x40
    bl fn_80176A14
    b L_80163824
L_801636F8:
    lwz r0, lbl_80386A6C@hiword(r0)
    cmplwi r0, 0x0
    beq L_80163718
    mr r4, r19
    mr r5, r21
    addi r3, r1, 0x40
    bl fn_80176990
    b L_80163824
L_80163718:
    lwz r0, lbl_80386A68@hiword(r0)
    cmpwi r0, 0x1
    beq L_801637BC
    bge L_80163734
    cmpwi r0, 0x0
    bge L_80163740
    b L_80163824
L_80163734:
    cmpwi r0, 0x3
    bge L_80163824
    b L_801637D0
L_80163740:
    lwz r0, 0x10(r30)
    rlwinm. r0, r0, 0, 28, 28
    beq L_80163760
    mr r4, r19
    mr r5, r21
    addi r3, r1, 0x40
    bl fn_80176990
    b L_80163824
L_80163760:
    lfs f0, 0x4c(r30)
    lfs f1, lbl_8038AC70@hiword(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    cmplwi r3, 0xff
    blt L_8016378C
    lwz r3, 0x20(r30)
    lbz r0, 0x1e(r3)
    cmplwi r0, 0xf
    bgt L_801637A4
L_8016378C:
    fneg f1, f31
    mr r4, r19
    mr r5, r21
    addi r3, r1, 0x40
    bl fn_80176A14
    b L_80163824
L_801637A4:
    fneg f1, f31
    mr r4, r19
    mr r5, r21
    addi r3, r1, 0x40
    bl fn_80176834
    b L_80163824
L_801637BC:
    mr r4, r19
    mr r5, r21
    addi r3, r1, 0x40
    bl fn_80176990
    b L_80163824
L_801637D0:
    lfs f0, 0x4c(r30)
    lfs f1, lbl_8038AC70@hiword(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    cmplwi r3, 0xff
    blt L_801637FC
    lwz r3, 0x20(r30)
    lbz r0, 0x1e(r3)
    cmplwi r0, 0xf
    bgt L_80163810
L_801637FC:
    mr r4, r19
    mr r5, r21
    addi r3, r1, 0x40
    bl fn_80176B70
    b L_80163824
L_80163810:
    lfs f1, lbl_80386944@hiword(r0)
    mr r4, r19
    mr r5, r21
    addi r3, r1, 0x40
    bl fn_80176834
L_80163824:
    addi r26, r26, 0x1
    addi r30, r30, 0x80
L_8016382C:
    cmpw r26, r24
    blt L_801630DC
    lwz r0, lbl_80386A6C@hiword(r0)
    cmplwi r0, 0x0
    bne L_80163854
    lwz r0, lbl_80386A68@hiword(r0)
    cmplwi r0, 0x2
    bne L_80163854
    lfs f1, lbl_80386944@hiword(r0)
    bl fn_80176BF0
L_80163854:
    psq_l f31, 0xf8(r1), 0, 0
    lfd f31, 0xf0(r1)
    psq_l f30, 0xe8(r1), 0, 0
    lfd f30, 0xe0(r1)
    lmw r19, 0xac(r1)
    lwz r0, 0x104(r1)
    mtlr r0
    addi r1, r1, 0x100
    blr
}

asm void fn_80163878(void) {
    nofralloc
    stwu r1, -0x100(r1)
    mflr r0
    stw r0, 0x104(r1)
    stfd f31, 0xf0(r1)
    psq_st f31, 0xf8(r1), 0, 0
    stfd f30, 0xe0(r1)
    psq_st f30, 0xe8(r1), 0, 0
    stfd f29, 0xd0(r1)
    psq_st f29, 0xd8(r1), 0, 0
    stmw r20, 0xa0(r1)
    lbz r0, 0x8(r3)
    fmr f29, f1
    fmr f30, f2
    mr r20, r3
    cmplwi r0, 0x4
    mr r21, r4
    mr r26, r5
    bge L_801638D0
    lwz r0, 0xc(r20)
    cmplwi r0, 0x0
    beq L_801638D0
    mr r20, r0
L_801638D0:
    lis r3, lbl_802FA0B0@ha
    lfs f1, lbl_8038AC60@hiword(r0)
    lfsu f0, lbl_802FA0B0@l(r3)
    fcmpu cr0, f0, f1
    bne L_80163970
    lfs f0, 0x4(r3)
    fcmpu cr0, f0, f1
    bne L_80163970
    lfs f0, 0x8(r3)
    fcmpu cr0, f0, f1
    bne L_80163970
    lfs f0, 0xc(r3)
    fcmpu cr0, f0, f1
    bne L_80163970
    lfs f0, 0x10(r3)
    fcmpu cr0, f0, f1
    bne L_80163970
    lfs f0, 0x14(r3)
    fcmpu cr0, f0, f1
    bne L_80163970
    lfs f0, 0x18(r3)
    fcmpu cr0, f0, f1
    bne L_80163970
    lfs f0, 0x1c(r3)
    fcmpu cr0, f0, f1
    bne L_80163970
    lfs f0, 0x20(r3)
    fcmpu cr0, f0, f1
    bne L_80163970
    lfs f0, 0x24(r3)
    fcmpu cr0, f0, f1
    bne L_80163970
    lfs f0, 0x28(r3)
    fcmpu cr0, f0, f1
    bne L_80163970
    lfs f0, 0x2c(r3)
    fcmpu cr0, f0, f1
    bne L_80163970
    li r0, -0x1
    b L_801639D4
L_80163970:
    lis r3, lbl_802FA2B0@ha
    lis r4, lbl_802FA0B0@ha
    lis r5, lbl_802FA3C0@ha
    addi r3, r3, lbl_802FA2B0@l
    addi r4, r4, lbl_802FA0B0@l
    addi r5, r5, lbl_802FA3C0@l
    bl fn_8015CE60
    bl fn_8015CD34
    lis r3, lbl_802FA3C0@ha
    addi r3, r3, lbl_802FA3C0@l
    bl fn_8015D214
    bl fn_8015DD34
    bl fn_8015DCC8
    lis r3, lbl_802FA400@ha
    addi r3, r3, lbl_802FA400@l
    bl fn_8015D25C
    bl fn_8015CD98
    lis r3, lbl_802FA0F0@ha
    lis r4, lbl_802FA3C0@ha
    lis r5, lbl_802FA380@ha
    addi r3, r3, lbl_802FA0F0@l
    addi r4, r4, lbl_802FA3C0@l
    addi r5, r5, lbl_802FA380@l
    bl fn_8015CE60
    li r0, 0x0
L_801639D4:
    cmpwi r0, 0x0
    bne L_80164158
    lis r5, lbl_802FA3C0@ha
    lis r4, lbl_802FA380@ha
    lis r3, lbl_802FA1F0@ha
    lhz r25, 0xa(r20)
    addi r30, r20, 0x20
    addi r28, r21, 0x20
    addi r29, r5, lbl_802FA3C0@l
    addi r31, r4, lbl_802FA380@l
    addi r24, r3, lbl_802FA1F0@l
    addi r23, r1, 0x50
    li r27, 0x0
    b L_80164130
L_80163A0C:
    lfs f0, 0x18(r29)
    lfs f1, 0x4(r30)
    lwz r0, lbl_80385938@hiword(r0)
    fmuls f0, f0, f1
    lfs f3, 0x8(r29)
    lfs f2, 0x0(r30)
    cmplwi r0, 0x1
    lfs f4, 0x28(r29)
    fmadds f0, f3, f2, f0
    lfs f3, 0x8(r30)
    lfs f5, 0x38(r29)
    fmadds f0, f4, f3, f0
    fadds f31, f5, f0
    bne L_80163A64
    lfs f1, 0xc(r30)
    lfs f0, lbl_8038AC60@hiword(r0)
    fsubs f1, f31, f1
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_80163B7C
    li r0, 0x1
    b L_80163B80
L_80163A64:
    cmplwi r0, 0x2
    bne L_80163B7C
    lfs f0, 0xc(r30)
    lfs f4, lbl_803868F4@hiword(r0)
    fsubs f5, f31, f0
    fcmpo cr0, f5, f4
    cror eq, gt, eq
    bne L_80163A8C
    li r0, 0x1
    b L_80163B80
L_80163A8C:
    fadds f5, f31, f0
    lfs f4, lbl_803868F0@hiword(r0)
    fcmpo cr0, f5, f4
    cror eq, lt, eq
    bne L_80163AA8
    li r0, 0x1
    b L_80163B80
L_80163AA8:
    lfs f4, 0x10(r31)
    lis r3, lbl_802FA380@ha
    lfs f5, lbl_802FA380@l(r3)
    fmuls f4, f4, f1
    lfs f6, 0x20(r31)
    lfs f7, 0x30(r31)
    fmadds f4, f5, f2, f4
    fmadds f4, f6, f3, f4
    fadds f4, f7, f4
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne L_80163AE0
    li r0, 0x1
    b L_80163B80
L_80163AE0:
    lfs f4, 0x18(r31)
    lfs f5, 0x8(r31)
    fmuls f4, f4, f1
    lfs f6, 0x28(r31)
    lfs f7, 0x38(r31)
    fmadds f4, f5, f2, f4
    fmadds f4, f6, f3, f4
    fadds f4, f7, f4
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne L_80163B14
    li r0, 0x1
    b L_80163B80
L_80163B14:
    lfs f4, 0x14(r31)
    lfs f5, 0x4(r31)
    fmuls f4, f4, f1
    lfs f6, 0x24(r31)
    lfs f7, 0x34(r31)
    fmadds f4, f5, f2, f4
    fmadds f4, f6, f3, f4
    fadds f4, f7, f4
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne L_80163B48
    li r0, 0x1
    b L_80163B80
L_80163B48:
    lfs f4, 0x1c(r31)
    lfs f5, 0xc(r31)
    fmuls f1, f4, f1
    lfs f4, 0x2c(r31)
    lfs f6, 0x3c(r31)
    fmadds f1, f5, f2, f1
    fmadds f1, f4, f3, f1
    fadds f1, f6, f1
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_80163B7C
    li r0, 0x1
    b L_80163B80
L_80163B7C:
    li r0, 0x0
L_80163B80:
    cmplwi r0, 0x0
    bne L_80164124
    fmr f1, f29
    mr r3, r30
    mr r4, r28
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl fn_80165798
    lbz r20, 0x1b(r30)
    lwz r21, 0x20(r30)
    b L_80163C30
L_80163BAC:
    lwz r0, 0x0(r21)
    rlwinm r0, r0, 0, 4, 23
    cmpwi r0, 0x300
    beq L_80163BD8
    bge L_80163BCC
    cmpwi r0, 0x200
    beq L_80163BD8
    b L_80163C28
L_80163BCC:
    cmpwi r0, 0x500
    beq L_80163BD8
    b L_80163C28
L_80163BD8:
    lbz r0, 0x19(r21)
    lwz r4, 0x1c(r30)
    slwi r3, r0, 3
    lhz r0, 0x64(r30)
    add r22, r4, r3
    sth r0, 0x4(r22)
    bl fn_8017528C
    stw r3, 0x0(r22)
    lbz r0, 0x6(r22)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lhz r0, 0x4(r22)
    clrlwi r4, r3, 16
    lbz r3, 0x7(r22)
    mullw r4, r0, r4
    lwz r0, 0x0(r22)
    mullw r3, r3, r4
    add r3, r0, r3
    bl fn_80175298
    bl fn_801818A4
L_80163C28:
    subi r20, r20, 0x1
    addi r21, r21, 0x20
L_80163C30:
    cmpwi r20, 0x0
    bne L_80163BAC
    bl fn_8017528C
    stw r3, 0x40(r1)
    bl fn_80189934
    lfs f1, 0x3c(r24)
    lfs f0, lbl_8038AC60@hiword(r0)
    fcmpu cr0, f1, f0
    beq L_80163C68
    lis r3, lbl_802FA1F0@ha
    li r4, 0x1
    addi r3, r3, lbl_802FA1F0@l
    bl fn_801884DC
    b L_80163D28
L_80163C68:
    lwz r0, 0x10(r30)
    clrrwi. r0, r0, 28
    beq L_80163CD0
    lis r4, lbl_802FA1F0@ha
    addi r3, r1, 0x58
    addi r4, r4, lbl_802FA1F0@l
    li r5, 0x40
    bl memcpy
    lwz r4, 0x10(r30)
    lis r0, 0x4330
    lfs f3, 0x84(r1)
    addi r3, r1, 0x58
    srwi r4, r4, 28
    stw r0, 0x98(r1)
    fneg f2, f3
    lfs f4, lbl_8038AC64@hiword(r0)
    stw r4, 0x9c(r1)
    li r4, 0x0
    lfd f1, lbl_8038AC78@hiword(r0)
    lfd f0, 0x98(r1)
    fmuls f2, f4, f2
    fsubs f0, f0, f1
    fnmsubs f0, f2, f0, f3
    stfs f0, 0x84(r1)
    bl fn_801884DC
    b L_80163D28
L_80163CD0:
    cmplwi r26, 0x2
    bne L_80163D18
    lis r4, lbl_802FA1F0@ha
    addi r3, r1, 0x58
    addi r4, r4, lbl_802FA1F0@l
    li r5, 0x40
    bl memcpy
    lfs f1, 0x84(r1)
    addi r3, r1, 0x58
    lfs f2, lbl_8038AC64@hiword(r0)
    li r4, 0x0
    fneg f0, f1
    lfs f3, lbl_8038AC68@hiword(r0)
    fmuls f0, f2, f0
    fnmsubs f0, f3, f0, f1
    stfs f0, 0x84(r1)
    bl fn_801884DC
    b L_80163D28
L_80163D18:
    lis r3, lbl_802FA1F0@ha
    li r4, 0x0
    addi r3, r3, lbl_802FA1F0@l
    bl fn_801884DC
L_80163D28:
    mr r3, r30
    bl fn_801695A4
    bl fn_8016265C
    lis r3, lbl_802FA3C0@ha
    li r4, 0x0
    addi r3, r3, lbl_802FA3C0@l
    bl fn_8018898C
    lis r3, lbl_802FA400@ha
    li r4, 0x0
    addi r3, r3, lbl_802FA400@l
    bl fn_80188B60
    lwz r0, lbl_80386A6C@hiword(r0)
    cmplwi r0, 0x0
    beq L_80163D74
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl fn_8018507C
    b L_80163D88
L_80163D74:
    lwz r0, lbl_8038594C@hiword(r0)
    li r3, 0x1
    li r4, 0x3
    clrlwi r5, r0, 24
    bl fn_8018507C
L_80163D88:
    lwz r3, lbl_80385940@hiword(r0)
    lwz r4, lbl_80385944@hiword(r0)
    lwz r0, lbl_80385948@hiword(r0)
    clrlwi r3, r3, 24
    clrlwi r4, r4, 24
    clrlwi r5, r0, 24
    bl fn_80189950
    cmplwi r26, 0x0
    bne L_80163F20
    lbz r0, 0x19(r30)
    cmplwi r0, 0x0
    beq L_80163F20
    lfs f0, lbl_8038AC6C@hiword(r0)
    fcmpo cr0, f30, f0
    cror eq, gt, eq
    bne L_80163F20
    mr r3, r30
    bl fn_801624D4
    cmplwi r3, 0x0
    beq L_80163F20
    lbz r0, 0x66(r30)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lbz r0, 0x67(r30)
    lwz r4, 0xc(r1)
    mullw r0, r0, r3
    li r3, 0x9
    clrlwi r5, r0, 24
    bl fn_80182178
    lhz r0, 0x6c(r30)
    cmplwi r0, 0x0
    beq L_80163E2C
    lbz r0, 0x6e(r30)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lbz r0, 0x6f(r30)
    lwz r4, 0x8(r1)
    mullw r0, r0, r3
    li r3, 0xa
    clrlwi r5, r0, 24
    bl fn_80182178
L_80163E2C:
    bl fn_801818A4
    bl fn_8017528C
    lwz r0, 0x40(r1)
    subf r0, r0, r3
    stw r0, 0x44(r1)
    lbz r0, 0x7f(r30)
    cmplwi r0, 0x0
    beq L_80163E58
    lbz r0, 0x18(r30)
    cmplwi r0, 0x2
    beq L_80163EF0
L_80163E58:
    lbz r4, 0x1b(r30)
    cmplwi r4, 0x8
    ble L_80163E78
    lis r3, lbl_80215D18@ha
    addi r3, r3, lbl_80215D18@l
    crclr 6
    bl fn_801F75F0
L_80163E74:
    b L_80163E74
L_80163E78:
    li r0, 0x2
    li r4, 0x1000
    stb r0, 0x18(r30)
    lwz r3, 0x78(r30)
    bl fn_80181810
    mr r3, r30
    addi r4, r1, 0x20
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fn_801651D0
    lfs f0, 0x4c(r30)
    lfs f1, lbl_8038AC70@hiword(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    mr r4, r3
    mr r3, r30
    addi r5, r1, 0x20
    li r6, 0x0
    li r7, 0x0
    bl fn_80169C44
    bl fn_80181854
    sth r3, 0x7c(r30)
    li r0, 0x1
    stb r0, 0x7f(r30)
    lwz r3, 0x78(r30)
    lhz r4, 0x7c(r30)
    bl DCFlushRange
L_80163EF0:
    lwz r0, 0x78(r30)
    li r20, 0x3
    li r21, 0x0
    li r22, 0x1
    stw r0, 0x48(r1)
    lhz r0, 0x7c(r30)
    stw r0, 0x4c(r1)
    lwz r0, 0x58(r30)
    stw r0, 0x50(r1)
    lwz r0, 0x5c(r30)
    stw r0, 0x54(r1)
    b L_80163FC8
L_80163F20:
    li r0, 0x0
    mr r3, r30
    stb r0, 0x7f(r30)
    mr r5, r26
    addi r4, r1, 0x20
    addi r6, r1, 0x10
    lwz r7, 0xc(r1)
    lwz r8, 0x8(r1)
    bl fn_801651D0
    mr r21, r3
    cmplwi r21, 0x4
    beq L_80163F7C
    lfs f0, 0x4c(r30)
    lfs f1, lbl_8038AC70@hiword(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    mr r4, r3
    mr r3, r30
    mr r6, r21
    addi r5, r1, 0x20
    addi r7, r1, 0x10
    bl fn_80169C44
L_80163F7C:
    bl fn_801818A4
    bl fn_8017528C
    lwz r0, 0x40(r1)
    subf r0, r0, r3
    mr r3, r23
    stw r0, 0x44(r1)
    lwz r0, 0x58(r30)
    stw r0, 0x48(r1)
    lwz r0, 0x5c(r30)
    stw r0, 0x4c(r1)
    bl fn_80169BE8
    cmplwi r3, 0x0
    stw r3, 0x54(r1)
    beq L_80163FC0
    li r20, 0x3
    li r22, 0x5
    b L_80163FC8
L_80163FC0:
    li r20, 0x2
    li r22, 0x1
L_80163FC8:
    cmpwi r21, 0x4
    beq L_80164124
    bge L_80163FF8
    cmpwi r21, 0x2
    bge L_80163FE0
    b L_80163FF8
L_80163FE0:
    fneg f1, f31
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x40
    bl fn_80176A14
    b L_80164124
L_80163FF8:
    lwz r0, lbl_80386A6C@hiword(r0)
    cmplwi r0, 0x0
    beq L_80164018
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x40
    bl fn_80176990
    b L_80164124
L_80164018:
    lwz r0, lbl_80386A68@hiword(r0)
    cmpwi r0, 0x1
    beq L_801640BC
    bge L_80164034
    cmpwi r0, 0x0
    bge L_80164040
    b L_80164124
L_80164034:
    cmpwi r0, 0x3
    bge L_80164124
    b L_801640D0
L_80164040:
    lwz r0, 0x10(r30)
    rlwinm. r0, r0, 0, 28, 28
    beq L_80164060
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x40
    bl fn_80176990
    b L_80164124
L_80164060:
    lfs f0, 0x4c(r30)
    lfs f1, lbl_8038AC70@hiword(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    cmplwi r3, 0xff
    blt L_8016408C
    lwz r3, 0x20(r30)
    lbz r0, 0x1e(r3)
    cmplwi r0, 0xf
    bgt L_801640A4
L_8016408C:
    fneg f1, f31
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x40
    bl fn_80176A14
    b L_80164124
L_801640A4:
    fneg f1, f31
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x40
    bl fn_80176834
    b L_80164124
L_801640BC:
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x40
    bl fn_80176990
    b L_80164124
L_801640D0:
    lfs f0, 0x4c(r30)
    lfs f1, lbl_8038AC70@hiword(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    cmplwi r3, 0xff
    blt L_801640FC
    lwz r3, 0x20(r30)
    lbz r0, 0x1e(r3)
    cmplwi r0, 0xf
    bgt L_80164110
L_801640FC:
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x40
    bl fn_80176B70
    b L_80164124
L_80164110:
    lfs f1, lbl_80386944@hiword(r0)
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x40
    bl fn_80176834
L_80164124:
    addi r27, r27, 0x1
    addi r30, r30, 0x80
    addi r28, r28, 0x80
L_80164130:
    cmpw r27, r25
    blt L_80163A0C
    lwz r0, lbl_80386A6C@hiword(r0)
    cmplwi r0, 0x0
    bne L_80164158
    lwz r0, lbl_80386A68@hiword(r0)
    cmplwi r0, 0x2
    bne L_80164158
    lfs f1, lbl_80386944@hiword(r0)
    bl fn_80176BF0
L_80164158:
    psq_l f31, 0xf8(r1), 0, 0
    lfd f31, 0xf0(r1)
    psq_l f30, 0xe8(r1), 0, 0
    lfd f30, 0xe0(r1)
    psq_l f29, 0xd8(r1), 0, 0
    lfd f29, 0xd0(r1)
    lmw r20, 0xa0(r1)
    lwz r0, 0x104(r1)
    mtlr r0
    addi r1, r1, 0x100
    blr
}

asm void fn_80164184(void) {
    nofralloc
    stwu r1, -0x100(r1)
    mflr r0
    stw r0, 0x104(r1)
    stfd f31, 0xf0(r1)
    psq_st f31, 0xf8(r1), 0, 0
    stfd f30, 0xe0(r1)
    psq_st f30, 0xe8(r1), 0, 0
    stmw r16, 0xa0(r1)
    mr r19, r3
    fmr f30, f1
    lbz r0, 0x8(r3)
    mr r31, r4
    mr r18, r5
    mr r20, r6
    cmplwi r0, 0x4
    mr r23, r7
    mr r17, r8
    mr r16, r9
    blt L_80164B4C
    lis r3, lbl_802FA0B0@ha
    lfs f1, lbl_8038AC60@hiword(r0)
    lfsu f0, lbl_802FA0B0@l(r3)
    fcmpu cr0, f0, f1
    bne L_80164270
    lfs f0, 0x4(r3)
    fcmpu cr0, f0, f1
    bne L_80164270
    lfs f0, 0x8(r3)
    fcmpu cr0, f0, f1
    bne L_80164270
    lfs f0, 0xc(r3)
    fcmpu cr0, f0, f1
    bne L_80164270
    lfs f0, 0x10(r3)
    fcmpu cr0, f0, f1
    bne L_80164270
    lfs f0, 0x14(r3)
    fcmpu cr0, f0, f1
    bne L_80164270
    lfs f0, 0x18(r3)
    fcmpu cr0, f0, f1
    bne L_80164270
    lfs f0, 0x1c(r3)
    fcmpu cr0, f0, f1
    bne L_80164270
    lfs f0, 0x20(r3)
    fcmpu cr0, f0, f1
    bne L_80164270
    lfs f0, 0x24(r3)
    fcmpu cr0, f0, f1
    bne L_80164270
    lfs f0, 0x28(r3)
    fcmpu cr0, f0, f1
    bne L_80164270
    lfs f0, 0x2c(r3)
    fcmpu cr0, f0, f1
    bne L_80164270
    li r0, -0x1
    b L_801642D4
L_80164270:
    lis r3, lbl_802FA2B0@ha
    lis r4, lbl_802FA0B0@ha
    lis r5, lbl_802FA3C0@ha
    addi r3, r3, lbl_802FA2B0@l
    addi r4, r4, lbl_802FA0B0@l
    addi r5, r5, lbl_802FA3C0@l
    bl fn_8015CE60
    bl fn_8015CD34
    lis r3, lbl_802FA3C0@ha
    addi r3, r3, lbl_802FA3C0@l
    bl fn_8015D214
    bl fn_8015DD34
    bl fn_8015DCC8
    lis r3, lbl_802FA400@ha
    addi r3, r3, lbl_802FA400@l
    bl fn_8015D25C
    bl fn_8015CD98
    lis r3, lbl_802FA0F0@ha
    lis r4, lbl_802FA3C0@ha
    lis r5, lbl_802FA380@ha
    addi r3, r3, lbl_802FA0F0@l
    addi r4, r4, lbl_802FA3C0@l
    addi r5, r5, lbl_802FA380@l
    bl fn_8015CE60
    li r0, 0x0
L_801642D4:
    cmpwi r0, 0x0
    bne L_80164B4C
    lis r5, lbl_802FA3C0@ha
    lis r4, lbl_802FA380@ha
    lis r3, lbl_802FA1F0@ha
    lhz r22, 0xa(r19)
    mr r26, r18
    mr r27, r17
    mr r25, r16
    addi r29, r19, 0x20
    addi r28, r5, lbl_802FA3C0@l
    addi r30, r4, lbl_802FA380@l
    addi r21, r3, lbl_802FA1F0@l
    addi r19, r1, 0x50
    li r24, 0x0
    b L_80164B24
L_80164314:
    lfs f0, 0x18(r28)
    lfs f1, 0x4(r29)
    lwz r0, lbl_80385938@hiword(r0)
    fmuls f0, f0, f1
    lfs f3, 0x8(r28)
    lfs f2, 0x0(r29)
    cmplwi r0, 0x1
    lfs f4, 0x28(r28)
    fmadds f0, f3, f2, f0
    lfs f3, 0x8(r29)
    lfs f5, 0x38(r28)
    fmadds f0, f4, f3, f0
    fadds f31, f5, f0
    bne L_8016436C
    lfs f1, 0xc(r29)
    lfs f0, lbl_8038AC60@hiword(r0)
    fsubs f1, f31, f1
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_80164484
    li r0, 0x1
    b L_80164488
L_8016436C:
    cmplwi r0, 0x2
    bne L_80164484
    lfs f0, 0xc(r29)
    lfs f4, lbl_803868F4@hiword(r0)
    fsubs f5, f31, f0
    fcmpo cr0, f5, f4
    cror eq, gt, eq
    bne L_80164394
    li r0, 0x1
    b L_80164488
L_80164394:
    fadds f5, f31, f0
    lfs f4, lbl_803868F0@hiword(r0)
    fcmpo cr0, f5, f4
    cror eq, lt, eq
    bne L_801643B0
    li r0, 0x1
    b L_80164488
L_801643B0:
    lfs f4, 0x10(r30)
    lis r3, lbl_802FA380@ha
    lfs f5, lbl_802FA380@l(r3)
    fmuls f4, f4, f1
    lfs f6, 0x20(r30)
    lfs f7, 0x30(r30)
    fmadds f4, f5, f2, f4
    fmadds f4, f6, f3, f4
    fadds f4, f7, f4
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne L_801643E8
    li r0, 0x1
    b L_80164488
L_801643E8:
    lfs f4, 0x18(r30)
    lfs f5, 0x8(r30)
    fmuls f4, f4, f1
    lfs f6, 0x28(r30)
    lfs f7, 0x38(r30)
    fmadds f4, f5, f2, f4
    fmadds f4, f6, f3, f4
    fadds f4, f7, f4
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne L_8016441C
    li r0, 0x1
    b L_80164488
L_8016441C:
    lfs f4, 0x14(r30)
    lfs f5, 0x4(r30)
    fmuls f4, f4, f1
    lfs f6, 0x24(r30)
    lfs f7, 0x34(r30)
    fmadds f4, f5, f2, f4
    fmadds f4, f6, f3, f4
    fadds f4, f7, f4
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne L_80164450
    li r0, 0x1
    b L_80164488
L_80164450:
    lfs f4, 0x1c(r30)
    lfs f5, 0xc(r30)
    fmuls f1, f4, f1
    lfs f4, 0x2c(r30)
    lfs f6, 0x3c(r30)
    fmadds f1, f5, f2, f1
    fmadds f1, f4, f3, f1
    fadds f1, f6, f1
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_80164484
    li r0, 0x1
    b L_80164488
L_80164484:
    li r0, 0x0
L_80164488:
    cmplwi r0, 0x0
    bne L_80164B1C
    mr r3, r29
    mr r4, r31
    mr r5, r26
    mr r6, r20
    mr r9, r27
    mr r10, r25
    addi r7, r1, 0xc
    addi r8, r1, 0x8
    bl fn_801658B0
    cmplwi r31, 0x0
    li r4, 0x0
    ble L_80164580
    cmplwi r31, 0x8
    subi r5, r31, 0x8
    ble L_80164550
    addi r0, r5, 0x7
    mr r3, r26
    srwi r0, r0, 3
    mtctr r0
    cmplwi r5, 0x0
    ble L_80164550
L_801644E4:
    lwz r5, 0x0(r3)
    addi r4, r4, 0x8
    addi r0, r5, 0x80
    stw r0, 0x0(r3)
    lwz r5, 0x4(r3)
    addi r0, r5, 0x80
    stw r0, 0x4(r3)
    lwz r5, 0x8(r3)
    addi r0, r5, 0x80
    stw r0, 0x8(r3)
    lwz r5, 0xc(r3)
    addi r0, r5, 0x80
    stw r0, 0xc(r3)
    lwz r5, 0x10(r3)
    addi r0, r5, 0x80
    stw r0, 0x10(r3)
    lwz r5, 0x14(r3)
    addi r0, r5, 0x80
    stw r0, 0x14(r3)
    lwz r5, 0x18(r3)
    addi r0, r5, 0x80
    stw r0, 0x18(r3)
    lwz r5, 0x1c(r3)
    addi r0, r5, 0x80
    stw r0, 0x1c(r3)
    addi r3, r3, 0x20
    bdnz L_801644E4
L_80164550:
    slwi r3, r4, 2
    subf r0, r4, r31
    add r5, r26, r3
    mtctr r0
    cmplw r4, r31
    bge L_80164580
L_80164568:
    lwz r3, 0x0(r5)
    addi r4, r4, 0x1
    addi r0, r3, 0x80
    stw r0, 0x0(r5)
    addi r5, r5, 0x4
    bdnz L_80164568
L_80164580:
    cmplwi r27, 0x0
    beq L_801645B8
    lhz r3, 0x64(r29)
    lbz r0, 0x67(r29)
    lhz r4, 0x6c(r29)
    mullw r0, r3, r0
    cmplwi r4, 0x0
    slwi r0, r0, 2
    add r27, r27, r0
    beq L_801645B8
    lbz r0, 0x6f(r29)
    mullw r0, r4, r0
    slwi r0, r0, 2
    add r25, r25, r0
L_801645B8:
    lbz r16, 0x1b(r29)
    lwz r17, 0x20(r29)
    b L_80164648
L_801645C4:
    lwz r0, 0x0(r17)
    rlwinm r0, r0, 0, 4, 23
    cmpwi r0, 0x300
    beq L_801645F0
    bge L_801645E4
    cmpwi r0, 0x200
    beq L_801645F0
    b L_80164640
L_801645E4:
    cmpwi r0, 0x500
    beq L_801645F0
    b L_80164640
L_801645F0:
    lbz r0, 0x19(r17)
    lwz r4, 0x1c(r29)
    slwi r3, r0, 3
    lhz r0, 0x64(r29)
    add r18, r4, r3
    sth r0, 0x4(r18)
    bl fn_8017528C
    stw r3, 0x0(r18)
    lbz r0, 0x6(r18)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lhz r0, 0x4(r18)
    clrlwi r4, r3, 16
    lbz r3, 0x7(r18)
    mullw r4, r0, r4
    lwz r0, 0x0(r18)
    mullw r3, r3, r4
    add r3, r0, r3
    bl fn_80175298
    bl fn_801818A4
L_80164640:
    subi r16, r16, 0x1
    addi r17, r17, 0x20
L_80164648:
    cmpwi r16, 0x0
    bne L_801645C4
    bl fn_8017528C
    stw r3, 0x40(r1)
    bl fn_80189934
    lfs f1, 0x3c(r21)
    lfs f0, lbl_8038AC60@hiword(r0)
    fcmpu cr0, f1, f0
    beq L_80164680
    lis r3, lbl_802FA1F0@ha
    li r4, 0x1
    addi r3, r3, lbl_802FA1F0@l
    bl fn_801884DC
    b L_80164740
L_80164680:
    lwz r0, 0x10(r29)
    clrrwi. r0, r0, 28
    beq L_801646E8
    lis r4, lbl_802FA1F0@ha
    addi r3, r1, 0x58
    addi r4, r4, lbl_802FA1F0@l
    li r5, 0x40
    bl memcpy
    lwz r4, 0x10(r29)
    lis r0, 0x4330
    lfs f3, 0x84(r1)
    addi r3, r1, 0x58
    srwi r4, r4, 28
    stw r0, 0x98(r1)
    fneg f2, f3
    lfs f4, lbl_8038AC64@hiword(r0)
    stw r4, 0x9c(r1)
    li r4, 0x0
    lfd f1, lbl_8038AC78@hiword(r0)
    lfd f0, 0x98(r1)
    fmuls f2, f4, f2
    fsubs f0, f0, f1
    fnmsubs f0, f2, f0, f3
    stfs f0, 0x84(r1)
    bl fn_801884DC
    b L_80164740
L_801646E8:
    cmplwi r23, 0x2
    bne L_80164730
    lis r4, lbl_802FA1F0@ha
    addi r3, r1, 0x58
    addi r4, r4, lbl_802FA1F0@l
    li r5, 0x40
    bl memcpy
    lfs f1, 0x84(r1)
    addi r3, r1, 0x58
    lfs f2, lbl_8038AC64@hiword(r0)
    li r4, 0x0
    fneg f0, f1
    lfs f3, lbl_8038AC68@hiword(r0)
    fmuls f0, f2, f0
    fnmsubs f0, f3, f0, f1
    stfs f0, 0x84(r1)
    bl fn_801884DC
    b L_80164740
L_80164730:
    lis r3, lbl_802FA1F0@ha
    li r4, 0x0
    addi r3, r3, lbl_802FA1F0@l
    bl fn_801884DC
L_80164740:
    mr r3, r29
    bl fn_801695A4
    bl fn_8016265C
    lis r3, lbl_802FA3C0@ha
    li r4, 0x0
    addi r3, r3, lbl_802FA3C0@l
    bl fn_8018898C
    lis r3, lbl_802FA400@ha
    li r4, 0x0
    addi r3, r3, lbl_802FA400@l
    bl fn_80188B60
    lwz r0, lbl_80386A6C@hiword(r0)
    cmplwi r0, 0x0
    beq L_8016478C
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl fn_8018507C
    b L_801647A0
L_8016478C:
    lwz r0, lbl_8038594C@hiword(r0)
    li r3, 0x1
    li r4, 0x3
    clrlwi r5, r0, 24
    bl fn_8018507C
L_801647A0:
    lwz r3, lbl_80385940@hiword(r0)
    lwz r4, lbl_80385944@hiword(r0)
    lwz r0, lbl_80385948@hiword(r0)
    clrlwi r3, r3, 24
    clrlwi r4, r4, 24
    clrlwi r5, r0, 24
    bl fn_80189950
    cmplwi r23, 0x0
    bne L_80164918
    lbz r0, 0x19(r29)
    cmplwi r0, 0x0
    beq L_80164918
    lfs f0, lbl_8038AC6C@hiword(r0)
    fcmpo cr0, f30, f0
    cror eq, gt, eq
    bne L_80164918
    mr r3, r29
    bl fn_801624D4
    cmplwi r3, 0x0
    beq L_80164918
    lbz r0, 0x66(r29)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lbz r0, 0x67(r29)
    lwz r4, 0xc(r1)
    mullw r0, r0, r3
    li r3, 0x9
    clrlwi r5, r0, 24
    bl fn_80182178
    lhz r0, 0x6c(r29)
    cmplwi r0, 0x0
    beq L_80164844
    lbz r0, 0x6e(r29)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lbz r0, 0x6f(r29)
    lwz r4, 0x8(r1)
    mullw r0, r0, r3
    li r3, 0xa
    clrlwi r5, r0, 24
    bl fn_80182178
L_80164844:
    bl fn_801818A4
    bl fn_8017528C
    lwz r0, 0x40(r1)
    subf r0, r0, r3
    stw r0, 0x44(r1)
    lbz r0, 0x7f(r29)
    cmplwi r0, 0x0
    beq L_80164870
    lbz r0, 0x18(r29)
    cmplwi r0, 0x1
    beq L_801648E8
L_80164870:
    li r0, 0x3
    li r4, 0x1000
    stb r0, 0x18(r29)
    lwz r3, 0x78(r29)
    bl fn_80181810
    mr r3, r29
    addi r4, r1, 0x20
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fn_801651D0
    lfs f0, 0x4c(r29)
    lfs f1, lbl_8038AC70@hiword(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    mr r4, r3
    mr r3, r29
    addi r5, r1, 0x20
    li r6, 0x0
    li r7, 0x0
    bl fn_80169C44
    bl fn_80181854
    sth r3, 0x7c(r29)
    li r0, 0x1
    stb r0, 0x7f(r29)
    lwz r3, 0x78(r29)
    lhz r4, 0x7c(r29)
    bl DCFlushRange
L_801648E8:
    lwz r0, 0x78(r29)
    li r16, 0x3
    li r17, 0x0
    li r18, 0x1
    stw r0, 0x48(r1)
    lhz r0, 0x7c(r29)
    stw r0, 0x4c(r1)
    lwz r0, 0x58(r29)
    stw r0, 0x50(r1)
    lwz r0, 0x5c(r29)
    stw r0, 0x54(r1)
    b L_801649C0
L_80164918:
    li r0, 0x0
    mr r3, r29
    stb r0, 0x7f(r29)
    mr r5, r23
    addi r4, r1, 0x20
    addi r6, r1, 0x10
    lwz r7, 0xc(r1)
    lwz r8, 0x8(r1)
    bl fn_801651D0
    mr r17, r3
    cmplwi r17, 0x4
    beq L_80164974
    lfs f0, 0x4c(r29)
    lfs f1, lbl_8038AC70@hiword(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    mr r4, r3
    mr r3, r29
    mr r6, r17
    addi r5, r1, 0x20
    addi r7, r1, 0x10
    bl fn_80169C44
L_80164974:
    bl fn_801818A4
    bl fn_8017528C
    lwz r0, 0x40(r1)
    subf r0, r0, r3
    mr r3, r19
    stw r0, 0x44(r1)
    lwz r0, 0x58(r29)
    stw r0, 0x48(r1)
    lwz r0, 0x5c(r29)
    stw r0, 0x4c(r1)
    bl fn_80169BE8
    cmplwi r3, 0x0
    stw r3, 0x54(r1)
    beq L_801649B8
    li r16, 0x3
    li r18, 0x5
    b L_801649C0
L_801649B8:
    li r16, 0x2
    li r18, 0x1
L_801649C0:
    cmpwi r17, 0x4
    beq L_80164B1C
    bge L_801649F0
    cmpwi r17, 0x2
    bge L_801649D8
    b L_801649F0
L_801649D8:
    fneg f1, f31
    mr r4, r16
    mr r5, r18
    addi r3, r1, 0x40
    bl fn_80176A14
    b L_80164B1C
L_801649F0:
    lwz r0, lbl_80386A6C@hiword(r0)
    cmplwi r0, 0x0
    beq L_80164A10
    mr r4, r16
    mr r5, r18
    addi r3, r1, 0x40
    bl fn_80176990
    b L_80164B1C
L_80164A10:
    lwz r0, lbl_80386A68@hiword(r0)
    cmpwi r0, 0x1
    beq L_80164AB4
    bge L_80164A2C
    cmpwi r0, 0x0
    bge L_80164A38
    b L_80164B1C
L_80164A2C:
    cmpwi r0, 0x3
    bge L_80164B1C
    b L_80164AC8
L_80164A38:
    lwz r0, 0x10(r29)
    rlwinm. r0, r0, 0, 28, 28
    beq L_80164A58
    mr r4, r16
    mr r5, r18
    addi r3, r1, 0x40
    bl fn_80176990
    b L_80164B1C
L_80164A58:
    lfs f0, 0x4c(r29)
    lfs f1, lbl_8038AC70@hiword(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    cmplwi r3, 0xff
    blt L_80164A84
    lwz r3, 0x20(r29)
    lbz r0, 0x1e(r3)
    cmplwi r0, 0xf
    bgt L_80164A9C
L_80164A84:
    fneg f1, f31
    mr r4, r16
    mr r5, r18
    addi r3, r1, 0x40
    bl fn_80176A14
    b L_80164B1C
L_80164A9C:
    fneg f1, f31
    mr r4, r16
    mr r5, r18
    addi r3, r1, 0x40
    bl fn_80176834
    b L_80164B1C
L_80164AB4:
    mr r4, r16
    mr r5, r18
    addi r3, r1, 0x40
    bl fn_80176990
    b L_80164B1C
L_80164AC8:
    lfs f0, 0x4c(r29)
    lfs f1, lbl_8038AC70@hiword(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    cmplwi r3, 0xff
    blt L_80164AF4
    lwz r3, 0x20(r29)
    lbz r0, 0x1e(r3)
    cmplwi r0, 0xf
    bgt L_80164B08
L_80164AF4:
    mr r4, r16
    mr r5, r18
    addi r3, r1, 0x40
    bl fn_80176B70
    b L_80164B1C
L_80164B08:
    lfs f1, lbl_80386944@hiword(r0)
    mr r4, r16
    mr r5, r18
    addi r3, r1, 0x40
    bl fn_80176834
L_80164B1C:
    addi r24, r24, 0x1
    addi r29, r29, 0x80
L_80164B24:
    cmpw r24, r22
    blt L_80164314
    lwz r0, lbl_80386A6C@hiword(r0)
    cmplwi r0, 0x0
    bne L_80164B4C
    lwz r0, lbl_80386A68@hiword(r0)
    cmplwi r0, 0x2
    bne L_80164B4C
    lfs f1, lbl_80386944@hiword(r0)
    bl fn_80176BF0
L_80164B4C:
    psq_l f31, 0xf8(r1), 0, 0
    lfd f31, 0xf0(r1)
    psq_l f30, 0xe8(r1), 0, 0
    lfd f30, 0xe0(r1)
    lmw r16, 0xa0(r1)
    lwz r0, 0x104(r1)
    mtlr r0
    addi r1, r1, 0x100
    blr
}

asm void fn_80164B70(void) {
    nofralloc
    stwu r1, -0xc0(r1)
    mflr r0
    stw r0, 0xc4(r1)
    stfd f31, 0xb0(r1)
    psq_st f31, 0xb8(r1), 0, 0
    stmw r22, 0x88(r1)
    lbz r0, 0x8(r3)
    mr r31, r4
    mr r25, r3
    cmplwi r0, 0x4
    bge L_80164BAC
    lwz r0, 0xc(r25)
    cmplwi r0, 0x0
    beq L_80164BAC
    mr r25, r0
L_80164BAC:
    lis r3, lbl_802FA0B0@ha
    lfs f1, lbl_8038AC60@hiword(r0)
    lfsu f0, lbl_802FA0B0@l(r3)
    fcmpu cr0, f0, f1
    bne L_80164C4C
    lfs f0, 0x4(r3)
    fcmpu cr0, f0, f1
    bne L_80164C4C
    lfs f0, 0x8(r3)
    fcmpu cr0, f0, f1
    bne L_80164C4C
    lfs f0, 0xc(r3)
    fcmpu cr0, f0, f1
    bne L_80164C4C
    lfs f0, 0x10(r3)
    fcmpu cr0, f0, f1
    bne L_80164C4C
    lfs f0, 0x14(r3)
    fcmpu cr0, f0, f1
    bne L_80164C4C
    lfs f0, 0x18(r3)
    fcmpu cr0, f0, f1
    bne L_80164C4C
    lfs f0, 0x1c(r3)
    fcmpu cr0, f0, f1
    bne L_80164C4C
    lfs f0, 0x20(r3)
    fcmpu cr0, f0, f1
    bne L_80164C4C
    lfs f0, 0x24(r3)
    fcmpu cr0, f0, f1
    bne L_80164C4C
    lfs f0, 0x28(r3)
    fcmpu cr0, f0, f1
    bne L_80164C4C
    lfs f0, 0x2c(r3)
    fcmpu cr0, f0, f1
    bne L_80164C4C
    li r0, -0x1
    b L_80164CB0
L_80164C4C:
    lis r3, lbl_802FA2B0@ha
    lis r4, lbl_802FA0B0@ha
    lis r5, lbl_802FA3C0@ha
    addi r3, r3, lbl_802FA2B0@l
    addi r4, r4, lbl_802FA0B0@l
    addi r5, r5, lbl_802FA3C0@l
    bl fn_8015CE60
    bl fn_8015CD34
    lis r3, lbl_802FA3C0@ha
    addi r3, r3, lbl_802FA3C0@l
    bl fn_8015D214
    bl fn_8015DD34
    bl fn_8015DCC8
    lis r3, lbl_802FA400@ha
    addi r3, r3, lbl_802FA400@l
    bl fn_8015D25C
    bl fn_8015CD98
    lis r3, lbl_802FA0F0@ha
    lis r4, lbl_802FA3C0@ha
    lis r5, lbl_802FA380@ha
    addi r3, r3, lbl_802FA0F0@l
    addi r4, r4, lbl_802FA3C0@l
    addi r5, r5, lbl_802FA380@l
    bl fn_8015CE60
    li r0, 0x0
L_80164CB0:
    cmpwi r0, 0x0
    bne L_801651B4
    lis r5, lbl_802FA3C0@ha
    lis r4, lbl_802FA380@ha
    lis r3, lbl_802FA1F0@ha
    lhz r24, 0xa(r25)
    addi r23, r25, 0x20
    addi r28, r5, lbl_802FA3C0@l
    addi r29, r4, lbl_802FA380@l
    addi r30, r3, lbl_802FA1F0@l
    li r25, 0x0
    b L_801651AC
L_80164CE0:
    lfs f0, 0x18(r28)
    lfs f1, 0x4(r23)
    lwz r0, lbl_80385938@hiword(r0)
    fmuls f0, f0, f1
    lfs f3, 0x8(r28)
    lfs f2, 0x0(r23)
    cmplwi r0, 0x1
    lfs f4, 0x28(r28)
    fmadds f0, f3, f2, f0
    lfs f3, 0x8(r23)
    lfs f5, 0x38(r28)
    fmadds f0, f4, f3, f0
    fadds f31, f5, f0
    bne L_80164D38
    lfs f1, 0xc(r23)
    lfs f0, lbl_8038AC60@hiword(r0)
    fsubs f1, f31, f1
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_80164E50
    li r0, 0x1
    b L_80164E54
L_80164D38:
    cmplwi r0, 0x2
    bne L_80164E50
    lfs f0, 0xc(r23)
    lfs f4, lbl_803868F4@hiword(r0)
    fsubs f5, f31, f0
    fcmpo cr0, f5, f4
    cror eq, gt, eq
    bne L_80164D60
    li r0, 0x1
    b L_80164E54
L_80164D60:
    fadds f5, f31, f0
    lfs f4, lbl_803868F0@hiword(r0)
    fcmpo cr0, f5, f4
    cror eq, lt, eq
    bne L_80164D7C
    li r0, 0x1
    b L_80164E54
L_80164D7C:
    lfs f4, 0x10(r29)
    lis r3, lbl_802FA380@ha
    lfs f5, lbl_802FA380@l(r3)
    fmuls f4, f4, f1
    lfs f6, 0x20(r29)
    lfs f7, 0x30(r29)
    fmadds f4, f5, f2, f4
    fmadds f4, f6, f3, f4
    fadds f4, f7, f4
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne L_80164DB4
    li r0, 0x1
    b L_80164E54
L_80164DB4:
    lfs f4, 0x18(r29)
    lfs f5, 0x8(r29)
    fmuls f4, f4, f1
    lfs f6, 0x28(r29)
    lfs f7, 0x38(r29)
    fmadds f4, f5, f2, f4
    fmadds f4, f6, f3, f4
    fadds f4, f7, f4
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne L_80164DE8
    li r0, 0x1
    b L_80164E54
L_80164DE8:
    lfs f4, 0x14(r29)
    lfs f5, 0x4(r29)
    fmuls f4, f4, f1
    lfs f6, 0x24(r29)
    lfs f7, 0x34(r29)
    fmadds f4, f5, f2, f4
    fmadds f4, f6, f3, f4
    fadds f4, f7, f4
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne L_80164E1C
    li r0, 0x1
    b L_80164E54
L_80164E1C:
    lfs f4, 0x1c(r29)
    lfs f5, 0xc(r29)
    fmuls f1, f4, f1
    lfs f4, 0x2c(r29)
    lfs f6, 0x3c(r29)
    fmadds f1, f5, f2, f1
    fmadds f1, f4, f3, f1
    fadds f1, f6, f1
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_80164E50
    li r0, 0x1
    b L_80164E54
L_80164E50:
    li r0, 0x0
L_80164E54:
    cmplwi r0, 0x0
    bne L_801651A4
    lbz r26, 0x1b(r23)
    lwz r27, 0x20(r23)
    b L_80164EEC
L_80164E68:
    lwz r0, 0x0(r27)
    rlwinm r0, r0, 0, 4, 23
    cmpwi r0, 0x300
    beq L_80164E94
    bge L_80164E88
    cmpwi r0, 0x200
    beq L_80164E94
    b L_80164EE4
L_80164E88:
    cmpwi r0, 0x500
    beq L_80164E94
    b L_80164EE4
L_80164E94:
    lbz r0, 0x19(r27)
    lwz r4, 0x1c(r23)
    slwi r3, r0, 3
    lhz r0, 0x64(r23)
    add r22, r4, r3
    sth r0, 0x4(r22)
    bl fn_8017528C
    stw r3, 0x0(r22)
    lbz r0, 0x6(r22)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lhz r0, 0x4(r22)
    clrlwi r4, r3, 16
    lbz r3, 0x7(r22)
    mullw r4, r0, r4
    lwz r0, 0x0(r22)
    mullw r3, r3, r4
    add r3, r0, r3
    bl fn_80175298
    bl fn_801818A4
L_80164EE4:
    subi r26, r26, 0x1
    addi r27, r27, 0x20
L_80164EEC:
    cmpwi r26, 0x0
    bne L_80164E68
    bl fn_8017528C
    lfs f1, 0x3c(r30)
    lfs f0, lbl_8038AC60@hiword(r0)
    stw r3, 0x58(r1)
    fcmpu cr0, f1, f0
    beq L_80164F20
    lis r3, lbl_802FA1F0@ha
    li r4, 0x1
    addi r3, r3, lbl_802FA1F0@l
    bl fn_801884DC
    b L_80164F98
L_80164F20:
    lwz r0, 0x10(r23)
    clrrwi. r0, r0, 28
    beq L_80164F88
    lis r4, lbl_802FA1F0@ha
    addi r3, r1, 0x18
    addi r4, r4, lbl_802FA1F0@l
    li r5, 0x40
    bl memcpy
    lwz r4, 0x10(r23)
    lis r0, 0x4330
    lfs f3, 0x44(r1)
    addi r3, r1, 0x18
    srwi r4, r4, 28
    stw r0, 0x80(r1)
    fneg f2, f3
    lfs f4, lbl_8038AC64@hiword(r0)
    stw r4, 0x84(r1)
    li r4, 0x0
    lfd f1, lbl_8038AC78@hiword(r0)
    lfd f0, 0x80(r1)
    fmuls f2, f4, f2
    fsubs f0, f0, f1
    fnmsubs f0, f2, f0, f3
    stfs f0, 0x44(r1)
    bl fn_801884DC
    b L_80164F98
L_80164F88:
    lis r3, lbl_802FA1F0@ha
    li r4, 0x0
    addi r3, r3, lbl_802FA1F0@l
    bl fn_801884DC
L_80164F98:
    lis r3, lbl_802FA3C0@ha
    li r4, 0x0
    addi r3, r3, lbl_802FA3C0@l
    bl fn_8018898C
    lis r3, lbl_802FA400@ha
    li r4, 0x0
    addi r3, r3, lbl_802FA400@l
    bl fn_80188B60
    lwz r0, lbl_80386A6C@hiword(r0)
    cmplwi r0, 0x0
    beq L_80164FD8
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl fn_8018507C
    b L_80164FEC
L_80164FD8:
    lwz r0, lbl_8038594C@hiword(r0)
    li r3, 0x1
    li r4, 0x3
    clrlwi r5, r0, 24
    bl fn_8018507C
L_80164FEC:
    lwz r3, lbl_80385940@hiword(r0)
    lwz r4, lbl_80385944@hiword(r0)
    lwz r0, lbl_80385948@hiword(r0)
    clrlwi r3, r3, 24
    clrlwi r4, r4, 24
    clrlwi r5, r0, 24
    bl fn_80189950
    lwz r7, 0x60(r23)
    mr r3, r23
    lwz r8, 0x68(r23)
    li r4, 0x0
    li r5, -0x1
    li r6, 0x0
    bl fn_801651D0
    lwz r6, 0x0(r31)
    addi r3, r1, 0x8
    lwz r5, 0x4(r31)
    lwz r4, 0x8(r31)
    lwz r0, 0xc(r31)
    stw r6, 0x8(r1)
    stw r5, 0xc(r1)
    stw r4, 0x10(r1)
    stw r0, 0x14(r1)
    bl fn_8016EBDC
    bl fn_801818A4
    bl fn_8017528C
    lwz r4, 0x58(r1)
    lwz r0, lbl_80386A6C@hiword(r0)
    subf r3, r4, r3
    stw r3, 0x5c(r1)
    cmplwi r0, 0x0
    lwz r0, 0x58(r23)
    stw r0, 0x60(r1)
    lwz r0, 0x5c(r23)
    stw r0, 0x64(r1)
    beq L_80165090
    addi r3, r1, 0x58
    li r4, 0x2
    li r5, 0x1
    bl fn_80176990
    b L_801651A4
L_80165090:
    lwz r0, lbl_80386A68@hiword(r0)
    cmpwi r0, 0x1
    beq L_80165138
    bge L_801650AC
    cmpwi r0, 0x0
    bge L_801650B8
    b L_801651A4
L_801650AC:
    cmpwi r0, 0x3
    bge L_801651A4
    b L_8016514C
L_801650B8:
    lwz r0, 0x10(r23)
    rlwinm. r0, r0, 0, 28, 28
    beq L_801650D8
    addi r3, r1, 0x58
    li r4, 0x2
    li r5, 0x1
    bl fn_80176990
    b L_801651A4
L_801650D8:
    lfs f1, lbl_8038AC6C@hiword(r0)
    lfs f0, 0x4c(r23)
    lfs f2, lbl_8038AC70@hiword(r0)
    fmuls f0, f1, f0
    fmuls f1, f2, f0
    bl fn_801EFB1C
    cmplwi r3, 0xff
    blt L_80165108
    lwz r3, 0x20(r23)
    lbz r0, 0x1e(r3)
    cmplwi r0, 0xf
    bgt L_80165120
L_80165108:
    fneg f1, f31
    addi r3, r1, 0x58
    li r4, 0x2
    li r5, 0x1
    bl fn_80176A14
    b L_801651A4
L_80165120:
    fneg f1, f31
    addi r3, r1, 0x58
    li r4, 0x2
    li r5, 0x1
    bl fn_80176834
    b L_801651A4
L_80165138:
    addi r3, r1, 0x58
    li r4, 0x2
    li r5, 0x1
    bl fn_80176990
    b L_801651A4
L_8016514C:
    lfs f1, lbl_8038AC6C@hiword(r0)
    lfs f0, 0x4c(r23)
    lfs f2, lbl_8038AC70@hiword(r0)
    fmuls f0, f1, f0
    fmuls f1, f2, f0
    bl fn_801EFB1C
    cmplwi r3, 0xff
    blt L_8016517C
    lwz r3, 0x20(r23)
    lbz r0, 0x1e(r3)
    cmplwi r0, 0xf
    bgt L_80165190
L_8016517C:
    addi r3, r1, 0x58
    li r4, 0x2
    li r5, 0x1
    bl fn_80176B70
    b L_801651A4
L_80165190:
    lfs f1, lbl_80386944@hiword(r0)
    addi r3, r1, 0x58
    li r4, 0x2
    li r5, 0x1
    bl fn_80176834
L_801651A4:
    addi r25, r25, 0x1
    addi r23, r23, 0x80
L_801651AC:
    cmpw r25, r24
    blt L_80164CE0
L_801651B4:
    psq_l f31, 0xb8(r1), 0, 0
    lfd f31, 0xb0(r1)
    lmw r22, 0x88(r1)
    lwz r0, 0xc4(r1)
    mtlr r0
    addi r1, r1, 0xc0
    blr
}

asm void fn_801651D0(void) {
    nofralloc
    stwu r1, -0x2e0(r1)
    mflr r0
    stw r0, 0x2e4(r1)
    stmw r19, 0x2ac(r1)
    mr r31, r5
    addis r0, r31, 0x1
    mr r29, r3
    cmplwi r0, 0xffff
    mr r23, r4
    mr r28, r6
    mr r27, r7
    mr r26, r8
    li r25, 0x0
    li r30, 0x0
    bne L_80165214
    li r31, 0x0
    b L_801653E8
L_80165214:
    cmplwi r31, 0x2
    bne L_80165224
    li r20, 0x0
    b L_801652B4
L_80165224:
    lwz r19, 0x20(r29)
    mr r24, r23
    li r21, 0x0
    b L_801652A4
L_80165234:
    lwz r0, 0x0(r19)
    rlwinm r0, r0, 0, 4, 23
    cmpwi r0, 0x300
    beq L_80165248
    b L_80165254
L_80165248:
    li r8, 0x1
    li r9, 0x0
    b L_8016525C
L_80165254:
    li r9, 0x0
    li r8, 0x0
L_8016525C:
    lwz r5, 0x4(r19)
    mr r3, r21
    lwz r6, 0x8(r19)
    mr r4, r25
    lwz r7, 0xc(r19)
    bl fn_8017F58C
    cmpwi r3, 0xe
    stw r3, 0x0(r24)
    bge L_80165294
    cmpwi r3, 0xc
    bge L_8016528C
    b L_80165294
L_8016528C:
    addi r25, r25, 0x2
    b L_80165298
L_80165294:
    addi r25, r25, 0x1
L_80165298:
    addi r24, r24, 0x4
    addi r21, r21, 0x1
    addi r19, r19, 0x20
L_801652A4:
    lbz r0, 0x1b(r29)
    cmplw r21, r0
    blt L_80165234
    mr r20, r0
L_801652B4:
    cmplwi r31, 0x0
    beq L_801653E4
    lis r3, lbl_80336728@ha
    li r24, 0x0
    addi r0, r3, lbl_80336728@l
    li r21, 0x0
    mr r19, r0
    b L_80165380
L_801652D4:
    lwz r0, 0x0(r19)
    cmplwi r0, 0x0
    beq L_80165378
    mr r3, r21
    bl fn_8019691C
    mr r4, r29
    addi r3, r19, 0x40
    addi r5, r1, 0x8
    bl fn_8013B10C
    lfs f3, 0x10(r1)
    lfs f2, 0xc(r29)
    lfs f0, 0x14(r19)
    fsubs f1, f3, f2
    fcmpo cr0, f1, f0
    bgt L_80165378
    fadds f1, f3, f2
    lfs f0, 0x18(r19)
    fcmpo cr0, f1, f0
    blt L_80165378
    stw r21, 0x0(r28)
    add r22, r24, r20
    mr r3, r22
    mr r4, r25
    lwz r5, 0x8(r19)
    li r6, 0x90
    li r7, 0x0
    li r8, 0x0
    li r9, 0x0
    addi r28, r28, 0x4
    bl fn_8017F58C
    slwi r0, r22, 2
    cmpwi r3, 0xe
    stwx r3, r23, r0
    bge L_80165370
    cmpwi r3, 0xc
    bge L_80165368
    b L_80165370
L_80165368:
    addi r25, r25, 0x2
    b L_80165374
L_80165370:
    addi r25, r25, 0x1
L_80165374:
    addi r24, r24, 0x1
L_80165378:
    addi r21, r21, 0x1
    addi r19, r19, 0x120
L_80165380:
    cmplwi r21, 0x4
    blt L_801652D4
    cmpwi r24, 0x1
    beq L_801653BC
    bge L_801653D0
    cmpwi r24, 0x0
    bge L_801653A0
    b L_801653D0
L_801653A0:
    li r4, 0x2
    li r0, 0x4
    subfc r3, r4, r31
    addze r3, r4
    subfic r3, r3, 0x2
    and r31, r0, r3
    b L_801653D0
L_801653BC:
    cmplwi r31, 0x2
    li r0, 0x3
    beq L_801653CC
    mr r0, r31
L_801653CC:
    mr r31, r0
L_801653D0:
    cmplwi r24, 0x4
    bge L_801653E8
    li r0, -0x1
    stw r0, 0x0(r28)
    b L_801653E8
L_801653E4:
    li r31, 0x0
L_801653E8:
    cmplwi r27, 0x0
    beq L_801654C0
    lwz r3, 0x24(r29)
    cmplwi r3, 0x0
    beq L_8016546C
    lbz r0, 0xa(r3)
    extsb. r0, r0
    beq L_8016546C
    lbz r0, 0x66(r29)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lbz r0, 0x67(r29)
    clrlwi r5, r3, 16
    mr r4, r27
    li r3, 0x9
    mullw r0, r0, r5
    clrlslwi r5, r0, 25, 1
    bl fn_80182178
    lhz r0, 0x6c(r29)
    cmplwi r0, 0x0
    beq L_801654C0
    lbz r0, 0x66(r29)
    lbz r22, 0x67(r29)
    clrlwi r3, r0, 28
    bl fn_801656FC
    clrlwi r3, r3, 16
    slwi r0, r22, 1
    mullw r5, r22, r3
    li r3, 0xa
    add r4, r27, r0
    clrlslwi r5, r5, 25, 1
    bl fn_80182178
    b L_801654C0
L_8016546C:
    lbz r0, 0x66(r29)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lbz r0, 0x67(r29)
    mr r4, r27
    mullw r0, r0, r3
    li r3, 0x9
    clrlwi r5, r0, 24
    bl fn_80182178
    lhz r0, 0x6c(r29)
    cmplwi r0, 0x0
    beq L_801654C0
    lbz r0, 0x6e(r29)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lbz r0, 0x6f(r29)
    mr r4, r26
    mullw r0, r0, r3
    li r3, 0xa
    clrlwi r5, r0, 24
    bl fn_80182178
L_801654C0:
    lhz r0, 0x64(r29)
    cmplwi r0, 0x0
    beq L_80165500
    li r5, 0x9
    li r3, 0x1
    stw r5, 0xec(r1)
    li r0, 0x3
    li r30, 0x1
    stw r3, 0xf0(r1)
    lbz r4, 0x66(r29)
    srawi r3, r4, 4
    clrlwi r4, r4, 28
    stw r4, 0xf4(r1)
    stb r3, 0xf8(r1)
    stw r5, 0x14(r1)
    stw r0, 0x18(r1)
L_80165500:
    lhz r0, 0x6c(r29)
    cmplwi r0, 0x0
    beq L_80165564
    slwi r9, r30, 4
    addi r3, r1, 0xec
    li r8, 0xa
    slwi r10, r30, 3
    stwx r8, r3, r9
    addi r3, r1, 0xf0
    li r0, 0x0
    addi r6, r1, 0xf4
    stwx r0, r3, r9
    addi r4, r1, 0x14
    addi r5, r1, 0xf8
    addi r3, r1, 0x18
    lbz r7, 0x6e(r29)
    li r0, 0x3
    addi r30, r30, 0x1
    clrlwi r7, r7, 28
    stwx r7, r6, r9
    lbz r6, 0x6e(r29)
    stwx r8, r4, r10
    srawi r6, r6, 4
    stbx r6, r5, r9
    stwx r0, r3, r10
L_80165564:
    lhz r0, 0x74(r29)
    cmplwi r0, 0x0
    beq L_801655EC
    lbz r3, 0x76(r29)
    bl fn_80165740
    lwz r4, 0x70(r29)
    clrlwi r5, r3, 24
    li r3, 0xb
    bl fn_80182178
    slwi r12, r30, 4
    addi r3, r1, 0xec
    li r11, 0xb
    slwi r22, r30, 3
    stwx r11, r3, r12
    addi r8, r1, 0xf0
    addi r7, r1, 0xf4
    addi r4, r1, 0x14
    lbz r10, 0x77(r29)
    addi r5, r1, 0xf8
    addi r3, r1, 0x18
    li r6, 0x0
    subfic r9, r10, 0x3
    subi r0, r10, 0x3
    or r9, r9, r0
    addi r30, r30, 0x1
    srwi r9, r9, 31
    li r0, 0x3
    stwx r9, r8, r12
    lbz r8, 0x76(r29)
    clrlwi r8, r8, 28
    stwx r11, r4, r22
    stwx r8, r7, r12
    stbx r6, r5, r12
    stwx r0, r3, r22
L_801655EC:
    li r24, 0x0
    slwi r3, r30, 4
    addi r27, r1, 0xec
    slwi r0, r30, 3
    addi r26, r1, 0x14
    mr r28, r24
    add r27, r27, r3
    add r26, r26, r0
    b L_80165690
L_80165610:
    lwz r0, 0x1c(r29)
    add r22, r0, r28
    lbz r0, 0x6(r22)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lbz r0, 0x7(r22)
    addi r25, r24, 0xd
    lwz r4, 0x0(r22)
    mullw r0, r0, r3
    mr r3, r25
    clrlwi r5, r0, 24
    bl fn_80182178
    stw r25, 0x0(r27)
    li r3, 0x1
    addi r4, r28, 0x6
    li r0, 0x3
    stw r3, 0x4(r27)
    addi r30, r30, 0x1
    addi r28, r28, 0x8
    addi r24, r24, 0x1
    lwz r3, 0x1c(r29)
    lbzx r3, r3, r4
    clrlwi r3, r3, 28
    stw r3, 0x8(r27)
    lwz r3, 0x1c(r29)
    lbzx r3, r3, r4
    stw r25, 0x0(r26)
    srawi r3, r3, 4
    stb r3, 0xc(r27)
    addi r27, r27, 0x10
    stw r0, 0x4(r26)
    addi r26, r26, 0x8
L_80165690:
    lbz r0, 0x1a(r29)
    cmplw r24, r0
    blt L_80165610
    addi r4, r1, 0xec
    slwi r7, r30, 4
    li r0, 0xff
    addi r3, r1, 0xf0
    stwx r0, r4, r7
    li r0, 0x0
    addi r6, r1, 0xf4
    addi r5, r1, 0xf8
    stwx r0, r3, r7
    li r3, 0x0
    stwx r0, r6, r7
    stbx r0, r5, r7
    bl fn_80181D70
    addi r3, r1, 0x14
    slwi r0, r30, 3
    li r4, 0xff
    stwx r4, r3, r0
    bl fn_801819CC
    mr r3, r31
    lmw r19, 0x2ac(r1)
    lwz r0, 0x2e4(r1)
    mtlr r0
    addi r1, r1, 0x2e0
    blr
}
