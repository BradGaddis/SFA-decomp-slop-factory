#include "types.h"

extern const f32 lbl_12_rodata_D54;
extern const f32 lbl_12_rodata_D58;
extern const f64 lbl_12_rodata_D60;
extern const f32 lbl_12_rodata_D84;
extern const f32 lbl_12_rodata_D88;
extern const f32 lbl_12_rodata_D8C;
extern const f32 lbl_12_rodata_D90;
extern const f32 lbl_12_rodata_D94;
extern const f32 lbl_12_rodata_D98;
extern const f32 lbl_80385B00;

extern s32 fn_8001EEC0(const void *);
extern void fn_800EB088(void *, u8, s32, s32);
extern void fn_80091E9C(s32, s32, s32, f32, f32, s32);
extern void fn_80020FD4(void *, s32, void *, void *);
extern s32 fn_80015AFC(s32);
extern void fn_8001D1FC(void);

s32 fn_12_1FAD8(u8 *self, u8 *arg, u8 *p) {
    s32 n;
    s32 x;

    if (arg[0x2A] == 5) {
        return 0;
    }
    n = fn_8001EEC0(arg);
    if (*(s16 *) (self + 0x1AE) != 0 || *(s16 *) (self + 0xDE) <= 0 ||
        *(s8 *) (self + 0x188) == 0) {
        return 0;
    }
    *(u16 *) (self + 0xE2) += n;
    *(s16 *) (self + 0xDE) -= n;
    *(f32 *) (self + 0xE8) = lbl_12_rodata_D54;
    fn_800EB088(p + 8, arg[0x2A], 5, 0);
    fn_80091E9C(0x36, 0, 0, lbl_12_rodata_D54, lbl_12_rodata_D58, 0);
    if (*(s16 *) (self + 0xDE) <= 0) {
        *(s16 *) (self + 0xDE) = 0;
        fn_80020FD4(self, 6, arg, p);
        *(s16 *) (self + 0x13A) = (s16) ((f32) *(s16 *) (self + 0x13A) +
                                         lbl_12_rodata_D84 * lbl_80385B00);
        *(s16 *) (self + 0x136) = (s16) ((f32) *(s16 *) (self + 0x136) +
                                         lbl_12_rodata_D88 * lbl_80385B00);
        *(s16 *) (self + 0x138) = (s16) ((f32) *(s16 *) (self + 0x138) +
                                         lbl_12_rodata_D8C * lbl_80385B00);
        *(u16 *) (self + 0x192) = 7;
        *(u32 *) (self + 0x19C) = 0x25800;
        fn_8001D1FC();
    } else if (*(s16 *) (self + 0xDE) > *(s16 *) (self + 0x1AA)) {
        *(s16 *) (self + 0x1AA) -= 0x9C4;
        if (*(s16 *) (self + 0x1AA) < 0) {
            *(s16 *) (self + 0x1AA) = 0;
        }
        x = (s32) (lbl_12_rodata_D90 * lbl_80385B00);
        if (*(u32 *) (self + 0x1A4) & 0x1000) {
            *(s16 *) (self + 0x13A) += x;
        } else {
            *(s16 *) (self + 0x13A) -= x;
        }
        *(s16 *) (self + 0x136) += (s32) (lbl_12_rodata_D94 * lbl_80385B00);
        *(u16 *) (self + 0x192) = 6;
        *(u32 *) (self + 0x19C) = 0x3C00;
    } else {
        x = fn_80015AFC(4) - 0x80;
        *(f32 *) (self + 0x10C) = *(f32 *) (self + 0x10C) +
                                  lbl_80385B00 * ((f32) x * lbl_12_rodata_D98);
        x = fn_80015AFC(4) - 0x80;
        *(f32 *) (self + 0x110) = *(f32 *) (self + 0x110) +
                                  lbl_80385B00 * ((f32) x * lbl_12_rodata_D98);
    }
    return 0;
}
