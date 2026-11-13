#include "types.h"

extern s32 fn_80057D18(s32, s32, s32, s32);
extern void fn_8005E478(s32, s32);
extern void fn_8005E508(s32);
extern void fn_80160030(u32);
extern s32 lbl_80385D7C;
extern u8 lbl_8020A530[];

void fn_8005EA20(s32 arg0) {
    u16 s0;
    u8 *base = lbl_8020A530;
    u32 b0;
    switch (arg0) {
    case 0:
        fn_8005E508(0);
        break;
    case 1:
        if ((u32) lbl_80385D7C != 0U) {
            fn_80160030((u32) lbl_80385D7C);
            lbl_80385D7C = 0;
        }
        /* fallthrough */
    case 2:
        if ((u32) lbl_80385D7C != 0U) {
            fn_80160030((u32) lbl_80385D7C);
            lbl_80385D7C = 0;
        }
        break;
    }
    switch (arg0) {
    case 0:
        fn_8005E478(0, (s32) base);
        break;
    case 1:
        lbl_80385D7C = fn_80057D18((s32) (base + 0x14), 0, 0, 0);
        break;
    case 2:
        lbl_80385D7C = fn_80057D18((s32) (base + 0x2C), 0, 0, 0);
        break;
    }
}
