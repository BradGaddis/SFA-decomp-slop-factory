#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern void fn_80095280();
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;

void fn_80016560(s32, s32, s32);
void fn_80016388(s32, s32);
void fn_8003CE84(void *, void *);
void fn_8003CFD0(void *, void *);
void fn_8004827C(void *);
void fn_800481A4(void *, s32);
f32 fn_8004A61C(void *);
void fn_80056C4C(void *);
void fn_800562F0(void *);
void fn_80055C4C(void *);
void fn_80045A1C(void *);
void fn_80047DF4(void *);
void fn_8008C92C(void *, void *, void *, void *, void *, s32, s32);
void fn_80046568(void *);
void fn_8008E61C(u32, void *);

void fn_80055A4C(u8 *arg0) {
    u8 *t;
    u8 *u;
    u8 sp10[0x10] __attribute__((aligned(16)));

    fn_80016560(2, 0, -0x100);
    if (*(s32 *)(arg0 + 0x34) == 3 && *(u8 *)((u8 *)&lbl_802A2B60 + 0x142) > 6) {
        fn_8003CE84(&lbl_802B2900, arg0);
        fn_8003CFD0(&lbl_802B2900, arg0);
    } else {
        *(s16 *)(arg0 + 0x262) = 0;
        if (*(u16 *)((u8 *)&lbl_802A2B60 + 0x14A) & 4) {
            t = *(u8 **)(arg0 + 0x338);
            if (*(u8 *)(t + 0x180) == 0) {
                *(u8 *)(t + 0x180) = 1;
                *(u8 *)(*(u8 **)(arg0 + 0x338) + 0x181) = *(u8 *)(arg0 + 0x156);
                *(u8 *)(*(u8 **)(arg0 + 0x338) + 0x182) = *(u8 *)(arg0 + 0x157);
                *(u8 *)(arg0 + 0x156) = 0;
                *(u8 *)(arg0 + 0x157) = 0;
                fn_8004827C(arg0);
            }
            goto block_19;
        }
        u = *(u8 **)(arg0 + 0x338);
        if (*(u8 *)(u + 0x180) != 0) {
            *(u8 *)(u + 0x180) = 0;
            *(u8 *)(arg0 + 0x156) = *(u8 *)(*(u8 **)(arg0 + 0x338) + 0x181);
            *(u8 *)(arg0 + 0x157) = *(u8 *)(*(u8 **)(arg0 + 0x338) + 0x182);
        }
        fn_800481A4(arg0, 1);
        fn_8004A61C(arg0);
        switch (*(s32 *)(arg0 + 0x34)) {
        case 2:
            fn_80056C4C(arg0);
            break;
        case 3:
            fn_800562F0(arg0);
            break;
        case 4:
            fn_80055C4C(arg0);
            break;
        }
        if ((u32) (*(s32 *)(arg0 + 0) + 0x10000) != 0xFFFFU) {
            fn_80045A1C(arg0);
            fn_80047DF4(arg0);
block_19:
            fn_8008C92C(arg0 + 0x80, arg0 + 0x2E0, arg0 + 0x310, arg0 + 0x2D0, arg0, 6, 0);
            fn_8008C92C(arg0 + 0x80, arg0 + 0x2F8, arg0 + 0x31C, sp10, arg0, 6, 1);
            fn_80046568(arg0);
            if (*(u8 *)(arg0 + 0x156) != 0) {
                fn_8008E61C(*(u32 *)(arg0 + 0xA8), arg0 + 0x40);
            }
        }
    }
    fn_80016388(2, 0);
}
