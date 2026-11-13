#include "types.h"

extern u32 fn_8001DB04(s32);
extern void fn_8015E8A8(void *, void *, void *);
extern f32 fn_8015ECE4(void *);
extern u32 fn_8015E904(void *, void *);
extern u32 fn_8015F1BC(f32, f32);
extern f32 fn_80061F84(void *, void *, void *, s32, s32, f32, f32);
extern const f32 lbl_11_rodata_1680;
extern const f32 lbl_11_rodata_168C;
extern const f32 lbl_11_rodata_1690;
extern const f32 lbl_11_rodata_1694;

f32 fn_11_418AC(u8 *arg0, u8 *arg1, f32 farg0, u32 arg2, s32 arg3) {
    u8 buf[0x50] __attribute__((aligned(16)));
    u8 *p;
    f32 t;
    f32 f0;
    u16 d;
    u32 flag;
    f32 res;

    p = (u8 *)fn_8001DB04(0);
    if (p == NULL) {
        return lbl_11_rodata_1690;
    }
    fn_8015E8A8(buf + 0x20, p + 0x80, arg0);
    t = fn_8015ECE4(buf + 0x20);
    if (lbl_11_rodata_1680 == t) {
        return lbl_11_rodata_1680;
    }
    d = (u16)(fn_8015F1BC(*(f32 *)(buf + 0x20), *(f32 *)(buf + 0x28)) - *(s32 *)(arg1 + 4));
    if ((s32)d < arg3 / 2 || (s32)d > (s32)(u16)(-arg3 / 2)) {
        flag = 1;
    } else {
        return lbl_11_rodata_1690;
    }
    *(f32 *)(buf + 0x10) = *(f32 *)(p + 0x80);
    f0 = *(f32 *)(p + 0x84);
    *(f32 *)(buf + 0x14) = f0;
    *(f32 *)(buf + 0x18) = *(f32 *)(p + 0x88);
    if (*(u8 *)(p + 4) == 7) {
        *(f32 *)(buf + 0x14) = f0 + lbl_11_rodata_1694;
    } else {
        *(f32 *)(buf + 0x14) = f0 + lbl_11_rodata_168C;
    }
    fn_8015E8A8(buf + 0x20, buf + 0x10, arg0);
    if (lbl_11_rodata_1680 == fn_8015ECE4(buf + 0x20)) {
        return lbl_11_rodata_1680;
    }
    fn_8015E904(buf + 0x20, buf + 0x20);
    *(f32 *)(buf + 0x10) = *(f32 *)(arg0 + 0);
    f0 = *(f32 *)(arg0 + 4);
    *(f32 *)(buf + 0x14) = f0;
    *(f32 *)(buf + 0x18) = *(f32 *)(arg0 + 8);
    *(f32 *)(buf + 0x14) = f0 + lbl_11_rodata_168C;
    if (t > farg0) {
        return lbl_11_rodata_1690;
    }
    res = fn_80061F84(buf + 0x10, buf + 0x20, buf + 0x30, 0, 0x20, lbl_11_rodata_168C, t);
    if (res > lbl_11_rodata_1680) {
        flag = 0;
    }
    if (flag != 1) {
        return lbl_11_rodata_1690;
    }
    return t;
}
