#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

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
    u32 b0;
} S_auto_fn_800C92A4_text_0;
extern "C" void fn_8003CE84(s32, s32);
extern "C" void fn_8003CFD0(s32, s32);
extern "C" void fn_8015EFD0(s32);
extern "C" const f32 lbl_80389204;
extern "C" const f32 lbl_80389208;
extern "C" f32 lbl_80385B08;
extern "C" s32 lbl_80385AE0;
extern "C" u8 lbl_802B2900[];

extern "C" void fn_800C92A4(S_auto_fn_800C92A4_text_0 *arg0, f32 farg0, f32 farg1, f32 farg2) {
    f32 temp_f1;
    f32 temp_f1_2;
    s32 temp_r0;

    fn_8015EFD0((lbl_80385AE0 << 0x10) / 30);
    arg0->f_038 = (lbl_80389204 * M2C_ERROR(/* Read from unset register $f1 */)) + lbl_80389204;
    temp_r0 = arg0->f_034;
    switch (temp_r0) {                              /* irregular */
    case 0:
        arg0->f_034 = 1;
        return;
    case 1:
        temp_f1 = arg0->f_03C + lbl_80385B08;
        arg0->f_03C = temp_f1;
        if (temp_f1 > lbl_80389208) {
            arg0->f_03C = lbl_80389208;
        }
        temp_f1_2 = (lbl_80385B08 * arg0->f_050) + arg0->f_048;
        arg0->f_048 = temp_f1_2;
        if (temp_f1_2 > lbl_80389208) {
            arg0->f_048 = lbl_80389208;
        }
        arg0->f_054 += 0xC8;
        return;
    case 2:
        fn_8003CE84((s32) lbl_802B2900, (s32) arg0);
        fn_8003CFD0((s32) lbl_802B2900, (s32) arg0);
        return;
    }
}
