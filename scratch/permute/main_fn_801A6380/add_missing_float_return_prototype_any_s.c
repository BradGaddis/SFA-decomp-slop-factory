#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80217BC0;
__declspec(section ".data") extern u32 lbl_80358C08;
__declspec(section ".data") extern M2C_UNK lbl_80358C0C;
__declspec(section ".data") extern M2C_UNK lbl_80358C2C;
__declspec(section ".data") extern s32 lbl_80358D2C;

u32 fn_801A6380(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_r0_2;
    u16 temp_r6;
    u32 temp_r0;
    u32 temp_r26;
    u32 temp_r26_2;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r7_2;
    u32 temp_r8;
    u32 temp_r8_2;
    u32 temp_r8_3;
    void *temp_r4;
    void *temp_r7;
    void *temp_r7_3;
    s32 phi_r0;
    s32 phi_r30;

  temp_r0 = (lbl_80358C08 << 0x1C) - temp_r3;
   temp_r3 = (u32) lbl_80358C08 >> 0x1FU;
    temp_r6 = M2C_FIELD(&lbl_80358C0C, u16 *, 8) + 1;
    M2C_FIELD(&lbl_80358C0C, u16 *, 8) = temp_r6;
  lbl_80358C08 = temp_r8;
     temp_r8 = ((temp_r0 << 4) | (temp_r0 >> 0x1CU)) + temp_r3;
    temp_r7 = (u8 *)&lbl_80358C2C + (temp_r8 * 0x10);
    M2C_FIELD(temp_r7, s8 *, 0) = 4;
    M2C_FIELD(temp_r7, s8 *, 1) = 0;
    M2C_FIELD(temp_r7, u16 *, 2) = temp_r6;
    M2C_FIELD(temp_r7, u32 *, 4) = arg0;
    M2C_FIELD(temp_r7, u32 *, 8) = arg1;
    M2C_FIELD(temp_r7, u32 *, 0xC) = arg2;
    lbl_80358C08 = temp_r8 + 1;
    if (arg0 == 0) {
        fn_8019EA08((u32) ((u8 *)&lbl_80217BC0 + 0x26C));
        return -3U;
    }
    if ((s32) arg1 < 0) {
        fn_8019EA08((u32) ((u8 *)&lbl_80217BC0 + 0x294));
        return -3U;
    }
    if (arg2 == 0) {
        fn_8019EA08((u32) ((u8 *)&lbl_80217BC0 + 0x2C0));
        return -3U;
    }
    if ((s32) M2C_FIELD(arg0, u8 *, 1) == 2) {
        return 0U;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 8) != 0) {
        fn_8019EA08((u32) ((u8 *)&lbl_80217BC0 + 0x2E8));
        return -1U;
    }
    temp_r26 = arg1 << 0xB;
    /* add `extern f32 fn_801AA304(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_2 = fn_801AA304(arg2, temp_r26, 0U);
    if (temp_r3_2 == 0) {
        return -2U;
    }
    fn_8019DBD0();
    M2C_FIELD(arg0, u32 *, 0x24) = arg2;
    M2C_FIELD(arg0, u32 *, 0x28) = temp_r26;
    M2C_FIELD(arg0, u32 *, 8) = temp_r3_2;
    if ((s32) lbl_80358D2C == 1) {
        fn_801A5F40((s32) M2C_FIELD(arg0, u32 *, 0x24), (s32) M2C_FIELD(arg0, u32 *, 0x28), ((s32)0));
    }
    temp_r26_2 = M2C_FIELD(arg0, u32 *, 8);
    if (fn_801A18F8(M2C_FIELD(arg0, void **, 4)) != 1) {
        fn_801A167C(M2C_FIELD(arg0, void **, 4));
    }
    fn_8019DBD0();
    M2C_FIELD(arg0, s32 *, 0x18) = (s32) (M2C_FIELD(arg0, s32 *, 0x30) + M2C_FIELD(arg0, s32 *, 0x14));
    temp_r0_2 = M2C_FIELD(arg0, s32 *, 0xC) - M2C_FIELD(arg0, s32 *, 0x14);
    phi_r0 = temp_r0_2;
    if ((s32) arg1 < temp_r0_2) {
        phi_r0 = (s32) arg1;
    }
    M2C_FIELD(arg0, s32 *, 0x1C) = phi_r0;
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
    phi_r30 = 0;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1C) == 0) {
        M2C_FIELD(arg0, u8 *, 1) = 3U;
    } else {
        fn_801A1654((s32) M2C_FIELD(arg0, void **, 4), -1);
        fn_801A0F3C(M2C_FIELD(arg0, void **, 4), (void *) temp_r26_2);
        fn_801A0FD4(M2C_FIELD(arg0, void **, 4), M2C_FIELD(arg0, s32 *, 0x2C));
        M2C_FIELD(arg0, u8 *, 1) = 2U;
        M2C_FIELD(arg0, s8 *, 3) = 0;
        fn_801A0FCC(M2C_FIELD(arg0, void **, 4), 0);
        fn_801A18D8(M2C_FIELD(arg0, void **, 4), M2C_FIELD(arg0, s32 *, 0x14));
        fn_801A17B0((s32) M2C_FIELD(arg0, void **, 4), M2C_FIELD(arg0, s32 *, 0x1C));
        phi_r30 = M2C_FIELD(arg0, s32 *, 0x1C);
    }
    fn_8019DBB0();
    if (phi_r30 <= 0) {
        fn_8019DBD0();
        temp_r3_3 = M2C_FIELD(arg0, u32 *, 8);
        if (temp_r3_3 != 0) {
            temp_r4 = (void *) (M2C_FIELD(temp_r3_3, M2C_UNK *, 0));
            M2C_FIELD(temp_r4, M2C_UNK (**)(void *), 0xC)(temp_r4);
            M2C_FIELD(arg0, u32 *, 8) = 0U;
        }
        fn_8019DBB0();
    }
    M2C_FIELD(arg0, s8 *, 2) = 0;
    fn_8019DBB0();
    temp_r8_2 = (u32) lbl_80358C08 >> 0x1FU;
    temp_r7_2 = (lbl_80358C08 << 0x1C) - temp_r8_2;
    temp_r8_3 = ((temp_r7_2 << 4) | (temp_r7_2 >> 0x1CU)) + temp_r8_2;
    lbl_80358C08 = temp_r8_3;
    temp_r7_3 = (u8 *)&lbl_80358C2C + (temp_r8_3 * 0x10);
    M2C_FIELD(temp_r7_3, s8 *, 0) = 4;
    M2C_FIELD(temp_r7_3, s8 *, 1) = 1;
    M2C_FIELD(temp_r7_3, u16 *, 2) = (u16) M2C_FIELD(&lbl_80358C0C, u16 *, 8);
    M2C_FIELD(temp_r7_3, u32 *, 4) = arg0;
    M2C_FIELD(temp_r7_3, u32 *, 8) = arg1;
    M2C_FIELD(temp_r7_3, u32 *, 0xC) = arg2;
    lbl_80358C08 = temp_r8_3 + 1;
    return (u32) phi_r30;
}
