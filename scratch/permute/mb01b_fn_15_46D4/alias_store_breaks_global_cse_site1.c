#include "types.h"

extern void fn_15_4950();
extern void fn_15_4958();
extern void fn_15_4984();
extern void fn_15_49CC();
extern void fn_15_4A50();
extern void fn_15_4C3C();
extern void fn_15_4D3C();
extern void fn_15_4D94();
extern void fn_15_4DDC();
__declspec(section ".data") extern M2C_UNK lbl_15_data_0;
__declspec(section ".data") extern const f32 lbl_15_rodata_C0;
__declspec(section ".data") extern const f32 lbl_15_rodata_EC;
extern M2C_UNK lbl_802B2900;

void fn_15_46D4(s32 arg0, s8 arg1) {
    s32 *temp_r3_3;
    s32 *temp_r3_4;
    s32 temp_r29;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 temp_ret_2;
    void *temp_r7;
    void *temp_r9;
    s32 phi_r0;
    s32 phi_r0_2;
    u32 b0;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x110);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 4U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
        fn_8001F4C0((void *) temp_r3, 0x3E8);
        temp_r29 = (arg1 * 4) & 0xC;
        M2C_FIELD(temp_r3, s16 *, 0xE4) = 0;
        M2C_FIELD(temp_r3, s16 *, 0xDC) = fn_80067D2C(*((u8 *)&lbl_15_data_0 + 0x114 + temp_r29), temp_r3, 0U, temp_r3 + 0x40, 0x1801U);
        M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x2000);
        M2C_FIELD(temp_r3, M2C_UNK **, 0xC4) = (int *) (&fn_15_4950);
        M2C_FIELD(temp_r3, s8 *, 0xCC) = 0x10;
        M2C_FIELD(temp_r3, s32 *, 0xA8) = (s32) *((u8 *)&lbl_15_data_0 + 0x104 + temp_r29);
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) lbl_15_rodata_C0;
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) lbl_15_rodata_C0;
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) lbl_15_rodata_C0;
        if ((arg1 > 3) != 0) {
            M2C_FIELD(temp_r3, s32 *, 0x98) = 0x8000;
        }
        temp_r7 = M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x10), void **, 0x10);
        M2C_FIELD(temp_r7, s32 *, 0x13C) = (s32) (M2C_FIELD(temp_r7, s32 *, 0x13C) + M2C_FIELD(temp_r3, s16 *, 0xDE));
        temp_r9 = M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x10), void **, 0x10);
        M2C_FIELD(temp_r9, s32 *, 0x140) = (s32) (M2C_FIELD(temp_r9, s32 *, 0x140) + M2C_FIELD(temp_r3, s16 *, 0xE0));
        M2C_FIELD(temp_r3, f32 *, 0x100) = (f32) lbl_15_rodata_EC;
        M2C_FIELD(temp_r3, s8 *, 0x104) = arg1;
        M2C_FIELD(temp_r3, s8 *, 0x105) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x106) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x107) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x108) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x109) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x10A) = 0;
        temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x110);
        *((s32 *) &temp_r3_2) = temp_ret_2;
        if (temp_r3_2 != 0) {
            fn_8002010C(temp_r3_2, 4U, (*( f32 *)(void *)&(temp_ret_2)), ((s32)0));
            M2C_FIELD(temp_r3_2, s16 *, 0xE4) = 0;
            M2C_FIELD(temp_r3_2, M2C_UNK **, 0xC4) = (int *) (&fn_15_4C3C);
            M2C_FIELD(temp_r3_2, s32 *, 0xA8) = 0;
            M2C_FIELD(temp_r3_2, f32 *, 0x80) = (f32) *((u8 *)&lbl_15_data_0 + 0xC4 + temp_r29);
            M2C_FIELD(temp_r3_2, f32 *, 0x84) = (f32) lbl_15_rodata_C0;
            M2C_FIELD(temp_r3_2, f32 *, 0x88) = (f32) lbl_15_rodata_C0;
            M2C_FIELD(temp_r3_2, s32 *, 0x98) = 0;
            M2C_FIELD(temp_r3_2, s32 *, 0x94) = 0;
            M2C_FIELD(temp_r3_2, s32 *, 0x90) = 0;
            M2C_FIELD(temp_r3_2, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_2, u8 *, 0xB0) | 0x80);
            M2C_FIELD(temp_r3_2, s32 **, 0x100) = NULL;
            temp_r3_3 = M2C_FIELD(temp_r3_2, s32 **, 0x100);
            if (temp_r3_3 != NULL) {
                phi_r0 = *temp_r3_3;
            } else {
                phi_r0 = -1;
            }
            M2C_FIELD(temp_r3_2, s32 *, 0x104) = phi_r0;
            M2C_FIELD(temp_r3_2, s32 **, 0x108) = NULL;
            temp_r3_4 = M2C_FIELD(temp_r3_2, s32 **, 0x108);
            if (temp_r3_4 != NULL) {
                phi_r0_2 = *temp_r3_4;
            } else {
                phi_r0_2 = -1;
            }
            M2C_FIELD(temp_r3_2, s32 *, 0x10C) = phi_r0_2;
            M2C_FIELD(temp_r3_2, M2C_UNK **, 0x20) = (int *) (&fn_15_4DDC);
            M2C_FIELD(temp_r3_2, M2C_UNK **, 0x24) = (int *) (&fn_15_4D94);
            M2C_FIELD(temp_r3_2, s32 *, 0x2C) = 0;
            M2C_FIELD(temp_r3_2, M2C_UNK **, 0x28) = (int *) (&fn_15_4D3C);
            M2C_FIELD(temp_r3_2, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_2, u16 *, 6) & 0xFFFE);
        }
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_15_4A50);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x24) = (int *) (&fn_15_49CC);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_15_4984);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_15_4958);
    }
}
