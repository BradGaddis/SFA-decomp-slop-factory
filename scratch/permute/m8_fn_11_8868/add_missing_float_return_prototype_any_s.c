#include "types.h"

M2C_UNK fn_11_3E51C(void *);                        /* extern */
M2C_UNK fn_11_3E554(void *, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_7FC;
__declspec(section ".data") extern f32 lbl_11_rodata_828;
__declspec(section ".data") extern f32 lbl_11_rodata_834;
__declspec(section ".data") extern f32 lbl_11_rodata_838;
__declspec(section ".data") extern f32 lbl_11_rodata_83C;
__declspec(section ".data") extern f32 lbl_11_rodata_840;
__declspec(section ".data") extern f32 lbl_11_rodata_844;
__declspec(section ".data") extern f32 lbl_11_rodata_848;
__declspec(section ".data") extern f32 lbl_11_rodata_84C;
__declspec(section ".data") extern f32 lbl_11_rodata_850;
__declspec(section ".data") extern f32 lbl_11_rodata_854;
extern M2C_UNK lbl_802A2B50;

    extern M2C_UNK arg_sp64;
    extern M2C_UNK arg_sp60;
    extern M2C_UNK arg_sp280;
    extern M2C_UNK arg_sp210;
    extern M2C_UNK arg_sp1A0;
    extern M2C_UNK arg_sp130;
    extern M2C_UNK arg_spC0;
    extern M2C_UNK arg_sp148;
    extern M2C_UNK arg_sp144;
    extern M2C_UNK arg_sp140;
    extern M2C_UNK arg_spD8;
    extern M2C_UNK arg_spD4;
    extern M2C_UNK arg_spD0;
    extern M2C_UNK arg_sp68;
    extern M2C_UNK arg_sp70;
    extern M2C_UNK arg_sp298;
    extern M2C_UNK arg_sp294;
    extern M2C_UNK arg_sp290;
    extern M2C_UNK arg_sp228;
    extern M2C_UNK arg_sp224;
    extern M2C_UNK arg_sp220;
    extern M2C_UNK arg_sp1B8;
    extern M2C_UNK arg_sp1B4;
    extern M2C_UNK arg_sp1B0;
    extern M2C_UNK arg_sp1C4;
    extern M2C_UNK arg_sp1C0;
    extern M2C_UNK arg_sp158;
    extern M2C_UNK arg_sp154;
    extern M2C_UNK arg_sp150;
    extern M2C_UNK arg_spE8;
    extern M2C_UNK arg_spE4;
    extern M2C_UNK arg_spE0;
    extern M2C_UNK arg_sp78;
    extern M2C_UNK arg_sp74;
    extern M2C_UNK arg_sp2A8;
    extern M2C_UNK arg_sp2A4;
    extern M2C_UNK arg_sp2A0;
    extern M2C_UNK arg_sp238;
    extern M2C_UNK arg_sp234;
    extern M2C_UNK arg_sp230;
    extern M2C_UNK arg_sp1C8;
void fn_11_8868(u8 *arg0, s32 arg2, void *arg_sp0, M2C_UNK arg_sp10, s32 arg_sp50, M2C_UNK arg_sp80, M2C_UNK arg_spF0, M2C_UNK arg_sp160, M2C_UNK arg_sp1D0, M2C_UNK arg_sp240, M2C_UNK arg_sp2B0) {
    f32 temp_f1;
    s32 *var_r28;
    s32 *var_r29;
    s32 var_r27;
    s32 var_r27_2;
    s32 var_r27_3;
    u32 temp_ret;
    u32 temp_ret_2;

    u8 *sp;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0x320 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    fn_80070C78(arg0 + 0x80, (s32) &lbl_11_rodata_828, arg2);
    temp_f1 = M2C_BITWISE(f32, fn_80070B80(((s32)0)));
    ((s32)0);
    if (temp_f1 >= lbl_11_rodata_7FC) {
        arg_sp50 = 0x68A;
        arg_spC0 = 0x68B;
        arg_sp130 = 0x68C;
        arg_sp1A0 = 0x68D;
        arg_sp210 = 0x68E;
        arg_sp280 = 0x690;
        fn_11_3E554(arg0, 0x68E, 0x68D, 0x68C, 0x68B);
        arg_sp60 = lbl_11_rodata_7FC;
        arg_sp64 = lbl_11_rodata_7FC;
        arg_sp68 = lbl_11_rodata_7FC;
        arg_spD0 = lbl_11_rodata_834;
        arg_spD4 = lbl_11_rodata_838;
        arg_spD8 = lbl_11_rodata_83C;
        arg_sp140 = lbl_11_rodata_840;
        arg_sp144 = lbl_11_rodata_838;
        arg_sp148 = lbl_11_rodata_83C;
        arg_sp1B0 = lbl_11_rodata_844;
        arg_sp1B4 = lbl_11_rodata_848;
        arg_sp1B8 = lbl_11_rodata_84C;
        arg_sp220 = lbl_11_rodata_850;
        arg_sp224 = lbl_11_rodata_848;
        arg_sp228 = lbl_11_rodata_84C;
        arg_sp290 = lbl_11_rodata_7FC;
        arg_sp294 = lbl_11_rodata_828;
        arg_sp298 = lbl_11_rodata_854;
        arg_sp70 = M2C_FIELD(&lbl_802A2B50, s32 *, 0);
        arg_sp74 = M2C_FIELD(&lbl_802A2B50, s32 *, 4);
        arg_sp78 = M2C_FIELD(&lbl_802A2B50, s32 *, 8);
        arg_spE0 = M2C_FIELD(&lbl_802A2B50, s32 *, 0);
        arg_spE4 = M2C_FIELD(&lbl_802A2B50, s32 *, 4);
        arg_spE8 = M2C_FIELD(&lbl_802A2B50, s32 *, 8);
        arg_sp150 = M2C_FIELD(&lbl_802A2B50, s32 *, 0);
        arg_sp154 = M2C_FIELD(&lbl_802A2B50, s32 *, 4);
        arg_sp158 = M2C_FIELD(&lbl_802A2B50, s32 *, 8);
        arg_sp1C0 = M2C_FIELD(&lbl_802A2B50, s32 *, 0);
        arg_sp1C4 = M2C_FIELD(&lbl_802A2B50, s32 *, 4);
        arg_sp1C8 = M2C_FIELD(&lbl_802A2B50, s32 *, 8);
        arg_sp230 = M2C_FIELD(&lbl_802A2B50, s32 *, 0);
        arg_sp234 = M2C_FIELD(&lbl_802A2B50, s32 *, 4);
        arg_sp238 = M2C_FIELD(&lbl_802A2B50, s32 *, 8);
        arg_sp2A0 = M2C_FIELD(&lbl_802A2B50, s32 *, 0);
        arg_sp2A4 = M2C_FIELD(&lbl_802A2B50, s32 *, 4);
        arg_sp2A8 = M2C_FIELD(&lbl_802A2B50, s32 *, 8);
        fn_800159AC(&arg_sp10, arg0 + 0x40);
        var_r28 = &arg_sp50;
        var_r27 = 0;
        var_r29 = var_r28;
        do {
            fn_8015D1C4();
            fn_8015D840(((s32)0), ((s32)0), ((s32)0));
            temp_ret = fn_8015D484(M2C_FIELD(var_r29, u32 *, 0x24), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            /* add `extern f32 fn_8015D2A4(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret_2 = fn_8015D2A4(M2C_FIELD(var_r29, u32 *, 0x20), (u32) (u64) temp_ret, ((s32)0), M2C_BITWISE(f32, temp_ret), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_8015D660(M2C_FIELD(var_r29, u32 *, 0x28), (u32) (u64) temp_ret_2, ((s32)0), M2C_BITWISE(f32, temp_ret_2), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_8015D25C(var_r29 + 0x30);
            var_r27 += 1;
            var_r29 += 0x70;
        } while (var_r27 < 6);
        fn_800148BC(M2C_BITWISE(f32, fn_800148BC(M2C_BITWISE(f32, fn_800148BC(M2C_BITWISE(f32, fn_800148BC(M2C_BITWISE(f32, fn_800148BC(M2C_BITWISE(f32, fn_800148BC(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        if (lbl_11_rodata_828 == temp_f1) {
            var_r27_2 = 0;
            do {
                fn_8015D214((s32) (var_r28 + 0x30));
                fn_80162108();
                var_r27_2 += 1;
                var_r28 += 0x70;
            } while (var_r27_2 < 6);
        } else {
            var_r27_3 = 0;
            do {
                fn_8015D214((s32) (var_r28 + 0x30));
                fn_801621B0(var_r28[0], ((s32)0));
                var_r27_3 += 1;
                var_r28 += 0x70;
            } while (var_r27_3 < 6);
        }
        fn_11_3E51C(arg0);
    }
}
