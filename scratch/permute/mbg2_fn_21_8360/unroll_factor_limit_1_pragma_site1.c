#include "types.h"
#pragma ppc_unroll_factor_limit 1
#include "m2c_macros.h"

typedef struct Sub {
    u8  b00;          /* 0x00 */
    u8  pad01[3];
    u32 w04;          /* 0x04 */
    u32 w08;          /* 0x08 */
    u8  pad0C[4];
    u32 w10;          /* 0x10 */
    u32 w14;          /* 0x14 */
    u8  pad18[4];
    u8  b1C;          /* 0x1C */
    u8  pad1D[3];
    u32 w20;          /* 0x20 */
    u8  pad24[0x1A];
    u16 h3E;          /* 0x3E */
    u16 h40;          /* 0x40 */
    u8  pad42[8];
    u8  b4A;          /* 0x4A */
} Sub;

typedef struct Glb {
    u8  pad000[0x364];
    u32 w364;         /* 0x364 */
    u8  pad368[0x1C];
    s32 w384;         /* 0x384 */
    u8  pad388[8];
    s32 w390;         /* 0x390 */
    s32 w394;         /* 0x394 */
    s16 h398;         /* 0x398 */
    s8  b39A;         /* 0x39A */
} Glb;

extern u8 lbl_21_bss_18[];
s8 fn_21_8020(u16 id);

s16 fn_21_8360(void) {
    u8 *base;
    Glb *g;
    Sub *p;
    Sub *q;
    s32 sum;
    s32 tuned;
    u16 saved;
    s16 prod;
    u8 r;

    base = lbl_21_bss_18;
    g = (Glb *)base;
    if (g->b39A == 0) {
        g->h398 = 0;
        g->b39A = 1;
    }
    sum = g->w390 + 1;
    p = (Sub *)(base + 0xBC);
    g->w394 = g->w394 + 1;
    saved = (u16)p->w08;
    g->w390 = sum;
    if (p->b00 == 0 || p->w20 == 0) {
        p = (Sub *)(base + 0xBC);
        if (p->h3E != 0) {
            p->h3E = (u16)(p->h3E - 1);
        }
    } else {
        if (p->h3E < 0x20U) {
            p->h3E = (u16)(p->h3E + 1);
        }
    }
    q = (Sub *)(base + 0xBC);
    r = fn_21_8020(M2C_FIELD(q, u16 *, 4));
    tuned = ((0x7F - g->w384) >> 3) + 0x10;
    sum = p->w04 + p->w08;
    prod = (s16)(r * (u8)tuned);
    p->w04 = (u32)sum;
    p->b1C = (u8)tuned;
    p->w04 = (u32)(sum & 0x1FFFFFU);
    p->h40 = saved;
    if (q->w14 == 0) {
        if (g->w364 != 0) {
            if (q->w10 != 0) {
                q->w10 = q->w10 - 1;
            }
        }
        if (q->w10 == 0 && q->w14 == 0) {
            ((Sub *)base)->b00 = 0;
        }
        p = (Sub *)(base + 0xBC);
        if (p->w20 != 0 && g->w364 != 0) {
            p->w20 = p->w20 - 1;
        }
    }
    p = (Sub *)(base + 0xBC);
    if (p->w20 == 0 && q->w14 == 0) {
        ((Sub *)base)->b00 = 0;
    }
    p = (Sub *)(base + 0xBC);
    if (p->b4A != 0) {
        p->b4A = (u8)(p->b4A - 1);
    }
    p = (Sub *)(base + 0xBC);
    return (s16)((prod * (s32)p->h3E) >> 5);
}
