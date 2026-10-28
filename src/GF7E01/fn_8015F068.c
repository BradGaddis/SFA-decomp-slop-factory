#include "types.h"

extern f32 lbl_8026A928[];
extern const f32 lbl_8038ABC8;

f32 fn_8015F068(u32 x) {
    u16 idx = x & 0x3FFF;

    switch ((x >> 14) & 3) {
    case 0:
        return lbl_8026A928[idx];
    case 1:
        return lbl_8026A928[0x4000 - idx];
    case 2:
        return -lbl_8026A928[idx];
    case 3:
        return -lbl_8026A928[0x4000 - idx];
    }
    return lbl_8038ABC8;
}
