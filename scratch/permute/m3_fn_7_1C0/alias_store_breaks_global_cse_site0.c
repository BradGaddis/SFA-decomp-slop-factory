#include "types.h"

extern void fn_7_1808();
extern void fn_7_1944();
extern void fn_7_1AE4();
__declspec(section ".data") extern u32 lbl_7_bss_0;
__declspec(section ".data") extern u8 lbl_7_bss_4;
__declspec(section ".data") extern M2C_UNK lbl_7_data_18C;
__declspec(section ".data") extern f32 lbl_7_rodata_7C;
__declspec(section ".data") extern f32 lbl_7_rodata_80;
extern M2C_UNK lbl_802B2900;

    extern M2C_UNK fn_8009FA0C;
void fn_7_1C0(s32 arg0) {
    M2C_UNK *var_r5;
    s32 var_ctr;
    s32 var_ctr_2;
    u16 temp_r4;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_ret;
    u32 var_r6;
    u8 *var_r5_2;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x348);
    *((s32 *) &temp_r3) = temp_ret;
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_7_1AE4);
        M2C_FIELD(temp_r3, void (**)(void *), 0x24) = (void (*)(void *)) (fn_8009FA0C);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_7_1944);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_7_1808);
        temp_r4 = M2C_FIELD(temp_r3, u16 *, 6) | 1;
        M2C_FIELD(temp_r3, u16 *, 6) = temp_r4;
        M2C_FIELD(temp_r3, s32 *, 0x34) = 0x15;
        fn_80177C48(temp_r3, (u32) temp_r4, (u32) &fn_7_1944, (*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0));
        fn_80177DE8(0, 1);
        fn_80177E2C(0, 1);
        fn_80177EC8(0, (s32) &lbl_7_rodata_7C, ((s32)0), ((s32)0), ((s32)0));
        fn_80177EF0(0, (s32) &lbl_7_rodata_7C, ((s32)0), ((s32)0), ((s32)0));
        fn_80177E7C(0, (s32) &lbl_7_rodata_80, ((s32)0), ((s32)0));
        fn_80177F18(0, 0x40);
        M2C_FIELD(temp_r3, u8 *, 0xA4) = (u8) lbl_7_bss_4;
        *((s32 *) &lbl_7_bss_0) = temp_r3;
        temp_r3_2 = fn_8003D1D4((s32) &lbl_802B2900, 0, -1, 0x240);
        if (temp_r3_2 != 0) {
            M2C_FIELD(temp_r3, u32 *, 0x64) = temp_r3_2;
        }
        temp_r3_3 = fn_8003D1D4((s32) &lbl_802B2900, 0, -1, 0x240);
        if (temp_r3_3 != 0) {
            M2C_FIELD(temp_r3, u32 *, 0x68) = temp_r3_3;
        }
        var_r5 = &lbl_7_data_18C;
        var_r6 = 0;
        var_ctr = 3;
        do {
            M2C_FIELD(var_r5, s8 *, 2) = 0;
            var_r6 += 0x18;
            M2C_FIELD(var_r5, s8 *, 5) = 0;
            M2C_FIELD(var_r5, s8 *, 8) = 0;
            M2C_FIELD(var_r5, s8 *, 0xB) = 0;
            M2C_FIELD(var_r5, s8 *, 0xE) = 0;
            M2C_FIELD(var_r5, s8 *, 0x11) = 0;
            M2C_FIELD(var_r5, s8 *, 0x14) = 0;
            M2C_FIELD(var_r5, s8 *, 0x17) = 0;
            M2C_FIELD(var_r5, s8 *, 0x1A) = 0;
            M2C_FIELD(var_r5, s8 *, 0x1D) = 0;
            M2C_FIELD(var_r5, s8 *, 0x20) = 0;
            M2C_FIELD(var_r5, s8 *, 0x23) = 0;
            M2C_FIELD(var_r5, s8 *, 0x26) = 0;
            M2C_FIELD(var_r5, s8 *, 0x29) = 0;
            M2C_FIELD(var_r5, s8 *, 0x2C) = 0;
            M2C_FIELD(var_r5, s8 *, 0x2F) = 0;
            M2C_FIELD(var_r5, s8 *, 0x32) = 0;
            M2C_FIELD(var_r5, s8 *, 0x35) = 0;
            M2C_FIELD(var_r5, s8 *, 0x38) = 0;
            M2C_FIELD(var_r5, s8 *, 0x3B) = 0;
            M2C_FIELD(var_r5, s8 *, 0x3E) = 0;
            M2C_FIELD(var_r5, s8 *, 0x41) = 0;
            M2C_FIELD(var_r5, s8 *, 0x44) = 0;
            M2C_FIELD(var_r5, s8 *, 0x47) = 0;
            var_r5 += 0x48;
            var_ctr -= 1;
        } while (var_ctr != 0);
        var_r5_2 = (u8 *)&lbl_7_data_18C + (3 * var_r6);
        var_ctr_2 = 0x4C - var_r6;
        if (var_r6 < 0x4CU) {
            do {
                M2C_FIELD(var_r5_2, s8 *, 2) = 0;
                var_r5_2 += 3;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
    }
}
