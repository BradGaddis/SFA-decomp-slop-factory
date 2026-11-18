#include "types.h"
extern u32 saved_reg_lr;

__declspec(section ".data") extern M2C_UNK lbl_80217BC0;
__declspec(section ".data") extern s32 lbl_80358BFC;
extern void *lbl_80358C00;
__declspec(section ".data") extern s32 lbl_80358C04;
__declspec(section ".data") extern M2C_UNK lbl_80358D30;
__declspec(section ".data") extern u32 lbl_80359570;
__declspec(section ".data") extern u32 lbl_80359574;

u32 fn_801A6994(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    s16 *var_r26;
    s16 temp_r6;
    s32 *var_r25;
    s32 temp_r0_2;
    s32 temp_r0_4;
    s32 temp_r26;
    s32 var_r25_2;
    s32 var_r3_2;
    s32 var_r8;
    s32 var_r8_2;
    s8 var_r27;
    s8 var_r3;
    u32 temp_r0;
    u32 temp_r0_3;
    u32 temp_r4;
    u32 temp_r4_2;
    u32 temp_r6_2;
    u32 temp_r6_3;
    u32 var_ctr;
    u32 var_r3_3;
    u8 *temp_r29;
    void *temp_r7;
    void *temp_r7_2;
    u8 *var_r30;
    u8 *var_r31;

    var_r31 = NULL;
    var_r26 = NULL;
    var_r30 = NULL;
    var_r25 = NULL;
    if ((s32) arg0 != (s32) lbl_80358BFC) {
        fn_8019EA08((u32) ((u8 *)&lbl_80217BC0 + 0x430));
        return -3U;
    }
    if ((void *) lbl_80358C00 == NULL) {
        fn_8019EA08((u32) ((u8 *)&lbl_80217BC0 + 0x74));
        var_r3 = -3;
    } else {
        var_r3 = (s8) M2C_FIELD(lbl_80358C00, u8 *, 1);
    }
    var_r27 = var_r3;
    if (var_r3 != 3) {
        return (u32) var_r3;
    }
    temp_r29 = (unsigned char *)(*((u8 *)&lbl_80358D30 + (arg0 * 4)));
    if ((s32) M2C_FIELD(temp_r29, u8 *, 0xF) == 1) {
        var_r25 = (int *) (temp_r29 + 0x118);
        var_r30 = (unsigned char *) (var_r25 + 4);
    } else {
        var_r26 = (short *) (temp_r29 + 0x118);
        var_r31 = (unsigned char *) (var_r26 + 2);
    }
    if ((s32) M2C_FIELD(temp_r29, s32 *, 8) == 0) {
        if (fn_801F6ED0(lbl_80359570, (u32) ((u8 *)&lbl_80217BC0 + 0x464), 3U, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */)) != 0) {
            fn_8019EA08((u32) ((u8 *)&lbl_80217BC0 + 0x468));
            fn_801A6DA0();
            return 4U;
        }
        temp_r6 = (((((M2C_FIELD(lbl_80359570, u8 *, 4) & ~0xFF00) | ((M2C_FIELD(lbl_80359570, u8 *, 5) << 8) & 0xFF00)) & ~0xFF0000) | ((M2C_FIELD(lbl_80359570, u8 *, 6) << 0x10) & 0xFF0000)) & ~0xFF000000) | (M2C_FIELD(lbl_80359570, u8 *, 7) << 0x18);
        if (temp_r6 > 0x10000) {
            fn_8019EA08((u32) ((u8 *)&lbl_80217BC0 + 0x49C));
            fn_801A6DA0();
            return 4U;
        }
        M2C_FIELD(temp_r29, s16 *, 0xC) = temp_r6;
        M2C_FIELD(temp_r29, s32 *, 8) = (s32) (u16) temp_r6;
        if ((s32) M2C_FIELD(temp_r29, u8 *, 0xF) == 1) {
            M2C_FIELD(temp_r29, s32 *, 4) = (s32) ((((M2C_FIELD(temp_r29, s32 *, 8) + 1) * 4) + 0x11C) & 0xFFFFFFFC);
        } else {
            M2C_FIELD(temp_r29, s32 *, 4) = (s32) ((((M2C_FIELD(temp_r29, s32 *, 8) + 1) * 2) + 0x11A) & 0xFFFFFFFC);
        }
        if ((s32) M2C_FIELD(temp_r29, u8 *, 0xF) == 1) {
            *var_r25 = (s32) ((((((M2C_FIELD(lbl_80359570, u8 *, 8) & ~0xFF00) | ((M2C_FIELD(lbl_80359570, u8 *, 9) << 8) & 0xFF00)) & ~0xFF0000) | ((M2C_FIELD(lbl_80359570, u8 *, 0xA) << 0x10) & 0xFF0000)) & ~0xFF000000) | (M2C_FIELD(lbl_80359570, u8 *, 0xB) << 0x18)) / 2048;
        } else {
            *var_r26 = (s16) ((s32) ((((((M2C_FIELD(lbl_80359570, u8 *, 8) & ~0xFF00) | ((M2C_FIELD(lbl_80359570, u8 *, 9) << 8) & 0xFF00)) & ~0xFF0000) | ((M2C_FIELD(lbl_80359570, u8 *, 0xA) << 0x10) & 0xFF0000)) & ~0xFF000000) | (M2C_FIELD(lbl_80359570, u8 *, 0xB) << 0x18)) / 2048);
        }
        var_r25_2 = 3;
        goto block_23;
    }
    var_r25_2 = 1;
block_23:
    var_r3_2 = var_r25_2 * 4;
    temp_r26 = (s32) (lbl_80359574 << 0xB) / 4;
    var_ctr = (u32) ((temp_r26 + 1) - var_r25_2) >> 1U;
    if (var_r25_2 < temp_r26) {
loop_24:
        if ((s32) M2C_FIELD(temp_r29, u8 *, 0xF) == 1) {
            temp_r7 = (void *) (lbl_80359570 + var_r3_2);
            temp_r6_2 = (((((M2C_FIELD(temp_r7, u8 *, 0) & ~0xFF00) | ((M2C_FIELD(temp_r7, u8 *, 1) << 8) & 0xFF00)) & ~0xFF0000) | ((M2C_FIELD(temp_r7, u8 *, 2) << 0x10) & 0xFF0000)) & ~0xFF000000) | (M2C_FIELD(temp_r7, u8 *, 3) << 0x18);
            temp_r4 = temp_r6_2 >> 0x1FU;
            temp_r0 = (temp_r6_2 << 0x15) - temp_r4;
            var_r8 = (s32) temp_r6_2 / 2048;
            if ((((temp_r0 << 0xB) | (temp_r0 >> 0x15U)) + temp_r4) > 0) {
                var_r8 += 1;
            }
            temp_r0_2 = lbl_80358C04 * 4;
            lbl_80358C04 += 1;
            *(var_r30 + temp_r0_2) = var_r8;
            goto block_33;
        }
        temp_r7_2 = (void *) (lbl_80359570 + var_r3_2);
        temp_r6_3 = (((((M2C_FIELD(temp_r7_2, u8 *, 0) & ~0xFF00) | ((M2C_FIELD(temp_r7_2, u8 *, 1) << 8) & 0xFF00)) & ~0xFF0000) | ((M2C_FIELD(temp_r7_2, u8 *, 2) << 0x10) & 0xFF0000)) & ~0xFF000000) | (M2C_FIELD(temp_r7_2, u8 *, 3) << 0x18);
        temp_r4_2 = temp_r6_3 >> 0x1FU;
        temp_r0_3 = (temp_r6_3 << 0x15) - temp_r4_2;
        var_r8_2 = (s32) temp_r6_3 / 2048;
        if ((((temp_r0_3 << 0xB) | (temp_r0_3 >> 0x15U)) + temp_r4_2) > 0) {
            var_r8_2 += 1;
        }
        if (var_r8_2 & 0xFFFF0000) {
            fn_8019EA08((u32) ((u8 *)&lbl_80217BC0 + 0x4D0));
            fn_801A6DA0();
            return 4U;
        }
        temp_r0_4 = lbl_80358C04 * 2;
        lbl_80358C04 += 1;
        *(var_r31 + temp_r0_4) = (s16) var_r8_2;
block_33:
        if ((s32) lbl_80358C04 >= (s32) M2C_FIELD(temp_r29, s32 *, 8)) {
            var_r27 = 3;
            fn_801A6DA0();
            goto block_36;
        }
        var_r3_2 += 8;
        var_r25_2 += 2;
        var_ctr -= 1;
        if (var_ctr == 0) {
            goto block_36;
        }
        goto loop_24;
    }
block_36:
    if (var_r25_2 >= temp_r26) {
        if (lbl_80359570 & 0x1F) {
            fn_8019EA08((u32) ((u8 *)&lbl_80217BC0 + 0x238));
            var_r3_3 = -3U;
        } else {
            /* add `extern f32 fn_801A6380(s32);` at file scope if retail shows a bare `bl` with no conversion */
            var_r3_3 = fn_801A6380((u32) lbl_80358C00, lbl_80359574, lbl_80359570);
        }
        if ((s32) var_r3_3 < 0) {
            var_r27 = 4;
            fn_801A6DA0();
        } else {
            var_r27 = (s8) M2C_FIELD(lbl_80358C00, u8 *, 1);
        }
    }
    return (u32) var_r27;
}
