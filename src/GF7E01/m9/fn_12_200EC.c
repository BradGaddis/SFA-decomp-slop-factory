#include "types.h"

extern const f32 lbl_12_rodata_D54;
extern const f32 lbl_12_rodata_D58;

extern s32 fn_8001EEC0(const void *);
extern void fn_80091E9C(s32, s32, s32, f32, f32, s32);
extern void fn_800EB088(void *, u8, s32, s32);
extern void fn_80020FD4(void *, s32, void *, void *);

s32 fn_12_200EC(u8 *self, const u8 *arg, u8 *p) {
    u8 *q;
    s32 n;

    q = *(u8 **) (self + 0x10);
    if (arg[0x2A] == 5) {
        return 0;
    }
    n = fn_8001EEC0(arg);
    if (*(s16 *) (q + 0x17E) == 0 && *(s16 *) (self + 0x1D2) == 0 &&
        *(s16 *) (q + 0xDE) > 0) {
        *(u16 *) (q + 0xE2) += n;
        *(s16 *) (q + 0xDE) -= n;
        *(f32 *) (self + 0xE8) = lbl_12_rodata_D54;
        fn_800EB088(p + 8, arg[0x2A], 5, 0);
        fn_80091E9C(0x36, 0, 0, lbl_12_rodata_D54, lbl_12_rodata_D58, 0);
        if (*(s16 *) (q + 0xDE) <= 0) {
            *(s16 *) (q + 0xDE) = 0;
            fn_80020FD4(q, 6, (void *) arg, p);
        }
        *(u32 *) (q + 0x194) = 0;
    }
    return 0;
}
