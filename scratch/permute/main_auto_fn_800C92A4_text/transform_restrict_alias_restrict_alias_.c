#include "types.h"

typedef struct S_auto_fn_800C92A4_text_0 {
    u8 pad_000[0x34];
    s32 f_034;
    f32 f_038;
    f32 f_03C;
    u8 pad_040[0x8];
    f32 f_048;
    u8 pad_04C[0x4];
    f32 f_050;
    u8 * f_054;
} S_auto_fn_800C92A4_text_0;
extern void fn_8003CE84(s32, s32);
extern void fn_8003CFD0(s32, s32);
extern void fn_8015EFD0(s32);
extern const f32 lbl_80389204;
extern const f32 lbl_80389208;
extern f32 lbl_80385B08;
extern s32 lbl_80385AE0;
extern u8 lbl_802B2900[];

void fn_800C92A4(S_auto_fn_800C92A4_text_0 * __restrict arg0, f32 farg0, f32 farg1, f32 farg2) {
    S_auto_fn_800C92A4_text_0 *self = arg0;
    f32 temp_f1;
    f32 temp_f1_2;
    s32 temp_r0;

    fn_8015EFD0((lbl_80385AE0 << 0x10) / 30);
    self->f_038 = (lbl_80389204 * M2C_ERROR(/* Read from unset register $f1 */)) + lbl_80389204;
    temp_r0 = self->f_034;
    switch (temp_r0) {                              /* irregular */
    case 0:
        self->f_034 = 1;
        return;
    case 1:
        temp_f1 = self->f_03C + lbl_80385B08;
        self->f_03C = temp_f1;
        if (temp_f1 > lbl_80389208) {
            self->f_03C = lbl_80389208;
        }
        temp_f1_2 = (lbl_80385B08 * self->f_050) + self->f_048;
        self->f_048 = temp_f1_2;
        if (temp_f1_2 > lbl_80389208) {
            self->f_048 = lbl_80389208;
        }
        self->f_054 += 0xC8;
        return;
    case 2:
        fn_8003CE84((s32) lbl_802B2900, (s32) self);
        fn_8003CFD0((s32) lbl_802B2900, (s32) self);
        return;
    }
}
