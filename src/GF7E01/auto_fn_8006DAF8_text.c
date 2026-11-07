#include "types.h"

extern s32 lbl_80385DE4;
extern const f32 lbl_80387E7C;
extern const f32 lbl_80387E80;

M2C_UNK fn_80160D18(u32, f32, f32);
M2C_UNK fn_80016D70(s16, u32, f32);

u32 fn_8006DAF8(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    s32 t;

    t = ((s32) lbl_80385DE4 >> 11) + (s32) (arg1 * 0xB);
    fn_80160D18(1U, (f32) (s32) (t & 7) * lbl_80387E7C,
                (f32) (s32) ((t >> 3) & 3) * lbl_80387E80);
    return fn_80016D70(*(s16 *) arg0, arg2, farg1);
}
