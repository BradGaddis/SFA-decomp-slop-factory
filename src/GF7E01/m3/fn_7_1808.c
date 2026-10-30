#include "types.h"

extern u8 lbl_7_bss_4;
extern u8 lbl_802995E0;
extern u8 lbl_802B2900[];
extern const f32 lbl_7_rodata_90[];
extern const f32 lbl_7_rodata_94[];
extern const f32 lbl_7_rodata_98[];
extern void fn_801803D0(u32, f32, f32, f32);
extern void fn_8_4E5C(void *);
extern void fn_8017B3E8(s32);
extern u32 fn_8009F818(s32, s32);
extern void fn_8018D130(void);
extern void fn_80160030(void *);
extern void fn_8003CE84(void *, u32);
extern void fn_8003CFD0(void *, u32);
extern void fn_800A7204(void);

void fn_7_1808(u8 *arg0)
{
    s8 v = *(s8 *)(arg0 + 0xA4);
    u32 r;

    if (v != 3)
        lbl_7_bss_4 = v;
    *(u8 *)(&lbl_802995E0 + 0x1C) = *(u8 *)(arg0 + 0xA4);
    fn_801803D0(0x1555, lbl_7_rodata_90[0], lbl_7_rodata_94[0],
                lbl_7_rodata_98[0]);
    if (*(u32 *)(arg0 + 0x3C) != 0) {
        fn_8_4E5C(*(void **)(arg0 + 0x3C));
        *(u32 *)(arg0 + 0x3C) = 0;
    }
    fn_8017B3E8(0xFA);
    r = fn_8009F818(*(s32 *)(arg0 + 0x48), 2);
    if (r >= 1)
        fn_8018D130();
    fn_80160030(*(void **)(arg0 + 0x204));
    fn_80160030(*(void **)(arg0 + 0x208));
    fn_80160030(*(void **)(arg0 + 0x200));
    fn_80160030(*(void **)(arg0 + 0x40));
    fn_80160030(*(void **)(arg0 + 0x38));
    fn_8003CE84(lbl_802B2900, *(u32 *)(arg0 + 0x54));
    fn_8003CFD0(lbl_802B2900, *(u32 *)(arg0 + 0x54));
    fn_8003CE84(lbl_802B2900, *(u32 *)(arg0 + 0x64));
    fn_8003CFD0(lbl_802B2900, *(u32 *)(arg0 + 0x64));
    fn_8003CE84(lbl_802B2900, *(u32 *)(arg0 + 0x68));
    fn_8003CFD0(lbl_802B2900, *(u32 *)(arg0 + 0x68));
    fn_800A7204();
}
