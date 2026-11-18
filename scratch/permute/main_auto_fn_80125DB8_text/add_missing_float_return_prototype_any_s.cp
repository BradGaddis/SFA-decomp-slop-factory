#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_80223CE8;
extern "C" f32 lbl_80385B08;
extern "C" const f32 lbl_8038A8B0;
extern "C" const f32 lbl_8038A8B8;
extern "C" const f32 lbl_8038A8C8;
extern "C" const f32 lbl_8038A8CC;
extern "C" const f32 lbl_8038A8D0;
extern "C" const f32 lbl_8038A8D4;
extern "C" const f32 lbl_8038A8D8;
extern "C" const f32 lbl_8038A8DC;
extern "C" const f32 lbl_8038A8E0;

extern "C" void fn_801243BC(u32);
extern "C" void fn_8001DA20(u32, u32);
extern "C" void fn_8015E8A8(u32, u32, u32);
extern "C" f32 fn_8015ECE4(u32);
extern "C" void fn_8015E904(u32, u32);
extern "C" f32 fn_80068B94(u32);
extern "C" void fn_8015E8DC(u32, u32, f32);
extern "C" void fn_80123F20(u32, u32);
extern "C" s32 fn_80124060(u32, u32, f32, s32);
extern "C" void fn_80014E84(u32, u32, u32, u32);
extern "C" void fn_8009145C(s32, u32, s32, s32, f32, f32);
extern "C" void fn_800D335C(u32, s32, s32, s32, u32, s32, s32, s32, f32);
extern "C" u32 fn_8003CFD0(u32, u32);

extern "C" u32 fn_80125DB8(u32 arg0) {
    u8 sp_frame[48] __attribute__((aligned(16)));
#define arg_sp10 ((u32) (sp_frame + 0x0))
#define arg_sp18 ((u32) (sp_frame + 0x8))
#define arg_sp20 ((u32) (sp_frame + 0x10))
#define arg_sp30 ((u32) (sp_frame + 0x20))
#define SP18(i) (*(s16 *) (sp_frame + 0x8 + (i) * 2))
#define SP20(i) (*(f32 *) (sp_frame + 0x10 + (i) * 4))

    f32 temp_f31;
    u32 var_r3;
    u16 temp_r3_2;
    u8 temp_r0;

    fn_801243BC(arg0 + 0xE8);
    if (M2C_FIELD(arg0, u16 *, 0x100) & 0x4000) {
        M2C_FIELD(arg0, u8 *, 0x16C) = 3U;
    }
    switch (M2C_FIELD(arg0, u8 *, 0x16C)) {
    case 0:
        M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (M2C_FIELD(arg0, f32 *, 0x11C) + lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0x11C) >= lbl_8038A8CC) {
            M2C_FIELD(arg0, u8 *, 0x16C) = 1U;
        }
        break;
    case 1:
        fn_8001DA20(0U, arg_sp30);
        fn_8015E8A8(arg_sp30, arg_sp30, arg0 + 0x80);
        temp_f31 = fn_8015ECE4(arg_sp30);
        fn_8015E904(arg0 + 0x150, arg_sp30);
        if ((f32) (M2C_FIELD(arg0, f32 *, 0x118) * M2C_FIELD(arg0, f32 *, 0x158) +
                   (M2C_FIELD(arg0, f32 *, 0x110) * M2C_FIELD(arg0, f32 *, 0x150) +
                    M2C_FIELD(arg0, f32 *, 0x114) * M2C_FIELD(arg0, f32 *, 0x154))) <
            lbl_8038A8D0) {
            M2C_FIELD(arg0, f32 *, 0x15C) =
                (f32) (M2C_FIELD(arg0, f32 *, 0x15C) - lbl_8038A8D4 * lbl_80385B08);
            if (M2C_FIELD(arg0, f32 *, 0x15C) <= lbl_8038A8B0) {
                M2C_FIELD(arg0, f32 *, 0x15C) = (f32) (lbl_8038A8D8 * lbl_80385B08);
            }
        }
        if (temp_f31 > lbl_8038A8DC) {
            if (temp_f31 < fn_80068B94(0U)) {
                M2C_FIELD(arg0, f32 *, 0x110) =
                    (f32) ((lbl_8038A8E0 * lbl_80385B08) *
                               (M2C_FIELD(arg0, f32 *, 0x150) - M2C_FIELD(arg0, f32 *, 0x110)) +
                           M2C_FIELD(arg0, f32 *, 0x110));
                M2C_FIELD(arg0, f32 *, 0x114) =
                    (f32) ((lbl_8038A8E0 * lbl_80385B08) *
                               (M2C_FIELD(arg0, f32 *, 0x154) - M2C_FIELD(arg0, f32 *, 0x114)) +
                           M2C_FIELD(arg0, f32 *, 0x114));
                M2C_FIELD(arg0, f32 *, 0x118) =
                    (f32) ((lbl_8038A8E0 * lbl_80385B08) *
                               (M2C_FIELD(arg0, f32 *, 0x158) - M2C_FIELD(arg0, f32 *, 0x118)) +
                           M2C_FIELD(arg0, f32 *, 0x118));
                fn_8015E904(arg0 + 0x110, arg0 + 0x110);
                break;
            }
        }
        M2C_FIELD(arg0, u8 *, 0x16C) = 2U;
        M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_8038A8B0;
        break;
    default:
        temp_r3_2 = M2C_FIELD(arg0, u16 *, 0x100);
        if (!(temp_r3_2 & 0x1000)) {
            M2C_FIELD(arg0, u16 *, 0x100) = (u16) (temp_r3_2 | 0x4000);
        }
        break;
    }
    if (!(M2C_FIELD(arg0, u16 *, 0x100) & 0x4000)) {
        M2C_FIELD(arg0, f32 *, 0x15C) =
            (f32) (lbl_8038A8D8 * lbl_80385B08 + M2C_FIELD(arg0, f32 *, 0x15C));
        if (M2C_FIELD(arg0, f32 *, 0x15C) > lbl_8038A8C8) {
            M2C_FIELD(arg0, f32 *, 0x15C) = (f32) lbl_8038A8C8;
        }
        fn_8015E8DC(arg_sp20, arg0 + 0x110,
                    (f32) (M2C_FIELD(arg0, f32 *, 0x15C) * lbl_80385B08));
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + SP20(0));
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + SP20(1));
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + SP20(2));
        fn_80123F20(arg0 + 0x90, arg0 + 0x110);
        if (fn_80124060(arg0, arg0 + 0x80, M2C_FIELD(&lbl_80223CE8, f32 *, 0xE58), 0x3F) != 0) {
            M2C_FIELD(arg0, u16 *, 0x100) =
                (u16) (M2C_FIELD(arg0, u16 *, 0x100) | 0x6000);
        }
    }
    SP18(0) = (s16) M2C_FIELD(arg0, s32 *, 0x90);
    SP18(1) = (s16) M2C_FIELD(arg0, s32 *, 0x94);
    SP18(2) = (s16) M2C_FIELD(arg0, s32 *, 0x98);
    fn_80014E84(arg0 + 0x40, arg_sp18, 2U, arg0 + 0x80);
    var_r3 = M2C_FIELD(arg0, u16 *, 0x100);
    if (var_r3 & 0x4000) {
        if (var_r3 & 0x2000) {
            fn_8009145C(0x45, arg0 + 0x80, 0, 0, lbl_8038A8B8, lbl_8038A8B0);
            fn_800D335C(arg_sp10, 0, 0, 0x221, arg0 + 0x80, 0, 0, 1, lbl_8038A8B8);
            M2C_FIELD(arg0, u16 *, 0x100) =
                (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFDFFF);
        }
        /* add `extern f32 fn_8003CFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r3 = fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
    return var_r3;
}
