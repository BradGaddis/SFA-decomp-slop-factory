#include "types.h"

extern M2C_UNK fn_8006F160(M2C_UNK);
extern f32 fn_8015EFD0(M2C_UNK);
extern f32 fn_8015F068(M2C_UNK);

extern s32 lbl_80385728;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A798;
extern f32 lbl_8038A79C;
extern const f32 lbl_8038A7A0;

u32 fn_8011F00C(u32 arg0) {
    volatile s32 sp8;
    f32 temp_f30;
    f32 temp_f31;
    s32 *var_r30;
    s32 var_r3;
    s32 var_r5;
    u32 var_r28;
    u8 *var_r29;
    u8 *var_r4;

    var_r29 = (unsigned char *) (M2C_FIELD(arg0, void **, 0xC0));
    M2C_FIELD(arg0, s32 *, 0xE8) =
        (s32) ((lbl_8038A798 * lbl_80385B08) + (f32) M2C_FIELD(arg0, s32 *, 0xE8));
    temp_f30 = fn_8015EFD0(M2C_FIELD(arg0, s32 *, 0xE8));
    temp_f31 = fn_8015F068(M2C_FIELD(arg0, s32 *, 0xE8));
    var_r30 = &lbl_80385728;
    for (var_r28 = 0U; var_r28 < 2U; var_r28++) {
        var_r3 = (s32) fn_8006F160(*var_r30);
        var_r4 = (u8 *) arg0;
        sp8 = var_r3 + 1;
        for (var_r5 = 0; var_r5 < sp8; var_r5++) {
            switch (*var_r30) {
            case 4:
                var_r3 = M2C_FIELD(var_r29, s32 *, 0x94);
                M2C_FIELD(var_r29, s32 *, 0x94) =
                    (s32) ((lbl_8038A79C * lbl_80385B08) + (f32) var_r3);
                M2C_FIELD(var_r29, f32 *, 0x80) =
                    (f32) ((M2C_FIELD(var_r4, f32 *, 0xD0) * temp_f30) -
                           (M2C_FIELD(var_r4, f32 *, 0xD8) * temp_f31));
                M2C_FIELD(var_r29, f32 *, 0x88) =
                    (f32) ((M2C_FIELD(var_r4, f32 *, 0xD0) * temp_f31) +
                           (M2C_FIELD(var_r4, f32 *, 0xD8) * temp_f30));
                break;
            case 5:
                var_r3 = M2C_FIELD(var_r29, s32 *, 0x90);
                M2C_FIELD(var_r29, s32 *, 0x90) =
                    (s32) ((lbl_8038A7A0 * lbl_80385B08) + (f32) var_r3);
                break;
            }
            var_r4 += 0xC;
            var_r29 += 0xC0;
        }
        var_r30 += 1;
    }
    return (u32) var_r3;
}
