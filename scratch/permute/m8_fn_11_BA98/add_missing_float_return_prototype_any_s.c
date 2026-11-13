#include "types.h"

extern void fn_11_BD0C();
__declspec(section ".data") extern const f32 lbl_11_rodata_92C;
__declspec(section ".data") extern const f32 lbl_11_rodata_950;
__declspec(section ".data") extern const f32 lbl_11_rodata_960;
__declspec(section ".data") extern f32 lbl_11_rodata_964;
__declspec(section ".data") extern f32 lbl_11_rodata_968;
__declspec(section ".data") extern const f32 lbl_11_rodata_96C;
extern M2C_UNK lbl_802B2900;
extern void *lbl_80386450;

u32 fn_11_BA98(u8 *arg0, s32 arg1) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp18 (*(s32 *)(sp_frame - 0x8))
#define arg_sp1C (*(s32 *)(sp_frame - 0x4))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(s32 *)(sp_frame + 0x8))
#define arg_sp2C (*(s32 *)(sp_frame + 0xC))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp34 (*(s32 *)(sp_frame + 0x14))
#define arg_sp38 (*(s32 *)(sp_frame + 0x18))
#define arg_sp3C (*(s32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))

    u32 temp_r3;
    u32 temp_r4;

    if ((void *) lbl_80386450 == NULL) {
        return 0U;
    }
    temp_r4 = M2C_FIELD(lbl_80386450, u32 *, 0x10C);
    if (temp_r4 == 0U) {
        return 0U;
    }
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r4, -1, 0x50);
    if (temp_r3 != 0) {
        fn_80020288((s32) temp_r3, 0);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_11_BD0C);
        M2C_FIELD(temp_r3, void **, 0x4C) = arg0;
        M2C_FIELD(temp_r3, s32 *, 0x3C) = (s32) M2C_FIELD(arg0, u8 *, 4);
        M2C_FIELD(temp_r3, s32 *, 0x40) = (s32) M2C_FIELD(arg0, s32 *, 0);
        if (arg1 != 0x71) {
            if (arg1 < 0x71) {
                goto block_10;
            }
            if (arg1 < 0x73) {
                arg_sp40 = lbl_11_rodata_92C;
                arg_sp44 = lbl_11_rodata_92C;
                arg_sp48 = lbl_11_rodata_96C;
                fn_800D335C((u32) &arg_sp18, 0U, (u32) arg0, 0x281U, (u32) &arg_sp40, 0U, 0U, 1U, lbl_11_rodata_950);
                M2C_FIELD(temp_r3, s32 *, 0x44) = arg_sp18;
                M2C_FIELD(temp_r3, s32 *, 0x48) = arg_sp1C;
                arg_sp10 = M2C_FIELD(temp_r3, s32 *, 0x44);
                arg_sp14 = M2C_FIELD(temp_r3, s32 *, 0x48);
                fn_800D2EF8(&arg_sp10, (s32) (arg0 + 0x40));
                M2C_FIELD(temp_r3, f32 *, 0x38) = (f32) lbl_11_rodata_964;
            } else {
block_10:
                arg_sp40 = lbl_11_rodata_92C;
                arg_sp44 = lbl_11_rodata_92C;
                arg_sp48 = lbl_11_rodata_960;
                fn_800D335C((u32) &arg_sp38, 0U, (u32) arg0, 0x27FU, (u32) &arg_sp40, 0U, 0U, 1U, lbl_11_rodata_964);
                M2C_FIELD(temp_r3, s32 *, 0x44) = arg_sp38;
                M2C_FIELD(temp_r3, s32 *, 0x48) = arg_sp3C;
                arg_sp30 = M2C_FIELD(temp_r3, s32 *, 0x44);
                arg_sp34 = M2C_FIELD(temp_r3, s32 *, 0x48);
                fn_800D2EF8(&arg_sp30, (s32) (arg0 + 0x40));
                M2C_FIELD(temp_r3, f32 *, 0x38) = (f32) lbl_11_rodata_964;
            }
        } else {
            arg_sp40 = lbl_11_rodata_92C;
            arg_sp44 = lbl_11_rodata_92C;
            arg_sp48 = lbl_11_rodata_950;
            fn_800D335C((u32) &arg_sp28, 0U, (u32) arg0, 0x280U, (u32) &arg_sp40, 0U, 0U, 1U, lbl_11_rodata_968);
            M2C_FIELD(temp_r3, s32 *, 0x44) = arg_sp28;
            M2C_FIELD(temp_r3, s32 *, 0x48) = arg_sp2C;
            arg_sp20 = M2C_FIELD(temp_r3, s32 *, 0x44);
            arg_sp24 = M2C_FIELD(temp_r3, s32 *, 0x48);
            fn_800D2EF8(&arg_sp20, (s32) (arg0 + 0x40));
            M2C_FIELD(temp_r3, f32 *, 0x38) = (f32) lbl_11_rodata_964;
        }
    }
    return temp_r3;
}
