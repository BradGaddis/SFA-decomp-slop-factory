#include "types.h"

typedef struct S_fn_8_2BD4_0 {
    s32 f_094;
    u8 pad_000[0x94];
    u8 pad_098[0x4C];
    u8 * f_0E4;
} S_fn_8_2BD4_0;
extern s32 fn_8_5039C(s32, s32, s32);

void *fn_8_2BD4(S_fn_8_2BD4_0 *arg0, s32 arg1) {
    u8 *temp_r3;

    temp_r3 = arg0->f_0E4;
    if (arg1 == (s32) M2C_FIELD(temp_r3, s32 *, 0x94)) {
        return temp_r3;
    }
    return (void *) (fn_8_5039C((s32) temp_r3, arg1, 1));
}
