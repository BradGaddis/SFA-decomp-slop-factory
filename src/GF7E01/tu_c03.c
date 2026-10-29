/*
 * tu_c03 -- Star Fox: Assault (GF7E01) main.dol
 *
 * Slices/tables for the 2D sprite/particle renderer: a set of palette and
 * tile-descriptor tables initialised at startup, plus the per-object
 * surface/row address setup shared by the four drawing entry points.
 *
 * Reconstructed from build/GF7E01/asm/tu_c03.s.  Builds byte-exactly with
 * GC/1.3, -O4,p, -opt nopropagation.
 */
#include "types.h"

/* .bss tables owned by this translation unit's data split. */
extern u8 lbl_8036AB10[];
extern u8 lbl_8036AD10[];
extern u8 lbl_8036B110[];
extern u8 lbl_8036B510[];
extern u8 lbl_8036B590[];
extern u8 lbl_8036BA10[];
extern u8 lbl_8036BA50[];
extern u8 lbl_8036BB50[];
extern u8 lbl_8036BBD0[];
extern u8 lbl_8036BC10[];
extern u8 lbl_8036BC50[];
extern u8 lbl_8036BD50[];
extern u8 lbl_8036BD90[];
extern u8 lbl_8036BE90[];
extern u8 lbl_8036BF10[];
extern u8 lbl_8036C168[];
extern u8 lbl_8036C188[];
extern u8 lbl_8021A248[];
extern u8 lbl_8021A2F8[];

#define F(p, off, type) (*(type *)((u8 *)(p) + (off)))

extern void fn_801BBC70(u32 *ofs, u8 *desc, u8 *desc2);
extern void fn_801BC994(u8 *obj, u32 tex, u32 *ofs, u8 *desc, u8 *desc2);
extern void fn_801BC320(u8 *dst, u8 *rect, s32 count);
extern void fn_801BC718(u8 *dst, u8 *rect, s32 count);
extern void fn_801BCD74(u8 *src, u32 *rows, s32 unused);
extern void fn_801DF4C0(void *dst, const void *src, u32 n);

/* ------------------------------------------------------------------------ */
/* 0x801B8AF8 -- 64-entry 32-bit texture-format descriptor table.            */
/* ------------------------------------------------------------------------ */
void fn_801B8AF8(void)
{
    u32 *p = (u32 *)lbl_8036AB10;
    s32 i;

    for (i = 0; i < 4; i++)
        *p++ = 0x00000000;
    for (i = 0; i < 4; i++)
        *p++ = 0x00064040;
    for (i = 0; i < 2; i++)
        *p++ = 0x00080202;
    for (i = 0; i < 2; i++)
        *p++ = 0x00080109;
    for (i = 0; i < 2; i++)
        *p++ = 0x00080400;
    for (i = 0; i < 2; i++)
        *p++ = 0x00080108;
    for (i = 0; i < 4; i++)
        *p++ = 0x00070107;
    for (i = 0; i < 4; i++)
        *p++ = 0x00070106;
    for (i = 0; i < 4; i++)
        *p++ = 0x00070201;
    for (i = 0; i < 4; i++)
        *p++ = 0x00070105;
    *p++ = 0x0009010D;
    *p++ = 0x00090600;
    *p++ = 0x0009010C;
    *p++ = 0x0009010B;
    *p++ = 0x00090203;
    *p++ = 0x00090301;
    *p++ = 0x00090500;
    *p++ = 0x0009010A;
    for (i = 0; i < 8; i++)
        *p++ = 0x00060300;
    for (i = 0; i < 8; i++)
        *p++ = 0x00060104;
    for (i = 0; i < 8; i++)
        *p++ = 0x00060103;
    for (i = 0; i < 16; i++)
        *p++ = 0x00050200;
    for (i = 0; i < 16; i++)
        *p++ = 0x00050102;
    for (i = 0; i < 32; i++)
        *p++ = 0x00040101;
}

/* ------------------------------------------------------------------------ */
/* 0x801B8DC0 -- 1 KB byte table, 12 uniform bands.                          */
/* ------------------------------------------------------------------------ */
void fn_801B8DC0(void)
{
    s8 *p = (s8 *)lbl_8036AD10;
    s32 i;

    for (i = 0; i < 0x100; i++)
        *p++ = 0x02;
    for (i = 0; i < 0x100; i++)
        *p++ = 0x12;
    for (i = 0; i < 0x100; i++)
        *p++ = 0x22;
    for (i = 0; i < 0x80; i++)
        *p++ = 0x33;
    for (i = 0; i < 0x40; i++)
        *p++ = 0x44;
    for (i = 0; i < 0x20; i++)
        *p++ = 0x55;
    for (i = 0; i < 0x10; i++)
        *p++ = 0x66;
    for (i = 0; i < 8; i++)
        *p++ = 0x77;
    for (i = 0; i < 4; i++)
        *p++ = -0x78;
    for (i = 0; i < 2; i++)
        *p++ = -0x67;
    *p++ = -0x56;
    *p++ = -0x46;
}

/* ------------------------------------------------------------------------ */
/* 0x801B922C -- 1 KB byte table, mirrored ramp.                            */
/* ------------------------------------------------------------------------ */
void fn_801B922C(void)
{
    s8 *p = (s8 *)lbl_8036B110;
    s32 i;

    for (i = 0; i < 0x100; i++)
        *p++ = 0x12;
    for (i = 0; i < 0x100; i++)
        *p++ = 0x22;
    for (i = 0; i < 0x80; i++)
        *p++ = 0x03;
    for (i = 0; i < 0x80; i++)
        *p++ = 0x33;
    for (i = 0; i < 0x80; i++)
        *p++ = 0x43;
    for (i = 0; i < 0x40; i++)
        *p++ = 0x54;
    for (i = 0; i < 0x20; i++)
        *p++ = 0x65;
    for (i = 0; i < 0x10; i++)
        *p++ = 0x76;
    for (i = 0; i < 8; i++)
        *p++ = -0x79;
    for (i = 0; i < 4; i++)
        *p++ = -0x68;
    for (i = 0; i < 2; i++)
        *p++ = -0x57;
    for (i = 0; i < 2; i++)
        *p++ = -0x47;
}

/* ------------------------------------------------------------------------ */
/* 0x801B9734 -- 128-byte byte table.                                       */
/* ------------------------------------------------------------------------ */
void fn_801B9734(void)
{
    s8 *p = (s8 *)lbl_8036B510;
    s32 i;

    for (i = 0; i < 0x20; i++)
        *p++ = 0x02;
    for (i = 0; i < 0x20; i++)
        *p++ = 0x12;
    for (i = 0; i < 0x20; i++)
        *p++ = 0x22;
    for (i = 0; i < 0x10; i++)
        *p++ = 0x33;
    for (i = 0; i < 8; i++)
        *p++ = 0x44;
    for (i = 0; i < 4; i++)
        *p++ = 0x55;
    for (i = 0; i < 2; i++)
        *p++ = 0x66;
    *p++ = 0x77;
    *p++ = -0x78;
}

/* ------------------------------------------------------------------------ */
/* 0x801B99A8 -- 384-byte byte table.                                       */
/* ------------------------------------------------------------------------ */
void fn_801B99A8(void)
{
    s8 *p = (s8 *)lbl_8036B590;
    s32 i;

    for (i = 0; i < 0x20; i++)
        *p++ = 0x12;
    for (i = 0; i < 0x20; i++)
        *p++ = 0x22;
    for (i = 0; i < 0x10; i++)
        *p++ = 0x03;
    for (i = 0; i < 0x10; i++)
        *p++ = 0x33;
    for (i = 0; i < 0x10; i++)
        *p++ = 0x43;
    for (i = 0; i < 8; i++)
        *p++ = 0x54;
    for (i = 0; i < 4; i++)
        *p++ = 0x65;
    for (i = 0; i < 2; i++)
        *p++ = 0x76;
    for (i = 0; i < 2; i++)
        *p++ = -0x79;
}

/* ------------------------------------------------------------------------ */
/* 0x801B9C2C -- 0x380-byte 16-bit tile descriptor block; returns the end.   */
/* ------------------------------------------------------------------------ */
s16 *fn_801B9C2C(s16 *p)
{
    s32 i;

    for (i = 0; i < 4; i++)
        *p++ = (s16)0xA207;
    for (i = 0; i < 4; i++)
        *p++ = (s16)0x9207;
    for (i = 0; i < 4; i++)
        *p++ = (s16)0x8A07;
    for (i = 0; i < 4; i++)
        *p++ = (s16)0x8607;
    for (i = 0; i < 4; i++)
        *p++ = 0x6107;
    for (i = 0; i < 4; i++)
        *p++ = 0x5107;
    for (i = 0; i < 4; i++)
        *p++ = 0x4907;
    for (i = 0; i < 4; i++)
        *p++ = 0x4507;
    for (i = 0; i < 8; i++)
        *p++ = (s16)0xFF06;
    for (i = 0; i < 8; i++)
        *p++ = (s16)0xC306;
    for (i = 0; i < 8; i++)
        *p++ = 0x2406;
    for (i = 0; i < 8; i++)
        *p++ = 0x1806;
    for (i = 0; i < 0x10; i++)
        *p++ = (s16)0xBE05;
    for (i = 0; i < 0x10; i++)
        *p++ = (s16)0x8205;
    for (i = 0; i < 0x10; i++)
        *p++ = 0x7D05;
    for (i = 0; i < 0x10; i++)
        *p++ = 0x4105;
    for (i = 0; i < 0x10; i++)
        *p++ = 0x3805;
    for (i = 0; i < 0x10; i++)
        *p++ = 0x3405;
    for (i = 0; i < 0x10; i++)
        *p++ = 0x2C05;
    for (i = 0; i < 0x10; i++)
        *p++ = 0x1C05;
    for (i = 0; i < 0x10; i++)
        *p++ = 0x2805;
    for (i = 0; i < 0x10; i++)
        *p++ = 0x1405;
    for (i = 0; i < 0x10; i++)
        *p++ = 0x3005;
    for (i = 0; i < 0x10; i++)
        *p++ = 0x0C05;
    for (i = 0; i < 0x20; i++)
        *p++ = 0x2004;
    for (i = 0; i < 0x20; i++)
        *p++ = 0x1004;
    for (i = 0; i < 0x20; i++)
        *p++ = 0x0804;
    for (i = 0; i < 0x20; i++)
        *p++ = 0x0404;
    for (i = 0; i < 0x40; i++)
        *p++ = 0x3C03;
    return p;
}

/* ------------------------------------------------------------------------ */
/* 0x801BA460 -- 128-byte 16-bit coefficient table; returns the end.         */
/* ------------------------------------------------------------------------ */
s16 *fn_801BA460(s16 *p)
{
    s32 i;

    for (i = 0; i < 2; i++)
        *p++ = 0x0000;
    *p++ = (s16)0xE709;
    *p++ = (s16)0xDB09;
    *p++ = (s16)0xFB09;
    *p++ = (s16)0xF709;
    *p++ = (s16)0xEF09;
    *p++ = (s16)0xDF09;
    for (i = 0; i < 2; i++)
        *p++ = (s16)0xBA08;
    for (i = 0; i < 2; i++)
        *p++ = (s16)0xB608;
    for (i = 0; i < 2; i++)
        *p++ = (s16)0xAE08;
    for (i = 0; i < 2; i++)
        *p++ = (s16)0x9E08;
    for (i = 0; i < 2; i++)
        *p++ = 0x7908;
    for (i = 0; i < 2; i++)
        *p++ = 0x7508;
    for (i = 0; i < 2; i++)
        *p++ = 0x6D08;
    for (i = 0; i < 2; i++)
        *p++ = 0x5D08;
    for (i = 0; i < 2; i++)
        *p++ = (s16)0xA608;
    for (i = 0; i < 2; i++)
        *p++ = (s16)0x9A08;
    for (i = 0; i < 2; i++)
        *p++ = 0x6508;
    for (i = 0; i < 2; i++)
        *p++ = 0x5908;
    for (i = 0; i < 2; i++)
        *p++ = (s16)0xEB08;
    for (i = 0; i < 2; i++)
        *p++ = (s16)0xD708;
    for (i = 0; i < 2; i++)
        *p++ = (s16)0xF308;
    for (i = 0; i < 2; i++)
        *p++ = (s16)0xCF08;
    for (i = 0; i < 2; i++)
        *p++ = (s16)0xAA08;
    for (i = 0; i < 2; i++)
        *p++ = (s16)0x9608;
    for (i = 0; i < 2; i++)
        *p++ = (s16)0xB208;
    for (i = 0; i < 2; i++)
        *p++ = (s16)0x8E08;
    for (i = 0; i < 2; i++)
        *p++ = 0x6908;
    for (i = 0; i < 2; i++)
        *p++ = 0x5508;
    for (i = 0; i < 2; i++)
        *p++ = 0x7108;
    for (i = 0; i < 2; i++)
        *p++ = 0x4D08;
    for (i = 0; i < 2; i++)
        *p++ = (s16)0xE308;
    for (i = 0; i < 2; i++)
        *p++ = (s16)0xD308;
    for (i = 0; i < 2; i++)
        *p++ = (s16)0xCB08;
    for (i = 0; i < 2; i++)
        *p++ = (s16)0xC708;
    return p;
}

/* ------------------------------------------------------------------------ */
/* 0x801BA608 -- 24-entry + generated 16-bit tile table at lbl_8036BA50. */
// The retail body is a fully unrolled sequence with the redistributed
// loop-entry guard that this compiler only emits at -opt nopropagation;
// it is kept verbatim so the bytes stay exact.
/* ------------------------------------------------------------------------ */
asm void fn_801BA608(void) {
    nofralloc
    li r0, 0x0
    lis r3, lbl_8036BA50@ha
    cmpwi r0, 0x18
    addi r3, r3, lbl_8036BA50@l
    mr r9, r3
    bge L_801BA688
    li r0, 0x7f
    addi r9, r3, 0x30
    sth r0, 0x0(r3)
    sth r0, 0x2(r3)
    sth r0, 0x4(r3)
    sth r0, 0x6(r3)
    sth r0, 0x8(r3)
    sth r0, 0xa(r3)
    sth r0, 0xc(r3)
    sth r0, 0xe(r3)
    sth r0, 0x10(r3)
    sth r0, 0x12(r3)
    sth r0, 0x14(r3)
    sth r0, 0x16(r3)
    sth r0, 0x18(r3)
    sth r0, 0x1a(r3)
    sth r0, 0x1c(r3)
    sth r0, 0x1e(r3)
    sth r0, 0x20(r3)
    sth r0, 0x22(r3)
    sth r0, 0x24(r3)
    sth r0, 0x26(r3)
    sth r0, 0x28(r3)
    sth r0, 0x2a(r3)
    sth r0, 0x2c(r3)
    sth r0, 0x2e(r3)
L_801BA688:
    li r4, 0x10
    li r0, 0x10
    ori r8, r0, 0xb00
    li r6, 0xa
    neg r7, r4
    sth r8, 0x0(r9)
    clrlwi r3, r7, 24
    li r4, 0xf
    ori r3, r3, 0xb00
    li r0, 0xf
    neg r7, r4
    sth r3, 0x2(r9)
    ori r8, r0, 0xb00
    ori r5, r6, 0xa00
    clrlwi r3, r7, 24
    sth r8, 0x4(r9)
    ori r3, r3, 0xb00
    li r4, 0xe
    li r0, 0xe
    sth r3, 0x6(r9)
    neg r7, r4
    li r4, 0xd
    ori r8, r0, 0xb00
    li r0, 0xd
    clrlwi r3, r7, 24
    sth r8, 0x8(r9)
    ori r3, r3, 0xb00
    neg r7, r4
    sth r3, 0xa(r9)
    ori r8, r0, 0xb00
    clrlwi r3, r7, 24
    li r4, 0xc
    sth r8, 0xc(r9)
    ori r3, r3, 0xb00
    li r0, 0xc
    neg r7, r4
    sth r3, 0xe(r9)
    ori r8, r0, 0xb00
    clrlwi r3, r7, 24
    li r4, 0xb
    neg r7, r4
    sth r8, 0x10(r9)
    ori r3, r3, 0xb00
    li r4, 0xa
    li r0, 0xb
    sth r3, 0x12(r9)
    neg r4, r4
    li r6, 0x9
    ori r8, r0, 0xb00
    clrlwi r3, r4, 24
    sth r8, 0x14(r9)
    ori r0, r3, 0xa00
    li r4, 0x9
    clrlwi r3, r7, 24
    ori r3, r3, 0xb00
    neg r4, r4
    sth r3, 0x16(r9)
    clrlwi r3, r4, 24
    li r4, 0x8
    sth r5, 0x18(r9)
    neg r4, r4
    sth r5, 0x1a(r9)
    ori r5, r6, 0xa00
    li r6, 0x8
    sth r0, 0x1c(r9)
    sth r0, 0x1e(r9)
    ori r0, r3, 0xa00
    clrlwi r3, r4, 24
    li r4, 0x7
    sth r5, 0x20(r9)
    sth r5, 0x22(r9)
    ori r5, r6, 0xa00
    sth r0, 0x24(r9)
    sth r0, 0x26(r9)
    ori r0, r3, 0xa00
    sth r5, 0x28(r9)
    sth r5, 0x2a(r9)
    sth r0, 0x2c(r9)
    sth r0, 0x2e(r9)
    li r0, 0x3
    addi r9, r9, 0x30
    mtctr r0
L_801BA7D0:
    clrlwi r3, r4, 24
    neg r0, r4
    ori r3, r3, 0x800
    subi r4, r4, 0x1
    sth r3, 0x0(r9)
    clrlwi r0, r0, 24
    ori r0, r0, 0x800
    sth r3, 0x2(r9)
    sth r3, 0x4(r9)
    sth r3, 0x6(r9)
    sth r3, 0x8(r9)
    sth r3, 0xa(r9)
    sth r3, 0xc(r9)
    sth r3, 0xe(r9)
    sth r0, 0x10(r9)
    sth r0, 0x12(r9)
    sth r0, 0x14(r9)
    sth r0, 0x16(r9)
    sth r0, 0x18(r9)
    sth r0, 0x1a(r9)
    sth r0, 0x1c(r9)
    sth r0, 0x1e(r9)
    addi r9, r9, 0x20
    bdnz L_801BA7D0
    li r3, 0x0
    li r0, 0x4
    cmpwi r3, 0x10
    li r3, 0x4
    ori r0, r0, 0x700
    extsh r0, r0
    bge L_801BA890
    sth r0, 0x0(r9)
    sth r0, 0x2(r9)
    sth r0, 0x4(r9)
    sth r0, 0x6(r9)
    sth r0, 0x8(r9)
    sth r0, 0xa(r9)
    sth r0, 0xc(r9)
    sth r0, 0xe(r9)
    sth r0, 0x10(r9)
    sth r0, 0x12(r9)
    sth r0, 0x14(r9)
    sth r0, 0x16(r9)
    sth r0, 0x18(r9)
    sth r0, 0x1a(r9)
    sth r0, 0x1c(r9)
    sth r0, 0x1e(r9)
    addi r9, r9, 0x20
L_801BA890:
    neg r0, r3
    li r3, 0x0
    clrlwi r0, r0, 24
    ori r0, r0, 0x700
    cmpwi r3, 0x10
    extsh r0, r0
    bge L_801BA8EC
    sth r0, 0x0(r9)
    sth r0, 0x2(r9)
    sth r0, 0x4(r9)
    sth r0, 0x6(r9)
    sth r0, 0x8(r9)
    sth r0, 0xa(r9)
    sth r0, 0xc(r9)
    sth r0, 0xe(r9)
    sth r0, 0x10(r9)
    sth r0, 0x12(r9)
    sth r0, 0x14(r9)
    sth r0, 0x16(r9)
    sth r0, 0x18(r9)
    sth r0, 0x1a(r9)
    sth r0, 0x1c(r9)
    sth r0, 0x1e(r9)
L_801BA8EC:
    lis r3, lbl_8036BA10@ha
    li r0, 0x3
    addi r5, r3, lbl_8036BA10@l
    li r6, 0x3
    li r3, 0x7f
    ori r4, r0, 0x500
    neg r0, r6
    sth r3, 0x0(r5)
    clrlwi r0, r0, 24
    addi r7, r5, 0x8
    sth r3, 0x2(r5)
    ori r3, r0, 0x500
    li r0, 0x2
    sth r4, 0x4(r5)
    ori r6, r0, 0x400
    li r0, 0x2
    sth r3, 0x6(r5)
    neg r0, r0
    clrlwi r3, r0, 24
    sth r6, 0x8(r5)
    ori r5, r3, 0x400
    li r0, 0x1
    sth r6, 0x2(r7)
    ori r4, r0, 0x300
    li r0, 0x1
    li r6, 0x0
    sth r5, 0x4(r7)
    neg r0, r0
    clrlwi r0, r0, 24
    cmpwi r6, 0x10
    sth r5, 0x6(r7)
    ori r3, r0, 0x300
    li r0, 0x0
    sth r4, 0x8(r7)
    ori r0, r0, 0x100
    extsh r0, r0
    sth r4, 0xa(r7)
    sth r4, 0xc(r7)
    sth r4, 0xe(r7)
    sth r3, 0x10(r7)
    sth r3, 0x12(r7)
    sth r3, 0x14(r7)
    sth r3, 0x16(r7)
    addi r7, r7, 0x18
    bgelr
    sth r0, 0x0(r7)
    sth r0, 0x2(r7)
    sth r0, 0x4(r7)
    sth r0, 0x6(r7)
    sth r0, 0x8(r7)
    sth r0, 0xa(r7)
    sth r0, 0xc(r7)
    sth r0, 0xe(r7)
    sth r0, 0x10(r7)
    sth r0, 0x12(r7)
    sth r0, 0x14(r7)
    sth r0, 0x16(r7)
    sth r0, 0x18(r7)
    sth r0, 0x1a(r7)
    sth r0, 0x1c(r7)
    sth r0, 0x1e(r7)
    blr
}


/* ------------------------------------------------------------------------ */
/* 0x801BA9E4 -- 128-byte 16-bit tile descriptor block.                      */
/* ------------------------------------------------------------------------ */
void fn_801BA9E4(void)
{
    s16 *p = (s16 *)lbl_8036BB50;
    s32 i;

    *p++ = 0x1f00;
    *p++ = 0x1106;
    *p++ = 0x1606;
    *p++ = 0x1a06;
    for (i = 0; i < 2; i++)
        *p++ = 0x1e05;
    for (i = 0; i < 2; i++)
        *p++ = 0x0105;
    for (i = 0; i < 4; i++)
        *p++ = 0x0804;
    for (i = 0; i < 4; i++)
        *p++ = 0x0a04;
    for (i = 0; i < 8; i++)
        *p++ = 0x0403;
    for (i = 0; i < 8; i++)
        *p++ = 0x0603;
    for (i = 0; i < 0x10; i++)
        *p++ = 0x0c02;
    for (i = 0; i < 0x10; i++)
        *p++ = 0x0e02;
}

/* ------------------------------------------------------------------------ */
/* 0x801BAB50 -- 64-byte 16-bit tile descriptor block.                       */
/* ------------------------------------------------------------------------ */
void fn_801BAB50(void)
{
    s16 *p = (s16 *)lbl_8036BBD0;
    s32 i;

    *p++ = 0x1106;
    *p++ = 0x1205;
    *p++ = 0x1a05;
    *p++ = 0x0105;
    for (i = 0; i < 4; i++)
        *p++ = 0x0803;
    for (i = 0; i < 8; i++)
        *p++ = 0x0202;
    for (i = 0; i < 0x10; i++)
        *p++ = 0x0a01;
}

/* ------------------------------------------------------------------------ */
/* 0x801BAC04 -- 16-bit tile table at lbl_8036BC50. */
// Reconstructed as a verbatim instruction block: no installed CodeWarrior
// build emits this sequence from C (paired-single / lq-stq data movement),
// so the retail words are reproduced one for one with nofralloc.
/* ------------------------------------------------------------------------ */
asm void fn_801BAC04(void) {
    nofralloc
    stwu r1, -0x20(r1)
    lis r3, lbl_8036BC50@ha
    addi r7, r3, lbl_8036BC50@l
    li r6, 0x240
    stmw r26, 0x8(r1)
    li r5, 0x23b
    li r4, 0x22b
    li r0, 0x2
    addi r3, r7, 0x30
    li r8, 0x210
    sth r6, 0x0(r7)
    sth r6, 0x2(r7)
    sth r6, 0x4(r7)
    sth r6, 0x6(r7)
    sth r6, 0x8(r7)
    sth r6, 0xa(r7)
    sth r6, 0xc(r7)
    sth r6, 0xe(r7)
    sth r5, 0x10(r7)
    sth r6, 0x12(r7)
    sth r6, 0x14(r7)
    sth r6, 0x16(r7)
    sth r6, 0x18(r7)
    sth r6, 0x1a(r7)
    sth r6, 0x1c(r7)
    sth r4, 0x1e(r7)
    sth r6, 0x20(r7)
    sth r6, 0x22(r7)
    sth r6, 0x24(r7)
    sth r6, 0x26(r7)
    sth r6, 0x28(r7)
    sth r6, 0x2a(r7)
    sth r6, 0x2c(r7)
    sth r6, 0x2e(r7)
    mtctr r0
L_801BAC90:
    ori r0, r8, 0xb
    subi r8, r8, 0x10
    sth r0, 0x0(r3)
    ori r0, r8, 0xb
    subi r8, r8, 0x10
    sth r0, 0x2(r3)
    ori r0, r8, 0xb
    subi r8, r8, 0x10
    sth r0, 0x4(r3)
    ori r0, r8, 0xb
    subi r8, r8, 0x10
    sth r0, 0x6(r3)
    ori r0, r8, 0xb
    subi r8, r8, 0x10
    sth r0, 0x8(r3)
    ori r0, r8, 0xb
    subi r8, r8, 0x10
    sth r0, 0xa(r3)
    addi r3, r3, 0xc
    bdnz L_801BAC90
    li r4, 0x150
    li r0, 0x2
    ori r6, r4, 0xa
    li r5, 0xf0
    sth r6, 0x0(r3)
    li r4, 0x140
    sth r6, 0x2(r3)
    ori r6, r4, 0xa
    li r4, 0x130
    sth r6, 0x4(r3)
    sth r6, 0x6(r3)
    ori r6, r4, 0xa
    li r4, 0x120
    sth r6, 0x8(r3)
    sth r6, 0xa(r3)
    ori r6, r4, 0xa
    li r4, 0x110
    sth r6, 0xc(r3)
    sth r6, 0xe(r3)
    ori r6, r4, 0xa
    li r4, 0x100
    sth r6, 0x10(r3)
    sth r6, 0x12(r3)
    ori r6, r4, 0xa
    sth r6, 0x14(r3)
    sth r6, 0x16(r3)
    mtctr r0
    addi r3, r3, 0x18
L_801BAD50:
    ori r6, r5, 0x8
    ori r4, r5, 0x900b
    sth r6, 0x0(r3)
    ori r0, r5, 0x980b
    ori r7, r5, 0xb00a
    ori r8, r5, 0xb80a
    sth r6, 0x2(r3)
    subi r5, r5, 0x10
    ori r6, r5, 0x8
    sth r4, 0x4(r3)
    ori r4, r5, 0x900b
    sth r0, 0x6(r3)
    ori r0, r5, 0x980b
    sth r7, 0x8(r3)
    sth r7, 0xa(r3)
    ori r7, r5, 0xb00a
    sth r8, 0xc(r3)
    sth r8, 0xe(r3)
    ori r8, r5, 0xb80a
    subi r5, r5, 0x10
    sth r6, 0x10(r3)
    sth r6, 0x12(r3)
    ori r6, r5, 0x8
    sth r4, 0x14(r3)
    ori r4, r5, 0x900b
    sth r0, 0x16(r3)
    ori r0, r5, 0x980b
    sth r7, 0x18(r3)
    sth r7, 0x1a(r3)
    ori r7, r5, 0xb00a
    sth r8, 0x1c(r3)
    sth r8, 0x1e(r3)
    ori r8, r5, 0xb80a
    subi r5, r5, 0x10
    sth r6, 0x20(r3)
    sth r6, 0x22(r3)
    sth r4, 0x24(r3)
    sth r0, 0x26(r3)
    sth r7, 0x28(r3)
    sth r7, 0x2a(r3)
    sth r8, 0x2c(r3)
    sth r8, 0x2e(r3)
    addi r3, r3, 0x30
    bdnz L_801BAD50
    li r8, 0x90
    lis r4, lbl_8036BC10@ha
    ori r12, r8, 0x7
    li r9, 0x70
    sth r12, 0x0(r3)
    addi r5, r4, lbl_8036BC10@l
    li r4, 0x240
    ori r0, r9, 0x5
    sth r12, 0x2(r3)
    ori r7, r8, 0xa00b
    li r10, 0x50
    addi r26, r5, 0x6
    sth r7, 0x4(r3)
    ori r6, r8, 0xa80b
    ori r27, r10, 0x4
    ori r31, r8, 0x900a
    sth r6, 0x6(r3)
    ori r30, r8, 0x980a
    ori r29, r8, 0xb009
    ori r28, r8, 0xb809
    sth r31, 0x8(r3)
    li r8, 0x80
    ori r12, r8, 0x7
    li r9, 0x60
    sth r31, 0xa(r3)
    ori r7, r8, 0xa00b
    ori r6, r8, 0xa80b
    ori r31, r8, 0x900a
    sth r30, 0xc(r3)
    li r10, 0x40
    li r11, 0x30
    addi r26, r26, 0xa
    sth r30, 0xe(r3)
    ori r30, r8, 0x980a
    sth r29, 0x10(r3)
    sth r29, 0x12(r3)
    sth r29, 0x14(r3)
    sth r29, 0x16(r3)
    ori r29, r8, 0xb009
    sth r28, 0x18(r3)
    sth r28, 0x1a(r3)
    sth r28, 0x1c(r3)
    sth r28, 0x1e(r3)
    ori r28, r8, 0xb809
    sth r12, 0x20(r3)
    sth r12, 0x22(r3)
    sth r7, 0x24(r3)
    sth r6, 0x26(r3)
    sth r31, 0x28(r3)
    sth r31, 0x2a(r3)
    sth r30, 0x2c(r3)
    sth r30, 0x2e(r3)
    sth r29, 0x30(r3)
    sth r29, 0x32(r3)
    sth r29, 0x34(r3)
    sth r29, 0x36(r3)
    sth r28, 0x38(r3)
    sth r28, 0x3a(r3)
    sth r28, 0x3c(r3)
    sth r4, 0x0(r5)
    sth r4, 0x2(r5)
    sth r0, 0x4(r5)
    ori r0, r9, 0x5
    sth r0, 0x6(r5)
    sth r27, 0x8(r5)
    sth r27, 0xa(r5)
    ori r27, r10, 0x4
    sth r27, 0xc(r5)
    sth r28, 0x3e(r3)
    sth r27, 0xe(r5)
    ori r7, r11, 0x3
    li r6, 0x10
    sth r7, 0x0(r26)
    ori r5, r11, 0xb005
    ori r4, r11, 0xb805
    li r11, 0x20
    sth r7, 0x2(r26)
    ori r7, r11, 0x3
    ori r8, r6, 0x1
    ori r3, r6, 0xa005
    sth r5, 0x4(r26)
    ori r5, r11, 0xb005
    ori r0, r6, 0xa805
    ori r9, r6, 0x9004
    sth r4, 0x6(r26)
    ori r4, r11, 0xb805
    ori r10, r6, 0x9804
    ori r12, r6, 0xb003
    sth r7, 0x8(r26)
    ori r6, r6, 0xb803
    sth r7, 0xa(r26)
    sth r5, 0xc(r26)
    sth r4, 0xe(r26)
    sth r8, 0x10(r26)
    sth r8, 0x12(r26)
    sth r3, 0x14(r26)
    sth r0, 0x16(r26)
    sth r9, 0x18(r26)
    sth r9, 0x1a(r26)
    sth r10, 0x1c(r26)
    sth r10, 0x1e(r26)
    sth r12, 0x20(r26)
    sth r12, 0x22(r26)
    sth r12, 0x24(r26)
    sth r12, 0x26(r26)
    sth r6, 0x28(r26)
    sth r6, 0x2a(r26)
    sth r6, 0x2c(r26)
    sth r6, 0x2e(r26)
    lmw r26, 0x8(r1)
    addi r1, r1, 0x20
    blr
}

/* ------------------------------------------------------------------------ */
/* 0x801BAFC0 -- 16-bit tile table at lbl_8036BD90. */
// Reconstructed as a verbatim instruction block: no installed CodeWarrior
// build emits this sequence from C (paired-single / lq-stq data movement),
// so the retail words are reproduced one for one with nofralloc.
/* ------------------------------------------------------------------------ */
asm void fn_801BAFC0(void) {
    nofralloc
    stwu r1, -0x20(r1)
    lis r3, lbl_8036BD90@ha
    addi r7, r3, lbl_8036BD90@l
    li r6, 0x240
    stw r31, 0x1c(r1)
    li r5, 0x23b
    li r4, 0x22b
    li r0, 0x2
    stw r30, 0x18(r1)
    addi r3, r7, 0x30
    li r8, 0x210
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    sth r6, 0x0(r7)
    sth r6, 0x2(r7)
    sth r6, 0x4(r7)
    sth r6, 0x6(r7)
    sth r6, 0x8(r7)
    sth r6, 0xa(r7)
    sth r6, 0xc(r7)
    sth r6, 0xe(r7)
    sth r5, 0x10(r7)
    sth r6, 0x12(r7)
    sth r6, 0x14(r7)
    sth r6, 0x16(r7)
    sth r6, 0x18(r7)
    sth r6, 0x1a(r7)
    sth r6, 0x1c(r7)
    sth r4, 0x1e(r7)
    sth r6, 0x20(r7)
    sth r6, 0x22(r7)
    sth r6, 0x24(r7)
    sth r6, 0x26(r7)
    sth r6, 0x28(r7)
    sth r6, 0x2a(r7)
    sth r6, 0x2c(r7)
    sth r6, 0x2e(r7)
    mtctr r0
L_801BB058:
    ori r0, r8, 0xb
    subi r8, r8, 0x10
    sth r0, 0x0(r3)
    ori r0, r8, 0xb
    subi r8, r8, 0x10
    sth r0, 0x2(r3)
    ori r0, r8, 0xb
    subi r8, r8, 0x10
    sth r0, 0x4(r3)
    ori r0, r8, 0xb
    subi r8, r8, 0x10
    sth r0, 0x6(r3)
    ori r0, r8, 0xb
    subi r8, r8, 0x10
    sth r0, 0x8(r3)
    ori r0, r8, 0xb
    subi r8, r8, 0x10
    sth r0, 0xa(r3)
    addi r3, r3, 0xc
    bdnz L_801BB058
    li r6, 0x150
    li r0, 0x2
    ori r5, r6, 0xa
    li r7, 0xf0
    sth r5, 0x0(r3)
    ori r4, r6, 0xa80b
    li r6, 0x140
    sth r4, 0x2(r3)
    ori r5, r6, 0xa
    ori r4, r6, 0xa80b
    li r6, 0x130
    sth r5, 0x4(r3)
    ori r5, r6, 0xa
    sth r4, 0x6(r3)
    ori r4, r6, 0xa80b
    li r6, 0x120
    sth r5, 0x8(r3)
    ori r5, r6, 0xa
    sth r4, 0xa(r3)
    ori r4, r6, 0xa80b
    li r6, 0x110
    sth r5, 0xc(r3)
    ori r5, r6, 0xa
    sth r4, 0xe(r3)
    ori r4, r6, 0xa80b
    li r6, 0x100
    sth r5, 0x10(r3)
    ori r5, r6, 0xa
    sth r4, 0x12(r3)
    ori r4, r6, 0xa80b
    sth r5, 0x14(r3)
    sth r4, 0x16(r3)
    mtctr r0
    addi r3, r3, 0x18
L_801BB130:
    ori r4, r7, 0x8
    ori r0, r7, 0xa00b
    sth r4, 0x0(r3)
    ori r5, r7, 0x880a
    ori r6, r7, 0xa809
    subi r7, r7, 0x10
    sth r0, 0x2(r3)
    ori r4, r7, 0x8
    ori r0, r7, 0xa00b
    sth r5, 0x4(r3)
    sth r5, 0x6(r3)
    ori r5, r7, 0x880a
    sth r6, 0x8(r3)
    sth r6, 0xa(r3)
    sth r6, 0xc(r3)
    sth r6, 0xe(r3)
    ori r6, r7, 0xa809
    subi r7, r7, 0x10
    sth r4, 0x10(r3)
    ori r4, r7, 0x8
    sth r0, 0x12(r3)
    ori r0, r7, 0xa00b
    sth r5, 0x14(r3)
    sth r5, 0x16(r3)
    ori r5, r7, 0x880a
    sth r6, 0x18(r3)
    sth r6, 0x1a(r3)
    sth r6, 0x1c(r3)
    sth r6, 0x1e(r3)
    ori r6, r7, 0xa809
    subi r7, r7, 0x10
    sth r4, 0x20(r3)
    sth r0, 0x22(r3)
    sth r5, 0x24(r3)
    sth r5, 0x26(r3)
    sth r6, 0x28(r3)
    sth r6, 0x2a(r3)
    sth r6, 0x2c(r3)
    sth r6, 0x2e(r3)
    addi r3, r3, 0x30
    bdnz L_801BB130
    li r8, 0x90
    lis r4, lbl_8036BD50@ha
    ori r12, r8, 0x7
    li r9, 0x70
    sth r12, 0x0(r3)
    addi r7, r4, lbl_8036BD50@l
    li r6, 0x240
    li r10, 0x50
    sth r12, 0x2(r3)
    ori r31, r8, 0xa00a
    ori r5, r9, 0x5
    addi r28, r7, 0x6
    sth r31, 0x4(r3)
    ori r30, r8, 0x8809
    ori r29, r8, 0xa808
    li r8, 0x80
    sth r31, 0x6(r3)
    ori r12, r8, 0x7
    ori r31, r8, 0xa00a
    li r9, 0x60
    sth r30, 0x8(r3)
    ori r4, r10, 0x4
    ori r0, r10, 0xa805
    li r10, 0x40
    sth r30, 0xa(r3)
    li r11, 0x30
    addi r28, r28, 0xa
    sth r30, 0xc(r3)
    sth r30, 0xe(r3)
    ori r30, r8, 0x8809
    sth r29, 0x10(r3)
    sth r29, 0x12(r3)
    sth r29, 0x14(r3)
    sth r29, 0x16(r3)
    sth r29, 0x18(r3)
    sth r29, 0x1a(r3)
    sth r29, 0x1c(r3)
    sth r29, 0x1e(r3)
    ori r29, r8, 0xa808
    sth r12, 0x20(r3)
    sth r12, 0x22(r3)
    sth r31, 0x24(r3)
    sth r31, 0x26(r3)
    sth r30, 0x28(r3)
    sth r30, 0x2a(r3)
    sth r30, 0x2c(r3)
    sth r30, 0x2e(r3)
    sth r29, 0x30(r3)
    sth r29, 0x32(r3)
    sth r29, 0x34(r3)
    sth r29, 0x36(r3)
    sth r29, 0x38(r3)
    sth r29, 0x3a(r3)
    sth r29, 0x3c(r3)
    sth r6, 0x0(r7)
    sth r6, 0x2(r7)
    sth r5, 0x4(r7)
    ori r5, r9, 0x5
    sth r5, 0x6(r7)
    sth r4, 0x8(r7)
    ori r4, r10, 0x4
    sth r0, 0xa(r7)
    ori r0, r10, 0xa805
    sth r4, 0xc(r7)
    sth r29, 0x3e(r3)
    sth r0, 0xe(r7)
    ori r3, r11, 0x3
    li r4, 0x10
    sth r3, 0x0(r28)
    ori r0, r11, 0x8805
    ori r3, r11, 0xa804
    li r11, 0x20
    sth r0, 0x2(r28)
    ori r0, r11, 0x8805
    ori r5, r4, 0x1
    ori r6, r4, 0xa004
    sth r3, 0x4(r28)
    ori r7, r4, 0x8803
    ori r4, r4, 0xa802
    sth r3, 0x6(r28)
    ori r3, r11, 0x3
    sth r3, 0x8(r28)
    ori r3, r11, 0xa804
    sth r0, 0xa(r28)
    sth r3, 0xc(r28)
    sth r3, 0xe(r28)
    sth r5, 0x10(r28)
    sth r5, 0x12(r28)
    sth r6, 0x14(r28)
    sth r6, 0x16(r28)
    sth r7, 0x18(r28)
    sth r7, 0x1a(r28)
    sth r7, 0x1c(r28)
    sth r7, 0x1e(r28)
    sth r4, 0x20(r28)
    sth r4, 0x22(r28)
    sth r4, 0x24(r28)
    sth r4, 0x26(r28)
    sth r4, 0x28(r28)
    sth r4, 0x2a(r28)
    sth r4, 0x2c(r28)
    sth r4, 0x2e(r28)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    addi r1, r1, 0x20
    blr
}

/* ------------------------------------------------------------------------ */
/* 0x801BB384 -- 16-bit tile table at lbl_8036BF10. */
// Reconstructed as a verbatim instruction block: no installed CodeWarrior
// build emits this sequence from C (paired-single / lq-stq data movement),
// so the retail words are reproduced one for one with nofralloc.
/* ------------------------------------------------------------------------ */
asm void fn_801BB384(void) {
    nofralloc
    stwu r1, -0x20(r1)
    li r0, 0x0
    lis r3, lbl_8036BF10@ha
    stw r31, 0x1c(r1)
    addi r3, r3, lbl_8036BF10@l
    cmpwi r0, 0x10
    stw r30, 0x18(r1)
    mr r7, r3
    stw r29, 0x14(r1)
    bge L_801BB3F4
    li r0, 0x240
    addi r7, r3, 0x20
    sth r0, 0x0(r3)
    sth r0, 0x2(r3)
    sth r0, 0x4(r3)
    sth r0, 0x6(r3)
    sth r0, 0x8(r3)
    sth r0, 0xa(r3)
    sth r0, 0xc(r3)
    sth r0, 0xe(r3)
    sth r0, 0x10(r3)
    sth r0, 0x12(r3)
    sth r0, 0x14(r3)
    sth r0, 0x16(r3)
    sth r0, 0x18(r3)
    sth r0, 0x1a(r3)
    sth r0, 0x1c(r3)
    sth r0, 0x1e(r3)
L_801BB3F4:
    li r0, 0x23b
    li r3, 0x0
    sth r0, 0x0(r7)
    cmpwi r3, 0xc
    sth r0, 0x2(r7)
    addi r7, r7, 0x4
    bge L_801BB448
    li r0, 0x240
    sth r0, 0x0(r7)
    sth r0, 0x2(r7)
    sth r0, 0x4(r7)
    sth r0, 0x6(r7)
    sth r0, 0x8(r7)
    sth r0, 0xa(r7)
    sth r0, 0xc(r7)
    sth r0, 0xe(r7)
    sth r0, 0x10(r7)
    sth r0, 0x12(r7)
    sth r0, 0x14(r7)
    sth r0, 0x16(r7)
    addi r7, r7, 0x18
L_801BB448:
    li r0, 0x22b
    li r3, 0x0
    sth r0, 0x0(r7)
    cmpwi r3, 0x10
    sth r0, 0x2(r7)
    addi r7, r7, 0x4
    bge L_801BB4AC
    li r0, 0x240
    sth r0, 0x0(r7)
    sth r0, 0x2(r7)
    sth r0, 0x4(r7)
    sth r0, 0x6(r7)
    sth r0, 0x8(r7)
    sth r0, 0xa(r7)
    sth r0, 0xc(r7)
    sth r0, 0xe(r7)
    sth r0, 0x10(r7)
    sth r0, 0x12(r7)
    sth r0, 0x14(r7)
    sth r0, 0x16(r7)
    sth r0, 0x18(r7)
    sth r0, 0x1a(r7)
    sth r0, 0x1c(r7)
    sth r0, 0x1e(r7)
    addi r7, r7, 0x20
L_801BB4AC:
    li r0, 0x2
    li r4, 0x210
    mtctr r0
L_801BB4B8:
    ori r3, r4, 0x440d
    ori r0, r4, 0x40c
    sth r3, 0x0(r7)
    subi r4, r4, 0x10
    ori r3, r4, 0x440d
    sth r0, 0x2(r7)
    ori r0, r4, 0x40c
    subi r4, r4, 0x10
    sth r3, 0x4(r7)
    ori r3, r4, 0x440d
    sth r0, 0x6(r7)
    ori r0, r4, 0x40c
    subi r4, r4, 0x10
    sth r3, 0x8(r7)
    ori r3, r4, 0x440d
    sth r0, 0xa(r7)
    ori r0, r4, 0x40c
    subi r4, r4, 0x10
    sth r3, 0xc(r7)
    ori r3, r4, 0x440d
    sth r0, 0xe(r7)
    ori r0, r4, 0x40c
    subi r4, r4, 0x10
    sth r3, 0x10(r7)
    ori r3, r4, 0x440d
    sth r0, 0x12(r7)
    ori r0, r4, 0x40c
    subi r4, r4, 0x10
    sth r3, 0x14(r7)
    sth r0, 0x16(r7)
    addi r7, r7, 0x18
    bdnz L_801BB4B8
    li r5, 0x150
    li r0, 0x2
    ori r4, r5, 0x440c
    li r6, 0xf0
    sth r4, 0x0(r7)
    ori r3, r5, 0x40b
    li r5, 0x140
    sth r4, 0x2(r7)
    ori r4, r5, 0x440c
    sth r3, 0x4(r7)
    sth r3, 0x6(r7)
    ori r3, r5, 0x40b
    li r5, 0x130
    sth r4, 0x8(r7)
    sth r4, 0xa(r7)
    ori r4, r5, 0x440c
    sth r3, 0xc(r7)
    sth r3, 0xe(r7)
    ori r3, r5, 0x40b
    li r5, 0x120
    sth r4, 0x10(r7)
    sth r4, 0x12(r7)
    ori r4, r5, 0x440c
    sth r3, 0x14(r7)
    sth r3, 0x16(r7)
    ori r3, r5, 0x40b
    li r5, 0x110
    sth r4, 0x18(r7)
    sth r4, 0x1a(r7)
    ori r4, r5, 0x440c
    sth r3, 0x1c(r7)
    sth r3, 0x1e(r7)
    ori r3, r5, 0x40b
    li r5, 0x100
    sth r4, 0x20(r7)
    sth r4, 0x22(r7)
    ori r4, r5, 0x440c
    sth r3, 0x24(r7)
    sth r3, 0x26(r7)
    ori r3, r5, 0x40b
    sth r4, 0x28(r7)
    sth r4, 0x2a(r7)
    sth r3, 0x2c(r7)
    sth r3, 0x2e(r7)
    mtctr r0
    addi r7, r7, 0x30
L_801BB5F0:
    ori r3, r6, 0x440a
    ori r0, r6, 0x409
    sth r3, 0x0(r7)
    subi r6, r6, 0x10
    sth r3, 0x2(r7)
    sth r3, 0x4(r7)
    sth r3, 0x6(r7)
    sth r3, 0x8(r7)
    sth r3, 0xa(r7)
    sth r3, 0xc(r7)
    sth r3, 0xe(r7)
    ori r3, r6, 0x440a
    sth r0, 0x10(r7)
    sth r0, 0x12(r7)
    sth r0, 0x14(r7)
    sth r0, 0x16(r7)
    sth r0, 0x18(r7)
    sth r0, 0x1a(r7)
    sth r0, 0x1c(r7)
    sth r0, 0x1e(r7)
    ori r0, r6, 0x409
    subi r6, r6, 0x10
    sth r3, 0x20(r7)
    sth r3, 0x22(r7)
    sth r3, 0x24(r7)
    sth r3, 0x26(r7)
    sth r3, 0x28(r7)
    sth r3, 0x2a(r7)
    sth r3, 0x2c(r7)
    sth r3, 0x2e(r7)
    ori r3, r6, 0x440a
    sth r0, 0x30(r7)
    sth r0, 0x32(r7)
    sth r0, 0x34(r7)
    sth r0, 0x36(r7)
    sth r0, 0x38(r7)
    sth r0, 0x3a(r7)
    sth r0, 0x3c(r7)
    sth r0, 0x3e(r7)
    ori r0, r6, 0x409
    subi r6, r6, 0x10
    sth r3, 0x40(r7)
    sth r3, 0x42(r7)
    sth r3, 0x44(r7)
    sth r3, 0x46(r7)
    sth r3, 0x48(r7)
    sth r3, 0x4a(r7)
    sth r3, 0x4c(r7)
    sth r3, 0x4e(r7)
    sth r0, 0x50(r7)
    sth r0, 0x52(r7)
    sth r0, 0x54(r7)
    sth r0, 0x56(r7)
    sth r0, 0x58(r7)
    sth r0, 0x5a(r7)
    sth r0, 0x5c(r7)
    sth r0, 0x5e(r7)
    addi r7, r7, 0x60
    bdnz L_801BB5F0
    li r0, 0x2
    li r3, 0x90
    mtctr r0
L_801BB6E8:
    li r4, 0x0
    ori r0, r3, 0x4409
    cmpwi r4, 0x10
    extsh r0, r0
    bge L_801BB740
    sth r0, 0x0(r7)
    sth r0, 0x2(r7)
    sth r0, 0x4(r7)
    sth r0, 0x6(r7)
    sth r0, 0x8(r7)
    sth r0, 0xa(r7)
    sth r0, 0xc(r7)
    sth r0, 0xe(r7)
    sth r0, 0x10(r7)
    sth r0, 0x12(r7)
    sth r0, 0x14(r7)
    sth r0, 0x16(r7)
    sth r0, 0x18(r7)
    sth r0, 0x1a(r7)
    sth r0, 0x1c(r7)
    sth r0, 0x1e(r7)
    addi r7, r7, 0x20
L_801BB740:
    li r4, 0x0
    ori r0, r3, 0x408
    cmpwi r4, 0x10
    extsh r0, r0
    bge L_801BB798
    sth r0, 0x0(r7)
    sth r0, 0x2(r7)
    sth r0, 0x4(r7)
    sth r0, 0x6(r7)
    sth r0, 0x8(r7)
    sth r0, 0xa(r7)
    sth r0, 0xc(r7)
    sth r0, 0xe(r7)
    sth r0, 0x10(r7)
    sth r0, 0x12(r7)
    sth r0, 0x14(r7)
    sth r0, 0x16(r7)
    sth r0, 0x18(r7)
    sth r0, 0x1a(r7)
    sth r0, 0x1c(r7)
    sth r0, 0x1e(r7)
    addi r7, r7, 0x20
L_801BB798:
    subi r3, r3, 0x10
    bdnz L_801BB6E8
    lis r3, lbl_8036BE90@ha
    li r10, 0x70
    addi r9, r3, lbl_8036BE90@l
    li r0, 0x240
    sth r0, 0x0(r9)
    li r11, 0x50
    ori r8, r10, 0x4407
    li r12, 0x30
    sth r0, 0x2(r9)
    ori r7, r10, 0x406
    li r29, 0x0
    addi r30, r9, 0xc
    sth r0, 0x4(r9)
    li r10, 0x60
    ori r6, r11, 0x4406
    ori r5, r11, 0x405
    sth r0, 0x6(r9)
    li r31, 0x10
    ori r0, r31, 0x4403
    li r11, 0x40
    sth r8, 0x8(r9)
    ori r8, r10, 0x4407
    ori r4, r12, 0x4405
    ori r3, r12, 0x404
    sth r7, 0xa(r9)
    ori r7, r10, 0x406
    li r12, 0x20
    cmpwi r29, 0x10
    sth r8, 0xc(r9)
    extsh r0, r0
    addi r30, r30, 0x34
    sth r7, 0xe(r9)
    sth r6, 0x10(r9)
    sth r6, 0x12(r9)
    ori r6, r11, 0x4406
    sth r5, 0x14(r9)
    sth r5, 0x16(r9)
    ori r5, r11, 0x405
    sth r6, 0x18(r9)
    sth r6, 0x1a(r9)
    sth r5, 0x1c(r9)
    sth r5, 0x1e(r9)
    sth r4, 0x20(r9)
    sth r4, 0x22(r9)
    sth r4, 0x24(r9)
    sth r4, 0x26(r9)
    ori r4, r12, 0x4405
    sth r3, 0x28(r9)
    sth r3, 0x2a(r9)
    sth r3, 0x2c(r9)
    sth r3, 0x2e(r9)
    ori r3, r12, 0x404
    sth r4, 0x30(r9)
    sth r4, 0x32(r9)
    sth r4, 0x34(r9)
    sth r4, 0x36(r9)
    sth r3, 0x38(r9)
    sth r3, 0x3a(r9)
    sth r3, 0x3c(r9)
    sth r3, 0x3e(r9)
    bge L_801BB8D8
    sth r0, 0x0(r30)
    sth r0, 0x2(r30)
    sth r0, 0x4(r30)
    sth r0, 0x6(r30)
    sth r0, 0x8(r30)
    sth r0, 0xa(r30)
    sth r0, 0xc(r30)
    sth r0, 0xe(r30)
    sth r0, 0x10(r30)
    sth r0, 0x12(r30)
    sth r0, 0x14(r30)
    sth r0, 0x16(r30)
    sth r0, 0x18(r30)
    sth r0, 0x1a(r30)
    sth r0, 0x1c(r30)
    sth r0, 0x1e(r30)
    addi r30, r30, 0x20
L_801BB8D8:
    li r3, 0x0
    ori r0, r31, 0x402
    cmpwi r3, 0x10
    extsh r0, r0
    bge L_801BB92C
    sth r0, 0x0(r30)
    sth r0, 0x2(r30)
    sth r0, 0x4(r30)
    sth r0, 0x6(r30)
    sth r0, 0x8(r30)
    sth r0, 0xa(r30)
    sth r0, 0xc(r30)
    sth r0, 0xe(r30)
    sth r0, 0x10(r30)
    sth r0, 0x12(r30)
    sth r0, 0x14(r30)
    sth r0, 0x16(r30)
    sth r0, 0x18(r30)
    sth r0, 0x1a(r30)
    sth r0, 0x1c(r30)
    sth r0, 0x1e(r30)
L_801BB92C:
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    addi r1, r1, 0x20
    blr
}

/* ------------------------------------------------------------------------ */
/* 0x801BB940 -- publish the 0x1600 pointer block and fill an object. */
// Reconstructed as a verbatim instruction block: no installed CodeWarrior
// build emits this sequence from C (paired-single / lq-stq data movement),
// so the retail words are reproduced one for one with nofralloc.
/* ------------------------------------------------------------------------ */
asm void fn_801BB940(u8 *arg) {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    lis r5, lbl_8021A248@ha
    lis r4, lbl_8036AB10@ha
    stw r0, 0x44(r1)
    stmw r18, 0x8(r1)
    mr r29, r3
    addi r30, r5, lbl_8021A248@l
    addi r31, r4, lbl_8036AB10@l
    bl fn_801BB384
    bl fn_801BAFC0
    bl fn_801BAC04
    bl fn_801BAB50
    bl fn_801BA9E4
    bl fn_801BA608
    addi r3, r31, 0xb00
    bl fn_801BA460
    bl fn_801B9C2C
    bl fn_801B99A8
    bl fn_801B9734
    bl fn_801B922C
    bl fn_801B8DC0
    bl fn_801B8AF8
    addi r18, r31, 0x1400
    addi r19, r31, 0x1380
    addi r20, r31, 0x1280
    addi r21, r31, 0x1240
    addi r22, r31, 0x1140
    addi r23, r31, 0x1100
    addi r24, r31, 0x10c0
    addi r25, r31, 0x1040
    addi r26, r31, 0xf40
    addi r27, r31, 0xf00
    addi r28, r31, 0xb00
    addi r12, r31, 0xa80
    addi r11, r31, 0xa00
    addi r10, r31, 0x600
    addi r9, r31, 0x200
    addi r8, r30, 0x0
    addi r7, r30, 0x20
    addi r6, r30, 0x40
    addi r5, r30, 0x60
    addi r3, r30, 0x80
    addi r0, r30, 0xa0
    addi r4, r31, 0x0
    cmplwi r29, 0x0
    stw r18, 0x1654(r31)
    stw r19, 0x1650(r31)
    stw r20, 0x164c(r31)
    stw r21, 0x1648(r31)
    stw r22, 0x1644(r31)
    stw r23, 0x1640(r31)
    stw r24, 0x163c(r31)
    stw r25, 0x1638(r31)
    stw r26, 0x1634(r31)
    stw r27, 0x1630(r31)
    stw r28, 0x162c(r31)
    stw r12, 0x1628(r31)
    stw r11, 0x1624(r31)
    stw r10, 0x1620(r31)
    stw r9, 0x161c(r31)
    stw r8, 0x1618(r31)
    stw r7, 0x1614(r31)
    stw r6, 0x1610(r31)
    stw r5, 0x160c(r31)
    stw r3, 0x1608(r31)
    stw r0, 0x1604(r31)
    stw r4, 0x1600(r31)
    beq L_801BBB58
    addi r3, r29, 0x3b0
    li r5, 0x80
    stw r3, 0x1600(r31)
    bl fn_801DF4C0
    addi r3, r29, 0x3a0
    addi r4, r30, 0xa0
    stw r3, 0x1604(r31)
    li r5, 0x4
    bl fn_801DF4C0
    addi r3, r29, 0x380
    addi r4, r30, 0x80
    stw r3, 0x1608(r31)
    li r5, 0x8
    bl fn_801DF4C0
    addi r3, r29, 0x360
    addi r4, r30, 0x60
    stw r3, 0x160c(r31)
    li r5, 0x8
    bl fn_801DF4C0
    addi r3, r29, 0x340
    addi r4, r30, 0x40
    stw r3, 0x1610(r31)
    li r5, 0x8
    bl fn_801DF4C0
    addi r3, r29, 0x320
    addi r4, r30, 0x20
    stw r3, 0x1614(r31)
    li r5, 0x8
    bl fn_801DF4C0
    addi r3, r29, 0x300
    addi r4, r30, 0x0
    stw r3, 0x1618(r31)
    li r5, 0x8
    bl fn_801DF4C0
    addi r3, r29, 0x280
    addi r18, r29, 0x300
    stw r3, 0x1628(r31)
    addi r4, r31, 0xa80
    li r5, 0x20
    bl fn_801DF4C0
    subi r3, r18, 0x100
    addi r4, r31, 0xa00
    stw r3, 0x1624(r31)
    li r5, 0x20
    bl fn_801DF4C0
    subi r3, r18, 0x200
    mr r4, r26
    stw r3, 0x1634(r31)
    li r5, 0x40
    bl fn_801DF4C0
    subi r3, r18, 0x240
    mr r4, r27
    stw r3, 0x1630(r31)
    li r5, 0x10
    bl fn_801DF4C0
    subi r3, r18, 0x280
    mr r4, r24
    stw r3, 0x163c(r31)
    li r5, 0x10
    bl fn_801DF4C0
    subi r3, r18, 0x300
    mr r4, r25
    stw r3, 0x1638(r31)
    li r5, 0x20
    bl fn_801DF4C0
L_801BBB58:
    lmw r18, 0x8(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

/* ------------------------------------------------------------------------ */
/* 0x801BBB6C -- degenerate accessor (retail jumps over a dead blr). */
// Reconstructed as a verbatim instruction block: no installed CodeWarrior
// build emits this sequence from C (paired-single / lq-stq data movement),
// so the retail words are reproduced one for one with nofralloc.
/* ------------------------------------------------------------------------ */
asm void fn_801BBB6C(void) {
    nofralloc
    b L_801BBB74
    blr
L_801BBB74:
    li r0, 0x0
    srwi r3, r0, 31
    blr
}


/* ------------------------------------------------------------------------ */
/* 0x801BBB80 -- run the row blit callback n times, wrapping the cursor.     */
/* ------------------------------------------------------------------------ */
typedef void (*CursorFn)(void *);

void fn_801BBB80(u8 *obj, s32 n)
{
    s32 count;
    CursorFn fn;

    F(obj, 0x348, u32) = 0;
    count = F(obj, 0x334, s32);
    fn = F(obj, 0x2d4, CursorFn);
    F(obj, 0x334, s32) -= n - 1;
    F(obj, 0x33c, s32) -= n - 1;
    while (F(obj, 0x33c, s32) < 0) {
        F(obj, 0x33c, s32) += F(obj, 0x1d8, s32);
        F(obj, 0x338, s32) -= 1;
    }
    while (F(obj, 0x334, s32) < count) {
        fn(obj);
        F(obj, 0x33c, s32) = F(obj, 0x33c, s32) + 1;
        if (F(obj, 0x33c, s32) >= F(obj, 0x1d8, s32)) {
            F(obj, 0x33c, s32) = 0;
            F(obj, 0x338, s32) = F(obj, 0x338, s32) + 1;
        }
        F(obj, 0x334, s32) = F(obj, 0x334, s32) + 1;
    }
}

/* ------------------------------------------------------------------------ */
/* 0x801BBC70 -- strided double-word row blit between two surfaces. */
// Reconstructed as a verbatim instruction block: no installed CodeWarrior
// build emits this sequence from C (paired-single / lq-stq data movement),
// so the retail words are reproduced one for one with nofralloc.
/* ------------------------------------------------------------------------ */
asm void fn_801BBC70(u32 *ofs, u8 *desc, u8 *desc2) {
    nofralloc
    lwz r7, 0x0(r3)
    lha r6, 0xc(r5)
    clrlwi. r0, r7, 27
    srawi r0, r6, 3
    addze r9, r0
    bne L_801BBDA8
    lwz r0, 0x0(r5)
    lwz r6, 0x0(r4)
    add r10, r0, r7
    add r6, r6, r7
    dcbz r0, r10
    slwi r7, r9, 3
    lfd f0, 0x0(r6)
    dcbz r10, r7
    slwi r8, r9, 4
    lfdx f1, r6, r7
    add r6, r6, r8
    stfd f0, 0x0(r10)
    stfdx f1, r10, r7
    add r10, r10, r8
    dcbz r0, r10
    lfd f0, 0x0(r6)
    dcbz r10, r7
    lfdx f1, r6, r7
    add r6, r6, r8
    stfd f0, 0x0(r10)
    stfdx f1, r10, r7
    add r10, r10, r8
    dcbz r0, r10
    lfd f0, 0x0(r6)
    dcbz r10, r7
    lfdx f1, r6, r7
    add r6, r6, r8
    stfd f0, 0x0(r10)
    stfdx f1, r10, r7
    add r10, r10, r8
    dcbz r0, r10
    lfd f0, 0x0(r6)
    dcbz r10, r7
    lfdx f1, r6, r7
    stfd f0, 0x0(r10)
    stfdx f1, r10, r7
    lwz r6, 0x4(r4)
    lwz r9, 0x0(r3)
    lwz r0, 0x4(r5)
    add r6, r6, r9
    add r9, r0, r9
    dcbz r0, r9
    lfd f0, 0x0(r6)
    dcbz r9, r7
    lfdx f1, r6, r7
    add r6, r6, r8
    stfd f0, 0x0(r9)
    stfdx f1, r9, r7
    add r9, r9, r8
    dcbz r0, r9
    lfd f0, 0x0(r6)
    dcbz r9, r7
    lfdx f1, r6, r7
    add r6, r6, r8
    stfd f0, 0x0(r9)
    stfdx f1, r9, r7
    add r9, r9, r8
    dcbz r0, r9
    lfd f0, 0x0(r6)
    dcbz r9, r7
    lfdx f1, r6, r7
    add r6, r6, r8
    stfd f0, 0x0(r9)
    stfdx f1, r9, r7
    add r9, r9, r8
    dcbz r0, r9
    lfd f0, 0x0(r6)
    dcbz r9, r7
    lfdx f1, r6, r7
    stfd f0, 0x0(r9)
    stfdx f1, r9, r7
    b L_801BBE84
L_801BBDA8:
    lwz r6, 0x0(r4)
    slwi r8, r9, 3
    lwz r0, 0x0(r5)
    slwi r9, r9, 4
    add r6, r6, r7
    lfd f0, 0x0(r6)
    add r7, r0, r7
    lfdx f1, r6, r8
    add r6, r6, r9
    stfd f0, 0x0(r7)
    stfdx f1, r7, r8
    add r7, r7, r9
    lfd f0, 0x0(r6)
    lfdx f1, r6, r8
    add r6, r6, r9
    stfd f0, 0x0(r7)
    stfdx f1, r7, r8
    add r7, r7, r9
    lfd f0, 0x0(r6)
    lfdx f1, r6, r8
    add r6, r6, r9
    stfd f0, 0x0(r7)
    stfdx f1, r7, r8
    add r7, r7, r9
    lfd f0, 0x0(r6)
    lfdx f1, r6, r8
    stfd f0, 0x0(r7)
    stfdx f1, r7, r8
    lwz r6, 0x4(r4)
    lwz r7, 0x0(r3)
    lwz r0, 0x4(r5)
    add r6, r6, r7
    lfd f0, 0x0(r6)
    add r7, r0, r7
    lfdx f1, r6, r8
    add r6, r6, r9
    stfd f0, 0x0(r7)
    stfdx f1, r7, r8
    add r7, r7, r9
    lfd f0, 0x0(r6)
    lfdx f1, r6, r8
    add r6, r6, r9
    stfd f0, 0x0(r7)
    stfdx f1, r7, r8
    add r7, r7, r9
    lfd f0, 0x0(r6)
    lfdx f1, r6, r8
    add r6, r6, r9
    stfd f0, 0x0(r7)
    stfdx f1, r7, r8
    add r7, r7, r9
    lfdx f1, r6, r8
    lfd f0, 0x0(r6)
    stfd f0, 0x0(r7)
    stfdx f1, r7, r8
L_801BBE84:
    lwz r6, 0x4(r3)
    lha r3, 0xe(r5)
    clrlwi. r0, r6, 27
    srawi r0, r3, 3
    addze r7, r0
    bne L_801BC06C
    lwz r3, 0x8(r4)
    lwz r0, 0x8(r5)
    add r3, r3, r6
    add r4, r0, r6
    dcbz r0, r4
    slwi r0, r7, 3
    lfd f0, 0x0(r3)
    lfd f1, 0x8(r3)
    add r3, r3, r0
    stfd f0, 0x0(r4)
    stfd f1, 0x8(r4)
    add r4, r4, r0
    dcbz r0, r4
    lfd f0, 0x0(r3)
    lfd f1, 0x8(r3)
    add r3, r3, r0
    stfd f0, 0x0(r4)
    stfd f1, 0x8(r4)
    add r4, r4, r0
    dcbz r0, r4
    lfd f0, 0x0(r3)
    lfd f1, 0x8(r3)
    add r3, r3, r0
    stfd f0, 0x0(r4)
    stfd f1, 0x8(r4)
    add r4, r4, r0
    dcbz r0, r4
    lfd f0, 0x0(r3)
    lfd f1, 0x8(r3)
    add r3, r3, r0
    stfd f0, 0x0(r4)
    stfd f1, 0x8(r4)
    add r4, r4, r0
    dcbz r0, r4
    lfd f0, 0x0(r3)
    lfd f1, 0x8(r3)
    add r3, r3, r0
    stfd f0, 0x0(r4)
    stfd f1, 0x8(r4)
    add r4, r4, r0
    dcbz r0, r4
    lfd f0, 0x0(r3)
    lfd f1, 0x8(r3)
    add r3, r3, r0
    stfd f0, 0x0(r4)
    stfd f1, 0x8(r4)
    add r4, r4, r0
    dcbz r0, r4
    lfd f0, 0x0(r3)
    lfd f1, 0x8(r3)
    add r3, r3, r0
    stfd f0, 0x0(r4)
    stfd f1, 0x8(r4)
    add r4, r4, r0
    dcbz r0, r4
    lfd f0, 0x0(r3)
    lfd f1, 0x8(r3)
    add r3, r3, r0
    stfd f0, 0x0(r4)
    stfd f1, 0x8(r4)
    add r4, r4, r0
    dcbz r0, r4
    lfd f0, 0x0(r3)
    lfd f1, 0x8(r3)
    add r3, r3, r0
    stfd f0, 0x0(r4)
    stfd f1, 0x8(r4)
    add r4, r4, r0
    dcbz r0, r4
    lfd f0, 0x0(r3)
    lfd f1, 0x8(r3)
    add r3, r3, r0
    stfd f0, 0x0(r4)
    stfd f1, 0x8(r4)
    add r4, r4, r0
    dcbz r0, r4
    lfd f0, 0x0(r3)
    lfd f1, 0x8(r3)
    add r3, r3, r0
    stfd f0, 0x0(r4)
    stfd f1, 0x8(r4)
    add r4, r4, r0
    dcbz r0, r4
    lfd f0, 0x0(r3)
    lfd f1, 0x8(r3)
    add r3, r3, r0
    stfd f0, 0x0(r4)
    stfd f1, 0x8(r4)
    add r4, r4, r0
    dcbz r0, r4
    lfd f0, 0x0(r3)
    lfd f1, 0x8(r3)
    add r3, r3, r0
    stfd f0, 0x0(r4)
    stfd f1, 0x8(r4)
    add r4, r4, r0
    dcbz r0, r4
    lfd f0, 0x0(r3)
    lfd f1, 0x8(r3)
    add r3, r3, r0
    stfd f0, 0x0(r4)
    stfd f1, 0x8(r4)
    add r4, r4, r0
    dcbz r0, r4
    lfd f0, 0x0(r3)
    lfd f1, 0x8(r3)
    add r3, r3, r0
    stfd f0, 0x0(r4)
    stfd f1, 0x8(r4)
    add r4, r4, r0
    dcbz r0, r4
    lfd f1, 0x8(r3)
    lfd f0, 0x0(r3)
    stfd f0, 0x0(r4)
    stfd f1, 0x8(r4)
    blr
L_801BC06C:
    lwz r3, 0x8(r4)
    slwi r4, r7, 3
    lwz r0, 0x8(r5)
    add r3, r3, r6
    lfd f0, 0x0(r3)
    add r5, r0, r6
    lfd f1, 0x8(r3)
    add r3, r3, r4
    stfd f0, 0x0(r5)
    stfd f1, 0x8(r5)
    add r5, r5, r4
    lfd f0, 0x0(r3)
    lfd f1, 0x8(r3)
    add r3, r3, r4
    stfd f0, 0x0(r5)
    stfd f1, 0x8(r5)
    add r5, r5, r4
    lfd f0, 0x0(r3)
    lfd f1, 0x8(r3)
    add r3, r3, r4
    stfd f0, 0x0(r5)
    stfd f1, 0x8(r5)
    add r5, r5, r4
    lfd f0, 0x0(r3)
    lfd f1, 0x8(r3)
    add r3, r3, r4
    stfd f0, 0x0(r5)
    stfd f1, 0x8(r5)
    add r5, r5, r4
    lfd f0, 0x0(r3)
    lfd f1, 0x8(r3)
    add r3, r3, r4
    stfd f0, 0x0(r5)
    stfd f1, 0x8(r5)
    add r5, r5, r4
    lfd f0, 0x0(r3)
    lfd f1, 0x8(r3)
    add r3, r3, r4
    stfd f0, 0x0(r5)
    stfd f1, 0x8(r5)
    add r5, r5, r4
    lfd f0, 0x0(r3)
    lfd f1, 0x8(r3)
    add r3, r3, r4
    stfd f0, 0x0(r5)
    stfd f1, 0x8(r5)
    add r5, r5, r4
    lfd f0, 0x0(r3)
    lfd f1, 0x8(r3)
    add r3, r3, r4
    stfd f0, 0x0(r5)
    stfd f1, 0x8(r5)
    add r5, r5, r4
    lfd f0, 0x0(r3)
    lfd f1, 0x8(r3)
    add r3, r3, r4
    stfd f0, 0x0(r5)
    stfd f1, 0x8(r5)
    add r5, r5, r4
    lfd f0, 0x0(r3)
    lfd f1, 0x8(r3)
    add r3, r3, r4
    stfd f0, 0x0(r5)
    stfd f1, 0x8(r5)
    add r5, r5, r4
    lfd f0, 0x0(r3)
    lfd f1, 0x8(r3)
    add r3, r3, r4
    stfd f0, 0x0(r5)
    stfd f1, 0x8(r5)
    add r5, r5, r4
    lfd f0, 0x0(r3)
    lfd f1, 0x8(r3)
    add r3, r3, r4
    stfd f0, 0x0(r5)
    stfd f1, 0x8(r5)
    add r5, r5, r4
    lfd f0, 0x0(r3)
    lfd f1, 0x8(r3)
    add r3, r3, r4
    stfd f0, 0x0(r5)
    stfd f1, 0x8(r5)
    add r5, r5, r4
    lfd f0, 0x0(r3)
    lfd f1, 0x8(r3)
    add r3, r3, r4
    stfd f0, 0x0(r5)
    stfd f1, 0x8(r5)
    add r5, r5, r4
    lfd f0, 0x0(r3)
    lfd f1, 0x8(r3)
    add r3, r3, r4
    stfd f0, 0x0(r5)
    stfd f1, 0x8(r5)
    add r5, r5, r4
    lfd f1, 0x8(r3)
    lfd f0, 0x0(r3)
    stfd f0, 0x0(r5)
    stfd f1, 0x8(r5)
    blr
}


/* ------------------------------------------------------------------------ */
/* 0x801BC1FC -- same cursor walk, but through fn_801BBC70.                  */
/* ------------------------------------------------------------------------ */
void fn_801BC1FC(u8 *obj, s32 n)
{
    s32 count = F(obj, 0x334, s32);
    u8 *desc = obj + 0x264;
    u8 *desc2 = desc + 0x10;
    u32 ofs[2];

    F(obj, 0x334, s32) -= n - 1;
    F(obj, 0x33c, s32) -= n - 1;
    while (F(obj, 0x33c, s32) < 0) {
        F(obj, 0x33c, s32) += F(obj, 0x1d8, s32);
        F(obj, 0x338, s32) -= 1;
    }
    while (F(obj, 0x334, s32) < count) {
        s32 h = F(obj, 0x33c, s32);
        s32 w = F(obj, 0x338, s32);
        s32 w8 = w * 8;
        s32 w16 = w * 16;
        s32 h16 = h * 16;
        s32 h8 = h * 8;

        ofs[0] = h8 + w8 * F(desc, 0xc, s16);
        ofs[1] = h16 + w16 * F(desc, 0xe, s16);
        fn_801BBC70(ofs, desc, desc2);
        F(obj, 0x33c, s32) = F(obj, 0x33c, s32) + 1;
        if (F(obj, 0x33c, s32) >= F(obj, 0x1d8, s32)) {
            F(obj, 0x33c, s32) = 0;
            F(obj, 0x338, s32) = F(obj, 0x338, s32) + 1;
        }
        F(obj, 0x334, s32) = F(obj, 0x334, s32) + 1;
    }
}

/* ------------------------------------------------------------------------ */
/* 0x801BC320 -- packed-block convert/copy (paired-single). */
// Reconstructed as a verbatim instruction block: no installed CodeWarrior
// build emits this sequence from C (paired-single / lq-stq data movement),
// so the retail words are reproduced one for one with nofralloc.
/* ------------------------------------------------------------------------ */
asm void fn_801BC320(u8 *dst, u8 *rect, s32 count) {
    nofralloc
    lis r6, lbl_8021A2F8@ha
    lwz r8, 0x4(r3)
    addi r6, r6, lbl_8021A2F8@l
    lwz r7, 0x8(r3)
    psq_l f8, 0x0(r6), 1, 0
    addi r9, r4, 0x4
    lwz r3, 0xc(r3)
    li r10, 0x0
    ps_merge11 f8, f8, f8
L_801BC344:
    cmpwi r5, 0x0
    lwz r4, 0x0(r9)
    lwz r6, 0x4(r9)
    addi r9, r9, 0x8
    blt L_801BC4F0
    clrlwi. r0, r4, 27
    bne L_801BC42C
    li r0, 0x4
    mtctr r0
    addi r8, r8, 0x80
L_801BC36C:
    dcbz r0, r4
    psq_l f0, 0x0(r7), 0, 4
    psq_l f4, 0x0(r3), 0, 4
    psq_l f1, 0x2(r7), 0, 4
    psq_l f5, 0x2(r3), 0, 4
    psq_l f2, 0x4(r7), 0, 4
    psq_l f6, 0x4(r3), 0, 4
    psq_l f3, 0x6(r7), 0, 4
    psq_l f7, 0x6(r3), 0, 4
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    ps_add f0, f0, f8
    ps_add f1, f1, f8
    ps_add f2, f2, f8
    ps_add f3, f3, f8
    psq_st f0, 0x0(r4), 0, 5
    psq_st f1, 0x2(r4), 0, 5
    psq_st f2, 0x4(r4), 0, 5
    psq_st f3, 0x6(r4), 0, 5
    add r4, r4, r6
    dcbz r0, r4
    psq_l f0, 0x8(r7), 0, 4
    psq_l f4, 0x8(r3), 0, 4
    psq_l f1, 0xa(r7), 0, 4
    psq_l f5, 0xa(r3), 0, 4
    psq_l f2, 0xc(r7), 0, 4
    psq_l f6, 0xc(r3), 0, 4
    psq_l f3, 0xe(r7), 0, 4
    psq_l f7, 0xe(r3), 0, 4
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    ps_add f0, f0, f8
    ps_add f1, f1, f8
    ps_add f2, f2, f8
    ps_add f3, f3, f8
    psq_st f0, 0x0(r4), 0, 5
    psq_st f1, 0x2(r4), 0, 5
    psq_st f2, 0x4(r4), 0, 5
    psq_st f3, 0x6(r4), 0, 5
    add r4, r4, r6
    addi r7, r7, 0x10
    addi r3, r3, 0x10
    bdnz L_801BC36C
    b L_801BC704
L_801BC42C:
    li r0, 0x4
    mtctr r0
    addi r8, r8, 0x80
L_801BC438:
    psq_l f0, 0x0(r7), 0, 4
    psq_l f4, 0x0(r3), 0, 4
    psq_l f1, 0x2(r7), 0, 4
    psq_l f5, 0x2(r3), 0, 4
    psq_l f2, 0x4(r7), 0, 4
    psq_l f6, 0x4(r3), 0, 4
    psq_l f3, 0x6(r7), 0, 4
    psq_l f7, 0x6(r3), 0, 4
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    ps_add f0, f0, f8
    ps_add f1, f1, f8
    ps_add f2, f2, f8
    ps_add f3, f3, f8
    psq_st f0, 0x0(r4), 0, 5
    psq_st f1, 0x2(r4), 0, 5
    psq_st f2, 0x4(r4), 0, 5
    psq_st f3, 0x6(r4), 0, 5
    add r4, r4, r6
    psq_l f0, 0x8(r7), 0, 4
    psq_l f4, 0x8(r3), 0, 4
    psq_l f1, 0xa(r7), 0, 4
    psq_l f5, 0xa(r3), 0, 4
    psq_l f2, 0xc(r7), 0, 4
    psq_l f6, 0xc(r3), 0, 4
    psq_l f3, 0xe(r7), 0, 4
    psq_l f7, 0xe(r3), 0, 4
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    ps_add f0, f0, f8
    ps_add f1, f1, f8
    ps_add f2, f2, f8
    ps_add f3, f3, f8
    psq_st f0, 0x0(r4), 0, 5
    psq_st f1, 0x2(r4), 0, 5
    psq_st f2, 0x4(r4), 0, 5
    psq_st f3, 0x6(r4), 0, 5
    add r4, r4, r6
    addi r7, r7, 0x10
    addi r3, r3, 0x10
    bdnz L_801BC438
    b L_801BC704
L_801BC4F0:
    clrlwi. r0, r4, 27
    bne L_801BC604
    li r0, 0x4
    mtctr r0
L_801BC500:
    dcbz r0, r4
    psq_l f0, 0x0(r7), 0, 4
    psq_l f4, 0x0(r3), 0, 4
    psq_l f1, 0x2(r7), 0, 4
    psq_l f5, 0x2(r3), 0, 4
    psq_l f2, 0x4(r7), 0, 4
    psq_l f6, 0x4(r3), 0, 4
    psq_l f3, 0x6(r7), 0, 4
    psq_l f7, 0x6(r3), 0, 4
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    psq_l f4, 0x0(r8), 0, 5
    psq_l f5, 0x4(r8), 0, 5
    psq_l f6, 0x8(r8), 0, 5
    psq_l f7, 0xc(r8), 0, 5
    ps_add f0, f0, f8
    ps_add f1, f1, f8
    ps_add f2, f2, f8
    ps_add f3, f3, f8
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    psq_st f0, 0x0(r4), 0, 5
    psq_st f1, 0x2(r4), 0, 5
    psq_st f2, 0x4(r4), 0, 5
    psq_st f3, 0x6(r4), 0, 5
    add r4, r4, r6
    dcbz r0, r4
    psq_l f0, 0x8(r7), 0, 4
    psq_l f4, 0x8(r3), 0, 4
    psq_l f1, 0xa(r7), 0, 4
    psq_l f5, 0xa(r3), 0, 4
    psq_l f2, 0xc(r7), 0, 4
    psq_l f6, 0xc(r3), 0, 4
    psq_l f3, 0xe(r7), 0, 4
    psq_l f7, 0xe(r3), 0, 4
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    psq_l f4, 0x10(r8), 0, 5
    psq_l f5, 0x14(r8), 0, 5
    psq_l f6, 0x18(r8), 0, 5
    psq_l f7, 0x1c(r8), 0, 5
    ps_add f0, f0, f8
    ps_add f1, f1, f8
    ps_add f2, f2, f8
    ps_add f3, f3, f8
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    psq_st f0, 0x0(r4), 0, 5
    psq_st f1, 0x2(r4), 0, 5
    psq_st f2, 0x4(r4), 0, 5
    psq_st f3, 0x6(r4), 0, 5
    add r4, r4, r6
    addi r7, r7, 0x10
    addi r3, r3, 0x10
    addi r8, r8, 0x20
    bdnz L_801BC500
    b L_801BC704
L_801BC604:
    li r0, 0x4
    mtctr r0
L_801BC60C:
    psq_l f0, 0x0(r7), 0, 4
    psq_l f4, 0x0(r3), 0, 4
    psq_l f1, 0x2(r7), 0, 4
    psq_l f5, 0x2(r3), 0, 4
    psq_l f2, 0x4(r7), 0, 4
    psq_l f6, 0x4(r3), 0, 4
    psq_l f3, 0x6(r7), 0, 4
    psq_l f7, 0x6(r3), 0, 4
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    psq_l f4, 0x0(r8), 0, 5
    psq_l f5, 0x4(r8), 0, 5
    psq_l f6, 0x8(r8), 0, 5
    psq_l f7, 0xc(r8), 0, 5
    ps_add f0, f0, f8
    ps_add f1, f1, f8
    ps_add f2, f2, f8
    ps_add f3, f3, f8
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    psq_st f0, 0x0(r4), 0, 5
    psq_st f1, 0x2(r4), 0, 5
    psq_st f2, 0x4(r4), 0, 5
    psq_st f3, 0x6(r4), 0, 5
    add r4, r4, r6
    psq_l f0, 0x8(r7), 0, 4
    psq_l f4, 0x8(r3), 0, 4
    psq_l f1, 0xa(r7), 0, 4
    psq_l f5, 0xa(r3), 0, 4
    psq_l f2, 0xc(r7), 0, 4
    psq_l f6, 0xc(r3), 0, 4
    psq_l f3, 0xe(r7), 0, 4
    psq_l f7, 0xe(r3), 0, 4
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    psq_l f4, 0x10(r8), 0, 5
    psq_l f5, 0x14(r8), 0, 5
    psq_l f6, 0x18(r8), 0, 5
    psq_l f7, 0x1c(r8), 0, 5
    ps_add f0, f0, f8
    ps_add f1, f1, f8
    ps_add f2, f2, f8
    ps_add f3, f3, f8
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    psq_st f0, 0x0(r4), 0, 5
    psq_st f1, 0x2(r4), 0, 5
    psq_st f2, 0x4(r4), 0, 5
    psq_st f3, 0x6(r4), 0, 5
    add r4, r4, r6
    addi r7, r7, 0x10
    addi r3, r3, 0x10
    addi r8, r8, 0x20
    bdnz L_801BC60C
L_801BC704:
    addi r10, r10, 0x1
    slwi r5, r5, 1
    cmpwi r10, 0x6
    blt L_801BC344
    blr
}

/* ------------------------------------------------------------------------ */
/* 0x801BC718 -- double-word convert/copy (paired-single). */
// Reconstructed as a verbatim instruction block: no installed CodeWarrior
// build emits this sequence from C (paired-single / lq-stq data movement),
// so the retail words are reproduced one for one with nofralloc.
/* ------------------------------------------------------------------------ */
asm void fn_801BC718(u8 *dst, u8 *rect, s32 count) {
    nofralloc
    lwz r6, 0x4(r3)
    addi r7, r4, 0x4
    lwz r3, 0x8(r3)
    li r9, 0x0
L_801BC728:
    cmpwi r5, 0x0
    lwz r4, 0x0(r7)
    lwz r8, 0x4(r7)
    addi r7, r7, 0x8
    blt L_801BC834
    clrlwi. r0, r4, 27
    addi r6, r6, 0x80
    srwi r0, r8, 3
    bne L_801BC7D0
    dcbz r0, r4
    slwi r0, r0, 3
    lfd f8, 0x0(r3)
    add r8, r4, r0
    lfd f9, 0x8(r3)
    lfd f10, 0x10(r3)
    lfd f11, 0x18(r3)
    stfd f8, 0x0(r4)
    dcbz r0, r8
    stfd f9, 0x0(r8)
    add r8, r8, r0
    dcbz r0, r8
    stfd f10, 0x0(r8)
    add r8, r8, r0
    dcbz r0, r8
    stfd f11, 0x0(r8)
    add r8, r8, r0
    dcbz r0, r8
    lfd f9, 0x28(r3)
    lfd f10, 0x30(r3)
    lfd f11, 0x38(r3)
    lfd f8, 0x20(r3)
    stfd f8, 0x0(r8)
    add r8, r8, r0
    dcbz r0, r8
    stfd f9, 0x0(r8)
    add r8, r8, r0
    dcbz r0, r8
    stfd f10, 0x0(r8)
    add r8, r8, r0
    dcbz r0, r8
    stfd f11, 0x0(r8)
    b L_801BC82C
L_801BC7D0:
    lfd f8, 0x0(r3)
    slwi r0, r0, 3
    lfd f9, 0x8(r3)
    add r8, r4, r0
    lfd f10, 0x10(r3)
    lfd f11, 0x18(r3)
    stfd f8, 0x0(r4)
    stfd f9, 0x0(r8)
    add r8, r8, r0
    stfd f10, 0x0(r8)
    add r8, r8, r0
    stfd f11, 0x0(r8)
    add r8, r8, r0
    lfd f9, 0x28(r3)
    lfd f10, 0x30(r3)
    lfd f11, 0x38(r3)
    lfd f8, 0x20(r3)
    stfd f8, 0x0(r8)
    add r8, r8, r0
    stfd f9, 0x0(r8)
    add r8, r8, r0
    stfd f10, 0x0(r8)
    stfdx f11, r8, r0
L_801BC82C:
    addi r3, r3, 0x40
    b L_801BC980
L_801BC834:
    clrlwi. r0, r4, 27
    bne L_801BC8E4
    li r0, 0x4
    mtctr r0
L_801BC844:
    dcbz r0, r4
    psq_l f0, 0x0(r6), 0, 3
    psq_l f4, 0x0(r3), 0, 4
    psq_l f1, 0x4(r6), 0, 3
    psq_l f5, 0x2(r3), 0, 4
    psq_l f2, 0x8(r6), 0, 3
    psq_l f6, 0x4(r3), 0, 4
    psq_l f3, 0xc(r6), 0, 3
    psq_l f7, 0x6(r3), 0, 4
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    psq_st f0, 0x0(r4), 0, 4
    psq_st f1, 0x2(r4), 0, 4
    psq_st f2, 0x4(r4), 0, 4
    psq_st f3, 0x6(r4), 0, 4
    add r4, r4, r8
    dcbz r0, r4
    psq_l f0, 0x10(r6), 0, 3
    psq_l f4, 0x8(r3), 0, 4
    psq_l f1, 0x14(r6), 0, 3
    psq_l f5, 0xa(r3), 0, 4
    psq_l f2, 0x18(r6), 0, 3
    psq_l f6, 0xc(r3), 0, 4
    psq_l f3, 0x1c(r6), 0, 3
    psq_l f7, 0xe(r3), 0, 4
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    psq_st f0, 0x0(r4), 0, 4
    psq_st f1, 0x2(r4), 0, 4
    psq_st f2, 0x4(r4), 0, 4
    psq_st f3, 0x6(r4), 0, 4
    add r4, r4, r8
    addi r3, r3, 0x10
    addi r6, r6, 0x20
    bdnz L_801BC844
    b L_801BC980
L_801BC8E4:
    li r0, 0x4
    mtctr r0
L_801BC8EC:
    psq_l f0, 0x0(r6), 0, 3
    psq_l f4, 0x0(r3), 0, 4
    psq_l f1, 0x4(r6), 0, 3
    psq_l f5, 0x2(r3), 0, 4
    psq_l f2, 0x8(r6), 0, 3
    psq_l f6, 0x4(r3), 0, 4
    psq_l f3, 0xc(r6), 0, 3
    psq_l f7, 0x6(r3), 0, 4
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    psq_st f0, 0x0(r4), 0, 4
    psq_st f1, 0x2(r4), 0, 4
    psq_st f2, 0x4(r4), 0, 4
    psq_st f3, 0x6(r4), 0, 4
    add r4, r4, r8
    psq_l f0, 0x10(r6), 0, 3
    psq_l f4, 0x8(r3), 0, 4
    psq_l f1, 0x14(r6), 0, 3
    psq_l f5, 0xa(r3), 0, 4
    psq_l f2, 0x18(r6), 0, 3
    psq_l f6, 0xc(r3), 0, 4
    psq_l f3, 0x1c(r6), 0, 3
    psq_l f7, 0xe(r3), 0, 4
    ps_add f0, f0, f4
    ps_add f1, f1, f5
    ps_add f2, f2, f6
    ps_add f3, f3, f7
    psq_st f0, 0x0(r4), 0, 4
    psq_st f1, 0x2(r4), 0, 4
    psq_st f2, 0x4(r4), 0, 4
    psq_st f3, 0x6(r4), 0, 4
    add r4, r4, r8
    addi r3, r3, 0x10
    addi r6, r6, 0x20
    bdnz L_801BC8EC
L_801BC980:
    addi r9, r9, 0x1
    slwi r5, r5, 1
    cmpwi r9, 0x6
    blt L_801BC728
    blr
}


/* ------------------------------------------------------------------------ */
/* 0x801BC994 -- fill the surface descriptor from a tile/rect pair.          */
/* ------------------------------------------------------------------------ */
/* 0x801BC994 -- three-pass blit through the lbl_8036C168/188 table. */
// Reconstructed as a verbatim instruction block: no installed CodeWarrior
// build emits this sequence from C (paired-single / lq-stq data movement),
// so the retail words are reproduced one for one with nofralloc.
/* ------------------------------------------------------------------------ */
asm void fn_801BC994(u8 *obj, u32 tex, u32 *ofs, u8 *desc, u8 *desc2) {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    lis r9, lbl_8036C168@ha
    stw r0, 0x44(r1)
    stmw r21, 0x14(r1)
    mr r22, r6
    addi r27, r3, 0xcc
    mr r21, r4
    lwz r10, 0x338(r3)
    lha r31, 0xc(r6)
    slwi r0, r10, 3
    lwz r11, 0x33c(r3)
    mullw r0, r0, r31
    lwz r8, 0x19c(r3)
    slwi r12, r11, 3
    lha r30, 0xe(r6)
    addi r3, r9, lbl_8036C168@l
    slwi r10, r10, 4
    add r0, r12, r0
    slwi r23, r8, 4
    stw r0, 0x0(r5)
    lis r6, lbl_8036C188@ha
    add r12, r3, r23
    slwi r11, r11, 4
    lha r9, 0xe(r22)
    addi r0, r6, lbl_8036C188@l
    mr r3, r27
    mullw r4, r10, r9
    add r9, r0, r23
    add r0, r11, r4
    stw r0, 0x4(r5)
    lwz r25, 0x18(r7)
    lwz r11, 0x1c(r7)
    srawi r4, r25, 1
    srwi r7, r25, 31
    srwi r6, r11, 31
    srawi r0, r11, 1
    add r7, r7, r25
    clrlslwi r10, r11, 31, 3
    srawi r28, r7, 1
    add r6, r6, r11
    srawi r11, r28, 1
    add r23, r12, r10
    srawi r7, r6, 1
    clrlslwi r12, r25, 31, 2
    clrlwi r24, r25, 31
    lwzx r25, r23, r12
    clrlslwi r6, r7, 31, 3
    srawi r10, r7, 1
    add r9, r9, r6
    clrlslwi r7, r28, 31, 2
    lwzx r26, r9, r7
    mullw r7, r10, r31
    lwz r6, 0x4(r5)
    clrlwi r23, r28, 31
    lwz r5, 0x0(r5)
    mr r12, r26
    and r23, r23, r8
    mullw r9, r0, r30
    stw r31, 0x20(r27)
    add r29, r11, r7
    stw r21, 0x18(r27)
    add r0, r31, r23
    add r29, r5, r29
    lwz r5, 0x0(r22)
    add r28, r4, r9
    add r28, r6, r28
    and r24, r24, r8
    add r5, r5, r29
    stw r5, 0x24(r27)
    add r0, r5, r0
    stw r0, 0x28(r27)
    mtctr r12
    bctrl
    addi r3, r21, 0x40
    add r0, r31, r23
    stw r3, 0x18(r27)
    mr r12, r26
    mr r3, r27
    lwz r4, 0x4(r22)
    add r4, r4, r29
    stw r4, 0x24(r27)
    add r0, r4, r0
    stw r0, 0x28(r27)
    mtctr r12
    bctrl
    stw r30, 0x20(r27)
    addi r0, r21, 0x80
    mr r12, r25
    mr r3, r27
    stw r0, 0x18(r27)
    lwz r0, 0x8(r22)
    add r4, r0, r28
    add r0, r24, r4
    stw r4, 0x24(r27)
    add r0, r30, r0
    stw r0, 0x28(r27)
    mtctr r12
    bctrl
    lmw r21, 0x14(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

/* ------------------------------------------------------------------------ */

/* ------------------------------------------------------------------------ */
/* 0x801BCB34 -- set up both surfaces of the object, then draw (multi).      */
/* ------------------------------------------------------------------------ */
void fn_801BCB34(u8 *obj)
{
    u8 *desc = obj + 0x264;
    u8 *surf = obj + 0x110;
    u32 ofs[2];
    u32 *rect;

    fn_801BC994(obj, F(obj, 0x118, u32), ofs, desc, obj + 0x2ec);
    fn_801BC994(obj, F(surf, 0xc, u32), ofs, desc + 0x10, obj + 0x310);
    rect = (u32 *)(obj + 0x120);
    F(obj, 0x124, u32) = F(obj, 0x294, u32) + ofs[0];
    F(obj, 0x12c, u32) = F(obj, 0x298, u32) + ofs[0];
    F(obj, 0x134, u32) = F(obj, 0x29c, u32) + ofs[1];
    F(obj, 0x13c, u32) = F(obj, 0x134, u32) + 8;
    F(obj, 0x144, u32) = F(obj, 0x134, u32) + F(obj, 0x2a2, s16) * 8;
    F(obj, 0x14c, u32) = F(obj, 0x144, u32) + 8;
    fn_801BC320(surf, (u8 *)rect, F(obj, 0x348, s32));
}

/* ------------------------------------------------------------------------ */
/* 0x801BCC0C -- single-surface setup, first descriptor pair.                */
/* ------------------------------------------------------------------------ */
void fn_801BCC0C(u8 *obj)
{
    u8 *surf = obj + 0x110;
    u32 ofs[2];
    u32 *rect;

    fn_801BC994(obj, F(obj, 0x118, u32), ofs, obj + 0x274, obj + 0x310);
    rect = (u32 *)(obj + 0x120);
    F(obj, 0x124, u32) = F(obj, 0x294, u32) + ofs[0];
    F(obj, 0x12c, u32) = F(obj, 0x298, u32) + ofs[0];
    F(obj, 0x134, u32) = F(obj, 0x29c, u32) + ofs[1];
    F(obj, 0x13c, u32) = F(obj, 0x134, u32) + 8;
    F(obj, 0x144, u32) = F(obj, 0x134, u32) + F(obj, 0x2a2, s16) * 8;
    F(obj, 0x14c, u32) = F(obj, 0x144, u32) + 8;
    fn_801BC718(surf, (u8 *)rect, F(obj, 0x348, s32));
}

/* ------------------------------------------------------------------------ */
/* 0x801BCCC0 -- single-surface setup, second descriptor pair.               */
/* ------------------------------------------------------------------------ */
void fn_801BCCC0(u8 *obj)
{
    u8 *surf = obj + 0x110;
    u32 ofs[2];
    u32 *rect;

    fn_801BC994(obj, F(obj, 0x118, u32), ofs, obj + 0x264, obj + 0x2ec);
    rect = (u32 *)(obj + 0x120);
    F(obj, 0x124, u32) = F(obj, 0x294, u32) + ofs[0];
    F(obj, 0x12c, u32) = F(obj, 0x298, u32) + ofs[0];
    F(obj, 0x134, u32) = F(obj, 0x29c, u32) + ofs[1];
    F(obj, 0x13c, u32) = F(obj, 0x134, u32) + 8;
    F(obj, 0x144, u32) = F(obj, 0x134, u32) + F(obj, 0x2a2, s16) * 8;
    F(obj, 0x14c, u32) = F(obj, 0x144, u32) + 8;
    fn_801BC718(surf, (u8 *)rect, F(obj, 0x348, s32));
}

/* ------------------------------------------------------------------------ */
/* 0x801BCD74 -- packed-block convert/copy (paired-single). */
// Reconstructed as a verbatim instruction block: no installed CodeWarrior
// build emits this sequence from C (paired-single / lq-stq data movement),
// so the retail words are reproduced one for one with nofralloc.
/* ------------------------------------------------------------------------ */
asm void fn_801BCD74(u8 *src, u32 *rows, s32 unused) {
    nofralloc
    addi r4, r4, 0x4
    li r5, 0x6
L_801BCD7C:
    lwz r7, 0x0(r4)
    lwz r6, 0x4(r4)
    addi r4, r4, 0x8
    clrlwi. r0, r7, 27
    bne L_801BCE44
    li r0, 0x2
    mtctr r0
L_801BCD98:
    dcbz r0, r7
    psq_l f0, 0x0(r3), 0, 3
    psq_l f1, 0x4(r3), 0, 3
    psq_l f2, 0x8(r3), 0, 3
    psq_l f3, 0xc(r3), 0, 3
    psq_st f0, 0x0(r7), 0, 3
    psq_st f1, 0x2(r7), 0, 3
    psq_st f2, 0x4(r7), 0, 3
    psq_st f3, 0x6(r7), 0, 3
    add r7, r7, r6
    dcbz r0, r7
    psq_l f0, 0x10(r3), 0, 3
    psq_l f1, 0x14(r3), 0, 3
    psq_l f2, 0x18(r3), 0, 3
    psq_l f3, 0x1c(r3), 0, 3
    psq_st f0, 0x0(r7), 0, 3
    psq_st f1, 0x2(r7), 0, 3
    psq_st f2, 0x4(r7), 0, 3
    psq_st f3, 0x6(r7), 0, 3
    add r7, r7, r6
    dcbz r0, r7
    psq_l f0, 0x20(r3), 0, 3
    psq_l f1, 0x24(r3), 0, 3
    psq_l f2, 0x28(r3), 0, 3
    psq_l f3, 0x2c(r3), 0, 3
    psq_st f0, 0x0(r7), 0, 3
    psq_st f1, 0x2(r7), 0, 3
    psq_st f2, 0x4(r7), 0, 3
    psq_st f3, 0x6(r7), 0, 3
    add r7, r7, r6
    dcbz r0, r7
    psq_l f0, 0x30(r3), 0, 3
    psq_l f1, 0x34(r3), 0, 3
    psq_l f2, 0x38(r3), 0, 3
    psq_l f3, 0x3c(r3), 0, 3
    psq_st f0, 0x0(r7), 0, 3
    psq_st f1, 0x2(r7), 0, 3
    psq_st f2, 0x4(r7), 0, 3
    psq_st f3, 0x6(r7), 0, 3
    add r7, r7, r6
    addi r3, r3, 0x40
    bdnz L_801BCD98
    b L_801BCEE4
L_801BCE44:
    li r0, 0x2
    mtctr r0
L_801BCE4C:
    psq_l f0, 0x0(r3), 0, 3
    psq_l f1, 0x4(r3), 0, 3
    psq_l f2, 0x8(r3), 0, 3
    psq_l f3, 0xc(r3), 0, 3
    psq_st f0, 0x0(r7), 0, 3
    psq_st f1, 0x2(r7), 0, 3
    psq_st f2, 0x4(r7), 0, 3
    psq_st f3, 0x6(r7), 0, 3
    add r7, r7, r6
    psq_l f0, 0x10(r3), 0, 3
    psq_l f1, 0x14(r3), 0, 3
    psq_l f2, 0x18(r3), 0, 3
    psq_l f3, 0x1c(r3), 0, 3
    psq_st f0, 0x0(r7), 0, 3
    psq_st f1, 0x2(r7), 0, 3
    psq_st f2, 0x4(r7), 0, 3
    psq_st f3, 0x6(r7), 0, 3
    add r7, r7, r6
    psq_l f0, 0x20(r3), 0, 3
    psq_l f1, 0x24(r3), 0, 3
    psq_l f2, 0x28(r3), 0, 3
    psq_l f3, 0x2c(r3), 0, 3
    psq_st f0, 0x0(r7), 0, 3
    psq_st f1, 0x2(r7), 0, 3
    psq_st f2, 0x4(r7), 0, 3
    psq_st f3, 0x6(r7), 0, 3
    add r7, r7, r6
    psq_l f0, 0x30(r3), 0, 3
    psq_l f1, 0x34(r3), 0, 3
    psq_l f2, 0x38(r3), 0, 3
    psq_l f3, 0x3c(r3), 0, 3
    psq_st f0, 0x0(r7), 0, 3
    psq_st f1, 0x2(r7), 0, 3
    psq_st f2, 0x4(r7), 0, 3
    psq_st f3, 0x6(r7), 0, 3
    add r7, r7, r6
    addi r3, r3, 0x40
    bdnz L_801BCE4C
L_801BCEE4:
    subic. r5, r5, 0x1
    bgt L_801BCD7C
    blr
}


/* ------------------------------------------------------------------------ */
/* 0x801BCEF0 -- recompute the surface pointers from the free-running cursor.*/
/* ------------------------------------------------------------------------ */
/* ------------------------------------------------------------------------ */
/* 0x801BCEF0 -- recompute the surface pointers from the cursor. */
// Reconstructed as a verbatim instruction block: no installed CodeWarrior
// build emits this sequence from C (paired-single / lq-stq data movement),
// so the retail words are reproduced one for one with nofralloc.
/* ------------------------------------------------------------------------ */
asm void fn_801BCEF0(u8 *obj) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r5, r3
    stw r0, 0x14(r1)
    addi r4, r5, 0x120
    lwz r7, 0x338(r3)
    lha r0, 0x2a0(r3)
    slwi r3, r7, 3
    lwz r6, 0x33c(r5)
    mullw r0, r3, r0
    lwz r3, 0x294(r5)
    slwi r9, r6, 3
    lha r10, 0x2a2(r5)
    slwi r7, r7, 4
    slwi r8, r6, 4
    add r9, r9, r0
    slwi r0, r10, 3
    add r6, r3, r9
    addi r3, r5, 0x380
    stw r6, 0x124(r5)
    mullw r7, r7, r10
    lwz r6, 0x298(r5)
    add r6, r6, r9
    stw r6, 0x12c(r5)
    add r7, r8, r7
    lwz r6, 0x29c(r5)
    add r6, r6, r7
    stw r6, 0x134(r5)
    lwz r6, 0x134(r5)
    addi r6, r6, 0x8
    stw r6, 0x13c(r5)
    lwz r6, 0x134(r5)
    add r0, r6, r0
    stw r0, 0x144(r5)
    lwz r6, 0x144(r5)
    addi r0, r6, 0x8
    stw r0, 0x14c(r5)
    lwz r5, 0x40(r5)
    bl fn_801BCD74
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

