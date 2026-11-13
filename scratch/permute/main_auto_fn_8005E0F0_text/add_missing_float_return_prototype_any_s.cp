#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8003B898(void *, void *, void *, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8003C890(M2C_UNK);
extern "C" M2C_UNK fn_8003C8C4(M2C_UNK);

extern "C" f32 lbl_80385B08;
extern "C" const f32 lbl_80387CD0;

extern "C" u32 fn_8005E0F0(u32 arg0, f32 farg0) {
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f30;
    u16 *temp_r30;
    u16 temp_r3_2;
    u32 temp_r3;
    u16 *phi_r30;
    u32 temp_r7;
    void *temp_r8;

    u32 saved_reg_r30;
    phi_r30 = (unsigned short *) (saved_reg_r30);
    if (arg0 == 0) {
        return 0U;
    }
    if (((u32) M2C_FIELD(arg0, u32 *, 0) == 0U) || ((u32) M2C_FIELD(arg0, u32 *, 4) == 0U)) {
        return 0U;
    }
    if (M2C_FIELD(arg0, s16 *, 8) >= 0) {
  /* add `extern f32 fn_8003C8C4(s32);` at file scope if retail shows a bare `bl` with no conversion */
  temp_f30 = fn_8003C8C4((s32) arg0);
   temp_r3 = M2C_FIELD(arg0, u32 *, 4);
        temp_r30 = (unsigned short *) (temp_r3 + (M2C_FIELD(arg0, s16 *, 8) * 4));
        temp_r7 = M2C_FIELD(arg0, u32 *, 0);
        temp_r8 = (void *) (temp_r7 + ((*temp_r30 * 0xC) + ((s32) fn_8003C890((s32) temp_r3) * 0xC)));
        sp14 = M2C_FIELD(temp_r8, f32 *, 0);
        sp18 = M2C_FIELD(temp_r8, f32 *, 4);
        sp1C = M2C_FIELD(temp_r8, f32 *, 8);
        sp8 = M2C_FIELD(temp_r8, f32 *, 0xC);
        spC = M2C_FIELD(temp_r8, f32 *, 0x10);
        sp10 = M2C_FIELD(temp_r8, f32 *, 0x14);
        fn_8003B898((void *)(&sp20),(void *)(&sp14),(void *)(&sp8),0,(s32) temp_r7);
        phi_r30 = temp_r30;
    } else {
        sp20 = M2C_FIELD(arg0, f32 *, 0x10);
        sp24 = M2C_FIELD(arg0, f32 *, 0x14);
        sp28 = M2C_FIELD(arg0, f32 *, 0x18);
    }
    if (M2C_FIELD(arg0, f32 *, 0x28) > lbl_80387CD0) {
        sp14 = M2C_FIELD(arg0, f32 *, 0x1C);
        sp18 = M2C_FIELD(arg0, f32 *, 0x20);
        sp1C = M2C_FIELD(arg0, f32 *, 0x24);
        fn_8003B898((void *)(&sp20),(void *)(&sp20),(void *)(&sp14),0,((s32)0));
        M2C_FIELD(arg0, f32 *, 0x28) = (f32) (M2C_FIELD(arg0, f32 *, 0x28) - (lbl_80385B08 / M2C_FIELD(arg0, f32 *, 0x2C)));
        if (M2C_FIELD(arg0, f32 *, 0x28) < lbl_80387CD0) {
            M2C_FIELD(arg0, f32 *, 0x28) = (f32) lbl_80387CD0;
        }
    }
    M2C_FIELD(arg0, f32 *, 0x10) = sp20;
    M2C_FIELD(arg0, f32 *, 0x14) = sp24;
    M2C_FIELD(arg0, f32 *, 0x18) = sp28;
    if (M2C_FIELD(arg0, s16 *, 8) < 0) {
        return 0U;
    }
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) (M2C_FIELD(arg0, f32 *, 0xC) + farg0);
    temp_r3_2 = M2C_FIELD(phi_r30, u16 *, 2);
    if (M2C_FIELD(arg0, f32 *, 0xC) < (f32) (temp_r3_2 - 1)) {
        return 0U;
    }
    M2C_FIELD(arg0, f32 *, 0xC) = fn_8003C8C4((s32) temp_r3_2);
    M2C_FIELD(arg0, s16 *, 8) = (s16) M2C_FIELD(arg0, s16 *, 0xA);
    return 1U;
}
