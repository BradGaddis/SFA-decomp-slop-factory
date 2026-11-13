#include "types.h"

extern s32 fn_801F7320(s32, s32, s32, ...);
extern s32 fn_801FA700(s32, s32);
extern const u16 lbl_80389B48;
extern s32 lbl_803862C4;
extern u8 lbl_802157C0[];
extern u8 lbl_802D4820[];

s32 fn_800F5414(s32 arg0) {
    M2C_UNK sp8;
    s16 var_r30;
    s32 temp_ret;
    u8 *var_r31;
    u32 b0;

    var_r31 = lbl_802D4820;
    var_r30 = 0;
loop_4:
    if (var_r30 >= (s32) lbl_803862C4) {
        temp_ret = fn_801FA700(arg0, (s32) &lbl_80389B48);
        if (temp_ret != 0) {
            fn_801F7320((s32) &sp8, (s32) lbl_802157C0, arg0);
        }
        return (s32) lbl_802D4820;
    }
    if (fn_801FA700(arg0, (s32) var_r31) == 0) {
        return (s32) (lbl_802D4820 + (var_r30 * 0xA0));
    }
    var_r31 += 0xA0;
    var_r30 += 1;
    goto loop_4;
}
