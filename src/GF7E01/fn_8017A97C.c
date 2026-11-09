#include "types.h"

extern u32 lbl_80386AA4;
extern u32 lbl_803869E0;
extern u32 lbl_80386AAC;
extern u32 lbl_80386AB0;

extern u32 fn_8017C434(u32, u32);
extern u32 fn_8017D7F8(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);

u32 fn_8017A97C(u32 id) {
    u32 base;
    u32 res;
    u32 info;
    u32 desc;
    u32 fmt;
    u32 flag;
    u32 extra;
    u32 size;
    u32 h;
    u32 w;

    if (id == 0xFFFFFFF0U) {
        lbl_80386AAC = 2;
    }
    if (id != 0xFFFFFFF0U) {
        lbl_80386AB0 = 2;
    }
    base = lbl_80386AA4;
    if (id >= 0xFFFFFFF0U) {
        res = fn_8017C434(M2C_FIELD(base, u32 *, 0x10) + 0x90, id);
    } else {
        res = fn_8017C434(M2C_FIELD(base, u32 *, 8) + 0x90, id);
    }
    if (res == 0) {
        res = base + 0x14;
    }
    desc = ((u32 (*)(u32)) M2C_FIELD(M2C_FIELD(res, u32 *, 0), u32 *, 0x24))(res);
    if (desc == 0) {
        return 1;
    }
    info = lbl_803869E0;
    if (M2C_FIELD(info, u8 *, 0x19) != 0) {
        fmt = 4;
        flag = 1;
    } else {
        fmt = 6;
        flag = 3;
    }
    if (fmt == 9) {
        extra = 0x200;
    } else if (fmt == 8) {
        extra = 0x20;
    } else {
        extra = (fmt == 10) ? 0x8000 : 0;
    }
    h = M2C_FIELD(info, u16 *, 6);
    w = M2C_FIELD(info, u16 *, 4);
    switch (fmt) {
    case 3:
    case 4:
    case 5:
        size = (((w + 3) >> 2) * ((h + 3) >> 2)) << 5;
        break;
    case 6:
        size = (((w + 3) >> 2) * ((h + 3) >> 2)) << 6;
        break;
    case 14:
        size = (((w + 7) >> 3) * ((h + 7) >> 3)) << 5;
        break;
    case 0:
    case 8:
        size = (((w + 7) >> 3) * ((h + 7) >> 3)) << 5;
        break;
    case 1:
    case 2:
    case 9:
        size = (((w + 7) >> 3) * ((h + 3) >> 2)) << 5;
        break;
    case 10:
        size = (((w + 3) >> 2) * ((h + 3) >> 2)) << 5;
        break;
    default:
        size = 0xFFFFFFFFU;
        break;
    }
    M2C_FIELD(fn_8017D7F8(lbl_80386AA4, id, fmt, 0xFFFFFFFFU, w, h, 0, 0, size, extra), u32 *, 8) = flag;
    return 1;
}
