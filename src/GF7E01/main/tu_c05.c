#include "types.h"

/* GF7E01 0x80165798-0x8016925C: sub-object buffer bookkeeping for one scene
 * model.  A root record holds a count and an array of 0x80-byte entries; each
 * entry carries two vertex strips and a render object whose two buffer cursors
 * the fill routines below hand out.
 *
 * The TU is reconstructed from the retail assembly.  Functions written in C
 * were matched byte-for-byte (instructions and relocation kinds) at GC/1.3
 * -O4,p; the rest are still verbatim `asm void` transcriptions of the retail
 * instructions, which reproduce the same bytes but are not yet C.
 */

typedef struct SfaTex SfaTex;
typedef struct SfaEntry SfaEntry;
typedef struct SfaRoot SfaRoot;

/* Render object hung off each entry: a mode byte, a "loaded" flag and the
   buffer cursors the fill routines below advance. */
struct SfaTex {
    u8 pad00[8];
    u8 flag;            /* 0x08 loaded */
    s8 mode;            /* 0x09 0 = none, 1 = internal, 2 = external */
    s8 field0a;         /* 0x0a: nonzero selects a different fill path */
    u8 pad0b[5];
    u8 data[0x210];     /* 0x10: eight 0x40-byte vertex records */
    void *buf0;         /* 0x220 */
    void *buf1;         /* 0x224 */
    void *buf2;         /* 0x228 */
    void *buf3;         /* 0x22c */
};

/* One drawable sub-object: two vertex strips (0x60/0x68) with counts, plus the
   texture object created for it.  Stride 0x80. */
struct SfaEntry {
    u8 pad00[0x24];
    SfaTex *tex;        /* 0x24 */
    u8 pad28[0x38];
    void *verts0;       /* 0x60 */
    u16 count0;         /* 0x64 */
    u8 flags0;          /* 0x66 (low 2 bits = vertex format) */
    u8 stride0;         /* 0x67 */
    void *verts1;       /* 0x68 */
    u16 count1;         /* 0x6c */
    u8 pad6e[1];
    u8 stride1;         /* 0x6f */
    u8 pad70[0x10];
};

struct SfaRoot {
    u8 pad00[0xa];
    u16 count;          /* 0x0a */
    SfaRoot *next;      /* 0x0c */
    u8 pad10[0x10];
    SfaEntry entries[]; /* 0x20 */
};

extern SfaRoot *fn_80169320();
extern void fn_8016779C(u32, SfaEntry *);
extern void fn_8012E91C(void *, void *);
extern u32 lbl_80385790;

#define ALIGN32(x) (((u32)(x) + 31) & ~31)

typedef struct Blk {
    u32 f0;
    struct Blk *next;
    u32 f8;
    u32 fc;
} Blk;

extern void fn_801677F8(SfaEntry *, u32);
extern void fn_801690A0(void *, void *, s32, s8 *);
extern void fn_80167BC0(SfaEntry *);
extern void fn_8016925C(void);
extern Blk *fn_8015FFD4(u32);
extern void fn_80160428(void *, u32);

extern Blk *lbl_8038695C;
extern Blk *lbl_80386958;
extern u32 lbl_80386960;
extern s32 lbl_80386964;
extern u32 lbl_802FA458[101];
extern u32 lbl_802FA5EC[5];

typedef struct Quad {
    u32 w[16];          /* 0x40 */
} Quad;

extern void fn_8015CD34(void);
extern void fn_8015D1C4(void);
extern void fn_8015D25C(void *);
extern void fn_8015CD98(void);

extern u32 fn_8017528C(void);
extern void fn_80175298(u32);
extern void fn_801818A4(void);
extern void fn_8016EE34(void *, void *, void *, s32);
extern void DCFlushRange(void *, u32);

extern void *fn_8012E820(void *, u32);

extern u8 lbl_802FA0B0;
extern u8 lbl_802FA0F0;
extern u8 lbl_802FA1F0;
extern u8 lbl_802FA2B0;
extern u8 lbl_802FA380;
extern u8 lbl_802FA3C0;
extern u8 lbl_802FA400;
extern u8 lbl_80385938;
extern u8 lbl_80385940;
extern u8 lbl_80385944;
extern u8 lbl_80385948;
extern u8 lbl_8038594C;
extern u8 lbl_803868F0;
extern u8 lbl_803868F4;
extern u8 lbl_80386944;
extern u8 lbl_80386A68;
extern u8 lbl_80386A6C;
extern u8 lbl_8038AC80;
extern u8 lbl_8038AC84;
extern u8 lbl_8038AC88;
extern u8 lbl_8038AC8C;
extern u8 lbl_8038AC90;
extern u8 lbl_8038AC98;
extern void fn_8015CE60();
extern void fn_8015D214();
extern void fn_8015DCC8();
extern void fn_8015DD34();
extern void fn_801624D4();
extern void fn_8016265C();
extern void fn_801651D0();
extern void fn_801656FC();
extern void fn_801695A4();
extern void fn_80169BE8();
extern void fn_80169C44();
extern void fn_8016EBDC();
extern void fn_8016EDD4();
extern void fn_8016EE74();
extern void fn_8016EF80();
extern void fn_8016F1AC();
extern void fn_80176834();
extern void fn_80176990();
extern void fn_80176A14();
extern void fn_80176B70();
extern void fn_80176BF0();
extern void fn_80181810();
extern void fn_80181854();
extern void fn_80182178();
extern void fn_8018507C();
extern void fn_801884DC();
extern void fn_8018898C();
extern void fn_80188B60();
extern void fn_80189934();
extern void fn_80189950();
extern void fn_801EFB1C();
extern void memcpy();

asm void fn_80165798(void) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x28(r1)
    fmr f31, f1
    stmw r27, 0x14(r1)
    mr r27, r3
    mr r28, r4
    mr r29, r5
    mr r30, r6
    li r31, 0x4
    lbz r0, 0x66(r3)
    clrlwi r0, r0, 30
    cmpwi r0, 0x3
    bne L_801657D8
    li r31, 0x2
L_801657D8:
    bl fn_8017528C
    stw r3, 0x0(r29)
    lhz r0, 0x64(r27)
    lbz r3, 0x67(r27)
    mullw r0, r31, r0
    lwz r4, 0x0(r29)
    mullw r0, r3, r0
    add r3, r4, r0
    bl fn_80175298
    bl fn_801818A4
    li r0, 0x0
    mtspr 919, r0
    fmr f1, f31
    lwz r3, 0x60(r27)
    lwz r4, 0x60(r28)
    lwz r5, 0x0(r29)
    lhz r6, 0x64(r27)
    bl fn_8016EDD4
    lhz r0, 0x6c(r27)
    cmplwi r0, 0x0
    beq L_80165870
    bl fn_8017528C
    stw r3, 0x0(r30)
    lhz r0, 0x6c(r27)
    lbz r3, 0x6f(r27)
    mullw r0, r31, r0
    lwz r4, 0x0(r30)
    mullw r0, r3, r0
    slwi r0, r0, 1
    add r3, r4, r0
    bl fn_80175298
    bl fn_801818A4
    fmr f1, f31
    lwz r3, 0x68(r27)
    lwz r4, 0x68(r28)
    lwz r5, 0x0(r30)
    lhz r6, 0x6c(r27)
    bl fn_8016EDD4
L_80165870:
    lhz r0, 0x64(r27)
    lwz r3, 0x0(r29)
    mulli r0, r0, 0x3
    mullw r4, r31, r0
    bl DCFlushRange
    lhz r0, 0x6c(r27)
    lwz r3, 0x0(r30)
    mulli r0, r0, 0x3
    mullw r4, r31, r0
    bl DCFlushRange
    lfd f31, 0x28(r1)
    lmw r27, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_801658B0(void) {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stfd f30, 0x40(r1)
    psq_st f30, 0x48(r1), 0, 0
    stmw r23, 0x1c(r1)
    mr r23, r3
    mr r24, r4
    lbz r0, 0x66(r3)
    mr r25, r5
    mr r26, r6
    mr r27, r7
    clrlwi r0, r0, 30
    mr r28, r8
    cmpwi r0, 0x3
    mr r29, r9
    mr r30, r10
    li r31, 0x4
    bne L_80165908
    li r31, 0x2
L_80165908:
    bl fn_8017528C
    stw r3, 0x0(r27)
    lhz r0, 0x64(r23)
    lbz r3, 0x67(r23)
    mullw r0, r31, r0
    lwz r4, 0x0(r27)
    mullw r0, r3, r0
    add r3, r4, r0
    bl fn_80175298
    bl fn_801818A4
    lhz r0, 0x64(r23)
    lwz r5, 0x60(r23)
    mulli r0, r0, 0x3
    lwz r4, 0x0(r27)
    mullw r3, r31, r0
    addi r0, r3, 0x3
    srwi. r3, r0, 2
    beq L_801659C8
    srwi. r0, r3, 3
    mtctr r0
    beq L_801659B0
L_8016595C:
    lwz r0, 0x0(r5)
    stw r0, 0x0(r4)
    lwz r0, 0x4(r5)
    stw r0, 0x4(r4)
    lwz r0, 0x8(r5)
    stw r0, 0x8(r4)
    lwz r0, 0xc(r5)
    stw r0, 0xc(r4)
    lwz r0, 0x10(r5)
    stw r0, 0x10(r4)
    lwz r0, 0x14(r5)
    stw r0, 0x14(r4)
    lwz r0, 0x18(r5)
    stw r0, 0x18(r4)
    lwz r0, 0x1c(r5)
    addi r5, r5, 0x20
    stw r0, 0x1c(r4)
    addi r4, r4, 0x20
    bdnz L_8016595C
    andi. r3, r3, 0x7
    beq L_801659C8
L_801659B0:
    mtctr r3
L_801659B4:
    lwz r0, 0x0(r5)
    addi r5, r5, 0x4
    stw r0, 0x0(r4)
    addi r4, r4, 0x4
    bdnz L_801659B4
L_801659C8:
    cmpwi r31, 0x2
    bne L_80165B14
    lis r3, 0xa07
    mr r8, r26
    addi r0, r3, 0xa07
    mr r9, r25
    mtspr 917, r0
    mr r5, r24
    b L_80165B08
L_801659EC:
    lhz r3, 0x64(r23)
    lbz r0, 0x67(r23)
    lwz r4, 0x0(r9)
    mullw. r0, r3, r0
    lwz r6, 0x60(r23)
    lwz r4, 0x60(r4)
    lwz r7, 0x0(r27)
    mr r3, r0
    beq L_80165AFC
    srwi. r0, r0, 2
    mtctr r0
    beq L_80165AC4
L_80165A1C:
    psq_l f0, 0x0(r6), 1, 5
    psq_l f1, 0x0(r4), 1, 5
    psq_l f30, 0x0(r7), 1, 5
    fsubs f0, f1, f0
    lfs f1, 0x0(r8)
    fmadds f30, f1, f0, f30
    psq_st f30, 0xc(r1), 1, 5
    lha r0, 0xc(r1)
    sth r0, 0x0(r7)
    psq_l f0, 0x2(r6), 1, 5
    psq_l f1, 0x2(r4), 1, 5
    psq_l f30, 0x2(r7), 1, 5
    fsubs f0, f1, f0
    lfs f1, 0x0(r8)
    fmadds f30, f1, f0, f30
    psq_st f30, 0xc(r1), 1, 5
    lha r0, 0xc(r1)
    sth r0, 0x2(r7)
    psq_l f0, 0x4(r6), 1, 5
    psq_l f1, 0x4(r4), 1, 5
    psq_l f30, 0x4(r7), 1, 5
    fsubs f0, f1, f0
    lfs f1, 0x0(r8)
    fmadds f30, f1, f0, f30
    psq_st f30, 0xc(r1), 1, 5
    lha r0, 0xc(r1)
    sth r0, 0x4(r7)
    psq_l f0, 0x6(r6), 1, 5
    psq_l f1, 0x6(r4), 1, 5
    psq_l f30, 0x6(r7), 1, 5
    fsubs f0, f1, f0
    lfs f1, 0x0(r8)
    fmadds f30, f1, f0, f30
    psq_st f30, 0xc(r1), 1, 5
    addi r6, r6, 0x8
    addi r4, r4, 0x8
    lha r0, 0xc(r1)
    sth r0, 0x6(r7)
    addi r7, r7, 0x8
    bdnz L_80165A1C
    andi. r3, r3, 0x3
    beq L_80165AFC
L_80165AC4:
    mtctr r3
L_80165AC8:
    psq_l f0, 0x0(r6), 1, 5
    psq_l f1, 0x0(r4), 1, 5
    psq_l f30, 0x0(r7), 1, 5
    fsubs f0, f1, f0
    lfs f1, 0x0(r8)
    fmadds f30, f1, f0, f30
    psq_st f30, 0xc(r1), 1, 5
    addi r6, r6, 0x2
    addi r4, r4, 0x2
    lha r0, 0xc(r1)
    sth r0, 0x0(r7)
    addi r7, r7, 0x2
    bdnz L_80165AC8
L_80165AFC:
    subi r5, r5, 0x1
    addi r9, r9, 0x4
    addi r8, r8, 0x4
L_80165B08:
    cmpwi r5, 0x0
    bne L_801659EC
    b L_80165D10
L_80165B14:
    mr r8, r26
    mr r9, r25
    mr r5, r24
    b L_80165C18
L_80165B24:
    lhz r3, 0x64(r23)
    lbz r0, 0x67(r23)
    lwz r4, 0x0(r9)
    mullw. r0, r3, r0
    lwz r6, 0x60(r23)
    lwz r4, 0x60(r4)
    lwz r7, 0x0(r27)
    mr r3, r0
    beq L_80165C0C
    srwi. r0, r0, 2
    mtctr r0
    beq L_80165BDC
L_80165B54:
    lfs f1, 0x0(r4)
    lfs f0, 0x0(r6)
    lfs f2, 0x0(r8)
    fsubs f1, f1, f0
    lfs f0, 0x0(r7)
    fmadds f0, f2, f1, f0
    stfs f0, 0x0(r7)
    lfs f1, 0x4(r4)
    lfs f0, 0x4(r6)
    lfs f2, 0x0(r8)
    fsubs f1, f1, f0
    lfs f0, 0x4(r7)
    fmadds f0, f2, f1, f0
    stfs f0, 0x4(r7)
    lfs f1, 0x8(r4)
    lfs f0, 0x8(r6)
    lfs f2, 0x0(r8)
    fsubs f1, f1, f0
    lfs f0, 0x8(r7)
    fmadds f0, f2, f1, f0
    stfs f0, 0x8(r7)
    lfs f1, 0xc(r4)
    addi r4, r4, 0x10
    lfs f0, 0xc(r6)
    addi r6, r6, 0x10
    lfs f2, 0x0(r8)
    fsubs f1, f1, f0
    lfs f0, 0xc(r7)
    fmadds f0, f2, f1, f0
    stfs f0, 0xc(r7)
    addi r7, r7, 0x10
    bdnz L_80165B54
    andi. r3, r3, 0x3
    beq L_80165C0C
L_80165BDC:
    mtctr r3
L_80165BE0:
    lfs f1, 0x0(r4)
    addi r4, r4, 0x4
    lfs f0, 0x0(r6)
    addi r6, r6, 0x4
    lfs f2, 0x0(r8)
    fsubs f1, f1, f0
    lfs f0, 0x0(r7)
    fmadds f0, f2, f1, f0
    stfs f0, 0x0(r7)
    addi r7, r7, 0x4
    bdnz L_80165BE0
L_80165C0C:
    subi r5, r5, 0x1
    addi r9, r9, 0x4
    addi r8, r8, 0x4
L_80165C18:
    cmpwi r5, 0x0
    bne L_80165B24
    cmplwi r29, 0x0
    beq L_80165D10
    lhz r3, 0x64(r23)
    mr r6, r29
    lbz r0, 0x67(r23)
    lwz r4, 0x60(r23)
    mullw. r0, r3, r0
    lwz r5, 0x0(r27)
    mr r3, r0
    beq L_80165D10
    srwi. r0, r0, 3
    mtctr r0
    beq L_80165CEC
L_80165C54:
    lfs f1, 0x0(r5)
    lfs f0, 0x0(r4)
    fsubs f0, f1, f0
    stfs f0, 0x0(r6)
    lfs f1, 0x4(r5)
    lfs f0, 0x4(r4)
    fsubs f0, f1, f0
    stfs f0, 0x4(r6)
    lfs f1, 0x8(r5)
    lfs f0, 0x8(r4)
    fsubs f0, f1, f0
    stfs f0, 0x8(r6)
    lfs f1, 0xc(r5)
    lfs f0, 0xc(r4)
    fsubs f0, f1, f0
    stfs f0, 0xc(r6)
    lfs f1, 0x10(r5)
    lfs f0, 0x10(r4)
    fsubs f0, f1, f0
    stfs f0, 0x10(r6)
    lfs f1, 0x14(r5)
    lfs f0, 0x14(r4)
    fsubs f0, f1, f0
    stfs f0, 0x14(r6)
    lfs f1, 0x18(r5)
    lfs f0, 0x18(r4)
    fsubs f0, f1, f0
    stfs f0, 0x18(r6)
    lfs f1, 0x1c(r5)
    addi r5, r5, 0x20
    lfs f0, 0x1c(r4)
    addi r4, r4, 0x20
    fsubs f0, f1, f0
    stfs f0, 0x1c(r6)
    addi r6, r6, 0x20
    bdnz L_80165C54
    andi. r3, r3, 0x7
    beq L_80165D10
L_80165CEC:
    mtctr r3
L_80165CF0:
    lfs f1, 0x0(r5)
    addi r5, r5, 0x4
    lfs f0, 0x0(r4)
    addi r4, r4, 0x4
    fsubs f0, f1, f0
    stfs f0, 0x0(r6)
    addi r6, r6, 0x4
    bdnz L_80165CF0
L_80165D10:
    lhz r0, 0x6c(r23)
    cmplwi r0, 0x0
    beq L_8016611C
    bl fn_8017528C
    stw r3, 0x0(r28)
    lhz r0, 0x6c(r23)
    lbz r3, 0x6f(r23)
    mullw r0, r31, r0
    lwz r4, 0x0(r28)
    mullw r0, r3, r0
    add r3, r4, r0
    bl fn_80175298
    bl fn_801818A4
    lhz r0, 0x6c(r23)
    lwz r5, 0x68(r23)
    mulli r0, r0, 0x3
    lwz r4, 0x0(r28)
    mullw r3, r31, r0
    addi r0, r3, 0x3
    srwi. r0, r0, 2
    mr r3, r0
    beq L_80165DE0
    srwi. r0, r0, 3
    mtctr r0
    beq L_80165DC8
L_80165D74:
    lwz r0, 0x0(r5)
    stw r0, 0x0(r4)
    lwz r0, 0x4(r5)
    stw r0, 0x4(r4)
    lwz r0, 0x8(r5)
    stw r0, 0x8(r4)
    lwz r0, 0xc(r5)
    stw r0, 0xc(r4)
    lwz r0, 0x10(r5)
    stw r0, 0x10(r4)
    lwz r0, 0x14(r5)
    stw r0, 0x14(r4)
    lwz r0, 0x18(r5)
    stw r0, 0x18(r4)
    lwz r0, 0x1c(r5)
    addi r5, r5, 0x20
    stw r0, 0x1c(r4)
    addi r4, r4, 0x20
    bdnz L_80165D74
    andi. r3, r3, 0x7
    beq L_80165DE0
L_80165DC8:
    mtctr r3
L_80165DCC:
    lwz r0, 0x0(r5)
    addi r5, r5, 0x4
    stw r0, 0x0(r4)
    addi r4, r4, 0x4
    bdnz L_80165DCC
L_80165DE0:
    cmpwi r31, 0x2
    bne L_80165F20
    mr r8, r26
    mr r9, r25
    mr r5, r24
    b L_80165F14
L_80165DF8:
    lhz r3, 0x6c(r23)
    lbz r0, 0x6f(r23)
    lwz r4, 0x0(r9)
    mullw. r0, r3, r0
    lwz r6, 0x68(r23)
    lwz r4, 0x68(r4)
    lwz r7, 0x0(r28)
    mr r3, r0
    beq L_80165F08
    srwi. r0, r0, 2
    mtctr r0
    beq L_80165ED0
L_80165E28:
    psq_l f0, 0x0(r6), 1, 5
    psq_l f1, 0x0(r4), 1, 5
    psq_l f31, 0x0(r7), 1, 5
    fsubs f0, f1, f0
    lfs f1, 0x0(r8)
    fmadds f31, f1, f0, f31
    psq_st f31, 0x8(r1), 1, 5
    lha r0, 0x8(r1)
    sth r0, 0x0(r7)
    psq_l f0, 0x2(r6), 1, 5
    psq_l f1, 0x2(r4), 1, 5
    psq_l f31, 0x2(r7), 1, 5
    fsubs f0, f1, f0
    lfs f1, 0x0(r8)
    fmadds f31, f1, f0, f31
    psq_st f31, 0x8(r1), 1, 5
    lha r0, 0x8(r1)
    sth r0, 0x2(r7)
    psq_l f0, 0x4(r6), 1, 5
    psq_l f1, 0x4(r4), 1, 5
    psq_l f31, 0x4(r7), 1, 5
    fsubs f0, f1, f0
    lfs f1, 0x0(r8)
    fmadds f31, f1, f0, f31
    psq_st f31, 0x8(r1), 1, 5
    lha r0, 0x8(r1)
    sth r0, 0x4(r7)
    psq_l f0, 0x6(r6), 1, 5
    psq_l f1, 0x6(r4), 1, 5
    psq_l f31, 0x6(r7), 1, 5
    fsubs f0, f1, f0
    lfs f1, 0x0(r8)
    fmadds f31, f1, f0, f31
    psq_st f31, 0x8(r1), 1, 5
    addi r6, r6, 0x8
    addi r4, r4, 0x8
    lha r0, 0x8(r1)
    sth r0, 0x6(r7)
    addi r7, r7, 0x8
    bdnz L_80165E28
    andi. r3, r3, 0x3
    beq L_80165F08
L_80165ED0:
    mtctr r3
L_80165ED4:
    psq_l f0, 0x0(r6), 1, 5
    psq_l f1, 0x0(r4), 1, 5
    psq_l f31, 0x0(r7), 1, 5
    fsubs f0, f1, f0
    lfs f1, 0x0(r8)
    fmadds f31, f1, f0, f31
    psq_st f31, 0x8(r1), 1, 5
    addi r6, r6, 0x2
    addi r4, r4, 0x2
    lha r0, 0x8(r1)
    sth r0, 0x0(r7)
    addi r7, r7, 0x2
    bdnz L_80165ED4
L_80165F08:
    subi r5, r5, 0x1
    addi r9, r9, 0x4
    addi r8, r8, 0x4
L_80165F14:
    cmpwi r5, 0x0
    bne L_80165DF8
    b L_8016611C
L_80165F20:
    mr r8, r26
    mr r9, r25
    mr r5, r24
    b L_80166024
L_80165F30:
    lhz r3, 0x6c(r23)
    lbz r0, 0x6f(r23)
    lwz r4, 0x0(r9)
    mullw. r0, r3, r0
    lwz r6, 0x68(r23)
    lwz r4, 0x68(r4)
    lwz r7, 0x0(r28)
    mr r3, r0
    beq L_80166018
    srwi. r0, r0, 2
    mtctr r0
    beq L_80165FE8
L_80165F60:
    lfs f1, 0x0(r4)
    lfs f0, 0x0(r6)
    lfs f2, 0x0(r8)
    fsubs f1, f1, f0
    lfs f0, 0x0(r7)
    fmadds f0, f2, f1, f0
    stfs f0, 0x0(r7)
    lfs f1, 0x4(r4)
    lfs f0, 0x4(r6)
    lfs f2, 0x0(r8)
    fsubs f1, f1, f0
    lfs f0, 0x4(r7)
    fmadds f0, f2, f1, f0
    stfs f0, 0x4(r7)
    lfs f1, 0x8(r4)
    lfs f0, 0x8(r6)
    lfs f2, 0x0(r8)
    fsubs f1, f1, f0
    lfs f0, 0x8(r7)
    fmadds f0, f2, f1, f0
    stfs f0, 0x8(r7)
    lfs f1, 0xc(r4)
    addi r4, r4, 0x10
    lfs f0, 0xc(r6)
    addi r6, r6, 0x10
    lfs f2, 0x0(r8)
    fsubs f1, f1, f0
    lfs f0, 0xc(r7)
    fmadds f0, f2, f1, f0
    stfs f0, 0xc(r7)
    addi r7, r7, 0x10
    bdnz L_80165F60
    andi. r3, r3, 0x3
    beq L_80166018
L_80165FE8:
    mtctr r3
L_80165FEC:
    lfs f1, 0x0(r4)
    addi r4, r4, 0x4
    lfs f0, 0x0(r6)
    addi r6, r6, 0x4
    lfs f2, 0x0(r8)
    fsubs f1, f1, f0
    lfs f0, 0x0(r7)
    fmadds f0, f2, f1, f0
    stfs f0, 0x0(r7)
    addi r7, r7, 0x4
    bdnz L_80165FEC
L_80166018:
    subi r5, r5, 0x1
    addi r9, r9, 0x4
    addi r8, r8, 0x4
L_80166024:
    cmpwi r5, 0x0
    bne L_80165F30
    cmplwi r30, 0x0
    beq L_8016611C
    lhz r3, 0x6c(r23)
    mr r6, r30
    lbz r0, 0x6f(r23)
    lwz r4, 0x68(r23)
    mullw. r0, r3, r0
    lwz r5, 0x0(r28)
    mr r3, r0
    beq L_8016611C
    srwi. r0, r0, 3
    mtctr r0
    beq L_801660F8
L_80166060:
    lfs f1, 0x0(r5)
    lfs f0, 0x0(r4)
    fsubs f0, f1, f0
    stfs f0, 0x0(r6)
    lfs f1, 0x4(r5)
    lfs f0, 0x4(r4)
    fsubs f0, f1, f0
    stfs f0, 0x4(r6)
    lfs f1, 0x8(r5)
    lfs f0, 0x8(r4)
    fsubs f0, f1, f0
    stfs f0, 0x8(r6)
    lfs f1, 0xc(r5)
    lfs f0, 0xc(r4)
    fsubs f0, f1, f0
    stfs f0, 0xc(r6)
    lfs f1, 0x10(r5)
    lfs f0, 0x10(r4)
    fsubs f0, f1, f0
    stfs f0, 0x10(r6)
    lfs f1, 0x14(r5)
    lfs f0, 0x14(r4)
    fsubs f0, f1, f0
    stfs f0, 0x14(r6)
    lfs f1, 0x18(r5)
    lfs f0, 0x18(r4)
    fsubs f0, f1, f0
    stfs f0, 0x18(r6)
    lfs f1, 0x1c(r5)
    addi r5, r5, 0x20
    lfs f0, 0x1c(r4)
    addi r4, r4, 0x20
    fsubs f0, f1, f0
    stfs f0, 0x1c(r6)
    addi r6, r6, 0x20
    bdnz L_80166060
    andi. r3, r3, 0x7
    beq L_8016611C
L_801660F8:
    mtctr r3
L_801660FC:
    lfs f1, 0x0(r5)
    addi r5, r5, 0x4
    lfs f0, 0x0(r4)
    addi r4, r4, 0x4
    fsubs f0, f1, f0
    stfs f0, 0x0(r6)
    addi r6, r6, 0x4
    bdnz L_801660FC
L_8016611C:
    lhz r0, 0x64(r23)
    lwz r3, 0x0(r27)
    mulli r0, r0, 0x3
    mullw r4, r31, r0
    bl DCFlushRange
    lhz r0, 0x6c(r23)
    lwz r3, 0x0(r28)
    mulli r0, r0, 0x3
    mullw r4, r31, r0
    bl DCFlushRange
    psq_l f31, 0x58(r1), 0, 0
    lfd f31, 0x50(r1)
    psq_l f30, 0x48(r1), 0, 0
    lfd f30, 0x40(r1)
    lmw r23, 0x1c(r1)
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_80166168(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r31, r3
    mr r27, r4
    mr r28, r5
    mr r29, r6
    mr r30, r7
    bl fn_8017528C
    stw r3, 0x0(r29)
    lhz r0, 0x64(r31)
    lbz r3, 0x67(r31)
    slwi r0, r0, 2
    lwz r4, 0x0(r29)
    mullw r0, r3, r0
    add r3, r4, r0
    bl fn_80175298
    bl fn_801818A4
    li r0, 0x0
    mtspr 919, r0
    lwz r3, 0x60(r31)
    lwz r5, 0x0(r29)
    mr r4, r27
    lhz r6, 0x64(r31)
    bl fn_8016EE34
    lhz r0, 0x6c(r31)
    cmplwi r0, 0x0
    beq L_80166220
    bl fn_8017528C
    stw r3, 0x0(r30)
    lhz r0, 0x6c(r31)
    lbz r3, 0x6f(r31)
    slwi r0, r0, 2
    lwz r4, 0x0(r30)
    mullw r0, r3, r0
    add r3, r4, r0
    bl fn_80175298
    bl fn_801818A4
    li r0, 0x0
    mtspr 919, r0
    lwz r3, 0x68(r31)
    lwz r5, 0x0(r30)
    mr r4, r28
    lhz r6, 0x6c(r31)
    bl fn_8016EE34
L_80166220:
    lhz r0, 0x64(r31)
    lwz r3, 0x0(r29)
    mulli r0, r0, 0x3
    slwi r4, r0, 2
    bl DCFlushRange
    lhz r0, 0x6c(r31)
    lwz r3, 0x0(r30)
    mulli r0, r0, 0x3
    slwi r4, r0, 2
    bl DCFlushRange
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8016625C(void) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    bl fn_80169320
    cmplwi r3, 0x0
    bne L_80166284
    li r3, 0x0
    b L_801663F0
L_80166284:
    lwz r0, 0xc(r3)
    cmplwi r0, 0x0
    beq L_80166294
    mr r3, r0
L_80166294:
    lhz r0, 0xa(r3)
    li r31, 0x0
    addi r30, r3, 0x20
    cmplw r31, r0
    mr r3, r0
    bge L_801663EC
    srwi. r0, r0, 2
    mtctr r0
    beq L_801663A8
L_801662B8:
    lhz r12, 0x64(r30)
    lbz r11, 0x67(r30)
    lhz r7, 0x6c(r30)
    mullw r10, r12, r11
    lbz r6, 0x6f(r30)
    lhz r12, 0xe4(r30)
    lbz r11, 0xe7(r30)
    mullw r5, r7, r6
    lhz r7, 0xec(r30)
    slwi r10, r10, 2
    lbz r6, 0xef(r30)
    addi r9, r10, 0x1f
    mullw r10, r12, r11
    slwi r4, r5, 2
    lhz r12, 0x164(r30)
    lbz r11, 0x167(r30)
    clrrwi r8, r9, 5
    addi r0, r4, 0x1f
    mullw r5, r7, r6
    slwi r10, r10, 2
    clrrwi r0, r0, 5
    lhz r7, 0x16c(r30)
    addi r9, r10, 0x1f
    lbz r6, 0x16f(r30)
    mullw r10, r12, r11
    slwi r4, r5, 2
    add r31, r0, r31
    lhz r12, 0x1e4(r30)
    addi r0, r4, 0x1f
    lbz r11, 0x1e7(r30)
    mullw r5, r7, r6
    add r31, r8, r31
    clrrwi r0, r0, 5
    lhz r7, 0x1ec(r30)
    lbz r6, 0x1ef(r30)
    slwi r10, r10, 2
    slwi r4, r5, 2
    clrrwi r8, r9, 5
    add r31, r0, r31
    addi r9, r10, 0x1f
    mullw r10, r12, r11
    addi r0, r4, 0x1f
    add r31, r8, r31
    clrrwi r0, r0, 5
    clrrwi r8, r9, 5
    add r31, r0, r31
    mullw r5, r7, r6
    slwi r10, r10, 2
    add r31, r8, r31
    addi r9, r10, 0x1f
    addi r30, r30, 0x200
    clrrwi r8, r9, 5
    slwi r4, r5, 2
    addi r0, r4, 0x1f
    clrrwi r0, r0, 5
    add r31, r0, r31
    add r31, r8, r31
    bdnz L_801662B8
    andi. r3, r3, 0x3
    beq L_801663EC
L_801663A8:
    mtctr r3
L_801663AC:
    lhz r7, 0x6c(r30)
    lbz r6, 0x6f(r30)
    lhz r12, 0x64(r30)
    lbz r11, 0x67(r30)
    mullw r5, r7, r6
    addi r30, r30, 0x80
    mullw r10, r12, r11
    slwi r4, r5, 2
    addi r0, r4, 0x1f
    slwi r10, r10, 2
    clrrwi r0, r0, 5
    addi r9, r10, 0x1f
    clrrwi r8, r9, 5
    add r31, r0, r31
    add r31, r8, r31
    bdnz L_801663AC
L_801663EC:
    mr r3, r31
L_801663F0:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80166408(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r28, r3
    mr r27, r4
    bl fn_80169320
    cmplwi r3, 0x0
    beq L_80166780
    lwz r0, 0xc(r3)
    cmplwi r0, 0x0
    beq L_8016643C
    mr r3, r0
L_8016643C:
    addi r29, r3, 0x20
    lwz r4, 0x44(r3)
    cmplwi r4, 0x0
    beq L_80166780
    cmplwi r27, 0x0
    lhz r30, 0xa(r3)
    li r3, 0x0
    beq L_801664B8
    lbz r5, 0x9(r4)
    extsb r0, r5
    cmpwi r0, 0x2
    bne L_80166484
    lwz r3, lbl_80385790(r0)
    lwz r4, 0x220(r4)
    bl fn_8012E91C
    mr r3, r27
    li r31, 0x1
    b L_8016664C
L_80166484:
    cmpwi r0, 0x1
    bne L_801664A4
    lwz r0, 0x60(r29)
    cmplw r0, r27
    beq L_8016664C
    mr r3, r27
    li r31, 0x1
    b L_8016664C
L_801664A4:
    extsb. r0, r5
    bne L_8016664C
    mr r3, r27
    li r31, 0x1
    b L_8016664C
L_801664B8:
    lbz r0, 0x9(r4)
    extsb. r0, r0
    bne L_8016664C
    mr r3, r28
    li r31, 0x2
    bl fn_80169320
    cmplwi r3, 0x0
    bne L_801664E0
    li r4, 0x0
    b L_80166644
L_801664E0:
    lwz r0, 0xc(r3)
    cmplwi r0, 0x0
    beq L_801664F0
    mr r3, r0
L_801664F0:
    lhz r27, 0xa(r3)
    li r4, 0x0
    addi r28, r3, 0x20
    cmplw r4, r27
    bge L_80166644
    srwi. r0, r27, 2
    mtctr r0
    beq L_80166600
L_80166510:
    lhz r12, 0x64(r28)
    lbz r11, 0x67(r28)
    lhz r7, 0x6c(r28)
    mullw r10, r12, r11
    lbz r6, 0x6f(r28)
    lhz r12, 0xe4(r28)
    lbz r11, 0xe7(r28)
    mullw r5, r7, r6
    lhz r7, 0xec(r28)
    slwi r10, r10, 2
    lbz r6, 0xef(r28)
    addi r9, r10, 0x1f
    mullw r10, r12, r11
    slwi r3, r5, 2
    lhz r12, 0x164(r28)
    lbz r11, 0x167(r28)
    clrrwi r8, r9, 5
    addi r0, r3, 0x1f
    mullw r5, r7, r6
    slwi r10, r10, 2
    clrrwi r0, r0, 5
    lhz r7, 0x16c(r28)
    addi r9, r10, 0x1f
    lbz r6, 0x16f(r28)
    mullw r10, r12, r11
    slwi r3, r5, 2
    add r4, r0, r4
    lhz r12, 0x1e4(r28)
    addi r0, r3, 0x1f
    lbz r11, 0x1e7(r28)
    mullw r5, r7, r6
    add r4, r8, r4
    clrrwi r0, r0, 5
    lhz r7, 0x1ec(r28)
    lbz r6, 0x1ef(r28)
    slwi r10, r10, 2
    slwi r3, r5, 2
    clrrwi r8, r9, 5
    add r4, r0, r4
    addi r9, r10, 0x1f
    mullw r10, r12, r11
    addi r0, r3, 0x1f
    add r4, r8, r4
    clrrwi r0, r0, 5
    clrrwi r8, r9, 5
    add r4, r0, r4
    mullw r5, r7, r6
    slwi r10, r10, 2
    add r4, r8, r4
    addi r9, r10, 0x1f
    addi r28, r28, 0x200
    clrrwi r8, r9, 5
    slwi r3, r5, 2
    addi r0, r3, 0x1f
    clrrwi r0, r0, 5
    add r4, r0, r4
    add r4, r8, r4
    bdnz L_80166510
    andi. r27, r27, 0x3
    beq L_80166644
L_80166600:
    mtctr r27
L_80166604:
    lhz r7, 0x6c(r28)
    lbz r6, 0x6f(r28)
    lhz r12, 0x64(r28)
    lbz r11, 0x67(r28)
    mullw r5, r7, r6
    addi r28, r28, 0x80
    mullw r10, r12, r11
    slwi r3, r5, 2
    addi r0, r3, 0x1f
    slwi r10, r10, 2
    clrrwi r0, r0, 5
    addi r9, r10, 0x1f
    clrrwi r8, r9, 5
    add r4, r0, r4
    add r4, r8, r4
    bdnz L_80166604
L_80166644:
    lwz r3, lbl_80385790(r0)
    bl fn_8012E820
L_8016664C:
    cmplwi r3, 0x0
    beq L_80166780
    cmpwi r30, 0x0
    mr r8, r29
    mr r4, r30
    extsb r7, r31
    ble L_80166780
    srwi. r0, r30, 1
    mtctr r0
    beq L_80166724
L_80166674:
    lwz r6, 0x24(r8)
    stb r7, 0x9(r6)
    lwz r6, 0x24(r8)
    stw r3, 0x220(r6)
    lhz r6, 0x64(r8)
    lbz r0, 0x67(r8)
    lwz r5, 0x24(r8)
    mullw r0, r6, r0
    slwi r6, r0, 2
    addi r0, r6, 0x1f
    clrrwi r0, r0, 5
    add r3, r3, r0
    stw r3, 0x228(r5)
    lhz r5, 0x6c(r8)
    lbz r0, 0x6f(r8)
    lwz r6, 0xa4(r8)
    mullw r0, r5, r0
    stb r7, 0x9(r6)
    lwz r6, 0xa4(r8)
    slwi r5, r0, 2
    addi r0, r5, 0x1f
    clrrwi r0, r0, 5
    add r3, r3, r0
    stw r3, 0x220(r6)
    lhz r6, 0xe4(r8)
    lbz r0, 0xe7(r8)
    lwz r5, 0xa4(r8)
    mullw r0, r6, r0
    slwi r6, r0, 2
    addi r0, r6, 0x1f
    clrrwi r0, r0, 5
    add r3, r3, r0
    stw r3, 0x228(r5)
    lhz r5, 0xec(r8)
    lbz r0, 0xef(r8)
    addi r8, r8, 0x100
    mullw r0, r5, r0
    slwi r5, r0, 2
    addi r0, r5, 0x1f
    clrrwi r0, r0, 5
    add r3, r3, r0
    bdnz L_80166674
    andi. r4, r4, 0x1
    beq L_80166780
L_80166724:
    mtctr r4
L_80166728:
    lwz r6, 0x24(r8)
    stb r7, 0x9(r6)
    lwz r6, 0x24(r8)
    stw r3, 0x220(r6)
    lhz r6, 0x64(r8)
    lbz r0, 0x67(r8)
    lwz r5, 0x24(r8)
    mullw r0, r6, r0
    slwi r6, r0, 2
    addi r0, r6, 0x1f
    clrrwi r0, r0, 5
    add r3, r3, r0
    stw r3, 0x228(r5)
    lhz r5, 0x6c(r8)
    lbz r0, 0x6f(r8)
    addi r8, r8, 0x80
    mullw r0, r5, r0
    slwi r5, r0, 2
    addi r0, r5, 0x1f
    clrrwi r0, r0, 5
    add r3, r3, r0
    bdnz L_80166728
L_80166780:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

void fn_80166794(u32 a) {
    s32 i;
    s32 n;
    SfaRoot *root;
    SfaEntry *e;

    root = fn_80169320();
    if (root == NULL) {
        return;
    }
    if (root->next != NULL) {
        root = root->next;
    }
    e = root->entries;
    if (e->tex == NULL) {
        return;
    }
    n = root->count;
    for (i = 0; i < n; i++, e++) {
        SfaTex *t = e->tex;

        if (t->mode != 0) {
            if (t->mode == 2) {
                fn_8012E91C((void *)lbl_80385790, t->buf0);
            }
            e->tex->mode = 0;
            e->tex->flag = 0;
        }
    }
}

void fn_80166854(u32 a) {
    SfaRoot *root = fn_80169320();
    SfaEntry *e;
    u16 n;
    s32 i;

    if (root == NULL) {
        return;
    }
    if (root->next != NULL) {
        root = root->next;
    }
    e = root->entries;
    if (e->tex == NULL) {
        return;
    }
    n = root->count;
    for (i = 0; i < n; i++) {
        if (e->tex != NULL) {
            e->tex->flag = 0;
        }
        e++;
    }
}

void fn_801668C8(void *unused, u32 a) {
    /* First argument is dead in retail: the fill routine only needs the
       pointer that the second argument carries. */
    SfaRoot *root = fn_80169320();
    s32 i;
    s32 n;
    SfaEntry *e;

    if (root == NULL) {
        return;
    }
    if (root->next != NULL) {
        root = root->next;
    }
    e = root->entries;
    if (e->tex == NULL) {
        return;
    }
    n = root->count;
    for (i = 0; i < n; i++, e++) {
        e->tex->flag = 1;
        fn_8016779C(a, e);
    }
}

asm void fn_80166950(void) {
    nofralloc
    stwu r1, -0xf0(r1)
    mflr r0
    stw r0, 0xf4(r1)
    stfd f31, 0xe0(r1)
    psq_st f31, 0xe8(r1), 0, 0
    stfd f30, 0xd0(r1)
    psq_st f30, 0xd8(r1), 0, 0
    stmw r20, 0xa0(r1)
    lwz r0, 0xc(r3)
    fmr f30, f1
    mr r20, r3
    mr r24, r4
    cmplwi r0, 0x0
    mr r27, r5
    beq L_80166990
    mr r20, r0
L_80166990:
    lis r3, lbl_802FA0B0@ha
    lfs f1, lbl_8038AC80(r0)
    lfsu f0, lbl_802FA0B0@l(r3)
    fcmpu cr0, f0, f1
    bne L_80166A30
    lfs f0, 0x4(r3)
    fcmpu cr0, f0, f1
    bne L_80166A30
    lfs f0, 0x8(r3)
    fcmpu cr0, f0, f1
    bne L_80166A30
    lfs f0, 0xc(r3)
    fcmpu cr0, f0, f1
    bne L_80166A30
    lfs f0, 0x10(r3)
    fcmpu cr0, f0, f1
    bne L_80166A30
    lfs f0, 0x14(r3)
    fcmpu cr0, f0, f1
    bne L_80166A30
    lfs f0, 0x18(r3)
    fcmpu cr0, f0, f1
    bne L_80166A30
    lfs f0, 0x1c(r3)
    fcmpu cr0, f0, f1
    bne L_80166A30
    lfs f0, 0x20(r3)
    fcmpu cr0, f0, f1
    bne L_80166A30
    lfs f0, 0x24(r3)
    fcmpu cr0, f0, f1
    bne L_80166A30
    lfs f0, 0x28(r3)
    fcmpu cr0, f0, f1
    bne L_80166A30
    lfs f0, 0x2c(r3)
    fcmpu cr0, f0, f1
    bne L_80166A30
    li r0, -0x1
    b L_80166A94
L_80166A30:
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
L_80166A94:
    cmpwi r0, 0x0
    bne L_801672B4
    lis r5, lbl_802FA3C0@ha
    lis r4, lbl_802FA380@ha
    lis r3, lbl_802FA1F0@ha
    lhz r26, 0xa(r20)
    addi r31, r20, 0x20
    addi r29, r5, lbl_802FA3C0@l
    addi r30, r4, lbl_802FA380@l
    addi r25, r3, lbl_802FA1F0@l
    addi r23, r1, 0x28
    li r28, 0x0
    b L_8016728C
L_80166AC8:
    lwz r4, 0x24(r31)
    cmplwi r4, 0x0
    beq L_80167284
    lfs f0, 0x18(r29)
    lfs f1, 0x4(r31)
    lwz r0, lbl_80385938(r0)
    fmuls f0, f0, f1
    lfs f3, 0x8(r29)
    lfs f2, 0x0(r31)
    cmplwi r0, 0x1
    lfs f4, 0x28(r29)
    fmadds f0, f3, f2, f0
    lfs f3, 0x8(r31)
    lfs f5, 0x38(r29)
    fmadds f0, f4, f3, f0
    fadds f31, f5, f0
    bne L_80166B2C
    lfs f1, 0xc(r31)
    lfs f0, lbl_8038AC80(r0)
    fsubs f1, f31, f1
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_80166C44
    li r0, 0x1
    b L_80166C48
L_80166B2C:
    cmplwi r0, 0x2
    bne L_80166C44
    lfs f0, 0xc(r31)
    lfs f4, lbl_803868F4(r0)
    fsubs f5, f31, f0
    fcmpo cr0, f5, f4
    cror eq, gt, eq
    bne L_80166B54
    li r0, 0x1
    b L_80166C48
L_80166B54:
    fadds f5, f31, f0
    lfs f4, lbl_803868F0(r0)
    fcmpo cr0, f5, f4
    cror eq, lt, eq
    bne L_80166B70
    li r0, 0x1
    b L_80166C48
L_80166B70:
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
    bne L_80166BA8
    li r0, 0x1
    b L_80166C48
L_80166BA8:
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
    bne L_80166BDC
    li r0, 0x1
    b L_80166C48
L_80166BDC:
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
    bne L_80166C10
    li r0, 0x1
    b L_80166C48
L_80166C10:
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
    bne L_80166C44
    li r0, 0x1
    b L_80166C48
L_80166C44:
    li r0, 0x0
L_80166C48:
    cmplwi r0, 0x0
    bne L_80167284
    lbz r0, 0x8(r4)
    extsb. r0, r0
    bne L_80166C68
    mr r3, r24
    mr r4, r31
    bl fn_8016779C
L_80166C68:
    lbz r20, 0x1b(r31)
    lwz r21, 0x20(r31)
    b L_80166CF8
L_80166C74:
    lwz r0, 0x0(r21)
    rlwinm r0, r0, 0, 4, 23
    cmpwi r0, 0x300
    beq L_80166CA0
    bge L_80166C94
    cmpwi r0, 0x200
    beq L_80166CA0
    b L_80166CF0
L_80166C94:
    cmpwi r0, 0x500
    beq L_80166CA0
    b L_80166CF0
L_80166CA0:
    lbz r0, 0x19(r21)
    lwz r4, 0x1c(r31)
    slwi r3, r0, 3
    lhz r0, 0x64(r31)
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
L_80166CF0:
    subi r20, r20, 0x1
    addi r21, r21, 0x20
L_80166CF8:
    cmpwi r20, 0x0
    bne L_80166C74
    bl fn_8017528C
    lfs f1, 0x3c(r25)
    lfs f0, lbl_8038AC80(r0)
    stw r3, 0x18(r1)
    fcmpu cr0, f1, f0
    beq L_80166D2C
    lis r3, lbl_802FA1F0@ha
    li r4, 0x1
    addi r3, r3, lbl_802FA1F0@l
    bl fn_801884DC
    b L_80166DEC
L_80166D2C:
    lwz r0, 0x10(r31)
    clrrwi. r0, r0, 28
    beq L_80166D94
    lis r4, lbl_802FA1F0@ha
    addi r3, r1, 0x50
    addi r4, r4, lbl_802FA1F0@l
    li r5, 0x40
    bl memcpy
    lwz r4, 0x10(r31)
    lis r0, 0x4330
    lfs f3, 0x7c(r1)
    addi r3, r1, 0x50
    srwi r4, r4, 28
    stw r0, 0x90(r1)
    fneg f2, f3
    lfs f4, lbl_8038AC84(r0)
    stw r4, 0x94(r1)
    li r4, 0x0
    lfd f1, lbl_8038AC98(r0)
    lfd f0, 0x90(r1)
    fmuls f2, f4, f2
    fsubs f0, f0, f1
    fnmsubs f0, f2, f0, f3
    stfs f0, 0x7c(r1)
    bl fn_801884DC
    b L_80166DEC
L_80166D94:
    cmplwi r27, 0x2
    bne L_80166DDC
    lis r4, lbl_802FA1F0@ha
    addi r3, r1, 0x50
    addi r4, r4, lbl_802FA1F0@l
    li r5, 0x40
    bl memcpy
    lfs f1, 0x7c(r1)
    addi r3, r1, 0x50
    lfs f2, lbl_8038AC84(r0)
    li r4, 0x0
    fneg f0, f1
    lfs f3, lbl_8038AC88(r0)
    fmuls f0, f2, f0
    fnmsubs f0, f3, f0, f1
    stfs f0, 0x7c(r1)
    bl fn_801884DC
    b L_80166DEC
L_80166DDC:
    lis r3, lbl_802FA1F0@ha
    li r4, 0x0
    addi r3, r3, lbl_802FA1F0@l
    bl fn_801884DC
L_80166DEC:
    mr r3, r31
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
    lwz r0, lbl_80386A6C(r0)
    cmplwi r0, 0x0
    beq L_80166E38
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl fn_8018507C
    b L_80166E4C
L_80166E38:
    lwz r0, lbl_8038594C(r0)
    li r3, 0x1
    li r4, 0x3
    clrlwi r5, r0, 24
    bl fn_8018507C
L_80166E4C:
    lwz r3, lbl_80385940(r0)
    lwz r4, lbl_80385944(r0)
    lwz r0, lbl_80385948(r0)
    clrlwi r3, r3, 24
    clrlwi r4, r4, 24
    clrlwi r5, r0, 24
    bl fn_80189950
    cmplwi r27, 0x0
    bne L_8016707C
    lbz r0, 0x19(r31)
    cmplwi r0, 0x0
    beq L_8016707C
    lfs f0, lbl_8038AC8C(r0)
    fcmpo cr0, f30, f0
    cror eq, gt, eq
    bne L_8016707C
    mr r3, r31
    bl fn_801624D4
    cmplwi r3, 0x0
    beq L_8016707C
    lwz r3, 0x24(r31)
    lbz r0, 0xa(r3)
    extsb. r0, r0
    beq L_80166F40
    lhz r0, 0x64(r31)
    cmplwi r0, 0x0
    beq L_80166EE4
    lbz r0, 0x66(r31)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lbz r0, 0x67(r31)
    clrlwi r5, r3, 16
    lwz r4, 0x24(r31)
    li r3, 0x9
    mullw r0, r0, r5
    lwz r4, 0x220(r4)
    clrlslwi r5, r0, 25, 1
    bl fn_80182178
L_80166EE4:
    lhz r0, 0x6c(r31)
    cmplwi r0, 0x0
    beq L_80166FA8
    lbz r0, 0x66(r31)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lbz r4, 0x67(r31)
    clrlwi r3, r3, 16
    lbz r0, 0x66(r31)
    mullw r4, r4, r3
    clrlwi r3, r0, 28
    clrlslwi r20, r4, 25, 1
    bl fn_801656FC
    lbz r0, 0x67(r31)
    clrlwi r3, r3, 16
    lwz r4, 0x24(r31)
    mr r5, r20
    mullw r6, r0, r3
    li r3, 0xa
    lwz r0, 0x220(r4)
    add r4, r0, r6
    bl fn_80182178
    b L_80166FA8
L_80166F40:
    lhz r0, 0x64(r31)
    cmplwi r0, 0x0
    beq L_80166F74
    lbz r0, 0x66(r31)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lbz r0, 0x67(r31)
    lwz r4, 0x24(r31)
    mullw r0, r0, r3
    li r3, 0x9
    lwz r4, 0x220(r4)
    clrlwi r5, r0, 24
    bl fn_80182178
L_80166F74:
    lhz r0, 0x6c(r31)
    cmplwi r0, 0x0
    beq L_80166FA8
    lbz r0, 0x6e(r31)
    clrlwi r3, r0, 28
    bl fn_801656FC
    lbz r0, 0x6f(r31)
    lwz r4, 0x24(r31)
    mullw r0, r0, r3
    li r3, 0xa
    lwz r4, 0x228(r4)
    clrlwi r5, r0, 24
    bl fn_80182178
L_80166FA8:
    bl fn_801818A4
    bl fn_8017528C
    lwz r0, 0x18(r1)
    subf r0, r0, r3
    stw r0, 0x1c(r1)
    lbz r0, 0x7f(r31)
    cmplwi r0, 0x0
    beq L_80166FD4
    lbz r0, 0x18(r31)
    cmplwi r0, 0x4
    beq L_8016704C
L_80166FD4:
    li r0, 0x4
    li r4, 0x1000
    stb r0, 0x18(r31)
    lwz r3, 0x78(r31)
    bl fn_80181810
    mr r3, r31
    addi r4, r1, 0x30
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fn_801651D0
    lfs f0, 0x4c(r31)
    lfs f1, lbl_8038AC90(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    mr r4, r3
    mr r3, r31
    addi r5, r1, 0x30
    li r6, 0x0
    li r7, 0x0
    bl fn_80169C44
    bl fn_80181854
    sth r3, 0x7c(r31)
    li r0, 0x1
    stb r0, 0x7f(r31)
    lwz r3, 0x78(r31)
    lhz r4, 0x7c(r31)
    bl DCFlushRange
L_8016704C:
    lwz r0, 0x78(r31)
    li r20, 0x3
    li r21, 0x0
    li r22, 0x1
    stw r0, 0x20(r1)
    lhz r0, 0x7c(r31)
    stw r0, 0x24(r1)
    lwz r0, 0x58(r31)
    stw r0, 0x28(r1)
    lwz r0, 0x5c(r31)
    stw r0, 0x2c(r1)
    b L_80167128
L_8016707C:
    li r0, 0x0
    mr r3, r31
    stb r0, 0x7f(r31)
    mr r5, r27
    addi r4, r1, 0x30
    addi r6, r1, 0x8
    lwz r8, 0x24(r31)
    lwz r7, 0x220(r8)
    lwz r8, 0x228(r8)
    bl fn_801651D0
    mr r21, r3
    cmplwi r21, 0x4
    beq L_801670DC
    lfs f0, 0x4c(r31)
    lfs f1, lbl_8038AC90(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    mr r4, r3
    mr r3, r31
    mr r6, r21
    addi r5, r1, 0x30
    addi r7, r1, 0x8
    bl fn_80169C44
L_801670DC:
    bl fn_801818A4
    bl fn_8017528C
    lwz r0, 0x18(r1)
    subf r0, r0, r3
    mr r3, r23
    stw r0, 0x1c(r1)
    lwz r0, 0x58(r31)
    stw r0, 0x20(r1)
    lwz r0, 0x5c(r31)
    stw r0, 0x24(r1)
    bl fn_80169BE8
    cmplwi r3, 0x0
    stw r3, 0x2c(r1)
    beq L_80167120
    li r20, 0x3
    li r22, 0x5
    b L_80167128
L_80167120:
    li r20, 0x2
    li r22, 0x1
L_80167128:
    cmpwi r21, 0x4
    beq L_80167284
    bge L_80167158
    cmpwi r21, 0x2
    bge L_80167140
    b L_80167158
L_80167140:
    fneg f1, f31
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x18
    bl fn_80176A14
    b L_80167284
L_80167158:
    lwz r0, lbl_80386A6C(r0)
    cmplwi r0, 0x0
    beq L_80167178
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x18
    bl fn_80176990
    b L_80167284
L_80167178:
    lwz r0, lbl_80386A68(r0)
    cmpwi r0, 0x1
    beq L_8016721C
    bge L_80167194
    cmpwi r0, 0x0
    bge L_801671A0
    b L_80167284
L_80167194:
    cmpwi r0, 0x3
    bge L_80167284
    b L_80167230
L_801671A0:
    lwz r0, 0x10(r31)
    rlwinm. r0, r0, 0, 28, 28
    beq L_801671C0
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x18
    bl fn_80176990
    b L_80167284
L_801671C0:
    lfs f0, 0x4c(r31)
    lfs f1, lbl_8038AC90(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    cmplwi r3, 0xff
    blt L_801671EC
    lwz r3, 0x20(r31)
    lbz r0, 0x1e(r3)
    cmplwi r0, 0xf
    bgt L_80167204
L_801671EC:
    fneg f1, f31
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x18
    bl fn_80176A14
    b L_80167284
L_80167204:
    fneg f1, f31
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x18
    bl fn_80176834
    b L_80167284
L_8016721C:
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x18
    bl fn_80176990
    b L_80167284
L_80167230:
    lfs f0, 0x4c(r31)
    lfs f1, lbl_8038AC90(r0)
    fmuls f0, f30, f0
    fmuls f1, f1, f0
    bl fn_801EFB1C
    cmplwi r3, 0xff
    blt L_8016725C
    lwz r3, 0x20(r31)
    lbz r0, 0x1e(r3)
    cmplwi r0, 0xf
    bgt L_80167270
L_8016725C:
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x18
    bl fn_80176B70
    b L_80167284
L_80167270:
    lfs f1, lbl_80386944(r0)
    mr r4, r20
    mr r5, r22
    addi r3, r1, 0x18
    bl fn_80176834
L_80167284:
    addi r28, r28, 0x1
    addi r31, r31, 0x80
L_8016728C:
    cmpw r28, r26
    blt L_80166AC8
    lwz r0, lbl_80386A6C(r0)
    cmplwi r0, 0x0
    bne L_801672B4
    lwz r0, lbl_80386A68(r0)
    cmplwi r0, 0x2
    bne L_801672B4
    lfs f1, lbl_80386944(r0)
    bl fn_80176BF0
L_801672B4:
    psq_l f31, 0xe8(r1), 0, 0
    lfd f31, 0xe0(r1)
    psq_l f30, 0xd8(r1), 0, 0
    lfd f30, 0xd0(r1)
    lmw r20, 0xa0(r1)
    lwz r0, 0xf4(r1)
    mtlr r0
    addi r1, r1, 0xf0
    blr
}

asm void fn_801672D8(void) {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stfd f31, 0xa0(r1)
    psq_st f31, 0xa8(r1), 0, 0
    stmw r24, 0x80(r1)
    lwz r0, 0xc(r3)
    mr r30, r4
    mr r26, r3
    mr r31, r5
    cmplwi r0, 0x0
    beq L_8016730C
    mr r26, r0
L_8016730C:
    lis r3, lbl_802FA0B0@ha
    lfs f1, lbl_8038AC80(r0)
    lfsu f0, lbl_802FA0B0@l(r3)
    fcmpu cr0, f0, f1
    bne L_801673AC
    lfs f0, 0x4(r3)
    fcmpu cr0, f0, f1
    bne L_801673AC
    lfs f0, 0x8(r3)
    fcmpu cr0, f0, f1
    bne L_801673AC
    lfs f0, 0xc(r3)
    fcmpu cr0, f0, f1
    bne L_801673AC
    lfs f0, 0x10(r3)
    fcmpu cr0, f0, f1
    bne L_801673AC
    lfs f0, 0x14(r3)
    fcmpu cr0, f0, f1
    bne L_801673AC
    lfs f0, 0x18(r3)
    fcmpu cr0, f0, f1
    bne L_801673AC
    lfs f0, 0x1c(r3)
    fcmpu cr0, f0, f1
    bne L_801673AC
    lfs f0, 0x20(r3)
    fcmpu cr0, f0, f1
    bne L_801673AC
    lfs f0, 0x24(r3)
    fcmpu cr0, f0, f1
    bne L_801673AC
    lfs f0, 0x28(r3)
    fcmpu cr0, f0, f1
    bne L_801673AC
    lfs f0, 0x2c(r3)
    fcmpu cr0, f0, f1
    bne L_801673AC
    li r0, -0x1
    b L_80167410
L_801673AC:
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
L_80167410:
    cmpwi r0, 0x0
    bne L_80167780
    lis r5, lbl_802FA3C0@ha
    lis r4, lbl_802FA380@ha
    lis r3, lbl_802FA1F0@ha
    lhz r25, 0xa(r26)
    addi r24, r26, 0x20
    addi r27, r5, lbl_802FA3C0@l
    addi r28, r4, lbl_802FA380@l
    addi r29, r3, lbl_802FA1F0@l
    li r26, 0x0
    b L_80167778
L_80167440:
    lfs f0, 0x18(r27)
    lfs f1, 0x4(r24)
    lwz r0, lbl_80385938(r0)
    fmuls f0, f0, f1
    lfs f3, 0x8(r27)
    lfs f2, 0x0(r24)
    cmplwi r0, 0x1
    lfs f4, 0x28(r27)
    fmadds f0, f3, f2, f0
    lfs f3, 0x8(r24)
    lfs f5, 0x38(r27)
    fmadds f0, f4, f3, f0
    fadds f31, f5, f0
    bne L_80167498
    lfs f1, 0xc(r24)
    lfs f0, lbl_8038AC80(r0)
    fsubs f1, f31, f1
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_801675B0
    li r0, 0x1
    b L_801675B4
L_80167498:
    cmplwi r0, 0x2
    bne L_801675B0
    lfs f0, 0xc(r24)
    lfs f4, lbl_803868F4(r0)
    fsubs f5, f31, f0
    fcmpo cr0, f5, f4
    cror eq, gt, eq
    bne L_801674C0
    li r0, 0x1
    b L_801675B4
L_801674C0:
    fadds f5, f31, f0
    lfs f4, lbl_803868F0(r0)
    fcmpo cr0, f5, f4
    cror eq, lt, eq
    bne L_801674DC
    li r0, 0x1
    b L_801675B4
L_801674DC:
    lfs f4, 0x10(r28)
    lis r3, lbl_802FA380@ha
    lfs f5, lbl_802FA380@l(r3)
    fmuls f4, f4, f1
    lfs f6, 0x20(r28)
    lfs f7, 0x30(r28)
    fmadds f4, f5, f2, f4
    fmadds f4, f6, f3, f4
    fadds f4, f7, f4
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne L_80167514
    li r0, 0x1
    b L_801675B4
L_80167514:
    lfs f4, 0x18(r28)
    lfs f5, 0x8(r28)
    fmuls f4, f4, f1
    lfs f6, 0x28(r28)
    lfs f7, 0x38(r28)
    fmadds f4, f5, f2, f4
    fmadds f4, f6, f3, f4
    fadds f4, f7, f4
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne L_80167548
    li r0, 0x1
    b L_801675B4
L_80167548:
    lfs f4, 0x14(r28)
    lfs f5, 0x4(r28)
    fmuls f4, f4, f1
    lfs f6, 0x24(r28)
    lfs f7, 0x34(r28)
    fmadds f4, f5, f2, f4
    fmadds f4, f6, f3, f4
    fadds f4, f7, f4
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne L_8016757C
    li r0, 0x1
    b L_801675B4
L_8016757C:
    lfs f4, 0x1c(r28)
    lfs f5, 0xc(r28)
    fmuls f1, f4, f1
    lfs f4, 0x2c(r28)
    lfs f6, 0x3c(r28)
    fmadds f1, f5, f2, f1
    fmadds f1, f4, f3, f1
    fadds f1, f6, f1
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_801675B0
    li r0, 0x1
    b L_801675B4
L_801675B0:
    li r0, 0x0
L_801675B4:
    cmplwi r0, 0x0
    bne L_80167770
    lwz r3, 0x24(r24)
    lbz r0, 0x8(r3)
    extsb. r0, r0
    bne L_801675D8
    mr r3, r30
    mr r4, r24
    bl fn_8016779C
L_801675D8:
    bl fn_8017528C
    lfs f1, 0x3c(r29)
    lfs f0, lbl_8038AC80(r0)
    stw r3, 0x18(r1)
    fcmpu cr0, f1, f0
    beq L_80167604
    lis r3, lbl_802FA1F0@ha
    li r4, 0x1
    addi r3, r3, lbl_802FA1F0@l
    bl fn_801884DC
    b L_8016767C
L_80167604:
    lwz r0, 0x10(r24)
    clrrwi. r0, r0, 28
    beq L_8016766C
    lis r4, lbl_802FA1F0@ha
    addi r3, r1, 0x30
    addi r4, r4, lbl_802FA1F0@l
    li r5, 0x40
    bl memcpy
    lwz r4, 0x10(r24)
    lis r0, 0x4330
    lfs f3, 0x5c(r1)
    addi r3, r1, 0x30
    srwi r4, r4, 28
    stw r0, 0x70(r1)
    fneg f2, f3
    lfs f4, lbl_8038AC84(r0)
    stw r4, 0x74(r1)
    li r4, 0x0
    lfd f1, lbl_8038AC98(r0)
    lfd f0, 0x70(r1)
    fmuls f2, f4, f2
    fsubs f0, f0, f1
    fnmsubs f0, f2, f0, f3
    stfs f0, 0x5c(r1)
    bl fn_801884DC
    b L_8016767C
L_8016766C:
    lis r3, lbl_802FA1F0@ha
    li r4, 0x0
    addi r3, r3, lbl_802FA1F0@l
    bl fn_801884DC
L_8016767C:
    lis r3, lbl_802FA3C0@ha
    li r4, 0x0
    addi r3, r3, lbl_802FA3C0@l
    bl fn_8018898C
    lis r3, lbl_802FA400@ha
    li r4, 0x0
    addi r3, r3, lbl_802FA400@l
    bl fn_80188B60
    lwz r0, lbl_80386A6C(r0)
    cmplwi r0, 0x0
    beq L_801676BC
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl fn_8018507C
    b L_801676D0
L_801676BC:
    lwz r0, lbl_8038594C(r0)
    li r3, 0x1
    li r4, 0x3
    clrlwi r5, r0, 24
    bl fn_8018507C
L_801676D0:
    lwz r3, lbl_80385940(r0)
    lwz r4, lbl_80385944(r0)
    lwz r0, lbl_80385948(r0)
    clrlwi r3, r3, 24
    clrlwi r4, r4, 24
    clrlwi r5, r0, 24
    bl fn_80189950
    lwz r8, 0x24(r24)
    mr r3, r24
    li r4, 0x0
    li r5, -0x1
    lwz r7, 0x220(r8)
    li r6, 0x0
    lwz r8, 0x228(r8)
    bl fn_801651D0
    bl fn_80189934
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
    lwz r0, 0x18(r1)
    fneg f1, f31
    li r4, 0x2
    li r5, 0x1
    subf r0, r0, r3
    addi r3, r1, 0x18
    stw r0, 0x1c(r1)
    lwz r0, 0x58(r24)
    stw r0, 0x20(r1)
    lwz r0, 0x5c(r24)
    stw r0, 0x24(r1)
    bl fn_80176A14
L_80167770:
    addi r26, r26, 0x1
    addi r24, r24, 0x80
L_80167778:
    cmpw r26, r25
    blt L_80167440
L_80167780:
    psq_l f31, 0xa8(r1), 0, 0
    lfd f31, 0xa0(r1)
    lmw r24, 0x80(r1)
    lwz r0, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

void fn_8016779C(u32 a, SfaEntry *e) {
    /* Retail passes the entry itself as the fourth argument, which is why the
       index bytes are read straight out of the render object's own storage. */
    SfaTex *t = e->tex;

    if (t->field0a != 0) {
        fn_801677F8(e, a);
    } else {
        fn_801690A0(t->data, (void *)a, 8, (s8 *)t);
        fn_80167BC0(e);
    }
}

asm void fn_801677F8(SfaEntry *e, u32 a) {
    nofralloc
    stwu r1, -0x1c0(r1)
    mflr r0
    li r6, 0x0
    stw r0, 0x1c4(r1)
    stmw r22, 0x198(r1)
    mr r25, r3
    addi r3, r1, 0x10
    lwz r7, 0x24(r25)
    lwz r28, 0x60(r25)
    lwz r29, 0x210(r7)
    b L_801678E4
L_80167824:
    extsh r0, r6
    lbzx r5, r7, r0
    extsb. r0, r5
    bge L_80167870
    lfs f1, lbl_8038AC8C(r0)
    lfs f0, lbl_8038AC80(r0)
    stfs f1, 0x0(r3)
    stfs f0, 0x4(r3)
    stfs f0, 0x8(r3)
    stfs f0, 0xc(r3)
    stfs f1, 0x10(r3)
    stfs f0, 0x14(r3)
    stfs f0, 0x18(r3)
    stfs f0, 0x1c(r3)
    stfs f1, 0x20(r3)
    stfs f0, 0x24(r3)
    stfs f0, 0x28(r3)
    stfs f0, 0x2c(r3)
    b L_801678DC
L_80167870:
    extsb r0, r5
    slwi r0, r0, 6
    add r5, r4, r0
    lfs f0, 0x0(r5)
    stfs f0, 0x0(r3)
    lfs f0, 0x4(r5)
    stfs f0, 0x4(r3)
    lfs f0, 0x8(r5)
    stfs f0, 0x8(r3)
    lfs f0, 0x10(r5)
    stfs f0, 0xc(r3)
    lfs f0, 0x14(r5)
    stfs f0, 0x10(r3)
    lfs f0, 0x18(r5)
    stfs f0, 0x14(r3)
    lfs f0, 0x20(r5)
    stfs f0, 0x18(r3)
    lfs f0, 0x24(r5)
    stfs f0, 0x1c(r3)
    lfs f0, 0x28(r5)
    stfs f0, 0x20(r3)
    lfs f0, 0x30(r5)
    stfs f0, 0x24(r3)
    lfs f0, 0x34(r5)
    stfs f0, 0x28(r3)
    lfs f0, 0x38(r5)
    stfs f0, 0x2c(r3)
L_801678DC:
    addi r3, r3, 0x30
    addi r6, r6, 0x1
L_801678E4:
    extsh r0, r6
    cmpwi r0, 0x8
    blt L_80167824
    lwz r3, 0x24(r25)
    lbz r0, 0x9(r3)
    extsb. r0, r0
    bne L_80167930
    bl fn_8017528C
    lwz r4, 0x24(r25)
    mr r26, r3
    stw r3, 0x220(r4)
    lhz r3, 0x64(r25)
    lbz r0, 0x67(r25)
    mullw r0, r3, r0
    slwi r0, r0, 2
    add r3, r26, r0
    bl fn_80175298
    bl fn_801818A4
    b L_80167934
L_80167930:
    lwz r26, 0x220(r3)
L_80167934:
    lis r3, 0x804
    mr r27, r26
    addi r0, r3, 0x804
    mtspr 918, r0
    lis r3, 0xa07
    addi r0, r3, 0xa07
    mtspr 919, r0
    b L_80167B70
L_80167954:
    lbz r0, 0x0(r29)
    li r3, 0x0
    lbz r30, 0x1(r29)
    addi r29, r29, 0x2
    clrlwi. r4, r0, 24
    ble L_80167A18
    extsh r0, r4
    subi r5, r4, 0x8
    cmpwi r0, 0x8
    ble L_801679E0
    addi r6, r1, 0x8
    extsh r0, r5
    b L_801679D4
L_80167988:
    lbz r5, 0x0(r29)
    addi r3, r3, 0x8
    sth r5, 0x0(r6)
    lbz r5, 0x1(r29)
    sth r5, 0x2(r6)
    lbz r5, 0x2(r29)
    sth r5, 0x4(r6)
    lbz r5, 0x3(r29)
    sth r5, 0x6(r6)
    lbz r5, 0x4(r29)
    sth r5, 0x8(r6)
    lbz r5, 0x5(r29)
    sth r5, 0xa(r6)
    lbz r5, 0x6(r29)
    sth r5, 0xc(r6)
    lbz r5, 0x7(r29)
    addi r29, r29, 0x8
    sth r5, 0xe(r6)
    addi r6, r6, 0x10
L_801679D4:
    extsh r5, r3
    cmpw r5, r0
    blt L_80167988
L_801679E0:
    extsh r0, r3
    addi r6, r1, 0x8
    slwi r5, r0, 1
    extsh r0, r4
    add r6, r6, r5
    b L_80167A0C
L_801679F8:
    lbz r5, 0x0(r29)
    addi r3, r3, 0x1
    addi r29, r29, 0x1
    sth r5, 0x0(r6)
    addi r6, r6, 0x2
L_80167A0C:
    extsh r5, r3
    cmpw r5, r0
    blt L_801679F8
L_80167A18:
    extsh r0, r30
    li r31, 0x2
    cmpwi r0, 0x1
    ble L_80167A2C
    mr r31, r0
L_80167A2C:
    extsh r0, r4
    cmpwi r0, 0x2
    beq L_80167A6C
    bge L_80167AB0
    cmpwi r0, 0x1
    bge L_80167A48
    b L_80167AB0
L_80167A48:
    lha r0, 0x8(r1)
    addi r3, r1, 0x10
    mr r4, r28
    mr r5, r27
    mulli r0, r0, 0x30
    mr r6, r31
    add r3, r3, r0
    bl fn_8016EE74
    b L_80167B60
L_80167A6C:
    lha r5, 0x8(r1)
    addi r3, r1, 0x10
    lha r0, 0xa(r1)
    mr r4, r3
    mulli r9, r5, 0x30
    mr r5, r29
    mr r6, r28
    mr r7, r27
    mulli r0, r0, 0x30
    mr r8, r31
    add r3, r3, r9
    add r4, r4, r0
    bl fn_8016EF80
    extsh r0, r30
    slwi r0, r0, 1
    add r29, r29, r0
    b L_80167B60
L_80167AB0:
    extsh r0, r30
    mr r5, r27
    mulli r6, r0, 0x3
    li r3, 0x0
    cmplwi r6, 0x0
    beq L_80167B14
    srwi. r0, r6, 3
    mtctr r0
    beq L_80167B04
L_80167AD4:
    stw r3, 0x0(r5)
    stw r3, 0x4(r5)
    stw r3, 0x8(r5)
    stw r3, 0xc(r5)
    stw r3, 0x10(r5)
    stw r3, 0x14(r5)
    stw r3, 0x18(r5)
    stw r3, 0x1c(r5)
    addi r5, r5, 0x20
    bdnz L_80167AD4
    andi. r6, r6, 0x7
    beq L_80167B14
L_80167B04:
    mtctr r6
L_80167B08:
    stw r3, 0x0(r5)
    addi r5, r5, 0x4
    bdnz L_80167B08
L_80167B14:
    addi r23, r1, 0x8
    extsh r24, r4
    li r22, 0x0
    b L_80167B54
L_80167B24:
    lha r0, 0x0(r23)
    addi r3, r1, 0x10
    mr r5, r28
    mr r6, r27
    mulli r0, r0, 0x30
    mr r7, r29
    clrlwi r4, r31, 16
    add r3, r3, r0
    bl fn_8016F1AC
    add r29, r29, r31
    addi r23, r23, 0x2
    addi r22, r22, 0x1
L_80167B54:
    extsh r0, r22
    cmpw r0, r24
    blt L_80167B24
L_80167B60:
    extsh r0, r30
    mulli r0, r0, 0xc
    add r28, r28, r0
    add r27, r27, r0
L_80167B70:
    lbz r0, 0x0(r29)
    cmplwi r0, 0x0
    bne L_80167954
    lhz r4, 0x64(r25)
    mr r3, r26
    lbz r0, 0x67(r25)
    mullw r0, r4, r0
    slwi r4, r0, 2
    bl DCFlushRange
    lis r3, 0x4
    addi r0, r3, 0x4
    mtspr 918, r0
    lis r3, 0x7
    addi r0, r3, 0x7
    mtspr 919, r0
    lmw r22, 0x198(r1)
    lwz r0, 0x1c4(r1)
    mtlr r0
    addi r1, r1, 0x1c0
    blr
}

asm void fn_80167BC0(SfaEntry *e) {
    nofralloc
    stwu r1, -0x120(r1)
    mflr r0
    stw r0, 0x124(r1)
    stfd f31, 0x110(r1)
    psq_st f31, 0x118(r1), 0, 0
    stfd f30, 0x100(r1)
    psq_st f30, 0x108(r1), 0, 0
    stfd f29, 0xf0(r1)
    psq_st f29, 0xf8(r1), 0, 0
    stfd f28, 0xe0(r1)
    psq_st f28, 0xe8(r1), 0, 0
    stfd f27, 0xd0(r1)
    psq_st f27, 0xd8(r1), 0, 0
    stfd f26, 0xc0(r1)
    psq_st f26, 0xc8(r1), 0, 0
    stfd f25, 0xb0(r1)
    psq_st f25, 0xb8(r1), 0, 0
    stfd f24, 0xa0(r1)
    psq_st f24, 0xa8(r1), 0, 0
    stfd f23, 0x90(r1)
    psq_st f23, 0x98(r1), 0, 0
    stfd f22, 0x80(r1)
    psq_st f22, 0x88(r1), 0, 0
    stfd f21, 0x70(r1)
    psq_st f21, 0x78(r1), 0, 0
    stfd f20, 0x60(r1)
    psq_st f20, 0x68(r1), 0, 0
    stfd f19, 0x50(r1)
    psq_st f19, 0x58(r1), 0, 0
    stfd f18, 0x40(r1)
    psq_st f18, 0x48(r1), 0, 0
    stmw r21, 0x14(r1)
    mr r23, r3
    lhz r3, 0x6c(r3)
    lwz r4, 0x24(r23)
    cmplwi r3, 0x0
    lwz r31, 0x60(r23)
    lwz r29, 0x210(r4)
    lwz r28, 0x218(r4)
    bne L_8016840C
    lbz r3, 0x9(r4)
    extsb. r3, r3
    bne L_80167C9C
    bl fn_8017528C
    lwz r4, 0x24(r23)
    mr r22, r3
    stw r3, 0x220(r4)
    lhz r4, 0x64(r23)
    lbz r3, 0x67(r23)
    mullw r3, r4, r3
    slwi r3, r3, 2
    add r3, r22, r3
    bl fn_80175298
    bl fn_801818A4
    b L_80167CA0
L_80167C9C:
    lwz r22, 0x220(r4)
L_80167CA0:
    lhz r8, 0x64(r23)
    li r3, 0x0
    lfs f20, lbl_8038AC80(r0)
    li r7, -0x1
    li r6, -0x1
    li r5, -0x1
    li r4, -0x1
    mtctr r8
    cmpwi r8, 0x0
    beq L_801683EC
L_80167CC8:
    lfs f13, 0x4(r29)
    fcmpu cr0, f20, f13
    bne L_80167D94
    cmpwi r3, 0x0
    beq L_80167CE8
    lhz r8, 0x0(r28)
    cmpw r4, r8
    beq L_80167D00
L_80167CE8:
    lhz r4, 0x0(r28)
    li r3, 0x1
    lwz r9, 0x24(r23)
    slwi r8, r4, 6
    addi r27, r8, 0x10
    add r27, r9, r27
L_80167D00:
    lfs f18, 0x10(r27)
    lfs f13, 0x4(r31)
    lfs f19, 0x0(r27)
    fmuls f13, f18, f13
    lfs f18, 0x0(r31)
    lfs f22, 0x20(r27)
    lfs f21, 0x8(r31)
    fmadds f13, f19, f18, f13
    lfs f18, 0x30(r27)
    fmadds f13, f22, f21, f13
    fadds f13, f18, f13
    stfs f13, 0x0(r22)
    lfs f18, 0x14(r27)
    lfs f13, 0x4(r31)
    lfs f19, 0x4(r27)
    fmuls f13, f18, f13
    lfs f18, 0x0(r31)
    lfs f22, 0x24(r27)
    lfs f21, 0x8(r31)
    fmadds f13, f19, f18, f13
    lfs f18, 0x34(r27)
    fmadds f13, f22, f21, f13
    fadds f13, f18, f13
    stfs f13, 0x4(r22)
    lfs f18, 0x18(r27)
    lfs f13, 0x4(r31)
    lfs f19, 0x8(r27)
    fmuls f13, f18, f13
    lfs f18, 0x0(r31)
    lfs f22, 0x28(r27)
    lfs f21, 0x8(r31)
    fmadds f13, f19, f18, f13
    lfs f18, 0x38(r27)
    fmadds f13, f22, f21, f13
    fadds f13, f18, f13
    stfs f13, 0x8(r22)
    b L_801683D8
L_80167D94:
    lfs f22, 0x8(r29)
    fcmpu cr0, f20, f22
    bne L_80167F14
    cmpwi r3, 0x0
    beq L_80167DB4
    lhz r8, 0x0(r28)
    cmpw r4, r8
    beq L_80167DC8
L_80167DB4:
    lhz r4, 0x0(r28)
    lwz r9, 0x24(r23)
    slwi r8, r4, 6
    addi r27, r8, 0x10
    add r27, r9, r27
L_80167DC8:
    cmpwi r3, 0x1
    ble L_80167DDC
    lhz r8, 0x2(r28)
    cmpw r5, r8
    beq L_80167DF4
L_80167DDC:
    lhz r5, 0x2(r28)
    li r3, 0x2
    lwz r9, 0x24(r23)
    slwi r8, r5, 6
    addi r26, r8, 0x10
    add r26, r9, r26
L_80167DF4:
    lfs f23, 0x4(r31)
    lfs f18, 0x10(r26)
    lfs f22, 0x10(r27)
    fmuls f19, f18, f23
    lfs f18, 0x0(r31)
    lfs f21, 0x0(r26)
    fmuls f22, f22, f23
    lfs f23, 0x0(r27)
    fmadds f21, f21, f18, f19
    lfs f19, 0x8(r31)
    fmadds f22, f23, f18, f22
    lfs f18, 0x20(r26)
    lfs f23, 0x20(r27)
    fmadds f18, f18, f19, f21
    lfs f21, 0x30(r26)
    fmadds f19, f23, f19, f22
    lfs f22, 0x30(r27)
    lfs f23, 0x0(r29)
    fadds f18, f21, f18
    fadds f19, f22, f19
    fmuls f13, f13, f18
    fmadds f13, f23, f19, f13
    stfs f13, 0x0(r22)
    lfs f21, 0x4(r31)
    lfs f13, 0x14(r26)
    lfs f19, 0x14(r27)
    fmuls f13, f13, f21
    lfs f22, 0x0(r31)
    lfs f18, 0x4(r26)
    fmuls f19, f19, f21
    lfs f21, 0x4(r27)
    fmadds f18, f18, f22, f13
    lfs f13, 0x8(r31)
    fmadds f21, f21, f22, f19
    lfs f19, 0x24(r26)
    lfs f22, 0x24(r27)
    fmadds f18, f19, f13, f18
    lfs f19, 0x34(r26)
    fmadds f22, f22, f13, f21
    lfs f23, 0x34(r27)
    lfs f21, 0x4(r29)
    fadds f13, f19, f18
    fadds f18, f23, f22
    lfs f19, 0x0(r29)
    fmuls f13, f21, f13
    fmadds f13, f19, f18, f13
    stfs f13, 0x4(r22)
    lfs f21, 0x4(r31)
    lfs f13, 0x18(r26)
    lfs f19, 0x18(r27)
    fmuls f13, f13, f21
    lfs f22, 0x0(r31)
    lfs f18, 0x8(r26)
    fmuls f19, f19, f21
    lfs f21, 0x8(r27)
    fmadds f18, f18, f22, f13
    lfs f13, 0x8(r31)
    fmadds f21, f21, f22, f19
    lfs f19, 0x28(r26)
    lfs f22, 0x28(r27)
    fmadds f18, f19, f13, f18
    lfs f19, 0x38(r26)
    fmadds f22, f22, f13, f21
    lfs f23, 0x38(r27)
    lfs f21, 0x4(r29)
    fadds f13, f19, f18
    fadds f18, f23, f22
    lfs f19, 0x0(r29)
    fmuls f13, f21, f13
    fmadds f13, f19, f18, f13
    stfs f13, 0x8(r22)
    b L_801683D8
L_80167F14:
    lfs f26, 0xc(r29)
    fcmpu cr0, f20, f26
    bne L_80168130
    cmpwi r3, 0x0
    beq L_80167F34
    lhz r8, 0x0(r28)
    cmpw r4, r8
    beq L_80167F48
L_80167F34:
    lhz r4, 0x0(r28)
    lwz r9, 0x24(r23)
    slwi r8, r4, 6
    addi r27, r8, 0x10
    add r27, r9, r27
L_80167F48:
    cmpwi r3, 0x1
    ble L_80167F5C
    lhz r8, 0x2(r28)
    cmpw r5, r8
    beq L_80167F70
L_80167F5C:
    lhz r5, 0x2(r28)
    lwz r9, 0x24(r23)
    slwi r8, r5, 6
    addi r26, r8, 0x10
    add r26, r9, r26
L_80167F70:
    cmpwi r3, 0x2
    ble L_80167F84
    lhz r8, 0x4(r28)
    cmpw r6, r8
    beq L_80167F9C
L_80167F84:
    lhz r6, 0x4(r28)
    li r3, 0x3
    lwz r9, 0x24(r23)
    slwi r8, r6, 6
    addi r25, r8, 0x10
    add r25, r9, r25
L_80167F9C:
    lfs f25, 0x4(r31)
    lfs f18, 0x10(r26)
    lfs f21, 0x10(r27)
    fmuls f18, f18, f25
    lfs f26, 0x0(r31)
    lfs f19, 0x0(r26)
    fmuls f21, f21, f25
    lfs f24, 0x10(r25)
    lfs f23, 0x0(r27)
    fmadds f28, f19, f26, f18
    lfs f27, 0x8(r31)
    lfs f29, 0x20(r26)
    fmuls f24, f24, f25
    lfs f25, 0x0(r25)
    fmadds f21, f23, f26, f21
    lfs f23, 0x20(r27)
    fmadds f28, f29, f27, f28
    lfs f29, 0x30(r26)
    fmadds f18, f25, f26, f24
    lfs f19, 0x20(r25)
    fmadds f23, f23, f27, f21
    fadds f21, f29, f28
    lfs f24, 0x30(r27)
    fmadds f18, f19, f27, f18
    lfs f19, 0x30(r25)
    fadds f23, f24, f23
    lfs f24, 0x0(r29)
    fmuls f13, f13, f21
    fadds f18, f19, f18
    fmadds f13, f24, f23, f13
    fmadds f13, f22, f18, f13
    stfs f13, 0x0(r22)
    lfs f24, 0x4(r31)
    lfs f13, 0x14(r26)
    lfs f18, 0x14(r27)
    lfs f19, 0x14(r25)
    fmuls f13, f13, f24
    lfs f22, 0x0(r31)
    fmuls f23, f18, f24
    lfs f21, 0x4(r26)
    fmuls f18, f19, f24
    lfs f24, 0x4(r27)
    lfs f19, 0x4(r25)
    fmadds f25, f21, f22, f13
    lfs f13, 0x8(r31)
    fmadds f21, f24, f22, f23
    lfs f26, 0x24(r26)
    fmadds f23, f19, f22, f18
    lfs f22, 0x24(r27)
    lfs f24, 0x24(r25)
    fmadds f18, f26, f13, f25
    lfs f19, 0x34(r26)
    fmadds f21, f22, f13, f21
    lfs f22, 0x34(r27)
    fmadds f13, f24, f13, f23
    lfs f23, 0x34(r25)
    fadds f18, f19, f18
    lfs f19, 0x4(r29)
    fadds f21, f22, f21
    lfs f22, 0x0(r29)
    fadds f23, f23, f13
    lfs f24, 0x8(r29)
    fmuls f13, f19, f18
    fmadds f13, f22, f21, f13
    fmadds f13, f24, f23, f13
    stfs f13, 0x4(r22)
    lfs f24, 0x4(r31)
    lfs f13, 0x18(r26)
    lfs f18, 0x18(r27)
    lfs f19, 0x18(r25)
    fmuls f13, f13, f24
    lfs f22, 0x0(r31)
    fmuls f23, f18, f24
    lfs f21, 0x8(r26)
    fmuls f18, f19, f24
    lfs f24, 0x8(r27)
    lfs f19, 0x8(r25)
    fmadds f25, f21, f22, f13
    lfs f13, 0x8(r31)
    fmadds f21, f24, f22, f23
    lfs f26, 0x28(r26)
    fmadds f23, f19, f22, f18
    lfs f22, 0x28(r27)
    lfs f24, 0x28(r25)
    fmadds f18, f26, f13, f25
    lfs f19, 0x38(r26)
    fmadds f21, f22, f13, f21
    lfs f22, 0x38(r27)
    fmadds f13, f24, f13, f23
    lfs f23, 0x38(r25)
    fadds f18, f19, f18
    lfs f19, 0x4(r29)
    fadds f21, f22, f21
    lfs f22, 0x0(r29)
    fadds f23, f23, f13
    lfs f24, 0x8(r29)
    fmuls f13, f19, f18
    fmadds f13, f22, f21, f13
    fmadds f13, f24, f23, f13
    stfs f13, 0x8(r22)
    b L_801683D8
L_80168130:
    cmpwi r3, 0x0
    beq L_80168144
    lhz r8, 0x0(r28)
    cmpw r4, r8
    beq L_80168158
L_80168144:
    lhz r4, 0x0(r28)
    lwz r9, 0x24(r23)
    slwi r8, r4, 6
    addi r27, r8, 0x10
    add r27, r9, r27
L_80168158:
    cmpwi r3, 0x1
    ble L_8016816C
    lhz r8, 0x2(r28)
    cmpw r5, r8
    beq L_80168180
L_8016816C:
    lhz r5, 0x2(r28)
    lwz r9, 0x24(r23)
    slwi r8, r5, 6
    addi r26, r8, 0x10
    add r26, r9, r26
L_80168180:
    cmpwi r3, 0x2
    ble L_80168194
    lhz r8, 0x4(r28)
    cmpw r6, r8
    beq L_801681A8
L_80168194:
    lhz r6, 0x4(r28)
    lwz r9, 0x24(r23)
    slwi r8, r6, 6
    addi r25, r8, 0x10
    add r25, r9, r25
L_801681A8:
    cmpwi r3, 0x3
    ble L_801681BC
    lhz r8, 0x6(r28)
    cmpw r7, r8
    beq L_801681D4
L_801681BC:
    lhz r7, 0x4(r28)
    li r3, 0x4
    lwz r9, 0x24(r23)
    slwi r8, r7, 6
    addi r24, r8, 0x10
    add r24, r9, r24
L_801681D4:
    lfs f23, 0x4(r31)
    lfs f18, 0x10(r26)
    lfs f19, 0x10(r27)
    fmuls f21, f18, f23
    lfs f24, 0x0(r31)
    lfs f25, 0x0(r26)
    fmuls f28, f19, f23
    lfs f30, 0x10(r25)
    lfs f29, 0x0(r27)
    fmadds f31, f25, f24, f21
    lfs f25, 0x8(r31)
    lfs f27, 0x20(r26)
    fmuls f21, f30, f23
    lfs f30, 0x10(r24)
    fmadds f19, f29, f24, f28
    lfs f28, 0x0(r25)
    fmadds f29, f27, f25, f31
    lfs f27, 0x20(r27)
    fmuls f30, f30, f23
    lfs f23, 0x30(r26)
    fmadds f21, f28, f24, f21
    lfs f28, 0x0(r24)
    fadds f18, f23, f29
    lfs f23, 0x20(r25)
    fmadds f27, f27, f25, f19
    lfs f29, 0x30(r27)
    fmadds f31, f28, f24, f30
    lfs f28, 0x20(r24)
    fmadds f23, f23, f25, f21
    lfs f24, 0x30(r25)
    fadds f27, f29, f27
    lfs f29, 0x0(r29)
    fmuls f13, f13, f18
    lfs f30, 0x30(r24)
    fmadds f18, f28, f25, f31
    fadds f19, f24, f23
    fmadds f13, f29, f27, f13
    fadds f18, f30, f18
    fmadds f13, f22, f19, f13
    fmadds f13, f26, f18, f13
    stfs f13, 0x0(r22)
    lfs f21, 0x4(r31)
    lfs f13, 0x14(r26)
    lfs f18, 0x14(r27)
    lfs f23, 0x14(r25)
    fmuls f22, f13, f21
    lfs f19, 0x14(r24)
    fmuls f13, f18, f21
    lfs f26, 0x0(r31)
    fmuls f18, f23, f21
    lfs f23, 0x4(r26)
    lfs f24, 0x4(r27)
    fmuls f21, f19, f21
    lfs f19, 0x4(r25)
    fmadds f23, f23, f26, f22
    lfs f22, 0x4(r24)
    fmadds f13, f24, f26, f13
    lfs f24, 0x8(r31)
    lfs f25, 0x24(r26)
    fmadds f19, f19, f26, f18
    lfs f18, 0x24(r27)
    fmadds f22, f22, f26, f21
    lfs f21, 0x24(r25)
    fmadds f25, f25, f24, f23
    lfs f26, 0x34(r26)
    lfs f23, 0x24(r24)
    fmadds f13, f18, f24, f13
    lfs f18, 0x34(r27)
    fadds f25, f26, f25
    lfs f26, 0x4(r29)
    fmadds f19, f21, f24, f19
    lfs f21, 0x34(r25)
    fadds f13, f18, f13
    lfs f18, 0x0(r29)
    fmuls f26, f26, f25
    lfs f25, 0x34(r24)
    fmadds f23, f23, f24, f22
    lfs f22, 0x8(r29)
    fadds f21, f21, f19
    lfs f19, 0xc(r29)
    fmadds f13, f18, f13, f26
    fadds f18, f25, f23
    fmadds f13, f22, f21, f13
    fmadds f13, f19, f18, f13
    stfs f13, 0x4(r22)
    lfs f21, 0x4(r31)
    lfs f13, 0x18(r26)
    lfs f18, 0x18(r27)
    lfs f23, 0x18(r25)
    fmuls f22, f13, f21
    lfs f19, 0x18(r24)
    fmuls f13, f18, f21
    lfs f26, 0x0(r31)
    fmuls f18, f23, f21
    lfs f23, 0x8(r26)
    lfs f24, 0x8(r27)
    fmuls f21, f19, f21
    lfs f19, 0x8(r25)
    fmadds f23, f23, f26, f22
    lfs f22, 0x8(r24)
    fmadds f13, f24, f26, f13
    lfs f24, 0x8(r31)
    lfs f25, 0x28(r26)
    fmadds f19, f19, f26, f18
    lfs f18, 0x28(r27)
    fmadds f22, f22, f26, f21
    lfs f21, 0x28(r25)
    fmadds f25, f25, f24, f23
    lfs f26, 0x38(r26)
    lfs f23, 0x28(r24)
    fmadds f13, f18, f24, f13
    lfs f18, 0x38(r27)
    fadds f25, f26, f25
    lfs f26, 0x4(r29)
    fmadds f19, f21, f24, f19
    lfs f21, 0x38(r25)
    fadds f13, f18, f13
    lfs f18, 0x0(r29)
    fmuls f26, f26, f25
    lfs f25, 0x38(r24)
    fmadds f23, f23, f24, f22
    lfs f22, 0x8(r29)
    fadds f21, f21, f19
    lfs f19, 0xc(r29)
    fmadds f13, f18, f13, f26
    fadds f18, f25, f23
    fmadds f13, f22, f21, f13
    fmadds f13, f19, f18, f13
    stfs f13, 0x8(r22)
L_801683D8:
    addi r31, r31, 0xc
    addi r22, r22, 0xc
    addi r28, r28, 0x8
    addi r29, r29, 0x10
    bdnz L_80167CC8
L_801683EC:
    lhz r4, 0x64(r23)
    lbz r3, 0x67(r23)
    lwz r5, 0x24(r23)
    mullw r4, r4, r3
    lwz r3, 0x220(r5)
    slwi r4, r4, 2
    bl DCFlushRange
    b L_8016901C
L_8016840C:
    lbz r3, 0x9(r4)
    lwz r30, 0x68(r23)
    extsb. r3, r3
    bne L_80168478
    bl fn_8017528C
    lwz r4, 0x24(r23)
    mr r22, r3
    stw r3, 0x220(r4)
    lhz r4, 0x64(r23)
    lbz r3, 0x67(r23)
    mullw r3, r4, r3
    slwi r3, r3, 2
    add r3, r22, r3
    bl fn_80175298
    bl fn_801818A4
    bl fn_8017528C
    lwz r4, 0x24(r23)
    mr r21, r3
    stw r3, 0x228(r4)
    lhz r4, 0x6c(r23)
    lbz r3, 0x6f(r23)
    mullw r3, r4, r3
    slwi r3, r3, 2
    add r3, r21, r3
    bl fn_80175298
    bl fn_801818A4
    b L_80168480
L_80168478:
    lwz r22, 0x220(r4)
    lwz r21, 0x228(r4)
L_80168480:
    li r4, -0x1
    lhz r7, 0x64(r23)
    lfs f22, lbl_8038AC80(r0)
    mr r5, r4
    mr r6, r4
    li r3, -0x1
    b L_80168FDC
L_8016849C:
    lfs f13, 0x4(r29)
    fcmpu cr0, f22, f13
    bne L_801685E8
    lhz r9, 0x0(r28)
    cmpw r6, r9
    beq L_801684C8
    slwi r6, r9, 6
    lwz r8, 0x24(r23)
    addi r27, r6, 0x10
    mr r6, r9
    add r27, r8, r27
L_801684C8:
    subic. r9, r7, 0x1
    addi r11, r28, 0x8
    addi r12, r29, 0x10
    lfs f18, lbl_8038AC80(r0)
    li r10, 0x1
    mtctr r9
    beq L_80168510
L_801684E4:
    lfs f13, 0x4(r12)
    fcmpu cr0, f18, f13
    bne L_80168510
    lhz r8, 0x0(r11)
    cmpw r8, r6
    bne L_80168510
    addi r10, r10, 0x1
    subi r9, r9, 0x1
    addi r11, r11, 0x8
    addi r12, r12, 0x10
    bdnz L_801684E4
L_80168510:
    mtctr r10
    cmpwi r10, 0x0
    ble L_801685D4
L_8016851C:
    li r0, 0x0
    mtspr 912, r0
    psq_l f0, 0x0(r27), 0, 0
    lfs f8, 0x0(r31)
    subi r7, r7, 0x1
    lfs f1, 0x8(r27)
    ps_mul f11, f8, f0
    psq_l f2, 0x10(r27), 0, 0
    lfs f9, 0x4(r31)
    fmuls f12, f8, f1
    lfs f3, 0x18(r27)
    lfs f10, 0x8(r31)
    ps_madd f11, f9, f2, f11
    psq_l f4, 0x20(r27), 0, 0
    fmadds f12, f9, f3, f12
    lfs f5, 0x28(r27)
    psq_l f0, 0x30(r27), 0, 0
    addi r31, r31, 0xc
    ps_madd f11, f10, f4, f11
    lfs f1, 0x38(r27)
    fmadds f12, f10, f5, f12
    ps_add f11, f0, f11
    fadds f12, f1, f12
    psq_st f11, 0x0(r22), 0, 0
    stfs f12, 0x8(r22)
    addi r22, r22, 0xc
    psq_l f0, 0x0(r27), 0, 0
    lfs f8, 0x0(r30)
    lfs f1, 0x8(r27)
    ps_mul f11, f8, f0
    psq_l f2, 0x10(r27), 0, 0
    lfs f9, 0x4(r30)
    fmuls f12, f8, f1
    lfs f3, 0x18(r27)
    lfs f10, 0x8(r30)
    ps_madd f11, f9, f2, f11
    psq_l f4, 0x20(r27), 0, 0
    fmadds f12, f9, f3, f12
    lfs f5, 0x28(r27)
    addi r30, r30, 0xc
    ps_madd f11, f10, f4, f11
    fmadds f12, f10, f5, f12
    psq_st f11, 0x0(r21), 0, 0
    stfs f12, 0x8(r21)
    addi r21, r21, 0xc
    bdnz L_8016851C
L_801685D4:
    slwi r9, r10, 3
    slwi r8, r10, 4
    add r28, r28, r9
    add r29, r29, r8
    b L_80168FDC
L_801685E8:
    lfs f13, 0x8(r29)
    fcmpu cr0, f22, f13
    bne L_80168808
    lhz r9, 0x0(r28)
    cmpw r6, r9
    beq L_80168614
    slwi r6, r9, 6
    lwz r8, 0x24(r23)
    addi r27, r6, 0x10
    mr r6, r9
    add r27, r8, r27
L_80168614:
    lhz r9, 0x2(r28)
    cmpw r5, r9
    beq L_80168634
    slwi r5, r9, 6
    lwz r8, 0x24(r23)
    addi r26, r5, 0x10
    mr r5, r9
    add r26, r8, r26
L_80168634:
    subic. r10, r7, 0x1
    addi r11, r28, 0x8
    addi r12, r29, 0x10
    lfs f18, lbl_8038AC80(r0)
    li r9, 0x1
    mtctr r10
    beq L_80168694
L_80168650:
    lfs f13, 0x4(r12)
    fcmpu cr0, f18, f13
    beq L_80168694
    lfs f13, 0x8(r12)
    fcmpu cr0, f18, f13
    bne L_80168694
    lhz r8, 0x0(r11)
    cmpw r8, r6
    bne L_80168694
    lhz r8, 0x2(r11)
    cmpw r8, r5
    bne L_80168694
    addi r9, r9, 0x1
    subi r10, r10, 0x1
    addi r11, r11, 0x8
    addi r12, r12, 0x10
    bdnz L_80168650
L_80168694:
    mtctr r9
    cmpwi r9, 0x0
    ble L_801687FC
L_801686A0:
    li r0, 0x0
    mtspr 912, r0
    psq_l f0, 0x0(r27), 0, 0
    lfs f8, 0x0(r31)
    subi r7, r7, 0x1
    lfs f1, 0x8(r27)
    ps_mul f11, f8, f0
    psq_l f2, 0x10(r27), 0, 0
    fmuls f12, f8, f1
    lfs f9, 0x4(r31)
    lfs f3, 0x18(r27)
    ps_madd f11, f9, f2, f11
    fmadds f12, f9, f3, f12
    lfs f10, 0x8(r31)
    psq_l f4, 0x20(r27), 0, 0
    addi r31, r31, 0xc
    lfs f5, 0x28(r27)
    ps_madd f11, f10, f4, f11
    fmadds f12, f10, f5, f12
    psq_l f0, 0x30(r27), 0, 0
    lfs f1, 0x38(r27)
    ps_add f11, f0, f11
    psq_l f0, 0x0(r26), 0, 0
    fadds f12, f1, f12
    lfs f1, 0x0(r29)
    psq_l f2, 0x10(r26), 0, 0
    ps_muls0 f6, f11, f1
    lfs f3, 0x18(r26)
    ps_mul f11, f8, f0
    psq_l f4, 0x20(r26), 0, 0
    fmuls f7, f12, f1
    lfs f1, 0x8(r26)
    fmuls f12, f8, f1
    lfs f5, 0x28(r26)
    ps_madd f11, f9, f2, f11
    psq_l f0, 0x30(r26), 0, 0
    lfs f1, 0x38(r26)
    fmadds f12, f9, f3, f12
    ps_madd f11, f10, f4, f11
    fmadds f12, f10, f5, f12
    ps_add f11, f0, f11
    fadds f12, f1, f12
    lfs f1, 0x4(r29)
    ps_madds0 f11, f11, f1, f6
    fmadds f12, f12, f1, f7
    psq_st f11, 0x0(r22), 0, 0
    stfs f12, 0x8(r22)
    addi r22, r22, 0xc
    psq_l f0, 0x0(r27), 0, 0
    lfs f8, 0x0(r30)
    lfs f1, 0x8(r27)
    ps_mul f11, f8, f0
    psq_l f2, 0x10(r27), 0, 0
    fmuls f12, f8, f1
    lfs f9, 0x4(r30)
    lfs f3, 0x18(r27)
    ps_madd f11, f9, f2, f11
    fmadds f12, f9, f3, f12
    lfs f10, 0x8(r30)
    psq_l f4, 0x20(r27), 0, 0
    addi r30, r30, 0xc
    lfs f5, 0x28(r27)
    ps_madd f11, f10, f4, f11
    fmadds f12, f10, f5, f12
    lfs f0, 0x0(r29)
    lfs f1, 0x8(r26)
    ps_muls0 f6, f11, f0
    psq_l f2, 0x10(r26), 0, 0
    fmuls f7, f12, f0
    psq_l f0, 0x0(r26), 0, 0
    fmuls f12, f8, f1
    lfs f3, 0x18(r26)
    ps_mul f11, f8, f0
    lfs f0, 0x4(r29)
    psq_l f4, 0x20(r26), 0, 0
    fmadds f12, f9, f3, f12
    lfs f5, 0x28(r26)
    addi r29, r29, 0x10
    ps_madd f11, f9, f2, f11
    fmadds f12, f10, f5, f12
    ps_madd f11, f10, f4, f11
    fmadds f12, f12, f0, f7
    ps_madds0 f11, f11, f0, f6
    psq_st f11, 0x0(r21), 0, 0
    stfs f12, 0x8(r21)
    addi r21, r21, 0xc
    bdnz L_801686A0
L_801687FC:
    slwi r8, r9, 3
    add r28, r28, r8
    b L_80168FDC
L_80168808:
    lfs f13, 0xc(r29)
    fcmpu cr0, f22, f13
    bne L_80168AE8
    lhz r9, 0x0(r28)
    cmpw r6, r9
    beq L_80168834
    slwi r6, r9, 6
    lwz r8, 0x24(r23)
    addi r27, r6, 0x10
    mr r6, r9
    add r27, r8, r27
L_80168834:
    lhz r9, 0x2(r28)
    cmpw r5, r9
    beq L_80168854
    slwi r5, r9, 6
    lwz r8, 0x24(r23)
    addi r26, r5, 0x10
    mr r5, r9
    add r26, r8, r26
L_80168854:
    lhz r9, 0x4(r28)
    cmpw r4, r9
    beq L_80168874
    slwi r4, r9, 6
    lwz r8, 0x24(r23)
    addi r25, r4, 0x10
    mr r4, r9
    add r25, r8, r25
L_80168874:
    subic. r10, r7, 0x1
    addi r11, r28, 0x8
    addi r12, r29, 0x10
    lfs f18, lbl_8038AC80(r0)
    li r9, 0x1
    mtctr r10
    beq L_801688EC
L_80168890:
    lfs f13, 0x4(r12)
    fcmpu cr0, f18, f13
    beq L_801688EC
    lfs f13, 0x8(r12)
    fcmpu cr0, f18, f13
    beq L_801688EC
    lfs f13, 0xc(r12)
    fcmpu cr0, f18, f13
    bne L_801688EC
    lhz r8, 0x0(r11)
    cmpw r8, r6
    bne L_801688EC
    lhz r8, 0x2(r11)
    cmpw r8, r5
    bne L_801688EC
    lhz r8, 0x4(r11)
    cmpw r8, r4
    bne L_801688EC
    addi r9, r9, 0x1
    subi r10, r10, 0x1
    addi r11, r11, 0x8
    addi r12, r12, 0x10
    bdnz L_80168890
L_801688EC:
    mtctr r9
    cmpwi r9, 0x0
    ble L_80168ADC
L_801688F8:
    li r0, 0x0
    mtspr 912, r0
    psq_l f0, 0x0(r27), 0, 0
    lfs f8, 0x0(r31)
    lfs f1, 0x8(r27)
    ps_mul f11, f8, f0
    psq_l f2, 0x10(r27), 0, 0
    fmuls f12, f8, f1
    lfs f9, 0x4(r31)
    lfs f3, 0x18(r27)
    ps_madd f11, f9, f2, f11
    fmadds f12, f9, f3, f12
    psq_l f4, 0x20(r27), 0, 0
    lfs f10, 0x8(r31)
    lfs f5, 0x28(r27)
    ps_madd f11, f10, f4, f11
    psq_l f0, 0x30(r27), 0, 0
    fmadds f12, f10, f5, f12
    lfs f1, 0x38(r27)
    psq_l f2, 0x10(r26), 0, 0
    ps_add f11, f0, f11
    fadds f12, f1, f12
    lfs f0, 0x0(r29)
    lfs f1, 0x8(r26)
    ps_muls0 f6, f11, f0
    lfs f3, 0x18(r26)
    fmuls f7, f12, f0
    fmuls f12, f8, f1
    psq_l f0, 0x0(r26), 0, 0
    psq_l f4, 0x20(r26), 0, 0
    ps_mul f11, f8, f0
    lfs f5, 0x28(r26)
    fmadds f12, f9, f3, f12
    psq_l f0, 0x30(r26), 0, 0
    ps_madd f11, f9, f2, f11
    lfs f1, 0x38(r26)
    fmadds f12, f10, f5, f12
    psq_l f2, 0x10(r25), 0, 0
    lfs f3, 0x18(r25)
    ps_madd f11, f10, f4, f11
    fadds f12, f1, f12
    lfs f1, 0x8(r25)
    psq_l f4, 0x20(r25), 0, 0
    ps_add f11, f0, f11
    lfs f0, 0x4(r29)
    lfs f5, 0x28(r25)
    fmadds f7, f12, f0, f7
    fmuls f12, f8, f1
    lfs f1, 0x38(r25)
    ps_madds0 f6, f11, f0, f6
    psq_l f0, 0x0(r25), 0, 0
    ps_mul f11, f8, f0
    psq_l f0, 0x30(r25), 0, 0
    fmadds f12, f9, f3, f12
    ps_madd f11, f9, f2, f11
    fmadds f12, f10, f5, f12
    ps_madd f11, f10, f4, f11
    fadds f12, f1, f12
    ps_add f11, f0, f11
    lfs f0, 0x8(r29)
    fmadds f12, f12, f0, f7
    ps_madds0 f11, f11, f0, f6
    psq_st f11, 0x0(r22), 0, 0
    stfs f12, 0x8(r22)
    psq_l f0, 0x0(r27), 0, 0
    lfs f8, 0x0(r30)
    lfs f1, 0x8(r27)
    ps_mul f11, f8, f0
    psq_l f2, 0x10(r27), 0, 0
    fmuls f12, f8, f1
    lfs f9, 0x4(r30)
    lfs f3, 0x18(r27)
    ps_madd f11, f9, f2, f11
    fmadds f12, f9, f3, f12
    psq_l f4, 0x20(r27), 0, 0
    lfs f10, 0x8(r30)
    lfs f5, 0x28(r27)
    ps_madd f11, f10, f4, f11
    lfs f0, 0x0(r29)
    fmadds f12, f10, f5, f12
    lfs f1, 0x8(r26)
    psq_l f2, 0x10(r26), 0, 0
    ps_muls0 f6, f11, f0
    fmuls f7, f12, f0
    psq_l f0, 0x0(r26), 0, 0
    fmuls f12, f8, f1
    lfs f3, 0x18(r26)
    ps_mul f11, f8, f0
    psq_l f4, 0x20(r26), 0, 0
    fmadds f12, f9, f3, f12
    lfs f5, 0x28(r26)
    ps_madd f11, f9, f2, f11
    lfs f0, 0x4(r29)
    lfs f1, 0x8(r25)
    fmadds f12, f10, f5, f12
    ps_madd f11, f10, f4, f11
    psq_l f2, 0x10(r25), 0, 0
    lfs f3, 0x18(r25)
    fmadds f7, f12, f0, f7
    psq_l f4, 0x20(r25), 0, 0
    ps_madds0 f6, f11, f0, f6
    psq_l f0, 0x0(r25), 0, 0
    fmuls f12, f8, f1
    lfs f5, 0x28(r25)
    ps_mul f11, f8, f0
    lfs f0, 0x8(r29)
    fmadds f12, f9, f3, f12
    ps_madd f11, f9, f2, f11
    fmadds f12, f10, f5, f12
    ps_madd f11, f10, f4, f11
    fmadds f12, f12, f0, f7
    ps_madds0 f11, f11, f0, f6
    psq_st f11, 0x0(r21), 0, 0
    stfs f12, 0x8(r21)
    subi r7, r7, 0x1
    addi r31, r31, 0xc
    addi r22, r22, 0xc
    addi r30, r30, 0xc
    addi r21, r21, 0xc
    addi r29, r29, 0x10
    bdnz L_801688F8
L_80168ADC:
    slwi r8, r9, 3
    add r28, r28, r8
    b L_80168FDC
L_80168AE8:
    lhz r9, 0x0(r28)
    cmpw r6, r9
    beq L_80168B08
    slwi r6, r9, 6
    lwz r8, 0x24(r23)
    addi r27, r6, 0x10
    mr r6, r9
    add r27, r8, r27
L_80168B08:
    lhz r9, 0x2(r28)
    cmpw r5, r9
    beq L_80168B28
    slwi r5, r9, 6
    lwz r8, 0x24(r23)
    addi r26, r5, 0x10
    mr r5, r9
    add r26, r8, r26
L_80168B28:
    lhz r9, 0x4(r28)
    cmpw r4, r9
    beq L_80168B48
    slwi r4, r9, 6
    lwz r8, 0x24(r23)
    addi r25, r4, 0x10
    mr r4, r9
    add r25, r8, r25
L_80168B48:
    lhz r9, 0x6(r28)
    cmpw r3, r9
    beq L_80168B68
    slwi r3, r9, 6
    lwz r8, 0x24(r23)
    addi r24, r3, 0x10
    mr r3, r9
    add r24, r8, r24
L_80168B68:
    subic. r10, r7, 0x1
    addi r11, r28, 0x8
    addi r12, r29, 0x10
    lfs f18, lbl_8038AC80(r0)
    li r9, 0x1
    mtctr r10
    beq L_80168BEC
L_80168B84:
    lfs f13, 0x4(r12)
    fcmpu cr0, f18, f13
    beq L_80168BEC
    lfs f13, 0x8(r12)
    fcmpu cr0, f18, f13
    beq L_80168BEC
    lfs f13, 0xc(r12)
    fcmpu cr0, f18, f13
    beq L_80168BEC
    lhz r8, 0x0(r11)
    cmpw r8, r6
    bne L_80168BEC
    lhz r8, 0x2(r11)
    cmpw r8, r5
    bne L_80168BEC
    lhz r8, 0x4(r11)
    cmpw r8, r4
    bne L_80168BEC
    lhz r8, 0x6(r11)
    cmpw r8, r3
    bne L_80168BEC
    addi r9, r9, 0x1
    subi r10, r10, 0x1
    addi r11, r11, 0x8
    addi r12, r12, 0x10
    bdnz L_80168B84
L_80168BEC:
    mtctr r9
    cmpwi r9, 0x0
    ble L_80168FD4
L_80168BF8:
    lfs f21, 0x4(r31)
    lfs f13, 0x10(r26)
    lfs f18, 0x10(r27)
    fmuls f20, f13, f21
    lfs f26, 0x0(r31)
    lfs f23, 0x0(r26)
    fmuls f13, f18, f21
    lfs f18, 0x10(r25)
    lfs f19, 0x0(r27)
    fmadds f23, f23, f26, f20
    lfs f25, 0x8(r31)
    lfs f24, 0x20(r26)
    fmuls f18, f18, f21
    lfs f20, 0x10(r24)
    fmadds f13, f19, f26, f13
    lfs f19, 0x0(r25)
    fmadds f24, f24, f25, f23
    lfs f31, 0x20(r27)
    fmuls f28, f20, f21
    lfs f23, 0x30(r26)
    fmadds f30, f19, f26, f18
    lfs f27, 0x0(r24)
    lfs f29, 0x20(r25)
    fmadds f13, f31, f25, f13
    lfs f31, 0x30(r27)
    fadds f24, f23, f24
    lfs f23, 0x4(r29)
    fmadds f18, f27, f26, f28
    lfs f19, 0x20(r24)
    fmadds f20, f29, f25, f30
    lfs f21, 0x30(r25)
    fadds f13, f31, f13
    lfs f26, 0x0(r29)
    fmuls f24, f23, f24
    lfs f23, 0x30(r24)
    fmadds f19, f19, f25, f18
    lfs f18, 0x8(r29)
    fadds f21, f21, f20
    lfs f20, 0xc(r29)
    fmadds f13, f26, f13, f24
    fadds f19, f23, f19
    fmadds f13, f18, f21, f13
    fmadds f13, f20, f19, f13
    stfs f13, 0x0(r22)
    lfs f20, 0x4(r31)
    lfs f13, 0x14(r26)
    lfs f18, 0x14(r27)
    lfs f23, 0x14(r25)
    fmuls f21, f13, f20
    lfs f19, 0x14(r24)
    fmuls f13, f18, f20
    lfs f26, 0x0(r31)
    fmuls f18, f23, f20
    lfs f23, 0x4(r26)
    lfs f24, 0x4(r27)
    fmuls f20, f19, f20
    lfs f19, 0x4(r25)
    fmadds f23, f23, f26, f21
    lfs f21, 0x4(r24)
    fmadds f13, f24, f26, f13
    lfs f24, 0x8(r31)
    lfs f25, 0x24(r26)
    fmadds f19, f19, f26, f18
    lfs f18, 0x24(r27)
    fmadds f21, f21, f26, f20
    lfs f20, 0x24(r25)
    fmadds f25, f25, f24, f23
    lfs f26, 0x34(r26)
    lfs f23, 0x24(r24)
    fmadds f13, f18, f24, f13
    lfs f18, 0x34(r27)
    fadds f25, f26, f25
    lfs f26, 0x4(r29)
    fmadds f19, f20, f24, f19
    lfs f20, 0x34(r25)
    fadds f13, f18, f13
    lfs f18, 0x0(r29)
    fmuls f26, f26, f25
    lfs f25, 0x34(r24)
    fmadds f23, f23, f24, f21
    lfs f21, 0x8(r29)
    fadds f20, f20, f19
    lfs f19, 0xc(r29)
    fmadds f13, f18, f13, f26
    fadds f18, f25, f23
    fmadds f13, f21, f20, f13
    fmadds f13, f19, f18, f13
    stfs f13, 0x4(r22)
    lfs f20, 0x4(r31)
    lfs f13, 0x18(r26)
    lfs f18, 0x18(r27)
    lfs f23, 0x18(r25)
    fmuls f21, f13, f20
    lfs f19, 0x18(r24)
    fmuls f13, f18, f20
    lfs f26, 0x0(r31)
    fmuls f18, f23, f20
    lfs f23, 0x8(r26)
    lfs f24, 0x8(r27)
    fmuls f20, f19, f20
    lfs f19, 0x8(r25)
    fmadds f23, f23, f26, f21
    lfs f21, 0x8(r24)
    fmadds f13, f24, f26, f13
    lfs f24, 0x8(r31)
    lfs f25, 0x28(r26)
    fmadds f19, f19, f26, f18
    lfs f18, 0x28(r27)
    fmadds f21, f21, f26, f20
    lfs f20, 0x28(r25)
    fmadds f25, f25, f24, f23
    lfs f26, 0x38(r26)
    lfs f23, 0x28(r24)
    fmadds f13, f18, f24, f13
    lfs f18, 0x38(r27)
    fadds f25, f26, f25
    lfs f26, 0x4(r29)
    fmadds f19, f20, f24, f19
    lfs f20, 0x38(r25)
    fadds f13, f18, f13
    lfs f18, 0x0(r29)
    fmuls f26, f26, f25
    lfs f25, 0x38(r24)
    fmadds f23, f23, f24, f21
    lfs f21, 0x8(r29)
    fadds f20, f20, f19
    lfs f19, 0xc(r29)
    fmadds f13, f18, f13, f26
    fadds f18, f25, f23
    fmadds f13, f21, f20, f13
    fmadds f13, f19, f18, f13
    stfs f13, 0x8(r22)
    lfs f21, 0x4(r30)
    lfs f13, 0x10(r26)
    lfs f18, 0x10(r27)
    fmuls f13, f13, f21
    lfs f23, 0x0(r30)
    lfs f20, 0x0(r26)
    fmuls f19, f18, f21
    lfs f18, 0x10(r25)
    lfs f26, 0x0(r27)
    fmadds f13, f20, f23, f13
    lfs f24, 0x8(r30)
    lfs f25, 0x20(r26)
    fmuls f18, f18, f21
    lfs f20, 0x10(r24)
    fmadds f26, f26, f23, f19
    lfs f19, 0x0(r25)
    fmadds f13, f25, f24, f13
    lfs f27, 0x20(r27)
    fmuls f30, f20, f21
    lfs f25, 0x4(r29)
    fmadds f28, f19, f23, f18
    lfs f31, 0x0(r24)
    lfs f29, 0x20(r25)
    fmadds f18, f27, f24, f26
    fmuls f13, f25, f13
    lfs f19, 0x0(r29)
    fmadds f20, f31, f23, f30
    lfs f21, 0x20(r24)
    fmadds f23, f29, f24, f28
    fmadds f13, f19, f18, f13
    lfs f18, 0x8(r29)
    fmadds f19, f21, f24, f20
    lfs f20, 0xc(r29)
    fmadds f13, f18, f23, f13
    fmadds f13, f20, f19, f13
    stfs f13, 0x0(r21)
    lfs f21, 0x4(r30)
    lfs f13, 0x14(r26)
    lfs f18, 0x14(r27)
    lfs f19, 0x14(r25)
    fmuls f23, f13, f21
    lfs f20, 0x14(r24)
    fmuls f13, f18, f21
    lfs f24, 0x0(r30)
    fmuls f19, f19, f21
    lfs f25, 0x4(r26)
    lfs f18, 0x4(r27)
    fmuls f21, f20, f21
    lfs f20, 0x4(r25)
    fmadds f25, f25, f24, f23
    lfs f23, 0x4(r24)
    fmadds f26, f18, f24, f13
    lfs f13, 0x8(r30)
    lfs f18, 0x24(r26)
    fmadds f20, f20, f24, f19
    lfs f19, 0x24(r27)
    fmadds f23, f23, f24, f21
    lfs f21, 0x24(r25)
    fmadds f24, f18, f13, f25
    lfs f25, 0x4(r29)
    lfs f18, 0x24(r24)
    fmadds f26, f19, f13, f26
    fmuls f19, f25, f24
    lfs f24, 0x0(r29)
    fmadds f20, f21, f13, f20
    lfs f21, 0x8(r29)
    fmadds f18, f18, f13, f23
    fmadds f13, f24, f26, f19
    lfs f19, 0xc(r29)
    fmadds f13, f21, f20, f13
    fmadds f13, f19, f18, f13
    stfs f13, 0x4(r21)
    lfs f21, 0x4(r30)
    lfs f13, 0x18(r26)
    lfs f18, 0x18(r27)
    lfs f19, 0x18(r25)
    fmuls f23, f13, f21
    lfs f20, 0x18(r24)
    fmuls f13, f18, f21
    lfs f24, 0x0(r30)
    fmuls f19, f19, f21
    lfs f25, 0x8(r26)
    lfs f18, 0x8(r27)
    fmuls f21, f20, f21
    lfs f20, 0x8(r25)
    fmadds f25, f25, f24, f23
    lfs f23, 0x8(r24)
    fmadds f26, f18, f24, f13
    lfs f13, 0x8(r30)
    lfs f18, 0x28(r26)
    fmadds f20, f20, f24, f19
    lfs f19, 0x28(r27)
    fmadds f23, f23, f24, f21
    lfs f21, 0x28(r25)
    fmadds f24, f18, f13, f25
    lfs f25, 0x4(r29)
    lfs f18, 0x28(r24)
    fmadds f26, f19, f13, f26
    fmuls f19, f25, f24
    lfs f24, 0x0(r29)
    fmadds f20, f21, f13, f20
    lfs f21, 0x8(r29)
    fmadds f18, f18, f13, f23
    fmadds f13, f24, f26, f19
    lfs f19, 0xc(r29)
    fmadds f13, f21, f20, f13
    fmadds f13, f19, f18, f13
    stfs f13, 0x8(r21)
    subi r7, r7, 0x1
    addi r31, r31, 0xc
    addi r22, r22, 0xc
    addi r30, r30, 0xc
    addi r21, r21, 0xc
    addi r29, r29, 0x10
    bdnz L_80168BF8
L_80168FD4:
    slwi r8, r9, 3
    add r28, r28, r8
L_80168FDC:
    cmpwi r7, 0x0
    bne L_8016849C
    lhz r4, 0x64(r23)
    lbz r3, 0x67(r23)
    lwz r5, 0x24(r23)
    mullw r4, r4, r3
    lwz r3, 0x220(r5)
    slwi r4, r4, 2
    bl DCFlushRange
    lhz r4, 0x6c(r23)
    lbz r3, 0x6f(r23)
    lwz r5, 0x24(r23)
    mullw r4, r4, r3
    lwz r3, 0x228(r5)
    slwi r4, r4, 2
    bl DCFlushRange
L_8016901C:
    psq_l f31, 0x118(r1), 0, 0
    lfd f31, 0x110(r1)
    psq_l f30, 0x108(r1), 0, 0
    lfd f30, 0x100(r1)
    psq_l f29, 0xf8(r1), 0, 0
    lfd f29, 0xf0(r1)
    psq_l f28, 0xe8(r1), 0, 0
    lfd f28, 0xe0(r1)
    psq_l f27, 0xd8(r1), 0, 0
    lfd f27, 0xd0(r1)
    psq_l f26, 0xc8(r1), 0, 0
    lfd f26, 0xc0(r1)
    psq_l f25, 0xb8(r1), 0, 0
    lfd f25, 0xb0(r1)
    psq_l f24, 0xa8(r1), 0, 0
    lfd f24, 0xa0(r1)
    psq_l f23, 0x98(r1), 0, 0
    lfd f23, 0x90(r1)
    psq_l f22, 0x88(r1), 0, 0
    lfd f22, 0x80(r1)
    psq_l f21, 0x78(r1), 0, 0
    lfd f21, 0x70(r1)
    psq_l f20, 0x68(r1), 0, 0
    lfd f20, 0x60(r1)
    psq_l f19, 0x58(r1), 0, 0
    lfd f19, 0x50(r1)
    psq_l f18, 0x48(r1), 0, 0
    lfd f18, 0x40(r1)
    lmw r21, 0x14(r1)
    lwz r0, 0x124(r1)
    mtlr r0
    addi r1, r1, 0x120
    blr
}

asm void fn_801690A0(void *dst, void *src, s32 n, s8 *idx) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r27, r3
    mr r28, r4
    mr r29, r5
    mr r30, r6
    bl fn_8015CD34
    bl fn_8015D1C4
    mr r31, r30
    li r30, 0x0
    b L_80169164
L_801690D4:
    lbz r3, 0x0(r31)
    extsb. r0, r3
    bge L_801690EC
    mr r3, r27
    bl fn_8015D25C
    b L_80169158
L_801690EC:
    extsb r3, r3
    li r0, 0x2
    slwi r3, r3, 6
    mr r4, r27
    add r5, r28, r3
    li r3, 0xf
    mtctr r0
L_80169108:
    lwz r0, 0x0(r5)
    subi r3, r3, 0x8
    stw r0, 0x0(r4)
    lwz r0, 0x4(r5)
    stw r0, 0x4(r4)
    lwz r0, 0x8(r5)
    stw r0, 0x8(r4)
    lwz r0, 0xc(r5)
    stw r0, 0xc(r4)
    lwz r0, 0x10(r5)
    stw r0, 0x10(r4)
    lwz r0, 0x14(r5)
    stw r0, 0x14(r4)
    lwz r0, 0x18(r5)
    stw r0, 0x18(r4)
    lwz r0, 0x1c(r5)
    addi r5, r5, 0x20
    stw r0, 0x1c(r4)
    addi r4, r4, 0x20
    bdnz L_80169108
L_80169158:
    addi r30, r30, 0x1
    addi r31, r31, 0x1
    addi r27, r27, 0x40
L_80169164:
    cmpw r30, r29
    blt L_801690D4
    bl fn_8015CD98
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

u32 fn_80169184(u32 n) {
    Blk *p;
    s32 i;
    u32 size;

    if (lbl_8038695C != NULL) {
        fn_8016925C();
    }
    size = n << 4;
    lbl_8038695C = fn_8015FFD4(size);
    if (lbl_8038695C == NULL) {
        return 0;
    }
    fn_80160428(lbl_8038695C, size);
    lbl_80386964 = 0;
    lbl_80386960 = n;
    lbl_80386958 = lbl_8038695C;
    p = lbl_8038695C;
    for (i = 0; i < lbl_80386960 - 1; i++) {
        p->next = p + 1;
        p++;
    }
    p->next = NULL;
    {
        u32 left = 101;
        u32 *slot = lbl_802FA458;

        while (left--) {
            *slot++ = (u32)lbl_802FA5EC;
        }
    }
    return 1;
}

