#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" void fn_80094B80(u32, s32, s32, f32);
extern "C" void fn_80094D18(u32, s32);

__declspec(section ".data") extern M2C_UNK lbl_8022C1E0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern "C" const f32 lbl_803882D4;
extern "C" const f32 lbl_803882D8;
extern "C" const f32 lbl_80388334;
extern "C" f32 lbl_80388338;
extern "C" const f32 lbl_8038833C;

extern "C" u32 fn_80081B04(u32 arg0, f32 farg0) {
    s32 v5;
    s32 d;
    s32 mode;
    u32 sub;
    u8 *g;
    f32 f1;
    u32 r;

    sub = M2C_FIELD(arg0, u32 *, 0x32C);
    v5 = M2C_FIELD(sub, s16 *, 6);
    if (v5 == 2) {
        d = (s8) M2C_FIELD(arg0, u8 *, 0x200) + 0x21;
        g = (u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC);
        mode = M2C_FIELD(g, s16 *, 8);
        if ((mode != 1) && (v5 != d)) {
            fn_80094B80(sub, d, v5, lbl_80388338);
            if (mode == 0) {
                fn_80094B80(arg0 + 0x330, d, v5, lbl_80388338);
            }
        }
        r = 2;
        M2C_FIELD(arg0, u8 *, 0x1FE) = 1;
        M2C_FIELD(arg0, u8 *, 0x1FF) = r;
        M2C_FIELD(arg0, u8 *, 0x367) = 0;
        return r;
    }
    if ((s8) M2C_FIELD(sub, u8 *, 0x20) != 0) {
        if ((s8) M2C_FIELD(arg0, u8 *, 0x1FC) != 0) {
            s32 n = 0x78;
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) {
                n = 0x3C;
            }
            M2C_FIELD(arg0, f32 *, 0x254) = (f32) n;
            M2C_FIELD(arg0, u8 *, 0x216) = 0;
            sub = M2C_FIELD(arg0, u32 *, 0x32C);
            g = (u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC);
            mode = M2C_FIELD(g, s16 *, 8);
            if ((mode != 1) && (M2C_FIELD(sub, s16 *, 6) != 0x1D)) {
                fn_80094D18(sub, 0x1D);
                if (mode == 0) {
                    fn_80094D18(arg0 + 0x330, 0x1D);
                }
            }
        } else {
            f1 = M2C_FIELD(arg0, f32 *, 0x260);
            if (f1 > lbl_803882D4) {
                if (f1 <= lbl_8038833C) {
                    s32 n = 0x78;
                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) {
                        n = 0x3C;
                    }
                    M2C_FIELD(arg0, f32 *, 0x254) = (f32) n;
                    M2C_FIELD(arg0, u8 *, 0x216) = 0;
                    sub = M2C_FIELD(arg0, u32 *, 0x32C);
                    g = (u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC);
                    mode = M2C_FIELD(g, s16 *, 8);
                    if ((mode != 1) && (M2C_FIELD(sub, s16 *, 6) != 0x1D)) {
                        fn_80094D18(sub, 0x1D);
                        if (mode == 0) {
                            fn_80094D18(arg0 + 0x330, 0x1D);
                        }
                    }
                    M2C_FIELD(arg0, u8 *, 0x1FE) = 1;
                    M2C_FIELD(arg0, u8 *, 0x1FF) = 2;
                    M2C_FIELD(arg0, u8 *, 0x367) = 0;
                    return 2;
                }
            }
            if (f1 <= lbl_803882D4) {
                M2C_FIELD(arg0, f32 *, 0x260) = lbl_803882D8;
            }
        }
    } else {
        if (M2C_FIELD(arg0, f32 *, 0x140) < (M2C_FIELD(arg0, f32 *, 0x184) - lbl_80388334)) {
            d = (s8) M2C_FIELD(arg0, u8 *, 0x200) + 0x21;
            g = (u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC);
            mode = M2C_FIELD(g, s16 *, 8);
            if ((mode != 1) && (v5 != d)) {
                fn_80094B80(sub, d, v5, lbl_80388338);
                if (mode == 0) {
                    fn_80094B80(arg0 + 0x330, d, v5, lbl_80388338);
                }
            }
            M2C_FIELD(arg0, u8 *, 0x1FE) = 1;
            M2C_FIELD(arg0, u8 *, 0x1FF) = 2;
            M2C_FIELD(arg0, u8 *, 0x367) = 0;
        }
    }
    return 2;
}
