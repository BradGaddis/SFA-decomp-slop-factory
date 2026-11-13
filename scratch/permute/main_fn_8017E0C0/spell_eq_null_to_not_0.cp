#include "types.h"






#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct {
    u8 pad_00[0x8];
    u32 f08;
    u32 f0C;
    u32 f10;
} CObj;

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8017C340(M2C_UNK);
extern "C" M2C_UNK fn_8017C434(M2C_UNK);
extern "C" M2C_UNK fn_8017DE44(M2C_UNK, M2C_UNK);

class CUnit {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual u32 v5(s32);
    virtual void v6();
    virtual u32 v7();
};

extern "C" u32 fn_8017E0C0(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_r3;
    s32 var_r30;
    s32 var_r3_2;
    u32 var_r31;
    u32 var_r3;

    if (arg1 >= -0x10U) {
        var_r31 = fn_8017C434(((CObj *)(arg0))->f10 + 0x90);
    } else {
        var_r31 = fn_8017C434(((CObj *)(arg0))->f08 + 0x90);
    }
    if (!var_r31) {
        var_r31 = arg0 + 0x14;
    }
    var_r3 = ((CUnit *)(var_r31))->v7();
    if (var_r3 == 0) {
        var_r3_2 = fn_8017C340(((CObj *)(arg0))->f0C + 0x70);
        if ((u32) var_r3_2 == 0U) {
            var_r3_2 = arg0 + 0x4C;
        }
        var_r30 = var_r3_2;
        if (((CUnit *)(var_r3_2))->v7() != 0U) {
            temp_r3 = fn_8017DE44(arg0, arg1);
            var_r30 = temp_r3;
            M2C_FIELD(var_r30, s16 *, 0x20) = (s16) (M2C_FIELD(temp_r3, s16 *, 0x20) - 1);
            if ((s16) M2C_FIELD(var_r30, s16 *, 0x20) < 0) {
                M2C_FIELD(var_r30, s16 *, 0x20) = 0;
            }
        }
        var_r3 = ((CUnit *)(var_r31))->v5(var_r30);
    }
    return var_r3;
}
