#include "types.h"

void *fn_8003D1D4(void *, u32, s32, u32);
void fn_8002010C();
s32 fn_8006F160();
void *fn_8015FFD4();
void fn_8003CFD0(void *, void *);
void fn_8015E8DC();
void fn_80014E84();
u32 fn_80067D2C();
s32 fn_8006F028();
void fn_8001F4C0();
void *memcpy();

__declspec(section ".data") extern u8 lbl_8025F760;
__declspec(section ".data") extern f32 lbl_80223460;
__declspec(section ".data") extern u8 lbl_8021D1E0;
__declspec(section ".data") extern u8 lbl_802B2900;
extern const f32 lbl_8038A6D8;
extern const f32 lbl_8038A6E0;
extern u32 lbl_80385740;
extern u8 lbl_80385748;

void fn_8011E0B8();
void fn_801216F8();
void fn_80121664();
void fn_801218F0();
void fn_8011E66C();
void fn_8011E9A4();
void fn_8011E978();
void fn_8011EBFC();

typedef struct Item Item;

typedef struct {
    u32 f_0;
    u8 pad0[1];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
    u16 f_6;
    u8 pad1[0x20 - 8];
    u32 f_20;
    u32 f_24;
    u32 f_28;
    u32 f_2C;
    u8 pad2[0xC0 - 0x30];
    Item *arr;
    s8 f_C4;
    u8 pad3[0xC8 - 0xC5];
    u32 f_C8;
} Obj;

struct Item {
    u8 pad0[0x34];
    s32 f_34;
    u8 pad1[0x40 - 0x38];
    f32 f_40;
    u8 pad2[0x80 - 0x44];
    f32 f_80[3];
    u8 pad3[0x90 - 0x8C];
    u32 f_90;
    u32 f_94;
    u32 f_98;
    f32 f_9C;
    f32 f_A0;
    f32 f_A4;
    u32 f_A8;
    u8 f_AC;
    u8 pad4[0xB0 - 0xAD];
    u8 f_B0;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
    u8 pad5[0xC0 - 0xB2];
};

typedef struct {
    u8 pad0[6];
    u16 f_6;
    u8 pad1[0x20 - 8];
    u32 f_20;
    u32 f_24;
    u32 f_28;
    u32 f_2C;
    u8 pad2b[0x34 - 0x30];
    s32 f_34;
    u8 pad2[0x40 - 0x38];
    f32 f_40;
    f32 f_44;
    f32 f_48;
    u8 pad3[0x50 - 0x4C];
    s32 f_50;
    s32 f_54;
    s32 f_58;
    u8 pad4[0x68 - 0x5C];
    u32 f_68;
    u8 pad5[0x80 - 0x6C];
    f32 f_80[3];
    u8 pad5b[0x90 - 0x8C];
    u32 f_90;
    u32 f_94;
    u32 f_98;
    u8 pad6[0xAC - 0x9C];
    u8 f_AC;
    u8 pad7[0xB0 - 0xAD];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
    u8 pad8[0xE4 - 0xB1];
    u16 f_E4;
    u8 pad9[0x10C - 0xE6];
    s8 f_10C;
    u8 pad10[0x10E - 0x10D];
    s8 f_10E;
    u8 pad11[0x110 - 0x10F];
    Obj *f_110;
    u32 f_114;
} Spawn;

void fn_8011DADC(u32 arg0) {
    Obj *o;
    Item *it;
    Item *arr;
    u8 *base;
    u32 *hf;
    u32 *hp;
    u32 *ha;
    f32 vc;
    f32 vb;
    f32 va;
    f32 vzero;
    s32 i;
    s32 j;
    s32 k;
    s32 colid;
    s8 cnt;
    s8 idx;
    s16 col3a[3];
    s16 col4a[3];
    s16 col2[3];
    s16 col3b[3];
    s16 col4b[3];
    f32 pos3[3];
    f32 pos4[3];
    volatile s32 n3;
    volatile s32 n4;

    base = &lbl_8025F760;
    o = fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x160);
    if (o == NULL) {
        return;
    }
    fn_8002010C(o, 1, 0);
    o->f_20 = (u32) fn_8011E0B8;
    o->f_2C = (u32) fn_801218F0;
    o->f_24 = (u32) fn_801216F8;
    o->f_28 = (u32) fn_80121664;
    o->f_6 = (u16) (o->f_6 | 1);
    o->f_C4 = 8;
    hf = (u32 *) (base + 0x2FC);
    {
    u32 n;
    for (n = 0; n < 6U; n++) {
        o->f_C4 = (s8) (o->f_C4 + fn_8006F160(hf[n]) + 1);
    }
    }
    cnt = o->f_C4;
    /* add `extern f32 fn_8015FFD4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    arr = fn_8015FFD4(cnt * 0xC0);
    if (arr == NULL) {
        arr = NULL;
    } else {
        va = *(&lbl_80223460 + 0);
        vb = *(&lbl_80223460 + 1);
        vc = *(&lbl_80223460 + 2);
        vzero = lbl_8038A6D8;
        {
        s32 i;
        Item *ip = arr;
        for (i = 0; i < cnt; i++, ip++) {
            memcpy(ip, o, 0x38);
            ip->f_34 = -1;
            ip->f_80[0] = vzero;
            ip->f_80[1] = vzero;
            ip->f_80[2] = vzero;
            ip->f_90 = 0;
            ip->f_94 = 0;
            ip->f_98 = 0;
            memcpy(&ip->f_40, (u8 *) &lbl_8021D1E0, 0x40);
            ip->f_9C = va;
            ip->f_A0 = vb;
            ip->f_A4 = vc;
            ip->f_A8 = 0;
            ip->f_AC = 0;
            ip->f_B0 = 0;
        }
        }
    }
    o->arr = arr;
    if (o->arr == NULL) {
        fn_8003CFD0((void *) &lbl_802B2900, o);
        return;
    }
    it = o->arr;
    o->f_C8 = (u32) fn_8011E66C;
    hp = (u32 *) (base + 0x25C);
    for (i = 0; i < 8; i++, hp += 5, it++) {
        it->f_80[0] = *(f32 *) ((u8 *) hp + 8);
        it->f_80[1] = *(f32 *) ((u8 *) hp + 0xC);
        it->f_80[2] = *(f32 *) ((u8 *) hp + 0x10);
        fn_8015E8DC(it->f_80, it->f_80, lbl_8038A6E0);
        col2[0] = (s16) it->f_90;
        col2[1] = (s16) it->f_94;
        col2[2] = (s16) it->f_98;
        fn_80014E84(&it->f_40, col2, it->f_AC, it->f_80);
        it->f_34 = (s32) fn_80067D2C(hp[1], it, 0, &it->f_40, 0x207D);
        it->f_A8 = hp[0];
        if (i < 4) {
            if (i >= 0) {
                it->b3 = 1;
            }
        }
    }
    ha = (u32 *) (base + 0x314);
    {
    u32 *hb = (u32 *) (base + 0x32C);
    for (j = 0; j < 6; j++) {
        n3 = fn_8006F160(hf[j]) + 1;
        for (k = 0; k < n3; k++) {
            if (fn_8006F028(hf[j], k, pos3, col3a) < 0) {
                continue;
            }
            it->f_80[0] = pos3[0];
            it->f_80[1] = pos3[1];
            it->f_80[2] = pos3[2];
            it->f_90 = col3a[0];
            it->f_94 = col3a[1];
            it->f_98 = col3a[2];
            col3b[0] = (s16) it->f_90;
            col3b[1] = (s16) it->f_94;
            col3b[2] = (s16) it->f_98;
            fn_80014E84(&it->f_40, col3b, it->f_AC, it->f_80);
            it->f_A8 = *ha;
            it->f_34 = (s32) fn_80067D2C(*hb, it, 0, &it->f_40, 0x107D);
            if (*hf == 0xE || *hf == 0x15) {
                it->b3 = 1;
            }
            it++;
        }
    }
    }
    idx = 0;
    for (j = 0; j < 2; j++) {
        hf = &lbl_80385740 + j;
        n4 = fn_8006F160(*hf) + 1;
        for (k = 0; k < n4; k++) {
            if (fn_8006F028(*hf, k, pos4, col4a) < 0) {
                continue;
            }
            n4 = -1;
            if (j == 1) {
                if ((u32) idx < 6 && k == (s32) *(&lbl_80385748 + idx)) {
                    n4 = ((s32) idx < 4) ? 0x14 : 0x18;
                    idx++;
                }
            }
            if (j != 2 || o->b1) {
                Spawn *q = fn_8003D1D4((void *) &lbl_802B2900, (u32) o, -1, 0x120);
                if (q == NULL) {
                    continue;
                }
                q->f_10C = (s8) j;
                if (q->f_10C != 0) {
                    fn_8002010C(q, 4, 0x8F);
                    q->f_68 = 0x1180;
                } else {
                    fn_8002010C(q, 4, 0x8E);
                    q->f_68 = 0x12DF;
                }
                q->f_20 = (u32) fn_8011E9A4;
                q->f_28 = (u32) fn_8011E978;
                q->f_2C = (u32) fn_8011EBFC;
                if (q->f_10C == 2) {
                    q->b7 = 1;
                }
                q->f_40 = pos4[0];
                q->f_44 = pos4[1];
                q->f_48 = pos4[2];
                q->f_50 = col4a[0];
                q->f_54 = col4a[1];
                q->f_58 = col4a[2];
                col4b[0] = (s16) q->f_90;
                col4b[1] = (s16) q->f_94;
                col4b[2] = (s16) q->f_98;
                fn_80014E84(&q->f_40, col4b, q->f_AC, q->f_80);
                fn_8001F4C0(q, 0xA);
                q->f_E4 = 1;
                q->f_6 = (u16) (q->f_6 & ~2);
                q->f_34 = (s32) fn_80067D2C(q->f_10C != 0 ? 0x17E : 0x19B, q, 0, &q->f_40, 0x10FE);
                q->f_110 = o;
                q->f_114 = o->f_0;
                q->f_10E = (s8) n4;
            }
        }
    }
}
