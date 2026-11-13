#include "types.h"

typedef struct S_fn_801B72E4_0 {
    volatile u8 pad_000[0xC];
    s32 f_00C;
} S_fn_801B72E4_0;
extern void memset(s32, s32, s32);
extern u8 lbl_8036A5A8[];
extern void fn_801BBB80(s32, s32);
extern void fn_801BC1FC(s32, s32);
extern void fn_801BCB34(s32);
extern void fn_801BCC0C(s32);
extern void fn_801BCCC0(s32);
extern void fn_801BCEF0(s32, s32, s32, s32, s32, s32, s32);

void fn_801B72E4(S_fn_801B72E4_0 * __restrict arg0) {
    S_fn_801B72E4_0 *self = arg0;
    volatile u8 *temp_r11;
    volatile u8 *temp_r8;
    volatile u8 *temp_r6;

    memset((s32) (lbl_8036A5A8 + 0xC8), 0, 0x28);
    memset((s32) (lbl_8036A5A8 + 0x78), 0, 0x50);
    memset((s32) (lbl_8036A5A8 + 0x50), 0, 0x28);
    memset((s32) (lbl_8036A5A8 + 0x28), 0, 0x28);
    memset((s32) lbl_8036A5A8, 0, 0x28);
    temp_r11 = lbl_8036A5A8 + 0xC8;
    temp_r8 = lbl_8036A5A8 + 0x78;
    temp_r6 = lbl_8036A5A8 + 0x50;
    M2C_FIELD(temp_r11, void (**)(s32, s32), 8) = fn_801BC1FC;
    M2C_FIELD(temp_r11, void (**)(s32, s32), 0xC) = fn_801BBB80;
    M2C_FIELD(temp_r8, void (**)(s32, s32, s32, s32, s32, s32, s32), 4) = fn_801BCEF0;
    M2C_FIELD(temp_r8, void (**)(s32, s32, s32, s32, s32, s32, s32), 8) = fn_801BCEF0;
    M2C_FIELD(temp_r8, void (**)(s32, s32, s32, s32, s32, s32, s32), 0xC) = fn_801BCEF0;
    M2C_FIELD(temp_r8, void (**)(s32, s32, s32, s32, s32, s32, s32), 0x10) = fn_801BCEF0;
    M2C_FIELD(temp_r8, void (**)(s32, s32, s32, s32, s32, s32, s32), 0x2C) = fn_801BCEF0;
    M2C_FIELD(temp_r8, void (**)(s32, s32, s32, s32, s32, s32, s32), 0x30) = fn_801BCEF0;
    M2C_FIELD(temp_r8, void (**)(s32, s32, s32, s32, s32, s32, s32), 0x34) = fn_801BCEF0;
    M2C_FIELD(temp_r8, void (**)(s32, s32, s32, s32, s32, s32, s32), 0x38) = fn_801BCEF0;
    M2C_FIELD(temp_r6, void (**)(s32), 8) = fn_801BCCC0;
    M2C_FIELD(temp_r6, void (**)(s32), 0xC) = fn_801BCCC0;
    M2C_FIELD((lbl_8036A5A8 + 0x28), void (**)(s32), 0xC) = fn_801BCC0C;
    M2C_FIELD(lbl_8036A5A8, void (**)(s32), 0xC) = fn_801BCB34;
}
