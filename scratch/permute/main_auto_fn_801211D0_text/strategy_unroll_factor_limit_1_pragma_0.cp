#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern "C" f32 lbl_80385B08;
extern "C" const f32 lbl_8038A6D8;
extern "C" const f32 lbl_8038A720;
extern "C" f32 lbl_8038A724;
extern "C" f32 lbl_8038A748;
extern "C" const f32 lbl_8038A760;
extern "C" const f32 lbl_8038A798;
extern "C" const f32 lbl_8038A7CC;
extern "C" const f32 lbl_8038A7D0;

extern "C" void fn_801211D0(u32 arg0) {
    f32 temp_f1;
    s32 temp_r0;
    s32 temp_r9;
    s32 var_ctr;
    s32 var_r4;
    u32 var_r8;
    u8 *temp_r5;
    u8 *var_r5;

    temp_r5 = (unsigned char *) (M2C_FIELD(arg0, void **, 0xC0));
    var_r8 = arg0;
    var_r4 = 0;
    M2C_FIELD(temp_r5, s32 *, 0x94) = (s32) ((lbl_8038A748 * lbl_80385B08) + (f32) M2C_FIELD(temp_r5, s32 *, 0x94));
    M2C_FIELD(temp_r5, s32 *, 0x154) = (s32) ((lbl_8038A748 * lbl_80385B08) + (f32) M2C_FIELD(temp_r5, s32 *, 0x154));
    M2C_FIELD(temp_r5, s32 *, 0x214) = (s32) ((lbl_8038A748 * lbl_80385B08) + (f32) M2C_FIELD(temp_r5, s32 *, 0x214));
    M2C_FIELD(temp_r5, s32 *, 0x2D4) = (s32) -((lbl_8038A7CC * lbl_80385B08) - (f32) M2C_FIELD(temp_r5, s32 *, 0x2D4));
    M2C_FIELD(temp_r5, s32 *, 0x394) = (s32) -((lbl_8038A7CC * lbl_80385B08) - (f32) M2C_FIELD(temp_r5, s32 *, 0x394));
    M2C_FIELD(temp_r5, s32 *, 0x454) = (s32) -((lbl_8038A7CC * lbl_80385B08) - (f32) M2C_FIELD(temp_r5, s32 *, 0x454));
    var_ctr = 4;
    var_r5 = temp_r5 + 0x480;
    do {
        temp_f1 = M2C_FIELD(var_r8, f32 *, 0xD0);
        if (lbl_8038A6D8 == temp_f1) {
            temp_r9 = var_r4 + 0xE0;
            M2C_FIELD(var_r5, u8 ***, 0x90) = (unsigned char **) ((s32) ((lbl_8038A760 * (lbl_80385B08 / lbl_8038A724) * (f32) (s8) M2C_FIELD(temp_r9 + arg0, M2C_UNK *, 0)) + (f32) M2C_FIELD(var_r5, s32 *, 0x90)));
            temp_r0 = M2C_FIELD(var_r5, s32 *, 0x90);
            if (temp_r0 < -0x1000) {
                M2C_FIELD(var_r5, s32 *, 0x90) = -0x1000;
                M2C_FIELD(var_r8, f32 *, 0xD0) = (f32) lbl_8038A720;
                M2C_FIELD(arg0 + temp_r9, u8 ***, 0) = (unsigned char **) (M2C_FIELD(arg0 + temp_r9, M2C_UNK *, 0) * -1);
            } else if ((temp_r0 > 0) != 0) {
                M2C_FIELD(var_r5, s32 *, 0x90) = 0;
                M2C_FIELD(var_r8, f32 *, 0xD0) = (f32) lbl_8038A720;
                M2C_FIELD(arg0 + temp_r9, u8 ***, 0) = (unsigned char **) (M2C_FIELD(arg0 + temp_r9, M2C_UNK *, 0) * -1);
            }
        } else {
            M2C_FIELD(var_r8, f32 *, 0xD0) = (f32) (temp_f1 - lbl_80385B08);
            if (M2C_FIELD(var_r8, f32 *, 0xD0) < lbl_8038A6D8) {
                M2C_FIELD(var_r8, f32 *, 0xD0) = (f32) lbl_8038A6D8;
            }
        }
        var_r8 += 4;
        var_r4 += 1;
        var_r5 += 0xC0;
        var_ctr -= 1;
    } while (var_ctr != 0);
    M2C_FIELD(var_r5, s32 *, 0x90) = (s32) ((lbl_8038A7D0 * lbl_80385B08) + (f32) M2C_FIELD(var_r5, s32 *, 0x90));
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
        M2C_FIELD(var_r5, s32 *, 0x154) = (s32) -((lbl_8038A798 * lbl_80385B08) - (f32) M2C_FIELD(var_r5, s32 *, 0x154));
    }
}
