#include "types.h"

typedef struct S_auto_fn_800D6254_text_0 {
    u8 pad_000[0x6C];
    s32 f_06C;
} S_auto_fn_800D6254_text_0;
typedef struct S_auto_fn_800D6254_text_1 {
    f32 f_000;
} S_auto_fn_800D6254_text_1;
extern void fn_800D5E48(s32, s32, s32, s32, s32);

void fn_800D6254(S_auto_fn_800D6254_text_0 *arg0, S_auto_fn_800D6254_text_1 *arg1) {
    S_auto_fn_800D6254_text_1 *temp_r6;
    S_auto_fn_800D6254_text_1 *temp_r6_2;
    S_auto_fn_800D6254_text_1 *var_r4;
    f32 temp_f0;
    s32 var_ctr;
    s32 var_r7;
    u8 *var_r5;
    u8 *var_r5_2;
    u8 *var_r5_3;
    u8 temp_r0;
    u8 temp_r0_3;
    volatile volatile u8 temp_r0_2;

    var_r4 = arg1;
    if (var_r4 != NULL) {
        var_r7 = 0;
        var_ctr = 3;
        do {
            temp_r0 = M2C_FIELD((*arg0).f_06C, u8 *, 9);
            if (temp_r0 != 0) {
                var_r5 = &arg0->pad_000[temp_r0] + 0x6C;
            } else {
                var_r5 = NULL;
            }
            temp_r6 = var_r4 + 4;
            var_r5[var_r7] = (f32) var_r4->f_000;
            temp_r0_2 = M2C_FIELD(arg0->f_06C, u8 *, 9);
            if (temp_r0_2 != 0) {
                var_r5_2 = &arg0->pad_000[temp_r0_2] + 0x6C;
            } else {
                var_r5_2 = NULL;
            }
            temp_r6_2 = temp_r6 + 4;
            (var_r5_2 + 4)[var_r7] = (f32) M2C_FIELD(var_r4, f32 *, 4);
            temp_r0_3 = M2C_FIELD(arg0->f_06C, u8 *, 9);
            if (temp_r0_3 != 0) {
                var_r5_3 = &arg0->pad_000[temp_r0_3] + 0x6C;
            } else {
                var_r5_3 = NULL;
            }
            temp_f0 = M2C_FIELD(temp_r6, f32 *, 4);
            var_r4 += 0xC;
            (var_r5_3 + 8)[var_r7] = temp_f0;
            var_r7 += 0xC;
            var_ctr -= 1;
        } while (var_ctr != 0);
        fn_800D5E48((s32) arg0, (s32) var_r4, (s32) var_r5_3, (s32) temp_r6_2, var_r7);
    }
}
