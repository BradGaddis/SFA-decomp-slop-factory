#include "types.h"





#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801EF850(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

class CUnit {
public:
    virtual void v0();
    virtual void v1();
    virtual u32 v2(u8 *, s32);
};
typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
    f32 f0C;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
} CObj;

typedef struct S_fn_8_50D10_0 {
    u8 * f_000;
    u8 * f_004;
    f32 f_008;
    f32 f_00C;
    u8 * f_010;
    f32 f_014;
    f32 f_018;
    f32 f_01C;
    u8 pad_020[0x9C];
    f32 f_0BC;
    f32 f_0C0;
    f32 f_0C4;
    f32 f_0C8;
    f32 f_0CC;
    f32 f_0D0;
    f32 f_0D4;
    f32 f_0D8;
    f32 f_0DC;
    f32 f_0E0;
    f32 f_0E4;
    f32 f_0E8;
    f32 f_0EC;
    f32 f_0F0;
    s32 f_0F4;
    u8 * f_0F8;
} S_fn_8_50D10_0;
typedef struct S_fn_8_50D10_1 {
    u8 pad_000[0x4];
    s32 f_004;
} S_fn_8_50D10_1;
extern "C" void * fn_8_4E378(s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern "C" void * fn_8_4E694(s32, s32);
extern "C" u8 lbl_8_data_2AEC[];
extern "C" u8 lbl_8_data_2B00[];

extern "C" void fn_8_50D10(S_fn_8_50D10_0 *arg0, S_fn_8_50D10_1 *arg1, s32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    f32 sp3C;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f2_7;
    f32 temp_f2_8;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;
    s32 var_r29;
    u32 temp_r3_2;
    u8 *temp_r3;
    u8 *temp_r3_5;
    void *temp_r31;
    void *temp_r3_3;
    void *temp_r3_4;

    *((s32 *) &var_r29) = arg2;
    if ((u8 *) arg0->f_0F8 != NULL) {
        temp_r3 = arg0->f_010;
        temp_r3_2 = fn_801EF850(((CUnit *)(temp_r3))->v2(temp_r3, arg1->f_004), 8U, (u32) lbl_8_data_2B00, (u32) lbl_8_data_2AEC, 0U);
        if (temp_r3_2 != 0) {
            temp_r31 = M2C_FIELD(temp_r3_2, void **, 0xC);
            if ((u32) var_r29 == 0U) {
                var_r29 = (s32) arg1;
            }
            temp_r3_3 = fn_8_4E694((s32) arg0, var_r29);
            temp_f2 = arg0->f_0C0;
            temp_f0 = M2C_FIELD(temp_r3_3, f32 *, 0x14);
            temp_f5 = arg0->f_0C8;
            temp_f3 = M2C_FIELD(temp_r3_3, f32 *, 8);
            temp_f4 = M2C_FIELD(temp_r3_3, f32 *, 0xC);
            temp_f8 = arg0->f_0BC;
            temp_f7 = temp_f2 * temp_f3;
            temp_f12 = M2C_FIELD(temp_r3_3, f32 *, 0x10);
            temp_f11 = arg0->f_0C4;
            temp_f6 = temp_f2 * temp_f4;
            temp_f9 = M2C_FIELD(temp_r3_3, f32 *, 0);
            temp_f3_2 = temp_f5 * temp_f3;
            temp_f10 = M2C_FIELD(temp_r3_3, f32 *, 4);
            temp_f2_2 = temp_f5 * temp_f4;
            temp_f4_2 = (temp_f8 * temp_f12) + (temp_f2 * temp_f0);
            temp_f5_2 = arg0->f_0CC;
            temp_f1 = arg0->f_0D0;
            temp_f31 = (temp_f8 * temp_f9) + temp_f7;
            temp_f30 = (temp_f8 * temp_f10) + temp_f6;
            temp_f28 = (temp_f11 * temp_f9) + temp_f3_2;
            temp_f27 = (temp_f11 * temp_f10) + temp_f2_2;
            temp_f26 = temp_f1 + ((temp_f11 * temp_f12) + (temp_f5 * temp_f0));
            temp_r3_4 = fn_8_4E378((s32) arg0, var_r29, temp_f1, temp_f2_2, temp_f3_2, temp_f4_2, temp_f5_2, temp_f6, temp_f7, temp_f8);
            temp_f2_3 = ((CObj *)(temp_r3_4))->f00;
            sp8 = arg0->f_0D4 * temp_f2_3;
            sp18 = (arg0->f_0E4 * temp_f2_3) + ((CObj *)(temp_r3_4))->f10;
            temp_f2_4 = ((CObj *)(temp_r3_4))->f04;
            spC = arg0->f_0D8 * temp_f2_4;
            sp1C = (arg0->f_0E8 * temp_f2_4) + ((CObj *)(temp_r3_4))->f14;
            temp_f2_5 = ((CObj *)(temp_r3_4))->f08;
            sp10 = arg0->f_0DC * temp_f2_5;
            sp20 = (arg0->f_0EC * temp_f2_5) + ((CObj *)(temp_r3_4))->f18;
            temp_f2_6 = ((CObj *)(temp_r3_4))->f0C;
            sp14 = arg0->f_0E0 * temp_f2_6;
            sp24 = (arg0->f_0F0 * temp_f2_6) + ((CObj *)(temp_r3_4))->f1C;
            temp_f0_2 = M2C_FIELD(temp_r31, f32 *, 0x18);
            temp_f2_7 = M2C_FIELD(temp_r31, f32 *, 0x10);
            sp28 = (temp_f31 * temp_f2_7) + (temp_f30 * temp_f0_2);
            temp_f0_3 = M2C_FIELD(temp_r31, f32 *, 0x1C);
            temp_f4_3 = M2C_FIELD(temp_r31, f32 *, 0x14);
            sp2C = (temp_f31 * temp_f4_3) + (temp_f30 * temp_f0_3);
            temp_f0_4 = M2C_FIELD(temp_r31, f32 *, 0x24);
            temp_f4_4 = M2C_FIELD(temp_r31, f32 *, 0x20);
            temp_f3_3 = temp_f30 * temp_f0_4;
            sp30 = (temp_f28 * temp_f2_7) + (temp_f27 * temp_f0_2);
            temp_f2_8 = (temp_f31 * temp_f4_4) + temp_f3_3;
            sp34 = (temp_f28 * temp_f4_3) + (temp_f27 * temp_f0_3);
            temp_f1_2 = temp_f5_2 + temp_f4_2 + temp_f2_8;
            *((s32 *) &sp38) = temp_f1_2;
            sp3C = temp_f26 + ((temp_f28 * temp_f4_4) + (temp_f27 * temp_f0_4));
            temp_r3_5 = arg0->f_0F8;
            M2C_FIELD(M2C_FIELD(temp_r3_5, void **, 4), M2C_UNK (**)(u8 *, s32, u32, f32 *, f32 *, f32, f32, f32, f32), 0x24)(temp_r3_5, arg0->f_0F4, temp_r3_2, &sp28, &sp8, temp_f1_2, temp_f2_8, temp_f3_3, temp_f4_4);
        }
    }
}
