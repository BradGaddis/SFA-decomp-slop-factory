#include "types.h"



extern "C" M2C_UNK DCFlushRange(M2C_UNK, M2C_UNK);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8013EC2C(M2C_UNK);
extern "C" M2C_UNK fn_80194930(M2C_UNK);
extern "C" M2C_UNK fn_801953FC(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_8029C640;
__declspec(section ".data") extern M2C_UNK lbl_803358E8;
extern "C" s32 lbl_80385C40;
extern "C" s32 lbl_80385C48;
extern "C" s32 lbl_80385C50;
extern "C" s32 lbl_80385C58;
extern "C" u32 lbl_80385C5C;
extern "C" s32 lbl_80385C60;
extern "C" u32 lbl_80385C64;
extern "C" u32 lbl_80385C68;

extern "C" u32 fn_80019D40(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 __attribute__((aligned(16))) temp_r5;
    s32 __attribute__((aligned(16))) temp_r6;
    s32 __attribute__((aligned(16))) temp_r7;
    s32 __attribute__((aligned(16))) var_r30;
    u32 __attribute__((aligned(16))) temp_r3;
    u32 temp_r4;
    u32 __attribute__((aligned(16))) temp_ret;
    u32 var_r4;
    void *__restrict temp_r31;

    var_r30 = 0;
    lbl_80385C58 += 1;
    if ((s32) lbl_80385C40 <= 0) {
        lbl_80385C5C += 0x10;
        return 0U;
    }
    if ((s32) lbl_80385C48 <= 0) {
        lbl_80385C5C += 4;
        return 0U;
    }
    if (((s32) arg2 < 0) || ((s32) arg2 >= 0x60)) {
        lbl_80385C5C += 1;
        return 0U;
    }
    temp_r4 = arg2 * 0x44;
    temp_r31 = (u8 *)&lbl_8029C640 + temp_r4;
    M2C_FIELD(temp_r31, u32 *, 0x40) = fn_801953FC(M2C_FIELD(temp_r31, u32 *, 0x10));
    /* add `extern f32 fn_8013EC2C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8013EC2C( (M2C_UNK)((u32) ((u8 *)&lbl_803358E8 + (M2C_FIELD(temp_r31, u32 *, 0x10) * 0x5C))) );
    var_r4 = (u32) (u64) temp_ret;
    M2C_FIELD(temp_r31, u32 *, 0x34) = temp_ret;
    if ((s32) M2C_FIELD(temp_r31, u32 *, 0x40) == 0) {
        if ((s32) M2C_FIELD(temp_r31, u32 *, 0x34) == 0) {
            var_r4 = 1;
            temp_r5 = M2C_FIELD(temp_r31, s32 *, 0x20);
            temp_r3 = M2C_FIELD(temp_r31, u32 *, 0x14);
            temp_r6 = M2C_FIELD(temp_r31, s32 *, 0x1C) + temp_r5;
            temp_r7 = temp_r3 - temp_r6;
            lbl_80385C60 = 1;
            lbl_80385C64 = M2C_FIELD(temp_r31, u32 *, 0);
            lbl_80385C68 = temp_r3;
            if (temp_r7 <= 0) {
                M2C_FIELD(temp_r31, s16 *, 0x38) = 3;
                M2C_FIELD(temp_r31, s16 *, 0x3A) = 0;
            } else {
                M2C_FIELD(temp_r31, s32 *, 0x2C) = temp_r5;
                if (M2C_FIELD(temp_r31, s32 *, 0x2C)) M2C_FIELD(temp_r31, s32 *, 0x1C) = temp_r6;
                M2C_FIELD(temp_r31, s32 *, 0x24) = 0;
                if (temp_r7 <= 0x01800000) {
                    M2C_FIELD(temp_r31, s32 *, 0x20) = temp_r7;
                } else {
                    M2C_FIELD(temp_r31, s32 *, 0x20) = 0x01800000;
                }
                var_r30 = 1;
                M2C_FIELD(temp_r31, s16 *, 0x3A) = 1;
            }
        } else {
            var_r4 = lbl_80385C5C + 1;
            M2C_FIELD(temp_r31, s16 *, 0x38) = -1;
            *((s32 *) &lbl_80385C5C) = var_r4;
            lbl_80385C48 -= 1;
        }
    } else {
        var_r30 = 1;
    }
    if (var_r30 == 0) {
        M2C_FIELD(temp_r31, u32 *, 0x18) = (u32) M2C_FIELD(temp_r31, u32 *, 0x14);
        M2C_FIELD(temp_r31, s32 *, 0x28) = 0;
        M2C_FIELD(temp_r31, s32 *, 0x2C) = 0;
        fn_80194930(M2C_FIELD(temp_r31, u32 *, 0x10));
        DCFlushRange(M2C_FIELD(temp_r31, u32 *, 0), M2C_FIELD(temp_r31, u32 *, 0x14));
        lbl_80385C5C += 1;
        lbl_80385C48 -= 1;
        if ((u32) M2C_FIELD(temp_r31, u32 *, 8) == 0U) {
            M2C_FIELD(temp_r31, u32 *, 0x10) = -1U;
            lbl_80385C40 -= 1;
        }
        if ((s32) lbl_80385C48 <= 0) {
            lbl_80385C50 = 0;
        }
    }
    return 0U;
}
