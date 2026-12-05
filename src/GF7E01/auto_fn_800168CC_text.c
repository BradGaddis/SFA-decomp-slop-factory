#include "types.h"

typedef struct {
    u8 pad8[8];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s16 a[29];
    s16 b[16];
    s16 c[17];
} Rec;

typedef struct {
    u8 pad[0x10];
    s32 f10;
    s16 pad14[2];
    s16 a18[16];
} GObj;

extern Rec lbl_8029A650[];
extern s32 lbl_80385AFC;
extern __declspec(section ".sdata") s16 lbl_80385BD0[];

extern GObj *fn_801815DC(u32);
extern s32 fn_801F6038(s32, s32);
extern void fn_80142CA4(s32, s32);

void fn_800168CC(void) {
    Rec *r;
    GObj *p;
    GObj **objs;
    s32 *arr;
    s16 *db;
    s32 i;
    s32 j;
    s32 bit;
    s32 bits;
    s32 m;
    s32 av;
    s32 nv;
    s32 add;
    s32 avg;
    s32 cur;
    s32 sum;

    i = 0;
    db = lbl_80385BD0;
    r = (Rec *)((u8 *)lbl_8029A650 + 0x260);
    objs = (GObj **)((u8 *)lbl_8029A650 + 0x4C0);
    arr = (s32 *)((u8 *)lbl_8029A650 + 0x4D0);
    do {
        p = fn_801815DC(i);
        *objs = p;
        m = r->fC;
        bits = p->f10;
        if (p->a18[2] >= 0xC0) bits |= 0x20000;
        else if (p->a18[2] <= -0xC0) bits |= 0x10000;
        if (p->a18[3] >= 0xC0) bits |= 0x80000;
        else if (p->a18[3] <= -0xC0) bits |= 0x40000;
        if (p->a18[0] >= 0xC0) bits |= 0x200000;
        else if (p->a18[0] <= -0xC0) bits |= 0x100000;
        if (p->a18[1] >= 0xC0) bits |= 0x800000;
        else if (p->a18[1] <= -0xC0) bits |= 0x400000;
        if (p->a18[12] >= 0x80) bits |= 0x1000000;
        if (p->a18[13] >= 0x80) bits |= 0x2000000;
        r->f8 = bits;
        av = bits & m;
        nv = ~(bits | m);
        r->fC = ~bits;
        r->f10 = av;
        r->f14 = nv;
        r->f18 = av;
        add = lbl_80385AFC;
        bit = 1;
        for (j = 0; j < 28; j++) {
            if (bits & bit) {
                if (r->a[j] < 0x3200) r->a[j] += add;
                else r->f18 |= bit;
            } else {
                r->a[j] = 0;
            }
            bit <<= 1;
        }
        for (j = 0; j < 16; j++) {
            sum = p->a18[j] + r->b[j];
            cur = r->c[j];
            avg = sum / 2;
            if (fn_801F6038(cur - avg, sum) < 2)
                avg = r->c[j];
            else
                r->c[j] = avg;
            if (avg > 8) avg -= 8;
            else if (avg < -8) avg += 8;
            else avg = 0;
            r->b[j] = avg;
        }
        if (arr[i] > 0) {
            arr[i]--;
            if (arr[i] == 0) {
                if (db[i] != 0) fn_80142CA4(i, 2);
                else fn_80142CA4(i, 0);
            }
        }
        i++;
        objs++;
    } while (i < 4);
}
