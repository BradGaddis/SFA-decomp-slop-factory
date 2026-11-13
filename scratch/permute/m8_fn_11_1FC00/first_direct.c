#include "types.h"

extern f32 lbl_11_rodata_1028;
extern f32 lbl_11_rodata_1038;

extern s32 fn_8001EEC0(void *);
extern void fn_800EB088(void *, u8, s32, s32);
extern void fn_80020FD4(void *, s32, void *, void *);
extern void fn_8009145C(s32, void *, s32, s32, f32, f32);

s32 fn_11_1FC00(u8 *self, const u8 *arg1, u8 *arg2) {
    s32 t;
    s16 g;

    t = fn_8001EEC0((void *) arg1);
    g = *(s16 *) (self + 222);
    if (*(s16 *) (self + 222) <= 0) {
        return 0;
    }
    if (t <= 0) {
        return 0;
    }
    *(s16 *) (self + 222) = (s16) (*(s16 *) (self + 222) - t);
    *(f32 *) (self + 232) = lbl_11_rodata_1028;
    fn_800EB088((void *) (arg2 + 8), arg1[42], 5, 0);
    if (*(s16 *) (self + 222) > 0) {
        fn_8009145C(0x36, (void *) (self + 0x80), 0, 0, lbl_11_rodata_1028, lbl_11_rodata_1038);
        return 0;
    }
    *(s16 *) (self + 222) = 0;
    *(u16 *) (self + 6) = (u16) (*(u16 *) (self + 6) & 0xFFFD);
    fn_80020FD4((void *) self, 6, (void *) arg1, (void *) arg2);
    return 1;
}