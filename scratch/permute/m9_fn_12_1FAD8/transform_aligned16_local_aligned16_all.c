#include "types.h"

M2C_UNK fn_8001D1FC(s16, M2C_UNK, f32 *, f32 *, f32 *, f32, f32, f32); /* extern */
__declspec(section ".data") extern const f32 lbl_12_rodata_D54;
__declspec(section ".data") extern f32 lbl_12_rodata_D58;
__declspec(section ".data") extern f32 lbl_12_rodata_D84;
__declspec(section ".data") extern f32 lbl_12_rodata_D88;
__declspec(section ".data") extern f32 lbl_12_rodata_D8C;
__declspec(section ".data") extern f32 lbl_12_rodata_D90;
__declspec(section ".data") extern f32 lbl_12_rodata_D94;
__declspec(section ".data") extern f32 lbl_12_rodata_D98;
extern f32 lbl_80385B00;

s32 fn_12_1FAD8(void *arg0, void *arg1, s32 arg2) {
    s16 __attribute__((aligned(16))) temp_r3_2;
    s16 __attribute__((aligned(16))) temp_r3_3;
    s32 __attribute__((aligned(16))) temp_r3_4;
    s32 __attribute__((aligned(16))) temp_r4;
    u32 __attribute__((aligned(16))) temp_r3;

    if ((u8) M2C_FIELD(arg1, u8 *, 0x2A) == 5) {
        return 0;
    }
    temp_r3 = fn_8001EEC0((u32) arg1, (u32) arg1);
    if ((M2C_FIELD(arg0, s16 *, 0x1AE) == 0) && (M2C_FIELD(arg0, s16 *, 0xDE) > 0) && (M2C_FIELD(arg0, s8 *, 0x188) != 0)) {
        M2C_FIELD(arg0, u16 *, 0xE2) = (u16) (M2C_FIELD(arg0, u16 *, 0xE2) + temp_r3);
        M2C_FIELD(arg0, s16 *, 0xDE) = (s16) (M2C_FIELD(arg0, s16 *, 0xDE) - temp_r3);
        M2C_FIELD(arg0, f32 *, 0xE8) = (f32) lbl_12_rodata_D54;
        fn_800EB088(arg2 + 8, (u32) M2C_FIELD(arg1, u8 *, 0x2A), 5U, 0U);
        fn_80091E9C(0x36U, 0U, 0U, 0U, lbl_12_rodata_D54, lbl_12_rodata_D58);
        temp_r4 = M2C_FIELD(arg0, s16 *, 0xDE);
        if ((s16) temp_r4 <= 0) {
            M2C_FIELD(arg0, s16 *, 0xDE) = 0;
            fn_80020FD4((u32) arg0);
            M2C_FIELD(arg0, s16 *, 0x13A) = (s16) ((lbl_12_rodata_D84 * lbl_80385B00) + (f32) M2C_FIELD(arg0, s16 *, 0x13A));
            M2C_FIELD(arg0, s16 *, 0x136) = (s16) ((lbl_12_rodata_D88 * lbl_80385B00) + (f32) M2C_FIELD(arg0, s16 *, 0x136));
            temp_r3_2 = (s16) ((lbl_12_rodata_D8C * lbl_80385B00) + (f32) M2C_FIELD(arg0, s16 *, 0x138));
            M2C_FIELD(arg0, s16 *, 0x138) = temp_r3_2;
            M2C_FIELD(arg0, s16 *, 0x192) = 7;
            M2C_FIELD(arg0, s32 *, 0x19C) = 0x25800;
            fn_8001D1FC(temp_r3_2, 7, &lbl_12_rodata_D8C, &lbl_80385B00, &lbl_12_rodata_D84, lbl_80385B00, lbl_12_rodata_D8C, lbl_12_rodata_D88);
        } else {
            temp_r3_3 = M2C_FIELD(arg0, s16 *, 0x1AA);
            if ((temp_r4 <= temp_r3_3) != 0) {
                M2C_FIELD(arg0, s16 *, 0x1AA) = (s16) (temp_r3_3 - 0x9C4);
                if (M2C_FIELD(arg0, s16 *, 0x1AA) < 0) {
                    M2C_FIELD(arg0, s16 *, 0x1AA) = 0;
                }
                temp_r3_4 = (s32) (lbl_12_rodata_D90 * lbl_80385B00);
                if (M2C_FIELD(arg0, s32 *, 0x1A4) & 0x1000) {
                    M2C_FIELD(arg0, s16 *, 0x13A) = (s16) (M2C_FIELD(arg0, s16 *, 0x13A) + temp_r3_4);
                } else {
                    M2C_FIELD(arg0, s16 *, 0x13A) = (s16) (M2C_FIELD(arg0, s16 *, 0x13A) - temp_r3_4);
                }
                M2C_FIELD(arg0, s16 *, 0x136) = (s16) (M2C_FIELD(arg0, s16 *, 0x136) + (s32) (lbl_12_rodata_D94 * lbl_80385B00));
                M2C_FIELD(arg0, s16 *, 0x192) = 6;
                M2C_FIELD(arg0, s32 *, 0x19C) = 0x3C00;
            } else {
                M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((lbl_80385B00 * ((f32) (fn_80015AFC(4U) - 0x80) * lbl_12_rodata_D98)) + M2C_FIELD(arg0, f32 *, 0x10C));
                M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((lbl_80385B00 * ((f32) (fn_80015AFC(4U) - 0x80) * lbl_12_rodata_D98)) + M2C_FIELD(arg0, f32 *, 0x110));
            }
        }
    }
    return 0;
}
