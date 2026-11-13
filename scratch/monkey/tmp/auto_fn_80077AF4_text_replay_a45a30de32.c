#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022BB20;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern u32 lbl_80385B14;

void fn_80077AF4(u32 arg0) {
    M2C_UNK sp58;
    M2C_UNK sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 var_f1;
    f32 var_f2;
    s32 temp_r4;
    u16 temp_r0;
    u32 temp_r5;
    u8 temp_r3;
    u8 var_r7;
    u8 *temp_r31;

    u8 *sp78;
    u8 *sp74;
    u8 *sp70;
    u8 *sp80;
    u8 *sp54;
    u8 *sp50;
    u8 *sp4C;
    temp_r3 = M2C_FIELD(arg0, u8 *, 0x1FA);
    if ((u32) lbl_80385B14 == (u32) (s8) temp_r3) {
        temp_f1 = M2C_BITWISE(f32, fn_800134B4(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        temp_r31 = (u8 *)&lbl_8022BB20 + 0x20;
        if (*(temp_r31 + ((s8) M2C_FIELD(arg0, u8 *, 0x200) * 0x24)) & 0x10) {
            fn_80013454(M2C_BITWISE(f32, fn_80013454(temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            sp28 = sp10;
            sp2C = sp14;
            sp30 = sp18;
            sp8 = M2C_FIELD(arg0, s16 *, 0x154) + M2C_FIELD(arg0, s16 *, 0x1E6);
            spC = 0;
            spA = M2C_FIELD(arg0, s16 *, 0x156) + M2C_FIELD(arg0, s16 *, 0x1E8);
            fn_8001295C((s32) &sp34, (s32) &sp8, 4);
            var_f2 = (float)(u32) (sp4C);
            var_f1 = (float)(u32) (sp50);
            sp1C = var_f2;
            sp20 = var_f1;
            sp24 = (float)(u32) (sp54);
        } else {
            temp_f2 = M2C_FIELD(arg0, f32 *, 0x13C);
            sp10 = temp_f2;
            sp14 = (float)(u32) (sp80);
            temp_f0 = M2C_FIELD(arg0, f32 *, 0x144);
            sp18 = temp_f0;
            sp28 = temp_f2;
            sp2C = (float)(u32) (sp80);
            sp30 = temp_f0;
            fn_800139B8((s32) &sp58, arg0 + 0x1E0, 4, 0);
            var_f2 = (float)(u32) (sp70);
            var_f1 = (float)(u32) (sp74);
            sp1C = var_f2;
            sp20 = var_f1;
            sp24 = (float)(u32) (sp78);
        }
        if ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) < 0x13) {
            temp_r4 = (s8) M2C_FIELD(arg0, u8 *, 0x200) * 0x24;
            if (*(temp_r31 + temp_r4) & 1) {
                temp_r0 = M2C_FIELD(arg0, u16 *, 0x24E);
                if (temp_r0 < 0x3200U) {
                    var_r7 = M2C_FIELD(((u8 *)&lbl_8022BB20 + temp_r4), u8 *, 0xA);
                } else if (temp_r0 < 0x6400U) {
                    var_r7 = 1;
                } else if (temp_r0 < -0x6A00U) {
                    var_r7 = 2;
                } else {
                    var_r7 = 3;
                }
            } else {
                var_r7 = M2C_FIELD(((u8 *)&lbl_8022BB20 + temp_r4), u8 *, 0xA);
            }
            fn_800335CC(arg0, arg0 + 0x368, (u32) &sp28, (u32) &sp1C, (u32) var_r7, var_f1, var_f2, ((s32)0), ((s32)0));
        }
    } else if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
        temp_r5 = M2C_FIELD(arg0, u32 *, 0x104);
        if (temp_r5 != 0U) {
            sp28 = M2C_FIELD(arg0, f32 *, 0x80);
            sp2C = M2C_FIELD(arg0, f32 *, 0x84);
            sp30 = M2C_FIELD(arg0, f32 *, 0x88);
            fn_8005DF68((u32) (s8) temp_r3, arg0 + 0x80, temp_r5 + 0xE0, arg0, 0U, ((s32)0));
        }
    }
}
