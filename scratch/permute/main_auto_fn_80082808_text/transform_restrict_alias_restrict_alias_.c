#include "types.h"

typedef struct S_auto_fn_80082808_text_0 {
    u8 pad_000[0x6];
    s16 f_006;
    u8 pad_008[0x18];
    u8 f_020;
    u8 f_021;
    u8 pad_022[0xF6];
    u8 f_118;
    u8 pad_119[0xE1];
    u8 f_1FA;
    u8 f_1FB;
    u8 f_1FC;
    u8 pad_1FD[0x1];
    u8 f_1FE;
    u8 f_1FF;
    u8 f_200;
    u8 pad_201[0x14];
    u8 f_215;
    u8 pad_216[0x4E];
    f32 f_264;
    u8 pad_268[0xC4];
    u8 * f_32C;
    u8 pad_330[0x37];
    u8 f_367;
} S_auto_fn_80082808_text_0;
extern s32 fn_80015AFC();
extern void fn_80091A44();
extern void fn_80094D18();
extern const f32 lbl_803882D0;
extern const f32 lbl_803882D4;
extern u8 lbl_8022C1E0[];

void fn_80082808(S_auto_fn_80082808_text_0 * __restrict arg0, f32 farg0, f32 farg1) {
    S_auto_fn_80082808_text_0 *self = arg0;
    s16 temp_r28_2;
    s16 temp_r28_3;
    s16 temp_r28_4;
    s16 temp_r30;
    s16 temp_r31;
    s16 temp_r4;
    s32 temp_r0;
    s32 var_r0;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_5;
    u8 temp_r28;
    u8 temp_r31_2;

    if (((s8) self->f_1FC == 0) || ((s8) self->f_118 == 0)) {
        temp_r28 = self->f_200;
        temp_r3 = self->f_32C;
        temp_r31 = M2C_FIELD((lbl_8022C1E0 + ((s8) self->f_1FE * 0xC)), s16 *, 8);
        if ((temp_r31 != 1) && ((s16) M2C_FIELD(temp_r3, s16 *, 6) != (s32) ((s8) temp_r28 + 0x7D))) {
            fn_80094D18((u32) temp_r3);
            if (temp_r31 == 0) {
                fn_80094D18((u32) self->pad_330, (s8) temp_r28 + 0x7D);
            }
        }
        self->f_1FE = 1;
        self->f_1FF = 8;
        self->f_367 = 0;
        self->f_215 = 0;
        self->f_264 = lbl_803882D4;
        return;
    }
    temp_r3_2 = self->f_32C;
    if ((s8) M2C_FIELD(temp_r3_2, u8 *, 0x20) != 0) {
        temp_r4 = M2C_FIELD(temp_r3_2, s16 *, 6);
        temp_r0 = temp_r4 - 0x8E;
        if ((temp_r0 >= 0) && (temp_r0 < 0x11)) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        if (var_r0 != 0) {
            self->f_215 = 1;
            fn_80091A44((s32) (s8) self->f_1FA, 0xCE, 0, (s32) *(lbl_8022C1E0 + 0x184 + ((s8) self->f_1FB * 2)), (s32) self, lbl_803882D0, lbl_803882D4);
            temp_r3_3 = self->f_32C;
            temp_r30 = *(lbl_8022C1E0 + 0x178 + ((s8) self->f_1FB * 2));
            temp_r28_2 = M2C_FIELD((lbl_8022C1E0 + ((s8) self->f_1FE * 0xC)), s16 *, 8);
            if ((temp_r28_2 != 1) && ((s16) M2C_FIELD(temp_r3_3, s16 *, 6) != temp_r30)) {
                fn_80094D18((u32) temp_r3_3, (u32) temp_r30);
                if (temp_r28_2 == 0) {
                    fn_80094D18((u32) self->pad_330, (u32) temp_r30);
                }
            }
        } else if (temp_r4 == 0x14) {
            if (((s8) M2C_FIELD(temp_r3_2, u8 *, 0x21) != 0) && (fn_80015AFC(0) < 0x80)) {
                temp_r3_4 = self->f_32C;
                temp_r28_3 = M2C_FIELD((lbl_8022C1E0 + ((s8) self->f_1FE * 0xC)), s16 *, 8);
                if ((temp_r28_3 != 1) && ((s16) M2C_FIELD(temp_r3_4, s16 *, 6) != 0x15)) {
                    fn_80094D18((u32) temp_r3_4, 0x15U);
                    if (temp_r28_3 == 0) {
                        fn_80094D18((u32) self->pad_330, 0x15U);
                    }
                }
            }
        } else if (temp_r4 == 0x15) {
            self->f_264 = lbl_803882D4;
            temp_r31_2 = self->f_200;
            temp_r3_5 = self->f_32C;
            temp_r28_4 = M2C_FIELD((lbl_8022C1E0 + ((s8) self->f_1FE * 0xC)), s16 *, 8);
            if ((temp_r28_4 != 1) && ((s16) M2C_FIELD(temp_r3_5, s16 *, 6) != (s32) ((s8) temp_r31_2 + 0x7D))) {
                fn_80094D18((u32) temp_r3_5);
                if (!temp_r28_4) {
                    fn_80094D18((u32) self->pad_330, (s8) temp_r31_2 + 0x7D);
                }
            }
            self->f_1FE = 1;
            self->f_1FF = 8;
            self->f_367 = 0;
        }
    }
}
