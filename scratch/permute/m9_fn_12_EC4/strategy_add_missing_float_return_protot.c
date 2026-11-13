#include "types.h"

s32 *fn_12_2E40(u32, M2C_UNK *, s32);               /* extern */
extern void fn_12_11BC();
extern void fn_8002010C(s32, s32, s32);
extern void fn_12_2C54();
__declspec(section ".data") extern M2C_UNK lbl_12_data_33C;
__declspec(section ".data") extern const f32 lbl_12_rodata_234;
__declspec(section ".data") extern const f32 lbl_12_rodata_238;
__declspec(section ".data") extern const f32 lbl_12_rodata_23C;
__declspec(section ".data") extern f32 lbl_12_rodata_240;
__declspec(section ".data") extern const f32 lbl_12_rodata_248;
__declspec(section ".data") extern const f32 lbl_12_rodata_24C;
__declspec(section ".data") extern f32 lbl_12_rodata_250;
extern M2C_UNK lbl_802B2900;

    extern M2C_UNK fn_80123034;
    extern M2C_UNK fn_801239BC;
u32 fn_12_EC4(s32 arg0, u32 arg1) {
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    u32 sp30;
    u32 *sp2C;
    u32 sp28;
    u32 *sp24;
    u32 sp20;
    u32 *sp1C;
    u32 sp18;
    u32 *sp14;
    M2C_UNK spC;
    s32 sp8;
    s32 *temp_r3_3;
    s32 var_r27;
    u32 *temp_r3_2;
    u32 *temp_r4;
    u32 temp_r3;
    u32 temp_ret;
    u32 var_r28;
    u8 var_r4;

    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x3C0);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 4U, 0x7BU);
        M2C_FIELD(temp_r3, s16 *, 0xC8) = 0xC100;
        M2C_FIELD(temp_r3, u32 (**)(void *, void *, void *), 0xC4) = (unsigned int (*)(void *, void *, void *)) (fn_801239BC);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) & 0xFFFFFFFD);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_12_11BC);
        M2C_FIELD(temp_r3, u32 (**)(u32, f32, f32, f32), 0x2C) = (unsigned int (*)(unsigned int, float, float, float)) (fn_80123034);
        if (fn_80123238(temp_r3, arg1) != 0) {
            M2C_FIELD(temp_r3, u16 *, 0x100) = (u16) (M2C_FIELD(temp_r3, u16 *, 0x100) & 0xFFFFEFFF);
            M2C_FIELD(temp_r3, f32 *, 0x184) = (f32) lbl_12_rodata_234;
            M2C_FIELD(temp_r3, M2C_UNK **, 0x1D8) = (int *) (&fn_12_2C54);
            M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x16B5;
            fn_8001F4C0((void *) temp_r3, 0x4B0);
            M2C_FIELD(temp_r3, s16 *, 0xE4) = 6;
            M2C_FIELD(temp_r3, f32 *, 0x180) = (f32) lbl_12_rodata_234;
            var_r4 = 0;
            M2C_FIELD(temp_r3, s16 *, 0x1C4) = 0x30;
            M2C_FIELD(temp_r3, f32 *, 0x1CC) = (f32) lbl_12_rodata_238;
            M2C_FIELD(temp_r3, f32 *, 0x1D0) = (f32) lbl_12_rodata_23C;
            temp_r3_2 = M2C_FIELD(temp_r3, u32 **, 0x204);
            if ((temp_r3_2 != NULL) && ((u32) *temp_r3_2 == (u32) M2C_FIELD(temp_r3, u32 *, 0x208))) {
                var_r4 = 1;
            }
            if (!var_r4) {
                fn_800D335C((u32) &spC, temp_r3 + 0x204, temp_r3, 0x49U, 0U, 0U, 0U, 1U, lbl_12_rodata_240);
                sp14 = M2C_FIELD(temp_r3, u32 **, 0x204);
                sp18 = M2C_FIELD(temp_r3, u32 *, 0x208);
                fn_800D2D78(&sp14, temp_r3 + 0x210);
                temp_r4 = M2C_FIELD(temp_r3, u32 **, 0x204);
                sp1C = temp_r4;
                sp20 = M2C_FIELD(temp_r3, u32 *, 0x208);
                fn_800D2250(&sp1C, (s32) temp_r4);
                M2C_FIELD(temp_r3, s8 *, 0x230) = 0xFF;
                M2C_FIELD(temp_r3, s8 *, 0x231) = 0x4C;
                M2C_FIELD(temp_r3, s8 *, 0x232) = 0x7F;
                M2C_FIELD(temp_r3, s8 *, 0x233) = 0x7F;
                sp8 = (s32) M2C_FIELD(temp_r3, s8 *, 0x230);
                sp24 = M2C_FIELD(temp_r3, u32 **, 0x204);
                sp28 = M2C_FIELD(temp_r3, u32 *, 0x208);
                fn_800D1834(&sp24, &sp8, 0xFF);
                M2C_FIELD(temp_r3, f32 *, 0x210) = (f32) lbl_12_rodata_234;
                M2C_FIELD(temp_r3, f32 *, 0x214) = (f32) lbl_12_rodata_248;
                M2C_FIELD(temp_r3, f32 *, 0x218) = (f32) lbl_12_rodata_24C;
                sp34 = lbl_12_rodata_234;
                sp38 = lbl_12_rodata_234;
                *((s32 *) &sp3C) = lbl_12_rodata_250;
                fn_800131C4(&sp34, &sp34, temp_r3 + 0x120);
                fn_80123F20(temp_r3 + 0x220, (s32) &sp34);
                sp2C = M2C_FIELD(temp_r3, u32 **, 0x204);
                sp30 = M2C_FIELD(temp_r3, u32 *, 0x208);
                fn_800D32DC(&sp2C, 1, ((s32)0), ((s32)0));
            }
            *((s32 *) &var_r28) = temp_r3;
            var_r27 = 0;
            do {
                M2C_FIELD(var_r28, s32 **, 0x234) = fn_12_2E40(temp_r3, &lbl_12_data_33C, 4 & ~-((var_r27 == 0) & 1));
                temp_r3_3 = M2C_FIELD(var_r28, s32 **, 0x234);
                if (temp_r3_3 != NULL) {
                    M2C_FIELD(var_r28, s32 *, 0x238) = (s32) *temp_r3_3;
                }
                var_r27 += 1;
                var_r28 += 8;
            } while (var_r27 < 2);
        } else {
            fn_8003CFD0((u32) &lbl_802B2900, temp_r3);
        }
    }
    return temp_r3;
}
