#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8002010C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80020288(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003A450(M2C_UNK);
extern "C" M2C_UNK fn_8003CFD0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003D1D4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800447A4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800464D8(M2C_UNK);
extern "C" M2C_UNK fn_800466A4(void *, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80047334(void *);
extern "C" M2C_UNK fn_80047A38(M2C_UNK);
extern "C" M2C_UNK fn_800483B8(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80049B98(M2C_UNK);
extern "C" M2C_UNK fn_80067D2C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8008C92C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, f32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

M2C_UNK fn_80047A38(u32);                           /* extern */
M2C_UNK fn_80047A90(u32);                           /* extern */
f32 fn_80047C18(u32, u32, u32, f32);                /* extern */
extern "C" void fn_8005729C();
__declspec(section ".data") extern M2C_UNK lbl_80227B58;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern "C" const f32 lbl_803879E4;
extern "C" const f32 lbl_803879E8;
extern "C" const f32 lbl_80387A00;

    extern M2C_UNK fn_800559EC;
    extern M2C_UNK fn_80055A4C;
    extern M2C_UNK fn_8005711C;
    extern M2C_UNK fn_80055918;
    extern M2C_UNK fn_800558B0;
extern "C" u32 fn_800554C8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, void *arg_sp0, M2C_UNK arg_sp10) {
    f32 var_f1;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r5;
    u8 temp_r3_3;

    u8 *sp;
    u32 saved_reg_r28;
    u32 saved_reg_r29;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_lr;
    *(sp + (-0x30 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, s32 *, -4) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -8) = (s32) saved_reg_r30;
    M2C_FIELD(sp, s32 *, -0xC) = (s32) saved_reg_r29;
    if (M2C_FIELD(sp, s32 *, -0xC)) M2C_FIELD(sp, s32 *, -0x10) = (s32) saved_reg_r28;
    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x340);
    if (temp_r3 != 0) {
        temp_r3_2 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r3, -1, 0x190);
        if (temp_r3_2 != 0) {
            M2C_FIELD(temp_r3, u32 *, 0x338) = temp_r3_2;
            M2C_FIELD(temp_r3, s8 *, 0x2B0) = (s8) arg3;
            M2C_FIELD(temp_r3, s8 *, 0x2B1) = (s8) *((u8 *)&lbl_80227B58 + (arg3 * 2));
            M2C_FIELD(temp_r3, s8 *, 0x2B2) = 1;
            M2C_FIELD(temp_r3, s8 *, 0x100) = 2;
            M2C_FIELD(temp_r3, s8 *, 0x101) = (s8) arg1;
            M2C_FIELD(temp_r3, u8 *, 0x2C0) = 0U;
            if ((s32) arg1 != 2) {
                if ((s32) arg1 < 2) {
                    if ((s32) arg1 != 0) {
                        if ((s32) arg1 < 0) {

                        } else {
                            M2C_FIELD(temp_r3, u8 *, 0x2C0) = 8U;
                        }
                    } else {
                        M2C_FIELD(temp_r3, u8 *, 0x2C0) = 4U;
                    }
                } else if ((s32) arg1 != 4) {
                    if ((s32) arg1 < 4) {
                        M2C_FIELD(temp_r3, u8 *, 0x2C0) = 4U;
                    }
                } else {
                    M2C_FIELD(temp_r3, u8 *, 0x2C0) = 4U;
                }
            } else {
                M2C_FIELD(temp_r3, u8 *, 0x2C0) = 7U;
            }
            M2C_FIELD(temp_r3, u16 *, 0x102) = 0xDU;
            if (M2C_FIELD(temp_r3, u8 *, 0x2C0) & 1) {
                M2C_FIELD(temp_r3, u16 *, 0x102) = (u16) (M2C_FIELD(temp_r3, u16 *, 0x102) | 0x80);
            }
            fn_800466A4((void *) temp_r3, 2, (s32) arg2);
            if (!(M2C_FIELD(temp_r3, u8 *, 0x2C0) & 2)) {
                M2C_FIELD(temp_r3, s8 *, 0x253) = 0;
            }
            if (M2C_FIELD(temp_r3, u8 *, 0x2C0) & 8) {
                M2C_FIELD(temp_r3, s8 *, 0x250) = 0;
            }
            if ((s32) arg2 == 0) {
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 1) {
                    var_f1 = M2C_BITWISE(f32, fn_800483B8(temp_r3, 1U));
                } else {
                    var_f1 = M2C_BITWISE(f32, fn_800483B8(temp_r3, 0U));
                }
            } else {
                var_f1 = M2C_BITWISE(f32, fn_800483B8(temp_r3, 2U));
            }
            fn_8002010C(temp_r3, 6U, var_f1, ((s32)0));
            if (M2C_FIELD(temp_r3, u8 *, 0x2C0) & 2) {
                M2C_FIELD(temp_r3, s16 *, 0xDC) = fn_80067D2C((u32) M2C_FIELD(temp_r3, s16 *, 0x25E), temp_r3, 0U, temp_r3 + 0x40, M2C_FIELD(temp_r3, u16 *, 0x102) | 0x1800);
                M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x2020);
            } else {
                M2C_FIELD(temp_r3, s16 *, 0xDC) = -1;
                M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | 0x20);
            }
            M2C_FIELD(temp_r3, u32 (**)(void *, void *), 0xC4) = (unsigned int (*)(void *, void *)) (fn_8005711C);
            M2C_FIELD(temp_r3, s8 *, 0xE6) = 7;
            M2C_FIELD(temp_r3, M2C_UNK **, 0xF4) = (int *) (&fn_8005729C);
            M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) lbl_803879E4;
            M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) lbl_803879E4;
            M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) lbl_803879E4;
            M2C_FIELD(temp_r3, s32 *, 0x98) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x94) = 0;
            M2C_FIELD(temp_r3, s32 *, 0x90) = 0;
            fn_8003A450(temp_r3 + 0x104);
            M2C_FIELD(temp_r3, s16 *, 0x10C) = 0;
            fn_80047A90(temp_r3);
            fn_80047A38(temp_r3);
            fn_80047334((void *) temp_r3);
            fn_800464D8((s32) temp_r3);
            M2C_FIELD(M2C_FIELD(temp_r3, u32 *, 0x338), s8 *, 0x48) = 0;
            temp_r5 = M2C_FIELD(temp_r3, u32 *, 0x338);
            M2C_FIELD(temp_r5, s8 *, 0x180) = 0;
            M2C_FIELD(temp_r3, f32 *, 0x110) = (f32) lbl_80387A00;
            M2C_FIELD(temp_r3, s32 *, 0x2AC) = 0;
            M2C_FIELD(temp_r3, f32 *, 0x330) = (f32) lbl_803879E8;
            M2C_FIELD(temp_r3, f32 *, 0x334) = (f32) lbl_803879E8;
            fn_8008C92C(temp_r3 + 0x80, temp_r3 + 0x2F8, temp_r3 + 0x31C, (u32) &arg_sp10, temp_r3, 6U, 1U, M2C_BITWISE(f32, fn_8008C92C(temp_r3 + 0x80, temp_r3 + 0x2E0, temp_r3 + 0x310, temp_r3 + 0x2D0, temp_r3, 6U, 0U, (f32)(fn_80047C18(temp_r3, arg1, temp_r5, lbl_80387A00)) , ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_80049B98(temp_r3);
            temp_r3_3 = M2C_FIELD(temp_r3, u8 *, 0x2C0);
            if (temp_r3_3 & 2) {
                if (temp_r3_3 & 4) {
                    fn_800447A4(temp_r3, 0U, 1U, ((s32)0), ((s32)0));
                    fn_800447A4(temp_r3, 1U, 1U, ((s32)0), ((s32)0));
                } else {
                    fn_800447A4(temp_r3, 0U, 0U, ((s32)0), ((s32)0));
                    fn_800447A4(temp_r3, 1U, 0U, ((s32)0), ((s32)0));
                }
            }
            fn_80020288((s32) temp_r3, 6);
            M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_80055A4C);
            M2C_FIELD(temp_r3, void (**)(void *), 0x24) = (void (*)(void *)) (fn_800559EC);
            M2C_FIELD(temp_r3, void (**)(void *), 0x2C) = (void (*)(void *)) (fn_80055918);
            M2C_FIELD(temp_r3, void (**)(void *), 0x28) = (void (*)(void *)) (fn_800558B0);
            M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
            goto block_36;
        }
        fn_8003CFD0((u32) &lbl_802B2900, temp_r3);
        return 0U;
    }
block_36:
    return temp_r3;
}
