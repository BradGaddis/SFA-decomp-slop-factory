#include "types.h"
extern "C" {
u32 fn_8016F89C(u32);

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern u32 lbl_80385B14;
extern const f32 lbl_8038A4A8;

u32 fn_80113334(u32 arg0) {
    M2C_UNK *var_r3;
    f32 temp_f0;
    f32 temp_f0_2;
    s32 var_r30;
    s32 var_r30_2;

    var_r3 = &lbl_802A2B60;
    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) == 5) && ((u32) lbl_80385B14 < 4U) && ((u8) M2C_FIELD(arg0, u8 *, 0x19C) != 0) && ((s32) M2C_FIELD(arg0, s32 *, 0x34) != 0) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0)) {
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x18C);
        var_r30 = 0;
        M2C_FIELD(arg0, f32 *, 0x104) = temp_f0;
        M2C_FIELD(arg0, f32 *, 0x100) = temp_f0;
        M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (M2C_FIELD(arg0, f32 *, 0x11C) * M2C_FIELD(arg0, f32 *, 0x198));
        do {
            M2C_FIELD(arg0, s32 *, 0x108) = (s32) (M2C_FIELD(arg0, s32 *, 0x108) + 0x4000);
            fn_8016F89C(arg0 + 0xE0);
            var_r30 += 1;
        } while (var_r30 < 4);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x188) != 0) {
            temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x190);
            var_r30_2 = 0;
            M2C_FIELD(arg0, f32 *, 0x154) = temp_f0_2;
            M2C_FIELD(arg0, f32 *, 0x150) = temp_f0_2;
            M2C_FIELD(arg0, f32 *, 0x16C) = (f32) M2C_FIELD(arg0, f32 *, 0x194);
            M2C_FIELD(arg0, f32 *, 0x16C) = (f32) (M2C_FIELD(arg0, f32 *, 0x16C) * M2C_FIELD(arg0, f32 *, 0x198));
            do {
                M2C_FIELD(arg0, s32 *, 0x158) = (s32) (M2C_FIELD(arg0, s32 *, 0x158) + 0x4000);
                fn_8016F89C(arg0 + 0x130);
                var_r30_2 += 1;
            } while (var_r30_2 < 4);
        }
        M2C_FIELD(arg0, f32 *, 0x7C) = (f32) (M2C_FIELD(arg0, f32 *, 0x7C) * M2C_FIELD(arg0, f32 *, 0x198));
        fn_8016F89C(arg0 + 0x40);
        M2C_FIELD(arg0, f32 *, 0xA4) = (f32) (lbl_8038A4A8 * (f32) M2C_FIELD(arg0, s32 *, 0x3C));
        M2C_FIELD(arg0, f32 *, 0xCC) = (f32) (M2C_FIELD(arg0, f32 *, 0xCC) * M2C_FIELD(arg0, f32 *, 0x198));
        var_r3 = (int *)(fn_8016F89C(arg0 + 0x90));
    }
    return (u32) var_r3;
}

}
