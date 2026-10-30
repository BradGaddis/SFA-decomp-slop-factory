#include "types.h"

extern f32 lbl_12_data_A80[];
extern void fn_80106DBC(s32 *, f32 *);
extern void fn_12_1D7C8(void *, void *, void *, void *, f32, f32, f32);

void fn_12_1D6F0(u8 *arg0) {
    s32 n;
    f32 sec;
    s32 i;
    u8 *e;

    *(f32 *) (arg0 + 0x3C) = *(f32 *) (arg0 + 0x38);
    fn_80106DBC(&n, &sec);
    *(f32 *) (arg0 + 0x38) = (f32) n + sec;
    e = (u8 *) lbl_12_data_A80;
    for (i = 0; i < 5; i++) {
        f32 f = *(f32 *) (e + 0x3C);

        if (f > *(f32 *) (arg0 + 0x3C) && f <= *(f32 *) (arg0 + 0x38)) {
            fn_12_1D7C8(arg0, e, e + 0xC, e + 0x12, f, *(f32 *) (e + 0x40),
                        *(f32 *) (e + 0x44));
        }
        e += 0x48;
    }
}
