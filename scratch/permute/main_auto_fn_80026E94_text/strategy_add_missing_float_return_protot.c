#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80223A50;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_803870B8;
extern const f32 lbl_803870BC;
extern const f64 lbl_803870C0;
extern const f32 lbl_803870C8;
extern const f32 lbl_803870E8;
extern const f32 lbl_803870EC;

    extern M2C_UNK fn_800269D0;
    extern M2C_UNK fn_800267A4;
u32 fn_80026E94(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    f32 temp_f31;
    s16 temp_r0;
    s16 temp_r3_3;
    s16 temp_r3_4;
    s16 temp_r4;
    s32 temp_r29;
    u32 temp_r3;
    u8 var_r27;
    u32 var_r30;
    u32 temp_ret;
    void *temp_r26;
    void *temp_r31;
    void *temp_r3_2;

    if ((arg4 < 0) || ((s32) arg4 >= 0xA8)) {
        return M2C_BITWISE(u32, lbl_803870B8);
    }
    temp_r29 = arg4 * 0x28;
    temp_f31 = (f32) M2C_FIELD(((u8 *)&lbl_802A3050 + temp_r29), s16 *, 0x20) / lbl_803870E8;
    if ((arg1 != 0) && (M2C_FIELD(arg1, u8 *, 5) & 8)) {
        var_r27 = M2C_FIELD(arg1, u8 *, 0xE6);
    } else if ((arg1 != 0) && (M2C_FIELD(arg1, u8 *, 5) & 0x20)) {
        var_r27 = 5;
    } else {
        var_r27 = 4;
    }
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x400);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        temp_r26 = (u8 *)&lbl_802A3050 + temp_r29;
        fn_8002010C(temp_r3, 1U, M2C_BITWISE(f32, temp_ret), ((s32)0));
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_800267A4);
        M2C_FIELD(temp_r3, s32 *, 0x24) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x2C) = 0;
        if (((s32) arg4 == 0x17) || ((s32) arg4 == 0x20)) {
            M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_800269D0);
            M2C_FIELD(temp_r3, f32 *, 0x150) = (f32) lbl_803870EC;
            if ((u16) var_r27 < 4U) {
                M2C_FIELD(((u8 *)&lbl_802A2B60 + ((u16) var_r27 * 0x48)), s8 *, 0xD) = 1;
            }
        }
        var_r30 = arg4;
        if (((s32) arg4 < 0) || ((s32) arg4 >= 0xA8)) {
            var_r30 = 0;
        }
        temp_r31 = (u8 *)&lbl_802A3050 + (var_r30 * 0x28);
        fn_8015E8DC(temp_r3 + 0xC0, (void *) arg3, ((s32)0));
        temp_r3_2 = (void *) (temp_r3 + 0xC0);
        fn_8015E874(temp_r3_2, temp_r3_2, (void *) arg2);
        M2C_FIELD(temp_r3, u32 *, 0x134) = var_r30;
        fn_8015E904(temp_r3 + 0xD0, (void *) arg3);
        M2C_FIELD(temp_r3, f32 *, 0xDC) = (f32) ((f32) M2C_FIELD(temp_r31, s16 *, 0) / lbl_803870BC);
        M2C_FIELD(temp_r3, f32 *, 0xE0) = (f32) ((f32) M2C_FIELD(temp_r31, s16 *, 2) / M2C_FIELD(temp_r3, f32 *, 0xDC));
        M2C_FIELD(temp_r3, s16 *, 0x138) = (s16) var_r27;
        M2C_FIELD(temp_r3, u32 *, 0xE4) = arg1;
        M2C_FIELD(temp_r3, s16 *, 0x10C) = (s16) var_r30;
        M2C_FIELD(temp_r3, u8 *, 0x10E) = var_r27;
        M2C_FIELD(temp_r3, s8 *, 0x104) = 3;
        M2C_FIELD(temp_r3, f32 *, 0x100) = (f32) ((f32) M2C_FIELD(temp_r31, s16 *, 0xC) / lbl_803870E8);
        temp_r0 = M2C_FIELD(temp_r31, s16 *, 0x1A);
        M2C_FIELD(temp_r3, s32 *, 0x108) = (s32) (~(temp_r0 | temp_r0) & 0x7F0);
        if ((u16) var_r27 < 4U) {
            M2C_FIELD(temp_r3, s32 *, 0x108) = (s32) (M2C_FIELD(temp_r3, s32 *, 0x108) & ~(1 << (u16) var_r27));
        } else if ((u16) var_r27 == 5) {
            M2C_FIELD(temp_r3, s32 *, 0x108) = (s32) (M2C_FIELD(temp_r3, s32 *, 0x108) & 0xFFFFFEFF);
        }
        M2C_FIELD(temp_r3, f32 *, 0x148) = (f32) ((f32) M2C_FIELD(temp_r26, s16 *, 4) / ((f32) M2C_FIELD(temp_r26, s16 *, 0) / lbl_803870BC));
        M2C_FIELD(temp_r3, f32 *, 0x14C) = (f32) M2C_FIELD(((u8 *)&lbl_802A3050 + temp_r29), f32 *, 8);
        M2C_FIELD(temp_r3, u32 *, 0x140) = arg5;
        if (arg5 != 0) {
            M2C_FIELD(temp_r3, u8 ***, 0x144) = (unsigned char **) ((s32) M2C_FIELD(arg5, M2C_UNK *, 0));
        }
        if (var_r27 < 4U) {
            if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) && (var_r27 != 0)) {
                temp_r3_3 = *((u8 *)&lbl_80223A50 + (M2C_FIELD(((u8 *)&lbl_802A3050 + (arg4 * 0x28)), s16 *, 0x1C) * 2));
                if ((temp_r3_3 > 0) && (temp_r3_3 < 0x115)) {
                    fn_800911D4((u32) temp_r3_3, temp_r3 + 0x80, 0U, temp_r3, ((s32)0), ((s32)0), ((s32)0), lbl_803870C8, lbl_803870B8);
                }
            } else {
                temp_r4 = *((u8 *)&lbl_80223A50 + (M2C_FIELD(((u8 *)&lbl_802A3050 + (arg4 * 0x28)), s16 *, 0x1C) * 2));
                if ((temp_r4 > 0) && (temp_r4 < 0x115)) {
                    fn_80091A44((u32) var_r27, (u32) temp_r4, 0U, 0U, temp_r3, lbl_803870C8, lbl_803870B8, (f32) lbl_803870C0, ((s32)0));
                }
            }
        } else {
            temp_r3_4 = *((u8 *)&lbl_80223A50 + (M2C_FIELD(((u8 *)&lbl_802A3050 + (arg4 * 0x28)), s16 *, 0x1C) * 2));
            if ((temp_r3_4 > 0) && (temp_r3_4 < 0x115)) {
                fn_800911D4((u32) temp_r3_4, temp_r3 + 0x80, 0U, temp_r3, ((s32)0), ((s32)0), ((s32)0), lbl_803870C8, lbl_803870B8);
            }
        }
        if ((u16) var_r27 < 4U) {
            fn_8012632C((s32) (u16) var_r27, 0);
        }
        fn_800D12C0((s32) temp_r3, (s32) arg4, temp_r3 + 0x40, 0, 1);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, s32 *, 0x34) = (s32) (M2C_FIELD(temp_r3, s32 *, 0x34) + 1);
    }
    return M2C_BITWISE(u32, temp_f31);
}
