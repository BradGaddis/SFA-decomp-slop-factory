#include "types.h"

typedef struct S_fn_11_3FF50_0 {
    s32 f_000;
    u8 pad_004[0x2];
    u8 f_006;
    u8 pad_007[0x2D];
    s32 f_034;
    u8 pad_038[0x48];
    f32 f_080;
    f32 f_084;
    f32 f_088;
    u8 pad_08C[0x38];
    u8 f_0C4;
    u8 pad_0C5[0x2F];
    s16 f_0F4;
    u8 pad_0F6[0xA];
    s16 f_100;
    s16 f_102;
    u8 * f_104;
    s32 f_108;
    s16 f_10C;
    u8 pad_10E[0x2];
    s32 f_110;
    u8 pad_114[0x8];
    f32 f_11C;
    f32 f_120;
    f32 f_124;
} S_fn_11_3FF50_0;
extern s32 fn_11_35BA4(s32, s32);
extern s32 fn_11_35C78(s32, s32, s32, s32, s32);
extern s32 fn_11_3B2EC(s32);
extern s32 fn_11_3C120(s32, s32);
extern s32 fn_11_3C3DC(s32, s32);
extern void * fn_11_34440(u8, s32);
extern void fn_8001FDE0(void *);
extern u8 lbl_11_data_1A78[];
extern u8 lbl_80386450[];

s32 fn_11_3FF50(S_fn_11_3FF50_0 *arg0) {
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r5;
    s32 temp_r28_2;
    s32 var_r30;
    u8 *temp_r28;
    u8 *var_r29;
    u8 *var_r3;
    u8 temp_r4;

    temp_r28 = arg0->f_104;
    var_r3 = fn_11_34440(M2C_FIELD(temp_r28, u8 *, 0xE), (s32) arg0->f_100);
    if (M2C_FIELD(var_r3, u8 *, 6) & 1) {
        if (!(arg0->f_110 & 2)) {
            arg0->f_034 = 3;
        }
    } else {
        var_r3 = arg0->f_104;
        var_r29 = var_r3 + 0x20;
        if ((s16) M2C_FIELD(temp_r28, s16 *, 2) != 0) {
            var_r30 = 0;
loop_10:
            if (var_r30 < (s16) M2C_FIELD(temp_r28, s16 *, 2)) {
                if (((s16) M2C_FIELD(var_r29, s16 *, 0) == 0x40) && (var_r3 = fn_11_35C78((s32) arg0, (s32) (s8) M2C_FIELD(var_r29, u8 *, 7), (s32) M2C_FIELD(var_r29, s16 *, 0x18), M2C_FIELD(var_r29, s32 *, 8), (s32) (s8) M2C_FIELD(var_r29, u8 *, 0xC)), ((var_r3 == (u8 *)1) != 0))) {
                    var_r3 = fn_11_35BA4((s32) var_r29, (s32) temp_r28);
                    if (var_r3 > 0) {
                        arg0->f_034 = 3;
                    }
                } else {
                    var_r30 += 1;
                    var_r29 += 0x20;
                    goto loop_10;
                }
            }
        }
    }
    if ((s16) arg0->f_102 != 0) {
        fn_11_3C120((s32) arg0, (s32) temp_r28);
        fn_8001FDE0(arg0);
        if (arg0->f_110 & 1) {
            arg0->f_034 = 3;
        } else {
            temp_r4 = M2C_FIELD(temp_r28, u8 *, 0xF);
            if (((s8) temp_r4 != 0) && ((s32) M2C_FIELD(*lbl_80386450, u8 *, 0xC4) >= (s8) temp_r4)) {
                arg0->f_034 = 3;
            }
        }
        var_r3 = fn_11_3C3DC((s32) arg0, (s32) (arg0 + 0x130));
        if (var_r3 >= 0) {
            temp_r0 = arg0->f_102;
            if ((temp_r0 == 0x32) || (temp_r0 == 0x3C)) {
                var_r3 = fn_11_3B2EC((s32) arg0);
            }
            goto block_21;
        }
    } else {
block_21:
        temp_r0_2 = arg0->f_0F4;
        temp_r28_2 = arg0->f_108;
        if (((temp_r0_2 == 0x32) || (temp_r0_2 == 0x4B)) && ((u32) temp_r28_2 == 0U)) {
            arg0->f_080 = arg0->f_11C;
            arg0->f_084 = arg0->f_120;
            arg0->f_088 = arg0->f_124;
            var_r3 = fn_8001F770((u32) arg0);
            arg0->f_080 = arg0->f_11C;
            arg0->f_084 = arg0->f_120;
            arg0->f_088 = arg0->f_124;
        }
        if ((u32) temp_r28_2 != 0U) {
            var_r3 = (u8 *) *temp_r28_2;
            if ((s16) var_r3 != 0) {
                temp_r5 = arg0->f_10C;
                var_r3 = *(lbl_11_data_1A78 + ((temp_r5 + ((s32) var_r3 * 2)) * 4))(arg0, lbl_11_data_1A78, temp_r5);
            }
        }
    }
    return (s32) var_r3;
}
