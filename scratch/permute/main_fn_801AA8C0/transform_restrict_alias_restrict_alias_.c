#include "types.h"

typedef struct {
    u8 pad0[4];
    s32 f4;
    s32 f8;
    u8 padC[0x30];
    s32 (*f3C)(s32 *);
    u8 pad40[0x88];
    void (*fC8)(s32);
    s32 fCC;
    void (*fD0)(s32);
    s32 fD4;
} Ctx;

extern Ctx lbl_803632C0;
extern u8 lbl_8021987C[];
extern void fn_801AB4BC(u8 *, s32, s32);

s32 fn_801AA8C0(s32 * __restrict arg) {
    s32 *self = arg;
    s32 old;
    s32 ret;

    ret = 0;
    if (lbl_803632C0.f3C) {
        ret = lbl_803632C0.f3C(self);
    } else {
        if (lbl_803632C0.fD0) {
            lbl_803632C0.fD0(lbl_803632C0.fD4);
            if (lbl_803632C0.f4 == 0) {
                lbl_803632C0.f8 = 1;
            }
            lbl_803632C0.f4 += 1;
        }
        old = *self;
        *self = 1;
        ret = (u32)(old - 1) != 0;
        if (lbl_803632C0.fC8) {
            lbl_803632C0.f4 -= 1;
            if (lbl_803632C0.f4 == 0) {
                if (lbl_803632C0.f8 != 1) {
                    fn_801AB4BC(lbl_8021987C, lbl_803632C0.f8, 1);
                }
                lbl_803632C0.f8 = 0;
            }
            lbl_803632C0.fC8(lbl_803632C0.fCC);
        }
    }
    return ret;
}
