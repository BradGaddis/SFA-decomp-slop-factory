#include "types.h"

typedef struct S_fn_801E61A4_0 {
    s32 f_000;
    u8 pad_004[0x8];
    u32 f_00C;
    u8 pad_010[0x4];
    u32 f_014;
} S_fn_801E61A4_0;
extern u32 *lbl_80298300;

void fn_801E61A4(S_fn_801E61A4_0 *arg0) {
    M2C_UNK (*temp_r12)(u32, u32);
    u32 var_r0;

    if (lbl_80298300 == NULL) {
        var_r0 = 0;
    } else if (arg0->f_000 != 1) {
        var_r0 = 0;
    } else if (arg0->f_014 == 0U) {
        var_r0 = 0;
    } else {
        var_r0 = 1;
    }
    if ((var_r0 == 1) && (lbl_80298300 != NULL)) {
        temp_r12 = M2C_FIELD(lbl_80298300, M2C_UNK (**)(u32, u32), 0x14);
        if (temp_r12 != NULL) {
            temp_r12(arg0->f_014, (*arg0).f_00C);
        }
    }
}
