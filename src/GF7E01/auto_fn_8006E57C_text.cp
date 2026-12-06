#include "types.h"

extern "C" {
extern u8 *lbl_80385DD0;
extern f32 lbl_80385DEC;
extern s32 lbl_80385DE4;

extern const f32 lbl_80387DE8;
extern const f32 lbl_80387DEC;
extern const f32 lbl_80387DF0;
extern const f32 lbl_80387E14;
extern const f32 lbl_80387E18;
extern const f32 lbl_80387F58;
extern const f32 lbl_80387F6C;

extern f64 __fabs(f64);

extern u32 fn_80160E14(s32, s32, f32 *);
extern void fn_8016106C(s32, s32);
extern void fn_80162610(s32);
extern void fn_80014854(void *);
extern s32 fn_80068ABC(void *, s32, f32, f32);
extern f32 fn_8015F068(s32);
extern f32 fn_8015EFD0(s32);
extern f32 fn_80070C78(f32 *, f32, f32);
extern void fn_80016D70(s32, void *, f32);
}

#define F(i) (*(f32 *)((u8 *)buf + (i)))

#pragma global_optimizer off

extern "C" void fn_8006E57C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4,
                            s32 arg5, f32 farg0) {
    u8 buf[0x50] __attribute__((aligned(16)));
    u8 *p;
    u8 *ent;
    s32 unit;
    f32 scale;
    s32 i, j, aoff, boff;

    if (lbl_80385DD0 == 0) {
        return;
    }
    p = *(u8 **)(lbl_80385DD0 + 8) + arg0 * 0x30;
    ent = *(u8 **)(p + 0x14);
    if (ent == 0) {
        return;
    }
    if (arg2 >= 0) {
        f32 v = *(f32 *)((u8 *)&lbl_80385DEC + arg1 * 4);
        arg2 = v > lbl_80387DEC ? arg2 : arg3;
        scale = (f32)__fabs(v);
        unit = arg2;
    } else {
        unit = *(s16 *)(p + 0);
        scale = lbl_80387DE8;
    }
    if (fn_80160E14(unit, -1, &F(0x0)) == 0) {
        return;
    }
    if (arg5 != 0) {
        fn_8016106C(unit, 3);
    }
    fn_80162610(arg4);
    fn_80014854(&F(0x1C));
    i = 0;
    aoff = 0;
    boff = 0;
    while (i < *(s16 *)(p + 0x12)) {
        s32 n;
        if (*(u8 **)(p + 0x20) != 0) {
            n = *(s16 *)(*(u8 **)(p + 0x20) + boff);
        } else {
            n = *(s16 *)(p + 0x12);
        }
        if (*(u8 **)(p + 0x1C) != 0 &&
            fn_80068ABC(*(u8 **)(p + 0x1C) + aoff, 0, *(f32 *)(p + 0x24), F(0xC)) == 0) {
            i += n;
            aoff += 0x10;
            boff += 2;
            ent += n * 0xC;
            continue;
        }
        {
            f32 c1 = lbl_80387F58;
            f32 c2 = lbl_80387F6C;
            f32 half = lbl_80387DF0;
            f32 zero = lbl_80387DEC;

            for (j = 0; j < n; ) {
                s32 h;
                F(0x40) = *(f32 *)(ent + 0);
                F(0x44) = *(f32 *)(ent + 4);
                F(0x48) = *(f32 *)(ent + 8);
                h = (s32)(c1 * F(0x40) - c2 * F(0x48));
                F(0x40) = farg0 * fn_8015F068(h + (lbl_80385DE4 >> 3)) + F(0x40);
                F(0x44) = farg0 * (half * fn_8015F068(h + (lbl_80385DE4 >> 1))) + F(0x44);
                F(0x48) = farg0 * fn_8015EFD0(h + (lbl_80385DE4 >> 4)) + F(0x48);
                F(0x10) = F(0x0) + *(f32 *)(ent + 0);
                F(0x14) = F(0x4) + *(f32 *)(ent + 4);
                F(0x18) = F(0x8) + *(f32 *)(ent + 8);
                {
                    f32 ret = fn_80070C78(&F(0x10), F(0xC), *(f32 *)(p + 0x24));
                    if (ret < zero) {
                        f32 t;
                        if (ret < zero) {
                            t = zero;
                        } else if (ret >= lbl_80387DE8) {
                            t = zero;
                        } else if (ret >= lbl_80387E14) {
                            t = lbl_80387DE8;
                        } else {
                            t = lbl_80387E18 * (lbl_80387DE8 - ret);
                        }
                        fn_80016D70(unit, &F(0x1C), t * scale);
                    }
                }
                ent += 0xC;
                i++;
                j++;
            }
        }
        aoff += 0x10;
        boff += 2;
    }
}
