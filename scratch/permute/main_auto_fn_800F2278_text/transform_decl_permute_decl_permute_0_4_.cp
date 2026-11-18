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

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8003E944(M2C_UNK);
extern "C" M2C_UNK fn_800D22B4(void *, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800D37E8();
extern "C" M2C_UNK fn_800D38E4(void *);

class CUnit {
public:
    virtual void v0();
    virtual void * v1();
};
typedef struct {
    u8 pad_00[0x4];
    void * f04;
    u8 pad_08[0x8];
    f32 f18;
    f32 f10;
    f32 f14;
    u32 f1C;
    u8 pad_20[0x4];
    u32 f24;
} CObj;

__declspec(section ".data") extern M2C_UNK lbl_802BD0A0;
__declspec(section ".data") extern M2C_UNK lbl_802D28CC;
__declspec(section ".data") extern M2C_UNK lbl_802D3D40;
extern "C" f32 lbl_8038566C;
extern "C" f32 lbl_803861BC;
extern "C" const f32 lbl_803899B0;
extern "C" const f32 lbl_803899B4;

extern "C" u32 fn_800F2278(u32 arg0) {
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 var_r31;
    s32 var_r6;
    u32 var_r5;
    u8 temp_r0;
    u8 temp_r3;
    u8 var_r29;
    void *temp_r5;
    void *temp_r5_2;
    void *var_r3;

    if (fn_800D38E4((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)(((CObj *)(arg0))->f04)))))))))) == 0U) {
        goto block_2;
    }
    ((CObj *)(arg0))->f10 = (f32) lbl_803899B4;
block_2:
    var_r3 = ((CUnit *)(arg0))->v1();
    if (var_r3 == NULL) {
        goto block_28;
    }
    var_r31 = 0;
    goto loop_5;
block_4:
    var_r31 += 1;
loop_5:
    if (var_r31 >= 5) {
        goto block_7;
    }
    if (!(M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 0x4C) & (1 << var_r31))) {
        goto block_4;
    }
block_7:
    temp_r3 = fn_800D37E8();
    if (temp_r3 == 0) {
        goto block_10;
    }
    ((CObj *)(arg0))->f1C = (u32) (var_r31 != 0);
    if ((u32) ((CObj *)(arg0))->f1C == 0) {
        goto block_24;
    }
    return (u32) temp_r3;
block_10:
    var_r29 = 0;
    var_r3 = (void *) (fn_8003E944(var_r31));
    if (var_r3 == NULL) {
        goto block_12;
    }
    var_r3 = (void *) (fn_8003E944(var_r31));
    if (M2C_FIELD(var_r3, u16 *, 6) & 1) {
        goto block_13;
    }
block_12:
    var_r29 = 1;
block_13:
    ((CObj *)(arg0))->f1C = (u32) var_r29;
    if ((u32) ((CObj *)(arg0))->f1C != 0) {
        goto block_28;
    }
    temp_r4 = ((CObj *)(arg0))->f24;
    if (temp_r4 == 2) {
        goto block_17;
    }
    if (lbl_803899B0 != lbl_803861BC) {
        goto block_24;
    }
    goto block_18;
block_17:
block_18:
    temp_r0 = (*((u8 *)&lbl_802BD0A0 + (var_r31 * 2)) & 0x800) == 0;
    if (temp_r4 != 0) {
        goto block_21;
    }
    if (temp_r0 != 0) {
        goto block_21;
    }
    temp_r5 = (u8 *)&lbl_802D3D40 + (var_r31 * 8);
    temp_r4_2 = M2C_FIELD(temp_r5, s32 *, 0);
    sp10 = temp_r4_2;
    sp14 = M2C_FIELD(temp_r5, s32 *, 4);
    fn_800D22B4((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)(&sp10))))))))),temp_r4_2,(s32) temp_r5);
    ((CObj *)(arg0))->f24 = 1;
    goto block_24;
block_21:
    if (temp_r4 != 1) {
        goto block_24;
    }
    if (temp_r0 == 0) {
        goto block_24;
    }
    temp_r5_2 = (u8 *)&lbl_802D3D40 + (var_r31 * 8);
    temp_r4_3 = M2C_FIELD(temp_r5_2, s32 *, 0);
    sp8 = temp_r4_3;
    spC = M2C_FIELD(temp_r5_2, s32 *, 4);
    fn_800D22B4((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)(&sp8))))))))),temp_r4_3,(s32) temp_r5_2);
    ((CObj *)(arg0))->f24 = 0;
block_24:
    *((s32 *) &var_r5) = arg0;
    var_r6 = 0;
    goto loop_26;
block_25:
    var_r6 += 1;
    M2C_FIELD(var_r5, f32 *, 0x34) = (f32) (M2C_FIELD(var_r5, f32 *, 0x34) + M2C_FIELD(&lbl_802D28CC, f32 *, 0));
    M2C_FIELD(var_r5, f32 *, 0x38) = (f32) (M2C_FIELD(var_r5, f32 *, 0x38) + M2C_FIELD(&lbl_802D28CC, f32 *, 4));
    M2C_FIELD(var_r5, f32 *, 0x3C) = (f32) (M2C_FIELD(var_r5, f32 *, 0x3C) + M2C_FIELD(&lbl_802D28CC, f32 *, 8));
    var_r5 += 0x10;
loop_26:
    var_r3 = (void *) (var_r6 ^ 0x80000000);
    if ((f32) var_r6 < ((CObj *)(arg0))->f14) {
        goto block_25;
    }
    ((CObj *)(arg0))->f18 = (f32) lbl_8038566C;
block_28:
    return (u32) var_r3;
}
