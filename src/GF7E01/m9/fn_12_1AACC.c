#include "types.h"

extern u8 lbl_802B2900[];
extern f32 lbl_12_rodata_AC8;
extern const f32 lbl_12_rodata_ACC;
extern void fn_80123974(void *, void *, u32);
extern u32 fn_80108CD8(s32, s32);
extern s32 fn_80108DA4(s32);
extern void fn_8003CFD0(void *, void *);
extern void fn_800D335C(void *, void *, u32, u32, void *, void *, u32, u32, f32);
extern void fn_800D1A60(void *, s16);

typedef struct { u32 unk00; u32 unk04; } Pair;

void fn_12_1AACC(u8 *arg0, u8 *arg1) {
    s16 arr[3];
    Pair out;
    Pair d;
    f32 vec[3];
    f32 f;
    u16 v;
    u8 b;

    *(u16 *) (arg0 + 0x100) = 0x9000;
    *(f32 *) (arg0 + 0x80) = *(f32 *) (arg1 + 0x10);
    *(f32 *) (arg0 + 0x84) = *(f32 *) (arg1 + 0x14);
    *(f32 *) (arg0 + 0x88) = *(f32 *) (arg1 + 0x18);
    *(u32 *) (arg0 + 0x90) = *(u32 *) (arg1 + 0x20);
    *(u32 *) (arg0 + 0x94) = *(u32 *) (arg1 + 0x24);
    *(u32 *) (arg0 + 0x98) = *(u32 *) (arg1 + 0x28);
    *(f32 *) (arg0 + 0x150) = *(f32 *) (arg1 + 0x10);
    *(f32 *) (arg0 + 0x154) = *(f32 *) (arg1 + 0x14);
    *(f32 *) (arg0 + 0x158) = *(f32 *) (arg1 + 0x18);
    *(u32 *) (arg0 + 0x160) = *(u32 *) (arg1 + 0x20);
    *(u32 *) (arg0 + 0x164) = *(u32 *) (arg1 + 0x24);
    *(u32 *) (arg0 + 0x168) = *(u32 *) (arg1 + 0x28);
    *(u8 *) (arg0 + 0xAC) = 2;
    fn_80123974((void *) (arg0 + 0x120), (void *) (arg0 + 0x90), *(u8 *) (arg0 + 0xAC));
    f = lbl_12_rodata_AC8;
    *(f32 *) (arg0 + 0x11C) = f;
    *(u32 *) (arg0 + 0x264) = 0;
    *(f32 *) (arg0 + 0x19C) = f;
    if (*(u8 *) (arg1 + 0x31) & 0xF) {
        *(u8 *) (arg0 + 0x26C) = 0;
    } else {
        *(u8 *) (arg0 + 0x26C) = 1;
    }
    *(u8 *) (arg0 + 0x258) = (u8) ((*(u8 *) (arg1 + 0x30) >> 6) & 3);
    if (*(u8 *) (arg0 + 0x258) != 0) {
        v = *(u16 *) (arg1 + 0x30);
        *(u8 *) (arg0 + 0x259) = (u8) ((v >> 4) & 0xFF);
        *(u8 *) (arg0 + 0x25B) = 0;
        *(f32 *) (arg0 + 0x25C) = lbl_12_rodata_ACC;
        *(u32 *) (arg0 + 0x260) = fn_80108CD8(*(u8 *) (arg0 + 0x259), *(u8 *) (arg0 + 0x25B));
        *(u8 *) (arg0 + 0x25A) = fn_80108DA4(*(u8 *) (arg0 + 0x259));
        if (*(u32 *) (arg0 + 0x260) == 0) {
            fn_8003CFD0(lbl_802B2900, arg0);
            return;
        }
    }
    b = *(u8 *) (arg1 + 0x32);
    if (b != 0) {
        *(s16 *) (arg0 + 0xE4) = (s16) (b * 100);
    } else {
        *(s16 *) (arg0 + 0xE4) = 1;
    }
    arr[0] = (s16) *(u32 *) (arg1 + 0x20);
    arr[1] = (s16) *(u32 *) (arg1 + 0x24);
    arr[2] = (s16) *(u32 *) (arg1 + 0x28);
    if (*(s8 *) (arg0 + 0x26C) != 0) {
        vec[0] = *(f32 *) (arg1 + 0x10);
        vec[1] = *(f32 *) (arg1 + 0x14);
        vec[2] = *(f32 *) (arg1 + 0x18);
        fn_800D335C(&out, (void *) (arg0 + 0x270), 0, 0x19F, vec, arr, 4, 1, lbl_12_rodata_AC8);
        d = *(Pair *) (arg0 + 0x270);
        fn_800D1A60(&d, (s16) *(u8 *) (arg0 + 0x259));
    }
}
