#include "types.h"

__declspec(section ".data") extern f32 lbl_80225890;
extern const f32 lbl_80387200;
extern const f32 lbl_80387208;
extern f32 lbl_8038720C;
extern f32 lbl_80387210;
extern const f32 lbl_80387214;
extern s32 lbl_8038B680;
extern u16 lbl_8038B684;

u32 fn_8002B0FC(u32 arg0) {
    u16 sp2C;
    s32 sp28;
    M2C_UNK sp20;
    u32 sp1C;
    u32 *sp18;
    u32 sp14;
    u32 *sp10;
    u32 spC;
    u32 *sp8;
    s32 var_r29;
    u32 temp_r5;
    u32 var_r0;
    u32 var_r3;
    u8 var_r4;
    u8 var_r4_2;

    var_r29 = 0;
    var_r3 = fn_8002B934(arg0);
    if (var_r3 != 0) {
        M2C_FIELD(arg0, s32 *, 0x90) = fn_80031848(M2C_FIELD(arg0, s32 *, 0x90), (s32) ((lbl_8038720C * M2C_FIELD(var_r3, f32 *, 0x2B0)) + lbl_80387208), 0x2F8, 1);
        if ((s32) M2C_FIELD(arg0, s32 *, 0xC8) == 2) {
            if (M2C_FIELD(var_r3, u8 *, 0x30B) & 1) {
                var_r29 = 1;
            }
            lbl_80225890 = lbl_80387210;
        } else {
            if (M2C_FIELD(var_r3, u8 *, 0x30B) & 2) {
                var_r29 = 1;
            }
            lbl_80225890 = lbl_80387214;
        }
        if (var_r29 != 0) {
            var_r3 = M2C_FIELD(arg0, u32 *, 0x12C);
            var_r4 = 0;
            if (var_r3 != 0) {
                var_r3 = M2C_FIELD(var_r3, M2C_UNK *, 0);
                if (var_r3 == (u32) M2C_FIELD(arg0, u32 *, 0x130)) {
                    var_r4 = 1;
                }
            }
            if (!var_r4) {
                sp28 = lbl_8038B680;
                sp2C = lbl_8038B684;
                fn_800D335C((u32) &sp20, arg0 + 0x12C, arg0, 0x26U, (u32) &lbl_80225890, (u32) &sp28, 0U, 1U, lbl_80387200);
                sp18 = (u32 *) M2C_FIELD(arg0, u32 *, 0x12C);
                sp1C = M2C_FIELD(arg0, u32 *, 0x130);
                fn_800D2EF8(&sp18, arg0 + 0x40);
                sp10 = (u32 *) M2C_FIELD(arg0, u32 *, 0x12C);
                sp14 = M2C_FIELD(arg0, u32 *, 0x130);
                return fn_800D1D54((u32) &sp10, 4U);
            }
            /* Duplicate return node #22. Try simplifying control flow for better match */
            return var_r3;
        }
        var_r3 = M2C_FIELD(arg0, u32 *, 0x12C);
        var_r4_2 = 0;
        if (var_r3 != 0) {
            var_r3 = M2C_FIELD(var_r3, M2C_UNK *, 0);
            if (var_r3 == (u32) M2C_FIELD(arg0, u32 *, 0x130)) {
                var_r4_2 = 1;
            }
        }
        if (var_r4_2 != 0) {
            temp_r5 = M2C_FIELD(arg0, u32 *, 0x12C);
            sp8 = (u32 *) temp_r5;
            spC = M2C_FIELD(arg0, u32 *, 0x130);
            fn_800D32DC(&sp8, 0, (s32) temp_r5, ((s32)0));
            M2C_FIELD(arg0, u32 *, 0x12C) = 0U;
            var_r3 = M2C_FIELD(arg0, u32 *, 0x12C);
            if (var_r3 != 0) {
                var_r0 = M2C_FIELD(var_r3, M2C_UNK *, 0);
            } else {
                var_r0 = -1U;
            }
            M2C_FIELD(arg0, u32 *, 0x130) = var_r0;
        }
        /* Duplicate return node #22. Try simplifying control flow for better match */
        return var_r3;
    }
    return var_r3;
}
