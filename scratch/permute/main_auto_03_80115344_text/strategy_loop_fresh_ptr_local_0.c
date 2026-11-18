#include "types.h"

extern u8 *lbl_80386420;
extern u8 *lbl_80386424;
extern s32 lbl_80386428;
extern u8 lbl_80385C90[];

void fn_80115344(u8 *arg0) {
    u8 *base;
    u8 *q;
    u8 v;
    s32 k;
    base = lbl_80386420;

    if (arg0 == NULL) return;
    if (*(s8 *) (arg0 + 0xFE) != 2) return;
    if (base == NULL) return;
    base[0x4C]++;
    if (arg0[0x102] != 0) {
        q = base + arg0[0x102] * 2;
        v = q[0x60];
        if ((s8) v < 0) goto done;
        q[0x60] = v + 1;
        if ((s8) q[0x60] != (s8) q[0x61]) goto done;
        *(s8 *) (q + 0x60) = -2;
        k = (s8) base[0x4D];
        if (k >= 4) goto done;
        if (arg0[4] == 4) {
            ((f32 *) (base + (s8) base[0x4D] * 12))[0x98] = *(f32 *) (arg0 + 0x80);
            ((f32 *) (base + (s8) base[0x4D] * 12))[0x99] = *(f32 *) (arg0 + 0x84);
            ((f32 *) (base + (s8) base[0x4D] * 12))[0x9A] = *(f32 *) (arg0 + 0x88);
        }
        base[0x4D]++;
    }
done:
    arg0[0xFE] = 1;
}

void fn_8011542C(void) {
    u8 *b = lbl_80386420;
    u8 *e = lbl_80386424;
    u8 *p;
    u8 *q;
    s32 i;
    s16 n;
    u16 h;
    s32 k;

    if (b == NULL) return;
    *(s16 *) (b + 0x3E) = 0;
    *(s16 *) (b + 0x40) = 0;
    *(s16 *) (b + 0x42) = 0;
    *(s16 *) (b + 0x44) = 0;
    *(s16 *) (b + 0x46) = 0;
    *(s16 *) (b + 0x48) = 0;
    p = b;
    u32* p = (u32*)((void*)0);
for (i = 0; i < 16; i++) {
(?P<body>)(?P<tail>})
    for (i = 0; i < lbl_80386428; i++) {
        h = *(u16 *) (e + 0);
        if ((h & 0x8000) == 0) goto next;
        if ((h & 0x2000) != 0) goto next;
        switch (h & 0xF) {
        case 0:
            *(s16 *) (b + 0x40) = *(s16 *) (b + 0x40) + 1;
            n = *(s16 *) (e + 0xC);
            if (n <= 0) goto next;
            q = lbl_80386420 + (u8) n * 2;
            q[0x61]++;
            k = 0;
            if ((s8) q[0x61] <= 1) {
                q[0x60] = 0;
                k = 1;
            }
            *(s16 *) (b + 0x3E) = *(s16 *) (b + 0x3E) + k;
            break;
        case 1:
            if (lbl_80385C90[1] == 2) {
                h = *(u16 *) (e + 2);
                if (h == 0x33 || h == 0x31) {
                    *(u16 *) (e + 0) = (*(u16 *) (e + 0)) & 0xEFFF;
                }
            }
            *(s16 *) (b + 0x42) = *(s16 *) (b + 0x42) + 1;
            break;
        case 4:
            *(u16 *) (e + 0) = h & 0xEFFF;
            *(s16 *) (b + 0x44) = *(s16 *) (b + 0x44) + 1;
            break;
        case 8:
            *(s16 *) (b + 0x46) = *(s16 *) (b + 0x46) + 1;
            break;
        case 2:
            *(s16 *) (b + 0x48) = *(s16 *) (b + 0x48) + 1;
            break;
        }
    next:
        e += 0x40;
    }
    b[0x2BC] = 0;
    b[0x2BD] = 0;
    b[0x2BE] = 0;
    b[0x2BF] = 0;
}
