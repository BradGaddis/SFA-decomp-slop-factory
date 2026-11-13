#include "types.h"

__declspec(section ".data") extern f32 lbl_17_rodata_C0;
__declspec(section ".data") extern f32 lbl_17_rodata_10C;
__declspec(section ".data") extern f32 lbl_17_rodata_144;
__declspec(section ".data") extern f32 lbl_17_rodata_148;
__declspec(section ".data") extern f32 lbl_17_rodata_154;
__declspec(section ".data") extern f32 lbl_17_rodata_168;
__declspec(section ".data") extern f32 lbl_17_rodata_16C;
__declspec(section ".data") extern f32 lbl_17_rodata_170;
extern f32 lbl_80385B00;

f32 fn_8015ECE4(void *);
f32 fn_8003C370(f32, f32, f32, f32, f32);
void fn_8015E904(void *, void *);
void fn_8015E8DC(void *, void *, f32);

void fn_17_397C(u8 *p, s32 arg1) {
    f32 a[3];
    f32 b[3];
    f32 fy;
    f32 fz;
    f32 r;
    f32 lim;

    fy = *(f32*)(p + 0x138);
    fz = -*(f32*)(p + 0x134);
    if (arg1 == 0) {
        a[2] = lbl_17_rodata_C0;
        a[0] = fz - *(f32*)(p + 0x100);
        a[1] = fy - *(f32*)(p + 0x104);
        r = fn_8003C370(lbl_17_rodata_10C, lbl_17_rodata_144, lbl_17_rodata_148,
                        lbl_17_rodata_148, fn_8015ECE4(a));
        if (r > lbl_17_rodata_C0) {
            lim = lbl_17_rodata_168 * lbl_80385B00;
            if (r > lim) {
            } else {
                lim = r;
            }
            fn_8015E904(a, a);
            fn_8015E8DC(a, a, lim);
            *(f32*)(p + 0x100) = *(f32*)(p + 0x100) + a[0];
            *(f32*)(p + 0x104) = *(f32*)(p + 0x104) + a[1];
        }
    } else {
        b[2] = lbl_17_rodata_C0;
        b[0] = fz - *(f32*)(p + 0x100);
        b[1] = fy - *(f32*)(p + 0x104);
        /* add `extern f32 fn_8003C370(s32);` at file scope if retail shows a bare `bl` with no conversion */
        r = fn_8003C370(lbl_17_rodata_C0, lbl_17_rodata_144, lbl_17_rodata_16C,
                        lbl_17_rodata_154, fn_8015ECE4(b));
        if (r > lbl_17_rodata_C0) {
            lim = lbl_17_rodata_170 * lbl_80385B00;
            if (r > lim) {
            } else {
                lim = r;
            }
            fn_8015E904(b, b);
            fn_8015E8DC(b, b, lim);
            *(f32*)(p + 0x100) = *(f32*)(p + 0x100) + b[0];
            *(f32*)(p + 0x104) = *(f32*)(p + 0x104) + b[1];
        }
    }
}
