#include "types.h"

extern "C" {
extern u32 fn_801FA8A0(unsigned int, unsigned int, unsigned int);
extern u32 fn_8012BBDC();
extern u32 fn_8012BC34();
extern u32 fn_8003D1D4(unsigned int, unsigned int, unsigned int, unsigned int);
extern u32 fn_8015FFD4(int);

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_80385B2C;
extern const f32 lbl_8038A928;

u32 fn_8012BAC4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u32 temp_r3;
    s32 temp_r24;
    u32 temp_r3_2;
    u32 temp_r3_3;

    temp_r3_2 = fn_8015FFD4(0xA000);
    if (temp_r3_2 == 0) {
        return 0U;
    }
    temp_r24 = (((s32) (arg3 + 0x2027) / 8192) << 0xE) + 0x2000;
    temp_r3_3 = fn_8015FFD4(temp_r24);
    if (temp_r3_3 == 0) {
        return 0U;
    }
    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = (u32 (*)(u32)) fn_8012BC34;
        M2C_FIELD(temp_r3, void (**)(void *), 0x28) = (void (*)(void *)) fn_8012BBDC;
        fn_801FA8A0(temp_r3 + 0x38, arg1, 0x20U);
        M2C_FIELD(temp_r3, u32 *, 0x58) = temp_r3_3;
        M2C_FIELD(temp_r3, s32 *, 0x5C) = temp_r24;
        M2C_FIELD(temp_r3, s32 *, 0x74) = 0;
        M2C_FIELD(temp_r3, u32 *, 0x68) = arg4;
        M2C_FIELD(temp_r3, u32 *, 0x108) = temp_r3_2;
        M2C_FIELD(temp_r3, s32 *, 0x10C) = 0;
        M2C_FIELD(temp_r3, u32 *, 0x60) = arg2;
        M2C_FIELD(temp_r3, u32 *, 0x64) = arg3;
        M2C_FIELD(temp_r3, s32 *, 0x34) = 1;
        M2C_FIELD(temp_r3, s32 *, 0x114) = 0xE00;
        M2C_FIELD(&lbl_80385B2C, u8 *, 1) = (u8) (M2C_FIELD(&lbl_80385B2C, u8 *, 1) | 1);
        M2C_FIELD(temp_r3, f32 *, 0x110) = (f32) lbl_8038A928;
    }
    return temp_r3;
}

}
