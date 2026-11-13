#include "types.h"
u32 fn_80016388();
u32 fn_80016560();
u32 fn_80019808();
u32 fn_800198B8();
u32 fn_80019A1C();
u32 fn_80019B90();
u32 fn_80019BE0();
u32 fn_80019C50();
f32 fn_80070990();
u32 fn_800A22B4();
f32 fn_800FB058();
u32 fn_8015D214();
extern f32 lbl_80389BB4;
extern f32 lbl_80389BD0;

void fn_800F8328(u8 * __restrict arg0) {
    u8 *self = arg0;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f1;
    s32 temp_r4;
    s32 var_r31;
    u8 *temp_r31;

    fn_80016560(6, 1, -1);
    temp_r4 = (*(u32 *)((u8 *)(self) + 0x80));
    sp8 = temp_r4;
    spC = (*(u32 *)((u8 *)(self) + 0x84));
    sp10 = (*(u32 *)((u8 *)(self) + 0x88));
    temp_f1 = fn_800FB058(&sp8, temp_r4, (*(f32 *)((u8 *)(self) + 0x23C)));
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f1 == (*(f32 *)((u8 *)(self) + 0x240))) {
        var_r31 = 0;
    } else {
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (temp_f1 == (*(f32 *)((u8 *)(self) + 0x244))) {
            var_r31 = 1;
        } else {
            var_r31 = 2;
        }
    }
    fn_8015D214(self + 0x40);
    fn_80019BE0();
    fn_80019A1C(0);
    fn_80019C50(self + 0x260);
    fn_80019808(0, self + 0x288, self + 0x270);
    temp_r31 = (u8 *)self + (var_r31 * 4);
    if (fn_80070990((*(u32 *)((u8 *)(temp_r31) + 0x248)), self + 0x40, lbl_80389BB4) > lbl_80389BD0) {
        fn_800A22B4((*(u32 *)((u8 *)(temp_r31) + 0x248)));
    }
    fn_800198B8();
    fn_80019B90();
    fn_80016388(6, 1);
}
