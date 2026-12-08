#include "types.h"

extern u8 *lbl_6_bss_260;
__declspec(section ".data") extern M2C_UNK lbl_6_data_5DC;
__declspec(section ".data") extern f32 lbl_6_rodata_510;
__declspec(section ".data") extern f32 lbl_6_rodata_514;
__declspec(section ".data") extern f32 lbl_6_rodata_57C;
__declspec(section ".data") extern f32 lbl_6_rodata_738;
extern M2C_UNK lbl_8029E460;

extern s32 fn_801F6038(s32);
extern void fn_800A1160(s32, s32, s32, f32);

#define ZSTEP(k)                                                  \
    a = idx + (k);                                                \
    s = a >> 0x1FU;                                               \
    r = (a << 0x1D) - s;                                          \
    idx = (s32)(__rlwinm(r, 3, 0, 31)) + s;

#define SEEK(k, lim)                                              \
    n = 0;                                                        \
    for (;;) {                                                    \
        if (((s8 *) &lbl_8029E460)[0xBA + idx] != 0) {            \
            ret = fn_801F6038(lim);                               \
            n = n + 1;                                            \
            if (!(n < ret)) {                                     \
                break;                                            \
            }                                                     \
        }                                                         \
        ZSTEP(k)                                                  \
    }

void fn_6_AD04(s32 arg0, s32 arg1, f32 farg0) {
    f32 f;
    s32 i;
    s32 t29;
    s32 t28;
    s32 idx;
    s32 sel;
    s32 n;
    s32 off;
    s32 ret;
    u32 a;
    u32 b;
    u32 s;
    u32 r;
    u32 v;

    if ((lbl_6_bss_260[0x50] == 0x40) || (lbl_6_bss_260[0x50] == 0x41)) {
        farg0 = farg0 * lbl_6_rodata_57C;
    }
    a = arg0 + 7;
    b = arg0 + 9;
    s = a >> 0x1FU;
    r = (a << 0x1D) - s;
    t29 = (s32)(__rlwinm(r, 3, 0, 31)) + s;
    s = b >> 0x1FU;
    r = (b << 0x1D) - s;
    t28 = (s32)(__rlwinm(r, 3, 0, 31)) + s;
    off = arg1 - 0x9A;
    i = 0;
    do {
        switch (i) {
        case 0:
            if (arg1 > 0) {
                f = (farg0 * (f32) arg1) / lbl_6_rodata_738;
            } else {
                f = lbl_6_rodata_514;
            }
            idx = t29;
            SEEK(7, -2)
            sel = idx;
            break;
        case 1:
            if (arg1 < 0) {
                f = farg0 * (lbl_6_rodata_510 + ((f32) arg1 / lbl_6_rodata_738));
            } else {
                f = farg0;
            }
            idx = t29;
            SEEK(7, -1)
            sel = idx;
            break;
        case 2:
            f = farg0;
            idx = arg0;
            sel = idx;
            break;
        case 3:
            if (arg1 > 0) {
                f = farg0 * (lbl_6_rodata_510 - (cv(arg1) / lbl_6_rodata_738));
            } else {
                f = farg0;
            }
            idx = t28;
            SEEK(9, 1)
            sel = idx;
            break;
        default:
            if (arg1 < 0) {
                f = farg0 * (-(f32) arg1 / lbl_6_rodata_738);
            } else {
                f = lbl_6_rodata_514;
            }
            idx = t28;
            SEEK(9, 2)
            sel = idx;
            break;
        }
        v = *(u32 *) ((u8 *) &lbl_6_data_5DC + (sel * 0xC) + 4);
        fn_800A1160((s32) v, off, 0x60, f);
        i = i + 1;
        off += 0xC2;
    } while (i < 5);
}
