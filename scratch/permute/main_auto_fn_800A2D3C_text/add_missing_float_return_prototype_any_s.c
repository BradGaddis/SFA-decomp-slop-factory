#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern s32 lbl_80386000;
extern s32 lbl_80386004;
extern u8 *lbl_80386018;
extern const f32 lbl_80388BC0;
extern const f32 lbl_80388BC8;
extern f32 lbl_80388BE4;
extern f32 lbl_80388BF0;
extern const f32 lbl_80388BF8;
extern const f32 lbl_80388BFC;

u32 fn_800A2D3C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 temp_f1;
    f32 temp_f2;
    s32 var_ctr;
    u32 temp_r30;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_ret;
    u32 var_r7;
    u8 var_r4;
    void *temp_r5;
    u8 *var_r3;
    u32 b0;

    var_r7 = arg4;
    *((s32 *) &temp_r30) = var_r7;
    if ((void *) lbl_80386018 != NULL) {
        goto block_2;
    }
    return -1U;
block_2:
    if (arg1 >= 4U) {
        goto block_4;
    }
    var_r7 = arg2;
    goto block_11;
block_4:
  var_r3 = lbl_80386018 + (var_r4 * 4);
   var_r4 = M2C_FIELD(&lbl_802A2B60, u8 *, 0x153);
    var_ctr = 4 - var_r4;
    if ((s32) var_r4 >= 4) {
        goto block_9;
    }
loop_5:
    if ((u32) M2C_FIELD(var_r3, u32 *, 0xD0) == arg2) {
        goto block_7;
    }
    if ((u32) M2C_FIELD(var_r3, u32 *, 0xC0) != 0U) {
        goto block_8;
    }
block_7:
    var_r7 = (u32) var_r4;
    M2C_FIELD((lbl_80386018 + (var_r4 * 4)), u32 *, 0xD0) = arg2;
    goto block_9;
block_8:
    var_r3 += 4;
    var_r4 += 1;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_5;
    }
block_9:
    if ((s32) var_r4 < 4) {
        goto block_11;
    }
    return -1U;
block_11:
    M2C_FIELD((lbl_80386018 + (var_r7 * 4)), s32 *, 0xC0) = 1;
    M2C_FIELD(lbl_80386018, u32 *, 0xE0) = var_r7;
    M2C_FIELD(lbl_80386018, f32 *, 0xE4) = farg0;
    temp_r5 = lbl_80386018 + ((var_r7 * 0xC) + 0x90);
    M2C_FIELD(temp_r5, f32 *, 0) = (f32) M2C_FIELD(arg3, f32 *, 0);
    M2C_FIELD(temp_r5, f32 *, 4) = (f32) M2C_FIELD(arg3, f32 *, 4);
    M2C_FIELD(temp_r5, f32 *, 8) = (f32) M2C_FIELD(arg3, f32 *, 8);
    M2C_FIELD(lbl_80386018, f32 *, 0x100) = (f32) -((lbl_80388BF8 * M2C_FIELD(temp_r30, f32 *, 0)) - M2C_FIELD((lbl_80386018 + (M2C_FIELD(lbl_80386018, u32 *, 0xE0) * 0xC)), f32 *, 0x90));
    M2C_FIELD(lbl_80386018, f32 *, 0x104) = (f32) -((lbl_80388BF8 * M2C_FIELD(temp_r30, f32 *, 4)) - M2C_FIELD((lbl_80386018 + (M2C_FIELD(lbl_80386018, u32 *, 0xE0) * 0xC)), f32 *, 0x94));
    M2C_FIELD(lbl_80386018, f32 *, 0x108) = (f32) -((lbl_80388BF8 * M2C_FIELD(temp_r30, f32 *, 8)) - M2C_FIELD((lbl_80386018 + (M2C_FIELD(lbl_80386018, u32 *, 0xE0) * 0xC)), f32 *, 0x98));
    M2C_FIELD(lbl_80386018, f32 *, 0x110) = (f32) *((u8 *)0);
    M2C_FIELD(lbl_80386018, f32 *, 0x114) = (f32) M2C_FIELD(((u8 *)0), f32 *, 4);
    M2C_FIELD(lbl_80386018, f32 *, 0x118) = (f32) M2C_FIELD(((u8 *)0), f32 *, 8);
    M2C_FIELD(lbl_80386018, f32 *, 0x11C) = (f32) M2C_FIELD(((u8 *)0), f32 *, 0xC);
    fn_801966C4(var_r7 + 0x10100010);
    fn_801966B8(0, 0);
    /* add `extern f32 fn_80176098(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_80176098(lbl_80388BC0, lbl_80388BC0, lbl_80388BC0, lbl_80388BC0);
    fn_80176218(3U, (u32) (u64) temp_ret, (*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0), ((s32)0));
    fn_8017703C(lbl_80388BC8, lbl_80388BC8, (f32) lbl_80386000 - lbl_80388BE4, (f32) lbl_80386004 - lbl_80388BE4, lbl_80388BC0, lbl_80388BC8);
    temp_f2 = M2C_FIELD(lbl_80386018, f32 *, 0xE4);
    temp_f1 = -temp_f2;
    fn_8018079C(temp_f1, temp_f2, temp_f1, temp_f2, lbl_80388BC8, lbl_80388BF0);
    fn_801800C4((u32) (lbl_80386018 + 0x100), (u32) (lbl_80386018 + ((M2C_FIELD(lbl_80386018, u32 *, 0xE0) * 0xC) + 0x90)), (u32) (lbl_80386018 + 0x70));
    fn_801969D8((s32) M2C_FIELD(lbl_80386018, u32 *, 0xE0));
    temp_r3 = M2C_FIELD(lbl_80386018, u32 *, 0xE0);
    fn_80196A5C((s32) M2C_FIELD(lbl_80386018, u32 *, 0xE0), (s32) (u32) (u64) fn_80196B20((s32) temp_r3, temp_r3 + 0x10100010), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    if (!((f32) fabs(M2C_FIELD(temp_r30, f32 *, 0)) < lbl_80388BFC)) {
        goto block_14;
    }
    if (!((f32) fabs(M2C_FIELD(temp_r30, f32 *, 8)) < lbl_80388BFC)) {
        goto block_14;
    }
    fn_801800C4((u32) (lbl_80386018 + 0x100), (u32) (lbl_80386018 + ((M2C_FIELD(lbl_80386018, u32 *, 0xE0) * 0xC) + 0x90)), (u32) (lbl_80386018 + 0x80));
    temp_r3_2 = M2C_FIELD(lbl_80386018, u32 *, 0xE0);
    fn_80196A1C((s32) temp_r3_2, (s32) (lbl_80386018 + 0x100), (s32) (lbl_80386018 + ((temp_r3_2 * 0xC) + 0x90)), (s32) (lbl_80386018 + 0x80));
    goto block_15;
block_14:
    fn_801800C4((u32) (lbl_80386018 + 0x100), (u32) (lbl_80386018 + ((M2C_FIELD(lbl_80386018, u32 *, 0xE0) * 0xC) + 0x90)), (u32) (lbl_80386018 + 0x70));
    temp_r3_3 = M2C_FIELD(lbl_80386018, u32 *, 0xE0);
    fn_80196A1C((s32) temp_r3_3, (s32) (lbl_80386018 + 0x100), (s32) (lbl_80386018 + ((temp_r3_3 * 0xC) + 0x90)), (s32) (lbl_80386018 + 0x70));
block_15:
    return var_r7;
}
