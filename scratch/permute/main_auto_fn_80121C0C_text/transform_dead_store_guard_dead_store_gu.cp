#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001295C(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800131C4(void *, void *, void *);
extern "C" M2C_UNK fn_80015AB8(M2C_UNK);
extern "C" M2C_UNK fn_8003D1D4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80114BE8();

__declspec(section ".data") extern s32 lbl_8025FF90;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" const f32 lbl_8038A7E8;
extern "C" const f32 lbl_8038A7EC;
extern "C" const f32 lbl_8038A7F0;
extern "C" const f32 lbl_8038A7F4;
extern "C" f32 lbl_8038A7F8;
extern "C" const f32 lbl_8038A7FC;
extern "C" const f32 lbl_8038A800;
extern "C" f32 lbl_8038A804;
extern "C" f32 lbl_8038A808;
extern "C" s32 lbl_8038B700;
extern "C" u16 lbl_8038B704;

    extern M2C_UNK fn_80121FD8;
    extern M2C_UNK fn_801223CC;
    extern M2C_UNK fn_801225EC;
extern "C" u32 fn_80121C0C(u32 arg0, u32 arg1, u32 arg2) {
    M2C_UNK sp10;
    u16 spC;
    u8 *unkspA;
    s32 sp8;                                        /* compiler-managed */
    f32 var_f31;
    s32 *temp_r3_2;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r25;
    u32 temp_r3;
    u32 var_r28;
    u32 var_r31;
    void *temp_r3_3;

    temp_r3_2 = (int *) (fn_80114BE8());
    if (temp_r3_2 == NULL) {
        return 0U;
    }
    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3_2, -1, 0x130);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x2C) = (unsigned int (*)(unsigned int)) (fn_801225EC);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, s32 *, 0x11C) = -1;
        switch ((s8) arg2) {
        default:
            var_f31 = lbl_8038A7EC;
            M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) lbl_8038A7E8;
            M2C_FIELD(temp_r3, s32 **, 0x114) = (s32 *) ((u8 *)&lbl_8025FF90 + 0x10);
            if (M2C_FIELD(temp_r3, s32 **, 0x114)) M2C_FIELD(temp_r3, s32 *, 0x11C) = (s32) lbl_8025FF90;
            M2C_FIELD(temp_r3, s8 *, 0x120) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x121) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x122) = (s8) arg2;
            break;
        case 1:
            var_f31 = lbl_8038A7EC;
            M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) lbl_8038A7E8;
            M2C_FIELD(temp_r3, s32 **, 0x114) = (s32 *) ((u8 *)&lbl_8025FF90 + 0x10);
            M2C_FIELD(temp_r3, s8 *, 0x122) = (s8) arg2;
            break;
        case 2:
            var_f31 = lbl_8038A7EC;
            M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) lbl_8038A7F0;
            M2C_FIELD(temp_r3, s32 **, 0x114) = (s32 *) ((u8 *)&lbl_8025FF90 + 0x20);
            M2C_FIELD(temp_r3, s8 *, 0x122) = (s8) arg2;
            break;
        case 3:
            var_f31 = lbl_8038A7F8;
            M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) lbl_8038A7F4;
            M2C_FIELD(temp_r3, s32 **, 0x114) = (s32 *) ((u8 *)&lbl_8025FF90 + 0x30);
            M2C_FIELD(temp_r3, s32 *, 0x11C) = (s32) lbl_8025FF90;
            M2C_FIELD(temp_r3, s8 *, 0x120) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x121) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x122) = (s8) arg2;
            break;
        case 4:
            var_r0 = 0;
block_12:
            var_f31 = lbl_8038A7F8;
            M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) lbl_8038A7F4;
            M2C_FIELD(temp_r3, s32 **, 0x114) = (int *) (&((u8 *)&lbl_8025FF90 + 0x40)[var_r0]);
            M2C_FIELD(temp_r3, s8 *, 0x122) = (s8) arg2;
            break;
        case 5:
            var_r0 = 4;
            goto block_12;
        case 6:
            var_r0 = 8;
            goto block_12;
        case 7:
            var_r0_2 = 0;
block_16:
            M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) lbl_8038A7F4;
            var_f31 = lbl_8038A7F8;
            M2C_FIELD(temp_r3, s32 **, 0x114) = (int *) (&((u8 *)&lbl_8025FF90 + 0x70)[var_r0_2]);
            M2C_FIELD(temp_r3, s32 *, 0x11C) = (s32) lbl_8025FF90;
            M2C_FIELD(temp_r3, s8 *, 0x120) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x121) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x122) = (s8) arg2;
            break;
        case 8:
            var_r0_2 = 4;
            goto block_16;
        case 9:
            var_r0_2 = 8;
            goto block_16;
        case 15:
            var_f31 = lbl_8038A7FC;
            M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) lbl_8038A7F4;
            M2C_FIELD(temp_r3, s32 **, 0x114) = (s32 *) ((u8 *)&lbl_8025FF90 + 0xA0);
            M2C_FIELD(temp_r3, s32 *, 0x11C) = (s32) lbl_8025FF90;
            M2C_FIELD(temp_r3, s8 *, 0x120) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x121) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x122) = (s8) arg2;
            break;
        case 20:
            var_f31 = lbl_8038A800;
            M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) lbl_8038A7F4;
            M2C_FIELD(temp_r3, s32 **, 0x114) = (s32 *) ((u8 *)&lbl_8025FF90 + 0xB0);
            M2C_FIELD(temp_r3, s32 *, 0x11C) = (s32) lbl_8025FF90;
            M2C_FIELD(temp_r3, s8 *, 0x120) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x121) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x122) = (s8) arg2;
            break;
        case 10:
            var_f31 = lbl_8038A800;
            M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) lbl_8038A804;
            M2C_FIELD(temp_r3, s32 **, 0x114) = (s32 *) ((u8 *)&lbl_8025FF90 + 0xC0);
            M2C_FIELD(temp_r3, s8 *, 0x122) = (s8) arg2;
            break;
        case 11:
            var_f31 = lbl_8038A808;
            M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) lbl_8038A7F4;
            M2C_FIELD(temp_r3, s32 **, 0x114) = (s32 *) ((u8 *)&lbl_8025FF90 + 0xD0);
            M2C_FIELD(temp_r3, s8 *, 0x122) = (s8) arg2;
            break;
        case 21:
            var_f31 = lbl_8038A800;
            M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) lbl_8038A7F4;
            M2C_FIELD(temp_r3, s32 **, 0x114) = (s32 *) ((u8 *)&lbl_8025FF90 + 0xE0);
            M2C_FIELD(temp_r3, s8 *, 0x122) = (s8) arg2;
            break;
        case 22:
            var_f31 = lbl_8038A800;
            M2C_FIELD(temp_r3, f32 *, 0x118) = (f32) lbl_8038A7F4;
            M2C_FIELD(temp_r3, s32 **, 0x114) = (s32 *) ((u8 *)&lbl_8025FF90 + 0xF0);
            M2C_FIELD(temp_r3, s8 *, 0x122) = (s8) arg2;
            break;
        }
        var_r28 = temp_r3;
        var_r31 = temp_r3;
        var_r25 = 0;
        do {
            M2C_FIELD(var_r28, f32 *, 0x38) = (f32) M2C_FIELD(arg0, f32 *, 0);
            M2C_FIELD(var_r28, f32 *, 0x3C) = (f32) M2C_FIELD(arg0, f32 *, 4);
            M2C_FIELD(var_r28, f32 *, 0x40) = (f32) M2C_FIELD(arg0, f32 *, 8);
            M2C_FIELD(var_r28, f32 *, 0x74) = (f32) M2C_FIELD(arg0, f32 *, 0);
            M2C_FIELD(var_r28, f32 *, 0x78) = (f32) M2C_FIELD(arg0, f32 *, 4);
            M2C_FIELD(var_r28, f32 *, 0x7C) = (f32) M2C_FIELD(arg0, f32 *, 8);
            M2C_FIELD(var_r28, f32 *, 0xB0) = (f32) (M2C_FIELD(arg1, f32 *, 0) * var_f31);
            M2C_FIELD(var_r28, f32 *, 0xB4) = (f32) (M2C_FIELD(arg1, f32 *, 4) * var_f31);
            M2C_FIELD(var_r28, f32 *, 0xB8) = (f32) (M2C_FIELD(arg1, f32 *, 8) * var_f31);
            sp8 = lbl_8038B700;
            spC = lbl_8038B704;
            sp8 = fn_80015AB8(1);
            unkspA = (unsigned char *) (fn_80015AB8(3));
            spC = fn_80015AB8(2);
            M2C_FIELD(var_r31, s16 *, 0xEC) = sp8;
            M2C_FIELD(var_r31, s16 *, 0xEE) = (short) (unkspA);
            M2C_FIELD(var_r31, s16 *, 0xF0) = (s16) spC;
            fn_8001295C((s32) &sp10, (s32) &sp8, 4);
            temp_r3_3 = (void *) (var_r28 + 0xB0);
            fn_800131C4( (void *)(M2C_UNK)(temp_r3_3) , (void *)(M2C_UNK)(temp_r3_3) , &sp10);
            var_r25 += 1;
            var_r31 += 6;
            var_r28 += 0xC;
        } while (var_r25 < 5);
        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) != 2) {
            M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_801223CC);
        } else {
            M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_80121FD8);
        }
        M2C_FIELD(temp_r3, s32 **, 0x128) = temp_r3_2;
        M2C_FIELD(temp_r3, s32 *, 0x12C) = (s32) *temp_r3_2;
    }
    return temp_r3;
}
