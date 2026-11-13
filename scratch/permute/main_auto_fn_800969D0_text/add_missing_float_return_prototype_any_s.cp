#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001295C(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80015AFC(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_80230038;
__declspec(section ".data") extern M2C_UNK lbl_802CEC80;
extern "C" f32 lbl_80385B00;
extern "C" f32 lbl_80385DE8;
extern "C" void *lbl_80385F80;
extern "C" const f32 lbl_803886A8;
extern "C" const f32 lbl_803886E4;
extern "C" const f32 lbl_803886E8;
extern "C" f32 lbl_803886EC;

extern "C" u32 fn_800969D0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    u32 sp28;
    f32 temp_f30;
    u32 sp20;
    M2C_UNK sp8;
    f32 temp_f10;
    f32 temp_f28;
    f32 temp_f29;
    u32 sp24;
    f32 temp_f31;
    f32 temp_f4;
    s16 var_r27;
    s32 var_r28;
    u32 temp_r24;
    u32 var_r3;
    void *temp_r26;
    u8 *temp_r29;

    var_r3 = arg0;
    temp_r24 = var_r3;
    if (((void *) lbl_80385F80 != NULL) && ((s32) temp_r24 > 0) && ((s32) temp_r24 < 0x21)) {
        var_r27 = M2C_FIELD(lbl_80385F80, s16 *, 0x38);
        temp_f28 = lbl_803886E8;
        temp_r26 = (u8 *)&lbl_80230038 + (temp_r24 * 0x34);
        temp_f29 = lbl_803886A8;
        temp_f30 = lbl_803886E4;
        var_r28 = 0;
        temp_f31 = lbl_803886EC;
loop_7:
        if (var_r28 < (s16) M2C_FIELD(temp_r26, s16 *, 0x2C)) {
            temp_r29 = (u8 *)&lbl_802CEC80 + (var_r27 * 0x2C);
            M2C_FIELD(temp_r29, s16 *, 0x24) = (s16) temp_r24;
            M2C_FIELD(temp_r29, s16 *, 0x26) = (s16) (M2C_FIELD(temp_r26, s16 *, 0x2E) * 0x10);
            M2C_FIELD(temp_r29, s16 *, 0x18) = (s16) ((fn_80015AFC(0) << 7) + 0x8000);
            M2C_FIELD(temp_r29, s16 *, 0x1A) = (s16) (fn_80015AFC(0) << 8);
            M2C_FIELD(temp_r29, s16 *, 0x1C) = (s16) (fn_80015AFC(0) << 8);
            fn_8001295C((s32) &sp8, (s32) (temp_r29 + 0x18), 0);
            temp_f10 = (temp_f28 * (f32) fn_80015AFC(0) * temp_f29) + temp_f30;
            M2C_FIELD(temp_r29, f32 *, 0) = (f32) ((M2C_FIELD(temp_r26, f32 *, 0x14) * (sp20 * temp_f10)) + (M2C_FIELD(arg1, f32 *, 0) + M2C_FIELD(temp_r26, f32 *, 8)));
            M2C_FIELD(temp_r29, f32 *, 4) = (f32) ((M2C_FIELD(temp_r26, f32 *, 0x18) * (sp24 * temp_f10)) + (M2C_FIELD(arg1, f32 *, 4) + M2C_FIELD(temp_r26, f32 *, 0xC)));
            M2C_FIELD(temp_r29, f32 *, 8) = (f32) ((M2C_FIELD(temp_r26, f32 *, 0x1C) * (sp28 * temp_f10)) + (M2C_FIELD(arg1, f32 *, 8) + M2C_FIELD(temp_r26, f32 *, 0x10)));
            temp_f4 = lbl_80385B00 * (M2C_FIELD(temp_r26, f32 *, 0x20) * ((temp_f28 * (f32) fn_80015AFC(0) * temp_f29) + temp_f30));
            M2C_FIELD(temp_r29, f32 *, 0xC) = (f32) (sp20 * temp_f4);
            M2C_FIELD(temp_r29, f32 *, 0x10) = (f32) ((sp24 * temp_f4) - (temp_f31 * lbl_80385DE8 * lbl_80385B00));
            M2C_FIELD(temp_r29, f32 *, 0x14) = (f32) (sp28 * temp_f4);
            M2C_FIELD(temp_r29, s16 *, 0x1E) = (s16) (lbl_80385B00 * (f32) (M2C_FIELD(temp_r26, s16 *, 0x30) * (fn_80015AFC(0) - 0x80)));
            M2C_FIELD(temp_r29, s16 *, 0x20) = (s16) (lbl_80385B00 * (f32) (M2C_FIELD(temp_r26, s16 *, 0x30) * (fn_80015AFC(0) - 0x80)));
            /* add `extern f32 fn_80015AFC(s32);` at file scope if retail shows a bare `bl` with no conversion */
            var_r3 = fn_80015AFC(0);
            var_r27 += 1;
            M2C_FIELD(temp_r29, s16 *, 0x22) = (s16) (lbl_80385B00 * (f32) (M2C_FIELD(temp_r26, s16 *, 0x30) * (var_r3 - 0x80)));
            if (var_r27 >= 0x40) {
                var_r27 = 0;
            }
            var_r28 += 1;
            goto loop_7;
        }
        M2C_FIELD(lbl_80385F80, s16 *, 0x38) = var_r27;
    }
    return var_r3;
}
