#pragma no_register_save_helpers on
#pragma use_lmw_stmw off
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct { u8 msb : 1; u8 rest : 7; } Bits8;

extern u8 lbl_802B2900[];
extern u8 lbl_18_data_14[];
extern u8 *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_8002010C(u8 *, s32, s32);
extern s32 fn_80067D2C(s32, u8 *, s32, u8 *, s32);
extern void fn_8003D75C(void);
extern void fn_18_47A4(void);
extern void fn_18_47F0(void);
extern void fn_18_49B4(void);
extern void fn_18_49F0(u8 *, u8, u8, u8, s16, f32);
extern void fn_18_51D0(void);
extern void fn_18_5DA8(void);
extern void fn_18_5DF4(void);
extern void fn_18_5E3C(void);
extern f32 lbl_18_rodata_74;
extern f32 lbl_18_rodata_90;
extern f32 lbl_18_rodata_118;
extern f32 lbl_18_rodata_140;
extern f32 lbl_18_rodata_144;

#define SETUP(p, idx)                                                        \
    do {                                                                     \
        fn_8002010C((p), 4, 0);                                              \
        *(u32 *)((p) + 0x24) = (u32)fn_8003D75C;                             \
        *(u32 *)((p) + 0x2C) = (u32)fn_18_5DA8;                              \
        if ((idx) < 0x13) {                                                  \
            u8 *_e = lbl_18_data_14 + (idx) * 0x14;                          \
            s32 _v = *(s32 *)(_e + 0);                                       \
            if (_v >= 0) {                                                   \
                *(u32 *)((p) + 0xA8) = _v;                                   \
            } else {                                                         \
                *(u32 *)((p) + 0xA8) = 0;                                    \
                *(u32 *)((p) + 0x2C) = 0;                                    \
                *(u16 *)((p) + 6) &= ~1;                                     \
            }                                                                \
            *(f32 *)((p) + 0x80) = *(f32 *)(_e + 8);                         \
            *(f32 *)((p) + 0x84) = *(f32 *)(_e + 0xC);                       \
            *(f32 *)((p) + 0x88) = *(f32 *)(_e + 0x10);                      \
            *(u32 *)((p) + 0x98) = 0;                                        \
            *(u32 *)((p) + 0x94) = 0;                                        \
            *(u32 *)((p) + 0x90) = 0;                                        \
            ((Bits8 *)((p) + 0xB0))->msb = 1;                                \
            {                                                                \
                s32 _w = *(s32 *)(_e + 4);                                   \
                if (_w >= 0) {                                               \
                    if (_w == 0x20D) {                                       \
                        *(u16 *)((p) + 0xDC) =                               \
                            fn_80067D2C(_w, (p), 0, (p) + 0x40, 0x1002);      \
                    } else {                                                 \
                        *(u16 *)((p) + 0xDC) =                               \
                            fn_80067D2C(_w, (p), 0, (p) + 0x40, 0x19FF);      \
                        *(u16 *)((p) + 0xC8) |= 0x2000;                      \
                    }                                                        \
                    *(u32 *)((p) + 0x28) = (u32)fn_18_5E3C;                  \
                } else {                                                     \
                    *(s16 *)((p) + 0xDC) = -1;                               \
                }                                                            \
            }                                                                \
            *(u32 *)((p) + 0xC4) = (u32)fn_18_5DF4;                          \
            *(u8 *)((p) + 0xCC) = 0x11;                                      \
        }                                                                    \
    } while (0)

void fn_18_3E58(u8 *obj) {
    u8 *c;
    s32 i;

    obj = fn_8003D1D4(lbl_802B2900, obj, -1, 0x170);
    if (obj != 0) {
        SETUP(obj, 0);
    }
    if (obj != 0) {
        f32 z = lbl_18_rodata_74;
        *(f32 *)(obj + 0x100) = z;
        *(u8 *)(obj + 0x108) = 0;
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
        *(u32 *)(obj + 0x20) = (u32)fn_18_47F0;
        *(u32 *)(obj + 0x24) = (u32)fn_18_47A4;

        c = fn_8003D1D4(lbl_802B2900, obj, -1, 0x100);
        if (c != 0) {
            SETUP(c, 3);
        }
        c = fn_8003D1D4(lbl_802B2900, obj, -1, 0x100);
        if (c != 0) {
            SETUP(c, 5);
        }
        c = fn_8003D1D4(lbl_802B2900, obj, -1, 0x100);
        if (c != 0) {
            SETUP(c, 4);
        }
        if (c != 0) {
            *(u32 *)(c + 0x20) = (u32)fn_18_49B4;
        }

        for (i = 0; i < 6; i++) {
            c = 0;
            if (i + 0xD < 0x13) {
                c = fn_8003D1D4(lbl_802B2900, obj, -1, 0x110);
                if (c != 0) {
                    SETUP(c, i + 0xD);
                }
            }
            if (c != 0) {
                *(u32 *)(c + 0x90) = 0xE38;
                *(u32 *)(c + 0x100) = *(u32 *)(*(u8 **)(c + 0x10) + 0x10);
                *(u8 *)(c + 0x104) = (u8)i;
                *(u32 *)(c + 0x20) = (u32)fn_18_51D0;
            }
        }

        {
        u8 *parent = obj;
        for (i = 0; i < 8; i++) {
            c = fn_8003D1D4(lbl_802B2900, parent, -1, 0x120);
            if (c != 0) {
                SETUP(c, 0);
            }
            if (c != 0) {
                if (i == 0) {
                    fn_18_49F0(c, 9, (u8)i, 0, 0, lbl_18_rodata_74);
                } else {
                    f32 t = lbl_18_rodata_90 *
                            (lbl_18_rodata_140 * (f32)(i - 1));
                    *(s32 *)(c + 0x94) = (s32)(t / lbl_18_rodata_118);
                    fn_18_49F0(c, 10, (u8)i, 0, 0x2000,
                               lbl_18_rodata_144 * (f32)i);
                }
            }
        }
        }
    }
}
