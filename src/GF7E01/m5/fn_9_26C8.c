#include "types.h"

/* fn_9_26C8 — 16-byte-aligned block at sp+0x10 (0x90 bytes), two saved registers -> 0xC0 frame.
 *   0x10..0x4C matrix   0x50..0x7C pass-1 params (0x5C is padding, never written)
 *   0x80..0x94 pass-2 params   0xA0..0xAC int->double scratch
 */
typedef f32 A16[4] __attribute__((aligned(16)));

typedef struct Bss9 {
    u8 pad000[0x190];
    u8 *f190;                /* 0x190 */
    u8 pad194[0x260 - 0x194];
    u8 *f260;                /* 0x260 */
    u8 pad264[0x270 - 0x264];
    s32 f270;                /* 0x270 */
    s32 f274;                /* 0x274 */
} Bss9;

typedef struct Ent9 {
    u8 pad0[7];
    s8 f7;                   /* 0x07 */
    s8 f8;                   /* 0x08 */
    u8 pad9[3];
    void (*fc)(u8 *);        /* 0x0C */
} Ent9;

extern Bss9 lbl_9_bss_0;
extern const f32 lbl_9_rodata_CC;
extern const f32 lbl_9_rodata_D0;
extern const f32 lbl_9_rodata_D8;
extern s32 lbl_9_data_520[];

extern void *fn_8_4E4C(u8 *);
extern void fn_8015CD34(void);
extern void fn_8015D974(f32 *);
extern void fn_80170E18(f32 *);
extern void fn_8015CD98(void);

#define M(k) (((f32 *) buf)[(k)])
#define P(k) (((f32 *) buf)[16 + (k)])

void fn_9_26C8(u8 *a0, u8 *a1) {
    A16 buf[9];
    Ent9 *e;
    u8 *base;
    u8 *q0;
    u8 *q1;
    u8 *p1;
    u8 *p2;
    s32 n;

    q0 = a0;
    q1 = a1;

    n = ++lbl_9_bss_0.f270;
    e = (Ent9 *) (*(u8 **) (lbl_9_bss_0.f260 + 0x190) + lbl_9_bss_0.f274 * 16);
    base = lbl_9_bss_0.f260;
    if (n >= e->f7 && e->fc != 0 && e->f8 == 0) {
        e->fc(base);
    }

    P(0) = lbl_9_rodata_CC;
    P(1) = lbl_9_rodata_CC;
    P(2) = lbl_9_rodata_CC;
    P(4) = lbl_9_rodata_CC;
    P(5) = lbl_9_rodata_CC;
    P(6) = (f32) *(s32 *) (q1 + 4);
    P(7) = (f32) *(s32 *) (q1 + 8);
    P(8) = lbl_9_rodata_D0;
    P(9) = lbl_9_rodata_D0;
    *(s32 *) &P(10) = 0;
    *(s32 *) &P(11) = 0;

    p1 = *(u8 **) (q1 + 0x10);
    P(12) = *(f32 *) (p1);
    P(13) = *(f32 *) (p1 + 4);
    P(14) = *(f32 *) (p1 + 8);
    P(15) = *(f32 *) (p1 + 0xC) + *(f32 *) (*(u8 **) (q1 + 0x14) + 0xC);
    *(s32 *) &P(16) = lbl_9_data_520[*(s32 *) (q1 + 0xC)] | 0x514;
    *(s32 *) &P(17) = ((s32 *) fn_8_4E4C(q0))[*(s32 *) q1];
    fn_8015CD34();

    p2 = *(u8 **) (q1 + 0x18);
    M(0) = *(f32 *) (p2);
    M(4) = *(f32 *) (p2 + 4);
    M(8) = lbl_9_rodata_CC;
    M(12) = *(f32 *) (p2 + 0x10);
    M(1) = *(f32 *) (p2 + 8);
    M(5) = -*(f32 *) (p2 + 0xC);
    M(9) = lbl_9_rodata_CC;
    M(13) = *(f32 *) (p2 + 0x14);
    M(2) = lbl_9_rodata_CC;
    M(6) = lbl_9_rodata_CC;
    M(10) = lbl_9_rodata_D0;
    M(14) = lbl_9_rodata_CC;
    M(3) = lbl_9_rodata_CC;
    M(7) = lbl_9_rodata_CC;
    M(11) = lbl_9_rodata_CC;
    M(15) = lbl_9_rodata_D0;

    fn_8015D974((f32 *) buf);
    fn_80170E18((f32 *) (buf + 4));
    fn_8015CD98();
}
