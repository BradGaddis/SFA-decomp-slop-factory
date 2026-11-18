#pragma ppc_unroll_factor_limit 1
#include "types.h"

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct {
    u8 pad[0x38];
    void *f38;
} Obj8008;

extern "C" void fn_8001747C(void *msg, ...);
extern "C" void fn_8008F8FC(void *);
extern "C" void fn_8018DC98(s32);
extern "C" void fn_8018E0AC(s32);
extern "C" void fn_8018E1B8(s32, s32);

__declspec(section ".data") extern u8 lbl_802A2B60[];
extern "C" char lbl_8020B43C[];
extern "C" u32 lbl_80385B04;
extern "C" s16 lbl_80385F14;

extern "C" u32 fn_8008F624(u8 *arg0) {
    s16 state;
    s16 temp_r0_2;
    s16 temp_r0_3;
    s16 temp_r0_4;
    s32 res;
    void *temp_r28;
    void *temp_r3;
    void *temp_r3_2;
    s16 *var_r29;
    void **var_r28;
    s32 i;

    fn_8008F8FC(arg0);
    state = M2C_FIELD(arg0, s16 *, 0x46);
    switch (state) {
    case 7:
        if (M2C_FIELD(lbl_802A2B60, u8 *, 0x13F) == 0) {
            break;
        }
        if (M2C_FIELD(lbl_802A2B60, u8 *, 0x142) < 7U) {
            break;
        }
        temp_r28 = *((void **)((u8 *)arg0 + ((lbl_80385F14 * 4) + 0x38)));
        if (temp_r28 == NULL) {
            break;
        }
        temp_r0_2 = M2C_FIELD(temp_r28, s16 *, 0x3E);
        if (temp_r0_2 != 5) {
            break;
        }
        if (temp_r28 == NULL) {
            break;
        }
        if (temp_r0_2 == 5) {
            fn_8018E1B8((s32) M2C_FIELD(temp_r28, s16 *, 0x38), 0x7D0);
            M2C_FIELD(temp_r28, s16 *, 0x3E) = 7;
            M2C_FIELD(temp_r28, s32 *, 0x44) = 0x1FFE0;
        } else {
            if (temp_r0_2 == 7) {
                break;
            }
            if (temp_r28 == NULL) {
                break;
            }
            M2C_FIELD(temp_r28, s16 *, 0x3E) = 0;
        }
        break;
    case 8:
        if (*((void **)((u8 *)arg0 + (((1 - lbl_80385F14) * 4) + 0x38))) != NULL) {
            goto block_22;
        }
        temp_r3 = *((void **)((u8 *)arg0 + ((lbl_80385F14 * 4) + 0x38)));
        if (temp_r3 == NULL) {
            goto block_22;
        }
        temp_r0_3 = M2C_FIELD(temp_r3, s16 *, 0x3E);
        if (temp_r0_3 == 2) {
            goto block_21;
        }
        if (temp_r0_3 != 5) {
            goto block_22;
        }
block_21:
        M2C_FIELD(arg0, s16 *, 0x46) = 9;
        break;
block_22:
        if (M2C_FIELD(arg0, s32 *, 0x54) > 0) {
            break;
        }
        M2C_FIELD(arg0, s16 *, 0x46) = 9;
        break;
    case 11:
        if (*((void **)((u8 *)arg0 + (((1 - lbl_80385F14) * 4) + 0x38))) != NULL) {
            goto block_35;
        }
        temp_r3 = *((void **)((u8 *)arg0 + ((lbl_80385F14 * 4) + 0x38)));
        if (temp_r3 == NULL) {
            goto block_30;
        }
        temp_r0_4 = M2C_FIELD(temp_r3, s16 *, 0x3E);
        if (temp_r0_4 == 2) {
            goto block_28;
        }
        if (temp_r0_4 != 1) {
            goto block_29;
        }
block_28:
        fn_8018E0AC((s32) M2C_FIELD(temp_r3, s16 *, 0x38));
        res = 0;
        M2C_FIELD(temp_r3, s16 *, 0x3E) = 3;
        goto block_31;
block_29:
        fn_8001747C(lbl_8020B43C);
        res = -1;
        goto block_31;
block_30:
        res = -2;
block_31:
        if (res != 0) {
            goto block_33;
        }
        M2C_FIELD(arg0, s16 *, 0x46) = 7;
        break;
block_33:
        if (M2C_FIELD(arg0, s32 *, 0x54) > 0) {
            break;
        }
        M2C_FIELD(arg0, s16 *, 0x46) = 7;
        break;
block_35:
        if (M2C_FIELD(arg0, s32 *, 0x54) > 0) {
            break;
        }
        M2C_FIELD(arg0, s16 *, 0x46) = 7;
        break;
    default:
        break;
    }
    var_r29 = (s16 *) arg0;
    var_r28 = (void **) arg0;
    for (i = 0; i < 2; i++) {
        s32 f148 = M2C_FIELD(lbl_802A2B60, u16 *, 0x148);
        if (M2C_FIELD(var_r29, s16 *, 0x40) != 1) {
            goto next_38;
        }
        temp_r3_2 = M2C_FIELD(var_r28, void **, 0x38);
        if (temp_r3_2 == NULL) {
            goto next_38;
        }
        temp_r0_2 = M2C_FIELD(temp_r3_2, s16 *, 0x3E);
        if (temp_r0_2 == 5) {
            if (f148 != 0) {
                M2C_FIELD(temp_r3_2, s16 *, 0x3E) = 6;
                fn_8018DC98((s32) M2C_FIELD(temp_r3_2, s16 *, 0x38));
                goto next_38;
            }
        }
        if (temp_r0_2 != 6) {
            goto next_38;
        }
        if (f148 != 0) {
            goto next_38;
        }
        M2C_FIELD(temp_r3_2, s16 *, 0x3E) = 5;
        fn_8018DC98((s32) M2C_FIELD(temp_r3_2, s16 *, 0x38));
next_38:
        var_r29++;
        var_r28++;
    }
    {
        u32 t = lbl_80385B04;
        M2C_FIELD(arg0, s32 *, 0x54) = (s32) (M2C_FIELD(arg0, s32 *, 0x54) - t);
        if (M2C_FIELD(arg0, s32 *, 0x54) < 0) {
            M2C_FIELD(arg0, s32 *, 0x54) = 0;
        }
        if (M2C_FIELD(lbl_802A2B60, u16 *, 0x148) & 0x100) {
            M2C_FIELD(arg0, s32 *, 0x54) = 0x50000;
        }
        M2C_FIELD(arg0, s16 *, 0x48) = 0;
        return t;
    }
}
