#include "types.h"

extern M2C_UNK fn_801BCFC8();                      /* extern */

u32 fn_801B51BC(u32 arg0, u32 arg1, u32 arg2) {
    M2C_UNK sp8;
    s32 temp_r4;
    s32 temp_r30;
    s32 temp_r29;
    u32 temp_r27;

    if (fn_801B73DC((s32) arg0) != 0) {
        return fn_801B4FC4(0, -0xFCFDF7);
    }
    fn_801DF934(&sp8);
    fn_801BCF9C();
    fn_801B0760();
    if ((s32) M2C_FIELD(arg0, s32 *, 0x358) == 2) {
        return fn_801BE2D4();
    }
    temp_r30 = M2C_FIELD(arg0, s32 *, 0x25C);
    temp_r29 = M2C_FIELD(arg0, s32 *, 0x260);
    M2C_FIELD(arg0, s32 *, 0x264) = (s32) M2C_FIELD(arg2, s32 *, 0);
    M2C_FIELD(arg0, s32 *, 0x268) = (s32) M2C_FIELD(arg2, s32 *, 4);
    M2C_FIELD(arg0, s32 *, 0x26C) = (s32) M2C_FIELD(arg2, s32 *, 8);
    M2C_FIELD(arg0, s32 *, 0x270) = (s32) M2C_FIELD(arg2, s32 *, 0xC);
    M2C_FIELD(arg0, s32 *, 0x274) = (s32) M2C_FIELD(arg2, s32 *, 0x10);
    M2C_FIELD(arg0, s32 *, 0x278) = (s32) M2C_FIELD(arg2, s32 *, 0x14);
    M2C_FIELD(arg0, s32 *, 0x27C) = (s32) M2C_FIELD(arg2, s32 *, 0x18);
    M2C_FIELD(arg0, s32 *, 0x280) = (s32) M2C_FIELD(arg2, s32 *, 0x1C);
    M2C_FIELD(arg0, s32 *, 0x284) = (s32) M2C_FIELD(arg2, s32 *, 0x20);
    M2C_FIELD(arg0, s32 *, 0x288) = (s32) M2C_FIELD(arg2, s32 *, 0x24);
    temp_r4 = M2C_FIELD(arg2, s32 *, 0x28);
    M2C_FIELD(arg0, s32 *, 0x28C) = temp_r4;
    M2C_FIELD(arg0, s32 *, 0x290) = (s32) M2C_FIELD(arg2, s32 *, 0x2C);
    fn_801BCFC8(arg0, temp_r4);
    fn_801B2F90((s32) arg0);
    fn_801B2F70((void *) arg0);
    fn_801B2F6C();
    /* add `extern f32 fn_801B57C8(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r27 = fn_801B57C8(arg0, arg1, M2C_ERROR(/* Read from unset register $r5 */));
    fn_801BCFC4();
    M2C_STRUCT_COPY(M2C_FIELD(arg2, s32 *, 0x24) - 4 + 4, arg0 + 0x1CC + 4, 0x80);
    M2C_FIELD(arg2, s32 *, 0x28) = (s32) (M2C_FIELD(arg0, s32 *, 0x25C) - temp_r30);
    M2C_FIELD(arg2, s32 *, 0x2C) = (s32) (M2C_FIELD(arg0, s32 *, 0x260) - temp_r29);
    fn_801DF900(&sp8);
    return temp_r27;
}
