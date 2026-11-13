#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

__declspec(section ".data") extern M2C_UNK lbl_802CF7C0;
extern "C" const f32 lbl_80388720;
extern "C" const f32 lbl_80388724;
extern "C" f32 lbl_80388728;
extern "C" f32 lbl_8038872C;
extern "C" const f32 lbl_80388730;
extern "C" const f32 lbl_80388734;
extern "C" const f32 lbl_80388738;
extern "C" const f32 lbl_8038873C;
extern "C" f32 lbl_80388740;

extern "C" u32 fn_8009789C(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    f32 temp_f4;
    f32 temp_f5;
    f32 var_f4;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r6;
    u8 *temp_r5;

    temp_f5 = (M2C_FIELD(arg2, f32 *, 8) + lbl_80388724 + lbl_80388720) * lbl_80388728;
    var_f4 = M2C_FIELD(arg2, f32 *, 0x10) + lbl_80388734;
    temp_r4 = (s32) (temp_f5 - (f32) (((s32) ((lbl_8038872C + temp_f5) * lbl_80388730) - 0x10) << 5));
    temp_r6 = temp_r4 & 1;
    if ((temp_r6 == 0)) {
        var_f4 += lbl_80388738;
    }
    temp_f4 = var_f4 * lbl_8038873C;
    temp_r4_2 = temp_r4 >> 1;
    temp_r5 = (u8 *)&lbl_802CF7C0 + ((temp_r6 + ((s32) (temp_f4 - (f32) (((s32) ((lbl_8038872C + temp_f4) * lbl_80388740) - 0x20) * 0x10)) * 2)) * 0x10);
    *(temp_r5 + temp_r4_2) = *(temp_r5 + temp_r4_2) & 0xFFFFFF7F;
    *(temp_r5 + temp_r4_2) = *(temp_r5 + temp_r4_2) | 0x80;
    *(temp_r5 + temp_r4_2) = *(temp_r5 + temp_r4_2) & 0xFFFFFF80;
    *(temp_r5 + temp_r4_2) = *(temp_r5 + temp_r4_2) | 0x7F;
    return 0U;
}
