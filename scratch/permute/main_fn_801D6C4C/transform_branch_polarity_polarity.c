#include "types.h"

extern M2C_UNK (*lbl_8037EED4)(u32 *);

extern void *memcpy(...);
u32 fn_801D6C4C(u32 arg0, u32 arg1) {
    s32 sp248;
    s32 sp244;
    M2C_UNK spB4;
    M2C_UNK __attribute__((aligned(16))) sp70;
    M2C_UNK sp6C;
    M2C_UNK sp30;
    M2C_UNK sp14;
    s32 sp10;
    s32 spC;
    u32 sp8;
    s32 temp_r14;
    s32 temp_r14_2;
    u32 var_r3;
    s32 temp_r25;
    s32 temp_r26;
    s32 temp_r31;
    s32 temp_r3;
    s32 temp_r4;
    s32 var_r17;
    s32 var_r18;
    s32 var_r19;
    s32 var_r20;
    s32 var_r21;
    s32 var_r30;
    u32 temp_r16;
    u32 temp_r24;
    u32 temp_r27;
    u32 temp_r28;
    u32 temp_r29;
    void *temp_r22;
    u32 var_r3_2;
    u32 temp_r3_2;
    s32 temp_r23;

    u8 *sp28;
    var_r30 = 0;
    temp_r4 = arg0 - 4;
    M2C_STRUCT_COPY((s32) &sp6C + 4, temp_r4 + 4, 0x40);
    M2C_FIELD((&sp6C + 0x40), s32 *, 4) = (s32) M2C_FIELD((temp_r4 + 0x40), s32 *, 4);
    temp_r31 = M2C_FIELD(arg0, s32 *, 0xA24);
    if (!(temp_r31 != 0)) {
        return 0U;
    }
        if (fn_801CEA44((s32) arg0) != 0) {
        fn_801CEB3C(0, -0xFFFECC);
        } else {
        fn_801DB198((void *) arg0, 0, 9, (s32) &sp14, 0);
        }
        var_r30 = (int) (sp28);
        }
        fn_801CE988(arg0 + 0x78);
        fn_801CD4F8((void *) arg0);
        temp_r29 = M2C_FIELD(arg0, u32 *, 0x9F0);
        sp248 = M2C_FIELD(arg0, s32 *, 0x9F4);
        temp_r28 = M2C_FIELD(arg0, u32 *, 0xD38);
        temp_r27 = M2C_FIELD(arg0, u32 *, 0xFFC);
        temp_r26 = M2C_FIELD(arg0, s32 *, 0x100C);
        temp_r25 = M2C_FIELD(arg0, s32 *, 0x1010);
        temp_r24 = M2C_FIELD(arg0, u32 *, 0xD40);
        temp_r23 = M2C_FIELD(arg0, s32 *, 0xFD4);
        sp8 = M2C_FIELD(arg0, u32 *, 0x12D8);
        spC = M2C_FIELD(arg0, s32 *, 0x12DC);
        sp10 = M2C_FIELD(arg0, s32 *, 0x12E0);
        temp_r22 = M2C_FIELD(arg0, void **, 0x34C8);
        if (temp_r22 != NULL) {
        var_r21 = M2C_FIELD(temp_r22, s32 *, 0xDD0);
        var_r20 = M2C_FIELD(temp_r22, s32 *, 0xDC4);
        var_r19 = M2C_FIELD(temp_r22, s32 *, 0xDC8);
        var_r18 = M2C_FIELD(temp_r22, s32 *, 0xDCC);
        var_r17 = M2C_FIELD(temp_r22, s32 *, 0xDD4);
        } else {
        var_r17 = 0;
        var_r18 = 0;
        var_r19 = 0;
        var_r20 = 0;
        var_r21 = 0;
        }
        temp_r16 = M2C_FIELD(arg0, u32 *, 0x13B4);
        sp244 = M2C_FIELD(arg0, s32 *, 0x13B8) * 0x10;
        temp_r14 = fn_801D5BF8((s32) arg0, (s32) &sp30, 0x40);
        M2C_FIELD(arg0, s32 *, 0x48) = 0;
        M2C_FIELD(arg0, s32 *, 0x4C) = 0;
        temp_r3 = fn_801DB1EC((void *) arg0, 4);
        if (temp_r3 != 0) {
        return (u32) temp_r3;
        }
        fn_801B0C68();
        temp_r3_2 = fn_801D7408((u32) &sp70, 0U);
        if (temp_r3_2 == 0) {
        return fn_801CEB3C(0, -0xFFFDFE);
        }
        fn_801B0C68();
        fn_801B0C68();
        fn_801D5B7C((void *) temp_r3_2, &sp30, temp_r14);
        if (temp_r31 != 0) {
        if (fn_801CEA44((s32) temp_r3_2) != 0) {
        var_r3_2 = fn_801CEB3C(0, -0xFFFECC);
        } else {
        var_r3_2 = fn_801DB198((void *) temp_r3_2, 0, 9, (s32) &sp14, 0);
        }
        if ((s32) var_r3_2 != 0) {
        return var_r3_2;
        }
        if (fn_801CEA44((s32) temp_r3_2) != 0) {
        var_r3 = fn_801CEB3C(0, -0xFFFECB);
        } else {
        var_r3 = fn_801DB198((void *) temp_r3_2, 0, 0xA, var_r30, sp28);
        }
        if ((s32) var_r3 != 0) {
        return var_r3;
        }
        if (fn_801CEA44((s32) temp_r3_2) != 0) {
        fn_801CEB3C(0, -0xFFFECB);
        } else {
        temp_r14_2 = M2C_FIELD(temp_r3_2, s32 *, 0x1F3C);
        if (fn_801CC9E8((void *) temp_r3_2, temp_r14_2) != 1) {
        fn_801CC9F8((void *) temp_r3_2, temp_r14_2, 1);
        M2C_FIELD(temp_r3_2, s32 *, 0x44) = 1;
        }
        }
        goto block_27;
        }
        block_27:
        if (temp_r29 != 0U) {
        fn_801CEA70((void *) temp_r3_2, (s32) temp_r29, sp248);
        }
        if (temp_r28 != 0U) {
        fn_801DA35C((s32) temp_r3_2, (s32) temp_r28);
        }
        if (temp_r27 != 0U) {
        fn_801DA284((s32) temp_r3_2, (s32) temp_r27, temp_r26, temp_r25);
        }
        if (temp_r24 != 0U) {
        fn_801DA3F0((s32) temp_r3_2, (s32) temp_r24);
        }
        if (temp_r23 != 0x3E8) {
        fn_801D6604((s32) temp_r3_2, temp_r23);
        }
        if (sp8 != 0U) {
        M2C_FIELD(temp_r3_2, u32 *, 0x12D8) = sp8;
        M2C_FIELD(temp_r3_2, s32 *, 0x12DC) = spC;
        M2C_FIELD(temp_r3_2, s32 *, 0x12E0) = sp10;
        if (((M2C_UNK (*)(u32 *)) lbl_8037EED4) != NULL) {
        lbl_8037EED4(&sp8);
        }
        }
        if (temp_r22 != NULL) {
        fn_801D9364((s32) temp_r3_2, (s32) temp_r22);
        fn_801D8C00((s32) temp_r3_2, var_r21);
        fn_801D8E18((s32) temp_r3_2, var_r20);
        fn_801D8D04((s32) temp_r3_2, var_r19, var_r18);
        fn_801D8B90((s32) temp_r3_2, var_r17);
        }
        if (temp_r16 != 0U) {
        fn_801D8AB4((s32) temp_r3_2, (s32) temp_r16, sp244);
}
