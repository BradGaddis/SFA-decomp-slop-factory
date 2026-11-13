#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

class CUnit {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void * v6(s32);
};
typedef struct {
    void * f00;
    u8 pad_04[0x8];
    u32 f0C;
    u8 pad_10[0xC];
    u32 f1C;
    u32 f20;
    u8 pad_24[0xC];
    u32 f30;
    u32 f34;
} CObj;

M2C_UNK fn_8_26A4(M2C_UNK);                         /* extern */
extern "C" M2C_UNK fn_8_2B18(void *, M2C_UNK, M2C_UNK, M2C_UNK);
__declspec(section ".data") extern M2C_UNK lbl_8_data_A30;

extern "C" void fn_8_3CB0(void *arg0, void const *arg1) {
    u16 s0;
    s32 *var_r29;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r30;
    s32 temp_r30_2;
    u8 var_r30;
    void **temp_r3;

    if ((s32) ((CObj *)(arg0))->f20 == -1) {
        ((CObj *)(arg0))->f20 = (s32) ((CObj *)(arg0))->f1C;
    }
    temp_r0 = ((CObj *)(arg0))->f20;
    var_r30 = 0;
    if (temp_r0 == -1) {
        var_r30 = 1;
    } else {
        temp_r3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0), void ***, 0xD0);
        temp_r0_3 = (s32) ((CUnit *)(temp_r3))->v6(M2C_FIELD(M2C_FIELD(arg0, s32 *, 0xC) + (temp_r0 * 0x24), M2C_UNK *, 0));
        if (((u32) temp_r0_3 == 0U) || ((s32) M2C_FIELD(temp_r0_3, s32 *, 0x1C) & 0xC)) {
            var_r30 = 1;
        }
    }
    if (var_r30 != 0) {
        ((CObj *)(arg0))->f20 = -1;
        return;
    }
    temp_r0_2 = M2C_FIELD(arg1, s32 *, 4);
    if (temp_r0_2 == 0) {
        return;
    }
    temp_r30 = M2C_FIELD(((u8 *)&lbl_8_data_A30 + (temp_r0_2 * 4)), s32 *, -4) * 8;
    var_r29 = (int *) (((CObj *)(arg0))->f0C + ((((CObj *)(arg0))->f20 * 0x24) + temp_r30 + 4));
    if ((s32) M2C_FIELD(var_r29, s32 *, 4) != -1) {
        temp_r3 = (void **) (((CObj *)(arg0))->f00);
        fn_8_2B18( (void *)(M2C_UNK)(temp_r3) , M2C_FIELD(var_r29, s32 *, 4), M2C_FIELD(temp_r3, s32 *, 0xE4), 0);
    }
    for (;;) {
        temp_r0_3 = M2C_FIELD(var_r29, s32 *, 0);
        if (temp_r0_3 == -1) {
            temp_r3 = (void **) (((CObj *)(arg0))->f00);
            fn_8_2B18( (void *)(M2C_UNK)(temp_r3) , (M2C_UNK)(((CObj *)(arg0))->f34) , M2C_FIELD(temp_r3, s32 *, 0xE4), 0);
            return;
        }
        temp_r3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0), void ***, 0xD0);
        temp_r0_3 = (s32) ((CUnit *)(temp_r3))->v6(M2C_FIELD(M2C_FIELD(arg0, s32 *, 0xC) + (temp_r0_3 * 0x24), M2C_UNK *, 0));
        if (((u32) temp_r0_3 == 0U) || ((temp_r0_4 = (s32) M2C_FIELD(temp_r0_3, s32 *, 0x1C)) == 8)) {
            var_r29 = (int *) (((CObj *)(arg0))->f0C + ((M2C_FIELD(var_r29, s32 *, 0) * 0x24) + temp_r30 + 4));
            continue;
        }
        if (temp_r0_4 == 4) {
            temp_r3 = (void **) (((CObj *)(arg0))->f00);
            fn_8_2B18( (void *)(M2C_UNK)(temp_r3) , (M2C_UNK)(((CObj *)(arg0))->f30) , M2C_FIELD(temp_r3, s32 *, 0xE4), 0);
            return;
        }
        temp_r3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0), void ***, 0xD0);
        temp_r30_2 = M2C_FIELD(var_r29, s32 *, 0);
        if ((u32) ((CUnit *)(temp_r3))->v6(M2C_FIELD(M2C_FIELD(arg0, s32 *, 0xC) + (M2C_FIELD(arg0, s32 *, 0x20) * 0x24), M2C_UNK *, 0)) != 0U) {
            fn_8_26A4(0x800);
        }
        temp_r3 = M2C_FIELD(M2C_FIELD(arg0, void **, 0), void ***, 0xD0);
        if ((u32) ((CUnit *)(temp_r3))->v6(M2C_FIELD(M2C_FIELD(arg0, s32 *, 0xC) + (temp_r30_2 * 0x24), M2C_UNK *, 0)) != 0U) {
            fn_8_26A4(0x400);
        }
        ((CObj *)(arg0))->f20 = temp_r30_2;
        if ((u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0), u8 *, 0xFC) != 0) {
            ((CObj *)(arg0))->f1C = (s32) ((CObj *)(arg0))->f20;
        }
        return;
    }
}
