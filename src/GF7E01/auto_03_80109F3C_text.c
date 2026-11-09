#include "types.h"

/* packed per-record view of the table at lbl_803863B0 + 0x90 */
typedef struct {
    s32 f_000[4];
    f32 v_010[4][3];
    u8  pad_040[0x20];
    s32 f_060[4];
    u8  pad_070[0x10];
} Row;

extern u8 * lbl_803863B0;

void fn_80109F3C(void) {
}

void fn_80109F40(const f32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (lbl_803863B0 == 0) {
        return;
    }
    if (arg1 < 0) {
        return;
    }
    if (arg1 >= 4) {
        return;
    }
    if (arg2 < 0) {
        return;
    }
    if (arg2 >= 4) {
        return;
    }

    ((Row *) ((u8 *) lbl_803863B0 + 0x90))[arg1].f_000[arg2] = 1;
    ((Row *) ((u8 *) lbl_803863B0 + 0x90))[arg1].f_060[arg2] = arg3;
    ((Row *) ((u8 *) lbl_803863B0 + 0x90))[arg1].v_010[arg2][0] = arg0[0];
    ((Row *) ((u8 *) lbl_803863B0 + 0x90))[arg1].v_010[arg2][1] = arg0[1];
    ((Row *) ((u8 *) lbl_803863B0 + 0x90))[arg1].v_010[arg2][2] = arg0[2];
}
