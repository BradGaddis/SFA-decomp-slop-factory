#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80223B40;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A6500;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 fn_8015F068(s32);
void fn_800FE83C(s32, f32, f32, f32, s32);
void fn_8015E8DC(void *, void *, f32);
extern f32 lbl_80385B08;
extern const f32 lbl_80386FC8;
extern const f32 lbl_80386FD0;
extern const f32 lbl_80386FF8;
extern const f32 lbl_8038700C;
extern const f32 lbl_80387010;
extern const f32 lbl_80387014;
extern const f32 lbl_80387020;
extern const f32 lbl_8038702C;
extern f32 lbl_80387048;
extern f32 lbl_8038704C;
extern f32 lbl_80387050;
extern const f32 lbl_80387054;

u32 fn_80023498(u32 arg0) {
    u8 sp_frame[32] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x10))
#define arg_sp10 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp18 (*(M2C_UNK *)(sp_frame + 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x10))
#define arg_sp24 (*(f32 *)(sp_frame + 0x14))
#define arg_sp28 (*(f32 *)(sp_frame + 0x18))

    M2C_UNK *var_r3;
    f32 temp_f1;
    s16 temp_r4;
    u8 __attribute__((aligned(16))) temp_r3;
    u8 temp_r3_2;

    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + (s32) ((lbl_80387020 * (lbl_80387014 * lbl_80385B08)) / lbl_80387010));
    M2C_FIELD(arg0, s32 *, 0x90) = 0;
    if (M2C_FIELD(arg0, s16 *, 0x16C) > 0) {
        if ((u16) M2C_FIELD(arg0, u16 *, 0x168) == 0x12) {
            fn_80026670(M2C_FIELD(arg0, u32 *, 0x10), arg0 + 0x80, 0x17U, (u32) M2C_FIELD(arg0, u8 *, 0x170));
        }
        M2C_FIELD(arg0, u8 *, 0x172) = 1U;
    }
    temp_r3 = M2C_FIELD(arg0, u8 *, 0x172);
    if ((s8) temp_r3 != 0) {
        if ((s8) temp_r3 == 1) {
            fn_800D335C((u32) &arg_sp18, 0U, 0U, 0x46U, arg0 + 0x80, 0U, 0U, 1U, lbl_80386FC8);
        } else {
            fn_8002201C(M2C_FIELD(arg0, u32 *, 0x178), arg0);
        }
        return fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
    M2C_FIELD(arg0, f32 *, 0x15C) = (f32) (M2C_FIELD(arg0, f32 *, 0x15C) - lbl_80385B08);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x15C);
    if (temp_f1 < lbl_8038700C) {
        if (temp_f1 <= lbl_80386FD0) {
            fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x46U, arg0 + 0x80, 0U, 0U, 1U, lbl_80386FC8);
            return fn_8003CFD0((u32) &lbl_802B2900, arg0);
        }
        temp_r3_2 = M2C_FIELD(arg0, u8 *, 0x174);
        if ((s8) temp_r3_2 <= 0) {
            M2C_FIELD(arg0, u8 *, 0x174) = (u8) (s32) (lbl_80387048 + temp_f1);
            M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFE);
        } else {
            M2C_FIELD(arg0, u8 *, 0x174) = (u8) (temp_r3_2 - 1);
            M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) | 1);
        }
        goto block_15;
    }
block_15:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x175) != 0) {
        fn_8015E8DC(&arg_sp20, (void *)(arg0 + 0x150), lbl_80385B08);
        M2C_FIELD(arg0, f32 *, 0xE0) = (f32) (M2C_FIELD(arg0, f32 *, 0xE0) + arg_sp20);
        M2C_FIELD(arg0, f32 *, 0xE4) = (f32) (M2C_FIELD(arg0, f32 *, 0xE4) + arg_sp24);
        M2C_FIELD(arg0, f32 *, 0xE8) = (f32) (M2C_FIELD(arg0, f32 *, 0xE8) + arg_sp28);
        if (fn_800312A0(arg0 + 0x130, arg0 + 0xE0, arg0 + 0x150, arg0, lbl_8038702C, arg_sp24) != 0) {
            M2C_FIELD(arg0, f32 *, 0x154) = (f32) lbl_80386FD0;
        }
        if ((u32) M2C_FIELD(arg0, u32 *, 0x130) == 0U) {
            M2C_FIELD(arg0, u8 *, 0x175) = 0U;
        }
    }
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0xE0);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0xE4);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0xE8);
    if ((u8) M2C_FIELD(((u8 *)&lbl_80223B40 + (M2C_FIELD(arg0, u16 *, 0x168) * 0xE)), u8 *, 6) != 0) {
        M2C_FIELD(arg0, s32 *, 0x164) = (s32) ((lbl_8038704C * ((lbl_80387050 * lbl_80385B08) / lbl_80387054)) + (f32) M2C_FIELD(arg0, s32 *, 0x164));
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + ((fn_8015F068(M2C_FIELD(arg0, s32 *, 0x164)) * lbl_80386FF8) + M2C_FIELD(arg0, f32 *, 0x160)));
    }
    if ((u16) M2C_FIELD(arg0, u16 *, 0x168) == 0x1D) {
        fn_800FE83C(0x8000, M2C_FIELD(arg0, f32 *, 0x80), M2C_FIELD(arg0, f32 *, 0x84), M2C_FIELD(arg0, f32 *, 0x88), 0x19);
    }
    var_r3 = &lbl_802A2B60;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
        temp_r4 = M2C_FIELD(arg0, s16 *, 0x16A);
        if ((temp_r4 >= 0) && (temp_r4 < 0x80)) {
            var_r3 = &lbl_802A6500;
            ((u8 *)&lbl_802A6500)[temp_r4] = 0x14;
        }
    }
    return (u32) var_r3;
}
