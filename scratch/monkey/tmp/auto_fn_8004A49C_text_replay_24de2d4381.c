#include "types.h"

extern s32 lbl_80385AFC;
extern f32 lbl_80385B08;
extern const f32 lbl_8038775C;

u32 fn_8004A49C(u32 arg0) {
    f32 sp18;
    f32 sp14;
    f32 sp10;
    M2C_UNK sp8;
    f32 temp_f1;
    f32 temp_ret;
    f32 temp_ret_2;
    f32 temp_ret_3;
    f32 temp_ret_5;
    s16 temp_r0;
    s16 temp_r3;
    s16 var_r0;
    s16 var_r3;
    s16 var_r4;
    s16 var_r4_2;
    s32 var_r30;
    u32 temp_ret_4;

    M2C_FIELD(arg0, s16 *, 0x1F2) = (s16) (M2C_FIELD(arg0, s16 *, 0x1F2) + ((s32) (lbl_80385AFC * 0x10) >> 8));
    temp_r3 = M2C_FIELD(arg0, s16 *, 0x1F4);
    if (temp_r3 > 0) {
        var_r0 = M2C_FIELD(arg0, s16 *, 0x1F2);
        if (var_r0 > temp_r3) {
            var_r0 = temp_r3;
        }
        M2C_FIELD(arg0, s16 *, 0x1F2) = var_r0;
        var_r3 = M2C_FIELD(arg0, s16 *, 0x1F2);
        var_r4 = M2C_FIELD(arg0, s16 *, 0x1F0);
        M2C_FIELD(arg0, s16 *, 0x1F0) = (s16) (var_r4 + ((s32) (var_r3 * lbl_80385AFC) >> 8));
    } else {
        var_r4_2 = M2C_FIELD(arg0, s16 *, 0x1F2);
        temp_r0 = -temp_r3;
        if (var_r4_2 > temp_r0) {
            var_r4_2 = temp_r0;
        }
        M2C_FIELD(arg0, s16 *, 0x1F2) = var_r4_2;
        var_r4 = M2C_FIELD(arg0, s16 *, 0x1F2);
        var_r3 = (s16) ((s32) (var_r4 * lbl_80385AFC) >> 8);
        M2C_FIELD(arg0, s16 *, 0x1F0) = (s16) (M2C_FIELD(arg0, s16 *, 0x1F0) - var_r3);
    }
    if (M2C_FIELD(arg0, u8 *, 0x10D) & 1) {
        M2C_FIELD(arg0, f32 *, 0x1EC) = (f32) (M2C_FIELD(arg0, f32 *, 0x1EC) - lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0x1EC) < lbl_8038775C) {
            var_r30 = 0;
            do {
                temp_ret = fn_8003C92C((s32) var_r3, (s32) var_r4);
                sp10 = M2C_FIELD(arg0, f32 *, 0x80) + temp_ret;
                temp_ret_2 = fn_8003C92C((*( s32 *)(void *)&(temp_ret)), (s32) (u32) (*( u64 *)(void *)&(temp_ret)));
                sp14 = M2C_FIELD(arg0, f32 *, 0x84) + temp_ret_2;
                temp_ret_3 = fn_8003C92C((*( s32 *)(void *)&(temp_ret_2)), (s32) (u32) (*( u64 *)(void *)&(temp_ret_2)));
                sp18 = M2C_FIELD(arg0, f32 *, 0x88) + temp_ret_3;
                temp_ret_4 = fn_800D335C((u32) &sp8, 0U, arg0, 0x12AU, (u32) &sp10, 0U, 0U, 1U, fn_8003C92C((*( s32 *)(void *)&(temp_ret_3)), (s32) (u32) (*( u64 *)(void *)&(temp_ret_3))));
                var_r3 = temp_ret_4;
                var_r4 = (s16) (u32) (u64) temp_ret_4;
                var_r30 += 1;
            } while (var_r30 < 3);
            temp_ret_5 = fn_8003C92C((s32) var_r3, (s32) var_r4);
            temp_f1 = temp_ret_5;
            var_r3 = (*( s16 *)(void *)&(temp_ret_5));
            M2C_FIELD(arg0, f32 *, 0x1EC) = temp_f1;
        }
    }
    return (u32) var_r3;
}