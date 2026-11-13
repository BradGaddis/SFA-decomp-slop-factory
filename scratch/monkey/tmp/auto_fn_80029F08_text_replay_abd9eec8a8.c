#include "types.h"

extern M2C_UNK memset();            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_8038711C;
extern const f32 lbl_80387128;
extern const f32 lbl_8038712C;

    extern M2C_UNK fn_8003D6F0;
    extern M2C_UNK fn_80029A8C;
    extern M2C_UNK fn_80029AD0;
u32 fn_80029F08(u32 arg0, u32 arg1) {
    u8 sp_frame[48] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp18 (*(M2C_UNK *)(sp_frame - 0x8))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(s32 *)(sp_frame + 0x8))
#define arg_sp2C (*(s32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f64 *)(sp_frame + 0x10))
#define arg_sp38 (*(f64 *)(sp_frame + 0x18))
#define arg_sp40 (*(f64 *)(sp_frame + 0x20))
#define arg_sp48 (*(f64 *)(sp_frame + 0x28))
#define arg_sp50 (*(f64 *)(sp_frame + 0x30))
#define arg_sp58 (*(f64 *)(sp_frame + 0x38))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))
#define arg_sp6C (*(f32 *)(sp_frame + 0x4C))

    u32 temp_r3;

    memset(&arg_sp30, 0, 0x40);
    arg_sp60 = M2C_FIELD(arg0, f32 *, 0);
    arg_sp64 = M2C_FIELD(arg0, f32 *, 4);
    arg_sp68 = M2C_FIELD(arg0, f32 *, 8);
    arg_sp6C = lbl_8038712C;
    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, M2C_FIELD(&lbl_802A2B60, s32 *, 0x18C), -1, 0x130);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, u32 (**)(u32, f32, f32, f32, f32), 0x20) = (unsigned int (*)(unsigned int, float, float, float, float)) (fn_80029AD0);
        M2C_FIELD(temp_r3, void (**)(s32), 0x24) = (void (*)(int)) (fn_80029A8C);
        M2C_FIELD(temp_r3, void (**)(void *), 0x2C) = (void (*)(void *)) (fn_8003D6F0);
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x130;
        M2C_FIELD(temp_r3, f32 *, 0xC0) = (f32) lbl_8038711C;
        M2C_FIELD(temp_r3, f32 *, 0xC4) = (f32) lbl_8038711C;
        M2C_FIELD(temp_r3, f32 *, 0xC8) = (f32) lbl_8038711C;
        M2C_FIELD(temp_r3, f32 *, 0x80) = arg_sp60;
        M2C_FIELD(temp_r3, f32 *, 0x84) = arg_sp64;
        M2C_FIELD(temp_r3, f32 *, 0x88) = arg_sp68;
        M2C_FIELD(temp_r3, f64 *, 0xE0) = arg_sp30;
        M2C_FIELD(temp_r3, f64 *, 0xE8) = arg_sp38;
        M2C_FIELD(temp_r3, f64 *, 0xF0) = arg_sp40;
        M2C_FIELD(temp_r3, f64 *, 0xF8) = arg_sp48;
        M2C_FIELD(temp_r3, f64 *, 0x100) = arg_sp50;
        M2C_FIELD(temp_r3, f64 *, 0x108) = arg_sp58;
        M2C_FIELD(temp_r3, f64 *, 0x110) = (f64) arg_sp60;
        M2C_FIELD(temp_r3, f64 *, 0x118) = (f64) arg_sp68;
        M2C_FIELD(temp_r3, f64 *, 0x110) = (f32) lbl_8038711C;
        M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) lbl_8038711C;
        M2C_FIELD(temp_r3, f64 *, 0x118) = (f32) lbl_8038711C;
        M2C_FIELD(temp_r3, s32 *, 0xA8) = 0x261;
        M2C_FIELD(temp_r3, f32 *, 0x9C) = (f32) lbl_8038712C;
        M2C_FIELD(temp_r3, f32 *, 0xA0) = (f32) lbl_8038712C;
        M2C_FIELD(temp_r3, f32 *, 0xA4) = (f32) lbl_8038712C;
        M2C_FIELD(temp_r3, s16 *, 0xCC) = (s16) arg1;
        M2C_FIELD(temp_r3, f32 *, 0xD0) = (f32) (lbl_80387128 * ((f32) M2C_FIELD(&lbl_802A3050, s16 *, 0x1E2) / (f32) M2C_FIELD(&lbl_802A3050, s16 *, 0x1E0)));
        arg_sp10 = 0;
        arg_sp14 = -1;
        fn_800D335C((u32) &arg_sp18, (u32) &arg_sp10, temp_r3, 0x56U, 0U, 0U, 0U, 1U, lbl_8038712C);
        arg_sp20 = arg_sp10;
        arg_sp24 = arg_sp14;
        fn_800D2EF8(&arg_sp20, temp_r3 + 0x40);
        arg_sp28 = arg_sp10;
        arg_sp2C = arg_sp14;
        fn_800D32DC(&arg_sp28, 1, arg_sp10, ((s32)0));
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, s32 *, 0x34) = (s32) (M2C_FIELD(temp_r3, s32 *, 0x34) + 1);
    }
    return temp_r3;
}
