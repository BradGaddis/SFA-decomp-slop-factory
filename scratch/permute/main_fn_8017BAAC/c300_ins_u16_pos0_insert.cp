#include "types.h"




#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8017C434(M2C_UNK);

class CUnit {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual u32 v7();
};
typedef struct {
    u8 pad_00[0x8];
    u32 f08;
    u8 pad_0C[0x4];
    u32 f10;
} CObj;

extern "C" s32 lbl_80386AA0;
extern "C" void *lbl_80386AA4;

extern "C" void fn_8017BAAC(u32 arg0, u32 arg1, u32 arg2) {
    u16 s0;
    u32 var_r31;
    u32 var_r3;
    u8 *temp_r30;
    void *temp_r3;

    *((s32 *) &var_r3) = arg0;
    if (var_r3 < 0x10000000U) {
        var_r3 += lbl_80386AA0;
    }
    temp_r30 = (unsigned char *) (lbl_80386AA4);
    if (var_r3 >= -0x10U) {
        var_r31 = fn_8017C434( (M2C_UNK)(((CObj *)(temp_r30))->f10 + 0x90) );
    } else {
        var_r31 = fn_8017C434( (M2C_UNK)(((CObj *)(temp_r30))->f08 + 0x90) );
    }
    if (var_r31 == 0) {
        var_r31 = (u32) (temp_r30 + 0x14);
    }
    if (((CUnit *)(var_r31))->v7() != 0U) {
        if (arg1 != 0) {
            M2C_FIELD(arg1, M2C_UNK *, 0) = 0;
        }
        if (arg2 != 0) {
            M2C_FIELD(arg2, M2C_UNK *, 0) = 0;
        }
    } else {
        if (arg1 != 0) {
            M2C_FIELD(arg1, M2C_UNK *, 0) = (s32) M2C_FIELD(var_r31, u8 ***, 0x1C);
        }
        if (arg2 != 0) {
            temp_r3 = M2C_FIELD(var_r31, void **, 0x24);
            if (((CUnit *)(temp_r3))->v7() == 0U) {
                M2C_FIELD(arg2, M2C_UNK *, 0) = (s32) M2C_FIELD(M2C_FIELD(var_r31, void **, 0x24), s32 *, 0x1C);
            }
        }
    }
}
