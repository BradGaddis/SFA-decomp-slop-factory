#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801A9744(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801B5114(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801CC9E8(void *, M2C_UNK);
extern "C" M2C_UNK fn_801CCAD8(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801CCAF8(void *, M2C_UNK, void *);
extern "C" M2C_UNK fn_801CCBE0(void *, M2C_UNK);
extern "C" M2C_UNK fn_801CD020(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801CDE80(M2C_UNK);
extern "C" M2C_UNK fn_801CDF30(M2C_UNK);
extern "C" M2C_UNK fn_801CEB3C(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801D1914(M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801D1E14(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801D2324(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801D3580(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801D4078(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_801D654C(void *, M2C_UNK);
extern "C" M2C_UNK fn_801D6564(void *);
extern "C" M2C_UNK fn_801D7320(M2C_UNK, M2C_UNK, M2C_UNK);

class GameInfoManager {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual M2C_UNK v4(M2C_UNK, M2C_UNK, s32 *);
};

extern "C" s32 fn_801B48A8(M2C_UNK);                               /* extern */

extern "C" void *memcpy(...);
extern "C" u32 fn_801D43C0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 sp3C;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp10;
    u32 spC;
    s32 sp8;
    s32 *temp_r29;
    s32 *temp_r31_2;
    s32 temp_r25;
    s32 temp_r25_2;
    s32 temp_r26_2;
    s32 temp_r3;
    s32 var_r0;
    s32 var_r30;
    u32 temp_r26;
    u32 var_r25;
    u32 var_r26;
    void *temp_r31;
    void *temp_r6;
    void *temp_r6_2;

    u8 *sp40;
    u8 *sp14;
    u8 *sp24;
    var_r26 = arg2;
    M2C_FIELD(arg4, M2C_UNK *, 0) = 0;
    temp_r29 = M2C_FIELD(arg0, s32 **, 0x1FB8);
    M2C_FIELD(arg0, s32 *, 0x974) = 0;
    if ((s32) M2C_FIELD(temp_r29, s32 *, 0x78) != 0xCC) {
        goto block_2;
    }
    if ((s32) M2C_FIELD(temp_r29, s32 *, 0x170) != 0) {
        goto block_3;
    }
block_2:
    var_r26 &= 0xCC;
block_3:
    var_r30 = fn_801CCAF8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1FC0), &spC);
    if (var_r30 == 0) {
        goto block_5;
    }
    return 0U;
block_5:
    if (!(var_r26 & 0xC8)) {
        goto block_7;
    }
    fn_801D654C((void *) arg0, 1);
block_7:
    if ((s32) var_r26 != 0x80) {
        goto block_12;
    }
    temp_r31 = (void *) (arg0 + 0xDBC);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1FD0) >= 0) {
        goto block_10;
    }
    M2C_FIELD(arg0, s32 *, 0x1FD0) = (s32) (fn_801CCBE0((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1FC0)) + 4);
block_10:
    if ((s32) M2C_FIELD(temp_r31, s32 *, 0x24) >= 0) {
        goto block_12;
    }
    M2C_FIELD(arg0, s32 *, 0xDBC) = (s32) M2C_FIELD(arg0, s32 *, 0xD90);
    M2C_FIELD(temp_r31, s32 *, 4) = (s32) M2C_FIELD(arg0, s32 *, 0xD94);
    M2C_FIELD(temp_r31, s32 *, 8) = (s32) M2C_FIELD(arg0, s32 *, 0xD98);
    M2C_FIELD(temp_r31, s32 *, 0xC) = (s32) M2C_FIELD(arg0, s32 *, 0xD9C);
    M2C_FIELD(temp_r31, s32 *, 0x10) = (s32) M2C_FIELD(arg0, s32 *, 0xDA0);
    M2C_FIELD(temp_r31, s32 *, 0x14) = (s32) M2C_FIELD(arg0, s32 *, 0xDA4);
    M2C_FIELD(temp_r31, s32 *, 0x18) = (s32) M2C_FIELD(arg0, s32 *, 0xDA8);
    M2C_FIELD(temp_r31, s32 *, 0x1C) = (s32) M2C_FIELD(arg0, s32 *, 0xDAC);
    M2C_FIELD(temp_r31, s32 *, 0x20) = (s32) M2C_FIELD(arg0, s32 *, 0xDB0);
    M2C_FIELD(temp_r31, s32 *, 0x24) = (s32) M2C_FIELD(arg0, s32 *, 0xDB4);
    M2C_FIELD(temp_r31, s32 *, 0x28) = (s32) M2C_FIELD(arg0, s32 *, 0xDB8);
block_12:
    if ((s32) var_r26 != 0x80) {
        goto block_16;
    }
    if (fn_801CDF30((s32) arg0) == 0) {
        goto block_16;
    }
    if (fn_801D4078(arg0, spC) != 0) {
        goto block_81;
    }
    M2C_FIELD(arg4, M2C_UNK *, 0) = 1;
    goto block_81;
block_16:
    if ((s32) var_r26 != 0x80) {
        goto block_23;
    }
    if (fn_801CDE80((s32) arg0) == 0) {
        goto block_23;
    }
loop_19:
    ((GameInfoManager *)(spC))->v4(1,4,&sp10);
    if ((u32) sp14 != 4) {
        goto block_22;
    }
    if (fn_801B48A8(sp10) != 0x80) {
        goto block_22;
    }
    temp_r6 = (void *) (M2C_FIELD(spC, M2C_UNK *, 0));
    M2C_FIELD(temp_r6, M2C_UNK (**)(u32, M2C_UNK, s32 *, void *), 0x20)(spC, 0, &sp10, temp_r6);
    fn_801CCAD8((s32) arg0, M2C_FIELD(arg0, s32 *, 0x1FC0), 4);
    M2C_FIELD(arg0, s32 *, 0x9A4) = (s32) (M2C_FIELD(arg0, s32 *, 0x9A4) + 4);
    M2C_FIELD(arg0, s32 *, 0x9A0) = (s32) (M2C_FIELD(arg0, s32 *, 0x9A0) + M2C_CARRY);
    goto loop_19;
block_22:
    temp_r6_2 = (void *) (M2C_FIELD(spC, M2C_UNK *, 0));
    M2C_FIELD(temp_r6_2, M2C_UNK (**)(u32, M2C_UNK, s32 *, void *), 0x1C)(spC, 1, &sp10, temp_r6_2);
    M2C_FIELD(arg4, M2C_UNK *, 0) = 1;
    goto block_81;
block_23:
    if ((s32) arg3 != 0) {
        goto block_32;
    }
    if ((s32) var_r26 != 0x80) {
        goto block_26;
    }
    var_r0 = 1;
    goto block_30;
block_26:
    if ((s32) arg1 > 4) {
        goto block_29;
    }
    if (fn_801CC9E8((void *) arg0, M2C_FIELD(arg0, s32 *, 0x1FC0)) != 1) {
        goto block_29;
    }
    var_r0 = 1;
    goto block_30;
block_29:
    var_r0 = 0;
block_30:
    if (var_r0 == 0) {
        goto block_32;
    }
    fn_801D6564((void *) arg0);
    goto block_81;
block_32:
    if ((s32) arg3 != 0) {
        goto block_35;
    }
    if ((s32) arg1 > 4) {
        goto block_35;
    }
    M2C_FIELD(arg0, s32 *, 0x974) = 1;
    goto block_81;
block_35:
    if (!(var_r26 & 0x4C)) {
        goto block_49;
    }
    if (fn_801CD020(arg0, (u32) M2C_FIELD(arg0, s32 *, 0x1FC0), (u32) &sp3C) == 0) {
        goto block_38;
    }
    sp18 = 0;
    sp1C = 0;
    goto block_39;
block_38:
    sp18 = sp3C;
    sp1C = (int) (sp40);
block_39:
    temp_r3 = fn_801D3580(arg0, (u32) &sp18, spC, var_r26, (u32) &sp8);
    var_r30 = temp_r3;
    if (var_r30 == 0) {
        goto block_41;
    }
    return (u32) temp_r3;
block_41:
    if (sp8 != 0) {
        goto block_45;
    }
    if (!(var_r26 & M2C_FIELD(temp_r29, s32 *, 0x78))) {
        goto block_44;
    }
    M2C_FIELD(temp_r29, s32 *, 0x78) = 0xCC;
block_44:
    M2C_FIELD(temp_r29, s32 *, 0x170) = 1;
block_45:
    if ((s32) var_r26 != 0x40) {
        goto block_48;
    }
    if (sp8 != -2) {
        goto block_48;
    }
    M2C_FIELD(temp_r29, s32 *, 0x78) = 0xC0;
block_48:
    M2C_FIELD(arg4, M2C_UNK *, 0) = 1;
    goto block_81;
block_49:
    if (!(var_r26 & 2)) {
        goto block_78;
    }
    if (fn_801CD020(arg0, (u32) M2C_FIELD(arg0, s32 *, 0x1FC0), (u32) &sp20) == 0) {
        goto block_52;
    }
    sp18 = 0;
    sp1C = 0;
    goto block_53;
block_52:
    sp18 = sp20;
    sp1C = (int) (sp24);
block_53:
    if (fn_801D2324(arg0, (u32) &sp18) == 0) {
        goto block_77;
    }
    temp_r31_2 = M2C_FIELD(arg0, s32 **, 0x1FB8);
    temp_r25 = M2C_FIELD(temp_r31_2, s32 *, 0);
    if ((s32) M2C_FIELD(arg0, s32 *, 0xE0C) >= (s32) M2C_FIELD(arg0, s32 *, 0xE64)) {
        goto block_56;
    }
    M2C_STRUCT_COPY(arg0 + 0xE14, arg0 + 0xDE8, 0x2C);
block_56:
    temp_r26 = fn_801A9744((s32) spC, 0, 1);
    temp_r25_2 = fn_801B5114(temp_r25, (s32) spC);
    temp_r26_2 = fn_801A9744((s32) spC, 0, 1) - temp_r26;
    if (temp_r25_2 == -1) {
        goto block_69;
    }
    if (temp_r25_2 >= -1) {
        goto block_61;
    }
    if (temp_r25_2 == -3) {
        goto block_66;
    }
    if (temp_r25_2 >= -3) {
        goto block_63;
    }
    goto block_69;
block_61:
    if (temp_r25_2 >= 1) {
        goto block_69;
    }
    var_r25 = 0;
    goto block_70;
block_63:
    if (temp_r26_2 <= 0) {
        goto block_65;
    }
    var_r25 = 0;
    goto block_70;
block_65:
    var_r25 = fn_801CEB3C((s32) arg0, -2);
    goto block_70;
block_66:
    if (temp_r26_2 <= 0) {
        goto block_68;
    }
    var_r25 = 0;
    goto block_70;
block_68:
    var_r25 = fn_801CEB3C((s32) arg0, -3);
    goto block_70;
block_69:
    var_r25 = fn_801CEB3C((s32) arg0, -0xFFF0F9);
block_70:
    fn_801CCAD8((s32) arg0, M2C_FIELD(arg0, s32 *, 0x1FC0), temp_r26_2);
    M2C_FIELD(arg0, s32 *, 0x9A4) = (s32) (M2C_FIELD(arg0, s32 *, 0x9A4) + temp_r26_2);
    M2C_FIELD(arg0, s32 *, 0x9A0) = (s32) (M2C_FIELD(arg0, s32 *, 0x9A0) + (temp_r26_2 >> 0x1F) + M2C_CARRY);
    if ((s32) var_r25 == 0) {
        goto block_72;
    }
    goto block_75;
block_72:
    if ((s8) M2C_FIELD(temp_r31_2, u8 *, 0xE4) != 0) {
        goto block_74;
    }
    M2C_FIELD(temp_r31_2, s32 *, 0x16C) = 1;
block_74:
    fn_801D7320((s32) arg0, 1, M2C_FIELD(temp_r31_2, s32 *, 0xA4));
    var_r25 = 0;
block_75:
    var_r30 = (s32) var_r25;
    if ((s32) var_r25 != 0) {
        goto block_81;
    }
    M2C_FIELD(arg4, M2C_UNK *, 0) = 1;
    goto block_81;
block_77:
    var_r30 = fn_801D1E14(arg0, spC);
    goto block_81;
block_78:
    if ((s32) var_r26 == 0x80) {
        goto block_81;
    }
    if (fn_801D1914(arg0, spC, 0xCCU) <= 0) {
        goto block_81;
    }
    M2C_FIELD(arg4, M2C_UNK *, 0) = 1;
block_81:
    return (u32) var_r30;
}
