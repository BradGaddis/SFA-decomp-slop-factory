#include "types.h"








#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

class CUnit {
public:
    virtual void v0();
    virtual M2C_UNK v1(s32);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual u32 v7();
};

typedef struct S_fn_8017DE44_0 {
    u8 * f_000;
    u8 pad_004[0x8];
    s32 f_00C;
    u8 __attribute__((aligned(16))) pad_010[0x10];
    u16 f_020;
    u8 pad_022[0x42];
    s32 f_064;
    s32 f_068;
} S_fn_8017DE44_0;
extern "C" s32 fn_8017F3E0(s32, s32, s32, s32, s32);
extern "C" void * fn_8017C340(s32);
extern "C" void fn_8017D254(s32, s32, s32);
extern "C" u8 lbl_80295AFC[];
extern "C" u8 lbl_80295B6C[];

extern "C" void *fn_8017DE44(S_fn_8017DE44_0 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s16 sp2C;
    s16 sp28;
    s32 sp24;
    s32 sp20;
    s16 sp16;
    s16 sp14;
    s32 spC;
    u8 *sp8;
    s32 temp_r30;
    s32 temp_r3_2;
    s32 temp_r3_3;
    u8 *temp_r3;
    u8 *var_r30;

    temp_r3 = (unsigned char *) (fn_8017C340(arg0->f_00C + 0x70));
    var_r30 = temp_r3;
    if (temp_r3 == NULL) {
        var_r30 = &arg0->pad_022[0x2A];
    }
    if (((CUnit *)(var_r30))->v7() == 0U) {
        M2C_FIELD(var_r30, s16 *, 0x20) = (s16) (M2C_FIELD(var_r30, s16 *, 0x20) + 1);
        return var_r30;
    }
    temp_r3_2 = arg0->f_00C;
    if ((u32) M2C_FIELD(temp_r3_2, u32 *, 0x68) >= (u32) M2C_FIELD(temp_r3_2, u32 *, 0x64)) {
        return NULL;
    }
    sp8 = lbl_80295B6C;
    spC = -1;
    sp14 = 0;
    sp16 = 0;
    sp20 = -1;
    sp24 = 0;
    sp28 = 0;
    sp8 = lbl_80295AFC;
    sp2C = 0;
    temp_r3_3 = fn_8017F3E0(temp_r3_2, arg1, (s32) &sp8, 0, -1);
    temp_r30 = temp_r3_3;
    sp8 = lbl_80295AFC;
    sp8 = lbl_80295B6C;
    fn_8017D254(temp_r3_3, (s32) lbl_80295B6C, (s32) lbl_80295AFC);
    ((CUnit *)(temp_r30))->v1(arg1);
    M2C_FIELD(temp_r30, s16 *, 0x20) = (s16) (M2C_FIELD(temp_r30, s16 *, 0x20) + 1);
    return (void *) temp_r30;
}
