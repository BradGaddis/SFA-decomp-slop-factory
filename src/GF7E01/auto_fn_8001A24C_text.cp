#include "types.h"




#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" M2C_UNK DVDGetCommandBlockStatus(void *);

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80019F64(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80135BAC(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80194EF4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" u32 fn_80019D40();
extern "C" M2C_UNK fn_801953FC(M2C_UNK);

extern "C" s32 fn_8013CA64(void *, M2C_UNK);                       /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802995B0;
__declspec(section ".data") extern M2C_UNK lbl_8029C640;
__declspec(section ".data") extern M2C_UNK lbl_803358E8;
extern "C" s32 lbl_80385AFC;
extern "C" s32 lbl_80385C40;
extern "C" s32 lbl_80385C4C;
extern "C" s32 lbl_80385C50;
extern "C" s32 lbl_80385C54;

extern "C" s32 fn_8001A24C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s16 temp_r0;
    s32 temp_r0_2;
    s32 temp_r31;
    s32 temp_r3_2;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 var_r28;
    s32 var_r30;
    u8 *var_r30_3x;
    s32 var_r31;
    s32 var_r7;
    u32 temp_r4;
    u32 temp_r4_2;
    void *temp_r29;
    void *temp_r29_2;
    void *temp_r29_3;
    void *temp_r3;

    if ((s32) lbl_80385C50 == 0) {
        temp_r31 = lbl_80385C4C;
        var_r28 = temp_r31 - 1;
        if (var_r28 < 0) {
            var_r28 = 0x5F;
        }
        temp_r4 = var_r28 * 0x44;
        temp_r29 = (u8 *)&lbl_8029C640 + temp_r4;
        if (((s16) M2C_FIELD(temp_r29, s16 *, 0x38) != 2) && ((s16) M2C_FIELD(temp_r29, s16 *, 0x3C) == 1)) {
            var_r30 = 0;
            if (((s32 (*)(s32)) M2C_FIELD(temp_r29, s32 (**)(s32), 8)) != NULL) {
                fn_80135BAC((u32) &lbl_802995B0, temp_r4);
                var_r30 = M2C_FIELD(temp_r29, s32 (**)(s32), 8)(var_r28);
                fn_80135BAC((u32) &lbl_802995B0, (u32) &lbl_802995B0);
            }
            if (var_r30 == 0) {
                M2C_FIELD(temp_r29, s16 *, 0x3C) = 3;
                M2C_FIELD(temp_r29, s32 *, 0x10) = -1;
                lbl_80385C40 -= 1;
            } else if (var_r30 < 0) {
                M2C_FIELD(temp_r29, s16 *, 0x3C) = -1;
                M2C_FIELD(temp_r29, s32 *, 0x10) = -1;
                lbl_80385C40 -= 1;
            }
        } else {
            temp_r3 = (u8 *)&lbl_8029C640 + (temp_r31 * 0x44);
            if (((s16) M2C_FIELD(temp_r3, s16 *, 0x38) == 1) || ((s16) M2C_FIELD(temp_r3, s16 *, 0x3C) == 1)) {
                if ((s32) lbl_80385C40 <= 0) {
                    var_r30 = -1;
                } else if ((temp_r31 < 0) || (temp_r31 >= 0x60)) {
                    var_r30 = -2;
                } else {
                    temp_r4_2 = temp_r31 * 0x44;
                    temp_r29_2 = (u8 *)&lbl_8029C640 + temp_r4_2;
                    temp_r0 = M2C_FIELD(temp_r29_2, s16 *, 0x38);
                    if ((temp_r0 != 1) && (temp_r0 != 2)) {
                        var_r30 = 0;
                        if (((s32 (*)(s32)) M2C_FIELD(temp_r29_2, s32 (**)(s32), 8)) != NULL) {
                            fn_80135BAC((u32) &lbl_802995B0, temp_r4_2);
                            var_r30 = M2C_FIELD(temp_r29_2, s32 (**)(s32), 8)(temp_r31);
                            fn_80135BAC((u32) &lbl_802995B0, (u32) &lbl_802995B0);
                        }
                        if (var_r30 == 0) {
                            M2C_FIELD(temp_r29_2, s16 *, 0x3C) = 3;
                            M2C_FIELD(temp_r29_2, s32 *, 0x10) = -1;
                            lbl_80385C40 -= 1;
                        } else if (var_r30 < 0) {
                            M2C_FIELD(temp_r29_2, s16 *, 0x3C) = -1;
                            M2C_FIELD(temp_r29_2, s32 *, 0x10) = -1;
                            lbl_80385C40 -= 1;
                        }
                    } else {
                        var_r30 = fn_80019F64((u32) temp_r31, temp_r4_2);
                    }
                }
                lbl_80385C54 = var_r30;
                temp_r0_2 = lbl_80385C4C + 1;
                lbl_80385C4C = temp_r0_2;
                if (temp_r0_2 >= 0x60) {
                    lbl_80385C4C = 0;
                }
            }
        }
    } else {
        var_r7 = lbl_80385C4C - 1;
        if (var_r7 < 0) {
            var_r7 = 0x5F;
        }
        temp_r29_3 = (u8 *)&lbl_8029C640 + (var_r7 * 0x44);
        switch ((s16) M2C_FIELD(temp_r29_3, s16 *, 0x3A)) {
        case 1:
            fn_80194EF4(M2C_FIELD(temp_r29_3, u32 *, 0x10), M2C_FIELD(temp_r29_3, s32 *, 0) + M2C_FIELD(temp_r29_3, s32 *, 0x1C), M2C_FIELD(temp_r29_3, u32 *, 0x20), (u32) fn_80019D40);
            M2C_FIELD(temp_r29_3, s16 *, 0x3A) = 2;
            break;
        }
    }
    var_r31 = 0;
    var_r30_3x = (u8 *) &lbl_8029C640;
    do {
        temp_r3_2 = M2C_FIELD(var_r30_3x, s32 *, 0x10);
        if (temp_r3_2 >= 0) {
            M2C_FIELD(var_r30_3x, s32 *, 0x40) = fn_801953FC(temp_r3_2);
            if (fn_801953FC(M2C_FIELD(var_r30_3x, s32 *, 0x10)) != 0) {
                temp_r4_3 = M2C_FIELD(var_r30_3x, s32 *, 0x10);
                M2C_FIELD(var_r30_3x, s32 *, 0x24) = fn_8013CA64((void *)((u8 *)&lbl_803358E8 + (temp_r4_3 * 0x5C)),temp_r4_3);
            }
            temp_r4_4 = M2C_FIELD(var_r30_3x, s32 *, 0x2C);
            if (temp_r4_4 > 0) {
                M2C_FIELD(var_r30_3x, s32 *, 0x28) = (s32) (M2C_FIELD(var_r30_3x, s32 *, 0x28) + temp_r4_4);
                M2C_FIELD(var_r30_3x, s32 *, 0x2C) = 0;
            }
            M2C_FIELD(var_r30_3x, s32 *, 0x18) = (s32) (M2C_FIELD(var_r30_3x, s32 *, 0x28) + M2C_FIELD(var_r30_3x, s32 *, 0x24));
            M2C_FIELD(var_r30_3x, s32 *, 0x34) = DVDGetCommandBlockStatus((void *)((u8 *)&lbl_803358E8 + (M2C_FIELD(var_r30_3x, s32 *, 0x10) * 0x5C)));
            M2C_FIELD(var_r30_3x, s32 *, 0x30) = (s32) (M2C_FIELD(var_r30_3x, s32 *, 0x30) + lbl_80385AFC);
        }
        var_r31 += 1;
        var_r30_3x += 0x44;
    } while (var_r31 < 0x60);
    return lbl_80385C50;
}
