#include "types.h"

typedef struct S_fn_801DDAC8_0 {
    s32 f_000;
    s32 f_004;
    u8 pad_008[0x4];
    s32 f_00C;
} S_fn_801DDAC8_0;
typedef struct S_fn_801DDAC8_Ent {
    u8 pad_000[0x18];
    u8 f_018;
} S_fn_801DDAC8_Ent;
typedef struct S_fn_801DDAC8_2 {
    s32 f_000;
} S_fn_801DDAC8_2;

s32 fn_801DDAC8(S_fn_801DDAC8_0 *arg0, s32 arg1, S_fn_801DDAC8_2 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 temp_r0;
    s32 temp_r3;
    s32 var_ctr;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_4;
    s32 var_r6;
    u8 *var_r8;
    u8 *var_r3;
    S_fn_801DDAC8_Ent *base;
    u32 var_r0_3;
    u16 temp_r0_2;
    u16 temp_r3_2;

    var_r6 = 0;
    arg2->f_000 = 0;
    temp_r0 = arg0->f_000;
    var_r8 = (u8 *)arg0->f_004;
    if (temp_r0 < 2) {
        if (temp_r0 < -1) {
            goto block_4;
        }
    } else {
block_4:
        var_r6 = 1;
    }
    if (var_r6 == 0) {
        var_r0 = 0;
    } else {
        temp_r3 = arg0->f_00C;
        var_r0_2 = 0;
        if ((temp_r3 == 0x6B) || (temp_r3 >= 0x6E)) {
            var_r0_2 = 1;
        }
        if (var_r0_2 == 0) {
            var_r0 = 0;
        } else {
            var_r0 = 1;
        }
    }
    if (var_r0 == 0) {
        var_r3 = NULL;
    } else {
        var_r3 = NULL;
        for (var_ctr = 0; var_ctr < 13; var_ctr++) {
            base = (S_fn_801DDAC8_Ent *)(var_r8 + 0x180);
            if (base->f_018 == (u8)arg1) {
                var_r3 = (u8 *)base;
                break;
            }
            base = (S_fn_801DDAC8_Ent *)(var_r8 + 0x1C0);
            if (base->f_018 == (u8)arg1) {
                var_r3 = (u8 *)base;
                break;
            }
            var_r8 += 0x80;
        }
    }
    if (var_r3 == NULL) {
        return 0;
    }
    if (((u8) arg1 >= 0xC0U) && ((u8) arg1 <= 0xDFU)) {
        var_r0_3 = 0xC0U;
    } else if (((u8) arg1 >= 0xE0U) && ((u8) arg1 <= 0xEFU)) {
        var_r0_3 = 0xE0U;
    } else if (((u8) arg1 == 0xBD) || ((u8) arg1 == 0xBF)) {
        var_r0_3 = 0xBDU;
    } else {
        var_r0_3 = 0U;
    }
    if (var_r0_3 != 0xE0U) {
        return 0;
    }
    temp_r3_2 = *(u16 *)(var_r3 + 0x1A);
    temp_r0_2 = ((temp_r3_2 << 8) & 0xFF00) | ((u8) ((s32) temp_r3_2 >> 8) & ~0xFF00);
    var_r0_4 = (s16) temp_r0_2;
    if ((u32) (s16) temp_r0_2 == -1U) {
        var_r0_4 = 0;
    }
    arg2->f_000 = (s32) var_r0_4;
    return 1;
}
