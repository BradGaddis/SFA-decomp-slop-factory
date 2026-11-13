#include "types.h"

f32 fn_11_38D38(s32, M2C_UNK);                      /* extern */
M2C_UNK fn_11_3A398(void *, void *, f32 *, f32, f32); /* extern */
M2C_UNK fn_11_3C948(s32, void *, void *, void *);   /* extern */
u32 fn_11_416B8(u32, s32, s32);                     /* extern */
__declspec(section ".data") extern const f32 lbl_11_rodata_B74;
__declspec(section ".data") extern const f32 lbl_11_rodata_B78;
__declspec(section ".data") extern const f32 lbl_11_rodata_B7C;
__declspec(section ".data") extern const f32 lbl_11_rodata_B80;
__declspec(section ".data") extern f32 lbl_11_rodata_B84;
__declspec(section ".data") extern f32 lbl_11_rodata_B88;
__declspec(section ".data") extern f32 lbl_11_rodata_B8C;
__declspec(section ".data") extern f32 lbl_11_rodata_B90;
extern M2C_UNK lbl_80223480;
extern u32 lbl_80385AFC;
extern f32 lbl_80385B08;

    extern M2C_UNK arg_sp48;
    extern M2C_UNK arg_sp44;
void fn_11_10FFC(u8 *arg0, void *arg_sp0, s32 arg_sp10, s32 arg_sp14, M2C_UNK arg_sp20, M2C_UNK arg_sp30, f32 arg_sp40) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    s32 temp_r0;
    s32 var_r5;
    s32 var_r5_2;
    u16 var_r3;
    u32 temp_ret;
    u32 temp_ret_2;

    u8 *sp;
    u32 saved_reg_r31;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0x80 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, s32 *, -0x14) = (s32) saved_reg_r31;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0 != 1) {
        if ((temp_r0 < 1) != 0) {
            if (temp_r0 < 0) {
                return;
            }
            fn_11_3C948(M2C_FIELD(arg0, s32 *, 0x100), arg0 + 0x140, arg0 + 0x14C, arg0 + 0x150);
            M2C_FIELD(arg0, f32 *, 0x158) = fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x100), 4);
            M2C_FIELD(arg0, f32 *, 0x154) = fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x100), 3);
            M2C_FIELD(arg0, f32 *, 0x120) = fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x100), 1);
            if (lbl_11_rodata_B74 == M2C_FIELD(arg0, f32 *, 0x120)) {
                M2C_FIELD(arg0, f32 *, 0x120) = (f32) lbl_11_rodata_B78;
            }
            M2C_FIELD(arg0, f32 *, 0x128) = fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x100), 6);
            if (lbl_11_rodata_B74 == M2C_FIELD(arg0, f32 *, 0x128)) {
                M2C_FIELD(arg0, f32 *, 0x128) = (f32) lbl_11_rodata_B7C;
            }
            M2C_FIELD(arg0, f32 *, 0x130) = fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x100), 7);
            if (lbl_11_rodata_B74 == M2C_FIELD(arg0, f32 *, 0x130)) {
                M2C_FIELD(arg0, f32 *, 0x130) = (f32) lbl_11_rodata_B80;
            }
            M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_11_rodata_B84;
            M2C_FIELD(arg0, f32 *, 0x124) = (f32) lbl_11_rodata_B84;
            M2C_FIELD(arg0, f32 *, 0x12C) = (f32) lbl_11_rodata_B84;
            fn_11_3A398(arg0 + 0x140, arg0 + 0x110, &lbl_11_rodata_B84, M2C_FIELD(arg0, f32 *, 0x14C), M2C_FIELD(arg0, f32 *, 0x150));
            M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
        }
    } else {
        fn_801269FC(NULL, arg0 + 0x110);
        arg_sp40 = M2C_FIELD(arg0, f32 *, 0x110) - M2C_FIELD(arg0, f32 *, 0x80);
        arg_sp44 = M2C_FIELD(arg0, f32 *, 0x114) - M2C_FIELD(arg0, f32 *, 0x84);
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x118);
        arg_sp48 = temp_f1 - M2C_FIELD(arg0, f32 *, 0x88);
        temp_f1_2 = M2C_BITWISE(f32, fn_80020510(temp_f1, ((s32)0)));
        fn_800319F0((u32) &arg_sp14, (u32) &arg_sp10, (u32) &arg_sp40, temp_f1_2, ((s32)0), ((s32)0), ((s32)0));
        if ((temp_f1_2 < M2C_FIELD(arg0, f32 *, 0x154)) && (M2C_FIELD(arg0, f32 *, 0x12C) < lbl_11_rodata_B74) && (M2C_FIELD(arg0, f32 *, 0x124) < lbl_11_rodata_B74)) {
            M2C_FIELD(arg0, f32 *, 0x124) = (f32) M2C_FIELD(arg0, f32 *, 0x128);
            fn_8015D1C4();
            temp_ret = fn_8015D484(M2C_FIELD(arg0, u32 *, 0x94), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x90), (u32) (u64) temp_ret, ((s32)0), M2C_BITWISE(f32, temp_ret), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_8015EAE8(&arg_sp30, &lbl_80223480);
            fn_800284DC((u32) arg0, (u32) (arg0 + 0x80), (u32) &arg_sp30, 0x69U);
            M2C_FIELD(arg0, f32 *, 0x11C) = (f32) M2C_FIELD(arg0, f32 *, 0x120);
        }
        if (temp_f1_2 < M2C_FIELD(arg0, f32 *, 0xEC)) {
            fn_8001F548((u32) arg0, 0U);
        }
        if ((s16) M2C_FIELD(arg0, s16 *, 0xF4) != 0xB) {
            M2C_FIELD(arg0, u32 *, 0x94) = (u32) (M2C_FIELD(arg0, u32 *, 0x94) + 0x200);
            var_r3 = (u16) M2C_FIELD(arg0, u32 *, 0x94);
            if ((s32) var_r3 >= 0x8000) {
                var_r3 += 0xFFFF0000;
            }
            M2C_FIELD(arg0, u32 *, 0x94) = (u32) var_r3;
        }
        var_r5 = (s32) ((lbl_11_rodata_B88 * (lbl_80385B08 * fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x100), 0xA))) / lbl_11_rodata_B8C);
        if (!var_r5) {
            var_r5 = (s32) (((u32) lbl_80385AFC >> 0x1FU) + lbl_80385AFC) >> 1;
        }
        M2C_FIELD(arg0, u32 *, 0x90) = fn_11_416B8(M2C_FIELD(arg0, u32 *, 0x90), arg_sp14, var_r5);
        var_r5_2 = (s32) ((lbl_11_rodata_B88 * (lbl_80385B08 * fn_11_38D38(M2C_FIELD(arg0, s32 *, 0x100), 9))) / lbl_11_rodata_B8C);
        if (var_r5_2 == 0) {
            var_r5_2 = (s32) (((u32) lbl_80385AFC >> 0x1FU) + lbl_80385AFC) >> 1;
        }
        M2C_FIELD(arg0, u32 *, 0x94) = fn_11_416B8(M2C_FIELD(arg0, u32 *, 0x94), arg_sp10, var_r5_2);
        temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x124);
        if (temp_f1_3 > lbl_11_rodata_B74) {
            M2C_FIELD(arg0, f32 *, 0x124) = (f32) (temp_f1_3 - lbl_80385B08);
            if (M2C_FIELD(arg0, f32 *, 0x124) > lbl_11_rodata_B74) {
                M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (M2C_FIELD(arg0, f32 *, 0x11C) - lbl_80385B08);
                if (M2C_FIELD(arg0, f32 *, 0x11C) < lbl_11_rodata_B74) {
                    fn_8015D1C4();
                    temp_ret_2 = fn_8015D484(M2C_FIELD(arg0, u32 *, 0x94), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    fn_8015D2A4(M2C_FIELD(arg0, u32 *, 0x90), (u32) (u64) temp_ret_2, ((s32)0), M2C_BITWISE(f32, temp_ret_2), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    fn_8015EAE8(&arg_sp20, &lbl_80223480);
                    fn_800284DC((u32) arg0, (u32) (arg0 + 0x80), (u32) &arg_sp20, 0x69U);
                    fn_800CF3D0((u32) arg0, 0x69U, (u32) (arg0 + 0x40), 0U, 1U, lbl_11_rodata_B90);
                    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) M2C_FIELD(arg0, f32 *, 0x120);
                }
            } else {
                M2C_FIELD(arg0, f32 *, 0x124) = (f32) lbl_11_rodata_B84;
                M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_11_rodata_B84;
                M2C_FIELD(arg0, f32 *, 0x12C) = (f32) M2C_FIELD(arg0, f32 *, 0x130);
            }
            M2C_FIELD(arg0, s32 *, 0x134) = (s32) (M2C_FIELD(arg0, s32 *, 0x134) + (lbl_80385AFC * 2));
            return;
        }
        temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x12C);
        { f32 var_lim = lbl_11_rodata_B74; f32 *var_dec = &lbl_80385B08;
    if (temp_f1_4 > var_lim) { M2C_FIELD(arg0, f32 *, 0x12C) = (f32) (temp_f1_4 - *var_dec);
            ((s32)0);
            if (M2C_FIELD(arg0, f32 *, 0x12C) == lbl_11_rodata_B74) {
                M2C_FIELD(arg0, f32 *, 0x12C) = (f32) lbl_11_rodata_B84;
            }
        }
    }
}
