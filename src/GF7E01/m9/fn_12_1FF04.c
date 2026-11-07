#include "types.h"

extern const f32 lbl_12_rodata_D54;
extern const f32 lbl_12_rodata_D58;

extern s32 fn_8001EEC0(const void *);
extern void fn_80091E9C(s32, s32, s32, f32, f32, s32);
extern void fn_800EB088(void *, u8, s32, s32);

s32 fn_12_1FF04(u8 *self, const u8 *arg, u8 *p) {
    u8 *q;
    s32 n;

    q = *(u8 **) (self + 0x10);
    if (arg[0x2A] == 5) {
        return 0;
    }
    n = fn_8001EEC0(arg);
    if (*(s16 *) (self + 0xDE) > 0) {
        *(u16 *) (self + 0xE2) += n;
        *(s16 *) (self + 0xDE) -= n;
        fn_80091E9C(0x36, 0, 0, lbl_12_rodata_D54, lbl_12_rodata_D58, 0);
        fn_800EB088(p + 8, arg[0x2A], 5, 0);
        *(f32 *) (self + 0xE8) = lbl_12_rodata_D54;
        if (*(s16 *) (self + 0xDE) <= 0) {
            *(s16 *) (self + 0xDE) = 0;
        }
        *(u32 *) (q + 0x194) = 0;
    }
    return 0;
}
