#include "types.h"

typedef struct S_fn_8016265C_0 {
    u8 pad_000[0x4];
    s32 f_004;
} S_fn_8016265C_0;
extern s32 fn_80184CB0(s32, s32, s32, f32, f32, f32, f32);
extern s32 fn_80189A30(s32, s32, s32);
extern f32 lbl_80386900;
extern f32 lbl_80386904;
extern f32 lbl_80386948;
extern f32 lbl_8038694C;
extern s32 lbl_80386950;
extern s32 lbl_80386954;
extern u8 lbl_802FA090[];
__declspec(section ".data") extern u8 lbl_802FA440[];

s32 fn_8016265C(S_fn_8016265C_0 *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    s32 sp8;
    s32 var_r3;

    var_r3 = 0;
    sp8 = lbl_80386954;
    if ((s32) M2C_FIELD(lbl_802FA090, s32 *, 4) != 0) {
        var_r3 = lbl_80386950;
    }
    fn_80184CB0(var_r3, (s32) &sp8, lbl_80386954, lbl_8038694C, lbl_80386948, lbl_80386904, lbl_80386900);
    return fn_80189A30((s32) M2C_FIELD(lbl_802FA440, u8 *, 0), (s32) M2C_FIELD(lbl_802FA440, u16 *, 2), (s32) (lbl_802FA440 + 4));
}
