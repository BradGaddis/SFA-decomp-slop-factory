#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022B830;
__declspec(section ".data") extern M2C_UNK lbl_802BD1A0;
extern void *__restrict lbl_80385DD0;
extern s32 lbl_80385EAC;
extern const f32 lbl_803880A0;

u32 fn_800746BC(f32 farg0, f32 farg1, f32 farg2) {
    M2C_UNK *var_r29;
    f32 temp_f0;
    s32 var_r30;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f31;
    f32 var_f1;
    s16 temp_r26;
    s32 var_r27;
    f32 temp_f0_2;
    u32 temp_ret;
    u32 temp_ret_2;
    void *__restrict temp_r28;
    void *__restrict var_r4;
    u8 *var_r3;

    var_f1 = farg0;
    var_r3 = lbl_80385DD0;
    temp_f31 = var_f1;
    if (var_r3 != NULL) {
        var_r4 = M2C_FIELD(var_r3, void **, 0x1C);
        var_r29 = &lbl_802BD1A0;
        var_r27 = 0;
        temp_r26 = M2C_FIELD(var_r4, s16 *, 0x16);
        var_r30 = 0;
        do {
            var_r3 = (u8 *)&lbl_8022B830 + (lbl_80385EAC * 0x10);
            temp_r28 = (void *)(*(var_r3 + var_r30));
            if (temp_r28 != NULL) {
                temp_ret = fn_8015F068((u32) temp_r26, (u32) var_r4, var_f1);
                temp_f1 = M2C_BITWISE(f32, temp_ret);
                /* add `extern f32 fn_8015EFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_ret_2 = fn_8015EFD0((u32) temp_r26, (u32) (u64) temp_ret, temp_f1);
                var_r3 = (unsigned char *)(temp_ret_2);
                var_r4 = (void *) (u32) (u64) temp_ret_2;
                M2C_FIELD(var_r29, f32 *, 0) = (f32) ((temp_f31 * (M2C_FIELD(temp_r28, f32 *, 0x28) * temp_f1)) + M2C_FIELD(var_r29, f32 *, 0));
                M2C_FIELD(var_r29, f32 *, 8) = (f32) ((temp_f31 * (M2C_FIELD(temp_r28, f32 *, 0x28) * M2C_BITWISE(f32, temp_ret_2))) + M2C_FIELD(var_r29, f32 *, 8));
                temp_f1_2 = M2C_FIELD(var_r29, f32 *, 0);
                if (temp_f1_2 < lbl_803880A0) {
                    M2C_FIELD(var_r29, f32 *, 0) = (f32) (temp_f1_2 + M2C_FIELD(temp_r28, f32 *, 0));
                } else {
                    temp_f0 = M2C_FIELD(temp_r28, f32 *, 0);
                    if (temp_f1_2 > temp_f0) {
                        M2C_FIELD(var_r29, f32 *, 0) = (f32) (temp_f1_2 - temp_f0);
                    }
                }
                var_f1 = M2C_FIELD(var_r29, f32 *, 8);
                if (var_f1 < lbl_803880A0) {
                    M2C_FIELD(var_r29, f32 *, 8) = (f32) (var_f1 + M2C_FIELD(temp_r28, f32 *, 8));
                } else {
                    temp_f0_2 = M2C_FIELD(temp_r28, f32 *, 8);
                    if (var_f1 > temp_f0_2) {
                        M2C_FIELD(var_r29, f32 *, 8) = (f32) (var_f1 - temp_f0_2);
                    }
                }
            }
            var_r27 += 1;
            var_r29 += 0xC;
            var_r30 += 4;
        } while (var_r27 < 4);
    }
    return (u32) var_r3;
}
