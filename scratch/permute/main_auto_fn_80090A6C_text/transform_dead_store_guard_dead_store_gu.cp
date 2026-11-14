#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8003FC38();
extern "C" M2C_UNK fn_80189FBC(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8018A4E4(M2C_UNK);
extern "C" M2C_UNK fn_8018A740(M2C_UNK);
extern "C" M2C_UNK fn_8018A940(void *, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8018AF44(void *);
extern "C" M2C_UNK fn_8018AFDC(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802C07B0;
extern "C" s16 lbl_803853E0;
extern "C" f32 lbl_80385B00;
extern "C" f32 lbl_80385F28;
extern "C" s32 lbl_80385F30;
extern "C" f32 lbl_803885C8;
extern "C" const f32 lbl_803885F0;
extern "C" f32 lbl_80388614;

extern "C" u32 fn_80090A6C(u32 arg0) {
    M2C_UNK *var_r29;
    M2C_UNK *var_r3;
    f32 temp_f2;
    s16 *var_r29_2;
    s16 temp_r0;
    s16 temp_r4;
    s16 var_r5;
    s32 *temp_r3;
    s32 temp_r3_2;
    s32 var_r28;
    s32 var_r28_2;
    s32 var_r31;
    void *temp_r0_2;
    void *temp_r28;

    var_r29 = &lbl_802C07B0;
    var_r28 = 0;
    do {
        temp_r4 = M2C_FIELD(var_r29, s16 *, 0x24);
        if (temp_r4 != 0) {
            temp_r3 = M2C_FIELD(var_r29, s32 **, 0x6C);
            if ((temp_r3 != NULL) && ((temp_r3_2 = *temp_r3, (((u32) (temp_r3_2 + 0x10000) == -1U) != 0)) || ((s32) M2C_FIELD(var_r29, s32 *, 0x70) != temp_r3_2))) {
                if (temp_r4 == 2) {
                    fn_8018A940( (void *)(M2C_UNK)(var_r29) , (s32) temp_r4, ((s32)0));
                }
                M2C_FIELD(var_r29, s16 *, 0x24) = 0;
                if (M2C_FIELD(var_r29, s16 *, 0x24)) M2C_FIELD(var_r29, s32 **, 0x6C) = (int *) (NULL);
            }
        }
        temp_r0 = M2C_FIELD(var_r29, s16 *, 0x24);
        if (temp_r0 == 2) {
            if (fn_8018AF44( (void *)(M2C_UNK)(var_r29) ) != 0) {
                if ((s8) M2C_FIELD(var_r29, u8 *, 0x28) < 2) {
                    M2C_FIELD(var_r29, s16 *, 0x24) = 0;
                } else {
                    M2C_FIELD(var_r29, s16 *, 0x24) = 4;
                }
            }
        } else if ((temp_r0 == 3) && (fn_8018AF44( (void *)(M2C_UNK)(var_r29) ) != 0)) {
            M2C_FIELD(var_r29, s16 *, 0x24) = 0;
        }
        var_r28 += 1;
        var_r29 += 0x74;
    } while (var_r28 < 0x80);
    ((s32)0);
    if (lbl_80385F28 == lbl_80388614) {
        fn_8018A4E4(1U);
    } else {
        fn_8018A4E4(0U);
    }
    var_r3 = &lbl_802C07B0;
    var_r31 = 0;
    do {
        temp_r28 = (u8 *)&lbl_802C07B0 + (lbl_80385F30 * 0x74);
        if ((s16) M2C_FIELD(temp_r28, s16 *, 0x24) == 4) {
            if (fn_8018A740((s32) var_r3) == 0) {
                var_r5 = 0;
            } else {
                var_r5 = M2C_FIELD(temp_r28, s16 *, 0x34);
            }
            if ((s8) M2C_FIELD(temp_r28, u8 *, 0x29) != 0) {

            }
            fn_8018AFDC((s32) (u16) M2C_FIELD(temp_r28, s16 *, 0x2C), (s32) (u16) M2C_FIELD(temp_r28, s16 *, 0x2E), (s32) var_r5, (s32) M2C_FIELD(temp_r28, s16 *, 0x32), 0x3E8, (s32) temp_r28, ((s32)0));
            M2C_FIELD(temp_r28, s16 *, 0x24) = 2;
            if (fn_8018AF44( (void *)(M2C_UNK)(temp_r28) ) != 0) {
                M2C_FIELD(temp_r28, s16 *, 0x24) = 4;
            }
        }
        var_r3 = (M2C_UNK *) lbl_80385F30;
        temp_r0_2 = var_r3 + 1;
        lbl_80385F30 = (s32) temp_r0_2;
        if ((int) (u32) temp_r0_2 >= 0x80) {
            lbl_80385F30 = 0;
        }
        var_r31 += 1;
    } while (var_r31 < 4);
    M2C_FIELD(arg0, s16 *, 0x38) = 0;
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x3C);
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) ((lbl_803885F0 * (lbl_803885C8 - temp_f2) * lbl_80385B00) + temp_f2);
    fn_8003FC38();
    var_r28_2 = 0;
    var_r29_2 = &lbl_803853E0;
    do {
        fn_80189FBC((s32) (u8) *var_r29_2, 0x40, ((s32)0));
        var_r28_2 += 1;
        var_r29_2 += 2;
    } while (var_r28_2 < 4);
    fn_80189FBC(1, 0xC0, ((s32)0));
    fn_80189FBC(0x16, 0x40, ((s32)0));
    fn_80189FBC(0x17, 0x40, ((s32)0));
    fn_80189FBC(0x1C, 0x40, ((s32)0));
    fn_80189FBC(0x1D, 0x40, ((s32)0));
    fn_80189FBC(0x1E, 0x40, ((s32)0));
    return fn_80189FBC(0x1F, 0x40, ((s32)0));
}
