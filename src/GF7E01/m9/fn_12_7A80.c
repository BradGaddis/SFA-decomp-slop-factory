#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_12_8868(); /* extern */
__declspec(section ".data") extern f32 lbl_12_rodata_3B8;
__declspec(section ".data") extern f32 lbl_12_rodata_3C4;
__declspec(section ".data") extern f32 lbl_12_rodata_3E0;
__declspec(section ".data") extern f32 lbl_12_rodata_3E8;
__declspec(section ".data") extern f32 lbl_12_rodata_408;
__declspec(section ".data") extern f32 lbl_12_rodata_40C;
__declspec(section ".data") extern f32 lbl_12_rodata_410;
__declspec(section ".data") extern f32 lbl_12_rodata_414;
extern M2C_UNK lbl_8021D22C;
extern M2C_UNK lbl_802B2900;
extern f32 fn_8015ECE4(void *);
extern const f32 lbl_80223CE8[];
extern M2C_UNK fn_80124060(u32, u32, u32, f32);
extern f32 lbl_80385B08;

void fn_12_7A80(u8 *arg0) {
    u8 sp50[16] __attribute__((aligned(16)));
    u8 sp40[16] __attribute__((aligned(16)));
    u8 sp30[16] __attribute__((aligned(16)));
    u8 sp20[16] __attribute__((aligned(16)));
    u8 sp10[16] __attribute__((aligned(16)));

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f31;
    f32 var_f1;
    u16 temp_r3;
    u32 *temp_r30;
    u32 *temp_r9;

    if (((u32) M2C_FIELD(arg0, u32 *, 0x150) != (u32) M2C_FIELD(arg0, u32 *, 0x10)) || ((u32) M2C_FIELD(arg0, u32 *, 0x154) != (u32) *M2C_FIELD(arg0, u32 **, 0x10))) {
        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        return;
    }
    fn_801243BC(arg0 + 0xE8);
    temp_r30 = M2C_FIELD(arg0, u32 **, 0x10);
    if ((s32) M2C_FIELD(temp_r30, u8 *, 0xFE) == 1) {
        fn_8001DA20(0U, (u32) &sp40[0]);
        fn_8015E8A8((M2C_UNK *)&sp50[0], (void *)&sp40[0], arg0 + 0x70);
        temp_f31 = fn_8015ECE4((void *)&sp50[0]);
        fn_8015E904((void *)&sp50[0], (u8 *)&sp50[0]);
        fn_800315D8((u32) (arg0 + 0x110), (u32) (M2C_UNK *)&sp50[0], 0x1AEU, lbl_12_rodata_3E8);
        fn_80123F20((s32) (arg0 + 0x90), (s32) (arg0 + 0x110));
        M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) - M2C_FIELD(temp_r30, s32 *, 0x90));
        M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) - M2C_FIELD(temp_r30, s32 *, 0x94));
        M2C_FIELD(arg0, s32 *, 0x98) = (s32) (M2C_FIELD(arg0, s32 *, 0x98) - M2C_FIELD(temp_r30, s32 *, 0x98));
        temp_r9 = M2C_FIELD(arg0, u32 **, 0x10);
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x11C);
        if (temp_f1 <= lbl_12_rodata_3B8) {
            temp_f1_2 = M2C_FIELD(temp_r9, f32 *, 0x1C8);
            if (temp_f1_2 <= lbl_12_rodata_3B8) {
                M2C_FIELD(temp_r9, f32 *, 0x1C8) = (f32) lbl_12_rodata_3B8;
                *(f32 *)&sp30[0x0] = lbl_12_rodata_408;
                *(f32 *)&sp30[0x4] = lbl_12_rodata_40C;
                *(f32 *)&sp30[0x8] = lbl_12_rodata_410;
                fn_12_8868(arg0, (void *)&sp50[0], (void *)&sp30[0], temp_f31, lbl_12_rodata_414);
            } else {
                M2C_FIELD(temp_r9, f32 *, 0x1C8) = (f32) (temp_f1_2 - lbl_80385B08);
            }
        } else {
            M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (temp_f1 - lbl_80385B08);
        }
    }
    fn_80124060((u32) arg0, (u32) (arg0 + 0x70), 0x40U, lbl_80223CE8[0x3C6]);
    temp_r3 = M2C_FIELD(arg0, u16 *, 0x100);
    if (temp_r3 & 0x4000) {
        if (temp_r3 & 0x2000) {
            fn_8009145C(0x46U, (u32) (arg0 + 0x70), 0U, 0U, lbl_12_rodata_3C4, lbl_12_rodata_3B8);
            fn_80160E14(M2C_FIELD(arg0, u32 *, 0xA8), -1U, (u32) &sp20[0]);
            if (lbl_12_rodata_3B8 != *(f32 *)&sp20[0xc]) {
                var_f1 = lbl_12_rodata_3E0 * *(f32 *)&sp20[0xc];
            } else {
                var_f1 = lbl_12_rodata_3C4;
            }
            fn_800D335C((u32) &sp10[0], 0U, 0U, 0x18U, (u32) (arg0 + 0x70), 0U, 0U, 1U, var_f1);
            M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFDFFF);
            fn_80121C0C((u32) (arg0 + 0x70), (u32) &lbl_8021D22C, 5U);
            return;
        }
        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    }
}
