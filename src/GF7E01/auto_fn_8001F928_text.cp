#include "types.h"

extern "C" u8 lbl_802A2D20[];
extern "C" u8 lbl_802A2B60[];
extern "C" const f32 lbl_80386EF8;

extern "C" void fn_800EB088(u8 *arg0, u8 arg1, s32 arg2, s32 arg3);
extern "C" s32 fn_8001EEC0(u8 *arg0);
extern "C" void fn_80020FD4(u8 *arg0, s32 arg1, u8 *arg2, u8 *arg3);

extern "C" s32 fn_8001F928(u8 *arg0, u8 *arg1, u8 *arg2) {
    s32 n;
    if (*(s16 *)(arg0 + 0xDE) <= 0) {
        return 0;
    }
    if (*(u16 *)(arg1 + 0x28) >= 0x27) {
        return 0;
    }
    if (lbl_802A2D20[0xA8] != 0) {
        if (*(u16 *)(lbl_802A2B60 + 0x14A) & 0x40) {
            return 0;
        }
    }
    fn_800EB088(arg2 + 8, *(u8 *)(arg1 + 0x2A), 5, 0);
    n = fn_8001EEC0(arg1);
    *(f32 *)(arg0 + 0xE8) = lbl_80386EF8;
    *(u16 *)(arg0 + 0xE2) = *(u16 *)(arg0 + 0xE2) + n;
    *(s16 *)(arg0 + 0xDE) = *(s16 *)(arg0 + 0xDE) - n;
    if (*(s16 *)(arg0 + 0xDE) <= 0) {
        *(s16 *)(arg0 + 0xDE) = 0;
        fn_80020FD4(arg0, 6, arg1, arg2);
        return 1;
    }
    return 0;
}
