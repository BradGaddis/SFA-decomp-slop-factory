#include "types.h"
extern u8 lbl_8_data_128C[];
extern u8 lbl_8_data_1334[];
extern u8 lbl_8_data_1900[];
extern const f64 lbl_8_rodata_4F0[];

extern u8 *fn_8_4AB4(u32);
extern void fn_8_7634(void *, void *);

void fn_8_323F8(void *a0, u8 *a1, s32 flag) {
    u8 *o = *(u8 **) (a1 + 0x2C);
    u8 *obj = (*(u8 *(**)(u8 *)) (*(u8 **) o + 0x28))(o);
    u8 *p;
    u8 *q;
    s32 r;

    if (flag == 0) {
        p = fn_8_4AB4(0x10);
        if (p != 0) {
            *(u8 **) p = lbl_8_data_1334;
            *(u8 **) p = lbl_8_data_128C;
            *(u32 *) (p + 4) = 0;
            *(u8 **) p = lbl_8_data_1900;
            *(f64 *) (p + 8) = (f64) *(f32 *) (obj + 0x7C);
        }
        fn_8_7634(a0, p);
        return;
    }
    q = *(u8 **) (a1 + 0x34);
    q = *(u8 **) q;
    r = (*(s32 (**)(u8 *)) (*(u8 **) q + 0x60))(q);
    *(f32 *) (obj + 0x7C) = (f32) r;
    fn_8_7634(a0, 0);
}
