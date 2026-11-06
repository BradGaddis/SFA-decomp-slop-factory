#include "types.h"

typedef struct S_fn_8_271E0_0 {
    u8 pad_000[0x4];
    s32 f_004;
} S_fn_8_271E0_0;
typedef struct S_fn_8_271E0_1 {
    u8 * f_000;
    s32 f_004;
    u8 pad_008[0x4];
    u8 * f_00C;
} S_fn_8_271E0_1;
extern s32 fn_8_2B64(s32, s32);
extern s32 fn_8_3B644(s32, s32, s32);
extern s32 fn_8_3B768(s32, s32, s32);

void fn_8_271E0(S_fn_8_271E0_0 *arg0, S_fn_8_271E0_1 *__restrict arg1) {
    M2C_UNK sp8;
    s32 temp_r5;

    temp_r5 = arg1->f_004;
    if (temp_r5 == -1) {
        fn_8_3B768((s32) arg0, (s32) arg1->f_00C, temp_r5);
        return;
    }
    fn_8_3B644((s32) arg0, fn_8_2B64(M2C_FIELD(arg1->f_000, s32 *, 4), 7), (s32) &sp8);
}
