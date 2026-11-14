#include "types.h"

typedef struct S_auto_fn_80077AF4_text_0 {
    u8 pad_000[0xA];
    u8 f_00A;
    u8 pad_00B[0x75];
    f32 f_080;
    f32 f_084;
    f32 f_088;
    u8 pad_08C[0x78];
    s32 f_104;
    u8 pad_108[0x34];
    f32 f_13C;
    u8 pad_140[0x4];
    f32 f_144;
    u8 pad_148[0xC];
    s16 f_154;
    s16 f_156;
    u8 pad_158[0x8E];
    s16 f_1E6;
    s16 f_1E8;
    u8 pad_1EA[0x10];
    u8 f_1FA;
    u8 pad_1FB[0x3];
    u8 f_1FE;
    u8 pad_1FF[0x1];
    u8 f_200;
    u8 pad_201[0x4D];
    u16 f_24E;
    u8 pad_250[0xDC];
    s32 f_32C;
} S_auto_fn_80077AF4_text_0;
extern void fn_8001295C();
extern void fn_80013454();
extern void fn_800134B4();
extern void fn_800335CC();
extern void fn_8005DF68();
extern s32 lbl_80385B14;
extern u8 lbl_8022BB20[];
extern u8 lbl_8022BFB0[];
extern u8 lbl_802A2B60[];

void fn_80077AF4(S_auto_fn_80077AF4_text_0 *arg0, f32 farg0, f32 farg1) {
    u32 sp4C;
    u32 sp50;
    u32 sp54;
    u32 sp70;
    u32 sp74;
    u32 sp78;
    u32 sp80;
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
    f32 temp_f2;
    f32 var_f1;
    f32 var_f2;
    s16 temp_r6;
    s16 temp_r7;
    s32 temp_r4;
    s32 temp_r5;
    u16 temp_r0;
    u8 *temp_r31;
    u8 temp_r3;
    u8 var_r7;

    temp_r3 = arg0->f_1FA;
    if ((u32) lbl_80385B14 == (u32) (s8) temp_r3) {
        fn_800134B4((s32) &sp58, arg0->f_32C + 0xB88, (s32) &arg0->pad_250[0x54]);
        temp_r31 = lbl_8022BB20 + 0x20;
        if (*(temp_r31 + ((s8) arg0->f_200 * 0x24)) & 0x10) {
            fn_80013454((s32) &sp10, (s32) lbl_8022BFB0, arg0->f_32C + 0xB88);
            fn_80013454((s32) &sp10, (s32) &sp10, (s32) &arg0->pad_250[0x54]);
            sp28 = sp10;
            sp2C = sp14;
            sp30 = sp18;
            sp8 = arg0->f_154 + arg0->f_1E6;
            temp_r7 = arg0->f_156;
            temp_r6 = temp_r7 + arg0->f_1E8;
            spC = 0;
            spA = temp_r6;
            fn_8001295C((s32) &sp34, (s32) &sp8, 4, (s32) temp_r6, (s32) temp_r7);
            var_f2 = sp4C;
            var_f1 = sp50;
            sp1C = var_f2;
            sp20 = var_f1;
            sp24 = sp54;
        } else {
            temp_f2 = arg0->f_13C;
            sp10 = temp_f2;
            sp14 = sp80;
            temp_f0 = arg0->f_144;
            sp18 = temp_f0;
            sp28 = temp_f2;
            sp2C = sp80;
            sp30 = temp_f0;
            fn_800139B8((s32) &sp58, (s32) &arg0->pad_158[0x88], 4, 0);
            var_f2 = sp70;
            var_f1 = sp74;
            sp1C = var_f2;
            sp20 = var_f1;
            sp24 = sp78;
        }
        if ((s8) arg0->f_1FE < 0x13) {
            temp_r4 = (s8) arg0->f_200 * 0x24;
            if (*(temp_r31 + temp_r4) & 1) {
                temp_r0 = arg0->f_24E;
                if (temp_r0 < 0x3200U) {
                    var_r7 = M2C_FIELD((lbl_8022BB20 + temp_r4), u8 *, 0xA);
                } else if (temp_r0 < 0x6400U) {
                    var_r7 = 1;
                } else if (temp_r0 < -0x6A00U) {
                    var_r7 = 2;
                } else {
                    var_r7 = 3;
                }
            } else {
                var_r7 = M2C_FIELD((lbl_8022BB20 + temp_r4), u8 *, 0xA);
            }
            fn_800335CC((s32) arg0, (s32) (arg0 + 0x368), (s32) &sp28, (s32) &sp1C, (s32) var_r7, var_f1, var_f2);
        }
    } else if ((u8) M2C_FIELD(lbl_802A2B60, u8 *, 0x13D) == 1) {
        temp_r5 = arg0->f_104;
        if ((u32) temp_r5 != 0U) {
            sp28 = arg0->f_080;
            sp2C = arg0->f_084;
            sp30 = arg0->f_088;
            fn_8005DF68((u32) (s8) temp_r3, (u32) &arg0->f_080, temp_r5 + 0xE0, (u32) arg0, 0U);
        }
    }
}
