#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" u32 fn_80135BAC(u8 *, u32);

__declspec(section ".data") extern M2C_UNK lbl_80299748;
extern "C" s32 lbl_80385BA8;
extern "C" s16 lbl_80385BB4[];
extern "C" s16 lbl_80385BBC[];
extern "C" s16 lbl_80385BC2;
extern "C" f32 lbl_80385BC8;

extern "C" u32 fn_80016560(u32 arg0, u32 arg1, u32 arg2) {
    s16 temp_r25;
    s16 __attribute__((aligned(16))) temp_r30;
    s16 temp_r3;
    s16 temp_r4;
    s16 temp_r6;
    s32 var_r0;
    s32 var_r7;
    s16 *temp_r27;
    s16 *temp_r28;
    s16 *temp_r31;
    u8 *base;

    base = (u8 *)&lbl_80299748;
    var_r7 = 0;
    if ((lbl_80385BC2 != 0) && (((s16 *)(base + 0xEF0))[arg0] != 0)) {
        temp_r25 = lbl_80385BB4[arg1];
        if (temp_r25 < 0xF) {
            temp_r6 = lbl_80385BBC[arg1];
            temp_r27 = (s16 *)(base + 0x290 + (arg1 << 5));
            temp_r30 = temp_r27[temp_r25];
            if (temp_r6 < 0x100) {
                temp_r31 = (s16 *)(base + 0x2F0 + (((arg1 << 0xA) + (temp_r6 * 4)) - 4));
                var_r0 = fn_80135BAC(base + 0x260, arg1) - lbl_80385BA8;
                temp_r4 = (s16) ((f32) var_r0 * (lbl_80385BC8 / (f32) (*(u32 *)0x800000F8 / 240)));
                if (temp_r4 > temp_r31[0]) {
                    temp_r31[2] = temp_r4;
                    lbl_80385BBC[arg1] = lbl_80385BBC[arg1] + 1;
                    temp_r31[3] = temp_r30;
                }
            } else {
                temp_r28 = (s16 *)(base + 0x2F0 + ((arg1 << 0xA) + 0x3FC));
                /* add `extern f32 fn_80135BAC(s32);` at file scope if retail shows a bare `bl` with no conversion */
                var_r0 = fn_80135BAC(base + 0x260, arg1) - lbl_80385BA8;
                temp_r28[0] = (s16) ((f32) var_r0 * (lbl_80385BC8 / (f32) (*(u32 *)0x800000F8 / 240)));
                temp_r28[1] = -0x1000;
            }
            temp_r3 = temp_r25 + 1;
            var_r7 = var_r0;
            lbl_80385BB4[arg1] = temp_r3;
            temp_r27[temp_r3] = (s16) arg2;
        }
    }
    return (u32) var_r7;
}
