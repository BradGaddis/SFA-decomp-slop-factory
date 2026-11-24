#include "types.h"

extern "C" void *fn_8001DBB8(u32);
extern "C" s32 fn_80015AB8(u32);
extern "C" s32 fn_800C25B8(s32);
extern "C" s32 fn_80126778(s32);
extern "C" s32 fn_8015F430(void);

struct Ent { u8 pad0[4]; u16 kind; u8 pad6[6]; u8 padC; u8 flag; u8 padE; u8 cnt; u16 unk10; u8 pad12[6]; f32 t18; f32 t1C; };
struct Mgr { u8 pad0[0x40]; Ent *list[4]; u8 pad50[8]; u32 counts[4]; u8 count; };
struct Ctrl { u8 pad0[0x20]; u8 b20; u8 b21; u8 pad22[0x9A]; s32 wBC; };
struct State { u8 pad0[0x18]; s16 s18; u8 pad1A[0x122]; u8 b13C; u8 pad13D[3]; u8 b140; };
struct Obj { u8 pad0[0xEA]; u16 hEA; u8 padEC[0x14]; u8 *p100; u8 *p104; u8 pad108[0x15C]; f32 f264; };

extern "C" Mgr *lbl_80386118;
extern "C" s32 lbl_80386124;
extern "C" f32 lbl_80388FE8;
extern "C" f32 lbl_803890C8;
extern "C" f32 lbl_80389038;
extern "C" Ctrl lbl_802A2D20;
extern "C" State lbl_802A2B60;

#define CLEAR_ALL()                                                              \
    do {                                                                         \
        if (lbl_80386124 != 0 && lbl_80386118 != 0) {                            \
            Ent **pl = lbl_80386118->list;                                       \
            if (pl != 0) {                                                       \
                lbl_80386124 = 0;                                                \
                for (s32 i = 0; i < lbl_80386118->count; i++) {                  \
                    Ent *e = pl[i];                                              \
                    for (u32 j = 0; j < lbl_80386118->counts[i]; j++) {          \
                        switch ((s32) e->flag) {                                 \
                        case 1:                                                  \
                            e->flag = 0;                                         \
                            break;                                               \
                        }                                                        \
                        e++;                                                     \
                    }                                                            \
                }                                                                \
            }                                                                    \
        }                                                                        \
    } while (0)
#define FIND(k, out, id)                                                         \
    do {                                                                         \
        u32 cnt_ = lbl_80386118->count;                                          \
        Ent **pl_ = lbl_80386118->list;                                          \
        s32 i_;                                                                  \
        for (i_ = 0; i_ < (s32) cnt_; i_++, pl_++) {                             \
            u32 n_ = lbl_80386118->counts[i_];                                   \
            out = *pl_;                                                          \
            for (u32 j_ = 0; j_ < n_; j_++) {                                    \
                if ((s32) out->kind == (k)) goto find_done_##id;                 \
                out = (Ent *) ((u8 *) out + 0x20);                               \
            }                                                                    \
        }                                                                        \
        out = 0;                                                                 \
    find_done_##id:;                                                             \
    } while (0)

extern "C" u32 fn_800C1C1C(Ent *list, u32 count) {
    Ent *e; Obj *obj; Ent *found; s32 r26; s32 i; s32 s18v; s32 st13C;
    obj = (Obj *) fn_8001DBB8(0);
    if (obj == 0) return 0;
    e = list;
    for (i = 0; i < count; i++) {
        if (e->flag != 0 || e->t18 > lbl_80388FE8) r26 = 1; else r26 = 0;
        if (r26 == 0) {
            switch (e->kind) {
            case 5:
                r26 = 0; s18v = lbl_802A2B60.s18; st13C = lbl_802A2B60.b13C;
                switch (st13C) {
                case 0xA:
                    if (s18v <= 0) r26 = 1;
                    else if (obj->p100 == 0) {}
                    else if (*(u16 *) (obj->p100 + 0xEA) != 0) {}
                    else if (e->cnt != 0) {}
                    else {
                        s32 t = fn_80126778(0x59);
                        if (t + fn_80126778(0xD) == 0) {
                            if ((s32) lbl_802A2D20.wBC == 0x90 || (s32) lbl_802A2D20.wBC == 0x91) { CLEAR_ALL(); fn_800C25B8(0x1FA); }
                            else r26 = 1;
                        } else r26 = 1;
                        e->cnt++;
                    }
                    break;
                case 0xD:
                    if (e->cnt == 0 && *(u16 *) (obj->p100 + 0xEA) == 0) {
                        if (fn_80015AB8(0) & 1) { CLEAR_ALL(); fn_800C25B8(0x28B); }
                        else { CLEAR_ALL(); fn_800C25B8(0x28D); }
                        e->cnt++;
                    }
                    FIND(0x28B, found, a); if (found->flag == 4) fn_800C25B8(0x28C);
                    FIND(0x28D, found, b); if (found->flag == 4) fn_800C25B8(0x28E);
                    break;
                case 0x15: case 0x16:
                    if (e->cnt == 0 && *(u16 *) (obj->p100 + 0xEA) == 0) { CLEAR_ALL(); fn_800C25B8(0x42A); e->cnt++; }
                    FIND(0x42A, found, c); if (found->flag == 4) fn_800C25B8(0x42C);
                    break;
                default: if (s18v <= 0) r26 = 1; break;
                }
                if (r26 != 0) { *(s16 *) e->pad6 = fn_8015F430() % 3 + 5; CLEAR_ALL(); if (fn_800C25B8(5) < 0) fn_800C25B8(4); }
                break;
            case 14:
                if (obj != 0) {
                    u8 *p = obj->p104;
                    if (p != 0) {
                        s32 r4 = 0;
                        if (*(s16 *) (p + 0x228) != 0) { r4 = 1; if (*(s16 *) (p + 0x22A) != 0) { r4 = 2; if (*(s16 *) (p + 0x22C) != 0) r4 = 3; } }
                        if (r4 >= 3 && (s32) (fn_8015F430() % 10) >= 4) {
                            u32 t = fn_8015F430() % 6; s32 v = t + 0x11; if ((t >= 3) != 0) v = t + 0xB;
                            *(s16 *) e->pad6 = v; fn_800C25B8(0xE);
                        }
                    }
                }
                break;
            case 21:
                if (obj != 0 && lbl_80388FE8 != obj->f264) {
                    f32 f = e->t1C;
                    if (f < lbl_80388FE8) e->t1C = lbl_80388FE8;
                    else if ((f > lbl_803890C8) != 0) {
                        if (lbl_802A2B60.b140 == 0) *(s16 *) e->pad6 = fn_8015F430() % 3 + 0x15;
                        else { s32 tv = fn_8015F430(); s32 m = tv % 4; if (m != 3) *(s16 *) e->pad6 = m + 0x15; else *(s16 *) e->pad6 = (s16) 0xB1; }
                        fn_800C25B8(0x15); e->t1C = lbl_80389038;
                    }
                } else e->t1C = lbl_80389038;
                break;
            case 1:
                if (e->cnt != 0) { e->unk10 = lbl_802A2D20.b20; e->cnt = 0; }
                if (lbl_802A2D20.b21 == 1) { if (e->unk10 != lbl_802A2D20.b20) { if ((s32) lbl_802A2B60.b13C >= 0x15 && (s32) lbl_802A2B60.b13C < 0x17) fn_800C25B8(0x2CC); else fn_800C25B8(1); e->cnt++; } e->unk10 = lbl_802A2D20.b20; }
                else e->unk10 = 0;
                break;
            case 3:
                if (e->cnt != 0) { e->unk10 = lbl_802A2D20.b20; e->cnt = 0; }
                if (lbl_802A2D20.b21 == 2) { if (e->unk10 != lbl_802A2D20.b20) { if ((s32) lbl_802A2B60.b13C == 0xD) fn_800C25B8(0x294); else fn_800C25B8(3); e->cnt++; } e->unk10 = lbl_802A2D20.b20; }
                else e->unk10 = 0;
                break;
            case 2:
                if (e->cnt != 0) { e->unk10 = lbl_802A2D20.b20; e->cnt = 0; }
                if (lbl_802A2D20.b21 == 3) { if (e->unk10 != lbl_802A2D20.b20) { fn_800C25B8(2); e->cnt++; } e->unk10 = lbl_802A2D20.b20; }
                else e->unk10 = 0;
                break;
            }
        }
        e++;
    }
    return 0;
}