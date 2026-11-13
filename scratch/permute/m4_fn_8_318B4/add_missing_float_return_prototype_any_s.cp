#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct {
    u8 pad_00[0x10];
    u32 f10;
} CObj;

typedef struct S_fn_8_318B4_0 {
    u8 * f_000;
    u8 pad_004[0xC];
    s32 f_010;
    u8 pad_014[0x14];
    s32 f_028;
} S_fn_8_318B4_0;
typedef struct S_fn_8_318B4_1 {
    u8 pad_000[0x4];
    s32 f_004;
} S_fn_8_318B4_1;
extern "C" s32 fn_8_2BB0(u8*);
extern "C" s32 fn_8_3B644(s32, s32, s32);
extern "C" s32 fn_8_420C0(s32, s32, s32);
extern "C" void * fn_8_3AFC0(s32, s32);
extern "C" void fn_8_39BB0(void *, s16);
extern "C" void fn_8_42660(void*);

extern "C" s32 fn_8_318B4(S_fn_8_318B4_0 *arg0, S_fn_8_318B4_1 *arg1, s32 arg2, s32 arg3) {
    u32 sp18;
    s32 sp3C;
    S_fn_8_318B4_1 *sp38;
    s32 sp34;
    S_fn_8_318B4_1 *sp30;
    M2C_UNK sp24;
    u8 sp20;
    s32 sp1C;
    s32 sp14;
    u8 sp10;
    s32 spC;
    M2C_UNK sp8;
    S_fn_8_318B4_1 *temp_r30_2;
    s32 temp_r3;
    u32 *var_r31;
    u32 *var_r3;
    u32 temp_r30;

    arg0->f_028 = (s32) arg1;
    fn_8_42660((void*)(&arg0->pad_014[4]));
    var_r3 = M2C_FIELD(arg0->f_000, u32 *(**)(S_fn_8_318B4_0 *), 0xA8)(arg0);
    var_r31 = var_r3;
loop_4:
    if (var_r31 != NULL) {
        temp_r30 = *var_r31;
        if (temp_r30 != 0U) {
            sp30 = arg1;
            sp38 = (S_fn_8_318B4_1 *) 0;
            sp3C = 0;
            /* add `extern f32 fn_8_2BB0(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_r3 = fn_8_2BB0((u8*)((u8 *) arg1->f_004));
            sp34 = temp_r3;
            if (temp_r3 == -1) {
                fn_8_3B644((s32) &sp24, (s32) temp_r30, (s32) &sp8);
                temp_r30_2 = sp30 + 8;
                fn_8_420C0((s32) &sp14, (s32) temp_r30_2, (s32) &sp24);
                spC = sp14;
                sp10 = sp18;
                sp1C = sp14;
                sp20 = sp18;
                sp38 = temp_r30_2;
                sp3C = sp14 + 0xC;
                fn_8_39BB0((void *)(&sp24),-1);
            }
            var_r3 = (unsigned int *) (fn_8_3AFC0((s32) &arg0->pad_014[4], (s32) &sp30));
            ((CObj *)(var_r3))->f10 = (unsigned int) (var_r31);
            var_r31 += 0x10;
            goto loop_4;
        }
    }
    return (s32) var_r3;
}
