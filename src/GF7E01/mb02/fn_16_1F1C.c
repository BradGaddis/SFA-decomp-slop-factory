#include "types.h"

extern s32 fn_8001EEC0(u8 *);
extern void fn_800C25B8(s32);
extern void fn_800D335C(void *, u32 *, u8 *, s32, u8 *, s32, s32, s32, f32);
extern void fn_800D2EF8(s32 *, u8 *);
extern void fn_800EB088(u8 *, u8, s32, s32);
extern void fn_8009145C(s32, u8 *, s32, s32, f32, f32);

extern u8 lbl_802A3050[];

extern f32 lbl_16_rodata_23C;
extern f32 lbl_16_rodata_244;
extern f32 lbl_16_rodata_27C;
extern f32 lbl_16_rodata_2B4;

s32 fn_16_1F1C(u8 *arg0, u8 *arg1, u8 *arg2) {
    u32 sp20[2];
    u32 sp18[2];
    u32 sp10[2];
    u32 sp8[2];
    u32 *var_r31;
    s32 temp_r3;

    var_r31 = *(u32 **)(arg0 + 0xEC);
    if ((var_r31 == NULL) || (*var_r31 != *(u32 *)(arg0 + 0xF0))) {
        var_r31 = NULL;
    }
    if (var_r31 == NULL) {
        return 0;
    }
    temp_r3 = fn_8001EEC0(arg1);
    if (temp_r3 < *(s16 *)(lbl_802A3050 + 0x55E)) {
        *(u8 *)(arg2 + 0x20) = 0x1C;
        fn_800C25B8(0x640);
        return 0;
    }
    if (*(s32 *)(arg0 + 0x100) != 0) {
        *(s16 *)((u8 *)var_r31 + 0x37E) = *(s16 *)((u8 *)var_r31 + 0x37E) + temp_r3;
        fn_800D335C(&sp18[0], NULL, arg0, 0xC1, arg0 + 0x70, 0, 0, 1, lbl_16_rodata_27C);
        fn_8009145C(0x5F, arg0 + 0x70, 0, 0, lbl_16_rodata_244, lbl_16_rodata_23C);
    } else {
        if (*(f32 *)((u8 *)var_r31 + 0x328) <= lbl_16_rodata_23C) {
            *(s16 *)((u8 *)var_r31 + 0x37C) = *(s16 *)((u8 *)var_r31 + 0x37C) + temp_r3;
            sp20[0] = 0;
            sp20[1] = -1;
            fn_800D335C(&sp10, sp20, arg0, 0xC1, NULL, 0, 0, 1, lbl_16_rodata_2B4);
            sp8[0] = sp20[0];
            sp8[1] = sp20[1];
            fn_800D2EF8((s32 *)sp8, arg0 + 0x40);
            fn_800EB088(arg2 + 8, *(u8 *)(arg1 + 0x2A), 5, 0);
        }
    }
    return 0;
}
