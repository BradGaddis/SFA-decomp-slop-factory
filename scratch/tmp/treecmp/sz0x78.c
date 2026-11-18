#include "types.h"

extern u8 lbl_8024B2A4[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802A2D20[];
extern u8 *lbl_80386118;
extern u8 lbl_80385C90;
extern u32 lbl_803854B4;

extern const f32 lbl_80388FE0;
extern const f32 lbl_80388FE4;
extern const f32 lbl_80388FE8;
extern const f32 lbl_80388FEC;
extern const f32 lbl_80389014;
extern const f32 lbl_80389038;
extern const f32 lbl_80389054;
extern const f32 lbl_80389068;
extern const f32 lbl_80389074;
extern const f32 lbl_80389078;
extern const f32 lbl_803890C4;
extern const f32 lbl_803890EC;
extern const f32 lbl_803890F0;

u8 *fn_8001DBB8(s32);
s32 fn_80126758(s32);
s32 fn_80126778(s32);
s32 fn_80126B18(s32, s32);
s32 fn_80126E1C(s32);
s32 fn_80110754(s32);
s32 fn_80110780(s32);
s32 fn_801266A4(s32);
s32 fn_801266C8(s32 *, s32 *, f32 *, f32 *);
void fn_801269FC(s32, void *);
s32 fn_8006F1A8(void *);
s32 fn_80015AB8(s32);
s32 fn_800C25B8(s32);
void fn_800FCD0C(s32);

#define U8(p, o)  (*(u8 *)((u8 *)(p) + (o)))
#define S8(p, o)  (*(s8 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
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

u32 fn_800BFA18(void) {
    u8 *obj;
    u8 *pmap;
    Rec *rec;
    s32 i;
    s32 c1;
    s32 c2;
    s32 q;
    s32 v;
    u8 sp_frame[0x78] __attribute__((aligned(16)));
    s32 found;

    obj = fn_8001DBB8(0);
    if (obj == 0) {
        return 0;
    }
    pmap = (u8 *)U32(obj, 0x104);
    if (S16(obj, 0xde) <= 0) {
        return 0;
    }
    c1 = fn_80126758(0x2c);
    c2 = fn_80126778(0x2c);
    i = fn_80126758(0x32);
    v = fn_80126778(0x32);
    if (i != 0) {
        q = v * 100 / i;
    } else {
        q = 0;
    }
    rec = (Rec *)lbl_8024B2A4;
    for (i = 0; i < lbl_803854B4; i++, rec++) {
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
        case 0x14:
            if (U8(lbl_802A2B60, 0x141) != 4) {
                break;
            }
            fn_800FCD0C(1);
            fn_800C25B8(0x14);
            break;
        case 0xf4:
            if (U8(lbl_802A2B60, 0x141) != 4) {
                break;
            }
            if (rec->unk0f != 0) {
                if (rec->unk1c < lbl_80388FE8) {
                    v = fn_80015AB8(0) % 5;
                    if (v == rec->unk10) {
                        v = (v + 1) % 5;
                    }
                    switch (v) {
                    case 0:
                    default: fn_800C25B8(0xf4); break;
                    case 1: fn_800C25B8(0x100); break;
                    case 2: fn_800C25B8(0x101); break;
                    case 3: fn_800C25B8(0x102); break;
                    case 4: fn_800C25B8(0xa1); break;
                    }
                    rec->unk1c = lbl_80388FE8;
                    rec->unk10 = v;
                    break;
                }
                if (rec->unk1c > lbl_80389078) {
                    rec->unk1c = lbl_80389038;
                }
                break;
            }
            if (rec->unk1c < lbl_80388FE8) {
                rec->unk1c = lbl_80388FE8;
                break;
            }
            if (rec->unk1c >= lbl_80389074) {
                rec->unk1c = lbl_80389038;
                rec->unk0f = 1;
            }
            break;
        case 0xf7:
            if (findById(0x139)->unk0d == 4 || findById(0xf6)->unk0d == 4) {
                fn_800C25B8(0xf7);
            }
            break;
        case 0xf8:
            if (U8(lbl_802A2B60, 0x141) != 4) {
                break;
            }
            if (fn_801266C8((s32 *)(sp_frame + 0x2c), (s32 *)(sp_frame + 0x28), (f32 *)(sp_frame + 0x24), (f32 *)(sp_frame + 0x20)) == 0) {
                break;
            }
            if ((*(s32 *)(sp_frame + 0x28)) != 0) {
                rec->unk0f = 1;
                break;
            }
            if (rec->unk0f != 0) {
                fn_800C25B8(0xf8);
                rec->unk0f = 0;
            }
            break;
        case 0xf9:
            if (findById(0xf8)->unk0d == 5) {
                fn_800C25B8(0xf9);
            }
            break;
        case 0xfa:
            if (U8(lbl_802A2B60, 0x141) != 4) {
                break;
            }
            if (fn_801266C8((s32 *)(sp_frame + 0x3c), (s32 *)(sp_frame + 0x38), (f32 *)(sp_frame + 0x34), (f32 *)(sp_frame + 0x30)) == 0) {
                break;
            }
            if (!((*(f32 *)(sp_frame + 0x34)) < lbl_80388FE4)) {
                break;
            }
            if (lbl_80388FE8 == (*(f32 *)(sp_frame + 0x34))) {
                break;
            }
            fn_800C25B8(0xfa);
            break;
        case 0x11c:
            break;
        case 0xfb:
            break;
        case 0xfc:
            if (U8(lbl_802A2B60, 0x141) != 4) {
                break;
            }
            if (fn_801266C8((s32 *)(sp_frame + 0x6c), (s32 *)(sp_frame + 0x68), (f32 *)(sp_frame + 0x64), (f32 *)(sp_frame + 0x60)) == 0) {
                break;
            }
            if (rec->unk1c < lbl_80388FE8) {
                rec->unk1c = lbl_80388FE8;
                break;
            }
            if ((*(s32 *)(sp_frame + 0x68)) != 0) {
                findById(0xf5)->unk0d = 5;
                findById(0xfc)->unk0d = 5;
                break;
            }
            if (!(rec->unk1c >= lbl_803890C4)) {
                break;
            }
            if ((*(s32 *)(sp_frame + 0x6c)) > 2) {
                break;
            }
            if (lbl_80388FE4 != (*(f32 *)(sp_frame + 0x64))) {
                break;
            }
            if (lbl_80388FE8 != (*(f32 *)(sp_frame + 0x60))) {
                break;
            }
            if (fn_80110754(3) != 0) {
                fn_800C25B8(0xfc);
                break;
            }
            if (fn_80015AB8(0) & 1) {
                fn_800C25B8(0xf5);
            } else {
                fn_800C25B8(0xfc);
            }
            rec->unk1c = lbl_80389038;
            break;
        case 0xfd:
            if (U8(lbl_802A2B60, 0x141) != 4) {
                break;
            }
            if (fn_80110754(2) != 0) {
                fn_800C25B8(0xfd);
                break;
            }
            rec->unk0d = 5;
            break;
        case 0xfe:
            if (U8(lbl_802A2B60, 0x141) != 4) {
                break;
            }
            if (fn_801266C8((s32 *)(sp_frame + 0x1c), (s32 *)(sp_frame + 0x18), (f32 *)(sp_frame + 0x14), (f32 *)(sp_frame + 0x10)) == 0) {
                break;
            }
            switch (rec->unk0f) {
            case 0:
                if ((*(f32 *)(sp_frame + 0x14)) < lbl_803890EC && lbl_80388FE8 != (*(f32 *)(sp_frame + 0x14))) {
                    if (fn_800C25B8(0x13a) < 0) {
                        fn_800C25B8(0xfb);
                    }
                    rec->unk0f = rec->unk0f + 1;
                }
                break;
            case 1:
                if ((*(f32 *)(sp_frame + 0x14)) < lbl_80388FE0 && lbl_80388FE8 != (*(f32 *)(sp_frame + 0x14))) {
                    if (fn_800C25B8(0x13a) < 0) {
                        fn_800C25B8(0xfb);
                    }
                    rec->unk0f = rec->unk0f + 1;
                }
                break;
            case 2:
                if ((*(f32 *)(sp_frame + 0x14)) < lbl_803890F0 && lbl_80388FE8 != (*(f32 *)(sp_frame + 0x14))) {
                    fn_800C25B8(0xfe);
                    rec->unk0f = rec->unk0f + 1;
                }
                break;
            }
            break;
        case 0x103:
            if (U8(lbl_802A2B60, 0x141) != 4) {
                break;
            }
            if (U32(obj, 0x100) != 0) {
                rec->unk1c = lbl_80389038;
                break;
            }
            if (rec->unk1c < lbl_80388FE8) {
                rec->unk1c = lbl_80388FE8;
                break;
            }
            if (rec->unk1c > lbl_80389074) {
                fn_800C25B8(0x103);
                rec->unk1c = lbl_80389038;
            }
            break;
        case 0x104:
            if (U8(lbl_802A2B60, 0x141) != 1) {
                break;
            }
            if (rec->unk1c < lbl_80388FE8) {
                rec->unk1c = lbl_80388FE8;
                break;
            }
            if (!(rec->unk1c > lbl_80388FEC)) {
                break;
            }
            rec->unk1c = lbl_80389038;
            fn_800C25B8(0x104);
            break;
        case 0x105:
            if (U8(lbl_802A2B60, 0x141) != 1) {
                rec->unk0d = 5;
                break;
            }
            if (U8(lbl_802A2B60, 0x120) != 2) {
                rec->unk0d = 5;
                break;
            }
            if (rec->unk1c < lbl_80388FE8) {
                rec->unk1c = lbl_80388FE8;
                break;
            }
            if (!(rec->unk1c > lbl_80389068)) {
                break;
            }
            if (U32(lbl_802A2D20, 0xc0) == 0) {
                rec->unk1c = lbl_80389038;
                fn_800C25B8(0x105);
            } else {
                rec->unk1c = lbl_80389038;
                rec->unk0d = 5;
            }
            break;
        case 0x106:
            break;
        case 0x107:
            if (U8(lbl_802A2B60, 0x141) == 1) {
                if (U8(lbl_802A2B60, 0xa) == 6) {
                    fn_800C25B8(0x107);
                }
            } else {
                rec->unk0d = 5;
            }
            break;
        case 0x108:
            if (U8(lbl_802A2B60, 0x141) != 1) {
                break;
            }
            found = 0;
            if (U32(obj, 0x100) == 0) {
                if (S8(pmap, 0x232) >= 2 && rec->unk0f == 0) {
                    rec->unk0f = 1;
                    found = 1;
                }
            }
            if (findById(0x637)->unk0d == 4) {
                found = 1;
            }
            if (found == 0) {
                break;
            }
            if (obj != 0) {
                if (U8(lbl_802A2B60, 0x120) == 0 || U8(lbl_802A2B60, 0x120) == 1) {
                    fn_800C25B8(0x108);
                    break;
                }
            }
            if (obj != 0 && U8(lbl_802A2B60, 0x120) == 2) {
                fn_800C25B8(0x109);
            }
            break;
        case 0x109:
            break;
        case 0x10a:
            if (U8(lbl_802A2B60, 0x141) != 2) {
                break;
            }
            if (fn_80126B18(0, 0x25f) != 0) {
                fn_800C25B8(0x10a);
            }
            break;
        case 0x10b:
            if (findById(0x10a)->unk0d == 5) {
                fn_800C25B8(0x10b);
            }
            break;
        case 0x10c:
            if (U8(lbl_802A2B60, 0x141) != 3) {
                break;
            }
            if (fn_80126B18(0, 0xdf) != 0) {
                fn_800C25B8(0x10c);
            }
            break;
        case 0x10d:
            fn_801269FC(0, (s32 *)(sp_frame + 0x70));
            if (fn_8006F1A8((s32 *)(sp_frame + 0x70)) == 0) {
                break;
            }
            fn_800C25B8(0x10d);
            findById(0x10e)->unk0d = 0;
            findById(0x10e)->unk1c = lbl_80388FE8;
            break;
        case 0x10e:
            if (rec->unk1c > lbl_80389014) {
                fn_800C25B8(0x10e);
                rec->unk1c = lbl_80389038;
            }
            break;
        case 0x112:
            if (U8(lbl_802A2B60, 0x141) != 1) {
                break;
            }
            if (rec->unk1c < lbl_80388FE8) {
                v = fn_80126E1C(0x2c);
                if (rec->unk0f == 0) {
                    rec->unk0f = v;
                }
                if (rec->unk0f != v) {
                    if (U8(lbl_802A2B60, 0xa) == 6) {
                        if (v % 10 == 0) {
                            fn_800C25B8(0x637);
                            rec->unk1c = lbl_80388FE8;
                        }
                    } else if (v % 5 == 0) {
                        rec->unk10 = rec->unk10 + 1;
                        if (U8(lbl_802A2B60, 0x120) == 2) {
                            if (rec->unk10 & 1) {
                                fn_800C25B8(0x113);
                            } else {
                                fn_800C25B8(0x115);
                            }
                        } else if (rec->unk10 & 1) {
                            fn_800C25B8(0x112);
                        } else {
                            fn_800C25B8(0x114);
                        }
                        rec->unk1c = lbl_80388FE8;
                    }
                }
                rec->unk0f = v;
            }
            if (rec->unk1c > lbl_80389014) {
                rec->unk1c = lbl_80389038;
                rec->unk0f = 0;
            }
            break;
        case 0x116:
            if (U8(lbl_802A2B60, 0x141) != 1) {
                break;
            }
            if (c1 > 0) {
                fn_800C25B8(0x116);
            }
            break;
        case 0x117:
            if (U8(lbl_802A2B60, 0x141) == 1) {
                if (findById(0x116)->unk0d != 5) {
                    break;
                }
                if (c2 != 0) {
                    break;
                }
                if (fn_80126B18(0, 0x190) == 0 && fn_80126B18(0, 0x191) == 0) {
                    fn_800C25B8(0x117);
                } else {
                    fn_800C25B8(0x118);
                    findById(0x117)->unk0d = 5;
                }
            } else {
                findById(0x117)->unk0d = 5;
                findById(0x118)->unk0d = 5;
            }
            break;
        case 0x118:
            break;
        case 0x119:
            if (U8(lbl_802A2B60, 0x141) > 3) {
                break;
            }
            switch (rec->unk0f) {
            case 0:
                if (U16(obj, 0x24e) > 0x3200) {
                    rec->unk0f = rec->unk0f + 1;
                }
                break;
            case 1:
                if (U16(obj, 0x24e) == 0) {
                    rec->unk0f = rec->unk0f - 1;
                    rec->unk10 = rec->unk10 + 1;
                    if (rec->unk10 >= 2) {
                        fn_800C25B8(0x119);
                    }
                }
                break;
            }
            break;
        case 0x11a:
            if (U8(lbl_802A2B60, 0x141) > 3) {
                break;
            }
            if (rec->unk1c < lbl_80388FE8) {
                if (rec->unk10 != S16(obj, 0xde) && U32(obj, 0x100) == 0 &&
                    U32(lbl_802A2D20, 0xbc) == 0x50) {
                    rec->unk0f = rec->unk0f + 1;
                    switch (rec->unk0f) {
                    case 1:
                    case 3:
                    case 6:
                        if (U8(lbl_802A2B60, 0x120) == 0 ||
                            U8(lbl_802A2B60, 0x120) == 1) {
                            fn_800C25B8(0x11a);
                        }
                        rec->unk1c = lbl_80388FE8;
                        break;
                    }
                }
                rec->unk10 = S16(obj, 0xde);
                break;
            }
            if (rec->unk1c > lbl_80389014) {
                rec->unk10 = S16(obj, 0xde);
                rec->unk1c = lbl_80389038;
            }
            break;
        case 0x11b:
            break;
        case 0x11d:
            if (findById(0x124)->unk0d == 4) {
                fn_800C25B8(0x11d);
            }
            break;
        case 0x11f:
            if (U8(lbl_802A2B60, 0x141) != 3) {
                break;
            }
            if (rec->unk1c < lbl_80388FE8) {
                rec->unk1c = lbl_80388FE8;
                break;
            }
            if (rec->unk0f != 0) {
                if (q == 0) {
                    rec->unk1c = lbl_80389038;
                    fn_800C25B8(0x11f);
                }
                break;
            }
            if (rec->unk1c >= lbl_80389054) {
                rec->unk1c = lbl_80389038;
                fn_800C25B8(0x11f);
                rec->unk0f = rec->unk0f + 1;
            }
            break;
        case 0x122:
            if (U8(lbl_802A2B60, 0x141) != 2) {
                break;
            }
            if (U32(obj, 0x100) == 0) {
                break;
            }
            if (fn_80126B18(0, 0x1a0) != 0) {
                fn_800C25B8(0x122);
            }
            break;
        case 0x123:
            if (U8(lbl_802A2B60, 0x141) <= 3) {
                if (rec->unk10 != S16(obj, 0xde) && U32(obj, 0x100) != 0 &&
                    U8(U32(obj, 0x100), 0x4) == 7 && U32(lbl_802A2D20, 0xbc) == 0x50) {
                    rec->unk0f = rec->unk0f + 1;
                    switch (rec->unk0f) {
                    case 1:
                    case 3:
                    case 6:
                        fn_800C25B8(0x123);
                        break;
                    }
                }
                rec->unk10 = S16(obj, 0xde);
                break;
            }
            if (rec->unk0f == 0) {
                rec->unk10 = S16(obj, 0xde);
                rec->unk0f = 1;
            }
            if (rec->unk10 != S16(obj, 0xde) && U32(lbl_802A2D20, 0xbc) == 0x65 &&
                U32(obj, 0x100) != 0 && U8(U32(obj, 0x100), 0x4) == 7) {
                fn_800C25B8(0x123);
                rec->unk0f = 0;
            }
            rec->unk10 = S16(obj, 0xde);
            break;
        case 0x124:
            if (U8(lbl_802A2B60, 0x141) < 2) {
                break;
            }
            switch (rec->unk0f) {
            case 0:
                if (fn_801266A4(3) > 0) {
                    rec->unk0f = rec->unk0f + 1;
                }
                break;
            case 1:
                if (fn_801266A4(3) == 0) {
                    rec->unk0f = rec->unk0f + 1;
                }
                break;
            case 2:
                if (fn_801266A4(3) > 0) {
                    rec->unk0f = rec->unk0f - 1;
                    fn_800C25B8(0x124);
                }
                break;
            }
            break;
        case 0x125:
            if (U8(lbl_802A2B60, 0x141) == 2) {
                v = c1 - rec->unk10;
                switch (rec->unk0f) {
                case 0:
                    rec->unk10 = c1;
                    rec->unk0f = rec->unk0f + 1;
                    break;
                case 1:
                    if ((v != 0 ? (c2 - rec->unk10) * 100 / v : 0) > 0x28) {
                        fn_800C25B8(0x12f);
                        rec->unk0f = rec->unk0f + 1;
                    }
                    break;
                case 2:
                    if ((v != 0 ? (c2 - rec->unk10) * 100 / v : 0) > 0x50) {
                        fn_800C25B8(0x125);
                        rec->unk0f = rec->unk0f + 1;
                    }
                    break;
                }
            }
            if (U8(lbl_802A2B60, 0x141) != 3) {
                break;
            }
            if (rec->unk0f == 0xff) {
                break;
            }
            if (q > 0x28) {
                fn_800C25B8(0x125);
                rec->unk0f = 0xff;
            }
            break;
        case 0x126:
            if (U8(lbl_802A2B60, 0x141) != 3) {
                break;
            }
            if (q > 0x50) {
                fn_800C25B8(0x126);
            }
            break;
        case 0x127:
            if (findById(0x126)->unk0d == 4) {
                fn_800C25B8(0x127);
            }
            break;
        case 0x128:
            if (findById(0x127)->unk0d == 4) {
                fn_800C25B8(0x128);
            }
            break;
        case 0x129:
            if (findById(0x128)->unk0d == 4) {
                fn_800C25B8(0x129);
            }
            break;
        case 0x12a:
            if (findById(0x129)->unk0d == 4) {
                fn_800C25B8(0x12a);
            }
            break;
        case 0x12e:
            if (findById(0x142)->unk0d == 4) {
                fn_800C25B8(0x12e);
            }
            break;
        case 0x130:
            if (U8(lbl_802A2B60, 0x141) != 2) {
                break;
            }
            if (rec->unk0f < 5) {
                if (fn_80126B18(0, 0x190) != 0 || fn_80126B18(0, 0x193) != 0) {
                    fn_800C25B8(0x130);
                    rec->unk0f = rec->unk0f + 1;
                }
                break;
            }
            findById(0x130)->unk0d = 5;
            break;
        case 0x131:
            if (rec->unk1c < lbl_80388FE8) {
                rec->unk1c = lbl_80388FE8;
                break;
            }
            if (rec->unk1c > lbl_80389014) {
                if (U32(obj, 0x100) != 0 && U8(U32(obj, 0x100), 0x4) == 7 &&
                    (fn_80126B18(0, 0x4b0) != 0 || fn_80126B18(0, 0x4b1) != 0)) {
                    if (U8(lbl_802A2B60, 0x120) == 2 || U8(lbl_802A2B60, 0x120) == 0) {
                        fn_800C25B8(0x131);
                    } else if (U8(lbl_802A2B60, 0x120) == 1) {
                        fn_800C25B8(0x146);
                    }
                    rec->unk1c = lbl_80389038;
                }
            }
            break;
        case 0x132:
            if (U8(lbl_802A2B60, 0x141) != 2) {
                break;
            }
            if (U32(obj, 0x100) == 0) {
                break;
            }
            if (U8(U32(obj, 0x100), 0x4) != 7) {
                break;
            }
            fn_800C25B8(0x132);
            break;
        case 0x133:
            break;
        case 0x134:
            if (U8(lbl_802A2B60, 0x141) != 2) {
                break;
            }
            if (rec->unk1c < lbl_80388FE8) {
                rec->unk1c = lbl_80388FE8;
                break;
            }
            if (!(rec->unk1c >= lbl_80389068)) {
                break;
            }
            if (U32(obj, 0x100) == 0) {
                rec->unk1c = lbl_80389038;
                fn_800C25B8(0x134);
                break;
            }
            rec->unk0d = 5;
            break;
        case 0x135:
            break;
        case 0x136:
            if (U8(lbl_802A2B60, 0x141) != 2) {
                break;
            }
            v = 0;
            switch (rec->unk0f) {
            case 0:
                if (U8(lbl_802A2B60, 0x120) == 0) {
                    if (fn_80110780(3) == 1) {
                        rec->unk1c = lbl_80388FE8;
                        rec->unk0f = rec->unk0f + 1;
                    }
                } else {
                    rec->unk0f = 0xa;
                }
                break;
            case 1:
                if (rec->unk1c > lbl_80389014) {
                    v = 1;
                }
                break;
            case 2:
                if (rec->unk1c > lbl_803890C4) {
                    v = 1;
                }
                break;
            }
            if (v != 0) {
                if (fn_80110780(3) == 1) {
                    fn_800C25B8(0x136);
                    rec->unk1c = lbl_80388FE8;
                }
                rec->unk0f = rec->unk0f + 1;
            }
            break;
        case 0x137:
            break;
        case 0x138:
            if (findById(0xf7)->unk0d != 5) {
                break;
            }
            if (fn_801266C8((s32 *)(sp_frame + 0x4c), (s32 *)(sp_frame + 0x48), (f32 *)(sp_frame + 0x44), (f32 *)(sp_frame + 0x40)) == 0) {
                break;
            }
            if (rec->unk0f == 0) {
                if ((*(s32 *)(sp_frame + 0x4c)) != 3) {
                    break;
                }
                if (rec->unk10 != 0) {
                    fn_800C25B8(0x138);
                } else {
                    rec->unk10 = rec->unk10 + 1;
                }
                rec->unk0f = rec->unk0f + 1;
                break;
            }
            if ((*(s32 *)(sp_frame + 0x4c)) == 3) {
                break;
            }
            rec->unk0f = 0;
            break;
        case 0x139:
            if (U8(lbl_802A2B60, 0x141) != 4) {
                break;
            }
            if (rec->unk10 >= 2) {
                break;
            }
            if (fn_801266C8((s32 *)(sp_frame + 0x5c), (s32 *)(sp_frame + 0x58), (f32 *)(sp_frame + 0x54), (f32 *)(sp_frame + 0x50)) == 0) {
                break;
            }
            if ((*(s32 *)(sp_frame + 0x5c)) != 3) {
                rec->unk0f = 0;
                break;
            }
            if (rec->unk0f != 0) {
                break;
            }
            if (fn_800C25B8(0x139) < 0) {
                fn_800C25B8(0xf6);
            }
            rec->unk0f = 1;
            rec->unk10 = rec->unk10 + 1;
            break;
        case 0x13a:
            break;
        case 0x13b:
            if (U8(lbl_802A2B60, 0x141) != 3) {
                break;
            }
            if (rec->unk1c < lbl_80388FE8) {
                rec->unk1c = lbl_80388FE8;
                break;
            }
            if (rec->unk1c >= lbl_80389078) {
                rec->unk1c = lbl_80389038;
                fn_800C25B8(0x13b);
            }
            break;
        case 0x13c:
            if (U8(lbl_802A2B60, 0x141) != 3) {
                break;
            }
            v = fn_80126E1C(0x23);
            switch (rec->unk0f) {
            case 0:
                if (v > 0 && v < 0x64) {
                    fn_800C25B8(0x13c);
                    rec->unk0f = rec->unk0f + 1;
                }
                break;
            case 1:
                if (v < 0) {
                    rec->unk0f = rec->unk0f - 1;
                }
                break;
            }
            break;
        case 0x13d:
            if (U8(lbl_802A2B60, 0x141) != 3) {
                break;
            }
            if (fn_80126778(0x32) > 0) {
                fn_800C25B8(0x13d);
            }
            break;
        case 0x13e:
            if (findById(0x13d)->unk0d == 5) {
                fn_800C25B8(0x13e);
            }
            break;
        case 0x13f:
            if (findById(0x13e)->unk0d == 4) {
                fn_800C25B8(0x13f);
            }
            break;
        case 0x140:
            if (findById(0x13f)->unk0d == 4) {
                fn_800C25B8(0x140);
            }
            break;
        case 0x141:
            if (U8(lbl_802A2B60, 0x141) != 3) {
                break;
            }
            if (q > 0x14) {
                fn_800C25B8(0x141);
            }
            break;
        case 0x142:
            if (U8(lbl_802A2B60, 0x141) != 3) {
                break;
            }
            if (q >= 0x64) {
                fn_800C25B8(0x142);
            }
            break;
        case 0x143:
            if (findById(0x13b)->unk0d == 5) {
                fn_800C25B8(0x143);
            }
            break;
        case 0x147:
            if (U8(lbl_802A2B60, 0x141) != 3) {
                break;
            }
            if (lbl_80385C90 == 0) {
                break;
            }
            if (rec->unk1c < lbl_80388FE8) {
                if (rec->unk0f == 0 && q >= 0x32 && fn_80126B18(0, 0x190) != 0) {
                    fn_800C25B8(0x147);
                    rec->unk1c = lbl_80388FE8;
                }
            } else if (rec->unk1c > lbl_80389078) {
                rec->unk1c = lbl_80389038;
            }
            if (fn_80126B18(0, 0x195) != 0) {
                rec->unk0f = 1;
            }
            break;
        case 0x148:
            if (findById(0x147)->unk0d == 4) {
                fn_800C25B8(0x148);
            }
            break;
        case 0x14c:
            if (U8(lbl_802A2B60, 0x141) != 3) {
                break;
            }
            if (rec->unk1c < lbl_80388FE8) {
                if (rec->unk0f == 0 && q >= 0x32 && fn_80126B18(0, 0x1770) != 0) {
                    if (fn_800C25B8(0x14a) < 0) {
                        if (fn_800C25B8(0x14b) < 0) {
                            fn_800C25B8(0x14c);
                        }
                    }
                    rec->unk1c = lbl_80388FE8;
                }
            } else if (rec->unk1c > lbl_80389078) {
                rec->unk1c = lbl_80389038;
            }
            if (fn_80126B18(0, 0xe0) != 0) {
                rec->unk0f = 1;
            }
            if (findById(0x14a)->unk0d == 4) {
                fn_800C25B8(0x14b);
            }
            if (fn_80110754(2) != 0) {
                if (findById(0x14a)->unk0d == 4) {
                    fn_800C25B8(0x14c);
                }
            } else {
                if (findById(0x14b)->unk0d == 4) {
                    fn_800C25B8(0x14c);
                }
            }
            break;
        }
    }
    return 0;
}
