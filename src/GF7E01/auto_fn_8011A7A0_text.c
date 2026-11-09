#include "types.h"
u32 fn_80019808();
u32 fn_800198B8();
u32 fn_80019A1C();
u32 fn_80019B90();
u32 fn_80019BE0();
u32 fn_80019C50();
f32 fn_80070B80();
u32 fn_80070C78();
u32 fn_8015CD34();
u32 fn_8015CD98();
u32 fn_8015D214();
u32 fn_8015D484();
u32 fn_8015D660();
u32 fn_8015D840();
u32 fn_801621B0();
extern f32 lbl_8038A5D4;
extern f32 lbl_8038A5D8;
extern f32 lbl_8038A644;
extern f32 lbl_8038A670;
extern f32 lbl_8038A6B8;
extern f32 lbl_8038A6BC;
extern f32 lbl_8038A6C0;
extern f32 lbl_8038A6C4;

void fn_8011A7A0(u8 *arg0)
{
    f32 temp_f1;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 var_f28;
    s32 var_r30;
    s32 var_r31;

    var_r30 = 0;
    fn_80070C78(arg0 + 0x80, lbl_8038A644, lbl_8038A5D4);
    temp_f1 = fn_80070B80();
    var_f28 = temp_f1;
    if (lbl_8038A5D8 != temp_f1) {
        temp_f2 = (*(f32 *)((u8 *)(arg0) + 0xC8));
        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
        if (temp_f2 <= lbl_8038A5D8) {
            return;
        }
        if (temp_f2 < temp_f1) {
            var_f28 = temp_f2;
        }
        fn_8015D214(arg0 + 0x40);
        fn_80019BE0();
        fn_80019A1C(0);
        fn_80019C50(arg0 + 0xD0);
        fn_80019808(0, arg0 + 0xF8, arg0 + 0xE0);
        fn_8015CD34();
        fn_8015D840(lbl_8038A5D8, lbl_8038A5D8, lbl_8038A670 + (*(f32 *)((u8 *)(arg0) + 0x134)));
        fn_801621B0(0x24B, var_f28);
        fn_8015CD98();
        temp_f29 = lbl_8038A6B8;
        var_r31 = 0;
        temp_f30 = lbl_8038A6BC;
        temp_f31 = lbl_8038A6C4;
        do {
            fn_8015CD34();
            fn_8015D840((*(f32 *)((u8 *)(arg0) + 0x130)) - temp_f29, lbl_8038A5D8, temp_f30 + (*(f32 *)((u8 *)(arg0) + 0x138)));
            fn_8015D484(-(*(u32 *)((u8 *)(arg0) + 0x13C)));
            fn_801621B0(0x24C, var_f28);
            fn_8015CD98();
            fn_8015CD34();
            fn_8015D840(lbl_8038A6C0, lbl_8038A5D8, temp_f31 + (*(f32 *)((u8 *)(arg0) + 0x134)));
            fn_8015D484((*(u32 *)((u8 *)(arg0) + 0x140)));
            fn_801621B0(0x26D, var_f28);
            fn_8015CD98();
            var_r30 += 0x4000;
            fn_8015D660(var_r30);
            var_r31 += 1;
        } while (var_r31 < 4);
        fn_800198B8();
        fn_80019B90();
    }
}
