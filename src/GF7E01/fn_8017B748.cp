#include "types.h"

extern "C" {

class CVirt {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual u32 v1C();
};

extern s32 lbl_80386AA0;
extern void *lbl_80386AA4;

extern u32 fn_8017C434(void *, u32);
extern u32 fn_8017C340(void *, u32);
extern void *fn_8017D7F8(void *, u32, u32, s32, u32, u32, u32, u32, s32, s32);
extern void fn_8017DD58(void *, u32, u32, u32, u32, u32);
extern void fn_8017E0C0(void *, u32, u32);

u32 fn_8017B748(u32 p, u32 w, u32 h, u32 mode, u32 mode2) {
    s32 sp8;
    s32 spC;
    s32 flag;
    s32 size;
    s32 total;
    u32 fmt;
    u32 fmt2;
    u32 sz;
    u8 *g;
    CVirt *o;

    if (p < 0x10000000) {
        p += lbl_80386AA0;
    }
    g = (u8 *) lbl_80386AA4;
    if (p >= 0xFFFFFFF0U) {
        o = (CVirt *) fn_8017C434((u8 *) *(void **) (g + 0x10) + 0x90, p);
    } else {
        o = (CVirt *) fn_8017C434((u8 *) *(void **) (g + 0x8) + 0x90, p);
    }
    if (!o) {
        o = (CVirt *) (g + 0x14);
    }
    if (!o->v1C()) {
        return 0;
    }
    flag = -1;
    switch (mode) {
    case 1:
        fmt = 4;
        break;
    case 2:
        fmt = 5;
        break;
    case 3:
        fmt = 6;
        break;
    case 4:
        fmt = 14;
        break;
    case 5:
        fmt = 8;
        break;
    case 6:
        fmt = 9;
        break;
    case 7:
        fmt = 10;
        break;
    case 10:
        fmt = 1;
        break;
    case 11:
        fmt = 3;
        break;
    case 12:
        fmt = 14;
        flag = 1;
        break;
    }
    if (fmt == 9) {
        size = 0x200;
    } else if (fmt == 8) {
        size = 0x20;
    } else {
        size = (fmt == 10) ? 0x8000 : 0;
    }
    switch (fmt) {
    case 3:
    case 4:
    case 5:
        total = (s32) ((((w + 3) >> 2) * ((h + 3) >> 2)) << 5);
        break;
    case 6:
        total = (s32) ((((w + 3) >> 2) * ((h + 3) >> 2)) << 6);
        break;
    case 14:
        total = (s32) ((((w + 7) >> 3) * ((h + 7) >> 3)) << 5);
        break;
    case 0:
    case 8:
        total = (s32) ((((w + 7) / 8) * ((h + 7) / 8)) << 5);
        break;
    case 1:
    case 2:
    case 9:
        total = (s32) ((((w + 7) >> 3) * ((h + 3) >> 2)) << 5);
        break;
    case 10:
        total = (s32) ((((w + 3) / 4) * ((h + 3) / 4)) << 5);
        break;
    default:
        total = -1;
        break;
    }
    sp8 = total;
    spC = size;
    g = (u8 *) fn_8017D7F8(lbl_80386AA4, p, fmt, -1, w, h, 0, 0, sp8, spC);
    *(u32 *) (g + 0x8) = mode;
    if ((u32) (flag + 0x10000) != 0xFFFFU) {
        *(u32 *) (g + 0x30) = flag;
    }
    *(u16 *) (g + 0x22) = (u16) ((mode >> 16) & 1);
    if (((u32) (mode - 5) <= 1U) || (mode == 7)) {
        g = (u8 *) lbl_80386AA4;
        o = (CVirt *) fn_8017C340((u8 *) *(void **) (g + 0xC) + 0x70, p);
        if (!o) {
            o = (CVirt *) (g + 0x4C);
        }
        if (!o->v1C()) {
            return 0;
        }
        switch (mode) {
        case 5:
            sz = 0x10;
            break;
        case 6:
            sz = 0x100;
            break;
        case 7:
            sz = 0x4000;
            break;
        }
        switch (mode2) {
        case 1:
            fmt2 = 1;
            break;
        case 2:
            fmt2 = 2;
            break;
        case 11:
            fmt2 = 0;
            break;
        }
        fn_8017DD58(lbl_80386AA4, p, fmt2, sz, 1, sz * 2);
        fn_8017E0C0(lbl_80386AA4, p, p);
    }
    return 1;
}

}
