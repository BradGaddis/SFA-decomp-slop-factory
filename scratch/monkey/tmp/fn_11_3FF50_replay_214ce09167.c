#include "types.h"

void *fn_11_34440(u8, s16);                         /* extern */
s32 fn_11_35BA4(void *, void *);                    /* extern */
s32 fn_11_35C78(void *, s8, s16, s32, s8);          /* extern */
M2C_UNK fn_11_3B2EC(void *, void *, void *, void *); /* extern */
M2C_UNK fn_11_3C120(void *, void *);                /* extern */
s32 fn_11_3C3DC(void *, void *);                    /* extern */
__declspec(section ".data") extern M2C_UNK lbl_11_data_1A78;
extern void *lbl_80386450;

void fn_11_3FF50(u8 *arg0) {
    s16 *temp_r28_2;
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r3;
    s16 temp_r5;
    s32 var_r30;
    u8 temp_r4;
    void *temp_r28;
    u8 *var_r29;

    temp_r28 = M2C_FIELD(arg0, void **, 0x104);
    if (M2C_FIELD(fn_11_34440(M2C_FIELD(temp_r28, u8 *, 0xE), M2C_FIELD(arg0, s16 *, 0x100)), u8 *, 6) & 1) {
        if (!(M2C_FIELD(arg0, s32 *, 0x110) & 2)) {
            M2C_FIELD(arg0, s32 *, 0x34) = 3;
        }
    } else {
        var_r29 = M2C_FIELD(arg0, void **, 0x104) + 0x20;
        if ((s16) M2C_FIELD(temp_r28, s16 *, 2) != 0) {
            var_r30 = 0;
loop_10:
            if (var_r30 < (s16) M2C_FIELD(temp_r28, s16 *, 2)) {
                if (((s16) M2C_FIELD(var_r29, s16 *, 0) == 0x40) && (fn_11_35C78(arg0, (s8) M2C_FIELD(var_r29, u8 *, 7), M2C_FIELD(var_r29, s16 *, 0x18), M2C_FIELD(var_r29, s32 *, 8), (s8) M2C_FIELD(var_r29, u8 *, 0xC)) == 1)) {
                    if (fn_11_35BA4(var_r29, temp_r28) > 0) {
                        M2C_FIELD(arg0, s32 *, 0x34) = 3;
                    }
                } else {
                    var_r30 += 1;
                    var_r29 += 0x20;
                    goto loop_10;
                }
            }
        }
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0x102) != 0) {
        fn_11_3C120(arg0, temp_r28);
        fn_8001FDE0(arg0);
        if (M2C_FIELD(arg0, s32 *, 0x110) & 1) {
            M2C_FIELD(arg0, s32 *, 0x34) = 3;
        } else {
            temp_r4 = M2C_FIELD(temp_r28, u8 *, 0xF);
            if (((s8) temp_r4 != 0) && ((s32) M2C_FIELD(lbl_80386450, u8 *, 0xC4) >= (s8) temp_r4)) {
                M2C_FIELD(arg0, s32 *, 0x34) = 3;
            }
        }
        if (fn_11_3C3DC(arg0, arg0 + 0x130) >= 0) {
            temp_r0 = M2C_FIELD(arg0, s16 *, 0x102);
            if ((temp_r0 == 0x32) || (temp_r0 == 0x3C)) {
                fn_11_3B2EC(arg0, M2C_FIELD(arg0, void **, 0x104), arg0 + 0x1CC, arg0 + 0x1D4);
            }
            goto block_21;
        }
    } else {
block_21:
        temp_r0_2 = M2C_FIELD(arg0, s16 *, 0xF4);
        temp_r28_2 = M2C_FIELD(arg0, s16 **, 0x108);
        if (((temp_r0_2 == 0x32) || (temp_r0_2 == 0x4B)) && (temp_r28_2 == NULL)) {
            M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x11C);
            M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x120);
            M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x124);
            fn_8001F770((u32) arg0);
            M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x11C);
            M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x120);
            M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x124);
        }
        if (temp_r28_2 != NULL) {
            temp_r3 = *temp_r28_2;
            if (temp_r3 != 0) {
                temp_r5 = M2C_FIELD(arg0, s16 *, 0x10C);
                *((u8 *)&lbl_11_data_1A78 + ((temp_r5 + (temp_r3 * 2)) * 4))(arg0, &lbl_11_data_1A78, temp_r5);
            }
        }
    }
}
