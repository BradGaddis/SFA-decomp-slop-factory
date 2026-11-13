#include "types.h"




#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

class CUnit {
public:
    virtual void v0();
    virtual M2C_UNK v1(u32);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual u32 v7();
};

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8017C434(void *);
extern "C" M2C_UNK fn_8017D11C(M2C_UNK);
extern "C" M2C_UNK fn_8017F250(M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_80295B6C;
__declspec(section ".data") extern M2C_UNK lbl_80295C34;

extern "C" u32 fn_8017D924(u32 arg0, u32 arg1) {
    s32 sp6C;
    u32 temp_r3;
    s32 sp64;
    s16 sp60;
    s32 sp5C;
    s32 sp58;
    s16 sp4E;
    s16 sp4C;
    s32 sp44;
    M2C_UNK *sp40;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s16 sp28;
    s32 sp24;
    s32 sp20;
    s16 sp16;
    s16 sp14;
    s32 spC;
    M2C_UNK *sp8;
    u32 temp_r30;
    u32 temp_r30_2;
    s32 sp68;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_5;
    void *temp_r3_4;
    u32 phi_r30;
    void *phi_r30_2;

    if (arg1 >= -0x10U) {
        temp_r3 = fn_8017C434((void *)((void *)(M2C_UNK)(M2C_FIELD(arg0, u32 *, 0x10) + 0x90)));
        phi_r30 = temp_r3;
        phi_r30_2 = (void *) temp_r3;
    } else {
        temp_r3_2 = fn_8017C434((void *)(M2C_FIELD(arg0, u8 **, 8) + 0x90));
        phi_r30 = temp_r3_2;
        phi_r30_2 = (void *) temp_r3_2;
    }
    if (!phi_r30) {
        phi_r30_2 = (void *) (arg0 + 0x14);
    }
    if (((CUnit *)(phi_r30_2))->v7() == 0U) {
        M2C_FIELD(phi_r30_2, s16 *, 0x20) = (s16) (M2C_FIELD(phi_r30_2, s16 *, 0x20) + 1);
        return (u32) phi_r30_2;
    }
    if (arg1 >= -0x10U) {
        sp40 = &lbl_80295B6C;
        sp44 = -1;
        sp4C = 0;
        sp4E = 0;
        sp58 = -1;
        sp5C = 0;
        sp60 = 0;
        sp40 = &lbl_80295C34;
        sp64 = 0;
        sp68 = 0;
        sp6C = 0;
        temp_r3_3 = fn_8017F250(M2C_FIELD(arg0, u32 *, 0x10));
        temp_r30_2 = temp_r3_3;
        sp40 = &lbl_80295C34;
        sp40 = &lbl_80295B6C;
        fn_8017D11C((s32) temp_r3_3);
        ((CUnit *)(temp_r30_2))->v1(arg1);
        M2C_FIELD(temp_r30_2, s16 *, 0x20) = (s16) (M2C_FIELD(temp_r30_2, s16 *, 0x20) + 1);
        return temp_r30_2;
    }
    temp_r3_4 = M2C_FIELD(arg0, void **, 8);
    if ((u32) M2C_FIELD(temp_r3_4, u32 *, 0x88) >= (u32) M2C_FIELD(temp_r3_4, u32 *, 0x84)) {
        return 0U;
    }
    sp8 = &lbl_80295B6C;
    spC = -1;
    sp14 = 0;
    sp16 = 0;
    sp20 = -1;
    sp24 = 0;
    sp28 = 0;
    sp8 = &lbl_80295C34;
    sp2C = 0;
    sp30 = 0;
    sp34 = 0;
    temp_r3_5 = fn_8017F250((u32) temp_r3_4);
    temp_r30 = temp_r3_5;
    sp8 = &lbl_80295C34;
    sp8 = &lbl_80295B6C;
    fn_8017D11C((s32) temp_r3_5);
    ((CUnit *)(temp_r30))->v1(arg1);
    M2C_FIELD(temp_r30, s16 *, 0x20) = (s16) (M2C_FIELD(temp_r30, s16 *, 0x20) + 1);
    return temp_r30;
}
