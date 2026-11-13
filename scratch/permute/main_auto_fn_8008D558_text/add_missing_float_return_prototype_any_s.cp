#include "types.h"
extern u32 fn_8008B494();

M2C_UNK fn_80014854(s32);                           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8022CBA0;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_803853D8;
extern u32 lbl_80385EEC;
extern const f32 lbl_80388508;
extern const f32 lbl_8038850C;

    extern M2C_UNK fn_8008B0E8;
    extern M2C_UNK fn_8008B0EC;
    extern M2C_UNK fn_8008B0F8;
extern M2C_UNK fn_8015EFD0(...);
extern M2C_UNK fn_800139B8(...);
extern M2C_UNK fn_8003D1D4(...);
u32 fn_8008D558(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, f32 farg0, f32 farg1) {
    M2C_UNK *var_r21;
    f32 temp_f1;
    s32 temp_r0;
    u32 temp_r3;
    u32 temp_r4;
    u32 temp_ret;
    void *temp_r3_2;
    void *temp_r4_2;
    void *var_r23;

    if ((u32) !lbl_80385EEC) {
        return 0U;
    }
    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, lbl_80385EEC, -1U, 0x400U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x13C;
        M2C_FIELD(temp_r3, s32 *, 0x1C) = (s32) *((u8 *)&lbl_8022CBA0 + ((arg1 * 4) & 0x3C));
        M2C_FIELD(temp_r3, s8 *, 4) = 0xA;
        /* add `extern f32 fn_800139B8(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_ret = fn_800139B8(temp_r3 + 0x60, (u32) &lbl_803853D8, 0U, 0U);
        temp_f1 = M2C_BITWISE(f32, temp_ret);
        temp_r4 = (u32) (u64) temp_ret;
        M2C_FIELD(temp_r3, s16 *, 0xEA) = (s16) arg1;
        M2C_FIELD(temp_r3, f32 *, 0xCC) = farg0;
        M2C_FIELD(temp_r3, f32 *, 0xD0) = farg1;
        var_r21 = &lbl_803853D8;
        M2C_FIELD(temp_r3, f32 *, 0xE4) = (f32) -M2C_BITWISE(f32, fn_8015EFD0(arg6, temp_r4, temp_f1));
        M2C_FIELD(temp_r3, s16 *, 0x128) = (s16) arg6;
        M2C_FIELD(temp_r3, f32 *, 0x5C) = (f32) lbl_80388508;
        M2C_FIELD(temp_r3, u8 *, 0x100) = 1U;
        M2C_FIELD(temp_r3, s16 *, 0xFE) = 0x7FF;
        M2C_FIELD(temp_r3, s16 *, 0xE8) = (s16) arg7;
        if (arg3 != 0) {
            var_r21 = (M2C_UNK *) arg3;
        }
        var_r23 = (u8 *)&lbl_8022CBA0 + 0x48;
        if (arg2 != 0) {
            var_r23 = (void *) arg2;
        }
        fn_800139B8(temp_r3 + 0x60, (u32) var_r21, 0U, (u32) var_r23);
        M2C_FIELD(temp_r3, f32 *, 0x104) = (f32) M2C_FIELD(var_r23, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0x108) = (f32) M2C_FIELD(var_r23, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x10C) = (f32) M2C_FIELD(var_r23, f32 *, 8);
        M2C_FIELD(temp_r3, s16 *, 0x11C) = (s16) M2C_FIELD(var_r21, s16 *, 0);
        M2C_FIELD(temp_r3, s16 *, 0x11E) = (s16) M2C_FIELD(var_r21, s16 *, 2);
        M2C_FIELD(temp_r3, s16 *, 0x120) = (s16) M2C_FIELD(var_r21, s16 *, 4);
        if (arg4 != 0) {
            M2C_FIELD(temp_r3, s32 *, 0x38) = (s32) M2C_FIELD(arg4, s32 *, 0);
            M2C_FIELD(temp_r3, s32 *, 0x3C) = (s32) M2C_FIELD(arg4, s32 *, 4);
            M2C_FIELD(temp_r3, s32 *, 0x40) = (s32) M2C_FIELD(arg4, s32 *, 8);
            M2C_FIELD(temp_r3, s32 *, 0x44) = (s32) M2C_FIELD(arg4, s32 *, 0xC);
            M2C_FIELD(temp_r3, s32 *, 0x48) = (s32) M2C_FIELD(arg4, s32 *, 0x10);
            M2C_FIELD(temp_r3, s32 *, 0x4C) = (s32) M2C_FIELD(arg4, s32 *, 0x14);
        } else {
            temp_r4_2 = (u8 *)&lbl_8022CBA0 + 0x54;
            M2C_FIELD(temp_r3, s32 *, 0x38) = (s32) M2C_FIELD(&lbl_8022CBA0, s32 *, 0x54);
            M2C_FIELD(temp_r3, s32 *, 0x3C) = (s32) M2C_FIELD(&lbl_8022CBA0, s32 *, 0x58);
            M2C_FIELD(temp_r3, s32 *, 0x40) = (s32) M2C_FIELD(&lbl_8022CBA0, s32 *, 0x5C);
            M2C_FIELD(temp_r3, s32 *, 0x44) = (s32) M2C_FIELD(temp_r4_2, s32 *, 0xC);
            M2C_FIELD(temp_r3, s32 *, 0x48) = (s32) M2C_FIELD(temp_r4_2, s32 *, 0x10);
            M2C_FIELD(temp_r3, s32 *, 0x4C) = (s32) M2C_FIELD(temp_r4_2, s32 *, 0x14);
        }
        if (arg5 != 0) {
            M2C_FIELD(temp_r3, f32 *, 0x50) = (f32) M2C_FIELD(arg5, f32 *, 0);
            M2C_FIELD(temp_r3, f32 *, 0x54) = (f32) M2C_FIELD(arg5, f32 *, 4);
            M2C_FIELD(temp_r3, f32 *, 0x58) = (f32) M2C_FIELD(arg5, f32 *, 8);
        } else {
            temp_r3_2 = (u8 *)&lbl_8022CBA0 + 0x6C;
            M2C_FIELD(temp_r3, f32 *, 0x50) = (f32) M2C_FIELD(&lbl_8022CBA0, f32 *, 0x6C);
            M2C_FIELD(temp_r3, f32 *, 0x54) = (f32) M2C_FIELD(temp_r3_2, f32 *, 4);
            M2C_FIELD(temp_r3, f32 *, 0x58) = (f32) M2C_FIELD(temp_r3_2, f32 *, 8);
        }
        fn_80014854(temp_r3 + 0x90);
        M2C_FIELD(temp_r3, f32 *, 0x110) = (f32) lbl_8038850C;
        M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) lbl_8038850C;
        M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) lbl_8038850C;
        M2C_FIELD(temp_r3, s16 *, 0x122) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x124) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x126) = 0;
        M2C_FIELD(temp_r3, f32 *, 0xF0) = (f32) lbl_8038850C;
        M2C_FIELD(temp_r3, f32 *, 0xF4) = (f32) lbl_8038850C;
        M2C_FIELD(temp_r3, f32 *, 0xF8) = (f32) lbl_8038850C;
        M2C_FIELD(temp_r3, s16 *, 0xFC) = 0;
        M2C_FIELD(temp_r3, u32 *, 0xC0) = arg0;
        M2C_FIELD(temp_r3, s32 *, 0xC4) = 0;
        M2C_FIELD(temp_r3, s32 *, 0xC8) = 0;
        M2C_FIELD(temp_r3, f32 *, 0xD4) = (f32) lbl_8038850C;
        M2C_FIELD(temp_r3, f32 *, 0xD8) = (f32) lbl_80388508;
        M2C_FIELD(temp_r3, f32 *, 0xDC) = (f32) lbl_8038850C;
        M2C_FIELD(temp_r3, f32 *, 0xE0) = (f32) lbl_80388508;
        M2C_FIELD(temp_r3, s16 *, 0xEC) = 0;
        M2C_FIELD(temp_r3, s16 *, 0xEE) = 0;
        M2C_FIELD(temp_r3, void (**)(), 0x20) = (void (*)()) ((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))((void (*)(...))(fn_8008B494)))))))));
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x24) = (unsigned int (*)(unsigned int)) (fn_8008B0F8);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, void (**)(void *), 0x2C) = (void (*)(void *)) (fn_8008B0EC);
        M2C_FIELD(temp_r3, void (**)(), 0x28) = (void (*)()) (fn_8008B0E8);
        M2C_FIELD(temp_r3, s8 *, 0x101) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x12A) = 0;
        if ((s8) M2C_FIELD(temp_r3, u8 *, 0x100) != 0) {
            ((s32)0);
            if (M2C_FIELD(temp_r3, f32 *, 0xCC) == lbl_8038850C) {
                temp_r0 = M2C_FIELD(temp_r3, s16 *, 0xEA);
                if (temp_r0 != 5) {
                    if ((temp_r0 < 5) != 0) {
                        if (temp_r0 != 2) {
                            if ((temp_r0 < 2) && (temp_r0 < 0)) {

                            } else {
                                M2C_FIELD(lbl_80385EEC, u32 *, 0x38) = temp_r3;
                                M2C_FIELD(lbl_80385EEC, s16 *, 0x40) = (s16) M2C_FIELD(temp_r3, s32 *, 0);
                            }
                        }
                    } else if (temp_r0 < 8) {
                        M2C_FIELD(lbl_80385EEC, u32 *, 0x3C) = temp_r3;
                        M2C_FIELD(lbl_80385EEC, s16 *, 0x42) = (s16) M2C_FIELD(temp_r3, s32 *, 0);
                    }
                }
            }
        }
    }
    return temp_r3;
}
