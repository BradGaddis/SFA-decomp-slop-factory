#include "types.h"

extern f32 lbl_8026A928[];
extern const f32 lbl_8038ABC8;

f32 fn_8015EFD0(s32 v)
{
    u32 sel = (v >> 14) & 3;
    u32 idx = v & 0x3FFF;

    switch (sel) {
    case 0:
        return lbl_8026A928[0x4000 - idx];
    case 1:
        return -lbl_8026A928[(u16)idx];
    case 2:
        return -lbl_8026A928[0x4000 - idx];
    case 3:
        return lbl_8026A928[(u16)idx];
    }
    return lbl_8038ABC8;
}
