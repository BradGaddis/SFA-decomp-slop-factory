#pragma ppc_unroll_factor_limit 1
#include "types.h"





#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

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
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual u32 * v40();
};

extern "C" s32 fn_8_2BB0(M2C_UNK, M2C_UNK, M2C_UNK);                   /* extern */
extern "C" M2C_UNK fn_8_39BB0(void *, M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
void *fn_8_3AFC0(void *, void **);                  /* extern */
extern "C" M2C_UNK fn_8_3B644(void *, M2C_UNK, void *);      /* extern */
extern "C" M2C_UNK fn_8_420C0(void *, void *, void *);       /* extern */
extern "C" M2C_UNK fn_8_42660(void *);                         /* extern */

extern "C" void fn_8_31014(u8 *arg0, void *arg1) {
    s32 sp3C;
    void *sp38;
    s32 sp34;
    u8 *sp30;
    M2C_UNK sp24;
    u8 sp20;
    s32 sp1C;
    s32 sp14;
    u8 sp10;
    s32 spC;
    M2C_UNK sp8;
    s32 temp_r3;
    s32 temp_r6;
    u32 *var_r30;
    u32 temp_r31;
    void *temp_r31_2;

    u8 *sp18;
    M2C_FIELD(arg0, void **, 0x28) = arg1;
    fn_8_42660((void *)((void *)((void *)(M2C_UNK)(arg0 + 0x18))));
    var_r30 = ((CUnit *)(arg0))->v40();
    goto loop_4;
block_1:
    sp30 = (unsigned char *) (arg1);
    sp38 = (void *) 0;
    sp3C = 0;
    temp_r3 = fn_8_2BB0(M2C_FIELD(arg1, s32 *, 4), 7, temp_r31);
    sp34 = temp_r3;
    if (temp_r3 != -1) {
        goto block_3;
    }
    fn_8_3B644((void *)((void *)(&sp24)),temp_r31,(void *)((void *)(&sp8)));
    temp_r31_2 = sp30 + 8;
    fn_8_420C0((void *)((void *)(&sp14)),(void *)((void *)((void *)(M2C_UNK)(temp_r31_2))),(void *)((void *)(&sp24)));
    temp_r6 = sp14 + 0xC;
    *((s32 *) &spC) = sp14;
    sp10 = (unsigned char) (sp18);
    sp1C = sp14;
    sp20 = (unsigned char) (sp18);
    sp38 = temp_r31_2;
    sp3C = temp_r6;
    fn_8_39BB0((void *)((void *)(&sp24)),-1,sp14,temp_r6);
block_3:
    M2C_FIELD(fn_8_3AFC0(arg0 + 0x18,(void **)(&sp30)), u32 **, 0x10) = var_r30;
    var_r30 += 0x10;
loop_4:
    if (var_r30 == NULL) {
        goto block_6;
    }
    temp_r31 = *var_r30;
    if (temp_r31 != 0U) {
        goto block_1;
    }
block_6:
    return;
}
