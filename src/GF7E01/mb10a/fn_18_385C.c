typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

extern u8 lbl_802B2900[];
extern void *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern s16 fn_80067D2C(u32, void *, u32, void *, u32);
extern void fn_8003D75C(void);
extern void fn_18_5DA8(void);
extern void fn_18_5E3C(void);
extern void fn_18_5DF4(void);
extern void fn_18_3C94(void);
extern void fn_18_3C48(void);
extern void fn_18_49F0(void *, s32, u32, s32, s32, void *, f32, f32);

typedef struct {
    u8 high : 1;
    u8 low : 7;
} Bits80;

typedef struct {
    s32 a0;
    s32 a4;
    f32 a8;
    f32 ac;
    f32 b0;
} Data14;

extern Data14 lbl_18_data_14;
extern f32 lbl_18_rodata_74;
extern f32 lbl_18_rodata_90;
extern f32 lbl_18_rodata_B0;
extern f32 lbl_18_rodata_118;
extern f32 lbl_18_rodata_130;
extern f64 lbl_18_rodata_B8;

void fn_18_385C(void *arg0)
{
    u8 *obj;
    u8 *child;
    u8 *base;
    s32 i;
    Data14 *d;
    f32 f;
    f32 z;

    obj = (u8 *)fn_8003D1D4(lbl_802B2900, arg0, -1, 0x170);
    if (obj != 0) {
        fn_8002010C(obj, 4, 0);
        *(void **)(obj + 0x24) = (void *)fn_8003D75C;
        *(void **)(obj + 0x2C) = (void *)fn_18_5DA8;
        d = &lbl_18_data_14;
        if (d->a0 >= 0) {
            *(s32 *)(obj + 0xA8) = d->a0;
        } else {
            *(s32 *)(obj + 0xA8) = 0;
            *(void **)(obj + 0x2C) = 0;
            *(u16 *)(obj + 0x6) &= 0xFFFE;
        }
        *(f32 *)(obj + 0x80) = d->a8;
        *(f32 *)(obj + 0x84) = d->ac;
        *(f32 *)(obj + 0x88) = d->b0;
        *(s32 *)(obj + 0x98) = 0;
        *(s32 *)(obj + 0x94) = 0;
        *(s32 *)(obj + 0x90) = 0;
        ((Bits80 *)(obj + 0xB0))->high = 1;
        if (d->a4 >= 0) {
            if (d->a4 == 0x20D) {
                *(s16 *)(obj + 0xDC) = fn_80067D2C((u32)d->a4, obj, 0, obj + 0x40, 0x1002);
            } else {
                *(s16 *)(obj + 0xDC) = fn_80067D2C((u32)d->a4, obj, 0, obj + 0x40, 0x19FF);
                *(u16 *)(obj + 0xC8) |= 0x2000;
            }
            *(void **)(obj + 0x28) = (void *)fn_18_5E3C;
        } else {
            *(s16 *)(obj + 0xDC) = -1;
        }
        *(void **)(obj + 0xC4) = (void *)fn_18_5DF4;
        *(u8 *)(obj + 0xCC) = 0x11;
    }
    if (obj != 0) {
        void *tmp;
        z = lbl_18_rodata_74;
        *(f32 *)(obj + 0x100) = z;
        *(u8 *)(obj + 0x108) = 0;
        base = (u8 *)lbl_802B2900;
        i = 0;
        *(f32 *)(obj + 0x10C) = z;
        *(f32 *)(obj + 0x110) = z;
        *(f32 *)(obj + 0x114) = z;
        *(f32 *)(obj + 0x118) = z;
        *(f32 *)(obj + 0x11C) = z;
        *(f32 *)(obj + 0x120) = z;
        *(f32 *)(obj + 0x124) = z;
        *(f32 *)(obj + 0x128) = z;
        *(f32 *)(obj + 0x12C) = z;
        *(f32 *)(obj + 0x130) = z;
        *(f32 *)(obj + 0x134) = z;
        *(f32 *)(obj + 0x138) = z;
        *(f32 *)(obj + 0x13C) = z;
        *(f32 *)(obj + 0x140) = z;
        *(f32 *)(obj + 0x144) = z;
        *(f32 *)(obj + 0x148) = z;
        *(f32 *)(obj + 0x14C) = z;
        *(f32 *)(obj + 0x150) = z;
        *(f32 *)(obj + 0x154) = z;
        *(f32 *)(obj + 0x158) = z;
        *(f32 *)(obj + 0x15C) = z;
        *(f32 *)(obj + 0x160) = z;
        *(f32 *)(obj + 0x164) = z;
        *(f32 *)(obj + 0x168) = z;
        *(f32 *)(obj + 0x16C) = z;
        tmp = (void *)fn_18_3C94;
        *(void **)(obj + 0x20) = tmp;
        *(void **)(obj + 0x24) = (void *)fn_18_3C48;
        while (i < 6) {
            child = (u8 *)fn_8003D1D4(base, obj, -1, 0x120);
            if (child != 0) {
                fn_8002010C(child, 4, 0);
                *(void **)(child + 0x24) = (void *)fn_8003D75C;
                *(void **)(child + 0x2C) = (void *)fn_18_5DA8;
                d = &lbl_18_data_14;
                if (d->a0 >= 0) {
                    *(s32 *)(child + 0xA8) = d->a0;
                } else {
                    *(s32 *)(child + 0xA8) = 0;
                    *(void **)(child + 0x2C) = 0;
                    *(u16 *)(child + 0x6) &= 0xFFFE;
                }
                *(f32 *)(child + 0x80) = d->a8;
                *(f32 *)(child + 0x84) = d->ac;
                *(f32 *)(child + 0x88) = d->b0;
                *(s32 *)(child + 0x98) = 0;
                *(s32 *)(child + 0x94) = 0;
                *(s32 *)(child + 0x90) = 0;
                ((Bits80 *)(child + 0xB0))->high = 1;
                if (d->a4 >= 0) {
                    if (d->a4 == 0x20D) {
                        *(s16 *)(child + 0xDC) = fn_80067D2C((u32)d->a4, child, 0, child + 0x40, 0x1002);
                    } else {
                        *(s16 *)(child + 0xDC) = fn_80067D2C((u32)d->a4, child, 0, child + 0x40, 0x19FF);
                        *(u16 *)(child + 0xC8) |= 0x2000;
                    }
                    *(void **)(child + 0x28) = (void *)fn_18_5E3C;
                } else {
                    *(s16 *)(child + 0xDC) = -1;
                }
                *(void **)(child + 0xC4) = (void *)fn_18_5DF4;
                *(u8 *)(child + 0xCC) = 0x11;
            }
            if (child != 0) {
                f = lbl_18_rodata_90 * (lbl_18_rodata_B0 * (f32)i);
                *(s32 *)(child + 0x94) = (s32)(f / lbl_18_rodata_118);
                fn_18_49F0(child, 0xB, (u32)(u8)(i + 8), 1, 0, &lbl_18_rodata_90, lbl_18_rodata_130 * (f32)i, f);
            }
            i++;
        }
    }
}