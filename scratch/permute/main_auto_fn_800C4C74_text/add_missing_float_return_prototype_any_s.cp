#include "types.h"




extern "C" M2C_UNK OSEnableInterrupts();

extern "C" M2C_UNK OSDisableInterrupts();

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8012FE48(M2C_UNK, M2C_UNK, M2C_UNK, f32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8015FFD4(M2C_UNK);
extern "C" M2C_UNK fn_80160030(M2C_UNK);
extern "C" M2C_UNK fn_801776B8();
extern "C" M2C_UNK fn_80194930(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80194EF4(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80195170(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802119F8;
__declspec(section ".data") extern M2C_UNK lbl_80211A04;
__declspec(section ".data") extern M2C_UNK lbl_8029C640;
__declspec(section ".data") extern u32 lbl_802D26E0;
extern "C" f32 lbl_80385B00;
extern "C" void *lbl_8038614C;
extern "C" const f32 lbl_803891B4;

    extern M2C_UNK fn_800C50DC;
extern "C" void fn_800C4C74(u32 arg0) {
    f32 temp_f1;
    s32 (*temp_r12)();
    s32 temp_r0_2;
    s32 var_r5;
    u32 temp_r0;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r4_3;
    u32 temp_ret;
    void *temp_r4;
    void *temp_r4_2;

    fn_801776B8();
    temp_r0 = M2C_FIELD(arg0, u32 *, 0x34);
    switch (temp_r0) {
    case 0:
        if ((s32) M2C_FIELD(arg0, s32 *, 0x40) != 0) {
            M2C_FIELD(lbl_8038614C, s32 *, 0x34) = 6;
            return;
        }
    default:
        return;
    case 1:
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x70) - lbl_80385B00;
        M2C_FIELD(arg0, f32 *, 0x70) = temp_f1;
        ((s32)0);
        if (temp_f1 == lbl_803891B4) {
            M2C_FIELD(arg0, u32 *, 0x34) = 2U;
        case 2:
            M2C_FIELD(arg0, u8 *, 0x74) = 0U;
            M2C_FIELD(arg0, u32 *, 0x34) = 3U;
            fn_80194EF4(M2C_FIELD(arg0, u32 *, 0x38), (u32) &lbl_802D26E0, 0x20U);
        case 3:
            if ((s8) M2C_FIELD(arg0, u8 *, 0x74) != 0) {
                M2C_FIELD(arg0, u32 *, 0x3C) = (u32) lbl_802D26E0;
                if ((u32) lbl_802D26E0 != 0U) {
                    M2C_FIELD(arg0, s32 *, 0x54) = (s32) ((((M2C_FIELD(arg0, u32 *, 0x3C) + 2) * 4) + 0x1F) & 0xFFFFFFE0);
                    /* add `extern f32 fn_8015FFD4(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    temp_ret = fn_8015FFD4(M2C_FIELD(arg0, s32 *, 0x54));
                    temp_r3 = temp_ret;
                    M2C_FIELD(arg0, u32 *, 0x64) = temp_r3;
                    if (!temp_r3) {
                        fn_8012FE48((u32) &lbl_802119F8, 0xD7U, (u32) &lbl_80211A04, M2C_BITWISE(f32, temp_ret), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                        return;
                    }
                    M2C_FIELD(arg0, u8 *, 0x74) = 0U;
                    M2C_FIELD(arg0, u32 *, 0x34) = 4U;
                    fn_80195170(M2C_FIELD(arg0, u32 *, 0x38), 0U, 0U, (u32) fn_800C50DC, arg0);
                case 4:
                    if ((s8) M2C_FIELD(arg0, u8 *, 0x74) != 0) {
                        M2C_FIELD(arg0, u8 *, 0x74) = 0U;
                        M2C_FIELD(arg0, u32 *, 0x34) = 5U;
                        fn_80194EF4(M2C_FIELD(arg0, u32 *, 0x38), M2C_FIELD(arg0, u32 *, 0x64), (u32) M2C_FIELD(arg0, s32 *, 0x54));
                    case 5:
                        if ((s8) M2C_FIELD(arg0, u8 *, 0x74) != 0) {
                            M2C_FIELD(arg0, s8 *, 0x75) = 1;
                            M2C_FIELD(arg0, u32 *, 0x34) = 0U;
                            return;
                        }
                    }
                } else {
                    fn_80194930(M2C_FIELD(arg0, u32 *, 0x38), ((s32)0), ((s32)0));
                    M2C_FIELD(arg0, u32 *, 0x38) = -1U;
                    fn_80160030(M2C_FIELD(arg0, s32 *, 0x78));
                    M2C_FIELD(arg0, s32 *, 0x78) = 0;
                    M2C_FIELD(arg0, u32 *, 0x34) = 0U;
                    return;
                }
            }
        }
        break;
    case 6:
        M2C_FIELD(arg0, s32 *, 0x60) = 0;
        M2C_FIELD(arg0, s32 *, 0x5C) = 0;
        M2C_FIELD(arg0, s32 *, 0x58) = 0;
        M2C_FIELD(arg0, u32 *, 0x34) = 7U;
        fn_80194EF4(M2C_FIELD(arg0, u32 *, 0x38), arg0 + 0x2C0, 0x20U);
        return;
    case 8:
        M2C_FIELD(arg0, u32 *, 0x34) = 9U;
        var_r5 = 0x19000;
        temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x50);
        if (temp_r0_2 <= 0x19000) {
            var_r5 = temp_r0_2;
        }
        fn_80194EF4(M2C_FIELD(arg0, u32 *, 0x38), (u32) M2C_FIELD(arg0, s32 *, 0x78), (u32) var_r5);
        /* fallthrough */
    case 9:
        if (((s32) M2C_FIELD(arg0, s32 *, 0x58) != 0) && ((u32) M2C_FIELD((arg0 + (M2C_FIELD(arg0, u32 *, 0x44) * 4)), u32 *, 0x2E0) != 0U)) {
            OSDisableInterrupts();
            M2C_FIELD(((u8 *)&lbl_8029C640 + (M2C_FIELD(arg0, u32 *, 0x44) * 0x44)), s32 *, 0x1C) = (s32) (M2C_FIELD(arg0, s32 *, 0x60) * 0x19000);
            M2C_FIELD(arg0, s32 *, 0x60) = (s32) M2C_FIELD(arg0, s32 *, 0x5C);
            M2C_FIELD(((u8 *)&lbl_8029C640 + (M2C_FIELD(arg0, u32 *, 0x44) * 0x44)), s32 *, 0x24) = (s32) M2C_FIELD(arg0, s32 *, 0x58);
            M2C_FIELD(arg0, s32 *, 0x58) = 0;
            OSEnableInterrupts();
            temp_r3_2 = M2C_FIELD(arg0, u32 *, 0x44);
            temp_r4 = (void *) (arg0 + (temp_r3_2 * 4));
            M2C_FIELD(temp_r4, M2C_UNK (**)(u32, void *), 0x2E0)(temp_r3_2, temp_r4);
            return;
        }
        break;
    case 10:
        if (((s32) M2C_FIELD(arg0, s32 *, 0x58) != 0) && ((u32) M2C_FIELD((arg0 + (M2C_FIELD(arg0, u32 *, 0x44) * 4)), u32 *, 0x2E0) != 0U)) {
            OSDisableInterrupts();
            M2C_FIELD(((u8 *)&lbl_8029C640 + (M2C_FIELD(arg0, u32 *, 0x44) * 0x44)), s32 *, 0x1C) = (s32) (M2C_FIELD(arg0, s32 *, 0x60) * 0x19000);
            M2C_FIELD(arg0, s32 *, 0x60) = (s32) M2C_FIELD(arg0, s32 *, 0x5C);
            M2C_FIELD(((u8 *)&lbl_8029C640 + (M2C_FIELD(arg0, u32 *, 0x44) * 0x44)), s32 *, 0x24) = (s32) M2C_FIELD(arg0, s32 *, 0x58);
            M2C_FIELD(arg0, s32 *, 0x58) = 0;
            OSEnableInterrupts();
            temp_r3_3 = M2C_FIELD(arg0, u32 *, 0x44);
            temp_r4_2 = (void *) (arg0 + (temp_r3_3 * 4));
            M2C_FIELD(temp_r4_2, M2C_UNK (**)(u32, void *), 0x2E0)(temp_r3_3, temp_r4_2);
        }
        M2C_FIELD(((u8 *)&lbl_8029C640 + (M2C_FIELD(arg0, u32 *, 0x44) * 0x44)), s16 *, 0x38) = 3;
        M2C_FIELD(((u8 *)&lbl_8029C640 + (M2C_FIELD(arg0, u32 *, 0x44) * 0x44)), s32 *, 0x40) = 0;
        M2C_FIELD(((u8 *)&lbl_8029C640 + (M2C_FIELD(arg0, u32 *, 0x44) * 0x44)), s32 *, 0x14) = (s32) M2C_FIELD(arg0, s32 *, 0x54);
        temp_r3_4 = M2C_FIELD(arg0, u32 *, 0x44);
        if (((s8) M2C_FIELD((arg0 + temp_r3_4), u8 *, 0x80) != 0) || (temp_r12 = M2C_FIELD((arg0 + (temp_r3_4 * 4)), s32 (**)(), 0x2E0), ((!temp_r12) != 0)) || (temp_r12() <= 0)) {
            M2C_FIELD(arg0, s32 *, 0x40) = (s32) (M2C_FIELD(arg0, s32 *, 0x40) - 1);
            temp_r4_3 = M2C_FIELD(arg0, u32 *, 0x44);
            if (temp_r4_3 >= (u32) (M2C_FIELD(arg0, u32 *, 0x3C) - 1)) {
                fn_80194930(M2C_FIELD(arg0, u32 *, 0x38), temp_r4_3, ((s32)0));
                M2C_FIELD(arg0, u32 *, 0x38) = -1U;
                fn_80160030((s32) M2C_FIELD(arg0, u32 *, 0x64));
                fn_80160030(M2C_FIELD(arg0, s32 *, 0x78));
                M2C_FIELD(arg0, s8 *, 0x75) = 0;
                M2C_FIELD(arg0, u32 *, 0x64) = 0U;
                M2C_FIELD(arg0, s32 *, 0x78) = 0;
                M2C_FIELD(arg0, u32 *, 0x34) = 0U;
                return;
            }
            if ((s32) M2C_FIELD(arg0, s32 *, 0x40) != 0) {
                M2C_FIELD(arg0, u32 *, 0x34) = 6U;
                return;
            }
            M2C_FIELD(arg0, u32 *, 0x34) = 0U;
        }
        break;
    }
}
