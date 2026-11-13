#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_11_3E51C(void *);                        /* extern */
M2C_UNK fn_11_3E554(void *);                        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_11_data_C0;
__declspec(section ".data") extern f32 lbl_11_rodata_7AC;
__declspec(section ".data") extern const f32 lbl_11_rodata_7C4;
extern M2C_UNK lbl_802A2B50;

    extern M2C_UNK arg_sp150;
    extern M2C_UNK arg_spE8;
    extern M2C_UNK arg_spE4;
    extern M2C_UNK arg_spE0;
    extern M2C_UNK arg_sp78;
    extern M2C_UNK arg_sp74;
    extern M2C_UNK arg_sp70;
    extern M2C_UNK arg_spF4;
    extern M2C_UNK arg_spF0;
    extern M2C_UNK arg_sp88;
    extern M2C_UNK arg_sp84;
    extern M2C_UNK arg_sp80;
    extern M2C_UNK arg_sp158;
    extern M2C_UNK arg_sp154;
    extern M2C_UNK arg_sp14;
    extern M2C_UNK arg_sp168;
    extern M2C_UNK arg_sp164;
    extern M2C_UNK arg_sp160;
    extern M2C_UNK arg_spF8;
void fn_11_7C40(u8 * __restrict arg0, void * __restrict arg_sp0, s16 arg_sp10, M2C_UNK arg_sp20, s32 arg_sp60, M2C_UNK arg_sp90, s32 arg_spD0, M2C_UNK arg_sp100, s32 arg_sp140, M2C_UNK arg_sp170) {
    u8 *self = arg0;
    f32 temp_f1;
    f32 temp_f1_2;
    s32 *var_r26;
    s32 *var_r29;
    s32 temp_r4;
    s32 temp_r5;
    s32 var_r27;
    s32 var_r27_2;
    u16 var_r3;
    void *temp_r31;

    u8 *sp;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0x1E0 - ((s32) sp & ~0xFFFFFFF0))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    temp_r5 = M2C_FIELD(self, s32 *, 0x114) * 0x50;
    temp_r31 = (u8 *)&temp_r5 + lbl_11_data_C0;
    fn_80070C78(self + 0x80, (s32) &lbl_11_data_C0, temp_r5);
    temp_f1 = M2C_BITWISE(f32, fn_80070B80(((s32)0)));
    ((s32)0);
    if (temp_f1 != lbl_11_rodata_7AC) {
        arg_sp70 = M2C_FIELD(&lbl_802A2B50, f32 *, 0);
        arg_sp74 = M2C_FIELD(&lbl_802A2B50, f32 *, 4);
        arg_sp78 = M2C_FIELD(&lbl_802A2B50, f32 *, 8);
        arg_spE0 = M2C_FIELD(temp_r31, f32 *, 0x10);
        arg_spE4 = M2C_FIELD(temp_r31, f32 *, 0x14);
        arg_spE8 = M2C_FIELD(temp_r31, f32 *, 0x18);
        arg_sp150 = M2C_FIELD(temp_r31, f32 *, 0x20);
        arg_sp154 = M2C_FIELD(temp_r31, f32 *, 0x24);
        arg_sp158 = M2C_FIELD(temp_r31, f32 *, 0x28);
        arg_sp80 = M2C_FIELD(self, s32 *, 0x90);
        temp_r4 = M2C_FIELD(self, s32 *, 0x94);
        arg_sp84 = temp_r4;
        arg_sp88 = M2C_FIELD(self, s32 *, 0x98);
        arg_spF0 = M2C_FIELD(&lbl_802A2B50, f32 *, 0);
        arg_spF4 = M2C_FIELD(&lbl_802A2B50, f32 *, 4);
        arg_spF8 = M2C_FIELD(&lbl_802A2B50, f32 *, 8);
        arg_sp160 = M2C_FIELD(&lbl_802A2B50, f32 *, 0);
        arg_sp164 = M2C_FIELD(&lbl_802A2B50, f32 *, 4);
        arg_sp168 = M2C_FIELD(&lbl_802A2B50, f32 *, 8);
        var_r3 = M2C_FIELD(self, s32 *, 0x154) - temp_r4;
        if ((s32) var_r3 >= 0x8000) {
            var_r3 += 0xFFFF0000;
        }
        arg_spF4 = M2C_BITWISE(f32, var_r3);
        arg_sp160 = M2C_FIELD(self, f32 *, 0x150);
        arg_sp60 = M2C_FIELD(temp_r31, s32 *, 0);
        arg_spD0 = M2C_FIELD(temp_r31, s32 *, 4);
        arg_sp140 = M2C_FIELD(temp_r31, s32 *, 8);
        arg_sp10 = M2C_BITWISE(s16, M2C_FIELD(&lbl_802A2B50, f32 *, 0));
        arg_sp10 = M2C_BITWISE(s16, M2C_FIELD(&lbl_802A2B50, f32 *, 4));
        arg_sp14 = M2C_BITWISE(s16, M2C_FIELD(&lbl_802A2B50, f32 *, 8));
        fn_80014E84((u32) &arg_sp20, (u32) &arg_sp10, 2U, (u32) (self + 0x80));
        var_r26 = &arg_sp60;
        var_r27 = 0;
        var_r29 = var_r26;
        do {
            arg_sp10 = (s16) M2C_FIELD(var_r29, s32 *, 0x20);
            arg_sp10 = (s16) M2C_FIELD(var_r29, s32 *, 0x24);
            arg_sp14 = (s16) M2C_FIELD(var_r29, s32 *, 0x28);
            temp_f1_2 = M2C_BITWISE(f32, fn_80014E84((u32) (var_r29 + 0x30), (u32) &arg_sp10, 2U, (u32) (var_r29 + 0x10)));
            var_r27 += 1;
            var_r29 += 0x70;
        } while (var_r27 < 3);
        fn_800148BC(M2C_BITWISE(f32, fn_800148BC(M2C_BITWISE(f32, fn_800148BC(temp_f1_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_8008ABB4();
        fn_11_3E554(self);
        if (lbl_11_rodata_7C4 == temp_f1) {
            if ((s32) M2C_FIELD(temp_r31, s32 *, 8) != 0) {
                fn_8015D214((s32) &arg_sp170);
                fn_80162108();
            }
            fn_8015D214((s32) &arg_sp100);
            fn_80162108();
            fn_8008ABB4();
            fn_8015D214((s32) &arg_sp90);
            fn_80162108();
        } else {
            var_r27_2 = 0;
            do {
                fn_8015D214((s32) (var_r26 + 0x30));
                fn_801621B0(*var_r26, ((s32)0));
                var_r27_2 += 1;
                var_r26 += 0x70;
            } while (var_r27_2 < 3);
        }
        fn_11_3E51C(self);
    }
}
