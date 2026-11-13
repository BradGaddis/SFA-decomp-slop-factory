#include "types.h"

typedef struct S_fn_8_51B44_0 {
    u8 f_000;
    u8 pad_001[0x1F];
    u8 * f_020;
    u8 pad_024[0x94];
    u8 * f_0B8;
} S_fn_8_51B44_0;

extern "C" s32 fn_801EF7D0(void *, s32, s32, s32);
extern "C" void __ptmf_scall(s32, s32, s32);
extern "C" u8 lbl_8021C890[];
extern "C" u8 lbl_8_bss_4C1[];
extern "C" u8 lbl_8_data_2978[];

extern "C" void fn_8_51B44(S_fn_8_51B44_0 *arg0) {
    s32 sp10;
    s32 spC;
    s32 sp8;
    u8 *tbl = lbl_8_data_2978;
    u8 *t30 = arg0->f_0B8;
    u8 *t7 = arg0->f_020;
    u8 *t31 = (u8 *) (*(s32 *) t7 + *(s32 *) (t30 + 4));
    u32 idx = *(u32 *) (*(u8 **) (t7 + 0x20) + (*(s32 *) (t31 + 8) * 8));
    u8 *t6;

    if (*(s8 *) lbl_8_bss_4C1 == 0) {
        *(s32 *) (tbl + 0xFC) = *(s32 *) (tbl + 0xC0);
        *(s32 *) (tbl + 0x100) = *(s32 *) (tbl + 0xC4);
        *(s32 *) (tbl + 0x104) = *(s32 *) (tbl + 0xC8);
        *(s32 *) (tbl + 0x108) = *(s32 *) (tbl + 0xCC);
        *(s32 *) (tbl + 0x10C) = *(s32 *) (tbl + 0xD0);
        *(s32 *) (tbl + 0x110) = *(s32 *) (tbl + 0xD4);
        *(s32 *) (tbl + 0x114) = *(s32 *) (tbl + 0xD8);
        *(s32 *) (tbl + 0x118) = *(s32 *) (tbl + 0xDC);
        *(s32 *) (tbl + 0x11C) = *(s32 *) (tbl + 0xE0);
        *(s32 *) (tbl + 0x120) = *(s32 *) (tbl + 0xE4);
        *(s32 *) (tbl + 0x124) = *(s32 *) (tbl + 0xE8);
        *(s32 *) (tbl + 0x128) = *(s32 *) (tbl + 0xEC);
        *(s32 *) (tbl + 0x12C) = *(s32 *) (lbl_8021C890 + 0);
        *(s32 *) (tbl + 0x130) = *(s32 *) (lbl_8021C890 + 4);
        *(s32 *) (tbl + 0x134) = *(s32 *) (lbl_8021C890 + 8);
        *(s32 *) (tbl + 0x138) = *(s32 *) (tbl + 0xF0);
        *(s32 *) (tbl + 0x13C) = *(s32 *) (tbl + 0xF4);
        *(s32 *) (tbl + 0x140) = *(s32 *) (tbl + 0xF8);
        *lbl_8_bss_4C1 = 1;
    }
    t6 = tbl + 0xFC + idx * 0xC;
    sp8 = *(s32 *) (t6 + 0);
    spC = *(s32 *) (t6 + 4);
    sp10 = *(s32 *) (t6 + 8);
    if (fn_801EF7D0(&sp8, spC, sp8, (s32) t6) != 0) {
        __ptmf_scall((s32) arg0, (s32) t31, (s32) t30);
    }
    arg0->f_0B8 = t30 + 0x24;
}
