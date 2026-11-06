#include "types.h"

typedef struct S_fn_18_51D0_0 {
    u8 pad_000[0x98];
    s32 f_098;
    u8 pad_09C[0x64];
    s32 f_100;
    u8 f_104;
} S_fn_18_51D0_0;
extern s32 fn_8003BF68(s32, s32, u32, f32);
extern const f32 lbl_18_rodata_114;
extern const f32 lbl_18_rodata_118;
extern const f32 lbl_18_rodata_160;
extern const f32 lbl_18_rodata_90;
extern const f64 lbl_18_rodata_B8;
extern u8 lbl_18_rodata_158[];

void fn_18_51D0(S_fn_18_51D0_0 *arg0, f32 farg0, f32 farg1, f32 farg2) {
    s32 var_r4;
    u8 temp_r4;

    if (arg0->f_104 < 3U) {
        var_r4 = (s32) ((lbl_18_rodata_90 * ((lbl_18_rodata_160 * (f32) arg0->f_104) + lbl_18_rodata_114)) / lbl_18_rodata_118);
    } else {
        var_r4 = -(s32) ((lbl_18_rodata_90 * ((lbl_18_rodata_160 * (f32) (arg0->f_104 - 3)) + lbl_18_rodata_114)) / lbl_18_rodata_118);
    }
    arg0->f_098 = fn_8003BF68(0, var_r4, 1U, M2C_FIELD(arg0->f_100, f32 *, 0xF0));
}
