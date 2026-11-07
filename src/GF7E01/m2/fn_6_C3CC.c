#include "types.h"

typedef struct Glob {
    u8 pad00[6];
    u8 unk06;
} Glob;

extern Glob lbl_802A2D0C;
extern u8* lbl_6_bss_260;

void fn_800A8E6C(u32, u32);
void fn_800A8D94(s32, s32);
void fn_800A8DA8(s32);
void* fn_800A8E98(void*, void*, u32);
void fn_800A8278(void*, void*, s32);
void fn_800A8774(void*, s32);

void fn_6_C3CC(u32 a1, u32 a2, s32 a3, s32 a4, s32 a5, void* a6) {
    s32 v;

    fn_800A8E6C(a1, a2);
    switch ((s8)lbl_802A2D0C.unk06) {
    case 1:
        v = (a5 == (s32)0x80000000) ? 0 : a5;
        fn_800A8D94((s8)v, 0);
        fn_800A8DA8((s8)(a4 + 0x27));
        break;
    default:
        v = (a5 == (s32)0x80000000) ? -2 : a5;
        fn_800A8D94((s8)v, 0);
        fn_800A8DA8((s8)(a4 + 0x18));
        break;
    }
    if (a3 != 0) {
        fn_800A8278((void*)a3,
                    fn_800A8E98(*(void**)(lbl_6_bss_260 + 0x4C), a6,
                               lbl_802A2D0C.unk06 != 1),
                    3);
    } else {
        fn_800A8774(fn_800A8E98(*(void**)(lbl_6_bss_260 + 0x4C), a6,
                                lbl_802A2D0C.unk06 != 1),
                    3);
    }
    fn_800A8DA8(0);
}
