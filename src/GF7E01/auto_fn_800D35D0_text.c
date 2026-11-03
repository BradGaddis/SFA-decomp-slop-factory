#include "types.h"
extern u64 OSGetTime(void);
extern u32 fn_8003D1D4(u32, u32, u32, u32);
extern void fn_800C9790(void);
extern void fn_800C97D8(void *);
extern u32 fn_800C9830(s32);
extern u32 fn_800C9884(u32, f32, f32, f32, f32);
extern void fn_800C9ADC(void *);
extern u32 fn_800D74FC(u32, u32, u32, u32);
extern u32 fn_8015FFD4(s32);
extern u32 fn_80160030(s32);

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_803854F4;
extern u32 lbl_80386178;
extern const f32 lbl_8038938C;

u32 fn_800D35D0(u32 arg0, u32 arg1, u32 arg2) {
    u64 temp_ret;
    s32 var_r0;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 *temp_r4;

    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x60U);
    if (temp_r3 == 0) {
        return 0U;
    }
    M2C_FIELD(temp_r3, u32 *, 0x20) = (u32) fn_800C9ADC;
    M2C_FIELD(temp_r3, u32 *, 0x2C) = (u32) fn_800C9884;
    M2C_FIELD(temp_r3, u32 *, 0x28) = (u32) fn_800C9830;
    M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
    M2C_FIELD(temp_r3, u32 *, 0x40) = 0U;
    temp_r3_2 = M2C_FIELD(temp_r3, u32 *, 0x40);
    if (temp_r3_2 != 0) {
        fn_80160030((s32) temp_r3_2);
    }
    M2C_FIELD(temp_r3, u32 *, 0x40) = fn_8015FFD4(arg1 << 8);
    fn_800D74FC(temp_r3 + 0x38, M2C_FIELD(temp_r3, u32 *, 0x40), arg1, 0x100U);
    temp_ret = OSGetTime();
    M2C_FIELD(temp_r3, u32 *, 0x4C) = (u32) temp_ret;
    M2C_FIELD(temp_r3, s32 *, 0x48) = (s32) (temp_ret >> 32);
    M2C_FIELD(temp_r3, f32 *, 0x50) = (f32) lbl_8038938C;
    lbl_803854F4 = 0x190;
    M2C_FIELD(temp_r3, s32 *, 0x58) = 0x190;
    if (temp_r3 != 0) {
        temp_r3_3 = fn_8003D1D4((u32) &lbl_802B2900, M2C_FIELD(temp_r3, u32 *, 0x10), -1U, 0x40U);
        if (temp_r3_3 != 0) {
            M2C_FIELD(temp_r3_3, u32 *, 0x20) = (u32) fn_800C97D8;
            M2C_FIELD(temp_r3_3, u32 *, 0x2C) = (u32) fn_800C9790;
            M2C_FIELD(temp_r3_3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3_3, u16 *, 6) | 1);
            M2C_FIELD(temp_r3_3, u32 *, 0x38) = temp_r3;
            temp_r4 = (unsigned int *)(M2C_FIELD(temp_r3_3, u32 *, 0x38));
            if (temp_r4 != 0) {
                var_r0 = *temp_r4;
            } else {
                var_r0 = -1;
            }
            M2C_FIELD(temp_r3_3, s32 *, 0x3C) = var_r0;
        }
    }
    if (arg2 != 0) {
        lbl_80386178 = temp_r3;
    }
    return temp_r3;
}
