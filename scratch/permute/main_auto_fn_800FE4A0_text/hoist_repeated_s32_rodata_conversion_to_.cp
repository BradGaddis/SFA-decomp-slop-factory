#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802D94D0;
extern "C" f32 lbl_803862F8;
extern "C" f32 lbl_803862FC;
extern "C" u8 *lbl_8038631C;
extern "C" u8 *lbl_80386328;
extern "C" const f32 lbl_80389D50;
extern "C" const f32 lbl_80389D58;
extern "C" const f32 lbl_80389D5C;
extern "C" f32 lbl_80389DA8;
extern "C" f32 lbl_80389DAC;

extern "C" u32 fn_800FE4A0(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 temp_f1;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r8;
    u16 temp_r3;
    u16 temp_r3_2;
    u16 temp_r3_3;
    u32 var_r3;
    u8 temp_r0;
    void *temp_r3_4;
    void *temp_r5;
    void *temp_r5_2;
    void *temp_r7;
    void *temp_r7_2;

    var_r3 = arg0;
    if ((s32) var_r3 >= 0) {
        if ((s32) var_r3 >= 4) {
            return var_r3;
        }
        if ((void *) lbl_80386328 != NULL) {
            temp_r0 = M2C_FIELD(((u8 *)&lbl_802A2B60 + (var_r3 * 0x48)), u8 *, 0x13);
            temp_r8 = ((u32) CLZ(1 - (s8) temp_r0) >> 3U) & 0x1FFFFFFC;
            temp_r7 = lbl_8038631C + temp_r8;
            temp_f1 = M2C_FIELD(temp_r7, f32 *, 0x20);
            if ((temp_f1 != lbl_80389D50) && ((s32) *(lbl_8038631C + temp_r8) != 0)) {
                temp_r6 = M2C_FIELD(temp_r7, s32 *, 8);
                if (temp_r6 != 0) {
                    M2C_FIELD(temp_r7, f32 *, 0x30) = (f32) ((lbl_80389D5C / temp_f1) / (f32) (temp_r6 * 2));
                    M2C_FIELD(lbl_8038631C, f32 *, 0x48) = (f32) ((s32) M2C_FIELD((lbl_8038631C + temp_r8), s32 *, 8) / (s32) *(lbl_8038631C + temp_r8));
                }
            }
            temp_r7_2 = (u8 *)&lbl_802D94D0 + (var_r3 * 0x38);
            if ((s32) M2C_FIELD(temp_r7_2, u16 *, 0x18) != (s32) arg1) {
                temp_r6_2 = var_r3 * 0x10;
                M2C_FIELD((lbl_80386328 + (var_r3 * 4)), f32 *, 0x90) = (f32) lbl_80389D50;
                temp_r5 = lbl_80386328 + (temp_r6_2 + 0xC0);
                M2C_FIELD(temp_r5, f32 *, 0) = (f32) M2C_FIELD(lbl_80386328, f32 *, 0xA0);
                M2C_FIELD(temp_r5, f32 *, 4) = (f32) M2C_FIELD(lbl_80386328, f32 *, 0xA4);
                M2C_FIELD(temp_r5, f32 *, 8) = (f32) M2C_FIELD(lbl_80386328, f32 *, 0xA8);
                M2C_FIELD(temp_r5, f32 *, 0xC) = (f32) M2C_FIELD(lbl_80386328, f32 *, 0xAC);
                temp_r3_4 = lbl_80386328 + (temp_r6_2 + 0x100);
                M2C_FIELD(temp_r3_4, f32 *, 0) = (f32) M2C_FIELD(lbl_80386328, f32 *, 0xB0);
                M2C_FIELD(temp_r3_4, f32 *, 4) = (f32) M2C_FIELD(lbl_80386328, f32 *, 0xB4);
                M2C_FIELD(temp_r3_4, f32 *, 8) = (f32) M2C_FIELD(lbl_80386328, f32 *, 0xB8);
                M2C_FIELD(temp_r3_4, f32 *, 0xC) = (f32) M2C_FIELD(lbl_80386328, f32 *, 0xBC);
            }
            M2C_FIELD(temp_r7_2, u16 *, 0x18) = (u16) arg1;
            temp_r5_2 = lbl_8038631C + (((s8) temp_r0 == 1) * 4);
            var_r3 = (u32) a = (s32) lbl_803862F8;   /* once, before the first call that uses it */;
            M2C_FIELD(temp_r7_2, s16 *, 0x1A) = (s16) var_r3;
            M2C_FIELD(temp_r7_2, s16 *, 0x1C) = (s16) lbl_803862FC;
            if (M2C_FIELD(temp_r5_2, f32 *, 0x20) != lbl_80389D50) {
                switch ((s32) arg1) {               /* irregular */
                case 1:
                    M2C_FIELD(temp_r7_2, u16 *, 0x1E) = 0x133U;
                    M2C_FIELD(temp_r7_2, s16 *, 0x20) = 0x133;
                    temp_r3 = M2C_FIELD(temp_r7_2, u16 *, 0x1E);
                    M2C_FIELD(temp_r7_2, f32 *, 0x24) = (f32) ((lbl_80389D5C / M2C_FIELD(temp_r5_2, f32 *, 0x20)) / (f32) temp_r3);
                    M2C_FIELD(temp_r7_2, f32 *, 0x2C) = (f32) lbl_80389DA8;
                    M2C_FIELD(temp_r7_2, f32 *, 0x30) = (f32) lbl_80389DA8;
                    return (u32) temp_r3;
                case 3:
                    M2C_FIELD(temp_r7_2, u16 *, 0x1E) = 0x90U;
                    M2C_FIELD(temp_r7_2, s16 *, 0x20) = 0x90;
                    temp_r3_2 = M2C_FIELD(temp_r7_2, u16 *, 0x1E);
                    M2C_FIELD(temp_r7_2, f32 *, 0x24) = (f32) (((lbl_80389D5C / M2C_FIELD(temp_r5_2, f32 *, 0x20)) / (f32) temp_r3_2) / M2C_FIELD(lbl_8038631C, f32 *, 0x48));
                    M2C_FIELD(temp_r7_2, f32 *, 0x2C) = (f32) lbl_80389DA8;
                    M2C_FIELD(temp_r7_2, f32 *, 0x30) = (f32) lbl_80389DA8;
                    return (u32) temp_r3_2;
                case 2:
                    temp_r3_3 = M2C_FIELD(temp_r7_2, u16 *, 0x1E);
                    M2C_FIELD(temp_r7_2, f32 *, 0x24) = (f32) (lbl_80389DAC / (f32) temp_r3_3);
                    M2C_FIELD(temp_r7_2, f32 *, 0x2C) = (f32) lbl_80389DA8;
                    M2C_FIELD(temp_r7_2, f32 *, 0x30) = (f32) lbl_80389D58;
                    return (u32) temp_r3_3;
                default:
                case 0:
                    M2C_FIELD(temp_r7_2, u16 *, 0x18) = 0U;
                    /* Duplicate return node #22. Try simplifying control flow for better match */
                    return var_r3;
                }
            } else {
                /* Duplicate return node #22. Try simplifying control flow for better match */
                return var_r3;
            }
        } else {
            /* Duplicate return node #22. Try simplifying control flow for better match */
            return var_r3;
        }
    } else {
        return var_r3;
    }
}
