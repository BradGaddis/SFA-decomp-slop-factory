#include "types.h"

extern const f32 lbl_8038A6D8;

void fn_8011BDA0(u32 arg0) {
    u8 sp_frame[32] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))

    u32 temp_ret;
    u32 temp_ret_2;
    u8 *temp_r31;

    temp_r31 = (unsigned char *) (arg0 + 0x40);
    if ((s8) M2C_FIELD(arg0, u8 *, 0xC1) != 0) {
        goto block_5;
    }
    if (lbl_8038A6D8 == fn_80070990(M2C_FIELD(temp_r31, void **, 0x68), (s32) temp_r31, ((s32)0))) {
        goto block_5;
    }
    fn_8001DA20(0U, (u32) &arg_sp20);
    fn_8002045C((s32) &arg_sp20, (s32) &arg_sp20);
    fn_8002045C((s32) &arg_sp10, (s32) (temp_r31 + 0x30));
    ((s32)0);
    if (arg_sp18 != arg_sp28) {
        goto block_4;
    }
block_4:
    fn_8015D214((s32) temp_r31);
    fn_80019BE0();
    fn_80019A1C(1, (s32) (u32) (u64) fn_80019A1C(0, ((s32)0), ((s32)0), ((s32)0), ((s32)0)), ((s32)0), ((s32)0), ((s32)0));
    fn_80019C50(arg0 + 0xE0);
    fn_80019808(NULL, arg0 + 0x108, arg0 + 0xF0);
    fn_80019898();
    temp_ret = fn_801621B0((s32) M2C_FIELD(temp_r31, void **, 0x68), ((s32)0));
    /* add `extern f32 fn_800198B8(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_2 = fn_800198B8(temp_ret, (s32) (u32) (u64) temp_ret, ((s32)0));
    fn_800198B8(temp_ret_2, (s32) (u32) (u64) temp_ret_2, ((s32)0));
    fn_80019B90();
block_5:
    return;
}
