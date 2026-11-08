#include "types.h"

extern u8 lbl_80251524[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802A2D20[];
extern u8 *lbl_80386118;
extern u8 lbl_80385CC0;
extern s32 lbl_803854C4;

extern f32 lbl_80388FE8;
extern f32 lbl_80388FF0;
extern f32 lbl_80389038;
extern f32 lbl_80389054;
extern f32 lbl_80389068;
extern f32 lbl_80389078;
extern f32 lbl_803890B4;
extern f32 lbl_803890BC;
extern f32 lbl_803890C4;
extern f32 lbl_803890C8;
extern f32 lbl_803890D8;
extern f32 lbl_803890DC;

u8 *fn_8001DBB8(s32);
s32 fn_8012670C(void);
s32 fn_80126758(s32);
s32 fn_80126778(s32);
s32 fn_80110780(s32);
s32 fn_80015AB8(s32);
s32 fn_80126B18(s32, s32);
s32 fn_8001CFEC(void);
s32 fn_8001D1C4(void);
void fn_800C25B8(s32);

#define U8(p, o)  (*(u8 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define S8(p, o)  (*(s8 *)((u8 *)(p) + (o)))
#define U32(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define F32(p, o) (*(f32 *)((u8 *)(p) + (o)))

typedef struct {
    u8 pad0[0x4];
    u16 kind;      /* 0x04 */
    u8 pad6[0x7];
    u8 unk0d;      /* 0x0d */
    u8 pad0e;
    u8 unk0f;      /* 0x0f */
    u16 unk10;     /* 0x10 */
    u8 pad12[0x6];
    f32 unk18;     /* 0x18 */
    f32 unk1c;     /* 0x1c */
} Rec;

static inline Rec *findById(s32 kind) {
    u8 *base;
    s32 i;
    u8 *ents;
    u8 n;

    ents = lbl_80386118 + 0x40;
    base = lbl_80386118;
    n = U8(base, 0x68);
    for (i = 0; i < n; i++, ents += 4) {
        Rec *e;
        u32 cnt;
        u32 k;

        cnt = U32(base, 0x58);
        e = *(Rec **)ents;
        for (k = 0; k < cnt; k++) {
            if ((s32)e->kind == kind) {
                return e;
            }
            e++;
        }
        base += 4;
    }
    return 0;
}

u32 fn_800B8C50(void) {
    Rec *rec;
    u8 *obj;
    u8 *slot;
    s32 n1;
    s32 n2;
    s32 q;
    s32 d;
    s32 i;
    u8 a;

    obj = fn_8001DBB8(0);
    if (obj == 0) {
        return 0;
    }
    if (S16(obj, 0xde) <= 0) {
        return 0;
    }
    a = fn_8012670C();
    n1 = fn_80126758(0x32);
    n2 = fn_80126778(0x32);
    q = n2 * 100 / n1;
    d = n1 - n2;
    rec = (Rec *)lbl_80251524;
    slot = &lbl_80385CC0;
    for (i = 0; i < lbl_803854C4; i++, rec++) {
        s32 skip;

        if (rec->unk0d != 0 || rec->unk18 > lbl_80388FE8) {
            skip = 1;
        } else {
            skip = 0;
        }
        if (skip != 0) {
            continue;
        }
            switch (rec->kind) {
            case 0x35b:
                if (rec->unk1c < lbl_80388FE8) {
                    rec->unk1c = lbl_80388FE8;
                } else if (rec->unk1c > lbl_80388FF0) {
                    fn_800C25B8(0x35b);
                }
                break;
            case 0x37c:
                if (findById(0x35b)->unk0d >= 4) {
                    fn_800C25B8(0x37c);
                }
                break;
            case 0x380:
                if (findById(0x37c)->unk0d >= 4) {
                    fn_800C25B8(0x380);
                }
                break;
            case 0x35d:
                if (findById(0x380)->unk0d >= 4) {
                    if (rec->unk1c < lbl_80388FE8) {
                        rec->unk1c = lbl_80388FE8;
                    }
                }
                if (rec->unk1c > lbl_80389054) {
                    fn_800C25B8(0x35d);
                }
                break;
            case 0x35e:
                if (findById(0x35d)->unk0d >= 4) {
                    fn_800C25B8(0x35e);
                }
                break;
            case 0x35f:
                if (findById(0x35e)->unk0d >= 4) {
                    fn_800C25B8(0x35f);
                }
                break;
            case 0x360:
                if (findById(0x35f)->unk0d >= 4) {
                    fn_800C25B8(0x360);
                }
                break;
            case 0x365:
                if (rec->unk1c < lbl_80388FE8) {
                    rec->unk1c = lbl_80388FE8;
                    break;
                }
                if (!(rec->unk1c > lbl_803890C8)) {
                    break;
                }
                if (a <= 0x3c && fn_80110780(1) != 1 && fn_80110780(3) != 1 &&
                    fn_80110780(2) != 1) {
                    fn_800C25B8(0x365);
                } else {
                    rec->unk0d = 5;
                }
                break;
            case 0x389:
                if (rec->unk1c < lbl_80388FE8) {
                    rec->unk1c = lbl_80388FE8;
                    break;
                }
                if (!(rec->unk1c > lbl_803890D8)) {
                    break;
                }
                if (a <= 0x3c && fn_80110780(1) != 1 && fn_80110780(3) != 1 &&
                    fn_80110780(2) != 1) {
                    fn_800C25B8(0x389);
                } else {
                    rec->unk0d = 5;
                }
                break;
            case 0x38a:
                if (findById(0x389)->unk0d == 4) {
                    fn_800C25B8(0x38a);
                }
                break;
            case 0x39f:
                if (rec->unk1c < lbl_80388FE8) {
                    rec->unk1c = lbl_80388FE8;
                    break;
                }
                if (!(rec->unk1c > lbl_803890B4)) {
                    break;
                }
                if (a <= 0x3c && fn_80110780(1) != 1 && fn_80110780(3) != 1 &&
                    fn_80110780(2) != 1) {
                    fn_800C25B8(0x39f);
                } else {
                    rec->unk0d = 5;
                }
                break;
            case 0x3a0:
                if (findById(0x39f)->unk0d == 4) {
                    fn_800C25B8(0x3a0);
                }
                break;
            case 0x361:
                if (findById(0x360)->unk0d == 5) {
                    if (rec->unk0f == n2) {
                        break;
                    }
                    rec->unk0f = n2;
                    switch (fn_80015AB8(0) & 1) {
                    case 0: fn_800C25B8(0x361); break;
                    case 1: fn_800C25B8(0x383); break;
                    }
                } else {
                    rec->unk0f = n2;
                }
                break;
            case 0x362:
                if (rec->unk0f == 0) {
                    rec->unk0f = d;
                }
                if (findById(0x361)->unk0d != 4 && findById(0x383)->unk0d != 4) {
                    break;
                }
                if (rec->unk0f == d) {
                    break;
                }
                switch (d) {
                case 1: fn_800C25B8(0x362); break;
                case 2: fn_800C25B8(0x363); break;
                case 3: fn_800C25B8(0x364); break;
                }
                rec->unk0f = d;
                break;
            case 0x384:
                if (findById(0x361)->unk0d != 4 && findById(0x383)->unk0d != 4) {
                    break;
                }
                if (rec->unk0f == d) {
                    break;
                }
                if (q >= 0x32) {
                    if (d > 3) {
                        fn_800C25B8(0x384);
                        goto done_0x384;
                    }
                }
                if (q < 0x32) {
                    switch (fn_80015AB8(0) % 3) {
                    case 0:
                    default: fn_800C25B8(0x385); break;
                    case 1: fn_800C25B8(0x386); break;
                    case 2: fn_800C25B8(0x387); break;
                    }
                }
            done_0x384:
                rec->unk0f = d;
                break;
            case 0x38e:
                if (a >= 0x46) {
                    rec->unk0f = a;
                    break;
                }
                if (rec->unk0f < 0x46) {
                    break;
                }
                if (a >= 0x14) {
                    break;
                }
                switch (fn_80015AB8(0) % 5) {
                case 0:
                default: fn_800C25B8(0x38c); break;
                case 1: fn_800C25B8(0x38d); break;
                case 2: fn_800C25B8(0x38e); break;
                case 3: fn_800C25B8(0x15f); break;
                case 4: fn_800C25B8(0x160); break;
                }
                rec->unk0f = a;
                break;
            case 0x367:
                if (a < 0x46) {
                    rec->unk0f = a;
                    break;
                }
                if (rec->unk0f >= 0x46) {
                    break;
                }
                fn_800C25B8(0x367);
                rec->unk0f = a;
                break;
            case 0x38b:
                if (a < 0x5a) {
                    break;
                }
                if (a >= 0x64) {
                    break;
                }
                fn_800C25B8(0x38b);
                break;
            case 0x15c:
                if (a < 0x64) {
                    break;
                }
                if (rec->unk1c < lbl_80388FE8 || rec->unk1c > lbl_803890DC) {
                    s32 v = fn_80015AB8(0) % 3;

                    if (v == rec->unk0f) {
                        v = (v + 1) % 3;
                    }
                    rec->unk0f = v;
                    switch (v) {
                    case 0:
                    default: fn_800C25B8(0x15c); break;
                    case 1: fn_800C25B8(0x15d); break;
                    case 2: fn_800C25B8(0x15e); break;
                    }
                    rec->unk1c = lbl_80388FE8;
                }
                break;
            case 0x226:
                if (rec->unk1c < lbl_80388FE8) {
                    s32 v = S8(slot, 0x7);

                    if (rec->unk10 == 0) {
                        rec->unk10 = v;
                    }
                    if (v != rec->unk10) {
                        if (fn_80015AB8(0) & 1) {
                            fn_800C25B8(0x3cb);
                        } else {
                            fn_800C25B8(0x226);
                        }
                        rec->unk1c = lbl_80388FE8;
                    }
                    rec->unk10 = v;
                } else if (rec->unk1c > lbl_80389078) {
                    rec->unk10 = 0;
                    rec->unk1c = lbl_80389038;
                }
                break;
            case 0x36a:
                if (rec->unk1c < lbl_80388FE8) {
                    rec->unk1c = lbl_80388FE8;
                    break;
                }
                if (!(rec->unk1c > lbl_80389078)) {
                    break;
                }
                if (a > 0x1e) {
                    break;
                }
                {
                    u8 *p = (u8 *)U32(obj, 0x100);

                    if (p != 0 && U8(p, 0x4) == 6) {
                        break;
                    }
                }
                if (fn_80015AB8(0) % 100 < 0xa) {
                    switch (fn_80015AB8(0) % 4) {
                    case 0:
                    default: fn_800C25B8(0x36a); break;
                    case 1: fn_800C25B8(0x176); break;
                    case 2: fn_800C25B8(0x225); break;
                    case 3: fn_800C25B8(0x3a3); break;
                    }
                } else {
                    rec->unk1c = lbl_80389038;
                }
                break;
            case 0x36c:
                if (rec->unk1c < lbl_80388FE8) {
                    rec->unk1c = lbl_80388FE8;
                    break;
                }
                if (!(rec->unk1c > lbl_80389078)) {
                    break;
                }
                if (a < 0x50) {
                    break;
                }
                {
                    u8 *p = (u8 *)U32(obj, 0x100);

                    if (p != 0 && U8(p, 0x4) == 6) {
                        break;
                    }
                }
                if (fn_80015AB8(0) % 100 < 0x1e) {
                    switch (fn_80015AB8(0) % 6) {
                    default: fn_800C25B8(0x376); break;
                    case 1: fn_800C25B8(0x3a5); break;
                    case 2: fn_800C25B8(0x17f); break;
                    case 3: fn_800C25B8(0x36c); break;
                    case 4: fn_800C25B8(0x3a4); break;
                    case 5: fn_800C25B8(0x17d); break;
                    }
                } else {
                    rec->unk1c = lbl_80389038;
                }
                break;
            case 0x36b:
                if (rec->unk0f == 0) {
                    u8 *p = (u8 *)U32(obj, 0x100);

                    if (p == 0 || U8(p, 0x4) != 7) {
                        rec->unk0f = 1;
                    }
                    break;
                }
                if (rec->unk1c < lbl_80388FE8) {
                    rec->unk1c = lbl_80388FE8;
                    break;
                }
                if (!(rec->unk1c > lbl_803890C4)) {
                    break;
                }
                if (a > 0x32) {
                    break;
                }
                {
                    u8 *p = (u8 *)U32(obj, 0x100);

                    if (p == 0 || U8(p, 0x4) != 7) {
                        break;
                    }
                }
                if (fn_80015AB8(0) % 100 < 0x1e) {
                    fn_800C25B8(0x36b);
                }
                rec->unk1c = lbl_80389038;
                rec->unk0f = 0;
                break;
            case 0x36d:
                if (rec->unk1c < lbl_80388FE8) {
                    if (a >= 0x50) {
                        if (rec->unk0f == 0) {
                            u8 *p = (u8 *)U32(obj, 0x100);

                            if (p != 0 && U8(p, 0x4) == 6) {
                                rec->unk0f = 1;
                            }
                        } else if (U32(obj, 0x100) == 0) {
                            if (fn_80015AB8(0) % 100 < 0xa) {
                                if (fn_80015AB8(0) & 1) {
                                    fn_800C25B8(0x36d);
                                } else {
                                    fn_800C25B8(0x180);
                                }
                            }
                            rec->unk1c = lbl_80388FE8;
                            rec->unk0f = 0;
                        }
                    } else {
                        rec->unk0f = 0;
                    }
                }
                if (rec->unk1c > lbl_803890C4) {
                    rec->unk1c = lbl_80389038;
                }
                break;
            case 0x377:
                if (rec->unk1c < lbl_80388FE8) {
                    if (a >= 0x50) {
                        if (rec->unk0f == 0) {
                            u8 *p = (u8 *)U32(obj, 0x100);

                            if (p != 0 && U8(p, 0x4) == 6) {
                                rec->unk0f = 1;
                            }
                        } else if (U32(obj, 0x100) == 0) {
                            if (findById(0x36d)->unk0d == 0 || findById(0x36d)->unk0d == 5) {
                                if (fn_80015AB8(0) % 100 < 0xa) {
                                    if (fn_80015AB8(0) & 1) {
                                        fn_800C25B8(0x377);
                                    } else {
                                        fn_800C25B8(0x182);
                                    }
                                }
                            }
                            rec->unk1c = lbl_80388FE8;
                            rec->unk0f = 0;
                        }
                    } else {
                        rec->unk0f = 0;
                    }
                }
                if (rec->unk1c > lbl_803890C4) {
                    rec->unk1c = lbl_80389038;
                }
                break;
            case 0x375:
                if (rec->unk0f == 0) {
                    u8 *p = (u8 *)U32(obj, 0x100);

                    if (p != 0 && U8(p, 0x4) == 6) {
                        rec->unk0f = 1;
                    }
                    break;
                }
                if (rec->unk1c < lbl_80388FE8) {
                    if (a > 0x32) {
                        break;
                    }
                    if (U32(obj, 0x100) != 0) {
                        break;
                    }
                    if (fn_80015AB8(0) % 100 < 0xa) {
                        switch (fn_80015AB8(0) % 3) {
                        case 0:
                        default: fn_800C25B8(0x375); break;
                        case 1: fn_800C25B8(0x357); break;
                        case 2: fn_800C25B8(0x3a6); break;
                        }
                    }
                    rec->unk1c = lbl_80388FE8;
                    rec->unk0f = 0;
                    break;
                }
                if (rec->unk1c > lbl_803890C4) {
                    rec->unk1c = lbl_80389038;
                }
                break;
            case 0x36f:
                if (rec->unk1c < lbl_80388FE8) {
                    if (q < 0x3c) {
                        break;
                    }
                    {
                        u8 *p = (u8 *)U32(obj, 0x100);

                        if (p == 0 || U8(p, 0x4) != 6) {
                            break;
                        }
                    }
                    if (S16(lbl_802A2B60, 0x60) * 100 / S16(lbl_802A2B60, 0x62) < 0x3c) {
                        break;
                    }
                    if (fn_80015AB8(0) % 100 < 0xa) {
                        fn_800C25B8(0x36f);
                    }
                    rec->unk1c = lbl_80388FE8;
                    break;
                }
                if (rec->unk1c > lbl_803890C4) {
                    rec->unk1c = lbl_80389038;
                }
                break;
            case 0x370:
                if (rec->unk1c < lbl_80388FE8) {
                    if (rec->unk0f == 0) {
                        if (U32(obj, 0x100) == 0) {
                            rec->unk0f = 1;
                            break;
                        }
                        break;
                    }
                    if (q < 0x3c) {
                        break;
                    }
                    {
                        u8 *p = (u8 *)U32(obj, 0x100);

                        if (p == 0 || U8(p, 0x4) != 6) {
                            break;
                        }
                    }
                    if (fn_80015AB8(0) % 100 < 0xa) {
                        if (fn_80015AB8(0) & 1) {
                            fn_800C25B8(0x370);
                        } else {
                            fn_800C25B8(0x178);
                        }
                    }
                    rec->unk1c = lbl_80388FE8;
                    rec->unk0f = 0;
                    break;
                }
                if (rec->unk1c > lbl_803890C4) {
                    rec->unk1c = lbl_80389038;
                }
                break;
            case 0x39c:
                if (rec->unk1c < lbl_80388FE8) {
                    if (rec->unk0f == 0) {
                        if (U32(obj, 0x100) != 0) {
                            break;
                        }
                        rec->unk0f = 1;
                        break;
                    }
                    if (q > 0x28) {
                        break;
                    }
                    if (a > 0x1e) {
                        break;
                    }
                    {
                        u8 *p = (u8 *)U32(obj, 0x100);

                        if (p == 0 || U8(p, 0x4) != 6) {
                            break;
                        }
                    }
                    if (fn_80015AB8(0) % 100 < 0xa) {
                        switch (fn_80015AB8(0) % 3) {
                        case 0:
                        default: fn_800C25B8(0x39c); break;
                        case 1: fn_800C25B8(0x39d); break;
                        case 2: fn_800C25B8(0x181); break;
                        }
                    }
                    rec->unk1c = lbl_80389038;
                    rec->unk0f = 0;
                    break;
                }
                if (rec->unk1c > lbl_803890C4) {
                    rec->unk1c = lbl_80389038;
                }
                break;
            case 0x378:
                if (rec->unk0f == 0) {
                    rec->unk0f = fn_80126758(0x6d);
                    rec->unk10 = 0;
                    break;
                }
                if (fn_80126758(0x6d) == rec->unk0f) {
                    break;
                }
                {
                    s32 v = fn_80015AB8(0) % 3;

                    rec->unk0f = fn_80126758(0x6d);
                    if (v == rec->unk10) {
                        v = (v + 1) % 3;
                    }
                    rec->unk10 = v;
                    switch (v) {
                    case 0:
                    default: fn_800C25B8(0x378); break;
                    case 1: fn_800C25B8(0x379); break;
                    case 2: fn_800C25B8(0x37a); break;
                    }
                }
                break;
            case 0x34c:
                if (rec->unk10 != 0) {
                    break;
                }
                {
                    u8 *p = (u8 *)U32(obj, 0x100);

                    if (p != 0 && U8(p, 0x4) == 6) {
                        u8 bits = U8(p, 0x10d);
                        s32 b1 = (bits >> 2) & 1;
                        s32 b0 = (bits >> 1) & 1;

                        if (rec->unk1c < lbl_80388FE8) {
                            rec->unk1c = lbl_80388FE8;
                            rec->unk0f = 0;
                        } else if (rec->unk1c > lbl_80389078) {
                            fn_800C25B8(0x34c);
                            rec->unk1c = lbl_80389038;
                        }
                        switch (rec->unk0f) {
                        case 0:
                            if (b1 != 0 && b0 == 0) {
                                rec->unk0f = rec->unk0f + 1;
                            }
                            break;
                        case 1:
                            if (b1 != 0 && b0 != 0) {
                                rec->unk0f = rec->unk0f + 1;
                            } else if (b1 == 0 && b0 == 0) {
                                rec->unk0f -= 1;
                            }
                            break;
                        case 2:
                            rec->unk10 = rec->unk10 + 1;
                            break;
                        }
                    } else {
                        rec->unk1c = lbl_80389038;
                    }
                }
                break;
            case 0x398:
                {
                    u8 *p = (u8 *)U32(obj, 0x100);

                    if (p != 0 && U8(p, 0x4) == 7) {
                        if (rec->unk1c < lbl_80388FE8) {
                            if (rec->unk10 == 0) {
                                rec->unk0f = a;
                                rec->unk0f = rec->unk0f + 1;
                            }
                            if (a < rec->unk0f) {
                                rec->unk1c = lbl_80388FE8;
                                break;
                            }
                            break;
                        }
                        if (rec->unk1c > lbl_80389068) {
                            rec->unk1c = lbl_80389038;
                            rec->unk0f = a;
                            break;
                        }
                        if ((s32)rec->unk0f - a > 0x1e) {
                            fn_800C25B8(0x398);
                            rec->unk1c = lbl_80389038;
                            rec->unk0f = a;
                        }
                        break;
                    }
                    rec->unk1c = lbl_80389038;
                    rec->unk10 = 0;
                }
                break;
            case 0x399:
                if (findById(0x398)->unk0d == 4) {
                    fn_800C25B8(0x399);
                }
                break;
            case 0x39a:
                if (findById(0x399)->unk0d == 4) {
                    fn_800C25B8(0x39a);
                }
                break;
            case 0x39b:
                if (findById(0x39a)->unk0d == 4) {
                    fn_800C25B8(0x39b);
                }
                break;
            case 0x392:
                switch (rec->unk0f) {
                case 0:
                default:
                    if (U32(obj, 0x100) == 0) {
                        rec->unk0f += 1;
                    }
                    break;
                case 1:
                    if (U32(obj, 0x100) != 0) {
                        rec->unk1c = lbl_80388FE8;
                        rec->unk0f += 1;
                    }
                    break;
                case 2:
                    if (rec->unk1c > lbl_803890BC) {
                        fn_800C25B8(0x392);
                        rec->unk1c = lbl_80388FE8;
                    } else if (U32(obj, 0x100) == 0) {
                        rec->unk1c = lbl_80389038;
                        rec->unk0f = 0;
                    }
                    break;
                }
                break;
            case 0x390:
                {
                    u8 *p = (u8 *)U32(obj, 0x100);

                    if (p != 0 && U8(p, 0x4) == 6) {
                        if (rec->unk1c < lbl_80388FE8) {
                            s32 v = S16(obj, 0xde);

                            if (rec->unk0f == 0) {
                                rec->unk10 = v;
                                rec->unk0f = rec->unk0f + 1;
                                break;
                            }
                            if (v >= rec->unk10) {
                                break;
                            }
                            if ((s32)U32(lbl_802A2D20, 0xbc) == 0x5b ||
                                (s32)U32(lbl_802A2D20, 0xbc) == 0x5c ||
                                (s32)U32(lbl_802A2D20, 0xbc) == 0x5d) {
                                fn_800C25B8(0x390);
                            }
                            rec->unk10 = v;
                            rec->unk1c = lbl_80388FE8;
                            break;
                        }
                        if (rec->unk1c > lbl_80389078) {
                            rec->unk1c = lbl_80389038;
                            break;
                        }
                        break;
                    }
                    rec->unk1c = lbl_80389038;
                    rec->unk0f = 0;
                }
                break;
            case 0x394:
                if (fn_80126B18(0, 0x41b) != 0 && (s32)U8(lbl_802A2B60, 0xa) == 1) {
                    fn_800C25B8(0x394);
                }
                break;
            case 0x395:
                if (fn_80126B18(0, 0x23ab) != 0) {
                    fn_800C25B8(0x395);
                }
                break;
            case 0x396:
                if (fn_80126B18(0, 0x1fcd) != 0) {
                    fn_800C25B8(0x396);
                }
                break;
            case 0x397:
                if (findById(0x396)->unk0d == 4) {
                    fn_800C25B8(0x397);
                }
                break;
            case 0x31:
                if (rec->unk1c < lbl_80388FE8) {
                    s32 v = S8(lbl_802A2B60, 0x44);

                    if (v > rec->unk0f) {
                        u8 *p = (u8 *)U32(obj, 0x100);

                        if (p != 0 && U8(p, 0x4) == 6) {
                            if (fn_80015AB8(0) % 100 < 0x1e) {
                                if (fn_80015AB8(0) % 100 < 0x32) {
                                    fn_800C25B8(0x31);
                                } else {
                                    switch (fn_80015AB8(0) % 5) {
                                    case 0:
                                    default: fn_800C25B8(0x20a); break;
                                    case 1: fn_800C25B8(0x20b); break;
                                    case 2: fn_800C25B8(0x20c); break;
                                    case 3: fn_800C25B8(0x20d); break;
                                    case 4: fn_800C25B8(0x20e); break;
                                    }
                                }
                            }
                        }
                        rec->unk1c = lbl_80388FE8;
                    }
                    rec->unk0f = v;
                } else if (rec->unk1c > lbl_803890C4) {
                    rec->unk1c = lbl_80389038;
                }
                break;
            case 0x162:
                if (findById(0x31)->unk0d == 4) {
                    fn_800C25B8(0x162);
                }
                break;
            case 0x37b:
                if (fn_8001CFEC() != 0) {
                    break;
                }
                if (findById(0x35b)->unk0d != 5) {
                    break;
                }
                if (d != 0) {
                    break;
                }
                fn_800C25B8(0x37b);
                break;
            case 0x368:
                if (fn_8001D1C4() == 0 && a > 0x64) {
                    fn_800C25B8(0x368);
                }
                break;
            case 0x3c7:
                {
                    u8 *p = lbl_80386118;

                    if (p == 0) {
                        break;
                    }
                    if (rec->unk1c < lbl_80388FE8) {
                        if (!(F32(p, 0x6c) > lbl_803890C8)) {
                            break;
                        }
                        switch (rec->unk0f) {
                        case 0: fn_800C25B8(0x3b4); break;
                        case 1: fn_800C25B8(0x3b7); break;
                        case 2: fn_800C25B8(0x3ba); break;
                        case 3: fn_800C25B8(0x3be); break;
                        case 4: fn_800C25B8(0x3c1); break;
                        case 5: fn_800C25B8(0x3c7); break;
                        }
                        if (rec->unk0f < 6) {
                            rec->unk0f = rec->unk0f + 1;
                        }
                        rec->unk1c = lbl_80388FE8;
                        break;
                    }
                    if (rec->unk1c > lbl_803890C4) {
                        rec->unk1c = lbl_80389038;
                    }
                }
                break;
            case 0x3b5:
                if (findById(0x3b4)->unk0d == 4) {
                    fn_800C25B8(0x3b5);
                }
                break;
            case 0x3b6:
                if (findById(0x3b5)->unk0d == 4) {
                    fn_800C25B8(0x3b6);
                }
                break;
            case 0x3b8:
                if (findById(0x3b7)->unk0d == 4) {
                    fn_800C25B8(0x3b8);
                }
                break;
            case 0x3b9:
                if (findById(0x3b8)->unk0d == 4) {
                    fn_800C25B8(0x3b9);
                }
                break;
            case 0x3bb:
                if (findById(0x3ba)->unk0d == 4) {
                    fn_800C25B8(0x3bb);
                }
                break;
            case 0x3bc:
                if (findById(0x3bb)->unk0d == 4) {
                    fn_800C25B8(0x3bc);
                }
                break;
            case 0x3bd:
                if (findById(0x3bc)->unk0d == 4) {
                    fn_800C25B8(0x3bd);
                }
                break;
            case 0x3bf:
                if (findById(0x3be)->unk0d == 4) {
                    fn_800C25B8(0x3bf);
                }
                break;
            case 0x3c0:
                if (findById(0x3bf)->unk0d == 4) {
                    fn_800C25B8(0x3c0);
                }
                break;
            case 0x3c2:
                if (findById(0x3c1)->unk0d == 4) {
                    fn_800C25B8(0x3c2);
                }
                break;
            case 0x3c3:
                if (findById(0x3c2)->unk0d == 4) {
                    fn_800C25B8(0x3c3);
                }
                break;
            case 0x3c4:
                if (findById(0x3c3)->unk0d == 4) {
                    fn_800C25B8(0x3c4);
                }
                break;
            case 0x3c5:
                if (findById(0x3c4)->unk0d == 4) {
                    fn_800C25B8(0x3c5);
                }
                break;
            case 0x3c6:
                if (findById(0x3c5)->unk0d == 4) {
                    fn_800C25B8(0x3c6);
                }
                break;
            case 0x3c8:
                if (findById(0x3c7)->unk0d == 4) {
                    fn_800C25B8(0x3c8);
                }
                break;
            case 0x376:
                break;
            }
    }
    return 0;
}
