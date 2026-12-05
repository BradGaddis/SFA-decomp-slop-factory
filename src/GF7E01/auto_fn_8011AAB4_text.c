#include "types.h"

void *fn_8003D1D4(void *, u32, s32, u32);
void fn_8002010C(void *, u32, u32);
void *fn_8015FFD4(s32);
void fn_8003CFD0(void *, void *);
s32 fn_8006F160(u32);
s32 fn_8006F028(u32, s32, f32 *, s16 *);
void fn_80014E84(void *, s16 *, u8, f32 *);
u32 fn_80067D2C(u32, void *, u32, void *, u32);
void fn_8001295C(void *, void *, u32);
void fn_800131C4(f32 *, f32 *, f32 *);
void fn_8008C92C(void *, void *, void *, void *, void *, s32, s32);
void fn_8011B7DC(void *, f32 *, void *, u32, f32, f32);
void *memcpy(void *, const void *, u32);

void fn_8011B2B4();
u32 fn_801216F8();
u32 fn_801217BC();
u32 fn_8011B37C();
u32 fn_8011BEB4();
u32 fn_8011BF34();
u32 fn_8011C034();
u32 fn_8011C498();

__declspec(section ".data") extern u8 lbl_8021D1E0;
__declspec(section ".data") extern f32 lbl_80223460[];
__declspec(section ".data") extern u8 lbl_8025F760;
__declspec(section ".data") extern u8 lbl_802B2900;
extern u8 lbl_80385C90;
extern const f32 lbl_8038A6D8;
extern const f32 lbl_8038A6DC;
extern const f32 lbl_8038A6E0;
extern const f32 lbl_8038A6E4;
extern const f32 lbl_8038A6E8;
extern const f32 lbl_8038A6EC;
extern u32 lbl_8038B6F8;
extern u16 lbl_8038B6FC;

typedef struct {
    u8 pad0[6];
    u16 f_6;
    u8 pad1[0x2C];
    s32 f_34;
    u8 pad2[8];
    f32 f_40[3];
    u8 pad3[0x34];
    f32 f_80[3];
    u8 pad4[4];
    s32 f_90;
    s32 f_94;
    s32 f_98;
    f32 f_9C;
    f32 f_A0;
    f32 f_A4;
    s32 f_A8;
    u8 f_AC;
    u8 pad5[3];
    u16 f_B0;
    u8 pad6[0xE];
} Item;

typedef struct {
    u8 pad0[6];
    u16 f_6;
    u8 pad1[0x18];
    u32 f_20;
    u32 f_24;
    u32 f_28;
    u32 f_2C;
    u8 pad2[0x90];
    Item *arr;
    u8 f_C4;
    u8 pad3[0xF];
    s32 f_D4[14];
    s32 f_10C[16];
    f32 f_14C[8];
    u8 f_16C[20];
} Obj;

typedef struct {
    u8 pad0[6];
    u16 f_6;
    u8 pad1[0x18];
    u32 f_20;
    u32 f_24;
    u32 f_28;
    u32 f_2C;
    u8 pad2[4];
    u32 f_34;
    u8 pad3[8];
    f32 f_40[3];
    u8 pad4[0x34];
    f32 f_80[3];
    u8 pad5[4];
    s32 f_90;
    s32 f_94;
    s32 f_98;
    u8 pad6[0xC];
    s32 f_A8;
    u8 f_AC;
    u8 pad7[0x13];
    f32 f_C0;
    f32 f_C4;
    f32 f_C8;
    u8 pad8[0x10];
    f32 f_DC;
    u8 pad9[3];
    s8 f_E3;
    u8 pad10[0x1C];
    u8 buf[3][0x40];
    u32 f_1C0[3];
    u8 pad11[4];
    f32 f_1D0[4];
    f32 f_1E0[6];
    f32 f_1F8[6];
} Spawn;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s16 a;
    s16 b;
    s16 c;
    u8 pad[2];
} Ent;

typedef struct {
    u32 f0;
    s16 f4;
} Cam;

void fn_8011AAB4(u32 arg0) {
    u8 *base;
    f32 *fb;
    f32 *p710;
    f32 *f40;
    f32 *p71C;
    s16 *p734;
    f32 *p740;
    Ent *ent0;
    u8 *dst;
    s32 *src;
    s32 *out;
    Obj *o;
    Spawn *q;
    Item *arr;
    Item *it;
    s32 *ids;
    s32 *cnts;
    s32 *ta;
    s32 *tb;
    s32 *pp;
    f32 vzero;
    f32 va;
    f32 vb;
    f32 vc;
    s32 csel;
    u32 i;
    s32 m;
    s32 n;
    volatile s32 n2;
    s32 *cntBase;
    volatile s32 j;
    s32 k;
    f32 sv;
    s32 cnt;
    f32 pos[3];
    f32 sc[3];
    f32 v3[3];
    s16 col[3];
    Cam cam;
    s16 colB[3];
    s16 colSub[3];
    f32 mtx[11];

    base = &lbl_8025F760;
    fb = (f32 *) base;
    o = fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x180);
    if (o == 0) {
        return;
    }
    fn_8002010C(o, 1, 0);
    o->f_20 = (u32) fn_8011B37C;
    o->f_2C = (u32) fn_801217BC;
    o->f_24 = (u32) fn_801216F8;
    o->f_28 = (u32) fn_8011B2B4;
    o->f_6 = (u16) (o->f_6 | 1);
    o->f_C4 = 0;
    ids = (s32 *) (base + 0x694);
    cnts = (s32 *) (base + 0x6C4);
    pp = ids;
    ta = cnts;
    for (i = 0; i < 4; i++, pp++, ta++) {
        n = fn_8006F160((u32) *pp) + 1;
        switch (*pp) {
        case 0x42:
            *ta = 3;
            break;
        case 0x43:
            *ta = 3;
            break;
        default:
            *ta = 0;
            break;
        }
        csel = 1;
        if (*ta > 0) {
            csel = *ta;
        }
        o->f_C4 = (u8) (o->f_C4 + n * csel);
    }
    cnt = (s8) o->f_C4;
    arr = fn_8015FFD4(cnt * 0xC0);
    if (arr == 0) {
        arr = 0;
    } else {
        va = lbl_80223460[0];
        vzero = lbl_8038A6D8;
        vb = lbl_80223460[1];
        vc = lbl_80223460[2];
        it = arr;
        for (m = 0; m < cnt; m++, it++) {
            memcpy(it, o, 0x38);
            it->f_34 = -1;
            it->f_80[0] = vzero;
            it->f_80[1] = vzero;
            it->f_80[2] = vzero;
            it->f_90 = 0;
            it->f_94 = 0;
            it->f_98 = 0;
            memcpy(&it->f_40, &lbl_8021D1E0, 0x40);
            it->f_9C = va;
            it->f_A0 = vb;
            it->f_A4 = vc;
            it->f_A8 = 0;
            it->f_AC = 0;
            it->f_B0 = 0;
        }
    }
    o->arr = arr;
    if (o->arr == 0) {
        fn_8003CFD0(&lbl_802B2900, o);
        return;
    }
    it = o->arr;
    ta = (s32 *) (base + 0x6A4);
    tb = (s32 *) (base + 0x6B4);
    cntBase = (s32 *) (base + 0x6C4);
    for (i = 0; i < 4; i++, ids++, cnts++, ta++, tb++) {
        n = fn_8006F160((u32) *ids) + 1;
        n2 = n;
        for (j = 0; j < ((*cnts > 0) ? *cnts : 1); j++) {
            s32 *dslot = (s32 *) o;
            for (k = 0; k < n2; k++, dslot++) {
                if (fn_8006F028((u32) *ids, k, pos, col) < 0) {
                    continue;
                }
                if (*cnts > 0) {
                    f32 w = lbl_8038A6D8;
                    switch (*ids) {
                    case 0x42: {
                        s16 t;
                        f32 *t758 = (f32 *) (base + 0x758);
                        f32 *t764 = (f32 *) (base + 0x764);
                        w = fb[0x1D6 + j];
                        t = (s16) (col[2] + 0x4000);
                        col[2] = t;
                        *(s32 *) ((u8 *) o + 0x10C + j * 8 + (k & 1) * 4) = (s32) t;
                        o->f_14C[j] = fb[0x1D9 + j];
                        if (o->f_14C[j] >= lbl_8038A6DC) {
                            o->f_16C[j] = 1;
                        }
                        if (o->f_14C[j] <= lbl_8038A6D8) {
                            it->f_6 = (u16) (it->f_6 & 0xFFFE);
                        }
                        break;
                    }
                    case 0x43: {
                        s16 t;
                        f32 *t770 = (f32 *) (base + 0x770);
                        f32 *t77C = (f32 *) (base + 0x77C);
                        w = fb[0x1DC + j];
                        t = (s16) (col[2] + 0x4000);
                        col[2] = t;
                        *(s32 *) ((u8 *) o + 0x10C + (cntBase[2] + j) * 8 + (k & 1) * 4) = (s32) t;
                        o->f_14C[cntBase[2] + j] = fb[0x1DF + j];
                        if (o->f_14C[cntBase[2] + j] >= lbl_8038A6DC) {
                            o->f_16C[cntBase[2] + j] = 1;
                        }
                        break;
                    }
                    }
                    pos[2] += lbl_8038A6E0 * w;
                }
                if (*ids == 0x44) {
                    *(s32 *) ((u8 *) dslot + 0xD4) = -1;
                }
                it->f_80[0] = pos[0];
                it->f_80[1] = pos[1];
                it->f_80[2] = pos[2];
                it->f_90 = (s32) col[0];
                it->f_94 = (s32) col[1];
                it->f_98 = (s32) col[2];
                colB[0] = (s16) it->f_90;
                colB[1] = (s16) it->f_94;
                colB[2] = (s16) it->f_98;
                fn_80014E84(&it->f_40, colB, it->f_AC, it->f_80);
                it->f_A8 = *ta;
                it->f_34 = (s32) fn_80067D2C((u32) *tb, it, 0, &it->f_40, 0x207D);
                it++;
            }
        }
    }
    ent0 = (Ent *) (base + 0x6D4);
    for (i = 0; i < 3; i++, ent0++) {
        Ent *ent = ent0;
        sc[0] = ent->x;
        sc[1] = ent->y;
        sc[2] = ent->z;
        sc[0] *= lbl_8038A6E0;
        sc[1] *= lbl_8038A6E0;
        sc[2] *= lbl_8038A6E0;
        q = (Spawn *) fn_8003D1D4(&lbl_802B2900, (u32) o, -1, 0x210);
        if (q == 0) {
            continue;
        }
        fn_8002010C(q, 1, 0);
        f40 = q->f_40;
        q->f_20 = (u32) fn_8011C034;
        q->f_24 = (u32) fn_8011BF34;
        q->f_2C = (u32) fn_8011C498;
        q->f_28 = (u32) fn_8011BEB4;
        q->f_6 = (u16) (q->f_6 | 1);
        q->f_A8 = 0x47C;
        q->f_80[0] = sc[0];
        q->f_80[1] = sc[1];
        q->f_80[2] = sc[2];
        q->f_90 = (s32) ent->a;
        q->f_94 = (s32) ent->b;
        q->f_98 = (s32) ent->c;
        colSub[0] = (s16) q->f_90;
        colSub[1] = (s16) q->f_94;
        colSub[2] = (s16) q->f_98;
        fn_80014E84(f40, colSub, q->f_AC, q->f_80);
        fn_8008C92C(f40 + 0x10, q->f_1E0, q->f_1F8, q->f_1D0, q, 6, 0);
        v3[0] = lbl_8038A6D8;
        v3[1] = lbl_8038A6D8;
        v3[2] = lbl_8038A6DC;
        fn_8001295C(mtx, (u8 *) ent + 0xC, 5);
        fn_800131C4(v3, v3, mtx);
        q->f_C0 = v3[0];
        q->f_C4 = v3[1];
        q->f_C8 = v3[2];
        q->f_DC = lbl_8038A6E4;
        q->f_34 = fn_80067D2C(0x5A, q, 0, f40, 0x207D);
        q->f_E3 = 3;
        dst = (u8 *) q;
        src = (s32 *) (base + 0x688);
        out = (s32 *) q;
        for (k = 0; k < (s32) q->f_E3; dst += 0x40, src++, out++, k++) {
            memcpy(dst + 0x100, f40, 0x40);
            *(s32 *) ((u8 *) out + 0x1C0) = fn_80067D2C((u32) *src, q, 0, dst + 0x100, 0x207D);
        }
    }
    p710 = (f32 *) (base + 0x710);
    p71C = (f32 *) (base + 0x71C);
    p734 = (s16 *) (base + 0x734);
    p740 = (f32 *) (base + 0x740);
    for (i = 0; i < 6; i++, p71C++, p734++, p740++) {
        sc[0] = *(f32 *) (base + 0x710);
        sc[1] = p710[1];
        sc[2] = p710[2] + *p71C;
        sc[0] *= lbl_8038A6E0;
        sc[1] *= lbl_8038A6E0;
        sc[2] *= lbl_8038A6E0;
        cam.f0 = lbl_8038B6F8;
        cam.f4 = (s16) lbl_8038B6FC;
        cam.f4 = *p734;
        sv = *p740;
        if (lbl_80385C90 == 0) {
            sv *= lbl_8038A6E8;
        }
        fn_8011B7DC(o, sc, &cam, 0, lbl_8038A6EC, sv);
    }
}
