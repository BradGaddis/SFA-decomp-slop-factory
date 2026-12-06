#include "types.h"

extern void memset(void *, s32, u32);
extern void fn_8003CE84(void *, void *);
extern void fn_8003CFD0(void *, void *);
extern s32 fn_80025494(void *, s32);
extern void fn_800D335C(u32 *, u32 *, s32, s32, u32, s32, s32, s32, f32);
extern void fn_800D32DC(u64 *, s32, f32, f32);

__declspec(section ".data") extern u8 lbl_17_bss_270;
__declspec(section ".data") extern const f32 lbl_17_rodata_13C;
__declspec(section ".data") extern const f32 lbl_17_rodata_1AC;
__declspec(section ".data") extern const f32 lbl_17_rodata_1B0;
__declspec(section ".data") extern const f32 lbl_17_rodata_1B4;
__declspec(section ".data") extern const f32 lbl_17_rodata_F4;
extern u8 lbl_802B2900;

void fn_17_53A4(u8 *arg0)
{
    u32 sp10;
    s32 sp8[2];

    *(f32 *) (arg0 + 0x88) = *(f32 *) (arg0 + 0x88) - lbl_17_rodata_1AC;
    if (*(f32 *) (arg0 + 0x88) < lbl_17_rodata_1B0) {
        fn_8003CE84(&lbl_802B2900, arg0);
        fn_8003CFD0(&lbl_802B2900, arg0);
        return;
    }
    memset(&lbl_17_bss_270, 0, 0x2C);
    *(void **) (&lbl_17_bss_270) = arg0;
    *(s32 *) (&lbl_17_bss_270 + 0x24) = 0x2F0;
    *(s8 *) (&lbl_17_bss_270 + 0x20) = 1;
    *(f32 *) (&lbl_17_bss_270 + 4) = *(f32 *) (arg0 + 0x80);
    *(f32 *) (&lbl_17_bss_270 + 8) = *(f32 *) (arg0 + 0x84);
    *(f32 *) (&lbl_17_bss_270 + 0xC) = *(f32 *) (arg0 + 0x88);
    *(f32 *) (&lbl_17_bss_270 + 0x10) = lbl_17_rodata_1AC;
    *(s16 *) (&lbl_17_bss_270 + 0x28) = 0x41;
    *(s8 *) (&lbl_17_bss_270 + 0x2A) = 5;
    if (fn_80025494(&lbl_17_bss_270, 0x41) != 0) {
        s32 sp18[2];
        sp18[0] = 0;
        sp18[1] = -1;
        fn_800D335C(&sp10, (u32 *) sp18, 0, 0xE2, *(s32 *) (arg0 + 0x100) + 0x140,
                    0, 0, 1, lbl_17_rodata_13C);
        sp8[0] = sp18[0];
        sp8[1] = sp18[1];
        fn_800D32DC((u64 *) sp8, 0, lbl_17_rodata_1B4, lbl_17_rodata_F4);
        fn_8003CE84(&lbl_802B2900, arg0);
        fn_8003CFD0(&lbl_802B2900, arg0);
    }
}
