#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u8 lbl_8025E8D0[];
extern const f32 lbl_8025E960[];
extern const f32 lbl_80389F28;
extern const f32 lbl_80389F2C;

void fn_80104904();
void fn_801049A8();
void fn_801049A4();
void fn_80104950();
void fn_80104900();
u32 fn_8003D1D4(void *arg0, u32 arg1, s32 arg2, s32 arg3);
void fn_80020288(u32 arg0, s32 arg1);
void fn_8015D1C4();
void fn_8015D840(f32 arg0, f32 arg1, f32 arg2);
void fn_800FB840(void *arg0);
void fn_8015D25C(void *arg0);
void fn_800159AC(void *arg0, void *arg1);
void fn_80067D2C(u32 arg0, u32 arg1, s32 arg2, void *arg3, s32 arg4);

void fn_80104D88(u32 arg0) {
    u32 p;
    u8 *t;
    u8 *q;
    f32 f;
    u8 tmp[12];
    s32 i;

    for (i = 0; i < 3; i++) {
        t = lbl_8025E8D0 + i * 0x30;
        f = lbl_8025E960[i];
        p = fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x400);
        if (p != 0) {
            M2C_FIELD(p, u32 *, 0xE0) = (u32) t;
            M2C_FIELD(p, u32 *, 0x1CC) = *(u32 *) (t + 0x24);
            M2C_FIELD(p, u16 *, 0xC8) = 0x200;
            M2C_FIELD(p, u32 *, 0xC4) = (u32) fn_80104904;
            M2C_FIELD(p, u32 *, 0x20) = (u32) fn_801049A8;
            M2C_FIELD(p, u32 *, 0x24) = (u32) fn_801049A4;
            M2C_FIELD(p, u32 *, 0x2C) = (u32) fn_80104950;
            M2C_FIELD(p, u32 *, 0x28) = (u32) fn_80104900;
            fn_80020288(p, 2);
            M2C_FIELD(p, f32 *, 0x1BC) = f;
            q = (u8 *) M2C_FIELD(p, u32 *, 0xE0);
            M2C_FIELD(p, f32 *, 0x140) = *(f32 *) (q + 0);
            M2C_FIELD(p, f32 *, 0x144) = *(f32 *) (q + 4);
            M2C_FIELD(p, f32 *, 0x148) = *(f32 *) (q + 8);
            M2C_FIELD(p, u32 *, 0x150) = *(u32 *) (q + 0x10);
            M2C_FIELD(p, u32 *, 0x154) = *(u32 *) (q + 0x14);
            M2C_FIELD(p, u32 *, 0x158) = *(u32 *) (q + 0x18);
            M2C_FIELD(p, u32 *, 0x1C4) = *(u32 *) (q + 0x1C);
            M2C_FIELD(p, u32 *, 0x1C8) = *(u32 *) (q + 0x20);
            M2C_FIELD(p, f32 *, 0x160) = lbl_80389F28;
            M2C_FIELD(p, f32 *, 0x164) = lbl_80389F28;
            M2C_FIELD(p, f32 *, 0x168) = lbl_80389F28;
            M2C_FIELD(p, f32 *, 0x15C) = lbl_80389F2C;
            M2C_FIELD(p, u32 *, 0x1B8) = *(u32 *) (q + 0x18);
            M2C_FIELD(p, u32 *, 0x1C0) = 0;
            M2C_FIELD(p, u32 *, 0x34) = 0;
            M2C_FIELD(p, u32 *, 0x1B0) = 0;
            M2C_FIELD(p, f32 *, 0x1B4) = lbl_80389F28;
            fn_8015D1C4();
            fn_8015D840(M2C_FIELD(p, f32 *, 0x140), M2C_FIELD(p, f32 *, 0x144),
                        M2C_FIELD(p, f32 *, 0x148));
            *(u32 *) &tmp[0] = M2C_FIELD(p, u32 *, 0x150);
            *(u32 *) &tmp[4] = M2C_FIELD(p, u32 *, 0x154);
            *(u32 *) &tmp[8] = M2C_FIELD(p, u32 *, 0x158);
            fn_800FB840(tmp);
            fn_8015D25C((void *) (p + 0x40));
            fn_800159AC((void *) (p + 0xF0), (void *) (p + 0x40));
            fn_80067D2C(M2C_FIELD(p, u32 *, 0x1C8), p, 0, (void *) (p + 0xF0), 0x17FF);
            M2C_FIELD(p, u16 *, 6) = (u16) (M2C_FIELD(p, u16 *, 6) | 1);
        }
    }
}
