#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80017B64();
extern "C" M2C_UNK fn_80017B74();
extern "C" M2C_UNK fn_8001A24C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8001A884(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003CFD0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015F068(M2C_UNK);
extern "C" M2C_UNK fn_8017AF20(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" s32 fn_8001A128();                                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80200BB0;
__declspec(section ".data") extern M2C_UNK lbl_8029A8B0;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" f32 lbl_80385AF8;
extern "C" f32 lbl_80385B00;
extern "C" s8 lbl_80386148;
extern "C" const f32 lbl_80386C48;
extern "C" const f32 lbl_80386C50;
extern "C" const f32 lbl_80386C54;
extern "C" const f32 lbl_80386C58;
extern "C" const f32 lbl_80386C5C;
extern "C" const f32 lbl_80386C60;
extern "C" const f32 lbl_80386C64;
extern "C" f32 lbl_80386C68;
extern "C" const f32 lbl_80386C6C;

    extern M2C_UNK jumptable_8021D170;
extern "C" void fn_800110F0(u32 arg0) {
    M2C_UNK *var_r3;
    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_11;
    f32 temp_f1_12;
    f32 temp_f1_13;
    f32 temp_f1_14;
    f32 temp_f1_15;
    f32 temp_f1_16;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    s32 var_r0;
    s32 var_r0_10;
    s32 var_r0_11;
    s32 var_r0_12;
    s32 var_r0_13;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    s32 var_r0_5;
    s32 var_r0_6;
    s32 var_r0_7;
    s32 var_r0_8;
    s32 var_r0_9;
    u32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, u32 *, 0x34);
    if (temp_r0 <= 0xFU) {
        var_r3 = &jumptable_8021D170;
        switch (temp_r0) {
        case 0:
            M2C_FIELD(arg0, s32 *, 0x7C) = fn_80017B64();
            lbl_80386148 = 0;
            fn_8001A884(M2C_FIELD(arg0, s32 *, 0x7C), (s32) &lbl_80200BB0, fn_80017B74(), 0);
            M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C54;
            var_r3 = (M2C_UNK *) M2C_FIELD(arg0, u32 *, 0x34);
            M2C_FIELD(arg0, u32 *, 0x34) = (u32) (var_r3 + 1);
            /* fallthrough */
        case 1:
            fn_8001A24C((u32) var_r3, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            if ((fn_8001A128() <= 0) && (temp_f1 = M2C_FIELD(arg0, f32 *, 0x64) - lbl_80386C50, M2C_FIELD(arg0, f32 *, 0x64) = temp_f1, ((s32)0), ((lbl_80386C48 == temp_f1) != 0))) {
                fn_8017AF20((u32) M2C_FIELD(arg0, s32 *, 0x7C), 0U, 0U, 0xFFU);
                M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C58;
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C58;
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
            case 2:
                temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x64) - lbl_80385B00;
                M2C_FIELD(arg0, f32 *, 0x64) = temp_f1_2;
                if (temp_f1_2 < lbl_80386C48) {
                    M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C48;
                    var_r0 = 1;
                } else {
                    var_r0 = 0;
                }
                M2C_FIELD(arg0, f32 *, 0x68) = (f32) (lbl_80386C50 - (M2C_FIELD(arg0, f32 *, 0x64) / M2C_FIELD(arg0, f32 *, 0x60)));
                if (var_r0 != 0) {
                    M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C5C;
                    M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C5C;
                    M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
                    return;
                }
            }
            break;
        case 3:
            temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x64) - lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x64) = temp_f1_3;
            if (temp_f1_3 < lbl_80386C48) {
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C48;
                var_r0_2 = 1;
            } else {
                var_r0_2 = 0;
            }
            M2C_FIELD(arg0, f32 *, 0x68) = (f32) lbl_80386C50;
            if (var_r0_2 != 0) {
                M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C60;
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C60;
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
                return;
            }
            break;
        case 4:
            temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x64) - lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x64) = temp_f1_4;
            if (temp_f1_4 < lbl_80386C48) {
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C48;
                var_r0_3 = 1;
            } else {
                var_r0_3 = 0;
            }
            M2C_FIELD(arg0, f32 *, 0x68) = (f32) lbl_80386C50;
            if (var_r0_3 != 0) {
                M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C58;
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C58;
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
            }
            temp_f1_5 = M2C_FIELD(arg0, f32 *, 0x6C) + (f32) (s32) (lbl_80386C64 * (lbl_80386C68 / lbl_80385AF8));
            M2C_FIELD(arg0, f32 *, 0x6C) = temp_f1_5;
            /* add `extern f32 fn_8015F068(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_f1_6 = fn_8015F068((s32) temp_f1_5);
            M2C_FIELD(arg0, f32 *, 0x70) = temp_f1_6;
            if (temp_f1_6 < lbl_80386C48) {
                M2C_FIELD(arg0, f32 *, 0x70) = (f32) -M2C_FIELD(arg0, f32 *, 0x70);
            }
            if ((s32) M2C_FIELD(&lbl_8029A8B0, s32 *, 0x10) != 0) {
                M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C58;
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C58;
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
                return;
            }
            break;
        case 5:
            temp_f1_7 = M2C_FIELD(arg0, f32 *, 0x64) - lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x64) = temp_f1_7;
            if (temp_f1_7 < lbl_80386C48) {
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C48;
                var_r0_4 = 1;
            } else {
                var_r0_4 = 0;
            }
            M2C_FIELD(arg0, f32 *, 0x68) = (f32) (M2C_FIELD(arg0, f32 *, 0x64) / M2C_FIELD(arg0, f32 *, 0x60));
            if (var_r0_4 != 0) {
                M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C58;
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C58;
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
                return;
            }
            break;
        case 6:
            temp_f1_8 = M2C_FIELD(arg0, f32 *, 0x64) - lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x64) = temp_f1_8;
            if (temp_f1_8 < lbl_80386C48) {
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C48;
                var_r0_5 = 1;
            } else {
                var_r0_5 = 0;
            }
            M2C_FIELD(arg0, f32 *, 0x68) = (f32) (lbl_80386C50 - (M2C_FIELD(arg0, f32 *, 0x64) / M2C_FIELD(arg0, f32 *, 0x60)));
            if (var_r0_5 != 0) {
                M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C6C;
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C6C;
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
                return;
            }
            break;
        case 7:
            temp_f1_9 = M2C_FIELD(arg0, f32 *, 0x64) - lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x64) = temp_f1_9;
            if (temp_f1_9 < lbl_80386C48) {
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C48;
                var_r0_6 = 1;
            } else {
                var_r0_6 = 0;
            }
            M2C_FIELD(arg0, f32 *, 0x68) = (f32) lbl_80386C50;
            if (var_r0_6 != 0) {
                M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C58;
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C58;
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
                return;
            }
            break;
        case 8:
            temp_f1_10 = M2C_FIELD(arg0, f32 *, 0x64) - lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x64) = temp_f1_10;
            if (temp_f1_10 < lbl_80386C48) {
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C48;
                var_r0_7 = 1;
            } else {
                var_r0_7 = 0;
            }
            M2C_FIELD(arg0, f32 *, 0x68) = (f32) (M2C_FIELD(arg0, f32 *, 0x64) / M2C_FIELD(arg0, f32 *, 0x60));
            if (var_r0_7 != 0) {
                M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C58;
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C58;
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
                return;
            }
            break;
        case 9:
            temp_f1_11 = M2C_FIELD(arg0, f32 *, 0x64) - lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x64) = temp_f1_11;
            if (temp_f1_11 < lbl_80386C48) {
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C48;
                var_r0_8 = 1;
            } else {
                var_r0_8 = 0;
            }
            M2C_FIELD(arg0, f32 *, 0x68) = (f32) (lbl_80386C50 - (M2C_FIELD(arg0, f32 *, 0x64) / M2C_FIELD(arg0, f32 *, 0x60)));
            if (var_r0_8 != 0) {
                M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C6C;
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C6C;
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
                return;
            }
            break;
        case 10:
            temp_f1_12 = M2C_FIELD(arg0, f32 *, 0x64) - lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x64) = temp_f1_12;
            if (temp_f1_12 < lbl_80386C48) {
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C48;
                var_r0_9 = 1;
            } else {
                var_r0_9 = 0;
            }
            M2C_FIELD(arg0, f32 *, 0x68) = (f32) lbl_80386C50;
            if (var_r0_9 != 0) {
                M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C58;
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C58;
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
                return;
            }
            break;
        case 11:
            temp_f1_13 = M2C_FIELD(arg0, f32 *, 0x64) - lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x64) = temp_f1_13;
            if (temp_f1_13 < lbl_80386C48) {
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C48;
                var_r0_10 = 1;
            } else {
                var_r0_10 = 0;
            }
            M2C_FIELD(arg0, f32 *, 0x68) = (f32) (M2C_FIELD(arg0, f32 *, 0x64) / M2C_FIELD(arg0, f32 *, 0x60));
            if (var_r0_10 != 0) {
                M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C58;
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C58;
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
                return;
            }
            break;
        case 12:
            temp_f1_14 = M2C_FIELD(arg0, f32 *, 0x64) - lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x64) = temp_f1_14;
            if (temp_f1_14 < lbl_80386C48) {
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C48;
                var_r0_11 = 1;
            } else {
                var_r0_11 = 0;
            }
            M2C_FIELD(arg0, f32 *, 0x68) = (f32) (lbl_80386C50 - (M2C_FIELD(arg0, f32 *, 0x64) / M2C_FIELD(arg0, f32 *, 0x60)));
            if (var_r0_11 != 0) {
                M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C6C;
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C6C;
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
                return;
            }
            break;
        case 13:
            temp_f1_15 = M2C_FIELD(arg0, f32 *, 0x64) - lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x64) = temp_f1_15;
            if (temp_f1_15 < lbl_80386C48) {
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C48;
                var_r0_12 = 1;
            } else {
                var_r0_12 = 0;
            }
            M2C_FIELD(arg0, f32 *, 0x68) = (f32) lbl_80386C50;
            if (var_r0_12 != 0) {
                M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C58;
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C58;
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
                return;
            }
            break;
        case 14:
            temp_f1_16 = M2C_FIELD(arg0, f32 *, 0x64) - lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x64) = temp_f1_16;
            if (temp_f1_16 < lbl_80386C48) {
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C48;
                var_r0_13 = 1;
            } else {
                var_r0_13 = 0;
            }
            M2C_FIELD(arg0, f32 *, 0x68) = (f32) (M2C_FIELD(arg0, f32 *, 0x64) / M2C_FIELD(arg0, f32 *, 0x60));
            if (var_r0_13 != 0) {
                M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C48;
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C48;
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
                return;
            }
            break;
        case 15:
            fn_8003CFD0((u32) &lbl_802B2900, arg0);
            break;
        }
    }
}
