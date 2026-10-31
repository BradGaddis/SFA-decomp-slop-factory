#include "types.h"

__declspec(section ".rodata") extern const f32 lbl_4_rodata_88;
__declspec(section ".data") extern u32 lbl_80385AF4;
extern f32 lbl_4_bss_260;
extern u32 lbl_4_bss_268;
extern u8 lbl_802A2B60[];
extern u8 lbl_802B2900;

extern void fn_80177900(u32, u32);
extern u8 *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_4_40DC();
extern void fn_801263D0(s32, u32);
extern void fn_4_A20();
extern void fn_4_9C0();
extern void fn_4_978();

u8 *fn_4_864(u8 *p) {
    s32 i;

    lbl_80385AF4 = 0x1E;
    lbl_4_bss_268 = 0;
    lbl_4_bss_260 = lbl_4_rodata_88;
    fn_80177900(3, 1);
    *(u32 *)(lbl_802A2B60 + 0x178) = 0;
    lbl_802A2B60[0x14C] = 0;
    if ((p = fn_8003D1D4(&lbl_802B2900, p, -1, 0x58)) != 0) {
        fn_4_40DC();
        for (i = 0; i < 4; i++) {
            fn_801263D0(i, lbl_802A2B60[i * 7 + 0x125]);
        }
        *(u32 *)(p + 0x40) = 0;
        *(u32 *)(p + 0x44) = 0;
        *(u32 *)(p + 0x20) = (u32)fn_4_A20;
        *(u32 *)(p + 0x24) = (u32)fn_4_9C0;
        *(u32 *)(p + 0x28) = (u32)fn_4_978;
        *(u32 *)(p + 0x34) = 0;
        *(u32 *)(p + 0x38) = 0;
    }
    return p;
}
