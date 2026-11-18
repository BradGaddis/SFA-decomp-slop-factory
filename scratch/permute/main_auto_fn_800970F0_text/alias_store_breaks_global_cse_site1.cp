#include "types.h"








#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" s16 lbl_80385430;
extern "C" s32 lbl_80385AE8;
extern "C" const f32 lbl_803886F0;
extern "C" const f32 lbl_803886F4;
extern "C" const f32 lbl_803886F8;
extern "C" const f32 lbl_803886FC;
extern "C" const f32 lbl_80388700;
extern "C" const f32 lbl_80388704;
extern "C" const f32 lbl_80388708;
extern "C" const f64 lbl_80388710;

extern "C" f32 fn_80070A88(s32, void *, f32);
extern "C" void fn_80016D70(s32, void *, f32);
extern "C" void fn_80014854(void *);
extern "C" void fn_800134B4(void *, void *, void *, f32, f32, f32, f32, f32);

extern "C" u32 fn_800970F0(u8 *arg0, f32 farg0, f32 farg1) {
    f32 buf[12];
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f7;
    f32 temp_ret_f;
    f32 var_f1;
    s16 temp_r26;
    s32 temp_r4;
    u8 *var_r29;
    u8 *var_r28;
    s32 var_r27;
    s32 var_r26;

    temp_r26 = (&lbl_80385430)[M2C_FIELD(arg0, s16 *, 0x108)];
    temp_ret_f = fn_80070A88((s32) temp_r26, arg0 + 0xC0, lbl_803886F0);
    temp_f1 = temp_ret_f;
    if (temp_f1 > lbl_803886F4) {
        fn_80016D70((s32) temp_r26, arg0 + 0xC0, temp_f1);
    }
    *((s32 *) &temp_f30) = lbl_803886F8;
    var_r28 = arg0;
    var_r27 = 0;
    do {
        var_r29 = var_r28;
        var_r26 = 0;
loop_4:
        if ((s8) M2C_FIELD(var_r29, u8 *, 0x11C) != 0) {
            fn_80014854(buf);
            temp_r4 = var_r26 - 2;
            temp_f2 = (lbl_80388700 * (f32) (temp_r4 & 1)) + (temp_f30 * (f32) (5 - var_r27));
            buf[13] = lbl_803886FC;
            buf[10] = temp_f2;
            buf[11] = lbl_80388704 * (f32) temp_r4;
            fn_800134B4(buf, buf, arg0 + 0xC0, lbl_80388704, temp_f2, lbl_80388710, lbl_80388700, lbl_803886FC);
            temp_f1 = fn_80070A88(0x1408, buf, lbl_803886F0);
            temp_f7 = M2C_FIELD(var_r29, f32 *, 0x118);
            buf[4] *= temp_f7;
            buf[1] *= temp_f7;
            buf[2] *= temp_f7;
            buf[3] *= temp_f7;
            buf[4] *= temp_f7;
            buf[5] *= temp_f7;
            buf[6] *= temp_f7;
            buf[7] *= temp_f7;
            buf[8] *= temp_f7;
            var_f1 = temp_f1 * M2C_FIELD(var_r29, f32 *, 0x114);
            if (lbl_80385AE8 & 1) {
                var_f1 *= lbl_80388708;
            }
            if (var_f1 > lbl_803886F4) {
                fn_80016D70(0x1408, buf, var_f1);
            }
        }
        var_r26 += 1;
        var_r29 += 0xC;
        if (var_r26 < 5) {
            goto loop_4;
        }
        var_r27 += 1;
        var_r28 += 0x3C;
    } while (var_r27 < 6);
    return 0;
}
