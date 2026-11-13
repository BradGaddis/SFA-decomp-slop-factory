#include "types.h"

extern s32 fn_801FAB00(s32, s32, s32, s32, s32);
extern const f64 lbl_8038B118;
extern f64 lbl_80385AB0;
extern f64 lbl_80385AB8;
extern s32 lbl_80386BE0;

    extern M2C_UNK __StringRead;
void fn_801FA9B8(s32 arg0, f32 farg0, f32 farg1) {
    s32 sp14;
    s32 sp10;
    s32 spC;
    M2C_UNK sp8;
    f32 temp_f1;
    f32 temp_f2;
    u32 b0;

    sp10 = arg0;
    sp14 = 0;
    temp_f1 = M2C_BITWISE(f32, fn_801FAB00(0x7FFFFFFF, (s32) __StringRead, (s32) &sp10, (s32) &sp8, (s32) &spC));
    temp_f2 = fabs(temp_f1);
    if ((spC) || (((f32) lbl_8038B118 != temp_f1) && ((temp_f2 < (f32) lbl_80385AB0) || (temp_f2 > (f32) lbl_80385AB8)))) {
        lbl_80386BE0 = 0x22;
    }
}
