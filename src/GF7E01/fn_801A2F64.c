#include "types.h"

M2C_UNK fn_801981EC(u32, u32);
u64 fn_80198E8C(u32, u32);
M2C_UNK fn_8019D9A8();
u32 fn_8019DBB0();
M2C_UNK fn_8019DBD0();
M2C_UNK fn_801A55EC(s32, M2C_UNK);
M2C_UNK fn_801A560C(s32, M2C_UNK);
__declspec(section ".data") extern M2C_UNK lbl_80217978;
__declspec(section ".data") extern M2C_UNK lbl_802179A0;
__declspec(section ".data") extern s32 lbl_8034AEB0;

u32 fn_801A2F64(u32 arg0, u32 arg1) {
    s32 var_r29;
    u32 temp_r3;
    u32 temp_r3_5;
    u32 temp_r4_4;
    u32 var_r28;
    void **temp_r3_2;
    void **temp_r3_3;
    void **temp_r3_4;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;

    if ((arg0 == 0) || (arg1 == 0)) {
        return fn_8019EA08((u32) &lbl_802179A0);
    }
    if (arg0 == 0) {
        fn_8019EA08((u32) &lbl_80217978);
    } else {
        temp_r3 = M2C_FIELD(arg0, u32 *, 8);
        if (temp_r3 != 0) {
            fn_801A1A48(temp_r3);
        }
        fn_8019DBD0();
        if ((s32) M2C_FIELD(arg0, u8 *, 2) == 4) {
            fn_801A834C(M2C_FIELD(arg0, u32 *, 0x94));
            temp_r3_2 = M2C_FIELD(arg0, void ***, 0x14);
            if (temp_r3_2 != NULL) {
                temp_r4 = *temp_r3_2;
                M2C_FIELD(temp_r4, M2C_UNK (**)(void *), 0x14)(temp_r3_2);
            }
        }
        fn_8019DBD0();
        fn_801A560C(M2C_FIELD(arg0, s32 *, 0xC), 0);
        fn_801A55EC(M2C_FIELD(arg0, s32 *, 0xC), 0);
        fn_80198DC0(M2C_FIELD(arg0, u32 *, 4));
        if ((s32) M2C_FIELD(arg0, u8 *, 2) == 2) {
            temp_r3_3 = M2C_FIELD(arg0, void ***, 0x14);
            if (temp_r3_3 != NULL) {
                M2C_FIELD(arg0, void ***, 0x14) = NULL;
                temp_r4_2 = *temp_r3_3;
                M2C_FIELD(temp_r4_2, M2C_UNK (**)(void *), 0xC)(temp_r3_3);
            }
        }
        if ((u32) M2C_FIELD(arg0, u32 *, 0x74) != 0) {
            fn_8019D9A8(M2C_FIELD(arg0, u32 *, 0x74));
        }
        M2C_FIELD(arg0, void ***, 0x14) = NULL;
        M2C_FIELD(arg0, s8 *, 1) = 0;
        M2C_FIELD(arg0, s8 *, 0xA8) = 0;
        fn_8019DBB0();
        fn_8019DBB0();
    }
    fn_8019DBD0();
    var_r28 = arg0;
    var_r29 = 0;
    while (var_r29 < (s8) M2C_FIELD(arg0, u8 *, 3)) {
        temp_r3_4 = M2C_FIELD(var_r28, void ***, 0x18);
        temp_r4_3 = *temp_r3_4;
        M2C_FIELD(temp_r4_3, M2C_UNK (**)(void **, void *), 0x14)(temp_r3_4, temp_r4_3);
        var_r28 += 4;
        var_r29 += 1;
    }
    temp_r4_4 = (u32) fn_80198E8C(M2C_FIELD(arg0, u32 *, 4), arg1);
    M2C_FIELD(arg0, void ***, 0x14) = (void **) arg1;
    fn_80198DF8(M2C_FIELD(arg0, u32 *, 4), temp_r4_4);
    M2C_FIELD(arg0, s8 *, 1) = 1;
    M2C_FIELD(arg0, s32 *, 0x4C) = 0;
    M2C_FIELD(arg0, s8 *, 0x71) = 0;
    M2C_FIELD(arg0, s32 *, 0x8C) = 0x7FFFFFFF;
    M2C_FIELD(arg0, s32 *, 0x90) = -1;
    M2C_FIELD(arg0, s32 *, 0x9C) = 0;
    M2C_FIELD(arg0, s32 *, 0xA4) = 0;
    M2C_FIELD(arg0, s32 *, 0xA0) = (s32) lbl_8034AEB0;
    temp_r3_5 = M2C_FIELD(arg0, u32 *, 0x74);
    if (temp_r3_5 != 0) {
        fn_8019D9B4(temp_r3_5);
    }
    M2C_FIELD(arg0, u8 *, 2) = 3U;
    M2C_FIELD(arg0, s8 *, 0x98) = 1;
    temp_r3_5 = M2C_FIELD(arg0, u32 *, 4);
    if (temp_r3_5 != 0) {
        fn_801981EC(temp_r3_5, 1);
    }
    return fn_8019DBB0();
}
