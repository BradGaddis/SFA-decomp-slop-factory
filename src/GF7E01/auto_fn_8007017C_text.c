#include "types.h"

typedef struct UnkEntry {
    s16 unk0;   /* 0x0 */
    s16 unk2;   /* 0x2 */
    s16 id;     /* 0x4 */
    s16 flags;  /* 0x6 */
    f32 unk8;   /* 0x8 */
    f32 unkC;   /* 0xC */
    f32 unk10;  /* 0x10 */
    u8 unk14;   /* 0x14 */
    u8 unk15;   /* 0x15 */
    s16 unk16;  /* 0x16 */
} UnkEntry;     /* 0x18 */

extern u8 *lbl_80385DD0;
extern f32 lbl_80385DD4;
extern f32 lbl_80385DD8;
extern f32 lbl_80385DDC;
extern s16 lbl_80385E2C;
extern s32 lbl_80385E38;
extern s16 lbl_80385E68;
extern s16 lbl_80385E6A;
extern const f32 lbl_80387DE8;   /* 1.0 */
extern const f32 lbl_80387DEC;   /* 0.0 */
extern const f32 lbl_80387DF4;   /* 0.1 */
extern const f32 lbl_80387E0C;   /* 5.0 */
extern const f32 lbl_80387E14;   /* 0.8 */
extern const f32 lbl_80387E18;   /* 5.0000005 */
extern const f32 lbl_80387E40;   /* 0.0078125 */
extern const f32 lbl_80387E44;   /* 10.0 */
extern const f32 lbl_80387EE4;   /* 0.05 */

void fn_80162610(s32 arg0);
f32 fn_80068774(s8 arg0, s8 arg1, s16 arg2, s32 arg3);
void fn_8015D214(void *arg0);
void fn_80015A30(void *arg0);
u32 fn_80160E14(u32 arg0, s32 arg1, f32 *arg2);
void fn_80015884(void *arg0, void *arg1, void *arg2);
f32 fn_80068C7C(void *arg0, s32 arg1, f32 arg2, f32 arg3);
void fn_8016106C(s32 arg0, s32 arg1);
void fn_801621B0(s32 arg0);
void fn_800A22B4(s32 arg0);
void fn_80177604(void);
void fn_801775E4(void);

static inline f32 clamp(f32 x) {
    if (x < lbl_80387DEC) {
        return lbl_80387DEC;
    }
    if (x >= lbl_80387DE8) {
        return lbl_80387DEC;
    }
    if (x >= lbl_80387E14) {
        return lbl_80387E18 * (lbl_80387DE8 - x);
    }
    return lbl_80387DE8;
}

static inline f32 unk_factor(f32 x, f32 t, f32 d) {
    if (t <= lbl_80387DEC) {
        if (d <= lbl_80387DEC) {
            return lbl_80387DE8;
        }
        if (lbl_80385DD4 > lbl_80387DEC) {
            d = d * __fres(lbl_80385DD4);
        } else {
            d = d * lbl_80387E40;
        }
        if (x < d) {
            return lbl_80387DEC;
        }
        if (x < d + lbl_80387DF4) {
            return lbl_80387E44 * (x - d);
        }
        return lbl_80387DE8;
    }
    if (d <= lbl_80387DEC) {
        return clamp(x);
    }
    if (x <= d) {
        return lbl_80387DEC;
    }
    if (x >= lbl_80387DE8) {
        return lbl_80387DEC;
    }
    if (x < d + lbl_80387DF4) {
        return lbl_80387E44 * (x - d);
    }
    if (x >= lbl_80387E14) {
        return lbl_80387E0C * (lbl_80387DE8 - x);
    }
    return lbl_80387DE8;
}

void fn_8007017C(u32 arg0, s32 arg1, f32 arg2, void *arg3)
{
    u8 sp30[0x40] __attribute__((aligned(16)));
    u8 sp20[0x10] __attribute__((aligned(16)));
    u8 sp10[0x10] __attribute__((aligned(16)));
    s32 mode;
    UnkEntry *e;
    s32 i;
    s32 j;
    f32 x;
    f32 t;
    f32 f;

    if (lbl_80385DD0 == NULL) {
        return;
    }
    e = (UnkEntry *)(*(u8 **)(lbl_80385DD0 + 4) + arg1 * 0x18);
    if (lbl_80385E2C & e->flags) {
        return;
    }
    if (lbl_80385E38 == 0 && e->id != 0) {
        if (e->flags & 0x20) {
            mode = 2;
        } else {
            mode = 1;
        }
    } else {
        mode = 0;
    }
    fn_80162610(((e->flags >> 1) & 1) ^ 1);
    arg2 = arg2 * fn_80068774((s8)e->unk14, (s8)e->unk15, e->unk16, 0);
    if (arg3 != NULL) {
        fn_8015D214(arg3);
    } else {
        fn_80015A30(sp30);
        fn_8015D214(sp30);
    }
    t = lbl_80385DD4 * e->unk8;
    if (e->unk8 > lbl_80387DE8) {
        t += lbl_80385DD8;
    }
    if (mode == 1) {
        s16 id = e->id;

        if (fn_80160E14(id, -1, (f32 *)sp10) != 0) {
            if (arg3 != NULL) {
                fn_80015884(sp20, sp10, arg3);
            } else {
                *(f32 *)(sp20 + 0) = *(f32 *)(sp10 + 0);
                *(f32 *)(sp20 + 4) = *(f32 *)(sp10 + 4);
                *(f32 *)(sp20 + 8) = *(f32 *)(sp10 + 8);
            }
            x = fn_80068C7C(sp20, 0, *(f32 *)(sp10 + 0xC), t);
            if (x >= lbl_80387DE8 && (x >= e->unkC || lbl_80385E6A != 0)) {
                if (e->flags & 8) {
                    fn_8016106C(id, 3);
                }
                f = unk_factor(x, t, e->unk10);
                if (arg2 * f > lbl_80387EE4) {
                    fn_801621B0(id);
                }
                return;
            }
        }
    }
    i = e->unk0;
    j = 0;
    for (; i <= e->unk2; j++, i++) {
        if (mode == 2) {
            if (fn_80160E14(j + e->id, -1, (f32 *)sp10) != 0) {
                if (arg3 != NULL) {
                    fn_80015884(sp20, sp10, arg3);
                } else {
                    *(f32 *)(sp20 + 0) = *(f32 *)(sp10 + 0);
                    *(f32 *)(sp20 + 4) = *(f32 *)(sp10 + 4);
                    *(f32 *)(sp20 + 8) = *(f32 *)(sp10 + 8);
                }
                x = fn_80068C7C(sp20, 0, *(f32 *)(sp10 + 0xC), t);
                if (x >= lbl_80387DE8 && x > e->unkC) {
                    if (e->flags & 8) {
                        fn_8016106C(j + e->id, 3);
                    }
                    f = unk_factor(x, t, e->unk10);
                    if (arg2 * f > lbl_80387EE4) {
                        fn_801621B0(j + e->id);
                    }
                    continue;
                }
            }
        }
        if (fn_80160E14(i, -1, (f32 *)sp10) != 0) {
            if (arg3 != NULL) {
                fn_80015884(sp20, sp10, arg3);
            } else {
                *(f32 *)(sp20 + 0) = *(f32 *)(sp10 + 0);
                *(f32 *)(sp20 + 4) = *(f32 *)(sp10 + 4);
                *(f32 *)(sp20 + 8) = *(f32 *)(sp10 + 8);
            }
            x = fn_80068C7C(sp20, 0, *(f32 *)(sp10 + 0xC), t);
            if (x >= lbl_80387DE8) {
                if (e->flags & 8) {
                    fn_8016106C(i, 3);
                }
                f = unk_factor(x, t, e->unk10);
                if (arg2 * f > lbl_80387EE4) {
                    if (!(e->flags & 1) && x < lbl_80385DDC && lbl_80385E68 != 0) {
                        fn_800A22B4(i);
                    } else {
                        fn_801621B0(i);
                    }
                }
            }
        }
    }
    if (!(e->flags & 0x10)) {
        fn_80177604();
        fn_801775E4();
    }
}
