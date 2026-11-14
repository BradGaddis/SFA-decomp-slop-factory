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

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_800D6B68(f32);
extern "C" M2C_UNK fn_800D6C24();
extern "C" M2C_UNK fn_800D6CA0(M2C_UNK);
extern "C" M2C_UNK fn_800D6D7C(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800D6DB4();
extern "C" M2C_UNK fn_800D7904(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800D9D58(void *);
extern "C" M2C_UNK fn_800DEEF0(M2C_UNK);
extern "C" M2C_UNK fn_8018898C(M2C_UNK, M2C_UNK);

class CPtclManager {
public:
    virtual void v0();
    virtual void v1();
    virtual u32 v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
};

__declspec(section ".data") extern M2C_UNK lbl_802FA1F0;
__declspec(section ".data") extern M2C_UNK lbl_802FA2B0;
extern "C" s32 lbl_803861D0;
extern "C" void *lbl_803861D8;
extern "C" u32 lbl_803861DC;
extern "C" void *lbl_803861E0;
extern "C" M2C_UNK *lbl_803861E4;

extern "C" u32 fn_800D7B64(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u8 *temp_r5;
    u8 *temp_r5_2;
    u8 *temp_r5_4;
    u8 *temp_r5_5;
    M2C_UNK *var_r4;
    M2C_UNK *var_r4_3;
    M2C_UNK *var_r4_5;
    M2C_UNK *var_r4_7;
    u32 var_r3;
    u32 var_r4_2;
    u32 var_r4_4;
    u32 var_r4_6;
    u32 var_r4_8;
    u8 temp_r6;
    u8 temp_r6_2;
    u8 temp_r6_3;
    u8 temp_r6_4;
    void *temp_r4;
    void *temp_r5_3;
    void *var_r3_2;
    void *var_r3_3;

    var_r3 = arg0;
    if ((s32) M2C_FIELD(var_r3, s32 *, 0x28) <= 0) {
        goto block_72;
    }
    if (!(M2C_FIELD(var_r3, s32 *, 0x1C) & 0x20000)) {
        goto block_3;
    }
    return var_r3;
block_3:
    if (M2C_FIELD(var_r3, s16 *, 0x22) < 0) {
        goto block_38;
    }
    if (((CPtclManager *)(var_r3))->v2() == 0U) {
        goto block_6;
    }
    M2C_FIELD(&lbl_802FA1F0, f32 *, 0x2C) = (f32) (M2C_FIELD(&lbl_802FA1F0, f32 *, 0x2C) * M2C_FIELD(var_r3, f32 *, 0xC));
block_6:
    lbl_803861D0 = 0;
    M2C_FIELD(var_r3, M2C_UNK **, 0x30) = (M2C_UNK *) (var_r3 + 0x2C);
    M2C_FIELD(var_r3, u8 *, 0x34) = 0U;
    lbl_803861D8 = M2C_FIELD(var_r3, void **, 4);
    lbl_803861DC = var_r3;
    lbl_803861E0 = M2C_FIELD(var_r3, void **, 0x10);
    goto loop_19;
block_7:
    goto loop_14;
block_8:
    if (!(M2C_FIELD(temp_r5, u8 *, 5) & (1 << temp_r6))) {
        goto block_13;
    }
    var_r4 = M2C_FIELD(temp_r5, M2C_UNK **, 0);
    var_r3_2 = temp_r5 + ((M2C_FIELD(var_r3, u8 *, 0x35) * temp_r6) + 8);
    if (var_r4 == NULL) {
        goto block_11;
    }
    goto block_12;
block_11:
    var_r4 = (M2C_UNK *) 0;
block_12:
    lbl_803861E4 = var_r4;
    goto loop_36;
block_13:
    M2C_FIELD(var_r3, u8 *, 0x34) = (u8) (M2C_FIELD(var_r3, u8 *, 0x34) + 1);
loop_14:
    temp_r6 = M2C_FIELD(var_r3, u8 *, 0x34);
    if (temp_r6 < (u8) M2C_FIELD(temp_r5, u8 *, 4)) {
        goto block_8;
    }
    var_r4_2 = 0U;
    goto loop_17;
block_16:
    var_r4_2 += 1;
    M2C_FIELD(var_r3, M2C_UNK **, 0x30) = (M2C_UNK *) *M2C_FIELD(var_r3, M2C_UNK **, 0x30);
loop_17:
    if (var_r4_2 < (u8) M2C_FIELD(M2C_FIELD(var_r3, void **, 0x10), u8 *, 0x76)) {
        goto block_16;
    }
    M2C_FIELD(var_r3, u8 *, 0x34) = 0U;
loop_19:
    temp_r5 = (u8 *) (*M2C_FIELD(var_r3, M2C_UNK **, 0x30));
    if (temp_r5 != NULL) {
        goto block_7;
    }
    var_r3_2 = (void *) 0;
    goto loop_36;
block_21:
    fn_800D9D58((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)((void *)(M2C_UNK)(var_r3_2))))))))))));
    M2C_FIELD(var_r3, u8 *, 0x34) = (u8) (M2C_FIELD(var_r3, u8 *, 0x34) + 1);
    goto loop_34;
block_22:
    goto loop_29;
block_23:
    if (!(M2C_FIELD(temp_r5_2, u8 *, 5) & (1 << temp_r6_2))) {
        goto block_28;
    }
    var_r4_3 = M2C_FIELD(temp_r5_2, M2C_UNK **, 0);
    var_r3_2 = temp_r5_2 + ((M2C_FIELD(var_r3, u8 *, 0x35) * temp_r6_2) + 8);
    if (var_r4_3 == NULL) {
        goto block_26;
    }
    goto block_27;
block_26:
    var_r4_3 = (M2C_UNK *) 0;
block_27:
    lbl_803861E4 = var_r4_3;
    goto loop_36;
block_28:
    M2C_FIELD(var_r3, u8 *, 0x34) = (u8) (M2C_FIELD(var_r3, u8 *, 0x34) + 1);
loop_29:
    temp_r6_2 = M2C_FIELD(var_r3, u8 *, 0x34);
    if (temp_r6_2 < (u8) M2C_FIELD(temp_r5_2, u8 *, 4)) {
        goto block_23;
    }
    var_r4_4 = 0U;
    goto loop_32;
block_31:
    var_r4_4 += 1;
    M2C_FIELD(var_r3, M2C_UNK **, 0x30) = (M2C_UNK *) *M2C_FIELD(var_r3, M2C_UNK **, 0x30);
loop_32:
    if (var_r4_4 < (u8) M2C_FIELD(M2C_FIELD(var_r3, void **, 0x10), u8 *, 0x76)) {
        goto block_31;
    }
    M2C_FIELD(var_r3, u8 *, 0x34) = 0U;
loop_34:
    temp_r5_2 = (u8 *) (*M2C_FIELD(var_r3, M2C_UNK **, 0x30));
    if (temp_r5_2 != NULL) {
        goto block_22;
    }
    var_r3_2 = (void *) 0;
loop_36:
    if (var_r3_2 != NULL) {
        goto block_21;
    }
    return (u32) var_r3_2;
block_38:
    temp_r4 = M2C_FIELD(M2C_FIELD(var_r3, void **, 0x10), void **, 0x64);
    if ((s32) M2C_FIELD(temp_r4, s32 *, 0x2C) != 0) {
        goto block_71;
    }
    fn_800D6DB4();
    temp_r5_3 = M2C_FIELD(var_r3, void **, 0x10);
    fn_800D6D7C((s32) var_r3, M2C_FIELD(temp_r5_3, s32 *, 0xE8), (s32) M2C_FIELD(temp_r5_3, u16 *, 0xEC));
    fn_800D6CA0(var_r3);
    fn_800D6C24();
    fn_800D6CA0(var_r3);
    fn_8018898C((s32) &lbl_802FA2B0, 0);
    lbl_803861D0 = 0;
    M2C_FIELD(var_r3, M2C_UNK **, 0x30) = (M2C_UNK *) (var_r3 + 0x2C);
    M2C_FIELD(var_r3, u8 *, 0x34) = 0U;
    lbl_803861D8 = M2C_FIELD(var_r3, void **, 4);
    lbl_803861DC = var_r3;
    lbl_803861E0 = M2C_FIELD(var_r3, void **, 0x10);
    goto loop_52;
block_40:
    goto loop_47;
block_41:
    if (!(M2C_FIELD(temp_r5_4, u8 *, 5) & (1 << temp_r6_3))) {
        goto block_46;
    }
    var_r4_5 = M2C_FIELD(temp_r5_4, M2C_UNK **, 0);
    var_r3_3 = temp_r5_4 + ((M2C_FIELD(var_r3, u8 *, 0x35) * temp_r6_3) + 8);
    if (var_r4_5 == NULL) {
        goto block_44;
    }
    goto block_45;
block_44:
    var_r4_5 = (M2C_UNK *) 0;
block_45:
    lbl_803861E4 = var_r4_5;
    goto loop_69;
block_46:
    M2C_FIELD(var_r3, u8 *, 0x34) = (u8) (M2C_FIELD(var_r3, u8 *, 0x34) + 1);
loop_47:
    temp_r6_3 = M2C_FIELD(var_r3, u8 *, 0x34);
    if (temp_r6_3 < (u8) M2C_FIELD(temp_r5_4, u8 *, 4)) {
        goto block_41;
    }
    var_r4_6 = 0U;
    goto loop_50;
block_49:
    var_r4_6 += 1;
    M2C_FIELD(var_r3, M2C_UNK **, 0x30) = (M2C_UNK *) *M2C_FIELD(var_r3, M2C_UNK **, 0x30);
loop_50:
    if (var_r4_6 < (u8) M2C_FIELD(M2C_FIELD(var_r3, void **, 0x10), u8 *, 0x76)) {
        goto block_49;
    }
    M2C_FIELD(var_r3, u8 *, 0x34) = 0U;
loop_52:
    temp_r5_4 = (u8 *) (*M2C_FIELD(var_r3, M2C_UNK **, 0x30));
    if (temp_r5_4 != NULL) {
        goto block_40;
    }
    var_r3_3 = (void *) 0;
    goto loop_69;
block_54:
    fn_800DEEF0((u32) var_r3_3);
    M2C_FIELD(var_r3, u8 *, 0x34) = (u8) (M2C_FIELD(var_r3, u8 *, 0x34) + 1);
    goto loop_67;
block_55:
    goto loop_62;
block_56:
    if (!(M2C_FIELD(temp_r5_5, u8 *, 5) & (1 << temp_r6_4))) {
        goto block_61;
    }
    var_r4_7 = M2C_FIELD(temp_r5_5, M2C_UNK **, 0);
    var_r3_3 = temp_r5_5 + ((M2C_FIELD(var_r3, u8 *, 0x35) * temp_r6_4) + 8);
    if (var_r4_7 == NULL) {
        goto block_59;
    }
    goto block_60;
block_59:
    var_r4_7 = (M2C_UNK *) 0;
block_60:
    lbl_803861E4 = var_r4_7;
    goto loop_69;
block_61:
    M2C_FIELD(var_r3, u8 *, 0x34) = (u8) (M2C_FIELD(var_r3, u8 *, 0x34) + 1);
loop_62:
    temp_r6_4 = M2C_FIELD(var_r3, u8 *, 0x34);
    if (temp_r6_4 < (u8) M2C_FIELD(temp_r5_5, u8 *, 4)) {
        goto block_56;
    }
    var_r4_8 = 0U;
    goto loop_65;
block_64:
    var_r4_8 += 1;
    M2C_FIELD(var_r3, M2C_UNK **, 0x30) = (M2C_UNK *) *M2C_FIELD(var_r3, M2C_UNK **, 0x30);
loop_65:
    if (var_r4_8 < (u8) M2C_FIELD(M2C_FIELD(var_r3, void **, 0x10), u8 *, 0x76)) {
        goto block_64;
    }
    M2C_FIELD(var_r3, u8 *, 0x34) = 0U;
loop_67:
    temp_r5_5 = (u8 *) (*M2C_FIELD(var_r3, M2C_UNK **, 0x30));
    if (temp_r5_5 != NULL) {
        goto block_55;
    }
    var_r3_3 = (void *) 0;
loop_69:
    if (var_r3_3 != NULL) {
        goto block_54;
    }
    return fn_800D6B68(M2C_FIELD(M2C_FIELD(var_r3, void **, 4), f32 *, 0x188) + (f32) (s8) M2C_FIELD(M2C_FIELD(var_r3, void **, 0x10), u8 *, 0xEF));
block_71:
    /* add `extern f32 fn_800D7904(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_800D7904(var_r3, (u32) temp_r4, arg2, arg3);
block_72:
    return var_r3;
}
