/* GF7E01 0x801E1238-0x801E3908: scene-graph node lifetime and geometry-buffer
 * bookkeeping.
 *
 * The TU is reconstructed from the retail assembly.  Only fn_801E26F4 has been
 * recovered as C so far; it reproduces all 64 of its retail instructions
 * byte-for-byte (instructions and relocation kinds) with GC/2.6 -O4,p.  The
 * remaining five functions are still verbatim `asm void` transcriptions of the
 * retail instructions, which reproduce the same bytes but are not yet C:
 *
 *   fn_801E1238 (0x180)  node release: frees the sub-objects, drains the
 *                        o->f214[] slot list, then clears the node
 *   fn_801E13B8 (0x2C4)  slot allocation from the o->f208 bump buffer or the
 *                        global allocator (the o->214[] helper inlined twice)
 *   fn_801E167C (0x1078) geometry decode / upload, not yet analysed
 *   fn_801E27F4 (0xE70)  geometry decode companion, not yet analysed
 *   fn_801E3664 (0x2A4)  bit-plane size computation plus two inlined
 *                        allocator calls for the pair of output buffers
 *
 * Data: the object references four .rodata blobs of this TU (lbl_8021B150,
 * lbl_8021B1BC, lbl_8021B234, lbl_8021B254 -- the debug message text), the
 * .data type table lbl_802981A8 and the .bss allocator state lbl_8037F040.
 * Retail tu_c11.o carries .text only, so all of them are plain externals here.
 */

#include "types.h"

typedef struct SfaSub SfaSub;
struct SfaSub {
    void *p0;   /* 0x00 */
    s32 f4;     /* 0x04 */
    s32 f8;     /* 0x08 */
};

/* Scene-graph node owned by this TU (0x2b8 bytes, see the memset in
   fn_801E1238).  Only the members the reconstructed functions touch are
   named; everything else stays padding so the offsets stay retail-exact. */
typedef struct SfaGlob SfaGlob;
struct SfaGlob {
    u8 pad00[0x2c];
    void *f2c;          /* 0x2c release callback */
    void *f30;          /* 0x30 callback context */
};

typedef struct SfaObj SfaObj;
struct SfaObj {
    void *f0;           /* 0x00 vtable/type table */
    s32 f4;             /* 0x04 */
    u8 pad08[0x14];
    s32 f1c;            /* 0x1c */
    u8 pad20[0x20];
    void *f40;          /* 0x40 */
    void *f44;          /* 0x44 */
    u8 pad48[4];
    void *f4c;          /* 0x4c */
    u8 pad50[0x5c];
    void *fac;          /* 0xac */
    u8 padb0[0xcc];
    void *f17c;         /* 0x17c */
    u8 pad180[0x54];
    void *f1d4;         /* 0x1d4 */
    u8 pad1d8[0x1c];
    void *f1f4;         /* 0x1f4 */
    u8 pad1f8[0x8];
    void *f200;         /* 0x200 */
    u8 pad204[0xc];
    s32 f210;           /* 0x210 */
    void *f214[32];     /* 0x214 */
    u8 f294[0x24];      /* 0x294 */
};

extern u8 lbl_8021B150[];
extern u8 lbl_8021B1BC[];
extern u8 lbl_8021B234[];
extern u8 lbl_8021B254[];
extern u8 lbl_802981A8[];
extern u8 lbl_8037F040[];

extern void fn_801A863C();
extern void fn_801A871C();
extern void fn_801A94D4();
extern void fn_801AA304();
extern void fn_801CBF9C();
extern void fn_801D5C94();
extern void fn_801D5DC8();
extern void fn_801D76D0();
extern void fn_801D93E0();
extern void fn_801D95B8();
extern void fn_801DFB40();
extern void fn_801DFB98();
extern void fn_801E08AC();
extern void fn_801E0C84();
extern void fn_801E0CA0();
extern void fn_801E0D44();
extern void fn_801E0DD0();
extern void fn_801E0EE0();
extern void fn_801E1198();
extern void fn_801E11B8();
extern void fn_801E13B8();
extern void fn_801E27F4();
extern void fn_801E3664();
extern void fn_801E3C5C();
extern void fn_801E4264();
extern void fn_801E53DC();
extern void fn_801E53E4();
extern void memset();

extern s32 fn_801D7034(void *);
extern s32 fn_801CEA70(void *, void *, void *);
extern void fn_801E3E14(s32);
extern s32 fn_801E3EE8(void);
extern void fn_801D5984(void *, void *, s32, s32);
extern void fn_801E0538(const char *, ...);
extern void fn_801E4588(void);
extern void fn_801E0D0C(SfaObj *);
extern void fn_801E1178(void *);
extern void fn_801A8644(void *);
extern void fn_801E088C(void *);
extern s32 fn_801D71A0(void *);
extern void fn_801E5BFC(void *);
extern SfaObj *fn_801E420C(void);

asm void fn_801E1238(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr. r31, r3
    beq L_801E13A4
    bl fn_801E4588
    li r0, 0x0
    mr r3, r31
    stw r0, 0x4(r31)
    bl fn_801E0D0C
    lwz r3, 0xac(r31)
    cmplwi r3, 0x0
    beq L_801E1274
    bl fn_801E1178
L_801E1274:
    lwz r3, 0x4c(r31)
    cmplwi r3, 0x0
    beq L_801E1284
    bl fn_801A8644
L_801E1284:
    lwz r3, 0x44(r31)
    cmplwi r3, 0x0
    beq L_801E1294
    bl fn_801E088C
L_801E1294:
    lwz r3, 0x1d4(r31)
    cmplwi r3, 0x0
    beq L_801E12B0
    lwz r4, 0x0(r3)
    lwz r12, 0xc(r4)
    mtctr r12
    bctrl
L_801E12B0:
    lwz r3, 0x1f4(r31)
    cmplwi r3, 0x0
    beq L_801E12CC
    lwz r4, 0x0(r3)
    lwz r12, 0xc(r4)
    mtctr r12
    bctrl
L_801E12CC:
    lwz r3, 0x40(r31)
    cmplwi r3, 0x0
    beq L_801E12FC
    bl fn_801D71A0
    cmpwi r3, 0x0
    beq L_801E12FC
    li r3, -0x132
    bl fn_801E3E14
    lis r3, lbl_8021B234@ha
    addi r3, r3, lbl_8021B234@l
    crxor 6, 6, 6
    bl fn_801E0538
L_801E12FC:
    addi r3, r31, 0x294
    bl fn_801E5BFC
    li r28, 0x0
    mr r30, r28
L_801E130C:
    subfic r0, r28, 0x1f
    slwi r3, r0, 2
    addi r27, r3, 0x214
    lwzx r29, r31, r27
    cmplwi r29, 0x0
    beq L_801E1358
    lwz r0, 0x200(r31)
    cmplwi r0, 0x0
    bne L_801E1348
    bl fn_801E420C
    lwz r12, 0x2c(r3)
    mr r4, r29
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
L_801E1348:
    lwz r3, 0x210(r31)
    subi r0, r3, 0x1
    stw r0, 0x210(r31)
    stwx r30, r31, r27
L_801E1358:
    addi r28, r28, 0x1
    cmpwi r28, 0x20
    blt L_801E130C
    lwz r0, 0x210(r31)
    cmpwi r0, 0x0
    beq L_801E1380
    lis r3, lbl_8021B254@ha
    addi r3, r3, lbl_8021B254@l
    crxor 6, 6, 6
    bl fn_801E0538
L_801E1380:
    mr r3, r31
    li r4, 0x0
    li r5, 0x2b8
    bl memset
    li r0, 0x0
    lis r3, lbl_802981A8@ha
    stw r0, 0x4(r31)
    addi r0, r3, lbl_802981A8@l
    stw r0, 0x0(r31)
L_801E13A4:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}


asm void fn_801E13B8(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_8021B150@ha
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r31, r3
    addi r30, r4, lbl_8021B150@l
    addi r29, r31, 0xc
    lwz r3, 0x14(r3)
    lwz r4, 0x18(r31)
    bl fn_801E11B8
    lwz r0, 0x210(r31)
    mr r28, r3
    cmpwi r0, 0x20
    blt L_801E1408
    addi r3, r30, 0x6c
    crxor 6, 6, 6
    bl fn_801E0538
    li r3, 0x0
    b L_801E1498
L_801E1408:
    cmpwi r28, 0x0
    bge L_801E1418
    li r3, 0x0
    b L_801E1498
L_801E1418:
    lwz r0, 0x200(r31)
    cmplwi r0, 0x0
    beq L_801E145C
    lwz r3, 0x20c(r31)
    lwz r0, 0x204(r31)
    add r3, r3, r28
    cmplw r3, r0
    ble L_801E1440
    li r3, 0x0
    b L_801E1474
L_801E1440:
    lwz r3, 0x208(r31)
    add r0, r3, r28
    stw r0, 0x208(r31)
    lwz r0, 0x20c(r31)
    add r0, r0, r28
    stw r0, 0x20c(r31)
    b L_801E1474
L_801E145C:
    bl fn_801E420C
    lwz r12, 0x28(r3)
    mr r4, r28
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
L_801E1474:
    cmplwi r3, 0x0
    beq L_801E1498
    lwz r0, 0x210(r31)
    slwi r0, r0, 2
    add r4, r31, r0
    stw r3, 0x214(r4)
    lwz r4, 0x210(r31)
    addi r0, r4, 0x1
    stw r0, 0x210(r31)
L_801E1498:
    cmplwi r3, 0x0
    bne L_801E1514
    addi r3, r30, 0x11c
    crxor 6, 6, 6
    bl fn_801E0538
    li r30, 0x0
    mr r28, r30
L_801E14B4:
    subfic r0, r30, 0x1f
    slwi r3, r0, 2
    addi r27, r3, 0x214
    lwzx r29, r31, r27
    cmplwi r29, 0x0
    beq L_801E1500
    lwz r0, 0x200(r31)
    cmplwi r0, 0x0
    bne L_801E14F0
    bl fn_801E420C
    lwz r12, 0x2c(r3)
    mr r4, r29
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
L_801E14F0:
    lwz r3, 0x210(r31)
    subi r0, r3, 0x1
    stw r0, 0x210(r31)
    stwx r28, r31, r27
L_801E1500:
    addi r30, r30, 0x1
    cmpwi r30, 0x20
    blt L_801E14B4
    li r3, -0x1
    b L_801E1668
L_801E1514:
    stw r3, 0xb0(r31)
    mr r3, r29
    stw r28, 0xb4(r31)
    bl fn_801E0DD0
    cmpwi r3, 0x1
    bne L_801E1658
    lwz r0, 0x210(r31)
    cmpwi r0, 0x20
    blt L_801E154C
    addi r3, r30, 0x6c
    crxor 6, 6, 6
    bl fn_801E0538
    li r3, 0x0
    b L_801E15CC
L_801E154C:
    lwz r0, 0x200(r31)
    cmplwi r0, 0x0
    beq L_801E1590
    lwz r3, 0x20c(r31)
    lwz r0, 0x204(r31)
    addis r3, r3, 0x2
    cmplw r3, r0
    ble L_801E1574
    li r3, 0x0
    b L_801E15A8
L_801E1574:
    lwz r3, 0x208(r31)
    addis r0, r3, 0x2
    stw r0, 0x208(r31)
    lwz r4, 0x20c(r31)
    addis r0, r4, 0x2
    stw r0, 0x20c(r31)
    b L_801E15A8
L_801E1590:
    bl fn_801E420C
    lwz r12, 0x28(r3)
    lis r4, 0x2
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
L_801E15A8:
    cmplwi r3, 0x0
    beq L_801E15CC
    lwz r0, 0x210(r31)
    slwi r0, r0, 2
    add r4, r31, r0
    stw r3, 0x214(r4)
    lwz r4, 0x210(r31)
    addi r0, r4, 0x1
    stw r0, 0x210(r31)
L_801E15CC:
    cmplwi r3, 0x0
    bne L_801E1648
    addi r3, r30, 0x140
    crxor 6, 6, 6
    bl fn_801E0538
    li r30, 0x0
    mr r28, r30
L_801E15E8:
    subfic r0, r30, 0x1f
    slwi r3, r0, 2
    addi r27, r3, 0x214
    lwzx r29, r31, r27
    cmplwi r29, 0x0
    beq L_801E1634
    lwz r0, 0x200(r31)
    cmplwi r0, 0x0
    bne L_801E1624
    bl fn_801E420C
    lwz r12, 0x2c(r3)
    mr r4, r29
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
L_801E1624:
    lwz r3, 0x210(r31)
    subi r0, r3, 0x1
    stw r0, 0x210(r31)
    stwx r28, r31, r27
L_801E1634:
    addi r30, r30, 0x1
    cmpwi r30, 0x20
    blt L_801E15E8
    li r3, -0x1
    b L_801E1668
L_801E1648:
    stw r3, 0x194(r31)
    lis r0, 0x2
    stw r0, 0x198(r31)
    b L_801E1664
L_801E1658:
    li r0, 0x0
    stw r0, 0x194(r31)
    stw r0, 0x198(r31)
L_801E1664:
    li r3, 0x0
L_801E1668:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}


asm void fn_801E167C(void) {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stmw r23, 0x2c(r1)
    mr. r26, r3
    lis r3, lbl_8021B150@ha
    addi r31, r3, lbl_8021B150@l
    bne L_801E16B0
    addi r3, r31, 0x18c
    crxor 6, 6, 6
    bl fn_801E0538
    li r3, 0x0
    b L_801E26E0
L_801E16B0:
    lwz r3, 0x24(r26)
    li r0, 0x1
    cmpwi r3, 0x0
    beq L_801E16D8
    cmpwi r3, 0x3
    beq L_801E16D8
    addi r3, r31, 0x168
    crxor 6, 6, 6
    bl fn_801E0538
    li r0, 0x0
L_801E16D8:
    cmpwi r0, 0x1
    beq L_801E16E8
    li r3, 0x0
    b L_801E26E0
L_801E16E8:
    bl fn_801E420C
    mr r30, r3
    li r3, 0x0
    addi r29, r30, 0x6c
    lwz r0, 0x70(r30)
    cmpwi r0, 0x0
    beq L_801E1794
    addi r29, r30, 0x324
    li r3, 0x1
    lwz r0, 0x328(r30)
    cmpwi r0, 0x0
    beq L_801E1794
    addi r29, r30, 0x5dc
    li r3, 0x2
    lwz r0, 0x5e0(r30)
    cmpwi r0, 0x0
    beq L_801E1794
    addi r29, r30, 0x894
    li r3, 0x3
    lwz r0, 0x898(r30)
    cmpwi r0, 0x0
    beq L_801E1794
    addi r29, r30, 0xb4c
    li r3, 0x4
    lwz r0, 0xb50(r30)
    cmpwi r0, 0x0
    beq L_801E1794
    addi r29, r30, 0xe04
    li r3, 0x5
    lwz r0, 0xe08(r30)
    cmpwi r0, 0x0
    beq L_801E1794
    addi r29, r30, 0x10bc
    li r3, 0x6
    lwz r0, 0x10c0(r30)
    cmpwi r0, 0x0
    beq L_801E1794
    addi r29, r30, 0x1374
    li r3, 0x7
    lwz r0, 0x1378(r30)
    cmpwi r0, 0x0
    beq L_801E1794
    li r3, 0x8
L_801E1794:
    cmpwi r3, 0x8
    bne L_801E17B8
    li r3, -0xb
    bl fn_801E3E14
    addi r3, r31, 0x1b8
    crxor 6, 6, 6
    bl fn_801E0538
    li r3, 0x0
    b L_801E26E0
L_801E17B8:
    bl fn_801E420C
    lwz r0, 0x18(r26)
    li r4, 0x0
    cmplwi r0, 0x0
    bne L_801E17EC
    lwz r0, 0x28(r3)
    cmplwi r0, 0x0
    bne L_801E17DC
    li r4, -0x1
L_801E17DC:
    lwz r0, 0x2c(r3)
    cmplwi r0, 0x0
    bne L_801E17EC
    li r4, -0x1
L_801E17EC:
    cmpwi r4, -0x1
    bne L_801E1808
    addi r3, r31, 0x208
    crxor 6, 6, 6
    bl fn_801E0538
    li r3, 0x0
    b L_801E26E0
L_801E1808:
    cmplwi r29, 0x0
    beq L_801E1820
    mr r3, r29
    li r4, 0x0
    li r5, 0x2b8
    bl memset
L_801E1820:
    lwz r3, 0x18(r26)
    li r0, 0x0
    cmpwi r0, 0x20
    stw r3, 0x200(r29)
    lwz r3, 0x1c(r26)
    stw r3, 0x204(r29)
    lwz r3, 0x18(r26)
    stw r3, 0x208(r29)
    stw r0, 0x20c(r29)
    stw r0, 0x210(r29)
    bge L_801E18CC
    stw r0, 0x214(r29)
    stw r0, 0x218(r29)
    stw r0, 0x21c(r29)
    stw r0, 0x220(r29)
    stw r0, 0x224(r29)
    stw r0, 0x228(r29)
    stw r0, 0x22c(r29)
    stw r0, 0x230(r29)
    stw r0, 0x234(r29)
    stw r0, 0x238(r29)
    stw r0, 0x23c(r29)
    stw r0, 0x240(r29)
    stw r0, 0x244(r29)
    stw r0, 0x248(r29)
    stw r0, 0x24c(r29)
    stw r0, 0x250(r29)
    stw r0, 0x254(r29)
    stw r0, 0x258(r29)
    stw r0, 0x25c(r29)
    stw r0, 0x260(r29)
    stw r0, 0x264(r29)
    stw r0, 0x268(r29)
    stw r0, 0x26c(r29)
    stw r0, 0x270(r29)
    stw r0, 0x274(r29)
    stw r0, 0x278(r29)
    stw r0, 0x27c(r29)
    stw r0, 0x280(r29)
    stw r0, 0x284(r29)
    stw r0, 0x288(r29)
    stw r0, 0x28c(r29)
    stw r0, 0x290(r29)
L_801E18CC:
    lwz r5, 0x0(r26)
    mr r3, r29
    lwz r0, 0x4(r26)
    mr r4, r26
    stw r5, 0xc(r29)
    stw r0, 0x10(r29)
    lwz r5, 0x8(r26)
    lwz r0, 0xc(r26)
    stw r5, 0x14(r29)
    stw r0, 0x18(r29)
    lwz r5, 0x10(r26)
    lwz r0, 0x14(r26)
    stw r5, 0x1c(r29)
    stw r0, 0x20(r29)
    lwz r5, 0x18(r26)
    lwz r0, 0x1c(r26)
    stw r5, 0x24(r29)
    stw r0, 0x28(r29)
    lwz r5, 0x20(r26)
    lwz r0, 0x24(r26)
    stw r5, 0x2c(r29)
    stw r0, 0x30(r29)
    lwz r5, 0x28(r26)
    lwz r0, 0x2c(r26)
    stw r5, 0x34(r29)
    stw r0, 0x38(r29)
    bl fn_801E27F4
    mr r28, r3
    stw r28, 0x40(r29)
    lwz r0, 0x40(r29)
    cmplwi r0, 0x0
    bne L_801E1ABC
    addi r3, r31, 0x244
    crxor 6, 6, 6
    bl fn_801E0538
    cmplwi r29, 0x0
    mr r30, r29
    beq L_801E1AB4
    mr r3, r29
    bl fn_801E4588
    li r0, 0x0
    mr r3, r29
    stw r0, 0x4(r29)
    bl fn_801E0D0C
    lwz r3, 0xac(r29)
    cmplwi r3, 0x0
    beq L_801E198C
    bl fn_801E1178
L_801E198C:
    lwz r3, 0x4c(r30)
    cmplwi r3, 0x0
    beq L_801E199C
    bl fn_801A8644
L_801E199C:
    lwz r3, 0x44(r30)
    cmplwi r3, 0x0
    beq L_801E19AC
    bl fn_801E088C
L_801E19AC:
    lwz r3, 0x1d4(r30)
    cmplwi r3, 0x0
    beq L_801E19C8
    lwz r4, 0x0(r3)
    lwz r12, 0xc(r4)
    mtctr r12
    bctrl
L_801E19C8:
    lwz r3, 0x1f4(r30)
    cmplwi r3, 0x0
    beq L_801E19E4
    lwz r4, 0x0(r3)
    lwz r12, 0xc(r4)
    mtctr r12
    bctrl
L_801E19E4:
    lwz r3, 0x40(r30)
    cmplwi r3, 0x0
    beq L_801E1A10
    bl fn_801D71A0
    cmpwi r3, 0x0
    beq L_801E1A10
    li r3, -0x132
    bl fn_801E3E14
    addi r3, r31, 0xe4
    crxor 6, 6, 6
    bl fn_801E0538
L_801E1A10:
    addi r3, r30, 0x294
    bl fn_801E5BFC
    li r24, 0x0
    mr r26, r24
L_801E1A20:
    subfic r0, r24, 0x1f
    slwi r3, r0, 2
    addi r25, r3, 0x214
    lwzx r23, r30, r25
    cmplwi r23, 0x0
    beq L_801E1A6C
    lwz r0, 0x200(r30)
    cmplwi r0, 0x0
    bne L_801E1A5C
    bl fn_801E420C
    lwz r12, 0x2c(r3)
    mr r4, r23
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
L_801E1A5C:
    lwz r3, 0x210(r30)
    subi r0, r3, 0x1
    stw r0, 0x210(r30)
    stwx r26, r30, r25
L_801E1A6C:
    addi r24, r24, 0x1
    cmpwi r24, 0x20
    blt L_801E1A20
    lwz r0, 0x210(r30)
    cmpwi r0, 0x0
    beq L_801E1A90
    addi r3, r31, 0x104
    crxor 6, 6, 6
    bl fn_801E0538
L_801E1A90:
    mr r3, r30
    li r4, 0x0
    li r5, 0x2b8
    bl memset
    li r0, 0x0
    lis r3, lbl_802981A8@ha
    stw r0, 0x4(r30)
    addi r0, r3, lbl_802981A8@l
    stw r0, 0x0(r30)
L_801E1AB4:
    li r3, 0x0
    b L_801E26E0
L_801E1ABC:
    lwz r4, 0x17c(r29)
    cmplwi r4, 0x0
    bne L_801E1AD8
    addi r3, r31, 0x268
    crxor 6, 6, 6
    bl fn_801E0538
    b L_801E1B28
L_801E1AD8:
    lwz r27, 0x1c(r29)
    lwz r25, 0x8(r4)
    addi r0, r27, 0x3
    lwz r3, 0x4(r4)
    mullw r0, r0, r25
    lwz r24, 0x0(r4)
    cmpw r3, r0
    bge L_801E1B08
    addi r3, r31, 0x2a0
    crxor 6, 6, 6
    bl fn_801E0538
    b L_801E1B28
L_801E1B08:
    bl fn_801E3EE8
    cmpwi r3, 0x1
    bne L_801E1B28
    lwz r3, 0x40(r29)
    mr r4, r24
    mr r6, r25
    addi r5, r27, 0x3
    bl fn_801D5984
L_801E1B28:
    lwz r3, 0x14(r26)
    lwz r4, 0x0(r26)
    cmpwi r3, 0x0
    lwz r0, 0x4(r26)
    bgt L_801E1B40
    li r3, 0x1
L_801E1B40:
    cmpwi r4, 0x2
    bne L_801E1B64
    srawi r0, r0, 3
    addze r0, r0
    srawi r0, r0, 11
    addze r0, r0
    slwi r0, r0, 11
    mullw r27, r3, r0
    b L_801E1BA0
L_801E1B64:
    cmpwi r4, 0x3
    bne L_801E1B88
    srawi r0, r0, 3
    addze r0, r0
    srawi r0, r0, 11
    addze r0, r0
    slwi r0, r0, 11
    mullw r27, r3, r0
    b L_801E1BA0
L_801E1B88:
    srawi r0, r0, 3
    addze r0, r0
    srawi r0, r0, 11
    addze r0, r0
    slwi r0, r0, 11
    mullw r27, r3, r0
L_801E1BA0:
    lwz r24, 0x40(r29)
    li r4, 0x8
    lwz r23, 0xc(r30)
    li r5, 0x0
    lwz r25, 0x8(r30)
    mr r3, r24
    bl fn_801D95B8
    mr r3, r24
    li r4, 0x1
    li r5, 0x1
    bl fn_801D95B8
    mr r3, r24
    li r4, 0x0
    li r5, 0x0
    bl fn_801D95B8
    mr r3, r24
    li r4, 0x17
    li r5, 0x4
    bl fn_801D95B8
    mullw r3, r25, r23
    lis r0, 0x4330
    stw r0, 0x8(r1)
    lfd f1, 0x370(r31)
    lfs f2, 0x2dc(r31)
    stw r0, 0x18(r1)
    mulli r0, r3, 0x3e8
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f1
    fadds f2, f2, f0
    fctiwz f0, f2
    stfd f0, 0x10(r1)
    lwz r23, 0x14(r1)
    xoris r0, r23, 0x8000
    stw r0, 0x1c(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f1
    fcmpo cr0, f0, f2
    ble L_801E1C44
    subi r23, r23, 0x1
L_801E1C44:
    mr r3, r24
    mr r5, r23
    li r4, 0x2d
    bl fn_801D95B8
    mr r3, r24
    mr r5, r23
    li r4, 0x2c
    bl fn_801D95B8
    mr r3, r24
    mr r5, r23
    li r4, 0x2a
    bl fn_801D95B8
    mr r3, r24
    li r4, 0xf
    li r5, 0x2
    bl fn_801D95B8
    mr r3, r24
    li r4, 0x33
    li r5, 0x0
    bl fn_801D95B8
    mr r3, r24
    li r4, 0xe
    li r5, 0x0
    bl fn_801D95B8
    mr r3, r24
    li r4, 0x1c
    li r5, 0x0
    bl fn_801D95B8
    mr r3, r24
    li r4, 0x5
    li r5, 0x0
    bl fn_801D5C94
    lwz r3, 0x1d8(r29)
    lwz r4, 0x1dc(r29)
    lwz r5, 0x1e0(r29)
    bl fn_801AA304
    stw r3, 0x1d4(r29)
    lwz r0, 0x1d4(r29)
    cmplwi r0, 0x0
    bne L_801E1E54
    addi r3, r31, 0x2e0
    crxor 6, 6, 6
    bl fn_801E0538
    cmplwi r29, 0x0
    mr r30, r29
    beq L_801E1E4C
    mr r3, r29
    bl fn_801E4588
    li r0, 0x0
    mr r3, r29
    stw r0, 0x4(r29)
    bl fn_801E0D0C
    lwz r3, 0xac(r29)
    cmplwi r3, 0x0
    beq L_801E1D24
    bl fn_801E1178
L_801E1D24:
    lwz r3, 0x4c(r30)
    cmplwi r3, 0x0
    beq L_801E1D34
    bl fn_801A8644
L_801E1D34:
    lwz r3, 0x44(r30)
    cmplwi r3, 0x0
    beq L_801E1D44
    bl fn_801E088C
L_801E1D44:
    lwz r3, 0x1d4(r30)
    cmplwi r3, 0x0
    beq L_801E1D60
    lwz r4, 0x0(r3)
    lwz r12, 0xc(r4)
    mtctr r12
    bctrl
L_801E1D60:
    lwz r3, 0x1f4(r30)
    cmplwi r3, 0x0
    beq L_801E1D7C
    lwz r4, 0x0(r3)
    lwz r12, 0xc(r4)
    mtctr r12
    bctrl
L_801E1D7C:
    lwz r3, 0x40(r30)
    cmplwi r3, 0x0
    beq L_801E1DA8
    bl fn_801D71A0
    cmpwi r3, 0x0
    beq L_801E1DA8
    li r3, -0x132
    bl fn_801E3E14
    addi r3, r31, 0xe4
    crxor 6, 6, 6
    bl fn_801E0538
L_801E1DA8:
    addi r3, r30, 0x294
    bl fn_801E5BFC
    li r24, 0x0
    mr r26, r24
L_801E1DB8:
    subfic r0, r24, 0x1f
    slwi r3, r0, 2
    addi r25, r3, 0x214
    lwzx r23, r30, r25
    cmplwi r23, 0x0
    beq L_801E1E04
    lwz r0, 0x200(r30)
    cmplwi r0, 0x0
    bne L_801E1DF4
    bl fn_801E420C
    lwz r12, 0x2c(r3)
    mr r4, r23
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
L_801E1DF4:
    lwz r3, 0x210(r30)
    subi r0, r3, 0x1
    stw r0, 0x210(r30)
    stwx r26, r30, r25
L_801E1E04:
    addi r24, r24, 0x1
    cmpwi r24, 0x20
    blt L_801E1DB8
    lwz r0, 0x210(r30)
    cmpwi r0, 0x0
    beq L_801E1E28
    addi r3, r31, 0x104
    crxor 6, 6, 6
    bl fn_801E0538
L_801E1E28:
    mr r3, r30
    li r4, 0x0
    li r5, 0x2b8
    bl memset
    li r0, 0x0
    lis r3, lbl_802981A8@ha
    stw r0, 0x4(r30)
    addi r0, r3, lbl_802981A8@l
    stw r0, 0x0(r30)
L_801E1E4C:
    li r3, 0x0
    b L_801E26E0
L_801E1E54:
    li r3, 0x0
    li r4, 0x0
    bl fn_801A94D4
    stw r3, 0x1f4(r29)
    lwz r0, 0x1f4(r29)
    cmplwi r0, 0x0
    bne L_801E1FE0
    addi r3, r31, 0x304
    crxor 6, 6, 6
    bl fn_801E0538
    cmplwi r29, 0x0
    mr r30, r29
    beq L_801E1FD8
    mr r3, r29
    bl fn_801E4588
    li r0, 0x0
    mr r3, r29
    stw r0, 0x4(r29)
    bl fn_801E0D0C
    lwz r3, 0xac(r29)
    cmplwi r3, 0x0
    beq L_801E1EB0
    bl fn_801E1178
L_801E1EB0:
    lwz r3, 0x4c(r30)
    cmplwi r3, 0x0
    beq L_801E1EC0
    bl fn_801A8644
L_801E1EC0:
    lwz r3, 0x44(r30)
    cmplwi r3, 0x0
    beq L_801E1ED0
    bl fn_801E088C
L_801E1ED0:
    lwz r3, 0x1d4(r30)
    cmplwi r3, 0x0
    beq L_801E1EEC
    lwz r4, 0x0(r3)
    lwz r12, 0xc(r4)
    mtctr r12
    bctrl
L_801E1EEC:
    lwz r3, 0x1f4(r30)
    cmplwi r3, 0x0
    beq L_801E1F08
    lwz r4, 0x0(r3)
    lwz r12, 0xc(r4)
    mtctr r12
    bctrl
L_801E1F08:
    lwz r3, 0x40(r30)
    cmplwi r3, 0x0
    beq L_801E1F34
    bl fn_801D71A0
    cmpwi r3, 0x0
    beq L_801E1F34
    li r3, -0x132
    bl fn_801E3E14
    addi r3, r31, 0xe4
    crxor 6, 6, 6
    bl fn_801E0538
L_801E1F34:
    addi r3, r30, 0x294
    bl fn_801E5BFC
    li r24, 0x0
    mr r26, r24
L_801E1F44:
    subfic r0, r24, 0x1f
    slwi r3, r0, 2
    addi r25, r3, 0x214
    lwzx r23, r30, r25
    cmplwi r23, 0x0
    beq L_801E1F90
    lwz r0, 0x200(r30)
    cmplwi r0, 0x0
    bne L_801E1F80
    bl fn_801E420C
    lwz r12, 0x2c(r3)
    mr r4, r23
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
L_801E1F80:
    lwz r3, 0x210(r30)
    subi r0, r3, 0x1
    stw r0, 0x210(r30)
    stwx r26, r30, r25
L_801E1F90:
    addi r24, r24, 0x1
    cmpwi r24, 0x20
    blt L_801E1F44
    lwz r0, 0x210(r30)
    cmpwi r0, 0x0
    beq L_801E1FB4
    addi r3, r31, 0x104
    crxor 6, 6, 6
    bl fn_801E0538
L_801E1FB4:
    mr r3, r30
    li r4, 0x0
    li r5, 0x2b8
    bl memset
    li r0, 0x0
    lis r3, lbl_802981A8@ha
    stw r0, 0x4(r30)
    addi r0, r3, lbl_802981A8@l
    stw r0, 0x0(r30)
L_801E1FD8:
    li r3, 0x0
    b L_801E26E0
L_801E1FE0:
    lis r3, lbl_802981A8@ha
    li r6, 0x1
    addi r3, r3, lbl_802981A8@l
    li r0, 0x0
    stw r3, 0x0(r29)
    mr r3, r28
    addi r5, r29, 0x48
    li r4, 0x3
    stw r27, 0x5c(r29)
    stw r6, 0x3c(r29)
    stw r0, 0x6c(r29)
    stw r0, 0x8(r29)
    lwz r0, 0x20(r26)
    stw r0, 0x50(r29)
    lwz r0, 0x20(r26)
    stw r0, 0x54(r29)
    bl fn_801D93E0
    cmpwi r3, 0x0
    beq L_801E2034
    li r0, 0x0
    stw r0, 0x48(r29)
L_801E2034:
    li r3, 0x1
    li r0, 0x0
    stw r3, 0x70(r29)
    mr r3, r29
    li r4, 0x0
    stb r0, 0x74(r29)
    stb r0, 0x75(r29)
    stb r0, 0x76(r29)
    stb r0, 0x77(r29)
    stw r0, 0x60(r29)
    bl fn_801E53E4
    mr r3, r29
    li r4, 0x0
    bl fn_801E53DC
    li r3, 0x1
    li r0, 0x0
    stw r3, 0x58(r29)
    stw r0, 0x88(r29)
    lwz r3, 0x1d4(r29)
    bl fn_801E08AC
    stw r3, 0x44(r29)
    lwz r0, 0x44(r29)
    cmplwi r0, 0x0
    bne L_801E21F8
    cmplwi r29, 0x0
    mr r30, r29
    beq L_801E21F0
    mr r3, r29
    bl fn_801E4588
    li r0, 0x0
    mr r3, r29
    stw r0, 0x4(r29)
    bl fn_801E0D0C
    lwz r3, 0xac(r29)
    cmplwi r3, 0x0
    beq L_801E20C8
    bl fn_801E1178
L_801E20C8:
    lwz r3, 0x4c(r30)
    cmplwi r3, 0x0
    beq L_801E20D8
    bl fn_801A8644
L_801E20D8:
    lwz r3, 0x44(r30)
    cmplwi r3, 0x0
    beq L_801E20E8
    bl fn_801E088C
L_801E20E8:
    lwz r3, 0x1d4(r30)
    cmplwi r3, 0x0
    beq L_801E2104
    lwz r4, 0x0(r3)
    lwz r12, 0xc(r4)
    mtctr r12
    bctrl
L_801E2104:
    lwz r3, 0x1f4(r30)
    cmplwi r3, 0x0
    beq L_801E2120
    lwz r4, 0x0(r3)
    lwz r12, 0xc(r4)
    mtctr r12
    bctrl
L_801E2120:
    lwz r3, 0x40(r30)
    cmplwi r3, 0x0
    beq L_801E214C
    bl fn_801D71A0
    cmpwi r3, 0x0
    beq L_801E214C
    li r3, -0x132
    bl fn_801E3E14
    addi r3, r31, 0xe4
    crxor 6, 6, 6
    bl fn_801E0538
L_801E214C:
    addi r3, r30, 0x294
    bl fn_801E5BFC
    li r24, 0x0
    mr r26, r24
L_801E215C:
    subfic r0, r24, 0x1f
    slwi r3, r0, 2
    addi r25, r3, 0x214
    lwzx r23, r30, r25
    cmplwi r23, 0x0
    beq L_801E21A8
    lwz r0, 0x200(r30)
    cmplwi r0, 0x0
    bne L_801E2198
    bl fn_801E420C
    lwz r12, 0x2c(r3)
    mr r4, r23
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
L_801E2198:
    lwz r3, 0x210(r30)
    subi r0, r3, 0x1
    stw r0, 0x210(r30)
    stwx r26, r30, r25
L_801E21A8:
    addi r24, r24, 0x1
    cmpwi r24, 0x20
    blt L_801E215C
    lwz r0, 0x210(r30)
    cmpwi r0, 0x0
    beq L_801E21CC
    addi r3, r31, 0x104
    crxor 6, 6, 6
    bl fn_801E0538
L_801E21CC:
    mr r3, r30
    li r4, 0x0
    li r5, 0x2b8
    bl memset
    li r0, 0x0
    lis r3, lbl_802981A8@ha
    stw r0, 0x4(r30)
    addi r0, r3, lbl_802981A8@l
    stw r0, 0x0(r30)
L_801E21F0:
    li r3, 0x0
    b L_801E26E0
L_801E21F8:
    mr r3, r29
    bl fn_801E4264
    lwz r3, 0x1d4(r29)
    bl fn_801A871C
    stw r3, 0x4c(r29)
    li r0, 0x0
    stw r0, 0x78(r29)
    lwz r3, 0x4c(r29)
    lwz r4, 0x44(r29)
    bl fn_801A863C
    mr r3, r29
    bl fn_801E13B8
    cmpwi r3, -0x1
    bne L_801E2394
    cmplwi r29, 0x0
    mr r30, r29
    beq L_801E238C
    mr r3, r29
    bl fn_801E4588
    li r0, 0x0
    mr r3, r29
    stw r0, 0x4(r29)
    bl fn_801E0D0C
    lwz r3, 0xac(r29)
    cmplwi r3, 0x0
    beq L_801E2264
    bl fn_801E1178
L_801E2264:
    lwz r3, 0x4c(r30)
    cmplwi r3, 0x0
    beq L_801E2274
    bl fn_801A8644
L_801E2274:
    lwz r3, 0x44(r30)
    cmplwi r3, 0x0
    beq L_801E2284
    bl fn_801E088C
L_801E2284:
    lwz r3, 0x1d4(r30)
    cmplwi r3, 0x0
    beq L_801E22A0
    lwz r4, 0x0(r3)
    lwz r12, 0xc(r4)
    mtctr r12
    bctrl
L_801E22A0:
    lwz r3, 0x1f4(r30)
    cmplwi r3, 0x0
    beq L_801E22BC
    lwz r4, 0x0(r3)
    lwz r12, 0xc(r4)
    mtctr r12
    bctrl
L_801E22BC:
    lwz r3, 0x40(r30)
    cmplwi r3, 0x0
    beq L_801E22E8
    bl fn_801D71A0
    cmpwi r3, 0x0
    beq L_801E22E8
    li r3, -0x132
    bl fn_801E3E14
    addi r3, r31, 0xe4
    crxor 6, 6, 6
    bl fn_801E0538
L_801E22E8:
    addi r3, r30, 0x294
    bl fn_801E5BFC
    li r24, 0x0
    mr r26, r24
L_801E22F8:
    subfic r0, r24, 0x1f
    slwi r3, r0, 2
    addi r25, r3, 0x214
    lwzx r23, r30, r25
    cmplwi r23, 0x0
    beq L_801E2344
    lwz r0, 0x200(r30)
    cmplwi r0, 0x0
    bne L_801E2334
    bl fn_801E420C
    lwz r12, 0x2c(r3)
    mr r4, r23
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
L_801E2334:
    lwz r3, 0x210(r30)
    subi r0, r3, 0x1
    stw r0, 0x210(r30)
    stwx r26, r30, r25
L_801E2344:
    addi r24, r24, 0x1
    cmpwi r24, 0x20
    blt L_801E22F8
    lwz r0, 0x210(r30)
    cmpwi r0, 0x0
    beq L_801E2368
    addi r3, r31, 0x104
    crxor 6, 6, 6
    bl fn_801E0538
L_801E2368:
    mr r3, r30
    li r4, 0x0
    li r5, 0x2b8
    bl memset
    li r0, 0x0
    lis r3, lbl_802981A8@ha
    stw r0, 0x4(r30)
    addi r0, r3, lbl_802981A8@l
    stw r0, 0x0(r30)
L_801E238C:
    li r3, 0x0
    b L_801E26E0
L_801E2394:
    lwz r3, 0xb0(r29)
    lwz r4, 0xb4(r29)
    lwz r5, 0x8(r26)
    lwz r6, 0xc(r26)
    bl fn_801E1198
    cmplwi r3, 0x0
    bne L_801E2520
    addi r3, r31, 0x328
    crxor 6, 6, 6
    bl fn_801E0538
    cmplwi r29, 0x0
    mr r30, r29
    beq L_801E2518
    mr r3, r29
    bl fn_801E4588
    li r0, 0x0
    mr r3, r29
    stw r0, 0x4(r29)
    bl fn_801E0D0C
    lwz r3, 0xac(r29)
    cmplwi r3, 0x0
    beq L_801E23F0
    bl fn_801E1178
L_801E23F0:
    lwz r3, 0x4c(r30)
    cmplwi r3, 0x0
    beq L_801E2400
    bl fn_801A8644
L_801E2400:
    lwz r3, 0x44(r30)
    cmplwi r3, 0x0
    beq L_801E2410
    bl fn_801E088C
L_801E2410:
    lwz r3, 0x1d4(r30)
    cmplwi r3, 0x0
    beq L_801E242C
    lwz r4, 0x0(r3)
    lwz r12, 0xc(r4)
    mtctr r12
    bctrl
L_801E242C:
    lwz r3, 0x1f4(r30)
    cmplwi r3, 0x0
    beq L_801E2448
    lwz r4, 0x0(r3)
    lwz r12, 0xc(r4)
    mtctr r12
    bctrl
L_801E2448:
    lwz r3, 0x40(r30)
    cmplwi r3, 0x0
    beq L_801E2474
    bl fn_801D71A0
    cmpwi r3, 0x0
    beq L_801E2474
    li r3, -0x132
    bl fn_801E3E14
    addi r3, r31, 0xe4
    crxor 6, 6, 6
    bl fn_801E0538
L_801E2474:
    addi r3, r30, 0x294
    bl fn_801E5BFC
    li r24, 0x0
    mr r26, r24
L_801E2484:
    subfic r0, r24, 0x1f
    slwi r3, r0, 2
    addi r25, r3, 0x214
    lwzx r23, r30, r25
    cmplwi r23, 0x0
    beq L_801E24D0
    lwz r0, 0x200(r30)
    cmplwi r0, 0x0
    bne L_801E24C0
    bl fn_801E420C
    lwz r12, 0x2c(r3)
    mr r4, r23
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
L_801E24C0:
    lwz r3, 0x210(r30)
    subi r0, r3, 0x1
    stw r0, 0x210(r30)
    stwx r26, r30, r25
L_801E24D0:
    addi r24, r24, 0x1
    cmpwi r24, 0x20
    blt L_801E2484
    lwz r0, 0x210(r30)
    cmpwi r0, 0x0
    beq L_801E24F4
    addi r3, r31, 0x104
    crxor 6, 6, 6
    bl fn_801E0538
L_801E24F4:
    mr r3, r30
    li r4, 0x0
    li r5, 0x2b8
    bl memset
    li r0, 0x0
    lis r3, lbl_802981A8@ha
    stw r0, 0x4(r30)
    addi r0, r3, lbl_802981A8@l
    stw r0, 0x0(r30)
L_801E2518:
    li r3, 0x0
    b L_801E26E0
L_801E2520:
    stw r3, 0xac(r29)
    mr r3, r29
    lwz r4, 0x2c(r29)
    bl fn_801E0EE0
    mr r3, r29
    bl fn_801E0D44
    stw r3, 0x190(r29)
    mr r3, r29
    bl fn_801E0CA0
    cmpwi r3, 0x0
    beq L_801E26BC
    addi r3, r31, 0x344
    crxor 6, 6, 6
    bl fn_801E0538
    cmplwi r29, 0x0
    mr r30, r29
    beq L_801E26B4
    mr r3, r29
    bl fn_801E4588
    li r0, 0x0
    mr r3, r29
    stw r0, 0x4(r29)
    bl fn_801E0D0C
    lwz r3, 0xac(r29)
    cmplwi r3, 0x0
    beq L_801E258C
    bl fn_801E1178
L_801E258C:
    lwz r3, 0x4c(r30)
    cmplwi r3, 0x0
    beq L_801E259C
    bl fn_801A8644
L_801E259C:
    lwz r3, 0x44(r30)
    cmplwi r3, 0x0
    beq L_801E25AC
    bl fn_801E088C
L_801E25AC:
    lwz r3, 0x1d4(r30)
    cmplwi r3, 0x0
    beq L_801E25C8
    lwz r4, 0x0(r3)
    lwz r12, 0xc(r4)
    mtctr r12
    bctrl
L_801E25C8:
    lwz r3, 0x1f4(r30)
    cmplwi r3, 0x0
    beq L_801E25E4
    lwz r4, 0x0(r3)
    lwz r12, 0xc(r4)
    mtctr r12
    bctrl
L_801E25E4:
    lwz r3, 0x40(r30)
    cmplwi r3, 0x0
    beq L_801E2610
    bl fn_801D71A0
    cmpwi r3, 0x0
    beq L_801E2610
    li r3, -0x132
    bl fn_801E3E14
    addi r3, r31, 0xe4
    crxor 6, 6, 6
    bl fn_801E0538
L_801E2610:
    addi r3, r30, 0x294
    bl fn_801E5BFC
    li r24, 0x0
    mr r26, r24
L_801E2620:
    subfic r0, r24, 0x1f
    slwi r3, r0, 2
    addi r25, r3, 0x214
    lwzx r23, r30, r25
    cmplwi r23, 0x0
    beq L_801E266C
    lwz r0, 0x200(r30)
    cmplwi r0, 0x0
    bne L_801E265C
    bl fn_801E420C
    lwz r12, 0x2c(r3)
    mr r4, r23
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
L_801E265C:
    lwz r3, 0x210(r30)
    subi r0, r3, 0x1
    stw r0, 0x210(r30)
    stwx r26, r30, r25
L_801E266C:
    addi r24, r24, 0x1
    cmpwi r24, 0x20
    blt L_801E2620
    lwz r0, 0x210(r30)
    cmpwi r0, 0x0
    beq L_801E2690
    addi r3, r31, 0x104
    crxor 6, 6, 6
    bl fn_801E0538
L_801E2690:
    mr r3, r30
    li r4, 0x0
    li r5, 0x2b8
    bl memset
    li r0, 0x0
    lis r3, lbl_802981A8@ha
    stw r0, 0x4(r30)
    addi r0, r3, lbl_802981A8@l
    stw r0, 0x0(r30)
L_801E26B4:
    li r3, 0x0
    b L_801E26E0
L_801E26BC:
    mr r3, r29
    bl fn_801E0C84
    mr r3, r29
    bl fn_801DFB98
    mr r3, r29
    bl fn_801DFB40
    li r0, 0x1
    mr r3, r29
    stw r0, 0x4(r29)
L_801E26E0:
    lmw r23, 0x2c(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}


s32 fn_801E26F4(SfaObj *o)
{
    SfaSub *s;
    s32 n;
    s32 d;
    void *p;
    void *h;
    char *msg = (char *)lbl_8021B150;

    h = o->f40;
    if (fn_801D7034(h)) {
        fn_801E0538(msg + 0x378);
        return -1;
    }
    if (fn_801CEA70(h, fn_801E3C5C, o)) {
        fn_801E3E14(-0x12f);
        fn_801E0538(msg + 0x3ac);
        return -1;
    }
    s = (SfaSub *)o->f17c;
    if (s == 0) {
        fn_801E0538(msg + 0x268);
    } else {
        n = o->f1c;
        d = s->f8;
        p = s->p0;
        if (s->f4 < (n + 3) * d) {
            fn_801E0538(msg + 0x2a0);
        } else if (fn_801E3EE8() == 1) {
            fn_801D5984(o->f40, p, n + 3, d);
        }
    }
    return 0;
}


asm void fn_801E27F4(void) {
    nofralloc
    stwu r1, -0xe0(r1)
    mflr r0
    lis r7, lbl_802981A8@ha
    lis r6, lbl_8037F040@ha
    stw r0, 0xe4(r1)
    lis r5, lbl_8021B150@ha
    stmw r14, 0x98(r1)
    mr r16, r4
    mr r15, r3
    addi r29, r7, lbl_802981A8@l
    addi r30, r6, lbl_8037F040@l
    addi r31, r5, lbl_8021B150@l
    lwz r0, 0x14(r4)
    lwz r21, 0x0(r4)
    lwz r18, 0x10(r4)
    cmpwi r0, 0x0
    lwz r4, 0x8(r4)
    lwz r17, 0xc(r16)
    stw r4, 0x94(r1)
    lwz r3, 0x4(r16)
    bgt L_801E284C
    li r0, 0x1
L_801E284C:
    cmpwi r21, 0x2
    bne L_801E288C
    srawi r4, r3, 3
    li r3, 0x0
    addze r4, r4
    stw r3, 0x60(r30)
    srawi r4, r4, 11
    addze r4, r4
    stw r3, 0x5c(r30)
    slwi r4, r4, 11
    mullw r0, r0, r4
    stw r3, 0x58(r30)
    stw r3, 0x48(r30)
    stw r3, 0x4c(r30)
    stw r0, 0x64(r30)
    b L_801E2930
L_801E288C:
    cmpwi r21, 0x3
    bne L_801E28DC
    srawi r4, r3, 3
    li r3, 0x0
    addze r4, r4
    stw r3, 0x60(r30)
    srawi r4, r4, 11
    addze r5, r4
    stw r3, 0x58(r30)
    slwi r6, r5, 11
    mullw r4, r0, r6
    extrwi r0, r5, 1, 11
    stw r3, 0x48(r30)
    add r0, r0, r6
    stw r3, 0x4c(r30)
    srawi r3, r0, 1
    addi r0, r3, 0x800
    stw r4, 0x64(r30)
    stw r0, 0x5c(r30)
    b L_801E2930
L_801E28DC:
    srawi r4, r3, 3
    lis r3, 0x1
    addze r4, r4
    li r6, 0x0
    srawi r4, r4, 11
    subi r3, r3, 0x3e40
    addze r8, r4
    li r5, 0x5dcc
    slwi r9, r8, 11
    li r4, 0x5f0c
    mullw r7, r0, r9
    extrwi r0, r8, 1, 11
    stw r6, 0x60(r30)
    add r0, r0, r9
    stw r5, 0x58(r30)
    srawi r5, r0, 1
    addi r0, r5, 0x800
    stw r7, 0x64(r30)
    stw r0, 0x5c(r30)
    stw r4, 0x48(r30)
    stw r3, 0x4c(r30)
L_801E2930:
    lwz r0, 0x0(r30)
    cmpwi r0, 0x0
    beq L_801E294C
    li r0, 0x0
    stw r0, 0x54(r30)
    stw r0, 0x50(r30)
    b L_801E29F4
L_801E294C:
    lwz r0, 0x24(r16)
    lwz r14, 0x10(r16)
    cmpwi r0, 0x4
    lwz r20, 0x8(r16)
    lwz r19, 0xc(r16)
    bge L_801E296C
    cmpwi r0, 0x0
    bge L_801E2978
L_801E296C:
    addi r3, r31, 0x41c
    crxor 6, 6, 6
    bl fn_801E0538
L_801E2978:
    addi r3, r20, 0xf
    addi r0, r19, 0xf
    srawi r3, r3, 4
    addze r3, r3
    slwi r6, r3, 4
    srawi r0, r0, 4
    addze r5, r0
    extrwi r0, r3, 1, 4
    addi r3, r6, 0x1f
    srawi r4, r3, 5
    slwi r7, r5, 4
    extrwi r3, r5, 1, 4
    add r0, r0, r6
    addze r5, r4
    add r3, r3, r7
    srawi r4, r3, 1
    slwi r5, r5, 5
    srawi r3, r0, 1
    addi r0, r3, 0x1f
    srawi r0, r0, 5
    addze r0, r0
    slwi r0, r0, 5
    mullw r0, r4, r0
    slwi r3, r0, 1
    mullw r0, r7, r5
    addi r3, r3, 0x20
    add r3, r0, r3
    mullw r0, r14, r3
    slwi r3, r3, 1
    stw r3, 0x54(r30)
    stw r0, 0x50(r30)
L_801E29F4:
    lwz r0, 0x210(r15)
    lwz r4, 0x58(r30)
    lwz r3, 0x5c(r30)
    cmpwi r0, 0x20
    lwz r0, 0x60(r30)
    add r3, r3, r4
    addi r14, r3, 0x20
    add r14, r0, r14
    blt L_801E2A2C
    addi r3, r31, 0x6c
    crxor 6, 6, 6
    bl fn_801E0538
    li r28, 0x0
    b L_801E2AC0
L_801E2A2C:
    cmpwi r14, 0x0
    bge L_801E2A3C
    li r28, 0x0
    b L_801E2AC0
L_801E2A3C:
    lwz r0, 0x200(r15)
    cmplwi r0, 0x0
    beq L_801E2A80
    lwz r3, 0x20c(r15)
    lwz r0, 0x204(r15)
    add r3, r3, r14
    cmplw r3, r0
    ble L_801E2A64
    li r3, 0x0
    b L_801E2A98
L_801E2A64:
    lwz r3, 0x208(r15)
    add r0, r3, r14
    stw r0, 0x208(r15)
    lwz r0, 0x20c(r15)
    add r0, r0, r14
    stw r0, 0x20c(r15)
    b L_801E2A98
L_801E2A80:
    bl fn_801E420C
    lwz r12, 0x28(r3)
    mr r4, r14
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
L_801E2A98:
    cmplwi r3, 0x0
    beq L_801E2ABC
    lwz r0, 0x210(r15)
    slwi r0, r0, 2
    add r4, r15, r0
    stw r3, 0x214(r4)
    lwz r4, 0x210(r15)
    addi r0, r4, 0x1
    stw r0, 0x210(r15)
L_801E2ABC:
    mr r28, r3
L_801E2AC0:
    lwz r0, 0x210(r15)
    lwz r3, 0x64(r30)
    cmpwi r0, 0x20
    addi r14, r3, 0x40
    blt L_801E2AE8
    addi r3, r31, 0x6c
    crxor 6, 6, 6
    bl fn_801E0538
    li r27, 0x0
    b L_801E2B7C
L_801E2AE8:
    cmpwi r14, 0x0
    bge L_801E2AF8
    li r27, 0x0
    b L_801E2B7C
L_801E2AF8:
    lwz r0, 0x200(r15)
    cmplwi r0, 0x0
    beq L_801E2B3C
    lwz r3, 0x20c(r15)
    lwz r0, 0x204(r15)
    add r3, r3, r14
    cmplw r3, r0
    ble L_801E2B20
    li r3, 0x0
    b L_801E2B54
L_801E2B20:
    lwz r3, 0x208(r15)
    add r0, r3, r14
    stw r0, 0x208(r15)
    lwz r0, 0x20c(r15)
    add r0, r0, r14
    stw r0, 0x20c(r15)
    b L_801E2B54
L_801E2B3C:
    bl fn_801E420C
    lwz r12, 0x28(r3)
    mr r4, r14
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
L_801E2B54:
    cmplwi r3, 0x0
    beq L_801E2B78
    lwz r0, 0x210(r15)
    slwi r0, r0, 2
    add r4, r15, r0
    stw r3, 0x214(r4)
    lwz r4, 0x210(r15)
    addi r0, r4, 0x1
    stw r0, 0x210(r15)
L_801E2B78:
    mr r27, r3
L_801E2B7C:
    mr r3, r15
    mr r4, r16
    addi r5, r1, 0x8
    bl fn_801E3664
    lwz r0, 0x24(r16)
    mr r14, r3
    lwz r19, 0x10(r16)
    li r26, 0x0
    cmpwi r0, 0x4
    lwz r22, 0x8(r16)
    lwz r20, 0xc(r16)
    bge L_801E2BB4
    cmpwi r0, 0x0
    bge L_801E2BC0
L_801E2BB4:
    addi r3, r31, 0x41c
    crxor 6, 6, 6
    bl fn_801E0538
L_801E2BC0:
    addi r0, r22, 0xf
    lwz r3, 0x0(r30)
    srawi r4, r0, 4
    addi r0, r20, 0xf
    addze r4, r4
    cmpwi r3, 0x0
    slwi r7, r4, 4
    srawi r0, r0, 4
    addze r5, r0
    extrwi r4, r4, 1, 4
    addi r0, r7, 0x1f
    srawi r6, r0, 5
    slwi r0, r5, 4
    extrwi r5, r5, 1, 4
    add r4, r4, r7
    addze r6, r6
    add r5, r5, r0
    srawi r5, r5, 1
    slwi r6, r6, 5
    srawi r4, r4, 1
    addi r4, r4, 0x1f
    srawi r4, r4, 5
    addze r4, r4
    slwi r4, r4, 5
    mullw r4, r5, r4
    slwi r4, r4, 1
    mullw r0, r0, r6
    addi r22, r4, 0x20
    add r22, r0, r22
    beq L_801E2C94
    addi r0, r19, 0x2
    cmpw r3, r0
    blt L_801E2C50
    lwz r0, 0x4(r30)
    cmpw r0, r22
    bge L_801E2C58
L_801E2C50:
    li r26, -0x1
    b L_801E2D74
L_801E2C58:
    addi r3, r30, 0x8
    addi r4, r1, 0x10
    mtctr r19
    cmpwi r19, 0x0
    ble L_801E2D74
L_801E2C6C:
    lwz r0, 0x8(r3)
    stw r0, 0x0(r4)
    lwz r0, 0x0(r4)
    cmplwi r0, 0x0
    bne L_801E2C84
    li r26, -0x1
L_801E2C84:
    addi r3, r3, 0x4
    addi r4, r4, 0x4
    bdnz L_801E2C6C
    b L_801E2D74
L_801E2C94:
    addi r20, r1, 0x10
    li r23, 0x0
    b L_801E2D6C
L_801E2CA0:
    lwz r0, 0x210(r15)
    cmpwi r0, 0x20
    blt L_801E2CC0
    addi r3, r31, 0x6c
    crxor 6, 6, 6
    bl fn_801E0538
    li r3, 0x0
    b L_801E2D50
L_801E2CC0:
    cmpwi r22, 0x0
    bge L_801E2CD0
    li r3, 0x0
    b L_801E2D50
L_801E2CD0:
    lwz r0, 0x200(r15)
    cmplwi r0, 0x0
    beq L_801E2D14
    lwz r3, 0x20c(r15)
    lwz r0, 0x204(r15)
    add r3, r3, r22
    cmplw r3, r0
    ble L_801E2CF8
    li r3, 0x0
    b L_801E2D2C
L_801E2CF8:
    lwz r3, 0x208(r15)
    add r0, r3, r22
    stw r0, 0x208(r15)
    lwz r0, 0x20c(r15)
    add r0, r0, r22
    stw r0, 0x20c(r15)
    b L_801E2D2C
L_801E2D14:
    bl fn_801E420C
    lwz r12, 0x28(r3)
    mr r4, r22
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
L_801E2D2C:
    cmplwi r3, 0x0
    beq L_801E2D50
    lwz r0, 0x210(r15)
    slwi r4, r0, 2
    addi r0, r4, 0x214
    stwx r3, r15, r0
    lwz r4, 0x210(r15)
    addi r0, r4, 0x1
    stw r0, 0x210(r15)
L_801E2D50:
    stw r3, 0x0(r20)
    lwz r0, 0x0(r20)
    cmplwi r0, 0x0
    bne L_801E2D64
    li r26, -0x1
L_801E2D64:
    addi r20, r20, 0x4
    addi r23, r23, 0x1
L_801E2D6C:
    cmpw r23, r19
    blt L_801E2CA0
L_801E2D74:
    cmpwi r21, 0x4
    beq L_801E2D98
    bge L_801E2D98
    cmpwi r21, 0x2
    bge L_801E2D90
    b L_801E2D98
    b L_801E2D98
L_801E2D90:
    li r0, 0x0
    b L_801E2D9C
L_801E2D98:
    li r0, 0x1
L_801E2D9C:
    cmpwi r0, 0x1
    bne L_801E2F18
    lwz r0, 0x210(r15)
    lwz r19, 0x48(r30)
    cmpwi r0, 0x20
    blt L_801E2DC8
    addi r3, r31, 0x6c
    crxor 6, 6, 6
    bl fn_801E0538
    li r3, 0x0
    b L_801E2E58
L_801E2DC8:
    cmpwi r19, 0x0
    bge L_801E2DD8
    li r3, 0x0
    b L_801E2E58
L_801E2DD8:
    lwz r0, 0x200(r15)
    cmplwi r0, 0x0
    beq L_801E2E1C
    lwz r3, 0x20c(r15)
    lwz r0, 0x204(r15)
    add r3, r3, r19
    cmplw r3, r0
    ble L_801E2E00
    li r3, 0x0
    b L_801E2E34
L_801E2E00:
    lwz r3, 0x208(r15)
    add r0, r3, r19
    stw r0, 0x208(r15)
    lwz r0, 0x20c(r15)
    add r0, r0, r19
    stw r0, 0x20c(r15)
    b L_801E2E34
L_801E2E1C:
    bl fn_801E420C
    lwz r12, 0x28(r3)
    mr r4, r19
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
L_801E2E34:
    cmplwi r3, 0x0
    beq L_801E2E58
    lwz r0, 0x210(r15)
    slwi r0, r0, 2
    add r4, r15, r0
    stw r3, 0x214(r4)
    lwz r4, 0x210(r15)
    addi r0, r4, 0x1
    stw r0, 0x210(r15)
L_801E2E58:
    lwz r0, 0x210(r15)
    mr r20, r3
    lwz r19, 0x4c(r30)
    cmpwi r0, 0x20
    blt L_801E2E80
    addi r3, r31, 0x6c
    crxor 6, 6, 6
    bl fn_801E0538
    li r3, 0x0
    b L_801E2F10
L_801E2E80:
    cmpwi r19, 0x0
    bge L_801E2E90
    li r3, 0x0
    b L_801E2F10
L_801E2E90:
    lwz r0, 0x200(r15)
    cmplwi r0, 0x0
    beq L_801E2ED4
    lwz r3, 0x20c(r15)
    lwz r0, 0x204(r15)
    add r3, r3, r19
    cmplw r3, r0
    ble L_801E2EB8
    li r3, 0x0
    b L_801E2EEC
L_801E2EB8:
    lwz r3, 0x208(r15)
    add r0, r3, r19
    stw r0, 0x208(r15)
    lwz r0, 0x20c(r15)
    add r0, r0, r19
    stw r0, 0x20c(r15)
    b L_801E2EEC
L_801E2ED4:
    bl fn_801E420C
    lwz r12, 0x28(r3)
    mr r4, r19
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
L_801E2EEC:
    cmplwi r3, 0x0
    beq L_801E2F10
    lwz r0, 0x210(r15)
    slwi r0, r0, 2
    add r4, r15, r0
    stw r3, 0x214(r4)
    lwz r4, 0x210(r15)
    addi r0, r4, 0x1
    stw r0, 0x210(r15)
L_801E2F10:
    mr r19, r3
    b L_801E2F20
L_801E2F18:
    li r20, 0x0
    li r19, 0x0
L_801E2F20:
    lwz r0, 0x210(r15)
    cmpwi r0, 0x20
    blt L_801E2F40
    addi r3, r31, 0x6c
    crxor 6, 6, 6
    bl fn_801E0538
    li r25, 0x0
    b L_801E2FC4
L_801E2F40:
    lwz r0, 0x200(r15)
    cmplwi r0, 0x0
    beq L_801E2F84
    lwz r3, 0x20c(r15)
    lwz r0, 0x204(r15)
    addi r3, r3, 0x800
    cmplw r3, r0
    ble L_801E2F68
    li r3, 0x0
    b L_801E2F9C
L_801E2F68:
    lwz r3, 0x208(r15)
    addi r0, r3, 0x800
    stw r0, 0x208(r15)
    lwz r4, 0x20c(r15)
    addi r0, r4, 0x800
    stw r0, 0x20c(r15)
    b L_801E2F9C
L_801E2F84:
    bl fn_801E420C
    lwz r12, 0x28(r3)
    li r4, 0x800
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
L_801E2F9C:
    cmplwi r3, 0x0
    beq L_801E2FC0
    lwz r0, 0x210(r15)
    slwi r0, r0, 2
    add r4, r15, r0
    stw r3, 0x214(r4)
    lwz r4, 0x210(r15)
    addi r0, r4, 0x1
    stw r0, 0x210(r15)
L_801E2FC0:
    mr r25, r3
L_801E2FC4:
    lwz r0, 0x210(r15)
    li r3, 0x4000
    cmpwi r0, 0x20
    blt L_801E2FE8
    addi r3, r31, 0x6c
    crxor 6, 6, 6
    bl fn_801E0538
    li r24, 0x0
    b L_801E307C
L_801E2FE8:
    cmpwi r3, 0x0
    bge L_801E2FF8
    li r24, 0x0
    b L_801E307C
L_801E2FF8:
    lwz r0, 0x200(r15)
    cmplwi r0, 0x0
    beq L_801E303C
    lwz r3, 0x20c(r15)
    lwz r0, 0x204(r15)
    addi r3, r3, 0x4000
    cmplw r3, r0
    ble L_801E3020
    li r3, 0x0
    b L_801E3054
L_801E3020:
    lwz r3, 0x208(r15)
    addi r0, r3, 0x4000
    stw r0, 0x208(r15)
    lwz r4, 0x20c(r15)
    addi r0, r4, 0x4000
    stw r0, 0x20c(r15)
    b L_801E3054
L_801E303C:
    bl fn_801E420C
    lwz r12, 0x28(r3)
    li r4, 0x4000
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
L_801E3054:
    cmplwi r3, 0x0
    beq L_801E3078
    lwz r0, 0x210(r15)
    slwi r0, r0, 2
    add r4, r15, r0
    stw r3, 0x214(r4)
    lwz r4, 0x210(r15)
    addi r0, r4, 0x1
    stw r0, 0x210(r15)
L_801E3078:
    mr r24, r3
L_801E307C:
    lwz r0, 0x210(r15)
    li r3, 0x700
    cmpwi r0, 0x20
    blt L_801E30A0
    addi r3, r31, 0x6c
    crxor 6, 6, 6
    bl fn_801E0538
    li r23, 0x0
    b L_801E3134
L_801E30A0:
    cmpwi r3, 0x0
    bge L_801E30B0
    li r23, 0x0
    b L_801E3134
L_801E30B0:
    lwz r0, 0x200(r15)
    cmplwi r0, 0x0
    beq L_801E30F4
    lwz r3, 0x20c(r15)
    lwz r0, 0x204(r15)
    addi r3, r3, 0x700
    cmplw r3, r0
    ble L_801E30D8
    li r3, 0x0
    b L_801E310C
L_801E30D8:
    lwz r3, 0x208(r15)
    addi r0, r3, 0x700
    stw r0, 0x208(r15)
    lwz r4, 0x20c(r15)
    addi r0, r4, 0x700
    stw r0, 0x20c(r15)
    b L_801E310C
L_801E30F4:
    bl fn_801E420C
    lwz r12, 0x28(r3)
    li r4, 0x700
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
L_801E310C:
    cmplwi r3, 0x0
    beq L_801E3130
    lwz r0, 0x210(r15)
    slwi r0, r0, 2
    add r4, r15, r0
    stw r3, 0x214(r4)
    lwz r4, 0x210(r15)
    addi r0, r4, 0x1
    stw r0, 0x210(r15)
L_801E3130:
    mr r23, r3
L_801E3134:
    lwz r0, 0x210(r15)
    cmpwi r0, 0x20
    blt L_801E3154
    addi r3, r31, 0x6c
    crxor 6, 6, 6
    bl fn_801E0538
    li r22, 0x0
    b L_801E31D8
L_801E3154:
    lwz r0, 0x200(r15)
    cmplwi r0, 0x0
    beq L_801E3198
    lwz r3, 0x20c(r15)
    lwz r0, 0x204(r15)
    addi r3, r3, 0x100
    cmplw r3, r0
    ble L_801E317C
    li r3, 0x0
    b L_801E31B0
L_801E317C:
    lwz r3, 0x208(r15)
    addi r0, r3, 0x100
    stw r0, 0x208(r15)
    lwz r4, 0x20c(r15)
    addi r0, r4, 0x100
    stw r0, 0x20c(r15)
    b L_801E31B0
L_801E3198:
    bl fn_801E420C
    lwz r12, 0x28(r3)
    li r4, 0x100
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
L_801E31B0:
    cmplwi r3, 0x0
    beq L_801E31D4
    lwz r0, 0x210(r15)
    slwi r0, r0, 2
    add r4, r15, r0
    stw r3, 0x214(r4)
    lwz r4, 0x210(r15)
    addi r0, r4, 0x1
    stw r0, 0x210(r15)
L_801E31D4:
    mr r22, r3
L_801E31D8:
    cmplwi r28, 0x0
    beq L_801E3218
    cmplwi r27, 0x0
    beq L_801E3218
    cmpwi r14, 0x0
    bne L_801E3218
    cmpwi r26, 0x0
    bne L_801E3218
    cmplwi r25, 0x0
    beq L_801E3218
    cmplwi r24, 0x0
    beq L_801E3218
    cmplwi r22, 0x0
    beq L_801E3218
    cmplwi r23, 0x0
    bne L_801E328C
L_801E3218:
    addi r3, r31, 0x444
    crxor 6, 6, 6
    bl fn_801E0538
    li r17, 0x0
    mr r14, r17
L_801E322C:
    subfic r0, r17, 0x1f
    slwi r3, r0, 2
    addi r18, r3, 0x214
    lwzx r16, r15, r18
    cmplwi r16, 0x0
    beq L_801E3278
    lwz r0, 0x200(r15)
    cmplwi r0, 0x0
    bne L_801E3268
    bl fn_801E420C
    lwz r12, 0x2c(r3)
    mr r4, r16
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
L_801E3268:
    lwz r3, 0x210(r15)
    subi r0, r3, 0x1
    stw r0, 0x210(r15)
    stwx r14, r15, r18
L_801E3278:
    addi r17, r17, 0x1
    cmpwi r17, 0x20
    blt L_801E322C
    li r3, 0x0
    b L_801E3650
L_801E328C:
    cmpwi r21, 0x4
    beq L_801E32B0
    bge L_801E32B0
    cmpwi r21, 0x2
    bge L_801E32A8
    b L_801E32B0
    b L_801E32B0
L_801E32A8:
    li r0, 0x0
    b L_801E32B4
L_801E32B0:
    li r0, 0x1
L_801E32B4:
    cmpwi r0, 0x1
    bne L_801E3340
    cmplwi r20, 0x0
    beq L_801E32CC
    cmplwi r19, 0x0
    bne L_801E3340
L_801E32CC:
    addi r3, r31, 0x460
    crxor 6, 6, 6
    bl fn_801E0538
    li r17, 0x0
    mr r14, r17
L_801E32E0:
    subfic r0, r17, 0x1f
    slwi r3, r0, 2
    addi r18, r3, 0x214
    lwzx r16, r15, r18
    cmplwi r16, 0x0
    beq L_801E332C
    lwz r0, 0x200(r15)
    cmplwi r0, 0x0
    bne L_801E331C
    bl fn_801E420C
    lwz r12, 0x2c(r3)
    mr r4, r16
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
L_801E331C:
    lwz r3, 0x210(r15)
    subi r0, r3, 0x1
    stw r0, 0x210(r15)
    stwx r14, r15, r18
L_801E332C:
    addi r17, r17, 0x1
    cmpwi r17, 0x20
    blt L_801E32E0
    li r3, 0x0
    b L_801E3650
L_801E3340:
    addi r0, r27, 0x3f
    cmpwi r21, 0x2
    clrrwi r0, r0, 6
    addi r6, r29, 0x110
    stw r0, 0x68(r30)
    addi r4, r29, 0x134
    li r5, 0x0
    lwz r3, 0x8(r16)
    lwz r0, 0xc(r16)
    srwi r7, r3, 31
    add r8, r7, r3
    srwi r7, r0, 31
    srawi r8, r8, 1
    stw r3, 0x8(r6)
    addi r8, r8, 0x1f
    add r7, r7, r0
    srawi r8, r8, 5
    stw r0, 0xc(r6)
    addze r8, r8
    slwi r8, r8, 5
    srawi r7, r7, 1
    stw r8, 0x110(r29)
    stw r7, 0x4(r6)
    stw r5, 0x10(r6)
    stw r3, 0x14(r6)
    stw r0, 0x18(r6)
    stw r18, 0x1c(r6)
    stw r5, 0x20(r6)
    stw r20, 0x8(r4)
    stw r19, 0x18(r4)
    beq L_801E3428
    bge L_801E33CC
    cmpwi r21, 0x1
    bge L_801E33D8
    b L_801E34C0
L_801E33CC:
    cmpwi r21, 0x4
    bge L_801E34C0
    b L_801E3474
L_801E33D8:
    li r0, 0x8
    addi r5, r1, 0x4c
    addi r4, r29, 0x40
    mtctr r0
L_801E33E8:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r5)
    stwu r0, 0x8(r5)
    bdnz L_801E33E8
    lwz r0, 0x4(r4)
    stw r0, 0x4(r5)
    lwz r0, 0x68(r30)
    stw r0, 0x1d8(r15)
    lwz r3, 0x150(r29)
    lwz r0, 0x64(r30)
    subf r0, r3, r0
    stw r0, 0x1dc(r15)
    lwz r0, 0x150(r29)
    stw r0, 0x1e0(r15)
    b L_801E34C0
L_801E3428:
    li r0, 0x8
    addi r5, r1, 0x4c
    addi r4, r29, 0x84
    mtctr r0
L_801E3438:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r5)
    stwu r0, 0x8(r5)
    bdnz L_801E3438
    lwz r3, 0x4(r4)
    li r0, 0x800
    stw r3, 0x4(r5)
    lwz r3, 0x68(r30)
    stw r3, 0x1d8(r15)
    lwz r3, 0x64(r30)
    subi r3, r3, 0x800
    stw r3, 0x1dc(r15)
    stw r0, 0x1e0(r15)
    b L_801E34C0
L_801E3474:
    li r0, 0x8
    addi r5, r1, 0x4c
    addi r4, r29, 0xc8
    mtctr r0
L_801E3484:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r5)
    stwu r0, 0x8(r5)
    bdnz L_801E3484
    lwz r0, 0x4(r4)
    stw r0, 0x4(r5)
    lwz r0, 0x68(r30)
    stw r0, 0x1d8(r15)
    lwz r3, 0x150(r29)
    lwz r0, 0x64(r30)
    subf r0, r3, r0
    stw r0, 0x1dc(r15)
    lwz r0, 0x150(r29)
    stw r0, 0x1e0(r15)
L_801E34C0:
    lwz r3, 0x60(r30)
    lwz r4, 0x150(r29)
    cmpwi r3, 0x0
    stw r4, 0x78(r1)
    beq L_801E34E8
    divw r0, r3, r4
    mullw r0, r0, r4
    subf r0, r0, r3
    subf r0, r0, r3
    stw r0, 0x60(r30)
L_801E34E8:
    lwz r0, 0x24(r16)
    cmpwi r0, 0x2
    beq L_801E3524
    bge L_801E3508
    cmpwi r0, 0x0
    beq L_801E3514
    bge L_801E351C
    b L_801E3534
L_801E3508:
    cmpwi r0, 0x4
    bge L_801E3534
    b L_801E352C
L_801E3514:
    li r9, 0x3
    b L_801E3544
L_801E351C:
    li r9, 0x1
    b L_801E3544
L_801E3524:
    li r9, 0x2
    b L_801E3544
L_801E352C:
    li r9, 0x3
    b L_801E3544
L_801E3534:
    addi r3, r31, 0x41c
    crxor 6, 6, 6
    bl fn_801E0538
    li r9, 0x3
L_801E3544:
    lwz r0, 0x58(r30)
    li r6, 0x4000
    lwz r8, 0x60(r30)
    addi r3, r29, 0x110
    lwz r7, 0x5c(r30)
    addi r4, r1, 0x8
    stw r0, 0x60(r1)
    addi r5, r1, 0x10
    lwz r0, 0x94(r1)
    stw r28, 0x54(r1)
    stw r8, 0x58(r1)
    stw r7, 0x5c(r1)
    stw r18, 0x7c(r1)
    stw r0, 0x80(r1)
    stw r17, 0x84(r1)
    stw r9, 0x88(r1)
    stw r24, 0x8c(r1)
    stw r6, 0x90(r1)
    bl fn_801D5DC8
    cmpwi r21, 0x1
    beq L_801E35A0
    blt L_801E35A8
    b L_801E35A8
L_801E35A0:
    addi r3, r29, 0x134
    bl fn_801CBF9C
L_801E35A8:
    addi r3, r1, 0x50
    li r4, 0x0
    bl fn_801D76D0
    mr. r14, r3
    bne L_801E35D8
    li r3, -0x131
    bl fn_801E3E14
    addi r3, r31, 0x47c
    crxor 6, 6, 6
    bl fn_801E0538
    li r3, 0x0
    b L_801E3650
L_801E35D8:
    lis r4, fn_801E3C5C@ha
    mr r5, r15
    addi r4, r4, fn_801E3C5C@l
    bl fn_801CEA70
    cmpwi r3, 0x0
    beq L_801E360C
    li r3, -0x12f
    bl fn_801E3E14
    addi r3, r31, 0x4a8
    crxor 6, 6, 6
    bl fn_801E0538
    li r3, 0x0
    b L_801E3650
L_801E360C:
    stw r22, 0x1b8(r15)
    li r0, 0x100
    li r6, 0x40
    li r5, 0x0
    stw r0, 0x1bc(r15)
    addi r7, r15, 0x164
    addi r4, r25, 0x40
    li r0, 0x7c0
    stw r25, 0x180(r15)
    mr r3, r14
    stw r6, 0x184(r15)
    stw r5, 0x188(r15)
    stw r5, 0x18c(r15)
    stw r4, 0x164(r15)
    stw r0, 0x168(r15)
    stw r6, 0x16c(r15)
    stw r7, 0x17c(r15)
L_801E3650:
    lmw r14, 0x98(r1)
    lwz r0, 0xe4(r1)
    mtlr r0
    addi r1, r1, 0xe0
    blr
}


asm void fn_801E3664(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r8, lbl_8037F040@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
    mr r29, r5
    stw r28, 0x10(r1)
    mr r28, r3
    lwz r7, 0x8(r4)
    lwz r6, 0xc(r4)
    addi r4, r8, lbl_8037F040@l
    addi r7, r7, 0xf
    lwz r0, 0x0(r4)
    srawi r7, r7, 4
    addi r6, r6, 0xf
    addze r7, r7
    cmpwi r0, 0x0
    srawi r6, r6, 4
    addze r9, r6
    slwi r10, r7, 4
    extrwi r6, r7, 1, 4
    addi r7, r10, 0x1f
    slwi r11, r9, 4
    srawi r8, r7, 5
    add r3, r6, r10
    extrwi r7, r9, 1, 4
    addze r6, r8
    add r5, r7, r11
    srawi r5, r5, 1
    slwi r6, r6, 5
    srawi r3, r3, 1
    addi r3, r3, 0x1f
    srawi r3, r3, 5
    addze r3, r3
    slwi r3, r3, 5
    mullw r3, r5, r3
    slwi r3, r3, 1
    mullw r5, r11, r6
    addi r31, r3, 0x20
    add r31, r5, r31
    beq L_801E3758
    cmpwi r0, 0x2
    blt L_801E372C
    lwz r0, 0x4(r4)
    cmpw r0, r31
    blt L_801E372C
    bge L_801E3740
L_801E372C:
    li r0, 0x0
    li r30, -0x1
    stw r0, 0x0(r29)
    stw r0, 0x4(r29)
    b L_801E38C8
L_801E3740:
    lwz r0, 0x8(r4)
    addi r3, r4, 0x8
    stw r0, 0x0(r29)
    lwz r0, 0x4(r3)
    stw r0, 0x4(r29)
    b L_801E38C8
L_801E3758:
    lwz r0, 0x210(r28)
    cmpwi r0, 0x20
    blt L_801E377C
    lis r3, lbl_8021B1BC@ha
    addi r3, r3, lbl_8021B1BC@l
    crxor 6, 6, 6
    bl fn_801E0538
    li r3, 0x0
    b L_801E380C
L_801E377C:
    cmpwi r31, 0x0
    bge L_801E378C
    li r3, 0x0
    b L_801E380C
L_801E378C:
    lwz r0, 0x200(r28)
    cmplwi r0, 0x0
    beq L_801E37D0
    lwz r3, 0x20c(r28)
    lwz r0, 0x204(r28)
    add r3, r3, r31
    cmplw r3, r0
    ble L_801E37B4
    li r3, 0x0
    b L_801E37E8
L_801E37B4:
    lwz r3, 0x208(r28)
    add r0, r3, r31
    stw r0, 0x208(r28)
    lwz r0, 0x20c(r28)
    add r0, r0, r31
    stw r0, 0x20c(r28)
    b L_801E37E8
L_801E37D0:
    bl fn_801E420C
    lwz r12, 0x28(r3)
    mr r4, r31
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
L_801E37E8:
    cmplwi r3, 0x0
    beq L_801E380C
    lwz r0, 0x210(r28)
    slwi r0, r0, 2
    add r4, r28, r0
    stw r3, 0x214(r4)
    lwz r4, 0x210(r28)
    addi r0, r4, 0x1
    stw r0, 0x210(r28)
L_801E380C:
    stw r3, 0x0(r29)
    lwz r0, 0x210(r28)
    cmpwi r0, 0x20
    blt L_801E3834
    lis r3, lbl_8021B1BC@ha
    addi r3, r3, lbl_8021B1BC@l
    crxor 6, 6, 6
    bl fn_801E0538
    li r3, 0x0
    b L_801E38C4
L_801E3834:
    cmpwi r31, 0x0
    bge L_801E3844
    li r3, 0x0
    b L_801E38C4
L_801E3844:
    lwz r0, 0x200(r28)
    cmplwi r0, 0x0
    beq L_801E3888
    lwz r3, 0x20c(r28)
    lwz r0, 0x204(r28)
    add r3, r3, r31
    cmplw r3, r0
    ble L_801E386C
    li r3, 0x0
    b L_801E38A0
L_801E386C:
    lwz r3, 0x208(r28)
    add r0, r3, r31
    stw r0, 0x208(r28)
    lwz r0, 0x20c(r28)
    add r0, r0, r31
    stw r0, 0x20c(r28)
    b L_801E38A0
L_801E3888:
    bl fn_801E420C
    lwz r12, 0x28(r3)
    mr r4, r31
    lwz r3, 0x30(r3)
    mtctr r12
    bctrl
L_801E38A0:
    cmplwi r3, 0x0
    beq L_801E38C4
    lwz r0, 0x210(r28)
    slwi r0, r0, 2
    add r4, r28, r0
    stw r3, 0x214(r4)
    lwz r4, 0x210(r28)
    addi r0, r4, 0x1
    stw r0, 0x210(r28)
L_801E38C4:
    stw r3, 0x4(r29)
L_801E38C8:
    lwz r0, 0x0(r29)
    cmplwi r0, 0x0
    beq L_801E38E0
    lwz r0, 0x4(r29)
    cmplwi r0, 0x0
    bne L_801E38E4
L_801E38E0:
    li r30, -0x1
L_801E38E4:
    lwz r0, 0x24(r1)
    mr r3, r30
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

