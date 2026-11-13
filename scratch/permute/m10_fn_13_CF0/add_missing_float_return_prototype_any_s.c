#include "types.h"

M2C_UNK fn_13_28E4(u32);                            /* extern */
M2C_UNK fn_80019C7C();                              /* extern */
M2C_UNK fn_800C29C4();                              /* extern */
extern void fn_13_234();
__declspec(section ".data") extern M2C_UNK lbl_13_data_0;
__declspec(section ".data") extern M2C_UNK lbl_13_rodata_110;
extern M2C_UNK lbl_802A2B50;
extern M2C_UNK lbl_802A2B60;
extern u8 lbl_802A2D20;
extern M2C_UNK lbl_802B2900;

void fn_13_CF0(void * __restrict arg0) {
    void *self = arg0;
    s32 *var_r29;
    s32 var_r0;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_ret;
    u32 temp_ret_2;

    fn_80019C7C();
    fn_80162610(0);
    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, 0, -1, 0x38);
    if (temp_r3 != 0) {
        M2C_FIELD(self, u32 *, 0x44) = temp_r3;
        fn_8003E968((u32) self, temp_r3);
        fn_801075BC((s32) self);
        fn_800A9984(self, (s32) temp_r3);
        fn_8008D8A8(temp_r3, (u32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E), M2C_BITWISE(f32, fn_80032DF8((s32) temp_r3)), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_80092358(temp_r3);
        fn_80073084(temp_r3, (u32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E));
        fn_13_28E4(temp_r3);
        fn_80057378(M2C_FIELD(&lbl_802A2B60, u32 *, 0x180));
        fn_801101BC((s32) temp_r3);
        fn_80105758((s32) temp_r3);
        M2C_FIELD(&lbl_802A2B60, u8 *, 0x15) = (u8) lbl_802A2D20;
        M2C_FIELD(&lbl_802A2B60, u32 *, 0x188) = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x38);
        M2C_FIELD(&lbl_802A2B60, s32 *, 0) = 0;
  /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
  temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x38);
   temp_r3_2 = temp_ret;
        if ((temp_r3_2 != 0) && ((s8) lbl_802A2D20 >= 0)) {
            fn_8001D458(0, (s32) (u32) (u64) temp_ret, ((s32)0));
            M2C_FIELD(&lbl_802A2B60, u8 *, 0x15) = (u8) lbl_802A2D20;
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) == 2) {
  var_r29 = (int *) (fn_80055430((s32) M2C_FIELD(&lbl_802A2B60, u32 *, 0x188), 0));
                 var_r0 = 0;
            } else {
                var_r29 = (int *) (fn_80055430((s32) M2C_FIELD(&lbl_802A2B60, u32 *, 0x188), 1));
                temp_ret_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) var_r29, -1, 0xD0);
                temp_r3_3 = temp_ret_2;
                if (temp_r3_3 != 0) {
                    fn_8002010C(temp_r3_3, 1U, M2C_BITWISE(f32, temp_ret_2), ((s32)0));
                    M2C_FIELD(temp_r3_3, M2C_UNK **, 0x20) = (int *) (&fn_13_234);
                    M2C_FIELD(temp_r3_3, s32 *, 0xA8) = 0x1F96;
                    M2C_FIELD(temp_r3_3, f32 *, 0x80) = (f32) M2C_FIELD(&lbl_13_data_0, f32 *, 0);
                    M2C_FIELD(temp_r3_3, f32 *, 0x84) = (f32) M2C_FIELD(&lbl_13_data_0, f32 *, 4);
                    M2C_FIELD(temp_r3_3, f32 *, 0x88) = (f32) M2C_FIELD(&lbl_13_data_0, f32 *, 8);
                    M2C_FIELD(temp_r3_3, s32 *, 0x90) = (s32) M2C_FIELD(&lbl_802A2B50, s32 *, 0);
                    M2C_FIELD(temp_r3_3, s32 *, 0x94) = (s32) M2C_FIELD(&lbl_802A2B50, s32 *, 4);
                    M2C_FIELD(temp_r3_3, s32 *, 0x98) = (s32) M2C_FIELD(&lbl_802A2B50, s32 *, 8);
                    M2C_FIELD(temp_r3_3, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3_3, u8 *, 0xB0) | 0x80);
                    M2C_FIELD(temp_r3_3, s32 **, 0xC0) = var_r29;
                    if (var_r29 != NULL) {
                        M2C_FIELD(temp_r3_3, s32 *, 0xC4) = (s32) *var_r29;
                    }
                }
                var_r0 = 1;
            }
            fn_80040EFC(0, fn_80079250(temp_r3_2, 0U, 0U, (u32) ((u8 *)&lbl_13_rodata_110 + (var_r0 * 0xC)), (u32) &lbl_802A2B50, (u32) var_r29));
        }
        M2C_FIELD(&lbl_802A2B60, u32 *, 0x17C) = temp_r3_2;
        fn_80029108((s32) temp_r3);
        fn_80028FCC((s32) temp_r3);
        fn_80020838((s32) temp_r3);
        fn_800A2164(0xA0, 0xA0);
        fn_800A1878((s32) self);
        fn_800A9904((s32) temp_r3, 0);
        fn_80072F98(temp_r3, (u32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E));
        fn_800F4F34(M2C_BITWISE(f32, fn_800A16BC(temp_r3)), ((s32)0), ((s32)0));
        fn_800D35D0((s32) temp_r3, 0x2EE, 1);
        fn_800D134C(fn_800D35B8(), (s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E));
        fn_800EB2E4(temp_r3);
        fn_800A9904((s32) temp_r3, 1);
        fn_80101D0C((s32) temp_r3);
        fn_800369CC((s32) temp_r3);
        fn_800B16D4(temp_r3, M2C_BITWISE(f32, fn_80115BB8((s32) temp_r3)), ((s32)0), ((s32)0));
        fn_800C29C4();
        fn_8008FEF8((void *) temp_r3, (s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E));
    }
}
