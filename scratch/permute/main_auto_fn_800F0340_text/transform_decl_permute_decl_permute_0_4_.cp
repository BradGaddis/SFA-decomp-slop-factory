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

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct {
    u8 pad_00[0x4];
    void * f04;
    u8 f0A;
    u8 f08;
    u8 f09;
    u8 f0B;
    u8 pad_0C[0x4];
    f32 f10;
    s32 f14;
    f32 f18;
    f32 f1C;
    u8 pad_20[0x194];
    u32 f1B4;
    u32 f1B8;
    u32 f1BC;
    u32 f1C0;
    f32 f1C4;
    f32 f1C8;
    f32 f1CC;
    f32 f1D0;
    f32 f1D4;
    f32 f1D8;
    f32 f1DC;
    f32 f1E0;
    f32 f1E4;
    f32 f1E8;
    f32 f1EC;
    f32 f1F0;
} CObj;

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800D1780(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800D1FE0(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800D235C(M2C_UNK);
extern "C" M2C_UNK fn_800D23DC(M2C_UNK);
extern "C" M2C_UNK fn_800D38E4(M2C_UNK);
extern "C" M2C_UNK fn_800D3CE8(M2C_UNK, M2C_UNK);

class CUnit {
public:
    virtual void v0();
    virtual u32 v1(u32);
};

__declspec(section ".data") extern M2C_UNK lbl_802A3050;
extern "C" u8 lbl_803854E8;
extern "C" f32 lbl_80385644;
extern "C" f32 lbl_80385648;
extern "C" f32 lbl_803861BC;
extern "C" const f32 lbl_80389940;
extern "C" const f32 lbl_80389944;
extern "C" f32 lbl_80389948;
extern "C" f32 lbl_8038994C;
extern "C" const f32 lbl_80389954;
extern "C" const f32 lbl_80389968;
extern "C" const f32 lbl_8038996C;
extern "C" const f32 lbl_80389970;
extern "C" f32 lbl_80389974;
extern "C" f32 lbl_80389978;
extern "C" f32 lbl_8038997C;

extern "C" void fn_800F0340(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 sp48;
    f32 sp44;
    f32 sp40;
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f6;
    f32 var_f0;
    f32 var_f5;
    s32 temp_r30;
    s32 temp_r4;
    s32 var_r6;
    u32 var_r5;
    u8 *temp_r5;
    void *temp_r7;

    *((s32 *) &temp_f31) = lbl_803861BC;
    ((CObj *)(arg0))->f10 = (f32) (((CObj *)(arg0))->f10 + temp_f31);
    if (fn_800D38E4( (M2C_UNK)(((CObj *)(arg0))->f04) ) != 0U) {
        goto block_2;
    }
    if (!(((CObj *)(arg0))->f10 > lbl_80385648)) {
        goto block_3;
    }
block_2:
    ((CObj *)(arg0))->f10 = (f32) lbl_80389944;
block_3:
    if (((CUnit *)(arg0))->v1(arg0) == 0U) {
        goto block_22;
    }
    ((CObj *)(arg0))->f08 = 0xFF;
    ((CObj *)(arg0))->f09 = 0x32;
    ((CObj *)(arg0))->f0A = 0;
    ((CObj *)(arg0))->f0B = -1;
    temp_f1 = ((CObj *)(arg0))->f10;
    if ((temp_f1 > lbl_80385644) != 0) {
        goto block_6;
    }
    ((CObj *)(arg0))->f0B = -1;
    goto block_7;
block_6:
    ((CObj *)(arg0))->f0B = (s8) -((lbl_80389968 * ((temp_f1 - lbl_80385644) / (lbl_80385648 - lbl_80385644))) - lbl_80389968);
block_7:
    fn_800D3CE8( (M2C_UNK)(((CObj *)(arg0))->f04) , 0xFF);
    ((CObj *)(arg0))->f1C = (f32) -((((CObj *)(arg0))->f10 * (lbl_80389954 / lbl_80385648)) - lbl_80389954);
    ((CObj *)(arg0))->f18 = (f32) ((((CObj *)(arg0))->f1C * temp_f31) + ((CObj *)(arg0))->f18);
    goto loop_9;
block_8:
    ((CObj *)(arg0))->f18 = (f32) (((CObj *)(arg0))->f18 - lbl_80389948);
loop_9:
    if (((CObj *)(arg0))->f18 >= lbl_80389948) {
        goto block_8;
    }
    temp_f0 = ((CObj *)(arg0))->f10;
    if (!(temp_f0 > lbl_8038994C)) {
        goto block_19;
    }
    var_r5 = arg0;
    var_r6 = 0;
    temp_f3 = ((temp_f0 - lbl_8038994C) / (lbl_80385648 - lbl_8038994C)) * lbl_8038996C;
    goto loop_18;
block_12:
    temp_f4 = (f32) var_r6 / (f32) (temp_r4 - 1);
    if (!(temp_f4 > temp_f3)) {
        goto block_14;
    }
    var_f0 = lbl_8038994C;
    goto block_17;
block_14:
    temp_f0_2 = temp_f3 - lbl_80389970;
    if (!(temp_f4 > temp_f0_2)) {
        goto block_16;
    }
    var_f0 = (temp_f4 - temp_f0_2) / lbl_80389970;
    goto block_17;
block_16:
    var_f0 = lbl_80389940;
block_17:
    M2C_FIELD(var_r5, f32 *, 0x2C) = var_f0;
    var_r5 += 0x14;
    var_r6 += 1;
loop_18:
    temp_r4 = ((CObj *)(arg0))->f14;
    if ((var_r6 < temp_r4) != 0) {
        goto block_12;
    }
block_19:
    temp_r5 = (unsigned char *) (((CObj *)(arg0))->f04);
    temp_f6 = M2C_FIELD(temp_r5, f32 *, 0xE8);
    temp_r7 = temp_r5 + 0x6C + M2C_FIELD(M2C_FIELD(temp_r5, void **, 0x6C), u8 *, 8);
    sp40 = M2C_FIELD(temp_r7, f32 *, 0);
    ((CObj *)(arg0))->f1C4 = temp_f6;
    ((CObj *)(arg0))->f1C8 = (f32) lbl_80389940;
    ((CObj *)(arg0))->f1CC = (f32) lbl_80389940;
    ((CObj *)(arg0))->f1D0 = (f32) lbl_80389940;
    ((CObj *)(arg0))->f1D4 = temp_f6;
    ((CObj *)(arg0))->f1D8 = (f32) lbl_80389940;
    ((CObj *)(arg0))->f1DC = (f32) lbl_80389940;
    ((CObj *)(arg0))->f1E0 = (f32) lbl_80389940;
    sp44 = M2C_FIELD(temp_r7, f32 *, 4);
    ((CObj *)(arg0))->f1E4 = temp_f6;
    sp48 = M2C_FIELD(temp_r7, f32 *, 8);
    ((CObj *)(arg0))->f1E8 = sp40;
    ((CObj *)(arg0))->f1EC = sp44;
    ((CObj *)(arg0))->f1F0 = sp48;
    var_f5 = ((CObj *)(arg0))->f10;
    temp_r30 = (s32) (((f32) lbl_803854E8 / lbl_80389974) * (f32) M2C_FIELD(&lbl_802A3050, s16 *, 0x39E));
    if (!(var_f5 > lbl_80385644)) {
        goto block_21;
    }
    *((s32 *) &var_f5) = lbl_80385644;
block_21:
    sp38 = ((CObj *)(arg0))->f1BC;
    temp_f31_2 = (lbl_8038997C * (var_f5 / lbl_80385644)) + lbl_80389978;
    sp3C = ((CObj *)(arg0))->f1C0;
    fn_800D1780((u32) &sp38, 0xFFU, 0x8CU, 0x3CU, (u32) (u8) ((CObj *)(arg0))->f0B, -1U);
    sp30 = ((CObj *)(arg0))->f1B4;
    sp34 = ((CObj *)(arg0))->f1B8;
    fn_800D23DC( (M2C_UNK)(&sp30) );
    sp28 = ((CObj *)(arg0))->f1BC;
    sp2C = ((CObj *)(arg0))->f1C0;
    fn_800D23DC( (M2C_UNK)(&sp28) );
    sp20 = ((CObj *)(arg0))->f1B4;
    sp24 = ((CObj *)(arg0))->f1B8;
    fn_800D235C( (M2C_UNK)(&sp20) );
    sp18 = ((CObj *)(arg0))->f1BC;
    sp1C = ((CObj *)(arg0))->f1C0;
    fn_800D235C( (M2C_UNK)(&sp18) );
    sp10 = ((CObj *)(arg0))->f1B4;
    sp14 = ((CObj *)(arg0))->f1B8;
    fn_800D1FE0( (M2C_UNK)(&sp10) , temp_r30);
    sp8 = ((CObj *)(arg0))->f1BC;
    spC = ((CObj *)(arg0))->f1C0;
    fn_800D1FE0( (M2C_UNK)(&sp8) , temp_r30);
block_22:
    return;
}
