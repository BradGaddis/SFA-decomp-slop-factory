#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

__declspec(section ".data") extern f32 lbl_17_rodata_144;
__declspec(section ".data") extern f32 lbl_17_rodata_14C;
__declspec(section ".data") extern f32 lbl_17_rodata_150;
__declspec(section ".data") extern f32 lbl_17_rodata_154;
__declspec(section ".data") extern f32 lbl_17_rodata_158;
__declspec(section ".data") extern f32 lbl_17_rodata_C0;
__declspec(section ".data") extern f32 lbl_17_rodata_E0;
__declspec(section ".data") extern f32 lbl_17_rodata_E4;
__declspec(section ".data") extern f32 lbl_17_rodata_E8;
extern f32 lbl_80385B00;

f32 fn_8015F068(s32, s32, f32);
f32 fn_8015EFD0(s32, void *, f32);
f32 fn_8015ECE4(void *);
void fn_8015E904(void *, void *);
void fn_8015E8DC(f32, void *, void *);
f32 fn_8003C370(f32, f32, f32, f32, f32);

void fn_17_370C(void *arg0, s32 arg1) {
    Vec v0Arr[2];ec v0Arr[1];
    f32 t31;
    f32 d0;
    f32 lx;
    f32 s;
    s32 idx;

    s = lbl_17_rodata_E0 * (lbl_17_rodata_E4 * (f32) M2C_FIELD(arg0, u8 *, 0x176));
    idx = (s32) (s / lbl_17_rodata_E8);
    s = fn_8015F068(idx, arg1, s);
    t31 = -M2C_FIELD(arg0, f32 *, 0x134) - (lbl_17_rodata_14C * s);
    d0 = M2C_FIELD(arg0, f32 *, 0x138) - (lbl_17_rodata_14C * fn_8015EFD0(idx, &lbl_17_rodata_14C, s));
    if (arg1 == 0) {
        v0Arr[0].y = d0 - M2C_FIELD(arg0, f32 *, 0x104);
        v0Arr[0].x = t31 - M2C_FIELD(arg0, f32 *, 0x100);
        v0Arr[0].z = lbl_17_rodata_C0;
        s = fn_8003C370(lbl_17_rodata_C0, lbl_17_rodata_144, lbl_17_rodata_150,
                        lbl_17_rodata_154, fn_8015ECE4(&v0Arr[0]));
        if (lbl_17_rodata_C0 < s) {
            lx = lbl_17_rodata_158 * lbl_80385B00;
            if (lx > s) {
            } else {
                lx = s;
            }
            fn_8015E904(&v0Arr[0], &v0Arr[0]);
            fn_8015E8DC(lx, &v0Arr[0], &v0Arr[0]);
            M2C_FIELD(arg0, f32 *, 0x100) += v0Arr[0].x;
            M2C_FIELD(arg0, f32 *, 0x104) += v0Arr[0].y;
        }
    } else {
        v0Arr[1].y = d0 - M2C_FIELD(arg0, f32 *, 0x104);
        v0Arr[1].x = t31 - M2C_FIELD(arg0, f32 *, 0x100);
        v0Arr[1].z = lbl_17_rodata_C0;
        s = fn_8003C370(lbl_17_rodata_14C, lbl_17_rodata_144, lbl_17_rodata_150,
                        lbl_17_rodata_154, fn_8015ECE4(&v0Arr[1]));
        if (s > lbl_17_rodata_C0) {
            lx = lbl_17_rodata_158 * lbl_80385B00;
            if (lx > s) {
            } else {
                lx = s;
            }
            fn_8015E904(&v0Arr[1], &v0Arr[1]);
            fn_8015E8DC(lx, &v0Arr[1], &v0Arr[1]);
            M2C_FIELD(arg0, f32 *, 0x100) += v0Arr[1].x;
            M2C_FIELD(arg0, f32 *, 0x104) += v0Arr[1].y;
        }
    }
}
