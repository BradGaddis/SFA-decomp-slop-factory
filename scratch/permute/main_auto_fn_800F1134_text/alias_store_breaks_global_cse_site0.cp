#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800D3CE8(void *, M2C_UNK);

class CUnit {
public:
    virtual void v0();
    virtual u32 v1();
};
typedef struct {
    u8 pad_00[0x4];
    void * f04;
    u8 pad_08[0x8];
    f32 f10;
    u32 f14;
    f32 f18;
    f32 f1C;
} CObj;

extern "C" f32 lbl_803861BC;
extern "C" const f32 lbl_80389948;
extern "C" const f32 lbl_8038994C;

extern "C" u32 fn_800F1134(u32 arg0) {
    f32 temp_f31;
    s32 var_r4;
    u32 var_r3;

    *((s32 *) &temp_f31) = lbl_803861BC;
    ((CObj *)(arg0))->f10 = (f32) (((CObj *)(arg0))->f10 + temp_f31);
    fn_800D3CE8(((CObj *)(arg0))->f04, M2C_ERROR(/* Read from unset register $r4 */));
    var_r3 = ((CUnit *)(arg0))->v1();
    if (var_r3 == 0) {
        goto block_10;
    }
    ((CObj *)(arg0))->f18 = (f32) ((((CObj *)(arg0))->f1C * temp_f31) + ((CObj *)(arg0))->f18);
    goto loop_3;
block_2:
    ((CObj *)(arg0))->f18 = (f32) (((CObj *)(arg0))->f18 - lbl_80389948);
loop_3:
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (((CObj *)(arg0))->f18 == lbl_80389948) {
        goto block_2;
    }
    var_r3 = arg0;
    var_r4 = 0;
    goto loop_9;
block_5:
    M2C_FIELD(var_r3, f32 *, 0x30) = (f32) ((M2C_FIELD(var_r3, f32 *, 0x34) * temp_f31) + M2C_FIELD(var_r3, f32 *, 0x30));
    goto loop_7;
block_6:
    M2C_FIELD(var_r3, f32 *, 0x30) = (f32) (M2C_FIELD(var_r3, f32 *, 0x30) - lbl_8038994C);
loop_7:
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(var_r3, f32 *, 0x30) == lbl_8038994C) {
        goto block_6;
    }
    var_r3 += 0x14;
    var_r4 += 1;
loop_9:
    if (var_r4 < (s32) ((CObj *)(arg0))->f14) {
        goto block_5;
    }
block_10:
    return var_r3;
}
