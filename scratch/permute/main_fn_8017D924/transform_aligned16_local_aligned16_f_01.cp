#include "types.h"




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

typedef struct S_fn_8017D924_0 {
    u8 * f_000;
    u8 pad_004[0x4];
    s32 f_008;
    u8 pad_00C[0x4];
    s32 __attribute__((aligned(16))) f_010;
    u8 pad_014[0xC];
    u16 f_020;
    u8 pad_022[0x62];
    s32 f_084;
    s32 f_088;
} S_fn_8017D924_0;
extern "C" s32 fn_8017C434(u32);
extern "C" s32 fn_8017F250(s32, s32, s32, s32, s32);
extern "C" void fn_8017D11C(s32, s32, s32);
extern "C" u8 lbl_80295B6C[];
extern "C" u8 lbl_80295C34[];

extern "C" void *fn_8017D924(S_fn_8017D924_0 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 sp6C;
    s32 sp68;
    s32 sp64;
    s16 sp60;
    s32 sp5C;
    s32 sp58;
    s16 sp4E;
    s16 sp4C;
    s32 sp44;
    u8 *sp40;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s16 sp28;
    s32 sp24;
    s32 sp20;
    s16 sp16;
    s16 sp14;
    s32 spC;
    u8 *sp8;
    s32 temp_r30;
    s32 temp_r30_2;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 var_r30;

    if ((u32) arg1 >= -0x10U) {
        var_r30 = fn_8017C434(arg0->f_010 + 0x90);
    } else {
        var_r30 = fn_8017C434(arg0->f_008 + 0x90);
    }
    if ((u32) var_r30 == 0U) {
        var_r30 = (s32) arg0->pad_014;
    }
    if (((CUnit *)(var_r30))->v7() == 0U) {
        M2C_FIELD(var_r30, s16 *, 0x20) = (s16) (M2C_FIELD(var_r30, s16 *, 0x20) + 1);
        return (void *) var_r30;
    }
    if ((u32) arg1 >= -0x10U) {
        sp40 = lbl_80295B6C;
        sp44 = -1;
        sp4C = 0;
        sp4E = 0;
        sp58 = -1;
        sp5C = 0;
        sp60 = 0;
        sp40 = lbl_80295C34;
        sp64 = 0;
        sp68 = 0;
        sp6C = 0;
        temp_r3 = fn_8017F250(arg0->f_010, arg1, (s32) &sp40, 0, -1);
        temp_r30_2 = temp_r3;
        sp40 = lbl_80295C34;
        sp40 = lbl_80295B6C;
        fn_8017D11C(temp_r3, (s32) lbl_80295B6C, (s32) lbl_80295C34);
        ((CUnit *)(temp_r30_2))->v1(arg1);
        M2C_FIELD(temp_r30_2, s16 *, 0x20) = (s16) (M2C_FIELD(temp_r30_2, s16 *, 0x20) + 1);
        return (void *) temp_r30_2;
    }
    temp_r3_2 = arg0->f_008;
    if ((u32) M2C_FIELD(temp_r3_2, u32 *, 0x88) >= (u32) M2C_FIELD(temp_r3_2, u32 *, 0x84)) {
        return NULL;
    }
    sp8 = lbl_80295B6C;
    spC = -1;
    sp14 = 0;
    sp16 = 0;
    sp20 = -1;
    sp24 = 0;
    sp28 = 0;
    sp8 = lbl_80295C34;
    sp2C = 0;
    sp30 = 0;
    sp34 = 0;
    temp_r3_3 = fn_8017F250(temp_r3_2, arg1, (s32) &sp8, 0, -1);
    temp_r30 = temp_r3_3;
    sp8 = lbl_80295C34;
    sp8 = lbl_80295B6C;
    fn_8017D11C(temp_r3_3, (s32) lbl_80295B6C, (s32) lbl_80295C34);
    ((CUnit *)(temp_r30))->v1(arg1);
    M2C_FIELD(temp_r30, s16 *, 0x20) = (s16) (M2C_FIELD(temp_r30, s16 *, 0x20) + 1);
    return (void *) temp_r30;
}
