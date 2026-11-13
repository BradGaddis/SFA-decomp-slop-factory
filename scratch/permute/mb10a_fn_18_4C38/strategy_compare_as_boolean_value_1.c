#include "types.h"

extern void fn_18_52D8();
extern void fn_18_541C();
extern void fn_18_55C4();
extern void fn_18_5DA8();
extern void fn_18_5DF4();
extern void fn_18_5E3C();
extern void *lbl_18_bss_268;
__declspec(section ".data") extern M2C_UNK lbl_18_data_14;
__declspec(section ".data") extern M2C_UNK lbl_18_data_4C0;
__declspec(section ".data") extern f32 lbl_18_rodata_74;
__declspec(section ".data") extern f32 lbl_18_rodata_AC;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

    extern M2C_UNK fn_8003D75C;
void fn_18_4C38(void * __restrict arg0) {
    void *self = arg0;
    f32 temp_f31;
    s16 temp_r29;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r3_3;
    u32 temp_r3_2;
    u32 temp_ret;
    u32 var_r28;
    u8 temp_r25;
    u8 temp_r27;
    u8 temp_r30;
    void *temp_r31;
    void *temp_r3;
    void *temp_r5;
    void *temp_r4;

    temp_r3 = M2C_FIELD(self, void **, 0x100);
    if ((u8) M2C_FIELD(temp_r3, u8 *, 0x108) == 0) {
        temp_r0 = M2C_FIELD(self, s32 *, 0x34);
        if (temp_r0 != 1) {
            if (1 > temp_r0) {
                if ((temp_r0 < 0) != 0) {
                    return;
                }
                if ((u8) M2C_FIELD(temp_r3, u8 *, 0x109) != 0) {
                    M2C_FIELD(self, f32 *, 0x110) = (f32) (lbl_18_rodata_AC * (f32) *((u8 *)&lbl_18_data_4C0 + M2C_FIELD(self, u8 *, 0x105)));
                    M2C_FIELD(self, s32 *, 0x34) = (s32) (M2C_FIELD(self, s32 *, 0x34) + 1);
                }
            }
        } else {
            M2C_FIELD(self, f32 *, 0x110) = (f32) (M2C_FIELD(self, f32 *, 0x110) - lbl_80385B08);
            ((s32)0);
            if (M2C_FIELD(self, f32 *, 0x110) == lbl_18_rodata_74) {
                temp_r27 = M2C_FIELD(self, u8 *, 0x105);
                if (M2C_FIELD(M2C_FIELD(self, void **, 0x100), s32 *, 0x114) & (1 << temp_r27)) {
                    temp_r25 = M2C_FIELD(self, u8 *, 0x104);
                    var_r28 = 0;
                    temp_f31 = M2C_FIELD(self, f32 *, 0x10C);
                    temp_r29 = M2C_FIELD(self, s16 *, 0x108);
                    temp_r30 = M2C_FIELD(self, u8 *, 0x106);
                    temp_r31 = M2C_FIELD(self, void **, 0x10);
                    if ((s32) temp_r25 < 0x13) {
                        temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) self, -1, 0x120);
                        temp_r3_2 = temp_ret;
                        var_r28 = temp_r3_2;
                        if (var_r28) {
                            fn_8002010C(temp_r3_2, 4U, M2C_BITWISE(f32, temp_ret), ((s32)0));
                            M2C_FIELD(var_r28, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8003D75C);
                            M2C_FIELD(var_r28, M2C_UNK **, 0x2C) = (int *) (&fn_18_5DA8);
                            if ((s32) temp_r25 < 0x13) {
                                temp_r4 = (u8 *)&lbl_18_data_14 + (temp_r25 * 0x14);
                                temp_r0_2 = M2C_FIELD(temp_r4, s32 *, 0);
                                if ((temp_r0_2 >= 0) != 0) {
                                    M2C_FIELD(var_r28, s32 *, 0xA8) = temp_r0_2;
                                } else {
                                    M2C_FIELD(var_r28, s32 *, 0xA8) = 0;
                                    M2C_FIELD(var_r28, M2C_UNK **, 0x2C) = NULL;
                                    M2C_FIELD(var_r28, u16 *, 6) = (u16) (M2C_FIELD(var_r28, u16 *, 6) & 0xFFFE);
                                }
                                M2C_FIELD(var_r28, f32 *, 0x80) = (f32) M2C_FIELD(temp_r4, f32 *, 8);
                                M2C_FIELD(var_r28, f32 *, 0x84) = (f32) M2C_FIELD(temp_r4, f32 *, 0xC);
                                M2C_FIELD(var_r28, f32 *, 0x88) = (f32) M2C_FIELD(temp_r4, f32 *, 0x10);
                                M2C_FIELD(var_r28, s32 *, 0x98) = 0;
                                M2C_FIELD(var_r28, s32 *, 0x94) = 0;
                                M2C_FIELD(var_r28, s32 *, 0x90) = 0;
                                M2C_FIELD(var_r28, u8 *, 0xB0) = (u8) (M2C_FIELD(var_r28, u8 *, 0xB0) | 0x80);
                                temp_r3_3 = M2C_FIELD(temp_r4, s32 *, 4);
                                if (temp_r3_3 >= 0) {
                                    if (temp_r3_3 == 0x20D) {
                                        M2C_FIELD(var_r28, s16 *, 0xDC) = fn_80067D2C((u32) temp_r3_3, var_r28, 0U, var_r28 + 0x40, 0x1002U);
                                    } else {
                                        M2C_FIELD(var_r28, s16 *, 0xDC) = fn_80067D2C((u32) temp_r3_3, var_r28, 0U, var_r28 + 0x40, 0x19FFU);
                                        M2C_FIELD(var_r28, u16 *, 0xC8) = (u16) (M2C_FIELD(var_r28, u16 *, 0xC8) | 0x2000);
                                    }
                                    M2C_FIELD(var_r28, M2C_UNK **, 0x28) = (int *) (&fn_18_5E3C);
                                } else {
                                    M2C_FIELD(var_r28, s16 *, 0xDC) = -1;
                                }
                                M2C_FIELD(var_r28, M2C_UNK **, 0xC4) = (int *) (&fn_18_5DF4);
                                M2C_FIELD(var_r28, s8 *, 0xCC) = 0x11;
                            }
                        }
                    }
                    if (var_r28 != 0) {
                        M2C_FIELD(var_r28, s8 *, 0xAC) = 2;
                        fn_8001F4C0((void *) var_r28, (s32) (u16) M2C_FIELD(lbl_18_bss_268, s32 *, 4));
                        M2C_FIELD(var_r28, s16 *, 0xE4) = (s16) M2C_FIELD(lbl_18_bss_268, s32 *, 8);
                        M2C_FIELD(var_r28, M2C_UNK **, 0xC4) = (int *) (&fn_18_52D8);
                        M2C_FIELD(var_r28, s32 *, 0x100) = (s32) M2C_FIELD(temp_r31, s32 *, 0x10);
                        M2C_FIELD(var_r28, void **, 0x104) = temp_r31;
                        M2C_FIELD(var_r28, u8 *, 0x108) = temp_r27;
                        M2C_FIELD(var_r28, u8 *, 0x109) = temp_r30;
                        M2C_FIELD(var_r28, s16 *, 0x10A) = temp_r29;
                        M2C_FIELD(var_r28, f32 *, 0x10C) = temp_f31;
                        M2C_FIELD(var_r28, s8 *, 0x118) = 0;
                        M2C_FIELD(var_r28, M2C_UNK **, 0x20) = (int *) (&fn_18_55C4);
                        M2C_FIELD(var_r28, M2C_UNK **, 0x2C) = (int *) (&fn_18_541C);
                    }
                    temp_r5 = M2C_FIELD(self, void **, 0x100);
                    M2C_FIELD(temp_r5, s32 *, 0x114) = (s32) (M2C_FIELD(temp_r5, s32 *, 0x114) & ~(1 << M2C_FIELD(self, u8 *, 0x105)));
                }
                M2C_FIELD(self, s32 *, 0x34) = 0;
            }
        }
    }
}
