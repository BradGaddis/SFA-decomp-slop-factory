#include "types.h"

typedef struct S_fn_15_46D4_0 {
    s32 f_000;
    u8 pad_004[0x2];
    u16 f_006;
    u8 pad_008[0x8];
    u8 * f_010;
    u8 pad_014[0xC];
    s32 f_020;
    s32 f_024;
    s32 f_028;
    s32 f_02C;
    u8 pad_030[0x50];
    f32 f_080;
    f32 f_084;
    f32 f_088;
    u8 pad_08C[0x4];
    s32 f_090;
    s32 f_094;
    s32 f_098;
    u8 pad_09C[0xC];
    s32 f_0A8;
    u8 pad_0AC[0x4];
    u8 f_0B0;
    u8 pad_0B1[0x13];
    s32 f_0C4;
    u16 f_0C8;
    u8 pad_0CA[0x2];
    u8 f_0CC;
    u8 pad_0CD[0xF];
    u16 f_0DC;
    s16 f_0DE;
    s16 f_0E0;
    u8 pad_0E2[0x2];
    u16 f_0E4;
    u8 pad_0E6[0x1A];
    u8 * f_100;
    s32 f_104;
    u8 * f_108;
    s32 f_10C;
} S_fn_15_46D4_0;
typedef struct S_fn_15_46D4_1 {
    f32 f_000;
} S_fn_15_46D4_1;
extern void fn_8001F4C0(void *, u16);
extern const f32 lbl_15_rodata_C0;
extern u8 lbl_15_data_0[];
extern u8 lbl_15_rodata_EC[];
extern u8 lbl_802B2900[];
extern void fn_15_4A50(s32, f32, f32, f32);
extern void fn_15_4C3C(s32, s32, s32, f32, f32);
extern void fn_15_4DDC(s32, f32, f32);

    extern M2C_UNK fn_15_4984;
    extern M2C_UNK fn_15_49CC;
    extern M2C_UNK fn_15_4958;
    extern M2C_UNK fn_15_4D3C;
    extern M2C_UNK fn_15_4D94;
    extern M2C_UNK fn_15_4950;
s32 fn_15_46D4(S_fn_15_46D4_0 * __restrict arg0, S_fn_15_46D4_1 * __restrict arg1) {
    S_fn_15_46D4_0 *self = arg0;
    s32 *temp_r3_2;
    s32 *temp_r3_3;
    s32 temp_r29;
    s32 var_r0;
    s32 var_r0_2;
    u32 temp_r27;
    u32 temp_r3;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r3;
    void *temp_r7;
    void *temp_r9;

    temp_ret = fn_8003D1D4((u32) lbl_802B2900, (u32) self, -1U, 0x110U);
    var_r3 = temp_ret;
    temp_r27 = var_r3;
    if (temp_r27 != 0) {
        fn_8002010C(var_r3, 4U, M2C_BITWISE(f32, temp_ret));
        fn_8001F4C0((void *) temp_r27, 0x3E8U);
        temp_r29 = ((s32) arg1 * 4) & 0xC;
        M2C_FIELD(temp_r27, s16 *, 0xE4) = 0;
        M2C_FIELD(temp_r27, s16 *, 0xDC) = fn_80067D2C((lbl_15_data_0 + 0x114)[temp_r29], temp_r27, 0U, temp_r27 + 0x40, 0x1801U);
        M2C_FIELD(temp_r27, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r27, u16 *, 0xC8) | 0x2000);
        M2C_FIELD(temp_r27, M2C_UNK **, 0xC4) = &fn_15_4950;
        M2C_FIELD(temp_r27, s8 *, 0xCC) = 0x10;
        M2C_FIELD(temp_r27, s32 *, 0xA8) = (s32) (lbl_15_data_0 + 0x104)[temp_r29];
        M2C_FIELD(temp_r27, f32 *, 0x80) = (f32) lbl_15_rodata_C0;
        M2C_FIELD(temp_r27, f32 *, 0x84) = (f32) lbl_15_rodata_C0;
        M2C_FIELD(temp_r27, f32 *, 0x88) = (f32) lbl_15_rodata_C0;
        if ((int) (u32) arg1 > 3) {
            M2C_FIELD(temp_r27, s32 *, 0x98) = 0x8000;
        }
        temp_r7 = M2C_FIELD(M2C_FIELD(temp_r27, void **, 0x10), void **, 0x10);
        M2C_FIELD(temp_r7, s32 *, 0x13C) = (s32) (M2C_FIELD(temp_r7, s32 *, 0x13C) + M2C_FIELD(temp_r27, s16 *, 0xDE));
        temp_r9 = M2C_FIELD(M2C_FIELD(temp_r27, void **, 0x10), void **, 0x10);
        M2C_FIELD(temp_r9, s32 *, 0x140) = (s32) (M2C_FIELD(temp_r9, s32 *, 0x140) + M2C_FIELD(temp_r27, s16 *, 0xE0));
        M2C_FIELD(temp_r27, f32 *, 0x100) = (f32) *lbl_15_rodata_EC;
        M2C_FIELD(temp_r27, s8 *, 0x104) = (s8) arg1;
        M2C_FIELD(temp_r27, s8 *, 0x105) = 0;
        M2C_FIELD(temp_r27, s8 *, 0x106) = 0;
        M2C_FIELD(temp_r27, s8 *, 0x107) = 0;
        M2C_FIELD(temp_r27, s8 *, 0x108) = 0;
        M2C_FIELD(temp_r27, s8 *, 0x109) = 0;
        M2C_FIELD(temp_r27, s8 *, 0x10A) = 0;
        temp_ret_2 = fn_8003D1D4((u32) lbl_802B2900, temp_r27, -1U, 0x110U);
        temp_r3 = temp_ret_2;
        if (temp_r3 != 0) {
            fn_8002010C(temp_r3, 4U, M2C_BITWISE(f32, temp_ret_2));
            M2C_FIELD(temp_r3, s16 *, 0xE4) = 0;
            M2C_FIELD(temp_r3, void (**)(s32, s32, s32, f32, f32), 0xC4) = fn_15_4C3C;
            M2C_FIELD(temp_r3, s32 *, 0xA8) = 0;
            M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) (lbl_15_data_0 + 0xC4)[temp_r29];
            M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) lbl_15_rodata_C0;
            M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) lbl_15_rodata_C0;
            M2C_FIELD(temp_r3, s32 *, 0x98) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x94) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x90) = 0;
            M2C_FIELD(temp_r3, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3, u8 *, 0xB0) | 0x80);
            M2C_FIELD(temp_r3, s32 **, 0x100) = NULL;
            temp_r3_2 = M2C_FIELD(temp_r3, s32 **, 0x100);
            if (temp_r3_2 != NULL) {
                var_r0 = *temp_r3_2;
            } else {
                var_r0 = -1;
            }
            M2C_FIELD(temp_r3, s32 *, 0x104) = var_r0;
            M2C_FIELD(temp_r3, s32 **, 0x108) = NULL;
            temp_r3_3 = M2C_FIELD(temp_r3, s32 **, 0x108);
            if (temp_r3_3 != NULL) {
                var_r0_2 = *temp_r3_3;
            } else {
                var_r0_2 = -1;
            }
            M2C_FIELD(temp_r3, s32 *, 0x10C) = var_r0_2;
            M2C_FIELD(temp_r3, void (**)(s32, f32, f32), 0x20) = fn_15_4DDC;
            M2C_FIELD(temp_r3, M2C_UNK **, 0x24) = &fn_15_4D94;
            M2C_FIELD(temp_r3, s32 *, 0x2C) = 0;
            M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = &fn_15_4D3C;
            M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) & 0xFFFE);
        }
        M2C_FIELD(temp_r27, void (**)(s32, f32, f32, f32), 0x20) = fn_15_4A50;
        var_r3 = (u32) &fn_15_4958;
        M2C_FIELD(temp_r27, M2C_UNK **, 0x24) = &fn_15_49CC;
        M2C_FIELD(temp_r27, M2C_UNK **, 0x2C) = &fn_15_4984;
        M2C_FIELD(temp_r27, u32 *, 0x28) = (u32) &fn_15_4958;
    }
    return (s32) var_r3;
}
