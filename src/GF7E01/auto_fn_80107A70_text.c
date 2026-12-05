#include "types.h"

typedef struct { s32 a; s32 b; } Pair;

extern void fn_80107DA4();
extern void fn_80107DE4();
extern void *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_800FADE0(void *, s32, u32, f32, f32, f32, f32, f32);
extern s32 fn_800D35C0(s32);
extern void fn_800D335C(void *, void *, void *, s32, s32, s32, s32, s32, f32);
extern void fn_800D1DB8(void *, s32);
extern void fn_800D2D78(void *, void *);

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_8025EAB0;
extern s32 lbl_80386378;
extern const f32 lbl_80389F9C;
extern const f32 lbl_80389FA0;
extern const f32 lbl_80389FA4;
extern const f32 lbl_80389FA8;
extern const f32 lbl_80389FAC;
extern const f32 lbl_80389FB0;
extern const f32 lbl_80389FB4;
extern const f32 lbl_80389FB8;
extern f32 lbl_80389FBC;

u32 fn_80107A70(u8 *arg0) {
    Pair sp8;
    Pair sp10;
    Pair sp18;
    Pair sp20;
    f32 f27;
    f32 f26;
    f32 f25;
    f32 f24;
    f32 f29;
    f32 f28;
    f32 f31;
    f32 f30;
    s32 i;
    s32 j;
    u8 *p27;
    u8 *p28;
    u8 *p29;
    u8 *p26;
    u8 *obj;
    s32 tmp22;
    u32 ret;

    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) == 2) {
            f27 = lbl_80389FA4;
            f26 = lbl_80389FA8;
            f25 = lbl_80389FA0;
            f24 = lbl_80389F9C;
        } else {
            f27 = lbl_80389FA4;
            f26 = lbl_80389FAC;
            f25 = lbl_80389FA0;
            f24 = lbl_80389FB0;
        }
        p26 = (u8 *) &lbl_8025EAB0;
        p28 = arg0;
        p27 = arg0;
        i = 0;
        do {
            j = 0;
            p29 = p28;
            do {
                if ((s32) M2C_FIELD(p29, s32 *, 0x78) != 0) {
                    u8 *r4 = arg0 + (M2C_FIELD(p29, s32 *, 0x88) << 4);
                    f29 = M2C_FIELD(p27, f32 *, 0x38) + f27;
                    f28 = M2C_FIELD(p27, f32 *, 0x3C) + f26;
                    f31 = M2C_FIELD(r4, f32 *, 0x38) + f25;
                    f30 = M2C_FIELD(r4, f32 *, 0x3C) + f24;
                    obj = (u8 *) fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x400);
                    if (obj != NULL) {
                        M2C_FIELD(obj, void **, 0x20) = (void *) fn_80107DE4;
                        M2C_FIELD(obj, void **, 0x2C) = (void *) fn_80107DA4;
                        M2C_FIELD(obj, u16 *, 6) = (u16) (M2C_FIELD(obj, u16 *, 6) | 1);
                        M2C_FIELD(obj, f32 *, 0x160) = f31;
                        M2C_FIELD(obj, f32 *, 0x164) = f30;
                        M2C_FIELD(obj, f32 *, 0x168) = (f32) lbl_80389FB4;
                        M2C_FIELD(obj, f32 *, 0x170) = f29;
                        M2C_FIELD(obj, f32 *, 0x174) = f30;
                        M2C_FIELD(obj, f32 *, 0x178) = (f32) lbl_80389FB4;
                        M2C_FIELD(obj, f32 *, 0x180) = f29;
                        M2C_FIELD(obj, f32 *, 0x184) = f28;
                        M2C_FIELD(obj, f32 *, 0x188) = (f32) lbl_80389FB4;
                        M2C_FIELD(obj, s32 *, 0x14C) = i;
                        M2C_FIELD(obj, f32 *, 0x18C) = (f32) lbl_80389FB8;
                        M2C_FIELD(obj, s32 *, 0x190) = 0;
                        fn_800FADE0(obj + 0x40, 4, M2C_FIELD(p26, u32 *, 0), f31, f30, lbl_80389FB4, lbl_80389FBC, lbl_80389FBC);
                        fn_800FADE0(obj + 0x90, 4, M2C_FIELD(p26, u32 *, 0), f31, f30, lbl_80389FB4, lbl_80389FBC, lbl_80389FBC);
                        fn_800FADE0(obj + 0xE0, 4, M2C_FIELD(p26, u32 *, 0), f31, f30, lbl_80389FB4, lbl_80389FBC, lbl_80389FBC);
                        if ((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 5) != 7) {
                            tmp22 = fn_800D35C0(lbl_80386378);
                            sp8.a = 0;
                            sp8.b = -1;
                            fn_800D335C(&sp10, &sp8, obj, 0x1C1, 0, 0, 0, 1, lbl_80389FBC);
                            sp18 = sp8;
                            fn_800D1DB8(&sp18, 1);
                            sp20 = sp8;
                            fn_800D2D78(&sp20, obj + 0x40);
                            ret = (u32) fn_800D35C0(tmp22);
                        }
                    }
                    M2C_FIELD(p29, s32 *, 0x78) = 0;
                }
                j += 1;
                p29 += 4;
            } while (j < 4);
            i += 1;
            p27 += 0x10;
            p26 += 4;
            p28 += 0x20;
        } while (i < 4);
    }
    return ret;
}
