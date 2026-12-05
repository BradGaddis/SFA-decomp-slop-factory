#include "types.h"

extern u32 lbl_80386A7C;
extern void fn_80185370(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void fn_801855BC(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

s32 fn_8016B1E8(void *arg0, void (*arg1)(void *)) {
    u8 *p = (u8 *)arg0;
    s32 idx;
    s32 val;
    s32 sp8;
    s32 spC;
    s32 sp10;
    s32 sp14;
    u32 *p32;
    u8 *p88;

    idx = *(s32 *)(p + 0x70);
    ((s32 *)(p + 0xB4))[idx] = *(s32 *)(p + 0x0);
    val = *(s32 *)(p + 0x04);
    *(s32 *)(p + 0x04) = val + 1;
    idx = *(s32 *)(p + 0x70);
    ((s32 *)(p + 0x104))[idx] = val;

    if (*(s32 *)(p + 0x08) != 0) {
        idx = *(s32 *)(p + 0x70);
        ((s32 *)(p + 0x154))[idx] = 4;
        p32 = *(u32 **)(p + 0x88);
        if (((p32[0] & 0x8000000F) + 0x80000000) == 3U) {
            u32 t = *(u32 *)(*(u8 **)(p + 0x8C) + 0x10);
            sp8 = 1;
            spC = 0;
            fn_80185370(*(s32 *)(p + 0x70), 0xF, 8, 0xA, 0xF, 0, 0, (s32)((t >> 26) & 3), sp8, spC);
        } else {
            sp8 = 1;
            spC = 0;
            fn_80185370(*(s32 *)(p + 0x70), 0xF, 8, 0xA, 0xF, 0, 0, (s32)lbl_80386A7C, sp8, spC);
        }
        if (*(u32 *)(p + 0x0C) != 0U) {
            sp8 = 1;
            spC = 0;
            sp10 = 0;
            sp14 = 0;
            fn_801855BC(*(s32 *)(p + 0x70), 7, 4, 5, 7, 0, 0, 0, sp8, spC, sp10, sp14);
        } else {
            sp8 = 1;
            spC = 0;
            sp10 = 0;
            sp14 = 0;
            fn_801855BC(*(s32 *)(p + 0x70), 7, 7, 7, 6, 0, 0, 0, sp8, spC, sp10, sp14);
        }
    } else {
        idx = *(s32 *)(p + 0x70);
        ((s32 *)(p + 0x154))[idx] = 0xFF;
        idx = *(s32 *)(p + 0x70);
        if (idx == 0) {
            sp8 = 1;
            spC = 0;
            fn_80185370(idx, 0xF, 0xF, 0xF, 8, 0, 0, 0, sp8, spC);
            sp8 = 1;
            spC = 0;
            sp10 = 0;
            sp14 = 0;
            fn_801855BC(*(s32 *)(p + 0x70), 7, 7, 7, 4, 0, 0, 0, sp8, spC, sp10, sp14);
        } else {
            p88 = *(u8 **)(p + 0x88);
            if (p88[0x1E] == 0xFF) {
                sp8 = 1;
                spC = 0;
                fn_80185370(idx, 0, 8, 9, 0xF, 0, 0, 0, sp8, spC);
                sp8 = 1;
                spC = 0;
                sp10 = 0;
                sp14 = 0;
                fn_801855BC(*(s32 *)(p + 0x70), 7, 7, 7, 0, 0, 0, 0, sp8, spC, sp10, sp14);
            } else {
                u8 b1a = p88[0x1A];
                u8 b1b = p88[0x1B];
                u8 b1c = p88[0x1C];
                u8 b1d = p88[0x1D];
                u32 v = ((u32)b1a << 24) | ((u32)b1b << 16) | ((u32)b1c << 8) | (u32)b1d;
                if ((v + 0xF0F80000) == 0x10FU) {
                    sp8 = 1;
                    spC = 0;
                    fn_80185370(idx, 0xF, 8, 0, 0xF, 0, 0, 0, sp8, spC);
                    sp8 = 1;
                    spC = 0;
                    sp10 = 0;
                    sp14 = 0;
                    fn_801855BC(*(s32 *)(p + 0x70), 7, 7, 7, 6, 0, 0, 0, sp8, spC, sp10, sp14);
                } else {
                    sp8 = 1;
                    spC = 0;
                    fn_80185370(idx, (s32)b1a, (s32)b1b, (s32)b1c, (s32)b1d, (s32)p88[0x1E], 0, 0, sp8, spC);
                    sp8 = 1;
                    spC = 0;
                    sp10 = 0;
                    sp14 = 0;
                    fn_801855BC(*(s32 *)(p + 0x70), 7, 7, 7, 0, 0, 0, 0, sp8, spC, sp10, sp14);
                }
            }
        }
    }

    arg1(arg0);
    *(s32 *)(p + 0x00) = *(s32 *)(p + 0x00) + 1;
    idx = *(s32 *)(p + 0x70);
    *(s32 *)(p + 0x70) = idx + 1;
    return idx;
}
