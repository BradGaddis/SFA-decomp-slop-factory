#include "types.h"

typedef struct S_fn_801AD398_2 {
    s32 f_000;
} S_fn_801AD398_2;
typedef struct S_fn_801AD398_3 {
    s32 f_000;
} S_fn_801AD398_3;
extern s32 memcmp(u8 *, u8 *, s32);
extern u8 lbl_80219C74[];
extern u8 lbl_80219C78[];

void fn_801AD398(s32 arg0, s32 arg1, S_fn_801AD398_2 *arg2, S_fn_801AD398_3 *arg3) {
    s32 var_r30;
    s32 var_r29;

    var_r29 = arg0;
    arg2->f_000 = 0;
    arg3->f_000 = 0;
    if ((u32) arg0 != 0U) {
        if (arg1 <= 0) {
            return;
        }
        for (var_r30 = 0; var_r30 < arg1; var_r30++) {
            if ((memcmp((u8 *) var_r29, lbl_80219C74, 1) == 0) && (memcmp((u8 *) var_r29, lbl_80219C78, 8) == 0)) {
                arg2->f_000 = var_r29;
                arg3->f_000 = (arg2->f_000 == 0) ? 0 : 0x23;
            }
            var_r29 += 1;
        }
    }
}
