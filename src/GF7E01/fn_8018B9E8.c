#include "types.h"

M2C_UNK fn_8018EE74();                              /* extern */
extern void fn_8018CE8C(const char *, ...);
__declspec(section ".data") extern M2C_UNK lbl_802FD048;
extern const char lbl_80215F20[];
extern f64 lbl_80301848[128];
extern M2C_UNK lbl_80301C48;
extern M2C_UNK (*lbl_80386B08)();
extern const f32 lbl_8038AFCC;
extern const f32 lbl_8038AFD8;
extern const f32 lbl_8038AFDC;
extern f32 lbl_8038AFE0;
extern f32 lbl_8038AFE4;

void fn_8018B9E8(void) {
    register u8 *var_r31;
    register u8 *var_r30;
    s32 var_r29;
    u8 *var_r28;
    s32 var_r27;
    s32 var_r26;
    f32 temp_f2;
    f32 temp_f2_2;
    s16 var_r4;
    s32 temp_r0_2;
    u8 temp_r0;
    void *temp_r3;
    void *temp_r3_2;
    u8 *var_r3;
    u8 *temp_r5;

    var_r31 = (u8 *)lbl_80301848;
    var_r29 = 0;
    var_r30 = (u8 *)lbl_802FD048;
    do {
        temp_r3 = *(void **)var_r31;
        if (temp_r3 == NULL) {
            goto block_26;
        }
        M2C_FIELD(var_r30, f32 *, 0x20) = (f32) ((M2C_FIELD(var_r30, f32 *, 0x1C) * M2C_FIELD(var_r30, f32 *, 4)) + M2C_FIELD(var_r30, f32 *, 0x20));
        temp_r0 = M2C_FIELD(var_r30, u8 *, 0);
        switch ((s32) temp_r0) {
        case 0:
            fn_801488D8(temp_r3, 1);
            M2C_FIELD(var_r30, u8 *, 0) = 1U;
            goto block_26;
        case 1:
            if (M2C_FIELD(var_r30, f32 *, 0x20) >= lbl_8038AFD8) {
                M2C_FIELD(var_r30, u8 *, 0) = 2U;
                M2C_FIELD(var_r30, f32 *, 0x1C) = (f32) M2C_FIELD(var_r30, f32 *, 0xC);
            }
            break;
        case 2:
            if (M2C_FIELD(var_r30, f32 *, 0x20) <= (f32) M2C_FIELD(var_r30, s32 *, 0x18)) {
                M2C_FIELD(var_r30, u8 *, 0) = 3U;
                M2C_FIELD(var_r30, f32 *, 0x1C) = (f32) M2C_FIELD(var_r30, f32 *, 0x10);
            }
            break;
        case 3:
            temp_f2 = M2C_FIELD(var_r30, f32 *, 0x20);
            if ((temp_f2 < lbl_8038AFDC) || (temp_f2 > (f32) M2C_FIELD(var_r30, s32 *, 0x18))) {
                temp_f2 = lbl_8038AFE0;
                M2C_FIELD(var_r30, f32 *, 0x1C) = temp_f2;
                M2C_FIELD(var_r30, u8 *, 0) = 5U;
                M2C_FIELD(var_r30, f32 *, 0x20) = temp_f2;
            }
            break;
        case 4:
            temp_f2_2 = M2C_FIELD(var_r30, f32 *, 0x20);
            if ((temp_f2_2 < lbl_8038AFDC) || (temp_f2_2 > (f32) M2C_FIELD(var_r30, s32 *, 0x18))) {
                temp_f2_2 = lbl_8038AFE0;
                M2C_FIELD(var_r30, f32 *, 0x1C) = temp_f2_2;
                M2C_FIELD(var_r30, u8 *, 0) = 5U;
                M2C_FIELD(var_r30, f32 *, 0x20) = temp_f2_2;
            }
            break;
        }
        var_r4 = (s16) (((M2C_FIELD(var_r30, f32 *, 0x20) * M2C_FIELD(var_r30, f32 *, 0x3C)) / lbl_8038AFE4) - lbl_8038AFCC);
        if (var_r4 > 0) {
            var_r4 = 0;
        }
        if (var_r4 < -0x388) {
            var_r4 = -0x388;
        }
        fn_80192BF0(*(void **)var_r31, (s32) var_r4);
block_26:
        temp_r3_2 = *(void **)var_r31;
        if ((temp_r3_2 != NULL) && ((u8) M2C_FIELD(var_r30, u8 *, 0) != 5) && ((u16) M2C_FIELD(temp_r3_2, u16 *, 0x146) == 0)) {
            M2C_FIELD(var_r30, u8 *, 0) = 4U;
            M2C_FIELD(var_r30, f32 *, 0x1C) = (f32) M2C_FIELD(var_r30, f32 *, 0x14);
        }
        if ((*(void **)var_r31 != NULL) && ((u8) M2C_FIELD(var_r30, u8 *, 0) == 5)) {
  var_r28 = (u8 *)&lbl_80301C48;
             var_r27 = 0;
            do {
                temp_r0_2 = M2C_FIELD(var_r28, s32 *, 0);
                var_r3 = var_r28;
                for (var_r26 = 0; var_r26 < temp_r0_2; var_r26++) {
                    if (var_r29 == (s32) M2C_FIELD(var_r3, s32 *, 8)) {
                        fn_8018CE8C(lbl_80215F20, var_r29, var_r26);
                        temp_r5 = var_r28 + (var_r26 * 4);
                        M2C_FIELD(var_r28, s32 *, 4) = (s32) (M2C_FIELD(var_r28, s32 *, 4) - 1);
                        M2C_FIELD(temp_r5, s32 *, 8) = -1;
                        M2C_FIELD(temp_r5, s32 *, 0xF8) = -1;
                        fn_8018BDE8(var_r29);
                        break;
                    }
                    var_r3 += 4;
                }
                var_r27 += 1;
                var_r28 += 0x1E8;
            } while (var_r27 < 0x20);
        }
        var_r29 += 1;
        var_r31 += 4;
        var_r30 += 0x48;
    } while (var_r29 < 0x100);
    fn_8018EE74();
    if (((M2C_UNK (*)()) lbl_80386B08) != NULL) {
        lbl_80386B08();
    }
    fn_80192D40();
    fn_8014CC3C();
}
