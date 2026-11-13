#include "types.h"
extern u32 fn_801D12D8();
extern u32 fn_801D12D8();
extern u32 fn_801D12D8();
extern u32 fn_801D12D8();

s32 fn_8001CDA4();                                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80223560;
__declspec(section ".data") extern M2C_UNK lbl_8022A350;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802BD0B0;
__declspec(section ".data") extern M2C_UNK lbl_802BD0D8;
extern f32 lbl_80385B00;
extern s32 lbl_80385B04;
extern u32 lbl_80385B30;
extern u32 lbl_80385B34;
extern s32 lbl_80385DCC;
extern f32 lbl_80385DE0;
extern s32 lbl_80385DE4;
extern u8 lbl_80385E30;
extern f32 lbl_80385E34;
extern s32 lbl_80385E38;
extern s32 lbl_80385E44;
extern s16 lbl_80385E6A;
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387DEC;
extern const f32 lbl_80387E28;
extern const f32 lbl_80387E68;
extern const f32 lbl_80387EC8;
extern const f32 lbl_80387FA8;
extern const f32 lbl_80387FAC;
extern const f32 lbl_80387FB0;
extern f32 lbl_80387FB4;
extern f32 lbl_80387FB8;

u32 fn_80071288(f32 farg0, f32 farg1, f32 farg2) {
    M2C_UNK (*temp_r12)();
    f32 temp_f2;
    f32 temp_f3;
    f32 var_f2;
    u32 var_r5;

    if ((s32) lbl_80385E44 == 0) {
        if (fn_8001CDA4() == 0) {
            var_r5 = lbl_80385B30;
            if ((u32) lbl_80385B34 > var_r5) {
                var_r5 = lbl_80385B34;
            }
            var_f2 = (lbl_80387EC8 * (f32) var_r5) / (f32) (*(u32 *)0x800000F8 / 240);
            if (lbl_80385B00 > lbl_80387DE8) {
                var_f2 -= lbl_80387E68;
            }
            temp_f3 = var_f2 - lbl_80387FA8;
            if ((temp_f3 > lbl_80387DEC) && (lbl_80385DE0 > lbl_80387E28)) {
                lbl_80385DE0 = -((lbl_80387FAC * temp_f3) - lbl_80385DE0);
            }
            temp_f2 = lbl_80387FB0 - var_f2;
            if ((temp_f2 > lbl_80387DEC) && (lbl_80385DE0 < lbl_80387FB4)) {
                lbl_80385DE0 += lbl_80387FAC * temp_f2;
            }
            if (lbl_80385DE0 < lbl_80387FB8) {
                lbl_80385DE0 = lbl_80387FB8;
            }
            if (lbl_80385DE0 > lbl_80387FB4) {
                lbl_80385DE0 = lbl_80387FB4;
            }
            lbl_80385E38 = 0;
        } else {
            lbl_80385E38 = 1;
            lbl_80385DE0 = M2C_FIELD(((u8 *)&lbl_80223560 + (M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) * 0x14)), f32 *, 0x10);
        }
    } else {
        lbl_80385E44 -= 1;
        lbl_80385DE0 = lbl_80387DE8;
        lbl_80385E38 = 0;
    }
    if ((s8) lbl_80385E30 != 0) {
        M2C_FIELD(&lbl_802BD0B0, f32 *, 0) = (f32) lbl_80387DEC;
        M2C_FIELD(&lbl_802BD0D8, s16 *, 0) = 0;
        M2C_FIELD(&lbl_802BD0B0, f32 *, 4) = (f32) lbl_80387DEC;
        M2C_FIELD(&lbl_802BD0D8, s16 *, 2) = 0;
        M2C_FIELD(&lbl_802BD0B0, f32 *, 8) = (f32) lbl_80387DEC;
        M2C_FIELD(&lbl_802BD0D8, s16 *, 4) = 0;
        M2C_FIELD(&lbl_802BD0B0, f32 *, 0xC) = (f32) lbl_80387DEC;
        M2C_FIELD(&lbl_802BD0D8, s16 *, 6) = 0;
        M2C_FIELD(&lbl_802BD0B0, f32 *, 0x10) = (f32) lbl_80387DEC;
        M2C_FIELD(&lbl_802BD0D8, s16 *, 8) = 0;
        M2C_FIELD(&lbl_802BD0B0, f32 *, 0x14) = (f32) lbl_80387DEC;
        M2C_FIELD(&lbl_802BD0D8, s16 *, 0xA) = 0;
        M2C_FIELD(&lbl_802BD0B0, f32 *, 0x18) = (f32) lbl_80387DEC;
        M2C_FIELD(&lbl_802BD0D8, s16 *, 0xC) = 0;
        M2C_FIELD(&lbl_802BD0B0, f32 *, 0x1C) = (f32) lbl_80387DEC;
        M2C_FIELD(&lbl_802BD0D8, s16 *, 0xE) = 0;
        M2C_FIELD(&lbl_802BD0B0, f32 *, 0x20) = (f32) lbl_80387DEC;
        M2C_FIELD(&lbl_802BD0D8, s16 *, 0x10) = 0;
        M2C_FIELD(&lbl_802BD0B0, f32 *, 0x24) = (f32) lbl_80387DEC;
        M2C_FIELD(&lbl_802BD0D8, s16 *, 0x12) = 0;
    }
    temp_r12 = (int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...)) ((int (*)(...))((int (*)(...))((int (*)(...))((int (*)(...))((int (*)(...))((int (*)(...))((int (*)(...))((int (*)(...))((int (*)(...))((int (*)(...))((int (*)(...))((int (*)(...))((int (*)(...))((int (*)(...))((int (*)(...))((int (*)(...))((int (*)(...))(*((u8 *)&lbl_8022A350 + (lbl_80385DCC * 4)))))))))))))))))))))))))))))))))));
    lbl_80385E34 = lbl_80387DE8;
    if (temp_r12 != NULL) {
        temp_r12();
    }
    lbl_80385E30 = 0;
    lbl_80385DE4 += lbl_80385B04;
    lbl_80385E6A = 0;
    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x2D) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) >= 3U)) {
        lbl_80385E6A = 1;
    }
    return (u32) &lbl_802A2B60;
}
