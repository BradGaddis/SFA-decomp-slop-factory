#pragma ppc_unroll_factor_limit 1
#include "types.h"

s32 *fn_12_3F10(u32);                               /* extern */
s32 *fn_12_4328(u32, s32);                          /* extern */
s32 *fn_12_4970(u32, s32, s8, f64);                 /* extern */
extern void fn_12_38D4();
extern void fn_12_38D8();
extern void fn_12_3924();
extern void fn_12_3DC8();
__declspec(section ".data") extern const f32 lbl_12_rodata_240;
__declspec(section ".data") extern const f32 lbl_12_rodata_254;
__declspec(section ".data") extern const f32 lbl_12_rodata_25C;
__declspec(section ".data") extern f64 lbl_12_rodata_2C0;
extern M2C_UNK lbl_802B2900;

    extern M2C_UNK fn_801239BC;
u32 fn_12_3694(s32 arg0, u32 arg1) {
    u16 s0;
    f64 var_f1;
    s32 *temp_r3_2;
    s32 *temp_r3_3;
    s32 *temp_r3_4;
    s32 *temp_ret_2;
    s32 var_r27;
    u32 var_r30;
    s32 var_r28_2;
    s8 var_r4;
    u32 temp_r3;
    u32 temp_ret;
    s32 var_r28;
    void *temp_r4;
    u8 *var_r27_2;
    u32 b0;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x310);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
        M2C_FIELD(temp_r3, s16 *, 0xC8) = 0xC100;
        M2C_FIELD(temp_r3, u32 (**)(void *, void *, void *), 0xC4) = (unsigned int (*)(void *, void *, void *)) (fn_801239BC);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_12_3924);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x24) = (int *) (&fn_12_38D8);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_12_3DC8);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_12_38D4);
        if (fn_80123238(temp_r3, arg1) != 0) {
            M2C_FIELD(temp_r3, u16 *, 0x100) = (u16) (M2C_FIELD(temp_r3, u16 *, 0x100) | 0x1000);
            M2C_FIELD(temp_r3, f32 *, 0x184) = (f32) lbl_12_rodata_240;
            M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x16B2;
            M2C_FIELD(temp_r3, f32 *, 0xF0) = (f32) lbl_12_rodata_254;
            fn_8001F4C0((void *) temp_r3, 0x640);
            M2C_FIELD(temp_r3, s16 *, 0xE4) = 4;
            var_f1 = lbl_12_rodata_2C0;
            var_r30 = temp_r3;
            var_r28 = 0;
            var_r27 = 0;
            M2C_FIELD(temp_r3, f32 *, 0x180) = (f32) (lbl_12_rodata_25C * (f32) M2C_FIELD(arg1, u8 *, 0x33));
            M2C_FIELD(temp_r3, u8 *, 0x1F1) = (u8) ((M2C_FIELD(arg1, u8 *, 0x31) & 0xF) == 0xF);
            do {
                if (var_r28 != 0) {
                    var_r4 = 0;
                } else {
                    var_r4 = (s8) M2C_FIELD(temp_r3, u8 *, 0x1F1);
                }
                temp_ret_2 = fn_12_4970(temp_r3, 4 & ((s32) (-var_r28 | var_r28) >> 0x1F), var_r4, var_f1);
                var_f1 = (*( f64 *)(void *)&(temp_ret_2));
                M2C_FIELD(var_r30, s32 **, 0x2B0) = temp_ret_2;
                temp_r3_2 = M2C_FIELD(var_r30, s32 **, 0x2B0);
                if (temp_r3_2 != NULL) {
                    M2C_FIELD(var_r30, s32 *, 0x2B4) = (s32) *temp_r3_2;
                }
                var_r28 += 1;
                var_r27 += 1;
                var_r30 += 8;
            } while (var_r28 < 2);
            temp_r4 = (void *) (temp_r3 + (var_r27 * 8));
            M2C_FIELD(temp_r4, s32 **, 0x2B0) = fn_12_3F10(temp_r3);
            temp_r3_3 = M2C_FIELD(temp_r4, s32 **, 0x2B0);
            if (temp_r3_3 != NULL) {
                M2C_FIELD(temp_r4, s32 *, 0x2B4) = (s32) *temp_r3_3;
            }
            var_r28_2 = 0;
            var_r27_2 = (unsigned char *) (temp_r3 + ((var_r27 + 1) * 8));
            do {
                M2C_FIELD(var_r27_2, s32 **, 0x2B0) = fn_12_4328(temp_r3, 4 & ((s32) (-var_r28_2 | var_r28_2) >> 0x1F));
                temp_r3_4 = M2C_FIELD(var_r27_2, s32 **, 0x2B0);
                if (temp_r3_4 != NULL) {
                    M2C_FIELD(var_r27_2, s32 *, 0x2B4) = (s32) *temp_r3_4;
                }
                var_r28_2 += 1;
                var_r27_2 += 8;
            } while (var_r28_2 < 2);
        } else {
            fn_8003CFD0((u32) &lbl_802B2900, temp_r3);
        }
    }
    return temp_r3;
}
