#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_803891C0;
extern const M2C_UNK lbl_803891C4;

void fn_800C5750(void *);
void fn_800C57A8(void *);
void fn_800C5F74(void *);

u32 fn_8003D1D4(M2C_UNK *, u32, s32, u32);
u32 fn_8015FFD4(u32);
u32 fn_8001CCE0(void *);
void fn_801FA8E4(void *, const M2C_UNK *);
void fn_80011760(void);

u32 fn_800C567C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u32 temp_r3;

    temp_r3 = fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x400);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, u32 *, 0x20) = (u32) fn_800C5F74;
        M2C_FIELD(temp_r3, u32 *, 0x2C) = (u32) fn_800C57A8;
        M2C_FIELD(temp_r3, u32 *, 0x28) = (u32) fn_800C5750;
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, u32 *, 0x3C) = fn_8015FFD4(0x4000);
        M2C_FIELD(temp_r3, u32 *, 0x38) = fn_8001CCE0((void *) (temp_r3 + 0x40));
        M2C_FIELD(temp_r3, u32 *, 0x44) = arg1;
        fn_801FA8E4((void *) (temp_r3 + 0x60), &lbl_803891C4);
        fn_80011760();
        M2C_FIELD(temp_r3, f32 *, 0x5C) = lbl_803891C0;
        M2C_FIELD(temp_r3, u16 *, 0x4C) = (u16) arg2;
        M2C_FIELD(temp_r3, u16 *, 0x4E) = (u16) arg3;
        M2C_FIELD(temp_r3, u16 *, 0x50) = (u16) arg4;
        M2C_FIELD(temp_r3, u32 *, 0x34) = 0;
    }
    return temp_r3;
}
