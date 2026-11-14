#include "types.h"
extern u32 fn_800AA8A4();
extern u32 fn_800AA0F4();
extern u32 fn_800AA378();
extern u32 fn_800AB3F4();
extern u32 fn_800AB4D0();

__declspec(section ".data") extern M2C_UNK lbl_8024923C;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u32 lbl_80386040;
extern s8 lbl_8038604D;
extern void lbl_80386068[];
extern const f32 lbl_80388E88;
extern const f32 lbl_80388E8C;
extern const f32 lbl_80388EAC;

u32 fn_800A9E18(u32 arg0, u32 arg1) {
    M2C_UNK *var_r3;
    u8 *temp_r3_7;
    u32 temp_r3;
    u8 var_r4;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_5;
    u8 *temp_r3_6;
    s32 var_ctr;
    u8 *temp_r3_8;

    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = fn_800AB4D0;
        M2C_FIELD(temp_r3, u32 (**)(void *), 0x24) = fn_800AB3F4;
        M2C_FIELD(temp_r3, u32 (**)(u32, f32, f32, f32, f32, f32, f32, f32), 0x2C) = (unsigned int (*)(unsigned int, float, float, float, float, float, float, float))(fn_800AA378);
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x28) = fn_800AA0F4;
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, f32 *, 0x100) = (f32) lbl_80388E88;
        M2C_FIELD(temp_r3, f32 *, 0x104) = (f32) lbl_80388E88;
        M2C_FIELD(temp_r3, f32 *, 0x108) = (f32) lbl_80388EAC;
        M2C_FIELD(temp_r3, f32 *, 0x110) = (f32) lbl_80388E88;
        M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) lbl_80388E8C;
        M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) lbl_80388E88;
        M2C_FIELD(temp_r3, s8 *, 0x8B) = (s8) arg1;
        if ((s8) arg1 < 0) {
            M2C_FIELD(temp_r3, s8 *, 0x75) = 1;
            fn_8008FD50(3, 7);
            goto block_17;
        }
        var_r3 = &lbl_8024923C;
        var_r4 = 0;
        var_ctr = 4;
loop_4:
        if ((s32) arg1 != (s8) M2C_FIELD(var_r3, u8 *, 0)) {
            temp_r3_2 = (unsigned char *)(var_r3 + 0xC);
            var_r4 += 1;
            if ((s32) arg1 != (s8) M2C_FIELD(var_r3, u8 *, 0xC)) {
                temp_r3_3 = temp_r3_2 + 0xC;
                var_r4 += 1;
                if ((s32) arg1 != (s8) M2C_FIELD(temp_r3_2, u8 *, 0xC)) {
                    temp_r3_4 = temp_r3_3 + 0xC;
                    var_r4 += 1;
                    if ((s32) arg1 != (s8) M2C_FIELD(temp_r3_3, u8 *, 0xC)) {
                        temp_r3_5 = temp_r3_4 + 0xC;
                        var_r4 += 1;
                        if ((s32) arg1 != (s8) M2C_FIELD(temp_r3_4, u8 *, 0xC)) {
                            temp_r3_6 = temp_r3_5 + 0xC;
                            var_r4 += 1;
                            if ((s32) arg1 != (s8) M2C_FIELD(temp_r3_5, u8 *, 0xC)) {
                                temp_r3_7 = temp_r3_6 + 0xC;
                                var_r4 += 1;
                                if ((s32) arg1 != (s8) M2C_FIELD(temp_r3_6, u8 *, 0xC)) {
                                    temp_r3_8 = temp_r3_7 + 0xC;
                                    var_r4 += 1;
                                    if ((s32) arg1 != (s8) M2C_FIELD(temp_r3_7, u8 *, 0xC)) {
                                        var_r4 += 1;
                                        if ((s32) arg1 != (s8) M2C_FIELD(temp_r3_8, u8 *, 0xC)) {
                                            var_r3 = (int *)(temp_r3_8 + 0xC + 0xC);
                                            var_r4 += 1;
                                            var_ctr -= 1;
                                            if (var_ctr != 0) {
                                                goto loop_4;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        if (var_r4 >= 0x24U) {
            fn_8003CFD0((u32) &lbl_802B2900, temp_r3);
            return 0U;
        }
        M2C_FIELD(temp_r3, u8 *, 0x8A) = var_r4;
        M2C_FIELD(temp_r3, s8 *, 0x7A) = 1;
        M2C_FIELD(temp_r3, s8 *, 0x7B) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x7D) = 0;
        M2C_FIELD(temp_r3, s32 *, 0xF4) = 0x14;
        M2C_FIELD(temp_r3, s32 *, 0xE0) = 0;
        M2C_FIELD(temp_r3, s32 *, 0xEC) = 0;
        M2C_FIELD(temp_r3, f32 *, 0x11C) = (f32) lbl_80388E8C;
        M2C_FIELD(temp_r3, s32 *, 0xA0) = 2;
        M2C_FIELD(temp_r3, s8 *, 0x8C) = -1;
        lbl_8038604D = 0;
        lbl_80386040 = temp_r3;
        M2C_FIELD(temp_r3, u32 *, 0x38) = fn_800AC854(0U);
        fn_800B0F7C(1);
        fn_800B0F00(1);
        fn_800B0EB0((s32) fn_800AA8A4);
        fn_800AC958(M2C_FIELD(temp_r3, s32 *, 0x50));
        M2C_FIELD(temp_r3, s32 *, 0x50) = (s32) M2C_FIELD(lbl_80386068, s32 *, 0x3C);
        fn_800C3E30((void *) M2C_FIELD(temp_r3, s32 *, 0x50), M2C_ERROR(/* Read from unset register $r4 */));
        fn_8008FD50(3, (s32) (s8) M2C_FIELD(((u8 *)&lbl_8024923C + ((s8) M2C_FIELD(lbl_80386040, u8 *, 0x8A) * 0xC)), u8 *, 1));
block_17:
        M2C_FIELD(&lbl_802A2B60, s8 *, 0x1A8) = 1;
        return temp_r3;
    }
    return 0U;
}
