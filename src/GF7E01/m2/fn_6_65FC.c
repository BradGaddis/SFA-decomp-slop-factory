typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern u8 lbl_802995E0[];
extern const f32 lbl_6_rodata_510;
extern const f32 lbl_6_rodata_514;
extern const f32 lbl_6_rodata_6C0;

extern u32 fn_8001C87C(u8 *);
extern void fn_800916E8(s32, s32, s32, s32, s32, f32, f32);
extern void fn_80091E9C(s32, s32, s32, s32, f32, f32);
extern void fn_8_4144(u32, s32, s32, s32);
extern void fn_8_4174(u32, s32, s32);

#define I(o, off) (*(s32 *)((u8 *)(o) + (off)))
#define B(o, off) (*(u8 *)((u8 *)(o) + (off)))
#define SB(o, off) (*(s8 *)((u8 *)(o) + (off)))

void fn_6_65FC(u8 *o, s32 flag)
{
    s32 v;
    s32 a;

    if (SB(o, 0x13f) == 0) {
        if (flag != 0) {
            a = SB(o, 0x13d);
            switch (SB(lbl_802995E0, 0x1a)) {
            default:
                v = 0;
                break;
            case 2:
                v = a * 0x7e - 0x3f;
                break;
            case 3:
                v = a * 0x3f - 0x3f;
                break;
            case 4:
                v = a * 0x2a - 0x3f;
                break;
            }
            fn_800916E8(a, 0xf1, v, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
        } else {
            fn_80091E9C(0xf1, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
        }
    } else if (fn_8001C87C(o + 0x1c0) == 0) {
        if (flag != 0) {
            a = SB(o, 0x13d);
            switch (SB(lbl_802995E0, 0x1a)) {
            default:
                v = 0;
                break;
            case 2:
                v = a * 0x7e - 0x3f;
                break;
            case 3:
                v = a * 0x3f - 0x3f;
                break;
            case 4:
                v = a * 0x2a - 0x3f;
                break;
            }
            fn_800916E8(a, 0xdf, v, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
        } else {
            fn_80091E9C(0xdf, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
        }
        if (*(u32 *)(o + 0x1d4) != 0 && *(u32 *)*(u32 *)(o + 0x1d4) != 0) {
            I(o, 0x98) = 2;
            fn_8_4144(*(u32 *)I(o, 0x1d4), 0,
                      *(s16 *)(*(u32 *)(I(o, 0x1d4) + 0x10) + I(o, 0x98) * 0x10) - 1, 0);
            fn_8_4174(*(u32 *)I(o, 0x1d4), 0, 0);
            I(o, 0x90) = *(s16 *)(*(u32 *)(I(o, 0x1d4) + 0x10) + I(o, 0x98) * 0x10) - 1;
            I(o, 0x88) = 0;
        }
        B(o, 0x13c) = 0x31;
    } else {
        if (flag != 0) {
            a = SB(o, 0x13d);
            switch (SB(lbl_802995E0, 0x1a)) {
            default:
                v = 0;
                break;
            case 2:
                v = a * 0x7e - 0x3f;
                break;
            case 3:
                v = a * 0x3f - 0x3f;
                break;
            case 4:
                v = a * 0x2a - 0x3f;
                break;
            }
            fn_800916E8(a, 0xf1, v, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
        } else {
            fn_80091E9C(0xf1, 0, 0, 0, lbl_6_rodata_510, lbl_6_rodata_514);
        }
        B(o, 0x149) = 1;
        *(f32 *)(o + 0x60) = lbl_6_rodata_6C0;
    }
}
