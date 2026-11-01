#include "types.h"

typedef struct { u8 pad[0x90]; u8 x; } S90;
typedef struct { u8 pad[0x40]; u8 x; } S40;

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u32 lbl_80386388;
extern const f32 lbl_80389FE8;
extern const f32 lbl_80389FEC;

void fn_801087A4();
void fn_801084CC();
void fn_801084C0();
u32 fn_8003D1D4(void *arg0, u32 arg1, s32 arg2, s32 arg3);
void fn_80020288(u32 arg0, s32 arg1);
u32 fn_800FADE0(void *arg0, s16 arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7);

u32 fn_801083F0(u32 arg0) {
    u32 var_r3;

    var_r3 = fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x400);
    if (var_r3 != 0) {
        fn_80020288(var_r3, 0);
        M2C_FIELD(var_r3, u32 *, 0x20) = (u32) fn_801087A4;
        M2C_FIELD(var_r3, u32 *, 0x2C) = (u32) fn_801084CC;
        M2C_FIELD(var_r3, u32 *, 0x28) = (u32) fn_801084C0;
        M2C_FIELD(var_r3, u16 *, 6) = (u16) (M2C_FIELD(var_r3, u16 *, 6) | 1);
        lbl_80386388 = var_r3;
        fn_800FADE0((void *) (var_r3 + 0x40), 8, 0x100014D3, lbl_80389FE8, lbl_80389FE8,
                    lbl_80389FE8, lbl_80389FEC, lbl_80389FEC);
        return fn_800FADE0((void *) ((u8 *) var_r3 + 0x90), 8, 0x100015A9, lbl_80389FE8,
                           lbl_80389FE8, lbl_80389FE8, lbl_80389FEC, lbl_80389FEC);
    }
    return var_r3;
}
