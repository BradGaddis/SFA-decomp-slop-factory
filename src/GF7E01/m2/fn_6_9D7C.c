typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned long long u64;
typedef signed long long s64;
typedef float f32;

extern u8 lbl_802995E0[];
extern u8 lbl_6_data_6A0[];
extern const f32 lbl_6_rodata_510;
extern const f32 lbl_6_rodata_514;

extern s64 OSGetTime(void);
extern void fn_8015F450(u32);
extern s32 fn_8015F430(void);
extern s32 fn_801F6038(s32);
extern void fn_80091E9C(s32, s32, s32, s32, f32, f32);

#define I(o, off) (*(s32 *)((u8 *)(o) + (off)))
#define B(o, off) (*(u8 *)((u8 *)(o) + (off)))

s32 fn_6_9D7C(u8 *o)
{
    s32 v;
    s32 d;
    s32 old;
    s32 lim;

    if (*(u32 *)(o + 0x7c) != 0) {
        I(o, 0x7c) = 0;
        I(o, 0x9c) = 0;
        I(o, 0xa4) = *(s8 *)(lbl_802995E0 + 4);
        fn_8015F450((u32)OSGetTime());
        do {
            v = *(s32 *)(lbl_6_data_6A0 + (fn_8015F430() % 2) * 4);
            { s32 k = (fn_8015F430() % 16) + 5; I(o, 0xa0) = k * v; }
        } while (I(o, 0xa4) == (*(s8 *)(lbl_802995E0 + 4) + I(o, 0xa0) + 0x10) % 16);
    }
    d = fn_801F6038(I(o, 0xa0));
    lim = I(o, 0x9c) * 0x14;
    old = I(o, 0xa8);
    I(o, 0xa8) = old + 1;
    if (old >= lim / d) {
        I(o, 0xa8) = 0;
        fn_80091E9C(0xe0, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
        I(o, 0x9c) = I(o, 0x9c) + 1;
        v = I(o, 0xa0);
        I(o, 0x104) = v > 0 ? 1 : v < 0 ? -1 : 0;
        if (I(o, 0x9c) >= fn_801F6038(I(o, 0xa0)))
            return 1;
    }
    return 0;
}
